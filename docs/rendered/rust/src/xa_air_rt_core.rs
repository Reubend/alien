// [Alien pure view (rust) | 27 fns, 0 structs | 0 effectful]

/// Returns M4a core portable runtime static (data ...) forms: formatting tokens, type names, and error messages.
pub fn xa_air_rt_core_data() -> Val {
    vec![
        vec![sym("data"), "rt_d_err_pfx", "string", "LispError: "],
        vec![sym("data"), "rt_d_bt_hdr", "string", "Backtrace:\n"],
        vec![sym("data"), "rt_d_bt_at", "string", "  at "],
        vec![sym("data"), "rt_d_nl", "string", "\n"],
        vec![sym("data"), "rt_d_sp", "string", " "],
        vec![sym("data"), "rt_d_dot", "string", " . "],
        vec![sym("data"), "rt_d_lparen", "string", "("],
        vec![sym("data"), "rt_d_rparen", "string", ")"],
        vec![sym("data"), "rt_d_vec_open", "string", "#("],
        vec![sym("data"), "rt_d_nil", "string", "nil"],
        vec![sym("data"), "rt_d_t", "string", "t"],
        vec![
            sym("data"),
            "rt_d_sym_t_obj",
            "raw",
            vec![0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
        ],
        vec![sym("data"), "rt_d_empty", "string", ""],
        vec![sym("data"), "rt_d_quote", "string", "\""],
        vec![sym("data"), "rt_d_esc_q", "string", "\\\""],
        vec![sym("data"), "rt_d_esc_bs", "string", "\\\\"],
        vec![sym("data"), "rt_d_clo_str", "string", "#<fn>"],
        vec![sym("data"), "rt_d_f64_str", "string", "#<f64>"],
        vec![sym("data"), "rt_d_big_str", "string", "#<bigint>"],
        vec![sym("data"), "rt_d_obj_str", "string", "#<obj>"],
        vec![sym("data"), "rt_d_msg_pair", "string", "Expected pair\n"],
        vec![sym("data"), "rt_d_msg_not_num", "string", "Expected integer\n"],
        vec![sym("data"), "rt_d_msg_not_str", "string", "Expected string\n"],
        vec![sym("data"), "rt_d_msg_not_vec", "string", "Expected vector\n"],
        vec![sym("data"), "rt_d_msg_div_zero", "string", "Division by zero\n"],
        vec![sym("data"), "rt_d_msg_oob", "string", "Index out of bounds\n"],
        vec![
            sym("data"),
            "rt_d_msg_str_big",
            "string",
            "String length limit exceeded (limit 67108864 bytes)\n"
        ],
        vec![sym("data"), "rt_d_msg_arity", "string", "Arity mismatch\n"],
        vec![sym("data"), "rt_d_msg_notfn", "string", "Not callable\n"],
        vec![
            sym("data"),
            "rt_d_msg_gc_oom",
            "string",
            "Out of memory: heap size limit exceeded or cannot map more heap\n"
        ],
        vec![sym("data"), "rt_d_msg_stk_ovf", "string", "Stack overflow\n"],
        vec![sym("data"), "rt_d_msg_append_arg", "string", "append expects lists, got "],
        vec![sym("data"), "rt_d_type_nil", "string", "nil"],
        vec![sym("data"), "rt_d_type_int", "string", "integer"],
        vec![sym("data"), "rt_d_type_pair", "string", "pair"],
        vec![sym("data"), "rt_d_type_str", "string", "string"],
        vec![sym("data"), "rt_d_type_sym", "string", "symbol"],
        vec![sym("data"), "rt_d_type_fn", "string", "function"],
        vec![sym("data"), "rt_d_type_obj", "string", "object"],
        vec![sym("data"), "rt_d_type_vec", "string", "vec"],
        vec![sym("data"), "rt_d_type_f32v", "string", "f32-vec"],
        vec![sym("data"), "rt_d_type_i64v", "string", "i64-vec"],
        vec![sym("data"), "rt_d_type_map", "string", "map"],
        vec![sym("data"), "rt_d_type_i32v", "string", "i32-vec"],
        vec![sym("data"), "rt_d_type_slice", "string", "slice"],
        vec![sym("data"), "rt_d_type_strbuf", "string", "strbuf"],
        vec![sym("data"), "rt_d_type_eb", "string", "ext-bytes"],
        vec![sym("data"), "rt_d_type_mb", "string", "mut-bytes"],
        vec![sym("data"), "rt_d_type_f64", "string", "f64"],
        vec![sym("data"), "rt_d_type_u8v", "string", "u8-vec"],
        vec![sym("data"), "rt_d_type_f64v", "string", "f64-vec"],
        vec![sym("data"), "rt_d_type_pid", "string", "pid"],
        vec![sym("data"), "rt_d_type_struct", "string", "struct"],
        vec![sym("data"), "rt_d_msg_user", "string", "Runtime error"],
        vec![sym("data"), "rt_d_msg_error", "string", "error"],
        vec![sym("data"), "rt_d_msg_type", "string", "Runtime type error\n"],
        vec![
            sym("data"),
            "rt_d_msg_i64raw_ovf",
            "string",
            "i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\n"
        ],
        vec![
            sym("data"),
            "rt_d_msg_i64ovf",
            "string",
            "i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)\n"
        ],
        vec![sym("data"), "rt_d_msg_i64ty_pair", "string", "Type error: expected i64, got pair\n"],
        vec![sym("data"), "rt_d_msg_i64ty_str", "string", "Type error: expected i64, got string\n"],
        vec![sym("data"), "rt_d_msg_i64ty_sym", "string", "Type error: expected i64, got symbol\n"],
        vec![sym("data"), "rt_d_msg_i64ty_fn", "string", "Type error: expected i64, got function\n"],
        vec![sym("data"), "rt_d_msg_i64ty_vec", "string", "Type error: expected i64, got vec\n"],
        vec![sym("data"), "rt_d_msg_i64ty_f32v", "string", "Type error: expected i64, got f32-vec\n"],
        vec![sym("data"), "rt_d_msg_i64ty_i64v", "string", "Type error: expected i64, got i64-vec\n"],
        vec![sym("data"), "rt_d_msg_i64ty_map", "string", "Type error: expected i64, got map\n"],
        vec![sym("data"), "rt_d_msg_i64ty_i32v", "string", "Type error: expected i64, got i32-vec\n"],
        vec![sym("data"), "rt_d_msg_i64ty_slice", "string", "Type error: expected i64, got slice\n"],
        vec![sym("data"), "rt_d_msg_i64ty_f64", "string", "Type error: expected i64, got f64\n"],
        vec![sym("data"), "rt_d_msg_i64ty_u8v", "string", "Type error: expected i64, got u8-vec\n"],
        vec![sym("data"), "rt_d_msg_i64ty_f64v", "string", "Type error: expected i64, got f64-vec\n"],
        vec![sym("data"), "rt_d_msg_i64ty_pid", "string", "Type error: expected i64, got pid\n"],
        vec![sym("data"), "rt_d_msg_i64ty_struct", "string", "Type error: expected i64, got struct\n"],
        vec![sym("data"), "rt_d_msg_i64ty_obj", "string", "Type error: expected i64, got object\n"],
        vec![sym("data"), "rt_d_msg_i64ty_nil", "string", "Type error: expected i64, got nil\n"],
        vec![sym("data"), "rt_d_msg_i64ty_int", "string", "Type error: expected i64, got integer\n"],
        vec![sym("data"), "rt_d_ar_pfx", "string", "Arity mismatch: "],
        vec![sym("data"), "rt_d_ar_expects", "string", " expects "],
        vec![sym("data"), "rt_d_ar_arg", "string", " argument"],
        vec![sym("data"), "rt_d_ar_s", "string", "s"],
        vec![sym("data"), "rt_d_ar_got", "string", ", got "],
        vec![sym("data"), "rt_d_msg_sb_cap", "string", "Capability violation"],
        vec![sym("data"), "rt_d_msg_fuel", "string", "Sandbox fuel exhausted"],
        vec![sym("data"), "rt_d_msg_catch_depth", "string", "Catch-return nesting depth exceeded"],
        vec![sym("data"), "rt_d_efs_sapp", "string", "string-append expects strings, got "],
        vec![sym("data"), "rt_d_ef_len", "string", "len expects str, vec, map, slice, or list, got "],
        vec![sym("data"), "rt_d_ef_at", "string", "at expects str, list, vec, typed vec, or slice, got "],
        vec![sym("data"), "rt_d_ef_put", "string", "put expects vec, typed vec, f64-vec, or map, got "],
        vec![sym("data"), "rt_d_ef_int", "string", "int expects integer, str, or f64, got "],
        vec![sym("data"), "rt_d_ef_sym", "string", "sym expects str, sym, or slice, got "],
        vec![sym("data"), "rt_d_ef_vref", "string", "vec-ref expects vec, got "],
        vec![sym("data"), "rt_d_ef_vset", "string", "vec-set expects vec, got "],
        vec![sym("data"), "rt_d_ef_f64", "string", "expected an f64 value, got "],
        vec![sym("data"), "rt_d_ef_f64v", "string", "f64-vec operation expects an f64-vec, got "],
        vec![sym("data"), "rt_d_ef_f32v", "string", "f32-vec operation expects an f32-vec, got "],
        vec![sym("data"), "rt_d_ef_i32v", "string", "i32-vec operation expects an i32-vec, got "],
        vec![sym("data"), "rt_d_ef_u8v", "string", "u8-vec operation expects a u8-vec, got "],
        vec![sym("data"), "rt_d_ef_i64v", "string", "i64-vec operation expects an i64-vec, got "],
        vec![
            sym("data"),
            "rt_d_ef_aplist",
            "string",
            "apply expects a proper list as its last argument, got "
        ],
        vec![sym("data"), "rt_d_ef_vsz1", "string", "Vector size out of range (valid sizes are 0 to "],
        vec![sym("data"), "rt_d_ef_vsz2", "string", " elements)\n"],
        vec![
            sym("data"),
            "rt_d_ef_vsz_33m",
            "string",
            "Vector size out of range (valid sizes are 0 to 33554432 elements)\n"
        ],
        vec![
            sym("data"),
            "rt_d_ef_vsz_134m",
            "string",
            "Vector size out of range (valid sizes are 0 to 134217724 elements)\n"
        ],
        vec![
            sym("data"),
            "rt_d_ef_vsz_268m",
            "string",
            "Vector size out of range (valid sizes are 0 to 268435456 elements)\n"
        ],
        vec![sym("data"), "rt_d_prof_hdr", "string", "PROFILE_TOP:\n"],
        vec![sym("data"), "rt_d_prof_at", "string", "  at "],
        vec![sym("data"), "rt_d_prof_calls", "string", " calls="],
        vec![sym("data"), "rt_d_prof_cyc", "string", " cycles="],
        vec![sym("data"), "rt_d_profj_hdr", "string", "{\"profile\":["],
        vec![sym("data"), "rt_d_profj_fn", "string", "{\"fn\":\""],
        vec![sym("data"), "rt_d_profj_calls", "string", "\",\"calls\":"],
        vec![sym("data"), "rt_d_profj_cyc", "string", ",\"cycles\":"],
        vec![sym("data"), "rt_d_profj_rbrace", "string", "}"],
        vec![sym("data"), "rt_d_profj_comma", "string", ","],
        vec![sym("data"), "rt_d_profj_end", "string", "]}\n"],
        vec![sym("data"), "rt_d_profj_esc_q", "string", "\\\""],
        vec![sym("data"), "rt_d_profj_esc_bs", "string", "\\\\"],
        vec![sym("data"), "rt_d_profj_ufffd", "string", "\\ufffd"],
        vec![sym("data"), "rt_d_env_profjson", "string", "ALIEN_PROFILE_JSON="],
        vec![sym("data"), "rt_d_env_gcstats", "string", "ALIEN_GC_STATS="],
        vec![sym("data"), "rt_d_env_noavx2", "string", "ALIEN_NO_AVX2="]
    ]
}

/// Core I/O and error-trap routines rt_write_all through rt_fatal_str (part 1 of 4 of xa-air-rt-core-io-err-routines).
// local
fn xa_air_rt_core_io_err_part_1() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_write_all",
            vec![vec![sym("fd"), sym("i64")], vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("off"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("off"), sym("n")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sys"),
                                    sym("write"),
                                    sym("fd"),
                                    vec![sym("+"), sym("buf"), sym("off")],
                                    vec![sym("-"), sym("n"), sym("off")]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("rc"), -4],
                            vec![sym("continue")],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("rc"), 0],
                                vec![sym("break")],
                                vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("rc")]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_write_cstr",
            vec![vec![sym("fd"), sym("i64")], vec![sym("s"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("obj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]],
                    vec![sym("buf"), sym("i64"), vec![sym("+"), sym("obj"), 16]]
                ],
                vec![sym("call-void"), "rt_write_all", sym("fd"), sym("buf"), sym("slen")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_write_raw_cstr",
            vec![vec![sym("fd"), sym("i64")], vec![sym("p"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("n"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![
                        sym("!="),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p")], sym("n")]
                        ],
                        0
                    ],
                    vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                ],
                vec![sym("call-void"), "rt_write_all", sym("fd"), sym("p"), sym("n")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_bt_scan_tbl",
            vec![
                vec![sym("ret_addr"), sym("i64")],
                vec![sym("tbl"), sym("i64")],
                vec![sym("end_addr"), sym("i64")],
                vec![sym("best"), sym("ptr")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("tbl"), 0], vec![sym("u>="), sym("ret_addr"), sym("end_addr")]],
                vec![sym("ret")]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("best_start"), sym("i64"), vec![sym("load"), sym("i64"), sym("best"), 0]],
                    vec![sym("best_name"), sym("i64"), vec![sym("load"), sym("i64"), sym("best"), 8]],
                    vec![sym("cur"), sym("i64"), sym("tbl")]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0], 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("name"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                            vec![sym("clo"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("clo"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("fn_start"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("clo")], 8]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("u<"), sym("fn_start"), sym("ret_addr")],
                                        vec![sym("u>"), sym("fn_start"), sym("best_start")]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("best_start"), sym("fn_start")],
                                        vec![sym("set!"), sym("best_name"), sym("name")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("bar_va"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("bar_va"), 0],
                                        vec![sym("u<"), sym("bar_va"), sym("ret_addr")],
                                        vec![sym("u>"), sym("bar_va"), sym("best_start")]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("best_start"), sym("bar_va")],
                                        vec![sym("set!"), sym("best_name"), 0]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("cur"), vec![sym("+"), sym("cur"), 24]]
                ],
                vec![sym("store"), sym("i64"), sym("best"), 0, sym("best_start")],
                vec![sym("store"), sym("i64"), sym("best"), 8, sym("best_name")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_bt_scan_tbl2",
            vec![
                vec![sym("ret_addr"), sym("i64")],
                vec![sym("tbl"), sym("i64")],
                vec![sym("end_addr"), sym("i64")],
                vec![sym("best"), sym("ptr")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("tbl"), 0], vec![sym("u>="), sym("ret_addr"), sym("end_addr")]],
                vec![sym("ret")]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("best_start"), sym("i64"), vec![sym("load"), sym("i64"), sym("best"), 0]],
                    vec![sym("best_name"), sym("i64"), vec![sym("load"), sym("i64"), sym("best"), 8]],
                    vec![sym("cur"), sym("i64"), sym("tbl")]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0], 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("name"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                            vec![
                                sym("fn_start"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("fn_start"), 0],
                                vec![sym("u<"), sym("fn_start"), sym("ret_addr")],
                                vec![sym("u>"), sym("fn_start"), sym("best_start")]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("best_start"), sym("fn_start")],
                                vec![
                                    sym("set!"),
                                    sym("best_name"),
                                    vec![sym("if"), vec![sym("=="), sym("name"), 1], 0, sym("name")]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("cur"), vec![sym("+"), sym("cur"), 16]]
                ],
                vec![sym("store"), sym("i64"), sym("best"), 0, sym("best_start")],
                vec![sym("store"), sym("i64"), sym("best"), 8, sym("best_name")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_bt_scan_any",
            vec![
                vec![sym("ret_addr"), sym("i64")],
                vec![sym("tbl"), sym("i64")],
                vec![sym("end_addr"), sym("i64")],
                vec![sym("best"), sym("ptr")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("tbl"), 0], vec![sym("u>="), sym("ret_addr"), sym("end_addr")]],
                vec![sym("ret")]
            ],
            vec![
                sym("let"),
                vec![vec![sym("cur"), sym("i64"), sym("tbl")]],
                vec![
                    sym("while"),
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0], 0],
                    vec![sym("set!"), sym("cur"), vec![sym("+"), sym("cur"), 24]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("magic"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("magic"), 1112817987],
                        vec![
                            sym("tailcall"),
                            "rt_bt_scan_tbl2",
                            sym("ret_addr"),
                            vec![sym("+"), sym("cur"), 24],
                            sym("end_addr"),
                            sym("best")
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("magic"), 1112817986],
                            vec![
                                sym("tailcall"),
                                "rt_bt_scan_tbl",
                                sym("ret_addr"),
                                vec![sym("+"), sym("cur"), 24],
                                sym("end_addr"),
                                sym("best")
                            ],
                            vec![sym("tailcall"), "rt_bt_scan_tbl", sym("ret_addr"), sym("tbl"), sym("end_addr"), sym("best")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_print_backtrace",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("fp"), sym("i64"), vec![sym("fp-get")]],
                    vec![sym("depth"), sym("i64"), 0],
                    vec![sym("printed"), sym("i64"), 0],
                    vec![sym("steps"), sym("i64"), 0],
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![sym("aot_exp"), sym("i64"), vec![sym("sym-addr"), "xa_exports_table"]],
                    vec![sym("aot_end"), sym("i64"), vec![sym("sym-addr"), "xa_init_program"]],
                    vec![sym("best"), sym("ptr"), vec![sym("alloca"), 16]]
                ],
                vec![
                    sym("while"),
                    vec![
                        sym("and"),
                        vec![sym("u>="), sym("fp"), 4096],
                        vec![sym("=="), vec![sym("and"), sym("fp"), 7], 0],
                        vec![sym("<"), sym("depth"), 24],
                        vec![sym("<"), sym("steps"), 4096]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ret_addr"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 8]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), sym("best"), 0, 0],
                        vec![sym("store"), sym("i64"), sym("best"), 8, 0],
                        vec![
                            sym("call-void"),
                            "rt_bt_scan_any",
                            sym("ret_addr"),
                            sym("aot_exp"),
                            sym("aot_end"),
                            sym("best")
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("tc"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("jit_exp"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 296]], 0]
                                    ],
                                    vec![
                                        sym("jit_end"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 304]], 0]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("jit_exp"), 0],
                                    vec![
                                        sym("call-void"),
                                        "rt_bt_scan_any",
                                        sym("ret_addr"),
                                        sym("jit_exp"),
                                        sym("jit_end"),
                                        sym("best")
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("name"), sym("i64"), vec![sym("load"), sym("i64"), sym("best"), 8]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("name"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("printed"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("set!"), sym("printed"), 1],
                                            vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_bt_hdr"]]
                                        ]
                                    ],
                                    vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_bt_at"]],
                                    vec![sym("call-void"), "rt_write_raw_cstr", 2, sym("name")],
                                    vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_nl"]],
                                    vec![sym("set!"), sym("depth"), vec![sym("+"), sym("depth"), 1]]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("prev_fp"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("u<="), sym("prev_fp"), sym("fp")],
                                    vec![sym("u>"), vec![sym("-"), sym("prev_fp"), sym("fp")], 16777216],
                                    vec![sym("!="), vec![sym("and"), sym("prev_fp"), 7], 0]
                                ],
                                vec![sym("break")]
                            ],
                            vec![sym("set!"), sym("fp"), sym("prev_fp")],
                            vec![sym("set!"), sym("steps"), vec![sym("+"), sym("steps"), 1]]
                        ]
                    ]
                ],
                vec![sym("ret"), sym("printed")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fatal_nl",
            vec![vec![sym("msg"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("obj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("msg")], 2]],
                    vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("n"), 0],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("obj")], vec![sym("+"), 15, sym("n")]]
                            ],
                            10
                        ],
                        vec![sym("ret")]
                    ]
                ],
                vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_nl"]]
            ]
        ]
    ]
}

