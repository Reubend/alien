// [Alien pure view (rust) | 314 fns, 0 structs | 0 effectful]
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

/// Integer key of instruction `i` of block `b` in the per-function action maps.
pub fn xa_air_sroa_key(b: Val, i: Val) -> Val {
    al_wrap((al_wrap((b * 1048576)) + i))
}

/// Variable name of a `(var name)` operand, or nil for any other operand.
pub fn xa_air_sroa_vname(op: Val) -> Val {
    if (pairp(op) && al_eq(head(op), sym("var"))) {
        nth(1, op)
    } else {
        None
    }
}

/// Fixnum payload of an `(imm-i k)` operand, or nil (also for a 64-bit literal outside the fixnum range, so constant
/// folding never feeds a BigInt to the `fx*` ops).
pub fn xa_air_sroa_imm_int(op: Val) -> Val {
    if (pairp(op) &&
        al_eq(head(op), sym("imm-i")) &&
        numberp(nth(1, op)) &&
        (!(f64p(nth(1, op)))) &&
        al_truthy(&(xa_air_l_fixnum_fits(nth(1, op))))) {
        nth(1, op)
    } else {
        None
    }
}

/// Type string of an `(imm-type T)` operand, or nil.
pub fn xa_air_sroa_imm_type(op: Val) -> Val {
    if (pairp(op) && al_eq(head(op), sym("imm-type"))) {
        (nth(1, op)).to_string()
    } else {
        None
    }
}

/// Single destination name of an instruction, or nil when it has none or several.
pub fn xa_air_sroa_dst1(ins: Val) -> Val {
    let dsts = xa_air_inst_dsts(ins);
    if (pairp(dsts) && tail(dsts).is_none()) {
        xa_air_v_dst_name(head(dsts))
    } else {
        None
    }
}

/// True when a field operand of AIR type `ty` can stand in for a read: a variable, or an immediate one instruction
/// rematerializes (`h.const` for `val`, `l.add k 0` for `i64`).
pub fn xa_air_sroa_op_ok_p(op: Val, ty: Val) -> Val {
    let tag = (if pairp(op) { head(op) } else { None });
    if al_eq(tag, sym("var")) {
        true
    } else if (ty == "i64") {
        al_eq(tag, sym("imm-i"))
    } else if (ty == "val") {
        (
            al_eq(tag, sym("imm-i")) ||
            (al_eq(tag, sym("imm-nil")) || (al_eq(tag, sym("imm-t")) || al_eq(tag, sym("imm-sym"))))
        )
    } else {
        None
    }
}

/// Root record of one candidate: (kind tag hdr slots elems ptr def-key del-keys). `slots` maps a tagged byte offset to
/// `(type . operand)`, `elems` holds the pair fields `(car cdr)`, `ptr` names the raw allocation (or nil), `def-key`
/// keys the defining instruction and `del-keys` the allocation and its initializing stores.
pub fn xa_air_sroa_mk_root(kind: Val, tag: Val, hdr: Val, slots: Val, elems: Val, ptr: Val, def_key: Val, del_keys: Val) -> Val {
    vec![kind, tag, hdr, slots, elems, ptr, def_key, del_keys]
}

/// Kind name of a root record.
pub fn xa_air_sroa_r_kind(r: Val) -> Val {
    nth(0, r)
}

/// Pointer tag of a root record.
pub fn xa_air_sroa_r_tag(r: Val) -> Val {
    nth(1, r)
}

/// Header word of a root record (nil for a pair).
pub fn xa_air_sroa_r_hdr(r: Val) -> Val {
    nth(2, r)
}

/// Tagged-offset slot map of a root record.
pub fn xa_air_sroa_r_slots(r: Val) -> Val {
    nth(3, r)
}

/// Pair fields `(car cdr)` of a root record.
pub fn xa_air_sroa_r_elems(r: Val) -> Val {
    nth(4, r)
}

/// Header kind name of a scalar-replaceable raw allocation (raw i64/f64 struct or boxed vector), or nil.
pub fn xa_air_sroa_hdr_kind(hdr: Val) -> Val {
    let k = (hdr & 255);
    if (k == 152) {
        "raw-i64-struct"
    } else if (k == 120) {
        "raw-f64-struct"
    } else if (k == 104) {
        "vec"
    } else {
        None
    }
}

/// Static result of an `h.is` / `h.check` kind test on a root ('yes, 'no, or nil when undecided), evaluated exactly as
/// H-to-L lowers the test (`xa-air-h2l-kind-spec`): a pair has pointer tag 1, every other root pointer tag 5 and the
/// header subtag of its kind (so `vec` also holds for a raw struct), and a fresh record is never nil or a number.
pub fn xa_air_sroa_kind_test(r: Val, k: Val) -> Val {
    let spec = xa_air_h2l_kind_spec(k);
    let tag = xa_air_sroa_r_tag(r);
    let hdr = xa_air_sroa_r_hdr(r);
    let sub = (if hdr.is_none() { None } else { (hdr & 248) });
    if spec.is_none() {
        None
    } else if al_eq(head(spec), sym("word")) {
        sym("no")
    } else if al_eq(head(spec), sym("tag")) {
        if (tail(spec) == tag) {
            sym("yes")
        } else {
            sym("no")
        }
    } else if al_eq(head(spec), sym("subtags")) {
        if ((tag == 5) && (!sub.is_none()) && al_truthy(&(xa_air_sroa_int_in_p(sub, tail(spec))))) {
            sym("yes")
        } else {
            sym("no")
        }
    } else if al_eq(head(spec), sym("number")) {
        sym("no")
    } else if al_eq(head(spec), sym("list")) {
        if (tag == 1) {
            sym("yes")
        } else {
            sym("no")
        }
    } else {
        None
    }
}

/// Static truth of an `h.refine` / `h.check` fact on a root: kind and pointer-tag facts are decided, any other fact is not.
pub fn xa_air_sroa_fact_test(r: Val, f: Val) -> Val {
    if (pairp(f) && (head(f) == "kind")) {
        xa_air_sroa_kind_test(r, nth(1, f))
    } else if (pairp(f) && (head(f) == "tag")) {
        if (nth(1, f) == xa_air_sroa_r_tag(r)) {
            sym("yes")
        } else {
            sym("no")
        }
    } else {
        None
    }
}

/// Adds one to `cnt[name]` for each `(var name)` of `ops` (block-reference arguments included) that `keys` holds.
pub fn xa_air_sroa_count_refs(ops: Val, keys: Val, cnt: Val) -> Val {
    if ops.is_none() {
        cnt
    } else {
        let op = head(ops);
        let tag = (if pairp(op) { head(op) } else { None });
        if al_eq(tag, sym("var")) {
            let nm = nth(1, op);
            let c = cnt.get(nm);
            xa_air_sroa_count_refs(tail(ops), keys, if keys.contains_key(nm) {
                map_put(cnt, nm, al_wrap(((if c.is_none() { 0 } else { c }) + 1)))
            } else {
                cnt
            })
        } else if al_eq(tag, sym("blk-ref")) {
            xa_air_sroa_count_refs(xa_append_fast(nth(2, op), tail(ops)), keys, cnt)
        } else if al_eq(tag, sym("sw-arm")) {
            xa_air_sroa_count_refs(cons(nth(2, op), tail(ops)), keys, cnt)
        } else {
            xa_air_sroa_count_refs(tail(ops), keys, cnt)
        }
    }
}

/// Pass A over one block: indexes `l.alloc` results as `name -> (blk idx size hdr)`.
pub fn xa_air_sroa_scan_allocs(insts: Val, i: Val, n: Val, b: Val, allocs: Val) -> Val {
    if (i >= n) {
        allocs
    } else {
        let ins = al_vec_ref(insts, i);
        let args = xa_air_inst_args(ins);
        let d0 = xa_air_sroa_dst1(ins);
        let ok = (
            (!d0.is_none()) &&
            (
                (xa_air_inst_op(ins).to_string() == "l.alloc") &&
                (
                    (xa_list_len(args) == 2) &&
                    (
                        (!((xa_air_sroa_imm_int(nth(0, args))).is_none())) &&
                        (!((xa_air_sroa_imm_int(nth(1, args))).is_none()))
                    )
                )
            )
        );
        xa_air_sroa_scan_allocs(insts, al_wrap((i + 1)), n, b, if al_truthy(&(ok)) {
            map_put(allocs, d0, vec![b, i, xa_air_sroa_imm_int(nth(0, args)), xa_air_sroa_imm_int(nth(1, args))])
        } else {
            allocs
        })
    }
}

/// Pass B over one block: for every `l.alloc` pointer, records its `l.store`s `(b i type off val)` and `l.tag`s
/// `(b i dst tag)` and counts every reference. Returns `(stores tags refs)`.
pub fn xa_air_sroa_scan_ptr_uses(insts: Val, i: Val, n: Val, b: Val, allocs: Val, st: Val) -> Val {
    if (i >= n) {
        st
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let p = if pairp(args) {
            xa_air_sroa_vname((if (op == "l.tag") { head(args) } else { nth(1, args) }))
        } else {
            None
        };
        let hit = ((!p.is_none()) && allocs.contains_key(p));
        let refs = xa_air_sroa_count_refs(args, allocs, nth(2, st));
        let stores = if (al_truthy(&(hit)) &&
                (op == "l.store") &&
                (xa_list_len(args) == 4) &&
                (!((xa_air_sroa_imm_type(nth(0, args))).is_none())) &&
                (!((xa_air_sroa_imm_int(nth(2, args))).is_none()))) {
            map_put(nth(0, st), p, cons(
                vec![b, i, xa_air_sroa_imm_type(nth(0, args)), xa_air_sroa_imm_int(nth(2, args)), nth(3, args)],
                (nth(0, st)).get(p)
            ))
        } else {
            nth(0, st)
        };
        let tags = if (al_truthy(&(hit)) &&
                (op == "l.tag") &&
                (xa_list_len(args) == 2) &&
                (!xa_air_sroa_dst1(ins).is_none()) &&
                (!((xa_air_sroa_imm_int(nth(1, args))).is_none()))) {
            map_put(nth(1, st), p, cons(vec![b, i, xa_air_sroa_dst1(ins), xa_air_sroa_imm_int(nth(1, args))], (nth(1, st)).get(p)))
        } else {
            nth(1, st)
        };
        xa_air_sroa_scan_ptr_uses(insts, al_wrap((i + 1)), n, b, allocs, vec![stores, tags, refs])
    }
}

/// Folds a raw allocation's stores into a tagged-offset slot map plus the keys to delete, or nil when a store is not an
/// 8-byte aligned in-bounds i64/val/f64 field write between the allocation `ai` and the tag `ti` of block `ab`, writes a
/// slot twice, or stores a value no read can rematerialize.
pub fn xa_air_sroa_store_slots(sts: Val, ab: Val, ai: Val, ti: Val, size: Val, tag: Val, slots: Val, dels: Val) -> Val {
    if sts.is_none() {
        cons(slots, dels)
    } else {
        let s = head(sts);
        let ty = nth(2, s);
        let off = nth(3, s);
        let key = al_wrap((off - tag));
        if ((nth(0, s) == ab) &&
            (nth(1, s) > ai) &&
            (nth(1, s) < ti) &&
            ((ty == "i64") || (ty == "val") || (ty == "f64")) &&
            (off >= 8) &&
            (al_wrap((off + 8)) <= size) &&
            (al_mod(off, 8) == 0) &&
            (!slots.contains_key(key)) &&
            al_truthy(&(xa_air_sroa_op_ok_p(nth(4, s), ty)))) {
            xa_air_sroa_store_slots(tail(sts), ab, ai, ti, size, tag, map_put(slots, key, cons(ty, nth(4, s))), cons(xa_air_sroa_key(nth(0, s), nth(1, s)), dels))
        } else {
            None
        }
    }
}

/// Root record `(name . record)` of one tagged raw allocation, or nil when its tag, header, stores or reference count
/// (every reference must be one of its own initializing stores or its single `l.tag`) disqualify it.
pub fn xa_air_sroa_alloc_root(p: Val, ainfo: Val, stores: Val, tags: Val, refs: Val) -> Val {
    let tg = tags.get(p);
    let sts = stores.get(p);
    let nref = refs.get(p);
    let ab = nth(0, ainfo);
    let ai = nth(1, ainfo);
    let size = nth(2, ainfo);
    let hdr = nth(3, ainfo);
    let kind = xa_air_sroa_hdr_kind(hdr);
    if (pairp(tg) &&
        tail(tg).is_none() &&
        (!kind.is_none()) &&
        (nth(3, head(tg)) == 5) &&
        (nth(0, head(tg)) == ab) &&
        (al_wrap(al_div(hdr, 256)) == size) &&
        (!nref.is_none()) &&
        (nref == al_wrap((xa_list_len(sts) + 1)))) {
        let sr = xa_air_sroa_store_slots(sts, ab, ai, nth(1, head(tg)), size, 5, HashMap::new(), None);
        if sr.is_none() {
            None
        } else {
            cons(
                nth(2, head(tg)),
                xa_air_sroa_mk_root(kind, 5, hdr, head(sr), None, p, xa_air_sroa_key(ab, nth(1, head(tg))), cons(xa_air_sroa_key(ab, ai), tail(sr)))
            )
        }
    } else {
        None
    }
}

/// Element slots of an `h.vec.new` root (element k at tagged offset 11+8k), or nil when an element cannot be read back.
pub fn xa_air_sroa_vec_slots(args: Val, k: Val, slots: Val) -> Val {
    if args.is_none() {
        slots
    } else if (!(al_truthy(&(xa_air_sroa_op_ok_p(head(args), "val"))))) {
        None
    } else {
        xa_air_sroa_vec_slots(tail(args), al_wrap((k + 1)), map_put(slots, al_wrap((11 + al_wrap((k * 8)))), cons("val", head(args))))
    }
}

/// Root record of a fresh composite value instruction (`h.vec.new` boxed vector or `h.cons` pair), or nil.
pub fn xa_air_sroa_value_root(op: Val, args: Val, key: Val) -> Val {
    if ((op == "h.cons") &&
        (xa_list_len(args) == 2) &&
        al_truthy(&(xa_air_sroa_op_ok_p(nth(0, args), "val"))) &&
        al_truthy(&(xa_air_sroa_op_ok_p(nth(1, args), "val")))) {
        xa_air_sroa_mk_root("pair", 1, None, HashMap::new(), args, None, key, None)
    } else if ((op == "h.vec.new") && pairp(args)) {
        let n = xa_list_len(args);
        let slots = xa_air_sroa_vec_slots(args, 0, map_put(HashMap::new(), 3, cons("i64", vec![sym("imm-i"), n])));
        if slots.is_none() {
            None
        } else {
            xa_air_sroa_mk_root("vec", 5, al_wrap((al_wrap((al_wrap((16 + al_wrap((n * 8)))) * 256)) + 104)), slots, None, None, key, None)
        }
    } else {
        None
    }
}

/// Pass C over one block: collects composite value roots, the `h.refine` / `h.check` forwarding pairs `(dst . src)` and
/// `h.const` integer and symbol constants. Returns `(roots names fwds)`.
pub fn xa_air_sroa_scan_values(insts: Val, i: Val, n: Val, b: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let d0 = xa_air_sroa_dst1(ins);
        let r = (if d0.is_none() { None } else { xa_air_sroa_value_root(op, args, xa_air_sroa_key(b, i)) });
        let src = (if d0.is_none() { None } else { (if (op == "h.refine") { xa_air_sroa_vname(head(args)) } else { (if (op == "h.check") { xa_air_sroa_vname(nth(1, args)) } else { None }) }) });
        xa_air_sroa_scan_values(insts, al_wrap((i + 1)), n, b, vec![
            (if r.is_none() { nth(0, acc) } else { map_put(nth(0, acc), d0, r) }),
            (if r.is_none() { nth(1, acc) } else { cons(d0, nth(1, acc)) }),
            (if src.is_none() { nth(2, acc) } else { cons(cons(d0, src), nth(2, acc)) })
        ])
    }
}

/// Adds the raw allocation roots of `ps` (allocation pointer names) to `(roots names fwds)`.
pub fn xa_air_sroa_add_alloc_roots(ps: Val, allocs: Val, st: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        let pr = xa_air_sroa_alloc_root(head(ps), allocs.get(head(ps)), nth(0, st), nth(1, st), nth(2, st));
        xa_air_sroa_add_alloc_roots(tail(ps), allocs, st, if pr.is_none() {
            acc
        } else {
            vec![map_put(nth(0, acc), head(pr), tail(pr)), cons(head(pr), nth(1, acc)), nth(2, acc)]
        })
    }
}

/// Discovery pass C over all blocks: composite value roots and forwarding pairs. Returns `(roots names fwds)`.
pub fn xa_air_sroa_values_loop(blocks: Val, b: Val, nb: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_sroa_values_loop(blocks, al_wrap((b + 1)), nb, xa_air_sroa_scan_values(insts, 0, insts.len(), b, acc))
    }
}

/// Discovery pass B over all blocks (terminators included in the reference counts). Returns `(stores tags refs)`.
pub fn xa_air_sroa_ptr_loop(blocks: Val, b: Val, nb: Val, allocs: Val, st: Val) -> Val {
    if (b >= nb) {
        st
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let st1 = xa_air_sroa_scan_ptr_uses(insts, 0, insts.len(), b, allocs, st);
        let refs = xa_air_sroa_count_refs(xa_air_term_args(xa_air_blk_term(blk)), allocs, nth(2, st1));
        xa_air_sroa_ptr_loop(blocks, al_wrap((b + 1)), nb, allocs, vec![nth(0, st1), nth(1, st1), refs])
    }
}

/// Collects the `l.alloc` pointers of all blocks as `name -> (blk idx size hdr)`.
pub fn xa_air_sroa_allocs_loop(blocks: Val, b: Val, nb: Val, allocs: Val) -> Val {
    if (b >= nb) {
        allocs
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_sroa_allocs_loop(blocks, al_wrap((b + 1)), nb, xa_air_sroa_scan_allocs(insts, 0, insts.len(), b, allocs))
    }
}

/// Runs candidate discovery over a function's blocks. Returns `(roots names fwds)`.
pub fn xa_air_sroa_discover(blocks: Val, nb: Val) -> Val {
    let acc = xa_air_sroa_values_loop(blocks, 0, nb, vec![HashMap::new(), None, None]);
    let allocs = xa_air_sroa_allocs_loop(blocks, 0, nb, HashMap::new());
    if (allocs.len() == 0) {
        acc
    } else {
        let st = xa_air_sroa_ptr_loop(blocks, 0, nb, allocs, vec![HashMap::new(), HashMap::new(), HashMap::new()]);
        xa_air_sroa_add_alloc_roots(map_keys(nth(1, st)), allocs, st, acc)
    }
}

/// Records every block-reference target of `ops` (and its argument list) into `inc` (name -> list of arg lists).
pub fn xa_air_sroa_edges(ops: Val, inc: Val) -> Val {
    if ops.is_none() {
        inc
    } else {
        let op = head(ops);
        let tag = (if pairp(op) { head(op) } else { None });
        if al_eq(tag, sym("blk-ref")) {
            xa_air_sroa_edges(tail(ops), map_put(inc, nth(1, op), cons(nth(2, op), inc.get(nth(1, op)))))
        } else if al_eq(tag, sym("sw-arm")) {
            xa_air_sroa_edges(cons(nth(2, op), tail(ops)), inc)
        } else {
            xa_air_sroa_edges(tail(ops), inc)
        }
    }
}

/// Marks block-reference targets of instruction operands (handlers) as ineligible for parameter aliasing.
pub fn xa_air_sroa_inst_targets(insts: Val, i: Val, n: Val, badt: Val) -> Val {
    if (i >= n) {
        badt
    } else {
        xa_air_sroa_inst_targets(insts, al_wrap((i + 1)), n, xa_air_sroa_mark_edge_targets(xa_air_inst_args(al_vec_ref(insts, i)), badt))
    }
}

/// Adds every block-reference target name of `ops` to the set `badt`.
pub fn xa_air_sroa_mark_edge_targets(ops: Val, badt: Val) -> Val {
    if ops.is_none() {
        badt
    } else {
        let op = head(ops);
        let tag = (if pairp(op) { head(op) } else { None });
        if al_eq(tag, sym("blk-ref")) {
            xa_air_sroa_mark_edge_targets(tail(ops), map_put(badt, nth(1, op), true))
        } else if al_eq(tag, sym("sw-arm")) {
            xa_air_sroa_mark_edge_targets(cons(nth(2, op), tail(ops)), badt)
        } else {
            xa_air_sroa_mark_edge_targets(tail(ops), badt)
        }
    }
}

/// Builds `(inc . badt)`: the terminator edges into each block and the blocks whose parameters may not alias (entry,
/// handler blocks and instruction-level targets).
pub fn xa_air_sroa_cfg_loop(blocks: Val, b: Val, nb: Val, inc: Val, badt: Val) -> Val {
    if (b >= nb) {
        cons(inc, badt)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let badt1 = if ((b == 0) || al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) {
            map_put(badt, xa_air_blk_name(blk), true)
        } else {
            badt
        };
        xa_air_sroa_cfg_loop(blocks, al_wrap((b + 1)), nb, xa_air_sroa_edges(xa_air_term_args(xa_air_blk_term(blk)), inc), xa_air_sroa_inst_targets(insts, 0, insts.len(), badt1))
    }
}

/// Forwards aliases through `h.refine` / `h.check` pairs. Returns `(alias . changed)`.
pub fn xa_air_sroa_alias_fwds(fwds: Val, alias: Val, chg: Val) -> Val {
    if fwds.is_none() {
        cons(alias, chg)
    } else {
        let f = head(fwds);
        let r = alias.get(tail(f));
        if (r.is_none() || alias.contains_key(head(f))) {
            xa_air_sroa_alias_fwds(tail(fwds), alias, chg)
        } else {
            xa_air_sroa_alias_fwds(tail(fwds), map_put(alias, head(f), r), true)
        }
    }
}

/// Common root of argument `j` over every incoming argument list, or nil when one is missing or not an alias of it.
pub fn xa_air_sroa_common_root(arglists: Val, j: Val, alias: Val, root: Val) -> Val {
    if arglists.is_none() {
        root
    } else {
        let nm = xa_air_sroa_vname(nth(j, head(arglists)));
        let r = (if nm.is_none() { None } else { alias.get(nm) });
        if (r.is_none() || ((!root.is_none()) && (!(r == root)))) {
            None
        } else {
            xa_air_sroa_common_root(tail(arglists), j, alias, r)
        }
    }
}

/// Aliases each parameter of one block whose incoming arguments all alias one root; records it in `pmap`
/// (name -> (block . index)). Returns `(alias pmap changed)`.
pub fn xa_air_sroa_alias_bparams(ps: Val, j: Val, bname: Val, arglists: Val, nps: Val, alias: Val, pmap: Val, chg: Val) -> Val {
    if ps.is_none() {
        vec![alias, pmap, chg]
    } else {
        let nm = xa_air_v_param_name(head(ps));
        let r = if (alias.contains_key(nm) || arglists.is_none()) {
            None
        } else {
            xa_air_sroa_common_root(arglists, j, alias, None)
        };
        let lens_ok = xa_air_sroa_arg_lens_p(arglists, nps);
        if ((!r.is_none()) && al_truthy(&(lens_ok))) {
            xa_air_sroa_alias_bparams(tail(ps), al_wrap((j + 1)), bname, arglists, nps, map_put(alias, nm, r), map_put(pmap, nm, cons(bname, j)), true)
        } else {
            xa_air_sroa_alias_bparams(tail(ps), al_wrap((j + 1)), bname, arglists, nps, alias, pmap, chg)
        }
    }
}

/// True when every incoming argument list has exactly `n` entries.
pub fn xa_air_sroa_arg_lens_p(arglists: Val, n: Val) -> Val {
    if arglists.is_none() {
        true
    } else if (!(xa_list_len(head(arglists)) == n)) {
        None
    } else {
        xa_air_sroa_arg_lens_p(tail(arglists), n)
    }
}

/// One parameter-aliasing sweep over all eligible blocks. Returns `(alias pmap changed)`.
pub fn xa_air_sroa_alias_blocks(blocks: Val, b: Val, nb: Val, inc: Val, badt: Val, alias: Val, pmap: Val, chg: Val) -> Val {
    if (b >= nb) {
        vec![alias, pmap, chg]
    } else {
        let blk = al_vec_ref(blocks, b);
        let bname = xa_air_blk_name(blk);
        let ps = xa_air_blk_params(blk);
        if (ps.is_none() || badt.contains_key(bname)) {
            xa_air_sroa_alias_blocks(blocks, al_wrap((b + 1)), nb, inc, badt, alias, pmap, chg)
        } else {
            let r = xa_air_sroa_alias_bparams(ps, 0, bname, inc.get(bname), xa_list_len(ps), alias, pmap, chg);
            xa_air_sroa_alias_blocks(blocks, al_wrap((b + 1)), nb, inc, badt, nth(0, r), nth(1, r), nth(2, r))
        }
    }
}

/// Alias fixpoint over forwarding instructions and block parameters (bounded by `fuel` sweeps).
/// Returns `(alias . pmap)`, `alias` mapping every alias name (roots included) to its root name.
pub fn xa_air_sroa_alias_fix(blocks: Val, inc: Val, badt: Val, fwds: Val, alias: Val, pmap: Val, fuel: i64) -> Val {
    let fr = xa_air_sroa_alias_fwds(fwds, alias, None);
    let br = xa_air_sroa_alias_blocks(blocks, 0, blocks.len(), inc, badt, head(fr), pmap, None);
    if ((fuel > 0) && (al_truthy(&(tail(fr))) || al_truthy(&(nth(2, br))))) {
        xa_air_sroa_alias_fix(blocks, inc, badt, fwds, nth(0, br), nth(1, br), al_wrap((fuel - 1)))
    } else {
        cons(nth(0, br), nth(1, br))
    }
}

/// Seeds the alias map with each root naming itself.
pub fn xa_air_sroa_seed_alias(names: Val, alias: Val) -> Val {
    if names.is_none() {
        alias
    } else {
        xa_air_sroa_seed_alias(tail(names), map_put(alias, head(names), head(names)))
    }
}

/// Active root record of an operand (an alias of a root in `good`), or nil.
pub fn xa_air_sroa_op_root(op: Val, ctx: Val, good: Val) -> Val {
    let nm = xa_air_sroa_vname(op);
    let rn = (if nm.is_none() { None } else { (nth(1, ctx)).get(nm) });
    if ((!rn.is_none()) && good.contains_key(rn)) {
        (nth(0, ctx)).get(rn)
    } else {
        None
    }
}

/// Known i64 integer of an operand (`imm-i` or a propagated i64 constant), or nil.
pub fn xa_air_sroa_ci_of(op: Val, ci: Val) -> Val {
    let k = xa_air_sroa_imm_int(op);
    if (!k.is_none()) {
        k
    } else {
        let nm = xa_air_sroa_vname(op);
        if nm.is_none() {
            None
        } else {
            ci.get(nm)
        }
    }
}

/// Known val constant of an operand as `(i . k)` or `(s . name)`, or nil.
pub fn xa_air_sroa_cv_of(op: Val, cv: Val) -> Val {
    let tag = (if pairp(op) { head(op) } else { None });
    if al_eq(tag, sym("imm-i")) {
        if xa_air_sroa_imm_int(op).is_none() {
            None
        } else {
            cons(sym("i"), nth(1, op))
        }
    } else if al_eq(tag, sym("imm-sym")) {
        cons(sym("s"), (nth(1, op)).to_string())
    } else if al_eq(tag, sym("var")) {
        cv.get(nth(1, op))
    } else {
        None
    }
}

/// Exact 2^k for k >= 0 (uses BigInt `*` so shifts >= 60 never wrap 61-bit fixnums).
pub fn xa_air_sroa_pow2(k: i64, acc: Val) -> Val {
    if (k <= 0) {
        acc
    } else {
        xa_air_sroa_pow2(al_wrap((k - 1)), (acc * 2))
    }
}

/// Folds an `l.shr` / `l.and` of a non-negative known 61-bit i64 fixnum by an immediate shift/mask, or nil.
pub fn xa_air_sroa_fold_i64(op: Val, args: Val, ci: Val) -> Val {
    let a = xa_air_sroa_ci_of(nth(0, args), ci);
    let k = xa_air_sroa_imm_int(nth(1, args));
    if (a.is_none() || k.is_none() || (a < 0) || (k < 0)) {
        None
    } else if ((op == "l.shr") && (k < 64)) {
        if (k >= 60) {
            0
        } else {
            (a >> (k & 63))
        }
    } else if (op == "l.and") {
        (a & k)
    } else {
        None
    }
}

/// Folds an integer comparison of two non-negative known i64 operands to 'true / 'false, or nil.
pub fn xa_air_sroa_fold_cmp(op: Val, args: Val, ci: Val) -> Val {
    let a = xa_air_sroa_ci_of(nth(0, args), ci);
    let b = xa_air_sroa_ci_of(nth(1, args), ci);
    if (a.is_none() || b.is_none() || (a < 0) || (b < 0)) {
        None
    } else {
        let r = (if (op == "l.eq") { (a == b) } else { (if (op == "l.ne") { (!(a == b)) } else { (if ((op == "l.uge") || (op == "l.ge")) { (a >= b) } else { (if ((op == "l.ugt") || (op == "l.gt")) { (a > b) } else { (if ((op == "l.ule") || (op == "l.le")) { (a <= b) } else { (if ((op == "l.ult") || (op == "l.lt")) { (a < b) } else { sym("none") }) }) }) }) }) });
        if al_eq(r, sym("none")) {
            None
        } else if al_truthy(&(r)) {
            sym("true")
        } else {
            sym("false")
        }
    }
}

/// Folds a fixnum comparison or identity test of two known val constants to 'true / 'false, or nil.
pub fn xa_air_sroa_fold_vcmp(op: Val, args: Val, cv: Val) -> Val {
    let a = xa_air_sroa_cv_of(nth(0, args), cv);
    let b = xa_air_sroa_cv_of(nth(1, args), cv);
    if (a.is_none() || b.is_none()) {
        None
    } else if (op == "h.eq") {
        if (al_eq(head(a), head(b)) && (tail(a) == tail(b))) {
            sym("true")
        } else {
            sym("false")
        }
    } else if (!(al_eq(head(a), sym("i")) && al_eq(head(b), sym("i")))) {
        None
    } else if (op == "h.fx.eq") {
        if (tail(a) == tail(b)) {
            sym("true")
        } else {
            sym("false")
        }
    } else if (op == "h.fx.lt") {
        if (tail(a) < tail(b)) {
            sym("true")
        } else {
            sym("false")
        }
    } else if (op == "h.fx.le") {
        if (tail(a) <= tail(b)) {
            sym("true")
        } else {
            sym("false")
        }
    } else if (op == "h.fx.gt") {
        if (tail(a) > tail(b)) {
            sym("true")
        } else {
            sym("false")
        }
    } else if (op == "h.fx.ge") {
        if (tail(a) >= tail(b)) {
            sym("true")
        } else {
            sym("false")
        }
    } else {
        None
    }
}

/// Field operand a read of root `r` yields, or nil: `l.load` (type `ty`, tagged offset), `h.car` / `h.cdr`, or
/// `h.vec.ref` with a known non-negative index. A header read is resolved separately.
pub fn xa_air_sroa_field_op(r: Val, op: Val, args: Val, ci: Val, cv: Val) -> Val {
    if (op == "l.load") {
        let ty = xa_air_sroa_imm_type(nth(0, args));
        let off = xa_air_sroa_imm_int(nth(2, args));
        let s = if (ty.is_none() || off.is_none() || (!(xa_list_len(args) == 3))) {
            None
        } else {
            xa_air_sroa_r_slots(r).get(off)
        };
        if (pairp(s) && (head(s) == ty)) {
            tail(s)
        } else {
            None
        }
    } else if ((op == "h.car") && (xa_air_sroa_r_kind(r) == "pair")) {
        nth(0, xa_air_sroa_r_elems(r))
    } else if ((op == "h.cdr") && (xa_air_sroa_r_kind(r) == "pair")) {
        nth(1, xa_air_sroa_r_elems(r))
    } else if ((op == "h.vec.ref") && (xa_air_sroa_r_kind(r) == "vec") && (xa_list_len(args) == 2)) {
        let kc = xa_air_sroa_cv_of(nth(1, args), cv);
        let k = (if (pairp(kc) && al_eq(head(kc), sym("i"))) { tail(kc) } else { None });
        let s = if (k.is_none() || (k < 0)) {
            None
        } else {
            xa_air_sroa_r_slots(r).get(al_wrap((11 + al_wrap((k * 8)))))
        };
        if (pairp(s) && (head(s) == "val")) {
            tail(s)
        } else {
            None
        }
    } else {
        None
    }
}

/// True when an `l.load` of root `r` reads its header word.
pub fn xa_air_sroa_hdr_load_p(r: Val, args: Val) -> Val {
    (
        (!xa_air_sroa_r_hdr(r).is_none()) &&
        (
            (xa_list_len(args) == 3) &&
            (
                (xa_air_sroa_imm_type(nth(0, args)) == "i64") &&
                (xa_air_sroa_imm_int(nth(2, args)) == al_wrap((0 - xa_air_sroa_r_tag(r))))
            )
        )
    )
}

/// Vector length of an active vector root, from its length slot, or nil.
pub fn xa_air_sroa_vec_len(r: Val) -> Val {
    let s = xa_air_sroa_r_slots(r).get(3);
    if ((xa_air_sroa_r_kind(r) == "vec") && pairp(s) && (head(s) == "i64")) {
        xa_air_sroa_imm_int(tail(s))
    } else {
        None
    }
}

