// [Alien pure view (rust) | 191 fns, 0 structs | 4 effectful]
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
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
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Initial virtual heap bump pointer (0x10000000) above the raw data segment.
pub fn xaire_hp_init() -> i64 {
    268435456
}

/// Initializes the simulated Thread Context map with nursery bounds, caps-mask, and virtual stack pointer.
pub fn xaire_tc_init() -> XaaeMemMap {
    let tc = HashMap::new();
    let tc_2 = map_put(tc, 0, 0);
    let tc_3 = map_put(tc_2, 16, 268435456);
    let tc_4 = map_put(tc_3, 24, 268500992);
    let tc_5 = map_put(tc_4, 32, 65536);
    let tc_6 = map_put(tc_5, 200, 0);
    let tc_7 = map_put(tc_6, 208, 0);
    let tc_8 = map_put(tc_7, 216, 0);
    let tc_9 = map_put(tc_8, 496, 1023);
    let tc_10 = map_put(tc_9, 65496, 0);
    let tc_11 = map_put(tc_10, -1, 268500992);
    let tc_12 = map_put(tc_11, -2, 536870912);
    tc_12
}

/// Encodes a runtime value into its 64-bit tagged Alien machine word representation (nil=7, t=19, fixnum<<3, href|tag).
pub fn xaire_val_to_word64(v: Val) -> Val {
    if al_truthy(&(xaire_tag_head_p(v, sym("xaire-href")))) {
        xaire_uwrap((nth(1, v) + nth(2, v)), 64)
    } else if al_truthy(&(xaire_tag_head_p(v, sym("xaire-ptr")))) {
        nth(1, v)
    } else if al_truthy(&(xaire_tag_head_p(v, sym("xaire-i64")))) {
        xaire_uwrap(nth(1, v), 64)
    } else if al_truthy(&(xaire_tag_head_p(v, sym("xaire-f64")))) {
        xaire_f64_to_bits(nth(1, v))
    } else if al_truthy(&(xaire_tag_head_p(v, sym("xaire-b1")))) {
        if al_truthy(&(nth(1, v))) {
            1
        } else {
            0
        }
    } else if v.is_none() {
        7
    } else if al_eq(v, true) {
        19
    } else if al_truthy(&(xaire_fixnum_p(v))) {
        xaire_uwrap((v * 8), 64)
    } else if f64p(v) {
        xaire_f64_to_bits(v)
    } else {
        0
    }
}

/// Decodes a 64-bit tagged Alien machine word back into nil, t, a signed fixnum, or a tagged heap href.
pub fn xaire_word64_to_val(u64: Val) -> Val {
    let tg = al_mod(u64, 8);
    if (u64 == 7) {
        None
    } else if (u64 == 19) {
        true
    } else if (tg == 0) {
        al_div(xaire_i64_wrap(u64), 8)
    } else {
        xaire_mk_href((u64 - tg), tg)
    }
}

/// Decode as a signed word, then arithmetically shift past the three tag bits.
/// This also discards nonzero tag bits on inputs that were not already aligned.
pub fn xaire_fix_word_to_val(w: Val) -> Val {
    let n = xaire_i64_wrap(w);
    if al_truthy(&(xaire_fixnum_p(n))) {
        (n >> 3)
    } else {
        al_div(n, 8)
    }
}

/// Extracts a 64-bit unsigned integer from a virtual-memory word cell (wraw, wval, or bare int).
pub fn xaire_word_as_u64(w: Val) -> Val {
    if w.is_none() {
        0
    } else if al_truthy(&(xaire_tag_head_p(w, sym("wraw")))) {
        nth(1, w)
    } else if al_truthy(&(xaire_tag_head_p(w, sym("wval")))) {
        xaire_val_to_word64(nth(1, w))
    } else if numberp(w) {
        xaire_uwrap(w, 64)
    } else {
        0
    }
}

/// Extracts a boxed runtime value from a virtual-memory word cell, preserving host objects stored as wval.
pub fn xaire_word_as_val(w: Val) -> Val {
    if w.is_none() {
        None
    } else if al_truthy(&(xaire_tag_head_p(w, sym("wval")))) {
        nth(1, w)
    } else if al_truthy(&(xaire_tag_head_p(w, sym("wraw")))) {
        xaire_word64_to_val(nth(1, w))
    } else if numberp(w) {
        xaire_word64_to_val(xaire_uwrap(w, 64))
    } else {
        w
    }
}

/// Reads a single byte from an arbitrary byte address inside the 8-byte-aligned word memory map.
pub fn xaire_read_byte(mem: XaaeMemMap, addr: Val) -> i64 {
    let off = al_mod(addr, 8);
    let waddr = (addr - off);
    let u = xaire_word_as_u64(mem.get(waddr));
    al_mod(al_div(u, xaire_pow2((off * 8))), 256)
}

/// Updates a single byte inside an 8-byte word cell, converting the touched word into raw wraw bits.
pub fn xaire_write_byte(mem: XaaeMemMap, addr: Val, b: Val) -> XaaeMemMap {
    let off = al_mod(addr, 8);
    let waddr = (addr - off);
    let u = xaire_word_as_u64(mem.get(waddr));
    let sh = xaire_pow2((off * 8));
    let oldb = al_mod(al_div(u, sh), 256);
    let nu = ((u - (oldb * sh)) + (al_mod(b, 256) * sh));
    map_put(mem, waddr, vec![sym("wraw"), nu])
}

/// Tail-recursively reads n little-endian bytes from virtual memory into an unsigned integer.
pub fn xaire_read_bytes_le_loop(mem: XaaeMemMap, addr: Val, i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let b = xaire_read_byte(mem, (addr + i));
        xaire_read_bytes_le_loop(mem, addr, al_wrap((i + 1)), n, (acc + (b * xaire_pow2((i * 8)))))
    }
}

/// Tail-recursively writes the low n little-endian bytes of an unsigned integer into virtual memory.
pub fn xaire_write_bytes_le_loop(mem: XaaeMemMap, addr: Val, u: Val, i: i64, n: i64) -> XaaeMemMap {
    if (i >= n) {
        mem
    } else {
        xaire_write_bytes_le_loop(xaire_write_byte(mem, (addr + i), al_mod(u, 256)), addr, al_div(u, 256), al_wrap((i + 1)), n)
    }
}

/// Loads a typed AIR value (val, ptr, f64, f32, b1, i64..i8) from virtual memory, preserving wval on aligned val loads.
pub fn xaire_mem_load(mem: XaaeMemMap, addr: Val, ty: Val) -> Val {
    if ((ty == "val") && (al_mod(addr, 8) == 0)) {
        xaire_word_as_val(mem.get(addr))
    } else if (ty == "val") {
        xaire_word64_to_val(xaire_read_bytes_le_loop(mem, addr, 0, 8, 0))
    } else if (ty == "ptr") {
        let u = if (al_mod(addr, 8) == 0) {
            xaire_word_as_u64(mem.get(addr))
        } else {
            xaire_read_bytes_le_loop(mem, addr, 0, 8, 0)
        };
        xaire_mk_ptr(u)
    } else if (ty == "f64") {
        let u = if (al_mod(addr, 8) == 0) {
            xaire_word_as_u64(mem.get(addr))
        } else {
            xaire_read_bytes_le_loop(mem, addr, 0, 8, 0)
        };
        xaire_mk_f64(xaire_bits_to_f64(u))
    } else if (ty == "f32") {
        let u = xaire_read_bytes_le_loop(mem, addr, 0, 4, 0);
        xaire_mk_f64(xaire_bits32_to_f64(u))
    } else if (ty == "b1") {
        let b = xaire_read_byte(mem, addr);
        xaire_mk_b1((!(b == 0)))
    } else if (ty == "i64") {
        let u = if (al_mod(addr, 8) == 0) {
            xaire_word_as_u64(mem.get(addr))
        } else {
            xaire_read_bytes_le_loop(mem, addr, 0, 8, 0)
        };
        xaire_mk_i64(u)
    } else if ((ty == "i32") || (ty == "i16") || (ty == "i8")) {
        let w = xaire_type_bits(ty);
        let nb = al_div(w, 8);
        let u = xaire_read_bytes_le_loop(mem, addr, 0, nb, 0);
        xaire_mk_int_typed(u, ty)
    } else {
        xaire_mk_i64(xaire_read_bytes_le_loop(mem, addr, 0, 8, 0))
    }
}

/// Stores a typed AIR value into virtual memory, using wval for aligned val stores and little-endian bytes otherwise.
pub fn xaire_mem_store(mem: XaaeMemMap, addr: Val, ty: Val, v: Val) -> XaaeMemMap {
    if ((ty == "val") && (al_mod(addr, 8) == 0)) {
        map_put(mem, addr, vec![sym("wval"), v])
    } else if (ty == "val") {
        xaire_write_bytes_le_loop(mem, addr, xaire_val_to_word64(v), 0, 8)
    } else if (ty == "ptr") {
        let u = xaire_uwrap(xaire_unwrap_int(v), 64);
        if (al_mod(addr, 8) == 0) {
            map_put(mem, addr, vec![sym("wraw"), u])
        } else {
            xaire_write_bytes_le_loop(mem, addr, u, 0, 8)
        }
    } else if (ty == "f64") {
        let u = xaire_f64_to_bits(xaire_unwrap_f64(v));
        if (al_mod(addr, 8) == 0) {
            map_put(mem, addr, vec![sym("wraw"), u])
        } else {
            xaire_write_bytes_le_loop(mem, addr, u, 0, 8)
        }
    } else if (ty == "f32") {
        let u = xaire_f64_to_bits32(xaire_unwrap_f64(v));
        xaire_write_bytes_le_loop(mem, addr, u, 0, 4)
    } else if (ty == "b1") {
        xaire_write_byte(mem, addr, (if al_truthy(&(xaire_b1_true_p(v))) { 1 } else { 0 }))
    } else if (ty == "i64") {
        let u = xaire_uwrap(xaire_unwrap_int(v), 64);
        if (al_mod(addr, 8) == 0) {
            map_put(mem, addr, vec![sym("wraw"), u])
        } else {
            xaire_write_bytes_le_loop(mem, addr, u, 0, 8)
        }
    } else if ((ty == "i32") || (ty == "i16") || (ty == "i8")) {
        let w = xaire_type_bits(ty);
        let nb = al_div(w, 8);
        let u = xaire_uwrap(xaire_unwrap_int(v), w);
        xaire_write_bytes_le_loop(mem, addr, u, 0, nb)
    } else {
        xaire_write_bytes_le_loop(mem, addr, xaire_uwrap(xaire_unwrap_int(v), 64), 0, 8)
    }
}

/// Validates that the stored value matches the float or integer/pointer memory type before calling xaire-mem-store.
pub fn xaire_mem_store_safe(mem: XaaeMemMap, addr: Val, ty: Val, v: Val, op: String) -> Val {
    if ((ty == "f64") || (ty == "f32")) {
        let fv = xaire_unwrap_f64(v);
        if f64p(fv) {
            (true, xaire_mem_store(mem, addr, ty, v))
        } else {
            (None, vec![sym("trap"), "type", concat(op, ": expected f64 for ", concat(ty, " store"))])
        }
    } else if ((ty == "ptr") || (ty == "i64") || (ty == "i32") || (ty == "i16") || (ty == "i8")) {
        let iv = xaire_unwrap_int(v);
        if numberp(iv) {
            (true, xaire_mem_store(mem, addr, ty, v))
        } else {
            (None, vec![sym("trap"), "type", concat(op, ": expected int/ptr for ", concat(ty, " store"))])
        }
    } else {
        (true, xaire_mem_store(mem, addr, ty, v))
    }
}

/// Checks whether the 8-byte word containing an address belongs to a dead arena generation, trapping on UAF.
pub fn xaire_check_addr_live(addr: Val, dead_gens: XaaeGenSet, alloc_gens: XaaeIntMap) -> Val {
    let aligned = (addr - al_mod(addr, 8));
    let agen = alloc_gens.get(aligned);
    if (numberp(agen) && dead_gens.contains_key(agen)) {
        (None, vec![
            sym("trap"),
            "arena-use-after-free",
            concat("access to dead arena address 0x", xaire_to_hex(addr))
        ])
    } else {
        (true, addr)
    }
}

/// Extracts an effective base address from a ptr, tag-folded href (base + tag), or int and verifies arena liveness.
pub fn xaire_base_addr(base: Val, dead_gens: XaaeGenSet, alloc_gens: XaaeIntMap) -> Val {
    let (ok, dv) = xaire_deref(base, dead_gens);
    if ok.is_none() {
        (None, dv)
    } else {
        let addr = (if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-ptr")))) { nth(1, dv) } else { (if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-href")))) { (nth(1, dv) + nth(2, dv)) } else { (if numberp(dv) { dv } else { None }) }) });
        if addr.is_none() {
            (None, vec![sym("trap"), "type", concat("expected ptr/val address, got ", xaire_format_val(base))])
        } else {
            xaire_check_addr_live(addr, dead_gens, alloc_gens)
        }
    }
}

/// Forward word-granularity copy loop preserving wval boxed entries when src, dst, and length are 8-byte aligned.
pub fn xaire_memcpy_words_loop(mem: XaaeMemMap, dst: Val, src: Val, i: Val, n: Val) -> XaaeMemMap {
    if (i >= n) {
        mem
    } else {
        let w = mem.get((src + i));
        let nm = (if w.is_none() { map_del(mem, (dst + i)) } else { map_put(mem, (dst + i), w) });
        xaire_memcpy_words_loop(nm, dst, src, (i + 8), n)
    }
}

/// Zero-initializes 8-byte words across an allocated stack buffer for l.alloca.
pub fn xaire_zero_mem_loop(mem: XaaeMemMap, base: Val, off: i64, limit: i64) -> XaaeMemMap {
    if (off >= limit) {
        mem
    } else {
        xaire_zero_mem_loop(map_put(mem, (base + off), vec![sym("wraw"), 0]), base, (off + 8), limit)
    }
}

/// Backward word-granularity copy loop preserving wval entries for overlapping aligned regions.
pub fn xaire_memcpy_words_rev_loop(mem: XaaeMemMap, dst: Val, src: Val, i: Val) -> XaaeMemMap {
    if (i < 0) {
        mem
    } else {
        let w = mem.get((src + i));
        let nm = (if w.is_none() { map_del(mem, (dst + i)) } else { map_put(mem, (dst + i), w) });
        xaire_memcpy_words_rev_loop(nm, dst, src, (i - 8))
    }
}

/// Forward byte-by-byte memory copy loop for unaligned transfers.
pub fn xaire_memcpy_loop(mem: XaaeMemMap, dst: Val, src: Val, i: Val, n: Val) -> XaaeMemMap {
    if (i >= n) {
        mem
    } else {
        let b = xaire_read_byte(mem, (src + i));
        xaire_memcpy_loop(xaire_write_byte(mem, (dst + i), b), dst, src, (i + 1), n)
    }
}

/// Backward byte-by-byte memory copy loop handling overlapping unaligned transfers safely.
pub fn xaire_memcpy_rev_loop(mem: XaaeMemMap, dst: Val, src: Val, i: Val) -> XaaeMemMap {
    if (i < 0) {
        mem
    } else {
        let b = xaire_read_byte(mem, (src + i));
        xaire_memcpy_rev_loop(xaire_write_byte(mem, (dst + i), b), dst, src, (i - 1))
    }
}

/// Copies n bytes in virtual memory, preserving wval objects on aligned copies and handling overlap safely.
pub fn xaire_memcpy(mem: XaaeMemMap, dst: Val, src: Val, n: Val) -> XaaeMemMap {
    if (n <= 0) {
        mem
    } else if ((al_mod(dst, 8) == 0) && (al_mod(src, 8) == 0) && (al_mod(n, 8) == 0)) {
        if ((dst > src) && (dst < (src + n))) {
            xaire_memcpy_words_rev_loop(mem, dst, src, (n - 8))
        } else {
            xaire_memcpy_words_loop(mem, dst, src, 0, n)
        }
    } else if ((dst > src) && (dst < (src + n))) {
        xaire_memcpy_rev_loop(mem, dst, src, (n - 1))
    } else {
        xaire_memcpy_loop(mem, dst, src, 0, n)
    }
}

/// Tail-recursive byte fill loop implementing AIR-L l.memset.
pub fn xaire_memset_loop(mem: XaaeMemMap, dst: Val, bytev: Val, i: Val, n: Val) -> XaaeMemMap {
    if (i >= n) {
        mem
    } else {
        xaire_memset_loop(xaire_write_byte(mem, (dst + i), bytev), dst, bytev, (i + 1), n)
    }
}

/// Wraps a successful parser result as (t . value).
pub fn xaire_ok(v: Val) -> XaaeParseRes {
    cons(true, v)
}

/// Wraps a parser failure diagnostic as (nil . message).
pub fn xaire_err(msg: String) -> XaaeParseRes {
    cons(None, msg)
}

/// Tests whether a parser result pair represents an error.
pub fn xaire_err_p(r: XaaeParseRes) -> bool {
    head(r).is_none()
}

/// Tail-recursively maps an effect-polymorphic fallible parser function over a list, short-circuiting on the first error.
// !caps: !e
pub fn xaire_parse_map_loop<A>(parse_fn: impl Fn(A) -> XaaeParseRes, xs: Vec<A>, acc: XaaeAnyList) -> XaaeParseRes {
    if xs.is_none() {
        xaire_ok(reverse(acc))
    } else {
        let r = parse_fn(head(xs));
        if al_truthy(&(xaire_err_p(r))) {
            r
        } else {
            xaire_parse_map_loop(parse_fn, tail(xs), cons(tail(r), acc))
        }
    }
}

/// Parses S-expressions non-trappingly via `try-parse-lisp` (skipping an optional `#!` shebang),
/// returning `(t . forms)` on success or `(nil . msg)` on syntax error.
pub fn xaire_safe_parse_lisp(src: String) -> XaaeParseRes {
    let r = try_parse_lisp(src);
    if al_eq(r[0], sym("ok")) {
        xaire_ok(r[1])
    } else {
        xaire_err(r[1])
    }
}

/// Recognizes valid AIR scalar type names (val, i64/i32/i16/i8, f64/f32, ptr, b1).
pub fn xaire_scalar_type_p(ty: Val) -> bool {
    (
        (ty == "val") ||
        (
            (ty == "i64") ||
            (
                (ty == "i32") ||
                (
                    (ty == "i16") ||
                    ((ty == "i8") || ((ty == "f64") || ((ty == "f32") || ((ty == "ptr") || (ty == "b1")))))
                )
            )
        )
    )
}

/// Recognizes valid SIMD vector lane element types (i64..i8, f64, f32).
pub fn xaire_vec_elem_p(ty: Val) -> bool {
    (
        (ty == "i64") ||
        ((ty == "i32") || ((ty == "i16") || ((ty == "i8") || ((ty == "f64") || (ty == "f32")))))
    )
}

/// Parses an AIR scalar type name or SIMD vector type form `(v|vec ELEM LANES)`.
pub fn xaire_parse_type(form: Val) -> XaaeParseRes {
    if symbolp(form) {
        let s = symbol_to_string(form);
        if al_truthy(&(xaire_scalar_type_p(s))) {
            xaire_ok(s)
        } else {
            xaire_err(concat("invalid type ", s))
        }
    } else if stringp(form) {
        if al_truthy(&(xaire_scalar_type_p(form))) {
            xaire_ok(form)
        } else {
            xaire_err(concat("invalid type ", form))
        }
    } else if (pairp(form) && al_truthy(&(xaire_proper_list_p(form))) && (xaire_list_len(form) == 3)) {
        let hd = xaire_ident_str(head(form));
        let el = xaire_ident_str(nth(1, form));
        let lanes = nth(2, form);
        if (((hd == "v") || (hd == "vec")) &&
            stringp(el) &&
            al_truthy(&(xaire_vec_elem_p(el))) &&
            numberp(lanes) &&
            (lanes >= 1) &&
            (lanes <= 65536)) {
            xaire_ok(vec![sym("vec"), el, lanes])
        } else {
            xaire_err("invalid vector type")
        }
    } else {
        xaire_err("invalid type form")
    }
}

/// Recognizes valid bare symbolic AIR §4.2 fact names (fix, nonzero, immutable, unique, young, noescape).
pub fn xaire_fact_valid_str_p(s: Val) -> bool {
    (
        (s == "fix") ||
        (
            (s == "nonzero") ||
            ((s == "immutable") || ((s == "unique") || ((s == "young") || (s == "noescape"))))
        )
    )
}

/// Parses a single AIR fact annotation: bare fact name or structured `(kind K)`, `(tag N)`, `(range LO HI)`, `(len-of V)`,
/// and the W13-C claims `(len-lin K (C P) ...)` and `(shape NAME)`; the internal `(cert ...)` wrapper is rejected.
pub fn xaire_parse_fact(form: Val) -> XaaeParseRes {
    if symbolp(form) {
        let s = symbol_to_string(form);
        if al_truthy(&(xaire_fact_valid_str_p(s))) {
            xaire_ok(s)
        } else {
            xaire_err(concat("invalid fact ", s))
        }
    } else if stringp(form) {
        if al_truthy(&(xaire_fact_valid_str_p(form))) {
            xaire_ok(form)
        } else {
            xaire_err(concat("invalid fact ", form))
        }
    } else if (pairp(form) && al_truthy(&(xaire_proper_list_p(form)))) {
        let hd = xaire_ident_str(head(form));
        let n = xaire_list_len(form);
        if ((hd == "kind") && (n == 2)) {
            let k = xaire_ident_str(nth(1, form));
            if (stringp(k) && ((k == "list") || (!xaire_kind_info(k).is_none()))) {
                xaire_ok(vec!["kind", k])
            } else {
                xaire_err("invalid kind in fact")
            }
        } else if ((hd == "tag") && (n == 2)) {
            let tg = nth(1, form);
            if (numberp(tg) && (tg >= 0) && (tg <= 7)) {
                xaire_ok(vec!["tag", tg])
            } else {
                xaire_err("invalid tag in fact")
            }
        } else if ((hd == "range") && (n == 3)) {
            let lo = nth(1, form);
            let hi = nth(2, form);
            if (numberp(lo) && numberp(hi) && (lo <= hi)) {
                xaire_ok(vec!["range", lo, hi])
            } else {
                xaire_err("invalid range in fact")
            }
        } else if ((hd == "len-of") && (n == 2)) {
            let vn = xaire_val_ident_str(nth(1, form));
            if stringp(vn) {
                xaire_ok(vec!["len-of", vn])
            } else {
                xaire_err("invalid len-of in fact")
            }
        } else if ((hd == "len-is") && (n == 2)) {
            let k = nth(1, form);
            if (numberp(k) && (!f64p(k)) && (k >= 0) && (k <= 1048576)) {
                xaire_ok(vec!["len-is", k])
            } else {
                xaire_err("invalid len-is in fact")
            }
        } else if ((hd == "len-class") && (n == 2)) {
            let c = xaire_ident_str(nth(1, form));
            if (stringp(c) && (c.len() > 0)) {
                xaire_ok(vec!["len-class", c])
            } else {
                xaire_err("invalid len-class in fact")
            }
        } else if ((hd == "len-lin") && (n >= 2)) {
            xaire_parse_len_lin(form)
        } else if ((hd == "shape") && (n == 2)) {
            let nm = xaire_ident_str(nth(1, form));
            if (stringp(nm) && (nm.len() > 0)) {
                xaire_ok(vec!["shape", nm])
            } else {
                xaire_err("invalid shape in fact")
            }
        } else if (hd == "cert") {
            xaire_err("air-parse: reserved (cert ...) fact")
        } else {
            xaire_err("invalid fact form")
        }
    } else {
        xaire_err("invalid fact form")
    }
}

/// Parses a W13-C `(len-lin K (C P) ...)` claim (Section 7.2 schema: integer `|K| < 2^40`, `K >= 0` without peers, at
/// most 4 peer terms with `1 <= C <= 2^16` naming SSA values) into `("len-lin" K (C "P") ...)`; the claim is inert
/// and only checked dynamically under `--check-facts`.
pub fn xaire_parse_len_lin(form: Val) -> XaaeParseRes {
    let k = nth(1, form);
    let ts = xaire_parse_len_lin_terms(tail(tail(form)), None);
    if (numberp(k) &&
        (!f64p(k)) &&
        (k < 1099511627776) &&
        (k > -1099511627776) &&
        (!(al_eq(ts, sym("bad")))) &&
        (pairp(ts) || (k >= 0)) &&
        (xaire_list_len(ts) <= 4)) {
        xaire_ok(cons("len-lin", cons(k, ts)))
    } else {
        xaire_err("invalid len-lin in fact")
    }
}

/// `(C "P")` peer terms of a parsed `len-lin` form, or 'bad.
pub fn xaire_parse_len_lin_terms(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (pairp(head(xs)) &&
        al_truthy(&(xaire_proper_list_p(head(xs)))) &&
        (xaire_list_len(head(xs)) == 2) &&
        numberp(nth(0, head(xs))) &&
        (!(f64p(nth(0, head(xs))))) &&
        (nth(0, head(xs)) >= 1) &&
        (nth(0, head(xs)) <= 65536) &&
        stringp(xaire_val_ident_str(nth(1, head(xs))))) {
        xaire_parse_len_lin_terms(tail(xs), cons(vec![nth(0, head(xs)), xaire_val_ident_str(nth(1, head(xs)))], acc))
    } else {
        sym("bad")
    }
}

