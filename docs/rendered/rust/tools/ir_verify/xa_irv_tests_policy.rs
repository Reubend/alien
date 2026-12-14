// [Alien pure view (rust) | 84 fns, 0 structs | 0 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Build a 6-element MIR dump fixture with explicit jump-table metadata `jtbls`.
// local
fn xav_pol_jtbl_dump(fname: String, ngc: i64, insts: Vec<Val>, jtbls: Vec<Val>) -> Vec<Val> {
    vec![sym("xa-air-mir-dump"), "v1pol", None, None, vec![vec![fname, ngc, 80, true, insts, jtbls]]]
}

/// Build a 5-element MIR dump fixture (no jump-table metadata).
// local
fn xav_pol_dump(fname: String, ngc: i64, insts: Vec<Val>) -> Vec<Val> {
    vec![sym("xa-air-mir-dump"), "v1pol", None, None, vec![vec![fname, ngc, 80, true, insts]]]
}

/// Pin representative public ACR labels and their argument counts for both MIR backends.
// local
fn xav_pol_acr_public() -> Vec<(String, i64)> {
    vec![
        cons("rt_acr_io_fd_flock", 2),
        cons("rt_acr_io_fd_fdatasync", 1),
        cons("rt_acr_io_fd_fsync_dir", 1),
        cons("rt_acr_udp_send_gso", 6),
        cons("rt_acr_udp_recv_gro", 3),
        cons("rt_acr_unix_read_line", 1),
        cons("rt_acr_recv_deadline", 1),
        cons("rt_acr_sys_time_ns", 0),
        cons("rt_acr_sys_wall_seconds", 0)
    ]
}

/// Cover the former wildcard families as well as other internal ACR namespaces.
// local
fn xav_pol_acr_internal() -> Vec<String> {
    vec![
        "rt_acr_udp_cqe",
        "rt_acr_udp_ring_dispose",
        "rt_acr_udp_reclaim",
        "rt_acr_udp_gro_split",
        "rt_acr_io_fake",
        "rt_acr_unix_fake",
        "rt_acr_zc_cqe",
        "rt_acr_upb_recycle_locked",
        "rt_acr_dio_flock_wait",
        "rt_acr_epoll_wait_fd"
    ]
}

/// Initialize the fixture's declared argument registers. The direct table assertion below pins arity.
// local
fn xav_pol_acr_args(regs: Vec<i64>, n: i64, acc: Vec<Val>) -> Vec<Val> {
    if (n == 0) {
        reverse(acc)
    } else {
        xav_pol_acr_args(tail(regs), al_wrap((n - 1)), cons(vec![4, head(regs), 0], acc))
    }
}

/// Build a framed x86-64 call fixture after a call that clobbers the argument registers.
// local
fn xav_pol_acr_call(tgt: String, arity: i64) -> Vec<Val> {
    xav_pol_dump("xfn_acr_policy", 0, append(
        vec![vec![0, "xfn_acr_policy"], vec![18, 5], vec![1, 5, 4], vec![20, 0], vec![9, "rt_acr_self"]],
        append(
            xav_pol_acr_args(vec![7, 6, 2, 1, 8, 9], arity, None),
            vec![vec![9, tgt], vec![1, 4, 5], vec![19, 5], vec![21]]
        )
    ))
}

/// Check public call admission and assert the arity table separately.
// local
fn xav_pol_acr_pos(specs: Vec<(String, i64)>, acc: Vec<Val>) -> Vec<Val> {
    if specs.is_none() {
        acc
    } else {
        let spec = head(specs);
        let tgt = head(spec);
        let arity = tail(spec);
        if (!(xav_amir_rt_arity_acr(tgt) == arity)) {
            panic!("{}", concat("wrong public ACR arity: ", tgt));
        } else {
            xav_pol_acr_pos(tail(specs), cons(vec![concat("acr-public-", tgt), None, xav_pol_acr_call(tgt, arity)], acc))
        }
    }
}

/// Reject every internal callee at the target policy, not due to malformed instructions.
// local
fn xav_pol_acr_neg(targets: Vec<String>, acc: Vec<Val>) -> Vec<Val> {
    if targets.is_none() {
        acc
    } else {
        let tgt = head(targets);
        xav_pol_acr_neg(tail(targets), cons(
            vec![
                concat("acr-internal-", tgt),
                None,
                xav_pol_acr_call(tgt, 6),
                concat("non-user-callable runtime routine: ", tgt)
            ],
            acc
        ))
    }
}

