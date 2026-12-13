% [Alien pure view (erlang) | 107 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_a64_aead_leaf_ir/2, xa_a64_sha1_hw_ir/1]).

%% Emit `dst = SubWord(src)` for a 32-bit word: broadcast it to all four columns so ShiftRows is the identity, then
%% AESE against the zero key in v6 (clobbers v7).
% local
xa_a64ae_subword(Acc, Dst, Src) ->
    _Th1 = Acc,
    _Th2 = al_cons(['v-dup-gpr', s4, 7, Src], _Th1),
    _Th3 = al_cons(['v-aese', 7, 6], _Th2),
    al_cons(['v-umov-s', Dst, 7, 0], _Th3).

%% Store 32-bit words from registers `regs` to consecutive `[sp + off]` slots.
% local
xa_a64ae_store_words(Acc, Regs, Off) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> Acc;
        false -> xa_a64ae_store_words(al_cons(['str-w', al_car(Regs), 31, Off], Acc), al_cdr(Regs), (Off + 4))
    end.

%% Load 32-bit words from `[base + off]` into registers `regs`.
% local
xa_a64ae_load_words(Acc, Regs, Base, Off) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> Acc;
        false -> xa_a64ae_load_words(al_cons(['ldr-w', al_car(Regs), Base, Off], Acc), al_cdr(Regs), Base, (Off + 4))
    end.

%% Apply the FIPS 197 prefix chain `w[0] ^= t; w[i] ^= w[i-1]` over registers `regs`.
% local
xa_a64ae_chain(Acc, Prev, Regs) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> Acc;
        false ->
            xa_a64ae_chain(
                al_cons(['eor-r', al_car(Regs), al_car(Regs), Prev], Acc),
                al_car(Regs),
                al_cdr(Regs)
            )
    end.

%% Emit one expansion step: `t` = SubWord(`src`) (rotated with rcon when `rcon` > 0), chain over `regs`, store at
%% `[sp + off]` (uses x9, x10).
% local
xa_a64ae_exp_step(Acc, Src, Rcon, Regs, Off) ->
    A0 = xa_a64ae_subword(Acc, 9, Src),
    A1 = case (Rcon > 0) of
        true ->
            _Th1 = A0,
            _Th2 = al_cons(['ror-i32', 9, 9, 8], _Th1),
            _Th3 = al_cons([movz, 10, Rcon, 0], _Th2),
            al_cons(['eor-r', 9, 9, 10], _Th3);
        false -> A0
    end,
    xa_a64ae_store_words(xa_a64ae_chain(A1, 9, Regs), Regs, Off).

%% AES-128 schedule rounds from words x1..x4 into `[sp + off]`.
% local
xa_a64ae_exp128_loop(Acc, Rcons, Off) ->
    case (Rcons =:= nil orelse Rcons =:= []) of
        true -> Acc;
        false ->
            xa_a64ae_exp128_loop(
                xa_a64ae_exp_step(Acc, 4, al_car(Rcons), [1, 2, 3, 4], Off),
                al_cdr(Rcons),
                (Off + 16)
            )
    end.

%% AES-256 schedule rounds from words x1..x8: even keys from SubWord(RotWord(w7)) + rcon, odd keys from SubWord(w3).
% local
xa_a64ae_exp256_loop(Acc, Rcons, Off) ->
    A1 = xa_a64ae_exp_step(Acc, 8, al_car(Rcons), [1, 2, 3, 4], Off),
    case al_null(al_cdr(Rcons)) of
        true -> A1;
        false ->
            xa_a64ae_exp256_loop(
                xa_a64ae_exp_step(A1, 4, 0, [5, 6, 7, 8], (Off + 16)),
                al_cdr(Rcons),
                (Off + 32)
            )
    end.

%% Load round keys rk[i..nr] from `[sp + 16 * i]` into v(16 + i).
% local
xa_a64ae_load_keys(Acc, I, Nr) ->
    case (I > Nr) of
        true -> Acc;
        false -> xa_a64ae_load_keys(al_cons(['ldr-q', (16 + I), 31, (16 * I)], Acc), (I + 1), Nr)
    end.

%% Expand the AES key at `[x11]` (`nr` = 10: 16 bytes, 14: 32 bytes) into `[sp + 0..]` and v16..v(16 + nr).
%% Clobbers x1..x10, v6 and v7.
% local
xa_a64ae_expand(Acc, Nr) ->
    A0 = al_cons(['v-movi0', 6], Acc),
    xa_a64ae_load_keys(
        case (Nr == 14) of
            true ->
                xa_a64ae_exp256_loop(
                    xa_a64ae_store_words(
                        xa_a64ae_load_words(A0, [1, 2, 3, 4, 5, 6, 7, 8], 11, 0),
                        [1, 2, 3, 4, 5, 6, 7, 8],
                        0
                    ),
                    [1, 2, 4, 8, 16, 32, 64],
                    32
                );
            false ->
                xa_a64ae_exp128_loop(
                    xa_a64ae_store_words(xa_a64ae_load_words(A0, [1, 2, 3, 4], 11, 0), [1, 2, 3, 4], 0),
                    [1, 2, 4, 8, 16, 32, 64, 128, 27, 54],
                    16
                )
        end,
        0,
        Nr
    ).

%% Apply AES rounds r..nr to block register `b` (AESE + AESMC pairs, final AESE + EOR with rk[nr]).
% local
xa_a64ae_enc1_loop(Acc, B, R, Nr) ->
    case (R == (Nr - 1)) of
        true -> [['v-eor', B, B, (16 + Nr)] | al_cons(['v-aese', B, (16 + R)], Acc)];
        false -> xa_a64ae_enc1_loop([['v-aesmc', B, B] | al_cons(['v-aese', B, (16 + R)], Acc)], B, (R + 1), Nr)
    end.

%% Encrypt block register `b` in place with `nr` rounds.
% local
xa_a64ae_enc1(Acc, B, Nr) ->
    xa_a64ae_enc1_loop(Acc, B, 0, Nr).

%% Emit one round across v0..v3, keeping each AESE/AESMC pair adjacent except in the final round.
% local
xa_a64ae_round4(Acc, R, Nr, B) ->
    case (B == 4) of
        true -> Acc;
        false ->
            xa_a64ae_round4(
                [case (R == (Nr - 1)) of
                    true -> ['v-eor', B, B, (16 + Nr)];
                    false -> ['v-aesmc', B, B]
                end | al_cons(['v-aese', B, (16 + R)], Acc)],
                R,
                Nr,
                (B + 1)
            )
    end.

%% Emit rounds in [r, end) of the four independent counter blocks.
% local
xa_a64ae_enc4(Acc, R, End, Nr) ->
    case (R == End) of
        true -> Acc;
        false -> xa_a64ae_enc4(xa_a64ae_round4(Acc, R, Nr, 0), (R + 1), End, Nr)
    end.

%% Emit one carry-less product, initializing or XORing into its accumulator. v31 is the temporary for accumulation.
% local
xa_a64ae_product(Acc, Op, Dst, A, H, First) ->
    case al_truthy(First) of
        true -> al_cons([Op, Dst, A, H], Acc);
        false ->
            _Th1 = Acc,
            _Th2 = al_cons([Op, 31, A, H], _Th1),
            al_cons(['v-eor', Dst, Dst, 31], _Th2)
    end.

%% Accumulate a Karatsuba product in v4/v5/v6. The cross term is reconstructed once after all products are summed.
%% Clobbers `a` and v31; PMULL reduces four half-products to three using (a.lo ^ a.hi) * (h.lo ^ h.hi).
% local
xa_a64ae_mul(Acc, A, H, First) ->
    A0 = xa_a64ae_product(Acc, 'v-pmull', 4, A, H, First),
    A1 = xa_a64ae_product(A0, 'v-pmull2', 5, A, H, First),
    xa_a64ae_product(
        begin
            _Th1 = A1,
            _Th2 = al_cons(['v-ext', 31, A, A, 8], _Th1),
            _Th3 = al_cons(['v-eor', A, A, 31], _Th2),
            _Th4 = al_cons(['v-ext', 31, H, H, 8], _Th3),
            al_cons(['v-eor', 31, 31, H], _Th4)
        end,
        'v-pmull',
        6,
        A,
        31,
        First
    ).

%% Recover the middle term and fold word 3 then word 2 by 0x87 (v15) to reduce to 128 bits.
% local
xa_a64ae_reduce(Acc, Out) ->
    _Th1 = Acc,
    _Th2 = al_cons(['v-eor', 6, 6, 4], _Th1),
    _Th3 = al_cons(['v-eor', 6, 6, 5], _Th2),
    _Th4 = al_cons(['v-ext', 7, 4, 5, 8], _Th3),
    _Th5 = al_cons(['v-eor', 6, 6, 7], _Th4),
    _Th6 = al_cons(['v-pmull2', 7, 5, 15], _Th5),
    _Th7 = al_cons(['v-eor', 6, 6, 7], _Th6),
    _Th8 = al_cons(['v-pmull2', 7, 6, 15], _Th7),
    _Th9 = al_cons(['v-zip1-d', Out, 4, 6], _Th8),
    al_cons(['v-eor', Out, Out, 7], _Th9).

%% GHASH one raw block in v0 into X (v8): X = (X ^ rbit(v0)) * H.
% local
xa_a64ae_hash1(Acc) ->
    xa_a64ae_reduce(
        xa_a64ae_mul(
            begin
                _Th1 = Acc,
                _Th2 = al_cons(['v-rbit', 0, 0], _Th1),
                al_cons(['v-eor', 0, 0, 8], _Th2)
            end,
            0,
            11,
            true
        ),
        8
    ).

%% GHASH four blocks at [ptr]: (X ^ C0) * H^4 ^ C1 * H^3 ^ C2 * H^2 ^ C3 * H, followed by one reduction.
%% In the stitched seal loop, emit an AES round before each product and before the reduction of the previous batch.
% local
xa_a64ae_hash4(Acc, Ptr, I, Nr) ->
    A0 = case (Nr > 0) of
        true -> xa_a64ae_round4(Acc, I, Nr, 0);
        false -> Acc
    end,
    case (I == 4) of
        true -> xa_a64ae_reduce(A0, 8);
        false ->
            A1 = begin
                _Th1 = A0,
                _Th2 = al_cons(['ldr-q', 7, Ptr, (16 * I)], _Th1),
                al_cons(['v-rbit', 7, 7], _Th2)
            end,
            A2 = case (I == 0) of
                true -> al_cons(['v-eor', 7, 7, 8], A1);
                false -> A1
            end,
            xa_a64ae_hash4(xa_a64ae_mul(A2, 7, (14 - I), (I == 0)), Ptr, (I + 1), Nr)
    end.

%% Copy `cnt` (1..15) bytes from `[src]` into the zeroed `[sp + 240]` block and load it into v0. The up-counting
%% frame index x16 = 240 + i < 240 + cnt bounds every stack store to the block (clobbers `src`, `cnt`, x16, x17).
% local
xa_a64ae_partial(Acc, Lbl, Src, Cnt) ->
    _Th1 = Acc,
    _Th2 = al_cons(['str-x', 31, 31, 240], _Th1),
    _Th3 = al_cons(['str-x', 31, 31, 248], _Th2),
    _Th4 = al_cons([movz, 16, 240, 0], _Th3),
    _Th5 = al_cons(['sub-i', Src, Src, 240], _Th4),
    _Th6 = al_cons(['add-i', Cnt, Cnt, 240], _Th5),
    _Th7 = al_cons([lbl, Lbl], _Th6),
    _Th8 = al_cons(['ldr-rb', 17, Src, 16, 0], _Th7),
    _Th9 = al_cons(['str-rb', 17, 31, 16, 0], _Th8),
    _Th10 = al_cons(['add-i', 16, 16, 1], _Th9),
    _Th11 = al_cons(['cmp-r', 16, Cnt], _Th10),
    _Th12 = al_cons([bcond, "lo", Lbl], _Th11),
    al_cons(['ldr-q', 0, 31, 240], _Th12).

%% GHASH `len` bytes at `[ptr]` (4-block aggregated, then 1-block, then zero-padded partial) into X; label prefix
%% `p` must be unique per call site. Clobbers `ptr` and `len` (the partial-block copy leaves them biased, not at
%% the buffer end), so callers reload them before reuse.
% local
xa_a64ae_hash_buf(Acc, P, Ptr, Len) ->
    A0 = begin
        _Th1 = Acc,
        _Th2 = al_cons([lbl, (P ++ "4")], _Th1),
        _Th3 = al_cons(['cmp-i', Len, 64], _Th2),
        al_cons([bcond, "lo", (P ++ "1")], _Th3)
    end,
    A1 = begin
        _Th1_1 = xa_a64ae_hash4(A0, Ptr, 0, 0),
        _Th2_1 = al_cons(['add-i', Ptr, Ptr, 64], _Th1_1),
        _Th3_1 = al_cons(['sub-i', Len, Len, 64], _Th2_1),
        _Th4 = al_cons([b, (P ++ "4")], _Th3_1),
        _Th5 = al_cons([lbl, (P ++ "1")], _Th4),
        _Th6 = al_cons(['cmp-i', Len, 16], _Th5),
        _Th7 = al_cons([bcond, "lo", (P ++ "r")], _Th6),
        _Th8 = al_cons(['ldr-q', 0, Ptr, 0], _Th7),
        _Th9 = al_cons(['add-i', Ptr, Ptr, 16], _Th8),
        al_cons(['sub-i', Len, Len, 16], _Th9)
    end,
    A2 = begin
        _Th1_2 = xa_a64ae_hash1(A1),
        _Th2_2 = al_cons([b, (P ++ "1")], _Th1_2),
        _Th3_2 = al_cons([lbl, (P ++ "r")], _Th2_2),
        al_cons([cbz, Len, (P ++ "d")], _Th3_2)
    end,
    al_cons([lbl, (P ++ "d")], xa_a64ae_hash1(xa_a64ae_partial(A2, (P ++ "c"), Ptr, Len))).

%% Advance the CTR state and write the next big-endian counter block into `b`.
% local
xa_a64ae_ctr_next(Acc, B) ->
    _Th1 = Acc,
    _Th2 = al_cons(['v-add', s4, 9, 9, 10], _Th1),
    al_cons(['v-rev32', B, 9], _Th2).

%% Load round keys rk[i..nr] from `[base + off + 16*i]` into v(16 + i).
% local
xa_a64ae_load_keys_base(Acc, Base, Off, I, Nr) ->
    case (I > Nr) of
        true -> Acc;
        false ->
            xa_a64ae_load_keys_base(
                al_cons(['ldr-q', (16 + I), Base, (Off + (16 * I))], Acc),
                Base,
                Off,
                (I + 1),
                Nr
            )
    end.

%% Store round keys v(16 + i)..v(16 + nr) into `[base + off + 16*i]`.
% local
xa_a64ae_store_keys_base(Acc, Base, Off, I, Nr) ->
    case (I > Nr) of
        true -> Acc;
        false ->
            xa_a64ae_store_keys_base(
                al_cons(['str-q', (16 + I), Base, (Off + (16 * I))], Acc),
                Base,
                Off,
                (I + 1),
                Nr
            )
    end.

