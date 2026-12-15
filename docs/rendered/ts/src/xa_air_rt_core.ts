// [Alien pure view (ts) | 27 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/** Returns M4a core portable runtime static (data ...) forms: formatting tokens, type names, and error messages. */
export function xaAirRtCoreData(): unknown {
  return [
    [sym("data"), "rt_d_err_pfx", "string", "LispError: "],
    [sym("data"), "rt_d_bt_hdr", "string", "Backtrace:\n"],
    [sym("data"), "rt_d_bt_at", "string", "  at "],
    [sym("data"), "rt_d_nl", "string", "\n"],
    [sym("data"), "rt_d_sp", "string", " "],
    [sym("data"), "rt_d_dot", "string", " . "],
    [sym("data"), "rt_d_lparen", "string", "("],
    [sym("data"), "rt_d_rparen", "string", ")"],
    [sym("data"), "rt_d_vec_open", "string", "#("],
    [sym("data"), "rt_d_nil", "string", "nil"],
    [sym("data"), "rt_d_t", "string", "t"],
    [
      sym("data"),
      "rt_d_sym_t_obj",
      "raw",
      [
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n
      ]
    ],
    [sym("data"), "rt_d_empty", "string", ""],
    [sym("data"), "rt_d_quote", "string", "\""],
    [sym("data"), "rt_d_esc_q", "string", "\\\""],
    [sym("data"), "rt_d_esc_bs", "string", "\\\\"],
    [sym("data"), "rt_d_clo_str", "string", "#<fn>"],
    [sym("data"), "rt_d_f64_str", "string", "#<f64>"],
    [sym("data"), "rt_d_big_str", "string", "#<bigint>"],
    [sym("data"), "rt_d_obj_str", "string", "#<obj>"],
    [sym("data"), "rt_d_msg_pair", "string", "Expected pair\n"],
    [sym("data"), "rt_d_msg_not_num", "string", "Expected integer\n"],
    [sym("data"), "rt_d_msg_not_str", "string", "Expected string\n"],
    [sym("data"), "rt_d_msg_not_vec", "string", "Expected vector\n"],
    [sym("data"), "rt_d_msg_div_zero", "string", "Division by zero\n"],
    [sym("data"), "rt_d_msg_oob", "string", "Index out of bounds\n"],
    [sym("data"), "rt_d_msg_str_big", "string", "String length limit exceeded (limit 67108864 bytes)\n"],
    [sym("data"), "rt_d_msg_arity", "string", "Arity mismatch\n"],
    [sym("data"), "rt_d_msg_notfn", "string", "Not callable\n"],
    [
      sym("data"),
      "rt_d_msg_gc_oom",
      "string",
      "Out of memory: heap size limit exceeded or cannot map more heap\n"
    ],
    [sym("data"), "rt_d_msg_stk_ovf", "string", "Stack overflow\n"],
    [sym("data"), "rt_d_msg_append_arg", "string", "append expects lists, got "],
    [sym("data"), "rt_d_type_nil", "string", "nil"],
    [sym("data"), "rt_d_type_int", "string", "integer"],
    [sym("data"), "rt_d_type_pair", "string", "pair"],
    [sym("data"), "rt_d_type_str", "string", "string"],
    [sym("data"), "rt_d_type_sym", "string", "symbol"],
    [sym("data"), "rt_d_type_fn", "string", "function"],
    [sym("data"), "rt_d_type_obj", "string", "object"],
    [sym("data"), "rt_d_type_vec", "string", "vec"],
    [sym("data"), "rt_d_type_f32v", "string", "f32-vec"],
    [sym("data"), "rt_d_type_i64v", "string", "i64-vec"],
    [sym("data"), "rt_d_type_map", "string", "map"],
    [sym("data"), "rt_d_type_i32v", "string", "i32-vec"],
    [sym("data"), "rt_d_type_slice", "string", "slice"],
    [sym("data"), "rt_d_type_strbuf", "string", "strbuf"],
    [sym("data"), "rt_d_type_eb", "string", "ext-bytes"],
    [sym("data"), "rt_d_type_mb", "string", "mut-bytes"],
    [sym("data"), "rt_d_type_f64", "string", "f64"],
    [sym("data"), "rt_d_type_u8v", "string", "u8-vec"],
    [sym("data"), "rt_d_type_f64v", "string", "f64-vec"],
    [sym("data"), "rt_d_type_pid", "string", "pid"],
    [sym("data"), "rt_d_type_struct", "string", "struct"],
    [sym("data"), "rt_d_msg_user", "string", "Runtime error"],
    [sym("data"), "rt_d_msg_error", "string", "error"],
    [sym("data"), "rt_d_msg_type", "string", "Runtime type error\n"],
    [
      sym("data"),
      "rt_d_msg_i64raw_ovf",
      "string",
      "i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\n"
    ],
    [
      sym("data"),
      "rt_d_msg_i64ovf",
      "string",
      "i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)\n"
    ],
    [sym("data"), "rt_d_msg_i64ty_pair", "string", "Type error: expected i64, got pair\n"],
    [sym("data"), "rt_d_msg_i64ty_str", "string", "Type error: expected i64, got string\n"],
    [sym("data"), "rt_d_msg_i64ty_sym", "string", "Type error: expected i64, got symbol\n"],
    [sym("data"), "rt_d_msg_i64ty_fn", "string", "Type error: expected i64, got function\n"],
    [sym("data"), "rt_d_msg_i64ty_vec", "string", "Type error: expected i64, got vec\n"],
    [sym("data"), "rt_d_msg_i64ty_f32v", "string", "Type error: expected i64, got f32-vec\n"],
    [sym("data"), "rt_d_msg_i64ty_i64v", "string", "Type error: expected i64, got i64-vec\n"],
    [sym("data"), "rt_d_msg_i64ty_map", "string", "Type error: expected i64, got map\n"],
    [sym("data"), "rt_d_msg_i64ty_i32v", "string", "Type error: expected i64, got i32-vec\n"],
    [sym("data"), "rt_d_msg_i64ty_slice", "string", "Type error: expected i64, got slice\n"],
    [sym("data"), "rt_d_msg_i64ty_f64", "string", "Type error: expected i64, got f64\n"],
    [sym("data"), "rt_d_msg_i64ty_u8v", "string", "Type error: expected i64, got u8-vec\n"],
    [sym("data"), "rt_d_msg_i64ty_f64v", "string", "Type error: expected i64, got f64-vec\n"],
    [sym("data"), "rt_d_msg_i64ty_pid", "string", "Type error: expected i64, got pid\n"],
    [sym("data"), "rt_d_msg_i64ty_struct", "string", "Type error: expected i64, got struct\n"],
    [sym("data"), "rt_d_msg_i64ty_obj", "string", "Type error: expected i64, got object\n"],
    [sym("data"), "rt_d_msg_i64ty_nil", "string", "Type error: expected i64, got nil\n"],
    [sym("data"), "rt_d_msg_i64ty_int", "string", "Type error: expected i64, got integer\n"],
    [sym("data"), "rt_d_ar_pfx", "string", "Arity mismatch: "],
    [sym("data"), "rt_d_ar_expects", "string", " expects "],
    [sym("data"), "rt_d_ar_arg", "string", " argument"],
    [sym("data"), "rt_d_ar_s", "string", "s"],
    [sym("data"), "rt_d_ar_got", "string", ", got "],
    [sym("data"), "rt_d_msg_sb_cap", "string", "Capability violation"],
    [sym("data"), "rt_d_msg_fuel", "string", "Sandbox fuel exhausted"],
    [sym("data"), "rt_d_msg_catch_depth", "string", "Catch-return nesting depth exceeded"],
    [sym("data"), "rt_d_efs_sapp", "string", "string-append expects strings, got "],
    [sym("data"), "rt_d_ef_len", "string", "len expects str, vec, map, slice, or list, got "],
    [sym("data"), "rt_d_ef_at", "string", "at expects str, list, vec, typed vec, or slice, got "],
    [sym("data"), "rt_d_ef_put", "string", "put expects vec, typed vec, f64-vec, or map, got "],
    [sym("data"), "rt_d_ef_int", "string", "int expects integer, str, or f64, got "],
    [sym("data"), "rt_d_ef_sym", "string", "sym expects str, sym, or slice, got "],
    [sym("data"), "rt_d_ef_vref", "string", "vec-ref expects vec, got "],
    [sym("data"), "rt_d_ef_vset", "string", "vec-set expects vec, got "],
    [sym("data"), "rt_d_ef_f64", "string", "expected an f64 value, got "],
    [sym("data"), "rt_d_ef_f64v", "string", "f64-vec operation expects an f64-vec, got "],
    [sym("data"), "rt_d_ef_f32v", "string", "f32-vec operation expects an f32-vec, got "],
    [sym("data"), "rt_d_ef_i32v", "string", "i32-vec operation expects an i32-vec, got "],
    [sym("data"), "rt_d_ef_u8v", "string", "u8-vec operation expects a u8-vec, got "],
    [sym("data"), "rt_d_ef_i64v", "string", "i64-vec operation expects an i64-vec, got "],
    [sym("data"), "rt_d_ef_aplist", "string", "apply expects a proper list as its last argument, got "],
    [sym("data"), "rt_d_ef_vsz1", "string", "Vector size out of range (valid sizes are 0 to "],
    [sym("data"), "rt_d_ef_vsz2", "string", " elements)\n"],
    [
      sym("data"),
      "rt_d_ef_vsz_33m",
      "string",
      "Vector size out of range (valid sizes are 0 to 33554432 elements)\n"
    ],
    [
      sym("data"),
      "rt_d_ef_vsz_134m",
      "string",
      "Vector size out of range (valid sizes are 0 to 134217724 elements)\n"
    ],
    [
      sym("data"),
      "rt_d_ef_vsz_268m",
      "string",
      "Vector size out of range (valid sizes are 0 to 268435456 elements)\n"
    ],
    [sym("data"), "rt_d_prof_hdr", "string", "PROFILE_TOP:\n"],
    [sym("data"), "rt_d_prof_at", "string", "  at "],
    [sym("data"), "rt_d_prof_calls", "string", " calls="],
    [sym("data"), "rt_d_prof_cyc", "string", " cycles="],
    [sym("data"), "rt_d_profj_hdr", "string", "{\"profile\":["],
    [sym("data"), "rt_d_profj_fn", "string", "{\"fn\":\""],
    [sym("data"), "rt_d_profj_calls", "string", "\",\"calls\":"],
    [sym("data"), "rt_d_profj_cyc", "string", ",\"cycles\":"],
    [sym("data"), "rt_d_profj_rbrace", "string", "}"],
    [sym("data"), "rt_d_profj_comma", "string", ","],
    [sym("data"), "rt_d_profj_end", "string", "]}\n"],
    [sym("data"), "rt_d_profj_esc_q", "string", "\\\""],
    [sym("data"), "rt_d_profj_esc_bs", "string", "\\\\"],
    [sym("data"), "rt_d_profj_ufffd", "string", "\\ufffd"],
    [sym("data"), "rt_d_env_profjson", "string", "ALIEN_PROFILE_JSON="],
    [sym("data"), "rt_d_env_gcstats", "string", "ALIEN_GC_STATS="],
    [sym("data"), "rt_d_env_noavx2", "string", "ALIEN_NO_AVX2="]
  ];
}

/** Core I/O and error-trap routines rt_write_all through rt_fatal_str (part 1 of 4 of xa-air-rt-core-io-err-routines). */
// local
function xaAirRtCoreIoErrPart1(): unknown {
  return [
    [
      sym("routine"),
      "rt_write_all",
      [[sym("fd"), sym("i64")], [sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("off"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("off"), sym("n")],
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sys"),
                  sym("write"),
                  sym("fd"),
                  [sym("+"), sym("buf"), sym("off")],
                  [sym("-"), sym("n"), sym("off")]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("rc"), -4n],
              [sym("continue")],
              [
                sym("if"),
                [sym("<="), sym("rc"), 0n],
                [sym("break")],
                [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_write_cstr",
      [[sym("fd"), sym("i64")], [sym("s"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2n]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8n]],
          [sym("buf"), sym("i64"), [sym("+"), sym("obj"), 16n]]
        ],
        [sym("call-void"), "rt_write_all", sym("fd"), sym("buf"), sym("slen")]
      ]
    ],
    [
      sym("routine"),
      "rt_write_raw_cstr",
      [[sym("fd"), sym("i64")], [sym("p"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("n"), sym("i64"), 0n]],
        [
          sym("while"),
          [
            sym("!="),
            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], sym("n")]],
            0n
          ],
          [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
        ],
        [sym("call-void"), "rt_write_all", sym("fd"), sym("p"), sym("n")]
      ]
    ],
    [
      sym("routine"),
      "rt_bt_scan_tbl",
      [
        [sym("ret_addr"), sym("i64")],
        [sym("tbl"), sym("i64")],
        [sym("end_addr"), sym("i64")],
        [sym("best"), sym("ptr")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("or"), [sym("=="), sym("tbl"), 0n], [sym("u>="), sym("ret_addr"), sym("end_addr")]],
        [sym("ret")]
      ],
      [
        sym("let"),
        [
          [sym("best_start"), sym("i64"), [sym("load"), sym("i64"), sym("best"), 0n]],
          [sym("best_name"), sym("i64"), [sym("load"), sym("i64"), sym("best"), 8n]],
          [sym("cur"), sym("i64"), sym("tbl")]
        ],
        [
          sym("while"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n], 0n],
          [
            sym("let"),
            [
              [sym("name"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
              [sym("clo"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]]
            ],
            [
              sym("if"),
              [sym("!="), sym("clo"), 0n],
              [
                sym("let"),
                [[sym("fn_start"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("clo")], 8n]]],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("u<"), sym("fn_start"), sym("ret_addr")],
                    [sym("u>"), sym("fn_start"), sym("best_start")]
                  ],
                  [
                    sym("progn"),
                    [sym("set!"), sym("best_start"), sym("fn_start")],
                    [sym("set!"), sym("best_name"), sym("name")]
                  ]
                ]
              ],
              [
                sym("let"),
                [[sym("bar_va"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n]]],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("bar_va"), 0n],
                    [sym("u<"), sym("bar_va"), sym("ret_addr")],
                    [sym("u>"), sym("bar_va"), sym("best_start")]
                  ],
                  [sym("progn"), [sym("set!"), sym("best_start"), sym("bar_va")], [sym("set!"), sym("best_name"), 0n]]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("cur"), [sym("+"), sym("cur"), 24n]]
        ],
        [sym("store"), sym("i64"), sym("best"), 0n, sym("best_start")],
        [sym("store"), sym("i64"), sym("best"), 8n, sym("best_name")]
      ]
    ],
    [
      sym("routine"),
      "rt_bt_scan_tbl2",
      [
        [sym("ret_addr"), sym("i64")],
        [sym("tbl"), sym("i64")],
        [sym("end_addr"), sym("i64")],
        [sym("best"), sym("ptr")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("or"), [sym("=="), sym("tbl"), 0n], [sym("u>="), sym("ret_addr"), sym("end_addr")]],
        [sym("ret")]
      ],
      [
        sym("let"),
        [
          [sym("best_start"), sym("i64"), [sym("load"), sym("i64"), sym("best"), 0n]],
          [sym("best_name"), sym("i64"), [sym("load"), sym("i64"), sym("best"), 8n]],
          [sym("cur"), sym("i64"), sym("tbl")]
        ],
        [
          sym("while"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n], 0n],
          [
            sym("let"),
            [
              [sym("name"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
              [sym("fn_start"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("fn_start"), 0n],
                [sym("u<"), sym("fn_start"), sym("ret_addr")],
                [sym("u>"), sym("fn_start"), sym("best_start")]
              ],
              [
                sym("progn"),
                [sym("set!"), sym("best_start"), sym("fn_start")],
                [sym("set!"), sym("best_name"), [sym("if"), [sym("=="), sym("name"), 1n], 0n, sym("name")]]
              ]
            ]
          ],
          [sym("set!"), sym("cur"), [sym("+"), sym("cur"), 16n]]
        ],
        [sym("store"), sym("i64"), sym("best"), 0n, sym("best_start")],
        [sym("store"), sym("i64"), sym("best"), 8n, sym("best_name")]
      ]
    ],
    [
      sym("routine"),
      "rt_bt_scan_any",
      [
        [sym("ret_addr"), sym("i64")],
        [sym("tbl"), sym("i64")],
        [sym("end_addr"), sym("i64")],
        [sym("best"), sym("ptr")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("or"), [sym("=="), sym("tbl"), 0n], [sym("u>="), sym("ret_addr"), sym("end_addr")]],
        [sym("ret")]
      ],
      [
        sym("let"),
        [[sym("cur"), sym("i64"), sym("tbl")]],
        [
          sym("while"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n], 0n],
          [sym("set!"), sym("cur"), [sym("+"), sym("cur"), 24n]]
        ],
        [
          sym("let"),
          [[sym("magic"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]]],
          [
            sym("if"),
            [sym("=="), sym("magic"), 1112817987n],
            [
              sym("tailcall"),
              "rt_bt_scan_tbl2",
              sym("ret_addr"),
              [sym("+"), sym("cur"), 24n],
              sym("end_addr"),
              sym("best")
            ],
            [
              sym("if"),
              [sym("=="), sym("magic"), 1112817986n],
              [
                sym("tailcall"),
                "rt_bt_scan_tbl",
                sym("ret_addr"),
                [sym("+"), sym("cur"), 24n],
                sym("end_addr"),
                sym("best")
              ],
              [sym("tailcall"), "rt_bt_scan_tbl", sym("ret_addr"), sym("tbl"), sym("end_addr"), sym("best")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_print_backtrace",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("fp"), sym("i64"), [sym("fp-get")]],
          [sym("depth"), sym("i64"), 0n],
          [sym("printed"), sym("i64"), 0n],
          [sym("steps"), sym("i64"), 0n],
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [sym("aot_exp"), sym("i64"), [sym("sym-addr"), "xa_exports_table"]],
          [sym("aot_end"), sym("i64"), [sym("sym-addr"), "xa_init_program"]],
          [sym("best"), sym("ptr"), [sym("alloca"), 16n]]
        ],
        [
          sym("while"),
          [
            sym("and"),
            [sym("u>="), sym("fp"), 4096n],
            [sym("=="), [sym("and"), sym("fp"), 7n], 0n],
            [sym("<"), sym("depth"), 24n],
            [sym("<"), sym("steps"), 4096n]
          ],
          [
            sym("let"),
            [[sym("ret_addr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 8n]]],
            [sym("store"), sym("i64"), sym("best"), 0n, 0n],
            [sym("store"), sym("i64"), sym("best"), 8n, 0n],
            [sym("call-void"), "rt_bt_scan_any", sym("ret_addr"), sym("aot_exp"), sym("aot_end"), sym("best")],
            [
              sym("if"),
              [sym("!="), sym("tc"), 0n],
              [
                sym("let"),
                [
                  [
                    sym("jit_exp"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 296n]], 0n]
                  ],
                  [
                    sym("jit_end"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 304n]], 0n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("jit_exp"), 0n],
                  [sym("call-void"), "rt_bt_scan_any", sym("ret_addr"), sym("jit_exp"), sym("jit_end"), sym("best")]
                ]
              ]
            ],
            [
              sym("let"),
              [[sym("name"), sym("i64"), [sym("load"), sym("i64"), sym("best"), 8n]]],
              [
                sym("if"),
                [sym("!="), sym("name"), 0n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym("=="), sym("printed"), 0n],
                    [
                      sym("progn"),
                      [sym("set!"), sym("printed"), 1n],
                      [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_bt_hdr"]]
                    ]
                  ],
                  [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_bt_at"]],
                  [sym("call-void"), "rt_write_raw_cstr", 2n, sym("name")],
                  [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_nl"]],
                  [sym("set!"), sym("depth"), [sym("+"), sym("depth"), 1n]]
                ]
              ]
            ],
            [
              sym("let"),
              [[sym("prev_fp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n]]],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("u<="), sym("prev_fp"), sym("fp")],
                  [sym("u>"), [sym("-"), sym("prev_fp"), sym("fp")], 16777216n],
                  [sym("!="), [sym("and"), sym("prev_fp"), 7n], 0n]
                ],
                [sym("break")]
              ],
              [sym("set!"), sym("fp"), sym("prev_fp")],
              [sym("set!"), sym("steps"), [sym("+"), sym("steps"), 1n]]
            ]
          ]
        ],
        [sym("ret"), sym("printed")]
      ]
    ],
    [
      sym("routine"),
      "rt_fatal_nl",
      [[sym("msg"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("msg")], 2n]],
          [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8n]]
        ],
        [
          sym("if"),
          [sym(">"), sym("n"), 0n],
          [
            sym("if"),
            [
              sym("=="),
              [
                sym("zext"),
                sym("i64"),
                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("obj")], [sym("+"), 15n, sym("n")]]
              ],
              10n
            ],
            [sym("ret")]
          ]
        ],
        [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_nl"]]
      ]
    ]
  ];
}

