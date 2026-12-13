// [Alien pure view (rust) | 68 fns, 0 structs | 0 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Returns true if `s` is a Lean 4 keyword or core Init type/constructor name that cannot be a module or def name.
pub fn xal_as_lean_keyword_p(s: String) -> bool {
    al_or(
        xal_lean_keyword_p(s),
        || (
            (s == "end") ||
            (
                (s == "none") ||
                (
                    (s == "some") ||
                    (
                        (s == "match") ||
                        (
                            (s == "where") ||
                            (
                                (s == "with") ||
                                (
                                    (s == "let") ||
                                    (
                                        (s == "def") ||
                                        (
                                            (s == "if") ||
                                            (
                                                (s == "then") ||
                                                (
                                                    (s == "else") ||
                                                    (
                                                        (s == "in") ||
                                                        (
                                                            (s == "by") ||
                                                            (
                                                                (s == "do") ||
                                                                (
                                                                    (s == "fun") ||
                                                                    (
                                                                        (s == "forall") ||
                                                                        (
                                                                            (s == "return") ||
                                                                            (
                                                                                (s == "structure") ||
                                                                                (
                                                                                    (s == "inductive") ||
                                                                                    (
                                                                                        (s == "theorem") ||
                                                                                        (
                                                                                            (s == "lemma") ||
                                                                                            (
                                                                                                (s == "axiom") ||
                                                                                                (
                                                                                                    (s == "namespace") ||
                                                                                                    (
                                                                                                        (s == "section") ||
                                                                                                        (
                                                                                                            (s == "open") ||
                                                                                                            (
                                                                                                                (s == "import") ||
                                                                                                                (
                                                                                                                    (s == "true") ||
                                                                                                                    (
                                                                                                                        (s == "false") ||
                                                                                                                        (
                                                                                                                            (s == "Nat") ||
                                                                                                                            (
                                                                                                                                (s == "BitVec") ||
                                                                                                                                (
                                                                                                                                    (s == "UInt8") ||
                                                                                                                                    (
                                                                                                                                        (s == "Bool") ||
                                                                                                                                        (
                                                                                                                                            (s == "List") ||
                                                                                                                                            (
                                                                                                                                                (s == "Option") ||
                                                                                                                                                (
                                                                                                                                                    (s == "Unit") ||
                                                                                                                                                    (
                                                                                                                                                        (s == "Int") ||
                                                                                                                                                        (
                                                                                                                                                            (s == "String") ||
                                                                                                                                                            (
                                                                                                                                                                (s == "Char") ||
                                                                                                                                                                (
                                                                                                                                                                    (s == "Type") ||
                                                                                                                                                                    ((s == "Prop") || ((s == "Sort") || ((s == "PUnit") || ((s == "Empty") || (s == "Decidable")))))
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

/// Returns true if `s` collides with an AlienSModel prelude declaration or reserved runtime parameter.
pub fn xal_as_prelude_symbol_p(s: String) -> bool {
    (
        (s == "oracle") ||
        (
            (s == "io") ||
            (
                (s == "fuel") ||
                (
                    (s == "Word") ||
                    (
                        (s == "Slice") ||
                        (
                            (s == "SRes") ||
                            (
                                (s == "Flow") ||
                                (
                                    (s == "FenceKind") ||
                                    (
                                        (s == "IoOp") ||
                                        (
                                            (s == "IoReply") ||
                                            (
                                                (s == "IoEvent") ||
                                                (
                                                    (s == "IoEnv") ||
                                                    (
                                                        (s == "defaultFuel") ||
                                                        (
                                                            (s == "widthMask") ||
                                                            (
                                                                (s == "normalizeReply") ||
                                                                (
                                                                    (s == "mkEvent") ||
                                                                    (
                                                                        (s == "sWord") ||
                                                                        (
                                                                            (s == "sShl") ||
                                                                            (
                                                                                (s == "sShr") ||
                                                                                (
                                                                                    (s == "sSar") ||
                                                                                    (
                                                                                        (s == "sUmulh") ||
                                                                                        (
                                                                                            (s == "sMulh") ||
                                                                                            (
                                                                                                (s == "byteAt") ||
                                                                                                (
                                                                                                    (s == "sBswap64") ||
                                                                                                    (
                                                                                                        (s == "sCtz") ||
                                                                                                        (
                                                                                                            (s == "sClz") ||
                                                                                                            (
                                                                                                                (s == "sPopcnt") ||
                                                                                                                (
                                                                                                                    (s == "sPopcntSwar") ||
                                                                                                                    (
                                                                                                                        (s == "sFence") ||
                                                                                                                        (
                                                                                                                            (s == "sIsaWord") ||
                                                                                                                            (
                                                                                                                                (s == "sIsaVoid") ||
                                                                                                                                (
                                                                                                                                    (s == "sIsaPair") ||
                                                                                                                                    ((s == "sIsaQuad") || ((s == "valFits") || ((s == "checkBytes") || (s == "popcnt8Nat"))))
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
    )
}

/// Tail-recursively validates ASCII identifier characters in one Lean segment.
// local
fn xal_as_valid_seg_chars_p(s: String, i: i64, n: i64) -> bool {
    if (i >= n) {
        true
    } else {
        let c = al_at(s, i);
        if (((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122)) || ((c >= 48) && (c <= 57)) || (c == 95)) {
            xal_as_valid_seg_chars_p(s, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// Validates a single non-dotted Lean 4 identifier segment, rejecting empty strings and Lean keywords.
pub fn xal_as_valid_lean_seg_p(s: String) -> bool {
    let n = s.len();
    if (n == 0) {
        None
    } else {
        let c0 = al_at(s, 0);
        if (((c0 >= 65) && (c0 <= 90)) || ((c0 >= 97) && (c0 <= 122)) || (c0 == 95)) {
            if al_truthy(&(xal_as_valid_seg_chars_p(s, 1, n))) {
                (!al_truthy(&(xal_as_lean_keyword_p(s))))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Tail-recursively validates every dot-separated segment of a Lean module or namespace name.
// local
fn xal_as_valid_mod_segs_p(s: String, start: i64, i: i64, n: i64) -> bool {
    if (i >= n) {
        xal_as_valid_lean_seg_p((&s[start..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if (al_at(s, i) == 46) {
        if al_truthy(&(xal_as_valid_lean_seg_p((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))) {
            xal_as_valid_mod_segs_p(s, al_wrap((i + 1)), al_wrap((i + 1)), n)
        } else {
            None
        }
    } else {
        xal_as_valid_mod_segs_p(s, start, al_wrap((i + 1)), n)
    }
}

/// Validates a Lean 4 module or namespace identifier (dot-separated non-keyword segments).
pub fn xal_as_valid_lean_mod_p(s: String) -> bool {
    if (s.len() == 0) {
        None
    } else {
        xal_as_valid_mod_segs_p(s, 0, 0, s.len())
    }
}

/// Maps an Alien-S leaf or struct name to its readable Lean def identifier (`-` -> `_`), failing on invalid chars or keywords.
// local
fn xal_as_def_ident_loop(s: String, i: i64, n: i64, acc: Vec<String>) -> XalRespair {
    if (i >= n) {
        cons(true, bytes_concat(reverse(acc)))
    } else {
        let c = al_at(s, i);
        if (((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122)) || ((c >= 48) && (c <= 57)) || (c == 95)) {
            xal_as_def_ident_loop(s, al_wrap((i + 1)), n, cons((&s[i..al_wrap((i + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
        } else if (c == 45) {
            xal_as_def_ident_loop(s, al_wrap((i + 1)), n, cons("_", acc))
        } else {
            cons(None, concat("Alien-S: unsupported character in Lean def name ", s))
        }
    }
}

/// Validates and converts a top-level leaf or struct name into a safe, readable Lean 4 definition identifier.
pub fn xal_as_lean_def_ident(raw: String) -> XalRespair {
    if (raw.len() == 0) {
        cons(None, "Alien-S: empty definition name")
    } else {
        let c0 = al_at(raw, 0);
        if (!(((c0 >= 65) && (c0 <= 90)) || ((c0 >= 97) && (c0 <= 122)) || (c0 == 95))) {
            cons(None, concat("Alien-S: Lean def name must start with ASCII letter or underscore: ", raw))
        } else {
            xal_let_ok(
                (id(xal_as_def_ident_loop(raw, 0, raw.len(), None)))(),
                (if al_truthy(&(xal_as_lean_keyword_p(id))) { cons(None, concat("Alien-S: definition name collides with Lean keyword or core type: ", id)) } else { (if al_truthy(&(xal_as_prelude_symbol_p(id))) { cons(None, concat("Alien-S: definition name collides with AlienSModel prelude symbol: ", id)) } else { cons(true, id) }) })
            )
        }
    }
}

/// Returns true when a symbol string starts with prefix `pfx`.
// local
fn xal_as_pfx_p(s: String, pfx: String) -> bool {
    xal_str_starts_with_p(s, pfx)
}

/// Validates a Typed Alien-S identifier symbol (non-empty, not nil/t, not xa-s-*, valid UTF-8).
pub fn xal_as_valid_name(x: Val) -> XalRespair {
    if (symbolp(x) && (!x.is_none()) && (!(al_eq(x, true)))) {
        let s = symbol_to_string(x);
        if (s.len() == 0) {
            cons(None, "Alien-S: empty identifier")
        } else if (!(al_truthy(&(xal_utf8_valid_p(s, 0, s.len()))))) {
            cons(None, concat("Alien-S: non-UTF-8 identifier ", s))
        } else if al_truthy(&(xal_as_pfx_p(s, "xa-s-"))) {
            cons(None, "Alien-S: names beginning with xa-s- are reserved")
        } else {
            cons(true, s)
        }
    } else {
        cons(None, "Alien-S: expected an identifier")
    }
}

/// Validates a module-mode leaf name, rejecting reserved runtime and assembler prefixes.
// local
fn xal_as_check_leaf_name(x: Val, standalone_p: bool) -> XalRespair {
    xal_let_ok(
        nm(xal_as_valid_name(x))(),
        if ((!al_truthy(&(standalone_p))) &&
                (al_truthy(&(xal_as_pfx_p(nm, "rt_"))) ||
                    al_truthy(&(xal_as_pfx_p(nm, "_"))) ||
                    al_truthy(&(xal_as_pfx_p(nm, "xa_"))) ||
                    al_truthy(&(xal_as_pfx_p(nm, "m4b_"))) ||
                    al_truthy(&(xal_as_pfx_p(nm, "acr_"))) ||
                    al_truthy(&(xal_as_pfx_p(nm, "xfn_"))) ||
                    al_truthy(&(xal_as_pfx_p(nm, "alien_"))) ||
                    (nm == "main"))) {
            cons(None, concat("Alien-S: reserved leaf name ", nm))
        } else {
            cons(true, nm)
        }
    )
}

/// Returns the ASCII-uppercased version of string `s`.
pub fn xal_as_ascii_upper(s: String) -> String {
    bytes_ascii_upcase(s)
}

/// Looks up an allowlisted AArch64 system register (exact 27-sysreg table), returning `(canon . access)` or nil.
pub fn xal_as_sysreg_info(name: String) -> Option<(String, String)> {
    let u = xal_as_ascii_upper(name);
    if ((u == "CNTVCT_EL0") ||
        (u == "CNTFRQ_EL0") ||
        (u == "MPIDR_EL1") ||
        (u == "ID_AA64ISAR0_EL1") ||
        (u == "RNDR") ||
        (u == "RNDRRS") ||
        (u == "ICC_IAR0_EL1") ||
        (u == "ICC_HPPIR0_EL1") ||
        (u == "ICC_RPR_EL1") ||
        (u == "ICC_IAR1_EL1") ||
        (u == "ICC_HPPIR1_EL1")) {
        cons(u, "ro")
    } else if ((u == "ICC_EOIR0_EL1") ||
        (u == "ICC_DIR_EL1") ||
        (u == "ICC_SGI1R_EL1") ||
        (u == "ICC_ASGI1R_EL1") ||
        (u == "ICC_SGI0R_EL1") ||
        (u == "ICC_EOIR1_EL1")) {
        cons(u, "wo")
    } else if ((u == "CNTV_CTL_EL0") ||
        (u == "CNTV_CVAL_EL0") ||
        (u == "CNTV_TVAL_EL0") ||
        (u == "ICC_PMR_EL1") ||
        (u == "ICC_BPR0_EL1") ||
        (u == "ICC_BPR1_EL1") ||
        (u == "ICC_CTLR_EL1") ||
        (u == "ICC_SRE_EL1") ||
        (u == "ICC_IGRPEN0_EL1") ||
        (u == "ICC_IGRPEN1_EL1")) {
        cons(u, "rw")
    } else {
        None
    }
}

/// Returns `(arch kind nargs ndsts v1-excl-p)` for a Typed Alien-S ISA intrinsic symbol, or nil if not an ISA op.
pub fn xal_as_isa_info(op: Symbol) -> Option<Vec<Val>> {
    if (al_eq(op, sym("x64-in8")) ||
        al_eq(op, sym("x64-in16")) ||
        al_eq(op, sym("x64-in32")) ||
        al_eq(op, sym("x64-rdmsr"))) {
        vec!["x86-64", sym("expr"), 1, 1, None]
    } else if al_eq(op, sym("x64-rdtsc")) {
        vec!["x86-64", sym("expr"), 0, 1, None]
    } else if (al_eq(op, sym("x64-out8!")) ||
        al_eq(op, sym("x64-out16!")) ||
        al_eq(op, sym("x64-out32!")) ||
        al_eq(op, sym("x64-wrmsr!"))) {
        vec!["x86-64", sym("stmt"), 2, 0, None]
    } else if al_eq(op, sym("x64-hlt")) {
        vec!["x86-64", sym("stmt"), 0, 0, true]
    } else if al_eq(op, sym("x64-cpuid")) {
        vec!["x86-64", sym("mv"), 2, 4, None]
    } else if (al_eq(op, sym("x64-rdrand")) || al_eq(op, sym("x64-rdseed"))) {
        vec!["x86-64", sym("mv"), 0, 2, None]
    } else if al_eq(op, sym("a64-mrs")) {
        vec!["aarch64", sym("expr"), 1, 1, None]
    } else if al_eq(op, sym("a64-msr!")) {
        vec!["aarch64", sym("stmt"), 2, 0, None]
    } else if (al_eq(op, sym("a64-rndr")) || al_eq(op, sym("a64-rndrrs"))) {
        vec!["aarch64", sym("mv"), 0, 2, None]
    } else if (al_eq(op, sym("a64-hvc0")) || al_eq(op, sym("a64-smc0"))) {
        vec!["aarch64", sym("mv"), 4, 4, true]
    } else if al_eq(op, sym("a64-wfi")) {
        vec!["aarch64", sym("stmt"), 0, 0, true]
    } else if al_eq(op, sym("a64-dc-ivac")) {
        vec!["aarch64", sym("stmt"), 1, 0, true]
    } else if (al_eq(op, sym("a64-dc-cvac")) ||
        al_eq(op, sym("a64-dc-civac")) ||
        al_eq(op, sym("a64-ic-ivau"))) {
        vec!["aarch64", sym("stmt"), 1, 0, None]
    } else if (al_eq(op, sym("a64-dsb-sy")) ||
        al_eq(op, sym("a64-dsb-ish")) ||
        al_eq(op, sym("a64-dsb-ishst")) ||
        al_eq(op, sym("a64-isb"))) {
        vec!["aarch64", sym("stmt"), 0, 0, None]
    } else {
        None
    }
}

/// Single mode-dependent predicate deciding whether op steps IoEnv and threads oracle/IoEnv into callers.
pub fn xal_as_io_active_p(op: Symbol, mmio_model: String, isa_oracle: Option<String>) -> bool {
    if (al_eq(op, sym("mmio-load-u8")) ||
        al_eq(op, sym("mmio-load-u16")) ||
        al_eq(op, sym("mmio-load-u32")) ||
        al_eq(op, sym("mmio-load-u64")) ||
        al_eq(op, sym("mmio-put-u8!")) ||
        al_eq(op, sym("mmio-put-u16!")) ||
        al_eq(op, sym("mmio-put-u32!")) ||
        al_eq(op, sym("mmio-put-u64!"))) {
        (mmio_model == "trace")
    } else if (al_eq(op, sym("fence-acq")) || al_eq(op, sym("fence-rel")) || al_eq(op, sym("fence-seq"))) {
        ((mmio_model == "trace") || (!isa_oracle.is_none()))
    } else if (!xal_as_isa_info(op).is_none()) {
        (!isa_oracle.is_none())
    } else {
        None
    }
}

/// Indexes all top-level def/def- forms in a source file into `(def-map . dup-set)`.
// local
fn xal_as_index_top_defs(forms: Vec<Val>, dmap: HashMap<String, Val>, dups: HashMap<String, bool>) -> (HashMap<String, Val>, HashMap<String, bool>) {
    if forms.is_none() {
        cons(dmap, dups)
    } else {
        let f = head(forms);
        if (pairp(f) &&
            al_truthy(&(xal_proper_list_p(f))) &&
            (xal_proper_list_len(f) >= 3) &&
            (al_eq(head(f), sym("def")) || al_eq(head(f), sym("def-"))) &&
            symbolp(nth(1, f))) {
            let nm = symbol_to_string(nth(1, f));
            if dmap.contains_key(nm) {
                xal_as_index_top_defs(tail(forms), dmap, map_put(dups, nm, true))
            } else {
                xal_as_index_top_defs(tail(forms), map_put(dmap, nm, f), dups)
            }
        } else {
            xal_as_index_top_defs(tail(forms), dmap, dups)
        }
    }
}

/// Expands the closed syntactic argument list of `(append (<d1>) (<d2>) ...)` with depth and total-form caps.
// local
fn xal_as_expand_qdef_append(args: Vec<Val>, dmap: HashMap<String, Val>, dups: HashMap<String, bool>, standalone_p: bool, depth: i64, vis: HashMap<String, bool>, rem: i64, acc: Vec<Val>) -> XalRespair {
    if args.is_none() {
        cons(true, cons(reverse(acc), rem))
    } else {
        let a = head(args);
        if (!(pairp(a) &&
            al_truthy(&(xal_proper_list_p(a))) &&
            (xal_proper_list_len(a) == 1) &&
            symbolp(head(a)))) {
            cons(None, "quoted-def: append arguments must be 0-arg same-file quoted-def calls (<name>)")
        } else {
            xal_let_ok(
                (sub(xal_as_expand_one_qdef(symbol_to_string(head(a)), dmap, dups, standalone_p, al_wrap((depth + 1)), vis, rem)))(),
                xal_as_expand_qdef_append(tail(args), dmap, dups, standalone_p, depth, vis, tail(sub), xal_rev_append(reverse(head(sub)), acc))
            )
        }
    }
}

/// Expands one named 0-arg quoted-def enforcing strict depth < 16 and total expanded form budget <= 4096.
// local
fn xal_as_expand_one_qdef(qname: String, dmap: HashMap<String, Val>, dups: HashMap<String, bool>, standalone_p: bool, depth: i64, vis: HashMap<String, bool>, rem: i64) -> XalRespair {
    if (depth >= 16) {
        cons(None, concat("quoted-def: expansion depth reaches limit 16 at ", qname))
    } else if vis.contains_key(qname) {
        cons(None, concat("quoted-def: cycle detected involving ", qname))
    } else if dups.contains_key(qname) {
        cons(None, concat("quoted-def: duplicate definition in source file: ", qname))
    } else if (!dmap.contains_key(qname)) {
        cons(None, concat("quoted-def: definition not found: ", qname))
    } else {
        let f = dmap.get(qname);
        if (!((xal_proper_list_len(f) == 4) && (nth(2, f)).is_none())) {
            cons(None, concat("quoted-def: expected 0-arg (def ", qname, " () <body>)"))
        } else {
            let body = nth(3, f);
            let vis1 = map_put(vis, qname, true);
            if (pairp(body) &&
                al_truthy(&(xal_proper_list_p(body))) &&
                (xal_proper_list_len(body) == 2) &&
                al_eq(head(body), sym("quote")) &&
                al_truthy(&(xal_proper_list_p(nth(1, body))))) {
                let xs = nth(1, body);
                let cnt = xal_proper_list_len(xs);
                if (cnt > rem) {
                    cons(None, "quoted-def: total expanded forms exceed 4096 limit")
                } else {
                    cons(true, cons(xs, al_wrap((rem - cnt))))
                }
            } else if (pairp(body) &&
                al_truthy(&(xal_proper_list_p(body))) &&
                (xal_proper_list_len(body) >= 2) &&
                al_eq(head(body), sym("append"))) {
                xal_as_expand_qdef_append(tail(body), dmap, dups, standalone_p, depth, vis1, rem, None)
            } else if (al_truthy(&(standalone_p)) &&
                pairp(body) &&
                al_truthy(&(xal_proper_list_p(body))) &&
                (xal_proper_list_len(body) == 2) &&
                al_eq(head(body), sym("xa-air-rt-s-expand")) &&
                pairp(nth(1, body)) &&
                al_truthy(&(xal_proper_list_p(nth(1, body)))) &&
                (xal_proper_list_len(nth(1, body)) == 2) &&
                al_eq(head(nth(1, body)), sym("quote")) &&
                pairp(nth(1, nth(1, body))) &&
                al_truthy(&(xal_proper_list_p(nth(1, nth(1, body))))) &&
                al_eq(head(nth(1, nth(1, body))), sym("def"))) {
                if (rem < 1) {
                    cons(None, "quoted-def: total expanded forms exceed 4096 limit")
                } else {
                    cons(true, cons(vec![nth(1, nth(1, body))], al_wrap((rem - 1))))
                }
            } else {
                cons(None, concat("quoted-def: unsupported dynamic or non-closed body in ", qname))
            }
        }
    }
}

/// Extracts Typed Alien-S forms in exact CLI order from named quoted-defs in one parsed file.
pub fn xal_as_extract_quoted_defs(forms: Vec<Val>, qnames: Vec<String>, standalone_p: bool) -> XalRespair {
    let idx = xal_as_index_top_defs(forms, HashMap::new(), HashMap::new());
    let dmap = head(idx);
    let dups = tail(idx);
    xal_as_extract_qdefs_loop(qnames, dmap, dups, standalone_p, 4096, None)
}

/// Tail-recursively extracts and concatenates each requested quoted-def name in order under a shared 4096-form cap.
// local
fn xal_as_extract_qdefs_loop(qnames: Vec<String>, dmap: HashMap<String, Val>, dups: HashMap<String, bool>, standalone_p: bool, rem: i64, acc: Vec<Val>) -> XalRespair {
    if qnames.is_none() {
        cons(true, reverse(acc))
    } else {
        xal_let_ok(
            (res(xal_as_expand_one_qdef(head(qnames), dmap, dups, standalone_p, 0, HashMap::new(), rem)))(),
            xal_as_extract_qdefs_loop(tail(qnames), dmap, dups, standalone_p, tail(res), xal_rev_append(reverse(head(res)), acc))
        )
    }
}

/// Returns byte width of a struct-layout field type or an error diagnostic.
// local
fn xal_as_field_width(ty: Val) -> XalRespair {
    if al_eq(ty, sym("u8")) {
        cons(true, 1)
    } else if al_eq(ty, sym("u16")) {
        cons(true, 2)
    } else if al_eq(ty, sym("u32")) {
        cons(true, 4)
    } else if (al_eq(ty, sym("u64")) || al_eq(ty, sym("i64"))) {
        cons(true, 8)
    } else {
        cons(None, "Alien-S: struct-layout field type must be u8, u16, u32, u64, or i64")
    }
}

/// Rounds non-negative byte offset up to the next multiple of alignment `a`.
// local
fn xal_as_align_up(off: i64, a: i64) -> i64 {
    let r = al_mod(off, a);
    if (r == 0) {
        off
    } else {
        al_wrap((off + al_wrap((a - r))))
    }
}

/// Parses struct-layout fields into `(vec total-size max-align fields-list fields-map)`.
// local
fn xal_as_parse_fields(fs: Vec<Val>, packed_p: bool, off: i64, maxa: i64, flist: Vec<Vec<Val>>, fmap: HashMap<String, Vec<Val>>) -> XalRespair {
    if fs.is_none() {
        let tot = (if al_truthy(&(packed_p)) { off } else { xal_as_align_up(off, maxa) });
        if (tot > 65536) {
            cons(None, "Alien-S: struct-layout exceeds 65536-byte limit")
        } else {
            cons(true, vec![tot, maxa, reverse(flist), fmap])
        }
    } else {
        let f = head(fs);
        if (!(pairp(f) && al_truthy(&(xal_proper_list_p(f))) && (xal_proper_list_len(f) == 2))) {
            cons(None, "Alien-S: expected (field type) in struct-layout")
        } else {
            xal_let_ok(
                fnm(xal_as_valid_name(head(f)))(w(xal_as_field_width(nth(1, f)))),
                if fmap.contains_key(fnm) {
                    cons(None, concat("Alien-S: duplicate struct field ", fnm))
                } else {
                    {
                        let fa = (if al_truthy(&(packed_p)) { 1 } else { w });
                        let aoff = xal_as_align_up(off, fa);
                        let nmaxa = (if (fa > maxa) { fa } else { maxa });
                        let frec = vec![fnm, aoff, w, nth(1, f)];
                        xal_as_parse_fields(tail(fs), packed_p, al_wrap((aoff + w)), nmaxa, cons(frec, flist), map_put(fmap, fnm, frec))
                    }
                }
            )
        }
    }
}

/// Parses one `(struct-layout [:packed] Name (field ty) ...)` form.
// local
fn xal_as_parse_struct(form: Vec<Val>, smap: HashMap<String, Vec<Val>>) -> XalRespair {
    let rest = tail(form);
    let packed_p = (pairp(rest) && (symbolp(head(rest)) && (symbol_to_string(head(rest)) == ":packed")));
    let after = (if al_truthy(&(packed_p)) { tail(rest) } else { rest });
    if (!(pairp(after) && pairp(tail(after)))) {
        cons(None, "Alien-S: expected (struct-layout [:packed] Name (field ty) ...)")
    } else {
        xal_let_ok(
            snm(xal_as_valid_name(head(after)))(),
            if smap.contains_key(snm) {
                cons(None, concat("Alien-S: duplicate struct-layout ", snm))
            } else {
                xal_let_ok(
                    (desc(xal_as_parse_fields(tail(after), packed_p, 0, 1, None, HashMap::new())))(),
                    cons(true, vec![snm, al_at(desc, 0), al_at(desc, 1), packed_p, al_at(desc, 2), al_at(desc, 3)])
                )
            }
        )
    }
}

/// Parses a leaf parameter list, validating types, duplicates, and the module-mode 6-word ABI cap.
// local
fn xal_as_parse_params(ps: Vec<Val>, standalone_p: bool, seen: HashMap<String, bool>, nwords: i64, acc: Vec<Vec<Val>>) -> XalRespair {
    if ps.is_none() {
        if ((!al_truthy(&(standalone_p))) && (nwords > 6)) {
            cons(None, "Alien-S: leaf exceeds 6 flattened ABI parameter words")
        } else {
            cons(true, reverse(acc))
        }
    } else {
        let p = head(ps);
        if (!(pairp(p) && al_truthy(&(xal_proper_list_p(p))) && (xal_proper_list_len(p) == 2))) {
            cons(None, "Alien-S: expected (name type) parameter")
        } else {
            xal_let_ok(
                nm(xal_as_valid_name(head(p)))(),
                if seen.contains_key(nm) {
                    cons(None, concat("Alien-S: duplicate parameter ", nm))
                } else {
                    {
                        let ty = nth(1, p);
                        if al_eq(ty, sym("i64")) {
                            xal_as_parse_params(tail(ps), standalone_p, map_put(seen, nm, true), al_wrap((nwords + 1)), cons(vec![nm, sym("i64")], acc))
                        } else if (ty == vec![sym("slice"), sym("u8")]) {
                            xal_as_parse_params(tail(ps), standalone_p, map_put(seen, nm, true), al_wrap((nwords + 2)), cons(vec![nm, sym("slice-ro")], acc))
                        } else if (ty == vec![sym("slice"), sym("u8"), sym("mut")]) {
                            xal_as_parse_params(tail(ps), standalone_p, map_put(seen, nm, true), al_wrap((nwords + 2)), cons(vec![nm, sym("slice-mut")], acc))
                        } else {
                            cons(None, "Alien-S: expected i64, (slice u8), or (slice u8 mut) parameter")
                        }
                    }
                }
            )
        }
    }
}

/// Validates optional `(attrs ...)` clause (only `isr` supported) immediately after `-> i64`.
// local
fn xal_as_check_attrs(as_: Vec<Val>, isr_p: bool) -> XalRespair {
    if as_.is_none() {
        cons(true, isr_p)
    } else if al_eq(head(as_), sym("isr")) {
        xal_as_check_attrs(tail(as_), true)
    } else {
        cons(None, concat("Alien-S: unsupported leaf attribute ", format_sexp(head(as_))))
    }
}

/// Parses optional `(attrs isr)` and returns `(cons isr-p body-stmts)` requiring at least one statement.
// local
fn xal_as_parse_attrs(tail_2: Vec<Val>) -> XalRespair {
    if (pairp(tail_2) &&
        pairp(head(tail_2)) &&
        al_truthy(&(xal_proper_list_p(head(tail_2)))) &&
        al_eq(head(head(tail_2)), sym("attrs"))) {
        let body = tail(tail_2);
        if body.is_none() {
            cons(None, "Alien-S: missing body statements after (attrs ...)")
        } else {
            xal_let_ok((isr_p(xal_as_check_attrs(tail(head(tail_2)), None)))(), cons(true, cons(isr_p, body)))
        }
    } else if tail_2.is_none() {
        cons(None, "Alien-S: missing body statements in leaf")
    } else {
        cons(true, cons(None, tail_2))
    }
}

/// Registers emitted struct constant names (`<S>_sizeof`, `<S>_off_<f>`) in `lean-seen`, failing closed on collision.
// local
fn xal_as_reserve_struct_defs(srec: Vec<Val>, lean_seen: HashMap<String, bool>) -> XalRespair {
    xal_let_ok(
        (sid(xal_as_lean_def_ident(al_at(srec, 0))))(),
        {
            let sznm = concat(sid, "_sizeof");
            if lean_seen.contains_key(sznm) {
                cons(None, concat("Alien-S: emitted Lean definition collision on ", sznm))
            } else {
                xal_as_reserve_field_defs(sid, al_at(srec, 4), map_put(lean_seen, sznm, true))
            }
        }
    )
}

/// Registers emitted `<S>_off_<field>` constant names in `lean-seen`, failing closed on collision.
// local
fn xal_as_reserve_field_defs(sid: String, flist: Vec<Vec<Val>>, lean_seen: HashMap<String, bool>) -> XalRespair {
    if flist.is_none() {
        cons(true, lean_seen)
    } else {
        xal_let_ok(
            (fid(xal_as_lean_def_ident(al_at(head(flist), 0))))(),
            {
                let onm = concat(sid, "_off_", fid);
                if lean_seen.contains_key(onm) {
                    cons(None, concat("Alien-S: emitted Lean definition collision on ", onm))
                } else {
                    xal_as_reserve_field_defs(sid, tail(flist), map_put(lean_seen, onm, true))
                }
            }
        )
    }
}

/// Scans module forms into `(vec structs-list structs-map raw-leaves-list raw-leaves-map)`, checking Lean def collisions.
// local
fn xal_as_scan_forms(forms: Vec<Val>, standalone_p: bool, slist: Vec<Vec<Val>>, smap: HashMap<String, Vec<Val>>, llist: Vec<Vec<Val>>, lmap: HashMap<String, Vec<Val>>, lean_seen: HashMap<String, bool>) -> XalRespair {
    if forms.is_none() {
        cons(true, vec![reverse(slist), smap, reverse(llist), lmap])
    } else {
        let f = head(forms);
        if (!(pairp(f) && al_truthy(&(xal_proper_list_p(f))) && pairp(tail(f)))) {
            cons(None, "Alien-S: expected (struct-layout ...) or (def ...) form")
        } else if al_eq(head(f), sym("struct-layout")) {
            if al_truthy(&(standalone_p)) {
                cons(None, "Alien-S: struct-layout is not allowed in --standalone-leaves mode")
            } else {
                xal_let_ok(
                    (srec(xal_as_parse_struct(f, smap)))(lseen1(xal_as_reserve_struct_defs(srec, lean_seen))),
                    xal_as_scan_forms(tail(forms), standalone_p, cons(srec, slist), map_put(smap, al_at(srec, 0), srec), llist, lmap, lseen1)
                )
            }
        } else if (al_eq(head(f), sym("def")) &&
            (xal_proper_list_len(f) >= 6) &&
            al_truthy(&(xal_proper_list_p(nth(2, f)))) &&
            al_eq(nth(3, f), sym("->")) &&
            al_eq(nth(4, f), sym("i64"))) {
            xal_let_ok(
                (nm(xal_as_check_leaf_name(nth(1, f), standalone_p)))(lid(xal_as_lean_def_ident(nm))),
                (if lmap.contains_key(nm) { cons(None, concat("Alien-S: duplicate leaf def ", nm)) } else { (if lean_seen.contains_key(lid) { cons(None, concat("Alien-S: emitted Lean definition collision on ", lid)) } else { xal_let_ok(
                    (params(xal_as_parse_params(nth(2, f), standalone_p, HashMap::new(), 0, None)))(ab(xal_as_parse_attrs(tail(tail(tail(tail(tail(f)))))))),
                    {
                        let lrec = vec![nm, params, head(ab), tail(ab)];
                        xal_as_scan_forms(tail(forms), standalone_p, slist, smap, cons(lrec, llist), map_put(lmap, nm, lrec), map_put(lean_seen, lid, true))
                    }
                ) }) })
            )
        } else {
            cons(None, "Alien-S: expected (struct-layout ...) or (def name (params...) -> i64 ...)")
        }
    }
}

/// Pushes let/let* initializer expressions onto a dependency-collection worklist.
// local
fn xal_as_push_let_inits(bs: Val, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(bs)) {
        stk
    } else {
        let b = head(bs);
        xal_as_push_let_inits(tail(bs), if (pairp(b) && al_truthy(&(xal_proper_list_p(b))) && (xal_proper_list_len(b) == 3)) {
            cons(nth(2, b), stk)
        } else {
            stk
        })
    }
}

/// Collects `(callees . structs)` referenced by a leaf body worklist for DAG sorting and --roots shaking.
// local
fn xal_as_collect_refs(stk: Vec<Val>, cset: HashMap<String, bool>, clist: Vec<String>, sset: HashMap<String, bool>) -> (Vec<String>, HashMap<String, bool>) {
    if stk.is_none() {
        cons(reverse(clist), sset)
    } else {
        let x = head(stk);
        let rest = tail(stk);
        if (!(pairp(x) && al_truthy(&(xal_proper_list_p(x))))) {
            xal_as_collect_refs(rest, cset, clist, sset)
        } else {
            let op = head(x);
            let args = tail(x);
            if ((al_eq(op, sym("let")) || al_eq(op, sym("let*"))) && pairp(args)) {
                xal_as_collect_refs(xal_as_push_let_inits(head(args), xal_append_fast(tail(args), rest)), cset, clist, sset)
            } else if (al_eq(op, sym("let-mv")) && pairp(args) && pairp(tail(args))) {
                xal_as_collect_refs(xal_append_fast(tail(args), rest), cset, clist, sset)
            } else if (al_eq(op, sym("call-leaf")) && pairp(args) && symbolp(head(args))) {
                let cnm = symbol_to_string(head(args));
                let ncset = map_put(cset, cnm, true);
                let nclist = (if cset.contains_key(cnm) { clist } else { cons(cnm, clist) });
                xal_as_collect_refs(xal_append_fast(tail(args), rest), ncset, nclist, sset)
            } else if ((al_eq(op, sym("sizeof")) ||
                    al_eq(op, sym("offsetof")) ||
                    al_eq(op, sym("field-get")) ||
                    al_eq(op, sym("field-put!"))) &&
                pairp(args) &&
                symbolp(head(args))) {
                let snm = symbol_to_string(head(args));
                xal_as_collect_refs(xal_append_fast(tail(args), rest), cset, clist, map_put(sset, snm, true))
            } else {
                xal_as_collect_refs(xal_append_fast(args, rest), cset, clist, sset)
            }
        }
    }
}

/// Depth-first topological sort of the call-leaf DAG (callees before callers), rejecting cycles and unknown callees.
// local
fn xal_as_topo_dfs(stk: Vec<(Symbol, String)>, edges: HashMap<String, Vec<String>>, lmap: HashMap<String, Vec<Val>>, marks: HashMap<String, Symbol>, order: Vec<String>) -> XalRespair {
    if stk.is_none() {
        cons(true, cons(marks, order))
    } else {
        let top = head(stk);
        let kind = head(top);
        let nm = tail(top);
        let mk = al_map_get_or(marks, nm, None);
        if al_eq(kind, sym("done")) {
            xal_as_topo_dfs(tail(stk), edges, lmap, map_put(marks, nm, sym("black")), cons(nm, order))
        } else if al_eq(mk, sym("gray")) {
            cons(None, concat("Alien-S: recursive call-leaf cycle involving ", nm))
        } else if al_eq(mk, sym("black")) {
            xal_as_topo_dfs(tail(stk), edges, lmap, marks, order)
        } else if (!lmap.contains_key(nm)) {
            cons(None, concat("Alien-S: unknown call-leaf callee ", nm))
        } else {
            let cs = al_map_get_or(edges, nm, None);
            xal_as_topo_dfs(xal_as_push_visits(cs, cons(cons(sym("done"), nm), tail(stk))), edges, lmap, map_put(marks, nm, sym("gray")), order)
        }
    }
}

/// Pushes `(cons 'visit callee)` entries in reverse so left-to-right callee order is preserved.
// local
fn xal_as_push_visits(cs: Vec<String>, stk: Vec<(Symbol, String)>) -> Vec<(Symbol, String)> {
    if cs.is_none() {
        stk
    } else {
        xal_as_push_visits(tail(cs), cons(cons(sym("visit"), head(cs)), stk))
    }
}

/// Runs topological DFS over all requested root names (or all module leaves), returning callees-first order.
// local
fn xal_as_topo_order(roots: Vec<String>, edges: HashMap<String, Vec<String>>, lmap: HashMap<String, Vec<Val>>, marks: HashMap<String, Symbol>, order: Vec<String>) -> XalRespair {
    if roots.is_none() {
        cons(true, reverse(order))
    } else {
        let r = head(roots);
        if (!lmap.contains_key(r)) {
            cons(None, concat("Alien-S: unknown --roots leaf ", r))
        } else {
            xal_let_ok(
                (res(xal_as_topo_dfs(vec![cons(sym("visit"), r)], edges, lmap, marks, order)))(),
                xal_as_topo_order(tail(roots), edges, lmap, head(res), tail(res))
            )
        }
    }
}

/// Builds `(edges . struct-refs)` maps for all scanned raw leaves.
// local
fn xal_as_build_dep_maps(llist: Vec<Vec<Val>>, edges: HashMap<String, Vec<String>>, srefs: HashMap<String, HashMap<String, bool>>) -> (HashMap<String, Vec<String>>, HashMap<String, HashMap<String, bool>>) {
    if llist.is_none() {
        cons(edges, srefs)
    } else {
        let l = head(llist);
        let nm = al_at(l, 0);
        let refs = xal_as_collect_refs(al_at(l, 3), HashMap::new(), None, HashMap::new());
        xal_as_build_dep_maps(tail(llist), map_put(edges, nm, head(refs)), map_put(srefs, nm, tail(refs)))
    }
}

/// Collects the union of struct names referenced by the retained leaf list.
// local
fn xal_as_union_struct_refs(names: Vec<String>, srefs: HashMap<String, HashMap<String, bool>>, acc: HashMap<String, bool>) -> HashMap<String, bool> {
    if names.is_none() {
        acc
    } else {
        xal_as_union_struct_refs(tail(names), srefs, xal_as_merge_bool_map(map_keys(al_map_get_or(srefs, head(names), HashMap::new())), acc))
    }
}

/// Inserts every key in `ks` into boolean set `acc`.
// local
fn xal_as_merge_bool_map(ks: Vec<String>, acc: HashMap<String, bool>) -> HashMap<String, bool> {
    if ks.is_none() {
        acc
    } else {
        xal_as_merge_bool_map(tail(ks), map_put(acc, head(ks), true))
    }
}

/// Filters struct list to only structs present in `keep-set` when `--roots` shaking is active.
// local
fn xal_as_filter_structs(slist: Vec<Vec<Val>>, keep: HashMap<String, bool>, acc: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if slist.is_none() {
        reverse(acc)
    } else {
        let s = head(slist);
        xal_as_filter_structs(tail(slist), keep, (if keep.contains_key(al_at(s, 0)) { cons(s, acc) } else { acc }))
    }
}

/// Records a slice access kind bit (`1` RAM, `2` MMIO) in analysis state `st` (`vec skinds uses-io priv unchk`).
// local
fn xal_as_mark_slice(st: Vec<Val>, snm: String, bit: i64) -> XalRespair {
    let sk = al_at(st, 0);
    let old = al_map_get_or(sk, snm, 0);
    let nw = (old | bit);
    if (nw == 3) {
        cons(
            None,
            concat("Alien-S: slice parameter ", snm, " cannot be used for both RAM and MMIO accesses")
        )
    } else {
        cons(true, vec![map_put(sk, snm, nw), al_at(st, 1), al_at(st, 2), al_at(st, 3)])
    }
}

/// Marks `uses-io` and/or `priv` flags on the leaf analysis state vector.
// local
fn xal_as_mark_io(st: Vec<Val>, io_p: bool, priv_p: bool) -> Vec<Val> {
    vec![al_at(st, 0), al_or(al_at(st, 1), || io_p), al_or(al_at(st, 2), || priv_p), al_at(st, 3)]
}

/// Marks `uses-unchecked` on the leaf analysis state vector.
// local
fn xal_as_mark_unchk(st: Vec<Val>) -> Vec<Val> {
    vec![al_at(st, 0), al_at(st, 1), al_at(st, 2), true]
}

/// Looks up a binding in leaf lexical env (`map str sym`: `'i64`, `'slice-ro`, `'slice-mut`).
// local
fn xal_as_env_get(x: Val, env: HashMap<String, Symbol>) -> XalRespair {
    xal_let_ok(
        nm(xal_as_valid_name(x))(),
        if env.contains_key(nm) {
            cons(true, cons(nm, env.get(nm)))
        } else {
            cons(None, concat("Alien-S: unbound name ", nm))
        }
    )
}

/// Resolves a slice parameter in `env`, requiring `(slice u8 mut)` when `need-mut` is true.
// local
fn xal_as_check_slice_arg(x: Val, env: HashMap<String, Symbol>, need_mut: bool) -> XalRespair {
    xal_let_ok(
        (b(xal_as_env_get(x, env)))(),
        {
            let nm = head(b);
            let k = tail(b);
            if al_eq(k, sym("slice-mut")) {
                cons(true, nm)
            } else if (al_eq(k, sym("slice-ro")) && (!al_truthy(&(need_mut)))) {
                cons(true, nm)
            } else if al_truthy(&(need_mut)) {
                cons(None, concat("Alien-S: expected (slice u8 mut) parameter, got ", nm))
            } else {
                cons(None, concat("Alien-S: expected (slice u8) parameter, got ", nm))
            }
        }
    )
}

/// Validates an ISA intrinsic against `--isa-oracle`, architecture match, v1 exclusions, and sysreg rules.
// local
fn xal_as_check_isa_op(op: Symbol, want_kind: Symbol, isa_oracle: Option<String>) -> XalRespair {
    let info = xal_as_isa_info(op);
    if info.is_none() {
        cons(None, concat("Alien-S: unknown ISA intrinsic ", symbol_to_string(op)))
    } else if (!(al_eq(nth(1, info), want_kind))) {
        cons(None, concat("Alien-S: wrong context for ISA intrinsic ", symbol_to_string(op)))
    } else if isa_oracle.is_none() {
        cons(
            None,
            concat("Alien-S: privileged ISA intrinsic ", symbol_to_string(op), " requires --isa-oracle <x86-64|aarch64>")
        )
    } else if al_truthy(&(nth(4, info))) {
        cons(
            None,
            concat("Alien-S: ISA intrinsic ", symbol_to_string(op), " is excluded in v1 --isa-oracle")
        )
    } else if (!(nth(0, info) == isa_oracle)) {
        cons(
            None,
            concat("Alien-S: ISA intrinsic ", symbol_to_string(op), " does not match --isa-oracle ", isa_oracle)
        )
    } else {
        cons(true, info)
    }
}

/// Validates a sysreg symbol operand for `a64-mrs` (`"r"`) or `a64-msr!` (`"w"`).
// local
fn xal_as_check_sysreg(sym_arg: Val, dir: String) -> XalRespair {
    if (!(symbolp(sym_arg) && (!sym_arg.is_none()))) {
        cons(None, "Alien-S: a64-mrs/a64-msr! expects a system register symbol")
    } else {
        let nm = symbol_to_string(sym_arg);
        let info = xal_as_sysreg_info(nm);
        if info.is_none() {
            cons(None, concat("Alien-S: disallowed or unknown AArch64 sysreg ", nm))
        } else if ((dir == "r") && (tail(info) == "wo")) {
            cons(None, concat("Alien-S: cannot read write-only AArch64 sysreg ", nm))
        } else if ((dir == "w") && (tail(info) == "ro")) {
            cons(None, concat("Alien-S: cannot write read-only AArch64 sysreg ", nm))
        } else {
            cons(true, head(info))
        }
    }
}

/// Validates a list of `i64` expressions left-to-right, threading analysis state `st`.
// local
fn xal_as_check_i64_list(xs: Vec<Val>, env: HashMap<String, Symbol>, ctx: Vec<Val>, st: Vec<Val>) -> XalRespair {
    if xs.is_none() {
        cons(true, st)
    } else {
        xal_let_ok(
            (st1(xal_as_check_expr(head(xs), sym("i64"), env, ctx, st)))(),
            xal_as_check_i64_list(tail(xs), env, ctx, st1)
        )
    }
}

/// Validates a list of `bool` expressions left-to-right, threading analysis state `st`.
// local
fn xal_as_check_bool_list(xs: Vec<Val>, env: HashMap<String, Symbol>, ctx: Vec<Val>, st: Vec<Val>) -> XalRespair {
    if xs.is_none() {
        cons(true, st)
    } else {
        xal_let_ok(
            (st1(xal_as_check_expr(head(xs), sym("bool"), env, ctx, st)))(),
            xal_as_check_bool_list(tail(xs), env, ctx, st1)
        )
    }
}

/// Validates `(call-leaf callee arg...)` arguments, aliasing rules, ISR rules, and propagates slice kinds & io.
// local
fn xal_as_check_call_args(args: Vec<Val>, cparams: Vec<Vec<Val>>, cskinds: HashMap<String, i64>, env: HashMap<String, Symbol>, ctx: Vec<Val>, seen: HashMap<String, bool>, st: Vec<Val>) -> XalRespair {
    if (args.is_none() && cparams.is_none()) {
        cons(true, st)
    } else if (args.is_none() || cparams.is_none()) {
        cons(None, "Alien-S: call-leaf argument count mismatch")
    } else {
        let a = head(args);
        let cp = head(cparams);
        let pnm = al_at(cp, 0);
        let pk = al_at(cp, 1);
        if al_eq(pk, sym("i64")) {
            xal_let_ok(
                (st1(xal_as_check_expr(a, sym("i64"), env, ctx, st)))(),
                xal_as_check_call_args(tail(args), tail(cparams), cskinds, env, ctx, seen, st1)
            )
        } else {
            let is_mut = al_eq(pk, sym("slice-mut"));
            xal_let_ok(
                (snm(xal_as_check_slice_arg(a, env, is_mut)))(),
                if (seen.contains_key(snm) && (al_truthy(&(is_mut)) || al_truthy(&(seen.get(snm))))) {
                    cons(None, concat("Alien-S: call-leaf passes same slice twice with mutable access: ", snm))
                } else {
                    {
                        let ckind = al_map_get_or(cskinds, pnm, 0);
                        let seen1 = map_put(seen, snm, (if al_truthy(&(is_mut)) { is_mut } else { al_map_get_or(seen, snm, None) }));
                        xal_let_ok(
                            (st1(xal_as_mark_slice(st, snm, ckind)))(),
                            xal_as_check_call_args(tail(args), tail(cparams), cskinds, env, ctx, seen1, st1)
                        )
                    }
                }
            )
        }
    }
}

/// Validates a `(call-leaf callee arg...)` expression against already-analyzed callees in `ctx`.
// local
fn xal_as_check_call_leaf(x: Vec<Val>, env: HashMap<String, Symbol>, ctx: Vec<Val>, st: Vec<Val>) -> XalRespair {
    let standalone_p = al_at(ctx, 0);
    let analyzed = al_at(ctx, 4);
    let caller_isr = al_at(ctx, 5);
    if al_truthy(&(standalone_p)) {
        cons(None, "Alien-S: call-leaf is not allowed in --standalone-leaves mode")
    } else {
        xal_let_ok(
            (cnm(xal_as_valid_name(nth(1, x))))(),
            if (!analyzed.contains_key(cnm)) {
                cons(None, concat("Alien-S: unknown call-leaf callee ", cnm))
            } else {
                {
                    let cal = analyzed.get(cnm);
                    let cparams = al_at(cal, 1);
                    let cisr = al_at(cal, 2);
                    let cio = al_at(cal, 4);
                    let csk = al_at(cal, 5);
                    if (al_truthy(&(caller_isr)) && (!al_truthy(&(cisr)))) {
                        cons(None, concat("Alien-S: ISR leaf cannot call non-ISR leaf ", cnm))
                    } else {
                        xal_let_ok(
                            (st1(xal_as_check_call_args(tail(tail(x)), cparams, csk, env, ctx, HashMap::new(), st)))(),
                            cons(true, xal_as_mark_io(st1, cio, None))
                        )
                    }
                }
            }
        )
    }
}

/// Validates a Typed Alien-S slice read, field-get, atomic read/rmw, or MMIO load expression.
// local
fn xal_as_check_mem_expr(x: Vec<Val>, op: Symbol, n: i64, env: HashMap<String, Symbol>, ctx: Vec<Val>, st: Vec<Val>) -> XalRespair {
    let smap = al_at(ctx, 1);
    let mmio_model = al_at(ctx, 2);
    let isa_oracle = al_at(ctx, 3);
    let model_unchk = al_at(ctx, 6);
    if (al_eq(op, sym("len")) && (n == 2)) {
        xal_let_ok((_snm(xal_as_check_slice_arg(nth(1, x), env, None)))(), cons(true, st))
    } else if (al_eq(op, sym("at-unchecked")) && (n == 3)) {
        if (!al_truthy(&(model_unchk))) {
            cons(None, "Alien-S: at-unchecked fails closed without --model-unchecked-as-checked")
        } else {
            xal_let_ok(
                (snm(xal_as_check_slice_arg(nth(1, x), env, None)))(
                    st1(xal_as_check_expr(nth(2, x), sym("i64"), env, ctx, st)),
                    st2(xal_as_mark_slice(st1, snm, 1))
                ),
                cons(true, xal_as_mark_unchk(st2))
            )
        }
    } else if ((al_eq(op, sym("at")) ||
            al_eq(op, sym("load-u16")) ||
            al_eq(op, sym("load-u32")) ||
            al_eq(op, sym("load-u64")) ||
            al_eq(op, sym("atomic-load-acq-u64"))) &&
        (n == 3)) {
        xal_let_ok(
            (snm(xal_as_check_slice_arg(nth(1, x), env, None)))(st1(xal_as_check_expr(nth(2, x), sym("i64"), env, ctx, st))),
            xal_as_mark_slice(st1, snm, 1)
        )
    } else if (al_eq(op, sym("atomic-xadd-u64!")) && (n == 4)) {
        xal_let_ok(
            (snm(xal_as_check_slice_arg(nth(1, x), env, true)))(st1(xal_as_check_i64_list(vec![nth(2, x), nth(3, x)], env, ctx, st))),
            xal_as_mark_slice(st1, snm, 1)
        )
    } else if (al_eq(op, sym("atomic-cas-u64!")) && (n == 5)) {
        xal_let_ok(
            (snm(xal_as_check_slice_arg(nth(1, x), env, true)))(st1(xal_as_check_i64_list(vec![nth(2, x), nth(3, x), nth(4, x)], env, ctx, st))),
            xal_as_mark_slice(st1, snm, 1)
        )
    } else if ((al_eq(op, sym("mmio-load-u8")) ||
            al_eq(op, sym("mmio-load-u16")) ||
            al_eq(op, sym("mmio-load-u32")) ||
            al_eq(op, sym("mmio-load-u64"))) &&
        (n == 3)) {
        xal_let_ok(
            (snm(xal_as_check_slice_arg(nth(1, x), env, None)))(
                st1(xal_as_check_expr(nth(2, x), sym("i64"), env, ctx, st)),
                st2(xal_as_mark_slice(st1, snm, 2))
            ),
            cons(true, xal_as_mark_io(st2, xal_as_io_active_p(op, mmio_model, isa_oracle), None))
        )
    } else if (al_eq(op, sym("field-get")) && (n == 5)) {
        if al_truthy(&(al_at(ctx, 0))) {
            cons(None, "Alien-S: field-get is not allowed in --standalone-leaves mode")
        } else {
            xal_let_ok(
                (snm(xal_as_valid_name(nth(1, x))))(
                    fnm(xal_as_valid_name(nth(2, x))),
                    slnm(xal_as_check_slice_arg(nth(3, x), env, None))
                ),
                (if (!smap.contains_key(snm)) { cons(None, concat("Alien-S: unknown struct-layout ", snm)) } else { (if (!((al_at(smap.get(snm), 5)).contains_key(fnm))) { cons(None, concat("Alien-S: unknown field ", fnm, " in ", snm)) } else { xal_let_ok(
                    (st1(xal_as_check_expr(nth(4, x), sym("i64"), env, ctx, st)))(),
                    xal_as_mark_slice(st1, slnm, 1)
                ) }) })
            )
        }
    } else {
        cons(None, concat("Alien-S: unsupported memory expression ", symbol_to_string(op)))
    }
}

/// Validates an expression against expected type `want` (`'i64` or `'bool`) and threads slice/io analysis state.
// local
fn xal_as_check_expr(x: Val, want: Symbol, env: HashMap<String, Symbol>, ctx: Vec<Val>, st: Vec<Val>) -> XalRespair {
    if f64p(x) {
        cons(None, "Alien-S: f64 literals are not supported")
    } else if numberp(x) {
        if (!(al_eq(want, sym("i64")))) {
            cons(None, "Alien-S: expected bool expression, got integer literal")
        } else if ((x < -9223372036854775808) || (x > 9223372036854775807)) {
            cons(None, "Alien-S: i64 literal out of range")
        } else {
            cons(true, st)
        }
    } else if symbolp(x) {
        xal_let_ok(
            (b(xal_as_env_get(x, env)))(),
            (if (!(al_eq(tail(b), sym("i64")))) { cons(None, "Alien-S: a slice is not a scalar; use len or at") } else { (if (!(al_eq(want, sym("i64")))) { cons(None, "Alien-S: expected bool expression, got i64") } else { cons(true, st) }) })
        )
    } else if (!(pairp(x) && al_truthy(&(xal_proper_list_p(x))) && symbolp(head(x)))) {
        cons(None, "Alien-S: invalid expression form")
    } else {
        xal_as_check_expr_form(x, head(x), xal_proper_list_len(x), want, env, ctx, st)
    }
}

/// Dispatches compound expression validation by operator head.
// local
fn xal_as_check_expr_form(x: Vec<Val>, op: Symbol, n: i64, want: Symbol, env: HashMap<String, Symbol>, ctx: Vec<Val>, st: Vec<Val>) -> XalRespair {
    if (al_eq(op, sym("and")) || al_eq(op, sym("or"))) {
        if ((!(al_eq(want, sym("bool")))) || (n < 2)) {
            cons(None, "Alien-S: and/or require bool context and >= 1 operand")
        } else {
            xal_as_check_bool_list(tail(x), env, ctx, st)
        }
    } else if al_eq(op, sym("not")) {
        if ((!(al_eq(want, sym("bool")))) || (!(n == 2))) {
            cons(None, "Alien-S: not requires bool context and 1 operand")
        } else {
            xal_as_check_expr(nth(1, x), sym("bool"), env, ctx, st)
        }
    } else if (al_eq(op, sym("=")) ||
        al_eq(op, sym("!=")) ||
        al_eq(op, sym("<")) ||
        al_eq(op, sym("<=")) ||
        al_eq(op, sym(">")) ||
        al_eq(op, sym(">=")) ||
        al_eq(op, sym("u<")) ||
        al_eq(op, sym("u<=")) ||
        al_eq(op, sym("u>")) ||
        al_eq(op, sym("u>="))) {
        if ((!(al_eq(want, sym("bool")))) || (!(n == 3))) {
            cons(
                None,
                concat("Alien-S: comparison ", symbol_to_string(op), " requires bool context and 2 operands")
            )
        } else {
            xal_as_check_i64_list(vec![nth(1, x), nth(2, x)], env, ctx, st)
        }
    } else if (!(al_eq(want, sym("i64")))) {
        cons(None, concat("Alien-S: expected bool expression, got i64 form ", symbol_to_string(op)))
    } else if (al_eq(op, sym("+")) ||
        al_eq(op, sym("-")) ||
        al_eq(op, sym("*")) ||
        al_eq(op, sym("umulh")) ||
        al_eq(op, sym("mulh")) ||
        al_eq(op, sym("bit-and")) ||
        al_eq(op, sym("bit-or")) ||
        al_eq(op, sym("bit-xor")) ||
        al_eq(op, sym("shl")) ||
        al_eq(op, sym("shr")) ||
        al_eq(op, sym("sar"))) {
        if (!(n == 3)) {
            cons(None, concat("Alien-S: binary op ", symbol_to_string(op), " requires 2 operands"))
        } else {
            xal_as_check_i64_list(vec![nth(1, x), nth(2, x)], env, ctx, st)
        }
    } else if (al_eq(op, sym("ctz")) ||
        al_eq(op, sym("clz")) ||
        al_eq(op, sym("popcnt")) ||
        al_eq(op, sym("popcnt-swar")) ||
        al_eq(op, sym("bswap64")) ||
        al_eq(op, sym("neg")) ||
        al_eq(op, sym("bit-not"))) {
        if (!(n == 2)) {
            cons(None, concat("Alien-S: unary op ", symbol_to_string(op), " requires 1 operand"))
        } else if (al_eq(op, sym("popcnt")) && al_truthy(&(al_at(ctx, 5)))) {
            cons(None, "Alien-S: popcnt is not ISR-safe; use popcnt-swar in (attrs isr) leaves")
        } else {
            xal_as_check_expr(nth(1, x), sym("i64"), env, ctx, st)
        }
    } else if al_eq(op, sym("if")) {
        if (!(n == 4)) {
            cons(None, "Alien-S: expression if requires (if cond then else)")
        } else {
            xal_let_ok(
                (st1(xal_as_check_expr(nth(1, x), sym("bool"), env, ctx, st)))(st2(xal_as_check_expr(nth(2, x), sym("i64"), env, ctx, st1))),
                xal_as_check_expr(nth(3, x), sym("i64"), env, ctx, st2)
            )
        }
    } else if (al_eq(op, sym("sizeof")) && (n == 2)) {
        if al_truthy(&(al_at(ctx, 0))) {
            cons(None, "Alien-S: sizeof is not allowed in --standalone-leaves mode")
        } else {
            xal_let_ok(
                (snm(xal_as_valid_name(nth(1, x))))(),
                if (al_at(ctx, 1)).contains_key(snm) {
                    cons(true, st)
                } else {
                    cons(None, concat("Alien-S: unknown struct-layout ", snm))
                }
            )
        }
    } else if (al_eq(op, sym("offsetof")) && (n == 3)) {
        if al_truthy(&(al_at(ctx, 0))) {
            cons(None, "Alien-S: offsetof is not allowed in --standalone-leaves mode")
        } else {
            xal_let_ok(
                (snm(xal_as_valid_name(nth(1, x))))(fnm(xal_as_valid_name(nth(2, x)))),
                (if (!((al_at(ctx, 1)).contains_key(snm))) { cons(None, concat("Alien-S: unknown struct-layout ", snm)) } else { (if (!((al_at((al_at(ctx, 1)).get(snm), 5)).contains_key(fnm))) { cons(None, concat("Alien-S: unknown field ", fnm, " in ", snm)) } else { cons(true, st) }) })
            )
        }
    } else if (al_eq(op, sym("call-leaf")) && (n >= 2)) {
        xal_as_check_call_leaf(x, env, ctx, st)
    } else if (!xal_as_isa_info(op).is_none()) {
        xal_as_check_isa_expr(x, op, n, env, ctx, st)
    } else {
        xal_as_check_mem_expr(x, op, n, env, ctx, st)
    }
}

/// Validates a single-value ISA intrinsic expression (`a64-mrs`, `x64-in*`, `x64-rdmsr`, `x64-rdtsc`).
// local
fn xal_as_check_isa_expr(x: Vec<Val>, op: Symbol, n: i64, env: HashMap<String, Symbol>, ctx: Vec<Val>, st: Vec<Val>) -> XalRespair {
    xal_let_ok(
        (info(xal_as_check_isa_op(op, sym("expr"), al_at(ctx, 3))))(),
        {
            let nargs = nth(2, info);
            if (!(al_wrap((n - 1)) == nargs)) {
                cons(None, concat("Alien-S: wrong operand count for ", symbol_to_string(op)))
            } else if al_eq(op, sym("a64-mrs")) {
                xal_let_ok((_sr(xal_as_check_sysreg(nth(1, x), "r")))(), cons(true, xal_as_mark_io(st, true, true)))
            } else {
                xal_let_ok(
                    (st1(xal_as_check_i64_list(tail(x), env, ctx, st)))(),
                    cons(true, xal_as_mark_io(st1, true, true))
                )
            }
        }
    )
}

/// Validates parallel `let` bindings in `outer-env` (rejecting duplicates) and returns `(cons body-env st)`.
// local
fn xal_as_check_let_binds(bs: Vec<Val>, outer: HashMap<String, Symbol>, benv: HashMap<String, Symbol>, seen: HashMap<String, bool>, ctx: Vec<Val>, st: Vec<Val>) -> XalRespair {
    if bs.is_none() {
        cons(true, cons(benv, st))
    } else {
        let b = head(bs);
        if (!(pairp(b) &&
            al_truthy(&(xal_proper_list_p(b))) &&
            (xal_proper_list_len(b) == 3) &&
            al_eq(nth(1, b), sym("i64")))) {
            cons(None, "Alien-S: expected (name i64 initializer)")
        } else {
            xal_let_ok(
                nm(xal_as_valid_name(head(b)))(),
                if seen.contains_key(nm) {
                    cons(None, concat("Alien-S: duplicate let binding ", nm))
                } else {
                    xal_let_ok(
                        (st1(xal_as_check_expr(nth(2, b), sym("i64"), outer, ctx, st)))(),
                        xal_as_check_let_binds(tail(bs), outer, map_put(benv, nm, sym("i64")), map_put(seen, nm, true), ctx, st1)
                    )
                }
            )
        }
    }
}

/// Validates sequential `let*` bindings and returns `(cons body-env st)`.
// local
fn xal_as_check_letstar_binds(bs: Vec<Val>, env: HashMap<String, Symbol>, ctx: Vec<Val>, st: Vec<Val>) -> XalRespair {
    if bs.is_none() {
        cons(true, cons(env, st))
    } else {
        let b = head(bs);
        if (!(pairp(b) &&
            al_truthy(&(xal_proper_list_p(b))) &&
            (xal_proper_list_len(b) == 3) &&
            al_eq(nth(1, b), sym("i64")))) {
            cons(None, "Alien-S: expected (name i64 initializer)")
        } else {
            xal_let_ok(
                nm(xal_as_valid_name(head(b)))(st1(xal_as_check_expr(nth(2, b), sym("i64"), env, ctx, st))),
                xal_as_check_letstar_binds(tail(bs), map_put(env, nm, sym("i64")), ctx, st1)
            )
        }
    }
}

/// Validates `(let-mv ((nm i64) ...) <mv-isa> body...)` bindings and multi-value ISA form.
// local
fn xal_as_check_mv_binds(bs: Vec<Val>, env: HashMap<String, Symbol>, seen: HashMap<String, bool>) -> XalRespair {
    if bs.is_none() {
        cons(true, env)
    } else {
        let b = head(bs);
        if (!(pairp(b) &&
            al_truthy(&(xal_proper_list_p(b))) &&
            (xal_proper_list_len(b) == 2) &&
            al_eq(nth(1, b), sym("i64")))) {
            cons(None, "Alien-S: let-mv binding must be (name i64)")
        } else {
            xal_let_ok(
                nm(xal_as_valid_name(head(b)))(),
                if seen.contains_key(nm) {
                    cons(None, concat("Alien-S: duplicate let-mv binding ", nm))
                } else {
                    xal_as_check_mv_binds(tail(bs), map_put(env, nm, sym("i64")), map_put(seen, nm, true))
                }
            )
        }
    }
}

/// Validates a void ISA statement (`a64-msr!`, `x64-out*!`, `x64-wrmsr!`, barriers, cache ops).
// local
fn xal_as_check_isa_stmt(x: Vec<Val>, op: Symbol, n: i64, env: HashMap<String, Symbol>, ctx: Vec<Val>, st: Vec<Val>) -> XalRespair {
    xal_let_ok(
        (info(xal_as_check_isa_op(op, sym("stmt"), al_at(ctx, 3))))(),
        {
            let nargs = nth(2, info);
            if (!(al_wrap((n - 1)) == nargs)) {
                cons(None, concat("Alien-S: wrong operand count for ", symbol_to_string(op)))
            } else if al_eq(op, sym("a64-msr!")) {
                xal_let_ok(
                    (_sr(xal_as_check_sysreg(nth(1, x), "w")))(st1(xal_as_check_expr(nth(2, x), sym("i64"), env, ctx, st))),
                    cons(true, cons(None, xal_as_mark_io(st1, true, true)))
                )
            } else {
                xal_let_ok(
                    (st1(xal_as_check_i64_list(tail(x), env, ctx, st)))(),
                    cons(true, cons(None, xal_as_mark_io(st1, true, true)))
                )
            }
        }
    )
}

/// Validates a statement list, returning `(cons always-returns-p st)`.
// local
fn xal_as_check_stmts(xs: Vec<Val>, env: HashMap<String, Symbol>, ctx: Vec<Val>, in_loop: bool, ret_p: bool, st: Vec<Val>) -> XalRespair {
    if xs.is_none() {
        cons(true, cons(ret_p, st))
    } else {
        xal_let_ok(
            (r(xal_as_check_stmt(head(xs), env, ctx, in_loop, st)))(),
            xal_as_check_stmts(tail(xs), env, ctx, in_loop, (if al_truthy(&(ret_p)) { ret_p } else { head(r) }), tail(r))
        )
    }
}

/// Validates a memory-write, atomic, or fence statement, returning `(cons nil st)`.
// local
fn xal_as_check_mem_stmt(x: Vec<Val>, op: Symbol, n: i64, env: HashMap<String, Symbol>, ctx: Vec<Val>, st: Vec<Val>) -> XalRespair {
    let smap = al_at(ctx, 1);
    let mmio_model = al_at(ctx, 2);
    let isa_oracle = al_at(ctx, 3);
    if ((al_eq(op, sym("put!")) ||
            al_eq(op, sym("put-u16!")) ||
            al_eq(op, sym("put-u32!")) ||
            al_eq(op, sym("put-u64!")) ||
            al_eq(op, sym("atomic-store-rel-u64!")) ||
            al_eq(op, sym("atomic-xadd-u64!"))) &&
        (n == 4)) {
        xal_let_ok(
            (snm(xal_as_check_slice_arg(nth(1, x), env, true)))(
                st1(xal_as_check_i64_list(vec![nth(2, x), nth(3, x)], env, ctx, st)),
                st2(xal_as_mark_slice(st1, snm, 1))
            ),
            cons(true, cons(None, st2))
        )
    } else if (al_eq(op, sym("atomic-cas-u64!")) && (n == 5)) {
        xal_let_ok(
            (snm(xal_as_check_slice_arg(nth(1, x), env, true)))(
                st1(xal_as_check_i64_list(vec![nth(2, x), nth(3, x), nth(4, x)], env, ctx, st)),
                st2(xal_as_mark_slice(st1, snm, 1))
            ),
            cons(true, cons(None, st2))
        )
    } else if ((al_eq(op, sym("mmio-put-u8!")) ||
            al_eq(op, sym("mmio-put-u16!")) ||
            al_eq(op, sym("mmio-put-u32!")) ||
            al_eq(op, sym("mmio-put-u64!"))) &&
        (n == 4)) {
        xal_let_ok(
            (snm(xal_as_check_slice_arg(nth(1, x), env, true)))(
                st1(xal_as_check_i64_list(vec![nth(2, x), nth(3, x)], env, ctx, st)),
                st2(xal_as_mark_slice(st1, snm, 2))
            ),
            cons(true, cons(None, xal_as_mark_io(st2, xal_as_io_active_p(op, mmio_model, isa_oracle), None)))
        )
    } else if ((al_eq(op, sym("fence-acq")) || al_eq(op, sym("fence-rel")) || al_eq(op, sym("fence-seq"))) &&
        (n == 1)) {
        cons(true, cons(None, xal_as_mark_io(st, xal_as_io_active_p(op, mmio_model, isa_oracle), None)))
    } else if (al_eq(op, sym("field-put!")) && (n == 6)) {
        if al_truthy(&(al_at(ctx, 0))) {
            cons(None, "Alien-S: field-put! is not allowed in --standalone-leaves mode")
        } else {
            xal_let_ok(
                (snm(xal_as_valid_name(nth(1, x))))(
                    fnm(xal_as_valid_name(nth(2, x))),
                    slnm(xal_as_check_slice_arg(nth(3, x), env, true))
                ),
                (if (!smap.contains_key(snm)) { cons(None, concat("Alien-S: unknown struct-layout ", snm)) } else { (if (!((al_at(smap.get(snm), 5)).contains_key(fnm))) { cons(None, concat("Alien-S: unknown field ", fnm, " in ", snm)) } else { xal_let_ok(
                    (st1(xal_as_check_i64_list(vec![nth(4, x), nth(5, x)], env, ctx, st)))(st2(xal_as_mark_slice(st1, slnm, 1))),
                    cons(true, cons(None, st2))
                ) }) })
            )
        }
    } else {
        cons(None, concat("Alien-S: unsupported statement ", symbol_to_string(op)))
    }
}

/// Validates one Typed Alien-S statement, returning `(cons always-returns-p st)`.
// local
fn xal_as_check_stmt(x: Val, env: HashMap<String, Symbol>, ctx: Vec<Val>, in_loop: bool, st: Vec<Val>) -> XalRespair {
    if (!(pairp(x) && al_truthy(&(xal_proper_list_p(x))) && symbolp(head(x)))) {
        cons(None, "Alien-S: expected a statement")
    } else {
        let op = head(x);
        let n = xal_proper_list_len(x);
        if (al_eq(op, sym("return")) && (n == 2)) {
            xal_let_ok(
                (st1(xal_as_check_expr(nth(1, x), sym("i64"), env, ctx, st)))(),
                cons(true, cons(true, st1))
            )
        } else if (al_eq(op, sym("set!")) && (n == 3)) {
            xal_let_ok(
                (b(xal_as_env_get(nth(1, x), env)))(),
                if (!(al_eq(tail(b), sym("i64")))) {
                    cons(None, "Alien-S: slice parameters cannot be assigned")
                } else {
                    xal_let_ok(
                        (st1(xal_as_check_expr(nth(2, x), sym("i64"), env, ctx, st)))(),
                        cons(true, cons(None, st1))
                    )
                }
            )
        } else if (al_eq(op, sym("break")) && (n == 1)) {
            if al_truthy(&(in_loop)) {
                cons(true, cons(None, st))
            } else {
                cons(None, "Alien-S: break outside while")
            }
        } else if (al_eq(op, sym("let")) && (n >= 3) && al_truthy(&(xal_proper_list_p(nth(1, x))))) {
            xal_let_ok(
                (br(xal_as_check_let_binds(nth(1, x), env, env, HashMap::new(), ctx, st)))(),
                xal_as_check_stmts(tail(tail(x)), head(br), ctx, in_loop, None, tail(br))
            )
        } else if (al_eq(op, sym("let*")) && (n >= 3) && al_truthy(&(xal_proper_list_p(nth(1, x))))) {
            xal_let_ok(
                (br(xal_as_check_letstar_binds(nth(1, x), env, ctx, st)))(),
                xal_as_check_stmts(tail(tail(x)), head(br), ctx, in_loop, None, tail(br))
            )
        } else if (al_eq(op, sym("let-mv")) && (n >= 4) && al_truthy(&(xal_proper_list_p(nth(1, x))))) {
            let mve = nth(2, x);
            if (!(pairp(mve) && al_truthy(&(xal_proper_list_p(mve))) && symbolp(head(mve)))) {
                cons(None, "Alien-S: let-mv expects a multi-value ISA intrinsic")
            } else {
                xal_let_ok(
                    (info(xal_as_check_isa_op(head(mve), sym("mv"), al_at(ctx, 3))))(),
                    (if (!(al_wrap((xal_proper_list_len(mve) - 1)) == nth(2, info))) { cons(None, concat("Alien-S: wrong operand count for ", symbol_to_string(head(mve)))) } else { (if (!(xal_proper_list_len(nth(1, x)) == nth(3, info))) { cons(None, concat("Alien-S: wrong let-mv binding count for ", symbol_to_string(head(mve)))) } else { xal_let_ok(
                        (st1(xal_as_check_i64_list(tail(mve), env, ctx, st)))(benv(xal_as_check_mv_binds(nth(1, x), env, HashMap::new()))),
                        xal_as_check_stmts(tail(tail(tail(x))), benv, ctx, in_loop, None, xal_as_mark_io(st1, true, true))
                    ) }) })
                )
            }
        } else if (al_eq(op, sym("if")) && ((n == 3) || (n == 4))) {
            xal_let_ok(
                (st1(xal_as_check_expr(nth(1, x), sym("bool"), env, ctx, st)))(rt(xal_as_check_stmt(nth(2, x), env, ctx, in_loop, st1))),
                if (n == 4) {
                    xal_let_ok(
                        (re(xal_as_check_stmt(nth(3, x), env, ctx, in_loop, tail(rt))))(),
                        cons(true, cons((if al_truthy(&(head(rt))) { head(re) } else { None }), tail(re)))
                    )
                } else {
                    cons(true, cons(None, tail(rt)))
                }
            )
        } else if (al_eq(op, sym("while")) && (n >= 3)) {
            xal_let_ok(
                (st1(xal_as_check_expr(nth(1, x), sym("bool"), env, ctx, st)))(rb(xal_as_check_stmts(tail(tail(x)), env, ctx, true, None, st1))),
                cons(true, cons(None, tail(rb)))
            )
        } else if al_eq(op, sym("progn")) {
            xal_as_check_stmts(tail(x), env, ctx, in_loop, None, st)
        } else if (!xal_as_isa_info(op).is_none()) {
            xal_as_check_isa_stmt(x, op, n, env, ctx, st)
        } else {
            xal_as_check_mem_stmt(x, op, n, env, ctx, st)
        }
    }
}

/// Seeds the initial lexical env map from a leaf's parameter vector list.
// local
fn xal_as_seed_env(params: Vec<Vec<Val>>, env: HashMap<String, Symbol>) -> HashMap<String, Symbol> {
    if params.is_none() {
        env
    } else {
        xal_as_seed_env(tail(params), map_put(env, al_at(head(params), 0), al_at(head(params), 1)))
    }
}

/// Computes the ordered MutState slot list `M(f)` for a leaf given its slice partition and `uses-io` flag.
// local
fn xal_as_build_mut_slots(params: Vec<Vec<Val>>, skinds: HashMap<String, i64>, mmio_model: String, uses_io: bool, acc: Vec<(String, Symbol)>) -> Vec<(String, Symbol)> {
    if params.is_none() {
        reverse((if al_truthy(&(uses_io)) { cons(cons("io", sym("io")), acc) } else { acc }))
    } else {
        let p = head(params);
        let pnm = al_at(p, 0);
        let pk = al_at(p, 1);
        let sk = al_map_get_or(skinds, pnm, 0);
        let in_mut = (al_eq(pk, sym("slice-mut")) && ((sk == 1) || ((sk == 2) && (mmio_model == "ram"))));
        xal_as_build_mut_slots(tail(params), skinds, mmio_model, uses_io, (if al_truthy(&(in_mut)) { cons(cons(pnm, sym("slice")), acc) } else { acc }))
    }
}

/// Analyzes all leaves in topological order (callees first), enforcing fallthrough and RAM-vs-MMIO partition.
// local
fn xal_as_analyze_leaves(order: Vec<String>, lmap: HashMap<String, Vec<Val>>, smap: HashMap<String, Vec<Val>>, cfg: HashMap<String, Val>, analyzed: HashMap<String, Vec<Val>>, acc: Vec<Vec<Val>>, any_unchk: bool) -> XalRespair {
    if order.is_none() {
        cons(true, vec![reverse(acc), analyzed, any_unchk])
    } else {
        let nm = head(order);
        let raw = lmap.get(nm);
        let params = al_at(raw, 1);
        let isr_p = al_at(raw, 2);
        let body = al_at(raw, 3);
        let env0 = xal_as_seed_env(params, HashMap::new());
        let standalone_p = al_map_get_or(cfg, "standalone-leaves", None);
        let mmio_model = al_map_get_or(cfg, "mmio-model", "trace");
        let isa_oracle = al_map_get_or(cfg, "isa-oracle", None);
        let model_unchk = al_map_get_or(cfg, "model-unchecked", None);
        let ctx = vec![standalone_p, smap, mmio_model, isa_oracle, analyzed, isr_p, model_unchk];
        let st0 = vec![HashMap::new(), None, None, None];
        xal_let_ok(
            (res(xal_as_check_stmts(body, env0, ctx, None, None, st0)))(),
            if (!al_truthy(&(head(res)))) {
                cons(None, concat("Alien-S: missing return in non-void leaf ", nm))
            } else {
                {
                    let stf = tail(res);
                    let skinds = al_at(stf, 0);
                    let uses_io = al_at(stf, 1);
                    let priv_p = al_at(stf, 2);
                    let unchk_p = al_at(stf, 3);
                    let mslots = xal_as_build_mut_slots(params, skinds, mmio_model, uses_io, None);
                    let lrec = vec![nm, params, isr_p, body, uses_io, skinds, mslots, priv_p, unchk_p];
                    xal_as_analyze_leaves(tail(order), lmap, smap, cfg, map_put(analyzed, nm, lrec), cons(lrec, acc), (if al_truthy(&(any_unchk)) { any_unchk } else { unchk_p }))
                }
            }
        )
    }
}

/// Extracts ordered leaf names from the scanned raw leaf list.
// local
fn xal_as_raw_leaf_names(llist: Vec<Vec<Val>>, acc: Vec<String>) -> Vec<String> {
    if llist.is_none() {
        reverse(acc)
    } else {
        xal_as_raw_leaf_names(tail(llist), cons(al_at(head(llist), 0), acc))
    }
}

/// Collects analyzed leaf records in exact `order` from `analyzed` map and reports whether any kept leaf uses `at-unchecked`.
// local
fn xal_as_select_leaves(order: Vec<String>, analyzed: HashMap<String, Vec<Val>>, acc: Vec<Vec<Val>>, kmap: HashMap<String, Vec<Val>>, any_u: bool) -> Vec<Val> {
    if order.is_none() {
        vec![reverse(acc), kmap, any_u]
    } else {
        let nm = head(order);
        let lrec = analyzed.get(nm);
        xal_as_select_leaves(tail(order), analyzed, cons(lrec, acc), map_put(kmap, nm, lrec), (if al_truthy(&(any_u)) { any_u } else { al_at(lrec, 8) }))
    }
}

/// Parses, validates ALL module leaves first, then shakes (`--roots`) and returns the analyzed Typed Alien-S module.
pub fn xal_as_analyze_module(forms: Vec<Val>, cfg: HashMap<String, Val>) -> XalRespair {
    if al_truthy(&(xal_has_f64_p(forms))) {
        cons(None, "Alien-S: f64 literals are not supported")
    } else if al_truthy(&(xal_has_non_utf8_p(forms))) {
        cons(None, "Alien-S: non-UTF-8 strings or symbols are not supported")
    } else {
        let standalone_p = al_map_get_or(cfg, "standalone-leaves", None);
        let roots = al_map_get_or(cfg, "roots", None);
        xal_let_ok(
            (sc(xal_as_scan_forms(forms, standalone_p, None, HashMap::new(), None, HashMap::new(), HashMap::new())))(),
            {
                let slist = al_at(sc, 0);
                let smap = al_at(sc, 1);
                let llist = al_at(sc, 2);
                let lmap = al_at(sc, 3);
                let deps = xal_as_build_dep_maps(llist, HashMap::new(), HashMap::new());
                let edges = head(deps);
                let srefs = tail(deps);
                let all_names = xal_as_raw_leaf_names(llist, None);
                if all_names.is_none() {
                    cons(None, "Alien-S: module contains no leaf definitions")
                } else {
                    xal_let_ok(
                        (full_order(xal_as_topo_order(all_names, edges, lmap, HashMap::new(), None)))(full_ares(xal_as_analyze_leaves(full_order, lmap, smap, cfg, HashMap::new(), None, None))),
                        if roots.is_none() {
                            cons(true, vec![slist, smap, al_at(full_ares, 0), al_at(full_ares, 1), al_at(full_ares, 2)])
                        } else {
                            xal_let_ok(
                                (kept_order(xal_as_topo_order(roots, edges, lmap, HashMap::new(), None)))(),
                                {
                                    let kept_slist = xal_as_filter_structs(slist, xal_as_union_struct_refs(kept_order, srefs, HashMap::new()), None);
                                    let kept_smap = xal_as_structs_to_map(kept_slist, HashMap::new());
                                    let sel = xal_as_select_leaves(kept_order, al_at(full_ares, 1), None, HashMap::new(), None);
                                    cons(true, vec![kept_slist, kept_smap, al_at(sel, 0), al_at(sel, 1), al_at(sel, 2)])
                                }
                            )
                        }
                    )
                }
            }
        )
    }
}

/// Indexes a list of struct records into a name-to-record map.
// local
fn xal_as_structs_to_map(slist: Vec<Vec<Val>>, acc: HashMap<String, Vec<Val>>) -> HashMap<String, Vec<Val>> {
    if slist.is_none() {
        acc
    } else {
        xal_as_structs_to_map(tail(slist), map_put(acc, al_at(head(slist), 0), head(slist)))
    }
}