%% Emit the leaf prologue: frame, d8..d15 saves, ctx in x15.
%% Supports expanded schedule cache via ctx[88]=cep, ctx[96]=cmode (2=HIT: load rk[0..nr] & H^1..H^4 from cep;
%% 1=FILL: expand rk[0..nr] & H^1..H^4 and save into [cep+64] / [cep+304]; 0=uncached).
% local
xa_a64ae_gcm_prologue(Acc, Nr, P) ->
    A0 = begin
        _Th1 = Acc,
        _Th2 = al_cons(['sub-i', 31, 31, 352], _Th1),
        _Th3 = al_cons(['stp-d-off', 8, 9, 31, 36], _Th2),
        _Th4 = al_cons(['stp-d-off', 10, 11, 31, 38], _Th3),
        _Th5 = al_cons(['stp-d-off', 12, 13, 31, 40], _Th4),
        _Th6 = al_cons(['stp-d-off', 14, 15, 31, 42], _Th5),
        _Th7 = al_cons(['mov-rr', 15, 0], _Th6),
        _Th8 = al_cons([movz, 9, 135, 0], _Th7),
        _Th9 = al_cons(['v-dup-gpr', d2, 15, 9], _Th8),
        _Th10 = al_cons(['ldr-x', 11, 15, 88], _Th9),
        _Th11 = al_cons(['ldr-x', 12, 15, 96], _Th10),
        _Th12 = al_cons(['cmp-i', 12, 2], _Th11),
        al_cons([bcond, "ne", (P ++ "_kexp")], _Th12)
    end,
    A1 = begin
        _Th1_1 = xa_a64ae_load_keys_base(A0, 11, 64, 0, Nr),
        _Th2_1 = al_cons(['ldr-q', 11, 11, 304], _Th1_1),
        _Th3_1 = al_cons(['ldr-q', 12, 11, 320], _Th2_1),
        _Th4_1 = al_cons(['ldr-q', 13, 11, 336], _Th3_1),
        _Th5_1 = al_cons(['ldr-q', 14, 11, 352], _Th4_1),
        _Th6_1 = al_cons([b, (P ++ "_kdone")], _Th5_1),
        _Th7_1 = al_cons([lbl, (P ++ "_kexp")], _Th6_1),
        al_cons(['ldr-x', 11, 15, 0], _Th7_1)
    end,
    A2 = begin
        _Th1_2 = xa_a64ae_enc1(al_cons(['v-movi0', 0], xa_a64ae_expand(A1, Nr)), 0, Nr),
        _Th2_2 = al_cons(['v-rbit', 11, 0], _Th1_2),
        al_cons(['v-mov', 0, 11], _Th2_2)
    end,
    A3 = xa_a64ae_reduce(xa_a64ae_mul(A2, 0, 11, true), 12),
    A4 = xa_a64ae_reduce(xa_a64ae_mul(al_cons(['v-mov', 0, 12], A3), 0, 11, true), 13),
    A5 = begin
        _Th1_3 = xa_a64ae_reduce(xa_a64ae_mul(al_cons(['v-mov', 0, 13], A4), 0, 11, true), 14),
        _Th2_3 = al_cons(['ldr-x', 11, 15, 88], _Th1_3),
        _Th3_2 = al_cons(['ldr-x', 12, 15, 96], _Th2_3),
        _Th4_2 = al_cons(['cmp-i', 12, 1], _Th3_2),
        al_cons([bcond, "ne", (P ++ "_kdone")], _Th4_2)
    end,
    A6 = begin
        _Th1_4 = xa_a64ae_store_keys_base(A5, 11, 64, 0, Nr),
        _Th2_4 = al_cons(['str-q', 11, 11, 304], _Th1_4),
        _Th3_3 = al_cons(['str-q', 12, 11, 320], _Th2_4),
        _Th4_3 = al_cons(['str-q', 13, 11, 336], _Th3_3),
        _Th5_2 = al_cons(['str-q', 14, 11, 352], _Th4_3),
        al_cons([lbl, (P ++ "_kdone")], _Th5_2)
    end,
    A6.

%% Compute J0 in big-endian byte order into v9 (12-byte fast path or SP 800-38D §7.1 GHASH over arbitrary IV).
%% Keeps x15 = ctx and v11..v15 intact; uses [sp + 240..255] scratch.
% local
xa_a64ae_gcm_j0(Acc, P) ->
    A0 = begin
        _Th1 = Acc,
        _Th2 = al_cons(['ldr-x', 2, 15, 8], _Th1),
        _Th3 = al_cons(['ldr-x', 3, 15, 80], _Th2),
        _Th4 = al_cons(['cmp-i', 3, 12], _Th3),
        _Th5 = al_cons([bcond, "ne", (P ++ "_j0_iv")], _Th4),
        _Th6 = al_cons(['ldr-x', 10, 2, 0], _Th5),
        _Th7 = al_cons(['ldr-w', 11, 2, 8], _Th6),
        _Th8 = al_cons(['str-x', 10, 31, 240], _Th7),
        _Th9 = al_cons(['str-w', 11, 31, 248], _Th8),
        _Th10 = al_cons([movz, 12, 256, 1], _Th9),
        _Th11 = al_cons(['str-w', 12, 31, 252], _Th10),
        _Th12 = al_cons(['ldr-q', 9, 31, 240], _Th11),
        _Th13 = al_cons([b, (P ++ "_j0_done")], _Th12),
        _Th14 = al_cons([lbl, (P ++ "_j0_iv")], _Th13),
        al_cons(['v-movi0', 8], _Th14)
    end,
    A1 = begin
        _Th1_1 = xa_a64ae_hash_buf(A0, (P ++ "_iv"), 2, 3),
        _Th2_1 = al_cons(['str-x', 31, 31, 240], _Th1_1),
        _Th3_1 = al_cons(['ldr-x', 14, 15, 80], _Th2_1),
        _Th4_1 = al_cons([ubfm, 14, 14, 61, 60], _Th3_1),
        _Th5_1 = al_cons([rev, 14, 14], _Th4_1),
        _Th6_1 = al_cons(['str-x', 14, 31, 248], _Th5_1),
        al_cons(['ldr-q', 0, 31, 240], _Th6_1)
    end,
    _Th1_2 = xa_a64ae_hash1(A1),
    _Th2_2 = al_cons(['v-rbit', 9, 8], _Th1_2),
    al_cons([lbl, (P ++ "_j0_done")], _Th2_2).

%% Emit GCM setup: J0, E(K, J0) at `[sp + 256]`, CTR state, increment, zero X, ctx fields in x3..x9.
%% Round keys v16..v(16+nr), H^1..H^4 (v11..v14), and G (v15) are already populated by xa-a64ae-gcm-prologue.
% local
xa_a64ae_gcm_setup(Acc, Nr, P) ->
    A4 = al_cons(['v-mov', 0, 9], xa_a64ae_gcm_j0(Acc, P)),
    _Th1 = xa_a64ae_enc1(A4, 0, Nr),
    _Th2 = al_cons(['str-q', 0, 31, 256], _Th1),
    _Th3 = al_cons(['v-rev32', 9, 9], _Th2),
    _Th4 = al_cons(['v-movi0', 10], _Th3),
    _Th5 = al_cons([movz, 12, 1, 0], _Th4),
    _Th6 = al_cons(['v-ins-s', 10, 12, 3], _Th5),
    _Th7 = al_cons(['v-movi0', 8], _Th6),
    _Th8 = al_cons(['ldr-x', 3, 15, 16], _Th7),
    _Th9 = al_cons(['ldr-x', 4, 15, 24], _Th8),
    _Th10 = al_cons(['ldr-x', 5, 15, 32], _Th9),
    _Th11 = al_cons(['ldr-x', 6, 15, 40], _Th10),
    _Th12 = al_cons(['ldr-x', 7, 15, 48], _Th11),
    _Th13 = al_cons(['ldr-x', 8, 15, 56], _Th12),
    al_cons(['ldr-x', 9, 15, 64], _Th13).

%% Emit the next batch of CTR blocks in v0..v3, then load all input before storing any output.
% local
xa_a64ae_ctr4_blocks(Acc, B) ->
    case (B == 4) of
        true -> Acc;
        false -> xa_a64ae_ctr4_blocks(xa_a64ae_ctr_next(Acc, B), (B + 1))
    end.