/// Records the constant facts one instruction defines given the active roots: header and field reads, kind tests,
/// vector lengths and the comparisons over them. Returns `(ci cv cb)`.
pub fn xa_air_sroa_const_inst(ins: Val, ctx: Val, good: Val, cs: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    let d0 = xa_air_sroa_dst1(ins);
    let ci = nth(0, cs);
    let cv = nth(1, cs);
    let cb = nth(2, cs);
    let r0 = (if pairp(args) { xa_air_sroa_op_root(head(args), ctx, good) } else { None });
    let r1 = if (pairp(args) && pairp(tail(args))) {
        xa_air_sroa_op_root(nth(1, args), ctx, good)
    } else {
        None
    };
    if (d0.is_none() || ci.contains_key(d0) || cv.contains_key(d0) || cb.contains_key(d0)) {
        cs
    } else if (op == "h.const") {
        let c = xa_air_sroa_cv_of(head(args), cv);
        if c.is_none() {
            cs
        } else {
            vec![ci, map_put(cv, d0, c), cb]
        }
    } else if ((!r1.is_none()) && (op == "l.load") && al_truthy(&(xa_air_sroa_hdr_load_p(r1, args)))) {
        vec![map_put(ci, d0, xa_air_sroa_r_hdr(r1)), cv, cb]
    } else if ((!r1.is_none()) && (op == "l.load")) {
        let f = xa_air_sroa_field_op(r1, op, args, ci, cv);
        let ty = xa_air_sroa_imm_type(nth(0, args));
        if f.is_none() {
            cs
        } else if (ty == "i64") {
            let k = xa_air_sroa_ci_of(f, ci);
            if k.is_none() {
                cs
            } else {
                vec![map_put(ci, d0, k), cv, cb]
            }
        } else if (ty == "val") {
            let c = xa_air_sroa_cv_of(f, cv);
            if c.is_none() {
                cs
            } else {
                vec![ci, map_put(cv, d0, c), cb]
            }
        } else {
            cs
        }
    } else if ((!r1.is_none()) && (op == "h.is") && al_eq(xa_air_v_op_tag(head(args)), sym("imm-kind"))) {
        let k = xa_air_sroa_kind_test(r1, (nth(1, head(args))).to_string());
        if k.is_none() {
            cs
        } else {
            vec![ci, cv, map_put(cb, d0, (if al_eq(k, sym("yes")) { sym("true") } else { sym("false") }))]
        }
    } else if ((!r0.is_none()) && (op == "h.null?")) {
        vec![ci, cv, map_put(cb, d0, sym("false"))]
    } else if ((!r0.is_none()) && (op == "h.vec.len")) {
        let n = xa_air_sroa_vec_len(r0);
        if n.is_none() {
            cs
        } else {
            vec![ci, map_put(cv, d0, cons(sym("i"), n)), cb]
        }
    } else if ((!r0.is_none()) && ((op == "h.car") || (op == "h.cdr") || (op == "h.vec.ref"))) {
        let f = xa_air_sroa_field_op(r0, op, args, ci, cv);
        let c = (if f.is_none() { None } else { xa_air_sroa_cv_of(f, cv) });
        if c.is_none() {
            cs
        } else {
            vec![ci, map_put(cv, d0, c), cb]
        }
    } else if ((op == "l.shr") || (op == "l.and")) {
        let k = xa_air_sroa_fold_i64(op, args, ci);
        if k.is_none() {
            cs
        } else {
            vec![map_put(ci, d0, k), cv, cb]
        }
    } else if ((op.len() > 2) &&
        ((&op[0..2] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "l.") &&
        (xa_list_len(args) == 2)) {
        let t1 = xa_air_sroa_fold_cmp(op, args, ci);
        if t1.is_none() {
            cs
        } else {
            vec![ci, cv, map_put(cb, d0, t1)]
        }
    } else if ((op.len() > 2) &&
        ((&op[0..2] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "h.") &&
        (xa_list_len(args) == 2)) {
        let t1 = xa_air_sroa_fold_vcmp(op, args, cv);
        if t1.is_none() {
            cs
        } else {
            vec![ci, cv, map_put(cb, d0, t1)]
        }
    } else {
        cs
    }
}

/// Constant sweep over one block's instructions.
pub fn xa_air_sroa_const_insts(insts: Val, i: Val, n: Val, ctx: Val, good: Val, cs: Val) -> Val {
    if (i >= n) {
        cs
    } else {
        xa_air_sroa_const_insts(insts, al_wrap((i + 1)), n, ctx, good, xa_air_sroa_const_inst(al_vec_ref(insts, i), ctx, good, cs))
    }
}

/// Constant sweeps over all blocks, repeated (bounded by `fuel`) until no new fact appears. Returns `(ci cv cb)`.
pub fn xa_air_sroa_consts(blocks: Val, b: Val, nb: Val, ctx: Val, good: Val, cs: Val, fuel: i64, n0: i64) -> Val {
    if (b >= nb) {
        let n1 = al_wrap(((nth(0, cs)).len() + al_wrap(((nth(1, cs)).len() + (nth(2, cs)).len()))));
        if ((fuel > 0) && (!(n1 == n0))) {
            xa_air_sroa_consts(blocks, 0, nb, ctx, good, cs, al_wrap((fuel - 1)), n1)
        } else {
            cs
        }
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_sroa_consts(blocks, al_wrap((b + 1)), nb, ctx, good, xa_air_sroa_const_insts(insts, 0, insts.len(), ctx, good, cs), fuel, n0)
    }
}

/// Successor block names of one block under the decided branches of `cb` (instruction-level targets included).
pub fn xa_air_sroa_succ_names(blk: Val, cb: Val) -> Val {
    let term = xa_air_opt_cfold_term(xa_air_blk_term(blk), cb);
    let insts = xa_air_blk_insts(blk);
    xa_air_sroa_inst_succs(insts, 0, insts.len(), xa_air_sroa_edge_names(xa_air_term_args(term), None))
}

/// Appends the instruction-level block-reference targets of `insts` to `acc`.
pub fn xa_air_sroa_inst_succs(insts: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_sroa_inst_succs(insts, al_wrap((i + 1)), n, xa_air_sroa_edge_names(xa_air_inst_args(al_vec_ref(insts, i)), acc))
    }
}

/// Prepends the block-reference target names of `ops` to `acc`.
pub fn xa_air_sroa_edge_names(ops: Val, acc: Val) -> Val {
    if ops.is_none() {
        acc
    } else {
        let op = head(ops);
        let tag = (if pairp(op) { head(op) } else { None });
        if al_eq(tag, sym("blk-ref")) {
            xa_air_sroa_edge_names(tail(ops), cons(nth(1, op), acc))
        } else if al_eq(tag, sym("sw-arm")) {
            xa_air_sroa_edge_names(cons(nth(2, op), tail(ops)), acc)
        } else {
            xa_air_sroa_edge_names(tail(ops), acc)
        }
    }
}

/// Worklist reachability from the entry block over decided edges. Returns the set of reachable block names.
pub fn xa_air_sroa_reach(work: Val, blocks: Val, blkidx: Val, cb: Val, seen: Val) -> Val {
    if work.is_none() {
        seen
    } else {
        let nm = head(work);
        if seen.contains_key(nm) {
            xa_air_sroa_reach(tail(work), blocks, blkidx, cb, seen)
        } else {
            let bi = blkidx.get(nm);
            if bi.is_none() {
                xa_air_sroa_reach(tail(work), blocks, blkidx, cb, seen)
            } else {
                xa_air_sroa_reach(xa_append_fast(xa_air_sroa_succ_names(al_vec_ref(blocks, bi), cb), tail(work)), blocks, blkidx, cb, map_put(seen, nm, true))
            }
        }
    }
}

/// Positions of the operands of `args` that alias an active root, as a list of `(pos . root-name)`. An alias nested in
/// a `blk-ref` or `sw-arm` operand (an `h.case` target argument) gets position -1, which no use action accepts.
pub fn xa_air_sroa_alias_args(args: Val, j: Val, ctx: Val, good: Val, acc: Val) -> Val {
    if args.is_none() {
        acc
    } else {
        let op = head(args);
        let tag = (if pairp(op) { head(op) } else { None });
        let nm = xa_air_sroa_vname(op);
        let rn = (if nm.is_none() { None } else { (nth(1, ctx)).get(nm) });
        xa_air_sroa_alias_args(tail(args), al_wrap((j + 1)), ctx, good, (if (al_eq(tag, sym("blk-ref")) || al_eq(tag, sym("sw-arm"))) { xa_air_sroa_alias_nested(vec![op], ctx, good, acc) } else { (if ((!rn.is_none()) && good.contains_key(rn)) { cons(cons(j, rn), acc) } else { acc }) }))
    }
}

/// Worklist walk of nested `blk-ref` / `sw-arm` operands: every active alias found is recorded at position -1.
pub fn xa_air_sroa_alias_nested(ops: Val, ctx: Val, good: Val, acc: Val) -> Val {
    if ops.is_none() {
        acc
    } else {
        let op = head(ops);
        let tag = (if pairp(op) { head(op) } else { None });
        let nm = xa_air_sroa_vname(op);
        let rn = (if nm.is_none() { None } else { (nth(1, ctx)).get(nm) });
        if al_eq(tag, sym("blk-ref")) {
            xa_air_sroa_alias_nested(xa_append_fast(nth(2, op), tail(ops)), ctx, good, acc)
        } else if al_eq(tag, sym("sw-arm")) {
            xa_air_sroa_alias_nested(cons(nth(2, op), tail(ops)), ctx, good, acc)
        } else if ((!rn.is_none()) && good.contains_key(rn)) {
            xa_air_sroa_alias_nested(tail(ops), ctx, good, cons(cons(-1, rn), acc))
        } else {
            xa_air_sroa_alias_nested(tail(ops), ctx, good, acc)
        }
    }
}

/// Marks every root of a `(pos . root)` list bad.
pub fn xa_air_sroa_mark_bad(hits: Val, bad: Val) -> Val {
    if hits.is_none() {
        bad
    } else {
        xa_air_sroa_mark_bad(tail(hits), map_put(bad, tail(head(hits)), true))
    }
}

/// Rewrite action for one use of root `r` at operand `pos` of instruction `ins`, or nil when the use escapes:
/// 'del (a decided forwarding check whose result `alias` maps to the same root `rn`), `(rep inst)` or
/// `(val dst type operand)` for a field read.
pub fn xa_air_sroa_use_action(r: Val, rn: Val, pos: Val, ins: Val, cs: Val, alias: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    let dsts = xa_air_inst_dsts(ins);
    let src = xa_air_inst_src(ins);
    let ci = nth(0, cs);
    let cv = nth(1, cs);
    if (pos < 0) {
        None
    } else if (!(pairp(dsts) && tail(dsts).is_none())) {
        None
    } else if (((op == "h.refine") || (op == "h.check")) &&
        (!(alias.get(xa_air_v_dst_name(head(dsts))) == rn))) {
        None
    } else if ((op == "h.refine") && (pos == 0) && al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-fact"))) {
        if al_eq(xa_air_sroa_fact_test(r, nth(1, nth(1, args))), sym("yes")) {
            sym("del")
        } else {
            None
        }
    } else if ((op == "h.check") && (pos == 1) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-kind"))) {
        if al_eq(xa_air_sroa_kind_test(r, (nth(1, head(args))).to_string()), sym("yes")) {
            sym("del")
        } else {
            None
        }
    } else if ((op == "h.is") && (pos == 1) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-kind"))) {
        let k = xa_air_sroa_kind_test(r, (nth(1, head(args))).to_string());
        if k.is_none() {
            None
        } else {
            vec![sym("rep"), xa_air_opt_h_b1_fold_inst(dsts, src, None, al_eq(k, sym("yes")))]
        }
    } else if ((op == "h.null?") && (pos == 0)) {
        vec![sym("rep"), xa_air_opt_h_b1_fold_inst(dsts, src, None, None)]
    } else if ((op == "l.load") && (pos == 1) && al_truthy(&(xa_air_sroa_hdr_load_p(r, args)))) {
        vec![
            sym("rep"),
            xa_air_mk_inst(
                dsts,
                "l.add",
                vec![vec![sym("imm-i"), xa_air_sroa_r_hdr(r)], vec![sym("imm-i"), 0]],
                None,
                src,
                None
            )
        ]
    } else if ((op == "h.vec.len") && (pos == 0) && (!xa_air_sroa_vec_len(r).is_none())) {
        let c = vec![sym("imm-i"), xa_air_sroa_vec_len(r)];
        vec![sym("rep"), xa_air_mk_inst(dsts, "h.const", vec![c], vec!["fix"], src, None)]
    } else if (((op == "l.load") && (pos == 1)) ||
        ((pos == 0) && ((op == "h.car") || (op == "h.cdr") || (op == "h.vec.ref")))) {
        let f = xa_air_sroa_field_op(r, op, args, ci, cv);
        let ty = (if (op == "l.load") { xa_air_sroa_imm_type(nth(0, args)) } else { "val" });
        if f.is_none() {
            None
        } else {
            vec![sym("val"), xa_air_v_dst_name(head(dsts)), ty, f]
        }
    } else {
        None
    }
}

/// Classifies the instructions of one reachable block. Returns `(bad acts)`, `acts` mapping a root name to its list of
/// `(key . action)`.
pub fn xa_air_sroa_classify_insts(insts: Val, i: Val, n: Val, b: Val, ctx: Val, good: Val, cs: Val, bad: Val, acts: Val) -> Val {
    if (i >= n) {
        vec![bad, acts]
    } else {
        let ins = al_vec_ref(insts, i);
        let hits = xa_air_sroa_alias_args(xa_air_inst_args(ins), 0, ctx, good, None);
        if hits.is_none() {
            xa_air_sroa_classify_insts(insts, al_wrap((i + 1)), n, b, ctx, good, cs, bad, acts)
        } else if pairp(tail(hits)) {
            xa_air_sroa_classify_insts(insts, al_wrap((i + 1)), n, b, ctx, good, cs, xa_air_sroa_mark_bad(hits, bad), acts)
        } else {
            let rn = tail(head(hits));
            let a = xa_air_sroa_use_action((nth(0, ctx)).get(rn), rn, head(head(hits)), ins, cs, nth(1, ctx));
            if a.is_none() {
                xa_air_sroa_classify_insts(insts, al_wrap((i + 1)), n, b, ctx, good, cs, map_put(bad, rn, true), acts)
            } else {
                xa_air_sroa_classify_insts(insts, al_wrap((i + 1)), n, b, ctx, good, cs, bad, map_put(acts, rn, cons(cons(xa_air_sroa_key(b, i), a), acts.get(rn))))
            }
        }
    }
}

/// Checks the block-reference arguments of a reachable terminator: an active alias may only flow into a parameter that
/// aliases the same root. Returns the updated bad set.
pub fn xa_air_sroa_classify_edge(bname: Val, args: Val, j: Val, ctx: Val, good: Val, bad: Val) -> Val {
    if args.is_none() {
        bad
    } else {
        let nm = xa_air_sroa_vname(head(args));
        let rn = (if nm.is_none() { None } else { (nth(1, ctx)).get(nm) });
        let pn = xa_air_sroa_param_name_at(ctx, bname, j);
        let ok = if rn.is_none() {
            true
        } else {
            if (!good.contains_key(rn)) {
                true
            } else {
                if ((!pn.is_none()) && (nth(4, ctx)).contains_key(pn) && ((nth(1, ctx)).get(pn) == rn)) {
                    true
                } else {
                    xa_air_sroa_grp_edge_p(ctx, good, pn, rn)
                }
            }
        };
        xa_air_sroa_classify_edge(bname, tail(args), al_wrap((j + 1)), ctx, good, (if al_truthy(&(ok)) { bad } else { map_put(bad, rn, true) }))
    }
}

/// True when root `rn` may flow into active phi-group parameter `pn`: a parameter or feeding root of the same group.
pub fn xa_air_sroa_grp_edge_p(ctx: Val, good: Val, pn: Val, rn: Val) -> Val {
    let gid = (if pn.is_none() { None } else { (nth(6, ctx)).get(pn) });
    if (!gid.is_none()) {
        if good.contains_key(pn) {
            if ((nth(6, ctx)).get(rn) == gid) {
                true
            } else {
                xa_air_sroa_int_in_p(gid, (nth(7, ctx)).get(rn))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Name of parameter `j` of block `bname`, or nil.
pub fn xa_air_sroa_param_name_at(ctx: Val, bname: Val, j: Val) -> Val {
    let bi = (nth(3, ctx)).get(bname);
    if bi.is_none() {
        None
    } else {
        let p = nth(j, xa_air_blk_params(al_vec_ref(nth(2, ctx), bi)));
        if p.is_none() {
            None
        } else {
            xa_air_v_param_name(p)
        }
    }
}

/// Checks all operands of a reachable terminator (decided branches folded first): a direct alias operand escapes.
pub fn xa_air_sroa_classify_term(ops: Val, ctx: Val, good: Val, bad: Val) -> Val {
    if ops.is_none() {
        bad
    } else {
        let op = head(ops);
        let tag = (if pairp(op) { head(op) } else { None });
        if al_eq(tag, sym("blk-ref")) {
            xa_air_sroa_classify_term(tail(ops), ctx, good, xa_air_sroa_classify_edge(nth(1, op), nth(2, op), 0, ctx, good, bad))
        } else if al_eq(tag, sym("sw-arm")) {
            xa_air_sroa_classify_term(cons(nth(2, op), tail(ops)), ctx, good, bad)
        } else {
            xa_air_sroa_classify_term(tail(ops), ctx, good, xa_air_sroa_mark_bad(xa_air_sroa_alias_args(vec![op], 0, ctx, good, None), bad))
        }
    }
}

/// Classifies every reachable block. Returns `(bad acts)`.
pub fn xa_air_sroa_classify(blocks: Val, b: Val, nb: Val, ctx: Val, good: Val, cs: Val, reach: Val, bad: Val, acts: Val) -> Val {
    if (b >= nb) {
        vec![bad, acts]
    } else {
        let blk = al_vec_ref(blocks, b);
        if (!reach.contains_key(xa_air_blk_name(blk))) {
            xa_air_sroa_classify(blocks, al_wrap((b + 1)), nb, ctx, good, cs, reach, bad, acts)
        } else {
            let insts = xa_air_blk_insts(blk);
            let r = xa_air_sroa_classify_insts(insts, 0, insts.len(), b, ctx, good, cs, bad, acts);
            let term = xa_air_opt_cfold_term(xa_air_blk_term(blk), nth(2, cs));
            let bad2 = xa_air_sroa_classify_term(xa_air_term_args(term), ctx, good, nth(0, r));
            xa_air_sroa_classify(blocks, al_wrap((b + 1)), nb, ctx, good, cs, reach, bad2, nth(1, r))
        }
    }
}

/// Removes the roots of `names` that `bad` holds from the active set. Returns `(good . removed-any)`.
pub fn xa_air_sroa_drop_bad(names: Val, bad: Val, good: Val, chg: Val) -> Val {
    if names.is_none() {
        cons(good, chg)
    } else if (bad.contains_key(head(names)) && good.contains_key(head(names))) {
        xa_air_sroa_drop_bad(tail(names), bad, map_del(good, head(names)), true)
    } else {
        xa_air_sroa_drop_bad(tail(names), bad, good, chg)
    }
}

/// Shrinks the active root set to a fixed point: constant facts and reachability come from the active roots only, and a
/// root with an escaping use in a reachable block leaves the set. Returns `(good cs reach acts)`.
pub fn xa_air_sroa_solve(ctx: Val, good: Val, fuel: i64) -> Val {
    let blocks = nth(2, ctx);
    let nb = blocks.len();
    let cs = xa_air_sroa_consts(blocks, 0, nb, ctx, good, vec![HashMap::new(), HashMap::new(), HashMap::new()], 6, 0);
    let reach = xa_air_sroa_reach(vec![xa_air_blk_name(blocks[0])], blocks, nth(3, ctx), nth(2, cs), HashMap::new());
    let cr = xa_air_sroa_classify(blocks, 0, nb, ctx, good, cs, reach, HashMap::new(), HashMap::new());
    let dr = xa_air_sroa_drop_bad(nth(5, ctx), nth(0, cr), good, None);
    let gp = xa_air_sroa_grp_prop(map_keys(nth(8, ctx)), nth(8, ctx), head(dr), None);
    let chg = al_or(tail(dr), || tail(gp));
    if (al_truthy(&(chg)) && (fuel > 0) && (head(gp).len() > 0)) {
        xa_air_sroa_solve(ctx, head(gp), al_wrap((fuel - 1)))
    } else {
        vec![(if al_truthy(&(chg)) { HashMap::new() } else { good }), cs, reach, nth(1, cr)]
    }
}

/// Drops every parameter of a phi group that has a parameter or feeding root outside the active set. Returns
/// `(good . removed-any)`.
pub fn xa_air_sroa_grp_prop(gids: Val, gmem: Val, good: Val, chg: Val) -> Val {
    if gids.is_none() {
        cons(good, chg)
    } else {
        let m = gmem.get(head(gids));
        let dead = (
            (!(al_truthy(&(xa_air_sroa_all_in_p(head(m), good))))) ||
            (!(al_truthy(&(xa_air_sroa_all_in_p(tail(m), good)))))
        );
        let live = xa_air_sroa_any_in_p(head(m), good);
        if (al_truthy(&(dead)) && al_truthy(&(live))) {
            xa_air_sroa_grp_prop(tail(gids), gmem, xa_air_sroa_del_all(head(m), good), true)
        } else {
            xa_air_sroa_grp_prop(tail(gids), gmem, good, chg)
        }
    }
}

/// True when the set `s` holds every name of `xs`.
pub fn xa_air_sroa_all_in_p(xs: Val, s: Val) -> Val {
    if xs.is_none() {
        true
    } else if (!s.contains_key(head(xs))) {
        None
    } else {
        xa_air_sroa_all_in_p(tail(xs), s)
    }
}

/// True when the set `s` holds some name of `xs`.
pub fn xa_air_sroa_any_in_p(xs: Val, s: Val) -> Val {
    if xs.is_none() {
        None
    } else if s.contains_key(head(xs)) {
        true
    } else {
        xa_air_sroa_any_in_p(tail(xs), s)
    }
}

/// Removes every name of `xs` from the set `s`.
pub fn xa_air_sroa_del_all(xs: Val, s: Val) -> Val {
    if xs.is_none() {
        s
    } else {
        xa_air_sroa_del_all(tail(xs), (if s.contains_key(head(xs)) { map_del(s, head(xs)) } else { s }))
    }
}

/// Builds the rewrite tables of the surviving roots: `(act subst dead drop)` with `act` (key -> action), `subst`
/// (field read dst -> variable), `dead` (alias names) and `drop` (block name -> dropped parameter indices).
pub fn xa_air_sroa_plan(names: Val, ctx: Val, good: Val, acts: Val, tbl: Val) -> Val {
    if names.is_none() {
        tbl
    } else {
        let rn = head(names);
        if (!good.contains_key(rn)) {
            xa_air_sroa_plan(tail(names), ctx, good, acts, tbl)
        } else {
            let r = (nth(0, ctx)).get(rn);
            let act0 = xa_air_sroa_plan_dels(cons(nth(6, r), nth(7, r)), nth(0, tbl));
            let st = xa_air_sroa_plan_acts(acts.get(rn), act0, nth(1, tbl));
            xa_air_sroa_plan(tail(names), ctx, good, acts, vec![head(st), tail(st), nth(2, tbl), nth(3, tbl)])
        }
    }
}

/// Marks the defining, allocation and store instruction keys of a surviving root for deletion.
pub fn xa_air_sroa_plan_dels(keys: Val, act: Val) -> Val {
    if keys.is_none() {
        act
    } else if head(keys).is_none() {
        xa_air_sroa_plan_dels(tail(keys), act)
    } else {
        xa_air_sroa_plan_dels(tail(keys), map_put(act, head(keys), sym("del")))
    }
}

/// Adds one root's use actions to `act`, routing variable field reads into `subst`. Returns `(act . subst)`.
pub fn xa_air_sroa_plan_acts(as_: Val, act: Val, subst: Val) -> Val {
    if as_.is_none() {
        cons(act, subst)
    } else {
        let k = head(head(as_));
        let a = tail(head(as_));
        if (pairp(a) && al_eq(head(a), sym("val")) && al_eq(xa_air_v_op_tag(nth(3, a)), sym("var"))) {
            xa_air_sroa_plan_acts(tail(as_), map_put(act, k, sym("del")), map_put(subst, nth(1, a), nth(3, a)))
        } else {
            xa_air_sroa_plan_acts(tail(as_), map_put(act, k, a), subst)
        }
    }
}

/// Collects the dead alias names and dropped block parameters of the surviving roots by walking the alias names.
pub fn xa_air_sroa_plan_aliases(anames: Val, ctx: Val, good: Val, dead: Val, drop: Val) -> Val {
    if anames.is_none() {
        cons(dead, drop)
    } else {
        let nm = head(anames);
        let rn = (nth(1, ctx)).get(nm);
        let pp = (nth(4, ctx)).get(nm);
        if (!good.contains_key(rn)) {
            xa_air_sroa_plan_aliases(tail(anames), ctx, good, dead, drop)
        } else {
            xa_air_sroa_plan_aliases(tail(anames), ctx, good, map_put(dead, nm, true), (if pp.is_none() { drop } else { map_put(drop, head(pp), cons(tail(pp), drop.get(head(pp)))) }))
        }
    }
}

/// Resolves an operand through the substitution map (bounded chain walk).
pub fn xa_air_sroa_resolve(op: Val, subst: Val, fuel: i64) -> Val {
    let nm = xa_air_sroa_vname(op);
    let rep = (if nm.is_none() { None } else { subst.get(nm) });
    if (rep.is_none() || (fuel <= 0)) {
        op
    } else {
        xa_air_sroa_resolve(rep, subst, al_wrap((fuel - 1)))
    }
}

/// True when integer `j` occurs in list `xs`.
pub fn xa_air_sroa_int_in_p(j: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (head(xs) == j) {
        true
    } else {
        xa_air_sroa_int_in_p(j, tail(xs))
    }
}

/// Substitutes operands under the plan `tbl`, dropping or expanding the arguments of removed or split parameters.
pub fn xa_air_sroa_subst_ops(ops: Val, tbl: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let op = head(ops);
        let tag = (if pairp(op) { head(op) } else { None });
        xa_air_sroa_subst_ops(tail(ops), tbl, cons(
            (if al_eq(tag, sym("var")) { xa_air_sroa_resolve(op, nth(1, tbl), 64) } else { (if al_eq(tag, sym("blk-ref")) { xa_air_sroa_subst_blk_ref(op, tbl) } else { (if (al_eq(tag, sym("sw-arm")) && al_eq(xa_air_v_op_tag(nth(2, op)), sym("blk-ref"))) { vec![sym("sw-arm"), nth(1, op), xa_air_sroa_subst_blk_ref(nth(2, op), tbl)] } else { op }) }) }),
            acc
        ))
    }
}

/// Block reference with the arguments of its target's removed parameters dropped, split ones expanded, rest substituted.
pub fn xa_air_sroa_subst_blk_ref(op: Val, tbl: Val) -> Val {
    vec![
        sym("blk-ref"),
        nth(1, op),
        xa_air_sroa_drop_args(nth(2, op), 0, (nth(3, tbl)).get(nth(1, op)), (nth(4, tbl)).get(nth(1, op)), tbl, None)
    ]
}

/// Block-reference argument list without the dropped indices `dj`, split indices `sp` expanded, the rest substituted.
pub fn xa_air_sroa_drop_args(args: Val, j: Val, dj: Val, sp: Val, tbl: Val, acc: Val) -> Val {
    let se = (if args.is_none() { None } else { xa_air_sroa_assq(j, sp) });
    if args.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_air_sroa_int_in_p(j, dj))) {
        xa_air_sroa_drop_args(tail(args), al_wrap((j + 1)), dj, sp, tbl, acc)
    } else if (!se.is_none()) {
        xa_air_sroa_drop_args(tail(args), al_wrap((j + 1)), dj, sp, tbl, xa_air_sroa_expand(head(args), tail(se), tbl, acc))
    } else {
        xa_air_sroa_drop_args(tail(args), al_wrap((j + 1)), dj, sp, tbl, cons(xa_air_sroa_resolve(head(args), nth(1, tbl), 64), acc))
    }
}

/// Entry `(j . specs)` of a split list, or nil.
pub fn xa_air_sroa_assq(j: Val, sp: Val) -> Val {
    if sp.is_none() {
        None
    } else if (head(head(sp)) == j) {
        head(sp)
    } else {
        xa_air_sroa_assq(j, tail(sp))
    }
}

/// Pushes the field operands (spec order) of the root an argument into a split parameter aliases onto `acc`.
pub fn xa_air_sroa_expand(op: Val, specs: Val, tbl: Val, acc: Val) -> Val {
    if specs.is_none() {
        acc
    } else {
        let ctx = nth(5, tbl);
        let r = (nth(0, ctx)).get((nth(1, ctx)).get(xa_air_sroa_vname(op)));
        let k = nth(0, head(specs));
        let f = (if (k == -1) { nth(0, xa_air_sroa_r_elems(r)) } else { (if (k == -2) { nth(1, xa_air_sroa_r_elems(r)) } else { tail(xa_air_sroa_r_slots(r).get(k)) }) });
        xa_air_sroa_expand(op, tail(specs), tbl, cons(xa_air_sroa_resolve(f, nth(1, tbl), 64), acc))
    }
}

/// Facts with `len-of` references renamed through `subst` and dropped when they name a dead alias or a non-variable.
pub fn xa_air_sroa_facts(facts: Val, subst: Val, dead: Val, acc: Val) -> Val {
    if facts.is_none() {
        reverse(acc)
    } else {
        let f = head(facts);
        if (pairp(f) && (head(f) == "len-of") && pairp(tail(f))) {
            let rep = xa_air_sroa_resolve(vec![sym("var"), nth(1, f)], subst, 64);
            xa_air_sroa_facts(tail(facts), subst, dead, if ((!(al_eq(head(rep), sym("var")))) || dead.contains_key(nth(1, rep))) {
                acc
            } else {
                cons(vec!["len-of", nth(1, rep)], acc)
            })
        } else {
            xa_air_sroa_facts(tail(facts), subst, dead, cons(f, acc))
        }
    }
}

/// Materializes a non-variable field operand read into `dst` of type `ty` (`h.const` or `l.add k 0`).
pub fn xa_air_sroa_remat(dst: Val, ty: Val, op: Val, src: Val) -> Val {
    if (ty == "i64") {
        xa_air_mk_inst(vec![vec![dst, "i64"]], "l.add", vec![op, vec![sym("imm-i"), 0]], None, src, None)
    } else {
        xa_air_mk_inst(vec![vec![dst, "val"]], "h.const", vec![op], None, src, None)
    }
}

/// Rewrites one block's instructions under the plan. Returns the new instruction list (reversed in `acc`).
pub fn xa_air_sroa_rw_insts(insts: Val, i: Val, n: Val, b: Val, tbl: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let ins = al_vec_ref(insts, i);
        let a = (nth(0, tbl)).get(xa_air_sroa_key(b, i));
        let subst = nth(1, tbl);
        if al_eq(a, sym("del")) {
            xa_air_sroa_rw_insts(insts, al_wrap((i + 1)), n, b, tbl, acc)
        } else if (pairp(a) && al_eq(head(a), sym("rep"))) {
            xa_air_sroa_rw_insts(insts, al_wrap((i + 1)), n, b, tbl, cons(nth(1, a), acc))
        } else if (pairp(a) && al_eq(head(a), sym("val"))) {
            xa_air_sroa_rw_insts(insts, al_wrap((i + 1)), n, b, tbl, cons(
                xa_air_sroa_remat(nth(1, a), nth(2, a), xa_air_sroa_resolve(nth(3, a), subst, 64), xa_air_inst_src(ins)),
                acc
            ))
        } else {
            xa_air_sroa_rw_insts(insts, al_wrap((i + 1)), n, b, tbl, cons(
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    xa_air_inst_op(ins),
                    xa_air_sroa_subst_ops(xa_air_inst_args(ins), tbl, None),
                    xa_air_sroa_facts(xa_air_inst_facts(ins), subst, nth(2, tbl), None),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                ),
                acc
            ))
        }
    }
}

/// Block parameters without the dropped indices, split ones replaced by their field parameters, the `len-of` facts of
/// the rest renamed like instruction facts.
pub fn xa_air_sroa_rw_params(ps: Val, j: Val, dj: Val, sp: Val, tbl: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_air_sroa_int_in_p(j, dj))) {
        xa_air_sroa_rw_params(tail(ps), al_wrap((j + 1)), dj, sp, tbl, acc)
    } else if (!((xa_air_sroa_assq(j, sp)).is_none())) {
        xa_air_sroa_rw_params(tail(ps), al_wrap((j + 1)), dj, sp, tbl, xa_air_sroa_spec_params(tail(xa_air_sroa_assq(j, sp)), acc))
    } else {
        let p = head(ps);
        xa_air_sroa_rw_params(tail(ps), al_wrap((j + 1)), dj, sp, tbl, cons(
            if (pairp(tail(p)) && pairp(tail(tail(p)))) {
                vec![nth(0, p), nth(1, p), xa_air_sroa_facts(nth(2, p), nth(1, tbl), nth(2, tbl), None)]
            } else {
                p
            },
            acc
        ))
    }
}

/// Rewrites every reachable block (decided branches become jumps) and drops the unreachable ones.
pub fn xa_air_sroa_rw_blocks(blocks: Val, b: Val, nb: Val, reach: Val, cb: Val, tbl: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let bname = xa_air_blk_name(blk);
        if (!reach.contains_key(bname)) {
            xa_air_sroa_rw_blocks(blocks, al_wrap((b + 1)), nb, reach, cb, tbl, acc)
        } else {
            let insts = xa_air_blk_insts(blk);
            let term = xa_air_opt_cfold_term(xa_air_blk_term(blk), cb);
            let nterm = xa_air_mk_term(
                xa_air_term_op(term),
                xa_air_sroa_subst_ops(xa_air_term_args(term), tbl, None),
                xa_air_term_src(term),
                xa_air_term_attrs(term)
            );
            let nblk = xa_air_mk_blk(
                xa_air_blk_id(blk),
                bname,
                xa_air_sroa_rw_params(xa_air_blk_params(blk), 0, (nth(3, tbl)).get(bname), (nth(4, tbl)).get(bname), tbl, None),
                xa_air_list_to_vec(xa_air_sroa_rw_insts(insts, 0, insts.len(), b, tbl, None)),
                nterm,
                xa_air_blk_attrs(blk)
            );
            xa_air_sroa_rw_blocks(blocks, al_wrap((b + 1)), nb, reach, cb, tbl, cons(nblk, acc))
        }
    }
}

/// Block-name index of a block vector, rebuilt here because an inliner may leave the function's own index stale.
pub fn xa_air_sroa_blkidx(blocks: Val, b: Val, nb: Val, idx: Val) -> Val {
    if (b >= nb) {
        idx
    } else {
        xa_air_sroa_blkidx(blocks, al_wrap((b + 1)), nb, map_put(idx, xa_air_blk_name(al_vec_ref(blocks, b)), b))
    }
}

/// Initial active set: every discovered root.
pub fn xa_air_sroa_all_good(names: Val, good: Val) -> Val {
    if names.is_none() {
        good
    } else {
        xa_air_sroa_all_good(tail(names), map_put(good, head(names), true))
    }
}

/// One SROA round over a function, retried on a loop-versioned copy when nothing changes (extending the guard tails of
/// this pass invocation only when `tails-ok`). Returns `fn` itself when no root survives.
pub fn xa_air_sroa_round(fn_: Val, tails_ok: Val) -> Val {
    let r = xa_air_sroa_round_core(fn_);
    if al_eq(r, fn_) {
        xa_air_sroa_version_try(fn_, tails_ok)
    } else {
        r
    }
}

/// One SROA round without loop versioning: discovery, aliasing, loop-carried phi groups, the escape fixed point and
/// the rewrite. Returns `fn` itself when no root survives.
pub fn xa_air_sroa_round_core(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let disc = xa_air_sroa_discover(blocks, nb);
    let names = nth(1, disc);
    if names.is_none() {
        fn_
    } else {
        let cfg = xa_air_sroa_cfg_loop(blocks, 0, nb, HashMap::new(), HashMap::new());
        let af0 = xa_air_sroa_alias_fix(blocks, head(cfg), tail(cfg), nth(2, disc), xa_air_sroa_seed_alias(names, HashMap::new()), HashMap::new(), 8);
        let gx = xa_air_sroa_gx(blocks, nb, cfg, head(af0), disc);
        let af = if (nth(5, gx)).is_none() {
            af0
        } else {
            xa_air_sroa_alias_fix(blocks, head(cfg), tail(cfg), nth(2, disc), xa_air_sroa_seed_alias(nth(1, gx), HashMap::new()), HashMap::new(), 8)
        };
        let blkidx = xa_air_sroa_blkidx(blocks, 0, nb, HashMap::new());
        let ctx = vec![nth(0, gx), head(af), blocks, blkidx, tail(af), nth(1, gx), nth(2, gx), nth(3, gx), nth(4, gx)];
        let sv = xa_air_sroa_solve(ctx, xa_air_sroa_all_good(nth(1, gx), HashMap::new()), al_wrap((2 * al_wrap((xa_list_len(nth(1, gx)) + 1)))));
        if ((nth(0, sv)).len() == 0) {
            fn_
        } else {
            xa_air_sroa_apply(fn_, blocks, nb, ctx, af, gx, sv)
        }
    }
}

