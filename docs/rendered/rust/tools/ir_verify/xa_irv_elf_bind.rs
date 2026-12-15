// [Alien pure view (rust) | 26 fns, 0 structs | 3 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Read a small unsigned ELF field after its enclosing header has been bounds checked.
// local
fn xav_elf_le(s: String, off: i64, n: i64, i: i64, acc: i64) -> i64 {
    if (i == n) {
        acc
    } else {
        xav_elf_le(s, off, n, al_wrap((i + 1)), (acc | al_wrap((al_at(s, al_wrap((off + i))) << (al_wrap((8 * i)) & 63)))))
    }
}

/// Read an ELF64 address or size restricted to 32 bits, without truncating hostile high words.
// local
fn xav_elf_small64(s: String, off: i64) -> i64 {
    if (xav_elf_le(s, al_wrap((off + 4)), 4, 0, 0) == 0) {
        xav_elf_le(s, off, 4, 0, 0)
    } else {
        -1
    }
}

/// Check a canonical PT_LOAD at program header `ph` whose file part `filesz` is bounded by the actual file length and
/// whose memory image `memsz` (BSS included) is at least as large.
// local
fn xav_elf_load2_p(s: String, ph: i64, flags: i64, off: i64, filesz: i64, memsz: i64) -> bool {
    let addr = al_wrap((4194304 + off));
    (
        (off >= 0) &&
        (
            (filesz >= 0) &&
            (
                (memsz >= filesz) &&
                (
                    (off <= s.len()) &&
                    (
                        (filesz <= al_wrap((s.len() - off))) &&
                        (
                            (xav_elf_le(s, ph, 4, 0, 0) == 1) &&
                            (
                                (xav_elf_le(s, al_wrap((ph + 4)), 4, 0, 0) == flags) &&
                                (
                                    (xav_elf_small64(s, al_wrap((ph + 8))) == off) &&
                                    (
                                        (xav_elf_small64(s, al_wrap((ph + 16))) == addr) &&
                                        (
                                            (xav_elf_small64(s, al_wrap((ph + 24))) == addr) &&
                                            (
                                                (xav_elf_small64(s, al_wrap((ph + 32))) == filesz) &&
                                                (
                                                    (xav_elf_small64(s, al_wrap((ph + 40))) == memsz) &&
                                                    (xav_elf_small64(s, al_wrap((ph + 48))) == 4096)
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

/// Check a canonical fully file-backed PT_LOAD. Its end is bounded by the actual file length.
// local
fn xav_elf_load_p(s: String, ph: i64, flags: i64, off: i64, size: i64) -> bool {
    xav_elf_load2_p(s, ph, flags, off, size, size)
}

/// True for the ELF identity of the packed and linked x86-64 writers (magic, class, data, version, ET_EXEC, x86-64,
/// `e_phoff = 64`, header sizes, two program headers, no section headers); `e_entry` is checked by the callers.
// local
fn xav_elf_ident_p(s: String) -> bool {
    (
        (xav_elf_le(s, 0, 4, 0, 0) == 1179403647) &&
        (
            (xav_elf_le(s, 4, 4, 0, 0) == 65794) &&
            (
                (xav_elf_le(s, 16, 4, 0, 0) == 4063234) &&
                (
                    (xav_elf_le(s, 20, 4, 0, 0) == 1) &&
                    (
                        (xav_elf_small64(s, 32) == 64) &&
                        (
                            (xav_elf_small64(s, 40) == 0) &&
                            (
                                (xav_elf_le(s, 48, 4, 0, 0) == 0) &&
                                (
                                    (xav_elf_le(s, 52, 2, 0, 0) == 64) &&
                                    (
                                        (xav_elf_le(s, 54, 2, 0, 0) == 56) &&
                                        (
                                            (xav_elf_le(s, 56, 2, 0, 0) == 2) &&
                                            ((xav_elf_le(s, 58, 4, 0, 0) == 0) && (xav_elf_le(s, 62, 2, 0, 0) == 0))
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

/// Layout `#(text-end data-off data-filesz data-memsz entry)` of a production-linked x86-64 executable (Section 8.2 of
/// the W13 design: RX load from offset 0, RW load at the next page with BSS, `e_entry` inside the code interval and
/// zero padding between the loads), or a zero tuple for any other layout. Used by the W13-D `--image` binding.
pub fn xav_elf_image_layout(s: String) -> Vec<Val> {
    if (!((s.len() >= 192) && (s.len() <= 16777216) && al_truthy(&(xav_elf_ident_p(s))))) {
        vec![0, 0, 0, 0, 0]
    } else {
        let text_end = xav_elf_small64(s, 96);
        let data_off = (al_wrap((text_end + 4095)) & -4096);
        let data_filesz = al_wrap((s.len() - data_off));
        let data_memsz = xav_elf_small64(s, 160);
        let entry = xav_elf_small64(s, 24);
        if ((text_end > 192) &&
            (data_filesz >= 0) &&
            (entry >= al_wrap((4194304 + 192))) &&
            (entry < al_wrap((4194304 + text_end))) &&
            al_truthy(&(xav_elf_load2_p(s, 64, 5, 0, text_end, text_end))) &&
            al_truthy(&(xav_elf_load2_p(s, 120, 6, data_off, data_filesz, data_memsz))) &&
            al_truthy(&(xav_elf_zero_p(s, 8, 16))) &&
            al_truthy(&(xav_elf_zero_p(s, 176, 192))) &&
            al_truthy(&(xav_elf_zero_p(s, text_end, data_off)))) {
            vec![text_end, data_off, data_filesz, data_memsz, entry]
        } else {
            vec![0, 0, 0, 0, 0]
        }
    }
}

/// True when bytes `[i, end)` of `s` are all zero (the writer's padding between the two loads).
// local
fn xav_elf_zero_p(s: String, i: i64, end: i64) -> bool {
    if (i >= end) {
        true
    } else if (al_at(s, i) == 0) {
        xav_elf_zero_p(s, al_wrap((i + 1)), end)
    } else {
        None
    }
}

/// Find text end and table-data start by parsing PT_LOAD. A zero pair denotes an unsupported layout.
// local
fn xav_elf_packed_layout(s: String) -> (i64, i64) {
    if ((s.len() >= 4096) &&
        (s.len() <= 16777216) &&
        (xav_elf_le(s, 0, 4, 0, 0) == 1179403647) &&
        (xav_elf_le(s, 4, 4, 0, 0) == 65794) &&
        (xav_elf_le(s, 16, 4, 0, 0) == 4063234) &&
        (xav_elf_le(s, 20, 4, 0, 0) == 1) &&
        (xav_elf_small64(s, 24) == 4194496) &&
        (xav_elf_small64(s, 32) == 64) &&
        (xav_elf_small64(s, 40) == 0) &&
        (xav_elf_le(s, 48, 4, 0, 0) == 0) &&
        (xav_elf_le(s, 52, 2, 0, 0) == 64) &&
        (xav_elf_le(s, 54, 2, 0, 0) == 56) &&
        (xav_elf_le(s, 56, 2, 0, 0) == 2) &&
        (xav_elf_le(s, 58, 4, 0, 0) == 0) &&
        (xav_elf_le(s, 62, 2, 0, 0) == 0)) {
        let text_end = xav_elf_small64(s, 96);
        let data_off = (al_wrap((text_end + 4095)) & -4096);
        let data_size = al_wrap((s.len() - data_off));
        if ((text_end > 192) &&
            (data_size >= 0) &&
            ((data_size & 7) == 0) &&
            al_truthy(&(xav_elf_load_p(s, 64, 5, 0, text_end))) &&
            al_truthy(&(xav_elf_load_p(s, 120, 6, data_off, data_size)))) {
            cons(text_end, data_off)
        } else {
            cons(0, 0)
        }
    } else {
        cons(0, 0)
    }
}

/// Compare the exact mapped code and ordered table bytes, then reject changes in headers or padding too.
pub fn xav_elf_bind_bytes(elf: String, expected: String) -> String {
    let layout = xav_elf_packed_layout(elf);
    let want = xav_elf_packed_layout(expected);
    if (head(layout) == 0) {
        "unsupported ELF layout (expected closed packed x86-64 ELF)"
    } else if (!(layout == want)) {
        "ELF load ranges do not match re-encoded MIR"
    } else if (!((&elf[192..head(layout)] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == (&expected[192..head(want)] /* approximate: byte-string sub, panics off a UTF-8 boundary */))) {
        "ELF text differs from re-encoded MIR"
    } else if (!((&elf[tail(layout)..elf.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == (&expected[tail(want)..expected.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))) {
        "ELF jump-table data differs from the MIR manifest"
    } else if (!(elf == expected)) {
        "ELF headers or padding differ from the canonical encoding"
    } else {
        ""
    }
}

/// Restrict strings crossing the encoder subprocess boundary to printable ASCII (then escape quotes and backslashes).
// local
fn xav_elf_printable_p(s: String, i: i64) -> bool {
    if (i == s.len()) {
        true
    } else {
        let c = al_at(s, i);
        if (c >= 32) {
            (if (c <= 126) { xav_elf_printable_p(s, al_wrap((i + 1))) } else { None })
        } else {
            None
        }
    }
}

/// Check operands before serializing verified instructions back into the native reader.
// local
fn xav_elf_operands_p(xs: Vec<Val>) -> bool {
    if xs.is_none() {
        true
    } else {
        if al_truthy(&(al_or(
                integerp(head(xs)),
                || (if stringp(head(xs)) { xav_elf_printable_p(head(xs), 0) } else { None })
            ))) {
            xav_elf_operands_p(tail(xs))
        } else {
            None
        }
    }
}

/// Collect code in reverse order. The synthetic entry alias must never shadow a verified code label.
// local
fn xav_elf_text_rev(insts: Vec<Val>, acc: Vec<Val>) -> Val {
    if insts.is_none() {
        acc
    } else {
        let ins = head(insts);
        let op = head(ins);
        if (((op == 0) && (xav_i1(ins) == "_start")) ||
            ((op >= 46) && (op <= 50)) ||
            (!al_truthy(&(xav_elf_operands_p(tail(ins)))))) {
            None
        } else {
            xav_elf_text_rev(tail(insts), cons(ins, acc))
        }
    }
}

/// Emit absolute 64-bit relocations in manifest order, including duplicated targets if present.
// local
fn xav_elf_slots_rev(slots: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if slots.is_none() {
        acc
    } else {
        xav_elf_slots_rev(tail(slots), cons(vec![47, head(slots)], acc))
    }
}

/// Emit only the validated table manifests, never take raw data instructions from the dump.
// local
fn xav_elf_tables_rev(tables: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if tables.is_none() {
        acc
    } else {
        let jt = head(tables);
        xav_elf_tables_rev(tail(tables), xav_elf_slots_rev(tail(jt), cons(vec![0, head(jt)], acc)))
    }
}

/// Reject table names or targets that cannot round trip through the encoder's reader.
// local
fn xav_elf_table_names_p(tables: Vec<Val>) -> bool {
    if tables.is_none() {
        true
    } else {
        if al_truthy(&(xav_elf_operands_p(head(tables)))) {
            xav_elf_table_names_p(tail(tables))
        } else {
            None
        }
    }
}

/// Push a block's successors onto the reachability worklist, newest first.
// local
fn xav_elf_push_blks(xs: Vec<Val>, wl: Vec<Val>) -> Vec<Val> {
    if xs.is_none() {
        wl
    } else {
        xav_elf_push_blks(tail(xs), cons(head(xs), wl))
    }
}

/// Mark the blocks the entry reaches through the MIR verifier's own CFG (`cx` is
/// `(vec imap bmap nb l2b llist fn-name has-jtbl jtbl-map)`), so verified jump-table arms count as reached.
// local
fn xav_elf_reach(wl: Vec<Val>, cx: Vec<Val>, seen: XaiIntSet) -> XaiIntSet {
    if wl.is_none() {
        seen
    } else {
        let b = head(wl);
        if ((b < 0) || (b >= al_at(cx, 2)) || seen.contains_key(b)) {
            xav_elf_reach(tail(wl), cx, seen)
        } else {
            let (succs, _j, _e, _d) = xav_amir_block_succs(
    b,
    al_at(cx, 2),
    al_at(cx, 1),
    al_at(cx, 0),
    al_at(cx, 4),
    al_at(cx, 3),
    al_at(cx, 5),
    al_at(cx, 6),
    al_at(cx, 7)
);
            xav_elf_reach(xav_elf_push_blks(succs, tail(wl)), cx, map_put(seen, b, true))
        }
    }
}

/// Index of the first instruction of block `[s, e)` that emits bytes; a bare label emits none.
// local
fn xav_elf_blk_code(imap: XaiInstVec, s: i64, e: i64) -> i64 {
    if (s >= e) {
        -1
    } else if (head(al_at(imap, s)) == 0) {
        xav_elf_blk_code(imap, al_wrap((s + 1)), e)
    } else {
        s
    }
}

/// Report the first unreached block that emits bytes. The dataflow pass visits reachable blocks only, so such
/// bytes (an unguarded indirect jump, an absolute store, a thread-context write) would enter the bound image
/// with no check beyond opcode and label bounds.
// local
fn xav_elf_dead_err(b: i64, nb: i64, bmap: XaiBlkVec, imap: XaiInstVec, seen: XaiIntSet, fname: String) -> String {
    if (b >= nb) {
        ""
    } else if seen.contains_key(b) {
        xav_elf_dead_err(al_wrap((b + 1)), nb, bmap, imap, seen, fname)
    } else {
        let i = xav_elf_blk_code(imap, head(al_at(bmap, b)), tail(al_at(bmap, b)));
        if (i < 0) {
            xav_elf_dead_err(al_wrap((b + 1)), nb, bmap, imap, seen, fname)
        } else {
            concat(fname, "@", i.to_string(), ": unreachable instruction in the closed packed profile", " (no dataflow check verifies its bytes)")
        }
    }
}

/// Resolve a function's jump-table manifest to target blocks exactly as the dispatch verifier does.
pub fn xav_elf_jmap(jtbls: Val, l2b: XaiStrIntMap, fname: String) -> XaiJtblMap {
    let (ok, _err, jm, _cl) = xav_amir_build_jtbl_map(jtbls, l2b, fname, HashMap::new(), HashMap::new());
    if al_truthy(&(ok)) {
        jm
    } else {
        HashMap::new()
    }
}

/// Build one function's CFG and report its first unreachable instruction, or "" when every block is reached.
// local
fn xav_elf_fn_dead_err(fe: Val) -> String {
    let fname = (nth(0, fe)).to_string();
    let idx = xav_index_fn(nth(4, fe));
    let l2b = nth(4, idx);
    let has_j = (xav_list_len(fe) == 6);
    let jmap = (if al_truthy(&(has_j)) { xav_elf_jmap(nth(5, fe), l2b, fname) } else { HashMap::new() });
    let cx = vec![nth(1, idx), nth(2, idx), nth(3, idx), l2b, nth(5, idx), fname, has_j, jmap];
    xav_elf_dead_err(0, nth(3, idx), nth(2, idx), nth(1, idx), xav_elf_reach(vec![0], cx, HashMap::new()), fname)
}

/// Every emitted byte must belong to verified code, so one unreachable instruction rejects the whole image.
// local
fn xav_elf_dead_code_err(fns: Vec<Val>) -> String {
    if (!pairp(fns)) {
        ""
    } else {
        let e = xav_elf_fn_dead_err(head(fns));
        if (e == "") {
            xav_elf_dead_code_err(tail(fns))
        } else {
            e
        }
    }
}

/// Commit to the complete function list and every table; legacy entries lack a binding manifest.
// local
fn xav_elf_plan(fns: Vec<Val>, code_rev: Vec<Val>, data_rev: Vec<Val>) -> (bool, Vec<Val>, Vec<Val>) {
    if fns.is_none() {
        (true, reverse(code_rev), reverse(data_rev))
    } else {
        let fe = head(fns);
        let code = xav_elf_text_rev(nth(4, fe), code_rev);
        if (code.is_none() ||
            (!(xav_list_len(fe) == 6)) ||
            (!(al_truthy(&(xav_elf_table_names_p(nth(5, fe))))))) {
            (None, None, None)
        } else {
            xav_elf_plan(tail(fns), code, xav_elf_tables_rev(nth(5, fe), data_rev))
        }
    }
}

/// Invoke the same native encoder used by the exhaustive oracle check, without running the candidate ELF.
// !caps: (!fs !exec)
pub fn xav_elf_encode(comp: String, td: String, code: Vec<Val>, data: Vec<Val>, out: String) -> (bool, String) {
    let cp = xav_path_join(td, "elf-bind-code.aln");
    let dp = xav_path_join(td, "elf-bind-data.aln");
    write_file(cp, xav_fmt_ir_loop(code, None));
    write_file(dp, xav_fmt_ir_loop(data, None));
    xav_run_cmd(
        vec![
            comp,
            "--call",
            "xa-emit-elf-packed",
            "--aln-file-arg",
            cp,
            "--aln-file-arg",
            dp,
            "--args",
            "(0)",
            "--out-elf",
            out
        ],
        "re-encode MIR"
    )
}

/// Verify and re-encode the exact same parsed MIR, rejecting AIR-only dumps or unresolved external symbols.
// !caps: (!fs !exec)
pub fn xav_elf_bind_form(elf: String, form0: Val, comp: String, td: String) -> String {
    let ri = (if pairp(form0) { xav_mir_dump_root_info(head(form0)) } else { None });
    if (!(pairp(form0) &&
        pairp(ri) &&
        al_truthy(&(xav_mir_dump_len_ok_p(ri, form0))) &&
        (nth(0, ri) == "x64"))) {
        "ELF binding requires a nonempty x86-64 MIR dump"
    } else if (xav_list_len(form0) == 6) {
        "rt-air-v1 requires linked-image verification, not packed ELF binding"
    } else if (head(xav_elf_packed_layout(elf)) == 0) {
        "unsupported ELF layout (expected closed packed x86-64 ELF)"
    } else if (!(pairp(nth(4, form0)))) {
        "ELF binding requires a nonempty x86-64 MIR dump"
    } else if (!((xav_mir_dump_ev_err(nth(1, ri), nth(4, form0))).is_none())) {
        (xav_mir_dump_ev_err(nth(1, ri), nth(4, form0))).to_string()
    } else {
        let form = vec![
            sym("xa-air-mir-dump"),
            nth(1, form0),
            nth(2, form0),
            nth(3, form0),
            xav_mir_dump_strip_ev_fns(nth(4, form0))
        ];
        let (ok, msg, _af, _mf, _mi) = xav_verify_air_form_rt(form, xav_make_rt_tables_opts(true));
        let dead = (if al_truthy(&(ok)) { xav_elf_dead_code_err(nth(4, form)) } else { "" });
        if (!al_truthy(&(ok))) {
            msg
        } else if (!(dead == "")) {
            dead
        } else {
            let (planned, code, data) = xav_elf_plan(nth(4, form), vec![vec![0, "_start"]], None);
            if (!al_truthy(&(planned))) {
                "MIR is not in the closed packed ELF profile"
            } else {
                let out = xav_path_join(td, "elf-bind-expected");
                let (encoded, why) = xav_elf_encode(comp, td, code, data, out);
                if al_truthy(&(encoded)) {
                    xav_elf_bind_bytes(elf, read_file(out))
                } else {
                    why
                }
            }
        }
    }
}

/// Parse a single dump snapshot and bind it to a single candidate snapshot; I/O or reader errors reject.
// !caps: (!fs !exec !try)
pub fn xav_elf_bind_files(elf_path: String, mir_path: String, comp: String, td: String) -> String {
    let r = xa_try(
        (|| {
            let forms = parse_lisp(read_file(mir_path));
            if (pairp(forms) && tail(forms).is_none()) {
                xav_elf_bind_form(read_file(elf_path), head(forms), comp, td)
            } else {
                "expected exactly one MIR dump form"
            }
        })
    );
    if al_eq(al_at(r, 0), sym("ok")) {
        al_at(r, 1)
    } else {
        concat("ELF binding error: ", (al_at(r, 1)).to_string())
    }
}

