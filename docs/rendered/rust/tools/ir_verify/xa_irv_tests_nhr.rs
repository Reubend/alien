// [Alien pure view (rust) | 36 fns, 0 structs | 0 effectful]
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default

/// Negative security regressions attacking NHR r12/r13 dominance, fake mid-stream headers, trap/unwind calls while
/// r12/r13 borrowed, offset-0 saves, indirect rsp-aliased slot overwrites, and symbol shadowing.
// local
fn xav_pol_neg_s1_nhr_cases() -> Vec<Val> {
    vec![
        vec![
            "s1-neg-nhr-unordered-write-after-pop",
            true,
            xav_pol_dump(
                "xfn_s1n23",
                0,
                vec![vec![0, "xfn_s1n23"], vec![18, 12], vec![19, 12], vec![4, 12, 42], vec![21]]
            ),
            "unauthorized write to nursery pointer r12"
        ],
        vec![
            "s1-neg-nhr-dead-block-live-read-r12",
            true,
            xav_pol_dump(
                "xfn_s1n24",
                0,
                vec![
                    vec![0, "xfn_s1n24"],
                    vec![1, 0, 12],
                    vec![21],
                    vec![0, 90],
                    vec![18, 12],
                    vec![19, 12],
                    vec![21]
                ]
            ),
            "R4 violation: read of unsaved/uninitialized heap reg r12"
        ],
        vec![
            "s1-neg-nhr-pre-init-read-r12",
            true,
            xav_pol_dump(
                "xfn_s1n25",
                0,
                vec![vec![0, "xfn_s1n25"], vec![18, 12], vec![1, 0, 12], vec![19, 12], vec![21]]
            ),
            "R4 violation: read of unsaved/uninitialized heap reg r12"
        ],
        vec![
            "s1-neg-nhr-setcc-leak-upper-r13",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n25b",
                        0,
                        112,
                        None,
                        vec![
                            vec![0, "xfn_s1n25b"],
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
                            vec![1, 0, 13],
                            vec![2, 12, 5, -16],
                            vec![2, 13, 5, -24],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            ),
            "R4 violation: read of unsaved/uninitialized heap reg r13"
        ],
        vec![
            "s1-neg-nhr-setcc-cross-label-zext",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n25c",
                        0,
                        112,
                        None,
                        vec![
                            vec![0, "xfn_s1n25c"],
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
                            vec![5, "e", 90],
                            vec![140, "e", 13],
                            vec![0, 90],
                            vec![141, 13],
                            vec![1, 0, 13],
                            vec![2, 12, 5, -16],
                            vec![2, 13, 5, -24],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            ),
            "R4 violation: read of unsaved/uninitialized heap reg r13"
        ],
        vec![
            "s1-neg-nhr-branch-skipped-restore",
            true,
            xav_pol_dump(
                "xfn_s1n26",
                0,
                vec![
                    vec![0, "xfn_s1n26"],
                    vec![18, 12],
                    vec![4, 12, 1],
                    vec![28, 7, 7],
                    vec![5, "e", 80],
                    vec![19, 12],
                    vec![21],
                    vec![0, 80],
                    vec![21]
                ]
            ),
            "R3 violation: ret with non-zero rsp=-8"
        ],
        vec![
            "s1-neg-nhr-push-rax-pop-r12",
            true,
            xav_pol_dump(
                "xfn_s1n27",
                0,
                vec![vec![0, "xfn_s1n27"], vec![18, 0], vec![19, 12], vec![18, 12], vec![19, 12], vec![21]]
            ),
            "unauthorized write to nursery pointer r12"
        ],
        vec![
            "s1-neg-nhr-midstream-fake-header",
            true,
            xav_pol_dump(
                "xfn_s1n28",
                0,
                vec![
                    vec![0, "xfn_s1n28"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![12, 4, 16],
                    vec![20, 1515870755],
                    vec![3, 5, -16, 12],
                    vec![4, 12, 1],
                    vec![2, 12, 5, -16],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "unauthorized write to nursery pointer r12"
        ],
        vec![
            "s1-neg-soffs-framed-offset0-save",
            true,
            xav_pol_dump(
                "xfn_s1n29",
                0,
                vec![
                    vec![0, "xfn_s1n29"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![3, 5, 0, 3],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "R3/R4 write overlaps protected frame header/retaddr"
        ],
        vec![
            "s1-neg-soffs-unframed-offset0-save",
            true,
            xav_pol_dump("xfn_s1n30", 0, vec![vec![0, "xfn_s1n30"], vec![3, 4, 0, 3], vec![21]]),
            "unframed write overlaps saved rbp/caller frame"
        ],
        vec![
            "s1-neg-compact-r12-calls-unwind-sibling",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n31",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n31"],
                            vec![18, 12],
                            vec![4, 12, 9],
                            vec![9, "xfn_s1n31_uw"],
                            vec![19, 12],
                            vec![21]
                        ]
                    ],
                    vec![
                        "xfn_s1n31_uw",
                        0,
                        80,
                        true,
                        vec![vec![0, "xfn_s1n31_uw"], vec![4, 7, 7], vec![7, "rt_unwind_return"]]
                    ]
                ]
            ),
            "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
        ],
        vec![
            "s1-neg-framed-nhr-calls-b-error-sibling",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n32",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n32"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1515870755],
                            vec![12, 4, 24],
                            vec![3, 5, -16, 12],
                            vec![3, 5, -24, 13],
                            vec![4, 12, 9],
                            vec![9, "xfn_s1n32_err"],
                            vec![2, 12, 5, -16],
                            vec![2, 13, 5, -24],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    vec![
                        "xfn_s1n32_err",
                        0,
                        80,
                        true,
                        vec![vec![0, "xfn_s1n32_err"], vec![4, 7, 0], vec![4, 6, 0], vec![7, "rt_b_error"]]
                    ]
                ]
            ),
            "xfn_s1n32@3: R4 violation: no-heap-regs frame header push-i 1515870755 outside no-heap-regs function"
        ],
        vec![
            "s1-neg-compact-r12-tierA-calls-prim-oob",
            None,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n33",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n33"],
                            vec![18, 12],
                            vec![4, 12, 9],
                            vec![9, "xfn_s1n33_oob"],
                            vec![19, 12],
                            vec![21]
                        ]
                    ],
                    vec![
                        "xfn_s1n33_oob",
                        0,
                        80,
                        true,
                        vec![vec![0, "xfn_s1n33_oob"], vec![12, 4, 8], vec![9, "rt_prim_oob"], vec![11, 4, 8], vec![21]]
                    ]
                ]
            ),
            "R4 violation: trap-reaching call xfn_s1n33_oob while r12/r13 compact-saved"
        ],
        vec![
            "s1-neg-compact-r12-direct-unwind-return",
            true,
            xav_pol_dump(
                "xfn_s1n34",
                0,
                vec![
                    vec![0, "xfn_s1n34"],
                    vec![18, 12],
                    vec![4, 12, 9],
                    vec![4, 7, 7],
                    vec![9, "rt_unwind_return"],
                    vec![19, 12],
                    vec![21]
                ]
            ),
            "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
        ],
        vec![
            "s1-neg-compact-merge-r12-vs-rax",
            true,
            xav_pol_dump(
                "xfn_s1n35",
                0,
                vec![
                    vec![0, "xfn_s1n35"],
                    vec![28, 7, 7],
                    vec![5, "e", 80],
                    vec![18, 12],
                    vec![7, 81],
                    vec![0, 80],
                    vec![18, 0],
                    vec![0, 81],
                    vec![19, 0],
                    vec![21],
                    vec![0, 90],
                    vec![19, 12],
                    vec![21]
                ]
            ),
            "MIR saved-root slot offsets mismatch at merge"
        ],
        vec![
            "s1-neg-compact-lea-rsp-overwrite-r12",
            true,
            xav_pol_dump(
                "xfn_s1n36",
                0,
                vec![
                    vec![0, "xfn_s1n36"],
                    vec![18, 12],
                    vec![14, 0, 4, 0],
                    vec![3, 0, 0, 1],
                    vec![19, 12],
                    vec![21]
                ]
            ),
            "R3/R4 write overwrites saved callee-saved register slot"
        ],
        vec![
            "s1-neg-nhr-shadow-rt-symbol",
            true,
            xav_pol_dump("rt_alloc", 0, vec![vec![0, "rt_alloc"], vec![4, 0, 1], vec![21]]),
            "forbidden rt_* label definition in user/std IR: rt_alloc"
        ],
        vec![
            "s1-neg-nhr-jtbl-skipped-restore",
            true,
            xav_pol_jtbl_dump(
                "xfn_s1n38",
                0,
                vec![
                    vec![0, "xfn_s1n38"],
                    vec![18, 12],
                    vec![4, 12, 1],
                    vec![31, 7, 1],
                    vec![15, 11, "xjtbl_s1n38"],
                    vec![44, 11, 11, 7],
                    vec![60, 11],
                    vec![0, "xjta_s1n38"],
                    vec![19, 12],
                    vec![21],
                    vec![0, "xjtd_s1n38"],
                    vec![21]
                ],
                vec![vec!["xjtbl_s1n38", "xjta_s1n38", "xjtd_s1n38"]]
            ),
            "R3 violation: ret with non-zero rsp=-8"
        ]
    ]
}

/// S1 no-heap-regs read guard across CFG joins: an arm that skips the write or reloads the save slot reaches the
/// join holding the caller's heap register, so the read after the join must stay rejected (key 39 merges by OR).
// local
fn xav_pol_neg_s1_nhr_join_cases() -> Vec<Val> {
    vec![
        vec![
            "s1-neg-nhr-join-skips-write-r13",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n25d",
                        0,
                        112,
                        None,
                        vec![
                            vec![0, "xfn_s1n25d"],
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
                ]
            ),
            "R4 violation: read of unsaved/uninitialized heap reg r13"
        ],
        vec![
            "s1-neg-nhr-join-restored-r13",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n25e",
                        0,
                        112,
                        None,
                        vec![
                            vec![0, "xfn_s1n25e"],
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
                            vec![4, 13, 2],
                            vec![5, "e", 91],
                            vec![2, 13, 5, -24],
                            vec![7, 92],
                            vec![0, 91],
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
                ]
            ),
            "R4 violation: read of unsaved/uninitialized heap reg r13"
        ],
        vec![
            "s1-neg-nhr-join-skips-write-r12",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n25f",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n25f"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1515870755],
                            vec![12, 4, 24],
                            vec![3, 5, -16, 12],
                            vec![3, 5, -24, 13],
                            vec![28, 7, 7],
                            vec![5, "e", 91],
                            vec![7, 92],
                            vec![0, 91],
                            vec![4, 12, 2],
                            vec![7, 92],
                            vec![0, 92],
                            vec![1, 0, 12],
                            vec![2, 12, 5, -16],
                            vec![2, 13, 5, -24],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            ),
            "R4 violation: read of unsaved/uninitialized heap reg r12"
        ],
        vec![
            "s1-neg-nhr-join-restored-r12",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n25g",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n25g"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1515870755],
                            vec![12, 4, 24],
                            vec![3, 5, -16, 12],
                            vec![3, 5, -24, 13],
                            vec![28, 7, 7],
                            vec![4, 12, 2],
                            vec![5, "e", 91],
                            vec![2, 12, 5, -16],
                            vec![7, 92],
                            vec![0, 91],
                            vec![7, 92],
                            vec![0, 92],
                            vec![1, 0, 12],
                            vec![2, 12, 5, -16],
                            vec![2, 13, 5, -24],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            ),
            "R4 violation: read of unsaved/uninitialized heap reg r12"
        ]
    ]
}

/// Framed unguarded 0x5A5A5A23 no-heap-regs fixture: saves r12 at [rbp-16] and r13 at [rbp-24] (rsp=-40, `body`
/// starts at index 7), runs `body`, then restores both registers and returns.
// local
fn xav_pol_nhr_fr_dump(fname: String, body: Vec<Val>) -> Vec<Val> {
    xav_pol_dump(
        fname,
        0,
        append(
            vec![
                vec![0, fname],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1515870755],
                vec![12, 4, 24],
                vec![3, 5, -16, 12],
                vec![3, 5, -24, 13]
            ],
            append(body, vec![vec![2, 12, 5, -16], vec![2, 13, 5, -24], vec![1, 4, 5], vec![19, 5], vec![21]])
        )
    )
}

/// S1 no-heap-regs save-slot reads: a live r12/r13 save slot holds the caller's heap register, so every load that may
/// read it other than the exact `(2 12|13 5 <slot>)` restore is refused, whatever its base, width or register file,
/// and so is the two-function leak of the caller's r13 into a GC-root register.
// local
fn xav_pol_neg_s1_nhr_slot_cases() -> Vec<Val> {
    let slot = "R4 violation: read of saved heap-register slot in no-heap-regs function";
    vec![
        vec![
            "s1-neg-nhr-slot-rsp-alias-join-r13",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n49",
                        0,
                        112,
                        None,
                        vec![
                            vec![0, "xfn_s1n49"],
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
                            vec![4, 13, 2],
                            vec![5, "e", 91],
                            vec![2, 13, 4, 8],
                            vec![7, 92],
                            vec![0, 91],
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
                ]
            ),
            concat("xfn_s1n49@13: ", slot)
        ],
        vec![
            "s1-neg-nhr-slot-fp-copy-reload",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n50", vec![vec![1, 9, 5], vec![2, 13, 9, -24], vec![1, 0, 13]]),
            concat("xfn_s1n50@8: ", slot)
        ],
        vec![
            "s1-neg-nhr-slot-lea-reload",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n51", vec![vec![14, 9, 5, -24], vec![2, 13, 9, 0], vec![1, 0, 13]]),
            concat("xfn_s1n51@8: ", slot)
        ],
        vec![
            "s1-neg-nhr-slot-partial-mov32",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n52", vec![vec![135, 13, 5, -24], vec![1, 0, 13]]),
            concat("xfn_s1n52@7: ", slot)
        ],
        vec![
            "s1-neg-nhr-slot-partial-movzx8",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n53", vec![vec![38, 13, 5, -24], vec![1, 0, 13]]),
            concat("xfn_s1n53@7: ", slot)
        ],
        vec![
            "s1-neg-nhr-slot-partial-movsx16",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n54", vec![vec![143, 13, 5, -24], vec![1, 0, 13]]),
            concat("xfn_s1n54@7: ", slot)
        ],
        vec![
            "s1-neg-nhr-slot-direct-read-rax",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n55", vec![vec![2, 0, 5, -24]]),
            concat("xfn_s1n55@7: ", slot)
        ],
        vec![
            "s1-neg-nhr-slot-xmm-roundtrip",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n56", vec![vec![95, 0, 5, -24], vec![80, 13, 0], vec![1, 0, 13]]),
            concat("xfn_s1n56@7: ", slot)
        ],
        vec![
            "s1-neg-nhr-slot-unknown-offset-fp",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n57", vec![vec![1, 9, 5], vec![23, 9, 7], vec![2, 13, 9, -24], vec![1, 0, 13]]),
            "xfn_s1n57@9: R4 violation: load through a frame address of unknown offset in no-heap-regs function"
        ],
        vec![
            "s1-neg-nhr-slot-framed-sib",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n58", vec![vec![4, 9, -3], vec![44, 13, 5, 9], vec![1, 0, 13]]),
            "xfn_s1n58@8: R4 violation: SIB load through a frame register in no-heap-regs function"
        ],
        vec![
            "s1-neg-nhr-slot-compact-sib",
            true,
            xav_pol_dump(
                "xfn_s1n59",
                0,
                vec![vec![0, "xfn_s1n59"], vec![18, 12], vec![4, 9, 0], vec![44, 0, 4, 9], vec![19, 12], vec![21]]
            ),
            "xfn_s1n59@3: R4 violation: SIB load through a frame register in no-heap-regs function"
        ],
        vec![
            "s1-neg-nhr-slot-two-fn-gc-root",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n60",
                        2,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n60"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 2],
                            vec![18, 3],
                            vec![20, 7],
                            vec![12, 4, 64],
                            vec![9, "xfn_s1n60_leak"],
                            vec![1, 3, 0],
                            vec![4, 7, 7],
                            vec![4, 6, 7],
                            vec![9, "rt_b_cons"],
                            vec![2, 3, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    vec![
                        "xfn_s1n60_leak",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n60_leak"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1515870755],
                            vec![12, 4, 24],
                            vec![3, 5, -16, 12],
                            vec![3, 5, -24, 13],
                            vec![2, 13, 4, 8],
                            vec![1, 0, 13],
                            vec![2, 12, 5, -16],
                            vec![2, 13, 5, -24],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            ),
            concat("xfn_s1n60_leak@7: ", slot)
        ]
    ]
}