/// Rewrites `fn` under the solved active set `sv`: deletions, field substitutions, dropped and split parameters.
pub fn xa_air_sroa_apply(fn_: Val, blocks: Val, nb: Val, ctx: Val, af: Val, gx: Val, sv: Val) -> Val {
    let good = nth(0, sv);
    let t0 = xa_air_sroa_plan(nth(5, ctx), ctx, good, nth(3, sv), vec![HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new()]);
    let dd = xa_air_sroa_plan_aliases(map_keys(head(af)), ctx, good, HashMap::new(), HashMap::new());
    let tbl = vec![
        nth(0, t0),
        nth(1, t0),
        head(dd),
        tail(dd),
        xa_air_sroa_plan_split(nth(5, gx), good, HashMap::new()),
        ctx
    ];
    xa_air_opt_rebuild_fn(
        fn_,
        xa_air_sroa_rw_blocks(blocks, 0, nb, nth(2, sv), nth(2, nth(1, sv)), tbl, None)
    )
}

/// Split table of the surviving group parameters `(p bname j specs)`: block name -> list of `(j . specs)`.
pub fn xa_air_sroa_plan_split(ps: Val, good: Val, spl: Val) -> Val {
    if ps.is_none() {
        spl
    } else {
        let e = head(ps);
        xa_air_sroa_plan_split(tail(ps), good, if good.contains_key(nth(0, e)) {
            map_put(spl, nth(1, e), cons(cons(nth(2, e), nth(3, e)), spl.get(nth(1, e))))
        } else {
            spl
        })
    }
}

/// Field parameters `(name type)` of one split parameter's specs `((slot type name) ...)`, pushed onto `acc`.
pub fn xa_air_sroa_spec_params(specs: Val, acc: Val) -> Val {
    if specs.is_none() {
        acc
    } else {
        xa_air_sroa_spec_params(tail(specs), cons(vec![nth(2, head(specs)), nth(1, head(specs)), None], acc))
    }
}

/// Records the `h.const` symbol or fixnum operand of each destination of one block's instructions into `cvm`.
pub fn xa_air_sroa_cv_insts(insts: Val, i: Val, n: Val, cvm: Val) -> Val {
    if (i >= n) {
        cvm
    } else {
        let ins = al_vec_ref(insts, i);
        let d0 = xa_air_sroa_dst1(ins);
        let args = xa_air_inst_args(ins);
        let a0 = (if pairp(args) { head(args) } else { None });
        let ok = (
            (!d0.is_none()) &&
            (
                (xa_air_inst_op(ins).to_string() == "h.const") &&
                (pairp(a0) && (al_eq(head(a0), sym("imm-sym")) || (!xa_air_sroa_imm_int(a0).is_none())))
            )
        );
        xa_air_sroa_cv_insts(insts, al_wrap((i + 1)), n, (if al_truthy(&(ok)) { map_put(cvm, d0, a0) } else { cvm }))
    }
}

/// Symbol and fixnum constants of every `h.const` destination of a function.
pub fn xa_air_sroa_cv_scan(blocks: Val, b: Val, nb: Val, cvm: Val) -> Val {
    if (b >= nb) {
        cvm
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_sroa_cv_scan(blocks, al_wrap((b + 1)), nb, xa_air_sroa_cv_insts(insts, 0, insts.len(), cvm))
    }
}

/// Constant immediate a field operand stands for (a symbol or fixnum immediate, or an `h.const` of one), or nil.
pub fn xa_air_sroa_op_const(op: Val, cvm: Val) -> Val {
    let tag = (if pairp(op) { head(op) } else { None });
    if al_eq(tag, sym("var")) {
        cvm.get(nth(1, op))
    } else if al_eq(tag, sym("imm-sym")) {
        op
    } else if (!xa_air_sroa_imm_int(op).is_none()) {
        op
    } else {
        None
    }
}

/// Adds the names one block defines (parameters and destinations) to the set `s`.
pub fn xa_air_sroa_defs_insts(insts: Val, i: Val, n: Val, s: Val) -> Val {
    if (i >= n) {
        s
    } else {
        xa_air_sroa_defs_insts(insts, al_wrap((i + 1)), n, xa_air_sroa_defs_dsts(xa_air_inst_dsts(al_vec_ref(insts, i)), s))
    }
}

/// Adds the destination names of `ds` (or block parameters) to the set `s`.
pub fn xa_air_sroa_defs_dsts(ds: Val, s: Val) -> Val {
    if ds.is_none() {
        s
    } else {
        xa_air_sroa_defs_dsts(tail(ds), map_put(s, nth(0, head(ds)), true))
    }
}

/// Every SSA name the blocks define (rebuilt here because an inliner may leave the value table stale).
pub fn xa_air_sroa_defnames(blocks: Val, b: Val, nb: Val, s: Val) -> Val {
    if (b >= nb) {
        s
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        xa_air_sroa_defnames(blocks, al_wrap((b + 1)), nb, xa_air_sroa_defs_insts(insts, 0, insts.len(), xa_air_sroa_defs_dsts(xa_air_blk_params(blk), s)))
    }
}

/// Adds the terminator edges of `ops` leaving block `b` to `inc` as `target -> list of (b . args)`.
pub fn xa_air_sroa_inc_edges(ops: Val, b: Val, inc: Val) -> Val {
    if ops.is_none() {
        inc
    } else {
        let op = head(ops);
        let tag = (if pairp(op) { head(op) } else { None });
        if al_eq(tag, sym("blk-ref")) {
            xa_air_sroa_inc_edges(tail(ops), b, map_put(inc, nth(1, op), cons(cons(b, nth(2, op)), inc.get(nth(1, op)))))
        } else if al_eq(tag, sym("sw-arm")) {
            xa_air_sroa_inc_edges(cons(nth(2, op), tail(ops)), b, inc)
        } else {
            xa_air_sroa_inc_edges(tail(ops), b, inc)
        }
    }
}

/// Terminator edges into every block with their source block index.
pub fn xa_air_sroa_inc_src(blocks: Val, b: Val, nb: Val, inc: Val) -> Val {
    if (b >= nb) {
        inc
    } else {
        xa_air_sroa_inc_src(blocks, al_wrap((b + 1)), nb, xa_air_sroa_inc_edges(xa_air_term_args(xa_air_blk_term(al_vec_ref(blocks, b))), b, inc))
    }
}

/// True when every incoming edge `(src . args)` of `es` carries exactly `n` arguments.
pub fn xa_air_sroa_src_lens_p(es: Val, n: Val) -> Val {
    if es.is_none() {
        true
    } else if (!(xa_list_len(tail(head(es))) == n)) {
        None
    } else {
        xa_air_sroa_src_lens_p(tail(es), n)
    }
}

/// Adds the unaliased `val` parameters of one block to the candidates `cand` (name -> (block . index)).
pub fn xa_air_sroa_gc_params(ps: Val, j: Val, bname: Val, alias: Val, cand: Val) -> Val {
    if ps.is_none() {
        cand
    } else {
        let nm = xa_air_v_param_name(head(ps));
        xa_air_sroa_gc_params(tail(ps), al_wrap((j + 1)), bname, alias, if ((xa_air_v_param_type(head(ps)).to_string() == "val") && (!alias.contains_key(nm))) {
            map_put(cand, nm, cons(bname, j))
        } else {
            cand
        })
    }
}

/// Candidate phi parameters: unaliased `val` parameters of blocks eligible for aliasing with uniform incoming edges.
pub fn xa_air_sroa_gc_blocks(blocks: Val, b: Val, nb: Val, inc: Val, badt: Val, alias: Val, cand: Val) -> Val {
    if (b >= nb) {
        cand
    } else {
        let blk = al_vec_ref(blocks, b);
        let bname = xa_air_blk_name(blk);
        let ps = xa_air_blk_params(blk);
        let es = inc.get(bname);
        xa_air_sroa_gc_blocks(blocks, al_wrap((b + 1)), nb, inc, badt, alias, if (ps.is_none() ||
                es.is_none() ||
                badt.contains_key(bname) ||
                (!(al_truthy(&(xa_air_sroa_src_lens_p(es, xa_list_len(ps))))))) {
            cand
        } else {
            xa_air_sroa_gc_params(ps, 0, bname, alias, cand)
        })
    }
}

/// Class of an incoming argument of a candidate: 'param (a candidate), 'root (an alias of a discovered root), 'ext (a
/// variable passed by a source block of the set `ext-ok`, or by any block when it is `t`), or nil.
pub fn xa_air_sroa_arg_class(op: Val, src: Val, alias: Val, roots: Val, cand: Val, ext_ok: Val) -> Val {
    let nm = xa_air_sroa_vname(op);
    if nm.is_none() {
        None
    } else if cand.contains_key(nm) {
        sym("param")
    } else if (alias.contains_key(nm) && roots.contains_key(alias.get(nm))) {
        sym("root")
    } else if ((!ext_ok.is_none()) && (al_eq(ext_ok, true) || ext_ok.contains_key(src))) {
        sym("ext")
    } else {
        None
    }
}

/// True when argument `j` of every incoming edge of `es` classifies.
pub fn xa_air_sroa_gc_args_ok(es: Val, j: Val, alias: Val, roots: Val, cand: Val, ext_ok: Val) -> Val {
    if es.is_none() {
        true
    } else if (xa_air_sroa_arg_class(nth(j, tail(head(es))), head(head(es)), alias, roots, cand, ext_ok)).is_none() {
        None
    } else {
        xa_air_sroa_gc_args_ok(tail(es), j, alias, roots, cand, ext_ok)
    }
}

/// One greatest-fixed-point sweep dropping candidates with an unclassifiable incoming argument. Returns (cand . changed).
pub fn xa_air_sroa_gc_sweep(names: Val, inc: Val, alias: Val, roots: Val, cand: Val, ext_ok: Val, chg: Val) -> Val {
    if names.is_none() {
        cons(cand, chg)
    } else {
        let pj = cand.get(head(names));
        if (pj.is_none() ||
            al_truthy(&(xa_air_sroa_gc_args_ok(inc.get(head(pj)), tail(pj), alias, roots, cand, ext_ok)))) {
            xa_air_sroa_gc_sweep(tail(names), inc, alias, roots, cand, ext_ok, chg)
        } else {
            xa_air_sroa_gc_sweep(tail(names), inc, alias, roots, map_del(cand, head(names)), ext_ok, true)
        }
    }
}

/// Coinductive candidate set: sweeps until stable, or no candidate when `fuel` runs out first.
pub fn xa_air_sroa_gc_fix(names: Val, inc: Val, alias: Val, roots: Val, cand: Val, ext_ok: Val, fuel: i64) -> Val {
    let r = xa_air_sroa_gc_sweep(names, inc, alias, roots, cand, ext_ok, None);
    if (!al_truthy(&(tail(r)))) {
        head(r)
    } else if (fuel > 0) {
        xa_air_sroa_gc_fix(names, inc, alias, roots, head(r), ext_ok, al_wrap((fuel - 1)))
    } else {
        HashMap::new()
    }
}

/// Appends `(p . q)` for every incoming argument `j` of `es` that names a candidate `q`.
pub fn xa_air_sroa_gc_pairs_es(es: Val, j: Val, p: Val, cand: Val, acc: Val) -> Val {
    if es.is_none() {
        acc
    } else {
        let q = xa_air_sroa_vname(nth(j, tail(head(es))));
        xa_air_sroa_gc_pairs_es(tail(es), j, p, cand, (if ((!q.is_none()) && cand.contains_key(q)) { cons(cons(p, q), acc) } else { acc }))
    }
}

/// Parameter flow pairs `(p . q)`: candidate `q` passed into candidate `p`.
pub fn xa_air_sroa_gc_pairs(names: Val, inc: Val, cand: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let pj = cand.get(head(names));
        xa_air_sroa_gc_pairs(tail(names), inc, cand, if pj.is_none() {
            acc
        } else {
            xa_air_sroa_gc_pairs_es(inc.get(head(pj)), tail(pj), head(names), cand, acc)
        })
    }
}

/// Initial component labels: the k-th name gets label k.
pub fn xa_air_sroa_lab_init(names: Val, k: i64, lab: Val) -> Val {
    if names.is_none() {
        lab
    } else {
        xa_air_sroa_lab_init(tail(names), al_wrap((k + 1)), map_put(lab, head(names), k))
    }
}

/// One label sweep: both ends of each pair take the smaller label. Returns (lab . changed).
pub fn xa_air_sroa_lab_sweep(pairs: Val, lab: Val, chg: Val) -> Val {
    if pairs.is_none() {
        cons(lab, chg)
    } else {
        let p = head(head(pairs));
        let q = tail(head(pairs));
        let a = lab.get(p);
        let b = lab.get(q);
        if (a == b) {
            xa_air_sroa_lab_sweep(tail(pairs), lab, chg)
        } else if (a < b) {
            xa_air_sroa_lab_sweep(tail(pairs), map_put(lab, q, a), true)
        } else {
            xa_air_sroa_lab_sweep(tail(pairs), map_put(lab, p, b), true)
        }
    }
}

/// Connected-component labels of the flow pairs (bounded sweeps; an unconverged split only forms smaller groups).
pub fn xa_air_sroa_lab_fix(pairs: Val, lab: Val, fuel: i64) -> Val {
    let r = xa_air_sroa_lab_sweep(pairs, lab, None);
    if (al_truthy(&(tail(r))) && (fuel > 0)) {
        xa_air_sroa_lab_fix(pairs, head(r), al_wrap((fuel - 1)))
    } else {
        head(r)
    }
}

/// Surviving candidates grouped by label: label -> list of names.
pub fn xa_air_sroa_lab_groups(names: Val, lab: Val, cand: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else if (!cand.contains_key(head(names))) {
        xa_air_sroa_lab_groups(tail(names), lab, cand, acc)
    } else {
        let l = lab.get(head(names));
        xa_air_sroa_lab_groups(tail(names), lab, cand, map_put(acc, l, cons(head(names), acc.get(l))))
    }
}

/// Feeding roots of argument `j` of the edges `es` (a set) and whether an entry value feeds it. Returns (fs . ext).
pub fn xa_air_sroa_gf_es(es: Val, j: Val, alias: Val, roots: Val, cand: Val, fs: Val, ext: Val) -> Val {
    if es.is_none() {
        cons(fs, ext)
    } else {
        let op = nth(j, tail(head(es)));
        let cl = xa_air_sroa_arg_class(op, head(head(es)), alias, roots, cand, true);
        xa_air_sroa_gf_es(tail(es), j, alias, roots, cand, (if al_eq(cl, sym("root")) { map_put(fs, alias.get(xa_air_sroa_vname(op)), true) } else { fs }), (if al_truthy(&(ext)) { ext } else { al_eq(cl, sym("ext")) }))
    }
}

/// Feeding roots and entry-value flag of the parameters `ps` of one group. Returns (fs . ext).
pub fn xa_air_sroa_gf(ps: Val, inc: Val, alias: Val, roots: Val, cand: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        let pj = cand.get(head(ps));
        xa_air_sroa_gf(tail(ps), inc, alias, roots, cand, xa_air_sroa_gf_es(inc.get(head(pj)), tail(pj), alias, roots, cand, head(acc), tail(acc)))
    }
}

/// True when every slot of `keys` has the same type in slot maps `a` and `b`.
pub fn xa_air_sroa_slots_match(keys: Val, a: Val, b: Val) -> Val {
    if keys.is_none() {
        true
    } else if (!(b.contains_key(head(keys)) && (head(a.get(head(keys))) == head(b.get(head(keys)))))) {
        None
    } else {
        xa_air_sroa_slots_match(tail(keys), a, b)
    }
}

