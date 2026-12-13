// [Alien pure view (rust) | 72 fns, 0 structs | 0 effectful]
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

/// True when string s starts with prefix p.
pub fn xa_be_leaf_md_prefix_p(s: Val, p: Val) -> Val {
    if stringp(s) {
        (if (s.len() >= p.len()) { string_eq_at(s, 0, p) } else { None })
    } else {
        None
    }
}

/// Label of a label instruction (x86-64 `(0 l)`, AArch64 `(lbl l)`), or nil.
pub fn xa_be_leaf_md_lbl(ins: Val, isa: Val) -> Val {
    if (pairp(ins) && (head(ins) == (if (isa == "x86-64") { 0 } else { sym("lbl") }))) {
        nth(1, ins)
    } else {
        None
    }
}

/// Collect `(c-sym . fast-insts)` for every `xa_lf_fast_<c-sym>` body of code (instructions after the fast label up to
/// the `xa_lf_slow_<c-sym>` label).
pub fn xa_be_leaf_md_bodies(code: Val, isa: Val, acc: Val) -> Val {
    if code.is_none() {
        reverse(acc)
    } else {
        let l = xa_be_leaf_md_lbl(head(code), isa);
        if al_truthy(&(xa_be_leaf_md_prefix_p(l, "xa_lf_fast_"))) {
            let c = (&l[11..l.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let r = xa_be_leaf_md_until(tail(code), isa, xa_be_leaf_slow_lbl(c), None);
            xa_be_leaf_md_bodies(tail(r), isa, (if head(r).is_none() { acc } else { cons(cons(c, head(r)), acc) }))
        } else {
            xa_be_leaf_md_bodies(tail(code), isa, acc)
        }
    }
}

/// `(insts . rest)`: the instructions of xs before label stop (insts nil when stop never appears).
pub fn xa_be_leaf_md_until(xs: Val, isa: Val, stop: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(None, None)
    } else if (xa_be_leaf_md_lbl(head(xs), isa) == stop) {
        cons(reverse(acc), xs)
    } else {
        xa_be_leaf_md_until(tail(xs), isa, stop, cons(head(xs), acc))
    }
}

/// Instructions of xs after label l (nil when absent).
pub fn xa_be_leaf_md_after(xs: Val, isa: Val, l: Val) -> Val {
    if xs.is_none() {
        None
    } else if (xa_be_leaf_md_lbl(head(xs), isa) == l) {
        tail(xs)
    } else {
        xa_be_leaf_md_after(tail(xs), isa, l)
    }
}

/// x86-64 save slots `(kind reg off)` read from the bailout stub's restores (`mov r, [rbp+off]` / `movsd x, [rbp+off]`).
pub fn xa_be_x64_leaf_md_restores(xs: Val, acc: Val) -> Val {
    if (pairp(xs) && (head(head(xs)) == 2) && (nth(2, head(xs)) == 5)) {
        xa_be_x64_leaf_md_restores(tail(xs), cons(vec![sym("g"), nth(1, head(xs)), nth(3, head(xs))], acc))
    } else if (pairp(xs) && (head(head(xs)) == 95) && (nth(2, head(xs)) == 5)) {
        xa_be_x64_leaf_md_restores(tail(xs), cons(vec![sym("f"), nth(1, head(xs)), nth(3, head(xs))], acc))
    } else {
        reverse(acc)
    }
}

/// AArch64 save slots read from the bailout stub's `ldur-x` / `ldur-d` restores via x29.
pub fn xa_be_a64_leaf_md_restores(xs: Val, acc: Val) -> Val {
    if (pairp(xs) && al_eq(head(head(xs)), sym("ldur-x")) && (nth(2, head(xs)) == 29)) {
        xa_be_a64_leaf_md_restores(tail(xs), cons(vec![sym("g"), nth(1, head(xs)), nth(3, head(xs))], acc))
    } else if (pairp(xs) && al_eq(head(head(xs)), sym("ldur-d")) && (nth(2, head(xs)) == 29)) {
        xa_be_a64_leaf_md_restores(tail(xs), cons(vec![sym("f"), nth(1, head(xs)), nth(3, head(xs))], acc))
    } else {
        reverse(acc)
    }
}

/// x86-64 pushes after `push rbp; mov rbp, rsp` (callee-saved set in push order).
pub fn xa_be_x64_leaf_md_pushes(xs: Val, acc: Val) -> Val {
    if (pairp(xs) && (head(head(xs)) == 18)) {
        xa_be_x64_leaf_md_pushes(tail(xs), cons(nth(1, head(xs)), acc))
    } else {
        reverse(acc)
    }
}

/// AArch64 callee-saved registers of the `stp-off r1 r2 29 k` pairs after the allocation (an xzr partner skipped).
pub fn xa_be_a64_leaf_md_pairs(xs: Val, acc: Val) -> Val {
    if (pairp(xs) && al_eq(head(head(xs)), sym("stp-off")) && (nth(3, head(xs)) == 29)) {
        xa_be_a64_leaf_md_pairs(tail(xs), {
            let a1 = cons(nth(1, head(xs)), acc);
            if (nth(2, head(xs)) == 31) {
                a1
            } else {
                cons(nth(2, head(xs)), a1)
            }
        })
    } else {
        reverse(acc)
    }
}

/// Recover and check the descriptor of a fast body: `#(desc tier)` or nil. The descriptor is rebuilt from the
/// canonical prologue / stub, regenerated by the template emitter and compared exactly, and checked by
/// `xa-be-leaf-desc-ok-p`.
pub fn xa_be_leaf_md_desc(insts: Val, c_sym: Val, isa: Val, abi: Val) -> Val {
    let bail = xa_be_leaf_bail_lbl(c_sym);
    let stub = xa_be_leaf_md_after(insts, isa, bail);
    let tier = (if al_truthy(&(xa_be_leaf_md_has_lbl_p(insts, isa, bail))) { 2 } else { 1 });
    let x64_p = (isa == "x86-64");
    if (al_truthy(&(x64_p)) && (!(head(insts) == vec![18, 5]))) {
        vec![xa_be_leaf_frameless_desc(isa, abi), tier]
    } else if ((!al_truthy(&(x64_p))) && (!(head(insts) == vec![sym("stp-pre"), 29, 30, 31, -2]))) {
        vec![xa_be_leaf_frameless_desc(isa, abi), tier]
    } else {
        let saves = if (tier == 2) {
            if al_truthy(&(x64_p)) {
                xa_be_x64_leaf_md_restores(stub, None)
            } else {
                xa_be_a64_leaf_md_restores(stub, None)
            }
        } else {
            None
        };
        let a64_sub_p = if (!al_truthy(&(x64_p))) {
            {
                let si = xa_be_leaf_md_nth(insts, 2);
                (pairp(si) && (al_eq(head(si), sym("sub-i")) && ((nth(1, si) == 31) && (nth(2, si) == 31))))
            }
        } else {
            None
        };
        let cs = if al_truthy(&(x64_p)) {
            xa_be_x64_leaf_md_pushes(tail(tail(insts)), None)
        } else {
            xa_be_a64_leaf_md_pairs((if al_truthy(&(a64_sub_p)) { tail(tail(tail(insts))) } else { tail(tail(insts)) }), None)
        };
        let k = xa_list_len(cs);
        let sub_ins = if al_truthy(&(x64_p)) {
            xa_be_leaf_md_nth(insts, al_wrap((2 + k)))
        } else {
            xa_be_leaf_md_nth(insts, 2)
        };
        let n = (if (al_truthy(&(x64_p)) && pairp(sub_ins) && (head(sub_ins) == 12) && (nth(1, sub_ins) == 4)) { nth(2, sub_ins) } else { (if al_truthy(&(x64_p)) { 0 } else { (if al_truthy(&(a64_sub_p)) { nth(3, sub_ins) } else { 0 }) }) });
        let d = xa_be_leaf_mk_desc(isa, abi, true, (tier == 2), cs, n, saves);
        let pro = (if al_truthy(&(x64_p)) { xa_be_x64_leaf_prologue(d) } else { xa_be_a64_leaf_prologue(d) });
        if ((n >= 0) &&
            al_truthy(&(xa_be_leaf_md_starts_p(insts, pro))) &&
            al_truthy(&(xa_be_leaf_desc_ok_p(d, tier)))) {
            vec![d, tier]
        } else {
            None
        }
    }
}

/// True when label l is defined in xs.
pub fn xa_be_leaf_md_has_lbl_p(xs: Val, isa: Val, l: Val) -> Val {
    if xs.is_none() {
        None
    } else if (xa_be_leaf_md_lbl(head(xs), isa) == l) {
        true
    } else {
        xa_be_leaf_md_has_lbl_p(tail(xs), isa, l)
    }
}

/// Element i of xs, or nil.
pub fn xa_be_leaf_md_nth(xs: Val, i: Val) -> Val {
    if (i < xa_list_len(xs)) {
        nth(i, xs)
    } else {
        None
    }
}

/// True when list xs begins with list p.
pub fn xa_be_leaf_md_starts_p(xs: Val, p: Val) -> Val {
    if p.is_none() {
        true
    } else if xs.is_none() {
        None
    } else if (head(xs) == head(p)) {
        xa_be_leaf_md_starts_p(tail(xs), tail(p))
    } else {
        None
    }
}

/// Byte size of instruction ins at absolute text offset pos.
pub fn xa_be_leaf_md_size(ins: Val, pos: Val, isa: Val) -> Val {
    if (isa == "x86-64") {
        xa_inst_size_opts(ins, pos, None)
    } else {
        xa_be_a64_form_size(ins, pos)
    }
}

/// Vector of the end offset (relative to base) of every instruction of xs, starting at absolute offset base.
pub fn xa_be_leaf_md_ends(xs: Val, isa: Val, base: Val, pos: Val, acc: Val) -> Val {
    if xs.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let np = al_wrap((pos + xa_be_leaf_md_size(head(xs), pos, isa)));
        xa_be_leaf_md_ends(tail(xs), isa, base, np, cons(al_wrap((np - base)), acc))
    }
}

