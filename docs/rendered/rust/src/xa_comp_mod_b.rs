// [Alien pure view (rust) | 122 fns, 0 structs | 11 effectful]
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

/// Split a raw byte-string chunk in reverse code accumulator `cacc` into 1..6 byte packed fixnum chunks for `i64-vec`.
// local
fn xa_par_pack_str(s: Val, pos: Val, cacc: Val, rev_idx: Val, pk_fwd: Val, rels_fwd: Val) -> Val {
    if (pos <= 0) {
        xa_par_pack_cacc(cacc, rev_idx, pk_fwd, rels_fwd)
    } else {
        let k = (if (pos >= 6) { 6 } else { pos });
        let lo = al_wrap((pos - k));
        let w = xa_par_pack_str_word(s, lo, pos, 0, al_wrap((k << 56)));
        xa_par_pack_str(s, lo, cacc, al_wrap((rev_idx + 1)), cons(w, pk_fwd), rels_fwd)
    }
}

/// Pack a chunk's code accumulator into an `i64-vec` and indexed relocations (`!i64-vec` native, list fallback on Stage-0 VM).
pub fn xa_par_pack_cacc(cacc: Val, rev_idx: Val, pk_fwd: Val, rels_fwd: Val) -> Val {
    if ((rev_idx == 0) &&
        pk_fwd.is_none() &&
        rels_fwd.is_none() &&
        (!(al_eq(vec![0; (0) as usize], vec![0; (0) as usize])))) {
        let total = xa_par_count_cacc(cacc, 0);
        if (total == 0) {
            vec![0, vec![0; (0) as usize], None]
        } else {
            xa_par_fill_cacc(cacc, 0, al_wrap((total - 1)), vec![0; (total) as usize], None)
        }
    } else if cacc.is_none() {
        vec![rev_idx, pk_fwd.clone(), rels_fwd]
    } else {
        let el = head(cacc);
        if pairp(el) {
            xa_par_pack_cacc(tail(cacc), al_wrap((rev_idx + 1)), cons(0, pk_fwd), cons(cons(rev_idx, el), rels_fwd))
        } else if stringp(el) {
            xa_par_pack_str(el, el.len(), tail(cacc), rev_idx, pk_fwd, rels_fwd)
        } else {
            xa_par_pack_cacc(tail(cacc), al_wrap((rev_idx + 1)), cons(el, pk_fwd), rels_fwd)
        }
    }
}

/// Prepend `n` single-byte `nop` (0x90) instructions to 16-byte-align a parallel code chunk.
pub fn xa_push_nops(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_push_nops(al_wrap((n - 1)), cons(xa_pk1(144), acc))
    }
}

/// Unpack a worker's packed `i64-vec` and shift its relocations by `chunk-vbase` back into the master code accumulator.
pub fn xa_par_unpack_pvec(pvec: Val, idx: Val, plen: Val, last: Val, rels: Val, chunk_vbase: Val, acc: Val) -> Val {
    if (idx >= plen) {
        acc
    } else if ((!rels.is_none()) && (idx == al_wrap((last - head(head(rels)))))) {
        let el = tail(head(rels));
        let ref_ = cons(head(el), al_wrap((chunk_vbase + tail(el))));
        xa_par_unpack_pvec(pvec, al_wrap((idx + 1)), plen, last, tail(rels), chunk_vbase, cons(ref_, acc))
    } else {
        xa_par_unpack_pvec(pvec, al_wrap((idx + 1)), plen, last, rels, chunk_vbase, cons(al_vec_ref(pvec, idx), acc))
    }
}

/// Merge a worker's newly interned symbol/string/bignum entries into the master module intern table.
pub fn xa_par_merge_intern_map(ord: Val, tbl: Val) -> Val {
    if ord.is_none() {
        tbl
    } else {
        let it = head(ord);
        if (xa_sb_get(tail(it), tbl)).is_none() {
            xa_par_merge_intern_map(tail(ord), xa_sb_put(tail(it), head(it), tbl))
        } else {
            xa_par_merge_intern_map(tail(ord), tbl)
        }
    }
}

/// Push all elements of a vector onto the pre-interning traversal stack.
pub fn xa_par_push_vec(v: Val, idx: Val, acc: Val) -> Val {
    if (idx < 0) {
        acc
    } else {
        xa_par_push_vec(v, (idx - 1), cons(al_at(v, idx), acc))
    }
}

/// Pre-intern a `case` datum (string, bignum, or non-keyword symbol) into the master module before forking parallel workers.
pub fn xa_par_preintern_case_key(k: Val, mod_: Val) -> Val {
    if k.is_none() {
        mod_
    } else if stringp(k) {
        tail(xa_cmod_intern_str(k, mod_))
    } else if numberp(k) {
        if al_truthy(&(xa_fixnum_fits(k))) {
            mod_
        } else {
            tail(xa_cmod_intern_big(k.to_string(), mod_))
        }
    } else if symbolp(k) {
        let low = string_downcase(k.to_string());
        if (al_eq(k, true) || (low == "else") || (low == "otherwise") || (low == "default")) {
            mod_
        } else {
            tail(xa_cmod_intern_sym(low, mod_))
        }
    } else {
        mod_
    }
}

/// Pre-intern a list of `case` datums before parallel compilation.
pub fn xa_par_preintern_case_keys(ks: Val, mod_: Val) -> Val {
    if pairp(ks).is_none() {
        mod_
    } else {
        xa_par_preintern_case_keys(tail(ks), xa_par_preintern_case_key(head(ks), mod_))
    }
}

/// Pre-intern all datum keys of `case` clauses and push their clause bodies onto the pre-intern traversal stack.
pub fn xa_par_preintern_case_cls(cls: Val, mod_: Val, stk: Val) -> Val {
    if pairp(cls).is_none() {
        cons(mod_, stk)
    } else {
        let cl = head(cls);
        if pairp(cl) {
            let kh = head(cl);
            let m1 = if pairp(kh) {
                xa_par_preintern_case_keys(kh, mod_)
            } else {
                xa_par_preintern_case_key(kh, mod_)
            };
            xa_par_preintern_case_cls(tail(cls), m1, cons(tail(cl), stk))
        } else {
            xa_par_preintern_case_cls(tail(cls), mod_, stk)
        }
    }
}

/// Pre-intern one node directly along list spines, skipping symbol/fixnum heads with zero stack consing while
/// preserving exact left-to-right literal intern order.
pub fn xa_par_preintern_node(cur: Val, rem: Val, mod_: Val) -> Val {
    if pairp(cur) {
        let hd = head(cur);
        let tl = tail(cur);
        if al_eq(hd, sym("quote")) {
            let m1 = if pairp(tl) {
                {
                    let qv = head(tl);
                    if stringp(qv) {
                        tail(xa_cmod_intern_str(qv, mod_))
                    } else if numberp(qv) {
                        if al_truthy(&(xa_fixnum_fits(qv))) {
                            mod_
                        } else {
                            tail(xa_cmod_intern_big(qv.to_string(), mod_))
                        }
                    } else if (symbolp(qv) && (!qv.is_none()) && (!(al_eq(qv, true)))) {
                        tail(xa_cmod_intern_sym(qv.to_string(), mod_))
                    } else {
                        mod_
                    }
                }
            } else {
                mod_
            };
            if rem.is_none() {
                m1
            } else {
                xa_par_preintern_node(head(rem), tail(rem), m1)
            }
        } else if (al_eq(hd, sym("case")) && pairp(tl)) {
            let pr = xa_par_preintern_case_cls(tail(tl), mod_, cons(head(tl), rem));
            xa_par_preintern_loop(tail(pr), head(pr))
        } else if pairp(hd) {
            xa_par_preintern_node(hd, (if tl.is_none() { rem } else { cons(tl, rem) }), mod_)
        } else if (symbolp(hd) || hd.is_none()) {
            if (!tl.is_none()) {
                xa_par_preintern_node(tl, rem, mod_)
            } else if rem.is_none() {
                mod_
            } else {
                xa_par_preintern_node(head(rem), tail(rem), mod_)
            }
        } else if stringp(hd) {
            let m1 = tail(xa_cmod_intern_str(hd, mod_));
            if (!tl.is_none()) {
                xa_par_preintern_node(tl, rem, m1)
            } else if rem.is_none() {
                m1
            } else {
                xa_par_preintern_node(head(rem), tail(rem), m1)
            }
        } else if numberp(hd) {
            let m1 = if al_truthy(&(xa_fixnum_fits(hd))) {
                mod_
            } else {
                tail(xa_cmod_intern_big(hd.to_string(), mod_))
            };
            if (!tl.is_none()) {
                xa_par_preintern_node(tl, rem, m1)
            } else if rem.is_none() {
                m1
            } else {
                xa_par_preintern_node(head(rem), tail(rem), m1)
            }
        } else if vecp(hd) {
            xa_par_preintern_loop(xa_par_push_vec(hd, (hd.len() - 1), (if tl.is_none() { rem } else { cons(tl, rem) })), mod_)
        } else if (!tl.is_none()) {
            xa_par_preintern_node(tl, rem, mod_)
        } else if rem.is_none() {
            mod_
        } else {
            xa_par_preintern_node(head(rem), tail(rem), mod_)
        }
    } else if stringp(cur) {
        let m1 = tail(xa_cmod_intern_str(cur, mod_));
        if rem.is_none() {
            m1
        } else {
            xa_par_preintern_node(head(rem), tail(rem), m1)
        }
    } else if numberp(cur) {
        let m1 = if al_truthy(&(xa_fixnum_fits(cur))) {
            mod_
        } else {
            tail(xa_cmod_intern_big(cur.to_string(), mod_))
        };
        if rem.is_none() {
            m1
        } else {
            xa_par_preintern_node(head(rem), tail(rem), m1)
        }
    } else if vecp(cur) {
        xa_par_preintern_loop(xa_par_push_vec(cur, (cur.len() - 1), rem), mod_)
    } else if rem.is_none() {
        mod_
    } else {
        xa_par_preintern_node(head(rem), tail(rem), mod_)
    }
}

/// Visit literals in source order so parallel workers share the same pre-assigned IDs.
pub fn xa_par_preintern_loop(stk: Val, mod_: Val) -> Val {
    if stk.is_none() {
        mod_
    } else {
        xa_par_preintern_node(head(stk), tail(stk), mod_)
    }
}

/// Pre-intern literals across all module functions (including `--trace` wrappers) prior to 4-way parallel codegen.
pub fn xa_par_preintern_defuns(names: Val, mod_: Val) -> Val {
    if names.is_none() {
        mod_
    } else {
        let fname = head(names);
        let frec = tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod_)));
        let tr = xa_maybe_trace_fn(fname, nth(2, frec), nth(3, frec), mod_);
        xa_par_preintern_defuns(tail(names), xa_par_preintern_loop(vec![tail(tr)], mod_))
    }
}

/// Merge parallel worker chunk outputs in `[idx, end-idx)` (relocated code/vecs, labels, cold IR, interned literals, data) into the master module.
pub fn xa_par_merge_chunks_range(res_vec: Val, idx: Val, end_idx: Val, mod1b: Val, vbase: Val, pos: Val, gtbl: Val, acc: Val, cold: Val, syms: Val, symord: Val, strs: Val, strord: Val, bigs: Val, bigord: Val, quos: Val, data: Val, keep_vec_p: Val) -> Val {
    if (idx >= end_idx) {
        let mod2 = xa_cmod_upd(
            mod1b,
            _code,
            None,
            _cold,
            cold,
            _id,
            (xa_cmod_xcmid(mod1b) + ((end_idx + 1) * 10000000)),
            _lams,
            None,
            _syms,
            syms,
            _symord,
            symord,
            _strs,
            strs,
            _strord,
            strord,
            _bigs,
            bigs,
            _bigord,
            bigord,
            _quos,
            quos,
            _data,
            data
        );
        cons(mod2, vec![pos, gtbl, acc])
    } else {
        let cres = al_at(res_vec, idx);
        let cpos = nth(0, cres);
        let plen = nth(1, cres);
        let pvec = nth(2, cres);
        let rels = nth(3, cres);
        let sdefs = nth(4, cres);
        let cvbase = al_wrap((vbase + pos));
        let gtbl1 = xa_rt_bss_bind_labels(sdefs, cvbase, gtbl);
        let acc1 = if al_truthy(&(keep_vec_p)) {
            (if (plen == 0) { acc } else { cons(vec![pvec, plen, rels, cvbase], acc) })
        } else {
            xa_par_unpack_pvec(pvec, 0, plen, al_wrap((plen - 1)), rels, cvbase, acc)
        };
        let cold1 = xa_append_fast(nth(5, cres), cold);
        let csyms = nth(6, cres);
        let cstrs = nth(7, cres);
        let cbigs = nth(8, cres);
        let syms1 = xa_par_merge_intern_map(csyms, syms);
        let symord1 = xa_append_fast(csyms, symord);
        let strs1 = xa_par_merge_intern_map(cstrs, strs);
        let strord1 = xa_append_fast(cstrs, strord);
        let bigs1 = xa_par_merge_intern_map(cbigs, bigs);
        let bigord1 = xa_append_fast(cbigs, bigord);
        let quos1 = xa_append_fast(nth(9, cres), quos);
        let data1 = xa_append_fast(nth(10, cres), data);
        xa_par_merge_chunks_range(res_vec, al_wrap((idx + 1)), end_idx, xa_dws_merge_dbg_cmod(mod1b, cres, 11), vbase, al_wrap((pos + cpos)), gtbl1, acc1, cold1, syms1, symord1, strs1, strord1, bigs1, bigord1, quos1, data1, keep_vec_p)
    }
}

/// Merge all parallel worker chunk outputs in `res-vec` into the master module.
pub fn xa_par_merge_chunks_opts(res_vec: Val, idx: Val, mod1b: Val, vbase: Val, pos: Val, gtbl: Val, acc: Val, cold: Val, syms: Val, symord: Val, strs: Val, strord: Val, bigs: Val, bigord: Val, quos: Val, data: Val, keep_vec_p: Val) -> Val {
    xa_par_merge_chunks_range(res_vec, idx, res_vec.len(), mod1b, vbase, pos, gtbl, acc, cold, syms, symord, strs, strord, bigs, bigord, quos, data, keep_vec_p)
}

/// Whether `xa-o2-precheck-types-with` checks anything (it returns non-nil exactly then).
pub fn xa_o2_precheck_applies_p(mod_: Val) -> Val {
    (!(al_truthy(&(xa_cmod_no_typecheck_p(mod_))) ||
        al_truthy(&(xa_typ_table_empty_p(xa_cmod_typtbl(mod_))))))
}

/// Run a deferred frontend type check: `(o2pre mod mres)` (the `-O2` declared-type precheck) or `(gtyp names funs tops
/// ft2 st0 msets wlim)` (the generic checker over the pre-strip bodies). Both only validate, raising on a type error, so
/// this returns `t`.
pub fn xa_air_run_deferred_chk(chk: Val) -> Val {
    if chk.is_none() {
        true
    } else if al_eq(head(chk), sym("o2pre")) {
        let _m = xa_o2_precheck_types_with(nth(1, chk), nth(2, chk));
        true
    } else {
        let _g = xa_gtyp_check_mod_lim(
            nth(1, chk),
            nth(2, chk),
            nth(3, chk),
            nth(4, chk),
            nth(5, chk),
            nth(6, chk),
            nth(7, chk)
        );
        true
    }
}

/// Type-check declared annotations on the un-rewritten module before `-O2` transforms can simplify expressions away,
/// reusing precomputed `mres-tbl` entries during fixparam inference.
pub fn xa_o2_precheck_types_with(mod_: Val, mres_tbl: Val) -> Val {
    if (al_truthy(&(xa_cmod_no_typecheck_p(mod_))) ||
        al_truthy(&(xa_typ_table_empty_p(xa_cmod_typtbl(mod_))))) {
        None
    } else {
        xa_infer_types_mod_opts(xa_infer_fixparams_with(mod_, mres_tbl), true, None)
    }
}

/// Dispatch AArch64 W^X JIT compilation to the AIR AArch64 backend.
// !caps: (!jit !io !try)
pub fn xa_compile_air_a64_to_jit(forms: Val, symalist: Val, jitvbase: Val) -> Val {
    xa_be_a64_compile_jit(forms, symalist, jitvbase)
}

/// Dispatch sandboxed AArch64 W^X JIT compilation to the AIR AArch64 backend.
// !caps: !io
pub fn xa_compile_air_a64_to_jit_sandbox(forms0: Val, symalist: Val, jitvbase: Val, caps: Val) -> Val {
    xa_be_a64_compile_jit_sandbox(forms0, symalist, jitvbase, caps)
}

/// Dispatch x86-64 W^X JIT compilation to the AIR x86-64 backend.
// !caps: (!jit !io !try)
pub fn xa_compile_air_x64_to_jit(forms: Val, symalist: Val, jitvbase: Val) -> Val {
    xa_be_x64_compile_jit(forms, symalist, jitvbase)
}

/// Dispatch sandboxed x86-64 W^X JIT compilation to the AIR x86-64 backend.
// !caps: !io
pub fn xa_compile_air_x64_to_jit_sandbox(forms0: Val, symalist: Val, jitvbase: Val, caps: Val) -> Val {
    xa_be_x64_compile_jit_sandbox(forms0, symalist, jitvbase, caps)
}