/// True when every feeding root of `fs` has the kind, pointer tag, header and slot layout of `r0`.
pub fn xa_air_sroa_shapes_ok(fs: Val, roots: Val, r0: Val) -> Val {
    if fs.is_none() {
        true
    } else {
        let r = roots.get(head(fs));
        if (xa_air_sroa_r_kind(r) == xa_air_sroa_r_kind(r0)) {
            if (xa_air_sroa_r_tag(r) == xa_air_sroa_r_tag(r0)) {
                if (xa_air_sroa_r_hdr(r) == xa_air_sroa_r_hdr(r0)) {
                    if (xa_air_sroa_r_slots(r).len() == xa_air_sroa_r_slots(r0).len()) {
                        if al_truthy(&(xa_air_sroa_slots_match(map_keys(xa_air_sroa_r_slots(r0)), xa_air_sroa_r_slots(r0), xa_air_sroa_r_slots(r)))) {
                            xa_air_sroa_shapes_ok(tail(fs), roots, r0)
                        } else {
                            None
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
        } else {
            None
        }
    }
}

/// Constant of slot `k` agreed on by every feeding root of `fs`, or nil.
pub fn xa_air_sroa_slot_const(fs: Val, roots: Val, k: Val, cvm: Val, c: Val) -> Val {
    if fs.is_none() {
        c
    } else {
        let x = xa_air_sroa_op_const(tail(xa_air_sroa_r_slots(roots.get(head(fs))).get(k)), cvm);
        if (x.is_none() || ((!c.is_none()) && (!(x == c)))) {
            None
        } else {
            xa_air_sroa_slot_const(tail(fs), roots, k, cvm, x)
        }
    }
}

/// Splits the slots of the group shape into `(consts . fields)`: consts maps a slot to `(type . immediate)`, fields lists
/// the varying `(slot . type)` in slot order.
pub fn xa_air_sroa_slot_split(keys: Val, r0: Val, fs: Val, roots: Val, cvm: Val, consts: Val, fields: Val) -> Val {
    if keys.is_none() {
        cons(consts, reverse(fields))
    } else {
        let k = head(keys);
        let ty = head(xa_air_sroa_r_slots(r0).get(k));
        let c = xa_air_sroa_slot_const(fs, roots, k, cvm, None);
        if c.is_none() {
            xa_air_sroa_slot_split(tail(keys), r0, fs, roots, cvm, consts, cons(cons(k, ty), fields))
        } else {
            xa_air_sroa_slot_split(tail(keys), r0, fs, roots, cvm, map_put(consts, k, cons(ty, c)), fields)
        }
    }
}

/// True when block `bname` lies on a CFG cycle (it is reachable from one of its successors).
pub fn xa_air_sroa_on_cycle_p(bname: Val, blocks: Val, blkidx: Val) -> Val {
    let bi = blkidx.get(bname);
    (
        (!bi.is_none()) &&
        (xa_air_sroa_reach(xa_air_sroa_succ_names(al_vec_ref(blocks, bi), HashMap::new()), blocks, blkidx, HashMap::new(), HashMap::new())).contains_key(bname)
    )
}

/// True when some parameter of `ps` belongs to a block on a CFG cycle (the group is loop-carried).
pub fn xa_air_sroa_loop_grp_p(ps: Val, cand: Val, blocks: Val, blkidx: Val) -> Val {
    if ps.is_none() {
        None
    } else if al_truthy(&(xa_air_sroa_on_cycle_p(head(cand.get(head(ps))), blocks, blkidx))) {
        true
    } else {
        xa_air_sroa_loop_grp_p(tail(ps), cand, blocks, blkidx)
    }
}

/// One phi group `(ps fs fields consts r0 ext)` from a component `ps`, or nil without a uniformly shaped feeding root,
/// or with an entry value feeding it unless `ext-ok` and the group is loop-carried (only a loop can version on its
/// shape). A group every edge feeds with fresh roots may be acyclic: an `if` or `match` whose arms each build the record.
pub fn xa_air_sroa_mk_group(ps: Val, bx: Val, inc: Val, alias: Val, roots: Val, cand: Val, cvm: Val, ext_ok: Val) -> Val {
    let fe = xa_air_sroa_gf(ps, inc, alias, roots, cand, cons(HashMap::new(), None));
    let fs = map_keys(head(fe));
    let r0 = (if fs.is_none() { None } else { roots.get(head(fs)) });
    if (r0.is_none() ||
        (al_truthy(&(tail(fe))) && (!al_truthy(&(ext_ok)))) ||
        (!(al_truthy(&(xa_air_sroa_shapes_ok(fs, roots, r0))))) ||
        (al_truthy(&(tail(fe))) &&
            (!(al_truthy(&(xa_air_sroa_loop_grp_p(ps, cand, head(bx), tail(bx)))))))) {
        None
    } else {
        let sp = if (xa_air_sroa_r_kind(r0) == "pair") {
            cons(HashMap::new(), vec![cons(-1, "val"), cons(-2, "val")])
        } else {
            xa_air_sroa_slot_split(map_keys(xa_air_sroa_r_slots(r0)), r0, fs, roots, cvm, HashMap::new(), None)
        };
        if (xa_list_len(tail(sp)) > 16) {
            None
        } else {
            vec![ps, fs, tail(sp), head(sp), r0, tail(fe)]
        }
    }
}

/// Builds the groups of every component label of `labs`.
pub fn xa_air_sroa_mk_groups(labs: Val, gm: Val, bx: Val, inc: Val, alias: Val, roots: Val, cand: Val, cvm: Val, ext_ok: Val, acc: Val) -> Val {
    if labs.is_none() {
        acc
    } else {
        let g = xa_air_sroa_mk_group(gm.get(head(labs)), bx, inc, alias, roots, cand, cvm, ext_ok);
        xa_air_sroa_mk_groups(tail(labs), gm, bx, inc, alias, roots, cand, cvm, ext_ok, (if g.is_none() { acc } else { cons(g, acc) }))
    }
}

/// Phi groups of a function: candidate parameters every incoming edge feeds with a root alias or another candidate
/// (greatest fixed point), split into connected components. Returns `(cand . groups)`.
pub fn xa_air_sroa_groups(blocks: Val, nb: Val, inc: Val, badt: Val, alias: Val, roots: Val, cvm: Val, ext_ok: Val) -> Val {
    let cand0 = xa_air_sroa_gc_blocks(blocks, 0, nb, inc, badt, alias, HashMap::new());
    let names = map_keys(cand0);
    let n = al_wrap((xa_list_len(names) + 1));
    if names.is_none() {
        cons(cand0, None)
    } else {
        let cand = xa_air_sroa_gc_fix(names, inc, alias, roots, cand0, ext_ok, n);
        let pairs = xa_air_sroa_gc_pairs(names, inc, cand, None);
        let lab = xa_air_sroa_lab_fix(pairs, xa_air_sroa_lab_init(names, 0, HashMap::new()), n);
        let gm = xa_air_sroa_lab_groups(names, lab, cand, HashMap::new());
        cons(
            cand,
            xa_air_sroa_mk_groups(map_keys(gm), gm, cons(blocks, xa_air_sroa_blkidx(blocks, 0, nb, HashMap::new())), inc, alias, roots, cand, cvm, ext_ok, None)
        )
    }
}

/// Field specs `((slot type name) ...)` of group parameter `p` with fresh names. Returns (specs . taken).
pub fn xa_air_sroa_fnames(fields: Val, p: Val, vt: Val, taken: Val, k: i64, acc: Val) -> Val {
    if fields.is_none() {
        cons(reverse(acc), taken)
    } else {
        let nm = xa_air_opt_licm_fresh(p, "_sr", k, vt, taken);
        xa_air_sroa_fnames(tail(fields), p, vt, map_put(taken, nm, true), al_wrap((k + 1)), cons(vec![head(head(fields)), tail(head(fields)), nm], acc))
    }
}

/// Slot map of a group parameter's root record: the constants plus one field variable per spec.
pub fn xa_air_sroa_spec_slots(specs: Val, slots: Val) -> Val {
    if specs.is_none() {
        slots
    } else {
        xa_air_sroa_spec_slots(tail(specs), map_put(slots, nth(0, head(specs)), cons(nth(1, head(specs)), vec![sym("var"), nth(2, head(specs))])))
    }
}

/// Root record of a group parameter: the group shape read through its field variables (no defining instruction).
pub fn xa_air_sroa_pseudo_root(r0: Val, consts: Val, specs: Val) -> Val {
    if (xa_air_sroa_r_kind(r0) == "pair") {
        xa_air_sroa_mk_root("pair", 1, None, HashMap::new(), vec![vec![sym("var"), nth(2, nth(0, specs))], vec![sym("var"), nth(2, nth(1, specs))]], None, None, None)
    } else {
        xa_air_sroa_mk_root(xa_air_sroa_r_kind(r0), xa_air_sroa_r_tag(r0), xa_air_sroa_r_hdr(r0), xa_air_sroa_spec_slots(specs, consts), None, None, None, None)
    }
}

/// Adds the parameters of group `g` (number `gid`) to the extension `(roots names gmap gfeed gmem psplit taken)`.
pub fn xa_air_sroa_gx_params(ps: Val, g: Val, gid: Val, cand: Val, vt: Val, gx: Val) -> Val {
    if ps.is_none() {
        gx
    } else {
        let p = head(ps);
        let fr = xa_air_sroa_fnames(nth(2, g), p, vt, nth(6, gx), 0, None);
        let pj = cand.get(p);
        xa_air_sroa_gx_params(tail(ps), g, gid, cand, vt, vec![
            map_put(nth(0, gx), p, xa_air_sroa_pseudo_root(nth(4, g), nth(3, g), head(fr))),
            cons(p, nth(1, gx)),
            map_put(nth(2, gx), p, gid),
            nth(3, gx),
            nth(4, gx),
            cons(vec![p, head(pj), tail(pj), head(fr)], nth(5, gx)),
            tail(fr)
        ])
    }
}

/// Records group `gid` as a group of each feeding root of `fs`.
pub fn xa_air_sroa_gx_feed(fs: Val, gid: Val, gfeed: Val) -> Val {
    if fs.is_none() {
        gfeed
    } else {
        xa_air_sroa_gx_feed(tail(fs), gid, map_put(gfeed, head(fs), cons(gid, gfeed.get(head(fs)))))
    }
}

/// Adds every group of `gs` to the extension.
pub fn xa_air_sroa_gx_loop(gs: Val, gid: i64, cand: Val, vt: Val, gx: Val) -> Val {
    if gs.is_none() {
        gx
    } else {
        let g = head(gs);
        let gx1 = xa_air_sroa_gx_params(nth(0, g), g, gid, cand, vt, gx);
        xa_air_sroa_gx_loop(tail(gs), al_wrap((gid + 1)), cand, vt, vec![
            nth(0, gx1),
            nth(1, gx1),
            nth(2, gx1),
            xa_air_sroa_gx_feed(nth(1, g), gid, nth(3, gx1)),
            map_put(nth(4, gx1), gid, cons(nth(0, g), nth(1, g))),
            nth(5, gx1),
            nth(6, gx1)
        ])
    }
}

/// Phi-group extension of the discovered roots: `(roots names gmap gfeed gmem psplit taken)`, where group parameters
/// become roots of their own read through fresh field variables.
pub fn xa_air_sroa_gx(blocks: Val, nb: Val, cfg: Val, alias: Val, disc: Val) -> Val {
    let gr = xa_air_sroa_groups(blocks, nb, xa_air_sroa_inc_src(blocks, 0, nb, HashMap::new()), tail(cfg), alias, nth(0, disc), xa_air_sroa_cv_scan(blocks, 0, nb, HashMap::new()), None);
    let gx0 = vec![
        nth(0, disc),
        nth(1, disc),
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        None,
        HashMap::new()
    ];
    if tail(gr).is_none() {
        gx0
    } else {
        xa_air_sroa_gx_loop(tail(gr), 0, head(gr), xa_air_sroa_defnames(blocks, 0, nb, HashMap::new()), gx0)
    }
}

/// Gives a function whose entry block is a loop header a fresh parameter-passing entry block (`fn` when it is not).
pub fn xa_air_sroa_entry_split(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let inc = head(xa_air_sroa_cfg_loop(blocks, 0, nb, HashMap::new(), HashMap::new()));
    if (!inc.contains_key(xa_air_blk_name(blocks[0]))) {
        fn_
    } else {
        xa_air_opt_rebuild_fn(
            fn_,
            xa_air_list_to_vec(
                xa_air_opt_licm_entry_pre(
                    xa_air_opt_licm_vec_to_list(blocks, al_wrap((nb - 1)), None),
                    None,
                    xa_air_sroa_blkidx(blocks, 0, nb, HashMap::new()),
                    xa_air_sroa_defnames(blocks, 0, nb, HashMap::new())
                )
            )
        )
    }
}

/// Versioned group parameters of the groups `gs` fed by an entry value: block name -> (index -> group).
pub fn xa_air_sroa_vp_map(gs: Val, cand: Val, vp: Val) -> Val {
    if gs.is_none() {
        vp
    } else {
        xa_air_sroa_vp_map(tail(gs), cand, if al_truthy(&(nth(5, head(gs)))) {
            xa_air_sroa_vp_params(nth(0, head(gs)), head(gs), cand, vp)
        } else {
            vp
        })
    }
}

/// Adds each parameter of group `g` to the versioning map.
pub fn xa_air_sroa_vp_params(ps: Val, g: Val, cand: Val, vp: Val) -> Val {
    if ps.is_none() {
        vp
    } else {
        let pj = cand.get(head(ps));
        let m = vp.get(head(pj));
        xa_air_sroa_vp_params(tail(ps), g, cand, map_put(vp, head(pj), map_put((if m.is_none() { HashMap::new() } else { m }), tail(pj), g)))
    }
}

/// Versioning plan `(vp alias roots tails)` of a function, or nil when no group needs a guard or the function has
/// handlers or instruction-level block targets. Unknown values may enter from the entry block or from the
/// tail of an earlier version guard (`tails`: block index -> failure edge).
pub fn xa_air_sroa_vplan(fn_: Val, tails_ok: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let disc = xa_air_sroa_discover(blocks, nb);
    let cfg = xa_air_sroa_cfg_loop(blocks, 0, nb, HashMap::new(), HashMap::new());
    if ((nth(1, disc)).is_none() || (!(tail(cfg).len() == 1))) {
        None
    } else {
        let af = xa_air_sroa_alias_fix(blocks, head(cfg), tail(cfg), nth(2, disc), xa_air_sroa_seed_alias(nth(1, disc), HashMap::new()), HashMap::new(), 8);
        let inc = xa_air_sroa_inc_src(blocks, 0, nb, HashMap::new());
        let tails = if al_truthy(&(tails_ok)) {
            xa_air_sroa_vg_tails(blocks, 1, nb, inc, HashMap::new())
        } else {
            HashMap::new()
        };
        let gr = xa_air_sroa_groups(blocks, nb, inc, tail(cfg), head(af), nth(0, disc), xa_air_sroa_cv_scan(blocks, 0, nb, HashMap::new()), map_put(tails, 0, true));
        let vp = xa_air_sroa_vp_map(tail(gr), head(gr), HashMap::new());
        if (vp.len() == 0) {
            None
        } else {
            vec![vp, head(af), nth(0, disc), tails]
        }
    }
}

/// True when every instruction of `insts` is a side-effect-free guard or copy operation of a version guard chain.
pub fn xa_air_sroa_vg_pure_p(insts: Val, i: i64, n: i64) -> Val {
    if (i >= n) {
        true
    } else {
        let op = (xa_air_inst_op(al_vec_ref(insts, i))).to_string();
        if ((op == "l.load") ||
                (op == "h.refine") ||
                (op == "h.is") ||
                (op == "h.const") ||
                (op == "h.car") ||
                (op == "h.cdr") ||
                (op == "l.eq") ||
                (op == "h.eq") ||
                (op == "l.alloc") ||
                (op == "l.store") ||
                (op == "l.tag") ||
                (op == "h.cons") ||
                (op == "h.vec.new") ||
                (op == "l.add")) {
            xa_air_sroa_vg_pure_p(insts, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// Failure edge of a version guard tail: block `b` named `sroa_vg*` ending in a jump, with one predecessor ending in a
/// guard `br` to it, both holding only guard and copy instructions. Returns the failure edge or nil.
pub fn xa_air_sroa_vg_tail(blocks: Val, b: Val, inc: Val) -> Val {
    let blk = al_vec_ref(blocks, b);
    let bn = xa_air_blk_name(blk);
    let es = inc.get(bn);
    let pb = (if (pairp(es) && tail(es).is_none()) { al_vec_ref(blocks, head(head(es))) } else { None });
    let pt = (if pb.is_none() { None } else { xa_air_blk_term(pb) });
    let pa = (if pt.is_none() { None } else { xa_air_term_args(pt) });
    if ((bn.len() > 7) &&
        ((&bn[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "sroa_vg") &&
        (xa_air_term_op(xa_air_blk_term(blk)).to_string() == "jump") &&
        (!pt.is_none()) &&
        (xa_air_term_op(pt).to_string() == "br") &&
        (xa_list_len(pa) == 3) &&
        (nth(1, nth(1, pa)) == bn) &&
        al_eq(xa_air_v_op_tag(nth(2, pa)), sym("blk-ref")) &&
        (!(nth(1, nth(2, pa)) == bn)) &&
        al_truthy(&(xa_air_sroa_vg_pure_p(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len()))) &&
        al_truthy(&(xa_air_sroa_vg_pure_p(xa_air_blk_insts(pb), 0, xa_air_blk_insts(pb).len())))) {
        nth(2, pa)
    } else {
        None
    }
}

/// Version guard tails of blocks `b`..: block index -> failure edge.
pub fn xa_air_sroa_vg_tails(blocks: Val, b: Val, nb: Val, inc: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let f = xa_air_sroa_vg_tail(blocks, b, inc);
        xa_air_sroa_vg_tails(blocks, al_wrap((b + 1)), nb, inc, (if f.is_none() { acc } else { map_put(acc, b, f) }))
    }
}

/// Second chance for a function the plain round left unchanged: versions its loops whose phi groups an unknown entry
/// value also feeds, kept only when SROA then replaces every guard-built copy.
pub fn xa_air_sroa_version_try(fn_: Val, tails_ok: Val) -> Val {
    let d = xa_air_sroa_discover(xa_air_fn_blocks(fn_), xa_air_fn_blocks(fn_).len());
    if (nth(1, d)).is_none() {
        fn_
    } else {
        let fn1 = xa_air_sroa_entry_split(fn_);
        let vx = xa_air_sroa_vplan(fn1, tails_ok);
        if vx.is_none() {
            fn_
        } else {
            let b1 = xa_air_fn_blocks(fn1);
            let full = xa_air_sroa_ve_any_p(xa_air_term_args(xa_air_blk_term(b1[0])), vx);
            let vr = (if (!al_truthy(&(full))) { xa_air_sroa_chain_extend(fn1, vx) } else { (if (xa_air_sroa_n_insts(b1, 0, b1.len(), 0) <= 400) { xa_air_sroa_version(fn1, vx) } else { None }) });
            let r = (if vr.is_none() { fn_ } else { xa_air_sroa_round_core(head(vr)) });
            let bs = xa_air_fn_blocks(r);
            if ((!vr.is_none()) &&
                (!(al_eq(r, head(vr)))) &&
                (!(al_truthy(&(xa_air_sroa_any_in_p(tail(vr), xa_air_sroa_defnames(bs, 0, bs.len(), HashMap::new()))))))) {
                r
            } else {
                fn_
            }
        }
    }
}

/// Names an instruction list defines, pushed onto `acc`.
pub fn xa_air_sroa_insts_defs(insts: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_sroa_insts_defs(insts, al_wrap((i + 1)), n, xa_air_sroa_dst_names(xa_air_inst_dsts(al_vec_ref(insts, i)), acc))
    }
}

/// Destination (or parameter) names of `ds`, pushed onto `acc`.
pub fn xa_air_sroa_dst_names(ds: Val, acc: Val) -> Val {
    if ds.is_none() {
        acc
    } else {
        xa_air_sroa_dst_names(tail(ds), cons(nth(0, head(ds)), acc))
    }
}

/// Renaming map entries `name -> (var fresh)` for the names `ns`. Returns (vm . taken).
pub fn xa_air_sroa_cl_names(ns: Val, vt: Val, vm: Val, taken: Val) -> Val {
    if ns.is_none() {
        cons(vm, taken)
    } else {
        let nn = xa_air_opt_licm_fresh(head(ns), "_ov", 0, vt, taken);
        xa_air_sroa_cl_names(tail(ns), vt, map_put(vm, head(ns), vec![sym("var"), nn]), map_put(taken, nn, true))
    }
}

/// Clone maps of blocks `b`.. (block and SSA names to fresh `_ov` names). Returns (vm bm bi taken).
pub fn xa_air_sroa_cl_maps(blocks: Val, b: Val, nb: Val, vt: Val, bi: Val, vm: Val, bm: Val, taken: Val) -> Val {
    if (b >= nb) {
        vec![vm, bm, bi, taken]
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let bn = xa_air_opt_licm_fresh_blk(concat(xa_air_blk_name(blk), "_ov"), 0, bi);
        let r = xa_air_sroa_cl_names(xa_air_sroa_insts_defs(insts, 0, insts.len(), xa_air_sroa_dst_names(xa_air_blk_params(blk), None)), vt, vm, taken);
        xa_air_sroa_cl_maps(blocks, al_wrap((b + 1)), nb, vt, map_put(bi, bn, true), head(r), map_put(bm, xa_air_blk_name(blk), bn), tail(r))
    }
}

/// Variable operands renamed through `vm`.
pub fn xa_air_sroa_cl_vars(ops: Val, vm: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let r = (if al_eq(xa_air_v_op_tag(head(ops)), sym("var")) { vm.get(nth(1, head(ops))) } else { None });
        xa_air_sroa_cl_vars(tail(ops), vm, cons((if r.is_none() { head(ops) } else { r }), acc))
    }
}

/// Block reference retargeted through `bm` with renamed arguments.
pub fn xa_air_sroa_cl_ref(op: Val, vm: Val, bm: Val) -> Val {
    let n = bm.get(nth(1, op));
    vec![
        sym("blk-ref"),
        (if n.is_none() { nth(1, op) } else { n }),
        xa_air_sroa_cl_vars(nth(2, op), vm, None)
    ]
}

/// Operands renamed through the clone maps (block references and switch arms included).
pub fn xa_air_sroa_cl_ops(ops: Val, vm: Val, bm: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let op = head(ops);
        let tag = (if pairp(op) { head(op) } else { None });
        xa_air_sroa_cl_ops(tail(ops), vm, bm, cons(
            (if al_eq(tag, sym("var")) { head(xa_air_sroa_cl_vars(vec![op], vm, None)) } else { (if al_eq(tag, sym("blk-ref")) { xa_air_sroa_cl_ref(op, vm, bm) } else { (if (al_eq(tag, sym("sw-arm")) && al_eq(xa_air_v_op_tag(nth(2, op)), sym("blk-ref"))) { vec![sym("sw-arm"), nth(1, op), xa_air_sroa_cl_ref(nth(2, op), vm, bm)] } else { op }) }) }),
            acc
        ))
    }
}

/// Renamed destinations or parameters: the name from `vm`, the type and the facts (`len-of` renamed) kept.
pub fn xa_air_sroa_cl_dsts(ds: Val, vm: Val, acc: Val) -> Val {
    if ds.is_none() {
        reverse(acc)
    } else {
        let d = head(ds);
        let nn = nth(1, vm.get(nth(0, d)));
        let rest = if (pairp(tail(d)) && pairp(tail(tail(d)))) {
            vec![nth(1, d), xa_air_sroa_facts(nth(2, d), vm, HashMap::new(), None)]
        } else {
            tail(d)
        };
        xa_air_sroa_cl_dsts(tail(ds), vm, cons(cons(nn, rest), acc))
    }
}

/// Renamed copy of an instruction vector.
pub fn xa_air_sroa_cl_insts(insts: Val, i: Val, n: Val, vm: Val, bm: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(insts, i);
        xa_air_sroa_cl_insts(insts, al_wrap((i + 1)), n, vm, bm, cons(
            xa_air_mk_inst(
                xa_air_sroa_cl_dsts(xa_air_inst_dsts(ins), vm, None),
                xa_air_inst_op(ins),
                xa_air_sroa_cl_ops(xa_air_inst_args(ins), vm, bm, None),
                xa_air_sroa_facts(xa_air_inst_facts(ins), vm, HashMap::new(), None),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))
    }
}

/// Renamed copies of blocks `b`.. (the original loop version a failed entry guard runs).
pub fn xa_air_sroa_cl_blocks(blocks: Val, b: Val, nb: Val, vm: Val, bm: Val, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let insts = xa_air_blk_insts(blk);
        xa_air_sroa_cl_blocks(blocks, al_wrap((b + 1)), nb, vm, bm, cons(
            xa_air_mk_blk(
                -1,
                bm.get(xa_air_blk_name(blk)),
                xa_air_sroa_cl_dsts(xa_air_blk_params(blk), vm, None),
                xa_air_sroa_cl_insts(insts, 0, insts.len(), vm, bm, None),
                xa_air_mk_term(
                    xa_air_term_op(term),
                    xa_air_sroa_cl_ops(xa_air_term_args(term), vm, bm, None),
                    xa_air_term_src(term),
                    xa_air_term_attrs(term)
                ),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))
    }
}

/// Guard builder state `(vt taken bi cnt blocks records cur-name cur-insts)`: fresh SSA name `<base><n>`.
pub fn xa_air_sroa_vg_fresh(base: Val, st: Val) -> Val {
    let nm = xa_air_opt_licm_fresh(base, "", nth(3, st), nth(0, st), nth(1, st));
    cons(
        nm,
        vec![
            nth(0, st),
            map_put(nth(1, st), nm, true),
            nth(2, st),
            al_wrap((nth(3, st) + 1)),
            nth(4, st),
            nth(5, st),
            nth(6, st),
            nth(7, st)
        ]
    )
}

/// Fresh guard block name; returns (name . st).
pub fn xa_air_sroa_vg_fresh_blk(st: Val) -> Val {
    let nm = xa_air_opt_licm_fresh_blk("sroa_vg", nth(3, st), nth(2, st));
    cons(
        nm,
        vec![
            nth(0, st),
            nth(1, st),
            map_put(nth(2, st), nm, true),
            al_wrap((nth(3, st) + 1)),
            nth(4, st),
            nth(5, st),
            nth(6, st),
            nth(7, st)
        ]
    )
}

/// Appends an instruction to the current guard block.
pub fn xa_air_sroa_vg_emit(ins: Val, st: Val) -> Val {
    vec![
        nth(0, st),
        nth(1, st),
        nth(2, st),
        nth(3, st),
        nth(4, st),
        nth(5, st),
        nth(6, st),
        cons(ins, nth(7, st))
    ]
}

/// Emits `(= (<fresh> ty) (op args...))`; returns (var . st).
pub fn xa_air_sroa_vg_def(base: Val, ty: Val, op: Val, args: Val, st: Val) -> Val {
    let nr = xa_air_sroa_vg_fresh(base, st);
    cons(
        vec![sym("var"), head(nr)],
        xa_air_sroa_vg_emit(xa_air_mk_inst(vec![vec![head(nr), ty]], op, args, None, None, None), tail(nr))
    )
}

/// Ends the current guard block with `term` and opens block `next` (nil for none).
pub fn xa_air_sroa_vg_close(term: Val, next: Val, st: Val) -> Val {
    let blk = xa_air_mk_blk(-1, nth(6, st), None, xa_air_list_to_vec(reverse(nth(7, st))), term, None);
    vec![nth(0, st), nth(1, st), nth(2, st), nth(3, st), cons(blk, nth(4, st)), nth(5, st), next, None]
}

/// Ends the current guard block with `br cnd next fail` and continues in a fresh block `next`.
pub fn xa_air_sroa_vg_br(cnd: Val, fail: Val, st: Val) -> Val {
    let nr = xa_air_sroa_vg_fresh_blk(st);
    xa_air_sroa_vg_close(xa_air_mk_term("br", vec![cnd, vec![sym("blk-ref"), head(nr), None], fail], None, None), head(nr), tail(nr))
}

/// Emits one equality check per constant slot of `keys` on the refined entry value `ur`, failing to `fail`.
pub fn xa_air_sroa_vg_consts(keys: Val, consts: Val, ur: Val, fail: Val, st: Val) -> Val {
    if keys.is_none() {
        st
    } else {
        let c = consts.get(head(keys));
        let ty = head(c);
        let x = xa_air_sroa_vg_def("sroa_vf", ty, "l.load", vec![vec![sym("imm-type"), ty], ur, vec![sym("imm-i"), head(keys)]], st);
        let e = if (ty == "val") {
            {
                let y = xa_air_sroa_vg_def("sroa_vc", "val", "h.const", vec![tail(c)], tail(x));
                xa_air_sroa_vg_def("sroa_vk", "b1", "h.eq", vec![head(x), head(y)], tail(y))
            }
        } else {
            xa_air_sroa_vg_def("sroa_vk", "b1", "l.eq", vec![head(x), tail(c)], tail(x))
        };
        xa_air_sroa_vg_consts(tail(keys), consts, ur, fail, xa_air_sroa_vg_br(head(e), fail, tail(e)))
    }
}

/// Loads the varying fields of the refined entry value `ur`. Returns (slot -> (type . var) . st).
pub fn xa_air_sroa_vg_loads(fields: Val, ur: Val, st: Val, vals: Val) -> Val {
    if fields.is_none() {
        cons(vals, st)
    } else {
        let k = head(head(fields));
        let ty = tail(head(fields));
        let x = xa_air_sroa_vg_def("sroa_vf", ty, "l.load", vec![vec![sym("imm-type"), ty], ur, vec![sym("imm-i"), k]], st);
        xa_air_sroa_vg_loads(tail(fields), ur, tail(x), map_put(vals, k, cons(ty, head(x))))
    }
}

/// Operand `(type . op)` of slot `k` for the copy: a loaded field, an `h.const` of a `val` constant or the immediate.
pub fn xa_air_sroa_vg_slot_op(k: Val, vals: Val, consts: Val, st: Val) -> Val {
    let v = vals.get(k);
    let c = consts.get(k);
    if (!v.is_none()) {
        cons(v, st)
    } else if (head(c) == "val") {
        let r = xa_air_sroa_vg_def("sroa_vc", "val", "h.const", vec![tail(c)], st);
        cons(cons("val", head(r)), tail(r))
    } else {
        cons(c, st)
    }
}

/// Emits the initializing stores of a raw copy `p` for the slots `keys`.
pub fn xa_air_sroa_vg_stores(keys: Val, p: Val, vals: Val, consts: Val, st: Val) -> Val {
    if keys.is_none() {
        st
    } else {
        let o = xa_air_sroa_vg_slot_op(head(keys), vals, consts, st);
        xa_air_sroa_vg_stores(tail(keys), p, vals, consts, xa_air_sroa_vg_emit(xa_air_mk_inst(
            None,
            "l.store",
            vec![
                vec![sym("imm-type"), head(head(o))],
                p,
                vec![sym("imm-i"), al_wrap((head(keys) + 5))],
                tail(head(o))
            ],
            None,
            None,
            None
        ), tail(o)))
    }
}

/// Emits the elements `k`.. of a boxed vector copy and the `h.vec.new`. Returns (var . st).
pub fn xa_air_sroa_vg_vec(n: Val, k: Val, vals: Val, consts: Val, st: Val, acc: Val) -> Val {
    if (k >= n) {
        xa_air_sroa_vg_def("sroa_vr", "val", "h.vec.new", reverse(acc), st)
    } else {
        let o = xa_air_sroa_vg_slot_op(al_wrap((11 + al_wrap((k * 8)))), vals, consts, st);
        xa_air_sroa_vg_vec(n, al_wrap((k + 1)), vals, consts, tail(o), cons(tail(head(o)), acc))
    }
}

/// Emits a fresh record of group `g`'s shape holding the fields of the refined entry value `ur`. Returns (var . st).
pub fn xa_air_sroa_vg_build(ur: Val, g: Val, st: Val) -> Val {
    let r0 = nth(4, g);
    let ld = xa_air_sroa_vg_loads(nth(2, g), ur, st, HashMap::new());
    if (nth(5, r0)).is_none() {
        xa_air_sroa_vg_vec(xa_air_sroa_vec_len(r0), 0, head(ld), nth(3, g), tail(ld), None)
    } else {
        let hdr = xa_air_sroa_r_hdr(r0);
        let p = xa_air_sroa_vg_def("sroa_vp", "ptr", "l.alloc", vec![vec![sym("imm-i"), al_wrap(al_div(hdr, 256))], vec![sym("imm-i"), hdr]], tail(ld));
        let s1 = xa_air_sroa_vg_stores(map_keys(xa_air_sroa_r_slots(r0)), head(p), head(ld), nth(3, g), tail(p));
        xa_air_sroa_vg_def("sroa_vr", "val", "l.tag", vec![head(p), vec![sym("imm-i"), 5]], s1)
    }
}

/// Emits the guard and copy of entry value `u` for group `g`: kind and exact header tests, constant slot checks, field
/// loads and a fresh record of the group shape, any failed test jumping to `fail`. Returns (var . st).
pub fn xa_air_sroa_vg_ext(u: Val, g: Val, fail: Val, st: Val) -> Val {
    let r0 = nth(4, g);
    let k = xa_air_sroa_r_kind(r0);
    let c1 = xa_air_sroa_vg_def("sroa_vk", "b1", "h.is", vec![vec![sym("imm-kind"), k], u], st);
    let ur = xa_air_sroa_vg_def("sroa_vu", "val", "h.refine", vec![u, vec![sym("imm-fact"), vec!["kind", k]]], xa_air_sroa_vg_br(head(c1), fail, tail(c1)));
    if (k == "pair") {
        let a = xa_air_sroa_vg_def("sroa_vf", "val", "h.car", vec![head(ur)], tail(ur));
        let d = xa_air_sroa_vg_def("sroa_vf", "val", "h.cdr", vec![head(ur)], tail(a));
        xa_air_sroa_vg_def("sroa_vr", "val", "h.cons", vec![head(a), head(d)], tail(d))
    } else {
        let h = xa_air_sroa_vg_def("sroa_vh", "i64", "l.load", vec![
            vec![sym("imm-type"), "i64"],
            head(ur),
            vec![sym("imm-i"), al_wrap((0 - xa_air_sroa_r_tag(r0)))]
        ], tail(ur));
        let c2 = xa_air_sroa_vg_def("sroa_vk", "b1", "l.eq", vec![head(h), vec![sym("imm-i"), xa_air_sroa_r_hdr(r0)]], tail(h));
        let s3 = xa_air_sroa_vg_consts(map_keys(nth(3, g)), nth(3, g), head(ur), fail, xa_air_sroa_vg_br(head(c2), fail, tail(c2)));
        xa_air_sroa_vg_build(head(ur), g, s3)
    }
}

/// Entry-value positions `(j . group)` of one entry edge: versioned parameters fed a variable that aliases no root.
pub fn xa_air_sroa_ve_exts(args: Val, j: i64, gm: Val, vx: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        let g = (if gm.is_none() { None } else { gm.get(j) });
        let nm = xa_air_sroa_vname(head(args));
        let ext = (
            (!g.is_none()) &&
            (
                (!nm.is_none()) &&
                (!((nth(1, vx)).contains_key(nm) && (nth(2, vx)).contains_key((nth(1, vx)).get(nm))))
            )
        );
        xa_air_sroa_ve_exts(tail(args), al_wrap((j + 1)), gm, vx, (if al_truthy(&(ext)) { cons(cons(j, g), acc) } else { acc }))
    }
}

/// Guards and copies every entry value of `ex`. Returns (index -> copy var . st), recording the copies in `st`.
pub fn xa_air_sroa_vg_exts(ex: Val, args: Val, fail: Val, st: Val, subs: Val) -> Val {
    if ex.is_none() {
        cons(subs, st)
    } else {
        let j = head(head(ex));
        let r = xa_air_sroa_vg_ext(nth(j, args), tail(head(ex)), fail, st);
        let s1 = tail(r);
        xa_air_sroa_vg_exts(tail(ex), args, fail, vec![
            nth(0, s1),
            nth(1, s1),
            nth(2, s1),
            nth(3, s1),
            nth(4, s1),
            cons(nth(1, head(r)), nth(5, s1)),
            nth(6, s1),
            nth(7, s1)
        ], map_put(subs, j, head(r)))
    }
}

/// Edge arguments with the guarded positions replaced by their copies.
pub fn xa_air_sroa_ve_subargs(args: Val, j: i64, subs: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        let r = subs.get(j);
        xa_air_sroa_ve_subargs(tail(args), al_wrap((j + 1)), subs, cons((if r.is_none() { head(args) } else { r }), acc))
    }
}

/// Routes one edge through a guard chain when it feeds an unknown value to a versioned parameter: success copies the
/// value and continues into the loop, failure takes `bm` (a fixed edge, or the clone of the target under the map `bm`).
/// Returns (edge . st).
pub fn xa_air_sroa_ve_edge(ref_: Val, vx: Val, bm: Val, st: Val) -> Val {
    let ex = xa_air_sroa_ve_exts(nth(2, ref_), 0, (nth(0, vx)).get(nth(1, ref_)), vx, None);
    if ex.is_none() {
        cons(ref_, st)
    } else {
        let nr = xa_air_sroa_vg_fresh_blk(st);
        let s0 = tail(nr);
        let s1 = vec![nth(0, s0), nth(1, s0), nth(2, s0), nth(3, s0), nth(4, s0), nth(5, s0), head(nr), None];
        let gr = xa_air_sroa_vg_exts(ex, nth(2, ref_), (if mapp(bm) { vec![sym("blk-ref"), bm.get(nth(1, ref_)), nth(2, ref_)] } else { bm }), s1, HashMap::new());
        let jt = xa_air_mk_term(
            "jump",
            vec![vec![sym("blk-ref"), nth(1, ref_), xa_air_sroa_ve_subargs(nth(2, ref_), 0, head(gr), None)]],
            None,
            None
        );
        cons(vec![sym("blk-ref"), head(nr), None], xa_air_sroa_vg_close(jt, None, tail(gr)))
    }
}

/// Rewrites the entry terminator operands edge by edge. Returns (ops . st).
pub fn xa_air_sroa_ve_ops(ops: Val, vx: Val, bm: Val, st: Val, acc: Val) -> Val {
    if ops.is_none() {
        cons(reverse(acc), st)
    } else {
        let op = head(ops);
        let tag = (if pairp(op) { head(op) } else { None });
        if al_eq(tag, sym("blk-ref")) {
            let r = xa_air_sroa_ve_edge(op, vx, bm, st);
            xa_air_sroa_ve_ops(tail(ops), vx, bm, tail(r), cons(head(r), acc))
        } else if (al_eq(tag, sym("sw-arm")) && al_eq(xa_air_v_op_tag(nth(2, op)), sym("blk-ref"))) {
            let r = xa_air_sroa_ve_edge(nth(2, op), vx, bm, st);
            xa_air_sroa_ve_ops(tail(ops), vx, bm, tail(r), cons(vec![sym("sw-arm"), nth(1, op), head(r)], acc))
        } else {
            xa_air_sroa_ve_ops(tail(ops), vx, bm, st, cons(op, acc))
        }
    }
}

/// True when some edge of `ops` feeds an unknown value to a versioned parameter.
pub fn xa_air_sroa_ve_any_p(ops: Val, vx: Val) -> Val {
    if ops.is_none() {
        None
    } else if (al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")) &&
        pairp(xa_air_sroa_ve_exts(nth(2, head(ops)), 0, (nth(0, vx)).get(nth(1, head(ops))), vx, None))) {
        true
    } else if al_eq(xa_air_v_op_tag(head(ops)), sym("sw-arm")) {
        xa_air_sroa_ve_any_p(cons(nth(2, head(ops)), tail(ops)), vx)
    } else {
        xa_air_sroa_ve_any_p(tail(ops), vx)
    }
}

/// Extends the guard tails of an already versioned function: each tail edge feeding unknown values (fields an earlier
/// copy loaded) to versioned parameters gets its own guard chain failing to the tail's failure edge. Returns
/// (fn . copy-names).
pub fn xa_air_sroa_chain_extend(fn_: Val, vx: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let st0 = vec![
        xa_air_sroa_defnames(blocks, 0, nb, HashMap::new()),
        HashMap::new(),
        xa_air_sroa_blkidx(blocks, 0, nb, HashMap::new()),
        0,
        None,
        None,
        None,
        None
    ];
    let r = xa_air_sroa_ce_blocks(blocks, 0, nb, vx, st0, None);
    cons(
        xa_air_opt_rebuild_fn(fn_, xa_air_list_to_vec(xa_append_fast(head(r), reverse(nth(4, tail(r)))))),
        nth(5, tail(r))
    )
}

/// Blocks with every guard tail terminator routed through new guard chains. Returns (blocks . st).
pub fn xa_air_sroa_ce_blocks(blocks: Val, b: Val, nb: Val, vx: Val, st: Val, acc: Val) -> Val {
    if (b >= nb) {
        cons(reverse(acc), st)
    } else {
        let blk = al_vec_ref(blocks, b);
        let f = (nth(3, vx)).get(b);
        let term = xa_air_blk_term(blk);
        let er = (if f.is_none() { None } else { xa_air_sroa_ve_ops(xa_air_term_args(term), vx, f, st, None) });
        xa_air_sroa_ce_blocks(blocks, al_wrap((b + 1)), nb, vx, (if er.is_none() { st } else { tail(er) }), cons(
            if er.is_none() {
                blk
            } else {
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_blk_insts(blk),
                    xa_air_mk_term(xa_air_term_op(term), head(er), xa_air_term_src(term), xa_air_term_attrs(term)),
                    xa_air_blk_attrs(blk)
                )
            },
            acc
        ))
    }
}

/// Loop-versioned copy of `fn` under plan `vx`: the entry block, its guard chains, the blocks to optimize and a renamed
/// original copy behind every failed guard. Returns (fn . copy-names).
pub fn xa_air_sroa_version(fn_: Val, vx: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let vt = xa_air_sroa_defnames(blocks, 0, nb, HashMap::new());
    let cm = xa_air_sroa_cl_maps(blocks, 1, nb, vt, xa_air_sroa_blkidx(blocks, 0, nb, HashMap::new()), HashMap::new(), HashMap::new(), HashMap::new());
    let e = blocks[0];
    let term = xa_air_blk_term(e);
    let er = xa_air_sroa_ve_ops(xa_air_term_args(term), vx, nth(1, cm), vec![vt, nth(3, cm), nth(2, cm), 0, None, None, None, None], None);
    let ne = xa_air_mk_blk(
        0,
        xa_air_blk_name(e),
        xa_air_blk_params(e),
        xa_air_blk_insts(e),
        xa_air_mk_term(xa_air_term_op(term), head(er), xa_air_term_src(term), xa_air_term_attrs(term)),
        xa_air_blk_attrs(e)
    );
    let ob = xa_air_sroa_cl_blocks(blocks, 1, nb, nth(0, cm), nth(1, cm), None);
    let body = tail(xa_air_opt_licm_vec_to_list(blocks, al_wrap((nb - 1)), None));
    cons(
        xa_air_opt_rebuild_fn(
            fn_,
            xa_air_list_to_vec(cons(ne, xa_append_fast(body, xa_append_fast(reverse(nth(4, tail(er))), ob))))
        ),
        nth(5, tail(er))
    )
}

/// Name -> function index of a module's functions.
pub fn xa_air_sroa_fn_map(fns: Val, m: Val) -> Val {
    if fns.is_none() {
        m
    } else {
        xa_air_sroa_fn_map(tail(fns), map_put(m, xa_air_fn_name(head(fns)), head(fns)))
    }
}

/// True when every attribute of a closure call site is semantic-free for a direct call: `pure`, `cap` (the inliner checks
/// the callee's capabilities) or a `ret-guard` of `any`.
pub fn xa_air_sroa_clo_attrs_ok(attrs: Val) -> Val {
    if attrs.is_none() {
        true
    } else if (!pairp(head(attrs))) {
        None
    } else if ((head(head(attrs)) == "pure") || (head(head(attrs)) == "cap")) {
        xa_air_sroa_clo_attrs_ok(tail(attrs))
    } else if ((head(head(attrs)) == "ret-guard") && (nth(1, head(attrs)) == "any")) {
        xa_air_sroa_clo_attrs_ok(tail(attrs))
    } else {
        None
    }
}

/// True when every parameter spec of `ps` has type `val`.
pub fn xa_air_sroa_all_val_p(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if (!(xa_air_v_param_type(head(ps)).to_string() == "val")) {
        None
    } else {
        xa_air_sroa_all_val_p(tail(ps))
    }
}

/// True when `fn` can stand behind a devirtualized closure: one `val` result, `val` parameters, no instrumentation or
/// special entry attribute and no variadic result.
pub fn xa_air_sroa_lam_ok_p(fn_: Val) -> Val {
    if (!fn_.is_none()) {
        if (xa_air_fn_rets(fn_) == vec!["val"]) {
            if (!al_truthy(&(xa_air_opt_h_inline_fn_forbidden_attr_p(fn_)))) {
                if al_truthy(&(xa_air_sroa_all_val_p(xa_air_fn_params(fn_)))) {
                    (xa_list_len(xa_air_blk_params(xa_air_fn_blocks(fn_)[0])) == xa_list_len(xa_air_fn_params(fn_)))
                } else {
                    None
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

/// Collects `l.clo.self` results of one block's instructions into the set `s`.
pub fn xa_air_sroa_self_insts(insts: Val, i: Val, n: Val, s: Val) -> Val {
    if (i >= n) {
        s
    } else {
        let ins = al_vec_ref(insts, i);
        xa_air_sroa_self_insts(insts, al_wrap((i + 1)), n, if ((xa_air_inst_op(ins).to_string() == "l.clo.self") && (!xa_air_sroa_dst1(ins).is_none())) {
            map_put(s, xa_air_sroa_dst1(ins), true)
        } else {
            s
        })
    }
}

/// Environment rewrite of one block of a lambda: capture loads become cap parameters (`subst`), `l.clo.self` and those
/// loads are deleted (`dels`). Returns `(subst dels)` or nil when the closure itself is used any other way.
pub fn xa_air_sroa_env_insts(insts: Val, i: Val, n: Val, b: Val, selfs: Val, ncaps: Val, cps: Val, st: Val) -> Val {
    if (i >= n) {
        st
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let hit = ((xa_air_sroa_count_refs(args, selfs, HashMap::new())).len() > 0);
        let off = (if (xa_list_len(args) == 3) { xa_air_sroa_imm_int(nth(2, args)) } else { None });
        let k = (if off.is_none() { -1 } else { al_wrap(al_div(al_wrap((off - 36)), 8)) });
        let cap_p = if al_truthy(&(hit)) {
            (
                (op == "l.load") &&
                (
                    (xa_air_sroa_imm_type(head(args)) == "val") &&
                    (
                        selfs.contains_key(xa_air_sroa_vname(nth(1, args))) &&
                        (
                            (!off.is_none()) &&
                            (
                                (off >= 36) &&
                                ((al_mod(al_wrap((off - 36)), 8) == 0) && ((k < ncaps) && (!xa_air_sroa_dst1(ins).is_none())))
                            )
                        )
                    )
                )
            )
        } else {
            None
        };
        if (op == "l.clo.self") {
            xa_air_sroa_env_insts(insts, al_wrap((i + 1)), n, b, selfs, ncaps, cps, vec![nth(0, st), map_put(nth(1, st), xa_air_sroa_key(b, i), true)])
        } else if (!al_truthy(&(hit))) {
            xa_air_sroa_env_insts(insts, al_wrap((i + 1)), n, b, selfs, ncaps, cps, st)
        } else if al_truthy(&(cap_p)) {
            xa_air_sroa_env_insts(insts, al_wrap((i + 1)), n, b, selfs, ncaps, cps, vec![
                map_put(nth(0, st), xa_air_sroa_dst1(ins), vec![sym("var"), nth(k, cps)]),
                map_put(nth(1, st), xa_air_sroa_key(b, i), true)
            ])
        } else {
            None
        }
    }
}

/// Environment rewrite over every block of a lambda (terminators may not use the closure). Returns `(subst dels)` or nil.
pub fn xa_air_sroa_env_blocks(blocks: Val, b: Val, nb: Val, selfs: Val, ncaps: Val, cps: Val, st: Val) -> Val {
    if (st.is_none() || (b >= nb)) {
        st
    } else if ((xa_air_sroa_count_refs(xa_air_term_args(xa_air_blk_term(al_vec_ref(blocks, b))), selfs, HashMap::new())).len() > 0) {
        None
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_sroa_env_blocks(blocks, al_wrap((b + 1)), nb, selfs, ncaps, cps, xa_air_sroa_env_insts(insts, 0, insts.len(), b, selfs, ncaps, cps, st))
    }
}

/// Instructions of one block without the keys of `dels`.
pub fn xa_air_sroa_keep_insts(insts: Val, i: Val, n: Val, b: Val, dels: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_sroa_keep_insts(insts, al_wrap((i + 1)), n, b, dels, (if dels.contains_key(xa_air_sroa_key(b, i)) { acc } else { cons(al_vec_ref(insts, i), acc) }))
    }
}

/// Blocks without the deleted instructions; the entry block gets `pre` prepended to its parameters.
pub fn xa_air_sroa_env_rebuild(blocks: Val, b: Val, nb: Val, dels: Val, pre: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        xa_air_sroa_env_rebuild(blocks, al_wrap((b + 1)), nb, dels, pre, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                (if (b == 0) { xa_append_fast(pre, xa_air_blk_params(blk)) } else { xa_air_blk_params(blk) }),
                xa_air_sroa_keep_insts(insts, 0, insts.len(), b, dels, None),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))
    }
}

/// Fresh parameter specs `(name val nil)` for `n` captured values.
pub fn xa_air_sroa_cap_params(n: Val, k: i64, vt: Val, taken: Val, acc: Val) -> Val {
    if (k >= n) {
        reverse(acc)
    } else {
        let nm = xa_air_opt_licm_fresh("sroa_cap", "", k, vt, taken);
        xa_air_sroa_cap_params(n, al_wrap((k + 1)), vt, map_put(taken, nm, true), cons(vec![nm, "val", None], acc))
    }
}

/// Builds the function `name` taking `pre` (fresh parameter specs) before the parameters of `fn`, over `blocks`.
pub fn xa_air_sroa_mk_like(fn_: Val, name: Val, pre: Val, blocks: Val) -> Val {
    xa_air_opt_rebuild_fn(
        xa_air_mk_fn(
            name,
            xa_append_fast(pre, xa_air_fn_params(fn_)),
            xa_air_fn_rets(fn_),
            xa_air_fn_effects(fn_),
            xa_air_fn_caps(fn_),
            blocks,
            HashMap::new(),
            None,
            HashMap::new(),
            xa_air_fn_attrs(fn_)
        ),
        blocks
    )
}

/// Environment-unpacked copy `name` of lambda `fn` for `ncaps` captures: the captures become leading parameters and every
/// capture load reads them, or nil when the lambda uses its closure any other way.
pub fn xa_air_sroa_env_fn(fn_: Val, ncaps: Val, name: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let selfs = xa_air_sroa_self_scan(blocks, 0, nb, HashMap::new());
    let vt = xa_air_sroa_defnames(blocks, 0, nb, HashMap::new());
    let pre = xa_air_sroa_cap_params(ncaps, 0, vt, HashMap::new(), None);
    let cps = xa_air_sroa_dst_names(reverse(pre), None);
    let st = xa_air_sroa_env_blocks(blocks, 0, nb, selfs, ncaps, cps, vec![HashMap::new(), HashMap::new()]);
    if st.is_none() {
        None
    } else {
        let bs = xa_air_sroa_env_rebuild(blocks, 0, nb, nth(1, st), pre, None);
        xa_air_sroa_mk_like(fn_, name, pre, xa_air_opt_apply_subst_blks(bs, 0, nb, nth(0, st), None))
    }
}

/// `l.clo.self` results of every block.
pub fn xa_air_sroa_self_scan(blocks: Val, b: Val, nb: Val, s: Val) -> Val {
    if (b >= nb) {
        s
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_sroa_self_scan(blocks, al_wrap((b + 1)), nb, xa_air_sroa_self_insts(insts, 0, insts.len(), s))
    }
}

/// Data kinds under which an unpacked lambda or specialized higher-order function is checked as an inline candidate.
pub fn xa_air_sroa_clo_kinds(dk: Val) -> Val {
    map_put(map_put(dk, sym("rt-ok"), true), sym("trap-ok"), true)
}

/// Fresh module-unique name `<base>__sroa_env<k>`.
pub fn xa_air_sroa_clo_name(base: Val, fm: Val, pend: Val, k: i64) -> Val {
    let nm = concat(base, concat("__sroa_env", number_to_string(k)));
    if (fm.contains_key(nm) || pend.contains_key(nm)) {
        xa_air_sroa_clo_name(base, fm, pend, al_wrap((k + 1)))
    } else {
        nm
    }
}

/// Local closure roots of one block: `name -> (target nparams caps)` for each `h.clo.new` of a known lambda.
pub fn xa_air_sroa_clo_insts(insts: Val, i: Val, n: Val, fm: Val, roots: Val) -> Val {
    if (i >= n) {
        roots
    } else {
        let ins = al_vec_ref(insts, i);
        let args = xa_air_inst_args(ins);
        let d0 = xa_air_sroa_dst1(ins);
        let tgt = if ((!d0.is_none()) &&
                (xa_air_inst_op(ins).to_string() == "h.clo.new") &&
                pairp(args) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
            fm.get((nth(1, head(args))).to_string())
        } else {
            None
        };
        let ok = if (!tgt.is_none()) {
            if al_truthy(&(xa_air_sroa_lam_ok_p(tgt))) {
                (
                    (!al_truthy(&(xa_air_v_is_consuming_p(ins)))) &&
                    (!(al_truthy(&(xa_air_v_has_fact_p(xa_air_inst_facts(ins), "unique")))))
                )
            } else {
                None
            }
        } else {
            None
        };
        xa_air_sroa_clo_insts(insts, al_wrap((i + 1)), n, fm, if al_truthy(&(ok)) {
            map_put(roots, d0, vec![xa_air_fn_name(tgt), xa_list_len(xa_air_fn_params(tgt)), tail(args)])
        } else {
            roots
        })
    }
}

/// Local closure roots of a function.
pub fn xa_air_sroa_clo_roots(blocks: Val, b: Val, nb: Val, fm: Val, roots: Val) -> Val {
    if (b >= nb) {
        roots
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_sroa_clo_roots(blocks, al_wrap((b + 1)), nb, fm, xa_air_sroa_clo_insts(insts, 0, insts.len(), fm, roots))
    }
}

/// Aliases each parameter of the components `labs` fed by exactly one closure root. Returns (alias . pmap).
pub fn xa_air_sroa_clo_alias_grps(labs: Val, gm: Val, inc: Val, alias: Val, roots: Val, cand: Val, pmap: Val) -> Val {
    if labs.is_none() {
        cons(alias, pmap)
    } else {
        let ps = gm.get(head(labs));
        let fe = xa_air_sroa_gf(ps, inc, alias, roots, cand, cons(HashMap::new(), None));
        let fs = map_keys(head(fe));
        if (pairp(fs) && tail(fs).is_none() && (!al_truthy(&(tail(fe))))) {
            xa_air_sroa_clo_alias_grps(tail(labs), gm, inc, xa_air_sroa_clo_alias_ps(ps, head(fs), alias), roots, cand, xa_air_sroa_clo_pmap(ps, cand, pmap))
        } else {
            xa_air_sroa_clo_alias_grps(tail(labs), gm, inc, alias, roots, cand, pmap)
        }
    }
}

/// Maps every name of `ps` to root `rn`.
pub fn xa_air_sroa_clo_alias_ps(ps: Val, rn: Val, alias: Val) -> Val {
    if ps.is_none() {
        alias
    } else {
        xa_air_sroa_clo_alias_ps(tail(ps), rn, map_put(alias, head(ps), rn))
    }
}

/// Records the `(block . index)` of every parameter of `ps`.
pub fn xa_air_sroa_clo_pmap(ps: Val, cand: Val, pmap: Val) -> Val {
    if ps.is_none() {
        pmap
    } else {
        xa_air_sroa_clo_pmap(tail(ps), cand, map_put(pmap, head(ps), cand.get(head(ps))))
    }
}

/// Aliases of the closure roots through block parameters every edge feeds with one closure (greatest fixed point, so a
/// closure carried unchanged around a loop stays known). Returns (alias . pmap).
pub fn xa_air_sroa_clo_alias(blocks: Val, nb: Val, badt: Val, roots: Val) -> Val {
    let alias = xa_air_sroa_seed_alias(map_keys(roots), HashMap::new());
    let inc = xa_air_sroa_inc_src(blocks, 0, nb, HashMap::new());
    let cand0 = xa_air_sroa_gc_blocks(blocks, 0, nb, inc, badt, alias, HashMap::new());
    let names = map_keys(cand0);
    let n = al_wrap((xa_list_len(names) + 1));
    if names.is_none() {
        cons(alias, HashMap::new())
    } else {
        let cand = xa_air_sroa_gc_fix(names, inc, alias, roots, cand0, None, n);
        let pairs = xa_air_sroa_gc_pairs(names, inc, cand, None);
        let gm = xa_air_sroa_lab_groups(names, xa_air_sroa_lab_fix(pairs, xa_air_sroa_lab_init(names, 0, HashMap::new()), n), cand, HashMap::new());
        xa_air_sroa_clo_alias_grps(map_keys(gm), gm, inc, alias, roots, cand, HashMap::new())
    }
}

/// Site of a closure use at operand `pos` of instruction `ins`, or nil when it escapes: 'fc (`rt_b_funcall`), 'clo
/// (`call.clo`) with the target's arity, or `(hof . name)` (the closure passed to a known function).
pub fn xa_air_sroa_clo_site(ins: Val, pos: Val, info: Val, fm: Val, fname: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    let dsts = xa_air_inst_dsts(ins);
    let one = (pairp(dsts) && (tail(dsts).is_none() && (xa_air_v_dst_type(head(dsts)).to_string() == "val")));
    let aok = xa_air_sroa_clo_attrs_ok(xa_air_inst_attrs(ins));
    let n = xa_list_len(args);
    if (!(al_truthy(&(one)) && al_truthy(&(aok)))) {
        None
    } else if ((op == "call.rt") &&
        (pos == 1) &&
        (xa_air_v_callee_name(args) == "rt_b_funcall") &&
        (al_wrap((n - 2)) == nth(1, info))) {
        sym("fc")
    } else if ((op == "call.clo") && (pos == 0) && (al_wrap((n - 1)) == nth(1, info))) {
        sym("clo")
    } else if ((op == "call") &&
        (pos >= 1) &&
        xa_air_inst_attrs(ins).is_none() &&
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
        fm.contains_key(xa_air_v_callee_name(args)) &&
        (!(xa_air_v_callee_name(args) == fname))) {
        vec![sym("hof"), xa_air_v_callee_name(args), pos]
    } else {
        None
    }
}

/// Classifies the closure uses of one block's instructions. Returns `(bad sites)`, sites mapping a root to `(key . site)`.
pub fn xa_air_sroa_clo_cls_insts(insts: Val, i: Val, n: Val, b: Val, cctx: Val, st: Val) -> Val {
    if (i >= n) {
        st
    } else {
        let ins = al_vec_ref(insts, i);
        let good = nth(0, cctx);
        let hits = xa_air_sroa_alias_args(xa_air_inst_args(ins), 0, nth(4, cctx), good, None);
        let rn = (if (pairp(hits) && tail(hits).is_none()) { tail(head(hits)) } else { None });
        let s = if rn.is_none() {
            None
        } else {
            xa_air_sroa_clo_site(ins, head(head(hits)), good.get(rn), nth(2, cctx), nth(3, cctx))
        };
        xa_air_sroa_clo_cls_insts(insts, al_wrap((i + 1)), n, b, cctx, (if hits.is_none() { st } else { (if s.is_none() { vec![xa_air_sroa_mark_bad(hits, nth(0, st)), nth(1, st)] } else { vec![
            nth(0, st),
            map_put(nth(1, st), rn, cons(cons(xa_air_sroa_key(b, i), s), (nth(1, st)).get(rn)))
        ] }) }))
    }
}

/// Classifies a terminator: a `tailcall.clo` of a closure with matching arity is a 'tail site (keyed -1-b); other
/// operands escape unless they are edges into a parameter aliasing the same closure.
pub fn xa_air_sroa_clo_cls_term(term: Val, b: Val, cctx: Val, st: Val) -> Val {
    let args = xa_air_term_args(term);
    let good = nth(0, cctx);
    let hits = xa_air_sroa_alias_args(args, 0, nth(4, cctx), good, None);
    let rn = if (pairp(hits) && tail(hits).is_none() && (head(head(hits)) == 0)) {
        tail(head(hits))
    } else {
        None
    };
    if ((!rn.is_none()) &&
        (xa_air_term_op(term).to_string() == "tailcall.clo") &&
        al_truthy(&(xa_air_sroa_clo_attrs_ok(xa_air_term_attrs(term)))) &&
        (al_wrap((xa_list_len(args) - 1)) == nth(1, good.get(rn)))) {
        vec![
            nth(0, st),
            map_put(nth(1, st), rn, cons(cons(al_wrap((-1 - b)), sym("tail")), (nth(1, st)).get(rn)))
        ]
    } else {
        vec![xa_air_sroa_classify_term(args, nth(4, cctx), good, nth(0, st)), nth(1, st)]
    }
}

/// Classifies the closure uses of every block. Returns `(bad sites)`.
pub fn xa_air_sroa_clo_cls(blocks: Val, b: Val, nb: Val, cctx: Val, st: Val) -> Val {
    if (b >= nb) {
        st
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let s1 = xa_air_sroa_clo_cls_insts(insts, 0, insts.len(), b, cctx, st);
        xa_air_sroa_clo_cls(blocks, al_wrap((b + 1)), nb, cctx, xa_air_sroa_clo_cls_term(xa_air_blk_term(blk), b, cctx, s1))
    }
}

/// Closure analysis of a function: `(roots alias pmap bad sites)` for the closure roots `roots`.
pub fn xa_air_sroa_clo_analyze(fn_: Val, roots: Val, fm: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let cfg = xa_air_sroa_cfg_loop(blocks, 0, nb, HashMap::new(), HashMap::new());
    let ap = xa_air_sroa_clo_alias(blocks, nb, tail(cfg), roots);
    let ectx = vec![
        None,
        head(ap),
        blocks,
        xa_air_sroa_blkidx(blocks, 0, nb, HashMap::new()),
        tail(ap),
        None,
        HashMap::new(),
        HashMap::new(),
        HashMap::new()
    ];
    let cl = xa_air_sroa_clo_cls(blocks, 0, nb, vec![roots, head(ap), fm, xa_air_fn_name(fn_), ectx], vec![HashMap::new(), HashMap::new()]);
    vec![roots, head(ap), tail(ap), nth(0, cl), nth(1, cl)]
}

/// First closure root of `rns` free of escapes with at least one site, or nil.
pub fn xa_air_sroa_clo_pick(rns: Val, an: Val) -> Val {
    if rns.is_none() {
        None
    } else if ((!((nth(3, an)).contains_key(head(rns)))) && pairp((nth(4, an)).get(head(rns)))) {
        head(rns)
    } else {
        xa_air_sroa_clo_pick(tail(rns), an)
    }
}

/// First higher-order site `(key . (hof . name))` among `sites`, or nil.
pub fn xa_air_sroa_clo_hof_site(sites: Val) -> Val {
    if sites.is_none() {
        None
    } else if pairp(tail(head(sites))) {
        head(sites)
    } else {
        xa_air_sroa_clo_hof_site(tail(sites))
    }
}

/// Instruction at key `key` of a block vector.
pub fn xa_air_sroa_inst_at(blocks: Val, key: Val) -> Val {
    al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, al_wrap(al_div(key, 1048576)))), al_mod(key, 1048576))
}

/// List `xs` without its element at index `k`.
pub fn xa_air_sroa_drop_nth(xs: Val, k: i64, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (k == 0) {
        xa_append_fast(reverse(acc), tail(xs))
    } else {
        xa_air_sroa_drop_nth(tail(xs), al_wrap((k - 1)), cons(head(xs), acc))
    }
}

/// Variable operands of parameter specs.
pub fn xa_air_sroa_param_vars(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_air_sroa_param_vars(tail(ps), cons(vec![sym("var"), nth(0, head(ps))], acc))
    }
}

/// Direct call of a devirtualized closure site: `(call (sym tgt) caps... rest...)` with the site's results and facts.
pub fn xa_air_sroa_clo_call(ins: Val, tgt: Val, caps: Val, rest: Val) -> Val {
    xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        "call",
        cons(vec![sym("imm-sym"), tgt], xa_append_fast(caps, rest)),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        None
    )
}