/// Number of prologue instructions that change the CFA or save a nonvolatile: x86-64 `push rbp`, `mov rbp, rsp`,
/// the k pushes and the allocation when n > 0; AArch64 `stp x29, x30`, `mov x29, sp`, optional `sub sp`, and pairs.
pub fn xa_be_leaf_md_npro(d: Val) -> Val {
    let k = xa_list_len(xa_be_leaf_desc_cs(d));
    let alloc_p = (xa_be_leaf_desc_n(d) > 0);
    if (!al_truthy(&(xa_be_leaf_desc_framed_p(d)))) {
        0
    } else if (xa_be_leaf_desc_isa(d) == "x86-64") {
        al_wrap((2 + al_wrap((k + (if al_truthy(&(alloc_p)) { 1 } else { 0 })))))
    } else {
        al_wrap((2 + al_wrap(((if al_truthy(&(alloc_p)) { 1 } else { 0 }) + (al_wrap((k + 1)) >> 1)))))
    }
}

/// Epilogue instruction count before the tail (x86-64 `[add] pops pop-rbp`; AArch64 `ldp pairs, mov sp, ldp-post`).
pub fn xa_be_leaf_md_epi_n(d: Val) -> Val {
    let k = xa_list_len(xa_be_leaf_desc_cs(d));
    if (xa_be_leaf_desc_isa(d) == "x86-64") {
        al_wrap((k + (if (xa_be_leaf_desc_n(d) > 0) { 2 } else { 1 })))
    } else {
        al_wrap(((al_wrap((k + 1)) >> 1) + 2))
    }
}

/// Epilogues `(kind start ends)` of the code vector: one per `ret` or bailout jump to slow (framed bodies only).
pub fn xa_be_leaf_md_epis(code: Val, ends: Val, i: Val, d: Val, slow: Val, acc: Val) -> Val {
    if (i >= code.len()) {
        reverse(acc)
    } else {
        let ins = al_vec_ref(code, i);
        let isa = xa_be_leaf_desc_isa(d);
        let ret_p = (ins == (if (isa == "x86-64") { vec![21] } else { vec![sym("ret")] }));
        let bail_p = (ins == (if (isa == "x86-64") { vec![7, slow] } else { vec![sym("b"), slow] }));
        let m = xa_be_leaf_md_epi_n(d);
        if ((al_truthy(&(ret_p)) || al_truthy(&(bail_p))) && (i >= m)) {
            xa_be_leaf_md_epis(code, ends, al_wrap((i + 1)), d, slow, cons(
                vec![
                    (if al_truthy(&(ret_p)) { 0 } else { 1 }),
                    (if (al_wrap((i - m)) > 0) { al_vec_ref(ends, al_wrap((al_wrap((i - m)) - 1))) } else { 0 }),
                    xa_be_leaf_md_slice(ends, al_wrap((i - m)), al_wrap((i + 1)), None)
                ],
                acc
            ))
        } else {
            xa_be_leaf_md_epis(code, ends, al_wrap((i + 1)), d, slow, acc)
        }
    }
}