/// Find the JIT host's runtime architecture marker in its `rt_jit_symtab` alist: `air-a64` (AArch64 takes precedence
/// if both markers are present), `air-x64`, or nil when the table carries neither marker. `xa-jit-sym-skip` with the
/// marker lengths 13 and 17 (mask 139264) jumps between the only entries a marker name could match.
pub fn xa_jit_host_kind(symalist: Val, air_x64_p: Val) -> Val {
    let c = xa_jit_sym_skip(symalist, 139264);
    if c.is_none() {
        if al_truthy(&(air_x64_p)) {
            sym("air-x64")
        } else {
            None
        }
    } else if (head(head(c)) == "__xa_arch_a64") {
        sym("air-a64")
    } else if (head(head(c)) == "__xa_arch_x64_air") {
        xa_jit_host_kind(tail(c), true)
    } else {
        xa_jit_host_kind(tail(c), air_x64_p)
    }
}

/// Embedded-stdlib functions a demand-compiled `--jit-aln` unit keeps as roots: every hook the whole-program JIT
/// shake keeps (`xa-shake-mod`), the variadic `apply` proper-list guard, and the AIR builds' hook-mask roots
/// (`xa-air-std-roots`), since lowering may call them by label; a root the program does not define is ignored.
pub fn xa_jit_aln_std_roots(mod_: Val, uforms: Val) -> Val {
    let aot = xa_air_std_roots(None, xa_air_needed_hook_mask(uforms, None, None), xa_cmod_trace_fn(mod_));
    cons(
        "xa-std-proper-list-p",
        cons(
            "xa-std-parse-lisp",
            cons(
                "xa-std-format-sexp",
                cons("xa-std-format-program", cons("xa-std-sort-keys", cons("xa-std-f64-parse", aot)))
            )
        )
    )
}

/// Restrict a fully checked JIT module to the functions reachable from `entry`, the top-level forms and the stdlib
/// roots (BFS over the call graph, as AIR builds shake); lowering and codegen then see only the kept functions.
pub fn xa_jit_aln_demand_shake(mod_: Val, uforms: Val, entry: Val) -> Val {
    let r0 = xa_shake_seed_names(xa_jit_aln_std_roots(mod_, uforms), xa_cmod_xcmfuns(mod_), None, None);
    xa_shake_mod_finish(mod_, vec![entry], r0)
}

/// True when the module declares an `extern-c` or `export-c` binding. The x86-64 JIT host links no FFI runtime, so such
/// a unit keeps the whole-program compile and fails exactly as it does, unreachable FFI calls included.
pub fn xa_jit_aln_ffi_p(mod_: Val) -> Val {
    let ffi = xa_cmod_ffi(mod_);
    (pairp(ffi) && ((!head(ffi).is_none()) || (!tail(ffi).is_none())))
}

/// Scan instructions `i..n-1` of one AIR block: nil on a `call.ext`/`call.ext.raw` (an FFI call the JIT cannot link),
/// else `need` extended with the name of every `call.rt` runtime target.
pub fn xa_jit_aln_scan_insts(insts: Val, i: Val, n: Val, need: Val) -> Val {
    if (i >= n) {
        need
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins);
        if ((op == "call.ext") || (op == "call.ext.raw")) {
            None
        } else if (op == "call.rt") {
            let a0 = head(xa_air_inst_args(ins));
            let nm = (if (pairp(a0) && al_eq(head(a0), sym("imm-sym"))) { nth(1, a0) } else { None });
            xa_jit_aln_scan_insts(insts, al_wrap((i + 1)), n, (if (stringp(nm) && (!need.contains_key(nm))) { map_put(need, nm, true) } else { need }))
        } else {
            xa_jit_aln_scan_insts(insts, al_wrap((i + 1)), n, need)
        }
    }
}

/// Scan blocks `i..n-1` of one AIR function with `xa-jit-aln-scan-insts` (nil stays nil).
pub fn xa_jit_aln_scan_blks(blks: Val, i: Val, n: Val, need: Val) -> Val {
    if need.is_none() {
        None
    } else if (i >= n) {
        need
    } else {
        let insts = xa_air_blk_insts(xa_air_v_blk_at(blks, i));
        xa_jit_aln_scan_blks(blks, al_wrap((i + 1)), n, xa_jit_aln_scan_insts(insts, 0, xa_air_v_ninsts(insts), need))
    }
}

/// Scan every function of a lowered AIR module: the set of `call.rt` target names, or nil on an FFI call.
pub fn xa_jit_aln_scan_fns(fns: Val, need: Val) -> Val {
    if need.is_none() {
        None
    } else if fns.is_none() {
        need
    } else {
        let blks = xa_air_fn_blocks(head(fns));
        xa_jit_aln_scan_fns(tail(fns), xa_jit_aln_scan_blks(blks, 0, xa_air_v_nblks(blks), need))
    }
}

/// `vec` or `map` when quoted datum `qv` is a cons headed by the `__xa_vec_lit` / `__xa_map_lit` literal tag that
/// `xa-init-build-qval` decodes, else nil.
pub fn xa_jit_aln_qtag(qv: Val) -> Val {
    if (pairp(qv) && symbolp(head(qv))) {
        let s = head(qv).to_string();
        if (s == "__xa_vec_lit") {
            sym("vec")
        } else if (s == "__xa_map_lit") {
            sym("map")
        } else {
            None
        }
    } else {
        None
    }
}

/// Push the elements of a quoted list spine and its tail onto `stk`, stopping like `xa-be-a64-q-list-split` at a cell headed
/// by a literal tag (the init builder decodes that tail as a vector or map literal).
pub fn xa_jit_aln_qspine(xs: Val, stk: Val) -> Val {
    if (!pairp(xs)) {
        cons(xs, stk)
    } else if (!xa_jit_aln_qtag(xs).is_none()) {
        cons(xs, stk)
    } else {
        xa_jit_aln_qspine(tail(xs), cons(head(xs), stk))
    }
}

/// Push the entries of a quoted map literal's pair list onto `stk`, or `bad` unless it is a proper list whose every
/// entry builds a cons (`rt_b_map_from_pairs` raises "Expected pair" at JIT init on anything else; conservative).
pub fn xa_jit_aln_qmap_entries(pairs: Val, stk: Val) -> Val {
    if pairs.is_none() {
        stk
    } else if (!pairp(pairs)) {
        sym("bad")
    } else if ((!pairp(head(pairs))) || (!xa_jit_aln_qtag(head(pairs)).is_none())) {
        sym("bad")
    } else {
        xa_jit_aln_qmap_entries(tail(pairs), cons(head(pairs), stk))
    }
}

/// True when every quoted datum on `stk` (normalized as `xa-cmod-add-quote` receives it) builds at JIT init without
/// error: the atoms `xa-init-build-qval` accepts, proper `__xa_vec_lit` element lists, list spines and map literals
/// whose entries are conses. Anything else is reported unsafe.
pub fn xa_jit_aln_qv_ok_p(stk: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let qv = head(stk);
        let rest = tail(stk);
        if (qv.is_none() || numberp(qv) || stringp(qv) || symbolp(qv) || f64p(qv)) {
            xa_jit_aln_qv_ok_p(rest)
        } else if (!pairp(qv)) {
            None
        } else {
            let __xar_case_k = xa_jit_aln_qtag(qv);
            if __xar_case_k == sym("vec") {
                if (xa_chk_plen(tail(qv), 0) < 0) {
                    None
                } else {
                    xa_jit_aln_qv_ok_p(xa_append_fast(tail(qv), rest))
                }
            } else if __xar_case_k == sym("map") {
                let s2 = xa_jit_aln_qmap_entries(tail(qv), rest);
                if al_eq(s2, sym("bad")) {
                    None
                } else {
                    xa_jit_aln_qv_ok_p(s2)
                }
            } else {
                xa_jit_aln_qv_ok_p(xa_jit_aln_qspine(qv, rest))
            }
        }
    }
}

/// True when elements `i..n-1` of a typed-vector data payload are all fixnums.
pub fn xa_jit_aln_tvec_loop(v: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else if al_truthy(&({
        let x = al_vec_ref(v, i);
        (if numberp(x) { xa_fixnum_fits(x) } else { None })
    })) {
        xa_jit_aln_tvec_loop(v, al_wrap((i + 1)), n)
    } else {
        None
    }
}

/// True when every data item of a lowered module (`(label kind payload)`) is one the x86-64 backend emits and the JIT
/// init builds without error: quoted pair/vector/map literals pass `xa-jit-aln-qv-ok-p`, typed-vector payloads are nil
/// or vectors of fixnums, and other kinds never fail.
pub fn xa_jit_aln_data_ok_p(items: Val) -> Val {
    if items.is_none() {
        true
    } else {
        let it = head(items);
        let kind = nth(1, it);
        let payload = nth(2, it);
        let ok = (if ((kind == "pair") || (kind == "vec") || (kind == "map")) { xa_jit_aln_qv_ok_p(vec![xa_be_x64_norm_qval(payload)]) } else { (if ((kind == "u8-vec") || (kind == "i32-vec") || (kind == "i64-vec")) { if payload.is_none() {
            true
        } else {
            (if vecp(payload) { xa_jit_aln_tvec_loop(payload, 0, payload.len()) } else { None })
        } } else { true }) });
        if al_truthy(&(ok)) {
            xa_jit_aln_data_ok_p(tail(items))
        } else {
            None
        }
    }
}

/// True when the whole module, lowered for diagnostics, holds something whose codegen, linking or init could fail:
/// an FFI call, a `call.rt` target missing from the host JIT symbol table, or quoted/typed-vector data the init could
/// reject. Such a unit keeps the whole-program compile, so unreachable code fails exactly as it does there.
pub fn xa_jit_aln_whole_p(hmod: Val, symalist: Val) -> Val {
    let need = xa_jit_aln_scan_fns(xa_air_mod_funcs(hmod), HashMap::new());
    if need.is_none() {
        true
    } else if (!al_truthy(&(xa_jit_aln_data_ok_p(xa_air_mod_data(hmod))))) {
        true
    } else if (need.len() == 0) {
        None
    } else {
        (!((xa_jit_ext_table(symalist, need)).len() == need.len()))
    }
}

/// Demand-driven x86-64 compile of the top-level `--jit-aln <file> --call <entry>` unit: every front-end, lowering,
/// codegen, link and init diagnostic of the whole program fires as in the whole-program compile (`xa-jit-aln-canon`).
/// After user macro expansion the overlapped pipeline (`xa-jit-aln-overlap`) runs; if it raises anything, the
/// backend's whole-program JIT front end and the canonical demand compile run instead, outside the trap, so every
/// error (and which error wins) is exactly the canonical one. User macros are pure (sandboxed expanders), so the
/// fallback may expand them again.
// !caps: (!jit !io !try)
pub fn xa_jit_aln_compile_x64(forms: Val, symalist: Val, jitvbase: Val, entry: Val) -> Val {
    let upm = xa_expand_user_macros_pm(forms, None, None);
    let uforms = head(upm);
    let pm = tail(upm);
    let embed = al_or(xa_forms_use_std_p(vec![uforms]), || xa_air_rest_apply_plp_p(uforms));
    let r = xa_try(
        (|| {
            xa_jit_aln_overlap(uforms, embed, symalist, jitvbase, entry, pm)
        })
    );
    if (al_at(r, 0) == sym("ok")) {
        al_at(r, 1)
    } else {
        let fr = xa_be_x64_jit_frontend(forms);
        xa_jit_aln_canon(head(fr), tail(fr), symalist, jitvbase, entry)
    }
}

/// Function count from which `xa-jit-x64-from-cmod` fans its optimizer and codegen out over the worker pool
/// (`xa-air-opt-hl-fns`, `xa-be-x64-jit-compile-irs`). A parallel map nested in a pool task runs inline, so a module
/// this large compiles on the calling thread after the overlapped checks rather than inside one of their tasks (the
/// checks themselves, and the diagnostics lowering, are single-threaded).
pub fn xa_jit_aln_par_min() -> Val {
    24
}

/// W^X JIT entry the runtime looks up by name: compile user forms into a relocatable code/data payload at `jitvbase`
/// with the AIR backend matching the host runtime's architecture marker; raises when the host carries no marker.
// !caps: (!jit !io !try)
pub fn xa_jit_compile(forms: Val, symalist: Val, jitvbase: Val) -> Val {
    let __xar_case_k = xa_jit_host_kind(symalist, None);
    if __xar_case_k == sym("air-a64") {
        xa_be_a64_compile_jit(forms, symalist, jitvbase)
    } else if __xar_case_k == sym("air-x64") {
        xa_jit_x64_compile(forms, symalist, jitvbase)
    } else {
        panic!("{}", "xa-jit-compile: the JIT host runtime carries no architecture marker");
    }
}

/// W^X JIT entry `rt_w2s_jit_cli_exec` alone calls (out of band, by export name) for the top-level
/// `--jit-aln <file> --call <entry>` unit; nested `xa-jit-call` compiles and source forms cannot reach it. The x86-64
/// backend compiles only what `entry` and the top-level forms reach (`xa-jit-aln-compile-x64`); AArch64 compiles the
/// whole program.
// !caps: (!jit !io !try)
pub fn xa_jit_compile_demand(forms: Val, symalist: Val, jitvbase: Val, entry: Val) -> Val {
    let __xar_case_k = xa_jit_host_kind(symalist, None);
    if __xar_case_k == sym("air-a64") {
        xa_be_a64_compile_jit(forms, symalist, jitvbase)
    } else if __xar_case_k == sym("air-x64") {
        if (stringp(entry) && (entry.len() > 0)) {
            xa_jit_aln_compile_x64(forms, symalist, jitvbase, entry)
        } else {
            xa_jit_x64_compile(forms, symalist, jitvbase)
        }
    } else {
        panic!("{}", "xa-jit-compile: the JIT host runtime carries no architecture marker");
    }
}

/// Sandbox source shape/cost guard. Compilation runs before fuel applies and the compiler recurses over the
/// source shape, so hostile sources could (a) overflow the native stack of the host/daemon (nested ~10^5
/// deep, one list ~10^5 wide, or a few hundred wide levels whose pending cdr frames add up) or (b) burn
/// minutes of compile CPU in super-linear paths: n-ary + - * (quadratic desugaring, ~0.6 s at 1024 args),
/// nested lambdas (closure conversion ~cubic in the nesting depth, ~20 s at depth 250) and lambdas that
/// capture many variables (~0.14 ms per captured reference per enclosing lambda, ~10 s at 2000 x 24).
/// Iterative walk (explicit stack of (form depth lambda-ctx)); every list element sits one level below its
/// list (quoted data counts too). Limits: nesting depth 256, 2048 elements per list, 10000 list elements in
/// total, lambda nesting depth 24, sum over (+ - *) forms of (argument count)^2 <= 131072 (one 362-argument
/// form), and a lambda-capture budget of 1500 (every symbol element inside a lambda, call heads included --
/// captured variables can be called, `(v0) (v1) ...` --, counts once per enclosing lambda: an upper bound on
/// the captured references). Worst-case compile time at the limits is
/// ~0.5 s (many distinct quoted symbols dominate). The loop returns t or the error text.
pub fn xa_sbx_push_kids(x: Val, d: Val, ld: Val, inq: Val, wlim: Val, n: Val, syms: Val, stk: Val) -> Val {
    if pairp(x) {
        if (n >= wlim) {
            "wide"
        } else {
            let stk1 = (if pairp(head(x)) { cons(vec![head(x), d, ld, inq], stk) } else { stk });
            let syms1 = (if symbolp(head(x)) { (syms + 1) } else { syms });
            xa_sbx_push_kids(tail(x), d, ld, inq, wlim, (n + 1), syms1, stk1)
        }
    } else {
        vec![stk, n, syms]
    }
}

/// Check whether a list form's head is a symbol matching `nm` for sandbox source shape/cost guards.
pub fn xa_sbx_head_is(form: Val, nm: Val) -> Val {
    if pairp(form) {
        let hd = head(form);
        if symbolp(hd) {
            (hd.to_string() == nm)
        } else {
            None
        }
    } else {
        None
    }
}

/// Check whether a form is an n-ary `+`, `-`, or `*` expression subject to the quadratic argument budget.
pub fn xa_sbx_arith_head_p(form: Val) -> Val {
    if al_truthy(&(xa_sbx_head_is(form, "+"))) {
        true
    } else if al_truthy(&(xa_sbx_head_is(form, "-"))) {
        true
    } else {
        xa_sbx_head_is(form, "*")
    }
}

/// Return the canonical error message for sandbox sources exceeding nesting depth or list-element size limits.
pub fn xa_sbx_msg_shape() -> Val {
    "Sandbox source too large (list nesting > 256, > 2048 elements per list or > 10000 in total)"
}

/// Return the canonical error message for sandbox sources exceeding arithmetic, lambda-depth, or capture-budget limits.
pub fn xa_sbx_msg_cost() -> Val {
    "Sandbox source too expensive to compile (n-ary + - * argument budget, lambda nesting > 24 or lambda capture budget exceeded)"
}

/// Update total element count, quadratic arithmetic weight, and lambda-capture budget after expanding one list node.
pub fn xa_sbx_step(r: Val, form: Val, ld: Val, tot: Val, wtot: Val, lw: Val, maxd: Val) -> Val {
    let tot2 = (tot + nth(1, r));
    if (tot2 > 10000) {
        xa_sbx_msg_shape()
    } else {
        let argc = (nth(1, r) - 1);
        let w2 = (if al_truthy(&(xa_sbx_arith_head_p(form))) { (wtot + (argc * argc)) } else { wtot });
        let lw2 = (lw + (ld * nth(2, r)));
        if (w2 > 131072) {
            xa_sbx_msg_cost()
        } else if (lw2 > 1500) {
            xa_sbx_msg_cost()
        } else {
            xa_sbx_depth_loop(head(r), maxd, tot2, w2, lw2)
        }
    }
}

