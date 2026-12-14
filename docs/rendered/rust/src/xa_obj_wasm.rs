// [Alien pure view (rust) | 209 fns, 0 structs | 3 effectful]
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Valtype byte for i32 values.
pub fn xa_obj_wasm_i32() -> Val {
    127
}

/// Valtype byte for i64 values.
pub fn xa_obj_wasm_i64() -> Val {
    126
}

/// Valtype byte for f32 values.
pub fn xa_obj_wasm_f32() -> Val {
    125
}

/// Valtype byte for f64 values.
pub fn xa_obj_wasm_f64() -> Val {
    124
}

/// Block type byte for an empty (void) structured block.
pub fn xa_obj_wasm_bt_void() -> Val {
    64
}

/// Prepend one byte (masked to 0..255) onto a reversed accumulator.
pub fn xa_obj_wasm_b(x: Val, acc: Val) -> Val {
    cons((x & 255), acc)
}

/// Prepend a list of literal bytes (in forward order) onto a reversed accumulator.
pub fn xa_obj_wasm_bs(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_obj_wasm_bs(tail(xs), cons(head(xs), acc))
    }
}

/// Prepend an unsigned LEB128 integer (any non-negative magnitude, BigInt-safe) onto a reversed accumulator.
pub fn xa_obj_wasm_uleb(v: Val, acc: Val) -> Val {
    if (v < 0) {
        panic!("{}", "xa-obj-wasm: negative unsigned LEB128 immediate");
    } else {
        xa_obj_wasm_uleb_loop(v, acc)
    }
}

/// Emit the remaining groups after checking the unsigned LEB128 input.
pub fn xa_obj_wasm_uleb_loop(v: Val, acc: Val) -> Val {
    let byte = al_mod(v, 128);
    let rest = al_div((v - byte), 128);
    if (rest == 0) {
        cons(byte, acc)
    } else {
        xa_obj_wasm_uleb_loop(rest, cons((byte + 128), acc))
    }
}

/// Prepend a signed LEB128 integer (BigInt-safe, floored arithmetic) onto a reversed accumulator.
pub fn xa_obj_wasm_sleb(v: Val, acc: Val) -> Val {
    let byte = al_mod(v, 128);
    let rest = al_div((v - byte), 128);
    let sign = (byte & 64);
    if (((rest == 0) && (sign == 0)) || ((rest == -1) && (sign == 64))) {
        cons(byte, acc)
    } else {
        xa_obj_wasm_sleb(rest, cons((byte + 128), acc))
    }
}

/// Normalize a raw 64-bit bit pattern for the signed LEB128 representation.
pub fn xa_obj_wasm_norm_i64(v: Val) -> Val {
    if ((v >= -9223372036854775808) && (v < 9223372036854775808i128)) {
        v
    } else {
        let m = al_mod(v, 18446744073709551616i128);
        if (m >= 9223372036854775808i128) {
            (m - 18446744073709551616i128)
        } else {
            m
        }
    }
}

/// Normalize an integer into the signed 32-bit range.
pub fn xa_obj_wasm_norm_i32(v: Val) -> Val {
    let m = al_mod(v, 4294967296);
    if (m >= 2147483648) {
        (m - 4294967296)
    } else {
        m
    }
}

/// Prepend a little-endian fixed-width unsigned integer of `n` bytes onto a reversed accumulator.
pub fn xa_obj_wasm_le(v: Val, n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        let byte = al_mod(v, 256);
        xa_obj_wasm_le(al_div((v - byte), 256), al_wrap((n - 1)), cons(byte, acc))
    }
}

/// Prepend the raw bytes of a string (length-prefixed as a wasm `name`) onto a reversed accumulator.
pub fn xa_obj_wasm_name(s: Val, acc: Val) -> Val {
    xa_obj_wasm_str_bytes(s, 0, s.len(), xa_obj_wasm_uleb(s.len(), acc))
}

/// Prepend the bytes of `s[i..n)` onto a reversed accumulator.
pub fn xa_obj_wasm_str_bytes(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_obj_wasm_str_bytes(s, al_wrap((i + 1)), n, cons(al_at(s, i), acc))
    }
}

/// Prepend a forward byte list onto a reversed accumulator (alias of xa-obj-wasm-bs for clarity at call sites).
pub fn xa_obj_wasm_fwd(xs: Val, acc: Val) -> Val {
    xa_obj_wasm_bs(xs, acc)
}

/// Return the length of a list without Stage-0 recursion.
pub fn xa_obj_wasm_len(xs: Val) -> Val {
    xa_obj_wasm_len_loop(xs, 0)
}

/// Tail-recursive list length counter.
pub fn xa_obj_wasm_len_loop(xs: Val, n: Val) -> Val {
    if xs.is_none() {
        n
    } else {
        xa_obj_wasm_len_loop(tail(xs), al_wrap((n + 1)))
    }
}

/// Reverse a list (forward bytes from a reversed accumulator).
pub fn xa_obj_wasm_rev(xs: Val) -> Val {
    reverse(xs)
}

/// Emit a one-byte opcode.
pub fn xa_obj_wasm_op(code: Val, acc: Val) -> Val {
    cons(code, acc)
}

/// Emit an opcode followed by one unsigned LEB immediate (local/global/func/label indices).
pub fn xa_obj_wasm_op_u(code: Val, x: Val, acc: Val) -> Val {
    xa_obj_wasm_uleb(x, cons(code, acc))
}

/// Emit an opcode followed by two unsigned LEB immediates (call_indirect, memarg).
pub fn xa_obj_wasm_op_uu(code: Val, x: Val, y: Val, acc: Val) -> Val {
    xa_obj_wasm_uleb(y, xa_obj_wasm_uleb(x, cons(code, acc)))
}

/// Emit `i32.const v`.
pub fn xa_obj_wasm_i32_const(v: Val, acc: Val) -> Val {
    xa_obj_wasm_sleb(xa_obj_wasm_norm_i32(v), cons(65, acc))
}

/// Emit `i64.const v`.
pub fn xa_obj_wasm_i64_const(v: Val, acc: Val) -> Val {
    xa_obj_wasm_sleb(xa_obj_wasm_norm_i64(v), cons(66, acc))
}

/// Emit `f64.const` from a raw 64-bit IEEE bit pattern (any integer; normalized to u64 little-endian).
pub fn xa_obj_wasm_f64_const_bits(bits: Val, acc: Val) -> Val {
    xa_obj_wasm_le(al_mod(bits, 18446744073709551616i128), 8, cons(68, acc))
}

/// Emit `f32.const` from a raw 32-bit IEEE bit pattern.
pub fn xa_obj_wasm_f32_const_bits(bits: Val, acc: Val) -> Val {
    xa_obj_wasm_le(al_mod(bits, 4294967296), 4, cons(67, acc))
}

/// Emit `local.get i`.
pub fn xa_obj_wasm_local_get(i: Val, acc: Val) -> Val {
    xa_obj_wasm_uleb(i, cons(32, acc))
}

/// Emit `local.set i`.
pub fn xa_obj_wasm_local_set(i: Val, acc: Val) -> Val {
    xa_obj_wasm_uleb(i, cons(33, acc))
}

/// Emit `local.tee i`.
pub fn xa_obj_wasm_local_tee(i: Val, acc: Val) -> Val {
    xa_obj_wasm_uleb(i, cons(34, acc))
}

/// Emit `global.get i`.
pub fn xa_obj_wasm_global_get(i: Val, acc: Val) -> Val {
    xa_obj_wasm_uleb(i, cons(35, acc))
}

/// Emit `global.set i`.
pub fn xa_obj_wasm_global_set(i: Val, acc: Val) -> Val {
    xa_obj_wasm_uleb(i, cons(36, acc))
}

/// Emit `call f`.
pub fn xa_obj_wasm_call(f: Val, acc: Val) -> Val {
    xa_obj_wasm_uleb(f, cons(16, acc))
}

/// Emit `return_call f` (tail-call proposal).
pub fn xa_obj_wasm_return_call(f: Val, acc: Val) -> Val {
    xa_obj_wasm_uleb(f, cons(18, acc))
}

/// Emit `call_indirect type table0`.
pub fn xa_obj_wasm_call_indirect(ty: Val, acc: Val) -> Val {
    cons(0, xa_obj_wasm_uleb(ty, cons(17, acc)))
}

/// Emit `return_call_indirect type table0` (tail-call proposal).
pub fn xa_obj_wasm_return_call_indirect(ty: Val, acc: Val) -> Val {
    cons(0, xa_obj_wasm_uleb(ty, cons(19, acc)))
}

/// Emit `br depth`.
pub fn xa_obj_wasm_br(d: Val, acc: Val) -> Val {
    xa_obj_wasm_uleb(d, cons(12, acc))
}

/// Emit `br_if depth`.
pub fn xa_obj_wasm_br_if(d: Val, acc: Val) -> Val {
    xa_obj_wasm_uleb(d, cons(13, acc))
}

/// Emit `br_table` with a forward list of label depths and a default depth.
pub fn xa_obj_wasm_br_table(depths: Val, dflt: Val, acc: Val) -> Val {
    xa_obj_wasm_uleb(dflt, xa_obj_wasm_br_table_loop(depths, xa_obj_wasm_uleb(xa_obj_wasm_len(depths), cons(14, acc))))
}

/// Emit each br_table target depth.
pub fn xa_obj_wasm_br_table_loop(ds: Val, acc: Val) -> Val {
    if ds.is_none() {
        acc
    } else {
        xa_obj_wasm_br_table_loop(tail(ds), xa_obj_wasm_uleb(head(ds), acc))
    }
}

/// Emit `block` with a block type byte (64 = void, or a valtype byte).
pub fn xa_obj_wasm_block(bt: Val, acc: Val) -> Val {
    cons(bt, cons(2, acc))
}

/// Emit `loop` with a block type byte.
pub fn xa_obj_wasm_loop(bt: Val, acc: Val) -> Val {
    cons(bt, cons(3, acc))
}

/// Emit `if` with a block type byte.
pub fn xa_obj_wasm_if(bt: Val, acc: Val) -> Val {
    cons(bt, cons(4, acc))
}

/// Emit `else`.
pub fn xa_obj_wasm_else(acc: Val) -> Val {
    cons(5, acc)
}

/// Emit `end`.
pub fn xa_obj_wasm_end(acc: Val) -> Val {
    cons(11, acc)
}

/// Emit `return`.
pub fn xa_obj_wasm_return(acc: Val) -> Val {
    cons(15, acc)
}

/// Emit `unreachable`.
pub fn xa_obj_wasm_unreachable(acc: Val) -> Val {
    cons(0, acc)
}

/// Emit `drop`.
pub fn xa_obj_wasm_drop(acc: Val) -> Val {
    cons(26, acc)
}

/// Emit `select` (numeric operands).
pub fn xa_obj_wasm_select(acc: Val) -> Val {
    cons(27, acc)
}

/// Emit a load/store opcode with memarg (align log2, offset).
pub fn xa_obj_wasm_mem(code: Val, align: Val, off: Val, acc: Val) -> Val {
    xa_obj_wasm_uleb(off, xa_obj_wasm_uleb(align, cons(code, acc)))
}

/// Emit `memory.size 0`.
pub fn xa_obj_wasm_memory_size(acc: Val) -> Val {
    cons(0, cons(63, acc))
}

/// Emit `memory.grow 0`.
pub fn xa_obj_wasm_memory_grow(acc: Val) -> Val {
    cons(0, cons(64, acc))
}

/// Emit a 0xFC-prefixed opcode (saturating truncation and bulk memory) with sub-opcode `sub`.
pub fn xa_obj_wasm_fc(sub: Val, acc: Val) -> Val {
    xa_obj_wasm_uleb(sub, cons(252, acc))
}

/// Emit a 0xFD-prefixed SIMD128 opcode with sub-opcode `sub` (ULEB-encoded, so sub-opcodes >= 128 take two bytes).
pub fn xa_obj_wasm_simd(sub: Val, acc: Val) -> Val {
    xa_obj_wasm_uleb(sub, cons(253, acc))
}

/// Emit a SIMD128 lane instruction (`extract_lane` / `replace_lane`) with its one-byte lane index.
pub fn xa_obj_wasm_simd_lane(sub: Val, lane: Val, acc: Val) -> Val {
    cons((lane & 255), xa_obj_wasm_simd(sub, acc))
}

/// Emit `v128.const` (or `i8x16.shuffle` when sub is 13) followed by the 16 raw immediate bytes of list bs.
pub fn xa_obj_wasm_simd_bytes(sub: Val, bs: Val, acc: Val) -> Val {
    xa_obj_wasm_bs(bs, xa_obj_wasm_simd(sub, acc))
}

/// Emit `memory.copy 0 0`.
pub fn xa_obj_wasm_memory_copy(acc: Val) -> Val {
    cons(0, cons(0, xa_obj_wasm_fc(10, acc)))
}

/// Emit `memory.fill 0`.
pub fn xa_obj_wasm_memory_fill(acc: Val) -> Val {
    cons(0, xa_obj_wasm_fc(11, acc))
}

/// Emit legacy-EH `try` with a block type.
pub fn xa_obj_wasm_try(bt: Val, acc: Val) -> Val {
    cons(bt, cons(6, acc))
}

/// Emit legacy-EH `catch tag`.
pub fn xa_obj_wasm_catch(tag: Val, acc: Val) -> Val {
    xa_obj_wasm_uleb(tag, cons(7, acc))
}

/// Emit legacy-EH `catch_all`.
pub fn xa_obj_wasm_catch_all(acc: Val) -> Val {
    cons(25, acc)
}

/// Emit legacy-EH `throw tag`.
pub fn xa_obj_wasm_throw(tag: Val, acc: Val) -> Val {
    xa_obj_wasm_uleb(tag, cons(8, acc))
}

/// Emit legacy-EH `rethrow depth`.
pub fn xa_obj_wasm_rethrow(d: Val, acc: Val) -> Val {
    xa_obj_wasm_uleb(d, cons(9, acc))
}

/// Fetch an alist entry value from a module spec, or nil.
pub fn xa_obj_wasm_spec_get(spec: Val, k: Val) -> Val {
    if spec.is_none() {
        None
    } else if al_eq(head(head(spec)), k) {
        tail(head(spec))
    } else {
        xa_obj_wasm_spec_get(tail(spec), k)
    }
}

/// Prepend a vector of valtypes (length-prefixed) onto a reversed accumulator.
pub fn xa_obj_wasm_valtypes(vs: Val, acc: Val) -> Val {
    xa_obj_wasm_bs(vs, xa_obj_wasm_uleb(xa_obj_wasm_len(vs), acc))
}

/// Encode the type section entries.
pub fn xa_obj_wasm_enc_types(ts: Val, acc: Val) -> Val {
    if ts.is_none() {
        acc
    } else {
        let t0 = head(ts);
        xa_obj_wasm_enc_types(tail(ts), xa_obj_wasm_valtypes(nth(1, t0), xa_obj_wasm_valtypes(nth(0, t0), cons(96, acc))))
    }
}

/// Encode function import entries.
pub fn xa_obj_wasm_enc_imports(is: Val, acc: Val) -> Val {
    if is.is_none() {
        acc
    } else {
        let i0 = head(is);
        xa_obj_wasm_enc_imports(tail(is), xa_obj_wasm_uleb(nth(2, i0), cons(0, xa_obj_wasm_name(nth(1, i0), xa_obj_wasm_name(nth(0, i0), acc)))))
    }
}

/// Validate non-shared linear memory limits (1 <= mn <= mx <= 65536).
pub fn xa_obj_wasm_check_mem_limits(mn: Val, mx: Val) -> Val {
    if ((!numberp(mn)) || (mn < 1)) {
        panic!("{}", concat("xa-obj-wasm: invalid memory min pages ", mn.to_string()));
    } else if ((!numberp(mx)) || (mx < mn) || (mx > 65536)) {
        panic!("{}", concat("xa-obj-wasm: invalid memory max pages ", mx.to_string(), " (min ", mn.to_string(), ")"));
    } else {
        true
    }
}

/// Encode one non-shared linear memory import `(module field min max)` (kind 0x02, limits flag 0x01 = min+max).
pub fn xa_obj_wasm_enc_mem_import(mi: Val, acc: Val) -> Val {
    let md = nth(0, mi);
    let fl = nth(1, mi);
    let mn = nth(2, mi);
    let mx = nth(3, mi);
    if ((!stringp(md)) || (md.len() == 0)) {
        panic!("{}", "xa-obj-wasm: mem-import module must be a non-empty string");
    } else if ((!stringp(fl)) || (fl.len() == 0)) {
        panic!("{}", "xa-obj-wasm: mem-import field must be a non-empty string");
    } else {
        xa_obj_wasm_check_mem_limits(mn, mx);
        xa_obj_wasm_limits(mn, mx, cons(2, xa_obj_wasm_name(fl, xa_obj_wasm_name(md, acc))))
    }
}

/// Encode the function section (type index per defined function).
pub fn xa_obj_wasm_enc_funcsec(fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        acc
    } else {
        xa_obj_wasm_enc_funcsec(tail(fs), xa_obj_wasm_uleb(nth(0, head(fs)), acc))
    }
}

/// Encode resizable limits (min, optional max).
pub fn xa_obj_wasm_limits(mn: Val, mx: Val, acc: Val) -> Val {
    if mx.is_none() {
        xa_obj_wasm_uleb(mn, cons(0, acc))
    } else {
        xa_obj_wasm_uleb(mx, xa_obj_wasm_uleb(mn, cons(1, acc)))
    }
}

/// Encode global entries.
pub fn xa_obj_wasm_enc_globals(gs: Val, acc: Val) -> Val {
    if gs.is_none() {
        acc
    } else {
        let g = head(gs);
        xa_obj_wasm_enc_globals(tail(gs), cons(
            11,
            xa_obj_wasm_bs(nth(2, g), cons((if al_truthy(&(nth(1, g))) { 1 } else { 0 }), cons(nth(0, g), acc)))
        ))
    }
}