/// Elements [i, j) of vector v as a list.
pub fn xa_be_leaf_md_slice(v: Val, i: Val, j: Val, acc: Val) -> Val {
    if (i >= j) {
        reverse(acc)
    } else {
        xa_be_leaf_md_slice(v, al_wrap((i + 1)), j, cons(al_vec_ref(v, i), acc))
    }
}

/// Offset of the text symbol named nm among ObjBundle symbol records defs, or -1.
pub fn xa_be_leaf_md_off(defs: Val, nm: Val) -> Val {
    if defs.is_none() {
        -1
    } else if ((xa_obj_sym_name(head(defs)) == nm) && al_eq(xa_obj_sym_sec(head(defs)), sym("text"))) {
        xa_obj_sym_off(head(defs))
    } else {
        xa_be_leaf_md_off(tail(defs), nm)
    }
}

/// Smallest offset > off of a non-dot text symbol of defs (the next owner), else lim.
pub fn xa_be_leaf_md_next(defs: Val, off: Val, lim: Val) -> Val {
    if defs.is_none() {
        lim
    } else if al_truthy(&({
        let d = head(defs);
        (
            al_eq(xa_obj_sym_sec(d), sym("text")) &&
            (
                (xa_obj_sym_off(d) > off) &&
                (
                    (xa_obj_sym_off(d) < lim) &&
                    (stringp(xa_obj_sym_name(d)) && (!al_truthy(&(xa_obj_dot_lbl_p(xa_obj_sym_name(d))))))
                )
            )
        )
    })) {
        xa_be_leaf_md_next(tail(defs), off, xa_obj_sym_off(head(defs)))
    } else {
        xa_be_leaf_md_next(tail(defs), off, lim)
    }
}

/// x86-64 instruction end offsets (relative to fast-off) of every MIR instruction of insts, read from the ENCODED
/// bytes of text (the assembler may shorten branches, so MIR sizes are not used): each non-label instruction consumes
/// one decoded instruction, alignment padding consumes decoded NOPs up to the next 16-byte boundary, labels are empty.
/// Returns the vector of ends, or nil unless the walk ends exactly at slow-off.
pub fn xa_be_leaf_md_x64_ends(insts: Val, text: Val, pos: Val, fast_off: Val, slow_off: Val, acc: Val) -> Val {
    if insts.is_none() {
        if (pos == slow_off) {
            xa_air_list_to_vec(reverse(acc))
        } else {
            None
        }
    } else {
        let op = head(head(insts));
        if (op == 0) {
            xa_be_leaf_md_x64_ends(tail(insts), text, pos, fast_off, slow_off, cons(al_wrap((pos - fast_off)), acc))
        } else if ((op == 51) || (op == 191)) {
            let np = xa_be_leaf_md_x64_pad(text, pos, slow_off);
            if (np < 0) {
                None
            } else {
                xa_be_leaf_md_x64_ends(tail(insts), text, np, fast_off, slow_off, cons(al_wrap((np - fast_off)), acc))
            }
        } else {
            let n = (if (pos < slow_off) { xa_dwc_pk_len(xa_dwc_decode(text, pos, slow_off)) } else { 0 });
            if (n <= 0) {
                None
            } else {
                xa_be_leaf_md_x64_ends(tail(insts), text, al_wrap((pos + n)), fast_off, slow_off, cons(al_wrap((al_wrap((pos + n)) - fast_off)), acc))
            }
        }
    }
}

/// Skip decoded padding instructions from pos to the next 16-byte boundary (-1 when it overshoots the range).
pub fn xa_be_leaf_md_x64_pad(text: Val, pos: Val, lim: Val) -> Val {
    if ((pos & 15) == 0) {
        pos
    } else if (pos >= lim) {
        -1
    } else {
        let n = xa_dwc_pk_len(xa_dwc_decode(text, pos, lim));
        if (n <= 0) {
            -1
        } else {
            xa_be_leaf_md_x64_pad(text, al_wrap((pos + n)), lim)
        }
    }
}

/// One record `#(c-sym c-off fast-off slow-off slow-end isa abi tier desc pro-ends epis)` or nil.
pub fn xa_be_leaf_md_record(c_sym: Val, insts: Val, defs: Val, text_sz: Val, isa: Val, abi: Val, text: Val) -> Val {
    let c_off = xa_be_leaf_md_off(defs, c_sym);
    let fast_off = xa_be_leaf_md_off(defs, xa_be_leaf_fast_lbl(c_sym));
    let slow_off = xa_be_leaf_md_off(defs, xa_be_leaf_slow_lbl(c_sym));
    let dt = if ((c_off < 0) || (fast_off < 0) || (slow_off < 0) || insts.is_none()) {
        None
    } else {
        xa_be_leaf_md_desc(insts, c_sym, isa, abi)
    };
    if dt.is_none() {
        None
    } else {
        let d = dt[0];
        let code = xa_air_list_to_vec(insts);
        let ends = if (isa == "x86-64") {
            xa_be_leaf_md_x64_ends(insts, text, fast_off, fast_off, slow_off, None)
        } else {
            xa_be_leaf_md_ends(insts, isa, fast_off, fast_off, None)
        };
        let total = if (vecp(ends) && (ends.len() > 0)) {
            al_vec_ref(ends, al_wrap((ends.len() - 1)))
        } else {
            -1
        };
        if (ends.is_none() || (!(al_wrap((fast_off + total)) == slow_off)) || (c_off > fast_off)) {
            None
        } else {
            vec![
                c_sym,
                c_off,
                fast_off,
                slow_off,
                xa_be_leaf_md_next(defs, slow_off, text_sz),
                isa,
                abi,
                dt[1],
                d,
                xa_be_leaf_md_slice(ends, 0, xa_be_leaf_md_npro(d), None),
                if al_truthy(&(xa_be_leaf_desc_framed_p(d))) {
                    xa_be_leaf_md_epis(code, ends, 0, d, xa_be_leaf_slow_lbl(c_sym), None)
                } else {
                    None
                }
            ]
        }
    }
}