/// Positive Phase V1 policy fixtures: every case MUST pass Tier A (and those marked strict MUST pass Tier B too).
// local
fn xav_pol_pos_cases() -> Vec<Val> {
    vec![
        vec![
            "v1-pos-jtbl-cmp-jae",
            true,
            xav_pol_jtbl_dump("xfn_v1p1", 0, vec![
                vec![0, "xfn_v1p1"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![10, 0, 2],
                vec![5, "ae", "xjtd_v1p1"],
                vec![15, 11, "xjtbl_v1p1"],
                vec![44, 11, 11, 0],
                vec![60, 11],
                vec![0, "xjta_v1p1"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, "xjtd_v1p1"],
                vec![4, 0, 15],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ], vec![vec!["xjtbl_v1p1", "xjta_v1p1", "xjtd_v1p1"]])
        ],
        vec![
            "v1-pos-jtbl-and-mask",
            true,
            xav_pol_jtbl_dump("xfn_v1p2", 0, vec![
                vec![0, "xfn_v1p2"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![31, 0, 3],
                vec![15, 11, "xjtbl_v1p2"],
                vec![44, 11, 11, 0],
                vec![60, 11],
                vec![0, "xjta_v1p2"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, "xjtd_v1p2"],
                vec![4, 0, 15],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ], vec![vec!["xjtbl_v1p2", "xjta_v1p2", "xjtd_v1p2", "xjtd_v1p2", "xjtd_v1p2"]])
        ],
        vec![
            "v1-pos-jtbl-shr-63",
            true,
            xav_pol_jtbl_dump("xfn_v1p3", 0, vec![
                vec![0, "xfn_v1p3"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![35, 0, 63],
                vec![15, 11, "xjtbl_v1p3"],
                vec![44, 11, 11, 0],
                vec![60, 11],
                vec![0, "xjta_v1p3"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, "xjtd_v1p3"],
                vec![4, 0, 15],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ], vec![vec!["xjtbl_v1p3", "xjta_v1p3", "xjtd_v1p3"]])
        ],
        vec![
            "v1-pos-staged-vec-window",
            true,
            xav_pol_dump("xfn_v1p4", 2, vec![
                vec![0, "xfn_v1p4"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 2],
                vec![12, 4, 16],
                vec![142, 5, -16, 7],
                vec![142, 5, -24, 7],
                vec![4, 7, 2],
                vec![14, 6, 5, -24],
                vec![9, "rt_b_vec"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ],
        vec![
            "v1-pos-strict-pure-clo",
            true,
            xav_pol_dump("xfn_v1p5", 0, vec![
                vec![0, "xfn_v1p5"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![15, 0, "rt_clo_car"],
                vec![11, 0, 4],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ],
        vec![
            "v1-pos-tierA-ffi",
            None,
            xav_pol_dump("xfn_v1p6", 0, vec![
                vec![0, "xfn_v1p6"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 7, 0],
                vec![4, 6, 0],
                vec![9, "rt_ffi_read_u8"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ],
        vec![
            "v1-pos-strict-u64-helpers",
            true,
            xav_pol_dump("xfn_v1p7", 0, vec![
                vec![0, "xfn_v1p7"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![9, "rt_w1d_val_to_low_u64"],
                vec![1, 7, 0],
                vec![9, "rt_w1d_u64_to_val"],
                vec![15, 0, "rt_clo_u64_add"],
                vec![11, 0, 4],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ]
    ]
}

/// Jump-table fixture (Opus R107): `pre` leaves the index in rax, then `cmp r11, 2; jae` bounds r11 and the table load
/// indexes with rax. The x86-64 peephole leaves this shape after forwarding a spilled switch scrutinee into
/// `mov rax, r11` (mat_hyper -O2): rax is bounded only while it is a same-block copy of r11.
// local
fn xav_pol_jtbl_copy_dump(p: String, pre: Vec<Val>) -> Vec<Val> {
    let f = concat("xfn_", p);
    let jt = concat("xjtbl_", p);
    let ja = concat("xjta_", p);
    let jd = concat("xjtd_", p);
    xav_pol_jtbl_dump(f, 0, append(
        vec![vec![0, f], vec![18, 5], vec![1, 5, 4], vec![20, 0]],
        append(
            pre,
            vec![
                vec![10, 11, 2],
                vec![5, "ae", jd],
                vec![15, 11, jt],
                vec![44, 11, 11, 0],
                vec![60, 11],
                vec![0, ja],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, jd],
                vec![4, 0, 15],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]
        )
    ), vec![vec![jt, ja, jd]])
}

/// Jump-table index copies (Opus R107): the bound of a compared register also covers its same-block copy.
// local
fn xav_pol_pos_jtbl_copy_cases() -> Vec<Val> {
    vec![
        vec![
            "v1-pos-jtbl-copy-of-compared",
            true,
            xav_pol_jtbl_copy_dump("v1cp1", vec![vec![1, 11, 0], vec![36, 11, 3], vec![1, 0, 11]])
        ],
        vec![
            "v1-pos-jtbl-compared-is-copy",
            true,
            xav_pol_jtbl_copy_dump("v1cp2", vec![vec![36, 0, 3], vec![1, 11, 0]])
        ]
    ]
}

/// Negative Phase V1.1 jump-table bounds fixtures: `(name strict-only-p dump expected-substr)`.
// local
fn xav_pol_neg_jtbl_cases() -> Vec<Val> {
    vec![
        vec![
            "v1-neg-jtbl-copy-index-rewritten",
            None,
            xav_pol_jtbl_copy_dump("v1cn1", vec![vec![1, 11, 0], vec![36, 11, 3], vec![1, 0, 11], vec![36, 0, 1]]),
            "not proven in [0, 2)"
        ],
        vec![
            "v1-neg-jtbl-copy-source-rewritten",
            None,
            xav_pol_jtbl_copy_dump("v1cn2", vec![vec![1, 11, 0], vec![36, 11, 3], vec![1, 0, 11], vec![11, 11, 1]]),
            "not proven in [0, 2)"
        ],
        vec![
            "v1-neg-jtbl-copy-before-join",
            None,
            xav_pol_jtbl_copy_dump("v1cn3", vec![
                vec![1, 11, 0],
                vec![36, 11, 3],
                vec![10, 0, 0],
                vec![5, "ne", 7201],
                vec![1, 0, 11],
                vec![0, 7201]
            ]),
            "not proven in [0, 2)"
        ],
        vec![
            "v1-neg-jtbl-test-ri",
            None,
            xav_pol_jtbl_dump("xfn_v1n1", 0, vec![
                vec![0, "xfn_v1n1"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![13, 0, 1],
                vec![15, 11, "xjtbl_v1n1"],
                vec![44, 11, 11, 0],
                vec![60, 11],
                vec![0, "xjta_v1n1"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, "xjtd_v1n1"],
                vec![4, 0, 15],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ], vec![vec!["xjtbl_v1n1", "xjta_v1n1", "xjtd_v1n1"]]),
            "not proven in [0, 2)"
        ],
        vec![
            "v1-neg-jtbl-sar-ri",
            None,
            xav_pol_jtbl_dump("xfn_v1n2", 0, vec![
                vec![0, "xfn_v1n2"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![36, 0, 63],
                vec![15, 11, "xjtbl_v1n2"],
                vec![44, 11, 11, 0],
                vec![60, 11],
                vec![0, "xjta_v1n2"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, "xjtd_v1n2"],
                vec![4, 0, 15],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ], vec![vec!["xjtbl_v1n2", "xjta_v1n2", "xjtd_v1n2"]]),
            "not proven in [0, 2)"
        ],
        vec![
            "v1-neg-jtbl-signed-jge",
            None,
            xav_pol_jtbl_dump("xfn_v1n3", 0, vec![
                vec![0, "xfn_v1n3"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![10, 0, 2],
                vec![5, "ge", "xjtd_v1n3"],
                vec![15, 11, "xjtbl_v1n3"],
                vec![44, 11, 11, 0],
                vec![60, 11],
                vec![0, "xjta_v1n3"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, "xjtd_v1n3"],
                vec![4, 0, 15],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ], vec![vec!["xjtbl_v1n3", "xjta_v1n3", "xjtd_v1n3"]]),
            "not proven in [0, 2)"
        ],
        vec![
            "v1-neg-jtbl-oob-span",
            None,
            xav_pol_jtbl_dump("xfn_v1n4", 0, vec![
                vec![0, "xfn_v1n4"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![10, 0, 3],
                vec![5, "ae", "xjtd_v1n4"],
                vec![15, 11, "xjtbl_v1n4"],
                vec![44, 11, 11, 0],
                vec![60, 11],
                vec![0, "xjta_v1n4"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, "xjtd_v1n4"],
                vec![4, 0, 15],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ], vec![vec!["xjtbl_v1n4", "xjta_v1n4", "xjtd_v1n4"]]),
            "exceeds table span 2"
        ],
        vec![
            "v1-neg-jtbl-nonadj-cmp",
            None,
            xav_pol_jtbl_dump("xfn_v1n5", 0, vec![
                vec![0, "xfn_v1n5"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![10, 0, 2],
                vec![1, 0, 3],
                vec![5, "ae", "xjtd_v1n5"],
                vec![15, 11, "xjtbl_v1n5"],
                vec![44, 11, 11, 0],
                vec![60, 11],
                vec![0, "xjta_v1n5"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, "xjtd_v1n5"],
                vec![4, 0, 15],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ], vec![vec!["xjtbl_v1n5", "xjta_v1n5", "xjtd_v1n5"]]),
            "not proven in [0, 2)"
        ],
        vec![
            "v1-neg-jtbl-and-too-wide",
            None,
            xav_pol_jtbl_dump("xfn_v1n6", 0, vec![
                vec![0, "xfn_v1n6"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![31, 0, 3],
                vec![15, 11, "xjtbl_v1n6"],
                vec![44, 11, 11, 0],
                vec![60, 11],
                vec![0, "xjta_v1n6"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, "xjtd_v1n6"],
                vec![4, 0, 15],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ], vec![vec!["xjtbl_v1n6", "xjta_v1n6", "xjtd_v1n6"]]),
            "exceeds table span 2"
        ],
        vec![
            "v1-neg-jtbl-nometa-failclosed",
            None,
            xav_pol_dump("xfn_v1n7", 0, vec![
                vec![0, "xfn_v1n7"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 0, 0],
                vec![15, 11, "xjtbl_v1n7"],
                vec![44, 11, 11, 0],
                vec![60, 11],
                vec![0, "xjta_v1n7"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "missing jump-table metadata"
        ]
    ]
}

/// Negative Phase V1.2 call.rt allowlist, --strict-unpriv, and argument provenance fixtures.
// local
fn xav_pol_neg_call_cases() -> Vec<Val> {
    vec![
        vec![
            "v1-neg-call-rt-pal-mprotect",
            None,
            xav_pol_dump("xfn_v1n8", 0, vec![
                vec![0, "xfn_v1n8"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 7, 0],
                vec![4, 6, 4096],
                vec![4, 2, 7],
                vec![9, "rt_pal_mprotect"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "non-user-callable runtime routine: rt_pal_mprotect"
        ],
        vec![
            "v1-neg-call-rt-gc-run",
            None,
            xav_pol_dump("xfn_v1n9", 0, vec![
                vec![0, "xfn_v1n9"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![9, "rt_gc_run"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "non-user-callable runtime routine: rt_gc_run"
        ],
        vec![
            "v1-neg-call-rt-acr-reactor",
            None,
            xav_pol_dump("xfn_v1n10", 0, vec![
                vec![0, "xfn_v1n10"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![9, "rt_acr_reactor_poll"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "non-user-callable runtime routine: rt_acr_reactor_poll"
        ],
        vec![
            "v1-neg-strict-ffi",
            true,
            xav_pol_dump("xfn_v1n11", 0, vec![
                vec![0, "xfn_v1n11"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 7, 0],
                vec![4, 6, 0],
                vec![9, "rt_ffi_read_u8"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "forbidden effectful runtime routine under --strict-unpriv: rt_ffi_read_u8"
        ],
        vec![
            "v1-neg-strict-write-file",
            true,
            xav_pol_dump("xfn_v1n12", 0, vec![
                vec![0, "xfn_v1n12"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 7, 7],
                vec![4, 6, 7],
                vec![9, "rt_b_write_file"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "forbidden effectful runtime routine under --strict-unpriv: rt_b_write_file"
        ],
        vec![
            "v1-neg-strict-clo-write-file",
            true,
            xav_pol_dump("xfn_v1n13", 0, vec![
                vec![0, "xfn_v1n13"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![15, 0, "rt_clo_write_file"],
                vec![11, 0, 4],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "forbidden lea-rip of effectful builtin closure under --strict-unpriv: rt_clo_write_file"
        ],
        vec![
            "v1-neg-prov-tc-to-cons",
            None,
            xav_pol_dump("xfn_v1n14", 0, vec![
                vec![0, "xfn_v1n14"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![70, 7, 0],
                vec![4, 6, 7],
                vec![9, "rt_b_cons"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "thread-context pointer passed in rdi to rt_b_cons"
        ],
        vec![
            "v1-neg-prov-frame-to-cons",
            None,
            xav_pol_dump("xfn_v1n15", 1, vec![
                vec![0, "xfn_v1n15"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1],
                vec![12, 4, 8],
                vec![142, 5, -16, 7],
                vec![14, 7, 5, -16],
                vec![4, 6, 7],
                vec![9, "rt_b_cons"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "frame pointer passed in rdi to rt_b_cons"
        ],
        vec![
            "v1-neg-prov-staged-overrun",
            None,
            xav_pol_dump("xfn_v1n16", 1, vec![
                vec![0, "xfn_v1n16"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1],
                vec![12, 4, 8],
                vec![142, 5, -16, 7],
                vec![4, 7, 2],
                vec![14, 6, 5, -16],
                vec![9, "rt_b_vec"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "overlaps protected frame header for rt_b_vec"
        ],
        vec![
            "v1-neg-prov-tc-callr",
            None,
            xav_pol_dump("xfn_v1n17", 0, vec![
                vec![0, "xfn_v1n17"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![70, 11, 0],
                vec![59, 11],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "forbidden indirect transfer to thread-context pointer in r11"
        ],
        vec![
            "v1-neg-prov-frame-callr",
            None,
            xav_pol_dump("xfn_v1n17b", 0, vec![
                vec![0, "xfn_v1n17b"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![14, 11, 5, -16],
                vec![59, 11],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "forbidden indirect transfer to frame pointer in r11"
        ],
        vec![
            "v1-neg-prov-llbl-r10-callclo",
            None,
            xav_pol_dump("xfn_v1n18", 0, vec![
                vec![0, "xfn_v1n18"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 7, 7],
                vec![4, 6, 0],
                vec![4, 2, 0],
                vec![15, 10, 12],
                vec![9, "rt_call_clo"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, 12],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "local code label passed in r10 to rt_call_clo"
        ],
        vec![
            "v1-neg-prov-staged-unbounded-cnt",
            None,
            xav_pol_dump("xfn_v1n19", 1, vec![
                vec![0, "xfn_v1n19"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1],
                vec![12, 4, 8],
                vec![142, 5, -16, 7],
                vec![4, 7, 2147483647],
                vec![14, 6, 5, -16],
                vec![9, "rt_b_vec"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "has no proven upper bound for rt_b_vec"
        ],
        vec![
            "v1-neg-prov-staged-forged-base",
            None,
            xav_pol_dump("xfn_v1n20", 1, vec![
                vec![0, "xfn_v1n20"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1],
                vec![12, 4, 8],
                vec![142, 5, -16, 7],
                vec![4, 7, 4],
                vec![4, 6, 4096],
                vec![9, "rt_b_vec"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "is not a counted frame pointer for rt_b_vec"
        ],
        vec![
            "v1-neg-call-rt-arena-unwind",
            None,
            xav_pol_dump("xfn_v1n21", 0, vec![
                vec![0, "xfn_v1n21"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![1, 7, 5],
                vec![70, 6, 0],
                vec![9, "rt_arena_unwind_to"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "forbidden standalone call to rt_arena_unwind_to"
        ],
        vec![
            "v1-neg-strict-par-run",
            true,
            xav_pol_dump("xfn_v1n22", 0, vec![
                vec![0, "xfn_v1n22"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 7, 7],
                vec![9, "rt_b_par_run"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "forbidden effectful runtime routine under --strict-unpriv: rt_b_par_run"
        ],
        vec![
            "v1-neg-strict-cross-unit",
            true,
            xav_pol_dump("xfn_v1n23", 0, vec![
                vec![0, "xfn_v1n23"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![9, "std_xfn:print_line"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "forbidden cross-unit call/jump under --strict-unpriv: std_xfn:print_line"
        ],
        vec![
            "v1-neg-strict-cross-unit-quad",
            true,
            xav_pol_dump("xfn_v1n24", 0, vec![
                vec![0, "xfn_v1n24"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![47, "xfn_other_unit"]
            ]),
            "quad-label data word names a non-entry code label or forbidden runtime label: xfn_other_unit"
        ],
        vec![
            "v1-neg-ubnd-post-call",
            None,
            xav_pol_jtbl_dump("xfn_v1n25", 0, vec![
                vec![0, "xfn_v1n25"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 0, 0],
                vec![4, 7, 7],
                vec![9, "rt_b_car"],
                vec![15, 11, "xjtbl_v1n25"],
                vec![44, 11, 11, 0],
                vec![60, 11],
                vec![0, "xjta_v1n25"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, "xjtd_v1n25"],
                vec![4, 0, 15],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ], vec![vec!["xjtbl_v1n25", "xjta_v1n25", "xjtd_v1n25"]]),
            "not proven in [0, 2)"
        ],
        vec![
            "v1-neg-escape-xchg-rbp",
            None,
            xav_pol_dump("xfn_v1n26", 0, vec![
                vec![0, "xfn_v1n26"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![73, 7, 0, 5],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "frame-derived address escapes through a memory store"
        ]
    ]
}

/// Unit checks for 19-lane bit-packed rslots (slots 18, 19, 37, 38, 39, unknown tag overflow, ov-merge)
/// and standalone `xav-amir-step-inst` call ubnd clearing.
// local
fn xav_run_rslots_ubnd_unit_tests(rt_a: Vec<Val>) -> Val {
    let a18 = xav_rs_put(0, -160, sym("alloc"));
    let a19 = xav_rs_put(0, -168, sym("alloc"));
    let f19 = xav_rs_put(0, -168, sym("fx"));
    let a37 = xav_rs_put(0, -312, sym("alloc"));
    let a38 = xav_rs_put(0, -320, sym("alloc"));
    let a39 = xav_rs_put(0, -328, sym("alloc"));
    let f39 = xav_rs_put(0, -328, sym("fx"));
    let c0 = xav_rs_put(0, -16, sym("custom"));
    let c39 = xav_rs_put(0, -328, sym("custom"));
    let d0 = xav_rs_put(0, -16, sym("adr"));
    let d19 = xav_rs_put(0, -168, sym("adr"));
    let d39 = xav_rs_put(0, -328, sym("adr"));
    let cl0 = xav_rs_put(0, -16, sym("clob"));
    let cl19 = xav_rs_put(0, -168, sym("clob"));
    let n0 = xav_rs_put(0, -16, sym("nfx-nil"));
    let n19 = xav_rs_put(0, -168, sym("nfx-nil"));
    let n39 = xav_rs_put(0, -328, sym("nfx-nil"));
    let t0 = xav_rs_put(0, -16, true);
    let t19 = xav_rs_put(0, -168, true);
    let st_pre = xav_amir_mk_st(
        -16,
        0,
        3,
        4096,
        0,
        1515543125,
        0,
        None,
        0,
        0,
        HashMap::new(),
        map_put(HashMap::new(), 0, 2),
        1,
        0
    );
    let (okc, st_post, _errc) = xav_amir_step_inst(
    vec![9, "rt_b_car"],
    None,
    1515543125,
    0,
    0,
    st_pre,
    "u_call",
    0,
    0,
    None,
    HashMap::new(),
    rt_a,
    HashMap::new(),
    0
);
    if (!(al_eq(xav_rs_get(xav_rslots_merge(a18, 0), -160), true) &&
        al_eq(xav_rs_get(xav_rslots_merge(a19, 0), -168), true) &&
        al_eq(xav_rs_get(xav_rslots_merge(a19, f19), -168), true) &&
        al_eq(xav_rs_get(xav_rslots_merge(a19, a19), -168), sym("alloc")) &&
        al_eq(xav_rs_get(xav_rslots_merge(a37, 0), -312), true) &&
        al_eq(xav_rs_get(xav_rslots_merge(a38, 0), -320), true) &&
        al_eq(xav_rs_get(xav_rslots_merge(a39, 0), -328), true) &&
        al_eq(xav_rs_get(xav_rslots_merge(a39, f39), -328), true) &&
        al_eq(xav_rs_get(xav_rslots_merge(a39, a39), -328), sym("alloc")))) {
        (None, "rslots unit failed: slot 18/19/39 'alloc merge mismatch")
    } else if (!(numberp(d0) &&
        numberp(n0) &&
        numberp(cl0) &&
        al_eq(xav_rs_get(d0, -16), sym("adr")) &&
        al_eq(xav_rs_get(n0, -16), sym("nfx-nil")) &&
        al_eq(xav_rs_get(xav_rslots_merge(d0, t0), -16), sym("adr")) &&
        al_eq(xav_rs_get(xav_rslots_merge(d19, t19), -168), sym("adr")) &&
        al_eq(xav_rs_get(xav_rslots_merge(d0, cl0), -16), sym("clob")) &&
        al_eq(xav_rs_get(xav_rslots_merge(cl19, d19), -168), sym("clob")) &&
        al_eq(xav_rs_get(xav_rslots_merge(a19, d19), -168), sym("adr")) &&
        al_eq(xav_rs_get(xav_rslots_merge(d39, f39), -328), sym("adr")) &&
        al_eq(xav_rs_get(xav_rslots_merge(n0, 0), -16), sym("nfx-nil")) &&
        al_eq(xav_rs_get(xav_rslots_merge(n19, f19), -168), sym("nfx-nil")) &&
        al_eq(xav_rs_get(xav_rslots_merge(n39, f39), -328), sym("nfx-nil")) &&
        al_truthy(&(xav_amir_rslots_has_gc_p(d0, true, true, 1))) &&
        al_truthy(&(xav_amir_rslots_has_gc_p(cl0, true, true, 1))) &&
        (!(al_truthy(&(xav_amir_rslots_has_gc_p(n0, true, true, 1))))))) {
        (None, "rslots unit failed: packed 'clob/'adr/'nfx-nil lattice or GC-slot check mismatch")
    } else if (!(al_eq(xav_rs_get(c0, -16), sym("custom")) &&
        al_truthy(&(xav_amir_rslots_has_gc_p(c0, true, true, 1))) &&
        (xav_rs_get(xav_rslots_merge(f39, c39), -328)).is_none() &&
        (xav_rs_get(xav_rslots_drop_fx(f19), -168)).is_none())) {
        (None, "rslots unit failed: unknown tag overflow or drop-fx mismatch")
    } else if (!(al_truthy(&(okc)) && (al_at(st_post, 12) == 0) && ((al_at(st_post, 11)).len() == 0))) {
        (None, "ubnd unit failed: standalone xav-amir-step-inst did not clear rax ubnd on call")
    } else {
        (true, None)
    }
}

/// Run all positive Phase V1 policy checks against Tier A and (where marked) Tier B tables.
// local
fn xav_run_pol_pos_loop(cases: Vec<Val>, rt_a: Vec<Val>, rt_b: Vec<Val>, cnt: i64) -> Val {
    if cases.is_none() {
        (true, cnt, None)
    } else {
        let c = head(cases);
        let nm = nth(0, c);
        let also_b = nth(1, c);
        let dump = nth(2, c);
        let (ok1, m1, _a1, _f1, _i1) = xav_verify_air_form_rt(dump, rt_a);
        if ok1.is_none() {
            (None, cnt, concat("V1 policy positive failed (Tier A): ", nm, " -> ", m1))
        } else if al_truthy(&(also_b)) {
            let (ok2, m2, _a2, _f2, _i2) = xav_verify_air_form_rt(dump, rt_b);
            if ok2.is_none() {
                (None, cnt, concat("V1 policy positive failed (Tier B): ", nm, " -> ", m2))
            } else {
                xav_run_pol_pos_loop(tail(cases), rt_a, rt_b, al_wrap((cnt + 1)))
            }
        } else {
            xav_run_pol_pos_loop(tail(cases), rt_a, rt_b, al_wrap((cnt + 1)))
        }
    }
}

/// Run all negative Phase V1 policy checks, verifying every PoC fails with its pinned diagnostic substring.
// local
fn xav_run_pol_neg_loop(cases: Vec<Val>, rt_a: Vec<Val>, rt_b: Vec<Val>, cnt: i64) -> Val {
    if cases.is_none() {
        (true, cnt, None)
    } else {
        let c = head(cases);
        let nm = nth(0, c);
        let strict_only = nth(1, c);
        let dump = nth(2, c);
        let want = nth(3, c);
        let tbls = (if al_truthy(&(strict_only)) { rt_b } else { rt_a });
        let (ok, msg, _a, _f, _i) = xav_verify_air_form_rt(dump, tbls);
        if al_truthy(&(ok)) {
            (None, cnt, concat("V1 policy negative unexpectedly passed: ", nm))
        } else if (!(al_truthy(&(xav_str_contains_p(msg, want))))) {
            (None, cnt, concat("V1 policy negative wrong reason: ", nm, " (want \"", want, "\", got \"", msg, "\")"))
        } else {
            xav_run_pol_neg_loop(tail(cases), rt_a, rt_b, al_wrap((cnt + 1)))
        }
    }
}

/// Build a multi-function MIR dump fixture from an explicit list of function entries.
// local
fn xav_pol_fns_dump(fents: Vec<Val>) -> Vec<Val> {
    vec![sym("xa-air-mir-dump"), "v1pol", None, None, fents]
}

/// Positive V2 hardening regression fixtures (must pass both Tier A and Tier B --strict-unpriv).
// local
fn xav_pol_pos_v2_cases() -> Vec<Val> {
    vec![
        vec![
            "v2-pos-setcc-movzx-clears-llbl",
            true,
            xav_pol_dump("xfn_v2p7", 0, vec![
                vec![0, "xfn_v2p7"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 16],
                vec![15, 11, "xstr_v2p7"],
                vec![10, 7, 7],
                vec![140, "e", 11],
                vec![141, 11],
                vec![3, 5, -16, 11],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ],
        vec![
            "v2-pos-f64-to-str-raw-dead-rdi",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_v2p8a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v2p8a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![9, "xfn_v2p8b"],
                        vec![9, "rt_f64_to_str_raw"],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec!["xfn_v2p8b", 0, 80, true, vec![vec![0, "xfn_v2p8b"], vec![4, 0, 7], vec![21]]]
            ])
        ],
        vec![
            "v2-pos-multi-jtbl-rebounded",
            true,
            xav_pol_jtbl_dump("xfn_v2p9", 0, vec![
                vec![0, "xfn_v2p9"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![31, 0, 3],
                vec![15, 11, "xjtbl_v2p9a"],
                vec![44, 11, 11, 0],
                vec![60, 11],
                vec![0, "xjta_v2p9a"],
                vec![10, 0, 2],
                vec![5, "ae", "xjtd_v2p9b"],
                vec![15, 11, "xjtbl_v2p9b"],
                vec![44, 11, 11, 0],
                vec![60, 11],
                vec![0, "xjta_v2p9b"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, "xjtd_v2p9b"],
                vec![4, 0, 15],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ], vec![
                vec!["xjtbl_v2p9a", "xjta_v2p9a", "xjta_v2p9a", "xjtd_v2p9b", "xjtd_v2p9b"],
                vec!["xjtbl_v2p9b", "xjta_v2p9b", "xjtd_v2p9b"]
            ])
        ],
        vec![
            "v2-pos-mv2-caller-reads-rdx",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_v2p10a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v2p10a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![9, "xfn_v2p10b"],
                        vec![1, 0, 2],
                        vec![150, 224, 0],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_v2p10b",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v2p10b"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![4, 0, 8],
                        vec![4, 2, 16],
                        vec![4, 11, 2],
                        vec![71, 216, 11],
                        vec![14, 11, 5, 16],
                        vec![71, 224, 11],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ]
            ])
        ]
    ]
}

/// Negative V2 jump-table & bounds hardening regressions.
// local
fn xav_pol_neg_v2_jtbl_cases() -> Vec<Val> {
    vec![
        vec![
            "v2-neg-jtbl-clobber-ror64",
            None,
            xav_pol_jtbl_dump("xfn_v2n1", 0, vec![
                vec![0, "xfn_v2n1"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![10, 0, 2],
                vec![5, "ae", "xjtd_v2n1"],
                vec![183, 0, 1],
                vec![15, 11, "xjtbl_v2n1"],
                vec![44, 11, 11, 0],
                vec![60, 11],
                vec![0, "xjta_v2n1"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, "xjtd_v2n1"],
                vec![4, 0, 15],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ], vec![vec!["xjtbl_v2n1", "xjta_v2n1", "xjtd_v2n1"]]),
            "not proven in [0, 2)"
        ],
        vec![
            "v2-neg-jtbl-clobber-movsx",
            None,
            xav_pol_jtbl_dump("xfn_v2n2", 0, vec![
                vec![0, "xfn_v2n2"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![31, 0, 1],
                vec![145, 8, 0, 0],
                vec![15, 11, "xjtbl_v2n2"],
                vec![44, 11, 11, 0],
                vec![60, 11],
                vec![0, "xjta_v2n2"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, "xjtd_v2n2"],
                vec![4, 0, 15],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ], vec![vec!["xjtbl_v2n2", "xjta_v2n2", "xjtd_v2n2"]]),
            "not proven in [0, 2)"
        ],
        vec![
            "v2-neg-jtbl-cmp-rr",
            None,
            xav_pol_jtbl_dump("xfn_v2n3", 0, vec![
                vec![0, "xfn_v2n3"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 1, 2],
                vec![22, 0, 1],
                vec![5, "ae", "xjtd_v2n3"],
                vec![15, 11, "xjtbl_v2n3"],
                vec![44, 11, 11, 0],
                vec![60, 11],
                vec![0, "xjta_v2n3"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, "xjtd_v2n3"],
                vec![4, 0, 15],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ], vec![vec!["xjtbl_v2n3", "xjta_v2n3", "xjtd_v2n3"]]),
            "not proven in [0, 2)"
        ],
        vec![
            "v2-neg-jtbl-neg-cmp-imm",
            None,
            xav_pol_jtbl_dump("xfn_v2n4", 0, vec![
                vec![0, "xfn_v2n4"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![10, 0, -1],
                vec![5, "ae", "xjtd_v2n4"],
                vec![15, 11, "xjtbl_v2n4"],
                vec![44, 11, 11, 0],
                vec![60, 11],
                vec![0, "xjta_v2n4"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, "xjtd_v2n4"],
                vec![4, 0, 15],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ], vec![vec!["xjtbl_v2n4", "xjta_v2n4", "xjtd_v2n4"]]),
            "not proven in [0, 2)"
        ],
        vec![
            "v2-neg-jtbl-loop-widen",
            None,
            xav_pol_jtbl_dump("xfn_v2n5", 0, vec![
                vec![0, "xfn_v2n5"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 0, 0],
                vec![0, 10],
                vec![15, 11, "xjtbl_v2n5"],
                vec![44, 11, 11, 0],
                vec![60, 11],
                vec![0, "xjta_v2n5"],
                vec![11, 0, 1],
                vec![7, 10],
                vec![0, "xjtd_v2n5"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ], vec![vec!["xjtbl_v2n5", "xjta_v2n5", "xjtd_v2n5"]]),
            "not proven in [0, 2)"
        ],
        vec![
            "v2-neg-jtbl-multi-stale",
            None,
            xav_pol_jtbl_dump("xfn_v2n6", 0, vec![
                vec![0, "xfn_v2n6"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![31, 0, 3],
                vec![15, 11, "xjtbl_v2n6a"],
                vec![44, 11, 11, 0],
                vec![60, 11],
                vec![0, "xjta_v2n6a"],
                vec![15, 11, "xjtbl_v2n6b"],
                vec![44, 11, 11, 0],
                vec![60, 11],
                vec![0, "xjta_v2n6b"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, "xjtd_v2n6b"],
                vec![4, 0, 15],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ], vec![
                vec!["xjtbl_v2n6a", "xjta_v2n6a", "xjta_v2n6a", "xjtd_v2n6b", "xjtd_v2n6b"],
                vec!["xjtbl_v2n6b", "xjta_v2n6b", "xjtd_v2n6b"]
            ]),
            "exceeds table span 2"
        ],
        vec![
            "v2-neg-jtbl-oob-load-no-jmp",
            None,
            xav_pol_dump("xfn_v2n7", 0, vec![
                vec![0, "xfn_v2n7"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![15, 11, "xjtbl_v2n7"],
                vec![44, 0, 11, 7],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "missing jump-table metadata"
        ],
        vec![
            "v2-neg-jtbl-quad-label",
            None,
            xav_pol_dump("xfn_v2n8", 0, vec![
                vec![0, "xfn_v2n8"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![47, "xjtbl_v2n8"]
            ]),
            "quad-label data word names a non-entry code label or forbidden runtime label"
        ],
        vec![
            "v2-neg-float-imm-mov",
            None,
            xav_pol_dump("xfn_v2n9", 0, vec![
                vec![0, "xfn_v2n9"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 0, 1.5],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "invalid mov-ri operand/imm64"
        ]
    ]
}

/// Negative V2 Tier A/B allowlist, staged-array, NHR unwind, and inter-procedural provenance regressions.
// local
fn xav_pol_neg_v2_policy_cases() -> Vec<Val> {
    vec![
        vec![
            "v2-neg-strict-syscall",
            true,
            xav_pol_dump("xfn_v2n10", 0, vec![
                vec![0, "xfn_v2n10"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 0, 39],
                vec![53],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "forbidden raw syscall under --strict-unpriv"
        ],
        vec![
            "v2-neg-strict-cross-xclo-lrip",
            true,
            xav_pol_dump("xfn_v2n11", 0, vec![
                vec![0, "xfn_v2n11"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![15, 0, "std_xclo:write_file"],
                vec![11, 0, 4],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "forbidden cross-unit lea-rip under --strict-unpriv: std_xclo:write_file"
        ],
        vec![
            "v2-neg-strict-bare-xclo-lrip",
            true,
            xav_pol_dump("xfn_v2n12", 0, vec![
                vec![0, "xfn_v2n12"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![15, 0, "xclo:write_file"],
                vec![11, 0, 4],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "forbidden cross-unit lea-rip under --strict-unpriv: xclo:write_file"
        ],
        vec![
            "v2-neg-strict-cross-xclo-quad",
            true,
            xav_pol_dump("xfn_v2n13", 0, vec![
                vec![0, "xfn_v2n13"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![47, "std_xclo:write_file"]
            ]),
            "quad-label data word names a non-entry code label or forbidden runtime label: std_xclo:write_file"
        ],
        vec![
            "v2-neg-strict-cross-rrip",
            true,
            xav_pol_dump("xfn_v2n14", 0, vec![
                vec![0, "xfn_v2n14"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![16, 0, "std_xq_1"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "forbidden cross-unit mov-rrip under --strict-unpriv: std_xq_1"
        ],
        vec![
            "v2-neg-tierA-sha256-shani",
            None,
            xav_pol_dump("xfn_v2n15", 0, vec![
                vec![0, "xfn_v2n15"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 7, 4096],
                vec![4, 6, 8192],
                vec![4, 2, 1],
                vec![9, "rt_sha256_blocks_shani"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "non-user-callable runtime routine: rt_sha256_blocks_shani"
        ],
        vec![
            "v2-neg-tierA-acr-tcp-read-core",
            None,
            xav_pol_dump("xfn_v2n16", 0, vec![
                vec![0, "xfn_v2n16"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 7, 4096],
                vec![9, "rt_acr_tcp_read_core"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "non-user-callable runtime routine: rt_acr_tcp_read_core"
        ],
        vec![
            "v2-neg-tierA-ffi-memcpy-raw",
            None,
            xav_pol_dump("xfn_v2n17", 0, vec![
                vec![0, "xfn_v2n17"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 7, 4096],
                vec![4, 6, 8192],
                vec![4, 2, 8],
                vec![9, "rt_ffi_memcpy_raw"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "non-user-callable runtime routine: rt_ffi_memcpy_raw"
        ],
        vec![
            "v2-neg-rt-b-error-staged",
            None,
            xav_pol_dump("xfn_v2n18", 0, vec![
                vec![0, "xfn_v2n18"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 7, 999999],
                vec![70, 6, 0],
                vec![9, "rt_b_error"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "is not a counted frame pointer for rt_b_error"
        ],
        vec![
            "v2-neg-staged-below-rsp",
            None,
            xav_pol_dump("xfn_v2n19", 0, vec![
                vec![0, "xfn_v2n19"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1000],
                vec![4, 7, 100],
                vec![14, 6, 5, -8000],
                vec![9, "rt_b_fx_sub_v"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "below allocated stack rsp for rt_b_fx_sub_v"
        ],
        vec![
            "v2-neg-staged-raw-slot",
            None,
            xav_pol_dump("xfn_v2n20", 1, vec![
                vec![0, "xfn_v2n20"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1],
                vec![12, 4, 8],
                vec![4, 0, 1],
                vec![3, 5, -16, 0],
                vec![4, 7, 1],
                vec![14, 6, 5, -16],
                vec![9, "rt_b_fx_sub_v"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "contains raw/uninit slot for rt_b_fx_sub_v"
        ],
        vec![
            "v2-neg-staged-zero-cnt-frame",
            None,
            xav_pol_dump("xfn_v2n21", 1, vec![
                vec![0, "xfn_v2n21"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1],
                vec![12, 4, 8],
                vec![142, 5, -16, 7],
                vec![4, 7, 0],
                vec![14, 6, 5, 8],
                vec![9, "rt_b_vec"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "frame pointer passed in rsi to rt_b_vec"
        ],
        vec![
            "v2-neg-nhr-catch-ret-r12",
            None,
            xav_pol_dump("xfn_v2n22", 0, vec![
                vec![0, "xfn_v2n22"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1515870755],
                vec![12, 4, 32],
                vec![3, 5, -16, 12],
                vec![3, 5, -24, 13],
                vec![4, 12, 4096],
                vec![4, 13, 8192],
                vec![4, 7, 7],
                vec![4, 2, 7],
                vec![70, 9, 208],
                vec![10, 9, 0],
                vec![5, "e", "rt_unwind_return"],
                vec![4, 11, 2],
                vec![71, 216, 11],
                vec![2, 10, 9, 16],
                vec![71, 224, 10],
                vec![2, 10, 9, 0],
                vec![71, 208, 10],
                vec![2, 5, 9, 8],
                vec![2, 4, 9, 16],
                vec![2, 11, 9, 24],
                vec![1, 0, 7],
                vec![60, 11]
            ]),
            "xfn_v2n22@3: R4 violation: no-heap-regs frame header push-i 1515870755 outside no-heap-regs function"
        ],
        vec![
            "v2-neg-user-call-tc-launder",
            None,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_v2n23a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v2n23a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![70, 7, 0],
                        vec![9, "xfn_v2n23b"],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_v2n23b",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_v2n23b"], vec![4, 0, 0], vec![3, 7, 320, 0], vec![4, 0, 7], vec![21]]
                ]
            ]),
            "thread-context pointer passed in rdi to xfn_v2n23b"
        ],
        vec![
            "v2-neg-user-call-frame-launder",
            None,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_v2n24a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v2n24a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![14, 7, 5, 8],
                        vec![9, "xfn_v2n24b"],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_v2n24b",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_v2n24b"], vec![4, 0, 0], vec![3, 7, 0, 0], vec![4, 0, 7], vec![21]]
                ]
            ]),
            "frame pointer passed in rdi to xfn_v2n24b"
        ],
        vec![
            "v2-neg-ret-tc-launder",
            None,
            xav_pol_fns_dump(vec![
                vec!["xfn_v2n25a", 0, 80, true, vec![vec![0, "xfn_v2n25a"], vec![70, 0, 0], vec![21]]],
                vec![
                    "xfn_v2n25b",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v2n25b"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![9, "xfn_v2n25a"],
                        vec![4, 6, 0],
                        vec![3, 0, 320, 6],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ]
            ]),
            "thread-context pointer passed in rax to <return>"
        ],
        vec![
            "v2-neg-ret-mv-tc-launder",
            None,
            xav_pol_dump("xfn_v2n26", 0, vec![
                vec![0, "xfn_v2n26"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 0, 7],
                vec![70, 2, 0],
                vec![4, 11, 2],
                vec![71, 216, 11],
                vec![14, 11, 5, 16],
                vec![71, 224, 11],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "thread-context pointer passed in rdx to <mv-return>"
        ],
        vec![
            "v2-neg-clob-dead-rdx-deref",
            None,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_v2n27a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v2n27a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![9, "xfn_v2n27b"],
                        vec![4, 6, 0],
                        vec![3, 2, 320, 6],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_v2n27b",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_v2n27b"], vec![70, 2, 0], vec![4, 0, 7], vec![21]]
                ]
            ]),
            "memory access through call-clobbered register rdx"
        ],
        vec![
            "v2-neg-clob-dead-spill-reload",
            None,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_v2n28a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v2n28a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![12, 4, 16],
                        vec![9, "xfn_v2n28b"],
                        vec![3, 5, -16, 6],
                        vec![2, 10, 5, -16],
                        vec![4, 7, 0],
                        vec![3, 10, 320, 7],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_v2n28b",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_v2n28b"], vec![70, 6, 0], vec![4, 0, 7], vec![21]]
                ]
            ]),
            "memory access through call-clobbered register r10"
        ]
    ]
}

/// Build a chain of `n` functions `xfn_v3c<i>` (i = 0..n-1, caller first) where each calls the next and the last
/// reads rsi on entry, so rsi is live into `xfn_v3c0` only through n - 1 inter-procedural propagation steps.
// local
fn xav_pol_v3_chain(i: i64, n: i64, acc: Vec<Val>) -> Vec<Val> {
    if (i < 0) {
        acc
    } else {
        let nm = concat("xfn_v3c", i.to_string());
        xav_pol_v3_chain(al_wrap((i - 1)), n, cons(
            vec![
                nm,
                0,
                80,
                true,
                if (i == al_wrap((n - 1))) {
                    vec![vec![0, nm], vec![1, 0, 6], vec![21]]
                } else {
                    vec![
                        vec![0, nm],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![9, concat("xfn_v3c", (al_wrap((i + 1))).to_string())],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                }
            ],
            acc
        ))
    }
}

/// Positive Opus review regressions: dead call-clobbered registers a tail callee never reads may be forwarded.
// local
fn xav_pol_pos_v3_cases() -> Vec<Val> {
    vec![
        vec![
            "v3-pos-tg-dead-unread",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_v3p1a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3p1a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![4, 7, 7],
                        vec![9, "xfn_v3p1h"],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![4, 7, 7],
                        vec![15, 11, "xfn_v3p1g"],
                        vec![7, "rt_tail_guard"]
                    ]
                ],
                vec!["xfn_v3p1h", 0, 80, true, vec![vec![0, "xfn_v3p1h"], vec![70, 6, 0], vec![4, 0, 7], vec![21]]],
                vec!["xfn_v3p1g", 0, 80, true, vec![vec![0, "xfn_v3p1g"], vec![1, 0, 7], vec![21]]]
            ])
        ],
        vec![
            "v3-pos-tailjmp-dead-unread",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_v3p2a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3p2a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![4, 7, 7],
                        vec![9, "xfn_v3p2h"],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![4, 7, 7],
                        vec![7, "xfn_v3p2g"]
                    ]
                ],
                vec![
                    "xfn_v3p2h",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_v3p2h"], vec![70, 6, 0], vec![70, 1, 0], vec![4, 0, 7], vec![21]]
                ],
                vec!["xfn_v3p2g", 0, 80, true, vec![vec![0, "xfn_v3p2g"], vec![1, 0, 7], vec![21]]]
            ])
        ],
        vec![
            "v3-pos-clo-arity-guarded",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_v3p3a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3p3a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![4, 7, 7],
                        vec![9, "xfn_v3p3h"],
                        vec![4, 7, 7],
                        vec![9, "xfn_v3p3f"],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec!["xfn_v3p3h", 0, 80, true, vec![vec![0, "xfn_v3p3h"], vec![70, 6, 0], vec![4, 0, 7], vec![21]]],
                vec![
                    "xfn_v3p3f",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3p3f"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![14, 10, 7, -4],
                        vec![13, 10, 7],
                        vec![5, "ne", "rt_type_err"],
                        vec![2, 10, 7, 12],
                        vec![10, 10, 0],
                        vec![5, "ne", "rt_type_err"],
                        vec![1, 10, 7],
                        vec![2, 0, 10, 4],
                        vec![59, 0],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ]
            ])
        ],
        vec![
            "v3-pos-ffi-allowlisted",
            None,
            xav_pol_dump("xfn_v3p4", 0, vec![
                vec![0, "xfn_v3p4"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![9, "rt_ffi_null_ptr"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ],
        vec![
            "v3-pos-ffi-exact-arity-dead-unused",
            None,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_v3p5",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3p5"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![4, 7, 7],
                        vec![9, "xfn_v3p5h"],
                        vec![4, 7, 0],
                        vec![4, 6, 0],
                        vec![9, "rt_ffi_read_u8"],
                        vec![4, 7, 0],
                        vec![4, 6, 0],
                        vec![4, 2, 0],
                        vec![9, "rt_ffi_write_u8"],
                        vec![4, 0, 0],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_v3p5h",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3p5h"],
                        vec![70, 6, 0],
                        vec![70, 2, 0],
                        vec![70, 1, 0],
                        vec![70, 8, 0],
                        vec![4, 0, 7],
                        vec![21]
                    ]
                ]
            ])
        ],
        vec![
            "v3-pos-bitcast-exact-arity-dead-unused",
            None,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_v3p6",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3p6"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![4, 7, 7],
                        vec![9, "xfn_v3p6h"],
                        vec![4, 7, 0],
                        vec![9, "rt_b_f64_to_bits"],
                        vec![4, 7, 0],
                        vec![9, "rt_b_bits_to_f64"],
                        vec![4, 0, 0],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_v3p6h",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3p6h"],
                        vec![70, 6, 0],
                        vec![70, 2, 0],
                        vec![70, 1, 0],
                        vec![70, 8, 0],
                        vec![70, 9, 0],
                        vec![4, 0, 7],
                        vec![21]
                    ]
                ]
            ])
        ]
    ]
}

/// Negative Opus review regressions over the ported V2 soundness fixes (holes left open by the original port).
// local
fn xav_pol_neg_v3_cases() -> Vec<Val> {
    vec![
        vec![
            "v3-neg-arity-xxh64-rcx",
            None,
            xav_pol_dump("xfn_v3n1", 0, vec![
                vec![0, "xfn_v3n1"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 7, 7],
                vec![4, 6, 7],
                vec![4, 2, 7],
                vec![70, 1, 0],
                vec![9, "rt_b_bytes_xxh64"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "thread-context pointer passed in rcx to rt_b_bytes_xxh64"
        ],
        vec![
            "v3-neg-trap-leaf-rsp-reload",
            None,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_v3n2a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3n2a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![70, 7, 0],
                        vec![9, "xfn_v3n2b"],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_v3n2b",
                    1,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3n2b"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 1],
                        vec![12, 4, 8],
                        vec![3, 5, -16, 7],
                        vec![7, ".Lv3n2"],
                        vec![0, ".Lv3n2"],
                        vec![2, 0, 4, 0],
                        vec![3, 0, 0, 0],
                        vec![9, "rt_type_err"]
                    ]
                ]
            ]),
            "thread-context pointer passed in rdi to xfn_v3n2b"
        ],
        vec![
            "v3-neg-long-chain-liveness",
            None,
            xav_pol_fns_dump(cons(
                vec![
                    "xfn_v3n3",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3n3"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![70, 6, 0],
                        vec![9, "xfn_v3c0"],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                xav_pol_v3_chain(19, 20, None)
            )),
            "thread-context pointer passed in rsi to xfn_v3c0"
        ],
        vec![
            "v3-neg-mvmin-indirect-tail",
            None,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_v3n4a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3n4a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![4, 7, 0],
                        vec![9, "xfn_v3n4b"],
                        vec![1, 0, 2],
                        vec![150, 224, 0],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_v3n4b",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3n4b"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![10, 7, 0],
                        vec![5, "e", ".Lv3n4"],
                        vec![4, 0, 8],
                        vec![4, 2, 16],
                        vec![4, 11, 2],
                        vec![71, 216, 11],
                        vec![14, 11, 5, 16],
                        vec![71, 224, 11],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21],
                        vec![0, ".Lv3n4"],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![2, 11, 7, 8],
                        vec![4, 10, 7],
                        vec![60, 11]
                    ]
                ]
            ]),
            "call-clobbered register passed in rax to <return>"
        ],
        vec![
            "v3-neg-mv-publish-then-call",
            None,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_v3n5a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3n5a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![4, 0, 8],
                        vec![4, 2, 16],
                        vec![4, 11, 2],
                        vec![71, 216, 11],
                        vec![14, 11, 5, 16],
                        vec![71, 224, 11],
                        vec![9, "xfn_v3n5b"],
                        vec![4, 0, 8],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec!["xfn_v3n5b", 0, 80, true, vec![vec![0, "xfn_v3n5b"], vec![4, 0, 7], vec![21]]]
            ]),
            "call-clobbered register returned via published MV return"
        ],
        vec![
            "v3-neg-unwind-deliver-dead-rdi",
            None,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_v3n6a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3n6a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![9, "xfn_v3n6b"],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![7, "rt_unwind_return"]
                    ]
                ],
                vec!["xfn_v3n6b", 0, 80, true, vec![vec![0, "xfn_v3n6b"], vec![70, 7, 0], vec![4, 0, 7], vec![21]]]
            ]),
            "catch-return value rdi is a call-clobbered dead register"
        ],
        vec![
            "v3-neg-handler-dead-rsi",
            None,
            xav_pol_dump("xfn_v3n7", 0, append(
                vec![vec![0, "xfn_v3n7"], vec![18, 5], vec![1, 5, 4], vec![20, 0]],
                append(
                    xav_amir_catch_enter_seq(12, 9, 11),
                    vec![
                        vec![4, 7, 7],
                        vec![4, 6, 7],
                        vec![9, "rt_type_err"],
                        vec![0, 12],
                        vec![2, 0, 6, 0],
                        vec![9, "rt_type_err"]
                    ]
                )
            )),
            "memory access through call-clobbered register rsi"
        ],
        vec![
            "v3-neg-tg-forward-dead",
            None,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_v3n8a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3n8a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![4, 7, 7],
                        vec![9, "xfn_v3n8h"],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![4, 7, 7],
                        vec![15, 11, "xfn_v3n8g"],
                        vec![7, "rt_tail_guard"]
                    ]
                ],
                vec!["xfn_v3n8h", 0, 80, true, vec![vec![0, "xfn_v3n8h"], vec![70, 6, 0], vec![4, 0, 7], vec![21]]],
                vec!["xfn_v3n8g", 0, 80, true, vec![vec![0, "xfn_v3n8g"], vec![1, 0, 6], vec![21]]]
            ]),
            "call-clobbered register rsi forwarded through rt_tail_guard to xfn_v3n8g"
        ],
        vec![
            "v3-neg-rep-movs-dead-rcx",
            None,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_v3n9a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3n9a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![9, "xfn_v3n9b"],
                        vec![4, 6, 4096],
                        vec![4, 7, 8192],
                        vec![54],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec!["xfn_v3n9b", 0, 80, true, vec![vec![0, "xfn_v3n9b"], vec![4, 0, 7], vec![21]]]
            ]),
            "rep movs through call-clobbered rcx/rsi/rdi"
        ],
        vec![
            "v3-neg-clob-partial-reload",
            None,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_v3n10a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3n10a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![12, 4, 16],
                        vec![9, "xfn_v3n10b"],
                        vec![3, 5, -16, 6],
                        vec![38, 0, 5, -16],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_v3n10b",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_v3n10b"], vec![70, 6, 0], vec![4, 0, 7], vec![21]]
                ]
            ]),
            "partial, vector or atomic access to a call-clobbered spill slot"
        ],
        vec![
            "v3-neg-clob-xchg-reload",
            None,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_v3n11a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3n11a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![12, 4, 16],
                        vec![9, "xfn_v3n11b"],
                        vec![3, 5, -16, 6],
                        vec![4, 0, 7],
                        vec![73, 5, -16, 0],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_v3n11b",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_v3n11b"], vec![70, 6, 0], vec![4, 0, 7], vec![21]]
                ]
            ]),
            "partial, vector or atomic access to a call-clobbered spill slot"
        ],
        vec![
            "v3-neg-clo-arity-unguarded",
            None,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_v3n12a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3n12a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![4, 7, 7],
                        vec![70, 6, 0],
                        vec![9, "xfn_v3n12f"],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_v3n12f",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3n12f"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![2, 10, 7, 12],
                        vec![10, 10, 0],
                        vec![2, 0, 7, 4],
                        vec![59, 0],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ]
            ]),
            "thread-context pointer passed in rsi to xfn_v3n12f"
        ],
        vec![
            "v3-neg-mv-count-overwritten",
            None,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_v3n13a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3n13a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![9, "xfn_v3n13b"],
                        vec![4, 6, 0],
                        vec![3, 2, 320, 6],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_v3n13b",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3n13b"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![4, 0, 8],
                        vec![70, 2, 0],
                        vec![4, 1, 16],
                        vec![4, 8, 16],
                        vec![150, 216, 4],
                        vec![14, 11, 5, 16],
                        vec![71, 224, 11],
                        vec![150, 216, 1],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ]
            ]),
            "memory access through call-clobbered register rdx"
        ],
        vec![
            "v3-neg-ffi-not-allowlisted",
            None,
            xav_pol_dump("xfn_v3n14", 0, vec![
                vec![0, "xfn_v3n14"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![9, "rt_ffi_trap_msg"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "non-user-callable runtime routine: rt_ffi_trap_msg"
        ],
        vec![
            "v3-neg-ffi-dead-live-arg",
            None,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_v3n15",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3n15"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![4, 7, 7],
                        vec![9, "xfn_v3n15h"],
                        vec![4, 7, 0],
                        vec![9, "rt_ffi_read_u8"],
                        vec![4, 0, 0],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_v3n15h",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_v3n15h"], vec![70, 6, 0], vec![4, 0, 7], vec![21]]
                ]
            ]),
            "call-clobbered register passed in rsi to rt_ffi_read_u8"
        ],
        vec![
            "v3-neg-arity-dot-sel-dead-rdx",
            None,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_v3n16",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_v3n16"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![4, 7, 7],
                        vec![9, "xfn_v3n16h"],
                        vec![4, 7, 0],
                        vec![4, 6, 0],
                        vec![9, "rt_b_f64_vec_dot_sel"],
                        vec![4, 0, 0],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_v3n16h",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_v3n16h"], vec![70, 2, 0], vec![4, 0, 7], vec![21]]
                ]
            ]),
            "call-clobbered register passed in rdx to rt_b_f64_vec_dot_sel"
        ]
    ]
}

/// Advance deterministic 31-bit LCG state for reproducible adversarial MIR fuzz generation.
// local
fn xav_fuzz_next(s: i64) -> i64 {
    (al_wrap((al_wrap((s * 1103515245)) + 12345)) & 2147483647)
}

/// Pick an element from non-empty list `xs` indexed by `s mod (len xs)`.
// local
fn xav_fuzz_pick(xs: Vec<Val>, s: i64) -> Val {
    nth(al_mod(s, xav_list_len(xs)), xs)
}

/// Family A generator: craft an unsound jump-table dispatch with randomized index reg, clobber op, or bad guard.
// local
fn xav_fuzz_gen_jtbl_neg(i: i64, s: i64) -> Vec<Val> {
    let s1 = xav_fuzz_next(s);
    let s2 = xav_fuzz_next(s1);
    let ireg = xav_fuzz_pick(vec![0, 1, 2, 6, 7, 8, 9, 10], s);
    let mode = al_mod(s1, 5);
    let fname = concat("xfn_fza_", i.to_string());
    let tlbl = concat("xjtbl_fza_", i.to_string());
    let albl = concat("xjta_fza_", i.to_string());
    let dlbl = concat("xjtd_fza_", i.to_string());
    let span = al_wrap((2 + al_mod(s2, 4)));
    let clob_ins = xav_fuzz_pick(vec![
        vec![183, ireg, 1],
        vec![145, 8, ireg, ireg],
        vec![145, 32, ireg, ireg],
        vec![140, "e", ireg],
        vec![36, ireg, 1],
        vec![34, ireg, 1],
        vec![11, ireg, 1],
        vec![12, ireg, 1],
        vec![56, ireg, ireg],
        vec![137, ireg, 3],
        vec![138, ireg],
        vec![61, ireg],
        vec![62, ireg]
    ], s2);
    let bad_cc = xav_fuzz_pick(vec!["g", "ge", "l", "le", "ne", "s", "ns", "o", "no"], s2);
    let guard_seq = {
        match mode {
            0 => {
                vec![vec![10, ireg, span], vec![5, "ae", dlbl], clob_ins]
            }
            1 => {
                vec![vec![10, ireg, span], vec![5, bad_cc, dlbl]]
            }
            2 => {
                vec![vec![10, ireg, al_wrap((span + 1))], vec![5, "ae", dlbl]]
            }
            3 => {
                vec![vec![10, ireg, -1], vec![5, "ae", dlbl]]
            }
            _ => {
                vec![vec![13, ireg, al_wrap((span - 1))]]
            }
        }
    };
    let slots = xav_fuzz_mk_slots(span, albl, dlbl, None);
    xav_pol_jtbl_dump(fname, 0, append(
        vec![vec![0, fname], vec![18, 5], vec![1, 5, 4], vec![20, 0]],
        guard_seq,
        vec![
            vec![15, 11, tlbl],
            vec![44, 11, 11, ireg],
            vec![60, 11],
            vec![0, albl],
            vec![4, 0, 7],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21],
            vec![0, dlbl],
            vec![4, 0, 15],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ]
    ), vec![cons(tlbl, slots)])
}

/// Build a jump-table target list of length `span` alternating `albl` and `dlbl`.
// local
fn xav_fuzz_mk_slots(span: i64, albl: String, dlbl: String, acc: Vec<Val>) -> Vec<Val> {
    if (span <= 0) {
        acc
    } else {
        xav_fuzz_mk_slots(al_wrap((span - 1)), albl, dlbl, cons((if (span == 1) { dlbl } else { albl }), acc))
    }
}

/// Family B generator: craft a forbidden Tier A internal or Tier B --strict-unpriv transfer/data-word bypass.
// local
fn xav_fuzz_gen_sym_neg(i: i64, s: i64) -> (bool, Vec<Val>) {
    let s1 = xav_fuzz_next(s);
    let strict_only = (al_mod(s, 2) == 1);
    let fname = concat("xfn_fzb_", i.to_string());
    let tier_a_bad = vec![
        "rt_pal_mprotect",
        "rt_gc_run",
        "rt_sha256_blocks_shani",
        "rt_sha1_blocks_shani",
        "rt_crc32c_hw",
        "rt_cstr_to_num",
        "rt_acr_tcp_read_core",
        "rt_acr_node_write_frame",
        "rt_acr_recv_mbox_impl",
        "rt_ffi_memcpy_raw",
        "rt_ffi_cleanup_free_node",
        "rt_w1s_mmap_anon",
        "rt_w2s_install_jit"
    ];
    let tier_b_bad = vec![
        "rt_ffi_read_u8",
        "rt_b_write_file",
        "rt_b_sys_exec",
        "rt_b_par_run",
        "rt_acr_spawn",
        "std_xfn:print_line",
        "o9a_xfn_evil"
    ];
    let tier_b_lrip = vec![
        "rt_clo_write_file",
        "rt_clo_sys_exec",
        "std_xclo:write_file",
        "xclo:ext_io",
        "std_xfn:print_line",
        "std_xjtbl_1"
    ];
    let op_mode = al_mod(s1, 4);
    if al_truthy(&(strict_only)) {
        cons(
            true,
            xav_pol_dump(fname, 0, {
                match op_mode {
                    0 => {
                        vec![
                            vec![0, fname],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![4, 0, 39],
                            vec![53],
                            vec![4, 0, 7],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    }
                    1 => {
                        vec![
                            vec![0, fname],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![9, xav_fuzz_pick(tier_b_bad, s1)],
                            vec![4, 0, 7],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    }
                    2 => {
                        vec![
                            vec![0, fname],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![15, 0, xav_fuzz_pick(tier_b_lrip, s1)],
                            vec![11, 0, 4],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    }
                    _ => {
                        vec![
                            vec![0, fname],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![4, 0, 7],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21],
                            vec![47, xav_fuzz_pick(tier_b_lrip, s1)]
                        ]
                    }
                }
            })
        )
    } else {
        cons(
            None,
            xav_pol_dump(fname, 0, vec![
                vec![0, fname],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![9, xav_fuzz_pick(tier_a_bad, s1)],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        )
    }
}

/// Family C generator: craft an unsound staged-array call violating count, alignment, rsp, header, or raw-slot bounds.
// local
fn xav_fuzz_gen_staged_neg(i: i64, s: i64) -> Vec<Val> {
    let s1 = xav_fuzz_next(s);
    let fname = concat("xfn_fzc_", i.to_string());
    let tgt = xav_fuzz_pick(vec![
        "rt_b_vec",
        "rt_b_list",
        "rt_b_add",
        "rt_b_apply",
        "rt_b_funcall",
        "rt_b_fx_sub_v",
        "rt_b_error",
        "rt_call_clo"
    ], s);
    let is_clo = (tgt == "rt_call_clo");
    let creg = (if al_truthy(&(is_clo)) { 6 } else { 7 });
    let breg = (if al_truthy(&(is_clo)) { 2 } else { 6 });
    let mode = al_mod(s1, 6);
    let setup = {
        match mode {
            0 => {
                vec![vec![20, 1], vec![12, 4, 8], vec![142, 5, -16, 7], vec![4, creg, 2], vec![14, breg, 5, -16]]
            }
            1 => {
                vec![vec![20, 1], vec![12, 4, 8], vec![142, 5, -16, 7], vec![4, creg, -1], vec![14, breg, 5, -16]]
            }
            2 => {
                vec![
                    vec![20, 1],
                    vec![12, 4, 8],
                    vec![142, 5, -16, 7],
                    vec![4, creg, 2147483647],
                    vec![14, breg, 5, -16]
                ]
            }
            3 => {
                vec![
                    vec![20, 2],
                    vec![12, 4, 16],
                    vec![142, 5, -16, 7],
                    vec![142, 5, -24, 7],
                    vec![4, creg, 1],
                    vec![14, breg, 5, -20]
                ]
            }
            4 => {
                vec![vec![20, 1], vec![12, 4, 8], vec![142, 5, -16, 7], vec![4, creg, 1], vec![4, breg, 4096]]
            }
            _ => {
                vec![vec![20, 1], vec![12, 4, 8], vec![142, 5, -16, 1], vec![4, creg, 1], vec![14, breg, 5, -16]]
            }
        }
    };
    xav_pol_dump(fname, 1, append(
        vec![vec![0, fname], vec![18, 5], vec![1, 5, 4]],
        setup,
        vec![vec![9, tgt], vec![4, 0, 7], vec![1, 4, 5], vec![19, 5], vec![21]]
    ))
}

/// Family D generator: craft a 2-function provenance or call-clobber smuggling attack.
// local
fn xav_fuzz_gen_prov_neg(i: i64, s: i64) -> Vec<Val> {
    let s1 = xav_fuzz_next(s);
    let fa = concat("xfn_fzd_a_", i.to_string());
    let fb = concat("xfn_fzd_b_", i.to_string());
    let areg = xav_fuzz_pick(vec![7, 6, 2, 1, 8, 9], s);
    let mode = al_mod(s1, 4);
    match mode {
        0 => {
            xav_pol_fns_dump(vec![
                vec![
                    fa,
                    0,
                    80,
                    true,
                    vec![
                        vec![0, fa],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![70, areg, 0],
                        vec![9, fb],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    fb,
                    0,
                    80,
                    true,
                    vec![vec![0, fb], vec![4, 0, 0], vec![3, areg, 320, 0], vec![4, 0, 7], vec![21]]
                ]
            ])
        }
        1 => {
            xav_pol_fns_dump(vec![
                vec![
                    fa,
                    0,
                    80,
                    true,
                    vec![
                        vec![0, fa],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![14, areg, 5, 8],
                        vec![9, fb],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    fb,
                    0,
                    80,
                    true,
                    vec![vec![0, fb], vec![4, 0, 0], vec![3, areg, 0, 0], vec![4, 0, 7], vec![21]]
                ]
            ])
        }
        2 => {
            xav_pol_fns_dump(vec![
                vec![fa, 0, 80, true, vec![vec![0, fa], vec![70, 0, 0], vec![21]]],
                vec![
                    fb,
                    0,
                    80,
                    true,
                    vec![
                        vec![0, fb],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![9, fa],
                        vec![4, 6, 0],
                        vec![3, 0, 320, 6],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ]
            ])
        }
        _ => {
            xav_pol_fns_dump(vec![
                vec![
                    fa,
                    0,
                    80,
                    true,
                    vec![
                        vec![0, fa],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![9, fb],
                        vec![4, 11, 0],
                        vec![3, areg, 320, 11],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![fb, 0, 80, true, vec![vec![0, fb], vec![70, areg, 0], vec![4, 0, 7], vec![21]]]
            ])
        }
    }
}

/// Family E generator: craft a randomized VALID pure MIR function (must pass both Tier A and Tier B --strict-unpriv);
/// its input register is never r10, which a root entrypoint may not read (xav-env-ungrounded).
// local
fn xav_fuzz_gen_valid_pos(i: i64, s: i64) -> Vec<Val> {
    let s1 = xav_fuzz_next(s);
    let fname = concat("xfn_fze_", i.to_string());
    let tlbl = concat("xjtbl_fze_", i.to_string());
    let albl = concat("xjta_fze_", i.to_string());
    let dlbl = concat("xjtd_fze_", i.to_string());
    let ireg = xav_fuzz_pick(vec![0, 1, 2, 6, 7, 8, 9], s);
    let mode = al_mod(s1, 4);
    match mode {
        0 => {
            let span = al_wrap((2 + al_mod(s, 5)));
            xav_pol_jtbl_dump(fname, 0, vec![
                vec![0, fname],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![10, ireg, span],
                vec![5, "ae", dlbl],
                vec![15, 11, tlbl],
                vec![44, 11, 11, ireg],
                vec![60, 11],
                vec![0, albl],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, dlbl],
                vec![4, 0, 15],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ], vec![cons(tlbl, xav_fuzz_mk_slots(span, albl, dlbl, None))])
        }
        1 => {
            xav_pol_jtbl_dump(fname, 0, vec![
                vec![0, fname],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![31, ireg, 3],
                vec![15, 11, tlbl],
                vec![44, 11, 11, ireg],
                vec![60, 11],
                vec![0, albl],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, dlbl],
                vec![4, 0, 15],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ], vec![cons(tlbl, xav_fuzz_mk_slots(4, albl, dlbl, None))])
        }
        2 => {
            xav_pol_dump(fname, 2, vec![
                vec![0, fname],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 2],
                vec![12, 4, 16],
                vec![142, 5, -16, 7],
                vec![142, 5, -24, 8],
                vec![4, 7, 2],
                vec![14, 6, 5, -24],
                vec![9, "rt_b_vec"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        }
        _ => {
            xav_pol_dump(fname, 0, vec![
                vec![0, fname],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 16],
                vec![15, 11, "xstr_fze"],
                vec![10, ireg, 7],
                vec![140, "e", 11],
                vec![141, 11],
                vec![3, 5, -16, 11],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        }
    }
}

/// Execute `n` deterministic fuzz seeds across Families A-E, failing closed on any unsound accept or false reject.
// local
fn xav_pol_fuzz_loop(i: i64, s: i64, rt_a: Vec<Val>, rt_b: Vec<Val>) -> (bool, i64, Option<String>) {
    if (i >= 160) {
        (true, i, None)
    } else {
        let s1 = xav_fuzz_next(s);
        if (i < 40) {
            let (ok, _m, _a, _f, _i) = xav_verify_air_form_rt(xav_fuzz_gen_jtbl_neg(i, s), rt_a);
            if al_truthy(&(ok)) {
                (None, i, concat("V2 fuzz Family A unexpectedly passed seed=", i.to_string()))
            } else {
                xav_pol_fuzz_loop(al_wrap((i + 1)), s1, rt_a, rt_b)
            }
        } else if (i < 80) {
            let c = xav_fuzz_gen_sym_neg(i, s);
            let (ok, _m, _a, _f, _i) = xav_verify_air_form_rt(tail(c), (if al_truthy(&(head(c))) { rt_b } else { rt_a }));
            if al_truthy(&(ok)) {
                (None, i, concat("V2 fuzz Family B unexpectedly passed seed=", i.to_string()))
            } else {
                xav_pol_fuzz_loop(al_wrap((i + 1)), s1, rt_a, rt_b)
            }
        } else if (i < 110) {
            let (ok, _m, _a, _f, _i) = xav_verify_air_form_rt(xav_fuzz_gen_staged_neg(i, s), rt_a);
            if al_truthy(&(ok)) {
                (None, i, concat("V2 fuzz Family C unexpectedly passed seed=", i.to_string()))
            } else {
                xav_pol_fuzz_loop(al_wrap((i + 1)), s1, rt_a, rt_b)
            }
        } else if (i < 140) {
            let (ok, _m, _a, _f, _i) = xav_verify_air_form_rt(xav_fuzz_gen_prov_neg(i, s), rt_a);
            if al_truthy(&(ok)) {
                (None, i, concat("V2 fuzz Family D unexpectedly passed seed=", i.to_string()))
            } else {
                xav_pol_fuzz_loop(al_wrap((i + 1)), s1, rt_a, rt_b)
            }
        } else {
            let d = xav_fuzz_gen_valid_pos(i, s);
            let (ok1, m1, _a1, _f1, _i1) = xav_verify_air_form_rt(d, rt_a);
            if ok1.is_none() {
                (None, i, concat("V2 fuzz Family E failed Tier A seed=", i.to_string(), " -> ", m1))
            } else {
                let (ok2, m2, _a2, _f2, _i2) = xav_verify_air_form_rt(d, rt_b);
                if ok2.is_none() {
                    (None, i, concat("V2 fuzz Family E failed Tier B seed=", i.to_string(), " -> ", m2))
                } else {
                    xav_pol_fuzz_loop(al_wrap((i + 1)), s1, rt_a, rt_b)
                }
            }
        }
    }
}

/// Positive regressions for exact arity-1 runtime routines previously over-checked (f64_to_bits, bits_to_f64,
/// sys_random_bytes).
// local
fn xav_pol_pos_arity_cases() -> Vec<Val> {
    vec![
        vec![
            "arity-pos-f64-to-bits-1",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_artp1",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_artp1"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![4, 7, 7],
                        vec![9, "xfn_artp1h"],
                        vec![4, 7, 7],
                        vec![9, "rt_b_f64_to_bits"],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_artp1h",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_artp1h"], vec![70, 6, 0], vec![4, 0, 7], vec![21]]
                ]
            ])
        ],
        vec![
            "arity-pos-bits-to-f64-1",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_artp2",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_artp2"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![4, 7, 7],
                        vec![9, "xfn_artp2h"],
                        vec![4, 7, 7],
                        vec![9, "rt_b_bits_to_f64"],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_artp2h",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_artp2h"], vec![70, 6, 0], vec![70, 8, 0], vec![4, 0, 7], vec![21]]
                ]
            ])
        ],
        vec![
            "arity-pos-sys-random-bytes-1",
            None,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_artp3",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_artp3"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![4, 7, 7],
                        vec![9, "xfn_artp3h"],
                        vec![4, 7, 7],
                        vec![9, "rt_b_sys_random_bytes"],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_artp3h",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_artp3h"], vec![70, 1, 0], vec![4, 0, 7], vec![21]]
                ]
            ])
        ]
    ]
}

/// Negative regressions for multi-arg runtime routines previously under-checked at arity 2 by broad prefix wildcards.
// local
fn xav_pol_neg_arity_cases() -> Vec<Val> {
    vec![
        vec![
            "arity-neg-strbuf-push-slice-arg4-frame",
            true,
            xav_pol_dump("xfn_artn1", 0, vec![
                vec![0, "xfn_artn1"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![14, 1, 5, -16],
                vec![4, 7, 7],
                vec![4, 6, 7],
                vec![4, 2, 7],
                vec![9, "rt_b_strbuf_push_slice"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "frame pointer passed in rcx to rt_b_strbuf_push_slice"
        ],
        vec![
            "arity-neg-f64-vec-dot-sel-arg3-dead",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_artn2",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_artn2"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![4, 7, 7],
                        vec![9, "xfn_artn2h"],
                        vec![4, 7, 7],
                        vec![4, 6, 7],
                        vec![9, "rt_b_f64_vec_dot_sel"],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_artn2h",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_artn2h"], vec![70, 2, 0], vec![4, 0, 7], vec![21]]
                ]
            ]),
            "call-clobbered register passed in rdx to rt_b_f64_vec_dot_sel"
        ],
        vec![
            "arity-neg-i64-vec-hash-sum-arg4-dead",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_artn3",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_artn3"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![4, 7, 7],
                        vec![9, "xfn_artn3h"],
                        vec![4, 7, 7],
                        vec![4, 6, 7],
                        vec![4, 2, 7],
                        vec![9, "rt_b_i64_vec_hash_sum"],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_artn3h",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_artn3h"], vec![70, 1, 0], vec![4, 0, 7], vec![21]]
                ]
            ]),
            "call-clobbered register passed in rcx to rt_b_i64_vec_hash_sum"
        ]
    ]
}

/// Closure-arity fixture: `<p>a` calls helper `<p>h`, sets the argument registers with `args`, then calls `<p>f`, so
/// every caller-saved argument register `args` does not set stays dead from the helper call and the dump passes
/// exactly when `<p>f`'s closure dispatch is proven to read only its arguments.
// local
fn xav_pol_clo_fixture_args(p: String, ngc: i64, args: Vec<Val>, body: Vec<Val>) -> Vec<Val> {
    xav_pol_fns_dump(vec![
        vec![
            concat(p, "a"),
            0,
            80,
            true,
            append(
                vec![
                    vec![0, concat(p, "a")],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![4, 7, 7],
                    vec![9, concat(p, "h")]
                ],
                append(args, vec![vec![9, concat(p, "f")], vec![4, 0, 7], vec![1, 4, 5], vec![19, 5], vec![21]])
            )
        ],
        vec![
            concat(p, "h"),
            0,
            80,
            true,
            vec![vec![0, concat(p, "h")], vec![70, 6, 0], vec![4, 0, 7], vec![21]]
        ],
        vec![concat(p, "f"), ngc, 80, true, cons(vec![0, concat(p, "f")], body)]
    ])
}

/// xav-pol-clo-fixture-args with every caller-saved argument register but rdi left dead.
// local
fn xav_pol_clo_fixture(p: String, ngc: i64, body: Vec<Val>) -> Vec<Val> {
    xav_pol_clo_fixture_args(p, ngc, vec![vec![4, 7, 7]], body)
}

/// Opus-2 R83 CRIT-1 fixture: `<p>f` spills its closure rdi to the frame slot `[rbp + off]` (`spill`), proves arity 0
/// on a reload of that slot, then `clob` puts another word (rsi, its second argument, which may be any closure) in
/// the slot before the dispatch reloads it. The caller passes valid rdi and rsi and leaves rdx, rcx, r8 and r9 dead.
// local
fn xav_pol_clo_slot_clob(p: String, ngc: i64, spill: Vec<Val>, off: i64, clob: Vec<Val>) -> Vec<Val> {
    xav_pol_clo_fixture_args(p, ngc, vec![vec![4, 7, 7], vec![4, 6, 7]], append(
        spill,
        append(
            vec![vec![2, 11, 5, off], vec![2, 11, 11, 12], vec![10, 11, 0], vec![5, "ne", "rt_type_err"]],
            append(
                clob,
                vec![
                    vec![2, 10, 5, off],
                    vec![1, 11, 10],
                    vec![31, 11, 7],
                    vec![10, 11, 4],
                    vec![5, "ne", "rt_type_err"],
                    vec![2, 0, 10, 4],
                    vec![59, 0],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            )
        )
    ))
}

/// `push rdi` spills the closure to [rbp-16]; `pop r11; push rsi` rewrites that slot.
// local
fn xav_pol_clo_pop_push(p: String) -> Vec<Val> {
    xav_pol_clo_slot_clob(p, 0, vec![vec![18, 5], vec![1, 5, 4], vec![20, 0], vec![18, 7]], -16, vec![vec![19, 11], vec![18, 6]])
}

/// A spill slot [rbp-32] below the GC slot [rbp-16]: `add rsp, 8; push rsi` rewrites it.
// local
fn xav_pol_clo_add_rsp_push(p: String) -> Vec<Val> {
    xav_pol_clo_slot_clob(p, 1, vec![
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 1],
        vec![12, 4, 24],
        vec![3, 5, -16, 7],
        vec![3, 5, -32, 7]
    ], -32, vec![vec![11, 4, 8], vec![18, 6]])
}

/// Label-crossing closure fixture (Opus R107): `<p>f` copies its closure rdi to r8, runs `pre` (whose paths reach the
/// numeric label `lbl`), then at `lbl` guards rdi (closure tag, exact arity 0) and dispatches through the copy r8. It
/// passes exactly when every path into `lbl` is the scanned one, so r8 still holds the guarded closure (-O2 untyped
/// higher-order calls copy the closure in the entry block, before the label of the call block).
// local
fn xav_pol_clo_cross(p: String, pre: Vec<Val>, lbl: i64) -> Vec<Val> {
    xav_pol_clo_fixture(p, 0, append(
        vec![vec![18, 5], vec![1, 5, 4], vec![20, 0], vec![1, 8, 7]],
        append(
            pre,
            vec![
                vec![0, lbl],
                vec![14, 10, 7, -4],
                vec![13, 10, 7],
                vec![5, "ne", "rt_type_err"],
                vec![2, 10, 7, 12],
                vec![10, 10, 0],
                vec![5, "ne", "rt_type_err"],
                vec![1, 10, 8],
                vec![2, 0, 8, 4],
                vec![59, 0],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]
        )
    ))
}

/// Tag check of r8 as a closure (tag 4), so the forward closure CFI accepts a later dispatch through it.
// local
fn xav_pol_clo_tag_r8() -> Vec<Val> {
    vec![vec![14, 11, 8, -4], vec![13, 11, 7], vec![5, "ne", "rt_type_err"]]
}

/// r8 := another closure (a word loaded through rdi), tag-checked.
// local
fn xav_pol_clo_other_r8() -> Vec<Val> {
    cons(vec![2, 8, 7, 7], xav_pol_clo_tag_r8())
}

/// xav-pol-clo-cross with the jump-table metadata `jtbls` on `<p>f`.
// local
fn xav_pol_clo_cross_jt(p: String, pre: Vec<Val>, lbl: i64, jtbls: Vec<Val>) -> Vec<Val> {
    let d = xav_pol_clo_cross(p, pre, lbl);
    let fs = nth(4, d);
    vec![
        nth(0, d),
        nth(1, d),
        nth(2, d),
        nth(3, d),
        vec![nth(0, fs), nth(1, fs), append(nth(2, fs), vec![jtbls])]
    ]
}

/// Positive closure-arity regressions (Opus-2 R82): compiled dispatches whose arity guard tests a copy of the closure
/// register, or a reload of the frame slot the dispatch reloads, take only their proven arguments.
// local
fn xav_pol_pos_clo_cases() -> Vec<Val> {
    vec![
        vec![
            "clo-pos-guard-before-copy-source",
            true,
            xav_pol_clo_fixture("xfn_clop1", 0, vec![
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![1, 8, 7],
                vec![14, 10, 7, -4],
                vec![13, 10, 7],
                vec![5, "ne", "rt_type_err"],
                vec![2, 10, 7, 12],
                vec![10, 10, 0],
                vec![5, "ne", "rt_type_err"],
                vec![2, 7, 8, 7],
                vec![1, 10, 8],
                vec![2, 0, 8, 4],
                vec![59, 0],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ],
        vec![
            "clo-pos-guard-on-copy-target",
            true,
            xav_pol_clo_fixture("xfn_clop2", 0, vec![
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![14, 10, 7, -4],
                vec![13, 10, 7],
                vec![5, "ne", "rt_type_err"],
                vec![1, 9, 7],
                vec![2, 10, 9, 12],
                vec![10, 10, 0],
                vec![5, "ne", "rt_type_err"],
                vec![2, 9, 7, 7],
                vec![1, 10, 7],
                vec![2, 0, 7, 4],
                vec![59, 0],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ],
        vec![
            "clo-pos-slot-reload-guard",
            true,
            xav_pol_clo_fixture("xfn_clop3", 1, vec![
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1],
                vec![12, 4, 8],
                vec![3, 5, -16, 7],
                vec![2, 11, 5, -16],
                vec![31, 11, 7],
                vec![10, 11, 4],
                vec![5, "ne", "rt_type_err"],
                vec![2, 11, 5, -16],
                vec![2, 11, 11, 12],
                vec![10, 11, 1],
                vec![5, "ne", "rt_type_err"],
                vec![4, 7, 8],
                vec![2, 10, 5, -16],
                vec![2, 0, 10, 4],
                vec![59, 0],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ],
        vec![
            "clo-pos-label-single-jcc-pred",
            true,
            xav_pol_clo_cross("xfn_clop4", vec![vec![10, 7, 7], vec![5, "ne", 7101], vec![4, 0, 7], vec![1, 4, 5], vec![19, 5], vec![21]], 7101)
        ],
        vec!["clo-pos-label-fallthrough-only", true, xav_pol_clo_cross("xfn_clop5", None, 7102)],
        vec![
            "clo-pos-slot-prespill-reg-guard",
            true,
            xav_pol_clo_fixture_args("xfn_clop6", 1, vec![vec![4, 7, 7], vec![4, 6, 7]], vec![
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1],
                vec![12, 4, 8],
                vec![3, 5, -16, 7],
                vec![14, 11, 7, -4],
                vec![13, 11, 7],
                vec![5, "ne", "rt_type_err"],
                vec![2, 11, 7, 12],
                vec![10, 11, 1],
                vec![5, "ne", "rt_type_err"],
                vec![1, 7, 6],
                vec![2, 10, 5, -16],
                vec![2, 0, 10, 4],
                vec![59, 0],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ]
    ]
}

/// Negative closure-arity regressions (Opus-2 R82): a guard that may test another object proves nothing, so the
/// dispatch may read all six argument registers.
// local
fn xav_pol_neg_clo_cases() -> Vec<Val> {
    vec![
        vec![
            "clo-neg-guard-source-rewritten",
            None,
            xav_pol_clo_fixture("xfn_clon1", 0, vec![
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![14, 10, 7, -4],
                vec![13, 10, 7],
                vec![5, "ne", "rt_type_err"],
                vec![1, 8, 7],
                vec![2, 7, 8, 7],
                vec![2, 10, 7, 12],
                vec![10, 10, 0],
                vec![5, "ne", "rt_type_err"],
                vec![1, 10, 8],
                vec![2, 0, 8, 4],
                vec![59, 0],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "call-clobbered register passed in rcx to xfn_clon1f"
        ],
        vec![
            "clo-neg-slot-overwritten",
            None,
            xav_pol_clo_fixture("xfn_clon2", 1, vec![
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1],
                vec![12, 4, 8],
                vec![3, 5, -16, 7],
                vec![2, 11, 5, -16],
                vec![2, 11, 11, 12],
                vec![10, 11, 1],
                vec![5, "ne", "rt_type_err"],
                vec![2, 9, 7, 7],
                vec![3, 5, -16, 9],
                vec![4, 7, 8],
                vec![2, 10, 5, -16],
                vec![2, 0, 10, 4],
                vec![59, 0],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "call-clobbered register passed in rcx to xfn_clon2f"
        ],
        vec![
            "clo-neg-slot-escaped-store",
            None,
            xav_pol_clo_fixture("xfn_clon3", 1, vec![
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1],
                vec![12, 4, 8],
                vec![3, 5, -16, 7],
                vec![2, 11, 5, -16],
                vec![2, 11, 11, 12],
                vec![10, 11, 1],
                vec![5, "ne", "rt_type_err"],
                vec![14, 2, 5, -16],
                vec![2, 9, 7, 7],
                vec![3, 2, 0, 9],
                vec![4, 7, 8],
                vec![2, 10, 5, -16],
                vec![2, 0, 10, 4],
                vec![59, 0],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "call-clobbered register passed in rcx to xfn_clon3f"
        ],
        vec![
            "clo-neg-slot-pop-push",
            None,
            xav_pol_clo_pop_push("xfn_clon4"),
            "call-clobbered register passed in rcx to xfn_clon4f"
        ],
        vec![
            "clo-neg-slot-pop-push-strict",
            true,
            xav_pol_clo_pop_push("xfn_clon5"),
            "call-clobbered register passed in rcx to xfn_clon5f"
        ],
        vec![
            "clo-neg-slot-add-rsp-push",
            None,
            xav_pol_clo_add_rsp_push("xfn_clon6"),
            "call-clobbered register passed in rcx to xfn_clon6f"
        ],
        vec![
            "clo-neg-slot-add-rsp-push-strict",
            true,
            xav_pol_clo_add_rsp_push("xfn_clon7"),
            "call-clobbered register passed in rcx to xfn_clon7f"
        ],
        vec![
            "clo-neg-slot-pop-push-imm",
            None,
            xav_pol_clo_slot_clob("xfn_clon8", 0, vec![vec![18, 5], vec![1, 5, 4], vec![20, 0], vec![18, 7]], -16, vec![vec![19, 11], vec![20, 4]]),
            "call-clobbered register passed in rcx to xfn_clon8f"
        ],
        vec![
            "clo-neg-slot-rbp-write",
            true,
            xav_pol_clo_slot_clob("xfn_clon9", 0, vec![vec![18, 5], vec![1, 5, 4], vec![20, 0], vec![18, 7]], -16, vec![vec![11, 5, 0]]),
            "call-clobbered register passed in rcx to xfn_clon9f"
        ],
        vec![
            "clo-neg-label-second-branch",
            None,
            xav_pol_clo_cross("xfn_clon10", append(
                vec![vec![10, 7, 7], vec![5, "ne", 7110]],
                append(
                    xav_pol_clo_other_r8(),
                    cons(vec![7, 7103], cons(vec![0, 7110], append(xav_pol_clo_tag_r8(), vec![vec![7, 7103]])))
                )
            ), 7103),
            "call-clobbered register passed in rcx to xfn_clon10f"
        ],
        vec![
            "clo-neg-label-branch-and-fallthrough",
            None,
            xav_pol_clo_cross("xfn_clon11", append(
                xav_pol_clo_tag_r8(),
                append(vec![vec![10, 7, 7], vec![5, "ne", 7104]], xav_pol_clo_other_r8())
            ), 7104),
            "call-clobbered register passed in rcx to xfn_clon11f"
        ],
        vec![
            "clo-neg-label-jtbl-arm",
            None,
            xav_pol_clo_cross_jt("xfn_clon13", append(
                xav_pol_clo_tag_r8(),
                append(
                    vec![vec![10, 7, 7], vec![5, "ne", 7106]],
                    append(
                        xav_pol_clo_other_r8(),
                        vec![vec![4, 0, 1], vec![15, 11, "xjtbl_clon13"], vec![44, 11, 11, 0], vec![60, 11]]
                    )
                )
            ), 7106, vec![vec!["xjtbl_clon13", ".L#7106", ".L#7106"]]),
            "call-clobbered register passed in rcx to xfn_clon13f"
        ],
        vec![
            "clo-neg-label-key-alias-branch",
            None,
            xav_pol_clo_cross("xfn_clon15", append(
                xav_pol_clo_tag_r8(),
                append(
                    vec![vec![10, 7, 7], vec![5, "ne", 7108]],
                    append(xav_pol_clo_other_r8(), vec![vec![7, ".L#7108"]])
                )
            ), 7108),
            "call-clobbered register passed in rcx to xfn_clon15f"
        ],
        vec![
            "clo-neg-label-lea-rip",
            None,
            xav_pol_clo_cross("xfn_clon14", append(
                xav_pol_clo_tag_r8(),
                append(
                    vec![vec![10, 7, 7], vec![5, "ne", 7107]],
                    append(
                        xav_pol_clo_other_r8(),
                        vec![vec![15, 11, 7107], vec![4, 0, 7], vec![1, 4, 5], vec![19, 5], vec![21]]
                    )
                )
            ), 7107),
            "call-clobbered register passed in rcx to xfn_clon14f"
        ],
        vec![
            "clo-neg-label-guard-taken-edge",
            None,
            xav_pol_clo_fixture("xfn_clon12", 0, vec![
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![1, 8, 7],
                vec![14, 10, 7, -4],
                vec![13, 10, 7],
                vec![5, "ne", "rt_type_err"],
                vec![2, 10, 7, 12],
                vec![10, 10, 0],
                vec![5, "ne", 7105],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, 7105],
                vec![1, 10, 8],
                vec![2, 0, 8, 4],
                vec![59, 0],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "call-clobbered register passed in rcx to xfn_clon12f"
        ],
        vec![
            "clo-neg-slot-prespill-reg-clobber",
            None,
            xav_pol_clo_fixture_args("xfn_clon16", 1, vec![vec![4, 7, 7], vec![4, 6, 7]], vec![
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1],
                vec![12, 4, 8],
                vec![14, 11, 7, -4],
                vec![13, 11, 7],
                vec![5, "ne", "rt_type_err"],
                vec![3, 5, -16, 7],
                vec![1, 7, 6],
                vec![2, 11, 7, 12],
                vec![10, 11, 1],
                vec![5, "ne", "rt_type_err"],
                vec![2, 10, 5, -16],
                vec![2, 0, 10, 4],
                vec![59, 0],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "call-clobbered register passed in rcx to xfn_clon16f"
        ],
        vec![
            "clo-neg-slot-prespill-slot-overwrite",
            None,
            xav_pol_clo_fixture_args("xfn_clon17", 1, vec![vec![4, 7, 7], vec![4, 6, 7]], vec![
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1],
                vec![12, 4, 8],
                vec![3, 5, -16, 7],
                vec![14, 11, 6, -4],
                vec![13, 11, 6],
                vec![5, "ne", "rt_type_err"],
                vec![2, 11, 7, 12],
                vec![10, 11, 1],
                vec![5, "ne", "rt_type_err"],
                vec![3, 5, -16, 6],
                vec![1, 7, 6],
                vec![2, 10, 5, -16],
                vec![2, 0, 10, 4],
                vec![59, 0],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "call-clobbered register passed in rcx to xfn_clon17f"
        ]
    ]
}

/// Positive regressions for x86-64 compact callee-save frames, module-local no-alloc calls, and verifier IPRA.
/// Every fixture runs under both Tier A and Tier B (`--strict-unpriv`) via `xav-run-pol-pos-loop`.
// local
fn xav_pol_pos_s1_cases() -> Vec<Val> {
    let leaf_ok = vec![
        "xfn_s1p_leaf",
        0,
        80,
        true,
        vec![vec![0, "xfn_s1p_leaf"], vec![1, 0, 7], vec![11, 0, 1], vec![21]]
    ];
    vec![
        vec![
            "s1-pos-compact-cs-local-ipra-sib",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1p1",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_s1p1"],
                        vec![1, 10, 7],
                        vec![28, 6, 6],
                        vec![5, "e", 90],
                        vec![18, 3],
                        vec![1, 3, 2],
                        vec![9, "xfn_s1p_leaf"],
                        vec![188, 10, 3, 0],
                        vec![19, 3],
                        vec![21],
                        vec![0, 90],
                        vec![4, 0, -1],
                        vec![21]
                    ]
                ],
                leaf_ok
            ])
        ],
        vec![
            "s1-pos-compact-4cs-r12-sub8",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1p2",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_s1p2"],
                        vec![18, 3],
                        vec![18, 14],
                        vec![18, 15],
                        vec![18, 12],
                        vec![12, 4, 8],
                        vec![1, 3, 7],
                        vec![1, 14, 6],
                        vec![1, 15, 2],
                        vec![1, 12, 1],
                        vec![9, "xfn_s1p_leaf"],
                        vec![23, 0, 12],
                        vec![23, 0, 3],
                        vec![23, 0, 14],
                        vec![23, 0, 15],
                        vec![11, 4, 8],
                        vec![19, 12],
                        vec![19, 15],
                        vec![19, 14],
                        vec![19, 3],
                        vec![21]
                    ]
                ],
                leaf_ok
            ])
        ],
        vec![
            "s1-pos-unframed-sub8-local-call",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1p3",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_s1p3"],
                        vec![12, 4, 8],
                        vec![1, 9, 6],
                        vec![9, "xfn_s1p_leaf"],
                        vec![23, 0, 9],
                        vec![11, 4, 8],
                        vec![21]
                    ]
                ],
                leaf_ok
            ])
        ],
        vec![
            "s1-pos-framed-nhr-calls-compact-r12",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1p4",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_s1p4"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 1515870755],
                        vec![12, 4, 24],
                        vec![3, 5, -16, 12],
                        vec![3, 5, -24, 13],
                        vec![4, 12, 40],
                        vec![4, 13, 8],
                        vec![9, "xfn_s1p4_sub"],
                        vec![23, 0, 12],
                        vec![23, 0, 13],
                        vec![2, 12, 5, -16],
                        vec![2, 13, 5, -24],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_s1p4_sub",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_s1p4_sub"], vec![18, 12], vec![1, 12, 7], vec![1, 0, 12], vec![19, 12], vec![21]]
                ]
            ])
        ],
        vec![
            "s1-pos-guarded-framed-nhr-calls-guarded-framed-nhr",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1p4b",
                    0,
                    112,
                    None,
                    vec![
                        vec![0, "xfn_s1p4b"],
                        vec![70, 11, 504],
                        vec![22, 4, 11],
                        vec![5, "be", "rt_sb_stack_err"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 1515870752],
                        vec![12, 4, 24],
                        vec![3, 5, -16, 12],
                        vec![4, 12, 40],
                        vec![9, "xfn_s1p4b_sub"],
                        vec![23, 0, 12],
                        vec![2, 12, 5, -16],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_s1p4b_sub",
                    0,
                    112,
                    None,
                    vec![
                        vec![0, "xfn_s1p4b_sub"],
                        vec![70, 11, 504],
                        vec![22, 4, 11],
                        vec![5, "be", "rt_sb_stack_err"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 1515870755],
                        vec![12, 4, 24],
                        vec![3, 5, -16, 12],
                        vec![3, 5, -24, 13],
                        vec![4, 12, 1],
                        vec![4, 13, 2],
                        vec![1, 0, 12],
                        vec![23, 0, 13],
                        vec![2, 12, 5, -16],
                        vec![2, 13, 5, -24],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ]
            ])
        ],
        vec![
            "s1-pos-guarded-framed-nhr-setcc-zext",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1p4c",
                    0,
                    112,
                    None,
                    vec![
                        vec![0, "xfn_s1p4c"],
                        vec![70, 11, 504],
                        vec![22, 4, 11],
                        vec![5, "be", "rt_sb_stack_err"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 1515870755],
                        vec![12, 4, 24],
                        vec![3, 5, -16, 12],
                        vec![3, 5, -24, 13],
                        vec![28, 7, 7],
                        vec![140, "e", 13],
                        vec![141, 13],
                        vec![1, 0, 13],
                        vec![2, 12, 5, -16],
                        vec![2, 13, 5, -24],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ]
            ])
        ],
        vec![
            "s1-pos-guarded-framed-nhr-join-both-write",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1p4d",
                    0,
                    112,
                    None,
                    vec![
                        vec![0, "xfn_s1p4d"],
                        vec![70, 11, 504],
                        vec![22, 4, 11],
                        vec![5, "be", "rt_sb_stack_err"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 1515870755],
                        vec![12, 4, 24],
                        vec![3, 5, -16, 12],
                        vec![3, 5, -24, 13],
                        vec![28, 7, 7],
                        vec![5, "e", 91],
                        vec![140, "ne", 13],
                        vec![141, 13],
                        vec![7, 92],
                        vec![0, 91],
                        vec![4, 13, 2],
                        vec![7, 92],
                        vec![0, 92],
                        vec![1, 0, 13],
                        vec![2, 12, 5, -16],
                        vec![2, 13, 5, -24],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ]
            ])
        ],
        vec![
            "s1-pos-ipra-clean-preserves-r8-load",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1p5",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_s1p5"],
                        vec![12, 4, 8],
                        vec![1, 8, 7],
                        vec![9, "xfn_s1p5_clean"],
                        vec![2, 0, 8, 0],
                        vec![11, 4, 8],
                        vec![21]
                    ]
                ],
                vec!["xfn_s1p5_clean", 0, 80, true, vec![vec![0, "xfn_s1p5_clean"], vec![4, 0, 2], vec![21]]]
            ])
        ],
        vec![
            "s1-pos-ipra-no-tc-leaf-preserves-r8",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1p6",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_s1p6"],
                        vec![12, 4, 8],
                        vec![1, 8, 7],
                        vec![9, "xfn_s1p6_leaf"],
                        vec![2, 0, 8, 0],
                        vec![11, 4, 8],
                        vec![21]
                    ]
                ],
                vec!["xfn_s1p6_leaf", 0, 80, true, vec![vec![0, "xfn_s1p6_leaf"], vec![4, 0, 7], vec![21]]]
            ])
        ],
        vec![
            "s1-pos-jtbl-ubnd-without-ipra-call",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1p7",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_s1p7"],
                        vec![12, 4, 8],
                        vec![1, 8, 7],
                        vec![31, 8, 1],
                        vec![15, 11, "xjtbl_s1p7"],
                        vec![44, 11, 11, 8],
                        vec![60, 11],
                        vec![0, "xjta_s1p7"],
                        vec![11, 4, 8],
                        vec![4, 0, 1],
                        vec![21],
                        vec![0, "xjtd_s1p7"],
                        vec![11, 4, 8],
                        vec![4, 0, 2],
                        vec![21]
                    ],
                    vec![vec!["xjtbl_s1p7", "xjta_s1p7", "xjtd_s1p7"]]
                ]
            ])
        ]
    ]
}

/// Negative security regressions attacking compact callee-save frames and unframed local-call rules.
/// Field 2 (`t`) runs each case in Tier B (`--strict-unpriv`) to match the S1 positive controls (`S1-P1..S1-P7`).
// local
fn xav_pol_neg_s1_frame_cases() -> Vec<Val> {
    let leaf_ok = vec!["xfn_s1nf_leaf", 0, 80, true, vec![vec![0, "xfn_s1nf_leaf"], vec![4, 0, 1], vec![21]]];
    vec![
        vec![
            "s1-neg-compact-mismatched-pop-order",
            true,
            xav_pol_dump("xfn_s1n1", 0, vec![
                vec![0, "xfn_s1n1"],
                vec![18, 3],
                vec![18, 14],
                vec![4, 3, 1],
                vec![4, 14, 2],
                vec![19, 3],
                vec![19, 14],
                vec![21]
            ]),
            "R3/R4 violation: compact pop reg mismatch for saved callee-saved slot"
        ],
        vec![
            "s1-neg-compact-pop-wrong-reg",
            true,
            xav_pol_dump("xfn_s1n2", 0, vec![vec![0, "xfn_s1n2"], vec![18, 3], vec![4, 3, 1], vec![19, 0], vec![21]]),
            "R3/R4 violation: compact pop reg mismatch for saved callee-saved slot"
        ],
        vec![
            "s1-neg-compact-overwrite-save-slot",
            true,
            xav_pol_dump("xfn_s1n3", 0, vec![vec![0, "xfn_s1n3"], vec![18, 3], vec![3, 4, 0, 7], vec![4, 3, 1], vec![19, 3], vec![21]]),
            "R3/R4 write overwrites saved callee-saved register slot"
        ],
        vec![
            "s1-neg-compact-add-rsp-skip-save",
            true,
            xav_pol_dump("xfn_s1n4", 0, vec![vec![0, "xfn_s1n4"], vec![18, 3], vec![4, 3, 1], vec![11, 4, 8], vec![21]]),
            "invalid add rsp, 8"
        ],
        vec![
            "s1-neg-compact-stack-underflow",
            true,
            xav_pol_dump("xfn_s1n5", 0, vec![vec![0, "xfn_s1n5"], vec![18, 3], vec![19, 3], vec![19, 0], vec![21]]),
            "pop underflow (rsp > 0)"
        ],
        vec![
            "s1-neg-compact-unpopped-ret",
            true,
            xav_pol_dump("xfn_s1n6", 0, vec![vec![0, "xfn_s1n6"], vec![18, 3], vec![4, 3, 1], vec![21]]),
            "R3 violation: ret with non-zero rsp=-8"
        ],
        vec![
            "s1-neg-compact-write-after-pop",
            true,
            xav_pol_dump("xfn_s1n7", 0, vec![vec![0, "xfn_s1n7"], vec![18, 3], vec![19, 3], vec![4, 3, 1], vec![21]]),
            "R3/R4 violation: write to unsaved callee-saved reg rbx"
        ],
        vec![
            "s1-neg-compact-merge-mismatch",
            true,
            xav_pol_dump("xfn_s1n8", 0, vec![
                vec![0, "xfn_s1n8"],
                vec![28, 7, 7],
                vec![5, "e", 80],
                vec![18, 3],
                vec![7, 81],
                vec![0, 80],
                vec![18, 0],
                vec![0, 81],
                vec![19, 0],
                vec![21]
            ]),
            "MIR frame state mismatch at merge"
        ],
        vec![
            "s1-neg-compact-push-rbp-after-cs",
            true,
            xav_pol_dump("xfn_s1n9", 0, vec![
                vec![0, "xfn_s1n9"],
                vec![18, 3],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1515870755],
                vec![1, 4, 5],
                vec![19, 5],
                vec![19, 3],
                vec![21]
            ]),
            "non-canonical push rbp"
        ],
        vec![
            "s1-neg-compact-r12-alloc-before-dirty",
            true,
            xav_pol_dump("xfn_s1n10", 0, vec![
                vec![0, "xfn_s1n10"],
                vec![18, 12],
                vec![4, 12, 9],
                vec![4, 7, 16],
                vec![9, "rt_alloc"],
                vec![19, 12],
                vec![21]
            ]),
            "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
        ],
        vec![
            "s1-neg-framed-nhr-alloc-before-dirty",
            true,
            xav_pol_dump("xfn_s1n10b", 0, vec![
                vec![0, "xfn_s1n10b"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1515870755],
                vec![12, 4, 24],
                vec![3, 5, -16, 12],
                vec![3, 5, -24, 13],
                vec![4, 7, 16],
                vec![9, "rt_alloc"],
                vec![2, 12, 5, -16],
                vec![2, 13, 5, -24],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "xfn_s1n10b@3: R4 violation: no-heap-regs frame header push-i 1515870755 outside no-heap-regs function"
        ],
        vec![
            "s1-neg-compact-r12-nursery-bump-before-save",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1n11",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_s1n11"], vec![11, 12, 16], vec![18, 12], vec![19, 12], vec![21]]
                ]
            ]),
            "unauthorized write to nursery pointer r12"
        ],
        vec![
            "s1-neg-unframed-unaligned-call-0",
            true,
            xav_pol_fns_dump(vec![
                vec!["xfn_s1n12", 0, 80, true, vec![vec![0, "xfn_s1n12"], vec![9, "xfn_s1nf_leaf"], vec![21]]],
                leaf_ok
            ]),
            "unaligned rsp=0 at unframed call"
        ],
        vec![
            "s1-neg-unframed-unaligned-call-16",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1n13",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_s1n13"],
                        vec![18, 3],
                        vec![18, 14],
                        vec![9, "xfn_s1nf_leaf"],
                        vec![19, 14],
                        vec![19, 3],
                        vec![21]
                    ]
                ],
                leaf_ok
            ]),
            "unaligned rsp=-16 at unframed call"
        ],
        vec![
            "s1-neg-unframed-external-call-strict",
            true,
            xav_pol_dump("xfn_s1n14", 0, vec![vec![0, "xfn_s1n14"], vec![12, 4, 8], vec![9, "xfn_s1n14_ext"], vec![11, 4, 8], vec![21]]),
            "forbidden cross-unit call/jump under --strict-unpriv: xfn_s1n14_ext"
        ],
        vec![
            "s1-neg-unframed-alloc-local-call",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1n15",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_s1n15"], vec![12, 4, 8], vec![9, "xfn_s1n15_alloc"], vec![11, 4, 8], vec![21]]
                ],
                vec![
                    "xfn_s1n15_alloc",
                    1,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_s1n15_alloc"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 1],
                        vec![20, 7],
                        vec![4, 7, 24],
                        vec![9, "rt_alloc"],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ]
            ]),
            "R4 violation: GC-capable call xfn_s1n15_alloc without counted frame header"
        ]
    ]
}