/// Instruction replacements of the direct sites `sites` (key -> inst) for target `tgt` and captured operands `caps`.
pub fn xa_air_sroa_clo_reps(sites: Val, blocks: Val, tgt: Val, caps: Val, reps: Val) -> Val {
    if sites.is_none() {
        reps
    } else {
        let k = head(head(sites));
        let s = tail(head(sites));
        let ins = (if (k < 0) { None } else { xa_air_sroa_inst_at(blocks, k) });
        let args = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
        xa_air_sroa_clo_reps(tail(sites), blocks, tgt, caps, (if al_eq(s, sym("fc")) { map_put(reps, k, xa_air_sroa_clo_call(ins, tgt, caps, tail(tail(args)))) } else { (if al_eq(s, sym("clo")) { map_put(reps, k, xa_air_sroa_clo_call(ins, tgt, caps, tail(args))) } else { reps }) }))
    }
}

/// Terminator replacements of the tail sites (block -> (extra-inst . term)): a direct `tailcall` when `spec`, else a
/// direct call returning its result. Returns (treps . taken).
pub fn xa_air_sroa_clo_treps(sites: Val, blocks: Val, tgt: Val, caps: Val, spec: Val, vt: Val, taken: Val, treps: Val) -> Val {
    if sites.is_none() {
        cons(treps, taken)
    } else {
        let k = head(head(sites));
        let b = al_wrap((-1 - k));
        let term = (if (k < 0) { xa_air_blk_term(al_vec_ref(blocks, b)) } else { None });
        let rest = (if term.is_none() { None } else { tail(xa_air_term_args(term)) });
        let cargs = cons(vec![sym("imm-sym"), tgt], xa_append_fast(caps, rest));
        let nm = if (term.is_none() || al_truthy(&(spec))) {
            None
        } else {
            xa_air_opt_licm_fresh("sroa_ct", "", b, vt, taken)
        };
        xa_air_sroa_clo_treps(tail(sites), blocks, tgt, caps, spec, vt, (if nm.is_none() { taken } else { map_put(taken, nm, true) }), (if term.is_none() { treps } else { (if al_truthy(&(spec)) { map_put(treps, b, cons(None, xa_air_mk_term("tailcall", cargs, xa_air_term_src(term), None))) } else { map_put(treps, b, cons(
            xa_air_mk_inst(vec![vec![nm, "val"]], "call", cargs, None, xa_air_term_src(term), None),
            xa_air_mk_term("ret", vec![vec![sym("var"), nm]], xa_air_term_src(term), None)
        )) }) }))
    }
}

/// Dropped alias parameters of closure root `rn`: block name -> indices.
pub fn xa_air_sroa_clo_drop(ps: Val, alias: Val, pmap: Val, rn: Val, drop: Val) -> Val {
    if ps.is_none() {
        drop
    } else {
        let pj = pmap.get(head(ps));
        xa_air_sroa_clo_drop(tail(ps), alias, pmap, rn, if (alias.get(head(ps)) == rn) {
            map_put(drop, head(pj), cons(tail(pj), drop.get(head(pj))))
        } else {
            drop
        })
    }
}

/// Instructions of one block under the replacements `reps`, reversed onto `acc`.
pub fn xa_air_sroa_clo_rw_insts(insts: Val, i: Val, n: Val, b: Val, reps: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let r = reps.get(xa_air_sroa_key(b, i));
        xa_air_sroa_clo_rw_insts(insts, al_wrap((i + 1)), n, b, reps, cons((if r.is_none() { al_vec_ref(insts, i) } else { r }), acc))
    }
}

/// Rewrites every block for closure devirtualization: replaced instructions and terminators, alias parameters and
/// their edge arguments dropped.
pub fn xa_air_sroa_clo_rw(blocks: Val, b: Val, nb: Val, reps: Val, treps: Val, drop: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let bname = xa_air_blk_name(blk);
        let insts = xa_air_blk_insts(blk);
        let tr = treps.get(b);
        let tbl = vec![HashMap::new(), HashMap::new(), HashMap::new(), drop, HashMap::new(), None];
        let ri = xa_air_sroa_clo_rw_insts(insts, 0, insts.len(), b, reps, None);
        let t0 = xa_air_blk_term(blk);
        let term = if tr.is_none() {
            xa_air_mk_term(
                xa_air_term_op(t0),
                xa_air_sroa_subst_ops(xa_air_term_args(t0), tbl, None),
                xa_air_term_src(t0),
                xa_air_term_attrs(t0)
            )
        } else {
            tail(tr)
        };
        xa_air_sroa_clo_rw(blocks, al_wrap((b + 1)), nb, reps, treps, drop, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                bname,
                xa_air_sroa_rw_params(xa_air_blk_params(blk), 0, drop.get(bname), None, tbl, None),
                xa_air_list_to_vec(reverse((if ((!tr.is_none()) && (!head(tr).is_none())) { cons(head(tr), ri) } else { ri }))),
                term,
                xa_air_blk_attrs(blk)
            ),
            acc
        ))
    }
}

/// Devirtualized blocks of closure root `rn` under analysis `an`: every site calls `tgt` with `caps` directly (tail sites
/// as a direct tailcall when `spec`), alias parameters dropped, plus the extra dropped parameters `drop0`.
pub fn xa_air_sroa_clo_apply(blocks: Val, an: Val, rn: Val, tgt: Val, caps: Val, spec: Val, drop0: Val) -> Val {
    let sites = (nth(4, an)).get(rn);
    let nb = blocks.len();
    let tr = xa_air_sroa_clo_treps(sites, blocks, tgt, caps, spec, xa_air_sroa_defnames(blocks, 0, nb, HashMap::new()), HashMap::new(), HashMap::new());
    xa_air_sroa_clo_rw(blocks, 0, nb, xa_air_sroa_clo_reps(sites, blocks, tgt, caps, HashMap::new()), head(tr), xa_air_sroa_clo_drop(map_keys(nth(2, an)), nth(1, an), nth(2, an), rn, drop0), None)
}

/// True when no block of `blocks` ends in a direct or unknown tail call.
pub fn xa_air_sroa_no_tail_p(blocks: Val, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        true
    } else if al_truthy(&({
        let op = (xa_air_term_op(xa_air_blk_term(al_vec_ref(blocks, b)))).to_string();
        ((op == "tailcall") || ((op == "tailcall.u") || (op == "tailcall.clo")))
    })) {
        None
    } else {
        xa_air_sroa_no_tail_p(blocks, al_wrap((b + 1)), nb)
    }
}

/// True when a site list holds a tail site.
pub fn xa_air_sroa_has_tail_p(sites: Val) -> Val {
    if sites.is_none() {
        None
    } else if al_eq(tail(head(sites)), sym("tail")) {
        true
    } else {
        xa_air_sroa_has_tail_p(tail(sites))
    }
}

/// Specialization `name` of higher-order function `h` for a closure passed as its parameter `idx`: the parameter becomes
/// leading capture parameters and every call of it a direct call of `tgt`. Nil when `h` uses the closure otherwise.
pub fn xa_air_sroa_hof_spec(h: Val, idx: Val, tgt: Val, nparams: Val, ncaps: Val, name: Val, fm: Val) -> Val {
    let blocks = xa_air_fn_blocks(h);
    let nb = blocks.len();
    let e = blocks[0];
    let p = nth(idx, xa_air_blk_params(e));
    let v = (if p.is_none() { None } else { xa_air_v_param_name(p) });
    let roots = if v.is_none() {
        HashMap::new()
    } else {
        map_put(HashMap::new(), v, vec![tgt, nparams, None])
    };
    let an = if (v.is_none() || (!al_truthy(&(xa_air_sroa_lam_ok_p(h))))) {
        None
    } else {
        xa_air_sroa_clo_analyze(h, roots, fm)
    };
    let sites = (if an.is_none() { None } else { (nth(4, an)).get(v) });
    if (an.is_none() ||
        (nth(3, an)).contains_key(v) ||
        sites.is_none() ||
        (!xa_air_sroa_clo_hof_site(sites).is_none())) {
        None
    } else {
        let pre = xa_air_sroa_cap_params(ncaps, 0, xa_air_sroa_defnames(blocks, 0, nb, HashMap::new()), HashMap::new(), None);
        let bs = xa_air_sroa_clo_apply(blocks, an, v, tgt, xa_air_sroa_param_vars(pre, None), true, map_put(HashMap::new(), xa_air_blk_name(e), vec![idx]));
        let bs2 = xa_air_sroa_env_rebuild(bs, 0, nb, HashMap::new(), pre, None);
        xa_air_opt_rebuild_fn(
            xa_air_mk_fn(
                name,
                xa_append_fast(pre, xa_air_sroa_drop_nth(xa_air_fn_params(h), idx, None)),
                xa_air_fn_rets(h),
                xa_air_fn_effects(h),
                xa_air_fn_caps(h),
                bs2,
                HashMap::new(),
                None,
                HashMap::new(),
                xa_air_fn_attrs(h)
            ),
            bs2
        )
    }
}

/// True when an operand list names one of the functions of `pend` by symbol.
pub fn xa_air_sroa_names_pend_p(ops: Val, pend: Val) -> Val {
    if ops.is_none() {
        None
    } else if (al_eq(xa_air_v_op_tag(head(ops)), sym("imm-sym")) &&
        pend.contains_key((nth(1, head(ops))).to_string())) {
        true
    } else {
        xa_air_sroa_names_pend_p(tail(ops), pend)
    }
}

/// True when some instruction of `insts` names a function of `pend`.
pub fn xa_air_sroa_insts_pend_p(insts: Val, i: i64, n: i64, pend: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&(xa_air_sroa_names_pend_p(xa_air_inst_args(al_vec_ref(insts, i)), pend))) {
        true
    } else {
        xa_air_sroa_insts_pend_p(insts, al_wrap((i + 1)), n, pend)
    }
}

/// True when some block still refers to a function of `pend` (an unpacked lambda the inliner did not splice).
pub fn xa_air_sroa_refs_pend_p(blocks: Val, b: i64, nb: i64, pend: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        al_or(
            xa_air_sroa_insts_pend_p(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), pend),
            || al_or(
                xa_air_sroa_names_pend_p(xa_air_term_args(xa_air_blk_term(blk)), pend),
                || xa_air_sroa_refs_pend_p(blocks, al_wrap((b + 1)), nb, pend)
            )
        )
    }
}

/// Instructions of one block without the unused `h.clo.new` of the devirtualized closures `names`.
pub fn xa_air_sroa_dead_clo_insts(insts: Val, i: i64, n: i64, names: Val, uses: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(insts, i);
        let d0 = xa_air_sroa_dst1(ins);
        let dead = (
            (!d0.is_none()) &&
            (
                names.contains_key(d0) &&
                ((xa_air_inst_op(ins).to_string() == "h.clo.new") && (!uses.contains_key(d0)))
            )
        );
        xa_air_sroa_dead_clo_insts(insts, al_wrap((i + 1)), n, names, uses, (if al_truthy(&(dead)) { acc } else { cons(ins, acc) }))
    }
}

/// Blocks without the unused allocations of the devirtualized closures.
pub fn xa_air_sroa_dead_clo_blks(blocks: Val, b: i64, nb: i64, names: Val, uses: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        xa_air_sroa_dead_clo_blks(blocks, al_wrap((b + 1)), nb, names, uses, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_sroa_dead_clo_insts(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), names, uses, None),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))
    }
}

/// Devirtualizes the higher-order site `site` of closure `rn` (unpacked lambda `ename`): the callee is specialized for
/// the closure and inlined. Returns the new function, or nil when specialization or inlining fails.
pub fn xa_air_sroa_clo_hof(fn_: Val, an: Val, rn: Val, site: Val, ename: Val, fm: Val, dk: Val, pend: Val) -> Val {
    let info = (nth(0, an)).get(rn);
    let hname = nth(1, tail(site));
    let pos = nth(2, tail(site));
    let sname = xa_air_sroa_clo_name(hname, fm, pend, 0);
    let hc = xa_air_sroa_hof_spec(fm.get(hname), al_wrap((pos - 1)), ename, nth(1, info), xa_list_len(nth(2, info)), sname, fm);
    if (hc.is_none() ||
        (!(al_truthy(&(xa_air_opt_h_inline_callee_ok_p(hc, xa_air_sroa_clo_kinds(dk))))))) {
        None
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let ins = xa_air_sroa_inst_at(blocks, head(site));
        let call = xa_air_sroa_clo_call(ins, sname, nth(2, info), xa_air_sroa_drop_nth(tail(xa_air_inst_args(ins)), al_wrap((pos - 1)), None));
        let bs = xa_air_sroa_clo_rw(blocks, 0, blocks.len(), map_put(HashMap::new(), head(site), call), HashMap::new(), HashMap::new(), None);
        let fn2 = xa_air_opt_h_inline_fn(
            xa_air_opt_rebuild_fn(fn_, bs),
            map_put(HashMap::new(), sname, hc),
            HashMap::new()
        );
        let b2 = xa_air_fn_blocks(fn2);
        if al_truthy(&(xa_air_sroa_refs_pend_p(b2, 0, b2.len(), map_put(HashMap::new(), sname, true)))) {
            None
        } else {
            fn2
        }
    }
}

/// One devirtualization step for closure `rn`: its unpacked lambda `ef` replaces either one higher-order site
/// (specialized and inlined) or every direct site. Returns the new function, or nil when the step is not possible.
pub fn xa_air_sroa_clo_step(fn_: Val, an: Val, rn: Val, ef: Val, fm: Val, dk: Val, pend: Val) -> Val {
    let sites = (nth(4, an)).get(rn);
    let hs = xa_air_sroa_clo_hof_site(sites);
    let ename = xa_air_fn_name(ef);
    let eb = xa_air_fn_blocks(ef);
    if (!(al_truthy(&(xa_air_opt_h_inline_callee_ok_p(ef, xa_air_sroa_clo_kinds(dk)))))) {
        None
    } else if (al_truthy(&(xa_air_sroa_has_tail_p(sites))) &&
        (!(al_truthy(&(xa_air_sroa_no_tail_p(eb, 0, eb.len())))))) {
        None
    } else if (!hs.is_none()) {
        xa_air_sroa_clo_hof(fn_, an, rn, hs, ename, fm, dk, pend)
    } else {
        xa_air_opt_rebuild_fn(
            fn_,
            xa_air_sroa_clo_apply(xa_air_fn_blocks(fn_), an, rn, ename, nth(2, (nth(0, an)).get(rn)), None, HashMap::new())
        )
    }
}

/// Devirtualizes the local closures of `fn` one step at a time (bounded by `fuel`; closures in `skip` failed). Returns
/// `(fn pend names)`: the unpacked lambdas still to inline and the devirtualized closure names.
pub fn xa_air_sroa_clo_iter(fn_: Val, fm: Val, dk: Val, pend: Val, names: Val, skip: Val, fuel: i64) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let roots = xa_air_sroa_del_all(map_keys(skip), xa_air_sroa_clo_roots(blocks, 0, blocks.len(), fm, HashMap::new()));
    let an = (if (roots.len() == 0) { None } else { xa_air_sroa_clo_analyze(fn_, roots, fm) });
    let rn = (if an.is_none() { None } else { xa_air_sroa_clo_pick(map_keys(roots), an) });
    if (rn.is_none() || (fuel <= 0)) {
        vec![fn_, pend, names]
    } else {
        let info = roots.get(rn);
        let ename = xa_air_sroa_clo_name(nth(0, info), fm, pend, 0);
        let ef = xa_air_sroa_env_fn(fm.get(nth(0, info)), xa_list_len(nth(2, info)), ename);
        let fn2 = (if ef.is_none() { None } else { xa_air_sroa_clo_step(fn_, an, rn, ef, fm, dk, pend) });
        if fn2.is_none() {
            xa_air_sroa_clo_iter(fn_, fm, dk, pend, names, map_put(skip, rn, true), al_wrap((fuel - 1)))
        } else {
            xa_air_sroa_clo_iter(fn2, fm, dk, map_put(pend, ename, ef), map_put(names, rn, true), skip, al_wrap((fuel - 1)))
        }
    }
}

/// Devirtualizes the escape-free local closures of one `-O2` (`loop-opt`) function: every unpacked lambda is inlined and
/// the dead closure allocations dropped, or `fn` is returned unchanged when any unpacked call would remain.
pub fn xa_air_sroa_clo_fn(fn_: Val, fm: Val, dk: Val) -> Val {
    if (!(al_truthy(&(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn_), "loop-opt"))))) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let roots = xa_air_sroa_clo_roots(blocks, 0, blocks.len(), fm, HashMap::new());
        if (roots.len() == 0) {
            fn_
        } else {
            let r = xa_air_sroa_clo_iter(fn_, fm, dk, HashMap::new(), HashMap::new(), HashMap::new(), 8);
            if ((nth(1, r)).len() == 0) {
                fn_
            } else {
                let fn2 = xa_air_opt_h_inline_fn(nth(0, r), nth(1, r), HashMap::new());
                let b2 = xa_air_fn_blocks(fn2);
                let nb = b2.len();
                if al_truthy(&(xa_air_sroa_refs_pend_p(b2, 0, nb, nth(1, r)))) {
                    fn_
                } else {
                    xa_air_opt_rebuild_fn(
                        fn2,
                        xa_air_sroa_dead_clo_blks(b2, 0, nb, nth(2, r), xa_air_opt_count_uses_blks(b2, 0, nb, HashMap::new()), None)
                    )
                }
            }
        }
    }
}

/// Applies `xa-air-sroa-clo-fn` across `fs`, preserving the list identity `orig` when nothing changes.
pub fn xa_air_sroa_clo_fns_loop(fs: Val, orig: Val, fm: Val, dk: Val, acc: Val, chg: Val) -> Val {
    if fs.is_none() {
        if al_truthy(&(chg)) {
            reverse(acc)
        } else {
            orig
        }
    } else {
        let nf = xa_air_sroa_clo_fn(head(fs), fm, dk);
        xa_air_sroa_clo_fns_loop(tail(fs), orig, fm, dk, cons(nf, acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(nf, head(fs)))) }))
    }
}

/// Module entry of closure devirtualization, run before the AIR-H inliner: escape-free local closures of `-O2` functions
/// become direct inlined calls of their lambdas (captures passed as values), and their allocations disappear.
pub fn xa_air_sroa_clo_fns(fns: Val, dk: Val) -> Val {
    xa_air_opt_par_sroa_clo_fns(fns, dk)
}

/// Repeats SROA rounds (bounded by `fuel`) so a record that only escaped into another record's fields (`Point` inside
/// `Rect`) is replaced once its container is gone. Guard tails become extensible once this invocation versions a
/// function that had none, so no other pass can have retargeted their failure edges.
pub fn xa_air_sroa_fn_loop(fn_: Val, fuel: i64, tails_ok: Val) -> Val {
    if (fuel <= 0) {
        fn_
    } else {
        let r = xa_air_sroa_round(fn_, tails_ok);
        if al_eq(r, fn_) {
            fn_
        } else {
            xa_air_sroa_fn_loop(r, al_wrap((fuel - 1)), if al_truthy(&(tails_ok)) {
                tails_ok
            } else {
                (if (!al_truthy(&(xa_air_sroa_has_vg_p(fn_)))) { xa_air_sroa_has_vg_p(r) } else { None })
            })
        }
    }
}

/// True when some block of `fn` is a loop-version guard block (`sroa_vg*`).
pub fn xa_air_sroa_has_vg_p(fn_: Val) -> Val {
    let bi = xa_air_sroa_blkidx(xa_air_fn_blocks(fn_), 0, xa_air_fn_blocks(fn_).len(), HashMap::new());
    xa_air_sroa_vg_name_in_p(map_keys(bi))
}

/// True when some name of `ns` starts with `sroa_vg`.
pub fn xa_air_sroa_vg_name_in_p(ns: Val) -> Val {
    if ns.is_none() {
        None
    } else if ((head(ns).len() > 7) &&
        ((&head(ns)[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "sroa_vg")) {
        true
    } else {
        xa_air_sroa_vg_name_in_p(tail(ns))
    }
}

/// Public per-function entry without module data kinds: scalar-replaces non-escaping fresh records of `-O2`
/// (`loop-opt`) functions and forwards their `f64` boxes (`xa-air-opt-sroa-fn-dk`), returning other functions unchanged.
pub fn xa_air_opt_sroa_fn(fn_: Val) -> Val {
    xa_air_opt_sroa_fn_dk(fn_, None)
}

/// Data-kind table for a multi-block inline candidate. An `-O2` (`loop-opt`) user callee is marked `rt-ok`, admitting
/// the boxing and checked-read slow paths of its inlined struct reads (`xa-air-opt-sroa-inl-rt-p`). It is also marked
/// `trap-ok`, so the AIR-H inliner clones its `trap` exits as the x86-64 M4b inliner does, when those exits are all
/// `cold` (typed-parameter unboxing), the callee returns a record it allocates (a constructor or wrapper whose record
/// SROA can then replace in the caller), or it is tiny (at most 40 instructions: a guarded struct consumer such as a
/// point sum). Larger callees with error exits stay out of line, so hot callers keep their inline budget. Generated
/// struct accessors and updaters (`__xa_sv` first parameter) keep their out-of-line cold error path, and runtime
/// routines (no `loop-opt`) keep the stricter rule.
pub fn xa_air_opt_sroa_inl_kinds(fn_: Val, data_kinds: Val) -> Val {
    let p0 = head(xa_air_fn_params(fn_));
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if ((!(al_truthy(&(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn_), "loop-opt"))))) ||
        (pairp(p0) && (xa_air_v_param_name(p0).to_string() == "__xa_sv"))) {
        data_kinds
    } else if (al_truthy(&(xa_air_sroa_traps_cold_p(blocks, 0, nb))) ||
        al_truthy(&(xa_air_sroa_returns_fresh_p(blocks, 0, nb))) ||
        (xa_air_sroa_n_insts(blocks, 0, nb, 0) <= 40)) {
        map_put(map_put(data_kinds, sym("rt-ok"), true), sym("trap-ok"), true)
    } else {
        map_put(data_kinds, sym("rt-ok"), true)
    }
}

/// Total instruction count of a block vector.
pub fn xa_air_sroa_n_insts(blocks: Val, b: Val, nb: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        xa_air_sroa_n_insts(blocks, al_wrap((b + 1)), nb, al_wrap((acc + (xa_air_blk_insts(al_vec_ref(blocks, b))).len())))
    }
}

/// True when every block ending in `trap` is marked `cold`.
pub fn xa_air_sroa_traps_cold_p(blocks: Val, b: Val, nb: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        if ((!term.is_none()) &&
            (xa_air_term_op(term).to_string() == "trap") &&
            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")))))) {
            None
        } else {
            xa_air_sroa_traps_cold_p(blocks, al_wrap((b + 1)), nb)
        }
    }
}

/// True when some block returns a record it allocates itself (`l.tag`, `h.vec.new` or `h.cons` result).
pub fn xa_air_sroa_returns_fresh_p(blocks: Val, b: Val, nb: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let v = if ((!term.is_none()) && (xa_air_term_op(term).to_string() == "ret")) {
            xa_air_sroa_vname(head(xa_air_term_args(term)))
        } else {
            None
        };
        let insts = xa_air_blk_insts(blk);
        if ((!v.is_none()) && al_truthy(&(xa_air_sroa_defined_fresh_p(insts, 0, insts.len(), v)))) {
            true
        } else {
            xa_air_sroa_returns_fresh_p(blocks, al_wrap((b + 1)), nb)
        }
    }
}

/// True when `insts` define `v` by a fresh-record instruction.
pub fn xa_air_sroa_defined_fresh_p(insts: Val, i: Val, n: Val, v: Val) -> Val {
    if (i >= n) {
        None
    } else if (xa_air_sroa_dst1(al_vec_ref(insts, i)) == v) {
        let op = (xa_air_inst_op(al_vec_ref(insts, i))).to_string();
        ((op == "l.tag") || ((op == "h.vec.new") || (op == "h.cons")))
    } else {
        xa_air_sroa_defined_fresh_p(insts, al_wrap((i + 1)), n, v)
    }
}