/// Core I/O and error-trap routines rt_restore_heap_regs and rt_fatal_str (part 1b of xa-air-rt-core-io-err-routines).
// local
fn xa_air_rt_core_io_err_part_1b() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_restore_heap_regs",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("aarch64"), vec![sym("ret")]],
                vec![
                    sym("portable"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                            vec![
                                sym("sb_fp"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("tc"), 0],
                                        vec![
                                            sym("!="),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 320]], 0],
                                            0
                                        ]
                                    ],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 344]], 0],
                                    0
                                ]
                            ],
                            vec![
                                sym("ct"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("tc"), 0],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 208]], 0],
                                    0
                                ]
                            ],
                            vec![
                                sym("ct_fp"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("u>="), sym("ct"), 4096],
                                        vec![sym("=="), vec![sym("and"), sym("ct"), 7], 0]
                                    ],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ct")], 8],
                                    0
                                ]
                            ],
                            vec![sym("cur_fp"), sym("i64"), vec![sym("fp-get")]],
                            vec![sym("child_fp"), sym("i64"), 0],
                            vec![
                                sym("stop0"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("u>"), sym("sb_fp"), sym("cur_fp")], sym("sb_fp"), 0]
                            ],
                            vec![
                                sym("stop_fp"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("u>"), sym("ct_fp"), sym("cur_fp")],
                                        vec![sym("or"), vec![sym("=="), sym("stop0"), 0], vec![sym("u<"), sym("ct_fp"), sym("stop0")]]
                                    ],
                                    sym("ct_fp"),
                                    sym("stop0")
                                ]
                            ],
                            vec![sym("steps"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![
                                sym("and"),
                                vec![sym("u>="), sym("cur_fp"), 4096],
                                vec![sym("=="), vec![sym("and"), sym("cur_fp"), 7], 0],
                                vec![sym("<"), sym("steps"), 65536],
                                vec![sym("or"), vec![sym("=="), sym("stop_fp"), 0], vec![sym("u<"), sym("cur_fp"), sym("stop_fp")]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("hdr"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur_fp"), 8]], 0]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("shr"), sym("hdr"), 8], 5921370],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("q12"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("hdr"), 4], 15]],
                                            vec![sym("q13"), sym("i64"), vec![sym("and"), sym("hdr"), 15]],
                                            vec![
                                                sym("q12_ok"),
                                                sym("b1"),
                                                vec![
                                                    sym("or"),
                                                    vec![sym("=="), sym("q12"), 0],
                                                    vec![sym("and"), vec![sym(">="), sym("q12"), 2], vec![sym("<="), sym("q12"), 6]]
                                                ]
                                            ],
                                            vec![
                                                sym("q13_ok"),
                                                sym("b1"),
                                                vec![
                                                    sym("or"),
                                                    vec![sym("=="), sym("q13"), 0],
                                                    vec![sym("and"), vec![sym(">="), sym("q13"), 2], vec![sym("<="), sym("q13"), 6]]
                                                ]
                                            ],
                                            vec![
                                                sym("max_q"),
                                                sym("i64"),
                                                vec![sym("if"), vec![sym(">"), sym("q12"), sym("q13")], sym("q12"), sym("q13")]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                sym("q12_ok"),
                                                sym("q13_ok"),
                                                vec![sym("or"), vec![sym("!="), sym("q12"), 0], vec![sym("!="), sym("q13"), 0]],
                                                vec![sym("or"), vec![sym("=="), sym("q12"), 0], vec![sym("!="), sym("q12"), sym("q13")]],
                                                vec![sym("!="), sym("child_fp"), 0],
                                                vec![
                                                    sym("u>="),
                                                    vec![sym("-"), sym("cur_fp"), sym("child_fp")],
                                                    vec![sym("+"), vec![sym("shl"), sym("max_q"), 3], 8]
                                                ]
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur_fp"), 8]], 0, 0],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("q12"), 0],
                                                    vec![
                                                        sym("hp-set"),
                                                        vec![
                                                            sym("load"),
                                                            sym("i64"),
                                                            vec![sym("i64->ptr"), vec![sym("-"), sym("cur_fp"), vec![sym("shl"), sym("q12"), 3]]],
                                                            0
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("q13"), 0],
                                                    vec![
                                                        sym("hl-set"),
                                                        vec![
                                                            sym("load"),
                                                            sym("i64"),
                                                            vec![sym("i64->ptr"), vec![sym("-"), sym("cur_fp"), vec![sym("shl"), sym("q13"), 3]]],
                                                            0
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("prev_fp"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_fp")], 0]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("u<="), sym("prev_fp"), sym("cur_fp")],
                                        vec![sym("u>"), vec![sym("-"), sym("prev_fp"), sym("cur_fp")], 16777216],
                                        vec![sym("!="), vec![sym("and"), sym("prev_fp"), 7], 0]
                                    ],
                                    vec![sym("break")]
                                ],
                                vec![sym("set!"), sym("child_fp"), sym("cur_fp")],
                                vec![sym("set!"), sym("cur_fp"), sym("prev_fp")],
                                vec![sym("set!"), sym("steps"), vec![sym("+"), sym("steps"), 1]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fatal_str",
            vec![vec![sym("msg"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_restore_heap_regs"],
            vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_err_pfx"]],
            vec![sym("call-void"), "rt_write_cstr", 2, sym("msg")],
            vec![sym("call-void"), "rt_fatal_nl", sym("msg")],
            vec![sym("call-void"), "rt_print_backtrace"],
            vec![sym("sys-void"), sym("exit_group"), 1],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_fatal_str_plain",
            vec![vec![sym("msg"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_restore_heap_regs"],
            vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_err_pfx"]],
            vec![sym("call-void"), "rt_write_cstr", 2, sym("msg")],
            vec![sym("call-void"), "rt_fatal_nl", sym("msg")],
            vec![sym("call-void"), "rt_print_backtrace"],
            vec![sym("sys-void"), sym("exit_group"), 1],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_freeze_noop",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_cli_noop_id",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), sym("x")]
        ],
        vec![
            sym("routine"),
            "rt_apply_list_zero",
            vec![vec![sym("clo"), sym("val")], vec![sym("args"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("val->i64"), sym("args")], 7],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_arity"], vec![sym("ret"), vec![None]]]
            ],
            vec![sym("tailcall"), "rt_call_clo", sym("clo"), 0, 0]
        ],
        vec![
            sym("routine"),
            "rt_intern_t_only",
            vec![vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("p"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_sym_t_obj"]]]
                    ]
                ],
                vec![sym("store"), sym("i64"), sym("p"), 0, 8216],
                vec![sym("store"), sym("val"), sym("p"), 8, vec![sym("data"), "rt_d_t"]],
                vec![sym("store"), sym("i64"), sym("p"), 16, 0],
                vec![sym("store"), sym("i64"), sym("p"), 24, 0],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), vec![sym("ptr->i64"), sym("p")], 3]]]
            ]
        ]
    ]
}

/// Core I/O and error-trap routines rt_type_name through rt_err_i64raw_ovf (part 2 of 4 of xa-air-rt-core-io-err-routines).
// local
fn xa_air_rt_core_io_err_part_2() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_type_name",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("word"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                    vec![sym("tag"), sym("i64"), vec![sym("and"), sym("word"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("tag"), 0], vec![sym("=="), sym("tag"), 6]],
                    vec![sym("ret"), vec![sym("data"), "rt_d_type_int"]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tag"), 1],
                    vec![sym("ret"), vec![sym("data"), "rt_d_type_pair"]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tag"), 2],
                    vec![sym("ret"), vec![sym("data"), "rt_d_type_str"]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tag"), 3],
                    vec![sym("ret"), vec![sym("data"), "rt_d_type_sym"]]
                ],
                vec![sym("if"), vec![sym("=="), sym("tag"), 4], vec![sym("ret"), vec![sym("data"), "rt_d_type_fn"]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tag"), 5],
                    vec![
                        sym("if"),
                        vec![sym("u<"), sym("word"), 4096],
                        vec![sym("ret"), vec![sym("data"), "rt_d_type_obj"]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("kind"),
                                    sym("i64"),
                                    vec![
                                        sym("and"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("word"), 5]], 0],
                                        248
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("kind"), 104],
                                vec![sym("ret"), vec![sym("data"), "rt_d_type_vec"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("kind"), 88],
                                vec![sym("ret"), vec![sym("data"), "rt_d_type_f32v"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("kind"), 136],
                                vec![sym("ret"), vec![sym("data"), "rt_d_type_i64v"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("kind"), 168],
                                vec![sym("ret"), vec![sym("data"), "rt_d_type_map"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("kind"), 184],
                                vec![sym("ret"), vec![sym("data"), "rt_d_type_i32v"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("kind"), 200],
                                vec![sym("ret"), vec![sym("data"), "rt_d_type_slice"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("kind"), 208],
                                vec![sym("ret"), vec![sym("data"), "rt_d_type_strbuf"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("kind"), 64],
                                vec![sym("ret"), vec![sym("data"), "rt_d_type_eb"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("kind"), 96],
                                vec![sym("ret"), vec![sym("data"), "rt_d_type_mb"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("kind"), 216],
                                vec![sym("ret"), vec![sym("data"), "rt_d_type_f64"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("kind"), 248],
                                vec![sym("ret"), vec![sym("data"), "rt_d_type_u8v"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("kind"), 56],
                                vec![sym("ret"), vec![sym("data"), "rt_d_type_f64v"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("kind"), 72],
                                vec![sym("ret"), vec![sym("data"), "rt_d_type_pid"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("=="), sym("kind"), 120], vec![sym("=="), sym("kind"), 152]],
                                vec![sym("ret"), vec![sym("data"), "rt_d_type_struct"]]
                            ],
                            vec![sym("ret"), vec![sym("data"), "rt_d_type_obj"]]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("data"), "rt_d_type_nil"]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_err_pair",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_pair"]]
        ],
        vec![
            sym("routine"),
            "rt_err_pair_val",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_err_pair"],
            vec![sym("ret"), vec![None]]
        ],
        vec![
            sym("routine"),
            "rt_err_not_num",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_not_num"]]
        ],
        vec![
            sym("routine"),
            "rt_err_not_str",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_not_str"]]
        ],
        vec![
            sym("routine"),
            "rt_err_not_vec",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_not_vec"]]
        ],
        vec![
            sym("routine"),
            "rt_div_zero",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_div_zero"]]
        ],
        vec![
            sym("routine"),
            "rt_prim_oob",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_oob"]]
        ],
        vec![
            sym("routine"),
            "rt_prim_oob_val",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_prim_oob"],
            vec![sym("ret"), vec![None]]
        ],
        vec![
            sym("routine"),
            "rt_err_str_big",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_str_big"]]
        ],
        vec![
            sym("routine"),
            "rt_err_str_big_val",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_err_str_big"],
            vec![sym("ret"), vec![None]]
        ],
        vec![
            sym("routine"),
            "rt_err_arity",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_arity"]]
        ],
        vec![
            sym("routine"),
            "rt_err_notfn",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_notfn"]]
        ],
        vec![
            sym("routine"),
            "rt_gc_oom",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_gc_oom"]]
        ],
        vec![
            sym("routine"),
            "rt_sb_stack_err",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_stk_ovf"]]
        ],
        vec![
            sym("routine"),
            "rt_err_user",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_user"]]
        ],
        vec![
            sym("routine"),
            "rt_err_type",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_type"]]
        ],
        vec![
            sym("routine"),
            "rt_err_type_val",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_err_type"],
            vec![sym("ret"), vec![None]]
        ],
        vec![
            sym("routine"),
            "rt_err_not_str_val",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_err_not_str"],
            vec![sym("ret"), vec![None]]
        ],
        vec![
            sym("routine"),
            "rt_err_not_num_val",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_err_not_num"],
            vec![sym("ret"), vec![None]]
        ],
        vec![
            sym("routine"),
            "rt_err_i64raw_ovf",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_i64raw_ovf"]]
        ]
    ]
}

/// Core I/O and error-trap routines rt_err_i64_msg through rt_clo_name (part 3 of 4 of xa-air-rt-core-io-err-routines).
// local
fn xa_air_rt_core_io_err_part_3() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_err_i64_msg",
            vec![vec![sym("w"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 6],
                    vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ovf"]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 0],
                    vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_int"]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 1],
                    vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_pair"]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 2],
                    vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_str"]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 3],
                    vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_sym"]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 4],
                    vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_fn"]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 5],
                    vec![
                        sym("if"),
                        vec![sym("u<"), sym("w"), 4096],
                        vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_obj"]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("sub"),
                                    sym("i64"),
                                    vec![
                                        sym("and"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                        248
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sub"), 104],
                                vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_vec"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sub"), 88],
                                vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_f32v"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sub"), 136],
                                vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_i64v"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sub"), 168],
                                vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_map"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sub"), 184],
                                vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_i32v"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sub"), 200],
                                vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_slice"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sub"), 96],
                                vec![sym("ret"), vec![sym("data"), "rt_d_type_mb"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sub"), 216],
                                vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_f64"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sub"), 248],
                                vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_u8v"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sub"), 56],
                                vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_f64v"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sub"), 72],
                                vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_pid"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("=="), sym("sub"), 120], vec![sym("=="), sym("sub"), 152]],
                                vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_struct"]]
                            ],
                            vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_obj"]]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("data"), "rt_d_msg_i64ty_nil"]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_err_i64_val",
            vec![vec![sym("w"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("call"), "rt_err_i64_msg", sym("w")]]
        ],
        vec![
            sym("routine"),
            "rt_sb_cap_err",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_sb_cap"]]
        ],
        vec![
            sym("routine"),
            "rt_sandbox_fuel_err",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_fuel"]]
        ],
        vec![
            sym("routine"),
            "rt_sb_charge",
            vec![vec![sym("cost"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 320]], 0],
                        2
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("cur"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 328]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("cur"), sym("cost")],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 328]], 0, -1],
                                vec![sym("call-void"), "rt_sandbox_fuel_err"],
                                vec![sym("ret")]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 328]],
                            0,
                            vec![sym("-"), sym("cur"), sym("cost")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_err_catch_depth",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_catch_depth"]]
        ],
        vec![
            sym("routine"),
            "rt_rem_slot",
            vec![vec![sym("slot_addr"), sym("i64")], vec![sym("vw"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_arena_unwind_to",
            vec![vec![sym("fp"), sym("i64")], vec![sym("cb"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_val_to_i64",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), 0]]
                ],
                vec![sym("ret"), vec![sym("sar"), sym("w"), 3]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_val_to_raw_i64",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_val_to_i64", sym("x")]
        ],
        vec![
            sym("routine"),
            "rt_i64_to_val",
            vec![vec![sym("x"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("s"), sym("i64"), vec![sym("shl"), sym("x"), 3]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("sar"), sym("s"), 3], sym("x")],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_i64raw_ovf"], vec![sym("ret"), vec![None]]]
                ],
                vec![sym("ret"), vec![sym("i64->val"), sym("s")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_err_expects",
            vec![vec![sym("pfx"), sym("val")], vec![sym("w"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noreturn")],
            vec![sym("call-void"), "rt_restore_heap_regs"],
            vec![
                sym("let"),
                vec![vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("pfx")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("pw"), 7], 2],
                        vec![sym("u<"), sym("pw"), 4096]
                    ],
                    vec![sym("tailcall"), "rt_err_type"]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("hdr"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("pw"), 2]], 0]
                        ],
                        vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]],
                        vec![
                            sym("slen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("pw"), 6]], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("hdr"), 255], 16],
                            vec![sym("!="), vec![sym("and"), sym("totb"), 7], 0],
                            vec![sym("u>"), sym("slen"), 256],
                            vec![sym("u<"), sym("totb"), vec![sym("+"), sym("slen"), 16]]
                        ],
                        vec![sym("tailcall"), "rt_err_type"]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ty"), sym("val"), vec![sym("call"), "rt_type_name", vec![sym("i64->val"), sym("w")]]],
                            vec![sym("m1"), sym("val"), vec![sym("call"), "rt_str_append2", sym("pfx"), sym("ty")]],
                            vec![
                                sym("m2"),
                                sym("val"),
                                vec![sym("call"), "rt_str_append2", sym("m1"), vec![sym("data"), "rt_d_nl"]]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_fatal_str", sym("m2")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_clo_name_in_table",
            vec![vec![sym("w"), sym("i64")], vec![sym("tbl"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("cur"), sym("i64"), sym("tbl")]],
                vec![sym("if"), vec![sym("=="), sym("cur"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("while"),
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0], 0],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8], 4],
                            sym("w")
                        ],
                        vec![sym("ret"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]
                    ],
                    vec![sym("set!"), sym("cur"), vec![sym("+"), sym("cur"), 24]]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_clo_name",
            vec![vec![sym("clo"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("clo")]],
                    vec![
                        sym("name"),
                        sym("i64"),
                        vec![sym("call"), "rt_clo_name_in_table", sym("w"), vec![sym("sym-addr"), "xa_exports_table"]]
                    ],
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("=="), sym("name"), 0], vec![sym("!="), sym("tc"), 0]],
                    vec![
                        sym("progn"),
                        vec![
                            sym("set!"),
                            sym("name"),
                            vec![
                                sym("call"),
                                "rt_clo_name_in_table",
                                sym("w"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 296]], 0]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("node"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]], 0]
                                ]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("and"), vec![sym("=="), sym("name"), 0], vec![sym("!="), sym("node"), 0]],
                                vec![
                                    sym("set!"),
                                    sym("name"),
                                    vec![
                                        sym("call"),
                                        "rt_clo_name_in_table",
                                        sym("w"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554376]], 0]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("node"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554424]], 0]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("nm"), sym("val"), vec![sym("data"), "rt_d_type_fn"]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("name"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("n"), sym("i64"), 0]],
                            vec![
                                sym("while"),
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("name")], sym("n")]
                                    ],
                                    0
                                ],
                                vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("n"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("nm"), vec![sym("call"), "rt_str_alloc", sym("n")]],
                                    vec![
                                        sym("memcpy"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("nm")], 2], 16]],
                                        vec![sym("i64->ptr"), sym("name")],
                                        sym("n")
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret"), sym("nm")]
                ]
            ]
        ]
    ]
}

/// Core I/O and error-trap routines rt_core_fmt_u64 through rt_err_len_type (part 4 of 4 of xa-air-rt-core-io-err-routines).
// local
fn xa_air_rt_core_io_err_part_4() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_core_fmt_u64",
            vec![vec![sym("u"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("buf_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 24]]],
                    vec![sym("i"), sym("i64"), 24],
                    vec![sym("v"), sym("i64"), sym("u")]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("v"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("i"), 23],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("buf_i")],
                            23,
                            vec![sym("trunc"), sym("i8"), 48]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("v"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("q"), sym("i64"), vec![sym("udiv"), sym("v"), 10]],
                                vec![sym("r"), sym("i64"), vec![sym("urem"), sym("v"), 10]]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("-"), sym("i"), 1]],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("buf_i")],
                                sym("i"),
                                vec![sym("trunc"), sym("i8"), vec![sym("+"), 48, sym("r")]]
                            ],
                            vec![sym("set!"), sym("v"), sym("q")]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("n"), sym("i64"), vec![sym("-"), 24, sym("i")]],
                        vec![sym("s"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("n")]]
                    ],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2], 16]],
                        vec![sym("i64->ptr"), vec![sym("+"), sym("buf_i"), sym("i")]],
                        sym("n")
                    ],
                    vec![sym("ret"), sym("s")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_err_arity_clo",
            vec![vec![sym("clo"), sym("val")], vec![sym("got"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noreturn")],
            vec![sym("call-void"), "rt_restore_heap_regs"],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("clo")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("w"), 7], 4],
                        vec![sym("u<"), sym("w"), 4096],
                        vec![sym("u>"), sym("got"), 1030]
                    ],
                    vec![sym("tailcall"), "rt_err_arity"]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("hdr"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 4]], 0]
                        ],
                        vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]],
                        vec![
                            sym("ar"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), 12]], 0]
                        ],
                        vec![
                            sym("nenv"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), 20]], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("hdr"), 255], 32],
                            vec![sym("!="), vec![sym("and"), sym("totb"), 7], 0],
                            vec![sym("u>"), sym("ar"), 1030],
                            vec![
                                sym("not"),
                                vec![
                                    sym("or"),
                                    vec![sym("and"), vec![sym("=="), sym("totb"), 32], vec![sym("=="), sym("nenv"), 0]],
                                    vec![
                                        sym("and"),
                                        vec![sym(">="), sym("totb"), 40],
                                        vec![sym("u<="), sym("nenv"), 67108864],
                                        vec![sym("=="), sym("totb"), vec![sym("+"), 40, vec![sym("shl"), sym("nenv"), 3]]]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_err_arity"]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("nm"), sym("val"), vec![sym("call"), "rt_clo_name", sym("clo")]]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("m1"),
                                    sym("val"),
                                    vec![sym("call"), "rt_str_append2", vec![sym("data"), "rt_d_ar_pfx"], sym("nm")]
                                ],
                                vec![
                                    sym("m2"),
                                    sym("val"),
                                    vec![sym("call"), "rt_str_append2", sym("m1"), vec![sym("data"), "rt_d_ar_expects"]]
                                ],
                                vec![
                                    sym("m3"),
                                    sym("val"),
                                    vec![sym("call"), "rt_str_append2", sym("m2"), vec![sym("call"), "rt_core_fmt_u64", sym("ar")]]
                                ],
                                vec![
                                    sym("m4"),
                                    sym("val"),
                                    vec![sym("call"), "rt_str_append2", sym("m3"), vec![sym("data"), "rt_d_ar_arg"]]
                                ],
                                vec![
                                    sym("m5"),
                                    sym("val"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("ar"), 1],
                                        sym("m4"),
                                        vec![sym("call"), "rt_str_append2", sym("m4"), vec![sym("data"), "rt_d_ar_s"]]
                                    ]
                                ],
                                vec![
                                    sym("m6"),
                                    sym("val"),
                                    vec![sym("call"), "rt_str_append2", sym("m5"), vec![sym("data"), "rt_d_ar_got"]]
                                ],
                                vec![
                                    sym("m7"),
                                    sym("val"),
                                    vec![sym("call"), "rt_str_append2", sym("m6"), vec![sym("call"), "rt_core_fmt_u64", sym("got")]]
                                ],
                                vec![
                                    sym("m8"),
                                    sym("val"),
                                    vec![sym("call"), "rt_str_append2", sym("m7"), vec![sym("data"), "rt_d_nl"]]
                                ]
                            ],
                            vec![sym("tailcall"), "rt_fatal_str", sym("m8")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_err_len_type",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noreturn")],
            vec![
                sym("tailcall"),
                "rt_err_expects",
                vec![sym("data"), "rt_d_ef_len"],
                vec![sym("val->i64"), sym("x")]
            ]
        ]
    ]
}

