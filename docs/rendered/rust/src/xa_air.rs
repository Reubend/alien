// [Alien pure view (rust) | 292 fns, 0 structs | 0 effectful]
// effects: pmap=3
// Alien `int` is an exact integer; this Rust view spells it i128 (AlienInt): int arithmetic is checked and
// panics past the i128 range, and an integer literal outside it is a compile error.
pub type AlienInt = i128;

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

/// List of AIR identifiers, names, tokens, or verifier diagnostic messages.
pub type XaAirStrList = Vec<String>;

/// List of AIR integer block IDs or indices.
pub type XaAirIntList = Vec<i64>;

/// String-to-string AIR lookup map alias.
pub type XaAirStrMap = HashMap<String, String>;

/// String-to-integer AIR index map alias (e.g., block-name to block-ID maps).
pub type XaAirIdMap = HashMap<String, i64>;

/// String membership set alias for AIR passes.
pub type XaAirSet = HashMap<String, bool>;

/// Integer membership set alias for AIR CFG and verifier passes.
pub type XaAirIntSet = HashMap<i64, bool>;

/// Pair of fixnum integers for AIR bounds and counts.
pub type XaAirIntPair = (i64, i64);

/// Tagged AIR parse/verify result pair: `(t . val)` on success, `(nil . msg)` on error.
pub type XaAirRes = (Val, Val);

/// Checked unary mapping function type for AIR list transformers.
pub type XaAirMapper<A, B> = Box<dyn Fn(A) -> B>;

/// Wraps a successful AIR parse or verification result in a (t . value) pair.
pub fn xa_air_ok(v: Val) -> XaAirRes {
    cons(true, v)
}

/// Constructs a tagged AIR error result (nil . msg) for uniform failure propagation.
pub fn xa_air_err(msg: Val) -> XaAirRes {
    cons(None, msg)
}

/// Tests whether an AIR result pair represents an error (car is nil).
pub fn xa_air_err_p(res: XaAirRes) -> bool {
    head(res).is_none()
}