/// Runtime routines an AIR-H inline candidate may call: the leaf FFI whitelist, plus, for an `-O2` callee (`rt-ok`),
/// the scalar boxing/unboxing and checked-read slow paths of typed struct constructors and accessors.
pub fn xa_air_opt_sroa_inl_rt_p(rt_name: Val, data_kinds: Val) -> Val {
    al_or(
        xa_air_opt_h_inline_leaf_rt_p(rt_name),
        || if (!data_kinds.get(sym("rt-ok")).is_none()) {
            al_or(
                xa_word_rt_bitop_p(rt_name),
                || al_or(
                    xa_word_rt_fix_p(rt_name),
                    || al_or(
                        xa_word_u64_rt_p(rt_name),
                        || (
                            (rt_name == "rt_val_to_raw_i64") ||
                            (
                                (rt_name == "rt_i64_to_val") ||
                                (
                                    (rt_name == "rt_b_vec_ref") ||
                                    (
                                        (rt_name == "rt_b_f64") ||
                                        (
                                            (rt_name == "rt_b_f64_i64") ||
                                            (
                                                (rt_name == "rt_f64_from_i64_u") ||
                                                (
                                                    (rt_name == "rt_b_f64_add") ||
                                                    (
                                                        (rt_name == "rt_b_f64_sub") ||
                                                        (
                                                            (rt_name == "rt_b_f64_mul") ||
                                                            (
                                                                (rt_name == "rt_b_f64_div") ||
                                                                (
                                                                    (rt_name == "rt_b_f64_lt") ||
                                                                    (
                                                                        (rt_name == "rt_b_f64_gt") ||
                                                                        (
                                                                            (rt_name == "rt_b_f64_eq") ||
                                                                            (
                                                                                (rt_name == "rt_b_f64_sqrt") ||
                                                                                (
                                                                                    (rt_name == "rt_b_f64_floor") ||
                                                                                    (
                                                                                        (rt_name == "rt_b_f64_ceil") ||
                                                                                        (
                                                                                            (rt_name == "rt_b_f64_trunc") ||
                                                                                            (
                                                                                                (rt_name == "rt_b_f64_to_int") ||
                                                                                                (
                                                                                                    (rt_name == "rt_b_f64_to_bits") ||
                                                                                                    (
                                                                                                        (rt_name == "rt_b_bits_to_f64") ||
                                                                                                        (
                                                                                                            (rt_name == "rt_b_f64_vec_ref") ||
                                                                                                            (
                                                                                                                (rt_name == "rt_b_f32_vec_ref") ||
                                                                                                                (
                                                                                                                    (rt_name == "rt_b_i64_vec_ref") ||
                                                                                                                    (
                                                                                                                        (rt_name == "rt_b_i32_vec_ref") ||
                                                                                                                        (
                                                                                                                            (rt_name == "rt_b_u8_vec_ref") ||
                                                                                                                            (
                                                                                                                                (rt_name == "rt_fbip_i64_vec_set") ||
                                                                                                                                (
                                                                                                                                    (rt_name == "rt_fbip_f64_vec_set") ||
                                                                                                                                    (
                                                                                                                                        (rt_name == "rt_fbip_i32_vec_set") ||
                                                                                                                                        ((rt_name == "rt_fbip_f32_vec_set") || (rt_name == "rt_fbip_u8_vec_set"))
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
                                    )
                                )
                            )
                        )
                    )
                )
            )
        } else {
            None
        }
    )
}

/// Per-function `-O2` entry with the module data kinds `dk` (or nil): SROA rounds, then f64 box forwarding, on
/// `loop-opt` functions; other functions (the runtime, `-O1` code) are returned unchanged.
pub fn xa_air_opt_sroa_fn_dk(fn_: Val, dk: Val) -> Val {
    if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn_), "loop-opt"))) {
        xa_air_sroa_bx_fn(xa_air_sroa_fn_loop(fn_, 6, None), dk)
    } else {
        fn_
    }
}

/// Optimizes an isolated function (after `-O2` SROA and f64 box forwarding with the module data kinds `dk`, the
/// H-to-L data-kind table its caller lowers with). A `loop-opt` function whose cleaned-up CFG then threads a constant
/// tag dispatch (`xa-air-sroa-tt-clean`) runs SROA, box forwarding and the AIR-H pipeline once more on the result.
pub fn xa_air_opt_h_fn_dk(fn_: Val, dk: Val) -> Val {
    xa_air_opt_h_fn_dk_lit(fn_, dk, None)
}

/// `xa-air-opt-h-fn-dk` with the module's literal vectors `literals` for AIR-H constant folding (the module optimizer
/// `xa-air-opt-h-mod-opts`, so `--emit-air-l` shows the code native lowering emits). A function the W13-C certifier
/// already finalized (`h-final`) is returned unchanged, so the certified AIR-H text is exactly what H2L lowers.
pub fn xa_air_opt_h_fn_dk_lit(fn_: Val, dk: Val, literals: Val) -> Val {
    if al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "h-final"))) {
        fn_
    } else {
        let h1 = xa_air_opt_h_fn_with_literals(xa_air_opt_sroa_fn_dk(fn_, dk), literals);
        if (!(al_truthy(&(xa_air_opt_licm_tag_p(xa_air_fn_attrs(h1), "loop-opt"))))) {
            h1
        } else {
            let t1 = xa_air_sroa_tt_clean(h1);
            if al_eq(t1, h1) {
                h1
            } else {
                xa_air_opt_h_fn_with_literals(xa_air_opt_sroa_fn_dk(t1, dk), literals)
            }
        }
    }
}

/// Self-test fixture functions, part 1: a raw struct read through a join, its cold slow path and its header check (all
/// replaced), the same struct returned (kept), the same struct in a function without `loop-opt` (untouched), and a
/// `vec` kind test on a raw struct (true, as H-to-L lowers it).
pub fn xa_air_sroa_st_src_a() -> Val {
    let alloc = concat("      (= (s val) (h.const (sym __struct_pt)))\n      (= (p ptr) (l.alloc (i 32) (i 8344)))\n", "      (l.store (type val) p (i 8) s)\n      (l.store (type i64) p (i 16) a)\n", "      (l.store (type i64) p (i 24) b)\n      (= (r val) (l.tag p (i 5)))\n");
    let reads = concat("    (block j ((q val))\n      (= (k b1) (h.is (kind raw-i64-struct) q))\n      (br k ok slow))\n", "    (block ok ()\n      (= (q2 val) (h.refine q (fact (kind raw-i64-struct))))\n", "      (= (h i64) (l.load (type i64) q2 (i -5)))\n      (= (sz i64) (l.shr h (i 8)))\n", "      (= (big b1) (l.uge sz (i 32)))\n      (br big rd slow))\n", "    (block rd ()\n      (= (x i64) (l.load (type i64) q2 (i 11)))\n", "      (= (y i64) (l.load (type i64) q2 (i 19)))\n      (= (z i64) (l.add x y))\n", "      (= (zv val) (l.fix.word z))\n      (ret zv))\n", "    (block slow ()\n      (= (one val) (h.const (i 1)))\n", "      (= (e val) (call.rt (sym rt_b_vec_ref) q one))\n      (ret e)))\n");
    concat("  (func sroa_raw ((a i64) (b i64)) -> (val)\n    (attrs (effects read write alloc move hp trap div) loop-opt)\n", "    (block entry ((a i64) (b i64))\n", alloc, "      (jump j r))\n", reads, "  (func sroa_noattr ((a i64) (b i64)) -> (val)\n    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((a i64) (b i64))\n", alloc, "      (jump j r))\n", reads, "  (func sroa_ret ((a i64) (b i64)) -> (val)\n    (attrs (effects read write alloc move hp trap div) loop-opt)\n", "    (block entry ((a i64) (b i64))\n", alloc, "      (ret r)))\n", "  (func sroa_vecp ((a i64) (b i64) (y val) (n val)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div) loop-opt)\n", "    (block entry ((a i64) (b i64) (y val) (n val))\n", alloc, "      (= (kv b1) (h.is (kind vec) r))\n      (br kv yes no))\n", "    (block yes ()\n      (ret y))\n    (block no ()\n      (ret n)))\n")
}

/// Self-test fixture functions, part 2: a pair forwarded through a block parameter (replaced), two pairs merged at a join
/// (replaced: an acyclic phi group) and returned from it (kept), a pair compared by identity (kept), and a tuple read by
/// constant index and length (replaced).
pub fn xa_air_sroa_st_src_b() -> Val {
    concat("  (func sroa_pair ((a val) (b val)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n", "    (block entry ((a val) (b val))\n      (= (c val) (h.cons a b))\n      (jump j c))\n", "    (block j ((d val))\n      (= (x val) (h.cdr d))\n      (ret x)))\n", "  (func sroa_merge ((a val) (b val) (f b1)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n", "    (block entry ((a val) (b val) (f b1))\n      (br f l r))\n", "    (block l ()\n      (= (c1 val) (h.cons a b))\n      (jump j c1))\n", "    (block r ()\n      (= (c2 val) (h.cons b a))\n      (jump j c2))\n", "    (block j ((d val))\n      (= (x val) (h.car d))\n      (ret x)))\n", "  (func sroa_merge_esc ((a val) (b val) (f b1)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n", "    (block entry ((a val) (b val) (f b1))\n      (br f l r))\n", "    (block l ()\n      (= (c1 val) (h.cons a b))\n      (jump j c1))\n", "    (block r ()\n      (= (c2 val) (h.cons b a))\n      (jump j c2))\n", "    (block j ((d val))\n      (ret d)))\n", "  (func sroa_eq ((a val) (b val)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n", "    (block entry ((a val) (b val))\n      (= (c val) (h.cons a b))\n      (= (e b1) (h.eq c c))\n", "      (br e y n))\n    (block y ()\n      (= (x val) (h.car c))\n      (ret x))\n", "    (block n ()\n      (ret b)))\n", "  (func sroa_vec ((a val) (b val)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n", "    (block entry ((a val) (b val))\n      (= (s val) (h.const (sym __struct_gp)))\n", "      (= (v val) (h.vec.new s a b))\n      (= (n val) (h.vec.len v))\n      (= (k val) (h.const (i 3)))\n", "      (= (ok b1) (h.fx.eq n k))\n      (br ok rd bad))\n", "    (block rd ()\n      (= (i2 val) (h.const (i 2)))\n      (= (x val) (h.vec.ref v i2))\n      (ret x))\n", "    (block bad ()\n      (ret v)))\n")
}

/// Self-test fixture functions, part 3: a pair passed as an `h.case` target argument (kept: the nested block reference
/// is an escape) and a raw struct holding a non-fixnum 64-bit literal compared by `l.eq` (replaced, never folded).
pub fn xa_air_sroa_st_src_c() -> Val {
    concat("  (func sroa_case ((a val) (b val) (x val)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n", "    (block entry ((a val) (b val) (x val))\n      (= (c val) (h.cons a b))\n", "      (h.case x (((i 1) (t1 c))) (default (t1 c)))\n      (jump (t1 c)))\n", "    (block t1 ((p val))\n      (= (y val) (h.car p))\n      (ret y)))\n", "  (func sroa_big ((a i64) (b i64)) -> (val)\n    (attrs (effects read write alloc move hp trap div) loop-opt)\n", "    (block entry ((a i64) (b i64))\n      (= (s val) (h.const (sym __struct_pt)))\n", "      (= (p ptr) (l.alloc (i 32) (i 8344)))\n      (l.store (type val) p (i 8) s)\n", "      (l.store (type i64) p (i 16) (i 4611686018427387904))\n      (l.store (type i64) p (i 24) b)\n", "      (= (r val) (l.tag p (i 5)))\n      (= (x i64) (l.load (type i64) r (i 11)))\n", "      (= (e b1) (l.eq x (i 4611686018427387904)))\n      (br e y n))\n", "    (block y ()\n      (= (av val) (l.fix.word a))\n      (ret av))\n", "    (block n ()\n      (= (bv val) (l.fix.word b))\n      (ret bv))))\n")
}

/// Self-test fixture text allocating a raw `pt` struct `r<sfx>` from `x<sfx>` and `y<sfx>`.
pub fn xa_air_sroa_st_pt(sfx: Val) -> Val {
    concat("      (= (s", sfx, " val) (h.const (sym __struct_pt)))\n      (= (p", sfx, " ptr) (l.alloc (i 32) (i 8344)))\n", "      (l.store (type val) p", sfx, " (i 8) s", sfx, ")\n      (l.store (type i64) p", sfx, " (i 16) x", sfx, ")\n", "      (l.store (type i64) p", sfx, " (i 24) y", sfx, ")\n      (= (r", sfx, " val) (l.tag p", sfx, " (i 5)))\n")
}

/// Self-test fixture functions, part 4: loop-carried phi groups. A raw `pt` struct and a pair accumulator (replaced), the
/// pair returned at loop exit (kept), two struct shapes merged around the loop (kept) and an unknown entry struct
/// (loop-versioned: only the original copy behind the failed guard allocates).
pub fn xa_air_sroa_st_src_d() -> Val {
    let pt = xa_air_sroa_st_pt("1");
    let pt0 = xa_air_sroa_st_pt("0");
    let hd = concat("    (block hd ((q val) (k i64))\n      (= (kq b1) (h.is (kind raw-i64-struct) q))\n      (br kq ok slow))\n", "    (block ok ()\n      (= (q2 val) (h.refine q (fact (kind raw-i64-struct))))\n", "      (= (x i64) (l.load (type i64) q2 (i 11)))\n      (= (y i64) (l.load (type i64) q2 (i 19)))\n", "      (= (c b1) (l.lt k n))\n      (br c bd ex))\n", "    (block slow ()\n      (= (one val) (h.const (i 1)))\n", "      (= (e val) (call.rt (sym rt_b_vec_ref) q one))\n      (ret e))\n", "    (block ex ()\n      (= (z i64) (l.add x y))\n      (= (zv val) (l.fix.word z))\n      (ret zv))\n", "    (block bd ()\n      (= (x1 i64) (l.add x (i 1)))\n      (= (y1 i64) (l.add y k))\n");
    let attrs = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
    let cons_hd = concat("    (block hd ((p val) (k i64))\n      (= (x val) (h.car p))\n      (= (y val) (h.cdr p))\n", "      (= (z b1) (l.eq k (i 0)))\n      (br z ex bd))\n", "    (block bd ()\n      (= (c1 val) (h.cons y x))\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump hd c1 k1))\n");
    concat("  (func phi_pt ((a i64) (n i64)) -> (val)\n", attrs, "    (block entry ((a i64) (n i64))\n", "      (= (x0 i64) (l.add a (i 0)))\n      (= (y0 i64) (l.add a (i 1)))\n", pt0, "      (jump hd r0 (i 0)))\n", hd, pt, "      (= (k1 i64) (l.add k (i 1)))\n      (jump hd r1 k1)))\n", "  (func phi_mixed ((a i64) (n i64)) -> (val)\n", attrs, "    (block entry ((a i64) (n i64))\n", "      (= (x0 i64) (l.add a (i 0)))\n      (= (y0 i64) (l.add a (i 1)))\n", pt0, "      (jump hd r0 (i 0)))\n", hd, "      (= (p2 ptr) (l.alloc (i 24) (i 6296)))\n      (l.store (type val) p2 (i 8) s0)\n", "      (l.store (type i64) p2 (i 16) y1)\n      (= (r2 val) (l.tag p2 (i 5)))\n", "      (= (k1 i64) (l.add k (i 1)))\n      (jump hd r2 k1)))\n", "  (func phi_ver ((q0 val) (n i64)) -> (val)\n", attrs, "    (block entry ((q0 val) (n i64))\n      (jump hd q0 (i 0)))\n", hd, pt, "      (= (k1 i64) (l.add k (i 1)))\n      (jump hd r1 k1)))\n", "  (func phi_cons ((a val) (b val) (n i64)) -> (val)\n", attrs, "    (block entry ((a val) (b val) (n i64))\n", "      (= (c val) (h.cons a b))\n      (jump hd c n))\n", cons_hd, "    (block ex ()\n      (ret x)))\n", "  (func phi_esc ((a val) (b val) (n i64)) -> (val)\n", attrs, "    (block entry ((a val) (b val) (n i64))\n", "      (= (c val) (h.cons a b))\n      (jump hd c n))\n", cons_hd, "    (block ex ()\n      (ret p)))\n")
}

/// Self-test fixture functions, part 5: local closures. Called through `rt_b_funcall`, through `call.clo` in a loop, by a
/// tail call and through a known higher-order function (all devirtualized and inlined), returned or stored (kept), and
/// in a function without `loop-opt` (untouched).
pub fn xa_air_sroa_st_src_e() -> Val {
    let attrs = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
    concat("  (func clo_lam ((x val)) -> (val)\n    (attrs (effects read trap))\n    (block entry ((x val))\n", "      (= (s val) (l.clo.self))\n      (= (cp val) (l.load (type val) s (i 36)))\n", "      (= (y val) (h.fx.add x cp))\n      (ret y)))\n", "  (func clo_ap ((f val) (x val)) -> (val)\n    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((f val) (x val))\n      (= (r val) (call.rt (sym rt_b_funcall) f x))\n      (ret r)))\n", "  (func clo_fc ((a val) (k val)) -> (val)\n", attrs, "    (block entry ((a val) (k val))\n", "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.rt (sym rt_b_funcall) c a))\n      (ret r)))\n", "  (func clo_noattr ((a val) (k val)) -> (val)\n    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((a val) (k val))\n", "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.rt (sym rt_b_funcall) c a))\n      (ret r)))\n", "  (func clo_loop ((a val) (k val) (n i64)) -> (val)\n", attrs, "    (block entry ((a val) (k val) (n i64))\n", "      (jump hd a (i 0)))\n    (block hd ((acc val) (i i64))\n      (= (z b1) (l.lt i n))\n      (br z bd ex))\n", "    (block bd ()\n      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.clo c acc) (attr pure t))\n", "      (= (i1 i64) (l.add i (i 1)))\n      (jump hd r i1))\n    (block ex ()\n      (ret acc)))\n", "  (func clo_tail ((a val) (k val)) -> (val)\n", attrs, "    (block entry ((a val) (k val))\n", "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (tailcall.clo c a (attr pure t))))\n", "  (func clo_hof ((a val) (k val)) -> (val)\n", attrs, "    (block entry ((a val) (k val))\n", "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call (sym clo_ap) c a))\n      (ret r)))\n", "  (func clo_esc ((a val) (k val)) -> (val)\n", attrs, "    (block entry ((a val) (k val))\n", "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.rt (sym rt_b_funcall) c a))\n      (ret c)))\n", "  (func clo_st ((a val) (k val)) -> (val)\n", attrs, "    (block entry ((a val) (k val))\n", "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.clo c a) (attr pure t))\n      (= (p val) (h.cons r c))\n", "      (ret p)))\n")
}

/// Number of instructions with opcode `op` over all blocks of a function.
pub fn xa_air_sroa_st_count(blocks: Val, b: Val, nb: Val, op: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_sroa_st_count(blocks, al_wrap((b + 1)), nb, op, xa_air_sroa_st_count_insts(insts, 0, insts.len(), op, acc))
    }
}

/// Instruction walk of `xa-air-sroa-st-count`.
pub fn xa_air_sroa_st_count_insts(insts: Val, i: Val, n: Val, op: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_sroa_st_count_insts(insts, al_wrap((i + 1)), n, op, if ((xa_air_inst_op(al_vec_ref(insts, i))).to_string() == op) {
            al_wrap((acc + 1))
        } else {
            acc
        })
    }
}

/// Count of opcode `op` in function `fname` of module `m` (-1 when the function is missing).
pub fn xa_air_sroa_st_n(m: Val, fname: Val, op: Val) -> Val {
    let fn_ = xa_air_opt_licm_st_find_fn(m, fname);
    if fn_.is_none() {
        -1
    } else {
        let bs = xa_air_fn_blocks(fn_);
        xa_air_sroa_st_count(bs, 0, bs.len(), op, 0)
    }
}

/// True when function `fname` of module `m` has a block named `bname`.
pub fn xa_air_sroa_st_blk_p(m: Val, fname: Val, bname: Val) -> Val {
    let fn_ = xa_air_opt_licm_st_find_fn(m, fname);
    (
        (!fn_.is_none()) &&
        (xa_air_sroa_blkidx(xa_air_fn_blocks(fn_), 0, xa_air_fn_blocks(fn_).len(), HashMap::new())).contains_key(bname)
    )
}

/// Applies `xa-air-opt-sroa-fn` to every function of a module.
pub fn xa_air_sroa_st_map(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_sroa_st_map(tail(fns), cons(xa_air_opt_sroa_fn(head(fns)), acc))
    }
}

/// Runs the SROA self-test: replaced fixtures lose their allocations and dead slow paths, escaping ones keep them, a
/// function without `loop-opt` is untouched, and the rewritten module passes the AIR verifier; the box-forwarding checks
/// (`xa-air-sroa-bx-selftest`) run first. Returns nil on success or the failing check names.
pub fn xa_air_sroa_selftest() -> Val {
    let pr = xa_air_parse_str(concat("(air-module st_sroa\n", concat(xa_air_sroa_st_src_a(), concat(xa_air_sroa_st_src_b(), concat(xa_air_sroa_st_src_d(), concat(xa_air_sroa_st_src_e(), xa_air_sroa_st_src_c()))))));
    if al_truthy(&(xa_air_err_p(pr))) {
        vec![concat("sroa-parse: ", tail(pr).to_string())]
    } else {
        let m0 = tail(pr);
        let fns = xa_air_sroa_st_map(xa_air_sroa_clo_fns(xa_air_mod_funcs(m0), HashMap::new()), None);
        let m = xa_air_mk_mod(xa_air_mod_name(m0), xa_air_mod_data(m0), fns, xa_air_mod_attrs(m0));
        let v0 = xa_air_verify_mod(m0);
        let v1 = xa_air_verify_mod(m);
        xa_air_opt_licm_st_fails(
            vec![
                xa_air_opt_licm_st_check((!head(v0).is_none()), "sroa-fixture-verify"),
                xa_air_opt_licm_st_check((!head(v1).is_none()), "sroa-out-verify"),
                xa_air_opt_licm_st_check((xa_air_sroa_st_n(m, "sroa_raw", "l.alloc") == 0), "sroa-raw-alloc-gone"),
                xa_air_opt_licm_st_check((xa_air_sroa_st_n(m, "sroa_raw", "l.store") == 0), "sroa-raw-stores-gone"),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "sroa_raw", "call.rt") == 0),
                    "sroa-raw-slow-path-gone"
                ),
                xa_air_opt_licm_st_check((xa_air_sroa_st_n(m, "sroa_raw", "l.load") == 0), "sroa-raw-loads-gone"),
                xa_air_opt_licm_st_check(
                    al_eq(xa_air_opt_licm_st_find_fn(m, "sroa_noattr"), xa_air_opt_licm_st_find_fn(m0, "sroa_noattr")),
                    "sroa-no-attr-untouched"
                ),
                xa_air_opt_licm_st_check((xa_air_sroa_st_n(m, "sroa_ret", "l.alloc") == 1), "sroa-returned-kept"),
                xa_air_opt_licm_st_check(
                    if (xa_air_sroa_st_n(m, "sroa_vecp", "l.alloc") == 0) {
                        if al_truthy(&(xa_air_sroa_st_blk_p(m, "sroa_vecp", "yes"))) {
                            (!(al_truthy(&(xa_air_sroa_st_blk_p(m, "sroa_vecp", "no")))))
                        } else {
                            None
                        }
                    } else {
                        None
                    },
                    "sroa-raw-struct-is-vec"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "sroa_pair", "h.cons") == 0),
                    "sroa-pair-param-replaced"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "sroa_merge", "h.cons") == 0),
                    "sroa-merged-pairs-replaced"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "sroa_merge_esc", "h.cons") == 2),
                    "sroa-merged-returned-kept"
                ),
                xa_air_opt_licm_st_check((xa_air_sroa_st_n(m, "sroa_eq", "h.cons") == 1), "sroa-identity-kept"),
                xa_air_opt_licm_st_check((xa_air_sroa_st_n(m, "sroa_vec", "h.vec.new") == 0), "sroa-tuple-replaced"),
                xa_air_opt_licm_st_check((xa_air_sroa_st_n(m, "sroa_case", "h.cons") == 1), "sroa-hcase-arg-kept"),
                xa_air_opt_licm_st_check(
                    if (xa_air_sroa_st_n(m, "sroa_big", "l.alloc") == 0) {
                        if (xa_air_sroa_st_n(m, "sroa_big", "l.eq") == 1) {
                            if al_truthy(&(xa_air_sroa_st_blk_p(m, "sroa_big", "y"))) {
                                xa_air_sroa_st_blk_p(m, "sroa_big", "n")
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    },
                    "sroa-big-imm-not-folded"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (xa_air_sroa_st_n(m, "phi_pt", "l.alloc") == 0) &&
                        (xa_air_sroa_st_n(m, "phi_pt", "call.rt") == 0)
                    ),
                    "sroa-phi-pt-loop-replaced"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "phi_cons", "h.cons") == 0),
                    "sroa-phi-cons-loop-replaced"
                ),
                xa_air_opt_licm_st_check((xa_air_sroa_st_n(m, "phi_esc", "h.cons") == 2), "sroa-phi-escaping-kept"),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "phi_mixed", "l.alloc") == 2),
                    "sroa-phi-mixed-shape-kept"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (xa_air_sroa_st_n(m, "phi_ver", "l.alloc") == 1) &&
                        (xa_air_sroa_st_n(m, "phi_ver", "h.is") == 2)
                    ),
                    "sroa-phi-entry-versioned"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (xa_air_sroa_st_n(m, "clo_fc", "h.clo.new") == 0) &&
                        (
                            (xa_air_sroa_st_n(m, "clo_fc", "call.rt") == 0) &&
                            (xa_air_sroa_st_n(m, "clo_fc", "h.fx.add") == 1)
                        )
                    ),
                    "sroa-clo-funcall-devirt"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (xa_air_sroa_st_n(m, "clo_loop", "h.clo.new") == 0) &&
                        (xa_air_sroa_st_n(m, "clo_loop", "call.clo") == 0)
                    ),
                    "sroa-clo-loop-devirt"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (xa_air_sroa_st_n(m, "clo_tail", "h.clo.new") == 0) &&
                        (xa_air_sroa_st_n(m, "clo_tail", "h.fx.add") == 1)
                    ),
                    "sroa-clo-tail-devirt"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (xa_air_sroa_st_n(m, "clo_hof", "h.clo.new") == 0) &&
                        (xa_air_sroa_st_n(m, "clo_hof", "call") == 0)
                    ),
                    "sroa-clo-hof-devirt"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "clo_noattr", "h.clo.new") == 1),
                    "sroa-clo-no-attr-untouched"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "clo_esc", "h.clo.new") == 1),
                    "sroa-clo-returned-kept"
                ),
                xa_air_opt_licm_st_check((xa_air_sroa_st_n(m, "clo_st", "h.clo.new") == 1), "sroa-clo-stored-kept")
            ],
            reverse(xa_air_sroa_bx_selftest())
        )
    }
}

/// Opcode string of an AIR-L instruction.
// local
fn xa_air_bsw_op(ins: Val) -> Val {
    let o = xa_air_inst_op(ins);
    if stringp(o) {
        o
    } else {
        o.to_string()
    }
}

/// Single destination SSA name of an instruction when its type is `want` (or any when `want` is nil), else nil.
// local
fn xa_air_bsw_dst(ins: Val, want: Val) -> Val {
    let ds = xa_air_inst_dsts(ins);
    if (pairp(ds) &&
        tail(ds).is_none() &&
        (want.is_none() || (xa_air_v_dst_type(head(ds)).to_string() == want))) {
        xa_air_v_dst_name(head(ds))
    } else {
        None
    }
}

/// SSA variable name of operand `o`, or nil.
// local
fn xa_air_bsw_var(o: Val) -> Val {
    if (pairp(o) && al_eq(xa_air_v_op_tag(o), sym("var"))) {
        xa_air_v_op_arg1(o)
    } else {
        None
    }
}

/// Integer immediate value of operand `o` (non-f64), or nil.
// local
fn xa_air_bsw_imm(o: Val) -> Val {
    if (pairp(o) &&
        al_eq(xa_air_v_op_tag(o), sym("imm-i")) &&
        numberp(xa_air_v_op_arg1(o)) &&
        (!f64p(xa_air_v_op_arg1(o)))) {
        xa_air_v_op_arg1(o)
    } else {
        None
    }
}

/// Map `(var . imm)` for commutative `(l.and v k)` / `(l.and k v)` instruction `ins`, else nil.
// local
fn xa_air_bsw_and_vk(ins: Val) -> Val {
    if (!(xa_air_bsw_op(ins) == "l.and")) {
        None
    } else {
        let as_ = xa_air_inst_args(ins);
        let v0 = (if (xa_list_len(as_) == 2) { xa_air_bsw_var(nth(0, as_)) } else { None });
        let v1 = (if (xa_list_len(as_) == 2) { xa_air_bsw_var(nth(1, as_)) } else { None });
        let k0 = (if (xa_list_len(as_) == 2) { xa_air_bsw_imm(nth(0, as_)) } else { None });
        let k1 = (if (xa_list_len(as_) == 2) { xa_air_bsw_imm(nth(1, as_)) } else { None });
        if ((!v0.is_none()) && (!k1.is_none())) {
            cons(v0, k1)
        } else if ((!v1.is_none()) && (!k0.is_none())) {
            cons(v1, k0)
        } else {
            None
        }
    }
}

/// `(var . k)` for `(l.shl|l.shr|l.sar v k)` matching predicate `sh-ok` (0=shl, 1=shr/sar), else nil.
// local
fn xa_air_bsw_sh_vk(ins: Val, dir: Val) -> Val {
    let op = xa_air_bsw_op(ins);
    if (!(al_truthy(&((if (dir == 0) { (op == "l.shl") } else { ((op == "l.shr") || (op == "l.sar")) }))))) {
        None
    } else {
        let as_ = xa_air_inst_args(ins);
        let v = (if (xa_list_len(as_) == 2) { xa_air_bsw_var(nth(0, as_)) } else { None });
        let k = (if (xa_list_len(as_) == 2) { xa_air_bsw_imm(nth(1, as_)) } else { None });
        if ((!v.is_none()) && (!k.is_none())) {
            cons(v, k)
        } else {
            None
        }
    }
}

/// Type string of SSA operand `o`, checking newly emitted `defs` before `valtbl`.
// local
fn xa_air_bsw_op_ty(o: Val, defs: Val, valtbl: Val) -> Val {
    let vn = xa_air_bsw_var(o);
    let di = (if vn.is_none() { None } else { defs.get(vn) });
    if (!di.is_none()) {
        xa_air_v_dst_type(head(xa_air_inst_dsts(di))).to_string()
    } else {
        (xa_air_v_op_type(o, valtbl)).to_string()
    }
}

/// True when SSA name `vn` is provably bounded unsigned in `[0, lim]` (bits above `lim` are zero).
// local
fn xa_air_bsw_ubound_p(vn: Val, lim: Val, defs: Val, valtbl: Val) -> Val {
    let ins = defs.get(vn);
    if ins.is_none() {
        None
    } else {
        let op = xa_air_bsw_op(ins);
        let as_ = xa_air_inst_args(ins);
        if (op == "l.and") {
            let vk = xa_air_bsw_and_vk(ins);
            ((!vk.is_none()) && ((tail(vk) >= 0) && (tail(vk) <= lim)))
        } else if ((op == "l.zext") && (xa_list_len(as_) == 2)) {
            let st = xa_air_bsw_op_ty(nth(1, as_), defs, valtbl);
            (
                ((st == "i8") && (lim >= 255)) ||
                (((st == "i16") && (lim >= 65535)) || ((st == "i32") && (lim >= 4294967295)))
            )
        } else if ((op == "l.shl") &&
            (xa_list_len(as_) == 2) &&
            (xa_air_bsw_imm(nth(1, as_)) == 3) &&
            (!((xa_air_bsw_var(nth(0, as_))).is_none()))) {
            xa_air_bsw_ubound_p(xa_air_bsw_var(nth(0, as_)), (lim >> 3), defs, valtbl)
        } else {
            None
        }
    }
}

/// Unwrap `(l.val.bits (l.fix.word (attr tag0 t) w))` to SSA name `w`, else return `vn`.
// local
fn xa_air_bsw_peel_bits(vn: Val, defs: Val) -> Val {
    let di = defs.get(vn);
    if ((!di.is_none()) && (xa_air_bsw_op(di) == "l.val.bits") && pairp(xa_air_inst_args(di))) {
        let fv = xa_air_bsw_var(head(xa_air_inst_args(di)));
        let fi = (if fv.is_none() { None } else { defs.get(fv) });
        if ((!fi.is_none()) &&
            (xa_air_bsw_op(fi) == "l.fix.word") &&
            al_truthy(&(xa_air_opt_tags_has_p(xa_air_inst_attrs(fi), "tag0"))) &&
            pairp(xa_air_inst_args(fi)) &&
            (!xa_air_bsw_var(head(xa_air_inst_args(fi))).is_none())) {
            xa_air_bsw_var(head(xa_air_inst_args(fi)))
        } else {
            vn
        }
    } else {
        vn
    }
}