/// Returns M4a core low-level write helpers, fatal/type/arity/OOB error traps, and stub GC/arena/i64 helpers.
pub fn xa_air_rt_core_io_err_routines() -> Val {
    let __th_1 = xa_air_rt_core_io_err_part_4();
    let __th_2 = xa_append_fast(xa_air_rt_core_io_err_part_3(), __th_1);
    let __th_3 = xa_append_fast(xa_air_rt_core_io_err_part_2(), __th_2);
    let __th_4 = xa_append_fast(xa_air_rt_core_io_err_part_1b(), __th_3);
    xa_append_fast(xa_air_rt_core_io_err_part_1(), __th_4)
}

/// Core allocator and copying-GC routines rt_alloc through rt_gc_sweep_syms (part 1 of 2 of xa-air-rt-core-gc-routines).
// local
fn xa_air_rt_core_gc_part_1() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_alloc",
            vec![vec![sym("nbytes"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("u>"), vec![sym("-"), sym("nbytes"), 1], 536870911],
                vec![sym("tailcall"), "rt_alloc_slow", sym("nbytes")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sz"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("nbytes"), 7], -8]],
                    vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                    vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), sym("sz")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<="), sym("nxt"), vec![sym("hl-get")]],
                    vec![sym("progn"), vec![sym("hp-set"), sym("nxt")], vec![sym("ret"), sym("cur")]],
                    vec![sym("tailcall"), "rt_alloc_slow", sym("sz")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_alloc_slow",
            vec![vec![sym("nbytes"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("u>"), sym("nbytes"), 536870912],
                vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("sz"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("nbytes"), 0],
                            8,
                            vec![sym("and"), vec![sym("+"), sym("nbytes"), 7], -8]
                        ]
                    ],
                    vec![sym("p"), sym("i64"), vec![sym("hp-get")]],
                    vec![sym("np"), sym("i64"), vec![sym("+"), sym("p"), sym("sz")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("not"),
                        vec![
                            sym("and"),
                            vec![sym("u>="), sym("np"), sym("p")],
                            vec![sym("u<="), sym("np"), vec![sym("hl-get")]]
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_gc_entry"],
                        vec![sym("set!"), sym("p"), vec![sym("hp-get")]],
                        vec![sym("set!"), sym("np"), vec![sym("+"), sym("p"), sym("sz")]],
                        vec![
                            sym("if"),
                            vec![
                                sym("not"),
                                vec![
                                    sym("and"),
                                    vec![sym("u>="), sym("np"), sym("p")],
                                    vec![sym("u<="), sym("np"), vec![sym("hl-get")]]
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_gc_grow_for", sym("sz")],
                                vec![sym("set!"), sym("p"), vec![sym("hp-get")]],
                                vec![sym("set!"), sym("np"), vec![sym("+"), sym("p"), sym("sz")]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("not"),
                                        vec![
                                            sym("and"),
                                            vec![sym("u>="), sym("np"), sym("p")],
                                            vec![sym("u<="), sym("np"), vec![sym("hl-get")]]
                                        ]
                                    ],
                                    vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), 0]]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("hp-set"), sym("np")],
                vec![sym("ret"), sym("p")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_gc_copy",
            vec![
                vec![sym("v"), sym("i64")],
                vec![sym("from_s"), sym("i64")],
                vec![sym("from_e"), sym("i64")],
                vec![sym("to_ptr_slot"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("v"), 7]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("tg"), 0], vec![sym("=="), sym("v"), 7]],
                    vec![sym("ret"), sym("v")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("obj"), sym("i64"), vec![sym("and"), sym("v"), -8]]],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u<"), sym("obj"), sym("from_s")],
                            vec![sym("u>="), sym("obj"), sym("from_e")]
                        ],
                        vec![sym("ret"), sym("v")]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), sym("obj")]],
                            vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("hdr"), 1], 0],
                            vec![sym("ret"), vec![sym("or"), vec![sym("-"), sym("hdr"), 1], sym("tg")]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]],
                                vec![sym("tp"), sym("ptr"), vec![sym("i64->ptr"), sym("to_ptr_slot")]],
                                vec![sym("dst"), sym("i64"), vec![sym("load"), sym("i64"), sym("tp"), 0]],
                                vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("dst")]]
                            ],
                            vec![sym("store"), sym("i64"), sym("tp"), 0, vec![sym("+"), sym("dst"), sym("totb")]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("totb"), 24],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), sym("dp"), 0, sym("hdr")],
                                    vec![sym("store"), sym("i64"), sym("dp"), 8, vec![sym("load"), sym("i64"), sym("op"), 8]],
                                    vec![sym("store"), sym("i64"), sym("dp"), 16, vec![sym("load"), sym("i64"), sym("op"), 16]]
                                ],
                                vec![sym("memcpy"), sym("dp"), sym("op"), sym("totb")]
                            ],
                            vec![sym("store"), sym("i64"), sym("op"), 0, vec![sym("or"), sym("dst"), 1]],
                            vec![sym("ret"), vec![sym("or"), sym("dst"), sym("tg")]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_gc_scan_range",
            vec![
                vec![sym("start_i"), sym("i64")],
                vec![sym("end_i"), sym("i64")],
                vec![sym("from_s"), sym("i64")],
                vec![sym("from_e"), sym("i64")],
                vec![sym("to_ptr_slot"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("cur"), sym("i64"), sym("start_i")]],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("cur"), sym("end_i")],
                    vec![
                        sym("let"),
                        vec![vec![sym("old_v"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), vec![sym("and"), sym("old_v"), 7], 0],
                                vec![sym("!="), sym("old_v"), 7]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("new_v"),
                                        sym("i64"),
                                        vec![sym("call"), "rt_gc_copy", sym("old_v"), sym("from_s"), sym("from_e"), sym("to_ptr_slot")]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("new_v"), sym("old_v")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0, sym("new_v")]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("cur"), vec![sym("+"), sym("cur"), 8]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_gc_scan_obj",
            vec![
                vec![sym("p"), sym("i64")],
                vec![sym("from_s"), sym("i64")],
                vec![sym("from_e"), sym("i64")],
                vec![sym("to_ptr_slot"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]],
                    vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), 0]],
                    vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]],
                    vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sub"), 8],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("a"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), 8]],
                            vec![sym("b"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), 16]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), vec![sym("and"), sym("a"), 7], 0], vec![sym("!="), sym("a"), 7]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("na"),
                                        sym("i64"),
                                        vec![sym("call"), "rt_gc_copy", sym("a"), sym("from_s"), sym("from_e"), sym("to_ptr_slot")]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("na"), sym("a")],
                                    vec![sym("store"), sym("i64"), sym("pp"), 8, sym("na")]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), vec![sym("and"), sym("b"), 7], 0], vec![sym("!="), sym("b"), 7]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("nb"),
                                        sym("i64"),
                                        vec![sym("call"), "rt_gc_copy", sym("b"), sym("from_s"), sym("from_e"), sym("to_ptr_slot")]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("nb"), sym("b")],
                                    vec![sym("store"), sym("i64"), sym("pp"), 16, sym("nb")]
                                ]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("+"), sym("p"), 24]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("next"), sym("i64"), vec![sym("+"), sym("p"), sym("totb")]]],
                    vec![sym("if"), vec![sym("=="), sym("sub"), 16], vec![sym("ret"), sym("next")]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sub"), 104],
                        vec![
                            sym("let"),
                            vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), 8]]],
                            vec![
                                sym("call-void"),
                                "rt_gc_scan_range",
                                vec![sym("+"), sym("p"), 16],
                                vec![sym("+"), sym("p"), vec![sym("+"), 16, vec![sym("shl"), sym("n"), 3]]],
                                sym("from_s"),
                                sym("from_e"),
                                sym("to_ptr_slot")
                            ],
                            vec![sym("ret"), sym("next")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sub"), 32],
                        vec![
                            sym("progn"),
                            vec![
                                sym("call-void"),
                                "rt_gc_scan_range",
                                vec![sym("+"), sym("p"), 32],
                                sym("next"),
                                sym("from_s"),
                                sym("from_e"),
                                sym("to_ptr_slot")
                            ],
                            vec![sym("ret"), sym("next")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), vec![sym("shr"), 38306088, vec![sym("shr"), sym("sub"), 3]], 1], 0],
                        vec![
                            sym("call-void"),
                            "rt_gc_scan_range",
                            vec![sym("+"), sym("p"), 8],
                            vec![sym("+"), sym("p"), 16],
                            sym("from_s"),
                            sym("from_e"),
                            sym("to_ptr_slot")
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 168],
                            vec![
                                sym("call-void"),
                                "rt_gc_scan_range",
                                vec![sym("+"), sym("p"), 16],
                                vec![sym("+"), sym("p"), 24],
                                sym("from_s"),
                                sym("from_e"),
                                sym("to_ptr_slot")
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sub"), 232],
                                vec![
                                    sym("call-void"),
                                    "rt_gc_scan_range",
                                    vec![sym("+"), sym("p"), 16],
                                    sym("next"),
                                    sym("from_s"),
                                    sym("from_e"),
                                    sym("to_ptr_slot")
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret"), sym("next")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_gc_sweep_syms",
            vec![vec![sym("tc"), sym("i64")], vec![sym("from_s"), sym("i64")], vec![sym("from_e"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("prev_addr"), sym("i64"), vec![sym("+"), sym("tc"), 104]],
                    vec![sym("cur"), sym("i64"), vec![sym("tc-load"), sym("weak-sym-head")]]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("cur"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("nxt"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), 24]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("u>="), sym("cur"), sym("from_s")],
                                vec![sym("u<"), sym("cur"), sym("from_e")]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("hdr"), 1], 0],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("moved"), sym("i64"), vec![sym("-"), sym("hdr"), 1]]],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("prev_addr")], 0, sym("moved")],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("moved"), 24]],
                                            0,
                                            sym("nxt")
                                        ],
                                        vec![sym("set!"), sym("prev_addr"), vec![sym("+"), sym("moved"), 24]]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("prev_addr")], 0, sym("nxt")]
                                ]
                            ],
                            vec![sym("set!"), sym("prev_addr"), vec![sym("+"), sym("cur"), 24]]
                        ],
                        vec![sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ]
            ]
        ]
    ]
}

/// Core allocator and copying-GC routines rt_gc_run through rt_gc_grow_for (part 2 of 2 of xa-air-rt-core-gc-routines).
// local
fn xa_air_rt_core_gc_part_2() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_gc_run",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![sym("from_s"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                    vec![sym("from_e"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                    vec![sym("sz0"), sym("i64"), vec![sym("tc-load"), sym("nursery-size")]],
                    vec![
                        sym("sz"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sz0"), 0],
                            vec![
                                sym("if"),
                                vec![sym("u>"), sym("from_e"), sym("from_s")],
                                vec![sym("-"), sym("from_e"), sym("from_s")],
                                65536
                            ],
                            sym("sz0")
                        ]
                    ],
                    vec![sym("to_s"), sym("i64"), vec![sym("tc-load"), sym("old-alt-start")]],
                    vec![sym("to_e"), sym("i64"), vec![sym("tc-load"), sym("old-alt-end")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("to_s"), 0],
                        vec![sym("u<"), vec![sym("-"), sym("to_e"), sym("to_s")], sym("sz")]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("to_s"), 0], vec![sym("u>"), sym("to_e"), sym("to_s")]],
                            vec![sym("sys-void"), sym("munmap"), sym("to_s"), vec![sym("-"), sym("to_e"), sym("to_s")]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("sz"), 3, 34, -1, 0]]],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                                vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret")]]
                            ],
                            vec![sym("set!"), sym("to_s"), sym("m")],
                            vec![sym("set!"), sym("to_e"), vec![sym("+"), sym("m"), sym("sz")]]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("to_slot"), sym("i64"), vec![sym("+"), sym("tc"), 56]]],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("to_slot")], 0, sym("to_s")],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("from_s"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("let"),
                                vec![vec![sym("cur_fp"), sym("i64"), vec![sym("fp-get")]]],
                                vec![
                                    sym("while"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("cur_fp"), 0],
                                        vec![sym("=="), vec![sym("and"), sym("cur_fp"), 7], 0]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("nslots"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur_fp"), 8]], 0]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("and"), vec![sym(">"), sym("nslots"), 0], vec![sym("<"), sym("nslots"), 65536]],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("s_beg"),
                                                        sym("i64"),
                                                        vec![sym("-"), sym("cur_fp"), vec![sym("*"), vec![sym("+"), sym("nslots"), 1], 8]]
                                                    ],
                                                    vec![sym("s_end"), sym("i64"), vec![sym("-"), sym("cur_fp"), 8]]
                                                ],
                                                vec![
                                                    sym("call-void"),
                                                    "rt_gc_scan_range",
                                                    sym("s_beg"),
                                                    sym("s_end"),
                                                    sym("from_s"),
                                                    sym("from_e"),
                                                    sym("to_slot")
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("cur_fp"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_fp")], 0]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("seg"), sym("i64"), vec![sym("tc-load"), sym("ffi-saved-fp")]]],
                                vec![
                                    sym("while"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("seg"), 0],
                                        vec![sym("=="), vec![sym("and"), sym("seg"), 7], 0]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("sfp"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("seg")], 8]]],
                                        vec![
                                            sym("while"),
                                            vec![
                                                sym("and"),
                                                vec![sym("!="), sym("sfp"), 0],
                                                vec![sym("=="), vec![sym("and"), sym("sfp"), 7], 0]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("nslots"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("sfp"), 8]], 0]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("and"), vec![sym(">"), sym("nslots"), 0], vec![sym("<"), sym("nslots"), 65536]],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![
                                                                sym("s_beg"),
                                                                sym("i64"),
                                                                vec![sym("-"), sym("sfp"), vec![sym("*"), vec![sym("+"), sym("nslots"), 1], 8]]
                                                            ],
                                                            vec![sym("s_end"), sym("i64"), vec![sym("-"), sym("sfp"), 8]]
                                                        ],
                                                        vec![
                                                            sym("call-void"),
                                                            "rt_gc_scan_range",
                                                            sym("s_beg"),
                                                            sym("s_end"),
                                                            sym("from_s"),
                                                            sym("from_e"),
                                                            sym("to_slot")
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("sfp"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sfp")], 0]]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("seg"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("seg")], 0]]
                                ]
                            ],
                            vec![
                                sym("call-void"),
                                "rt_gc_scan_range",
                                vec![sym("+"), sym("tc"), 232],
                                vec![sym("+"), sym("tc"), 264],
                                sym("from_s"),
                                sym("from_e"),
                                sym("to_slot")
                            ],
                            vec![
                                sym("call-void"),
                                "rt_gc_scan_range",
                                vec![sym("+"), sym("tc"), 65480],
                                vec![sym("+"), sym("tc"), 65488],
                                sym("from_s"),
                                sym("from_e"),
                                sym("to_slot")
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("jrs"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 280]], 0]
                                    ],
                                    vec![
                                        sym("jre"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 288]], 0]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("!="), sym("jrs"), 0], vec![sym("u<"), sym("jrs"), sym("jre")]],
                                    vec![
                                        sym("call-void"),
                                        "rt_gc_scan_range",
                                        sym("jrs"),
                                        sym("jre"),
                                        sym("from_s"),
                                        sym("from_e"),
                                        sym("to_slot")
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("eargc"), sym("i64"), vec![sym("tc-load"), sym("extra-argc")]]],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("eargc"), 0],
                                    vec![
                                        sym("call-void"),
                                        "rt_gc_scan_range",
                                        vec![sym("+"), sym("tc"), 512],
                                        vec![sym("+"), sym("tc"), vec![sym("+"), 512, vec![sym("*"), sym("eargc"), 8]]],
                                        sym("from_s"),
                                        sym("from_e"),
                                        sym("to_slot")
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("scan"), sym("i64"), sym("to_s")]],
                                vec![
                                    sym("while"),
                                    vec![
                                        sym("u<"),
                                        sym("scan"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("to_slot")], 0]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("scan"),
                                        vec![sym("call"), "rt_gc_scan_obj", sym("scan"), sym("from_s"), sym("from_e"), sym("to_slot")]
                                    ]
                                ]
                            ],
                            vec![sym("call-void"), "rt_gc_sweep_syms", sym("tc"), sym("from_s"), sym("from_e")]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("new_hp"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("to_slot")], 0]
                            ]
                        ],
                        vec![sym("tc-store"), sym("nursery-start"), sym("to_s")],
                        vec![sym("tc-store"), sym("nursery-end"), sym("to_e")],
                        vec![sym("tc-store"), sym("nursery-size"), vec![sym("-"), sym("to_e"), sym("to_s")]],
                        vec![sym("tc-store"), sym("old-alt-start"), sym("from_s")],
                        vec![sym("tc-store"), sym("old-alt-end"), sym("from_e")],
                        vec![
                            sym("tc-store"),
                            sym("gc-minor-cnt"),
                            vec![sym("+"), vec![sym("tc-load"), sym("gc-minor-cnt")], 1]
                        ],
                        vec![sym("tc-store"), sym("gc-bytes-live"), vec![sym("-"), sym("new_hp"), sym("to_s")]],
                        vec![sym("hp-set"), sym("new_hp")],
                        vec![sym("hl-set"), sym("to_e")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_gc_grow_for",
            vec![vec![sym("nbytes"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cur_s"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                    vec![sym("cur_e"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                    vec![sym("cur_hp"), sym("i64"), vec![sym("hp-get")]],
                    vec![
                        sym("live"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("cur_s"), 0], vec![sym("u>="), sym("cur_hp"), sym("cur_s")]],
                            vec![sym("-"), sym("cur_hp"), sym("cur_s")],
                            0
                        ]
                    ],
                    vec![sym("need"), sym("i64"), vec![sym("+"), sym("live"), sym("nbytes")]],
                    vec![
                        sym("cur_sz"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("cur_s"), 0], vec![sym("u>"), sym("cur_e"), sym("cur_s")]],
                            vec![sym("-"), sym("cur_e"), sym("cur_s")],
                            65536
                        ]
                    ],
                    vec![
                        sym("new_sz"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("u<"), sym("cur_sz"), 65536], 65536, sym("cur_sz")]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("new_sz"), sym("need")],
                    vec![
                        sym("if"),
                        vec![sym("u>="), sym("new_sz"), 2147483648],
                        vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret")]]
                    ],
                    vec![sym("set!"), sym("new_sz"), vec![sym("shl"), sym("new_sz"), 1]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("alt_s"), sym("i64"), vec![sym("tc-load"), sym("old-alt-start")]],
                        vec![sym("alt_e"), sym("i64"), vec![sym("tc-load"), sym("old-alt-end")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), sym("alt_s"), 0], vec![sym("u>"), sym("alt_e"), sym("alt_s")]],
                        vec![
                            sym("progn"),
                            vec![sym("sys-void"), sym("munmap"), sym("alt_s"), vec![sym("-"), sym("alt_e"), sym("alt_s")]],
                            vec![sym("tc-store"), sym("old-alt-start"), 0],
                            vec![sym("tc-store"), sym("old-alt-end"), 0]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("new_sz"), 3, 34, -1, 0]]],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                        vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("cur_s"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("tc-store"), sym("nursery-start"), sym("m")],
                            vec![sym("tc-store"), sym("nursery-end"), vec![sym("+"), sym("m"), sym("new_sz")]],
                            vec![sym("tc-store"), sym("nursery-size"), sym("new_sz")],
                            vec![sym("hp-set"), sym("m")],
                            vec![sym("hl-set"), vec![sym("+"), sym("m"), sym("new_sz")]]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("tc-store"), sym("old-alt-start"), sym("m")],
                            vec![sym("tc-store"), sym("old-alt-end"), vec![sym("+"), sym("m"), sym("new_sz")]],
                            vec![sym("call-void"), "rt_gc_entry"]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Returns M4a core noguard copying-GC routines (rt_alloc, rt_alloc_slow, copy, scan, sweep, run, grow_for).