/** Core I/O and error-trap routines rt_restore_heap_regs and rt_fatal_str (part 1b of xa-air-rt-core-io-err-routines). */
// local
function xaAirRtCoreIoErrPart1b(): unknown {
  return [
    [
      sym("routine"),
      "rt_restore_heap_regs",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("aarch64"), [sym("ret")]],
        [
          sym("portable"),
          [
            sym("let*"),
            [
              [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
              [
                sym("sb_fp"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("tc"), 0n],
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320n]], 0n], 0n]
                  ],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 344n]], 0n],
                  0n
                ]
              ],
              [
                sym("ct"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("!="), sym("tc"), 0n],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 208n]], 0n],
                  0n
                ]
              ],
              [
                sym("ct_fp"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("and"), [sym("u>="), sym("ct"), 4096n], [sym("=="), [sym("and"), sym("ct"), 7n], 0n]],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ct")], 8n],
                  0n
                ]
              ],
              [sym("cur_fp"), sym("i64"), [sym("fp-get")]],
              [sym("child_fp"), sym("i64"), 0n],
              [sym("stop0"), sym("i64"), [sym("if"), [sym("u>"), sym("sb_fp"), sym("cur_fp")], sym("sb_fp"), 0n]],
              [
                sym("stop_fp"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("u>"), sym("ct_fp"), sym("cur_fp")],
                    [sym("or"), [sym("=="), sym("stop0"), 0n], [sym("u<"), sym("ct_fp"), sym("stop0")]]
                  ],
                  sym("ct_fp"),
                  sym("stop0")
                ]
              ],
              [sym("steps"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [
                sym("and"),
                [sym("u>="), sym("cur_fp"), 4096n],
                [sym("=="), [sym("and"), sym("cur_fp"), 7n], 0n],
                [sym("<"), sym("steps"), 65536n],
                [sym("or"), [sym("=="), sym("stop_fp"), 0n], [sym("u<"), sym("cur_fp"), sym("stop_fp")]]
              ],
              [
                sym("let"),
                [
                  [
                    sym("hdr"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("cur_fp"), 8n]], 0n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("shr"), sym("hdr"), 8n], 5921370n],
                  [
                    sym("let*"),
                    [
                      [sym("q12"), sym("i64"), [sym("and"), [sym("shr"), sym("hdr"), 4n], 15n]],
                      [sym("q13"), sym("i64"), [sym("and"), sym("hdr"), 15n]],
                      [
                        sym("q12_ok"),
                        sym("b1"),
                        [
                          sym("or"),
                          [sym("=="), sym("q12"), 0n],
                          [sym("and"), [sym(">="), sym("q12"), 2n], [sym("<="), sym("q12"), 6n]]
                        ]
                      ],
                      [
                        sym("q13_ok"),
                        sym("b1"),
                        [
                          sym("or"),
                          [sym("=="), sym("q13"), 0n],
                          [sym("and"), [sym(">="), sym("q13"), 2n], [sym("<="), sym("q13"), 6n]]
                        ]
                      ],
                      [sym("max_q"), sym("i64"), [sym("if"), [sym(">"), sym("q12"), sym("q13")], sym("q12"), sym("q13")]]
                    ],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        sym("q12_ok"),
                        sym("q13_ok"),
                        [sym("or"), [sym("!="), sym("q12"), 0n], [sym("!="), sym("q13"), 0n]],
                        [sym("or"), [sym("=="), sym("q12"), 0n], [sym("!="), sym("q12"), sym("q13")]],
                        [sym("!="), sym("child_fp"), 0n],
                        [
                          sym("u>="),
                          [sym("-"), sym("cur_fp"), sym("child_fp")],
                          [sym("+"), [sym("shl"), sym("max_q"), 3n], 8n]
                        ]
                      ],
                      [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("cur_fp"), 8n]], 0n, 0n],
                        [
                          sym("if"),
                          [sym("!="), sym("q12"), 0n],
                          [
                            sym("hp-set"),
                            [
                              sym("load"),
                              sym("i64"),
                              [sym("i64->ptr"), [sym("-"), sym("cur_fp"), [sym("shl"), sym("q12"), 3n]]],
                              0n
                            ]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("!="), sym("q13"), 0n],
                          [
                            sym("hl-set"),
                            [
                              sym("load"),
                              sym("i64"),
                              [sym("i64->ptr"), [sym("-"), sym("cur_fp"), [sym("shl"), sym("q13"), 3n]]],
                              0n
                            ]
                          ]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("let"),
                [[sym("prev_fp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_fp")], 0n]]],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("u<="), sym("prev_fp"), sym("cur_fp")],
                    [sym("u>"), [sym("-"), sym("prev_fp"), sym("cur_fp")], 16777216n],
                    [sym("!="), [sym("and"), sym("prev_fp"), 7n], 0n]
                  ],
                  [sym("break")]
                ],
                [sym("set!"), sym("child_fp"), sym("cur_fp")],
                [sym("set!"), sym("cur_fp"), sym("prev_fp")],
                [sym("set!"), sym("steps"), [sym("+"), sym("steps"), 1n]]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_fatal_str",
      [[sym("msg"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("call-void"), "rt_restore_heap_regs"],
      [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_err_pfx"]],
      [sym("call-void"), "rt_write_cstr", 2n, sym("msg")],
      [sym("call-void"), "rt_fatal_nl", sym("msg")],
      [sym("call-void"), "rt_print_backtrace"],
      [sym("sys-void"), sym("exit_group"), 1n],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_fatal_str_plain",
      [[sym("msg"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("call-void"), "rt_restore_heap_regs"],
      [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_err_pfx"]],
      [sym("call-void"), "rt_write_cstr", 2n, sym("msg")],
      [sym("call-void"), "rt_fatal_nl", sym("msg")],
      [sym("call-void"), "rt_print_backtrace"],
      [sym("sys-void"), sym("exit_group"), 1n],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_freeze_noop",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_cli_noop_id",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), sym("x")]
    ],
    [
      sym("routine"),
      "rt_apply_list_zero",
      [[sym("clo"), sym("val")], [sym("args"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("!="), [sym("val->i64"), sym("args")], 7n],
        [sym("progn"), [sym("call-void"), "rt_err_arity"], [sym("ret"), [null]]]
      ],
      [sym("tailcall"), "rt_call_clo", sym("clo"), 0n, 0n]
    ],
    [
      sym("routine"),
      "rt_intern_t_only",
      [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sym_t_obj"]]]]],
        [sym("store"), sym("i64"), sym("p"), 0n, 8216n],
        [sym("store"), sym("val"), sym("p"), 8n, [sym("data"), "rt_d_t"]],
        [sym("store"), sym("i64"), sym("p"), 16n, 0n],
        [sym("store"), sym("i64"), sym("p"), 24n, 0n],
        [sym("ret"), [sym("i64->val"), [sym("or"), [sym("ptr->i64"), sym("p")], 3n]]]
      ]
    ]
  ];
}

/** Core I/O and error-trap routines rt_type_name through rt_err_i64raw_ovf (part 2 of 4 of xa-air-rt-core-io-err-routines). */
// local
function xaAirRtCoreIoErrPart2(): unknown {
  return [
    [
      sym("routine"),
      "rt_type_name",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("word"), sym("i64"), [sym("val->i64"), sym("v")]],
          [sym("tag"), sym("i64"), [sym("and"), sym("word"), 7n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("tag"), 0n], [sym("=="), sym("tag"), 6n]],
          [sym("ret"), [sym("data"), "rt_d_type_int"]]
        ],
        [sym("if"), [sym("=="), sym("tag"), 1n], [sym("ret"), [sym("data"), "rt_d_type_pair"]]],
        [sym("if"), [sym("=="), sym("tag"), 2n], [sym("ret"), [sym("data"), "rt_d_type_str"]]],
        [sym("if"), [sym("=="), sym("tag"), 3n], [sym("ret"), [sym("data"), "rt_d_type_sym"]]],
        [sym("if"), [sym("=="), sym("tag"), 4n], [sym("ret"), [sym("data"), "rt_d_type_fn"]]],
        [
          sym("if"),
          [sym("=="), sym("tag"), 5n],
          [
            sym("if"),
            [sym("u<"), sym("word"), 4096n],
            [sym("ret"), [sym("data"), "rt_d_type_obj"]],
            [
              sym("let"),
              [
                [
                  sym("kind"),
                  sym("i64"),
                  [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("word"), 5n]], 0n], 248n]
                ]
              ],
              [sym("if"), [sym("=="), sym("kind"), 104n], [sym("ret"), [sym("data"), "rt_d_type_vec"]]],
              [sym("if"), [sym("=="), sym("kind"), 88n], [sym("ret"), [sym("data"), "rt_d_type_f32v"]]],
              [sym("if"), [sym("=="), sym("kind"), 136n], [sym("ret"), [sym("data"), "rt_d_type_i64v"]]],
              [sym("if"), [sym("=="), sym("kind"), 168n], [sym("ret"), [sym("data"), "rt_d_type_map"]]],
              [sym("if"), [sym("=="), sym("kind"), 184n], [sym("ret"), [sym("data"), "rt_d_type_i32v"]]],
              [sym("if"), [sym("=="), sym("kind"), 200n], [sym("ret"), [sym("data"), "rt_d_type_slice"]]],
              [sym("if"), [sym("=="), sym("kind"), 208n], [sym("ret"), [sym("data"), "rt_d_type_strbuf"]]],
              [sym("if"), [sym("=="), sym("kind"), 64n], [sym("ret"), [sym("data"), "rt_d_type_eb"]]],
              [sym("if"), [sym("=="), sym("kind"), 96n], [sym("ret"), [sym("data"), "rt_d_type_mb"]]],
              [sym("if"), [sym("=="), sym("kind"), 216n], [sym("ret"), [sym("data"), "rt_d_type_f64"]]],
              [sym("if"), [sym("=="), sym("kind"), 248n], [sym("ret"), [sym("data"), "rt_d_type_u8v"]]],
              [sym("if"), [sym("=="), sym("kind"), 56n], [sym("ret"), [sym("data"), "rt_d_type_f64v"]]],
              [sym("if"), [sym("=="), sym("kind"), 72n], [sym("ret"), [sym("data"), "rt_d_type_pid"]]],
              [
                sym("if"),
                [sym("or"), [sym("=="), sym("kind"), 120n], [sym("=="), sym("kind"), 152n]],
                [sym("ret"), [sym("data"), "rt_d_type_struct"]]
              ],
              [sym("ret"), [sym("data"), "rt_d_type_obj"]]
            ]
          ]
        ],
        [sym("ret"), [sym("data"), "rt_d_type_nil"]]
      ]
    ],
    [
      sym("routine"),
      "rt_err_pair",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_pair"]]
    ],
    [
      sym("routine"),
      "rt_err_pair_val",
      null,
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("call-void"), "rt_err_pair"],
      [sym("ret"), [null]]
    ],
    [
      sym("routine"),
      "rt_err_not_num",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_not_num"]]
    ],
    [
      sym("routine"),
      "rt_err_not_str",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_not_str"]]
    ],
    [
      sym("routine"),
      "rt_err_not_vec",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_not_vec"]]
    ],
    [
      sym("routine"),
      "rt_div_zero",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_div_zero"]]
    ],
    [
      sym("routine"),
      "rt_prim_oob",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_oob"]]
    ],
    [
      sym("routine"),
      "rt_prim_oob_val",
      null,
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("call-void"), "rt_prim_oob"],
      [sym("ret"), [null]]
    ],
    [
      sym("routine"),
      "rt_err_str_big",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_str_big"]]
    ],
    [
      sym("routine"),
      "rt_err_str_big_val",
      null,
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("call-void"), "rt_err_str_big"],
      [sym("ret"), [null]]
    ],
    [
      sym("routine"),
      "rt_err_arity",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_arity"]]
    ],
    [
      sym("routine"),
      "rt_err_notfn",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_notfn"]]
    ],
    [
      sym("routine"),
      "rt_gc_oom",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_gc_oom"]]
    ],
    [
      sym("routine"),
      "rt_sb_stack_err",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_stk_ovf"]]
    ],
    [
      sym("routine"),
      "rt_err_user",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_user"]]
    ],
    [
      sym("routine"),
      "rt_err_type",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_type"]]
    ],
    [
      sym("routine"),
      "rt_err_type_val",
      null,
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("call-void"), "rt_err_type"],
      [sym("ret"), [null]]
    ],
    [
      sym("routine"),
      "rt_err_not_str_val",
      null,
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("call-void"), "rt_err_not_str"],
      [sym("ret"), [null]]
    ],
    [
      sym("routine"),
      "rt_err_not_num_val",
      null,
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("call-void"), "rt_err_not_num"],
      [sym("ret"), [null]]
    ],
    [
      sym("routine"),
      "rt_err_i64raw_ovf",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_i64raw_ovf"]]
    ]
  ];
}