/// Reject duplicate names across all export kinds before producing an invalid module.
pub fn xa_obj_wasm_check_exports(es: Val, seen: Val) -> Val {
    if es.is_none() {
        true
    } else {
        let name = nth(0, head(es));
        if seen.contains_key(name) {
            panic!("{}", concat("unsupported on wasm32: duplicate export name ", name));
        } else {
            xa_obj_wasm_check_exports(tail(es), map_put(seen, name, true))
        }
    }
}

/// Encode export entries.
pub fn xa_obj_wasm_enc_exports(es: Val, acc: Val) -> Val {
    if es.is_none() {
        acc
    } else {
        let e = head(es);
        xa_obj_wasm_enc_exports(tail(es), xa_obj_wasm_uleb(nth(2, e), cons(nth(1, e), xa_obj_wasm_name(nth(0, e), acc))))
    }
}

/// Encode a list of unsigned indices (length-prefixed).
pub fn xa_obj_wasm_idx_vec(xs: Val, acc: Val) -> Val {
    xa_obj_wasm_idx_loop(xs, xa_obj_wasm_uleb(xa_obj_wasm_len(xs), acc))
}

/// Encode each index of an index vector.
pub fn xa_obj_wasm_idx_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_obj_wasm_idx_loop(tail(xs), xa_obj_wasm_uleb(head(xs), acc))
    }
}

/// Encode active element segments for table 0 (flags 0, i32.const offset).
pub fn xa_obj_wasm_enc_elems(es: Val, acc: Val) -> Val {
    if es.is_none() {
        acc
    } else {
        let e = head(es);
        xa_obj_wasm_enc_elems(tail(es), xa_obj_wasm_idx_vec(nth(1, e), cons(11, xa_obj_wasm_i32_const(nth(0, e), cons(0, acc)))))
    }
}

/// Encode active data segments for memory 0 (flags 0, i32.const offset).
pub fn xa_obj_wasm_enc_datas(ds: Val, acc: Val) -> Val {
    if ds.is_none() {
        acc
    } else {
        let d = head(ds);
        let bs = nth(1, d);
        xa_obj_wasm_enc_datas(tail(ds), xa_obj_wasm_bs(bs, xa_obj_wasm_uleb(xa_obj_wasm_len(bs), cons(11, xa_obj_wasm_i32_const(nth(0, d), cons(0, acc))))))
    }
}

/// Compress a list of local valtypes into (count type) runs (reversed run list).
pub fn xa_obj_wasm_local_runs(ls: Val, cur: Val, cnt: Val, acc: Val) -> Val {
    if ls.is_none() {
        if (cnt > 0) {
            cons(vec![cnt, cur], acc)
        } else {
            acc
        }
    } else if ((cnt > 0) && (head(ls) == cur)) {
        xa_obj_wasm_local_runs(tail(ls), cur, al_wrap((cnt + 1)), acc)
    } else {
        xa_obj_wasm_local_runs(tail(ls), head(ls), 1, (if (cnt > 0) { cons(vec![cnt, cur], acc) } else { acc }))
    }
}

/// Encode local declaration runs (already in forward order).
pub fn xa_obj_wasm_enc_local_runs(rs: Val, acc: Val) -> Val {
    if rs.is_none() {
        acc
    } else {
        xa_obj_wasm_enc_local_runs(tail(rs), cons(nth(1, head(rs)), xa_obj_wasm_uleb(nth(0, head(rs)), acc)))
    }
}

/// Encode one function body (locals + instructions + end) as a size-prefixed entry.
pub fn xa_obj_wasm_enc_body(f: Val, acc: Val) -> Val {
    let runs = reverse(xa_obj_wasm_local_runs(nth(1, f), 0, 0, None));
    let hdr = xa_obj_wasm_enc_local_runs(runs, xa_obj_wasm_uleb(xa_obj_wasm_len(runs), None));
    let body = nth(2, f);
    let sz = al_wrap((al_wrap((xa_obj_wasm_len(hdr) + xa_obj_wasm_len(body))) + 1));
    cons(11, xa_obj_wasm_bs(body, xa_obj_wasm_bs(reverse(hdr), xa_obj_wasm_uleb(sz, acc))))
}

/// Encode all function bodies of the code section.
pub fn xa_obj_wasm_enc_code(fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        acc
    } else {
        xa_obj_wasm_enc_code(tail(fs), xa_obj_wasm_enc_body(head(fs), acc))
    }
}

/// Compute exact Code-section-relative `(code-start . code-len)` byte spans for each function body in `fs`.
pub fn xa_obj_wasm_code_spans_loop(fs: Val, off: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else {
        let f = head(fs);
        let runs = reverse(xa_obj_wasm_local_runs(nth(1, f), 0, 0, None));
        let hdr = xa_obj_wasm_enc_local_runs(runs, xa_obj_wasm_uleb(xa_obj_wasm_len(runs), None));
        let hlen = xa_obj_wasm_len(hdr);
        let blen = xa_obj_wasm_len(nth(2, f));
        let sz = al_wrap((al_wrap((hlen + blen)) + 1));
        let suleb = xa_obj_wasm_len(xa_obj_wasm_uleb(sz, None));
        let cstart = al_wrap((al_wrap((off + suleb)) + hlen));
        let clen = al_wrap((blen + 1));
        xa_obj_wasm_code_spans_loop(tail(fs), al_wrap((al_wrap((off + suleb)) + sz)), cons(cons(cstart, clen), acc))
    }
}

/// Return Code-section-relative `(code-start . code-len)` byte spans for all function bodies `fs` (WebAssembly DWARF PCs).
pub fn xa_obj_wasm_code_spans(fs: Val) -> Val {
    xa_obj_wasm_code_spans_loop(fs, xa_obj_wasm_len(xa_obj_wasm_uleb(xa_obj_wasm_len(fs), None)), None)
}

/// Encode the function-name subsection entries (index, name); a nil name leaves that function unnamed.
pub fn xa_obj_wasm_enc_fnames(ns: Val, i: Val, acc: Val) -> Val {
    if ns.is_none() {
        acc
    } else if head(ns).is_none() {
        xa_obj_wasm_enc_fnames(tail(ns), al_wrap((i + 1)), acc)
    } else {
        xa_obj_wasm_enc_fnames(tail(ns), al_wrap((i + 1)), xa_obj_wasm_name(head(ns), xa_obj_wasm_uleb(i, acc)))
    }
}

/// Number of non-nil names in ns.
pub fn xa_obj_wasm_named_count(ns: Val, n: Val) -> Val {
    if ns.is_none() {
        n
    } else if head(ns).is_none() {
        xa_obj_wasm_named_count(tail(ns), n)
    } else {
        xa_obj_wasm_named_count(tail(ns), al_wrap((n + 1)))
    }
}

/// Append a section `(id size content)` given its REVERSED content accumulator; skipped when `emit-p` is nil.
pub fn xa_obj_wasm_section(id: Val, content_rev: Val, emit_p: Val, acc: Val) -> Val {
    if (!al_truthy(&(emit_p))) {
        acc
    } else {
        xa_obj_wasm_bs(reverse(content_rev), xa_obj_wasm_uleb(xa_obj_wasm_len(content_rev), cons(id, acc)))
    }
}

/// Encode a module spec alist into the forward byte list of a binary .wasm module.
pub fn xa_obj_wasm_emit(spec: Val) -> Val {
    let types = xa_obj_wasm_spec_get(spec, sym("types"));
    let imports = xa_obj_wasm_spec_get(spec, sym("imports"));
    let funcs = xa_obj_wasm_spec_get(spec, sym("funcs"));
    let table = xa_obj_wasm_spec_get(spec, sym("table"));
    let memory = xa_obj_wasm_spec_get(spec, sym("memory"));
    let mem_import = xa_obj_wasm_spec_get(spec, sym("mem-import"));
    let _ = if ((!memory.is_none()) && (!mem_import.is_none())) {
        panic!("{}", "xa-obj-wasm: cannot both import and define linear memory")
    } else {
        true
    };
    let __2 = if memory.is_none() {
        true
    } else {
        xa_obj_wasm_check_mem_limits(nth(0, memory), nth(1, memory))
    };
    let imp_cnt = al_wrap((xa_obj_wasm_len(imports) + (if mem_import.is_none() { 0 } else { 1 })));
    let imp_body = if (imp_cnt == 0) {
        None
    } else {
        {
            let b0 = xa_obj_wasm_enc_imports(imports, xa_obj_wasm_uleb(imp_cnt, None));
            if mem_import.is_none() {
                b0
            } else {
                xa_obj_wasm_enc_mem_import(mem_import, b0)
            }
        }
    };
    let tags = xa_obj_wasm_spec_get(spec, sym("tags"));
    let globals = xa_obj_wasm_spec_get(spec, sym("globals"));
    let exports = xa_obj_wasm_spec_get(spec, sym("exports"));
    let __3 = xa_obj_wasm_check_exports(exports, HashMap::new());
    let start = xa_obj_wasm_spec_get(spec, sym("start"));
    let elems = xa_obj_wasm_spec_get(spec, sym("elems"));
    let datas = xa_obj_wasm_spec_get(spec, sym("datas"));
    let names = xa_obj_wasm_spec_get(spec, sym("names"));
    let __4 = if (xa_obj_wasm_len(names) > al_wrap((xa_obj_wasm_len(imports) + xa_obj_wasm_len(funcs)))) {
        panic!("{}", "wasm name section: function index out of range")
    } else {
        true
    };
    let customs = xa_obj_wasm_spec_get(spec, sym("customs"));
    let a0 = xa_obj_wasm_bs(vec![0, 97, 115, 109, 1, 0, 0, 0], None);
    let a1 = xa_obj_wasm_section(1, xa_obj_wasm_enc_types(types, xa_obj_wasm_uleb(xa_obj_wasm_len(types), None)), (!types.is_none()), a0);
    let a2 = xa_obj_wasm_section(2, imp_body, (imp_cnt > 0), a1);
    let a3 = xa_obj_wasm_section(3, xa_obj_wasm_enc_funcsec(funcs, xa_obj_wasm_uleb(xa_obj_wasm_len(funcs), None)), (!funcs.is_none()), a2);
    let a4 = xa_obj_wasm_section(4, if table.is_none() {
        None
    } else {
        xa_obj_wasm_limits(nth(0, table), nth(1, table), vec![112, 1])
    }, (!table.is_none()), a3);
    let a5 = xa_obj_wasm_section(5, if memory.is_none() {
        None
    } else {
        xa_obj_wasm_limits(nth(0, memory), nth(1, memory), vec![1])
    }, (!memory.is_none()), a4);
    let a5t = xa_obj_wasm_section(13, xa_obj_wasm_enc_tags(tags, xa_obj_wasm_uleb(xa_obj_wasm_len(tags), None)), (!tags.is_none()), a5);
    let a6 = xa_obj_wasm_section(6, xa_obj_wasm_enc_globals(globals, xa_obj_wasm_uleb(xa_obj_wasm_len(globals), None)), (!globals.is_none()), a5t);
    let a7 = xa_obj_wasm_section(7, xa_obj_wasm_enc_exports(exports, xa_obj_wasm_uleb(xa_obj_wasm_len(exports), None)), (!exports.is_none()), a6);
    let a8 = xa_obj_wasm_section(8, (if start.is_none() { None } else { xa_obj_wasm_uleb(start, None) }), (!start.is_none()), a7);
    let a9 = xa_obj_wasm_section(9, xa_obj_wasm_enc_elems(elems, xa_obj_wasm_uleb(xa_obj_wasm_len(elems), None)), (!elems.is_none()), a8);
    let a10 = xa_obj_wasm_section(10, xa_obj_wasm_enc_code(funcs, xa_obj_wasm_uleb(xa_obj_wasm_len(funcs), None)), (!funcs.is_none()), a9);
    let a11 = xa_obj_wasm_section(11, xa_obj_wasm_enc_datas(datas, xa_obj_wasm_uleb(xa_obj_wasm_len(datas), None)), (!datas.is_none()), a10);
    let __th_1 = if names.is_none() {
        a11
    } else {
        {
            let sub = xa_obj_wasm_enc_fnames(names, 0, xa_obj_wasm_uleb(xa_obj_wasm_named_count(names, 0), None));
            let sub1 = xa_obj_wasm_bs(reverse(sub), xa_obj_wasm_uleb(xa_obj_wasm_len(sub), vec![1]));
            let content = xa_obj_wasm_name("name", None);
            xa_obj_wasm_section(0, xa_obj_wasm_bs(reverse(sub1), content), true, a11)
        }
    };
    let __th_2 = xa_obj_wasm_enc_customs(customs, __th_1);
    reverse(__th_2)
}

/// Append custom sections (name, raw string payload).
pub fn xa_obj_wasm_enc_customs(cs: Val, acc: Val) -> Val {
    if cs.is_none() {
        acc
    } else {
        let c = head(cs);
        xa_obj_wasm_enc_customs(tail(cs), xa_obj_wasm_section(0, xa_obj_wasm_str_bytes(nth(1, c), 0, (nth(1, c)).len(), xa_obj_wasm_name(nth(0, c), None)), true, acc))
    }
}

/// Encode exception tag entries (attribute 0 = exception, function type index).
pub fn xa_obj_wasm_enc_tags(ts: Val, acc: Val) -> Val {
    if ts.is_none() {
        acc
    } else {
        xa_obj_wasm_enc_tags(tail(ts), xa_obj_wasm_uleb(head(ts), cons(0, acc)))
    }
}

/// Immediate shape of an opcode: 0 none, 1 one LEB, 2 two LEBs, 3 one raw byte, 4 and 8 raw bytes, 9 br_table,
/// 10 the 0xFC prefix, 11 the 0xFD prefix, -1 unknown.
pub fn xa_obj_wasm_pp_shape(op: Val) -> Val {
    if ((op <= 1) || (op == 5) || (op == 11) || (op == 15) || (op == 25) || (op == 26) || (op == 27)) {
        0
    } else if (((op >= 2) && (op <= 4)) || (op == 6)) {
        1
    } else if (((op >= 7) && (op <= 9)) || (op == 12) || (op == 13) || (op == 16) || (op == 18)) {
        1
    } else if (op == 14) {
        9
    } else if ((op == 17) || (op == 19)) {
        2
    } else if ((op >= 32) && (op <= 38)) {
        1
    } else if ((op >= 40) && (op <= 62)) {
        2
    } else if ((op == 63) || (op == 64)) {
        3
    } else if ((op == 65) || (op == 66)) {
        1
    } else if (op == 67) {
        4
    } else if (op == 68) {
        8
    } else if ((op >= 69) && (op <= 196)) {
        0
    } else if (op == 208) {
        3
    } else if (op == 209) {
        0
    } else if (op == 210) {
        1
    } else if (op == 252) {
        10
    } else if (op == 253) {
        11
    } else {
        -1
    }
}

/// Read one unsigned LEB128 from a forward byte list, returning (value . rest).
pub fn xa_obj_wasm_pp_uleb(xs: Val, v: Val, sh: Val) -> Val {
    let b = head(xs);
    if ((b & 128) == 0) {
        cons((v + (b * sh)), tail(xs))
    } else {
        xa_obj_wasm_pp_uleb(tail(xs), (v + ((b & 127) * sh)), (sh * 128))
    }
}

/// Copy one LEB128 (signed or unsigned) from xs onto the reversed accumulator, returning (rest . acc).
pub fn xa_obj_wasm_pp_copy_leb(xs: Val, acc: Val) -> Val {
    if ((head(xs) & 128) == 0) {
        cons(tail(xs), cons(head(xs), acc))
    } else {
        xa_obj_wasm_pp_copy_leb(tail(xs), cons(head(xs), acc))
    }
}

/// Copy n raw bytes from xs onto the reversed accumulator, returning (rest . acc).
pub fn xa_obj_wasm_pp_copy_n(xs: Val, n: Val, acc: Val) -> Val {
    if (n <= 0) {
        cons(xs, acc)
    } else {
        xa_obj_wasm_pp_copy_n(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))
    }
}

/// Copy k LEB128 values from xs onto the reversed accumulator, returning (rest . acc).
pub fn xa_obj_wasm_pp_copy_lebs(xs: Val, k: Val, acc: Val) -> Val {
    if (k <= 0) {
        cons(xs, acc)
    } else {
        let r = xa_obj_wasm_pp_copy_leb(xs, acc);
        xa_obj_wasm_pp_copy_lebs(head(r), al_wrap((k - 1)), tail(r))
    }
}

/// Copy the immediates after the sub-opcode of a 0xFD SIMD128 instruction: a memarg (2 LEBs) for the loads and
/// stores 0..11 and 92..93, a memarg plus a lane byte for the lane loads/stores 84..91, 16 raw bytes for `v128.const`
/// (12) and `i8x16.shuffle` (13), a lane byte for `extract_lane`/`replace_lane` (21..34), and none for the rest.
pub fn xa_obj_wasm_pp_copy_simd(sub: Val, xs: Val, acc: Val) -> Val {
    if ((sub <= 11) || (sub == 92) || (sub == 93)) {
        xa_obj_wasm_pp_copy_lebs(xs, 2, acc)
    } else if ((sub == 12) || (sub == 13)) {
        xa_obj_wasm_pp_copy_n(xs, 16, acc)
    } else if ((sub >= 21) && (sub <= 34)) {
        xa_obj_wasm_pp_copy_n(xs, 1, acc)
    } else if ((sub >= 84) && (sub <= 91)) {
        let r = xa_obj_wasm_pp_copy_lebs(xs, 2, acc);
        xa_obj_wasm_pp_copy_n(head(r), 1, tail(r))
    } else if (sub <= 255) {
        cons(xs, acc)
    } else {
        panic!("{}", concat("xa-obj-wasm: undecodable SIMD128 opcode ", sub.to_string()));
    }
}

