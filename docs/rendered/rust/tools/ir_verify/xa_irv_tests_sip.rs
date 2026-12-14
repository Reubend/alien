// [Alien pure view (rust) | 50 fns, 0 structs | 4 effectful]
// effects: sys-exec=3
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Two verified user functions with distinct tables, including a two-slot table with distinct local targets.
// local
fn xav_sip_test_dump() -> Vec<Val> {
    vec![
        sym("xa-air-mir-dump"),
        "binding-test",
        None,
        None,
        vec![
            vec![
                "xfn_sip_entry",
                0,
                0,
                true,
                vec![
                    vec![0, "xfn_sip_entry"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![9, "xfn_sip_leaf"],
                    vec![4, 1, 0],
                    vec![15, 10, "xjtbl_sip"],
                    vec![44, 11, 10, 1],
                    vec![60, 11],
                    vec![0, "xjta_sip"],
                    vec![4, 0, 7],
                    vec![7, 50],
                    vec![0, "xjtd_sip"],
                    vec![4, 0, 15],
                    vec![0, 50],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ],
                vec![vec!["xjtbl_sip", "xjta_sip", "xjtd_sip"]]
            ],
            vec![
                "xfn_sip_leaf",
                0,
                0,
                true,
                vec![
                    vec![0, "xfn_sip_leaf"],
                    vec![4, 1, 0],
                    vec![15, 10, "xjtbl_sip_leaf"],
                    vec![44, 11, 10, 1],
                    vec![60, 11],
                    vec![0, "xjta_sip_leaf"],
                    vec![4, 0, 7],
                    vec![21]
                ],
                vec![vec!["xjtbl_sip_leaf", "xjta_sip_leaf"]]
            ]
        ]
    ]
}

/// Change one byte without changing layout, to distinguish content failures from parse failures.
// local
fn xav_sip_test_flip(s: String, i: i64) -> String {
    concat((&s[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), bytes_byte((al_at(s, i) ^ 1)), (&s[al_wrap((i + 1))..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
}

/// Exercise exact binding even when all files still have valid PT_LOAD headers.
// local
// !caps: (!fs !exec)
fn xav_sip_test_binding(elf: String, dump: Val, comp: String, td: String) -> String {
    let text = xav_elf_bind_form(xav_sip_test_flip(elf, 192), dump, comp, td);
    let data = xav_elf_bind_form(xav_sip_test_flip(elf, al_wrap((elf.len() - 8))), dump, comp, td);
    let dead = xav_elf_bind_form(elf, xav_sip_test_dead_dump(), comp, td);
    let first_table = xav_elf_bind_form(xav_sip_test_flip(elf, al_wrap((elf.len() - 24))), dump, comp, td);
    if (!(text == "ELF text differs from re-encoded MIR")) {
        concat("text mutation: ", text)
    } else if (!(data == "ELF jump-table data differs from the MIR manifest")) {
        concat("second table mutation: ", data)
    } else if (!(first_table == "ELF jump-table data differs from the MIR manifest")) {
        concat("first table mutation: ", first_table)
    } else if (string_find(dead, "unreachable instruction", 0) < 0) {
        concat("unreachable gadget block: ", dead)
    } else if (xav_elf_bind_bytes(xav_sip_test_flip(elf, 128), elf) == "") {
        "accepted a modified PT_LOAD offset"
    } else if (xav_elf_bind_bytes(concat(elf, "extra"), elf) == "") {
        "accepted trailing file bytes"
    } else if (xav_elf_bind_bytes(xav_sip_test_flip(elf, 176), elf) == "") {
        "accepted modified padding"
    } else {
        xav_elf_bind_form(elf, dump, comp, td)
    }
}

/// The caller relies on the callee's checked return ABI. A local frame address must not reach its rax.
// local
fn xav_sip_test_return_dump() -> Vec<Val> {
    vec![
        sym("xa-air-mir-dump"),
        "return-test",
        None,
        None,
        vec![
            vec![
                "xfn_sip_caller",
                0,
                0,
                true,
                vec![
                    vec![0, "xfn_sip_caller"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![9, "xfn_sip_bad_result"],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ],
                None
            ],
            vec![
                "xfn_sip_bad_result",
                0,
                0,
                true,
                vec![
                    vec![0, "xfn_sip_bad_result"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![14, 0, 5, -8],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ],
                None
            ]
        ]
    ]
}

/// An unrestricted user argument cannot serve as the count of a staged runtime frame window.
// local
fn xav_sip_test_count_dump(bounded: bool) -> Vec<Val> {
    let body = append(
        vec![
            vec![0, "xfn_sip_count"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 1],
            vec![12, 4, 8],
            vec![142, 5, -16, 7]
        ],
        (if al_truthy(&(bounded)) { vec![vec![31, 7, 1]] } else { None }),
        vec![vec![14, 6, 5, -16], vec![9, "rt_b_vec"], vec![1, 4, 5], vec![19, 5], vec![21]]
    );
    vec![
        sym("xa-air-mir-dump"),
        "count-test",
        None,
        None,
        vec![
            vec![
                "xfn_sip_forward_count",
                0,
                0,
                true,
                vec![
                    vec![0, "xfn_sip_forward_count"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![9, "xfn_sip_count"],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ],
                None
            ],
            vec!["xfn_sip_count", 1, 0, true, body, None]
        ]
    ]
}

/// A block no control path reaches is checked for opcode and label bounds only, so its bytes must never be bound.
// local
fn xav_sip_test_dead_dump() -> Vec<Val> {
    vec![
        sym("xa-air-mir-dump"),
        "dead-test",
        None,
        None,
        vec![
            vec![
                "xfn_sip_dead",
                0,
                0,
                true,
                vec![
                    vec![0, "xfn_sip_dead"],
                    vec![4, 0, 7],
                    vec![21],
                    vec![0, ".Lsip_dead"],
                    vec![4, 0, 4198408],
                    vec![3, 0, 0, 1],
                    vec![4, 11, 4194496],
                    vec![60, 11],
                    vec![71, 208, 0],
                    vec![21]
                ],
                None
            ]
        ]
    ]
}

/// Require a negative to fail at the intended verifier check, not an unrelated shape or encoder error.
// local
fn xav_sip_test_mir_err(dump: Val, diagnostic: String) -> String {
    let (ok, msg, _af, _mf, _mi) = xav_verify_air_form_rt(dump, xav_make_rt_tables_opts(true));
    if ((!al_truthy(&(ok))) && (string_find(msg, diagnostic, 0) >= 0)) {
        ""
    } else {
        concat("expected ", diagnostic, ": ", msg)
    }
}

/// A checked build must compile the stock code: `-O2 --verify-ir` takes the stock `-O2` inline plan, so a module whose
/// private helpers that plan inlines yields the stock ELF byte for byte.
// local
// !caps: (!fs !exec)
fn xav_sip_verify_ir_parity(comp: String, td: String) -> String {
    let src = xav_path_join(td, "vir-parity.aln");
    let stock = xav_path_join(td, "vir-parity-o2");
    let checked = xav_path_join(td, "vir-parity-checked");
    let _w = write_file(
        src,
        concat("(def- sq ((x i64)) -> i64 (* x x))\n", "(def- add3 ((a i64) (b i64) (c i64)) -> i64 (+ a (+ b c)))\n", "(def main () -> i64 (add3 (sq 3) (sq 4) 5))\n")
    );
    let r1 = sys_exec(
        vec![comp, "--call", "xa-compile-air-m4b-elf-o2", "--aln-file-arg", src, "--out-elf", stock],
        ""
    );
    let r2 = sys_exec(
        vec![
            comp,
            "--call",
            "xa-compile-air-elf-verified",
            "--aln-file-arg",
            src,
            "--args",
            "(\"all\" t nil t t nil nil nil nil)",
            "--out-elf",
            checked,
            "--",
            "--verify-ir"
        ],
        ""
    );
    if (!(head(r1) == 0)) {
        concat("stock -O2 build: ", nth(2, r1))
    } else if (!(head(r2) == 0)) {
        concat("--verify-ir -O2 build: ", nth(2, r2))
    } else if (!(read_file(stock) == read_file(checked))) {
        "the --verify-ir -O2 ELF differs from the stock -O2 ELF"
    } else {
        ""
    }
}

/// Each final x86-64 IR case is `(args-tail expected-output-prefix)`: a guarded function passes, while a lost entry
/// stack guard, a dangling local label and a compile result without frame facts are rejected.
// local
fn xav_sip_final_ir_cases() -> Vec<Val> {
    let g = "(70 11 504) (22 4 11) (5 \"be\" \"rt_sb_stack_err\")";
    let facts = " (0 0 0 full (nil 0 nil 0))";
    let fail = "\"Post-peephole IR check failed in f: ";
    vec![
        vec![concat("((0 \"xfn_f\") ", g, " (4 0 7) (21))", facts), "nil"],
        vec![concat("((0 \"xfn_f\") (4 0 7) (21))", facts), concat(fail, "missing entry stack guard")],
        vec![
            concat("((0 \"xfn_f\") ", g, " (7 77) (21))", facts),
            concat(fail, "undefined local numeric label: 77")
        ],
        vec![
            concat("((0 \"xfn_f\") ", g, " (4 0 7) (21)) (0 0 0 full)"),
            concat(fail, "no post-emission frame facts")
        ]
    ]
}

/// Run the final (post-peephole) x86-64 IR check that checked builds apply to every user function; "" when each case
/// prints its expected result.
// local
// !caps: !exec
fn xav_sip_final_ir_loop(comp: String, cases: Vec<Val>) -> String {
    if cases.is_none() {
        ""
    } else {
        let c = head(cases);
        let r = sys_exec(
            vec![comp, "--call", "xa-be-x64-final-ir-err", "--args", concat("(\"f\" ", head(c), ")")],
            ""
        );
        let out = nth(1, r);
        if ((head(r) == 0) && al_truthy(&(string_eq_at(out, 0, nth(1, c))))) {
            xav_sip_final_ir_loop(comp, tail(cases))
        } else {
            concat("final x86-64 IR check, expected ", nth(1, c), ": ", out, nth(2, r))
        }
    }
}

/// Generate the candidate with independent ordered relocations, then test strict MIR and full-image binding.
// !caps: (!fs !exec)
pub fn xav_sip_selftest(comp: String, td: String) -> String {
    let dump = xav_sip_test_dump();
    let fns = nth(4, dump);
    let code = cons(vec![0, "_start"], append(nth(4, head(fns)), nth(4, head(tail(fns)))));
    let data = vec![
        vec![0, "xjtbl_sip"],
        vec![47, "xjta_sip"],
        vec![47, "xjtd_sip"],
        vec![0, "xjtbl_sip_leaf"],
        vec![47, "xjta_sip_leaf"]
    ];
    let out = xav_path_join(td, "elf-bind-fixture");
    let err_ret = xav_sip_test_mir_err(xav_sip_test_return_dump(), "frame pointer passed in rax to <return>");
    let err_count = xav_sip_test_mir_err(xav_sip_test_count_dump(None), "staged-array count in rdi");
    let err_final = xav_sip_final_ir_loop(comp, xav_sip_final_ir_cases());
    let err_parity = xav_sip_verify_ir_parity(comp, td);
    if (!(err_ret == "")) {
        err_ret
    } else if (!(err_count == "")) {
        err_count
    } else if (!(err_final == "")) {
        err_final
    } else if (!(err_parity == "")) {
        err_parity
    } else {
        let (ok_count, msg_count, _af, _mf, _mi) = xav_verify_air_form_rt(xav_sip_test_count_dump(true), xav_make_rt_tables_opts(true));
        if (!al_truthy(&(ok_count))) {
            concat("bounded dynamic staged count: ", msg_count)
        } else {
            let (ok, msg) = xav_elf_encode(comp, td, code, data, out);
            if al_truthy(&(ok)) {
                xav_sip_test_binding(read_file(out), dump, comp, td)
            } else {
                msg
            }
        }
    }
}

/// Additional positive vector-scratch cases: compiled Wave 311 `rax` buffer reload shape and `ubnd <= 2` half proof.
pub fn xav_pol_pos_vscr_ext_cases() -> Vec<Val> {
    vec![
        vec![
            "vscr-pos-fma-ret-reload",
            true,
            xav_pol_dump(
                "xfn_vscrep1",
                0,
                vec![
                    vec![0, "xfn_vscrep1"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![12, 4, 64],
                    vec![14, 7, 5, -64],
                    vec![98, 7, 0, 0],
                    vec![98, 7, 16, 0],
                    vec![98, 7, 32, 0],
                    vec![9, "rt_fma_soft_v2f64"],
                    vec![1, 6, 0],
                    vec![97, 0, 6, 0],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            )
        ],
        vec![
            "vscr-pos-f16w-ubnd2",
            true,
            xav_pol_dump(
                "xfn_vscrep2",
                0,
                vec![
                    vec![0, "xfn_vscrep2"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![12, 4, 32],
                    vec![14, 7, 5, -32],
                    vec![98, 7, 0, 0],
                    vec![10, 6, 2],
                    vec![5, "ae", 1],
                    vec![9, "rt_f16_widen_v"],
                    vec![0, 1],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            )
        ],
        vec![
            "ext-bytes-pos-strict-unpriv-builtins",
            true,
            xav_pol_dump(
                "xfn_ebpos1",
                0,
                vec![
                    vec![0, "xfn_ebpos1"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![4, 7, 7],
                    vec![9, "rt_ext_bytes_len"],
                    vec![4, 7, 7],
                    vec![4, 6, 0],
                    vec![9, "rt_ext_bytes_u8_at"],
                    vec![4, 7, 7],
                    vec![9, "rt_mut_bytes_len"],
                    vec![4, 7, 7],
                    vec![4, 6, 0],
                    vec![4, 2, 0],
                    vec![9, "rt_mut_bytes_set_u8"],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            )
        ],
        vec![
            "ext-bytes-pos-ffi-wrap-and-handle-tier-a",
            None,
            xav_pol_dump(
                "xfn_ebpos2",
                0,
                vec![
                    vec![0, "xfn_ebpos2"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![4, 7, 7],
                    vec![9, "rt_ffi_ext_bytes_wrap"],
                    vec![4, 7, 7],
                    vec![9, "rt_ffi_handle_new"],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            )
        ],
        vec![
            "ubnd-pos-cmp-jne-fallthrough-staged-err",
            true,
            xav_pol_dump(
                "xfn_jne_ub1",
                1,
                vec![
                    vec![0, "xfn_jne_ub1"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1],
                    vec![12, 4, 16],
                    vec![142, 5, -16, 7],
                    vec![10, 7, 1],
                    vec![5, "ne", 1],
                    vec![14, 6, 5, -16],
                    vec![9, "rt_b_error"],
                    vec![0, 1],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            )
        ]
    ]
}

/// Additional negative vector-scratch cases: returned `rax` frame provenance (retaddr/saved-rbp/escape), full 48/32B
/// input-lane raw & R2-03 `'adr` checks, `'clob` spill overlap, `ubnd <= 3` half bound, and TC `rsi` under `ubnd <= 2`.
pub fn xav_pol_neg_vscr_ext_cases() -> Vec<Val> {
    vec![
        vec![
            "vscr-neg-fma-ret-rax-retaddr",
            true,
            xav_pol_dump(
                "xfn_vscren1",
                0,
                vec![
                    vec![0, "xfn_vscren1"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![12, 4, 64],
                    vec![14, 7, 5, -64],
                    vec![98, 7, 0, 0],
                    vec![98, 7, 16, 0],
                    vec![98, 7, 32, 0],
                    vec![9, "rt_fma_soft_v2f64"],
                    vec![4, 1, 4702111234474983745],
                    vec![3, 0, 72, 1],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "overlaps protected frame header/retaddr"
        ],
        vec![
            "vscr-neg-fma-ret-rax-savedrbp",
            true,
            xav_pol_dump(
                "xfn_vscren2",
                0,
                vec![
                    vec![0, "xfn_vscren2"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![12, 4, 64],
                    vec![14, 7, 5, -64],
                    vec![98, 7, 0, 0],
                    vec![98, 7, 16, 0],
                    vec![98, 7, 32, 0],
                    vec![9, "rt_fma_soft_v2f64"],
                    vec![4, 1, 4702111234474983745],
                    vec![3, 0, 64, 1],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "overlaps protected frame header/retaddr"
        ],
        vec![
            "vscr-neg-fma-ret-rax-escape",
            true,
            xav_pol_dump(
                "xfn_vscren3",
                0,
                vec![
                    vec![0, "xfn_vscren3"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![12, 4, 64],
                    vec![14, 7, 5, -64],
                    vec![98, 7, 0, 0],
                    vec![98, 7, 16, 0],
                    vec![98, 7, 32, 0],
                    vec![9, "rt_fma_soft_v2f64"],
                    vec![3, 5, -24, 0],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "frame-derived address"
        ],
        vec![
            "vscr-neg-f16w-ret-rax-retaddr",
            true,
            xav_pol_dump(
                "xfn_vscren4",
                0,
                vec![
                    vec![0, "xfn_vscren4"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![12, 4, 64],
                    vec![14, 7, 5, -32],
                    vec![98, 7, 0, 0],
                    vec![163, 6, 6],
                    vec![9, "rt_f16_widen_v"],
                    vec![4, 1, 4702111234474983745],
                    vec![3, 0, 40, 1],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "overlaps protected frame header/retaddr"
        ],
        vec![
            "vscr-neg-fma-uninit-input",
            true,
            xav_pol_dump(
                "xfn_vscren5",
                0,
                vec![
                    vec![0, "xfn_vscren5"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![12, 4, 64],
                    vec![14, 7, 5, -64],
                    vec![98, 7, 0, 0],
                    vec![9, "rt_fma_soft_v2f64"],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "vector scratch footprint [rbp-64..-16) is not pre-initialized raw scratch for rt_fma_soft_v2f64"
        ],
        vec![
            "vscr-neg-narrow-uninit-input",
            true,
            xav_pol_dump(
                "xfn_vscren6",
                0,
                vec![
                    vec![0, "xfn_vscren6"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![12, 4, 48],
                    vec![14, 7, 5, -48],
                    vec![98, 7, 0, 0],
                    vec![9, "rt_f16_narrow_v"],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "vector scratch footprint [rbp-48..-16) is not pre-initialized raw scratch for rt_f16_narrow_v"
        ],
        vec![
            "vscr-neg-fma-heap-ptr-input",
            true,
            xav_pol_dump(
                "xfn_vscren7h",
                1,
                vec![
                    vec![0, "xfn_vscren7h"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1],
                    vec![20, 7],
                    vec![12, 4, 96],
                    vec![4, 7, 7],
                    vec![4, 6, 7],
                    vec![9, "rt_b_cons"],
                    vec![14, 7, 5, -80],
                    vec![98, 7, 0, 0],
                    vec![98, 7, 16, 0],
                    vec![98, 7, 32, 0],
                    vec![3, 5, -48, 0],
                    vec![9, "rt_fma_soft_v2f64"],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "vector scratch footprint [rbp-80..-32) is not pre-initialized raw scratch for rt_fma_soft_v2f64"
        ],
        vec![
            "vscr-neg-fma-adr-input",
            true,
            xav_pol_dump(
                "xfn_vscren7",
                1,
                vec![
                    vec![0, "xfn_vscren7"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1],
                    vec![20, 7],
                    vec![12, 4, 96],
                    vec![4, 7, 7],
                    vec![4, 6, 7],
                    vec![9, "rt_b_cons"],
                    vec![31, 0, -8],
                    vec![14, 7, 5, -80],
                    vec![98, 7, 0, 0],
                    vec![98, 7, 16, 0],
                    vec![98, 7, 32, 0],
                    vec![3, 5, -48, 0],
                    vec![9, "rt_fma_soft_v2f64"],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "reads an address spill into unmarked raw output for rt_fma_soft_v2f64"
        ],
        vec![
            "vscr-neg-f16w-adr-input",
            true,
            xav_pol_dump(
                "xfn_vscren8",
                1,
                vec![
                    vec![0, "xfn_vscren8"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1],
                    vec![20, 7],
                    vec![12, 4, 64],
                    vec![4, 7, 7],
                    vec![4, 6, 7],
                    vec![9, "rt_b_cons"],
                    vec![31, 0, -8],
                    vec![14, 7, 5, -48],
                    vec![98, 7, 0, 0],
                    vec![3, 5, -40, 0],
                    vec![4, 6, 1],
                    vec![9, "rt_f16_widen_v"],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "reads an address spill into unmarked raw output for rt_f16_widen_v"
        ],
        vec![
            "vscr-neg-fma-clob-overlap",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_vscren9a",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_vscren9a"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 64],
                            vec![9, "xfn_vscren9b"],
                            vec![14, 7, 5, -64],
                            vec![98, 7, 0, 0],
                            vec![98, 7, 16, 0],
                            vec![98, 7, 32, 0],
                            vec![3, 5, -24, 6],
                            vec![9, "rt_fma_soft_v2f64"],
                            vec![4, 0, 7],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    vec![
                        "xfn_vscren9b",
                        0,
                        80,
                        true,
                        vec![vec![0, "xfn_vscren9b"], vec![70, 6, 0], vec![4, 0, 7], vec![21]]
                    ]
                ]
            ),
            "overlaps call-clobbered spill slot for rt_fma_soft_v2f64"
        ],
        vec![
            "vscr-neg-f16w-half-ubnd3",
            true,
            xav_pol_dump(
                "xfn_vscren10",
                0,
                vec![
                    vec![0, "xfn_vscren10"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![12, 4, 32],
                    vec![14, 7, 5, -32],
                    vec![98, 7, 0, 0],
                    vec![10, 6, 3],
                    vec![5, "ae", 1],
                    vec![9, "rt_f16_widen_v"],
                    vec![0, 1],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "rt_f16_widen_v half selector in rsi is not proven in {0, 1}"
        ],
        vec![
            "vscr-neg-f16w-half-tc-ubnd2",
            true,
            xav_pol_dump(
                "xfn_vscren11",
                0,
                vec![
                    vec![0, "xfn_vscren11"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![12, 4, 32],
                    vec![14, 7, 5, -32],
                    vec![98, 7, 0, 0],
                    vec![70, 6, 0],
                    vec![10, 6, 2],
                    vec![5, "ae", 1],
                    vec![9, "rt_f16_widen_v"],
                    vec![0, 1],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "thread-context pointer passed in rsi to rt_f16_widen_v"
        ],
        vec![
            "ext-bytes-neg-internal-resolve-denied",
            None,
            xav_pol_dump(
                "xfn_ebneg1",
                0,
                vec![
                    vec![0, "xfn_ebneg1"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![4, 7, 7],
                    vec![9, "rt_ext_bytes_resolve"],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "non-user-callable runtime routine: rt_ext_bytes_resolve"
        ],
        vec![
            "mut-bytes-neg-internal-resolve-denied",
            None,
            xav_pol_dump(
                "xfn_ebneg2",
                0,
                vec![
                    vec![0, "xfn_ebneg2"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![4, 7, 7],
                    vec![9, "rt_mut_bytes_resolve"],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "non-user-callable runtime routine: rt_mut_bytes_resolve"
        ],
        vec![
            "ext-bytes-neg-ffi-wrap-strict-unpriv",
            true,
            xav_pol_dump(
                "xfn_ebneg3",
                0,
                vec![
                    vec![0, "xfn_ebneg3"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![4, 7, 7],
                    vec![9, "rt_ffi_ext_bytes_wrap"],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "forbidden effectful runtime routine under --strict-unpriv: rt_ffi_ext_bytes_wrap"
        ],
        vec![
            "ext-bytes-neg-ffi-handle-strict-unpriv",
            true,
            xav_pol_dump(
                "xfn_ebneg4",
                0,
                vec![
                    vec![0, "xfn_ebneg4"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![4, 7, 7],
                    vec![9, "rt_ffi_handle_new"],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "forbidden effectful runtime routine under --strict-unpriv: rt_ffi_handle_new"
        ],
        vec![
            "ext-bytes-neg-f32-dot-u-raw-rax-gc-slot",
            true,
            xav_pol_dump(
                "xfn_ebneg5",
                1,
                vec![
                    vec![0, "xfn_ebneg5"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1],
                    vec![12, 4, 16],
                    vec![142, 5, -16, 7],
                    vec![4, 7, 7],
                    vec![4, 6, 0],
                    vec![4, 2, 7],
                    vec![4, 1, 0],
                    vec![9, "rt_ext_bytes_f32_dot_at_u"],
                    vec![3, 5, -16, 0],
                    vec![4, 7, 7],
                    vec![4, 6, 7],
                    vec![9, "rt_b_cons"],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "R1 violation: raw/uninit value live in GC-root slot"
        ]
    ]
}

/// Direct unit checks for vector-scratch CFI memory taint (`cfm`), helper arity/use-mask, and unframed end overlap.
pub fn xav_run_vscr_unit_tests() -> Val {
    let st_cfi = xav_amir_st_cfi(
        xav_amir_mk_st(
            -72,
            0,
            3,
            4096,
            0,
            1515543125,
            0,
            None,
            0,
            0,
            map_put(HashMap::new(), 7, -72),
            HashMap::new(),
            0,
            0
        ),
        0,
        0,
        None
    );
    let st_unf = xav_amir_mk_st(
        -64,
        0,
        0,
        4096,
        0,
        1515543125,
        0,
        None,
        0,
        0,
        map_put(HashMap::new(), 7, -16),
        HashMap::new(),
        0,
        0
    );
    let unf_err = xav_amir_vec_scratch_err(st_unf, 48, "rt_fma_soft_v2f64", "u_vscr", 0);
    let (_a, _b, m1, _e) = xav_amir_cfi_words(
    vec![9, "rt_fma_soft_v2f64"],
    None,
    st_cfi,
    0,
    0,
    1515543125,
    HashMap::new(),
    HashMap::new()
);
    if (((xav_cfm_get(m1, -72) & 1) == 0) || ((xav_cfm_get(m1, -64) & 1) == 0)) {
        (None, "vscr unit failed: xav-amir-cfi-words did not taint [buf, buf+16) in cfm")
    } else if (!((xav_amir_rt_arity("rt_fma_soft_v2f64") == 1) &&
        (xav_amir_rt_arity("rt_fma_soft_v4f32") == 1) &&
        (xav_amir_rt_arity("rt_f16_narrow_v") == 1) &&
        (xav_amir_rt_arity("rt_f16_widen_v") == 2) &&
        (xav_amir_rt_use_mask("rt_fma_soft_v2f64") == 128) &&
        (xav_amir_rt_use_mask("rt_f16_widen_v") == 192))) {
        (None, "vscr unit failed: vector scratch helper arity/use-mask mismatch")
    } else if (!(al_truthy(&(xav_str_contains_p(unf_err, "unframed vector scratch buffer overlaps saved rbp/caller frame"))))) {
        (None, concat("vscr unit failed: unframed end overlap check missed: ", unf_err))
    } else {
        (true, None)
    }
}

/// Negatives (R159) on catch-handler lanes: x1..x7 are dead at a handler (whatever this function, the thrower or the
/// unwinder left there) and x10 holds the live outer record after rt_unwind_return; only the verified multi-value
/// receive (entry marker == x29 and entry count > lane, the marker and count unchanged since entry, the lane untouched
/// and the other csel source plain) revives a lane.
// local
fn xav_a64_neg_r159_cases() -> Vec<Val> {
    let un = "store through unknown-offset frame/TC pointer x";
    let es = "forbidden store escaping TC/frame/stack pointer to memory";
    vec![
        vec![
            "a64-neg-r159-lane-x1-link",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15901",
                vec![vec![sym("ldr-x"), 1, 29, 0], vec![sym("bl"), "rt_b_car"]],
                vec![vec![sym("movz"), 0, 4096, 0], vec![sym("str-x"), 0, 1, 8]]
            ),
            concat("xfn_r15901@38: ", un, "1")
        ],
        vec![
            "a64-neg-r159-lane-x3-trap",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15902",
                vec![vec![sym("ldr-x"), 3, 29, 0], vec![sym("cbz"), 4, "rt_prim_oob"]],
                vec![vec![sym("movz"), 0, 4096, 0], vec![sym("str-x"), 0, 3, 8]]
            ),
            concat("xfn_r15902@38: ", un, "3")
        ],
        vec![
            "a64-neg-r159-lane-x7-tc",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15903",
                vec![vec![sym("mov-rr"), 7, 28], vec![sym("bl"), "rt_b_car"]],
                vec![vec![sym("movz"), 0, 0, 0], vec![sym("str-x"), 0, 7, 496]]
            ),
            concat("xfn_r15903@38: ", un, "7")
        ],
        vec![
            "a64-neg-r159-lane-x1-outer-record",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15904",
                vec![vec![sym("bl"), "rt_b_car"]],
                vec![vec![sym("movz"), 0, 0, 0], vec![sym("str-x"), 0, 1, 24]]
            ),
            concat("xfn_r15904@37: ", un, "1")
        ],
        vec![
            "a64-neg-r159-lane-x2-popped-record",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15905",
                vec![vec![sym("bl"), "rt_b_car"]],
                vec![vec![sym("movz"), 0, 0, 0], vec![sym("str-x"), 0, 2, 24]]
            ),
            concat("xfn_r15905@37: ", un, "2")
        ],
        vec![
            "a64-neg-r159-x10-prev-link",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15906",
                vec![vec![sym("bl"), "rt_b_car"]],
                vec![vec![sym("movz"), 0, 0, 0], vec![sym("str-x"), 0, 10, 24]]
            ),
            concat("xfn_r15906@37: ", un, "10")
        ],
        vec![
            "a64-neg-r159-lane-clean-pre-throw",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15907",
                vec![vec![sym("movz"), 3, 5, 0], vec![sym("bl"), "rt_b_car"]],
                vec![vec![sym("movz"), 0, 0, 0], vec![sym("str-x"), 0, 3, 0]]
            ),
            concat("xfn_r15907@38: ", un, "3")
        ],
        vec![
            "a64-neg-r159-lane-stored",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15908",
                vec![vec![sym("movz"), 5, 7, 0], vec![sym("bl"), "rt_b_car"]],
                vec![vec![sym("str-x"), 5, 0, 0]]
            ),
            concat("xfn_r15908@37: ", es)
        ],
        vec![
            "a64-neg-r159-recv-marker-stored",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15909",
                vec![vec![sym("bl"), "rt_b_car"]],
                xav_a64_r159_recv(vec![vec![sym("str-x"), 29, 28, 224], vec![sym("movz"), 17, 8, 0], vec![sym("str-x"), 17, 28, 216]], vec![
                    vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                    vec![sym("csel"), 1, 1, 16, "gt"],
                    vec![sym("str-x"), 31, 28, 224],
                    vec![sym("str-x"), 1, 0, 0]
                ])
            ),
            concat("xfn_r15909@45: ", es)
        ],
        vec![
            "a64-neg-r159-recv-nzcv0",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15910",
                vec![vec![sym("bl"), "rt_b_car"]],
                xav_a64_r159_recv(None, vec![
                    vec![sym("ccmp-i"), 17, 1, 0, "eq"],
                    vec![sym("csel"), 1, 1, 16, "gt"],
                    vec![sym("str-x"), 31, 28, 224],
                    vec![sym("str-x"), 1, 0, 0]
                ])
            ),
            concat("xfn_r15910@42: ", es)
        ],
        vec![
            "a64-neg-r159-recv-lane-above-count",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15911",
                vec![vec![sym("bl"), "rt_b_car"]],
                xav_a64_r159_recv(None, vec![
                    vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                    vec![sym("csel"), 2, 2, 16, "gt"],
                    vec![sym("str-x"), 31, 28, 224],
                    vec![sym("str-x"), 2, 0, 0]
                ])
            ),
            concat("xfn_r15911@42: ", es)
        ],
        vec![
            "a64-neg-r159-recv-flags-clobbered",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15912",
                vec![vec![sym("bl"), "rt_b_car"]],
                xav_a64_r159_recv(None, vec![
                    vec![sym("cmp-i"), 0, 0],
                    vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                    vec![sym("csel"), 1, 1, 16, "gt"],
                    vec![sym("str-x"), 31, 28, 224],
                    vec![sym("str-x"), 1, 0, 0]
                ])
            ),
            concat("xfn_r15912@43: ", es)
        ],
        vec![
            "a64-neg-r159-recv-flags-subs",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15932",
                vec![vec![sym("bl"), "rt_b_car"]],
                xav_a64_r159_recv(None, vec![
                    vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                    vec![sym("subs-i"), 12, 12, 0],
                    vec![sym("csel"), 1, 1, 16, "gt"],
                    vec![sym("str-x"), 31, 28, 224],
                    vec![sym("str-x"), 1, 0, 0]
                ])
            ),
            concat("xfn_r15932@43: ", es)
        ],
        vec![
            "a64-neg-r159-recv-count-forged",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15913",
                vec![vec![sym("bl"), "rt_b_car"]],
                vec![
                    vec![sym("ldr-x"), 16, 28, 224],
                    vec![sym("movz"), 17, 8, 0],
                    vec![sym("cmp-r"), 16, 29],
                    vec![sym("movz"), 16, 7, 0],
                    vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                    vec![sym("csel"), 1, 1, 16, "gt"],
                    vec![sym("str-x"), 31, 28, 224],
                    vec![sym("str-x"), 1, 0, 0]
                ]
            ),
            concat("xfn_r15913@43: ", es)
        ],
        vec![
            "a64-neg-r159-recv-marker-forged",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15914",
                vec![vec![sym("bl"), "rt_b_car"]],
                vec![
                    vec![sym("ldr-x"), 16, 28, 216],
                    vec![sym("ldr-x"), 17, 28, 216],
                    vec![sym("cmp-r"), 16, 29],
                    vec![sym("movz"), 16, 7, 0],
                    vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                    vec![sym("csel"), 1, 1, 16, "gt"],
                    vec![sym("str-x"), 31, 28, 224],
                    vec![sym("str-x"), 1, 0, 0]
                ]
            ),
            concat("xfn_r15914@43: ", es)
        ],
        vec![
            "a64-neg-r159-recv-count-unchecked-marker",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15915",
                vec![vec![sym("bl"), "rt_b_car"]],
                vec![
                    vec![sym("ldr-x"), 17, 28, 216],
                    vec![sym("movz"), 16, 7, 0],
                    vec![sym("cmp-i"), 17, 1],
                    vec![sym("csel"), 1, 1, 16, "gt"],
                    vec![sym("str-x"), 31, 28, 224],
                    vec![sym("str-x"), 1, 0, 0]
                ]
            ),
            concat("xfn_r15915@41: ", es)
        ],
        vec![
            "a64-neg-r159-recv-marker-mismatch-edge",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15916",
                vec![vec![sym("bl"), "rt_b_car"]],
                vec![
                    vec![sym("ldr-x"), 16, 28, 224],
                    vec![sym("cmp-r"), 16, 29],
                    vec![sym("bcond"), "eq", ".Lk"],
                    vec![sym("ldr-x"), 17, 28, 216],
                    vec![sym("movz"), 16, 7, 0],
                    vec![sym("cmp-i"), 17, 1],
                    vec![sym("csel"), 1, 1, 16, "gt"],
                    vec![sym("str-x"), 1, 0, 0],
                    vec![sym("lbl"), ".Lk"],
                    vec![sym("str-x"), 31, 28, 224]
                ]
            ),
            concat("xfn_r15916@43: ", es)
        ],
        vec![
            "a64-neg-r159-recv-mkok-other-flags",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15933",
                vec![vec![sym("bl"), "rt_b_car"]],
                vec![
                    vec![sym("cmp-i"), 0, 0],
                    vec![sym("bcond"), "ne", ".Lk"],
                    vec![sym("ldr-x"), 17, 28, 216],
                    vec![sym("movz"), 16, 7, 0],
                    vec![sym("cmp-i"), 17, 1],
                    vec![sym("csel"), 1, 1, 16, "gt"],
                    vec![sym("str-x"), 1, 0, 0],
                    vec![sym("lbl"), ".Lk"],
                    vec![sym("str-x"), 31, 28, 224]
                ]
            ),
            concat("xfn_r15933@42: ", es)
        ],
        vec![
            "a64-neg-r159-recv-lane-overwritten",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15917",
                vec![vec![sym("bl"), "rt_b_car"]],
                xav_a64_r159_recv(vec![vec![sym("add-i"), 1, 29, 0]], vec![
                    vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                    vec![sym("csel"), 1, 1, 16, "gt"],
                    vec![sym("str-x"), 31, 28, 224],
                    vec![sym("str-x"), 1, 0, 0]
                ])
            ),
            concat("xfn_r15917@43: ", es)
        ],
        vec![
            "a64-neg-r159-recv-else-pointer",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15918",
                vec![vec![sym("bl"), "rt_b_car"]],
                xav_a64_r159_recv(None, vec![
                    vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                    vec![sym("csel"), 1, 1, 29, "gt"],
                    vec![sym("str-x"), 31, 28, 224],
                    vec![sym("str-x"), 1, 0, 0]
                ])
            ),
            concat("xfn_r15918@42: ", es)
        ]
    ]
}

/// Negatives (R159) on deliveries and trap edges: x0 handed to rt_unwind_return (branch, call or conditional branch) and
/// x0..x7 at an inline catch unwind tail may not be frame, stack, TC or catch pointers, a trap edge carries this
/// function's own x0 (an address, the handler label the catch-enter sequence leaves there, or a forged closure word),
/// static addresses in x8..x27 and the FP/SIMD registers stay tainted across the unwind, and a dead lane is no closure.
// local
fn xav_a64_neg_r159_cases_b() -> Vec<Val> {
    let un = "store through unknown-offset frame/TC pointer x";
    let sa = "forbidden store through static code/data label address x";
    let dv = "catch-return value x0 is a frame/stack/TC pointer";
    let cc = "closure dispatcher rt_call_clo called with an unverified closure value in x0";
    vec![
        vec![
            "a64-neg-r159-deliver-b",
            true,
            xav_a64_dump(
                "xfn_r15919",
                vec![
                    vec![sym("lbl"), "xfn_r15919"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("add-i"), 0, 31, 0],
                    vec![sym("b"), "rt_unwind_return"]
                ]
            ),
            concat("xfn_r15919@4: ", dv)
        ],
        vec![
            "a64-neg-r159-deliver-bl",
            true,
            xav_a64_dump(
                "xfn_r15920",
                vec![
                    vec![sym("lbl"), "xfn_r15920"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("mov-rr"), 0, 28],
                    vec![sym("bl"), "rt_unwind_return"],
                    vec![sym("brk"), 0]
                ]
            ),
            concat("xfn_r15920@4: ", dv)
        ],
        vec![
            "a64-neg-r159-deliver-cbz",
            true,
            xav_a64_dump(
                "xfn_r15921",
                vec![
                    vec![sym("lbl"), "xfn_r15921"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("add-i"), 0, 29, 0],
                    vec![sym("cbz"), 4, "rt_unwind_return"],
                    vec![sym("movz"), 0, 0, 0],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            concat("xfn_r15921@4: ", dv)
        ],
        vec![
            "a64-neg-r159-deliver-tail-lane",
            true,
            xav_a64_dump(
                "xfn_r15922",
                vec![
                    vec![sym("lbl"), "xfn_r15922"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("movz"), 0, 1, 0],
                    vec![sym("add-i"), 3, 29, 0],
                    vec![sym("ldr-x"), 9, 28, 208],
                    vec![sym("cbz"), 9, "rt_unwind_return"],
                    vec![sym("movz"), 16, 2, 0],
                    vec![sym("str-x"), 16, 28, 216],
                    vec![sym("ldr-x"), 16, 9, 8],
                    vec![sym("str-x"), 16, 28, 224],
                    vec![sym("ldr-x"), 16, 9, 0],
                    vec![sym("str-x"), 16, 28, 208],
                    vec![sym("ldp-off"), 29, 16, 9, 1],
                    vec![sym("mov-rr"), 31, 16],
                    vec![sym("ldr-x"), 16, 9, 24],
                    vec![sym("br"), 16]
                ]
            ),
            "xfn_r15922@13: catch unwind tail delivers a frame/stack/TC pointer in x3"
        ],
        vec![
            "a64-neg-r159-trap-call-x0-label",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15934",
                vec![vec![sym("adr-lbl"), 0, ".Lj"], vec![sym("bl"), "rt_unwind_return"]],
                vec![vec![sym("movz"), 1, 0, 0], vec![sym("str-x"), 1, 0, 0]]
            ),
            concat("xfn_r15934@38: ", sa, "0")
        ],
        vec![
            "a64-neg-r159-trap-x0-frame",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15923",
                vec![vec![sym("add-i"), 0, 29, 0], vec![sym("cbz"), 4, "rt_prim_oob"], vec![sym("movz"), 0, 0, 0]],
                vec![vec![sym("movz"), 1, 0, 0], vec![sym("str-x"), 1, 0, 8]]
            ),
            concat("xfn_r15923@39: ", un, "0")
        ],
        vec![
            "a64-neg-r159-trap-x0-handler-label",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15924",
                vec![vec![sym("cbz"), 4, "rt_prim_oob"]],
                vec![vec![sym("movz"), 1, 0, 0], vec![sym("str-x"), 1, 0, 0]]
            ),
            concat("xfn_r15924@37: ", sa, "0")
        ],
        vec![
            "a64-neg-r159-sa-x11-call",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15925",
                vec![vec![sym("adr-lbl"), 11, ".Lj"], vec![sym("bl"), "rt_b_car"]],
                vec![vec![sym("movz"), 0, 0, 0], vec![sym("str-x"), 0, 11, 0]]
            ),
            concat("xfn_r15925@38: ", sa, "11")
        ],
        vec![
            "a64-neg-r159-sa-x17-trap",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15926",
                vec![vec![sym("adr-lbl"), 17, ".Lj"], vec![sym("cbz"), 4, "rt_prim_oob"]],
                vec![vec![sym("movz"), 0, 0, 0], vec![sym("str-x"), 0, 17, 0]]
            ),
            concat("xfn_r15926@38: ", sa, "17")
        ],
        vec![
            "a64-neg-r159-sa-x10-trap",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15927",
                vec![vec![sym("adr-lbl"), 10, ".Lj"], vec![sym("b"), "rt_prim_oob"]],
                vec![vec![sym("movz"), 0, 0, 0], vec![sym("str-x"), 0, 10, 0]]
            ),
            concat("xfn_r15927@38: ", sa, "10")
        ],
        vec![
            "a64-neg-r159-sa-x8-call",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15928",
                vec![vec![sym("adr-lbl"), 8, ".Lj"], vec![sym("bl"), "rt_b_car"]],
                vec![vec![sym("movz"), 0, 0, 0], vec![sym("str-x"), 0, 8, 0]]
            ),
            concat("xfn_r15928@38: ", sa, "8")
        ],
        vec![
            "a64-neg-r159-sa-d0-call",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15929",
                vec![vec![sym("adr-lbl"), 11, ".Lj"], vec![sym("fmov-dx"), 0, 11], vec![sym("bl"), "rt_b_car"]],
                vec![vec![sym("fmov-xd"), 12, 0], vec![sym("movz"), 0, 0, 0], vec![sym("str-x"), 0, 12, 0]]
            ),
            concat("xfn_r15929@40: ", sa, "12")
        ],
        vec![
            "a64-neg-r159-lane-forged-closure",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15930",
                vec![vec![sym("movz"), 3, 4, 0], vec![sym("movk"), 3, 4096, 1], vec![sym("bl"), "rt_b_car"]],
                vec![vec![sym("mov-rr"), 0, 3], vec![sym("movz"), 1, 0, 0], vec![sym("bl"), "rt_call_clo"]]
            ),
            concat("xfn_r15930@40: ", cc)
        ],
        vec![
            "a64-neg-r159-trap-x0-forged-closure",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15931",
                vec![
                    vec![sym("movz"), 0, 4, 0],
                    vec![sym("movk"), 0, 4096, 1],
                    vec![sym("cbz"), 4, "rt_prim_oob"],
                    vec![sym("movz"), 0, 0, 0]
                ],
                vec![vec![sym("movz"), 1, 0, 0], vec![sym("bl"), "rt_call_clo"]]
            ),
            concat("xfn_r15931@40: ", cc)
        ]
    ]
}

/// The compiled multi-value receive head (load the count and the marker, compare the marker with x29, load the tagged nil)
/// after `pre`, followed by the lane selects `lanes`.
// local
fn xav_a64_r159_recv(pre: Vec<Val>, lanes: Vec<Val>) -> Vec<Val> {
    append(
        pre,
        append(
            vec![vec![sym("ldp-off"), 17, 16, 28, 27], vec![sym("cmp-r"), 16, 29], vec![sym("movz"), 16, 7, 0]],
            lanes
        )
    )
}

/// Positives (R159): compiled multi-value receives revive the lanes they check (the cascade with skipped lanes and a
/// csel into another register, the branching form for nine or more values) as plain values a handler may also dispatch
/// as closures, pre-throw pointers in lanes and x10 stay harmless when the receive replaces them, and checked deliveries
/// (nil to rt_unwind_return, clean mv tail lanes) pass.
// local
fn xav_a64_r159_pos_cases() -> Vec<Val> {
    vec![
        vec![
            "a64-pos-r159-recv-skipped-lanes",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159p1",
                vec![vec![sym("bl"), "rt_b_car"]],
                vec![
                    vec![sym("ldp-off"), 17, 16, 28, 27],
                    vec![sym("cmp-r"), 16, 29],
                    vec![sym("movz"), 16, 7, 0],
                    vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                    vec![sym("ccmp-i"), 17, 2, 4, "gt"],
                    vec![sym("ccmp-i"), 17, 3, 4, "gt"],
                    vec![sym("csel"), 3, 3, 16, "gt"],
                    vec![sym("ccmp-i"), 17, 4, 4, "gt"],
                    vec![sym("ccmp-i"), 17, 5, 4, "gt"],
                    vec![sym("ccmp-i"), 17, 6, 4, "gt"],
                    vec![sym("ccmp-i"), 17, 7, 4, "gt"],
                    vec![sym("csel"), 20, 7, 16, "gt"],
                    vec![sym("str-x"), 31, 28, 224],
                    vec![sym("stp-off"), 3, 20, 0, 0]
                ]
            )
        ],
        vec![
            "a64-pos-r159-recv-branching",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159p2",
                vec![vec![sym("bl"), "rt_b_car"]],
                vec![
                    vec![sym("ldr-x"), 16, 28, 224],
                    vec![sym("cmp-r"), 16, 29],
                    vec![sym("bcond"), "ne", ".Lsng"],
                    vec![sym("ldr-x"), 17, 28, 216],
                    vec![sym("stur-x"), 17, 29, -64],
                    vec![sym("movz"), 16, 7, 0],
                    vec![sym("cmp-i"), 17, 1],
                    vec![sym("csel"), 1, 1, 16, "gt"],
                    vec![sym("cmp-i"), 17, 2],
                    vec![sym("csel"), 2, 2, 16, "gt"],
                    vec![sym("stp-off"), 1, 2, 0, 0],
                    vec![sym("b"), ".Ldn"],
                    vec![sym("lbl"), ".Lsng"],
                    vec![sym("movz"), 3, 7, 0],
                    vec![sym("stp-off"), 3, 3, 0, 0],
                    vec![sym("lbl"), ".Ldn"],
                    vec![sym("str-x"), 31, 28, 224]
                ]
            )
        ],
        vec![
            "a64-pos-r159-recv-replaces-ptrs",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159p3",
                vec![vec![sym("ldr-x"), 3, 29, 0], vec![sym("add-i"), 10, 29, 0], vec![sym("bl"), "rt_b_car"]],
                vec![
                    vec![sym("ldp-off"), 17, 16, 28, 27],
                    vec![sym("cmp-r"), 16, 29],
                    vec![sym("movz"), 16, 7, 0],
                    vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                    vec![sym("csel"), 1, 1, 16, "gt"],
                    vec![sym("ccmp-i"), 17, 2, 4, "gt"],
                    vec![sym("csel"), 2, 2, 16, "gt"],
                    vec![sym("str-x"), 31, 28, 224],
                    vec![sym("mov-rr"), 3, 0],
                    vec![sym("stp-off"), 1, 2, 3, 0]
                ]
            )
        ],
        vec![
            "a64-pos-r159-deliver-nil",
            true,
            xav_a64_dump(
                "xfn_r159p4",
                vec![
                    vec![sym("lbl"), "xfn_r159p4"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("str-x"), 31, 28, 224],
                    vec![sym("b"), "rt_unwind_return"]
                ]
            )
        ],
        vec![
            "a64-pos-r159-deliver-tail",
            true,
            xav_a64_dump(
                "xfn_r159p5",
                vec![
                    vec![sym("lbl"), "xfn_r159p5"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("movz"), 0, 1, 0],
                    vec![sym("movz"), 1, 2, 0],
                    vec![sym("ldr-x"), 9, 28, 208],
                    vec![sym("cbz"), 9, "rt_unwind_return"],
                    vec![sym("movz"), 16, 2, 0],
                    vec![sym("str-x"), 16, 28, 216],
                    vec![sym("ldr-x"), 16, 9, 8],
                    vec![sym("str-x"), 16, 28, 224],
                    vec![sym("ldr-x"), 16, 9, 0],
                    vec![sym("str-x"), 16, 28, 208],
                    vec![sym("ldp-off"), 29, 16, 9, 1],
                    vec![sym("mov-rr"), 31, 16],
                    vec![sym("ldr-x"), 16, 9, 24],
                    vec![sym("br"), 16]
                ]
            )
        ],
        vec![
            "a64-pos-r159-recv-closure",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159p7",
                vec![vec![sym("bl"), "rt_b_car"]],
                xav_a64_r159_recv(None, vec![
                    vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                    vec![sym("csel"), 1, 1, 16, "gt"],
                    vec![sym("str-x"), 31, 28, 224],
                    vec![sym("mov-rr"), 0, 1],
                    vec![sym("movz"), 1, 0, 0],
                    vec![sym("bl"), "rt_call_clo"]
                ])
            )
        ],
        vec![
            "a64-pos-r159-sa-overwritten",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159p6",
                vec![vec![sym("adr-lbl"), 11, ".Lj"], vec![sym("bl"), "rt_b_car"]],
                vec![vec![sym("movz"), 11, 0, 0], vec![sym("str-x"), 0, 31, 0]]
            )
        ]
    ]
}

/// Negative AArch64 fixtures (R191): staged-array window bounds/provenance/unwritten/dead-spill checks for variadic
/// `rt_b_vec`/`rt_b_list`/`rt_b_funcall` and `rt_call_clo`, `rt_tail_guard` variadic rejection, and frame/stack/TC
/// pointer argument checks on `rt_*`, user calls and indirect closure calls (`blr`).
// local
fn xav_a64_neg_r191_staged_cases() -> Vec<Val> {
    vec![
        vec![
            "a64-neg-r191-vec-saved-fp",
            true,
            xav_a64_dump(
                "xfn_r191_01",
                vec![
                    vec![sym("lbl"), "xfn_r191_01"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("movz"), 0, 2, 0],
                    vec![sym("mov-rr"), 1, 29],
                    vec![sym("bl"), "rt_b_vec"],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "staged-array footprint [-16..0) overlaps saved x29/x30 or caller frame for rt_b_vec"
        ],
        vec![
            "a64-neg-r191-vec-tc-base",
            true,
            xav_a64_dump(
                "xfn_r191_02",
                vec![
                    vec![sym("lbl"), "xfn_r191_02"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("movz"), 0, 2, 0],
                    vec![sym("mov-rr"), 1, 28],
                    vec![sym("bl"), "rt_b_vec"],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "staged-array base in x1 is not a tracked own-stack pointer for rt_b_vec"
        ],
        vec![
            "a64-neg-r191-list-dead-spill",
            true,
            xav_a64_dump(
                "xfn_r191_03",
                vec![
                    vec![sym("lbl"), "xfn_r191_03"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("sub-i"), 31, 31, 16],
                    vec![sym("bl"), "rt_b_null"],
                    vec![sym("str-x"), 17, 31, 0],
                    vec![sym("movz"), 0, 1, 0],
                    vec![sym("mov-rr"), 1, 31],
                    vec![sym("bl"), "rt_b_list"],
                    vec![sym("add-i"), 31, 31, 16],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "staged-array footprint [-32..-24) contains dead scratch spill for rt_b_list"
        ],
        vec![
            "a64-neg-r191-vec-oob-cnt",
            true,
            xav_a64_dump(
                "xfn_r191_04",
                vec![
                    vec![sym("lbl"), "xfn_r191_04"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("sub-i"), 31, 31, 16],
                    vec![sym("movz"), 10, 7, 0],
                    vec![sym("str-x"), 10, 31, 0],
                    vec![sym("movz"), 0, 100, 0],
                    vec![sym("mov-rr"), 1, 31],
                    vec![sym("bl"), "rt_b_vec"],
                    vec![sym("add-i"), 31, 31, 16],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "staged-array footprint [-32..768) overlaps saved x29/x30 or caller frame for rt_b_vec"
        ],
        vec![
            "a64-neg-r191-vec-unbounded-cnt",
            true,
            xav_a64_dump(
                "xfn_r191_05",
                vec![
                    vec![sym("lbl"), "xfn_r191_05"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("sub-i"), 31, 31, 16],
                    vec![sym("movz"), 10, 7, 0],
                    vec![sym("str-x"), 10, 31, 0],
                    vec![sym("mov-rr"), 1, 31],
                    vec![sym("bl"), "rt_b_vec"],
                    vec![sym("add-i"), 31, 31, 16],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "staged-array count in x0 has no proven upper bound for rt_b_vec"
        ],
        vec![
            "a64-neg-r191-vec-unwritten-slot",
            true,
            xav_a64_dump(
                "xfn_r191_06",
                vec![
                    vec![sym("lbl"), "xfn_r191_06"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("sub-i"), 31, 31, 16],
                    vec![sym("movz"), 10, 7, 0],
                    vec![sym("str-x"), 10, 31, 0],
                    vec![sym("movz"), 0, 2, 0],
                    vec![sym("mov-rr"), 1, 31],
                    vec![sym("bl"), "rt_b_vec"],
                    vec![sym("add-i"), 31, 31, 16],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "staged-array footprint [-32..-16) contains unwritten stack bytes for rt_b_vec"
        ],
        vec![
            "a64-neg-r191-vec-forged-base",
            true,
            xav_a64_dump(
                "xfn_r191_07",
                vec![
                    vec![sym("lbl"), "xfn_r191_07"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("movz"), 0, 2, 0],
                    vec![sym("movz"), 1, 64, 1],
                    vec![sym("bl"), "rt_b_vec"],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "staged-array base in x1 is not a tracked own-stack pointer for rt_b_vec"
        ],
        vec![
            "a64-neg-r191-vec-tail-guard",
            true,
            xav_a64_dump(
                "xfn_r191_08",
                vec![
                    vec![sym("lbl"), "xfn_r191_08"],
                    vec![sym("adr-lbl"), 10, "rt_b_vec"],
                    vec![sym("movz"), 11, 1, 0],
                    vec![sym("movz"), 0, 2, 0],
                    vec![sym("mov-rr"), 1, 31],
                    vec![sym("b"), "rt_tail_guard"]
                ]
            ),
            "rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        vec![
            "a64-neg-r191-call-clo-bad-argv",
            true,
            xav_a64_dump(
                "xfn_r191_09",
                vec![
                    vec![sym("lbl"), "xfn_r191_09"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("movz"), 1, 2, 0],
                    vec![sym("mov-rr"), 2, 29],
                    vec![sym("bl"), "rt_call_clo"],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "staged-array footprint [-16..0) overlaps saved x29/x30 or caller frame for rt_call_clo"
        ],
        vec![
            "a64-neg-r191-funcall-oob-argc",
            true,
            xav_a64_dump(
                "xfn_r191_10",
                vec![
                    vec![sym("lbl"), "xfn_r191_10"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("sub-i"), 31, 31, 16],
                    vec![sym("str-x"), 0, 31, 0],
                    vec![sym("movz"), 0, 10, 0],
                    vec![sym("mov-rr"), 1, 31],
                    vec![sym("bl"), "rt_b_funcall"],
                    vec![sym("add-i"), 31, 31, 16],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "staged-array footprint [-32..48) overlaps saved x29/x30 or caller frame for rt_b_funcall"
        ],
        vec![
            "a64-neg-r191-cons-x29-arg",
            true,
            xav_a64_dump(
                "xfn_r191_11",
                vec![
                    vec![sym("lbl"), "xfn_r191_11"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("mov-rr"), 0, 29],
                    vec![sym("movz"), 1, 7, 0],
                    vec![sym("bl"), "rt_b_cons"],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "frame/stack/TC pointer passed in x0 to rt_b_cons"
        ],
        vec![
            "a64-neg-r191-user-call-x29",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r191_12a",
                        0,
                        16,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_r191_12a"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("mov-rr"), 0, 29],
                            vec![sym("bl"), "xfn_r191_12b"],
                            vec![sym("str-x"), 1, 0, 8],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec!["xfn_r191_12b", 0, 0, None, vec![vec![sym("lbl"), "xfn_r191_12b"], vec![sym("ret")]]]
                ]
            ],
            "frame/stack/TC pointer passed in x0 to xfn_r191_12b"
        ],
        vec![
            "a64-neg-r191-blr-x29-arg",
            true,
            xav_a64_dump(
                "xfn_r191_13",
                vec![
                    vec![sym("lbl"), "xfn_r191_13"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("and-bm"), 17, 0, 0, 2],
                    vec![sym("cmp-i"), 17, 4],
                    vec![sym("bcond"), "ne", ".Lx"],
                    vec![sym("mov-rr"), 9, 0],
                    vec![sym("ldur-x"), 16, 0, 4],
                    vec![sym("mov-rr"), 0, 29],
                    vec![sym("blr"), 16],
                    vec![sym("lbl"), ".Lx"],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "frame/stack/TC pointer passed in x0 to closure call blr"
        ]
    ]
}

/// Negative AArch64 fixtures (R191): unwritten stack byte reads (`sub-i`, stale re-lower, partial write over-read,
/// one-arm CFG join, FP/SIMD unwritten load, `tbz` oracle) and saved `x30` return-address leak.
// local
fn xav_a64_neg_r191_unwritten_cases() -> Vec<Val> {
    vec![
        vec![
            "a64-neg-r191-unwritten-u01",
            true,
            xav_a64_dump(
                "xfn_r191_21",
                vec![
                    vec![sym("lbl"), "xfn_r191_21"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("sub-i"), 31, 31, 16],
                    vec![sym("ldr-x"), 0, 31, 0],
                    vec![sym("add-i"), 31, 31, 16],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "read of unwritten stack bytes [-32..-24)"
        ],
        vec![
            "a64-neg-r191-unwritten-tbz",
            true,
            xav_a64_dump(
                "xfn_r191_22",
                vec![
                    vec![sym("lbl"), "xfn_r191_22"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("sub-i"), 31, 31, 16],
                    vec![sym("ldr-x"), 10, 31, 0],
                    vec![sym("tbz"), 10, 12, ".L0"],
                    vec![sym("movz"), 0, 8, 0],
                    vec![sym("b"), ".L1"],
                    vec![sym("lbl"), ".L0"],
                    vec![sym("movz"), 0, 0, 0],
                    vec![sym("lbl"), ".L1"],
                    vec![sym("add-i"), 31, 31, 16],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "read of unwritten stack bytes [-32..-24)"
        ],
        vec![
            "a64-neg-r191-stale-relower",
            true,
            xav_a64_dump(
                "xfn_r191_23",
                vec![
                    vec![sym("lbl"), "xfn_r191_23"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("sub-i"), 31, 31, 16],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("str-x"), 0, 31, 0],
                    vec![sym("add-i"), 31, 31, 16],
                    vec![sym("bl"), "rt_b_null"],
                    vec![sym("sub-i"), 31, 31, 16],
                    vec![sym("ldr-x"), 0, 31, 0],
                    vec![sym("add-i"), 31, 31, 16],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "read of unwritten stack bytes [-32..-24)"
        ],
        vec![
            "a64-neg-r191-partial-overread",
            true,
            xav_a64_dump(
                "xfn_r191_24",
                vec![
                    vec![sym("lbl"), "xfn_r191_24"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("sub-i"), 31, 31, 16],
                    vec![sym("movz"), 0, 0, 0],
                    vec![sym("str-b"), 0, 31, 0],
                    vec![sym("ldr-x"), 0, 31, 0],
                    vec![sym("add-i"), 31, 31, 16],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "read of unwritten stack bytes [-32..-24)"
        ],
        vec![
            "a64-neg-r191-join-unwritten",
            true,
            xav_a64_dump(
                "xfn_r191_25",
                vec![
                    vec![sym("lbl"), "xfn_r191_25"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("sub-i"), 31, 31, 16],
                    vec![sym("cbz"), 0, ".Lm"],
                    vec![sym("movz"), 1, 8, 0],
                    vec![sym("str-x"), 1, 31, 0],
                    vec![sym("lbl"), ".Lm"],
                    vec![sym("ldr-x"), 0, 31, 0],
                    vec![sym("add-i"), 31, 31, 16],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "read of unwritten stack bytes [-32..-24)"
        ],
        vec![
            "a64-neg-r191-saved-x30-return",
            true,
            xav_a64_dump(
                "xfn_r191_26",
                vec![
                    vec![sym("lbl"), "xfn_r191_26"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("ldr-x"), 0, 29, 8],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "ret returns a frame/stack/TC pointer in x0"
        ],
        vec![
            "a64-neg-r191-fp-unwritten-load",
            true,
            xav_a64_dump(
                "xfn_r191_27",
                vec![
                    vec![sym("lbl"), "xfn_r191_27"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("sub-i"), 31, 31, 16],
                    vec![sym("ldr-d"), 0, 31, 0],
                    vec![sym("add-i"), 31, 31, 16],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "read of unwritten stack bytes [-32..-24)"
        ]
    ]
}

/// Positive AArch64 fixtures (R191 / R191b): valid staged `rt_b_vec`, zero-arg `rt_b_list`, exact partial write+read,
/// 1-arg user call with dead `x1`, `return-val` arena-unwind save/restore bracket with dead `x2`, inter-procedural
/// 1-arg callee chain, catch-handler self-call, verified MV receive after SV call, and arity-1 guarded closure `blr`.
// local
fn xav_a64_r191_pos_cases() -> Vec<Val> {
    let cbw = vec![
        "xfn_r191b_cb1",
        0,
        0,
        None,
        vec![vec![sym("lbl"), "xfn_r191b_cb1"], vec![sym("add-i"), 0, 0, 8], vec![sym("ret")]]
    ];
    vec![
        vec![
            "a64-pos-r191-vec-staged-valid",
            true,
            xav_a64_dump(
                "xfn_r191p1",
                vec![
                    vec![sym("lbl"), "xfn_r191p1"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("sub-i"), 31, 31, 16],
                    vec![sym("movz"), 10, 7, 0],
                    vec![sym("stp-off"), 10, 10, 31, 0],
                    vec![sym("movz"), 0, 2, 0],
                    vec![sym("mov-rr"), 1, 31],
                    vec![sym("bl"), "rt_b_vec"],
                    vec![sym("add-i"), 31, 31, 16],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            )
        ],
        vec![
            "a64-pos-r191-list-zero-cnt",
            true,
            xav_a64_dump(
                "xfn_r191p2",
                vec![
                    vec![sym("lbl"), "xfn_r191p2"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("movz"), 0, 0, 0],
                    vec![sym("movz"), 1, 0, 0],
                    vec![sym("bl"), "rt_b_list"],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            )
        ],
        vec![
            "a64-pos-r191-partial-write-read",
            true,
            xav_a64_dump(
                "xfn_r191p3",
                vec![
                    vec![sym("lbl"), "xfn_r191p3"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("sub-i"), 31, 31, 16],
                    vec![sym("movz"), 10, 42, 0],
                    vec![sym("str-b"), 10, 31, 0],
                    vec![sym("ldr-b"), 0, 31, 0],
                    vec![sym("add-i"), 31, 31, 16],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            )
        ],
        vec![
            "a64-pos-r191-user-call-dead-x1",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r191p4a",
                        0,
                        16,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_r191p4a"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 1, 29],
                            vec![sym("bl"), "xfn_r191p4b"],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec!["xfn_r191p4b", 0, 0, None, vec![vec![sym("lbl"), "xfn_r191p4b"], vec![sym("ret")]]]
                ]
            ]
        ],
        vec![
            "a64-pos-r191b-catch-ret-arena-unwind-x2",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r191bp5a",
                        0,
                        16,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_r191bp5a"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 2, 29],
                            vec![sym("bl"), "xfn_r191bp5b"],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_r191bp5b",
                        0,
                        16,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_r191bp5b"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("tbnz"), 0, 63, ".Luw"],
                            vec![sym("add-i"), 1, 0, 8],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")],
                            vec![sym("lbl"), ".Luw"],
                            vec![sym("movz"), 0, 8, 0],
                            vec![sym("movz"), 1, 16, 0],
                            vec![sym("ldr-x"), 9, 28, 208],
                            vec![sym("cbz"), 9, "rt_unwind_return"],
                            vec![sym("add-i12"), 16, 28, 15],
                            vec![sym("ldr-x"), 16, 16, 4056],
                            vec![sym("cbz"), 16, ".Lgo"],
                            vec![sym("stp-pre"), 0, 1, 31, -2],
                            vec![sym("stp-pre"), 2, 3, 31, -2],
                            vec![sym("stp-pre"), 4, 5, 31, -2],
                            vec![sym("stp-pre"), 6, 7, 31, -2],
                            vec![sym("stp-pre"), 9, 30, 31, -2],
                            vec![sym("ldr-x"), 0, 9, 8],
                            vec![sym("mov-rr"), 1, 9],
                            vec![sym("bl"), "rt_arena_unwind_to"],
                            vec![sym("ldp-post"), 9, 30, 31, 2],
                            vec![sym("ldp-post"), 6, 7, 31, 2],
                            vec![sym("ldp-post"), 4, 5, 31, 2],
                            vec![sym("ldp-post"), 2, 3, 31, 2],
                            vec![sym("ldp-post"), 0, 1, 31, 2],
                            vec![sym("lbl"), ".Lgo"],
                            vec![sym("movz"), 16, 2, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("ldr-x"), 16, 9, 8],
                            vec![sym("str-x"), 16, 28, 224],
                            vec![sym("ldr-x"), 16, 9, 0],
                            vec![sym("str-x"), 16, 28, 208],
                            vec![sym("ldp-off"), 29, 16, 9, 1],
                            vec![sym("mov-rr"), 31, 16],
                            vec![sym("ldr-x"), 16, 9, 24],
                            vec![sym("br"), 16]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            "a64-pos-r191b-interproc-callee-chain",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r191bp6a",
                        0,
                        16,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_r191bp6a"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 0, 8, 0],
                            vec![sym("mov-rr"), 1, 29],
                            vec![sym("bl"), "xfn_r191bp6b"],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_r191bp6b",
                        0,
                        16,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_r191bp6b"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_r191b_cb1"],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    cbw
                ]
            ]
        ],
        vec![
            "a64-pos-r191b-mv-revive-after-sv-call",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r191bp7a",
                        0,
                        32,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_r191bp7a"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 16],
                            vec![sym("movz"), 10, 7, 0],
                            vec![sym("str-x"), 10, 31, 0],
                            vec![sym("movz"), 0, 1, 0],
                            vec![sym("mov-rr"), 1, 31],
                            vec![sym("bl"), "rt_b_string_append"],
                            vec![sym("bl"), "xfn_r191bp7m"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("movz"), 16, 7, 0],
                            vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                            vec![sym("csel"), 1, 1, 16, "gt"],
                            vec![sym("mov-rr"), 0, 1],
                            vec![sym("bl"), "xfn_r191b_cb1"],
                            vec![sym("add-i"), 31, 31, 16],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_r191bp7m",
                        0,
                        16,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_r191bp7m"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 0, 8, 0],
                            vec![sym("movz"), 1, 16, 0],
                            vec![sym("movz"), 16, 2, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("ldr-x"), 16, 29, 0],
                            vec![sym("str-x"), 16, 28, 224],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    cbw
                ]
            ]
        ],
        vec![
            "a64-pos-r191b-blr-guarded-arity1",
            true,
            xav_a64_dump(
                "xfn_r191bp8",
                vec![
                    vec![sym("lbl"), "xfn_r191bp8"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("and-bm"), 17, 0, 0, 2],
                    vec![sym("cmp-i"), 17, 4],
                    vec![sym("bcond"), "ne", ".Lx"],
                    vec![sym("ldur-x"), 17, 0, 12],
                    vec![sym("cmp-i"), 17, 1],
                    vec![sym("bcond"), "ne", ".Lx"],
                    vec![sym("mov-rr"), 9, 0],
                    vec![sym("ldur-x"), 16, 9, 4],
                    vec![sym("mov-rr"), 2, 29],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("blr"), 16],
                    vec![sym("lbl"), ".Lx"],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            )
        ],
        vec![
            "a64-pos-r191c-cd-own-spill-reload",
            true,
            xav_a64_dump(
                "xfn_r191cp1",
                vec![
                    vec![sym("lbl"), "xfn_r191cp1"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("sub-i"), 31, 31, 16],
                    vec![sym("bl"), "rt_b_car"],
                    vec![sym("stur-x"), 11, 29, -16],
                    vec![sym("movz"), 11, 7, 0],
                    vec![sym("ldur-x"), 11, 29, -16],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("add-i"), 31, 31, 16],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            )
        ],
        vec![
            "a64-pos-r191c-mv-fwd-tail-call",
            true,
            xav_a64_dump(
                "xfn_r191cp2",
                vec![
                    vec![sym("lbl"), "xfn_r191cp2"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("sub-i"), 31, 31, 16],
                    vec![sym("stur-x"), 0, 29, -16],
                    vec![sym("movz"), 1, 0, 0],
                    vec![sym("str-x"), 31, 28, 224],
                    vec![sym("bl"), "rt_call_clo"],
                    vec![sym("ldr-x"), 16, 28, 224],
                    vec![sym("cmp-r"), 16, 29],
                    vec![sym("bcond"), "ne", ".Ld"],
                    vec![sym("ldr-x"), 16, 29, 0],
                    vec![sym("str-x"), 16, 28, 224],
                    vec![sym("lbl"), ".Ld"],
                    vec![sym("add-i"), 31, 31, 16],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            )
        ],
        vec![
            "a64-pos-r191c-rmv-valid-pair",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-o2",
                None,
                vec![
                    sym("air-module"),
                    sym("module"),
                    vec![sym("attrs"), sym("target-independent")],
                    vec![
                        sym("func"),
                        sym("rmv_pair"),
                        vec![vec![sym("a"), sym("val"), vec![sym("fix")]], vec![sym("b"), sym("val"), vec![sym("fix")]]],
                        sym("->"),
                        vec![sym("val"), sym("val")],
                        vec![sym("attrs"), sym("raw-mv"), sym("closed-world")],
                        vec![
                            sym("block"),
                            sym("entry"),
                            vec![vec![sym("a"), sym("val"), vec![sym("fix")]], vec![sym("b"), sym("val"), vec![sym("fix")]]],
                            vec![sym("ret"), sym("a"), sym("b")]
                        ]
                    ],
                    vec![
                        sym("func"),
                        sym("main"),
                        None,
                        sym("->"),
                        vec![sym("val")],
                        vec![sym("attrs"), sym("loop-opt")],
                        vec![
                            sym("block"),
                            sym("entry"),
                            None,
                            vec![sym("="), vec![sym("v0"), sym("val")], vec![sym("h.const"), vec![sym("i"), 1]]],
                            vec![sym("="), vec![sym("v1"), sym("val")], vec![sym("h.const"), vec![sym("i"), 2]]],
                            vec![
                                sym("="),
                                vec![vec![sym("r0"), sym("val")], vec![sym("r1"), sym("val")]],
                                vec![sym("call"), vec![sym("sym"), sym("rmv_pair")], sym("v0"), sym("v1")],
                                vec![sym("attr"), sym("mv-exact"), true],
                                vec![
                                    sym("attr"),
                                    sym("abi"),
                                    vec![vec![sym("raw-mv")], vec![sym("params"), "val", "val"], vec![sym("rets"), "val", "val"]]
                                ]
                            ],
                            vec![sym("ret"), sym("r1")]
                        ]
                    ]
                ],
                vec![
                    vec![
                        "xfn_r191cp3a",
                        0,
                        0,
                        None,
                        vec![vec![sym("lbl"), "xfn_r191cp3a"], vec![sym("ret")]],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![sym("air-fn"), "rmv_pair"],
                            vec![
                                sym("tier2-v1"),
                                vec![
                                    sym("sig"),
                                    vec![sym("params"), sym("val"), sym("val")],
                                    vec![sym("rets"), sym("val"), sym("val")],
                                    vec![sym("raw-mv")]
                                ],
                                vec![sym("layout"), vec![0, sym("val"), sym("gpr"), 0], vec![1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                vec![sym("entry-copy"), 0, 0],
                                vec![sym("calls")]
                            ]
                        ]
                    ],
                    vec![
                        "xfn_r191cp3b",
                        0,
                        16,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_r191cp3b"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 0, 8, 0],
                            vec![sym("movz"), 1, 16, 0],
                            vec![sym("bl"), "xfn_r191cp3a"],
                            vec![sym("mov-rr"), 0, 1],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![sym("air-fn"), "main"],
                            vec![
                                sym("tier2-v1"),
                                vec![sym("sig"), vec![sym("params")], vec![sym("rets"), sym("val")], sym("legacy")],
                                vec![sym("layout")],
                                0,
                                0,
                                vec![sym("entry-copy"), 0, 0],
                                vec![sym("calls")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Negative AArch64 fixtures (R191b / R287-1): call-clobbered-dead (`cd-m`, slot 33) laundering across `bl`/`blr`
/// for `x0..x15` (`e-caller-saved-x3-cons`, `e-x30-ret`, `e-store-heap`, `e-rt-launder-cons`, `bound-x1`/`x15`,
/// TC/FP store-base, load-base, `blr` roundtrip, closure-tail `br` forwarding, and stale MV `csel` revival).
// local
fn xav_a64_neg_r191b_cd_cases() -> Vec<Val> {
    let cbw = vec![
        "xfn_r191b_w",
        0,
        0,
        None,
        vec![
            vec![sym("lbl"), "xfn_r191b_w"],
            vec![sym("movz"), 0, 8, 0],
            vec![sym("movz"), 1, 16, 0],
            vec![sym("movz"), 2, 24, 0],
            vec![sym("ret")]
        ]
    ];
    vec![
        vec![
            "a64-neg-r191b-cd-x3-cons",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r191b_01",
                        0,
                        16,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_r191b_01"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("mov-rr"), 3, 29],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_r191b_w"],
                            vec![sym("mov-rr"), 0, 3],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("bl"), "rt_b_cons"],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    cbw
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        vec![
            "a64-neg-r191b-cd-x30-ret",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r191b_02",
                        0,
                        16,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_r191b_02"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("ldr-x"), 3, 29, 8],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_r191b_w"],
                            vec![sym("mov-rr"), 0, 3],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    cbw
                ]
            ],
            "ret returns a call-clobbered dead register in x0"
        ],
        vec![
            "a64-neg-r191b-cd-store-heap",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r191b_03",
                        0,
                        16,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_r191b_03"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("mov-rr"), 4, 0],
                            vec![sym("mov-rr"), 3, 29],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_r191b_w"],
                            vec![sym("str-x"), 3, 4, 8],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    cbw
                ]
            ],
            "forbidden store of call-clobbered dead register to memory"
        ],
        vec![
            "a64-neg-r191b-cd-rt-launder",
            true,
            xav_a64_dump(
                "xfn_r191b_04",
                vec![
                    vec![sym("lbl"), "xfn_r191b_04"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("mov-rr"), 3, 29],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("bl"), "rt_b_car"],
                    vec![sym("mov-rr"), 0, 3],
                    vec![sym("movz"), 1, 7, 0],
                    vec![sym("bl"), "rt_b_cons"],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        vec![
            "a64-neg-r191b-cd-bound-x1",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r191b_05",
                        0,
                        16,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_r191b_05"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("mov-rr"), 1, 29],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_r191b_w"],
                            vec![sym("mov-rr"), 0, 1],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("bl"), "rt_b_cons"],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    cbw
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        vec![
            "a64-neg-r191b-cd-bound-x15",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r191b_06",
                        0,
                        16,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_r191b_06"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("mov-rr"), 15, 29],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_r191b_w"],
                            vec![sym("mov-rr"), 0, 15],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("bl"), "rt_b_cons"],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    cbw
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        vec![
            "a64-neg-r191b-cd-store-base-tc",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r191b_07",
                        0,
                        16,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_r191b_07"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 1, 28],
                            vec![sym("bl"), "xfn_r191b_w"],
                            vec![sym("movz"), 2, 0, 0],
                            vec![sym("str-x"), 2, 1, 504],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    cbw
                ]
            ],
            "forbidden store through call-clobbered dead register x1"
        ],
        vec![
            "a64-neg-r191b-cd-store-base-fp",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r191b_08",
                        0,
                        16,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_r191b_08"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 1, 29],
                            vec![sym("bl"), "xfn_r191b_w"],
                            vec![sym("movz"), 2, 0, 0],
                            vec![sym("str-x"), 2, 1, 8],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    cbw
                ]
            ],
            "forbidden store through call-clobbered dead register x1"
        ],
        vec![
            "a64-neg-r191b-cd-load-base",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r191b_09",
                        0,
                        16,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_r191b_09"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 1, 29],
                            vec![sym("bl"), "xfn_r191b_w"],
                            vec![sym("ldr-x"), 0, 1, 8],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    cbw
                ]
            ],
            "memory load through call-clobbered dead register x1"
        ],
        vec![
            "a64-neg-r191b-cd-blr-x10",
            true,
            xav_a64_dump(
                "xfn_r191b_10",
                vec![
                    vec![sym("lbl"), "xfn_r191b_10"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("and-bm"), 17, 0, 0, 2],
                    vec![sym("cmp-i"), 17, 4],
                    vec![sym("bcond"), "ne", ".Lx"],
                    vec![sym("mov-rr"), 9, 0],
                    vec![sym("ldur-x"), 16, 0, 4],
                    vec![sym("mov-rr"), 10, 29],
                    vec![sym("blr"), 16],
                    vec![sym("mov-rr"), 0, 10],
                    vec![sym("movz"), 1, 7, 0],
                    vec![sym("bl"), "rt_b_cons"],
                    vec![sym("lbl"), ".Lx"],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        vec![
            "a64-neg-r191b-clo-tail-br-x1",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r191b_11a",
                        0,
                        16,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_r191b_11a"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("mov-rr"), 1, 29],
                            vec![sym("bl"), "xfn_r191b_11b"],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_r191b_11b",
                        0,
                        0,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_r191b_11b"],
                            vec![sym("and-bm"), 17, 0, 0, 2],
                            vec![sym("cmp-i"), 17, 4],
                            vec![sym("bcond"), "ne", ".Lx"],
                            vec![sym("mov-rr"), 9, 0],
                            vec![sym("ldur-x"), 16, 0, 4],
                            vec![sym("br"), 16],
                            vec![sym("lbl"), ".Lx"],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "frame/stack/TC pointer passed in x1 to xfn_r191b_11b"
        ],
        vec![
            "a64-neg-r191b-cd-stale-mv-revive",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r191b_12a",
                        0,
                        16,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_r191b_12a"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_r191b_12m"],
                            vec![sym("mov-rr"), 3, 29],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_r191b_w"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("movz"), 16, 7, 0],
                            vec![sym("ccmp-i"), 17, 3, 4, "eq"],
                            vec![sym("csel"), 3, 3, 16, "gt"],
                            vec![sym("mov-rr"), 0, 3],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("bl"), "rt_b_cons"],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_r191b_12m",
                        0,
                        16,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_r191b_12m"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 0, 8, 0],
                            vec![sym("movz"), 1, 16, 0],
                            vec![sym("movz"), 2, 24, 0],
                            vec![sym("movz"), 3, 32, 0],
                            vec![sym("movz"), 16, 4, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("ldr-x"), 16, 29, 0],
                            vec![sym("str-x"), 16, 28, 224],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    cbw
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ]
    ]
}

/// Negative AArch64 fixtures (R191c part A): stale-marker MV revival, non-x28 TC-copy count publication, unverified MV
/// pub/dead-lane pub, `raw-mv` param/lane/tailcall bypasses, inline catch-unwind TC-copy count, `blr` DLV bypass, and
/// catch-handler sticky bit-31 reload leaks.
// local
fn xav_a64_neg_r191c_cases_a() -> Vec<Val> {
    let nop = vec![
        "xfn_r191c_nop",
        0,
        0,
        None,
        vec![vec![sym("lbl"), "xfn_r191c_nop"], vec![sym("movz"), 0, 7, 0], vec![sym("ret")]]
    ];
    let mk_hdl = (|nm: String, hbody: Vec<Val>| -> Vec<Val> {
        vec![
            sym("xa-air-a64-mir-dump"),
            "a64-test",
            None,
            None,
            vec![
                vec![
                    nm,
                    0,
                    32,
                    true,
                    append(
                        vec![
                            vec![sym("lbl"), "xfn_c"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 144],
                            vec![sym("stp-off"), 20, 19, 29, -3],
                            vec![sym("stp-off"), 22, 21, 29, -5],
                            vec![sym("stp-off"), 24, 23, 29, -7],
                            vec![sym("stur-x"), 25, 29, -72],
                            vec![sym("stp-d-off"), 9, 8, 29, -11],
                            vec![sym("stp-d-off"), 11, 10, 29, -13],
                            vec![sym("stp-d-off"), 13, 12, 29, -15],
                            vec![sym("stp-d-off"), 15, 14, 29, -17],
                            vec![sym("mov-rr"), 3, 29],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_r191c_nop"],
                            vec![sym("movz"), 2, 0, 0],
                            vec![sym("stp-pre"), 2, 3, 31, -2],
                            vec![sym("ldr-x"), 1, 28, 208],
                            vec![sym("cbz"), 1, ".Li"],
                            vec![sym("add-i"), 2, 1, 32],
                            vec![sym("add-i12"), 0, 28, 15],
                            vec![sym("add-i"), 0, 0, 1952],
                            vec![sym("cmp-r"), 2, 0],
                            vec![sym("bcond"), "cs", ".Lf"],
                            vec![sym("b"), ".Lg"],
                            vec![sym("lbl"), ".Li"],
                            vec![sym("add-i12"), 2, 28, 2],
                            vec![sym("add-i"), 2, 2, 512],
                            vec![sym("lbl"), ".Lg"],
                            vec![sym("stp-off"), 1, 29, 2, 0],
                            vec![sym("mov-rr"), 0, 31],
                            vec![sym("str-x"), 0, 2, 16],
                            vec![sym("adr-lbl"), 0, ".Lh"],
                            vec![sym("str-x"), 0, 2, 24],
                            vec![sym("str-x"), 2, 28, 208],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "rt_b_car"],
                            vec![sym("ldr-x"), 16, 28, 208],
                            vec![sym("ldr-x"), 16, 16, 0],
                            vec![sym("str-x"), 16, 28, 208],
                            vec![sym("b"), ".Lj"],
                            vec![sym("lbl"), ".Lh"]
                        ],
                        append(
                            hbody,
                            vec![
                                vec![sym("ldp-off"), 20, 19, 29, -3],
                                vec![sym("ldp-off"), 22, 21, 29, -5],
                                vec![sym("ldp-off"), 24, 23, 29, -7],
                                vec![sym("ldur-x"), 25, 29, -72],
                                vec![sym("ldp-d-off"), 9, 8, 29, -11],
                                vec![sym("ldp-d-off"), 11, 10, 29, -13],
                                vec![sym("ldp-d-off"), 13, 12, 29, -15],
                                vec![sym("ldp-d-off"), 15, 14, 29, -17],
                                vec![sym("lbl"), ".Lj"],
                                vec![sym("mov-rr"), 31, 29],
                                vec![sym("ldp-post"), 29, 30, 31, 2],
                                vec![sym("ret")],
                                vec![sym("lbl"), ".Lf"],
                                vec![sym("bl"), "rt_err_catch_depth"],
                                vec![sym("brk"), 0]
                            ]
                        )
                    )
                ],
                nop
            ]
        ]
    });
    let mk_rmv = (|p_tys: Vec<Val>, callee_ins: Vec<Val>, caller_ins: Vec<Val>| -> Vec<Val> {
        vec![
            sym("xa-air-a64-mir-dump"),
            "a64-o2",
            None,
            vec![
                sym("air-module"),
                sym("module"),
                vec![sym("attrs"), sym("target-independent")],
                vec![
                    sym("func"),
                    sym("rmv_fn"),
                    p_tys,
                    sym("->"),
                    vec![sym("val"), sym("val")],
                    vec![sym("attrs"), sym("raw-mv"), sym("closed-world")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        p_tys,
                        vec![sym("="), vec![sym("v0"), sym("val")], vec![sym("h.const"), vec![sym("i"), 1]]],
                        vec![sym("="), vec![sym("v1"), sym("val")], vec![sym("h.const"), vec![sym("i"), 2]]],
                        vec![sym("ret"), sym("v0"), sym("v1")]
                    ]
                ],
                vec![
                    sym("func"),
                    sym("main"),
                    None,
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("loop-opt")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        None,
                        vec![sym("="), vec![sym("v0"), sym("val")], vec![sym("h.const"), vec![sym("i"), 0]]],
                        vec![sym("ret"), sym("v0")]
                    ]
                ]
            ],
            vec![
                vec![
                    "xfn_rmv_c",
                    0,
                    16,
                    None,
                    cons(vec![sym("lbl"), "xfn_rmv_c"], callee_ins),
                    None,
                    vec![
                        sym("ev"),
                        1,
                        vec![sym("air-fn"), "rmv_fn"],
                        vec![
                            sym("tier2-v1"),
                            vec![
                                sym("sig"),
                                cons(
                                    sym("params"),
                                    (if (xav_list_len(p_tys) == 1) { vec![sym("val")] } else { vec![sym("val"), sym("val")] })
                                ),
                                vec![sym("rets"), sym("val"), sym("val")],
                                vec![sym("raw-mv")]
                            ],
                            if (xav_list_len(p_tys) == 1) {
                                vec![sym("layout"), vec![0, sym("val"), sym("gpr"), 0]]
                            } else {
                                vec![sym("layout"), vec![0, sym("val"), sym("gpr"), 0], vec![1, sym("val"), sym("gpr"), 1]]
                            },
                            0,
                            0,
                            vec![sym("entry-copy"), 0, 0],
                            vec![sym("calls")]
                        ]
                    ]
                ],
                vec![
                    "xfn_rmv_m",
                    0,
                    16,
                    None,
                    cons(vec![sym("lbl"), "xfn_rmv_m"], caller_ins),
                    None,
                    vec![
                        sym("ev"),
                        1,
                        vec![sym("air-fn"), "main"],
                        vec![
                            sym("tier2-v1"),
                            vec![sym("sig"), vec![sym("params")], vec![sym("rets"), sym("val")], sym("legacy")],
                            vec![sym("layout")],
                            0,
                            0,
                            vec![sym("entry-copy"), 0, 0],
                            vec![sym("calls")]
                        ]
                    ]
                ]
            ]
        ]
    });
    vec![
        vec![
            "a64-neg-r191c-stale-marker-same-depth",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_c01m",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_c01m"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_c01f1"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_c01f2"],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_c01f1",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_c01f1"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_c01g"],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_c01g",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_c01g"],
                            vec![sym("movz"), 16, 8, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("str-x"), 29, 28, 224],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_c01f2",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_c01f2"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("mov-rr"), 3, 29],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_r191c_nop"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("movz"), 16, 7, 0],
                            vec![sym("ccmp-i"), 17, 3, 4, "eq"],
                            vec![sym("csel"), 3, 3, 16, "gt"],
                            vec![sym("mov-rr"), 0, 3],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("bl"), "rt_b_cons"],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    nop
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        vec![
            "a64-neg-r191c-root-entry-mv-revive",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_c02",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_c02"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("mov-rr"), 3, 29],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_r191c_nop"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("movz"), 16, 7, 0],
                            vec![sym("ccmp-i"), 17, 3, 4, "eq"],
                            vec![sym("csel"), 3, 3, 16, "gt"],
                            vec![sym("mov-rr"), 0, 3],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("bl"), "rt_b_cons"],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    nop
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        vec![
            "a64-neg-r191c-callee-count-tc-copy",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_c03",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_c03"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("mov-rr"), 3, 29],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_c03p"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("movz"), 16, 7, 0],
                            vec![sym("ccmp-i"), 17, 3, 4, "eq"],
                            vec![sym("csel"), 3, 3, 16, "gt"],
                            vec![sym("mov-rr"), 0, 3],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("bl"), "rt_b_cons"],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_c03p",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_c03p"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 0, 8, 0],
                            vec![sym("mov-rr"), 5, 28],
                            vec![sym("movz"), 16, 8, 0],
                            vec![sym("str-x"), 16, 5, 216],
                            vec![sym("ldr-x"), 16, 29, 0],
                            vec![sym("str-x"), 16, 28, 224],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden MV count/marker store through non-x28 TC copy [x28 + 216]"
        ],
        vec![
            "a64-neg-r191c-unverified-mv-pub-ret",
            true,
            xav_a64_dump(
                "xfn_c04",
                vec![
                    vec![sym("lbl"), "xfn_c04"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("ldr-x"), 16, 29, 0],
                    vec![sym("str-x"), 16, 28, 224],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "ret returns after unverified multi-value marker [x28 + 224] publication"
        ],
        vec![
            "a64-neg-r191c-mv-pub-dead-lane",
            true,
            xav_a64_dump(
                "xfn_c05",
                vec![
                    vec![sym("lbl"), "xfn_c05"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("bl"), "rt_b_car"],
                    vec![sym("movz"), 16, 4, 0],
                    vec![sym("str-x"), 16, 28, 216],
                    vec![sym("ldr-x"), 16, 29, 0],
                    vec![sym("str-x"), 16, 28, 224],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "ret returns a call-clobbered dead register in x1"
        ],
        vec![
            "a64-neg-r191c-rmv-x29-param-exploit",
            true,
            mk_rmv(vec![vec![sym("a"), sym("val"), vec![sym("fix")]], vec![sym("b"), sym("val"), vec![sym("fix")]]], vec![vec![sym("movz"), 0, 8, 0], vec![sym("ret")]], vec![
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("movz"), 0, 8, 0],
                vec![sym("mov-rr"), 1, 29],
                vec![sym("bl"), "xfn_rmv_c"],
                vec![sym("mov-rr"), 0, 1],
                vec![sym("movz"), 1, 7, 0],
                vec![sym("bl"), "rt_b_cons"],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "frame/stack/TC pointer passed in x1 to xfn_rmv_c"
        ],
        vec![
            "a64-neg-r191c-rmv-cd-dead-param",
            true,
            mk_rmv(vec![vec![sym("a"), sym("val"), vec![sym("fix")]], vec![sym("b"), sym("val"), vec![sym("fix")]]], vec![vec![sym("movz"), 0, 8, 0], vec![sym("ret")]], vec![
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("movz"), 0, 8, 0],
                vec![sym("bl"), "rt_b_car"],
                vec![sym("bl"), "xfn_rmv_c"],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "call-clobbered dead register passed in x1 to xfn_rmv_c"
        ],
        vec![
            "a64-neg-r191c-rmv-pointer-lane1",
            true,
            mk_rmv(vec![vec![sym("a"), sym("val"), vec![sym("fix")]]], vec![vec![sym("movz"), 0, 8, 0], vec![sym("mov-rr"), 1, 29], vec![sym("ret")]], vec![
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("movz"), 0, 8, 0],
                vec![sym("bl"), "xfn_rmv_c"],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "ret returns a frame/stack/TC pointer in x1"
        ],
        vec![
            "a64-neg-r191c-rmv-tailcall-legacy",
            true,
            mk_rmv(vec![vec![sym("a"), sym("val"), vec![sym("fix")]]], vec![vec![sym("b"), "xfn_rmv_m"]], vec![vec![sym("movz"), 0, 8, 0], vec![sym("ret")]]),
            "raw-mv function tail-transfers to target xfn_rmv_m that does not return all required GPR lanes"
        ],
        vec![
            "a64-neg-r191c-catch-tail-tc-copy-cnt8",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_c06",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_c06"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("mov-rr"), 3, 29],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_r191c_nop"],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("movz"), 0, 8, 0],
                            vec![sym("ldr-x"), 9, 28, 208],
                            vec![sym("cbz"), 9, "rt_unwind_return"],
                            vec![sym("movz"), 16, 1, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("mov-rr"), 12, 28],
                            vec![sym("movz"), 13, 8, 0],
                            vec![sym("str-x"), 13, 12, 216],
                            vec![sym("ldr-x"), 16, 9, 8],
                            vec![sym("str-x"), 16, 28, 224],
                            vec![sym("ldr-x"), 16, 9, 0],
                            vec![sym("str-x"), 16, 28, 208],
                            vec![sym("ldp-off"), 29, 16, 9, 1],
                            vec![sym("mov-rr"), 31, 16],
                            vec![sym("ldr-x"), 16, 9, 24],
                            vec![sym("br"), 16]
                        ]
                    ],
                    nop
                ]
            ],
            "forbidden MV count/marker store through non-x28 TC copy [x28 + 216]"
        ],
        vec![
            "a64-neg-r191c-catch-tail-tcplus8-cnt8",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_c07",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_c07"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("mov-rr"), 3, 29],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_r191c_nop"],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("movz"), 0, 8, 0],
                            vec![sym("ldr-x"), 9, 28, 208],
                            vec![sym("cbz"), 9, "rt_unwind_return"],
                            vec![sym("movz"), 16, 1, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("add-i"), 12, 28, 8],
                            vec![sym("movz"), 13, 8, 0],
                            vec![sym("str-x"), 13, 12, 208],
                            vec![sym("ldr-x"), 16, 9, 8],
                            vec![sym("str-x"), 16, 28, 224],
                            vec![sym("ldr-x"), 16, 9, 0],
                            vec![sym("str-x"), 16, 28, 208],
                            vec![sym("ldp-off"), 29, 16, 9, 1],
                            vec![sym("mov-rr"), 31, 16],
                            vec![sym("ldr-x"), 16, 9, 24],
                            vec![sym("br"), 16]
                        ]
                    ],
                    nop
                ]
            ],
            "forbidden MV count/marker store through non-x28 TC copy [x28 + 216]"
        ],
        vec![
            "a64-neg-r191c-blr-dlv-x1-arity2",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_c08",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_c08"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 16],
                            vec![sym("stp-off"), 20, 19, 31, 0],
                            vec![sym("mov-rr"), 19, 0],
                            vec![sym("mov-rr"), 1, 29],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_r191c_nop"],
                            vec![sym("and-bm"), 17, 19, 0, 2],
                            vec![sym("cmp-i"), 17, 4],
                            vec![sym("bcond"), "ne", ".Lx"],
                            vec![sym("ldur-x"), 17, 19, 12],
                            vec![sym("cmp-i"), 17, 2],
                            vec![sym("bcond"), "ne", ".Lx"],
                            vec![sym("mov-rr"), 9, 19],
                            vec![sym("ldur-x"), 16, 9, 4],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("blr"), 16],
                            vec![sym("lbl"), ".Lx"],
                            vec![sym("ldr-x"), 16, 28, 224],
                            vec![sym("ldp-off"), 20, 19, 31, 0],
                            vec![sym("add-i"), 31, 31, 16],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    nop
                ]
            ],
            "frame/stack/TC pointer passed in x1 to closure call blr"
        ],
        vec![
            "a64-neg-r191c-blr-dlv-dead-mv-load",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_c09",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_c09"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 16],
                            vec![sym("stp-off"), 20, 19, 31, 0],
                            vec![sym("mov-rr"), 19, 0],
                            vec![sym("mov-rr"), 1, 29],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_r191c_nop"],
                            vec![sym("and-bm"), 17, 19, 0, 2],
                            vec![sym("cmp-i"), 17, 4],
                            vec![sym("bcond"), "ne", ".Lx"],
                            vec![sym("ldur-x"), 17, 19, 12],
                            vec![sym("cmp-i"), 17, 2],
                            vec![sym("bcond"), "ne", ".Lx"],
                            vec![sym("mov-rr"), 9, 19],
                            vec![sym("ldur-x"), 16, 9, 4],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("blr"), 16],
                            vec![sym("lbl"), ".Lx"],
                            vec![sym("ldp-off"), 20, 19, 31, 0],
                            vec![sym("add-i"), 31, 31, 16],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")],
                            vec![sym("lbl"), ".Ld"],
                            vec![sym("ldr-x"), 16, 28, 224],
                            vec![sym("ret")]
                        ]
                    ],
                    nop
                ]
            ],
            "frame/stack/TC pointer passed in x1 to closure call blr"
        ],
        vec![
            "a64-neg-r191c-handler-reload-bit8-ldr",
            true,
            mk_hdl("xfn_c", vec![
                vec![sym("ldr-x"), 4, 31, 8],
                vec![sym("mov-rr"), 0, 4],
                vec![sym("movz"), 1, 7, 0],
                vec![sym("bl"), "rt_b_cons"]
            ]),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        vec![
            "a64-neg-r191c-handler-reload-bit8-ldp",
            true,
            mk_hdl("xfn_c", vec![
                vec![sym("ldp-off"), 5, 4, 31, 0],
                vec![sym("mov-rr"), 0, 4],
                vec![sym("movz"), 1, 7, 0],
                vec![sym("bl"), "rt_b_cons"]
            ]),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        vec![
            "a64-neg-r191c-handler-reload-bit8-fp",
            true,
            mk_hdl("xfn_c", vec![
                vec![sym("ldr-d"), 0, 31, 8],
                vec![sym("fmov-xd"), 4, 0],
                vec![sym("mov-rr"), 0, 4],
                vec![sym("movz"), 1, 7, 0],
                vec![sym("bl"), "rt_b_cons"]
            ]),
            "call-clobbered dead register escapes into an FP/SIMD register"
        ]
    ]
}

/// Negative AArch64 fixtures (R191c part B): callee-planted pointers in x1..x15, non-argument entry registers x8..x18,
/// `rt_tail_guard` argument forwarding (`x0..x7`), and `x30` (LR) leaks.
// local
fn xav_a64_neg_r191c_cases_b() -> Vec<Val> {
    let nop = vec![
        "xfn_r191c_n2",
        0,
        0,
        None,
        vec![vec![sym("lbl"), "xfn_r191c_n2"], vec![sym("movz"), 0, 7, 0], vec![sym("ret")]]
    ];
    let rd = vec![
        "xfn_r191c_rd",
        0,
        32,
        true,
        vec![
            vec![sym("lbl"), "xfn_r191c_rd"],
            vec![sym("stp-pre"), 29, 30, 31, -2],
            vec![sym("mov-rr"), 29, 31],
            vec![sym("movz"), 1, 7, 0],
            vec![sym("bl"), "rt_b_cons"],
            vec![sym("ldp-post"), 29, 30, 31, 2],
            vec![sym("ret")]
        ]
    ];
    let mk_f1 = (|nm: String, reg: i64, src_ins: Vec<Val>| -> Vec<Val> {
        vec![
            sym("xa-air-a64-mir-dump"),
            "a64-test",
            None,
            None,
            vec![
                vec![
                    nm,
                    0,
                    32,
                    true,
                    vec![
                        vec![sym("lbl"), nm],
                        vec![sym("stp-pre"), 29, 30, 31, -2],
                        vec![sym("mov-rr"), 29, 31],
                        vec![sym("movz"), reg, 0, 0],
                        vec![sym("movz"), 0, 7, 0],
                        vec![sym("bl"), "xfn_c_lk"],
                        vec![sym("mov-rr"), 0, reg],
                        vec![sym("movz"), 1, 7, 0],
                        vec![sym("bl"), "rt_b_cons"],
                        vec![sym("ldp-post"), 29, 30, 31, 2],
                        vec![sym("ret")]
                    ]
                ],
                vec![
                    "xfn_c_lk",
                    0,
                    32,
                    true,
                    vec![vec![sym("lbl"), "xfn_c_lk"], src_ins, vec![sym("movz"), 0, 7, 0], vec![sym("ret")]]
                ]
            ]
        ]
    });
    let mk_f2 = (|nm: String, reg: i64| -> Vec<Val> {
        vec![
            sym("xa-air-a64-mir-dump"),
            "a64-test",
            None,
            None,
            vec![
                vec![
                    nm,
                    0,
                    32,
                    true,
                    vec![
                        vec![sym("lbl"), nm],
                        vec![sym("stp-pre"), 29, 30, 31, -2],
                        vec![sym("mov-rr"), 29, 31],
                        vec![sym("mov-rr"), reg, 29],
                        vec![sym("movz"), 0, 7, 0],
                        vec![sym("bl"), "xfn_c_r2"],
                        vec![sym("ldp-post"), 29, 30, 31, 2],
                        vec![sym("ret")]
                    ]
                ],
                vec![
                    "xfn_c_r2",
                    0,
                    32,
                    true,
                    vec![
                        vec![sym("lbl"), "xfn_c_r2"],
                        vec![sym("stp-pre"), 29, 30, 31, -2],
                        vec![sym("mov-rr"), 29, 31],
                        vec![sym("mov-rr"), 0, reg],
                        vec![sym("movz"), 1, 7, 0],
                        vec![sym("bl"), "rt_b_cons"],
                        vec![sym("ldp-post"), 29, 30, 31, 2],
                        vec![sym("ret")]
                    ]
                ]
            ]
        ]
    });
    vec![
        vec![
            "a64-neg-r191c-callee-x29-in-x3",
            true,
            mk_f1("xfn_c10", 3, vec![sym("mov-rr"), 3, 29]),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        vec![
            "a64-neg-r191c-callee-sp-in-x3",
            true,
            mk_f1("xfn_c11", 3, vec![sym("mov-rr"), 3, 31]),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        vec![
            "a64-neg-r191c-callee-tc-in-x3",
            true,
            mk_f1("xfn_c12", 3, vec![sym("add-i"), 3, 28, 0]),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        vec![
            "a64-neg-r191c-callee-x29-in-x8",
            true,
            mk_f1("xfn_c13", 8, vec![sym("mov-rr"), 8, 29]),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        vec![
            "a64-neg-r191c-callee-x29-in-x15",
            true,
            mk_f1("xfn_c14", 15, vec![sym("mov-rr"), 15, 29]),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        vec![
            "a64-neg-r191c-callee-x29-in-x1-ret",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_c15",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_c15"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 1, 0, 0],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_c15l"],
                            vec![sym("mov-rr"), 0, 1],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_c15l",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_c15l"],
                            vec![sym("mov-rr"), 1, 29],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "ret returns a call-clobbered dead register in x0"
        ],
        vec![
            "a64-neg-r191c-callee-x29-in-x3-store",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_c16",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_c16"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 16],
                            vec![sym("stp-off"), 20, 19, 31, 0],
                            vec![sym("mov-rr"), 19, 0],
                            vec![sym("movz"), 3, 0, 0],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_c16l"],
                            vec![sym("str-x"), 3, 19, 8],
                            vec![sym("ldp-off"), 20, 19, 31, 0],
                            vec![sym("add-i"), 31, 31, 16],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_c16l",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_c16l"],
                            vec![sym("mov-rr"), 3, 29],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store of call-clobbered dead register to memory"
        ],
        vec![
            "a64-neg-r191c-entry-x8-cons",
            true,
            mk_f2("xfn_c17", 8),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        vec![
            "a64-neg-r191c-entry-x10-cons",
            true,
            mk_f2("xfn_c18", 10),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        vec![
            "a64-neg-r191c-entry-x15-cons",
            true,
            mk_f2("xfn_c19", 15),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        vec![
            "a64-neg-r191c-root-entry-x18-cons",
            true,
            xav_a64_dump(
                "xfn_c20",
                vec![
                    vec![sym("lbl"), "xfn_c20"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("mov-rr"), 0, 18],
                    vec![sym("movz"), 1, 7, 0],
                    vec![sym("bl"), "rt_b_cons"],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        vec![
            "a64-neg-r191c-tailguard-x29",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_c21",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_c21"],
                            vec![sym("adr-lbl"), 10, "xfn_r191c_rd"],
                            vec![sym("movz"), 11, 1, 0],
                            vec![sym("mov-rr"), 0, 29],
                            vec![sym("b"), "rt_tail_guard"]
                        ]
                    ],
                    rd
                ]
            ],
            "frame/stack/TC pointer passed in x0 to xfn_r191c_rd"
        ],
        vec![
            "a64-neg-r191c-tailguard-sp",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_c22",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_c22"],
                            vec![sym("adr-lbl"), 10, "xfn_r191c_rd"],
                            vec![sym("movz"), 11, 1, 0],
                            vec![sym("mov-rr"), 0, 31],
                            vec![sym("b"), "rt_tail_guard"]
                        ]
                    ],
                    rd
                ]
            ],
            "frame/stack/TC pointer passed in x0 to xfn_r191c_rd"
        ],
        vec![
            "a64-neg-r191c-tailguard-tc",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_c23",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_c23"],
                            vec![sym("adr-lbl"), 10, "xfn_r191c_rd"],
                            vec![sym("movz"), 11, 1, 0],
                            vec![sym("mov-rr"), 0, 28],
                            vec![sym("b"), "rt_tail_guard"]
                        ]
                    ],
                    rd
                ]
            ],
            "frame/stack/TC pointer passed in x0 to xfn_r191c_rd"
        ],
        vec![
            "a64-neg-r191c-tailguard-bl-x29",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_c24",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_c24"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl"), 10, "xfn_r191c_rd"],
                            vec![sym("movz"), 11, 1, 0],
                            vec![sym("mov-rr"), 0, 29],
                            vec![sym("bl"), "rt_tail_guard"],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    rd
                ]
            ],
            "frame/stack/TC pointer passed in x0 to xfn_r191c_rd"
        ],
        vec![
            "a64-neg-r191c-tailguard-cd-dead-x0",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_c25",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_c25"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("mov-rr"), 3, 29],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_r191c_n2"],
                            vec![sym("adr-lbl"), 10, "xfn_r191c_rd"],
                            vec![sym("movz"), 11, 1, 0],
                            vec![sym("mov-rr"), 0, 3],
                            vec![sym("bl"), "rt_tail_guard"],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    rd,
                    nop
                ]
            ],
            "call-clobbered dead register passed in x0 to xfn_r191c_rd"
        ],
        vec![
            "a64-neg-r191c-tailguard-clo-x1-x29",
            true,
            xav_a64_dump(
                "xfn_c26",
                vec![
                    vec![sym("lbl"), "xfn_c26"],
                    vec![sym("and-bm"), 17, 0, 0, 2],
                    vec![sym("cmp-i"), 17, 4],
                    vec![sym("bcond"), "ne", ".Lx"],
                    vec![sym("ldur-x"), 17, 0, 12],
                    vec![sym("cmp-i"), 17, 2],
                    vec![sym("bcond"), "ne", ".Lx"],
                    vec![sym("mov-rr"), 9, 0],
                    vec![sym("ldur-x"), 10, 9, 4],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("mov-rr"), 1, 29],
                    vec![sym("movz"), 11, 2, 0],
                    vec![sym("b"), "rt_tail_guard"],
                    vec![sym("lbl"), ".Lx"],
                    vec![sym("ret")]
                ]
            ),
            "frame/stack/TC pointer passed in x1 to rt_tail_guard"
        ],
        vec![
            "a64-neg-r191c-tailguard-clo-x1-sp",
            true,
            xav_a64_dump(
                "xfn_c27",
                vec![
                    vec![sym("lbl"), "xfn_c27"],
                    vec![sym("and-bm"), 17, 0, 0, 2],
                    vec![sym("cmp-i"), 17, 4],
                    vec![sym("bcond"), "ne", ".Lx"],
                    vec![sym("ldur-x"), 17, 0, 12],
                    vec![sym("cmp-i"), 17, 2],
                    vec![sym("bcond"), "ne", ".Lx"],
                    vec![sym("mov-rr"), 9, 0],
                    vec![sym("ldur-x"), 10, 9, 4],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("mov-rr"), 1, 31],
                    vec![sym("movz"), 11, 2, 0],
                    vec![sym("b"), "rt_tail_guard"],
                    vec![sym("lbl"), ".Lx"],
                    vec![sym("ret")]
                ]
            ),
            "frame/stack/TC pointer passed in x1 to rt_tail_guard"
        ],
        vec![
            "a64-neg-r191c-x30-leaf-ret",
            true,
            xav_a64_dump(
                "xfn_c28",
                vec![vec![sym("lbl"), "xfn_c28"], vec![sym("mov-rr"), 0, 30], vec![sym("ret")]]
            ),
            "ret returns a frame/stack/TC pointer in x0"
        ],
        vec![
            "a64-neg-r191c-x30-direct-cons",
            true,
            xav_a64_dump(
                "xfn_c29",
                vec![
                    vec![sym("lbl"), "xfn_c29"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("mov-rr"), 0, 30],
                    vec![sym("movz"), 1, 7, 0],
                    vec![sym("bl"), "rt_b_cons"],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "frame/stack/TC pointer passed in x0 to rt_b_cons"
        ],
        vec![
            "a64-neg-r191c-x30-across-call-cons",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_c30",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_c30"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("mov-rr"), 3, 30],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_r191c_n2"],
                            vec![sym("mov-rr"), 0, 3],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("bl"), "rt_b_cons"],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    nop
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        vec![
            "a64-neg-r191c-x30-after-bl-ret",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_c31",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_c31"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_r191c_n2"],
                            vec![sym("mov-rr"), 0, 30],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    nop
                ]
            ],
            "ret returns a frame/stack/TC pointer in x0"
        ]
    ]
}

/// Negative x86-64 policy fixtures (R191 LOW-4): forged raw immediates to `rt_fatal_str`, `rt_b_format_sexp`, `rt_b_car`,
/// `rt_err_expects`, `rt_err_arity_clo` and `rt_err_i64_val` (both `call` and tail `jmp`).
pub fn xav_pol_neg_r191_low4_cases() -> Vec<Val> {
    vec![
        vec![
            "v2-neg-r191-tail-fatal-str",
            true,
            xav_pol_dump(
                "xfn_r191_31",
                0,
                vec![
                    vec![0, "xfn_r191_31"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![4, 7, 4194306],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![7, "rt_fatal_str"]
                ]
            ),
            "non-user-callable runtime routine: rt_fatal_str"
        ],
        vec![
            "v2-neg-r191-tail-format-sexp",
            true,
            xav_pol_dump(
                "xfn_r191_32",
                0,
                vec![
                    vec![0, "xfn_r191_32"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![4, 7, 4194306],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![7, "rt_b_format_sexp"]
                ]
            ),
            "raw/unboxed value passed in rdi to rt_b_format_sexp"
        ],
        vec![
            "v2-neg-r191-tail-car-raw",
            true,
            xav_pol_dump(
                "xfn_r191_33",
                0,
                vec![
                    vec![0, "xfn_r191_33"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![4, 7, 4194306],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![7, "rt_b_car"]
                ]
            ),
            "raw/unboxed value passed in rdi to rt_b_car"
        ],
        vec![
            "v2-neg-r191-call-car-raw",
            true,
            xav_pol_dump(
                "xfn_r191_34",
                0,
                vec![
                    vec![0, "xfn_r191_34"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![4, 7, 4194306],
                    vec![9, "rt_b_car"],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "raw/unboxed value passed in rdi to rt_b_car"
        ],
        vec![
            "v2-neg-r191-err-expects-forged",
            true,
            xav_pol_dump(
                "xfn_r191_35",
                0,
                vec![
                    vec![0, "xfn_r191_35"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![4, 7, 4194306],
                    vec![4, 6, 4194306],
                    vec![9, "rt_err_expects"]
                ]
            ),
            "non-user-callable runtime routine: rt_err_expects"
        ],
        vec![
            "v2-neg-r191-err-arity-clo-rsp",
            true,
            xav_pol_dump(
                "xfn_r191_36",
                0,
                vec![
                    vec![0, "xfn_r191_36"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![1, 7, 4],
                    vec![4, 6, 0],
                    vec![9, "rt_err_arity_clo"]
                ]
            ),
            "non-user-callable runtime routine: rt_err_arity_clo"
        ],
        vec![
            "v2-neg-r191-err-i64-val-raw",
            true,
            xav_pol_dump(
                "xfn_r191_37",
                0,
                vec![
                    vec![0, "xfn_r191_37"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![4, 7, 4194309],
                    vec![9, "rt_err_i64_val"]
                ]
            ),
            "raw/unboxed value passed in rdi to rt_err_i64_val"
        ]
    ]
}

/// Negative AArch64 fixtures (R191d HIGH-1 & HIGH-2 & LOW-2/3): MV publication obligation stickiness across calls,
/// count re-stores, tail transfers, fps-without-fr relay, post-forward lane overwrites, unaligned `ldp-off` reloads of
/// own-stack `cd`-dead spills, FP stores to `[x28 + 224]`, and Tier A cross-unit dead-lane calls.
pub fn xav_a64_neg_r191d_cases_a() -> Vec<Val> {
    let pub_ = vec![
        "xfn_d_pub",
        0,
        32,
        true,
        vec![
            vec![sym("lbl"), "xfn_d_pub"],
            vec![sym("movz"), 0, 7, 0],
            vec![sym("movz"), 1, 7, 0],
            vec![sym("movz"), 2, 7, 0],
            vec![sym("movz"), 3, 7, 0],
            vec![sym("movz"), 4, 7, 0],
            vec![sym("movz"), 5, 7, 0],
            vec![sym("movz"), 6, 7, 0],
            vec![sym("movz"), 7, 7, 0],
            vec![sym("movz"), 16, 8, 0],
            vec![sym("str-x"), 16, 28, 216],
            vec![sym("str-x"), 29, 28, 224],
            vec![sym("ret")]
        ]
    ];
    let pl = vec![
        "xfn_d_pl",
        0,
        32,
        true,
        vec![
            vec![sym("lbl"), "xfn_d_pl"],
            vec![sym("mov-rr"), 1, 29],
            vec![sym("mov-rr"), 3, 29],
            vec![sym("movz"), 0, 7, 0],
            vec![sym("ret")]
        ]
    ];
    vec![
        vec![
            "a64-neg-r191d-mv-fps-nofr-relay",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_d01",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_d01"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("bl"), "xfn_d_pub"],
                            vec![sym("mov-rr"), 1, 29],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    pub_
                ]
            ],
            "call before frame pointer x29 is set up"
        ],
        vec![
            "a64-neg-r191d-mv-count-restore",
            true,
            xav_a64_dump(
                "xfn_d02",
                vec![
                    vec![sym("lbl"), "xfn_d02"],
                    vec![sym("movz"), 16, 1, 0],
                    vec![sym("str-x"), 16, 28, 216],
                    vec![sym("str-x"), 29, 28, 224],
                    vec![sym("movz"), 16, 8, 0],
                    vec![sym("str-x"), 16, 28, 216],
                    vec![sym("mov-rr"), 1, 31],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("ret")]
                ]
            ),
            "ret returns a frame/stack/TC pointer in x1"
        ],
        vec![
            "a64-neg-r191d-mv-pub-then-bl",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_d03",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_d03"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 16, 8, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("ldr-x"), 9, 29, 0],
                            vec![sym("str-x"), 9, 28, 224],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_d_pl"],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    pl
                ]
            ],
            "ret returns a call-clobbered dead register in x1"
        ],
        vec![
            "a64-neg-r191d-mv-badpub-then-bl",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_d04",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_d04"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("mov-rr"), 6, 29],
                            vec![sym("ldr-x"), 5, 6, 0],
                            vec![sym("movz"), 16, 8, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("str-x"), 5, 28, 224],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_d_pl"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    pl
                ]
            ],
            "ret returns after unverified multi-value marker [x28 + 224] publication"
        ],
        vec![
            "a64-neg-r191d-mv-pub-then-tail",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_d05",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_d05"],
                            vec![sym("movz"), 16, 8, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("str-x"), 29, 28, 224],
                            vec![sym("b"), "xfn_d_pl"]
                        ]
                    ],
                    pl
                ]
            ],
            "tail branch to xfn_d_pl after unchecked multi-value marker [x28 + 224] publication"
        ],
        vec![
            "a64-neg-r191d-mv-fwd-then-overwrite",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_d06",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_d06"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_d_pub"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("bcond"), "ne", ".Lnf"],
                            vec![sym("ldr-x"), 9, 29, 0],
                            vec![sym("str-x"), 9, 28, 224],
                            vec![sym("mov-rr"), 1, 29],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")],
                            vec![sym("lbl"), ".Lnf"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    pub_
                ]
            ],
            "ret returns a frame/stack/TC pointer in x1"
        ],
        vec![
            "a64-neg-r191d-unaligned-ldp-cd",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_d07",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_d07"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 32],
                            vec![sym("movz"), 7, 7, 0],
                            vec![sym("stur-x"), 7, 29, -24],
                            vec![sym("stur-x"), 7, 29, -8],
                            vec![sym("stur-x"), 7, 29, -32],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_d_pl"],
                            vec![sym("stur-x"), 3, 29, -16],
                            vec![sym("sub-i"), 5, 29, 20],
                            vec![sym("ldp-off"), 1, 2, 5, 0],
                            vec![sym("mov-rr"), 0, 1],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("bl"), "rt_b_cons"],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    pl
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        vec![
            "a64-neg-r191d-strd-mv-marker",
            true,
            xav_a64_dump(
                "xfn_d08",
                vec![
                    vec![sym("lbl"), "xfn_d08"],
                    vec![sym("movz"), 5, 7, 0],
                    vec![sym("fmov-dx"), 0, 5],
                    vec![sym("str-d"), 0, 28, 224],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("ret")]
                ]
            ),
            "forbidden non-qword-GPR store to MV count/marker [x28 + 224]"
        ],
        vec![
            "a64-neg-r191d-tier-a-cross-unit-dlv",
            None,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_d09",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_d09"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_d_pub"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn:ext_other"],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    pub_
                ]
            ],
            "call-clobbered dead register passed in x1 to xfn:ext_other"
        ]
    ]
}

/// Negative AArch64 fixtures (R191d MED-2 & LOW-1 mutant killers): cross-call static-label taint (`xstr`, code label,
/// FP `d1` round trip, identity-function laundering) plus pins killing Mg (`x30` in `all-ptr-mask`), Ml (own-stack
/// `cd` spill marking), and Mq (publisher call clearing `mv-clean`).
pub fn xav_a64_neg_r191d_cases_b() -> Vec<Val> {
    let pub_ = vec![
        "xfn_d_pub2",
        0,
        32,
        true,
        vec![
            vec![sym("lbl"), "xfn_d_pub2"],
            vec![sym("movz"), 0, 7, 0],
            vec![sym("movz"), 1, 7, 0],
            vec![sym("movz"), 2, 7, 0],
            vec![sym("movz"), 3, 7, 0],
            vec![sym("movz"), 4, 7, 0],
            vec![sym("movz"), 5, 7, 0],
            vec![sym("movz"), 6, 7, 0],
            vec![sym("movz"), 7, 7, 0],
            vec![sym("movz"), 16, 8, 0],
            vec![sym("str-x"), 16, 28, 216],
            vec![sym("str-x"), 29, 28, 224],
            vec![sym("ret")]
        ]
    ];
    let pl = vec![
        "xfn_d_pl2",
        0,
        32,
        true,
        vec![
            vec![sym("lbl"), "xfn_d_pl2"],
            vec![sym("mov-rr"), 1, 29],
            vec![sym("movz"), 0, 7, 0],
            vec![sym("ret")]
        ]
    ];
    vec![
        vec![
            "a64-neg-r191d-sa-callee-literal-store",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_d10",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_d10"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_d10a"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_d10a",
                        0,
                        32,
                        true,
                        vec![vec![sym("lbl"), "xfn_d10a"], vec![sym("adr-lbl-add"), 0, "xstr_7", 2], vec![sym("ret")]]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191d-sa-callee-code-store",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_d11",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_d11"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_d11a"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("str-x"), 5, 0, 0],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_d11a",
                        0,
                        32,
                        true,
                        vec![vec![sym("lbl"), "xfn_d11a"], vec![sym("adr-lbl"), 0, "xfn_d11"], vec![sym("ret")]]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191d-sa-callee-fp-d1-store",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_d12",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_d12"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_d12a"],
                            vec![sym("fmov-xd"), 4, 1],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("str-x"), 5, 4, 0],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_d12a",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_d12a"],
                            vec![sym("adr-lbl"), 2, "xfn_d12"],
                            vec![sym("fmov-dx"), 1, 2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x4"
        ],
        vec![
            "a64-neg-r191d-sa-id-launder-store",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_d13",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_d13"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                            vec![sym("bl"), "xfn_d13_id"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec!["xfn_d13_id", 0, 32, true, vec![vec![sym("lbl"), "xfn_d13_id"], vec![sym("ret")]]]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191d-x30-fmov-mg",
            true,
            xav_a64_dump(
                "xfn_d14",
                vec![
                    vec![sym("lbl"), "xfn_d14"],
                    vec![sym("fmov-dx"), 0, 30],
                    vec![sym("fmov-xd"), 0, 0],
                    vec![sym("ret")]
                ]
            ),
            "forbidden move of TC/frame/stack pointer into FP/SIMD register"
        ],
        vec![
            "a64-neg-r191d-cd-own-spill-reload-ml",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_d15",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_d15"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 16],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_d_pl2"],
                            vec![sym("stur-x"), 3, 29, -16],
                            vec![sym("ldur-x"), 0, 29, -16],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("bl"), "rt_b_cons"],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    pl
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        vec![
            "a64-neg-r191d-pub-clears-mvclean-mq",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_d16",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_d16"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_d_pub2"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_d_pl2"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("movz"), 16, 7, 0],
                            vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                            vec![sym("csel"), 1, 1, 16, "gt"],
                            vec![sym("mov-rr"), 0, 1],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("bl"), "rt_b_cons"],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    pub_,
                    pl
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ]
    ]
}