/** Core I/O and error-trap routines rt_err_i64_msg through rt_clo_name (part 3 of 4 of xa-air-rt-core-io-err-routines). */
// local
function xaAirRtCoreIoErrPart3(): unknown {
  return [
    [
      sym("routine"),
      "rt_err_i64_msg",
      [[sym("w"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]],
        [sym("if"), [sym("=="), sym("tg"), 6n], [sym("ret"), [sym("data"), "rt_d_msg_i64ovf"]]],
        [sym("if"), [sym("=="), sym("tg"), 0n], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_int"]]],
        [sym("if"), [sym("=="), sym("tg"), 1n], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_pair"]]],
        [sym("if"), [sym("=="), sym("tg"), 2n], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_str"]]],
        [sym("if"), [sym("=="), sym("tg"), 3n], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_sym"]]],
        [sym("if"), [sym("=="), sym("tg"), 4n], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_fn"]]],
        [
          sym("if"),
          [sym("=="), sym("tg"), 5n],
          [
            sym("if"),
            [sym("u<"), sym("w"), 4096n],
            [sym("ret"), [sym("data"), "rt_d_msg_i64ty_obj"]],
            [
              sym("let"),
              [
                [
                  sym("sub"),
                  sym("i64"),
                  [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n]
                ]
              ],
              [sym("if"), [sym("=="), sym("sub"), 104n], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_vec"]]],
              [sym("if"), [sym("=="), sym("sub"), 88n], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_f32v"]]],
              [sym("if"), [sym("=="), sym("sub"), 136n], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_i64v"]]],
              [sym("if"), [sym("=="), sym("sub"), 168n], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_map"]]],
              [sym("if"), [sym("=="), sym("sub"), 184n], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_i32v"]]],
              [sym("if"), [sym("=="), sym("sub"), 200n], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_slice"]]],
              [sym("if"), [sym("=="), sym("sub"), 96n], [sym("ret"), [sym("data"), "rt_d_type_mb"]]],
              [sym("if"), [sym("=="), sym("sub"), 216n], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_f64"]]],
              [sym("if"), [sym("=="), sym("sub"), 248n], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_u8v"]]],
              [sym("if"), [sym("=="), sym("sub"), 56n], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_f64v"]]],
              [sym("if"), [sym("=="), sym("sub"), 72n], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_pid"]]],
              [
                sym("if"),
                [sym("or"), [sym("=="), sym("sub"), 120n], [sym("=="), sym("sub"), 152n]],
                [sym("ret"), [sym("data"), "rt_d_msg_i64ty_struct"]]
              ],
              [sym("ret"), [sym("data"), "rt_d_msg_i64ty_obj"]]
            ]
          ]
        ],
        [sym("ret"), [sym("data"), "rt_d_msg_i64ty_nil"]]
      ]
    ],
    [
      sym("routine"),
      "rt_err_i64_val",
      [[sym("w"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("tailcall"), "rt_fatal_str", [sym("call"), "rt_err_i64_msg", sym("w")]]
    ],
    [
      sym("routine"),
      "rt_sb_cap_err",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_sb_cap"]]
    ],
    [
      sym("routine"),
      "rt_sandbox_fuel_err",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_fuel"]]
    ],
    [
      sym("routine"),
      "rt_sb_charge",
      [[sym("cost"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
        [
          sym("if"),
          [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320n]], 0n], 2n],
          [
            sym("let"),
            [
              [
                sym("cur"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 328n]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("<"), sym("cur"), sym("cost")],
              [
                sym("progn"),
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 328n]], 0n, -1n],
                [sym("call-void"), "rt_sandbox_fuel_err"],
                [sym("ret")]
              ]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("tc"), 328n]],
              0n,
              [sym("-"), sym("cur"), sym("cost")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_err_catch_depth",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_catch_depth"]]
    ],
    [
      sym("routine"),
      "rt_rem_slot",
      [[sym("slot_addr"), sym("i64")], [sym("vw"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_arena_unwind_to",
      [[sym("fp"), sym("i64")], [sym("cb"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_val_to_i64",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0n]]
        ],
        [sym("ret"), [sym("sar"), sym("w"), 3n]]
      ]
    ],
    [
      sym("routine"),
      "rt_val_to_raw_i64",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_val_to_i64", sym("x")]
    ],
    [
      sym("routine"),
      "rt_i64_to_val",
      [[sym("x"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("s"), sym("i64"), [sym("shl"), sym("x"), 3n]]],
        [
          sym("if"),
          [sym("!="), [sym("sar"), sym("s"), 3n], sym("x")],
          [sym("progn"), [sym("call-void"), "rt_err_i64raw_ovf"], [sym("ret"), [null]]]
        ],
        [sym("ret"), [sym("i64->val"), sym("s")]]
      ]
    ],
    [
      sym("routine"),
      "rt_err_expects",
      [[sym("pfx"), sym("val")], [sym("w"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noreturn")],
      [sym("call-void"), "rt_restore_heap_regs"],
      [
        sym("let"),
        [[sym("pw"), sym("i64"), [sym("val->i64"), sym("pfx")]]],
        [
          sym("if"),
          [sym("or"), [sym("!="), [sym("and"), sym("pw"), 7n], 2n], [sym("u<"), sym("pw"), 4096n]],
          [sym("tailcall"), "rt_err_type"]
        ],
        [
          sym("let*"),
          [
            [
              sym("hdr"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("pw"), 2n]], 0n]
            ],
            [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]],
            [
              sym("slen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pw"), 6n]], 0n]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), [sym("and"), sym("hdr"), 255n], 16n],
              [sym("!="), [sym("and"), sym("totb"), 7n], 0n],
              [sym("u>"), sym("slen"), 256n],
              [sym("u<"), sym("totb"), [sym("+"), sym("slen"), 16n]]
            ],
            [sym("tailcall"), "rt_err_type"]
          ],
          [
            sym("let*"),
            [
              [sym("ty"), sym("val"), [sym("call"), "rt_type_name", [sym("i64->val"), sym("w")]]],
              [sym("m1"), sym("val"), [sym("call"), "rt_str_append2", sym("pfx"), sym("ty")]],
              [sym("m2"), sym("val"), [sym("call"), "rt_str_append2", sym("m1"), [sym("data"), "rt_d_nl"]]]
            ],
            [sym("tailcall"), "rt_fatal_str", sym("m2")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_clo_name_in_table",
      [[sym("w"), sym("i64")], [sym("tbl"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("cur"), sym("i64"), sym("tbl")]],
        [sym("if"), [sym("=="), sym("cur"), 0n], [sym("ret"), 0n]],
        [
          sym("while"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n], 0n],
          [
            sym("if"),
            [sym("=="), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n], 4n], sym("w")],
            [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]]
          ],
          [sym("set!"), sym("cur"), [sym("+"), sym("cur"), 24n]]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_clo_name",
      [[sym("clo"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("clo")]],
          [
            sym("name"),
            sym("i64"),
            [sym("call"), "rt_clo_name_in_table", sym("w"), [sym("sym-addr"), "xa_exports_table"]]
          ],
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]
        ],
        [
          sym("if"),
          [sym("and"), [sym("=="), sym("name"), 0n], [sym("!="), sym("tc"), 0n]],
          [
            sym("progn"),
            [
              sym("set!"),
              sym("name"),
              [
                sym("call"),
                "rt_clo_name_in_table",
                sym("w"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 296n]], 0n]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("node"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n]
                ]
              ],
              [
                sym("while"),
                [sym("and"), [sym("=="), sym("name"), 0n], [sym("!="), sym("node"), 0n]],
                [
                  sym("set!"),
                  sym("name"),
                  [
                    sym("call"),
                    "rt_clo_name_in_table",
                    sym("w"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554376n]], 0n]
                  ]
                ],
                [
                  sym("set!"),
                  sym("node"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554424n]], 0n]
                ]
              ]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("nm"), sym("val"), [sym("data"), "rt_d_type_fn"]]],
          [
            sym("if"),
            [sym("!="), sym("name"), 0n],
            [
              sym("let"),
              [[sym("n"), sym("i64"), 0n]],
              [
                sym("while"),
                [
                  sym("!="),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("name")], sym("n")]],
                  0n
                ],
                [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
              ],
              [
                sym("if"),
                [sym(">"), sym("n"), 0n],
                [
                  sym("progn"),
                  [sym("set!"), sym("nm"), [sym("call"), "rt_str_alloc", sym("n")]],
                  [
                    sym("memcpy"),
                    [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("nm")], 2n], 16n]],
                    [sym("i64->ptr"), sym("name")],
                    sym("n")
                  ]
                ]
              ]
            ]
          ],
          [sym("ret"), sym("nm")]
        ]
      ]
    ]
  ];
}

/** Core I/O and error-trap routines rt_core_fmt_u64 through rt_err_len_type (part 4 of 4 of xa-air-rt-core-io-err-routines). */
// local
function xaAirRtCoreIoErrPart4(): unknown {
  return [
    [
      sym("routine"),
      "rt_core_fmt_u64",
      [[sym("u"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("buf_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 24n]]],
          [sym("i"), sym("i64"), 24n],
          [sym("v"), sym("i64"), sym("u")]
        ],
        [
          sym("if"),
          [sym("=="), sym("v"), 0n],
          [
            sym("progn"),
            [sym("set!"), sym("i"), 23n],
            [sym("store"), sym("i8"), [sym("i64->ptr"), sym("buf_i")], 23n, [sym("trunc"), sym("i8"), 48n]]
          ],
          [
            sym("while"),
            [sym("!="), sym("v"), 0n],
            [
              sym("let"),
              [
                [sym("q"), sym("i64"), [sym("udiv"), sym("v"), 10n]],
                [sym("r"), sym("i64"), [sym("urem"), sym("v"), 10n]]
              ],
              [sym("set!"), sym("i"), [sym("-"), sym("i"), 1n]],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), sym("buf_i")],
                sym("i"),
                [sym("trunc"), sym("i8"), [sym("+"), 48n, sym("r")]]
              ],
              [sym("set!"), sym("v"), sym("q")]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("n"), sym("i64"), [sym("-"), 24n, sym("i")]],
            [sym("s"), sym("val"), [sym("call"), "rt_str_alloc", sym("n")]]
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("s")], 2n], 16n]],
            [sym("i64->ptr"), [sym("+"), sym("buf_i"), sym("i")]],
            sym("n")
          ],
          [sym("ret"), sym("s")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_err_arity_clo",
      [[sym("clo"), sym("val")], [sym("got"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noreturn")],
      [sym("call-void"), "rt_restore_heap_regs"],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("clo")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("w"), 7n], 4n],
            [sym("u<"), sym("w"), 4096n],
            [sym("u>"), sym("got"), 1030n]
          ],
          [sym("tailcall"), "rt_err_arity"]
        ],
        [
          sym("let*"),
          [
            [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 4n]], 0n]],
            [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]],
            [sym("ar"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("w"), 12n]], 0n]],
            [
              sym("nenv"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("w"), 20n]], 0n]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), [sym("and"), sym("hdr"), 255n], 32n],
              [sym("!="), [sym("and"), sym("totb"), 7n], 0n],
              [sym("u>"), sym("ar"), 1030n],
              [
                sym("not"),
                [
                  sym("or"),
                  [sym("and"), [sym("=="), sym("totb"), 32n], [sym("=="), sym("nenv"), 0n]],
                  [
                    sym("and"),
                    [sym(">="), sym("totb"), 40n],
                    [sym("u<="), sym("nenv"), 67108864n],
                    [sym("=="), sym("totb"), [sym("+"), 40n, [sym("shl"), sym("nenv"), 3n]]]
                  ]
                ]
              ]
            ],
            [sym("tailcall"), "rt_err_arity"]
          ],
          [
            sym("let"),
            [[sym("nm"), sym("val"), [sym("call"), "rt_clo_name", sym("clo")]]],
            [
              sym("let*"),
              [
                [sym("m1"), sym("val"), [sym("call"), "rt_str_append2", [sym("data"), "rt_d_ar_pfx"], sym("nm")]],
                [
                  sym("m2"),
                  sym("val"),
                  [sym("call"), "rt_str_append2", sym("m1"), [sym("data"), "rt_d_ar_expects"]]
                ],
                [
                  sym("m3"),
                  sym("val"),
                  [sym("call"), "rt_str_append2", sym("m2"), [sym("call"), "rt_core_fmt_u64", sym("ar")]]
                ],
                [sym("m4"), sym("val"), [sym("call"), "rt_str_append2", sym("m3"), [sym("data"), "rt_d_ar_arg"]]],
                [
                  sym("m5"),
                  sym("val"),
                  [
                    sym("if"),
                    [sym("=="), sym("ar"), 1n],
                    sym("m4"),
                    [sym("call"), "rt_str_append2", sym("m4"), [sym("data"), "rt_d_ar_s"]]
                  ]
                ],
                [sym("m6"), sym("val"), [sym("call"), "rt_str_append2", sym("m5"), [sym("data"), "rt_d_ar_got"]]],
                [
                  sym("m7"),
                  sym("val"),
                  [sym("call"), "rt_str_append2", sym("m6"), [sym("call"), "rt_core_fmt_u64", sym("got")]]
                ],
                [sym("m8"), sym("val"), [sym("call"), "rt_str_append2", sym("m7"), [sym("data"), "rt_d_nl"]]]
              ],
              [sym("tailcall"), "rt_fatal_str", sym("m8")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_err_len_type",
      [[sym("x"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noreturn")],
      [sym("tailcall"), "rt_err_expects", [sym("data"), "rt_d_ef_len"], [sym("val->i64"), sym("x")]]
    ]
  ];
}

/** Returns M4a core low-level write helpers, fatal/type/arity/OOB error traps, and stub GC/arena/i64 helpers. */
export function xaAirRtCoreIoErrRoutines(): unknown {
  const __th_1 = xaAirRtCoreIoErrPart4();
  const __th_2 = xaAppendFast(xaAirRtCoreIoErrPart3(), __th_1);
  const __th_3 = xaAppendFast(xaAirRtCoreIoErrPart2(), __th_2);
  const __th_4 = xaAppendFast(xaAirRtCoreIoErrPart1b(), __th_3);
  return xaAppendFast(xaAirRtCoreIoErrPart1(), __th_4);
}

/** Core allocator and copying-GC routines rt_alloc through rt_gc_sweep_syms (part 1 of 2 of xa-air-rt-core-gc-routines). */
// local
function xaAirRtCoreGcPart1(): unknown {
  return [
    [
      sym("routine"),
      "rt_alloc",
      [[sym("nbytes"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("u>"), [sym("-"), sym("nbytes"), 1n], 536870911n],
        [sym("tailcall"), "rt_alloc_slow", sym("nbytes")]
      ],
      [
        sym("let*"),
        [
          [sym("sz"), sym("i64"), [sym("and"), [sym("+"), sym("nbytes"), 7n], -8n]],
          [sym("cur"), sym("i64"), [sym("hp-get")]],
          [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("sz")]]
        ],
        [
          sym("if"),
          [sym("u<="), sym("nxt"), [sym("hl-get")]],
          [sym("progn"), [sym("hp-set"), sym("nxt")], [sym("ret"), sym("cur")]],
          [sym("tailcall"), "rt_alloc_slow", sym("sz")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_alloc_slow",
      [[sym("nbytes"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("u>"), sym("nbytes"), 536870912n],
        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0n]]
      ],
      [
        sym("let*"),
        [
          [
            sym("sz"),
            sym("i64"),
            [sym("if"), [sym("=="), sym("nbytes"), 0n], 8n, [sym("and"), [sym("+"), sym("nbytes"), 7n], -8n]]
          ],
          [sym("p"), sym("i64"), [sym("hp-get")]],
          [sym("np"), sym("i64"), [sym("+"), sym("p"), sym("sz")]]
        ],
        [
          sym("if"),
          [
            sym("not"),
            [sym("and"), [sym("u>="), sym("np"), sym("p")], [sym("u<="), sym("np"), [sym("hl-get")]]]
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_gc_entry"],
            [sym("set!"), sym("p"), [sym("hp-get")]],
            [sym("set!"), sym("np"), [sym("+"), sym("p"), sym("sz")]],
            [
              sym("if"),
              [
                sym("not"),
                [sym("and"), [sym("u>="), sym("np"), sym("p")], [sym("u<="), sym("np"), [sym("hl-get")]]]
              ],
              [
                sym("progn"),
                [sym("call-void"), "rt_gc_grow_for", sym("sz")],
                [sym("set!"), sym("p"), [sym("hp-get")]],
                [sym("set!"), sym("np"), [sym("+"), sym("p"), sym("sz")]],
                [
                  sym("if"),
                  [
                    sym("not"),
                    [sym("and"), [sym("u>="), sym("np"), sym("p")], [sym("u<="), sym("np"), [sym("hl-get")]]]
                  ],
                  [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), 0n]]
                ]
              ]
            ]
          ]
        ],
        [sym("hp-set"), sym("np")],
        [sym("ret"), sym("p")]
      ]
    ],
    [
      sym("routine"),
      "rt_gc_copy",
      [
        [sym("v"), sym("i64")],
        [sym("from_s"), sym("i64")],
        [sym("from_e"), sym("i64")],
        [sym("to_ptr_slot"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tg"), sym("i64"), [sym("and"), sym("v"), 7n]]],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("tg"), 0n], [sym("=="), sym("v"), 7n]],
          [sym("ret"), sym("v")]
        ],
        [
          sym("let"),
          [[sym("obj"), sym("i64"), [sym("and"), sym("v"), -8n]]],
          [
            sym("if"),
            [sym("or"), [sym("u<"), sym("obj"), sym("from_s")], [sym("u>="), sym("obj"), sym("from_e")]],
            [sym("ret"), sym("v")]
          ],
          [
            sym("let*"),
            [
              [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("obj")]],
              [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 0n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("hdr"), 1n], 0n],
              [sym("ret"), [sym("or"), [sym("-"), sym("hdr"), 1n], sym("tg")]]
            ],
            [
              sym("let*"),
              [
                [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]],
                [sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("to_ptr_slot")]],
                [sym("dst"), sym("i64"), [sym("load"), sym("i64"), sym("tp"), 0n]],
                [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dst")]]
              ],
              [sym("store"), sym("i64"), sym("tp"), 0n, [sym("+"), sym("dst"), sym("totb")]],
              [
                sym("if"),
                [sym("=="), sym("totb"), 24n],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), sym("dp"), 0n, sym("hdr")],
                  [sym("store"), sym("i64"), sym("dp"), 8n, [sym("load"), sym("i64"), sym("op"), 8n]],
                  [sym("store"), sym("i64"), sym("dp"), 16n, [sym("load"), sym("i64"), sym("op"), 16n]]
                ],
                [sym("memcpy"), sym("dp"), sym("op"), sym("totb")]
              ],
              [sym("store"), sym("i64"), sym("op"), 0n, [sym("or"), sym("dst"), 1n]],
              [sym("ret"), [sym("or"), sym("dst"), sym("tg")]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_gc_scan_range",
      [
        [sym("start_i"), sym("i64")],
        [sym("end_i"), sym("i64")],
        [sym("from_s"), sym("i64")],
        [sym("from_e"), sym("i64")],
        [sym("to_ptr_slot"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("cur"), sym("i64"), sym("start_i")]],
        [
          sym("while"),
          [sym("u<"), sym("cur"), sym("end_i")],
          [
            sym("let"),
            [[sym("old_v"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]]],
            [
              sym("if"),
              [sym("and"), [sym("!="), [sym("and"), sym("old_v"), 7n], 0n], [sym("!="), sym("old_v"), 7n]],
              [
                sym("let"),
                [
                  [
                    sym("new_v"),
                    sym("i64"),
                    [sym("call"), "rt_gc_copy", sym("old_v"), sym("from_s"), sym("from_e"), sym("to_ptr_slot")]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("new_v"), sym("old_v")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n, sym("new_v")]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("cur"), [sym("+"), sym("cur"), 8n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_gc_scan_obj",
      [
        [sym("p"), sym("i64")],
        [sym("from_s"), sym("i64")],
        [sym("from_e"), sym("i64")],
        [sym("to_ptr_slot"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
          [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 0n]],
          [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]],
          [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("sub"), 8n],
          [
            sym("let"),
            [
              [sym("a"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 8n]],
              [sym("b"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 16n]]
            ],
            [
              sym("if"),
              [sym("and"), [sym("!="), [sym("and"), sym("a"), 7n], 0n], [sym("!="), sym("a"), 7n]],
              [
                sym("let"),
                [
                  [
                    sym("na"),
                    sym("i64"),
                    [sym("call"), "rt_gc_copy", sym("a"), sym("from_s"), sym("from_e"), sym("to_ptr_slot")]
                  ]
                ],
                [sym("if"), [sym("!="), sym("na"), sym("a")], [sym("store"), sym("i64"), sym("pp"), 8n, sym("na")]]
              ]
            ],
            [
              sym("if"),
              [sym("and"), [sym("!="), [sym("and"), sym("b"), 7n], 0n], [sym("!="), sym("b"), 7n]],
              [
                sym("let"),
                [
                  [
                    sym("nb"),
                    sym("i64"),
                    [sym("call"), "rt_gc_copy", sym("b"), sym("from_s"), sym("from_e"), sym("to_ptr_slot")]
                  ]
                ],
                [sym("if"), [sym("!="), sym("nb"), sym("b")], [sym("store"), sym("i64"), sym("pp"), 16n, sym("nb")]]
              ]
            ],
            [sym("ret"), [sym("+"), sym("p"), 24n]]
          ]
        ],
        [
          sym("let"),
          [[sym("next"), sym("i64"), [sym("+"), sym("p"), sym("totb")]]],
          [sym("if"), [sym("=="), sym("sub"), 16n], [sym("ret"), sym("next")]],
          [
            sym("if"),
            [sym("=="), sym("sub"), 104n],
            [
              sym("let"),
              [[sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 8n]]],
              [
                sym("call-void"),
                "rt_gc_scan_range",
                [sym("+"), sym("p"), 16n],
                [sym("+"), sym("p"), [sym("+"), 16n, [sym("shl"), sym("n"), 3n]]],
                sym("from_s"),
                sym("from_e"),
                sym("to_ptr_slot")
              ],
              [sym("ret"), sym("next")]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("sub"), 32n],
            [
              sym("progn"),
              [
                sym("call-void"),
                "rt_gc_scan_range",
                [sym("+"), sym("p"), 32n],
                sym("next"),
                sym("from_s"),
                sym("from_e"),
                sym("to_ptr_slot")
              ],
              [sym("ret"), sym("next")]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("shr"), 38306088n, [sym("shr"), sym("sub"), 3n]], 1n], 0n],
            [
              sym("call-void"),
              "rt_gc_scan_range",
              [sym("+"), sym("p"), 8n],
              [sym("+"), sym("p"), 16n],
              sym("from_s"),
              sym("from_e"),
              sym("to_ptr_slot")
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 168n],
              [
                sym("call-void"),
                "rt_gc_scan_range",
                [sym("+"), sym("p"), 16n],
                [sym("+"), sym("p"), 24n],
                sym("from_s"),
                sym("from_e"),
                sym("to_ptr_slot")
              ],
              [
                sym("if"),
                [sym("=="), sym("sub"), 232n],
                [
                  sym("call-void"),
                  "rt_gc_scan_range",
                  [sym("+"), sym("p"), 16n],
                  sym("next"),
                  sym("from_s"),
                  sym("from_e"),
                  sym("to_ptr_slot")
                ]
              ]
            ]
          ],
          [sym("ret"), sym("next")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_gc_sweep_syms",
      [[sym("tc"), sym("i64")], [sym("from_s"), sym("i64")], [sym("from_e"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("prev_addr"), sym("i64"), [sym("+"), sym("tc"), 104n]],
          [sym("cur"), sym("i64"), [sym("tc-load"), sym("weak-sym-head")]]
        ],
        [
          sym("while"),
          [sym("!="), sym("cur"), 0n],
          [
            sym("let"),
            [
              [
                sym("nxt"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur"), 24n]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("and"), [sym("u>="), sym("cur"), sym("from_s")], [sym("u<"), sym("cur"), sym("from_e")]],
              [
                sym("let"),
                [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]]],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("hdr"), 1n], 0n],
                  [
                    sym("let"),
                    [[sym("moved"), sym("i64"), [sym("-"), sym("hdr"), 1n]]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev_addr")], 0n, sym("moved")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("moved"), 24n]], 0n, sym("nxt")],
                    [sym("set!"), sym("prev_addr"), [sym("+"), sym("moved"), 24n]]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev_addr")], 0n, sym("nxt")]
                ]
              ],
              [sym("set!"), sym("prev_addr"), [sym("+"), sym("cur"), 24n]]
            ],
            [sym("set!"), sym("cur"), sym("nxt")]
          ]
        ]
      ]
    ]
  ];
}

/** Core allocator and copying-GC routines rt_gc_run through rt_gc_grow_for (part 2 of 2 of xa-air-rt-core-gc-routines). */
// local
function xaAirRtCoreGcPart2(): unknown {
  return [
    [
      sym("routine"),
      "rt_gc_run",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [sym("from_s"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
          [sym("from_e"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
          [sym("sz0"), sym("i64"), [sym("tc-load"), sym("nursery-size")]],
          [
            sym("sz"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), sym("sz0"), 0n],
              [
                sym("if"),
                [sym("u>"), sym("from_e"), sym("from_s")],
                [sym("-"), sym("from_e"), sym("from_s")],
                65536n
              ],
              sym("sz0")
            ]
          ],
          [sym("to_s"), sym("i64"), [sym("tc-load"), sym("old-alt-start")]],
          [sym("to_e"), sym("i64"), [sym("tc-load"), sym("old-alt-end")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("to_s"), 0n],
            [sym("u<"), [sym("-"), sym("to_e"), sym("to_s")], sym("sz")]
          ],
          [
            sym("progn"),
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("to_s"), 0n], [sym("u>"), sym("to_e"), sym("to_s")]],
              [sym("sys-void"), sym("munmap"), sym("to_s"), [sym("-"), sym("to_e"), sym("to_s")]]
            ],
            [
              sym("let"),
              [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("sz"), 3n, 34n, -1n, 0n]]],
              [
                sym("if"),
                [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
                [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret")]]
              ],
              [sym("set!"), sym("to_s"), sym("m")],
              [sym("set!"), sym("to_e"), [sym("+"), sym("m"), sym("sz")]]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("to_slot"), sym("i64"), [sym("+"), sym("tc"), 56n]]],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0n, sym("to_s")],
          [
            sym("if"),
            [sym("!="), sym("from_s"), 0n],
            [
              sym("progn"),
              [
                sym("let"),
                [[sym("cur_fp"), sym("i64"), [sym("fp-get")]]],
                [
                  sym("while"),
                  [sym("and"), [sym("!="), sym("cur_fp"), 0n], [sym("=="), [sym("and"), sym("cur_fp"), 7n], 0n]],
                  [
                    sym("let"),
                    [
                      [
                        sym("nslots"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("cur_fp"), 8n]], 0n]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("and"), [sym(">"), sym("nslots"), 0n], [sym("<"), sym("nslots"), 65536n]],
                      [
                        sym("let"),
                        [
                          [sym("s_beg"), sym("i64"), [sym("-"), sym("cur_fp"), [sym("*"), [sym("+"), sym("nslots"), 1n], 8n]]],
                          [sym("s_end"), sym("i64"), [sym("-"), sym("cur_fp"), 8n]]
                        ],
                        [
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
                  [sym("set!"), sym("cur_fp"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_fp")], 0n]]
                ]
              ],
              [
                sym("let"),
                [[sym("seg"), sym("i64"), [sym("tc-load"), sym("ffi-saved-fp")]]],
                [
                  sym("while"),
                  [sym("and"), [sym("!="), sym("seg"), 0n], [sym("=="), [sym("and"), sym("seg"), 7n], 0n]],
                  [
                    sym("let"),
                    [[sym("sfp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("seg")], 8n]]],
                    [
                      sym("while"),
                      [sym("and"), [sym("!="), sym("sfp"), 0n], [sym("=="), [sym("and"), sym("sfp"), 7n], 0n]],
                      [
                        sym("let"),
                        [
                          [
                            sym("nslots"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("sfp"), 8n]], 0n]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("and"), [sym(">"), sym("nslots"), 0n], [sym("<"), sym("nslots"), 65536n]],
                          [
                            sym("let"),
                            [
                              [sym("s_beg"), sym("i64"), [sym("-"), sym("sfp"), [sym("*"), [sym("+"), sym("nslots"), 1n], 8n]]],
                              [sym("s_end"), sym("i64"), [sym("-"), sym("sfp"), 8n]]
                            ],
                            [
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
                      [sym("set!"), sym("sfp"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sfp")], 0n]]
                    ]
                  ],
                  [sym("set!"), sym("seg"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("seg")], 0n]]
                ]
              ],
              [
                sym("call-void"),
                "rt_gc_scan_range",
                [sym("+"), sym("tc"), 232n],
                [sym("+"), sym("tc"), 264n],
                sym("from_s"),
                sym("from_e"),
                sym("to_slot")
              ],
              [
                sym("call-void"),
                "rt_gc_scan_range",
                [sym("+"), sym("tc"), 65480n],
                [sym("+"), sym("tc"), 65488n],
                sym("from_s"),
                sym("from_e"),
                sym("to_slot")
              ],
              [
                sym("let"),
                [
                  [
                    sym("jrs"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280n]], 0n]
                  ],
                  [
                    sym("jre"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288n]], 0n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("jrs"), 0n], [sym("u<"), sym("jrs"), sym("jre")]],
                  [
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
              [
                sym("let"),
                [[sym("eargc"), sym("i64"), [sym("tc-load"), sym("extra-argc")]]],
                [
                  sym("if"),
                  [sym(">"), sym("eargc"), 0n],
                  [
                    sym("call-void"),
                    "rt_gc_scan_range",
                    [sym("+"), sym("tc"), 512n],
                    [sym("+"), sym("tc"), [sym("+"), 512n, [sym("*"), sym("eargc"), 8n]]],
                    sym("from_s"),
                    sym("from_e"),
                    sym("to_slot")
                  ]
                ]
              ],
              [
                sym("let"),
                [[sym("scan"), sym("i64"), sym("to_s")]],
                [
                  sym("while"),
                  [sym("u<"), sym("scan"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0n]],
                  [
                    sym("set!"),
                    sym("scan"),
                    [sym("call"), "rt_gc_scan_obj", sym("scan"), sym("from_s"), sym("from_e"), sym("to_slot")]
                  ]
                ]
              ],
              [sym("call-void"), "rt_gc_sweep_syms", sym("tc"), sym("from_s"), sym("from_e")]
            ]
          ],
          [
            sym("let"),
            [[sym("new_hp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0n]]],
            [sym("tc-store"), sym("nursery-start"), sym("to_s")],
            [sym("tc-store"), sym("nursery-end"), sym("to_e")],
            [sym("tc-store"), sym("nursery-size"), [sym("-"), sym("to_e"), sym("to_s")]],
            [sym("tc-store"), sym("old-alt-start"), sym("from_s")],
            [sym("tc-store"), sym("old-alt-end"), sym("from_e")],
            [sym("tc-store"), sym("gc-minor-cnt"), [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], 1n]],
            [sym("tc-store"), sym("gc-bytes-live"), [sym("-"), sym("new_hp"), sym("to_s")]],
            [sym("hp-set"), sym("new_hp")],
            [sym("hl-set"), sym("to_e")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_gc_grow_for",
      [[sym("nbytes"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("cur_s"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
          [sym("cur_e"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
          [sym("cur_hp"), sym("i64"), [sym("hp-get")]],
          [
            sym("live"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("cur_s"), 0n], [sym("u>="), sym("cur_hp"), sym("cur_s")]],
              [sym("-"), sym("cur_hp"), sym("cur_s")],
              0n
            ]
          ],
          [sym("need"), sym("i64"), [sym("+"), sym("live"), sym("nbytes")]],
          [
            sym("cur_sz"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("cur_s"), 0n], [sym("u>"), sym("cur_e"), sym("cur_s")]],
              [sym("-"), sym("cur_e"), sym("cur_s")],
              65536n
            ]
          ],
          [sym("new_sz"), sym("i64"), [sym("if"), [sym("u<"), sym("cur_sz"), 65536n], 65536n, sym("cur_sz")]]
        ],
        [
          sym("while"),
          [sym("u<"), sym("new_sz"), sym("need")],
          [
            sym("if"),
            [sym("u>="), sym("new_sz"), 2147483648n],
            [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret")]]
          ],
          [sym("set!"), sym("new_sz"), [sym("shl"), sym("new_sz"), 1n]]
        ],
        [
          sym("let"),
          [
            [sym("alt_s"), sym("i64"), [sym("tc-load"), sym("old-alt-start")]],
            [sym("alt_e"), sym("i64"), [sym("tc-load"), sym("old-alt-end")]]
          ],
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("alt_s"), 0n], [sym("u>"), sym("alt_e"), sym("alt_s")]],
            [
              sym("progn"),
              [sym("sys-void"), sym("munmap"), sym("alt_s"), [sym("-"), sym("alt_e"), sym("alt_s")]],
              [sym("tc-store"), sym("old-alt-start"), 0n],
              [sym("tc-store"), sym("old-alt-end"), 0n]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("new_sz"), 3n, 34n, -1n, 0n]]],
          [
            sym("if"),
            [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
            [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret")]]
          ],
          [
            sym("if"),
            [sym("=="), sym("cur_s"), 0n],
            [
              sym("progn"),
              [sym("tc-store"), sym("nursery-start"), sym("m")],
              [sym("tc-store"), sym("nursery-end"), [sym("+"), sym("m"), sym("new_sz")]],
              [sym("tc-store"), sym("nursery-size"), sym("new_sz")],
              [sym("hp-set"), sym("m")],
              [sym("hl-set"), [sym("+"), sym("m"), sym("new_sz")]]
            ],
            [
              sym("progn"),
              [sym("tc-store"), sym("old-alt-start"), sym("m")],
              [sym("tc-store"), sym("old-alt-end"), [sym("+"), sym("m"), sym("new_sz")]],
              [sym("call-void"), "rt_gc_entry"]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Returns M4a core noguard copying-GC routines (rt_alloc, rt_alloc_slow, copy, scan, sweep, run, grow_for). */
export function xaAirRtCoreGcRoutines(): unknown {
  const __th_1 = xaAirRtCoreGcPart2();
  return xaAppendFast(xaAirRtCoreGcPart1(), __th_1);
}

/** Core number and predicate routines rt_add2 through rt_b_fx_ge (part 1 of 3 of xa-air-rt-core-num-routines). */
// local
function xaAirRtCoreNumPart1(): unknown {
  return [
    [
      sym("routine"),
      "rt_add2",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), sym("wa"), sym("wb")], 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [sym("ret"), [sym("i64->val"), [sym("+"), sym("wa"), sym("wb")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_sub2",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), sym("wa"), sym("wb")], 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [sym("ret"), [sym("i64->val"), [sym("-"), sym("wa"), sym("wb")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_mul2",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), sym("wa"), sym("wb")], 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [sym("ret"), [sym("i64->val"), [sym("*"), [sym("sar"), sym("wa"), 3n], sym("wb")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_div2",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), sym("wa"), sym("wb")], 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("=="), sym("wb"), 0n],
          [sym("progn"), [sym("call-void"), "rt_div_zero"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("ax"), sym("i64"), [sym("sar"), sym("wa"), 3n]],
            [sym("bx"), sym("i64"), [sym("sar"), sym("wb"), 3n]],
            [sym("q"), sym("i64"), [sym("sdiv"), sym("ax"), sym("bx")]],
            [sym("r"), sym("i64"), [sym("srem"), sym("ax"), sym("bx")]]
          ],
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("r"), 0n], [sym("<"), [sym("xor"), sym("r"), sym("bx")], 0n]],
            [sym("set!"), sym("q"), [sym("-"), sym("q"), 1n]]
          ],
          [sym("ret"), [sym("i64->val"), [sym("shl"), sym("q"), 3n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_mod2",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), sym("wa"), sym("wb")], 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("=="), sym("wb"), 0n],
          [sym("progn"), [sym("call-void"), "rt_div_zero"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("ax"), sym("i64"), [sym("sar"), sym("wa"), 3n]],
            [sym("bx"), sym("i64"), [sym("sar"), sym("wb"), 3n]],
            [sym("r"), sym("i64"), [sym("srem"), sym("ax"), sym("bx")]]
          ],
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("r"), 0n], [sym("<"), [sym("xor"), sym("r"), sym("bx")], 0n]],
            [sym("set!"), sym("r"), [sym("+"), sym("r"), sym("bx")]]
          ],
          [sym("ret"), [sym("i64->val"), [sym("shl"), sym("r"), 3n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_lt",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), sym("wa"), sym("wb")], 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [sym("ret"), [sym("if"), [sym("<"), sym("wa"), sym("wb")], [sym("true")], [null]]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_gt",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), sym("wa"), sym("wb")], 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [sym("ret"), [sym("if"), [sym(">"), sym("wa"), sym("wb")], [sym("true")], [null]]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_le",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), sym("wa"), sym("wb")], 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [sym("ret"), [sym("if"), [sym("<="), sym("wa"), sym("wb")], [sym("true")], [null]]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_ge",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), sym("wa"), sym("wb")], 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [sym("ret"), [sym("if"), [sym(">="), sym("wa"), sym("wb")], [sym("true")], [null]]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_num_eq",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), sym("wa"), sym("wb")], 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [sym("ret"), [sym("if"), [sym("=="), sym("wa"), sym("wb")], [sym("true")], [null]]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_fx_add",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_add2", sym("a"), sym("b")]
    ],
    [
      sym("routine"),
      "rt_b_fx_sub",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_sub2", sym("a"), sym("b")]
    ],
    [
      sym("routine"),
      "rt_b_fx_mul",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_mul2", sym("a"), sym("b")]
    ],
    [
      sym("routine"),
      "rt_b_fx_div",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_div2", sym("a"), sym("b")]
    ],
    [
      sym("routine"),
      "rt_b_fx_mod",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_mod2", sym("a"), sym("b")]
    ],
    [
      sym("routine"),
      "rt_b_fx_lt",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_b_lt", sym("a"), sym("b")]
    ],
    [
      sym("routine"),
      "rt_b_fx_gt",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_b_gt", sym("a"), sym("b")]
    ],
    [
      sym("routine"),
      "rt_b_fx_le",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_b_le", sym("a"), sym("b")]
    ],
    [
      sym("routine"),
      "rt_b_fx_ge",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_b_ge", sym("a"), sym("b")]
    ]
  ];
}

/** Core number and predicate routines rt_b_fx_eq through rt_b_add (part 2 of 3 of xa-air-rt-core-num-routines). */
// local
function xaAirRtCoreNumPart2(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_fx_eq",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_b_num_eq", sym("a"), sym("b")]
    ],
    [
      sym("routine"),
      "rt_b_fxand",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), sym("wa"), sym("wb")], 7n], 0n],
          [sym("tailcall"), "rt_err_not_num_val"]
        ],
        [sym("ret"), [sym("i64->val"), [sym("and"), sym("wa"), sym("wb")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_fxor",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), sym("wa"), sym("wb")], 7n], 0n],
          [sym("tailcall"), "rt_err_not_num_val"]
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("wa"), sym("wb")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_fxxor",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), sym("wa"), sym("wb")], 7n], 0n],
          [sym("tailcall"), "rt_err_not_num_val"]
        ],
        [sym("ret"), [sym("i64->val"), [sym("xor"), sym("wa"), sym("wb")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_fxshl",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), sym("wa"), sym("wb")], 7n], 0n],
          [sym("tailcall"), "rt_err_not_num_val"]
        ],
        [sym("ret"), [sym("i64->val"), [sym("shl"), sym("wa"), [sym("sar"), sym("wb"), 3n]]]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_fxshr",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), sym("wa"), sym("wb")], 7n], 0n],
          [sym("tailcall"), "rt_err_not_num_val"]
        ],
        [
          sym("ret"),
          [
            sym("i64->val"),
            [sym("shl"), [sym("sar"), [sym("sar"), sym("wa"), 3n], [sym("sar"), sym("wb"), 3n]], 3n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_fxmulhi",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), sym("wa"), sym("wb")], 7n], 0n],
          [sym("tailcall"), "rt_err_not_num_val"]
        ],
        [
          sym("ret"),
          [sym("fix-word"), [sym("and"), [sym("shl"), [sym("mulh"), sym("wa"), sym("wb")], 1n], -8n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_numberp",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tg"), sym("i64"), [sym("and"), [sym("val->i64"), sym("x")], 7n]]],
        [
          sym("ret"),
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("tg"), 0n], [sym("=="), sym("tg"), 6n]],
            [sym("true")],
            [null]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_null",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard"), [sym("entry"), "rt_b_not"]],
      [sym("ret"), [sym("if"), [sym("=="), [sym("val->i64"), sym("x")], 7n], [sym("true")], [null]]]
    ],
    [
      sym("routine"),
      "rt_b_pairp",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("ret"),
        [sym("if"), [sym("=="), [sym("and"), [sym("val->i64"), sym("x")], 7n], 1n], [sym("true")], [null]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_symbolp",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("ret"),
        [sym("if"), [sym("=="), [sym("and"), [sym("val->i64"), sym("x")], 7n], 3n], [sym("true")], [null]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_stringp",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("ret"),
        [sym("if"), [sym("=="), [sym("and"), [sym("val->i64"), sym("x")], 7n], 2n], [sym("true")], [null]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_functionp",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("ret"),
        [sym("if"), [sym("=="), [sym("and"), [sym("val->i64"), sym("x")], 7n], 4n], [sym("true")], [null]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_vecp",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
        [sym("if"), [sym("!="), [sym("and"), sym("w"), 7n], 5n], [sym("ret"), [null]]],
        [
          sym("let"),
          [
            [
              sym("sub"),
              sym("i64"),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n]
            ]
          ],
          [
            sym("ret"),
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), sym("sub"), 104n],
                [sym("=="), sym("sub"), 120n],
                [sym("=="), sym("sub"), 152n]
              ],
              [sym("true")],
              [null]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_eq",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("ret"),
        [
          sym("if"),
          [sym("=="), [sym("val->i64"), sym("a")], [sym("val->i64"), sym("b")]],
          [sym("true")],
          [null]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_variadic_arg",
      [[sym("args"), sym("val")], [sym("argv"), sym("i64")], [sym("i"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("val->i64"), sym("args")], 7n],
        [sym("ret"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("argv")], sym("i"), 8n, 0n]]
      ],
      [
        sym("ret"),
        [
          sym("loadx"),
          sym("val"),
          [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("args")], 5n]],
          sym("i"),
          8n,
          16n
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_variadic_f64p",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
        [sym("if"), [sym("!="), [sym("and"), sym("w"), 7n], 5n], [sym("ret"), 0n]],
        [
          sym("ret"),
          [
            sym("if"),
            [
              sym("=="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
              216n
            ],
            1n,
            0n
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_add",
      [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("acc"), sym("i64"), 0n], [sym("i"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("argc")],
          [
            sym("let"),
            [[sym("w"), sym("i64"), [sym("val->i64"), [sym("loadx"), sym("val"), sym("argv"), sym("i"), 8n, 0n]]]],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("w"), 7n], 0n],
              [sym("tailcall"), "rt_variadic_add", [null], sym("argc"), [sym("ptr->i64"), sym("argv")]]
            ],
            [
              sym("let"),
              [[sym("s"), sym("i64"), [sym("+"), sym("acc"), sym("w")]]],
              [
                sym("if"),
                [sym("<"), [sym("and"), [sym("xor"), sym("s"), sym("acc")], [sym("xor"), sym("s"), sym("w")]], 0n],
                [sym("tailcall"), "rt_variadic_add", [null], sym("argc"), [sym("ptr->i64"), sym("argv")]]
              ],
              [sym("set!"), sym("acc"), sym("s")],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ]
        ],
        [sym("ret"), [sym("i64->val"), sym("acc")]]
      ]
    ]
  ];
}

/** Core number and predicate routines rt_variadic_add through rt_mul2_fold (part 3 of 3 of xa-air-rt-core-num-routines). */
// local
function xaAirRtCoreNumPart3(): unknown {
  return [
    [
      sym("routine"),
      "rt_variadic_add",
      [[sym("args"), sym("val")], [sym("argc"), sym("i64")], [sym("argv"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("av"), sym("i64"), sym("argv")],
          [sym("acc"), sym("val"), [sym("i64->val"), 0n]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym(">="), sym("argc"), 2n],
          [
            sym("let"),
            [
              [sym("a0"), sym("val"), [sym("call"), "rt_variadic_arg", sym("args"), sym("av"), 0n]],
              [sym("a1"), sym("val"), [sym("call"), "rt_variadic_arg", sym("args"), sym("av"), 1n]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), [sym("call"), "rt_variadic_f64p", sym("a0")], 0n],
                [sym("!="), [sym("call"), "rt_variadic_f64p", sym("a1")], 0n]
              ],
              [
                sym("let"),
                [
                  [sym("facc"), sym("val"), [sym("call"), "rt_add2", sym("a0"), sym("a1")]],
                  [sym("j"), sym("i64"), 2n]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("j"), sym("argc")],
                  [
                    sym("let"),
                    [[sym("fe"), sym("val"), [sym("call"), "rt_variadic_arg", sym("args"), sym("av"), sym("j")]]],
                    [
                      sym("if"),
                      [sym("=="), [sym("call"), "rt_variadic_f64p", sym("fe")], 0n],
                      [
                        sym("progn"),
                        [sym("call-void"), "rt_err_expects", [sym("data"), "rt_d_ef_f64"], [sym("val->i64"), sym("fe")]],
                        [sym("ret"), [null]]
                      ]
                    ],
                    [sym("set!"), sym("facc"), [sym("call"), "rt_add2", sym("facc"), sym("fe")]],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                  ]
                ],
                [sym("ret"), sym("facc")]
              ]
            ]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("argc")],
          [
            sym("let"),
            [[sym("elem"), sym("val"), [sym("call"), "rt_variadic_arg", sym("args"), sym("av"), sym("i")]]],
            [sym("set!"), sym("acc"), [sym("call"), "rt_add2", sym("acc"), sym("elem")]],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("ret"), sym("acc")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_mul",
      [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_variadic_mul", [null], sym("argc"), [sym("ptr->i64"), sym("argv")]]
    ],
    [
      sym("routine"),
      "rt_variadic_mul",
      [[sym("args"), sym("val")], [sym("argc"), sym("i64")], [sym("argv"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("av"), sym("i64"), sym("argv")],
          [sym("acc"), sym("val"), [sym("i64->val"), 8n]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym(">="), sym("argc"), 2n],
          [
            sym("let"),
            [
              [sym("a0"), sym("val"), [sym("call"), "rt_variadic_arg", sym("args"), sym("av"), 0n]],
              [sym("a1"), sym("val"), [sym("call"), "rt_variadic_arg", sym("args"), sym("av"), 1n]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), [sym("call"), "rt_variadic_f64p", sym("a0")], 0n],
                [sym("!="), [sym("call"), "rt_variadic_f64p", sym("a1")], 0n]
              ],
              [
                sym("let"),
                [
                  [sym("facc"), sym("val"), [sym("call"), "rt_mul2", sym("a0"), sym("a1")]],
                  [sym("j"), sym("i64"), 2n]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("j"), sym("argc")],
                  [
                    sym("let"),
                    [[sym("fe"), sym("val"), [sym("call"), "rt_variadic_arg", sym("args"), sym("av"), sym("j")]]],
                    [
                      sym("if"),
                      [sym("=="), [sym("call"), "rt_variadic_f64p", sym("fe")], 0n],
                      [
                        sym("progn"),
                        [sym("call-void"), "rt_err_expects", [sym("data"), "rt_d_ef_f64"], [sym("val->i64"), sym("fe")]],
                        [sym("ret"), [null]]
                      ]
                    ],
                    [sym("set!"), sym("facc"), [sym("call"), "rt_mul2", sym("facc"), sym("fe")]],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                  ]
                ],
                [sym("ret"), sym("facc")]
              ]
            ]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("argc")],
          [
            sym("let"),
            [[sym("elem"), sym("val"), [sym("call"), "rt_variadic_arg", sym("args"), sym("av"), sym("i")]]],
            [sym("set!"), sym("acc"), [sym("call"), "rt_mul2", sym("acc"), sym("elem")]],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("ret"), sym("acc")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_sub",
      [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("<"), sym("argc"), 1n],
        [sym("progn"), [sym("call-void"), "rt_err_arity"], [sym("ret"), [null]]]
      ],
      [
        sym("let*"),
        [
          [sym("av"), sym("i64"), [sym("ptr->i64"), sym("argv")]],
          [sym("first"), sym("val"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], 0n, 8n, 0n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("argc"), 1n],
          [sym("tailcall"), "rt_sub2", [sym("i64->val"), 0n], sym("first")]
        ],
        [
          sym("let"),
          [
            [sym("acc"), sym("val"), sym("first")],
            [sym("f64_fold"), sym("i64"), 0n],
            [sym("i"), sym("i64"), 1n]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym(">="), sym("argc"), 3n],
              [sym("!="), [sym("call"), "rt_variadic_f64p", sym("first")], 0n]
            ],
            [
              sym("set!"),
              sym("f64_fold"),
              [
                sym("call"),
                "rt_variadic_f64p",
                [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], 1n, 8n, 0n]
              ]
            ]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("argc")],
            [
              sym("let"),
              [
                [
                  sym("elem"),
                  sym("val"),
                  [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], sym("i"), 8n, 0n]
                ]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("f64_fold"), 0n],
                  [sym("=="), [sym("call"), "rt_variadic_f64p", sym("elem")], 0n]
                ],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_err_expects", [sym("data"), "rt_d_ef_f64"], [sym("val->i64"), sym("elem")]],
                  [sym("ret"), [null]]
                ]
              ],
              [sym("set!"), sym("acc"), [sym("call"), "rt_sub2", sym("acc"), sym("elem")]],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [sym("ret"), sym("acc")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_add2_fold",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("and"),
          [sym("!="), [sym("call"), "rt_variadic_f64p", sym("a")], 0n],
          [sym("=="), [sym("call"), "rt_variadic_f64p", sym("b")], 0n]
        ],
        [
          sym("progn"),
          [sym("call-void"), "rt_err_expects", [sym("data"), "rt_d_ef_f64"], [sym("val->i64"), sym("b")]],
          [sym("ret"), [null]]
        ]
      ],
      [sym("tailcall"), "rt_add2", sym("a"), sym("b")]
    ],
    [
      sym("routine"),
      "rt_sub2_fold",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("and"),
          [sym("!="), [sym("call"), "rt_variadic_f64p", sym("a")], 0n],
          [sym("=="), [sym("call"), "rt_variadic_f64p", sym("b")], 0n]
        ],
        [
          sym("progn"),
          [sym("call-void"), "rt_err_expects", [sym("data"), "rt_d_ef_f64"], [sym("val->i64"), sym("b")]],
          [sym("ret"), [null]]
        ]
      ],
      [sym("tailcall"), "rt_sub2", sym("a"), sym("b")]
    ],
    [
      sym("routine"),
      "rt_mul2_fold",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("and"),
          [sym("!="), [sym("call"), "rt_variadic_f64p", sym("a")], 0n],
          [sym("=="), [sym("call"), "rt_variadic_f64p", sym("b")], 0n]
        ],
        [
          sym("progn"),
          [sym("call-void"), "rt_err_expects", [sym("data"), "rt_d_ef_f64"], [sym("val->i64"), sym("b")]],
          [sym("ret"), [null]]
        ]
      ],
      [sym("tailcall"), "rt_mul2", sym("a"), sym("b")]
    ]
  ];
}

/** Core 64-bit bit-manipulation routines (`i64-popcnt`, `i64-ctz`, `i64-clz`, plus `rt_b_i64_bit_raw`). */
// local
function xaAirRtCoreBitopRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_i64_bit_raw",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
          [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
        ],
        [sym("if"), [sym("=="), sym("tg"), 0n], [sym("ret"), [sym("sar"), sym("w"), 3n]]],
        [
          sym("if"),
          [sym("!="), sym("tg"), 6n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0n]]
        ],
        [
          sym("let*"),
          [
            [sym("obj"), sym("i64"), [sym("-"), sym("w"), 6n]],
            [sym("sign"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8n]],
            [sym("nl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 16n]],
            [sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("obj"), 24n]]]
          ],
          [
            sym("while"),
            [sym(">"), sym("nl"), 0n],
            [
              sym("if"),
              [
                sym("!="),
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("load"), sym("i32"), sym("lp"), [sym("*"), [sym("-"), sym("nl"), 1n], 4n]]
                ],
                0n
              ],
              [sym("break")],
              [sym("set!"), sym("nl"), [sym("-"), sym("nl"), 1n]]
            ]
          ],
          [
            sym("if"),
            [sym(">"), sym("nl"), 2n],
            [sym("progn"), [sym("call-void"), "rt_err_i64raw_ovf"], [sym("ret"), 0n]]
          ],
          [
            sym("let*"),
            [
              [
                sym("lo"),
                sym("i64"),
                [
                  sym("if"),
                  [sym(">="), sym("nl"), 1n],
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("lp"), 0n]],
                  0n
                ]
              ],
              [
                sym("hi"),
                sym("i64"),
                [
                  sym("if"),
                  [sym(">="), sym("nl"), 2n],
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("lp"), 4n]],
                  0n
                ]
              ],
              [sym("u"), sym("i64"), [sym("or"), sym("lo"), [sym("shl"), sym("hi"), 32n]]]
            ],
            [sym("if"), [sym(">="), sym("sign"), 0n], [sym("ret"), sym("u")]],
            [
              sym("if"),
              [sym("u>"), sym("u"), -9223372036854775808n],
              [sym("progn"), [sym("call-void"), "rt_err_i64raw_ovf"], [sym("ret"), 0n]]
            ],
            [sym("ret"), [sym("-"), 0n, sym("u")]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_i64_popcnt",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
        [
          sym("if"),
          [sym("=="), [sym("and"), sym("w"), 7n], 0n],
          [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("popcnt"), [sym("sar"), sym("w"), 3n]], 3n]]]
        ],
        [
          sym("let"),
          [[sym("u"), sym("i64"), [sym("call"), "rt_b_i64_bit_raw", sym("x")]]],
          [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("popcnt"), sym("u")], 3n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_i64_ctz",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
        [
          sym("if"),
          [sym("=="), [sym("and"), sym("w"), 7n], 0n],
          [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("ctz"), [sym("sar"), sym("w"), 3n]], 3n]]]
        ],
        [
          sym("let"),
          [[sym("u"), sym("i64"), [sym("call"), "rt_b_i64_bit_raw", sym("x")]]],
          [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("ctz"), sym("u")], 3n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_i64_clz",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
        [
          sym("if"),
          [sym("=="), [sym("and"), sym("w"), 7n], 0n],
          [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("clz"), [sym("sar"), sym("w"), 3n]], 3n]]]
        ],
        [
          sym("let"),
          [[sym("u"), sym("i64"), [sym("call"), "rt_b_i64_bit_raw", sym("x")]]],
          [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("clz"), sym("u")], 3n]]]
        ]
      ]
    ]
  ];
}