pub fn xa_air_rt_core_gc_routines() -> Val {
    let __th_1 = xa_air_rt_core_gc_part_2();
    xa_append_fast(xa_air_rt_core_gc_part_1(), __th_1)
}

/// Core number and predicate routines rt_add2 through rt_b_fx_ge (part 1 of 3 of xa-air-rt-core-num-routines).
// local
fn xa_air_rt_core_num_part_1() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_add2",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("+"), sym("wa"), sym("wb")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_sub2",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("-"), sym("wa"), sym("wb")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_mul2",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("*"), vec![sym("sar"), sym("wa"), 3], sym("wb")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_div2",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("wb"), 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_div_zero"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("ax"), sym("i64"), vec![sym("sar"), sym("wa"), 3]],
                        vec![sym("bx"), sym("i64"), vec![sym("sar"), sym("wb"), 3]],
                        vec![sym("q"), sym("i64"), vec![sym("sdiv"), sym("ax"), sym("bx")]],
                        vec![sym("r"), sym("i64"), vec![sym("srem"), sym("ax"), sym("bx")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("r"), 0],
                            vec![sym("<"), vec![sym("xor"), sym("r"), sym("bx")], 0]
                        ],
                        vec![sym("set!"), sym("q"), vec![sym("-"), sym("q"), 1]]
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("shl"), sym("q"), 3]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_mod2",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("wb"), 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_div_zero"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("ax"), sym("i64"), vec![sym("sar"), sym("wa"), 3]],
                        vec![sym("bx"), sym("i64"), vec![sym("sar"), sym("wb"), 3]],
                        vec![sym("r"), sym("i64"), vec![sym("srem"), sym("ax"), sym("bx")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("r"), 0],
                            vec![sym("<"), vec![sym("xor"), sym("r"), sym("bx")], 0]
                        ],
                        vec![sym("set!"), sym("r"), vec![sym("+"), sym("r"), sym("bx")]]
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("shl"), sym("r"), 3]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_lt",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("ret"),
                    vec![sym("if"), vec![sym("<"), sym("wa"), sym("wb")], vec![sym("true")], vec![None]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_gt",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("ret"),
                    vec![sym("if"), vec![sym(">"), sym("wa"), sym("wb")], vec![sym("true")], vec![None]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_le",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("ret"),
                    vec![sym("if"), vec![sym("<="), sym("wa"), sym("wb")], vec![sym("true")], vec![None]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_ge",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("ret"),
                    vec![sym("if"), vec![sym(">="), sym("wa"), sym("wb")], vec![sym("true")], vec![None]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_num_eq",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("ret"),
                    vec![sym("if"), vec![sym("=="), sym("wa"), sym("wb")], vec![sym("true")], vec![None]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_fx_add",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_add2", sym("a"), sym("b")]
        ],
        vec![
            sym("routine"),
            "rt_b_fx_sub",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_sub2", sym("a"), sym("b")]
        ],
        vec![
            sym("routine"),
            "rt_b_fx_mul",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_mul2", sym("a"), sym("b")]
        ],
        vec![
            sym("routine"),
            "rt_b_fx_div",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_div2", sym("a"), sym("b")]
        ],
        vec![
            sym("routine"),
            "rt_b_fx_mod",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_mod2", sym("a"), sym("b")]
        ],
        vec![
            sym("routine"),
            "rt_b_fx_lt",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_b_lt", sym("a"), sym("b")]
        ],
        vec![
            sym("routine"),
            "rt_b_fx_gt",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_b_gt", sym("a"), sym("b")]
        ],
        vec![
            sym("routine"),
            "rt_b_fx_le",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_b_le", sym("a"), sym("b")]
        ],
        vec![
            sym("routine"),
            "rt_b_fx_ge",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_b_ge", sym("a"), sym("b")]
        ]
    ]
}

/// Core number and predicate routines rt_b_fx_eq through rt_b_add (part 2 of 3 of xa-air-rt-core-num-routines).
// local
fn xa_air_rt_core_num_part_2() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_fx_eq",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_b_num_eq", sym("a"), sym("b")]
        ],
        vec![
            sym("routine"),
            "rt_b_fxand",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("tailcall"), "rt_err_not_num_val"]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("and"), sym("wa"), sym("wb")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_fxor",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("tailcall"), "rt_err_not_num_val"]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("wa"), sym("wb")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_fxxor",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("tailcall"), "rt_err_not_num_val"]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("xor"), sym("wa"), sym("wb")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_fxshl",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("tailcall"), "rt_err_not_num_val"]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("shl"), sym("wa"), vec![sym("sar"), sym("wb"), 3]]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_fxshr",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("tailcall"), "rt_err_not_num_val"]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("i64->val"),
                        vec![
                            sym("shl"),
                            vec![sym("sar"), vec![sym("sar"), sym("wa"), 3], vec![sym("sar"), sym("wb"), 3]],
                            3
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_fxmulhi",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("tailcall"), "rt_err_not_num_val"]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("fix-word"),
                        vec![sym("and"), vec![sym("shl"), vec![sym("mulh"), sym("wa"), sym("wb")], 1], -8]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_numberp",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), vec![sym("val->i64"), sym("x")], 7]]],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("tg"), 0], vec![sym("=="), sym("tg"), 6]],
                        vec![sym("true")],
                        vec![None]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_null",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), vec![sym("entry"), "rt_b_not"]],
            vec![
                sym("ret"),
                vec![sym("if"), vec![sym("=="), vec![sym("val->i64"), sym("x")], 7], vec![sym("true")], vec![None]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_pairp",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("ret"),
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("x")], 7], 1],
                    vec![sym("true")],
                    vec![None]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_symbolp",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("ret"),
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("x")], 7], 3],
                    vec![sym("true")],
                    vec![None]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_stringp",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("ret"),
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("x")], 7], 2],
                    vec![sym("true")],
                    vec![None]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_functionp",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("ret"),
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("x")], 7], 4],
                    vec![sym("true")],
                    vec![None]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_vecp",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]]],
                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("w"), 7], 5], vec![sym("ret"), vec![None]]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("sub"),
                            sym("i64"),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                248
                            ]
                        ]
                    ],
                    vec![
                        sym("ret"),
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("sub"), 104],
                                vec![sym("=="), sym("sub"), 120],
                                vec![sym("=="), sym("sub"), 152]
                            ],
                            vec![sym("true")],
                            vec![None]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_eq",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("ret"),
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("val->i64"), sym("a")], vec![sym("val->i64"), sym("b")]],
                    vec![sym("true")],
                    vec![None]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_variadic_arg",
            vec![vec![sym("args"), sym("val")], vec![sym("argv"), sym("i64")], vec![sym("i"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("val->i64"), sym("args")], 7],
                vec![sym("ret"), vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("argv")], sym("i"), 8, 0]]
            ],
            vec![
                sym("ret"),
                vec![
                    sym("loadx"),
                    sym("val"),
                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("args")], 5]],
                    sym("i"),
                    8,
                    16
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_variadic_f64p",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]]],
                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("w"), 7], 5], vec![sym("ret"), 0]],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                248
                            ],
                            216
                        ],
                        1,
                        0
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_add",
            vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("acc"), sym("i64"), 0], vec![sym("i"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("argc")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("w"),
                                sym("i64"),
                                vec![sym("val->i64"), vec![sym("loadx"), sym("val"), sym("argv"), sym("i"), 8, 0]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("w"), 7], 0],
                            vec![
                                sym("tailcall"),
                                "rt_variadic_add",
                                vec![None],
                                sym("argc"),
                                vec![sym("ptr->i64"), sym("argv")]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("s"), sym("i64"), vec![sym("+"), sym("acc"), sym("w")]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("<"),
                                    vec![sym("and"), vec![sym("xor"), sym("s"), sym("acc")], vec![sym("xor"), sym("s"), sym("w")]],
                                    0
                                ],
                                vec![
                                    sym("tailcall"),
                                    "rt_variadic_add",
                                    vec![None],
                                    sym("argc"),
                                    vec![sym("ptr->i64"), sym("argv")]
                                ]
                            ],
                            vec![sym("set!"), sym("acc"), sym("s")],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("i64->val"), sym("acc")]]
            ]
        ]
    ]
}

/// Core number and predicate routines rt_variadic_add through rt_mul2_fold (part 3 of 3 of xa-air-rt-core-num-routines).
// local
fn xa_air_rt_core_num_part_3() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_variadic_add",
            vec![vec![sym("args"), sym("val")], vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("av"), sym("i64"), sym("argv")],
                    vec![sym("acc"), sym("val"), vec![sym("i64->val"), 0]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("argc"), 2],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("a0"), sym("val"), vec![sym("call"), "rt_variadic_arg", sym("args"), sym("av"), 0]],
                            vec![sym("a1"), sym("val"), vec![sym("call"), "rt_variadic_arg", sym("args"), sym("av"), 1]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), vec![sym("call"), "rt_variadic_f64p", sym("a0")], 0],
                                vec![sym("!="), vec![sym("call"), "rt_variadic_f64p", sym("a1")], 0]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("facc"), sym("val"), vec![sym("call"), "rt_add2", sym("a0"), sym("a1")]],
                                    vec![sym("j"), sym("i64"), 2]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("j"), sym("argc")],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("fe"), sym("val"), vec![sym("call"), "rt_variadic_arg", sym("args"), sym("av"), sym("j")]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("call"), "rt_variadic_f64p", sym("fe")], 0],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("call-void"),
                                                    "rt_err_expects",
                                                    vec![sym("data"), "rt_d_ef_f64"],
                                                    vec![sym("val->i64"), sym("fe")]
                                                ],
                                                vec![sym("ret"), vec![None]]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("facc"), vec![sym("call"), "rt_add2", sym("facc"), sym("fe")]],
                                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                    ]
                                ],
                                vec![sym("ret"), sym("facc")]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("argc")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("elem"),
                                sym("val"),
                                vec![sym("call"), "rt_variadic_arg", sym("args"), sym("av"), sym("i")]
                            ]
                        ],
                        vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_add2", sym("acc"), sym("elem")]],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("ret"), sym("acc")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_mul",
            vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("tailcall"),
                "rt_variadic_mul",
                vec![None],
                sym("argc"),
                vec![sym("ptr->i64"), sym("argv")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_variadic_mul",
            vec![vec![sym("args"), sym("val")], vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("av"), sym("i64"), sym("argv")],
                    vec![sym("acc"), sym("val"), vec![sym("i64->val"), 8]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("argc"), 2],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("a0"), sym("val"), vec![sym("call"), "rt_variadic_arg", sym("args"), sym("av"), 0]],
                            vec![sym("a1"), sym("val"), vec![sym("call"), "rt_variadic_arg", sym("args"), sym("av"), 1]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), vec![sym("call"), "rt_variadic_f64p", sym("a0")], 0],
                                vec![sym("!="), vec![sym("call"), "rt_variadic_f64p", sym("a1")], 0]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("facc"), sym("val"), vec![sym("call"), "rt_mul2", sym("a0"), sym("a1")]],
                                    vec![sym("j"), sym("i64"), 2]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("j"), sym("argc")],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("fe"), sym("val"), vec![sym("call"), "rt_variadic_arg", sym("args"), sym("av"), sym("j")]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("call"), "rt_variadic_f64p", sym("fe")], 0],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("call-void"),
                                                    "rt_err_expects",
                                                    vec![sym("data"), "rt_d_ef_f64"],
                                                    vec![sym("val->i64"), sym("fe")]
                                                ],
                                                vec![sym("ret"), vec![None]]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("facc"), vec![sym("call"), "rt_mul2", sym("facc"), sym("fe")]],
                                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                    ]
                                ],
                                vec![sym("ret"), sym("facc")]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("argc")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("elem"),
                                sym("val"),
                                vec![sym("call"), "rt_variadic_arg", sym("args"), sym("av"), sym("i")]
                            ]
                        ],
                        vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_mul2", sym("acc"), sym("elem")]],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("ret"), sym("acc")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_sub",
            vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("<"), sym("argc"), 1],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_arity"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("av"), sym("i64"), vec![sym("ptr->i64"), sym("argv")]],
                    vec![
                        sym("first"),
                        sym("val"),
                        vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], 0, 8, 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("argc"), 1],
                    vec![sym("tailcall"), "rt_sub2", vec![sym("i64->val"), 0], sym("first")]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("acc"), sym("val"), sym("first")],
                        vec![sym("f64_fold"), sym("i64"), 0],
                        vec![sym("i"), sym("i64"), 1]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym(">="), sym("argc"), 3],
                            vec![sym("!="), vec![sym("call"), "rt_variadic_f64p", sym("first")], 0]
                        ],
                        vec![
                            sym("set!"),
                            sym("f64_fold"),
                            vec![
                                sym("call"),
                                "rt_variadic_f64p",
                                vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], 1, 8, 0]
                            ]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("argc")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("elem"),
                                    sym("val"),
                                    vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], sym("i"), 8, 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("f64_fold"), 0],
                                    vec![sym("=="), vec![sym("call"), "rt_variadic_f64p", sym("elem")], 0]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("call-void"),
                                        "rt_err_expects",
                                        vec![sym("data"), "rt_d_ef_f64"],
                                        vec![sym("val->i64"), sym("elem")]
                                    ],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_sub2", sym("acc"), sym("elem")]],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ],
                    vec![sym("ret"), sym("acc")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_add2_fold",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("!="), vec![sym("call"), "rt_variadic_f64p", sym("a")], 0],
                    vec![sym("=="), vec![sym("call"), "rt_variadic_f64p", sym("b")], 0]
                ],
                vec![
                    sym("progn"),
                    vec![
                        sym("call-void"),
                        "rt_err_expects",
                        vec![sym("data"), "rt_d_ef_f64"],
                        vec![sym("val->i64"), sym("b")]
                    ],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![sym("tailcall"), "rt_add2", sym("a"), sym("b")]
        ],
        vec![
            sym("routine"),
            "rt_sub2_fold",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("!="), vec![sym("call"), "rt_variadic_f64p", sym("a")], 0],
                    vec![sym("=="), vec![sym("call"), "rt_variadic_f64p", sym("b")], 0]
                ],
                vec![
                    sym("progn"),
                    vec![
                        sym("call-void"),
                        "rt_err_expects",
                        vec![sym("data"), "rt_d_ef_f64"],
                        vec![sym("val->i64"), sym("b")]
                    ],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![sym("tailcall"), "rt_sub2", sym("a"), sym("b")]
        ],
        vec![
            sym("routine"),
            "rt_mul2_fold",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("!="), vec![sym("call"), "rt_variadic_f64p", sym("a")], 0],
                    vec![sym("=="), vec![sym("call"), "rt_variadic_f64p", sym("b")], 0]
                ],
                vec![
                    sym("progn"),
                    vec![
                        sym("call-void"),
                        "rt_err_expects",
                        vec![sym("data"), "rt_d_ef_f64"],
                        vec![sym("val->i64"), sym("b")]
                    ],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![sym("tailcall"), "rt_mul2", sym("a"), sym("b")]
        ]
    ]
}

/// Core 64-bit bit-manipulation routines (`i64-popcnt`, `i64-ctz`, `i64-clz`, plus `rt_b_i64_bit_raw`).
// local
fn xa_air_rt_core_bitop_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_i64_bit_raw",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![sym("if"), vec![sym("=="), sym("tg"), 0], vec![sym("ret"), vec![sym("sar"), sym("w"), 3]]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("tg"), 6],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("obj"), sym("i64"), vec![sym("-"), sym("w"), 6]],
                        vec![sym("sign"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]],
                        vec![sym("nl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 16]],
                        vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("obj"), 24]]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym(">"), sym("nl"), 0],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i32"), sym("lp"), vec![sym("*"), vec![sym("-"), sym("nl"), 1], 4]]
                                ],
                                0
                            ],
                            vec![sym("break")],
                            vec![sym("set!"), sym("nl"), vec![sym("-"), sym("nl"), 1]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("nl"), 2],
                        vec![sym("progn"), vec![sym("call-void"), "rt_err_i64raw_ovf"], vec![sym("ret"), 0]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("lo"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("nl"), 1],
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("lp"), 0]],
                                    0
                                ]
                            ],
                            vec![
                                sym("hi"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("nl"), 2],
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("lp"), 4]],
                                    0
                                ]
                            ],
                            vec![sym("u"), sym("i64"), vec![sym("or"), sym("lo"), vec![sym("shl"), sym("hi"), 32]]]
                        ],
                        vec![sym("if"), vec![sym(">="), sym("sign"), 0], vec![sym("ret"), sym("u")]],
                        vec![
                            sym("if"),
                            vec![sym("u>"), sym("u"), -9223372036854775808],
                            vec![sym("progn"), vec![sym("call-void"), "rt_err_i64raw_ovf"], vec![sym("ret"), 0]]
                        ],
                        vec![sym("ret"), vec![sym("-"), 0, sym("u")]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_i64_popcnt",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), sym("w"), 7], 0],
                    vec![
                        sym("ret"),
                        vec![sym("fix-word"), vec![sym("shl"), vec![sym("popcnt"), vec![sym("sar"), sym("w"), 3]], 3]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("u"), sym("i64"), vec![sym("call"), "rt_b_i64_bit_raw", sym("x")]]],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), vec![sym("popcnt"), sym("u")], 3]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_i64_ctz",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), sym("w"), 7], 0],
                    vec![
                        sym("ret"),
                        vec![sym("fix-word"), vec![sym("shl"), vec![sym("ctz"), vec![sym("sar"), sym("w"), 3]], 3]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("u"), sym("i64"), vec![sym("call"), "rt_b_i64_bit_raw", sym("x")]]],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), vec![sym("ctz"), sym("u")], 3]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_i64_clz",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), sym("w"), 7], 0],
                    vec![
                        sym("ret"),
                        vec![sym("fix-word"), vec![sym("shl"), vec![sym("clz"), vec![sym("sar"), sym("w"), 3]], 3]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("u"), sym("i64"), vec![sym("call"), "rt_b_i64_bit_raw", sym("x")]]],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), vec![sym("clz"), sym("u")], 3]]]
                ]
            ]
        ]
    ]
}

/// Returns M4a core fixnum/variadic arithmetic, bitwise fx* ops, 64-bit bitops, comparisons, eq, and type predicates.
pub fn xa_air_rt_core_num_routines() -> Val {
    let __th_1 = xa_air_rt_core_bitop_routines();
    let __th_2 = xa_append_fast(xa_air_rt_core_num_part_3(), __th_1);
    let __th_3 = xa_append_fast(xa_air_rt_core_num_part_2(), __th_2);
    xa_append_fast(xa_air_rt_core_num_part_1(), __th_3)
}