/// Positive AArch64 fixtures (R191d): clean verified MV forward (writing clean x0 only) and clean static-literal read
/// across a call return.
pub fn xav_a64_r191d_pos_cases() -> Vec<Val> {
    vec![
        vec![
            "a64-pos-r191d-mv-fwd-clean",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_dp01",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_dp01"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_dp01g"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("bcond"), "ne", ".Lnf"],
                            vec![sym("ldr-x"), 9, 29, 0],
                            vec![sym("str-x"), 9, 28, 224],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")],
                            vec![sym("lbl"), ".Lnf"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_dp01g",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_dp01g"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("movz"), 2, 7, 0],
                            vec![sym("movz"), 3, 7, 0],
                            vec![sym("movz"), 4, 7, 0],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("movz"), 6, 7, 0],
                            vec![sym("movz"), 7, 7, 0],
                            vec![sym("movz"), 16, 8, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("str-x"), 29, 28, 224],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            "a64-pos-r191d-sa-callee-literal-read",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_dp02",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_dp02"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_dp02a"],
                            vec![sym("ldur-x"), 0, 0, -2],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_dp02a",
                        0,
                        32,
                        true,
                        vec![vec![sym("lbl"), "xfn_dp02a"], vec![sym("adr-lbl-add"), 0, "xstr_7", 2], vec![sym("ret")]]
                    ]
                ]
            ]
        ]
    ]
}