/** Returns M4a core fixnum/variadic arithmetic, bitwise fx* ops, 64-bit bitops, comparisons, eq, and type predicates. */
export function xaAirRtCoreNumRoutines(): unknown {
  const __th_1 = xaAirRtCoreBitopRoutines();
  const __th_2 = xaAppendFast(xaAirRtCoreNumPart3(), __th_1);
  const __th_3 = xaAppendFast(xaAirRtCoreNumPart2(), __th_2);
  return xaAppendFast(xaAirRtCoreNumPart1(), __th_3);
}

/** Core pair and list routines rt_cons_slow through rt_b_elt (part 1 of 6 of xa-air-rt-core-list-routines). */
// local
function xaAirRtCoreListPart1(): unknown {
  return [
    [
      sym("routine"),
      "rt_cons_slow",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 24n]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, 6152n],
        [sym("store"), sym("val"), sym("pp"), 8n, sym("a")],
        [sym("store"), sym("val"), sym("pp"), 16n, sym("b")],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 1n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_cons",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), 24n]]],
        [
          sym("if"),
          [sym("u<="), sym("nxt"), [sym("hl-get")]],
          [
            sym("progn"),
            [sym("hp-set"), sym("nxt")],
            [
              sym("let"),
              [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
              [sym("store"), sym("i64"), sym("pp"), 0n, 6152n],
              [sym("store"), sym("val"), sym("pp"), 8n, sym("a")],
              [sym("store"), sym("val"), sym("pp"), 16n, sym("b")],
              [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 1n]]]
            ]
          ],
          [sym("tailcall"), "rt_cons_slow", sym("a"), sym("b")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_car",
      [[sym("p"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("p")]]],
        [sym("if"), [sym("=="), sym("w"), 7n], [sym("ret"), [null]]],
        [sym("if"), [sym("!="), [sym("and"), sym("w"), 7n], 1n], [sym("tailcall"), "rt_err_pair_val"]],
        [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 1n]], 8n]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_cdr",
      [[sym("p"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("p")]]],
        [sym("if"), [sym("=="), sym("w"), 7n], [sym("ret"), [null]]],
        [sym("if"), [sym("!="), [sym("and"), sym("w"), 7n], 1n], [sym("tailcall"), "rt_err_pair_val"]],
        [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 1n]], 16n]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_length",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("v")]],
          [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 2n],
          [
            sym("ret"),
            [
              sym("fix-word"),
              [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 2n]], 8n], 3n]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 5n],
          [
            sym("let*"),
            [
              [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n]],
              [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 104n],
              [
                sym("ret"),
                [
                  sym("fix-word"),
                  [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n], 3n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("sub"), 120n], [sym("=="), sym("sub"), 152n]],
              [sym("ret"), [sym("fix-word"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 8n]]]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("tailcall"), "rt_length_slow", sym("v")]
        ],
        [
          sym("let"),
          [[sym("cur"), sym("i64"), sym("w")], [sym("cnt"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("=="), [sym("and"), sym("cur"), 7n], 1n],
            [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1n]],
            [
              sym("set!"),
              sym("cur"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1n]], 16n]]
            ]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), sym("cnt"), 3n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_length_slow",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("cur"), sym("i64"), [sym("val->i64"), sym("v")]], [sym("cnt"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("=="), [sym("and"), sym("cur"), 7n], 1n],
          [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1n]],
          [sym("if"), [sym("=="), [sym("and"), sym("cnt"), 63n], 0n], [sym("call-void"), "rt_sb_charge", 1n]],
          [
            sym("set!"),
            sym("cur"),
            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1n]], 16n]]
          ]
        ],
        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("cnt"), 3n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_nth",
      [[sym("idx"), sym("val")], [sym("lst"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wi"), 7n], 0n],
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]
          ],
          [sym("tailcall"), "rt_nth_slow", sym("idx"), sym("lst")]
        ],
        [
          sym("let"),
          [
            [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]],
            [sym("cur"), sym("i64"), [sym("val->i64"), sym("lst")]]
          ],
          [sym("if"), [sym("<"), sym("i"), 0n], [sym("ret"), [null]]],
          [
            sym("while"),
            [sym(">"), sym("i"), 0n],
            [sym("if"), [sym("!="), [sym("and"), sym("cur"), 7n], 1n], [sym("ret"), [null]]],
            [
              sym("set!"),
              sym("cur"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1n]], 16n]]
            ],
            [sym("set!"), sym("i"), [sym("-"), sym("i"), 1n]]
          ],
          [
            sym("if"),
            [sym("=="), [sym("and"), sym("cur"), 7n], 1n],
            [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1n]], 8n]]
          ],
          [sym("ret"), [null]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_nth_slow",
      [[sym("idx"), sym("val")], [sym("lst"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wi"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [
            [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]],
            [sym("cur"), sym("i64"), [sym("val->i64"), sym("lst")]]
          ],
          [sym("if"), [sym("<"), sym("i"), 0n], [sym("ret"), [null]]],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [
              sym("while"),
              [sym("and"), [sym(">"), sym("i"), 0n], [sym("=="), [sym("and"), sym("cur"), 7n], 1n]],
              [sym("if"), [sym("=="), [sym("and"), sym("i"), 63n], 0n], [sym("call-void"), "rt_sb_charge", 1n]],
              [
                sym("set!"),
                sym("cur"),
                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1n]], 16n]]
              ],
              [sym("set!"), sym("i"), [sym("-"), sym("i"), 1n]]
            ],
            [
              sym("while"),
              [sym("and"), [sym(">"), sym("i"), 0n], [sym("=="), [sym("and"), sym("cur"), 7n], 1n]],
              [
                sym("set!"),
                sym("cur"),
                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1n]], 16n]]
              ],
              [sym("set!"), sym("i"), [sym("-"), sym("i"), 1n]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), [sym("and"), sym("cur"), 7n], 1n],
            [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1n]], 8n]],
            [sym("ret"), [null]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_elt",
      [[sym("col"), sym("val")], [sym("idx"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("idx")], 7n], 0n],
        [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
      ],
      [
        sym("let*"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("col")]],
          [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 2n],
          [sym("tailcall"), "rt_b_string_ref", sym("col"), sym("idx")]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 5n],
          [
            sym("let"),
            [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n]]],
            [
              sym("if"),
              [sym("=="), [sym("and"), sym("hdr"), 248n], 104n],
              [sym("tailcall"), "rt_b_vec_ref", sym("col"), sym("idx")]
            ]
          ]
        ],
        [sym("tailcall"), "rt_b_nth", sym("idx"), sym("col")]
      ]
    ]
  ];
}