%% XOR the four input blocks against the just-encrypted counters and store the resulting batch.
% local
xa_a64ae_ctr4_store(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons(['ldr-q', 4, 10, 0], _Th1),
    _Th3 = al_cons(['ldr-q', 5, 10, 16], _Th2),
    _Th4 = al_cons(['ldr-q', 6, 10, 32], _Th3),
    _Th5 = al_cons(['ldr-q', 7, 10, 48], _Th4),
    _Th6 = al_cons(['v-eor', 0, 0, 4], _Th5),
    _Th7 = al_cons(['v-eor', 1, 1, 5], _Th6),
    _Th8 = al_cons(['v-eor', 2, 2, 6], _Th7),
    _Th9 = al_cons(['v-eor', 3, 3, 7], _Th8),
    _Th10 = al_cons(['str-q', 0, 12, 0], _Th9),
    _Th11 = al_cons(['str-q', 1, 12, 16], _Th10),
    _Th12 = al_cons(['str-q', 2, 12, 32], _Th11),
    al_cons(['str-q', 3, 12, 48], _Th12).

%% Pipeline AES for the next batch with GHASH of the preceding batch (seal only). x13 is the pending output
%% pointer, or zero for the first batch and for every open batch, since open authenticates before this loop.
% local
xa_a64ae_gcm_ctr4(Acc, Nr, P) ->
    A0 = begin
        _Th1 = Acc,
        _Th2 = al_cons([lbl, (P ++ "_ctr")], _Th1),
        _Th3 = al_cons(['mov-rr', 10, 5], _Th2),
        _Th4 = al_cons(['mov-rr', 11, 6], _Th3),
        _Th5 = al_cons(['mov-rr', 12, 7], _Th4),
        _Th6 = al_cons([movz, 13, 0, 0], _Th5),
        _Th7 = al_cons([lbl, (P ++ "_b4")], _Th6),
        _Th8 = al_cons(['cmp-i', 11, 64], _Th7),
        al_cons([bcond, "lo", (P ++ "_drain")], _Th8)
    end,
    A1 = al_cons([cbnz, 13, (P ++ "_stitched")], xa_a64ae_ctr4_blocks(A0, 0)),
    A2 = begin
        _Th1_1 = xa_a64ae_enc4(A1, 0, 5, Nr),
        _Th2_1 = al_cons([b, (P ++ "_aes_rest")], _Th1_1),
        al_cons([lbl, (P ++ "_stitched")], _Th2_1)
    end,
    A3 = al_cons([lbl, (P ++ "_aes_rest")], xa_a64ae_hash4(A2, 13, 0, Nr)),
    A4 = begin
        _Th1_2 = xa_a64ae_ctr4_store(xa_a64ae_enc4(A3, 5, Nr, Nr)),
        _Th2_2 = al_cons([cbnz, 9, (P ++ "_next4")], _Th1_2),
        _Th3_1 = al_cons(['mov-rr', 13, 12], _Th2_2),
        _Th4_1 = al_cons([lbl, (P ++ "_next4")], _Th3_1),
        _Th5_1 = al_cons(['add-i', 10, 10, 64], _Th4_1),
        _Th6_1 = al_cons(['add-i', 12, 12, 64], _Th5_1),
        _Th7_1 = al_cons(['sub-i', 11, 11, 64], _Th6_1),
        _Th8_1 = al_cons([b, (P ++ "_b4")], _Th7_1),
        _Th9 = al_cons([lbl, (P ++ "_drain")], _Th8_1),
        al_cons([cbz, 13, (P ++ "_b1")], _Th9)
    end,
    xa_a64ae_hash4(A4, 13, 0, 0).

%% Hash any remaining complete ciphertext blocks on seal; on open only XOR the keystream.
% local
xa_a64ae_gcm_ctr_bulk(Acc, Nr, P) ->
    A3 = begin
        _Th1 = xa_a64ae_gcm_ctr4(Acc, Nr, P),
        _Th2 = al_cons([lbl, (P ++ "_b1")], _Th1),
        _Th3 = al_cons(['cmp-i', 11, 16], _Th2),
        al_cons([bcond, "lo", (P ++ "_rem")], _Th3)
    end,
    A4 = begin
        _Th1_1 = xa_a64ae_enc1(xa_a64ae_ctr_next(A3, 0), 0, Nr),
        _Th2_1 = al_cons(['ldr-q', 4, 10, 0], _Th1_1),
        _Th3_1 = al_cons(['v-eor', 0, 0, 4], _Th2_1),
        _Th4 = al_cons(['str-q', 0, 12, 0], _Th3_1),
        _Th5 = al_cons(['add-i', 10, 10, 16], _Th4),
        _Th6 = al_cons(['add-i', 12, 12, 16], _Th5),
        _Th7 = al_cons(['sub-i', 11, 11, 16], _Th6),
        al_cons([cbnz, 9, (P ++ "_b1")], _Th7)
    end,
    al_cons([b, (P ++ "_b1")], xa_a64ae_hash1(A4)).

%% Emit the 0..15 byte CTR tail plus optional zero-copy 1-byte TLS 1.3 trailer (`ctx[104] = 256 | ict`, seal only).
%% Keystream lives at `[sp + 240]` and zero-padded ciphertext copy at `[sp + 272]`. Up-counting index
%% x16 = 240 + i (x17 = x16 + 32) keeps every stack access strictly inside `[sp + 240..287]`.
% local
xa_a64ae_gcm_ctr_tail(Acc, Nr, P) ->
    A0 = begin
        _Th1 = Acc,
        _Th2 = al_cons([lbl, (P ++ "_rem")], _Th1),
        _Th3 = al_cons([cbnz, 11, (P ++ "_hasrem")], _Th2),
        _Th4 = al_cons([cbnz, 9, (P ++ "_pdone")], _Th3),
        _Th5 = al_cons(['ldr-x', 13, 15, 104], _Th4),
        _Th6 = al_cons([cbz, 13, (P ++ "_pdone")], _Th5),
        al_cons([lbl, (P ++ "_hasrem")], _Th6)
    end,
    A1 = begin
        _Th1_1 = xa_a64ae_enc1(xa_a64ae_ctr_next(A0, 0), 0, Nr),
        _Th2_1 = al_cons(['str-q', 0, 31, 240], _Th1_1),
        _Th3_1 = al_cons(['str-x', 31, 31, 272], _Th2_1),
        _Th4_1 = al_cons(['str-x', 31, 31, 280], _Th3_1),
        _Th5_1 = al_cons([movz, 16, 240, 0], _Th4_1),
        _Th6_1 = al_cons(['sub-i', 10, 10, 240], _Th5_1),
        _Th7 = al_cons(['sub-i', 12, 12, 240], _Th6_1),
        _Th8 = al_cons(['add-i', 11, 11, 240], _Th7),
        _Th9 = al_cons(['cmp-r', 16, 11], _Th8),
        _Th10 = al_cons([bcond, "hs", (P ++ "_rtrl")], _Th9),
        _Th11 = al_cons([lbl, (P ++ "_rlp")], _Th10),
        _Th12 = al_cons(['ldr-rb', 13, 10, 16, 0], _Th11),
        _Th13 = al_cons(['ldr-rb', 14, 31, 16, 0], _Th12),
        _Th14 = al_cons(['eor-r', 13, 13, 14], _Th13),
        _Th15 = al_cons(['str-rb', 13, 12, 16, 0], _Th14),
        _Th16 = al_cons(['add-i', 17, 16, 32], _Th15),
        _Th17 = al_cons(['str-rb', 13, 31, 17, 0], _Th16),
        _Th18 = al_cons(['add-i', 16, 16, 1], _Th17),
        _Th19 = al_cons(['cmp-r', 16, 11], _Th18),
        _Th20 = al_cons([bcond, "lo", (P ++ "_rlp")], _Th19),
        _Th21 = al_cons([lbl, (P ++ "_rtrl")], _Th20),
        _Th22 = al_cons([cbnz, 9, (P ++ "_ok")], _Th21),
        _Th23 = al_cons(['ldr-x', 13, 15, 104], _Th22),
        _Th24 = al_cons([cbz, 13, (P ++ "_rhash")], _Th23),
        _Th25 = al_cons([ubfm, 13, 13, 0, 7], _Th24),
        _Th26 = al_cons(['ldr-rb', 14, 31, 16, 0], _Th25),
        _Th27 = al_cons(['eor-r', 13, 13, 14], _Th26),
        _Th28 = al_cons(['str-rb', 13, 12, 16, 0], _Th27),
        _Th29 = al_cons(['add-i', 17, 16, 32], _Th28),
        _Th30 = al_cons(['str-rb', 13, 31, 17, 0], _Th29),
        _Th31 = al_cons([lbl, (P ++ "_rhash")], _Th30),
        al_cons(['ldr-q', 0, 31, 272], _Th31)
    end,
    _Th1_2 = xa_a64ae_hash1(A1),
    _Th2_2 = al_cons([lbl, (P ++ "_pdone")], _Th1_2),
    al_cons([cbnz, 9, (P ++ "_ok")], _Th2_2).

%% Emit tag computation, seal store / open constant-time compare, and the common epilogue. Erase all 32 vector
%% registers before restoring only the AAPCS64-preserved D halves, then erase the entire frame.
% local
xa_a64ae_gcm_final(Acc, P) ->
    A0 = begin
        _Th1 = Acc,
        _Th2 = al_cons([lbl, (P ++ "_len")], _Th1),
        _Th3 = al_cons(['ldr-x', 13, 15, 24], _Th2),
        _Th4 = al_cons(['ldr-x', 14, 15, 40], _Th3),
        _Th5 = al_cons([cbnz, 9, (P ++ "_len_nt")], _Th4),
        _Th6 = al_cons(['ldr-x', 16, 15, 104], _Th5),
        _Th7 = al_cons([cbz, 16, (P ++ "_len_nt")], _Th6),
        _Th8 = al_cons(['add-i', 14, 14, 1], _Th7),
        _Th9 = al_cons([lbl, (P ++ "_len_nt")], _Th8),
        _Th10 = al_cons([ubfm, 13, 13, 61, 60], _Th9),
        _Th11 = al_cons([ubfm, 14, 14, 61, 60], _Th10),
        _Th12 = al_cons([rev, 13, 13], _Th11),
        _Th13 = al_cons([rev, 14, 14], _Th12),
        _Th14 = al_cons(['str-x', 13, 31, 240], _Th13),
        _Th15 = al_cons(['str-x', 14, 31, 248], _Th14),
        al_cons(['ldr-q', 0, 31, 240], _Th15)
    end,
    _Th1_1 = xa_a64ae_hash1(A0),
    _Th2_1 = al_cons(['v-rbit', 0, 8], _Th1_1),
    _Th3_1 = al_cons(['ldr-q', 1, 31, 256], _Th2_1),
    _Th4_1 = al_cons(['v-eor', 0, 0, 1], _Th3_1),
    _Th5_1 = al_cons([cbz, 9, (P ++ "_st")], _Th4_1),
    _Th6_1 = al_cons(['ldr-q', 1, 8, 0], _Th5_1),
    _Th7_1 = al_cons(['v-eor', 0, 0, 1], _Th6_1),
    _Th8_1 = al_cons(['v-umov-d', 13, 0, 0], _Th7_1),
    _Th9_1 = al_cons(['v-umov-d', 14, 0, 1], _Th8_1),
    _Th10_1 = al_cons(['orr-r', 13, 13, 14], _Th9_1),
    _Th11_1 = al_cons([cbz, 13, (P ++ "_ctr")], _Th10_1),
    _Th12_1 = al_cons([movz, 0, 0, 0], _Th11_1),
    _Th13_1 = al_cons([b, (P ++ "_ret")], _Th12_1),
    _Th14_1 = al_cons([lbl, (P ++ "_st")], _Th13_1),
    _Th15_1 = al_cons(['str-q', 0, 8, 0], _Th14_1),
    _Th16 = al_cons([lbl, (P ++ "_ok")], _Th15_1),
    _Th17 = al_cons([movz, 0, 1, 0], _Th16),
    _Th18 = al_cons([lbl, (P ++ "_ret")], _Th17),
    _Th19 = xa_a64ae_wipe_all_vregs(_Th18),
    _Th20 = al_cons(['ldp-d-off', 8, 9, 31, 36], _Th19),
    _Th21 = al_cons(['ldp-d-off', 10, 11, 31, 38], _Th20),
    _Th22 = al_cons(['ldp-d-off', 12, 13, 31, 40], _Th21),
    _Th23 = al_cons(['ldp-d-off', 14, 15, 31, 42], _Th22),
    _Th24 = xa_a64ae_wipe_gcm_frame(_Th23),
    _Th25 = al_cons([movz, 1, 0, 0], _Th24),
    _Th26 = al_cons([movz, 13, 0, 0], _Th25),
    _Th27 = al_cons([movz, 14, 0, 0], _Th26),
    _Th28 = al_cons([movz, 17, 0, 0], _Th27),
    _Th29 = al_cons(['add-i', 31, 31, 352], _Th28),
    _Th30 = al_cons(['str-x', 31, 28, 224], _Th29),
    al_cons([ret], _Th30).

%% Emit a complete AES-GCM leaf at label `lbl` for `nr` rounds with local label prefix `p`.
%% Flow: AAD hash; open hashes the ciphertext, verifies, then runs CTR; seal runs CTR + hash, then the tag.
% local
xa_a64ae_gcm_ir(Lbl, Nr, P) ->
    A0 = xa_a64ae_gcm_setup(xa_a64ae_gcm_prologue([[lbl, Lbl]], Nr, P), Nr, P),
    A1 = al_cons([cbz, 9, (P ++ "_ctr")], xa_a64ae_hash_buf(A0, (P ++ "_aad"), 3, 4)),
    A2 = begin
        _Th1 = A1,
        _Th2 = al_cons(['mov-rr', 10, 5], _Th1),
        al_cons(['mov-rr', 11, 6], _Th2)
    end,
    A3 = al_cons([b, (P ++ "_len")], xa_a64ae_hash_buf(A2, (P ++ "_auth"), 10, 11)),
    A4 = xa_a64ae_gcm_ctr_tail(xa_a64ae_gcm_ctr_bulk(A3, Nr, P), Nr, P),
    lists:reverse(xa_a64ae_gcm_final(A4, P)).

%% Zero v0..v7 and v16..v31, then store v0 over the frame `[sp + 0, n)` (round keys and scratch blocks), so no key
%% schedule, keystream or GHASH state survives a leaf's return.
% local
xa_a64ae_wipe_tail(N, Acc) ->
    xa_a64ae_wipe_frame(
        xa_a64ae_zero_vregs(
            Acc,
            [0, 1, 2, 3, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31]
        ),
        0,
        N
    ).

%% Wipe all vector registers, before restoring the eight callee-saved D halves.
% local
xa_a64ae_wipe_all_vregs(Acc) ->
    xa_a64ae_zero_vregs(
        Acc,
        [
            0,
            1,
            2,
            3,
            4,
            5,
            6,
            7,
            8,
            9,
            10,
            11,
            12,
            13,
            14,
            15,
            16,
            17,
            18,
            19,
            20,
            21,
            22,
            23,
            24,
            25,
            26,
            27,
            28,
            29,
            30,
            31
        ]
    ).

%% Erase the entire GCM frame, including the now-restored saved D register pairs.
% local
xa_a64ae_wipe_gcm_frame(Acc) ->
    xa_a64ae_wipe_frame(Acc, 0, 352).

%% Emit zero stores of v0 over `[sp + off, n)` in 16-byte steps.
% local
xa_a64ae_wipe_frame(Acc, Off, N) ->
    case (Off >= N) of
        true -> Acc;
        false -> xa_a64ae_wipe_frame(al_cons(['str-q', 0, 31, Off], Acc), (Off + 16), N)
    end.

%% Clear scalar registers that held key schedule words, limbs, or tag differences.
% local
xa_a64ae_zero_gprs(Regs, Acc) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> Acc;
        false -> xa_a64ae_zero_gprs(al_cdr(Regs), al_cons([movz, al_car(Regs), 0, 0], Acc))
    end.

%% Apply ARMv8 AES decryption rounds r down to 1 on block register `b` (forward round keys in v16..v(16+nr), scratch v7).
% local
xa_a64ae_dec1_loop(Acc, B, R) ->
    case (R == 1) of
        true ->
            _Th1 = Acc,
            _Th2 = al_cons(['v-aesimc', 7, 17], _Th1),
            _Th3 = al_cons(['v-aesd', B, 7], _Th2),
            al_cons(['v-eor', B, B, 16], _Th3);
        false ->
            xa_a64ae_dec1_loop(
                begin
                    _Th1_1 = Acc,
                    _Th2_1 = al_cons(['v-aesimc', 7, (16 + R)], _Th1_1),
                    _Th3_1 = al_cons(['v-aesd', B, 7], _Th2_1),
                    al_cons(['v-aesimc', B, B], _Th3_1)
                end,
                B,
                (R - 1)
            )
    end.

%% Decrypt block register `b` in place with `nr` rounds (10 or 14) from forward round keys in v16..v(16+nr).
% local
xa_a64ae_dec1(Acc, B, Nr) ->
    xa_a64ae_dec1_loop(
        begin
            _Th1 = Acc,
            _Th2 = al_cons(['v-aesd', B, (16 + Nr)], _Th1),
            al_cons(['v-aesimc', B, B], _Th2)
        end,
        B,
        (Nr - 1)
    ).

%% Emit `rt_aead_aes_ecb_hw(x0 = ctx {key, in, out, nr, is_dec}) -> 0` (AES-128/256 ECB enc/dec, full wipe).
% local
xa_a64ae_ecb_gen_ir(Lbl) ->
    A0 = begin
        _Th1 = [[lbl, Lbl]],
        _Th2 = al_cons(['sub-i', 31, 31, 240], _Th1),
        _Th3 = al_cons(['mov-rr', 15, 0], _Th2),
        _Th4 = al_cons(['ldr-x', 11, 15, 0], _Th3),
        _Th5 = al_cons(['ldr-x', 14, 15, 24], _Th4),
        _Th6 = al_cons(['cmp-i', 14, 14], _Th5),
        al_cons([bcond, "eq", ".La_aecb_256"], _Th6)
    end,
    A1 = begin
        _Th1_1 = xa_a64ae_expand(A0, 10),
        _Th2_1 = al_cons(['ldr-x', 12, 15, 8], _Th1_1),
        _Th3_1 = al_cons(['ldr-q', 0, 12, 0], _Th2_1),
        _Th4_1 = al_cons(['ldr-x', 14, 15, 32], _Th3_1),
        al_cons([cbnz, 14, ".La_aecb_128d"], _Th4_1)
    end,
    A2 = begin
        _Th1_2 = xa_a64ae_enc1(A1, 0, 10),
        _Th2_2 = al_cons([b, ".La_aecb_st"], _Th1_2),
        al_cons([lbl, ".La_aecb_128d"], _Th2_2)
    end,
    A3 = begin
        _Th1_3 = xa_a64ae_dec1(A2, 0, 10),
        _Th2_3 = al_cons([b, ".La_aecb_st"], _Th1_3),
        al_cons([lbl, ".La_aecb_256"], _Th2_3)
    end,
    A4 = begin
        _Th1_4 = xa_a64ae_expand(A3, 14),
        _Th2_4 = al_cons(['ldr-x', 12, 15, 8], _Th1_4),
        _Th3_2 = al_cons(['ldr-q', 0, 12, 0], _Th2_4),
        _Th4_2 = al_cons(['ldr-x', 14, 15, 32], _Th3_2),
        al_cons([cbnz, 14, ".La_aecb_256d"], _Th4_2)
    end,
    A5 = begin
        _Th1_5 = xa_a64ae_enc1(A4, 0, 14),
        _Th2_5 = al_cons([b, ".La_aecb_st"], _Th1_5),
        al_cons([lbl, ".La_aecb_256d"], _Th2_5)
    end,
    lists:reverse(begin
    _Th1_6 = xa_a64ae_dec1(A5, 0, 14),
    _Th2_6 = al_cons([lbl, ".La_aecb_st"], _Th1_6),
    _Th3_3 = al_cons(['ldr-x', 13, 15, 16], _Th2_6),
    _Th4_3 = al_cons(['str-q', 0, 13, 0], _Th3_3),
    _Th5_1 = xa_a64ae_wipe_tail(240, _Th4_3),
    _Th6_1 = xa_a64ae_zero_gprs([1, 2, 3, 4, 5, 6, 7, 8, 9], _Th5_1),
    _Th7 = al_cons(['add-i', 31, 31, 240], _Th6_1),
    _Th8 = al_cons([movz, 0, 0, 0], _Th7),
    _Th9 = al_cons(['str-x', 31, 28, 224], _Th8),
    al_cons([ret], _Th9)
end).

%% Emit `rt_aead_aes128_cbcmac_hw(x0 = ctx {key, iv, in, nblocks, out}) -> 0` (1 key expansion, full wipe).
% local
xa_a64ae_cbcmac_ir(Lbl) ->
    A0 = xa_a64ae_expand(
        begin
            _Th1 = [[lbl, Lbl]],
            _Th2 = al_cons(['sub-i', 31, 31, 176], _Th1),
            _Th3 = al_cons(['mov-rr', 15, 0], _Th2),
            al_cons(['ldr-x', 11, 15, 0], _Th3)
        end,
        10
    ),
    A1 = begin
        _Th1_1 = A0,
        _Th2_1 = al_cons(['ldr-x', 12, 15, 8], _Th1_1),
        _Th3_1 = al_cons(['ldr-q', 0, 12, 0], _Th2_1),
        _Th4 = al_cons(['ldr-x', 12, 15, 16], _Th3_1),
        _Th5 = al_cons(['ldr-x', 13, 15, 24], _Th4),
        _Th6 = al_cons([lbl, ".La_cm_lp"], _Th5),
        _Th7 = al_cons([cbz, 13, ".La_cm_dn"], _Th6),
        _Th8 = al_cons(['ldr-q', 1, 12, 0], _Th7),
        al_cons(['v-eor', 0, 0, 1], _Th8)
    end,
    lists:reverse(begin
    _Th1_2 = xa_a64ae_enc1(A1, 0, 10),
    _Th2_2 = al_cons(['add-i', 12, 12, 16], _Th1_2),
    _Th3_2 = al_cons(['sub-i', 13, 13, 1], _Th2_2),
    _Th4_1 = al_cons([b, ".La_cm_lp"], _Th3_2),
    _Th5_1 = al_cons([lbl, ".La_cm_dn"], _Th4_1),
    _Th6_1 = al_cons(['ldr-x', 13, 15, 32], _Th5_1),
    _Th7_1 = al_cons(['str-q', 0, 13, 0], _Th6_1),
    _Th8_1 = xa_a64ae_wipe_tail(176, _Th7_1),
    _Th9 = xa_a64ae_zero_gprs([1, 2, 3, 4, 9], _Th8_1),
    _Th10 = al_cons(['add-i', 31, 31, 176], _Th9),
    _Th11 = al_cons([movz, 0, 0, 0], _Th10),
    _Th12 = al_cons(['str-x', 31, 28, 224], _Th11),
    al_cons([ret], _Th12)
end).

%% Emit `rt_aead_aes128_ctr_hw(x0 = ctx {key, iv, in, in_len, out}) -> 0` (4-block CTR32BE, full wipe).
% local
xa_a64ae_ctr_ir(Lbl) ->
    A0 = xa_a64ae_expand(
        begin
            _Th1 = [[lbl, Lbl]],
            _Th2 = al_cons(['sub-i', 31, 31, 192], _Th1),
            _Th3 = al_cons(['mov-rr', 15, 0], _Th2),
            al_cons(['ldr-x', 11, 15, 0], _Th3)
        end,
        10
    ),
    A1 = begin
        _Th1_1 = A0,
        _Th2_1 = al_cons(['ldr-x', 12, 15, 8], _Th1_1),
        _Th3_1 = al_cons(['ldr-q', 27, 12, 0], _Th2_1),
        _Th4 = al_cons(['v-rev32', 27, 27], _Th3_1),
        _Th5 = al_cons(['v-movi0', 28], _Th4),
        _Th6 = al_cons([movz, 12, 1, 0], _Th5),
        _Th7 = al_cons(['v-ins-s', 28, 12, 3], _Th6),
        _Th8 = al_cons(['ldr-x', 10, 15, 16], _Th7),
        _Th9 = al_cons(['ldr-x', 11, 15, 24], _Th8),
        _Th10 = al_cons(['ldr-x', 12, 15, 32], _Th9),
        _Th11 = al_cons([lbl, ".La_ctr_b4"], _Th10),
        _Th12 = al_cons(['cmp-i', 11, 64], _Th11),
        _Th13 = al_cons([bcond, "lo", ".La_ctr_b1"], _Th12),
        _Th14 = al_cons(['v-rev32', 0, 27], _Th13),
        _Th15 = al_cons(['v-add', s4, 27, 27, 28], _Th14),
        _Th16 = al_cons(['v-rev32', 1, 27], _Th15),
        _Th17 = al_cons(['v-add', s4, 27, 27, 28], _Th16),
        _Th18 = al_cons(['v-rev32', 2, 27], _Th17),
        _Th19 = al_cons(['v-add', s4, 27, 27, 28], _Th18),
        _Th20 = al_cons(['v-rev32', 3, 27], _Th19),
        al_cons(['v-add', s4, 27, 27, 28], _Th20)
    end,
    A2 = begin
        _Th1_2 = xa_a64ae_ctr4_store(xa_a64ae_enc4(A1, 0, 10, 10)),
        _Th2_2 = al_cons(['add-i', 10, 10, 64], _Th1_2),
        _Th3_2 = al_cons(['add-i', 12, 12, 64], _Th2_2),
        _Th4_1 = al_cons(['sub-i', 11, 11, 64], _Th3_2),
        _Th5_1 = al_cons([b, ".La_ctr_b4"], _Th4_1),
        _Th6_1 = al_cons([lbl, ".La_ctr_b1"], _Th5_1),
        _Th7_1 = al_cons(['cmp-i', 11, 16], _Th6_1),
        _Th8_1 = al_cons([bcond, "lo", ".La_ctr_rem"], _Th7_1),
        _Th9_1 = al_cons(['v-rev32', 0, 27], _Th8_1),
        al_cons(['v-add', s4, 27, 27, 28], _Th9_1)
    end,
    A3 = begin
        _Th1_3 = xa_a64ae_enc1(A2, 0, 10),
        _Th2_3 = al_cons(['ldr-q', 4, 10, 0], _Th1_3),
        _Th3_3 = al_cons(['v-eor', 0, 0, 4], _Th2_3),
        _Th4_2 = al_cons(['str-q', 0, 12, 0], _Th3_3),
        _Th5_2 = al_cons(['add-i', 10, 10, 16], _Th4_2),
        _Th6_2 = al_cons(['add-i', 12, 12, 16], _Th5_2),
        _Th7_2 = al_cons(['sub-i', 11, 11, 16], _Th6_2),
        _Th8_2 = al_cons([b, ".La_ctr_b1"], _Th7_2),
        _Th9_2 = al_cons([lbl, ".La_ctr_rem"], _Th8_2),
        _Th10_1 = al_cons([cbz, 11, ".La_ctr_dn"], _Th9_2),
        al_cons(['v-rev32', 0, 27], _Th10_1)
    end,
    lists:reverse(begin
    _Th1_4 = xa_a64ae_enc1(A3, 0, 10),
    _Th2_4 = al_cons(['str-q', 0, 31, 176], _Th1_4),
    _Th3_4 = al_cons([movz, 16, 176, 0], _Th2_4),
    _Th4_3 = al_cons(['sub-i', 10, 10, 176], _Th3_4),
    _Th5_3 = al_cons(['sub-i', 12, 12, 176], _Th4_3),
    _Th6_3 = al_cons(['add-i', 11, 11, 176], _Th5_3),
    _Th7_3 = al_cons([lbl, ".La_ctr_rlp"], _Th6_3),
    _Th8_3 = al_cons(['ldr-rb', 13, 10, 16, 0], _Th7_3),
    _Th9_3 = al_cons(['ldr-rb', 14, 31, 16, 0], _Th8_3),
    _Th10_2 = al_cons(['eor-r', 13, 13, 14], _Th9_3),
    _Th11_1 = al_cons(['str-rb', 13, 12, 16, 0], _Th10_2),
    _Th12_1 = al_cons(['add-i', 16, 16, 1], _Th11_1),
    _Th13_1 = al_cons(['cmp-r', 16, 11], _Th12_1),
    _Th14_1 = al_cons([bcond, "lo", ".La_ctr_rlp"], _Th13_1),
    _Th15_1 = al_cons([lbl, ".La_ctr_dn"], _Th14_1),
    _Th16_1 = xa_a64ae_wipe_tail(192, _Th15_1),
    _Th17_1 = xa_a64ae_zero_gprs([1, 2, 3, 4, 9, 13, 14], _Th16_1),
    _Th18_1 = al_cons(['add-i', 31, 31, 192], _Th17_1),
    _Th19_1 = al_cons([movz, 0, 0, 0], _Th18_1),
    _Th20_1 = al_cons(['str-x', 31, 28, 224], _Th19_1),
    al_cons([ret], _Th20_1)
end).

%% Emit `rt_aead_aes128_ecb_hw(x0 = ctx {key, in, out}) -> 0`, wiping the scalar and vector schedule and its frame.
% local
xa_a64ae_ecb_ir(Lbl) ->
    A0 = xa_a64ae_expand(
        begin
            _Th1 = [[lbl, Lbl]],
            _Th2 = al_cons(['sub-i', 31, 31, 176], _Th1),
            al_cons(['ldr-x', 11, 0, 0], _Th2)
        end,
        10
    ),
    lists:reverse(begin
    _Th1_2 = xa_a64ae_enc1(
        begin
            _Th1_1 = A0,
            _Th2_1 = al_cons(['ldr-x', 12, 0, 8], _Th1_1),
            al_cons(['ldr-q', 0, 12, 0], _Th2_1)
        end,
        0,
        10
    ),
    _Th2_2 = al_cons(['ldr-x', 13, 0, 16], _Th1_2),
    _Th3 = al_cons(['str-q', 0, 13, 0], _Th2_2),
    _Th4 = xa_a64ae_wipe_tail(176, _Th3),
    _Th5 = xa_a64ae_zero_gprs([1, 2, 3, 4, 9], _Th4),
    _Th6 = al_cons(['add-i', 31, 31, 176], _Th5),
    _Th7 = al_cons([movz, 0, 0, 0], _Th6),
    _Th8 = al_cons(['str-x', 31, 28, 224], _Th7),
    al_cons([ret], _Th8)
end).

%% Little-endian 32-bit word of the bytes of `s` at `off..off+3`, zero past the end.
% local
xa_a64ae_str_u32(S, Off) ->
    B0 = case (Off < al_len(S)) of
        true -> al_at(S, Off);
        false -> 0
    end,
    B1 = case ((Off + 1) < al_len(S)) of
        true -> al_at(S, (Off + 1));
        false -> 0
    end,
    B2 = case ((Off + 2) < al_len(S)) of
        true -> al_at(S, (Off + 2));
        false -> 0
    end,
    B3 = case ((Off + 3) < al_len(S)) of
        true -> al_at(S, (Off + 3));
        false -> 0
    end,
    (B0 + (256 * (B1 + (256 * (B2 + (256 * B3)))))).

%% Materialize the NUL-terminated string `s` at `[sp + off..]` with movz/movk + str-w (uses x12).
% local
xa_a64ae_stack_str(Acc, S, Off) ->
    case (Off > al_len(S)) of
        true -> Acc;
        false ->
            xa_a64ae_stack_str(
                al_cons(['str-w', 12, 31, Off], xa_be_a64_emit_imm64_onto(12, xa_a64ae_str_u32(S, Off), Acc)),
                S,
                (Off + 4)
            )
    end.

%% Emit `x = rotl(x, n)` on 4 lanes through the temporary `t` (rotate by 16 is one REV32 on halfwords).
% local
xa_a64cc_rot(Acc, X, T, N) ->
    case (N == 16) of
        true -> al_cons(['v-rev32-h', X, X], Acc);
        false ->
            _Th1 = Acc,
            _Th2 = al_cons(['v-shl-s4', T, X, N], _Th1),
            _Th3 = al_cons(['v-sri-s4', T, X, (32 - N)], _Th2),
            al_cons(['v-mov', X, T], _Th3)
    end.

%% Emit `w[x] += w[y]` (4 lanes) for every quarter round in `qs`.
% local
xa_a64cc_adds(Acc, Qs, X, Y) ->
    case (Qs =:= nil orelse Qs =:= []) of
        true -> Acc;
        false ->
            xa_a64cc_adds(
                al_cons(['v-add', s4, al_nth(X, al_car(Qs)), al_nth(X, al_car(Qs)), al_nth(Y, al_car(Qs))], Acc),
                al_cdr(Qs),
                X,
                Y
            )
    end.

%% Emit `w[z] ^= w[x]` for every quarter round in `qs`.
% local
xa_a64cc_eors(Acc, Qs, Z, X) ->
    case (Qs =:= nil orelse Qs =:= []) of
        true -> Acc;
        false ->
            xa_a64cc_eors(
                al_cons(['v-eor', al_nth(Z, al_car(Qs)), al_nth(Z, al_car(Qs)), al_nth(X, al_car(Qs))], Acc),
                al_cdr(Qs),
                Z,
                X
            )
    end.

%% Rotate word `z` of every quarter round in `qs` by `n`, each through its own temporary from v`t`.
% local
xa_a64cc_rots(Acc, Qs, Z, N, T) ->
    case (Qs =:= nil orelse Qs =:= []) of
        true -> Acc;
        false -> xa_a64cc_rots(xa_a64cc_rot(Acc, al_nth(Z, al_car(Qs)), T, N), al_cdr(Qs), Z, N, (T + 1))
    end.

%% Emit one ChaCha20 step `w[x] += w[y]; w[z] ^= w[x]; w[z] <<<= n` for every quarter round in `qs` (temporaries
%% v16..v19).
% local
xa_a64cc_step(Acc, Qs, X, Y, Z, N) ->
    xa_a64cc_rots(xa_a64cc_eors(xa_a64cc_adds(Acc, Qs, X, Y), Qs, Z, X), Qs, Z, N, 16).

%% Emit the 4 quarter rounds `qs` (each (a b c d) word registers) interleaved step by step.
% local
xa_a64cc_qr4(Acc, Qs) ->
    A0 = xa_a64cc_step(Acc, Qs, 0, 1, 3, 16),
    A1 = xa_a64cc_step(A0, Qs, 2, 3, 1, 12),
    A2 = xa_a64cc_step(A1, Qs, 0, 1, 3, 8),
    xa_a64cc_step(A2, Qs, 2, 3, 1, 7).

%% Emit one double round: 4 column quarter rounds, then 4 diagonal ones.
% local
xa_a64cc_dround(Acc) ->
    xa_a64cc_qr4(
        xa_a64cc_qr4(Acc, [[0, 4, 8, 12], [1, 5, 9, 13], [2, 6, 10, 14], [3, 7, 11, 15]]),
        [[0, 5, 10, 15], [1, 6, 11, 12], [2, 7, 8, 13], [3, 4, 9, 14]]
    ).

%% Emit `[sp + off] = splat(w9)` through v16.
% local
xa_a64cc_splat(Acc, Off) ->
    _Th1 = Acc,
    _Th2 = al_cons(['v-dup-gpr', s4, 16, 9], _Th1),
    al_cons(['str-q', 16, 31, Off], _Th2).

%% Emit the splats of the 32-bit words at `[base + 4 i]`, i = 0.., into frame slots from `off`.
% local
xa_a64cc_splat_words(Acc, Base, I, N, Off) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_a64cc_splat_words(
                xa_a64cc_splat(al_cons(['ldr-w', 9, Base, (4 * I)], Acc), (Off + (16 * I))),
                Base,
                (I + 1),
                N,
                Off
            )
    end.

%% Emit the sigma constant splats into frame slots 0..3.
% local
xa_a64cc_sigma(Acc, Ws, I) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> Acc;
        false ->
            xa_a64cc_sigma(
                xa_a64cc_splat(xa_be_a64_emit_imm64_onto(9, al_car(Ws), Acc), (16 * I)),
                al_cdr(Ws),
                (I + 1)
            )
    end.

%% Emit the initial state splats, with block counters 0..3 (x15 = ctx).
% local
xa_a64cc_setup(Acc) ->
    A0 = xa_a64cc_sigma(Acc, [1634760805, 857760878, 2036477234, 1797285236], 0),
    A1 = xa_a64cc_splat_words(al_cons(['ldr-x', 10, 15, 0], A0), 10, 0, 8, 64),
    A2 = begin
        _Th1 = A1,
        _Th2 = al_cons([movz, 9, 0, 0], _Th1),
        _Th3 = al_cons(['v-dup-gpr', s4, 16, 9], _Th2),
        _Th4 = al_cons([movz, 10, 1, 0], _Th3),
        _Th5 = al_cons(['v-ins-s', 16, 10, 1], _Th4),
        _Th6 = al_cons([movz, 10, 2, 0], _Th5),
        _Th7 = al_cons(['v-ins-s', 16, 10, 2], _Th6),
        _Th8 = al_cons([movz, 10, 3, 0], _Th7),
        _Th9 = al_cons(['v-ins-s', 16, 10, 3], _Th8),
        al_cons(['str-q', 16, 31, 192], _Th9)
    end,
    xa_a64cc_splat_words(al_cons(['ldr-x', 10, 15, 8], A2), 10, 0, 3, 208).

%% Load two starting words at a time, or add them back to the corresponding round results.
% local
xa_a64cc_words(Acc, I, Add) ->
    case (I >= 16) of
        true -> Acc;
        false ->
            xa_a64cc_words(
                case al_truthy(Add) of
                    true ->
                        _Th1 = Acc,
                        _Th2 = al_cons(['ldp-q-off', 16, 17, 31, I], _Th1),
                        _Th3 = al_cons(['v-add', s4, I, I, 16], _Th2),
                        al_cons(['v-add', s4, (I + 1), (I + 1), 17], _Th3);
                    false -> al_cons(['ldp-q-off', I, (I + 1), 31, I], Acc)
                end,
                (I + 2),
                Add
            )
    end.

%% Transpose words 4g..4g+3 into group g of each of the four consecutive keystream blocks.
% local
xa_a64cc_out_group(Acc, G) ->
    W = (4 * G),
    Off = (256 + (16 * G)),
    _Th1 = Acc,
    _Th2 = al_cons(['v-zip1-s4', 16, W, (W + 1)], _Th1),
    _Th3 = al_cons(['v-zip2-s4', 17, W, (W + 1)], _Th2),
    _Th4 = al_cons(['v-zip1-s4', 18, (W + 2), (W + 3)], _Th3),
    _Th5 = al_cons(['v-zip2-s4', 19, (W + 2), (W + 3)], _Th4),
    _Th6 = al_cons(['v-zip1-d', 20, 16, 18], _Th5),
    _Th7 = al_cons(['v-zip2-d', 21, 16, 18], _Th6),
    _Th8 = al_cons(['v-zip1-d', 22, 17, 19], _Th7),
    _Th9 = al_cons(['v-zip2-d', 23, 17, 19], _Th8),
    _Th10 = al_cons(['str-q', 20, 31, Off], _Th9),
    _Th11 = al_cons(['str-q', 21, 31, (Off + 64)], _Th10),
    _Th12 = al_cons(['str-q', 22, 31, (Off + 128)], _Th11),
    al_cons(['str-q', 23, 31, (Off + 192)], _Th12).

%% Generate one four-block keystream batch (label prefix `p`) and continue with the pending payload chunk: `.La_cc`
%% returns to `.La_cc_chunk` (x4 = 3: the first batch, back to `.La_cc_otk`), `.La_cd` to the open decrypt loop.
% local
xa_a64cc_batch(Acc, P) ->
    A0 = xa_a64cc_words(al_cons([lbl, (P ++ "_batch")], Acc), 0, nil),
    A1 = xa_a64cc_dround(
        begin
            _Th1 = A0,
            _Th2 = al_cons([movz, 14, 10, 0], _Th1),
            al_cons([lbl, (P ++ "_round")], _Th2)
        end
    ),
    A2 = xa_a64cc_words(
        begin
            _Th1_1 = A1,
            _Th2_1 = al_cons(['sub-i', 14, 14, 1], _Th1_1),
            al_cons([cbnz, 14, (P ++ "_round")], _Th2_1)
        end,
        0,
        true
    ),
    A3 = begin
        _Th1_2 = xa_a64cc_out_group(xa_a64cc_out_group(xa_a64cc_out_group(xa_a64cc_out_group(A2, 0), 1), 2), 3),
        _Th2_2 = al_cons([movz, 14, 4, 0], _Th1_2),
        _Th3 = al_cons(['v-dup-gpr', s4, 16, 14], _Th2_2),
        _Th4 = al_cons(['ldr-q', 17, 31, 192], _Th3),
        _Th5 = al_cons(['v-add', s4, 17, 17, 16], _Th4),
        _Th6 = al_cons(['str-q', 17, 31, 192], _Th5),
        al_cons([movz, 3, 256, 0], _Th6)
    end,
    case (P =:= ".La_cd") of
        true -> al_cons([b, ".La_cd_chunk"], A3);
        false ->
            _Th1_3 = A3,
            _Th2_3 = al_cons(['cmp-i', 4, 3], _Th1_3),
            _Th3_1 = al_cons([bcond, "eq", ".La_cc_otk"], _Th2_3),
            al_cons([b, ".La_cc_chunk"], _Th3_1)
    end.

%% Clamp the one-time r from keystream block 0, save the pad s at [sp + 528], and zero the Poly1305 accumulator.
% local
xa_a64cc_poly_key(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([lbl, ".La_cc_otk"], _Th1),
    _Th3 = al_cons(['ldr-x', 6, 31, 272], _Th2),
    _Th4 = al_cons(['ldr-x', 7, 31, 280], _Th3),
    _Th5 = al_cons(['str-x', 6, 31, 528], _Th4),
    _Th6 = al_cons(['str-x', 7, 31, 536], _Th5),
    _Th7 = xa_be_a64_emit_imm64_onto(16, 1152921487695413247, _Th6),
    _Th8 = al_cons(['ldr-x', 11, 31, 256], _Th7),
    _Th9 = al_cons(['ldr-x', 12, 31, 264], _Th8),
    _Th10 = al_cons(['and-r', 11, 11, 16], _Th9),
    _Th11 = al_cons(['and-r', 12, 12, 16], _Th10),
    _Th12 = al_cons(['and-bm', 12, 12, 62, 61], _Th11),
    _Th13 = al_cons(['add-r-lsr', 13, 12, 12, 2], _Th12),
    _Th14 = al_cons([movz, 8, 0, 0], _Th13),
    _Th15 = al_cons([movz, 9, 0, 0], _Th14),
    al_cons([movz, 10, 0, 0], _Th15).

%% Add block x7:x6 and its implicit 2^128 bit, then multiply by r and fold bits above 130 back with factor 5.
%% r1 is a multiple of four, hence terms crossing bit 128 use s1 = 5*r1/4. As on x86-64, the reduced high limb
%% is at most 4, so before multiplication h2 <= 6 and h2*r0, h2*s1 and the top product word fit in 64 bits.
% local
xa_a64cc_poly_block(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([lbl, ".La_cc_poly"], _Th1),
    _Th3 = al_cons(['adds-r', 8, 8, 6], _Th2),
    _Th4 = al_cons([adcs, 9, 9, 7], _Th3),
    _Th5 = al_cons([adc, 10, 10, 31], _Th4),
    _Th6 = al_cons(['add-i', 10, 10, 1], _Th5),
    _Th7 = al_cons([mul, 14, 8, 11], _Th6),
    _Th8 = al_cons([umulh, 16, 8, 11], _Th7),
    _Th9 = al_cons([mul, 7, 9, 13], _Th8),
    _Th10 = al_cons([umulh, 6, 9, 13], _Th9),
    _Th11 = al_cons(['adds-r', 14, 14, 7], _Th10),
    _Th12 = al_cons([adc, 16, 16, 6], _Th11),
    _Th13 = al_cons([mul, 7, 8, 12], _Th12),
    _Th14 = al_cons([umulh, 17, 8, 12], _Th13),
    _Th15 = al_cons([mul, 6, 9, 11], _Th14),
    _Th16 = al_cons([umulh, 9, 9, 11], _Th15),
    _Th17 = al_cons(['adds-r', 7, 7, 6], _Th16),
    _Th18 = al_cons([adc, 17, 17, 9], _Th17),
    _Th19 = al_cons([mul, 6, 10, 13], _Th18),
    _Th20 = al_cons(['adds-r', 7, 7, 6], _Th19),
    _Th21 = al_cons([adc, 17, 17, 31], _Th20),
    _Th22 = al_cons([mul, 6, 10, 11], _Th21),
    _Th23 = al_cons(['adds-r', 9, 16, 7], _Th22),
    _Th24 = al_cons([adc, 17, 17, 6], _Th23),
    _Th25 = al_cons([ubfm, 6, 17, 2, 63], _Th24),
    _Th26 = al_cons(['and-bm', 10, 17, 0, 1], _Th25),
    _Th27 = al_cons(['add-r-lsl', 6, 6, 6, 2], _Th26),
    _Th28 = al_cons(['adds-r', 8, 14, 6], _Th27),
    _Th29 = al_cons([adcs, 9, 9, 31], _Th28),
    _Th30 = al_cons([adc, 10, 10, 31], _Th29),
    _Th31 = al_cons(['cmp-i', 4, 2], _Th30),
    al_cons([bcond, "ne", ".La_cc_next"], _Th31).

%% Read a whole AAD or payload chunk: phase 0 (AAD, or the open ciphertext pass) only authenticates it, the seal
%% payload (phase 1) is transformed and the output authenticated.
% local
xa_a64cc_chunks(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([lbl, ".La_cc_next"], _Th1),
    _Th3 = al_cons([cbz, 2, ".La_cc_phase"], _Th2),
    _Th4 = al_cons([cbz, 4, ".La_cc_chunk"], _Th3),
    _Th5 = al_cons(['cmp-i', 3, 512], _Th4),
    _Th6 = al_cons([bcond, "hs", ".La_cc_batch"], _Th5),
    _Th7 = al_cons([lbl, ".La_cc_chunk"], _Th6),
    _Th8 = al_cons(['cmp-i', 2, 16], _Th7),
    _Th9 = al_cons([bcond, "lo", ".La_cc_tail"], _Th8),
    _Th10 = al_cons(['ldr-q', 24, 0, 0], _Th9),
    _Th11 = al_cons(['add-i', 0, 0, 16], _Th10),
    _Th12 = al_cons(['sub-i', 2, 2, 16], _Th11),
    _Th13 = al_cons([cbz, 4, ".La_cc_auth"], _Th12),
    _Th14 = al_cons([ubfm, 17, 3, 0, 8], _Th13),
    _Th15 = al_cons(['ldr-rq', 25, 31, 17, 0], _Th14),
    _Th16 = al_cons(['v-eor', 25, 25, 24], _Th15),
    _Th17 = al_cons(['str-q', 25, 1, 0], _Th16),
    _Th18 = al_cons(['add-i', 1, 1, 16], _Th17),
    _Th19 = al_cons(['add-i', 3, 3, 16], _Th18),
    _Th20 = al_cons(['v-mov', 24, 25], _Th19),
    _Th21 = al_cons([lbl, ".La_cc_auth"], _Th20),
    _Th22 = al_cons(['v-umov-d', 6, 24, 0], _Th21),
    _Th23 = al_cons(['v-umov-d', 7, 24, 1], _Th22),
    al_cons([b, ".La_cc_poly"], _Th23).

%% Transform the last 1..15 bytes without accessing past either buffer, and zero-pad the authentication block.
% local
xa_a64cc_tail(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([lbl, ".La_cc_tail"], _Th1),
    _Th3 = al_cons(['str-x', 31, 31, 512], _Th2),
    _Th4 = al_cons(['str-x', 31, 31, 520], _Th3),
    _Th5 = al_cons([movz, 16, 0, 0], _Th4),
    _Th6 = al_cons([lbl, ".La_cc_tail_byte"], _Th5),
    _Th7 = al_cons(['ldr-rb', 6, 0, 16, 0], _Th6),
    _Th8 = al_cons([cbz, 4, ".La_cc_tail_auth"], _Th7),
    _Th9 = al_cons(['add-r', 17, 3, 16], _Th8),
    _Th10 = al_cons([ubfm, 17, 17, 0, 8], _Th9),
    _Th11 = al_cons(['ldr-rb', 7, 31, 17, 0], _Th10),
    _Th12 = al_cons(['eor-r', 7, 7, 6], _Th11),
    _Th13 = al_cons(['str-rb', 7, 1, 16, 0], _Th12),
    _Th14 = al_cons(['cmp-i', 5, 0], _Th13),
    _Th15 = al_cons([csel, 6, 7, 6, "eq"], _Th14),
    _Th16 = al_cons([lbl, ".La_cc_tail_auth"], _Th15),
    _Th17 = al_cons(['add-i', 14, 16, 512], _Th16),
    _Th18 = al_cons(['str-rb', 6, 31, 14, 0], _Th17),
    _Th19 = al_cons(['add-i', 16, 16, 1], _Th18),
    _Th20 = al_cons(['cmp-i', 16, 15], _Th19),
    _Th21 = al_cons([bcond, "hs", ".La_cc_tail_done"], _Th20),
    _Th22 = al_cons(['cmp-r', 16, 2], _Th21),
    _Th23 = al_cons([bcond, "lo", ".La_cc_tail_byte"], _Th22),
    _Th24 = al_cons([lbl, ".La_cc_tail_done"], _Th23),
    _Th25 = al_cons([movz, 2, 0, 0], _Th24),
    _Th26 = al_cons(['ldr-x', 6, 31, 512], _Th25),
    _Th27 = al_cons(['ldr-x', 7, 31, 520], _Th26),
    al_cons([b, ".La_cc_poly"], _Th27).

%% End a phase: after the AAD, seal starts its payload and open hashes the input ciphertext first (x4 = 0, x3 = 1);
%% then authenticate the original lengths as a final full block.
% local
xa_a64cc_phase(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([lbl, ".La_cc_phase"], _Th1),
    _Th3 = al_cons([cbnz, 4, ".La_cc_lengths"], _Th2),
    _Th4 = al_cons(['cmp-i', 3, 1], _Th3),
    _Th5 = al_cons([bcond, "eq", ".La_cc_lengths"], _Th4),
    _Th6 = al_cons(['ldr-x', 0, 15, 32], _Th5),
    _Th7 = al_cons(['ldr-x', 2, 15, 40], _Th6),
    _Th8 = al_cons([movz, 3, 1, 0], _Th7),
    _Th9 = al_cons([cbnz, 5, ".La_cc_next"], _Th8),
    _Th10 = al_cons([movz, 4, 1, 0], _Th9),
    _Th11 = al_cons(['ldr-x', 1, 15, 48], _Th10),
    _Th12 = al_cons([movz, 3, 320, 0], _Th11),
    _Th13 = al_cons([b, ".La_cc_next"], _Th12),
    _Th14 = al_cons([lbl, ".La_cc_lengths"], _Th13),
    _Th15 = al_cons([movz, 4, 2, 0], _Th14),
    _Th16 = al_cons(['ldr-x', 6, 15, 24], _Th15),
    al_cons(['ldr-x', 7, 15, 40], _Th16).

%% Freeze h modulo 2^130-5 and add the pad modulo 2^128. The open verdict follows both tag-word comparisons.
% local
xa_a64cc_tag(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([movz, 14, 5, 0], _Th1),
    _Th3 = al_cons(['adds-r', 6, 8, 14], _Th2),
    _Th4 = al_cons([adcs, 7, 9, 31], _Th3),
    _Th5 = al_cons([adc, 10, 10, 31], _Th4),
    _Th6 = al_cons(['cmp-i', 10, 4], _Th5),
    _Th7 = al_cons([csel, 8, 6, 8, "hs"], _Th6),
    _Th8 = al_cons([csel, 9, 7, 9, "hs"], _Th7),
    _Th9 = al_cons(['ldr-x', 6, 31, 528], _Th8),
    _Th10 = al_cons(['ldr-x', 7, 31, 536], _Th9),
    _Th11 = al_cons(['adds-r', 8, 8, 6], _Th10),
    _Th12 = al_cons([adc, 9, 9, 7], _Th11),
    _Th13 = al_cons([movz, 0, 1, 0], _Th12),
    _Th14 = al_cons([cbnz, 5, ".La_cc_verify"], _Th13),
    _Th15 = al_cons(['ldr-x', 14, 15, 56], _Th14),
    _Th16 = al_cons(['str-x', 8, 14, 0], _Th15),
    _Th17 = al_cons(['str-x', 9, 14, 8], _Th16),
    _Th18 = al_cons([b, ".La_cc_exit"], _Th17),
    _Th19 = al_cons([lbl, ".La_cc_verify"], _Th18),
    _Th20 = al_cons(['ldr-x', 14, 15, 56], _Th19),
    _Th21 = al_cons(['ldr-x', 6, 14, 0], _Th20),
    _Th22 = al_cons(['ldr-x', 7, 14, 8], _Th21),
    _Th23 = al_cons(['eor-r', 8, 8, 6], _Th22),
    _Th24 = al_cons(['eor-r', 9, 9, 7], _Th23),
    _Th25 = al_cons(['orr-r', 8, 8, 9], _Th24),
    al_cons([cbz, 8, ".La_cc_decrypt"], _Th25).

%% A mismatch returns 0 with the output untouched (open has written nothing). A match decrypts the input into the
%% output in a keystream-only loop of its own (from the kept first batch at offset 320, then `.La_cd_batch`), which
%% never reaches the hashing or verdict code again, and returns 1.
% local
xa_a64cc_open_end(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([movz, 0, 0, 0], _Th1),
    _Th3 = al_cons([b, ".La_cc_exit"], _Th2),
    _Th4 = al_cons([lbl, ".La_cc_decrypt"], _Th3),
    _Th5 = al_cons(['ldr-x', 0, 15, 32], _Th4),
    _Th6 = al_cons(['ldr-x', 2, 15, 40], _Th5),
    _Th7 = al_cons(['ldr-x', 1, 15, 48], _Th6),
    _Th8 = al_cons([movz, 3, 320, 0], _Th7),
    _Th9 = al_cons([lbl, ".La_cd_next"], _Th8),
    _Th10 = al_cons([cbz, 2, ".La_cd_done"], _Th9),
    _Th11 = al_cons(['cmp-i', 3, 512], _Th10),
    _Th12 = al_cons([bcond, "hs", ".La_cd_batch"], _Th11),
    _Th13 = al_cons([lbl, ".La_cd_chunk"], _Th12),
    _Th14 = al_cons(['cmp-i', 2, 16], _Th13),
    _Th15 = al_cons([bcond, "lo", ".La_cd_tail"], _Th14),
    _Th16 = al_cons(['ldr-q', 24, 0, 0], _Th15),
    _Th17 = al_cons(['add-i', 0, 0, 16], _Th16),
    _Th18 = al_cons(['sub-i', 2, 2, 16], _Th17),
    _Th19 = al_cons([ubfm, 17, 3, 0, 8], _Th18),
    _Th20 = al_cons(['ldr-rq', 25, 31, 17, 0], _Th19),
    _Th21 = al_cons(['v-eor', 25, 25, 24], _Th20),
    _Th22 = al_cons(['str-q', 25, 1, 0], _Th21),
    _Th23 = al_cons(['add-i', 1, 1, 16], _Th22),
    _Th24 = al_cons(['add-i', 3, 3, 16], _Th23),
    _Th25 = al_cons([b, ".La_cd_next"], _Th24),
    _Th26 = al_cons([lbl, ".La_cd_tail"], _Th25),
    _Th27 = al_cons([movz, 16, 0, 0], _Th26),
    _Th28 = al_cons([lbl, ".La_cd_byte"], _Th27),
    _Th29 = al_cons(['ldr-rb', 6, 0, 16, 0], _Th28),
    _Th30 = al_cons(['add-r', 17, 3, 16], _Th29),
    _Th31 = al_cons([ubfm, 17, 17, 0, 8], _Th30),
    _Th32 = al_cons(['ldr-rb', 7, 31, 17, 0], _Th31),
    _Th33 = al_cons(['eor-r', 7, 7, 6], _Th32),
    _Th34 = al_cons(['str-rb', 7, 1, 16, 0], _Th33),
    _Th35 = al_cons(['add-i', 16, 16, 1], _Th34),
    _Th36 = al_cons(['cmp-r', 16, 2], _Th35),
    _Th37 = al_cons([bcond, "lo", ".La_cd_byte"], _Th36),
    _Th38 = al_cons([lbl, ".La_cd_done"], _Th37),
    al_cons([movz, 0, 1, 0], _Th38).

%% Wipe starting words and keystream two vectors at a time with zero in v0.
% local
xa_a64cc_wipe_pairs(Acc, I) ->
    case (I >= 32) of
        true -> [['str-q', 0, 31, 528] | al_cons(['str-q', 0, 31, 512], Acc)];
        false -> xa_a64cc_wipe_pairs(al_cons(['stp-q-off', 0, 0, 31, I], Acc), (I + 2))
    end.

%% Emit the fused leaf with one NEON round loop, one Poly1305 block body and a shared wipe epilogue.
% local
xa_a64cc_ir(Lbl) ->
    A0 = begin
        _Th1 = [[lbl, Lbl]],
        _Th2 = al_cons(['sub-i', 31, 31, 64], _Th1),
        _Th3 = al_cons(['stp-d-off', 8, 9, 31, 0], _Th2),
        _Th4 = al_cons(['stp-d-off', 10, 11, 31, 2], _Th3),
        _Th5 = al_cons(['stp-d-off', 12, 13, 31, 4], _Th4),
        _Th6 = al_cons(['stp-d-off', 14, 15, 31, 6], _Th5),
        _Th7 = al_cons(['sub-i', 31, 31, 544], _Th6),
        al_cons(['mov-rr', 15, 0], _Th7)
    end,
    A1 = begin
        _Th1_2 = xa_a64cc_poly_key(
            begin
                _Th1_1 = xa_a64cc_setup(A0),
                _Th2_1 = al_cons([movz, 4, 3, 0], _Th1_1),
                al_cons([b, ".La_cc_batch"], _Th2_1)
            end
        ),
        _Th2_2 = al_cons(['ldr-x', 0, 15, 16], _Th1_2),
        _Th3_1 = al_cons(['ldr-x', 2, 15, 24], _Th2_2),
        _Th4_1 = al_cons(['ldr-x', 5, 15, 64], _Th3_1),
        al_cons([movz, 4, 0, 0], _Th4_1)
    end,
    A2 = xa_a64cc_phase(xa_a64cc_tail(xa_a64cc_chunks(A1))),
    A3 = xa_a64cc_open_end(xa_a64cc_tag(xa_a64cc_poly_block(A2))),
    Wiped = xa_a64cc_wipe_pairs(xa_a64ae_wipe_all_vregs(al_cons([lbl, ".La_cc_exit"], A3)), 0),
    A4 = begin
        _Th1_3 = Wiped,
        _Th2_3 = al_cons(['add-i', 31, 31, 544], _Th1_3),
        _Th3_2 = al_cons(['ldp-d-off', 8, 9, 31, 0], _Th2_3),
        _Th4_2 = al_cons(['ldp-d-off', 10, 11, 31, 2], _Th3_2),
        _Th5_1 = al_cons(['ldp-d-off', 12, 13, 31, 4], _Th4_2),
        _Th6_1 = al_cons(['ldp-d-off', 14, 15, 31, 6], _Th5_1),
        _Th7_1 = al_cons(['stp-q-off', 0, 0, 31, 0], _Th6_1),
        al_cons(['stp-q-off', 0, 0, 31, 2], _Th7_1)
    end,
    A5 = xa_a64ae_zero_gprs([6, 7, 8, 9, 10, 11, 12, 13, 14, 16, 17], A4),
    lists:reverse(xa_a64cc_batch(
    xa_a64cc_batch(
        begin
            _Th1_4 = A5,
            _Th2_4 = al_cons(['cmp-i', 0, 0], _Th1_4),
            _Th3_3 = al_cons(['add-i', 31, 31, 64], _Th2_4),
            _Th4_3 = al_cons(['str-x', 31, 28, 224], _Th3_3),
            al_cons([ret], _Th4_3)
        end,
        ".La_cc"
    ),
    ".La_cd"
)).

%% Rotating working-state register roles (i0 i1 i2 i3 i4) of double round `d` (period 5).
% local
xa_a64ae_sha512_roles(D) ->
    al_nth(al_mod(D, 5), [[0, 1, 2, 3, 4], [3, 0, 4, 2, 1], [2, 3, 1, 4, 0], [4, 2, 0, 1, 3], [1, 4, 3, 0, 2]]).

%% Message register holding words 2(d + k) and 2(d + k) + 1.
% local
xa_a64ae_sha512_wreg(D, K) ->
    (24 + al_mod((D + K), 8)).

%% Emit double round `d` (rounds 2d, 2d + 1): add K + W, SHA512H / SHA512H2, and for d < 32 the SHA512SU0 / SHA512SU1
%% expansion of the message pair used 8 double rounds later (K table base in x4).
% local
xa_a64ae_sha512_dround(Acc, D) ->
    R = xa_a64ae_sha512_roles(D),
    I0 = al_nth(0, R),
    I1 = al_nth(1, R),
    I2 = al_nth(2, R),
    I3 = al_nth(3, R),
    I4 = al_nth(4, R),
    W0 = xa_a64ae_sha512_wreg(D, 0),
    W1 = xa_a64ae_sha512_wreg(D, 1),
    W2 = xa_a64ae_sha512_wreg(D, 7),
    W3 = xa_a64ae_sha512_wreg(D, 4),
    W4 = xa_a64ae_sha512_wreg(D, 5),
    Su = (D < 32),
    A0 = begin
        _Th1 = Acc,
        _Th2 = al_cons(['ldr-q', 16, 4, (16 * D)], _Th1),
        _Th3 = al_cons(['v-add', d2, 5, 16, W0], _Th2),
        _Th4 = al_cons(['v-ext', 6, I2, I3, 8], _Th3),
        _Th5 = al_cons(['v-ext', 5, 5, 5, 8], _Th4),
        _Th6 = al_cons(['v-ext', 7, I1, I2, 8], _Th5),
        al_cons(['v-add', d2, I3, I3, 5], _Th6)
    end,
    A1 = case al_truthy(Su) of
        true ->
            _Th1_1 = A0,
            _Th2_1 = al_cons(['v-ext', 5, W3, W4, 8], _Th1_1),
            al_cons(['v-sha512su0', W0, W1], _Th2_1);
        false -> A0
    end,
    A2 = al_cons(['v-sha512h', I3, 6, 7], A1),
    A3 = case al_truthy(Su) of
        true -> al_cons(['v-sha512su1', W0, W2, 5], A2);
        false -> A2
    end,
    _Th1_2 = A3,
    _Th2_2 = al_cons(['v-add', d2, I4, I1, I3], _Th1_2),
    al_cons(['v-sha512h2', I3, I1, I0], _Th2_2).

%% Emit double rounds d..39.
% local
xa_a64ae_sha512_drounds(Acc, D) ->
    case (D > 39) of
        true -> Acc;
        false -> xa_a64ae_sha512_drounds(xa_a64ae_sha512_dround(Acc, D), (D + 1))
    end.

%% Load message pair i..7 from `[x1 + 16 i]` into v(24 + i) and byte-reverse each 64-bit word.
% local
xa_a64ae_load_wq(Acc, I) ->
    case (I > 7) of
        true -> Acc;
        false ->
            xa_a64ae_load_wq(
                begin
                    _Th1 = Acc,
                    _Th2 = al_cons(['ldr-q', (24 + I), 1, (16 * I)], _Th1),
                    al_cons(['v-rev64', (24 + I), (24 + I)], _Th2)
                end,
                (I + 1)
            )
    end.

%% Emit `movi vN.2d, #0` for each register in `regs`.
% local
xa_a64ae_zero_vregs(Acc, Regs) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> Acc;
        false -> xa_a64ae_zero_vregs(al_cons(['v-movi0', al_car(Regs)], Acc), al_cdr(Regs))
    end.

%% Emit `rt_sha512_blocks_hw` at label `lbl`; the scratch vector registers are zeroed before return.
% local
xa_a64ae_sha512_ir(Lbl) ->
    A0 = begin
        _Th1 = [[lbl, Lbl]],
        _Th2 = al_cons(['ldr-q', 20, 0, 0], _Th1),
        _Th3 = al_cons(['ldr-q', 21, 0, 16], _Th2),
        _Th4 = al_cons(['ldr-q', 22, 0, 32], _Th3),
        _Th5 = al_cons(['ldr-q', 23, 0, 48], _Th4),
        _Th6 = al_cons(['mov-rr', 4, 3], _Th5),
        al_cons([lbl, ".La_sha512_blk"], _Th6)
    end,
    A1 = xa_a64ae_load_wq(A0, 0),
    A2 = begin
        _Th1_1 = A1,
        _Th2_1 = al_cons(['add-i', 1, 1, 128], _Th1_1),
        _Th3_1 = al_cons(['v-mov', 0, 20], _Th2_1),
        _Th4_1 = al_cons(['v-mov', 1, 21], _Th3_1),
        _Th5_1 = al_cons(['v-mov', 2, 22], _Th4_1),
        al_cons(['v-mov', 3, 23], _Th5_1)
    end,
    A3 = begin
        _Th1_2 = xa_a64ae_sha512_drounds(A2, 0),
        _Th2_2 = al_cons(['v-add', d2, 20, 20, 0], _Th1_2),
        _Th3_2 = al_cons(['v-add', d2, 21, 21, 1], _Th2_2),
        _Th4_2 = al_cons(['v-add', d2, 22, 22, 2], _Th3_2),
        _Th5_2 = al_cons(['v-add', d2, 23, 23, 3], _Th4_2),
        _Th6_1 = al_cons(['sub-i', 2, 2, 1], _Th5_2),
        _Th7 = al_cons([cbnz, 2, ".La_sha512_blk"], _Th6_1),
        _Th8 = al_cons(['str-q', 20, 0, 0], _Th7),
        _Th9 = al_cons(['str-q', 21, 0, 16], _Th8),
        _Th10 = al_cons(['str-q', 22, 0, 32], _Th9),
        al_cons(['str-q', 23, 0, 48], _Th10)
    end,
    lists:reverse(begin
    _Th1_3 = xa_a64ae_zero_vregs(
        A3,
        [0, 1, 2, 3, 4, 5, 6, 7, 16, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31]
    ),
    _Th2_3 = al_cons([movz, 0, 1, 0], _Th1_3),
    _Th3_3 = al_cons(['str-x', 31, 28, 224], _Th2_3),
    al_cons([ret], _Th3_3)
end).

%% Add flags for each required AT_HWCAP bit, stopping at the first missing bit.
% local
xa_a64ae_cap_flags(Caps, RetLbl, Acc) ->
    case (Caps =:= nil orelse Caps =:= []) of
        true -> Acc;
        false ->
            xa_a64ae_cap_flags(
                al_cdr(Caps),
                RetLbl,
                [[movz, 0, al_nth(1, al_car(Caps)), 0] | al_cons([tbz, 11, caar(Caps), RetLbl], Acc)]
            )
    end.

%% Emit a Linux feature probe with an exact environment override. An embedding without saved envp stays portable.
% local
xa_a64ae_cap_probe(Lbl, Env, Caps) ->
    A0 = xa_a64ae_stack_str([['sub-i', 31, 31, 32] | [[lbl, Lbl]]], Env, 0),
    P = (".La_" ++ Lbl),
    EnvLbl = (P ++ "_env"),
    CmpLbl = (P ++ "_cmp"),
    AuxLbl = (P ++ "_aux"),
    RetLbl = (P ++ "_ret"),
    lists:reverse(begin
    _Th1 = A0,
    _Th2 = al_cons(['adr-lbl', 9, "rt_cli_envp"], _Th1),
    _Th3 = al_cons(['ldr-x', 9, 9, 0], _Th2),
    _Th4 = al_cons([movz, 0, 1, 0], _Th3),
    _Th5 = al_cons([cbz, 9, RetLbl], _Th4),
    _Th6 = al_cons([lbl, EnvLbl], _Th5),
    _Th7 = al_cons(['ldr-x', 10, 9, 0], _Th6),
    _Th8 = al_cons(['add-i', 9, 9, 8], _Th7),
    _Th9 = al_cons([cbz, 10, AuxLbl], _Th8),
    _Th10 = al_cons([movz, 11, 0, 0], _Th9),
    _Th11 = al_cons([lbl, CmpLbl], _Th10),
    _Th12 = al_cons(['ldr-b', 12, 10, 0], _Th11),
    _Th13 = al_cons(['ldr-rb', 13, 31, 11, 0], _Th12),
    _Th14 = al_cons(['cmp-r', 12, 13], _Th13),
    _Th15 = al_cons([bcond, "ne", EnvLbl], _Th14),
    _Th16 = al_cons([cbz, 13, RetLbl], _Th15),
    _Th17 = al_cons(['add-i', 10, 10, 1], _Th16),
    _Th18 = al_cons(['add-i', 11, 11, 1], _Th17),
    _Th19 = al_cons(['cmp-i', 11, (1 + al_len(Env))], _Th18),
    _Th20 = al_cons([bcond, "lo", CmpLbl], _Th19),
    _Th21 = al_cons([b, RetLbl], _Th20),
    _Th22 = al_cons([lbl, AuxLbl], _Th21),
    _Th23 = al_cons(['ldr-x', 10, 9, 0], _Th22),
    _Th24 = al_cons(['ldr-x', 11, 9, 8], _Th23),
    _Th25 = al_cons(['add-i', 9, 9, 16], _Th24),
    _Th26 = al_cons([cbz, 10, RetLbl], _Th25),
    _Th27 = al_cons(['cmp-i', 10, 16], _Th26),
    _Th28 = al_cons([bcond, "ne", AuxLbl], _Th27),
    _Th29 = xa_a64ae_cap_flags(Caps, RetLbl, _Th28),
    _Th30 = al_cons([lbl, RetLbl], _Th29),
    _Th31 = al_cons(['add-i', 31, 31, 32], _Th30),
    _Th32 = al_cons(['str-x', 31, 28, 224], _Th31),
    al_cons([ret], _Th32)
end).

%% Load or store the 25 lanes as individual 64-bit words, without reaching past the 200-byte state.
% local
xa_a64kk_lanes(Acc, Op, I) ->
    case (I == 25) of
        true -> Acc;
        false -> xa_a64kk_lanes(al_cons([Op, I, 0, (8 * I)], Acc), Op, (I + 1))
    end.

%% Compute all five original column parities before changing any state lane.
% local
xa_a64kk_parity(Acc, X) ->
    case (X == 5) of
        true -> Acc;
        false ->
            C = (25 + X),
            xa_a64kk_parity(
                begin
                    _Th1 = Acc,
                    _Th2 = al_cons(['v-eor3', C, X, (X + 5), (X + 10)], _Th1),
                    al_cons(['v-eor3', C, C, (X + 15), (X + 20)], _Th2)
                end,
                (X + 1)
            )
    end.

%% XOR theta's column adjustment into each of the five lanes of the column.
% local
xa_a64kk_xor_column(Acc, I) ->
    case (I >= 25) of
        true -> Acc;
        false -> xa_a64kk_xor_column(al_cons(['v-eor', I, I, 30], Acc), (I + 5))
    end.

%% Apply theta to each column with D[x] = C[x-1] ^ rotl(C[x+1], 1).
% local
xa_a64kk_theta(Acc, X) ->
    case (X == 5) of
        true -> Acc;
        false ->
            A0 = al_cons(['v-rax1', 30, (25 + al_mod((X + 4), 5)), (25 + al_mod((X + 1), 5))], Acc),
            xa_a64kk_theta(xa_a64kk_xor_column(A0, X), (X + 1))
    end.

%% Walk the single 24-lane pi cycle backwards, so the source still holds its original value. Lane 0 is fixed;
%% lane 1 was saved in v30 before it was overwritten on the first iteration.
% local
xa_a64kk_rhopi(Acc, Dst, Rho) ->
    Y = al_mod(Dst, 5),
    X = al_mod((75 + (3 * (al_wrap(al_div((Dst - Y), 5)) - (3 * Y)))), 5),
    Src = (X + (5 * Y)),
    A0 = al_cons([
    'v-xar',
    Dst,
    case (Src == 1) of
        true -> 30;
        false -> Src
    end,
    31,
    (64 - al_nth(Src, Rho))
], Acc),
    case (Src == 1) of
        true -> A0;
        false -> xa_a64kk_rhopi(A0, Src, Rho)
    end.

%% Update chi one row at a time, saving its first two lanes for the wraparound operands.
% local
xa_a64kk_chi(Acc, I) ->
    case (I == 25) of
        true -> Acc;
        false ->
            X = al_mod(I, 5),
            A0 = case (X == 0) of
                true ->
                    _Th1 = Acc,
                    _Th2 = al_cons(['v-mov', 25, I], _Th1),
                    al_cons(['v-mov', 26, (I + 1)], _Th2);
                false -> Acc
            end,
            B1 = case (X == 4) of
                true -> 25;
                false -> (I + 1)
            end,
            B2 = case (X == 3) of
                true -> 25;
                false -> case (X == 4) of
                    true -> 26;
                    false -> (I + 2)
                end
            end,
            xa_a64kk_chi(al_cons(['v-bcax', I, I, B2, B1], A0), (I + 1))
    end.

%% Emit a constant-time 24-round Keccak permutation for rt_keccak1x_hw(stp, round-constants).
% local
xa_a64kk_ir(Lbl) ->
    A0 = begin
        _Th1 = [[lbl, Lbl]],
        _Th2 = al_cons(['sub-i', 31, 31, 64], _Th1),
        _Th3 = al_cons(['stp-d-off', 8, 9, 31, 0], _Th2),
        _Th4 = al_cons(['stp-d-off', 10, 11, 31, 2], _Th3),
        _Th5 = al_cons(['stp-d-off', 12, 13, 31, 4], _Th4),
        al_cons(['stp-d-off', 14, 15, 31, 6], _Th5)
    end,
    A1 = begin
        _Th1_1 = xa_a64kk_lanes(A0, 'ldr-d', 0),
        _Th2_1 = al_cons([movz, 2, 24, 0], _Th1_1),
        _Th3_1 = al_cons(['v-movi0', 31], _Th2_1),
        al_cons([lbl, ".La_keccak_round"], _Th3_1)
    end,
    A2 = al_cons(['v-mov', 30, 1], xa_a64kk_theta(xa_a64kk_parity(A1, 0), 0)),
    A3 = begin
        _Th1_2 = xa_a64kk_chi(xa_a64kk_rhopi(A2, 1, xa_air_rt_w1d_kk_rho()), 0),
        _Th2_2 = al_cons(['ldr-d', 30, 1, 0], _Th1_2),
        _Th3_2 = al_cons(['v-eor', 0, 0, 30], _Th2_2),
        _Th4_1 = al_cons(['add-i', 1, 1, 8], _Th3_2),
        _Th5_1 = al_cons(['sub-i', 2, 2, 1], _Th4_1),
        al_cons([cbnz, 2, ".La_keccak_round"], _Th5_1)
    end,
    lists:reverse(begin
    _Th1_3 = xa_a64ae_wipe_all_vregs(xa_a64kk_lanes(A3, 'str-d', 0)),
    _Th2_3 = al_cons(['ldp-d-off', 8, 9, 31, 0], _Th1_3),
    _Th3_3 = al_cons(['ldp-d-off', 10, 11, 31, 2], _Th2_3),
    _Th4_2 = al_cons(['ldp-d-off', 12, 13, 31, 4], _Th3_3),
    _Th5_2 = al_cons(['ldp-d-off', 14, 15, 31, 6], _Th4_2),
    _Th6 = al_cons(['str-q', 0, 31, 0], _Th5_2),
    _Th7 = al_cons(['str-q', 0, 31, 16], _Th6),
    _Th8 = al_cons(['str-q', 0, 31, 32], _Th7),
    _Th9 = al_cons(['str-q', 0, 31, 48], _Th8),
    _Th10 = al_cons(['add-i', 31, 31, 64], _Th9),
    _Th11 = al_cons([movz, 0, 1, 0], _Th10),
    _Th12 = al_cons(['str-x', 31, 28, 224], _Th11),
    al_cons([ret], _Th12)
end).

%% Form the low 64 bits of each product from the low product and the two cross products.
% local
xa_a64pq_mul(D, A, B, Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons(['v-rev64-s4', 16, B], _Th1),
    _Th3 = al_cons(['v-mul', s4, 16, A, 16], _Th2),
    _Th4 = al_cons(['v-addp-s4', 16, 16, 16], _Th3),
    _Th5 = al_cons(['v-uzp1-s4', 17, A, A], _Th4),
    _Th6 = al_cons(['v-uzp1-s4', 18, B, B], _Th5),
    _Th7 = al_cons(['v-umull-s2', D, 17, 18], _Th6),
    _Th8 = al_cons(['v-shll-s2', 16, 16], _Th7),
    al_cons(['v-add', d2, D, D, 16], _Th8).

%% Emit a signed right shift, optionally wrapping its input to a signed 61-bit fixnum first.
% local
xa_a64pq_shift(D, Src, Sh, Wrap, Acc) ->
    case al_truthy(Wrap) of
        true ->
            _Th1 = Acc,
            _Th2 = al_cons(['v-shl-d2', D, Src, 3], _Th1),
            al_cons(['v-sshr', d2, D, D, (Sh + 3)], _Th2);
        false -> al_cons(['v-sshr', d2, D, Src, Sh], Acc)
    end.

%% Emit Montgomery reduction using q in v21.2s and the low-word inverse in v22.2s.
% local
xa_a64pq_mont(D, Src, Kem, Wrap, Acc) ->
    A0 = begin
        _Th1 = Acc,
        _Th2 = al_cons(['v-uzp1-s4', 16, Src, Src], _Th1),
        al_cons(['v-mul', s2, 16, 16, 22], _Th2)
    end,
    A1 = case al_truthy(Kem) of
        true ->
            _Th1_1 = A0,
            _Th2_1 = al_cons(['v-shl-s2', 16, 16, 16], _Th1_1),
            al_cons(['v-sshr', s2, 16, 16, 16], _Th2_1);
        false -> A0
    end,
    xa_a64pq_shift(
        D,
        D,
        case al_truthy(Kem) of
            true -> 16;
            false -> 32
        end,
        Wrap,
        begin
            _Th1_2 = A1,
            _Th2_2 = al_cons(['v-smull-s2', 16, 16, 21], _Th1_2),
            al_cons(['v-sub', d2, D, Src, 16], _Th2_2)
        end
    ).

%% Broadcast a nonnegative 32-bit constant through x12.
% local
xa_a64pq_const(Arr, Vd, N, Acc) ->
    A0 = al_cons([movz, 12, (N band 65535), 0], Acc),
    al_cons(['v-dup-gpr', Arr, Vd, 12], case (N > 65535) of
    true -> al_cons([movk, 12, (N bsr 16), 1], A0);
    false -> A0
end).

%% Set up the modulus, Montgomery inverse and rounded reduction constants.
% local
xa_a64pq_constants(Kem, Acc) ->
    Q = case al_truthy(Kem) of
        true -> 3329;
        false -> 8380417
    end,
    _Th1 = Acc,
    _Th2 = xa_a64pq_const(d2, 20, Q, _Th1),
    _Th3 = al_cons(['v-dup-gpr', s2, 21, 12], _Th2),
    _Th4 = xa_a64pq_const(
        s2,
        22,
        case al_truthy(Kem) of
            true -> 62209;
            false -> 58728449
        end,
        _Th3
    ),
    xa_a64pq_const(
        d2,
        23,
        case al_truthy(Kem) of
            true -> 33554432;
            false -> 4194304
        end,
        _Th4
    ).

%% Emit ML-DSA reduce32 or ML-KEM Barrett on d. Wrapped reduce32 is used by pqmul.
% local
xa_a64pq_reduce(D, Kem, Wrap, Acc) ->
    A0 = case al_truthy(Kem) of
        true -> xa_a64pq_mul(19, D, 24, Acc);
        false -> al_cons(['v-mov', 19, D], Acc)
    end,
    A1 = begin
        _Th1 = A0,
        _Th2 = al_cons(['v-add', d2, 19, 19, 23], _Th1),
        _Th3 = xa_a64pq_shift(
            19,
            19,
            case al_truthy(Kem) of
                true -> 26;
                false -> 23
            end,
            Wrap,
            _Th2
        ),
        _Th4 = xa_a64pq_mul(19, 19, 20, _Th3),
        al_cons(['v-sub', d2, D, D, 19], _Th4)
    end,
    case al_truthy(Wrap) of
        true -> xa_a64pq_shift(D, D, 0, true, A1);
        false -> A1
    end.

%% Emit one butterfly on v0, v1 using the broadcast twiddle in v25.
%% The two ML-KEM inverse layers that reduce their sum are selected by public step.
% local
xa_a64pq_butterfly(P, Kem, Inv, Acc) ->
    case al_truthy(Inv) of
        true ->
            A0 = begin
                _Th1 = Acc,
                _Th2 = al_cons(['v-add', d2, 2, 0, 1], _Th1),
                _Th3 = al_cons(case al_truthy(Kem) of
    true -> ['v-sub', d2, 1, 1, 0];
    false -> ['v-sub', d2, 1, 0, 1]
end, _Th2),
                _Th4 = xa_a64pq_mul(1, 1, 25, _Th3),
                xa_a64pq_mont(1, 1, Kem, nil, _Th4)
            end,
            A1 = case al_truthy(Kem) of
                true ->
                    _Th1_1 = A0,
                    _Th2_1 = al_cons(['cmp-i', 3, 64], _Th1_1),
                    _Th3_1 = al_cons([bcond, "eq", (P ++ "red")], _Th2_1),
                    _Th4_1 = al_cons(['cmp-i', 3, 256], _Th3_1),
                    _Th5 = al_cons([bcond, "ne", (P ++ "sum")], _Th4_1),
                    al_cons([lbl, (P ++ "red")], _Th5);
                false -> A0
            end,
            _Th1_2 = A1,
            _Th2_2 = xa_a64pq_reduce(2, Kem, nil, _Th1_2),
            _Th3_2 = al_cons([lbl, (P ++ "sum")], _Th2_2),
            al_cons(['v-mov', 0, 2], _Th3_2);
        false ->
            A0_1 = begin
                _Th1_3 = Acc,
                _Th2_3 = xa_a64pq_mul(1, 1, 25, _Th1_3),
                _Th3_3 = xa_a64pq_mont(1, 1, Kem, nil, _Th2_3),
                _Th4_2 = al_cons(['v-sub', d2, 2, 0, 1], _Th3_3),
                _Th5_1 = al_cons(['v-add', d2, 0, 0, 1], _Th4_2),
                al_cons(['v-mov', 1, 2], _Th5_1)
            end,
            case al_truthy(Kem) of
                true -> A0_1;
                false ->
                    _Th1_4 = A0_1,
                    _Th2_4 = xa_a64pq_reduce(0, nil, nil, _Th1_4),
                    xa_a64pq_reduce(1, nil, nil, _Th2_4)
            end
    end.

%% Load or store the two butterfly sides. ML-DSA's step 1 uses one lane from each side.
% local
xa_a64pq_ntt_io(P, Kem, Store, Acc) ->
    Qop = case al_truthy(Store) of
        true -> 'str-q';
        false -> 'ldr-q'
    end,
    Dop = case al_truthy(Store) of
        true -> 'str-d';
        false -> 'ldr-d'
    end,
    Wide = (P ++ case al_truthy(Store) of
    true -> "storeq";
    false -> "loadq"
end),
    End = (P ++ case al_truthy(Store) of
    true -> "stored";
    false -> "loadd"
end),
    A0 = case al_truthy(Kem) of
        true -> Acc;
        false ->
            _Th1 = Acc,
            _Th2 = al_cons(['cmp-i', 3, 8], _Th1),
            _Th3 = al_cons([bcond, "ne", Wide], _Th2),
            _Th4 = al_cons([Dop, 0, 4, 0], _Th3),
            _Th5 = al_cons([Dop, 1, 5, 0], _Th4),
            _Th6 = al_cons([b, End], _Th5),
            al_cons([lbl, Wide], _Th6)
    end,
    _Th1_1 = A0,
    _Th2_1 = al_cons([Qop, 0, 4, 0], _Th1_1),
    _Th3_1 = al_cons([Qop, 1, 5, 0], _Th2_1),
    al_cons([lbl, End], _Th3_1).

%% Emit the public layer, block and butterfly loops for one transform.
%% x3 is step in bytes, x4/x5 walk each block, x6 is the lower half's end and x9 walks zetas.
% local
xa_a64pq_ntt_layers(P, Kem, Inv, Acc) ->
    A0 = begin
        _Th1 = Acc,
        _Th2 = al_cons(['add-i', 7, 0, 2048], _Th1),
        _Th3 = al_cons([
    movz,
    3,
    case al_truthy(Inv) of
        true ->
            case al_truthy(Kem) of
                true -> 16;
                false -> 8
            end;
        false -> 1024
    end,
    0
], _Th2),
        _Th4 = al_cons(case al_truthy(Inv) of
    true ->
        [
            movz,
            10,
            case al_truthy(Kem) of
                true -> 127;
                false -> 255
            end,
            0
        ];
    false -> ['add-i', 9, 2, 4]
end, _Th3),
        _Th5 = al_cons([lbl, (P ++ "layer")], _Th4),
        _Th6 = al_cons(['mov-rr', 4, 0], _Th5),
        al_cons([movz, 11, 16, 0], _Th6)
    end,
    A1 = case al_truthy(Kem) of
        true -> A0;
        false ->
            _Th1_1 = A0,
            _Th2_1 = al_cons(['cmp-i', 3, 8], _Th1_1),
            _Th3_1 = al_cons([bcond, "ne", (P ++ "stride")], _Th2_1),
            _Th4_1 = al_cons([movz, 11, 8, 0], _Th3_1),
            al_cons([lbl, (P ++ "stride")], _Th4_1)
    end,
    A2 = case al_truthy(Inv) of
        true -> al_cons(['add-r-lsl', 9, 2, 10, 2], A1);
        false -> A1
    end,
    A3 = begin
        _Th1_2 = A2,
        _Th2_2 = al_cons([lbl, (P ++ "block")], _Th1_2),
        _Th3_2 = al_cons(['add-r', 5, 4, 3], _Th2_2),
        _Th4_2 = al_cons(['mov-rr', 6, 5], _Th3_2),
        _Th5_1 = al_cons(['ldrsw-x', 12, 9, 0], _Th4_2),
        al_cons(case al_truthy(Inv) of
    true -> ['sub-i', 9, 9, 4];
    false -> ['add-i', 9, 9, 4]
end, _Th5_1)
    end,
    A4 = case (al_truthy(Inv) andalso (not al_truthy(Kem))) of
        true -> al_cons(['neg-r', 12, 12], A3);
        false -> A3
    end,
    A5 = begin
        _Th1_3 = A4,
        _Th2_3 = al_cons(['v-dup-gpr', d2, 25, 12], _Th1_3),
        _Th3_3 = al_cons([lbl, (P ++ "pair")], _Th2_3),
        _Th4_3 = xa_a64pq_ntt_io(P, Kem, nil, _Th3_3),
        _Th5_2 = xa_a64pq_butterfly(P, Kem, Inv, _Th4_3),
        _Th6_1 = xa_a64pq_ntt_io(P, Kem, true, _Th5_2),
        _Th7 = al_cons(['add-r', 4, 4, 11], _Th6_1),
        _Th8 = al_cons(['add-r', 5, 5, 11], _Th7),
        _Th9 = al_cons(['cmp-r', 4, 6], _Th8),
        _Th10 = al_cons([bcond, "ne", (P ++ "pair")], _Th9),
        _Th11 = al_cons(['mov-rr', 4, 5], _Th10),
        _Th12 = al_cons(['cmp-r', 4, 7], _Th11),
        al_cons([bcond, "ne", (P ++ "block")], _Th12)
    end,
    case al_truthy(Inv) of
        true ->
            _Th1_4 = A5,
            _Th2_4 = al_cons([ubfm, 10, 10, 1, 63], _Th1_4),
            _Th3_4 = al_cons(['add-r', 3, 3, 3], _Th2_4),
            _Th4_4 = al_cons([
    'cmp-i',
    3,
    case al_truthy(Kem) of
        true -> 1024;
        false -> 2048
    end
], _Th3_4),
            al_cons([bcond, "ne", (P ++ "layer")], _Th4_4);
        false ->
            _Th1_5 = A5,
            _Th2_5 = al_cons([ubfm, 3, 3, 1, 63], _Th1_5),
            _Th3_5 = al_cons([
    'cmp-i',
    3,
    case al_truthy(Kem) of
        true -> 16;
        false -> 8
    end
], _Th2_5),
            al_cons([bcond, "hs", (P ++ "layer")], _Th3_5)
    end.

%% Finish the ML-KEM inverse with layer 128 fused with its two Montgomery scales.
% local
xa_a64pq_kem_inv_final(Acc, P) ->
    _Th1 = Acc,
    _Th2 = xa_a64pq_const(d2, 25, 1441, _Th1),
    _Th3 = xa_a64pq_const(d2, 26, 1397, _Th2),
    _Th4 = al_cons(['mov-rr', 4, 0], _Th3),
    _Th5 = al_cons(['add-i', 5, 0, 1024], _Th4),
    _Th6 = al_cons(['mov-rr', 6, 5], _Th5),
    _Th7 = al_cons([lbl, (P ++ "scale")], _Th6),
    _Th8 = al_cons(['ldr-q', 0, 4, 0], _Th7),
    _Th9 = al_cons(['ldr-q', 1, 5, 0], _Th8),
    _Th10 = al_cons(['v-add', d2, 2, 0, 1], _Th9),
    _Th11 = al_cons(['v-sub', d2, 1, 1, 0], _Th10),
    _Th12 = xa_a64pq_mul(0, 2, 25, _Th11),
    _Th13 = xa_a64pq_mul(1, 1, 26, _Th12),
    _Th14 = xa_a64pq_mont(0, 0, true, nil, _Th13),
    _Th15 = xa_a64pq_mont(1, 1, true, nil, _Th14),
    _Th16 = al_cons(['str-q', 0, 4, 0], _Th15),
    _Th17 = al_cons(['str-q', 1, 5, 0], _Th16),
    _Th18 = al_cons(['add-i', 4, 4, 16], _Th17),
    _Th19 = al_cons(['add-i', 5, 5, 16], _Th18),
    _Th20 = al_cons(['cmp-r', 4, 6], _Th19),
    al_cons([bcond, "ne", (P ++ "scale")], _Th20).

%% Finish the remaining modes with the scalar routine's last reduction/scale and fixnum normalization.
% local
xa_a64pq_ntt_final(P, Kem, Inv, Acc) ->
    case (al_truthy(Kem) andalso al_truthy(Inv)) of
        true -> xa_a64pq_kem_inv_final(Acc, P);
        false ->
            A0 = case al_truthy(Inv) of
                true -> xa_a64pq_const(d2, 25, 41978, Acc);
                false -> Acc
            end,
            A1 = begin
                _Th1 = A0,
                _Th2 = al_cons(['mov-rr', 4, 0], _Th1),
                _Th3 = al_cons([lbl, (P ++ "scale")], _Th2),
                al_cons(['ldr-q', 0, 4, 0], _Th3)
            end,
            A2 = case al_truthy(Inv) of
                true -> _Th1_1 = A1,
                _Th2_1 = xa_a64pq_mul(0, 0, 25, _Th1_1),
                xa_a64pq_mont(0, 0, nil, nil, _Th2_1);
                false -> case al_truthy(Kem) of
                    true -> xa_a64pq_reduce(0, true, nil, A1);
                    false -> A1
                end
            end,
            _Th1_2 = A2,
            _Th2_2 = xa_a64pq_shift(0, 0, 0, true, _Th1_2),
            _Th3_1 = al_cons(['str-q', 0, 4, 0], _Th2_2),
            _Th4 = al_cons(['add-i', 4, 4, 16], _Th3_1),
            _Th5 = al_cons(['cmp-r', 4, 7], _Th4),
            al_cons([bcond, "ne", (P ++ "scale")], _Th5)
    end.

%% Emit one NTT mode and share register clearing and return across all four modes.
% local
xa_a64pq_ntt_mode(P, Kem, Inv, Acc) ->
    A0 = xa_a64pq_constants(Kem, al_cons([lbl, P], Acc)),
    A1 = case al_truthy(Kem) of
        true -> xa_a64pq_const(d2, 24, 20159, A0);
        false -> A0
    end,
    _Th1 = A1,
    _Th2 = xa_a64pq_ntt_layers(P, Kem, Inv, _Th1),
    _Th3 = xa_a64pq_ntt_final(P, Kem, Inv, _Th2),
    al_cons([b, ".La_pqn_done"], _Th3).

%% Clear the vector registers that held polynomial data before returning.
% local
xa_a64pq_clear(Regs, Acc) ->
    xa_a64ae_zero_vregs(Acc, Regs).

%% Emit rt_ntt_avx2 (vp, mode, zetas, x86_aux) -> 1 for a validated mode 0..3.
% local
xa_a64pq_ntt_ir(Lbl) ->
    lists:reverse(begin
    _Th1 = [[lbl, Lbl]],
    _Th2 = al_cons([cbz, 1, ".La_pqn_df"], _Th1),
    _Th3 = al_cons(['cmp-i', 1, 1], _Th2),
    _Th4 = al_cons([bcond, "eq", ".La_pqn_di"], _Th3),
    _Th5 = al_cons(['cmp-i', 1, 2], _Th4),
    _Th6 = al_cons([bcond, "eq", ".La_pqn_kf"], _Th5),
    _Th7 = al_cons([b, ".La_pqn_ki"], _Th6),
    _Th8 = xa_a64pq_ntt_mode(".La_pqn_df", nil, nil, _Th7),
    _Th9 = xa_a64pq_ntt_mode(".La_pqn_di", nil, true, _Th8),
    _Th10 = xa_a64pq_ntt_mode(".La_pqn_kf", true, nil, _Th9),
    _Th11 = xa_a64pq_ntt_mode(".La_pqn_ki", true, true, _Th10),
    _Th12 = al_cons([lbl, ".La_pqn_done"], _Th11),
    _Th13 = xa_a64pq_clear([0, 1, 2, 16, 17, 18, 19, 25], _Th12),
    _Th14 = al_cons([movz, 0, 1, 0], _Th13),
    _Th15 = al_cons(['str-x', 31, 28, 224], _Th14),
    al_cons([ret], _Th15)
end).

%% Emit ML-DSA pointwise multiplication, optionally accumulating with reduce32.
%% Offsets are traversed in increasing order as in the portable runtime.
% local
xa_a64pq_mul_dsa(Acc) ->
    _Th1 = Acc,
    _Th2 = xa_a64pq_constants(nil, _Th1),
    _Th3 = al_cons(['add-i', 6, 0, 2048], _Th2),
    _Th4 = al_cons([lbl, ".La_pqm_dsa"], _Th3),
    _Th5 = al_cons(['ldr-q', 0, 1, 0], _Th4),
    _Th6 = al_cons(['ldr-q', 1, 2, 0], _Th5),
    _Th7 = xa_a64pq_mul(0, 0, 1, _Th6),
    _Th8 = xa_a64pq_mont(0, 0, nil, true, _Th7),
    _Th9 = al_cons([cbz, 3, ".La_pqm_store"], _Th8),
    _Th10 = al_cons(['ldr-q', 1, 0, 0], _Th9),
    _Th11 = al_cons(['v-add', d2, 0, 0, 1], _Th10),
    _Th12 = xa_a64pq_reduce(0, nil, true, _Th11),
    _Th13 = al_cons([lbl, ".La_pqm_store"], _Th12),
    _Th14 = al_cons(['str-q', 0, 0, 0], _Th13),
    _Th15 = al_cons(['add-i', 0, 0, 16], _Th14),
    _Th16 = al_cons(['add-i', 1, 1, 16], _Th15),
    _Th17 = al_cons(['add-i', 2, 2, 16], _Th16),
    _Th18 = al_cons(['cmp-r', 0, 6], _Th17),
    _Th19 = al_cons([bcond, "ne", ".La_pqm_dsa"], _Th18),
    al_cons([b, ".La_pqm_done"], _Th19).

%% Emit one ML-KEM coefficient pair at a time, summing products over the public term count first.
%% v4 holds S00/S11; v5 holds the two halves of S01 until their horizontal sum.
% local
xa_a64pq_mul_kem(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([lbl, ".La_pqm_kem"], _Th1),
    _Th3 = xa_a64pq_constants(true, _Th2),
    _Th4 = al_cons([ubfm, 3, 3, 2, 63], _Th3),
    _Th5 = al_cons(['add-i', 6, 0, 2048], _Th4),
    _Th6 = al_cons([lbl, ".La_pqm_pair"], _Th5),
    _Th7 = al_cons(['mov-rr', 7, 1], _Th6),
    _Th8 = al_cons(['mov-rr', 9, 2], _Th7),
    _Th9 = al_cons(['mov-rr', 10, 3], _Th8),
    _Th10 = al_cons(['v-movi0', 4], _Th9),
    _Th11 = al_cons(['v-movi0', 5], _Th10),
    _Th12 = al_cons([lbl, ".La_pqm_term"], _Th11),
    _Th13 = al_cons(['ldr-q', 0, 7, 0], _Th12),
    _Th14 = al_cons(['ldr-q', 1, 9, 0], _Th13),
    _Th15 = xa_a64pq_mul(2, 0, 1, _Th14),
    _Th16 = al_cons(['v-add', d2, 4, 4, 2], _Th15),
    _Th17 = al_cons(['v-ext', 1, 1, 1, 8], _Th16),
    _Th18 = xa_a64pq_mul(2, 0, 1, _Th17),
    _Th19 = al_cons(['v-add', d2, 5, 5, 2], _Th18),
    _Th20 = al_cons(['add-r', 7, 7, 4], _Th19),
    _Th21 = al_cons(['add-i', 9, 9, 2048], _Th20),
    _Th22 = al_cons(['sub-i', 10, 10, 1], _Th21),
    _Th23 = al_cons([cbnz, 10, ".La_pqm_term"], _Th22),
    _Th24 = al_cons(['ldrsw-x', 12, 5, 0], _Th23),
    _Th25 = al_cons(['v-dup-gpr', d2, 25, 12], _Th24),
    _Th26 = al_cons(['v-dup-elt', d2, 0, 4, 1], _Th25),
    _Th27 = xa_a64pq_mont(0, 0, true, true, _Th26),
    _Th28 = xa_a64pq_mul(0, 0, 25, _Th27),
    _Th29 = al_cons(['v-add', d2, 0, 0, 4], _Th28),
    _Th30 = al_cons(['v-ext', 1, 5, 5, 8], _Th29),
    _Th31 = al_cons(['v-add', d2, 1, 1, 5], _Th30),
    _Th32 = xa_a64pq_mont(0, 0, true, true, _Th31),
    _Th33 = xa_a64pq_mont(1, 1, true, true, _Th32),
    _Th34 = al_cons(['v-zip1-d', 0, 0, 1], _Th33),
    _Th35 = al_cons(['str-q', 0, 0, 0], _Th34),
    _Th36 = al_cons(['add-i', 0, 0, 16], _Th35),
    _Th37 = al_cons(['add-i', 1, 1, 16], _Th36),
    _Th38 = al_cons(['add-i', 2, 2, 16], _Th37),
    _Th39 = al_cons(['add-i', 5, 5, 8], _Th38),
    _Th40 = al_cons(['cmp-r', 0, 6], _Th39),
    al_cons([bcond, "ne", ".La_pqm_pair"], _Th40).

%% Emit rt_pqmul_avx2 (d, a, b, ctl, a_stride, signed_zetas) -> 1 for the validated spec.
% local
xa_a64pq_mul_ir(Lbl) ->
    lists:reverse(begin
    _Th1 = [[lbl, Lbl]],
    _Th2 = al_cons(['cmp-i', 3, 2], _Th1),
    _Th3 = al_cons([bcond, "hs", ".La_pqm_kem"], _Th2),
    _Th4 = xa_a64pq_mul_dsa(_Th3),
    _Th5 = xa_a64pq_mul_kem(_Th4),
    _Th6 = al_cons([lbl, ".La_pqm_done"], _Th5),
    _Th7 = xa_a64pq_clear([0, 1, 2, 4, 5, 16, 17, 18, 19, 25], _Th6),
    _Th8 = al_cons([movz, 0, 1, 0], _Th7),
    _Th9 = al_cons(['str-x', 31, 28, 224], _Th8),
    al_cons([ret], _Th9)
end).

%% Hand-written AArch64 IR for the `a64-aead-hw` runtime stub `fname`, labelled `lbl`; raises for unknown names.
xa_a64_aead_leaf_ir(Fname, Lbl) ->
    case (Fname =:= "rt_aead_hw_probe") of
        true -> xa_a64ae_cap_probe(Lbl, "ALIEN_NO_HW_AEAD=1", [[1, 65], [3, 65], [4, 67]]);
        false -> case (Fname =:= "rt_aead_aes128_ecb_hw") of
            true -> xa_a64ae_ecb_ir(Lbl);
            false -> case (Fname =:= "rt_aead_aes_ecb_hw") of
                true -> xa_a64ae_ecb_gen_ir(Lbl);
                false -> case (Fname =:= "rt_aead_aes128_cbcmac_hw") of
                    true -> xa_a64ae_cbcmac_ir(Lbl);
                    false -> case (Fname =:= "rt_aead_aes128_ctr_hw") of
                        true -> xa_a64ae_ctr_ir(Lbl);
                        false -> case (Fname =:= "rt_aead_aes128_gcm_hw") of
                            true -> xa_a64ae_gcm_ir(Lbl, 10, ".La_g128");
                            false -> case (Fname =:= "rt_aead_aes256_gcm_hw") of
                                true -> xa_a64ae_gcm_ir(Lbl, 14, ".La_g256");
                                false -> case (Fname =:= "rt_aead_chacha20_avx2") of
                                    true -> xa_a64cc_ir(Lbl);
                                    false -> case (Fname =:= "rt_sha512_hw_probe") of
                                        true -> xa_a64ae_cap_probe(Lbl, "ALIEN_NO_HW_SHA=1", [[21, 3]]);
                                        false -> case (Fname =:= "rt_pqc_hw_probe") of
                                            true -> xa_a64ae_cap_probe(Lbl, "ALIEN_NO_HW_PQC=1", [[1, 3], [17, 7]]);
                                            false -> case (Fname =:= "rt_keccak1x_hw") of
                                                true -> xa_a64kk_ir(Lbl);
                                                false -> case (Fname =:= "rt_ntt_avx2") of
                                                    true -> al_cons([lbl, "rt_ntt_a64"], xa_a64pq_ntt_ir(Lbl));
                                                    false -> case (Fname =:= "rt_pqmul_avx2") of
                                                        true -> al_cons([lbl, "rt_pqmul_a64"], xa_a64pq_mul_ir(Lbl));
                                                        false -> case (Fname =:= "rt_sha512_blocks_hw") of
                                                            true -> xa_a64ae_sha512_ir(Lbl);
                                                            false -> error(("xa-a64-aead-leaf-ir: unknown AEAD leaf " ++ Fname))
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

%% Materialize a 32-bit SHA-1 round constant (`lo` | `hi << 16`) broadcast across all 4S lanes of `vreg`.
% local
xa_a64_sha1_k(Acc, Vreg, Lo, Hi) ->
    _Th1 = Acc,
    _Th2 = al_cons([movz, 3, Lo, 0], _Th1),
    _Th3 = al_cons([movk, 3, Hi, 1], _Th2),
    al_cons(['v-dup-gpr', s4, Vreg, 3], _Th3).

%% Emit one 4-round ARMv8 SHA-1 group g (0..19) with inline SHA1SU0/SHA1SU1 schedule update onto reversed acc.
% local
xa_a64_sha1_group(Acc, G) ->
    M0 = (4 + (G band 3)),
    M1 = (4 + ((G + 1) band 3)),
    M2 = (4 + ((G + 2) band 3)),
    M3 = (4 + ((G + 3) band 3)),
    Kreg = (16 + al_div(G, 5)),
    ECur = case ((G band 1) == 0) of
        true -> 1;
        false -> 2
    end,
    ENxt = case ((G band 1) == 0) of
        true -> 2;
        false -> 1
    end,
    Op = case (G < 5) of
        true -> 'v-sha1c';
        false -> case (G < 10) of
            true -> 'v-sha1p';
            false -> case (G < 15) of
                true -> 'v-sha1m';
                false -> 'v-sha1p'
            end
        end
    end,
    A1 = begin
        _Th1 = Acc,
        _Th2 = al_cons(['v-add', s4, 3, M0, Kreg], _Th1),
        _Th3 = al_cons(['v-sha1h', ENxt, 0], _Th2),
        al_cons([Op, 0, ECur, 3], _Th3)
    end,
    case (G < 16) of
        true ->
            _Th1_1 = A1,
            _Th2_1 = al_cons(['v-sha1su0', M0, M1, M2], _Th1_1),
            al_cons(['v-sha1su1', M0, M3], _Th2_1);
        false -> A1
    end.

%% Tail-recursively emit all 20 4-round ARMv8 SHA-1 groups (rounds 0..79).
% local
xa_a64_sha1_groups(Acc, G) ->
    case (G >= 20) of
        true -> Acc;
        false -> xa_a64_sha1_groups(xa_a64_sha1_group(Acc, G), (G + 1))
    end.

%% Emit the frameless ARMv8.0-Crypto multi-block SHA-1 leaf at label `lbl`; zeroes scratch vector regs before ret.
xa_a64_sha1_hw_ir(Lbl) ->
    A0 = begin
        _Th1 = [[lbl, Lbl]],
        _Th2 = al_cons(['cmp-i', 2, 0], _Th1),
        al_cons([bcond, "le", ".La_sha1_done"], _Th2)
    end,
    A1 = xa_a64_sha1_k(
        xa_a64_sha1_k(
            xa_a64_sha1_k(xa_a64_sha1_k(A0, 16, 31129, 23170), 17, 60321, 28377),
            18,
            48348,
            36635
        ),
        19,
        49622,
        51810
    ),
    A2 = begin
        _Th1_1 = A1,
        _Th2_1 = al_cons([movz, 3, 0, 0], _Th1_1),
        _Th3 = al_cons(['ldr-q', 0, 0, 0], _Th2_1),
        _Th4 = al_cons(['ldr-s', 1, 0, 16], _Th3),
        _Th5 = al_cons([lbl, ".La_sha1_blk"], _Th4),
        _Th6 = al_cons(['v-mov', 20, 0], _Th5),
        _Th7 = al_cons(['v-mov', 21, 1], _Th6),
        _Th8 = al_cons(['ldr-q', 4, 1, 0], _Th7),
        _Th9 = al_cons(['v-rev32', 4, 4], _Th8),
        _Th10 = al_cons(['ldr-q', 5, 1, 16], _Th9),
        _Th11 = al_cons(['v-rev32', 5, 5], _Th10),
        _Th12 = al_cons(['ldr-q', 6, 1, 32], _Th11),
        _Th13 = al_cons(['v-rev32', 6, 6], _Th12),
        _Th14 = al_cons(['ldr-q', 7, 1, 48], _Th13),
        _Th15 = al_cons(['v-rev32', 7, 7], _Th14),
        al_cons(['add-i', 1, 1, 64], _Th15)
    end,
    A3 = begin
        _Th1_2 = xa_a64_sha1_groups(A2, 0),
        _Th2_2 = al_cons(['v-add', s4, 0, 0, 20], _Th1_2),
        _Th3_1 = al_cons(['v-add', s4, 1, 1, 21], _Th2_2),
        _Th4_1 = al_cons(['subs-i', 2, 2, 1], _Th3_1),
        _Th5_1 = al_cons([bcond, "ne", ".La_sha1_blk"], _Th4_1),
        _Th6_1 = al_cons(['str-q', 0, 0, 0], _Th5_1),
        al_cons(['str-s', 1, 0, 16], _Th6_1)
    end,
    lists:reverse(begin
    _Th1_3 = xa_a64ae_zero_vregs(A3, [0, 1, 2, 3, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21]),
    _Th2_3 = al_cons([lbl, ".La_sha1_done"], _Th1_3),
    al_cons([ret], _Th2_3)
end).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_div(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    Q = A div B,
    case (A rem B =/= 0) andalso ((A < 0) =/= (B < 0)) of
        true -> Q - 1;
        false -> Q
    end;
al_div(A, B) when is_float(A), is_float(B) ->
    A / B.

al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    M = A rem B,
    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of
        true -> M + B;
        false -> M
    end.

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

al_len(nil) -> 0;
al_len({al_vec, L}) -> length(L);
al_len(M) when is_map(M) -> map_size(M);
al_len(L) when is_list(L) -> length(L);
al_len(B) when is_binary(B) -> byte_size(B).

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

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