/// Negative AArch64 fixtures (R191e LOW-2 mutant killers & MED-1): MV forward tail/count/join/blr pins (killing N03,
/// N04, N06, N23), `ubnd` range-check split-rebuild pins (MED-1 / N18), `gp` deref (N20), and `csa` spill reload (N22).
pub fn xav_a64_neg_r191e_cases_a() -> Vec<Val> {
    let pub_ = vec![
        "xfn_e_pub",
        0,
        32,
        true,
        vec![
            vec![sym("lbl"), "xfn_e_pub"],
            vec![sym("movz"), 0, 7, 0],
            vec![sym("movz"), 1, 7, 0],
            vec![sym("movz"), 2, 7, 0],
            vec![sym("movz"), 3, 7, 0],
            vec![sym("movz"), 4, 7, 0],
            vec![sym("movz"), 5, 7, 0],
            vec![sym("movz"), 6, 7, 0],
            vec![sym("movz"), 7, 7, 0],
            vec![sym("movz"), 16, 8, 0],
            vec![sym("str-x"), 16, 28, 216],
            vec![sym("str-x"), 29, 28, 224],
            vec![sym("ret")]
        ]
    ];
    vec![
        vec![
            "a64-neg-r191e-mv-fwd-tail-n03",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_e01",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_e01"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_e_pub"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("bcond"), "ne", ".Lnf"],
                            vec![sym("ldr-x"), 9, 29, 0],
                            vec![sym("str-x"), 9, 28, 224],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("b"), "xfn_e01t"],
                            vec![sym("lbl"), ".Lnf"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    pub_,
                    vec![
                        "xfn_e01t",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_e01t"],
                            vec![sym("mov-rr"), 1, 29],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "tail branch to xfn_e01t after unchecked multi-value marker [x28 + 224] publication"
        ],
        vec![
            "a64-neg-r191e-mv-fwd-cnt-restore-n04",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_e02",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_e02"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_e_pub"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("bcond"), "ne", ".Lnf"],
                            vec![sym("ldr-x"), 9, 29, 0],
                            vec![sym("str-x"), 9, 28, 224],
                            vec![sym("movz"), 16, 2, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("add-i"), 1, 31, 0],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")],
                            vec![sym("lbl"), ".Lnf"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    pub_
                ]
            ],
            "ret returns a frame/stack/TC pointer in x1"
        ],
        vec![
            "a64-neg-r191e-mv-pub-then-blr-n06",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_e03",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_e03"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("ldr-x"), 9, 29, 0],
                            vec![sym("movz"), 16, 8, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("str-x"), 9, 28, 224],
                            vec![sym("and-bm"), 17, 0, 0, 2],
                            vec![sym("cmp-i"), 17, 4],
                            vec![sym("bcond"), "ne", ".Lx"],
                            vec![sym("ldur-x"), 17, 0, 12],
                            vec![sym("cmp-i"), 17, 1],
                            vec![sym("bcond"), "ne", ".Lx"],
                            vec![sym("mov-rr"), 9, 0],
                            vec![sym("ldur-x"), 16, 0, 4],
                            vec![sym("blr"), 16],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")],
                            vec![sym("lbl"), ".Lx"],
                            vec![sym("bl"), "rt_err_not_num"],
                            vec![sym("brk"), 0]
                        ]
                    ]
                ]
            ],
            "ret returns a call-clobbered dead register in x1"
        ],
        vec![
            "a64-neg-r191e-mv-fwd-onearm-join-n23",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_e04",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_e04"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_e_pub"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("bcond"), "ne", ".Lj"],
                            vec![sym("ldr-x"), 9, 29, 0],
                            vec![sym("str-x"), 9, 28, 224],
                            vec![sym("lbl"), ".Lj"],
                            vec![sym("mov-rr"), 1, 29],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    pub_
                ]
            ],
            "ret returns a frame/stack/TC pointer in x1"
        ],
        vec![
            "a64-neg-r191e-ubnd-split-rebuild-n18",
            true,
            xav_a64_dump(
                "xfn_e05",
                vec![
                    vec![sym("lbl"), "xfn_e05"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                    vec![sym("ubfm"), 1, 0, 0, 11],
                    vec![sym("ubfm"), 2, 0, 12, 23],
                    vec![sym("ubfm"), 3, 0, 24, 35],
                    vec![sym("cmp-i"), 1, 4095],
                    vec![sym("bcond"), "hi", ".Lo"],
                    vec![sym("cmp-i"), 2, 4095],
                    vec![sym("bcond"), "hi", ".Lo"],
                    vec![sym("cmp-i"), 3, 4095],
                    vec![sym("bcond"), "hi", ".Lo"],
                    vec![sym("orr-r-lsl"), 4, 1, 2, 12],
                    vec![sym("orr-r-lsl"), 4, 4, 3, 24],
                    vec![sym("movz"), 5, 7, 0],
                    vec![sym("stur-x"), 5, 4, -2],
                    vec![sym("lbl"), ".Lo"],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("mov-rr"), 31, 29],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x4"
        ],
        vec![
            "a64-neg-r191e-ubnd-split-csa-n18b",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_e06",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_e06"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_e06a"],
                            vec![sym("ubfm"), 1, 0, 0, 11],
                            vec![sym("ubfm"), 2, 0, 12, 23],
                            vec![sym("ubfm"), 3, 0, 24, 35],
                            vec![sym("cmp-i"), 1, 4095],
                            vec![sym("bcond"), "hi", ".Lo"],
                            vec![sym("cmp-i"), 2, 4095],
                            vec![sym("bcond"), "hi", ".Lo"],
                            vec![sym("cmp-i"), 3, 4095],
                            vec![sym("bcond"), "hi", ".Lo"],
                            vec![sym("orr-r-lsl"), 4, 1, 2, 12],
                            vec![sym("orr-r-lsl"), 4, 4, 3, 24],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 4, -2],
                            vec![sym("lbl"), ".Lo"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_e06a",
                        0,
                        32,
                        true,
                        vec![vec![sym("lbl"), "xfn_e06a"], vec![sym("adr-lbl-add"), 0, "xstr_7", 2], vec![sym("ret")]]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x4"
        ],
        vec![
            "a64-neg-r191e-gp-code-deref-n20",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_e07",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_e07"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_e07a"],
                            vec![sym("ldr-x"), 1, 0, 0],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("str-x"), 5, 1, 0],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_e07a",
                        0,
                        32,
                        true,
                        vec![vec![sym("lbl"), "xfn_e07a"], vec![sym("adr-lbl"), 0, "xfn_e07"], vec![sym("ret")]]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x1"
        ],
        vec![
            "a64-neg-r191e-csa-spill-reload-n22",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_e08",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_e08"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_e08a"],
                            vec![sym("sub-i"), 31, 31, 16],
                            vec![sym("stur-x"), 0, 29, -16],
                            vec![sym("ldur-x"), 1, 29, -16],
                            vec![sym("add-i"), 31, 31, 16],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 1, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_e08a",
                        0,
                        32,
                        true,
                        vec![vec![sym("lbl"), "xfn_e08a"], vec![sym("adr-lbl-add"), 0, "xstr_7", 2], vec![sym("ret")]]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x1"
        ]
    ]
}

