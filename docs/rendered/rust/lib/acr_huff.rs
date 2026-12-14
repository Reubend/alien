// [Alien pure view (rust) | 16 fns, 2 structs | 0 effectful]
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

pub mod acr_huff {
    // export: hufftable, make-hufftable, hufftable-codes, hufftable-lens, hufftable-left, hufftable-right, hufftable-syms, acr-huff-build-table, acr-huff-encode-with, acr-huff-encode, acr-huff-decode-range-with, acr-huff-decode-limit, acr-huff-decode

    use result as res;

    /// Precomputed canonical RFC 7541 Appendix B encode codewords and binary decode trie.
    pub struct HuffTable {
        pub codes: Vec<i64>,
        pub lens: Vec<i64>,
        pub left: Vec<i64>,
        pub right: Vec<i64>,
        pub syms: Vec<i64>,
    }

    pub fn make_hufftable(codes: Vec<i64>, lens: Vec<i64>, left: Vec<i64>, right: Vec<i64>, syms: Vec<i64>) -> HuffTable {
        HuffTable { codes, lens, left, right, syms }
    }

    /// Mutable-style accumulator record passed while building the 520-node Huffman decode trie.
    pub struct HuffTrieAcc {
        pub left: Vec<i64>,
        pub right: Vec<i64>,
        pub syms: Vec<i64>,
        pub alloc: i64,
    }

    pub fn make_hufftrieacc(left: Vec<i64>, right: Vec<i64>, syms: Vec<i64>, alloc: i64) -> HuffTrieAcc {
        HuffTrieAcc { left, right, syms, alloc }
    }

    /// Return the 257-element RFC 7541 Appendix B Huffman code bit-length vector (0..255 + EOS=256).
    // local
    fn huff_bitlens_vec() -> Vec<i64> {
        vec![
            13,
            23,
            28,
            28,
            28,
            28,
            28,
            28,
            28,
            24,
            30,
            28,
            28,
            30,
            28,
            28,
            28,
            28,
            28,
            28,
            28,
            28,
            30,
            28,
            28,
            28,
            28,
            28,
            28,
            28,
            28,
            28,
            6,
            10,
            10,
            12,
            13,
            6,
            8,
            11,
            10,
            10,
            8,
            11,
            8,
            6,
            6,
            6,
            5,
            5,
            5,
            6,
            6,
            6,
            6,
            6,
            6,
            6,
            7,
            8,
            15,
            6,
            12,
            10,
            13,
            6,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            8,
            7,
            8,
            13,
            19,
            13,
            14,
            6,
            15,
            5,
            6,
            5,
            6,
            5,
            6,
            6,
            6,
            5,
            7,
            7,
            6,
            6,
            6,
            5,
            6,
            7,
            6,
            5,
            5,
            6,
            7,
            7,
            7,
            7,
            7,
            15,
            11,
            14,
            13,
            28,
            20,
            22,
            20,
            20,
            22,
            22,
            22,
            23,
            22,
            23,
            23,
            23,
            23,
            23,
            24,
            23,
            24,
            24,
            22,
            23,
            24,
            23,
            23,
            23,
            23,
            21,
            22,
            23,
            22,
            23,
            23,
            24,
            22,
            21,
            20,
            22,
            22,
            23,
            23,
            21,
            23,
            22,
            22,
            24,
            21,
            22,
            23,
            23,
            21,
            21,
            22,
            21,
            23,
            22,
            23,
            23,
            20,
            22,
            22,
            22,
            23,
            22,
            22,
            23,
            26,
            26,
            20,
            19,
            22,
            23,
            22,
            25,
            26,
            26,
            26,
            27,
            27,
            26,
            24,
            25,
            19,
            21,
            26,
            27,
            27,
            26,
            27,
            24,
            21,
            21,
            26,
            26,
            28,
            27,
            27,
            27,
            20,
            24,
            20,
            21,
            22,
            21,
            21,
            23,
            22,
            22,
            25,
            25,
            24,
            24,
            26,
            23,
            26,
            27,
            26,
            26,
            27,
            27,
            27,
            27,
            27,
            28,
            27,
            27,
            27,
            27,
            27,
            26,
            30
        ]
    }