/// Iterative worklist checker enforcing nesting depth, list width, total size, lambda depth, and compile-cost budgets on sandbox input.
pub fn xa_sbx_depth_loop(stk: Val, maxd: Val, tot: Val, wtot: Val, lw: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let top = head(stk);
        let form = head(top);
        let d = nth(1, top);
        let ld = (nth(2, top) + (if al_truthy(&(xa_sbx_head_is(form, "lambda"))) { 1 } else { 0 }));
        let inq = al_or(nth(3, top), || xa_sbx_head_is(form, "quote"));
        if (d > maxd) {
            xa_sbx_msg_shape()
        } else if (ld > 24) {
            xa_sbx_msg_cost()
        } else {
            let r = xa_sbx_push_kids(form, (d + 1), ld, inq, (if al_truthy(&(inq)) { 4096 } else { 2048 }), 0, 0, tail(stk));
            if stringp(r) {
                xa_sbx_msg_shape()
            } else {
                xa_sbx_step(r, form, ld, tot, wtot, lw, maxd)
            }
        }
    }
}

/// Validate sandbox source shape and compile-cost limits before running macro expansion or codegen.
pub fn xa_sbx_check_depth(forms: Val) -> Val {
    let r = xa_sbx_depth_loop(vec![vec![forms, 0, 0, None]], 256, 0, 0, 0);
    if stringp(r) {
        panic!("{}", r);
    } else {
        true
    }
}

/// Sandbox JIT entry the runtime looks up by name: the hardened AIR sandbox compile (AST shape/cost limits, purity,
/// capability isolation, fuel checks, no defmacro) for the host runtime's architecture, routed like `xa-jit-compile`.
// !caps: !io
pub fn xa_jit_compile_sandbox(forms0: Val, symalist: Val, jitvbase: Val, caps: Val) -> Val {
    let __xar_case_k = xa_jit_host_kind(symalist, None);
    if __xar_case_k == sym("air-a64") {
        xa_be_a64_compile_jit_sandbox(forms0, symalist, jitvbase, caps)
    } else if __xar_case_k == sym("air-x64") {
        xa_be_x64_compile_jit_sandbox(forms0, symalist, jitvbase, caps)
    } else {
        panic!("{}", "xa-jit-compile-sandbox: the JIT host runtime carries no architecture marker");
    }
}

/// The first cell of `symalist` (or nil) whose entry name is a string with length bit set in `lmask` (lengths of 60
/// and more always pass), see `xa-jit-sym-len-mask`. A call-free loop (one tag and one length test per entry, no string
/// comparison or hashing) that walks the ~1,170-entry runtime alist in registers; it takes `(car (car cell))` of every
/// cell it passes, so a malformed alist raises exactly where a name-comparing walk would.
// local
fn xa_jit_sym_skip(symalist: Val, lmask: Val) -> Val {
    if symalist.is_none() {
        None
    } else {
        let nm = head(head(symalist));
        if (stringp(nm) &&
            al_truthy(&({
                let n = nm.len();
                ((n >= 60) || (!((lmask & al_wrap((1 << (n & 63)))) == 0)))
            }))) {
            symalist
        } else {
            xa_jit_sym_skip(tail(symalist), lmask)
        }
    }
}

/// Bit `n` of the result is set for every name length `n` < 60 in `names`; -1 (every bit) once a name is 60 bytes or
/// longer, so `xa-jit-sym-skip` can rule out an alist entry by its length alone without missing a needed name.
// local
fn xa_jit_sym_len_mask(names: Val, mask: Val) -> Val {
    if names.is_none() {
        mask
    } else if (mask < 0) {
        mask
    } else {
        let n = head(names).len();
        xa_jit_sym_len_mask(tail(names), (if (n < 60) { (mask | al_wrap((1 << (n & 63)))) } else { -1 }))
    }
}

/// Bind the host symbols in `need` to their `rt_jit_symtab` addresses in one walk over `symalist`, inserting exactly
/// what `xa-be-x64-jit-ext-need` inserts in the same order (only names in `need`; a later duplicate wins), so the
/// external table and the linked bytes are identical. `xa-jit-sym-skip` passes over every entry whose name length bit
/// is clear in `lmask` (`xa-jit-sym-len-mask` of the needed names) without hashing its name: a unit typically needs a
/// handful of the ~1,170 host symbols, so only the few same-length names reach the string-keyed `need` probe.
// local
fn xa_jit_ext_bind(symalist: Val, need: Val, lmask: Val, tbl: Val) -> Val {
    let c = xa_jit_sym_skip(symalist, lmask);
    if c.is_none() {
        tbl
    } else {
        let ent = head(c);
        let nm = head(ent);
        xa_jit_ext_bind(tail(c), need, lmask, (if need.contains_key(nm) { map_put(tbl, nm, tail(ent)) } else { tbl }))
    }
}

/// The external table of a unit needing the host symbols in `need` (empty when it needs none).
pub fn xa_jit_ext_table(symalist: Val, need: Val) -> Val {
    if (need.len() == 0) {
        HashMap::new()
    } else {
        xa_jit_ext_bind(symalist, need, xa_jit_sym_len_mask(map_keys(need), 0), HashMap::new())
    }
}

/// `xa-be-x64-emit-jit` (keep the two in step) with the host-symbol table bound by `xa-jit-ext-table`: links user, init
/// and top-level IR plus data into a W^X JIT package at `jitvbase` (user functions precede `xa_init_program`, top-level
/// code and far veneers follow it). The table holds only the externals the unit references (per call, nothing shared
/// or stale across threads or units) and doubles as the assembler seed, so the package is byte-identical to the
/// backend entry's (`xa-compile-air-x64-to-jit`).
pub fn xa_jit_x64_emit(u_irs: Val, init_ir: Val, top_irs: Val, udata: Val, symalist: Val, jitvbase: Val) -> Val {
    let u_n = xa_be_x64_jit_norm_irs(u_irs, None);
    let init_n = xa_norm_insts(init_ir);
    let top_n = xa_be_x64_jit_norm_irs(top_irs, None);
    let udata_n = xa_norm_insts(udata);
    let local_lbls = {
        let __th_1 = HashMap::new();
        let __th_2 = xa_be_x64_jit_collect_irs_lbls(u_n, __th_1);
        let __th_3 = xa_be_x64_jit_collect_lbls(init_n, __th_2);
        let __th_4 = xa_be_x64_jit_collect_irs_lbls(top_n, __th_3);
        xa_be_x64_jit_collect_lbls(udata_n, __th_4)
    };
    let need = {
        let __th_1 = HashMap::new();
        let __th_2 = xa_be_x64_jit_need_irs(u_n, local_lbls, __th_1);
        let __th_3 = xa_be_x64_jit_need_lbls(init_n, local_lbls, __th_2);
        let __th_4 = xa_be_x64_jit_need_irs(top_n, local_lbls, __th_3);
        xa_be_x64_jit_need_lbls(udata_n, local_lbls, __th_4)
    };
    let ext_tbl = xa_jit_ext_table(symalist, need);
    let jc = vec![local_lbls, ext_tbl, jitvbase];
    let sst0 = xa_stream_new(0, ext_tbl);
    let r1 = xa_be_x64_jit_stream_irs(u_n, jc, 0, HashMap::new(), None, sst0);
    let r2 = xa_be_x64_jit_stream_irs(vec![init_n], jc, nth(1, r1), nth(2, r1), nth(3, r1), nth(0, r1));
    let r3 = xa_be_x64_jit_stream_irs(top_n, jc, nth(1, r2), nth(2, r2), nth(3, r2), nth(0, r2));
    let ven_rev = nth(3, r3);
    let sst4 = if ven_rev.is_none() {
        nth(0, r3)
    } else {
        xa_stream_add_ir(reverse(ven_rev), jitvbase, nth(0, r3))
    };
    xa_stream_finish_jit(sst4, xa_be_x64_jit_rewrite_data(udata_n, local_lbls, ext_tbl, None), jitvbase)
}

/// `xa-be-x64-compile-jit-from-cmod` (keep the two in step) linked by `xa-jit-x64-emit`: lowers a prepared cmod through
/// AIR (full H/L optimization, or verify-only with fast RA and post-RA checks for sandboxes) to x86-64 and links a W^X
/// JIT package; the top-level function and its lifted lambdas are split past `xa_init_program` like the AOT layout.
pub fn xa_jit_x64_from_cmod(cmod0: Val, symalist: Val, jitvbase: Val) -> Val {
    let top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0);
    let fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
    let lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, vec!["jit", true, None]);
    let hmod = (if al_truthy(&(xa_air_err_p(lr))) { panic!("{}", tail(lr)) } else { tail(lr) });
    let data_map = xa_air_build_data_map_loop(xa_air_mod_data(hmod), HashMap::new());
    let sb = (!xa_cmod_sandbox_p(cmod0).is_none());
    let lmod = if al_truthy(&(sb)) {
        xa_air_opt_verify_hmod(true, hmod)
    } else {
        xa_air_opt_compile_hmod(None, hmod)
    };
    let lfuncs = xa_air_mod_funcs(lmod);
    let fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0);
    let cmod0b = xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0);
    let target = xa_air_ra_target_x64();
    let f_sp = xa_air_split_top_fn(lfuncs, top_fn, xa_cmod_xcmfuns(cmod0b), None, None);
    let upr = xa_be_x64_jit_compile_irs(
        head(f_sp),
        fn_lbl_map,
        data_map,
        cmod0b,
        sb,
        sb,
        (!al_truthy(&(sb))),
        target,
        None
    );
    let tpr = xa_be_x64_jit_compile_irs(tail(f_sp), fn_lbl_map, data_map, tail(upr), sb, sb, None, target, None);
    let ipr = xa_be_x64_jit_init_program_ir(tail(tpr), top_fn, fn_lbl_map);
    xa_jit_x64_emit(head(upr), tail(ipr), head(tpr), xa_build_user_data(head(ipr)), symalist, jitvbase)
}

/// x86-64 W^X JIT compile of raw forms (the backend's whole-program JIT front end, then `xa-jit-x64-from-cmod`).
// !caps: (!jit !io !try)
pub fn xa_jit_x64_compile(forms: Val, symalist: Val, jitvbase: Val) -> Val {
    xa_jit_x64_from_cmod(head(xa_be_x64_jit_frontend(forms)), symalist, jitvbase)
}

/// Front end of the overlapped demand compile from the prepared forms `mforms` through the function-caps check: scan,
/// `&rest` lowering, export uniqueness and function caps, the steps `xa-be-x64-jit-frontend` runs between its stdlib
/// prelude and its uniqueness check (keep the two in step; the canonical fallback calls that front end itself).
// !caps: (!jit !io !try)
pub fn xa_jit_aln_fe_mod(mforms: Val) -> Val {
    let no_tc = xa_cli_no_typecheck_p();
    let strict_tc = xa_cli_strict_types_p();
    let mod0a = xa_cmod_new();
    let mod0 = if (al_truthy(&(no_tc)) || al_truthy(&(strict_tc))) {
        xa_cmod_set_o2(mod0a, vec![None, None, None, xa_cflags_with_tc(None, no_tc, strict_tc)])
    } else {
        mod0a
    };
    let mod1 = xa_rstl_lower_cmod(xa_scan_top_loop_pre(mforms, mod0));
    xa_check_fn_caps_mod(xa_check_jit_export_uniq(mod1), None)
}

/// `xa-prep-forms-with` of the user-macro-expanded forms for the overlapped compile, returning `(forms . rchk)`. With
/// the stdlib embedded it runs unchanged (`rchk` nil). Otherwise the passes of `xa-prep-forms-opts` run (keep the two
/// in step) without its final reserved-name check, which parses the embedded stdlib; `rchk` (`(uforms . forms)`)
/// hands that check to the overlapped wave, where `xa-jit-aln-chk-prep` reruns the canonical prelude.
pub fn xa_jit_aln_prep_fast(uforms: Val, embed: Val, pm: Val) -> Val {
    if al_truthy(&(embed)) {
        cons(xa_mod_localize_gen_privs(xa_prep_forms_with(uforms, true), pm), None)
    } else {
        let flags = xa_fe_scan_forms_opts(uforms, None);
        let forms = (if (!((flags & 1) == 0)) { xa_nvl_forms(uforms) } else { uforms });
        let hasmod = (!((flags & 2) == 0));
        let modded = (if al_truthy(&(hasmod)) { xa_expand_modules(forms) } else { forms });
        let expanded0 = (if al_truthy(&(hasmod)) { xa_expand_macros(modded) } else { (if (!((flags & 4) == 0)) { xa_expand_macros_body(modded, 0) } else { (if al_truthy(&(xa_tr_needs_p(modded))) { xa_expand_macros_body(modded, 0) } else { (if al_truthy(&(xa_ref_needs_p(modded))) { xa_expand_macros_body(modded, 0) } else { modded }) }) }) });
        let expanded = xa_mod_localize_gen_privs(expanded0, pm);
        cons(expanded, vec![uforms, expanded, pm])
    }
}

/// Deferred half of `xa-jit-aln-prep-fast` (nil: nothing pending): the canonical `xa-prep-forms-with`, reserved-name
/// check included, must reproduce the fast prelude's forms. A reserved name, or any drift between the two preludes,
/// raises and sends the compile down the canonical order; returns t.
pub fn xa_jit_aln_chk_prep(rchk: Val) -> Val {
    if rchk.is_none() {
        true
    } else if (xa_mod_localize_gen_privs(xa_prep_forms_with(nth(0, rchk), None), nth(2, rchk)) == nth(1, rchk)) {
        true
    } else {
        panic!("{}", "xa-jit-aln: the fast stdlib prelude differs from xa-prep-forms-with");
    }
}

/// Canonical demand compile of a checked module: the whole program `full` goes through the same AIR lowering call the
/// whole-program compile makes when the shake drops anything, so every lowering diagnostic fires in code that never
/// runs. A unit with FFI declarations, or whose lowered module `xa-jit-aln-whole-p` flags (codegen, link or init
/// failures the shaken compile would skip), takes the whole-program compile; otherwise only the functions that `entry`
/// and the top-level forms reach are lowered for codegen, optimized, register-allocated and JIT-compiled.
pub fn xa_jit_aln_canon(full: Val, uforms: Val, symalist: Val, jitvbase: Val, entry: Val) -> Val {
    let kept = xa_jit_aln_demand_shake(full, uforms, entry);
    if (xa_list_len(xa_cmod_xcmfunord(kept)) == xa_list_len(xa_cmod_xcmfunord(full))) {
        xa_jit_x64_from_cmod(kept, symalist, jitvbase)
    } else if al_truthy(&(xa_jit_aln_ffi_p(full))) {
        xa_jit_x64_from_cmod(full, symalist, jitvbase)
    } else if al_eq(xa_jit_aln_diag(full, symalist), sym("whole")) {
        xa_jit_x64_from_cmod(full, symalist, jitvbase)
    } else {
        xa_jit_x64_from_cmod(kept, symalist, jitvbase)
    }
}

/// Diagnostics half of a demand compile: lower the whole checked module with the whole-program compile's AIR lowering
/// call (raising the same lowering diagnostics) and report `whole` when `xa-jit-aln-whole-p` finds a codegen, link or
/// init failure the shaken compile would skip, else `kept`.
pub fn xa_jit_aln_diag(full: Val, symalist: Val) -> Val {
    let lr = xa_air_l_lower_mod_cmod_opts(
        full,
        xa_air_pick_top_fn(xa_cmod_xcmfuns(full), 0),
        vec!["jit", true, None]
    );
    let hmod = (if al_truthy(&(xa_air_err_p(lr))) { panic!("{}", tail(lr)) } else { tail(lr) });
    if al_truthy(&(xa_jit_aln_whole_p(hmod, symalist))) {
        sym("whole")
    } else {
        sym("kept")
    }
}

/// `xa-jit-aln-whole-p` evidence of one slice of a module's scanned definitions, lowered exactly as
/// `xa-air-l-lower-mod-cmod-opts` lowers them (the module's resolved signatures `fn-sigs`, FFI callback table `cbt`
/// and options, fresh lowering state) and raising its first lowering error: the slice's `call.rt` target set (nil on
/// an FFI call) consed with whether every data item it produced builds at JIT init.
pub fn xa_jit_aln_diag_chunk(defs: Val, fn_sigs: Val, cbt: Val, pure_clo: Val, top_fn: Val) -> Val {
    if defs.is_none() {
        cons(HashMap::new(), true)
    } else {
        let st0 = xa_air_l_mk_st(fn_sigs, cbt, None, 0);
        let st0a = xa_air_l_st_set_opts(st0, pure_clo, None, None, top_fn);
        let lr = xa_air_l_lower_defs_loop(defs, st0a, None);
        if al_truthy(&(xa_air_err_p(lr))) {
            panic!("{}", tail(lr));
        } else {
            cons(xa_jit_aln_scan_fns(head(tail(lr)), HashMap::new()), xa_jit_aln_data_ok_p(tail(tail(lr))))
        }
    }
}

/// `xa-jit-aln-whole-p` over the per-slice evidence `rs` of `xa-jit-aln-diag-chunk`: t on an FFI call, on data the init
/// could reject, or when the slices' `call.rt` targets are not all bound in `symalist`.
pub fn xa_jit_aln_diag_whole_p(rs: Val, symalist: Val, need: Val) -> Val {
    if rs.is_none() {
        if (need.len() == 0) {
            None
        } else {
            (!((xa_jit_ext_table(symalist, need)).len() == need.len()))
        }
    } else if head(head(rs)).is_none() {
        true
    } else if (!al_truthy(&(tail(head(rs))))) {
        true
    } else {
        xa_jit_aln_diag_whole_p(tail(rs), symalist, xa_be_wasm_vlh_merge_skip(map_keys(head(head(rs))), head(head(rs)), need))
    }
}