/** Core pair and list routines rt_reverse_slow through rt_b_append (part 2 of 6 of xa-air-rt-core-list-routines). */
// local
function xaAirRtCoreListPart2(): unknown {
  return [
    [
      sym("routine"),
      "rt_reverse_slow",
      [[sym("lst"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_reverse_onto", sym("lst"), [null]]
    ],
    [
      sym("routine"),
      "rt_reverse_onto",
      [[sym("lst"), sym("val")], [sym("acc"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("cur"), sym("val"), sym("lst")],
          [sym("out"), sym("val"), sym("acc")],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [
          sym("if"),
          [sym("!="), sym("sb"), 2n],
          [
            sym("progn"),
            [
              sym("while"),
              [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
              [
                sym("let*"),
                [
                  [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]]],
                  [sym("hd"), sym("val"), [sym("load"), sym("val"), sym("cp"), 8n]],
                  [sym("tl"), sym("val"), [sym("load"), sym("val"), sym("cp"), 16n]],
                  [sym("hp0"), sym("i64"), [sym("hp-get")]],
                  [sym("nxt"), sym("i64"), [sym("+"), sym("hp0"), 24n]]
                ],
                [
                  sym("if"),
                  [sym("u<="), sym("nxt"), [sym("hl-get")]],
                  [
                    sym("progn"),
                    [sym("hp-set"), sym("nxt")],
                    [
                      sym("let"),
                      [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("hp0")]]],
                      [sym("store"), sym("i64"), sym("pp"), 0n, 6152n],
                      [sym("store"), sym("val"), sym("pp"), 8n, sym("hd")],
                      [sym("store"), sym("val"), sym("pp"), 16n, sym("out")]
                    ],
                    [sym("set!"), sym("out"), [sym("i64->val"), [sym("or"), sym("hp0"), 1n]]]
                  ],
                  [sym("set!"), sym("out"), [sym("call"), "rt_b_cons", sym("hd"), sym("out")]]
                ],
                [sym("set!"), sym("cur"), sym("tl")]
              ]
            ],
            [sym("ret"), sym("out")]
          ]
        ],
        [sym("call-void"), "rt_sandbox_tick"],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
          [sym("call-void"), "rt_sandbox_tick"],
          [
            sym("let"),
            [
              [
                sym("hd"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 8n]
              ],
              [
                sym("tl"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
              ]
            ],
            [sym("set!"), sym("out"), [sym("call"), "rt_b_cons", sym("hd"), sym("out")]],
            [sym("set!"), sym("cur"), sym("tl")]
          ]
        ],
        [sym("ret"), sym("out")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_reverse",
      [[sym("lst"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_reverse_onto", sym("lst"), [null]]
      ],
      [
        sym("let"),
        [[sym("c"), sym("i64"), [sym("val->i64"), sym("lst")]]],
        [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("c"), 1n], 7n], 0n], [sym("ret"), [null]]],
        [
          sym("let*"),
          [
            [sym("cur0"), sym("i64"), [sym("hp-get")]],
            [sym("nxt0"), sym("i64"), [sym("+"), sym("cur0"), 24n]]
          ],
          [
            sym("if"),
            [sym("u>"), sym("nxt0"), [sym("hl-get")]],
            [sym("tailcall"), "rt_reverse_onto", sym("lst"), [null]]
          ],
          [sym("hp-set"), sym("nxt0")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur0")], 0n, 6152n],
          [
            sym("store"),
            sym("val"),
            [sym("i64->ptr"), sym("cur0")],
            8n,
            [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 7n]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur0")], 16n, 7n]
        ],
        [
          sym("set!"),
          sym("c"),
          [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 15n]]
        ],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("-"), sym("c"), 1n], 7n], 0n],
          [
            sym("let*"),
            [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), 24n]]],
            [
              sym("if"),
              [sym("u>"), sym("nxt"), [sym("hl-get")]],
              [
                sym("tailcall"),
                "rt_reverse_onto",
                [sym("i64->val"), sym("c")],
                [sym("i64->val"), [sym("-"), sym("cur"), 23n]]
              ]
            ],
            [sym("hp-set"), sym("nxt")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n, 6152n],
            [
              sym("store"),
              sym("val"),
              [sym("i64->ptr"), sym("cur")],
              8n,
              [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 7n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n, [sym("-"), sym("cur"), 23n]],
            [
              sym("set!"),
              sym("c"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 15n]]
            ]
          ]
        ],
        [sym("ret"), [sym("i64->val"), [sym("-"), [sym("hp-get")], 23n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_list",
      [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<="), sym("argc"), 0n], [sym("ret"), [null]]],
      [
        sym("if"),
        [sym("<="), sym("argc"), 33554432n],
        [
          sym("let*"),
          [
            [sym("totb"), sym("i64"), [sym("*"), sym("argc"), 24n]],
            [sym("hp0"), sym("i64"), [sym("hp-get")]],
            [sym("nxt"), sym("i64"), [sym("+"), sym("hp0"), sym("totb")]]
          ],
          [
            sym("if"),
            [sym("u<="), sym("nxt"), [sym("hl-get")]],
            [
              sym("progn"),
              [sym("hp-set"), sym("nxt")],
              [
                sym("let"),
                [
                  [sym("wp"), sym("i64"), sym("hp0")],
                  [sym("av"), sym("i64"), [sym("ptr->i64"), sym("argv")]],
                  [sym("last"), sym("i64"), [sym("-"), sym("argc"), 1n]],
                  [sym("i"), sym("i64"), 0n]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("i"), sym("last")],
                  [
                    sym("let"),
                    [[sym("nwp"), sym("i64"), [sym("+"), sym("wp"), 24n]]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wp")], 0n, 6152n],
                    [
                      sym("store"),
                      sym("val"),
                      [sym("i64->ptr"), sym("wp")],
                      8n,
                      [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], sym("i"), 8n, 0n]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wp")], 16n, [sym("or"), sym("nwp"), 1n]],
                    [sym("set!"), sym("wp"), sym("nwp")],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                  ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wp")], 0n, 6152n],
                [
                  sym("store"),
                  sym("val"),
                  [sym("i64->ptr"), sym("wp")],
                  8n,
                  [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], sym("last"), 8n, 0n]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wp")], 16n, 7n],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("hp0"), 1n]]]
              ]
            ]
          ]
        ]
      ],
      [sym("tailcall"), "rt_variadic_list", [null], sym("argc"), [sym("ptr->i64"), sym("argv")]]
    ],
    [
      sym("routine"),
      "rt_variadic_list",
      [[sym("args"), sym("val")], [sym("argc"), sym("i64")], [sym("argv"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("av"), sym("i64"), sym("argv")],
          [sym("acc"), sym("val"), [null]],
          [sym("i"), sym("i64"), [sym("-"), sym("argc"), 1n]]
        ],
        [
          sym("while"),
          [sym(">="), sym("i"), 0n],
          [
            sym("let"),
            [[sym("elem"), sym("val"), [sym("call"), "rt_variadic_arg", sym("args"), sym("av"), sym("i")]]],
            [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("elem"), sym("acc")]],
            [sym("set!"), sym("i"), [sym("-"), sym("i"), 1n]]
          ]
        ],
        [sym("ret"), sym("acc")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_append",
      [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
      sym("->"),
      [sym("val")],
      [sym("tailcall"), "rt_variadic_append", [null], sym("argc"), [sym("ptr->i64"), sym("argv")]]
    ]
  ];
}

/** Core pair and list routines rt_variadic_append through rt_core_nan_cand (part 3 of 6 of xa-air-rt-core-list-routines). */
// local
function xaAirRtCoreListPart3(): unknown {
  return [
    [
      sym("routine"),
      "rt_variadic_append",
      [[sym("args"), sym("val")], [sym("argc"), sym("i64")], [sym("argv"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("if"), [sym("<="), sym("argc"), 0n], [sym("ret"), [null]]],
      [
        sym("if"),
        [sym("=="), sym("argc"), 1n],
        [sym("ret"), [sym("call"), "rt_variadic_arg", sym("args"), sym("argv"), 0n]]
      ],
      [
        sym("let"),
        [[sym("av"), sym("i64"), sym("argv")], [sym("lim"), sym("i64"), [sym("-"), sym("argc"), 1n]]],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), [sym("val->i64"), sym("args")], 7n],
            [sym("!="), [sym("tc-load"), sym("sandbox")], 2n]
          ],
          [
            sym("let"),
            [[sym("n"), sym("i64"), 0n], [sym("i0"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("and"), [sym("<"), sym("i0"), sym("lim")], [sym("<="), sym("n"), 33554432n]],
              [
                sym("let"),
                [
                  [
                    sym("c0"),
                    sym("i64"),
                    [sym("val->i64"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], sym("i0"), 8n, 0n]]
                  ]
                ],
                [
                  sym("while"),
                  [sym("and"), [sym("=="), [sym("and"), sym("c0"), 7n], 1n], [sym("<="), sym("n"), 33554432n]],
                  [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]],
                  [
                    sym("set!"),
                    sym("c0"),
                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("c0"), 1n]], 16n]]
                  ]
                ]
              ],
              [sym("set!"), sym("i0"), [sym("+"), sym("i0"), 1n]]
            ],
            [
              sym("if"),
              [sym("=="), sym("n"), 0n],
              [sym("ret"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], sym("lim"), 8n, 0n]]
            ],
            [
              sym("if"),
              [sym("<="), sym("n"), 33554432n],
              [
                sym("let*"),
                [
                  [sym("totb"), sym("i64"), [sym("*"), sym("n"), 24n]],
                  [sym("hp0"), sym("i64"), [sym("hp-get")]],
                  [sym("hlim"), sym("i64"), [sym("hl-get")]],
                  [sym("nxt"), sym("i64"), [sym("+"), sym("hp0"), sym("totb")]]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("u>="), sym("nxt"), sym("hp0")], [sym("u<="), sym("nxt"), sym("hlim")]],
                  [
                    sym("progn"),
                    [sym("hp-set"), sym("nxt")],
                    [
                      sym("let"),
                      [[sym("wp"), sym("i64"), sym("hp0")], [sym("i1"), sym("i64"), 0n]],
                      [
                        sym("while"),
                        [sym("<"), sym("i1"), sym("lim")],
                        [
                          sym("let"),
                          [
                            [
                              sym("c1"),
                              sym("i64"),
                              [sym("val->i64"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], sym("i1"), 8n, 0n]]
                            ]
                          ],
                          [
                            sym("while"),
                            [sym("=="), [sym("and"), sym("c1"), 7n], 1n],
                            [
                              sym("let*"),
                              [
                                [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("c1"), 1n]]],
                                [sym("hd"), sym("val"), [sym("load"), sym("val"), sym("cp"), 8n]],
                                [sym("tl"), sym("i64"), [sym("val->i64"), [sym("load"), sym("val"), sym("cp"), 16n]]],
                                [sym("wpp"), sym("ptr"), [sym("i64->ptr"), sym("wp")]],
                                [sym("nwp"), sym("i64"), [sym("+"), sym("wp"), 24n]]
                              ],
                              [sym("store"), sym("i64"), sym("wpp"), 0n, 6152n],
                              [sym("store"), sym("val"), sym("wpp"), 8n, sym("hd")],
                              [sym("store"), sym("val"), sym("wpp"), 16n, [sym("i64->val"), [sym("or"), sym("nwp"), 1n]]],
                              [sym("set!"), sym("wp"), sym("nwp")],
                              [sym("set!"), sym("c1"), sym("tl")]
                            ]
                          ]
                        ],
                        [sym("set!"), sym("i1"), [sym("+"), sym("i1"), 1n]]
                      ],
                      [
                        sym("store"),
                        sym("val"),
                        [sym("i64->ptr"), [sym("-"), sym("wp"), 24n]],
                        16n,
                        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], sym("lim"), 8n, 0n]
                      ],
                      [sym("ret"), [sym("i64->val"), [sym("or"), sym("hp0"), 1n]]]
                    ]
                  ]
                ]
              ]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("head"), sym("val"), [null]], [sym("tail"), sym("val"), [null]], [sym("i"), sym("i64"), 0n]],
          [
            sym("if"),
            [sym("!="), [sym("val->i64"), sym("args")], 7n],
            [
              sym("let"),
              [[sym("j"), sym("i64"), [sym("-"), sym("lim"), 1n]]],
              [
                sym("while"),
                [sym(">="), sym("j"), 0n],
                [
                  sym("let"),
                  [[sym("arg"), sym("val"), [sym("call"), "rt_variadic_arg", sym("args"), sym("av"), sym("j")]]],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("!="), [sym("val->i64"), sym("arg")], 7n],
                      [sym("!="), [sym("and"), [sym("val->i64"), sym("arg")], 7n], 1n]
                    ],
                    [
                      sym("progn"),
                      [
                        sym("call-void"),
                        "rt_fatal_str",
                        [
                          sym("call"),
                          "rt_str_append2",
                          [
                            sym("call"),
                            "rt_str_append2",
                            [sym("data"), "rt_d_msg_append_arg"],
                            [sym("call"), "rt_type_name", sym("arg")]
                          ],
                          [sym("data"), "rt_d_nl"]
                        ]
                      ],
                      [sym("ret"), [null]]
                    ]
                  ]
                ],
                [sym("set!"), sym("j"), [sym("-"), sym("j"), 1n]]
              ]
            ]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("lim")],
            [
              sym("let"),
              [[sym("cur"), sym("val"), [sym("call"), "rt_variadic_arg", sym("args"), sym("av"), sym("i")]]],
              [
                sym("while"),
                [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
                [
                  sym("let*"),
                  [
                    [sym("cp"), sym("i64"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]],
                    [sym("hd"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cp")], 8n]],
                    [sym("nxt"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cp")], 16n]],
                    [sym("node"), sym("val"), [sym("call"), "rt_b_cons", sym("hd"), [null]]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("val->i64"), sym("tail")], 7n],
                    [sym("progn"), [sym("set!"), sym("head"), sym("node")], [sym("set!"), sym("tail"), sym("node")]],
                    [
                      sym("let"),
                      [[sym("slot"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("tail")], 1n], 16n]]],
                      [sym("store"), sym("val"), [sym("i64->ptr"), sym("slot")], 0n, sym("node")],
                      [sym("call-void"), "rt_rem_slot", sym("slot"), [sym("val->i64"), sym("node")]],
                      [sym("set!"), sym("tail"), sym("node")]
                    ]
                  ],
                  [sym("set!"), sym("cur"), sym("nxt")]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [
            sym("let"),
            [[sym("last"), sym("val"), [sym("call"), "rt_variadic_arg", sym("args"), sym("av"), sym("lim")]]],
            [
              sym("if"),
              [sym("=="), [sym("val->i64"), sym("tail")], 7n],
              [sym("ret"), sym("last")],
              [
                sym("let"),
                [[sym("slot"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("tail")], 1n], 16n]]],
                [sym("store"), sym("val"), [sym("i64->ptr"), sym("slot")], 0n, sym("last")],
                [sym("call-void"), "rt_rem_slot", sym("slot"), [sym("val->i64"), sym("last")]],
                [sym("ret"), sym("head")]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_core_eq_self_kind",
      [[sym("w"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]],
        [sym("if"), [sym("=="), sym("tg"), 1n], [sym("ret"), 2n]],
        [sym("if"), [sym("!="), sym("tg"), 5n], [sym("ret"), 0n]],
        [
          sym("let"),
          [
            [
              sym("sub"),
              sym("i64"),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), sym("sub"), 216n],
              [sym("=="), sym("sub"), 56n],
              [sym("=="), sym("sub"), 88n],
              [sym("=="), sym("sub"), 120n]
            ],
            [sym("ret"), 1n]
          ],
          [sym("if"), [sym("=="), sym("sub"), 104n], [sym("ret"), 2n]],
          [sym("ret"), 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_core_nan_cand",
      [[sym("w"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]],
        [sym("if"), [sym("=="), sym("tg"), 1n], [sym("ret"), 1n]],
        [sym("if"), [sym("!="), sym("tg"), 5n], [sym("ret"), 0n]],
        [
          sym("let*"),
          [
            [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]]],
            [sym("sub"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("op"), 0n], 248n]]
          ],
          [
            sym("if"),
            [sym("=="), sym("sub"), 216n],
            [
              sym("let"),
              [[sym("fv"), sym("f64"), [sym("load"), sym("f64"), sym("op"), 8n]]],
              [sym("ret"), [sym("if"), [sym("f-ord"), sym("fv"), sym("fv")], 0n, 2n]]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), sym("sub"), 56n],
              [sym("=="), sym("sub"), 88n],
              [sym("=="), sym("sub"), 104n],
              [sym("=="), sym("sub"), 120n]
            ],
            [sym("ret"), 1n]
          ],
          [sym("ret"), 0n]
        ]
      ]
    ]
  ];
}