    /// Swap the 4 bytes of an unsigned 32-bit word between big-endian and little-endian order.
    // local
    fn swap_u32(w: i64) -> i64 {
        ((al_wrap(((w & 255) << 24)) | al_wrap((((w >> 8) & 255) << 16))) | (al_wrap((((w >> 16) & 255) << 8)) | ((w >> 24) & 255)))
    }

    /// Encode an unsigned 32-bit word as 4 big-endian bytes.
    // local
    fn u32_be(w: i64) -> String {
        bytes_u32(swap_u32(w))
    }

    /// Count how many Huffman symbols occupy each bit length 1..30.
    // local
    fn huff_count_lens(lens: Vec<i64>, i: i64, counts: Vec<i64>) -> Vec<i64> {
        if (i >= 257) {
            counts
        } else {
            let bl = al_at(lens, i);
            let c1 = i64_vec_set(counts, bl, al_wrap((al_vec_ref(counts, bl) + 1)));
            huff_count_lens(lens, al_wrap((i + 1)), c1)
        }
    }

    /// Compute the starting canonical Huffman codeword for each bit length 1..30.
    // local
    fn huff_next_codes(counts: Vec<i64>, bl: i64, code: i64, next_c: Vec<i64>) -> Vec<i64> {
        if (bl > 30) {
            next_c
        } else {
            let nc = al_wrap((al_wrap((code + al_vec_ref(counts, al_wrap((bl - 1))))) << 1));
            let next_c1 = i64_vec_set(next_c, bl, nc);
            huff_next_codes(counts, al_wrap((bl + 1)), nc, next_c1)
        }
    }

    /// Assign canonical Huffman codewords for symbols 0..256 in ascending symbol order.
    // local
    fn huff_assign_codes(lens: Vec<i64>, next_c: Vec<i64>, i: i64, codes: Vec<i64>) -> Vec<i64> {
        if (i >= 257) {
            codes
        } else {
            let bl = al_at(lens, i);
            let c = al_vec_ref(next_c, bl);
            let codes1 = i64_vec_set(codes, i, c);
            let next_c1 = i64_vec_set(next_c, bl, al_wrap((c + 1)));
            huff_assign_codes(lens, next_c1, al_wrap((i + 1)), codes1)
        }
    }

    /// Insert one symbol codeword into the binary Huffman decode trie.
    // local
    fn huff_trie_insert_bits(left: Vec<i64>, right: Vec<i64>, syms: Vec<i64>, node: i64, code: i64, bit_idx: i64, sym_2: i64, alloc: i64) -> HuffTrieAcc {
        if (bit_idx < 0) {
            make_hufftrieacc(left, right, i64_vec_set(syms, node, sym_2), alloc)
        } else {
            let b = ((code >> (bit_idx & 63)) & 1);
            let child = (if (b == 0) { al_vec_ref(left, node) } else { al_vec_ref(right, node) });
            if (child >= 0) {
                huff_trie_insert_bits(left, right, syms, child, code, al_wrap((bit_idx - 1)), sym_2, alloc)
            } else {
                let nn = alloc;
                if (b == 0) {
                    huff_trie_insert_bits(i64_vec_set(left, node, nn), right, syms, nn, code, al_wrap((bit_idx - 1)), sym_2, al_wrap((alloc + 1)))
                } else {
                    huff_trie_insert_bits(left, i64_vec_set(right, node, nn), syms, nn, code, al_wrap((bit_idx - 1)), sym_2, al_wrap((alloc + 1)))
                }
            }
        }
    }