/// More S1 no-heap-regs save-slot and caller-frame reads: a slot reloaded into the other heap register, a slot read
/// after its restore, wide and misaligned overlaps, the caller's rbp in a compact frame, a SIB frame index, and callees
/// reading a borrowing caller's slots above their return address at known and unknown offsets or via their saved rbp.
// local
fn xav_pol_neg_s1_nhr_slot2_cases() -> Vec<Val> {
    let slot = "R4 violation: read of saved heap-register slot in no-heap-regs function";
    let caller = "R4 violation: no-heap-regs function reads its caller's frame";
    vec![
        vec![
            "s1-neg-nhr-slot-cross-reg-reload",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n61", vec![vec![2, 12, 5, -24], vec![1, 0, 12]]),
            concat("xfn_s1n61@7: ", slot)
        ],
        vec![
            "s1-neg-nhr-slot-read-after-restore",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n62", vec![vec![4, 12, 1], vec![2, 12, 5, -16], vec![2, 0, 5, -16]]),
            concat("xfn_s1n62@9: ", slot)
        ],
        vec![
            "s1-neg-nhr-slot-ymm-wide",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n63", vec![vec![106, 0, 5, -24]]),
            concat("xfn_s1n63@7: ", slot)
        ],
        vec![
            "s1-neg-nhr-slot-misaligned",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n64", vec![vec![2, 0, 5, -20]]),
            concat("xfn_s1n64@7: ", slot)
        ],
        vec![
            "s1-neg-nhr-slot-compact-caller-rbp",
            true,
            xav_pol_dump(
                "xfn_s1n65",
                0,
                vec![vec![0, "xfn_s1n65"], vec![18, 12], vec![2, 0, 5, -16], vec![19, 12], vec![21]]
            ),
            "xfn_s1n65@2: R4 violation: load through a frame address of unknown offset in no-heap-regs function"
        ],
        vec![
            "s1-neg-nhr-slot-sib-frame-index",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n66", vec![vec![14, 9, 5, -24], vec![4, 10, 0], vec![187, 0, 10, 9]]),
            "xfn_s1n66@9: R4 violation: SIB load through a frame register in no-heap-regs function"
        ],
        vec![
            "s1-neg-nhr-callee-reads-caller-slot",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n67",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n67"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1515870755],
                            vec![12, 4, 24],
                            vec![3, 5, -16, 12],
                            vec![3, 5, -24, 13],
                            vec![4, 12, 1],
                            vec![4, 13, 2],
                            vec![9, "xfn_s1n67_leaf"],
                            vec![2, 12, 5, -16],
                            vec![2, 13, 5, -24],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    vec!["xfn_s1n67_leaf", 0, 80, true, vec![vec![0, "xfn_s1n67_leaf"], vec![2, 0, 4, 24], vec![21]]]
                ]
            ),
            concat("xfn_s1n67_leaf@1: ", caller)
        ],
        vec![
            "s1-neg-nhr-framed-callee-reads-caller-slot",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n68",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n68"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1515870755],
                            vec![12, 4, 24],
                            vec![3, 5, -16, 12],
                            vec![3, 5, -24, 13],
                            vec![4, 12, 1],
                            vec![4, 13, 2],
                            vec![9, "xfn_s1n68_g"],
                            vec![1, 13, 0],
                            vec![1, 0, 13],
                            vec![2, 12, 5, -16],
                            vec![2, 13, 5, -24],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    vec![
                        "xfn_s1n68_g",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n68_g"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1515870755],
                            vec![12, 4, 24],
                            vec![3, 5, -16, 12],
                            vec![3, 5, -24, 13],
                            vec![2, 0, 5, 32],
                            vec![2, 12, 5, -16],
                            vec![2, 13, 5, -24],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            ),
            concat("xfn_s1n68_g@7: ", caller)
        ],
        vec![
            "s1-neg-nhr-leaf-reads-first-caller-word",
            true,
            xav_pol_dump("xfn_s1n69", 0, vec![vec![0, "xfn_s1n69"], vec![2, 0, 4, 8], vec![21]]),
            concat("xfn_s1n69@1: ", caller)
        ],
        vec![
            "s1-neg-nhr-callee-unknown-offset-caller-slot",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n70",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n70"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1515870755],
                            vec![12, 4, 24],
                            vec![3, 5, -16, 12],
                            vec![3, 5, -24, 13],
                            vec![4, 12, 1],
                            vec![4, 13, 2],
                            vec![4, 7, 24],
                            vec![9, "xfn_s1n70_leaf"],
                            vec![2, 12, 5, -16],
                            vec![2, 13, 5, -24],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    vec![
                        "xfn_s1n70_leaf",
                        0,
                        80,
                        true,
                        vec![vec![0, "xfn_s1n70_leaf"], vec![1, 9, 4], vec![23, 9, 7], vec![2, 0, 9, 0], vec![21]]
                    ]
                ]
            ),
            "xfn_s1n70_leaf@3: R4 violation: load through a frame address of unknown offset in no-heap-regs function"
        ],
        vec![
            "s1-neg-nhr-callee-sib-caller-slot",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n71",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n71"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1515870755],
                            vec![12, 4, 24],
                            vec![3, 5, -16, 12],
                            vec![3, 5, -24, 13],
                            vec![4, 12, 1],
                            vec![4, 13, 2],
                            vec![9, "xfn_s1n71_leaf"],
                            vec![2, 12, 5, -16],
                            vec![2, 13, 5, -24],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    vec![
                        "xfn_s1n71_leaf",
                        0,
                        80,
                        true,
                        vec![vec![0, "xfn_s1n71_leaf"], vec![4, 9, 3], vec![44, 0, 4, 9], vec![21]]
                    ]
                ]
            ),
            "xfn_s1n71_leaf@2: R4 violation: SIB load through a frame register in no-heap-regs function"
        ],
        vec![
            "s1-neg-nhr-callee-saved-rbp-caller-slot",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n73",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n73"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1515870755],
                            vec![12, 4, 24],
                            vec![3, 5, -16, 12],
                            vec![3, 5, -24, 13],
                            vec![4, 12, 1],
                            vec![4, 13, 2],
                            vec![9, "xfn_s1n73_g"],
                            vec![2, 12, 5, -16],
                            vec![2, 13, 5, -24],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    vec![
                        "xfn_s1n73_g",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n73_g"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![2, 9, 5, 0],
                            vec![2, 0, 9, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            ),
            "xfn_s1n73_g@4: R4 violation: no-heap-regs function reads its saved rbp"
        ],
        vec![
            "s1-neg-nhr-saved-rbp-rsp-alias",
            true,
            xav_pol_dump(
                "xfn_s1n74",
                0,
                vec![
                    vec![0, "xfn_s1n74"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![2, 9, 4, 8],
                    vec![2, 0, 9, -16],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "xfn_s1n74@4: R4 violation: no-heap-regs function reads its saved rbp"
        ],
        vec![
            "s1-neg-acr-actor-two-hop-gc-fn",
            true,
            xav_pol_dump(
                "xfn_s1n72",
                0,
                vec![
                    vec![0, "xfn_s1n72"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![70, 1, 122888],
                    vec![2, 2, 1, 32],
                    vec![3, 2, 208, 7],
                    vec![4, 7, 7],
                    vec![4, 6, 7],
                    vec![9, "rt_b_cons"],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "xfn_s1n72@6: store through frame-derived address of unknown offset"
        ]
    ]
}

/// Positive twins of S1-N49..S1-N74: with r12/r13 saved, a no-heap-regs function still spills and reloads its own
/// frame word through rbp, rsp and an rbp copy (GPR and XMM), loads through argument pointers (qword, movsd, SIB) and
/// borrows r12 again after its exact restore, and a leaf may still load its return address word or its own pushes.
// local
fn xav_pol_pos_s1_nhr_slot_cases() -> Vec<Val> {
    vec![
        vec![
            "s1-pos-nhr-own-spill-reload-while-saved",
            true,
            xav_pol_nhr_fr_dump("xfn_s1p8", vec![
                vec![4, 13, 2],
                vec![3, 5, -32, 13],
                vec![2, 0, 5, -32],
                vec![2, 1, 4, 0],
                vec![1, 9, 5],
                vec![2, 2, 9, -32],
                vec![95, 0, 4, 0]
            ])
        ],
        vec![
            "s1-pos-nhr-arg-loads-while-saved",
            true,
            xav_pol_nhr_fr_dump("xfn_s1p9", vec![vec![2, 0, 7, 8], vec![95, 1, 7, 16], vec![44, 2, 7, 6]])
        ],
        vec![
            "s1-pos-nhr-reborrow-after-restore",
            true,
            xav_pol_nhr_fr_dump("xfn_s1p10", vec![vec![4, 12, 1], vec![2, 12, 5, -16], vec![4, 12, 3], vec![1, 0, 12]])
        ],
        vec![
            "s1-pos-nhr-leaf-reads-own-return-address",
            true,
            xav_pol_dump(
                "xfn_s1p11",
                0,
                vec![vec![0, "xfn_s1p11"], vec![2, 1, 4, 0], vec![4, 1, 0], vec![4, 0, 8], vec![21]]
            )
        ],
        vec![
            "s1-pos-nhr-compact-reads-own-push-slot",
            true,
            xav_pol_dump(
                "xfn_s1p12",
                0,
                vec![vec![0, "xfn_s1p12"], vec![18, 3], vec![2, 1, 4, 0], vec![4, 0, 8], vec![19, 3], vec![21]]
            )
        ]
    ]
}

/// Framed unguarded 0x5A5A5A23 no-heap-regs fixture that saves and restores r12 at [rbp-16] and r13 at [rbp-24], then
/// tears its frame down (`mov rsp, rbp` at index 9, rsp=-8) and runs `tail`.
// local
fn xav_pol_nhr_td_dump(fname: String, tail_2: Vec<Val>) -> Vec<Val> {
    xav_pol_dump(
        fname,
        0,
        append(
            vec![
                vec![0, fname],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 1515870755],
                vec![12, 4, 24],
                vec![3, 5, -16, 12],
                vec![3, 5, -24, 13],
                vec![2, 12, 5, -16],
                vec![2, 13, 5, -24],
                vec![1, 4, 5]
            ],
            tail_2
        )
    )
}

/// Framed no-heap-regs fixture shaped like xa-be-x64-emit-v-extract-mem: xmm15 saved at [rsp], zeroed and staged at
/// [rbp-48] (`mid` starts at index 9; the bytes [rbp-32, rbp-24) above the vector were never written), then `mid`, the
/// xmm15 restore, `add rsp, 16` (which rewrites the flags) and the epilogue.
// local
fn xav_pol_nhr_lane_dump(fname: String, mid: Vec<Val>) -> Vec<Val> {
    xav_pol_dump(
        fname,
        0,
        append(
            vec![
                vec![0, fname],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 40],
                vec![12, 4, 16],
                vec![98, 4, 0, 15],
                vec![168, 15, 15],
                vec![98, 5, -48, 15]
            ],
            append(
                mid,
                vec![vec![97, 15, 4, 0], vec![11, 4, 16], vec![1, 0, 11], vec![1, 4, 5], vec![19, 5], vec![21]]
            )
        )
    )
}

/// S1 no-heap-regs dead stack bytes (R170 HIGH-1): pop, add rsp and `mov rsp, rbp` free stack bytes that still hold a
/// caller's r12, r13 or rbp, so a function may load only bytes it wrote since it last allocated them, whatever reads them
/// (GPR, XMM, lock xadd / xchg / cmpxchg or pop) and on every path; here `push r13; pop r13; sub rsp, 8` re-exposes one.
// local
fn xav_pol_neg_s1_nhr_dead_cases() -> Vec<Val> {
    let u = "R4 violation: read of stack bytes this frame has not written since allocating them";
    vec![
        vec![
            "s1-neg-nhr-dead-slot-mov",
            true,
            xav_pol_dump(
                "xfn_s1n75",
                0,
                vec![
                    vec![0, "xfn_s1n75"],
                    vec![18, 13],
                    vec![19, 13],
                    vec![12, 4, 8],
                    vec![2, 0, 4, 0],
                    vec![11, 4, 8],
                    vec![21]
                ]
            ),
            concat("xfn_s1n75@4: ", u)
        ],
        vec![
            "s1-neg-nhr-dead-slot-pop",
            true,
            xav_pol_dump(
                "xfn_s1n76",
                0,
                vec![vec![0, "xfn_s1n76"], vec![18, 13], vec![19, 13], vec![12, 4, 8], vec![19, 0], vec![21]]
            ),
            concat("xfn_s1n76@4: ", u)
        ],
        vec![
            "s1-neg-nhr-dead-slot-xmm",
            true,
            xav_pol_dump(
                "xfn_s1n77",
                0,
                vec![
                    vec![0, "xfn_s1n77"],
                    vec![18, 12],
                    vec![19, 12],
                    vec![12, 4, 8],
                    vec![95, 0, 4, 0],
                    vec![80, 0, 0],
                    vec![11, 4, 8],
                    vec![21]
                ]
            ),
            concat("xfn_s1n77@4: ", u)
        ],
        vec![
            "s1-neg-nhr-dead-slot-xadd",
            true,
            xav_pol_dump(
                "xfn_s1n78",
                0,
                vec![
                    vec![0, "xfn_s1n78"],
                    vec![18, 13],
                    vec![19, 13],
                    vec![12, 4, 8],
                    vec![4, 0, 0],
                    vec![72, 4, 0, 0],
                    vec![11, 4, 8],
                    vec![21]
                ]
            ),
            concat("xfn_s1n78@5: ", u)
        ],
        vec![
            "s1-neg-nhr-dead-slot-xchg",
            true,
            xav_pol_dump(
                "xfn_s1n79",
                0,
                vec![
                    vec![0, "xfn_s1n79"],
                    vec![18, 13],
                    vec![19, 13],
                    vec![12, 4, 8],
                    vec![4, 0, 0],
                    vec![73, 4, 0, 0],
                    vec![11, 4, 8],
                    vec![21]
                ]
            ),
            concat("xfn_s1n79@5: ", u)
        ],
        vec![
            "s1-neg-nhr-dead-slot-cmpxchg",
            true,
            xav_pol_dump(
                "xfn_s1n80",
                0,
                vec![
                    vec![0, "xfn_s1n80"],
                    vec![18, 13],
                    vec![19, 13],
                    vec![12, 4, 8],
                    vec![4, 0, 0],
                    vec![74, 4, 0, 0],
                    vec![11, 4, 8],
                    vec![21]
                ]
            ),
            concat("xfn_s1n80@5: ", u)
        ],
        vec![
            "s1-neg-nhr-dead-slot-byte-store",
            true,
            xav_pol_dump(
                "xfn_s1n81",
                0,
                vec![
                    vec![0, "xfn_s1n81"],
                    vec![18, 13],
                    vec![19, 13],
                    vec![12, 4, 8],
                    vec![4, 0, 0],
                    vec![39, 4, 0, 0],
                    vec![2, 0, 4, 0],
                    vec![11, 4, 8],
                    vec![21]
                ]
            ),
            concat("xfn_s1n81@6: ", u)
        ],
        vec![
            "s1-neg-nhr-dead-slot-one-arm",
            true,
            xav_pol_dump(
                "xfn_s1n82",
                0,
                vec![
                    vec![0, "xfn_s1n82"],
                    vec![18, 13],
                    vec![19, 13],
                    vec![12, 4, 8],
                    vec![28, 7, 7],
                    vec![5, "e", 91],
                    vec![7, 92],
                    vec![0, 91],
                    vec![142, 4, 0, 8],
                    vec![0, 92],
                    vec![2, 1, 4, 0],
                    vec![11, 4, 8],
                    vec![21]
                ]
            ),
            concat("xfn_s1n82@10: ", u)
        ],
        vec![
            "s1-neg-nhr-dead-slot-crossed-arms",
            true,
            xav_pol_dump(
                "xfn_s1n98",
                0,
                vec![
                    vec![0, "xfn_s1n98"],
                    vec![12, 4, 16],
                    vec![28, 7, 7],
                    vec![5, "e", 91],
                    vec![142, 4, 0, 8],
                    vec![7, 92],
                    vec![0, 91],
                    vec![142, 4, 8, 8],
                    vec![0, 92],
                    vec![2, 1, 4, 8],
                    vec![11, 4, 16],
                    vec![21]
                ]
            ),
            concat("xfn_s1n98@9: ", u)
        ],
        vec![
            "s1-neg-nhr-dead-slot-two-fn-gc-root",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n83",
                        2,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n83"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 2],
                            vec![18, 3],
                            vec![20, 7],
                            vec![12, 4, 64],
                            vec![9, "xfn_s1n83_leak"],
                            vec![1, 3, 0],
                            vec![4, 7, 7],
                            vec![4, 6, 7],
                            vec![9, "rt_b_cons"],
                            vec![2, 3, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    vec![
                        "xfn_s1n83_leak",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n83_leak"],
                            vec![18, 13],
                            vec![19, 13],
                            vec![12, 4, 8],
                            vec![2, 0, 4, 0],
                            vec![11, 4, 8],
                            vec![21]
                        ]
                    ]
                ]
            ),
            concat("xfn_s1n83_leak@4: ", u)
        ]
    ]
}

/// More S1 dead stack bytes: a framed no-heap-regs frame torn down and re-allocated by sub rsp or by a fresh frame, the
/// caller's rbp reloaded after `push rbp; pop rbp` (alone, by pop, and in a three-function GC-root chain), a dead
/// callee's frame read below the caller's rsp, and near misses of the x64 lane idiom (xav-amir-us-shift-out-p).
// local
fn xav_pol_neg_s1_nhr_dead2_cases() -> Vec<Val> {
    let u = "R4 violation: read of stack bytes this frame has not written since allocating them";
    let rbp_leak = vec![
        vec![18, 5],
        vec![19, 5],
        vec![12, 4, 8],
        vec![2, 9, 4, 0],
        vec![2, 0, 9, -16],
        vec![11, 4, 8],
        vec![21]
    ];
    vec![
        vec![
            "s1-neg-nhr-teardown-sub-rsp",
            true,
            xav_pol_nhr_td_dump("xfn_s1n84", vec![vec![12, 4, 24], vec![2, 0, 4, 0], vec![11, 4, 24], vec![19, 5], vec![21]]),
            concat("xfn_s1n84@11: ", u)
        ],
        vec![
            "s1-neg-nhr-teardown-pop-rbp-sub-rsp",
            true,
            xav_pol_nhr_td_dump("xfn_s1n85", vec![vec![19, 5], vec![12, 4, 32], vec![2, 0, 4, 0], vec![11, 4, 32], vec![21]]),
            concat("xfn_s1n85@12: ", u)
        ],
        vec![
            "s1-neg-nhr-teardown-reframe",
            true,
            xav_pol_nhr_td_dump("xfn_s1n86", vec![
                vec![19, 5],
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 24],
                vec![2, 0, 5, -24],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            concat("xfn_s1n86@15: ", u)
        ],
        vec![
            "s1-neg-nhr-dead-saved-rbp",
            true,
            xav_pol_dump("xfn_s1n87", 0, cons(vec![0, "xfn_s1n87"], rbp_leak)),
            concat("xfn_s1n87@4: ", u)
        ],
        vec![
            "s1-neg-nhr-dead-saved-rbp-pop",
            true,
            xav_pol_dump(
                "xfn_s1n88",
                0,
                vec![
                    vec![0, "xfn_s1n88"],
                    vec![18, 5],
                    vec![19, 5],
                    vec![12, 4, 8],
                    vec![19, 9],
                    vec![2, 0, 9, -16],
                    vec![21]
                ]
            ),
            concat("xfn_s1n88@4: ", u)
        ],
        vec![
            "s1-neg-nhr-dead-saved-rbp-three-fn",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n89",
                        2,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n89"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 2],
                            vec![18, 3],
                            vec![20, 7],
                            vec![12, 4, 64],
                            vec![9, "xfn_s1n89_mid"],
                            vec![1, 3, 0],
                            vec![4, 7, 7],
                            vec![4, 6, 7],
                            vec![9, "rt_b_cons"],
                            vec![2, 3, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    vec![
                        "xfn_s1n89_mid",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n89_mid"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1515870755],
                            vec![12, 4, 24],
                            vec![3, 5, -16, 12],
                            vec![3, 5, -24, 13],
                            vec![4, 12, 1],
                            vec![4, 13, 2],
                            vec![9, "xfn_s1n89_leaf"],
                            vec![1, 13, 0],
                            vec![1, 0, 13],
                            vec![2, 12, 5, -16],
                            vec![2, 13, 5, -24],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    vec!["xfn_s1n89_leaf", 0, 80, true, cons(vec![0, "xfn_s1n89_leaf"], rbp_leak)]
                ]
            ),
            concat("xfn_s1n89_leaf@4: ", u)
        ],
        vec![
            "s1-neg-nhr-dead-callee-frame",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n90",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n90"],
                            vec![12, 4, 8],
                            vec![9, "xfn_s1n90_g"],
                            vec![12, 4, 16],
                            vec![2, 0, 4, 0],
                            vec![11, 4, 24],
                            vec![21]
                        ]
                    ],
                    vec!["xfn_s1n90_g", 0, 80, true, vec![vec![0, "xfn_s1n90_g"], vec![18, 13], vec![19, 13], vec![21]]]
                ]
            ),
            concat("xfn_s1n90@4: ", u)
        ],
        vec![
            "s1-neg-nhr-dead-callee-frame-pop",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n91",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n91"],
                            vec![12, 4, 8],
                            vec![9, "xfn_s1n91_g"],
                            vec![12, 4, 16],
                            vec![19, 0],
                            vec![11, 4, 16],
                            vec![21]
                        ]
                    ],
                    vec!["xfn_s1n91_g", 0, 80, true, vec![vec![0, "xfn_s1n91_g"], vec![18, 13], vec![19, 13], vec![21]]]
                ]
            ),
            concat("xfn_s1n91@4: ", u)
        ],
        vec![
            "s1-neg-nhr-lane-no-shift",
            true,
            xav_pol_nhr_lane_dump("xfn_s1n92", vec![vec![2, 11, 5, -36]]),
            concat("xfn_s1n92@9: ", u)
        ],
        vec![
            "s1-neg-nhr-lane-short-shift",
            true,
            xav_pol_nhr_lane_dump("xfn_s1n93", vec![vec![2, 11, 5, -36], vec![34, 11, 24], vec![36, 11, 24]]),
            concat("xfn_s1n93@9: ", u)
        ],
        vec![
            "s1-neg-nhr-lane-setc-cf",
            true,
            xav_pol_nhr_lane_dump("xfn_s1n94", vec![vec![2, 11, 5, -36], vec![34, 11, 32], vec![140, "b", 0]]),
            concat("xfn_s1n94@9: ", u)
        ],
        vec![
            "s1-neg-nhr-lane-other-reg",
            true,
            xav_pol_nhr_lane_dump("xfn_s1n95", vec![vec![2, 11, 5, -36], vec![34, 9, 32], vec![36, 9, 32]]),
            concat("xfn_s1n95@9: ", u)
        ],
        vec![
            "s1-neg-nhr-lane-low-bytes",
            true,
            xav_pol_nhr_lane_dump("xfn_s1n96", vec![vec![142, 5, -24, 0], vec![2, 11, 5, -28], vec![34, 11, 32], vec![36, 11, 32]]),
            concat("xfn_s1n96@10: ", u)
        ],
        vec![
            "s1-neg-nhr-lane-label-between",
            true,
            xav_pol_nhr_lane_dump("xfn_s1n97", vec![vec![2, 11, 5, -36], vec![0, 99], vec![34, 11, 32], vec![36, 11, 32]]),
            concat("xfn_s1n97@9: ", u)
        ],
        vec![
            "s1-neg-nhr-lane-sar-first",
            true,
            xav_pol_nhr_lane_dump("xfn_s1n99", vec![vec![2, 11, 5, -36], vec![36, 11, 32], vec![36, 11, 32]]),
            concat("xfn_s1n99@9: ", u)
        ],
        vec![
            "s1-neg-nhr-lane-xmm-load",
            true,
            xav_pol_nhr_lane_dump("xfn_s1n100", vec![vec![95, 11, 5, -36], vec![34, 11, 32], vec![36, 11, 32]]),
            concat("xfn_s1n100@9: ", u)
        ],
        vec![
            "s1-neg-nhr-lane-label-after-shl",
            true,
            xav_pol_nhr_lane_dump("xfn_s1n101", vec![vec![2, 11, 5, -36], vec![34, 11, 32], vec![0, 98], vec![36, 11, 32]]),
            concat("xfn_s1n101@9: ", u)
        ],
        vec![
            "s1-neg-nhr-lane-jo-after-sar",
            true,
            xav_pol_nhr_lane_dump("xfn_s1n102", vec![vec![2, 11, 5, -36], vec![34, 11, 32], vec![36, 11, 32], vec![5, "o", 99], vec![0, 99]]),
            concat("xfn_s1n102@9: ", u)
        ],
        vec![
            "s1-neg-nhr-lane-cmov-after-shl",
            true,
            xav_pol_nhr_lane_dump("xfn_s1n103", vec![vec![2, 11, 5, -36], vec![34, 11, 32], vec![76, "o", 0, 11], vec![36, 11, 32]]),
            concat("xfn_s1n103@9: ", u)
        ],
        vec![
            "s1-neg-nhr-lane-jcc-before-cmp",
            true,
            xav_pol_nhr_lane_dump("xfn_s1n104", vec![
                vec![2, 11, 5, -36],
                vec![34, 11, 32],
                vec![5, "o", 99],
                vec![10, 11, 0],
                vec![0, 99],
                vec![36, 11, 32]
            ]),
            concat("xfn_s1n104@9: ", u)
        ],
        vec![
            "s1-neg-nhr-lane-adc-before-cmp",
            true,
            xav_pol_nhr_lane_dump("xfn_s1n105", vec![vec![2, 11, 5, -36], vec![34, 11, 32], vec![29, 0, 0], vec![10, 11, 0], vec![36, 11, 32]]),
            concat("xfn_s1n105@9: ", u)
        ]
    ]
}