/**
 * Returns the tag-5 (boxed object) step of rt_core_has_nan, spliced into its scan loop: it checks f64 boxes and unboxed
 * float payloads directly and pushes NaN candidates from generic vectors onto the explicit stack.
 */
// local
function xaAirRtCoreHasNanBoxedStep(): unknown {
  return [
    sym("if"),
    [sym("=="), sym("tg"), 5n],
    [
      sym("let*"),
      [
        [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("cur"), 5n]]],
        [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 0n]],
        [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]]
      ],
      [
        sym("if"),
        [sym("=="), sym("sub"), 216n],
        [
          sym("let"),
          [[sym("fv"), sym("f64"), [sym("load"), sym("f64"), sym("op"), 8n]]],
          [
            sym("if"),
            [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]],
            [sym("progn"), [sym("set!"), sym("res"), 1n], [sym("break")]]
          ],
          [sym("set!"), sym("cur"), 0n],
          [sym("continue")]
        ]
      ],
      [
        sym("if"),
        [sym("=="), sym("sub"), 56n],
        [
          sym("let"),
          [[sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8n]], [sym("k"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("k"), sym("n")],
            [
              sym("let"),
              [[sym("fv"), sym("f64"), [sym("loadx"), sym("f64"), sym("op"), sym("k"), 8n, 16n]]],
              [
                sym("if"),
                [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]],
                [sym("progn"), [sym("set!"), sym("res"), 1n], [sym("break")]]
              ]
            ],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
          ],
          [sym("if"), [sym("!="), sym("res"), 0n], [sym("break")]],
          [sym("set!"), sym("cur"), 0n],
          [sym("continue")]
        ]
      ],
      [
        sym("if"),
        [sym("=="), sym("sub"), 88n],
        [
          sym("let"),
          [[sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8n]], [sym("k"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("k"), sym("n")],
            [
              sym("let"),
              [[sym("fv"), sym("f64"), [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("op"), sym("k"), 4n, 16n]]]],
              [
                sym("if"),
                [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]],
                [sym("progn"), [sym("set!"), sym("res"), 1n], [sym("break")]]
              ]
            ],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
          ],
          [sym("if"), [sym("!="), sym("res"), 0n], [sym("break")]],
          [sym("set!"), sym("cur"), 0n],
          [sym("continue")]
        ]
      ],
      [
        sym("if"),
        [sym("=="), sym("sub"), 120n],
        [
          sym("let"),
          [
            [sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 16n], 3n]],
            [sym("k"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("k"), sym("n")],
            [
              sym("let"),
              [[sym("fv"), sym("f64"), [sym("loadx"), sym("f64"), sym("op"), sym("k"), 8n, 16n]]],
              [
                sym("if"),
                [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]],
                [sym("progn"), [sym("set!"), sym("res"), 1n], [sym("break")]]
              ]
            ],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
          ],
          [sym("if"), [sym("!="), sym("res"), 0n], [sym("break")]],
          [sym("set!"), sym("cur"), 0n],
          [sym("continue")]
        ]
      ],
      [
        sym("if"),
        [sym("=="), sym("sub"), 104n],
        [
          sym("let"),
          [[sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8n]], [sym("k"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("k"), sym("n")],
            [
              sym("let*"),
              [
                [sym("el"), sym("i64"), [sym("loadx"), sym("i64"), sym("op"), sym("k"), 8n, 16n]],
                [sym("ec"), sym("i64"), [sym("call"), "rt_core_nan_cand", sym("el")]]
              ],
              [
                sym("if"),
                [sym("=="), sym("ec"), 2n],
                [sym("progn"), [sym("set!"), sym("res"), 1n], [sym("break")]]
              ],
              [
                sym("if"),
                [sym("=="), sym("ec"), 1n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym(">="), sym("s_len"), sym("s_cap")],
                    [
                      sym("let*"),
                      [
                        [
                          sym("ncap"),
                          sym("i64"),
                          [sym("if"), [sym("=="), sym("s_cap"), 64n], 512n, [sym("shl"), sym("s_cap"), 1n]]
                        ],
                        [
                          sym("ns"),
                          sym("i64"),
                          [sym("sys"), sym("mmap"), 0n, [sym("shl"), sym("ncap"), 3n], 3n, 34n, -1n, 0n]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("or"), [sym("<="), sym("ns"), 0n], [sym("u>"), sym("ns"), -4096n]],
                        [sym("progn"), [sym("set!"), sym("res"), 4n], [sym("break")]]
                      ],
                      [
                        sym("memcpy"),
                        [sym("i64->ptr"), sym("ns")],
                        [sym("i64->ptr"), sym("s_ptr")],
                        [sym("shl"), sym("s_len"), 3n]
                      ],
                      [
                        sym("if"),
                        [sym("!="), sym("s_cap"), 64n],
                        [sym("sys-void"), sym("munmap"), sym("s_ptr"), [sym("shl"), sym("s_cap"), 3n]]
                      ],
                      [sym("set!"), sym("s_ptr"), sym("ns")],
                      [sym("set!"), sym("s_cap"), sym("ncap")]
                    ]
                  ],
                  [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("s_ptr")], sym("s_len"), 8n, 0n, sym("el")],
                  [sym("set!"), sym("s_len"), [sym("+"), sym("s_len"), 1n]]
                ]
              ]
            ],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
          ],
          [sym("if"), [sym("!="), sym("res"), 0n], [sym("break")]],
          [sym("set!"), sym("cur"), 0n],
          [sym("continue")]
        ]
      ]
    ]
  ];
}

/** Core pair and list routines rt_core_has_nan (part 4 of 6 of xa-air-rt-core-list-routines). */
// local
function xaAirRtCoreListPart4(): unknown {
  return [[sym("routine"), "rt_core_has_nan", [[sym("root_w"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("let*"), [[sym("v_ptr"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 512n]]], [sym("s_ptr"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 512n]]], [sym("v_cap"), sym("i64"), 64n], [sym("v_len"), sym("i64"), 0n], [sym("s_cap"), sym("i64"), 64n], [sym("s_len"), sym("i64"), 0n], [sym("cur"), sym("i64"), sym("root_w")], [sym("res"), sym("i64"), 0n], [sym("zi"), sym("i64"), 0n]], [sym("while"), [sym("<"), sym("zi"), 64n], [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("v_ptr")], sym("zi"), 8n, 0n, 0n], [sym("set!"), sym("zi"), [sym("+"), sym("zi"), 1n]]], [sym("while"), [sym("=="), 1n, 1n], [sym("if"), [sym("=="), sym("cur"), 0n], [sym("progn"), [sym("if"), [sym("=="), sym("s_len"), 0n], [sym("break")]], [sym("set!"), sym("s_len"), [sym("-"), sym("s_len"), 1n]], [sym("set!"), sym("cur"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("s_ptr")], sym("s_len"), 8n, 0n]]]], [sym("let*"), [[sym("mask"), sym("i64"), [sym("-"), sym("v_cap"), 1n]], [sym("hk"), sym("i64"), [sym("shr"), sym("cur"), 3n]], [sym("idx"), sym("i64"), [sym("and"), [sym("*"), [sym("xor"), sym("hk"), [sym("shr"), sym("hk"), 30n]], -7046029254386353131n], sym("mask")]], [sym("seen"), sym("i64"), 0n]], [sym("while"), [sym("=="), 1n, 1n], [sym("let"), [[sym("ek"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("v_ptr")], sym("idx"), 8n, 0n]]], [sym("if"), [sym("=="), sym("ek"), sym("cur")], [sym("progn"), [sym("set!"), sym("seen"), 1n], [sym("break")]]], [sym("if"), [sym("=="), sym("ek"), 0n], [sym("break")]], [sym("set!"), sym("idx"), [sym("and"), [sym("+"), sym("idx"), 1n], sym("mask")]]]], [sym("if"), [sym("!="), sym("seen"), 0n], [sym("progn"), [sym("set!"), sym("cur"), 0n], [sym("continue")]]], [sym("if"), [sym(">="), [sym("shl"), sym("v_len"), 1n], sym("v_cap")], [sym("let*"), [[sym("ncap"), sym("i64"), [sym("if"), [sym("=="), sym("v_cap"), 64n], 512n, [sym("shl"), sym("v_cap"), 1n]]], [sym("nbytes"), sym("i64"), [sym("shl"), sym("ncap"), 3n]], [sym("nv"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("nbytes"), 3n, 34n, -1n, 0n]]], [sym("if"), [sym("or"), [sym("<="), sym("nv"), 0n], [sym("u>"), sym("nv"), -4096n]], [sym("progn"), [sym("set!"), sym("res"), 4n], [sym("break")]]], [sym("let"), [[sym("nmask"), sym("i64"), [sym("-"), sym("ncap"), 1n]], [sym("ri"), sym("i64"), 0n]], [sym("while"), [sym("<"), sym("ri"), sym("v_cap")], [sym("let"), [[sym("ek"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("v_ptr")], sym("ri"), 8n, 0n]]], [sym("if"), [sym("!="), sym("ek"), 0n], [sym("let*"), [[sym("rk"), sym("i64"), [sym("shr"), sym("ek"), 3n]], [sym("rj"), sym("i64"), [sym("and"), [sym("*"), [sym("xor"), sym("rk"), [sym("shr"), sym("rk"), 30n]], -7046029254386353131n], sym("nmask")]]], [sym("while"), [sym("!="), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("nv")], sym("rj"), 8n, 0n], 0n], [sym("set!"), sym("rj"), [sym("and"), [sym("+"), sym("rj"), 1n], sym("nmask")]]], [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("nv")], sym("rj"), 8n, 0n, sym("ek")]]]], [sym("set!"), sym("ri"), [sym("+"), sym("ri"), 1n]]], [sym("if"), [sym("!="), sym("v_cap"), 64n], [sym("sys-void"), sym("munmap"), sym("v_ptr"), [sym("shl"), sym("v_cap"), 3n]]], [sym("set!"), sym("v_ptr"), sym("nv")], [sym("set!"), sym("v_cap"), sym("ncap")], [sym("set!"), sym("idx"), [sym("and"), [sym("*"), [sym("xor"), sym("hk"), [sym("shr"), sym("hk"), 30n]], -7046029254386353131n], sym("nmask")]], [sym("while"), [sym("!="), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("v_ptr")], sym("idx"), 8n, 0n], 0n], [sym("set!"), sym("idx"), [sym("and"), [sym("+"), sym("idx"), 1n], sym("nmask")]]]]]], [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("v_ptr")], sym("idx"), 8n, 0n, sym("cur")], [sym("set!"), sym("v_len"), [sym("+"), sym("v_len"), 1n]]], [sym("let"), [[sym("tg"), sym("i64"), [sym("and"), sym("cur"), 7n]]], [sym("if"), [sym("=="), sym("tg"), 1n], [sym("let*"), [[sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1n]]], [sym("hd"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8n]], [sym("tl"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 16n]], [sym("hc"), sym("i64"), [sym("call"), "rt_core_nan_cand", sym("hd")]]], [sym("if"), [sym("=="), sym("hc"), 2n], [sym("progn"), [sym("set!"), sym("res"), 1n], [sym("break")]]], [sym("if"), [sym("=="), sym("hc"), 1n], [sym("progn"), [sym("if"), [sym(">="), sym("s_len"), sym("s_cap")], [sym("let*"), [[sym("ncap"), sym("i64"), [sym("if"), [sym("=="), sym("s_cap"), 64n], 512n, [sym("shl"), sym("s_cap"), 1n]]], [sym("ns"), sym("i64"), [sym("sys"), sym("mmap"), 0n, [sym("shl"), sym("ncap"), 3n], 3n, 34n, -1n, 0n]]], [sym("if"), [sym("or"), [sym("<="), sym("ns"), 0n], [sym("u>"), sym("ns"), -4096n]], [sym("progn"), [sym("set!"), sym("res"), 4n], [sym("break")]]], [sym("memcpy"), [sym("i64->ptr"), sym("ns")], [sym("i64->ptr"), sym("s_ptr")], [sym("shl"), sym("s_len"), 3n]], [sym("if"), [sym("!="), sym("s_cap"), 64n], [sym("sys-void"), sym("munmap"), sym("s_ptr"), [sym("shl"), sym("s_cap"), 3n]]], [sym("set!"), sym("s_ptr"), sym("ns")], [sym("set!"), sym("s_cap"), sym("ncap")]]], [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("s_ptr")], sym("s_len"), 8n, 0n, sym("hd")], [sym("set!"), sym("s_len"), [sym("+"), sym("s_len"), 1n]]]], [sym("let"), [[sym("tc_c"), sym("i64"), [sym("call"), "rt_core_nan_cand", sym("tl")]]], [sym("if"), [sym("=="), sym("tc_c"), 2n], [sym("progn"), [sym("set!"), sym("res"), 1n], [sym("break")]]], [sym("if"), [sym("=="), sym("tc_c"), 1n], [sym("progn"), [sym("set!"), sym("cur"), sym("tl")], [sym("continue")]]]], [sym("set!"), sym("cur"), 0n], [sym("continue")]]], xaAirRtCoreHasNanBoxedStep(), [sym("set!"), sym("cur"), 0n]]], [sym("if"), [sym("!="), sym("v_cap"), 64n], [sym("sys-void"), sym("munmap"), sym("v_ptr"), [sym("shl"), sym("v_cap"), 3n]]], [sym("if"), [sym("!="), sym("s_cap"), 64n], [sym("sys-void"), sym("munmap"), sym("s_ptr"), [sym("shl"), sym("s_cap"), 3n]]], [sym("if"), [sym("=="), sym("res"), 4n], [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), 0n]]], [sym("ret"), sym("res")]]]];
}