/// Negative AArch64 fixtures (R191e MED-2): multi-level and tail-branch identity chains, deref and `rt_call_clo`
/// eligibility of callee-returned static addresses, TC extra-arg identity and roundtrip, `rt_b_car`/`rt_b_cdr`, and
/// downward parameter store.
pub fn xav_a64_neg_r191e_cases_b() -> Vec<Val> {
    let sa_a = vec![
        "xfn_e_sa",
        0,
        32,
        true,
        vec![vec![sym("lbl"), "xfn_e_sa"], vec![sym("adr-lbl-add"), 0, "xstr_7", 2], vec![sym("ret")]]
    ];
    let id_g = vec!["xfn_e_idg", 0, 32, true, vec![vec![sym("lbl"), "xfn_e_idg"], vec![sym("ret")]]];
    vec![
        vec![
            "a64-neg-r191e-sa-nested-id-2",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_e09",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_e09"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                            vec![sym("bl"), "xfn_e09f"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_e09f",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_e09f"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_e_idg"],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    id_g
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191e-sa-nested-id-3",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_e10",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_e10"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                            vec![sym("bl"), "xfn_e10f"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_e10f",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_e10f"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_e10f2"],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_e10f2",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_e10f2"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_e_idg"],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    id_g
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191e-sa-tail-id",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_e11",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_e11"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                            vec![sym("bl"), "xfn_e11f"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec!["xfn_e11f", 0, 32, true, vec![vec![sym("lbl"), "xfn_e11f"], vec![sym("b"), "xfn_e_idg"]]],
                    id_g
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191e-sa-csa-deref-store",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_e12",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_e12"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_e_sa"],
                            vec![sym("ldur-x"), 1, 0, 6],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 1, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    sa_a
                ]
            ],
            "forbidden store through static code/data label address x1"
        ],
        vec![
            "a64-neg-r191e-sa-csa-load-clo",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_e13",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_e13"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_e_sa"],
                            vec![sym("ldur-x"), 0, 0, 6],
                            vec![sym("movz"), 1, 0, 0],
                            vec![sym("movz"), 2, 0, 0],
                            vec![sym("bl"), "rt_call_clo"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    sa_a
                ]
            ],
            "closure dispatcher rt_call_clo called with an unverified closure value in x0"
        ],
        vec![
            "a64-neg-r191e-sa-tc-extra-id",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_e14",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_e14"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                            vec![sym("str-x"), 0, 28, 512],
                            vec![sym("bl"), "xfn_e14ld"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_e14ld",
                        0,
                        32,
                        true,
                        vec![vec![sym("lbl"), "xfn_e14ld"], vec![sym("ldr-x"), 0, 28, 512], vec![sym("ret")]]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191e-sa-tc-roundtrip",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_e15",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_e15"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_e15w"],
                            vec![sym("ldr-x"), 0, 28, 512],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_e15w",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_e15w"],
                            vec![sym("adr-lbl-add"), 5, "xstr_7", 2],
                            vec![sym("str-x"), 5, 28, 512],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191e-sa-rt-car",
            true,
            xav_a64_dump(
                "xfn_e16",
                vec![
                    vec![sym("lbl"), "xfn_e16"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                    vec![sym("bl"), "rt_b_car"],
                    vec![sym("movz"), 5, 7, 0],
                    vec![sym("stur-x"), 5, 0, -2],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("mov-rr"), 31, 29],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191e-sa-rt-cdr",
            true,
            xav_a64_dump(
                "xfn_e17",
                vec![
                    vec![sym("lbl"), "xfn_e17"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                    vec![sym("bl"), "rt_b_cdr"],
                    vec![sym("movz"), 5, 7, 0],
                    vec![sym("stur-x"), 5, 0, -2],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("mov-rr"), 31, 29],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191e-sa-downward-store",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_e18",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_e18"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                            vec![sym("bl"), "xfn_e18w"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_e18w",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_e18w"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_e18w (stores through parameter)"
        ],
        vec![
            "a64-neg-r191e-blr-clo-sa-spill-store",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_e19",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_e19"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 16],
                            vec![sym("and-bm"), 16, 0, 0, 2],
                            vec![sym("cmp-i"), 16, 4],
                            vec![sym("bcond"), "ne", ".Lf"],
                            vec![sym("mov-rr"), 9, 0],
                            vec![sym("ldur-x"), 16, 9, 4],
                            vec![sym("blr"), 16],
                            vec![sym("stur-x"), 0, 29, -8],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ldur-x"), 1, 29, -8],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 1, -2],
                            vec![sym("lbl"), ".Lf"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    sa_a
                ]
            ],
            "forbidden store through static code/data label address x1"
        ]
    ]
}