/// Tail-recursively parses a list of AIR fact annotations, short-circuiting on the first error.
pub fn xaire_parse_facts_loop(xs: XaaeAnyList, acc: XaaeAnyList) -> XaaeParseRes {
    xaire_parse_map_loop(xaire_parse_fact, xs, acc)
}

/// Parses a function or block parameter as bare `name` (default val) or `(name type [facts...])`.
pub fn xaire_parse_param(form: Val) -> XaaeParseRes {
    if symbolp(form) {
        let nm = xaire_val_ident_str(form);
        if nm.is_none() {
            xaire_err("invalid param name")
        } else {
            xaire_ok(vec![nm, "val", None])
        }
    } else if (pairp(form) && al_truthy(&(xaire_proper_list_p(form))) && (xaire_list_len(form) >= 2)) {
        let nm = xaire_val_ident_str(head(form));
        if nm.is_none() {
            xaire_err("invalid param name")
        } else {
            let tr = xaire_parse_type(nth(1, form));
            if al_truthy(&(xaire_err_p(tr))) {
                tr
            } else {
                let rest = tail(tail(form));
                if rest.is_none() {
                    xaire_ok(vec![nm, tail(tr), None])
                } else if tail(rest).is_none() {
                    let f1 = head(rest);
                    if f1.is_none() {
                        xaire_ok(vec![nm, tail(tr), None])
                    } else {
                        let sfr = xaire_parse_fact(f1);
                        if (!al_truthy(&(xaire_err_p(sfr)))) {
                            xaire_ok(vec![nm, tail(tr), vec![tail(sfr)]])
                        } else if (pairp(f1) && al_truthy(&(xaire_proper_list_p(f1)))) {
                            let lfr = xaire_parse_facts_loop(f1, None);
                            if al_truthy(&(xaire_err_p(lfr))) {
                                lfr
                            } else {
                                xaire_ok(vec![nm, tail(tr), tail(lfr)])
                            }
                        } else {
                            sfr
                        }
                    }
                } else {
                    let fr = xaire_parse_facts_loop(rest, None);
                    if al_truthy(&(xaire_err_p(fr))) {
                        fr
                    } else {
                        xaire_ok(vec![nm, tail(tr), tail(fr)])
                    }
                }
            }
        }
    } else {
        xaire_err("malformed parameter")
    }
}

/// Parses a parameter list into `(name type facts)` triples.
pub fn xaire_parse_params_loop(xs: XaaeAnyList, acc: XaaeAnyList) -> XaaeParseRes {
    xaire_parse_map_loop(xaire_parse_param, xs, acc)
}

/// Parses the return type list following `->` in a function signature.
pub fn xaire_parse_rets_loop(xs: XaaeAnyList, acc: XaaeAnyList) -> XaaeParseRes {
    xaire_parse_map_loop(xaire_parse_type, xs, acc)
}

/// Checks whether a string uses the `#x...` / `#X...` 64-bit IEEE-754 hex float literal prefix.
pub fn xaire_hex_imm_p(s: String) -> bool {
    let n = s.len();
    if ((n < 3) || (n > 18)) {
        None
    } else {
        ((al_at(s, 0) == 35) && ((al_at(s, 1) == 120) || (al_at(s, 1) == 88)))
    }
}

/// Advances an index past contiguous ASCII decimal digits for float literal validation.
pub fn xaire_scan_digits(s: String, i: i64, n: i64) -> i64 {
    if ((i >= n) || (al_at(s, i) < 48) || (al_at(s, i) > 57)) {
        i
    } else {
        xaire_scan_digits(s, al_wrap((i + 1)), n)
    }
}

/// Validates decimal/scientific float literal syntax so invalid text traps cleanly before calling host `f64`.
pub fn xaire_fl_lit_valid_p(s: String) -> bool {
    let n = s.len();
    let c0 = (if (n > 0) { al_at(s, 0) } else { 0 });
    let i1 = (if ((c0 == 45) || (c0 == 43)) { 1 } else { 0 });
    let e1 = xaire_scan_digits(s, i1, n);
    if (e1 == i1) {
        None
    } else {
        let dot = ((e1 < n) && (al_at(s, e1) == 46));
        let e2 = (if al_truthy(&(dot)) { xaire_scan_digits(s, al_wrap((e1 + 1)), n) } else { e1 });
        if (al_truthy(&(dot)) && (e2 == al_wrap((e1 + 1)))) {
            None
        } else {
            let e3 = if ((e2 < n) && ((al_at(s, e2) == 101) || (al_at(s, e2) == 69))) {
                {
                    let j = if ((al_wrap((e2 + 1)) < n) &&
                            ((al_at(s, al_wrap((e2 + 1))) == 45) || (al_at(s, al_wrap((e2 + 1))) == 43))) {
                        al_wrap((e2 + 2))
                    } else {
                        al_wrap((e2 + 1))
                    };
                    let k = xaire_scan_digits(s, j, n);
                    if (k == j) {
                        -1
                    } else {
                        k
                    }
                }
            } else {
                e2
            };
            (e3 == n)
        }
    }
}