/** Core pair and list routines rt_equal_bool through rt_equal_slow (part 5 of 6 of xa-air-rt-core-list-routines). */
// local
function xaAirRtCoreListPart5(): unknown {
  return [
    [
      sym("routine"),
      "rt_equal_bool",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [
        sym("let"),
        [[sym("ca"), sym("val"), sym("a")], [sym("cb"), sym("val"), sym("b")]],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [
              [sym("wa"), sym("i64"), [sym("val->i64"), sym("ca")]],
              [sym("wb"), sym("i64"), [sym("val->i64"), sym("cb")]]
            ],
            [
              sym("if"),
              [sym("=="), sym("wa"), sym("wb")],
              [
                sym("let"),
                [[sym("t0"), sym("i64"), [sym("and"), sym("wa"), 7n]]],
                [sym("if"), [sym("and"), [sym("!="), sym("t0"), 1n], [sym("!="), sym("t0"), 5n]], [sym("ret"), 1n]],
                [
                  sym("let"),
                  [[sym("sk"), sym("i64"), [sym("call"), "rt_core_eq_self_kind", sym("wa")]]],
                  [sym("if"), [sym("=="), sym("sk"), 0n], [sym("ret"), 1n]],
                  [
                    sym("if"),
                    [sym("=="), sym("sk"), 2n],
                    [sym("ret"), [sym("if"), [sym("=="), [sym("call"), "rt_core_has_nan", sym("wa")], 0n], 1n, 0n]]
                  ]
                ]
              ]
            ],
            [
              sym("let"),
              [
                [sym("ta"), sym("i64"), [sym("and"), sym("wa"), 7n]],
                [sym("tb"), sym("i64"), [sym("and"), sym("wb"), 7n]]
              ],
              [sym("if"), [sym("!="), sym("ta"), sym("tb")], [sym("ret"), 0n]],
              [
                sym("if"),
                [sym("=="), sym("ta"), 2n],
                [
                  sym("let*"),
                  [
                    [sym("oa"), sym("i64"), [sym("-"), sym("wa"), 2n]],
                    [sym("ob"), sym("i64"), [sym("-"), sym("wb"), 2n]],
                    [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("oa")], 8n]],
                    [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ob")], 8n]]
                  ],
                  [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), 0n]],
                  [
                    sym("let"),
                    [
                      [sym("pa"), sym("i64"), [sym("+"), sym("oa"), 16n]],
                      [sym("pb"), sym("i64"), [sym("+"), sym("ob"), 16n]],
                      [sym("k"), sym("i64"), 0n]
                    ],
                    [
                      sym("if"),
                      [sym(">="), sym("la"), 8n],
                      [
                        sym("progn"),
                        [
                          sym("while"),
                          [sym("<="), [sym("+"), sym("k"), 8n], sym("la")],
                          [
                            sym("if"),
                            [
                              sym("!="),
                              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pa"), sym("k")]], 0n],
                              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pb"), sym("k")]], 0n]
                            ],
                            [sym("ret"), 0n]
                          ],
                          [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
                        ],
                        [
                          sym("if"),
                          [
                            sym("!="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pa"), [sym("-"), sym("la"), 8n]]], 0n],
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pb"), [sym("-"), sym("la"), 8n]]], 0n]
                          ],
                          [sym("ret"), 0n]
                        ],
                        [sym("ret"), 1n]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym(">="), sym("la"), 4n],
                      [
                        sym("progn"),
                        [
                          sym("if"),
                          [
                            sym("!="),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pa")], 0n]],
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pb")], 0n]]
                          ],
                          [sym("ret"), 0n]
                        ],
                        [
                          sym("if"),
                          [
                            sym("!="),
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("pa"), [sym("-"), sym("la"), 4n]]], 0n]
                            ],
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("pb"), [sym("-"), sym("la"), 4n]]], 0n]
                            ]
                          ],
                          [sym("ret"), 0n]
                        ],
                        [sym("ret"), 1n]
                      ]
                    ],
                    [
                      sym("while"),
                      [sym("<"), sym("k"), sym("la")],
                      [
                        sym("let"),
                        [
                          [sym("ba"), sym("i8"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pa")], sym("k")]],
                          [sym("bb"), sym("i8"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pb")], sym("k")]]
                        ],
                        [
                          sym("if"),
                          [sym("!="), [sym("zext"), sym("i64"), sym("ba")], [sym("zext"), sym("i64"), sym("bb")]],
                          [sym("ret"), 0n]
                        ],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                      ]
                    ]
                  ],
                  [sym("ret"), 1n]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("ta"), 3n],
                [
                  sym("let"),
                  [
                    [sym("sa"), sym("val"), [sym("call"), "rt_b_symbol_to_string", sym("ca")]],
                    [sym("sb"), sym("val"), [sym("call"), "rt_b_symbol_to_string", sym("cb")]]
                  ],
                  [sym("tailcall"), "rt_equal_bool", sym("sa"), sym("sb")]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("ta"), 1n],
                [
                  sym("let*"),
                  [
                    [sym("ha"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("wa"), 1n]], 8n]],
                    [sym("hb"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("wb"), 1n]], 8n]]
                  ],
                  [sym("if"), [sym("=="), [sym("call"), "rt_equal_bool", sym("ha"), sym("hb")], 0n], [sym("ret"), 0n]],
                  [
                    sym("set!"),
                    sym("ca"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("ca")], 1n]], 16n]
                  ],
                  [
                    sym("set!"),
                    sym("cb"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cb")], 1n]], 16n]
                  ],
                  [sym("continue")]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("ta"), 5n],
                [
                  sym("let*"),
                  [
                    [sym("pa_i"), sym("i64"), [sym("-"), sym("wa"), 5n]],
                    [sym("pb_i"), sym("i64"), [sym("-"), sym("wb"), 5n]],
                    [sym("ha"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 0n]],
                    [sym("hb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 0n]],
                    [sym("suba"), sym("i64"), [sym("and"), sym("ha"), 248n]],
                    [sym("subb"), sym("i64"), [sym("and"), sym("hb"), 248n]]
                  ],
                  [sym("if"), [sym("!="), sym("suba"), sym("subb")], [sym("ret"), 0n]],
                  [
                    sym("if"),
                    [sym("=="), sym("suba"), 216n],
                    [
                      sym("ret"),
                      [
                        sym("if"),
                        [
                          sym("f=="),
                          [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pa_i")], 8n],
                          [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pb_i")], 8n]
                        ],
                        1n,
                        0n
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("suba"), 56n],
                    [
                      sym("let"),
                      [
                        [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8n]],
                        [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8n]]
                      ],
                      [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), 0n]],
                      [
                        sym("let"),
                        [[sym("k"), sym("i64"), 0n]],
                        [
                          sym("while"),
                          [sym("<"), sym("k"), sym("la")],
                          [
                            sym("if"),
                            [
                              sym("not"),
                              [
                                sym("f=="),
                                [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("pa_i")], sym("k"), 8n, 16n],
                                [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("pb_i")], sym("k"), 8n, 16n]
                              ]
                            ],
                            [sym("ret"), 0n]
                          ],
                          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                        ],
                        [sym("ret"), 1n]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("suba"), 88n],
                    [
                      sym("let"),
                      [
                        [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8n]],
                        [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8n]]
                      ],
                      [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), 0n]],
                      [
                        sym("let"),
                        [[sym("k"), sym("i64"), 0n]],
                        [
                          sym("while"),
                          [sym("<"), sym("k"), sym("la")],
                          [
                            sym("if"),
                            [
                              sym("not"),
                              [
                                sym("f=="),
                                [sym("f32->f64"), [sym("loadx"), sym("f32"), [sym("i64->ptr"), sym("pa_i")], sym("k"), 4n, 16n]],
                                [sym("f32->f64"), [sym("loadx"), sym("f32"), [sym("i64->ptr"), sym("pb_i")], sym("k"), 4n, 16n]]
                              ]
                            ],
                            [sym("ret"), 0n]
                          ],
                          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                        ],
                        [sym("ret"), 1n]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("suba"), 120n],
                    [
                      sym("progn"),
                      [sym("if"), [sym("!="), sym("ha"), sym("hb")], [sym("ret"), 0n]],
                      [
                        sym("let"),
                        [
                          [sym("s0a"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("pa_i")], 8n]],
                          [sym("s0b"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("pb_i")], 8n]]
                        ],
                        [
                          sym("if"),
                          [sym("!="), [sym("val->i64"), sym("s0a")], [sym("val->i64"), sym("s0b")]],
                          [
                            sym("if"),
                            [sym("=="), [sym("call"), "rt_equal_bool", sym("s0a"), sym("s0b")], 0n],
                            [sym("ret"), 0n]
                          ]
                        ]
                      ],
                      [
                        sym("let"),
                        [
                          [sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("ha"), 8n], 16n], 3n]],
                          [sym("k"), sym("i64"), 0n]
                        ],
                        [
                          sym("while"),
                          [sym("<"), sym("k"), sym("n")],
                          [
                            sym("let"),
                            [
                              [sym("pa_c"), sym("i64"), [sym("-"), [sym("val->i64"), sym("ca")], 5n]],
                              [sym("pb_c"), sym("i64"), [sym("-"), [sym("val->i64"), sym("cb")], 5n]]
                            ],
                            [
                              sym("if"),
                              [
                                sym("not"),
                                [
                                  sym("f=="),
                                  [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("pa_c")], sym("k"), 8n, 16n],
                                  [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("pb_c")], sym("k"), 8n, 16n]
                                ]
                              ],
                              [sym("ret"), 0n]
                            ]
                          ],
                          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                        ],
                        [sym("ret"), 1n]
                      ]
                    ]
                  ],
                  [sym("if"), [sym("!="), sym("suba"), 104n], [sym("ret"), 0n]],
                  [
                    sym("let"),
                    [
                      [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8n]],
                      [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8n]]
                    ],
                    [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), 0n]],
                    [
                      sym("let"),
                      [[sym("k"), sym("i64"), 0n]],
                      [
                        sym("while"),
                        [sym("<"), sym("k"), sym("la")],
                        [
                          sym("let"),
                          [
                            [
                              sym("ea"),
                              sym("val"),
                              [
                                sym("loadx"),
                                sym("val"),
                                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("ca")], 5n]],
                                sym("k"),
                                8n,
                                16n
                              ]
                            ],
                            [
                              sym("eb"),
                              sym("val"),
                              [
                                sym("loadx"),
                                sym("val"),
                                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cb")], 5n]],
                                sym("k"),
                                8n,
                                16n
                              ]
                            ]
                          ],
                          [sym("if"), [sym("=="), [sym("call"), "rt_equal_bool", sym("ea"), sym("eb")], 0n], [sym("ret"), 0n]],
                          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                        ]
                      ]
                    ],
                    [sym("ret"), 1n]
                  ]
                ]
              ],
              [sym("ret"), 0n]
            ]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_equal_slow",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("ret"),
        [
          sym("if"),
          [sym("!="), [sym("call"), "rt_equal_bool", sym("a"), sym("b")], 0n],
          [sym("true")],
          [null]
        ]
      ]
    ]
  ];
}

/** Core pair and list routines rt_b_equal (part 6 of 6 of xa-air-rt-core-list-routines). */
// local
function xaAirRtCoreListPart6(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_equal",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("wa"), sym("wb")],
          [
            sym("progn"),
            [sym("if"), [sym("!="), [sym("and"), sym("wa"), 3n], 1n], [sym("ret"), [sym("true")]]],
            [sym("tailcall"), "rt_equal_slow", sym("a"), sym("b")]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("xor"), sym("wa"), sym("wb")], 7n], 0n],
          [sym("ret"), [null]]
        ],
        [
          sym("let"),
          [[sym("ta"), sym("i64"), [sym("and"), sym("wa"), 7n]]],
          [
            sym("if"),
            [sym("=="), sym("ta"), 2n],
            [
              sym("progn"),
              [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
                [sym("tailcall"), "rt_equal_slow", sym("a"), sym("b")]
              ],
              [
                sym("let"),
                [[sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 6n]]],
                [
                  sym("if"),
                  [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 6n]],
                  [sym("ret"), [null]]
                ],
                [sym("if"), [sym("=="), sym("la"), 0n], [sym("ret"), [sym("true")]]],
                [
                  sym("if"),
                  [sym("u<="), sym("la"), 8n],
                  [
                    sym("let"),
                    [
                      [
                        sym("diff"),
                        sym("i64"),
                        [
                          sym("xor"),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 14n],
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 14n]
                        ]
                      ],
                      [sym("mask"), sym("i64"), [sym("shr"), -1n, [sym("shl"), [sym("-"), 8n, sym("la")], 3n]]]
                    ],
                    [
                      sym("ret"),
                      [sym("if"), [sym("=="), [sym("and"), sym("diff"), sym("mask")], 0n], [sym("true")], [null]]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("u<="), sym("la"), 16n],
                  [
                    sym("let"),
                    [
                      [
                        sym("d0"),
                        sym("i64"),
                        [
                          sym("xor"),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 14n],
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 14n]
                        ]
                      ],
                      [
                        sym("d1"),
                        sym("i64"),
                        [
                          sym("xor"),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wa"), sym("la")]], 6n],
                          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wb"), sym("la")]], 6n]
                        ]
                      ]
                    ],
                    [sym("ret"), [sym("if"), [sym("=="), [sym("or"), sym("d0"), sym("d1")], 0n], [sym("true")], [null]]]
                  ]
                ],
                [
                  sym("impl"),
                  [
                    sym("x86-64"),
                    [
                      sym("let"),
                      [
                        [sym("pa"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wa"), 14n]]],
                        [sym("pb"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wb"), 14n]]]
                      ],
                      [
                        sym("if"),
                        [sym("u<="), sym("la"), 32n],
                        [
                          sym("ret"),
                          [
                            sym("select"),
                            [
                              sym("=="),
                              [
                                sym("and"),
                                [
                                  sym("vmask"),
                                  [
                                    sym("veq"),
                                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("pa"), 0n],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("pb"), 0n]
                                  ]
                                ],
                                [
                                  sym("vmask"),
                                  [
                                    sym("veq"),
                                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("pa"), [sym("-"), sym("la"), 16n]],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("pb"), [sym("-"), sym("la"), 16n]]
                                  ]
                                ]
                              ],
                              65535n
                            ],
                            [sym("true")],
                            [null]
                          ]
                        ]
                      ],
                      [
                        sym("if"),
                        [
                          sym("and"),
                          [sym("u>="), sym("la"), 64n],
                          [
                            sym("!="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
                            0n
                          ]
                        ],
                        [
                          sym("progn"),
                          [
                            sym("if"),
                            [
                              sym("!="),
                              [
                                sym("and"),
                                [
                                  sym("vmask"),
                                  [
                                    sym("veq"),
                                    [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("pa"), [sym("-"), sym("la"), 64n]],
                                    [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("pb"), [sym("-"), sym("la"), 64n]]
                                  ]
                                ],
                                [
                                  sym("vmask"),
                                  [
                                    sym("veq"),
                                    [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("pa"), [sym("-"), sym("la"), 32n]],
                                    [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("pb"), [sym("-"), sym("la"), 32n]]
                                  ]
                                ]
                              ],
                              4294967295n
                            ],
                            [sym("progn"), [sym("vzeroupper")], [sym("ret"), [null]]]
                          ],
                          [
                            sym("let"),
                            [[sym("k"), sym("i64"), [sym("shr"), [sym("-"), sym("la"), 1n], 6n]]],
                            [
                              sym("while"),
                              [sym(">"), sym("k"), 0n],
                              [
                                sym("if"),
                                [
                                  sym("!="),
                                  [
                                    sym("and"),
                                    [
                                      sym("vmask"),
                                      [
                                        sym("veq"),
                                        [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("pa"), 0n],
                                        [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("pb"), 0n]
                                      ]
                                    ],
                                    [
                                      sym("vmask"),
                                      [
                                        sym("veq"),
                                        [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("pa"), 32n],
                                        [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("pb"), 32n]
                                      ]
                                    ]
                                  ],
                                  4294967295n
                                ],
                                [sym("progn"), [sym("vzeroupper")], [sym("ret"), [null]]]
                              ],
                              [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 64n]],
                              [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 64n]],
                              [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
                            ]
                          ],
                          [sym("vzeroupper")],
                          [sym("ret"), [sym("true")]]
                        ]
                      ],
                      [
                        sym("if"),
                        [
                          sym("!="),
                          [
                            sym("and"),
                            [
                              sym("vmask"),
                              [
                                sym("veq"),
                                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("pa"), [sym("-"), sym("la"), 32n]],
                                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("pb"), [sym("-"), sym("la"), 32n]]
                              ]
                            ],
                            [
                              sym("vmask"),
                              [
                                sym("veq"),
                                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("pa"), [sym("-"), sym("la"), 16n]],
                                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("pb"), [sym("-"), sym("la"), 16n]]
                              ]
                            ]
                          ],
                          65535n
                        ],
                        [sym("ret"), [null]]
                      ],
                      [
                        sym("let"),
                        [[sym("k"), sym("i64"), [sym("shr"), [sym("-"), sym("la"), 1n], 5n]]],
                        [
                          sym("while"),
                          [sym(">"), sym("k"), 0n],
                          [
                            sym("if"),
                            [
                              sym("!="),
                              [
                                sym("and"),
                                [
                                  sym("vmask"),
                                  [
                                    sym("veq"),
                                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("pa"), 0n],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("pb"), 0n]
                                  ]
                                ],
                                [
                                  sym("vmask"),
                                  [
                                    sym("veq"),
                                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("pa"), 16n],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("pb"), 16n]
                                  ]
                                ]
                              ],
                              65535n
                            ],
                            [sym("ret"), [null]]
                          ],
                          [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 32n]],
                          [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 32n]],
                          [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
                        ]
                      ],
                      [sym("ret"), [sym("true")]]
                    ]
                  ],
                  [
                    sym("aarch64"),
                    [
                      sym("let"),
                      [
                        [sym("pa"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wa"), 14n]]],
                        [sym("pb"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wb"), 14n]]]
                      ],
                      [
                        sym("if"),
                        [sym("u<="), sym("la"), 32n],
                        [
                          sym("ret"),
                          [
                            sym("select"),
                            [
                              sym("=="),
                              [
                                sym("vred"),
                                sym("max"),
                                [
                                  sym("vadd"),
                                  [
                                    sym("veq"),
                                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("pa"), 0n],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("pb"), 0n]
                                  ],
                                  [
                                    sym("veq"),
                                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("pa"), [sym("-"), sym("la"), 16n]],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("pb"), [sym("-"), sym("la"), 16n]]
                                  ]
                                ]
                              ],
                              -2n
                            ],
                            [sym("true")],
                            [null]
                          ]
                        ]
                      ],
                      [
                        sym("if"),
                        [
                          sym("!="),
                          [
                            sym("vred"),
                            sym("max"),
                            [
                              sym("vadd"),
                              [
                                sym("veq"),
                                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("pa"), [sym("-"), sym("la"), 32n]],
                                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("pb"), [sym("-"), sym("la"), 32n]]
                              ],
                              [
                                sym("veq"),
                                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("pa"), [sym("-"), sym("la"), 16n]],
                                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("pb"), [sym("-"), sym("la"), 16n]]
                              ]
                            ]
                          ],
                          -2n
                        ],
                        [sym("ret"), [null]]
                      ],
                      [
                        sym("let"),
                        [[sym("k"), sym("i64"), [sym("shr"), [sym("-"), sym("la"), 1n], 5n]]],
                        [
                          sym("while"),
                          [sym(">"), sym("k"), 0n],
                          [
                            sym("if"),
                            [
                              sym("!="),
                              [
                                sym("vred"),
                                sym("max"),
                                [
                                  sym("vadd"),
                                  [
                                    sym("veq"),
                                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("pa"), 0n],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("pb"), 0n]
                                  ],
                                  [
                                    sym("veq"),
                                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("pa"), 16n],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("pb"), 16n]
                                  ]
                                ]
                              ],
                              -2n
                            ],
                            [sym("ret"), [null]]
                          ],
                          [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 32n]],
                          [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 32n]],
                          [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
                        ]
                      ],
                      [sym("ret"), [sym("true")]]
                    ]
                  ],
                  [
                    sym("portable"),
                    [
                      sym("if"),
                      [sym("u<="), sym("la"), 32n],
                      [
                        sym("ret"),
                        [
                          sym("if"),
                          [
                            sym("and"),
                            [
                              sym("=="),
                              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 14n],
                              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 14n]
                            ],
                            [
                              sym("=="),
                              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 22n],
                              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 22n]
                            ],
                            [
                              sym("=="),
                              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wa"), sym("la")]], -2n],
                              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wb"), sym("la")]], -2n]
                            ],
                            [
                              sym("=="),
                              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wa"), sym("la")]], 6n],
                              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wb"), sym("la")]], 6n]
                            ]
                          ],
                          [sym("true")],
                          [null]
                        ]
                      ]
                    ],
                    [
                      sym("let"),
                      [[sym("k"), sym("i64"), 0n], [sym("lim"), sym("i64"), [sym("-"), sym("la"), 8n]]],
                      [
                        sym("while"),
                        [sym("u<"), sym("k"), sym("lim")],
                        [
                          sym("if"),
                          [
                            sym("!="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wa"), sym("k")]], 14n],
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wb"), sym("k")]], 14n]
                          ],
                          [sym("ret"), [null]]
                        ],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
                      ],
                      [
                        sym("ret"),
                        [
                          sym("if"),
                          [
                            sym("=="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wa"), sym("lim")]], 14n],
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wb"), sym("lim")]], 14n]
                          ],
                          [sym("true")],
                          [null]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("and"), [sym("=="), sym("ta"), 5n], [sym("!="), [sym("tc-load"), sym("sandbox")], 2n]],
            [
              sym("let"),
              [
                [
                  sym("sub"),
                  sym("i64"),
                  [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], -5n], 248n]
                ]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [
                    sym("=="),
                    sym("sub"),
                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], -5n], 248n]
                  ],
                  [
                    sym("or"),
                    [sym("=="), sym("sub"), 136n],
                    [sym("=="), sym("sub"), 184n],
                    [sym("=="), sym("sub"), 248n]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 3n]]],
                  [
                    sym("if"),
                    [sym("!="), sym("n"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 3n]],
                    [sym("ret"), [null]]
                  ],
                  [
                    sym("let"),
                    [
                      [
                        sym("nb"),
                        sym("i64"),
                        [
                          sym("shl"),
                          sym("n"),
                          [
                            sym("select"),
                            [sym("=="), sym("sub"), 136n],
                            3n,
                            [sym("select"), [sym("=="), sym("sub"), 184n], 2n, 0n]
                          ]
                        ]
                      ]
                    ],
                    [
                      sym("tailcall"),
                      "rt_w1d_eq_bytes_val",
                      [sym("+"), sym("wa"), 11n],
                      sym("nb"),
                      [sym("+"), sym("wb"), 11n],
                      sym("nb")
                    ]
                  ]
                ]
              ]
            ]
          ],
          [sym("if"), [sym("=="), [sym("and"), [sym("shr"), 98n, sym("ta")], 1n], 0n], [sym("ret"), [null]]],
          [sym("tailcall"), "rt_equal_slow", sym("a"), sym("b")]
        ]
      ]
    ]
  ];
}

/** Returns M4a core pair/list routines (cons, car, cdr, length, nth, elt, reverse, list, append, equal). */
export function xaAirRtCoreListRoutines(): unknown {
  const __th_1 = xaAirRtCoreListPart6();
  const __th_2 = xaAppendFast(xaAirRtCoreListPart5(), __th_1);
  const __th_3 = xaAppendFast(xaAirRtCoreListPart4(), __th_2);
  const __th_4 = xaAppendFast(xaAirRtCoreListPart3(), __th_3);
  const __th_5 = xaAppendFast(xaAirRtCoreListPart2(), __th_4);
  return xaAppendFast(xaAirRtCoreListPart1(), __th_5);
}

/** Concatenates all six M4a core portable runtime routine groups in canonical order. */
export function xaAirRtCoreRoutines(): unknown {
  const __th_1 = xaAirRtCoreVecIoRoutines();
  const __th_2 = xaAppendFast(xaAirRtCoreStrRoutines(), __th_1);
  const __th_3 = xaAppendFast(xaAirRtCoreListRoutines(), __th_2);
  const __th_4 = xaAppendFast(xaAirRtCoreNumRoutines(), __th_3);
  const __th_5 = xaAppendFast(xaAirRtCoreGcRoutines(), __th_4);
  return xaAppendFast(xaAirRtCoreIoErrRoutines(), __th_5);
}

/** Lowers the standalone M4a core runtime module (xa_rt_core) for a given target architecture. */
export function xaAirRtCoreMod(target: unknown): unknown {
  const forms = xaAppendFast(xaAirRtCoreData(), xaAirRtCoreRoutines());
  return xaAirRtLowerMod("xa_rt_core", forms, target);
}