/// Classify a shifted+masked byte-extraction leaf `vn` into `(x-var . (kind . lane-bit))` for bswap32/bswap16
/// (kind 32=raw32, 35=tagged32, 16=raw16, 19=tagged16), or nil.
// local
fn xa_air_bsw_leaf(vn: Val, defs: Val, valtbl: Val) -> Val {
    let ins = defs.get(vn);
    if ins.is_none() {
        None
    } else {
        let ak = xa_air_bsw_and_vk(ins);
        let sl = xa_air_bsw_sh_vk(ins, 0);
        let sr = xa_air_bsw_sh_vk(ins, 1);
        if (!sl.is_none()) {
            let d1 = defs.get(head(sl));
            let a1 = (if d1.is_none() { None } else { xa_air_bsw_and_vk(d1) });
            let k = tail(sl);
            let m = (if a1.is_none() { -1 } else { tail(a1) });
            if a1.is_none() {
                None
            } else if ((k == 24) && (m == 255)) {
                cons(head(a1), cons(32, 1))
            } else if ((k == 8) && (m == 65280)) {
                cons(head(a1), cons(32, 2))
            } else if ((k == 24) && (m == 2040)) {
                cons(head(a1), cons(35, 1))
            } else if ((k == 8) && (m == 522240)) {
                cons(head(a1), cons(35, 2))
            } else if ((k == 8) && (m == 255)) {
                cons(head(a1), cons(16, 1))
            } else if ((k == 8) && (m == 2040)) {
                cons(head(a1), cons(19, 1))
            } else {
                None
            }
        } else if (!sr.is_none()) {
            let d1 = defs.get(head(sr));
            let a1 = (if d1.is_none() { None } else { xa_air_bsw_and_vk(d1) });
            let k = tail(sr);
            let m = (if a1.is_none() { -1 } else { tail(a1) });
            if ((!a1.is_none()) && (k == 8) && (m == 16711680)) {
                cons(head(a1), cons(32, 4))
            } else if ((!a1.is_none()) && (k == 24) && (m == 4278190080)) {
                cons(head(a1), cons(32, 8))
            } else if ((!a1.is_none()) && (k == 8) && (m == 133693440)) {
                cons(head(a1), cons(35, 4))
            } else if ((!a1.is_none()) && (k == 24) && (m == 34225520640)) {
                cons(head(a1), cons(35, 8))
            } else if ((!a1.is_none()) && (k == 8) && (m == 65280)) {
                cons(head(a1), cons(16, 2))
            } else if ((!a1.is_none()) && (k == 8) && (m == 522240)) {
                cons(head(a1), cons(19, 2))
            } else if ((k == 24) && al_truthy(&(xa_air_bsw_ubound_p(head(sr), 4294967295, defs, valtbl)))) {
                cons(head(sr), cons(32, 8))
            } else if ((k == 8) && al_truthy(&(xa_air_bsw_ubound_p(head(sr), 65535, defs, valtbl)))) {
                cons(head(sr), cons(16, 2))
            } else {
                None
            }
        } else if (!ak.is_none()) {
            let d1 = defs.get(head(ak));
            let s0 = (if d1.is_none() { None } else { xa_air_bsw_sh_vk(d1, 0) });
            let s1 = (if d1.is_none() { None } else { xa_air_bsw_sh_vk(d1, 1) });
            let m = tail(ak);
            if ((!s0.is_none()) && (tail(s0) == 24) && (m == 4278190080)) {
                cons(head(s0), cons(32, 1))
            } else if ((!s0.is_none()) && (tail(s0) == 8) && (m == 16711680)) {
                cons(head(s0), cons(32, 2))
            } else if ((!s0.is_none()) && (tail(s0) == 24) && (m == 34225520640)) {
                cons(head(s0), cons(35, 1))
            } else if ((!s0.is_none()) && (tail(s0) == 8) && (m == 133693440)) {
                cons(head(s0), cons(35, 2))
            } else if ((!s0.is_none()) && (tail(s0) == 8) && (m == 65280)) {
                cons(head(s0), cons(16, 1))
            } else if ((!s0.is_none()) && (tail(s0) == 8) && (m == 522240)) {
                cons(head(s0), cons(19, 1))
            } else if ((!s1.is_none()) && (tail(s1) == 8) && (m == 65280)) {
                cons(head(s1), cons(32, 4))
            } else if ((!s1.is_none()) && (tail(s1) == 24) && (m == 255)) {
                cons(head(s1), cons(32, 8))
            } else if ((!s1.is_none()) && (tail(s1) == 8) && (m == 522240)) {
                cons(head(s1), cons(35, 4))
            } else if ((!s1.is_none()) && (tail(s1) == 24) && (m == 2040)) {
                cons(head(s1), cons(35, 8))
            } else if ((!s1.is_none()) && (tail(s1) == 8) && (m == 255)) {
                cons(head(s1), cons(16, 2))
            } else if ((!s1.is_none()) && (tail(s1) == 8) && (m == 2040)) {
                cons(head(s1), cons(19, 2))
            } else if ((!s1.is_none()) &&
                (tail(s1) == 24) &&
                (m == -8) &&
                al_truthy(&(xa_air_bsw_ubound_p(head(s1), 34359738360, defs, valtbl)))) {
                cons(head(s1), cons(35, 8))
            } else if ((!s1.is_none()) &&
                (tail(s1) == 8) &&
                (m == -8) &&
                al_truthy(&(xa_air_bsw_ubound_p(head(s1), 524280, defs, valtbl)))) {
                cons(head(s1), cons(19, 2))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Flatten an `l.or`/`l.xor` tree (worklist `wl`) into up to 4 leaf variable names, or nil if deeper/non-var.
// local
fn xa_air_bsw_flat(wl: Val, defs: Val, acc: Val, n: i64) -> Val {
    if (n > 4) {
        None
    } else if wl.is_none() {
        acc
    } else {
        let vn = xa_air_bsw_var(head(wl));
        let ins = (if vn.is_none() { None } else { defs.get(vn) });
        let op = (if ins.is_none() { "" } else { xa_air_bsw_op(ins) });
        let as_ = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
        if vn.is_none() {
            None
        } else if (((op == "l.or") || (op == "l.xor")) && (xa_list_len(as_) == 2)) {
            xa_air_bsw_flat(cons(nth(0, as_), cons(nth(1, as_), tail(wl))), defs, acc, n)
        } else {
            xa_air_bsw_flat(tail(wl), defs, cons(vn, acc), al_wrap((n + 1)))
        }
    }
}

/// Match flattened leaves `ls` as one complete bswap32 (4 lanes) or bswap16 (2 lanes) over one `x`: `(x . kind)` or nil.
// local
fn xa_air_bsw_check_leaves(ls: Val, defs: Val, valtbl: Val, x: Val, kd: i64, mask: i64) -> Val {
    if ls.is_none() {
        if ((((kd == 32) || (kd == 35)) && (mask == 15)) || (((kd == 16) || (kd == 19)) && (mask == 3))) {
            cons(x, kd)
        } else {
            None
        }
    } else {
        let lf = xa_air_bsw_leaf(head(ls), defs, valtbl);
        if lf.is_none() {
            None
        } else {
            let lx = head(lf);
            let lk = head(tail(lf));
            let lb = tail(tail(lf));
            if (((!x.is_none()) && (!(lx == x))) || ((kd > 0) && (!(lk == kd))) || (!((mask & lb) == 0))) {
                None
            } else {
                xa_air_bsw_check_leaves(tail(ls), defs, valtbl, lx, lk, (mask | lb))
            }
        }
    }
}

/// Fresh SSA name `bsw_<n>` absent from `valtbl`, returning `(name . next-id)`.
// local
fn xa_air_bsw_fresh(nid: i64, valtbl: Val) -> Val {
    let nm = concat("bsw_", nid.to_string());
    if valtbl.contains_key(nm) {
        xa_air_bsw_fresh(al_wrap((nid + 1)), valtbl)
    } else {
        cons(nm, al_wrap((nid + 1)))
    }
}

/// Emit the `l.bswap` instruction sequence replacing SWAR root `dst` (`(x . kd)`): `(rev-insts . next-id)`.
// local
fn xa_air_bsw_emit(dst: Val, x: Val, kd: i64, src: Val, nid: i64, valtbl: Val) -> Val {
    let tag_p = ((kd == 35) || (kd == 19));
    let mty = (if ((kd == 32) || (kd == 35)) { "i32" } else { "i16" });
    let r0 = (if al_truthy(&(tag_p)) { xa_air_bsw_fresh(nid, valtbl) } else { cons(x, nid) });
    let r1 = xa_air_bsw_fresh(tail(r0), valtbl);
    let r2 = xa_air_bsw_fresh(tail(r1), valtbl);
    let r3 = (if al_truthy(&(tag_p)) { xa_air_bsw_fresh(tail(r2), valtbl) } else { cons(dst, tail(r2)) });
    let i_sar = if al_truthy(&(tag_p)) {
        vec![
            xa_air_mk_inst(
                vec![vec![head(r0), "i64"]],
                "l.sar",
                vec![vec![sym("var"), x], vec![sym("imm-i"), 3]],
                None,
                src,
                None
            )
        ]
    } else {
        None
    };
    let i_tr = xa_air_mk_inst(
        vec![vec![head(r1), mty]],
        "l.trunc",
        vec![vec![sym("imm-type"), mty], vec![sym("var"), head(r0)]],
        None,
        src,
        None
    );
    let i_bs = xa_air_mk_inst(
        vec![vec![head(r2), mty]],
        "l.bswap",
        vec![vec![sym("var"), head(r1)]],
        None,
        src,
        None
    );
    let i_zx = xa_air_mk_inst(
        vec![vec![head(r3), "i64"]],
        "l.zext",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(r2)]],
        None,
        src,
        None
    );
    let i_sh = if al_truthy(&(tag_p)) {
        vec![
            xa_air_mk_inst(
                vec![vec![dst, "i64"]],
                "l.shl",
                vec![vec![sym("var"), head(r3)], vec![sym("imm-i"), 3]],
                None,
                src,
                None
            )
        ]
    } else {
        None
    };
    cons(append(reverse(i_sh), cons(i_zx, cons(i_bs, cons(i_tr, i_sar)))), tail(r3))
}

/// Collect single-dst `i64`/`i32`/`i16` instruction definitions across all blocks and detect any `l.or`/`l.xor` candidate.
// local
fn xa_air_bsw_scan_blks(blocks: Vec<Val>, b: i64, nb: i64, defs: Val, has_cand: Val) -> Val {
    if (b >= nb) {
        cons(defs, has_cand)
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        let r = xa_air_bsw_scan_insts(insts, 0, insts.len(), defs, has_cand);
        xa_air_bsw_scan_blks(blocks, al_wrap((b + 1)), nb, head(r), tail(r))
    }
}

/// Scan one block's instructions for `xa-air-bsw-scan-blks`.
// local
fn xa_air_bsw_scan_insts(insts: Vec<Val>, i: i64, n: i64, defs: Val, has_cand: Val) -> Val {
    if (i >= n) {
        cons(defs, has_cand)
    } else {
        let ins = al_vec_ref(insts, i);
        let d = xa_air_bsw_dst(ins, None);
        let op = xa_air_bsw_op(ins);
        xa_air_bsw_scan_insts(insts, al_wrap((i + 1)), n, (if d.is_none() { defs } else { map_put(defs, d, ins) }), if al_truthy(&(has_cand)) {
            has_cand
        } else {
            (
                (!d.is_none()) &&
                ((op == "l.or") || ((op == "l.xor") || ((op == "l.trunc") || (op == "l.sar"))))
            )
        })
    }
}

/// Rewrite SWAR bswap32/bswap16 trees and narrow `(sar (shl (zext x) 3) 3)` / `(trunc (zext x))` round-trips in one block.
// local
fn xa_air_bsw_rw_insts(insts: Vec<Val>, i: i64, n: i64, defs: Val, valtbl: Val, nid: i64, sub: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![
            (if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }),
            defs,
            nid,
            sub,
            chg
        ]
    } else {
        let ins0 = al_vec_ref(insts, i);
        let ins = (if (sub.len() == 0) { ins0 } else { xa_air_opt_subst_inst(ins0, sub) });
        let op = xa_air_bsw_op(ins);
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_bsw_dst(ins, None);
        let dty = (if d.is_none() { "" } else { xa_air_v_dst_type(head(xa_air_inst_dsts(ins))).to_string() });
        if ((!d.is_none()) &&
            (dty == "i64") &&
            ((op == "l.or") || (op == "l.xor")) &&
            (xa_list_len(as_) == 2)) {
            let ls = xa_air_bsw_flat(as_, defs, None, 0);
            let m = if (ls.is_none() || (!((xa_list_len(ls) == 4) || (xa_list_len(ls) == 2)))) {
                None
            } else {
                xa_air_bsw_check_leaves(ls, defs, valtbl, None, 0, 0)
            };
            if m.is_none() {
                xa_air_bsw_rw_insts(insts, al_wrap((i + 1)), n, map_put(defs, d, ins), valtbl, nid, sub, cons(ins, acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(ins, ins0))) }))
            } else {
                let em = xa_air_bsw_emit(d, head(m), tail(m), xa_air_inst_src(ins), nid, valtbl);
                let d1 = xa_air_bsw_put_list(head(em), defs);
                xa_air_bsw_rw_insts(insts, al_wrap((i + 1)), n, d1, valtbl, tail(em), sub, xa_append_fast(head(em), acc), true)
            }
        } else if ((!d.is_none()) &&
            (op == "l.sar") &&
            (xa_list_len(as_) == 2) &&
            (xa_air_bsw_imm(nth(1, as_)) == 3) &&
            (!((xa_air_bsw_var(nth(0, as_))).is_none()))) {
            let di = defs.get(xa_air_bsw_peel_bits(xa_air_bsw_var(nth(0, as_)), defs));
            let sh = (if di.is_none() { None } else { xa_air_bsw_sh_vk(di, 0) });
            let zv = (if ((!sh.is_none()) && (tail(sh) == 3)) { head(sh) } else { None });
            let zi = (if zv.is_none() { None } else { defs.get(zv) });
            if ((!zi.is_none()) &&
                (xa_air_bsw_op(zi) == "l.zext") &&
                al_truthy(&(xa_air_bsw_ubound_p(zv, 4294967295, defs, valtbl)))) {
                xa_air_bsw_rw_insts(insts, al_wrap((i + 1)), n, defs, valtbl, nid, map_put(sub, d, vec![sym("var"), zv]), acc, true)
            } else {
                xa_air_bsw_rw_insts(insts, al_wrap((i + 1)), n, map_put(defs, d, ins), valtbl, nid, sub, cons(ins, acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(ins, ins0))) }))
            }
        } else if ((!d.is_none()) &&
            (op == "l.trunc") &&
            (xa_list_len(as_) == 2) &&
            (!((xa_air_bsw_var(nth(1, as_))).is_none()))) {
            let zi = defs.get(xa_air_bsw_var(nth(1, as_)));
            let zas = (if ((!zi.is_none()) && (xa_air_bsw_op(zi) == "l.zext")) { xa_air_inst_args(zi) } else { None });
            let xv = (if (pairp(zas) && (xa_list_len(zas) == 2)) { xa_air_bsw_var(nth(1, zas)) } else { None });
            let xdi = (if xv.is_none() { None } else { defs.get(xv) });
            let xty = (if xv.is_none() { "" } else { (if (!xdi.is_none()) { xa_air_v_dst_type(head(xa_air_inst_dsts(xdi))).to_string() } else { (xa_air_v_op_type(vec![sym("var"), xv], valtbl)).to_string() }) });
            if ((!xv.is_none()) && (xty == dty)) {
                xa_air_bsw_rw_insts(insts, al_wrap((i + 1)), n, defs, valtbl, nid, map_put(sub, d, vec![sym("var"), xv]), acc, true)
            } else {
                xa_air_bsw_rw_insts(insts, al_wrap((i + 1)), n, map_put(defs, d, ins), valtbl, nid, sub, cons(ins, acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(ins, ins0))) }))
            }
        } else {
            xa_air_bsw_rw_insts(insts, al_wrap((i + 1)), n, (if d.is_none() { defs } else { map_put(defs, d, ins) }), valtbl, nid, sub, cons(ins, acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(ins, ins0))) }))
        }
    }
}

/// Add instructions in list `xs` into `defs` by their single destination name.
// local
fn xa_air_bsw_put_list(xs: Val, defs: Val) -> Val {
    if xs.is_none() {
        defs
    } else {
        let d = xa_air_bsw_dst(head(xs), None);
        xa_air_bsw_put_list(tail(xs), (if d.is_none() { defs } else { map_put(defs, d, head(xs)) }))
    }
}

/// Rewrite all blocks of `blocks` in order for `xa-air-opt-l-bswap-fn`.
// local
fn xa_air_bsw_rw_blks(blocks: Vec<Val>, b: i64, nb: i64, defs: Val, valtbl: Val, nid: i64, sub: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        vec![reverse(acc), sub, chg]
    } else {
        let blk = al_vec_ref(blocks, b);
        let r = xa_air_bsw_rw_insts(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), defs, valtbl, nid, sub, None, None);
        let ni = nth(0, r);
        let tm0 = xa_air_blk_term(blk);
        let tm = if (tm0.is_none() || ((nth(3, r)).len() == 0)) {
            tm0
        } else {
            xa_air_opt_subst_term(tm0, nth(3, r))
        };
        let bchg = al_or(nth(4, r), || (!(al_eq(tm, tm0))));
        let nbk = if al_truthy(&(bchg)) {
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                ni,
                tm,
                xa_air_blk_attrs(blk)
            )
        } else {
            blk
        };
        xa_air_bsw_rw_blks(blocks, al_wrap((b + 1)), nb, nth(1, r), valtbl, nth(2, r), nth(3, r), cons(nbk, acc), (if al_truthy(&(chg)) { chg } else { bchg }))
    }
}

/// Recognize tagged/untagged SWAR bswap32 and bswap16 byte-reversal trees into `l.bswap` and fold narrow round-trips.
pub fn xa_air_opt_l_bswap_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    if (nb == 0) {
        fn_
    } else {
        let sc = xa_air_bsw_scan_blks(blocks, 0, nb, HashMap::new(), None);
        if (!al_truthy(&(tail(sc)))) {
            fn_
        } else {
            let valtbl = xa_air_fn_valtbl(fn_);
            let r = xa_air_bsw_rw_blks(blocks, 0, nb, head(sc), valtbl, 0, HashMap::new(), None, None);
            if (!(al_truthy(&(nth(2, r))))) {
                fn_
            } else {
                let bv0 = xa_air_list_to_vec(nth(0, r));
                let bv = if ((nth(1, r)).len() == 0) {
                    bv0
                } else {
                    xa_air_opt_apply_subst_blks(bv0, 0, nb, nth(1, r), None)
                };
                xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, bv))
            }
        }
    }
}

/// Keep GC-/call-invariant dom-prop `ptr-m` keys across calls and merges (incl. immutable length & `ult` facts).
pub fn xa_air_opt_dp_keep_ptr_inv2(ptr_m: Val) -> Val {
    al_map_fold((|out, k, v| {
        if (stringp(k) &&
            (((k.len() >= 5) &&
                    (al_truthy(&(string_eq_at(k, 0, "s104:"))) ||
                        al_truthy(&(string_eq_at(k, 0, "shl3:"))) ||
                        al_truthy(&(string_eq_at(k, 0, "ub8v:"))))) ||
                ((k.len() >= 4) &&
                    (al_truthy(&(string_eq_at(k, 0, "ref:"))) ||
                        al_truthy(&(string_eq_at(k, 0, "ls3:"))) ||
                        al_truthy(&(string_eq_at(k, 0, "lb8:"))) ||
                        al_truthy(&(string_eq_at(k, 0, "lbv:"))) ||
                        al_truthy(&(string_eq_at(k, 0, "ubv:"))))) ||
                ((k.len() >= 3) &&
                    (al_truthy(&(string_eq_at(k, 0, "lv:"))) ||
                        al_truthy(&(string_eq_at(k, 0, "lb:"))) ||
                        al_truthy(&(string_eq_at(k, 0, "ul:"))) ||
                        al_truthy(&(string_eq_at(k, 0, "um:"))) ||
                        al_truthy(&(string_eq_at(k, 0, "ak:"))))))) {
            map_put(out, k, v)
        } else {
            out
        }
    }), HashMap::new(), ptr_m)
}

/// Track immutable string/packed-vec length (`lv:`/`ls3:`/`lb:`/`lb8:`/`lbv:`), derived bounds (`ubv:`/`ub8v:`), and `ak:`.
pub fn xa_air_opt_dp_track_rel(d0: Val, dty: Val, op: Val, args: Val, valtbl: Val, ptr_m: Val) -> Val {
    if ((dty == "val") &&
        (op == "l.fix.word") &&
        pairp(args) &&
        al_eq(xa_air_v_op_tag(head(args)), sym("var"))) {
        let h = ptr_m.get(concat("lb8:", xa_air_v_op_arg1(head(args))));
        if h.is_none() {
            ptr_m
        } else {
            map_put(ptr_m, concat("lbv:", d0), h)
        }
    } else if (!(dty == "i64")) {
        ptr_m
    } else if ((op == "l.load") &&
        pairp(args) &&
        pairp(tail(args)) &&
        pairp(tail(tail(args))) &&
        al_eq(xa_air_v_op_tag(head(tail(args))), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(2, args)), sym("imm-i"))) {
        let v = xa_air_v_op_arg1(head(tail(args)));
        let rv = xa_air_opt_dp_ref_get(v, ptr_m);
        let off = xa_air_v_op_arg1(nth(2, args));
        if (al_truthy(&(xa_air_opt_licm_vec_len_args_p(args, valtbl))) ||
            ((off == 3) &&
                (ptr_m.contains_key(concat("s104:", v)) || ptr_m.contains_key(concat("s104:", rv))))) {
            map_put(map_put(ptr_m, concat("lv:", d0), rv), concat("lb:", d0), cons(rv, 0))
        } else {
            ptr_m
        }
    } else if ((op == "l.val.bits") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("var"))) {
        let h = ptr_m.get(concat("lbv:", xa_air_v_op_arg1(head(args))));
        if h.is_none() {
            ptr_m
        } else {
            map_put(ptr_m, concat("lb8:", d0), h)
        }
    } else if ((op == "l.shl") &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
        (head(tail(args)) == vec![sym("imm-i"), 3])) {
        let rv = ptr_m.get(concat("lv:", xa_air_v_op_arg1(head(args))));
        if rv.is_none() {
            ptr_m
        } else {
            map_put(map_put(ptr_m, concat("ls3:", d0), rv), concat("lb8:", d0), cons(rv, 0))
        }
    } else if ((op == "l.sar") &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
        (head(tail(args)) == vec![sym("imm-i"), 3])) {
        let u = ptr_m.get(concat("ub8v:", xa_air_v_op_arg1(head(args))));
        if u.is_none() {
            ptr_m
        } else {
            map_put(ptr_m, concat("ubv:", d0), u)
        }
    } else if (((op == "l.add") || (op == "l.sub")) && pairp(args) && pairp(tail(args))) {
        let a0 = head(args);
        let a1 = head(tail(args));
        let sub_p = (op == "l.sub");
        let v0 = (if (al_eq(xa_air_v_op_tag(a0), sym("var")) && al_eq(xa_air_v_op_tag(a1), sym("imm-i"))) { cons(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1)) } else { (if ((!al_truthy(&(sub_p))) &&
            al_eq(xa_air_v_op_tag(a1), sym("var")) &&
            al_eq(xa_air_v_op_tag(a0), sym("imm-i"))) { cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0)) } else { None }) });
        if (v0.is_none() ||
            (!al_truthy(&(xa_air_opt_kb_word_p(tail(v0))))) ||
            (tail(v0) == -9223372036854775808)) {
            ptr_m
        } else {
            let bn = head(v0);
            let d = (if al_truthy(&(sub_p)) { (0 - tail(v0)) } else { tail(v0) });
            let p1 = (if ((d >= 1) && (d <= 64)) { map_put(ptr_m, concat("ak:", d0), cons(bn, d)) } else { ptr_m });
            let lv = ptr_m.get(concat("lv:", bn));
            let ls3 = ptr_m.get(concat("ls3:", bn));
            let ub = ptr_m.get(concat("ubv:", bn));
            let p2 = if ((!lv.is_none()) && (d >= -64) && (d <= 0)) {
                map_put(p1, concat("lb:", d0), cons(lv, (0 - d)))
            } else {
                p1
            };
            let p3 = if ((!ls3.is_none()) && (d >= -512) && (d <= 0) && (al_mod(d, 8) == 0)) {
                map_put(p2, concat("lb8:", d0), cons(ls3, al_div((0 - d), 8)))
            } else {
                p2
            };
            if ((!ub.is_none()) && (d >= 1) && (d < tail(ub))) {
                map_put(p3, concat("ubv:", d0), cons(head(ub), (tail(ub) - d)))
            } else {
                p3
            }
        }
    } else {
        ptr_m
    }
}

/// True when `(l.ult a0 a1)` is mathematically guaranteed by dominating `ul:`/`um:` or derived-bound `ubv:` in `ptr-m`.
pub fn xa_air_opt_dp_eval_rel_ult(a0: Val, a1: Val, ptr_m: Val) -> Val {
    if (ptr_m.len() > 0) {
        if al_eq(xa_air_v_op_tag(a0), sym("var")) {
            if al_eq(xa_air_v_op_tag(a1), sym("var")) {
                {
                    let ia = xa_air_v_op_arg1(a0);
                    let lb = xa_air_v_op_arg1(a1);
                    if ptr_m.contains_key(concat("ul:", concat(ia, concat(":", lb)))) {
                        true
                    } else {
                        al_or(
                            {
                                let lv = ptr_m.get(concat("lv:", lb));
                                let ub = ptr_m.get(concat("ubv:", ia));
                                ((!lv.is_none()) && ((!ub.is_none()) && ((lv == head(ub)) && (tail(ub) >= 1))))
                            },
                            || {
                                let ak = ptr_m.get(concat("ak:", ia));
                                if (!ak.is_none()) {
                                    {
                                        let mk = ptr_m.get(concat("um:", concat(head(ak), concat(":", lb))));
                                        (numberp(mk) && (tail(ak) <= mk))
                                    }
                                } else {
                                    None
                                }
                            }
                        )
                    }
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

/// True when `blocks` contains a `call.rt` to `rt_fbip_*_vec_set` (skip unboxing before PTW rewrites vector sets).
// local
fn xa_air_uiv2_has_fbip_vec_p(blocks: Vec<Val>, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        None
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blocks, b));
        if al_truthy(&(xa_air_cs_has_fbip_p(iv, 0, iv.len()))) {
            true
        } else {
            xa_air_uiv2_has_fbip_vec_p(blocks, al_wrap((b + 1)), nb)
        }
    }
}

/// Collect all incoming `(pred-bid . arg-op)` edges targeting `(hname, pos)` across `blocks`.
pub fn xa_air_uiv2_edges(blocks: Vec<Val>, b: i64, nb: i64, hname: Val, pos: i64, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blocks, b));
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        xa_air_uiv2_edges(blocks, al_wrap((b + 1)), nb, hname, pos, xa_air_uiv2_edges_ops(tas, b, hname, pos, acc))
    }
}

/// Appends `(b . arg)` entries from terminator operands `ops` targeting `(hname, pos)`.
// local
fn xa_air_uiv2_edges_ops(ops: Val, b: i64, hname: Val, pos: i64, acc: Val) -> Val {
    if ops.is_none() {
        acc
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(op).to_string() == hname)) {
            let ea = xa_air_v_op_arg2(op);
            xa_air_uiv2_edges_ops(tail(ops), b, hname, pos, (if (pos < xa_list_len(ea)) { cons(cons(b, nth(pos, ea)), acc) } else { acc }))
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_uiv2_edges_ops(cons(nth(2, op), tail(ops)), b, hname, pos, acc)
        } else {
            xa_air_uiv2_edges_ops(tail(ops), b, hname, pos, acc)
        }
    }
}

/// True when `vbits` (result of `l.val.bits p`) feeds `l.sar 3`, `l.add`/`l.sub`, or signed/eq comparison in `bks`.
// local
fn xa_air_uiv2_vbits_pays_p(vbits: Val, bks: Val, blocks: Vec<Val>) -> Val {
    if bks.is_none() {
        None
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blocks, head(bks)));
        if al_truthy(&(xa_air_uiv2_vbits_pays_is(iv, 0, iv.len(), vbits))) {
            true
        } else {
            xa_air_uiv2_vbits_pays_p(vbits, tail(bks), blocks)
        }
    }
}

/// Checks whether `vbits` feeds an untaggable shift, add/sub, or comparison inside instruction vector `iv`.
// local
fn xa_air_uiv2_vbits_pays_is(iv: Vec<Val>, i: i64, n: i64, vbits: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let as_ = xa_air_inst_args(ins);
        let hit = (
            pairp(as_) &&
            (
                pairp(tail(as_)) &&
                (
                    (
                        (op == "l.sar") &&
                        ((nth(0, as_) == vec![sym("var"), vbits]) && (nth(1, as_) == vec![sym("imm-i"), 3]))
                    ) ||
                    (
                        (
                            ((op == "l.add") || (op == "l.sub")) &&
                            ((nth(0, as_) == vec![sym("var"), vbits]) || (nth(1, as_) == vec![sym("var"), vbits]))
                        ) ||
                        (
                            (
                                (op == "l.eq") ||
                                ((op == "l.ne") || ((op == "l.lt") || ((op == "l.le") || ((op == "l.gt") || (op == "l.ge")))))
                            ) &&
                            ((nth(0, as_) == vec![sym("var"), vbits]) || (nth(1, as_) == vec![sym("var"), vbits]))
                        )
                    )
                )
            )
        );
        if al_truthy(&(hit)) {
            true
        } else {
            xa_air_uiv2_vbits_pays_is(iv, al_wrap((i + 1)), n, vbits)
        }
    }
}

/// Check `p`'s uses across `blocks`: rejects hot-loop non-`l.val.bits` uses (except edges to `cand-pos-m` of `hname`).
/// Returns `(has-any-vbits . has-val-use-anywhere)` or nil.
// local
fn xa_air_uiv2_chk_uses(p: Val, hbid: i64, hname: Val, pos: i64, body_set: Val, blocks: Vec<Val>, b: i64, nb: i64, cand_pos_m: Val, has_vb: Val, any_val: Val) -> Val {
    if (b >= nb) {
        cons(has_vb, any_val)
    } else {
        let blk = al_vec_ref(blocks, b);
        let in_lp = body_set.contains_key(b);
        let cold_p = al_or(
            xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"),
            || xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "pwf-cold")
        );
        let iv = xa_air_blk_insts(blk);
        let ir = xa_air_uiv2_chk_is(iv, 0, iv.len(), p, in_lp, cold_p, has_vb, any_val);
        if ir.is_none() {
            None
        } else {
            let tm = xa_air_blk_term(blk);
            let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
            let tr = xa_air_uiv2_chk_tm(tas, p, hname, pos, in_lp, cold_p, cand_pos_m, tail(ir));
            if tr.is_none() {
                None
            } else {
                xa_air_uiv2_chk_uses(p, hbid, hname, pos, body_set, blocks, al_wrap((b + 1)), nb, cand_pos_m, head(ir), tail(tr))
            }
        }
    }
}

/// Validates uses of `p` inside one block's instructions, rejecting hot-loop non-`l.val.bits` and pinned uses.
// local
fn xa_air_uiv2_chk_is(iv: Vec<Val>, i: i64, n: i64, p: Val, in_lp: Val, cold_p: Val, has_vb: Val, any_val: Val) -> Val {
    if (i >= n) {
        cons(has_vb, any_val)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let as_ = xa_air_inst_args(ins);
        if (!(al_truthy(&(xa_air_uiv2_ops_has_p(as_, p))))) {
            xa_air_uiv2_chk_is(iv, al_wrap((i + 1)), n, p, in_lp, cold_p, has_vb, any_val)
        } else if al_truthy(&(xa_air_r1_pinned_inst_p(ins))) {
            None
        } else if ((op == "l.val.bits") &&
            pairp(as_) &&
            tail(as_).is_none() &&
            (head(as_) == vec![sym("var"), p])) {
            xa_air_uiv2_chk_is(iv, al_wrap((i + 1)), n, p, in_lp, cold_p, true, any_val)
        } else if (al_truthy(&(in_lp)) && (!al_truthy(&(cold_p)))) {
            None
        } else {
            xa_air_uiv2_chk_is(iv, al_wrap((i + 1)), n, p, in_lp, cold_p, has_vb, true)
        }
    }
}

/// Validates uses of `p` inside one block's terminator, allowing self/partner header edges and exit uses.
// local
fn xa_air_uiv2_chk_tm(ops: Val, p: Val, hname: Val, pos: i64, in_lp: Val, cold_p: Val, cand_pos_m: Val, any_val: Val) -> Val {
    if ops.is_none() {
        cons(true, any_val)
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(op).to_string() == hname)) {
            let er = xa_air_uiv2_chk_bref(xa_air_v_op_arg2(op), 0, p, pos, in_lp, cold_p, cand_pos_m, any_val);
            if er.is_none() {
                None
            } else {
                xa_air_uiv2_chk_tm(tail(ops), p, hname, pos, in_lp, cold_p, cand_pos_m, tail(er))
            }
        } else if al_eq(tg, sym("blk-ref")) {
            if al_truthy(&(xa_air_uiv2_ops_has_p(xa_air_v_op_arg2(op), p))) {
                if (al_truthy(&(in_lp)) && (!al_truthy(&(cold_p)))) {
                    None
                } else {
                    xa_air_uiv2_chk_tm(tail(ops), p, hname, pos, in_lp, cold_p, cand_pos_m, true)
                }
            } else {
                xa_air_uiv2_chk_tm(tail(ops), p, hname, pos, in_lp, cold_p, cand_pos_m, any_val)
            }
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_uiv2_chk_tm(cons(nth(2, op), tail(ops)), p, hname, pos, in_lp, cold_p, cand_pos_m, any_val)
        } else if (al_eq(tg, sym("var")) && (xa_air_v_op_arg1(op) == p)) {
            if (al_truthy(&(in_lp)) && (!al_truthy(&(cold_p)))) {
                None
            } else {
                xa_air_uiv2_chk_tm(tail(ops), p, hname, pos, in_lp, cold_p, cand_pos_m, true)
            }
        } else {
            xa_air_uiv2_chk_tm(tail(ops), p, hname, pos, in_lp, cold_p, cand_pos_m, any_val)
        }
    }
}

/// Checks header-edge argument list `ea` for direct uses of `p` targeting non-candidate slots.
// local
fn xa_air_uiv2_chk_bref(ea: Val, j: i64, p: Val, pos: i64, in_lp: Val, cold_p: Val, cand_pos_m: Val, any_val: Val) -> Val {
    if ea.is_none() {
        cons(true, any_val)
    } else {
        let a = head(ea);
        if (!(al_eq(xa_air_v_op_tag(a), sym("var")) && (xa_air_v_op_arg1(a) == p))) {
            xa_air_uiv2_chk_bref(tail(ea), al_wrap((j + 1)), p, pos, in_lp, cold_p, cand_pos_m, any_val)
        } else if ((j == pos) || cand_pos_m.contains_key(j)) {
            xa_air_uiv2_chk_bref(tail(ea), al_wrap((j + 1)), p, pos, in_lp, cold_p, cand_pos_m, any_val)
        } else if (al_truthy(&(in_lp)) && (!al_truthy(&(cold_p)))) {
            None
        } else {
            xa_air_uiv2_chk_bref(tail(ea), al_wrap((j + 1)), p, pos, in_lp, cold_p, cand_pos_m, true)
        }
    }
}

/// Tail-recursively returns true when operand list `ops` references SSA variable `v`.
// local
fn xa_air_uiv2_ops_has_p(ops: Val, v: Val) -> Val {
    if ops.is_none() {
        None
    } else if (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) && (xa_air_v_op_arg1(head(ops)) == v)) {
        true
    } else if al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")) {
        xa_air_uiv2_ops_has_p(xa_append_fast(xa_air_v_op_arg2(head(ops)), tail(ops)), v)
    } else if al_eq(xa_air_v_op_tag(head(ops)), sym("sw-arm")) {
        xa_air_uiv2_ops_has_p(cons(nth(2, head(ops)), tail(ops)), v)
    } else {
        xa_air_uiv2_ops_has_p(tail(ops), v)
    }
}

/// Extracts `(src-bid . arg[pos])` pairs from precomputed `xa-air-sroa-inc-src` edge list in O(deg_in).
pub fn xa_air_sroa_inc_pos(es: Val, pos: i64, acc: Val) -> Val {
    if es.is_none() {
        acc
    } else {
        let e = head(es);
        xa_air_sroa_inc_pos(tail(es), pos, (if (pos < xa_list_len(tail(e))) { cons(cons(head(e), nth(pos, tail(e))), acc) } else { acc }))
    }
}

/// Select all profitable `val (fix)` params of header `hbid` (recording proven `fit60` range flag in element 3).
// local
fn xa_air_uiv2_pick_params(ps: Val, j: i64, hbid: i64, hname: Val, body_set: Val, all_ks: Val, blocks: Val, nb: Val, valtbl: Val, frefs: Val, cand_m: Val, inc_m: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let pfs = xa_air_v_param_facts(p);
        let ok0 = if (xa_air_v_param_type(p).to_string() == "val") {
            if al_truthy(&(xa_air_v_has_fact_p(pfs, "fix"))) {
                (
                    (!frefs.contains_key(pn)) &&
                    (
                        (!(valtbl.contains_key(concat("uiv2_", pn)))) &&
                        (!(valtbl.contains_key(concat("uiv2s_", pn))))
                    )
                )
            } else {
                None
            }
        } else {
            None
        };
        let eds = (if al_truthy(&(ok0)) { xa_air_sroa_inc_pos(inc_m.get(hname), j, None) } else { None });
        let ok1 = if al_truthy(&(ok0)) {
            if pairp(eds) {
                (if pairp(tail(eds)) { xa_air_uiv2_eds_vars_p(eds) } else { None })
            } else {
                None
            }
        } else {
            None
        };
        let ur = if al_truthy(&(ok1)) {
            xa_air_uiv2_chk_uses(pn, hbid, hname, j, body_set, blocks, 0, nb, cand_m, None, None)
        } else {
            None
        };
        let vb_nm = if (pairp(ur) && al_truthy(&(head(ur)))) {
            xa_air_uiv2_find_vbits_body(all_ks, blocks, pn)
        } else {
            None
        };
        let pays = (if (!vb_nm.is_none()) { xa_air_uiv2_vbits_pays_p(vb_nm, all_ks, blocks) } else { None });
        let rg = (if al_truthy(&(pays)) { xa_air_opt_kb_param_rng(pfs) } else { None });
        let f60 = (pairp(rg) && ((head(rg) >= -288230376151711744) && (tail(rg) <= 288230376151711743)));
        xa_air_uiv2_pick_params(tail(ps), al_wrap((j + 1)), hbid, hname, body_set, all_ks, blocks, nb, valtbl, frefs, cand_m, inc_m, (if al_truthy(&(pays)) { cons(vec![j, pn, tail(ur), f60], acc) } else { acc }))
    }
}