/// Core pair and list routines rt_cons_slow through rt_b_elt (part 1 of 6 of xa-air-rt-core-list-routines).
// local
fn xa_air_rt_core_list_part_1() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_cons_slow",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", 24]],
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                ],
                vec![sym("store"), sym("i64"), sym("pp"), 0, 6152],
                vec![sym("store"), sym("val"), sym("pp"), 8, sym("a")],
                vec![sym("store"), sym("val"), sym("pp"), 16, sym("b")],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 1]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_cons",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                    vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), 24]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<="), sym("nxt"), vec![sym("hl-get")]],
                    vec![
                        sym("progn"),
                        vec![sym("hp-set"), sym("nxt")],
                        vec![
                            sym("let"),
                            vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                            vec![sym("store"), sym("i64"), sym("pp"), 0, 6152],
                            vec![sym("store"), sym("val"), sym("pp"), 8, sym("a")],
                            vec![sym("store"), sym("val"), sym("pp"), 16, sym("b")],
                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 1]]]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_cons_slow", sym("a"), sym("b")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_car",
            vec![vec![sym("p"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("p")]]],
                vec![sym("if"), vec![sym("=="), sym("w"), 7], vec![sym("ret"), vec![None]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 1],
                    vec![sym("tailcall"), "rt_err_pair_val"]
                ],
                vec![
                    sym("ret"),
                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 1]], 8]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_cdr",
            vec![vec![sym("p"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("p")]]],
                vec![sym("if"), vec![sym("=="), sym("w"), 7], vec![sym("ret"), vec![None]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 1],
                    vec![sym("tailcall"), "rt_err_pair_val"]
                ],
                vec![
                    sym("ret"),
                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 1]], 16]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_length",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 2],
                    vec![
                        sym("ret"),
                        vec![
                            sym("fix-word"),
                            vec![
                                sym("shl"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 2]], 8],
                                3
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 5],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("hdr"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0]
                            ],
                            vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 104],
                            vec![
                                sym("ret"),
                                vec![
                                    sym("fix-word"),
                                    vec![
                                        sym("shl"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 8],
                                        3
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("sub"), 120], vec![sym("=="), sym("sub"), 152]],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 8]]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("tailcall"), "rt_length_slow", sym("v")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("cur"), sym("i64"), sym("w")], vec![sym("cnt"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("=="), vec![sym("and"), sym("cur"), 7], 1],
                        vec![sym("set!"), sym("cnt"), vec![sym("+"), sym("cnt"), 1]],
                        vec![
                            sym("set!"),
                            sym("cur"),
                            vec![
                                sym("val->i64"),
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]], 16]
                            ]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("cnt"), 3]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_length_slow",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("cur"), sym("i64"), vec![sym("val->i64"), sym("v")]], vec![sym("cnt"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), sym("cur"), 7], 1],
                    vec![sym("set!"), sym("cnt"), vec![sym("+"), sym("cnt"), 1]],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("cnt"), 63], 0],
                        vec![sym("call-void"), "rt_sb_charge", 1]
                    ],
                    vec![
                        sym("set!"),
                        sym("cur"),
                        vec![
                            sym("val->i64"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]], 16]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("cnt"), 3]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_nth",
            vec![vec![sym("idx"), sym("val")], vec![sym("lst"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("idx")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wi"), 7], 0],
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                    ],
                    vec![sym("tailcall"), "rt_nth_slow", sym("idx"), sym("lst")]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("i"), sym("i64"), vec![sym("sar"), sym("wi"), 3]],
                        vec![sym("cur"), sym("i64"), vec![sym("val->i64"), sym("lst")]]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("i"), 0], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("while"),
                        vec![sym(">"), sym("i"), 0],
                        vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("cur"), 7], 1], vec![sym("ret"), vec![None]]],
                        vec![
                            sym("set!"),
                            sym("cur"),
                            vec![
                                sym("val->i64"),
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]], 16]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("-"), sym("i"), 1]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("cur"), 7], 1],
                        vec![
                            sym("ret"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]], 8]
                        ]
                    ],
                    vec![sym("ret"), vec![None]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_nth_slow",
            vec![vec![sym("idx"), sym("val")], vec![sym("lst"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("idx")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wi"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("i"), sym("i64"), vec![sym("sar"), sym("wi"), 3]],
                        vec![sym("cur"), sym("i64"), vec![sym("val->i64"), sym("lst")]]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("i"), 0], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("while"),
                            vec![sym("and"), vec![sym(">"), sym("i"), 0], vec![sym("=="), vec![sym("and"), sym("cur"), 7], 1]],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("i"), 63], 0],
                                vec![sym("call-void"), "rt_sb_charge", 1]
                            ],
                            vec![
                                sym("set!"),
                                sym("cur"),
                                vec![
                                    sym("val->i64"),
                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]], 16]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("-"), sym("i"), 1]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("and"), vec![sym(">"), sym("i"), 0], vec![sym("=="), vec![sym("and"), sym("cur"), 7], 1]],
                            vec![
                                sym("set!"),
                                sym("cur"),
                                vec![
                                    sym("val->i64"),
                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]], 16]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("-"), sym("i"), 1]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("cur"), 7], 1],
                        vec![
                            sym("ret"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]], 8]
                        ],
                        vec![sym("ret"), vec![None]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_elt",
            vec![vec![sym("col"), sym("val")], vec![sym("idx"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("idx")], 7], 0],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("col")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 2],
                    vec![sym("tailcall"), "rt_b_string_ref", sym("col"), sym("idx")]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 5],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("hdr"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("hdr"), 248], 104],
                            vec![sym("tailcall"), "rt_b_vec_ref", sym("col"), sym("idx")]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_b_nth", sym("idx"), sym("col")]
            ]
        ]
    ]
}

/// Core pair and list routines rt_reverse_slow through rt_b_append (part 2 of 6 of xa-air-rt-core-list-routines).
// local
fn xa_air_rt_core_list_part_2() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_reverse_slow",
            vec![vec![sym("lst"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_reverse_onto", sym("lst"), vec![None]]
        ],
        vec![
            sym("routine"),
            "rt_reverse_onto",
            vec![vec![sym("lst"), sym("val")], vec![sym("acc"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("cur"), sym("val"), sym("lst")],
                    vec![sym("out"), sym("val"), sym("acc")],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("sb"), 2],
                    vec![
                        sym("progn"),
                        vec![
                            sym("while"),
                            vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("cp"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]]
                                    ],
                                    vec![sym("hd"), sym("val"), vec![sym("load"), sym("val"), sym("cp"), 8]],
                                    vec![sym("tl"), sym("val"), vec![sym("load"), sym("val"), sym("cp"), 16]],
                                    vec![sym("hp0"), sym("i64"), vec![sym("hp-get")]],
                                    vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("hp0"), 24]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("u<="), sym("nxt"), vec![sym("hl-get")]],
                                    vec![
                                        sym("progn"),
                                        vec![sym("hp-set"), sym("nxt")],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("hp0")]]],
                                            vec![sym("store"), sym("i64"), sym("pp"), 0, 6152],
                                            vec![sym("store"), sym("val"), sym("pp"), 8, sym("hd")],
                                            vec![sym("store"), sym("val"), sym("pp"), 16, sym("out")]
                                        ],
                                        vec![sym("set!"), sym("out"), vec![sym("i64->val"), vec![sym("or"), sym("hp0"), 1]]]
                                    ],
                                    vec![sym("set!"), sym("out"), vec![sym("call"), "rt_b_cons", sym("hd"), sym("out")]]
                                ],
                                vec![sym("set!"), sym("cur"), sym("tl")]
                            ]
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ],
                vec![sym("call-void"), "rt_sandbox_tick"],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
                    vec![sym("call-void"), "rt_sandbox_tick"],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("hd"),
                                sym("val"),
                                vec![
                                    sym("load"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                                    8
                                ]
                            ],
                            vec![
                                sym("tl"),
                                sym("val"),
                                vec![
                                    sym("load"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                                    16
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("out"), vec![sym("call"), "rt_b_cons", sym("hd"), sym("out")]],
                        vec![sym("set!"), sym("cur"), sym("tl")]
                    ]
                ],
                vec![sym("ret"), sym("out")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_reverse",
            vec![vec![sym("lst"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_reverse_onto", sym("lst"), vec![None]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("c"), sym("i64"), vec![sym("val->i64"), sym("lst")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("-"), sym("c"), 1], 7], 0],
                    vec![sym("ret"), vec![None]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("cur0"), sym("i64"), vec![sym("hp-get")]],
                        vec![sym("nxt0"), sym("i64"), vec![sym("+"), sym("cur0"), 24]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("nxt0"), vec![sym("hl-get")]],
                        vec![sym("tailcall"), "rt_reverse_onto", sym("lst"), vec![None]]
                    ],
                    vec![sym("hp-set"), sym("nxt0")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur0")], 0, 6152],
                    vec![
                        sym("store"),
                        sym("val"),
                        vec![sym("i64->ptr"), sym("cur0")],
                        8,
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c")], 7]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur0")], 16, 7]
                ],
                vec![
                    sym("set!"),
                    sym("c"),
                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c")], 15]]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), vec![sym("-"), sym("c"), 1], 7], 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                            vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), 24]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]],
                            vec![
                                sym("tailcall"),
                                "rt_reverse_onto",
                                vec![sym("i64->val"), sym("c")],
                                vec![sym("i64->val"), vec![sym("-"), sym("cur"), 23]]
                            ]
                        ],
                        vec![sym("hp-set"), sym("nxt")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0, 6152],
                        vec![
                            sym("store"),
                            sym("val"),
                            vec![sym("i64->ptr"), sym("cur")],
                            8,
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c")], 7]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("cur")],
                            16,
                            vec![sym("-"), sym("cur"), 23]
                        ],
                        vec![
                            sym("set!"),
                            sym("c"),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c")], 15]]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("-"), vec![sym("hp-get")], 23]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_list",
            vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<="), sym("argc"), 0], vec![sym("ret"), vec![None]]],
            vec![
                sym("if"),
                vec![sym("<="), sym("argc"), 33554432],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("totb"), sym("i64"), vec![sym("*"), sym("argc"), 24]],
                        vec![sym("hp0"), sym("i64"), vec![sym("hp-get")]],
                        vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("hp0"), sym("totb")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u<="), sym("nxt"), vec![sym("hl-get")]],
                        vec![
                            sym("progn"),
                            vec![sym("hp-set"), sym("nxt")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("wp"), sym("i64"), sym("hp0")],
                                    vec![sym("av"), sym("i64"), vec![sym("ptr->i64"), sym("argv")]],
                                    vec![sym("last"), sym("i64"), vec![sym("-"), sym("argc"), 1]],
                                    vec![sym("i"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("i"), sym("last")],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("nwp"), sym("i64"), vec![sym("+"), sym("wp"), 24]]],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("wp")], 0, 6152],
                                        vec![
                                            sym("store"),
                                            sym("val"),
                                            vec![sym("i64->ptr"), sym("wp")],
                                            8,
                                            vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], sym("i"), 8, 0]
                                        ],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("wp")], 16, vec![sym("or"), sym("nwp"), 1]],
                                        vec![sym("set!"), sym("wp"), sym("nwp")],
                                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("wp")], 0, 6152],
                                vec![
                                    sym("store"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), sym("wp")],
                                    8,
                                    vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], sym("last"), 8, 0]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("wp")], 16, 7],
                                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("hp0"), 1]]]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("tailcall"),
                "rt_variadic_list",
                vec![None],
                sym("argc"),
                vec![sym("ptr->i64"), sym("argv")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_variadic_list",
            vec![vec![sym("args"), sym("val")], vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("av"), sym("i64"), sym("argv")],
                    vec![sym("acc"), sym("val"), vec![None]],
                    vec![sym("i"), sym("i64"), vec![sym("-"), sym("argc"), 1]]
                ],
                vec![
                    sym("while"),
                    vec![sym(">="), sym("i"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("elem"),
                                sym("val"),
                                vec![sym("call"), "rt_variadic_arg", sym("args"), sym("av"), sym("i")]
                            ]
                        ],
                        vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_b_cons", sym("elem"), sym("acc")]],
                        vec![sym("set!"), sym("i"), vec![sym("-"), sym("i"), 1]]
                    ]
                ],
                vec![sym("ret"), sym("acc")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_append",
            vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("tailcall"),
                "rt_variadic_append",
                vec![None],
                sym("argc"),
                vec![sym("ptr->i64"), sym("argv")]
            ]
        ]
    ]
}

/// Core pair and list routines rt_variadic_append through rt_core_nan_cand (part 3 of 6 of xa-air-rt-core-list-routines).
// local
fn xa_air_rt_core_list_part_3() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_variadic_append",
            vec![vec![sym("args"), sym("val")], vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("if"), vec![sym("<="), sym("argc"), 0], vec![sym("ret"), vec![None]]],
            vec![
                sym("if"),
                vec![sym("=="), sym("argc"), 1],
                vec![sym("ret"), vec![sym("call"), "rt_variadic_arg", sym("args"), sym("argv"), 0]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("av"), sym("i64"), sym("argv")],
                    vec![sym("lim"), sym("i64"), vec![sym("-"), sym("argc"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("val->i64"), sym("args")], 7],
                        vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("n"), sym("i64"), 0], vec![sym("i0"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("and"), vec![sym("<"), sym("i0"), sym("lim")], vec![sym("<="), sym("n"), 33554432]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("c0"),
                                        sym("i64"),
                                        vec![
                                            sym("val->i64"),
                                            vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], sym("i0"), 8, 0]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("while"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), vec![sym("and"), sym("c0"), 7], 1],
                                        vec![sym("<="), sym("n"), 33554432]
                                    ],
                                    vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]],
                                    vec![
                                        sym("set!"),
                                        sym("c0"),
                                        vec![
                                            sym("val->i64"),
                                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("c0"), 1]], 16]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("i0"), vec![sym("+"), sym("i0"), 1]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("n"), 0],
                            vec![sym("ret"), vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], sym("lim"), 8, 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("n"), 33554432],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("totb"), sym("i64"), vec![sym("*"), sym("n"), 24]],
                                    vec![sym("hp0"), sym("i64"), vec![sym("hp-get")]],
                                    vec![sym("hlim"), sym("i64"), vec![sym("hl-get")]],
                                    vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("hp0"), sym("totb")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("u>="), sym("nxt"), sym("hp0")],
                                        vec![sym("u<="), sym("nxt"), sym("hlim")]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("hp-set"), sym("nxt")],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("wp"), sym("i64"), sym("hp0")], vec![sym("i1"), sym("i64"), 0]],
                                            vec![
                                                sym("while"),
                                                vec![sym("<"), sym("i1"), sym("lim")],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("c1"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("val->i64"),
                                                                vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], sym("i1"), 8, 0]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("while"),
                                                        vec![sym("=="), vec![sym("and"), sym("c1"), 7], 1],
                                                        vec![
                                                            sym("let*"),
                                                            vec![
                                                                vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("c1"), 1]]],
                                                                vec![sym("hd"), sym("val"), vec![sym("load"), sym("val"), sym("cp"), 8]],
                                                                vec![sym("tl"), sym("i64"), vec![sym("val->i64"), vec![sym("load"), sym("val"), sym("cp"), 16]]],
                                                                vec![sym("wpp"), sym("ptr"), vec![sym("i64->ptr"), sym("wp")]],
                                                                vec![sym("nwp"), sym("i64"), vec![sym("+"), sym("wp"), 24]]
                                                            ],
                                                            vec![sym("store"), sym("i64"), sym("wpp"), 0, 6152],
                                                            vec![sym("store"), sym("val"), sym("wpp"), 8, sym("hd")],
                                                            vec![
                                                                sym("store"),
                                                                sym("val"),
                                                                sym("wpp"),
                                                                16,
                                                                vec![sym("i64->val"), vec![sym("or"), sym("nwp"), 1]]
                                                            ],
                                                            vec![sym("set!"), sym("wp"), sym("nwp")],
                                                            vec![sym("set!"), sym("c1"), sym("tl")]
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("i1"), vec![sym("+"), sym("i1"), 1]]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), vec![sym("-"), sym("wp"), 24]],
                                                16,
                                                vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], sym("lim"), 8, 0]
                                            ],
                                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("hp0"), 1]]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("head"), sym("val"), vec![None]],
                        vec![sym("tail"), sym("val"), vec![None]],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("val->i64"), sym("args")], 7],
                        vec![
                            sym("let"),
                            vec![vec![sym("j"), sym("i64"), vec![sym("-"), sym("lim"), 1]]],
                            vec![
                                sym("while"),
                                vec![sym(">="), sym("j"), 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("arg"), sym("val"), vec![sym("call"), "rt_variadic_arg", sym("args"), sym("av"), sym("j")]]],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), vec![sym("val->i64"), sym("arg")], 7],
                                            vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("arg")], 7], 1]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("call-void"),
                                                "rt_fatal_str",
                                                vec![
                                                    sym("call"),
                                                    "rt_str_append2",
                                                    vec![
                                                        sym("call"),
                                                        "rt_str_append2",
                                                        vec![sym("data"), "rt_d_msg_append_arg"],
                                                        vec![sym("call"), "rt_type_name", sym("arg")]
                                                    ],
                                                    vec![sym("data"), "rt_d_nl"]
                                                ]
                                            ],
                                            vec![sym("ret"), vec![None]]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("j"), vec![sym("-"), sym("j"), 1]]
                            ]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("lim")],
                        vec![
                            sym("let"),
                            vec![vec![sym("cur"), sym("val"), vec![sym("call"), "rt_variadic_arg", sym("args"), sym("av"), sym("i")]]],
                            vec![
                                sym("while"),
                                vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("cp"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                                        vec![sym("hd"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cp")], 8]],
                                        vec![sym("nxt"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cp")], 16]],
                                        vec![sym("node"), sym("val"), vec![sym("call"), "rt_b_cons", sym("hd"), vec![None]]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("val->i64"), sym("tail")], 7],
                                        vec![
                                            sym("progn"),
                                            vec![sym("set!"), sym("head"), sym("node")],
                                            vec![sym("set!"), sym("tail"), sym("node")]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("slot"),
                                                    sym("i64"),
                                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("tail")], 1], 16]
                                                ]
                                            ],
                                            vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("slot")], 0, sym("node")],
                                            vec![sym("call-void"), "rt_rem_slot", sym("slot"), vec![sym("val->i64"), sym("node")]],
                                            vec![sym("set!"), sym("tail"), sym("node")]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("cur"), sym("nxt")]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("last"),
                                sym("val"),
                                vec![sym("call"), "rt_variadic_arg", sym("args"), sym("av"), sym("lim")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("val->i64"), sym("tail")], 7],
                            vec![sym("ret"), sym("last")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("slot"),
                                        sym("i64"),
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("tail")], 1], 16]
                                    ]
                                ],
                                vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("slot")], 0, sym("last")],
                                vec![sym("call-void"), "rt_rem_slot", sym("slot"), vec![sym("val->i64"), sym("last")]],
                                vec![sym("ret"), sym("head")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_core_eq_self_kind",
            vec![vec![sym("w"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]],
                vec![sym("if"), vec![sym("=="), sym("tg"), 1], vec![sym("ret"), 2]],
                vec![sym("if"), vec![sym("!="), sym("tg"), 5], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("sub"),
                            sym("i64"),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                248
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("sub"), 216],
                            vec![sym("=="), sym("sub"), 56],
                            vec![sym("=="), sym("sub"), 88],
                            vec![sym("=="), sym("sub"), 120]
                        ],
                        vec![sym("ret"), 1]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("sub"), 104], vec![sym("ret"), 2]],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_core_nan_cand",
            vec![vec![sym("w"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]],
                vec![sym("if"), vec![sym("=="), sym("tg"), 1], vec![sym("ret"), 1]],
                vec![sym("if"), vec![sym("!="), sym("tg"), 5], vec![sym("ret"), 0]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]]],
                        vec![sym("sub"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("op"), 0], 248]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sub"), 216],
                        vec![
                            sym("let"),
                            vec![vec![sym("fv"), sym("f64"), vec![sym("load"), sym("f64"), sym("op"), 8]]],
                            vec![sym("ret"), vec![sym("if"), vec![sym("f-ord"), sym("fv"), sym("fv")], 0, 2]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("sub"), 56],
                            vec![sym("=="), sym("sub"), 88],
                            vec![sym("=="), sym("sub"), 104],
                            vec![sym("=="), sym("sub"), 120]
                        ],
                        vec![sym("ret"), 1]
                    ],
                    vec![sym("ret"), 0]
                ]
            ]
        ]
    ]
}