/// Negative security regressions attacking IPRA clobber summaries, SIB provenance, and call-clobber soundness.
// local
fn xav_pol_neg_s1_ipra_cases() -> Vec<Val> {
    vec![
        vec![
            "s1-neg-ipra-clobbered-ptr-deref",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1n16",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_s1n16"],
                        vec![12, 4, 8],
                        vec![1, 8, 7],
                        vec![9, "xfn_s1n16_leaf"],
                        vec![2, 0, 8, 0],
                        vec![11, 4, 8],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_s1n16_leaf",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_s1n16_leaf"], vec![4, 8, 0], vec![4, 0, 1], vec![21]]
                ]
            ]),
            "memory access through call-clobbered register r8"
        ],
        vec![
            "s1-neg-ipra-transitive-clobber-sib",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1n17",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_s1n17"],
                        vec![12, 4, 8],
                        vec![1, 10, 7],
                        vec![1, 8, 6],
                        vec![9, "xfn_s1n17_a"],
                        vec![188, 10, 8, 0],
                        vec![11, 4, 8],
                        vec![21]
                    ]
                ],
                vec!["xfn_s1n17_a", 0, 80, true, vec![vec![0, "xfn_s1n17_a"], vec![7, "xfn_s1n17_b"]]],
                vec![
                    "xfn_s1n17_b",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_s1n17_b"], vec![4, 8, 99], vec![4, 0, 1], vec![21]]
                ]
            ]),
            "SIB store through call-clobbered register"
        ],
        vec![
            "s1-neg-ipra-implicit-rdx-clobber-sib",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1n18",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_s1n18"],
                        vec![12, 4, 8],
                        vec![1, 10, 7],
                        vec![1, 2, 6],
                        vec![9, "xfn_s1n18_mul"],
                        vec![187, 0, 10, 2],
                        vec![11, 4, 8],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_s1n18_mul",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_s1n18_mul"], vec![1, 0, 7], vec![63, 7], vec![21]]
                ]
            ]),
            "SIB load through call-clobbered register"
        ],
        vec![
            "s1-neg-ipra-frame-ptr-sib-launder",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1n19",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_s1n19"],
                        vec![18, 3],
                        vec![1, 3, 7],
                        vec![1, 10, 4],
                        vec![9, "xfn_s1n19_leaf"],
                        vec![188, 3, 10, 0],
                        vec![19, 3],
                        vec![21]
                    ]
                ],
                vec!["xfn_s1n19_leaf", 0, 80, true, vec![vec![0, "xfn_s1n19_leaf"], vec![4, 0, 1], vec![21]]]
            ]),
            "forbidden SIB store with frame-derived index"
        ],
        vec![
            "s1-neg-ipra-dead-not-revived-by-leaf",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1n20",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_s1n20"],
                        vec![12, 4, 8],
                        vec![1, 8, 7],
                        vec![9, "xfn_s1n20_clob"],
                        vec![9, "xfn_s1n20_clean"],
                        vec![2, 0, 8, 0],
                        vec![11, 4, 8],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_s1n20_clob",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_s1n20_clob"], vec![4, 8, 1], vec![4, 0, 1], vec![21]]
                ],
                vec!["xfn_s1n20_clean", 0, 80, true, vec![vec![0, "xfn_s1n20_clean"], vec![4, 0, 2], vec![21]]]
            ]),
            "memory access through call-clobbered register r8"
        ],
        vec![
            "s1-neg-ipra-noop-leaf-rax-frame-launder",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1n21",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_s1n21"],
                        vec![12, 4, 8],
                        vec![1, 0, 4],
                        vec![9, "xfn_s1n21_noop"],
                        vec![11, 4, 8],
                        vec![21]
                    ]
                ],
                vec!["xfn_s1n21_noop", 0, 80, true, vec![vec![0, "xfn_s1n21_noop"], vec![21]]]
            ]),
            "frame pointer passed in rax to xfn_s1n21_noop"
        ],
        vec![
            "s1-neg-ipra-tc-callee-no-narrow",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1n22",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_s1n22"],
                        vec![12, 4, 8],
                        vec![1, 8, 7],
                        vec![9, "xfn_s1n22_tc"],
                        vec![2, 0, 8, 0],
                        vec![11, 4, 8],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_s1n22_tc",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_s1n22_tc"], vec![70, 11, 0], vec![4, 0, 7], vec![21]]
                ]
            ]),
            "memory access through call-clobbered register r8"
        ],
        vec![
            "s1-neg-ipra-vzeroupper-no-narrow",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1n39",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_s1n39"],
                        vec![12, 4, 8],
                        vec![1, 8, 7],
                        vec![9, "xfn_s1n39_vz"],
                        vec![2, 0, 8, 0],
                        vec![11, 4, 8],
                        vec![21]
                    ]
                ],
                vec!["xfn_s1n39_vz", 0, 80, true, vec![vec![0, "xfn_s1n39_vz"], vec![105], vec![4, 0, 7], vec![21]]]
            ]),
            "memory access through call-clobbered register r8"
        ],
        vec![
            "s1-neg-ipra-cross-block-jtbl",
            true,
            xav_pol_jtbl_dump("xfn_s1n40", 0, vec![
                vec![0, "xfn_s1n40"],
                vec![31, 7, 1],
                vec![15, 11, "xjtbl_s1n40"],
                vec![44, 11, 11, 7],
                vec![0, 90],
                vec![60, 11],
                vec![0, "xjta_s1n40"],
                vec![4, 0, 1],
                vec![21],
                vec![0, "xjtd_s1n40"],
                vec![4, 0, 2],
                vec![21]
            ], vec![vec!["xjtbl_s1n40", "xjta_s1n40", "xjtd_s1n40"]]),
            "forbidden indirect jmp-r to local code label"
        ],
        vec![
            "s1-neg-ipra-ubnds-cleared-across-call",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1n41",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_s1n41"],
                        vec![12, 4, 8],
                        vec![1, 8, 7],
                        vec![31, 8, 1],
                        vec![9, "xfn_s1n41_leaf"],
                        vec![15, 11, "xjtbl_s1n41"],
                        vec![44, 11, 11, 8],
                        vec![60, 11],
                        vec![0, "xjta_s1n41"],
                        vec![11, 4, 8],
                        vec![4, 0, 1],
                        vec![21],
                        vec![0, "xjtd_s1n41"],
                        vec![11, 4, 8],
                        vec![4, 0, 2],
                        vec![21]
                    ],
                    vec![vec!["xjtbl_s1n41", "xjta_s1n41", "xjtd_s1n41"]]
                ],
                vec!["xfn_s1n41_leaf", 0, 80, true, vec![vec![0, "xfn_s1n41_leaf"], vec![4, 0, 7], vec![21]]]
            ]),
            "not proven in [0, 2)"
        ]
    ]
}