/// Records of every fast body of code in a bundle (isa "x86-64" or "aarch64").
pub fn xa_be_leaf_md_records(bodies: Val, defs: Val, text_sz: Val, isa: Val, abi: Val, text: Val, acc: Val) -> Val {
    if bodies.is_none() {
        reverse(acc)
    } else {
        let r = xa_be_leaf_md_record(head(head(bodies)), tail(head(bodies)), defs, text_sz, isa, abi, text);
        xa_be_leaf_md_records(tail(bodies), defs, text_sz, isa, abi, text, (if r.is_none() { acc } else { cons(r, acc) }))
    }
}

/// Byte length of an ObjBundle text payload.
pub fn xa_be_leaf_md_text_len(p: Val) -> Val {
    if stringp(p) {
        p.len()
    } else {
        xa_obj_elf_payload_len(p)
    }
}

/// Attach the leaf metadata of the final code: ObjBundle field 16 gets the Section 6.3 gate payload (one record per
/// export of exps, see `src/xa_be_leaf_meta.aln`) and field 17 the per-PC unwind descriptors of the accepted fast
/// bodies (read only by the `-g` post-passes). A bundle with neither is returned unchanged, so its bytes do not change.
pub fn xa_obj_leaf_attach(bundle: Val, code: Val, isa: Val, exps: Val) -> Val {
    let bodies = xa_be_leaf_md_bodies(code, isa, None);
    let abi = (if (!(isa == "x86-64")) { "aapcs64" } else { (if (xa_obj_b_fmt(bundle) == "coff64") { "win64" } else { "sysv" }) });
    let recs = if bodies.is_none() {
        None
    } else {
        xa_be_leaf_md_records(bodies, xa_append_fast(xa_obj_b_locals(bundle), xa_obj_b_globals(bundle)), xa_be_leaf_md_text_len(xa_obj_b_text(bundle)), isa, abi, (if (isa == "x86-64") { xa_obj_elf_payload_str(xa_obj_b_text(bundle)) } else { "" }), None)
    };
    let unw = (if recs.is_none() { None } else { xa_be_leaf_md_encode(recs) });
    let gate = xa_be_leaf_gm_payload(bundle, code, isa, exps);
    if (unw.is_none() && gate.is_none()) {
        bundle
    } else {
        xa_be_leaf_gm_set(bundle, gate, unw)
    }
}

/// List xs with element n replaced by v.
pub fn xa_be_leaf_md_set_nth(xs: Val, n: Val, v: Val, i: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_be_leaf_md_set_nth(tail(xs), n, v, al_wrap((i + 1)), cons((if (i == n) { v } else { head(xs) }), acc))
    }
}

/// The leaf metadata bytes of a bundle (field 16), or nil.
pub fn xa_obj_b_leaf_meta(b: Val) -> Val {
    if (xa_list_len(b) > 16) {
        let m = nth(16, b);
        if (stringp(m) && (m.len() > 0)) {
            m
        } else {
            None
        }
    } else {
        None
    }
}

/// Push the little-endian bytes of v (n bytes) onto reversed byte list acc.
pub fn xa_be_leaf_md_u(v: Val, n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_be_leaf_md_u((v >> 8), al_wrap((n - 1)), cons((v & 255), acc))
    }
}

/// Push a list of u16 values.
pub fn xa_be_leaf_md_u16s(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_be_leaf_md_u16s(tail(xs), xa_be_leaf_md_u(head(xs), 2, acc))
    }
}

/// Push the bytes of string s.
pub fn xa_be_leaf_md_str(s: Val, i: Val, acc: Val) -> Val {
    if (i >= s.len()) {
        acc
    } else {
        xa_be_leaf_md_str(s, al_wrap((i + 1)), cons(al_at(s, i), acc))
    }
}

/// Push zero padding until the byte count n is a multiple of 4.
pub fn xa_be_leaf_md_pad4(n: Val, acc: Val) -> Val {
    if ((n & 3) == 0) {
        acc
    } else {
        xa_be_leaf_md_pad4(al_wrap((n + 1)), cons(0, acc))
    }
}

/// Encode one record onto reversed acc.
pub fn xa_be_leaf_md_enc_rec(r: Val, acc: Val) -> Val {
    let d = r[8];
    let cs = xa_be_leaf_desc_cs(d);
    let sv = xa_be_leaf_desc_saves(d);
    let pro = r[9];
    let epis = r[10];
    let fl = ((if al_truthy(&(xa_be_leaf_desc_framed_p(d))) { 1 } else { 0 }) | ((if al_truthy(&(xa_be_leaf_desc_raw_p(d))) { 2 } else { 0 }) | (if (r[7] == 2) { 4 } else { 0 })));
    let __th_1 = {
        let __th_1 = acc;
        let __th_2 = xa_be_leaf_md_u(r[1], 4, __th_1);
        let __th_3 = xa_be_leaf_md_u(r[2], 4, __th_2);
        let __th_4 = xa_be_leaf_md_u(r[3], 4, __th_3);
        let __th_5 = xa_be_leaf_md_u(r[4], 4, __th_4);
        let __th_6 = cons((if (r[5] == "x86-64") { 1 } else { 2 }), __th_5);
        let __th_7 = cons((if (r[6] == "win64") { 2 } else { (if (r[6] == "aapcs64") { 3 } else { 1 }) }), __th_6);
        let __th_8 = cons(r[7], __th_7);
        let __th_9 = cons(fl, __th_8);
        let __th_10 = xa_be_leaf_md_u(xa_be_leaf_desc_n(d), 4, __th_9);
        let __th_11 = cons(xa_list_len(cs), __th_10);
        let __th_12 = cons(xa_list_len(sv), __th_11);
        let __th_13 = cons(xa_list_len(pro), __th_12);
        let __th_14 = cons(xa_list_len(epis), __th_13);
        let __th_15 = xa_be_leaf_md_u(r[0].len(), 2, __th_14);
        xa_be_leaf_md_str(r[0], 0, __th_15)
    };
    let __th_2 = xa_be_leaf_md_enc_bytes(cs, __th_1);
    let __th_3 = xa_be_leaf_md_enc_saves(sv, __th_2);
    let __th_4 = xa_be_leaf_md_u16s(pro, __th_3);
    xa_be_leaf_md_enc_epis(epis, __th_4)
}