/// Converts a Lisp list into a fixed-length vector, handling the empty-list case. Lists of up to 16 elements build the
/// vector with one direct `vec` call: `apply` on the variadic `vec` walks the list twice and allocates twice.
pub fn xa_air_list_to_vec(xs: Vec<Val>) -> Vec<Val> {
    if xs.is_none() {
        vec![]
    } else {
        let t1 = tail(xs);
        if t1.is_none() {
            vec![head(xs)]
        } else {
            let t2 = tail(t1);
            if t2.is_none() {
                vec![head(xs), head(t1)]
            } else {
                let t3 = tail(t2);
                if t3.is_none() {
                    vec![head(xs), head(t1), head(t2)]
                } else {
                    let t4 = tail(t3);
                    if t4.is_none() {
                        vec![head(xs), head(t1), head(t2), head(t3)]
                    } else {
                        let t5 = tail(t4);
                        if t5.is_none() {
                            vec![head(xs), head(t1), head(t2), head(t3), head(t4)]
                        } else {
                            let t6 = tail(t5);
                            if t6.is_none() {
                                vec![head(xs), head(t1), head(t2), head(t3), head(t4), head(t5)]
                            } else {
                                let t7 = tail(t6);
                                if t7.is_none() {
                                    vec![head(xs), head(t1), head(t2), head(t3), head(t4), head(t5), head(t6)]
                                } else if tail(t7).is_none() {
                                    vec![head(xs), head(t1), head(t2), head(t3), head(t4), head(t5), head(t6), head(t7)]
                                } else {
                                    xa_air_list_to_vec_long(xs, tail(t7))
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/// xa-air-list-to-vec for a list of more than 8 elements (`t8`: the cell of its ninth): one direct `vec` call up to 16
/// elements, `apply` beyond.
pub fn xa_air_list_to_vec_long(xs: Vec<Val>, t8: Val) -> Vec<Val> {
    let c1 = tail(xs);
    let c2 = tail(c1);
    let c3 = tail(c2);
    let c4 = tail(c3);
    let c5 = tail(c4);
    let c6 = tail(c5);
    let c7 = tail(c6);
    let t9 = tail(t8);
    if t9.is_none() {
        vec![head(xs), head(c1), head(c2), head(c3), head(c4), head(c5), head(c6), head(c7), head(t8)]
    } else {
        let t10 = tail(t9);
        if t10.is_none() {
            vec![
                head(xs),
                head(c1),
                head(c2),
                head(c3),
                head(c4),
                head(c5),
                head(c6),
                head(c7),
                head(t8),
                head(t9)
            ]
        } else {
            let t11 = tail(t10);
            if t11.is_none() {
                vec![
                    head(xs),
                    head(c1),
                    head(c2),
                    head(c3),
                    head(c4),
                    head(c5),
                    head(c6),
                    head(c7),
                    head(t8),
                    head(t9),
                    head(t10)
                ]
            } else {
                let t12 = tail(t11);
                if t12.is_none() {
                    vec![
                        head(xs),
                        head(c1),
                        head(c2),
                        head(c3),
                        head(c4),
                        head(c5),
                        head(c6),
                        head(c7),
                        head(t8),
                        head(t9),
                        head(t10),
                        head(t11)
                    ]
                } else {
                    let t13 = tail(t12);
                    if t13.is_none() {
                        vec![
                            head(xs),
                            head(c1),
                            head(c2),
                            head(c3),
                            head(c4),
                            head(c5),
                            head(c6),
                            head(c7),
                            head(t8),
                            head(t9),
                            head(t10),
                            head(t11),
                            head(t12)
                        ]
                    } else {
                        let t14 = tail(t13);
                        if t14.is_none() {
                            vec![
                                head(xs),
                                head(c1),
                                head(c2),
                                head(c3),
                                head(c4),
                                head(c5),
                                head(c6),
                                head(c7),
                                head(t8),
                                head(t9),
                                head(t10),
                                head(t11),
                                head(t12),
                                head(t13)
                            ]
                        } else {
                            let t15 = tail(t14);
                            if t15.is_none() {
                                vec![
                                    head(xs),
                                    head(c1),
                                    head(c2),
                                    head(c3),
                                    head(c4),
                                    head(c5),
                                    head(c6),
                                    head(c7),
                                    head(t8),
                                    head(t9),
                                    head(t10),
                                    head(t11),
                                    head(t12),
                                    head(t13),
                                    head(t14)
                                ]
                            } else if tail(t15).is_none() {
                                vec![
                                    head(xs),
                                    head(c1),
                                    head(c2),
                                    head(c3),
                                    head(c4),
                                    head(c5),
                                    head(c6),
                                    head(c7),
                                    head(t8),
                                    head(t9),
                                    head(t10),
                                    head(t11),
                                    head(t12),
                                    head(t13),
                                    head(t14),
                                    head(t15)
                                ]
                            } else {
                                apply(vec, xs)
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Tail-recursively maps a unary function over a list into an accumulator, preserving order.
pub fn xa_air_map_list_loop<A, B>(f: XaAirMapper<A, B>, xs: Vec<A>, acc: Vec<B>) -> Vec<B> {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_air_map_list_loop(f, tail(xs), cons(f(head(xs)), acc))
    }
}

/// Validates that an S-expression is nil-terminated rather than an improper dotted pair.
pub fn xa_air_proper_list_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        xa_air_proper_list_p(tail(xs))
    } else {
        None
    }
}

/// Normalizes a non-empty symbol or string into an AIR identifier string (downcasing strings).
pub fn xa_air_ident_str(x: Val) -> Val {
    if symbolp(x) {
        let s = symbol_to_string(x);
        if (s.len() > 0) {
            s
        } else {
            None
        }
    } else if stringp(x) {
        if (x.len() > 0) {
            string_downcase(x)
        } else {
            None
        }
    } else {
        None
    }
}

/// Extracts a valid SSA value identifier, rejecting empty names and the reserved boolean t.
pub fn xa_air_val_ident_str(x: Val) -> Val {
    let s = xa_air_ident_str(x);
    if (s.is_none() || (s == "t")) {
        None
    } else {
        s
    }
}

/// Formats a symbol name for canonical AIR printing, bar-escaping nil and t so they round-trip.
pub fn xa_air_sym_repr(s: Val) -> String {
    if (!stringp(s)) {
        xa_std_format_sexp(s)
    } else {
        let low = string_downcase(s);
        if ((low == "nil") || (low == "t")) {
            xa_std_sym_bar_esc(s, 0, s.len(), vec!["|"])
        } else {
            xa_std_sym_repr(s)
        }
    }
}

/// Tests whether an ASCII byte code is a valid hexadecimal digit (0-9, a-f, A-F).
pub fn xa_air_hex_char_p(c: i64) -> bool {
    (((c >= 48) && (c <= 57)) || (((c >= 97) && (c <= 102)) || ((c >= 65) && (c <= 70))))
}

/// Tail-recursively checks that all remaining characters from the given index are hex digits.
pub fn xa_air_hex_digits_loop(s: String, i: i64, n: i64) -> bool {
    if (i >= n) {
        true
    } else if al_truthy(&(xa_air_hex_char_p(al_at(s, i)))) {
        xa_air_hex_digits_loop(s, al_wrap((i + 1)), n)
    } else {
        None
    }
}

/// Recognizes #x... / #X... hexadecimal float bit-pattern immediates of 1 to 16 digits.
pub fn xa_air_hex_imm_p(s: String) -> bool {
    let n = s.len();
    if ((n < 3) || (n > 18)) {
        None
    } else {
        let c0 = al_at(s, 0);
        let c1 = al_at(s, 1);
        if ((c0 == 35) && ((c1 == 120) || (c1 == 88))) {
            xa_air_hex_digits_loop(s, 2, n)
        } else {
            None
        }
    }
}

/// Tail-recursively accumulates string tokens separated by single spaces in reverse order.
pub fn xa_air_join_sp_loop(xs: XaAirStrList, acc: XaAirStrList) -> String {
    if xs.is_none() {
        xa_join_rev(acc)
    } else {
        let nxt = tail(xs);
        if nxt.is_none() {
            xa_join_rev(cons(head(xs), acc))
        } else {
            xa_air_join_sp_loop(nxt, cons(" ", cons(head(xs), acc)))
        }
    }
}

/// Joins a list of string tokens with single spaces for canonical AIR rendering.
pub fn xa_air_join_sp(xs: XaAirStrList) -> String {
    if xs.is_none() {
        ""
    } else {
        xa_air_join_sp_loop(xs, None)
    }
}

/// Module: (list 'air-mod name data funcs attrs)
pub fn xa_air_mk_mod(name: Val, data: Val, funcs: Val, attrs: Val) -> Val {
    vec![sym("air-mod"), name, data, funcs, attrs]
}

/// Extracts the module name string from an air-mod record.
pub fn xa_air_mod_name(m: Val) -> Val {
    nth(1, m)
}

/// Extracts the list of static data definitions from an air-mod record.
pub fn xa_air_mod_data(m: Val) -> Val {
    nth(2, m)
}

/// Extracts the list of air-fn function records from an air-mod record.
pub fn xa_air_mod_funcs(m: Val) -> Val {
    nth(3, m)
}

/// Extracts the module-level attribute list from an air-mod record.
pub fn xa_air_mod_attrs(m: Val) -> Val {
    nth(3, (if pairp(m) { tail(m) } else { None }))
}

/// Function: (list 'air-fn name params rets effects caps blocks valtbl valord blkidx attrs)
pub fn xa_air_mk_fn(name: Val, params: Val, rets: Val, effects: Val, caps: Val, blocks: Val, valtbl: Val, valord: Val, blkidx: Val, attrs: Val) -> Val {
    vec![sym("air-fn"), name, params, rets, effects, caps, blocks, valtbl, valord, blkidx, attrs]
}

/// Extracts the function symbol name from an air-fn record.
pub fn xa_air_fn_name(f: Val) -> Val {
    nth(1, f)
}

/// Extracts the parameter specification list from an air-fn record.
pub fn xa_air_fn_params(f: Val) -> Val {
    nth(2, f)
}

/// Extracts the declared return type list from an air-fn record.
pub fn xa_air_fn_rets(f: Val) -> Val {
    nth(3, f)
}

/// Extracts the declared effect bitmask from an air-fn record.
pub fn xa_air_fn_effects(f: Val) -> Val {
    nth(3, (if pairp(f) { tail(f) } else { None }))
}

/// Extracts the declared capability bitmask from an air-fn record.
pub fn xa_air_fn_caps(f: Val) -> Val {
    let t1 = (if pairp(f) { tail(f) } else { None });
    let t2 = (if pairp(t1) { tail(t1) } else { None });
    nth(3, t2)
}

/// Extracts the ordered list of air-blk basic blocks from an air-fn record.
pub fn xa_air_fn_blocks(f: Val) -> Val {
    let t1 = (if pairp(f) { tail(f) } else { None });
    let t2 = (if pairp(t1) { tail(t1) } else { None });
    let t3 = (if pairp(t2) { tail(t2) } else { None });
    nth(3, t3)
}

/// Extracts the SSA value table mapping names to type and definition metadata.
pub fn xa_air_fn_valtbl(f: Val) -> Val {
    let t1 = (if pairp(f) { tail(f) } else { None });
    let t2 = (if pairp(t1) { tail(t1) } else { None });
    let t3 = (if pairp(t2) { tail(t2) } else { None });
    let t4 = (if pairp(t3) { tail(t3) } else { None });
    nth(3, t4)
}

/// Extracts the canonical definition-order list of SSA value names in a function.
pub fn xa_air_fn_valord(f: Val) -> Val {
    let t1 = (if pairp(f) { tail(f) } else { None });
    let t2 = (if pairp(t1) { tail(t1) } else { None });
    let t3 = (if pairp(t2) { tail(t2) } else { None });
    let t4 = (if pairp(t3) { tail(t3) } else { None });
    let t5 = (if pairp(t4) { tail(t4) } else { None });
    nth(3, t5)
}

/// Extracts the block-name-to-index map used for fast CFG target lookups.
pub fn xa_air_fn_blkidx(f: Val) -> Val {
    let t1 = (if pairp(f) { tail(f) } else { None });
    let t2 = (if pairp(t1) { tail(t1) } else { None });
    let t3 = (if pairp(t2) { tail(t2) } else { None });
    let t4 = (if pairp(t3) { tail(t3) } else { None });
    let t5 = (if pairp(t4) { tail(t4) } else { None });
    let t6 = (if pairp(t5) { tail(t5) } else { None });
    nth(3, t6)
}

/// Extracts the function-level attribute list from an air-fn record.
pub fn xa_air_fn_attrs(f: Val) -> Val {
    let t1 = (if pairp(f) { tail(f) } else { None });
    let t2 = (if pairp(t1) { tail(t1) } else { None });
    let t3 = (if pairp(t2) { tail(t2) } else { None });
    let t4 = (if pairp(t3) { tail(t3) } else { None });
    let t5 = (if pairp(t4) { tail(t4) } else { None });
    let t6 = (if pairp(t5) { tail(t5) } else { None });
    let t7 = (if pairp(t6) { tail(t6) } else { None });
    nth(3, t7)
}

/// Block: `#('air-blk id name params insts term attrs)`, flat 7-slot vector (1 GC object vs 7 cons cells, O(1) reads).
pub fn xa_air_mk_blk(id: Val, name: Val, params: Val, insts: Val, term: Val, attrs: Val) -> Val {
    vec![sym("air-blk"), id, name, params, insts, term, attrs]
}

/// Extracts the numeric block index from an air-blk record.
pub fn xa_air_blk_id(b: Val) -> Val {
    if vecp(b) {
        b[1]
    } else {
        nth(1, b)
    }
}

/// Extracts the label string from an air-blk record.
pub fn xa_air_blk_name(b: Val) -> Val {
    if vecp(b) {
        b[2]
    } else {
        nth(2, b)
    }
}

/// Extracts the block-argument (SSA phi) parameter list from an air-blk record.
pub fn xa_air_blk_params(b: Val) -> Val {
    if vecp(b) {
        b[3]
    } else {
        nth(3, b)
    }
}

/// Extracts the sequential air-inst instruction vector from an air-blk record.
pub fn xa_air_blk_insts(b: Val) -> Val {
    if vecp(b) {
        b[4]
    } else {
        nth(3, (if pairp(b) { tail(b) } else { None }))
    }
}

/// Extracts the terminating air-term record that ends a basic block.
pub fn xa_air_blk_term(b: Val) -> Val {
    if vecp(b) {
        b[5]
    } else {
        let t1 = (if pairp(b) { tail(b) } else { None });
        let t2 = (if pairp(t1) { tail(t1) } else { None });
        nth(3, t2)
    }
}

/// Extracts the block-level attribute list from an air-blk record.
pub fn xa_air_blk_attrs(b: Val) -> Val {
    if vecp(b) {
        b[6]
    } else {
        let t1 = (if pairp(b) { tail(b) } else { None });
        let t2 = (if pairp(t1) { tail(t1) } else { None });
        let t3 = (if pairp(t2) { tail(t2) } else { None });
        nth(3, t3)
    }
}

/// Inst: `#('air-inst dsts op args facts src attrs)`, flat 7-slot vector (1 GC object vs 4-7 cons cells, O(1) reads).
pub fn xa_air_mk_inst(dsts: Val, op: Val, args: Val, facts: Val, src: Val, attrs: Val) -> Val {
    vec![sym("air-inst"), dsts, op, args, facts, src, attrs]
}

/// Extracts the list of (name type) SSA destinations defined by an instruction.
pub fn xa_air_inst_dsts(ins: Val) -> Val {
    if vecp(ins) {
        ins[1]
    } else {
        nth(1, ins)
    }
}

/// Extracts the operation mnemonic string from an air-inst record.
pub fn xa_air_inst_op(ins: Val) -> Val {
    if vecp(ins) {
        ins[2]
    } else {
        nth(2, ins)
    }
}

/// Extracts the parsed operand list from an air-inst record.
pub fn xa_air_inst_args(ins: Val) -> Val {
    if vecp(ins) {
        ins[3]
    } else {
        nth(3, ins)
    }
}

/// Extracts the refinement facts attached to an instruction's result.
pub fn xa_air_inst_facts(ins: Val) -> Val {
    if vecp(ins) {
        ins[4]
    } else {
        nth(3, (if pairp(ins) { tail(ins) } else { None }))
    }
}

/// Extracts the optional source-location span tag from an air-inst record.
pub fn xa_air_inst_src(ins: Val) -> Val {
    if vecp(ins) {
        ins[5]
    } else {
        let t1 = (if pairp(ins) { tail(ins) } else { None });
        let t2 = (if pairp(t1) { tail(t1) } else { None });
        nth(3, t2)
    }
}

/// Extracts the trailing (key value) attribute alist from an air-inst record.
pub fn xa_air_inst_attrs(ins: Val) -> Val {
    if vecp(ins) {
        ins[6]
    } else {
        let t1 = (if pairp(ins) { tail(ins) } else { None });
        let t2 = (if pairp(t1) { tail(t1) } else { None });
        let t3 = (if pairp(t2) { tail(t2) } else { None });
        nth(3, t3)
    }
}

/// Term: `#('air-term op args src attrs)`, flat 5-slot vector (1 GC object vs 3-5 cons cells, O(1) reads).
pub fn xa_air_mk_term(op: Val, args: Val, src: Val, attrs: Val) -> Val {
    vec![sym("air-term"), op, args, src, attrs]
}

/// Extracts the terminator mnemonic string from an air-term record.
pub fn xa_air_term_op(tm: Val) -> Val {
    if vecp(tm) {
        tm[1]
    } else {
        nth(1, tm)
    }
}

/// Extracts the parsed operand and branch-target list from an air-term record.
pub fn xa_air_term_args(tm: Val) -> Val {
    if vecp(tm) {
        tm[2]
    } else {
        nth(2, tm)
    }
}

/// Extracts the optional source-location span tag from an air-term record.
pub fn xa_air_term_src(tm: Val) -> Val {
    if vecp(tm) {
        tm[3]
    } else {
        nth(3, tm)
    }
}

/// Extracts the trailing (key value) attribute alist from an air-term record.
pub fn xa_air_term_attrs(tm: Val) -> Val {
    if vecp(tm) {
        tm[4]
    } else {
        nth(3, (if pairp(tm) { tail(tm) } else { None }))
    }
}

/// Maximum object byte size (32 KiB) eligible for young-generation nursery allocation.
pub fn xa_air_young_max() -> i64 {
    32768
}

/// Maps each AIR scalar type name to its byte width (0 for b1, -1 if unknown).
pub fn xa_air_scalar_type_bytes(ty: String) -> i64 {
    if (ty == "val") {
        8
    } else if (ty == "i64") {
        8
    } else if (ty == "f64") {
        8
    } else if (ty == "ptr") {
        8
    } else if (ty == "i32") {
        4
    } else if (ty == "f32") {
        4
    } else if (ty == "i16") {
        2
    } else if (ty == "i8") {
        1
    } else if (ty == "b1") {
        0
    } else {
        -1
    }
}

/// Tests whether a scalar type is a valid SIMD vector lane element (i8..i64, f32, f64).
pub fn xa_air_vec_elem_type_p(ty: String) -> bool {
    (
        (ty == "i64") ||
        ((ty == "i32") || ((ty == "i16") || ((ty == "i8") || ((ty == "f64") || (ty == "f32")))))
    )
}

/// Validates that an AIR type is a known scalar or a (vec elem lanes) with 1..65536 lanes.
pub fn xa_air_type_valid_p(ty: Val) -> bool {
    if stringp(ty) {
        (xa_air_scalar_type_bytes(ty) >= 0)
    } else if (pairp(ty) &&
        (head(ty) == sym("vec")) &&
        pairp(tail(ty)) &&
        pairp(tail(tail(ty))) &&
        tail(tail(tail(ty))).is_none()) {
        let elem = nth(1, ty);
        let lanes = nth(2, ty);
        if stringp(elem) {
            if al_truthy(&(xa_air_vec_elem_type_p(elem))) {
                (numberp(lanes) && ((lanes >= 1) && (lanes <= 65536)))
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

/// Checks structural equality between two normalized AIR scalar or vector types.
pub fn xa_air_type_eq_p(t1: Val, t2: Val) -> bool {
    if (stringp(t1) && stringp(t2)) {
        (t1 == t2)
    } else if (pairp(t1) && pairp(t2) && (head(t1) == sym("vec")) && (head(t2) == sym("vec"))) {
        ((nth(1, t1) == nth(1, t2)) && (nth(2, t1) == nth(2, t2)))
    } else {
        None
    }
}

/// Computes the total storage size in bytes for a scalar or SIMD vector AIR type.
pub fn xa_air_type_bytes(ty: Val) -> i64 {
    if stringp(ty) {
        let b = xa_air_scalar_type_bytes(ty);
        if (b >= 0) {
            b
        } else {
            0
        }
    } else if (pairp(ty) &&
        (head(ty) == sym("vec")) &&
        pairp(tail(ty)) &&
        pairp(tail(tail(ty))) &&
        tail(tail(tail(ty))).is_none()) {
        let eb = (if stringp(nth(1, ty)) { xa_air_scalar_type_bytes(nth(1, ty)) } else { -1 });
        let lanes = nth(2, ty);
        if ((eb > 0) && numberp(lanes) && (lanes >= 1) && (lanes <= 65536)) {
            (eb * lanes)
        } else {
            0
        }
    } else {
        0
    }
}

/// Maps a canonical AIR effect name (read..noreturn) to its single-bit mask value.
pub fn xa_air_eff_bit(name: String) -> i64 {
    if (name == "read") {
        1
    } else if (name == "write") {
        2
    } else if (name == "alloc") {
        4
    } else if (name == "move") {
        8
    } else if (name == "hp") {
        16
    } else if (name == "trap") {
        32
    } else if (name == "div") {
        64
    } else if (name == "sync") {
        128
    } else if (name == "noreturn") {
        256
    } else {
        0
    }
}

/// Decodes a 9-bit effect bitmask into its canonical ordered list of effect names.
pub fn xa_air_eff_names(mask: Val) -> XaAirStrList {
    if ((!numberp(mask)) || (mask < 0) || (mask > 511)) {
        None
    } else {
        let e8 = (if (!((mask & 256) == 0)) { vec!["noreturn"] } else { None });
        let e7 = (if (!((mask & 128) == 0)) { cons("sync", e8) } else { e8 });
        let e6 = (if (!((mask & 64) == 0)) { cons("div", e7) } else { e7 });
        let e5 = (if (!((mask & 32) == 0)) { cons("trap", e6) } else { e6 });
        let e4 = (if (!((mask & 16) == 0)) { cons("hp", e5) } else { e5 });
        let e3 = (if (!((mask & 8) == 0)) { cons("move", e4) } else { e4 });
        let e2 = (if (!((mask & 4) == 0)) { cons("alloc", e3) } else { e3 });
        let e1 = (if (!((mask & 2) == 0)) { cons("write", e2) } else { e2 });
        if (!((mask & 1) == 0)) {
            cons("read", e1)
        } else {
            e1
        }
    }
}

/// Maps a capability name (io, fs-ro, fs-rw, fs, net, ..., ffi) to its bitmask value.
pub fn xa_air_cap_bit(name: String) -> i64 {
    if (name == "io") {
        1
    } else if (name == "fs-ro") {
        2
    } else if (name == "fs-rw") {
        4
    } else if (name == "fs") {
        6
    } else if (name == "net") {
        8
    } else if (name == "exec") {
        16
    } else if (name == "actors") {
        32
    } else if (name == "jit") {
        64
    } else if (name == "try") {
        128
    } else if (name == "dyn") {
        256
    } else if (name == "ffi") {
        512
    } else if (name == "io+ffi") {
        513
    } else if (name == "io+fs-ro") {
        3
    } else if (name == "io+fs-rw") {
        5
    } else {
        0
    }
}

/// Decodes a 10-bit capability bitmask (0..1023) into its canonical ordered list of capability names.
pub fn xa_air_cap_names(mask: Val) -> XaAirStrList {
    if ((!numberp(mask)) || (mask < 0) || (mask > 1023)) {
        None
    } else {
        let c9 = (if (!((mask & 512) == 0)) { vec!["ffi"] } else { None });
        let c8 = (if (!((mask & 256) == 0)) { cons("dyn", c9) } else { c9 });
        let c7 = (if (!((mask & 128) == 0)) { cons("try", c8) } else { c8 });
        let c6 = (if (!((mask & 64) == 0)) { cons("jit", c7) } else { c7 });
        let c5 = (if (!((mask & 32) == 0)) { cons("actors", c6) } else { c6 });
        let c4 = (if (!((mask & 16) == 0)) { cons("exec", c5) } else { c5 });
        let c3 = (if (!((mask & 8) == 0)) { cons("net", c4) } else { c4 });
        let c2 = (if (!((mask & 4) == 0)) { cons("fs-rw", c3) } else { c3 });
        let c1 = (if (!((mask & 2) == 0)) { cons("fs-ro", c2) } else { c2 });
        if (!((mask & 1) == 0)) {
            cons("io", c1)
        } else {
            c1
        }
    }
}

/// Checks whether required capabilities are permitted, treating fs-rw as implying fs-ro.
pub fn xa_air_cap_allowed_p(req: Val, allowed: Val) -> bool {
    if ((!numberp(req)) ||
        (!numberp(allowed)) ||
        (req < 0) ||
        (req > 1023) ||
        (allowed < 0) ||
        (allowed > 1023)) {
        None
    } else {
        let eff = (if (!((allowed & 4) == 0)) { (allowed | 2) } else { allowed });
        ((req & eff) == req)
    }
}

/// Named target capability-deny bitmasks derived directly from canonical capability bits (io=1..ffi=512).
pub fn xa_tgt_cap_deny_ios() -> AlienInt {
    (xa_air_cap_bit("exec") | xa_air_cap_bit("jit"))
}

/// Return the Windows x64 denied capability bitmask (!jit until W^X JIT support is added).
pub fn xa_tgt_cap_deny_win64() -> AlienInt {
    xa_air_cap_bit("jit")
}

/// Return the Android NDK denied capability bitmask (!exec | !jit): app sandboxes forbid exec and W^X JIT pages, while
/// actors run on Bionic pthreads (stock OS-thread actors and the --acr epoll green-actor runtime).
pub fn xa_tgt_cap_deny_android() -> AlienInt {
    (xa_air_cap_bit("exec") | xa_air_cap_bit("jit"))
}

/// Reject capabilities without a runtime implementation on browser wasm32.
pub fn xa_tgt_cap_deny_wasm_unknown() -> AlienInt {
    (xa_air_cap_bit("try") | (xa_air_cap_bit("fs-ro") | (xa_air_cap_bit("fs-rw") | (xa_air_cap_bit("net") | (xa_air_cap_bit("exec") | (xa_air_cap_bit("actors") | xa_air_cap_bit("jit")))))))
}

/// WASI implements stdio and clocks but not filesystem access or xa-try, so use the same deny mask.
pub fn xa_tgt_cap_deny_wasm_wasi() -> AlienInt {
    xa_tgt_cap_deny_wasm_unknown()
}

/// Return the freestanding denied capability bitmask covering all 10 canonical capability bits (io=1..ffi=512).
pub fn xa_tgt_cap_deny_freestanding() -> AlienInt {
    1023
}

/// Lookup canonical target descriptor (name isa os obj-fmt sym-pfx macho-plat caps-deny impl-chain) or nil.
pub fn xa_tgt_lookup(raw_name: Val) -> Val {
    if (!stringp(raw_name)) {
        None
    } else {
        let s = string_downcase(raw_name);
        if ((s == "x86-64-linux") || (s == "x86_64-linux") || (s == "x86-64")) {
            vec![
                "x86-64-linux",
                "x86-64",
                "linux",
                "elf64",
                "",
                0,
                0,
                vec!["x86-64-linux", "linux-glibc", "linux", "linux-kernel", "x86-64", "portable"]
            ]
        } else if ((s == "aarch64-linux") || (s == "arm64-linux") || (s == "aarch64")) {
            vec![
                "aarch64-linux",
                "aarch64",
                "linux",
                "elf64",
                "",
                0,
                0,
                vec!["aarch64-linux", "linux-glibc", "linux", "linux-kernel", "aarch64", "portable"]
            ]
        } else if ((s == "aarch64-apple-darwin") ||
            (s == "arm64-apple-darwin") ||
            (s == "arm64-macos") ||
            (s == "aarch64-darwin")) {
            vec![
                "aarch64-apple-darwin",
                "aarch64",
                "darwin",
                "macho64",
                "_",
                1,
                0,
                vec!["aarch64-apple-darwin", "darwin", "apple", "aarch64", "portable"]
            ]
        } else if ((s == "aarch64-apple-ios") || (s == "arm64-ios")) {
            vec![
                "aarch64-apple-ios",
                "aarch64",
                "ios",
                "macho64",
                "_",
                2,
                xa_tgt_cap_deny_ios(),
                vec!["aarch64-apple-ios", "ios", "apple", "aarch64", "portable"]
            ]
        } else if ((s == "aarch64-apple-ios-sim") || (s == "arm64-ios-sim")) {
            vec![
                "aarch64-apple-ios-sim",
                "aarch64",
                "ios-sim",
                "macho64",
                "_",
                7,
                xa_tgt_cap_deny_ios(),
                vec!["aarch64-apple-ios-sim", "ios-sim", "ios", "apple", "aarch64", "portable"]
            ]
        } else if ((s == "aarch64-linux-android") ||
            (s == "aarch64-android") ||
            (s == "arm64-android") ||
            (s == "android-arm64")) {
            vec![
                "aarch64-linux-android",
                "aarch64",
                "android",
                "elf64",
                "",
                0,
                xa_tgt_cap_deny_android(),
                vec!["aarch64-linux-android", "android", "linux-kernel", "aarch64", "portable"]
            ]
        } else if ((s == "x86-64-linux-android") || (s == "x86_64-linux-android") || (s == "android-x64")) {
            vec![
                "x86-64-linux-android",
                "x86-64",
                "android",
                "elf64",
                "",
                0,
                xa_tgt_cap_deny_android(),
                vec!["x86-64-linux-android", "android", "linux-kernel", "x86-64", "portable"]
            ]
        } else if ((s == "x86-64-pc-windows-msvc") ||
            (s == "x86_64-pc-windows-msvc") ||
            (s == "x86-64-windows") ||
            (s == "win64")) {
            vec![
                "x86-64-pc-windows-msvc",
                "x86-64",
                "windows",
                "coff64",
                "",
                0,
                xa_tgt_cap_deny_win64(),
                vec!["x86-64-pc-windows-msvc", "windows", "x86-64", "portable"]
            ]
        } else if ((s == "wasm32-unknown-unknown") || (s == "wasm32") || (s == "wasm32-web")) {
            vec![
                "wasm32-unknown-unknown",
                "wasm32",
                "wasm",
                "wasm32",
                "",
                0,
                xa_tgt_cap_deny_wasm_unknown(),
                vec!["wasm32-unknown-unknown", "wasm32", "portable"]
            ]
        } else if ((s == "wasm32-wasi") || (s == "wasm32-wasip1")) {
            vec![
                "wasm32-wasi",
                "wasm32",
                "wasi",
                "wasm32",
                "",
                0,
                xa_tgt_cap_deny_wasm_wasi(),
                vec!["wasm32-wasi", "wasi", "wasm32", "portable"]
            ]
        } else if ((s == "x86-64-none") ||
            (s == "x86_64-none") ||
            (s == "x86_64-unknown-none") ||
            (s == "x86-64-unknown-none") ||
            (s == "x86_64-none-elf")) {
            vec![
                "x86-64-none",
                "x86-64",
                "none",
                "elf64",
                "",
                0,
                xa_tgt_cap_deny_freestanding(),
                vec!["x86-64-none", "freestanding", "x86-64", "portable"]
            ]
        } else if ((s == "aarch64-none") ||
            (s == "arm64-none") ||
            (s == "aarch64-unknown-none") ||
            (s == "aarch64-none-elf")) {
            vec![
                "aarch64-none",
                "aarch64",
                "none",
                "elf64",
                "",
                0,
                xa_tgt_cap_deny_freestanding(),
                vec!["aarch64-none", "freestanding", "aarch64", "portable"]
            ]
        } else {
            None
        }
    }
}

/// Return the canonical triple name string of a target descriptor.
pub fn xa_tgt_name(td: Val) -> Val {
    nth(0, td)
}

/// Return the ISA string ("x86-64", "aarch64", or "wasm32") of a target descriptor.
pub fn xa_tgt_isa(td: Val) -> Val {
    nth(1, td)
}

/// Return the OS string ("linux", "darwin", "ios", "ios-sim", "android", "windows", "wasm", or "wasi").
pub fn xa_tgt_os(td: Val) -> Val {
    nth(2, td)
}

/// Return the object format string ("elf64", "macho64", "coff64", or "wasm32") of a target descriptor.
pub fn xa_tgt_obj_fmt(td: Val) -> Val {
    nth(3, td)
}

/// Return the C symbol prefix string ("" on Linux/Android/Win64/Wasm32, "_" on Apple).
pub fn xa_tgt_sym_pfx(td: Val) -> Val {
    nth(4, td)
}

/// Return the bitmask of capabilities denied at compile time on this target.
pub fn xa_tgt_caps_deny(td: Val) -> Val {
    nth(6, td)
}

/// Return the ordered (impl ...) fallback key chain for this target descriptor.
pub fn xa_tgt_impl_chain(td: Val) -> Val {
    nth(7, td)
}

/// Return true when target descriptor represents any Apple OS (macOS, iOS, or iOS Simulator).
pub fn xa_tgt_apple_p(td: Val) -> Val {
    (nth(3, td) == "macho64")
}

/// Return true when target descriptor represents macOS (aarch64-apple-darwin).
pub fn xa_tgt_darwin_p(td: Val) -> Val {
    (nth(2, td) == "darwin")
}

/// Return true when target descriptor represents iOS device or iOS Simulator.
pub fn xa_tgt_ios_p(td: Val) -> Val {
    ((nth(2, td) == "ios") || (nth(2, td) == "ios-sim"))
}

/// Return true when target descriptor represents pure GNU/static Linux (x86-64 or AArch64).
pub fn xa_tgt_linux_p(td: Val) -> Val {
    (nth(2, td) == "linux")
}

/// Return true when target descriptor represents Android NDK (aarch64 or x86-64).
pub fn xa_tgt_android_p(td: Val) -> Val {
    (nth(2, td) == "android")
}

/// Return true when target descriptor uses the Linux kernel ABI (Linux or Android).
pub fn xa_tgt_linux_kernel_p(td: Val) -> Val {
    al_or(xa_tgt_linux_p(td), || xa_tgt_android_p(td))
}

/// Return true when target descriptor represents Windows x64.
pub fn xa_tgt_windows_p(td: Val) -> Val {
    (nth(2, td) == "windows")
}

/// Return true when target descriptor uses the Windows x64 ABI.
pub fn xa_tgt_win64_abi_p(td: Val) -> Val {
    (if al_truthy(&(xa_tgt_x64_p(td))) { xa_tgt_windows_p(td) } else { None })
}

/// Return true when target impl-chain list contains tag string.
pub fn xa_tgt_impl_has_p(xs: Val, tag: Val) -> Val {
    if xs.is_none() {
        None
    } else if (head(xs) == tag) {
        true
    } else {
        xa_tgt_impl_has_p(tail(xs), tag)
    }
}

/// Return true when x86-64 target pins r15 as TC instead of gs: (Win64, Android x64, or Linux --lib-tc=r15).
pub fn xa_tgt_tc_r15_p(td: Val) -> Val {
    al_or(
        xa_tgt_win64_abi_p(td),
        || if al_truthy(&(xa_tgt_x64_p(td))) {
            al_or(xa_tgt_android_p(td), || xa_tgt_impl_has_p(nth(7, td), "tc-r15"))
        } else {
            None
        }
    )
}

/// Return true when target descriptor uses the WebAssembly 32-bit ISA.
pub fn xa_tgt_wasm_p(td: Val) -> Val {
    (nth(1, td) == "wasm32")
}

/// Return true when target descriptor represents WASI Preview 1 (wasm32-wasi).
pub fn xa_tgt_wasi_p(td: Val) -> Val {
    (nth(2, td) == "wasi")
}

/// Return true when target descriptor emits PE/COFF x86-64 relocatable objects.
pub fn xa_tgt_coff_p(td: Val) -> Val {
    (nth(3, td) == "coff64")
}

/// Return true when target descriptor uses the x86-64 ISA.
pub fn xa_tgt_x64_p(td: Val) -> Val {
    (nth(1, td) == "x86-64")
}

/// Return true when target descriptor uses the AArch64 ISA.
pub fn xa_tgt_a64_p(td: Val) -> Val {
    (nth(1, td) == "aarch64")
}

/// Return true when target descriptor represents a freestanding bare-metal target (os = "none").
pub fn xa_tgt_freestanding_p(td: Val) -> Val {
    (nth(2, td) == "none")
}

/// Validates that a trap reason name belongs to the fixed set of AIR runtime traps.
pub fn xa_air_trap_valid_p(name: String) -> bool {
    (
        (name == "type") ||
        (
            (name == "pair") ||
            (
                (name == "int") ||
                (
                    (name == "i64") ||
                    (
                        (name == "bounds") ||
                        (
                            (name == "div0") ||
                            (
                                (name == "arity") ||
                                (
                                    (name == "overflow") ||
                                    (
                                        (name == "cap") ||
                                        ((name == "stack") || ((name == "fuel") || ((name == "oom") || (name == "user"))))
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

/// Recognizes explicit hardware I/O orderings, which are valid only on l.fence.
pub fn xa_air_io_ord_p(name: Val) -> bool {
    ((name == "io-acq") || ((name == "io-rel") || (name == "io-seq")))
}

/// Recognizes the shared AIR ordering vocabulary; the verifier enforces per-op legality.
pub fn xa_air_ord_valid_p(name: Val) -> bool {
    if (name == "rlx") {
        true
    } else {
        if (name == "acq") {
            true
        } else {
            if (name == "rel") {
                true
            } else {
                if (name == "acqrel") {
                    true
                } else {
                    (if (name == "sc") { true } else { xa_air_io_ord_p(name) })
                }
            }
        }
    }
}

/// Returns (list kind-num tag min-off max-off var-size-p) or nil
pub fn xa_air_kind_info_lo(name: Val) -> Val {
    if (name == "bigint") {
        vec![48, 6, -6, -1, true]
    } else if (name == "cell") {
        vec![40, 5, -5, 3, None]
    } else if (name == "closure") {
        vec![32, 4, -4, -1, true]
    } else if (name == "ext-bytes") {
        vec![64, 5, -5, 35, None]
    } else if (name == "f32-vec") {
        vec![88, 5, -5, -1, true]
    } else if (name == "f64") {
        vec![216, 5, -5, 3, None]
    } else if (name == "f64-vec") {
        vec![56, 5, -5, -1, true]
    } else if (name == "future") {
        vec![176, 5, -5, 11, None]
    } else if (name == "hnode") {
        vec![232, 5, -5, -1, true]
    } else if (name == "i32-vec") {
        vec![184, 5, -5, -1, true]
    } else if (name == "i64-vec") {
        vec![136, 5, -5, -1, true]
    } else if (name == "map") {
        vec![168, 5, -5, 11, None]
    } else if (name == "mut-bytes") {
        vec![96, 5, -5, 27, None]
    } else {
        None
    }
}

/// Upper lookup partition (pair..vec) mapping heap header kinds to (kind-num tag min-off max-off var-size-p).
pub fn xa_air_kind_info_hi(name: Val) -> Val {
    if (name == "pair") {
        vec![8, 1, -1, 15, None]
    } else if (name == "pid") {
        vec![72, 5, -5, 3, None]
    } else if (name == "raw-f64-struct") {
        vec![120, 5, -5, -1, true]
    } else if (name == "raw-i64-struct") {
        vec![152, 5, -5, -1, true]
    } else if (name == "slice") {
        vec![200, 5, -5, 19, None]
    } else if (name == "strbuf") {
        vec![208, 5, -5, -1, true]
    } else if (name == "string") {
        vec![16, 2, -2, -1, true]
    } else if (name == "symbol") {
        vec![24, 3, -3, 21, None]
    } else if (name == "u8-vec") {
        vec![248, 5, -5, -1, true]
    } else if (name == "vec") {
        vec![104, 5, -5, -1, true]
    } else {
        None
    }
}

/// Dispatches heap object header kind metadata lookup across the split alphabetical tables.
pub fn xa_air_kind_info(name: Val) -> Val {
    if ((!stringp(name)) || (name.len() == 0)) {
        None
    } else if (al_at(name, 0) < 112) {
        xa_air_kind_info_lo(name)
    } else {
        xa_air_kind_info_hi(name)
    }
}

/// Returns (list off scanned-p) or nil
pub fn xa_air_tc_slot_info_lo(name: Val) -> Val {
    if (name == "arena-base") {
        vec![65488, None]
    } else if (name == "arena-depth") {
        vec![65496, None]
    } else if (name == "arena-epoch") {
        vec![70112, None]
    } else if (name == "arena-epoch-gen") {
        vec![70120, None]
    } else if (name == "arena-epochs") {
        vec![72192, None]
    } else if (name == "arena-stack") {
        vec![63424, None]
    } else if (name == "base") {
        vec![0, None]
    } else if (name == "caps-mask") {
        vec![496, None]
    } else if (name == "catch-records") {
        vec![8704, None]
    } else if (name == "catch-top") {
        vec![208, None]
    } else if (name == "efw") {
        vec![66560, None]
    } else if (name == "equal-depth") {
        vec![440, None]
    } else if (name == "errbuf") {
        vec![65536, None]
    } else if (name == "extra-argc") {
        vec![200, None]
    } else if (name == "extra-args") {
        vec![512, true]
    } else if (name == "ext-bytes-live-cnt") {
        vec![73752, None]
    } else if (name == "ext-bytes-owner-id") {
        vec![73728, None]
    } else if (name == "ext-bytes-tab-cap") {
        vec![73744, None]
    } else if (name == "ext-bytes-tab-ptr") {
        vec![73736, None]
    } else if (name == "ffi-cleanup-top") {
        vec![70064, None]
    } else if (name == "ffi-depth") {
        vec![70040, None]
    } else if (name == "ffi-host-gs") {
        vec![70032, None]
    } else if (name == "ffi-last-err") {
        vec![70048, None]
    } else if (name == "ffi-saved-fp") {
        vec![70056, None]
    } else if (name == "ffi-saved-hl") {
        vec![70024, None]
    } else if (name == "ffi-saved-hp") {
        vec![70016, None]
    } else if (name == "ffi-tramp-prev") {
        vec![70072, None]
    } else if (name == "fmt-depth") {
        vec![448, None]
    } else if (name == "gc-bytes-alloc") {
        vec![160, None]
    } else if (name == "gc-bytes-live") {
        vec![168, None]
    } else if (name == "gc-major-cnt") {
        vec![152, None]
    } else if (name == "gc-minor-cnt") {
        vec![144, None]
    } else {
        None
    }
}

/// Middle lookup partition (is-major..old-start) mapping TC slot names to (offset scanned-p).
pub fn xa_air_tc_slot_info_mid(name: Val) -> Val {
    if (name == "is-major") {
        vec![96, None]
    } else if (name == "jit-chain") {
        vec![400, true]
    } else if (name == "jit-roots") {
        vec![280, true]
    } else if (name == "mv-count") {
        vec![216, None]
    } else if (name == "mv-marker") {
        vec![224, None]
    } else if (name == "mv-roots") {
        vec![232, true]
    } else if (name == "non-main") {
        vec![272, None]
    } else if (name == "nursery-end") {
        vec![24, None]
    } else if (name == "nursery-size") {
        vec![32, None]
    } else if (name == "nursery-start") {
        vec![16, None]
    } else if (name == "old-alt-end") {
        vec![72, None]
    } else if (name == "old-alt-start") {
        vec![64, None]
    } else if (name == "old-bump") {
        vec![56, None]
    } else if (name == "old-end") {
        vec![48, None]
    } else if (name == "old-start") {
        vec![40, None]
    } else {
        None
    }
}

/// Upper lookup partition (remset-buf..weak-sym-head) mapping TC slot names to (offset scanned-p).
pub fn xa_air_tc_slot_info_hi(name: Val) -> Val {
    if (name == "remset-buf") {
        vec![120, None]
    } else if (name == "remset-cap") {
        vec![136, None]
    } else if (name == "remset-count") {
        vec![128, None]
    } else if (name == "root-stash") {
        vec![65480, true]
    } else if (name == "sandbox") {
        vec![320, None]
    } else if (name == "sb-stack-limit") {
        vec![65472, None]
    } else if (name == "semi-size") {
        vec![80, None]
    } else if (name == "stack-limit") {
        vec![504, None]
    } else if (name == "thread-kind") {
        vec![8, None]
    } else if (name == "weak-sym-dirty") {
        vec![112, None]
    } else if (name == "weak-sym-head") {
        vec![104, None]
    } else {
        None
    }
}

/// Dispatches thread-context (TC) slot metadata lookup by first character across three partitions.
pub fn xa_air_tc_slot_info(name: Val) -> Val {
    if ((!stringp(name)) || (name.len() == 0)) {
        None
    } else {
        let c0 = al_at(name, 0);
        if (c0 < 105) {
            xa_air_tc_slot_info_lo(name)
        } else if (c0 < 114) {
            xa_air_tc_slot_info_mid(name)
        } else {
            xa_air_tc_slot_info_hi(name)
        }
    }
}

/// Identifies the small set of TC slots accessible to non-privileged AIR code (extra-args and mv slots).
pub fn xa_air_tc_slot_public_p(slot: Val) -> Val {
    (
        (slot == "extra-args") ||
        (
            (slot == "mv-roots") ||
            ((slot == "extra-argc") || ((slot == "mv-count") || (slot == "mv-marker")))
        )
    )
}

/// Returns the 64-bit word count of a named TC slot for bounds-checking indexed TC accesses.
pub fn xa_air_tc_slot_qwords(slot: Val) -> Val {
    if (slot == "mv-roots") {
        4
    } else if (slot == "extra-args") {
        1024
    } else if (slot == "jit-roots") {
        2
    } else if (slot == "sandbox") {
        10
    } else if (slot == "catch-records") {
        6836
    } else if (slot == "arena-stack") {
        256
    } else if (slot == "arena-epochs") {
        64
    } else if (slot == "errbuf") {
        128
    } else if (slot == "efw") {
        8
    } else if (!xa_air_tc_slot_info(slot).is_none()) {
        1
    } else {
        0
    }
}

/// Validates an atomic or structured AIR refinement fact (fix, kind, tag, range, len-of, len-is, len-class, etc.).
pub fn xa_air_fact_valid_p(f: Val) -> Val {
    if stringp(f) {
        (
            (f == "fix") ||
            (
                (f == "nonzero") ||
                (
                    (f == "immutable") ||
                    ((f == "unique") || ((f == "young") || ((f == "noescape") || (f == "nogc-imm"))))
                )
            )
        )
    } else if (pairp(f) && al_truthy(&(xa_air_proper_list_p(f)))) {
        let hd = head(f);
        let n = xa_list_len(f);
        if ((hd == "kind") && (n == 2)) {
            (stringp(nth(1, f)) && ((nth(1, f) == "list") || (!((xa_air_kind_info(nth(1, f))).is_none()))))
        } else if ((hd == "tag") && (n == 2)) {
            let tg = nth(1, f);
            (numberp(tg) && ((tg >= 0) && (tg <= 7)))
        } else if ((hd == "range") && (n == 3)) {
            let lo = nth(1, f);
            let hi = nth(2, f);
            (numberp(lo) && (numberp(hi) && (lo <= hi)))
        } else if ((hd == "len-of") && (n == 2)) {
            (stringp(nth(1, f)) && ((nth(1, f)).len() > 0))
        } else if ((hd == "len-is") && (n == 2)) {
            let k = nth(1, f);
            (numberp(k) && (f64p(k).is_none() && ((k >= 0) && (k <= 1048576))))
        } else if ((hd == "len-class") && (n == 2)) {
            (stringp(nth(1, f)) && ((nth(1, f)).len() > 0))
        } else if ((hd == "len-lin") && (n >= 2) && (n <= 6)) {
            xa_air_fact_len_lin_ok_p(nth(1, f), tail(tail(f)))
        } else if ((hd == "shape") && (n == 2)) {
            (stringp(nth(1, f)) && ((nth(1, f)).len() > 0))
        } else {
            None
        }
    } else {
        None
    }
}

/// True for one `(C P)` term of a `len-lin` fact: integer coefficient `1 <= C <= 2^16` over a named peer `P`.
pub fn xa_air_fact_len_lin_term_ok_p(tm: Val) -> Val {
    if pairp(tm) {
        if al_truthy(&(xa_air_proper_list_p(tm))) {
            if (xa_list_len(tm) == 2) {
                {
                    let c = nth(0, tm);
                    let p = nth(1, tm);
                    (
                        numberp(c) &&
                        (f64p(c).is_none() && ((c >= 1) && ((c <= 65536) && (stringp(p) && (p.len() > 0)))))
                    )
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

/// Validates the `len-lin` schema of Section 7.2: integer `K` with `|K| < 2^40` (`K >= 0` without terms) and
/// 0..4 well-formed peer terms.
pub fn xa_air_fact_len_lin_ok_p(k: Val, terms: Val) -> Val {
    if numberp(k) {
        if f64p(k).is_none() {
            if (k < 1099511627776) {
                if (k > -1099511627776) {
                    if (pairp(terms) || (k >= 0)) {
                        (if (xa_list_len(terms) <= 4) { xa_air_fact_len_lin_terms_ok_p(terms) } else { None })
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

/// True when every element of a proper `len-lin` term list passes `xa-air-fact-len-lin-term-ok-p`.
pub fn xa_air_fact_len_lin_terms_ok_p(terms: Val) -> Val {
    if terms.is_none() {
        true
    } else if (!pairp(terms)) {
        None
    } else if al_truthy(&(xa_air_fact_len_lin_term_ok_p(head(terms)))) {
        xa_air_fact_len_lin_terms_ok_p(tail(terms))
    } else {
        None
    }
}

/// True for a valid fact that names another value of the same function (`len-of`, `len-lin` with peer terms);
/// such facts must be dropped or renamed whenever their carrier is copied out of that function.
pub fn xa_air_fact_peer_p(f: Val) -> Val {
    if pairp(f) {
        if al_truthy(&(xa_air_fact_valid_p(f))) {
            ((head(f) == "len-of") || ((head(f) == "len-lin") && pairp(tail(tail(f)))))
        } else {
            None
        }
    } else {
        None
    }
}

/// Tests whether a valid AIR fact is dynamically checkable at runtime vs. static ownership metadata.
pub fn xa_air_fact_dyn_p(f: Val) -> Val {
    if (!al_truthy(&(xa_air_fact_valid_p(f)))) {
        None
    } else if stringp(f) {
        ((f == "fix") || (f == "nonzero"))
    } else if ((head(f) == "len-is") || (head(f) == "len-class") || (head(f) == "len-lin")) {
        None
    } else if (head(f) == "shape") {
        true
    } else {
        true
    }
}

/// Operation metadata table for AIR-H fixnum arithmetic, bitwise, and comparison ops (h.fx.*).
pub fn xa_air_op_info_h_fx(op: Val) -> Val {
    if (op == "h.fx.add") {
        vec!["h", "op", 2, 2, 32, 0]
    } else if (op == "h.fx.sub") {
        vec!["h", "op", 2, 2, 32, 0]
    } else if (op == "h.fx.mul") {
        vec!["h", "op", 2, 2, 32, 0]
    } else if (op == "h.fx.div") {
        vec!["h", "op", 2, 2, 32, 0]
    } else if (op == "h.fx.mod") {
        vec!["h", "op", 2, 2, 32, 0]
    } else if (op == "h.fx.and") {
        vec!["h", "op", 2, 2, 32, 0]
    } else if (op == "h.fx.or") {
        vec!["h", "op", 2, 2, 32, 0]
    } else if (op == "h.fx.xor") {
        vec!["h", "op", 2, 2, 32, 0]
    } else if (op == "h.fx.shl") {
        vec!["h", "op", 2, 2, 32, 0]
    } else if (op == "h.fx.shr") {
        vec!["h", "op", 2, 2, 32, 0]
    } else if (op == "h.fx.eq") {
        vec!["h", "op", 2, 2, 32, 0]
    } else if (op == "h.fx.lt") {
        vec!["h", "op", 2, 2, 32, 0]
    } else if (op == "h.fx.le") {
        vec!["h", "op", 2, 2, 32, 0]
    } else if (op == "h.fx.gt") {
        vec!["h", "op", 2, 2, 32, 0]
    } else if (op == "h.fx.ge") {
        vec!["h", "op", 2, 2, 32, 0]
    } else {
        None
    }
}

/// Operation metadata table for AIR-H h.c* ops (constants, checks, pairs, closures, catches, cases).
pub fn xa_air_op_info_h_c(op: Val) -> Val {
    if (op == "h.const") {
        vec!["h", "op", 1, 1, 0, 0]
    } else if (op == "h.check") {
        vec!["h", "op", 2, 2, 32, 0]
    } else if (op == "h.cons") {
        vec!["h", "op", 2, 2, 28, 17]
    } else if (op == "h.car") {
        vec!["h", "op", 1, 1, 33, 16]
    } else if (op == "h.cdr") {
        vec!["h", "op", 1, 1, 33, 16]
    } else if (op == "h.clo.new") {
        vec!["h", "op", 1, -1, 28, 17]
    } else if (op == "h.catch.enter") {
        vec!["h", "op", 1, 1, 56, 128]
    } else if (op == "h.catch.exit") {
        vec!["h", "op", 0, -1, 24, 273]
    } else if (op == "h.catch-ret") {
        vec!["h", "term", 0, -1, 280, 17]
    } else if (op == "h.case") {
        vec!["h", "op", 2, -1, 32, 0]
    } else {
        None
    }
}

/// Operation metadata table for AIR-H h.a*..h.m* ops (generic arithmetic, arenas, f64 box, maps, mv-call).
pub fn xa_air_op_info_h_am(op: Val) -> Val {
    if (op == "h.add") {
        vec!["h", "op", 2, 2, 60, 17]
    } else if (op == "h.arena.enter") {
        vec!["h", "op", 0, 0, 48, 32]
    } else if (op == "h.arena.exit") {
        vec!["h", "op", 1, -1, 60, 65]
    } else if (op == "h.div") {
        vec!["h", "op", 2, 2, 60, 17]
    } else if (op == "h.eq") {
        vec!["h", "op", 2, 2, 0, 0]
    } else if (op == "h.equal") {
        vec!["h", "op", 2, 2, 1, 16]
    } else if (op == "h.f64.box") {
        vec!["h", "op", 1, 1, 28, 17]
    } else if (op == "h.f64.unbox") {
        vec!["h", "op", 1, 1, 32, 0]
    } else if (op == "h.fuel") {
        vec!["h", "op", 0, 1, 32, 16]
    } else if (op == "h.ge") {
        vec!["h", "op", 2, 2, 32, 0]
    } else if (op == "h.gt") {
        vec!["h", "op", 2, 2, 32, 0]
    } else if (op == "h.is") {
        vec!["h", "op", 2, 2, 0, 0]
    } else if (op == "h.le") {
        vec!["h", "op", 2, 2, 32, 0]
    } else if (op == "h.lt") {
        vec!["h", "op", 2, 2, 32, 0]
    } else if (op == "h.mul") {
        vec!["h", "op", 2, 2, 60, 17]
    } else if (op == "h.mod") {
        vec!["h", "op", 2, 2, 60, 17]
    } else if (op == "h.map.get") {
        vec!["h", "op", 2, 2, 33, 16]
    } else if (op == "h.map.put") {
        vec!["h", "op", 3, 3, 60, 17]
    } else if (op == "h.map.put.reuse") {
        vec!["h", "op", 3, 3, 62, 19]
    } else if (op == "h.mv.call") {
        vec!["h", "op", 1, -1, 127, 17]
    } else {
        None
    }
}

/// Operation metadata table for AIR-H h.n*..h.z* ops (predicates, refinement, strings, structs, vectors).
pub fn xa_air_op_info_h_nz(op: Val) -> Val {
    if (op == "h.null?") {
        vec!["h", "op", 1, 1, 0, 0]
    } else if (op == "h.num.eq") {
        vec!["h", "op", 2, 2, 32, 0]
    } else if (op == "h.ne") {
        vec!["h", "op", 2, 2, 0, 0]
    } else if (op == "h.refine") {
        vec!["h", "op", 2, 2, 0, 4]
    } else if (op == "h.rev.reuse") {
        vec!["h", "op", 1, 2, 62, 19]
    } else if (op == "h.sub") {
        vec!["h", "op", 2, 2, 60, 17]
    } else if (op == "h.str.len") {
        vec!["h", "op", 1, 1, 32, 0]
    } else if (op == "h.str.byte") {
        vec!["h", "op", 2, 2, 32, 0]
    } else if (op == "h.str.cat") {
        vec!["h", "op", 2, -1, 60, 17]
    } else if (op == "h.struct.new") {
        vec!["h", "op", 1, -1, 60, 17]
    } else if (op == "h.struct.get") {
        vec!["h", "op", 2, 3, 32, 0]
    } else if (op == "h.vec.new") {
        vec!["h", "op", 0, -1, 60, 17]
    } else if (op == "h.vec.ref") {
        vec!["h", "op", 2, 2, 33, 16]
    } else if (op == "h.vec.len") {
        vec!["h", "op", 1, 1, 32, 0]
    } else if (op == "h.vec.set") {
        vec!["h", "op", 3, 3, 60, 17]
    } else if (op == "h.vec.set.reuse") {
        vec!["h", "op", 3, 3, 62, 19]
    } else {
        None
    }
}

/// Dispatches AIR-H operation descriptor lookup by prefix character to keep Stage-0 cond chains shallow.
pub fn xa_air_op_info_h(op: Val) -> Val {
    if ((op.len() < 3) || (!(al_at(op, 1) == 46))) {
        None
    } else {
        let c2 = al_at(op, 2);
        if (c2 == 99) {
            xa_air_op_info_h_c(op)
        } else if (c2 == 102) {
            if ((op.len() >= 4) && (al_at(op, 3) == 120)) {
                xa_air_op_info_h_fx(op)
            } else {
                xa_air_op_info_h_am(op)
            }
        } else if (c2 <= 109) {
            xa_air_op_info_h_am(op)
        } else {
            xa_air_op_info_h_nz(op)
        }
    }
}

/// Operation metadata table for AIR-L l.a*..l.e* ops (integer arithmetic, alloc, bitcasts, CAS, casts).
pub fn xa_air_op_info_l_ae(op: Val) -> Val {
    if (op == "l.add") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.add.ovf") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.add.c") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.and") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.alloc") {
        vec!["l", "op", 2, 2, 28, 17]
    } else if (op == "l.alloc.fill") {
        vec!["l", "op", 3, 3, 28, 17]
    } else if (op == "l.addr") {
        vec!["l", "op", 1, 1, 0, 0]
    } else if (op == "l.alloca") {
        vec!["l", "op", 1, 1, 0, 1024]
    } else if (op == "l.bitcast") {
        vec!["l", "op", 1, 2, 0, 0]
    } else if (op == "l.bswap") {
        vec!["l", "op", 1, 1, 0, 0]
    } else if (op == "l.cas") {
        vec!["l", "op", 5, 5, 131, 24]
    } else if (op == "l.clz") {
        vec!["l", "op", 1, 1, 0, 0]
    } else if (op == "l.ctz") {
        vec!["l", "op", 1, 1, 0, 0]
    } else if (op == "l.cycles") {
        vec!["l", "op", 0, 0, 129, 528]
    } else if (op == "l.clo.self") {
        vec!["l", "op", 0, 0, 0, 0]
    } else if (op == "l.cpu.has") {
        vec!["l", "op", 1, 1, 0, 0]
    } else if (op == "l.cvt.i64.f64") {
        vec!["l", "op", 1, 1, 0, 0]
    } else if (op == "l.cvt.f64.i64") {
        vec!["l", "op", 1, 1, 0, 0]
    } else if (op == "l.cvt.f32.f64") {
        vec!["l", "op", 1, 1, 0, 0]
    } else if (op == "l.cvt.f64.f32") {
        vec!["l", "op", 1, 1, 0, 0]
    } else if (op == "l.eq") {
        vec!["l", "op", 2, 2, 0, 0]
    } else {
        None
    }
}

/// Operation metadata table for AIR-L l.f*..l.l* ops (floats, fences, heap/frame pointers, loads).
pub fn xa_air_op_info_l_fl(op: Val) -> Val {
    if (op == "l.fadd") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.fsub") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.fmul") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.fdiv") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if ((op == "l.fsqrt") || (op == "l.ffloor") || (op == "l.fceil") || (op == "l.ftrunc")) {
        vec!["l", "op", 1, 1, 0, 0]
    } else if (op == "l.fma") {
        vec!["l", "op", 3, 3, 0, 0]
    } else if (op == "l.fmsub") {
        vec!["l", "op", 3, 3, 0, 0]
    } else if (op == "l.f16.widen") {
        vec!["l", "op", 1, 1, 0, 0]
    } else if (op == "l.f16.narrow") {
        vec!["l", "op", 1, 1, 0, 0]
    } else if (op == "l.fcmp") {
        vec!["l", "op", 2, 3, 0, 0]
    } else if (op == "l.fmin") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.fmax") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.fence") {
        vec!["l", "op", 0, 1, 128, 24]
    } else if (op == "l.fp.get") {
        vec!["l", "op", 0, 0, 1, 1040]
    } else if (op == "l.fix.word") {
        vec!["l", "op", 1, 1, 0, 0]
    } else if (op == "l.ge") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.gt") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.hp.get") {
        vec!["l", "op", 0, 0, 1, 1040]
    } else if (op == "l.hp.set") {
        vec!["l", "op", 1, 1, 16, 1040]
    } else if (op == "l.hl.get") {
        vec!["l", "op", 0, 0, 1, 1040]
    } else if (op == "l.hl.set") {
        vec!["l", "op", 1, 1, 16, 1040]
    } else if (op == "l.i64.to.ptr") {
        vec!["l", "op", 1, 1, 0, 1024]
    } else if (op == "l.icache.flush") {
        vec!["l", "op", 2, 2, 128, 1024]
    } else if (op == "l.isa") {
        vec!["l", "op", 0, 4, 131, 1552]
    } else if (op == "l.le") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.lt") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.load") {
        vec!["l", "op", 3, 3, 1, 16]
    } else if (op == "l.load.imm") {
        vec!["l", "op", 3, 3, 0, 0]
    } else if (op == "l.load.vol") {
        vec!["l", "op", 3, 3, 129, 528]
    } else if (op == "l.loadx") {
        vec!["l", "op", 4, 5, 1, 16]
    } else if (op == "l.load.acq") {
        vec!["l", "op", 3, 3, 129, 24]
    } else if (op == "l.load.sc") {
        vec!["l", "op", 3, 3, 129, 24]
    } else {
        None
    }
}

/// Operation metadata table for AIR-L l.m*..l.p* ops (memcpy/memset, multiply, bitwise, raw pointer math).
pub fn xa_air_op_info_l_mp(op: Val) -> Val {
    if (op == "l.memcpy") {
        vec!["l", "op", 3, 3, 3, 16]
    } else if (op == "l.memset") {
        vec!["l", "op", 3, 3, 2, 16]
    } else if (op == "l.mul") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.mul.ovf") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.mulh") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.ne") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.neg") {
        vec!["l", "op", 1, 1, 0, 0]
    } else if (op == "l.not") {
        vec!["l", "op", 1, 1, 0, 0]
    } else if (op == "l.or") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.popcnt") {
        vec!["l", "op", 1, 1, 0, 0]
    } else if (op == "l.ptr.to.i64") {
        vec!["l", "op", 1, 1, 0, 1024]
    } else if (op == "l.ptr.add") {
        vec!["l", "op", 2, 2, 0, 1024]
    } else {
        None
    }
}

/// Operation metadata table for AIR-L l.r*..l.s* ops (shifts, signed div/rem, select, stores, syscalls).
pub fn xa_air_op_info_l_rs(op: Val) -> Val {
    if (op == "l.rotr32") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.sar") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.sdiv") {
        vec!["l", "op", 2, 2, 32, 0]
    } else if (op == "l.select") {
        vec!["l", "op", 3, 3, 0, 0]
    } else if (op == "l.sext") {
        vec!["l", "op", 1, 2, 0, 0]
    } else if (op == "l.shl") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.shr") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.spin-hint") {
        vec!["l", "op", 0, 0, 128, 24]
    } else if (op == "l.srem") {
        vec!["l", "op", 2, 2, 32, 0]
    } else if (op == "l.store") {
        vec!["l", "op", 4, 4, 2, 16]
    } else if (op == "l.store.vol") {
        vec!["l", "op", 4, 4, 130, 528]
    } else if (op == "l.storex") {
        vec!["l", "op", 5, 6, 2, 16]
    } else if (op == "l.store.wb") {
        vec!["l", "op", 3, 4, 2, 16]
    } else if (op == "l.store.rel") {
        vec!["l", "op", 4, 4, 130, 24]
    } else if (op == "l.store.sc") {
        vec!["l", "op", 4, 4, 130, 24]
    } else if (op == "l.sub") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.sub.ovf") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.sub.c") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.sym.addr") {
        vec!["l", "op", 1, 1, 0, 1024]
    } else if (op == "l.sys") {
        vec!["l", "op", 1, 7, 227, 16]
    } else {
        None
    }
}

/// Operation metadata table for AIR-L l.t*..l.z* ops (tagging, TC access, unsigned div/rem, atomics, casts).
pub fn xa_air_op_info_l_tz(op: Val) -> Val {
    if (op == "l.tag") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.tc.load") {
        vec!["l", "op", 1, 3, 1, 16]
    } else if (op == "l.tc.store") {
        vec!["l", "op", 2, 4, 2, 16]
    } else if (op == "l.trunc") {
        vec!["l", "op", 1, 2, 0, 0]
    } else if (op == "l.udiv") {
        vec!["l", "op", 2, 2, 32, 0]
    } else if (op == "l.uge") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.ugt") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.ule") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.ult") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.umulh") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.urem") {
        vec!["l", "op", 2, 2, 32, 0]
    } else if (op == "l.val.bits") {
        vec!["l", "op", 1, 1, 0, 0]
    } else if (op == "l.val.from.i64") {
        vec!["l", "op", 1, 1, 0, 1024]
    } else if (op == "l.xadd") {
        vec!["l", "op", 4, 4, 131, 24]
    } else if (op == "l.xchg") {
        vec!["l", "op", 4, 4, 131, 24]
    } else if (op == "l.xor") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "l.zext") {
        vec!["l", "op", 1, 2, 0, 0]
    } else {
        None
    }
}

/// Dispatches AIR-L operation descriptor lookup across the five alphabetical sub-tables.
pub fn xa_air_op_info_l(op: Val) -> Val {
    if ((op.len() < 3) || (!(al_at(op, 1) == 46))) {
        None
    } else {
        let c2 = al_at(op, 2);
        if (c2 <= 101) {
            xa_air_op_info_l_ae(op)
        } else if (c2 <= 108) {
            xa_air_op_info_l_fl(op)
        } else if (c2 <= 112) {
            xa_air_op_info_l_mp(op)
        } else if (c2 <= 115) {
            xa_air_op_info_l_rs(op)
        } else {
            xa_air_op_info_l_tz(op)
        }
    }
}

/// Operation metadata table for AIR-L SIMD vector ops (v.*). `v.widen` widens the low lanes of a vector to
/// double-width lanes (f32 -> f64 exactly, i32 -> i64 sign-extended); `v.or` is the lane-wise bitwise OR; `v.extract` reads lane k (scalar type) or the k-th narrower sub-vector (vector type);
/// `v.div` / `v.sqrt` are the lane-wise IEEE-754 `(vec f64 2)` (or x86-64 `(vec f64 4)`) quotient and square root (each
/// lane exactly `l.fdiv` / `l.fsqrt`); `v.zeroupper` marks the end of a 256-bit region (x86-64 `vzeroupper`, a no-op elsewhere).
/// `v.sdot` accumulates signed i16/i8 dot products in i32 lanes; FP16 conversions have separate width and lane rules.
pub fn xa_air_op_info_v(op: Val) -> Val {
    if (op == "v.load") {
        vec!["l", "op", 3, 3, 1, 16]
    } else if (op == "v.store") {
        vec!["l", "op", 4, 4, 2, 16]
    } else if (op == "v.add") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "v.sub") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "v.mul") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "v.div") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "v.sqrt") {
        vec!["l", "op", 1, 1, 0, 0]
    } else if (op == "v.min") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "v.max") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "v.or") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "v.and") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "v.xor") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "v.fma") {
        vec!["l", "op", 3, 3, 0, 0]
    } else if (op == "v.sdot") {
        vec!["l", "op", 3, 3, 0, 0]
    } else if (op == "v.f16.widen") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "v.f16.narrow") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "v.broadcast") {
        vec!["l", "op", 1, 2, 0, 0]
    } else if (op == "v.pack") {
        vec!["l", "op", 3, 3, 0, 0]
    } else if (op == "v.packh") {
        vec!["l", "op", 3, 3, 0, 0]
    } else if (op == "v.cmpeq") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "v.cmpgt") {
        vec!["l", "op", 2, 2, 0, 0]
    } else if (op == "v.movemask") {
        vec!["l", "op", 1, 2, 0, 0]
    } else if (op == "v.reduce") {
        vec!["l", "op", 1, 3, 0, 0]
    } else if (op == "v.widen") {
        vec!["l", "op", 1, 2, 0, 0]
    } else if (op == "v.extract") {
        vec!["l", "op", 3, 3, 0, 0]
    } else if (op == "v.zeroupper") {
        vec!["l", "op", 0, 0, 128, 0]
    } else {
        None
    }
}

/// Operation metadata table for direct, unboxed, closure, runtime, and external C call instructions.
pub fn xa_air_op_info_call(op: Val) -> Val {
    if (op == "call") {
        vec!["both", "op", 1, -1, 127, 17]
    } else if (op == "call.u") {
        vec!["both", "op", 1, -1, 127, 17]
    } else if (op == "call.clo") {
        vec!["both", "op", 1, -1, 127, 17]
    } else if (op == "call.rt") {
        vec!["both", "op", 1, -1, 127, 17]
    } else if (op == "call.ext") {
        vec!["l", "op", 2, -1, 127, 1041]
    } else if (op == "call.ext.raw") {
        vec!["l", "op", 2, -1, 35, 1040]
    } else {
        None
    }
}

/// Operation metadata table for all AIR block terminators (jump, br, switch, ret, tailcalls, trap, etc.).
pub fn xa_air_op_info_term(op: Val) -> Val {
    if (op == "jump") {
        vec!["both", "term", 1, -1, 0, 0]
    } else if (op == "br") {
        vec!["both", "term", 3, 3, 0, 0]
    } else if (op == "switch") {
        vec!["both", "term", 2, -1, 0, 0]
    } else if (op == "ret") {
        vec!["both", "term", 0, -1, 0, 0]
    } else if (op == "tailcall") {
        vec!["both", "term", 1, -1, 127, 16]
    } else if (op == "tailcall.u") {
        vec!["both", "term", 1, -1, 127, 16]
    } else if (op == "tailcall.clo") {
        vec!["both", "term", 1, -1, 127, 16]
    } else if (op == "tailcall.rt") {
        vec!["both", "term", 1, -1, 127, 16]
    } else if (op == "h.catch-ret") {
        vec!["h", "term", 0, -1, 280, 17]
    } else if (op == "trap") {
        vec!["both", "term", 1, -1, 288, 16]
    } else if (op == "unreachable") {
        vec!["both", "term", 0, 0, 256, 0]
    } else {
        None
    }
}

/// Top-level operation table lookup returning (level cat min-args max-args eff-mask flags) for any opcode.
pub fn xa_air_op_info(op: Val) -> Val {
    if ((!stringp(op)) || (op.len() == 0)) {
        None
    } else {
        let c0 = al_at(op, 0);
        if (c0 == 104) {
            xa_air_op_info_h(op)
        } else if (c0 == 108) {
            xa_air_op_info_l(op)
        } else if (c0 == 118) {
            xa_air_op_info_v(op)
        } else if (c0 == 99) {
            xa_air_op_info_call(op)
        } else {
            xa_air_op_info_term(op)
        }
    }
}

/// Formats a verifier diagnostic prefixed with [AIR verify], function name, optional block, and src span.
pub fn xa_air_v_err_fmt(fn_name: Val, blk_name: Val, src: Val, msg: String) -> String {
    let p0 = concat("[AIR verify] ", fn_name.to_string());
    let p1 = (if blk_name.is_none() { p0 } else { xa_cat4(p0, " (", blk_name.to_string(), ")") });
    let spos = (if numberp(src) { src } else { (if (vecp(src) && (src.len() >= 2) && al_eq(src[0], sym("inl"))) { src[1] } else { src }) });
    let p2 = (if spos.is_none() { p1 } else { xa_cat4(p1, " (src ", spos.to_string(), ")") });
    xa_cat3(p2, ": ", msg)
}

/// Prepends a formatted AIR verifier diagnostic message to the accumulated error list.
pub fn xa_air_v_push_err(errs: XaAirStrList, fn_name: Val, blk_name: Val, src: Val, msg: String) -> XaAirStrList {
    cons(xa_air_v_err_fmt(fn_name, blk_name, src, msg), errs)
}

/// Returns the number of basic blocks whether stored as a vector or a plain list.
pub fn xa_air_v_nblks(blocks: Val) -> i64 {
    if vecp(blocks) {
        blocks.len()
    } else {
        xa_list_len(blocks)
    }
}

/// Indexes the i-th basic block in the compiler's vector representation or in a list fixture.
pub fn xa_air_v_blk_at(blocks: Val, i: i64) -> Val {
    if pairp(blocks) {
        nth(i, blocks)
    } else if blocks.is_none() {
        None
    } else {
        al_vec_ref(blocks, i)
    }
}

/// Returns the instruction count of a block whether stored as a vector or a list.
pub fn xa_air_v_ninsts(insts: Val) -> i64 {
    if vecp(insts) {
        insts.len()
    } else {
        xa_list_len(insts)
    }
}

/// Indexes the i-th instruction in the compiler's vector representation or in a list fixture.
pub fn xa_air_v_inst_at(insts: Val, i: i64) -> Val {
    if pairp(insts) {
        nth(i, insts)
    } else if insts.is_none() {
        None
    } else {
        al_vec_ref(insts, i)
    }
}

/// Safely extracts the SSA name from a (name type [facts]) parameter entry.
pub fn xa_air_v_param_name(p: Val) -> Val {
    if pairp(p) {
        head(p)
    } else {
        None
    }
}

/// Safely extracts the AIR type from a parameter entry.
pub fn xa_air_v_param_type(p: Val) -> Val {
    if (pairp(p) && pairp(tail(p))) {
        nth(1, p)
    } else {
        None
    }
}

/// Safely extracts the refinement fact list from a parameter entry.
pub fn xa_air_v_param_facts(p: Val) -> Val {
    if (pairp(p) && pairp(tail(p)) && pairp(tail(tail(p)))) {
        nth(2, p)
    } else {
        None
    }
}

/// Safely extracts the SSA variable name from a (name type) instruction destination.
pub fn xa_air_v_dst_name(d: Val) -> Val {
    if pairp(d) {
        head(d)
    } else {
        None
    }
}

/// Safely extracts the leading tag symbol (var, imm-i, blk-ref, etc.) from a parsed operand.
pub fn xa_air_v_op_tag(op: Val) -> Val {
    if pairp(op) {
        head(op)
    } else {
        None
    }
}

/// Reads the first payload field, returning nil on a short or malformed operand (inline cadr, zero `rt_b_nth` call).
pub fn xa_air_v_op_arg1(op: Val) -> Val {
    if pairp(op) {
        let d = tail(op);
        if pairp(d) {
            head(d)
        } else {
            None
        }
    } else {
        None
    }
}

/// Reads the second payload field, returning nil on a short or malformed operand (inline caddr, zero `rt_b_nth` call).
pub fn xa_air_v_op_arg2(op: Val) -> Val {
    if pairp(op) {
        let d = tail(op);
        if pairp(d) {
            let d2 = tail(d);
            if pairp(d2) {
                head(d2)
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

/// Linearly tests whether a value is equal to any element of a list.
pub fn xa_air_v_in_list_p<A>(x: A, xs: Vec<A>) -> bool {
    if xs.is_none() {
        None
    } else if (x == head(xs)) {
        true
    } else {
        xa_air_v_in_list_p(x, tail(xs))
    }
}

/// Tail-recursively deduplicates a list of integer block IDs while preserving first-seen order.
pub fn xa_air_v_dedup_ints_loop(xs: XaAirIntList, seen: Val, acc: XaAirIntList) -> XaAirIntList {
    if xs.is_none() {
        reverse(acc)
    } else {
        let x = head(xs);
        if (!(al_truthy(&(xa_sb_has_p(x, seen))))) {
            xa_air_v_dedup_ints_loop(tail(xs), xa_sb_put(x, true, seen), cons(x, acc))
        } else {
            xa_air_v_dedup_ints_loop(tail(xs), seen, acc)
        }
    }
}

/// Removes duplicate integer IDs from a list while preserving order.
pub fn xa_air_v_dedup_ints(xs: XaAirIntList) -> XaAirIntList {
    xa_air_v_dedup_ints_loop(xs, None, None)
}

/// Tests bare tags and pair heads without formatting the whole pair for a normal tag key.
pub fn xa_air_v_has_tag_p(items: Vec<Val>, key: String) -> bool {
    if items.is_none() {
        None
    } else {
        let it = head(items);
        if al_truthy(&(if pairp(it) {
            if (head(it).to_string() == key) {
                true
            } else {
                if al_truthy(&(al_or(string_eq_at(key, 0, "("), || string_eq_at(key, 0, "'")))) {
                    (it.to_string() == key)
                } else {
                    None
                }
            }
        } else {
            (it.to_string() == key)
        })) {
            true
        } else {
            xa_air_v_has_tag_p(tail(items), key)
        }
    }
}

/// Looks up a (key val) pair in an attribute or fact list, returning (t . val) or nil.
pub fn xa_air_v_get_tag_val(items: Vec<Val>, key: String) -> Val {
    if items.is_none() {
        None
    } else {
        let it = head(items);
        let tail_2 = (if pairp(it) { tail(it) } else { None });
        if (pairp(tail_2) && (head(it).to_string() == key)) {
            cons(true, head(tail_2))
        } else {
            xa_air_v_get_tag_val(tail(items), key)
        }
    }
}

/// Counts how many (key ...) pair entries in a list match a given tag name.
pub fn xa_air_v_count_tag(items: Vec<Val>, key: String, acc: i64) -> i64 {
    if items.is_none() {
        acc
    } else {
        let it = head(items);
        if (pairp(it) && (head(it).to_string() == key)) {
            xa_air_v_count_tag(tail(items), key, al_wrap((acc + 1)))
        } else {
            xa_air_v_count_tag(tail(items), key, acc)
        }
    }
}

/// Tests whether an attribute list contains a given attribute key.
pub fn xa_air_v_has_attr_p(attrs: Vec<Val>, key: String) -> bool {
    xa_air_v_has_tag_p(attrs, key)
}

/// Retrieves the value associated with a key in an attribute list as (t . val) or nil.
pub fn xa_air_v_get_attr(attrs: Vec<Val>, key: String) -> Val {
    xa_air_v_get_tag_val(attrs, key)
}

/// Tests whether a refinement fact list contains a given fact name.
pub fn xa_air_v_has_fact_p(facts: Vec<Val>, fname: String) -> bool {
    xa_air_v_has_tag_p(facts, fname)
}

/// Retrieves the payload of a structured refinement fact as (t . val) or nil.
pub fn xa_air_v_get_fact(facts: Vec<Val>, fname: String) -> Val {
    xa_air_v_get_tag_val(facts, fname)
}

/// Removes a key from a map-backed verifier set, treating nil as the empty set.
pub fn xa_air_v_set_del(k: Val, m: Val) -> Val {
    if m.is_none() {
        None
    } else {
        map_del(m, k)
    }
}

/// Removes all block parameter SSA names from a map set (killing block-entry definitions).
pub fn xa_air_v_set_del_params(params: Val, m: Val) -> Val {
    if params.is_none() {
        m
    } else {
        xa_air_v_set_del_params(tail(params), xa_air_v_set_del(xa_air_v_param_name(head(params)), m))
    }
}

/// Removes all instruction destination SSA names from a map set (killing instruction definitions).
pub fn xa_air_v_set_del_dsts(dsts: Val, m: Val) -> Val {
    if dsts.is_none() {
        m
    } else {
        xa_air_v_set_del_dsts(tail(dsts), xa_air_v_set_del(xa_air_v_dst_name(head(dsts)), m))
    }
}

/// Computes the union of two map-backed verifier sets with first-map values winning: one native unsorted `map-merge`
/// (m2 overwritten by m1), avoiding a redundant pre-merge subset allocation.
pub fn xa_air_v_set_union(m1: Val, m2: Val, ordered_keys: Val) -> Val {
    if (m1.is_none() || (m1.len() == 0)) {
        if m2.is_none() {
            HashMap::new()
        } else {
            m2
        }
    } else if (m2.is_none() || (m2.len() == 0) || al_eq(m1, m2)) {
        m1
    } else {
        map_merge(m2, m1)
    }
}

/// True when every key of the non-empty map `m1` is a key of the map `m2` (one native unsorted merge).
pub fn xa_air_v_set_keys_sub_p(m1: Val, m2: Val) -> Val {
    (al_eq(m1, m2) || ((map_merge(m2, m1)).len() == m2.len()))
}

/// Retains keys present in both maps while keeping values from the first map.
pub fn xa_air_v_set_inter_loop(keys: Val, m1: Val, m2: Val, acc: Val) -> Val {
    if keys.is_none() {
        acc
    } else {
        let k = head(keys);
        let h1 = xa_sb_get(k, m1);
        if ((!h1.is_none()) && al_truthy(&(xa_sb_has_p(k, m2)))) {
            xa_air_v_set_inter_loop(tail(keys), m1, m2, xa_sb_put(k, tail(h1), acc))
        } else {
            xa_air_v_set_inter_loop(tail(keys), m1, m2, acc)
        }
    }
}

/// Computes the intersection of two map-backed verifier sets (values from the first map): `m1` itself when its keys
/// all lie in `m2`, else a scan of the smaller map's keys.
pub fn xa_air_v_set_inter(m1: Val, m2: Val, ordered_keys: Val) -> Val {
    if (m1.is_none() || (m1.len() == 0)) {
        HashMap::new()
    } else if (m2.is_none() || (m2.len() == 0)) {
        HashMap::new()
    } else if (m1.len() <= m2.len()) {
        if al_truthy(&(xa_air_v_set_keys_sub_p(m1, m2))) {
            m1
        } else {
            xa_air_v_set_inter_loop(map_keys(m1), m1, m2, HashMap::new())
        }
    } else {
        xa_air_v_set_inter_loop(map_keys(m2), m1, m2, HashMap::new())
    }
}

/// Tests set equality between two map-backed sets via cardinality and key containment.
pub fn xa_air_v_set_eq_p(m1: Val, m2: Val, ordered_keys: Val) -> Val {
    let n1 = (if m1.is_none() { 0 } else { m1.len() });
    let n2 = (if m2.is_none() { 0 } else { m2.len() });
    if (!(n1 == n2)) {
        None
    } else if (n1 == 0) {
        true
    } else {
        xa_air_v_set_keys_sub_p(m1, m2)
    }
}

/// True when `new`, the xa-air-v-set-union of the set `old` (nil for empty) with another set, has more members than
/// `old`: a union contains `old`, so equal sizes mean equal sets and no key scan is needed.
pub fn xa_air_v_set_grew_p(old: Val, new: Val) -> Val {
    (!((if old.is_none() { 0 } else { old.len() }) == (if new.is_none() { 0 } else { new.len() })))
}

/// Pushes a block ID onto a dataflow worklist if not already queued, updating the membership map.
pub fn xa_air_v_wl_push(b: Val, wl: Val, in_wl: Val) -> Val {
    if (!(al_truthy(&(xa_sb_has_p(b, in_wl))))) {
        cons(cons(b, wl), xa_sb_put(b, true, in_wl))
    } else {
        cons(wl, in_wl)
    }
}

/// Enqueues a list of block IDs onto a deduplicated dataflow worklist.
pub fn xa_air_v_wl_push_list(bs: Val, wl: Val, in_wl: Val) -> Val {
    if bs.is_none() {
        cons(wl, in_wl)
    } else {
        let p = xa_air_v_wl_push(head(bs), wl, in_wl);
        xa_air_v_wl_push_list(tail(bs), head(p), tail(p))
    }
}

/// Initializes a deduplicated dataflow worklist and membership map from an ordered block list.
pub fn xa_air_v_wl_init_loop(bs: Val, wl: Val, in_wl: Val) -> Val {
    if bs.is_none() {
        cons(reverse(wl), in_wl)
    } else {
        let b = head(bs);
        if (!(al_truthy(&(xa_sb_has_p(b, in_wl))))) {
            xa_air_v_wl_init_loop(tail(bs), cons(b, wl), xa_sb_put(b, true, in_wl))
        } else {
            xa_air_v_wl_init_loop(tail(bs), wl, in_wl)
        }
    }
}

/// Records unique SSA destination names of an instruction into a seen-set and ordered list.
pub fn xa_air_v_collect_all_vars_dsts(dsts: Val, seen: Val, acc: Val) -> Val {
    if dsts.is_none() {
        cons(seen, acc)
    } else {
        let nm = xa_air_v_dst_name(head(dsts));
        if (!(al_truthy(&(xa_sb_has_p(nm, seen))))) {
            xa_air_v_collect_all_vars_dsts(tail(dsts), xa_sb_put(nm, true, seen), cons(nm, acc))
        } else {
            xa_air_v_collect_all_vars_dsts(tail(dsts), seen, acc)
        }
    }
}

/// Records unique SSA parameter names into a seen-set and ordered list.
pub fn xa_air_v_collect_all_vars_params(params: Val, seen: Val, acc: Val) -> Val {
    if params.is_none() {
        cons(seen, acc)
    } else {
        let nm = xa_air_v_param_name(head(params));
        if (!(al_truthy(&(xa_sb_has_p(nm, seen))))) {
            xa_air_v_collect_all_vars_params(tail(params), xa_sb_put(nm, true, seen), cons(nm, acc))
        } else {
            xa_air_v_collect_all_vars_params(tail(params), seen, acc)
        }
    }
}

/// Collects unique SSA variable names defined across a block's instruction array.
pub fn xa_air_v_collect_all_vars_insts(insts: Val, i: Val, n: Val, seen: Val, acc: Val) -> Val {
    if (i >= n) {
        cons(seen, acc)
    } else {
        let inst = xa_air_v_inst_at(insts, i);
        let res = xa_air_v_collect_all_vars_dsts(xa_air_inst_dsts(inst), seen, acc);
        xa_air_v_collect_all_vars_insts(insts, al_wrap((i + 1)), n, head(res), tail(res))
    }
}

/// Collects all SSA variable names defined across every block when valord is not pre-populated.
pub fn xa_air_v_collect_all_vars_blks(blocks: Val, b: Val, nb: Val, seen: Val, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        let blk = xa_air_v_blk_at(blocks, b);
        let r1 = xa_air_v_collect_all_vars_params(xa_air_blk_params(blk), seen, acc);
        let insts = xa_air_blk_insts(blk);
        let r2 = xa_air_v_collect_all_vars_insts(insts, 0, xa_air_v_ninsts(insts), head(r1), tail(r1));
        xa_air_v_collect_all_vars_blks(blocks, al_wrap((b + 1)), nb, head(r2), tail(r2))
    }
}

/// Returns the function's canonical SSA variable order, scanning blocks if valord is absent.
pub fn xa_air_v_ordered_vars(fn_: Val) -> Val {
    let vo = xa_air_fn_valord(fn_);
    if (!vo.is_none()) {
        vo
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        xa_air_v_collect_all_vars_blks(blocks, 0, xa_air_v_nblks(blocks), None, None)
    }
}

/// Looks up an SSA variable's metadata tuple (vid ty facts blk idx op) in valtbl (nil when absent or without a table).
pub fn xa_air_v_val_entry(vname: Val, valtbl: Val) -> Val {
    if valtbl.is_none() {
        None
    } else {
        valtbl.get(vname)
    }
}

/// Looks up an SSA variable's declared AIR type from valtbl; nth already handles an absent entry.
pub fn xa_air_v_val_type(vname: Val, valtbl: Val) -> Val {
    nth(1, (if valtbl.is_none() { None } else { valtbl.get(vname) }))
}

/// Looks up an SSA variable's declared refinement facts from valtbl.
pub fn xa_air_v_val_facts(vname: Val, valtbl: Val) -> Val {
    nth(2, (if valtbl.is_none() { None } else { valtbl.get(vname) }))
}

/// Infers an operand's AIR type from valtbl for SSA vars or from immediate literal tags.
pub fn xa_air_v_op_type(op: Val, valtbl: Val) -> Val {
    let tag = xa_air_v_op_tag(op);
    if al_eq(tag, sym("var")) {
        xa_air_v_val_type(xa_air_v_op_arg1(op), valtbl)
    } else if al_eq(tag, sym("imm-i")) {
        "i64"
    } else if al_eq(tag, sym("imm-f")) {
        "f64"
    } else if al_eq(tag, sym("imm-nil")) {
        "val"
    } else if al_eq(tag, sym("imm-t")) {
        "val"
    } else if al_eq(tag, sym("imm-sym")) {
        "val"
    } else if al_eq(tag, sym("imm-str")) {
        "val"
    } else if al_eq(tag, sym("imm-data")) {
        "val"
    } else {
        None
    }
}

/// Tests whether a non-nil AIR type equals a given scalar type name.
pub fn xa_air_v_type_is_p(ty: Val, name: Val) -> Val {
    ((!ty.is_none()) && (ty.to_string() == name))
}

/// Checks whether a static data kind represents a tagged heap `val` constant.
pub fn xa_air_v_data_kind_val_p(kind: Val) -> Val {
    (
        (kind == "string") ||
        (
            (kind == "bytes") ||
            (
                (kind == "symbol") ||
                (
                    (kind == "bigint") ||
                    (
                        (kind == "u8-vec") ||
                        (
                            (kind == "i32-vec") ||
                            ((kind == "i64-vec") || ((kind == "pair") || ((kind == "vec") || (kind == "map"))))
                        )
                    )
                )
            )
        )
    )
}

/// Checks whether an operand evaluates to a tagged `val`, resolving `imm-data` via the module data-kind map.
pub fn xa_air_v_op_is_val_p(op: Val, valtbl: Val, data_map: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("imm-data")) {
        let kind = xa_sb_get_val(xa_air_v_op_arg1(op), data_map);
        xa_air_v_data_kind_val_p(kind)
    } else {
        xa_air_v_type_is_p(xa_air_v_op_type(op, valtbl), "val")
    }
}

/// Tests whether a type is one of the unboxed raw integer types (i8, i16, i32, i64).
pub fn xa_air_v_raw_int_type_p(ty: Val) -> Val {
    let s = (if stringp(ty) { ty } else { (if symbolp(ty) { ty.to_string() } else { "" }) });
    ((s == "i64") || ((s == "i32") || ((s == "i16") || (s == "i8"))))
}

/// Tests whether a type is an unboxed scalar float type (f32 or f64).
pub fn xa_air_v_float_type_p(ty: Val) -> Val {
    let s = (if stringp(ty) { ty } else { (if symbolp(ty) { ty.to_string() } else { "" }) });
    ((s == "f64") || (s == "f32"))
}

/// Tests whether a type is a structured (vec elem lanes) SIMD vector type.
pub fn xa_air_v_vec_type_p(ty: Val) -> Val {
    (pairp(ty) && ((head(ty) == sym("vec")) && (pairp(tail(ty)) && pairp(tail(tail(ty))))))
}

/// Identifies the signed-dot and FP16 conversion ops that use the W13-D operand shape checks.
pub fn xa_air_v_typing_w13_op_p(opstr: Val) -> bool {
    (
        (opstr == "v.sdot") ||
        (
            (opstr == "v.f16.widen") ||
            ((opstr == "v.f16.narrow") || ((opstr == "l.f16.widen") || (opstr == "l.f16.narrow")))
        )
    )
}

/// True when `ty` is exactly the vector type `(vec EL N)`.
pub fn xa_air_v_vec_shape_p(ty: Val, el: String, n: i64) -> bool {
    if al_truthy(&(xa_air_v_vec_type_p(ty))) {
        (((nth(1, ty)).to_string() == el) && (nth(2, ty) == n))
    } else {
        None
    }
}

/// Operand and result types of the W13-D ops (Section 8.1): `v.sdot` into `(vec i32 4)` from i16x8 or i8x16 pairs,
/// the f16 widen/narrow lane forms between `(vec i16 8)` and `(vec f32 4)`, and the scalar `i64` <-> `f32` forms.
pub fn xa_air_v_check_inst_typing_w13(inst: Val, valtbl: Val, fn_name: Val, blk_name: Val, errs: Val) -> Val {
    let opstr = xa_air_inst_op(inst).to_string();
    let args = xa_air_inst_args(inst);
    let dsts = xa_air_inst_dsts(inst);
    let src = xa_air_inst_src(inst);
    let d0ty = (if (pairp(dsts) && tail(dsts).is_none()) { xa_air_v_param_type(head(dsts)) } else { None });
    let nargs = xa_list_len(args);
    let t0 = (if (nargs >= 1) { xa_air_v_op_type(nth(0, args), valtbl) } else { None });
    let t1 = (if (nargs >= 2) { xa_air_v_op_type(nth(1, args), valtbl) } else { None });
    let t2 = (if (nargs >= 3) { xa_air_v_op_type(nth(2, args), valtbl) } else { None });
    let ok = (if (opstr == "v.sdot") { if (nargs == 3) {
        if al_truthy(&(xa_air_v_vec_shape_p(d0ty, "i32", 4))) {
            if al_truthy(&(xa_air_v_vec_shape_p(t0, "i32", 4))) {
                al_or(
                    if al_truthy(&(xa_air_v_vec_shape_p(t1, "i16", 8))) {
                        xa_air_v_vec_shape_p(t2, "i16", 8)
                    } else {
                        None
                    },
                    || if al_truthy(&(xa_air_v_vec_shape_p(t1, "i8", 16))) {
                        xa_air_v_vec_shape_p(t2, "i8", 16)
                    } else {
                        None
                    }
                )
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    } } else { (if (opstr == "v.f16.widen") { {
        let h = nth(1, args);
        if (nargs == 2) {
            if al_truthy(&(xa_air_v_vec_shape_p(d0ty, "f32", 4))) {
                if al_truthy(&(xa_air_v_vec_shape_p(t0, "i16", 8))) {
                    (
                        al_eq(xa_air_v_op_tag(h), sym("imm-i")) &&
                        ((xa_air_v_op_arg1(h) == 0) || (xa_air_v_op_arg1(h) == 1))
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
    } } else { (if (opstr == "v.f16.narrow") { if (nargs == 2) {
        if al_truthy(&(xa_air_v_vec_shape_p(d0ty, "i16", 8))) {
            if al_truthy(&(xa_air_v_vec_shape_p(t0, "f32", 4))) {
                xa_air_v_vec_shape_p(t1, "f32", 4)
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    } } else { (if (opstr == "l.f16.widen") { if (nargs == 1) {
        if al_truthy(&(xa_air_v_type_is_p(d0ty, "f32"))) {
            xa_air_v_type_is_p(t0, "i64")
        } else {
            None
        }
    } else {
        None
    } } else { if (nargs == 1) {
        if al_truthy(&(xa_air_v_type_is_p(d0ty, "i64"))) {
            xa_air_v_type_is_p(t0, "f32")
        } else {
            None
        }
    } else {
        None
    } }) }) }) });
    if al_truthy(&(ok)) {
        errs
    } else {
        xa_air_v_push_err(errs, fn_name, blk_name, src, concat(opstr, " has invalid operand or result types"))
    }
}

/// Whether a `v.extract` sub-vector result is 4, 8 or 16 bytes (the part sizes both backends move as one unit).
pub fn xa_air_v_extract_part_bytes_ok_p(vty: Val) -> Val {
    let ety = (nth(1, vty)).to_string();
    let eb = (if ((ety == "i8") || (ety == "u8")) { 1 } else { (if (ety == "i16") { 2 } else { (if ((ety == "i32") || (ety == "f32")) { 4 } else { 8 }) }) });
    let nb = (eb * nth(2, vty));
    ((nb == 4) || ((nb == 8) || (nb == 16)))
}

/// Tests whether a type belongs to the FP/SIMD register class (scalar float or vector).
pub fn xa_air_v_fp_type_p(ty: Val) -> Val {
    al_or(xa_air_v_float_type_p(ty), || xa_air_v_vec_type_p(ty))
}

/// Enforces the ABI limit of at most 8 GPR-class and 8 FP-class multi-value returns.
pub fn xa_air_v_check_mv_counts(gcnt: Val, fcnt: Val, ctx: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    let e1 = if (gcnt > 8) {
        xa_air_v_push_err(errs, fn_name, blk_name, src, xa_cat4(ctx, " exceeds max 8 GPR-class return values (got ", gcnt.to_string(), ")"))
    } else {
        errs
    };
    if (fcnt > 8) {
        xa_air_v_push_err(e1, fn_name, blk_name, src, xa_cat4(ctx, " exceeds max 8 FP-class return values (got ", fcnt.to_string(), ")"))
    } else {
        e1
    }
}

/// Tallies GPR-class vs. FP-class return slots across a function's return type signature.
pub fn xa_air_v_count_mv_types(tys: Val, gcnt: Val, fcnt: Val) -> Val {
    if tys.is_none() {
        cons(gcnt, fcnt)
    } else if al_truthy(&(xa_air_v_fp_type_p(head(tys)))) {
        xa_air_v_count_mv_types(tail(tys), gcnt, al_wrap((fcnt + 1)))
    } else {
        xa_air_v_count_mv_types(tail(tys), al_wrap((gcnt + 1)), fcnt)
    }
}

/// Tallies GPR-class vs. FP-class return slots across the operands of a ret terminator.
pub fn xa_air_v_count_mv_ops(ops: Val, valtbl: Val, gcnt: Val, fcnt: Val) -> Val {
    if ops.is_none() {
        cons(gcnt, fcnt)
    } else {
        let ty = xa_air_v_op_type(head(ops), valtbl);
        if al_truthy(&(xa_air_v_fp_type_p(ty))) {
            xa_air_v_count_mv_ops(tail(ops), valtbl, gcnt, al_wrap((fcnt + 1)))
        } else {
            xa_air_v_count_mv_ops(tail(ops), valtbl, al_wrap((gcnt + 1)), fcnt)
        }
    }
}

/// Tallies GPR-class vs. FP-class return slots across the destinations of a multi-value call.
pub fn xa_air_v_count_mv_dsts(dsts: Val, gcnt: Val, fcnt: Val) -> Val {
    if dsts.is_none() {
        cons(gcnt, fcnt)
    } else {
        let ty = xa_air_v_param_type(head(dsts));
        if al_truthy(&(xa_air_v_fp_type_p(ty))) {
            xa_air_v_count_mv_dsts(tail(dsts), gcnt, al_wrap((fcnt + 1)))
        } else {
            xa_air_v_count_mv_dsts(tail(dsts), al_wrap((gcnt + 1)), fcnt)
        }
    }
}

/// Counts overflow qwords spilled into TC extra-args beyond 6 GPR and 8 XMM parameter registers.
pub fn xa_air_v_extra_qwords_params(params: Val, gidx: Val, fidx: Val, eidx: Val) -> Val {
    if params.is_none() {
        eidx
    } else {
        let ty = xa_air_v_param_type(head(params));
        if al_truthy(&(xa_air_v_vec_type_p(ty))) {
            if (fidx < 8) {
                xa_air_v_extra_qwords_params(tail(params), gidx, al_wrap((fidx + 1)), eidx)
            } else {
                xa_air_v_extra_qwords_params(tail(params), gidx, al_wrap((fidx + 1)), al_wrap((eidx + 2)))
            }
        } else if al_truthy(&(xa_air_v_float_type_p(ty))) {
            if (fidx < 8) {
                xa_air_v_extra_qwords_params(tail(params), gidx, al_wrap((fidx + 1)), eidx)
            } else {
                xa_air_v_extra_qwords_params(tail(params), gidx, al_wrap((fidx + 1)), al_wrap((eidx + 1)))
            }
        } else if (gidx < 6) {
            xa_air_v_extra_qwords_params(tail(params), al_wrap((gidx + 1)), fidx, eidx)
        } else {
            xa_air_v_extra_qwords_params(tail(params), al_wrap((gidx + 1)), fidx, al_wrap((eidx + 1)))
        }
    }
}

/// Counts overflow qwords needed in TC extra-args for a call site's argument operands.
pub fn xa_air_v_extra_qwords_ops(ops: Val, valtbl: Val, gidx: Val, fidx: Val, eidx: Val) -> Val {
    if ops.is_none() {
        eidx
    } else {
        let ty = xa_air_v_op_type(head(ops), valtbl);
        if al_truthy(&(xa_air_v_vec_type_p(ty))) {
            if (fidx < 8) {
                xa_air_v_extra_qwords_ops(tail(ops), valtbl, gidx, al_wrap((fidx + 1)), eidx)
            } else {
                xa_air_v_extra_qwords_ops(tail(ops), valtbl, gidx, al_wrap((fidx + 1)), al_wrap((eidx + 2)))
            }
        } else if al_truthy(&(xa_air_v_float_type_p(ty))) {
            if (fidx < 8) {
                xa_air_v_extra_qwords_ops(tail(ops), valtbl, gidx, al_wrap((fidx + 1)), eidx)
            } else {
                xa_air_v_extra_qwords_ops(tail(ops), valtbl, gidx, al_wrap((fidx + 1)), al_wrap((eidx + 1)))
            }
        } else if (gidx < 6) {
            xa_air_v_extra_qwords_ops(tail(ops), valtbl, al_wrap((gidx + 1)), fidx, eidx)
        } else {
            xa_air_v_extra_qwords_ops(tail(ops), valtbl, al_wrap((gidx + 1)), fidx, al_wrap((eidx + 1)))
        }
    }
}

/// Verifies that overflow call arguments fit within the 1024-qword TC extra-args buffer.
pub fn xa_air_v_check_extra_args(eidx: Val, ctx: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if (eidx > 1024) {
        xa_air_v_push_err(errs, fn_name, blk_name, src, concat(ctx, ": Too many call arguments (max 1030; extra-args exceeds 1024 qwords)"))
    } else {
        errs
    }
}

/// Extracts all referenced SSA variable names from operands, descending into blk-ref and sw-arm args.
pub fn xa_air_v_collect_vars_wl(wl: Val, acc: Val) -> Val {
    if wl.is_none() {
        reverse(acc)
    } else {
        let op = head(wl);
        let rem = tail(wl);
        let tag = xa_air_v_op_tag(op);
        if al_eq(tag, sym("var")) {
            xa_air_v_collect_vars_wl(rem, cons(xa_air_v_op_arg1(op), acc))
        } else if al_eq(tag, sym("blk-ref")) {
            xa_air_v_collect_vars_wl(xa_append_fast(xa_air_v_op_arg2(op), rem), acc)
        } else if al_eq(tag, sym("sw-arm")) {
            let bref = xa_air_v_op_arg2(op);
            if al_eq(xa_air_v_op_tag(bref), sym("blk-ref")) {
                xa_air_v_collect_vars_wl(xa_append_fast(xa_air_v_op_arg2(bref), rem), acc)
            } else {
                xa_air_v_collect_vars_wl(rem, acc)
            }
        } else {
            xa_air_v_collect_vars_wl(rem, acc)
        }
    }
}

/// Returns all SSA variable names read by an instruction's operands.
pub fn xa_air_v_inst_vars(inst: Val) -> Val {
    xa_air_v_collect_vars_wl(xa_air_inst_args(inst), None)
}

/// Returns all SSA variable names read by a block terminator's operands and branch arguments.
pub fn xa_air_v_term_vars(term: Val) -> Val {
    xa_air_v_collect_vars_wl(xa_air_term_args(term), None)
}

/// Extracts the flags bitmask (field 5) from an xa-air-op-info descriptor.
pub fn xa_air_v_op_flags(info: Val) -> Val {
    if pairp(info) {
        let t5 = tail(tail(tail(tail(tail(info)))));
        if pairp(t5) {
            head(t5)
        } else {
            0
        }
    } else {
        0
    }
}

/// Extracts the default effect bitmask (field 4) from an xa-air-op-info descriptor.
pub fn xa_air_v_op_eff(info: Val) -> Val {
    if pairp(info) {
        let t4 = tail(tail(tail(tail(info))));
        if pairp(t4) {
            head(t4)
        } else {
            0
        }
    } else {
        0
    }
}

/// Extracts an optional extra capability tag (field 6) from an op descriptor if present.
pub fn xa_air_v_op_extra_cap(info: Val) -> Val {
    if pairp(info) {
        let t5 = tail(tail(tail(tail(tail(info)))));
        if (pairp(t5) && pairp(tail(t5))) {
            head(tail(t5))
        } else {
            None
        }
    } else {
        None
    }
}

/// Extracts the target function or runtime symbol name from the leading argument of a call op.
pub fn xa_air_v_callee_name(args: Val) -> Val {
    if args.is_none() {
        None
    } else {
        let a0 = head(args);
        let tag = xa_air_v_op_tag(a0);
        if (al_eq(tag, sym("imm-sym")) || al_eq(tag, sym("imm-str"))) {
            xa_air_v_op_arg1(a0).to_string()
        } else if stringp(a0) {
            a0
        } else if symbolp(a0) {
            a0.to_string()
        } else {
            None
        }
    }
}

/// Tests whether an opcode is a direct function call or tailcall (call, call.u, tailcall, tailcall.u).
pub fn xa_air_v_call_op_p(opstr: Val) -> Val {
    (
        (opstr == "call") ||
        ((opstr == "call.u") || ((opstr == "tailcall") || (opstr == "tailcall.u")))
    )
}

/// Module function an op charges at its effective mask: a direct call's callee, or the module function an h.clo.new
/// packs (xa-air-v-clo-local) other than a (dyn Trait) thunk (whose packing charges nothing); nil for anything else.
pub fn xa_air_v_eff_dep(opstr: Val, args: Val, fn_map: Val) -> Val {
    let clo = (opstr == "h.clo.new");
    let cn = if (al_truthy(&(clo)) || al_truthy(&(xa_air_v_call_op_p(opstr)))) {
        xa_air_v_callee_name(args)
    } else {
        None
    };
    if (stringp(cn) &&
        (!(al_truthy(&(clo)) && al_truthy(&(xa_air_v_dyn_thunk_p(cn))))) &&
        (!((if al_truthy(&(clo)) { xa_air_v_clo_local(cn, fn_map) } else { xa_sb_get_val(cn, fn_map) }).is_none()))) {
        cn
    } else {
        None
    }
}

/// True for an h.clo.new target name that never denotes a module function: a `__xa_b_*` builtin alias, which every
/// backend resolves to the builtin's closure first, or an `__acr_b_*` ACR builtin closure, which the ACR backends' label
/// map (xa-acr-all-bclo-fn-lbls) binds over any module function of that name.
pub fn xa_air_v_clo_builtin_name_p(name: Val) -> Val {
    al_or(string_eq_at(name, 0, "__xa_b_"), || string_eq_at(name, 0, "__acr_b_"))
}

/// Module function record an h.clo.new of `name` packs, resolved as the backends' closure labels are: nil for a builtin
/// closure name (xa-air-v-clo-builtin-name-p), even when a module function has that name.
pub fn xa_air_v_clo_local(name: Val, fn_map: Val) -> Val {
    if (stringp(name) && (!al_truthy(&(xa_air_v_clo_builtin_name_p(name))))) {
        xa_sb_get_val(name, fn_map)
    } else {
        None
    }
}

/// Compiler-validated sibling signature `(arity rets caps)` an h.clo.new of `name` packs when it names neither a module
/// function nor a builtin closure, or nil.
pub fn xa_air_v_clo_ext(name: Val, fn_map: Val) -> Val {
    if (stringp(name) &&
        (!al_truthy(&(xa_air_v_clo_builtin_name_p(name)))) &&
        (xa_sb_get_val(name, fn_map)).is_none()) {
        xa_sb_get_val(name, xa_sb_get_val(sym("xa-verify-extern-sigs"), fn_map))
    } else {
        None
    }
}

/// True when `nm` is a compiler-generated `(dyn Trait)` vtable thunk (`__xat_dyn_*`): user source cannot name it,
/// and packing a dyn value does not charge the thunk's capabilities (each dyn method call charges its own effects).
pub fn xa_air_v_dyn_thunk_p(nm: Val) -> Val {
    (
        stringp(nm) &&
        (
            (nm.len() > 10) &&
            ((&nm[0..10] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xat_dyn_")
        )
    )
}

/// True for a capability mask, a fixnum in 0..1023.
pub fn xa_air_v_cap_mask_p(m: Val) -> Val {
    (numberp(m) && ((m >= 0) && (m <= 1023)))
}

/// Declared caps of the module function an h.clo.new charges at its effective mask (xa-air-v-eff-dep): the lowering
/// copies them onto the op's (cap ...) / (caps ...) attrs, so those attrs may name them too; 0 for any other op.
pub fn xa_air_v_clo_decl_mask(opstr: Val, args: Val, fn_map: Val) -> Val {
    let dep = (if (opstr == "h.clo.new") { xa_air_v_eff_dep(opstr, args, fn_map) } else { None });
    let d = (if dep.is_none() { None } else { xa_air_fn_caps(xa_sb_get_val(dep, fn_map)) });
    if al_truthy(&(xa_air_v_cap_mask_p(d))) {
        d
    } else {
        0
    }
}

/// Capabilities an op's (cap ...) / (caps ...) attrs may name: the function's own, plus, once the module's effective
/// masks are attached to `fn-map`, the declared caps of the module function an h.clo.new packs (xa-air-v-clo-decl-mask).
/// Unknown names and bits beyond both still fail, and the target's effective mask is charged separately.
pub fn xa_air_v_attr_allowed(opstr: Val, args: Val, fn_caps: Val, fn_map: Val) -> Val {
    if ((opstr == "h.clo.new") &&
        al_truthy(&(xa_air_v_cap_mask_p(fn_caps))) &&
        (!((xa_sb_get_val(sym("xa-verify-eff-caps"), fn_map)).is_none()))) {
        (fn_caps | xa_air_v_clo_decl_mask(opstr, args, fn_map))
    } else {
        fn_caps
    }
}

/// Bits of the mask `req` that `allowed` does not grant (fs-rw also granting fs-ro, as xa-air-cap-allowed-p reads it).
pub fn xa_air_v_cap_minus(req: Val, allowed: Val) -> Val {
    al_wrap((req - (req & (if ((allowed & 4) == 0) { allowed } else { (allowed | 2) }))))
}

/// The function map a module's functions are verified against, with an unprivileged module's effective capability masks
/// (xa-air-v-eff-caps-map) attached; every module-level verifier entry builds it this way, so they agree.
pub fn xa_air_v_attach_eff_caps(funcs: Val, fn_map: Val, priv_p: Val) -> Val {
    if al_truthy(&(priv_p)) {
        fn_map
    } else {
        map_put(fn_map, sym("xa-verify-eff-caps"), xa_air_v_eff_caps_map(funcs, fn_map))
    }
}

/// Mask a capability requirement charges (nil, a mask, a name or a list of them) OR'ed onto `acc`.
pub fn xa_air_v_req_mask(req: Val, acc: Val) -> Val {
    if req.is_none() {
        acc
    } else if pairp(req) {
        xa_air_v_req_mask(tail(req), (acc | xa_air_v_cap_atom_mask(head(req))))
    } else {
        (acc | xa_air_v_cap_atom_mask(req))
    }
}

/// Mask one capability (a mask or a name) charges; an unknown name or a nested list, which the verifier's own check
/// rejects, charges all 10 bits.
pub fn xa_air_v_cap_atom_mask(r: Val) -> Val {
    if numberp(r) {
        r
    } else if pairp(r) {
        1023
    } else {
        let b = xa_air_cap_bit(r.to_string());
        if (b == 0) {
            1023
        } else {
            b
        }
    }
}

/// Mask of the (cap ...) / (caps ...) attrs of an op, as the AIR verifier checks them, OR'ed onto `acc`.
pub fn xa_air_v_attrs_req_mask(attrs: Val, acc: Val) -> Val {
    if attrs.is_none() {
        acc
    } else {
        let a = head(attrs);
        xa_air_v_attrs_req_mask(tail(attrs), (if (!pairp(a)) { acc } else { (if ((head(a).to_string() == "cap") && pairp(tail(a))) { xa_air_v_req_mask(nth(1, a), acc) } else { (if (head(a).to_string() == "caps") { xa_air_v_req_mask(tail(a), acc) } else { acc }) }) }))
    }
}

/// Seed map of xa-air-v-eff-fp: the name of each `(name own . deps)` summary of `ss` to its own mask (OR'ed when a
/// name repeats).
pub fn xa_air_v_eff_seed(ss: Val, em: Val) -> Val {
    if ss.is_none() {
        em
    } else {
        let s = head(ss);
        xa_air_v_eff_seed(tail(ss), map_put(em, head(s), ((if em.contains_key(head(s)) { em.get(head(s)) } else { 0 }) | nth(1, s))))
    }
}

/// Least fixpoint of the capability summaries `ss` from the seed `em`: each mask grows by its dependencies' masks until a
/// sweep changes none (masks only grow, so it ends); an unknown dependency charges all 10 bits.
pub fn xa_air_v_eff_fp(ss: Val, em: Val) -> Val {
    let r = xa_air_v_eff_sweep(ss, em, None);
    if al_truthy(&(tail(r))) {
        xa_air_v_eff_fp(ss, head(r))
    } else {
        head(r)
    }
}

/// One sweep of xa-air-v-eff-fp over `ss`, returning `(em . changed)`.
pub fn xa_air_v_eff_sweep(ss: Val, em: Val, chg: Val) -> Val {
    if ss.is_none() {
        cons(em, chg)
    } else {
        let s = head(ss);
        let old = em.get(head(s));
        let new = xa_air_v_eff_deps_or(tail(tail(s)), em, old);
        if (new == old) {
            xa_air_v_eff_sweep(tail(ss), em, chg)
        } else {
            xa_air_v_eff_sweep(tail(ss), map_put(em, head(s), new), true)
        }
    }
}

/// `acc` OR'ed with the masks in `em` of the names `deps`.
pub fn xa_air_v_eff_deps_or(deps: Val, em: Val, acc: Val) -> Val {
    if deps.is_none() {
        acc
    } else {
        xa_air_v_eff_deps_or(tail(deps), em, (acc | (if em.contains_key(head(deps)) { em.get(head(deps)) } else { 1023 })))
    }
}

/// `(name own . deps)` summaries of `funcs` onto `acc`: own is the body's charges plus the declared !dyn, or the declared
/// caps alone (every bit when not a mask) for a body with a direct call out of the module.
pub fn xa_air_v_eff_summs(funcs: Val, fn_map: Val, acc: Val) -> Val {
    if funcs.is_none() {
        acc
    } else {
        let f = head(funcs);
        let d = xa_air_fn_caps(f);
        let bs = xa_air_fn_blocks(f);
        let s = if numberp(d) {
            xa_air_v_eff_blks(bs, 0, xa_air_v_nblks(bs), fn_map, cons((d & 256), None))
        } else {
            sym("unk")
        };
        xa_air_v_eff_summs(tail(funcs), fn_map, cons(
            cons(
                xa_air_fn_name(f),
                (if al_eq(s, sym("unk")) { vec![(if numberp(d) { d } else { 1023 })] } else { s })
            ),
            acc
        ))
    }
}

/// Effective capability masks (name -> mask) of `funcs`, the least fixpoint the frontend's transitive inference
/// (xa-fncap-fp-loop) computes: calling or packing a function that declares more than it uses needs only what it uses.
pub fn xa_air_v_eff_caps_map(funcs: Val, fn_map: Val) -> Val {
    let ss = xa_air_v_eff_summs(funcs, fn_map, None);
    xa_air_v_eff_fp(ss, xa_air_v_eff_seed(ss, HashMap::new()))
}

/// Capability mask a call or closure of module function `name` (record `f`) needs: its effective mask when the module's
/// xa-air-v-eff-caps-map is attached to `fn-map`, else its declared caps.
pub fn xa_air_v_fn_eff_caps(name: Val, f: Val, fn_map: Val) -> Val {
    let em = xa_sb_get_val(sym("xa-verify-eff-caps"), fn_map);
    let m = (if ((!em.is_none()) && em.contains_key(name)) { em.get(name) } else { None });
    if numberp(m) {
        m
    } else {
        xa_air_fn_caps(f)
    }
}

/// Tests whether an instruction opcode is any non-tail call (call, call.u, call.clo, call.rt, call.ext, call.ext.raw, h.mv.call).
pub fn xa_air_v_any_call_op_p(opstr: Val) -> Val {
    (
        (opstr == "call") ||
        (
            (opstr == "call.u") ||
            (
                (opstr == "call.clo") ||
                (
                    (opstr == "call.rt") ||
                    ((opstr == "call.ext") || ((opstr == "call.ext.raw") || (opstr == "h.mv.call")))
                )
            )
        )
    )
}

/// Tests whether a terminator opcode is any tailcall variant.
pub fn xa_air_v_tailcall_op_p(opstr: Val) -> Val {
    (
        (opstr == "tailcall") ||
        ((opstr == "tailcall.u") || ((opstr == "tailcall.clo") || (opstr == "tailcall.rt")))
    )
}

/// Extracts and ORs numeric (eff ...)/(effects ...) override masks from an instruction's attributes.
pub fn xa_air_v_attr_eff_mask(attrs: Val, acc: Val, found_p: Val) -> Val {
    if attrs.is_none() {
        cons(found_p, acc)
    } else {
        let a = head(attrs);
        if (pairp(a) &&
            ((head(a).to_string() == "eff") || (head(a).to_string() == "effects")) &&
            pairp(tail(a))) {
            let v = nth(1, a);
            if numberp(v) {
                xa_air_v_attr_eff_mask(tail(attrs), (acc | v), true)
            } else {
                xa_air_v_attr_eff_mask(tail(attrs), acc, found_p)
            }
        } else {
            xa_air_v_attr_eff_mask(tail(attrs), acc, found_p)
        }
    }
}

/// Shares the safepoint rules with callers that have already decoded the opcode flags.
pub fn xa_air_v_safepoint_op_p(inst: Val, opstr: Val, flags: Val, fn_map: Val, priv_p: Val) -> Val {
    if ((opstr == "call") || (opstr == "call.u")) {
        let cname = xa_air_v_callee_name(xa_air_inst_args(inst));
        let callee = (if cname.is_none() { None } else { xa_sb_get_val(cname, fn_map) });
        if callee.is_none() {
            true
        } else {
            let ceff = xa_air_fn_effects(callee);
            if (!ceff.is_none()) {
                if (!((ceff & 28) == 0)) {
                    true
                } else {
                    xa_air_v_has_attr_p(xa_air_inst_attrs(inst), "safepoint")
                }
            } else {
                None
            }
        }
    } else if ((opstr == "call.clo") || (opstr == "h.mv.call")) {
        true
    } else if (opstr == "call.ext") {
        true
    } else if (opstr == "call.ext.raw") {
        None
    } else if (opstr == "call.rt") {
        if priv_p.is_none() {
            true
        } else {
            let attrs = xa_air_inst_attrs(inst);
            let ng = xa_air_v_get_attr(attrs, "nogc");
            (!((!ng.is_none()) &&
                (!tail(ng).is_none()) &&
                ((tail(xa_air_v_attr_eff_mask(attrs, 0, None)) & 28) == 0) &&
                (xa_air_v_has_attr_p(attrs, "safepoint")).is_none()))
        }
    } else if ((opstr == "l.alloc") || (opstr == "l.alloc.fill")) {
        true
    } else {
        ((!((flags & 65) == 0)) || (opstr == "h.arena.exit"))
    }
}

/// Determines whether an instruction can trigger GC, honoring callee effects and privileged nogc attrs.
pub fn xa_air_v_is_safepoint_p(inst: Val, fn_map: Val, priv_p: Val) -> Val {
    let op = xa_air_inst_op(inst);
    xa_air_v_safepoint_op_p(inst, op.to_string(), xa_air_v_op_flags(xa_air_op_info(op)), fn_map, priv_p)
}

/// Determines whether the opcode or its attributes consume a unique operand in place.
pub fn xa_air_v_consuming_op_p(opstr: Val, flags: Val, attrs: Val) -> Val {
    if (!((flags & 2) == 0)) {
        true
    } else {
        if (opstr == "h.vec.set.reuse") {
            true
        } else {
            if (opstr == "h.map.put.reuse") {
                true
            } else {
                if (opstr == "h.rev.reuse") {
                    true
                } else {
                    if (!attrs.is_none()) {
                        {
                            let rattr = xa_air_v_get_attr(attrs, "reuse");
                            if ((!rattr.is_none()) && (!tail(rattr).is_none())) {
                                true
                            } else {
                                al_or(xa_air_v_in_list_p("reuse", attrs), || xa_air_v_in_list_p(sym("reuse"), attrs))
                            }
                        }
                    } else {
                        None
                    }
                }
            }
        }
    }
}

/// Determines whether an instruction consumes a unique operand in place (reuse flag, op, or attr).
pub fn xa_air_v_is_consuming_p(inst: Val) -> Val {
    let op = xa_air_inst_op(inst);
    xa_air_v_consuming_op_p(op.to_string(), xa_air_v_op_flags(xa_air_op_info(op)), xa_air_inst_attrs(inst))
}

/// For an SSA value defined by h.refine, returns (parent-var . refined-fact) for refinement-chain walks.
pub fn xa_air_v_refine_info(vname: Val, valtbl: Val, blocks: Val) -> Val {
    let ve = xa_air_v_val_entry(vname, valtbl);
    if ve.is_none() {
        None
    } else {
        let def_op = (nth(5, ve)).to_string();
        let def_blk = nth(3, ve);
        let def_idx = nth(4, ve);
        if ((def_op == "h.refine") && (def_blk >= 0) && (def_idx >= 0)) {
            let blk = xa_air_v_blk_at(blocks, def_blk);
            let inst = xa_air_v_inst_at(xa_air_blk_insts(blk), def_idx);
            let args = xa_air_inst_args(inst);
            let p_op = (if pairp(args) { head(args) } else { None });
            let f_op = (if (pairp(args) && pairp(tail(args))) { nth(1, args) } else { None });
            let pname = (if al_eq(xa_air_v_op_tag(p_op), sym("var")) { xa_air_v_op_arg1(p_op) } else { None });
            let rfact = (if al_eq(xa_air_v_op_tag(f_op), sym("imm-fact")) { xa_air_v_op_arg1(f_op) } else { None });
            cons(pname, rfact)
        } else {
            None
        }
    }
}

/// Walks an SSA value's h.refine chain (up to 64 steps, cycle-guarded) to fetch a structured fact by key.
pub fn xa_air_v_chain_get_fact_loop(vname: Val, key: Val, valtbl: Val, blocks: Val, visited: Val, steps: Val) -> Val {
    if (vname.is_none() || (steps >= 64) || al_truthy(&(xa_sb_has_p(vname, visited)))) {
        None
    } else {
        let vf = xa_air_v_val_facts(vname, valtbl);
        let h0 = xa_air_v_get_fact(vf, key);
        if (!h0.is_none()) {
            h0
        } else {
            let ri = xa_air_v_refine_info(vname, valtbl, blocks);
            if ri.is_none() {
                None
            } else {
                let rf = tail(ri);
                let h1 = (if rf.is_none() { None } else { xa_air_v_get_fact(vec![rf], key) });
                if (!h1.is_none()) {
                    h1
                } else {
                    xa_air_v_chain_get_fact_loop(head(ri), key, valtbl, blocks, xa_sb_put(vname, true, visited), al_wrap((steps + 1)))
                }
            }
        }
    }
}

/// Walks an SSA value's h.refine chain to test whether a named refinement fact holds on it or an ancestor.
pub fn xa_air_v_chain_has_fact_loop(vname: Val, key: Val, valtbl: Val, blocks: Val, visited: Val, steps: Val) -> Val {
    if (vname.is_none() || (steps >= 64) || al_truthy(&(xa_sb_has_p(vname, visited)))) {
        None
    } else {
        let vf = xa_air_v_val_facts(vname, valtbl);
        if al_truthy(&(xa_air_v_has_fact_p(vf, key))) {
            true
        } else {
            let ri = xa_air_v_refine_info(vname, valtbl, blocks);
            if ri.is_none() {
                None
            } else {
                let rf = tail(ri);
                if ((!rf.is_none()) && al_truthy(&(xa_air_v_has_fact_p(vec![rf], key)))) {
                    true
                } else {
                    xa_air_v_chain_has_fact_loop(head(ri), key, valtbl, blocks, xa_sb_put(vname, true, visited), al_wrap((steps + 1)))
                }
            }
        }
    }
}

/// Follows h.refine parents to test whether an SSA value originates from h.const or static imm-data.
pub fn xa_air_v_val_const_origin_loop(vname: Val, valtbl: Val, blocks: Val, visited: Val, steps: Val) -> Val {
    if (vname.is_none() || (steps >= 64) || al_truthy(&(xa_sb_has_p(vname, visited)))) {
        None
    } else {
        let ve = xa_air_v_val_entry(vname, valtbl);
        if ve.is_none() {
            None
        } else {
            let def_op = (nth(5, ve)).to_string();
            if ((def_op == "h.const") || (def_op == "imm-data")) {
                true
            } else if (def_op == "h.refine") {
                let ri = xa_air_v_refine_info(vname, valtbl, blocks);
                if ri.is_none() {
                    None
                } else {
                    xa_air_v_val_const_origin_loop(head(ri), valtbl, blocks, xa_sb_put(vname, true, visited), al_wrap((steps + 1)))
                }
            } else {
                None
            }
        }
    }
}

/// Checks whether an SSA value is guaranteed immutable via an immutable fact or constant/static-data origin.
pub fn xa_air_v_val_immutable_p(vname: Val, valtbl: Val, blocks: Val) -> Val {
    al_or(
        xa_air_v_chain_has_fact_loop(vname, "immutable", valtbl, blocks, HashMap::new(), 0),
        || xa_air_v_val_const_origin_loop(vname, valtbl, blocks, HashMap::new(), 0)
    )
}

/// Walks h.refine links back to the underlying root SSA value for aliasing and ownership tracking.
pub fn xa_air_v_refine_root(vname: Val, valtbl: Val, blocks: Val, visited: Val, steps: Val) -> Val {
    if (vname.is_none() || (steps >= 64) || al_truthy(&(xa_sb_has_p(vname, visited)))) {
        vname
    } else {
        let ri = xa_air_v_refine_info(vname, valtbl, blocks);
        if (ri.is_none() || head(ri).is_none()) {
            vname
        } else {
            xa_air_v_refine_root(head(ri), valtbl, blocks, xa_sb_put(vname, true, visited), al_wrap((steps + 1)))
        }
    }
}

/// Tests whether an instruction's operand list contains any static imm-data reference.
pub fn xa_air_v_has_imm_data_arg_p(args: Val) -> Val {
    if args.is_none() {
        None
    } else if al_eq(xa_air_v_op_tag(head(args)), sym("imm-data")) {
        true
    } else {
        xa_air_v_has_imm_data_arg_p(tail(args))
    }
}

/// `(kind x k dst)` for `dst = l.shl|l.shr x k` with an i64 var x and dst and a constant count 1..63 (kind 'shl or
/// 'shr), else nil: one half of the 64-bit rotate idiom `xa-air-rotl-match` recognizes. The count is compared with
/// generic `>=`/`<=` because an `imm-i` past the fixnum range (a BigInt such as 2^62) is a valid i64 immediate.
pub fn xa_air_rot_half(ins: Val, valtbl: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    let ds = xa_air_inst_dsts(ins);
    if (((op == "l.shl") || (op == "l.shr")) &&
        pairp(ds) &&
        tail(ds).is_none() &&
        al_truthy(&(xa_air_type_eq_p(xa_air_v_param_type(head(ds)), "i64"))) &&
        pairp(args) &&
        pairp(tail(args)) &&
        tail(tail(args)).is_none() &&
        al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
        al_truthy(&(xa_air_type_eq_p(xa_air_v_op_type(head(args), valtbl), "i64"))) &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
        numberp(xa_air_v_op_arg1(nth(1, args))) &&
        (xa_air_v_op_arg1(nth(1, args)) >= 1) &&
        (xa_air_v_op_arg1(nth(1, args)) <= 63)) {
        vec![
            (if (op == "l.shl") { sym("shl") } else { sym("shr") }),
            xa_air_v_op_arg1(head(args)),
            xa_air_v_op_arg1(nth(1, args)),
            xa_air_v_dst_name(head(ds))
        ]
    } else {
        None
    }
}

/// Destination of `d = l.or|l.xor|l.add a b` (either operand order, i64 d), else nil. The two rotate halves have
/// disjoint bits, so all three combine ops give the same word.
pub fn xa_air_rot_comb(ins: Val, a: Val, b: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    let ds = xa_air_inst_dsts(ins);
    if (((op == "l.or") || (op == "l.xor") || (op == "l.add")) &&
        pairp(ds) &&
        tail(ds).is_none() &&
        al_truthy(&(xa_air_type_eq_p(xa_air_v_param_type(head(ds)), "i64"))) &&
        pairp(args) &&
        pairp(tail(args)) &&
        tail(tail(args)).is_none() &&
        al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
        (((xa_air_v_op_arg1(head(args)) == a) && (xa_air_v_op_arg1(nth(1, args)) == b)) ||
            ((xa_air_v_op_arg1(head(args)) == b) && (xa_air_v_op_arg1(nth(1, args)) == a)))) {
        xa_air_v_dst_name(head(ds))
    } else {
        None
    }
}

/// The 64-bit rotate idiom in the three adjacent instructions at index i: `a = l.shl x k` and `b = l.shr x (64 - k)`
/// in either order, then `d = l.or|l.xor|l.add a b`. Returns `(x k d a b)` (d = rotl(x, k) = rotr(x, 64 - k)) or
/// nil; a backend may emit one rotate for the three only after proving a and b have no other use.
pub fn xa_air_rotl_match(insts: Val, i: Val, n: Val, valtbl: Val) -> Val {
    if (al_wrap((i + 3)) > n) {
        None
    } else {
        let h0 = xa_air_rot_half(xa_air_v_inst_at(insts, i), valtbl);
        let h1 = if h0.is_none() {
            None
        } else {
            xa_air_rot_half(xa_air_v_inst_at(insts, al_wrap((i + 1))), valtbl)
        };
        if (h1.is_none() ||
            al_eq(head(h0), head(h1)) ||
            (!(nth(1, h0) == nth(1, h1))) ||
            (!(al_wrap((nth(2, h0) + nth(2, h1))) == 64))) {
            None
        } else {
            let d = xa_air_rot_comb(xa_air_v_inst_at(insts, al_wrap((i + 2))), nth(3, h0), nth(3, h1));
            if d.is_none() {
                None
            } else {
                vec![
                    nth(1, h0),
                    nth(2, (if al_eq(head(h0), sym("shl")) { h0 } else { h1 })),
                    d,
                    nth(3, h0),
                    nth(3, h1)
                ]
            }
        }
    }
}

/// Extracts outgoing CFG edges (target-bid arg-ops nil) from a terminator's blk-ref and sw-arm arguments.
pub fn xa_air_v_term_edges_loop(args: Val, blkidx: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        let a = head(args);
        let tag = xa_air_v_op_tag(a);
        if al_eq(tag, sym("blk-ref")) {
            let bid = xa_sb_get_val(xa_air_v_op_arg1(a), blkidx);
            if bid.is_none() {
                xa_air_v_term_edges_loop(tail(args), blkidx, acc)
            } else {
                xa_air_v_term_edges_loop(tail(args), blkidx, cons(vec![bid, xa_air_v_op_arg2(a), None], acc))
            }
        } else if al_eq(tag, sym("sw-arm")) {
            let bref = xa_air_v_op_arg2(a);
            if al_eq(xa_air_v_op_tag(bref), sym("blk-ref")) {
                let bid = xa_sb_get_val(xa_air_v_op_arg1(bref), blkidx);
                if bid.is_none() {
                    xa_air_v_term_edges_loop(tail(args), blkidx, acc)
                } else {
                    xa_air_v_term_edges_loop(tail(args), blkidx, cons(vec![bid, xa_air_v_op_arg2(bref), None], acc))
                }
            } else {
                xa_air_v_term_edges_loop(tail(args), blkidx, acc)
            }
        } else {
            xa_air_v_term_edges_loop(tail(args), blkidx, acc)
        }
    }
}

/// Extracts exception handler CFG edges (target-bid arg-ops t) from h.catch.enter arguments.
pub fn xa_air_v_inst_handler_edges_args(args: Val, blkidx: Val, acc: Val) -> Val {
    if args.is_none() {
        acc
    } else {
        let a = head(args);
        if al_eq(xa_air_v_op_tag(a), sym("blk-ref")) {
            let bid = xa_sb_get_val(xa_air_v_op_arg1(a), blkidx);
            if bid.is_none() {
                xa_air_v_inst_handler_edges_args(tail(args), blkidx, acc)
            } else {
                xa_air_v_inst_handler_edges_args(tail(args), blkidx, cons(vec![bid, xa_air_v_op_arg2(a), true], acc))
            }
        } else {
            xa_air_v_inst_handler_edges_args(tail(args), blkidx, acc)
        }
    }
}

/// Scans for the sole catch-enter opcode, collecting handler CFG edges and target IDs.
pub fn xa_air_v_catch_edges_insts(insts: Val, i: Val, n: Val, blkidx: Val, acc: Val, targets_m: Val) -> Val {
    if (i >= n) {
        cons(reverse(acc), targets_m)
    } else {
        let inst = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(inst);
        if ((if stringp(op) { op } else { op.to_string() }) == "h.catch.enter") {
            let hes = xa_air_v_inst_handler_edges_args(xa_air_inst_args(inst), blkidx, None);
            let ntm = (if pairp(hes) { xa_sb_put(head(head(hes)), true, targets_m) } else { targets_m });
            xa_air_v_catch_edges_insts(insts, al_wrap((i + 1)), n, blkidx, xa_rev_prepend(hes, acc), ntm)
        } else {
            xa_air_v_catch_edges_insts(insts, al_wrap((i + 1)), n, blkidx, acc, targets_m)
        }
    }
}

/// Projects an edge list to unique successors in first-seen order, without a map for ordinary branches.
pub fn xa_air_v_edges_to_succs(edges: Val, acc: Val) -> Val {
    if edges.is_none() {
        xa_air_v_dedup_ints(reverse(acc))
    } else if (acc.is_none() && tail(edges).is_none()) {
        vec![head(head(edges))]
    } else if (acc.is_none() && tail(tail(edges)).is_none()) {
        let first = head(head(edges));
        let second = head(head(tail(edges)));
        if (first == second) {
            vec![first]
        } else {
            vec![first, second]
        }
    } else {
        xa_air_v_edges_to_succs(tail(edges), cons(head(head(edges)), acc))
    }
}

/// Records a source block as a predecessor of each target block in the CFG predecessor map.
pub fn xa_air_v_add_preds(from_b: Val, tos: Val, preds_map: Val) -> Val {
    if tos.is_none() {
        preds_map
    } else {
        let to_b = head(tos);
        let cur = xa_sb_get_val(to_b, preds_map);
        xa_air_v_add_preds(from_b, tail(tos), xa_sb_put(to_b, cons(from_b, cur), preds_map))
    }
}

/// Records outgoing edges (from-b arg-ops handler-p) into each target block's incoming-edge list.
pub fn xa_air_v_add_in_edges(from_b: Val, edges: Val, in_edges_map: Val) -> Val {
    if edges.is_none() {
        in_edges_map
    } else {
        let ed = head(edges);
        let to_b = head(ed);
        let arg_ops = nth(1, ed);
        let handler_p = nth(2, ed);
        let cur = xa_sb_get_val(to_b, in_edges_map);
        xa_air_v_add_in_edges(from_b, tail(edges), xa_sb_put(to_b, cons(vec![from_b, arg_ops, handler_p], cur), in_edges_map))
    }
}

/// Reverses accumulated predecessor or incoming-edge lists across all blocks to restore block order.
pub fn xa_air_v_rev_map_lists(b: Val, nb: Val, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let xs = xa_sb_get_val(b, m);
        if (xs.is_none() || tail(xs).is_none()) {
            xa_air_v_rev_map_lists(al_wrap((b + 1)), nb, m)
        } else {
            xa_air_v_rev_map_lists(al_wrap((b + 1)), nb, xa_sb_put(b, reverse(xs), m))
        }
    }
}

/// Builds the full CFG representation (edges, succs, preds, in-edges, handler-targets) across all blocks.
/// A fresh build can prepend from the last block down; incremental callers retain the original accumulation order.
pub fn xa_air_v_build_cfg_loop(blocks: Val, b: Val, nb: Val, blkidx: Val, edges_m: Val, succs_m: Val, preds_m: Val, in_edges_m: Val, htargets_m: Val) -> Val {
    if ((b == 0) &&
        mapp(edges_m) &&
        mapp(succs_m) &&
        mapp(preds_m) &&
        mapp(in_edges_m) &&
        mapp(htargets_m) &&
        (edges_m.len() == 0) &&
        (succs_m.len() == 0) &&
        (preds_m.len() == 0) &&
        (in_edges_m.len() == 0) &&
        (htargets_m.len() == 0)) {
        xa_air_v_build_cfg_desc(blocks, al_wrap((nb - 1)), blkidx, edges_m, succs_m, preds_m, in_edges_m, htargets_m, true)
    } else {
        xa_air_v_build_cfg_opts(blocks, b, nb, blkidx, edges_m, succs_m, preds_m, in_edges_m, htargets_m, true)
    }
}

/// Build fresh predecessor and incoming-edge tables directly in canonical order. Reverse just a source's
/// edges when it has more than one: duplicate-target switch arms and handler edges must keep their order.
// local
fn xa_air_v_build_cfg_desc(blocks: Val, b: Val, blkidx: Val, edges_m: Val, succs_m: Val, preds_m: Val, in_edges_m: Val, htargets_m: Val, catch_p: Val) -> Val {
    if (b < 0) {
        vec![edges_m, succs_m, preds_m, in_edges_m, htargets_m]
    } else {
        let blk = xa_air_v_blk_at(blocks, b);
        let term = xa_air_blk_term(blk);
        let tedges = if term.is_none() {
            None
        } else {
            xa_air_v_term_edges_loop(xa_air_term_args(term), blkidx, None)
        };
        let cres = if al_truthy(&(catch_p)) {
            {
                let insts = xa_air_blk_insts(blk);
                xa_air_v_catch_edges_insts(insts, 0, xa_air_v_ninsts(insts), blkidx, None, htargets_m)
            }
        } else {
            None
        };
        let alledges = (if cres.is_none() { tedges } else { xa_append_fast(tedges, head(cres)) });
        let succs = xa_air_v_edges_to_succs(alledges, None);
        let incoming = (if (pairp(alledges) && pairp(tail(alledges))) { reverse(alledges) } else { alledges });
        xa_air_v_build_cfg_desc(blocks, al_wrap((b - 1)), blkidx, xa_sb_put(b, alledges, edges_m), xa_sb_put(b, succs, succs_m), xa_air_v_add_preds(b, succs, preds_m), xa_air_v_add_in_edges(b, incoming, in_edges_m), (if cres.is_none() { htargets_m } else { tail(cres) }), catch_p)
    }
}

/// Shares the CFG construction path while eliding the catch-edge rescan for a known catch-free function.
pub fn xa_air_v_build_cfg_opts(blocks: Val, b: Val, nb: Val, blkidx: Val, edges_m: Val, succs_m: Val, preds_m: Val, in_edges_m: Val, htargets_m: Val, catch_p: Val) -> Val {
    if (b >= nb) {
        vec![
            edges_m,
            succs_m,
            xa_air_v_rev_map_lists(0, nb, preds_m),
            xa_air_v_rev_map_lists(0, nb, in_edges_m),
            htargets_m
        ]
    } else {
        let blk = xa_air_v_blk_at(blocks, b);
        let term = xa_air_blk_term(blk);
        let tedges = if term.is_none() {
            None
        } else {
            xa_air_v_term_edges_loop(xa_air_term_args(term), blkidx, None)
        };
        let cres = if al_truthy(&(catch_p)) {
            {
                let insts = xa_air_blk_insts(blk);
                xa_air_v_catch_edges_insts(insts, 0, xa_air_v_ninsts(insts), blkidx, None, htargets_m)
            }
        } else {
            None
        };
        let alledges = (if cres.is_none() { tedges } else { xa_append_fast(tedges, head(cres)) });
        let succs = xa_air_v_edges_to_succs(alledges, None);
        xa_air_v_build_cfg_opts(blocks, al_wrap((b + 1)), nb, blkidx, xa_sb_put(b, alledges, edges_m), xa_sb_put(b, succs, succs_m), xa_air_v_add_preds(b, succs, preds_m), xa_air_v_add_in_edges(b, alledges, in_edges_m), (if cres.is_none() { htargets_m } else { tail(cres) }), catch_p)
    }
}

/// Iterative DFS computing reverse postorder (RPO) over reachable CFG blocks from the entry block.
pub fn xa_air_v_dfs_rpo_loop(stk: Val, visited: Val, post: Val, succs_m: Val) -> Val {
    if stk.is_none() {
        post
    } else {
        let top = head(stk);
        xa_air_v_dfs_rpo_cursor(head(top), tail(top), tail(stk), visited, post, succs_m)
    }
}

/// Keep the current DFS frame in arguments. Only descent saves a frame; already-visited edges
/// advance their cursor without allocating, preserving the original successor and RPO order.
// local
fn xa_air_v_dfs_rpo_cursor(b: Val, rem_s: Val, parents: Val, visited: Val, post: Val, succs_m: Val) -> Val {
    if rem_s.is_none() {
        let next = cons(b, post);
        if parents.is_none() {
            next
        } else {
            let top = head(parents);
            xa_air_v_dfs_rpo_cursor(head(top), tail(top), tail(parents), visited, next, succs_m)
        }
    } else {
        let s = head(rem_s);
        let rest = tail(rem_s);
        if al_truthy(&(xa_sb_has_p(s, visited))) {
            xa_air_v_dfs_rpo_cursor(b, rest, parents, visited, post, succs_m)
        } else {
            xa_air_v_dfs_rpo_cursor(s, xa_sb_get_val(s, succs_m), cons(cons(b, rest), parents), xa_sb_put(s, true, visited), post, succs_m)
        }
    }
}

/// Maps each reachable block ID to its 0-based RPO index for Cooper-Harvey-Kennedy dominator computation.
pub fn xa_air_v_build_rpo_num(rpo: Val, idx: Val, m: Val) -> Val {
    if rpo.is_none() {
        m
    } else {
        xa_air_v_build_rpo_num(tail(rpo), al_wrap((idx + 1)), xa_sb_put(head(rpo), idx, m))
    }
}

/// Walks a dominator-tree finger upward along idom links until its RPO index is at or before the target.
pub fn xa_air_v_chk_up(f: Val, target: Val, idom: Val, rpo_num: Val) -> Val {
    let rf = xa_sb_get_val(f, rpo_num);
    let rt = xa_sb_get_val(target, rpo_num);
    if (rf > rt) {
        xa_air_v_chk_up(xa_sb_get_val(f, idom), target, idom, rpo_num)
    } else {
        f
    }
}

/// Computes the nearest common dominator of two blocks using the Cooper-Harvey-Kennedy two-finger algorithm.
pub fn xa_air_v_chk_intersect(b1: Val, b2: Val, idom: Val, rpo_num: Val) -> Val {
    if (b1 == b2) {
        b1
    } else {
        let f1 = xa_air_v_chk_up(b1, b2, idom, rpo_num);
        let f2 = xa_air_v_chk_up(b2, f1, idom, rpo_num);
        xa_air_v_chk_intersect(f1, f2, idom, rpo_num)
    }
}

/// Finds the first predecessor of a block that already has a computed idom entry.
pub fn xa_air_v_chk_first_pred(preds: Val, idom: Val) -> Val {
    if preds.is_none() {
        None
    } else if (!(al_truthy(&(xa_sb_has_p(head(preds), idom))))) {
        xa_air_v_chk_first_pred(tail(preds), idom)
    } else {
        cons(head(preds), tail(preds))
    }
}

/// Intersects all processed predecessors' dominator chains to compute a block's new immediate dominator.
pub fn xa_air_v_chk_merge_preds(preds: Val, cur_idom: Val, idom: Val, rpo_num: Val) -> Val {
    if preds.is_none() {
        cur_idom
    } else {
        let p = head(preds);
        if (!(al_truthy(&(xa_sb_has_p(p, idom))))) {
            xa_air_v_chk_merge_preds(tail(preds), cur_idom, idom, rpo_num)
        } else {
            xa_air_v_chk_merge_preds(tail(preds), xa_air_v_chk_intersect(p, cur_idom, idom, rpo_num), idom, rpo_num)
        }
    }
}

/// Runs one iterative Cooper-Harvey-Kennedy pass over RPO blocks, returning updated idom map and changed flag.
pub fn xa_air_v_chk_pass(rpo: Val, preds_m: Val, idom: Val, rpo_num: Val, changed: Val) -> Val {
    if rpo.is_none() {
        cons(idom, changed)
    } else {
        let b = head(rpo);
        if (b == 0) {
            xa_air_v_chk_pass(tail(rpo), preds_m, idom, rpo_num, changed)
        } else {
            let ps = xa_sb_get_val(b, preds_m);
            let fp = xa_air_v_chk_first_pred(ps, idom);
            if fp.is_none() {
                xa_air_v_chk_pass(tail(rpo), preds_m, idom, rpo_num, changed)
            } else {
                let new_id = xa_air_v_chk_merge_preds(tail(fp), head(fp), idom, rpo_num);
                let old_id = xa_sb_get_val(b, idom);
                if (old_id.is_none() || (!(old_id == new_id))) {
                    xa_air_v_chk_pass(tail(rpo), preds_m, xa_sb_put(b, new_id, idom), rpo_num, true)
                } else {
                    xa_air_v_chk_pass(tail(rpo), preds_m, idom, rpo_num, changed)
                }
            }
        }
    }
}

/// Iterates CHK dominator passes until convergence to produce the exact immediate-dominator tree.
pub fn xa_air_v_compute_idom_loop(rpo: Val, preds_m: Val, idom: Val, rpo_num: Val) -> Val {
    let res = xa_air_v_chk_pass(rpo, preds_m, idom, rpo_num, None);
    if tail(res).is_none() {
        head(res)
    } else {
        xa_air_v_compute_idom_loop(rpo, preds_m, head(res), rpo_num)
    }
}

/// Tests whether block a dominates block b by walking idom links toward the entry block.
pub fn xa_air_v_dom_p(a: Val, b: Val, idom: Val) -> Val {
    if (a == b) {
        true
    } else if (b == 0) {
        None
    } else {
        let p = xa_sb_get_val(b, idom);
        if p.is_none() {
            None
        } else if (p == b) {
            None
        } else {
            xa_air_v_dom_p(a, p, idom)
        }
    }
}

/// Verifies that every SSA variable used at (b, idx) is strictly dominated by its defining site.
pub fn xa_air_v_check_var_dom(vars: Val, b: Val, idx: Val, reachable_p: Val, valtbl: Val, idom: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if vars.is_none() {
        errs
    } else {
        let vn = head(vars);
        let ve = xa_air_v_val_entry(vn, valtbl);
        if ve.is_none() {
            xa_air_v_check_var_dom(tail(vars), b, idx, reachable_p, valtbl, idom, fn_name, blk_name, src, errs)
        } else {
            let def_blk = nth(3, ve);
            let def_idx = nth(4, ve);
            let def_op = (nth(5, ve)).to_string();
            let ok = (if (def_blk == b) { ((def_idx < 0) || ((def_idx < idx) || (def_op == "param"))) } else { (if reachable_p.is_none() { true } else { xa_air_v_dom_p(def_blk, b, idom) }) });
            if al_truthy(&(ok)) {
                xa_air_v_check_var_dom(tail(vars), b, idx, reachable_p, valtbl, idom, fn_name, blk_name, src, errs)
            } else {
                xa_air_v_check_var_dom(tail(vars), b, idx, reachable_p, valtbl, idom, fn_name, blk_name, src, xa_air_v_push_err(errs, fn_name, blk_name, src, xa_cat5(
                    "SSA dominance violation: use of ",
                    vn.to_string(),
                    " (defined in blk ",
                    def_blk.to_string(),
                    xa_cat3(" idx ", def_idx.to_string(), ") not dominated")
                )))
            }
        }
    }
}

/// Checks SSA dominance for all operand uses across a block's instruction sequence.
pub fn xa_air_v_check_dom_insts(insts: Val, i: Val, n: Val, b: Val, reachable_p: Val, valtbl: Val, idom: Val, fn_name: Val, blk_name: Val, errs: Val) -> Val {
    if (i >= n) {
        errs
    } else {
        let inst = xa_air_v_inst_at(insts, i);
        let vars = xa_air_v_inst_vars(inst);
        let e1 = xa_air_v_check_var_dom(vars, b, i, reachable_p, valtbl, idom, fn_name, blk_name, xa_air_inst_src(inst), errs);
        xa_air_v_check_dom_insts(insts, al_wrap((i + 1)), n, b, reachable_p, valtbl, idom, fn_name, blk_name, e1)
    }
}

/// Checks SSA dominance across all blocks and rejects orphan handler blocks untargeted by reachable h.catch.enter.
pub fn xa_air_v_check_dom_blks(blocks: Val, b: Val, nb: Val, rpo_num: Val, valtbl: Val, idom: Val, htargets_m: Val, fn_name: Val, errs: Val) -> Val {
    if (b >= nb) {
        errs
    } else {
        let blk = xa_air_v_blk_at(blocks, b);
        let bname = xa_air_blk_name(blk);
        let insts = xa_air_blk_insts(blk);
        let n = xa_air_v_ninsts(insts);
        let reachable_p = xa_sb_has_p(b, rpo_num);
        let is_h = xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler");
        let e0 = if (al_truthy(&(is_h)) && (reachable_p.is_none() || (!(al_truthy(&(xa_sb_has_p(b, htargets_m))))))) {
            xa_air_v_push_err(errs, fn_name, bname, None, "Orphan handler block not targeted by any reachable h.catch.enter")
        } else {
            errs
        };
        let e1 = xa_air_v_check_dom_insts(insts, 0, n, b, reachable_p, valtbl, idom, fn_name, bname, e0);
        let term = xa_air_blk_term(blk);
        let e2 = if term.is_none() {
            e1
        } else {
            xa_air_v_check_var_dom(xa_air_v_term_vars(term), b, n, reachable_p, valtbl, idom, fn_name, bname, xa_air_term_src(term), e1)
        };
        xa_air_v_check_dom_blks(blocks, al_wrap((b + 1)), nb, rpo_num, valtbl, idom, htargets_m, fn_name, e2)
    }
}

/// Enforces that edges into a unique block param pass a single-use, non-constant unique variable.
pub fn xa_air_v_check_unique_edge_params(arg_ops: Val, bparams: Val, idx: Val, valtbl: Val, blocks: Val, uses_m: Val, fn_name: Val, blk_name: Val, errs: Val) -> Val {
    if (arg_ops.is_none() || bparams.is_none()) {
        errs
    } else {
        let bp = head(bparams);
        let aop = head(arg_ops);
        let bfacts = xa_air_v_param_facts(bp);
        let bname = xa_air_v_param_name(bp);
        let is_u = al_or(
            xa_air_v_has_fact_p(bfacts, "unique"),
            || xa_air_v_has_fact_p(xa_air_v_val_facts(bname, valtbl), "unique")
        );
        if is_u.is_none() {
            xa_air_v_check_unique_edge_params(tail(arg_ops), tail(bparams), al_wrap((idx + 1)), valtbl, blocks, uses_m, fn_name, blk_name, errs)
        } else if (al_eq(xa_air_v_op_tag(aop), sym("var")) &&
            al_truthy(&({
                let anm = xa_air_v_op_arg1(aop);
                if al_truthy(&(xa_air_v_has_fact_p(xa_air_v_val_facts(anm, valtbl), "unique"))) {
                    (xa_air_v_val_const_origin_loop(anm, valtbl, blocks, HashMap::new(), 0)).is_none()
                } else {
                    None
                }
            }))) {
            let anm = xa_air_v_op_arg1(aop);
            let aroot = xa_air_v_refine_root(anm, valtbl, blocks, HashMap::new(), 0);
            let uc = {
                let u = xa_sb_get_val(aroot, uses_m);
                if u.is_none() {
                    0
                } else {
                    u
                }
            };
            let e1 = if (uc > 1) {
                xa_air_v_push_err(errs, fn_name, blk_name, None, concat("Block param ", concat(bname.to_string(), concat(" carries unique fact but edge arg ", concat(anm.to_string(), " has multiple uses")))))
            } else {
                errs
            };
            xa_air_v_check_unique_edge_params(tail(arg_ops), tail(bparams), al_wrap((idx + 1)), valtbl, blocks, uses_m, fn_name, blk_name, e1)
        } else {
            xa_air_v_check_unique_edge_params(tail(arg_ops), tail(bparams), al_wrap((idx + 1)), valtbl, blocks, uses_m, fn_name, blk_name, xa_air_v_push_err(errs, fn_name, blk_name, None, concat("Block param ", concat(bname.to_string(), " carries unique fact but edge passes non-unique or constant arg"))))
        }
    }
}

/// Checks all incoming CFG edges to a block against its unique block parameters.
pub fn xa_air_v_check_unique_edges_loop(in_edges: Val, bparams: Val, valtbl: Val, blocks: Val, uses_m: Val, fn_name: Val, blk_name: Val, errs: Val) -> Val {
    if in_edges.is_none() {
        errs
    } else {
        let ed = head(in_edges);
        xa_air_v_check_unique_edges_loop(tail(in_edges), bparams, valtbl, blocks, uses_m, fn_name, blk_name, xa_air_v_check_unique_edge_params(nth(1, ed), bparams, 0, valtbl, blocks, uses_m, fn_name, blk_name, errs))
    }
}

/// Audits unique block-parameter ownership transfer across all non-entry blocks using root use counts.
pub fn xa_air_v_check_unique_blks_uses(blocks: Val, b: Val, nb: Val, in_edges_m: Val, valtbl: Val, uses_m: Val, fn_name: Val, errs: Val) -> Val {
    if (b >= nb) {
        errs
    } else {
        let blk = xa_air_v_blk_at(blocks, b);
        let bname = xa_air_blk_name(blk);
        let bparams = xa_air_blk_params(blk);
        let ies = xa_sb_get_val(b, in_edges_m);
        let e1 = if ((b == 0) || ies.is_none()) {
            errs
        } else {
            xa_air_v_check_unique_edges_loop(ies, bparams, valtbl, blocks, uses_m, fn_name, bname, errs)
        };
        xa_air_v_check_unique_blks_uses(blocks, al_wrap((b + 1)), nb, in_edges_m, valtbl, uses_m, fn_name, e1)
    }
}

/// Find the data label recorded for the identical source datum object `src` in bucket `ents`, scanning at most `lim`
/// recent entries to stay linear on pathological identical-content tables, or nil.
pub fn xa_air_l_ident_find(ents: Val, src: Val, lim: Val) -> Val {
    if (ents.is_none() || (lim <= 0)) {
        None
    } else if al_eq(head(head(ents)), src) {
        tail(head(ents))
    } else {
        xa_air_l_ident_find(tail(ents), src, al_wrap((lim - 1)))
    }
}

/// Compute a cheap deterministic `datatbl` bucket key for source-identity lookup so distinct literals do not trigger
/// O(n^2) linear scans and large (>128-node) literals avoid megabyte formatting.
pub fn xa_air_l_ident_bkey(kind: Val, payload: Val) -> Val {
    if (kind == "vec") {
        if al_truthy(&(xa_air_l_small_sexp_p(payload, None, 128))) {
            concat("QV:", xa_std_format_sexp(payload))
        } else {
            concat("QVL:", number_to_string(payload.len()))
        }
    } else if al_truthy(&(xa_air_l_small_sexp_p(payload, None, 128))) {
        concat("QP:", xa_std_format_sexp(payload))
    } else if symbolp(head(payload)) {
        concat("QPL:S:", symbol_to_string(head(payload)))
    } else {
        "QPL:"
    }
}

/// Reuse the module data label recorded for the identical source datum object `src` (bucketed by `kind` and compact
/// content or coarse shape, checking the newest 256 entries), or allocate a fresh label preserving per-occurrence identity.
pub fn xa_air_l_ident_data(pfx: Val, kind: Val, src: Val, payload: Val, st: Val) -> Val {
    let tbl = xa_air_l_st_datatbl(st);
    let bkey = xa_air_l_ident_bkey(kind, payload);
    let ents = tbl.get(bkey);
    let hit = xa_air_l_ident_find(ents, src, 256);
    if (!hit.is_none()) {
        cons(hit, st)
    } else {
        let did = xa_air_l_st_dataid(st);
        let lbl = concat(pfx, number_to_string(did));
        let ntbl = map_put(tbl, bkey, cons(cons(src, lbl), ents));
        let ndata = cons(vec![lbl, kind, payload], xa_air_l_st_datarev(st));
        let st1 = xa_air_l_st_set_data(st, ntbl, ndata, al_wrap((did + 1)));
        cons(lbl, st1)
    }
}

/// Classify portable non-allocating FFI runtime helpers shared by x86-64, AArch64, and wasm32 call.rt sites so they
/// omit safepoint flags and avoid forcing counted GC frames.
pub fn xa_air_ffi_nogc_p(nm: Val) -> Val {
    if (nm == "rt_ffi_find_json_special") {
        true
    } else {
        if (nm == "rt_ffi_skip_json_ws") {
            true
        } else {
            if (nm == "rt_ffi_span_eq") {
                true
            } else {
                if (nm == "rt_ffi_memeq") {
                    true
                } else {
                    if (nm == "rt_ffi_copy_at") {
                        true
                    } else {
                        if (nm == "rt_ffi_memcpy") {
                            true
                        } else {
                            if (nm == "rt_ffi_memset") {
                                true
                            } else {
                                if (nm == "rt_ffi_read_u8") {
                                    true
                                } else {
                                    if (nm == "rt_ffi_write_u8") {
                                        true
                                    } else {
                                        if (nm == "rt_ffi_read_i64_fx") {
                                            true
                                        } else {
                                            if (nm == "rt_ffi_read_i32") {
                                                true
                                            } else {
                                                if (nm == "rt_ffi_read_u32") {
                                                    true
                                                } else {
                                                    if (nm == "rt_ffi_write_i32") {
                                                        true
                                                    } else {
                                                        if (nm == "rt_ffi_write_i64") {
                                                            true
                                                        } else {
                                                            if (nm == "rt_ffi_write_f64") {
                                                                true
                                                            } else {
                                                                if (nm == "rt_ffi_write_f32") {
                                                                    true
                                                                } else {
                                                                    if (nm == "rt_ffi_read_u32_be") {
                                                                        true
                                                                    } else {
                                                                        if (nm == "rt_ffi_write_u32_be") {
                                                                            true
                                                                        } else {
                                                                            if (nm == "rt_ffi_write_u64_be") {
                                                                                true
                                                                            } else {
                                                                                if (nm == "rt_ffi_f64_dot_ptr_u") {
                                                                                    true
                                                                                } else {
                                                                                    if (nm == "rt_ffi_scan_copy_json_str") {
                                                                                        true
                                                                                    } else {
                                                                                        if (nm == "rt_ffi_parse_i64_to") {
                                                                                            true
                                                                                        } else {
                                                                                            if (nm == "rt_ffi_parse_f64_to") {
                                                                                                true
                                                                                            } else {
                                                                                                if (nm == "rt_ffi_read_leb128_to") {
                                                                                                    true
                                                                                                } else {
                                                                                                    if (nm == "rt_ffi_read_zigzag_to") {
                                                                                                        true
                                                                                                    } else {
                                                                                                        if (nm == "rt_ffi_read_zigzag_array") {
                                                                                                            true
                                                                                                        } else {
                                                                                                            if (nm == "rt_ffi_write_leb128") {
                                                                                                                true
                                                                                                            } else {
                                                                                                                if (nm == "rt_ffi_write_zigzag") {
                                                                                                                    true
                                                                                                                } else {
                                                                                                                    if (nm == "rt_ffi_write_zigzag_from") {
                                                                                                                        true
                                                                                                                    } else {
                                                                                                                        if (nm == "rt_ffi_write_zigzag_array") {
                                                                                                                            true
                                                                                                                        } else {
                                                                                                                            if (nm == "rt_ffi_write_bytes") {
                                                                                                                                true
                                                                                                                            } else {
                                                                                                                                (if (nm == "rt_ffi_write_i64_dec") { true } else { xa_word_rt_zc_ffi_p(nm) })
                                                                                                                            }
                                                                                                                        }
                                                                                                                    }
                                                                                                                }
                                                                                                            }
                                                                                                        }
                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Returns `(arch nargs ndsts sysreg-dir)` for a known privileged `l.isa` intrinsic kind, or nil when unknown.
pub fn xa_air_isa_info(kind: Val) -> Val {
    if ((kind == "x64-in8") || (kind == "x64-in16") || (kind == "x64-in32") || (kind == "x64-rdmsr")) {
        vec!["x64", 1, 1, None]
    } else if ((kind == "x64-out8") ||
        (kind == "x64-out16") ||
        (kind == "x64-out32") ||
        (kind == "x64-wrmsr")) {
        vec!["x64", 2, 0, None]
    } else if (kind == "x64-cpuid") {
        vec!["x64", 2, 4, None]
    } else if (kind == "x64-rdtsc") {
        vec!["x64", 0, 1, None]
    } else if ((kind == "x64-rdrand") || (kind == "x64-rdseed")) {
        vec!["x64", 0, 2, None]
    } else if (kind == "x64-hlt") {
        vec!["x64", 0, 0, None]
    } else if (kind == "a64-mrs") {
        vec!["a64", 0, 1, "r"]
    } else if (kind == "a64-msr") {
        vec!["a64", 1, 0, "w"]
    } else if ((kind == "a64-rndr") || (kind == "a64-rndrrs")) {
        vec!["a64", 0, 2, None]
    } else if ((kind == "a64-hvc0") || (kind == "a64-smc0")) {
        vec!["a64", 4, 4, None]
    } else if ((kind == "a64-wfi") ||
        (kind == "a64-dsb-sy") ||
        (kind == "a64-dsb-ish") ||
        (kind == "a64-dsb-ishst") ||
        (kind == "a64-isb")) {
        vec!["a64", 0, 0, None]
    } else if ((kind == "a64-dc-cvac") ||
        (kind == "a64-dc-civac") ||
        (kind == "a64-dc-ivac") ||
        (kind == "a64-ic-ivau")) {
        vec!["a64", 1, 0, None]
    } else {
        None
    }
}

/// Tail-recursively compares two strings of equal length ASCII case-insensitively.
// local
fn xa_air_ascii_eq_ci_loop(a: Val, b: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ca = al_at(a, i);
        let cb = al_at(b, i);
        let ua = (if ((ca >= 97) && (ca <= 122)) { al_wrap((ca - 32)) } else { ca });
        let ub = (if ((cb >= 97) && (cb <= 122)) { al_wrap((cb - 32)) } else { cb });
        if (ua == ub) {
            xa_air_ascii_eq_ci_loop(a, b, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// True when string `a` equals ASCII uppercase string `b` case-insensitively.
// local
fn xa_air_ascii_eq_ci(a: Val, b: Val) -> Val {
    if stringp(a) {
        (if (a.len() == b.len()) { xa_air_ascii_eq_ci_loop(a, b, 0, b.len()) } else { None })
    } else {
        None
    }
}

/// Returns `(enc15 access)` (`"ro"`, `"wo"`, or `"rw"`) for an allowlisted AArch64 system register, or nil.
pub fn xa_air_a64_sysreg_info(name: Val) -> Val {
    if al_truthy(&(xa_air_ascii_eq_ci(name, "CNTVCT_EL0"))) {
        vec![24322, "ro"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "CNTFRQ_EL0"))) {
        vec![24320, "ro"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "CNTV_CTL_EL0"))) {
        vec![24345, "rw"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "CNTV_CVAL_EL0"))) {
        vec![24346, "rw"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "CNTV_TVAL_EL0"))) {
        vec![24344, "rw"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "MPIDR_EL1"))) {
        vec![16389, "ro"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "ID_AA64ISAR0_EL1"))) {
        vec![16432, "ro"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "RNDR"))) {
        vec![22816, "ro"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "RNDRRS"))) {
        vec![22817, "ro"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "ICC_PMR_EL1"))) {
        vec![16944, "rw"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "ICC_IAR0_EL1"))) {
        vec![17984, "ro"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "ICC_EOIR0_EL1"))) {
        vec![17985, "wo"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "ICC_HPPIR0_EL1"))) {
        vec![17986, "ro"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "ICC_BPR0_EL1"))) {
        vec![17987, "rw"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "ICC_DIR_EL1"))) {
        vec![18009, "wo"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "ICC_RPR_EL1"))) {
        vec![18011, "ro"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "ICC_SGI1R_EL1"))) {
        vec![18013, "wo"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "ICC_ASGI1R_EL1"))) {
        vec![18014, "wo"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "ICC_SGI0R_EL1"))) {
        vec![18015, "wo"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "ICC_IAR1_EL1"))) {
        vec![18016, "ro"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "ICC_EOIR1_EL1"))) {
        vec![18017, "wo"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "ICC_HPPIR1_EL1"))) {
        vec![18018, "ro"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "ICC_BPR1_EL1"))) {
        vec![18019, "rw"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "ICC_CTLR_EL1"))) {
        vec![18020, "rw"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "ICC_SRE_EL1"))) {
        vec![18021, "rw"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "ICC_IGRPEN0_EL1"))) {
        vec![18022, "rw"]
    } else if al_truthy(&(xa_air_ascii_eq_ci(name, "ICC_IGRPEN1_EL1"))) {
        vec![18023, "rw"]
    } else {
        None
    }
}

/// Checks that every operand in `args` has type `i64` for `l.isa`.
// local
fn xa_air_v_check_isa_args(args: Val, valtbl: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if args.is_none() {
        errs
    } else {
        let ty = xa_air_v_op_type(head(args), valtbl);
        let e1 = if ((!ty.is_none()) && al_truthy(&(xa_air_v_type_is_p(ty, "i64")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.isa operands must have type i64")
        };
        xa_air_v_check_isa_args(tail(args), valtbl, fn_name, blk_name, src, e1)
    }
}

/// Checks that every destination in `dsts` has type `i64` for `l.isa`.
// local
fn xa_air_v_check_isa_dsts(dsts: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if dsts.is_none() {
        errs
    } else {
        let ty = xa_air_v_param_type(head(dsts));
        let e1 = if al_truthy(&(xa_air_v_type_is_p(ty, "i64"))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.isa destinations must have type i64")
        };
        xa_air_v_check_isa_dsts(tail(dsts), fn_name, blk_name, src, e1)
    }
}

/// Fail-closed AIR verifier check for privileged `l.isa` instructions (kind, arity, i64 types, and sysreg allowlist).
pub fn xa_air_v_check_isa_inst(inst: Val, valtbl: Val, fn_name: Val, blk_name: Val, errs: Val) -> Val {
    let attrs = xa_air_inst_attrs(inst);
    let args = xa_air_inst_args(inst);
    let dsts = xa_air_inst_dsts(inst);
    let src = xa_air_inst_src(inst);
    let ka = xa_air_v_get_attr(attrs, "isa");
    let kind = (if ((!ka.is_none()) && stringp(tail(ka))) { tail(ka) } else { None });
    let info = (if kind.is_none() { None } else { xa_air_isa_info(kind) });
    if info.is_none() {
        xa_air_v_push_err(errs, fn_name, blk_name, src, "l.isa requires valid (attr isa ...) kind")
    } else {
        let nargs = nth(1, info);
        let ndsts = nth(2, info);
        let sdir = nth(3, info);
        let e1 = if (xa_list_len(args) == nargs) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, concat("l.isa wrong arg count for ", kind))
        };
        let e2 = if (xa_list_len(dsts) == ndsts) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, concat("l.isa wrong dst count for ", kind))
        };
        let e3 = xa_air_v_check_isa_args(args, valtbl, fn_name, blk_name, src, e2);
        let e4 = xa_air_v_check_isa_dsts(dsts, fn_name, blk_name, src, e3);
        let sa = xa_air_v_get_attr(attrs, "sysreg");
        if sdir.is_none() {
            if sa.is_none() {
                e4
            } else {
                xa_air_v_push_err(e4, fn_name, blk_name, src, concat("l.isa unexpected sysreg attr for ", kind))
            }
        } else {
            let sname = (if ((!sa.is_none()) && stringp(tail(sa))) { tail(sa) } else { None });
            let sinfo = (if sname.is_none() { None } else { xa_air_a64_sysreg_info(sname) });
            if sinfo.is_none() {
                xa_air_v_push_err(e4, fn_name, blk_name, src, "l.isa unknown or disallowed AArch64 sysreg")
            } else if ((sdir == "r") && (nth(1, sinfo) == "wo")) {
                xa_air_v_push_err(e4, fn_name, blk_name, src, concat("l.isa cannot read write-only sysreg ", sname))
            } else if ((sdir == "w") && (nth(1, sinfo) == "ro")) {
                xa_air_v_push_err(e4, fn_name, blk_name, src, concat("l.isa cannot write read-only sysreg ", sname))
            } else {
                e4
            }
        }
    }
}

/// True when every word of multi-word bitset `bs` is zero.
// local
fn xa_air_v_bs_zero_loop(bs: Vec<i64>, i: i64, nw: i64) -> bool {
    if (i >= nw) {
        true
    } else if (!(al_vec_ref(bs, i) == 0)) {
        None
    } else {
        xa_air_v_bs_zero_loop(bs, al_wrap((i + 1)), nw)
    }
}

/// True when bitset `bs` (single `i64` for `nw = 1`, else `i64-vec` of `nw` words) is empty.
// local
fn xa_air_v_bs_empty_p(bs: Val, nw: i64) -> bool {
    if (nw == 1) {
        (bs == 0)
    } else {
        xa_air_v_bs_zero_loop(bs, 0, nw)
    }
}

/// True when bit `bit` is set in bitset `bs`.
// local
fn xa_air_v_bs_has_p(bs: Val, bit: i64, nw: i64) -> bool {
    if (nw == 1) {
        (!((bs & al_wrap((1 << (bit & 63)))) == 0))
    } else {
        (!((al_vec_ref(bs, al_wrap(al_div(bit, 58))) & al_wrap((1 << (al_mod(bit, 58) & 63)))) == 0))
    }
}

/// Returns bitset `bs` with `bit` set (reusing `bs` when already set).
// local
fn xa_air_v_bs_set(bs: Val, bit: i64, nw: i64) -> Val {
    if (nw == 1) {
        (bs | al_wrap((1 << (bit & 63))))
    } else {
        let w = al_wrap(al_div(bit, 58));
        let m = al_wrap((1 << (al_mod(bit, 58) & 63)));
        let old = al_vec_ref(bs, w);
        if (!((old & m) == 0)) {
            bs
        } else {
            i64_vec_set(bs, w, (old | m))
        }
    }
}

/// Returns bitset `bs` with `bit` cleared (reusing `bs` when already clear).
// local
fn xa_air_v_bs_del(bs: Val, bit: i64, nw: i64) -> Val {
    if (nw == 1) {
        (bs & (-1 ^ al_wrap((1 << (bit & 63)))))
    } else {
        let w = al_wrap(al_div(bit, 58));
        let m = al_wrap((1 << (al_mod(bit, 58) & 63)));
        let old = al_vec_ref(bs, w);
        if ((old & m) == 0) {
            bs
        } else {
            i64_vec_set(bs, w, (old & (-1 ^ m)))
        }
    }
}

/// True when every bit of `b` is already set in `a`.
// local
fn xa_air_v_bs_sub_loop(a: Vec<i64>, b: Vec<i64>, i: i64, nw: i64) -> bool {
    if (i >= nw) {
        true
    } else if (!((al_vec_ref(b, i) & (-1 ^ al_vec_ref(a, i))) == 0)) {
        None
    } else {
        xa_air_v_bs_sub_loop(a, b, al_wrap((i + 1)), nw)
    }
}

/// Fills `!i64-vec` `dst` with word-wise OR of `a` and `b`.
// local
// !unique: dst: !i64-vec, -> !i64-vec
fn xa_air_v_bs_or_loop(a: Vec<i64>, b: Vec<i64>, i: i64, nw: i64, dst: Vec<i64>) -> Vec<i64> {
    if (i >= nw) {
        dst
    } else {
        xa_air_v_bs_or_loop(a, b, al_wrap((i + 1)), nw, i64_vec_set(dst, i, (al_vec_ref(a, i) | al_vec_ref(b, i))))
    }
}

/// Union of bitsets `a` and `b`, returning `a` identically (zero allocation) whenever `b` is a subset of `a`.
// local
fn xa_air_v_bs_or(a: Val, b: Val, nw: i64) -> Val {
    if (nw == 1) {
        (a | b)
    } else if al_eq(a, b) {
        a
    } else if al_truthy(&(xa_air_v_bs_sub_loop(a, b, 0, nw))) {
        a
    } else {
        xa_air_v_bs_or_loop(a, b, 0, nw, vec![0; (nw) as usize])
    }
}

/// Registers `ptr` fparams, all block params, and `ptr` inst dsts into `(pmap nid has-ptr)` in one `!map` tail loop.
// local
// !unique: pmap: !map
fn xa_air_v_p1_col_all(fparams: Val, blocks: Val, b: i64, nb: i64, bparams: Val, b0_p: bool, i: i64, insts: Val, ni: i64, dsts: Val, valtbl: Val, pmap: HashMap<Val, Val>, nid: i64, has_ptr: Val) -> Val {
    if pairp(fparams) {
        let p = head(fparams);
        let nm = xa_air_v_param_name(p);
        let is_p = al_or(
            xa_air_v_type_is_p(xa_air_v_param_type(p), "ptr"),
            || xa_air_v_type_is_p(xa_air_v_val_type(nm, valtbl), "ptr")
        );
        if (al_truthy(&(is_p)) && (!pmap.contains_key(nm))) {
            xa_air_v_p1_col_all(tail(fparams), blocks, b, nb, bparams, b0_p, i, insts, ni, dsts, valtbl, map_put(pmap, nm, nid), al_wrap((nid + 1)), true)
        } else {
            xa_air_v_p1_col_all(tail(fparams), blocks, b, nb, bparams, b0_p, i, insts, ni, dsts, valtbl, pmap, nid, (if al_truthy(&(has_ptr)) { has_ptr } else { is_p }))
        }
    } else if pairp(bparams) {
        let p = head(bparams);
        let nm = xa_air_v_param_name(p);
        let is_p = if al_truthy(&(b0_p)) {
            al_or(
                xa_air_v_type_is_p(xa_air_v_param_type(p), "ptr"),
                || xa_air_v_type_is_p(xa_air_v_val_type(nm, valtbl), "ptr")
            )
        } else {
            None
        };
        if (!pmap.contains_key(nm)) {
            xa_air_v_p1_col_all(None, blocks, b, nb, tail(bparams), b0_p, i, insts, ni, dsts, valtbl, map_put(pmap, nm, nid), al_wrap((nid + 1)), (if al_truthy(&(has_ptr)) { has_ptr } else { is_p }))
        } else {
            xa_air_v_p1_col_all(None, blocks, b, nb, tail(bparams), b0_p, i, insts, ni, dsts, valtbl, pmap, nid, (if al_truthy(&(has_ptr)) { has_ptr } else { is_p }))
        }
    } else if pairp(dsts) {
        let d = head(dsts);
        let is_p = xa_air_v_type_is_p(xa_air_v_param_type(d), "ptr");
        let nm = (if al_truthy(&(is_p)) { xa_air_v_dst_name(d) } else { None });
        if (al_truthy(&(is_p)) && (!pmap.contains_key(nm))) {
            xa_air_v_p1_col_all(None, blocks, b, nb, None, None, i, insts, ni, tail(dsts), valtbl, map_put(pmap, nm, nid), al_wrap((nid + 1)), true)
        } else {
            xa_air_v_p1_col_all(None, blocks, b, nb, None, None, i, insts, ni, tail(dsts), valtbl, pmap, nid, (if al_truthy(&(has_ptr)) { has_ptr } else { is_p }))
        }
    } else if (i < ni) {
        let ds = xa_air_inst_dsts(al_vec_ref(insts, i));
        xa_air_v_p1_col_all(None, blocks, b, nb, None, None, al_wrap((i + 1)), insts, ni, ds, valtbl, pmap, nid, has_ptr)
    } else if (b >= nb) {
        vec![pmap, nid, has_ptr]
    } else {
        let blk = al_vec_ref(blocks, b);
        let is = xa_air_blk_insts(blk);
        xa_air_v_p1_col_all(None, blocks, al_wrap((b + 1)), nb, xa_air_blk_params(blk), (b == 0), 0, is, is.len(), None, valtbl, pmap, nid, has_ptr)
    }
}

/// Seeds entry bitset with `ptr`-typed function or entry-block parameters.
// local
fn xa_air_v_p1_bs_seed(params: Val, valtbl: Val, pmap: Val, bs: Val, nw: i64) -> Val {
    if params.is_none() {
        bs
    } else {
        let p = head(params);
        let nm = xa_air_v_param_name(p);
        let is_p = al_or(
            xa_air_v_type_is_p(xa_air_v_param_type(p), "ptr"),
            || xa_air_v_type_is_p(xa_air_v_val_type(nm, valtbl), "ptr")
        );
        let bit = (if al_truthy(&(is_p)) { pmap.get(nm) } else { None });
        xa_air_v_p1_bs_seed(tail(params), valtbl, pmap, (if bit.is_none() { bs } else { xa_air_v_bs_set(bs, bit, nw) }), nw)
    }
}

/// Clears all names in `dsts` from bitset `bs`.
// local
fn xa_air_v_p1_bs_del_dsts(dsts: Val, bs: Val, pmap: Val, nw: i64) -> Val {
    if dsts.is_none() {
        bs
    } else {
        let bit = pmap.get(xa_air_v_dst_name(head(dsts)));
        xa_air_v_p1_bs_del_dsts(tail(dsts), (if bit.is_none() { bs } else { xa_air_v_bs_del(bs, bit, nw) }), pmap, nw)
    }
}

/// Clears all names in `params` from bitset `bs`.
// local
fn xa_air_v_p1_bs_del_params(params: Val, bs: Val, pmap: Val, nw: i64) -> Val {
    if params.is_none() {
        bs
    } else {
        let bit = pmap.get(xa_air_v_param_name(head(params)));
        xa_air_v_p1_bs_del_params(tail(params), (if bit.is_none() { bs } else { xa_air_v_bs_del(bs, bit, nw) }), pmap, nw)
    }
}

/// Adds all `ptr`-typed names in `dsts` to bitset `bs`.
// local
fn xa_air_v_p1_bs_add_ptrs(dsts: Val, bs: Val, pmap: Val, nw: i64) -> Val {
    if dsts.is_none() {
        bs
    } else {
        let d = head(dsts);
        let bit = if al_truthy(&(xa_air_v_type_is_p(xa_air_v_param_type(d), "ptr"))) {
            pmap.get(xa_air_v_dst_name(d))
        } else {
            None
        };
        xa_air_v_p1_bs_add_ptrs(tail(dsts), (if bit.is_none() { bs } else { xa_air_v_bs_set(bs, bit, nw) }), pmap, nw)
    }
}

/// True when any top-level `var` operand of `args` is set in bitset `bs`.
// local
fn xa_air_v_p1_bs_args_any_p(args: Val, bs: Val, pmap: Val, nw: i64) -> Val {
    if args.is_none() {
        None
    } else if (al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
        al_truthy(&({
            let bit = pmap.get(xa_air_v_op_arg1(head(args)));
            (if (!bit.is_none()) { xa_air_v_bs_has_p(bs, bit, nw) } else { None })
        }))) {
        true
    } else {
        xa_air_v_p1_bs_args_any_p(tail(args), bs, pmap, nw)
    }
}

/// True when a store or atomic writes a live SSA `ptr` (set in `defd`) into memory.
// local
fn xa_air_v_p1_bs_stores_ptr_p(opstr: Val, args: Val, defd: Val, pmap: Val, nw: i64) -> Val {
    if al_truthy(&(xa_air_v_ptr_mem_store_op_p(opstr))) {
        {
            let v = xa_air_v_last_arg(args);
            if al_eq(xa_air_v_op_tag(v), sym("var")) {
                {
                    let bit = pmap.get(xa_air_v_op_arg1(v));
                    (if (!bit.is_none()) { xa_air_v_bs_has_p(defd, bit, nw) } else { None })
                }
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Emits Rule P1 errors for any variable in `vars` set in `poisoned`.
// local
fn xa_air_v_p1_bs_chk_vars(vars: Val, poisoned: Val, pmap: Val, nw: i64, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if vars.is_none() {
        errs
    } else {
        let vn = head(vars);
        let bit = pmap.get(vn);
        if ((!bit.is_none()) && al_truthy(&(xa_air_v_bs_has_p(poisoned, bit, nw)))) {
            xa_air_v_p1_bs_chk_vars(tail(vars), poisoned, pmap, nw, fn_name, blk_name, src, xa_air_v_push_err(errs, fn_name, blk_name, src, concat("Rule P1 violation: ptr ", concat(vn.to_string(), " used after a safepoint"))))
        } else {
            xa_air_v_p1_bs_chk_vars(tail(vars), poisoned, pmap, nw, fn_name, blk_name, src, errs)
        }
    }
}

/// Emits Rule P1 errors for any live heap `ptr` in `vars` passed to a safepointing unknown call.
// local
fn xa_air_v_p1_bs_chk_call(vars: Val, defd: Val, pmap: Val, nw: i64, opstr: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if vars.is_none() {
        errs
    } else {
        let vn = head(vars);
        let bit = pmap.get(vn);
        if ((!bit.is_none()) && al_truthy(&(xa_air_v_bs_has_p(defd, bit, nw)))) {
            xa_air_v_p1_bs_chk_call(tail(vars), defd, pmap, nw, opstr, fn_name, blk_name, src, xa_air_v_push_err(errs, fn_name, blk_name, src, xa_cat4("Rule P1 violation: live heap ptr ", vn.to_string(), " passed to safepointing ", opstr)))
        } else {
            xa_air_v_p1_bs_chk_call(tail(vars), defd, pmap, nw, opstr, fn_name, blk_name, src, errs)
        }
    }
}

/// Transfers live and poisoned `ptr` bits from edge arguments `arg-ops` to block parameters `params`.
// local
fn xa_air_v_p1_bs_edge_params(arg_ops: Val, params: Val, dout: Val, pout: Val, dacc: Val, pacc: Val, pmap: Val, nw: i64) -> Val {
    if (arg_ops.is_none() || params.is_none()) {
        cons(dacc, pacc)
    } else {
        let aop = head(arg_ops);
        if al_eq(xa_air_v_op_tag(aop), sym("var")) {
            let abit = pmap.get(xa_air_v_op_arg1(aop));
            let pbit = pmap.get(xa_air_v_param_name(head(params)));
            if (abit.is_none() || pbit.is_none()) {
                xa_air_v_p1_bs_edge_params(tail(arg_ops), tail(params), dout, pout, dacc, pacc, pmap, nw)
            } else {
                xa_air_v_p1_bs_edge_params(tail(arg_ops), tail(params), dout, pout, if al_truthy(&(xa_air_v_bs_has_p(dout, abit, nw))) {
                    xa_air_v_bs_set(dacc, pbit, nw)
                } else {
                    dacc
                }, if al_truthy(&(xa_air_v_bs_has_p(pout, abit, nw))) {
                    xa_air_v_bs_set(pacc, pbit, nw)
                } else {
                    pacc
                }, pmap, nw)
            }
        } else {
            xa_air_v_p1_bs_edge_params(tail(arg_ops), tail(params), dout, pout, dacc, pacc, pmap, nw)
        }
    }
}

/// Bitset twin of `xa-air-v-step-p1-insts`: skips `inst-vars` when `emit-p` is nil and operates on 58-bit word bitsets.
// local
fn xa_air_v_p1_bs_step(insts: Val, i: i64, n: i64, rstk: Val, defd: Val, poisoned: Val, ctx: Val, emit_p: Val, blk_name: Val, errs: Val, hs: Val) -> Val {
    if (i >= n) {
        vec![rstk, defd, poisoned, errs, hs]
    } else {
        let inst = al_vec_ref(insts, i);
        let op = xa_air_inst_op(inst);
        let opstr = (if stringp(op) { op } else { op.to_string() });
        let args = xa_air_inst_args(inst);
        let dsts = xa_air_inst_dsts(inst);
        let pmap = ctx[0];
        let nw = ctx[1];
        let zbs = ctx[2];
        let fn_map = ctx[5];
        let priv_p = ctx[6];
        let blkidx = ctx[4];
        let p_empty = xa_air_v_bs_empty_p(poisoned, nw);
        let d_empty = xa_air_v_bs_empty_p(defd, nw);
        let ivars = if (al_truthy(&(emit_p)) && ((!al_truthy(&(p_empty))) || (!al_truthy(&(d_empty))))) {
            xa_air_v_inst_vars(inst)
        } else {
            None
        };
        let e1 = if ((!al_truthy(&(emit_p))) || al_truthy(&(p_empty))) {
            errs
        } else {
            xa_air_v_p1_bs_chk_vars(ivars, poisoned, pmap, nw, ctx[8], blk_name, xa_air_inst_src(inst), errs)
        };
        let sp_p = xa_air_v_is_safepoint_p(inst, fn_map, priv_p);
        let is_call = xa_air_v_any_call_op_p(opstr);
        let callee_known = if al_truthy(&(sp_p)) {
            if al_truthy(&(is_call)) {
                if ((opstr == "call") || (opstr == "call.u")) {
                    {
                        let cn = xa_air_v_callee_name(args);
                        (if (!cn.is_none()) { xa_sb_has_p(cn, fn_map) } else { None })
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
        let e2 = if (al_truthy(&(emit_p)) &&
                al_truthy(&(sp_p)) &&
                al_truthy(&(is_call)) &&
                callee_known.is_none() &&
                (!al_truthy(&(d_empty)))) {
            xa_air_v_p1_bs_chk_call(ivars, defd, pmap, nw, opstr, ctx[8], blk_name, xa_air_inst_src(inst), e1)
        } else {
            e1
        };
        let p1 = if (al_truthy(&(sp_p)) && (!al_truthy(&(d_empty)))) {
            xa_air_v_bs_or(poisoned, defd, nw)
        } else {
            poisoned
        };
        let p2 = if (dsts.is_none() || al_truthy(&(xa_air_v_bs_empty_p(p1, nw)))) {
            p1
        } else {
            xa_air_v_p1_bs_del_dsts(dsts, p1, pmap, nw)
        };
        let d0 = if dsts.is_none() {
            (if al_truthy(&(sp_p)) { zbs } else { defd })
        } else {
            xa_air_v_p1_bs_add_ptrs(dsts, (if al_truthy(&(sp_p)) { zbs } else { defd }), pmap, nw)
        };
        let d1 = if ((!al_truthy(&(d_empty))) &&
                al_truthy(&(xa_air_v_p1_bs_stores_ptr_p(opstr, args, defd, pmap, nw)))) {
            xa_air_v_bs_set(d0, 0, nw)
        } else {
            d0
        };
        let p3 = if ((!dsts.is_none()) &&
                (!al_truthy(&(p_empty))) &&
                (al_truthy(&(xa_air_v_p1_bs_args_any_p(args, poisoned, pmap, nw))) ||
                    (al_truthy(&(xa_air_v_ptr_mem_load_op_p(opstr))) &&
                        al_truthy(&(xa_air_v_bs_has_p(poisoned, 0, nw)))))) {
            xa_air_v_p1_bs_add_ptrs(dsts, p2, pmap, nw)
        } else {
            p2
        };
        let flags = xa_air_v_op_flags(xa_air_op_info(op));
        let cf = xa_air_v_stack_catch_frame(rstk);
        let is_ce = ((!((flags & 128) == 0)) || (opstr == "h.catch.enter"));
        let need_hs = if al_truthy(&(is_ce)) {
            is_ce
        } else {
            if (!cf.is_none()) {
                (if (!((nth(1, cf)).is_none())) { is_call } else { None })
            } else {
                None
            }
        };
        let p3c = if (al_truthy(&(need_hs)) && (!(al_truthy(&(xa_air_v_bs_empty_p(d1, nw)))))) {
            xa_air_v_bs_or(p3, d1, nw)
        } else {
            p3
        };
        let hs1 = if ((!cf.is_none()) && (!((nth(1, cf)).is_none())) && al_truthy(&(is_call))) {
            cons(vec![vec![vec![nth(1, cf), None, true]], d1, p3c], hs)
        } else {
            hs
        };
        if al_truthy(&(is_ce)) {
            let hes = xa_air_v_inst_handler_edges_args(args, blkidx, None);
            let hid = (if pairp(hes) { head(head(hes)) } else { None });
            xa_air_v_p1_bs_step(insts, al_wrap((i + 1)), n, cons(vec![sym("catch"), hid, 0, 0], rstk), d1, p3, ctx, emit_p, blk_name, e2, cons(vec![hes, d1, p3c], hs1))
        } else if ((!((flags & 256) == 0)) || (opstr == "h.catch.exit")) {
            let nr = if (pairp(rstk) && pairp(head(rstk)) && al_eq(head(head(rstk)), sym("catch"))) {
                tail(rstk)
            } else {
                rstk
            };
            xa_air_v_p1_bs_step(insts, al_wrap((i + 1)), n, nr, d1, p3, ctx, emit_p, blk_name, e2, hs1)
        } else if ((!((flags & 32) == 0)) || (opstr == "h.arena.enter")) {
            xa_air_v_p1_bs_step(insts, al_wrap((i + 1)), n, cons(sym("arena"), rstk), d1, p3, ctx, emit_p, blk_name, e2, hs1)
        } else if ((!((flags & 64) == 0)) || (opstr == "h.arena.exit")) {
            let nr = (if (pairp(rstk) && al_eq(head(rstk), sym("arena"))) { tail(rstk) } else { rstk });
            xa_air_v_p1_bs_step(insts, al_wrap((i + 1)), n, nr, d1, p3, ctx, emit_p, blk_name, e2, hs1)
        } else {
            xa_air_v_p1_bs_step(insts, al_wrap((i + 1)), n, rstk, d1, p3, ctx, emit_p, blk_name, e2, hs1)
        }
    }
}

/// Propagates all queued `(edges dout pout)` groups into dense `!vec`/`!i64-vec` tables, then resumes `xa-air-v-p1-bs-df`.
// local
// !unique: din: !vec, pin: !vec, seen: !i64-vec, in_wl: !i64-vec
fn xa_air_v_p1_bs_prop(edges: Val, dout: Val, pout: Val, pending: Val, wl: Val, ctx: Val, din: Vec<Val>, pin: Vec<Val>, seen: Vec<i64>, in_wl: Vec<i64>) -> Val {
    if pairp(edges) {
        let ed = head(edges);
        let tb = head(ed);
        let blocks = ctx[3];
        let pmap = ctx[0];
        let nw = ctx[1];
        let tparams = xa_air_blk_params(al_vec_ref(blocks, tb));
        let ep = if tparams.is_none() {
            cons(dout, pout)
        } else {
            xa_air_v_p1_bs_edge_params(nth(1, ed), tparams, dout, pout, xa_air_v_p1_bs_del_params(tparams, dout, pmap, nw), xa_air_v_p1_bs_del_params(tparams, pout, pmap, nw), pmap, nw)
        };
        let ed_d = head(ep);
        let ed_p = tail(ep);
        let was_seen = (!(al_vec_ref(seen, tb) == 0));
        let old_d = al_vec_ref(din, tb);
        let old_p = al_vec_ref(pin, tb);
        let new_d = (if al_truthy(&(was_seen)) { xa_air_v_bs_or(old_d, ed_d, nw) } else { ed_d });
        let new_p = (if al_truthy(&(was_seen)) { xa_air_v_bs_or(old_p, ed_p, nw) } else { ed_p });
        let chg = if (!al_truthy(&(was_seen))) {
            true
        } else {
            if (nw == 1) {
                ((!(old_d == new_d)) || (!(old_p == new_p)))
            } else {
                ((!(al_eq(old_d, new_d))) || (!(al_eq(old_p, new_p))))
            }
        };
        let push_p = (if al_truthy(&(chg)) { (al_vec_ref(in_wl, tb) == 0) } else { None });
        xa_air_v_p1_bs_prop(tail(edges), dout, pout, pending, (if al_truthy(&(push_p)) { cons(tb, wl) } else { wl }), ctx, (if al_truthy(&(chg)) { vec_set(din, tb, new_d) } else { din }), (if al_truthy(&(chg)) { vec_set(pin, tb, new_p) } else { pin }), (if al_truthy(&(was_seen)) { seen } else { i64_vec_set(seen, tb, 1) }), (if al_truthy(&(push_p)) { i64_vec_set(in_wl, tb, 1) } else { in_wl }))
    } else if pairp(pending) {
        let hs = head(pending);
        let raw = head(hs);
        let hedges = if (pairp(raw) && pairp(head(raw)) && numberp(head(head(raw)))) {
            raw
        } else {
            xa_air_v_inst_handler_edges_args(raw, ctx[4], None)
        };
        xa_air_v_p1_bs_prop(hedges, nth(1, hs), nth(2, hs), tail(pending), wl, ctx, din, pin, seen, in_wl)
    } else {
        xa_air_v_p1_bs_df(wl, ctx, din, pin, seen, in_wl)
    }
}

/// Dense bitset forward fixpoint computing per-block Rule P1 live and poisoned `ptr` sets.
// local
// !unique: din: !vec, pin: !vec, seen: !i64-vec, in_wl: !i64-vec
fn xa_air_v_p1_bs_df(wl: Val, ctx: Val, din: Vec<Val>, pin: Vec<Val>, seen: Vec<i64>, in_wl: Vec<i64>) -> Val {
    if wl.is_none() {
        vec![din, pin, seen]
    } else {
        let b = head(wl);
        let blocks = ctx[3];
        let nw = ctx[1];
        let rh = xa_sb_get(b, ctx[7]);
        let rstk = (if rh.is_none() { None } else { tail(rh) });
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let sres = xa_air_v_p1_bs_step(insts, 0, insts.len(), rstk, al_vec_ref(din, b), al_vec_ref(pin, b), ctx, None, None, None, None);
        let orstk = head(sres);
        let dout = nth(1, sres);
        let pout = nth(2, sres);
        let hs0 = nth(4, sres);
        let term = xa_air_blk_term(blk);
        let cf = xa_air_v_stack_catch_frame(orstk);
        let hs = if ((!term.is_none()) &&
                (!cf.is_none()) &&
                (!((nth(1, cf)).is_none())) &&
                ({
                    let to = xa_air_term_op(term);
                    if stringp(to) {
                        to
                    } else {
                        to.to_string()
                    }
                } == "h.catch-ret")) {
            cons(
                vec![
                    vec![vec![nth(1, cf), None, true]],
                    dout,
                    if al_truthy(&(xa_air_v_bs_empty_p(dout, nw))) {
                        pout
                    } else {
                        xa_air_v_bs_or(pout, dout, nw)
                    }
                ],
                hs0
            )
        } else {
            hs0
        };
        let tedges = if term.is_none() {
            None
        } else {
            xa_air_v_term_edges_loop(xa_air_term_args(term), ctx[4], None)
        };
        xa_air_v_p1_bs_prop(tedges, dout, pout, hs, tail(wl), ctx, din, pin, seen, i64_vec_set(in_wl, b, 0))
    }
}

/// Emits final Rule P1 diagnostics over all blocks using the converged dense bitsets `din`, `pin`, and `seen`.
// local
fn xa_air_v_p1_bs_emit(blocks: Val, b: i64, nb: i64, rpo_num: Val, din: Val, pin: Val, seen: Val, ctx: Val, errs: Val) -> Val {
    if (b >= nb) {
        errs
    } else {
        let blk = al_vec_ref(blocks, b);
        let bname = xa_air_blk_name(blk);
        let insts = xa_air_blk_insts(blk);
        let rh = xa_sb_get(b, ctx[7]);
        let rstk = (if rh.is_none() { None } else { tail(rh) });
        let zbs = ctx[2];
        let ok = (if al_truthy(&(xa_sb_has_p(b, rpo_num))) { (!(al_vec_ref(seen, b) == 0)) } else { None });
        let sres = xa_air_v_p1_bs_step(insts, 0, insts.len(), rstk, (if al_truthy(&(ok)) { al_vec_ref(din, b) } else { zbs }), (if al_truthy(&(ok)) { al_vec_ref(pin, b) } else { zbs }), ctx, true, bname, errs, None);
        let dout = nth(1, sres);
        let pout = nth(2, sres);
        let e1 = nth(3, sres);
        let term = xa_air_blk_term(blk);
        if term.is_none() {
            xa_air_v_p1_bs_emit(blocks, al_wrap((b + 1)), nb, rpo_num, din, pin, seen, ctx, e1)
        } else {
            let pmap = ctx[0];
            let nw = ctx[1];
            let fn_map = ctx[5];
            let p_empty = xa_air_v_bs_empty_p(pout, nw);
            let d_empty = xa_air_v_bs_empty_p(dout, nw);
            let tvars = (if (al_truthy(&(p_empty)) && al_truthy(&(d_empty))) { None } else { xa_air_v_term_vars(term) });
            let e2 = if al_truthy(&(p_empty)) {
                e1
            } else {
                xa_air_v_p1_bs_chk_vars(tvars, pout, pmap, nw, ctx[8], bname, xa_air_term_src(term), e1)
            };
            let to = xa_air_term_op(term);
            let tc_op = (if stringp(to) { to } else { to.to_string() });
            let tc_known = if (!al_truthy(&(d_empty))) {
                if ((tc_op == "tailcall") || (tc_op == "tailcall.u")) {
                    {
                        let cn = xa_air_v_callee_name(xa_air_term_args(term));
                        (if (!cn.is_none()) { xa_sb_has_p(cn, fn_map) } else { None })
                    }
                } else {
                    None
                }
            } else {
                None
            };
            let e3 = if ((!al_truthy(&(d_empty))) &&
                    tc_known.is_none() &&
                    al_truthy(&(xa_air_v_tailcall_safepoint_p(term, fn_map, ctx[6])))) {
                xa_air_v_p1_bs_chk_call(tvars, dout, pmap, nw, tc_op, ctx[8], bname, xa_air_term_src(term), e2)
            } else {
                e2
            };
            xa_air_v_p1_bs_emit(blocks, al_wrap((b + 1)), nb, rpo_num, din, pin, seen, ctx, e3)
        }
    }
}

/// Builds an `n`-element list repeating `v`, tail-recursively.
// local
fn xa_air_rep_val(n: i64, v: Val, acc: Val) -> Vec<Val> {
    if (n <= 0) {
        acc
    } else {
        xa_air_rep_val(al_wrap((n - 1)), v, cons(v, acc))
    }
}

/// Allocates a fresh unique `n`-element vector filled with `v` (Stage-0 safe alternative to `vec-make`).
// !unique: -> !vec
pub fn xa_air_mk_vec_fill(n: i64, v: Val) -> Vec<Val> {
    apply(vec, xa_air_rep_val(n, v, None))
}