/// Positive twins of S1-N75..S1-N97: a no-heap-regs function may read stack bytes it rewrote since allocating them (a
/// qword imm, both arms of a join, two dwords, the byte it stored, a 16-byte XMM store) or its own push, and the x64
/// v.extract-mem lane idiom may load past the staged vector when its shl discards every unwritten byte and the flags
/// are rewritten before anything reads them.
// local
fn xav_pol_pos_s1_nhr_dead_cases() -> Vec<Val> {
    vec![
        vec![
            "s1-pos-nhr-dead-slot-rewritten",
            true,
            xav_pol_dump(
                "xfn_s1p13",
                0,
                vec![
                    vec![0, "xfn_s1p13"],
                    vec![18, 13],
                    vec![19, 13],
                    vec![12, 4, 8],
                    vec![142, 4, 0, 8],
                    vec![2, 1, 4, 0],
                    vec![4, 0, 8],
                    vec![11, 4, 8],
                    vec![21]
                ]
            )
        ],
        vec![
            "s1-pos-nhr-dead-slot-both-arms",
            true,
            xav_pol_dump(
                "xfn_s1p14",
                0,
                vec![
                    vec![0, "xfn_s1p14"],
                    vec![18, 13],
                    vec![19, 13],
                    vec![12, 4, 8],
                    vec![28, 7, 7],
                    vec![5, "e", 91],
                    vec![142, 4, 0, 8],
                    vec![7, 92],
                    vec![0, 91],
                    vec![142, 4, 0, 16],
                    vec![0, 92],
                    vec![2, 1, 4, 0],
                    vec![4, 0, 8],
                    vec![11, 4, 8],
                    vec![21]
                ]
            )
        ],
        vec![
            "s1-pos-nhr-dead-slot-two-dwords",
            true,
            xav_pol_dump(
                "xfn_s1p15",
                0,
                vec![
                    vec![0, "xfn_s1p15"],
                    vec![18, 13],
                    vec![19, 13],
                    vec![12, 4, 8],
                    vec![4, 0, 0],
                    vec![136, 4, 0, 0],
                    vec![136, 4, 4, 0],
                    vec![2, 1, 4, 0],
                    vec![11, 4, 8],
                    vec![21]
                ]
            )
        ],
        vec![
            "s1-pos-nhr-dead-slot-byte-roundtrip",
            true,
            xav_pol_dump(
                "xfn_s1p16",
                0,
                vec![
                    vec![0, "xfn_s1p16"],
                    vec![18, 13],
                    vec![19, 13],
                    vec![12, 4, 8],
                    vec![4, 0, 0],
                    vec![39, 4, 0, 0],
                    vec![38, 1, 4, 0],
                    vec![11, 4, 8],
                    vec![21]
                ]
            )
        ],
        vec![
            "s1-pos-nhr-dead-slot-xmm-store",
            true,
            xav_pol_dump(
                "xfn_s1p17",
                0,
                vec![
                    vec![0, "xfn_s1p17"],
                    vec![18, 13],
                    vec![19, 13],
                    vec![12, 4, 16],
                    vec![98, 4, 0, 0],
                    vec![2, 1, 4, 8],
                    vec![4, 0, 8],
                    vec![11, 4, 16],
                    vec![21]
                ]
            )
        ],
        vec![
            "s1-pos-nhr-teardown-rewritten",
            true,
            xav_pol_nhr_td_dump("xfn_s1p18", vec![
                vec![12, 4, 8],
                vec![3, 4, 0, 7],
                vec![2, 1, 4, 0],
                vec![4, 0, 8],
                vec![11, 4, 8],
                vec![19, 5],
                vec![21]
            ])
        ],
        vec![
            "s1-pos-nhr-dead-slot-push-pop",
            true,
            xav_pol_dump(
                "xfn_s1p19",
                0,
                vec![
                    vec![0, "xfn_s1p19"],
                    vec![18, 13],
                    vec![19, 13],
                    vec![18, 7],
                    vec![19, 1],
                    vec![12, 4, 8],
                    vec![11, 4, 8],
                    vec![18, 7],
                    vec![19, 1],
                    vec![4, 0, 8],
                    vec![21]
                ]
            )
        ],
        vec![
            "s1-pos-nhr-lane-i32",
            true,
            xav_pol_nhr_lane_dump("xfn_s1p20", vec![vec![2, 11, 5, -36], vec![34, 11, 32], vec![36, 11, 32]])
        ],
        vec![
            "s1-pos-nhr-lane-i16",
            true,
            xav_pol_nhr_lane_dump("xfn_s1p21", vec![vec![2, 11, 5, -34], vec![34, 11, 48], vec![36, 11, 48]])
        ],
        vec![
            "s1-pos-nhr-lane-u8",
            true,
            xav_pol_nhr_lane_dump("xfn_s1p22", vec![vec![2, 11, 5, -33], vec![34, 11, 56], vec![35, 11, 56]])
        ],
        vec![
            "s1-pos-nhr-lane-cmp-rewrites-flags",
            true,
            xav_pol_nhr_lane_dump("xfn_s1p23", vec![vec![2, 11, 5, -36], vec![34, 11, 32], vec![1, 9, 11], vec![10, 9, 0], vec![36, 11, 32]])
        ]
    ]
}

/// Neon-Rev R189 scope seals: a framed `0x5A5A5A__` push-i binds r12/r13 to its frame only in a mir-nhr function (a
/// header elsewhere, or an invalid sentinel, is refused, never a slot count), and EVERY function may load only stack
/// bytes it wrote since allocating them, never through a SIB or unknown-offset frame address nor above its return
/// address, so no caller harvests a mir-nhr callee's dead r12/r13 save and no callee reads its caller's dead bytes.
// local
fn xav_pol_neg_s1_nhr_scope_cases() -> Vec<Val> {
    let u = "R4 violation: read of stack bytes this frame has not written since allocating them";
    let h = "R4 violation: no-heap-regs frame header push-i ";
    let o = " outside no-heap-regs function";
    vec![
        vec![
            "s1-neg-nhr-hdr-pre-prologue",
            true,
            xav_pol_dump(
                "xfn_s1n106",
                0,
                vec![
                    vec![0, "xfn_s1n106"],
                    vec![4, 0, 0],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1515870722],
                    vec![12, 4, 16],
                    vec![3, 5, -16, 13],
                    vec![2, 0, 5, -16],
                    vec![2, 1, 5, 0],
                    vec![2, 2, 5, 16],
                    vec![1, 6, 13],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "xfn_s1n106@7: R4 violation: read of saved heap-register slot in no-heap-regs function"
        ],
        vec![
            "s1-neg-nhr-hdr-push-pop-prefix",
            true,
            xav_pol_dump(
                "xfn_s1n119",
                0,
                vec![
                    vec![0, "xfn_s1n119"],
                    vec![18, 3],
                    vec![19, 3],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1515870722],
                    vec![12, 4, 16],
                    vec![3, 5, -16, 13],
                    vec![2, 0, 5, -16],
                    vec![2, 1, 5, 0],
                    vec![2, 2, 5, 16],
                    vec![1, 6, 13],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "xfn_s1n119@8: R4 violation: read of saved heap-register slot in no-heap-regs function"
        ],
        vec![
            "s1-neg-nhr-hdr-rsp-prefix",
            true,
            xav_pol_dump(
                "xfn_s1n120",
                0,
                vec![
                    vec![0, "xfn_s1n120"],
                    vec![12, 4, 8],
                    vec![11, 4, 8],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1515870722],
                    vec![12, 4, 16],
                    vec![3, 5, -16, 13],
                    vec![2, 0, 5, -16],
                    vec![2, 1, 5, 0],
                    vec![2, 2, 5, 16],
                    vec![1, 6, 13],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "xfn_s1n120@8: R4 violation: read of saved heap-register slot in no-heap-regs function"
        ],
        vec![
            "s1-neg-nhr-hdr-cold-bridge",
            true,
            xav_pol_dump(
                "xfn_s1n121",
                0,
                vec![
                    vec![0, "xfn_s1n121"],
                    vec![28, 7, 7],
                    vec![5, "ne", 92],
                    vec![4, 0, 7],
                    vec![21],
                    vec![0, 92],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1515870722],
                    vec![12, 4, 16],
                    vec![3, 5, -16, 13],
                    vec![2, 0, 5, -16],
                    vec![2, 1, 5, 0],
                    vec![2, 2, 5, 16],
                    vec![1, 6, 13],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "xfn_s1n121@11: R4 violation: read of saved heap-register slot in no-heap-regs function"
        ],
        vec![
            "s1-neg-nhr-hdr-gc-reframe",
            true,
            xav_pol_dump(
                "xfn_s1n107",
                0,
                vec![
                    vec![0, "xfn_s1n107"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1515870722],
                    vec![12, 4, 16],
                    vec![3, 5, -16, 13],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1],
                    vec![12, 4, 16],
                    vec![2, 0, 5, -16],
                    vec![13, 0, 7],
                    vec![5, "ne", 1],
                    vec![3, 5, -16, 0],
                    vec![4, 7, 0],
                    vec![4, 6, 0],
                    vec![9, "rt_b_cons"],
                    vec![2, 0, 5, -16],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21],
                    vec![0, 1],
                    vec![4, 0, 0],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            concat("xfn_s1n107@3: ", h, "1515870722", o)
        ],
        vec![
            "s1-neg-nhr-hdr-gc-function",
            true,
            xav_pol_dump(
                "xfn_s1n108",
                1,
                vec![
                    vec![0, "xfn_s1n108"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1515870755],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            concat("xfn_s1n108@3: ", h, "1515870755", o)
        ],
        vec![
            "s1-neg-nhr-hdr-invalid-sentinel",
            true,
            xav_pol_dump(
                "xfn_s1n109",
                0,
                vec![
                    vec![0, "xfn_s1n109"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1515870754],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "xfn_s1n109@3: R4 violation: malformed no-heap-regs frame header push-i 1515870754"
        ],
        vec![
            "s1-neg-prologue-count-gc-skips",
            true,
            xav_pol_dump(
                "xfn_s1n118",
                1,
                vec![
                    vec![0, "xfn_s1n118"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 65536],
                    vec![12, 4, 8],
                    vec![4, 7, 0],
                    vec![4, 6, 0],
                    vec![9, "rt_b_cons"],
                    vec![3, 5, -16, 0],
                    vec![4, 7, 0],
                    vec![4, 6, 0],
                    vec![9, "rt_b_cons"],
                    vec![2, 0, 5, -16],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "xfn_s1n118@3: prologue push-i 65536 is no GC slot count (the GC scans only counts below 65536)"
        ],
        vec![
            "s1-neg-dead-callee-r12-gc-caller",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n110_g",
                        0,
                        80,
                        true,
                        vec![vec![0, "xfn_s1n110_g"], vec![18, 12], vec![19, 12], vec![21]]
                    ],
                    vec![
                        "xfn_s1n110",
                        1,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n110"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1],
                            vec![12, 4, 16],
                            vec![4, 0, 0],
                            vec![3, 5, -16, 0],
                            vec![9, "xfn_s1n110_g"],
                            vec![12, 4, 16],
                            vec![2, 0, 4, 0],
                            vec![4, 1, 3735928559],
                            vec![3, 0, 0, 1],
                            vec![4, 7, 0],
                            vec![4, 6, 0],
                            vec![9, "rt_b_cons"],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            ),
            concat("xfn_s1n110@9: ", u)
        ],
        vec![
            "s1-neg-dead-callee-r13-reframe-root",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n111_g",
                        0,
                        80,
                        true,
                        vec![vec![0, "xfn_s1n111_g"], vec![18, 13], vec![19, 13], vec![21]]
                    ],
                    vec![
                        "xfn_s1n111",
                        1,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n111"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1],
                            vec![12, 4, 16],
                            vec![4, 0, 0],
                            vec![3, 5, -16, 0],
                            vec![9, "xfn_s1n111_g"],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 5],
                            vec![12, 4, 48],
                            vec![2, 0, 5, -40],
                            vec![13, 0, 7],
                            vec![5, "ne", 1],
                            vec![4, 1, 0],
                            vec![3, 5, -16, 0],
                            vec![3, 5, -24, 1],
                            vec![3, 5, -32, 1],
                            vec![3, 5, -40, 1],
                            vec![3, 5, -48, 1],
                            vec![4, 7, 0],
                            vec![4, 6, 0],
                            vec![9, "rt_b_cons"],
                            vec![2, 0, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21],
                            vec![0, 1],
                            vec![4, 0, 0],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            ),
            concat("xfn_s1n111@14: ", u)
        ],
        vec![
            "s1-neg-dead-callee-r13-unframed",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n112_g",
                        0,
                        80,
                        true,
                        vec![vec![0, "xfn_s1n112_g"], vec![18, 13], vec![19, 13], vec![21]]
                    ],
                    vec![
                        "xfn_s1n112",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n112"],
                            vec![12, 4, 8],
                            vec![9, "xfn_s1n112_g"],
                            vec![12, 4, 16],
                            vec![2, 0, 4, 0],
                            vec![11, 4, 24],
                            vec![21],
                            vec![20, 1]
                        ]
                    ]
                ]
            ),
            concat("xfn_s1n112@4: ", u)
        ],
        vec![
            "s1-neg-dead-callee-sib-rsp",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n113_g",
                        0,
                        80,
                        true,
                        vec![vec![0, "xfn_s1n113_g"], vec![18, 13], vec![19, 13], vec![21]]
                    ],
                    vec![
                        "xfn_s1n113",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n113"],
                            vec![12, 4, 8],
                            vec![9, "xfn_s1n113_g"],
                            vec![12, 4, 16],
                            vec![4, 1, 0],
                            vec![187, 0, 4, 1],
                            vec![4, 0, 0],
                            vec![11, 4, 24],
                            vec![21],
                            vec![20, 1]
                        ]
                    ]
                ]
            ),
            "xfn_s1n113@5: R4 violation: SIB load through a frame register"
        ],
        vec![
            "s1-neg-dead-callee-unknown-offset",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n114_g",
                        0,
                        80,
                        true,
                        vec![vec![0, "xfn_s1n114_g"], vec![18, 12], vec![19, 12], vec![21]]
                    ],
                    vec![
                        "xfn_s1n114",
                        1,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n114"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1],
                            vec![12, 4, 16],
                            vec![4, 0, 0],
                            vec![3, 5, -16, 0],
                            vec![9, "xfn_s1n114_g"],
                            vec![12, 4, 16],
                            vec![4, 1, 0],
                            vec![14, 9, 4, 0],
                            vec![23, 9, 1],
                            vec![2, 0, 9, 0],
                            vec![4, 7, 0],
                            vec![4, 6, 0],
                            vec![9, "rt_b_cons"],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            ),
            "xfn_s1n114@12: R4 violation: load through a frame address of unknown offset"
        ],
        vec![
            "s1-neg-dead-callee-read-by-next-callee",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n115",
                        1,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n115"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1],
                            vec![12, 4, 8],
                            vec![4, 0, 0],
                            vec![3, 5, -16, 0],
                            vec![9, "xfn_s1n115_g"],
                            vec![12, 4, 16],
                            vec![9, "xfn_s1n115_c"],
                            vec![11, 4, 16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    vec![
                        "xfn_s1n115_g",
                        0,
                        80,
                        true,
                        vec![vec![0, "xfn_s1n115_g"], vec![18, 13], vec![19, 13], vec![21]]
                    ],
                    vec![
                        "xfn_s1n115_c",
                        1,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n115_c"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1],
                            vec![12, 4, 8],
                            vec![4, 0, 0],
                            vec![3, 5, -16, 0],
                            vec![2, 0, 5, 16],
                            vec![4, 0, 0],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            ),
            "xfn_s1n115_c@7: R4 violation: load from the caller's frame above the return address"
        ],
        vec![
            "s1-neg-nhr-hdr-dead-code-no-authority",
            true,
            xav_pol_dump(
                "xfn_s1n116",
                0,
                vec![
                    vec![0, "xfn_s1n116"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![12, 4, 8],
                    vec![4, 12, 1],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21],
                    vec![0, 90],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1515870755],
                    vec![21]
                ]
            ),
            "xfn_s1n116@5: unauthorized write to nursery pointer r12"
        ],
        vec![
            "s1-neg-unframed-load-through-rbp",
            true,
            xav_pol_dump(
                "xfn_s1n117",
                0,
                vec![vec![0, "xfn_s1n117"], vec![2, 0, 5, 16], vec![4, 0, 0], vec![21], vec![20, 1]]
            ),
            "xfn_s1n117@1: R4 violation: load through a frame address of unknown offset"
        ]
    ]
}

/// No-heap-regs frame (header 0x5A5A5A56: r12 slot [rbp-40], r13 slot [rbp-48]) staging a 16-byte vector at [rbp-64],
/// running `mid`, then restoring both slots: the x64 v.extract-mem lane load `(2 11 5 -52)` reads lane 3 and the low
/// dword of the live r13 slot.
// local
fn xav_pol_nhr_lane_slot_dump(fname: String, mid: Vec<Val>) -> Vec<Val> {
    xav_pol_dump(
        fname,
        0,
        append(
            append(
                vec![
                    vec![0, fname],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1515870806],
                    vec![12, 4, 56],
                    vec![3, 5, -40, 12],
                    vec![3, 5, -48, 13],
                    vec![98, 5, -64, 15]
                ],
                mid
            ),
            vec![vec![2, 12, 5, -40], vec![2, 13, 5, -48], vec![4, 0, 7], vec![1, 4, 5], vec![19, 5], vec![21]]
        )
    )
}

/// Lane over-reads into a live r12/r13 save slot: admitted only when the next `shl` discards every slot byte and no
/// flag reader sees the bit it shifts out (xav-amir-nhr-slot-lane-err), as for unwritten bytes.
// local
fn xav_pol_neg_s1_nhr_lane_slot_cases() -> Vec<Val> {
    let m = "@8: R4 violation: read of saved heap-register slot in no-heap-regs function";
    vec![
        vec![
            "s1-neg-nhr-lane-slot-no-shift",
            true,
            xav_pol_nhr_lane_slot_dump("xfn_s1n122", vec![vec![2, 11, 5, -52], vec![4, 11, 0]]),
            concat("xfn_s1n122", m)
        ],
        vec![
            "s1-neg-nhr-lane-slot-short-shift",
            true,
            xav_pol_nhr_lane_slot_dump("xfn_s1n123", vec![vec![2, 11, 5, -52], vec![34, 11, 16], vec![36, 11, 16], vec![4, 0, 0], vec![23, 0, 11]]),
            concat("xfn_s1n123", m)
        ],
        vec![
            "s1-neg-nhr-lane-slot-cf-read",
            true,
            xav_pol_nhr_lane_slot_dump("xfn_s1n124", vec![
                vec![2, 11, 5, -52],
                vec![34, 11, 32],
                vec![5, "b", 99],
                vec![36, 11, 32],
                vec![4, 0, 0],
                vec![23, 0, 11],
                vec![0, 99]
            ]),
            concat("xfn_s1n124", m)
        ]
    ]
}

/// Positive twins: a GC-capable function reads its return address word and its own spill, and a borrowing caller calls
/// mir-nhr callees whose header prologue sits after a hoisted early exit or on a cold path (xav-amir-nhr-pro-hdr).
// local
fn xav_pol_pos_s1_nhr_scope_cases() -> Vec<Val> {
    vec![
        vec![
            "s1-pos-gc-reads-return-address",
            true,
            xav_pol_dump(
                "xfn_s1p24",
                1,
                vec![
                    vec![0, "xfn_s1p24"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1],
                    vec![12, 4, 8],
                    vec![4, 0, 0],
                    vec![3, 5, -16, 0],
                    vec![2, 1, 5, 8],
                    vec![4, 1, 0],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            )
        ],
        vec![
            "s1-pos-gc-reads-own-spill",
            true,
            xav_pol_dump(
                "xfn_s1p25",
                1,
                vec![
                    vec![0, "xfn_s1p25"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1],
                    vec![12, 4, 16],
                    vec![4, 0, 0],
                    vec![3, 5, -16, 0],
                    vec![4, 1, 5],
                    vec![3, 5, -24, 1],
                    vec![2, 2, 5, -24],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            )
        ],
        vec![
            "s1-pos-nhr-hdr-after-early-exit",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1p26",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1p26"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1515870752],
                            vec![12, 4, 8],
                            vec![3, 5, -16, 12],
                            vec![4, 12, 5],
                            vec![9, "xfn_s1p26_g"],
                            vec![2, 12, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    vec![
                        "xfn_s1p26_g",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1p26_g"],
                            vec![28, 7, 7],
                            vec![5, "e", 91],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1515870752],
                            vec![12, 4, 8],
                            vec![3, 5, -16, 12],
                            vec![4, 12, 1],
                            vec![1, 0, 12],
                            vec![2, 12, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21],
                            vec![0, 91],
                            vec![4, 0, 7],
                            vec![21]
                        ]
                    ]
                ]
            )
        ],
        vec![
            "s1-pos-nhr-lane-slot-shifted-out",
            true,
            xav_pol_nhr_lane_slot_dump("xfn_s1p28", vec![vec![2, 11, 5, -52], vec![34, 11, 32], vec![36, 11, 32], vec![4, 0, 0], vec![23, 0, 11]])
        ],
        vec![
            "s1-pos-nhr-hdr-on-cold-path",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1p27",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1p27"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1515870752],
                            vec![12, 4, 8],
                            vec![3, 5, -16, 12],
                            vec![4, 12, 5],
                            vec![9, "xfn_s1p27_g"],
                            vec![2, 12, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    vec![
                        "xfn_s1p27_g",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1p27_g"],
                            vec![28, 7, 7],
                            vec![5, "ne", 92],
                            vec![4, 0, 7],
                            vec![21],
                            vec![0, 92],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1515870752],
                            vec![12, 4, 8],
                            vec![3, 5, -16, 12],
                            vec![4, 12, 3],
                            vec![1, 0, 12],
                            vec![2, 12, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            )
        ]
    ]
}

/// Every case of `cases` twice, its strict flag ignored: in Tier A, and as `<name>-strict` in Tier B (--strict-unpriv).
// local
fn xav_pol_both_tiers(cases: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if cases.is_none() {
        reverse(acc)
    } else {
        let c = head(cases);
        xav_pol_both_tiers(tail(cases), cons(
            vec![concat(nth(0, c), "-strict"), true, nth(2, c), nth(3, c)],
            cons(vec![nth(0, c), None, nth(2, c), nth(3, c)], acc)
        ))
    }
}

/// Body of function `fname` whose balanced `sub rsp; ...; add rsp` prefix (the shape of nhr-pos-shrink-prefix-moves-rsp)
/// plants a `0x5A5A5A23` header and forged r12/r13 words at [entry-16..entry-32), the frame's `[rbp-8]`, `[rbp-16]` and
/// `[rbp-24]` once `push rbp; mov rbp, rsp` runs, followed by `tail`.
// local
fn xav_pol_fphdr_plant_insts(fname: String, tail_2: Vec<Val>) -> Vec<Val> {
    append(
        vec![
            vec![0, fname],
            vec![12, 4, 32],
            vec![4, 0, 3735928559],
            vec![3, 4, 0, 0],
            vec![3, 4, 8, 0],
            vec![4, 0, 1515870755],
            vec![3, 4, 16, 0],
            vec![11, 4, 32],
            vec![18, 5],
            vec![1, 5, 4]
        ],
        tail_2
    )
}