pub fn xa_be_leaf_md_enc_bytes(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_be_leaf_md_enc_bytes(tail(xs), cons(head(xs), acc))
    }
}

pub fn xa_be_leaf_md_enc_saves(sv: Val, acc: Val) -> Val {
    if sv.is_none() {
        acc
    } else {
        xa_be_leaf_md_enc_saves(tail(sv), xa_be_leaf_md_u((nth(2, head(sv)) & 65535), 2, cons(nth(1, head(sv)), cons((if al_eq(nth(0, head(sv)), sym("g")) { 0 } else { 1 }), acc))))
    }
}

pub fn xa_be_leaf_md_enc_epis(es: Val, acc: Val) -> Val {
    if es.is_none() {
        acc
    } else {
        let e = head(es);
        xa_be_leaf_md_enc_epis(tail(es), xa_be_leaf_md_u16s(nth(2, e), xa_be_leaf_md_u(nth(1, e), 2, cons(xa_list_len(nth(2, e)), cons(nth(0, e), acc)))))
    }
}

/// Encode records as the metadata desc bytes (header + records + padding).
pub fn xa_be_leaf_md_encode(recs: Val) -> Val {
    let body = xa_be_leaf_md_enc_recs(recs, xa_be_leaf_md_u(xa_list_len(recs), 4, xa_be_leaf_md_u(1, 4, None)));
    let padded = xa_be_leaf_md_pad4(xa_list_len(body), body);
    xa_dwc_bytes(padded)
}

pub fn xa_be_leaf_md_enc_recs(rs: Val, acc: Val) -> Val {
    if rs.is_none() {
        acc
    } else {
        xa_be_leaf_md_enc_recs(tail(rs), xa_be_leaf_md_enc_rec(head(rs), acc))
    }
}

/// Little-endian unsigned n-byte read of string s at off.
pub fn xa_be_leaf_md_rd(s: Val, off: Val, n: Val) -> Val {
    xa_be_leaf_md_rd_loop(s, off, al_wrap((n - 1)), 0)
}

pub fn xa_be_leaf_md_rd_loop(s: Val, off: Val, i: Val, acc: Val) -> Val {
    if (i < 0) {
        acc
    } else {
        xa_be_leaf_md_rd_loop(s, off, al_wrap((i - 1)), (al_wrap((acc << 8)) | al_at(s, al_wrap((off + i)))))
    }
}

/// Decode metadata desc bytes into records `#(name c-off fast-off slow-off slow-end isa abi tier flags n cs saves pro
/// epis)` (cs a list, saves `(kind reg off)`, pro a list of ends, epis `(kind start ends)`), or nil when malformed.
pub fn xa_be_leaf_md_decode(s: Val) -> Val {
    if ((!stringp(s)) || (s.len() < 8) || (!(xa_be_leaf_md_rd(s, 0, 4) == 1))) {
        None
    } else {
        xa_be_leaf_md_dec_recs(s, 8, xa_be_leaf_md_rd(s, 4, 4), None)
    }
}