/// Parallel `xa-jit-aln-diag` of the overlapped demand compile: the whole-program AIR scan of `full` (closed-world
/// analysis and resolved signatures, raising its diagnostics), then its definitions lowered as four LPT-balanced slices
/// in one nested `par-let`, each returning only the small `xa-jit-aln-whole-p` evidence (no lowered CFG crosses
/// threads). Lowering a definition depends only on the scan result, so a slice raises exactly the errors the
/// sequential lowering raises for its definitions (the AOT build lowers whole programs the same way); the effect
/// fixpoint that follows lowering only rewrites effect masks, which no part of the verdict reads.
pub fn xa_jit_aln_diag_par(full: Val, symalist: Val) -> Val {
    let op = xa_air_l_cmod_parse_opts(vec!["jit", true, None]);
    let pure_clo = xa_air_l_cmod_pure_clo_p(full, nth(1, op));
    let top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(full), 0);
    let sr = xa_air_l_scan_cmod(full, top_fn, nth(2, op));
    if al_truthy(&(xa_air_err_p(sr))) {
        panic!("{}", tail(sr));
    } else {
        let fn_sigs = nth(0, tail(sr));
        let cbt = xa_air_l_cb_data_tbl(xa_ffi_collect_callback_map(full));
        let ch = xa_air_lpt_partition(xa_air_weight_defs_loop(nth(1, tail(sr)), None), 4);
        let rs = {
            // par-let
            let r0 = xa_jit_aln_diag_chunk(nth(0, ch), fn_sigs, cbt, pure_clo, top_fn);
            let r1 = xa_jit_aln_diag_chunk(nth(1, ch), fn_sigs, cbt, pure_clo, top_fn);
            let r2 = xa_jit_aln_diag_chunk(nth(2, ch), fn_sigs, cbt, pure_clo, top_fn);
            let r3 = xa_jit_aln_diag_chunk(nth(3, ch), fn_sigs, cbt, pure_clo, top_fn);
            vec![r0, r1, r2, r3]
        };
        if al_truthy(&(xa_jit_aln_diag_whole_p(rs, symalist, HashMap::new()))) {
            sym("whole")
        } else {
            sym("kept")
        }
    }
}

/// Deferred uniqueness check of the overlapped demand compile: `xa-check-unique-mod` validates and hands back its
/// module unchanged, which this re-verifies (a check that rewrote its module raises here, so the compile falls back
/// to the canonical order); returns t.
pub fn xa_jit_aln_chk_unique(mod_: Val) -> Val {
    if al_eq(xa_check_unique_mod(mod_), mod_) {
        true
    } else {
        panic!("{}", "xa-jit-aln: the uniqueness check changed its module");
    }
}

/// `xa-jit-x64-from-cmod` of `mod` overlapped with the deferred prelude, uniqueness and generic type checks:
/// inside one `par-let` when `mod` compiles sequentially anyway, else after them on the calling thread (see
/// `xa-jit-aln-par-min`).
pub fn xa_jit_aln_checked_compile(rchk: Val, mod1c: Val, gchk: Val, mod_: Val, symalist: Val, jitvbase: Val) -> Val {
    if (xa_list_len(xa_cmod_xcmfunord(mod_)) >= xa_jit_aln_par_min()) {
        let _c = {
            // par-let
            let cr = xa_jit_aln_chk_prep(rchk);
            let cu = xa_jit_aln_chk_unique(mod1c);
            let cg = xa_air_run_deferred_chk(gchk);
            (if al_truthy(&(cr)) { (if al_truthy(&(cu)) { cg } else { None }) } else { None })
        };
        xa_jit_x64_from_cmod(mod_, symalist, jitvbase)
    } else {
        // par-let
        let cr = xa_jit_aln_chk_prep(rchk);
        let cu = xa_jit_aln_chk_unique(mod1c);
        let cg = xa_air_run_deferred_chk(gchk);
        let p = xa_jit_x64_from_cmod(mod_, symalist, jitvbase);
        p
    }
}

/// Unquoted AST weight of the functions `names` of a module (`funs` records, see `xa-air-expr-weight-loop`), added to
/// `acc` and capped near `lim`.
pub fn xa_jit_aln_mod_weight(names: Val, funs: Val, acc: Val, lim: Val) -> Val {
    if (names.is_none() || (acc >= lim)) {
        acc
    } else {
        let hit = xa_sb_get(head(names), funs);
        xa_jit_aln_mod_weight(tail(names), funs, (if hit.is_none() { acc } else { xa_air_expr_weight_loop(vec![nth(3, tail(hit))], acc, lim) }), lim)
    }
}

/// True when a checked demand module is large enough for the overlapped wave to pay for entering the worker pool
/// (thread start-up, the shared-heap publication GC): 8192 weight units of whole-program diagnostics lowering, or 2048
/// when the generic type checker (`gchk`, typically the embedded stdlib's typed helpers) rides along. Smaller units
/// stay single-threaded.
pub fn xa_jit_aln_overlap_worth_p(full: Val, gchk: Val) -> Val {
    let w = xa_jit_aln_mod_weight(xa_cmod_xcmfunord(full), xa_cmod_xcmfuns(full), 0, 8192);
    ((w >= 8192) || ((!gchk.is_none()) && (w >= 2048)))
}

/// Overlapped demand compile from the user-macro-expanded forms: the same front end and decisions as the canonical
/// order (`xa-be-x64-jit-frontend`, `xa-jit-aln-canon`) on the same module, with the validation-only checks (the
/// prelude's reserved-name check, uniqueness, and the generic type checker handed back by
/// `xa-infer-types-mod-core`) deferred into one `par-let` wave together with the parallel whole-program diagnostics
/// lowering and the speculative compile of the kept functions; a compile that turns out to need the whole program
/// recompiles it afterwards. Every check runs before a package is returned and deferring changes no module, so the
/// package equals the canonical one; any raise sends `xa-jit-aln-compile-x64` down the canonical order instead.
// !caps: (!jit !io !try)
pub fn xa_jit_aln_overlap(uforms: Val, embed: Val, symalist: Val, jitvbase: Val, entry: Val, pm: Val) -> Val {
    let pr = xa_jit_aln_prep_fast(uforms, embed, pm);
    let rchk = tail(pr);
    let mod1c = xa_jit_aln_fe_mod(head(pr));
    let tr = xa_infer_types_mod_core(xa_infer_fixparams(xa_shake_mod(mod1c, None)), true, true, true);
    let full = head(tr);
    let gchk = tail(tr);
    let kept = xa_jit_aln_demand_shake(full, uforms, entry);
    let nk = xa_list_len(xa_cmod_xcmfunord(kept));
    if (!(al_truthy(&(xa_jit_aln_overlap_worth_p(full, gchk))))) {
        let _r = xa_jit_aln_chk_prep(rchk);
        let _u = xa_jit_aln_chk_unique(mod1c);
        let _g = xa_air_run_deferred_chk(gchk);
        xa_jit_aln_canon(full, uforms, symalist, jitvbase, entry)
    } else if (nk == xa_list_len(xa_cmod_xcmfunord(full))) {
        xa_jit_aln_checked_compile(rchk, mod1c, gchk, kept, symalist, jitvbase)
    } else if al_truthy(&(xa_jit_aln_ffi_p(full))) {
        xa_jit_aln_checked_compile(rchk, mod1c, gchk, full, symalist, jitvbase)
    } else if (nk >= xa_jit_aln_par_min()) {
        let d = {
            // par-let
            let cr = xa_jit_aln_chk_prep(rchk);
            let cu = xa_jit_aln_chk_unique(mod1c);
            let cg = xa_air_run_deferred_chk(gchk);
            let w = xa_jit_aln_diag_par(full, symalist);
            w
        };
        xa_jit_x64_from_cmod((if al_eq(d, sym("whole")) { full } else { kept }), symalist, jitvbase)
    } else {
        let r = {
            // par-let
            let cr = xa_jit_aln_chk_prep(rchk);
            let cu = xa_jit_aln_chk_unique(mod1c);
            let cg = xa_air_run_deferred_chk(gchk);
            let w = xa_jit_aln_diag_par(full, symalist);
            let p = xa_jit_x64_from_cmod(kept, symalist, jitvbase);
            cons(w, p)
        };
        if al_eq(head(r), sym("whole")) {
            xa_jit_x64_from_cmod(full, symalist, jitvbase)
        } else {
            tail(r)
        }
    }
}

/// Bind one parameter spec `p` into lexical map `lex` (mirror of `__xam_bind_one`).
pub fn xa_umac_fw_bind_one(p: Val, lex: Val) -> Val {
    let s = (if pairp(p) { head(p) } else { p });
    if (symbolp(s) && (!s.is_none())) {
        let sn = string_downcase(s.to_string());
        if (sn == "&rest") {
            lex
        } else {
            map_put(lex, sn, true)
        }
    } else {
        lex
    }
}

/// Bind all parameter specs `ps` into lexical map `lex`.
pub fn xa_umac_fw_bind_ps(ps: Val, lex: Val) -> Val {
    if ps.is_none() {
        lex
    } else if pairp(ps) {
        xa_umac_fw_bind_ps(tail(ps), xa_umac_fw_bind_one(head(ps), lex))
    } else {
        xa_umac_fw_bind_one(ps, lex)
    }
}

/// Collect pattern-bound variable names into `lex` (returns `nil` on `record` pattern to fall back to sandbox JIT).
// local
fn xa_umac_fw_pat_lex_l(stk: Val, lex: Val) -> Val {
    if stk.is_none() {
        lex
    } else {
        let p = head(stk);
        let rem = tail(stk);
        if (p.is_none() || al_eq(p, true) || numberp(p) || stringp(p)) {
            xa_umac_fw_pat_lex_l(rem, lex)
        } else if symbolp(p) {
            let s = string_downcase(p.to_string());
            xa_umac_fw_pat_lex_l(rem, (if (s == "_") { lex } else { map_put(lex, s, true) }))
        } else if pairp(p) {
            let hd = head(p);
            if (symbolp(hd) &&
                ((string_downcase(hd.to_string()) == "quote") ||
                    (string_downcase(hd.to_string()) == "__xa_vec_lit"))) {
                xa_umac_fw_pat_lex_l(rem, lex)
            } else if (symbolp(hd) && (string_downcase(hd.to_string()) == "record")) {
                None
            } else if (symbolp(hd) && (hd.to_string() == ":") && (xa_ffi_list_len_loop(p, 0) == 3)) {
                xa_umac_fw_pat_lex_l(cons(nth(1, p), rem), lex)
            } else {
                xa_umac_fw_pat_lex_l(xa_ffi_push_any(tail(p), rem), lex)
            }
        } else {
            xa_umac_fw_pat_lex_l(rem, lex)
        }
    }
}

/// Pattern lexical binder honoring `else` wildcard arm.
pub fn xa_umac_fw_pat_lex(pat: Val, lex: Val) -> Val {
    if (symbolp(pat) && (string_downcase(pat.to_string()) == "else")) {
        lex
    } else {
        xa_umac_fw_pat_lex_l(vec![pat], lex)
    }
}

/// Fast zero-alloc scan checking whether `x` contains any symbol in module resolution map `mm`.
// local
fn xa_umac_fmrq(x: Val, stk: Val, mm: Val) -> Val {
    if pairp(x) {
        let a = head(x);
        if pairp(a) {
            xa_umac_fmrq(a, cons(tail(x), stk), mm)
        } else if (symbolp(a) && (!a.is_none()) && mm.contains_key(string_downcase(a.to_string()))) {
            true
        } else {
            xa_umac_fmrq(tail(x), stk, mm)
        }
    } else if (symbolp(x) && (!x.is_none()) && mm.contains_key(string_downcase(x.to_string()))) {
        true
    } else if stk.is_none() {
        None
    } else {
        xa_umac_fmrq(head(stk), tail(stk), mm)
    }
}

/// Pop `n` values from `vs` onto `acc` and push the resulting list onto the remaining stack (mirror of `__xam_mr_pop`).
// local
fn xa_umac_fmr_pop(n: Val, vs: Val, acc: Val) -> Val {
    if (n <= 0) {
        cons(acc, vs)
    } else {
        xa_umac_fmr_pop(al_wrap((n - 1)), tail(vs), cons(head(vs), acc))
    }
}

/// Queue reversed expressions `rxs` under scope `sc` onto module-resolution worklist `wk`.
pub fn xa_umac_fmr_xr(rxs: Val, sc: Val, wk: Val) -> Val {
    if rxs.is_none() {
        wk
    } else {
        xa_umac_fmr_xr(tail(rxs), sc, cons(vec![0, head(rxs), sc], wk))
    }
}

/// Queue forward expressions `xs` under scope `sc` onto `wk`.
// local
fn xa_umac_fmr_xs(xs: Val, sc: Val, wk: Val) -> Val {
    xa_umac_fmr_xr(reverse(xs), sc, wk)
}

/// Queue reversed parameter specs `rps` (resolving 3-element refinement predicates) onto `wk`.
// local
fn xa_umac_fmr_pr(rps: Val, psc: Val, wk: Val) -> Val {
    if rps.is_none() {
        wk
    } else {
        let p = head(rps);
        xa_umac_fmr_pr(tail(rps), psc, if (pairp(p) && pairp(tail(p)) && pairp(tail(tail(p)))) {
            cons(
                vec![1, head(p)],
                cons(
                    vec![1, nth(1, p)],
                    cons(
                        vec![0, nth(2, p), psc],
                        cons(vec![1, tail(tail(tail(p)))], cons(vec![4], cons(vec![4], cons(vec![4], wk))))
                    )
                )
            )
        } else {
            cons(vec![1, p], wk)
        })
    }
}

/// Queue `let`/`let*`/`par-let` bindings and body for module-output resolution.
// local
fn xa_umac_fmr_bn(bs: Val, osc: Val, isstar: Val, nsc: Val, racc: Val, nb: Val, x: Val, wk: Val) -> Val {
    if bs.is_none() {
        xa_rev_prepend(
            racc,
            cons(
                vec![2, nb, None],
                xa_umac_fmr_xs(tail(tail(x)), nsc, cons(vec![2, xa_ffi_list_len_loop(x, 0), None], wk))
            )
        )
    } else {
        let b = head(bs);
        if (pairp(b) && (xa_ffi_list_len_loop(b, 0) == 2)) {
            xa_umac_fmr_bn(tail(bs), osc, isstar, xa_umac_fw_bind_one(head(b), nsc), cons(
                vec![2, 2, None],
                cons(
                    vec![0, nth(1, b), (if al_truthy(&(isstar)) { nsc } else { osc })],
                    cons(vec![1, head(b)], racc)
                )
            ), al_wrap((nb + 1)), x, wk)
        } else {
            xa_umac_fmr_bn(tail(bs), osc, isstar, xa_umac_fw_bind_one(b, nsc), cons(vec![1, b], racc), al_wrap((nb + 1)), x, wk)
        }
    }
}

/// Queue reversed `cond`/`case`/`match`/`recv-match` clauses for module-output resolution; returns `nil` on `record` pat.
// local
fn xa_umac_fmr_clr(rcls: Val, sc: Val, mode: Val, wk: Val) -> Val {
    if rcls.is_none() {
        wk
    } else {
        let cl = head(rcls);
        if (xa_ffi_list_len_loop(cl, 0) < 1) {
            xa_umac_fmr_clr(tail(rcls), sc, mode, cons(vec![1, cl], wk))
        } else if (mode == 0) {
            xa_umac_fmr_clr(tail(rcls), sc, mode, cons(vec![5, cl, sc], wk))
        } else if (mode == 1) {
            xa_umac_fmr_clr(tail(rcls), sc, mode, cons(
                vec![1, head(cl)],
                xa_umac_fmr_xs(tail(cl), sc, cons(vec![2, xa_ffi_list_len_loop(cl, 0), None], wk))
            ))
        } else if ((mode == 3) &&
            pairp(head(cl)) &&
            symbolp(head(head(cl))) &&
            (!head(head(cl)).is_none()) &&
            (string_downcase(head(head(cl)).to_string()) == ":after") &&
            pairp(tail(head(cl)))) {
            xa_umac_fmr_clr(tail(rcls), sc, mode, cons(
                vec![1, head(head(cl))],
                cons(
                    vec![0, nth(1, head(cl)), sc],
                    cons(
                        vec![1, tail(tail(head(cl)))],
                        cons(
                            vec![4],
                            cons(vec![4], xa_umac_fmr_xs(tail(cl), sc, cons(vec![2, xa_ffi_list_len_loop(cl, 0), None], wk)))
                        )
                    )
                )
            ))
        } else {
            let nsc = xa_umac_fw_pat_lex(head(cl), sc);
            if nsc.is_none() {
                None
            } else {
                xa_umac_fmr_clr(tail(rcls), sc, mode, cons(
                    vec![1, head(cl)],
                    xa_umac_fmr_xs(tail(cl), nsc, cons(vec![2, xa_ffi_list_len_loop(cl, 0), None], wk))
                ))
            }
        }
    }
}