/// Returns the tag-5 (boxed object) step of rt_core_has_nan, spliced into its scan loop: it checks f64 boxes and unboxed
/// float payloads directly and pushes NaN candidates from generic vectors onto the explicit stack.
// local
fn xa_air_rt_core_has_nan_boxed_step() -> Val {
    vec![
        sym("if"),
        vec![sym("=="), sym("tg"), 5],
        vec![
            sym("let*"),
            vec![
                vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 5]]],
                vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 0]],
                vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("sub"), 216],
                vec![
                    sym("let"),
                    vec![vec![sym("fv"), sym("f64"), vec![sym("load"), sym("f64"), sym("op"), 8]]],
                    vec![
                        sym("if"),
                        vec![sym("not"), vec![sym("f-ord"), sym("fv"), sym("fv")]],
                        vec![sym("progn"), vec![sym("set!"), sym("res"), 1], vec![sym("break")]]
                    ],
                    vec![sym("set!"), sym("cur"), 0],
                    vec![sym("continue")]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("sub"), 56],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 8]],
                        vec![sym("k"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), sym("n")],
                        vec![
                            sym("let"),
                            vec![vec![sym("fv"), sym("f64"), vec![sym("loadx"), sym("f64"), sym("op"), sym("k"), 8, 16]]],
                            vec![
                                sym("if"),
                                vec![sym("not"), vec![sym("f-ord"), sym("fv"), sym("fv")]],
                                vec![sym("progn"), vec![sym("set!"), sym("res"), 1], vec![sym("break")]]
                            ]
                        ],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                    ],
                    vec![sym("if"), vec![sym("!="), sym("res"), 0], vec![sym("break")]],
                    vec![sym("set!"), sym("cur"), 0],
                    vec![sym("continue")]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("sub"), 88],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 8]],
                        vec![sym("k"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), sym("n")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("fv"),
                                    sym("f64"),
                                    vec![sym("f32->f64"), vec![sym("loadx"), sym("f32"), sym("op"), sym("k"), 4, 16]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("not"), vec![sym("f-ord"), sym("fv"), sym("fv")]],
                                vec![sym("progn"), vec![sym("set!"), sym("res"), 1], vec![sym("break")]]
                            ]
                        ],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                    ],
                    vec![sym("if"), vec![sym("!="), sym("res"), 0], vec![sym("break")]],
                    vec![sym("set!"), sym("cur"), 0],
                    vec![sym("continue")]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("sub"), 120],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("n"), sym("i64"), vec![sym("shr"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 16], 3]],
                        vec![sym("k"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), sym("n")],
                        vec![
                            sym("let"),
                            vec![vec![sym("fv"), sym("f64"), vec![sym("loadx"), sym("f64"), sym("op"), sym("k"), 8, 16]]],
                            vec![
                                sym("if"),
                                vec![sym("not"), vec![sym("f-ord"), sym("fv"), sym("fv")]],
                                vec![sym("progn"), vec![sym("set!"), sym("res"), 1], vec![sym("break")]]
                            ]
                        ],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                    ],
                    vec![sym("if"), vec![sym("!="), sym("res"), 0], vec![sym("break")]],
                    vec![sym("set!"), sym("cur"), 0],
                    vec![sym("continue")]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("sub"), 104],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 8]],
                        vec![sym("k"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), sym("n")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("el"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("op"), sym("k"), 8, 16]],
                                vec![sym("ec"), sym("i64"), vec![sym("call"), "rt_core_nan_cand", sym("el")]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("ec"), 2],
                                vec![sym("progn"), vec![sym("set!"), sym("res"), 1], vec![sym("break")]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("ec"), 1],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("s_len"), sym("s_cap")],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("ncap"),
                                                    sym("i64"),
                                                    vec![sym("if"), vec![sym("=="), sym("s_cap"), 64], 512, vec![sym("shl"), sym("s_cap"), 1]]
                                                ],
                                                vec![
                                                    sym("ns"),
                                                    sym("i64"),
                                                    vec![sym("sys"), sym("mmap"), 0, vec![sym("shl"), sym("ncap"), 3], 3, 34, -1, 0]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("or"), vec![sym("<="), sym("ns"), 0], vec![sym("u>"), sym("ns"), -4096]],
                                                vec![sym("progn"), vec![sym("set!"), sym("res"), 4], vec![sym("break")]]
                                            ],
                                            vec![
                                                sym("memcpy"),
                                                vec![sym("i64->ptr"), sym("ns")],
                                                vec![sym("i64->ptr"), sym("s_ptr")],
                                                vec![sym("shl"), sym("s_len"), 3]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("s_cap"), 64],
                                                vec![sym("sys-void"), sym("munmap"), sym("s_ptr"), vec![sym("shl"), sym("s_cap"), 3]]
                                            ],
                                            vec![sym("set!"), sym("s_ptr"), sym("ns")],
                                            vec![sym("set!"), sym("s_cap"), sym("ncap")]
                                        ]
                                    ],
                                    vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("s_ptr")], sym("s_len"), 8, 0, sym("el")],
                                    vec![sym("set!"), sym("s_len"), vec![sym("+"), sym("s_len"), 1]]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                    ],
                    vec![sym("if"), vec![sym("!="), sym("res"), 0], vec![sym("break")]],
                    vec![sym("set!"), sym("cur"), 0],
                    vec![sym("continue")]
                ]
            ]
        ]
    ]
}

/// Core pair and list routines rt_core_has_nan (part 4 of 6 of xa-air-rt-core-list-routines).
// local
fn xa_air_rt_core_list_part_4() -> Val {
    vec![vec![sym("routine"), "rt_core_has_nan", vec![vec![sym("root_w"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("let*"), vec![vec![sym("v_ptr"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 512]]], vec![sym("s_ptr"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 512]]], vec![sym("v_cap"), sym("i64"), 64], vec![sym("v_len"), sym("i64"), 0], vec![sym("s_cap"), sym("i64"), 64], vec![sym("s_len"), sym("i64"), 0], vec![sym("cur"), sym("i64"), sym("root_w")], vec![sym("res"), sym("i64"), 0], vec![sym("zi"), sym("i64"), 0]], vec![sym("while"), vec![sym("<"), sym("zi"), 64], vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("v_ptr")], sym("zi"), 8, 0, 0], vec![sym("set!"), sym("zi"), vec![sym("+"), sym("zi"), 1]]], vec![sym("while"), vec![sym("=="), 1, 1], vec![sym("if"), vec![sym("=="), sym("cur"), 0], vec![sym("progn"), vec![sym("if"), vec![sym("=="), sym("s_len"), 0], vec![sym("break")]], vec![sym("set!"), sym("s_len"), vec![sym("-"), sym("s_len"), 1]], vec![sym("set!"), sym("cur"), vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("s_ptr")], sym("s_len"), 8, 0]]]], vec![sym("let*"), vec![vec![sym("mask"), sym("i64"), vec![sym("-"), sym("v_cap"), 1]], vec![sym("hk"), sym("i64"), vec![sym("shr"), sym("cur"), 3]], vec![sym("idx"), sym("i64"), vec![sym("and"), vec![sym("*"), vec![sym("xor"), sym("hk"), vec![sym("shr"), sym("hk"), 30]], -7046029254386353131], sym("mask")]], vec![sym("seen"), sym("i64"), 0]], vec![sym("while"), vec![sym("=="), 1, 1], vec![sym("let"), vec![vec![sym("ek"), sym("i64"), vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("v_ptr")], sym("idx"), 8, 0]]], vec![sym("if"), vec![sym("=="), sym("ek"), sym("cur")], vec![sym("progn"), vec![sym("set!"), sym("seen"), 1], vec![sym("break")]]], vec![sym("if"), vec![sym("=="), sym("ek"), 0], vec![sym("break")]], vec![sym("set!"), sym("idx"), vec![sym("and"), vec![sym("+"), sym("idx"), 1], sym("mask")]]]], vec![sym("if"), vec![sym("!="), sym("seen"), 0], vec![sym("progn"), vec![sym("set!"), sym("cur"), 0], vec![sym("continue")]]], vec![sym("if"), vec![sym(">="), vec![sym("shl"), sym("v_len"), 1], sym("v_cap")], vec![sym("let*"), vec![vec![sym("ncap"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("v_cap"), 64], 512, vec![sym("shl"), sym("v_cap"), 1]]], vec![sym("nbytes"), sym("i64"), vec![sym("shl"), sym("ncap"), 3]], vec![sym("nv"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("nbytes"), 3, 34, -1, 0]]], vec![sym("if"), vec![sym("or"), vec![sym("<="), sym("nv"), 0], vec![sym("u>"), sym("nv"), -4096]], vec![sym("progn"), vec![sym("set!"), sym("res"), 4], vec![sym("break")]]], vec![sym("let"), vec![vec![sym("nmask"), sym("i64"), vec![sym("-"), sym("ncap"), 1]], vec![sym("ri"), sym("i64"), 0]], vec![sym("while"), vec![sym("<"), sym("ri"), sym("v_cap")], vec![sym("let"), vec![vec![sym("ek"), sym("i64"), vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("v_ptr")], sym("ri"), 8, 0]]], vec![sym("if"), vec![sym("!="), sym("ek"), 0], vec![sym("let*"), vec![vec![sym("rk"), sym("i64"), vec![sym("shr"), sym("ek"), 3]], vec![sym("rj"), sym("i64"), vec![sym("and"), vec![sym("*"), vec![sym("xor"), sym("rk"), vec![sym("shr"), sym("rk"), 30]], -7046029254386353131], sym("nmask")]]], vec![sym("while"), vec![sym("!="), vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("nv")], sym("rj"), 8, 0], 0], vec![sym("set!"), sym("rj"), vec![sym("and"), vec![sym("+"), sym("rj"), 1], sym("nmask")]]], vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("nv")], sym("rj"), 8, 0, sym("ek")]]]], vec![sym("set!"), sym("ri"), vec![sym("+"), sym("ri"), 1]]], vec![sym("if"), vec![sym("!="), sym("v_cap"), 64], vec![sym("sys-void"), sym("munmap"), sym("v_ptr"), vec![sym("shl"), sym("v_cap"), 3]]], vec![sym("set!"), sym("v_ptr"), sym("nv")], vec![sym("set!"), sym("v_cap"), sym("ncap")], vec![sym("set!"), sym("idx"), vec![sym("and"), vec![sym("*"), vec![sym("xor"), sym("hk"), vec![sym("shr"), sym("hk"), 30]], -7046029254386353131], sym("nmask")]], vec![sym("while"), vec![sym("!="), vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("v_ptr")], sym("idx"), 8, 0], 0], vec![sym("set!"), sym("idx"), vec![sym("and"), vec![sym("+"), sym("idx"), 1], sym("nmask")]]]]]], vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("v_ptr")], sym("idx"), 8, 0, sym("cur")], vec![sym("set!"), sym("v_len"), vec![sym("+"), sym("v_len"), 1]]], vec![sym("let"), vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("cur"), 7]]], vec![sym("if"), vec![sym("=="), sym("tg"), 1], vec![sym("let*"), vec![vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]]], vec![sym("hd"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 8]], vec![sym("tl"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 16]], vec![sym("hc"), sym("i64"), vec![sym("call"), "rt_core_nan_cand", sym("hd")]]], vec![sym("if"), vec![sym("=="), sym("hc"), 2], vec![sym("progn"), vec![sym("set!"), sym("res"), 1], vec![sym("break")]]], vec![sym("if"), vec![sym("=="), sym("hc"), 1], vec![sym("progn"), vec![sym("if"), vec![sym(">="), sym("s_len"), sym("s_cap")], vec![sym("let*"), vec![vec![sym("ncap"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("s_cap"), 64], 512, vec![sym("shl"), sym("s_cap"), 1]]], vec![sym("ns"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, vec![sym("shl"), sym("ncap"), 3], 3, 34, -1, 0]]], vec![sym("if"), vec![sym("or"), vec![sym("<="), sym("ns"), 0], vec![sym("u>"), sym("ns"), -4096]], vec![sym("progn"), vec![sym("set!"), sym("res"), 4], vec![sym("break")]]], vec![sym("memcpy"), vec![sym("i64->ptr"), sym("ns")], vec![sym("i64->ptr"), sym("s_ptr")], vec![sym("shl"), sym("s_len"), 3]], vec![sym("if"), vec![sym("!="), sym("s_cap"), 64], vec![sym("sys-void"), sym("munmap"), sym("s_ptr"), vec![sym("shl"), sym("s_cap"), 3]]], vec![sym("set!"), sym("s_ptr"), sym("ns")], vec![sym("set!"), sym("s_cap"), sym("ncap")]]], vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("s_ptr")], sym("s_len"), 8, 0, sym("hd")], vec![sym("set!"), sym("s_len"), vec![sym("+"), sym("s_len"), 1]]]], vec![sym("let"), vec![vec![sym("tc_c"), sym("i64"), vec![sym("call"), "rt_core_nan_cand", sym("tl")]]], vec![sym("if"), vec![sym("=="), sym("tc_c"), 2], vec![sym("progn"), vec![sym("set!"), sym("res"), 1], vec![sym("break")]]], vec![sym("if"), vec![sym("=="), sym("tc_c"), 1], vec![sym("progn"), vec![sym("set!"), sym("cur"), sym("tl")], vec![sym("continue")]]]], vec![sym("set!"), sym("cur"), 0], vec![sym("continue")]]], xa_air_rt_core_has_nan_boxed_step(), vec![sym("set!"), sym("cur"), 0]]], vec![sym("if"), vec![sym("!="), sym("v_cap"), 64], vec![sym("sys-void"), sym("munmap"), sym("v_ptr"), vec![sym("shl"), sym("v_cap"), 3]]], vec![sym("if"), vec![sym("!="), sym("s_cap"), 64], vec![sym("sys-void"), sym("munmap"), sym("s_ptr"), vec![sym("shl"), sym("s_cap"), 3]]], vec![sym("if"), vec![sym("=="), sym("res"), 4], vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), 0]]], vec![sym("ret"), sym("res")]]]]
}

/// Core pair and list routines rt_equal_bool through rt_equal_slow (part 5 of 6 of xa-air-rt-core-list-routines).
// local
fn xa_air_rt_core_list_part_5() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_equal_bool",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let"),
                vec![vec![sym("ca"), sym("val"), sym("a")], vec![sym("cb"), sym("val"), sym("b")]],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("ca")]],
                            vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("cb")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("wa"), sym("wb")],
                            vec![
                                sym("let"),
                                vec![vec![sym("t0"), sym("i64"), vec![sym("and"), sym("wa"), 7]]],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("!="), sym("t0"), 1], vec![sym("!="), sym("t0"), 5]],
                                    vec![sym("ret"), 1]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("sk"), sym("i64"), vec![sym("call"), "rt_core_eq_self_kind", sym("wa")]]],
                                    vec![sym("if"), vec![sym("=="), sym("sk"), 0], vec![sym("ret"), 1]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("sk"), 2],
                                        vec![
                                            sym("ret"),
                                            vec![sym("if"), vec![sym("=="), vec![sym("call"), "rt_core_has_nan", sym("wa")], 0], 1, 0]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("ta"), sym("i64"), vec![sym("and"), sym("wa"), 7]],
                                vec![sym("tb"), sym("i64"), vec![sym("and"), sym("wb"), 7]]
                            ],
                            vec![sym("if"), vec![sym("!="), sym("ta"), sym("tb")], vec![sym("ret"), 0]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("ta"), 2],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("oa"), sym("i64"), vec![sym("-"), sym("wa"), 2]],
                                        vec![sym("ob"), sym("i64"), vec![sym("-"), sym("wb"), 2]],
                                        vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("oa")], 8]],
                                        vec![sym("lb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ob")], 8]]
                                    ],
                                    vec![sym("if"), vec![sym("!="), sym("la"), sym("lb")], vec![sym("ret"), 0]],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![sym("pa"), sym("i64"), vec![sym("+"), sym("oa"), 16]],
                                            vec![sym("pb"), sym("i64"), vec![sym("+"), sym("ob"), 16]],
                                            vec![sym("k"), sym("i64"), 0]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym(">="), sym("la"), 8],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("while"),
                                                    vec![sym("<="), vec![sym("+"), sym("k"), 8], sym("la")],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("!="),
                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("pa"), sym("k")]], 0],
                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("pb"), sym("k")]], 0]
                                                        ],
                                                        vec![sym("ret"), 0]
                                                    ],
                                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("!="),
                                                        vec![
                                                            sym("load"),
                                                            sym("i64"),
                                                            vec![sym("i64->ptr"), vec![sym("+"), sym("pa"), vec![sym("-"), sym("la"), 8]]],
                                                            0
                                                        ],
                                                        vec![
                                                            sym("load"),
                                                            sym("i64"),
                                                            vec![sym("i64->ptr"), vec![sym("+"), sym("pb"), vec![sym("-"), sym("la"), 8]]],
                                                            0
                                                        ]
                                                    ],
                                                    vec![sym("ret"), 0]
                                                ],
                                                vec![sym("ret"), 1]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym(">="), sym("la"), 4],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("!="),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pa")], 0]],
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pb")], 0]]
                                                    ],
                                                    vec![sym("ret"), 0]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("!="),
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("load"),
                                                                sym("i32"),
                                                                vec![sym("i64->ptr"), vec![sym("+"), sym("pa"), vec![sym("-"), sym("la"), 4]]],
                                                                0
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("load"),
                                                                sym("i32"),
                                                                vec![sym("i64->ptr"), vec![sym("+"), sym("pb"), vec![sym("-"), sym("la"), 4]]],
                                                                0
                                                            ]
                                                        ]
                                                    ],
                                                    vec![sym("ret"), 0]
                                                ],
                                                vec![sym("ret"), 1]
                                            ]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("k"), sym("la")],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![sym("ba"), sym("i8"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pa")], sym("k")]],
                                                    vec![sym("bb"), sym("i8"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pb")], sym("k")]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), vec![sym("zext"), sym("i64"), sym("ba")], vec![sym("zext"), sym("i64"), sym("bb")]],
                                                    vec![sym("ret"), 0]
                                                ],
                                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("ret"), 1]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("ta"), 3],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("sa"), sym("val"), vec![sym("call"), "rt_b_symbol_to_string", sym("ca")]],
                                        vec![sym("sb"), sym("val"), vec![sym("call"), "rt_b_symbol_to_string", sym("cb")]]
                                    ],
                                    vec![sym("tailcall"), "rt_equal_bool", sym("sa"), sym("sb")]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("ta"), 1],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("ha"),
                                            sym("val"),
                                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 1]], 8]
                                        ],
                                        vec![
                                            sym("hb"),
                                            sym("val"),
                                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 1]], 8]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("call"), "rt_equal_bool", sym("ha"), sym("hb")], 0],
                                        vec![sym("ret"), 0]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("ca"),
                                        vec![
                                            sym("load"),
                                            sym("val"),
                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("ca")], 1]],
                                            16
                                        ]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("cb"),
                                        vec![
                                            sym("load"),
                                            sym("val"),
                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cb")], 1]],
                                            16
                                        ]
                                    ],
                                    vec![sym("continue")]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("ta"), 5],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("pa_i"), sym("i64"), vec![sym("-"), sym("wa"), 5]],
                                        vec![sym("pb_i"), sym("i64"), vec![sym("-"), sym("wb"), 5]],
                                        vec![sym("ha"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 0]],
                                        vec![sym("hb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 0]],
                                        vec![sym("suba"), sym("i64"), vec![sym("and"), sym("ha"), 248]],
                                        vec![sym("subb"), sym("i64"), vec![sym("and"), sym("hb"), 248]]
                                    ],
                                    vec![sym("if"), vec![sym("!="), sym("suba"), sym("subb")], vec![sym("ret"), 0]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("suba"), 216],
                                        vec![
                                            sym("ret"),
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("f=="),
                                                    vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pa_i")], 8],
                                                    vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pb_i")], 8]
                                                ],
                                                1,
                                                0
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("suba"), 56],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 8]],
                                                vec![sym("lb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 8]]
                                            ],
                                            vec![sym("if"), vec![sym("!="), sym("la"), sym("lb")], vec![sym("ret"), 0]],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("k"), sym("i64"), 0]],
                                                vec![
                                                    sym("while"),
                                                    vec![sym("<"), sym("k"), sym("la")],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("not"),
                                                            vec![
                                                                sym("f=="),
                                                                vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("pa_i")], sym("k"), 8, 16],
                                                                vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("pb_i")], sym("k"), 8, 16]
                                                            ]
                                                        ],
                                                        vec![sym("ret"), 0]
                                                    ],
                                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                                ],
                                                vec![sym("ret"), 1]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("suba"), 88],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 8]],
                                                vec![sym("lb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 8]]
                                            ],
                                            vec![sym("if"), vec![sym("!="), sym("la"), sym("lb")], vec![sym("ret"), 0]],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("k"), sym("i64"), 0]],
                                                vec![
                                                    sym("while"),
                                                    vec![sym("<"), sym("k"), sym("la")],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("not"),
                                                            vec![
                                                                sym("f=="),
                                                                vec![
                                                                    sym("f32->f64"),
                                                                    vec![sym("loadx"), sym("f32"), vec![sym("i64->ptr"), sym("pa_i")], sym("k"), 4, 16]
                                                                ],
                                                                vec![
                                                                    sym("f32->f64"),
                                                                    vec![sym("loadx"), sym("f32"), vec![sym("i64->ptr"), sym("pb_i")], sym("k"), 4, 16]
                                                                ]
                                                            ]
                                                        ],
                                                        vec![sym("ret"), 0]
                                                    ],
                                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                                ],
                                                vec![sym("ret"), 1]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("suba"), 120],
                                        vec![
                                            sym("progn"),
                                            vec![sym("if"), vec![sym("!="), sym("ha"), sym("hb")], vec![sym("ret"), 0]],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![sym("s0a"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("pa_i")], 8]],
                                                    vec![sym("s0b"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("pb_i")], 8]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), vec![sym("val->i64"), sym("s0a")], vec![sym("val->i64"), sym("s0b")]],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), vec![sym("call"), "rt_equal_bool", sym("s0a"), sym("s0b")], 0],
                                                        vec![sym("ret"), 0]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![sym("n"), sym("i64"), vec![sym("shr"), vec![sym("-"), vec![sym("shr"), sym("ha"), 8], 16], 3]],
                                                    vec![sym("k"), sym("i64"), 0]
                                                ],
                                                vec![
                                                    sym("while"),
                                                    vec![sym("<"), sym("k"), sym("n")],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![sym("pa_c"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("ca")], 5]],
                                                            vec![sym("pb_c"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("cb")], 5]]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![
                                                                sym("not"),
                                                                vec![
                                                                    sym("f=="),
                                                                    vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("pa_c")], sym("k"), 8, 16],
                                                                    vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("pb_c")], sym("k"), 8, 16]
                                                                ]
                                                            ],
                                                            vec![sym("ret"), 0]
                                                        ]
                                                    ],
                                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                                ],
                                                vec![sym("ret"), 1]
                                            ]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("!="), sym("suba"), 104], vec![sym("ret"), 0]],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 8]],
                                            vec![sym("lb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 8]]
                                        ],
                                        vec![sym("if"), vec![sym("!="), sym("la"), sym("lb")], vec![sym("ret"), 0]],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("k"), sym("i64"), 0]],
                                            vec![
                                                sym("while"),
                                                vec![sym("<"), sym("k"), sym("la")],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("ea"),
                                                            sym("val"),
                                                            vec![
                                                                sym("loadx"),
                                                                sym("val"),
                                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("ca")], 5]],
                                                                sym("k"),
                                                                8,
                                                                16
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("eb"),
                                                            sym("val"),
                                                            vec![
                                                                sym("loadx"),
                                                                sym("val"),
                                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cb")], 5]],
                                                                sym("k"),
                                                                8,
                                                                16
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), vec![sym("call"), "rt_equal_bool", sym("ea"), sym("eb")], 0],
                                                        vec![sym("ret"), 0]
                                                    ],
                                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                                ]
                                            ]
                                        ],
                                        vec![sym("ret"), 1]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_equal_slow",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("ret"),
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("call"), "rt_equal_bool", sym("a"), sym("b")], 0],
                    vec![sym("true")],
                    vec![None]
                ]
            ]
        ]
    ]
}