/// Positive AArch64 fixtures (R191e MED-1 N19 & LOW-3): exact-constant `ne`/`eq`/`cbz` clearing of `sa-m` and paired
/// spill taint isolation (`stp-off`/`ldp-off`) in call summaries.
pub fn xav_a64_r191e_pos_cases() -> Vec<Val> {
    vec![
        vec![
            "a64-pos-r191e-sa-ne-const-clear-n19",
            true,
            xav_a64_dump(
                "xfn_ep01",
                vec![
                    vec![sym("lbl"), "xfn_ep01"],
                    vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                    vec![sym("cmp-i"), 0, 0],
                    vec![sym("bcond"), "ne", ".Lo"],
                    vec![sym("add-r"), 4, 1, 0],
                    vec![sym("movz"), 5, 7, 0],
                    vec![sym("str-x"), 5, 4, 0],
                    vec![sym("lbl"), ".Lo"],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("ret")]
                ]
            )
        ],
        vec![
            "a64-pos-r191e-sa-eq-const-clear",
            true,
            xav_a64_dump(
                "xfn_ep02",
                vec![
                    vec![sym("lbl"), "xfn_ep02"],
                    vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                    vec![sym("cmp-i"), 0, 0],
                    vec![sym("bcond"), "eq", ".Leq"],
                    vec![sym("b"), ".Lo"],
                    vec![sym("lbl"), ".Leq"],
                    vec![sym("add-r"), 4, 1, 0],
                    vec![sym("movz"), 5, 7, 0],
                    vec![sym("str-x"), 5, 4, 0],
                    vec![sym("lbl"), ".Lo"],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("ret")]
                ]
            )
        ],
        vec![
            "a64-pos-r191e-sa-cbz-const-clear",
            true,
            xav_a64_dump(
                "xfn_ep03",
                vec![
                    vec![sym("lbl"), "xfn_ep03"],
                    vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                    vec![sym("cbz"), 0, ".Lz"],
                    vec![sym("b"), ".Lo"],
                    vec![sym("lbl"), ".Lz"],
                    vec![sym("add-r"), 4, 1, 0],
                    vec![sym("movz"), 5, 7, 0],
                    vec![sym("str-x"), 5, 4, 0],
                    vec![sym("lbl"), ".Lo"],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("ret")]
                ]
            )
        ],
        vec![
            "a64-pos-r191e-sa-pair-spill-iso",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_ep04",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_ep04"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("bl"), "xfn_ep04f"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, 8],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_ep04f",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_ep04f"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("ldur-x"), 2, 0, 8],
                            vec![sym("sub-i"), 31, 31, 16],
                            vec![sym("stp-off"), 2, 1, 29, -2],
                            vec![sym("ldp-off"), 2, 1, 29, -2],
                            vec![sym("add-i"), 31, 31, 16],
                            vec![sym("mov-rr"), 0, 2],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Build a caller-first `n`-deep call chain whose leaf generates a static string address (`xstr_7`), pinning linear
/// worklist convergence and fail-closed deep-chain propagation (R191f MED-3 / LOW-2, kills M08).
// local
fn xav_a64_r191f_chain_fns(i: i64, n: i64, acc: Vec<Val>) -> Vec<Val> {
    if (i > n) {
        acc
    } else {
        let nm = concat("xfn_fc_", i.to_string());
        let nxt = concat("xfn_fc_", (al_wrap((i + 1))).to_string());
        let body = if (i == n) {
            vec![vec![sym("lbl"), nm], vec![sym("adr-lbl-add"), 0, "xstr_7", 2], vec![sym("ret")]]
        } else {
            vec![
                vec![sym("lbl"), nm],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("bl"), nxt],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]
        };
        xav_a64_r191f_chain_fns(al_wrap((i + 1)), n, append(acc, vec![vec![nm, 0, 32, true, body]]))
    }
}

/// Negative AArch64 fixtures (R191f MED-1, MED-2, MED-3 part A): FP loads through static addresses, unproven fake
/// vector element store, callee self-param deref, transitive FP filter, TC extra args, and high-half sinks/deref.
pub fn xav_a64_neg_r191f_cases_a() -> Vec<Val> {
    let sa_a = vec![
        "xfn_f_sa",
        0,
        32,
        true,
        vec![vec![sym("lbl"), "xfn_f_sa"], vec![sym("adr-lbl-add"), 0, "xstr_7", 2], vec![sym("ret")]]
    ];
    let st_w = vec![
        "xfn_f_w",
        0,
        32,
        true,
        vec![
            vec![sym("lbl"), "xfn_f_w"],
            vec![sym("movz"), 5, 7, 0],
            vec![sym("stur-x"), 5, 0, -2],
            vec![sym("movz"), 0, 7, 0],
            vec![sym("ret")]
        ]
    ];
    vec![
        vec![
            "a64-neg-r191f-fp-load-static-base",
            true,
            xav_a64_dump(
                "xfn_f01",
                vec![
                    vec![sym("lbl"), "xfn_f01"],
                    vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                    vec![sym("ldur-d"), 0, 0, 6],
                    vec![sym("fmov-xd"), 1, 0],
                    vec![sym("movz"), 5, 7, 0],
                    vec![sym("str-x"), 5, 1, 0],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x1"
        ],
        vec![
            "a64-neg-r191f-fp-load-q-static",
            true,
            xav_a64_dump(
                "xfn_f02",
                vec![
                    vec![sym("lbl"), "xfn_f02"],
                    vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                    vec![sym("ldr-q"), 0, 0, 0],
                    vec![sym("fmov-xd"), 1, 0],
                    vec![sym("movz"), 5, 7, 0],
                    vec![sym("str-x"), 5, 1, 0],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x1"
        ],
        vec![
            "a64-neg-r191f-callee-fp-load-static",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_f03",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f03"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_f03a"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("str-x"), 5, 0, 0],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_f03a",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f03a"],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("ldur-d"), 0, 1, 6],
                            vec![sym("fmov-xd"), 0, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191f-fake-vec-store-t32",
            true,
            xav_a64_dump(
                "xfn_f04",
                vec![
                    vec![sym("lbl"), "xfn_f04"],
                    vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                    vec![sym("movz"), 2, 16, 0],
                    vec![sym("movz"), 1, 0, 0],
                    vec![sym("cmp-r-lsl"), 1, 2, 3],
                    vec![sym("bcond"), "cs", ".Lo"],
                    vec![sym("add-i"), 3, 0, 11],
                    vec![sym("movz"), 5, 7, 0],
                    vec![sym("str-rx"), 5, 3, 1, 0],
                    vec![sym("lbl"), ".Lo"],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x3"
        ],
        vec![
            "a64-neg-r191f-callee-param-deref-t1",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_f05",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f05"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                            vec![sym("bl"), "xfn_f05a"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("str-x"), 5, 0, 0],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_f05a",
                        0,
                        32,
                        true,
                        vec![vec![sym("lbl"), "xfn_f05a"], vec![sym("ldur-x"), 0, 0, 6], vec![sym("ret")]]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191f-callee-param-store-field-t1c",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_f06",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f06"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                            vec![sym("bl"), "xfn_f06a"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_f06a",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f06a"],
                            vec![sym("ldur-x"), 1, 0, 6],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("str-x"), 5, 1, 0],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_f06a (stores through parameter)"
        ],
        vec![
            "a64-neg-r191f-transitive-fp-t2",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_f07",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f07"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                            vec![sym("fmov-dx"), 0, 0],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_f07m"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_f07m",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f07m"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_f07f"],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_f07f",
                        0,
                        32,
                        true,
                        vec![vec![sym("lbl"), "xfn_f07f"], vec![sym("fmov-xd"), 0, 0], vec![sym("ret")]]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191f-tc-exact-store-t3",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_f08",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f08"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                            vec![sym("str-x"), 0, 28, 512],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_f08a"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_f08a",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f08a"],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("str-x"), 1, 28, 520],
                            vec![sym("ldr-x"), 0, 28, 512],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191f-tc-arg-storing-callee-t6",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_f09",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f09"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                            vec![sym("str-x"), 0, 28, 512],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_f09w"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_f09w",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f09w"],
                            vec![sym("ldr-x"), 1, 28, 512],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 1, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in tc to xfn_f09w (stores through parameter)"
        ],
        vec![
            "a64-neg-r191f-hi-half-storing-callee-t4",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_f10",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f10"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("and-bm"), 16, 0, 0, 2],
                            vec![sym("cmp-i"), 16, 4],
                            vec![sym("bcond"), "ne", ".Lf"],
                            vec![sym("mov-rr"), 9, 0],
                            vec![sym("ldur-x"), 16, 9, 4],
                            vec![sym("blr"), 16],
                            vec![sym("bl"), "xfn_f_w"],
                            vec![sym("lbl"), ".Lf"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    sa_a,
                    st_w
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_f_w (stores through parameter)"
        ],
        vec![
            "a64-neg-r191f-hi-half-direct-store-m16",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_f11",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f11"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("and-bm"), 16, 0, 0, 2],
                            vec![sym("cmp-i"), 16, 4],
                            vec![sym("bcond"), "ne", ".Lf"],
                            vec![sym("mov-rr"), 9, 0],
                            vec![sym("ldur-x"), 16, 9, 4],
                            vec![sym("blr"), 16],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("lbl"), ".Lf"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    sa_a
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191f-hi-half-deref-store-t5",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_f12",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f12"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("and-bm"), 16, 0, 0, 2],
                            vec![sym("cmp-i"), 16, 4],
                            vec![sym("bcond"), "ne", ".Lf"],
                            vec![sym("mov-rr"), 9, 0],
                            vec![sym("ldur-x"), 16, 9, 4],
                            vec![sym("blr"), 16],
                            vec![sym("ldur-x"), 1, 0, 6],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("str-x"), 5, 1, 0],
                            vec![sym("lbl"), ".Lf"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    sa_a
                ]
            ],
            "forbidden store through static code/data label address x1"
        ],
        vec![
            "a64-neg-r191f-hi-half-load-clo-t5b",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_f13",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f13"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("and-bm"), 16, 0, 0, 2],
                            vec![sym("cmp-i"), 16, 4],
                            vec![sym("bcond"), "ne", ".Lf"],
                            vec![sym("mov-rr"), 9, 0],
                            vec![sym("ldur-x"), 16, 9, 4],
                            vec![sym("blr"), 16],
                            vec![sym("ldur-x"), 0, 0, 6],
                            vec![sym("movz"), 1, 0, 0],
                            vec![sym("movz"), 2, 0, 0],
                            vec![sym("bl"), "rt_call_clo"],
                            vec![sym("lbl"), ".Lf"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    sa_a
                ]
            ],
            "closure dispatcher rt_call_clo called with an unverified closure value in x0"
        ]
    ]
}

/// Negative AArch64 fixtures (R191f MED-3 part B & LOW-1 mutant killers): `cs` bound-check laundering, MV-root TC
/// roundtrip, 2-level downward sink (M06), indirect closure sink (t26), callee own-literal deref (M01/M01b), FP
/// preservation across non-FP call (M17), FP arg downward sink (M19), `ldp` high-half preservation (M22), and 20-deep
/// caller-first chain (t8 / M08).
pub fn xav_a64_neg_r191f_cases_b() -> Vec<Val> {
    let sa_a = vec![
        "xfn_fb_sa",
        0,
        32,
        true,
        vec![vec![sym("lbl"), "xfn_fb_sa"], vec![sym("adr-lbl-add"), 0, "xstr_7", 2], vec![sym("ret")]]
    ];
    vec![
        vec![
            "a64-neg-r191f-cs-index-launder-t9",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_f14",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f14"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                            vec![sym("bl"), "xfn_f14a"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_f14a",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f14a"],
                            vec![sym("cmp-r-lsl"), 0, 1, 3],
                            vec![sym("bcond"), "cs", ".Lo"],
                            vec![sym("ret")],
                            vec![sym("lbl"), ".Lo"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191f-mv-root-tc-roundtrip-t12",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_f15",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f15"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_f15w"],
                            vec![sym("ldr-x"), 0, 28, 216],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_f15w",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f15w"],
                            vec![sym("adr-lbl-add"), 5, "xstr_7", 2],
                            vec![sym("str-x"), 5, 28, 216],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191f-two-level-sink-m06",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_f16",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f16"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                            vec![sym("bl"), "xfn_f16m"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_f16m",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f16m"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_f16w"],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_f16w",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f16w"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_f16m (stores through parameter)"
        ],
        vec![
            "a64-neg-r191f-indirect-sink-t26",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_f17",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f17"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl"), 0, "xfn_f17w"],
                            vec![sym("movz"), 1, 1, 0],
                            vec![sym("movz"), 2, 0, 0],
                            vec![sym("movz"), 3, 7, 0],
                            vec![sym("bl"), "rt_alloc_clo"],
                            vec![sym("and-bm"), 17, 0, 0, 2],
                            vec![sym("cmp-i"), 17, 4],
                            vec![sym("bcond"), "ne", ".Lf"],
                            vec![sym("ldur-x"), 17, 0, 12],
                            vec![sym("cmp-i"), 17, 1],
                            vec![sym("bcond"), "ne", ".Lf"],
                            vec![sym("mov-rr"), 9, 0],
                            vec![sym("ldur-x"), 16, 9, 4],
                            vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                            vec![sym("blr"), 16],
                            vec![sym("lbl"), ".Lf"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_f17w",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f17w"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x0 to closure call blr (stores through parameter)"
        ],
        vec![
            "a64-neg-r191f-callee-deref-own-lit-m01",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_f18",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f18"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_f18a"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("str-x"), 5, 0, 0],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_f18a",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f18a"],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("ldur-x"), 0, 1, 6],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191f-callee-ldr-rx-lit-m01b",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_f19",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f19"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_f19a"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("str-x"), 5, 0, 0],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_f19a",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f19a"],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("movz"), 2, 0, 0],
                            vec![sym("ldr-rx"), 0, 1, 2, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191f-fp-survives-nonfp-call-m17",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_f20",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f20"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                            vec![sym("fmov-dx"), 1, 0],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_f20c"],
                            vec![sym("fmov-xd"), 1, 1],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 1, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_f20c",
                        0,
                        32,
                        true,
                        vec![vec![sym("lbl"), "xfn_f20c"], vec![sym("movz"), 0, 7, 0], vec![sym("ret")]]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x1"
        ],
        vec![
            "a64-neg-r191f-fp-arg-storing-callee-m19",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_f21",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f21"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                            vec![sym("fmov-dx"), 0, 0],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("bl"), "xfn_f21w"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_f21w",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f21w"],
                            vec![sym("fmov-xd"), 1, 0],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 1, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in fp to xfn_f21w (stores through parameter)"
        ],
        vec![
            "a64-neg-r191f-ldp-keeps-hi-taint-m22",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_f22",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f22"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 16],
                            vec![sym("movz"), 2, 7, 0],
                            vec![sym("stp-off"), 2, 2, 29, -2],
                            vec![sym("and-bm"), 17, 0, 0, 2],
                            vec![sym("cmp-i"), 17, 4],
                            vec![sym("bcond"), "ne", ".Lf"],
                            vec![sym("ldur-x"), 17, 0, 12],
                            vec![sym("cmp-i"), 17, 0],
                            vec![sym("bcond"), "ne", ".Lf"],
                            vec![sym("mov-rr"), 9, 0],
                            vec![sym("ldur-x"), 16, 9, 4],
                            vec![sym("blr"), 16],
                            vec![sym("ldp-off"), 2, 3, 29, -2],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("lbl"), ".Lf"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    sa_a
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191f-chain20-callerfirst-t8",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                cons(
                    vec![
                        "xfn_f23",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f23"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_fc_1"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    xav_a64_r191f_chain_fns(1, 20, None)
                )
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191f-cycle-wl-m08",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_f24a",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f24a"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("cbz"), 0, ".La"],
                            vec![sym("bl"), "xfn_f24b"],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")],
                            vec![sym("lbl"), ".La"],
                            vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_f24b",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f24b"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("cbz"), 0, ".Lb"],
                            vec![sym("bl"), "xfn_f24a"],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")],
                            vec![sym("lbl"), ".Lb"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_f24",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f24"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_f24b"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191f-hi-spill-reload-m16",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_f25",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_f25"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 16],
                            vec![sym("and-bm"), 17, 0, 0, 2],
                            vec![sym("cmp-i"), 17, 4],
                            vec![sym("bcond"), "ne", ".Lf"],
                            vec![sym("ldur-x"), 17, 0, 12],
                            vec![sym("cmp-i"), 17, 0],
                            vec![sym("bcond"), "ne", ".Lf"],
                            vec![sym("mov-rr"), 9, 0],
                            vec![sym("ldur-x"), 16, 9, 4],
                            vec![sym("blr"), 16],
                            vec![sym("movz"), 2, 7, 0],
                            vec![sym("stur-x"), 2, 29, -8],
                            vec![sym("stur-w"), 0, 29, -8],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ldur-x"), 1, 29, -8],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 1, -2],
                            vec![sym("lbl"), ".Lf"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    sa_a
                ]
            ],
            "forbidden store through static code/data label address x1"
        ]
    ]
}