/// Queue `if-some`/`when-some` sequential bindings and branches for module-output resolution.
// local
fn xa_umac_fmr_sbn(bs: Val, osc: Val, nsc: Val, racc: Val, nb: Val, rest: Val, isif: Val, lenx: Val, wk: Val) -> Val {
    if bs.is_none() {
        xa_rev_prepend(
            racc,
            cons(
                vec![2, nb, None],
                if (al_truthy(&(isif)) && pairp(rest)) {
                    cons(vec![0, head(rest), nsc], xa_umac_fmr_xs(tail(rest), osc, cons(vec![2, lenx, None], wk)))
                } else {
                    xa_umac_fmr_xs(rest, nsc, cons(vec![2, lenx, None], wk))
                }
            )
        )
    } else {
        let b = head(bs);
        if (pairp(b) && (xa_ffi_list_len_loop(b, 0) == 2)) {
            xa_umac_fmr_sbn(tail(bs), osc, xa_umac_fw_bind_one(head(b), nsc), cons(vec![2, 2, None], cons(vec![0, nth(1, b), nsc], cons(vec![1, head(b)], racc))), al_wrap((nb + 1)), rest, isif, lenx, wk)
        } else {
            xa_umac_fmr_sbn(tail(bs), osc, xa_umac_fw_bind_one(b, nsc), cons(vec![1, b], racc), al_wrap((nb + 1)), rest, isif, lenx, wk)
        }
    }
}

/// Queue `if-some`/`when-some` onto the module-output resolution stack.
// local
fn xa_umac_fmr_some(x: Val, isif: Val, sc: Val, wk: Val) -> Val {
    let lx = xa_ffi_list_len_loop(x, 0);
    if ((lx < 3) || (pairp(nth(1, x))).is_none()) {
        cons(vec![1, x], wk)
    } else {
        let sp = nth(1, x);
        let rest = tail(tail(x));
        if (symbolp(head(sp)) && (xa_ffi_list_len_loop(sp, 0) == 2)) {
            let bsc = xa_umac_fw_bind_one(head(sp), sc);
            cons(
                vec![1, head(x)],
                cons(
                    vec![1, head(sp)],
                    cons(
                        vec![0, nth(1, sp), sc],
                        cons(
                            vec![2, 2, None],
                            if (al_truthy(&(isif)) && pairp(rest)) {
                                cons(vec![0, head(rest), bsc], xa_umac_fmr_xs(tail(rest), sc, cons(vec![2, lx, None], wk)))
                            } else {
                                xa_umac_fmr_xs(rest, bsc, cons(vec![2, lx, None], wk))
                            }
                        )
                    )
                )
            )
        } else if (xa_ffi_list_len_loop(sp, 0) >= 0) {
            xa_umac_fmr_sbn(sp, sc, sc, vec![vec![1, head(x)]], 0, rest, isif, lx, wk)
        } else {
            cons(vec![1, x], wk)
        }
    }
}

/// Queue `if-match`/`when-match` onto the module-output resolution stack; returns `nil` on `record` patterns.
// local
fn xa_umac_fmr_ifm(x: Val, isif: Val, sc: Val, wk: Val) -> Val {
    let lx = xa_ffi_list_len_loop(x, 0);
    if (lx < 4) {
        cons(vec![1, x], wk)
    } else {
        let pat = nth(1, x);
        let psc = xa_umac_fw_pat_lex(nth(1, x), sc);
        let rest = tail(tail(tail(x)));
        if psc.is_none() {
            None
        } else {
            cons(
                vec![1, head(x)],
                cons(
                    vec![1, pat],
                    cons(
                        vec![0, nth(2, x), sc],
                        if (al_truthy(&(isif)) && pairp(rest)) {
                            cons(vec![0, head(rest), psc], xa_umac_fmr_xs(tail(rest), sc, cons(vec![2, lx, None], wk)))
                        } else {
                            xa_umac_fmr_xs(rest, psc, cons(vec![2, lx, None], wk))
                        }
                    )
                )
            )
        }
    }
}