    /// Populate the binary decode trie for all 257 RFC 7541 Appendix B symbols.
    // local
    fn huff_trie_build(codes: Vec<i64>, lens: Vec<i64>, left: Vec<i64>, right: Vec<i64>, syms: Vec<i64>, i: i64, alloc: i64) -> HuffTrieAcc {
        if (i >= 257) {
            make_hufftrieacc(left, right, syms, alloc)
        } else {
            let acc1 = huff_trie_insert_bits(left, right, syms, 0, al_vec_ref(codes, i), al_wrap((al_at(lens, i) - 1)), i, alloc);
            huff_trie_build(codes, lens, hufftrieacc_left(acc1), hufftrieacc_right(acc1), hufftrieacc_syms(acc1), al_wrap((i + 1)), hufftrieacc_alloc(acc1))
        }
    }

    /// Build the complete RFC 7541 Appendix B Huffman encode/decode table.
    pub fn acr_huff_build_table() -> HuffTable {
        let lens = huff_bitlens_vec();
        let counts = huff_count_lens(lens, 0, vec![0; (32) as usize]);
        let next_c = huff_next_codes(counts, 1, 0, vec![0; (32) as usize]);
        let codes = huff_assign_codes(lens, next_c, 0, vec![0; (257) as usize]);
        let tacc = huff_trie_build(codes, lens, vec![-1; (520) as usize], vec![-1; (520) as usize], vec![-1; (520) as usize], 0, 1);
        make_hufftable(codes, lens, hufftrieacc_left(tacc), hufftrieacc_right(tacc), hufftrieacc_syms(tacc))
    }

    /// Encode raw bytes into RFC 7541 Appendix B Huffman bits using a single !strbuf (self-tail-recursive for O(1)
    /// Wasm32 stack; drains bytes before each codeword so nbits stays strictly in 0..7 and nb1 <= 37 << 60).
    // local
    // !unique: sb: !strbuf
    fn huff_encode_loop(s: String, i: i64, n: i64, codes: Vec<i64>, lens: Vec<i64>, acc: i64, nbits: i64, sb: Strbuf) -> String {
        if (nbits >= 8) {
            let rem = al_wrap((nbits - 8));
            let oct = ((acc >> (rem & 63)) & 255);
            let acc1 = (if (rem == 0) { 0 } else { (acc & al_wrap((al_wrap((1 << (rem & 63))) - 1))) });
            huff_encode_loop(s, i, n, codes, lens, acc1, rem, strbuf_push_byte_bang(sb, oct))
        } else if (i >= n) {
            if (nbits == 0) {
                strbuf_to_str(sb)
            } else {
                let pad = al_wrap((8 - nbits));
                let oct = (al_wrap((acc << (pad & 63))) | al_wrap((al_wrap((1 << (pad & 63))) - 1)));
                strbuf_to_str(strbuf_push_byte_bang(sb, (oct & 255)))
            }
        } else {
            let b = al_at(s, i);
            let bl = al_at(lens, b);
            if ((bl < 1) || (bl > 30)) {
                ""
            } else {
                let acc1 = (al_wrap((acc << (bl & 63))) | al_vec_ref(codes, b));
                let nb1 = al_wrap((nbits + bl));
                huff_encode_loop(s, al_wrap((i + 1)), n, codes, lens, acc1, nb1, sb)
            }
        }
    }

    /// Encode s using a caller-supplied prebuilt Huffman table (fails closed to "" on malformed table).
    pub fn acr_huff_encode_with(ht: HuffTable, s: String) -> String {
        let codes = hufftable_codes(ht);
        let lens = hufftable_lens(ht);
        if ((codes.len() < 256) || (lens.len() < 256)) {
            ""
        } else {
            huff_encode_loop(s, 0, s.len(), codes, lens, 0, 0, strbuf_new(s.len()))
        }
    }

    /// Encode s using RFC 7541 Appendix B Huffman coding.
    pub fn acr_huff_encode(s: String) -> String {
        acr_huff_encode_with(acr_huff_build_table(), s)
    }

