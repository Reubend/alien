// [Alien pure view (rust) | 5 fns, 0 structs | 4 effectful]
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

/// Execute all 29 built-in self-test suites (kernel forgeries, contracts, ADTs, modules, gaps, hardening, equiv, reader, CG,
/// or-hygiene, W2 aliases/poly containers, types-audit soundness, else/or patterns, T7 types/effects, R6, typed lets, W8
/// fixes, T9A unions/pid/&rest, trap model, contract guards, R29 contract-mode exploits, R32 and R34 contract/trap-model gaps,
/// T9B effects & length vecs, T9C traits/impls/constrained generics, T11 exact int/num, module traits & traits v2,
/// T12 singleton symbol unions & exhaustive case, polymorphic length-indexed vectors, refinement aliases,
/// T15 multi-parameter traits, associated types and typed structural records,
/// T18D container-element refinements and open records, T18A record/type patterns), plus the Wave-T18 `&` borrow erasure suite
/// and the Wave-T21 closed-world dyn and inline-refinement suite.
// !caps: (!io !fs-ro !try)
pub fn xan_run_self_test() -> Val {
    let t0 = sys_time_ns();
    let p1 = xan_st_kernel_forgeries();
    let p2 = xan_st_contracts();
    let p3 = xan_st_rec_adt();
    let p4 = xan_st_modules_laws_parity();
    let p5 = xan_st_int_gaps();
    let p6 = xan_st_hardening();
    let p7 = xan_st_opt_equiv();
    let p8 = xan_st_reader();
    let p9 = xan_st_call_graph();
    let p10 = xan_st_r5_or_hygiene();
    let p11 = xan_st_w2_aliases_poly_containers();
    let p12 = xan_st_types_audit_soundness();
    let p13 = xan_st_else_or_patterns();
    let p14 = xan_st_t7_types();
    let p15 = xan_st_r6_soundness_and_regressions();
    let p16 = xan_st_typed_lets();
    let p17 = xan_st_w8_bug_fixes();
    let p18 = xan_st_t9a_unions_pid_rest();
    let p19 = xan_st_equiv_trap_model();
    let p20 = xan_st_contract_guards();
    let p21 = xan_st_r29_contract_mode();
    let p22 = xan_st_r32_contract_equiv();
    let p23 = xan_st_r34_contract_equiv();
    let p24 = xan_st_t9b_eff_data_and_len_vecs();
    let p25 = xan_st_t9c_traits_constrained_generics();
    let p26 = xan_st_t11_int_num_modtraits_v2();
    let p27 = xan_st_t12_sym_polyvec_refine();
    let p28 = xan_st_t15_traits_records();
    let p29 = xan_st_t18_container_ref_open_rec();
    let p30 = xan_st_t18a_patterns();
    let pt18c = xan_st_t18c_borrows();
    let pt21 = xan_st_t21_dyn_refines();
    let pt21a = xan_st_t21a_newtypes();
    let pdeep = xan_st_deep_vc_scaling();
    let pfs = (
        (!al_truthy(&(xan_regular_file_p("/dev/null")))) &&
        (!al_truthy(&(xan_regular_file_p("/nonexistent_xan_reg_probe"))))
    );
    let ok = if al_truthy(&(p1)) {
        if al_truthy(&(p2)) {
            if al_truthy(&(p3)) {
                if al_truthy(&(p4)) {
                    if al_truthy(&(p5)) {
                        if al_truthy(&(p6)) {
                            if al_truthy(&(p7)) {
                                if al_truthy(&(p8)) {
                                    if al_truthy(&(p9)) {
                                        if al_truthy(&(p10)) {
                                            if al_truthy(&(p11)) {
                                                if al_truthy(&(p12)) {
                                                    if al_truthy(&(p13)) {
                                                        if al_truthy(&(p14)) {
                                                            if al_truthy(&(p15)) {
                                                                if al_truthy(&(p16)) {
                                                                    if al_truthy(&(p17)) {
                                                                        if al_truthy(&(p18)) {
                                                                            if al_truthy(&(p19)) {
                                                                                if al_truthy(&(p20)) {
                                                                                    if al_truthy(&(p21)) {
                                                                                        if al_truthy(&(p22)) {
                                                                                            if al_truthy(&(p23)) {
                                                                                                if al_truthy(&(p24)) {
                                                                                                    if al_truthy(&(p25)) {
                                                                                                        if al_truthy(&(p26)) {
                                                                                                            if al_truthy(&(p27)) {
                                                                                                                if al_truthy(&(p28)) {
                                                                                                                    if al_truthy(&(p29)) {
                                                                                                                        if al_truthy(&(p30)) {
                                                                                                                            if al_truthy(&(pt18c)) {
                                                                                                                                if al_truthy(&(pt21)) {
                                                                                                                                    (if al_truthy(&(pt21a)) { (if al_truthy(&(pdeep)) { pfs } else { None }) } else { None })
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
        } else {
            None
        }
    } else {
        None
    };
    let ms = xan_format_ms((sys_time_ns() - t0));
    print(concat((if al_truthy(&(ok)) { "SELF-TEST ALL PASSED in " } else { "SELF-TEST FAILED in " }), ms, " ms"));
    if al_truthy(&(ok)) {
        0
    } else {
        1
    }
}

/// CLI Argument Parsing & Exported Entrypoint
/// Print CLI usage and summary for alien-verify.
// !caps: !io
pub fn xan_print_help() -> Val {
    print("Usage: alien-verify --file <path> [--equiv-orig <orig.aln>] [--json] [--stats] | --self-test | --help");
    print("  Pure-Alien certifying formal verifier (0 Lean, 0 Python, 0 libc).");
    print("  Checks purity, caps, types, match exhaustiveness, contracts, termination, laws &");
    print("  optimizer equivalence via an untrusted LIA/CC/poly solver gated by an independent kernel.");
    0
}

/// Parse CLI flags (--file, --equiv-orig, --json, --stats, --self-test, --help) into an options map.
pub fn xan_parse_args(args: XanStrlist, opts: HashMap<String, Val>) -> XanRespair {
    if args.is_none() {
        cons(true, opts)
    } else {
        let a = head(args);
        let rest = tail(args);
        if ((a == "--help") || (a == "-h")) {
            xan_parse_args(rest, map_put(opts, "help", true))
        } else if (a == "--self-test") {
            xan_parse_args(rest, map_put(opts, "self-test", true))
        } else if (a == "--json") {
            xan_parse_args(rest, map_put(opts, "json", true))
        } else if (a == "--stats") {
            xan_parse_args(rest, map_put(opts, "stats", true))
        } else if (a == "--file") {
            if rest.is_none() {
                cons(None, "--file requires a path")
            } else if (!((al_map_get_or(opts, "file", None)).is_none())) {
                cons(None, "duplicate --file option")
            } else {
                xan_parse_args(tail(rest), map_put(opts, "file", head(rest)))
            }
        } else if (a == "--equiv-orig") {
            if rest.is_none() {
                cons(None, "--equiv-orig requires a path")
            } else if (!((al_map_get_or(opts, "equiv-orig", None)).is_none())) {
                cons(None, "duplicate --equiv-orig option")
            } else {
                xan_parse_args(tail(rest), map_put(opts, "equiv-orig", head(rest)))
            }
        } else {
            xan_err_cat("unknown argument: ", a)
        }
    }
}

/// Read a regular file under `xa-try`, returning `(cons t content)` or `(cons nil err-msg)`.
// local
// !caps: (!fs-ro !try)
fn xan_safe_read_file(fp: String) -> XanRespair {
    let rd = xa_try(
        (|| {
            read_file(fp)
        })
    );
    if (vecp(rd) && al_eq(al_at(rd, 0), sym("ok"))) {
        cons(true, al_at(rd, 1))
    } else {
        cons(None, concat("cannot read input file: ", fp))
    }
}

/// Exported CLI entrypoint dispatching help, self-test, single-file verification, and --equiv-orig equivalence modes.
// !caps: (!io !fs-ro !try)
pub fn xa_cli_main() -> Val {
    let t0 = sys_time_ns();
    let argv = sys_argv();
    let args = (if argv.is_none() { None } else { tail(argv) });
    if args.is_none() {
        xan_print_help()
    } else {
        let pr = xan_parse_args(args, HashMap::new());
        if head(pr).is_none() {
            xan_err(tail(pr))
        } else {
            let opts = tail(pr);
            if al_truthy(&(al_map_get_or(opts, "help", None))) {
                xan_print_help()
            } else if al_truthy(&(al_map_get_or(opts, "self-test", None))) {
                if (al_truthy(&(al_map_get_or(opts, "file", None))) ||
                    al_truthy(&(al_map_get_or(opts, "equiv-orig", None))) ||
                    al_truthy(&(al_map_get_or(opts, "json", None))) ||
                    al_truthy(&(al_map_get_or(opts, "stats", None)))) {
                    xan_err("--self-test cannot be combined with --file, --equiv-orig, --json, or --stats")
                } else {
                    xan_run_self_test()
                }
            } else {
                let fp = al_map_get_or(opts, "file", None);
                let orig_fp = al_map_get_or(opts, "equiv-orig", None);
                if fp.is_none() {
                    xan_err("missing --file <path> (or --self-test)")
                } else if (!al_truthy(&(xan_regular_file_p(fp)))) {
                    xan_err(concat("input file not found: ", fp))
                } else if ((!orig_fp.is_none()) && (!al_truthy(&(xan_regular_file_p(orig_fp))))) {
                    xan_err(concat("original file not found: ", orig_fp))
                } else if (!orig_fp.is_none()) {
                    let rd_orig = xan_safe_read_file(orig_fp);
                    let rd_opt = (if al_truthy(&(head(rd_orig))) { xan_safe_read_file(fp) } else { rd_orig });
                    let er = if al_truthy(&(head(rd_opt))) {
                        xan_verify_opt_equiv(tail(rd_orig), tail(rd_opt))
                    } else {
                        rd_opt
                    };
                    let ms = xan_format_ms((sys_time_ns() - t0));
                    if head(er).is_none() {
                        if al_truthy(&(opts.get("json"))) {
                            print(concat("{\"ok\":false,\"stage\":\"verify-native-equiv\",\"orig\":", xan_json_str(orig_fp), ",\"file\":", xan_json_str(fp), ",\"error\":", xan_json_str(tail(er)), ",\"ms\":", ms, "}"));
                            1
                        } else {
                            xan_err(tail(er))
                        }
                    } else {
                        let v = tail(er);
                        let dcnt = al_at(v, 0);
                        let rwcnt = al_at(v, 1);
                        let vcnt = al_at(v, 2);
                        let ccnt = al_at(v, 3);
                        if al_truthy(&(opts.get("json"))) {
                            print(concat("{\"ok\":true,\"stage\":\"verify-native-equiv\",\"orig\":", xan_json_str(orig_fp), ",\"file\":", xan_json_str(fp), ",\"defuns\":", dcnt.to_string(), ",\"rewritten\":", rwcnt.to_string(), ",\"vcs\":", vcnt.to_string(), ",\"kernel_certs\":", ccnt.to_string(), ",\"ms\":", ms, "}"));
                        } else {
                            print(concat("VERIFY-NATIVE-EQUIV OK defuns=", dcnt.to_string(), " rewritten=", rwcnt.to_string(), " vcs=", vcnt.to_string(), " kernel_certs=", ccnt.to_string(), " ms=", ms));
                        }
                        0
                    }
                } else {
                    let rd = xan_safe_read_file(fp);
                    let vr = (if al_truthy(&(head(rd))) { xan_verify_source(tail(rd)) } else { rd });
                    let ms = xan_format_ms((sys_time_ns() - t0));
                    if head(vr).is_none() {
                        if al_truthy(&(opts.get("json"))) {
                            print(concat("{\"ok\":false,\"stage\":\"verify-native\",\"file\":", xan_json_str(fp), ",\"error\":", xan_json_str(tail(vr)), ",\"ms\":", ms, "}"));
                            1
                        } else {
                            xan_err(tail(vr))
                        }
                    } else {
                        let v = tail(vr);
                        let dcnt = al_at(v, 0);
                        let scnt = al_at(v, 1);
                        let lcnt = al_at(v, 2);
                        let vcnt = al_at(v, 3);
                        let ccnt = al_at(v, 4);
                        if al_truthy(&(opts.get("json"))) {
                            print(concat("{\"ok\":true,\"stage\":\"verify-native\",\"file\":", xan_json_str(fp), ",\"backend\":\"native\",\"defuns\":", dcnt.to_string(), ",\"specs\":", scnt.to_string(), ",\"laws\":", lcnt.to_string(), ",\"vcs\":", vcnt.to_string(), ",\"kernel_certs\":", ccnt.to_string(), ",\"ms\":", ms, "}"));
                        } else {
                            print(concat("VERIFY-NATIVE OK defuns=", dcnt.to_string(), " specs=", scnt.to_string(), " laws=", lcnt.to_string(), " vcs=", vcnt.to_string(), " kernel_certs=", ccnt.to_string(), " ms=", ms));
                        }
                        0
                    }
                }
            }
        }
    }
}