/// Parses a float token string supporting `#x` IEEE-754 bit patterns, +/-inf, nan, and validated decimal literals.
pub fn xaire_parse_f64_str(s: String) -> Val {
    let low = string_downcase(s);
    if al_truthy(&(xaire_hex_imm_p(s))) {
        let u = xaire_parse_hex((&s[2..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        if u.is_none() {
            None
        } else {
            xaire_bits_to_f64(u)
        }
    } else if ((low == "inf") || (low == "+inf")) {
        xaire_f64_inf()
    } else if (low == "-inf") {
        xaire_f64_ninf()
    } else if (low == "nan") {
        xaire_f64_nan()
    } else if al_truthy(&(xaire_fl_lit_valid_p(s))) {
        f64(s)
    } else {
        None
    }
}

/// Parses the argument of an `(f ...)` immediate float operand into an `imm-f` AST node.
pub fn xaire_parse_f_operand(v: Val) -> XaaeParseRes {
    if f64p(v) {
        xaire_ok(vec![sym("imm-f"), v])
    } else if numberp(v) {
        xaire_ok(vec![sym("imm-f"), f64(v)])
    } else if (symbolp(v) || stringp(v)) {
        let s = (if symbolp(v) { symbol_to_string(v) } else { v });
        let fv = xaire_parse_f64_str(s);
        if f64p(fv) {
            xaire_ok(vec![sym("imm-f"), fv])
        } else {
            xaire_err(concat("invalid float literal ", s))
        }
    } else {
        xaire_err("invalid (f ...) operand")
    }
}

/// Parses a non-block AIR operand: variable, literal, or tagged form (quote, i, f, sym, str, data, type, kind, fact, vec).
pub fn xaire_parse_simple_op(form: Val) -> XaaeParseRes {
    if form.is_none() {
        xaire_ok(vec![sym("imm-nil")])
    } else if (form == true) {
        xaire_ok(vec![sym("imm-t")])
    } else if symbolp(form) {
        let s = symbol_to_string(form);
        if (s.len() > 0) {
            xaire_ok(vec![sym("var"), s])
        } else {
            xaire_err("empty var name")
        }
    } else if numberp(form) {
        xaire_ok(vec![sym("imm-i"), form])
    } else if f64p(form) {
        xaire_ok(vec![sym("imm-f"), form])
    } else if stringp(form) {
        xaire_ok(vec![sym("imm-str"), form])
    } else if (pairp(form) && al_truthy(&(xaire_proper_list_p(form)))) {
        let hd = xaire_ident_str(head(form));
        let n = xaire_list_len(form);
        if ((hd == "quote") && (n == 2)) {
            xaire_ok(vec![sym("imm-quote"), nth(1, form)])
        } else if ((hd == "i") && (n == 2) && numberp(nth(1, form))) {
            xaire_ok(vec![sym("imm-i"), nth(1, form)])
        } else if ((hd == "f") && (n == 2)) {
            xaire_parse_f_operand(nth(1, form))
        } else if ((hd == "sym") && (n == 2)) {
            let v = nth(1, form);
            if symbolp(v) {
                xaire_ok(vec![sym("imm-sym"), symbol_to_string(v)])
            } else if stringp(v) {
                xaire_ok(vec![sym("imm-sym"), string_downcase(v)])
            } else {
                xaire_err("invalid (sym ...)")
            }
        } else if ((hd == "str") && (n == 2) && stringp(nth(1, form))) {
            xaire_ok(vec![sym("imm-str"), nth(1, form)])
        } else if ((hd == "data") && (n == 2)) {
            let lbl = xaire_ident_str(nth(1, form));
            if lbl.is_none() {
                xaire_err("invalid (data ...)")
            } else {
                xaire_ok(vec![sym("imm-data"), lbl])
            }
        } else if ((hd == "type") && (n == 2)) {
            let tr = xaire_parse_type(nth(1, form));
            if al_truthy(&(xaire_err_p(tr))) {
                tr
            } else {
                xaire_ok(vec![sym("imm-type"), tail(tr)])
            }
        } else if ((hd == "kind") && (n == 2)) {
            let k = xaire_ident_str(nth(1, form));
            if al_truthy(&(xaire_guard_kind_p(k))) {
                xaire_ok(vec![sym("imm-kind"), k])
            } else {
                xaire_err("unknown kind")
            }
        } else if ((hd == "fact") && (n == 2)) {
            let fr = xaire_parse_fact(nth(1, form));
            if al_truthy(&(xaire_err_p(fr))) {
                fr
            } else {
                xaire_ok(vec![sym("imm-fact"), tail(fr)])
            }
        } else if ((hd == "v") || (hd == "vec")) {
            let tr = xaire_parse_type(form);
            if al_truthy(&(xaire_err_p(tr))) {
                tr
            } else {
                xaire_ok(vec![sym("imm-type"), tail(tr)])
            }
        } else {
            xaire_err("malformed operand form")
        }
    } else {
        xaire_err("malformed operand")
    }
}

/// Parses the edge-argument operand list of a block target reference.
pub fn xaire_parse_blk_ref_args(xs: XaaeAnyList, acc: XaaeAnyList) -> XaaeParseRes {
    xaire_parse_map_loop(xaire_parse_simple_op, xs, acc)
}

/// Parses a block target reference `bname` or `(bname arg...)` into a `blk-ref` AST node.
pub fn xaire_parse_blk_ref(form: Val) -> XaaeParseRes {
    if (symbolp(form) || stringp(form)) {
        let bn = xaire_ident_str(form);
        if bn.is_none() {
            xaire_err("empty block ref")
        } else {
            xaire_ok(vec![sym("blk-ref"), bn, None])
        }
    } else if (pairp(form) && al_truthy(&(xaire_proper_list_p(form)))) {
        let bn = xaire_ident_str(head(form));
        if bn.is_none() {
            xaire_err("empty block ref")
        } else {
            let ar = xaire_parse_blk_ref_args(tail(form), None);
            if al_truthy(&(xaire_err_p(ar))) {
                ar
            } else {
                xaire_ok(vec![sym("blk-ref"), bn, tail(ar)])
            }
        }
    } else {
        xaire_err("malformed block ref")
    }
}

/// Parse `(blk name ...)` specially; avoid walking other operand lists twice.
pub fn xaire_parse_operand(form: Val) -> XaaeParseRes {
    if (pairp(form) &&
        pairp(tail(form)) &&
        (xaire_ident_str(head(form)) == "blk") &&
        al_truthy(&(xaire_proper_list_p(tail(form))))) {
        xaire_parse_blk_ref(tail(form))
    } else {
        xaire_parse_simple_op(form)
    }
}

/// Tail-recursively parses a sequence of general AIR operands.
pub fn xaire_parse_op_list(xs: XaaeAnyList, acc: XaaeAnyList) -> XaaeParseRes {
    xaire_parse_map_loop(xaire_parse_operand, xs, acc)
}

/// Identifies memory, atomic, and SIMD load/store ops that accept an optional leading type operand.
pub fn xaire_op_takes_type0_p(op: String) -> bool {
    (
        (op == "l.load") ||
        (
            (op == "l.load.imm") ||
            (
                (op == "l.load.vol") ||
                (
                    (op == "l.store.vol") ||
                    (
                        (op == "l.store") ||
                        (
                            (op == "l.loadx") ||
                            (
                                (op == "l.storex") ||
                                (
                                    (op == "l.load.acq") ||
                                    (
                                        (op == "l.load.sc") ||
                                        (
                                            (op == "l.store.rel") ||
                                            (
                                                (op == "l.store.sc") ||
                                                (
                                                    (op == "l.cas") ||
                                                    ((op == "l.xchg") || ((op == "l.xadd") || ((op == "v.load") || (op == "v.store"))))
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Identifies call, closure, CPU, syscall, symbol-address, and trap ops whose first operand is a bare symbol name.
pub fn xaire_op_takes_sym0_p(op: String) -> bool {
    (
        (op == "call") ||
        (
            (op == "call.u") ||
            (
                (op == "call.rt") ||
                (
                    (op == "call.ext") ||
                    (
                        (op == "call.ext.raw") ||
                        (
                            (op == "tailcall") ||
                            (
                                (op == "tailcall.u") ||
                                (
                                    (op == "tailcall.rt") ||
                                    (
                                        (op == "h.clo.new") ||
                                        ((op == "l.cpu.has") || ((op == "l.sys") || ((op == "l.sym.addr") || (op == "trap"))))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Tests whether a raw S-expression form is an explicit `(type ...)` wrapper or valid bare AIR type.
pub fn xaire_type_form_p(x: Val) -> bool {
    al_or(
        if pairp(x) {
            (if al_truthy(&(xaire_proper_list_p(x))) { (xaire_ident_str(head(x)) == "type") } else { None })
        } else {
            None
        },
        || (!al_truthy(&(xaire_err_p(xaire_parse_type(x)))))
    )
}

/// Parses a leading type operand (explicit `(type T)` or bare `T`) into an `imm-type` node.
pub fn xaire_parse_type_arg0(a0: Val) -> XaaeParseRes {
    if (pairp(a0) && al_truthy(&(xaire_proper_list_p(a0))) && (xaire_ident_str(head(a0)) == "type")) {
        xaire_parse_simple_op(a0)
    } else {
        let tr = xaire_parse_type(a0);
        if al_truthy(&(xaire_err_p(tr))) {
            tr
        } else {
            xaire_ok(vec![sym("imm-type"), tail(tr)])
        }
    }
}

/// Parses a leading bare symbol or string name as an `imm-sym` node, falling back to general operand parsing.
pub fn xaire_parse_sym_arg0(a0: Val) -> XaaeParseRes {
    if (symbolp(a0) && (!(a0 == true))) {
        let s = symbol_to_string(a0);
        if (s.len() > 0) {
            xaire_ok(vec![sym("imm-sym"), s])
        } else {
            xaire_err("empty sym arg0")
        }
    } else if stringp(a0) {
        if (a0.len() > 0) {
            xaire_ok(vec![sym("imm-sym"), a0])
        } else {
            xaire_err("empty str arg0")
        }
    } else {
        xaire_parse_operand(a0)
    }
}

/// Parses the kind operand of `h.is` / `h.check` (bare kind or `(kind K)`), including `fix`, `nil`, `number`, and `list`.
pub fn xaire_parse_kind_arg0(a0: Val) -> XaaeParseRes {
    if (pairp(a0) && al_truthy(&(xaire_proper_list_p(a0))) && (xaire_ident_str(head(a0)) == "kind")) {
        xaire_parse_simple_op(a0)
    } else {
        let k = xaire_ident_str(a0);
        if al_truthy(&(xaire_guard_kind_p(k))) {
            xaire_ok(vec![sym("imm-kind"), k])
        } else {
            xaire_err("unknown kind")
        }
    }
}

/// Parses the fact operand of `h.refine` (bare fact or `(fact F)`) into an `imm-fact` node.
pub fn xaire_parse_fact_arg(a1: Val) -> XaaeParseRes {
    if (pairp(a1) && al_truthy(&(xaire_proper_list_p(a1))) && (xaire_ident_str(head(a1)) == "fact")) {
        xaire_parse_simple_op(a1)
    } else {
        let fr = xaire_parse_fact(a1);
        if al_truthy(&(xaire_err_p(fr))) {
            fr
        } else {
            xaire_ok(vec![sym("imm-fact"), tail(fr)])
        }
    }
}

/// Parses a `switch` / `h.case` dispatch key (nil, t, int, symbol, string, or tagged `(i|sym|str ...)`).
pub fn xaire_parse_sw_key(k: Val) -> XaaeParseRes {
    if k.is_none() {
        xaire_ok(vec![sym("k-nil")])
    } else if al_eq(k, true) {
        xaire_ok(vec![sym("k-t")])
    } else if numberp(k) {
        xaire_ok(vec![sym("k-int"), k])
    } else if symbolp(k) {
        xaire_ok(vec![sym("k-sym"), symbol_to_string(k)])
    } else if stringp(k) {
        xaire_ok(vec![sym("k-str"), k])
    } else if (pairp(k) && al_truthy(&(xaire_proper_list_p(k))) && (xaire_list_len(k) == 2)) {
        let hd = xaire_ident_str(head(k));
        if ((hd == "i") && numberp(nth(1, k))) {
            xaire_ok(vec![sym("k-int"), nth(1, k)])
        } else if (hd == "sym") {
            let s = xaire_ident_str(nth(1, k));
            if stringp(s) {
                xaire_ok(vec![sym("k-sym"), s])
            } else {
                xaire_err("invalid switch key")
            }
        } else if ((hd == "str") && stringp(nth(1, k))) {
            xaire_ok(vec![sym("k-str"), nth(1, k)])
        } else {
            xaire_err("invalid switch key")
        }
    } else {
        xaire_err("invalid switch key")
    }
}

/// Distinguishes a single tagged switch key `(i|sym|str V)` from a grouped list of multiple keys sharing one arm.
pub fn xaire_sw_key_tag_list_p(k: Val) -> bool {
    if pairp(k) {
        if al_truthy(&(xaire_proper_list_p(k))) {
            if (xaire_list_len(k) == 2) {
                {
                    let hd = xaire_ident_str(head(k));
                    ((hd == "i") || ((hd == "sym") || (hd == "str")))
                }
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

/// Expands a multi-key arm `((k1 k2 ...) target)` into individual `sw-arm` nodes targeting the same block.
pub fn xaire_parse_sw_key_group(ks: XaaeAnyList, bref: Val, acc: XaaeAnyList) -> XaaeParseRes {
    if ks.is_none() {
        xaire_ok(reverse(acc))
    } else {
        let kr = xaire_parse_sw_key(head(ks));
        if al_truthy(&(xaire_err_p(kr))) {
            kr
        } else {
            xaire_parse_sw_key_group(tail(ks), bref, cons(vec![sym("sw-arm"), tail(kr), bref], acc))
        }
    }
}

/// Parses a single `(key-or-keys target)` arm of a `switch` or `h.case` dispatch.
pub fn xaire_parse_sw_arm(arm: Val) -> XaaeParseRes {
    if (!(pairp(arm) && al_truthy(&(xaire_proper_list_p(arm))) && (xaire_list_len(arm) == 2))) {
        xaire_err("malformed switch arm")
    } else {
        let kform = head(arm);
        let br = xaire_parse_blk_ref(nth(1, arm));
        if al_truthy(&(xaire_err_p(br))) {
            br
        } else if (pairp(kform) &&
            al_truthy(&(xaire_proper_list_p(kform))) &&
            (!al_truthy(&(xaire_sw_key_tag_list_p(kform))))) {
            xaire_parse_sw_key_group(kform, tail(br), None)
        } else {
            let kr = xaire_parse_sw_key(kform);
            if al_truthy(&(xaire_err_p(kr))) {
                kr
            } else {
                xaire_ok(vec![vec![sym("sw-arm"), tail(kr), tail(br)]])
            }
        }
    }
}

/// Parses switch arms in order and accumulates their flattened keys in reverse for a single final reversal.
pub fn xaire_parse_sw_arms(xs: XaaeAnyList, rev_arms: XaaeAnyList) -> XaaeParseRes {
    if xs.is_none() {
        xaire_ok(reverse(rev_arms))
    } else {
        let ar = xaire_parse_sw_arm(head(xs));
        if al_truthy(&(xaire_err_p(ar))) {
            ar
        } else {
            xaire_parse_sw_arms(tail(xs), xaire_rev_append(tail(ar), rev_arms))
        }
    }
}

/// Checks whether every element of a list has the 2-element shape of a switch arm.
pub fn xaire_all_sw_arms_p(xs: XaaeAnyList) -> bool {
    xaire_list_every(
        (|x: Val| -> bool {
            if pairp(x) {
                (if al_truthy(&(xaire_proper_list_p(x))) { (xaire_list_len(x) == 2) } else { None })
            } else {
                None
            }
        }),
        xs
    )
}

/// Detects grouped `((k1 b1) (k2 b2) ...)` switch-arm syntax without misclassifying a tagged `(i|sym|str ...)` operand.
pub fn xaire_grouped_sw_arms_p(r1: Val) -> bool {
    if r1.is_none() {
        true
    } else if (pairp(r1) && al_truthy(&(xaire_proper_list_p(r1))) && al_truthy(&(xaire_all_sw_arms_p(r1)))) {
        let a0 = head(r1);
        let hd = xaire_ident_str(head(a0));
        (((!(hd == "i")) && ((!(hd == "sym")) && (!(hd == "str")))) || pairp(nth(1, a0)))
    } else {
        None
    }
}

/// Recognizes a `(default target)` clause in `switch` and `h.case`.
pub fn xaire_default_clause_p(x: Val) -> bool {
    if pairp(x) {
        if al_truthy(&(xaire_proper_list_p(x))) {
            ((xaire_list_len(x) == 2) && (xaire_ident_str(head(x)) == "default"))
        } else {
            None
        }
    } else {
        None
    }
}

/// Recognizes head tags of structured operands (i, f, sym, str, data, type, kind, fact, blk) to disambiguate flat `h.case` arms.
pub fn xaire_op_tag_hd_p(hd: Val) -> bool {
    (
        (hd == "i") ||
        (
            (hd == "f") ||
            (
                (hd == "sym") ||
                (
                    (hd == "str") ||
                    ((hd == "data") || ((hd == "type") || ((hd == "kind") || ((hd == "fact") || (hd == "blk")))))
                )
            )
        )
    )
}

/// Parses ungrouped `h.case` tail entries supporting `(default ...)`, `(key target)` arms, and bare trailing default targets.
pub fn xaire_parse_hcase_flat(xs: XaaeAnyList, acc: XaaeAnyList) -> XaaeParseRes {
    if xs.is_none() {
        xaire_ok(acc)
    } else {
        let x = head(xs);
        let rem = tail(xs);
        if (pairp(x) && al_truthy(&(xaire_proper_list_p(x))) && (xaire_list_len(x) == 2)) {
            let hd = xaire_ident_str(head(x));
            let x1 = nth(1, x);
            if (hd == "default") {
                let dr = xaire_parse_blk_ref(x1);
                if al_truthy(&(xaire_err_p(dr))) {
                    dr
                } else {
                    xaire_parse_hcase_flat(rem, xaire_append(acc, vec![tail(dr)]))
                }
            } else if (al_truthy(&(xaire_op_tag_hd_p(hd))) && (!pairp(x1))) {
                let or1 = xaire_parse_operand(x);
                if al_truthy(&(xaire_err_p(or1))) {
                    or1
                } else {
                    xaire_parse_hcase_flat(rem, xaire_append(acc, vec![tail(or1)]))
                }
            } else {
                let ar = xaire_parse_sw_arm(x);
                if al_truthy(&(xaire_err_p(ar))) {
                    ar
                } else {
                    xaire_parse_hcase_flat(rem, xaire_append(acc, tail(ar)))
                }
            }
        } else if (rem.is_none() && (symbolp(x) || stringp(x))) {
            let dr = xaire_parse_blk_ref(x);
            if al_truthy(&(xaire_err_p(dr))) {
                dr
            } else {
                xaire_parse_hcase_flat(rem, xaire_append(acc, vec![tail(dr)]))
            }
        } else {
            let or1 = xaire_parse_operand(x);
            if al_truthy(&(xaire_err_p(or1))) {
                or1
            } else {
                xaire_parse_hcase_flat(rem, xaire_append(acc, vec![tail(or1)]))
            }
        }
    }
}

/// Parses the arm list and optional `(default ...)` clause of an `h.case` instruction or terminator.
pub fn xaire_parse_hcase_tail(rest: XaaeAnyList) -> XaaeParseRes {
    if rest.is_none() {
        xaire_ok(None)
    } else {
        let r1 = head(rest);
        let tail_2 = tail(rest);
        if (al_truthy(&(xaire_grouped_sw_arms_p(r1))) &&
            (tail_2.is_none() || al_truthy(&(xaire_default_clause_p(head(tail_2)))))) {
            let ar = xaire_parse_sw_arms(r1, None);
            if al_truthy(&(xaire_err_p(ar))) {
                ar
            } else if tail_2.is_none() {
                xaire_ok(tail(ar))
            } else {
                let dr = xaire_parse_blk_ref(nth(1, head(tail_2)));
                let rr = xaire_parse_op_list(tail(tail_2), None);
                if al_truthy(&(xaire_err_p(dr))) {
                    dr
                } else if al_truthy(&(xaire_err_p(rr))) {
                    rr
                } else {
                    xaire_ok(xaire_append(tail(ar), cons(tail(dr), tail(rr))))
                }
            }
        } else {
            xaire_parse_hcase_flat(rest, None)
        }
    }
}

/// Parses a leading type operand followed by ordinary operands for typed AIR-L instructions.
pub fn xaire_parse_typed0_rest(a0: Val, rest: XaaeAnyList) -> XaaeParseRes {
    let r0 = xaire_parse_type_arg0(a0);
    if al_truthy(&(xaire_err_p(r0))) {
        r0
    } else {
        let rr = xaire_parse_op_list(rest, None);
        if al_truthy(&(xaire_err_p(rr))) {
            rr
        } else {
            xaire_ok(cons(tail(r0), tail(rr)))
        }
    }
}

/// Parses a leading symbol operand followed by ordinary operands for named-target instructions.
pub fn xaire_parse_sym0_rest(a0: Val, rest: XaaeAnyList) -> XaaeParseRes {
    let r0 = xaire_parse_sym_arg0(a0);
    if al_truthy(&(xaire_err_p(r0))) {
        r0
    } else {
        let rr = xaire_parse_op_list(rest, None);
        if al_truthy(&(xaire_err_p(rr))) {
            rr
        } else {
            xaire_ok(cons(tail(r0), tail(rr)))
        }
    }
}

/// Dispatches op-specific argument parsing rules (types, symbols, kinds, facts, TC slots, predicates, and `h.case`).
pub fn xaire_parse_op_args(op: String, raw_args: XaaeAnyList) -> XaaeParseRes {
    if raw_args.is_none() {
        xaire_ok(None)
    } else {
        let a0 = head(raw_args);
        let rest = tail(raw_args);
        let n = xaire_list_len(raw_args);
        if al_truthy(&(xaire_op_takes_type0_p(op))) {
            if al_truthy(&(xaire_type_form_p(a0))) {
                xaire_parse_typed0_rest(a0, rest)
            } else {
                xaire_parse_op_list(raw_args, None)
            }
        } else if ((op == "l.tc.load") || (op == "l.tc.store")) {
            if ((((op == "l.tc.load") && (n >= 2)) || ((op == "l.tc.store") && (n >= 3))) &&
                al_truthy(&(xaire_type_form_p(a0)))) {
                let r0 = xaire_parse_type_arg0(a0);
                let r1 = xaire_parse_sym_arg0(head(rest));
                let rr = xaire_parse_op_list(tail(rest), None);
                if al_truthy(&(xaire_err_p(r0))) {
                    r0
                } else if al_truthy(&(xaire_err_p(r1))) {
                    r1
                } else if al_truthy(&(xaire_err_p(rr))) {
                    rr
                } else {
                    xaire_ok(cons(tail(r0), cons(tail(r1), tail(rr))))
                }
            } else {
                xaire_parse_sym0_rest(a0, rest)
            }
        } else if ((op == "l.store.wb") && (n == 4) && al_truthy(&(xaire_type_form_p(a0)))) {
            xaire_parse_typed0_rest(a0, rest)
        } else if (((op == "l.zext") ||
                (op == "l.sext") ||
                (op == "l.trunc") ||
                (op == "l.bitcast") ||
                (op == "v.broadcast") ||
                (op == "v.movemask") ||
                (op == "v.widen")) &&
            (n == 2) &&
            al_truthy(&(xaire_type_form_p(a0)))) {
            xaire_parse_typed0_rest(a0, rest)
        } else if ((op == "v.extract") && (n == 3) && al_truthy(&(xaire_type_form_p(a0)))) {
            xaire_parse_typed0_rest(a0, rest)
        } else if al_truthy(&(xaire_op_takes_sym0_p(op))) {
            xaire_parse_sym0_rest(a0, rest)
        } else if ((op == "h.is") || (op == "h.check")) {
            let r0 = xaire_parse_kind_arg0(a0);
            let rr = xaire_parse_op_list(rest, None);
            if al_truthy(&(xaire_err_p(r0))) {
                r0
            } else if al_truthy(&(xaire_err_p(rr))) {
                rr
            } else {
                xaire_ok(cons(tail(r0), tail(rr)))
            }
        } else if ((op == "h.refine") && (n == 2)) {
            let r0 = xaire_parse_operand(a0);
            let r1 = xaire_parse_fact_arg(nth(1, raw_args));
            if al_truthy(&(xaire_err_p(r0))) {
                r0
            } else if al_truthy(&(xaire_err_p(r1))) {
                r1
            } else {
                xaire_ok(vec![tail(r0), tail(r1)])
            }
        } else if ((op == "h.catch.enter") && (n == 1)) {
            let br1 = if (pairp(a0) && al_truthy(&(xaire_proper_list_p(a0))) && (xaire_ident_str(head(a0)) == "blk")) {
                xaire_parse_blk_ref(tail(a0))
            } else {
                xaire_parse_blk_ref(a0)
            };
            if al_truthy(&(xaire_err_p(br1))) {
                br1
            } else {
                xaire_ok(vec![tail(br1)])
            }
        } else if ((op == "l.fcmp") &&
            (n == 3) &&
            (symbolp(a0) ||
                stringp(a0) ||
                (pairp(a0) && al_truthy(&(xaire_proper_list_p(a0))) && (xaire_ident_str(head(a0)) == "sym")))) {
            xaire_parse_sym0_rest(a0, rest)
        } else if ((op == "v.reduce") &&
            ((n == 2) || (n == 3)) &&
            (symbolp(a0) ||
                stringp(a0) ||
                (pairp(a0) && al_truthy(&(xaire_proper_list_p(a0))) && (xaire_ident_str(head(a0)) == "sym")))) {
            xaire_parse_sym0_rest(a0, rest)
        } else if ((op == "l.fence") && (n == 1) && symbolp(a0)) {
            xaire_ok(vec![vec![sym("imm-sym"), symbol_to_string(a0)]])
        } else if ((op == "h.struct.new") || ((op == "h.struct.get") && (n == 3))) {
            let k0 = xaire_ident_str(a0);
            if (stringp(k0) && (!xaire_kind_info(k0).is_none())) {
                let rr = xaire_parse_op_list(rest, None);
                if al_truthy(&(xaire_err_p(rr))) {
                    rr
                } else {
                    xaire_ok(cons(vec![sym("imm-kind"), k0], tail(rr)))
                }
            } else {
                xaire_parse_op_list(raw_args, None)
            }
        } else if (op == "h.case") {
            let r0 = xaire_parse_operand(a0);
            let rr = xaire_parse_hcase_tail(rest);
            if al_truthy(&(xaire_err_p(r0))) {
                r0
            } else if al_truthy(&(xaire_err_p(rr))) {
                rr
            } else {
                xaire_ok(cons(tail(r0), tail(rr)))
            }
        } else {
            xaire_parse_op_list(raw_args, None)
        }
    }
}

/// Identifies trailing instruction metadata clauses: `facts`, `src`, `ord`, `reuse`, `cap`, `eff`, `attr`.
pub fn xaire_clause_head_p(x: Val) -> bool {
    if (pairp(x) && al_truthy(&(xaire_proper_list_p(x)))) {
        let hd = xaire_ident_str(head(x));
        (
            (hd == "facts") ||
            (
                (hd == "src") ||
                ((hd == "ord") || ((hd == "reuse") || ((hd == "cap") || ((hd == "eff") || (hd == "attr")))))
            )
        )
    } else {
        None
    }
}

/// Peels recognized trailing metadata clauses off a reversed argument list, preserving operand order.
pub fn xaire_split_tail_clauses(rev_xs: XaaeAnyList, clauses: XaaeAnyList) -> (XaaeAnyList, XaaeAnyList) {
    if (pairp(rev_xs) && al_truthy(&(xaire_clause_head_p(head(rev_xs))))) {
        xaire_split_tail_clauses(tail(rev_xs), cons(head(rev_xs), clauses))
    } else {
        cons(reverse(rev_xs), clauses)
    }
}

/// Parses trailing metadata clauses into `(facts src attrs)` for instructions and terminators.
pub fn xaire_parse_clauses(xs: XaaeAnyList, facts: XaaeAnyList, src: Val, attrs: XaaeAnyList) -> XaaeParseRes {
    if xs.is_none() {
        xaire_ok(vec![facts, src, reverse(attrs)])
    } else {
        let cl = head(xs);
        if (!(pairp(cl) && al_truthy(&(xaire_proper_list_p(cl))))) {
            xaire_err("malformed trailing clause")
        } else {
            let hd = xaire_ident_str(head(cl));
            if (hd == "facts") {
                let fr = xaire_parse_facts_loop(tail(cl), None);
                if al_truthy(&(xaire_err_p(fr))) {
                    fr
                } else {
                    xaire_parse_clauses(tail(xs), xaire_append(facts, tail(fr)), src, attrs)
                }
            } else if (hd == "src") {
                xaire_parse_clauses(tail(xs), facts, nth(1, cl), attrs)
            } else if (hd == "ord") {
                xaire_parse_clauses(tail(xs), facts, src, cons(vec!["ord", xaire_ident_str(nth(1, cl))], attrs))
            } else if (hd == "reuse") {
                let rv = (if (xaire_list_len(cl) == 2) { nth(1, cl) } else { true });
                xaire_parse_clauses(tail(xs), facts, src, cons(vec!["reuse", (!rv.is_none())], attrs))
            } else if (hd == "attr") {
                xaire_parse_clauses(tail(xs), facts, src, cons(vec![xaire_ident_str(nth(1, cl)), nth(2, cl)], attrs))
            } else {
                xaire_parse_clauses(tail(xs), facts, src, attrs)
            }
        }
    }
}

/// Parses one SSA destination binding as `name` (default val) or `(name type)`.
pub fn xaire_parse_dst_spec(spec: Val) -> XaaeParseRes {
    if (symbolp(spec) || stringp(spec)) {
        let nm = xaire_val_ident_str(spec);
        if nm.is_none() {
            xaire_err("invalid dst name")
        } else {
            xaire_ok(vec![nm, "val"])
        }
    } else if (pairp(spec) && al_truthy(&(xaire_proper_list_p(spec))) && (xaire_list_len(spec) == 2)) {
        let nm = xaire_val_ident_str(head(spec));
        let tr = xaire_parse_type(nth(1, spec));
        if nm.is_none() {
            xaire_err("invalid dst name")
        } else if al_truthy(&(xaire_err_p(tr))) {
            tr
        } else {
            xaire_ok(vec![nm, tail(tr)])
        }
    } else {
        xaire_err("malformed dst spec")
    }
}

/// Parses a list of SSA destination specifications for multi-result instructions.
pub fn xaire_parse_dsts_loop(xs: XaaeAnyList, acc: XaaeAnyList) -> XaaeParseRes {
    xaire_parse_map_loop(xaire_parse_dst_spec, xs, acc)
}

/// Disambiguates a single typed destination `(x i64)` from a 2-destination list `(x y)` where `y` is not a type.
pub fn xaire_single_typed_dst_p(dst_form: Val) -> bool {
    if pairp(dst_form) {
        if al_truthy(&(xaire_proper_list_p(dst_form))) {
            (
                (xaire_list_len(dst_form) == 2) &&
                (
                    (!xaire_val_ident_str(head(dst_form)).is_none()) &&
                    (!(al_truthy(&(xaire_err_p(xaire_parse_type(nth(1, dst_form)))))))
                )
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Parses the LHS destination specification of `(= dsts (op ...))` (empty, single bare/typed, or multi-result list).
pub fn xaire_parse_dsts(dst_form: Val) -> XaaeParseRes {
    if dst_form.is_none() {
        xaire_ok(None)
    } else if symbolp(dst_form) {
        let nm = xaire_val_ident_str(dst_form);
        if nm.is_none() {
            xaire_err("invalid dst")
        } else {
            xaire_ok(vec![vec![nm, "val"]])
        }
    } else if al_truthy(&(xaire_single_typed_dst_p(dst_form))) {
        let tr = xaire_parse_type(nth(1, dst_form));
        xaire_ok(vec![vec![xaire_val_ident_str(head(dst_form)), tail(tr)]])
    } else if (pairp(dst_form) && al_truthy(&(xaire_proper_list_p(dst_form)))) {
        xaire_parse_dsts_loop(dst_form, None)
    } else {
        xaire_err("malformed dst list")
    }
}

/// Cache the opcode for case dispatch while retaining the spelling for traps and sub-operations.
// local
fn xaire_inst_tag(head_2: Val, op: Option<String>) -> Val {
    if symbolp(head_2) {
        head_2
    } else if op.is_none() {
        None
    } else {
        let tag = string_to_symbol(op);
        if (tag.to_string() == op) {
            tag
        } else {
            None
        }
    }
}

/// Parses a non-terminator AIR instruction (`(= dsts (op ...))` or void `(op ...)`) with trailing clauses.
pub fn xaire_parse_inst(form: Val) -> XaaeParseRes {
    if (!(pairp(form) && al_truthy(&(xaire_proper_list_p(form))))) {
        xaire_err("malformed instruction")
    } else {
        let hd = xaire_ident_str(head(form));
        if (hd == "=") {
            if (xaire_list_len(form) < 3) {
                xaire_err("(= dst (op ...)) requires dst and op")
            } else {
                let dr = xaire_parse_dsts(nth(1, form));
                let opform = nth(2, form);
                let clauses = tail(tail(tail(form)));
                if al_truthy(&(xaire_err_p(dr))) {
                    dr
                } else if (!(pairp(opform) && al_truthy(&(xaire_proper_list_p(opform))))) {
                    xaire_err("expected (op ...) in =")
                } else {
                    let op = xaire_ident_str(head(opform));
                    let ar = (if op.is_none() { xaire_err("empty op") } else { xaire_parse_op_args(op, tail(opform)) });
                    let cr = xaire_parse_clauses(clauses, None, None, None);
                    if al_truthy(&(xaire_err_p(ar))) {
                        ar
                    } else if al_truthy(&(xaire_err_p(cr))) {
                        cr
                    } else {
                        let ci = tail(cr);
                        xaire_ok(vec![xaire_inst_tag(head(opform), op), tail(dr), op, tail(ar), nth(0, ci), nth(1, ci), nth(2, ci)])
                    }
                }
            }
        } else {
            let split = xaire_split_tail_clauses(reverse(tail(form)), None);
            let raw_args = head(split);
            let clauses = tail(split);
            let ar = (if hd.is_none() { xaire_err("empty op") } else { xaire_parse_op_args(hd, raw_args) });
            let cr = xaire_parse_clauses(clauses, None, None, None);
            if al_truthy(&(xaire_err_p(ar))) {
                ar
            } else if al_truthy(&(xaire_err_p(cr))) {
                cr
            } else {
                let ci = tail(cr);
                xaire_ok(vec![xaire_inst_tag(head(form), hd), None, hd, tail(ar), nth(0, ci), nth(1, ci), nth(2, ci)])
            }
        }
    }
}

/// Splits flat ungrouped `switch` arms from the mandatory `(default target)` clause.
pub fn xaire_split_switch_flat(xs: XaaeAnyList, acc: XaaeAnyList) -> XaaeParseRes {
    if xs.is_none() {
        xaire_err("switch missing (default ...)")
    } else if al_truthy(&(xaire_default_clause_p(head(xs)))) {
        xaire_ok(vec![reverse(acc), head(xs), tail(xs)])
    } else {
        xaire_split_switch_flat(tail(xs), cons(head(xs), acc))
    }
}

/// Parses a block terminator (`br`, `jump`, `switch`, `ret`, `tailcall*`, `h.catch-ret`, `trap`, `h.case`, `unreachable`).
pub fn xaire_parse_term(form: Val) -> XaaeParseRes {
    if (!(pairp(form) && al_truthy(&(xaire_proper_list_p(form))))) {
        xaire_err("malformed terminator")
    } else {
        let op = xaire_ident_str(head(form));
        if op.is_none() {
            xaire_err("empty terminator op")
        } else if (op == "br") {
            let raw = tail(form);
            if (xaire_list_len(raw) < 3) {
                xaire_err("br requires cond and 2 targets")
            } else {
                let cnd = xaire_parse_operand(nth(0, raw));
                let b1 = xaire_parse_blk_ref(nth(1, raw));
                let b2 = xaire_parse_blk_ref(nth(2, raw));
                let cr = xaire_parse_clauses(tail(tail(tail(raw))), None, None, None);
                if al_truthy(&(xaire_err_p(cnd))) {
                    cnd
                } else if al_truthy(&(xaire_err_p(b1))) {
                    b1
                } else if al_truthy(&(xaire_err_p(b2))) {
                    b2
                } else if al_truthy(&(xaire_err_p(cr))) {
                    cr
                } else {
                    xaire_ok(vec![xaire_inst_tag(head(form), op), op, vec![tail(cnd), tail(b1), tail(b2)]])
                }
            }
        } else if (op == "jump") {
            let raw = tail(form);
            if raw.is_none() {
                xaire_err("jump requires target")
            } else {
                let split = xaire_split_tail_clauses(reverse(tail(raw)), None);
                let ra = cons(head(raw), head(split));
                let cr = xaire_parse_clauses(tail(split), None, None, None);
                let br1 = if ((xaire_list_len(ra) == 1) && pairp(head(ra))) {
                    xaire_parse_blk_ref(head(ra))
                } else {
                    {
                        let bn = xaire_ident_str(head(ra));
                        let ar = xaire_parse_blk_ref_args(tail(ra), None);
                        if bn.is_none() {
                            xaire_err("invalid jump target")
                        } else if al_truthy(&(xaire_err_p(ar))) {
                            ar
                        } else {
                            xaire_ok(vec![sym("blk-ref"), bn, tail(ar)])
                        }
                    }
                };
                if al_truthy(&(xaire_err_p(br1))) {
                    br1
                } else if al_truthy(&(xaire_err_p(cr))) {
                    cr
                } else {
                    xaire_ok(vec![xaire_inst_tag(head(form), op), op, vec![tail(br1)], nth(2, tail(cr))])
                }
            }
        } else if (op == "switch") {
            let raw = tail(form);
            if (xaire_list_len(raw) < 2) {
                xaire_err("switch requires value, arms, default")
            } else {
                let vr = xaire_parse_operand(head(raw));
                let rest = tail(raw);
                if al_truthy(&(xaire_err_p(vr))) {
                    vr
                } else {
                    let r1 = head(rest);
                    if (al_truthy(&(xaire_grouped_sw_arms_p(r1))) &&
                        (xaire_list_len(rest) >= 2) &&
                        al_truthy(&(xaire_default_clause_p(nth(1, rest))))) {
                        let ar = xaire_parse_sw_arms(r1, None);
                        let dr = xaire_parse_blk_ref(nth(1, nth(1, rest)));
                        if al_truthy(&(xaire_err_p(ar))) {
                            ar
                        } else if al_truthy(&(xaire_err_p(dr))) {
                            dr
                        } else {
                            xaire_ok(vec![xaire_inst_tag(head(form), op), op, cons(tail(vr), xaire_append(tail(ar), vec![tail(dr)]))])
                        }
                    } else {
                        let sr = xaire_split_switch_flat(rest, None);
                        if al_truthy(&(xaire_err_p(sr))) {
                            sr
                        } else {
                            let si = tail(sr);
                            let ar = xaire_parse_sw_arms(nth(0, si), None);
                            let dr = xaire_parse_blk_ref(nth(1, nth(1, si)));
                            if al_truthy(&(xaire_err_p(ar))) {
                                ar
                            } else if al_truthy(&(xaire_err_p(dr))) {
                                dr
                            } else {
                                xaire_ok(vec![xaire_inst_tag(head(form), op), op, cons(tail(vr), xaire_append(tail(ar), vec![tail(dr)]))])
                            }
                        }
                    }
                }
            }
        } else {
            let split = xaire_split_tail_clauses(reverse(tail(form)), None);
            let ar = xaire_parse_op_args(op, head(split));
            let cr = xaire_parse_clauses(tail(split), None, None, None);
            if al_truthy(&(xaire_err_p(ar))) {
                ar
            } else if al_truthy(&(xaire_err_p(cr))) {
                cr
            } else {
                xaire_ok(vec![xaire_inst_tag(head(form), op), op, tail(ar), nth(2, tail(cr))])
            }
        }
    }
}

/// Parses a block's instruction sequence and final terminator, rejecting empty blocks without a terminator.
pub fn xaire_parse_blk_body(xs: XaaeAnyList, acc: XaaeAnyList) -> XaaeParseRes {
    if xs.is_none() {
        xaire_err("block missing terminator")
    } else if tail(xs).is_none() {
        let tr = xaire_parse_term(head(xs));
        if al_truthy(&(xaire_err_p(tr))) {
            tr
        } else {
            xaire_ok(cons(reverse(acc), tail(tr)))
        }
    } else {
        let ir = xaire_parse_inst(head(xs));
        if al_truthy(&(xaire_err_p(ir))) {
            ir
        } else {
            xaire_parse_blk_body(tail(xs), cons(tail(ir), acc))
        }
    }
}

/// Parses `(block name (params...) [(attrs ...)] insts... term)` into a `blk` record with a vector of instructions.
pub fn xaire_parse_block(form: Val) -> XaaeParseRes {
    if (!(pairp(form) && al_truthy(&(xaire_proper_list_p(form))) && (xaire_list_len(form) >= 4))) {
        xaire_err("malformed block")
    } else {
        let hd = xaire_ident_str(head(form));
        let bname = xaire_ident_str(nth(1, form));
        let pforms = nth(2, form);
        let rest = tail(tail(tail(form)));
        if (!(hd == "block")) {
            xaire_err("expected (block ...)")
        } else if bname.is_none() {
            xaire_err("invalid block name")
        } else if (!al_truthy(&(xaire_proper_list_p(pforms)))) {
            xaire_err("block params must be list")
        } else {
            let pr = xaire_parse_params_loop(pforms, None);
            if al_truthy(&(xaire_err_p(pr))) {
                pr
            } else {
                let has_attrs = if pairp(rest) {
                    if pairp(head(rest)) {
                        if al_truthy(&(xaire_proper_list_p(head(rest)))) {
                            (xaire_ident_str(head(head(rest))) == "attrs")
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                };
                let body = (if al_truthy(&(has_attrs)) { tail(rest) } else { rest });
                let br1 = xaire_parse_blk_body(body, None);
                if al_truthy(&(xaire_err_p(br1))) {
                    br1
                } else {
                    xaire_ok(vec![sym("blk"), bname, tail(pr), xaire_list_to_vec(head(tail(br1))), tail(tail(br1))])
                }
            }
        }
    }
}

/// Records declared parameter types into a function's `valtypes` map for width-sensitive AIR-L ops.
pub fn xaire_reg_params_types(params: XaaeAnyList, valtypes: XaaeStrMap) -> XaaeStrMap {
    if params.is_none() {
        valtypes
    } else {
        let p = head(params);
        xaire_reg_params_types(tail(params), map_put(valtypes, nth(0, p), nth(1, p)))
    }
}

/// Records declared SSA destination types into a function's `valtypes` map.
pub fn xaire_reg_dsts_types(dsts: XaaeAnyList, op: String, args: XaaeAnyList, valtypes: XaaeStrMap) -> XaaeStrMap {
    if dsts.is_none() {
        valtypes
    } else {
        let d = head(dsts);
        let dname = nth(0, d);
        let __th_1 = d;
        let __th_2 = nth(1, __th_1);
        let __th_3 = map_put(valtypes, dname, __th_2);
        xaire_reg_dsts_types(tail(dsts), op, args, __th_3)
    }
}

/// Walks a block's instruction vector to register all SSA destination types in `valtypes`.
pub fn xaire_reg_insts_types(insts: XaaeAnyVec, i: i64, n: i64, valtypes: XaaeStrMap) -> XaaeStrMap {
    if (i >= n) {
        valtypes
    } else {
        let ins = al_vec_ref(insts, i);
        xaire_reg_insts_types(insts, al_wrap((i + 1)), n, xaire_reg_dsts_types(nth(1, ins), nth(2, ins), nth(3, ins), valtypes))
    }
}

/// Parses all basic blocks of a function into a block list, tracking the entry block name and accumulated `valtypes`.
pub fn xaire_parse_blocks_loop(bforms: XaaeAnyList, blks_rev: XaaeAnyList, first_blk: Val, valtypes: XaaeStrMap) -> XaaeParseRes {
    if bforms.is_none() {
        xaire_ok(vec![reverse(blks_rev), first_blk, valtypes])
    } else {
        let br1 = xaire_parse_block(head(bforms));
        if al_truthy(&(xaire_err_p(br1))) {
            br1
        } else {
            let blk = tail(br1);
            let bn = nth(1, blk);
            let fb = (if first_blk.is_none() { bn } else { first_blk });
            let vt1 = xaire_reg_params_types(nth(2, blk), valtypes);
            let insts = nth(3, blk);
            let vt2 = xaire_reg_insts_types(insts, 0, insts.len(), vt1);
            xaire_parse_blocks_loop(tail(bforms), cons(blk, blks_rev), fb, vt2)
        }
    }
}

/// Parses `(func name (params...) [-> (rets...)] [(attrs ...)] blocks...)` into a compiled `fn` vector.
pub fn xaire_parse_func(form: Val) -> XaaeParseRes {
    if (!(pairp(form) && al_truthy(&(xaire_proper_list_p(form))) && (xaire_list_len(form) >= 4))) {
        xaire_err("malformed func")
    } else {
        let hd = xaire_ident_str(head(form));
        let fname = xaire_ident_str(nth(1, form));
        let pforms = nth(2, form);
        let after_p = tail(tail(tail(form)));
        if (!(hd == "func")) {
            xaire_err("expected (func ...)")
        } else if fname.is_none() {
            xaire_err("invalid func name")
        } else if (!al_truthy(&(xaire_proper_list_p(pforms)))) {
            xaire_err("func params must be list")
        } else {
            let pr = xaire_parse_params_loop(pforms, None);
            if al_truthy(&(xaire_err_p(pr))) {
                pr
            } else {
                let has_arrow = (pairp(after_p) && (xaire_ident_str(head(after_p)) == "->"));
                let rr = if al_truthy(&(has_arrow)) {
                    if (pairp(tail(after_p)) && al_truthy(&(xaire_proper_list_p(nth(1, after_p))))) {
                        xaire_parse_rets_loop(nth(1, after_p), None)
                    } else {
                        xaire_err("-> must be followed by return types")
                    }
                } else {
                    xaire_ok(None)
                };
                let body0 = (if al_truthy(&(has_arrow)) { tail(tail(after_p)) } else { after_p });
                if al_truthy(&(xaire_err_p(rr))) {
                    rr
                } else {
                    let has_attrs = if pairp(body0) {
                        if pairp(head(body0)) {
                            if al_truthy(&(xaire_proper_list_p(head(body0)))) {
                                (xaire_ident_str(head(head(body0))) == "attrs")
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    };
                    let bforms = (if al_truthy(&(has_attrs)) { tail(body0) } else { body0 });
                    if bforms.is_none() {
                        xaire_err("func requires at least one block")
                    } else {
                        let br1 = xaire_parse_blocks_loop(bforms, None, None, xaire_reg_params_types(tail(pr), HashMap::new()));
                        if al_truthy(&(xaire_err_p(br1))) {
                            br1
                        } else {
                            let bi = tail(br1);
                            xaire_ok(vec![
                                sym("fn"),
                                fname,
                                tail(pr),
                                tail(rr),
                                None,
                                nth(1, bi),
                                nth(2, bi),
                                (if al_truthy(&(has_attrs)) { tail(head(body0)) } else { None }),
                                None,
                                -1,
                                nth(0, bi),
                                None,
                                None
                            ])
                        }
                    }
                }
            }
        }
    }
}

/// Checks that a data payload element is an integer byte in 0..255.
pub fn xaire_byte_int_p(x: Val) -> bool {
    (numberp(x) && ((!f64p(x)) && ((x >= 0) && (x <= 255))))
}

/// Validates that a list contains only integer byte values 0..255.
pub fn xaire_byte_list_ok_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        if al_truthy(&(xaire_byte_int_p(head(xs)))) {
            xaire_byte_list_ok_p(tail(xs))
        } else {
            None
        }
    } else {
        None
    }
}

/// Validates and extracts byte elements 0..255 from a vector data payload.
pub fn xaire_byte_vec_to_list(v: XaaeAnyVec, i: i64, n: i64, acc: XaaeIntList) -> Val {
    if (i >= n) {
        (true, reverse(acc))
    } else {
        let b = al_vec_ref(v, i);
        if al_truthy(&(xaire_byte_int_p(b))) {
            xaire_byte_vec_to_list(v, al_wrap((i + 1)), n, cons(b, acc))
        } else {
            (None, "invalid byte in vector")
        }
    }
}

/// Accepts either a list or vector of bytes 0..255 for `bytes` and `raw` data declarations.
pub fn xaire_extract_byte_list(payload: Val) -> Val {
    if al_truthy(&(xaire_byte_list_ok_p(payload))) {
        (true, payload)
    } else if vecp(payload) {
        xaire_byte_vec_to_list(payload, 0, payload.len(), None)
    } else {
        (None, "expected list or vector of bytes 0..255")
    }
}

/// Converts a list of byte integers into a host byte-string.
pub fn xaire_byte_list_to_str_loop(bs: XaaeIntList, acc: XaaeStrList) -> String {
    if bs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xaire_byte_list_to_str_loop(tail(bs), cons(bytes_byte(head(bs)), acc))
    }
}

/// Encodes a host string as a NUL-terminated list of byte integers for `raw` data materialization.
pub fn xaire_str_to_cbytes_loop(s: String, i: i64, n: i64, acc: XaaeIntList) -> XaaeIntList {
    if (i >= n) {
        reverse(cons(0, acc))
    } else {
        xaire_str_to_cbytes_loop(s, al_wrap((i + 1)), n, cons(al_at(s, i), acc))
    }
}

/// Resolves a `(data label kind payload)` declaration into its runtime value or deferred `xaire-raw-bytes` buffer.
pub fn xaire_resolve_data_val(kind: String, payload: Val) -> Val {
    if (kind == "string") {
        (true, (if stringp(payload) { payload } else { payload.to_string() }))
    } else if (kind == "bytes") {
        if stringp(payload) {
            (true, payload)
        } else {
            let (ok, bs) = xaire_extract_byte_list(payload);
            if ok.is_none() {
                (None, concat("invalid bytes payload: ", bs))
            } else {
                (true, xaire_byte_list_to_str_loop(bs, None))
            }
        }
    } else if (kind == "raw") {
        if (numberp(payload) && (!f64p(payload))) {
            (true, xaire_mk_i64(payload))
        } else if stringp(payload) {
            (true, vec![sym("xaire-raw-bytes"), xaire_str_to_cbytes_loop(payload, 0, payload.len(), None)])
        } else {
            let (ok, bs) = xaire_extract_byte_list(payload);
            if ok.is_none() {
                (None, concat("invalid raw payload: ", bs))
            } else {
                (true, vec![sym("xaire-raw-bytes"), bs])
            }
        }
    } else if (kind == "symbol") {
        (true, (if symbolp(payload) { payload } else { string_to_symbol(payload.to_string()) }))
    } else if (kind == "bigint") {
        if (numberp(payload) && (!f64p(payload))) {
            (true, payload)
        } else if stringp(payload) {
            let iv = xaire_parse_int_str(payload);
            if numberp(iv) {
                (true, iv)
            } else {
                (None, concat("invalid bigint payload: ", payload))
            }
        } else {
            (None, "invalid bigint payload")
        }
    } else if (kind == "f64") {
        if f64p(payload) {
            (true, payload)
        } else if numberp(payload) {
            (true, f64(payload))
        } else if (stringp(payload) || symbolp(payload)) {
            let s = (if symbolp(payload) { symbol_to_string(payload) } else { payload });
            let fv = xaire_parse_f64_str(s);
            if f64p(fv) {
                (true, fv)
            } else {
                (None, concat("invalid f64 payload: ", s))
            }
        } else {
            (None, "invalid f64 payload")
        }
    } else if (kind == "vec") {
        (true, (if vecp(payload) { payload } else { (if payload.is_none() { vec![] } else { (if al_truthy(&(xaire_proper_list_p(payload))) { xaire_list_to_vec(payload) } else { vec![payload] }) }) }))
    } else if (kind == "pair") {
        (true, payload)
    } else {
        (true, payload)
    }
}

/// Parses top-level `(air-module ...)` items (`attrs`, `data`, `func`) into data/function maps and declaration order.
pub fn xaire_parse_mod_items(items: XaaeAnyList, data_map: XaaeStrMap, fn_map: XaaeStrMap, fn_order: XaaeStrList) -> XaaeParseRes {
    if items.is_none() {
        xaire_ok(vec![data_map, fn_map, reverse(fn_order)])
    } else {
        let it = head(items);
        if (!(pairp(it) && al_truthy(&(xaire_proper_list_p(it))))) {
            xaire_err("malformed module item")
        } else {
            let hd = xaire_ident_str(head(it));
            if (hd == "attrs") {
                xaire_parse_mod_items(tail(items), data_map, fn_map, fn_order)
            } else if (hd == "data") {
                if (!(xaire_list_len(it) == 4)) {
                    xaire_err("(data LABEL KIND PAYLOAD) expects 3 args")
                } else {
                    let lbl = xaire_ident_str(nth(1, it));
                    let kind = xaire_ident_str(nth(2, it));
                    let pl = nth(3, it);
                    if (lbl.is_none() || kind.is_none()) {
                        xaire_err("invalid data label/kind")
                    } else {
                        let (ok, dv) = xaire_resolve_data_val(kind, pl);
                        if ok.is_none() {
                            xaire_err(dv)
                        } else {
                            xaire_parse_mod_items(tail(items), map_put(data_map, lbl, dv), fn_map, fn_order)
                        }
                    }
                }
            } else if (hd == "func") {
                let fr = xaire_parse_func(it);
                if al_truthy(&(xaire_err_p(fr))) {
                    fr
                } else {
                    let fn_ = tail(fr);
                    xaire_parse_mod_items(tail(items), data_map, map_put(fn_map, al_at(fn_, 1), fn_), cons(al_at(fn_, 1), fn_order))
                }
            } else {
                xaire_err(concat("unknown module item ", (if stringp(hd) { hd } else { "" })))
            }
        }
    }
}

/// Parses a full AIR-H/AIR-L module string into a `mod` record, reporting syntax or schema errors without crashing.
pub fn xaire_parse_module(src: Val) -> XaaeParseRes {
    if (!stringp(src)) {
        xaire_err("expected string AIR source")
    } else {
        let pr = xaire_safe_parse_lisp(src);
        if al_truthy(&(xaire_err_p(pr))) {
            pr
        } else {
            let forms = tail(pr);
            if forms.is_none() {
                xaire_err("empty AIR source")
            } else if pairp(tail(forms)) {
                xaire_err("expected single (air-module ...) form")
            } else {
                let m = head(forms);
                if (!(pairp(m) &&
                    al_truthy(&(xaire_proper_list_p(m))) &&
                    (xaire_list_len(m) >= 2) &&
                    (xaire_ident_str(head(m)) == "air-module"))) {
                    xaire_err("expected (air-module NAME ...)")
                } else {
                    let ir = xaire_parse_mod_items(tail(tail(m)), HashMap::new(), HashMap::new(), None);
                    if al_truthy(&(xaire_err_p(ir))) {
                        ir
                    } else {
                        let info = tail(ir);
                        xaire_ok(vec![sym("mod"), xaire_ident_str(nth(1, m)), nth(0, info), nth(1, info), nth(2, info)])
                    }
                }
            }
        }
    }
}

/// Engine state is private to the interpreter; AIR values never observe this representation.
pub type XaaeState = Vec<Val>;

/// Reads slot 0 of engine state: the currently executing function record.
// macro
pub fn xaire_st_fn(st: Val) -> Val {
    vec![sym("vec-ref"), st, 0]
}

/// Reads slot 1 of engine state: the currently executing basic block record.
// macro
pub fn xaire_st_blk(st: Val) -> Val {
    vec![sym("vec-ref"), st, 1]
}

/// Reads slot 2 of engine state: the instruction index within the current block.
// macro
pub fn xaire_st_pc(st: Val) -> Val {
    vec![sym("vec-ref"), st, 2]
}

/// Reads slot 3 of engine state: the SSA variable environment map (plus symbol-keyed MV result-count tables).
// macro
pub fn xaire_st_env(st: Val) -> Val {
    vec![sym("vec-ref"), st, 3]
}

/// Reads slot 4 of engine state: the explicit call-return frame stack.
// local
fn xaire_st_cstk(st: XaaeState) -> XaaeAnyList {
    st[4]
}

/// Reads slot 5 of engine state: the dynamic `h.catch.enter` handler stack.
// local
fn xaire_st_kstk(st: XaaeState) -> XaaeAnyList {
    st[5]
}

/// Reads slot 6 of engine state: the active arena stack of `(gen-id . owner-fid)` pairs.
// macro
pub fn xaire_st_astk(st: Val) -> Val {
    vec![sym("vec-ref"), st, 6]
}

/// Reads slot 7 of engine state: the next monotonic arena generation counter.
// macro
pub fn xaire_st_ngen(st: Val) -> Val {
    vec![sym("vec-ref"), st, 7]
}

/// Reads slot 8 of engine state: the map of exited/dead arena generations for UAF detection.
// macro
pub fn xaire_st_dgen(st: Val) -> Val {
    vec![sym("vec-ref"), st, 8]
}

/// Reads slot 9 of engine state: the map from 8-byte aligned heap addresses to owning arena generations.
// local
fn xaire_st_agen(st: XaaeState) -> XaaeIntMap {
    st[9]
}

/// Reads slot 10 of engine state: the virtual memory map of 8-byte aligned addresses to words.
// macro
pub fn xaire_st_mem(st: Val) -> Val {
    vec![sym("vec-ref"), st, 10]
}

/// Reads slot 11 of engine state: the virtual heap bump pointer.
// local
fn xaire_st_hp(st: XaaeState) -> Val {
    st[11]
}

/// Reads slot 12 of engine state: the simulated Thread Context slot map.
// macro
pub fn xaire_st_tc(st: Val) -> Val {
    vec![sym("vec-ref"), st, 12]
}

/// Reads slot 13 of engine state: remaining execution fuel before trapping with `fuel`.
// macro
pub fn xaire_st_fuel(st: Val) -> Val {
    vec![sym("vec-ref"), st, 13]
}

/// Reads slot 14 of engine state: the monotonic cycle counter returned by `l.cycles`.
// local
fn xaire_st_cyc(st: XaaeState) -> Val {
    st[14]
}

/// Reads slot 15 of engine state: the module `(data ...)` label-to-value map.
// macro
pub fn xaire_st_data(st: Val) -> Val {
    vec![sym("vec-ref"), st, 15]
}

/// Reads slot 16 of engine state: the module function-name-to-record map.
// macro
pub fn xaire_st_fmap(st: Val) -> Val {
    vec![sym("vec-ref"), st, 16]
}

/// Reads slot 17 of engine state: the `--check-facts` dynamic verification toggle.
// macro
pub fn xaire_st_chkf(st: Val) -> Val {
    vec![sym("vec-ref"), st, 17]
}

/// Reads slot 18 of engine state: the next monotonic call frame id counter.
// local
fn xaire_st_nfid(st: XaaeState) -> i64 {
    st[18]
}

/// Reads slot 19 of engine state: the current call frame id used to scope catch/arena frames and O(1) TCO.
// local
fn xaire_st_cfid(st: XaaeState) -> i64 {
    st[19]
}

/// Reads slot 20 of engine state: the map from heap allocation base addresses to byte sizes for evacuation.
// local
fn xaire_st_asize(st: XaaeState) -> XaaeIntMap {
    st[20]
}

/// Reads slot 21 of engine state: the active closure value exposed by `l.clo.self`.
// local
fn xaire_st_cur_clo(st: XaaeState) -> Val {
    st[21]
}

/// Advances engine state to the next block/PC/environment while decrementing fuel and incrementing cycles by 1.
// local
fn xaire_st_with_pc(st: XaaeState, fn_: Vec<Val>, blk: Vec<Val>, pc: i64, env: XaaeEnvMap) -> XaaeState {
    vec![
        fn_,
        blk,
        pc,
        env,
        st[4],
        st[5],
        st[6],
        st[7],
        st[8],
        st[9],
        st[10],
        st[11],
        st[12],
        (st[13] - 1),
        (st[14] + 1),
        st[15],
        st[16],
        st[17],
        st[18],
        st[19],
        st[20],
        st[21]
    ]
}

/// Updates engine state after a memory, heap, or TC mutation while charging the operation's fuel cost.
// local
fn xaire_st_with_mem(st: XaaeState, pc: i64, env: XaaeEnvMap, agen: XaaeIntMap, mem: XaaeMemMap, hp: Val, tc: XaaeMemMap, fuel_cost: Val, asize: XaaeIntMap) -> XaaeState {
    vec![
        st[0],
        st[1],
        pc,
        env,
        st[4],
        st[5],
        st[6],
        st[7],
        st[8],
        agen,
        mem,
        hp,
        tc,
        (st[13] - fuel_cost),
        (st[14] + fuel_cost),
        st[15],
        st[16],
        st[17],
        st[18],
        st[19],
        asize,
        st[21]
    ]
}

/// Unwraps an integer/pointer operand or returns a `type` trap naming the instruction.
pub fn xaire_req_int(v: Val, op: String) -> Val {
    let n = xaire_unwrap_int(v);
    if numberp(n) {
        (true, n)
    } else {
        (None, vec![sym("trap"), "type", concat(op, ": expected integer/ptr, got ", xaire_format_val(v))])
    }
}

/// Unwraps an f64 operand or returns a `type` trap naming the instruction.
pub fn xaire_req_f64(v: Val, op: String) -> Val {
    let x = xaire_unwrap_f64(v);
    if f64p(x) {
        (true, x)
    } else {
        (None, vec![sym("trap"), "type", concat(op, ": expected f64, got ", xaire_format_val(v))])
    }
}

/// Evaluates a parsed AIR operand via dense O(1) register-file indexing, preserving bound nil and operand traps.
// local
fn xaire_eval_op(op: XaaeAnyList, env: XaaeEnvMap, mod_data: XaaeStrMap, valtypes: XaaeStrMap) -> Val {
    let __xar_case_k = head(op);
    if __xar_case_k == sym("var") {
        let r1 = tail(op);
        let nm = head(r1);
        let v = if vecp(env) {
            {
                let r2 = tail(r1);
                let sl = (if pairp(r2) { head(r2) } else { al_map_get_or(al_at(env, 1), nm, -1) });
                if (sl >= 2) {
                    al_at(env, sl)
                } else {
                    xaire_missing_operand
                }
            }
        } else {
            al_map_get_or(env, nm, xaire_missing_operand)
        };
        if al_eq(v, xaire_missing_operand) {
            (None, vec![sym("trap"), "user", concat("undefined SSA variable: ", nm)])
        } else {
            (true, v)
        }
    } else if __xar_case_k == sym("imm-i") {
        (true, xaire_mk_i64(head(tail(op))))
    } else if __xar_case_k == sym("imm-f") {
        (true, xaire_mk_f64(head(tail(op))))
    } else if __xar_case_k == sym("imm-nil") {
        (true, None)
    } else if __xar_case_k == sym("imm-t") {
        (true, true)
    } else if __xar_case_k == sym("imm-sym") {
        (true, string_to_symbol(head(tail(op))))
    } else if __xar_case_k == sym("imm-str") || __xar_case_k == sym("imm-quote") {
        (true, head(tail(op)))
    } else if __xar_case_k == sym("imm-data") {
        let lbl = head(tail(op));
        let v = al_map_get_or(mod_data, lbl, xaire_missing_operand);
        if al_eq(v, xaire_missing_operand) {
            (None, vec![sym("trap"), "user", concat("unknown data label: ", lbl)])
        } else {
            (true, v)
        }
    } else {
        (None, vec![sym("trap"), "user", concat("cannot evaluate operand ", format_sexp(op))])
    }
}

/// Collects long operand lists without growing the host stack, trapping at the first undefined operand.
// local
fn xaire_eval_ops_loop(ops: XaaeAnyList, env: XaaeEnvMap, mod_data: XaaeStrMap, valtypes: XaaeStrMap, acc: XaaeAnyList) -> Val {
    if ops.is_none() {
        (true, reverse(acc))
    } else {
        let (ok, v) = xaire_eval_op(head(ops), env, mod_data, valtypes);
        if ok.is_none() {
            (None, v)
        } else {
            xaire_eval_ops_loop(tail(ops), env, mod_data, valtypes, cons(v, acc))
        }
    }
}

/// Build the common zero-, one- and two-operand lists directly, preserving left-to-right traps.
// local
fn xaire_eval_ops(ops: XaaeAnyList, env: XaaeEnvMap, mod_data: XaaeStrMap, valtypes: XaaeStrMap) -> Val {
    if ops.is_none() {
        (true, None)
    } else {
        let (ok, a) = xaire_eval_op(head(ops), env, mod_data, valtypes);
        if ok.is_none() {
            (None, a)
        } else {
            let rest = tail(ops);
            if rest.is_none() {
                (true, vec![a])
            } else {
                let (ok2, b) = xaire_eval_op(head(rest), env, mod_data, valtypes);
                if ok2.is_none() {
                    (None, b)
                } else {
                    let tail_2 = tail(rest);
                    if tail_2.is_none() {
                        (true, vec![a, b])
                    } else {
                        xaire_eval_ops_loop(tail_2, env, mod_data, valtypes, vec![b, a])
                    }
                }
            }
        }
    }
}

/// Determines an operand's static AIR type from `valtypes` (or immediate tag) for width-sensitive ops like `l.sext`/`l.store`.
pub fn xaire_op_val_type(op: XaaeAnyList, valtypes: XaaeStrMap) -> Val {
    let tag = head(op);
    if al_eq(tag, sym("var")) {
        al_map_get_or(valtypes, nth(1, op), "val")
    } else if al_eq(tag, sym("imm-i")) {
        "i64"
    } else if al_eq(tag, sym("imm-f")) {
        "f64"
    } else {
        "val"
    }
}

/// Writes parameter bindings in place into a thawed register-file `!vec` with arity checking.
// local
// !unique: regs: (!vec any)
fn xaire_bind_params_mut(params: XaaeAnyList, vals: XaaeAnyList, regs: Vec<Val>, ctx: String) -> Val {
    if (params.is_none() && vals.is_none()) {
        (true, regs)
    } else if (params.is_none() || vals.is_none()) {
        (None, vec![sym("trap"), "arity", concat(ctx, ": parameter arity mismatch")])
    } else {
        let p = head(params);
        let sl = nth(3, p);
        xaire_bind_params_mut(tail(params), tail(vals), (if (sl >= 2) { map_put(regs, sl, head(vals)) } else { regs }), ctx)
    }
}

/// Writes parameter bindings into a string-keyed environment map in O(arity) with zero vector copies.
// local
fn xaire_bind_params_map(params: XaaeAnyList, vals: XaaeAnyList, env: HashMap<Val, Val>, ctx: String) -> Val {
    if (params.is_none() && vals.is_none()) {
        (true, env)
    } else if (params.is_none() || vals.is_none()) {
        (None, vec![sym("trap"), "arity", concat(ctx, ": parameter arity mismatch")])
    } else {
        xaire_bind_params_map(tail(params), tail(vals), map_put(env, head(head(params)), head(vals)), ctx)
    }
}

/// Binds all parameter names to argument values in parallel before fact checks so cross-param `(len-of ...)` sees new bindings.
// local
fn xaire_bind_params_env(params: XaaeAnyList, vals: XaaeAnyList, env: XaaeEnvMap, ctx: String) -> Val {
    if (params.is_none() && vals.is_none()) {
        (true, env)
    } else if (params.is_none() || vals.is_none()) {
        (None, vec![sym("trap"), "arity", concat(ctx, ": parameter arity mismatch")])
    } else if vecp(env) {
        xaire_bind_params_mut(params, vals, xaire_thaw_regs(env), ctx)
    } else {
        xaire_bind_params_map(params, vals, env, ctx)
    }
}

/// Runs `--check-facts` assertions on every parameter after the full parameter environment has been bound.
pub fn xaire_check_params_facts(params: XaaeAnyList, env: XaaeEnvMap, dead_gens: XaaeGenSet, mem: XaaeMemMap, ctx: String) -> Val {
    if params.is_none() {
        (true, None)
    } else {
        let p = head(params);
        let nm = nth(0, p);
        let facts = nth(2, p);
        if facts.is_none() {
            xaire_check_params_facts(tail(params), env, dead_gens, mem, ctx)
        } else {
            let pv = (if vecp(env) { al_at(env, nth(3, p)) } else { al_map_get_or(env, nm, xaire_missing_operand) });
            let (ok, err) = xaire_check_facts_list(pv, facts, env, dead_gens, mem, concat(ctx, " param ", nm));
            if ok.is_none() {
                (None, err)
            } else {
                xaire_check_params_facts(tail(params), env, dead_gens, mem, ctx)
            }
        }
    }
}

/// Binds function or block parameters with arity checking and optional `--check-facts` verification.
pub fn xaire_bind_params_loop(params: XaaeAnyList, vals: XaaeAnyList, env: XaaeEnvMap, chk_facts: bool, dead_gens: XaaeGenSet, mem: XaaeMemMap, ctx: String) -> Val {
    let (ok, nenv) = xaire_bind_params_env(params, vals, env, ctx);
    if ok.is_none() {
        (None, nenv)
    } else if chk_facts.is_none() {
        (true, nenv)
    } else {
        let (ok2, err) = xaire_check_params_facts(params, nenv, dead_gens, mem, ctx);
        if ok2.is_none() {
            (None, err)
        } else {
            (true, nenv)
        }
    }
}

/// Writes multi-destination bindings into a thawed register-file `!vec` in place.
// local
// !unique: regs: (!vec any)
fn xaire_bind_dsts_mut(dsts: XaaeAnyList, vals: XaaeAnyList, regs: Vec<Val>, ctx: String) -> Val {
    if dsts.is_none() {
        (true, regs)
    } else if vals.is_none() {
        (None, vec![sym("trap"), "arity", concat(ctx, ": missing return value")])
    } else {
        let sl = nth(2, head(dsts));
        xaire_bind_dsts_mut(tail(dsts), tail(vals), (if (sl >= 2) { map_put(regs, sl, head(vals)) } else { regs }), ctx)
    }
}

/// Writes multi-destination bindings into a string-keyed environment map in O(k).
// local
fn xaire_bind_dsts_map(dsts: XaaeAnyList, vals: XaaeAnyList, env: HashMap<Val, Val>, ctx: String) -> Val {
    if dsts.is_none() {
        (true, env)
    } else if vals.is_none() {
        (None, vec![sym("trap"), "arity", concat(ctx, ": missing return value")])
    } else {
        xaire_bind_dsts_map(tail(dsts), tail(vals), map_put(env, head(head(dsts)), head(vals)), ctx)
    }
}

/// Binds instruction SSA destinations to result values and checks trailing `(facts ...)` on dst0 only.
// local
fn xaire_bind_dsts_loop(dsts: XaaeAnyList, vals: XaaeAnyList, env: XaaeEnvMap, facts: XaaeAnyList, chk_facts: bool, dead_gens: XaaeGenSet, mem: XaaeMemMap, ctx: String) -> Val {
    if dsts.is_none() {
        (true, env)
    } else if vals.is_none() {
        (None, vec![sym("trap"), "arity", concat(ctx, ": missing return value")])
    } else if tail(dsts).is_none() {
        let d = head(dsts);
        let nm = head(d);
        let v = head(vals);
        let env1 = if vecp(env) {
            {
                let sl = nth(2, d);
                if (sl >= 2) {
                    vec_set(env, sl, v)
                } else {
                    env
                }
            }
        } else {
            map_put(env, nm, v)
        };
        if (al_truthy(&(chk_facts)) && (!facts.is_none())) {
            let (ok, err) = xaire_check_facts_list(v, facts, env1, dead_gens, mem, concat(ctx, " dst ", nm));
            if ok.is_none() {
                (None, err)
            } else {
                (true, env1)
            }
        } else {
            (true, env1)
        }
    } else {
        let d0 = head(dsts);
        let nm0 = head(d0);
        let v0 = head(vals);
        let (ok1, env1) = if vecp(env) {
    xaire_bind_dsts_mut(dsts, vals, xaire_thaw_regs(env), ctx)
} else {
    xaire_bind_dsts_map(dsts, vals, env, ctx)
};
        if ok1.is_none() {
            (None, env1)
        } else if (al_truthy(&(chk_facts)) && (!facts.is_none())) {
            let (ok2, err) = xaire_check_facts_list(v0, facts, env1, dead_gens, mem, concat(ctx, " dst ", nm0));
            if ok2.is_none() {
                (None, err)
            } else {
                (true, env1)
            }
        } else {
            (true, env1)
        }
    }
}

/// Evaluates edge arguments, binds target block parameters (with parallel swap semantics), and transfers control.
pub fn xaire_jump_to_blk(st: XaaeState, fn_: Vec<Val>, bname: String, edge_arg_ops: XaaeAnyList) -> Val {
    let blk_map = al_at(fn_, 4);
    let tblk = blk_map.get(bname);
    if tblk.is_none() {
        (None, vec![sym("trap"), "user", concat("unknown block: ", bname)])
    } else {
        let env = xaire_st_env(st);
        let vt = al_at(fn_, 6);
        let mdata = xaire_st_data(st);
        let (ok, eargs) = xaire_eval_ops(edge_arg_ops, env, mdata, vt);
        if ok.is_none() {
            (None, eargs)
        } else {
            let (ok2, nenv) = xaire_bind_params_loop(al_at(tblk, 2), eargs, env, xaire_st_chkf(st), xaire_st_dgen(st), xaire_st_mem(st), concat(al_at(fn_, 1), ":", bname));
            if ok2.is_none() {
                (None, nenv)
            } else {
                (true, xaire_st_with_pc(st, fn_, tblk, 0, nenv))
            }
        }
    }
}

/// Pops any stale `h.catch.enter` entries owned by frames deeper than the returning frame id.
pub fn xaire_drop_catches_for_frame(kstk: XaaeAnyList, rfid: i64) -> XaaeAnyList {
    if kstk.is_none() {
        None
    } else if (nth(0, head(kstk)) > rfid) {
        xaire_drop_catches_for_frame(tail(kstk), rfid)
    } else {
        kstk
    }
}

/// Unwinds the arena stack down to a saved catch depth, marking all unwound arena generations dead.
pub fn xaire_unwind_arenas_to(astk: XaaeArenaStack, target_depth: i64, dgen: XaaeGenSet) -> (XaaeArenaStack, XaaeGenSet) {
    if (xaire_list_len(astk) <= target_depth) {
        cons(astk, dgen)
    } else {
        xaire_unwind_arenas_to(tail(astk), target_depth, map_put(dgen, head(head(astk)), true))
    }
}

/// Tail-recursive 56-bit polynomial hash loop used to synthesize non-aliasing pseudo-addresses.
pub fn xaire_str_hash56_loop(s: String, i: i64, n: i64, h: i64) -> i64 {
    if (i >= n) {
        (1 + al_mod(h, 72057594037927935))
    } else {
        xaire_str_hash56_loop(s, al_wrap((i + 1)), n, al_mod(((h * 131) + (al_at(s, i) + 1)), 72057594037927936))
    }
}

/// Computes a deterministic nonzero 56-bit hash for `l.val.bits` and `l.sym.addr` synthetic pointers.
pub fn xaire_str_hash56(s: String) -> i64 {
    xaire_str_hash56_loop(s, 0, s.len(), 2166136261)
}

/// Share boxed f64 arithmetic between AIR-H instructions and AIR-L runtime fallbacks.
pub fn xaire_boxed_f64_binop(op: String, a: f64, b: f64, astk: XaaeArenaStack) -> Val {
    xaire_wrap_arena(
        (if ((op == "h.add") || (op == "rt_add2") || (op == "rt_b_add")) { (a + b) } else { (if ((op == "h.sub") || (op == "rt_sub2") || (op == "rt_b_sub")) { (a - b) } else { (if ((op == "h.mul") || (op == "rt_mul2") || (op == "rt_b_mul")) { (a * b) } else { (a / b) }) }) }),
        astk
    )
}

/// Share the IEEE ordered comparisons admitted by the dynamic numeric operations.
pub fn xaire_boxed_f64_cmp(op: String, a: f64, b: f64) -> bool {
    if ((op == "h.lt") || (op == "rt_b_lt")) {
        (a < b)
    } else if ((op == "h.gt") || (op == "rt_b_gt")) {
        (a > b)
    } else {
        (a == b)
    }
}

/// Map a later direct-fold step's slow path (`rt_add2_fold`, `rt_sub2_fold`, `rt_mul2_fold`) to its binary routine:
/// both trap on a mixed f64/non-f64 pair (only the native diagnostic text differs), so they share one implementation.
pub fn xaire_rt_fold_base(rname: String) -> String {
    if (rname == "rt_add2_fold") {
        "rt_add2"
    } else if (rname == "rt_sub2_fold") {
        "rt_sub2"
    } else if (rname == "rt_mul2_fold") {
        "rt_mul2"
    } else {
        rname
    }
}

/// Implements runtime numeric binary routines (`rt_add2`, `rt_b_add`, etc.) with BigInt arena wrapping and div0 traps.
pub fn xaire_rt_num_binop(rname: String, vals: XaaeAnyList, dgen: XaaeGenSet, astk: XaaeArenaStack, mem: XaaeMemMap) -> Val {
    if (!(xaire_list_len(vals) == 2)) {
        (None, vec![sym("trap"), "arity", concat(rname, " expects 2 args")])
    } else {
        let (ok1, a) = xaire_deref_mem(nth(0, vals), dgen, mem);
        if ok1.is_none() {
            (None, a)
        } else {
            let (ok2, b) = xaire_deref_mem(nth(1, vals), dgen, mem);
            if ok2.is_none() {
                (None, b)
            } else if (numberp(a) && numberp(b)) {
                if (((rname == "rt_div2") || (rname == "rt_mod2")) && (b == 0)) {
                    (None, vec![sym("trap"), "div0", concat(rname, ": division by zero")])
                } else {
                    let r = (if ((rname == "rt_add2") || (rname == "rt_b_add")) { (a + b) } else { (if ((rname == "rt_sub2") || (rname == "rt_b_sub")) { (a - b) } else { (if ((rname == "rt_mul2") || (rname == "rt_b_mul")) { (a * b) } else { (if (rname == "rt_div2") { al_div(a, b) } else { al_mod(a, b) }) }) }) });
                    (true, vec![(if al_truthy(&(xaire_fixnum_p(r))) { r } else { xaire_wrap_arena(r, astk) })])
                }
            } else if (f64p(a) && f64p(b) && (!(rname == "rt_mod2"))) {
                (true, vec![xaire_boxed_f64_binop(rname, a, b, astk)])
            } else {
                (None, vec![sym("trap"), "type", concat(rname, " expects matching numbers")])
            }
        }
    }
}

/// Implements runtime numeric comparisons (`rt_b_lt`..`rt_b_num_eq`) over matching integers or f64s.
pub fn xaire_rt_num_cmp(rname: String, vals: XaaeAnyList, dgen: XaaeGenSet, mem: XaaeMemMap) -> Val {
    if (!(xaire_list_len(vals) == 2)) {
        (None, vec![sym("trap"), "arity", concat(rname, " expects 2 args")])
    } else {
        let (ok1, a) = xaire_deref_mem(nth(0, vals), dgen, mem);
        if ok1.is_none() {
            (None, a)
        } else {
            let (ok2, b) = xaire_deref_mem(nth(1, vals), dgen, mem);
            if ok2.is_none() {
                (None, b)
            } else if (numberp(a) && numberp(b)) {
                let res = (if (rname == "rt_b_lt") { (a < b) } else { (if (rname == "rt_b_le") { (a <= b) } else { (if (rname == "rt_b_gt") { (a > b) } else { (if (rname == "rt_b_ge") { (a >= b) } else { (a == b) }) }) }) });
                (true, vec![(if al_truthy(&(res)) { true } else { None })])
            } else if (f64p(a) && f64p(b) && (!((rname == "rt_b_le") || (rname == "rt_b_ge")))) {
                (true, vec![(if al_truthy(&(xaire_boxed_f64_cmp(rname, a, b))) { true } else { None })])
            } else {
                (None, vec![sym("trap"), "type", concat(rname, " expects matching numbers")])
            }
        }
    }
}

/// Dereferences and bounds-checks `(str/slice, i, j)` arguments for `rt_slice_chk` and `rt_str_range_*` routines.
pub fn xaire_check_str_range(s_op: Val, i_op: Val, j_op: Val, dgen: XaaeGenSet, opname: String) -> Val {
    let (ok1, ds) = xaire_deref(s_op, dgen);
    if ok1.is_none() {
        (None, ds)
    } else if (!(stringp(ds) || al_truthy(&(slicep(ds))))) {
        (None, vec![sym("trap"), "type", concat(opname, ": expected string or slice")])
    } else {
        let s0 = (if al_truthy(&(slicep(ds))) { slice_to_string(ds) } else { ds });
        let slen = s0.len();
        let (ok2, di) = xaire_deref(i_op, dgen);
        if ok2.is_none() {
            (None, di)
        } else {
            let (ok3, dj) = xaire_deref(j_op, dgen);
            if ok3.is_none() {
                (None, dj)
            } else if ((!al_truthy(&(xaire_fixnum_p(di)))) ||
                (!al_truthy(&(xaire_fixnum_p(dj)))) ||
                (di < 0) ||
                (di > dj) ||
                (dj > slen)) {
                (None, vec![sym("trap"), "bounds", concat(opname, ": range out of bounds")])
            } else {
                (true, vec![s0, di, dj])
            }
        }
    }
}

/// Extracts total allocation byte size from the upper bits of an AIR-L heap object's header word.
pub fn xaire_href_totb(addr: Val, mem: XaaeMemMap) -> Val {
    let w = mem.get(addr);
    if al_truthy(&(xaire_tag_head_p(w, sym("wraw")))) {
        al_div(nth(1, w), 256)
    } else if numberp(w) {
        al_div(w, 256)
    } else {
        0
    }
}

/// Reads all boxed `val` elements of a tag-5 heap vector href (header kind 104) into a host list.
pub fn xaire_href_vec_to_list(mem: XaaeMemMap, addr: Val, i: i64, n: i64, acc: XaaeAnyList) -> XaaeAnyList {
    if (i >= n) {
        reverse(acc)
    } else {
        xaire_href_vec_to_list(mem, addr, al_wrap((i + 1)), n, cons(xaire_mem_load(mem, (addr + 16 + (i * 8)), "val"), acc))
    }
}

/// Unboxes an f64 from a host float, integer, tag-5 kind-216 heap f64 href, or tag-6 heap BigInt href.
pub fn xaire_rt_unbox_f64(v: Val, dgen: XaaeGenSet, mem: XaaeMemMap) -> Val {
    let (okd, dv) = xaire_deref(v, dgen);
    if okd.is_none() {
        (None, dv)
    } else if f64p(dv) {
        (true, dv)
    } else if numberp(dv) {
        (true, f64(dv))
    } else if (al_truthy(&(xaire_tag_head_p(dv, sym("xaire-href")))) && (nth(2, dv) == 5)) {
        let hk = xaire_href_hdr_kind(nth(1, dv), mem);
        if (numberp(hk) && (hk == 216)) {
            (true, xaire_unwrap_f64(xaire_mem_load(mem, (nth(1, dv) + 8), "f64")))
        } else {
            (None, vec![sym("trap"), "type", "expected f64 or number"])
        }
    } else if (al_truthy(&(xaire_tag_head_p(dv, sym("xaire-href")))) && (nth(2, dv) == 6)) {
        let iv = xaire_href_bigint_val(nth(1, dv), mem);
        if numberp(iv) {
            let sign = xaire_unwrap_int(xaire_mem_load(mem, (nth(1, dv) + 8), "i64"));
            (true, (if ((iv == 0) && numberp(sign) && (sign < 0)) { xaire_f64_neg_zero() } else { f64(iv) }))
        } else {
            (None, vec![sym("trap"), "type", "expected f64 or number"])
        }
    } else {
        (None, vec![sym("trap"), "type", "expected f64 or number"])
    }
}

/// Dereferences an index argument and requires a 61-bit fixnum (or raw i64), rejecting BigInts and non-integers.
pub fn xaire_req_fixnum(v: Val, dgen: XaaeGenSet, opname: String) -> Val {
    let (ok, dv) = xaire_deref(v, dgen);
    if ok.is_none() {
        (None, dv)
    } else if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-i64")))) {
        (true, nth(1, dv))
    } else if al_truthy(&(xaire_fixnum_p(dv))) {
        (true, dv)
    } else {
        (None, vec![sym("trap"), "type", concat(opname, ": index must be fixnum")])
    }
}

/// Evaluate string-find with the same index boundaries as the native runtime.
pub fn xaire_rt_string_find(vals: XaaeAnyList, dgen: XaaeGenSet) -> Val {
    if (!(xaire_list_len(vals) == 3)) {
        (None, vec![sym("trap"), "arity", "rt_b_string_find expects 3 args"])
    } else {
        let (okh, hay) = xaire_deref(nth(0, vals), dgen);
        if okh.is_none() {
            (None, hay)
        } else {
            let (okn, needle) = xaire_deref(nth(1, vals), dgen);
            if okn.is_none() {
                (None, needle)
            } else if (!(stringp(hay) && stringp(needle))) {
                (None, vec![sym("trap"), "type", "rt_b_string_find expects strings"])
            } else {
                let (oki, start) = xaire_req_fixnum(nth(2, vals), dgen, "rt_b_string_find");
                if oki.is_none() {
                    (None, start)
                } else if (start > hay.len()) {
                    (true, vec![-1])
                } else {
                    let from = (if (start < 0) { 0 } else { start });
                    (true, vec![string_find(hay, needle, from)])
                }
            }
        }
    }
}

/// Wraps a negative string index by adding length and clamps the result into [0, slen] for `rt_b_substring`.
pub fn xaire_clamp_str_idx(idx: i64, slen: i64) -> i64 {
    let i1 = (if (idx < 0) { (idx + slen) } else { idx });
    if (i1 < 0) {
        0
    } else if (i1 > slen) {
        slen
    } else {
        i1
    }
}

/// Cycle-guarded helper indexing a list (host pairs or tag-1 hrefs) for `rt_b_nth`, returning nil past the end.
// local
fn xaire_rt_nth_vis(i: i64, xs: Val, dgen: XaaeGenSet, mem: XaaeMemMap, vis: XaaeGenSet) -> Val {
    let (ok0, dv0) = xaire_deref(xs, dgen);
    if ok0.is_none() {
        (None, dv0)
    } else if (al_truthy(&(xaire_tag_head_p(dv0, sym("xaire-href")))) &&
        (nth(2, dv0) == 1) &&
        (!mem.is_none())) {
        let addr = nth(1, dv0);
        if (i == 0) {
            (true, vec![xaire_mem_load(mem, (addr + 8), "val")])
        } else if vis.contains_key(addr) {
            (None, vec![sym("trap"), "fuel", "cyclic heap list in nth"])
        } else {
            xaire_rt_nth_vis((i - 1), xaire_mem_load(mem, (addr + 16), "val"), dgen, mem, map_put(vis, addr, true))
        }
    } else if (pairp(dv0) && (!al_truthy(&(xaire_raw_p(dv0)))) && (!al_truthy(&(xaire_special_val_p(dv0))))) {
        if (i == 0) {
            (true, vec![head(dv0)])
        } else {
            xaire_rt_nth_vis((i - 1), tail(dv0), dgen, mem, vis)
        }
    } else {
        (true, vec![None])
    }
}

/// Tail-recursively indexes a list (host pairs or tag-1 hrefs) for `rt_b_nth`, returning nil past the end.
pub fn xaire_rt_nth_loop(i: i64, xs: Val, dgen: XaaeGenSet, mem: XaaeMemMap) -> Val {
    xaire_rt_nth_vis(i, xs, dgen, mem, HashMap::new())
}

/// Cycle-guarded helper reversing a list (host pairs or tag-1 hrefs) stopping at any non-pair, matching `rt_b_reverse`.
// local
fn xaire_rt_reverse_vis(xs: Val, acc: XaaeAnyList, dgen: XaaeGenSet, mem: XaaeMemMap, vis: XaaeGenSet) -> Val {
    let (ok0, dv0) = xaire_deref(xs, dgen);
    if ok0.is_none() {
        (None, dv0)
    } else if (al_truthy(&(xaire_tag_head_p(dv0, sym("xaire-href")))) &&
        (nth(2, dv0) == 1) &&
        (!mem.is_none())) {
        let addr = nth(1, dv0);
        if vis.contains_key(addr) {
            (None, vec![sym("trap"), "fuel", "cyclic heap list in reverse"])
        } else {
            xaire_rt_reverse_vis(xaire_mem_load(mem, (addr + 16), "val"), cons(xaire_mem_load(mem, (addr + 8), "val"), acc), dgen, mem, map_put(vis, addr, true))
        }
    } else if (pairp(dv0) && (!al_truthy(&(xaire_raw_p(dv0)))) && (!al_truthy(&(xaire_special_val_p(dv0))))) {
        xaire_rt_reverse_vis(tail(dv0), cons(head(dv0), acc), dgen, mem, vis)
    } else {
        (true, acc)
    }
}

/// Tail-recursively reverses a list (host pairs or tag-1 hrefs) stopping at any non-pair, matching `rt_b_reverse`.
pub fn xaire_rt_reverse_loop(xs: Val, acc: XaaeAnyList, dgen: XaaeGenSet, mem: XaaeMemMap) -> Val {
    xaire_rt_reverse_vis(xs, acc, dgen, mem, HashMap::new())
}

/// Converts an f64 to a signed 64-bit integer with exact IEEE-754 range checks matching `rt_b_f64_to_int`.
pub fn xaire_rt_f64_to_int(fv: f64, astk: XaaeArenaStack) -> Val {
    let bits = xaire_f64_to_bits(fv);
    let abs_bits = al_mod(bits, xaire_i64_half());
    if (abs_bits >= 4890909195324358656) {
        if (bits == 14114281232179134464i128) {
            (true, vec![xaire_wrap_arena(xaire_i64_min(), astk)])
        } else {
            (None, vec![
                sym("trap"),
                "overflow",
                "f64->int: value is NaN, infinite, or outside the 64-bit integer range"
            ])
        }
    } else {
        let iv = f64_to_int(fv);
        (true, vec![(if al_truthy(&(xaire_fixnum_p(iv))) { iv } else { xaire_wrap_arena(iv, astk) })])
    }
}

/// Resolve packed-vector, slice and builder entries to the trusted host builtins and their arities.
pub fn xaire_packed_rt_spec(rname: String) -> Val {
    match rname {
        "rt_b_i64_vec_from_list" => {
            cons(1, i64_vec_from_list)
        }
        "rt_b_i64_vec_make" => {
            cons(2, i64_vec_make)
        }
        "rt_b_i64_vecp" => {
            cons(1, i64_vecp)
        }
        "rt_b_i64_vec_len" => {
            cons(1, i64_vec_len)
        }
        "rt_b_i64_vec_ref" => {
            cons(2, i64_vec_ref)
        }
        "rt_b_i64_vec_set" | "rt_fbip_i64_vec_set" => {
            cons(3, i64_vec_set)
        }
        "rt_b_i64_vec_sum" => {
            cons(1, i64_vec_sum)
        }
        "rt_b_f64_vec_from_list" => {
            cons(1, f64_vec_from_list)
        }
        "rt_b_f64_vecp" => {
            cons(1, f64_vecp)
        }
        "rt_b_f64_vec_len" => {
            cons(1, f64_vec_len)
        }
        "rt_b_f64_vec_ref" => {
            cons(2, f64_vec_ref)
        }
        "rt_b_f64_vec_set" | "rt_fbip_f64_vec_set" => {
            cons(3, f64_vec_set)
        }
        "rt_b_f64_vec_sum" => {
            cons(1, f64_vec_sum)
        }
        "rt_b_f64_vec_dot" => {
            cons(2, f64_vec_dot)
        }
        "rt_b_f64_vec_add" => {
            cons(2, f64_vec_add)
        }
        "rt_b_f64_vec_mul" => {
            cons(2, f64_vec_mul)
        }
        "rt_b_f64_vec_scale" => {
            cons(2, f64_vec_scale)
        }
        "rt_b_f64_vec_axpy" | "rt_fbip_f64_vec_axpy" => {
            cons(3, f64_vec_axpy)
        }
        "rt_b_f32_vec_from_list" => {
            cons(1, f32_vec_from_list)
        }
        "rt_b_f32_vec_make" => {
            cons(2, f32_vec_make)
        }
        "rt_b_f64_vec_make" => {
            cons(2, f64_vec_make)
        }
        "rt_b_f32_vecp" => {
            cons(1, f32_vecp)
        }
        "rt_b_f32_vec_len" => {
            cons(1, f32_vec_len)
        }
        "rt_b_f32_vec_ref" => {
            cons(2, f32_vec_ref)
        }
        "rt_b_f32_vec_set" | "rt_fbip_f32_vec_set" => {
            cons(3, f32_vec_set)
        }
        "rt_b_f32_vec_sum" => {
            cons(1, f32_vec_sum)
        }
        "rt_b_f32_vec_dot" => {
            cons(2, f32_vec_dot)
        }
        "rt_b_f32_vec_add" => {
            cons(2, f32_vec_add)
        }
        "rt_b_f32_vec_scale" => {
            cons(2, f32_vec_scale)
        }
        "rt_b_i32_vec_from_list" => {
            cons(1, i32_vec_from_list)
        }
        "rt_b_i32_vec_make" => {
            cons(2, i32_vec_make)
        }
        "rt_b_i32_vecp" => {
            cons(1, i32_vecp)
        }
        "rt_b_i32_vec_len" => {
            cons(1, i32_vec_len)
        }
        "rt_b_i32_vec_ref" => {
            cons(2, i32_vec_ref)
        }
        "rt_b_i32_vec_set" | "rt_fbip_i32_vec_set" => {
            cons(3, i32_vec_set)
        }
        "rt_b_i32_vec_sum" => {
            cons(1, i32_vec_sum)
        }
        "rt_b_i32_vec_dot" => {
            cons(2, i32_vec_dot)
        }
        "rt_b_i32_vec_add" => {
            cons(2, i32_vec_add)
        }
        "rt_b_u8_vec_from_list" => {
            cons(1, u8_vec_from_list)
        }
        "rt_b_u8_vec_make" => {
            cons(2, u8_vec_make)
        }
        "rt_b_u8_vecp" => {
            cons(1, u8_vecp)
        }
        "rt_b_u8_vec_len" => {
            cons(1, u8_vec_len)
        }
        "rt_b_u8_vec_ref" => {
            cons(2, u8_vec_ref)
        }
        "rt_b_u8_vec_set" | "rt_fbip_u8_vec_set" => {
            cons(3, u8_vec_set)
        }
        "rt_b_u8_vec_u16_at" => {
            cons(2, u8_vec_u16_at)
        }
        "rt_b_u8_vec_u32_at" => {
            cons(2, u8_vec_u32_at)
        }
        "rt_b_u8_vec_u56_at" => {
            cons(2, u8_vec_u56_at)
        }
        "rt_b_u8_vec_set_u16" | "rt_fbip_u8_vec_set_u16" => {
            cons(3, u8_vec_set_u16)
        }
        "rt_b_u8_vec_set_u32" | "rt_fbip_u8_vec_set_u32" => {
            cons(3, u8_vec_set_u32)
        }
        "rt_b_u8_vec_set_u56" | "rt_fbip_u8_vec_set_u56" => {
            cons(3, u8_vec_set_u56)
        }
        "rt_b_u8_vec_copy" | "rt_fbip_u8_vec_copy" => {
            cons(5, u8_vec_copy)
        }
        "rt_b_u8_vec_fill" | "rt_fbip_u8_vec_fill" => {
            cons(4, u8_vec_fill)
        }
        "rt_b_u8_vec_eq_range" => {
            cons(5, u8_vec_eq_range)
        }
        "rt_b_u8_vec_sum" => {
            cons(1, u8_vec_sum)
        }
        "rt_b_u8_vec_find" => {
            cons(3, u8_vec_find)
        }
        "rt_b_slice" => {
            cons(3, slice)
        }
        "rt_b_slicep" => {
            cons(1, slicep)
        }
        "rt_b_slice_len" => {
            cons(1, slice_len)
        }
        "rt_b_slice_ref" => {
            cons(2, slice_ref)
        }
        "rt_b_slice_to_string" => {
            cons(1, slice_to_string)
        }
        "rt_b_slice_to_symbol" => {
            cons(1, slice_to_symbol)
        }
        "rt_b_slice_eq" => {
            cons(2, slice_eq)
        }
        "rt_b_strbuf_new" => {
            cons(1, strbuf_new)
        }
        "rt_b_strbuf_len" => {
            cons(1, strbuf_len)
        }
        "rt_b_strbuf_to_str" | "rt_fbip_strbuf_to_str" => {
            cons(1, strbuf_to_str)
        }
        "rt_b_strbuf_push_byte" | "rt_fbip_strbuf_push_byte" => {
            cons(2, strbuf_push_byte_bang)
        }
        "rt_b_strbuf_push_str" | "rt_fbip_strbuf_push_str" => {
            cons(2, strbuf_push_str_bang)
        }
        "rt_b_strbuf_push_slice" | "rt_fbip_strbuf_push_slice" => {
            cons(4, strbuf_push_slice_bang)
        }
        "rt_b_strbuf_push_backref" | "rt_fbip_strbuf_push_backref" => {
            cons(3, strbuf_push_backref_bang)
        }
        "rt_b_strbuf_push_i64" | "rt_fbip_strbuf_push_i64" => {
            cons(2, strbuf_push_i64_bang)
        }
        "rt_b_strbuf_push_u16" | "rt_fbip_strbuf_push_u16" => {
            cons(2, strbuf_push_u16_bang)
        }
        "rt_b_strbuf_push_u32" | "rt_fbip_strbuf_push_u32" => {
            cons(2, strbuf_push_u32_bang)
        }
        "rt_b_strbuf_push_u56" | "rt_fbip_strbuf_push_u56" => {
            cons(2, strbuf_push_u56_bang)
        }
        "rt_b_strbuf_push_u64" | "rt_fbip_strbuf_push_u64" => {
            cons(2, strbuf_push_u64_bang)
        }
        "rt_b_strbuf_push_f64" | "rt_fbip_strbuf_push_f64" => {
            cons(2, strbuf_push_f64_bang)
        }
        "rt_b_strbuf_push_f32" | "rt_fbip_strbuf_push_f32" => {
            cons(2, strbuf_push_f32_bang)
        }
        "rt_b_strbuf_clear" | "rt_fbip_strbuf_clear" => {
            cons(1, strbuf_clear_bang)
        }
        "rt_b_f64_to_bits" => {
            cons(1, f64_to_bits)
        }
        "rt_b_bits_to_f64" => {
            cons(1, bits_to_f64)
        }
        "rt_b_i64_popcnt" => {
            cons(1, i64_popcnt)
        }
        "rt_b_i64_ctz" => {
            cons(1, i64_ctz)
        }
        "rt_b_i64_clz" => {
            cons(1, i64_clz)
        }
        "rt_b_crc32_ieee_str" => {
            cons(4, crc32_ieee_str)
        }
        "rt_b_crc32_ieee_u8_vec" => {
            cons(4, crc32_ieee_u8_vec)
        }
        "rt_b_adler32_update" => {
            cons(4, adler32_update)
        }
        "rt_b_adler32_combine" => {
            cons(3, adler32_combine)
        }
        _ => {
            xaire_packed_rt_spec_ext(rname)
        }
    }
}

/// Resolve u64 word-arithmetic, u8-vec blit/copy-str, and sha256-slice runtime entries to host builtins.
// local
fn xaire_packed_rt_spec_ext(rname: String) -> Val {
    match rname {
        "rt_b_u8_vec_copy_str" | "rt_fbip_u8_vec_copy_str" => {
            cons(3, u8_vec_copy_str)
        }
        "rt_b_u8_vec_copy_str_2d" | "rt_fbip_u8_vec_copy_str_2d" => {
            cons(5, u8_vec_copy_str_2d)
        }
        "rt_b_u8_vec_blit_2d" | "rt_fbip_u8_vec_blit_2d" => {
            cons(8, u8_vec_blit_2d)
        }
        "rt_b_bytes_sha256_slice" => {
            cons(4, bytes_sha256_slice)
        }
        "rt_b_u64" => {
            cons(1, u64)
        }
        "rt_b_u64_to_i64" => {
            cons(1, u64_to_i64)
        }
        "rt_b_u64_not" => {
            cons(1, u64_not)
        }
        "rt_b_u64_bswap" => {
            cons(1, u64_bswap)
        }
        "rt_b_u64_add" => {
            cons(2, u64_plus_)
        }
        "rt_b_u64_sub" => {
            cons(2, u64_)
        }
        "rt_b_u64_mul" => {
            cons(2, u64_star_)
        }
        "rt_b_u64_mulhi" => {
            cons(2, u64_mulhi)
        }
        "rt_b_u64_div" => {
            cons(2, u64_div)
        }
        "rt_b_u64_rem" => {
            cons(2, u64_rem)
        }
        "rt_b_u64_add_carry" => {
            cons(2, u64_add_carry)
        }
        "rt_b_u64_sub_borrow" => {
            cons(2, u64_sub_borrow)
        }
        "rt_b_u64_and" => {
            cons(2, u64_and)
        }
        "rt_b_u64_or" => {
            cons(2, u64_or)
        }
        "rt_b_u64_xor" => {
            cons(2, u64_xor)
        }
        "rt_b_u64_shl" => {
            cons(2, u64_shl)
        }
        "rt_b_u64_shr" => {
            cons(2, u64_shr)
        }
        "rt_b_u64_sar" => {
            cons(2, u64_sar)
        }
        "rt_b_u64_rotl" => {
            cons(2, u64_rotl)
        }
        "rt_b_u64_rotr" => {
            cons(2, u64_rotr)
        }
        "rt_b_u64_eq" => {
            cons(2, u64_eq_)
        }
        "rt_b_u64_lt" => {
            cons(2, u64_lt_)
        }
        "rt_b_u64_le" => {
            cons(2, u64_lt__eq_)
        }
        "rt_b_u64_gt" => {
            cons(2, u64_gt_)
        }
        "rt_b_u64_ge" => {
            cons(2, u64_gt__eq_)
        }
        _ => {
            None
        }
    }
}

/// Check arena liveness before reifying a tag-1 heap cell or boxed lane from AIR-L memory.
pub fn xaire_packed_deref(x: Val, dgen: XaaeGenSet, agen: XaaeIntMap, mem: XaaeMemMap) -> Val {
    let (ok, dv) = xaire_deref_live_href(x, dgen, agen);
    if ok.is_none() {
        (None, dv)
    } else {
        xaire_deref_mem(dv, dgen, mem)
    }
}

/// Dismantle the VM list spine first (including AIR-L heap pairs); never send VM wrappers to the host builtin.
pub fn xaire_packed_list(xs: Val, dgen: XaaeGenSet, agen: XaaeIntMap, mem: XaaeMemMap, acc: XaaeAnyList) -> Val {
    let (ok, dv) = xaire_packed_deref(xs, dgen, agen, mem);
    if ok.is_none() {
        (None, dv)
    } else if dv.is_none() {
        (true, reverse(acc))
    } else if (pairp(dv) && (!al_truthy(&(xaire_raw_p(dv)))) && (!al_truthy(&(xaire_special_val_p(dv))))) {
        xaire_packed_list(tail(dv), dgen, agen, mem, cons(head(dv), acc))
    } else {
        (None, vec![sym("trap"), "pair", "Expected pair"])
    }
}

/// Dereference argument values, reifying boxed f64 and preserving any VM arena-lifetime trap.
pub fn xaire_packed_args(xs: XaaeAnyList, dgen: XaaeGenSet, agen: XaaeIntMap, mem: XaaeMemMap, acc: XaaeAnyList) -> Val {
    if xs.is_none() {
        (true, reverse(acc))
    } else {
        let (ok, dv) = xaire_packed_deref(head(xs), dgen, agen, mem);
        if ok.is_none() {
            (None, dv)
        } else {
            xaire_packed_args(tail(xs), dgen, agen, mem, cons(dv, acc))
        }
    }
}

/// Recover the native error type name for a virtual value passed to the host as a wrapper.
// local
fn xaire_virtual_type_name(v: Val, mem: XaaeMemMap) -> Option<String> {
    if al_truthy(&(xaire_tag_head_p(v, sym("xaire-clo")))) {
        "function"
    } else if al_truthy(&(xaire_tag_head_p(v, sym("xaire-struct")))) {
        if (nth(1, v) == "vec") {
            "vec"
        } else {
            "struct"
        }
    } else if (al_truthy(&(xaire_tag_head_p(v, sym("xaire-fut")))) ||
        al_truthy(&(xaire_tag_head_p(v, sym("xaire-hamt-fallback"))))) {
        "object"
    } else if al_truthy(&(xaire_tag_head_p(v, sym("xaire-href")))) {
        match nth(2, v) {
            1 => {
                "pair"
            }
            2 => {
                "string"
            }
            3 => {
                "symbol"
            }
            4 => {
                "function"
            }
            6 => {
                "integer"
            }
            5 => {
                match xaire_href_hdr_kind(nth(1, v), mem) {
                    56 => {
                        "f64-vec"
                    }
                    72 => {
                        "pid"
                    }
                    88 => {
                        "f32-vec"
                    }
                    104 => {
                        "vec"
                    }
                    120 | 152 => {
                        "struct"
                    }
                    136 => {
                        "i64-vec"
                    }
                    168 => {
                        "map"
                    }
                    184 => {
                        "i32-vec"
                    }
                    200 => {
                        "slice"
                    }
                    216 => {
                        "f64"
                    }
                    248 => {
                        "u8-vec"
                    }
                    _ => {
                        "object"
                    }
                }
            }
            _ => {
                "object"
            }
        }
    } else if al_truthy(&(else_)) {
        None
    } else {
        None
    }
}

/// Run a checked host builtin and translate its native error into a catchable interpreter trap.
// !caps: !try
pub fn xaire_packed_apply(rname: String, f: Val, args: XaaeAnyList, astk: XaaeArenaStack, mem: XaaeMemMap) -> Val {
    let r = xa_try(
        (|| {
            apply(f, args)
        })
    );
    if al_eq(r[0], sym("ok")) {
        let v = r[1];
        (true, vec![
            if (v.is_none() || symbolp(v) || al_truthy(&(xaire_fixnum_p(v)))) {
                v
            } else {
                xaire_wrap_arena(v, astk)
            }
        ])
    } else {
        let raw = r[1];
        let n = (if stringp(raw) { raw.len() } else { 0 });
        let msg = if ((n > 0) && (al_at(raw, al_wrap((n - 1))) == 10)) {
            (&raw[0..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            raw
        };
        let kind = (if ((msg == "Index out of bounds") ||
            (stringp(msg) &&
                (msg.len() >= 24) &&
                ((&msg[0..24] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "Vector size out of range"))) { "bounds" } else { (if (msg == "Expected pair") { "pair" } else { (if (msg == "Division by zero") { "div0" } else { "type" }) }) });
        let bits_op = ((rname == "rt_b_f64_to_bits") || (rname == "rt_b_bits_to_f64"));
        let strbuf_op = if al_truthy(&(bits_op)) {
            bits_op
        } else {
            al_or(string_eq_at(rname, 0, "rt_b_strbuf_"), || string_eq_at(rname, 0, "rt_fbip_strbuf_"))
        };
        let prefix = (if (!(al_truthy(&(strbuf_op)) && stringp(msg))) { None } else { (if al_truthy(&(string_eq_at(msg, 0, "strbuf: expected builder, got "))) { "strbuf: expected builder, got " } else { (if (al_truthy(&(string_eq_at(msg, 0, "expected an f64 value, got "))) &&
            (al_truthy(&(bits_op)) || pairp(tail(args)))) { "expected an f64 value, got " } else { (if al_truthy(&(else_)) { None } else { None }) }) }) });
        let virtual_type = (if prefix.is_none() { None } else { (if (al_truthy(&(bits_op)) || al_truthy(&(string_eq_at(prefix, 0, "strbuf")))) { xaire_virtual_type_name(head(args), mem) } else { (if al_truthy(&(else_)) { xaire_virtual_type_name(head(tail(args)), mem) } else { None }) }) });
        (None, vec![
            sym("trap"),
            kind,
            (if al_truthy(&(virtual_type)) { concat(prefix, virtual_type, "\n") } else { (if al_truthy(&(strbuf_op)) { raw } else { (if al_truthy(&(else_)) { msg } else { None }) }) })
        ])
    }
}

/// Dispatch constructor and accessor calls through the same fallback for AIR-H, AIR-L and builtin closures.
// !caps: !try
pub fn xaire_call_packed_rt(rname: String, spec: Val, vals: XaaeAnyList, st: XaaeState) -> Val {
    let argc = head(spec);
    let f = tail(spec);
    let dgen = xaire_st_dgen(st);
    let agen = xaire_st_agen(st);
    let mem = xaire_st_mem(st);
    let astk = xaire_st_astk(st);
    if (!(xaire_list_len(vals) == argc)) {
        (None, vec![sym("trap"), "arity", concat(rname, " expects ", argc.to_string(), " args")])
    } else if ((rname.len() >= 10) &&
        ((&rname[al_wrap((rname.len() - 10))..rname.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "_from_list")) {
        let (ok, xs) = xaire_packed_list(head(vals), dgen, agen, mem, None);
        if ok.is_none() {
            (None, xs)
        } else {
            let (ok2, elems) = xaire_packed_args(xs, dgen, agen, mem, None);
            if ok2.is_none() {
                (None, elems)
            } else {
                xaire_packed_apply(rname, f, vec![elems], astk, mem)
            }
        }
    } else {
        let (ok, args) = xaire_packed_args(vals, dgen, agen, mem, None);
        if ok.is_none() {
            (None, args)
        } else {
            xaire_packed_apply(rname, f, args, astk, mem)
        }
    }
}

/// Recognize the same byte primitives from a direct runtime call or a first-class builtin closure.
pub fn xaire_byte_op(key: String) -> Val {
    match key {
        "bytes-byte" | "rt_b_bytes_byte" => {
            vec!["rt_b_bytes_byte", 1, sym("byte")]
        }
        "bytes-u32" | "rt_b_bytes_u32" => {
            vec!["rt_b_bytes_u32", 1, sym("u32")]
        }
        "bytes-u64" | "rt_b_bytes_u64" => {
            vec!["rt_b_bytes_u64", 1, sym("u64")]
        }
        "bytes-concat" | "rt_b_bytes_concat" => {
            vec!["rt_b_bytes_concat", 1, sym("concat")]
        }
        "bytes-u32-at" | "rt_b_bytes_u32_at" => {
            vec!["rt_b_bytes_u32_at", 2, sym("u32-at"), 4]
        }
        "bytes-u16-at" | "rt_b_bytes_u16_at" => {
            vec!["rt_b_bytes_u16_at", 2, sym("u16-at"), 2]
        }
        "bytes-u56-at" | "rt_b_bytes_u56_at" => {
            vec!["rt_b_bytes_u56_at", 2, sym("u56-at"), 7]
        }
        "bytes-u16be-at" | "rt_b_bytes_u16be_at" => {
            vec!["rt_b_bytes_u16be_at", 2, sym("u16be-at"), 2]
        }
        "bytes-u32be-at" | "rt_b_bytes_u32be_at" => {
            vec!["rt_b_bytes_u32be_at", 2, sym("u32be-at"), 4]
        }
        "bytes-f64-at" | "rt_b_bytes_f64_at" => {
            vec!["rt_b_bytes_f64_at", 2, sym("f64-at"), 8]
        }
        "bytes-f32-at" | "rt_b_bytes_f32_at" => {
            vec!["rt_b_bytes_f32_at", 2, sym("f32-at"), 4]
        }
        "bytes-f64be-at" | "rt_b_bytes_f64be_at" => {
            vec!["rt_b_bytes_f64be_at", 2, sym("f64be-at"), 8]
        }
        "bytes-u64-at" | "rt_b_bytes_u64_at" => {
            vec!["rt_b_bytes_u64_at", 2, sym("u64-at"), 8]
        }
        "bytes-i64-at" | "rt_b_bytes_i64_at" => {
            vec!["rt_b_bytes_i64_at", 2, sym("i64-at"), 8]
        }
        "bytes-patch-u32" | "rt_b_bytes_patch_u32" => {
            vec!["rt_b_bytes_patch_u32", 3, sym("patch"), 4]
        }
        "bytes-skip-ws" | "rt_b_bytes_skip_ws" => {
            vec!["rt_b_bytes_skip_ws", 2, sym("ws")]
        }
        "bytes-scan-atom" | "rt_b_bytes_scan_atom" => {
            vec!["rt_b_bytes_scan_atom", 2, sym("atom")]
        }
        "bytes-find-byte" | "rt_b_bytes_find_byte" => {
            vec!["rt_b_bytes_find_byte", 3, sym("find")]
        }
        "bytes-find-non-ascii" | "rt_b_bytes_find_non_ascii" => {
            vec!["rt_b_bytes_find_non_ascii", 2, sym("non-ascii")]
        }
        "bytes-find-html-special" | "rt_b_bytes_find_html_special" => {
            vec!["rt_b_bytes_find_html_special", 2, sym("html")]
        }
        "bytes-find-byte-in" | "rt_b_bytes_find_byte_in" => {
            vec!["rt_b_bytes_find_byte_in", 4, sym("find-in")]
        }
        "bytes-find-json-special" | "rt_b_bytes_find_json_special" => {
            vec!["rt_b_bytes_find_json_special", 3, sym("special")]
        }
        "bytes-skip-json-ws" | "rt_b_bytes_skip_json_ws" => {
            vec!["rt_b_bytes_skip_json_ws", 3, sym("json-ws")]
        }
        "bytes-write-file" | "rt_b_bytes_write_file" => {
            vec!["rt_b_bytes_write_file", 3, sym("write")]
        }
        "bytes-xxh32" | "rt_b_bytes_xxh32" => {
            vec!["rt_b_bytes_xxh32", 4, sym("xxh32")]
        }
        "bytes-xxh64" | "rt_b_bytes_xxh64" => {
            vec!["rt_b_bytes_xxh64", 4, sym("xxh64")]
        }
        "bytes-xxh64-low" | "rt_b_bytes_xxh64_low" => {
            vec!["rt_b_bytes_xxh64_low", 4, sym("xxh64-low")]
        }
        _ => {
            None
        }
    }
}

/// Interpret the range hashes like the native rt_w1d_xxh_entry: a string ("Expected string"), then three exact
/// integers ("Expected integer"), then 0 <= start <= end <= (len s); the host builtin hashes the range and a BigInt
/// XXH64 is arena-wrapped like every interpreted allocation.
pub fn xaire_byte_xxh(op: Symbol, args: XaaeAnyList, dgen: XaaeGenSet, astk: XaaeArenaStack, mem: XaaeMemMap) -> Val {
    let (ok_s, s) = xaire_deref_mem(nth(0, args), dgen, mem);
    let (ok_a, a) = xaire_deref_mem(nth(1, args), dgen, mem);
    let (ok_b, b) = xaire_deref_mem(nth(2, args), dgen, mem);
    let (ok_k, k) = xaire_deref_mem(nth(3, args), dgen, mem);
    if ok_s.is_none() {
        (None, s)
    } else if ok_a.is_none() {
        (None, a)
    } else if ok_b.is_none() {
        (None, b)
    } else if ok_k.is_none() {
        (None, k)
    } else if (!stringp(s)) {
        (None, vec![sym("trap"), "type", "Expected string"])
    } else if (!(al_truthy(&(integerp(a))) && al_truthy(&(integerp(b))) && al_truthy(&(integerp(k))))) {
        (None, vec![sym("trap"), "type", "Expected integer"])
    } else if ((!al_truthy(&(fixnump(a)))) ||
        (!al_truthy(&(fixnump(b)))) ||
        (a < 0) ||
        (b < a) ||
        (b > s.len())) {
        (None, vec![sym("trap"), "bounds", "Index out of bounds"])
    } else {
        let h = {
            let __xar_case_k = op;
            if __xar_case_k == sym("xxh32") {
                bytes_xxh32(s, a, b, k)
            } else if __xar_case_k == sym("xxh64") {
                bytes_xxh64(s, a, b, k)
            } else {
                bytes_xxh64_low(s, a, b, k)
            }
        };
        (true, vec![(if al_truthy(&(fixnump(h))) { h } else { xaire_wrap_arena(h, astk) })])
    }
}

/// Resolve the interpreted cons spine and each arena-wrapped string before concatenating.
pub fn xaire_byte_concat(xs: Val, dgen: XaaeGenSet, mem: XaaeMemMap, acc: XaaeStrList) -> Val {
    let (ok, rest) = xaire_deref_mem(xs, dgen, mem);
    if ok.is_none() {
        (None, rest)
    } else if rest.is_none() {
        (true, bytes_concat(reverse(acc)))
    } else if ((!pairp(rest)) || al_truthy(&(xaire_raw_p(rest))) || al_truthy(&(xaire_special_val_p(rest)))) {
        (None, vec![sym("trap"), "type", "Expected pair"])
    } else {
        let (ok_item, item) = xaire_deref_mem(head(rest), dgen, mem);
        if ok_item.is_none() {
            (None, item)
        } else if (!stringp(item)) {
            (None, vec![sym("trap"), "type", "Expected string"])
        } else {
            xaire_byte_concat(tail(rest), dgen, mem, cons(item, acc))
        }
    }
}

/// Distinguish reader/patch range checks from scanner offsets (which clamp in the native primitive).
pub fn xaire_byte_indexed(op: Symbol, width: Val, text: String, args: XaaeAnyList, dgen: XaaeGenSet, astk: XaaeArenaStack, mem: XaaeMemMap) -> Val {
    let (ok, i) = xaire_deref_mem(head(args), dgen, mem);
    if ok.is_none() {
        (None, i)
    } else if ((!al_truthy(&(xaire_fixnum_p(i)))) ||
        (al_truthy(&(width)) && ((i < 0) || ((i + width) > text.len())))) {
        (None, vec![sym("trap"), "bounds", "Index out of bounds"])
    } else if al_eq(op, sym("ws")) {
        (true, vec![bytes_skip_ws(text, i)])
    } else if al_eq(op, sym("atom")) {
        (true, vec![bytes_scan_atom(text, i)])
    } else if al_eq(op, sym("html")) {
        (true, vec![bytes_find_html_special(text, i)])
    } else if al_eq(op, sym("non-ascii")) {
        if ((i < 0) || (i > text.len())) {
            (None, vec![sym("trap"), "bounds", "Index out of bounds"])
        } else {
            (true, vec![bytes_find_non_ascii(text, i)])
        }
    } else if al_eq(op, sym("patch")) {
        let (ok_value, n) = xaire_deref_mem(head(tail(args)), dgen, mem);
        if ok_value.is_none() {
            (None, n)
        } else if (!numberp(n)) {
            (None, vec![sym("trap"), "type", "Expected integer"])
        } else {
            (true, vec![xaire_wrap_arena(bytes_patch_u32(text, i, al_mod(n, 4294967296)), astk)])
        }
    } else if (al_eq(op, sym("find-in")) || al_eq(op, sym("special")) || al_eq(op, sym("json-ws"))) {
        let (ok_end, end) = xaire_deref_mem(head(tail(args)), dgen, mem);
        if ok_end.is_none() {
            (None, end)
        } else if (!al_truthy(&(xaire_fixnum_p(end)))) {
            (None, vec![sym("trap"), "bounds", "Index out of bounds"])
        } else if al_eq(op, sym("special")) {
            (true, vec![bytes_find_json_special(text, i, end)])
        } else if al_eq(op, sym("json-ws")) {
            (true, vec![bytes_skip_json_ws(text, i, end)])
        } else {
            let (ok_byte, n) = xaire_deref_mem(nth(2, args), dgen, mem);
            if ok_byte.is_none() {
                (None, n)
            } else if (!al_truthy(&(xaire_fixnum_p(n)))) {
                (None, vec![sym("trap"), "bounds", "Index out of bounds"])
            } else {
                (true, vec![bytes_find_byte_in(text, i, end, n)])
            }
        }
    } else if al_eq(op, sym("find")) {
        let (ok_byte, n) = xaire_deref_mem(head(tail(args)), dgen, mem);
        if ok_byte.is_none() {
            (None, n)
        } else if (!al_truthy(&(xaire_fixnum_p(n)))) {
            (None, vec![sym("trap"), "bounds", "Index out of bounds"])
        } else {
            (true, vec![bytes_find_byte(text, i, n)])
        }
    } else {
        let n = {
            let __xar_case_k = op;
            if __xar_case_k == sym("u32-at") {
                bytes_u32_at(text, i)
            } else if __xar_case_k == sym("u64-at") {
                bytes_u64_at(text, i)
            } else if __xar_case_k == sym("u16-at") {
                bytes_u16_at(text, i)
            } else if __xar_case_k == sym("u56-at") {
                bytes_u56_at(text, i)
            } else if __xar_case_k == sym("u16be-at") {
                bytes_u16be_at(text, i)
            } else if __xar_case_k == sym("u32be-at") {
                bytes_u32be_at(text, i)
            } else if __xar_case_k == sym("f64-at") {
                bytes_f64_at(text, i)
            } else if __xar_case_k == sym("f32-at") {
                bytes_f32_at(text, i)
            } else if __xar_case_k == sym("f64be-at") {
                bytes_f64be_at(text, i)
            } else {
                bytes_i64_at(text, i)
            }
        };
        (true, vec![(if al_truthy(&(xaire_fixnum_p(n))) { n } else { xaire_wrap_arena(n, astk) })])
    }
}

/// Interpret pure binary primitives without bypassing the interpreter's ban on host filesystem writes.
pub fn xaire_call_byte_op(spec: XaaeAnyList, args: XaaeAnyList, st: XaaeState) -> Val {
    let rname = head(spec);
    let arity = nth(1, spec);
    let op = nth(2, spec);
    let dgen = xaire_st_dgen(st);
    let mem = xaire_st_mem(st);
    let astk = xaire_st_astk(st);
    if (!(xaire_list_len(args) == arity)) {
        (None, vec![sym("trap"), "arity", concat(rname, " expects ", arity.to_string(), " args")])
    } else if al_eq(op, sym("write")) {
        (None, vec![sym("trap"), "cap", "bytes-write-file not permitted in interpreter"])
    } else if al_eq(op, sym("concat")) {
        let (ok, text) = xaire_byte_concat(head(args), dgen, mem, None);
        if ok.is_none() {
            (None, text)
        } else {
            (true, vec![xaire_wrap_arena(text, astk)])
        }
    } else if (al_eq(op, sym("xxh32")) || al_eq(op, sym("xxh64")) || al_eq(op, sym("xxh64-low"))) {
        xaire_byte_xxh(op, args, dgen, astk, mem)
    } else if al_eq(op, sym("find-in")) {
        let (ok_byte, n) = xaire_deref_mem(nth(3, args), dgen, mem);
        if ok_byte.is_none() {
            (None, n)
        } else if (!al_truthy(&(xaire_fixnum_p(n)))) {
            (None, vec![sym("trap"), "bounds", "Index out of bounds"])
        } else {
            let (ok, v) = xaire_deref_mem(head(args), dgen, mem);
            if ok.is_none() {
                (None, v)
            } else if (!stringp(v)) {
                (None, vec![sym("trap"), "type", "Expected string"])
            } else {
                xaire_byte_indexed(op, nth(3, spec), v, tail(args), dgen, astk, mem)
            }
        }
    } else {
        let (ok, v) = xaire_deref_mem(head(args), dgen, mem);
        if ok.is_none() {
            (None, v)
        } else if (arity == 1) {
            if (!numberp(v)) {
                (None, vec![sym("trap"), "type", "Expected integer"])
            } else {
                let text = {
                    let __xar_case_k = op;
                    if __xar_case_k == sym("byte") {
                        bytes_byte(al_mod(v, 256))
                    } else if __xar_case_k == sym("u32") {
                        bytes_u32(al_mod(v, 4294967296))
                    } else {
                        bytes_u64(al_mod(v, 18446744073709551616i128))
                    }
                };
                (true, vec![(if al_eq(op, sym("byte")) { text } else { xaire_wrap_arena(text, astk) })])
            }
        } else if (!stringp(v)) {
            (None, vec![sym("trap"), "type", "Expected string"])
        } else {
            xaire_byte_indexed(op, nth(3, spec), v, tail(args), dgen, astk, mem)
        }
    }
}

/// Reads a runtime operand without following references past the lifetime of their arena.
pub fn xaire_deref_live_href(v: Val, dgen: XaaeGenSet, agen: XaaeIntMap) -> Val {
    let (ok, dv) = xaire_deref(v, dgen);
    if (al_truthy(&(ok)) && al_truthy(&(xaire_tag_head_p(dv, sym("xaire-href"))))) {
        let (okl, res) = xaire_check_addr_live(nth(1, dv), dgen, agen);
        if al_truthy(&(okl)) {
            (true, dv)
        } else {
            (None, res)
        }
    } else {
        (ok, dv)
    }
}

/// Recognizes a user pair after shallow dereferencing (including AIR-L heap cons cells).
pub fn xaire_rt_pair_p(v: Val) -> bool {
    (pairp(v) && ((!al_truthy(&(xaire_raw_p(v)))) && (!al_truthy(&(xaire_special_val_p(v))))))
}

/// Checks for a byte match using boxed source arguments and the public runtime errors.
pub fn xaire_rt_string_eq_at(vals: XaaeAnyList, dgen: XaaeGenSet, mem: XaaeMemMap) -> Val {
    if (!(xaire_list_len(vals) == 3)) {
        (None, vec![sym("trap"), "arity", "rt_b_string_eq_at expects 3 args"])
    } else {
        let (ok1, s) = xaire_deref_mem(nth(0, vals), dgen, mem);
        if ok1.is_none() {
            (None, s)
        } else {
            let (ok2, i) = xaire_deref_mem(nth(1, vals), dgen, mem);
            if ok2.is_none() {
                (None, i)
            } else {
                let (ok3, pat) = xaire_deref_mem(nth(2, vals), dgen, mem);
                if ok3.is_none() {
                    (None, pat)
                } else if ((!stringp(s)) || (!stringp(pat))) {
                    (None, vec![sym("trap"), "type", "Expected string\n"])
                } else if (!numberp(i)) {
                    (None, vec![sym("trap"), "type", "Expected integer\n"])
                } else {
                    (true, vec![
                        if al_truthy(&(xaire_fixnum_p(i))) {
                            (if (i >= 0) { string_eq_at(s, i, pat) } else { None })
                        } else {
                            None
                        }
                    ])
                }
            }
        }
    }
}

/// Validates each cons cell and string independently, retaining the original first element for singleton joins.
pub fn xaire_rt_join_loop(xs: Val, sep: String, dgen: XaaeGenSet, mem: XaaeMemMap, astk: XaaeArenaStack, first: Val, rev: XaaeStrList) -> Val {
    let (ok, v) = xaire_deref_mem(xs, dgen, mem);
    if ok.is_none() {
        (None, v)
    } else if v.is_none() {
        (true, vec![(if rev.is_none() { "" } else { (if tail(rev).is_none() { first } else { xaire_wrap_arena(string_join(reverse(rev), sep), astk) }) })])
    } else if (!al_truthy(&(xaire_rt_pair_p(v)))) {
        (None, vec![sym("trap"), "type", "Expected pair\n"])
    } else {
        let (oks, s) = xaire_deref(head(v), dgen);
        if oks.is_none() {
            (None, s)
        } else if (!stringp(s)) {
            (None, vec![sym("trap"), "type", "Expected string\n"])
        } else {
            xaire_rt_join_loop(tail(v), sep, dgen, mem, astk, (if rev.is_none() { head(v) } else { first }), cons(s, rev))
        }
    }
}

/// Validates separator and list elements for `rt_b_string_join` (both direct calls and closures).
pub fn xaire_rt_string_join(vals: XaaeAnyList, dgen: XaaeGenSet, mem: XaaeMemMap, astk: XaaeArenaStack) -> Val {
    if (!(xaire_list_len(vals) == 2)) {
        (None, vec![sym("trap"), "arity", "rt_b_string_join expects 2 args"])
    } else {
        let (ok, sep) = xaire_deref(nth(1, vals), dgen);
        if ok.is_none() {
            (None, sep)
        } else if (!stringp(sep)) {
            (None, vec![sym("trap"), "type", "Expected string\n"])
        } else {
            xaire_rt_join_loop(head(vals), sep, dgen, mem, astk, None, None)
        }
    }
}

/// Dispatches boxed sequence operations (`len`, `at`, `elt`), delegating packed vectors and slices to `xaire-call-packed-rt`.
// !caps: !try
pub fn xaire_rt_sequence(rname: String, vals: XaaeAnyList, dgen: XaaeGenSet, mem: XaaeMemMap, st: XaaeState) -> Val {
    let len_p = (rname == "rt_b_len");
    let elt_p = (rname == "rt_b_elt");
    let n = (if al_truthy(&(len_p)) { 1 } else { 2 });
    if (!(xaire_list_len(vals) == n)) {
        (None, vec![sym("trap"), "arity", concat(rname, " expects ", n.to_string(), " args")])
    } else {
        let (ok, v) = xaire_deref_live_href(head(vals), dgen, xaire_st_agen(st));
        if ok.is_none() {
            (None, v)
        } else {
            let href = xaire_tag_head_p(v, sym("xaire-href"));
            let addr = (if al_truthy(&(href)) { nth(1, v) } else { 0 });
            let hk = if (al_truthy(&(href)) && (nth(2, v) == 5) && (!mem.is_none())) {
                xaire_href_hdr_kind(addr, mem)
            } else {
                None
            };
            let hkm = (if numberp(hk) { hk } else { -1 });
            let vec_like = if vecp(v) {
                true
            } else {
                al_or(
                    xaire_tag_head_p(v, sym("xaire-struct")),
                    || ((hkm == 104) || ((hkm == 120) || (hkm == 152)))
                )
            };
            let list_like = if v.is_none() {
                true
            } else {
                al_or(xaire_rt_pair_p(v), || (if al_truthy(&(href)) { (nth(2, v) == 1) } else { None }))
            };
            if al_truthy(&(len_p)) {
                if stringp(v) {
                    (true, vec![v.len()])
                } else if al_truthy(&(slicep(v))) {
                    (true, vec![v.len()])
                } else if mapp(v) {
                    (true, vec![xaire_map_count(v)])
                } else if (hkm == 168) {
                    xaire_call_rt("rt_b_map_len", vals, st)
                } else if ((hkm == 56) || (hkm == 88) || (hkm == 136) || (hkm == 184) || (hkm == 248)) {
                    (true, vec![xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"))])
                } else if (hkm == 200) {
                    (true, vec![xaire_unwrap_int(xaire_mem_load(mem, (addr + 24), "i64"))])
                } else if i64_vecp(v) {
                    (true, vec![v.len()])
                } else if i32_vecp(v) {
                    (true, vec![v.len()])
                } else if u8_vecp(v) {
                    (true, vec![v.len()])
                } else if f64_vecp(v) {
                    (true, vec![v.len()])
                } else if f32_vecp(v) {
                    (true, vec![v.len()])
                } else if al_truthy(&(vec_like)) {
                    xaire_call_rt("rt_b_vec_len", vals, st)
                } else if al_truthy(&(list_like)) {
                    xaire_rt_list_length(v, dgen, mem, 0)
                } else {
                    (None, vec![
                        sym("trap"),
                        "type",
                        concat("len expects str, vec, map, slice, or list, got ", xaire_rt_type_name(v, mem), "\n")
                    ])
                }
            } else if stringp(v) {
                xaire_call_rt((if al_truthy(&(elt_p)) { "rt_b_string_ref" } else { "rt_b_char_code_at" }), vals, st)
            } else if al_truthy(&(vec_like)) {
                xaire_call_rt("rt_b_vec_ref", vals, st)
            } else if ((!al_truthy(&(elt_p))) && al_truthy(&(slicep(v)))) {
                xaire_call_rt("rt_b_slice_ref", vals, st)
            } else if ((!al_truthy(&(elt_p))) && i64_vecp(v)) {
                xaire_call_rt("rt_b_i64_vec_ref", vals, st)
            } else if ((!al_truthy(&(elt_p))) && f64_vecp(v)) {
                xaire_call_rt("rt_b_f64_vec_ref", vals, st)
            } else if ((!al_truthy(&(elt_p))) && f32_vecp(v)) {
                xaire_call_rt("rt_b_f32_vec_ref", vals, st)
            } else if ((!al_truthy(&(elt_p))) && i32_vecp(v)) {
                xaire_call_rt("rt_b_i32_vec_ref", vals, st)
            } else if ((!al_truthy(&(elt_p))) && u8_vecp(v)) {
                xaire_call_rt("rt_b_u8_vec_ref", vals, st)
            } else if (al_truthy(&(list_like)) || al_truthy(&(elt_p))) {
                xaire_call_rt("rt_b_nth", vec![nth(1, vals), v], st)
            } else {
                (None, vec![
                    sym("trap"),
                    "type",
                    concat("at expects str, list, vec, typed vec, or slice, got ", xaire_rt_type_name(v, mem), "\n")
                ])
            }
        }
    }
}

/// Names boxed values (including AIR-L heap f64, BigInt, and map hrefs) in polymorphic collection diagnostics.
pub fn xaire_rt_type_name(v: Val, mem: XaaeMemMap) -> String {
    if numberp(v) {
        "integer"
    } else if f64p(v) {
        "f64"
    } else if symbolp(v) {
        "symbol"
    } else if mapp(v) {
        "map"
    } else if al_truthy(&(strbufp(v))) {
        "strbuf"
    } else if al_truthy(&(xaire_tag_head_p(v, sym("xaire-clo")))) {
        "function"
    } else if al_truthy(&(xaire_tag_head_p(v, sym("xaire-href")))) {
        let tg = nth(2, v);
        if (tg == 6) {
            "integer"
        } else if (tg == 4) {
            "function"
        } else if ((tg == 5) && (!mem.is_none())) {
            let hk = xaire_href_hdr_kind(nth(1, v), mem);
            if (hk == 216) {
                "f64"
            } else if (hk == 168) {
                "map"
            } else if (hk == 208) {
                "strbuf"
            } else {
                "object"
            }
        } else {
            "object"
        }
    } else {
        "object"
    }
}

/// Reads either field without losing access to virtual heap-backed pairs.
pub fn xaire_rt_pair_field(v: Val, car_p: bool, dgen: XaaeGenSet, mem: XaaeMemMap) -> Val {
    let (ok, p) = xaire_deref_mem(v, dgen, mem);
    if ok.is_none() {
        (None, p)
    } else if p.is_none() {
        (true, None)
    } else if (!al_truthy(&(xaire_rt_pair_p(p)))) {
        (None, vec![sym("trap"), "type", "Expected pair\n"])
    } else {
        (true, (if al_truthy(&(car_p)) { head(p) } else { tail(p) }))
    }
}

/// Implements pair accessors for both runtime calls and first-class closures.
pub fn xaire_rt_accessor(rname: String, vals: XaaeAnyList, dgen: XaaeGenSet, mem: XaaeMemMap) -> Val {
    if (!(xaire_list_len(vals) == 1)) {
        (None, vec![sym("trap"), "arity", concat(rname, " expects 1 arg")])
    } else {
        let (ok, v) = xaire_rt_pair_field(head(vals), ((rname == "rt_b_car") || ((rname == "rt_b_caar") || (rname == "rt_b_cdar"))), dgen, mem);
        if ok.is_none() {
            (None, v)
        } else if ((rname == "rt_b_car") || (rname == "rt_b_cdr")) {
            (true, vec![v])
        } else {
            let (ok2, w) = xaire_rt_pair_field(v, ((rname == "rt_b_caar") || (rname == "rt_b_cadr")), dgen, mem);
            if al_truthy(&(ok2)) {
                (true, vec![w])
            } else {
                (None, w)
            }
        }
    }
}

/// Finds a member tail or association entry without copying it, preserving object identity.
pub fn xaire_rt_list_search(needle: Val, xs: Val, assoc_p: bool, dgen: XaaeGenSet, mem: XaaeMemMap) -> Val {
    let (ok, v) = xaire_deref_mem(xs, dgen, mem);
    if ok.is_none() {
        (None, v)
    } else if (!al_truthy(&(xaire_rt_pair_p(v)))) {
        (true, vec![None])
    } else {
        let (oke, entry) = (if al_truthy(&(assoc_p)) { xaire_deref_mem(head(v), dgen, mem) } else { (true, None) });
        if oke.is_none() {
            (None, entry)
        } else if (al_truthy(&(assoc_p)) && (!al_truthy(&(xaire_rt_pair_p(entry))))) {
            xaire_rt_list_search(needle, tail(v), assoc_p, dgen, mem)
        } else {
            let (okm, hit) = xaire_deep_equal_wl(
    vec![cons(needle, (if al_truthy(&(assoc_p)) { head(entry) } else { head(v) }))],
    dgen,
    mem
);
            if okm.is_none() {
                (None, hit)
            } else if al_truthy(&(hit)) {
                (true, vec![(if al_truthy(&(assoc_p)) { head(v) } else { xs })])
            } else {
                xaire_rt_list_search(needle, tail(v), assoc_p, dgen, mem)
            }
        }
    }
}

/// Moves a reversed prefix onto an arbitrary (possibly dotted) list tail.
pub fn xaire_rt_append_prefix(rev: XaaeAnyList, tail_2: Val) -> Val {
    if rev.is_none() {
        tail_2
    } else {
        xaire_rt_append_prefix(tail(rev), cons(head(rev), tail_2))
    }
}

/// Copies the cons prefixes of each argument except the final tail, which may be any value.
pub fn xaire_rt_append_loop(cur: Val, rest: XaaeAnyList, rev: XaaeAnyList, dgen: XaaeGenSet, mem: XaaeMemMap, astk: XaaeArenaStack) -> Val {
    if rest.is_none() {
        (true, vec![(if rev.is_none() { cur } else { xaire_wrap_arena(xaire_rt_append_prefix(rev, cur), astk) })])
    } else {
        let (ok, v) = xaire_deref_mem(cur, dgen, mem);
        if ok.is_none() {
            (None, v)
        } else if al_truthy(&(xaire_rt_pair_p(v))) {
            xaire_rt_append_loop(tail(v), rest, cons(head(v), rev), dgen, mem, astk)
        } else {
            xaire_rt_append_loop(head(rest), tail(rest), rev, dgen, mem, astk)
        }
    }
}

/// Applies the pure collection calls whose result can be represented as a host map or list.
pub fn xaire_rt_map_op(rname: String, vals: XaaeAnyList, dgen: XaaeGenSet, agen: XaaeIntMap, mem: XaaeMemMap, astk: XaaeArenaStack) -> Val {
    let keys_p = (rname == "rt_b_map_keys");
    let pairs_p = (rname == "rt_b_map_from_pairs");
    let merge_p = (rname == "rt_b_map_merge");
    let n = (if (al_truthy(&(keys_p)) || al_truthy(&(pairs_p))) { 1 } else { 2 });
    if (!(xaire_list_len(vals) == n)) {
        (None, vec![sym("trap"), "arity", concat(rname, " expects ", n.to_string(), " args")])
    } else if al_truthy(&(pairs_p)) {
        xaire_rt_map_pairs(head(vals), HashMap::new(), dgen, agen, mem, astk)
    } else {
        let (ok, m) = xaire_deref_mem(head(vals), dgen, mem);
        if ok.is_none() {
            (None, m)
        } else if (!mapp(m)) {
            (None, vec![sym("trap"), "type", "Expected map\n"])
        } else if al_truthy(&(keys_p)) {
            (true, vec![xaire_wrap_arena(xaire_map_orig_keys(m), astk)])
        } else {
            let (ok2, k) = xaire_deref_mem(nth(1, vals), dgen, mem);
            if ok2.is_none() {
                (None, k)
            } else if al_truthy(&(merge_p)) {
                if (!mapp(k)) {
                    (None, vec![sym("trap"), "type", "Expected map\n"])
                } else {
                    (true, vec![xaire_wrap_arena(xaire_map_merge(m, k), astk)])
                }
            } else {
                let (ok3, err) = xaire_check_no_dead_wl(vec![nth(1, vals)], dgen, agen);
                if al_truthy(&(ok3)) {
                    (true, vec![xaire_wrap_arena(map_del(m, xaire_map_key(k, mem)), astk)])
                } else {
                    (None, err)
                }
            }
        }
    }
}

/// Builds the map in source order so the last occurrence of each key wins.
pub fn xaire_rt_map_pairs(xs: Val, m: XaaeAnyMap, dgen: XaaeGenSet, agen: XaaeIntMap, mem: XaaeMemMap, astk: XaaeArenaStack) -> Val {
    let (ok, v) = xaire_deref_mem(xs, dgen, mem);
    if ok.is_none() {
        (None, v)
    } else if (!al_truthy(&(xaire_rt_pair_p(v)))) {
        (true, vec![xaire_wrap_arena(m, astk)])
    } else {
        let (oke, entry) = xaire_deref_mem(head(v), dgen, mem);
        if oke.is_none() {
            (None, entry)
        } else if (!al_truthy(&(xaire_rt_pair_p(entry)))) {
            (None, vec![sym("trap"), "type", "Expected pair\n"])
        } else {
            let (okc, err) = xaire_check_no_dead_wl(vec![head(entry)], dgen, agen);
            if okc.is_none() {
                (None, err)
            } else {
                let (okk, key) = xaire_deref_mem(head(entry), dgen, mem);
                if al_truthy(&(okk)) {
                    xaire_rt_map_pairs(tail(v), xaire_map_put_key(m, key, tail(entry), mem), dgen, agen, mem, astk)
                } else {
                    (None, key)
                }
            }
        }
    }
}

/// Host closure sentinel substituted for VM closures during format-sexp/format-program so nested functions print as #<fn>.
pub fn xaire_fmt_fn_sentinel(x: Val) -> Val {
    x
}

/// Unforgeable private closure tag marking pre-formatted opaque AIR-L heap values (e.g. kind-168 maps of any length).
pub fn xaire_fmt_raw_tag(x: Val) -> Val {
    cons(x, None)
}

/// Formats non-structural tag-5 AIR-L heap objects (#<map:N>, packed vecs, pid, future, or #<obj>) in O(1).
pub fn xaire_href_opaque_sexp(addr: Val, hk: i64, mem: XaaeMemMap) -> String {
    if (hk == 168) {
        let mlen = xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"));
        if (numberp(mlen) && (mlen >= 0)) {
            concat("#<map:", concat(number_to_string(mlen), ">"))
        } else {
            "#<obj>"
        }
    } else if ((hk == 136) || (hk == 56) || (hk == 88) || (hk == 184) || (hk == 248)) {
        let vlen = xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"));
        let pfx = (if (hk == 136) { "#<i64-vec:" } else { (if (hk == 56) { "#<f64-vec:" } else { (if (hk == 88) { "#<f32-vec:" } else { (if (hk == 184) { "#<i32-vec:" } else { "#<u8-vec:" }) }) }) });
        if (numberp(vlen) && (vlen >= 0)) {
            concat(pfx, concat(number_to_string(vlen), ">"))
        } else {
            "#<obj>"
        }
    } else if (hk == 176) {
        "#<future>"
    } else if (hk == 72) {
        let pv = xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"));
        if numberp(pv) {
            let u = xaire_uwrap(pv, 64);
            let hi = al_div(u, 4294967296);
            let lo = al_mod(u, 4294967296);
            concat("#<pid:", concat(number_to_string(hi), concat(".", concat(number_to_string(lo), ">"))))
        } else {
            "#<obj>"
        }
    } else {
        "#<obj>"
    }
}

/// Walks a cons spine (host pairs or tag-1 heap hrefs) while checking arena liveness at each link.
/// Returns (values ok elems-in-order dotted-tail), with dotted-tail nil for proper lists.
pub fn xaire_reify_collect_spine(cur: Val, mem: XaaeMemMap, dgen: XaaeGenSet, agen: XaaeIntMap, rev_acc: XaaeAnyList) -> Val {
    let (ok, dv) = xaire_deref_live_href(cur, dgen, agen);
    if ok.is_none() {
        (None, dv, None)
    } else if dv.is_none() {
        (true, reverse(rev_acc), None)
    } else if (al_truthy(&(xaire_tag_head_p(dv, sym("xaire-href")))) && (nth(2, dv) == 1) && (!mem.is_none())) {
        let addr = nth(1, dv);
        xaire_reify_collect_spine(xaire_mem_load(mem, (addr + 16), "val"), mem, dgen, agen, cons(xaire_mem_load(mem, (addr + 8), "val"), rev_acc))
    } else if al_truthy(&(xaire_rt_pair_p(dv))) {
        xaire_reify_collect_spine(tail(dv), mem, dgen, agen, cons(head(dv), rev_acc))
    } else {
        (true, reverse(rev_acc), dv)
    }
}

/// Explicit-stack iterative state machine reifying VM wrappers, closures, and AIR-L heap values at arbitrary depth.
/// Returns (values ok reified-val has-raw-p) without host-stack recursion.
pub fn xaire_reify_sexp_loop(mode: Symbol, v: Val, stk: XaaeAnyList, has_raw: bool, mem: XaaeMemMap, dgen: XaaeGenSet, agen: XaaeIntMap) -> Val {
    if al_eq(mode, sym("enter")) {
        let (ok, dv) = xaire_deref_live_href(v, dgen, agen);
        if ok.is_none() {
            (None, dv, None)
        } else if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-clo")))) {
            let (okc, err) = xaire_check_no_dead_wl(nth(2, dv), dgen, agen);
            if okc.is_none() {
                (None, err, None)
            } else {
                xaire_reify_sexp_loop(sym("ret"), xaire_fmt_fn_sentinel, stk, has_raw, mem, dgen, agen)
            }
        } else if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-fut")))) {
            let (okc, err) = xaire_check_no_dead_wl(vec![nth(1, dv)], dgen, agen);
            if okc.is_none() {
                (None, err, None)
            } else {
                xaire_reify_sexp_loop(sym("ret"), cons(xaire_fmt_raw_tag, "#<future>"), stk, true, mem, dgen, agen)
            }
        } else if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-struct")))) {
            let sk = nth(1, dv);
            if ((sk == "vec") || (sk == "raw-f64-struct") || (sk == "raw-i64-struct")) {
                let items = nth(2, dv);
                if items.is_none() {
                    xaire_reify_sexp_loop(sym("ret"), vec![], stk, has_raw, mem, dgen, agen)
                } else {
                    xaire_reify_sexp_loop(sym("enter"), head(items), cons(vec![sym("vec-items"), tail(items), None], stk), has_raw, mem, dgen, agen)
                }
            } else {
                xaire_reify_sexp_loop(sym("ret"), cons(xaire_fmt_raw_tag, "#<obj>"), stk, true, mem, dgen, agen)
            }
        } else if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-href")))) {
            let addr = nth(1, dv);
            let htag = nth(2, dv);
            if ((htag == 1) && (!mem.is_none())) {
                let (oks, elems, tail_2) = xaire_reify_collect_spine(dv, mem, dgen, agen, None);
                if oks.is_none() {
                    (None, elems, None)
                } else {
                    xaire_reify_sexp_loop(sym("enter"), head(elems), cons(vec![sym("list-elems"), tail(elems), None, (!tail_2.is_none()), tail_2], stk), has_raw, mem, dgen, agen)
                }
            } else if (htag == 4) {
                xaire_reify_sexp_loop(sym("ret"), xaire_fmt_fn_sentinel, stk, has_raw, mem, dgen, agen)
            } else if ((htag == 5) && (!mem.is_none())) {
                let hk = xaire_href_hdr_kind(addr, mem);
                if (numberp(hk) && (hk == 104)) {
                    let vlen = xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"));
                    if (numberp(vlen) && (vlen >= 0)) {
                        let items = xaire_href_vec_to_list(mem, addr, 0, vlen, None);
                        if items.is_none() {
                            xaire_reify_sexp_loop(sym("ret"), vec![], stk, has_raw, mem, dgen, agen)
                        } else {
                            xaire_reify_sexp_loop(sym("enter"), head(items), cons(vec![sym("vec-items"), tail(items), None], stk), has_raw, mem, dgen, agen)
                        }
                    } else {
                        xaire_reify_sexp_loop(sym("ret"), cons(xaire_fmt_raw_tag, "#<obj>"), stk, true, mem, dgen, agen)
                    }
                } else if (numberp(hk) && ((hk == 120) || (hk == 152))) {
                    let totb = xaire_href_totb(addr, mem);
                    if (totb >= 16) {
                        let fs = xaire_href_raw_struct_fields(mem, addr, 16, totb, (hk == 120), None);
                        xaire_reify_sexp_loop(sym("enter"), xaire_mem_load(mem, (addr + 8), "val"), cons(vec![sym("raw-struct"), fs], stk), has_raw, mem, dgen, agen)
                    } else {
                        xaire_reify_sexp_loop(sym("ret"), cons(xaire_fmt_raw_tag, "#<obj>"), stk, true, mem, dgen, agen)
                    }
                } else if (numberp(hk) && (hk == 216)) {
                    xaire_reify_sexp_loop(sym("ret"), xaire_unwrap_f64(xaire_mem_load(mem, (addr + 8), "f64")), stk, has_raw, mem, dgen, agen)
                } else if numberp(hk) {
                    xaire_reify_sexp_loop(sym("ret"), cons(xaire_fmt_raw_tag, xaire_href_opaque_sexp(addr, hk, mem)), stk, true, mem, dgen, agen)
                } else {
                    xaire_reify_sexp_loop(sym("ret"), cons(xaire_fmt_raw_tag, "#<obj>"), stk, true, mem, dgen, agen)
                }
            } else if ((htag == 6) && (!mem.is_none())) {
                let iv = xaire_href_bigint_val(addr, mem);
                if numberp(iv) {
                    xaire_reify_sexp_loop(sym("ret"), iv, stk, has_raw, mem, dgen, agen)
                } else {
                    xaire_reify_sexp_loop(sym("ret"), cons(xaire_fmt_raw_tag, "#<obj>"), stk, true, mem, dgen, agen)
                }
            } else {
                xaire_reify_sexp_loop(sym("ret"), cons(xaire_fmt_raw_tag, "#<obj>"), stk, true, mem, dgen, agen)
            }
        } else if al_truthy(&(xaire_rt_pair_p(dv))) {
            let (oks, elems, tail_2) = xaire_reify_collect_spine(dv, mem, dgen, agen, None);
            if oks.is_none() {
                (None, elems, None)
            } else {
                xaire_reify_sexp_loop(sym("enter"), head(elems), cons(vec![sym("list-elems"), tail(elems), None, (!tail_2.is_none()), tail_2], stk), has_raw, mem, dgen, agen)
            }
        } else if vecp(dv) {
            let items = xaire_vec_to_list(dv);
            if items.is_none() {
                xaire_reify_sexp_loop(sym("ret"), vec![], stk, has_raw, mem, dgen, agen)
            } else {
                xaire_reify_sexp_loop(sym("enter"), head(items), cons(vec![sym("vec-items"), tail(items), None], stk), has_raw, mem, dgen, agen)
            }
        } else if mapp(dv) {
            let (okm, err) = xaire_check_no_dead_wl(vec![dv], dgen, agen);
            if okm.is_none() {
                (None, err, None)
            } else {
                xaire_reify_sexp_loop(sym("ret"), xaire_map_plain(dv), stk, has_raw, mem, dgen, agen)
            }
        } else {
            xaire_reify_sexp_loop(sym("ret"), dv, stk, has_raw, mem, dgen, agen)
        }
    } else if stk.is_none() {
        (true, v, has_raw)
    } else {
        let fr = head(stk);
        let rest = tail(stk);
        let ftag = head(fr);
        if al_eq(ftag, sym("vec-items")) {
            let rem = nth(1, fr);
            let ndone = cons(v, nth(2, fr));
            if rem.is_none() {
                xaire_reify_sexp_loop(sym("ret"), xaire_list_to_vec(reverse(ndone)), rest, has_raw, mem, dgen, agen)
            } else {
                xaire_reify_sexp_loop(sym("enter"), head(rem), cons(vec![sym("vec-items"), tail(rem), ndone], rest), has_raw, mem, dgen, agen)
            }
        } else if al_eq(ftag, sym("raw-struct")) {
            xaire_reify_sexp_loop(sym("ret"), xaire_list_to_vec(cons(v, nth(1, fr))), rest, has_raw, mem, dgen, agen)
        } else if al_eq(ftag, sym("list-elems")) {
            let rem = nth(1, fr);
            let ndone = cons(v, nth(2, fr));
            let has_tail = nth(3, fr);
            let raw_tail = nth(4, fr);
            if (!rem.is_none()) {
                xaire_reify_sexp_loop(sym("enter"), head(rem), cons(vec![sym("list-elems"), tail(rem), ndone, has_tail, raw_tail], rest), has_raw, mem, dgen, agen)
            } else if al_truthy(&(has_tail)) {
                xaire_reify_sexp_loop(sym("enter"), raw_tail, cons(vec![sym("list-tail"), ndone], rest), has_raw, mem, dgen, agen)
            } else {
                xaire_reify_sexp_loop(sym("ret"), reverse(ndone), rest, has_raw, mem, dgen, agen)
            }
        } else {
            xaire_reify_sexp_loop(sym("ret"), xaire_rt_append_prefix(nth(1, fr), v), rest, has_raw, mem, dgen, agen)
        }
    }
}

/// Reifies VM wrappers, nested closures, and AIR-L heap objects iteratively for S-expression and program formatting.
pub fn xaire_reify_sexp_val(v: Val, mem: XaaeMemMap, dgen: XaaeGenSet, agen: XaaeIntMap) -> Val {
    xaire_reify_sexp_loop(sym("enter"), v, None, None, mem, dgen, agen)
}

/// Collects elements along a reified cons spine while stopping before any opaque `(xaire-fmt-raw-tag . text)` tail.
pub fn xaire_collect_reified_pair(p: Val, acc: XaaeAnyList) -> (XaaeAnyList, Val) {
    if (pairp(p) && (!(al_eq(head(p), xaire_fmt_raw_tag)))) {
        xaire_collect_reified_pair(tail(p), cons(head(p), acc))
    } else {
        cons(acc, p)
    }
}

/// Verifies that a reified host value is a nil-terminated proper list without treating raw-tag cells as pairs.
pub fn xaire_reify_proper_list_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if (pairp(xs) && (!(al_eq(head(xs), xaire_fmt_raw_tag)))) {
        xaire_reify_proper_list_p(tail(xs))
    } else {
        None
    }
}

/// Explicit-stack formatter matching native `format-sexp` at arbitrary nesting depth, including opaque AIR-L heap tags.
pub fn xaire_format_sexp_loop(stk: XaaeFmtStk, out: XaaeStrList) -> String {
    if stk.is_none() {
        bytes_concat(reverse(out))
    } else {
        let top = head(stk);
        let rem = tail(stk);
        let tag = head(top);
        let item = tail(top);
        if (tag == 0) {
            xaire_format_sexp_loop(rem, cons(item, out))
        } else if (pairp(item) && al_eq(head(item), xaire_fmt_raw_tag)) {
            xaire_format_sexp_loop(rem, cons(tail(item), out))
        } else if pairp(item) {
            let col = xaire_collect_reified_pair(item, None);
            xaire_format_sexp_loop(xaire_push_sep_items(
                reverse(head(col)),
                if tail(col).is_none() {
                    cons(cons(0, ")"), rem)
                } else {
                    cons(cons(0, " . "), cons(cons(1, tail(col)), cons(cons(0, ")"), rem)))
                }
            ), cons("(", out))
        } else if vecp(item) {
            let es = xaire_vec_to_list(item);
            xaire_format_sexp_loop(xaire_push_sep_items(es, cons(cons(0, ")"), rem)), cons("#(", out))
        } else {
            xaire_format_sexp_loop(rem, cons(format_sexp(item), out))
        }
    }
}

/// Formats a reified value into its canonical native S-expression string representation.
pub fn xaire_format_sexp_reified(rv: Val) -> String {
    xaire_format_sexp_loop(vec![cons(1, rv)], None)
}

/// Picks a lowercase alphanumeric prefix absent from `flat` so placeholder symbols cannot collide with program text.
pub fn xaire_fresh_raw_prefix(flat: String, pfx: String) -> String {
    if (string_find(flat, pfx, 0) < 0) {
        pfx
    } else {
        xaire_fresh_raw_prefix(flat, concat(pfx, "x"))
    }
}

/// Replaces all occurrences of `needle` in `s` with `rep` tail-recursively.
pub fn xaire_str_replace_loop(s: String, needle: String, rep: String, pos: i64, acc: XaaeStrList) -> String {
    let hit = string_find(s, needle, pos);
    if (hit < 0) {
        bytes_concat(reverse(cons((&s[pos..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)))
    } else {
        xaire_str_replace_loop(s, needle, rep, (hit + needle.len()), cons(rep, cons((&s[pos..hit] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)))
    }
}

/// Substitutes recorded `(placeholder . raw-text)` pairs back into formatted program output.
pub fn xaire_apply_raw_subs(text: String, subs: XaaePairList<String, String>) -> String {
    if subs.is_none() {
        text
    } else {
        let pr = head(subs);
        xaire_apply_raw_subs(xaire_str_replace_loop(text, head(pr), tail(pr), 0, None), tail(subs))
    }
}

/// Iteratively replaces `(xaire-fmt-raw-tag . text)` leaves with collision-free lowercase symbols for `format-program`.
pub fn xaire_subst_raw_loop(mode: Symbol, v: Val, stk: XaaeAnyList, pfx: String, idx: i64, subs: XaaePairList<String, String>) -> Val {
    if al_eq(mode, sym("enter")) {
        if (pairp(v) && al_eq(head(v), xaire_fmt_raw_tag)) {
            let tok = concat(pfx, concat(number_to_string(idx), "z"));
            xaire_subst_raw_loop(sym("ret"), string_to_symbol(tok), stk, pfx, al_wrap((idx + 1)), cons(cons(tok, tail(v)), subs))
        } else if pairp(v) {
            let col = xaire_collect_reified_pair(v, None);
            let elems = reverse(head(col));
            let tail_2 = tail(col);
            xaire_subst_raw_loop(sym("enter"), head(elems), cons(vec![sym("list-elems"), tail(elems), None, (!tail_2.is_none()), tail_2], stk), pfx, idx, subs)
        } else if vecp(v) {
            let items = xaire_vec_to_list(v);
            if items.is_none() {
                xaire_subst_raw_loop(sym("ret"), vec![], stk, pfx, idx, subs)
            } else {
                xaire_subst_raw_loop(sym("enter"), head(items), cons(vec![sym("vec-items"), tail(items), None], stk), pfx, idx, subs)
            }
        } else {
            xaire_subst_raw_loop(sym("ret"), v, stk, pfx, idx, subs)
        }
    } else if stk.is_none() {
        (v, subs)
    } else {
        let fr = head(stk);
        let rest = tail(stk);
        let ftag = head(fr);
        if al_eq(ftag, sym("vec-items")) {
            let rem = nth(1, fr);
            let ndone = cons(v, nth(2, fr));
            if rem.is_none() {
                xaire_subst_raw_loop(sym("ret"), xaire_list_to_vec(reverse(ndone)), rest, pfx, idx, subs)
            } else {
                xaire_subst_raw_loop(sym("enter"), head(rem), cons(vec![sym("vec-items"), tail(rem), ndone], rest), pfx, idx, subs)
            }
        } else if al_eq(ftag, sym("list-elems")) {
            let rem = nth(1, fr);
            let ndone = cons(v, nth(2, fr));
            let has_tail = nth(3, fr);
            let raw_tail = nth(4, fr);
            if (!rem.is_none()) {
                xaire_subst_raw_loop(sym("enter"), head(rem), cons(vec![sym("list-elems"), tail(rem), ndone, has_tail, raw_tail], rest), pfx, idx, subs)
            } else if al_truthy(&(has_tail)) {
                xaire_subst_raw_loop(sym("enter"), raw_tail, cons(vec![sym("list-tail"), ndone], rest), pfx, idx, subs)
            } else {
                xaire_subst_raw_loop(sym("ret"), reverse(ndone), rest, pfx, idx, subs)
            }
        } else {
            xaire_subst_raw_loop(sym("ret"), xaire_rt_append_prefix(nth(1, fr), v), rest, pfx, idx, subs)
        }
    }
}

/// Formats a reified proper list of forms via host `format-program`, preserving any opaque AIR-L heap summaries.
pub fn xaire_format_program_reified(rv: Val, has_raw: bool) -> String {
    if has_raw.is_none() {
        format_program(rv)
    } else {
        let pfx = xaire_fresh_raw_prefix(xaire_format_sexp_reified(rv), "xairerawtok");
        let (clean, subs) = xaire_subst_raw_loop(sym("enter"), rv, None, pfx, 0, None);
        xaire_apply_raw_subs(format_program(clean), subs)
    }
}

/// Runs public conversion, reader, and digest builtins on dereferenced arguments with source-style traps.
pub fn xaire_rt_text_op(rname: String, vals: XaaeAnyList, dgen: XaaeGenSet, agen: XaaeIntMap, mem: XaaeMemMap, astk: XaaeArenaStack) -> Val {
    let hmac_p = (rname == "rt_b_hmac_sha256");
    let n = (if al_truthy(&(hmac_p)) { 2 } else { 1 });
    let op = head(vals);
    if (!(xaire_list_len(vals) == n)) {
        (None, vec![sym("trap"), "arity", concat(rname, " expects ", n.to_string(), " args")])
    } else {
        let (okl, lv) = xaire_deref_live_href(op, dgen, agen);
        if okl.is_none() {
            (None, lv)
        } else {
            let (ok, v) = xaire_deref_mem(lv, dgen, mem);
            if ok.is_none() {
                (None, v)
            } else if (rname == "rt_b_number_to_string") {
                if numberp(v) {
                    (true, vec![xaire_wrap_arena(number_to_string(v), astk)])
                } else {
                    (None, vec![sym("trap"), "type", "Expected integer\n"])
                }
            } else if (rname == "rt_b_symbol_to_string") {
                if (v.is_none() || symbolp(v)) {
                    (true, vec![(if v.is_none() { "nil" } else { symbol_to_string(v) })])
                } else {
                    (None, vec![sym("trap"), "type", "Runtime type error\n"])
                }
            } else if ((rname == "rt_b_str") && stringp(v)) {
                (true, vec![op])
            } else if ((rname == "rt_b_str") &&
                (numberp(v) || f64p(v) || al_truthy(&(slicep(v))) || v.is_none() || symbolp(v))) {
                (true, vec![xaire_wrap_arena(v.to_string(), astk)])
            } else if ((rname == "rt_b_format_sexp") || (rname == "rt_b_str") || (rname == "rt_b_format_program")) {
                let (okc, err) = xaire_check_no_dead_wl(vec![op], dgen, agen);
                if okc.is_none() {
                    (None, err)
                } else {
                    let (okr, rv, has_raw) = xaire_reify_sexp_val(op, mem, dgen, agen);
                    if okr.is_none() {
                        (None, rv)
                    } else if (rname == "rt_b_format_program") {
                        if al_truthy(&(xaire_reify_proper_list_p(rv))) {
                            (true, vec![xaire_wrap_arena(xaire_format_program_reified(rv, has_raw), astk)])
                        } else {
                            (None, vec![sym("trap"), "type", "Expected pair\n"])
                        }
                    } else {
                        (true, vec![xaire_wrap_arena(xaire_format_sexp_reified(rv), astk)])
                    }
                }
            } else if (!stringp(v)) {
                (None, vec![sym("trap"), "type", "Expected string\n"])
            } else if (rname == "rt_b_parse_lisp") {
                let r = xaire_safe_parse_lisp(v);
                if al_truthy(&(xaire_err_p(r))) {
                    (None, vec![sym("trap"), "user", tail(r)])
                } else {
                    (true, vec![xaire_wrap_arena(tail(r), astk)])
                }
            } else if al_truthy(&(hmac_p)) {
                let (ok2, s) = xaire_deref_mem(nth(1, vals), dgen, mem);
                if ok2.is_none() {
                    (None, s)
                } else if (!stringp(s)) {
                    (None, vec![sym("trap"), "type", "Expected string\n"])
                } else {
                    (true, vec![xaire_wrap_arena(hmac_sha256(v, s), astk)])
                }
            } else {
                (true, vec![xaire_wrap_arena(sha256(v), astk)])
            }
        }
    }
}

/// Uses the host fixnum operations after checking source-level arity and operand types.
pub fn xaire_rt_fx(op: String, vals: XaaeAnyList, dgen: XaaeGenSet) -> Val {
    let n = xaire_list_len(vals);
    let unary = ((n == 1) && (op == "fx-"));
    if (!(al_truthy(&(unary)) || (n == 2))) {
        (None, vec![sym("trap"), "arity", "Arity mismatch\n"])
    } else {
        let (ok, vs) = xaire_deref_list(vals, dgen, None);
        if ok.is_none() {
            (None, vs)
        } else {
            let a = (if al_truthy(&(unary)) { 0 } else { head(vs) });
            let b = (if al_truthy(&(unary)) { head(vs) } else { nth(1, vs) });
            if (!(al_truthy(&(xaire_fixnum_p(a))) && al_truthy(&(xaire_fixnum_p(b))))) {
                (None, vec![sym("trap"), "type", "Expected integer\n"])
            } else if ((b == 0) && ((op == "fx/") || (op == "fxmod"))) {
                (None, vec![sym("trap"), "div0", "Division by zero\n"])
            } else {
                (true, vec![(if (op == "fx+") { al_wrap((a + b)) } else { (if (op == "fx-") { al_wrap((a - b)) } else { (if (op == "fx*") { al_wrap((a * b)) } else { (if (op == "fx/") { al_wrap(al_div(a, b)) } else { (if (op == "fxmod") { al_mod(a, b) } else { (if (op == "fx<") { (a < b) } else { (if (op == "fx>") { (a > b) } else { (if (op == "fx<=") { (a <= b) } else { (if (op == "fx>=") { (a >= b) } else { (if (op == "fx=") { (a == b) } else { (if (op == "fxand") { (a & b) } else { (if (op == "fxor") { (a | b) } else { (if (op == "fxxor") { (a ^ b) } else { (if (op == "fxshl") { al_wrap((a << (b & 63))) } else { (if (op == "fxmulhi") { fxmulhi(a, b) } else { (a >> (b & 63)) }) }) }) }) }) }) }) }) }) }) }) }) }) }) })])
            }
        }
    }
}

/// Maps each fixnum runtime entry point to its source-level builtin name.
pub fn xaire_rt_fx_name(rname: String) -> Val {
    if (rname == "rt_b_fx_add") {
        "fx+"
    } else if ((rname == "rt_b_fx_sub") || (rname == "rt_b_fx_sub_v")) {
        "fx-"
    } else if (rname == "rt_b_fx_mul") {
        "fx*"
    } else if (rname == "rt_b_fx_div") {
        "fx/"
    } else if (rname == "rt_b_fx_mod") {
        "fxmod"
    } else if (rname == "rt_b_fx_lt") {
        "fx<"
    } else if (rname == "rt_b_fx_gt") {
        "fx>"
    } else if (rname == "rt_b_fx_le") {
        "fx<="
    } else if (rname == "rt_b_fx_ge") {
        "fx>="
    } else if (rname == "rt_b_fx_eq") {
        "fx="
    } else if (rname == "rt_b_fxand") {
        "fxand"
    } else if (rname == "rt_b_fxor") {
        "fxor"
    } else if (rname == "rt_b_fxxor") {
        "fxxor"
    } else if (rname == "rt_b_fxshl") {
        "fxshl"
    } else if (rname == "rt_b_fxshr") {
        "fxshr"
    } else if (rname == "rt_b_fxmulhi") {
        "fxmulhi"
    } else {
        None
    }
}

/// Extracts the element count of a host vec, AIR-H struct, or tag-5 heap vec/raw-struct href, returning `nil` otherwise.
// local
fn xaire_vec_len_val(dv: Val, mem: XaaeMemMap) -> Val {
    if vecp(dv) {
        dv.len()
    } else if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-struct")))) {
        xaire_list_len(nth(2, dv))
    } else if (al_truthy(&(xaire_tag_head_p(dv, sym("xaire-href")))) && (nth(2, dv) == 5)) {
        let addr = nth(1, dv);
        let hk = xaire_href_hdr_kind(addr, mem);
        if (hk == 104) {
            xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"))
        } else if ((hk == 120) || (hk == 152)) {
            al_div((xaire_href_totb(addr, mem) - 8), 8)
        } else {
            None
        }
    } else {
        None
    }
}

/// Reads element `idx-v` from a host vec, AIR-H struct, or tag-5 heap vec/raw-struct href, boxing raw fields in `astk`.
// local
fn xaire_vec_ref_val(dv: Val, idx_v: Val, op: String, mem: XaaeMemMap, astk: XaaeArenaStack) -> Val {
    if vecp(dv) {
        xaire_ok_star_((idx(xaire_resolve_idx(idx_v, dv.len(), op)))(), (true, al_vec_ref(dv, idx)))
    } else if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-struct")))) {
        let fs = nth(2, dv);
        xaire_ok_star_((idx(xaire_resolve_idx(idx_v, xaire_list_len(fs), op)))(), (true, nth(idx, fs)))
    } else if (al_truthy(&(xaire_tag_head_p(dv, sym("xaire-href")))) && (nth(2, dv) == 5)) {
        let addr = nth(1, dv);
        let hk = xaire_href_hdr_kind(addr, mem);
        if (hk == 104) {
            let vlen = xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"));
            xaire_ok_star_(
                (idx(xaire_resolve_idx(idx_v, vlen, op)))(),
                (true, xaire_mem_load(mem, (addr + 16 + (idx * 8)), "val"))
            )
        } else if ((hk == 120) || (hk == 152)) {
            let nfields = al_div((xaire_href_totb(addr, mem) - 8), 8);
            xaire_ok_star_(
                (idx(xaire_resolve_idx(idx_v, nfields, op)))(),
                (true, (if (idx == 0) { xaire_mem_load(mem, (addr + 8), "val") } else { (if (hk == 120) { xaire_wrap_arena(xaire_unwrap_f64(xaire_mem_load(mem, (addr + 16 + ((idx - 1) * 8)), "f64")), astk) } else { {
                    let iv = xaire_unwrap_int(xaire_mem_load(mem, (addr + 16 + ((idx - 1) * 8)), "i64"));
                    if al_truthy(&(xaire_fixnum_p(iv))) {
                        iv
                    } else {
                        xaire_wrap_arena(iv, astk)
                    }
                } }) }))
            )
        } else {
            xaire_trap("type", concat(op, " expects vec or struct"))
        }
    } else {
        xaire_trap("type", concat(op, " expects vec or struct"))
    }
}