    /// Decode bits from s[start..end) into a single !strbuf while enforcing limit before each byte.
    // local
    // !unique: sb: !strbuf
    fn huff_decode_loop(s: String, i: i64, end: i64, oct: i64, bit_idx: i64, node: i64, bits_in_sym: i64, all_ones: bool, left: Vec<i64>, right: Vec<i64>, syms: Vec<i64>, tlen: i64, sb: Strbuf, count: i64, limit: i64) -> res::Result<String, String> {
        if (bit_idx < 0) {
            if (i >= end) {
                if ((bits_in_sym <= 7) && ((bits_in_sym == 0) || al_truthy(&(all_ones)))) {
                    res::ok(strbuf_to_str(sb))
                } else {
                    res::err("huff: invalid RFC 7541 padding")
                }
            } else {
                huff_decode_loop(s, al_wrap((i + 1)), end, al_at(s, i), 7, node, bits_in_sym, all_ones, left, right, syms, tlen, sb, count, limit)
            }
        } else {
            let b = ((oct >> (bit_idx & 63)) & 1);
            let next = (if (b == 0) { al_vec_ref(left, node) } else { al_vec_ref(right, node) });
            let bit1 = al_wrap((bit_idx - 1));
            if ((next < 0) || (next >= tlen)) {
                res::err("huff: invalid codeword")
            } else {
                let symbol = al_vec_ref(syms, next);
                if (symbol == 256) {
                    res::err("huff: unexpected EOS symbol")
                } else if (symbol < 0) {
                    huff_decode_loop(s, i, end, oct, bit1, next, al_wrap((bits_in_sym + 1)), (if al_truthy(&(all_ones)) { (b == 1) } else { None }), left, right, syms, tlen, sb, count, limit)
                } else if (symbol > 255) {
                    res::err("huff: invalid Huffman table")
                } else if (count >= limit) {
                    res::err("huff: decoded length exceeds budget")
                } else {
                    huff_decode_loop(s, i, end, oct, bit1, 0, 0, true, left, right, syms, tlen, strbuf_push_byte_bang(sb, symbol), al_wrap((count + 1)), limit)
                }
            }
        }
    }

    /// Decode a slice s[start..end) using a prebuilt table, rejecting invalid slices, tables, padding, or output > limit.
    pub fn acr_huff_decode_range_with(ht: HuffTable, s: String, start: i64, end: i64, limit: i64) -> res::Result<String, String> {
        let left = hufftable_left(ht);
        let right = hufftable_right(ht);
        let syms = hufftable_syms(ht);
        let tlen = left.len();
        if ((start < 0) || (end < start) || (end > s.len())) {
            res::err("huff: invalid slice bounds")
        } else if (limit < 0) {
            res::err("huff: negative limit")
        } else if ((tlen <= 0) || (!(right.len() == tlen)) || (!(syms.len() == tlen))) {
            res::err("huff: invalid Huffman table")
        } else {
            let eff_lim = (if (limit > 67108864) { 67108864 } else { limit });
            let raw_len = al_wrap((end - start));
            let init_cap = (if (raw_len < eff_lim) { raw_len } else { eff_lim });
            huff_decode_loop(s, start, end, 0, -1, 0, 0, true, left, right, syms, tlen, strbuf_new(init_cap), 0, eff_lim)
        }
    }

    /// Decode a Huffman-encoded string with an explicit decoded-byte budget limit.
    pub fn acr_huff_decode_limit(s: String, limit: i64) -> res::Result<String, String> {
        acr_huff_decode_range_with(acr_huff_build_table(), s, 0, s.len(), limit)
    }

    /// Decode a Huffman-encoded string with the RFC 7541 worst-case 8/5x ceiling (<= 64 MiB).
    pub fn acr_huff_decode(s: String) -> Option<String> {
        let n = s.len();
        let max_out = al_wrap(al_div(al_wrap((al_wrap((n * 8)) + 4)), 5));
        let cap = (if (max_out > 67108864) { 67108864 } else { max_out });
        let __xar_m = acr_huff_decode_limit(s, cap);
        if false {
            v
        } else if false {
            None
        } else {
            None
        }
    }

}