/// Positive AArch64 fixtures (R191f LOW-1 M12/M13 killers & MED-2 precision): `rt_w1d_vec_writable` `cbz` taint
/// clearing in both main and summary passes, and `:ok`/`:err` MV-discriminant clearing.
pub fn xav_a64_r191f_pos_cases() -> Vec<Val> {
    vec![
        vec![
            "a64-pos-r191f-wr-drop-m12",
            true,
            xav_a64_dump(
                "xfn_fp01",
                vec![
                    vec![sym("lbl"), "xfn_fp01"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("sub-i"), 31, 31, 16],
                    vec![sym("stur-x"), 19, 29, -8],
                    vec![sym("adr-lbl-add"), 19, "xstr_7", 2],
                    vec![sym("sub-i"), 0, 19, 5],
                    vec![sym("bl"), "rt_w1d_vec_writable"],
                    vec![sym("cbz"), 0, ".Lo"],
                    vec![sym("movz"), 5, 7, 0],
                    vec![sym("stur-x"), 5, 19, 8],
                    vec![sym("lbl"), ".Lo"],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("ldur-x"), 19, 29, -8],
                    vec![sym("mov-rr"), 31, 29],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            )
        ],
        vec![
            "a64-pos-r191f-sum-wr-cbz-m13",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_fp02",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_fp02"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_fp02a"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, 8],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_fp02a",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_fp02a"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 16],
                            vec![sym("stur-x"), 19, 29, -8],
                            vec![sym("adr-lbl-add"), 19, "xstr_7", 2],
                            vec![sym("sub-i"), 0, 19, 5],
                            vec![sym("bl"), "rt_w1d_vec_writable"],
                            vec![sym("cbnz"), 0, ".Lok"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ldur-x"), 19, 29, -8],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")],
                            vec![sym("lbl"), ".Lok"],
                            vec![sym("mov-rr"), 0, 19],
                            vec![sym("ldur-x"), 19, 29, -8],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            "a64-pos-r191f-mv-ok-err-disc",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_fp03",
                        0,
                        32,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_fp03"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_fp03a"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("movz"), 16, 7, 0],
                            vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                            vec![sym("csel"), 1, 1, 16, "gt"],
                            vec![sym("movz"), 16, 101, 0],
                            vec![sym("cmp-r"), 0, 16],
                            vec![sym("bcond"), "ne", ".Le"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 1, 8],
                            vec![sym("lbl"), ".Le"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_fp03a",
                        0,
                        16,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_fp03a"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("cbz"), 0, ".Lerr"],
                            vec![sym("movz"), 0, 101, 0],
                            vec![sym("movz"), 1, 16, 0],
                            vec![sym("movz"), 16, 2, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("ldr-x"), 16, 29, 0],
                            vec![sym("str-x"), 16, 28, 224],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")],
                            vec![sym("lbl"), ".Lerr"],
                            vec![sym("movz"), 0, 100, 0],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("movz"), 16, 2, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("ldr-x"), 16, 29, 0],
                            vec![sym("str-x"), 16, 28, 224],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Build the 400-slot shift-loop body (descending `399->400 .. 0->1`) that exhausts per-function summary fuel (`x03`).
// local
fn xav_a64_r191g_shift_body(k: i64, lim: i64, acc: Vec<Val>) -> Vec<Val> {
    if (k >= lim) {
        acc
    } else {
        xav_a64_r191g_shift_body(al_wrap((k + 1)), lim, cons(
            vec![sym("ldr-x"), 3, 31, al_wrap((k * 8))],
            cons(vec![sym("str-x"), 3, 31, al_wrap((al_wrap((k + 1)) * 8))], acc)
        ))
    }
}

/// Build the zero-init prefix of the 400-slot shift-loop function (`x03`).
// local
fn xav_a64_r191g_shift_init(k: i64, acc: Vec<Val>) -> Vec<Val> {
    if (k < 0) {
        acc
    } else {
        xav_a64_r191g_shift_init(al_wrap((k - 1)), cons(vec![sym("str-x"), 31, 31, al_wrap((k * 8))], acc))
    }
}

/// Build a `-v2` AIR-backed dump whose AIR-L module holds `(data str_0 string "hello")` (5 B) and `(imap (fn fname) (0 0 main 0 N))`.
// local
fn xav_a64_r191g_v2_xstr_dump(fname: String, insts: Vec<Val>, adr_idx: i64) -> Vec<Val> {
    let n = xav_list_len(insts);
    vec![
        sym("xa-air-a64-mir-dump-v2"),
        "a64-test",
        None,
        vec![
            sym("air-module"),
            sym("m"),
            vec![sym("data"), sym("str_0"), sym("string"), "hello"],
            vec![
                sym("func"),
                string_to_symbol(fname),
                vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs")],
                vec![
                    sym("block"),
                    sym("b0"),
                    vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
                    vec![sym("="), vec![sym("v0"), sym("val")], vec![sym("h.const"), vec![sym("data"), sym("str_0")]]],
                    vec![sym("ret"), sym("v0")]
                ]
            ]
        ],
        vec![
            vec![
                fname,
                0,
                32,
                true,
                insts,
                None,
                vec![
                    sym("ev"),
                    1,
                    vec![
                        sym("csp-v1"),
                        0,
                        -1,
                        vec![
                            sym("imap"),
                            vec![sym("fn"), string_to_symbol(fname)],
                            vec![0, 0, sym("main"), 0, al_wrap((n - 1))],
                            vec![0, 1, sym("main"), al_wrap((n - 1)), n]
                        ],
                        vec![sym("def")],
                        vec![sym("use")],
                        vec![sym("calls")]
                    ],
                    vec![
                        sym("tier2-v1"),
                        vec![
                            sym("sig"),
                            vec![sym("params"), sym("val"), sym("val")],
                            vec![sym("rets"), sym("val")],
                            sym("legacy")
                        ],
                        vec![sym("layout"), vec![0, sym("val"), sym("gpr"), 0], vec![1, sym("val"), sym("gpr"), 1]],
                        0,
                        0,
                        vec![sym("entry-copy"), 0, 0],
                        vec![sym("calls")]
                    ]
                ]
            ]
        ]
    ]
}

/// Negative AArch64 fixtures (R191g MED-1..MED-3): bounded RO literal OOB/v1/launder, stale marker clobbers, self-recursion.
pub fn xav_a64_neg_r191g_cases_a() -> Vec<Val> {
    vec![
        vec![
            "a64-neg-r191g-med1-v2-oob-rb",
            true,
            xav_a64_r191g_v2_xstr_dump("xfn_g1a", vec![
                vec![sym("lbl"), "xfn_g1a"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("adr-lbl-add"), 0, "xstr_0", 2],
                vec![sym("add-i"), 0, 0, 14],
                vec![sym("cmp-i"), 1, 6],
                vec![sym("bcond"), "cs", ".Le"],
                vec![sym("ldr-rb"), 2, 0, 1, 0],
                vec![sym("movz"), 5, 7, 0],
                vec![sym("stur-x"), 5, 2, 0],
                vec![sym("lbl"), ".Le"],
                vec![sym("movz"), 0, 7, 0],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ], 3),
            "forbidden store through static code/data label address x2"
        ],
        vec![
            "a64-neg-r191g-med1-v2-oob-ldrd",
            true,
            xav_a64_r191g_v2_xstr_dump("xfn_g1b", vec![
                vec![sym("lbl"), "xfn_g1b"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("adr-lbl-add"), 0, "xstr_0", 2],
                vec![sym("add-i"), 0, 0, 14],
                vec![sym("ldr-d"), 0, 0, 0],
                vec![sym("fmov-xd"), 2, 0],
                vec![sym("movz"), 5, 7, 0],
                vec![sym("stur-x"), 5, 2, 0],
                vec![sym("movz"), 0, 7, 0],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ], 3),
            "forbidden store through static code/data label address x2"
        ],
        vec![
            "a64-neg-r191g-med1-v2-oob-ldrrx",
            true,
            xav_a64_r191g_v2_xstr_dump("xfn_g1c", vec![
                vec![sym("lbl"), "xfn_g1c"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("adr-lbl-add"), 0, "xstr_0", 2],
                vec![sym("add-i"), 0, 0, 14],
                vec![sym("movz"), 2, 4000, 0],
                vec![sym("ldr-rx"), 1, 0, 2, 0],
                vec![sym("movz"), 5, 7, 0],
                vec![sym("stur-x"), 5, 1, -2],
                vec![sym("movz"), 0, 7, 0],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ], 3),
            "forbidden store through static code/data label address x1"
        ],
        vec![
            "a64-neg-r191g-med1-v1-u1-ldrd",
            true,
            xav_a64_dump(
                "xfn_g1d",
                vec![
                    vec![sym("lbl"), "xfn_g1d"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                    vec![sym("add-i"), 0, 0, 14],
                    vec![sym("ldr-d"), 0, 0, 4000],
                    vec![sym("fmov-xd"), 1, 0],
                    vec![sym("movz"), 5, 7, 0],
                    vec![sym("stur-x"), 5, 1, -2],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("mov-rr"), 31, 29],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x1"
        ],
        vec![
            "a64-neg-r191g-med1-v1-u2-ldrrx",
            true,
            xav_a64_dump(
                "xfn_g1e",
                vec![
                    vec![sym("lbl"), "xfn_g1e"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                    vec![sym("add-i"), 0, 0, 14],
                    vec![sym("movz"), 2, 4000, 0],
                    vec![sym("ldr-rx"), 1, 0, 2, 0],
                    vec![sym("movz"), 5, 7, 0],
                    vec![sym("stur-x"), 5, 1, -2],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("mov-rr"), 31, 29],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x1"
        ],
        vec![
            "a64-neg-r191g-med1-v1-u3-callee",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_g1f",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_g1f"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_g1fc"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_g1fc",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_g1fc"],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("add-i"), 1, 1, 14],
                            vec![sym("movz"), 2, 4000, 0],
                            vec![sym("ldr-rx"), 0, 1, 2, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191g-med2-sp-clobber",
            true,
            xav_a64_dump(
                "xfn_g2a",
                vec![
                    vec![sym("lbl"), "xfn_g2a"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("sub-i"), 31, 31, 32],
                    vec![sym("adr-lbl"), 1, "xba_dfk_3"],
                    vec![sym("stur-x"), 1, 29, -16],
                    vec![sym("adr-lbl-add"), 2, "xstr_9", 2],
                    vec![sym("stur-x"), 2, 31, 16],
                    vec![sym("ldur-x"), 1, 29, -16],
                    vec![sym("ldr-d"), 0, 1, 0],
                    vec![sym("fmov-xd"), 3, 0],
                    vec![sym("movz"), 5, 7, 0],
                    vec![sym("stur-x"), 5, 3, -2],
                    vec![sym("add-i"), 31, 31, 32],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("mov-rr"), 31, 29],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x3"
        ],
        vec![
            "a64-neg-r191g-med2-stp-sp-clobber",
            true,
            xav_a64_dump(
                "xfn_g2b",
                vec![
                    vec![sym("lbl"), "xfn_g2b"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("sub-i"), 31, 31, 32],
                    vec![sym("adr-lbl"), 1, "xba_dfk_3"],
                    vec![sym("stur-x"), 1, 29, -16],
                    vec![sym("adr-lbl-add"), 2, "xstr_9", 2],
                    vec![sym("stp-off"), 2, 2, 31, 2],
                    vec![sym("ldur-x"), 1, 29, -16],
                    vec![sym("ldr-d"), 0, 1, 0],
                    vec![sym("fmov-xd"), 3, 0],
                    vec![sym("movz"), 5, 7, 0],
                    vec![sym("stur-x"), 5, 3, -2],
                    vec![sym("add-i"), 31, 31, 32],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("mov-rr"), 31, 29],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x3"
        ],
        vec![
            "a64-neg-r191g-med2-unaligned-clobber",
            true,
            xav_a64_dump(
                "xfn_g2c",
                vec![
                    vec![sym("lbl"), "xfn_g2c"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("sub-i"), 31, 31, 32],
                    vec![sym("adr-lbl"), 1, "xba_dfk_3"],
                    vec![sym("stur-x"), 1, 29, -16],
                    vec![sym("adr-lbl-add"), 2, "xstr_9", 2],
                    vec![sym("stur-x"), 2, 29, -20],
                    vec![sym("ldur-x"), 1, 29, -16],
                    vec![sym("ldr-d"), 0, 1, 0],
                    vec![sym("fmov-xd"), 3, 0],
                    vec![sym("movz"), 5, 7, 0],
                    vec![sym("stur-x"), 5, 3, -2],
                    vec![sym("add-i"), 31, 31, 32],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("mov-rr"), 31, 29],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x3"
        ],
        vec![
            "a64-neg-r191g-med2-fp-store-clobber",
            true,
            xav_a64_dump(
                "xfn_g2d",
                vec![
                    vec![sym("lbl"), "xfn_g2d"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("sub-i"), 31, 31, 32],
                    vec![sym("adr-lbl"), 1, "xba_dfk_3"],
                    vec![sym("stur-x"), 1, 29, -16],
                    vec![sym("adr-lbl-add"), 2, "xstr_9", 2],
                    vec![sym("fmov-dx"), 1, 2],
                    vec![sym("stur-d"), 1, 29, -16],
                    vec![sym("ldur-x"), 1, 29, -16],
                    vec![sym("ldr-d"), 0, 1, 0],
                    vec![sym("fmov-xd"), 3, 0],
                    vec![sym("movz"), 5, 7, 0],
                    vec![sym("stur-x"), 5, 3, -2],
                    vec![sym("add-i"), 31, 31, 32],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("mov-rr"), 31, 29],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x3"
        ],
        vec![
            "a64-neg-r191g-med3-selfrec-ret-w2",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_g3a",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_g3a"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("adr-lbl-add"), 2, "xstr_7", 2],
                            vec![sym("movz"), 1, 1, 0],
                            vec![sym("bl"), "xfn_g3af"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_g3af",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_g3af"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("cbz"), 1, ".Lb"],
                            vec![sym("mov-rr"), 0, 2],
                            vec![sym("movz"), 1, 0, 0],
                            vec![sym("bl"), "xfn_g3af"],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")],
                            vec![sym("lbl"), ".Lb"],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191g-med3-selfrec-sink-w4",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_g3b",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_g3b"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("adr-lbl-add"), 2, "xstr_7", 2],
                            vec![sym("movz"), 1, 1, 0],
                            vec![sym("movz"), 3, 1, 0],
                            vec![sym("bl"), "xfn_g3bf"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_g3bf",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_g3bf"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("cbz"), 1, ".Lb"],
                            vec![sym("mov-rr"), 0, 2],
                            vec![sym("movz"), 1, 0, 0],
                            vec![sym("bl"), "xfn_g3bf"],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")],
                            vec![sym("lbl"), ".Lb"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("cbz"), 3, ".Lc"],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("lbl"), ".Lc"],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x2 to xfn_g3bf (stores through parameter)"
        ]
    ]
}

/// Negative AArch64 fixtures (R191g MED-4 + LOW-1): rt_b_funcall writing closure, X02/X03/X05/X06/X08/X09/X10/X11/X13 pins.
pub fn xav_a64_neg_r191g_cases_b() -> Vec<Val> {
    let x03_fn = append(
        vec![
            vec![sym("lbl"), "xfn_gx03f"],
            vec![sym("stp-pre"), 29, 30, 31, -2],
            vec![sym("mov-rr"), 29, 31],
            vec![sym("sub-i"), 31, 31, 3216]
        ],
        append(
            xav_a64_r191g_shift_init(400, vec![vec![sym("movz"), 2, 401, 0], vec![sym("lbl"), ".Lloop"]]),
            xav_a64_r191g_shift_body(0, 400, vec![
                vec![sym("str-x"), 0, 31, 0],
                vec![sym("sub-i"), 2, 2, 1],
                vec![sym("cbnz"), 2, ".Lloop"],
                vec![sym("ldr-x"), 0, 31, 3200],
                vec![sym("add-i"), 31, 31, 3216],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ])
        )
    );
    vec![
        vec![
            "a64-neg-r191g-med4-funcall-wr",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_g4w",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_g4w"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_g4n",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_g4n"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 32],
                            vec![sym("adr-lbl"), 0, "xfn_g4w"],
                            vec![sym("movz"), 1, 1, 0],
                            vec![sym("movz"), 2, 0, 0],
                            vec![sym("movz"), 3, 0, 0],
                            vec![sym("bl"), "rt_alloc_clo"],
                            vec![sym("stur-x"), 0, 29, -16],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("stur-x"), 1, 29, -8],
                            vec![sym("movz"), 0, 2, 0],
                            vec![sym("sub-i"), 1, 29, 16],
                            vec![sym("bl"), "rt_b_funcall"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("add-i"), 31, 31, 32],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address in staged arguments to rt_b_funcall (stores through parameter)"
        ],
        vec![
            "a64-neg-r191g-low1-x02b-icall",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_gx02h",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_gx02h"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl"), 0, "xfn_gx02w"],
                            vec![sym("movz"), 1, 1, 0],
                            vec![sym("movz"), 2, 0, 0],
                            vec![sym("movz"), 3, 0, 0],
                            vec![sym("bl"), "rt_alloc_clo"],
                            vec![sym("bl"), "xfn_gx02k"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_gx02k",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_gx02k"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("and-bm"), 17, 0, 0, 2],
                            vec![sym("cmp-i"), 17, 4],
                            vec![sym("bcond"), "ne", ".Lx"],
                            vec![sym("ldur-x"), 17, 0, 12],
                            vec![sym("cmp-i"), 17, 1],
                            vec![sym("bcond"), "ne", ".Lx"],
                            vec![sym("mov-rr"), 9, 0],
                            vec![sym("ldur-x"), 16, 0, 4],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("blr"), 16],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")],
                            vec![sym("lbl"), ".Lx"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_gx02w",
                        0,
                        32,
                        true,
                        vec![vec![sym("lbl"), "xfn_gx02w"], vec![sym("adr-lbl-add"), 0, "xstr_7", 2], vec![sym("ret")]]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191g-low1-x03-fuel",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_gx03h",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_gx03h"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                            vec![sym("bl"), "xfn_gx03f"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec!["xfn_gx03f", 0, 32, true, x03_fn]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_gx03f (stores through parameter)"
        ],
        vec![
            "a64-neg-r191g-low1-x05-cmpr",
            true,
            xav_a64_dump(
                "xfn_gx05",
                vec![
                    vec![sym("lbl"), "xfn_gx05"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("movz"), 1, 5, 0],
                    vec![sym("movz"), 2, 5, 0],
                    vec![sym("cmp-r"), 1, 2],
                    vec![sym("bcond"), "eq", ".La"],
                    vec![sym("b"), ".Le"],
                    vec![sym("lbl"), ".La"],
                    vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                    vec![sym("movz"), 5, 7, 0],
                    vec![sym("stur-x"), 5, 0, -2],
                    vec![sym("lbl"), ".Le"],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("mov-rr"), 31, 29],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191g-low1-x06-disc",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_gx06",
                        0,
                        32,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_gx06"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_gx06a"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("movz"), 16, 7, 0],
                            vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                            vec![sym("csel"), 1, 1, 16, "gt"],
                            vec![sym("adr-lbl-add"), 1, "xstr_9", 2],
                            vec![sym("movz"), 16, 101, 0],
                            vec![sym("cmp-r"), 0, 16],
                            vec![sym("bcond"), "ne", ".Le"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 1, 8],
                            vec![sym("lbl"), ".Le"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_gx06a",
                        0,
                        16,
                        None,
                        vec![
                            vec![sym("lbl"), "xfn_gx06a"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("cbz"), 0, ".Lerr"],
                            vec![sym("movz"), 0, 101, 0],
                            vec![sym("movz"), 1, 16, 0],
                            vec![sym("movz"), 16, 2, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("ldr-x"), 16, 29, 0],
                            vec![sym("str-x"), 16, 28, 224],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")],
                            vec![sym("lbl"), ".Lerr"],
                            vec![sym("movz"), 0, 100, 0],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("movz"), 16, 2, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("ldr-x"), 16, 29, 0],
                            vec![sym("str-x"), 16, 28, 224],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x1"
        ],
        vec![
            "a64-neg-r191g-low1-x08b-andbm",
            true,
            xav_a64_dump(
                "xfn_gx08",
                vec![
                    vec![sym("lbl"), "xfn_gx08"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                    vec![sym("and-bm"), 1, 0, 48, 7],
                    vec![sym("movz"), 5, 7, 0],
                    vec![sym("stur-x"), 5, 1, 0],
                    vec![sym("movz"), 0, 7, 0],
                    vec![sym("mov-rr"), 31, 29],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x1"
        ],
        vec![
            "a64-neg-r191g-low1-x09-sum-andbm",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_gx09",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_gx09"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                            vec![sym("bl"), "xfn_gx09c"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, 0],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_gx09c",
                        0,
                        32,
                        true,
                        vec![vec![sym("lbl"), "xfn_gx09c"], vec![sym("and-bm"), 0, 0, 48, 7], vec![sym("ret")]]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191g-low1-x10-sclo-air",
            true,
            vec![
                sym("xa-air-a64-mir-dump-v2"),
                "a64-test",
                None,
                vec![
                    sym("air-module"),
                    sym("m"),
                    vec![
                        sym("func"),
                        sym("xfn_gx10w"),
                        vec![vec![sym("a"), sym("val")]],
                        sym("->"),
                        vec![sym("val")],
                        vec![sym("attrs")],
                        vec![
                            sym("block"),
                            sym("b0"),
                            vec![vec![sym("a"), sym("val")]],
                            vec![sym("="), vec![sym("v0"), sym("val")], vec![sym("h.const"), 7]],
                            vec![sym("ret"), sym("v0")]
                        ]
                    ],
                    vec![
                        sym("func"),
                        sym("xfn_gx10"),
                        vec![vec![sym("a"), sym("val")]],
                        sym("->"),
                        vec![sym("val")],
                        vec![sym("attrs")],
                        vec![
                            sym("block"),
                            sym("b0"),
                            vec![vec![sym("a"), sym("val")]],
                            vec![sym("="), vec![sym("v0"), sym("val")], vec![sym("h.const"), 7]],
                            vec![sym("ret"), sym("v0")]
                        ]
                    ]
                ],
                vec![
                    vec![
                        "xfn_gx10w",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_gx10w"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ret")]
                        ],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![
                                sym("csp-v1"),
                                0,
                                -1,
                                vec![
                                    sym("imap"),
                                    vec![sym("fn"), sym("xfn_gx10w")],
                                    vec![0, 0, sym("main"), 0, 4],
                                    vec![0, 1, sym("main"), 4, 5]
                                ],
                                vec![sym("def")],
                                vec![sym("use")],
                                vec![sym("calls")]
                            ],
                            vec![
                                sym("tier2-v1"),
                                vec![sym("sig"), vec![sym("params"), sym("val")], vec![sym("rets"), sym("val")], sym("legacy")],
                                vec![sym("layout"), vec![0, sym("val"), sym("gpr"), 0]],
                                0,
                                0,
                                vec![sym("entry-copy"), 0, 0],
                                vec![sym("calls")]
                            ]
                        ]
                    ],
                    vec![
                        "xfn_gx10",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_gx10"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 32],
                            vec![sym("adr-lbl-add"), 0, "xclo_gx10w", 4],
                            vec![sym("stur-x"), 0, 29, -16],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("stur-x"), 1, 29, -8],
                            vec![sym("movz"), 0, 2, 0],
                            vec![sym("sub-i"), 1, 29, 16],
                            vec![sym("bl"), "rt_b_funcall"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("add-i"), 31, 31, 32],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![
                                sym("csp-v1"),
                                0,
                                4,
                                vec![
                                    sym("imap"),
                                    vec![sym("fn"), sym("xfn_gx10")],
                                    vec![0, 0, sym("main"), 0, 15],
                                    vec![0, 1, sym("main"), 15, 16]
                                ],
                                vec![sym("def")],
                                vec![sym("use")],
                                vec![sym("calls"), vec![10, vec![sym("call"), "rt_b_funcall"], 0]]
                            ],
                            vec![
                                sym("tier2-v1"),
                                vec![sym("sig"), vec![sym("params"), sym("val")], vec![sym("rets"), sym("val")], sym("legacy")],
                                vec![sym("layout"), vec![0, sym("val"), sym("gpr"), 0]],
                                0,
                                0,
                                vec![sym("entry-copy"), 0, 0],
                                vec![sym("calls")]
                            ]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address in staged arguments to rt_b_funcall (stores through parameter)"
        ],
        vec![
            "a64-neg-r191g-low1-x11-xstr-idx",
            true,
            xav_a64_r191g_v2_xstr_dump("xfn_gx11", vec![
                vec![sym("lbl"), "xfn_gx11"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("adr-lbl-add"), 0, "xstr_0", 2],
                vec![sym("add-i"), 0, 0, 14],
                vec![sym("adr-lbl-add"), 3, "xstr_9", 2],
                vec![sym("sub-r"), 2, 3, 0],
                vec![sym("cmp-i"), 2, 5],
                vec![sym("bcond"), "cs", ".Le"],
                vec![sym("ldr-rb"), 1, 0, 2, 0],
                vec![sym("movz"), 5, 7, 0],
                vec![sym("stur-x"), 5, 1, -2],
                vec![sym("lbl"), ".Le"],
                vec![sym("movz"), 0, 7, 0],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ], 3),
            "forbidden store through static code/data label address x1"
        ],
        vec![
            "a64-neg-r191g-low1-x13-non-t5trap",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_gx13",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_gx13"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("and-bm"), 17, 0, 0, 2],
                            vec![sym("cmp-i"), 17, 4],
                            vec![sym("bcond"), "ne", ".Lf"],
                            vec![sym("ldur-x"), 17, 0, 12],
                            vec![sym("cmp-i"), 17, 0],
                            vec![sym("bcond"), "ne", ".Lf"],
                            vec![sym("mov-rr"), 9, 0],
                            vec![sym("ldur-x"), 16, 9, 4],
                            vec![sym("blr"), 16],
                            vec![sym("bl"), "xfn_gx13p"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, -2],
                            vec![sym("lbl"), ".Lf"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec!["xfn_gx13p", 0, 32, true, vec![vec![sym("lbl"), "xfn_gx13p"], vec![sym("ret")]]],
                    vec![
                        "xfn_gx13a",
                        0,
                        32,
                        true,
                        vec![vec![sym("lbl"), "xfn_gx13a"], vec![sym("adr-lbl-add"), 0, "xstr_7", 2], vec![sym("ret")]]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ]
    ]
}

/// Positive AArch64 fixtures (R191g MED-1 + MED-4): bounded `-v2` `xstr_*` read-only load and clean `rt_b_funcall` closure.
pub fn xav_a64_r191g_pos_cases() -> Vec<Val> {
    vec![
        vec![
            "a64-pos-r191g-med1-v2-inbounds",
            true,
            xav_a64_r191g_v2_xstr_dump("xfn_gp1", vec![
                vec![sym("lbl"), "xfn_gp1"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("adr-lbl-add"), 0, "xstr_0", 2],
                vec![sym("add-i"), 0, 0, 14],
                vec![sym("cmp-i"), 1, 5],
                vec![sym("bcond"), "cs", ".Le"],
                vec![sym("ldr-rb"), 2, 0, 1, 0],
                vec![sym("movz"), 5, 7, 0],
                vec![sym("stur-x"), 5, 2, 0],
                vec![sym("lbl"), ".Le"],
                vec![sym("movz"), 0, 7, 0],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ], 3)
        ],
        vec![
            "a64-pos-r191g-med4-funcall-clean",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_g4c",
                        0,
                        32,
                        true,
                        vec![vec![sym("lbl"), "xfn_g4c"], vec![sym("movz"), 0, 7, 0], vec![sym("ret")]]
                    ],
                    vec![
                        "xfn_g4p",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_g4p"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 32],
                            vec![sym("adr-lbl"), 0, "xfn_g4c"],
                            vec![sym("movz"), 1, 1, 0],
                            vec![sym("movz"), 2, 0, 0],
                            vec![sym("movz"), 3, 0, 0],
                            vec![sym("bl"), "rt_alloc_clo"],
                            vec![sym("stur-x"), 0, 29, -16],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("stur-x"), 1, 29, -8],
                            vec![sym("movz"), 0, 2, 0],
                            vec![sym("sub-i"), 1, 29, 16],
                            vec![sym("bl"), "rt_b_funcall"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("add-i"), 31, 31, 32],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Build one CRIT-1 atomic/exclusive store-through-static-label negative fixture for `st-ins`.
// local
fn xav_a64_r191h_atomic_neg(tag: String, fname: String, st_ins: Vec<Val>) -> Vec<Val> {
    vec![
        tag,
        true,
        xav_a64_dump(
            fname,
            vec![
                vec![sym("lbl"), fname],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("adr-lbl-add"), 3, "xstr_7", 2],
                vec![sym("movz"), 1, 0, 0],
                vec![sym("movz"), 2, 5, 0],
                st_ins,
                vec![sym("movz"), 0, 7, 0],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]
        ),
        "forbidden store through static code/data label address x3"
    ]
}

/// Build a `-v2` AIR-backed dump whose AIR-L module holds `(data str_0 string s)` for a single function.
// local
fn xav_a64_r191h_v2_str_dump(fname: String, s: String, insts: Vec<Val>) -> Vec<Val> {
    let n = xav_list_len(insts);
    vec![
        sym("xa-air-a64-mir-dump-v2"),
        "a64-test",
        None,
        vec![
            sym("air-module"),
            sym("m"),
            vec![sym("data"), sym("str_0"), sym("string"), s],
            vec![
                sym("func"),
                string_to_symbol(fname),
                vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs")],
                vec![
                    sym("block"),
                    sym("b0"),
                    vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
                    vec![sym("="), vec![sym("v0"), sym("val")], vec![sym("h.const"), vec![sym("data"), sym("str_0")]]],
                    vec![sym("ret"), sym("v0")]
                ]
            ]
        ],
        vec![
            vec![
                fname,
                0,
                32,
                true,
                insts,
                None,
                vec![
                    sym("ev"),
                    1,
                    vec![
                        sym("csp-v1"),
                        0,
                        -1,
                        vec![
                            sym("imap"),
                            vec![sym("fn"), string_to_symbol(fname)],
                            vec![0, 0, sym("main"), 0, al_wrap((n - 1))],
                            vec![0, 1, sym("main"), al_wrap((n - 1)), n]
                        ],
                        vec![sym("def")],
                        vec![sym("use")],
                        vec![sym("calls")]
                    ],
                    vec![
                        sym("tier2-v1"),
                        vec![
                            sym("sig"),
                            vec![sym("params"), sym("val"), sym("val")],
                            vec![sym("rets"), sym("val")],
                            sym("legacy")
                        ],
                        vec![sym("layout"), vec![0, sym("val"), sym("gpr"), 0], vec![1, sym("val"), sym("gpr"), 1]],
                        0,
                        0,
                        vec![sym("entry-copy"), 0, 0],
                        vec![sym("calls")]
                    ]
                ]
            ]
        ]
    ]
}

/// Negative AArch64 fixtures (R191h CRIT-1): all 12 atomic and exclusive store opcodes through a static data label.
pub fn xav_a64_neg_r191h_cases_a() -> Vec<Val> {
    vec![
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-casal-h", "xfn_h1c1", vec![sym("casal-h"), 1, 2, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-casal-b", "xfn_h1c2", vec![sym("casal-b"), 1, 2, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-ldaddal-w", "xfn_h1c3", vec![sym("ldaddal-w"), 2, 1, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-ldaddal-h", "xfn_h1c4", vec![sym("ldaddal-h"), 2, 1, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-ldaddal-b", "xfn_h1c5", vec![sym("ldaddal-b"), 2, 1, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-swpal-w", "xfn_h1c6", vec![sym("swpal-w"), 2, 1, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-swpal-h", "xfn_h1c7", vec![sym("swpal-h"), 2, 1, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-swpal-b", "xfn_h1c8", vec![sym("swpal-b"), 2, 1, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-ldsetal-w", "xfn_h1c9", vec![sym("ldsetal-w"), 2, 1, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-ldclral-w", "xfn_h1c10", vec![sym("ldclral-w"), 2, 1, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-stlxr-h", "xfn_h1c11", vec![sym("stlxr-h"), 1, 2, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-stlxr-b", "xfn_h1c12", vec![sym("stlxr-b"), 1, 2, 3])
    ]
}

/// Negative AArch64 fixtures (R191h MED-1, MED-2, LOW-1, LOW-2, LOW-3): self-add bounds, x1 tag5/nt5, wr-vec, 6 unpinned guards.
pub fn xav_a64_neg_r191h_cases_b() -> Vec<Val> {
    vec![
        vec![
            "a64-neg-r191h-med1-selfadd-e2",
            true,
            xav_a64_r191h_v2_str_dump("xfn_he2", "hello world!", vec![
                vec![sym("lbl"), "xfn_he2"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("adr-lbl-add"), 0, "xstr_0", 2],
                vec![sym("add-i"), 0, 0, 14],
                vec![sym("and-bm"), 1, 1, 0, 7],
                vec![sym("add-i"), 1, 1, 4000],
                vec![sym("cmp-i"), 1, 4003],
                vec![sym("bcond"), "cs", ".Le"],
                vec![sym("ldr-rx"), 2, 0, 1, 0],
                vec![sym("movz"), 5, 7, 0],
                vec![sym("stur-x"), 5, 2, 0],
                vec![sym("lbl"), ".Le"],
                vec![sym("movz"), 0, 7, 0],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        vec![
            "a64-neg-r191h-med1-selfadd-sum-e3",
            true,
            vec![
                sym("xa-air-a64-mir-dump-v2"),
                "a64-test",
                None,
                vec![
                    sym("air-module"),
                    sym("m"),
                    vec![sym("data"), sym("str_0"), sym("string"), "hello world!"],
                    vec![
                        sym("func"),
                        sym("xfn_he3h"),
                        vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
                        sym("->"),
                        vec![sym("val")],
                        vec![sym("attrs")],
                        vec![
                            sym("block"),
                            sym("b0"),
                            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
                            vec![sym("="), vec![sym("v0"), sym("val")], vec![sym("h.const"), 9]],
                            vec![
                                sym("="),
                                vec![sym("v1"), sym("val")],
                                vec![sym("call"), vec![sym("sym"), sym("xfn_he3g")], sym("v0"), sym("v0")]
                            ],
                            vec![sym("ret"), sym("v1")]
                        ]
                    ],
                    vec![
                        sym("func"),
                        sym("xfn_he3g"),
                        vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
                        sym("->"),
                        vec![sym("val")],
                        vec![sym("attrs")],
                        vec![
                            sym("block"),
                            sym("b0"),
                            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
                            vec![sym("="), vec![sym("v0"), sym("val")], vec![sym("h.const"), vec![sym("data"), sym("str_0")]]],
                            vec![sym("ret"), sym("v0")]
                        ]
                    ]
                ],
                vec![
                    vec![
                        "xfn_he3h",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_he3h"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 1, 9, 0],
                            vec![sym("bl"), "xfn_he3g"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, 0],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![
                                sym("csp-v1"),
                                0,
                                -1,
                                vec![
                                    sym("imap"),
                                    vec![sym("fn"), sym("xfn_he3h")],
                                    vec![0, 0, sym("main"), 0, 4],
                                    vec![0, 1, sym("main"), 4, 5],
                                    vec![0, 2, sym("main"), 5, 11]
                                ],
                                vec![sym("def")],
                                vec![sym("use")],
                                vec![sym("calls"), vec![4, vec![sym("air"), 0, 1, sym("main")], 0]]
                            ],
                            vec![
                                sym("tier2-v1"),
                                vec![
                                    sym("sig"),
                                    vec![sym("params"), sym("val"), sym("val")],
                                    vec![sym("rets"), sym("val")],
                                    sym("legacy")
                                ],
                                vec![sym("layout"), vec![0, sym("val"), sym("gpr"), 0], vec![1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                vec![sym("entry-copy"), 0, 0],
                                vec![sym("calls")]
                            ]
                        ]
                    ],
                    vec![
                        "xfn_he3g",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_he3g"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl-add"), 0, "xstr_0", 2],
                            vec![sym("add-i"), 0, 0, 14],
                            vec![sym("and-bm"), 1, 1, 0, 7],
                            vec![sym("add-i"), 1, 1, 4000],
                            vec![sym("cmp-i"), 1, 4003],
                            vec![sym("bcond"), "cs", ".Lz"],
                            vec![sym("ldr-rx"), 0, 0, 1, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")],
                            vec![sym("lbl"), ".Lz"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![
                                sym("csp-v1"),
                                0,
                                -1,
                                vec![
                                    sym("imap"),
                                    vec![sym("fn"), sym("xfn_he3g")],
                                    vec![0, 0, sym("main"), 0, 17],
                                    vec![0, 1, sym("main"), 17, 18]
                                ],
                                vec![sym("def")],
                                vec![sym("use")],
                                vec![sym("calls")]
                            ],
                            vec![
                                sym("tier2-v1"),
                                vec![
                                    sym("sig"),
                                    vec![sym("params"), sym("val"), sym("val")],
                                    vec![sym("rets"), sym("val")],
                                    sym("legacy")
                                ],
                                vec![sym("layout"), vec![0, sym("val"), sym("gpr"), 0], vec![1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                vec![sym("entry-copy"), 0, 0],
                                vec![sym("calls")]
                            ]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-r191h-med2-x1-tag5-t3",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_ht3h",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_ht3h"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_ht3g"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("movz"), 16, 7, 0],
                            vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                            vec![sym("csel"), 1, 1, 16, "gt"],
                            vec![sym("and-bm"), 9, 1, 0, 2],
                            vec![sym("cmp-i"), 9, 5],
                            vec![sym("bcond"), "ne", ".Lskip"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 1, 3],
                            vec![sym("lbl"), ".Lskip"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_ht3g",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_ht3g"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 5],
                            vec![sym("movz"), 2, 7, 0],
                            vec![sym("movz"), 3, 7, 0],
                            vec![sym("movz"), 4, 7, 0],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("movz"), 6, 7, 0],
                            vec![sym("movz"), 7, 7, 0],
                            vec![sym("movz"), 16, 8, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("str-x"), 29, 28, 224],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x1"
        ],
        vec![
            "a64-neg-r191h-low1-x1-nt5-t1",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_ht1h",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_ht1h"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_ht1g"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("movz"), 16, 7, 0],
                            vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                            vec![sym("csel"), 1, 1, 16, "gt"],
                            vec![sym("and-bm"), 9, 1, 0, 2],
                            vec![sym("cmp-i"), 9, 5],
                            vec![sym("bcond"), "ne", ".Lskip"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 1, 3],
                            vec![sym("lbl"), ".Lskip"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_ht1g",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_ht1g"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("adr-lbl"), 1, "xfn_ht1g"],
                            vec![sym("add-i"), 1, 1, 5],
                            vec![sym("movz"), 2, 7, 0],
                            vec![sym("movz"), 3, 7, 0],
                            vec![sym("movz"), 4, 7, 0],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("movz"), 6, 7, 0],
                            vec![sym("movz"), 7, 7, 0],
                            vec![sym("movz"), 16, 8, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("str-x"), 29, 28, 224],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x1"
        ],
        vec![
            "a64-neg-r191h-low2-wr-lsl-scaled-d1",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_hd1h",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_hd1h"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("bl"), "xfn_hd1f"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_hd1f",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_hd1f"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 32],
                            vec![sym("stp-off"), 19, 20, 31, 0],
                            vec![sym("mov-rr"), 19, 0],
                            vec![sym("mov-rr"), 20, 1],
                            vec![sym("sub-i"), 0, 19, 5],
                            vec![sym("bl"), "rt_w1d_vec_writable"],
                            vec![sym("cbz"), 0, ".Lno"],
                            vec![sym("ldur-x"), 9, 19, 3],
                            vec![sym("cmp-r-lsl"), 20, 9, 3],
                            vec![sym("bcond"), "cs", ".Lno"],
                            vec![sym("add-i"), 10, 19, 11],
                            vec![sym("movz"), 11, 7, 0],
                            vec![sym("str-rx"), 11, 10, 20, 1],
                            vec![sym("lbl"), ".Lno"],
                            vec![sym("ldp-off"), 19, 20, 31, 0],
                            vec![sym("add-i"), 31, 31, 32],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x1 to xfn_hd1f (stores through parameter)"
        ],
        vec![
            "a64-neg-r191h-low2-wr-ubfm-scaled-d1c",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_hd1ch",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_hd1ch"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("bl"), "xfn_hd1cf"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_hd1cf",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_hd1cf"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 32],
                            vec![sym("stp-off"), 19, 20, 31, 0],
                            vec![sym("mov-rr"), 19, 0],
                            vec![sym("mov-rr"), 20, 1],
                            vec![sym("sub-i"), 0, 19, 5],
                            vec![sym("bl"), "rt_w1d_vec_writable"],
                            vec![sym("cbz"), 0, ".Lno"],
                            vec![sym("ldur-x"), 9, 19, 3],
                            vec![sym("ubfm"), 12, 9, 61, 60],
                            vec![sym("cmp-r"), 20, 12],
                            vec![sym("bcond"), "cs", ".Lno"],
                            vec![sym("add-i"), 10, 19, 11],
                            vec![sym("movz"), 11, 7, 0],
                            vec![sym("str-rx"), 11, 10, 20, 1],
                            vec![sym("lbl"), ".Lno"],
                            vec![sym("ldp-off"), 19, 20, 31, 0],
                            vec![sym("add-i"), 31, 31, 32],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x1 to xfn_hd1cf (stores through parameter)"
        ],
        vec![
            "a64-neg-r191h-low2-wr-stale-v-d2",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_hd2h",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_hd2h"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("adr-lbl-add"), 2, "xstr_7", 2],
                            vec![sym("bl"), "xfn_hd2f"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_hd2f",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_hd2f"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 32],
                            vec![sym("stp-off"), 19, 20, 31, 0],
                            vec![sym("stp-off"), 21, 22, 31, 2],
                            vec![sym("mov-rr"), 19, 0],
                            vec![sym("mov-rr"), 20, 1],
                            vec![sym("mov-rr"), 21, 2],
                            vec![sym("sub-i"), 0, 19, 5],
                            vec![sym("bl"), "rt_w1d_vec_writable"],
                            vec![sym("cbz"), 0, ".Lno"],
                            vec![sym("add-i"), 22, 19, 11],
                            vec![sym("sub-i"), 0, 20, 5],
                            vec![sym("bl"), "rt_w1d_vec_writable"],
                            vec![sym("cbz"), 0, ".Lno"],
                            vec![sym("mov-rr"), 19, 20],
                            vec![sym("ldur-x"), 9, 19, 3],
                            vec![sym("cmp-r"), 21, 9],
                            vec![sym("bcond"), "cs", ".Lno"],
                            vec![sym("movz"), 11, 7, 0],
                            vec![sym("str-rx"), 11, 22, 21, 1],
                            vec![sym("lbl"), ".Lno"],
                            vec![sym("ldp-off"), 19, 20, 31, 0],
                            vec![sym("ldp-off"), 21, 22, 31, 2],
                            vec![sym("add-i"), 31, 31, 32],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x2 to xfn_hd2f (stores through parameter)"
        ],
        vec![
            "a64-neg-r509-wr-fakelen-elem",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_hp2h",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_hp2h"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("bl"), "xfn_hp2f"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_hp2f",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_hp2f"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 32],
                            vec![sym("stp-off"), 19, 20, 31, 0],
                            vec![sym("mov-rr"), 19, 0],
                            vec![sym("mov-rr"), 20, 1],
                            vec![sym("sub-i"), 0, 19, 5],
                            vec![sym("bl"), "rt_w1d_vec_writable"],
                            vec![sym("cbz"), 0, ".Lno"],
                            vec![sym("ldur-x"), 9, 19, 3],
                            vec![sym("cmp-r"), 20, 9],
                            vec![sym("bcond"), "cs", ".Lno"],
                            vec![sym("add-i"), 10, 19, 11],
                            vec![sym("movz"), 11, 7, 0],
                            vec![sym("str-rx"), 11, 10, 20, 1],
                            vec![sym("lbl"), ".Lno"],
                            vec![sym("ldp-off"), 19, 20, 31, 0],
                            vec![sym("add-i"), 31, 31, 32],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x1 to xfn_hp2f (stores through parameter)"
        ],
        vec![
            "a64-neg-r509-wr-fakelen-byte",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_hp3h",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_hp3h"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("bl"), "xfn_hp3f"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_hp3f",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_hp3f"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 32],
                            vec![sym("stp-off"), 19, 20, 31, 0],
                            vec![sym("mov-rr"), 19, 0],
                            vec![sym("mov-rr"), 20, 1],
                            vec![sym("sub-i"), 0, 19, 5],
                            vec![sym("bl"), "rt_w1d_vec_writable"],
                            vec![sym("cbz"), 0, ".Lno"],
                            vec![sym("ldur-x"), 9, 19, 3],
                            vec![sym("cmp-r-lsl"), 20, 9, 3],
                            vec![sym("bcond"), "cs", ".Lno"],
                            vec![sym("add-i"), 10, 19, 11],
                            vec![sym("movz"), 11, 7, 0],
                            vec![sym("str-rx"), 11, 10, 20, 0],
                            vec![sym("lbl"), ".Lno"],
                            vec![sym("ldp-off"), 19, 20, 31, 0],
                            vec![sym("add-i"), 31, 31, 32],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x1 to xfn_hp3f (stores through parameter)"
        ]
    ]
}

/// Negative AArch64 fixtures (R191h LOW-3): pin the 6 remaining guards (MED1a, MED1d, Y01, Y03, Y07, Y09).
pub fn xav_a64_neg_r191h_cases_c() -> Vec<Val> {
    vec![
        vec![
            "a64-neg-r191h-low3-med1a-base-ldurd",
            true,
            xav_a64_r191h_v2_str_dump("xfn_he4", "hello", vec![
                vec![sym("lbl"), "xfn_he4"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("adr-lbl-add"), 0, "xstr_0", 2],
                vec![sym("ldur-d"), 0, 0, 200],
                vec![sym("fmov-xd"), 2, 0],
                vec![sym("movz"), 5, 7, 0],
                vec![sym("stur-x"), 5, 2, 0],
                vec![sym("movz"), 0, 7, 0],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        vec![
            "a64-neg-r191h-low3-med1d-unbnd-ldrrb",
            true,
            xav_a64_r191h_v2_str_dump("xfn_he5", "hello", vec![
                vec![sym("lbl"), "xfn_he5"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("adr-lbl-add"), 0, "xstr_0", 2],
                vec![sym("add-i"), 0, 0, 14],
                vec![sym("ldr-rb"), 2, 0, 1, 0],
                vec![sym("movz"), 5, 7, 0],
                vec![sym("stur-x"), 5, 2, 0],
                vec![sym("movz"), 0, 7, 0],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        vec![
            "a64-neg-r191h-low3-y01-cset-stale",
            true,
            xav_a64_r191h_v2_str_dump("xfn_hy01", "hello", vec![
                vec![sym("lbl"), "xfn_hy01"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("adr-lbl-add"), 0, "xstr_0", 2],
                vec![sym("add-i"), 0, 0, 14],
                vec![sym("cmp-i"), 1, 5],
                vec![sym("cset"), 2, "lo"],
                vec![sym("add-i"), 1, 1, 64],
                vec![sym("cbz"), 2, ".Le"],
                vec![sym("ldr-rb"), 3, 0, 1, 0],
                vec![sym("movz"), 5, 7, 0],
                vec![sym("stur-x"), 5, 3, 0],
                vec![sym("lbl"), ".Le"],
                vec![sym("movz"), 0, 7, 0],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "forbidden store through static code/data label address x3"
        ],
        vec![
            "a64-neg-r191h-low3-y03-wr-nobound",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_hy03h",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_hy03h"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("bl"), "xfn_hy03f"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_hy03f",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_hy03f"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 32],
                            vec![sym("stp-off"), 19, 20, 31, 0],
                            vec![sym("mov-rr"), 19, 0],
                            vec![sym("mov-rr"), 20, 1],
                            vec![sym("sub-i"), 0, 19, 5],
                            vec![sym("bl"), "rt_w1d_vec_writable"],
                            vec![sym("cbz"), 0, ".Lno"],
                            vec![sym("ldur-x"), 9, 19, 3],
                            vec![sym("add-i"), 10, 19, 11],
                            vec![sym("movz"), 11, 7, 0],
                            vec![sym("str-rx"), 11, 10, 20, 1],
                            vec![sym("lbl"), ".Lno"],
                            vec![sym("ldp-off"), 19, 20, 31, 0],
                            vec![sym("add-i"), 31, 31, 32],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x1 to xfn_hy03f (stores through parameter)"
        ],
        vec![
            "a64-neg-r191h-low3-y07-wr-othervec",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_hy07h",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_hy07h"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("adr-lbl-add"), 2, "xstr_7", 2],
                            vec![sym("bl"), "xfn_hy07f"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_hy07f",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_hy07f"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 32],
                            vec![sym("stp-off"), 19, 20, 31, 0],
                            vec![sym("stp-off"), 21, 22, 31, 2],
                            vec![sym("mov-rr"), 19, 0],
                            vec![sym("mov-rr"), 20, 1],
                            vec![sym("mov-rr"), 21, 2],
                            vec![sym("sub-i"), 0, 19, 5],
                            vec![sym("bl"), "rt_w1d_vec_writable"],
                            vec![sym("cbz"), 0, ".Lno"],
                            vec![sym("add-i"), 22, 19, 11],
                            vec![sym("sub-i"), 0, 20, 5],
                            vec![sym("bl"), "rt_w1d_vec_writable"],
                            vec![sym("cbz"), 0, ".Lno"],
                            vec![sym("ldur-x"), 9, 20, 3],
                            vec![sym("cmp-r"), 21, 9],
                            vec![sym("bcond"), "cs", ".Lno"],
                            vec![sym("movz"), 11, 7, 0],
                            vec![sym("str-rx"), 11, 22, 21, 1],
                            vec![sym("lbl"), ".Lno"],
                            vec![sym("ldp-off"), 19, 20, 31, 0],
                            vec![sym("ldp-off"), 21, 22, 31, 2],
                            vec![sym("add-i"), 31, 31, 32],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x2 to xfn_hy07f (stores through parameter)"
        ],
        vec![
            "a64-neg-r191h-low3-y09-pay-step",
            true,
            xav_a64_r191h_v2_str_dump("xfn_hy09", "hello", vec![
                vec![sym("lbl"), "xfn_hy09"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("adr-lbl-add"), 0, "xstr_0", 2],
                vec![sym("add-i"), 0, 0, 14],
                vec![sym("add-i"), 0, 0, 100],
                vec![sym("cmp-i"), 1, 5],
                vec![sym("bcond"), "cs", ".Le"],
                vec![sym("ldr-rb"), 3, 0, 1, 0],
                vec![sym("movz"), 5, 7, 0],
                vec![sym("stur-x"), 5, 3, 0],
                vec![sym("lbl"), ".Le"],
                vec![sym("movz"), 0, 7, 0],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "forbidden store through static code/data label address x3"
        ]
    ]
}

/// Negative AArch64 fixtures (R191i/R191j/R191k): pin R509 MED-2 (`movk` hw=0 clearing `nt5`), 3 LOW-1 meta-step guards
/// (alu2 `t6`, `ldur-x` reload, `ldp-off` reload), 4 MED-1 store-through-param regressions, 2 `.Ltm` soundness pins, and
/// the R536 `393`-join / `.Ltm` soundness pins (appended via `xav-a64-neg-r536-cases`).
pub fn xav_a64_neg_r191i_cases() -> Vec<Val> {
    let x1_caller = vec![
        vec![sym("lbl"), "xfn_ih"],
        vec![sym("stp-pre"), 29, 30, 31, -2],
        vec![sym("mov-rr"), 29, 31],
        vec![sym("str-x"), 31, 28, 224],
        vec![sym("bl"), "xfn_ig"],
        vec![sym("ldp-off"), 17, 16, 28, 27],
        vec![sym("cmp-r"), 16, 29],
        vec![sym("movz"), 16, 7, 0],
        vec![sym("ccmp-i"), 17, 1, 4, "eq"],
        vec![sym("csel"), 1, 1, 16, "gt"],
        vec![sym("and-bm"), 9, 1, 0, 2],
        vec![sym("cmp-i"), 9, 5],
        vec![sym("bcond"), "ne", ".Lskip"],
        vec![sym("movz"), 5, 7, 0],
        vec![sym("stur-x"), 5, 1, 3],
        vec![sym("lbl"), ".Lskip"],
        vec![sym("movz"), 0, 7, 0],
        vec![sym("mov-rr"), 31, 29],
        vec![sym("ldp-post"), 29, 30, 31, 2],
        vec![sym("ret")]
    ];
    let wr_caller = vec![
        vec![sym("lbl"), "xfn_iwh"],
        vec![sym("stp-pre"), 29, 30, 31, -2],
        vec![sym("mov-rr"), 29, 31],
        vec![sym("movz"), 0, 7, 0],
        vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
        vec![sym("bl"), "xfn_iwf"],
        vec![sym("movz"), 0, 7, 0],
        vec![sym("mov-rr"), 31, 29],
        vec![sym("ldp-post"), 29, 30, 31, 2],
        vec![sym("ret")]
    ];
    let ltm_sink = vec![
        vec![sym("lbl"), "xfn_jws"],
        vec![sym("movz"), 5, 7, 0],
        vec![sym("stur-x"), 5, 0, 3],
        vec![sym("movz"), 0, 7, 0],
        vec![sym("ret")]
    ];
    append(
        vec![
            vec![
                "a64-neg-r191i-med2-x1-movk-tag5",
                true,
                vec![
                    sym("xa-air-a64-mir-dump"),
                    "a64-test",
                    None,
                    None,
                    vec![
                        vec!["xfn_ih", 0, 32, true, x1_caller],
                        vec![
                            "xfn_ig",
                            0,
                            32,
                            true,
                            vec![
                                vec![sym("lbl"), "xfn_ig"],
                                vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                                vec![sym("movk"), 1, 5, 0],
                                vec![sym("movz"), 0, 7, 0],
                                vec![sym("movz"), 2, 7, 0],
                                vec![sym("movz"), 3, 7, 0],
                                vec![sym("movz"), 4, 7, 0],
                                vec![sym("movz"), 5, 7, 0],
                                vec![sym("movz"), 6, 7, 0],
                                vec![sym("movz"), 7, 7, 0],
                                vec![sym("movz"), 16, 8, 0],
                                vec![sym("str-x"), 16, 28, 216],
                                vec![sym("str-x"), 29, 28, 224],
                                vec![sym("ret")]
                            ]
                        ]
                    ]
                ],
                "forbidden store through static code/data label address x1"
            ],
            vec![
                "a64-neg-r191i-med2-x0-movk-tag5",
                true,
                vec![
                    sym("xa-air-a64-mir-dump"),
                    "a64-test",
                    None,
                    None,
                    vec![
                        vec![
                            "xfn_ih0",
                            0,
                            32,
                            true,
                            vec![
                                vec![sym("lbl"), "xfn_ih0"],
                                vec![sym("stp-pre"), 29, 30, 31, -2],
                                vec![sym("mov-rr"), 29, 31],
                                vec![sym("bl"), "xfn_ig0"],
                                vec![sym("and-bm"), 9, 0, 0, 2],
                                vec![sym("cmp-i"), 9, 5],
                                vec![sym("bcond"), "ne", ".Lskip"],
                                vec![sym("movz"), 5, 7, 0],
                                vec![sym("stur-x"), 5, 0, 3],
                                vec![sym("lbl"), ".Lskip"],
                                vec![sym("movz"), 0, 7, 0],
                                vec![sym("mov-rr"), 31, 29],
                                vec![sym("ldp-post"), 29, 30, 31, 2],
                                vec![sym("ret")]
                            ]
                        ],
                        vec![
                            "xfn_ig0",
                            0,
                            32,
                            true,
                            vec![
                                vec![sym("lbl"), "xfn_ig0"],
                                vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                                vec![sym("movk"), 0, 5, 0],
                                vec![sym("ret")]
                            ]
                        ]
                    ]
                ],
                "forbidden store through static code/data label address x0"
            ],
            vec![
                "a64-neg-r191i-low1-alu2-t6",
                true,
                vec![
                    sym("xa-air-a64-mir-dump"),
                    "a64-test",
                    None,
                    None,
                    vec![
                        vec!["xfn_ih", 0, 32, true, x1_caller],
                        vec![
                            "xfn_ig",
                            0,
                            32,
                            true,
                            vec![
                                vec![sym("lbl"), "xfn_ig"],
                                vec![sym("movz"), 0, 7, 0],
                                vec![sym("adr-lbl"), 1, "xfn_ig"],
                                vec![sym("adr-lbl-add"), 9, "xstr_7", 5],
                                vec![sym("orr-r"), 1, 9, 31],
                                vec![sym("movz"), 2, 7, 0],
                                vec![sym("movz"), 3, 7, 0],
                                vec![sym("movz"), 4, 7, 0],
                                vec![sym("movz"), 5, 7, 0],
                                vec![sym("movz"), 6, 7, 0],
                                vec![sym("movz"), 7, 7, 0],
                                vec![sym("movz"), 16, 8, 0],
                                vec![sym("str-x"), 16, 28, 216],
                                vec![sym("str-x"), 29, 28, 224],
                                vec![sym("ret")]
                            ]
                        ]
                    ]
                ],
                "forbidden store through static code/data label address x1"
            ],
            vec![
                "a64-neg-r191i-low1-ldx-reload",
                true,
                vec![
                    sym("xa-air-a64-mir-dump"),
                    "a64-test",
                    None,
                    None,
                    vec![
                        vec!["xfn_ih", 0, 32, true, x1_caller],
                        vec![
                            "xfn_ig",
                            0,
                            32,
                            true,
                            vec![
                                vec![sym("lbl"), "xfn_ig"],
                                vec![sym("stp-pre"), 29, 30, 31, -2],
                                vec![sym("mov-rr"), 29, 31],
                                vec![sym("sub-i"), 31, 31, 16],
                                vec![sym("adr-lbl-add"), 9, "xstr_7", 5],
                                vec![sym("stur-x"), 9, 31, 0],
                                vec![sym("adr-lbl"), 1, "xfn_ig"],
                                vec![sym("ldur-x"), 1, 31, 0],
                                vec![sym("add-i"), 31, 31, 16],
                                vec![sym("ldp-post"), 29, 30, 31, 2],
                                vec![sym("movz"), 0, 7, 0],
                                vec![sym("movz"), 2, 7, 0],
                                vec![sym("movz"), 3, 7, 0],
                                vec![sym("movz"), 4, 7, 0],
                                vec![sym("movz"), 5, 7, 0],
                                vec![sym("movz"), 6, 7, 0],
                                vec![sym("movz"), 7, 7, 0],
                                vec![sym("movz"), 16, 8, 0],
                                vec![sym("str-x"), 16, 28, 216],
                                vec![sym("str-x"), 29, 28, 224],
                                vec![sym("ret")]
                            ]
                        ]
                    ]
                ],
                "forbidden store through static code/data label address x1"
            ],
            vec![
                "a64-neg-r191i-low1-ldp-reload",
                true,
                vec![
                    sym("xa-air-a64-mir-dump"),
                    "a64-test",
                    None,
                    None,
                    vec![
                        vec!["xfn_ih", 0, 32, true, x1_caller],
                        vec![
                            "xfn_ig",
                            0,
                            32,
                            true,
                            vec![
                                vec![sym("lbl"), "xfn_ig"],
                                vec![sym("stp-pre"), 29, 30, 31, -2],
                                vec![sym("mov-rr"), 29, 31],
                                vec![sym("sub-i"), 31, 31, 16],
                                vec![sym("adr-lbl-add"), 9, "xstr_7", 5],
                                vec![sym("stp-off"), 9, 9, 31, 0],
                                vec![sym("adr-lbl"), 1, "xfn_ig"],
                                vec![sym("ldp-off"), 1, 2, 31, 0],
                                vec![sym("add-i"), 31, 31, 16],
                                vec![sym("ldp-post"), 29, 30, 31, 2],
                                vec![sym("movz"), 0, 7, 0],
                                vec![sym("movz"), 2, 7, 0],
                                vec![sym("movz"), 3, 7, 0],
                                vec![sym("movz"), 4, 7, 0],
                                vec![sym("movz"), 5, 7, 0],
                                vec![sym("movz"), 6, 7, 0],
                                vec![sym("movz"), 7, 7, 0],
                                vec![sym("movz"), 16, 8, 0],
                                vec![sym("str-x"), 16, 28, 216],
                                vec![sym("str-x"), 29, 28, 224],
                                vec![sym("ret")]
                            ]
                        ]
                    ]
                ],
                "forbidden store through static code/data label address x1"
            ],
            vec![
                "a64-neg-r191i-med1-wr-keyed-len",
                true,
                vec![
                    sym("xa-air-a64-mir-dump"),
                    "a64-test",
                    None,
                    None,
                    vec![
                        vec!["xfn_iwh", 0, 32, true, wr_caller],
                        vec![
                            "xfn_iwf",
                            0,
                            32,
                            true,
                            vec![
                                vec![sym("lbl"), "xfn_iwf"],
                                vec![sym("stp-pre"), 29, 30, 31, -2],
                                vec![sym("mov-rr"), 29, 31],
                                vec![sym("sub-i"), 31, 31, 32],
                                vec![sym("stp-off"), 19, 20, 31, 0],
                                vec![sym("mov-rr"), 19, 0],
                                vec![sym("mov-rr"), 20, 1],
                                vec![sym("sub-i"), 0, 19, 5],
                                vec![sym("bl"), "rt_w1d_vec_writable"],
                                vec![sym("cbz"), 0, ".Lno"],
                                vec![sym("ldur-x"), 9, 19, 3],
                                vec![sym("add-i"), 9, 9, 100],
                                vec![sym("cmp-r"), 20, 9],
                                vec![sym("bcond"), "cs", ".Lno"],
                                vec![sym("add-i"), 10, 19, 11],
                                vec![sym("movz"), 11, 7, 0],
                                vec![sym("str-rx"), 11, 10, 20, 1],
                                vec![sym("lbl"), ".Lno"],
                                vec![sym("ldp-off"), 19, 20, 31, 0],
                                vec![sym("add-i"), 31, 31, 32],
                                vec![sym("movz"), 0, 7, 0],
                                vec![sym("mov-rr"), 31, 29],
                                vec![sym("ldp-post"), 29, 30, 31, 2],
                                vec![sym("ret")]
                            ]
                        ]
                    ]
                ],
                "forbidden static code/data label address passed in x1 to xfn_iwf (stores through parameter)"
            ],
            vec![
                "a64-neg-r191i-med1-wr-lsl-bytelen",
                true,
                vec![
                    sym("xa-air-a64-mir-dump"),
                    "a64-test",
                    None,
                    None,
                    vec![
                        vec!["xfn_iwh", 0, 32, true, wr_caller],
                        vec![
                            "xfn_iwf",
                            0,
                            32,
                            true,
                            vec![
                                vec![sym("lbl"), "xfn_iwf"],
                                vec![sym("stp-pre"), 29, 30, 31, -2],
                                vec![sym("mov-rr"), 29, 31],
                                vec![sym("sub-i"), 31, 31, 32],
                                vec![sym("stp-off"), 19, 20, 31, 0],
                                vec![sym("mov-rr"), 19, 0],
                                vec![sym("mov-rr"), 20, 1],
                                vec![sym("sub-i"), 0, 19, 5],
                                vec![sym("bl"), "rt_w1d_vec_writable"],
                                vec![sym("cbz"), 0, ".Lno"],
                                vec![sym("ldur-x"), 9, 19, 3],
                                vec![sym("ubfm"), 12, 9, 61, 60],
                                vec![sym("cmp-r-lsl"), 20, 12, 3],
                                vec![sym("bcond"), "cs", ".Lno"],
                                vec![sym("add-i"), 10, 19, 11],
                                vec![sym("movz"), 11, 7, 0],
                                vec![sym("str-rx"), 11, 10, 20, 0],
                                vec![sym("lbl"), ".Lno"],
                                vec![sym("ldp-off"), 19, 20, 31, 0],
                                vec![sym("add-i"), 31, 31, 32],
                                vec![sym("movz"), 0, 7, 0],
                                vec![sym("mov-rr"), 31, 29],
                                vec![sym("ldp-post"), 29, 30, 31, 2],
                                vec![sym("ret")]
                            ]
                        ]
                    ]
                ],
                "forbidden static code/data label address passed in x1 to xfn_iwf (stores through parameter)"
            ],
            vec![
                "a64-neg-r191i-med1-wr-ubfm-twice",
                true,
                vec![
                    sym("xa-air-a64-mir-dump"),
                    "a64-test",
                    None,
                    None,
                    vec![
                        vec!["xfn_iwh", 0, 32, true, wr_caller],
                        vec![
                            "xfn_iwf",
                            0,
                            32,
                            true,
                            vec![
                                vec![sym("lbl"), "xfn_iwf"],
                                vec![sym("stp-pre"), 29, 30, 31, -2],
                                vec![sym("mov-rr"), 29, 31],
                                vec![sym("sub-i"), 31, 31, 32],
                                vec![sym("stp-off"), 19, 20, 31, 0],
                                vec![sym("mov-rr"), 19, 0],
                                vec![sym("mov-rr"), 20, 1],
                                vec![sym("sub-i"), 0, 19, 5],
                                vec![sym("bl"), "rt_w1d_vec_writable"],
                                vec![sym("cbz"), 0, ".Lno"],
                                vec![sym("ldur-x"), 9, 19, 3],
                                vec![sym("ubfm"), 12, 9, 61, 60],
                                vec![sym("ubfm"), 13, 12, 61, 60],
                                vec![sym("cmp-r"), 20, 13],
                                vec![sym("bcond"), "cs", ".Lno"],
                                vec![sym("add-i"), 10, 19, 11],
                                vec![sym("movz"), 11, 7, 0],
                                vec![sym("str-rx"), 11, 10, 20, 0],
                                vec![sym("lbl"), ".Lno"],
                                vec![sym("ldp-off"), 19, 20, 31, 0],
                                vec![sym("add-i"), 31, 31, 32],
                                vec![sym("movz"), 0, 7, 0],
                                vec![sym("mov-rr"), 31, 29],
                                vec![sym("ldp-post"), 29, 30, 31, 2],
                                vec![sym("ret")]
                            ]
                        ]
                    ]
                ],
                "forbidden static code/data label address passed in x1 to xfn_iwf (stores through parameter)"
            ],
            vec![
                "a64-neg-r191i-med1-wr-strq-elem",
                true,
                vec![
                    sym("xa-air-a64-mir-dump"),
                    "a64-test",
                    None,
                    None,
                    vec![
                        vec!["xfn_iwh", 0, 32, true, wr_caller],
                        vec![
                            "xfn_iwf",
                            0,
                            32,
                            true,
                            vec![
                                vec![sym("lbl"), "xfn_iwf"],
                                vec![sym("stp-pre"), 29, 30, 31, -2],
                                vec![sym("mov-rr"), 29, 31],
                                vec![sym("sub-i"), 31, 31, 32],
                                vec![sym("stp-off"), 19, 20, 31, 0],
                                vec![sym("mov-rr"), 19, 0],
                                vec![sym("mov-rr"), 20, 1],
                                vec![sym("sub-i"), 0, 19, 5],
                                vec![sym("bl"), "rt_w1d_vec_writable"],
                                vec![sym("cbz"), 0, ".Lno"],
                                vec![sym("ldur-x"), 9, 19, 3],
                                vec![sym("cmp-r"), 20, 9],
                                vec![sym("bcond"), "cs", ".Lno"],
                                vec![sym("add-i"), 10, 19, 11],
                                vec![sym("ldur-q"), 0, 31, 0],
                                vec![sym("str-rq"), 0, 10, 20, 1],
                                vec![sym("lbl"), ".Lno"],
                                vec![sym("ldp-off"), 19, 20, 31, 0],
                                vec![sym("add-i"), 31, 31, 32],
                                vec![sym("movz"), 0, 7, 0],
                                vec![sym("mov-rr"), 31, 29],
                                vec![sym("ldp-post"), 29, 30, 31, 2],
                                vec![sym("ret")]
                            ]
                        ]
                    ]
                ],
                "forbidden static code/data label address passed in x1 to xfn_iwf (stores through parameter)"
            ],
            vec![
                "a64-neg-r191j-o2-ltm-two-errk",
                true,
                vec![
                    sym("xa-air-a64-mir-dump"),
                    "a64-test",
                    None,
                    None,
                    vec![
                        vec![
                            "xfn_j1c",
                            0,
                            32,
                            true,
                            vec![
                                vec![sym("lbl"), "xfn_j1c"],
                                vec![sym("stp-pre"), 29, 30, 31, -2],
                                vec![sym("mov-rr"), 29, 31],
                                vec![sym("str-x"), 31, 28, 224],
                                vec![sym("bl"), "xfn_j1g"],
                                vec![sym("ldp-off"), 17, 16, 28, 27],
                                vec![sym("cmp-r"), 16, 29],
                                vec![sym("movz"), 16, 7, 0],
                                vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                                vec![sym("csel"), 1, 1, 16, "gt"],
                                vec![sym("movz"), 16, 12112, 0],
                                vec![sym("movk"), 16, 341, 1],
                                vec![sym("cmp-r"), 0, 16],
                                vec![sym("bcond"), "ne", ".Lskip"],
                                vec![sym("mov-rr"), 0, 1],
                                vec![sym("bl"), "xfn_jws"],
                                vec![sym("lbl"), ".Lskip"],
                                vec![sym("movz"), 0, 7, 0],
                                vec![sym("mov-rr"), 31, 29],
                                vec![sym("ldp-post"), 29, 30, 31, 2],
                                vec![sym("ret")]
                            ]
                        ],
                        vec![
                            "xfn_j1g",
                            0,
                            32,
                            true,
                            vec![
                                vec![sym("lbl"), "xfn_j1g"],
                                vec![sym("stp-pre"), 29, 30, 31, -2],
                                vec![sym("mov-rr"), 29, 31],
                                vec![sym("cbz"), 0, ".Le2"],
                                vec![sym("cmp-i"), 0, 8],
                                vec![sym("bcond"), "eq", ".Lok"],
                                vec![sym("movz"), 0, 12104, 0],
                                vec![sym("movk"), 0, 341, 1],
                                vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                                vec![sym("b"), ".Ltm"],
                                vec![sym("lbl"), ".Le2"],
                                vec![sym("movz"), 0, 12112, 0],
                                vec![sym("movk"), 0, 341, 1],
                                vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                                vec![sym("b"), ".Ltm"],
                                vec![sym("lbl"), ".Lok"],
                                vec![sym("movz"), 0, 12096, 0],
                                vec![sym("movk"), 0, 341, 1],
                                vec![sym("movz"), 1, 7, 0],
                                vec![sym("lbl"), ".Ltm"],
                                vec![sym("movz"), 16, 2, 0],
                                vec![sym("str-x"), 16, 28, 216],
                                vec![sym("ldr-x"), 16, 29, 0],
                                vec![sym("str-x"), 16, 28, 224],
                                vec![sym("mov-rr"), 31, 29],
                                vec![sym("ldp-post"), 29, 30, 31, 2],
                                vec![sym("ret")]
                            ]
                        ],
                        vec!["xfn_jws", 0, 32, true, ltm_sink]
                    ]
                ],
                "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
            ],
            vec![
                "a64-neg-r191j-o2-ltm-x1-reclobber",
                true,
                vec![
                    sym("xa-air-a64-mir-dump"),
                    "a64-test",
                    None,
                    None,
                    vec![
                        vec![
                            "xfn_j2c",
                            0,
                            32,
                            true,
                            vec![
                                vec![sym("lbl"), "xfn_j2c"],
                                vec![sym("stp-pre"), 29, 30, 31, -2],
                                vec![sym("mov-rr"), 29, 31],
                                vec![sym("str-x"), 31, 28, 224],
                                vec![sym("bl"), "xfn_j2g"],
                                vec![sym("ldp-off"), 17, 16, 28, 27],
                                vec![sym("cmp-r"), 16, 29],
                                vec![sym("movz"), 16, 7, 0],
                                vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                                vec![sym("csel"), 1, 1, 16, "gt"],
                                vec![sym("movz"), 16, 12096, 0],
                                vec![sym("movk"), 16, 341, 1],
                                vec![sym("cmp-r"), 0, 16],
                                vec![sym("bcond"), "ne", ".Lskip"],
                                vec![sym("mov-rr"), 0, 1],
                                vec![sym("bl"), "xfn_jws"],
                                vec![sym("lbl"), ".Lskip"],
                                vec![sym("movz"), 0, 7, 0],
                                vec![sym("mov-rr"), 31, 29],
                                vec![sym("ldp-post"), 29, 30, 31, 2],
                                vec![sym("ret")]
                            ]
                        ],
                        vec![
                            "xfn_j2g",
                            0,
                            32,
                            true,
                            vec![
                                vec![sym("lbl"), "xfn_j2g"],
                                vec![sym("stp-pre"), 29, 30, 31, -2],
                                vec![sym("mov-rr"), 29, 31],
                                vec![sym("cbz"), 0, ".Lok"],
                                vec![sym("movz"), 0, 12104, 0],
                                vec![sym("movk"), 0, 341, 1],
                                vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                                vec![sym("b"), ".Ltm"],
                                vec![sym("lbl"), ".Lok"],
                                vec![sym("movz"), 0, 12096, 0],
                                vec![sym("movk"), 0, 341, 1],
                                vec![sym("movz"), 1, 7, 0],
                                vec![sym("lbl"), ".Ltm"],
                                vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                                vec![sym("movz"), 16, 2, 0],
                                vec![sym("str-x"), 16, 28, 216],
                                vec![sym("ldr-x"), 16, 29, 0],
                                vec![sym("str-x"), 16, 28, 224],
                                vec![sym("mov-rr"), 31, 29],
                                vec![sym("ldp-post"), 29, 30, 31, 2],
                                vec![sym("ret")]
                            ]
                        ],
                        vec!["xfn_jws", 0, 32, true, ltm_sink]
                    ]
                ],
                "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
            ]
        ],
        append(xav_a64_neg_r536_cases(ltm_sink), xav_a64_neg_r672_sip_cases())
    )
}

/// Negative AArch64 fixtures (R536): pin `393` join disagreement, `.Ltm` x0/x1 rewrites, Err1/Ok/Err2 order, and `390`.
pub fn xav_a64_neg_r536_cases(ltm_sink: Vec<Val>) -> Vec<Val> {
    vec![
        vec![
            "a64-neg-r536-dr-mismatch-join",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_k6c",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_k6c"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 0, 1, 0],
                            vec![sym("movz"), 2, 1, 0],
                            vec![sym("bl"), "xfn_k6g"],
                            vec![sym("bl"), "xfn_jws"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_k6g",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_k6g"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("cbz"), 2, ".Lq"],
                            vec![sym("cbz"), 0, ".Lpb"],
                            vec![sym("movz"), 0, 12104, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("adr-lbl-add"), 9, "xstr_7", 2],
                            vec![sym("b"), ".Lj0"],
                            vec![sym("lbl"), ".Lpb"],
                            vec![sym("movz"), 0, 12096, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("movz"), 9, 7, 0],
                            vec![sym("lbl"), ".Lj0"],
                            vec![sym("movz"), 1, 12112, 0],
                            vec![sym("movk"), 1, 341, 1],
                            vec![sym("b"), ".Lj2"],
                            vec![sym("lbl"), ".Lq"],
                            vec![sym("cbz"), 0, ".Lqb"],
                            vec![sym("movz"), 1, 12104, 0],
                            vec![sym("movk"), 1, 341, 1],
                            vec![sym("adr-lbl-add"), 9, "xstr_7", 2],
                            vec![sym("b"), ".Lj1"],
                            vec![sym("lbl"), ".Lqb"],
                            vec![sym("movz"), 9, 7, 0],
                            vec![sym("lbl"), ".Lj1"],
                            vec![sym("b"), ".Lj2"],
                            vec![sym("lbl"), ".Lj2"],
                            vec![sym("movz"), 16, 12112, 0],
                            vec![sym("movk"), 16, 341, 1],
                            vec![sym("cmp-r"), 1, 16],
                            vec![sym("bcond"), "ne", ".Lout"],
                            vec![sym("mov-rr"), 0, 9],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")],
                            vec![sym("lbl"), ".Lout"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec!["xfn_jws", 0, 32, true, ltm_sink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
        ],
        vec![
            "a64-neg-r536-ltm-x0-rewrite",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_k7c",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_k7c"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_k7g"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("movz"), 16, 7, 0],
                            vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                            vec![sym("csel"), 1, 1, 16, "gt"],
                            vec![sym("movz"), 16, 12112, 0],
                            vec![sym("movk"), 16, 341, 1],
                            vec![sym("cmp-r"), 0, 16],
                            vec![sym("bcond"), "ne", ".Lskip"],
                            vec![sym("mov-rr"), 0, 1],
                            vec![sym("bl"), "xfn_jws"],
                            vec![sym("lbl"), ".Lskip"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_k7g",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_k7g"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 32],
                            vec![sym("stur-x"), 21, 29, -16],
                            vec![sym("cbz"), 0, ".Le2"],
                            vec![sym("cmp-i"), 0, 8],
                            vec![sym("bcond"), "eq", ".Lok"],
                            vec![sym("movz"), 0, 12104, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("mov-rr"), 21, 1],
                            vec![sym("b"), ".Ltm"],
                            vec![sym("lbl"), ".Le2"],
                            vec![sym("movz"), 0, 12104, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("b"), ".Ltm"],
                            vec![sym("lbl"), ".Lok"],
                            vec![sym("movz"), 0, 12096, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("lbl"), ".Ltm"],
                            vec![sym("add-i"), 0, 0, 8],
                            vec![sym("movz"), 16, 2, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("ldr-x"), 16, 29, 0],
                            vec![sym("str-x"), 16, 28, 224],
                            vec![sym("ldur-x"), 21, 29, -16],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec!["xfn_jws", 0, 32, true, ltm_sink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
        ],
        vec![
            "a64-neg-r536-ltm-x1-rewrite-x9-kept",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_k8c",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_k8c"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_k8g"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("movz"), 16, 7, 0],
                            vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                            vec![sym("csel"), 1, 1, 16, "gt"],
                            vec![sym("movz"), 16, 12096, 0],
                            vec![sym("movk"), 16, 341, 1],
                            vec![sym("cmp-r"), 0, 16],
                            vec![sym("bcond"), "ne", ".Lskip"],
                            vec![sym("mov-rr"), 0, 1],
                            vec![sym("bl"), "xfn_jws"],
                            vec![sym("lbl"), ".Lskip"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_k8g",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_k8g"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 32],
                            vec![sym("stur-x"), 21, 29, -16],
                            vec![sym("cbz"), 0, ".Le2"],
                            vec![sym("cmp-i"), 0, 8],
                            vec![sym("bcond"), "eq", ".Lok"],
                            vec![sym("movz"), 0, 12104, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("mov-rr"), 9, 1],
                            vec![sym("b"), ".Ltm"],
                            vec![sym("lbl"), ".Le2"],
                            vec![sym("movz"), 0, 12104, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("b"), ".Ltm"],
                            vec![sym("lbl"), ".Lok"],
                            vec![sym("movz"), 0, 12096, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("lbl"), ".Ltm"],
                            vec![sym("adr-lbl"), 1, "xstr_7"],
                            vec![sym("movz"), 16, 2, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("ldr-x"), 16, 29, 0],
                            vec![sym("str-x"), 16, 28, 224],
                            vec![sym("ldur-x"), 21, 29, -16],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec!["xfn_jws", 0, 32, true, ltm_sink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
        ],
        vec![
            "a64-neg-r536-ltm-order-e1-ok-e2",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_k9c",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_k9c"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_k9g"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("movz"), 16, 7, 0],
                            vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                            vec![sym("csel"), 1, 1, 16, "gt"],
                            vec![sym("movz"), 16, 12112, 0],
                            vec![sym("movk"), 16, 341, 1],
                            vec![sym("cmp-r"), 0, 16],
                            vec![sym("bcond"), "ne", ".Lskip"],
                            vec![sym("mov-rr"), 0, 1],
                            vec![sym("bl"), "xfn_jws"],
                            vec![sym("lbl"), ".Lskip"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_k9g",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_k9g"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("cbz"), 0, ".Lok"],
                            vec![sym("cmp-i"), 0, 8],
                            vec![sym("bcond"), "eq", ".Le2"],
                            vec![sym("movz"), 0, 12104, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("b"), ".Ltm"],
                            vec![sym("lbl"), ".Lok"],
                            vec![sym("movz"), 0, 12096, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("b"), ".Ltm"],
                            vec![sym("lbl"), ".Le2"],
                            vec![sym("movz"), 0, 12112, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("b"), ".Ltm"],
                            vec![sym("lbl"), ".Ltm"],
                            vec![sym("movz"), 16, 2, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("ldr-x"), 16, 29, 0],
                            vec![sym("str-x"), 16, 28, 224],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec!["xfn_jws", 0, 32, true, ltm_sink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
        ],
        vec![
            "a64-neg-r536-movrr0-x9-with-390",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_kac",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_kac"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_kag"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("movz"), 16, 7, 0],
                            vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                            vec![sym("csel"), 1, 1, 16, "gt"],
                            vec![sym("movz"), 16, 12112, 0],
                            vec![sym("movk"), 16, 341, 1],
                            vec![sym("cmp-r"), 0, 16],
                            vec![sym("bcond"), "ne", ".Lskip"],
                            vec![sym("mov-rr"), 0, 1],
                            vec![sym("bl"), "xfn_jws"],
                            vec![sym("lbl"), ".Lskip"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_kag",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_kag"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("cbz"), 0, ".Lok"],
                            vec![sym("movz"), 1, 12104, 0],
                            vec![sym("movk"), 1, 341, 1],
                            vec![sym("movz"), 9, 12112, 0],
                            vec![sym("movk"), 9, 341, 1],
                            vec![sym("cbz"), 2, ".Lsw"],
                            vec![sym("movz"), 3, 7, 0],
                            vec![sym("lbl"), ".Lsw"],
                            vec![sym("mov-rr"), 0, 9],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("b"), ".Ltm"],
                            vec![sym("lbl"), ".Lok"],
                            vec![sym("movz"), 0, 12096, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("lbl"), ".Ltm"],
                            vec![sym("movz"), 16, 2, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("ldr-x"), 16, 29, 0],
                            vec![sym("str-x"), 16, 28, 224],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec!["xfn_jws", 0, 32, true, ltm_sink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
        ],
        vec![
            "a64-neg-r581-disc-clobber-no-copy",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r581nc",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_r581nc"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_r581ng"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("movz"), 16, 7, 0],
                            vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                            vec![sym("csel"), 1, 1, 16, "gt"],
                            vec![sym("mov-rr"), 0, 1],
                            vec![sym("movz"), 16, 12096, 0],
                            vec![sym("movk"), 16, 341, 1],
                            vec![sym("cmp-r"), 2, 16],
                            vec![sym("bcond"), "ne", ".Lskip"],
                            vec![sym("bl"), "xfn_jws"],
                            vec![sym("lbl"), ".Lskip"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_r581ng",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_r581ng"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("cbz"), 0, ".Lok"],
                            vec![sym("movz"), 0, 12104, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("b"), ".Ltm"],
                            vec![sym("lbl"), ".Lok"],
                            vec![sym("movz"), 0, 12096, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("lbl"), ".Ltm"],
                            vec![sym("movz"), 16, 2, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("ldr-x"), 16, 29, 0],
                            vec![sym("str-x"), 16, 28, 224],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec!["xfn_jws", 0, 32, true, ltm_sink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
        ],
        vec![
            "a64-neg-r581-paired-csel-diff-cc",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r581dc",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_r581dc"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 32],
                            vec![sym("stur-x"), 21, 29, -16],
                            vec![sym("adr-lbl-add"), 2, "xstr_7", 2],
                            vec![sym("cmp-i"), 0, 8],
                            vec![sym("movz"), 3, 12096, 0],
                            vec![sym("movk"), 3, 341, 1],
                            vec![sym("movz"), 4, 12104, 0],
                            vec![sym("movk"), 4, 341, 1],
                            vec![sym("csel"), 3, 3, 4, "ne"],
                            vec![sym("csel"), 21, 0, 2, "eq"],
                            vec![sym("movz"), 16, 12096, 0],
                            vec![sym("movk"), 16, 341, 1],
                            vec![sym("cmp-r"), 3, 16],
                            vec![sym("bcond"), "ne", ".Lskip"],
                            vec![sym("mov-rr"), 0, 21],
                            vec![sym("bl"), "xfn_jws"],
                            vec![sym("lbl"), ".Lskip"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ldur-x"), 21, 29, -16],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec!["xfn_jws", 0, 32, true, ltm_sink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
        ],
        vec![
            "a64-neg-r581-paired-csel-same-k",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r581sk",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_r581sk"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 32],
                            vec![sym("stur-x"), 21, 29, -16],
                            vec![sym("adr-lbl-add"), 2, "xstr_7", 2],
                            vec![sym("cmp-i"), 0, 8],
                            vec![sym("movz"), 3, 12104, 0],
                            vec![sym("movk"), 3, 341, 1],
                            vec![sym("movz"), 4, 12104, 0],
                            vec![sym("movk"), 4, 341, 1],
                            vec![sym("csel"), 3, 3, 4, "ne"],
                            vec![sym("csel"), 21, 0, 2, "ne"],
                            vec![sym("movz"), 16, 12096, 0],
                            vec![sym("movk"), 16, 341, 1],
                            vec![sym("cmp-r"), 3, 16],
                            vec![sym("bcond"), "ne", ".Lskip"],
                            vec![sym("mov-rr"), 0, 21],
                            vec![sym("bl"), "xfn_jws"],
                            vec![sym("lbl"), ".Lskip"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ldur-x"), 21, 29, -16],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec!["xfn_jws", 0, 32, true, ltm_sink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
        ]
    ]
}

/// R672 negative SIP fixtures: high TC slot `TCB+768` (`k=32`) exact pass-through.
// local
fn xav_a64_neg_r672_sip_cases() -> Vec<Val> {
    vec![
        vec![
            "a64-neg-r672-hi-tc-slot-exact",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r672tcnc",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_r672tcnc"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("str-x"), 1, 28, 768],
                            vec![sym("bl"), "xfn_r672tcng"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_r672tcng",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_r672tcng"],
                            vec![sym("ldr-x"), 2, 28, 768],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 2, 3],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "xfn_r672tcnc@5: forbidden static code/data label address passed in tc to xfn_r672tcng"
        ],
        vec![
            "a64-neg-rt-err-i64-msg-returns",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_imsg",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_imsg"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("movz"), 0, 0, 0],
                            vec![sym("bl"), "rt_err_i64_msg"],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 1, 3],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "non-user-callable runtime routine: rt_err_i64_msg"
        ],
        vec![
            "a64-neg-slice-off3-keeps-taint",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_slc3c",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_slc3c"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                            vec![sym("bl"), "xfn_slc3g"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_slc3g",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_slc3g"],
                            vec![sym("and-bm"), 1, 0, 0, 2],
                            vec![sym("cmp-i"), 1, 5],
                            vec![sym("bcond"), "ne", ".Le"],
                            vec![sym("ldur-x"), 1, 0, -5],
                            vec![sym("and-bm"), 1, 1, 61, 4],
                            vec![sym("cmp-i"), 1, 200],
                            vec![sym("bcond"), "ne", ".Le"],
                            vec![sym("ldur-x"), 2, 0, 3],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 2, 3],
                            vec![sym("lbl"), ".Le"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            "xfn_slc3c@4: forbidden static code/data label address passed in x0 to xfn_slc3g (stores through parameter)"
        ]
    ]
}

/// Positive AArch64 fixtures (R191h/R191i/R191j): add-i bound tightening, `movk hw=1` controls, and `-O2` `.Ltm` MV epilogue.
pub fn xav_a64_r191h_pos_cases() -> Vec<Val> {
    vec![
        vec![
            "a64-pos-f64v-off3-len",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_fv3c",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_fv3c"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                            vec![sym("bl"), "xfn_fv3g"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_fv3g",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_fv3g"],
                            vec![sym("and-bm"), 1, 0, 0, 2],
                            vec![sym("cmp-i"), 1, 5],
                            vec![sym("bcond"), "ne", ".Le"],
                            vec![sym("ldur-x"), 1, 0, -5],
                            vec![sym("and-bm"), 1, 1, 61, 4],
                            vec![sym("cmp-i"), 1, 56],
                            vec![sym("bcond"), "ne", ".Le"],
                            vec![sym("ldur-x"), 2, 0, 3],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 2, 3],
                            vec![sym("lbl"), ".Le"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            "a64-pos-r191h-med1-distinct-src",
            true,
            xav_a64_r191h_v2_str_dump("xfn_hp1", "hello", vec![
                vec![sym("lbl"), "xfn_hp1"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("adr-lbl-add"), 0, "xstr_0", 2],
                vec![sym("add-i"), 0, 0, 14],
                vec![sym("and-bm"), 1, 1, 0, 7],
                vec![sym("add-i"), 3, 1, 2],
                vec![sym("cmp-i"), 3, 5],
                vec![sym("bcond"), "cs", ".Le"],
                vec![sym("ldr-rb"), 2, 0, 1, 0],
                vec![sym("movz"), 5, 7, 0],
                vec![sym("stur-x"), 5, 2, 0],
                vec![sym("lbl"), ".Le"],
                vec![sym("movz"), 0, 7, 0],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ])
        ],
        vec![
            "a64-pos-r191i-med2-x1-movk-hi16",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_ip1h",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_ip1h"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_ip1g"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("movz"), 16, 7, 0],
                            vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                            vec![sym("csel"), 1, 1, 16, "gt"],
                            vec![sym("and-bm"), 9, 1, 0, 2],
                            vec![sym("cmp-i"), 9, 5],
                            vec![sym("bcond"), "ne", ".Lskip"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 1, 3],
                            vec![sym("lbl"), ".Lskip"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_ip1g",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_ip1g"],
                            vec![sym("adr-lbl"), 1, "xfn_ip1g"],
                            vec![sym("movk"), 1, 5, 1],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("movz"), 2, 7, 0],
                            vec![sym("movz"), 3, 7, 0],
                            vec![sym("movz"), 4, 7, 0],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("movz"), 6, 7, 0],
                            vec![sym("movz"), 7, 7, 0],
                            vec![sym("movz"), 16, 8, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("str-x"), 29, 28, 224],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            "a64-pos-r191i-med2-x0-movk-hi16",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_ip0h",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_ip0h"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("bl"), "xfn_ip0g"],
                            vec![sym("and-bm"), 9, 0, 0, 2],
                            vec![sym("cmp-i"), 9, 5],
                            vec![sym("bcond"), "ne", ".Lskip"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, 3],
                            vec![sym("lbl"), ".Lskip"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_ip0g",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_ip0g"],
                            vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                            vec![sym("movk"), 0, 5, 1],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            "a64-pos-r191j-o2-ltm-disc-clear",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_jp1c",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_jp1c"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_jp1g"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("movz"), 16, 7, 0],
                            vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                            vec![sym("csel"), 1, 1, 16, "gt"],
                            vec![sym("movz"), 16, 12096, 0],
                            vec![sym("movk"), 16, 341, 1],
                            vec![sym("cmp-r"), 0, 16],
                            vec![sym("bcond"), "ne", ".Lskip"],
                            vec![sym("mov-rr"), 0, 1],
                            vec![sym("bl"), "xfn_jp1s"],
                            vec![sym("lbl"), ".Lskip"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_jp1g",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_jp1g"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 32],
                            vec![sym("stur-x"), 21, 29, -16],
                            vec![sym("cbz"), 0, ".Le2"],
                            vec![sym("cmp-i"), 0, 8],
                            vec![sym("bcond"), "eq", ".Lok"],
                            vec![sym("movz"), 0, 12104, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("mov-rr"), 21, 1],
                            vec![sym("b"), ".Ltm"],
                            vec![sym("lbl"), ".Le2"],
                            vec![sym("movz"), 0, 12104, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("b"), ".Ltm"],
                            vec![sym("lbl"), ".Lok"],
                            vec![sym("movz"), 0, 12096, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("lbl"), ".Ltm"],
                            vec![sym("movz"), 16, 2, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("ldr-x"), 16, 29, 0],
                            vec![sym("str-x"), 16, 28, 224],
                            vec![sym("ldur-x"), 21, 29, -16],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_jp1s",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_jp1s"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, 3],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            "a64-pos-r191j-o2-ltm-movrr01",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_jp2c",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_jp2c"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_jp2g"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("movz"), 16, 7, 0],
                            vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                            vec![sym("csel"), 1, 1, 16, "gt"],
                            vec![sym("movz"), 16, 12096, 0],
                            vec![sym("movk"), 16, 341, 1],
                            vec![sym("cmp-r"), 0, 16],
                            vec![sym("bcond"), "ne", ".Lskip"],
                            vec![sym("mov-rr"), 0, 1],
                            vec![sym("bl"), "xfn_jp2s"],
                            vec![sym("lbl"), ".Lskip"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_jp2g",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_jp2g"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("cbz"), 0, ".Lok"],
                            vec![sym("movz"), 1, 12104, 0],
                            vec![sym("movk"), 1, 341, 1],
                            vec![sym("cmp-i"), 0, 8],
                            vec![sym("bcond"), "ne", ".Le2"],
                            vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                            vec![sym("b"), ".Lsw"],
                            vec![sym("lbl"), ".Le2"],
                            vec![sym("adr-lbl-add"), 0, "xstr_8", 2],
                            vec![sym("lbl"), ".Lsw"],
                            vec![sym("mov-rr"), 16, 0],
                            vec![sym("mov-rr"), 0, 1],
                            vec![sym("mov-rr"), 1, 16],
                            vec![sym("b"), ".Ltm"],
                            vec![sym("lbl"), ".Lok"],
                            vec![sym("movz"), 0, 12096, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("lbl"), ".Ltm"],
                            vec![sym("movz"), 16, 2, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("ldr-x"), 16, 29, 0],
                            vec![sym("str-x"), 16, 28, 224],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_jp2s",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_jp2s"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, 3],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            "a64-pos-r581-disc-movrr-dreg-diamond",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r581pc",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_r581pc"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("cbz"), 0, ".Lalt"],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_r581pg"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("movz"), 16, 7, 0],
                            vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                            vec![sym("csel"), 1, 1, 16, "gt"],
                            vec![sym("mov-rr"), 2, 0],
                            vec![sym("mov-rr"), 0, 1],
                            vec![sym("b"), ".Lj"],
                            vec![sym("lbl"), ".Lalt"],
                            vec![sym("movz"), 2, 12096, 0],
                            vec![sym("movk"), 2, 341, 1],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("lbl"), ".Lj"],
                            vec![sym("movz"), 16, 12096, 0],
                            vec![sym("movk"), 16, 341, 1],
                            vec![sym("cmp-r"), 2, 16],
                            vec![sym("bcond"), "ne", ".Lskip"],
                            vec![sym("bl"), "xfn_r581ps"],
                            vec![sym("lbl"), ".Lskip"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_r581pg",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_r581pg"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("cbz"), 0, ".Lok"],
                            vec![sym("movz"), 0, 12104, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("b"), ".Ltm"],
                            vec![sym("lbl"), ".Lok"],
                            vec![sym("movz"), 0, 12096, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("lbl"), ".Ltm"],
                            vec![sym("movz"), 16, 2, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("ldr-x"), 16, 29, 0],
                            vec![sym("str-x"), 16, 28, 224],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_r581ps",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_r581ps"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, 3],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            "a64-pos-r581-paired-csel-disc",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r581qc",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_r581qc"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_r581qg"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("movz"), 16, 7, 0],
                            vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                            vec![sym("csel"), 1, 1, 16, "gt"],
                            vec![sym("movz"), 16, 12096, 0],
                            vec![sym("movk"), 16, 341, 1],
                            vec![sym("cmp-r"), 0, 16],
                            vec![sym("bcond"), "ne", ".Lskip"],
                            vec![sym("mov-rr"), 0, 1],
                            vec![sym("bl"), "xfn_r581qs"],
                            vec![sym("lbl"), ".Lskip"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_r581qg",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_r581qg"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 32],
                            vec![sym("stur-x"), 19, 29, -16],
                            vec![sym("adr-lbl-add"), 3, "xstr_7", 2],
                            vec![sym("cbnz"), 2, ".Lerr"],
                            vec![sym("movz"), 4, 12096, 0],
                            vec![sym("movk"), 4, 341, 1],
                            vec![sym("movz"), 5, 12104, 0],
                            vec![sym("movk"), 5, 341, 1],
                            vec![sym("cmp-i"), 0, 8],
                            vec![sym("csel"), 4, 4, 5, "ls"],
                            vec![sym("csel"), 19, 1, 3, "ls"],
                            vec![sym("mov-rr"), 1, 4],
                            vec![sym("b"), ".Lj"],
                            vec![sym("lbl"), ".Lerr"],
                            vec![sym("movz"), 1, 12104, 0],
                            vec![sym("movk"), 1, 341, 1],
                            vec![sym("mov-rr"), 19, 3],
                            vec![sym("lbl"), ".Lj"],
                            vec![sym("movz"), 16, 12096, 0],
                            vec![sym("movk"), 16, 341, 1],
                            vec![sym("cmp-r"), 1, 16],
                            vec![sym("bcond"), "eq", ".Lok"],
                            vec![sym("movz"), 0, 12104, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("mov-rr"), 1, 19],
                            vec![sym("b"), ".Ltm"],
                            vec![sym("lbl"), ".Lok"],
                            vec![sym("movz"), 0, 12096, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("mov-rr"), 1, 19],
                            vec![sym("lbl"), ".Ltm"],
                            vec![sym("movz"), 16, 2, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("ldr-x"), 16, 29, 0],
                            vec![sym("str-x"), 16, 28, 224],
                            vec![sym("ldur-x"), 19, 29, -16],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_r581qs",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_r581qs"],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 0, 3],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            "a64-pos-r672-hi-tc-slot-exact",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r672tcpc",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_r672tcpc"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                            vec![sym("str-x"), 1, 28, 512],
                            vec![sym("movz"), 2, 7, 0],
                            vec![sym("str-x"), 2, 28, 768],
                            vec![sym("bl"), "xfn_r672tcpg"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_r672tcpg",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_r672tcpg"],
                            vec![sym("ldr-x"), 2, 28, 768],
                            vec![sym("movz"), 5, 7, 0],
                            vec![sym("stur-x"), 5, 2, 3],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