/// Core pair and list routines rt_b_equal (part 6 of 6 of xa-air-rt-core-list-routines).
// local
fn xa_air_rt_core_list_part_6() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_equal",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("wa"), sym("wb")],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("wa"), 3], 1],
                            vec![sym("ret"), vec![sym("true")]]
                        ],
                        vec![sym("tailcall"), "rt_equal_slow", sym("a"), sym("b")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("xor"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("ret"), vec![None]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("ta"), sym("i64"), vec![sym("and"), sym("wa"), 7]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ta"), 2],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                vec![sym("tailcall"), "rt_equal_slow", sym("a"), sym("b")]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], 6]]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("la"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], 6]],
                                    vec![sym("ret"), vec![None]]
                                ],
                                vec![sym("if"), vec![sym("=="), sym("la"), 0], vec![sym("ret"), vec![sym("true")]]],
                                vec![
                                    sym("if"),
                                    vec![sym("u<="), sym("la"), 8],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("diff"),
                                                sym("i64"),
                                                vec![
                                                    sym("xor"),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], 14],
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], 14]
                                                ]
                                            ],
                                            vec![
                                                sym("mask"),
                                                sym("i64"),
                                                vec![sym("shr"), -1, vec![sym("shl"), vec![sym("-"), 8, sym("la")], 3]]
                                            ]
                                        ],
                                        vec![
                                            sym("ret"),
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), vec![sym("and"), sym("diff"), sym("mask")], 0],
                                                vec![sym("true")],
                                                vec![None]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("u<="), sym("la"), 16],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("d0"),
                                                sym("i64"),
                                                vec![
                                                    sym("xor"),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], 14],
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], 14]
                                                ]
                                            ],
                                            vec![
                                                sym("d1"),
                                                sym("i64"),
                                                vec![
                                                    sym("xor"),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("wa"), sym("la")]], 6],
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("wb"), sym("la")]], 6]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("ret"),
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), vec![sym("or"), sym("d0"), sym("d1")], 0],
                                                vec![sym("true")],
                                                vec![None]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("impl"),
                                    vec![
                                        sym("x86-64"),
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("pa"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("wa"), 14]]],
                                                vec![sym("pb"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("wb"), 14]]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("u<="), sym("la"), 32],
                                                vec![
                                                    sym("ret"),
                                                    vec![
                                                        sym("select"),
                                                        vec![
                                                            sym("=="),
                                                            vec![
                                                                sym("and"),
                                                                vec![
                                                                    sym("vmask"),
                                                                    vec![
                                                                        sym("veq"),
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("pa"), 0],
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("pb"), 0]
                                                                    ]
                                                                ],
                                                                vec![
                                                                    sym("vmask"),
                                                                    vec![
                                                                        sym("veq"),
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("pa"), vec![sym("-"), sym("la"), 16]],
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("pb"), vec![sym("-"), sym("la"), 16]]
                                                                    ]
                                                                ]
                                                            ],
                                                            65535
                                                        ],
                                                        vec![sym("true")],
                                                        vec![None]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("u>="), sym("la"), 64],
                                                    vec![
                                                        sym("!="),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                                        0
                                                    ]
                                                ],
                                                vec![
                                                    sym("progn"),
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("!="),
                                                            vec![
                                                                sym("and"),
                                                                vec![
                                                                    sym("vmask"),
                                                                    vec![
                                                                        sym("veq"),
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("pa"), vec![sym("-"), sym("la"), 64]],
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("pb"), vec![sym("-"), sym("la"), 64]]
                                                                    ]
                                                                ],
                                                                vec![
                                                                    sym("vmask"),
                                                                    vec![
                                                                        sym("veq"),
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("pa"), vec![sym("-"), sym("la"), 32]],
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("pb"), vec![sym("-"), sym("la"), 32]]
                                                                    ]
                                                                ]
                                                            ],
                                                            4294967295
                                                        ],
                                                        vec![sym("progn"), vec![sym("vzeroupper")], vec![sym("ret"), vec![None]]]
                                                    ],
                                                    vec![
                                                        sym("let"),
                                                        vec![vec![sym("k"), sym("i64"), vec![sym("shr"), vec![sym("-"), sym("la"), 1], 6]]],
                                                        vec![
                                                            sym("while"),
                                                            vec![sym(">"), sym("k"), 0],
                                                            vec![
                                                                sym("if"),
                                                                vec![
                                                                    sym("!="),
                                                                    vec![
                                                                        sym("and"),
                                                                        vec![
                                                                            sym("vmask"),
                                                                            vec![
                                                                                sym("veq"),
                                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("pa"), 0],
                                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("pb"), 0]
                                                                            ]
                                                                        ],
                                                                        vec![
                                                                            sym("vmask"),
                                                                            vec![
                                                                                sym("veq"),
                                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("pa"), 32],
                                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("pb"), 32]
                                                                            ]
                                                                        ]
                                                                    ],
                                                                    4294967295
                                                                ],
                                                                vec![sym("progn"), vec![sym("vzeroupper")], vec![sym("ret"), vec![None]]]
                                                            ],
                                                            vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 64]],
                                                            vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 64]],
                                                            vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]]
                                                        ]
                                                    ],
                                                    vec![sym("vzeroupper")],
                                                    vec![sym("ret"), vec![sym("true")]]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("!="),
                                                    vec![
                                                        sym("and"),
                                                        vec![
                                                            sym("vmask"),
                                                            vec![
                                                                sym("veq"),
                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("pa"), vec![sym("-"), sym("la"), 32]],
                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("pb"), vec![sym("-"), sym("la"), 32]]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("vmask"),
                                                            vec![
                                                                sym("veq"),
                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("pa"), vec![sym("-"), sym("la"), 16]],
                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("pb"), vec![sym("-"), sym("la"), 16]]
                                                            ]
                                                        ]
                                                    ],
                                                    65535
                                                ],
                                                vec![sym("ret"), vec![None]]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("k"), sym("i64"), vec![sym("shr"), vec![sym("-"), sym("la"), 1], 5]]],
                                                vec![
                                                    sym("while"),
                                                    vec![sym(">"), sym("k"), 0],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("!="),
                                                            vec![
                                                                sym("and"),
                                                                vec![
                                                                    sym("vmask"),
                                                                    vec![
                                                                        sym("veq"),
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("pa"), 0],
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("pb"), 0]
                                                                    ]
                                                                ],
                                                                vec![
                                                                    sym("vmask"),
                                                                    vec![
                                                                        sym("veq"),
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("pa"), 16],
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("pb"), 16]
                                                                    ]
                                                                ]
                                                            ],
                                                            65535
                                                        ],
                                                        vec![sym("ret"), vec![None]]
                                                    ],
                                                    vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 32]],
                                                    vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 32]],
                                                    vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]]
                                                ]
                                            ],
                                            vec![sym("ret"), vec![sym("true")]]
                                        ]
                                    ],
                                    vec![
                                        sym("aarch64"),
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("pa"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("wa"), 14]]],
                                                vec![sym("pb"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("wb"), 14]]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("u<="), sym("la"), 32],
                                                vec![
                                                    sym("ret"),
                                                    vec![
                                                        sym("select"),
                                                        vec![
                                                            sym("=="),
                                                            vec![
                                                                sym("vred"),
                                                                sym("max"),
                                                                vec![
                                                                    sym("vadd"),
                                                                    vec![
                                                                        sym("veq"),
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("pa"), 0],
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("pb"), 0]
                                                                    ],
                                                                    vec![
                                                                        sym("veq"),
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("pa"), vec![sym("-"), sym("la"), 16]],
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("pb"), vec![sym("-"), sym("la"), 16]]
                                                                    ]
                                                                ]
                                                            ],
                                                            -2
                                                        ],
                                                        vec![sym("true")],
                                                        vec![None]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("!="),
                                                    vec![
                                                        sym("vred"),
                                                        sym("max"),
                                                        vec![
                                                            sym("vadd"),
                                                            vec![
                                                                sym("veq"),
                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("pa"), vec![sym("-"), sym("la"), 32]],
                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("pb"), vec![sym("-"), sym("la"), 32]]
                                                            ],
                                                            vec![
                                                                sym("veq"),
                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("pa"), vec![sym("-"), sym("la"), 16]],
                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("pb"), vec![sym("-"), sym("la"), 16]]
                                                            ]
                                                        ]
                                                    ],
                                                    -2
                                                ],
                                                vec![sym("ret"), vec![None]]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("k"), sym("i64"), vec![sym("shr"), vec![sym("-"), sym("la"), 1], 5]]],
                                                vec![
                                                    sym("while"),
                                                    vec![sym(">"), sym("k"), 0],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("!="),
                                                            vec![
                                                                sym("vred"),
                                                                sym("max"),
                                                                vec![
                                                                    sym("vadd"),
                                                                    vec![
                                                                        sym("veq"),
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("pa"), 0],
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("pb"), 0]
                                                                    ],
                                                                    vec![
                                                                        sym("veq"),
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("pa"), 16],
                                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("pb"), 16]
                                                                    ]
                                                                ]
                                                            ],
                                                            -2
                                                        ],
                                                        vec![sym("ret"), vec![None]]
                                                    ],
                                                    vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 32]],
                                                    vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 32]],
                                                    vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]]
                                                ]
                                            ],
                                            vec![sym("ret"), vec![sym("true")]]
                                        ]
                                    ],
                                    vec![
                                        sym("portable"),
                                        vec![
                                            sym("if"),
                                            vec![sym("u<="), sym("la"), 32],
                                            vec![
                                                sym("ret"),
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("and"),
                                                        vec![
                                                            sym("=="),
                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], 14],
                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], 14]
                                                        ],
                                                        vec![
                                                            sym("=="),
                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], 22],
                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], 22]
                                                        ],
                                                        vec![
                                                            sym("=="),
                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("wa"), sym("la")]], -2],
                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("wb"), sym("la")]], -2]
                                                        ],
                                                        vec![
                                                            sym("=="),
                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("wa"), sym("la")]], 6],
                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("wb"), sym("la")]], 6]
                                                        ]
                                                    ],
                                                    vec![sym("true")],
                                                    vec![None]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("k"), sym("i64"), 0], vec![sym("lim"), sym("i64"), vec![sym("-"), sym("la"), 8]]],
                                            vec![
                                                sym("while"),
                                                vec![sym("u<"), sym("k"), sym("lim")],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("!="),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("wa"), sym("k")]], 14],
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("wb"), sym("k")]], 14]
                                                    ],
                                                    vec![sym("ret"), vec![None]]
                                                ],
                                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                                            ],
                                            vec![
                                                sym("ret"),
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("=="),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("wa"), sym("lim")]], 14],
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("wb"), sym("lim")]], 14]
                                                    ],
                                                    vec![sym("true")],
                                                    vec![None]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), sym("ta"), 5],
                            vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("sub"),
                                    sym("i64"),
                                    vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], -5], 248]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![
                                        sym("=="),
                                        sym("sub"),
                                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], -5], 248]
                                    ],
                                    vec![
                                        sym("or"),
                                        vec![sym("=="), sym("sub"), 136],
                                        vec![sym("=="), sym("sub"), 184],
                                        vec![sym("=="), sym("sub"), 248]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], 3]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("n"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], 3]],
                                        vec![sym("ret"), vec![None]]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("nb"),
                                                sym("i64"),
                                                vec![
                                                    sym("shl"),
                                                    sym("n"),
                                                    vec![
                                                        sym("select"),
                                                        vec![sym("=="), sym("sub"), 136],
                                                        3,
                                                        vec![sym("select"), vec![sym("=="), sym("sub"), 184], 2, 0]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("tailcall"),
                                            "rt_w1d_eq_bytes_val",
                                            vec![sym("+"), sym("wa"), 11],
                                            sym("nb"),
                                            vec![sym("+"), sym("wb"), 11],
                                            sym("nb")
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), vec![sym("shr"), 98, sym("ta")], 1], 0],
                        vec![sym("ret"), vec![None]]
                    ],
                    vec![sym("tailcall"), "rt_equal_slow", sym("a"), sym("b")]
                ]
            ]
        ]
    ]
}

/// Returns M4a core pair/list routines (cons, car, cdr, length, nth, elt, reverse, list, append, equal).
pub fn xa_air_rt_core_list_routines() -> Val {
    let __th_1 = xa_air_rt_core_list_part_6();
    let __th_2 = xa_append_fast(xa_air_rt_core_list_part_5(), __th_1);
    let __th_3 = xa_append_fast(xa_air_rt_core_list_part_4(), __th_2);
    let __th_4 = xa_append_fast(xa_air_rt_core_list_part_3(), __th_3);
    let __th_5 = xa_append_fast(xa_air_rt_core_list_part_2(), __th_4);
    xa_append_fast(xa_air_rt_core_list_part_1(), __th_5)
}

/// Concatenates all six M4a core portable runtime routine groups in canonical order.
pub fn xa_air_rt_core_routines() -> Val {
    let __th_1 = xa_air_rt_core_vec_io_routines();
    let __th_2 = xa_append_fast(xa_air_rt_core_str_routines(), __th_1);
    let __th_3 = xa_append_fast(xa_air_rt_core_list_routines(), __th_2);
    let __th_4 = xa_append_fast(xa_air_rt_core_num_routines(), __th_3);
    let __th_5 = xa_append_fast(xa_air_rt_core_gc_routines(), __th_4);
    xa_append_fast(xa_air_rt_core_io_err_routines(), __th_5)
}

/// Lowers the standalone M4a core runtime module (xa_rt_core) for a given target architecture.
pub fn xa_air_rt_core_mod(target: Val) -> Val {
    let forms = xa_append_fast(xa_air_rt_core_data(), xa_air_rt_core_routines());
    xa_air_rt_lower_mod("xa_rt_core", forms, target)
}