/// R2 adversarial hardening negatives covering H-new-1 (compact tk=2 traps), C1 (push/pop/push and dead-block pop),
/// R2-H1 (compact calling rt-nhr-safe helpers directly/transitively), and R2-M1 (arbitrary framed spill & compact read).
// local
fn xav_pol_neg_s1_r2_cases() -> Vec<Val> {
    vec![
        vec![
            "s1-neg-r2-compact-direct-tk2-trap",
            true,
            xav_pol_dump("xfn_s1n42", 0, vec![
                vec![0, "xfn_s1n42"],
                vec![18, 12],
                vec![4, 12, 9],
                vec![9, "rt_type_err"],
                vec![19, 12],
                vec![21]
            ]),
            "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
        ],
        vec![
            "s1-neg-r2-compact-calls-tk2-sibling",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1n42b",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_s1n42b"],
                        vec![18, 12],
                        vec![4, 12, 9],
                        vec![9, "xfn_s1n42b_te"],
                        vec![19, 12],
                        vec![21]
                    ]
                ],
                vec!["xfn_s1n42b_te", 0, 80, true, vec![vec![0, "xfn_s1n42b_te"], vec![7, "rt_type_err"]]]
            ]),
            "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
        ],
        vec![
            "s1-neg-r3-b1-framed-calls-compact-tk2-pruned",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1n42c_top",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_s1n42c_top"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 1515870755],
                        vec![12, 4, 24],
                        vec![3, 5, -16, 12],
                        vec![3, 5, -24, 13],
                        vec![4, 12, 1],
                        vec![9, "xfn_s1n42c_mid"],
                        vec![2, 12, 5, -16],
                        vec![2, 13, 5, -24],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_s1n42c_mid",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_s1n42c_mid"],
                        vec![18, 12],
                        vec![4, 12, 2],
                        vec![9, "xfn_s1n42c_bot"],
                        vec![19, 12],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_s1n42c_bot",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_s1n42c_bot"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 1515870752],
                        vec![12, 4, 24],
                        vec![3, 5, -16, 12],
                        vec![7, "rt_type_err"]
                    ]
                ]
            ]),
            "xfn_s1n42c_top@3: R4 violation: no-heap-regs frame header push-i 1515870755 outside no-heap-regs function"
        ],
        vec![
            "s1-neg-r2-compact-push-pop-push-r12",
            true,
            xav_pol_dump("xfn_s1n43", 0, vec![
                vec![0, "xfn_s1n43"],
                vec![18, 12],
                vec![19, 12],
                vec![18, 12],
                vec![4, 12, 1],
                vec![19, 0],
                vec![21]
            ]),
            "R3/R4 violation: compact pop reg mismatch for saved callee-saved slot"
        ],
        vec![
            "s1-neg-r2-compact-dead-block-pop-r12",
            true,
            xav_pol_dump("xfn_s1n44", 0, vec![
                vec![0, "xfn_s1n44"],
                vec![18, 12],
                vec![4, 12, 1],
                vec![19, 0],
                vec![21],
                vec![0, 90],
                vec![19, 12],
                vec![21]
            ]),
            "R3/R4 violation: compact pop reg mismatch for saved callee-saved slot"
        ],
        vec![
            "s1-neg-r2-compact-calls-rt-nhr-safe-sibling",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_s1n45",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_s1n45"],
                        vec![18, 12],
                        vec![4, 12, 9],
                        vec![9, "xfn_s1n45_car"],
                        vec![19, 12],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_s1n45_car",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_s1n45_car"], vec![12, 4, 8], vec![9, "rt_b_car"], vec![11, 4, 8], vec![21]]
                ]
            ]),
            "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
        ],
        vec![
            "s1-neg-r2-compact-direct-rt-nhr-safe",
            true,
            xav_pol_dump("xfn_s1n45b", 0, vec![
                vec![0, "xfn_s1n45b"],
                vec![18, 12],
                vec![4, 12, 9],
                vec![9, "rt_b_car"],
                vec![19, 12],
                vec![21]
            ]),
            "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
        ],
        vec![
            "s1-neg-r2-framed-arbitrary-r12-spill",
            true,
            xav_pol_dump("xfn_s1n46", 0, vec![
                vec![0, "xfn_s1n46"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1515870752],
                vec![12, 4, 40],
                vec![3, 5, -32, 12],
                vec![2, 0, 5, -32],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "R4 violation: read of unsaved/uninitialized heap reg r12 in no-heap-regs function"
        ],
        vec![
            "s1-neg-r2-compact-read-saved-r12-slot",
            true,
            xav_pol_dump("xfn_s1n47", 0, vec![vec![0, "xfn_s1n47"], vec![18, 12], vec![2, 0, 4, 0], vec![19, 12], vec![21]]),
            "R4 violation: unframed read of saved heap-register slot"
        ],
        vec![
            "s1-neg-r3-compact-read-saved-r13-slot-off8",
            true,
            xav_pol_dump("xfn_s1n47b", 0, vec![
                vec![0, "xfn_s1n47b"],
                vec![18, 13],
                vec![18, 3],
                vec![2, 0, 4, 8],
                vec![19, 3],
                vec![19, 13],
                vec![21]
            ]),
            "R4 violation: unframed read of saved heap-register slot"
        ],
        vec![
            "s1-neg-r2-unframed-push-r12-pop-rax-leak",
            true,
            xav_pol_dump("xfn_s1n48", 0, vec![vec![0, "xfn_s1n48"], vec![18, 12], vec![19, 0], vec![21]]),
            "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
        ]
    ]
}