/** AVX2 byte-range equality (`rt_w1x_eq_bytes_avx_val`) and SIMD 64-bit word fill (`rt_w1x_fill64`). */
export function xaAirRtW1dSimdExtraA(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1x_eq_bytes_avx_val",
      [[sym("a"), sym("ptr")], [sym("b"), sym("ptr")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard"), sym("x64-hw-leaf")],
      [
        sym("impl"),
        [
          sym("x86-64"),
          [
            sym("let"),
            [
              [sym("ae"), sym("ptr"), [sym("ptr+"), sym("a"), [sym("-"), sym("n"), 32n]]],
              [sym("be"), sym("ptr"), [sym("ptr+"), sym("b"), [sym("-"), sym("n"), 32n]]],
              [sym("z"), [sym("vec"), sym("i8"), 32n], [sym("vzero"), [sym("vec"), sym("i8"), 32n]]]
            ],
            [
              sym("if"),
              [
                sym("!="),
                [
                  sym("shl"),
                  [
                    sym("+"),
                    [
                      sym("vmask"),
                      [
                        sym("veq"),
                        [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("a"), 0n],
                        [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("b"), 0n]
                      ]
                    ],
                    1n
                  ],
                  32n
                ],
                0n
              ],
              [sym("progn"), [sym("vzeroupper")], [sym("ret"), [null]]]
            ],
            [
              sym("let*"),
              [
                [sym("adv"), sym("i64"), [sym("-"), 32n, [sym("and"), [sym("ptr->i64"), sym("a")], 31n]]],
                [sym("rem"), sym("i64"), [sym("-"), sym("n"), sym("adv")]]
              ],
              [sym("set!"), sym("a"), [sym("ptr+"), sym("a"), sym("adv")]],
              [sym("set!"), sym("b"), [sym("ptr+"), sym("b"), sym("adv")]],
              [
                sym("if"),
                [sym(">="), sym("rem"), 256n],
                [
                  sym("progn"),
                  [sym("set!"), sym("a"), [sym("ptr+"), sym("a"), 128n]],
                  [sym("set!"), sym("b"), [sym("ptr+"), sym("b"), 128n]],
                  [
                    sym("while"),
                    [sym(">="), sym("rem"), 256n],
                    [
                      sym("let*"),
                      [
                        [
                          sym("m0"),
                          [sym("vec"), sym("i8"), 32n],
                          [
                            sym("vor"),
                            [
                              sym("vxor"),
                              [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("a"), -128n],
                              [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("b"), -128n]
                            ],
                            [
                              sym("vxor"),
                              [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("a"), -96n],
                              [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("b"), -96n]
                            ]
                          ]
                        ],
                        [
                          sym("m1"),
                          [sym("vec"), sym("i8"), 32n],
                          [
                            sym("vor"),
                            [
                              sym("vxor"),
                              [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("a"), -64n],
                              [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("b"), -64n]
                            ],
                            [
                              sym("vxor"),
                              [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("a"), -32n],
                              [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("b"), -32n]
                            ]
                          ]
                        ],
                        [sym("m01"), [sym("vec"), sym("i8"), 32n], [sym("vor"), sym("m0"), sym("m1")]],
                        [
                          sym("m2"),
                          [sym("vec"), sym("i8"), 32n],
                          [
                            sym("vor"),
                            [
                              sym("vxor"),
                              [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("a"), 0n],
                              [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("b"), 0n]
                            ],
                            [
                              sym("vxor"),
                              [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("a"), 32n],
                              [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("b"), 32n]
                            ]
                          ]
                        ],
                        [
                          sym("m3"),
                          [sym("vec"), sym("i8"), 32n],
                          [
                            sym("vor"),
                            [
                              sym("vxor"),
                              [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("a"), 64n],
                              [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("b"), 64n]
                            ],
                            [
                              sym("vxor"),
                              [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("a"), 96n],
                              [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("b"), 96n]
                            ]
                          ]
                        ]
                      ],
                      [
                        sym("if"),
                        [
                          sym("!="),
                          [
                            sym("shl"),
                            [
                              sym("+"),
                              [sym("vmask"), [sym("veq"), [sym("vor"), sym("m01"), [sym("vor"), sym("m2"), sym("m3")]], sym("z")]],
                              1n
                            ],
                            32n
                          ],
                          0n
                        ],
                        [sym("progn"), [sym("vzeroupper")], [sym("ret"), [null]]]
                      ]
                    ],
                    [sym("set!"), sym("a"), [sym("ptr+"), sym("a"), 256n]],
                    [sym("set!"), sym("b"), [sym("ptr+"), sym("b"), 256n]],
                    [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 256n]]
                  ],
                  [sym("set!"), sym("a"), [sym("ptr+"), sym("a"), -128n]],
                  [sym("set!"), sym("b"), [sym("ptr+"), sym("b"), -128n]]
                ]
              ],
              [
                sym("while"),
                [sym(">="), sym("rem"), 32n],
                [
                  sym("if"),
                  [
                    sym("!="),
                    [
                      sym("shl"),
                      [
                        sym("+"),
                        [
                          sym("vmask"),
                          [
                            sym("veq"),
                            [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("a"), 0n],
                            [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("b"), 0n]
                          ]
                        ],
                        1n
                      ],
                      32n
                    ],
                    0n
                  ],
                  [sym("progn"), [sym("vzeroupper")], [sym("ret"), [null]]]
                ],
                [sym("set!"), sym("a"), [sym("ptr+"), sym("a"), 32n]],
                [sym("set!"), sym("b"), [sym("ptr+"), sym("b"), 32n]],
                [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 32n]]
              ],
              [
                sym("if"),
                [sym(">"), sym("rem"), 0n],
                [
                  sym("if"),
                  [
                    sym("!="),
                    [
                      sym("shl"),
                      [
                        sym("+"),
                        [
                          sym("vmask"),
                          [
                            sym("veq"),
                            [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("ae"), 0n],
                            [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("be"), 0n]
                          ]
                        ],
                        1n
                      ],
                      32n
                    ],
                    0n
                  ],
                  [sym("progn"), [sym("vzeroupper")], [sym("ret"), [null]]]
                ]
              ]
            ],
            [sym("vzeroupper")],
            [sym("ret"), [sym("true")]]
          ]
        ],
        [
          sym("portable"),
          [
            sym("tailcall"),
            "rt_w1d_eq_bytes_val",
            [sym("ptr->i64"), sym("a")],
            sym("n"),
            [sym("ptr->i64"), sym("b")],
            sym("n")
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1x_eq_bytes_avx",
      [[sym("pa"), sym("i64")], [sym("pb"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("noinline")],
      [
        sym("ret"),
        [
          sym("select"),
          [
            sym("=="),
            [
              sym("val->i64"),
              [
                sym("call"),
                "rt_w1x_eq_bytes_avx_val",
                [sym("i64->ptr"), sym("pa")],
                [sym("i64->ptr"), sym("pb")],
                sym("n")
              ]
            ],
            7n
          ],
          0n,
          1n
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1x_fill64",
      [
        [sym("dp"), sym("ptr")],
        [sym("nw"), sym("i64")],
        [sym("w64"), sym("i64")],
        [sym("res"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("x86-64"),
          [
            sym("if"),
            [
              sym("and"),
              [sym(">="), sym("nw"), 16n],
              [
                sym("!="),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
                0n
              ]
            ],
            [
              sym("let"),
              [
                [sym("v"), [sym("vec"), sym("i64"), 4n], [sym("vbcast"), [sym("vec"), sym("i64"), 4n], sym("w64")]],
                [sym("k"), sym("i64"), [sym("shr"), sym("nw"), 4n]]
              ],
              [
                sym("while"),
                [sym(">"), sym("k"), 0n],
                [sym("vstore"), [sym("vec"), sym("i64"), 4n], sym("dp"), 0n, sym("v")],
                [sym("vstore"), [sym("vec"), sym("i64"), 4n], sym("dp"), 32n, sym("v")],
                [sym("vstore"), [sym("vec"), sym("i64"), 4n], sym("dp"), 64n, sym("v")],
                [sym("vstore"), [sym("vec"), sym("i64"), 4n], sym("dp"), 96n, sym("v")],
                [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 128n]],
                [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
              ],
              [sym("set!"), sym("k"), [sym("and"), [sym("shr"), sym("nw"), 2n], 3n]],
              [
                sym("while"),
                [sym(">"), sym("k"), 0n],
                [sym("vstore"), [sym("vec"), sym("i64"), 4n], sym("dp"), 0n, sym("v")],
                [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 32n]],
                [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
              ],
              [sym("vzeroupper")],
              [sym("set!"), sym("k"), [sym("and"), sym("nw"), 3n]],
              [
                sym("while"),
                [sym(">"), sym("k"), 0n],
                [sym("store"), sym("i64"), sym("dp"), 0n, sym("w64")],
                [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 8n]],
                [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
              ],
              [sym("ret"), sym("res")]
            ]
          ],
          [
            sym("let"),
            [
              [sym("v"), [sym("vec"), sym("i64"), 2n], [sym("vbcast"), [sym("vec"), sym("i64"), 2n], sym("w64")]],
              [sym("k"), sym("i64"), [sym("shr"), sym("nw"), 3n]]
            ],
            [
              sym("while"),
              [sym(">"), sym("k"), 0n],
              [sym("vstore"), [sym("vec"), sym("i64"), 2n], sym("dp"), 0n, sym("v")],
              [sym("vstore"), [sym("vec"), sym("i64"), 2n], sym("dp"), 16n, sym("v")],
              [sym("vstore"), [sym("vec"), sym("i64"), 2n], sym("dp"), 32n, sym("v")],
              [sym("vstore"), [sym("vec"), sym("i64"), 2n], sym("dp"), 48n, sym("v")],
              [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 64n]],
              [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
            ],
            [sym("set!"), sym("k"), [sym("and"), [sym("shr"), sym("nw"), 1n], 3n]],
            [
              sym("while"),
              [sym(">"), sym("k"), 0n],
              [sym("vstore"), [sym("vec"), sym("i64"), 2n], sym("dp"), 0n, sym("v")],
              [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 16n]],
              [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("nw"), 1n], 0n],
              [sym("store"), sym("i64"), sym("dp"), 0n, sym("w64")]
            ],
            [sym("ret"), sym("res")]
          ]
        ],
        [
          sym("aarch64"),
          [
            sym("let"),
            [
              [sym("v"), [sym("vec"), sym("i64"), 2n], [sym("vbcast"), [sym("vec"), sym("i64"), 2n], sym("w64")]],
              [sym("k"), sym("i64"), [sym("shr"), sym("nw"), 3n]]
            ],
            [
              sym("while"),
              [sym(">"), sym("k"), 0n],
              [sym("vstore"), [sym("vec"), sym("i64"), 2n], sym("dp"), 0n, sym("v")],
              [sym("vstore"), [sym("vec"), sym("i64"), 2n], sym("dp"), 16n, sym("v")],
              [sym("vstore"), [sym("vec"), sym("i64"), 2n], sym("dp"), 32n, sym("v")],
              [sym("vstore"), [sym("vec"), sym("i64"), 2n], sym("dp"), 48n, sym("v")],
              [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 64n]],
              [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
            ],
            [sym("set!"), sym("k"), [sym("and"), [sym("shr"), sym("nw"), 1n], 3n]],
            [
              sym("while"),
              [sym(">"), sym("k"), 0n],
              [sym("vstore"), [sym("vec"), sym("i64"), 2n], sym("dp"), 0n, sym("v")],
              [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 16n]],
              [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("nw"), 1n], 0n],
              [sym("store"), sym("i64"), sym("dp"), 0n, sym("w64")]
            ],
            [sym("ret"), sym("res")]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [[sym("k"), sym("i64"), [sym("shr"), sym("nw"), 2n]]],
            [
              sym("while"),
              [sym(">"), sym("k"), 0n],
              [sym("store"), sym("i64"), sym("dp"), 0n, sym("w64")],
              [sym("store"), sym("i64"), sym("dp"), 8n, sym("w64")],
              [sym("store"), sym("i64"), sym("dp"), 16n, sym("w64")],
              [sym("store"), sym("i64"), sym("dp"), 24n, sym("w64")],
              [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 32n]],
              [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
            ],
            [sym("set!"), sym("k"), [sym("and"), sym("nw"), 3n]],
            [
              sym("while"),
              [sym(">"), sym("k"), 0n],
              [sym("store"), sym("i64"), sym("dp"), 0n, sym("w64")],
              [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 8n]],
              [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
            ],
            [sym("ret"), sym("res")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * AVX2 exact 128-bit i64-vec sum kernel (`rt_w1x_i64_sum_avx`): sums sign-extended lo32/hi32 lanes via vpmovsxdq +
 * vpaddq and counts negative low halves via vmovmskps + popcnt, then folds to an inline fixnum or BigInt.
 */
export function xaAirRtW1dSimdExtraB(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1x_i64_sum_avx",
      [[sym("p"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("x86-64"),
          [
            sym("let"),
            [
              [sym("s0"), [sym("vec"), sym("i64"), 4n], [sym("vzero"), [sym("vec"), sym("i64"), 4n]]],
              [sym("s1"), [sym("vec"), sym("i64"), 4n], [sym("vzero"), [sym("vec"), sym("i64"), 4n]]],
              [sym("s2"), [sym("vec"), sym("i64"), 4n], [sym("vzero"), [sym("vec"), sym("i64"), 4n]]],
              [sym("s3"), [sym("vec"), sym("i64"), 4n], [sym("vzero"), [sym("vec"), sym("i64"), 4n]]],
              [sym("c"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
              [sym("k"), sym("i64"), [sym("shr"), sym("n"), 4n]],
              [sym("neg_cnt"), sym("i64"), 0n],
              [sym("buf"), sym("ptr"), [sym("alloca"), 32n]]
            ],
            [
              sym("while"),
              [sym(">"), sym("k"), 0n],
              [
                sym("let*"),
                [
                  [
                    sym("m0"),
                    sym("i64"),
                    [
                      sym("or"),
                      [sym("vmask"), [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("c"), 0n]],
                      [sym("shl"), [sym("vmask"), [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("c"), 32n]], 8n]
                    ]
                  ],
                  [
                    sym("m1"),
                    sym("i64"),
                    [
                      sym("or"),
                      [sym("vmask"), [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("c"), 64n]],
                      [sym("shl"), [sym("vmask"), [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("c"), 96n]], 8n]
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("neg_cnt"),
                  [
                    sym("+"),
                    sym("neg_cnt"),
                    [sym("popcnt"), [sym("and"), [sym("or"), sym("m0"), [sym("shl"), sym("m1"), 16n]], 1431655765n]]
                  ]
                ]
              ],
              [
                sym("set!"),
                sym("s0"),
                [
                  sym("vadd"),
                  sym("s0"),
                  [
                    sym("vwiden"),
                    [sym("vec"), sym("i64"), 4n],
                    [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("c"), 0n]
                  ]
                ]
              ],
              [
                sym("set!"),
                sym("s1"),
                [
                  sym("vadd"),
                  sym("s1"),
                  [
                    sym("vwiden"),
                    [sym("vec"), sym("i64"), 4n],
                    [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("c"), 16n]
                  ]
                ]
              ],
              [
                sym("set!"),
                sym("s2"),
                [
                  sym("vadd"),
                  sym("s2"),
                  [
                    sym("vwiden"),
                    [sym("vec"), sym("i64"), 4n],
                    [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("c"), 32n]
                  ]
                ]
              ],
              [
                sym("set!"),
                sym("s3"),
                [
                  sym("vadd"),
                  sym("s3"),
                  [
                    sym("vwiden"),
                    [sym("vec"), sym("i64"), 4n],
                    [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("c"), 48n]
                  ]
                ]
              ],
              [
                sym("set!"),
                sym("s0"),
                [
                  sym("vadd"),
                  sym("s0"),
                  [
                    sym("vwiden"),
                    [sym("vec"), sym("i64"), 4n],
                    [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("c"), 64n]
                  ]
                ]
              ],
              [
                sym("set!"),
                sym("s1"),
                [
                  sym("vadd"),
                  sym("s1"),
                  [
                    sym("vwiden"),
                    [sym("vec"), sym("i64"), 4n],
                    [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("c"), 80n]
                  ]
                ]
              ],
              [
                sym("set!"),
                sym("s2"),
                [
                  sym("vadd"),
                  sym("s2"),
                  [
                    sym("vwiden"),
                    [sym("vec"), sym("i64"), 4n],
                    [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("c"), 96n]
                  ]
                ]
              ],
              [
                sym("set!"),
                sym("s3"),
                [
                  sym("vadd"),
                  sym("s3"),
                  [
                    sym("vwiden"),
                    [sym("vec"), sym("i64"), 4n],
                    [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("c"), 112n]
                  ]
                ]
              ],
              [sym("set!"), sym("c"), [sym("ptr+"), sym("c"), 128n]],
              [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("n"), 8n], 0n],
              [
                sym("progn"),
                [
                  sym("let"),
                  [
                    [
                      sym("m0"),
                      sym("i64"),
                      [
                        sym("or"),
                        [sym("vmask"), [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("c"), 0n]],
                        [sym("shl"), [sym("vmask"), [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("c"), 32n]], 8n]
                      ]
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("neg_cnt"),
                    [sym("+"), sym("neg_cnt"), [sym("popcnt"), [sym("and"), sym("m0"), 21845n]]]
                  ]
                ],
                [
                  sym("set!"),
                  sym("s0"),
                  [
                    sym("vadd"),
                    sym("s0"),
                    [
                      sym("vwiden"),
                      [sym("vec"), sym("i64"), 4n],
                      [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("c"), 0n]
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("s1"),
                  [
                    sym("vadd"),
                    sym("s1"),
                    [
                      sym("vwiden"),
                      [sym("vec"), sym("i64"), 4n],
                      [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("c"), 16n]
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("s2"),
                  [
                    sym("vadd"),
                    sym("s2"),
                    [
                      sym("vwiden"),
                      [sym("vec"), sym("i64"), 4n],
                      [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("c"), 32n]
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("s3"),
                  [
                    sym("vadd"),
                    sym("s3"),
                    [
                      sym("vwiden"),
                      [sym("vec"), sym("i64"), 4n],
                      [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("c"), 48n]
                    ]
                  ]
                ],
                [sym("set!"), sym("c"), [sym("ptr+"), sym("c"), 64n]]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("n"), 4n], 0n],
              [
                sym("progn"),
                [
                  sym("set!"),
                  sym("neg_cnt"),
                  [
                    sym("+"),
                    sym("neg_cnt"),
                    [
                      sym("popcnt"),
                      [sym("and"), [sym("vmask"), [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("c"), 0n]], 85n]
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("s0"),
                  [
                    sym("vadd"),
                    sym("s0"),
                    [
                      sym("vwiden"),
                      [sym("vec"), sym("i64"), 4n],
                      [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("c"), 0n]
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("s1"),
                  [
                    sym("vadd"),
                    sym("s1"),
                    [
                      sym("vwiden"),
                      [sym("vec"), sym("i64"), 4n],
                      [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("c"), 16n]
                    ]
                  ]
                ],
                [sym("set!"), sym("c"), [sym("ptr+"), sym("c"), 32n]]
              ]
            ],
            [
              sym("vstore"),
              [sym("vec"), sym("i64"), 4n],
              sym("buf"),
              0n,
              [sym("vadd"), [sym("vadd"), sym("s0"), sym("s1")], [sym("vadd"), sym("s2"), sym("s3")]]
            ],
            [sym("vzeroupper")],
            [
              sym("let"),
              [
                [
                  sym("sl"),
                  sym("i64"),
                  [sym("+"), [sym("load"), sym("i64"), sym("buf"), 0n], [sym("load"), sym("i64"), sym("buf"), 16n]]
                ],
                [
                  sym("sh"),
                  sym("i64"),
                  [
                    sym("+"),
                    [sym("+"), [sym("load"), sym("i64"), sym("buf"), 8n], [sym("load"), sym("i64"), sym("buf"), 24n]],
                    sym("neg_cnt")
                  ]
                ],
                [sym("r"), sym("i64"), [sym("and"), sym("n"), 3n]]
              ],
              [
                sym("while"),
                [sym(">"), sym("r"), 0n],
                [
                  sym("set!"),
                  sym("sl"),
                  [sym("+"), sym("sl"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("c"), 0n]]]
                ],
                [
                  sym("set!"),
                  sym("sh"),
                  [sym("+"), sym("sh"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("c"), 4n]]]
                ],
                [sym("set!"), sym("c"), [sym("ptr+"), sym("c"), 8n]],
                [sym("set!"), sym("r"), [sym("-"), sym("r"), 1n]]
              ],
              [
                sym("let*"),
                [
                  [sym("l1"), sym("i64"), [sym("shl"), sym("sh"), 32n]],
                  [sym("lo"), sym("i64"), [sym("+"), sym("l1"), sym("sl")]],
                  [
                    sym("hi"),
                    sym("i64"),
                    [
                      sym("+"),
                      [sym("+"), [sym("sar"), sym("sh"), 32n], [sym("sar"), sym("sl"), 63n]],
                      [sym("if"), [sym("u<"), sym("lo"), sym("l1")], 1n, 0n]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("hi"), [sym("sar"), sym("lo"), 63n]],
                  [
                    sym("let"),
                    [[sym("sx"), sym("i64"), [sym("shl"), sym("lo"), 3n]]],
                    [
                      sym("if"),
                      [sym("=="), [sym("sar"), sym("sx"), 3n], sym("lo")],
                      [sym("ret"), [sym("fix-word"), sym("sx")]]
                    ]
                  ]
                ],
                [sym("tailcall"), "rt_w1d_i128_to_val", sym("lo"), sym("hi")]
              ]
            ]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("fix-word"), 0n]]]
      ]
    ]
  ];
}