/// Copy the immediates of a 0xFC (bulk memory, saturating truncation) or 0xFD (SIMD128) instruction.
pub fn xa_obj_wasm_pp_copy_prefixed(op: Val, xs: Val, acc: Val) -> Val {
    let sv = xa_obj_wasm_pp_uleb(xs, 0, 1);
    let sub = head(sv);
    let r = xa_obj_wasm_pp_copy_leb(xs, acc);
    if ((op == 252) && (sub <= 7)) {
        r
    } else if ((op == 252) && (sub == 8)) {
        let r2 = xa_obj_wasm_pp_copy_leb(head(r), tail(r));
        xa_obj_wasm_pp_copy_n(head(r2), 1, tail(r2))
    } else if ((op == 252) && (sub == 9)) {
        xa_obj_wasm_pp_copy_leb(head(r), tail(r))
    } else if ((op == 252) && (sub == 10)) {
        xa_obj_wasm_pp_copy_n(head(r), 2, tail(r))
    } else if ((op == 252) && (sub == 11)) {
        xa_obj_wasm_pp_copy_n(head(r), 1, tail(r))
    } else if (op == 253) {
        xa_obj_wasm_pp_copy_simd(sub, head(r), tail(r))
    } else {
        panic!("{}", concat("xa-obj-wasm: undecodable prefixed opcode ", op.to_string(), " ", sub.to_string()));
    }
}

/// Copy the immediates of opcode op (already consumed) from xs onto acc by its shape, returning (rest . acc).
pub fn xa_obj_wasm_pp_copy_imm(op: Val, xs: Val, acc: Val) -> Val {
    let sh = xa_obj_wasm_pp_shape(op);
    if (sh == 0) {
        cons(xs, acc)
    } else if (sh == 1) {
        xa_obj_wasm_pp_copy_leb(xs, acc)
    } else if (sh == 2) {
        xa_obj_wasm_pp_copy_lebs(xs, 2, acc)
    } else if (sh == 3) {
        xa_obj_wasm_pp_copy_n(xs, 1, acc)
    } else if ((sh == 4) || (sh == 8)) {
        xa_obj_wasm_pp_copy_n(xs, sh, acc)
    } else if (sh == 9) {
        xa_obj_wasm_pp_copy_lebs(xs, al_wrap((head(xa_obj_wasm_pp_uleb(xs, 0, 1)) + 2)), acc)
    } else if (sh >= 10) {
        xa_obj_wasm_pp_copy_prefixed(op, xs, acc)
    } else {
        panic!("{}", concat("xa-obj-wasm: undecodable opcode ", op.to_string()));
    }
}

/// Increment the integer count of key k in map m.
pub fn xa_obj_wasm_pp_inc(m: Val, k: Val) -> Val {
    let c = m.get(k);
    map_put(m, k, (if c.is_none() { 1 } else { al_wrap((c + 1)) }))
}

/// True when body stream item `x` is a zero-width `(dbg src)` marker.
pub fn xa_obj_wasm_pp_dbg_p(x: Val) -> Val {
    (pairp(x) && al_eq(head(x), sym("dbg")))
}

/// Strip leading `(dbg src)` markers from forward stream `xs` onto `acc`, returning `(rest . acc)`.
pub fn xa_obj_wasm_pp_skip_dbg(xs: Val, acc: Val) -> Val {
    if (pairp(xs) && al_truthy(&(xa_obj_wasm_pp_dbg_p(head(xs))))) {
        xa_obj_wasm_pp_skip_dbg(tail(xs), cons(head(xs), acc))
    } else {
        cons(xs, acc)
    }
}

/// Invert the top non-debug comparison opcode on reversed accumulator `acc`, preserving leading `(dbg src)` markers.
pub fn xa_obj_wasm_pp_inv_top(acc: Val) -> Val {
    xa_obj_wasm_pp_inv_top_loop(acc, None)
}

/// Inner loop of `xa-obj-wasm-pp-inv-top` collecting skipped `(dbg src)` markers in `ds`.
pub fn xa_obj_wasm_pp_inv_top_loop(acc: Val, ds: Val) -> Val {
    if (pairp(acc) && al_truthy(&(xa_obj_wasm_pp_dbg_p(head(acc))))) {
        xa_obj_wasm_pp_inv_top_loop(tail(acc), cons(head(acc), ds))
    } else {
        xa_obj_wasm_pp_revcat(ds, cons(xa_obj_wasm_pp_inv_cmp(head(acc)), tail(acc)))
    }
}

/// Drop the top non-debug opcode on reversed accumulator `acc`, preserving leading `(dbg src)` markers.
pub fn xa_obj_wasm_pp_drop_top(acc: Val) -> Val {
    xa_obj_wasm_pp_drop_top_loop(acc, None)
}

/// Inner loop of `xa-obj-wasm-pp-drop-top` collecting skipped `(dbg src)` markers in `ds`.
pub fn xa_obj_wasm_pp_drop_top_loop(acc: Val, ds: Val) -> Val {
    if (pairp(acc) && al_truthy(&(xa_obj_wasm_pp_dbg_p(head(acc))))) {
        xa_obj_wasm_pp_drop_top_loop(tail(acc), cons(head(acc), ds))
    } else {
        xa_obj_wasm_pp_revcat(ds, tail(acc))
    }
}

/// Scan local reads and writes, trap branches, and the last opcode before rewriting a forward body.
pub fn xa_obj_wasm_pp_scan(xs: Val, gets: Val, writes: Val, ntbr: Val, last: Val) -> Val {
    if xs.is_none() {
        vec![gets, writes, ntbr, last]
    } else if pairp(head(xs)) {
        if al_eq(head(head(xs)), sym("tbr")) {
            xa_obj_wasm_pp_scan(tail(xs), gets, writes, al_wrap((ntbr + 1)), -1)
        } else if al_eq(head(head(xs)), sym("dbg")) {
            xa_obj_wasm_pp_scan(tail(xs), gets, writes, ntbr, last)
        } else {
            panic!("{}", concat("xa-obj-wasm: unexpected body placeholder ", head(xs).to_string()));
        }
    } else if ((head(xs) >= 32) && (head(xs) <= 34)) {
        let r = xa_obj_wasm_pp_uleb(tail(xs), 0, 1);
        if (head(xs) == 32) {
            xa_obj_wasm_pp_scan(tail(r), xa_obj_wasm_pp_inc(gets, head(r)), writes, ntbr, 32)
        } else {
            xa_obj_wasm_pp_scan(tail(r), gets, xa_obj_wasm_pp_inc(writes, head(r)), ntbr, head(xs))
        }
    } else {
        xa_obj_wasm_pp_scan(head(xa_obj_wasm_pp_copy_imm(head(xs), tail(xs), None)), gets, writes, ntbr, head(xs))
    }
}

/// End of a straight-line region. Trap placeholders only side-exit; they cannot enter another region in this body.
pub fn xa_obj_wasm_pp_copy_barrier_p(op: Val) -> Val {
    ((op == 0) || (((op >= 2) && (op <= 15)) || ((op == 18) || ((op == 19) || (op == 25)))))
}

/// Recognize the second instruction of a local copy (skipping `(dbg src)` markers), keeping immediates out of the stream.
pub fn xa_obj_wasm_pp_copy_dst(xs: Val) -> Val {
    let s = head(xa_obj_wasm_pp_skip_dbg(xs, None));
    if (pairp(s) && (!pairp(head(s))) && (head(s) == 33)) {
        xa_obj_wasm_pp_uleb(tail(s), 0, 1)
    } else {
        None
    }
}

/// Find single-read, single-write copies whose use is in the same region and sees the original source version.
/// A write token changes even for a GC reload. This deliberately does not coalesce overlapping copy chains.
pub fn xa_obj_wasm_pp_copies(xs: Val, np: Val, gets: Val, writes: Val, versions: Val, pending: Val, copies: Val) -> Val {
    if xs.is_none() {
        copies
    } else if pairp(head(xs)) {
        xa_obj_wasm_pp_copies(tail(xs), np, gets, writes, versions, pending, copies)
    } else if (head(xs) == 32) {
        let r = xa_obj_wasm_pp_uleb(tail(xs), 0, 1);
        let v = head(r);
        let p = pending.get(v);
        let dst = (if p.is_none() { xa_obj_wasm_pp_copy_dst(tail(r)) } else { None });
        if ((!p.is_none()) && al_eq(tail(p), versions.get(head(p)))) {
            xa_obj_wasm_pp_copies(tail(r), np, gets, writes, versions, pending, map_put(copies, v, head(p)))
        } else if ((!dst.is_none()) &&
            (head(dst) >= np) &&
            (!(v == head(dst))) &&
            al_eq(gets.get(head(dst)), 1) &&
            al_eq(writes.get(head(dst)), 1)) {
            xa_obj_wasm_pp_copies(tail(dst), np, gets, writes, xa_obj_wasm_pp_inc(versions, head(dst)), map_put(pending, head(dst), cons(v, versions.get(v))), copies)
        } else {
            xa_obj_wasm_pp_copies(tail(r), np, gets, writes, versions, pending, copies)
        }
    } else if ((head(xs) == 33) || (head(xs) == 34)) {
        let r = xa_obj_wasm_pp_uleb(tail(xs), 0, 1);
        xa_obj_wasm_pp_copies(tail(r), np, gets, writes, xa_obj_wasm_pp_inc(versions, head(r)), pending, copies)
    } else {
        let rest = head(xa_obj_wasm_pp_copy_imm(head(xs), tail(xs), None));
        if al_truthy(&(xa_obj_wasm_pp_copy_barrier_p(head(xs)))) {
            xa_obj_wasm_pp_copies(rest, np, gets, writes, HashMap::new(), HashMap::new(), copies)
        } else {
            xa_obj_wasm_pp_copies(rest, np, gets, writes, versions, pending, copies)
        }
    }
}

/// Emit a pending `local.set` (pend >= 0) onto the reversed accumulator.
pub fn xa_obj_wasm_pp_flush(pend: Val, acc: Val) -> Val {
    if (pend < 0) {
        acc
    } else {
        xa_obj_wasm_pp_lop(33, pend, acc)
    }
}

/// Push a local.get/set/tee (op 32/33/34) of local v as a (loc op v) placeholder, renumbered by xa-obj-wasm-pp-fix.
pub fn xa_obj_wasm_pp_lop(op: Val, v: Val, acc: Val) -> Val {
    cons(vec![sym("loc"), op, v], acc)
}

/// Shift a branch label that leaves the body (label >= depth d) past the w wrapper blocks.
pub fn xa_obj_wasm_pp_lbl(v: Val, d: Val, w: Val) -> Val {
    if (v >= d) {
        al_wrap((v + w))
    } else {
        v
    }
}

/// Copy br_table's k remaining labels, shifted by xa-obj-wasm-pp-lbl, returning (rest . acc).
pub fn xa_obj_wasm_pp_brt(xs: Val, k: Val, d: Val, w: Val, acc: Val) -> Val {
    if (k <= 0) {
        cons(xs, acc)
    } else {
        let r = xa_obj_wasm_pp_uleb(xs, 0, 1);
        xa_obj_wasm_pp_brt(tail(r), al_wrap((k - 1)), d, w, xa_obj_wasm_uleb(xa_obj_wasm_pp_lbl(head(r), d, w), acc))
    }
}

/// Inverse of an integer comparison opcode (i32 and i64 eq/ne/lt/gt/le/ge, signed and unsigned), or -1.
pub fn xa_obj_wasm_pp_inv_cmp(op: Val) -> Val {
    if ((op == 70) || (op == 81)) {
        al_wrap((op + 1))
    } else if ((op == 71) || (op == 82)) {
        al_wrap((op - 1))
    } else if (((op >= 72) && (op <= 75)) || ((op >= 83) && (op <= 86))) {
        xa_obj_wasm_pp_inv_cmp_lo(op)
    } else if (((op >= 76) && (op <= 79)) || ((op >= 87) && (op <= 90))) {
        xa_obj_wasm_pp_inv_cmp_hi(op)
    } else {
        -1
    }
}

/// lt_s lt_u gt_s gt_u -> ge_s ge_u le_s le_u (i32 72..75 -> 78 79 76 77, i64 83..86 -> 89 90 87 88).
pub fn xa_obj_wasm_pp_inv_cmp_lo(op: Val) -> Val {
    let k = (if (op < 80) { al_wrap((op - 72)) } else { al_wrap((op - 83)) });
    let base = (if (op < 80) { 76 } else { 87 });
    al_wrap((base + (if (k == 0) { 2 } else { (if (k == 1) { 3 } else { (if (k == 2) { 0 } else { 1 }) }) })))
}

/// le_s le_u ge_s ge_u -> gt_s gt_u lt_s lt_u (i32 76..79 -> 74 75 72 73, i64 87..90 -> 85 86 83 84).
pub fn xa_obj_wasm_pp_inv_cmp_hi(op: Val) -> Val {
    let k = (if (op < 80) { al_wrap((op - 76)) } else { al_wrap((op - 87)) });
    let base = (if (op < 80) { 72 } else { 83 });
    al_wrap((base + (if (k == 0) { 2 } else { (if (k == 1) { 3 } else { (if (k == 2) { 0 } else { 1 }) }) })))
}

/// Swapped-operand equivalent of a commutative or flippable integer binary opcode (`op(b, a) == swap(op)(a, b)`), or -1.
pub fn xa_obj_wasm_pp_swap_binop(op: Val) -> Val {
    if ((op == 70) ||
        (op == 71) ||
        (op == 81) ||
        (op == 82) ||
        (op == 106) ||
        (op == 108) ||
        (op == 113) ||
        (op == 114) ||
        (op == 115) ||
        (op == 124) ||
        (op == 126) ||
        (op == 131) ||
        (op == 132) ||
        (op == 133)) {
        op
    } else if ((op == 72) ||
        (op == 73) ||
        (op == 76) ||
        (op == 77) ||
        (op == 83) ||
        (op == 84) ||
        (op == 87) ||
        (op == 88)) {
        al_wrap((op + 2))
    } else if ((op == 74) ||
        (op == 75) ||
        (op == 78) ||
        (op == 79) ||
        (op == 85) ||
        (op == 86) ||
        (op == 89) ||
        (op == 90)) {
        al_wrap((op - 2))
    } else {
        -1
    }
}

/// Collect the set of copy-source locals that have at least one copy alias in `copies`.
pub fn xa_obj_wasm_pp_aliased_srcs(ks: Val, copies: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        xa_obj_wasm_pp_aliased_srcs(tail(ks), copies, map_put(m, copies.get(head(ks)), true))
    }
}

/// Parse one pure push instruction (`i32.const`, `i64.const`, `global.get`, or `local.get != pend`) for set-push-get fusion.
/// Returns `(rest-after-push . emitted-rev-bytes)` or nil.
pub fn xa_obj_wasm_pp_simple_push(xs: Val, pend: Val, lp: Val) -> Val {
    if (xs.is_none() || pairp(head(xs))) {
        None
    } else {
        let op = head(xs);
        if ((op == 65) || (op == 66) || (op == 35)) {
            let r = xa_obj_wasm_pp_copy_imm(op, tail(xs), cons(op, None));
            cons(head(r), tail(r))
        } else if (op == 32) {
            let r = xa_obj_wasm_pp_uleb(tail(xs), 0, 1);
            let src = (nth(1, lp)).get(head(r));
            let u = (if src.is_none() { head(r) } else { src });
            if ((head(r) == pend) || (u == pend) || (!xa_obj_wasm_pp_copy_dst(tail(r)).is_none())) {
                None
            } else {
                cons(tail(r), xa_obj_wasm_pp_lop(32, u, None))
            }
        } else {
            None
        }
    }
}