/// Queue one form `x` with head `hn` onto module-output resolution stack `wk`; returns `nil` on unsupported construct.
// local
fn xa_umac_fmr_form(x: Val, hn: Val, sc: Val, wk: Val) -> Val {
    if (al_truthy(&(xa_str_in(
            hn,
            "quote",
            "__xa_vec_lit",
            "unquote",
            "unquote-splicing",
            "struct",
            "defstruct",
            "data",
            "type",
            "trait",
            "impl",
            "defmacro",
            "module",
            "import",
            "export",
            "export-c",
            "extern-c",
            "law",
            "bidi-law",
            "verify-theorem"
        ))) ||
        ((string_find(hn, "__xa_", 0) == 0) && (string_find(hn, "meta", 0) >= 0))) {
        cons(vec![1, x], wk)
    } else if (hn == "quasiquote") {
        if (xa_ffi_list_len_loop(x, 0) == 2) {
            cons(vec![1, head(x)], cons(vec![3, nth(1, x), 0, sc], cons(vec![2, 2, None], wk)))
        } else {
            cons(vec![1, x], wk)
        }
    } else if ((hn == "let") || (hn == "let*") || (hn == "par-let")) {
        if ((xa_ffi_list_len_loop(x, 0) < 2) || (xa_ffi_list_len_loop(nth(1, x), 0) < 0)) {
            cons(vec![1, x], wk)
        } else {
            xa_umac_fmr_bn(nth(1, x), sc, (hn == "let*"), sc, vec![vec![1, head(x)]], 0, x, wk)
        }
    } else if (hn == "lambda") {
        if (xa_ffi_list_len_loop(x, 0) < 2) {
            cons(vec![1, x], wk)
        } else {
            let ps = nth(1, x);
            let psc = xa_umac_fw_bind_ps(ps, sc);
            let aft = tail(tail(x));
            let hasr = (pairp(aft) && (symbolp(head(aft)) && ((head(aft).to_string() == "->") && pairp(tail(aft)))));
            let tl = xa_umac_fmr_xs((if al_truthy(&(hasr)) { tail(tail(aft)) } else { aft }), psc, cons(vec![2, xa_ffi_list_len_loop(x, 0), None], wk));
            let tl2 = (if al_truthy(&(hasr)) { cons(vec![1, head(aft)], cons(vec![1, nth(1, aft)], tl)) } else { tl });
            cons(
                vec![1, head(x)],
                if (xa_ffi_list_len_loop(ps, 0) < 0) {
                    cons(vec![1, ps], tl2)
                } else {
                    xa_umac_fmr_pr(reverse(ps), psc, cons(vec![2, xa_ffi_list_len_loop(ps, 0), None], tl2))
                }
            )
        }
    } else if ((hn == "bind") || (hn == "mv-let")) {
        if (xa_ffi_list_len_loop(x, 0) >= 3) {
            cons(
                vec![1, head(x)],
                cons(
                    vec![1, nth(1, x)],
                    cons(
                        vec![0, nth(2, x), sc],
                        xa_umac_fmr_xs(tail(tail(tail(x))), xa_umac_fw_bind_ps(nth(1, x), sc), cons(vec![2, xa_ffi_list_len_loop(x, 0), None], wk))
                    )
                )
            )
        } else {
            cons(vec![1, x], wk)
        }
    } else if ((hn == "if-some") || (hn == "when-some")) {
        xa_umac_fmr_some(x, (hn == "if-some"), sc, wk)
    } else if ((hn == "if-match") || (hn == "when-match")) {
        xa_umac_fmr_ifm(x, (hn == "if-match"), sc, wk)
    } else if ((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) {
        None
    } else if (hn == "cond") {
        let w1 = xa_umac_fmr_clr(reverse(tail(x)), sc, 0, cons(vec![2, xa_ffi_list_len_loop(x, 0), None], wk));
        if w1.is_none() {
            None
        } else {
            cons(vec![1, head(x)], w1)
        }
    } else if ((hn == "case") || (hn == "match")) {
        if (xa_ffi_list_len_loop(x, 0) >= 2) {
            let w1 = xa_umac_fmr_clr(reverse(tail(tail(x))), sc, (if (hn == "case") { 1 } else { 2 }), cons(vec![2, xa_ffi_list_len_loop(x, 0), None], wk));
            if w1.is_none() {
                None
            } else {
                cons(vec![1, head(x)], cons(vec![0, nth(1, x), sc], w1))
            }
        } else {
            cons(vec![1, x], wk)
        }
    } else if (hn == "recv-match") {
        let w1 = xa_umac_fmr_clr(reverse(tail(x)), sc, 3, cons(vec![2, xa_ffi_list_len_loop(x, 0), None], wk));
        if w1.is_none() {
            None
        } else {
            cons(vec![1, head(x)], w1)
        }
    } else if al_truthy(&(xa_str_in(
        hn,
        "if",
        "and",
        "or",
        "progn",
        "values",
        "with-arena",
        "catch-return",
        "return-val",
        "future",
        "->>",
        "__xa_while",
        "__xa_setq"
    ))) {
        cons(vec![6, x, sc], wk)
    } else {
        cons(vec![5, x, sc], wk)
    }
}

/// Explicit-stack module-output resolver (mirror of `__xam_mr_run`); returns `(t . resolved)` or `nil` on fallback.
// local
fn xa_umac_fmr_run(wk: Val, vs: Val, mm: Val) -> Val {
    if wk.is_none() {
        cons(true, head(vs))
    } else {
        let it = head(wk);
        let rem = tail(wk);
        let k = head(it);
        if (k == 0) {
            let x = nth(1, it);
            let sc = nth(2, it);
            if symbolp(x) {
                let res = if x.is_none() {
                    x
                } else {
                    {
                        let nm = string_downcase(x.to_string());
                        if sc.contains_key(nm) {
                            x
                        } else {
                            let q = mm.get(nm);
                            if q.is_none() {
                                x
                            } else {
                                q
                            }
                        }
                    }
                };
                xa_umac_fmr_run(rem, cons(res, vs), mm)
            } else if (pairp(x).is_none() || (xa_ffi_list_len_loop(x, 0) < 0)) {
                xa_umac_fmr_run(rem, cons(x, vs), mm)
            } else if (head(x).is_none() || symbolp(head(x)).is_none()) {
                xa_umac_fmr_run(cons(vec![5, x, sc], rem), vs, mm)
            } else {
                let nw = xa_umac_fmr_form(x, string_downcase(head(x).to_string()), sc, rem);
                if nw.is_none() {
                    None
                } else {
                    xa_umac_fmr_run(nw, vs, mm)
                }
            }
        } else if (k == 1) {
            xa_umac_fmr_run(rem, cons(nth(1, it), vs), mm)
        } else if (k == 2) {
            xa_umac_fmr_run(rem, xa_umac_fmr_pop(nth(1, it), vs, nth(2, it)), mm)
        } else if (k == 3) {
            let q = nth(1, it);
            let d = nth(2, it);
            let sc = nth(3, it);
            if pairp(q).is_none() {
                xa_umac_fmr_run(rem, cons(q, vs), mm)
            } else {
                let hd = head(q);
                let hn = (if (symbolp(hd) && (!hd.is_none())) { string_downcase(hd.to_string()) } else { "" });
                let one = (pairp(tail(q)) && tail(tail(q)).is_none());
                if (al_truthy(&(one)) && ((hn == "unquote") || (hn == "unquote-splicing"))) {
                    xa_umac_fmr_run(cons(
                        vec![1, hd],
                        cons(
                            (if (d == 0) { vec![0, nth(1, q), sc] } else { vec![3, nth(1, q), al_wrap((d - 1)), sc] }),
                            cons(vec![2, 2, None], rem)
                        )
                    ), vs, mm)
                } else if (al_truthy(&(one)) && (hn == "quasiquote")) {
                    xa_umac_fmr_run(cons(vec![1, hd], cons(vec![3, nth(1, q), al_wrap((d + 1)), sc], cons(vec![2, 2, None], rem))), vs, mm)
                } else {
                    xa_umac_fmr_run(cons(vec![3, hd, d, sc], cons(vec![3, tail(q), d, sc], cons(vec![4], rem))), vs, mm)
                }
            }
        } else if (k == 4) {
            xa_umac_fmr_run(rem, cons(cons(head(tail(vs)), head(vs)), tail(tail(vs))), mm)
        } else if (k == 5) {
            xa_umac_fmr_run(xa_umac_fmr_xs(nth(1, it), nth(2, it), cons(vec![2, xa_ffi_list_len_loop(nth(1, it), 0), None], rem)), vs, mm)
        } else {
            xa_umac_fmr_run(cons(
                vec![1, head(nth(1, it))],
                xa_umac_fmr_xs(tail(nth(1, it)), nth(2, it), cons(vec![2, xa_ffi_list_len_loop(nth(1, it), 0), None], rem))
            ), vs, mm)
        }
    }
}

/// Resolve free module-local names in macro output `ex` when a module macro expands inside its own module;
/// returns `(t . ex2)` or `nil` on fallback.
pub fn xa_umac_fmr_out(ex: Val, hn: Val, lex: Val, ctx: Val) -> Val {
    let m = lex.get(0);
    if ((!m.is_none()) && (m == (al_at(ctx, 3)).get(hn))) {
        let mm = (al_at(ctx, 5)).get(m);
        if ((!mm.is_none()) && al_truthy(&(xa_umac_fmrq(ex, None, mm)))) {
            xa_umac_fmr_run(vec![vec![0, ex, lex]], None, mm)
        } else {
            cons(true, ex)
        }
    } else {
        cons(true, ex)
    }
}

/// Return proper-list length of `xs` (>= 0), -1 if improper, or -2 if exceeding step budget `lim`.
pub fn xa_fev_plen_lim(xs: Val, acc: Val, lim: Val) -> Val {
    if xs.is_none() {
        acc
    } else if (lim <= 0) {
        -2
    } else if (!pairp(xs)) {
        -1
    } else {
        xa_fev_plen_lim(tail(xs), al_wrap((acc + 1)), al_wrap((lim - 1)))
    }
}

/// Return proper-list length of `xs` (>= 0), or -1 if improper.
pub fn xa_fev_plen(xs: Val, acc: Val) -> Val {
    xa_fev_plen_lim(xs, acc, 200000)
}

/// Safe `nth` charging fuel per step; returns `(list t val rem-fuel rem-mem)` or `nil`.
// local
fn xa_fev_safe_nth(i: Val, xs: Val, fuel: Val, mem: Val) -> Val {
    if ((fuel <= 0) || (i < 0) || (!pairp(xs))) {
        None
    } else if (i == 0) {
        vec![true, head(xs), al_wrap((fuel - 1)), mem]
    } else {
        xa_fev_safe_nth(al_wrap((i - 1)), tail(xs), al_wrap((fuel - 1)), mem)
    }
}

/// Tail-recursive safe `append` charging fuel and allocation bytes per copied element and requiring EVERY argument
/// (including the last) to be a proper list; returns `(list t val rem-fuel rem-mem)` or `nil`.
// local
fn xa_fev_safe_append_loop(args: Val, rev_lists: Val, fuel: Val, mem: Val) -> Val {
    if args.is_none() {
        vec![true, xa_air_rt_w1d_concat_rev(rev_lists, None), fuel, mem]
    } else {
        let pl = xa_fev_plen_lim(head(args), 0, fuel);
        if (pl < 0) {
            None
        } else {
            let f1 = al_wrap((fuel - al_wrap((pl + 1))));
            if tail(args).is_none() {
                if (f1 <= 0) {
                    None
                } else {
                    vec![true, xa_air_rt_w1d_concat_rev(rev_lists, head(args)), f1, mem]
                }
            } else {
                let m1 = al_wrap((mem - al_wrap((pl * 32))));
                if ((f1 <= 0) || (m1 <= 0)) {
                    None
                } else {
                    xa_fev_safe_append_loop(tail(args), cons(head(args), rev_lists), f1, m1)
                }
            }
        }
    }
}

/// Safe `cat`/`string-append` over string arguments capped at 262,144 bytes and charged against both `fuel` and `mem`.
// local
fn xa_fev_safe_cat(args: Val, tot: Val, rev_acc: Val, fuel: Val, mem: Val) -> Val {
    if args.is_none() {
        let f1 = al_wrap((fuel - al_wrap((1 + (tot >> 4)))));
        let m1 = al_wrap((mem - al_wrap((tot + 32))));
        if ((f1 <= 0) || (m1 <= 0)) {
            None
        } else {
            vec![true, xa_join_rev(rev_acc), f1, m1]
        }
    } else if (!stringp(head(args))) {
        None
    } else {
        let nt = al_wrap((tot + head(args).len()));
        if (nt > 262144) {
            None
        } else {
            xa_fev_safe_cat(tail(args), nt, cons(head(args), rev_acc), fuel, mem)
        }
    }
}

/// Fuel-bounded structural equality over `(a . b)` pairs on `stk` (short-circuiting on `eq`), returning `(list t bool rem-fuel)` or `nil`.
pub fn xa_fev_safe_equal(stk: Val, fuel: Val) -> Val {
    if (fuel <= 0) {
        None
    } else if stk.is_none() {
        vec![true, true, fuel]
    } else {
        let a = head(head(stk));
        let b = tail(head(stk));
        let rem = tail(stk);
        let f1 = al_wrap((fuel - 1));
        if (al_truthy(&(xa_fev_clo_p(a))) || al_truthy(&(xa_fev_clo_p(b)))) {
            None
        } else if al_eq(a, b) {
            xa_fev_safe_equal(rem, f1)
        } else if (pairp(a) && pairp(b)) {
            xa_fev_safe_equal(cons(cons(head(a), head(b)), cons(cons(tail(a), tail(b)), rem)), f1)
        } else if (pairp(a) || pairp(b) || vecp(a) || vecp(b)) {
            if (vecp(a) && vecp(b)) {
                None
            } else {
                vec![true, None, f1]
            }
        } else if (a == b) {
            xa_fev_safe_equal(rem, f1)
        } else {
            vec![true, None, f1]
        }
    }
}

/// Verify an AST value fits within `lim` tree nodes before calling host `format-sexp`, returning remaining budget or -1.
// local
fn xa_fev_tree_ok(stk: Val, lim: Val) -> Val {
    if (lim <= 0) {
        -1
    } else if stk.is_none() {
        lim
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if pairp(x) {
            xa_fev_tree_ok(cons(head(x), cons(tail(x), rem)), al_wrap((lim - 1)))
        } else if vecp(x) {
            -1
        } else {
            xa_fev_tree_ok(rem, al_wrap((lim - 1)))
        }
    }
}

/// Safe `member` using fuel-bounded equality over a proper list; returns `(list t sublist-or-nil rem-fuel)` or `nil`.
pub fn xa_fev_safe_member(x: Val, xs: Val, fuel: Val) -> Val {
    if (fuel <= 0) {
        None
    } else if xs.is_none() {
        vec![true, None, fuel]
    } else if (!pairp(xs)) {
        None
    } else {
        let eqr = xa_fev_safe_equal(vec![cons(x, head(xs))], fuel);
        if eqr.is_none() {
            None
        } else if al_truthy(&(nth(1, eqr))) {
            vec![true, xs, nth(2, eqr)]
        } else {
            xa_fev_safe_member(x, tail(xs), nth(2, eqr))
        }
    }
}

/// Safe `assoc` using fuel-bounded equality over an alist of pairs; returns `(list t pair-or-nil rem-fuel rem-mem)` or `nil`.
// local
fn xa_fev_safe_assoc(k: Val, xs: Val, fuel: Val, mem: Val) -> Val {
    if (fuel <= 0) {
        None
    } else if xs.is_none() {
        vec![true, None, fuel, mem]
    } else if ((!pairp(xs)) || (!pairp(head(xs)))) {
        None
    } else {
        let eqr = xa_fev_safe_equal(vec![cons(k, head(head(xs)))], fuel);
        if eqr.is_none() {
            None
        } else if al_truthy(&(nth(1, eqr))) {
            vec![true, head(xs), nth(2, eqr), mem]
        } else {
            xa_fev_safe_assoc(k, tail(xs), nth(2, eqr), mem)
        }
    }
}

/// Drop `n` leading pairs from `xs` for `__xam_drop`.
// local
fn xa_fev_drop(n: Val, xs: Val) -> Val {
    if ((n <= 0) || xs.is_none() || (!pairp(xs))) {
        xs
    } else {
        xa_fev_drop(al_wrap((n - 1)), tail(xs))
    }
}

/// True when `x` is a host fixnum (non-f64 number fitting in signed 61-bit fixnum range).
// local
fn xa_fev_fixp(x: Val) -> Val {
    (if numberp(x) { (if (!f64p(x)) { xa_fixnum_fits(x) } else { None }) } else { None })
}

/// Variadic fixnum sum loop for `+` with 2+ arguments; returns `(list t sum fuel mem)` or `nil` on overflow/non-fixnum.
// local
fn xa_fev_sum_loop(xs: Val, acc: Val, fuel: Val, mem: Val) -> Val {
    if xs.is_none() {
        vec![true, acc, fuel, mem]
    } else if (!al_truthy(&(xa_fev_fixp(head(xs))))) {
        None
    } else {
        let r = (acc + head(xs));
        if al_truthy(&(xa_fixnum_fits(r))) {
            xa_fev_sum_loop(tail(xs), r, fuel, mem)
        } else {
            None
        }
    }
}

/// Variadic fixnum product loop for `*` with 2+ arguments; returns `(list t prod fuel mem)` or `nil` on overflow/non-fixnum.
// local
fn xa_fev_mul_loop(xs: Val, acc: Val, fuel: Val, mem: Val) -> Val {
    if xs.is_none() {
        vec![true, acc, fuel, mem]
    } else if (!al_truthy(&(xa_fev_fixp(head(xs))))) {
        None
    } else {
        let b = head(xs);
        if ((acc >= -100000000) && (acc <= 100000000) && (b >= -100000000) && (b <= 100000000)) {
            xa_fev_mul_loop(tail(xs), al_wrap((acc * b)), fuel, mem)
        } else {
            None
        }
    }
}

/// Safe fixnum arithmetic & comparisons; returns `(list t val fuel mem)` or `nil` on overflow/bignum/div0.
// local
fn xa_fev_bi_num(hn: Val, args: Val, fuel: Val, mem: Val) -> Val {
    if ((hn == "+") && pairp(args) && pairp(tail(args))) {
        xa_fev_sum_loop(args, 0, fuel, mem)
    } else if ((hn == "*") && pairp(args) && pairp(tail(args))) {
        xa_fev_mul_loop(args, 1, fuel, mem)
    } else if (pairp(args) && pairp(tail(args)) && tail(tail(args)).is_none()) {
        let a = head(args);
        let b = nth(1, args);
        if (al_truthy(&(xa_fev_fixp(a))) && al_truthy(&(xa_fev_fixp(b)))) {
            if (hn == "fx+") {
                let r = (a + b);
                if al_truthy(&(xa_fixnum_fits(r))) {
                    vec![true, r, fuel, mem]
                } else {
                    None
                }
            } else if ((hn == "fx-") || (hn == "-")) {
                let r = (a - b);
                if al_truthy(&(xa_fixnum_fits(r))) {
                    vec![true, r, fuel, mem]
                } else {
                    None
                }
            } else if (hn == "fx*") {
                if ((a >= -100000000) && (a <= 100000000) && (b >= -100000000) && (b <= 100000000)) {
                    vec![true, al_wrap((a * b)), fuel, mem]
                } else {
                    None
                }
            } else if (hn == "fx/") {
                if (b == 0) {
                    None
                } else {
                    vec![true, al_wrap(al_div(a, b)), fuel, mem]
                }
            } else if (hn == "/") {
                if (b == 0) {
                    None
                } else {
                    let r = al_div(a, b);
                    if al_truthy(&(xa_fixnum_fits(r))) {
                        vec![true, r, fuel, mem]
                    } else {
                        None
                    }
                }
            } else if ((hn == "fxmod") || (hn == "mod")) {
                if (b == 0) {
                    None
                } else {
                    vec![true, al_mod(a, b), fuel, mem]
                }
            } else if ((hn == "fx=") || (hn == "=")) {
                vec![true, (a == b), fuel, mem]
            } else if ((hn == "fx<") || (hn == "<")) {
                vec![true, (a < b), fuel, mem]
            } else if ((hn == "fx>") || (hn == ">")) {
                vec![true, (a > b), fuel, mem]
            } else if ((hn == "fx<=") || (hn == "<=")) {
                vec![true, (a <= b), fuel, mem]
            } else if ((hn == "fx>=") || (hn == ">=")) {
                vec![true, (a >= b), fuel, mem]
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

/// True when `v` is an internal direct-host evaluator closure object (must never leak as a vector or AST datum).
pub fn xa_fev_clo_p(v: Val) -> Val {
    (vecp(v) && ((v.len() == 4) && al_eq(v[0], sym("__fev_clo"))))
}

/// True when any node in bounded worklist `stk` is an internal direct-host closure object.
pub fn xa_fev_has_clo_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if al_truthy(&(xa_fev_clo_p(x))) {
            true
        } else if pairp(x) {
            xa_fev_has_clo_p(cons(head(x), cons(tail(x), rem)))
        } else {
            xa_fev_has_clo_p(rem)
        }
    }
}

/// Validate a proper list of strings for `bytes-concat` while charging fuel and summing byte lengths.
// local
fn xa_fev_safe_bcat_scan(xs: Val, tot: Val, fuel: Val, mem: Val) -> Val {
    if ((fuel <= 0) || (mem <= 0)) {
        None
    } else if xs.is_none() {
        cons(tot, fuel)
    } else if (pairp(xs) && stringp(head(xs))) {
        let nt = al_wrap((tot + head(xs).len()));
        if (al_wrap((mem - al_wrap((nt + 32)))) <= 0) {
            None
        } else {
            xa_fev_safe_bcat_scan(tail(xs), nt, al_wrap((fuel - 1)), mem)
        }
    } else {
        None
    }
}

/// Safe string/symbol/index builtins charging fuel & allocation bytes and rejecting bignum indices cleanly.
// local
fn xa_fev_bi_str(hn: Val, args: Val, n: Val, fuel: Val, mem: Val) -> Val {
    if (hn == "str") {
        if ((n == 1) &&
            al_truthy(&({
                let a = head(args);
                (a.is_none() || (al_eq(a, true) || (symbolp(a) || (stringp(a) || numberp(a)))))
            }))) {
            let s = head(args).to_string();
            let m1 = al_wrap((mem - al_wrap((s.len() + 32))));
            if (m1 <= 0) {
                None
            } else {
                vec![true, s, fuel, m1]
            }
        } else {
            None
        }
    } else if (hn == "symbol-to-string") {
        if ((n == 1) && symbolp(head(args))) {
            let s = symbol_to_string(head(args));
            let m1 = al_wrap((mem - al_wrap((s.len() + 32))));
            if (m1 <= 0) {
                None
            } else {
                vec![true, s, fuel, m1]
            }
        } else {
            None
        }
    } else if (hn == "bytes-byte") {
        if ((n == 1) &&
            al_truthy(&(xa_fev_fixp(head(args)))) &&
            (head(args) >= 0) &&
            (head(args) <= 255) &&
            (mem > 32)) {
            vec![true, bytes_byte(head(args)), fuel, al_wrap((mem - 32))]
        } else {
            None
        }
    } else if (hn == "bytes-u32") {
        if ((n == 1) &&
            al_truthy(&(xa_fev_fixp(head(args)))) &&
            (head(args) >= 0) &&
            (head(args) <= 4294967295) &&
            (mem > 32)) {
            vec![true, bytes_u32(head(args)), fuel, al_wrap((mem - 32))]
        } else {
            None
        }
    } else if (hn == "bytes-concat") {
        if (n == 1) {
            let sc = xa_fev_safe_bcat_scan(head(args), 0, fuel, mem);
            if sc.is_none() {
                None
            } else {
                let m1 = al_wrap((mem - al_wrap((head(sc) + 32))));
                if (m1 <= 0) {
                    None
                } else {
                    vec![true, bytes_concat(head(args)), tail(sc), m1]
                }
            }
        } else {
            None
        }
    } else if ((hn == "sym") || (hn == "string-to-symbol")) {
        if ((n == 1) && stringp(head(args)) && (head(args).len() > 0) && (head(args).len() <= 4096)) {
            let m1 = al_wrap((mem - al_wrap((head(args).len() + 32))));
            if (m1 <= 0) {
                None
            } else {
                vec![true, string_to_symbol(head(args)), fuel, m1]
            }
        } else if ((hn == "sym") && (n == 1) && symbolp(head(args))) {
            vec![true, head(args), fuel, mem]
        } else {
            None
        }
    } else if (hn == "string-downcase") {
        if ((n == 1) && stringp(head(args))) {
            let ln = head(args).len();
            let f1 = al_wrap((fuel - al_wrap((1 + (ln >> 4)))));
            let m1 = al_wrap((mem - al_wrap((ln + 32))));
            if ((f1 <= 0) || (m1 <= 0)) {
                None
            } else {
                vec![true, string_downcase(head(args)), f1, m1]
            }
        } else {
            None
        }
    } else if ((hn == "cat") || (hn == "string-append")) {
        xa_fev_safe_cat(args, 0, None, fuel, mem)
    } else if ((hn == "len") || (hn == "length") || (hn == "string-length")) {
        if (n == 1) {
            let a = head(args);
            if stringp(a) {
                vec![true, a.len(), fuel, mem]
            } else if ((!(hn == "string-length")) && vecp(a) && (!al_truthy(&(xa_fev_clo_p(a))))) {
                vec![true, a.len(), fuel, mem]
            } else if ((!(hn == "string-length")) && (a.is_none() || pairp(a))) {
                let pl = xa_fev_plen_lim(a, 0, fuel);
                if (pl >= 0) {
                    vec![true, pl, al_wrap((fuel - al_wrap((pl + 1)))), mem]
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else if ((hn == "sub") || (hn == "substring")) {
        if ((n == 3) &&
            stringp(head(args)) &&
            al_truthy(&(xa_fev_fixp(nth(1, args)))) &&
            al_truthy(&(xa_fev_fixp(nth(2, args))))) {
            let s = head(args);
            let i = nth(1, args);
            let j = nth(2, args);
            if ((i >= 0) && (i <= j) && (j <= s.len())) {
                let m1 = al_wrap((mem - al_wrap((al_wrap((j - i)) + 32))));
                if (m1 <= 0) {
                    None
                } else {
                    vec![true, (&s[i..j] /* approximate: byte-string sub, panics off a UTF-8 boundary */), fuel, m1]
                }
            } else {
                None
            }
        } else {
            None
        }
    } else if (hn == "string-find") {
        if ((n == 3) &&
            stringp(head(args)) &&
            stringp(nth(1, args)) &&
            al_truthy(&(xa_fev_fixp(nth(2, args))))) {
            let s = head(args);
            let i = nth(2, args);
            if ((i >= 0) && (i <= s.len())) {
                vec![true, string_find(s, nth(1, args), i), fuel, mem]
            } else {
                None
            }
        } else {
            None
        }
    } else if (hn == "string-eq-at") {
        if ((n == 3) &&
            stringp(head(args)) &&
            al_truthy(&(xa_fev_fixp(nth(1, args)))) &&
            stringp(nth(2, args)) &&
            (nth(1, args) >= 0)) {
            vec![true, string_eq_at(head(args), nth(1, args), nth(2, args)), fuel, mem]
        } else {
            None
        }
    } else if ((hn == "char-code-at") || (hn == "byte") || (hn == "at")) {
        if ((n == 2) && al_truthy(&(xa_fev_fixp(nth(1, args))))) {
            let a = head(args);
            let i = nth(1, args);
            if (stringp(a) && (i >= 0) && (i < a.len())) {
                vec![true, al_at(a, i), fuel, mem]
            } else if ((hn == "at") && vecp(a) && (!al_truthy(&(xa_fev_clo_p(a)))) && (i >= 0) && (i < a.len())) {
                vec![true, al_vec_ref(a, i), fuel, mem]
            } else if ((hn == "at") && pairp(a)) {
                xa_fev_safe_nth(i, a, fuel, mem)
            } else {
                None
            }
        } else {
            None
        }
    } else if (hn == "format-sexp") {
        if (n == 1) {
            let cap = (if (fuel < 8192) { fuel } else { 8192 });
            let rem = xa_fev_tree_ok(vec![head(args)], cap);
            if (rem < 0) {
                None
            } else {
                let fs = format_sexp(head(args));
                let m1 = al_wrap((mem - al_wrap((fs.len() + 32))));
                if (m1 <= 0) {
                    None
                } else {
                    vec![true, fs, al_wrap((fuel - al_wrap((cap - rem)))), m1]
                }
            }
        } else {
            None
        }
    } else {
        xa_fev_bi_num(hn, args, fuel, mem)
    }
}

/// Fast symbol-keyed dispatch for hot pure builtins in `xa-fev-apply-call`, falling back to string-keyed `xa-fev-apply-bi`.
pub fn xa_fev_apply_bi_sym(hd: Val, args: Val, fuel: Val, mem: Val) -> Val {
    if ((fuel <= 1) || (mem <= 0)) {
        None
    } else if al_eq(hd, sym("cons")) {
        if (pairp(args) && pairp(tail(args)) && tail(tail(args)).is_none() && (mem > 32)) {
            vec![true, cons(head(args), head(tail(args))), al_wrap((fuel - 3)), al_wrap((mem - 32))]
        } else {
            None
        }
    } else if al_eq(hd, sym("car")) {
        if (pairp(args) && tail(args).is_none() && pairp(head(args))) {
            vec![true, head(head(args)), al_wrap((fuel - 2)), mem]
        } else {
            None
        }
    } else if al_eq(hd, sym("cdr")) {
        if (pairp(args) && tail(args).is_none() && pairp(head(args))) {
            vec![true, tail(head(args)), al_wrap((fuel - 2)), mem]
        } else {
            None
        }
    } else if (al_eq(hd, sym("null")) || al_eq(hd, sym("not"))) {
        if (pairp(args) && tail(args).is_none()) {
            vec![true, head(args).is_none(), al_wrap((fuel - 2)), mem]
        } else {
            None
        }
    } else if al_eq(hd, sym("byte")) {
        if (pairp(args) &&
            pairp(tail(args)) &&
            tail(tail(args)).is_none() &&
            stringp(head(args)) &&
            al_truthy(&(xa_fev_fixp(head(tail(args)))))) {
            let s = head(args);
            let i = head(tail(args));
            if ((i >= 0) && (i < s.len())) {
                vec![true, al_at(s, i), al_wrap((fuel - 3)), mem]
            } else {
                None
            }
        } else {
            None
        }
    } else if (al_eq(hd, sym("=")) || al_eq(hd, sym("fx="))) {
        if (pairp(args) &&
            pairp(tail(args)) &&
            tail(tail(args)).is_none() &&
            al_truthy(&(xa_fev_fixp(head(args)))) &&
            al_truthy(&(xa_fev_fixp(head(tail(args)))))) {
            vec![true, (head(args) == head(tail(args))), al_wrap((fuel - 3)), mem]
        } else {
            None
        }
    } else if (al_eq(hd, sym("<")) || al_eq(hd, sym("fx<"))) {
        if (pairp(args) &&
            pairp(tail(args)) &&
            tail(tail(args)).is_none() &&
            al_truthy(&(xa_fev_fixp(head(args)))) &&
            al_truthy(&(xa_fev_fixp(head(tail(args)))))) {
            vec![true, (head(args) < head(tail(args))), al_wrap((fuel - 3)), mem]
        } else {
            None
        }
    } else if (al_eq(hd, sym(">=")) || al_eq(hd, sym("fx>="))) {
        if (pairp(args) &&
            pairp(tail(args)) &&
            tail(tail(args)).is_none() &&
            al_truthy(&(xa_fev_fixp(head(args)))) &&
            al_truthy(&(xa_fev_fixp(head(tail(args)))))) {
            vec![true, (head(args) >= head(tail(args))), al_wrap((fuel - 3)), mem]
        } else {
            None
        }
    } else if (al_eq(hd, sym("<=")) || al_eq(hd, sym("fx<="))) {
        if (pairp(args) &&
            pairp(tail(args)) &&
            tail(tail(args)).is_none() &&
            al_truthy(&(xa_fev_fixp(head(args)))) &&
            al_truthy(&(xa_fev_fixp(head(tail(args)))))) {
            vec![true, (head(args) <= head(tail(args))), al_wrap((fuel - 3)), mem]
        } else {
            None
        }
    } else if (al_eq(hd, sym("+")) || al_eq(hd, sym("fx+"))) {
        if (pairp(args) &&
            pairp(tail(args)) &&
            tail(tail(args)).is_none() &&
            al_truthy(&(xa_fev_fixp(head(args)))) &&
            al_truthy(&(xa_fev_fixp(head(tail(args)))))) {
            let r = (head(args) + head(tail(args)));
            if al_truthy(&(xa_fixnum_fits(r))) {
                vec![true, r, al_wrap((fuel - 3)), mem]
            } else {
                None
            }
        } else {
            xa_fev_apply_bi(hd.to_string(), args, fuel, mem)
        }
    } else if (al_eq(hd, sym("-")) || al_eq(hd, sym("fx-"))) {
        if (pairp(args) &&
            pairp(tail(args)) &&
            tail(tail(args)).is_none() &&
            al_truthy(&(xa_fev_fixp(head(args)))) &&
            al_truthy(&(xa_fev_fixp(head(tail(args)))))) {
            let r = (head(args) - head(tail(args)));
            if al_truthy(&(xa_fixnum_fits(r))) {
                vec![true, r, al_wrap((fuel - 3)), mem]
            } else {
                None
            }
        } else {
            None
        }
    } else if al_eq(hd, sym("bytes-byte")) {
        if (pairp(args) &&
            tail(args).is_none() &&
            al_truthy(&(xa_fev_fixp(head(args)))) &&
            (head(args) >= 0) &&
            (head(args) <= 255) &&
            (mem > 32)) {
            vec![true, bytes_byte(head(args)), al_wrap((fuel - 2)), al_wrap((mem - 32))]
        } else {
            None
        }
    } else {
        xa_fev_apply_bi(hd.to_string(), args, fuel, mem)
    }
}

/// Apply a pure builtin `hn` to evaluated argument list `args` charging fuel & allocation bytes; returns
/// `(list t val rem-fuel rem-mem)` or `nil` to fall back cleanly to the sandbox JIT.
pub fn xa_fev_apply_bi(hn: Val, args: Val, fuel: Val, mem: Val) -> Val {
    let n = xa_fev_plen_lim(args, 0, fuel);
    if (n < 0) {
        None
    } else {
        let f1 = al_wrap((fuel - al_wrap((n + 1))));
        if ((f1 <= 0) || (mem <= 0)) {
            None
        } else if (hn == "cons") {
            if ((n == 2) && (mem > 32)) {
                vec![true, cons(head(args), nth(1, args)), f1, al_wrap((mem - 32))]
            } else {
                None
            }
        } else if (hn == "car") {
            if ((n == 1) && pairp(head(args))) {
                vec![true, head(head(args)), f1, mem]
            } else {
                None
            }
        } else if (hn == "cdr") {
            if ((n == 1) && pairp(head(args))) {
                vec![true, tail(head(args)), f1, mem]
            } else {
                None
            }
        } else if (hn == "caar") {
            if ((n == 1) && pairp(head(args)) && pairp(head(head(args)))) {
                vec![true, head(head(head(args))), f1, mem]
            } else {
                None
            }
        } else if (hn == "cadr") {
            if ((n == 1) && pairp(head(args)) && pairp(tail(head(args)))) {
                vec![true, head(tail(head(args))), f1, mem]
            } else {
                None
            }
        } else if (hn == "cdar") {
            if ((n == 1) && pairp(head(args)) && pairp(head(head(args)))) {
                vec![true, tail(head(head(args))), f1, mem]
            } else {
                None
            }
        } else if (hn == "cddr") {
            if ((n == 1) && pairp(head(args)) && pairp(tail(head(args)))) {
                vec![true, tail(tail(head(args))), f1, mem]
            } else {
                None
            }
        } else if (hn == "list") {
            let m1 = al_wrap((mem - al_wrap((n * 32))));
            if (m1 <= 0) {
                None
            } else {
                vec![true, args, f1, m1]
            }
        } else if (hn == "append") {
            xa_fev_safe_append_loop(args, None, f1, mem)
        } else if (hn == "reverse") {
            if (n == 1) {
                let pl = xa_fev_plen_lim(head(args), 0, f1);
                if (pl < 0) {
                    None
                } else {
                    let m1 = al_wrap((mem - al_wrap((pl * 32))));
                    if (m1 <= 0) {
                        None
                    } else {
                        vec![true, reverse(head(args)), al_wrap((f1 - al_wrap((pl + 1)))), m1]
                    }
                }
            } else {
                None
            }
        } else if (hn == "nth") {
            if ((n == 2) && al_truthy(&(xa_fev_fixp(head(args))))) {
                xa_fev_safe_nth(head(args), nth(1, args), f1, mem)
            } else {
                None
            }
        } else if ((hn == "null") || (hn == "not")) {
            if (n == 1) {
                vec![true, head(args).is_none(), f1, mem]
            } else {
                None
            }
        } else if (hn == "pairp") {
            if (n == 1) {
                vec![true, pairp(head(args)), f1, mem]
            } else {
                None
            }
        } else if (hn == "symbolp") {
            if (n == 1) {
                vec![true, symbolp(head(args)), f1, mem]
            } else {
                None
            }
        } else if (hn == "stringp") {
            if (n == 1) {
                vec![true, stringp(head(args)), f1, mem]
            } else {
                None
            }
        } else if (hn == "numberp") {
            if (n == 1) {
                vec![true, numberp(head(args)), f1, mem]
            } else {
                None
            }
        } else if (hn == "f64p") {
            if (n == 1) {
                vec![true, f64p(head(args)), f1, mem]
            } else {
                None
            }
        } else if (hn == "vecp") {
            if ((n == 1) && (!al_truthy(&(xa_fev_clo_p(head(args)))))) {
                vec![true, vecp(head(args)), f1, mem]
            } else {
                None
            }
        } else if (hn == "eq") {
            if (n == 2) {
                let a = head(args);
                let b = nth(1, args);
                if (al_truthy(&(xa_fev_clo_p(a))) || al_truthy(&(xa_fev_clo_p(b)))) {
                    None
                } else if al_eq(a, b) {
                    vec![true, true, f1, mem]
                } else if ((stringp(a) && stringp(b)) ||
                    (f64p(a) && f64p(b)) ||
                    (numberp(a) && numberp(b) && (!al_truthy(&(xa_fev_fixp(a)))) && (!al_truthy(&(xa_fev_fixp(b)))))) {
                    None
                } else {
                    vec![true, None, f1, mem]
                }
            } else {
                None
            }
        } else if (hn == "equal") {
            if ((n == 2) &&
                (!al_truthy(&(xa_fev_clo_p(head(args))))) &&
                (!(al_truthy(&(xa_fev_clo_p(nth(1, args))))))) {
                let r = xa_fev_safe_equal(vec![cons(head(args), nth(1, args))], f1);
                if r.is_none() {
                    None
                } else {
                    vec![true, nth(1, r), nth(2, r), mem]
                }
            } else {
                None
            }
        } else if (hn == "member") {
            if (n == 2) {
                let r = xa_fev_safe_member(head(args), nth(1, args), f1);
                if r.is_none() {
                    None
                } else {
                    vec![true, nth(1, r), nth(2, r), mem]
                }
            } else {
                None
            }
        } else if (hn == "assoc") {
            if (n == 2) {
                xa_fev_safe_assoc(head(args), nth(1, args), f1, mem)
            } else {
                None
            }
        } else if (hn == "__xam_mg") {
            if ((n == 2) &&
                numberp(head(args)) &&
                (!f64p(head(args))) &&
                stringp(nth(1, args)) &&
                ((nth(1, args)).len() <= 1024)) {
                let res = string_to_symbol(concat("__mg_", concat(head(args).to_string(), concat("_", nth(1, args)))));
                let m1 = al_wrap((mem - 64));
                if (m1 <= 0) {
                    None
                } else {
                    vec![true, res, f1, m1]
                }
            } else {
                None
            }
        } else if (hn == "__xam_spl") {
            if (n == 1) {
                let pl = xa_fev_plen_lim(head(args), 0, f1);
                if (pl >= 0) {
                    vec![true, head(args), al_wrap((f1 - al_wrap((pl + 1)))), mem]
                } else {
                    None
                }
            } else {
                None
            }
        } else if (hn == "xa-std-proper-list-p") {
            if (n == 1) {
                let pl = xa_fev_plen_lim(head(args), 0, f1);
                if (pl >= 0) {
                    vec![true, true, al_wrap((f1 - al_wrap((pl + 1)))), mem]
                } else if (pl == -1) {
                    vec![true, None, f1, mem]
                } else {
                    None
                }
            } else {
                None
            }
        } else if (hn == "__xam_len") {
            if ((n == 2) && al_truthy(&(xa_fev_fixp(nth(1, args))))) {
                let pl = xa_fev_plen_lim(head(args), 0, f1);
                if (pl >= 0) {
                    vec![true, al_wrap((nth(1, args) + pl)), al_wrap((f1 - al_wrap((pl + 1)))), mem]
                } else if (pl == -1) {
                    vec![true, -1, f1, mem]
                } else {
                    None
                }
            } else {
                None
            }
        } else if (hn == "__xam_drop") {
            if ((n == 2) && al_truthy(&(xa_fev_fixp(head(args)))) && (head(args) >= 0) && (head(args) < f1)) {
                vec![true, xa_fev_drop(head(args), nth(1, args)), al_wrap((f1 - head(args))), mem]
            } else {
                None
            }
        } else if (hn == "error") {
            None
        } else {
            xa_fev_bi_str(hn, args, n, f1, mem)
        }
    }
}

/// Add `__mg_<id>_*` symbol `x` to `am` when valid (generic `>=` handles bignum ids safely).
// local
fn xa_umac_fw_mg_add(x: Val, am: Val) -> Val {
    if symbolp(x) {
        let s = string_downcase(x.to_string());
        if ((s.len() >= 7) &&
            al_truthy(&(string_eq_at(s, 0, "__mg_"))) &&
            (xa_umac_parse_mg_id_loop(s, 5, s.len(), 0) >= 0)) {
            map_put(am, s, true)
        } else {
            am
        }
    } else {
        am
    }
}

/// Collect all `__mg_<id>_*` symbols across AST worklist into map `am`.
pub fn xa_umac_fw_mgc(x: Val, rem: Val, am: Val) -> Val {
    if pairp(x) {
        let a = head(x);
        if (pairp(a) || vecp(a)) {
            xa_umac_fw_mgc(a, cons(tail(x), rem), am)
        } else {
            xa_umac_fw_mgc(tail(x), rem, xa_umac_fw_mg_add(a, am))
        }
    } else if vecp(x) {
        let r2 = xa_umac_push_vec(x, 0, x.len(), rem);
        if r2.is_none() {
            am
        } else {
            xa_umac_fw_mgc(head(r2), tail(r2), am)
        }
    } else if rem.is_none() {
        xa_umac_fw_mg_add(x, am)
    } else {
        xa_umac_fw_mgc(head(rem), tail(rem), xa_umac_fw_mg_add(x, am))
    }
}

/// Budget-charged check whether `s` is derived from a gensym prefix in `am` (`__mg_<id>_<pfx><non-alnum>...`);
/// returns `(cons matched-bool rem-bud)` or `nil` when `bud` is exhausted (sealing O(N^2) long-symbol CPU DoS).
// local
fn xa_umac_fw_derived_bud(s: Val, am: Val, i: Val, n: Val, bud: Val) -> Val {
    if (bud <= 0) {
        None
    } else if (i >= n) {
        cons(None, bud)
    } else if al_truthy(&({
        let c = al_at(s, i);
        (!(((c >= 48) && (c <= 57)) || ((c >= 97) && (c <= 122)) || ((c >= 65) && (c <= 90))))
    })) {
        let b1 = al_wrap((bud - al_wrap((i + 1))));
        if (b1 <= 0) {
            None
        } else if am.contains_key((&s[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */)) {
            cons(true, b1)
        } else {
            xa_umac_fw_derived_bud(s, am, al_wrap((i + 1)), n, b1)
        }
    } else {
        xa_umac_fw_derived_bud(s, am, al_wrap((i + 1)), n, al_wrap((bud - 1)))
    }
}

/// True when `sh` is one of the allowed `__xa_b_<builtin>` alias heads in macro output.
// local
fn xa_umac_fw_ok_bi_p(sh: Val) -> Val {
    if (sh.len() > 7) {
        if al_truthy(&(string_eq_at(sh, 0, "__xa_b_"))) {
            {
                let bn = (&sh[7..sh.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                (
                    (string_find(bn, "|", 0) < 0) &&
                    (string_find(
                        "|error|xa-try|read-file|mmap-file|write-file|append-file|bytes-write-file|sys-exec|proc-spawn|proc-write|proc-read-line|proc-wait|print|print-err|write-stdout|read-line|cli-args|sys-argv|sys-time-ns|sys-wall-seconds|sys-stat|sys-readdir|sys-lstat|sys-readlink|sys-getcwd|sys-mkdir|sys-rename|sys-unlink|make-pid|node-listen|node-connect|unix-listen|unix-accept|unix-connect|unix-read-line|unix-read-line-bounded|unix-write|unix-write-bounded|unix-close|shm-ring-attach|shm-ring-call|shm-ring-close|spawn|self|send|recv|recv-timeout|monitor|pmap|xa-write-elf-raw|xa-jit-call|xa-jit-sandbox|xa-jit-sandbox-stats|xa-jit-sandbox-isolated|",
                        concat("|", concat(bn, "|")),
                        0
                    ) >= 0)
                )
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Check whether lowercase symbol `target` appears anywhere in bounded AST worklist `stk`.
// local
fn xa_umac_fw_sym_in_p(stk: Val, target: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            if (string_downcase(x.to_string()) == target) {
                true
            } else {
                xa_umac_fw_sym_in_p(rem, target)
            }
        } else if pairp(x) {
            xa_umac_fw_sym_in_p(cons(head(x), cons(tail(x), rem)), target)
        } else if vecp(x) {
            xa_umac_fw_sym_in_p(xa_umac_push_vec(x, 0, x.len(), rem), target)
        } else {
            xa_umac_fw_sym_in_p(rem, target)
        }
    }
}

/// Bounded check that macro input `args` stays within `rem-nodes` (16,384) and nesting `max-d` (256), matching
/// sandbox pre-checks so oversized inputs fall back immediately to the real OS sandbox.
pub fn xa_umac_fw_arg_ok_p(stk: Val, rem_n: Val, max_d: Val) -> Val {
    if (rem_n <= 0) {
        None
    } else if stk.is_none() {
        true
    } else {
        let it = head(stk);
        let x = head(it);
        let d = tail(it);
        let rem = tail(stk);
        if (d > max_d) {
            None
        } else if pairp(x) {
            xa_umac_fw_arg_ok_p(cons(cons(head(x), al_wrap((d + 1))), cons(cons(tail(x), d), rem)), al_wrap((rem_n - 1)), max_d)
        } else if vecp(x) {
            None
        } else if (symbolp(x) && (x.to_string().len() > 4096)) {
            None
        } else if (stringp(x) && (x.len() > 4096)) {
            None
        } else {
            xa_umac_fw_arg_ok_p(rem, al_wrap((rem_n - 1)), max_d)
        }
    }
}

/// Compiled host mirror of `__xam_chk_out_l`: validates hygiene, privacy, gensyms (bignum-safe and budget-charged),
/// serializability, tree node budget `bud`, and nesting depth `<= 256`; returns `(cons gm rem-bud)` or `nil` on fallback.
pub fn xa_umac_fchk_out_l(stk: Val, args: Val, mid: Val, am: Val, hn: Val, ctx: Val, gm: Val, bud: Val) -> Val {
    if (bud <= 0) {
        None
    } else if stk.is_none() {
        cons(gm, bud)
    } else {
        let it = head(stk);
        let x = head(it);
        let d = tail(it);
        let rem = tail(stk);
        let b1 = al_wrap((bud - 1));
        if (d > 256) {
            None
        } else if symbolp(x) {
            let s = string_downcase(x.to_string());
            let sn = s.len();
            if (sn > 4096) {
                None
            } else if ((sn >= 5) &&
                (al_truthy(&(string_eq_at(s, 0, "__xa_"))) ||
                    ((sn >= 6) && al_truthy(&(string_eq_at(s, 0, "__xam_")))))) {
                None
            } else if al_truthy(&({
                let pm = (al_at(ctx, 2)).get(s);
                (
                    (!pm.is_none()) &&
                    ((!(pm == (al_at(ctx, 3)).get(hn))) && (xa_umac_fw_sym_in_p(vec![args], s)).is_none())
                )
            })) {
                None
            } else if ((sn >= 7) && al_truthy(&(string_eq_at(s, 0, "__mg_")))) {
                let id = xa_umac_parse_mg_id_loop(s, 5, sn, 0);
                if (id < 0) {
                    xa_umac_fchk_out_l(rem, args, mid, am, hn, ctx, gm, b1)
                } else if (id == mid) {
                    xa_umac_fchk_out_l(rem, args, mid, am, hn, ctx, map_put(gm, s, mid), b1)
                } else {
                    let am2 = if numberp(am) {
                        xa_obj_x64_str_set((al_at(ctx, 4)).get(hn), xa_umac_fw_mgc(args, None, HashMap::new()))
                    } else {
                        am
                    };
                    if am2.contains_key(s) {
                        xa_umac_fchk_out_l(rem, args, mid, am2, hn, ctx, gm, b1)
                    } else {
                        let dr = xa_umac_fw_derived_bud(s, am2, 7, sn, al_wrap((b1 - sn)));
                        if ((!dr.is_none()) &&
                            al_truthy(&(head(dr))) &&
                            al_truthy(&({
                                let ow = gm.get(s);
                                (ow.is_none() || (ow == mid))
                            }))) {
                            xa_umac_fchk_out_l(rem, args, mid, am2, hn, ctx, map_put(gm, s, mid), tail(dr))
                        } else {
                            None
                        }
                    }
                }
            } else {
                xa_umac_fchk_out_l(rem, args, mid, am, hn, ctx, gm, b1)
            }
        } else if pairp(x) {
            if (symbolp(head(x)) &&
                al_truthy(&({
                    let sh = string_downcase(head(x).to_string());
                    (if (sh == "__xa_vec_lit") { true } else { xa_umac_fw_ok_bi_p(sh) })
                }))) {
                xa_umac_fchk_out_l(cons(cons(tail(x), al_wrap((d + 1))), rem), args, mid, am, hn, ctx, gm, b1)
            } else {
                xa_umac_fchk_out_l(cons(cons(head(x), al_wrap((d + 1))), cons(cons(tail(x), d), rem)), args, mid, am, hn, ctx, gm, b1)
            }
        } else if vecp(x) {
            None
        } else if (x.is_none() || numberp(x) || f64p(x) || stringp(x)) {
            xa_umac_fchk_out_l(rem, args, mid, am, hn, ctx, gm, b1)
        } else {
            None
        }
    }
}

/// True when symbol string `s` (length `n`) spells `module`, `import`, `newtype`, or `<alias>/newtype` (case-insensitive).
// local
fn xa_umac_decl_cand_p(s: Val, n: i64) -> bool {
    if (n == 6) {
        let c0 = al_at(s, 0);
        let c1 = al_at(s, 1);
        if (((c0 == 109) || (c0 == 77)) && ((c1 == 111) || (c1 == 79))) {
            (string_downcase(s) == "module")
        } else if (((c0 == 105) || (c0 == 73)) && ((c1 == 109) || (c1 == 77))) {
            (string_downcase(s) == "import")
        } else {
            None
        }
    } else if (n == 7) {
        let c0 = al_at(s, 0);
        let c1 = al_at(s, 1);
        (
            ((c0 == 110) || (c0 == 78)) &&
            (((c1 == 101) || (c1 == 69)) && (string_downcase(s) == "newtype"))
        )
    } else if ((n > 8) && (al_at(s, al_wrap((n - 8))) == 47)) {
        let c1 = al_at(s, al_wrap((n - 7)));
        let c2 = al_at(s, al_wrap((n - 6)));
        if ((c1 == 110) || (c1 == 78)) {
            if ((c2 == 101) || (c2 == 69)) {
                string_eq_at(string_downcase(s), al_wrap((n - 8)), "/newtype")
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

/// Inspect symbol `x` and update fused prescan flags (bit 2: `__*`, bit 32: `__mg_*`).
// local
fn xa_umac_ps_sym(x: Val, fl: i64) -> i64 {
    let s = x.to_string();
    let n = s.len();
    if ((n >= 2) && (al_at(s, 0) == 95) && (al_at(s, 1) == 95)) {
        let fl1 = (fl | 2);
        if ((n >= 7) &&
            (al_at(s, 4) == 95) &&
            al_truthy(&({
                let c2 = al_at(s, 2);
                let c3 = al_at(s, 3);
                (((c2 == 109) || (c2 == 77)) && ((c3 == 103) || (c3 == 71)))
            }))) {
            (fl1 | 32)
        } else {
            fl1
        }
    } else {
        fl
    }
}

/// Fast zero-alloc cdr-spine prescan inside a single form body (below declaration level), updating `fl`
/// (bit 1: vecp or f64p, bit 2: `__*`, bit 4: nested decl head, bit 32: `__mg_*`). Over-approximates across `quote`
/// heads so `case`/`match`/`let` clauses headed by `quote` never bypass `xa-nt-desugar-forms` or `xa-mod-chk-nested-modimp`.
// local
fn xa_umac_ps_walk(x: Val, is_hd: Val, stk: Val, fl: i64) -> i64 {
    if pairp(x) {
        let hd = head(x);
        let tl = tail(x);
        if pairp(hd) {
            let hd0 = head(hd);
            let fl1 = if (symbolp(hd0) && (!hd0.is_none())) {
                {
                    let s = hd0.to_string();
                    let n = s.len();
                    let fl0 = xa_umac_ps_sym(hd0, fl);
                    if al_truthy(&(xa_umac_decl_cand_p(s, n))) {
                        (fl0 | 4)
                    } else {
                        fl0
                    }
                }
            } else {
                fl
            };
            xa_umac_ps_walk((if symbolp(hd0) { tail(hd) } else { hd }), (!symbolp(hd0)), (if tl.is_none() { stk } else { cons(cons(tl, None), stk) }), fl1)
        } else if (symbolp(hd) && (!hd.is_none())) {
            let fl0 = xa_umac_ps_sym(hd, fl);
            let fl1 = if (al_truthy(&(is_hd)) && al_truthy(&(xa_umac_decl_cand_p(hd.to_string(), hd.to_string().len())))) {
                (fl0 | 4)
            } else {
                fl0
            };
            xa_umac_ps_walk(tl, None, stk, fl1)
        } else if vecp(hd) {
            xa_umac_ps_walk(tl, None, xa_umac_push_vec_q(hd, 0, hd.len(), stk), (fl | 1))
        } else if f64p(hd) {
            xa_umac_ps_walk(tl, None, stk, (fl | 1))
        } else {
            xa_umac_ps_walk(tl, None, stk, fl)
        }
    } else if (symbolp(x) && (!x.is_none())) {
        let fl1 = xa_umac_ps_sym(x, fl);
        if stk.is_none() {
            fl1
        } else {
            let it = head(stk);
            xa_umac_ps_walk(head(it), tail(it), tail(stk), fl1)
        }
    } else if vecp(x) {
        let s1 = xa_umac_push_vec_q(x, 0, x.len(), stk);
        let fl1 = (fl | 1);
        if s1.is_none() {
            fl1
        } else {
            let it = head(s1);
            xa_umac_ps_walk(head(it), tail(it), tail(s1), fl1)
        }
    } else if f64p(x) {
        let fl1 = (fl | 1);
        if stk.is_none() {
            fl1
        } else {
            let it = head(stk);
            xa_umac_ps_walk(head(it), tail(it), tail(stk), fl1)
        }
    } else if stk.is_none() {
        fl
    } else {
        let it = head(stk);
        xa_umac_ps_walk(head(it), tail(it), tail(stk), fl)
    }
}

/// Push elements of vector `v[i..n)` (`is-hd` true per element) onto prescan stack `stk`.
// local
fn xa_umac_push_vec_q(v: Val, i: i64, n: i64, stk: Val) -> Val {
    if (i >= n) {
        stk
    } else {
        xa_umac_push_vec_q(v, al_wrap((i + 1)), n, cons(cons(al_at(v, i), true), stk))
    }
}

/// Tail-recursive worker for `xa-umac-prescan-top` using explicit continuation stack `stk` for top-level `(module ...)` bodies.
// local
fn xa_umac_prescan_top_stk(forms: Val, in_mod: Val, stk: Val, fl: i64) -> i64 {
    if (!pairp(forms)) {
        let fl1 = (if forms.is_none() { fl } else { xa_umac_ps_walk(forms, true, None, fl) });
        if stk.is_none() {
            fl1
        } else {
            xa_umac_prescan_top_stk(head(head(stk)), tail(head(stk)), tail(stk), fl1)
        }
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (pairp(f) && symbolp(head(f)) && (!head(f).is_none())) {
            let hd = head(f);
            let s = hd.to_string();
            let n = s.len();
            let fl0 = xa_umac_ps_sym(hd, fl);
            if ((n == 6) &&
                al_truthy(&({
                    let c0 = al_at(s, 0);
                    ((c0 == 109) || (c0 == 77))
                })) &&
                (string_downcase(s) == "module")) {
                let fl1 = (if al_truthy(&(in_mod)) { (fl0 | 12) } else { (fl0 | 8) });
                if ((!al_truthy(&(in_mod))) && pairp(tail(f))) {
                    xa_umac_prescan_top_stk(tail(tail(f)), true, cons(cons(rem, None), stk), xa_umac_ps_walk(head(tail(f)), true, None, fl1))
                } else {
                    xa_umac_prescan_top_stk(rem, in_mod, stk, xa_umac_ps_walk(tail(f), None, None, fl1))
                }
            } else if ((n == 6) &&
                al_truthy(&({
                    let c0 = al_at(s, 0);
                    ((c0 == 105) || (c0 == 73))
                })) &&
                (string_downcase(s) == "import")) {
                xa_umac_prescan_top_stk(rem, in_mod, stk, xa_umac_ps_walk(tail(f), None, None, (fl0 | 8)))
            } else if al_truthy(&(xa_umac_decl_cand_p(s, n))) {
                let low = string_downcase(s);
                let fl1 = (if al_truthy(&(xa_nt_head_any_p(low))) { (fl0 | 16) } else { fl0 });
                xa_umac_prescan_top_stk(rem, in_mod, stk, xa_umac_ps_walk(tail(f), None, None, fl1))
            } else {
                xa_umac_prescan_top_stk(rem, in_mod, stk, xa_umac_ps_walk(tail(f), None, None, fl0))
            }
        } else {
            xa_umac_prescan_top_stk(rem, in_mod, stk, xa_umac_ps_walk(f, true, None, fl))
        }
    }
}

/// Scan one top-level or direct module-body form list `forms` for the fused `xa-expand-user-macros-pm` prescan:
/// bit 1 `vecp`, bit 2 non-quoted `__*`, bit 4 nested decl, bit 8 top `module`/`import`, bit 16 top/mod `newtype`, bit 32 `__mg_*`.
pub fn xa_umac_prescan_top(forms: Val, in_mod: Val, fl: i64) -> i64 {
    xa_umac_prescan_top_stk(forms, in_mod, None, fl)
}

/// Fast post-expansion `xa-nt-desugar-forms` skipping `xa-nt-chk-nested` when no `newtype` candidate appears anywhere.
pub fn xa_umac_nt_desugar_fast(forms: Val) -> Val {
    let pf = xa_umac_prescan_top(forms, None, 0);
    if ((pf & 20) == 0) {
        forms
    } else {
        xa_nt_desugar_forms(forms)
    }
}

/// Build symbol-keyed `!map` `csym` from candidate map key list `ks` (lowercase symbol -> lowercase name string).
// !unique: acc: !map, -> !map
pub fn xa_umac_cmap_syms(ks: Val, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ks.is_none() {
        acc
    } else {
        xa_umac_cmap_syms(tail(ks), map_put(acc, string_to_symbol(head(ks)), head(ks)))
    }
}

/// Direct-spine candidate symbol collector caching lowercase non-candidate symbols as `0` in `!map` `csym`.
// local
// !unique: csym: !map
fn xa_umac_syms_in_walk(forms: Val, cmap: Val, dups: Val, x: Val, stk: Val, csym: HashMap<Val, Val>, out: Val) -> Val {
    if pairp(x) {
        let hd = head(x);
        let tl = tail(x);
        if pairp(hd) {
            xa_umac_syms_in_walk(forms, cmap, dups, hd, (if tl.is_none() { stk } else { cons(tl, stk) }), csym, out)
        } else if (symbolp(hd) && (!hd.is_none())) {
            let r0 = csym.get(hd);
            if al_eq(r0, 0) {
                if (!tl.is_none()) {
                    xa_umac_syms_in_walk(forms, cmap, dups, tl, stk, csym, out)
                } else if pairp(stk) {
                    xa_umac_syms_in_walk(forms, cmap, dups, head(stk), tail(stk), csym, out)
                } else {
                    xa_umac_syms_in_next(forms, cmap, dups, csym, out)
                }
            } else if (!r0.is_none()) {
                let o1 = cons(r0, out);
                if (!tl.is_none()) {
                    xa_umac_syms_in_walk(forms, cmap, dups, tl, stk, csym, o1)
                } else if pairp(stk) {
                    xa_umac_syms_in_walk(forms, cmap, dups, head(stk), tail(stk), csym, o1)
                } else {
                    xa_umac_syms_in_next(forms, cmap, dups, csym, o1)
                }
            } else {
                let s = hd.to_string();
                let up = xa_str_has_upper_p(s, 0, s.len());
                let low = (if al_truthy(&(up)) { string_downcase(s) } else { s });
                let hit = (if al_truthy(&(up)) { xa_sb_has_p(low, cmap) } else { None });
                let o1 = (if al_truthy(&(hit)) { cons(low, out) } else { out });
                let c1: HashMap<Val, Val> = map_put(csym, hd, (if al_truthy(&(hit)) { low } else { 0 })); // !unique
                if (!tl.is_none()) {
                    xa_umac_syms_in_walk(forms, cmap, dups, tl, stk, c1, o1)
                } else if pairp(stk) {
                    xa_umac_syms_in_walk(forms, cmap, dups, head(stk), tail(stk), c1, o1)
                } else {
                    xa_umac_syms_in_next(forms, cmap, dups, c1, o1)
                }
            }
        } else if vecp(hd) {
            xa_umac_syms_in_walk(forms, cmap, dups, (if tl.is_none() { None } else { tl }), xa_umac_push_vec(hd, 0, hd.len(), stk), csym, out)
        } else if (!tl.is_none()) {
            xa_umac_syms_in_walk(forms, cmap, dups, tl, stk, csym, out)
        } else if pairp(stk) {
            xa_umac_syms_in_walk(forms, cmap, dups, head(stk), tail(stk), csym, out)
        } else {
            xa_umac_syms_in_next(forms, cmap, dups, csym, out)
        }
    } else if (symbolp(x) && (!x.is_none())) {
        let r0 = csym.get(x);
        if al_eq(r0, 0) {
            if pairp(stk) {
                xa_umac_syms_in_walk(forms, cmap, dups, head(stk), tail(stk), csym, out)
            } else {
                xa_umac_syms_in_next(forms, cmap, dups, csym, out)
            }
        } else if (!r0.is_none()) {
            if pairp(stk) {
                xa_umac_syms_in_walk(forms, cmap, dups, head(stk), tail(stk), csym, cons(r0, out))
            } else {
                xa_umac_syms_in_next(forms, cmap, dups, csym, cons(r0, out))
            }
        } else {
            let s = x.to_string();
            let up = xa_str_has_upper_p(s, 0, s.len());
            let low = (if al_truthy(&(up)) { string_downcase(s) } else { s });
            let hit = (if al_truthy(&(up)) { xa_sb_has_p(low, cmap) } else { None });
            let o1 = (if al_truthy(&(hit)) { cons(low, out) } else { out });
            let c1: HashMap<Val, Val> = map_put(csym, x, (if al_truthy(&(hit)) { low } else { 0 })); // !unique
            if pairp(stk) {
                xa_umac_syms_in_walk(forms, cmap, dups, head(stk), tail(stk), c1, o1)
            } else {
                xa_umac_syms_in_next(forms, cmap, dups, c1, o1)
            }
        }
    } else if vecp(x) {
        let s1 = xa_umac_push_vec(x, 0, x.len(), stk);
        if pairp(s1) {
            xa_umac_syms_in_walk(forms, cmap, dups, head(s1), tail(s1), csym, out)
        } else {
            xa_umac_syms_in_next(forms, cmap, dups, csym, out)
        }
    } else if pairp(stk) {
        xa_umac_syms_in_walk(forms, cmap, dups, head(stk), tail(stk), csym, out)
    } else {
        xa_umac_syms_in_next(forms, cmap, dups, csym, out)
    }
}

/// Advance fused non-candidate symbol scan to the next non-prunable top-level form.
// !unique: csym: !map
pub fn xa_umac_syms_in_next(forms: Val, cmap: Val, dups: Val, csym: HashMap<Val, Val>, out: Val) -> Val {
    if forms.is_none() {
        out
    } else {
        let f = head(forms);
        if al_truthy(&(xa_umac_is_prunable_cand_p(f, cmap, dups))) {
            xa_umac_syms_in_next(tail(forms), cmap, dups, csym, out)
        } else {
            xa_umac_syms_in_walk(tail(forms), cmap, dups, f, None, csym, out)
        }
    }
}