/// Returns true when every incoming edge argument in `eds` is a `'var` operand.
// local
fn xa_air_uiv2_eds_vars_p(eds: Val) -> Val {
    if eds.is_none() {
        true
    } else if (!(al_eq(xa_air_v_op_tag(tail(head(eds))), sym("var")))) {
        None
    } else {
        xa_air_uiv2_eds_vars_p(tail(eds))
    }
}

/// Finds the first `(l.val.bits p)` destination name across blocks `bks`.
// local
fn xa_air_uiv2_find_vbits_body(bks: Val, blocks: Vec<Val>, p: Val) -> Val {
    if bks.is_none() {
        None
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blocks, head(bks)));
        let r = xa_air_uiv_find_vbits(iv, 0, iv.len(), p);
        if (!r.is_none()) {
            r
        } else {
            xa_air_uiv2_find_vbits_body(tail(bks), blocks, p)
        }
    }
}

/// Collects parameter slot indices of eligible `val (fix)` header params not referenced in facts.
// local
fn xa_air_uiv2_cand_pos(ps: Val, j: i64, frefs: Val, valtbl: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let ok = if (xa_air_v_param_type(p).to_string() == "val") {
            if al_truthy(&(xa_air_v_has_fact_p(xa_air_v_param_facts(p), "fix"))) {
                (
                    (!frefs.contains_key(pn)) &&
                    (
                        (!(valtbl.contains_key(concat("uiv2_", pn)))) &&
                        (!(valtbl.contains_key(concat("uiv2s_", pn))))
                    )
                )
            } else {
                None
            }
        } else {
            None
        };
        xa_air_uiv2_cand_pos(tail(ps), al_wrap((j + 1)), frefs, valtbl, (if al_truthy(&(ok)) { map_put(m, j, true) } else { m }))
    }
}

/// Rewrites all incoming edges targeting `hname` to pass untagged `i64` values and records edge pre-insts.
// local
fn xa_air_uiv2_rw_edges(blocks: Vec<Val>, b: i64, nb: i64, hname: Val, sel_pos: Val, sel_nm: Val, valtbl: Val, idom: Val, tid: i64, add_m: Val, tm_m: Val) -> Val {
    if (b >= nb) {
        vec![add_m, tm_m, tid]
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        if tm.is_none() {
            xa_air_uiv2_rw_edges(blocks, al_wrap((b + 1)), nb, hname, sel_pos, sel_nm, valtbl, idom, tid, add_m, tm_m)
        } else {
            let r = xa_air_uiv2_rw_tops(xa_air_term_args(tm), b, hname, sel_pos, sel_nm, valtbl, blocks, idom, tid, None, None, None);
            xa_air_uiv2_rw_edges(blocks, al_wrap((b + 1)), nb, hname, sel_pos, sel_nm, valtbl, idom, nth(2, r), (if (nth(1, r)).is_none() { add_m } else { map_put(add_m, b, reverse(nth(1, r))) }), if al_truthy(&(nth(3, r))) {
                map_put(tm_m, b, xa_air_mk_term(xa_air_term_op(tm), nth(0, r), xa_air_term_src(tm), xa_air_term_attrs(tm)))
            } else {
                tm_m
            })
        }
    }
}

/// Rewrites one `blk-ref` targeting `hname`, emitting edge untag instructions into `adds`.
// local
fn xa_air_uiv2_rw_bref(op: Val, b: i64, hname: Val, sel_pos: Val, sel_nm: Val, valtbl: Val, blocks: Val, idom: Val, tid: i64, adds: Val) -> Val {
    if (al_eq(xa_air_v_op_tag(op), sym("blk-ref")) && (xa_air_v_op_arg1(op).to_string() == hname)) {
        let r = xa_air_uiv2_rw_ea(xa_air_v_op_arg2(op), 0, b, sel_pos, sel_nm, valtbl, blocks, idom, tid, None, adds);
        vec![vec![sym("blk-ref"), xa_air_v_op_arg1(op), nth(0, r)], nth(1, r), nth(2, r), true]
    } else {
        vec![op, adds, tid, None]
    }
}

/// Rewrites all `blk-ref` and `sw-arm` terminator operands targeting `hname` for block `b`.
// local
fn xa_air_uiv2_rw_tops(ops: Val, b: i64, hname: Val, sel_pos: Val, sel_nm: Val, valtbl: Val, blocks: Val, idom: Val, tid: i64, acc: Val, adds: Val, chg: Val) -> Val {
    if ops.is_none() {
        vec![reverse(acc), adds, tid, chg]
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if al_eq(tg, sym("blk-ref")) {
            let r = xa_air_uiv2_rw_bref(op, b, hname, sel_pos, sel_nm, valtbl, blocks, idom, tid, adds);
            xa_air_uiv2_rw_tops(tail(ops), b, hname, sel_pos, sel_nm, valtbl, blocks, idom, nth(2, r), cons(nth(0, r), acc), nth(1, r), (if al_truthy(&(chg)) { chg } else { nth(3, r) }))
        } else if al_eq(tg, sym("sw-arm")) {
            let r = xa_air_uiv2_rw_bref(nth(2, op), b, hname, sel_pos, sel_nm, valtbl, blocks, idom, tid, adds);
            xa_air_uiv2_rw_tops(tail(ops), b, hname, sel_pos, sel_nm, valtbl, blocks, idom, nth(2, r), cons(vec![sym("sw-arm"), nth(1, op), nth(0, r)], acc), nth(1, r), (if al_truthy(&(chg)) { chg } else { nth(3, r) }))
        } else {
            xa_air_uiv2_rw_tops(tail(ops), b, hname, sel_pos, sel_nm, valtbl, blocks, idom, tid, cons(op, acc), adds, chg)
        }
    }
}

/// Rewrites one edge's argument list, bypassing `(l.fix.word w)` when dominating `b` or reusing existing `l.sar 3`.
// local
fn xa_air_uiv2_rw_ea(ea: Val, j: i64, b: i64, sel_pos: Val, sel_nm: Val, valtbl: Val, blocks: Val, idom: Val, tid: i64, acc: Val, adds: Val) -> Val {
    if ea.is_none() {
        vec![reverse(acc), adds, tid]
    } else {
        let a = head(ea);
        let sp = sel_pos.get(j);
        if sp.is_none() {
            xa_air_uiv2_rw_ea(tail(ea), al_wrap((j + 1)), b, sel_pos, sel_nm, valtbl, blocks, idom, tid, cons(a, acc), adds)
        } else {
            let av = xa_air_v_op_arg1(a);
            let hit_u = sel_nm.get(av);
            if (!hit_u.is_none()) {
                xa_air_uiv2_rw_ea(tail(ea), al_wrap((j + 1)), b, sel_pos, sel_nm, valtbl, blocks, idom, tid, cons(vec![sym("var"), hit_u], acc), adds)
            } else {
                let iv = xa_air_blk_insts(al_vec_ref(blocks, b));
                let ni = iv.len();
                let fw = xa_air_uiv2_fixword_src(av, b, valtbl, blocks, idom);
                let vb = if fw.is_none() {
                    if al_eq(xa_air_v_op_tag(a), sym("var")) {
                        xa_air_uiv_find_vbits(iv, 0, ni, av)
                    } else {
                        None
                    }
                } else {
                    fw
                };
                let hs = (if vb.is_none() { None } else { xa_air_uiv2_find_sar3(iv, 0, ni, vb) });
                if (!hs.is_none()) {
                    xa_air_uiv2_rw_ea(tail(ea), al_wrap((j + 1)), b, sel_pos, sel_nm, valtbl, blocks, idom, tid, cons(vec![sym("var"), hs], acc), adds)
                } else if (!vb.is_none()) {
                    let fr = xa_air_opt_fresh_var("uiv2e_", tid, valtbl);
                    let un = head(fr);
                    let i1 = xa_air_mk_inst(
                        vec![vec![un, "i64"]],
                        "l.sar",
                        vec![vec![sym("var"), vb], vec![sym("imm-i"), 3]],
                        None,
                        None,
                        None
                    );
                    xa_air_uiv2_rw_ea(tail(ea), al_wrap((j + 1)), b, sel_pos, sel_nm, valtbl, blocks, idom, tail(fr), cons(vec![sym("var"), un], acc), cons(i1, adds))
                } else {
                    let fr1 = xa_air_opt_fresh_var("uiv2b_", tid, valtbl);
                    let bn = head(fr1);
                    let fr2 = xa_air_opt_fresh_var("uiv2e_", tail(fr1), valtbl);
                    let un = head(fr2);
                    let i1 = xa_air_mk_inst(vec![vec![bn, "i64"]], "l.val.bits", vec![a], None, None, None);
                    let i2 = xa_air_mk_inst(
                        vec![vec![un, "i64"]],
                        "l.sar",
                        vec![vec![sym("var"), bn], vec![sym("imm-i"), 3]],
                        None,
                        None,
                        None
                    );
                    xa_air_uiv2_rw_ea(tail(ea), al_wrap((j + 1)), b, sel_pos, sel_nm, valtbl, blocks, idom, tail(fr2), cons(vec![sym("var"), un], acc), cons(i2, cons(i1, adds)))
                }
            }
        }
    }
}

/// Rewrite header params, prepend `l.shl`, drop `(l.val.bits p)` into `subst`, materialize `val` re-tags ONLY inside
/// exit/cold blocks that actually use `p` directly (never in the hot loop header!), and hoist invariant `l.val.bits(fix)` in `H`.
// local
fn xa_air_uiv2_apply_hdr(fn_: Val, blocks: Vec<Val>, hbid: i64, hname: Val, body_ks: Val, sel: Val, valtbl: Val, idom: Val, f60_m: Val) -> Val {
    let nb = blocks.len();
    let sm = xa_air_uiv2_build_sel(sel, HashMap::new(), HashMap::new(), HashMap::new(), None, f60_m);
    let sel_pos = nth(0, sm);
    let sel_nm = nth(1, sm);
    let shl_by_p = nth(2, sm);
    let prep = nth(3, sm);
    let f60_1 = nth(4, sm);
    let er = xa_air_uiv2_rw_edges(blocks, 0, nb, hname, sel_pos, sel_nm, valtbl, idom, 0, HashMap::new(), HashMap::new());
    let add_m0 = nth(0, er);
    let tm_m = nth(1, er);
    let tid0 = nth(2, er);
    let pre_b = idom.get(hbid);
    let hiv = xa_air_blk_insts(al_vec_ref(blocks, hbid));
    let hr = if ((!body_ks.is_none()) && (!pre_b.is_none()) && (!(pre_b == hbid))) {
        xa_air_uiv2_hoist_inv_fix(hiv, 0, hiv.len(), pre_b, hbid, valtbl, idom, shl_by_p, tid0, None, HashMap::new(), HashMap::new())
    } else {
        vec![None, HashMap::new(), HashMap::new(), tid0]
    };
    let add_m = if (nth(0, hr)).is_none() {
        add_m0
    } else {
        map_put(add_m0, pre_b, xa_append_fast(add_m0.get(pre_b), reverse(nth(0, hr))))
    };
    let br = xa_air_uiv2_rw_blks(blocks, 0, nb, hbid, sel_pos, sel_nm, shl_by_p, prep, add_m, tm_m, valtbl, nth(3, hr), nth(1, hr), None);
    let bv0 = head(br);
    let sub = tail(br);
    let bv = (if (sub.len() == 0) { bv0 } else { xa_air_opt_apply_subst_blks(bv0, 0, nb, sub, None) });
    cons(xa_air_opt_rebuild_fn_bi(fn_, bv, xa_air_fn_blkidx(fn_)), f60_1)
}

/// Hoists loop-invariant `(l.val.bits q)` (`q` a dominating `val (fix)`) from `H` to `pre-b` for cmp untagging.
// local
fn xa_air_uiv2_hoist_inv_fix(iv: Vec<Val>, i: i64, n: i64, pre_b: i64, hbid: i64, valtbl: Val, idom: Val, shl_by_p: Val, tid: i64, adds: Val, sub: Val, qseen: Val) -> Val {
    if (i >= n) {
        vec![adds, sub, qseen, tid]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let ok = (
            (op == "l.val.bits") &&
            (
                pairp(ds) &&
                (
                    tail(ds).is_none() &&
                    (
                        pairp(as_) &&
                        (
                            tail(as_).is_none() &&
                            (
                                al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
                                (!shl_by_p.contains_key(xa_air_v_op_arg1(head(as_))))
                            )
                        )
                    )
                )
            )
        );
        if (!al_truthy(&(ok))) {
            xa_air_uiv2_hoist_inv_fix(iv, al_wrap((i + 1)), n, pre_b, hbid, valtbl, idom, shl_by_p, tid, adds, sub, qseen)
        } else {
            let qn = xa_air_v_op_arg1(head(as_));
            let dn = xa_air_v_dst_name(head(ds));
            let prev = qseen.get(qn);
            if (!prev.is_none()) {
                xa_air_uiv2_hoist_inv_fix(iv, al_wrap((i + 1)), n, pre_b, hbid, valtbl, idom, shl_by_p, tid, adds, map_put(sub, dn, vec![sym("var"), prev]), qseen)
            } else {
                let qfs = xa_air_v_val_facts(qn, valtbl);
                let qe = xa_air_v_val_entry(qn, valtbl);
                let qdef = (if pairp(qe) { nth(3, qe) } else { None });
                let inv = if al_truthy(&(xa_air_v_has_fact_p(qfs, "fix"))) {
                    if numberp(qdef) {
                        (if (!(qdef == hbid)) { xa_air_v_dom_p(qdef, pre_b, idom) } else { None })
                    } else {
                        None
                    }
                } else {
                    None
                };
                if (!al_truthy(&(inv))) {
                    xa_air_uiv2_hoist_inv_fix(iv, al_wrap((i + 1)), n, pre_b, hbid, valtbl, idom, shl_by_p, tid, adds, sub, qseen)
                } else {
                    let f1 = xa_air_opt_fresh_var("uiv2ib_", tid, valtbl);
                    let bn = head(f1);
                    let f2 = xa_air_opt_fresh_var("uiv2iu_", tail(f1), valtbl);
                    let un = head(f2);
                    let f3 = xa_air_opt_fresh_var("uiv2is_", tail(f2), valtbl);
                    let sn = head(f3);
                    let i1 = xa_air_mk_inst(vec![vec![bn, "i64"]], "l.val.bits", vec![vec![sym("var"), qn]], None, None, None);
                    let i2 = xa_air_mk_inst(
                        vec![vec![un, "i64"]],
                        "l.sar",
                        vec![vec![sym("var"), bn], vec![sym("imm-i"), 3]],
                        None,
                        None,
                        None
                    );
                    let i3 = xa_air_mk_inst(
                        vec![vec![sn, "i64"]],
                        "l.shl",
                        vec![vec![sym("var"), un], vec![sym("imm-i"), 3]],
                        None,
                        None,
                        None
                    );
                    xa_air_uiv2_hoist_inv_fix(iv, al_wrap((i + 1)), n, pre_b, hbid, valtbl, idom, shl_by_p, tail(f3), cons(i3, cons(i2, cons(i1, adds))), map_put(sub, dn, vec![sym("var"), sn]), map_put(qseen, qn, sn))
                }
            }
        }
    }
}

/// Builds parameter-rewrite tables, header `l.shl` pre-instructions, and proven `fit60` seeds for `sel`.
// local
fn xa_air_uiv2_build_sel(sel: Val, pos_m: Val, nm_m: Val, shl_m: Val, prep: Val, f60_m: Val) -> Val {
    if sel.is_none() {
        vec![pos_m, nm_m, shl_m, reverse(prep), f60_m]
    } else {
        let it = head(sel);
        let pos = nth(0, it);
        let pn = nth(1, it);
        let is60 = nth(3, it);
        let un = concat("uiv2_", pn);
        let sn = concat("uiv2s_", pn);
        let i1 = xa_air_mk_inst(
            vec![vec![sn, "i64"]],
            "l.shl",
            vec![vec![sym("var"), un], vec![sym("imm-i"), 3]],
            None,
            None,
            None
        );
        xa_air_uiv2_build_sel(tail(sel), map_put(pos_m, pos, cons(pn, un)), map_put(nm_m, pn, un), map_put(shl_m, pn, sn), cons(i1, prep), (if al_truthy(&(is60)) { map_put(f60_m, un, true) } else { f60_m }))
    }
}

/// Replaces selected `val (fix)` parameters in header parameter list `ps` with unboxed `i64` params.
// local
fn xa_air_uiv2_rw_ps(ps: Val, j: i64, sel_pos: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let sp = sel_pos.get(j);
        xa_air_uiv2_rw_ps(tail(ps), al_wrap((j + 1)), sel_pos, cons((if sp.is_none() { head(ps) } else { vec![tail(sp), "i64", None] }), acc))
    }
}

/// Insert `adds` at end of `insts`, keeping any trailing `b1` compare at the very end for x86-64 `cmp; jcc` fusion.
// local
fn xa_air_uiv2_append_adds(insts: Val, adds: Val) -> Val {
    if (adds.is_none() || insts.is_none()) {
        xa_append_fast(insts, adds)
    } else {
        let rev = reverse(insts);
        let last = head(rev);
        let ds = xa_air_inst_dsts(last);
        if (pairp(ds) && tail(ds).is_none() && (xa_air_v_dst_type(head(ds)).to_string() == "b1")) {
            xa_append_fast(reverse(tail(rev)), xa_append_fast(adds, vec![last]))
        } else {
            xa_append_fast(insts, adds)
        }
    }
}

/// Materialize `(l.fix.word (l.shl uiv2_p 3))` locally at the top of an exit/cold block `b` for each unboxed `p` used there.
// local
fn xa_air_uiv2_blk_mat(pks: Val, sel_nm: Val, insts: Val, tm: Val, valtbl: Val, tid: i64, prep: Val, lsub: Val) -> Val {
    if pks.is_none() {
        vec![reverse(prep), lsub, tid]
    } else {
        let pn = head(pks);
        let used = al_or(
            xa_air_uiv2_ilist_has_p(insts, pn),
            || (if (!tm.is_none()) { xa_air_uiv2_ops_has_p(xa_air_term_args(tm), pn) } else { None })
        );
        if (!al_truthy(&(used))) {
            xa_air_uiv2_blk_mat(tail(pks), sel_nm, insts, tm, valtbl, tid, prep, lsub)
        } else {
            let un = sel_nm.get(pn);
            let f1 = xa_air_opt_fresh_var("uiv2xs_", tid, valtbl);
            let sn = head(f1);
            let f2 = xa_air_opt_fresh_var("uiv2xv_", tail(f1), valtbl);
            let vn = head(f2);
            let i1 = xa_air_mk_inst(
                vec![vec![sn, "i64"]],
                "l.shl",
                vec![vec![sym("var"), un], vec![sym("imm-i"), 3]],
                None,
                None,
                None
            );
            let i2 = xa_air_mk_inst(
                vec![vec![vn, "val"]],
                "l.fix.word",
                vec![vec![sym("var"), sn]],
                None,
                None,
                vec![vec!["tag0", true]]
            );
            xa_air_uiv2_blk_mat(tail(pks), sel_nm, insts, tm, valtbl, tail(f2), cons(i2, cons(i1, prep)), map_put(lsub, pn, vec![sym("var"), vn]))
        }
    }
}

/// Returns true when any instruction in list `insts` references SSA variable `v`.
// local
fn xa_air_uiv2_ilist_has_p(insts: Val, v: Val) -> Val {
    if insts.is_none() {
        None
    } else if al_truthy(&(xa_air_uiv2_ops_has_p(xa_air_inst_args(head(insts)), v))) {
        true
    } else {
        xa_air_uiv2_ilist_has_p(tail(insts), v)
    }
}

/// Applies local substitution map `lsub` to every instruction in list `insts`.
// local
fn xa_air_uiv2_subst_ilist(insts: Val, lsub: Val, acc: Val) -> Val {
    if insts.is_none() {
        reverse(acc)
    } else {
        xa_air_uiv2_subst_ilist(tail(insts), lsub, cons(xa_air_opt_subst_inst(head(insts), lsub), acc))
    }
}

/// Rewrites all blocks with unboxed header params, stripped `l.val.bits`, edge adds, and exit re-tags.
// local
fn xa_air_uiv2_rw_blks(blocks: Vec<Val>, b: i64, nb: i64, hbid: i64, sel_pos: Val, sel_nm: Val, shl_by_p: Val, prep: Val, add_m: Val, tm_m: Val, valtbl: Val, tid: i64, sub: Val, acc: Val) -> Val {
    if (b >= nb) {
        cons(xa_air_list_to_vec(reverse(acc)), sub)
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let ir = xa_air_uiv2_strip_vbits(iv, 0, iv.len(), shl_by_p, sub, None);
        let insts0 = head(ir);
        let sub1 = tail(ir);
        let ntm0 = (if tm_m.contains_key(b) { tm_m.get(b) } else { xa_air_blk_term(blk) });
        let mr = xa_air_uiv2_blk_mat(map_keys(sel_nm), sel_nm, insts0, ntm0, valtbl, tid, None, HashMap::new());
        let mprep = nth(0, mr);
        let lsub = nth(1, mr);
        let tid1 = nth(2, mr);
        let insts0b = if (lsub.len() == 0) {
            insts0
        } else {
            xa_air_r1_prepend_list(mprep, xa_air_uiv2_subst_ilist(insts0, lsub, None))
        };
        let ntm = (if (lsub.len() == 0) { ntm0 } else { xa_air_opt_subst_term(ntm0, lsub) });
        let insts1 = (if (b == hbid) { xa_air_r1_prepend_list(prep, insts0b) } else { insts0b });
        let adds = add_m.get(b);
        let insts2 = (if adds.is_none() { insts1 } else { xa_air_uiv2_append_adds(insts1, adds) });
        let nbp = if (b == hbid) {
            xa_air_uiv2_rw_ps(xa_air_blk_params(blk), 0, sel_pos, None)
        } else {
            xa_air_blk_params(blk)
        };
        xa_air_uiv2_rw_blks(blocks, al_wrap((b + 1)), nb, hbid, sel_pos, sel_nm, shl_by_p, prep, add_m, tm_m, valtbl, tid1, sub1, cons(
            xa_air_mk_blk(b, xa_air_blk_name(blk), nbp, xa_air_list_to_vec(insts2), ntm, xa_air_blk_attrs(blk)),
            acc
        ))
    }
}

/// Drops `(l.val.bits p)` instructions for unboxed params and records their replacements in `sub`.
// local
fn xa_air_uiv2_strip_vbits(iv: Vec<Val>, i: i64, n: i64, shl_by_p: Val, sub: Val, acc: Val) -> Val {
    if (i >= n) {
        cons(reverse(acc), sub)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let dn = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        let hit = if ((op == "l.val.bits") &&
                (!dn.is_none()) &&
                pairp(as_) &&
                tail(as_).is_none() &&
                al_eq(xa_air_v_op_tag(head(as_)), sym("var"))) {
            shl_by_p.get(xa_air_v_op_arg1(head(as_)))
        } else {
            None
        };
        if (!hit.is_none()) {
            xa_air_uiv2_strip_vbits(iv, al_wrap((i + 1)), n, shl_by_p, map_put(sub, dn, vec![sym("var"), hit]), acc)
        } else if ((!dn.is_none()) && sub.contains_key(dn)) {
            xa_air_uiv2_strip_vbits(iv, al_wrap((i + 1)), n, shl_by_p, sub, acc)
        } else {
            xa_air_uiv2_strip_vbits(iv, al_wrap((i + 1)), n, shl_by_p, sub, cons(ins, acc))
        }
    }
}

/// Check whether a non-loop join block param `p` (`val`) has ALL incoming edges from `(l.fix.word w)` dominating each pred
/// and ALL uses across `fn` strictly `(l.val.bits p)` (proving `p` is `fix` even when `bw` omitted `(facts fix)`).
// local
fn xa_air_uiv2_join_eds_fw_p(eds: Val, blocks: Val, valtbl: Val, idom: Val) -> Val {
    if eds.is_none() {
        true
    } else if (!(al_eq(xa_air_v_op_tag(tail(head(eds))), sym("var")))) {
        None
    } else if (xa_air_uiv2_fixword_src(xa_air_v_op_arg1(tail(head(eds))), head(head(eds)), valtbl, blocks, idom)).is_none() {
        None
    } else {
        xa_air_uiv2_join_eds_fw_p(tail(eds), blocks, valtbl, idom)
    }
}

/// Picks non-loop `val` join parameters fed strictly by `l.fix.word` and consumed strictly by `l.val.bits`.
// local
fn xa_air_uiv2_pick_join(ps: Val, j: i64, jbid: i64, jname: Val, all_ks: Val, blocks: Val, nb: Val, valtbl: Val, idom: Val, frefs: Val, inc_m: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let ok0 = (
            (xa_air_v_param_type(p).to_string() == "val") &&
            (
                (!frefs.contains_key(pn)) &&
                (
                    (!(valtbl.contains_key(concat("uiv2_", pn)))) &&
                    (!(valtbl.contains_key(concat("uiv2s_", pn))))
                )
            )
        );
        let eds = (if al_truthy(&(ok0)) { xa_air_sroa_inc_pos(inc_m.get(jname), j, None) } else { None });
        let ok1 = if al_truthy(&(ok0)) {
            if pairp(eds) {
                (if pairp(tail(eds)) { xa_air_uiv2_join_eds_fw_p(eds, blocks, valtbl, idom) } else { None })
            } else {
                None
            }
        } else {
            None
        };
        let ur = if al_truthy(&(ok1)) {
            xa_air_uiv2_chk_uses(pn, jbid, jname, j, HashMap::new(), blocks, 0, nb, HashMap::new(), None, None)
        } else {
            None
        };
        let ok2 = if pairp(ur) {
            (if al_truthy(&(head(ur))) { (!al_truthy(&(tail(ur)))) } else { None })
        } else {
            None
        };
        xa_air_uiv2_pick_join(tail(ps), al_wrap((j + 1)), jbid, jname, all_ks, blocks, nb, valtbl, idom, frefs, inc_m, (if al_truthy(&(ok2)) { cons(vec![j, pn, None, None], acc) } else { acc }))
    }
}

/// True when any non-cold block in `bks` contains a GC-capable call (skip `uiv2` when a hot call forces raw-`i64` spills).
// local
fn xa_air_uiv2_body_hot_gc_p(bks: Val, blocks: Vec<Val>) -> Val {
    if bks.is_none() {
        None
    } else {
        let blk = al_vec_ref(blocks, head(bks));
        let ba = xa_air_blk_attrs(blk);
        let cold = al_or(xa_air_v_has_attr_p(ba, "cold"), || xa_air_v_has_attr_p(ba, "pwf-cold"));
        let iv = xa_air_blk_insts(blk);
        if ((!al_truthy(&(cold))) && al_truthy(&(xa_air_uiv2_iv_gc_p(iv, 0, iv.len())))) {
            true
        } else {
            xa_air_uiv2_body_hot_gc_p(tail(bks), blocks)
        }
    }
}

/// Scans one block's instructions for any GC-capable call (`call`, `call.u`, `call.clo`, or GC `call.rt`; excludes `nogc` and `rt_w1d_vec_writable`).
// local
fn xa_air_uiv2_iv_gc_p(iv: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let as_ = xa_air_inst_args(ins);
        let is_call = ((op == "call") || ((op == "call.u") || ((op == "call.clo") || (op == "call.rt"))));
        let nogc_rt = if (op == "call.rt") {
            al_or(
                xa_air_opt_l_dp_nogc_call_p(op, xa_air_inst_attrs(ins)),
                || (
                    pairp(as_) &&
                    (
                        al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
                        (xa_air_v_op_arg1(head(as_)).to_string() == "rt_w1d_vec_writable")
                    )
                )
            )
        } else {
            None
        };
        if (al_truthy(&(is_call)) && (!al_truthy(&(nogc_rt)))) {
            true
        } else {
            xa_air_uiv2_iv_gc_p(iv, al_wrap((i + 1)), n)
        }
    }
}

/// Iterates `xa-air-uiv2-pick-params` to a fixpoint so partner-slot chains (p0 -> p1 -> p2) close cleanly.
// local
fn xa_air_uiv2_pick_fix(bps: Val, h: i64, bn: Val, body_set: Val, all_ks: Val, blocks: Val, nb: i64, valtbl: Val, frefs: Val, cm: Val, only_pos: i64, inc_m: Val) -> Val {
    if (cm.len() == 0) {
        None
    } else {
        let sel = xa_air_uiv2_filter_pos(xa_air_uiv2_pick_params(bps, 0, h, bn, body_set, all_ks, blocks, nb, valtbl, frefs, cm, inc_m, None), only_pos);
        let cm1 = xa_air_uiv2_sel_pos_set(sel, HashMap::new());
        if (sel.is_none() || (cm1.len() == cm.len())) {
            sel
        } else {
            xa_air_uiv2_pick_fix(bps, h, bn, body_set, all_ks, blocks, nb, valtbl, frefs, cm1, only_pos, inc_m)
        }
    }
}

/// Finds the first eligible loop header or fixnum join block in `rpo` and unboxes its selected params.
// local
fn xa_air_uiv2_try_rpo(fn_: Val, rpo: Val, all_ks: Val, blocks: Vec<Val>, preds_m: Val, idom: Val, be_m: Val, valtbl: Val, frefs: Val, inst_tgts: Val, only_pos: i64, f60_m: Val, inc_m: Val) -> Val {
    if rpo.is_none() {
        None
    } else {
        let h = head(rpo);
        let blk = al_vec_ref(blocks, h);
        let bn = xa_air_blk_name(blk).to_string();
        let bes = be_m.get(h);
        let bps = xa_air_blk_params(blk);
        let is_hdr = if (h > 0) {
            if pairp(bes) {
                if pairp(bps) {
                    if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "loop-header"))) {
                        (
                            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) &&
                            (!inst_tgts.contains_key(bn))
                        )
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let is_join = (
            (!al_truthy(&(is_hdr))) &&
            (
                (only_pos < 0) &&
                (
                    (h > 0) &&
                    (
                        bes.is_none() &&
                        (
                            pairp(bps) &&
                            (
                                (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) &&
                                (!inst_tgts.contains_key(bn))
                            )
                        )
                    )
                )
            )
        );
        if al_truthy(&(is_hdr)) {
            let body_set = xa_air_cs_loop_bfs(bes, h, preds_m, map_put(HashMap::new(), h, true));
            let body_ks = map_keys(body_set);
            let hot_gc = xa_air_uiv2_body_hot_gc_p(body_ks, blocks);
            let cm0 = (if al_truthy(&(hot_gc)) { HashMap::new() } else { (if (only_pos >= 0) { map_put(HashMap::new(), only_pos, true) } else { xa_air_uiv2_cand_pos(bps, 0, frefs, valtbl, HashMap::new()) }) });
            let sel = xa_air_uiv2_pick_fix(bps, h, bn, body_set, all_ks, blocks, blocks.len(), valtbl, frefs, cm0, only_pos, inc_m);
            if sel.is_none() {
                xa_air_uiv2_try_rpo(fn_, tail(rpo), all_ks, blocks, preds_m, idom, be_m, valtbl, frefs, inst_tgts, only_pos, f60_m, inc_m)
            } else {
                xa_air_uiv2_apply_hdr(fn_, blocks, h, bn, body_ks, sel, valtbl, idom, f60_m)
            }
        } else if al_truthy(&(is_join)) {
            let sel = xa_air_uiv2_pick_join(bps, 0, h, bn, all_ks, blocks, blocks.len(), valtbl, idom, frefs, inc_m, None);
            if sel.is_none() {
                xa_air_uiv2_try_rpo(fn_, tail(rpo), all_ks, blocks, preds_m, idom, be_m, valtbl, frefs, inst_tgts, only_pos, f60_m, inc_m)
            } else {
                xa_air_uiv2_apply_hdr(fn_, blocks, h, bn, None, sel, valtbl, idom, f60_m)
            }
        } else {
            xa_air_uiv2_try_rpo(fn_, tail(rpo), all_ks, blocks, preds_m, idom, be_m, valtbl, frefs, inst_tgts, only_pos, f60_m, inc_m)
        }
    }
}

/// Filters selected parameter list `sel` to a single slot `only-pos` when non-negative.
// local
fn xa_air_uiv2_filter_pos(sel: Val, only_pos: i64) -> Val {
    if (only_pos < 0) {
        sel
    } else if sel.is_none() {
        None
    } else if (nth(0, head(sel)) == only_pos) {
        vec![head(sel)]
    } else {
        xa_air_uiv2_filter_pos(tail(sel), only_pos)
    }
}

/// Builds a slot-index set from selected parameter tuples `sel`.
// local
fn xa_air_uiv2_sel_pos_set(sel: Val, m: Val) -> Val {
    if sel.is_none() {
        m
    } else {
        xa_air_uiv2_sel_pos_set(tail(sel), map_put(m, nth(0, head(sel)), true))
    }
}

/// Runs up to `rem` unboxing rounds across eligible loop headers and fixnum joins, accumulating `f60-m`.
// local
fn xa_air_uiv2_rounds(fn_: Val, rem: i64, only_pos: i64, f60_m: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    if ((rem <= 0) ||
        (nb < 3) ||
        (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb)))) {
        cons(fn_, f60_m)
    } else {
        let blkidx = xa_air_fn_blkidx(fn_);
        let pri = xa_air_opt_blks_pri(blocks, blkidx);
        let preds_m = nth(0, pri);
        let rpo = nth(1, pri);
        let idom = nth(2, pri);
        if al_truthy(&(xa_air_opt_rpo_has_hcase_p(rpo, blocks))) {
            cons(fn_, f60_m)
        } else {
            let be_m = xa_air_cs_back_edges(rpo, blocks, blkidx, idom, HashMap::new());
            let frefs = xa_air_uiv_fact_refs(
                fn_,
                blocks,
                0,
                nb,
                xa_air_dbp_mark_pfacts(xa_air_fn_params(fn_), HashMap::new())
            );
            let it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
            let inc_m = xa_air_sroa_inc_src(blocks, 0, nb, HashMap::new());
            let hit = xa_air_uiv2_try_rpo(fn_, rpo, rpo, blocks, preds_m, idom, be_m, xa_air_fn_valtbl(fn_), frefs, it, only_pos, f60_m, inc_m);
            if hit.is_none() {
                cons(fn_, f60_m)
            } else {
                xa_air_uiv2_rounds(head(hit), al_wrap((rem - 1)), only_pos, tail(hit))
            }
        }
    }
}

/// Generalized `-O2` `val (fix)` loop-header + fixnum-join unboxing returning `(new-fn . f60-seed)`.
pub fn xa_air_opt_uiv2_fn_ex(fn_: Val) -> Val {
    xa_air_uiv2_rounds(fn_, 10, -1, HashMap::new())
}

/// Unboxes a single `val (fix)` loop-header parameter slot `pos`, returning `(new-fn . f60-seed)`.
pub fn xa_air_opt_uiv2_one_fn_ex(fn_: Val, pos: i64, f60_m: Val) -> Val {
    xa_air_uiv2_rounds(fn_, 1, pos, f60_m)
}