/// Match `pend` (unaliased 1-use `local.set pend`) followed by `simple-push; local.get pend; comm/flip-binop`.
/// Rejects any `pend` with copy aliases (`nth 2 lp`) so eliding `local.set pend` can never break alias reads.
pub fn xa_obj_wasm_pp_match_spg(xs: Val, pend: Val, lp: Val) -> Val {
    if ((pend < 0) || (!(al_eq((nth(0, lp)).get(pend), 1))) || (!(((nth(2, lp)).get(pend)).is_none()))) {
        None
    } else {
        let p = xa_obj_wasm_pp_simple_push(xs, pend, lp);
        if p.is_none() {
            None
        } else {
            let sk1 = xa_obj_wasm_pp_skip_dbg(head(p), None);
            let r1 = head(sk1);
            if (pairp(r1) && (!pairp(head(r1))) && (head(r1) == 32)) {
                let g = xa_obj_wasm_pp_uleb(tail(r1), 0, 1);
                let sk2 = xa_obj_wasm_pp_skip_dbg(tail(g), tail(sk1));
                let r2 = head(sk2);
                if ((head(g) == pend) && pairp(r2) && (!pairp(head(r2)))) {
                    let sw = xa_obj_wasm_pp_swap_binop(head(r2));
                    if (sw >= 0) {
                        vec![tail(r2), sw, xa_obj_wasm_pp_revcat(reverse(tail(sk2)), tail(p))]
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// Rewrite a forward body into (body-rev . call-targets). `lp` holds `(gets copies aliased-srcs)`;
/// `lc` is 0 (none), 1 (last op was an invertible comparison), or 2 (last op was i64.extend_i32_{s,u}).
pub fn xa_obj_wasm_pp_rw(xs: Val, lp: Val, d: Val, w: Val, pend: Val, lc: Val, cs: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(xa_obj_wasm_pp_flush(pend, acc), cs)
    } else if pairp(head(xs)) {
        if al_eq(head(head(xs)), sym("dbg")) {
            xa_obj_wasm_pp_rw(tail(xs), lp, d, w, pend, lc, cs, cons(head(xs), acc))
        } else {
            xa_obj_wasm_pp_rw(tail(xs), lp, d, w, -1, 0, cs, xa_obj_wasm_br_if(al_wrap((d + al_wrap((w - 1)))), xa_obj_wasm_pp_flush(pend, acc)))
        }
    } else {
        let spg = xa_obj_wasm_pp_match_spg(xs, pend, lp);
        if (!spg.is_none()) {
            let sw = nth(1, spg);
            xa_obj_wasm_pp_rw(nth(0, spg), lp, d, w, -1, (if (xa_obj_wasm_pp_inv_cmp(sw) >= 0) { 1 } else { 0 }), cs, cons(sw, xa_obj_wasm_pp_revcat(reverse(nth(2, spg)), acc)))
        } else {
            let op = head(xs);
            if (op == 32) {
                let r = xa_obj_wasm_pp_uleb(tail(xs), 0, 1);
                let dst = xa_obj_wasm_pp_copy_dst(tail(r));
                let src = (nth(1, lp)).get(head(r));
                if ((!dst.is_none()) && al_eq((nth(1, lp)).get(head(dst)), head(r))) {
                    xa_obj_wasm_pp_rw(tail(dst), lp, d, w, pend, lc, cs, tail(xa_obj_wasm_pp_skip_dbg(tail(r), acc)))
                } else {
                    xa_obj_wasm_pp_rw_get(tail(r), (if src.is_none() { head(r) } else { src }), lp, d, w, pend, lc, cs, acc)
                }
            } else if ((op == 33) || (op == 34)) {
                xa_obj_wasm_pp_rw_set(op, xa_obj_wasm_pp_uleb(tail(xs), 0, 1), lp, d, w, pend, lc, cs, acc)
            } else if ((op == 69) && (lc == 1) && (pend < 0)) {
                xa_obj_wasm_pp_rw(tail(xs), lp, d, w, -1, 0, cs, xa_obj_wasm_pp_inv_top(acc))
            } else if ((op == 167) && (lc == 2) && (pend < 0)) {
                xa_obj_wasm_pp_rw(tail(xs), lp, d, w, -1, 0, cs, xa_obj_wasm_pp_drop_top(acc))
            } else {
                xa_obj_wasm_pp_rw_op(op, tail(xs), lp, d, w, cs, xa_obj_wasm_pp_flush(pend, acc))
            }
        }
    }
}

/// Elide write-only locals while preserving the producer and its stack effect.
pub fn xa_obj_wasm_pp_rw_set(op: Val, r: Val, lp: Val, d: Val, w: Val, pend: Val, lc: Val, cs: Val, acc: Val) -> Val {
    let v = head(r);
    let a = xa_obj_wasm_pp_flush(pend, acc);
    if (((nth(0, lp)).get(v)).is_none() && ((nth(2, lp)).get(v)).is_none()) {
        xa_obj_wasm_pp_rw(tail(r), lp, d, w, -1, 0, cs, (if (op == 33) { xa_obj_wasm_drop(a) } else { a }))
    } else if (op == 33) {
        xa_obj_wasm_pp_rw(tail(r), lp, d, w, v, (if (pend < 0) { lc } else { 0 }), cs, a)
    } else {
        xa_obj_wasm_pp_rw(tail(r), lp, d, w, -1, 0, cs, xa_obj_wasm_pp_lop(34, v, a))
    }
}

/// Fuse adjacent set/get of the same local, or elide both when no other read (direct or alias) can observe the store.
pub fn xa_obj_wasm_pp_rw_get(xs: Val, v: Val, lp: Val, d: Val, w: Val, pend: Val, lc: Val, cs: Val, acc: Val) -> Val {
    if (!(v == pend)) {
        xa_obj_wasm_pp_rw(xs, lp, d, w, -1, 0, cs, xa_obj_wasm_pp_lop(32, v, xa_obj_wasm_pp_flush(pend, acc)))
    } else if (al_eq((nth(0, lp)).get(v), 1) && ((nth(2, lp)).get(v)).is_none()) {
        xa_obj_wasm_pp_rw(xs, lp, d, w, -1, lc, cs, acc)
    } else {
        xa_obj_wasm_pp_rw(xs, lp, d, w, -1, 0, cs, xa_obj_wasm_pp_lop(34, v, acc))
    }
}

/// Rewrite one non-local instruction op (immediates in xs) for xa-obj-wasm-pp-rw.
pub fn xa_obj_wasm_pp_rw_op(op: Val, xs: Val, lp: Val, d: Val, w: Val, cs: Val, acc: Val) -> Val {
    if ((op == 12) || (op == 13)) {
        let r = xa_obj_wasm_pp_uleb(xs, 0, 1);
        xa_obj_wasm_pp_rw(tail(r), lp, d, w, -1, 0, cs, xa_obj_wasm_uleb(xa_obj_wasm_pp_lbl(head(r), d, w), cons(op, acc)))
    } else if (op == 14) {
        let r = xa_obj_wasm_pp_uleb(xs, 0, 1);
        let b = xa_obj_wasm_pp_brt(tail(r), al_wrap((head(r) + 1)), d, w, xa_obj_wasm_uleb(head(r), cons(op, acc)));
        xa_obj_wasm_pp_rw(head(b), lp, d, w, -1, 0, cs, tail(b))
    } else if ((op == 16) || (op == 18) || (op == 210)) {
        let r = xa_obj_wasm_pp_uleb(xs, 0, 1);
        xa_obj_wasm_pp_rw(tail(r), lp, d, w, -1, 0, cons(head(r), cs), cons(vec![sym("call"), op, head(r)], acc))
    } else {
        let r = xa_obj_wasm_pp_copy_imm(op, xs, cons(op, acc));
        let d2 = (if (((op >= 2) && (op <= 4)) || (op == 6)) { al_wrap((d + 1)) } else { (if (op == 11) { al_wrap((d - 1)) } else { d }) });
        let lc2 = (if (xa_obj_wasm_pp_inv_cmp(op) >= 0) { 1 } else { (if ((op == 172) || (op == 173)) { 2 } else { 0 }) });
        xa_obj_wasm_pp_rw(head(r), lp, d2, w, -1, lc2, cs, tail(r))
    }
}

/// Opcodes after which the operand stack is polymorphic (unreachable, br, br_table, return, the tail calls, throw).
pub fn xa_obj_wasm_pp_noreturn_p(op: Val) -> Val {
    (
        (op == 0) ||
        (
            (op == 8) ||
            ((op == 9) || ((op == 12) || ((op == 14) || ((op == 15) || ((op == 18) || (op == 19))))))
        )
    )
}

/// Post-process one forward body of a function with np parameters, declared locals (valtypes of indices np, np+1,
/// ...), result valtypes rv and trap function index trap-fn. Returns (list body-rev call-targets locals local-remap):
/// unused locals are dropped and the most used ones take the indices below 128 (one-byte LEB). A body that ends
/// reachable gets an inner result block plus `return` inside the trap block.
pub fn xa_obj_wasm_pp_body(body: Val, np: Val, locals: Val, rv: Val, trap_fn: Val) -> Val {
    let r = xa_obj_wasm_pp_body_rw(body, np, locals, rv, trap_fn);
    let lr = xa_obj_wasm_pp_relocal(head(r), np, locals);
    vec![head(r), tail(r), head(lr), tail(lr)]
}

/// Rewrite pass plus trap block wrapper of xa-obj-wasm-pp-body, returning (body-rev . call-targets).
pub fn xa_obj_wasm_pp_body_rw(body: Val, np: Val, locals: Val, rv: Val, trap_fn: Val) -> Val {
    let sc = xa_obj_wasm_pp_scan(body, HashMap::new(), HashMap::new(), 0, -1);
    let copies = if locals.is_none() {
        HashMap::new()
    } else {
        xa_obj_wasm_pp_copies(body, np, nth(0, sc), nth(1, sc), HashMap::new(), HashMap::new(), HashMap::new())
    };
    let ntbr = nth(2, sc);
    let w = (if (ntbr == 0) { 0 } else { (if al_truthy(&(xa_obj_wasm_pp_noreturn_p(nth(3, sc)))) { 1 } else { 2 }) });
    let mv_chk = if ((w == 2) && (!rv.is_none()) && (!tail(rv).is_none())) {
        panic!("{}", "wasm-pp: multi-value return unsupported in trap wrapper")
    } else {
        true
    };
    let pre = (if (w == 0) { None } else { (if (w == 1) { xa_obj_wasm_block(64, None) } else { xa_obj_wasm_block((if rv.is_none() { 64 } else { head(rv) }), xa_obj_wasm_block(64, None)) }) });
    let aliased = xa_obj_wasm_pp_aliased_srcs(map_keys(copies), copies, HashMap::new());
    let r = xa_obj_wasm_pp_rw(body, vec![nth(0, sc), copies, aliased], 0, w, -1, 0, None, pre);
    if (w == 0) {
        r
    } else {
        let tail_2 = if (w == 2) {
            xa_obj_wasm_end(xa_obj_wasm_return(xa_obj_wasm_end(head(r))))
        } else {
            xa_obj_wasm_end(head(r))
        };
        cons(xa_obj_wasm_unreachable(cons(vec![sym("call"), 16, trap_fn], tail_2)), cons(trap_fn, tail(r)))
    }
}

/// Use counts of the (loc op v) placeholders of a reversed body.
pub fn xa_obj_wasm_pp_lcount(rev: Val, m: Val) -> Val {
    if rev.is_none() {
        m
    } else if (pairp(head(rev)) && al_eq(head(head(rev)), sym("loc"))) {
        xa_obj_wasm_pp_lcount(tail(rev), xa_obj_wasm_pp_inc(m, nth(2, head(rev))))
    } else {
        xa_obj_wasm_pp_lcount(tail(rev), m)
    }
}

/// Sort entries (negated-count index valtype) of the used declared locals from index i.
pub fn xa_obj_wasm_pp_lents(ls: Val, i: Val, cnt: Val, acc: Val) -> Val {
    if ls.is_none() {
        reverse(acc)
    } else {
        let c = cnt.get(i);
        xa_obj_wasm_pp_lents(tail(ls), al_wrap((i + 1)), cnt, (if c.is_none() { acc } else { cons(vec![al_wrap((0 - c)), i, head(ls)], acc) }))
    }
}

/// Re-key entries (k index valtype) by valtype for grouping same-typed locals into one declaration run.
pub fn xa_obj_wasm_pp_bytype(es: Val, acc: Val) -> Val {
    if es.is_none() {
        reverse(acc)
    } else {
        xa_obj_wasm_pp_bytype(tail(es), cons(cons(nth(2, head(es)), head(es)), acc))
    }
}

/// Split a list after its first n elements: (prefix . rest).
pub fn xa_obj_wasm_pp_split(xs: Val, n: Val, acc: Val) -> Val {
    if (xs.is_none() || (n <= 0)) {
        cons(reverse(acc), xs)
    } else {
        xa_obj_wasm_pp_split(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))
    }
}

/// Assign indices from next to (type . (k index valtype)) entries: (locals-rev . remap).
pub fn xa_obj_wasm_pp_lassign(es: Val, next: Val, lacc: Val, m: Val) -> Val {
    if es.is_none() {
        cons(lacc, m)
    } else {
        let e = tail(head(es));
        xa_obj_wasm_pp_lassign(tail(es), al_wrap((next + 1)), cons(nth(2, e), lacc), map_put(m, nth(1, e), next))
    }
}

/// New local declarations and old -> new local index map: used locals only, the (128 - np) most used first (each
/// group sorted by valtype so declarations stay a few runs), parameters unchanged.
pub fn xa_obj_wasm_pp_relocal(rev: Val, np: Val, locals: Val) -> Val {
    let es = xa_air_ra_sort_car(xa_obj_wasm_pp_lents(locals, np, xa_obj_wasm_pp_lcount(rev, HashMap::new()), None));
    let sp = xa_obj_wasm_pp_split(es, al_wrap((128 - np)), None);
    let hot = xa_air_ra_sort_car(xa_obj_wasm_pp_bytype(head(sp), None));
    let cold = xa_air_ra_sort_car(xa_obj_wasm_pp_bytype(tail(sp), None));
    let a1 = xa_obj_wasm_pp_lassign(hot, np, None, HashMap::new());
    let a2 = xa_obj_wasm_pp_lassign(cold, al_wrap((np + xa_obj_wasm_len(hot))), head(a1), tail(a1));
    cons(reverse(head(a2)), tail(a2))
}

/// Turn a post-processed reversed body into forward bytes, renumbering (call op idx) placeholders through remap and
/// (loc op idx) placeholders through the local map lmap (indices it does not hold, the parameters, stay).
pub fn xa_obj_wasm_pp_fix(rev: Val, remap: Val, lmap: Val, out: Val) -> Val {
    if rev.is_none() {
        out
    } else if pairp(head(rev)) {
        let x = head(rev);
        if al_eq(head(x), sym("dbg")) {
            xa_obj_wasm_pp_fix(tail(rev), remap, lmap, out)
        } else {
            let v = nth(2, x);
            let n = if al_eq(head(x), sym("loc")) {
                {
                    let l = lmap.get(v);
                    if l.is_none() {
                        v
                    } else {
                        l
                    }
                }
            } else {
                remap.get(v)
            };
            xa_obj_wasm_pp_fix(tail(rev), remap, lmap, cons(nth(1, x), xa_obj_wasm_pp_revcat(xa_obj_wasm_uleb(n, None), out)))
        }
    } else {
        xa_obj_wasm_pp_fix(tail(rev), remap, lmap, cons(head(rev), out))
    }
}

/// Convert `(tail-len . src)` markers recorded from end-of-body into exact forward `(rel-off . src)` offsets.
pub fn xa_obj_wasm_pp_dbg_offs(ds: Val, total: Val, acc: Val) -> Val {
    if ds.is_none() {
        reverse(acc)
    } else {
        xa_obj_wasm_pp_dbg_offs(tail(ds), total, cons(cons(al_wrap((total - head(head(ds)))), tail(head(ds))), acc))
    }
}

/// Like `xa-obj-wasm-pp-fix`, returning `(list forward-bytes exact-dbg-rows (cons total-bytes local-uses-map))`
/// with zero `(dbg src)` markers left in bytes and exact `(op tlen-start tlen-end)` access spans per final local.
pub fn xa_obj_wasm_pp_fix_dbg(rev: Val, remap: Val, lmap: Val, out: Val, tlen: Val, ds: Val, luse: Val) -> Val {
    if rev.is_none() {
        vec![out, xa_obj_wasm_pp_dbg_offs(ds, tlen, None), cons(tlen, luse)]
    } else if pairp(head(rev)) {
        let x = head(rev);
        if al_eq(head(x), sym("dbg")) {
            xa_obj_wasm_pp_fix_dbg(tail(rev), remap, lmap, out, tlen, cons(cons(tlen, nth(1, x)), ds), luse)
        } else {
            let is_loc = al_eq(head(x), sym("loc"));
            let v = nth(2, x);
            let n = if al_truthy(&(is_loc)) {
                {
                    let l = lmap.get(v);
                    if l.is_none() {
                        v
                    } else {
                        l
                    }
                }
            } else {
                remap.get(v)
            };
            let ub = xa_obj_wasm_uleb(n, None);
            let tlen1 = al_wrap((tlen + al_wrap((1 + xa_obj_wasm_len(ub)))));
            let luse1 = if al_truthy(&(is_loc)) {
                map_put(luse, n, cons(vec![nth(1, x), tlen1, tlen], luse.get(n)))
            } else {
                luse
            };
            xa_obj_wasm_pp_fix_dbg(tail(rev), remap, lmap, cons(nth(1, x), xa_obj_wasm_pp_revcat(ub, out)), tlen1, ds, luse1)
        }
    } else {
        xa_obj_wasm_pp_fix_dbg(tail(rev), remap, lmap, cons(head(rev), out), al_wrap((tlen + 1)), ds, luse)
    }
}

/// Prepend the reverse of xs onto acc.
pub fn xa_obj_wasm_pp_revcat(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_obj_wasm_pp_revcat(tail(xs), cons(head(xs), acc))
    }
}

/// Map function index -> call targets of post-processed funcs (typeidx locals body-rev targets) starting at nimp.
pub fn xa_obj_wasm_pp_callmap(fs: Val, i: Val, m: Val) -> Val {
    if fs.is_none() {
        m
    } else {
        xa_obj_wasm_pp_callmap(tail(fs), al_wrap((i + 1)), map_put(m, i, nth(3, head(fs))))
    }
}

/// Mark every function index reachable from the worklist through the call map.
pub fn xa_obj_wasm_pp_reach(work: Val, cm: Val, seen: Val) -> Val {
    if work.is_none() {
        seen
    } else if (!seen.get(head(work)).is_none()) {
        xa_obj_wasm_pp_reach(tail(work), cm, seen)
    } else {
        xa_obj_wasm_pp_reach(xa_append_fast(cm.get(head(work)), tail(work)), cm, map_put(seen, head(work), true))
    }
}

/// Identity index map for the nimp imported functions.
pub fn xa_obj_wasm_pp_imp_map(i: Val, n: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        xa_obj_wasm_pp_imp_map(al_wrap((i + 1)), n, map_put(m, i, i))
    }
}

/// Assign consecutive new indices (from next) to the reachable functions, returning the old -> new map.
pub fn xa_obj_wasm_pp_renum(fs: Val, i: Val, next: Val, seen: Val, m: Val) -> Val {
    if fs.is_none() {
        m
    } else if seen.get(i).is_none() {
        xa_obj_wasm_pp_renum(tail(fs), al_wrap((i + 1)), next, seen, m)
    } else {
        xa_obj_wasm_pp_renum(tail(fs), al_wrap((i + 1)), al_wrap((next + 1)), seen, map_put(m, i, next))
    }
}

/// Final encoder funcs (typeidx locals body) of the reachable functions (typeidx locals body-rev targets local-map),
/// in index order.
pub fn xa_obj_wasm_pp_keep(fs: Val, i: Val, seen: Val, remap: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else if seen.get(i).is_none() {
        xa_obj_wasm_pp_keep(tail(fs), al_wrap((i + 1)), seen, remap, acc)
    } else {
        let f = head(fs);
        xa_obj_wasm_pp_keep(tail(fs), al_wrap((i + 1)), seen, remap, cons(vec![nth(0, f), nth(1, f), xa_obj_wasm_pp_fix(nth(2, f), remap, nth(4, f), None)], acc))
    }
}

/// Accumulate call-site counts of targets `ts` into `m`.
pub fn xa_obj_wasm_pp_add_calls(ts: Val, m: Val) -> Val {
    if ts.is_none() {
        m
    } else {
        xa_obj_wasm_pp_add_calls(tail(ts), xa_obj_wasm_pp_inc(m, head(ts)))
    }
}

/// Count total call occurrences to every function across all reachable bodies in `fs`.
pub fn xa_obj_wasm_pp_call_counts(fs: Val, i: Val, seen: Val, m: Val) -> Val {
    if fs.is_none() {
        m
    } else if seen.get(i).is_none() {
        xa_obj_wasm_pp_call_counts(tail(fs), al_wrap((i + 1)), seen, m)
    } else {
        xa_obj_wasm_pp_call_counts(tail(fs), al_wrap((i + 1)), seen, xa_obj_wasm_pp_add_calls(nth(3, head(fs)), m))
    }
}

/// Collect `(neg-call-count . (old-idx . fn-rec))` pairs for reachable functions so hot callees get 1-byte indices.
pub fn xa_obj_wasm_pp_hot_ents(fs: Val, i: Val, seen: Val, cnts: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else if seen.get(i).is_none() {
        xa_obj_wasm_pp_hot_ents(tail(fs), al_wrap((i + 1)), seen, cnts, acc)
    } else {
        let c = {
            let v = cnts.get(i);
            if v.is_none() {
                0
            } else {
                v
            }
        };
        xa_obj_wasm_pp_hot_ents(tail(fs), al_wrap((i + 1)), seen, cnts, cons(cons(al_wrap((0 - c)), cons(i, head(fs))), acc))
    }
}

/// Assign consecutive new indices from `next` to sorted `(neg-cnt . (old-idx . fn-rec))` entries.
pub fn xa_obj_wasm_pp_hot_renum(es: Val, next: Val, m: Val) -> Val {
    if es.is_none() {
        m
    } else {
        xa_obj_wasm_pp_hot_renum(tail(es), al_wrap((next + 1)), map_put(m, head(tail(head(es))), next))
    }
}

/// Materialize sorted surviving functions in their final index order, renumbering calls and locals.
pub fn xa_obj_wasm_pp_hot_keep(es: Val, remap: Val, acc: Val) -> Val {
    if es.is_none() {
        reverse(acc)
    } else {
        let f = tail(tail(head(es)));
        xa_obj_wasm_pp_hot_keep(tail(es), remap, cons(vec![nth(0, f), nth(1, f), xa_obj_wasm_pp_fix(nth(2, f), remap, nth(4, f), None)], acc))
    }
}

/// Compare two `(neg-cnt . (old-idx . fn-rec))` entries deterministically by `(neg-cnt, old-idx)` ascending.
pub fn xa_obj_wasm_pp_hot_lt(a: Val, b: Val) -> Val {
    ((head(a) < head(b)) || ((head(a) == head(b)) && (head(tail(a)) < head(tail(b)))))
}

/// Merge two sorted hot-entry lists preserving `(neg-cnt, old-idx)` order.
pub fn xa_obj_wasm_pp_hot_merge(a: Val, b: Val, acc: Val) -> Val {
    if a.is_none() {
        xa_obj_wasm_pp_revcat(b, acc)
    } else if b.is_none() {
        xa_obj_wasm_pp_revcat(a, acc)
    } else if al_truthy(&(xa_obj_wasm_pp_hot_lt(head(a), head(b)))) {
        xa_obj_wasm_pp_hot_merge(tail(a), b, cons(head(a), acc))
    } else {
        xa_obj_wasm_pp_hot_merge(a, tail(b), cons(head(b), acc))
    }
}

/// Wrap each entry as a 1-element sorted run for tail-recursive bottom-up merge sort.
pub fn xa_obj_wasm_pp_hot_runs(es: Val, acc: Val) -> Val {
    if es.is_none() {
        acc
    } else {
        xa_obj_wasm_pp_hot_runs(tail(es), cons(vec![head(es)], acc))
    }
}

/// Merge adjacent sorted run pairs in one tail-recursive pass.
pub fn xa_obj_wasm_pp_hot_pass(runs: Val, acc: Val) -> Val {
    if runs.is_none() {
        acc
    } else if tail(runs).is_none() {
        cons(head(runs), acc)
    } else {
        xa_obj_wasm_pp_hot_pass(tail(tail(runs)), cons(reverse(xa_obj_wasm_pp_hot_merge(head(runs), head(tail(runs)), None)), acc))
    }
}

/// Repeatedly merge sorted runs until one sorted list remains (100% tail-recursive, Stage-0 safe).
pub fn xa_obj_wasm_pp_hot_fold(runs: Val) -> Val {
    if runs.is_none() {
        None
    } else if tail(runs).is_none() {
        head(runs)
    } else {
        xa_obj_wasm_pp_hot_fold(xa_obj_wasm_pp_hot_pass(runs, None))
    }
}

/// Deterministic tail-recursive merge sort of `(neg-cnt . (old-idx . fn-rec))` by `(neg-cnt, old-idx)` ascending.
pub fn xa_obj_wasm_pp_sort_hot(es: Val) -> Val {
    xa_obj_wasm_pp_hot_fold(xa_obj_wasm_pp_hot_runs(es, None))
}

/// Drop every defined function that the roots (exported, table and start function indices) cannot reach. Returns
/// (funcs . remap): encoder funcs plus the old -> new function index map (imports keep their indices). When more
/// than 128 functions survive, sort by `(neg-call-count, old-index)` so hot callees take 1-byte LEB indices.
pub fn xa_obj_wasm_pp_shake(fs: Val, nimp: Val, roots: Val) -> Val {
    let seen = xa_obj_wasm_pp_reach(roots, xa_obj_wasm_pp_callmap(fs, nimp, HashMap::new()), HashMap::new());
    let imp_m = xa_obj_wasm_pp_imp_map(0, nimp, HashMap::new());
    if (al_wrap((nimp + seen.len())) <= 128) {
        let remap = xa_obj_wasm_pp_renum(fs, nimp, nimp, seen, imp_m);
        cons(xa_obj_wasm_pp_keep(fs, nimp, seen, remap, None), remap)
    } else {
        let cnts = xa_obj_wasm_pp_call_counts(fs, nimp, seen, HashMap::new());
        let sorted = xa_obj_wasm_pp_sort_hot(xa_obj_wasm_pp_hot_ents(fs, nimp, seen, cnts, None));
        let remap = xa_obj_wasm_pp_hot_renum(sorted, nimp, imp_m);
        cons(xa_obj_wasm_pp_hot_keep(sorted, remap, None), remap)
    }
}

/// Like `xa-obj-wasm-pp-keep`, returning `(list funcs-fwd exact-dbg-rows-fwd lmaps-fwd)`.
pub fn xa_obj_wasm_pp_keep_dbg(fs: Val, i: Val, seen: Val, remap: Val, acc: Val, dacc: Val, lacc: Val) -> Val {
    if fs.is_none() {
        vec![reverse(acc), reverse(dacc), reverse(lacc)]
    } else if seen.get(i).is_none() {
        xa_obj_wasm_pp_keep_dbg(tail(fs), al_wrap((i + 1)), seen, remap, acc, dacc, lacc)
    } else {
        let f = head(fs);
        let fxr = xa_obj_wasm_pp_fix_dbg(nth(2, f), remap, nth(4, f), None, 0, None, HashMap::new());
        xa_obj_wasm_pp_keep_dbg(tail(fs), al_wrap((i + 1)), seen, remap, cons(vec![nth(0, f), nth(1, f), nth(0, fxr)], acc), cons(nth(1, fxr), dacc), cons(cons(nth(4, f), nth(2, fxr)), lacc))
    }
}

/// Like `xa-obj-wasm-pp-hot-keep`, returning `(list funcs-fwd exact-dbg-rows-fwd lmaps-fwd)`.
pub fn xa_obj_wasm_pp_hot_keep_dbg(es: Val, remap: Val, acc: Val, dacc: Val, lacc: Val) -> Val {
    if es.is_none() {
        vec![reverse(acc), reverse(dacc), reverse(lacc)]
    } else {
        let f = tail(tail(head(es)));
        let fxr = xa_obj_wasm_pp_fix_dbg(nth(2, f), remap, nth(4, f), None, 0, None, HashMap::new());
        xa_obj_wasm_pp_hot_keep_dbg(tail(es), remap, cons(vec![nth(0, f), nth(1, f), nth(0, fxr)], acc), cons(nth(1, fxr), dacc), cons(cons(nth(4, f), nth(2, fxr)), lacc))
    }
}

/// Like `xa-obj-wasm-pp-shake`, returning `(list funcs remap exact-dbg-rows lmaps)` with exact post-shake byte offsets.
pub fn xa_obj_wasm_pp_shake_dbg(fs: Val, nimp: Val, roots: Val) -> Val {
    let seen = xa_obj_wasm_pp_reach(roots, xa_obj_wasm_pp_callmap(fs, nimp, HashMap::new()), HashMap::new());
    let imp_m = xa_obj_wasm_pp_imp_map(0, nimp, HashMap::new());
    if (al_wrap((nimp + seen.len())) <= 128) {
        let remap = xa_obj_wasm_pp_renum(fs, nimp, nimp, seen, imp_m);
        let kr = xa_obj_wasm_pp_keep_dbg(fs, nimp, seen, remap, None, None, None);
        vec![nth(0, kr), remap, nth(1, kr), nth(2, kr)]
    } else {
        let cnts = xa_obj_wasm_pp_call_counts(fs, nimp, seen, HashMap::new());
        let sorted = xa_obj_wasm_pp_sort_hot(xa_obj_wasm_pp_hot_ents(fs, nimp, seen, cnts, None));
        let remap = xa_obj_wasm_pp_hot_renum(sorted, nimp, imp_m);
        let kr = xa_obj_wasm_pp_hot_keep_dbg(sorted, remap, None, None, None);
        vec![nth(0, kr), remap, nth(1, kr), nth(2, kr)]
    }
}

/// Record per-user-function Wasm local map, local types, param types, `dbg-locals`, and `ipa-owner` on `mc` under `-g`.
pub fn xa_obj_wasm_rec_dbg_vmap(mc: Val, rt_p: Val, nm: Val, fn_: Val, fx: Val, pv: Val) -> Val {
    if (al_truthy(&(rt_p)) || (xa_be_wasm_o(mc, "dbg")).is_none()) {
        mc
    } else {
        let vm0 = mc.get("dbg-vmaps");
        let attrs = xa_air_fn_attrs(fn_);
        let dl = xa_air_v_get_attr(attrs, "dbg-locals");
        let ioa = xa_air_v_get_attr(attrs, "ipa-owner");
        let __th_1 = (if (pairp(ioa) && stringp(tail(ioa))) { tail(ioa) } else { None });
        let __th_2 = vec![fx.get("loc"), fx.get("lvt"), pv, (if pairp(dl) { tail(dl) } else { None }), __th_1];
        let __th_3 = map_put((if mapp(vm0) { vm0 } else { HashMap::new() }), nm.to_string(), __th_2);
        map_put(mc, "dbg-vmaps", __th_3)
    }
}

/// Map final user function index -> t for original user range `[i, end)` through `remap`.
// local
fn xa_obj_wasm_dw_user_set(i: Val, end: Val, remap: Val, m: Val) -> Val {
    if (i >= end) {
        m
    } else {
        let ni = remap.get(i);
        xa_obj_wasm_dw_user_set(al_wrap((i + 1)), end, remap, (if ni.is_none() { m } else { map_put(m, ni, true) }))
    }
}

/// Look up `(file . line)` for Wasm debug function name `nm` in source scan `lmap`.
// local
fn xa_obj_wasm_dw_fl(nm: Val, lmap: Val) -> Val {
    let k = xa_dw_line_key(nm);
    let h = lmap.get(nm);
    if h.is_none() {
        lmap.get(k)
    } else {
        h
    }
}

/// Build DWARF subprogram records `(list name file line low sz stmts lmap luse disp-name)` for resolved user functions.
// local
fn xa_obj_wasm_dw_subs(spans: Val, names: Val, drows: Val, lmaps: Val, user_set: Val, lmap: Val, dbg_vmaps: Val, idx: Val, acc: Val) -> Val {
    if spans.is_none() {
        reverse(acc)
    } else {
        let sp = head(spans);
        let low = head(sp);
        let sz = tail(sp);
        let nm = (if pairp(names) { head(names) } else { None });
        let stmts = (if pairp(drows) { head(drows) } else { None });
        let lm_rec = (if pairp(lmaps) { head(lmaps) } else { None });
        let lm = (if pairp(lm_rec) { head(lm_rec) } else { None });
        let luse = (if pairp(lm_rec) { tail(lm_rec) } else { None });
        let vmr = (if (stringp(nm) && mapp(dbg_vmaps)) { dbg_vmaps.get(nm) } else { None });
        let own = (if (vecp(vmr) && (vmr.len() > 4) && stringp(al_at(vmr, 4))) { al_at(vmr, 4) } else { None });
        let dnm = (if stringp(own) { own } else { (if stringp(nm) { xa_dw_strip_twin(nm) } else { nm }) });
        let fl = if ((!user_set.get(idx).is_none()) && stringp(dnm) && (sz > 0)) {
            xa_obj_wasm_dw_fl(dnm, lmap)
        } else {
            None
        };
        xa_obj_wasm_dw_subs(tail(spans), (if pairp(names) { tail(names) } else { None }), (if pairp(drows) { tail(drows) } else { None }), (if pairp(lmaps) { tail(lmaps) } else { None }), user_set, lmap, dbg_vmaps, al_wrap((idx + 1)), if fl.is_none() {
            acc
        } else {
            cons(vec![nm, head(fl), tail(fl), low, sz, stmts, lm, luse, dnm], acc)
        })
    }
}

/// Compute `(cons min-low max-end)` across subprogram records `subs`.
// local
fn xa_obj_wasm_dw_bounds(subs: Val, lo: Val, hi: Val) -> Val {
    if subs.is_none() {
        cons(lo, hi)
    } else {
        let s = head(subs);
        let a = nth(3, s);
        let b = al_wrap((a + nth(4, s)));
        xa_obj_wasm_dw_bounds(tail(subs), (if (a < lo) { a } else { lo }), (if (b > hi) { b } else { hi }))
    }
}

/// DWARF v4 `.debug_abbrev` for WebAssembly (`addr_size = 4`, params/locals via `DW_OP_WASM_location`, inlines, structs).
// local
fn xa_obj_wasm_dw_abbrev() -> Val {
    xa_dwc_bytes(
        reverse(
            vec![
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
}

/// Encode `DW_OP_WASM_location 0x00 <uleb128 idx>, DW_OP_stack_value` as a `DW_FORM_exprloc` byte string.
// local
fn xa_obj_wasm_dw_loc_expr(idx: Val) -> Val {
    let e = xa_dw_join(vec![xa_dw_u8(237), xa_dw_u8(0), xa_dw_uleb(idx), xa_dw_u8(159)]);
    concat(xa_dw_uleb(e.len()), e)
}

/// Emit one Wasm DWARF base type (abbrev 4) into `st`, returning `(bytes . st1)`.
// local
fn xa_obj_wasm_dw_one_bt(name: Val, enc: Val, sz: Val, st: Val) -> Val {
    let sr = xa_dw_strtab_add(name, st);
    cons(xa_dw_join(vec![xa_dw_u8(4), xa_dw_u32(head(sr)), xa_dw_u8(enc), xa_dw_u8(sz)]), tail(sr))
}

/// Emit the four Wasm base types (`aln_value`, `i64`, `f64`, `b1`) from CU offset `off`: `#(bytes ty-map st1)`.
// local
fn xa_obj_wasm_dw_base_types(off: Val, st: Val) -> Val {
    let r0 = xa_obj_wasm_dw_one_bt("aln_value", 5, 8, st);
    let o1 = al_wrap((off + 7));
    let r1 = xa_obj_wasm_dw_one_bt("i64", 5, 8, tail(r0));
    let o2 = al_wrap((o1 + 7));
    let r2 = xa_obj_wasm_dw_one_bt("f64", 4, 8, tail(r1));
    let o3 = al_wrap((o2 + 7));
    let r3 = xa_obj_wasm_dw_one_bt("b1", 2, 1, tail(r2));
    let tm = map_put(map_put(map_put(map_put(HashMap::new(), "val", off), "i64", o1), "f64", o2), "b1", o3);
    vec![xa_dw_join(vec![head(r0), head(r1), head(r2), head(r3)]), tm, tail(r3)]
}

/// Emit Wasm `DW_TAG_member` DIEs (abbrev 11) for struct fields `fs`: `(bytes . st1)`.
// local
fn xa_obj_wasm_dw_members(fs: Val, ty_map: Val, st: Val, parts: Val) -> Val {
    if fs.is_none() {
        cons(xa_dw_join(reverse(parts)), st)
    } else {
        let f = head(fs);
        let sr = xa_dw_strtab_add(al_at(f, 0), st);
        let t0 = ty_map.get(al_at(f, 1));
        let ty = (if numberp(t0) { t0 } else { ty_map.get("val") });
        let die = xa_dw_join(vec![xa_dw_u8(11), xa_dw_u32(head(sr)), xa_dw_u32(ty), xa_dw_uleb(al_at(f, 2))]);
        xa_obj_wasm_dw_members(tail(fs), ty_map, tail(sr), cons(die, parts))
    }
}

/// Emit Wasm `DW_TAG_structure_type` + `DW_TAG_member` + `DW_TAG_pointer_type` DIEs: `#(bytes ty-map1 st1)`.
// local
fn xa_obj_wasm_dw_structs(specs: Val, ty_map: Val, off: Val, st: Val, parts: Val) -> Val {
    if specs.is_none() {
        vec![xa_dw_join(reverse(parts)), ty_map, st]
    } else {
        let sp = head(specs);
        let sr = xa_dw_strtab_add(al_at(sp, 0), st);
        let head_2 = xa_dw_join(vec![xa_dw_u8(10), xa_dw_u32(head(sr)), xa_dw_uleb(al_at(sp, 2))]);
        let mr = xa_obj_wasm_dw_members(al_at(sp, 3), ty_map, tail(sr), None);
        let sdie = xa_dw_join(vec![head_2, head(mr), xa_dw_u8(0)]);
        let slen = sdie.len();
        let poff = al_wrap((off + slen));
        let pdie = xa_dw_join(vec![xa_dw_u8(12), xa_dw_u8(4), xa_dw_u32(off)]);
        let tlen = al_wrap((slen + pdie.len()));
        xa_obj_wasm_dw_structs(tail(specs), map_put(ty_map, al_at(sp, 1), poff), al_wrap((off + tlen)), tail(mr), cons(pdie, cons(sdie, parts)))
    }
}

/// Emit Wasm abstract `DW_TAG_subprogram` DIEs (abbrev 7) for inlined `callees`: `#(bytes abs-map st1)`.
// local
fn xa_obj_wasm_dw_abs_subs(callees: Val, lmap: Val, off: Val, st: Val, parts: Val, m: Val) -> Val {
    if callees.is_none() {
        vec![xa_dw_join(reverse(parts)), m, st]
    } else {
        let nm = head(callees);
        let fl = (if mapp(lmap) { xa_dw_get2(lmap, nm, xa_dw_line_key(nm)) } else { None });
        let file = (if pairp(fl) { head(fl) } else { 1 });
        let line = (if pairp(fl) { tail(fl) } else { 1 });
        let sr = xa_dw_strtab_add(nm, st);
        let die = xa_dw_join(vec![xa_dw_u8(7), xa_dw_u32(head(sr)), xa_dw_uleb(file), xa_dw_uleb(line), xa_dw_u8(1)]);
        xa_obj_wasm_dw_abs_subs(tail(callees), lmap, al_wrap((off + die.len())), tail(sr), cons(die, parts), map_put(m, nm, off))
    }
}

/// Build `#(abs-lo abs-hi chain)` segments for inline tree construction from one Wasm function's `(rel-off . src)` rows.
// local
fn xa_obj_wasm_dw_inl_segs(stmts: Val, low: Val, sz: Val, acc: Val) -> Val {
    if stmts.is_none() {
        reverse(acc)
    } else {
        let r = head(stmts);
        let rest = tail(stmts);
        let ro = head(r);
        let ch = xa_dws_src_chain(tail(r));
        let nxt = (if (pairp(rest) && (head(head(rest)) < sz)) { head(head(rest)) } else { sz });
        xa_obj_wasm_dw_inl_segs(rest, low, sz, if ((ro >= 0) && (ro < nxt)) {
            cons(vec![al_wrap((low + ro)), al_wrap((low + nxt)), ch], acc)
        } else {
            acc
        })
    }
}

/// Build map `sub-low -> inline-tree-nodes` across all Wasm user subprograms `subs`.
// local
fn xa_obj_wasm_dw_inlm(subs: Val, m: Val) -> Val {
    if subs.is_none() {
        m
    } else {
        let s = head(subs);
        let low = nth(3, s);
        let segs = xa_obj_wasm_dw_inl_segs(nth(5, s), low, nth(4, s), None);
        let nodes = (if segs.is_none() { None } else { xa_dws_inl_build_level(segs, 0, None) });
        xa_obj_wasm_dw_inlm(tail(subs), (if nodes.is_none() { m } else { map_put(m, low, nodes) }))
    }
}

/// Mutual helper for nested Wasm `DW_TAG_inlined_subroutine` DIEs (32-bit `low_pc` / `high_pc`).
// local
fn xa_obj_wasm_dw_inl_dies_kids(kids: Val, abs_map: Val) -> Val {
    xa_obj_wasm_dw_inl_dies(kids, abs_map, None)
}

/// Encode Wasm `DW_TAG_inlined_subroutine` DIEs (abbrevs 8/9, 32-bit PCs) for inline tree `nodes`.
// local
fn xa_obj_wasm_dw_inl_dies(nodes: Val, abs_map: Val, acc: Val) -> Val {
    if nodes.is_none() {
        xa_dw_join(reverse(acc))
    } else {
        let nd = head(nodes);
        let aoff = abs_map.get(al_at(nd, 0));
        let kids = al_at(nd, 5);
        let cf = (if (al_at(nd, 1) > 0) { al_at(nd, 1) } else { 1 });
        let cl = (if (al_at(nd, 2) > 0) { al_at(nd, 2) } else { 1 });
        let lo = al_at(nd, 3);
        let hi = al_at(nd, 4);
        if ((!numberp(aoff)) || (lo >= hi)) {
            xa_obj_wasm_dw_inl_dies(tail(nodes), abs_map, acc)
        } else {
            xa_obj_wasm_dw_inl_dies(tail(nodes), abs_map, cons(
                if kids.is_none() {
                    xa_dw_join(
                        vec![
                            xa_dw_u8(8),
                            xa_dw_u32(aoff),
                            xa_dw_u32(lo),
                            xa_dw_u32(al_wrap((hi - lo))),
                            xa_dw_uleb(cf),
                            xa_dw_uleb(cl)
                        ]
                    )
                } else {
                    xa_dw_join(
                        vec![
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
                },
                acc
            ))
        }
    }
}

/// Emit Wasm `DW_TAG_formal_parameter` DIEs (abbrev 5) for parameter names `pnames` at Wasm locals `k..`: `(bytes . st1)`.
/// Wasm32 Alien values are 64-bit tagged `i64` words (or unboxed `f64`), so parameters stay typed `aln_value`/`f64`
/// to match the Wasm local's exact width while compound `DW_TAG_structure_type` DIEs live in the CU.
// local
fn xa_obj_wasm_dw_param_dies(pnames: Val, pv: Val, k: Val, ty_map: Val, st: Val, acc: Val) -> Val {
    if (pnames.is_none() || pv.is_none()) {
        cons(xa_dw_join(reverse(acc)), st)
    } else {
        let sr = xa_dw_strtab_add(head(pnames), st);
        let tk = (if (head(pv) == 124) { "f64" } else { "val" });
        let t0 = ty_map.get(tk);
        let ty = (if numberp(t0) { t0 } else { ty_map.get("val") });
        let die = xa_dw_join(vec![xa_dw_u8(5), xa_dw_u32(head(sr)), xa_dw_u32(ty), xa_obj_wasm_dw_loc_expr(k)]);
        xa_obj_wasm_dw_param_dies(tail(pnames), tail(pv), al_wrap((k + 1)), ty_map, tail(sr), cons(die, acc))
    }
}

/// Map AIR/Wasm local type `vty` and Wasm value type `lvt` to a DWARF type-map key.
// local
fn xa_obj_wasm_dw_vty(vty: Val, lvt: Val) -> Val {
    if ((vty == "f64") || (lvt == "f64")) {
        "f64"
    } else if ((vty == "i64") || (lvt == "i64")) {
        "i64"
    } else if ((vty == "b1") || (lvt == "b1")) {
        "b1"
    } else {
        "val"
    }
}

/// Earliest statement relative offset `ro` in `stmts` matching `(f . l)` within `[0, sz)`, or nil.
// local
fn xa_obj_wasm_dw_decl_rel(stmts: Val, f: Val, l: Val, sz: Val) -> Val {
    if stmts.is_none() {
        None
    } else {
        let r = head(stmts);
        let ro = head(r);
        let src = tail(r);
        if ((ro >= 0) && (ro < sz) && (xa_dws_src_file(src) == f) && (xa_dws_src_line(src) == l)) {
            ro
        } else {
            xa_obj_wasm_dw_decl_rel(tail(stmts), f, l, sz)
        }
    }
}

/// Count defining `local.set` (33) / `local.tee` (34) records in `recs`.
// local
fn xa_obj_wasm_dw_def_count(recs: Val, cnt: Val) -> Val {
    if recs.is_none() {
        cnt
    } else {
        let op = nth(0, head(recs));
        xa_obj_wasm_dw_def_count(tail(recs), (if ((op == 33) || (op == 34)) { al_wrap((cnt + 1)) } else { cnt }))
    }
}

/// Extract `(list def-end last-end next-redef-start-or-nil)` for the first definition of a Wasm local at/after
/// `min-rel` in ascending `(op tlen1 tlen)` records `recs`, stopping before any subsequent redefinition (slot reuse).
// local
fn xa_obj_wasm_dw_lspan_from(recs: Val, total: Val, min_rel: Val, def_end: Val, last_end: Val) -> Val {
    if recs.is_none() {
        if numberp(def_end) {
            vec![def_end, last_end, None]
        } else {
            None
        }
    } else {
        let r = head(recs);
        let op = nth(0, r);
        let ost = al_wrap((total - nth(1, r)));
        let oend = al_wrap((total - nth(2, r)));
        let is_def = ((op == 33) || (op == 34));
        if def_end.is_none() {
            if (al_truthy(&(is_def)) && (ost >= min_rel)) {
                xa_obj_wasm_dw_lspan_from(tail(recs), total, min_rel, oend, oend)
            } else {
                xa_obj_wasm_dw_lspan_from(tail(recs), total, min_rel, None, None)
            }
        } else if al_truthy(&(is_def)) {
            vec![def_end, last_end, ost]
        } else {
            xa_obj_wasm_dw_lspan_from(tail(recs), total, min_rel, def_end, oend)
        }
    }
}

/// Earliest statement offset `ro` in `stmts` at/after `bound` (strictly after when `strict`) within `sz`, else `sz`.
// local
fn xa_obj_wasm_dw_next_stmt(stmts: Val, bound: Val, strict: Val, sz: Val) -> Val {
    if stmts.is_none() {
        sz
    } else {
        let ro = head(head(stmts));
        if ((ro <= sz) && al_truthy(&((if al_truthy(&(strict)) { (ro > bound) } else { (ro >= bound) })))) {
            ro
        } else {
            xa_obj_wasm_dw_next_stmt(tail(stmts), bound, strict, sz)
        }
    }
}

/// Clamp upper relative bound `hi` before any instruction in `recs` starting at/after `bound`.
// local
fn xa_obj_wasm_dw_clamp_recs(recs: Val, total: Val, bound: Val, strict: Val, hi: Val) -> Val {
    if recs.is_none() {
        hi
    } else {
        let ost = al_wrap((total - nth(1, head(recs))));
        if ((ost < hi) &&
            al_truthy(&((if al_truthy(&(strict)) { (ost > bound) } else { (ost >= bound) })))) {
            xa_obj_wasm_dw_clamp_recs(tail(recs), total, bound, strict, ost)
        } else {
            xa_obj_wasm_dw_clamp_recs(tail(recs), total, bound, strict, hi)
        }
    }
}

/// Clamp `hi` before any post-inner access to another local (outer or sibling) sharing the same source name.
// local
fn xa_obj_wasm_dw_clamp_others(fins: Val, fin: Val, luse_m: Val, total: Val, bound: Val, strict: Val, hi: Val) -> Val {
    if fins.is_none() {
        hi
    } else {
        let ofin = head(fins);
        let hi1 = if (ofin == fin) {
            hi
        } else {
            xa_obj_wasm_dw_clamp_recs(luse_m.get(ofin), total, bound, strict, hi)
        };
        xa_obj_wasm_dw_clamp_others(tail(fins), fin, luse_m, total, bound, strict, hi1)
    }
}

/// Compute exact non-overlapping `[lo-rel, hi-rel)` lexical-block span for shadowed local `fin` declared at `(f . l)`,
/// handling Wasm local-slot reuse across siblings and failing closed (nil) when unanchorable.
// local
fn xa_obj_wasm_dw_shadow_span(fin: Val, f: Val, l: Val, same_fins: Val, luse: Val, stmts: Val, sz: Val) -> Val {
    if ((!pairp(luse)) || (!mapp(tail(luse)))) {
        None
    } else {
        let total = head(luse);
        let luse_m = tail(luse);
        let recs = luse_m.get(fin);
        let drel = xa_obj_wasm_dw_decl_rel(stmts, f, l, sz);
        let min_rel = (if numberp(drel) { drel } else { (if (xa_obj_wasm_dw_def_count(recs, 0) == 1) { 0 } else { -1 }) });
        if (min_rel < 0) {
            None
        } else {
            let sp = xa_obj_wasm_dw_lspan_from(recs, total, min_rel, None, None);
            if sp.is_none() {
                None
            } else {
                let def_end = nth(0, sp);
                let last_end = nth(1, sp);
                let redef = nth(2, sp);
                let strict = (last_end == def_end);
                let hi0 = xa_obj_wasm_dw_next_stmt(stmts, last_end, strict, sz);
                let hi1 = (if (numberp(redef) && (redef < hi0)) { redef } else { hi0 });
                let hi = xa_obj_wasm_dw_clamp_others(same_fins, fin, luse_m, total, last_end, strict, hi1);
                if ((def_end >= 0) && (hi > def_end) && (hi <= sz)) {
                    cons(def_end, hi)
                } else {
                    None
                }
            }
        }
    }
}

/// Look up final Wasm local index for `dbg-locals` entry `d`, falling back to its slot-4 unboxed/alias SSA var.
// local
fn xa_obj_wasm_dw_resolve_fin(d: Val, vmap: Val, lmap: Val, np: Val) -> Val {
    let s0 = al_at(d, 2);
    let p0 = (if mapp(vmap) { vmap.get(s0) } else { None });
    let f0 = (if (!numberp(p0)) { None } else { (if (p0 < np) { p0 } else { (if mapp(lmap) { lmap.get(p0) } else { None }) }) });
    if (!f0.is_none()) {
        cons(f0, s0)
    } else if (d.len() > 4) {
        let s1 = al_at(d, 4);
        let p1 = (if (stringp(s1) && mapp(vmap)) { vmap.get(s1) } else { None });
        let f1 = (if (!numberp(p1)) { None } else { (if (p1 < np) { p1 } else { (if mapp(lmap) { lmap.get(p1) } else { None }) }) });
        if f1.is_none() {
            None
        } else {
            cons(f1, s1)
        }
    } else {
        None
    }
}

/// Collect `var-name -> list-of-final-local-indices` across all live entries of `dlocs`.
// local
fn xa_obj_wasm_dw_name_fins(dlocs: Val, vmap: Val, lmap: Val, np: Val, m: Val) -> Val {
    if dlocs.is_none() {
        m
    } else {
        let d = head(dlocs);
        let vnm = al_at(d, 0);
        let rf = xa_obj_wasm_dw_resolve_fin(d, vmap, lmap, np);
        xa_obj_wasm_dw_name_fins(tail(dlocs), vmap, lmap, np, (if rf.is_none() { m } else { map_put(m, vnm, cons(head(rf), m.get(vnm))) }))
    }
}

/// Collect `(lo . hi)` PC ranges of all emitted top-level `DW_TAG_inlined_subroutine` sibling DIEs in `nodes`.
// local
fn xa_obj_wasm_dw_inl_ranges(nodes: Val, abs_map: Val, acc: Val) -> Val {
    if nodes.is_none() {
        acc
    } else {
        let nd = head(nodes);
        let aoff = abs_map.get(al_at(nd, 0));
        let lo = al_at(nd, 3);
        let hi = al_at(nd, 4);
        xa_obj_wasm_dw_inl_ranges(tail(nodes), abs_map, (if (numberp(aoff) && (lo < hi)) { cons(cons(lo, hi), acc) } else { acc }))
    }
}

/// True when `[lo, hi)` overlaps any `(rlo . rhi)` interval in `ranges`.
// local
fn xa_obj_wasm_dw_overlaps_p(lo: Val, hi: Val, ranges: Val) -> Val {
    if ranges.is_none() {
        None
    } else if ((lo < tail(head(ranges))) && (head(head(ranges)) < hi)) {
        true
    } else {
        xa_obj_wasm_dw_overlaps_p(lo, hi, tail(ranges))
    }
}

/// Insert `(lo hi vdie)` into lexical-block groups `blks` (list of `(lo hi . rev-vdies)`): merge on exact `(lo, hi)`
/// match, fail closed (drop) if `[lo, hi)` overlaps `inl-ranges` or any distinct group in `blks`.
// local
fn xa_obj_wasm_dw_blk_add_eq(lo: Val, hi: Val, vdie: Val, blks: Val, acc: Val) -> Val {
    if blks.is_none() {
        None
    } else if ((nth(0, head(blks)) == lo) && (nth(1, head(blks)) == hi)) {
        xa_rev_prepend(acc, cons(cons(lo, cons(hi, cons(vdie, tail(tail(head(blks)))))), tail(blks)))
    } else {
        xa_obj_wasm_dw_blk_add_eq(lo, hi, vdie, tail(blks), cons(head(blks), acc))
    }
}

/// True when `[lo, hi)` overlaps any group `(glo ghi . _)` in `blks`.
// local
fn xa_obj_wasm_dw_blk_overlaps_p(lo: Val, hi: Val, blks: Val) -> Val {
    if blks.is_none() {
        None
    } else if ((lo < nth(1, head(blks))) && (nth(0, head(blks)) < hi)) {
        true
    } else {
        xa_obj_wasm_dw_blk_overlaps_p(lo, hi, tail(blks))
    }
}

/// Encode grouped `DW_TAG_lexical_block` DIEs (abbrev 13) in `blks` into bytes.
// local
fn xa_obj_wasm_dw_emit_blks(blks: Val, acc: Val) -> Val {
    if blks.is_none() {
        xa_dw_join(reverse(acc))
    } else {
        let b = head(blks);
        let lo = nth(0, b);
        let hi = nth(1, b);
        let vs = xa_dw_join(reverse(tail(tail(b))));
        xa_obj_wasm_dw_emit_blks(tail(blks), cons(
            xa_dw_join(vec![xa_dw_u8(13), xa_dw_u32(lo), xa_dw_u32(al_wrap((hi - lo))), vs, xa_dw_u8(0)]),
            acc
        ))
    }
}

/// Emit Wasm `DW_TAG_variable` DIEs (abbrev 6) for live `dbg-locals` entries `dlocs`, grouping shadowed inner
/// bindings into disjoint PC-scoped `DW_TAG_lexical_block` DIEs (abbrev 13) that never overlap sibling blocks
/// or `DW_TAG_inlined_subroutine` ranges `inl-ranges`: `(bytes . st1)`.
// local
fn xa_obj_wasm_dw_var_dies(dlocs: Val, vmap: Val, lvt: Val, lmap: Val, luse: Val, np: Val, ty_map: Val, stmts: Val, low: Val, sz: Val, name_fins: Val, inl_ranges: Val, seen: Val, st: Val, acc: Val, blks: Val) -> Val {
    if dlocs.is_none() {
        cons(xa_dw_join(vec![xa_dw_join(reverse(acc)), xa_obj_wasm_dw_emit_blks(reverse(blks), None)]), st)
    } else {
        let d = head(dlocs);
        let vnm = al_at(d, 0);
        let dsrc = al_at(d, 1);
        let rf = xa_obj_wasm_dw_resolve_fin(d, vmap, lmap, np);
        let fin = (if rf.is_none() { None } else { head(rf) });
        let ssa = (if rf.is_none() { al_at(d, 2) } else { tail(rf) });
        let vty = if ((!rf.is_none()) && (!(ssa == al_at(d, 2))) && (d.len() > 5)) {
            al_at(d, 5)
        } else {
            al_at(d, 3)
        };
        if fin.is_none() {
            xa_obj_wasm_dw_var_dies(tail(dlocs), vmap, lvt, lmap, luse, np, ty_map, stmts, low, sz, name_fins, inl_ranges, seen, st, acc, blks)
        } else {
            let f0 = (if numberp(dsrc) { xa_dws_src_file(dsrc) } else { 1 });
            let l0 = (if numberp(dsrc) { xa_dws_src_line(dsrc) } else { 1 });
            let f = (if (f0 > 0) { f0 } else { 1 });
            let l = (if (l0 > 0) { l0 } else { 1 });
            let shad_p = seen.contains_key(vnm);
            let sp = if (al_truthy(&(shad_p)) && (sz > 0)) {
                xa_obj_wasm_dw_shadow_span(fin, f, l, name_fins.get(vnm), luse, stmts, sz)
            } else {
                None
            };
            let abs_lo = (if sp.is_none() { 0 } else { al_wrap((low + head(sp))) });
            let abs_hi = (if sp.is_none() { 0 } else { al_wrap((low + tail(sp))) });
            if (al_truthy(&(shad_p)) &&
                (sp.is_none() || al_truthy(&(xa_obj_wasm_dw_overlaps_p(abs_lo, abs_hi, inl_ranges))))) {
                xa_obj_wasm_dw_var_dies(tail(dlocs), vmap, lvt, lmap, luse, np, ty_map, stmts, low, sz, name_fins, inl_ranges, seen, st, acc, blks)
            } else {
                let sr = xa_dw_strtab_add(vnm, st);
                let tk = xa_obj_wasm_dw_vty(vty, (if mapp(lvt) { lvt.get(ssa) } else { None }));
                let t0 = ty_map.get(tk);
                let ty = (if numberp(t0) { t0 } else { ty_map.get("val") });
                let vdie = xa_dw_join(
                    vec![
                        xa_dw_u8(6),
                        xa_dw_u32(head(sr)),
                        xa_dw_uleb(f),
                        xa_dw_uleb(l),
                        xa_dw_u32(ty),
                        xa_obj_wasm_dw_loc_expr(fin)
                    ]
                );
                if (!al_truthy(&(shad_p))) {
                    xa_obj_wasm_dw_var_dies(tail(dlocs), vmap, lvt, lmap, luse, np, ty_map, stmts, low, sz, name_fins, inl_ranges, map_put(seen, vnm, true), tail(sr), cons(vdie, acc), blks)
                } else {
                    let merged = xa_obj_wasm_dw_blk_add_eq(abs_lo, abs_hi, vdie, blks, None);
                    if (!merged.is_none()) {
                        xa_obj_wasm_dw_var_dies(tail(dlocs), vmap, lvt, lmap, luse, np, ty_map, stmts, low, sz, name_fins, inl_ranges, seen, tail(sr), acc, merged)
                    } else if al_truthy(&(xa_obj_wasm_dw_blk_overlaps_p(abs_lo, abs_hi, blks))) {
                        xa_obj_wasm_dw_var_dies(tail(dlocs), vmap, lvt, lmap, luse, np, ty_map, stmts, low, sz, name_fins, inl_ranges, seen, st, acc, blks)
                    } else {
                        xa_obj_wasm_dw_var_dies(tail(dlocs), vmap, lvt, lmap, luse, np, ty_map, stmts, low, sz, name_fins, inl_ranges, seen, tail(sr), acc, cons(vec![abs_lo, abs_hi, vdie], blks))
                    }
                }
            }
        }
    }
}

/// Encode all Wasm `DW_TAG_subprogram` DIEs (with params, locals and inlined children): `(bytes-list . st1)`.
// local
fn xa_obj_wasm_dw_sub_dies(subs: Val, funs: Val, ftypes: Val, dbg_vmaps: Val, inlm: Val, ty_map: Val, abs_map: Val, st: Val, acc: Val) -> Val {
    if subs.is_none() {
        cons(reverse(acc), st)
    } else {
        let s = head(subs);
        let nm = nth(0, s);
        let low = nth(3, s);
        let sz = nth(4, s);
        let stmts = nth(5, s);
        let lmap = nth(6, s);
        let luse = nth(7, s);
        let dnm = (if stringp(nth(8, s)) { nth(8, s) } else { nm });
        let sr = xa_dw_strtab_add(dnm, st);
        let vmr = (if mapp(dbg_vmaps) { dbg_vmaps.get(nm) } else { None });
        let pv = (if vecp(vmr) { al_at(vmr, 2) } else { None });
        let np = xa_list_len(pv);
        let pnames = (if ((!funs.is_none()) && (np > 0)) { xa_dwl_params(xa_sb_get_val(dnm, funs)) } else { None });
        let pr = if pnames.is_none() {
            cons("", tail(sr))
        } else {
            xa_obj_wasm_dw_param_dies(pnames, pv, 0, ty_map, tail(sr), None)
        };
        let inls = (if mapp(inlm) { inlm.get(low) } else { None });
        let inl_ranges = (if inls.is_none() { None } else { xa_obj_wasm_dw_inl_ranges(inls, abs_map, None) });
        let dlocs = (if (vecp(vmr) && (vmr.len() > 3)) { al_at(vmr, 3) } else { None });
        let nfins = if dlocs.is_none() {
            None
        } else {
            xa_obj_wasm_dw_name_fins(dlocs, al_at(vmr, 0), lmap, np, HashMap::new())
        };
        let vr = if dlocs.is_none() {
            cons("", tail(pr))
        } else {
            xa_obj_wasm_dw_var_dies(dlocs, al_at(vmr, 0), al_at(vmr, 1), lmap, luse, np, ty_map, stmts, low, sz, nfins, inl_ranges, HashMap::new(), tail(pr), None, None)
        };
        let ib = (if inls.is_none() { "" } else { xa_obj_wasm_dw_inl_dies(inls, abs_map, None) });
        let kids = xa_dw_join(vec![head(pr), head(vr), ib]);
        let has_kids = (kids.len() > 0);
        let die = if al_truthy(&(has_kids)) {
            xa_dw_join(
                vec![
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
        } else {
            xa_dw_join(
                vec![
                    xa_dw_u8(2),
                    xa_dw_u32(head(sr)),
                    xa_dw_u32(nth(1, s)),
                    xa_dw_u32(nth(2, s)),
                    xa_dw_u32(low),
                    xa_dw_u32(sz)
                ]
            )
        };
        xa_obj_wasm_dw_sub_dies(tail(subs), funs, ftypes, dbg_vmaps, inlm, ty_map, abs_map, tail(vr), cons(die, acc))
    }
}

/// Emit statement-level `.debug_line` opcodes for one Wasm subprogram's exact `(rel-off . src)` list.
// local
fn xa_obj_wasm_dw_line_stmts(stmts: Val, sz: Val, cur_rel: Val, cur_file: Val, cur_line: Val, acc: Val) -> Val {
    if stmts.is_none() {
        cons(cur_rel, acc)
    } else {
        let r = head(stmts);
        let ro = head(r);
        let src = tail(r);
        let f = xa_dws_src_file(src);
        let l = xa_dws_src_line(src);
        if ((ro <= cur_rel) || (ro >= sz) || (f <= 0) || (l <= 0) || ((f == cur_file) && (l == cur_line))) {
            xa_obj_wasm_dw_line_stmts(tail(stmts), sz, cur_rel, cur_file, cur_line, acc)
        } else {
            let a1 = (if (f == cur_file) { acc } else { cons(xa_dw_uleb(f), cons(xa_dw_u8(4), acc)) });
            let a2 = if (l == cur_line) {
                a1
            } else {
                cons(xa_dw_sleb(al_wrap((l - cur_line))), cons(xa_dw_u8(3), a1))
            };
            let a3 = cons(xa_dw_u8(1), cons(xa_dw_uleb(al_wrap((ro - cur_rel))), cons(xa_dw_u8(2), a2)));
            xa_obj_wasm_dw_line_stmts(tail(stmts), sz, ro, f, l, a3)
        }
    }
}

/// Emit `.debug_line` sequences for all Wasm user subprograms `subs` (`addr_size = 4`, Code-section-relative PCs).
// local
fn xa_obj_wasm_dw_line_seqs(subs: Val, acc: Val) -> Val {
    if subs.is_none() {
        xa_dw_join(reverse(acc))
    } else {
        let s = head(subs);
        let f = nth(1, s);
        let l = nth(2, s);
        let low = nth(3, s);
        let sz = nth(4, s);
        let stmts = nth(5, s);
        let a0 = cons(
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
        );
        let sr = xa_obj_wasm_dw_line_stmts(stmts, sz, 0, f, l, a0);
        let a1 = cons(
            xa_dw_u8(1),
            cons(
                xa_dw_u8(1),
                cons(xa_dw_u8(0), cons(xa_dw_uleb(al_wrap((sz - head(sr)))), cons(xa_dw_u8(2), tail(sr))))
            )
        );
        xa_obj_wasm_dw_line_seqs(tail(subs), a1)
    }
}

/// Build DWARF v4 `.debug_line` payload for Wasm user subprograms `subs` and source file list `usrcs`.
// local
fn xa_obj_wasm_dw_line(subs: Val, usrcs: Val) -> Val {
    let files = (if usrcs.is_none() { vec!["<alien>"] } else { usrcs });
    let pro = xa_dw_join(
        vec![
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
    );
    let prog = xa_obj_wasm_dw_line_seqs(subs, None);
    let ulen = al_wrap((al_wrap((6 + pro.len())) + prog.len()));
    xa_dw_join(vec![xa_dw_u32(ulen), xa_dw_u16(4), xa_dw_u32(pro.len()), pro, prog])
}

/// Build WebAssembly DWARF v4 custom sections (`.debug_abbrev`, `.debug_info`, `.debug_line`, `.debug_str`)
/// with formal parameters, locals (`DW_OP_WASM_location`), inlined subroutines, and struct/ADT DIEs.
// !caps: (!fs-ro !try)
pub fn xa_obj_wasm_dwarf_customs(funcs: Val, all_names: Val, dbg_rows: Val, dbg_lmaps: Val, nimp: Val, u_start: Val, u_end: Val, remap: Val, dbg: Val, cmod: Val, dbg_vmaps: Val) -> Val {
    if dbg.is_none() {
        None
    } else {
        let disp = xa_dw_display(dbg);
        let cdir = al_at(disp, 0);
        let usrcs = al_at(disp, 1);
        let scan = xa_dw_scan_sources(nth(1, dbg));
        let lmap = al_at(scan, 0);
        let structs = xa_dw_scan_structs(nth(1, dbg));
        let spans = xa_obj_wasm_code_spans(funcs);
        let kept = xa_be_wasm_keep_names(all_names, 0, remap, None);
        let fnames = xa_be_wasm_drop_n(kept, nimp);
        let uset = xa_obj_wasm_dw_user_set(u_start, u_end, remap, HashMap::new());
        let subs = xa_obj_wasm_dw_subs(spans, fnames, dbg_rows, dbg_lmaps, uset, lmap, dbg_vmaps, nimp, None);
        let bnds = (if subs.is_none() { cons(0, 0) } else { xa_obj_wasm_dw_bounds(subs, nth(3, head(subs)), 0) });
        let cu_lo = head(bnds);
        let cu_sz = al_wrap((tail(bnds) - cu_lo));
        let p0 = xa_dw_strtab_add(xa_dw_producer(), xa_dw_strtab_new());
        let p1 = xa_dw_strtab_add((if pairp(usrcs) { head(usrcs) } else { "<alien>" }), tail(p0));
        let p2 = xa_dw_strtab_add(cdir, tail(p1));
        let cu_die = xa_dw_join(
            vec![
                xa_dw_u8(1),
                xa_dw_u32(head(p0)),
                xa_dw_u16(xa_dw_lang()),
                xa_dw_u32(head(p1)),
                xa_dw_u32(head(p2)),
                xa_dw_u32(0),
                xa_dw_u32(cu_lo),
                xa_dw_u32(cu_sz)
            ]
        );
        let off0 = al_wrap((11 + cu_die.len()));
        let bt = xa_obj_wasm_dw_base_types(off0, tail(p2));
        let off1 = al_wrap((off0 + (al_at(bt, 0)).len()));
        let st_ty = if structs.is_none() {
            vec!["", al_at(bt, 1), al_at(bt, 2)]
        } else {
            xa_obj_wasm_dw_structs(structs, al_at(bt, 1), off1, al_at(bt, 2), None)
        };
        let off2 = al_wrap((off1 + (al_at(st_ty, 0)).len()));
        let inlm = xa_obj_wasm_dw_inlm(subs, HashMap::new());
        let callees = if (inlm.len() > 0) {
            xa_dw_all_inl_callees(xa_dwc_isort(map_keys(inlm)), inlm, HashMap::new(), None)
        } else {
            None
        };
        let ab = if callees.is_none() {
            vec!["", HashMap::new(), al_at(st_ty, 2)]
        } else {
            xa_obj_wasm_dw_abs_subs(callees, lmap, off2, al_at(st_ty, 2), None, HashMap::new())
        };
        let funs = (if cmod.is_none() { None } else { xa_cmod_xcmfuns(cmod) });
        let tt = (if cmod.is_none() { None } else { xa_cmod_typtbl(cmod) });
        let ftypes = (if pairp(tt) { head(tt) } else { None });
        let sd = xa_obj_wasm_dw_sub_dies(subs, funs, ftypes, dbg_vmaps, inlm, al_at(st_ty, 1), al_at(ab, 1), al_at(ab, 2), None);
        let body = xa_dw_join(
            cons(
                cu_die,
                cons(
                    al_at(bt, 0),
                    cons(al_at(st_ty, 0), cons(al_at(ab, 0), xa_append_fast(head(sd), vec![xa_dw_u8(0)])))
                )
            )
        );
        let info = xa_dw_join(vec![xa_dw_u32(al_wrap((7 + body.len()))), xa_dw_u16(4), xa_dw_u32(0), xa_dw_u8(4), body]);
        let abbrev = xa_obj_wasm_dw_abbrev();
        let line = xa_obj_wasm_dw_line(subs, usrcs);
        let dstr = xa_dw_strtab_bytes(tail(sd));
        vec![
            vec![".debug_abbrev", abbrev],
            vec![".debug_info", info],
            vec![".debug_line", line],
            vec![".debug_str", dstr]
        ]
    }
}

/// Mark signature indices referenced by surviving functions or imports.
pub fn xa_obj_wasm_pp_type_uses(recs: Val, col: Val, m: Val) -> Val {
    if recs.is_none() {
        m
    } else {
        xa_obj_wasm_pp_type_uses(tail(recs), col, map_put(m, nth(col, head(recs)), true))
    }
}

/// Retain live signatures, recording the old-to-new index map in declaration order.
pub fn xa_obj_wasm_pp_type_plan(types: Val, uses: Val, i: Val, j: Val, m: Val, acc: Val) -> Val {
    if types.is_none() {
        cons(reverse(acc), m)
    } else if (!uses.contains_key(i)) {
        xa_obj_wasm_pp_type_plan(tail(types), uses, al_wrap((i + 1)), j, m, acc)
    } else {
        xa_obj_wasm_pp_type_plan(tail(types), uses, al_wrap((i + 1)), al_wrap((j + 1)), map_put(m, i, j), cons(head(types), acc))
    }
}

/// Rewrite imports or defined functions, preserving all non-signature fields.
pub fn xa_obj_wasm_pp_type_recs(recs: Val, imports_p: Val, m: Val, acc: Val) -> Val {
    if recs.is_none() {
        reverse(acc)
    } else {
        let r = head(recs);
        xa_obj_wasm_pp_type_recs(tail(recs), imports_p, m, cons(
            if al_truthy(&(imports_p)) {
                vec![head(r), nth(1, r), m.get(nth(2, r))]
            } else {
                cons(m.get(head(r)), tail(r))
            },
            acc
        ))
    }
}

/// Compact backend signatures after shaking; call_indirect and tags reserve indices 0 and 1.
pub fn xa_obj_wasm_pp_types(types: Val, imports: Val, funcs: Val) -> Val {
    let uses = xa_obj_wasm_pp_type_uses(imports, 2, xa_obj_wasm_pp_type_uses(funcs, 0, map_put(map_put(HashMap::new(), 0, true), 1, true)));
    let plan = xa_obj_wasm_pp_type_plan(types, uses, 0, 0, HashMap::new(), None);
    vec![
        head(plan),
        xa_obj_wasm_pp_type_recs(imports, true, tail(plan), None),
        xa_obj_wasm_pp_type_recs(funcs, None, tail(plan), None)
    ]
}

/// Forward bytes of one post-processed body (all locals parameters) with identity call numbering (trap function 7).
pub fn xa_obj_wasm_pp_run(body: Val, rv: Val) -> Val {
    let r = xa_obj_wasm_pp_body(body, 64, None, rv, 7);
    xa_obj_wasm_pp_fix(nth(0, r), xa_obj_wasm_pp_imp_map(0, 16, HashMap::new()), nth(3, r), None)
}

/// Post-processed (typeidx locals body-rev targets local-map) record of a parameterless body for the shake cases.
pub fn xa_obj_wasm_pp_rec(body: Val) -> Val {
    let r = xa_obj_wasm_pp_body(body, 0, None, None, 0);
    vec![0, None, nth(0, r), nth(1, r), nth(3, r)]
}

/// Name of each failing post-pass case among (name got want) triples.
pub fn xa_obj_wasm_pp_check(cases: Val, acc: Val) -> Val {
    if cases.is_none() {
        reverse(acc)
    } else if (nth(1, head(cases)) == nth(2, head(cases))) {
        xa_obj_wasm_pp_check(tail(cases), acc)
    } else {
        xa_obj_wasm_pp_check(tail(cases), cons(nth(0, head(cases)), acc))
    }
}

/// Post-pass regression cases: tee/elision, immediates that look like local ops, compare inversion, trap branch
/// depths with label shifting (one and two wrapper blocks) and dead-function shaking with call renumbering.
pub fn xa_obj_wasm_pp_selftest() -> Val {
    let tbr = vec![sym("tbr")];
    let sh = xa_obj_wasm_pp_shake(vec![
        xa_obj_wasm_pp_rec(vec![16, 3]),
        xa_obj_wasm_pp_rec(vec![16, 1]),
        xa_obj_wasm_pp_rec(vec![16, 0])
    ], 1, vec![1]);
    let rl = xa_obj_wasm_pp_body(vec![32, 3, 32, 3, 124, 32, 2, 26, 34, 0, 26], 1, vec![126, 127, 126, 126], None, 0);
    let ts = xa_obj_wasm_pp_types(vec![sym("closure"), sym("tag"), sym("dead"), sym("live")], vec![vec!["env", "f", 3]], vec![vec![3, None, None]]);
    xa_obj_wasm_pp_check(vec![
        vec![
            "tee-and-elide",
            xa_obj_wasm_pp_run(vec![32, 0, 33, 1, 32, 1, 32, 1, 124, 33, 2, 32, 2, 26], None),
            vec![32, 0, 34, 1, 32, 1, 124, 26]
        ],
        vec![
            "immediates",
            xa_obj_wasm_pp_run(vec![66, 33, 32, 33, 33, 33, 32, 5, 65, 161, 33, 26], None),
            vec![66, 33, 32, 33, 33, 33, 32, 5, 65, 161, 33, 26]
        ],
        vec![
            "cmp-invert",
            xa_obj_wasm_pp_run(vec![32, 0, 32, 1, 81, 33, 2, 32, 2, 69, 13, 0], None),
            vec![32, 0, 32, 1, 82, 13, 0]
        ],
        vec![
            "cmp-keep",
            xa_obj_wasm_pp_run(vec![32, 0, 32, 1, 81, 33, 2, 32, 2, 69, 32, 2, 26], None),
            vec![32, 0, 32, 1, 81, 34, 2, 69, 32, 2, 26]
        ],
        vec![
            "trap-depth",
            xa_obj_wasm_pp_run(vec![2, 64, 65, 1, tbr, 12, 1, 65, 0, 14, 1, 0, 1, 11, 0], None),
            vec![2, 64, 2, 64, 65, 1, 13, 1, 12, 2, 65, 0, 14, 1, 0, 2, 11, 0, 11, 16, 7, 0]
        ],
        vec![
            "trap-result",
            xa_obj_wasm_pp_run(vec![65, 1, tbr, 66, 5], vec![126]),
            vec![2, 64, 2, 126, 65, 1, 13, 1, 66, 5, 11, 15, 11, 16, 7, 0]
        ],
        vec!["shake-funcs", xa_list_len(head(sh)), 2],
        vec!["shake-calls", nth(2, head(head(sh))), vec![16, 2]],
        vec!["shake-import", nth(2, nth(1, head(sh))), vec![16, 0]],
        vec!["shake-dead", tail(sh).get(2), None],
        vec![
            "compact-types-keeps-implicit-indices",
            ts,
            vec![
                vec![sym("closure"), sym("tag"), sym("live")],
                vec![vec!["env", "f", 2]],
                vec![vec![2, None, None]]
            ]
        ],
        vec!["relocal-decls", nth(2, rl), vec![126, 127]],
        vec![
            "relocal-body",
            xa_obj_wasm_pp_fix(nth(0, rl), HashMap::new(), nth(3, rl), None),
            vec![32, 1, 32, 1, 124, 32, 2, 26, 26]
        ],
        vec![
            "spg-add",
            xa_obj_wasm_pp_run(vec![32, 0, 33, 1, 66, 5, 32, 1, 124, 26], None),
            vec![32, 0, 66, 5, 124, 26]
        ],
        vec![
            "spg-lt-flip",
            xa_obj_wasm_pp_run(vec![32, 0, 33, 1, 32, 2, 32, 1, 83, 69, 26], None),
            vec![32, 0, 32, 2, 87, 26]
        ],
        vec![
            "spg-i32-add",
            xa_obj_wasm_pp_run(vec![32, 0, 33, 1, 65, 5, 32, 1, 106, 26], None),
            vec![32, 0, 65, 5, 106, 26]
        ],
        vec![
            "spg-i32-lt-flip",
            xa_obj_wasm_pp_run(vec![32, 0, 33, 1, 32, 2, 32, 1, 72, 69, 26], None),
            vec![32, 0, 32, 2, 76, 26]
        ],
        vec![
            "spg-neg-two-reads",
            xa_obj_wasm_pp_run(vec![32, 0, 33, 1, 66, 5, 32, 1, 124, 32, 1, 124, 26], None),
            vec![32, 0, 33, 1, 66, 5, 32, 1, 124, 32, 1, 124, 26]
        ],
        vec![
            "spg-neg-push-pend",
            xa_obj_wasm_pp_run(vec![32, 0, 33, 1, 32, 1, 32, 1, 124, 26], None),
            vec![32, 0, 34, 1, 32, 1, 124, 26]
        ],
        vec![
            "spg-neg-sub",
            xa_obj_wasm_pp_run(vec![32, 0, 33, 1, 66, 5, 32, 1, 125, 26], None),
            vec![32, 0, 33, 1, 66, 5, 32, 1, 125, 26]
        ],
        vec![
            "spg-neg-tee",
            xa_obj_wasm_pp_run(vec![32, 0, 33, 1, 66, 5, 34, 2, 32, 1, 124, 32, 2, 124, 26], None),
            vec![32, 0, 33, 1, 66, 5, 34, 2, 32, 1, 124, 32, 2, 124, 26]
        ],
        vec![
            "simd-const",
            xa_obj_wasm_pp_run(vec![253, 12, 33, 0, 32, 0, 34, 1, 33, 1, 32, 1, 33, 2, 32, 2, 34, 3, 26], None),
            vec![253, 12, 33, 0, 32, 0, 34, 1, 33, 1, 32, 1, 33, 2, 32, 2, 34, 3, 26]
        ],
        vec![
            "simd-lane",
            xa_obj_wasm_pp_run(vec![32, 0, 253, 27, 32, 33, 1, 32, 1, 26], None),
            vec![32, 0, 253, 27, 32, 26]
        ],
        vec![
            "simd-wide-sub",
            xa_obj_wasm_pp_run(vec![32, 0, 32, 1, 253, 174, 1, 33, 2, 32, 2, 26], None),
            vec![32, 0, 32, 1, 253, 174, 1, 26]
        ],
        vec![
            "simd-memarg",
            xa_obj_wasm_pp_run(vec![32, 0, 253, 0, 4, 33, 33, 1, 32, 1, 26], None),
            vec![32, 0, 253, 0, 4, 33, 26]
        ],
        vec![
            "simd-load-lane",
            xa_obj_wasm_pp_run(vec![32, 0, 32, 1, 253, 84, 0, 0, 32, 33, 2, 32, 2, 26], None),
            vec![32, 0, 32, 1, 253, 84, 0, 0, 32, 26]
        ],
        vec![
            "shake-ref-func",
            nth(
                2,
                head(head(xa_obj_wasm_pp_shake(vec![
                    xa_obj_wasm_pp_rec(vec![210, 3, 26]),
                    xa_obj_wasm_pp_rec(vec![16, 1]),
                    xa_obj_wasm_pp_rec(vec![16, 0])
                ], 1, vec![1])))
            ),
            vec![210, 2, 26]
        ]
    ], None)
}

/// Inspect copy rewrites before local renumbering so test bodies can refer to stable local indices.
pub fn xa_obj_wasm_pp_copy_test(body: Val) -> Val {
    let r = xa_obj_wasm_pp_body_rw(body, 1, vec![126, 126], None, 7);
    xa_obj_wasm_pp_fix(head(r), xa_obj_wasm_pp_imp_map(0, 16, HashMap::new()), HashMap::new(), None)
}

/// Pin the single-use optimization and its guards against changed sources, branch joins, GC reloads and chains.
pub fn xa_obj_wasm_pp_copy_selftest() -> Val {
    let modified = vec![32, 0, 33, 1, 66, 5, 34, 0, 26, 32, 1, 26];
    let branch = vec![32, 0, 33, 1, 65, 1, 4, 64, 66, 5, 33, 0, 11, 32, 1, 26];
    let reload = vec![32, 0, 33, 1, 16, 3, 65, 0, 41, 3, 0, 33, 1, 32, 1, 26];
    let twice = vec![32, 0, 33, 1, 1, 32, 1, 32, 1, 124, 26];
    let spg_alias = vec![32, 0, 66, 1, 124, 33, 1, 32, 1, 33, 2, 66, 5, 32, 2, 124, 26];
    let spg_alias2 = vec![32, 0, 66, 1, 124, 33, 1, 32, 1, 33, 2, 66, 5, 32, 2, 124, 32, 1, 124, 26];
    xa_obj_wasm_pp_check(vec![
        vec!["copy-single", xa_obj_wasm_pp_copy_test(vec![32, 0, 33, 1, 1, 32, 1, 26]), vec![1, 32, 0, 26]],
        vec!["copy-tee-modified", xa_obj_wasm_pp_copy_test(modified), modified],
        vec!["copy-branch-boundary", xa_obj_wasm_pp_copy_test(branch), branch],
        vec![
            "copy-gc-reload",
            xa_obj_wasm_pp_copy_test(reload),
            vec![32, 0, 33, 1, 16, 3, 65, 0, 41, 3, 0, 26]
        ],
        vec!["copy-two-reads", xa_obj_wasm_pp_copy_test(twice), twice],
        vec![
            "copy-chain",
            xa_obj_wasm_pp_copy_test(vec![32, 0, 33, 1, 1, 32, 1, 33, 2, 1, 66, 5, 33, 0, 32, 2, 26]),
            vec![1, 32, 0, 33, 2, 1, 66, 5, 33, 0, 32, 2, 26]
        ],
        vec![
            "spg-neg-aliased",
            xa_obj_wasm_pp_copy_test(spg_alias),
            vec![32, 0, 66, 1, 124, 33, 1, 66, 5, 32, 1, 124, 26]
        ],
        vec![
            "spg-neg-aliased-extra",
            xa_obj_wasm_pp_copy_test(spg_alias2),
            vec![32, 0, 66, 1, 124, 33, 1, 66, 5, 32, 1, 124, 32, 1, 124, 26]
        ]
    ], None)
}

/// Verify memory-import binary encoding (alone, alongside function imports, and >256 MiB max pages).
pub fn xa_obj_wasm_mem_import_selftest() -> Val {
    let only_mem = xa_obj_wasm_emit(vec![cons(sym("mem-import"), vec!["env", "memory", 16, 4096])]);
    let with_fn = xa_obj_wasm_emit(vec![
        cons(sym("types"), vec![vec![None, None]]),
        cons(sym("imports"), vec![vec!["env", "p", 0]]),
        cons(sym("mem-import"), vec!["env", "memory", 64, 32768])
    ]);
    let big_def = xa_obj_wasm_emit(vec![cons(sym("memory"), vec![16, 65536])]);
    xa_obj_wasm_pp_check(vec![
        vec![
            "mem-import-only",
            only_mem,
            vec![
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
        vec![
            "mem-import-with-fn",
            with_fn,
            vec![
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
        vec!["mem-def-65536", big_def, vec![0, 97, 115, 109, 1, 0, 0, 0, 5, 6, 1, 1, 16, 128, 128, 4]]
    ], None)
}

/// CLI entry (`alien-compiler --call xa-obj-wasm-pp-selftest-cli`) failing unless every post-pass case passes.
// !caps: !io
pub fn xa_obj_wasm_pp_selftest_cli() -> Val {
    let bad = xa_append_fast(
        xa_obj_wasm_pp_selftest(),
        xa_append_fast(xa_obj_wasm_pp_copy_selftest(), xa_obj_wasm_mem_import_selftest())
    );
    if bad.is_none() {
        print("[PASS] wasm body post-pass self-test (38 cases)");
        0
    } else {
        panic!("{}", concat("wasm body post-pass self-test failed: ", format_sexp(bad)));
    }
}

/// Build a small module exercising every section and the tail-call, br_table, memory and EH encoders.
pub fn xa_obj_wasm_selftest_spec() -> Val {
    let i64_2 = xa_obj_wasm_i64();
    let i32 = xa_obj_wasm_i32();
    let b0 = {
        let __th_1 = None;
        let __th_2 = xa_obj_wasm_i64_const(0, __th_1);
        let __th_3 = xa_obj_wasm_local_set(1, __th_2);
        let __th_4 = xa_obj_wasm_block(64, __th_3);
        let __th_5 = xa_obj_wasm_loop(64, __th_4);
        let __th_6 = xa_obj_wasm_local_get(0, __th_5);
        let __th_7 = xa_obj_wasm_op(80, __th_6);
        let __th_8 = xa_obj_wasm_br_if(1, __th_7);
        let __th_9 = xa_obj_wasm_block(64, __th_8);
        let __th_10 = xa_obj_wasm_i32_const(0, __th_9);
        let __th_11 = xa_obj_wasm_br_table(vec![0, 0], 0, __th_10);
        let __th_12 = xa_obj_wasm_end(__th_11);
        let __th_13 = xa_obj_wasm_local_get(1, __th_12);
        let __th_14 = xa_obj_wasm_local_get(0, __th_13);
        let __th_15 = xa_obj_wasm_op(124, __th_14);
        let __th_16 = xa_obj_wasm_local_set(1, __th_15);
        let __th_17 = xa_obj_wasm_local_get(0, __th_16);
        let __th_18 = xa_obj_wasm_i64_const(1, __th_17);
        let __th_19 = xa_obj_wasm_op(125, __th_18);
        let __th_20 = xa_obj_wasm_local_set(0, __th_19);
        let __th_21 = xa_obj_wasm_br(0, __th_20);
        let __th_22 = xa_obj_wasm_end(__th_21);
        let __th_23 = xa_obj_wasm_end(__th_22);
        let __th_24 = xa_obj_wasm_local_get(1, __th_23);
        xa_obj_wasm_return_call(2, __th_24)
    };
    let b1 = {
        let __th_1 = None;
        let __th_2 = xa_obj_wasm_i32_const(4096, __th_1);
        let __th_3 = xa_obj_wasm_local_get(0, __th_2);
        let __th_4 = xa_obj_wasm_mem(55, 3, 0, __th_3);
        let __th_5 = xa_obj_wasm_i32_const(4096, __th_4);
        let __th_6 = xa_obj_wasm_mem(41, 3, 0, __th_5);
        let __th_7 = xa_obj_wasm_memory_size(__th_6);
        xa_obj_wasm_drop(__th_7)
    };
    let b2 = {
        let __th_1 = None;
        let __th_2 = xa_obj_wasm_try(64, __th_1);
        let __th_3 = xa_obj_wasm_throw(0, __th_2);
        let __th_4 = xa_obj_wasm_catch(0, __th_3);
        let __th_5 = xa_obj_wasm_end(__th_4);
        let __th_6 = xa_obj_wasm_i64_const(-7046029254386353131, __th_5);
        let __th_7 = xa_obj_wasm_drop(__th_6);
        let __th_8 = xa_obj_wasm_i64_const(5, __th_7);
        let __th_9 = xa_obj_wasm_i32_const(0, __th_8);
        xa_obj_wasm_return_call_indirect(0, __th_9)
    };
    let b3 = {
        let __th_1 = None;
        let __th_2 = xa_obj_wasm_call(0, __th_1);
        let __th_3 = xa_obj_wasm_i64_const(9223372036854775808i128, __th_2);
        let __th_4 = xa_obj_wasm_op(133, __th_3);
        let __th_5 = xa_obj_wasm_global_set(0, __th_4);
        let __th_6 = xa_obj_wasm_i32_const(1, __th_5);
        let __th_7 = xa_obj_wasm_memory_grow(__th_6);
        xa_obj_wasm_drop(__th_7)
    };
    vec![
        cons(sym("types"), vec![vec![vec![i64_2], vec![i64_2]], vec![None, vec![i64_2]], vec![None, None]]),
        cons(sym("imports"), vec![vec!["fixture", "init", 1]]),
        cons(
            sym("funcs"),
            vec![
                vec![0, vec![i64_2], reverse(b0)],
                vec![0, None, reverse(b1)],
                vec![1, None, reverse(b2)],
                vec![2, None, reverse(b3)]
            ]
        ),
        cons(sym("table"), vec![1, 1]),
        cons(sym("memory"), vec![1, 16]),
        cons(sym("tags"), vec![2]),
        cons(sym("globals"), vec![vec![i64_2, true, reverse(xa_obj_wasm_i64_const(0, None))]]),
        cons(
            sym("exports"),
            vec![vec!["sum", 0, 1], vec!["eh", 0, 3], vec!["memory", 2, 0], vec!["g0", 3, 0]]
        ),
        cons(sym("start"), 4),
        cons(sym("elems"), vec![vec![0, vec![2]]]),
        cons(sym("datas"), vec![vec![8192, vec![104, 105]]]),
        cons(sym("names"), vec!["fixture_init", "sum", "mem_rt", "eh", "fixture_start"]),
        cons(sym("customs"), vec![vec!["alien.fixture", "encoder"]])
    ]
}

/// Encode the self-test module (validated live by tests/multi_target/wasm32_e2e_test.aln under node/bun).
pub fn xa_obj_wasm_selftest_bytes() -> Val {
    xa_obj_wasm_emit(xa_obj_wasm_selftest_spec())
}

/// CLI entry (`alien-compiler --call xa-obj-wasm-selftest-cli -- <out.wasm>`) writing the encoder self-test module.
// !caps: (!io !fs)
pub fn xa_obj_wasm_selftest_cli() -> Val {
    let av = xa_obj_cli_after_dd(sys_argv());
    let out = (if pairp(av) { head(av) } else { "selftest.wasm" });
    xa_obj_write_file(out, xa_obj_wasm_selftest_bytes());
    0
}