/// AVX2 byte-range equality (`rt_w1x_eq_bytes_avx_val`) and SIMD 64-bit word fill (`rt_w1x_fill64`).
pub fn xa_air_rt_w1d_simd_extra_a() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1x_eq_bytes_avx_val",
            vec![vec![sym("a"), sym("ptr")], vec![sym("b"), sym("ptr")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("x64-hw-leaf")],
            vec![
                sym("impl"),
                vec![
                    sym("x86-64"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("ae"), sym("ptr"), vec![sym("ptr+"), sym("a"), vec![sym("-"), sym("n"), 32]]],
                            vec![sym("be"), sym("ptr"), vec![sym("ptr+"), sym("b"), vec![sym("-"), sym("n"), 32]]],
                            vec![sym("z"), vec![sym("vec"), sym("i8"), 32], vec![sym("vzero"), vec![sym("vec"), sym("i8"), 32]]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("shl"),
                                    vec![
                                        sym("+"),
                                        vec![
                                            sym("vmask"),
                                            vec![
                                                sym("veq"),
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("a"), 0],
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("b"), 0]
                                            ]
                                        ],
                                        1
                                    ],
                                    32
                                ],
                                0
                            ],
                            vec![sym("progn"), vec![sym("vzeroupper")], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("adv"),
                                    sym("i64"),
                                    vec![sym("-"), 32, vec![sym("and"), vec![sym("ptr->i64"), sym("a")], 31]]
                                ],
                                vec![sym("rem"), sym("i64"), vec![sym("-"), sym("n"), sym("adv")]]
                            ],
                            vec![sym("set!"), sym("a"), vec![sym("ptr+"), sym("a"), sym("adv")]],
                            vec![sym("set!"), sym("b"), vec![sym("ptr+"), sym("b"), sym("adv")]],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("rem"), 256],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("a"), vec![sym("ptr+"), sym("a"), 128]],
                                    vec![sym("set!"), sym("b"), vec![sym("ptr+"), sym("b"), 128]],
                                    vec![
                                        sym("while"),
                                        vec![sym(">="), sym("rem"), 256],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("m0"),
                                                    vec![sym("vec"), sym("i8"), 32],
                                                    vec![
                                                        sym("vor"),
                                                        vec![
                                                            sym("vxor"),
                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("a"), -128],
                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("b"), -128]
                                                        ],
                                                        vec![
                                                            sym("vxor"),
                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("a"), -96],
                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("b"), -96]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("m1"),
                                                    vec![sym("vec"), sym("i8"), 32],
                                                    vec![
                                                        sym("vor"),
                                                        vec![
                                                            sym("vxor"),
                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("a"), -64],
                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("b"), -64]
                                                        ],
                                                        vec![
                                                            sym("vxor"),
                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("a"), -32],
                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("b"), -32]
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("m01"), vec![sym("vec"), sym("i8"), 32], vec![sym("vor"), sym("m0"), sym("m1")]],
                                                vec![
                                                    sym("m2"),
                                                    vec![sym("vec"), sym("i8"), 32],
                                                    vec![
                                                        sym("vor"),
                                                        vec![
                                                            sym("vxor"),
                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("a"), 0],
                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("b"), 0]
                                                        ],
                                                        vec![
                                                            sym("vxor"),
                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("a"), 32],
                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("b"), 32]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("m3"),
                                                    vec![sym("vec"), sym("i8"), 32],
                                                    vec![
                                                        sym("vor"),
                                                        vec![
                                                            sym("vxor"),
                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("a"), 64],
                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("b"), 64]
                                                        ],
                                                        vec![
                                                            sym("vxor"),
                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("a"), 96],
                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("b"), 96]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("!="),
                                                    vec![
                                                        sym("shl"),
                                                        vec![
                                                            sym("+"),
                                                            vec![
                                                                sym("vmask"),
                                                                vec![sym("veq"), vec![sym("vor"), sym("m01"), vec![sym("vor"), sym("m2"), sym("m3")]], sym("z")]
                                                            ],
                                                            1
                                                        ],
                                                        32
                                                    ],
                                                    0
                                                ],
                                                vec![sym("progn"), vec![sym("vzeroupper")], vec![sym("ret"), vec![None]]]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("a"), vec![sym("ptr+"), sym("a"), 256]],
                                        vec![sym("set!"), sym("b"), vec![sym("ptr+"), sym("b"), 256]],
                                        vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), 256]]
                                    ],
                                    vec![sym("set!"), sym("a"), vec![sym("ptr+"), sym("a"), -128]],
                                    vec![sym("set!"), sym("b"), vec![sym("ptr+"), sym("b"), -128]]
                                ]
                            ],
                            vec![
                                sym("while"),
                                vec![sym(">="), sym("rem"), 32],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("shl"),
                                            vec![
                                                sym("+"),
                                                vec![
                                                    sym("vmask"),
                                                    vec![
                                                        sym("veq"),
                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("a"), 0],
                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("b"), 0]
                                                    ]
                                                ],
                                                1
                                            ],
                                            32
                                        ],
                                        0
                                    ],
                                    vec![sym("progn"), vec![sym("vzeroupper")], vec![sym("ret"), vec![None]]]
                                ],
                                vec![sym("set!"), sym("a"), vec![sym("ptr+"), sym("a"), 32]],
                                vec![sym("set!"), sym("b"), vec![sym("ptr+"), sym("b"), 32]],
                                vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), 32]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("rem"), 0],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("shl"),
                                            vec![
                                                sym("+"),
                                                vec![
                                                    sym("vmask"),
                                                    vec![
                                                        sym("veq"),
                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("ae"), 0],
                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 32], sym("be"), 0]
                                                    ]
                                                ],
                                                1
                                            ],
                                            32
                                        ],
                                        0
                                    ],
                                    vec![sym("progn"), vec![sym("vzeroupper")], vec![sym("ret"), vec![None]]]
                                ]
                            ]
                        ],
                        vec![sym("vzeroupper")],
                        vec![sym("ret"), vec![sym("true")]]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("tailcall"),
                        "rt_w1d_eq_bytes_val",
                        vec![sym("ptr->i64"), sym("a")],
                        sym("n"),
                        vec![sym("ptr->i64"), sym("b")],
                        sym("n")
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1x_eq_bytes_avx",
            vec![vec![sym("pa"), sym("i64")], vec![sym("pb"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("noinline")],
            vec![
                sym("ret"),
                vec![
                    sym("select"),
                    vec![
                        sym("=="),
                        vec![
                            sym("val->i64"),
                            vec![
                                sym("call"),
                                "rt_w1x_eq_bytes_avx_val",
                                vec![sym("i64->ptr"), sym("pa")],
                                vec![sym("i64->ptr"), sym("pb")],
                                sym("n")
                            ]
                        ],
                        7
                    ],
                    0,
                    1
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1x_fill64",
            vec![
                vec![sym("dp"), sym("ptr")],
                vec![sym("nw"), sym("i64")],
                vec![sym("w64"), sym("i64")],
                vec![sym("res"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("x86-64"),
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym(">="), sym("nw"), 16],
                            vec![
                                sym("!="),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                0
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("v"),
                                    vec![sym("vec"), sym("i64"), 4],
                                    vec![sym("vbcast"), vec![sym("vec"), sym("i64"), 4], sym("w64")]
                                ],
                                vec![sym("k"), sym("i64"), vec![sym("shr"), sym("nw"), 4]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym(">"), sym("k"), 0],
                                vec![sym("vstore"), vec![sym("vec"), sym("i64"), 4], sym("dp"), 0, sym("v")],
                                vec![sym("vstore"), vec![sym("vec"), sym("i64"), 4], sym("dp"), 32, sym("v")],
                                vec![sym("vstore"), vec![sym("vec"), sym("i64"), 4], sym("dp"), 64, sym("v")],
                                vec![sym("vstore"), vec![sym("vec"), sym("i64"), 4], sym("dp"), 96, sym("v")],
                                vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), 128]],
                                vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]]
                            ],
                            vec![sym("set!"), sym("k"), vec![sym("and"), vec![sym("shr"), sym("nw"), 2], 3]],
                            vec![
                                sym("while"),
                                vec![sym(">"), sym("k"), 0],
                                vec![sym("vstore"), vec![sym("vec"), sym("i64"), 4], sym("dp"), 0, sym("v")],
                                vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), 32]],
                                vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]]
                            ],
                            vec![sym("vzeroupper")],
                            vec![sym("set!"), sym("k"), vec![sym("and"), sym("nw"), 3]],
                            vec![
                                sym("while"),
                                vec![sym(">"), sym("k"), 0],
                                vec![sym("store"), sym("i64"), sym("dp"), 0, sym("w64")],
                                vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), 8]],
                                vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]]
                            ],
                            vec![sym("ret"), sym("res")]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("v"),
                                vec![sym("vec"), sym("i64"), 2],
                                vec![sym("vbcast"), vec![sym("vec"), sym("i64"), 2], sym("w64")]
                            ],
                            vec![sym("k"), sym("i64"), vec![sym("shr"), sym("nw"), 3]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym(">"), sym("k"), 0],
                            vec![sym("vstore"), vec![sym("vec"), sym("i64"), 2], sym("dp"), 0, sym("v")],
                            vec![sym("vstore"), vec![sym("vec"), sym("i64"), 2], sym("dp"), 16, sym("v")],
                            vec![sym("vstore"), vec![sym("vec"), sym("i64"), 2], sym("dp"), 32, sym("v")],
                            vec![sym("vstore"), vec![sym("vec"), sym("i64"), 2], sym("dp"), 48, sym("v")],
                            vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), 64]],
                            vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]]
                        ],
                        vec![sym("set!"), sym("k"), vec![sym("and"), vec![sym("shr"), sym("nw"), 1], 3]],
                        vec![
                            sym("while"),
                            vec![sym(">"), sym("k"), 0],
                            vec![sym("vstore"), vec![sym("vec"), sym("i64"), 2], sym("dp"), 0, sym("v")],
                            vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), 16]],
                            vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("nw"), 1], 0],
                            vec![sym("store"), sym("i64"), sym("dp"), 0, sym("w64")]
                        ],
                        vec![sym("ret"), sym("res")]
                    ]
                ],
                vec![
                    sym("aarch64"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("v"),
                                vec![sym("vec"), sym("i64"), 2],
                                vec![sym("vbcast"), vec![sym("vec"), sym("i64"), 2], sym("w64")]
                            ],
                            vec![sym("k"), sym("i64"), vec![sym("shr"), sym("nw"), 3]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym(">"), sym("k"), 0],
                            vec![sym("vstore"), vec![sym("vec"), sym("i64"), 2], sym("dp"), 0, sym("v")],
                            vec![sym("vstore"), vec![sym("vec"), sym("i64"), 2], sym("dp"), 16, sym("v")],
                            vec![sym("vstore"), vec![sym("vec"), sym("i64"), 2], sym("dp"), 32, sym("v")],
                            vec![sym("vstore"), vec![sym("vec"), sym("i64"), 2], sym("dp"), 48, sym("v")],
                            vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), 64]],
                            vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]]
                        ],
                        vec![sym("set!"), sym("k"), vec![sym("and"), vec![sym("shr"), sym("nw"), 1], 3]],
                        vec![
                            sym("while"),
                            vec![sym(">"), sym("k"), 0],
                            vec![sym("vstore"), vec![sym("vec"), sym("i64"), 2], sym("dp"), 0, sym("v")],
                            vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), 16]],
                            vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("nw"), 1], 0],
                            vec![sym("store"), sym("i64"), sym("dp"), 0, sym("w64")]
                        ],
                        vec![sym("ret"), sym("res")]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![vec![sym("k"), sym("i64"), vec![sym("shr"), sym("nw"), 2]]],
                        vec![
                            sym("while"),
                            vec![sym(">"), sym("k"), 0],
                            vec![sym("store"), sym("i64"), sym("dp"), 0, sym("w64")],
                            vec![sym("store"), sym("i64"), sym("dp"), 8, sym("w64")],
                            vec![sym("store"), sym("i64"), sym("dp"), 16, sym("w64")],
                            vec![sym("store"), sym("i64"), sym("dp"), 24, sym("w64")],
                            vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), 32]],
                            vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]]
                        ],
                        vec![sym("set!"), sym("k"), vec![sym("and"), sym("nw"), 3]],
                        vec![
                            sym("while"),
                            vec![sym(">"), sym("k"), 0],
                            vec![sym("store"), sym("i64"), sym("dp"), 0, sym("w64")],
                            vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), 8]],
                            vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]]
                        ],
                        vec![sym("ret"), sym("res")]
                    ]
                ]
            ]
        ]
    ]
}

/// AVX2 exact 128-bit i64-vec sum kernel (`rt_w1x_i64_sum_avx`): sums sign-extended lo32/hi32 lanes via vpmovsxdq +
/// vpaddq and counts negative low halves via vmovmskps + popcnt, then folds to an inline fixnum or BigInt.
pub fn xa_air_rt_w1d_simd_extra_b() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1x_i64_sum_avx",
            vec![vec![sym("p"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("x86-64"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("s0"),
                                vec![sym("vec"), sym("i64"), 4],
                                vec![sym("vzero"), vec![sym("vec"), sym("i64"), 4]]
                            ],
                            vec![
                                sym("s1"),
                                vec![sym("vec"), sym("i64"), 4],
                                vec![sym("vzero"), vec![sym("vec"), sym("i64"), 4]]
                            ],
                            vec![
                                sym("s2"),
                                vec![sym("vec"), sym("i64"), 4],
                                vec![sym("vzero"), vec![sym("vec"), sym("i64"), 4]]
                            ],
                            vec![
                                sym("s3"),
                                vec![sym("vec"), sym("i64"), 4],
                                vec![sym("vzero"), vec![sym("vec"), sym("i64"), 4]]
                            ],
                            vec![sym("c"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]],
                            vec![sym("k"), sym("i64"), vec![sym("shr"), sym("n"), 4]],
                            vec![sym("neg_cnt"), sym("i64"), 0],
                            vec![sym("buf"), sym("ptr"), vec![sym("alloca"), 32]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym(">"), sym("k"), 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("m0"),
                                        sym("i64"),
                                        vec![
                                            sym("or"),
                                            vec![sym("vmask"), vec![sym("vload"), vec![sym("vec"), sym("i32"), 8], sym("c"), 0]],
                                            vec![
                                                sym("shl"),
                                                vec![sym("vmask"), vec![sym("vload"), vec![sym("vec"), sym("i32"), 8], sym("c"), 32]],
                                                8
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("m1"),
                                        sym("i64"),
                                        vec![
                                            sym("or"),
                                            vec![sym("vmask"), vec![sym("vload"), vec![sym("vec"), sym("i32"), 8], sym("c"), 64]],
                                            vec![
                                                sym("shl"),
                                                vec![sym("vmask"), vec![sym("vload"), vec![sym("vec"), sym("i32"), 8], sym("c"), 96]],
                                                8
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("neg_cnt"),
                                    vec![
                                        sym("+"),
                                        sym("neg_cnt"),
                                        vec![
                                            sym("popcnt"),
                                            vec![sym("and"), vec![sym("or"), sym("m0"), vec![sym("shl"), sym("m1"), 16]], 1431655765]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("s0"),
                                vec![
                                    sym("vadd"),
                                    sym("s0"),
                                    vec![
                                        sym("vwiden"),
                                        vec![sym("vec"), sym("i64"), 4],
                                        vec![sym("vload"), vec![sym("vec"), sym("i32"), 4], sym("c"), 0]
                                    ]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("s1"),
                                vec![
                                    sym("vadd"),
                                    sym("s1"),
                                    vec![
                                        sym("vwiden"),
                                        vec![sym("vec"), sym("i64"), 4],
                                        vec![sym("vload"), vec![sym("vec"), sym("i32"), 4], sym("c"), 16]
                                    ]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("s2"),
                                vec![
                                    sym("vadd"),
                                    sym("s2"),
                                    vec![
                                        sym("vwiden"),
                                        vec![sym("vec"), sym("i64"), 4],
                                        vec![sym("vload"), vec![sym("vec"), sym("i32"), 4], sym("c"), 32]
                                    ]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("s3"),
                                vec![
                                    sym("vadd"),
                                    sym("s3"),
                                    vec![
                                        sym("vwiden"),
                                        vec![sym("vec"), sym("i64"), 4],
                                        vec![sym("vload"), vec![sym("vec"), sym("i32"), 4], sym("c"), 48]
                                    ]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("s0"),
                                vec![
                                    sym("vadd"),
                                    sym("s0"),
                                    vec![
                                        sym("vwiden"),
                                        vec![sym("vec"), sym("i64"), 4],
                                        vec![sym("vload"), vec![sym("vec"), sym("i32"), 4], sym("c"), 64]
                                    ]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("s1"),
                                vec![
                                    sym("vadd"),
                                    sym("s1"),
                                    vec![
                                        sym("vwiden"),
                                        vec![sym("vec"), sym("i64"), 4],
                                        vec![sym("vload"), vec![sym("vec"), sym("i32"), 4], sym("c"), 80]
                                    ]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("s2"),
                                vec![
                                    sym("vadd"),
                                    sym("s2"),
                                    vec![
                                        sym("vwiden"),
                                        vec![sym("vec"), sym("i64"), 4],
                                        vec![sym("vload"), vec![sym("vec"), sym("i32"), 4], sym("c"), 96]
                                    ]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("s3"),
                                vec![
                                    sym("vadd"),
                                    sym("s3"),
                                    vec![
                                        sym("vwiden"),
                                        vec![sym("vec"), sym("i64"), 4],
                                        vec![sym("vload"), vec![sym("vec"), sym("i32"), 4], sym("c"), 112]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("c"), vec![sym("ptr+"), sym("c"), 128]],
                            vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("n"), 8], 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("m0"),
                                            sym("i64"),
                                            vec![
                                                sym("or"),
                                                vec![sym("vmask"), vec![sym("vload"), vec![sym("vec"), sym("i32"), 8], sym("c"), 0]],
                                                vec![
                                                    sym("shl"),
                                                    vec![sym("vmask"), vec![sym("vload"), vec![sym("vec"), sym("i32"), 8], sym("c"), 32]],
                                                    8
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("neg_cnt"),
                                        vec![sym("+"), sym("neg_cnt"), vec![sym("popcnt"), vec![sym("and"), sym("m0"), 21845]]]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("s0"),
                                    vec![
                                        sym("vadd"),
                                        sym("s0"),
                                        vec![
                                            sym("vwiden"),
                                            vec![sym("vec"), sym("i64"), 4],
                                            vec![sym("vload"), vec![sym("vec"), sym("i32"), 4], sym("c"), 0]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("s1"),
                                    vec![
                                        sym("vadd"),
                                        sym("s1"),
                                        vec![
                                            sym("vwiden"),
                                            vec![sym("vec"), sym("i64"), 4],
                                            vec![sym("vload"), vec![sym("vec"), sym("i32"), 4], sym("c"), 16]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("s2"),
                                    vec![
                                        sym("vadd"),
                                        sym("s2"),
                                        vec![
                                            sym("vwiden"),
                                            vec![sym("vec"), sym("i64"), 4],
                                            vec![sym("vload"), vec![sym("vec"), sym("i32"), 4], sym("c"), 32]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("s3"),
                                    vec![
                                        sym("vadd"),
                                        sym("s3"),
                                        vec![
                                            sym("vwiden"),
                                            vec![sym("vec"), sym("i64"), 4],
                                            vec![sym("vload"), vec![sym("vec"), sym("i32"), 4], sym("c"), 48]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("c"), vec![sym("ptr+"), sym("c"), 64]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("n"), 4], 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("set!"),
                                    sym("neg_cnt"),
                                    vec![
                                        sym("+"),
                                        sym("neg_cnt"),
                                        vec![
                                            sym("popcnt"),
                                            vec![
                                                sym("and"),
                                                vec![sym("vmask"), vec![sym("vload"), vec![sym("vec"), sym("i32"), 8], sym("c"), 0]],
                                                85
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("s0"),
                                    vec![
                                        sym("vadd"),
                                        sym("s0"),
                                        vec![
                                            sym("vwiden"),
                                            vec![sym("vec"), sym("i64"), 4],
                                            vec![sym("vload"), vec![sym("vec"), sym("i32"), 4], sym("c"), 0]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("s1"),
                                    vec![
                                        sym("vadd"),
                                        sym("s1"),
                                        vec![
                                            sym("vwiden"),
                                            vec![sym("vec"), sym("i64"), 4],
                                            vec![sym("vload"), vec![sym("vec"), sym("i32"), 4], sym("c"), 16]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("c"), vec![sym("ptr+"), sym("c"), 32]]
                            ]
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i64"), 4],
                            sym("buf"),
                            0,
                            vec![sym("vadd"), vec![sym("vadd"), sym("s0"), sym("s1")], vec![sym("vadd"), sym("s2"), sym("s3")]]
                        ],
                        vec![sym("vzeroupper")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("sl"),
                                    sym("i64"),
                                    vec![
                                        sym("+"),
                                        vec![sym("load"), sym("i64"), sym("buf"), 0],
                                        vec![sym("load"), sym("i64"), sym("buf"), 16]
                                    ]
                                ],
                                vec![
                                    sym("sh"),
                                    sym("i64"),
                                    vec![
                                        sym("+"),
                                        vec![
                                            sym("+"),
                                            vec![sym("load"), sym("i64"), sym("buf"), 8],
                                            vec![sym("load"), sym("i64"), sym("buf"), 24]
                                        ],
                                        sym("neg_cnt")
                                    ]
                                ],
                                vec![sym("r"), sym("i64"), vec![sym("and"), sym("n"), 3]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym(">"), sym("r"), 0],
                                vec![
                                    sym("set!"),
                                    sym("sl"),
                                    vec![sym("+"), sym("sl"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("c"), 0]]]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("sh"),
                                    vec![sym("+"), sym("sh"), vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), sym("c"), 4]]]
                                ],
                                vec![sym("set!"), sym("c"), vec![sym("ptr+"), sym("c"), 8]],
                                vec![sym("set!"), sym("r"), vec![sym("-"), sym("r"), 1]]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("l1"), sym("i64"), vec![sym("shl"), sym("sh"), 32]],
                                    vec![sym("lo"), sym("i64"), vec![sym("+"), sym("l1"), sym("sl")]],
                                    vec![
                                        sym("hi"),
                                        sym("i64"),
                                        vec![
                                            sym("+"),
                                            vec![sym("+"), vec![sym("sar"), sym("sh"), 32], vec![sym("sar"), sym("sl"), 63]],
                                            vec![sym("if"), vec![sym("u<"), sym("lo"), sym("l1")], 1, 0]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("hi"), vec![sym("sar"), sym("lo"), 63]],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("sx"), sym("i64"), vec![sym("shl"), sym("lo"), 3]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("sar"), sym("sx"), 3], sym("lo")],
                                            vec![sym("ret"), vec![sym("fix-word"), sym("sx")]]
                                        ]
                                    ]
                                ],
                                vec![sym("tailcall"), "rt_w1d_i128_to_val", sym("lo"), sym("hi")]
                            ]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), vec![sym("fix-word"), 0]]]
            ]
        ]
    ]
}

