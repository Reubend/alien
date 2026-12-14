# [Alien pure view (python) | 16 fns, 2 structs | 0 effectful]
from __future__ import annotations
from dataclasses import dataclass
# Alien semantics helpers used below
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# module acr_huff

# export: hufftable, make-hufftable, hufftable-codes, hufftable-lens, hufftable-left, hufftable-right, hufftable-syms, acr-huff-build-table, acr-huff-encode-with, acr-huff-encode, acr-huff-decode-range-with, acr-huff-decode-limit, acr-huff-decode

import result as res

# Precomputed canonical RFC 7541 Appendix B encode codewords and binary decode trie.
@dataclass(frozen=True)
class AcrHuff__HuffTable:
    codes: list[int]
    lens: list[int]
    left: list[int]
    right: list[int]
    syms: list[int]

# Mutable-style accumulator record passed while building the 520-node Huffman decode trie.
@dataclass(frozen=True)
class AcrHuff__HuffTrieAcc:
    left: list[int]
    right: list[int]
    syms: list[int]
    alloc: int

# Return the 257-element RFC 7541 Appendix B Huffman code bit-length vector (0..255 + EOS=256).
# local
def acr_huff__huff_bitlens_vec() -> list[int]:
    return [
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

# Swap the 4 bytes of an unsigned 32-bit word between big-endian and little-endian order.
# local
def acr_huff__swap_u32(w: int) -> int:
    return ((al_wrap(((w & 255) << 24)) | al_wrap((((w >> 8) & 255) << 16))) | (al_wrap((((w >> 16) & 255) << 8)) | ((w >> 24) & 255)))

# Encode an unsigned 32-bit word as 4 big-endian bytes.
# local
def acr_huff__u32_be(w: int) -> str:
    return bytes_u32(acr_huff__swap_u32(w))

# Count how many Huffman symbols occupy each bit length 1..30.
# local
def acr_huff__huff_count_lens(lens: list[int], i: int, counts: list[int]) -> list[int]:
    if (i >= 257):
        return counts
    else:
        bl = al_at(lens, i)
        c1 = i64_vec_set(counts, bl, al_wrap((al_vec_ref(counts, bl) + 1)))
        return acr_huff__huff_count_lens(lens, al_wrap((i + 1)), c1)

# Compute the starting canonical Huffman codeword for each bit length 1..30.
# local
def acr_huff__huff_next_codes(counts: list[int], bl: int, code: int, next_c: list[int]) -> list[int]:
    if (bl > 30):
        return next_c
    else:
        nc = al_wrap((al_wrap((code + al_vec_ref(counts, al_wrap((bl - 1))))) << 1))
        next_c1 = i64_vec_set(next_c, bl, nc)
        return acr_huff__huff_next_codes(counts, al_wrap((bl + 1)), nc, next_c1)

# Assign canonical Huffman codewords for symbols 0..256 in ascending symbol order.
# local
def acr_huff__huff_assign_codes(lens: list[int], next_c: list[int], i: int, codes: list[int]) -> list[int]:
    if (i >= 257):
        return codes
    else:
        bl = al_at(lens, i)
        c = al_vec_ref(next_c, bl)
        codes1 = i64_vec_set(codes, i, c)
        next_c1 = i64_vec_set(next_c, bl, al_wrap((c + 1)))
        return acr_huff__huff_assign_codes(lens, next_c1, al_wrap((i + 1)), codes1)

# Insert one symbol codeword into the binary Huffman decode trie.
# local
def acr_huff__huff_trie_insert_bits(left: list[int], right: list[int], syms: list[int], node: int, code: int, bit_idx: int, sym_2: int, alloc: int) -> AcrHuff__HuffTrieAcc:
    if (bit_idx < 0):
        return acr_huff__make_hufftrieacc(left, right, i64_vec_set(syms, node, sym_2), alloc)
    else:
        b = ((code >> (bit_idx & 63)) & 1)
        child = (al_vec_ref(left, node) if al_num_eq(b, 0) else al_vec_ref(right, node))
        if (child >= 0):
            return acr_huff__huff_trie_insert_bits(left, right, syms, child, code, al_wrap((bit_idx - 1)), sym_2, alloc)
        else:
            nn = alloc
            if al_num_eq(b, 0):
                return acr_huff__huff_trie_insert_bits(i64_vec_set(left, node, nn), right, syms, nn, code, al_wrap((bit_idx - 1)), sym_2, al_wrap((alloc + 1)))
            else:
                return acr_huff__huff_trie_insert_bits(left, i64_vec_set(right, node, nn), syms, nn, code, al_wrap((bit_idx - 1)), sym_2, al_wrap((alloc + 1)))

# Populate the binary decode trie for all 257 RFC 7541 Appendix B symbols.
# local
def acr_huff__huff_trie_build(codes: list[int], lens: list[int], left: list[int], right: list[int], syms: list[int], i: int, alloc: int) -> AcrHuff__HuffTrieAcc:
    if (i >= 257):
        return acr_huff__make_hufftrieacc(left, right, syms, alloc)
    else:
        acc1 = acr_huff__huff_trie_insert_bits(left, right, syms, 0, al_vec_ref(codes, i), al_wrap((al_at(lens, i) - 1)), i, alloc)
        return acr_huff__huff_trie_build(codes, lens, acr_huff__hufftrieacc_left(acc1), acr_huff__hufftrieacc_right(acc1), acr_huff__hufftrieacc_syms(acc1), al_wrap((i + 1)), acr_huff__hufftrieacc_alloc(acc1))

# Build the complete RFC 7541 Appendix B Huffman encode/decode table.
def acr_huff__acr_huff_build_table() -> AcrHuff__HuffTable:
    lens = acr_huff__huff_bitlens_vec()
    counts = acr_huff__huff_count_lens(lens, 0, ([0] * 32))
    next_c = acr_huff__huff_next_codes(counts, 1, 0, ([0] * 32))
    codes = acr_huff__huff_assign_codes(lens, next_c, 0, ([0] * 257))
    tacc = acr_huff__huff_trie_build(codes, lens, ([-1] * 520), ([-1] * 520), ([-1] * 520), 0, 1)
    return acr_huff__make_hufftable(
        codes,
        lens,
        acr_huff__hufftrieacc_left(tacc),
        acr_huff__hufftrieacc_right(tacc),
        acr_huff__hufftrieacc_syms(tacc)
    )

# Encode raw bytes into RFC 7541 Appendix B Huffman bits using a single !strbuf (self-tail-recursive for O(1)
# Wasm32 stack; drains bytes before each codeword so nbits stays strictly in 0..7 and nb1 <= 37 << 60).
# local
# !unique: sb: !strbuf
def acr_huff__huff_encode_loop(s: str, i: int, n: int, codes: list[int], lens: list[int], acc: int, nbits: int, sb: Strbuf) -> str:
    if (nbits >= 8):
        rem = al_wrap((nbits - 8))
        oct = ((acc >> (rem & 63)) & 255)
        acc1 = (0 if al_num_eq(rem, 0) else (acc & al_wrap((al_wrap((1 << (rem & 63))) - 1))))
        return acr_huff__huff_encode_loop(s, i, n, codes, lens, acc1, rem, strbuf_push_byte_bang(sb, oct))
    elif (i >= n):
        if al_num_eq(nbits, 0):
            return strbuf_to_str(sb)
        else:
            pad = al_wrap((8 - nbits))
            oct = (al_wrap((acc << (pad & 63))) | al_wrap((al_wrap((1 << (pad & 63))) - 1)))
            return strbuf_to_str(strbuf_push_byte_bang(sb, (oct & 255)))
    else:
        b = al_at(s, i)
        bl = al_at(lens, b)
        if ((bl < 1) or (bl > 30)):
            return ""
        else:
            acc1 = (al_wrap((acc << (bl & 63))) | al_vec_ref(codes, b))
            nb1 = al_wrap((nbits + bl))
            return acr_huff__huff_encode_loop(s, al_wrap((i + 1)), n, codes, lens, acc1, nb1, sb)

# Encode s using a caller-supplied prebuilt Huffman table (fails closed to "" on malformed table).
def acr_huff__acr_huff_encode_with(ht: AcrHuff__HuffTable, s: str) -> str:
    codes = acr_huff__hufftable_codes(ht)
    lens = acr_huff__hufftable_lens(ht)
    if ((al_len(codes) < 256) or (al_len(lens) < 256)):
        return ""
    else:
        return acr_huff__huff_encode_loop(s, 0, al_len(s), codes, lens, 0, 0, strbuf_new(al_len(s)))

# Encode s using RFC 7541 Appendix B Huffman coding.
def acr_huff__acr_huff_encode(s: str) -> str:
    return acr_huff__acr_huff_encode_with(acr_huff__acr_huff_build_table(), s)

# Decode bits from s[start..end) into a single !strbuf while enforcing limit before each byte.
# local
# !unique: sb: !strbuf
def acr_huff__huff_decode_loop(s: str, i: int, end: int, oct: int, bit_idx: int, node: int, bits_in_sym: int, all_ones: bool, left: list[int], right: list[int], syms: list[int], tlen: int, sb: Strbuf, count: int, limit: int) -> res.Result[str, str]:
    if (bit_idx < 0):
        if (i >= end):
            if ((bits_in_sym <= 7) and (al_num_eq(bits_in_sym, 0) or al_truthy(all_ones))):
                return res.ok(strbuf_to_str(sb))
            else:
                return res.err("huff: invalid RFC 7541 padding")
        else:
            return acr_huff__huff_decode_loop(s, al_wrap((i + 1)), end, al_at(s, i), 7, node, bits_in_sym, all_ones, left, right, syms, tlen, sb, count, limit)
    else:
        b = ((oct >> (bit_idx & 63)) & 1)
        next = (al_vec_ref(left, node) if al_num_eq(b, 0) else al_vec_ref(right, node))
        bit1 = al_wrap((bit_idx - 1))
        if ((next < 0) or (next >= tlen)):
            return res.err("huff: invalid codeword")
        else:
            symbol = al_vec_ref(syms, next)
            if al_num_eq(symbol, 256):
                return res.err("huff: unexpected EOS symbol")
            elif (symbol < 0):
                return acr_huff__huff_decode_loop(s, i, end, oct, bit1, next, al_wrap((bits_in_sym + 1)), (al_bool(al_num_eq(b, 1)) if al_truthy(all_ones) else None), left, right, syms, tlen, sb, count, limit)
            elif (symbol > 255):
                return res.err("huff: invalid Huffman table")
            elif (count >= limit):
                return res.err("huff: decoded length exceeds budget")
            else:
                return acr_huff__huff_decode_loop(s, i, end, oct, bit1, 0, 0, True, left, right, syms, tlen, strbuf_push_byte_bang(sb, symbol), al_wrap((count + 1)), limit)

# Decode a slice s[start..end) using a prebuilt table, rejecting invalid slices, tables, padding, or output > limit.
def acr_huff__acr_huff_decode_range_with(ht: AcrHuff__HuffTable, s: str, start: int, end: int, limit: int) -> res.Result[str, str]:
    left = acr_huff__hufftable_left(ht)
    right = acr_huff__hufftable_right(ht)
    syms = acr_huff__hufftable_syms(ht)
    tlen = al_len(left)
    if ((start < 0) or (end < start) or (end > al_len(s))):
        return res.err("huff: invalid slice bounds")
    elif (limit < 0):
        return res.err("huff: negative limit")
    elif ((tlen <= 0) or (not al_num_eq(al_len(right), tlen)) or (not al_num_eq(al_len(syms), tlen))):
        return res.err("huff: invalid Huffman table")
    else:
        eff_lim = (67108864 if (limit > 67108864) else limit)
        raw_len = al_wrap((end - start))
        init_cap = (raw_len if (raw_len < eff_lim) else eff_lim)
        return acr_huff__huff_decode_loop(s, start, end, 0, -1, 0, 0, True, left, right, syms, tlen, strbuf_new(init_cap), 0, eff_lim)

# Decode a Huffman-encoded string with an explicit decoded-byte budget limit.
def acr_huff__acr_huff_decode_limit(s: str, limit: int) -> res.Result[str, str]:
    return acr_huff__acr_huff_decode_range_with(acr_huff__acr_huff_build_table(), s, 0, al_len(s), limit)

# Decode a Huffman-encoded string with the RFC 7541 worst-case 8/5x ceiling (<= 64 MiB).
def acr_huff__acr_huff_decode(s: str) -> str | None:
    n = al_len(s)
    max_out = al_wrap((al_wrap((al_wrap((n * 8)) + 4)) // 5))
    cap = (67108864 if (max_out > 67108864) else max_out)
    __xar_m = acr_huff__acr_huff_decode_limit(s, cap)
    if False:
        return v
    elif False:
        return None
    else:
        return None