pub fn xa_be_leaf_md_dec_recs(s: Val, p: Val, k: Val, acc: Val) -> Val {
    let sz = s.len();
    if (k <= 0) {
        reverse(acc)
    } else if (al_wrap((p + 30)) > sz) {
        None
    } else {
        let ncs = al_at(s, al_wrap((p + 24)));
        let nsv = al_at(s, al_wrap((p + 25)));
        let npro = al_at(s, al_wrap((p + 26)));
        let nepi = al_at(s, al_wrap((p + 27)));
        let nl = xa_be_leaf_md_rd(s, al_wrap((p + 28)), 2);
        let q0 = al_wrap((p + 30));
        let q1 = al_wrap((q0 + nl));
        let q2 = al_wrap((q1 + ncs));
        let q3 = al_wrap((q2 + al_wrap((4 * nsv))));
        let q4 = al_wrap((q3 + al_wrap((2 * npro))));
        if (q4 > sz) {
            None
        } else {
            let er = xa_be_leaf_md_dec_epis(s, q4, nepi, sz, None);
            if al_eq(er, sym("bad")) {
                None
            } else {
                xa_be_leaf_md_dec_recs(s, tail(er), al_wrap((k - 1)), cons(
                    vec![
                        (&s[q0..q1] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                        xa_be_leaf_md_rd(s, p, 4),
                        xa_be_leaf_md_rd(s, al_wrap((p + 4)), 4),
                        xa_be_leaf_md_rd(s, al_wrap((p + 8)), 4),
                        xa_be_leaf_md_rd(s, al_wrap((p + 12)), 4),
                        (if (al_at(s, al_wrap((p + 16))) == 1) { "x86-64" } else { "aarch64" }),
                        al_at(s, al_wrap((p + 17))),
                        al_at(s, al_wrap((p + 18))),
                        al_at(s, al_wrap((p + 19))),
                        xa_be_leaf_md_rd(s, al_wrap((p + 20)), 4),
                        xa_be_leaf_md_dec_bytes(s, q1, ncs, None),
                        xa_be_leaf_md_dec_saves(s, q2, nsv, None),
                        xa_be_leaf_md_dec_u16s(s, q3, npro, None),
                        head(er)
                    ],
                    acc
                ))
            }
        }
    }
}

pub fn xa_be_leaf_md_dec_bytes(s: Val, p: Val, n: Val, acc: Val) -> Val {
    if (n <= 0) {
        reverse(acc)
    } else {
        xa_be_leaf_md_dec_bytes(s, al_wrap((p + 1)), al_wrap((n - 1)), cons(al_at(s, p), acc))
    }
}

pub fn xa_be_leaf_md_dec_u16s(s: Val, p: Val, n: Val, acc: Val) -> Val {
    if (n <= 0) {
        reverse(acc)
    } else {
        xa_be_leaf_md_dec_u16s(s, al_wrap((p + 2)), al_wrap((n - 1)), cons(xa_be_leaf_md_rd(s, p, 2), acc))
    }
}

pub fn xa_be_leaf_md_dec_saves(s: Val, p: Val, n: Val, acc: Val) -> Val {
    if (n <= 0) {
        reverse(acc)
    } else {
        let o = xa_be_leaf_md_rd(s, al_wrap((p + 2)), 2);
        xa_be_leaf_md_dec_saves(s, al_wrap((p + 4)), al_wrap((n - 1)), cons(
            vec![
                (if (al_at(s, p) == 0) { sym("g") } else { sym("f") }),
                al_at(s, al_wrap((p + 1))),
                (if (o >= 32768) { al_wrap((o - 65536)) } else { o })
            ],
            acc
        ))
    }
}

pub fn xa_be_leaf_md_dec_epis(s: Val, p: Val, n: Val, sz: Val, acc: Val) -> Val {
    if (n <= 0) {
        cons(reverse(acc), p)
    } else if (al_wrap((p + 4)) > sz) {
        sym("bad")
    } else {
        let m = al_at(s, al_wrap((p + 1)));
        let nxt = al_wrap((al_wrap((p + 4)) + al_wrap((2 * m))));
        if (nxt > sz) {
            sym("bad")
        } else {
            xa_be_leaf_md_dec_epis(s, nxt, al_wrap((n - 1)), sz, cons(
                vec![
                    al_at(s, p),
                    xa_be_leaf_md_rd(s, al_wrap((p + 2)), 2),
                    xa_be_leaf_md_dec_u16s(s, al_wrap((p + 4)), m, None)
                ],
                acc
            ))
        }
    }
}

/// DWARF register number of x86-64 register id r (Alien ids rax rcx rdx rbx rsp rbp rsi rdi r8..r15).
pub fn xa_be_leaf_cfi_x64_dw(r: Val) -> Val {
    if (r < 8) {
        nth(r, vec![0, 2, 1, 3, 7, 6, 4, 5])
    } else {
        r
    }
}

/// Push a ULEB128 value onto the reversed op list.
pub fn xa_be_leaf_cfi_uleb(v: Val, acc: Val) -> Val {
    xa_dwc_uleb(v, acc)
}

/// `DW_CFA_same_value r` (0x08) for each register of rs.
pub fn xa_be_leaf_cfi_same(rs: Val, acc: Val) -> Val {
    if rs.is_none() {
        acc
    } else {
        xa_be_leaf_cfi_same(tail(rs), xa_be_leaf_cfi_uleb(head(rs), cons(8, acc)))
    }
}

/// `DW_CFA_offset r, f` (0x80 | r) with factored offset f.
pub fn xa_be_leaf_cfi_off(r: Val, f: Val, acc: Val) -> Val {
    xa_be_leaf_cfi_uleb(f, cons((128 | r), acc))
}

/// Advance from loc to pc (code units of `unit` bytes): `(new-loc . acc)`.
pub fn xa_be_leaf_cfi_adv(loc: Val, pc: Val, unit: Val, acc: Val) -> Val {
    if (pc <= loc) {
        cons(loc, acc)
    } else {
        cons(pc, xa_dwc_emit_advance(al_div(al_wrap((pc - loc)), unit), acc))
    }
}

/// Reversed CFI ops of a decoded record (see `xa-be-leaf-md-decode`): a frameless body keeps the CIE rule (one
/// `DW_CFA_nop`); a framed body gets the initial same_value rows, per-prologue rows and per-epilogue rows.
pub fn xa_be_leaf_cfi_ops(r: Val) -> Val {
    if ((r[8] & 1) == 0) {
        vec![0]
    } else if (r[5] == "x86-64") {
        xa_be_leaf_cfi_x64(r)
    } else {
        xa_be_leaf_cfi_a64(r)
    }
}

/// x86-64: initial same_value rbp + <cs>; after `push rbp`: def_cfa_offset 16, offset rbp at CFA-16; after
/// `mov rbp, rsp`: def_cfa_register rbp; after each `push <cs_i>` (1-based i): offset <cs_i> at CFA-(16+8i).
pub fn xa_be_leaf_cfi_x64(r: Val) -> Val {
    let cs = xa_be_leaf_cfi_x64_dws(r[10], None);
    let pro = r[12];
    let a0 = xa_be_leaf_cfi_same(cons(6, cs), None);
    let s1 = xa_be_leaf_cfi_adv(0, nth(0, pro), 1, a0);
    let a1 = xa_be_leaf_cfi_off(6, 2, xa_be_leaf_cfi_uleb(16, cons(14, tail(s1))));
    let s2 = xa_be_leaf_cfi_adv(head(s1), nth(1, pro), 1, a1);
    let a2 = xa_be_leaf_cfi_uleb(6, cons(13, tail(s2)));
    let s3 = xa_be_leaf_cfi_x64_pushes(cs, tail(tail(pro)), 3, head(s2), a2);
    tail(xa_be_leaf_cfi_x64_epis(r[13], cs, head(s3), tail(s3)))
}

pub fn xa_be_leaf_cfi_x64_dws(rs: Val, acc: Val) -> Val {
    if rs.is_none() {
        reverse(acc)
    } else {
        xa_be_leaf_cfi_x64_dws(tail(rs), cons(xa_be_leaf_cfi_x64_dw(head(rs)), acc))
    }
}

pub fn xa_be_leaf_cfi_x64_pushes(cs: Val, pro: Val, f: Val, loc: Val, acc: Val) -> Val {
    if (cs.is_none() || pro.is_none()) {
        cons(loc, acc)
    } else {
        let s = xa_be_leaf_cfi_adv(loc, head(pro), 1, acc);
        xa_be_leaf_cfi_x64_pushes(tail(cs), tail(pro), al_wrap((f + 1)), head(s), xa_be_leaf_cfi_off(head(cs), f, tail(s)))
    }
}

/// x86-64 epilogues: remember_state at the start; after `add rsp, N` no change; after each `pop <cs>` same_value;
/// after `pop rbp` def_cfa rsp+8 and same_value rbp; restore_state after the `ret` / `jmp xa_lf_slow_<c-sym>`.
pub fn xa_be_leaf_cfi_x64_epis(es: Val, cs: Val, loc: Val, acc: Val) -> Val {
    if es.is_none() {
        cons(loc, acc)
    } else {
        let e = head(es);
        let ends = nth(2, e);
        let m = xa_list_len(ends);
        let s0 = xa_be_leaf_cfi_adv(loc, nth(1, e), 1, acc);
        let nalloc = al_wrap((al_wrap((m - 2)) - xa_list_len(cs)));
        let s1 = xa_be_leaf_cfi_x64_pops(reverse(cs), xa_be_leaf_md_drop(ends, nalloc), head(s0), cons(10, tail(s0)));
        let pr = head(xa_be_leaf_md_drop(ends, al_wrap((nalloc + xa_list_len(cs)))));
        let s2 = xa_be_leaf_cfi_adv(head(s1), pr, 1, tail(s1));
        let a2 = xa_be_leaf_cfi_same(vec![6], xa_be_leaf_cfi_uleb(8, xa_be_leaf_cfi_uleb(7, cons(12, tail(s2)))));
        let s3 = xa_be_leaf_cfi_adv(head(s2), nth(al_wrap((m - 1)), ends), 1, a2);
        xa_be_leaf_cfi_x64_epis(tail(es), cs, head(s3), cons(11, tail(s3)))
    }
}

pub fn xa_be_leaf_cfi_x64_pops(rs: Val, ends: Val, loc: Val, acc: Val) -> Val {
    if (rs.is_none() || ends.is_none()) {
        cons(loc, acc)
    } else {
        let s = xa_be_leaf_cfi_adv(loc, head(ends), 1, acc);
        xa_be_leaf_cfi_x64_pops(tail(rs), tail(ends), head(s), xa_be_leaf_cfi_same(vec![head(rs)], tail(s)))
    }
}

/// The list xs without its first n elements.
pub fn xa_be_leaf_md_drop(xs: Val, n: Val) -> Val {
    if (xs.is_none() || (n <= 0)) {
        xs
    } else {
        xa_be_leaf_md_drop(tail(xs), al_wrap((n - 1)))
    }
}

/// AArch64: initial same_value x29, x30, <cs>; after `stp x29, x30, [sp, #-16]!`: def_cfa_offset 16, offset x29 at
/// CFA-16, x30 at CFA-8; after `mov x29, sp`: def_cfa_register x29; after pair j (`[x29, #-16(j+1)]`): offsets of its
/// registers at CFA-(32+16j) and CFA-(24+16j) (an xzr partner gets no row).
pub fn xa_be_leaf_cfi_a64(r: Val) -> Val {
    let cs = r[10];
    let pro = r[12];
    let a0 = xa_be_leaf_cfi_same(cons(29, cons(30, cs)), None);
    let s1 = xa_be_leaf_cfi_adv(0, nth(0, pro), 4, a0);
    let a1 = xa_be_leaf_cfi_off(30, 1, xa_be_leaf_cfi_off(29, 2, xa_be_leaf_cfi_uleb(16, cons(14, tail(s1)))));
    let s2 = xa_be_leaf_cfi_adv(head(s1), nth(1, pro), 4, a1);
    let a2 = xa_be_leaf_cfi_uleb(29, cons(13, tail(s2)));
    let s3 = xa_be_leaf_cfi_a64_pairs(cs, xa_be_leaf_md_drop(pro, (if (r[9] > 0) { 3 } else { 2 })), 4, head(s2), a2);
    tail(xa_be_leaf_cfi_a64_epis(r[13], cs, head(s3), tail(s3)))
}

pub fn xa_be_leaf_cfi_a64_pairs(cs: Val, pro: Val, f: Val, loc: Val, acc: Val) -> Val {
    if (cs.is_none() || pro.is_none()) {
        cons(loc, acc)
    } else {
        let s = xa_be_leaf_cfi_adv(loc, head(pro), 4, acc);
        let a1 = xa_be_leaf_cfi_off(head(cs), f, tail(s));
        let a2 = (if pairp(tail(cs)) { xa_be_leaf_cfi_off(head(tail(cs)), al_wrap((f - 1)), a1) } else { a1 });
        xa_be_leaf_cfi_a64_pairs((if pairp(tail(cs)) { tail(tail(cs)) } else { None }), tail(pro), al_wrap((f + 2)), head(s), a2)
    }
}

/// AArch64 epilogues: remember_state; after each `ldp` pair same_value for its registers; after `mov sp, x29`
/// def_cfa sp+16; after `ldp x29, x30, [sp], #16` def_cfa_offset 0 + same_value x29 + same_value x30; restore_state
/// after the `ret` / `b xa_lf_slow_<c-sym>` (an advance past that 4-byte instruction precedes it).
pub fn xa_be_leaf_cfi_a64_epis(es: Val, cs: Val, loc: Val, acc: Val) -> Val {
    if es.is_none() {
        cons(loc, acc)
    } else {
        let e = head(es);
        let ends = nth(2, e);
        let m = xa_list_len(ends);
        let np = (al_wrap((xa_list_len(cs) + 1)) >> 1);
        let s0 = xa_be_leaf_cfi_adv(loc, nth(1, e), 4, acc);
        let s1 = xa_be_leaf_cfi_a64_lpairs(cs, ends, head(s0), cons(10, tail(s0)));
        let s2 = xa_be_leaf_cfi_adv(head(s1), nth(np, ends), 4, tail(s1));
        let a2 = xa_be_leaf_cfi_uleb(16, xa_be_leaf_cfi_uleb(31, cons(12, tail(s2))));
        let s3 = xa_be_leaf_cfi_adv(head(s2), nth(al_wrap((np + 1)), ends), 4, a2);
        let a3 = xa_be_leaf_cfi_same(vec![29, 30], xa_be_leaf_cfi_uleb(0, cons(14, tail(s3))));
        let s4 = xa_be_leaf_cfi_adv(head(s3), nth(al_wrap((m - 1)), ends), 4, a3);
        xa_be_leaf_cfi_a64_epis(tail(es), cs, head(s4), cons(11, tail(s4)))
    }
}

pub fn xa_be_leaf_cfi_a64_lpairs(cs: Val, ends: Val, loc: Val, acc: Val) -> Val {
    if (cs.is_none() || ends.is_none()) {
        cons(loc, acc)
    } else {
        let s = xa_be_leaf_cfi_adv(loc, head(ends), 4, acc);
        xa_be_leaf_cfi_a64_lpairs((if pairp(tail(cs)) { tail(tail(cs)) } else { None }), tail(ends), head(s), xa_be_leaf_cfi_same((if pairp(tail(cs)) { vec![head(cs), head(tail(cs))] } else { vec![head(cs)] }), tail(s)))
    }
}

/// Replace the CFI seed of every function record `(off len seed)` that starts a fast body of recs with that body's
/// descriptor-driven op list, and of every record that starts its frameless `c-sym` guard with the fast body's initial
/// `DW_CFA_same_value` rows (Section 3.6: the guard writes none of the tracked registers; Sol R1 B2), both consumed by
/// `xa-dw-fn-ops` for `.debug_frame` and `.eh_frame` alike; other functions keep their seed.
pub fn xa_be_leaf_cfi_funcs(cf: Val, recs: Val, acc: Val) -> Val {
    if cf.is_none() {
        reverse(acc)
    } else {
        let f = head(cf);
        let r = xa_be_leaf_cfi_find(recs, nth(0, f), 2);
        let g = xa_be_leaf_cfi_find(recs, nth(0, f), 1);
        xa_be_leaf_cfi_funcs(tail(cf), recs, cons(
            (if (al_truthy(&(r)) && (nth(1, f) == al_wrap((r[3] - r[2])))) { vec![nth(0, f), nth(1, f), xa_be_leaf_cfi_ops(r)] } else { (if (al_truthy(&(g)) && (nth(1, f) == al_wrap((g[2] - g[1])))) { vec![nth(0, f), nth(1, f), xa_be_leaf_cfi_guard_ops(g)] } else { f }) }),
            acc
        ))
    }
}

pub fn xa_be_leaf_cfi_find(recs: Val, off: Val, k: Val) -> Val {
    if recs.is_none() {
        None
    } else if (al_vec_ref(head(recs), k) == off) {
        head(recs)
    } else {
        xa_be_leaf_cfi_find(tail(recs), off, k)
    }
}

/// Reversed CFI ops of the frameless `c-sym` guard of record r: the initial `DW_CFA_same_value` rows of its framed fast
/// body (x86-64 rbp and every `<cs_i>`, AArch64 x29, x30 and every `<cs_i>`), or the CIE rule for a frameless fast body.
pub fn xa_be_leaf_cfi_guard_ops(r: Val) -> Val {
    if ((r[8] & 1) == 0) {
        vec![0]
    } else if (r[5] == "x86-64") {
        xa_be_leaf_cfi_same(cons(6, xa_be_leaf_cfi_x64_dws(r[10], None)), None)
    } else {
        xa_be_leaf_cfi_same(cons(29, cons(30, r[10])), None)
    }
}

/// ELF note of the gate payload desc: namesz 6 ("Alien\0" padded to 8), descsz, type 1 (`NT_ALIEN_LEAF`), then the
/// desc padded with zero bytes to a multiple of 4 (the padding lies outside descsz).
pub fn xa_obj_leaf_elf_note(desc: Val) -> Val {
    let acc = xa_be_leaf_md_str("Alien", 0, xa_be_leaf_md_u(1, 4, xa_be_leaf_md_u(desc.len(), 4, xa_be_leaf_md_u(6, 4, None))));
    let hdr = xa_dwc_bytes(cons(0, cons(0, cons(0, acc))));
    bytes_concat(vec![hdr, desc, xa_dwc_bytes(xa_be_leaf_md_pad4(desc.len(), None))])
}

/// COFF metadata section record `(name data patches relocs flags)` appended LAST after any DWARF sections:
/// IMAGE_SCN_CNT_INITIALIZED_DATA | LNK_REMOVE | ALIGN_4BYTES | MEM_DISCARDABLE | MEM_READ (0x42300840), never loaded.
pub fn xa_obj_leaf_coff_dsecs(bundle: Val, dsecs: Val) -> Val {
    let m = xa_obj_b_leaf_meta(bundle);
    if m.is_none() {
        dsecs
    } else {
        xa_append_fast(dsecs, vec![vec![".alienlf", m, HashMap::new(), None, 1110444096]])
    }
}

/// Push the ELF section header of the optional `.note.alien.leaf` section (SHT_NOTE, no flags, align 4) onto acc.
pub fn xa_be_leaf_elf_note_shdr(note: Val, nm: Val, off: Val, acc: Val) -> Val {
    if note.is_none() {
        acc
    } else {
        xa_obj_elf_push_shdr(nm, 7, 0, 0, off, note.len(), 0, 0, 4, 0, acc)
    }
}

/// The elements of xs that are not nil (in order).
pub fn xa_be_leaf_drop_nils(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if head(xs).is_none() {
        xa_be_leaf_drop_nils(tail(xs), acc)
    } else {
        xa_be_leaf_drop_nils(tail(xs), cons(head(xs), acc))
    }
}

/// The desc bytes of an ELF `NT_ALIEN_LEAF` note section payload (12-byte header, 8-byte "Alien" name), or nil.
pub fn xa_be_leaf_note_desc(s: Val) -> Val {
    if ((!stringp(s)) || (s.len() < 20) || (!(xa_be_leaf_md_rd(s, 0, 4) == 6))) {
        None
    } else {
        let n = xa_be_leaf_md_rd(s, 4, 4);
        if (al_wrap((20 + n)) > s.len()) {
            None
        } else {
            (&s[20..al_wrap((20 + n))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }
}

/// Decoded per-PC unwind records carried in slot 4 of a `-g` post-pass `extra` vector (ObjBundle field 17; the
/// object's metadata section holds only the Section 6.3 gate payload), or nil.
pub fn xa_be_leaf_extra_recs(extra: Val) -> Val {
    if (vecp(extra) && (extra.len() > 4) && stringp(extra[4])) {
        xa_be_leaf_md_decode(extra[4])
    } else {
        None
    }
}