/// Positive ISR callee-save exemption regressions: saving/reloading caller-saved GPRs (never rax, zero gs: ops) in
/// entry block / epilogue tail does not mark those registers live-on-entry for callers.
// local
fn xav_pol_pos_isr_cases() -> Vec<Val> {
    vec![
        vec![
            "isr-pos-save-reload-caller-saved",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_isrp1a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_isrp1a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![4, 7, 7],
                        vec![4, 6, 7],
                        vec![9, "rt_b_cons"],
                        vec![4, 7, 8],
                        vec![9, "xfn_isrp1b"],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_isrp1b",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_isrp1b"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![12, 4, 24],
                        vec![3, 5, -16, 1],
                        vec![3, 5, -24, 2],
                        vec![3, 5, -32, 10],
                        vec![1, 0, 7],
                        vec![2, 1, 5, -16],
                        vec![2, 2, 5, -24],
                        vec![2, 10, 5, -32],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ]
            ])
        ]
    ]
}

/// Build one x86-64 negative case where caller passes `rsp` in exempt GPR `(reg . rname)` and callee tries to launder
/// the saved slot via `pop rcx` before epilogue reload.
// local
fn xav_pol_neg_isr_pop_fp_cases(regs: Vec<Val>) -> Vec<Val> {
    if regs.is_none() {
        None
    } else {
        let r = head(head(regs));
        let rn = tail(head(regs));
        let fa = concat("xfn_isrfpa_", rn);
        let fb = concat("xfn_isrfpb_", rn);
        let pop_r = (if (r == 1) { 2 } else { 1 });
        cons(
            vec![
                concat("isr-neg-pop-fp-", rn),
                true,
                xav_pol_fns_dump(vec![
                    vec![
                        fa,
                        0,
                        80,
                        true,
                        vec![
                            vec![0, fa],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![1, r, 4],
                            vec![9, fb],
                            vec![4, 0, 7],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    vec![
                        fb,
                        0,
                        80,
                        true,
                        vec![
                            vec![0, fb],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 16],
                            vec![3, 5, -16, r],
                            vec![19, pop_r],
                            vec![4, 6, 4919],
                            vec![3, pop_r, 16, 6],
                            vec![4, 0, 7],
                            vec![2, r, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]),
                if (r == 10) {
                    concat("function ", fb, " reads r10 as its closure environment")
                } else {
                    concat("frame pointer passed in ", rn, " to ", fb)
                }
            ],
            xav_pol_neg_isr_pop_fp_cases(tail(regs))
        )
    }
}

/// Negative ISR callee-save exemption regressions: rax, multi-value (gs:[216]), and pop laundering of r10 and frame
/// pointers across all 8 exempt GPRs must never bypass liveness checks.
// local
fn xav_pol_neg_isr_cases() -> Vec<Val> {
    append(
        vec![
            vec![
                "isr-neg-save-reload-rax",
                true,
                xav_pol_fns_dump(vec![
                    vec![
                        "xfn_isrn1a",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_isrn1a"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![1, 0, 4],
                            vec![9, "xfn_isrn1b"],
                            vec![1, 7, 0],
                            vec![1, 6, 0],
                            vec![9, "rt_b_cons"],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    vec![
                        "xfn_isrn1b",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_isrn1b"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![3, 5, -16, 0],
                            vec![2, 0, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]),
                "frame pointer passed in rax to xfn_isrn1b"
            ],
            vec![
                "isr-neg-save-reload-mv-rdx",
                true,
                xav_pol_fns_dump(vec![
                    vec![
                        "xfn_isrn2a",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_isrn2a"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![1, 2, 4],
                            vec![9, "xfn_isrn2b"],
                            vec![1, 7, 0],
                            vec![1, 6, 2],
                            vec![9, "rt_b_cons"],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    vec![
                        "xfn_isrn2b",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_isrn2b"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![3, 5, -16, 2],
                            vec![4, 2, 8],
                            vec![4, 0, 8],
                            vec![4, 11, 2],
                            vec![71, 216, 11],
                            vec![14, 11, 5, 16],
                            vec![71, 224, 11],
                            vec![2, 2, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]),
                "frame pointer passed in rdx to xfn_isrn2b"
            ],
            vec![
                "isr-neg-pop-r10-clo",
                true,
                xav_pol_fns_dump(vec![
                    vec![
                        "xfn_isrn3a",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_isrn3a"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![4, 10, 4096],
                            vec![9, "xfn_isrn3b"],
                            vec![4, 0, 7],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    vec![
                        "xfn_isrn3b",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_isrn3b"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 16],
                            vec![3, 5, -16, 10],
                            vec![19, 1],
                            vec![2, 2, 1, 36],
                            vec![4, 0, 7],
                            vec![2, 10, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]),
                "reads r10"
            ]
        ],
        xav_pol_neg_isr_pop_fp_cases(vec![
            cons(1, "rcx"),
            cons(2, "rdx"),
            cons(6, "rsi"),
            cons(7, "rdi"),
            cons(8, "r8"),
            cons(9, "r9"),
            cons(10, "r10"),
            cons(11, "r11")
        ])
    )
}

/// Positive regressions for the three sound IR-verifier refinements: (a) `and r, imm; je` zero-equality refinement,
/// (b) aligned 8-byte `movsd` store overwriting a `'clob` spill slot, and (c) signed `cmp r, imm; jcc` proving `r != 7`
/// clearing nil-only `nfx` (when `cd.ptr60` is clear).
// local
fn xav_pol_pos_fp3_cases() -> Vec<Val> {
    vec![
        vec![
            "fp3-pos-and-ri-je-zero",
            true,
            xav_pol_dump("xfn_fp3p1", 2, vec![
                vec![0, "xfn_fp3p1"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 2],
                vec![18, 3],
                vec![20, 7],
                vec![12, 4, 64],
                vec![1, 6, 7],
                vec![31, 6, 7],
                vec![5, "e", 9],
                vec![4, 0, 7],
                vec![2, 3, 5, -16],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, 9],
                vec![3, 5, -24, 6],
                vec![9, "rt_b_cons"],
                vec![2, 3, 5, -16],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ],
        vec![
            "fp3-pos-movsd-overwrite-clob",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_fp3p2a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_fp3p2a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![12, 4, 32],
                        vec![9, "xfn_fp3p2b"],
                        vec![3, 5, -16, 6],
                        vec![96, 5, -16, 0],
                        vec![95, 1, 5, -16],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_fp3p2b",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_fp3p2b"], vec![70, 6, 0], vec![4, 0, 7], vec![21]]
                ]
            ])
        ],
        vec![
            "fp3-pos-nonnil-cmp-lea-extra-arg",
            true,
            xav_pol_dump("xfn_fp3p3", 0, vec![
                vec![0, "xfn_fp3p3"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 16],
                vec![4, 1, 16],
                vec![10, 7, 0],
                vec![5, "e", 8],
                vec![4, 1, 7],
                vec![0, 8],
                vec![10, 1, 8],
                vec![5, "l", 9],
                vec![14, 0, 1, -8],
                vec![71, 512, 0],
                vec![150, 200, 1],
                vec![0, 9],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ],
        vec![
            "fp3-pos-nonnil-je7-fall",
            true,
            xav_pol_dump("xfn_fp3p4", 0, vec![
                vec![0, "xfn_fp3p4"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 16],
                vec![4, 1, 16],
                vec![10, 7, 0],
                vec![5, "e", 8],
                vec![4, 1, 7],
                vec![0, 8],
                vec![10, 1, 7],
                vec![5, "e", 10],
                vec![14, 0, 1, -8],
                vec![71, 512, 0],
                vec![150, 200, 1],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, 10],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ],
        vec![
            "fp3-pos-nonnil-jg6-fall",
            true,
            xav_pol_dump("xfn_fp3p5", 0, vec![
                vec![0, "xfn_fp3p5"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 16],
                vec![4, 1, 16],
                vec![10, 7, 0],
                vec![5, "e", 8],
                vec![4, 1, 7],
                vec![0, 8],
                vec![10, 1, 6],
                vec![5, "g", 10],
                vec![14, 0, 1, -8],
                vec![71, 512, 0],
                vec![150, 200, 1],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, 10],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ],
        vec![
            "fp3-pos-nonnil-je7-trap-target",
            true,
            xav_pol_dump("xfn_fp3p6", 0, vec![
                vec![0, "xfn_fp3p6"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 16],
                vec![4, 1, 16],
                vec![10, 7, 0],
                vec![5, "e", 8],
                vec![4, 1, 7],
                vec![0, 8],
                vec![10, 1, 7],
                vec![5, "e", "rt_fx_ovf"],
                vec![14, 0, 1, -8],
                vec![71, 512, 0],
                vec![150, 200, 1],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ],
        vec![
            "fp3-pos-and-ri-jne-fall",
            true,
            xav_pol_dump("xfn_fp3p7", 2, vec![
                vec![0, "xfn_fp3p7"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 2],
                vec![18, 3],
                vec![20, 7],
                vec![12, 4, 64],
                vec![1, 6, 7],
                vec![31, 6, 7],
                vec![5, "ne", 9],
                vec![3, 5, -24, 6],
                vec![9, "rt_b_cons"],
                vec![4, 0, 7],
                vec![2, 3, 5, -16],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, 9],
                vec![4, 0, 7],
                vec![2, 3, 5, -16],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ],
        vec![
            "fp3-pos-and-ri-copy-fx7",
            true,
            xav_pol_dump("xfn_fp3p8", 2, vec![
                vec![0, "xfn_fp3p8"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 2],
                vec![18, 3],
                vec![20, 7],
                vec![12, 4, 64],
                vec![1, 1, 7],
                vec![1, 2, 1],
                vec![31, 2, 7],
                vec![5, "e", 9],
                vec![4, 0, 7],
                vec![2, 3, 5, -16],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, 9],
                vec![23, 1, 1],
                vec![3, 5, -24, 1],
                vec![9, "rt_b_cons"],
                vec![2, 3, 5, -16],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ],
        vec![
            "fp3-pos-and-ri-setcc-movzx-jne",
            true,
            xav_pol_dump("xfn_fp3p9", 2, vec![
                vec![0, "xfn_fp3p9"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 2],
                vec![18, 3],
                vec![20, 7],
                vec![12, 4, 64],
                vec![1, 1, 7],
                vec![1, 2, 1],
                vec![31, 2, 7],
                vec![140, "e", 6],
                vec![141, 6],
                vec![5, "ne", 9],
                vec![23, 1, 1],
                vec![3, 5, -24, 1],
                vec![4, 6, 7],
                vec![9, "rt_b_cons"],
                vec![2, 3, 5, -16],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, 9],
                vec![3, 5, -24, 6],
                vec![9, "rt_b_cons"],
                vec![2, 3, 5, -16],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ],
        vec![
            "fp3-pos-fx-guard-slot-intervening-load",
            true,
            xav_pol_dump("xfn_fp3p10", 2, vec![
                vec![0, "xfn_fp3p10"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 2],
                vec![18, 3],
                vec![20, 7],
                vec![12, 4, 64],
                vec![3, 5, -48, 6],
                vec![3, 5, -56, 7],
                vec![2, 1, 5, -56],
                vec![2, 2, 5, -48],
                vec![13, 1, 7],
                vec![5, "ne", 9],
                vec![9, "rt_b_cons"],
                vec![2, 0, 5, -56],
                vec![12, 0, 8],
                vec![3, 5, -24, 0],
                vec![4, 7, 7],
                vec![4, 6, 7],
                vec![9, "rt_b_cons"],
                vec![0, 9],
                vec![4, 0, 7],
                vec![2, 3, 5, -16],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ]
    ]
}

/// Companion negative cases for `and r, 7; setcc; movzx; jcc` copy-clobber and `xav-fx-guard-slot` intervening
/// store / register-clobber boundaries.
// local
fn xav_pol_neg_fp3b_cases() -> Vec<Val> {
    vec![
        vec![
            "fp3-neg-and-ri-setcc-clobbers-copy",
            true,
            xav_pol_dump("xfn_fp3n3b", 2, vec![
                vec![0, "xfn_fp3n3b"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 2],
                vec![18, 3],
                vec![20, 7],
                vec![12, 4, 64],
                vec![1, 1, 7],
                vec![1, 2, 1],
                vec![31, 2, 7],
                vec![140, "e", 1],
                vec![141, 1],
                vec![5, "ne", 9],
                vec![3, 5, -24, 1],
                vec![9, "rt_b_cons"],
                vec![0, 9],
                vec![4, 0, 7],
                vec![2, 3, 5, -16],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "R1 violation"
        ],
        vec![
            "fp3-neg-fx-guard-slot-intervening-store",
            true,
            xav_pol_dump("xfn_fp3n3c", 2, vec![
                vec![0, "xfn_fp3n3c"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 2],
                vec![18, 3],
                vec![20, 7],
                vec![12, 4, 64],
                vec![4, 6, 7],
                vec![3, 5, -56, 7],
                vec![2, 1, 5, -56],
                vec![3, 5, -56, 6],
                vec![13, 1, 7],
                vec![5, "ne", 9],
                vec![2, 0, 5, -56],
                vec![12, 0, 8],
                vec![3, 5, -24, 0],
                vec![9, "rt_b_cons"],
                vec![0, 9],
                vec![4, 0, 7],
                vec![2, 3, 5, -16],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "R1 violation"
        ],
        vec![
            "fp3-neg-fx-guard-slot-intervening-clobber-tr",
            true,
            xav_pol_dump("xfn_fp3n3d", 2, vec![
                vec![0, "xfn_fp3n3d"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 2],
                vec![18, 3],
                vec![20, 7],
                vec![12, 4, 64],
                vec![4, 6, 7],
                vec![3, 5, -56, 6],
                vec![3, 5, -64, 7],
                vec![2, 1, 5, -56],
                vec![2, 1, 5, -64],
                vec![13, 1, 7],
                vec![5, "ne", 9],
                vec![2, 0, 5, -56],
                vec![12, 0, 8],
                vec![3, 5, -24, 0],
                vec![9, "rt_b_cons"],
                vec![0, 9],
                vec![4, 0, 7],
                vec![2, 3, 5, -16],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "R1 violation"
        ]
    ]
}

/// Crafted adversarial negatives ensuring none of the three IR-verifier refinements (a/b/c) can be bypassed.
// local
fn xav_pol_neg_fp3_cases() -> Vec<Val> {
    vec![
        vec![
            "fp3-neg-and-ri-wrong-polarity",
            true,
            xav_pol_dump("xfn_fp3n1", 2, vec![
                vec![0, "xfn_fp3n1"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 2],
                vec![18, 3],
                vec![20, 7],
                vec![12, 4, 64],
                vec![1, 6, 7],
                vec![31, 6, 7],
                vec![5, "e", 9],
                vec![3, 5, -24, 6],
                vec![9, "rt_b_cons"],
                vec![0, 9],
                vec![4, 0, 7],
                vec![2, 3, 5, -16],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "R1 violation"
        ],
        vec![
            "fp3-neg-and-ri-copy-not-refined",
            true,
            xav_pol_dump("xfn_fp3n2", 2, vec![
                vec![0, "xfn_fp3n2"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 2],
                vec![18, 3],
                vec![20, 7],
                vec![12, 4, 64],
                vec![4, 2, 8],
                vec![31, 2, 1],
                vec![1, 6, 2],
                vec![31, 6, 8],
                vec![5, "e", 9],
                vec![4, 0, 7],
                vec![2, 3, 5, -16],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, 9],
                vec![3, 5, -24, 2],
                vec![9, "rt_b_cons"],
                vec![2, 3, 5, -16],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "R1 violation"
        ],
        vec![
            "fp3-neg-and-ri-retaddr-adr",
            true,
            xav_pol_dump("xfn_fp3n3", 2, vec![
                vec![0, "xfn_fp3n3"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 2],
                vec![18, 3],
                vec![20, 7],
                vec![12, 4, 64],
                vec![2, 0, 5, 8],
                vec![31, 0, -8],
                vec![5, "e", 9],
                vec![4, 0, 7],
                vec![2, 3, 5, -16],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, 9],
                vec![3, 5, -24, 0],
                vec![9, "rt_b_cons"],
                vec![2, 3, 5, -16],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "R1 violation"
        ],
        vec![
            "fp3-neg-clob-movsd-load",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_fp3n4a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_fp3n4a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![12, 4, 32],
                        vec![9, "xfn_fp3n4b"],
                        vec![3, 5, -16, 6],
                        vec![95, 0, 5, -16],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_fp3n4b",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_fp3n4b"], vec![70, 6, 0], vec![4, 0, 7], vec![21]]
                ]
            ]),
            "partial, vector or atomic access to a call-clobbered spill slot"
        ],
        vec![
            "fp3-neg-clob-movsd-unaligned",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_fp3n5a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_fp3n5a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![12, 4, 32],
                        vec![9, "xfn_fp3n5b"],
                        vec![3, 5, -24, 6],
                        vec![96, 5, -20, 0],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_fp3n5b",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_fp3n5b"], vec![70, 6, 0], vec![4, 0, 7], vec![21]]
                ]
            ]),
            "partial, vector or atomic access to a call-clobbered spill slot"
        ],
        vec![
            "fp3-neg-clob-movsd-reload-gpr-root",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_fp3n6a",
                    2,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_fp3n6a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 2],
                        vec![18, 3],
                        vec![20, 7],
                        vec![12, 4, 64],
                        vec![9, "xfn_fp3n6b"],
                        vec![3, 5, -40, 6],
                        vec![96, 5, -40, 0],
                        vec![2, 0, 5, -40],
                        vec![3, 5, -24, 0],
                        vec![9, "rt_b_cons"],
                        vec![2, 3, 5, -16],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_fp3n6b",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_fp3n6b"], vec![70, 6, 0], vec![4, 0, 7], vec![21]]
                ]
            ]),
            "R1 violation"
        ],
        vec![
            "fp3-neg-clob-movsd-k57-adr",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_fp3n7a",
                    2,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_fp3n7a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 2],
                        vec![18, 3],
                        vec![20, 7],
                        vec![12, 4, 64],
                        vec![9, "xfn_fp3n7b"],
                        vec![3, 5, -40, 6],
                        vec![2, 1, 5, 8],
                        vec![79, 0, 1],
                        vec![96, 5, -40, 0],
                        vec![2, 0, 5, -40],
                        vec![35, 0, 3],
                        vec![34, 0, 3],
                        vec![3, 5, -24, 0],
                        vec![9, "rt_b_cons"],
                        vec![2, 3, 5, -16],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_fp3n7b",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_fp3n7b"], vec![70, 6, 0], vec![4, 0, 7], vec![21]]
                ]
            ]),
            "R1 violation"
        ],
        vec![
            "fp3-neg-nonnil-heap-ptr-cmp8",
            true,
            xav_pol_dump("xfn_fp3n8", 0, vec![
                vec![0, "xfn_fp3n8"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 16],
                vec![9, "rt_b_cons"],
                vec![10, 0, 8],
                vec![5, "l", 9],
                vec![14, 1, 0, -8],
                vec![71, 512, 1],
                vec![150, 200, 1],
                vec![0, 9],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "raw word stored into the GC-scanned extra-args gs:[512..8704)"
        ],
        vec![
            "fp3-neg-nonnil-sym-ptr-cmp8",
            true,
            xav_pol_dump("xfn_fp3n9", 0, vec![
                vec![0, "xfn_fp3n9"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 16],
                vec![16, 0, "xsym_1"],
                vec![10, 0, 8],
                vec![5, "l", 9],
                vec![14, 1, 0, -8],
                vec![71, 512, 1],
                vec![150, 200, 1],
                vec![0, 9],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "raw word stored into the GC-scanned extra-args gs:[512..8704)"
        ],
        vec![
            "fp3-neg-nonnil-wrong-bound-cmp7",
            true,
            xav_pol_dump("xfn_fp3n10", 0, vec![
                vec![0, "xfn_fp3n10"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 16],
                vec![4, 0, 7],
                vec![10, 0, 7],
                vec![5, "l", 9],
                vec![14, 1, 0, -8],
                vec![71, 512, 1],
                vec![150, 200, 1],
                vec![0, 9],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "raw word stored into the GC-scanned extra-args gs:[512..8704)"
        ],
        vec![
            "fp3-neg-nonnil-wrong-polarity-jge",
            true,
            xav_pol_dump("xfn_fp3n11", 0, vec![
                vec![0, "xfn_fp3n11"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 16],
                vec![4, 0, 7],
                vec![10, 0, 8],
                vec![5, "ge", 9],
                vec![14, 1, 0, -8],
                vec![71, 512, 1],
                vec![150, 200, 1],
                vec![0, 9],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "raw word stored into the GC-scanned extra-args gs:[512..8704)"
        ],
        vec![
            "fp3-neg-nonnil-je7-target",
            true,
            xav_pol_dump("xfn_fp3n12", 0, vec![
                vec![0, "xfn_fp3n12"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 16],
                vec![4, 1, 16],
                vec![10, 7, 0],
                vec![5, "e", 8],
                vec![4, 1, 7],
                vec![0, 8],
                vec![10, 1, 7],
                vec![5, "e", 10],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, 10],
                vec![14, 0, 1, -8],
                vec![71, 512, 0],
                vec![150, 200, 1],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "raw word stored into the GC-scanned extra-args gs:[512..8704)"
        ],
        vec![
            "fp3-neg-nonnil-jle7-target",
            true,
            xav_pol_dump("xfn_fp3n13", 0, vec![
                vec![0, "xfn_fp3n13"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 16],
                vec![4, 1, 16],
                vec![10, 7, 0],
                vec![5, "e", 8],
                vec![4, 1, 7],
                vec![0, 8],
                vec![10, 1, 7],
                vec![5, "le", 10],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, 10],
                vec![14, 0, 1, -8],
                vec![71, 512, 0],
                vec![150, 200, 1],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "raw word stored into the GC-scanned extra-args gs:[512..8704)"
        ],
        vec![
            "fp3-neg-nonnil-jg7-fall",
            true,
            xav_pol_dump("xfn_fp3n14", 0, vec![
                vec![0, "xfn_fp3n14"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 16],
                vec![4, 1, 16],
                vec![10, 7, 0],
                vec![5, "e", 8],
                vec![4, 1, 7],
                vec![0, 8],
                vec![10, 1, 7],
                vec![5, "g", 10],
                vec![14, 0, 1, -8],
                vec![71, 512, 0],
                vec![150, 200, 1],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, 10],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "raw word stored into the GC-scanned extra-args gs:[512..8704)"
        ],
        vec![
            "fp3-neg-nonnil-jge7-target",
            true,
            xav_pol_dump("xfn_fp3n15", 0, vec![
                vec![0, "xfn_fp3n15"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 16],
                vec![4, 1, 16],
                vec![10, 7, 0],
                vec![5, "e", 8],
                vec![4, 1, 7],
                vec![0, 8],
                vec![10, 1, 7],
                vec![5, "ge", 10],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, 10],
                vec![14, 0, 1, -8],
                vec![71, 512, 0],
                vec![150, 200, 1],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "raw word stored into the GC-scanned extra-args gs:[512..8704)"
        ],
        vec![
            "fp3-neg-and-ri-jne-target",
            true,
            xav_pol_dump("xfn_fp3n16", 2, vec![
                vec![0, "xfn_fp3n16"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 2],
                vec![18, 3],
                vec![20, 7],
                vec![12, 4, 64],
                vec![1, 6, 7],
                vec![31, 6, 7],
                vec![5, "ne", 9],
                vec![4, 0, 7],
                vec![2, 3, 5, -16],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21],
                vec![0, 9],
                vec![3, 5, -24, 6],
                vec![9, "rt_b_cons"],
                vec![4, 0, 7],
                vec![2, 3, 5, -16],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "R1 violation"
        ]
    ]
}

/// A caller passing `rdi` = fixnum 1 (and `pre`, extra setup before it) and directly calling `callee`, whose leaf body
/// `pair` computes a clz-style value into `d` from rdi (r11 = 127) and returns it tagged.
// local
fn xav_pol_bsx_dump(caller: String, callee: String, pre: Vec<Val>, pair: Vec<Val>, d: i64) -> Vec<Val> {
    xav_pol_fns_dump(vec![
        vec![
            caller,
            0,
            80,
            true,
            append(
                vec![vec![0, caller], vec![18, 5], vec![1, 5, 4], vec![20, 0], vec![12, 4, 16]],
                append(pre, vec![vec![4, 7, 8], vec![9, callee], vec![1, 4, 5], vec![19, 5], vec![21]])
            )
        ],
        vec![
            callee,
            0,
            80,
            true,
            append(
                vec![vec![0, callee], vec![4, 11, 127]],
                append(pair, vec![vec![33, d, 63], vec![1, 0, d], vec![35, 0, 3], vec![21]])
            )
        ]
    ])
}

/// Positives: `bsf`/`bsr d, s` + `cmove d, t` (the x86-64 clz/ctz lowering) fully defines `d`, so a destination r10 does
/// not make its function a closure-environment reader and a destination argument register is not passed by its callers.
// local
fn xav_pol_pos_bsx_cases() -> Vec<Val> {
    vec![
        vec![
            "bsx-pos-bsr-cmove-r10-direct-call",
            true,
            xav_pol_bsx_dump("xfn_bsxp1a", "xfn_bsxp1b", None, vec![vec![139, 10, 7], vec![76, "e", 10, 11]], 10)
        ],
        vec![
            "bsx-pos-bsf-cmove-r10-direct-call",
            true,
            xav_pol_bsx_dump("xfn_bsxp2a", "xfn_bsxp2b", None, vec![vec![78, 10, 7], vec![76, "e", 10, 11]], 10)
        ],
        vec![
            "bsx-pos-bsr-cmove-rsi-frame-ptr-not-passed",
            true,
            xav_pol_bsx_dump("xfn_bsxp3a", "xfn_bsxp3b", vec![vec![1, 6, 5]], vec![vec![139, 6, 7], vec![76, "e", 6, 11]], 6)
        ]
    ]
}

/// Negatives: every variant of the pair that lets the old destination survive (or reads it) still reads it on entry.
// local
fn xav_pol_neg_bsx_cases() -> Vec<Val> {
    vec![
        vec![
            "bsx-neg-cmovne-keeps-r10",
            true,
            xav_pol_bsx_dump("xfn_bsxn1a", "xfn_bsxn1b", None, vec![vec![139, 10, 7], vec![76, "ne", 10, 11]], 10),
            "xfn_bsxn1a@6: function xfn_bsxn1b reads r10 as its closure environment"
        ],
        vec![
            "bsx-neg-src-is-dst",
            true,
            xav_pol_bsx_dump("xfn_bsxn2a", "xfn_bsxn2b", None, vec![vec![139, 10, 10], vec![76, "e", 10, 11]], 10),
            "xfn_bsxn2a@6: function xfn_bsxn2b reads r10 as its closure environment"
        ],
        vec![
            "bsx-neg-cmove-src-is-dst",
            true,
            xav_pol_bsx_dump("xfn_bsxn3a", "xfn_bsxn3b", None, vec![vec![78, 10, 7], vec![76, "e", 10, 10]], 10),
            "xfn_bsxn3a@6: function xfn_bsxn3b reads r10 as its closure environment"
        ],
        vec![
            "bsx-neg-flags-rewritten-between",
            true,
            xav_pol_bsx_dump("xfn_bsxn4a", "xfn_bsxn4b", None, vec![vec![139, 10, 7], vec![10, 6, 0], vec![76, "e", 10, 11]], 10),
            "xfn_bsxn4a@6: function xfn_bsxn4b reads r10 as its closure environment"
        ],
        vec![
            "bsx-neg-cmove-first",
            true,
            xav_pol_bsx_dump("xfn_bsxn5a", "xfn_bsxn5b", None, vec![vec![76, "e", 10, 11], vec![139, 10, 7]], 10),
            "xfn_bsxn5a@6: function xfn_bsxn5b reads r10 as its closure environment"
        ],
        vec![
            "bsx-neg-cmove-other-dst",
            true,
            xav_pol_bsx_dump("xfn_bsxn6a", "xfn_bsxn6b", None, vec![vec![78, 10, 7], vec![76, "e", 6, 11]], 10),
            "xfn_bsxn6a@6: function xfn_bsxn6b reads r10 as its closure environment"
        ],
        vec![
            "bsx-neg-cmovne-frame-ptr-passed",
            true,
            xav_pol_bsx_dump("xfn_bsxn7a", "xfn_bsxn7b", vec![vec![1, 6, 5]], vec![vec![139, 6, 7], vec![76, "ne", 6, 11]], 6),
            "xfn_bsxn7a@7: frame pointer passed in rsi to xfn_bsxn7b"
        ],
        vec![
            "bsx-neg-src-reads-frame-ptr",
            true,
            xav_pol_bsx_dump("xfn_bsxn8a", "xfn_bsxn8b", vec![vec![1, 6, 5]], vec![vec![139, 0, 6], vec![76, "e", 0, 11]], 0),
            "xfn_bsxn8a@7: frame pointer passed in rsi to xfn_bsxn8b"
        ],
        vec![
            "bsx-neg-cmove-src-reads-frame-ptr",
            true,
            xav_pol_bsx_dump("xfn_bsxn9a", "xfn_bsxn9b", vec![vec![1, 6, 5]], vec![vec![78, 0, 7], vec![76, "e", 0, 6]], 0),
            "xfn_bsxn9a@7: frame pointer passed in rsi to xfn_bsxn9b"
        ]
    ]
}

/// Caller passing a dead rcx, clobbered by its call to the TC-reading (so not IPRA-clean) `xfn_tsv_clob`, to callee
/// `cb`, whose body `insts` runs inside a `push rbp; mov rbp, rsp; push 0; sub rsp, 24` frame after it parks rcx in
/// [rbp-16]; `xfn_tsv_leaf` reads no argument.
// local
fn xav_pol_tsv_pair(ca: String, cb: String, insts: Vec<Val>) -> Vec<Val> {
    xav_pol_fns_dump(vec![
        vec![
            ca,
            0,
            80,
            true,
            vec![
                vec![0, ca],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 8],
                vec![4, 7, 7],
                vec![9, "xfn_tsv_clob"],
                vec![4, 7, 7],
                vec![4, 6, 7],
                vec![4, 2, 7],
                vec![9, cb],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]
        ],
        vec![
            cb,
            0,
            80,
            true,
            append(
                vec![vec![0, cb], vec![18, 5], vec![1, 5, 4], vec![20, 0], vec![12, 4, 24], vec![3, 5, -16, 1]],
                append(insts, vec![vec![4, 0, 7], vec![1, 4, 5], vec![19, 5], vec![21]])
            )
        ],
        vec![
            "xfn_tsv_clob",
            0,
            80,
            true,
            vec![vec![0, "xfn_tsv_clob"], vec![70, 6, 0], vec![4, 0, 7], vec![21]]
        ],
        vec!["xfn_tsv_leaf", 0, 80, true, vec![vec![0, "xfn_tsv_leaf"], vec![4, 0, 7], vec![21]]]
    ])
}

/// Positive temporary-save regressions (xav-amir-tsv-save-p): a spill of a caller-saved register whose every reload
/// leaves it dead reads no argument, so a caller may pass that register dead, clobbered, or holding a frame pointer.
// local
fn xav_pol_pos_tsv_cases() -> Vec<Val> {
    vec![
        vec![
            "tsv-pos-park-around-temp",
            true,
            xav_pol_tsv_pair("xfn_tsvp1a", "xfn_tsvp1b", vec![vec![1, 1, 7], vec![37, 1, 7], vec![3, 5, -24, 1], vec![2, 1, 5, -16]])
        ],
        vec![
            "tsv-pos-guarded-loop-preheader",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_tsvp2a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_tsvp2a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![12, 4, 8],
                        vec![4, 7, 7],
                        vec![9, "xfn_tsv_clob"],
                        vec![4, 7, 7],
                        vec![4, 6, 8],
                        vec![4, 2, 16],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![7, "xfn_tsvp2b"]
                    ]
                ],
                vec![
                    "xfn_tsv_clob",
                    0,
                    80,
                    true,
                    vec![vec![0, "xfn_tsv_clob"], vec![70, 6, 0], vec![4, 0, 7], vec![21]]
                ],
                vec![
                    "xfn_tsvp2b",
                    1,
                    80,
                    None,
                    vec![
                        vec![0, "xfn_tsvp2b"],
                        vec![70, 11, 504],
                        vec![22, 4, 11],
                        vec![5, "be", "rt_sb_stack_err"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 1],
                        vec![12, 4, 40],
                        vec![3, 5, -16, 7],
                        vec![3, 5, -48, 1],
                        vec![1, 1, 6],
                        vec![37, 1, 6],
                        vec![3, 5, -40, 1],
                        vec![2, 1, 5, -48],
                        vec![4, 2, 16],
                        vec![7, 9201],
                        vec![0, 9200],
                        vec![2, 1, 5, -40],
                        vec![11, 1, 8],
                        vec![3, 5, -40, 1],
                        vec![11, 2, -8],
                        vec![0, 9201],
                        vec![10, 2, 8],
                        vec![5, "g", 9200],
                        vec![4, 7, 7],
                        vec![4, 6, 7],
                        vec![9, "rt_b_cons"],
                        vec![2, 0, 5, -16],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ]
            ])
        ],
        vec![
            "tsv-pos-post-save-sub-rsp",
            true,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_isrn4a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_isrn4a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![12, 4, 8],
                        vec![1, 2, 4],
                        vec![9, "xfn_isrn4b"],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_isrn4b",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_isrn4b"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![12, 4, 16],
                        vec![3, 5, -16, 2],
                        vec![12, 4, 8],
                        vec![4, 0, 7],
                        vec![2, 2, 5, -16],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ]
            ])
        ],
        vec!["nhr-pos-calls-guarded-framed-nhr", None, xav_pol_nhr_guard_pair("xfn_nhrgp", None, None)],
        vec![
            "nhr-pos-calls-shrink-wrapped-nhr",
            None,
            xav_pol_nhr_shrink_pair("xfn_nhrsp", vec![vec![22, 6, 2]])
        ],
        vec![
            "nhr-pos-guard-not-before-frame",
            None,
            xav_pol_nhr_guard_pair("xfn_nhrgp2", vec![vec![4, 0, 7]], None)
        ],
        vec![
            "nhr-pos-shrink-prefix-moves-rsp",
            None,
            xav_pol_nhr_shrink_pair("xfn_nhrsp2", vec![vec![12, 4, 8], vec![11, 4, 8], vec![22, 6, 2]])
        ]
    ]
}

/// Framed no-heap-regs caller borrowing r12 across a call to a callee that runs `pre`, then `jge` to a frameless
/// return, then the sunk stack guard and the frame of xav-pol-nhr-guard-pair's callee.
// local
fn xav_pol_nhr_shrink_pair(nm: String, pre: Vec<Val>) -> Vec<Val> {
    let ca = concat(nm, "_a");
    let cb = concat(nm, "_b");
    xav_pol_fns_dump(vec![
        vec![
            ca,
            0,
            80,
            true,
            vec![
                vec![0, ca],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1515870752],
                vec![12, 4, 24],
                vec![3, 5, -16, 12],
                vec![4, 12, 40],
                vec![4, 7, 8],
                vec![4, 6, 16],
                vec![9, cb],
                vec![23, 0, 12],
                vec![2, 12, 5, -16],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]
        ],
        vec![
            cb,
            0,
            80,
            None,
            append(
                cons(vec![0, cb], pre),
                vec![
                    vec![5, "ge", 9400],
                    vec![70, 11, 504],
                    vec![22, 4, 11],
                    vec![5, "be", "rt_sb_stack_err"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1515870752],
                    vec![12, 4, 24],
                    vec![3, 5, -16, 12],
                    vec![22, 7, 6],
                    vec![140, "l", 12],
                    vec![141, 12],
                    vec![4, 0, 7],
                    vec![2, 12, 5, -16],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21],
                    vec![0, 9400],
                    vec![4, 0, 7],
                    vec![21]
                ]
            )
        ]
    ])
}

/// Framed no-heap-regs caller borrowing r12 across a call to a guarded framed no-heap-regs callee that parks r12 in
/// [rbp-16] (header 0x5A5A5A20) and computes `rdi < rsi` into r12; the instructions `pre` go between the guard and the
/// frame push, and `nozx` replaces the zero-extension with a full read of r12.
// local
fn xav_pol_nhr_guard_pair(nm: String, pre: Vec<Val>, nozx: bool) -> Vec<Val> {
    let ca = concat(nm, "_a");
    let cb = concat(nm, "_b");
    xav_pol_fns_dump(vec![
        vec![
            ca,
            0,
            80,
            true,
            vec![
                vec![0, ca],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1515870752],
                vec![12, 4, 24],
                vec![3, 5, -16, 12],
                vec![4, 12, 40],
                vec![4, 7, 8],
                vec![4, 6, 16],
                vec![9, cb],
                vec![23, 0, 12],
                vec![2, 12, 5, -16],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]
        ],
        vec![
            cb,
            0,
            80,
            None,
            append(
                vec![vec![0, cb], vec![70, 11, 504], vec![22, 4, 11], vec![5, "be", "rt_sb_stack_err"]],
                append(
                    pre,
                    vec![
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 1515870752],
                        vec![12, 4, 24],
                        vec![3, 5, -16, 12],
                        vec![22, 7, 6],
                        vec![140, "l", 12],
                        (if al_truthy(&(nozx)) { vec![1, 0, 12] } else { vec![141, 12] }),
                        vec![4, 0, 7],
                        vec![2, 12, 5, -16],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                )
            )
        ]
    ])
}

/// Negative temporary-save regressions: each lets the parked rcx reach a use or the slot reach another reader, so the
/// spill reads rcx and the caller's clobbered rcx is rejected; plus guarded no-heap-regs prologue bypasses.
// local
fn xav_pol_neg_tsv_cases() -> Vec<Val> {
    let want = "call-clobbered register passed in rcx to xfn_tsvn";
    vec![
        vec![
            "tsv-neg-reload-read",
            None,
            xav_pol_tsv_pair("xfn_tsvn1a", "xfn_tsvn1b", vec![vec![4, 1, 7], vec![2, 1, 5, -16], vec![1, 0, 1]]),
            concat(want, "1b")
        ],
        vec![
            "tsv-neg-slot-other-reg",
            None,
            xav_pol_tsv_pair("xfn_tsvn2a", "xfn_tsvn2b", vec![vec![4, 1, 7], vec![2, 1, 5, -16], vec![2, 0, 5, -16]]),
            concat(want, "2b")
        ],
        vec![
            "tsv-neg-slot-lea-escape",
            None,
            xav_pol_tsv_pair("xfn_tsvn3a", "xfn_tsvn3b", vec![vec![4, 1, 7], vec![2, 1, 5, -16], vec![14, 6, 5, -16], vec![4, 6, 7]]),
            concat(want, "3b")
        ],
        vec![
            "tsv-neg-pop-in-body",
            None,
            xav_pol_tsv_pair("xfn_tsvn4a", "xfn_tsvn4b", vec![vec![4, 1, 7], vec![18, 2], vec![19, 2], vec![2, 1, 5, -16]]),
            concat(want, "4b")
        ],
        vec![
            "tsv-neg-rsp-based-load",
            None,
            xav_pol_tsv_pair("xfn_tsvn5a", "xfn_tsvn5b", vec![vec![4, 1, 7], vec![3, 4, 0, 7], vec![2, 6, 4, 0], vec![2, 1, 5, -16]]),
            concat(want, "5b")
        ],
        vec![
            "tsv-neg-mv-count-reads-rcx",
            None,
            xav_pol_tsv_pair("xfn_tsvn6a", "xfn_tsvn6b", vec![vec![4, 1, 7], vec![2, 1, 5, -16], vec![150, 216, 3]]),
            concat(want, "6b")
        ],
        vec![
            "tsv-neg-user-call-after-reload",
            None,
            xav_pol_tsv_pair("xfn_tsvn7a", "xfn_tsvn7b", vec![vec![4, 1, 7], vec![2, 1, 5, -16], vec![9, "xfn_tsv_leaf"]]),
            concat(want, "7b")
        ],
        vec![
            "tsv-neg-loop-reads-after-reload",
            None,
            xav_pol_tsv_pair("xfn_tsvn8a", "xfn_tsvn8b", vec![
                vec![4, 1, 7],
                vec![2, 1, 5, -16],
                vec![4, 2, 0],
                vec![7, 9301],
                vec![0, 9300],
                vec![1, 0, 1],
                vec![11, 2, 8],
                vec![0, 9301],
                vec![10, 2, 24],
                vec![5, "l", 9300]
            ]),
            concat(want, "8b")
        ],
        vec![
            "tsv-neg-second-store",
            None,
            xav_pol_tsv_pair("xfn_tsvn9a", "xfn_tsvn9b", vec![vec![4, 1, 7], vec![2, 1, 5, -16], vec![3, 5, -16, 2]]),
            concat(want, "9b")
        ],
        vec![
            "nhr-neg-setcc-without-zext",
            None,
            xav_pol_nhr_guard_pair("xfn_nhrgn2", None, true),
            "xfn_nhrgn2_b@11: R4 violation: read of unsaved/uninitialized heap reg r12"
        ],
        vec![
            "nhr-neg-shrink-prefix-reads-r12",
            None,
            xav_pol_nhr_shrink_pair("xfn_nhrsn1", vec![vec![22, 6, 12]]),
            "xfn_nhrsn1_b@1: R4 violation: read of unsaved/uninitialized heap reg r12"
        ],
        vec![
            "nhr-neg-guard-pre-reads-r12",
            None,
            xav_pol_nhr_guard_pair("xfn_nhrgn3", vec![vec![22, 6, 12]], None),
            "xfn_nhrgn3_b@4: R4 violation: read of unsaved/uninitialized heap reg r12"
        ]
    ]
}

/// Caller passing the thread-context base in rcx to callee `cb`, whose frame (`ngc` declared GC slots, push-i `hdr`,
/// `sub rsp, 40`) parks rcx in `[rbp + off]` and then runs `insts` and `tail` (nil: return nil).
// local
fn xav_pol_tsv_tc_pair(nm: String, ngc: i64, hdr: i64, off: i64, insts: Vec<Val>, tail_2: Vec<Val>) -> Vec<Val> {
    xav_pol_tsv_tc_pro(nm, ngc, vec![vec![20, hdr], vec![12, 4, 40]], off, insts, tail_2)
}

/// xav-pol-tsv-tc-pair with the callee prologue after `push rbp; mov rbp, rsp` given as `pro`.
// local
fn xav_pol_tsv_tc_pro(nm: String, ngc: i64, pro: Vec<Val>, off: i64, insts: Vec<Val>, tail_2: Vec<Val>) -> Vec<Val> {
    let ca = concat(nm, "a");
    let cb = concat(nm, "b");
    xav_pol_fns_dump(vec![
        vec![
            ca,
            0,
            80,
            true,
            vec![
                vec![0, ca],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 8],
                vec![70, 1, 0],
                vec![4, 7, 7],
                vec![4, 6, 7],
                vec![4, 2, 7],
                vec![9, cb],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]
        ],
        vec![
            cb,
            ngc,
            80,
            true,
            append(
                append(vec![vec![0, cb], vec![18, 5], vec![1, 5, 4]], pro),
                cons(
                    vec![3, 5, off, 1],
                    append(
                        insts,
                        if tail_2.is_none() {
                            vec![vec![4, 0, 7], vec![1, 4, 5], vec![19, 5], vec![21]]
                        } else {
                            tail_2
                        }
                    )
                )
            )
        ]
    ])
}

/// Caller passing its frame pointer in r10 to callee `cb`, which parks r10 in [rbp-16], reloads it and tail-calls
/// itself through rt_tail_guard (guard code 1) with the reloaded r10 as the closure environment.
// local
fn xav_pol_tsv_tg_pair(nm: String) -> Vec<Val> {
    let ca = concat(nm, "a");
    let cb = concat(nm, "b");
    xav_pol_fns_dump(vec![
        vec![
            ca,
            0,
            80,
            true,
            vec![
                vec![0, ca],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 8],
                vec![1, 10, 4],
                vec![4, 7, 7],
                vec![4, 6, 7],
                vec![4, 2, 7],
                vec![9, cb],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]
        ],
        vec![
            cb,
            0,
            80,
            true,
            vec![
                vec![0, cb],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 8],
                vec![3, 5, -16, 10],
                vec![4, 10, 7],
                vec![2, 10, 5, -16],
                vec![15, 11, cb],
                vec![4, 0, 1],
                vec![1, 4, 5],
                vec![19, 5],
                vec![7, "rt_tail_guard"]
            ]
        ]
    ])
}

/// Positive temporary-save bounds: a park in the first frame word below the GC slots a collection scans, across that
/// collection, and a multi-value return whose count store follows a rewrite of the parked register.
// local
fn xav_pol_pos_tsv_r2_cases() -> Vec<Val> {
    vec![
        vec![
            "tsv-pos-slot-below-gc-window",
            true,
            xav_pol_tsv_tc_pair("xfn_tsvq1", 1, 1, -24, vec![vec![142, 5, -16, 7], vec![4, 7, 7], vec![4, 6, 7], vec![9, "rt_b_cons"], vec![2, 1, 5, -24]], None)
        ],
        vec![
            "tsv-pos-mv-count-after-rewrite",
            true,
            xav_pol_tsv_tc_pair("xfn_tsvq2", 0, 0, -16, vec![vec![4, 1, 7], vec![2, 1, 5, -16], vec![4, 1, 7], vec![4, 2, 7], vec![150, 216, 3]], None)
        ],
        vec![
            "tsv-pos-nil-init-push-no-header",
            true,
            xav_pol_tsv_tc_pro("xfn_tsvq3", 1, vec![vec![20, 1], vec![20, 7], vec![12, 4, 24]], -24, vec![vec![4, 7, 7], vec![4, 6, 7], vec![9, "rt_b_cons"], vec![2, 1, 5, -24]], None)
        ]
    ]
}

/// Negative temporary-save regressions found by the R131 review, each passing before the fix: a park in a GC root slot
/// across a collection (reloaded, never reloaded, or covered by a later running-count store), a park with no reload, a
/// reload a multi-value `ret` or rt_unwind_return delivers to the caller, and an r10 park rt_tail_guard forwards.
// local
fn xav_pol_neg_tsv_r2_cases() -> Vec<Val> {
    let want = "thread-context pointer passed in rcx to xfn_tsvg";
    vec![
        vec![
            "tsv-neg-gc-root-slot",
            None,
            xav_pol_tsv_tc_pair("xfn_tsvg1", 1, 1, -16, vec![vec![4, 7, 7], vec![4, 6, 7], vec![9, "rt_b_cons"], vec![2, 1, 5, -16]], None),
            concat("xfn_tsvg1a@9: ", want, "1b")
        ],
        vec![
            "tsv-neg-gc-root-slot-no-reload",
            None,
            xav_pol_tsv_tc_pair("xfn_tsvg2", 1, 1, -16, vec![vec![4, 7, 7], vec![4, 6, 7], vec![9, "rt_b_cons"]], None),
            concat("xfn_tsvg2a@9: ", want, "2b")
        ],
        vec![
            "tsv-neg-running-count-window",
            None,
            xav_pol_tsv_tc_pair("xfn_tsvg3", 1, 0, -32, vec![
                vec![142, 5, -16, 7],
                vec![142, 5, -24, 7],
                vec![142, 5, -8, 3],
                vec![4, 7, 7],
                vec![4, 6, 7],
                vec![9, "rt_b_cons"],
                vec![2, 1, 5, -32]
            ], None),
            concat("xfn_tsvg3a@9: ", want, "3b")
        ],
        vec![
            "tsv-neg-no-reload",
            None,
            xav_pol_tsv_tc_pair("xfn_tsvg4", 0, 0, -16, vec![vec![4, 1, 7]], None),
            concat("xfn_tsvg4a@9: ", want, "4b")
        ],
        vec![
            "tsv-neg-mv-ret-after-reload",
            None,
            xav_pol_tsv_tc_pair("xfn_tsvg5", 0, 0, -16, vec![vec![4, 1, 7], vec![4, 2, 7], vec![150, 216, 3], vec![2, 1, 5, -16]], None),
            concat("xfn_tsvg5a@9: ", want, "5b")
        ],
        vec![
            "tsv-neg-mv-unwind-return",
            None,
            xav_pol_tsv_tc_pair("xfn_tsvg6", 0, 0, -16, vec![vec![4, 1, 7], vec![4, 2, 7], vec![150, 216, 3], vec![2, 1, 5, -16], vec![4, 7, 7]], vec![vec![1, 4, 5], vec![19, 5], vec![7, "rt_unwind_return"]]),
            concat("xfn_tsvg6a@9: ", want, "6b")
        ],
        vec![
            "tsv-neg-late-header-window",
            None,
            xav_pol_tsv_tc_pro("xfn_tsvg8", 0, vec![vec![4, 0, 0], vec![20, 3], vec![12, 4, 40]], -32, vec![
                vec![142, 5, -16, 7],
                vec![142, 5, -24, 7],
                vec![4, 7, 7],
                vec![4, 6, 7],
                vec![9, "rt_b_cons"],
                vec![2, 1, 5, -32]
            ], None),
            concat("xfn_tsvg8a@9: ", want, "8b")
        ],
        vec![
            "tsv-neg-tail-guard-r10",
            None,
            xav_pol_tsv_tg_pair("xfn_tsvg7"),
            "xfn_tsvg7a@9: function xfn_tsvg7b reads r10 as its closure environment but is entered with an r10 that is not a guarded closure"
        ]
    ]
}

/// Caller passing the thread-context base in `reg` to callee `cb`, whose `push 0; sub rsp, 40` frame parks `reg` in
/// [rbp-16] and then runs `insts` and `tail` (nil: return nil).
// local
fn xav_pol_tsv_tcr_pair(nm: String, reg: i64, insts: Vec<Val>, tail_2: Vec<Val>) -> Vec<Val> {
    let ca = concat(nm, "a");
    let cb = concat(nm, "b");
    xav_pol_fns_dump(vec![
        vec![
            ca,
            0,
            80,
            true,
            vec![
                vec![0, ca],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 8],
                vec![70, reg, 0],
                vec![4, 7, 7],
                vec![4, 6, 7],
                vec![4, 2, 7],
                vec![9, cb],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]
        ],
        vec![
            cb,
            0,
            80,
            true,
            append(
                vec![vec![0, cb], vec![18, 5], vec![1, 5, 4], vec![20, 0], vec![12, 4, 40], vec![3, 5, -16, reg]],
                append(
                    insts,
                    if tail_2.is_none() {
                        vec![vec![4, 0, 7], vec![1, 4, 5], vec![19, 5], vec![21]]
                    } else {
                        tail_2
                    }
                )
            )
        ]
    ])
}

/// The R174 end-to-end launder: caller `a` calls 2-value callee `c` (count 2, marker = a's rsp), passes the TC base in
/// rcx to `b`, which parks rcx, raises the count to 3 through `[tcb+216]` and reloads rcx, then reads rcx through the
/// standard multi-value clamp (`cmp r11, 2; cmovle rcx, r9`) and returns it as a value.
// local
fn xav_pol_tsv_launder(nm: String) -> Vec<Val> {
    let ca = concat(nm, "a");
    let cb = concat(nm, "b");
    let cc = concat(nm, "c");
    xav_pol_fns_dump(vec![
        vec![
            ca,
            0,
            80,
            true,
            vec![
                vec![0, ca],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 8],
                vec![9, cc],
                vec![70, 1, 0],
                vec![4, 7, 7],
                vec![4, 6, 7],
                vec![4, 2, 7],
                vec![9, cb],
                vec![4, 0, 7],
                vec![70, 10, 224],
                vec![22, 10, 4],
                vec![5, "ne", 9600],
                vec![70, 11, 216],
                vec![4, 9, 7],
                vec![10, 11, 2],
                vec![76, "le", 1, 9],
                vec![1, 0, 1],
                vec![0, 9600],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]
        ],
        vec![
            cc,
            0,
            80,
            true,
            vec![
                vec![0, cc],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 8],
                vec![4, 0, 7],
                vec![4, 2, 7],
                vec![4, 11, 2],
                vec![71, 216, 11],
                vec![14, 11, 5, 16],
                vec![71, 224, 11],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]
        ],
        vec![
            cb,
            0,
            80,
            true,
            vec![
                vec![0, cb],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 40],
                vec![3, 5, -16, 1],
                vec![70, 9, 0],
                vec![142, 9, 216, 3],
                vec![2, 1, 5, -16],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]
        ]
    ])
}

/// Negative temporary-save regressions found by the R174 review, each passing before the fix: a multi-value count or
/// marker store through the TC base gs:[0] (immediate, register, XMM, offset-folded base or a base copy; before or after
/// the reload; rcx or r8) or at an unaligned direct gs:[220], the end-to-end launder through a stale multi-value
/// marker, and a reload that reads the caller's frame after the epilogue (directly or through a local jump) or on a path
/// that skips the frame setup.
// local
fn xav_pol_neg_tsv_r3_cases() -> Vec<Val> {
    let want = "thread-context pointer passed in rcx to xfn_tsvh";
    vec![
        vec![
            "tsv-neg-tcb-count-before-reload",
            None,
            xav_pol_tsv_tcr_pair("xfn_tsvh1", 1, vec![vec![70, 9, 0], vec![142, 9, 216, 3], vec![2, 1, 5, -16]], None),
            concat(want, "1b")
        ],
        vec![
            "tsv-neg-tcb-count-after-reload",
            None,
            xav_pol_tsv_tcr_pair("xfn_tsvh2", 1, vec![vec![2, 1, 5, -16], vec![70, 9, 0], vec![142, 9, 216, 3]], None),
            concat(want, "2b")
        ],
        vec![
            "tsv-neg-tcb-count-before-rt-tail",
            None,
            xav_pol_tsv_tcr_pair("xfn_tsvh12", 1, vec![vec![2, 1, 5, -16], vec![70, 9, 0], vec![142, 9, 216, 3], vec![4, 7, 7], vec![4, 6, 7]], vec![vec![1, 4, 5], vec![19, 5], vec![7, "rt_b_cons"]]),
            concat(want, "12b")
        ],
        vec![
            "tsv-neg-tcb-count-reg-store",
            None,
            xav_pol_tsv_tcr_pair("xfn_tsvh3", 1, vec![vec![70, 9, 0], vec![4, 11, 3], vec![3, 9, 216, 11], vec![2, 1, 5, -16]], None),
            concat(want, "3b")
        ],
        vec![
            "tsv-neg-tcb-count-xmm-store",
            None,
            xav_pol_tsv_tcr_pair("xfn_tsvh4", 1, vec![vec![70, 9, 0], vec![96, 9, 216, 0], vec![2, 1, 5, -16]], None),
            concat(want, "4b")
        ],
        vec![
            "tsv-neg-tcb-offset-folded-store",
            None,
            xav_pol_tsv_tcr_pair("xfn_tsvh5", 1, vec![vec![70, 9, 0], vec![11, 9, 216], vec![142, 9, 0, 3], vec![2, 1, 5, -16]], None),
            concat(want, "5b")
        ],
        vec![
            "tsv-neg-tcb-r8-marker-via-copy",
            None,
            xav_pol_tsv_tcr_pair("xfn_tsvh6", 8, vec![vec![2, 8, 5, -16], vec![70, 9, 0], vec![1, 10, 9], vec![142, 10, 224, 0]], None),
            "xfn_tsvh6a@9: thread-context pointer passed in r8 to xfn_tsvh6b"
        ],
        vec![
            "tsv-neg-tcb-launder-e2e",
            None,
            xav_pol_tsv_launder("xfn_tsvh7"),
            "xfn_tsvh7a@10: thread-context pointer passed in rcx to xfn_tsvh7b"
        ],
        vec![
            "tsv-neg-gs-unaligned-count",
            None,
            xav_pol_tsv_tcr_pair("xfn_tsvh8", 1, vec![vec![2, 1, 5, -16], vec![4, 11, 1], vec![71, 220, 11]], None),
            concat(want, "8b")
        ],
        vec![
            "tsv-neg-post-epilogue-reload",
            None,
            xav_pol_tsv_tcr_pair("xfn_tsvh9", 1, vec![vec![4, 1, 7]], vec![vec![1, 4, 5], vec![19, 5], vec![2, 1, 5, -16], vec![4, 0, 7], vec![21]]),
            concat(want, "9b")
        ],
        vec![
            "tsv-neg-epilogue-local-jump",
            None,
            xav_pol_tsv_tcr_pair("xfn_tsvh10", 1, vec![vec![4, 1, 7]], vec![
                vec![1, 4, 5],
                vec![19, 5],
                vec![7, 9601],
                vec![0, 9601],
                vec![2, 1, 5, -16],
                vec![4, 0, 7],
                vec![21]
            ]),
            concat(want, "10b")
        ],
        vec![
            "tsv-neg-unframed-path-reload",
            None,
            xav_pol_fns_dump(vec![
                vec![
                    "xfn_tsvh11a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_tsvh11a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![12, 4, 8],
                        vec![70, 1, 0],
                        vec![4, 7, 7],
                        vec![4, 6, 7],
                        vec![4, 2, 7],
                        vec![9, "xfn_tsvh11b"],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ],
                vec![
                    "xfn_tsvh11b",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_tsvh11b"],
                        vec![28, 7, 7],
                        vec![5, "e", 9602],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![12, 4, 40],
                        vec![3, 5, -16, 1],
                        vec![4, 1, 7],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21],
                        vec![0, 9602],
                        vec![2, 1, 5, -16],
                        vec![4, 1, 7],
                        vec![4, 0, 7],
                        vec![21]
                    ]
                ]
            ]),
            concat(want, "11b")
        ]
    ]
}

/// Positive R174 temporary-save bounds: a function that loads the TC base keeps the exemption when the parked register
/// is rewritten before every exit, and an epilogue may end in a runtime tail transfer that ignores the register.
// local
fn xav_pol_pos_tsv_r3_cases() -> Vec<Val> {
    vec![
        vec![
            "tsv-pos-tcb-load-reg-rewritten",
            true,
            xav_pol_tsv_tcr_pair("xfn_tsvq4", 1, vec![vec![70, 9, 0], vec![2, 1, 5, -16], vec![4, 1, 7]], None)
        ],
        vec![
            "tsv-pos-epilogue-rt-tail",
            true,
            xav_pol_tsv_tcr_pair("xfn_tsvq5", 1, vec![vec![2, 1, 5, -16], vec![4, 7, 7], vec![4, 6, 7]], vec![vec![1, 4, 5], vec![19, 5], vec![7, "rt_b_cons"]])
        ]
    ]
}

/// Every positive temporary-save fixture group: the R131 shapes, the R154 bounds and the R174 bounds.
// local
fn xav_pol_pos_tsv_all() -> Vec<Val> {
    append(xav_pol_pos_tsv_cases(), append(xav_pol_pos_tsv_r2_cases(), xav_pol_pos_tsv_r3_cases()))
}

/// Every negative temporary-save fixture group: the R131 shapes, the R154 bypasses and the R174 bypasses.
// local
fn xav_pol_neg_tsv_all() -> Vec<Val> {
    append(xav_pol_neg_tsv_cases(), append(xav_pol_neg_tsv_r2_cases(), xav_pol_neg_tsv_r3_cases()))
}

/// Framed GC-capable fixture of the frame-link cases: `push rbp; mov rbp, rsp; push-i 1; push-i nil` (one counted GC slot,
/// rsp = -24, `body` from index 5), then a `rt_b_cons` safepoint and the epilogue.
// local
fn xav_pol_link_gc_dump(fname: String, body: Vec<Val>) -> Vec<Val> {
    xav_pol_dump(fname, 1, append(
        vec![vec![0, fname], vec![18, 5], vec![1, 5, 4], vec![20, 1], vec![20, 7]],
        append(
            body,
            vec![vec![4, 7, 7], vec![4, 6, 7], vec![9, "rt_b_cons"], vec![1, 4, 5], vec![19, 5], vec![21]]
        )
    ))
}

/// Frame-link taint, first half: a load that may read the saved rbp (through rbp, its rsp alias, any width, partial or
/// misaligned), a SIB frame base or index, or a caller-frame word through XMM is a frame address of unknown offset, so the
/// store through it into the caller's frame (its return address included) is refused, and its XMM load is refused outright.
// local
fn xav_pol_neg_link_cases_a() -> Vec<Val> {
    let st = "store through frame-derived address of unknown offset";
    let xm = "saved frame link escapes into an XMM register";
    vec![
        vec![
            "link-neg-saved-rbp-store-retaddr",
            true,
            xav_pol_link_gc_dump("xfn_lnk01", vec![vec![2, 9, 5, 0], vec![4, 0, 4096], vec![3, 9, 8, 0]]),
            concat("xfn_lnk01@7: ", st)
        ],
        vec![
            "link-neg-saved-rbp-store-caller-slot",
            true,
            xav_pol_link_gc_dump("xfn_lnk02", vec![vec![2, 9, 5, 0], vec![3, 9, -16, 7]]),
            concat("xfn_lnk02@6: ", st)
        ],
        vec![
            "link-neg-saved-rbp-rsp-alias",
            true,
            xav_pol_link_gc_dump("xfn_lnk03", vec![vec![12, 4, 16], vec![2, 9, 4, 32], vec![3, 9, 8, 7], vec![11, 4, 16]]),
            concat("xfn_lnk03@7: ", st)
        ],
        vec![
            "link-neg-saved-rbp-partial-halves",
            true,
            xav_pol_link_gc_dump("xfn_lnk04", vec![vec![135, 9, 5, 0], vec![135, 10, 5, 4], vec![34, 10, 32], vec![25, 10, 9], vec![3, 10, 8, 7]]),
            concat("xfn_lnk04@9: ", st)
        ],
        vec![
            "link-neg-saved-rbp-movzx8",
            true,
            xav_pol_link_gc_dump("xfn_lnk05", vec![vec![38, 9, 5, 0], vec![3, 9, 8, 7]]),
            concat("xfn_lnk05@6: ", st)
        ],
        vec![
            "link-neg-saved-rbp-movsx16",
            true,
            xav_pol_link_gc_dump("xfn_lnk06", vec![vec![143, 9, 5, 0], vec![3, 9, 8, 7]]),
            concat("xfn_lnk06@6: ", st)
        ],
        vec![
            "link-neg-saved-rbp-misaligned",
            true,
            xav_pol_link_gc_dump("xfn_lnk07", vec![vec![2, 9, 5, -4], vec![3, 9, 8, 7]]),
            concat("xfn_lnk07@6: ", st)
        ],
        vec![
            "link-neg-sib-frame-base",
            true,
            xav_pol_link_gc_dump("xfn_lnk08", vec![vec![4, 10, 0], vec![44, 9, 5, 10], vec![3, 9, 8, 7]]),
            concat("xfn_lnk08@7: ", st)
        ],
        vec![
            "link-neg-sib-frame-index",
            true,
            xav_pol_link_gc_dump("xfn_lnk09", vec![vec![14, 11, 5, 0], vec![4, 10, 0], vec![44, 9, 10, 11], vec![3, 9, 8, 7]]),
            concat("xfn_lnk09@8: ", st)
        ],
        vec![
            "link-neg-sib32-frame-base",
            true,
            xav_pol_link_gc_dump("xfn_lnk10", vec![vec![4, 10, 0], vec![42, 9, 5, 10], vec![3, 9, 8, 7]]),
            concat("xfn_lnk10@7: ", st)
        ],
        vec![
            "link-neg-xmm-saved-rbp",
            true,
            xav_pol_link_gc_dump("xfn_lnk11", vec![vec![95, 0, 5, 0], vec![80, 9, 0], vec![3, 9, 8, 7]]),
            concat("xfn_lnk11@5: ", xm)
        ],
        vec![
            "link-neg-ymm-span-saved-rbp",
            true,
            xav_pol_link_gc_dump("xfn_lnk12", vec![vec![106, 0, 5, -8]]),
            concat("xfn_lnk12@5: ", xm)
        ],
        vec![
            "link-neg-xmm16-retaddr-caller-word",
            true,
            xav_pol_link_gc_dump("xfn_lnk13", vec![vec![97, 0, 5, 8]]),
            concat("xfn_lnk13@5: ", xm)
        ],
        vec![
            "link-neg-xmm-caller-word",
            true,
            xav_pol_link_gc_dump("xfn_lnk14", vec![vec![95, 0, 5, 16]]),
            concat("xfn_lnk14@5: ", xm)
        ]
    ]
}

/// Frame-link taint, second half: caller-frame words read by an unframed function (through rsp or the caller's rbp,
/// directly or through a copy) or deep in the frame, two-hop, copy, lea and cmov chains stay frame addresses of unknown
/// offset, and the loaded link can be neither stored (xchg), returned, passed, pushed, moved into an XMM register nor used
/// by rep movs. The unframed cases tail-call rt_b_cons, so none is a no-heap-regs leaf with stack-read rules of its own.
// local
fn xav_pol_neg_link_cases_b() -> Vec<Val> {
    let st = "store through frame-derived address of unknown offset";
    vec![
        vec![
            "link-neg-unframed-caller-word",
            true,
            xav_pol_dump("xfn_lnk15", 0, vec![
                vec![0, "xfn_lnk15"],
                vec![2, 9, 4, 8],
                vec![3, 9, 8, 7],
                vec![4, 7, 7],
                vec![4, 6, 7],
                vec![7, "rt_b_cons"]
            ]),
            concat("xfn_lnk15@2: ", st)
        ],
        vec![
            "link-neg-unframed-caller-rbp",
            true,
            xav_pol_dump("xfn_lnk16", 0, vec![
                vec![0, "xfn_lnk16"],
                vec![2, 9, 5, 0],
                vec![3, 9, 8, 7],
                vec![4, 7, 7],
                vec![4, 6, 7],
                vec![7, "rt_b_cons"]
            ]),
            concat("xfn_lnk16@2: ", st)
        ],
        vec![
            "link-neg-unframed-rbp-copy",
            true,
            xav_pol_dump("xfn_lnk17", 0, vec![
                vec![0, "xfn_lnk17"],
                vec![1, 9, 5],
                vec![2, 10, 9, 16],
                vec![3, 10, 0, 7],
                vec![4, 7, 7],
                vec![4, 6, 7],
                vec![7, "rt_b_cons"]
            ]),
            concat("xfn_lnk17@3: ", st)
        ],
        vec![
            "link-neg-caller-frame-deep",
            true,
            xav_pol_link_gc_dump("xfn_lnk18", vec![vec![2, 9, 5, 64], vec![3, 9, 0, 7]]),
            concat("xfn_lnk18@6: ", st)
        ],
        vec![
            "link-neg-two-hop",
            true,
            xav_pol_link_gc_dump("xfn_lnk19", vec![vec![2, 9, 5, 0], vec![2, 10, 9, 0], vec![3, 10, 8, 7]]),
            concat("xfn_lnk19@7: ", st)
        ],
        vec![
            "link-neg-copy-add",
            true,
            xav_pol_link_gc_dump("xfn_lnk20", vec![vec![2, 9, 5, 0], vec![1, 10, 9], vec![11, 10, 8], vec![3, 10, 0, 7]]),
            concat("xfn_lnk20@8: ", st)
        ],
        vec![
            "link-neg-lea-copy",
            true,
            xav_pol_link_gc_dump("xfn_lnk21", vec![vec![14, 11, 5, 8], vec![2, 9, 11, -8], vec![3, 9, 8, 7]]),
            concat("xfn_lnk21@7: ", st)
        ],
        vec![
            "link-neg-cmov-join",
            true,
            xav_pol_link_gc_dump("xfn_lnk22", vec![vec![2, 9, 5, 0], vec![4, 10, 0], vec![76, "e", 10, 9], vec![3, 10, 8, 7]]),
            concat("xfn_lnk22@8: ", st)
        ],
        vec![
            "link-neg-xchg-escape",
            true,
            xav_pol_link_gc_dump("xfn_lnk23", vec![vec![2, 9, 5, 0], vec![2, 10, 7, 0], vec![73, 7, 0, 9]]),
            "xfn_lnk23@7: frame-derived address escapes through a memory store"
        ],
        vec![
            "link-neg-return-saved-rbp",
            true,
            xav_pol_dump("xfn_lnk24", 1, vec![
                vec![0, "xfn_lnk24"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1],
                vec![20, 7],
                vec![4, 7, 7],
                vec![4, 6, 7],
                vec![9, "rt_b_cons"],
                vec![2, 0, 5, 0],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "xfn_lnk24@11: frame pointer passed in rax to <return>"
        ],
        vec![
            "link-neg-arg-saved-rbp",
            true,
            xav_pol_link_gc_dump("xfn_lnk25", vec![vec![2, 7, 5, 0], vec![4, 6, 7], vec![9, "rt_b_cons"]]),
            "xfn_lnk25@7: frame pointer passed in rdi to rt_b_cons"
        ],
        vec![
            "link-neg-push-saved-rbp",
            true,
            xav_pol_link_gc_dump("xfn_lnk26", vec![vec![2, 9, 5, 0], vec![18, 9], vec![19, 9]]),
            "xfn_lnk26@6: frame-derived address escapes through push"
        ],
        vec![
            "link-neg-movq-saved-rbp",
            true,
            xav_pol_link_gc_dump("xfn_lnk27", vec![vec![2, 9, 5, 0], vec![79, 0, 9]]),
            "xfn_lnk27@6: frame-derived address escapes into an XMM register"
        ],
        vec![
            "link-neg-rep-movs-saved-rbp",
            true,
            xav_pol_link_gc_dump("xfn_lnk28", vec![vec![2, 6, 5, 0], vec![1, 7, 12], vec![4, 1, 1], vec![54]]),
            "xfn_lnk28@8: rep movs through a frame-derived rsi/rdi"
        ]
    ]
}

/// R2-03 fixture of the frame-link companions (the rbx-saving frame of the R2-03 negatives: push-i 2, push rbx, push-i nil,
/// sub rsp 64; `body` from index 7), then a `rt_b_cons` safepoint (followed by the label 9 for the register-root cases,
/// `reg-p`) and the epilogue reloading rbx.
// local
fn xav_pol_link_r2_dump(fname: String, reg_p: bool, body: Vec<Val>) -> Vec<Val> {
    xav_pol_dump(fname, 2, append(
        vec![
            vec![0, fname],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64]
        ],
        append(
            body,
            append(
                if al_truthy(&(reg_p)) {
                    vec![vec![9, "rt_b_cons"], vec![0, 9]]
                } else {
                    vec![vec![9, "rt_b_cons"]]
                },
                vec![vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]]
            )
        )
    ))
}

/// R2-03 twins of the 20 address-provenance negatives that the frame-link taint now refuses before their R1 check (the
/// saved rbp, a caller word, a SIB frame load and any load through a frame address of unknown offset are frame links):
/// each repeats its laundering route from a raw frame word that is no link (the return address, own frame bytes or the
/// push-i header), so the R1 slot and register-root rules stay covered.
// local
fn xav_pol_neg_link_adr_cases() -> Vec<Val> {
    let sl = "R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons";
    let rg = "R1 violation: raw unboxed value in callee-saved GC root reg at call rt_b_cons";
    vec![
        vec![
            "link-adr-hdr-mask-frame-bytes",
            true,
            xav_pol_link_r2_dump("xfn_lnac28", None, vec![vec![2, 0, 5, -17], vec![35, 0, 8], vec![12, 0, 8], vec![3, 5, -24, 0]]),
            concat("xfn_lnac28@11: ", sl)
        ],
        vec![
            "link-adr-untag-frame-bytes",
            true,
            xav_pol_link_r2_dump("xfn_lnac55", None, vec![vec![14, 11, 5, -17], vec![2, 0, 11, 0], vec![35, 0, 8], vec![12, 0, 8], vec![3, 5, -24, 0]]),
            concat("xfn_lnac55@12: ", sl)
        ],
        vec![
            "link-adr-untag-frame-copy",
            true,
            xav_pol_link_r2_dump("xfn_lnac58", None, vec![
                vec![1, 11, 5],
                vec![14, 11, 11, -17],
                vec![2, 0, 11, 0],
                vec![35, 0, 8],
                vec![12, 0, 8],
                vec![3, 5, -24, 0]
            ]),
            concat("xfn_lnac58@13: ", sl)
        ],
        vec![
            "link-adr-retaddr-header-launder",
            true,
            xav_pol_link_r2_dump("xfn_lnac76", None, vec![
                vec![2, 11, 5, 8],
                vec![14, 11, 11, -1],
                vec![2, 0, 11, 0],
                vec![35, 0, 8],
                vec![12, 0, 8],
                vec![3, 5, -24, 0]
            ]),
            concat("xfn_lnac76@13: ", sl)
        ],
        vec![
            "link-adr-chain-retaddr",
            true,
            xav_pol_link_r2_dump("xfn_lnac105", None, vec![vec![1, 0, 5], vec![1, 1, 0], vec![2, 0, 1, 8], vec![3, 5, -24, 0]]),
            concat("xfn_lnac105@11: ", sl)
        ],
        vec![
            "link-adr-sib-frame-retaddr-reg",
            true,
            xav_pol_link_r2_dump("xfn_lnac81", true, vec![vec![4, 1, 1], vec![44, 0, 5, 1], vec![1, 3, 0]]),
            concat("xfn_lnac81@10: ", rg)
        ],
        vec![
            "link-adr-cmov-copy-reg",
            true,
            xav_pol_link_r2_dump("xfn_lnac106", true, vec![vec![13, 7, 7], vec![76, "e", 0, 5], vec![2, 0, 0, 8], vec![1, 3, 0]]),
            concat("xfn_lnac106@11: ", rg)
        ],
        vec![
            "link-adr-add-rr-reg",
            true,
            xav_pol_link_r2_dump("xfn_lnac107", true, vec![vec![1, 0, 5], vec![23, 0, 7], vec![2, 0, 0, 0], vec![1, 3, 0]]),
            concat("xfn_lnac107@11: ", rg)
        ],
        vec![
            "link-adr-and-raw-reg",
            true,
            xav_pol_link_r2_dump("xfn_lnac108", true, vec![vec![1, 0, 5], vec![31, 0, -8], vec![2, 0, 0, 0], vec![1, 3, 0]]),
            concat("xfn_lnac108@11: ", rg)
        ],
        vec![
            "link-adr-lea-sib-reg",
            true,
            xav_pol_link_r2_dump("xfn_lnac109", true, vec![vec![148, 0, 5, 7, 3, 0], vec![2, 0, 0, 0], vec![1, 3, 0]]),
            concat("xfn_lnac109@10: ", rg)
        ],
        vec![
            "link-adr-sib-fp-idx-reg",
            true,
            xav_pol_link_r2_dump("xfn_lnac440", true, vec![vec![4, 1, 0], vec![1, 2, 5], vec![44, 0, 1, 2], vec![1, 3, 0]]),
            concat("xfn_lnac440@11: ", rg)
        ],
        vec![
            "link-adr-unframed-retaddr-launder",
            true,
            xav_pol_dump("xfn_lnac126", 2, vec![
                vec![0, "xfn_lnac126"],
                vec![18, 5],
                vec![2, 10, 4, 8],
                vec![1, 5, 4],
                vec![20, 2],
                vec![18, 3],
                vec![20, 7],
                vec![12, 4, 64],
                vec![3, 5, -24, 10],
                vec![9, "rt_b_cons"],
                vec![2, 3, 5, -16],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            concat("xfn_lnac126@9: ", sl)
        ],
        vec![
            "link-adr-unframed-caller-word-reg",
            true,
            xav_pol_dump("xfn_lnac135", 2, vec![
                vec![0, "xfn_lnac135"],
                vec![2, 10, 4, 8],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 2],
                vec![18, 3],
                vec![20, 7],
                vec![12, 4, 64],
                vec![1, 3, 10],
                vec![9, "rt_b_cons"],
                vec![0, 9],
                vec![2, 3, 5, -16],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            concat("xfn_lnac135@9: ", rg)
        ],
        vec![
            "link-adr-xmm95-retaddr-andrr",
            true,
            xav_pol_link_r2_dump("xfn_lnac698", true, vec![vec![95, 0, 5, 8], vec![80, 0, 0], vec![4, 2, -8], vec![26, 0, 2], vec![1, 3, 0]]),
            concat("xfn_lnac698@12: ", rg)
        ],
        vec![
            "link-adr-xmm97-header-andrr",
            true,
            xav_pol_link_r2_dump("xfn_lnac709", true, vec![vec![97, 0, 5, -16], vec![80, 0, 0], vec![4, 2, -8], vec![26, 0, 2], vec![1, 3, 0]]),
            concat("xfn_lnac709@12: ", rg)
        ],
        vec![
            "link-adr-xmm114-retaddr-shl3",
            true,
            xav_pol_link_r2_dump("xfn_lnac710", true, vec![vec![114, 0, 5, 8], vec![80, 0, 0], vec![34, 0, 3], vec![1, 3, 0]]),
            concat("xfn_lnac710@11: ", rg)
        ],
        vec![
            "link-adr-cvt92-93-retaddr-andri",
            true,
            xav_pol_link_r2_dump("xfn_lnac715", true, vec![vec![2, 0, 5, 8], vec![92, 1, 0], vec![93, 0, 1], vec![31, 0, -8], vec![1, 3, 0]]),
            concat("xfn_lnac715@12: ", rg)
        ],
        vec![
            "link-adr-ymm127-header-span-hi",
            true,
            xav_pol_link_r2_dump("xfn_lnac721", true, vec![
                vec![127, 0, 5, -32],
                vec![112, 1, 0, 1],
                vec![80, 2, 1],
                vec![35, 2, 3],
                vec![34, 2, 3],
                vec![1, 3, 2]
            ]),
            concat("xfn_lnac721@13: ", rg)
        ],
        vec![
            "link-adr-ymm106-header-lane3",
            true,
            xav_pol_link_r2_dump("xfn_lnac722", true, vec![
                vec![106, 0, 5, -32],
                vec![112, 1, 0, 1],
                vec![153, 1, 1],
                vec![80, 2, 1],
                vec![35, 2, 3],
                vec![34, 2, 3],
                vec![1, 3, 2]
            ]),
            concat("xfn_lnac722@14: ", rg)
        ]
    ]
}

/// Positive twins of the frame-link negatives: the own return address word and push-i header, own slots (GPR and XMM),
/// heap loads (plain and SIB) and a saved rbp only compared with rbp (no store, pass, return or escape) still verify.
// local
fn xav_pol_pos_link_cases() -> Vec<Val> {
    vec![
        vec![
            "link-pos-own-retaddr-load",
            true,
            xav_pol_link_gc_dump("xfn_lnkp1", vec![vec![2, 9, 5, 8], vec![10, 9, 0]])
        ],
        vec![
            "link-pos-own-slot-reload",
            true,
            xav_pol_link_gc_dump("xfn_lnkp2", vec![vec![3, 5, -16, 7], vec![2, 9, 5, -16], vec![1, 7, 9]])
        ],
        vec![
            "link-pos-heap-load-store",
            true,
            xav_pol_link_gc_dump("xfn_lnkp3", vec![vec![2, 9, 7, 0], vec![3, 9, 8, 7]])
        ],
        vec![
            "link-pos-saved-rbp-compare-only",
            true,
            xav_pol_link_gc_dump("xfn_lnkp4", vec![vec![2, 9, 5, 0], vec![22, 9, 5], vec![4, 9, 0]])
        ],
        vec![
            "link-pos-header-word-load",
            true,
            xav_pol_link_gc_dump("xfn_lnkp5", vec![vec![2, 9, 5, -8], vec![10, 9, 0]])
        ],
        vec![
            "link-pos-unframed-retaddr-load",
            true,
            xav_pol_dump("xfn_lnkp6", 0, vec![vec![0, "xfn_lnkp6"], vec![2, 9, 4, 0], vec![10, 9, 0], vec![4, 0, 7], vec![21]])
        ],
        vec![
            "link-pos-sib-heap-load",
            true,
            xav_pol_link_gc_dump("xfn_lnkp7", vec![vec![4, 10, 2], vec![44, 9, 7, 10], vec![1, 7, 9]])
        ],
        vec![
            "link-pos-xmm-own-slot",
            true,
            xav_pol_link_gc_dump("xfn_lnkp8", vec![vec![3, 5, -16, 7], vec![95, 0, 5, -16]])
        ]
    ]
}

/// Positive cases for raw-pointer vector software helpers (`rt_fma_soft_v2f64`, `rt_fma_soft_v4f32`, `rt_f16_narrow_v`,
/// `rt_f16_widen_v`) and exact boxed FMA/FP16 arities (`rt_b_f32_to_f16_bits`, `rt_b_f16_bits_to_f32`).
// local
fn xav_pol_pos_vscr_cases() -> Vec<Val> {
    vec![
        vec![
            "vscr-pos-fma-v2f64",
            true,
            xav_pol_dump("xfn_vscrp1", 0, vec![
                vec![0, "xfn_vscrp1"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 64],
                vec![14, 7, 5, -64],
                vec![98, 7, 0, 0],
                vec![98, 7, 16, 0],
                vec![98, 7, 32, 0],
                vec![9, "rt_fma_soft_v2f64"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ],
        vec![
            "vscr-pos-fma-v4f32",
            true,
            xav_pol_dump("xfn_vscrp2", 0, vec![
                vec![0, "xfn_vscrp2"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 64],
                vec![14, 7, 5, -64],
                vec![98, 7, 0, 0],
                vec![98, 7, 16, 0],
                vec![98, 7, 32, 0],
                vec![9, "rt_fma_soft_v4f32"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ],
        vec![
            "vscr-pos-f16-narrow",
            true,
            xav_pol_dump("xfn_vscrp3", 0, vec![
                vec![0, "xfn_vscrp3"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 48],
                vec![14, 7, 5, -48],
                vec![98, 7, 0, 0],
                vec![98, 7, 16, 0],
                vec![9, "rt_f16_narrow_v"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ],
        vec![
            "vscr-pos-f16-widen-01",
            true,
            xav_pol_dump("xfn_vscrp4", 0, vec![
                vec![0, "xfn_vscrp4"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 32],
                vec![14, 7, 5, -32],
                vec![98, 7, 0, 0],
                vec![163, 6, 6],
                vec![9, "rt_f16_widen_v"],
                vec![14, 7, 5, -32],
                vec![98, 7, 0, 0],
                vec![4, 8, 1],
                vec![1, 6, 8],
                vec![9, "rt_f16_widen_v"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ],
        vec![
            "vscr-pos-rsp-base-fma",
            true,
            xav_pol_dump("xfn_vscrp5", 0, vec![
                vec![0, "xfn_vscrp5"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 48],
                vec![14, 7, 4, 0],
                vec![98, 7, 0, 0],
                vec![98, 7, 16, 0],
                vec![98, 7, 32, 0],
                vec![9, "rt_fma_soft_v2f64"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ],
        vec![
            "vscr-pos-f32-to-f16-dead-rsi",
            true,
            xav_pol_dump("xfn_vscrp6", 0, vec![
                vec![0, "xfn_vscrp6"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 7, 7],
                vec![14, 6, 5, -16],
                vec![9, "rt_b_f32_to_f16_bits"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ])
        ]
    ]
}

/// Negative cases for raw-pointer vector helpers (forged ptr, retaddr/GC/soffs/rsp overlap, uninit/fx output, OOB/TC
/// half selector, unframed CFI taint), returning pseudo-trap `rt_err_i64_msg`, and 3-arg `rt_b_f64_fma`/`rt_b_f32_fma`.
// local
fn xav_pol_neg_vscr_cases() -> Vec<Val> {
    vec![
        vec![
            "vscr-neg-fma-forged-int",
            true,
            xav_pol_dump("xfn_vscrn1", 0, vec![
                vec![0, "xfn_vscrn1"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 7, 4096],
                vec![9, "rt_fma_soft_v2f64"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "is not a known-offset frame pointer for rt_fma_soft_v2f64"
        ],
        vec![
            "vscr-neg-fma-retaddr",
            true,
            xav_pol_dump("xfn_vscrn2", 0, vec![
                vec![0, "xfn_vscrn2"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![14, 7, 5, 8],
                vec![9, "rt_fma_soft_v4f32"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "overlaps protected frame header for rt_fma_soft_v4f32"
        ],
        vec![
            "vscr-neg-f16n-tc",
            true,
            xav_pol_dump("xfn_vscrn3", 0, vec![
                vec![0, "xfn_vscrn3"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![70, 7, 0],
                vec![9, "rt_f16_narrow_v"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "thread-context pointer passed in rdi to rt_f16_narrow_v"
        ],
        vec![
            "vscr-neg-f16w-half-oob",
            true,
            xav_pol_dump("xfn_vscrn4", 0, vec![
                vec![0, "xfn_vscrn4"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 32],
                vec![14, 7, 5, -32],
                vec![98, 7, 0, 0],
                vec![4, 6, 2],
                vec![9, "rt_f16_widen_v"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "rt_f16_widen_v half selector in rsi is not proven in {0, 1}"
        ],
        vec![
            "vscr-neg-f16w-half-neg",
            true,
            xav_pol_dump("xfn_vscrn5", 0, vec![
                vec![0, "xfn_vscrn5"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 32],
                vec![14, 7, 5, -32],
                vec![98, 7, 0, 0],
                vec![4, 6, -1],
                vec![9, "rt_f16_widen_v"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "rt_f16_widen_v half selector in rsi is not proven in {0, 1}"
        ],
        vec![
            "vscr-neg-f16w-half-tc",
            true,
            xav_pol_dump("xfn_vscrn6", 0, vec![
                vec![0, "xfn_vscrn6"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 32],
                vec![14, 7, 5, -32],
                vec![98, 7, 0, 0],
                vec![70, 6, 0],
                vec![9, "rt_f16_widen_v"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "rt_f16_widen_v half selector in rsi is not proven in {0, 1}"
        ],
        vec![
            "vscr-neg-fma-below-rsp",
            true,
            xav_pol_dump("xfn_vscrn7", 0, vec![
                vec![0, "xfn_vscrn7"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 32],
                vec![14, 7, 5, -64],
                vec![9, "rt_fma_soft_v2f64"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "below allocated stack rsp for rt_fma_soft_v2f64"
        ],
        vec![
            "vscr-neg-fma-gc-overlap",
            true,
            xav_pol_dump("xfn_vscrn8", 1, vec![
                vec![0, "xfn_vscrn8"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1],
                vec![20, 7],
                vec![12, 4, 48],
                vec![14, 7, 5, -56],
                vec![98, 7, 0, 0],
                vec![9, "rt_fma_soft_v2f64"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "overlaps GC-root slots for rt_fma_soft_v2f64"
        ],
        vec![
            "vscr-neg-fma-soffs-overlap",
            true,
            xav_pol_dump("xfn_vscrn9", 0, vec![
                vec![0, "xfn_vscrn9"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 56],
                vec![3, 5, -16, 3],
                vec![14, 7, 5, -56],
                vec![98, 7, 0, 0],
                vec![9, "rt_fma_soft_v2f64"],
                vec![2, 3, 5, -16],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "overlaps saved callee-saved register slot for rt_fma_soft_v2f64"
        ],
        vec![
            "vscr-neg-fma-uninit-out",
            true,
            xav_pol_dump("xfn_vscrn10", 0, vec![
                vec![0, "xfn_vscrn10"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 64],
                vec![14, 7, 5, -64],
                vec![9, "rt_fma_soft_v2f64"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "is not pre-initialized raw scratch for rt_fma_soft_v2f64"
        ],
        vec![
            "vscr-neg-fma-fx-out",
            true,
            xav_pol_dump("xfn_vscrn11", 0, vec![
                vec![0, "xfn_vscrn11"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 64],
                vec![142, 5, -64, 8],
                vec![142, 5, -56, 8],
                vec![14, 7, 5, -64],
                vec![9, "rt_fma_soft_v2f64"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "is not pre-initialized raw scratch for rt_fma_soft_v2f64"
        ],
        vec![
            "vscr-neg-fma-cfi-reload",
            true,
            xav_pol_dump("xfn_vscrn12", 0, vec![
                vec![0, "xfn_vscrn12"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 64],
                vec![14, 7, 5, -64],
                vec![98, 7, 0, 0],
                vec![98, 7, 16, 0],
                vec![98, 7, 32, 0],
                vec![9, "rt_fma_soft_v2f64"],
                vec![2, 10, 5, -64],
                vec![14, 11, 10, -4],
                vec![13, 11, 7],
                vec![5, "ne", "rt_err_notfn"],
                vec![2, 11, 10, 4],
                vec![59, 11],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "unverified call-r target r11"
        ],
        vec![
            "vscr-neg-err-i64-msg",
            true,
            xav_pol_dump("xfn_vscrn13", 0, vec![
                vec![0, "xfn_vscrn13"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 7, 0],
                vec![9, "rt_err_i64_msg"],
                vec![70, 11, 0],
                vec![4, 0, 999999999],
                vec![3, 11, 328, 0],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "non-user-callable runtime routine: rt_err_i64_msg"
        ],
        vec![
            "vscr-neg-f64-fma-rdx-tc",
            true,
            xav_pol_dump("xfn_vscrn14", 0, vec![
                vec![0, "xfn_vscrn14"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 7, 7],
                vec![4, 6, 7],
                vec![70, 2, 0],
                vec![9, "rt_b_f64_fma"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "thread-context pointer passed in rdx to rt_b_f64_fma"
        ],
        vec![
            "vscr-neg-f32-fma-rdx-fp",
            true,
            xav_pol_dump("xfn_vscrn15", 0, vec![
                vec![0, "xfn_vscrn15"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 7, 7],
                vec![4, 6, 7],
                vec![14, 2, 5, -16],
                vec![9, "rt_b_f32_fma"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "frame pointer passed in rdx to rt_b_f32_fma"
        ]
    ]
}

/// Negative soundness regressions for raw-return GC-root forgery, Tier A pal/lib wildcards, strict-unpriv
/// capability bypasses (`secret_slot_random`, `make_pid`, `rt_clo_pal_*`), and raw pointers into `rt_b_map_*_raw`.
// local
fn xav_pol_neg_r360_cases() -> Vec<Val> {
    vec![
        vec![
            "r360-neg-i64-bit-raw-gc-forge",
            None,
            xav_pol_dump("xfn_r360n1", 1, vec![
                vec![0, "xfn_r360n1"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1],
                vec![20, 7],
                vec![4, 7, 16],
                vec![9, "rt_b_i64_bit_raw"],
                vec![3, 5, -16, 0],
                vec![4, 7, 7],
                vec![9, "rt_b_str"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        vec![
            "r360-neg-cmp-gc-forge",
            None,
            xav_pol_dump("xfn_r360n2", 1, vec![
                vec![0, "xfn_r360n2"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1],
                vec![20, 7],
                vec![4, 7, 8],
                vec![4, 6, 16],
                vec![9, "rt_cmp"],
                vec![3, 5, -16, 0],
                vec![4, 7, 7],
                vec![9, "rt_b_str"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        vec![
            "r360-neg-f64-unbox-gc-forge",
            None,
            xav_pol_dump("xfn_r360n3", 1, vec![
                vec![0, "xfn_r360n3"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1],
                vec![20, 7],
                vec![4, 7, 8],
                vec![9, "rt_f64_unbox"],
                vec![3, 5, -16, 0],
                vec![4, 7, 7],
                vec![9, "rt_b_str"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        vec![
            "r360-neg-arena-enter-gc-forge",
            None,
            xav_pol_dump("xfn_r360n4", 1, vec![
                vec![0, "xfn_r360n4"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1],
                vec![20, 7],
                vec![9, "rt_arena_enter"],
                vec![3, 5, -16, 0],
                vec![4, 7, 7],
                vec![9, "rt_b_str"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        vec![
            "r360-neg-strict-secret-slot-random",
            true,
            xav_pol_dump("xfn_r360n5", 0, vec![
                vec![0, "xfn_r360n5"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 7, 256],
                vec![9, "rt_b_secret_slot_random"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "forbidden effectful runtime routine under --strict-unpriv: rt_b_secret_slot_random"
        ],
        vec![
            "r360-neg-strict-make-pid",
            true,
            xav_pol_dump("xfn_r360n6", 0, vec![
                vec![0, "xfn_r360n6"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 7, 8],
                vec![9, "rt_b_make_pid"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "forbidden effectful runtime routine under --strict-unpriv: rt_b_make_pid"
        ],
        vec![
            "r360-neg-strict-clo-pal-mmap",
            true,
            xav_pol_dump("xfn_r360n7", 0, vec![
                vec![0, "xfn_r360n7"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![15, 0, "rt_clo_pal_mmap"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "forbidden lea-rip of effectful builtin closure under --strict-unpriv: rt_clo_pal_mmap"
        ],
        vec![
            "r360-neg-tiera-fbip-lib",
            None,
            xav_pol_dump("xfn_r360n8", 0, vec![
                vec![0, "xfn_r360n8"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 7, 0],
                vec![9, "rt_fbip_lib_init"],
                vec![4, 0, 7],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "non-user-callable runtime routine: rt_fbip_lib_init"
        ],
        vec![
            "r360-neg-raw-map-get-raw",
            None,
            xav_pol_dump("xfn_r360n9", 0, vec![
                vec![0, "xfn_r360n9"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![4, 7, 4098],
                vec![4, 6, 7],
                vec![9, "rt_b_map_get_raw"],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            "raw/unboxed value passed in rdi to rt_b_map_get_raw"
        ],
        vec![
            "r956-neg-bt-clob-dead-je",
            None,
            xav_pol_fns_dump(vec![
                vec!["xfn_r956c", 0, 0, true, vec![vec![0, "xfn_r956c"], vec![4, 2, 99], vec![4, 0, 7], vec![21]]],
                vec![
                    "xfn_r956a",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_r956a"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![12, 4, 8],
                        vec![9, "xfn_r956c"],
                        vec![4, 7, 15],
                        vec![4, 6, 3],
                        vec![263, 7, 6],
                        vec![4, 2, 0],
                        vec![5, "e", ".Lb"],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21],
                        vec![0, ".Lb"],
                        vec![4, 0, 15],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ]
            ]),
            "condition code 'e' reads non-CF flag after bt-rr (op 263)"
        ],
        vec![
            "r956-neg-bt-clob-dead-cmove",
            None,
            xav_pol_fns_dump(vec![
                vec!["xfn_r956c2", 0, 0, true, vec![vec![0, "xfn_r956c2"], vec![4, 2, 99], vec![4, 0, 7], vec![21]]],
                vec![
                    "xfn_r956b",
                    0,
                    80,
                    true,
                    vec![
                        vec![0, "xfn_r956b"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![12, 4, 8],
                        vec![9, "xfn_r956c2"],
                        vec![4, 7, 15],
                        vec![4, 6, 3],
                        vec![263, 7, 6],
                        vec![4, 2, 0],
                        vec![76, "e", 0, 7],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                ]
            ]),
            "condition code 'e' reads non-CF flag after bt-rr (op 263)"
        ]
    ]
}

/// Execute the complete Phase V1/V2 MIR soundness policy self-test suite (rslots/ubnd units, positives, negatives and
/// the 160-seed adversarial fuzzer). Positive ACR cases use public entries; negative ACR cases use internal entries.
pub fn xav_run_v1_policy_tests(rt_a: Vec<Val>) -> Val {
    let rt_b = xav_make_rt_tables_opts(true);
    let poss = xav_pol_acr_pos(xav_pol_acr_public(), append(
        xav_pol_pos_cases(),
        append(
            xav_pol_pos_v2_cases(),
            append(
                xav_pol_pos_v3_cases(),
                append(
                    xav_pol_pos_arity_cases(),
                    append(
                        xav_pol_pos_clo_cases(),
                        append(
                            append(
                                xav_pol_pos_s1_cases(),
                                append(
                                    xav_pol_pos_s1_nhr_slot_cases(),
                                    append(
                                        xav_pol_pos_s1_nhr_dead_cases(),
                                        append(xav_pol_pos_s1_nhr_scope_cases(), xav_pol_pos_s1_nhr_fphdr_cases())
                                    )
                                )
                            ),
                            append(
                                xav_pol_pos_jtbl_copy_cases(),
                                append(
                                    xav_pol_pos_isr_cases(),
                                    append(
                                        append(xav_pol_pos_tsv_all(), xav_pol_pos_fp3_cases()),
                                        append(
                                            append(xav_pol_pos_bsx_cases(), xav_pol_pos_link_cases()),
                                            append(xav_pol_pos_vscr_cases(), xav_pol_pos_vscr_ext_cases())
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    ));
    let negs = xav_pol_acr_neg(xav_pol_acr_internal(), append(
        xav_pol_neg_jtbl_cases(),
        append(
            xav_pol_neg_call_cases(),
            append(
                xav_pol_neg_v2_jtbl_cases(),
                append(
                    xav_pol_neg_v2_policy_cases(),
                    append(
                        xav_pol_neg_v3_cases(),
                        append(
                            xav_pol_neg_arity_cases(),
                            append(
                                xav_pol_neg_clo_cases(),
                                append(
                                    xav_pol_neg_s1_frame_cases(),
                                    append(
                                        append(
                                            xav_pol_neg_s1_nhr_cases(),
                                            append(
                                                xav_pol_neg_s1_nhr_join_cases(),
                                                append(
                                                    xav_pol_neg_s1_nhr_slot_cases(),
                                                    append(
                                                        xav_pol_neg_s1_nhr_slot2_cases(),
                                                        append(
                                                            xav_pol_neg_s1_nhr_dead_cases(),
                                                            append(
                                                                xav_pol_neg_s1_nhr_dead2_cases(),
                                                                append(
                                                                    xav_pol_neg_s1_nhr_scope_cases(),
                                                                    append(
                                                                        xav_pol_neg_s1_nhr_lane_slot_cases(),
                                                                        append(xav_pol_neg_s1_nhr_fphdr_cases(), xav_pol_neg_s1_nhr_cmp_cases())
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        ),
                                        append(
                                            xav_pol_neg_s1_ipra_cases(),
                                            append(
                                                xav_pol_neg_s1_r2_cases(),
                                                append(
                                                    xav_pol_neg_isr_cases(),
                                                    append(
                                                        append(xav_pol_neg_tsv_all(), append(xav_pol_neg_fp3_cases(), xav_pol_neg_fp3b_cases())),
                                                        append(
                                                            xav_pol_neg_bsx_cases(),
                                                            append(
                                                                append(xav_pol_neg_link_cases_a(), xav_pol_neg_link_cases_b()),
                                                                append(
                                                                    xav_pol_neg_link_adr_cases(),
                                                                    append(
                                                                        xav_pol_neg_vscr_cases(),
                                                                        append(
                                                                            xav_pol_neg_vscr_ext_cases(),
                                                                            append(xav_pol_neg_r191_low4_cases(), xav_pol_neg_r360_cases())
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
    ));
    let (oku, erru) = xav_run_rslots_ubnd_unit_tests(rt_a);
    if oku.is_none() {
        (None, 0, 0, erru)
    } else {
        let (okv, errv) = xav_run_vscr_unit_tests();
        if okv.is_none() {
            (None, 0, 0, errv)
        } else {
            let (okp, np, errp) = xav_run_pol_pos_loop(poss, rt_a, rt_b, 0);
            if okp.is_none() {
                (None, 0, 0, errp)
            } else {
                let (okn, nn, errn) = xav_run_pol_neg_loop(negs, rt_a, rt_b, 0);
                if okn.is_none() {
                    (None, np, nn, errn)
                } else {
                    let (okf, nf, errf) = xav_pol_fuzz_loop(0, 20261206, rt_a, rt_b);
                    if okf.is_none() {
                        (None, np, al_wrap((nn + nf)), errf)
                    } else {
                        (true, np, al_wrap((nn + nf)), None)
                    }
                }
            }
        }
    }
}