/// Neon-Rev R225 CRIT-1 seals: rt_restore_heap_regs reloads r12/r13 as the `[rbp-8]` word of every frame on the rbp
/// chain names, so no trap may be reached while rbp names this frame but `[rbp-8]` holds a word earlier code left
/// there: after `mov rbp, rsp` until the prologue push-i writes it (Way A plants the word before `push rbp`, Way B
/// between `push rbp` and `mov rbp, rsp`) only a call of a trap, whose return address overwrites the word, may run,
/// and after `mov rsp, rbp` frees it nothing may until `pop rbp` (xav-amir-fp-hdr-err).
// local
fn xav_pol_neg_s1_nhr_fphdr_cases() -> Vec<Val> {
    let v = " R4 violation: call/trap ";
    let bh = " before the prologue push-i writes the frame header [rbp-8]";
    let ah = " after mov rsp, rbp freed the frame header [rbp-8] that rbp still names";
    xav_pol_both_tiers(vec![
        vec![
            "s1-neg-fphdr-way-a-jmp-trap",
            None,
            xav_pol_dump("xfn_s1n125", 0, xav_pol_fphdr_plant_insts("xfn_s1n125", vec![vec![7, "rt_err_type"]])),
            concat("xfn_s1n125@10:", v, "rt_err_type", bh)
        ],
        vec![
            "s1-neg-fphdr-way-a-jcc-trap-gc",
            None,
            xav_pol_dump(
                "xfn_s1n126",
                1,
                xav_pol_fphdr_plant_insts("xfn_s1n126", vec![
                    vec![10, 7, 0],
                    vec![5, "ne", "rt_err_type"],
                    vec![20, 1],
                    vec![12, 4, 8],
                    vec![4, 0, 7],
                    vec![3, 5, -16, 0],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ])
            ),
            concat("xfn_s1n126@11:", v, "rt_err_type", bh)
        ],
        vec![
            "s1-neg-fphdr-way-a-call-trapping-callee",
            None,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n128",
                        0,
                        80,
                        true,
                        xav_pol_fphdr_plant_insts("xfn_s1n128", vec![vec![9, "xfn_s1n128_t"], vec![20, 0], vec![4, 0, 7], vec![1, 4, 5], vec![19, 5], vec![21]])
                    ],
                    vec!["xfn_s1n128_t", 0, 80, true, vec![vec![0, "xfn_s1n128_t"], vec![7, "rt_err_type"]]]
                ]
            ),
            concat("xfn_s1n128@10:", v, "xfn_s1n128_t", bh)
        ],
        vec![
            "s1-neg-fphdr-way-b-jmp-trap",
            None,
            xav_pol_dump(
                "xfn_s1n129",
                0,
                vec![
                    vec![0, "xfn_s1n129"],
                    vec![18, 5],
                    vec![20, 1515870755],
                    vec![4, 0, 3735928559],
                    vec![18, 0],
                    vec![18, 0],
                    vec![11, 4, 24],
                    vec![1, 5, 4],
                    vec![7, "rt_err_type"]
                ]
            ),
            concat("xfn_s1n129@8:", v, "rt_err_type", bh)
        ],
        vec![
            "s1-neg-r387-compact-post-push-sguard",
            None,
            xav_pol_dump(
                "xfn_r387n1",
                0,
                vec![
                    vec![0, "xfn_r387n1"],
                    vec![18, 12],
                    vec![70, 11, 504],
                    vec![22, 4, 11],
                    vec![5, "be", "rt_sb_stack_err"],
                    vec![4, 12, 9],
                    vec![1, 0, 12],
                    vec![19, 12],
                    vec![21]
                ]
            ),
            "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
        ],
        vec![
            "s1-neg-r387-compact-backedge-entry-sguard",
            None,
            xav_pol_dump(
                "xfn_r387n2",
                0,
                vec![
                    vec![0, "xfn_r387n2"],
                    vec![70, 11, 504],
                    vec![22, 4, 11],
                    vec![5, "be", "rt_sb_stack_err"],
                    vec![18, 12],
                    vec![4, 12, 9],
                    vec![10, 7, 0],
                    vec![5, "ne", "xfn_r387n2"],
                    vec![1, 0, 12],
                    vec![19, 12],
                    vec![21]
                ]
            ),
            "MIR stack depth mismatch at merge"
        ],
        vec![
            "s1-neg-r387-compact-calls-entry-sguard-callee",
            None,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_r387n3",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_r387n3"],
                            vec![18, 12],
                            vec![4, 12, 9],
                            vec![9, "xfn_r387n3_c"],
                            vec![19, 12],
                            vec![21]
                        ]
                    ],
                    vec![
                        "xfn_r387n3_c",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_r387n3_c"],
                            vec![70, 11, 504],
                            vec![22, 4, 11],
                            vec![5, "be", "rt_sb_stack_err"],
                            vec![18, 12],
                            vec![4, 12, 9],
                            vec![1, 0, 12],
                            vec![19, 12],
                            vec![21]
                        ]
                    ]
                ]
            ),
            "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
        ],
        vec![
            "s1-neg-r387-compact-selfrec-entry-sguard",
            None,
            xav_pol_dump(
                "xfn_r387n4",
                0,
                vec![
                    vec![0, "xfn_r387n4"],
                    vec![70, 11, 504],
                    vec![22, 4, 11],
                    vec![5, "be", "rt_sb_stack_err"],
                    vec![18, 12],
                    vec![4, 12, 9],
                    vec![9, "xfn_r387n4"],
                    vec![1, 0, 12],
                    vec![19, 12],
                    vec![21]
                ]
            ),
            "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
        ],
        vec![
            "s1-neg-fphdr-way-b-jcc-trap-gc",
            None,
            xav_pol_dump(
                "xfn_s1n130",
                1,
                vec![
                    vec![0, "xfn_s1n130"],
                    vec![18, 5],
                    vec![20, 1515870755],
                    vec![4, 0, 3735928559],
                    vec![18, 0],
                    vec![18, 0],
                    vec![11, 4, 24],
                    vec![1, 5, 4],
                    vec![10, 7, 0],
                    vec![5, "ne", "rt_err_type"],
                    vec![20, 1],
                    vec![12, 4, 8],
                    vec![4, 0, 7],
                    vec![3, 5, -16, 0],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            concat("xfn_s1n130@9:", v, "rt_err_type", bh)
        ],
        vec![
            "s1-neg-fphdr-epilogue-jmp-trap",
            None,
            xav_pol_dump(
                "xfn_s1n132",
                0,
                vec![
                    vec![0, "xfn_s1n132"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![1, 4, 5],
                    vec![20, 1515870755],
                    vec![4, 0, 3735928559],
                    vec![18, 0],
                    vec![18, 0],
                    vec![7, "rt_err_type"]
                ]
            ),
            concat("xfn_s1n132@9:", v, "rt_err_type", ah)
        ],
        vec![
            "s1-neg-fphdr-epilogue-call-trap-gc",
            None,
            xav_pol_dump(
                "xfn_s1n133",
                1,
                vec![
                    vec![0, "xfn_s1n133"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1],
                    vec![12, 4, 8],
                    vec![4, 0, 7],
                    vec![3, 5, -16, 0],
                    vec![1, 4, 5],
                    vec![20, 1515870755],
                    vec![4, 0, 3735928559],
                    vec![18, 0],
                    vec![18, 0],
                    vec![9, "rt_err_type"]
                ]
            ),
            concat("xfn_s1n133@12:", v, "rt_err_type", ah)
        ],
        vec![
            "s1-neg-fphdr-epilogue-sub-store-jcc",
            None,
            xav_pol_dump(
                "xfn_s1n134",
                0,
                vec![
                    vec![0, "xfn_s1n134"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![1, 4, 5],
                    vec![12, 4, 24],
                    vec![4, 0, 1515870755],
                    vec![3, 4, 16, 0],
                    vec![4, 0, 3735928559],
                    vec![3, 4, 8, 0],
                    vec![3, 4, 0, 0],
                    vec![10, 7, 0],
                    vec![5, "ne", "rt_err_type"],
                    vec![11, 4, 24],
                    vec![19, 5],
                    vec![4, 0, 7],
                    vec![21]
                ]
            ),
            concat("xfn_s1n134@12:", v, "rt_err_type", ah)
        ],
        vec![
            "s1-neg-fphdr-epilogue-reframe-trap",
            None,
            xav_pol_dump(
                "xfn_s1n135",
                0,
                vec![
                    vec![0, "xfn_s1n135"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![1, 4, 5],
                    vec![20, 1515870755],
                    vec![4, 0, 3735928559],
                    vec![18, 0],
                    vec![18, 0],
                    vec![11, 4, 24],
                    vec![1, 5, 4],
                    vec![7, "rt_err_type"]
                ]
            ),
            concat("xfn_s1n135@11:", v, "rt_err_type", bh)
        ],
        vec![
            "s1-neg-fphdr-epilogue-join-trap",
            None,
            xav_pol_dump(
                "xfn_s1n136",
                0,
                vec![
                    vec![0, "xfn_s1n136"],
                    vec![18, 5],
                    vec![13, 7, 7],
                    vec![5, "ne", 96],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![0, 96],
                    vec![13, 6, 7],
                    vec![5, "ne", "rt_err_type"],
                    vec![19, 5],
                    vec![4, 0, 7],
                    vec![21]
                ]
            ),
            concat("xfn_s1n136@10:", v, "rt_err_type", ah)
        ]
    ], None)
}

/// Neon-Rev R225 HIGH-1 seals: a flag-only cmp/test (op 10, 13, 22, 28) of r12 or r13 in a mir-nhr function steps
/// through xav-amir-nhr-read-err instead of the xav-amir-exec-blk fast path (xav-amir-nhr-flag-read-p).
// local
fn xav_pol_neg_s1_nhr_cmp_cases() -> Vec<Val> {
    let r12 = " R4 violation: read of unsaved/uninitialized heap reg r12";
    let r13 = " R4 violation: read of unsaved/uninitialized heap reg r13";
    xav_pol_both_tiers(vec![
        vec![
            "s1-neg-nhr-cmp-test-r13-oracle",
            None,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_s1n137",
                        2,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n137"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 2],
                            vec![12, 4, 24],
                            vec![4, 0, 7],
                            vec![3, 5, -16, 0],
                            vec![3, 5, -24, 0],
                            vec![9, "xfn_s1n137_leak"],
                            vec![3, 5, -16, 0],
                            vec![4, 7, 7],
                            vec![4, 6, 7],
                            vec![9, "rt_b_cons"],
                            vec![2, 0, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    vec![
                        "xfn_s1n137_leak",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_s1n137_leak"],
                            vec![4, 9, 0],
                            vec![4, 10, 1],
                            vec![0, 9500],
                            vec![28, 13, 10],
                            vec![5, "e", 9501],
                            vec![25, 9, 10],
                            vec![0, 9501],
                            vec![23, 10, 10],
                            vec![5, "ne", 9500],
                            vec![1, 0, 9],
                            vec![13, 0, 7],
                            vec![5, "ne", "rt_err_type"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1515870722],
                            vec![12, 4, 8],
                            vec![3, 5, -16, 13],
                            vec![4, 13, 0],
                            vec![2, 13, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            ),
            concat("xfn_s1n137_leak@4:", r13)
        ],
        vec![
            "s1-neg-nhr-cmp-r12-before-save-setcc",
            None,
            xav_pol_dump(
                "xfn_s1n138",
                0,
                vec![
                    vec![0, "xfn_s1n138"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1515870752],
                    vec![12, 4, 8],
                    vec![22, 6, 12],
                    vec![140, "l", 0],
                    vec![141, 0],
                    vec![3, 5, -16, 12],
                    vec![4, 12, 1],
                    vec![2, 12, 5, -16],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            concat("xfn_s1n138@5:", r12)
        ],
        vec![
            "s1-neg-nhr-cmp-imm-r12-prefix",
            None,
            xav_pol_dump(
                "xfn_s1n139",
                0,
                vec![
                    vec![0, "xfn_s1n139"],
                    vec![10, 12, 0],
                    vec![5, "ge", 9400],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1515870752],
                    vec![12, 4, 8],
                    vec![3, 5, -16, 12],
                    vec![4, 12, 1],
                    vec![2, 12, 5, -16],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21],
                    vec![0, 9400],
                    vec![4, 0, 7],
                    vec![21]
                ]
            ),
            concat("xfn_s1n139@1:", r12)
        ],
        vec![
            "s1-neg-nhr-test-imm-r13-saved-unwritten",
            None,
            xav_pol_dump(
                "xfn_s1n140",
                0,
                vec![
                    vec![0, "xfn_s1n140"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1515870722],
                    vec![12, 4, 8],
                    vec![3, 5, -16, 13],
                    vec![13, 13, 1],
                    vec![5, "e", 9401],
                    vec![4, 13, 1],
                    vec![0, 9401],
                    vec![2, 13, 5, -16],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![4, 0, 7],
                    vec![21]
                ]
            ),
            concat("xfn_s1n140@6:", r13)
        ],
        vec![
            "s1-neg-nhr-cmp-r13-rsi-prefix",
            None,
            xav_pol_dump(
                "xfn_s1n141",
                0,
                vec![
                    vec![0, "xfn_s1n141"],
                    vec![22, 13, 6],
                    vec![5, "ge", 9400],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1515870722],
                    vec![12, 4, 8],
                    vec![3, 5, -16, 13],
                    vec![4, 13, 1],
                    vec![2, 13, 5, -16],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21],
                    vec![0, 9400],
                    vec![4, 0, 7],
                    vec![21]
                ]
            ),
            concat("xfn_s1n141@1:", r13)
        ]
    ], xav_pol_neg_l1_l2_cases())
}

/// Build an unprivileged AIR-bound x86-64 MIR dump with one function `fname` and instruction list `insts`.
// local
fn xav_pol_air_bound_dump(fname: String, insts: Vec<Val>) -> Vec<Val> {
    vec![
        sym("xa-air-mir-dump-v2"),
        "l2-neg",
        None,
        vec![
            sym("air-module"),
            sym("m"),
            vec![
                sym("func"),
                string_to_symbol(fname),
                vec![vec![sym("a"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs")],
                vec![sym("block"), sym("b0"), vec![vec![sym("a"), sym("val")]], vec![sym("ret"), sym("a")]]
            ]
        ],
        vec![vec![fname, 0, 16, true, insts, None, vec![sym("ev"), 1]]]
    ]
}

/// L1-Opus (x86-64 r12 nursery headroom) and L2-Opus (D4a privileged ops in unprivileged AIR-bound MIR in default mode).
// local
fn xav_pol_neg_l1_l2_cases() -> Vec<Val> {
    append(xav_pol_both_tiers(vec![
        vec![
            "l1-neg-x64-r12-del-limit-check",
            None,
            xav_pol_dump(
                "xfn_l1n1",
                0,
                vec![
                    vec![0, "xfn_l1n1"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![12, 4, 8],
                    vec![1, 0, 12],
                    vec![11, 12, 16],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "xfn_l1n1@6: unauthorized write to nursery pointer r12"
        ],
        vec![
            "l1-neg-x64-r12-over-bump",
            None,
            xav_pol_dump(
                "xfn_l1n2",
                0,
                vec![
                    vec![0, "xfn_l1n2"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![12, 4, 8],
                    vec![14, 11, 12, 16],
                    vec![22, 11, 13],
                    vec![5, "a", 9510],
                    vec![1, 0, 12],
                    vec![11, 12, 24],
                    vec![0, 9510],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "xfn_l1n2@9: unauthorized write to nursery pointer r12"
        ],
        vec![
            "l1-neg-x64-r12-under-rt-alloc",
            None,
            xav_pol_dump(
                "xfn_l1n3",
                0,
                vec![
                    vec![0, "xfn_l1n3"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![12, 4, 8],
                    vec![14, 11, 12, 48],
                    vec![22, 11, 13],
                    vec![5, "a", 9520],
                    vec![1, 0, 12],
                    vec![11, 12, 16],
                    vec![0, 9521],
                    vec![1, 0, 12],
                    vec![11, 12, 32],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21],
                    vec![0, 9520],
                    vec![4, 7, 24],
                    vec![9, "rt_alloc"],
                    vec![14, 12, 0, 16],
                    vec![7, 9521]
                ]
            ),
            "xfn_l1n3@12: unauthorized write to nursery pointer r12"
        ],
        vec![
            "l1-neg-x64-r12-under-rt-alloc-rewind",
            None,
            xav_pol_dump(
                "xfn_l1n4",
                0,
                vec![
                    vec![0, "xfn_l1n4"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![12, 4, 8],
                    vec![4, 7, 16],
                    vec![9, "rt_alloc"],
                    vec![14, 12, 0, 24],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "xfn_l1n4@7: unauthorized write to nursery pointer r12"
        ],
        vec![
            "l1-neg-x64-r12-mov-unchecked",
            None,
            xav_pol_dump(
                "xfn_l1n5",
                0,
                vec![
                    vec![0, "xfn_l1n5"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![12, 4, 8],
                    vec![14, 11, 12, 16],
                    vec![1, 0, 12],
                    vec![1, 12, 11],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "xfn_l1n5@7: unauthorized write to nursery pointer r12"
        ],
        vec![
            "l1-neg-x64-r12-large-rt-alloc-g2",
            None,
            xav_pol_dump(
                "xfn_l1n6",
                0,
                vec![
                    vec![0, "xfn_l1n6"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![12, 4, 8],
                    vec![4, 7, 1048576],
                    vec![9, "rt_alloc"],
                    vec![14, 12, 0, 8],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "xfn_l1n6@7: unauthorized write to nursery pointer r12"
        ],
        vec![
            "l1-neg-x64-r12-large-rt-alloc-g3",
            None,
            xav_pol_dump(
                "xfn_l1n7",
                0,
                vec![
                    vec![0, "xfn_l1n7"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![12, 4, 8],
                    vec![4, 7, 1048576],
                    vec![9, "rt_alloc"],
                    vec![14, 12, 0, 8],
                    vec![11, 12, 1048568],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "xfn_l1n7@7: unauthorized write to nursery pointer r12"
        ]
    ], None), append(vec![
        vec![
            "l2-neg-x64-unpriv-air-in",
            None,
            xav_pol_air_bound_dump("xfn_l2n1", vec![vec![0, "xfn_l2n1"], vec![227], vec![4, 0, 7], vec![21]]),
            "xfn_l2n1@1: forbidden privileged ISA op in unprivileged AIR-bound MIR: 227"
        ],
        vec![
            "l2-neg-x64-unpriv-air-wrmsr",
            None,
            xav_pol_air_bound_dump("xfn_l2n2", vec![vec![0, "xfn_l2n2"], vec![234], vec![4, 0, 7], vec![21]]),
            "xfn_l2n2@1: forbidden privileged ISA op in unprivileged AIR-bound MIR: 234"
        ],
        vec![
            "l2-neg-x64-unpriv-air-hlt-dead",
            None,
            xav_pol_air_bound_dump("xfn_l2n3", vec![vec![0, "xfn_l2n3"], vec![4, 0, 7], vec![21], vec![237]]),
            "xfn_l2n3@3: forbidden privileged ISA op in unprivileged AIR-bound MIR: 237"
        ],
        vec![
            "t2-neg-x64-raw-mv-tail-rt",
            None,
            vec![
                sym("xa-air-mir-dump-v2"),
                "m4b",
                None,
                vec![
                    sym("air-module"),
                    "m",
                    vec![
                        sym("func"),
                        "f_bad_mv",
                        vec![vec![sym("x"), sym("val")], vec![sym("y"), sym("val")]],
                        sym("->"),
                        vec![sym("val"), sym("val")],
                        vec![sym("attrs"), vec![sym("conv"), sym("raw-mv")]],
                        vec![sym("block"), sym("entry"), None, vec![sym("ret"), sym("x"), sym("y")]]
                    ],
                    vec![
                        sym("func"),
                        "caller",
                        vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
                        sym("->"),
                        vec![sym("val")],
                        vec![
                            sym("block"),
                            sym("entry"),
                            None,
                            vec![
                                sym("="),
                                vec![vec![sym("r0"), sym("val")], vec![sym("r1"), sym("val")]],
                                vec![sym("call"), vec![sym("sym"), sym("f_bad_mv")], sym("a"), sym("b")],
                                vec![
                                    sym("attr"),
                                    sym("abi"),
                                    vec![
                                        vec![sym("raw-mv")],
                                        vec![sym("params"), sym("val"), sym("val")],
                                        vec![sym("rets"), sym("val"), sym("val")]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), sym("r1")]
                        ]
                    ]
                ],
                vec![
                    vec![
                        "xfn_f_bad_mv",
                        0,
                        0,
                        0,
                        vec![vec![0, "xfn_f_bad_mv"], vec![7, "rt_add2"]],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![sym("air-fn"), "f_bad_mv"],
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
                        "xfn_caller",
                        0,
                        0,
                        0,
                        vec![
                            vec![0, "xfn_caller"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![9, "xfn_f_bad_mv"],
                            vec![1, 0, 2],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![sym("air-fn"), "caller"],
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
            "xfn_caller@9: call-clobbered register passed in rax to <return>"
        ],
        vec![
            "t2-neg-x64-raw-mv-tail-op8",
            None,
            vec![
                sym("xa-air-mir-dump-v2"),
                "m4b",
                None,
                vec![
                    sym("air-module"),
                    "m",
                    vec![
                        sym("func"),
                        "f_sv",
                        vec![vec![sym("x"), sym("val")], vec![sym("y"), sym("val")]],
                        sym("->"),
                        vec![sym("val")],
                        vec![sym("block"), sym("entry"), None, vec![sym("ret"), sym("x")]]
                    ],
                    vec![
                        sym("func"),
                        "f_bad_mv",
                        vec![vec![sym("x"), sym("val")], vec![sym("y"), sym("val")]],
                        sym("->"),
                        vec![sym("val"), sym("val")],
                        vec![sym("attrs"), vec![sym("conv"), sym("raw-mv")]],
                        vec![sym("block"), sym("entry"), None, vec![sym("ret"), sym("x"), sym("y")]]
                    ],
                    vec![
                        sym("func"),
                        "caller",
                        vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
                        sym("->"),
                        vec![sym("val")],
                        vec![
                            sym("block"),
                            sym("entry"),
                            None,
                            vec![
                                sym("="),
                                vec![vec![sym("r0"), sym("val")], vec![sym("r1"), sym("val")]],
                                vec![sym("call"), vec![sym("sym"), sym("f_bad_mv")], sym("a"), sym("b")],
                                vec![
                                    sym("attr"),
                                    sym("abi"),
                                    vec![
                                        vec![sym("raw-mv")],
                                        vec![sym("params"), sym("val"), sym("val")],
                                        vec![sym("rets"), sym("val"), sym("val")]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), sym("r1")]
                        ]
                    ]
                ],
                vec![
                    vec![
                        "xfn_f_sv",
                        0,
                        0,
                        0,
                        vec![
                            vec![0, "xfn_f_sv"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![9, "rt_add2"],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![sym("air-fn"), "f_sv"],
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
                        "xfn_f_bad_mv",
                        0,
                        0,
                        0,
                        vec![vec![0, "xfn_f_bad_mv"], vec![8, "xfn_f_sv"]],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![sym("air-fn"), "f_bad_mv"],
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
                        "xfn_caller",
                        0,
                        0,
                        0,
                        vec![
                            vec![0, "xfn_caller"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![9, "xfn_f_bad_mv"],
                            vec![1, 0, 2],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![sym("air-fn"), "caller"],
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
            "xfn_caller@9: call-clobbered register passed in rax to <return>"
        ]
    ], xav_pol_neg_t2_rmv_cases()))
}

/// Tier-2 x86-64 raw-mv indirect tail-jump (T05) and copied gs:[0] TC mv-count/mv-roots write negatives.
// local
fn xav_pol_neg_t2_rmv_cases() -> Vec<Val> {
    append(vec![
        vec![
            "t2-neg-x64-raw-mv-tail-op60",
            None,
            vec![
                sym("xa-air-mir-dump-v2"),
                "m4b",
                None,
                vec![
                    sym("air-module"),
                    "m",
                    vec![
                        sym("func"),
                        "f_bad_mv",
                        vec![vec![sym("x"), sym("val")], vec![sym("y"), sym("val")]],
                        sym("->"),
                        vec![sym("val"), sym("val")],
                        vec![sym("attrs"), vec![sym("conv"), sym("raw-mv")]],
                        vec![sym("block"), sym("entry"), None, vec![sym("ret"), sym("x"), sym("y")]]
                    ],
                    vec![
                        sym("func"),
                        "sv",
                        vec![vec![sym("a"), sym("val")]],
                        sym("->"),
                        vec![sym("val")],
                        vec![sym("block"), sym("entry"), None, vec![sym("ret"), sym("a")]]
                    ],
                    vec![
                        sym("func"),
                        "caller",
                        vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
                        sym("->"),
                        vec![sym("val")],
                        vec![
                            sym("block"),
                            sym("entry"),
                            None,
                            vec![
                                sym("="),
                                vec![vec![sym("r0"), sym("val")], vec![sym("r1"), sym("val")]],
                                vec![sym("call"), vec![sym("sym"), sym("f_bad_mv")], sym("a"), sym("b")],
                                vec![
                                    sym("attr"),
                                    sym("abi"),
                                    vec![
                                        vec![sym("raw-mv")],
                                        vec![sym("params"), sym("val"), sym("val")],
                                        vec![sym("rets"), sym("val"), sym("val")]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), sym("r1")]
                        ]
                    ]
                ],
                vec![
                    vec![
                        "xfn_f_bad_mv",
                        0,
                        0,
                        0,
                        vec![vec![0, "xfn_f_bad_mv"], vec![4, 10, 7], vec![15, 11, "xfn_sv"], vec![60, 11]],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![sym("air-fn"), "f_bad_mv"],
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
                        "xfn_sv",
                        0,
                        0,
                        0,
                        vec![vec![0, "xfn_sv"], vec![1, 0, 7], vec![21]],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![sym("air-fn"), "sv"],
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
                        "xfn_caller",
                        0,
                        0,
                        0,
                        vec![
                            vec![0, "xfn_caller"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![9, "xfn_f_bad_mv"],
                            vec![1, 0, 2],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![sym("air-fn"), "caller"],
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
            "xfn_caller@9: call-clobbered register passed in rax to <return>"
        ],
        vec![
            "t2-neg-x64-raw-mv-tc216-gs0-copy",
            None,
            vec![
                sym("xa-air-mir-dump-v2"),
                "m4b",
                None,
                vec![
                    sym("air-module"),
                    "m",
                    vec![
                        sym("func"),
                        "xfn_mv",
                        vec![vec![sym("a"), sym("val")]],
                        sym("->"),
                        vec![sym("val"), sym("val")],
                        vec![sym("attrs"), sym("closed-world"), sym("raw-mv")],
                        vec![
                            sym("block"),
                            sym("b0"),
                            vec![vec![sym("a"), sym("val")]],
                            vec![sym("ret"), sym("a"), sym("a")]
                        ]
                    ]
                ],
                vec![
                    vec![
                        "xfn_mv",
                        0,
                        16,
                        true,
                        vec![
                            vec![0, "xfn_mv"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 16],
                            vec![70, 1, 0],
                            vec![3, 1, 216, 0],
                            vec![4, 0, 7],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![
                                sym("tier2-v1"),
                                vec![
                                    sym("sig"),
                                    vec![sym("params"), sym("val")],
                                    vec![sym("rets"), sym("val"), sym("val")],
                                    vec![sym("raw-mv")]
                                ],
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
            "xfn_mv@6: raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263) through gs:[0]"
        ],
        vec![
            "t2-neg-x64-raw-mv-tc240-gs0-copy",
            None,
            vec![
                sym("xa-air-mir-dump-v2"),
                "m4b",
                None,
                vec![
                    sym("air-module"),
                    "m",
                    vec![
                        sym("func"),
                        "xfn_mv",
                        vec![vec![sym("a"), sym("val")]],
                        sym("->"),
                        vec![sym("val"), sym("val")],
                        vec![sym("attrs"), sym("closed-world"), sym("raw-mv")],
                        vec![
                            sym("block"),
                            sym("b0"),
                            vec![vec![sym("a"), sym("val")]],
                            vec![sym("ret"), sym("a"), sym("a")]
                        ]
                    ]
                ],
                vec![
                    vec![
                        "xfn_mv",
                        0,
                        16,
                        true,
                        vec![
                            vec![0, "xfn_mv"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 16],
                            vec![70, 1, 0],
                            vec![3, 1, 240, 0],
                            vec![4, 0, 7],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![
                                sym("tier2-v1"),
                                vec![
                                    sym("sig"),
                                    vec![sym("params"), sym("val")],
                                    vec![sym("rets"), sym("val"), sym("val")],
                                    vec![sym("raw-mv")]
                                ],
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
            "xfn_mv@6: raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263) through gs:[0]"
        ]
    ], append(
        xav_pol_neg_bsx_fpx_cases(),
        append(
            xav_pol_neg_t2_wrs_zgrd_cases(),
            append(
                xav_t2_neg_r1074_loop_phi_cases(),
                append(
                    xav_pol_neg_bsx_nz_prespill_cases(),
                    append(xav_pol_neg_fx_flag_slot_cases(), xav_pol_neg_fxret_adr_cases())
                )
            )
        )
    ))
}

/// Negative controls for raw-mv `rt_x64_wr_slow`/`$f64` clobber seeding and `xav-zero-guard-shape` flag/cc bounds.
// local
fn xav_pol_neg_t2_wrs_zgrd_cases() -> Vec<Val> {
    vec![
        vec![
            "t2-neg-x64-raw-mv-wr-slow-clobbers-r11",
            None,
            vec![
                sym("xa-air-mir-dump-v2"),
                "m4b",
                None,
                vec![
                    sym("air-module"),
                    "m",
                    vec![
                        sym("func"),
                        "f_wrs_bad",
                        vec![vec![sym("x"), sym("val")], vec![sym("y"), sym("val")]],
                        sym("->"),
                        vec![sym("val"), sym("val")],
                        vec![sym("attrs"), vec![sym("conv"), sym("raw-mv")]],
                        vec![sym("block"), sym("entry"), None, vec![sym("ret"), sym("x"), sym("y")]]
                    ],
                    vec![
                        sym("func"),
                        "caller",
                        vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
                        sym("->"),
                        vec![sym("val")],
                        vec![
                            sym("block"),
                            sym("entry"),
                            None,
                            vec![
                                sym("="),
                                vec![vec![sym("r0"), sym("val")], vec![sym("r1"), sym("val")]],
                                vec![sym("call"), vec![sym("sym"), sym("f_wrs_bad")], sym("a"), sym("b")],
                                vec![
                                    sym("attr"),
                                    sym("abi"),
                                    vec![
                                        vec![sym("raw-mv")],
                                        vec![sym("params"), sym("val"), sym("val")],
                                        vec![sym("rets"), sym("val"), sym("val")]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), sym("r1")]
                        ]
                    ]
                ],
                vec![
                    vec![
                        "xfn_f_wrs_bad",
                        0,
                        0,
                        0,
                        vec![
                            vec![0, "xfn_f_wrs_bad"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![4, 11, 0],
                            vec![1, 10, 7],
                            vec![9, "rt_x64_wr_slow"],
                            vec![1, 0, 7],
                            vec![1, 2, 11],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![sym("air-fn"), "f_wrs_bad"],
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
                        "xfn_caller",
                        0,
                        0,
                        0,
                        vec![
                            vec![0, "xfn_caller"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![9, "xfn_f_wrs_bad"],
                            vec![1, 0, 2],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![sym("air-fn"), "caller"],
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
            "xfn_caller@9: call-clobbered register passed in rax to <return>"
        ],
        vec![
            "t2-neg-x64-raw-mv-f64-clobbers-rax",
            None,
            vec![
                sym("xa-air-mir-dump-v2"),
                "m4b",
                None,
                vec![
                    sym("air-module"),
                    "m",
                    vec![
                        sym("func"),
                        "f_dbl$f64",
                        vec![vec![sym("x"), sym("f64")]],
                        sym("->"),
                        vec![sym("f64")],
                        vec![sym("block"), sym("entry"), None, vec![sym("ret"), sym("x")]]
                    ],
                    vec![
                        sym("func"),
                        "caller",
                        vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
                        sym("->"),
                        vec![sym("val")],
                        vec![
                            sym("block"),
                            sym("entry"),
                            None,
                            vec![
                                sym("="),
                                vec![vec![sym("r0"), sym("val")], vec![sym("r1"), sym("val")]],
                                vec![sym("call"), vec![sym("sym"), sym("f_rmv_f64")], sym("a"), sym("b")],
                                vec![
                                    sym("attr"),
                                    sym("abi"),
                                    vec![
                                        vec![sym("raw-mv")],
                                        vec![sym("params"), sym("val"), sym("val")],
                                        vec![sym("rets"), sym("val"), sym("val")]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), sym("r1")]
                        ]
                    ],
                    vec![
                        sym("func"),
                        "f_rmv_f64",
                        vec![vec![sym("x"), sym("val")], vec![sym("y"), sym("val")]],
                        sym("->"),
                        vec![sym("val"), sym("val")],
                        vec![sym("attrs"), vec![sym("conv"), sym("raw-mv")]],
                        vec![sym("block"), sym("entry"), None, vec![sym("ret"), sym("x"), sym("y")]]
                    ]
                ],
                vec![
                    vec![
                        "xfn_f_dbl$f64",
                        0,
                        0,
                        0,
                        vec![vec![0, "xfn_f_dbl$f64"], vec![168, 0, 0], vec![21]],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![sym("air-fn"), "f_dbl$f64"],
                            vec![
                                sym("tier2-v1"),
                                vec![sym("sig"), vec![sym("params"), sym("f64")], vec![sym("rets"), sym("f64")], sym("legacy")],
                                vec![sym("layout"), vec![0, sym("f64"), sym("fp"), sym("xmm0")]],
                                0,
                                0,
                                vec![sym("entry-copy"), 0, 0],
                                vec![sym("calls")]
                            ]
                        ]
                    ],
                    vec![
                        "xfn_caller",
                        0,
                        0,
                        0,
                        vec![
                            vec![0, "xfn_caller"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![9, "xfn_f_rmv_f64"],
                            vec![1, 0, 2],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![sym("air-fn"), "caller"],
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
                        "xfn_f_rmv_f64",
                        0,
                        0,
                        0,
                        vec![
                            vec![0, "xfn_f_rmv_f64"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![9, "xfn_f_dbl$f64"],
                            vec![4, 2, 0],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![sym("air-fn"), "f_rmv_f64"],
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
                    ]
                ]
            ],
            "xfn_caller@9: call-clobbered register passed in rax to <return>"
        ],
        vec![
            "zgrd-neg-and-rr-ucomisd-clobbers-flags",
            None,
            xav_pol_dump(
                "xfn_zgn1",
                1,
                vec![
                    vec![0, "xfn_zgn1"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1],
                    vec![20, 7],
                    vec![4, 2, 1],
                    vec![4, 1, 3],
                    vec![26, 2, 1],
                    vec![91, 0, 1],
                    vec![5, "e", 9610],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21],
                    vec![0, 9610],
                    vec![3, 5, -16, 2],
                    vec![4, 7, 16],
                    vec![9, "rt_alloc"],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "xfn_zgn1@17: R1 violation: raw/uninit value live in GC-root slot"
        ],
        vec![
            "zgrd-neg-setg-movzx-jge-wrong-cc",
            None,
            xav_pol_dump(
                "xfn_zgn2",
                1,
                vec![
                    vec![0, "xfn_zgn2"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1],
                    vec![20, 7],
                    vec![1, 1, 7],
                    vec![28, 1, 1],
                    vec![140, "g", 1],
                    vec![141, 1],
                    vec![5, "ge", 9611],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21],
                    vec![0, 9611],
                    vec![3, 5, -16, 1],
                    vec![4, 7, 16],
                    vec![9, "rt_alloc"],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "xfn_zgn2@17: R1 violation: raw/uninit value live in GC-root slot"
        ]
    ]
}

/// Negative regressions for bsf/bsr+cmove call-clobber hygiene and MIR-level FMA3/F16C (215/216/225/226) guards.
// local
fn xav_pol_neg_bsx_fpx_cases() -> Vec<Val> {
    let cal = vec!["xfn_bsxc_h", 0, 0, true, vec![vec![0, "xfn_bsxc_h"], vec![4, 0, 7], vec![21]]];
    vec![
        vec![
            "bsx-neg-clob-bsr-cmovne-rsi",
            None,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_bsxc_n1",
                        0,
                        0,
                        true,
                        vec![
                            vec![0, "xfn_bsxc_n1"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![9, "xfn_bsxc_h"],
                            vec![4, 7, 24],
                            vec![4, 11, 127],
                            vec![139, 6, 7],
                            vec![76, "ne", 6, 11],
                            vec![34, 6, 3],
                            vec![1, 7, 0],
                            vec![9, "rt_b_vec_ref"],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    cal
                ]
            ),
            "xfn_bsxc_n1@12: call-clobbered register passed in rsi to rt_b_vec_ref"
        ],
        vec![
            "bsx-neg-clob-bsr-dead-src",
            None,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_bsxc_n2",
                        0,
                        0,
                        true,
                        vec![
                            vec![0, "xfn_bsxc_n2"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![9, "xfn_bsxc_h"],
                            vec![4, 11, 127],
                            vec![139, 6, 2],
                            vec![76, "e", 6, 11],
                            vec![34, 6, 3],
                            vec![1, 7, 0],
                            vec![9, "rt_b_vec_ref"],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    cal
                ]
            ),
            "xfn_bsxc_n2@11: call-clobbered register passed in rsi to rt_b_vec_ref"
        ],
        vec![
            "bsx-neg-clob-bsr-dead-cmov-src",
            None,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_bsxc_n3",
                        0,
                        0,
                        true,
                        vec![
                            vec![0, "xfn_bsxc_n3"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![9, "xfn_bsxc_h"],
                            vec![4, 7, 24],
                            vec![139, 6, 7],
                            vec![76, "e", 6, 1],
                            vec![34, 6, 3],
                            vec![1, 7, 0],
                            vec![9, "rt_b_vec_ref"],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    cal
                ]
            ),
            "xfn_bsxc_n3@11: call-clobbered register passed in rsi to rt_b_vec_ref"
        ],
        vec![
            "bsx-neg-clob-bsr-self-src",
            None,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_bsxc_n4",
                        0,
                        0,
                        true,
                        vec![
                            vec![0, "xfn_bsxc_n4"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![9, "xfn_bsxc_h"],
                            vec![4, 11, 127],
                            vec![139, 6, 6],
                            vec![76, "e", 6, 11],
                            vec![34, 6, 3],
                            vec![1, 7, 0],
                            vec![9, "rt_b_vec_ref"],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    cal
                ]
            ),
            "xfn_bsxc_n4@11: call-clobbered register passed in rsi to rt_b_vec_ref"
        ],
        vec![
            "fpx-neg-unguarded-f16c",
            None,
            xav_pol_dump("xfn_fpx_n1", 0, vec![vec![0, "xfn_fpx_n1"], vec![225, 0, 0], vec![4, 0, 7], vec![21]]),
            "xfn_fpx_n1@1: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
        ],
        vec![
            "fpx-neg-unguarded-fma3",
            None,
            xav_pol_dump(
                "xfn_fpx_n2",
                0,
                vec![vec![0, "xfn_fpx_n2"], vec![215, 0, 1, 2], vec![4, 0, 7], vec![21]]
            ),
            "xfn_fpx_n2@1: numeric SIMD opcode 215 requires proven rt_has_avx2_fma guard or byte-grounded CPU feature evidence"
        ],
        vec![
            "fpx-neg-wrong-flag-fma-for-f16c",
            None,
            xav_pol_dump(
                "xfn_fpx_n3",
                0,
                vec![
                    vec![0, "xfn_fpx_n3"],
                    vec![16, 1, "rt_has_avx2_fma"],
                    vec![28, 1, 1],
                    vec![5, "e", 9201],
                    vec![225, 0, 0],
                    vec![0, 9201],
                    vec![4, 0, 7],
                    vec![21]
                ]
            ),
            "xfn_fpx_n3@4: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
        ],
        vec![
            "fpx-neg-wrong-flag-f16c-for-fma",
            None,
            xav_pol_dump(
                "xfn_fpx_n4",
                0,
                vec![
                    vec![0, "xfn_fpx_n4"],
                    vec![16, 1, "rt_has_f16c"],
                    vec![28, 1, 1],
                    vec![5, "e", 9202],
                    vec![215, 0, 1, 2],
                    vec![0, 9202],
                    vec![4, 0, 7],
                    vec![21]
                ]
            ),
            "xfn_fpx_n4@4: numeric SIMD opcode 215 requires proven rt_has_avx2_fma guard or byte-grounded CPU feature evidence"
        ],
        vec![
            "fpx-neg-inverted-branch-f16c",
            None,
            xav_pol_dump(
                "xfn_fpx_n5",
                0,
                vec![
                    vec![0, "xfn_fpx_n5"],
                    vec![16, 1, "rt_has_f16c"],
                    vec![28, 1, 1],
                    vec![5, "ne", 9203],
                    vec![225, 0, 0],
                    vec![0, 9203],
                    vec![4, 0, 7],
                    vec![21]
                ]
            ),
            "xfn_fpx_n5@4: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
        ],
        vec![
            "fpx-neg-clobbered-flags-f16c",
            None,
            xav_pol_dump(
                "xfn_fpx_n6",
                0,
                vec![
                    vec![0, "xfn_fpx_n6"],
                    vec![16, 1, "rt_has_f16c"],
                    vec![28, 1, 1],
                    vec![11, 2, 1],
                    vec![5, "e", 9204],
                    vec![225, 0, 0],
                    vec![0, 9204],
                    vec![4, 0, 7],
                    vec![21]
                ]
            ),
            "xfn_fpx_n6@5: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
        ],
        vec![
            "fpx-neg-join-bypass-f16c",
            None,
            xav_pol_dump(
                "xfn_fpx_n7",
                0,
                vec![
                    vec![0, "xfn_fpx_n7"],
                    vec![28, 7, 7],
                    vec![5, "e", 9205],
                    vec![16, 1, "rt_has_f16c"],
                    vec![28, 1, 1],
                    vec![5, "e", 9206],
                    vec![0, 9205],
                    vec![225, 0, 0],
                    vec![0, 9206],
                    vec![4, 0, 7],
                    vec![21]
                ]
            ),
            "xfn_fpx_n7@7: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
        ],
        vec![
            "fpx-neg-unreachable-f16c",
            None,
            xav_pol_dump(
                "xfn_fpx_n8",
                0,
                vec![
                    vec![0, "xfn_fpx_n8"],
                    vec![4, 0, 7],
                    vec![21],
                    vec![0, 9207],
                    vec![225, 0, 0],
                    vec![4, 0, 7],
                    vec![21]
                ]
            ),
            "xfn_fpx_n8@4: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
        ],
        vec![
            "fpx-neg-unguarded-sse41",
            None,
            xav_pol_dump(
                "xfn_fpx_n9",
                0,
                vec![vec![0, "xfn_fpx_n9"], vec![262, 0, 1, 9], vec![4, 0, 7], vec![21]]
            ),
            "xfn_fpx_n9@1: numeric SIMD opcode 262 requires proven rt_has_sse41 guard or byte-grounded CPU feature evidence"
        ],
        vec![
            "fpx-neg-wrong-flag-f16c-for-sse41",
            None,
            xav_pol_dump(
                "xfn_fpx_n10",
                0,
                vec![
                    vec![0, "xfn_fpx_n10"],
                    vec![16, 1, "rt_has_f16c"],
                    vec![28, 1, 1],
                    vec![5, "e", 9208],
                    vec![262, 0, 1, 9],
                    vec![0, 9208],
                    vec![4, 0, 7],
                    vec![21]
                ]
            ),
            "xfn_fpx_n10@4: numeric SIMD opcode 262 requires proven rt_has_sse41 guard or byte-grounded CPU feature evidence"
        ],
        vec![
            "fpx-neg-wrong-flag-sse41-for-f16c",
            None,
            xav_pol_dump(
                "xfn_fpx_n11",
                0,
                vec![
                    vec![0, "xfn_fpx_n11"],
                    vec![16, 1, "rt_has_sse41"],
                    vec![28, 1, 1],
                    vec![5, "e", 9209],
                    vec![225, 0, 0],
                    vec![0, 9209],
                    vec![4, 0, 7],
                    vec![21]
                ]
            ),
            "xfn_fpx_n11@4: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
        ],
        vec![
            "wrslow-neg-raw-r10-gc-slot",
            true,
            xav_pol_dump(
                "xfn_wrs_n1",
                1,
                vec![
                    vec![0, "xfn_wrs_n1"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1],
                    vec![12, 4, 8],
                    vec![4, 10, 4096],
                    vec![9, "rt_x64_wr_slow"],
                    vec![3, 5, -16, 10],
                    vec![4, 7, 7],
                    vec![4, 6, 7],
                    vec![9, "rt_b_cons"],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "xfn_wrs_n1@10: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ],
        vec![
            "wrslow-neg-dead-r11-deref",
            true,
            xav_pol_dump(
                "xfn_wrs_n2",
                0,
                vec![
                    vec![0, "xfn_wrs_n2"],
                    vec![4, 10, 4096],
                    vec![9, "rt_x64_wr_slow"],
                    vec![2, 0, 11, 0],
                    vec![4, 0, 7],
                    vec![21]
                ]
            ),
            "xfn_wrs_n2@3: memory access through call-clobbered register r11"
        ],
        vec![
            "wrslow-neg-tc-ptr-in-r10",
            true,
            xav_pol_dump(
                "xfn_wrs_n3",
                0,
                vec![vec![0, "xfn_wrs_n3"], vec![70, 10, 0], vec![9, "rt_x64_wr_slow"], vec![4, 0, 7], vec![21]]
            ),
            "xfn_wrs_n3@2: thread-context pointer passed in r10 to rt_x64_wr_slow"
        ],
        vec![
            "wrslow-neg-frame-ptr-in-r10",
            true,
            xav_pol_dump(
                "xfn_wrs_n4",
                0,
                vec![vec![0, "xfn_wrs_n4"], vec![1, 10, 4], vec![9, "rt_x64_wr_slow"], vec![4, 0, 7], vec![21]]
            ),
            "xfn_wrs_n4@2: frame pointer passed in r10 to rt_x64_wr_slow"
        ],
        vec![
            "wrslow-neg-forbid-lea-rip",
            true,
            xav_pol_dump(
                "xfn_wrs_n5",
                0,
                vec![vec![0, "xfn_wrs_n5"], vec![15, 0, "rt_x64_wr_slow"], vec![4, 0, 7], vec![21]]
            ),
            "xfn_wrs_n5@1: forbidden lea-rip of trap/unwind/non-local label: rt_x64_wr_slow"
        ],
        vec![
            "wrslow-neg-forbid-jmp",
            true,
            xav_pol_dump(
                "xfn_wrs_n6",
                0,
                vec![vec![0, "xfn_wrs_n6"], vec![4, 0, 7], vec![4, 10, 4096], vec![7, "rt_x64_wr_slow"]]
            ),
            "xfn_wrs_n6@3: forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow"
        ],
        vec![
            "wrslow-neg-forbid-jmp-short",
            true,
            xav_pol_dump(
                "xfn_wrs_n7",
                0,
                vec![vec![0, "xfn_wrs_n7"], vec![4, 0, 7], vec![4, 10, 4096], vec![8, "rt_x64_wr_slow"]]
            ),
            "xfn_wrs_n7@3: forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow"
        ],
        vec![
            "wrslow-neg-forbid-jcc",
            true,
            xav_pol_dump(
                "xfn_wrs_n8",
                0,
                vec![vec![0, "xfn_wrs_n8"], vec![28, 7, 7], vec![5, "e", "rt_x64_wr_slow"], vec![4, 0, 7], vec![21]]
            ),
            "xfn_wrs_n8@2: forbidden conditional branch to call-only runtime leaf: rt_x64_wr_slow"
        ],
        vec![
            "wrslow-neg-forbid-quad-lbl",
            true,
            xav_pol_dump(
                "xfn_wrs_n9",
                0,
                vec![vec![0, "xfn_wrs_n9"], vec![4, 0, 7], vec![21], vec![47, "rt_x64_wr_slow"]]
            ),
            "xfn_wrs_n9@3: quad-label data word names a non-entry code label or forbidden runtime label: rt_x64_wr_slow"
        ],
        vec![
            "wrslow-neg-tail-tc-escape",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_wrs_tc_cal",
                        1,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_wrs_tc_cal"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1],
                            vec![12, 4, 8],
                            vec![4, 0, 7],
                            vec![3, 5, -16, 0],
                            vec![9, "xfn_wrs_tc_lau"],
                            vec![4, 1, 0],
                            vec![3, 0, 320, 1],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![4, 0, 7],
                            vec![21]
                        ]
                    ],
                    vec![
                        "xfn_wrs_tc_lau",
                        0,
                        80,
                        true,
                        vec![vec![0, "xfn_wrs_tc_lau"], vec![70, 0, 0], vec![4, 10, 4096], vec![7, "rt_x64_wr_slow"]]
                    ]
                ]
            ),
            "xfn_wrs_tc_lau@3: forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow"
        ],
        vec![
            "wrslow-neg-tail-fp-launder",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_wrs_fp_cal",
                        1,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_wrs_fp_cal"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1],
                            vec![12, 4, 8],
                            vec![9, "xfn_wrs_fp_lau"],
                            vec![4, 1, 7],
                            vec![3, 0, -64, 1],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![4, 0, 7],
                            vec![21]
                        ]
                    ],
                    vec![
                        "xfn_wrs_fp_lau",
                        0,
                        80,
                        true,
                        vec![vec![0, "xfn_wrs_fp_lau"], vec![1, 0, 4], vec![4, 10, 4096], vec![7, "rt_x64_wr_slow"]]
                    ]
                ]
            ),
            "xfn_wrs_fp_lau@3: forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow"
        ],
        vec![
            "fpx-neg-unguarded-avx512-vpmullq",
            None,
            xav_pol_dump(
                "xfn_fpx_n12",
                0,
                vec![vec![0, "xfn_fpx_n12"], vec![264, 0, 1, 2], vec![4, 0, 7], vec![21]]
            ),
            "xfn_fpx_n12@1: numeric SIMD opcode 264 requires proven rt_has_avx512vl_dq guard or byte-grounded CPU feature evidence"
        ],
        vec![
            "fpx-neg-wrong-flag-avx2-for-avx512-vprolq",
            None,
            xav_pol_dump(
                "xfn_fpx_n13",
                0,
                vec![
                    vec![0, "xfn_fpx_n13"],
                    vec![16, 1, "rt_has_avx2_fma"],
                    vec![28, 1, 1],
                    vec![5, "e", 9210],
                    vec![265, 0, 1, 31],
                    vec![0, 9210],
                    vec![4, 0, 7],
                    vec![21]
                ]
            ),
            "xfn_fpx_n13@4: numeric SIMD opcode 265 requires proven rt_has_avx512vl_dq guard or byte-grounded CPU feature evidence"
        ]
    ]
}

/// Positive regressions for bsf/bsr+cmove call-clobber hygiene and MIR-level FMA3/F16C (215/216/225/226) guards.
// local
fn xav_pol_pos_bsx_fpx_cases() -> Vec<Val> {
    let cal = vec!["xfn_bsxc_hp", 0, 0, true, vec![vec![0, "xfn_bsxc_hp"], vec![4, 0, 7], vec![21]]];
    vec![
        vec![
            "bsx-pos-clob-bsr-cmove-rsi-vec-ref",
            None,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_bsxc_p1",
                        0,
                        0,
                        true,
                        vec![
                            vec![0, "xfn_bsxc_p1"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![9, "xfn_bsxc_hp"],
                            vec![4, 7, 24],
                            vec![4, 11, 127],
                            vec![139, 6, 7],
                            vec![76, "e", 6, 11],
                            vec![34, 6, 3],
                            vec![1, 7, 0],
                            vec![9, "rt_b_vec_ref"],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    cal
                ]
            )
        ],
        vec![
            "bsx-pos-clob-bsf-cmove-rsi-vec-ref",
            None,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_bsxc_p2",
                        0,
                        0,
                        true,
                        vec![
                            vec![0, "xfn_bsxc_p2"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![9, "xfn_bsxc_hp"],
                            vec![4, 7, 24],
                            vec![4, 11, 127],
                            vec![78, 6, 7],
                            vec![76, "e", 6, 11],
                            vec![34, 6, 3],
                            vec![1, 7, 0],
                            vec![9, "rt_b_vec_ref"],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    cal
                ]
            )
        ],
        vec![
            "fpx-pos-f16c-widen-guarded-je",
            None,
            xav_pol_dump(
                "xfn_fpx_p1",
                0,
                vec![
                    vec![0, "xfn_fpx_p1"],
                    vec![16, 1, "rt_has_f16c"],
                    vec![28, 1, 1],
                    vec![5, "e", 9101],
                    vec![225, 0, 0],
                    vec![0, 9101],
                    vec![4, 0, 7],
                    vec![21]
                ]
            )
        ],
        vec![
            "fpx-pos-f16c-narrow-guarded-je",
            None,
            xav_pol_dump(
                "xfn_fpx_p2",
                0,
                vec![
                    vec![0, "xfn_fpx_p2"],
                    vec![16, 1, "rt_has_f16c"],
                    vec![28, 1, 1],
                    vec![5, "e", 9102],
                    vec![226, 0, 0, 0],
                    vec![0, 9102],
                    vec![4, 0, 7],
                    vec![21]
                ]
            )
        ],
        vec![
            "fpx-pos-fma3-guarded-cmp0-jne",
            None,
            xav_pol_dump(
                "xfn_fpx_p3",
                0,
                vec![
                    vec![0, "xfn_fpx_p3"],
                    vec![16, 1, "rt_has_avx2_fma"],
                    vec![10, 1, 0],
                    vec![5, "ne", 9103],
                    vec![7, 9104],
                    vec![0, 9103],
                    vec![215, 0, 1, 2],
                    vec![0, 9104],
                    vec![4, 0, 7],
                    vec![21]
                ]
            )
        ],
        vec![
            "fpx-pos-sse41-roundsd-guarded-je",
            None,
            xav_pol_dump(
                "xfn_fpx_p4",
                0,
                vec![
                    vec![0, "xfn_fpx_p4"],
                    vec![16, 1, "rt_has_sse41"],
                    vec![28, 1, 1],
                    vec![5, "e", 9105],
                    vec![262, 0, 1, 9],
                    vec![0, 9105],
                    vec![4, 0, 7],
                    vec![21]
                ]
            )
        ],
        vec![
            "wrslow-pos-frameless-preserves-rax",
            true,
            xav_pol_dump(
                "xfn_wrs_p1",
                0,
                vec![
                    vec![0, "xfn_wrs_p1"],
                    vec![1, 0, 7],
                    vec![4, 10, 4096],
                    vec![9, "rt_x64_wr_slow"],
                    vec![28, 10, 10],
                    vec![5, "e", 9210],
                    vec![0, 9210],
                    vec![21]
                ]
            )
        ],
        vec![
            "wrslow-pos-framed-preserves-gc-tagged",
            true,
            xav_pol_dump(
                "xfn_wrs_p2",
                1,
                vec![
                    vec![0, "xfn_wrs_p2"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1],
                    vec![12, 4, 8],
                    vec![4, 0, 7],
                    vec![4, 10, 4096],
                    vec![9, "rt_x64_wr_slow"],
                    vec![3, 5, -16, 0],
                    vec![4, 7, 7],
                    vec![4, 6, 7],
                    vec![9, "rt_b_cons"],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            )
        ],
        vec![
            "fpx-pos-avx512-vpmullq-vprolq-guarded-je",
            None,
            xav_pol_dump(
                "xfn_fpx_p5",
                0,
                vec![
                    vec![0, "xfn_fpx_p5"],
                    vec![16, 1, "rt_has_avx512vl_dq"],
                    vec![28, 1, 1],
                    vec![5, "e", 9106],
                    vec![264, 0, 1, 2],
                    vec![265, 0, 0, 31],
                    vec![0, 9106],
                    vec![4, 0, 7],
                    vec![21]
                ]
            )
        ],
        vec![
            "avx2-pos-cmp-movemask-268-272",
            true,
            xav_pol_dump(
                "xfn_avxc_p1",
                0,
                vec![
                    vec![0, "xfn_avxc_p1"],
                    vec![113, 4, 4, 4],
                    vec![113, 8, 8, 8],
                    vec![113, 10, 10, 10],
                    vec![113, 12, 12, 12],
                    vec![268, 15, 8, 12],
                    vec![269, 0, 15, 8],
                    vec![270, 10, 4, 10, 0],
                    vec![270, 10, 4, 10, 1],
                    vec![270, 15, 8, 0, 31],
                    vec![271, 11, 10],
                    vec![272, 11, 10],
                    vec![105],
                    vec![4, 0, 7],
                    vec![21]
                ]
            )
        ]
    ]
}

/// Positive twins: a mir-nhr function compares its saved, fully written r12 in every cmp/test form, a GC function's
/// nursery compares keep the fast path, a trap while rbp still names the caller's frame (after `push rbp`) or after the
/// second prologue's push-i, a prologue path joining an epilogue path at `pop rbp`, and the compiler's trap frame
/// `push rbp; mov rbp, rsp; call trap`, whose return address fills `[rbp-8]` (over a planted word too), still verify.
// local
fn xav_pol_pos_s1_nhr_fphdr_cases() -> Vec<Val> {
    append(
        vec![
            vec![
                "s1-pos-fphdr-leaf-trap-frame",
                true,
                xav_pol_dump(
                    "xfn_s1p34",
                    0,
                    vec![
                        vec![0, "xfn_s1p34"],
                        vec![13, 7, 7],
                        vec![5, "ne", 97],
                        vec![1, 0, 7],
                        vec![21],
                        vec![0, 97],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![9, "rt_err_not_num"],
                        vec![75]
                    ]
                )
            ],
            vec![
                "s1-pos-fphdr-trap-call-overwrites-planted-word",
                true,
                xav_pol_dump(
                    "xfn_s1p35",
                    0,
                    xav_pol_fphdr_plant_insts("xfn_s1p35", vec![vec![9, "rt_err_type"], vec![75]])
                )
            ],
            vec![
                "s1-pos-nhr-cmp-saved-written-r12",
                true,
                xav_pol_dump(
                    "xfn_s1p29",
                    0,
                    vec![
                        vec![0, "xfn_s1p29"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 1515870752],
                        vec![12, 4, 8],
                        vec![3, 5, -16, 12],
                        vec![1, 12, 7],
                        vec![22, 12, 6],
                        vec![28, 12, 12],
                        vec![10, 12, 5],
                        vec![13, 12, 1],
                        vec![5, "e", 93],
                        vec![4, 0, 7],
                        vec![0, 93],
                        vec![2, 12, 5, -16],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                )
            ],
            vec![
                "s1-pos-gc-nursery-cmp-r12-r13",
                true,
                xav_pol_dump(
                    "xfn_s1p30",
                    1,
                    vec![
                        vec![0, "xfn_s1p30"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 1],
                        vec![12, 4, 8],
                        vec![4, 0, 7],
                        vec![3, 5, -16, 0],
                        vec![22, 12, 13],
                        vec![28, 13, 13],
                        vec![10, 13, 0],
                        vec![13, 12, 7],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                )
            ],
            vec![
                "s1-pos-fphdr-trap-after-push-rbp",
                true,
                xav_pol_dump(
                    "xfn_s1p31",
                    0,
                    vec![
                        vec![0, "xfn_s1p31"],
                        vec![18, 5],
                        vec![13, 7, 7],
                        vec![5, "ne", "rt_err_type"],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                )
            ],
            vec![
                "s1-pos-fphdr-trap-after-reframe-push-i",
                true,
                xav_pol_dump(
                    "xfn_s1p32",
                    0,
                    vec![
                        vec![0, "xfn_s1p32"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![1, 4, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![13, 7, 7],
                        vec![5, "ne", "rt_err_type"],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]
                )
            ],
            vec![
                "s1-pos-fphdr-epilogue-join-pop-rbp",
                true,
                xav_pol_dump(
                    "xfn_s1p33",
                    0,
                    vec![
                        vec![0, "xfn_s1p33"],
                        vec![18, 5],
                        vec![13, 7, 7],
                        vec![5, "ne", 96],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![0, 96],
                        vec![19, 5],
                        vec![4, 0, 7],
                        vec![21]
                    ]
                )
            ],
            vec![
                "l1-pos-x64-r12-batch-headroom",
                true,
                xav_pol_dump(
                    "xfn_l1p1",
                    0,
                    vec![
                        vec![0, "xfn_l1p1"],
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![12, 4, 8],
                        vec![14, 11, 12, 48],
                        vec![22, 11, 13],
                        vec![5, "a", 9530],
                        vec![1, 0, 12],
                        vec![11, 12, 16],
                        vec![0, 9531],
                        vec![1, 0, 12],
                        vec![11, 12, 32],
                        vec![4, 0, 7],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21],
                        vec![0, 9530],
                        vec![4, 7, 48],
                        vec![9, "rt_alloc"],
                        vec![14, 12, 0, 16],
                        vec![7, 9531]
                    ]
                )
            ],
            vec![
                "s1-pos-r387-compact-entry-sguard",
                None,
                xav_pol_dump(
                    "xfn_r387p1",
                    0,
                    vec![
                        vec![0, "xfn_r387p1"],
                        vec![70, 11, 504],
                        vec![22, 4, 11],
                        vec![5, "be", "rt_sb_stack_err"],
                        vec![18, 14],
                        vec![18, 15],
                        vec![18, 12],
                        vec![18, 13],
                        vec![4, 12, 16],
                        vec![4, 13, 8],
                        vec![1, 0, 12],
                        vec![19, 13],
                        vec![19, 12],
                        vec![19, 15],
                        vec![19, 14],
                        vec![21]
                    ]
                )
            ],
            vec![
                "s1-pos-r387-framed-calls-compact-entry-sguard",
                None,
                xav_pol_fns_dump(
                    vec![
                        vec![
                            "xfn_r387p2_top",
                            0,
                            80,
                            true,
                            vec![
                                vec![0, "xfn_r387p2_top"],
                                vec![18, 5],
                                vec![1, 5, 4],
                                vec![20, 1515870755],
                                vec![12, 4, 24],
                                vec![3, 5, -16, 12],
                                vec![3, 5, -24, 13],
                                vec![4, 12, 16],
                                vec![9, "xfn_r387p2_leaf"],
                                vec![2, 12, 5, -16],
                                vec![2, 13, 5, -24],
                                vec![1, 4, 5],
                                vec![19, 5],
                                vec![21]
                            ]
                        ],
                        vec![
                            "xfn_r387p2_leaf",
                            0,
                            80,
                            true,
                            vec![
                                vec![0, "xfn_r387p2_leaf"],
                                vec![70, 11, 504],
                                vec![22, 4, 11],
                                vec![5, "be", "rt_sb_stack_err"],
                                vec![18, 12],
                                vec![4, 12, 16],
                                vec![1, 0, 12],
                                vec![19, 12],
                                vec![21]
                            ]
                        ]
                    ]
                )
            ]
        ],
        append(
            xav_pol_pos_bsx_fpx_cases(),
            append(
                xav_pol_pos_t2_wrs_zgrd_cases(),
                append(
                    xav_t2_pos_r1074_loop_phi_cases(),
                    append(
                        xav_pol_pos_bsx_nz_prespill_cases(),
                        append(xav_pol_pos_fx_flag_slot_cases(), xav_pol_pos_fxret_adr_cases())
                    )
                )
            )
        )
    )
}

/// Positive regressions for raw-mv `rt_x64_wr_slow`/`rax-only`/`cca-set`/`setcc+movzx` seeding, `rt_x64_wr_slow`
/// `aux.fx` preservation, and `xav-zero-guard-shape` (`and-rr` + pure XMM `pxor` + full x86-64 `setcc` cc-negation).
// local
fn xav_pol_pos_t2_wrs_zgrd_cases() -> Vec<Val> {
    vec![
        vec![
            "t2-pos-x64-raw-mv-wr-slow-gc-slot",
            None,
            vec![
                sym("xa-air-mir-dump-v2"),
                "m4b",
                None,
                vec![
                    sym("air-module"),
                    "m",
                    vec![
                        sym("func"),
                        "f_wrs_mv",
                        vec![vec![sym("x"), sym("val")], vec![sym("y"), sym("val")]],
                        sym("->"),
                        vec![sym("val"), sym("val"), sym("val")],
                        vec![sym("attrs"), vec![sym("conv"), sym("raw-mv")]],
                        vec![sym("block"), sym("entry"), None, vec![sym("ret"), sym("x"), sym("y"), sym("x")]]
                    ],
                    vec![
                        sym("func"),
                        "caller",
                        vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
                        sym("->"),
                        vec![sym("val")],
                        vec![
                            sym("block"),
                            sym("entry"),
                            None,
                            vec![
                                sym("="),
                                vec![vec![sym("r0"), sym("val")], vec![sym("r1"), sym("val")], vec![sym("r2"), sym("val")]],
                                vec![sym("call"), vec![sym("sym"), sym("f_wrs_mv")], sym("a"), sym("b")],
                                vec![
                                    sym("attr"),
                                    sym("abi"),
                                    vec![
                                        vec![sym("raw-mv")],
                                        vec![sym("params"), sym("val"), sym("val")],
                                        vec![sym("rets"), sym("val"), sym("val"), sym("val")]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), sym("r2")]
                        ]
                    ]
                ],
                vec![
                    vec![
                        "xfn_f_wrs_mv",
                        0,
                        0,
                        0,
                        vec![
                            vec![0, "xfn_f_wrs_mv"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![1, 0, 7],
                            vec![1, 10, 7],
                            vec![9, "rt_x64_wr_slow"],
                            vec![28, 10, 10],
                            vec![140, "e", 1],
                            vec![141, 1],
                            vec![34, 1, 3],
                            vec![1, 2, 6],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![sym("air-fn"), "f_wrs_mv"],
                            vec![
                                sym("tier2-v1"),
                                vec![
                                    sym("sig"),
                                    vec![sym("params"), sym("val"), sym("val")],
                                    vec![sym("rets"), sym("val"), sym("val"), sym("val")],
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
                        "xfn_caller",
                        3,
                        48,
                        0,
                        vec![
                            vec![0, "xfn_caller"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 3],
                            vec![20, 7],
                            vec![20, 7],
                            vec![20, 7],
                            vec![9, "xfn_f_wrs_mv"],
                            vec![3, 5, -16, 0],
                            vec![3, 5, -24, 2],
                            vec![3, 5, -32, 1],
                            vec![4, 7, 16],
                            vec![9, "rt_alloc"],
                            vec![2, 0, 5, -32],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![sym("air-fn"), "caller"],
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
        ],
        vec![
            "t2-pos-x64-raw-mv-rax-only-and-cca",
            None,
            vec![
                sym("xa-air-mir-dump-v2"),
                "m4b",
                None,
                vec![
                    sym("air-module"),
                    "m",
                    vec![
                        sym("func"),
                        "f_rt_mv",
                        vec![vec![sym("x"), sym("val")], vec![sym("y"), sym("val")]],
                        sym("->"),
                        vec![sym("val"), sym("val")],
                        vec![sym("attrs"), vec![sym("conv"), sym("raw-mv")]],
                        vec![sym("block"), sym("entry"), None, vec![sym("ret"), sym("x"), sym("y")]]
                    ],
                    vec![
                        sym("func"),
                        "caller",
                        vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
                        sym("->"),
                        vec![sym("val")],
                        vec![
                            sym("block"),
                            sym("entry"),
                            None,
                            vec![
                                sym("="),
                                vec![vec![sym("r0"), sym("val")], vec![sym("r1"), sym("val")]],
                                vec![sym("call"), vec![sym("sym"), sym("f_rt_mv")], sym("a"), sym("b")],
                                vec![
                                    sym("attr"),
                                    sym("abi"),
                                    vec![
                                        vec![sym("raw-mv")],
                                        vec![sym("params"), sym("val"), sym("val")],
                                        vec![sym("rets"), sym("val"), sym("val")]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), sym("r1")]
                        ]
                    ]
                ],
                vec![
                    vec![
                        "xfn_f_rt_mv",
                        0,
                        0,
                        0,
                        vec![
                            vec![0, "xfn_f_rt_mv"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![1, 8, 6],
                            vec![9, "rt_b_vec_len"],
                            vec![9, "rt_cmp"],
                            vec![1, 2, 8],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![sym("air-fn"), "f_rt_mv"],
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
                        "xfn_caller",
                        1,
                        32,
                        0,
                        vec![
                            vec![0, "xfn_caller"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1],
                            vec![20, 7],
                            vec![9, "xfn_f_rt_mv"],
                            vec![3, 5, -16, 2],
                            vec![4, 7, 16],
                            vec![9, "rt_alloc"],
                            vec![2, 0, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ],
                        None,
                        vec![
                            sym("ev"),
                            1,
                            vec![sym("air-fn"), "caller"],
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
        ],
        vec![
            "wrs-pos-preserves-aux-fx",
            None,
            xav_pol_dump(
                "xfn_wrsp1",
                1,
                vec![
                    vec![0, "xfn_wrsp1"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1],
                    vec![20, 7],
                    vec![4, 8, 16],
                    vec![1, 10, 7],
                    vec![9, "rt_x64_wr_slow"],
                    vec![4, 1, 3],
                    vec![37, 8, 1],
                    vec![3, 5, -16, 8],
                    vec![4, 7, 16],
                    vec![9, "rt_alloc"],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            )
        ],
        vec![
            "zgrd-pos-and-rr-pxor-je",
            None,
            xav_pol_dump(
                "xfn_zgp1",
                1,
                vec![
                    vec![0, "xfn_zgp1"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1],
                    vec![20, 7],
                    vec![4, 2, 1],
                    vec![4, 1, 3],
                    vec![26, 2, 1],
                    vec![168, 2, 2],
                    vec![5, "e", 9601],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21],
                    vec![0, 9601],
                    vec![3, 5, -16, 2],
                    vec![4, 7, 16],
                    vec![9, "rt_alloc"],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            )
        ],
        vec![
            "zgrd-pos-setg-movzx-jle",
            None,
            xav_pol_dump(
                "xfn_zgp2",
                1,
                vec![
                    vec![0, "xfn_zgp2"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1],
                    vec![20, 7],
                    vec![1, 1, 7],
                    vec![28, 1, 1],
                    vec![140, "g", 1],
                    vec![141, 1],
                    vec![5, "le", 9602],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21],
                    vec![0, 9602],
                    vec![3, 5, -16, 1],
                    vec![4, 7, 16],
                    vec![9, "rt_alloc"],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            )
        ],
        vec![
            "fx-pos-and7-gap-intervening-op",
            None,
            xav_pol_dump(
                "xfn_zgp3",
                2,
                vec![
                    vec![0, "xfn_zgp3"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 2],
                    vec![18, 3],
                    vec![20, 7],
                    vec![12, 4, 32],
                    vec![2, 6, 7, 0],
                    vec![1, 0, 6],
                    vec![31, 0, 7],
                    vec![4, 1, 8],
                    vec![28, 0, 0],
                    vec![5, "ne", 9603],
                    vec![14, 2, 6, -8],
                    vec![3, 5, -24, 2],
                    vec![4, 7, 7],
                    vec![4, 6, 7],
                    vec![9, "rt_b_cons"],
                    vec![0, 9603],
                    vec![4, 0, 7],
                    vec![2, 3, 5, -16],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            )
        ]
    ]
}

/// Positive regressions for pre-spill closure-guard alias preservation across GS/ALU/running-GC ops, NHR `bsf+cmove`
/// full-def on `r13`, must-nonzero `bsf`/`bsr` guards (`sar`/`xor` + `je`), and zero-polarity tag-7 fixnum implications.
// local
fn xav_pol_pos_bsx_nz_prespill_cases() -> Vec<Val> {
    let cal = vec!["xfn_bnzp_h", 0, 0, true, vec![vec![0, "xfn_bnzp_h"], vec![4, 0, 7], vec![21]]];
    vec![
        vec![
            "clo-pos-prespill-gs-imul-gcd",
            None,
            xav_pol_dump(
                "xfn_bnp1",
                2,
                vec![
                    vec![0, "xfn_bnp1"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1],
                    vec![20, 7],
                    vec![12, 4, 16],
                    vec![3, 5, -16, 7],
                    vec![150, 200, 0],
                    vec![37, 11, 6],
                    vec![142, 5, -8, 1],
                    vec![142, 5, -24, 7],
                    vec![14, 11, 7, -4],
                    vec![13, 11, 7],
                    vec![5, "ne", 9701],
                    vec![1, 7, 6],
                    vec![2, 10, 5, -16],
                    vec![2, 11, 10, 4],
                    vec![59, 11],
                    vec![0, 9701],
                    vec![142, 5, -16, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            )
        ],
        vec![
            "nhr-pos-r13-bsf-cmove",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_bnp2",
                        0,
                        112,
                        None,
                        vec![
                            vec![0, "xfn_bnp2"],
                            vec![70, 11, 504],
                            vec![22, 4, 11],
                            vec![5, "be", "rt_sb_stack_err"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1515870755],
                            vec![12, 4, 24],
                            vec![3, 5, -16, 12],
                            vec![3, 5, -24, 13],
                            vec![4, 11, 64],
                            vec![78, 13, 7],
                            vec![76, "e", 13, 11],
                            vec![1, 0, 13],
                            vec![2, 12, 5, -16],
                            vec![2, 13, 5, -24],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            )
        ],
        vec![
            "bsx-pos-nz-sar-je-bsf",
            None,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_bnp3",
                        0,
                        0,
                        true,
                        vec![
                            vec![0, "xfn_bnp3"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![9, "xfn_bnzp_h"],
                            vec![36, 0, 3],
                            vec![5, "e", 9703],
                            vec![78, 11, 0],
                            vec![34, 11, 3],
                            vec![1, 6, 11],
                            vec![4, 7, 7],
                            vec![9, "rt_b_vec_ref"],
                            vec![0, 9703],
                            vec![4, 0, 7],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    cal
                ]
            )
        ],
        vec![
            "bsx-pos-nz-xor-je-crossblk-bsr",
            None,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_bnp4",
                        1,
                        0,
                        true,
                        vec![
                            vec![0, "xfn_bnp4"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1],
                            vec![18, 3],
                            vec![9, "xfn_bnzp_h"],
                            vec![27, 0, 3],
                            vec![5, "e", 9704],
                            vec![10, 3, 0],
                            vec![5, "e", 9704],
                            vec![139, 11, 0],
                            vec![33, 11, 63],
                            vec![34, 11, 3],
                            vec![1, 6, 11],
                            vec![1, 7, 3],
                            vec![9, "rt_b_vec_ref"],
                            vec![0, 9704],
                            vec![4, 0, 7],
                            vec![2, 3, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    cal
                ]
            )
        ],
        vec![
            "impl-pos-tag7-zero-polarity-and-zmask-union",
            None,
            xav_pol_dump(
                "xfn_bnp5",
                2,
                vec![
                    vec![0, "xfn_bnp5"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 2],
                    vec![20, 7],
                    vec![20, 7],
                    vec![1, 10, 7],
                    vec![31, 10, 7],
                    vec![5, "e", 9705],
                    vec![10, 10, 6],
                    vec![5, "ne", 9706],
                    vec![0, 9705],
                    vec![28, 10, 10],
                    vec![5, "ne", 9706],
                    vec![24, 10, 7],
                    vec![3, 5, -16, 10],
                    vec![4, 8, 3],
                    vec![37, 8, 7],
                    vec![3, 5, -24, 8],
                    vec![4, 7, 16],
                    vec![9, "rt_alloc"],
                    vec![0, 9706],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            )
        ]
    ]
}

/// Negative regressions for `op 142` pre-spill overwrites, NHR `bsf` leaks, invalid nonzero guards, and tag-7 polarity/clobbers.
// local
fn xav_pol_neg_bsx_nz_prespill_cases() -> Vec<Val> {
    let cal = vec!["xfn_bnzn_h", 0, 0, true, vec![vec![0, "xfn_bnzn_h"], vec![4, 0, 7], vec![21]]];
    vec![
        vec![
            "clo-neg-prespill-imm142-overwrite",
            None,
            xav_pol_dump(
                "xfn_bnn1",
                1,
                vec![
                    vec![0, "xfn_bnn1"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1],
                    vec![20, 7],
                    vec![3, 5, -16, 7],
                    vec![142, 5, -16, 7],
                    vec![14, 11, 7, -4],
                    vec![13, 11, 7],
                    vec![5, "ne", 9711],
                    vec![1, 7, 6],
                    vec![2, 10, 5, -16],
                    vec![2, 11, 10, 4],
                    vec![59, 11],
                    vec![0, 9711],
                    vec![142, 5, -16, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "xfn_bnn1@13: unverified call-r target r11"
        ],
        vec![
            "clo-neg-prespill-imm142-misaligned",
            None,
            xav_pol_dump(
                "xfn_bnn2",
                1,
                vec![
                    vec![0, "xfn_bnn2"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1],
                    vec![20, 7],
                    vec![12, 4, 16],
                    vec![3, 5, -16, 7],
                    vec![142, 5, -28, 0],
                    vec![14, 11, 7, -4],
                    vec![13, 11, 7],
                    vec![5, "ne", 9712],
                    vec![1, 7, 6],
                    vec![2, 10, 5, -16],
                    vec![2, 11, 10, 4],
                    vec![59, 11],
                    vec![0, 9712],
                    vec![142, 5, -16, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "xfn_bnn2@14: unverified call-r target r11"
        ],
        vec![
            "nhr-neg-r13-bsf-lone-read",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_bnn3",
                        0,
                        112,
                        None,
                        vec![
                            vec![0, "xfn_bnn3"],
                            vec![70, 11, 504],
                            vec![22, 4, 11],
                            vec![5, "be", "rt_sb_stack_err"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1515870755],
                            vec![12, 4, 24],
                            vec![3, 5, -16, 12],
                            vec![3, 5, -24, 13],
                            vec![78, 13, 7],
                            vec![1, 0, 13],
                            vec![2, 12, 5, -16],
                            vec![2, 13, 5, -24],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            ),
            "xfn_bnn3@11: R4 violation: read of unsaved/uninitialized heap reg r13"
        ],
        vec![
            "nhr-neg-r13-bsf-cmovne",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_bnn4",
                        0,
                        112,
                        None,
                        vec![
                            vec![0, "xfn_bnn4"],
                            vec![70, 11, 504],
                            vec![22, 4, 11],
                            vec![5, "be", "rt_sb_stack_err"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1515870755],
                            vec![12, 4, 24],
                            vec![3, 5, -16, 12],
                            vec![3, 5, -24, 13],
                            vec![4, 11, 64],
                            vec![78, 13, 7],
                            vec![76, "ne", 13, 11],
                            vec![1, 0, 13],
                            vec![2, 12, 5, -16],
                            vec![2, 13, 5, -24],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            ),
            "xfn_bnn4@12: R4 violation: read of unsaved/uninitialized heap reg r13"
        ],
        vec![
            "nhr-neg-r13-bsf-self-src",
            true,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_bnn5",
                        0,
                        112,
                        None,
                        vec![
                            vec![0, "xfn_bnn5"],
                            vec![70, 11, 504],
                            vec![22, 4, 11],
                            vec![5, "be", "rt_sb_stack_err"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1515870755],
                            vec![12, 4, 24],
                            vec![3, 5, -16, 12],
                            vec![3, 5, -24, 13],
                            vec![4, 11, 64],
                            vec![78, 13, 13],
                            vec![76, "e", 13, 11],
                            vec![1, 0, 13],
                            vec![2, 12, 5, -16],
                            vec![2, 13, 5, -24],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            ),
            "xfn_bnn5@11: R4 violation: read of unsaved/uninitialized heap reg r13"
        ],
        vec![
            "bsx-neg-nz-sar0-je-bsf",
            None,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_bnn6",
                        0,
                        0,
                        true,
                        vec![
                            vec![0, "xfn_bnn6"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![9, "xfn_bnzn_h"],
                            vec![36, 0, 0],
                            vec![5, "e", 9716],
                            vec![78, 11, 0],
                            vec![34, 11, 3],
                            vec![1, 6, 11],
                            vec![4, 7, 7],
                            vec![9, "rt_b_vec_ref"],
                            vec![0, 9716],
                            vec![4, 0, 7],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    cal
                ]
            ),
            "xfn_bnn6@12: call-clobbered register passed in rsi to rt_b_vec_ref"
        ],
        vec![
            "bsx-neg-nz-cmp-nonzero-je-bsf",
            None,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_bnn7",
                        0,
                        0,
                        true,
                        vec![
                            vec![0, "xfn_bnn7"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![9, "xfn_bnzn_h"],
                            vec![10, 0, 8],
                            vec![5, "e", 9717],
                            vec![78, 11, 0],
                            vec![34, 11, 3],
                            vec![1, 6, 11],
                            vec![4, 7, 7],
                            vec![9, "rt_b_vec_ref"],
                            vec![0, 9717],
                            vec![4, 0, 7],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    cal
                ]
            ),
            "xfn_bnn7@12: call-clobbered register passed in rsi to rt_b_vec_ref"
        ],
        vec![
            "bsx-neg-nz-join-drops-bsf",
            None,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_bnn8",
                        1,
                        0,
                        true,
                        vec![
                            vec![0, "xfn_bnn8"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1],
                            vec![18, 3],
                            vec![9, "xfn_bnzn_h"],
                            vec![10, 3, 0],
                            vec![5, "e", 9718],
                            vec![28, 0, 0],
                            vec![5, "e", 9719],
                            vec![0, 9718],
                            vec![78, 11, 0],
                            vec![34, 11, 3],
                            vec![1, 6, 11],
                            vec![1, 7, 3],
                            vec![9, "rt_b_vec_ref"],
                            vec![0, 9719],
                            vec![4, 0, 7],
                            vec![2, 3, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    cal
                ]
            ),
            "xfn_bnn8@15: call-clobbered register passed in rsi to rt_b_vec_ref"
        ],
        vec![
            "bsx-neg-nz-clobbered-between-bsf",
            None,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_bnn9",
                        1,
                        0,
                        true,
                        vec![
                            vec![0, "xfn_bnn9"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1],
                            vec![18, 3],
                            vec![9, "xfn_bnzn_h"],
                            vec![27, 0, 3],
                            vec![5, "e", 9720],
                            vec![1, 0, 3],
                            vec![78, 11, 0],
                            vec![34, 11, 3],
                            vec![1, 6, 11],
                            vec![1, 7, 3],
                            vec![9, "rt_b_vec_ref"],
                            vec![0, 9720],
                            vec![4, 0, 7],
                            vec![2, 3, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    cal
                ]
            ),
            "xfn_bnn9@13: call-clobbered register passed in rsi to rt_b_vec_ref"
        ],
        vec![
            "impl-neg-tag7-wrong-branch-jne",
            None,
            xav_pol_dump(
                "xfn_bnn10",
                1,
                vec![
                    vec![0, "xfn_bnn10"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1],
                    vec![20, 7],
                    vec![1, 10, 7],
                    vec![31, 10, 7],
                    vec![5, "e", 9720],
                    vec![10, 10, 6],
                    vec![5, "ne", 9722],
                    vec![0, 9720],
                    vec![28, 10, 10],
                    vec![5, "ne", 9721],
                    vec![0, 9722],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21],
                    vec![0, 9721],
                    vec![4, 8, 3],
                    vec![37, 8, 7],
                    vec![3, 5, -16, 8],
                    vec![4, 7, 16],
                    vec![9, "rt_alloc"],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "xfn_bnn10@23: R1 violation: raw/uninit value live in GC-root slot at call rt_alloc"
        ],
        vec![
            "impl-neg-tag7-witness-clobbered",
            None,
            xav_pol_dump(
                "xfn_bnn11",
                1,
                vec![
                    vec![0, "xfn_bnn11"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1],
                    vec![20, 7],
                    vec![1, 10, 7],
                    vec![31, 10, 7],
                    vec![5, "e", 9723],
                    vec![10, 10, 6],
                    vec![5, "ne", 9724],
                    vec![0, 9723],
                    vec![1, 7, 6],
                    vec![28, 10, 10],
                    vec![5, "ne", 9724],
                    vec![4, 8, 3],
                    vec![37, 8, 7],
                    vec![3, 5, -16, 8],
                    vec![4, 7, 16],
                    vec![9, "rt_alloc"],
                    vec![0, 9724],
                    vec![4, 0, 7],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "xfn_bnn11@18: R1 violation: raw/uninit value live in GC-root slot at call rt_alloc"
        ],
        vec![
            "avx2-neg-vcmppd-imm32",
            true,
            xav_pol_dump(
                "xfn_avxc_n1",
                0,
                vec![vec![0, "xfn_avxc_n1"], vec![270, 0, 1, 2, 32], vec![4, 0, 7], vec![21]]
            ),
            "xfn_avxc_n1@1: invalid vcmppd operand in op 270"
        ],
        vec![
            "avx2-neg-vcmppd-arity4",
            true,
            xav_pol_dump(
                "xfn_avxc_n2",
                0,
                vec![vec![0, "xfn_avxc_n2"], vec![270, 0, 1, 2], vec![4, 0, 7], vec![21]]
            ),
            "xfn_avxc_n2@1: invalid vcmppd operand in op 270"
        ],
        vec![
            "avx2-neg-vpcmpgtb-badreg",
            true,
            xav_pol_dump(
                "xfn_avxc_n3",
                0,
                vec![vec![0, "xfn_avxc_n3"], vec![268, 16, 1, 2], vec![4, 0, 7], vec![21]]
            ),
            "xfn_avxc_n3@1: invalid VEX yyy operand in op 268"
        ],
        vec![
            "avx2-neg-vmovmskpd-raw-root",
            true,
            xav_pol_dump(
                "xfn_avxc_n4",
                1,
                vec![
                    vec![0, "xfn_avxc_n4"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 1],
                    vec![12, 4, 8],
                    vec![142, 5, -16, 7],
                    vec![113, 1, 1, 1],
                    vec![272, 0, 1],
                    vec![3, 5, -16, 0],
                    vec![9, "rt_b_cons"],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "xfn_avxc_n4@9: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ],
        vec![
            "avx2-neg-vmovmskps-r203-retaddr",
            true,
            xav_pol_dump(
                "xfn_avxc_n5",
                2,
                vec![
                    vec![0, "xfn_avxc_n5"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 2],
                    vec![18, 3],
                    vec![20, 7],
                    vec![12, 4, 16],
                    vec![2, 0, 5, 8],
                    vec![79, 0, 0],
                    vec![271, 1, 0],
                    vec![34, 1, 3],
                    vec![1, 3, 1],
                    vec![9, "rt_b_cons"],
                    vec![2, 3, 5, -16],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "xfn_avxc_n5@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ]
    ]
}

/// Build an x86-64 Tier-2 `-v2` dump for loop-carried unique-call `(phi call:C#0 param:grad)` + per-phi heap-clean
/// epoch `pc:*`: `mode` is `'ok` (clean loop), `'no-upd` (backedge omits `mov rdi, rax`), `'hwrite` (heap store before
/// `l.load`), or `'two-calls` (two distinct call sites to callee in the loop).
// local
fn xav_t2_r1074_loop_phi_dump(mode: Symbol) -> Vec<Val> {
    let f15 = vec![
        sym("f64"),
        sym("f64"),
        sym("f64"),
        sym("f64"),
        sym("f64"),
        sym("f64"),
        sym("f64"),
        sym("f64"),
        sym("f64"),
        sym("f64"),
        sym("f64"),
        sym("f64"),
        sym("f64"),
        sym("f64"),
        sym("f64")
    ];
    let cparams = cons(sym("val"), append(f15, vec![sym("f64")]));
    let cabi = vec![vec![sym("raw-f64-v2")], cons(sym("params"), cparams), vec![sym("rets"), sym("val")]];
    let clayout = vec![
        vec![0, sym("val"), sym("gpr"), 0],
        vec![1, sym("f64"), sym("fp"), sym("xmm0")],
        vec![2, sym("f64"), sym("fp"), sym("xmm1")],
        vec![3, sym("f64"), sym("fp"), sym("xmm2")],
        vec![4, sym("f64"), sym("fp"), sym("xmm3")],
        vec![5, sym("f64"), sym("fp"), sym("xmm4")],
        vec![6, sym("f64"), sym("fp"), sym("xmm5")],
        vec![7, sym("f64"), sym("fp"), sym("xmm6")],
        vec![8, sym("f64"), sym("fp"), sym("xmm7")],
        vec![9, sym("f64"), sym("fp"), sym("xmm8")],
        vec![10, sym("f64"), sym("fp"), sym("xmm9")],
        vec![11, sym("f64"), sym("fp"), sym("xmm10")],
        vec![12, sym("f64"), sym("fp"), sym("xmm11")],
        vec![13, sym("f64"), sym("fp"), sym("xmm12")],
        vec![14, sym("f64"), sym("fp"), sym("xmm13")],
        vec![15, sym("f64"), sym("fp"), sym("xmm14")],
        vec![16, sym("f64"), sym("tier2"), 0]
    ];
    let air_cal = vec![
        sym("func"),
        "f_lp",
        vec![
            vec![sym("g"), sym("val")],
            vec![sym("a0"), sym("f64")],
            vec![sym("a1"), sym("f64")],
            vec![sym("a2"), sym("f64")],
            vec![sym("a3"), sym("f64")],
            vec![sym("a4"), sym("f64")],
            vec![sym("a5"), sym("f64")],
            vec![sym("a6"), sym("f64")],
            vec![sym("a7"), sym("f64")],
            vec![sym("a8"), sym("f64")],
            vec![sym("a9"), sym("f64")],
            vec![sym("a10"), sym("f64")],
            vec![sym("a11"), sym("f64")],
            vec![sym("a12"), sym("f64")],
            vec![sym("a13"), sym("f64")],
            vec![sym("a14"), sym("f64")],
            vec![sym("s0"), sym("f64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), vec![sym("conv"), sym("raw-f64-v2")]],
        vec![sym("block"), sym("entry"), None, vec![sym("ret"), sym("g")]]
    ];
    let air_loop = (if al_eq(mode, sym("hwrite")) { vec![
        sym("block"),
        sym("body"),
        vec![vec![sym("bp"), sym("val")]],
        vec![sym("l.store"), vec![sym("type"), sym("f64")], sym("bp"), vec![sym("i"), 59], sym("x")],
        vec![
            sym("="),
            vec![sym("lv"), sym("f64")],
            vec![sym("l.load"), vec![sym("type"), sym("f64")], sym("bp"), vec![sym("i"), 59]]
        ],
        vec![
            sym("="),
            vec![sym("r"), sym("val")],
            vec![
                sym("call"),
                vec![sym("sym"), sym("f_lp")],
                sym("bp"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("lv")
            ],
            vec![sym("attr"), sym("abi"), cabi]
        ],
        vec![sym("jump"), sym("body"), sym("r")]
    ] } else { (if al_eq(mode, sym("two-calls")) { vec![
        sym("block"),
        sym("body"),
        vec![vec![sym("bp"), sym("val")]],
        vec![
            sym("="),
            vec![sym("lv"), sym("f64")],
            vec![sym("l.load"), vec![sym("type"), sym("f64")], sym("bp"), vec![sym("i"), 59]]
        ],
        vec![
            sym("="),
            vec![sym("r0"), sym("val")],
            vec![
                sym("call"),
                vec![sym("sym"), sym("f_lp")],
                sym("bp"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("lv")
            ],
            vec![sym("attr"), sym("abi"), cabi]
        ],
        vec![
            sym("="),
            vec![sym("r"), sym("val")],
            vec![
                sym("call"),
                vec![sym("sym"), sym("f_lp")],
                sym("r0"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("lv")
            ],
            vec![sym("attr"), sym("abi"), cabi]
        ],
        vec![sym("jump"), sym("body"), sym("r")]
    ] } else { vec![
        sym("block"),
        sym("body"),
        vec![vec![sym("bp"), sym("val")]],
        vec![
            sym("="),
            vec![sym("lv"), sym("f64")],
            vec![sym("l.load"), vec![sym("type"), sym("f64")], sym("bp"), vec![sym("i"), 59]]
        ],
        vec![
            sym("="),
            vec![sym("r"), sym("val")],
            vec![
                sym("call"),
                vec![sym("sym"), sym("f_lp")],
                sym("bp"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("lv")
            ],
            vec![sym("attr"), sym("abi"), cabi]
        ],
        vec![sym("jump"), sym("body"), sym("r")]
    ] }) });
    let mir_cal = vec![
        "xfn_f_lp",
        0,
        16,
        0,
        vec![
            vec![0, "xfn_f_lp"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 0],
            vec![12, 4, 8],
            vec![95, 0, 5, 16],
            vec![1, 0, 7],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ],
        None,
        vec![
            sym("ev"),
            1,
            vec![sym("air-fn"), "f_lp"],
            vec![
                sym("tier2-v1"),
                vec![
                    sym("sig"),
                    cons(sym("params"), cparams),
                    vec![sym("rets"), sym("val")],
                    vec![sym("raw-f64-v2")]
                ],
                cons(sym("layout"), clayout),
                1,
                0,
                vec![sym("entry-copy"), 5, 6, vec![0, "s0", 5, 0]],
                vec![sym("calls")]
            ]
        ]
    ];
    let mir_body = (if al_eq(mode, sym("no-upd")) { vec![
        vec![0, "xfn_lp_drv"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 1],
        vec![18, 3],
        vec![12, 4, 16],
        vec![1, 3, 7],
        vec![0, 9801],
        vec![95, 1, 7, 59],
        vec![96, 4, 0, 1],
        vec![9, "xfn_f_lp"],
        vec![1, 7, 3],
        vec![7, 9801]
    ] } else { (if al_eq(mode, sym("hwrite")) { vec![
        vec![0, "xfn_lp_drv"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 0],
        vec![12, 4, 24],
        vec![0, 9801],
        vec![96, 7, 59, 0],
        vec![95, 1, 7, 59],
        vec![96, 4, 0, 1],
        vec![9, "xfn_f_lp"],
        vec![1, 7, 0],
        vec![7, 9801]
    ] } else { (if al_eq(mode, sym("two-calls")) { vec![
        vec![0, "xfn_lp_drv"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 0],
        vec![12, 4, 24],
        vec![0, 9801],
        vec![95, 1, 7, 59],
        vec![96, 4, 0, 1],
        vec![9, "xfn_f_lp"],
        vec![1, 7, 0],
        vec![96, 4, 0, 1],
        vec![9, "xfn_f_lp"],
        vec![1, 7, 0],
        vec![7, 9801]
    ] } else { vec![
        vec![0, "xfn_lp_drv"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 0],
        vec![12, 4, 24],
        vec![0, 9801],
        vec![95, 1, 7, 59],
        vec![96, 4, 0, 1],
        vec![9, "xfn_f_lp"],
        vec![1, 7, 0],
        vec![7, 9801]
    ] }) }) });
    let t2_calls = (if al_eq(mode, sym("no-upd")) { vec![vec![10, "xfn_f_lp", 1, vec![0, "lv", 9]]] } else { (if al_eq(mode, sym("hwrite")) { vec![vec![9, "xfn_f_lp", 1, vec![0, "lv", 8]]] } else { (if al_eq(mode, sym("two-calls")) { vec![vec![8, "xfn_f_lp", 1, vec![0, "lv", 7]], vec![11, "xfn_f_lp", 1, vec![0, "lv", 10]]] } else { vec![vec![8, "xfn_f_lp", 1, vec![0, "lv", 7]]] }) }) });
    vec![
        sym("xa-air-mir-dump-v2"),
        "m4b",
        None,
        vec![
            sym("air-module"),
            "m",
            air_cal,
            vec![
                sym("func"),
                "lp_drv",
                vec![vec![sym("grad"), sym("val")], vec![sym("x"), sym("f64")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs")],
                vec![
                    sym("block"),
                    sym("entry"),
                    vec![vec![sym("grad"), sym("val")], vec![sym("x"), sym("f64")]],
                    vec![sym("jump"), sym("body"), sym("grad")]
                ],
                air_loop
            ]
        ],
        vec![
            mir_cal,
            vec![
                "xfn_lp_drv",
                (if al_eq(mode, sym("no-upd")) { 1 } else { 0 }),
                32,
                0,
                mir_body,
                None,
                vec![
                    sym("ev"),
                    1,
                    vec![sym("air-fn"), "lp_drv"],
                    vec![
                        sym("tier2-v1"),
                        vec![
                            sym("sig"),
                            vec![sym("params"), sym("val"), sym("f64")],
                            vec![sym("rets"), sym("val")],
                            sym("legacy")
                        ],
                        vec![sym("layout"), vec![0, sym("val"), sym("gpr"), 0], vec![1, sym("f64"), sym("fp"), sym("xmm0")]],
                        0,
                        16,
                        vec![sym("entry-copy"), 0, 0],
                        cons(sym("calls"), t2_calls)
                    ]
                ]
            ]
        ]
    ]
}

/// Positive x86-64 Tier-2 loop-carried unique-call `(phi ...)` + `pc:*` fixture (R1074).
// local
fn xav_t2_pos_r1074_loop_phi_cases() -> Vec<Val> {
    vec![vec!["t2-pos-r1074-loop-phi-uniq-call", None, xav_t2_r1074_loop_phi_dump(sym("ok"))]]
}

/// Negative x86-64 Tier-2 loop-carried `(phi ...)` fixtures (R1074): missing backedge update, heap write before load,
/// and two calls to the same callee in one loop.
// local
fn xav_t2_neg_r1074_loop_phi_cases() -> Vec<Val> {
    vec![
        vec![
            "t2-neg-r1074-loop-phi-missing-backedge",
            None,
            xav_t2_r1074_loop_phi_dump(sym("no-upd")),
            "Tier-2 out slot 0 stores token 'inst:8', expected '(load (phi call:f_lp#0 param:grad) 59)' for 'lv'"
        ],
        vec![
            "t2-neg-r1074-loop-phi-heap-write-before-load",
            None,
            xav_t2_r1074_loop_phi_dump(sym("hwrite")),
            "Tier-2 out slot 0 has unmodeled AIR value 'lv'"
        ],
        vec![
            "t2-neg-r1074-loop-phi-two-calls-in-loop",
            None,
            xav_t2_r1074_loop_phi_dump(sym("two-calls")),
            "Tier-2 out slot 0 has unmodeled AIR value 'lv'"
        ]
    ]
}

/// Positive regression for `xav-fx-flag-slot-edge`: `mov rax, [rbp-56]; test al, 7; sete al; movzx rax, al;
/// [nil-init other slots]; test rax, rax; je fail` refines `[rbp-56]` (initially `'nfx`) as a proven fixnum on fallthrough.
// local
fn xav_pol_pos_fx_flag_slot_cases() -> Vec<Val> {
    vec![
        vec![
            "fx-flag-slot-pos-intervening-nil-store",
            None,
            xav_pol_dump(
                "xfn_ffsp1",
                2,
                vec![
                    vec![0, "xfn_ffsp1"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 2],
                    vec![18, 3],
                    vec![20, 7],
                    vec![12, 4, 64],
                    vec![142, 5, -56, 7],
                    vec![2, 0, 5, -56],
                    vec![13, 0, 7],
                    vec![140, "e", 0],
                    vec![141, 0],
                    vec![142, 5, -48, 7],
                    vec![28, 0, 0],
                    vec![5, "e", 9730],
                    vec![2, 1, 5, -56],
                    vec![14, 2, 1, 8],
                    vec![3, 5, -24, 2],
                    vec![9, "rt_b_cons"],
                    vec![0, 9730],
                    vec![4, 0, 7],
                    vec![2, 3, 5, -16],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            )
        ]
    ]
}

/// Adversarial negative regressions for `xav-fx-flag-slot-edge`: intervening overwrite of the tested slot,
/// wrong `setne`+`je` polarity, and clobber of the materialized flag register must all reject with R1 violation.
// local
fn xav_pol_neg_fx_flag_slot_cases() -> Vec<Val> {
    vec![
        vec![
            "fx-flag-slot-neg-intervening-overwrite",
            None,
            xav_pol_dump(
                "xfn_ffsn1",
                2,
                vec![
                    vec![0, "xfn_ffsn1"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 2],
                    vec![18, 3],
                    vec![20, 7],
                    vec![12, 4, 64],
                    vec![4, 6, 7],
                    vec![3, 5, -56, 7],
                    vec![2, 0, 5, -56],
                    vec![13, 0, 7],
                    vec![140, "e", 0],
                    vec![141, 0],
                    vec![3, 5, -56, 6],
                    vec![28, 0, 0],
                    vec![5, "e", 9731],
                    vec![2, 1, 5, -56],
                    vec![14, 2, 1, 8],
                    vec![3, 5, -24, 2],
                    vec![9, "rt_b_cons"],
                    vec![0, 9731],
                    vec![4, 0, 7],
                    vec![2, 3, 5, -16],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "R1 violation"
        ],
        vec![
            "fx-flag-slot-neg-wrong-polarity",
            None,
            xav_pol_dump(
                "xfn_ffsn2",
                2,
                vec![
                    vec![0, "xfn_ffsn2"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 2],
                    vec![18, 3],
                    vec![20, 7],
                    vec![12, 4, 64],
                    vec![142, 5, -56, 7],
                    vec![2, 0, 5, -56],
                    vec![13, 0, 7],
                    vec![140, "ne", 0],
                    vec![141, 0],
                    vec![142, 5, -48, 7],
                    vec![28, 0, 0],
                    vec![5, "e", 9732],
                    vec![2, 1, 5, -56],
                    vec![14, 2, 1, 8],
                    vec![3, 5, -24, 2],
                    vec![9, "rt_b_cons"],
                    vec![0, 9732],
                    vec![4, 0, 7],
                    vec![2, 3, 5, -16],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "R1 violation"
        ],
        vec![
            "fx-flag-slot-neg-flag-clobbered",
            None,
            xav_pol_dump(
                "xfn_ffsn3",
                2,
                vec![
                    vec![0, "xfn_ffsn3"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 2],
                    vec![18, 3],
                    vec![20, 7],
                    vec![12, 4, 64],
                    vec![142, 5, -56, 7],
                    vec![2, 0, 5, -56],
                    vec![13, 0, 7],
                    vec![140, "e", 0],
                    vec![141, 0],
                    vec![4, 0, 1],
                    vec![28, 0, 0],
                    vec![5, "e", 9733],
                    vec![2, 1, 5, -56],
                    vec![14, 2, 1, 8],
                    vec![3, 5, -24, 2],
                    vec![9, "rt_b_cons"],
                    vec![0, 9733],
                    vec![4, 0, 7],
                    vec![2, 3, 5, -16],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "R1 violation"
        ]
    ]
}

/// Positive controls for `xav-fxret-step-noncall` (`op 56/57/61/27` fixnum preservation) and R2-03 SIMD lane extraction
/// (`movdqu` + unaligned high-lane `mov` + `shl 32; sar 32` clearing `cd.adr` on clean raw SIMD spill slots).
// local
fn xav_pol_pos_fxret_adr_cases() -> Vec<Val> {
    vec![
        vec![
            "fxret-pos-op56-src-fixnum-and-neg-shl",
            None,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_fxrp1_cal",
                        0,
                        32,
                        true,
                        vec![vec![0, "xfn_fxrp1_cal"], vec![4, 7, 16], vec![56, 0, 7], vec![61, 0], vec![57, 0], vec![21]]
                    ],
                    vec![
                        "xfn_fxrp1_drv",
                        1,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_fxrp1_drv"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1],
                            vec![18, 3],
                            vec![12, 4, 64],
                            vec![9, "xfn_fxrp1_cal"],
                            vec![4, 11, 1],
                            vec![26, 0, 11],
                            vec![1, 3, 0],
                            vec![4, 7, 0],
                            vec![4, 6, 0],
                            vec![9, "rt_b_cons"],
                            vec![2, 3, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            )
        ],
        vec![
            "r203-pos-simd-lane-shl-clears-adr",
            None,
            xav_pol_dump(
                "xfn_simdl1",
                0,
                vec![
                    vec![0, "xfn_simdl1"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![12, 4, 40],
                    vec![168, 0, 0],
                    vec![98, 5, -40, 0],
                    vec![2, 11, 5, -28],
                    vec![34, 11, 32],
                    vec![36, 11, 32],
                    vec![28, 11, 11],
                    vec![34, 11, 3],
                    vec![1, 0, 11],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            )
        ]
    ]
}

/// Adversarial negative regressions sealing `xav-fxret` soundness bypasses (`jne`/`je` self-fallthrough spoof,
/// inverted `op 56` `mov-rr32` operand) and interprocedural R2-03 address-provenance leaks across `ret` and `call`.
// local
fn xav_pol_neg_fxret_adr_cases() -> Vec<Val> {
    vec![
        vec![
            "fxret-neg-self-fallthrough-jne-spoof",
            None,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_fxrn1_cal",
                        0,
                        32,
                        true,
                        vec![
                            vec![0, "xfn_fxrn1_cal"],
                            vec![1, 0, 7],
                            vec![13, 0, 7],
                            vec![5, "ne", 1],
                            vec![0, 1],
                            vec![21]
                        ]
                    ],
                    vec![
                        "xfn_fxrn1_drv",
                        1,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_fxrn1_drv"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1],
                            vec![18, 3],
                            vec![12, 4, 64],
                            vec![4, 7, 7],
                            vec![9, "xfn_fxrn1_cal"],
                            vec![4, 11, 1],
                            vec![26, 0, 11],
                            vec![1, 3, 0],
                            vec![4, 7, 0],
                            vec![4, 6, 0],
                            vec![9, "rt_b_cons"],
                            vec![2, 3, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            ),
            "R1 violation: raw unboxed value in callee-saved GC root reg"
        ],
        vec![
            "fxret-neg-self-fallthrough-je-spoof",
            None,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_fxrn2_cal",
                        0,
                        32,
                        true,
                        vec![vec![0, "xfn_fxrn2_cal"], vec![1, 0, 7], vec![13, 0, 7], vec![5, "e", 1], vec![0, 1], vec![21]]
                    ],
                    vec![
                        "xfn_fxrn2_drv",
                        1,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_fxrn2_drv"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1],
                            vec![18, 3],
                            vec![12, 4, 64],
                            vec![4, 7, 7],
                            vec![9, "xfn_fxrn2_cal"],
                            vec![4, 11, 1],
                            vec![26, 0, 11],
                            vec![1, 3, 0],
                            vec![4, 7, 0],
                            vec![4, 6, 0],
                            vec![9, "rt_b_cons"],
                            vec![2, 3, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            ),
            "R1 violation: raw unboxed value in callee-saved GC root reg"
        ],
        vec![
            "fxret-neg-op56-movrr32-nonfix-src",
            None,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_fxrn3_cal",
                        0,
                        32,
                        true,
                        vec![vec![0, "xfn_fxrn3_cal"], vec![4, 0, 0], vec![56, 0, 7], vec![21]]
                    ],
                    vec![
                        "xfn_fxrn3_drv",
                        1,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_fxrn3_drv"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1],
                            vec![18, 3],
                            vec![12, 4, 64],
                            vec![4, 7, 7],
                            vec![9, "xfn_fxrn3_cal"],
                            vec![4, 11, 1],
                            vec![26, 0, 11],
                            vec![1, 3, 0],
                            vec![4, 7, 0],
                            vec![4, 6, 0],
                            vec![9, "rt_b_cons"],
                            vec![2, 3, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            ),
            "R1 violation: raw unboxed value in callee-saved GC root reg"
        ],
        vec![
            "r203-neg-ret-leaks-r12-alloc-ptr",
            None,
            xav_pol_dump("xfn_adrn1", 0, vec![vec![0, "xfn_adrn1"], vec![1, 0, 12], vec![21]]),
            "xfn_adrn1@2: address-derived or raw allocation pointer in rax passed to <return>"
        ],
        vec![
            "r203-neg-ret-leaks-masked-retaddr",
            None,
            xav_pol_dump(
                "xfn_adrn2",
                0,
                vec![
                    vec![0, "xfn_adrn2"],
                    vec![18, 5],
                    vec![1, 5, 4],
                    vec![20, 0],
                    vec![2, 0, 5, 8],
                    vec![31, 0, -8],
                    vec![1, 4, 5],
                    vec![19, 5],
                    vec![21]
                ]
            ),
            "xfn_adrn2@8: address-derived or raw allocation pointer in rax passed to <return>"
        ],
        vec![
            "r203-neg-ret-leaks-untag-hdr-ptr",
            None,
            xav_pol_dump("xfn_adrn3", 0, vec![vec![0, "xfn_adrn3"], vec![14, 0, 7, -5], vec![21]]),
            "xfn_adrn3@2: address-derived or raw allocation pointer in rax passed to <return>"
        ],
        vec![
            "r203-neg-call-passes-r12-to-user-fn",
            None,
            xav_pol_fns_dump(
                vec![
                    vec![
                        "xfn_adrn4_sink",
                        1,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_adrn4_sink"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1],
                            vec![18, 3],
                            vec![12, 4, 64],
                            vec![1, 3, 7],
                            vec![4, 7, 0],
                            vec![4, 6, 0],
                            vec![9, "rt_b_cons"],
                            vec![2, 3, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    vec![
                        "xfn_adrn4_drv",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_adrn4_drv"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![1, 7, 12],
                            vec![9, "xfn_adrn4_sink"],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            ),
            "xfn_adrn4_drv@6: address-derived or raw allocation pointer in rdi passed to xfn_adrn4_sink"
        ]
    ]
}

