// [Alien pure view (rust) | 254 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Container kind of an inline FBIP slow-path routine (the cold callee of a fused update site), else nil.
pub fn xa_air_pwf_rt_kind(rtn: Val) -> Val {
    if (!stringp(rtn)) {
        None
    } else if (rtn == "rt_fbip_i64_vec_set") {
        sym("i64")
    } else if (rtn == "rt_fbip_f64_vec_set") {
        sym("f64")
    } else if (rtn == "rt_fbip_i32_vec_set") {
        sym("i32")
    } else if (rtn == "rt_fbip_f32_vec_set") {
        sym("f32")
    } else if ((rtn == "rt_fbip_u8_vec_set") ||
        (rtn == "rt_fbip_u8_vec_set_u16") ||
        (rtn == "rt_fbip_u8_vec_set_u32") ||
        (rtn == "rt_fbip_u8_vec_set_u56")) {
        sym("u8")
    } else if al_truthy(&(string_eq_at(rtn, 0, "rt_fbip_strbuf_push_"))) {
        sym("strbuf")
    } else {
        None
    }
}

/// Header subtag (`header & 248`) of a container kind.
pub fn xa_air_pwf_subtag(k: Val) -> Val {
    if al_eq(k, sym("f64")) {
        56
    } else if al_eq(k, sym("f32")) {
        88
    } else if al_eq(k, sym("i64")) {
        136
    } else if al_eq(k, sym("i32")) {
        184
    } else if al_eq(k, sym("u8")) {
        248
    } else if al_eq(k, sym("strbuf")) {
        208
    } else {
        -1
    }
}

/// Opcode string of an instruction (ops may be strings or symbols).
pub fn xa_air_pwf_op(ins: Val) -> Val {
    let o = xa_air_inst_op(ins);
    if stringp(o) {
        o
    } else {
        o.to_string()
    }
}

/// Single destination name of an instruction, else nil.
pub fn xa_air_pwf_dst(ins: Val) -> Val {
    let ds = xa_air_inst_dsts(ins);
    if (pairp(ds) && tail(ds).is_none()) {
        xa_air_v_dst_name(head(ds))
    } else {
        None
    }
}

/// SSA name of a `var` operand, else nil.
pub fn xa_air_pwf_var(op: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("var")) {
        xa_air_v_op_arg1(op)
    } else {
        None
    }
}

/// Strictly read-only pure/load op allowlist for `ro-fns` (zero stores, atomics, calls, allocs, or TC writes).
pub fn xa_air_pwf_ro_op_p(op: Val) -> Val {
    if (op == "h.const") {
        true
    } else {
        if (op == "h.refine") {
            true
        } else {
            if (op == "l.add") {
                true
            } else {
                if (op == "l.sub") {
                    true
                } else {
                    if (op == "l.mul") {
                        true
                    } else {
                        if (op == "l.and") {
                            true
                        } else {
                            if (op == "l.or") {
                                true
                            } else {
                                if (op == "l.xor") {
                                    true
                                } else {
                                    if (op == "l.shl") {
                                        true
                                    } else {
                                        if (op == "l.shr") {
                                            true
                                        } else {
                                            if (op == "l.sar") {
                                                true
                                            } else {
                                                if (op == "l.neg") {
                                                    true
                                                } else {
                                                    if (op == "l.not") {
                                                        true
                                                    } else {
                                                        if (op == "l.add.ovf") {
                                                            true
                                                        } else {
                                                            if (op == "l.sub.ovf") {
                                                                true
                                                            } else {
                                                                if (op == "l.mul.ovf") {
                                                                    true
                                                                } else {
                                                                    if (op == "l.add.c") {
                                                                        true
                                                                    } else {
                                                                        if (op == "l.sub.c") {
                                                                            true
                                                                        } else {
                                                                            if (op == "l.mulh") {
                                                                                true
                                                                            } else {
                                                                                if (op == "l.umulh") {
                                                                                    true
                                                                                } else {
                                                                                    if (op == "l.sdiv") {
                                                                                        true
                                                                                    } else {
                                                                                        if (op == "l.srem") {
                                                                                            true
                                                                                        } else {
                                                                                            if (op == "l.udiv") {
                                                                                                true
                                                                                            } else {
                                                                                                if (op == "l.urem") {
                                                                                                    true
                                                                                                } else {
                                                                                                    if (op == "l.eq") {
                                                                                                        true
                                                                                                    } else {
                                                                                                        if (op == "l.ne") {
                                                                                                            true
                                                                                                        } else {
                                                                                                            if (op == "l.lt") {
                                                                                                                true
                                                                                                            } else {
                                                                                                                if (op == "l.le") {
                                                                                                                    true
                                                                                                                } else {
                                                                                                                    if (op == "l.gt") {
                                                                                                                        true
                                                                                                                    } else {
                                                                                                                        if (op == "l.ge") {
                                                                                                                            true
                                                                                                                        } else {
                                                                                                                            if (op == "l.ult") {
                                                                                                                                true
                                                                                                                            } else {
                                                                                                                                if (op == "l.ule") {
                                                                                                                                    true
                                                                                                                                } else {
                                                                                                                                    if (op == "l.ugt") {
                                                                                                                                        true
                                                                                                                                    } else {
                                                                                                                                        if (op == "l.uge") {
                                                                                                                                            true
                                                                                                                                        } else {
                                                                                                                                            if (op == "l.select") {
                                                                                                                                                true
                                                                                                                                            } else {
                                                                                                                                                if (op == "l.copy") {
                                                                                                                                                    true
                                                                                                                                                } else {
                                                                                                                                                    if (op == "l.load") {
                                                                                                                                                        true
                                                                                                                                                    } else {
                                                                                                                                                        if (op == "l.loadx") {
                                                                                                                                                            true
                                                                                                                                                        } else {
                                                                                                                                                            if (op == "l.load.imm") {
                                                                                                                                                                true
                                                                                                                                                            } else {
                                                                                                                                                                if (op == "l.tc.load") {
                                                                                                                                                                    true
                                                                                                                                                                } else {
                                                                                                                                                                    if (op == "l.cpu.has") {
                                                                                                                                                                        true
                                                                                                                                                                    } else {
                                                                                                                                                                        if (op == "l.fix.word") {
                                                                                                                                                                            true
                                                                                                                                                                        } else {
                                                                                                                                                                            if (op == "l.val.bits") {
                                                                                                                                                                                true
                                                                                                                                                                            } else {
                                                                                                                                                                                if (op == "l.tag") {
                                                                                                                                                                                    true
                                                                                                                                                                                } else {
                                                                                                                                                                                    if (op == "l.untag") {
                                                                                                                                                                                        true
                                                                                                                                                                                    } else {
                                                                                                                                                                                        if (op == "l.i64.to.ptr") {
                                                                                                                                                                                            true
                                                                                                                                                                                        } else {
                                                                                                                                                                                            if (op == "l.ptr.to.i64") {
                                                                                                                                                                                                true
                                                                                                                                                                                            } else {
                                                                                                                                                                                                if (op == "l.ptr.add") {
                                                                                                                                                                                                    true
                                                                                                                                                                                                } else {
                                                                                                                                                                                                    if (op == "l.trunc") {
                                                                                                                                                                                                        true
                                                                                                                                                                                                    } else {
                                                                                                                                                                                                        if (op == "l.zext") {
                                                                                                                                                                                                            true
                                                                                                                                                                                                        } else {
                                                                                                                                                                                                            if (op == "l.sext") {
                                                                                                                                                                                                                true
                                                                                                                                                                                                            } else {
                                                                                                                                                                                                                if (op == "l.fadd") {
                                                                                                                                                                                                                    true
                                                                                                                                                                                                                } else {
                                                                                                                                                                                                                    if (op == "l.fsub") {
                                                                                                                                                                                                                        true
                                                                                                                                                                                                                    } else {
                                                                                                                                                                                                                        if (op == "l.fmul") {
                                                                                                                                                                                                                            true
                                                                                                                                                                                                                        } else {
                                                                                                                                                                                                                            if (op == "l.fdiv") {
                                                                                                                                                                                                                                true
                                                                                                                                                                                                                            } else {
                                                                                                                                                                                                                                if (op == "l.fsqrt") {
                                                                                                                                                                                                                                    true
                                                                                                                                                                                                                                } else {
                                                                                                                                                                                                                                    if (op == "l.ffloor") {
                                                                                                                                                                                                                                        true
                                                                                                                                                                                                                                    } else {
                                                                                                                                                                                                                                        if (op == "l.fceil") {
                                                                                                                                                                                                                                            true
                                                                                                                                                                                                                                        } else {
                                                                                                                                                                                                                                            if (op == "l.ftrunc") {
                                                                                                                                                                                                                                                true
                                                                                                                                                                                                                                            } else {
                                                                                                                                                                                                                                                if (op == "l.fma") {
                                                                                                                                                                                                                                                    true
                                                                                                                                                                                                                                                } else {
                                                                                                                                                                                                                                                    if (op == "l.fmsub") {
                                                                                                                                                                                                                                                        true
                                                                                                                                                                                                                                                    } else {
                                                                                                                                                                                                                                                        if (op == "l.fmin") {
                                                                                                                                                                                                                                                            true
                                                                                                                                                                                                                                                        } else {
                                                                                                                                                                                                                                                            if (op == "l.fmax") {
                                                                                                                                                                                                                                                                true
                                                                                                                                                                                                                                                            } else {
                                                                                                                                                                                                                                                                if (op == "l.fcmp") {
                                                                                                                                                                                                                                                                    true
                                                                                                                                                                                                                                                                } else {
                                                                                                                                                                                                                                                                    if (op == "l.cvt.i64.f64") {
                                                                                                                                                                                                                                                                        true
                                                                                                                                                                                                                                                                    } else {
                                                                                                                                                                                                                                                                        if (op == "l.cvt.f64.i64") {
                                                                                                                                                                                                                                                                            true
                                                                                                                                                                                                                                                                        } else {
                                                                                                                                                                                                                                                                            if (op == "l.cvt.f32.f64") {
                                                                                                                                                                                                                                                                                true
                                                                                                                                                                                                                                                                            } else {
                                                                                                                                                                                                                                                                                if (op == "l.cvt.f64.f32") {
                                                                                                                                                                                                                                                                                    true
                                                                                                                                                                                                                                                                                } else {
                                                                                                                                                                                                                                                                                    if (op == "l.bitcast") {
                                                                                                                                                                                                                                                                                        true
                                                                                                                                                                                                                                                                                    } else {
                                                                                                                                                                                                                                                                                        if (op == "l.bits.f64") {
                                                                                                                                                                                                                                                                                            true
                                                                                                                                                                                                                                                                                        } else {
                                                                                                                                                                                                                                                                                            if (op == "l.f64.bits") {
                                                                                                                                                                                                                                                                                                true
                                                                                                                                                                                                                                                                                            } else {
                                                                                                                                                                                                                                                                                                if (op == "l.clz") {
                                                                                                                                                                                                                                                                                                    true
                                                                                                                                                                                                                                                                                                } else {
                                                                                                                                                                                                                                                                                                    if (op == "l.ctz") {
                                                                                                                                                                                                                                                                                                        true
                                                                                                                                                                                                                                                                                                    } else {
                                                                                                                                                                                                                                                                                                        if (op == "l.popcnt") {
                                                                                                                                                                                                                                                                                                            true
                                                                                                                                                                                                                                                                                                        } else {
                                                                                                                                                                                                                                                                                                            if (op == "l.bswap") {
                                                                                                                                                                                                                                                                                                                true
                                                                                                                                                                                                                                                                                                            } else {
                                                                                                                                                                                                                                                                                                                if (op == "l.rotr32") {
                                                                                                                                                                                                                                                                                                                    true
                                                                                                                                                                                                                                                                                                                } else {
                                                                                                                                                                                                                                                                                                                    if (op == "l.nop") {
                                                                                                                                                                                                                                                                                                                        true
                                                                                                                                                                                                                                                                                                                    } else {
                                                                                                                                                                                                                                                                                                                        if (op.len() >= 2) {
                                                                                                                                                                                                                                                                                                                            if al_truthy(&(string_eq_at(op, 0, "v."))) {
                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                    (op == "v.load") ||
                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                        (op == "v.add") ||
                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                            (op == "v.sub") ||
                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                (op == "v.mul") ||
                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                    (op == "v.div") ||
                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                        (op == "v.sqrt") ||
                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                            (op == "v.min") ||
                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                (op == "v.max") ||
                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                    (op == "v.or") ||
                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                        (op == "v.and") ||
                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                            (op == "v.xor") ||
                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                (op == "v.fma") ||
                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                    (op == "v.sdot") ||
                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                        (op == "v.f16.widen") ||
                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                            (op == "v.f16.narrow") ||
                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                (op == "v.broadcast") ||
                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                    (op == "v.pack") ||
                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                        (op == "v.packh") ||
                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                            (op == "v.cmpeq") ||
                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                (op == "v.cmpgt") ||
                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                    (op == "v.movemask") ||
                                                                                                                                                                                                                                                                                                                                                                                                                    ((op == "v.reduce") || ((op == "v.widen") || ((op == "v.extract") || (op == "v.zeroupper"))))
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
                                                                                                                                                                                                                                                                                                                        } else {
                                                                                                                                                                                                                                                                                                                            None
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

/// Instructions that leave every proof intact: pure value computation, loads (including thread-context reads),
/// plain stores and the inline ownership probes. Nothing here calls, allocates, reaches a GC safepoint, changes the
/// thread context or an arena, or returns abnormally except by a noreturn trap.
pub fn xa_air_pwf_safe_op_p(op: Val) -> Val {
    al_or(
        xa_air_pwf_ro_op_p(op),
        || ((op == "l.store") || ((op == "l.storex") || (op == "v.store")))
    )
}

/// True when instruction `ins` keeps every proof: an allowlisted op, or one of the inline TC-window probes.
pub fn xa_air_pwf_safe_inst_p(ins: Val) -> Val {
    let op = xa_air_pwf_op(ins);
    if (op == "call.rt") {
        let rtn = xa_air_v_callee_name(xa_air_inst_args(ins));
        let na = xa_list_len(xa_air_inst_args(ins));
        (
            ((na == 1) && (rtn == "rt_w1d_hash_seed")) ||
            (
                (
                    (na == 2) &&
                    (
                        (rtn == "rt_w1d_vec_writable") ||
                        (
                            (rtn == "rt_w1d_in_nursery") ||
                            (
                                (rtn == "rt_b_i64_vec_len") ||
                                (
                                    (rtn == "rt_b_i32_vec_len") ||
                                    ((rtn == "rt_b_f64_vec_len") || ((rtn == "rt_b_f32_vec_len") || (rtn == "rt_b_u8_vec_len")))
                                )
                            )
                        )
                    )
                ) ||
                ((na == 3) && ((rtn == "rt_b_i32_vec_ref") || (rtn == "rt_b_u8_vec_ref")))
            )
        )
    } else {
        xa_air_pwf_safe_op_p(op)
    }
}

/// Count every `var` use in an operand worklist `stk` into map `m` (nested block-reference arguments, switch arms
/// and any other list form included, so a count is never low).
pub fn xa_air_pwf_use_stk(stk: Val, m: Val) -> Val {
    if stk.is_none() {
        m
    } else {
        let o = head(stk);
        if (!pairp(o)) {
            xa_air_pwf_use_stk(tail(stk), m)
        } else if (al_eq(head(o), sym("var")) && pairp(tail(o))) {
            xa_air_pwf_use_stk(tail(stk), xa_obj_wasm_pp_inc(m, nth(1, o)))
        } else {
            xa_air_pwf_use_stk(xa_append_fast(o, tail(stk)), m)
        }
    }
}

/// Use counts of the instructions `i..n-1` of one block into map `m`.
pub fn xa_air_pwf_use_insts(insts: Val, i: Val, n: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        xa_air_pwf_use_insts(insts, al_wrap((i + 1)), n, xa_air_pwf_use_stk(xa_air_inst_args(xa_air_v_inst_at(insts, i)), m))
    }
}

/// Use counts (instruction and terminator operands) of the blocks `b..nb-1` into map `m`.
pub fn xa_air_pwf_uses(blocks: Val, b: Val, nb: Val, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let m1 = xa_air_pwf_use_insts(insts, 0, xa_air_v_ninsts(insts), m);
        let term = xa_air_blk_term(blk);
        xa_air_pwf_uses(blocks, al_wrap((b + 1)), nb, (if term.is_none() { m1 } else { xa_air_pwf_use_stk(xa_air_term_args(term), m1) }))
    }
}

/// Map every instruction destination of the blocks `b..nb-1` to `(block-index . instruction)`.
pub fn xa_air_pwf_defs(blocks: Val, b: Val, nb: Val, insts: Val, i: Val, m: Val) -> Val {
    if (i < xa_air_v_ninsts(insts)) {
        let ins = xa_air_v_inst_at(insts, i);
        let d = xa_air_pwf_dst(ins);
        xa_air_pwf_defs(blocks, b, nb, insts, al_wrap((i + 1)), (if d.is_none() { m } else { map_put(m, d, cons(al_wrap((b - 1)), ins)) }))
    } else if (b >= nb) {
        m
    } else {
        xa_air_pwf_defs(blocks, al_wrap((b + 1)), nb, xa_air_blk_insts(al_vec_ref(blocks, b)), 0, m)
    }
}

/// Defining instruction of the SSA name in operand `op` when its opcode is `want`, else nil.
pub fn xa_air_pwf_def_of(op: Val, want: Val, defs: Val) -> Val {
    let n = xa_air_pwf_var(op);
    let d = (if n.is_none() { None } else { defs.get(n) });
    if (pairp(d) && (xa_air_pwf_op(tail(d)) == want)) {
        tail(d)
    } else {
        None
    }
}

/// Record every `blk-ref` target named anywhere in operand worklist `stk` as irregular (reached by a transfer this
/// pass does not model, so it never carries a proof).
pub fn xa_air_pwf_irr_stk(stk: Val, blkidx: Val, m: Val) -> Val {
    if stk.is_none() {
        m
    } else {
        let o = head(stk);
        if (!pairp(o)) {
            xa_air_pwf_irr_stk(tail(stk), blkidx, m)
        } else if al_eq(head(o), sym("blk-ref")) {
            let t0 = blkidx.get(xa_air_v_op_arg1(o));
            xa_air_pwf_irr_stk(cons(nth(2, o), tail(stk)), blkidx, (if t0.is_none() { m } else { map_put(m, t0, true) }))
        } else {
            xa_air_pwf_irr_stk(xa_append_fast(o, tail(stk)), blkidx, m)
        }
    }
}

/// Regular `jump`/`br` edges of block `b` as `(target-index arm args)` (arm 0 = jump, 1/2 = br true/false), or nil.
pub fn xa_air_pwf_edges(term: Val, b: Val, blkidx: Val) -> Val {
    let top = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
    let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
    if ((top == "jump") &&
        pairp(targs) &&
        tail(targs).is_none() &&
        al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref"))) {
        vec![vec![blkidx.get(xa_air_v_op_arg1(head(targs))), 0, xa_air_v_op_arg2(head(targs))]]
    } else if ((top == "br") &&
        (xa_list_len(targs) == 3) &&
        al_eq(xa_air_v_op_tag(nth(1, targs)), sym("blk-ref")) &&
        al_eq(xa_air_v_op_tag(nth(2, targs)), sym("blk-ref"))) {
        vec![
            vec![blkidx.get(xa_air_v_op_arg1(nth(1, targs))), 1, xa_air_v_op_arg2(nth(1, targs))],
            vec![blkidx.get(xa_air_v_op_arg1(nth(2, targs))), 2, xa_air_v_op_arg2(nth(2, targs))]
        ]
    } else {
        None
    }
}

/// Add the regular in-edges of block `b` (`edges`) to predecessor map `pm` (target -> list of `(pred arm args)`).
pub fn xa_air_pwf_add_preds(edges: Val, b: Val, pm: Val) -> Val {
    if edges.is_none() {
        pm
    } else {
        let e = head(edges);
        let tg = nth(0, e);
        let old = pm.get(tg);
        xa_air_pwf_add_preds(tail(edges), b, if tg.is_none() {
            pm
        } else {
            map_put(pm, tg, cons(vec![b, nth(1, e), nth(2, e)], (if old.is_none() { None } else { old })))
        })
    }
}

/// Edges of a `switch` terminator `term` as `(target-index arm args)`, one per `sw-arm` and one for the default in
/// operand order (arms 3, 4, ..., so a switch edge is never a site's in-place arm 1), or nil when an operand after the
/// scrutinee is not a `sw-arm` or `blk-ref` of a known block.
pub fn xa_air_pwf_sw_edges(term: Val, blkidx: Val) -> Val {
    if ((!term.is_none()) &&
        (xa_air_term_op(term).to_string() == "switch") &&
        pairp(xa_air_term_args(term))) {
        xa_air_pwf_sw_ops(tail(xa_air_term_args(term)), 3, blkidx, None)
    } else {
        None
    }
}

/// Switch edges of the target operands `ops`, numbered from arm `k` (see xa-air-pwf-sw-edges).
pub fn xa_air_pwf_sw_ops(ops: Val, k: Val, blkidx: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let o = head(ops);
        let r = (if (!pairp(o)) { None } else { (if al_eq(xa_air_v_op_tag(o), sym("blk-ref")) { o } else { (if (al_eq(xa_air_v_op_tag(o), sym("sw-arm")) &&
            pairp(tail(o)) &&
            pairp(tail(tail(o))) &&
            pairp(nth(2, o)) &&
            al_eq(xa_air_v_op_tag(nth(2, o)), sym("blk-ref"))) { nth(2, o) } else { None }) }) });
        let tg = (if r.is_none() { None } else { blkidx.get(xa_air_v_op_arg1(r)) });
        if tg.is_none() {
            None
        } else {
            xa_air_pwf_sw_ops(tail(ops), al_wrap((k + 1)), blkidx, cons(vec![tg, k, xa_air_v_op_arg2(r)], acc))
        }
    }
}

/// True when some in-edge of `es` is a switch edge (arm 3 or more).
pub fn xa_air_pwf_sw_in_p(es: Val) -> Val {
    if es.is_none() {
        None
    } else if (nth(1, head(es)) >= 3) {
        true
    } else {
        xa_air_pwf_sw_in_p(tail(es))
    }
}

/// True when every in-edge of `es` is a switch edge from block `s`.
pub fn xa_air_pwf_one_sw_p(es: Val, s: Val) -> Val {
    if es.is_none() {
        true
    } else if ((nth(0, head(es)) == s) && (nth(1, head(es)) >= 3)) {
        xa_air_pwf_one_sw_p(tail(es), s)
    } else {
        None
    }
}

/// Irregular set `irr` with each block of `ks` (predecessor map `pm`) that a switch edge enters added, unless all its
/// in-edges are switch edges of one block and it has no parameters. Such a target sees only that block's exit state on
/// every in-edge, so its join never makes a flag and the rewrite never has to touch a `switch` terminator.
pub fn xa_air_pwf_sw_irr(ks: Val, pm: Val, blocks: Val, irr: Val) -> Val {
    if ks.is_none() {
        irr
    } else {
        let es = pm.get(head(ks));
        xa_air_pwf_sw_irr(tail(ks), pm, blocks, if (al_truthy(&(xa_air_pwf_sw_in_p(es))) &&
                (!((xa_air_blk_params(al_vec_ref(blocks, head(ks)))).is_none() &&
                    al_truthy(&(xa_air_pwf_one_sw_p(es, nth(0, head(es)))))))) {
            map_put(irr, head(ks), true)
        } else {
            irr
        })
    }
}

/// Predecessor map and irregular-target set of the blocks `b..nb-1`: `(preds . irregular)`. Instruction operands that
/// name blocks (case dispatch, catch entry) and terminators other than `jump`, `br` and `switch` make their targets
/// irregular, and so does a switch edge into a block with parameters or another predecessor (xa-air-pwf-sw-irr).
pub fn xa_air_pwf_cfg(blocks: Val, b: Val, nb: Val, blkidx: Val, pm: Val, irr: Val) -> Val {
    if (b >= nb) {
        cons(pm, xa_air_pwf_sw_irr(map_keys(pm), pm, blocks, irr))
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        let edges = xa_air_pwf_edges(term, b, blkidx);
        let sw = (if (term.is_none() || pairp(edges)) { None } else { xa_air_pwf_sw_edges(term, blkidx) });
        let irr1 = xa_air_pwf_irr_insts(insts, 0, xa_air_v_ninsts(insts), blkidx, irr);
        let irr2 = if (term.is_none() || pairp(edges) || pairp(sw)) {
            irr1
        } else {
            xa_air_pwf_irr_stk(xa_air_term_args(term), blkidx, irr1)
        };
        xa_air_pwf_cfg(blocks, al_wrap((b + 1)), nb, blkidx, xa_air_pwf_add_preds((if pairp(edges) { edges } else { sw }), b, pm), irr2)
    }
}

/// Irregular targets named by the instruction operands `i..n-1` of one block.
pub fn xa_air_pwf_irr_insts(insts: Val, i: Val, n: Val, blkidx: Val, irr: Val) -> Val {
    if (i >= n) {
        irr
    } else {
        xa_air_pwf_irr_insts(insts, al_wrap((i + 1)), n, blkidx, xa_air_pwf_irr_stk(xa_air_inst_args(xa_air_v_inst_at(insts, i)), blkidx, irr))
    }
}

/// The only `(pred arm args)` in-edge of block `b`, else nil.
pub fn xa_air_pwf_sole_pred(preds: Val, b: Val) -> Val {
    let ps = preds.get(b);
    if (pairp(ps) && tail(ps).is_none()) {
        head(ps)
    } else {
        None
    }
}

/// Condition SSA name of block `blk`'s `br` when its true arm and its false arm (to block `fname`) carry no
/// arguments, else nil.
pub fn xa_air_pwf_br_cond(blk: Val, fname: Val) -> Val {
    let term = xa_air_blk_term(blk);
    let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
    if ((!term.is_none()) &&
        (xa_air_term_op(term).to_string() == "br") &&
        (xa_list_len(targs) == 3) &&
        al_eq(xa_air_v_op_tag(nth(1, targs)), sym("blk-ref")) &&
        al_eq(xa_air_v_op_tag(nth(2, targs)), sym("blk-ref")) &&
        (xa_air_v_op_arg2(nth(1, targs))).is_none() &&
        (xa_air_v_op_arg2(nth(2, targs))).is_none() &&
        (xa_air_v_op_arg1(nth(2, targs)) == fname)) {
        xa_air_pwf_var(nth(0, targs))
    } else {
        None
    }
}

/// True when block `blk` ends in the update's `sandbox != 2` check: `br (l.ne (l.tc.load sandbox) 2) _ FAIL`.
pub fn xa_air_pwf_sb_check_p(blk: Val, fname: Val, defs: Val) -> Val {
    let c = xa_air_pwf_br_cond(blk, fname);
    let ne = (if c.is_none() { None } else { xa_air_pwf_def_of(vec![sym("var"), c], "l.ne", defs) });
    let nargs = (if ne.is_none() { None } else { xa_air_inst_args(ne) });
    let ld = if ((xa_list_len(nargs) == 2) && al_truthy(&(xa_air_opt_licm_sink_imm_is_p(nth(1, nargs), 2)))) {
        xa_air_pwf_def_of(nth(0, nargs), "l.tc.load", defs)
    } else {
        None
    };
    let largs = (if ld.is_none() { None } else { xa_air_inst_args(ld) });
    (
        (xa_list_len(largs) == 2) &&
        (
            al_eq(xa_air_v_op_tag(nth(0, largs)), sym("imm-type")) &&
            (
                ((xa_air_v_op_arg1(nth(0, largs))).to_string() == "i64") &&
                (
                    al_eq(xa_air_v_op_tag(nth(1, largs)), sym("imm-sym")) &&
                    ((xa_air_v_op_arg1(nth(1, largs))).to_string() == "sandbox")
                )
            )
        )
    )
}

/// True when block `blk` is one of the two subtag guards on `v` of `xa-air-h2l-emit-subtag-guard`, branching to FAIL
/// otherwise: `which` 'tag is `((l.val.bits v) & 7) == 5`, 'sub is `((l.load i64 v -5) & 248) == want`.
pub fn xa_air_pwf_guard_p(blk: Val, fname: Val, v: Val, which: Val, want: Val, defs: Val) -> Val {
    let c = xa_air_pwf_br_cond(blk, fname);
    let eq_ins = (if c.is_none() { None } else { xa_air_pwf_def_of(vec![sym("var"), c], "l.eq", defs) });
    let eargs = (if eq_ins.is_none() { None } else { xa_air_inst_args(eq_ins) });
    let and_ins = if ((xa_list_len(eargs) == 2) && al_truthy(&(xa_air_opt_licm_sink_imm_is_p(nth(1, eargs), want)))) {
        xa_air_pwf_def_of(nth(0, eargs), "l.and", defs)
    } else {
        None
    };
    let aargs = (if and_ins.is_none() { None } else { xa_air_inst_args(and_ins) });
    let src = if ((xa_list_len(aargs) == 2) &&
            al_truthy(&(xa_air_opt_licm_sink_imm_is_p(nth(1, aargs), (if al_eq(which, sym("tag")) { 7 } else { 248 }))))) {
        xa_air_pwf_def_of(nth(0, aargs), (if al_eq(which, sym("tag")) { "l.val.bits" } else { "l.load" }), defs)
    } else {
        None
    };
    let sargs = (if src.is_none() { None } else { xa_air_inst_args(src) });
    if src.is_none() {
        None
    } else if al_eq(which, sym("tag")) {
        (xa_air_pwf_var(nth(0, sargs)) == v)
    } else {
        if (xa_list_len(sargs) == 3) {
            if (xa_air_pwf_var(nth(1, sargs)) == v) {
                xa_air_opt_licm_sink_imm_is_p(nth(2, sargs), -5)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Container kind of the update whose cold block `blk` calls an inline FBIP routine on `v`, else nil.
pub fn xa_air_pwf_fail_kind(insts: Val, i: Val, n: Val, v: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let args = xa_air_inst_args(ins);
        let k = if (xa_air_pwf_op(ins) == "call.rt") {
            xa_air_pwf_rt_kind(xa_air_v_callee_name(args))
        } else {
            None
        };
        if ((!k.is_none()) && pairp(tail(args)) && (xa_air_pwf_var(nth(1, args)) == v)) {
            k
        } else {
            xa_air_pwf_fail_kind(insts, al_wrap((i + 1)), n, v)
        }
    }
}

/// Pure guard computations the rewrite may skip (it never skips a store, call or trapping op).
pub fn xa_air_pwf_skip_op_p(ins: Val) -> Val {
    let op = xa_air_pwf_op(ins);
    (
        (op == "l.val.bits") ||
        (
            (op == "l.and") ||
            (
                (op == "l.eq") ||
                (
                    (op == "l.ne") ||
                    (
                        (op == "l.load") ||
                        (
                            (op == "l.sub") ||
                            (
                                (op == "h.const") ||
                                ((op == "call.rt") && (xa_air_v_callee_name(xa_air_inst_args(ins)) == "rt_w1d_vec_writable"))
                            )
                        )
                    )
                )
            )
        )
    )
}

/// True when every instruction `i..n-1` of a skipped block is a pure guard computation whose value is used only
/// inside the skipped blocks (`uses` counts the whole function, `lu` the skipped blocks).
pub fn xa_air_pwf_skip_insts_ok_p(insts: Val, i: Val, n: Val, uses: Val, lu: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let d = xa_air_pwf_dst(ins);
        if al_truthy(&(xa_air_pwf_skip_op_p(ins))) {
            if (!d.is_none()) {
                if (uses.get(d) == lu.get(d)) {
                    xa_air_pwf_skip_insts_ok_p(insts, al_wrap((i + 1)), n, uses, lu)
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

/// Use counts restricted to the blocks `bs` (instructions and terminators).
pub fn xa_air_pwf_local_uses(blocks: Val, bs: Val, m: Val) -> Val {
    if bs.is_none() {
        m
    } else {
        let blk = al_vec_ref(blocks, head(bs));
        let insts = xa_air_blk_insts(blk);
        let m1 = xa_air_pwf_use_insts(insts, 0, xa_air_v_ninsts(insts), m);
        xa_air_pwf_local_uses(blocks, tail(bs), xa_air_pwf_use_stk(xa_air_term_args(xa_air_blk_term(blk)), m1))
    }
}

/// True when every block of `bs` passes `xa-air-pwf-skip-insts-ok-p`.
pub fn xa_air_pwf_skip_ok_p(blocks: Val, bs: Val, uses: Val, lu: Val) -> Val {
    if bs.is_none() {
        true
    } else if al_truthy(&({
        let insts = xa_air_blk_insts(al_vec_ref(blocks, head(bs)));
        xa_air_pwf_skip_insts_ok_p(insts, 0, xa_air_v_ninsts(insts), uses, lu)
    })) {
        xa_air_pwf_skip_ok_p(blocks, tail(bs), uses, lu)
    } else {
        None
    }
}

/// Walk back from the probe block W through its subtag guards on `v` (when present) to the block H whose `br` checks
/// `sandbox != 2`: every hop is a sole in-edge on a guard's true arm and every false arm reaches FAIL. Returns the
/// site `(h w p f v kind guards)` when the skipped blocks are clean, else nil.
pub fn xa_air_pwf_site_h(blocks: Val, w: Val, p: Val, f: Val, v: Val, kind: Val, preds: Val, defs: Val, uses: Val) -> Val {
    let fname = xa_air_blk_name(al_vec_ref(blocks, f));
    let e1 = xa_air_pwf_sole_pred(preds, w);
    let x = (if (pairp(e1) && (nth(1, e1) == 1)) { nth(0, e1) } else { None });
    let sub_p = if (!x.is_none()) {
        xa_air_pwf_guard_p(al_vec_ref(blocks, x), fname, v, sym("sub"), xa_air_pwf_subtag(kind), defs)
    } else {
        None
    };
    let e2 = (if al_truthy(&(sub_p)) { xa_air_pwf_sole_pred(preds, x) } else { None });
    let g1 = if (pairp(e2) &&
            (nth(1, e2) == 1) &&
            al_truthy(&(xa_air_pwf_guard_p(al_vec_ref(blocks, nth(0, e2)), fname, v, sym("tag"), 5, defs)))) {
        nth(0, e2)
    } else {
        None
    };
    let e3 = (if g1.is_none() { None } else { xa_air_pwf_sole_pred(preds, g1) });
    let h = (if x.is_none() { None } else { (if (!al_truthy(&(sub_p))) { (if al_truthy(&(xa_air_pwf_sb_check_p(al_vec_ref(blocks, x), fname, defs))) { x } else { None }) } else { (if (pairp(e3) &&
        (nth(1, e3) == 1) &&
        al_truthy(&(xa_air_pwf_sb_check_p(al_vec_ref(blocks, nth(0, e3)), fname, defs)))) { nth(0, e3) } else { None }) }) });
    let guards = (if al_truthy(&(sub_p)) { vec![g1, x] } else { None });
    let skip = cons(w, guards);
    if ((!h.is_none()) &&
        (!(h == w)) &&
        (!(h == p)) &&
        al_truthy(&(xa_air_pwf_skip_ok_p(blocks, skip, uses, xa_air_pwf_local_uses(blocks, skip, HashMap::new()))))) {
        vec![h, w, p, f, v, kind, guards]
    } else {
        None
    }
}

/// Update site whose ownership probe ends block `w`: its last two instructions are `own = rt_w1d_vec_writable(obj)`,
/// `c = own != 0` and its `br c P FAIL` reaches the in-place block P (W its sole predecessor) and the cold FAIL block
/// that calls the update's FBIP routine on the same container. Returns the site record, else nil.
pub fn xa_air_pwf_site(blocks: Val, w: Val, preds: Val, defs: Val, uses: Val, blkidx: Val) -> Val {
    let blk = al_vec_ref(blocks, w);
    let insts = xa_air_blk_insts(blk);
    let ni = xa_air_v_ninsts(insts);
    let term = xa_air_blk_term(blk);
    let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
    let br_p = (
        (ni >= 2) &&
        (
            (xa_air_term_op(term).to_string() == "br") &&
            (
                (xa_list_len(targs) == 3) &&
                (
                    al_eq(xa_air_v_op_tag(nth(1, targs)), sym("blk-ref")) &&
                    al_eq(xa_air_v_op_tag(nth(2, targs)), sym("blk-ref"))
                )
            )
        )
    );
    let own_ins = (if al_truthy(&(br_p)) { xa_air_v_inst_at(insts, al_wrap((ni - 2))) } else { None });
    let tst_ins = (if al_truthy(&(br_p)) { xa_air_v_inst_at(insts, al_wrap((ni - 1))) } else { None });
    let oargs = (if al_truthy(&(br_p)) { xa_air_inst_args(own_ins) } else { None });
    let targs2 = (if al_truthy(&(br_p)) { xa_air_inst_args(tst_ins) } else { None });
    let probe_p = if al_truthy(&(br_p)) {
        if (xa_air_pwf_op(own_ins) == "call.rt") {
            if (xa_list_len(oargs) == 2) {
                if (xa_air_v_callee_name(oargs) == "rt_w1d_vec_writable") {
                    if (xa_air_pwf_op(tst_ins) == "l.ne") {
                        if (xa_list_len(targs2) == 2) {
                            if (xa_air_pwf_var(nth(0, targs2)) == xa_air_pwf_dst(own_ins)) {
                                if al_truthy(&(xa_air_opt_licm_sink_imm_is_p(nth(1, targs2), 0))) {
                                    (xa_air_pwf_var(nth(0, targs)) == xa_air_pwf_dst(tst_ins))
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
    let sub_ins = (if al_truthy(&(probe_p)) { xa_air_pwf_def_of(nth(1, oargs), "l.sub", defs) } else { None });
    let sargs = (if sub_ins.is_none() { None } else { xa_air_inst_args(sub_ins) });
    let vb_ins = if ((xa_list_len(sargs) == 2) && al_truthy(&(xa_air_opt_licm_sink_imm_is_p(nth(1, sargs), 5)))) {
        xa_air_pwf_def_of(nth(0, sargs), "l.val.bits", defs)
    } else {
        None
    };
    let v = (if vb_ins.is_none() { None } else { xa_air_pwf_var(head(xa_air_inst_args(vb_ins))) });
    let p = (if v.is_none() { None } else { blkidx.get(xa_air_v_op_arg1(nth(1, targs))) });
    let f = (if v.is_none() { None } else { blkidx.get(xa_air_v_op_arg1(nth(2, targs))) });
    let fins = (if f.is_none() { None } else { xa_air_blk_insts(al_vec_ref(blocks, f)) });
    let kind = (if f.is_none() { None } else { xa_air_pwf_fail_kind(fins, 0, xa_air_v_ninsts(fins), v) });
    let pe = (if kind.is_none() { None } else { xa_air_pwf_sole_pred(preds, p) });
    if (pairp(pe) &&
        (nth(0, pe) == w) &&
        (!(p == f)) &&
        (xa_air_v_op_arg2(nth(1, targs))).is_none() &&
        (xa_air_v_op_arg2(nth(2, targs))).is_none() &&
        (xa_air_blk_params(al_vec_ref(blocks, p))).is_none()) {
        xa_air_pwf_site_h(blocks, w, p, f, v, kind, preds, defs, uses)
    } else {
        None
    }
}

/// Update sites of the blocks `b..nb-1` (see `xa-air-pwf-site`).
pub fn xa_air_pwf_sites(blocks: Val, b: Val, nb: Val, preds: Val, defs: Val, uses: Val, blkidx: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let s = xa_air_pwf_site(blocks, b, preds, defs, uses, blkidx);
        xa_air_pwf_sites(blocks, al_wrap((b + 1)), nb, preds, defs, uses, blkidx, (if s.is_none() { acc } else { cons(s, acc) }))
    }
}

/// True when some block of `b..nb-1` ends with an ownership probe and its test (the cheap pre-screen).
pub fn xa_air_pwf_any_probe_p(blocks: Val, b: Val, nb: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        let n = xa_air_v_ninsts(insts);
        let ins = (if (n >= 2) { xa_air_v_inst_at(insts, al_wrap((n - 2))) } else { None });
        if ((!ins.is_none()) &&
            (xa_air_pwf_op(ins) == "call.rt") &&
            (xa_air_v_callee_name(xa_air_inst_args(ins)) == "rt_w1d_vec_writable")) {
            true
        } else {
            xa_air_pwf_any_probe_p(blocks, al_wrap((b + 1)), nb)
        }
    }
}

/// True when instruction `ins` keeps every proof: an allowlisted op, an inline TC-window probe, or a direct
/// call to a strictly read-only zero-store zero-alloc leaf function in `ro-fns` (which cannot alter sandbox,
/// arena depth, GC state, or any object header/address).
pub fn xa_air_pwf_safe_inst_ro_p(ins: Val, ro_fns: Val) -> Val {
    let op = xa_air_pwf_op(ins);
    if ((op == "call") && (!ro_fns.is_none())) {
        let args = xa_air_inst_args(ins);
        (
            pairp(args) &&
            (
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
                ro_fns.contains_key(xa_air_v_op_arg1(head(args)).to_string())
            )
        )
    } else {
        xa_air_pwf_safe_inst_p(ins)
    }
}

/// Collect module functions that are transitively strictly read-only zero-store zero-alloc (`ro-fns`).
pub fn xa_air_pwf_ro_fns(fns: Val, acc: Val) -> Val {
    let _ = acc;
    xa_air_pwf_ro_fns_gfp(fns)
}

/// Exit proofs of a block from its entry proofs: any instruction outside the allowlist drops them all (proofs are only
/// ever added on edges, so the walk can stop there), and an allowlisted one drops any proof of the name it defines.
pub fn xa_air_pwf_xfer(insts: Val, i: Val, n: Val, st: Val, ro_fns: Val) -> Val {
    if (i >= n) {
        st
    } else if al_truthy(&(xa_air_pwf_safe_inst_ro_p(xa_air_v_inst_at(insts, i), ro_fns))) {
        xa_air_pwf_xfer(insts, al_wrap((i + 1)), n, xa_air_pwf_kill(st, xa_air_pwf_dst(xa_air_v_inst_at(insts, i))), ro_fns)
    } else {
        HashMap::new()
    }
}

/// Proofs `st` without any proof of the SSA name `k` (a name being bound anew).
pub fn xa_air_pwf_kill(st: Val, k: Val) -> Val {
    if ((!k.is_none()) && st.contains_key(k)) {
        map_del(st, k)
    } else {
        st
    }
}

/// Proofs on the in-edge `(pred arm args)`: the predecessor's exit proofs, plus the site container proven of its kind
/// on the in-place (true) arm of a site's probe block.
pub fn xa_air_pwf_edge_st(e: Val, exits: Val, wsite: Val) -> Val {
    let p = nth(0, e);
    let st = exits.get(p);
    let site = wsite.get(p);
    if st.is_none() {
        HashMap::new()
    } else if (pairp(site) && (nth(1, e) == 1)) {
        map_put(st, nth(4, site), cons(nth(5, site), true))
    } else {
        st
    }
}

/// Edge states of the in-edges `es`, in order.
pub fn xa_air_pwf_edge_sts(es: Val, exits: Val, wsite: Val, acc: Val) -> Val {
    if es.is_none() {
        reverse(acc)
    } else {
        xa_air_pwf_edge_sts(tail(es), exits, wsite, cons(xa_air_pwf_edge_st(head(es), exits, wsite), acc))
    }
}

/// True when every edge state of `sts` maps key `k` to proof `pv`.
pub fn xa_air_pwf_all_same_p(sts: Val, k: Val, pv: Val) -> Val {
    if sts.is_none() {
        true
    } else if (head(sts).get(k) == pv) {
        xa_air_pwf_all_same_p(tail(sts), k, pv)
    } else {
        None
    }
}

/// Keys of `ks` whose proof in `st0` is identical in every other edge state `sts`, added to `acc`.
pub fn xa_air_pwf_meet_keys(ks: Val, st0: Val, sts: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        xa_air_pwf_meet_keys(tail(ks), st0, sts, if al_truthy(&(xa_air_pwf_all_same_p(sts, k, st0.get(k)))) {
            map_put(acc, k, st0.get(k))
        } else {
            acc
        })
    }
}

/// Proof on in-edge `e` (edge state `st`) of the join value `j`: argument `j` of the edge for a parameter index (only
/// `var` arguments carry one), the value itself for an SSA name that flows into the join unchanged.
pub fn xa_air_pwf_arg_proof(e: Val, j: Val, st: Val) -> Val {
    if stringp(j) {
        st.get(j)
    } else {
        let a = nth(j, nth(2, e));
        if al_eq(xa_air_v_op_tag(a), sym("var")) {
            st.get(xa_air_v_op_arg1(a))
        } else {
            None
        }
    }
}

/// Mode of a join value (`xa-air-pwf-arg-proof`) from its per-edge proofs: `(yes kind)` when proven of one kind on every edge,
/// `(flag kind)` when proven or flagged of one kind on some edges, else nil.
pub fn xa_air_pwf_param_mode(es: Val, sts: Val, j: Val, kind: Val, all_yes: Val, any: Val) -> Val {
    if es.is_none() {
        if (al_truthy(&(any)) && al_truthy(&(all_yes))) {
            vec![sym("yes"), kind]
        } else if al_truthy(&(any)) {
            vec![sym("flag"), kind]
        } else {
            None
        }
    } else {
        let pf = xa_air_pwf_arg_proof(head(es), j, head(sts));
        if pf.is_none() {
            xa_air_pwf_param_mode(tail(es), tail(sts), j, kind, None, any)
        } else if (al_truthy(&(any)) && (!(al_eq(head(pf), kind)))) {
            None
        } else {
            xa_air_pwf_param_mode(tail(es), tail(sts), j, head(pf), (if al_truthy(&(all_yes)) { al_eq(tail(pf), true) } else { None }), true)
        }
    }
}

/// Edge arguments `((edge-key . operand) ...)` of a new flag for join value `j` of kind `kind`: 1 when the edge proves
/// the container, the incoming flag when it flags it, else 0.
pub fn xa_air_pwf_flag_args(es: Val, sts: Val, j: Val, kind: Val, acc: Val) -> Val {
    if es.is_none() {
        acc
    } else {
        let e = head(es);
        let pf = xa_air_pwf_arg_proof(e, j, head(sts));
        let op = (if (pf.is_none() || (!(al_eq(head(pf), kind)))) { vec![sym("imm-i"), 0] } else { (if al_eq(tail(pf), true) { vec![sym("imm-i"), 1] } else { vec![sym("var"), tail(pf)] }) });
        xa_air_pwf_flag_args(tail(es), tail(sts), j, kind, cons(cons(xa_air_pwf_ekey(nth(0, e), nth(1, e)), op), acc))
    }
}

/// Edge key of arm `arm` (0 jump, 1/2 br true/false) of block `p`.
pub fn xa_air_pwf_ekey(p: Val, arm: Val) -> Val {
    concat(p.to_string(), concat(":", arm.to_string()))
}

/// Fresh name `pfx<n>` unused by the function's value table and block index; `fl` is `(n flags valtbl blkidx memo)`.
/// Returns `(name . fl)`.
pub fn xa_air_pwf_fresh(pfx: Val, fl: Val) -> Val {
    let nm = concat(pfx, (nth(0, fl)).to_string());
    let fl1 = cons(al_wrap((nth(0, fl) + 1)), tail(fl));
    if ((!(((nth(2, fl)).get(nm)).is_none())) || (!(((nth(3, fl)).get(nm)).is_none()))) {
        xa_air_pwf_fresh(pfx, fl1)
    } else {
        cons(nm, fl1)
    }
}

/// Mode `mode` of a join value at a cycle header (`hdr`), where every proof becomes a flag: `(yes kind)` turns into
/// `(flag kind)`, so xa-air-pwf-uncarry-fn can always revoke it.
pub fn xa_air_pwf_hdr_mode(mode: Val, hdr: Val) -> Val {
    if (al_truthy(&(hdr)) && pairp(mode) && al_eq(head(mode), sym("yes"))) {
        vec![sym("flag"), nth(1, mode)]
    } else {
        mode
    }
}

/// Proofs of the parameters `params` (from index `j`) of join `b` added to `st`, creating flags as needed: `(st . fl)`.
/// A parameter without a proof on every edge loses any proof of its name (it is bound anew here).
pub fn xa_air_pwf_join_params(b: Val, params: Val, j: Val, es: Val, sts: Val, st: Val, fl: Val, hdr: Val) -> Val {
    if params.is_none() {
        cons(st, fl)
    } else {
        let q = head(params);
        let mode = if (xa_air_v_param_type(q).to_string() == "val") {
            xa_air_pwf_hdr_mode(xa_air_pwf_param_mode(es, sts, j, None, true, None), hdr)
        } else {
            None
        };
        if mode.is_none() {
            xa_air_pwf_join_params(b, tail(params), al_wrap((j + 1)), es, sts, xa_air_pwf_kill(st, xa_air_v_param_name(q)), fl, hdr)
        } else if al_eq(head(mode), sym("yes")) {
            xa_air_pwf_join_params(b, tail(params), al_wrap((j + 1)), es, sts, map_put(st, xa_air_v_param_name(q), cons(nth(1, mode), true)), fl, hdr)
        } else {
            let nf = xa_air_pwf_new_flag(b, j, mode, es, sts, fl);
            xa_air_pwf_join_params(b, tail(params), al_wrap((j + 1)), es, sts, map_put(st, xa_air_v_param_name(q), cons(nth(1, mode), head(nf))), tail(nf), hdr)
        }
    }
}

/// New flag for join value `j` (parameter index or SSA name) of block `b` in mode `mode`: `(name . fl)`. The name is
/// memoized by block and join value, so both walks name the flag of one join alike.
pub fn xa_air_pwf_new_flag(b: Val, j: Val, mode: Val, es: Val, sts: Val, fl: Val) -> Val {
    let key = concat(b.to_string(), (if stringp(j) { concat(" v", j) } else { concat(" p", j.to_string()) }));
    let old = (nth(4, fl)).get(key);
    let nr = (if old.is_none() { xa_air_pwf_fresh("pwf_", fl) } else { cons(old, fl) });
    let fl1 = tail(nr);
    let rec = vec![head(nr), b, nth(1, mode), xa_air_pwf_flag_args(es, sts, j, nth(1, mode), None)];
    cons(
        head(nr),
        vec![
            nth(0, fl1),
            cons(rec, nth(1, fl1)),
            nth(2, fl1),
            nth(3, fl1),
            map_put(nth(4, fl1), key, head(nr))
        ]
    )
}

/// Proofs of the values `ks` that reach join `b` unchanged but with differing proofs on its edges (any proof at a
/// cycle header `hdr`), added to `st`: a value proven or flagged with one kind on some edges gets a fresh flag.
/// Returns `(st . fl)`.
pub fn xa_air_pwf_join_vals(b: Val, ks: Val, es: Val, sts: Val, st: Val, fl: Val, hdr: Val) -> Val {
    if ks.is_none() {
        cons(st, fl)
    } else {
        let mode = xa_air_pwf_hdr_mode(xa_air_pwf_param_mode(es, sts, head(ks), None, true, None), hdr);
        if (pairp(mode) && al_eq(head(mode), sym("flag"))) {
            let nf = xa_air_pwf_new_flag(b, head(ks), mode, es, sts, fl);
            xa_air_pwf_join_vals(b, tail(ks), es, sts, map_put(st, head(ks), cons(nth(1, mode), head(nf))), tail(nf), hdr)
        } else {
            xa_air_pwf_join_vals(b, tail(ks), es, sts, st, fl, hdr)
        }
    }
}

/// Keys of the edge states `sts` missing from `base` (the values whose proofs differ between the edges).
pub fn xa_air_pwf_cand_keys(sts: Val, base: Val, acc: Val) -> Val {
    if sts.is_none() {
        acc
    } else {
        xa_air_pwf_cand_keys(tail(sts), base, xa_air_opt_licm_optional_loop(map_keys(head(sts)), base, acc))
    }
}

/// Entry proofs of the non-barrier join `b` (in-edges `es`) and the flags it creates: `(st . fl)`. A value proven
/// identically on every edge keeps its proof; one proven or flagged on only some edges, and every container
/// parameter with a proof on some edge, gets a flag instead. At a cycle header (`hdr`, the second walk's dominance
/// data) every proof is a flag, since a back edge's state is the first walk's exit state of its source block, and only
/// a value defined in a block that strictly dominates `b` keeps one: a parameter of `b` is bound anew by each edge and
/// a value defined inside the cycle is defined anew on each trip, so their back-edge proofs describe stale values.
pub fn xa_air_pwf_join(b: Val, params: Val, es: Val, exits: Val, wsite: Val, fl: Val, hdr: Val) -> Val {
    let sts = xa_air_pwf_edge_sts(es, exits, wsite, None);
    let st0 = head(sts);
    let base = if al_truthy(&(hdr)) {
        HashMap::new()
    } else {
        xa_air_pwf_meet_keys(map_keys(st0), st0, tail(sts), HashMap::new())
    };
    let ks = map_keys(xa_air_pwf_cand_keys(sts, base, HashMap::new()));
    let vr = xa_air_pwf_join_vals(b, (if al_truthy(&(hdr)) { xa_air_pwf_outer_keys(ks, b, hdr, None) } else { ks }), es, sts, base, fl, hdr);
    xa_air_pwf_join_params(b, params, 0, es, sts, head(vr), tail(vr), hdr)
}

/// The names of `ks` defined in a block that strictly dominates block `b` (`dom` = `(def-blocks . idom)`), consed onto
/// `acc`.
pub fn xa_air_pwf_outer_keys(ks: Val, b: Val, dom: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else if al_truthy(&({
        let db = head(dom).get(head(ks));
        if (!db.is_none()) {
            (if (!(db == b)) { xa_air_v_dom_p(db, b, tail(dom)) } else { None })
        } else {
            None
        }
    })) {
        xa_air_pwf_outer_keys(tail(ks), b, dom, cons(head(ks), acc))
    } else {
        xa_air_pwf_outer_keys(tail(ks), b, dom, acc)
    }
}

/// Map from every SSA name of the blocks `b..nb-1` (block parameters and instruction destinations) to its block.
pub fn xa_air_pwf_def_blks(blocks: Val, b: Val, nb: Val, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let blk = al_vec_ref(blocks, b);
        xa_air_pwf_def_blks(blocks, al_wrap((b + 1)), nb, xa_air_pwf_def_insts(xa_air_blk_insts(blk), 0, b, xa_air_opt_jt_params_put(xa_air_blk_params(blk), b, m)))
    }
}

/// Map `m` with the destination of each instruction of `insts` (from index `i`) mapped to block `b`.
pub fn xa_air_pwf_def_insts(insts: Val, i: Val, b: Val, m: Val) -> Val {
    if (i >= xa_air_v_ninsts(insts)) {
        m
    } else {
        let d = xa_air_pwf_dst(xa_air_v_inst_at(insts, i));
        xa_air_pwf_def_insts(insts, al_wrap((i + 1)), b, (if d.is_none() { m } else { map_put(m, d, b) }))
    }
}

/// Map from block index to the list of its predecessor blocks, from the in-edge map `preds` over the blocks `ks`.
pub fn xa_air_pwf_pred_blks(ks: Val, preds: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        xa_air_pwf_pred_blks(tail(ks), preds, map_put(m, head(ks), xa_ffi_cstr_uc_lbls(preds.get(head(ks)), None)))
    }
}

/// Dominance data of the second walk: `(def-blocks . idom)` over the reverse post-order `rr` (`(rpo . ranks)`).
pub fn xa_air_pwf_dom_info(rr: Val, blocks: Val, nb: Val, preds: Val) -> Val {
    cons(
        xa_air_pwf_def_blks(blocks, 0, nb, HashMap::new()),
        xa_air_v_compute_idom_loop(
            head(rr),
            xa_air_pwf_pred_blks(map_keys(preds), preds, HashMap::new()),
            map_put(HashMap::new(), 0, 0),
            xa_air_opt_rn_map(head(rr), tail(rr))
        )
    )
}

/// True when some in-edge of `es` comes from a block that is unreachable or not strictly earlier in reverse
/// post-order than the block of rank `rb` (a retreating edge into a cycle header).
pub fn xa_air_pwf_retreat_p(es: Val, rb: Val, rn: Val) -> Val {
    if es.is_none() {
        None
    } else if al_truthy(&({
        let rp = xa_air_opt_rn_get(rn, nth(0, head(es)));
        (rp.is_none() || (rb.is_none() || (rp >= rb)))
    })) {
        true
    } else {
        xa_air_pwf_retreat_p(tail(es), rb, rn)
    }
}

/// True when some in-edge of `es` comes from a block with no reverse post-order rank (unreachable from the entry).
pub fn xa_air_pwf_unreach_p(es: Val, rn: Val) -> Val {
    if es.is_none() {
        None
    } else if (xa_air_opt_rn_get(rn, nth(0, head(es)))).is_none() {
        true
    } else {
        xa_air_pwf_unreach_p(tail(es), rn)
    }
}

/// Barrier blocks start with no proofs: the entry, exception handlers, targets of unmodelled transfers and blocks
/// with an unreachable predecessor (cycle headers only in the first walk, see xa-air-pwf-walk).
pub fn xa_air_pwf_barrier_p(b: Val, blk: Val, es: Val, irr: Val, rn: Val) -> Val {
    if (b == 0) {
        true
    } else {
        if es.is_none() {
            true
        } else {
            if irr.contains_key(b) {
                true
            } else {
                al_or(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"), || xa_air_pwf_unreach_p(es, rn))
            }
        }
    }
}

/// Count of GPR-class header parameters in `ps` (excluding FP/SIMD parameters `f64`/`f32`/`(vec ...)`).
// local
fn xa_air_pwf_gp_cnt(ps: Val, n: i64) -> i64 {
    if ps.is_none() {
        n
    } else {
        let ty = xa_air_v_param_type(head(ps));
        xa_air_pwf_gp_cnt(tail(ps), if (pairp(ty) || (ty.to_string() == "f64") || (ty.to_string() == "f32")) {
            n
        } else {
            al_wrap((n + 1))
        })
    }
}

/// True when parameter list `ps` carries at least one packed-vector container (`u8/i32/i64/f64/f32-vec`).
// local
fn xa_air_pwf_has_pvec_p(ps: Val) -> Val {
    if ps.is_none() {
        None
    } else if al_truthy(&({
        let p = head(ps);
        (if pairp(tail(tail(p))) { xa_air_opt_licm_pvec_kind_p(nth(2, p)) } else { None })
    })) {
        true
    } else {
        xa_air_pwf_has_pvec_p(tail(ps))
    }
}

/// True when the second/third walks may carry proofs into cycle header `blk` (block `b`): up to 6 total params, or
/// outside writable-versioned pairs up to 9 GPR params (up to 12 GPR params for packed-vector loops), or a header of
/// `ev` (xa-air-pwf-every-hdrs: an update runs on every trip). Keeps 10+ GPR rare-flush strbuf encoders spill-free
/// while hoisting writability checks out of wide packed-vector fill/encode loops even with non-writing back-edges.
pub fn xa_air_pwf_carry_ok_p(blk: Val, b: Val, es: Val, blocks: Val, ev: Val) -> Val {
    let ps = xa_air_blk_params(blk);
    let np = xa_list_len(ps);
    if (np <= 6) {
        true
    } else if ev.contains_key(b) {
        true
    } else if al_truthy(&(xa_air_pwf_versioned_p(blk, es, blocks))) {
        None
    } else {
        let ngp = xa_air_pwf_gp_cnt(ps, 0);
        (if (ngp <= 9) { true } else { (if (ngp <= 12) { xa_air_pwf_has_pvec_p(ps) } else { None }) })
    }
}

/// Source blocks of the retreating in-edges of `es` into the block of rank `rb` (its latches), consed onto `acc`.
pub fn xa_air_pwf_latches(es: Val, rb: Val, rn: Val, acc: Val) -> Val {
    if es.is_none() {
        acc
    } else {
        let rp = xa_air_opt_rn_get(rn, nth(0, head(es)));
        xa_air_pwf_latches(tail(es), rb, rn, (if (rp.is_none() || rb.is_none() || (rp >= rb)) { cons(nth(0, head(es)), acc) } else { acc }))
    }
}

/// Successor map (block -> list) of the modelled edges of the predecessor map `preds` over its target blocks `ks`.
pub fn xa_air_pwf_succ_map(ks: Val, preds: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        xa_air_pwf_succ_map(tail(ks), preds, xa_air_pwf_succ_add(preds.get(head(ks)), head(ks), m))
    }
}

/// Map `m` with block `tg` added to the successor list of the source of each in-edge of `es`.
pub fn xa_air_pwf_succ_add(es: Val, tg: Val, m: Val) -> Val {
    if es.is_none() {
        m
    } else {
        let old = m.get(nth(0, head(es)));
        xa_air_pwf_succ_add(tail(es), tg, map_put(m, nth(0, head(es)), cons(tg, (if old.is_none() { None } else { old }))))
    }
}

/// True when a walk over `succ` from the worklist `wl` reaches a latch of the set `ls` without passing a site check
/// block of the set `hs` or the header `b`: some trip of `b`'s cycle then runs no update. `seen` holds visited blocks.
pub fn xa_air_pwf_avoid_p(wl: Val, b: Val, hs: Val, ls: Val, succ: Val, seen: Val) -> Val {
    if wl.is_none() {
        None
    } else {
        let x = head(wl);
        if (hs.contains_key(x) || seen.contains_key(x)) {
            xa_air_pwf_avoid_p(tail(wl), b, hs, ls, succ, seen)
        } else if ls.contains_key(x) {
            true
        } else if (x == b) {
            xa_air_pwf_avoid_p(tail(wl), b, hs, ls, succ, seen)
        } else {
            xa_air_pwf_avoid_p(xa_rev_prepend(succ.get(x), tail(wl)), b, hs, ls, succ, map_put(seen, x, true))
        }
    }
}

/// True when some in-edge of `es` comes from a writable-versioning dispatch block (`lv-wdisp`).
pub fn xa_air_pwf_disp_in_p(es: Val, blocks: Val) -> Val {
    if es.is_none() {
        None
    } else if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, nth(0, head(es)))), "lv-wdisp"))) {
        true
    } else {
        xa_air_pwf_disp_in_p(tail(es), blocks)
    }
}

/// True when cycle header `blk` (in-edges `es`) heads a loop of a writable-versioned pair (xa-air-opt-loop-bce-apply):
/// the forced fast clone (`lv-wfh`) or the original loop its `lv-wdisp` dispatch falls back to. The clone runs without
/// checks, and a flag carried by the rarely run original only adds register pressure to the function it shares.
pub fn xa_air_pwf_versioned_p(blk: Val, es: Val, blocks: Val) -> Val {
    al_or(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "lv-wfh"), || xa_air_pwf_disp_in_p(es, blocks))
}

/// Set of the cycle headers of `rpo` with more than six parameters, outside writable-versioned pairs, whose every trip
/// runs an update site's checks (no path from the header to a latch avoids the check blocks `hs`, xa-air-pwf-avoid-p),
/// added to `acc`.
pub fn xa_air_pwf_every_hdrs(rpo: Val, blocks: Val, preds: Val, rn: Val, hs: Val, succ: Val, acc: Val) -> Val {
    if rpo.is_none() {
        acc
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let es = preds.get(b);
        let rb = xa_air_opt_rn_get(rn, b);
        xa_air_pwf_every_hdrs(tail(rpo), blocks, preds, rn, hs, succ, if ((xa_list_len(xa_air_blk_params(blk)) > 6) &&
                pairp(es) &&
                al_truthy(&(xa_air_pwf_retreat_p(es, rb, rn))) &&
                (!(al_truthy(&(xa_air_pwf_versioned_p(blk, es, blocks))))) &&
                (hs.contains_key(b) ||
                    (!(al_truthy(&(xa_air_pwf_avoid_p(succ.get(b), b, hs, xa_obj_x64_str_set(xa_air_pwf_latches(es, rb, rn, None), HashMap::new()), succ, HashMap::new()))))))) {
            map_put(acc, b, true)
        } else {
            acc
        })
    }
}

/// Forward proof walk over the blocks of `rpo` (reverse post-order): `(exits fl hdrs)`, `exits` mapping each walked
/// block to the proofs at the end of its instructions and `hdrs` the cycle headers that may carry proofs. The first
/// walk (`pass2` nil) starts every cycle header empty; the second (`pass2` its dominance data, see
/// xa-air-pwf-dom-info) joins those of `hdrs` (xa-air-pwf-carry-ok-p over the wide headers `ev`), with the first walk's
/// exits seeded into `exits` (every block's own entry is rewritten before a later block reads it, so only back edges see
/// a seeded state).
pub fn xa_air_pwf_walk(rpo: Val, blocks: Val, preds: Val, irr: Val, rn: Val, wsite: Val, exits: Val, fl: Val, pass2: Val, hdrs: Val, ev: Val, ro_fns: Val) -> Val {
    if rpo.is_none() {
        vec![exits, fl, hdrs]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let es = preds.get(b);
        let hard = xa_air_pwf_barrier_p(b, blk, es, irr, rn);
        let cyc = if (!al_truthy(&(hard))) {
            xa_air_pwf_retreat_p(es, xa_air_opt_rn_get(rn, b), rn)
        } else {
            None
        };
        let carry = (if al_truthy(&(cyc)) { xa_air_pwf_carry_ok_p(blk, b, es, blocks, ev) } else { None });
        let jr = if (al_truthy(&(hard)) || (al_truthy(&(cyc)) && (!(al_truthy(&(pass2)) && al_truthy(&(carry)))))) {
            cons(HashMap::new(), fl)
        } else {
            xa_air_pwf_join(b, xa_air_blk_params(blk), es, exits, wsite, fl, (if al_truthy(&(cyc)) { pass2 } else { None }))
        };
        let insts = xa_air_blk_insts(blk);
        let st = xa_air_pwf_xfer(insts, 0, xa_air_v_ninsts(insts), head(jr), ro_fns);
        xa_air_pwf_walk(tail(rpo), blocks, preds, irr, rn, wsite, map_put(exits, b, st), tail(jr), pass2, (if al_truthy(&(carry)) { map_put(hdrs, b, true) } else { hdrs }), ev, ro_fns)
    }
}

/// Rewrite decisions `(site . proof)` of the sites whose container is proven of the site's kind at the end of their
/// check block H: proof t (H's checks are redundant) or the flag that proves it.
pub fn xa_air_pwf_decide(sites: Val, exits: Val, acc: Val) -> Val {
    if sites.is_none() {
        acc
    } else {
        let s = head(sites);
        let st = exits.get(nth(0, s));
        let pf = (if st.is_none() { None } else { st.get(nth(4, s)) });
        xa_air_pwf_decide(tail(sites), exits, (if (pairp(pf) && al_eq(head(pf), nth(5, s))) { cons(cons(s, tail(pf)), acc) } else { acc }))
    }
}

/// Map from probe block index to its site.
pub fn xa_air_pwf_wsite(sites: Val, m: Val) -> Val {
    if sites.is_none() {
        m
    } else {
        xa_air_pwf_wsite(tail(sites), map_put(m, nth(1, head(sites)), head(sites)))
    }
}

/// Flag names the decisions test, consed onto `acc`.
pub fn xa_air_pwf_dec_flags(decs: Val, acc: Val) -> Val {
    if decs.is_none() {
        acc
    } else if stringp(tail(head(decs))) {
        xa_air_pwf_dec_flags(tail(decs), cons(tail(head(decs)), acc))
    } else {
        xa_air_pwf_dec_flags(tail(decs), acc)
    }
}

/// Incoming flags forwarded by the edge arguments `args`, consed onto `acc`.
pub fn xa_air_pwf_arg_flags(args: Val, acc: Val) -> Val {
    if args.is_none() {
        acc
    } else {
        let o = tail(head(args));
        xa_air_pwf_arg_flags(tail(args), (if al_eq(xa_air_v_op_tag(o), sym("var")) { cons(xa_air_v_op_arg1(o), acc) } else { acc }))
    }
}

/// Close the flags of `work` over the incoming flags their edge arguments forward: map name -> t.
pub fn xa_air_pwf_need(work: Val, fm: Val, need: Val) -> Val {
    if work.is_none() {
        need
    } else if need.contains_key(head(work)) {
        xa_air_pwf_need(tail(work), fm, need)
    } else {
        xa_air_pwf_need(xa_air_pwf_arg_flags(nth(3, fm.get(head(work))), tail(work)), fm, map_put(need, head(work), true))
    }
}

/// Needed flag records grouped by their join block: map block -> records (one fixed order for params and arguments).
pub fn xa_air_pwf_bflags(recs: Val, need: Val, m: Val) -> Val {
    if recs.is_none() {
        m
    } else if need.contains_key(nth(0, head(recs))) {
        let r = head(recs);
        let old = m.get(nth(1, r));
        xa_air_pwf_bflags(tail(recs), need, map_put(m, nth(1, r), cons(r, (if old.is_none() { None } else { old }))))
    } else {
        xa_air_pwf_bflags(tail(recs), need, m)
    }
}

/// Flag arguments of the records `recs` on the edge `key` (0 when the edge was not recorded).
pub fn xa_air_pwf_rec_args(recs: Val, key: Val, acc: Val) -> Val {
    if recs.is_none() {
        reverse(acc)
    } else {
        let a = xa_air_h2l_trap_find(key, nth(3, head(recs)));
        xa_air_pwf_rec_args(tail(recs), key, cons((if a.is_none() { vec![sym("imm-i"), 0] } else { tail(a) }), acc))
    }
}

/// Block reference `ref` (arm `arm` of block `p`) with the flag arguments of its target appended.
pub fn xa_air_pwf_ref_args(ref_: Val, p: Val, arm: Val, blkidx: Val, bflags: Val) -> Val {
    let tg = blkidx.get(xa_air_v_op_arg1(ref_));
    let recs = (if tg.is_none() { None } else { bflags.get(tg) });
    if recs.is_none() {
        ref_
    } else {
        vec![
            sym("blk-ref"),
            xa_air_v_op_arg1(ref_),
            xa_append_fast(xa_air_v_op_arg2(ref_), xa_air_pwf_rec_args(recs, xa_air_pwf_ekey(p, arm), None))
        ]
    }
}

/// Block `p` with flag arguments on its `jump`/`br` edges and flag parameters for its own needed flags. A cycle
/// header of the second walk (`hdrs`) also names each of its flags in a `pwfc-<flag>` attribute for
/// xa-air-pwf-uncarry-fn.
pub fn xa_air_pwf_rw_block(blk: Val, p: Val, blkidx: Val, bflags: Val, hdrs: Val) -> Val {
    let term = xa_air_blk_term(blk);
    let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
    let top = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
    let reg_p = pairp(xa_air_pwf_edges(term, p, blkidx));
    let nargs = (if (!al_truthy(&(reg_p))) { targs } else { (if (top == "jump") { vec![xa_air_pwf_ref_args(head(targs), p, 0, blkidx, bflags)] } else { vec![
        head(targs),
        xa_air_pwf_ref_args(nth(1, targs), p, 1, blkidx, bflags),
        xa_air_pwf_ref_args(nth(2, targs), p, 2, blkidx, bflags)
    ] }) });
    let recs = bflags.get(p);
    let params = if recs.is_none() {
        xa_air_blk_params(blk)
    } else {
        xa_append_fast(xa_air_blk_params(blk), xa_air_pwf_flag_params(recs, None))
    };
    if (recs.is_none() && (nargs == targs)) {
        blk
    } else {
        xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            params,
            xa_air_blk_insts(blk),
            if al_truthy(&(reg_p)) {
                xa_air_mk_term(xa_air_term_op(term), nargs, xa_air_term_src(term), xa_air_term_attrs(term))
            } else {
                term
            },
            if hdrs.contains_key(p) {
                xa_air_pwf_carry_attrs(recs, xa_air_blk_attrs(blk))
            } else {
                xa_air_blk_attrs(blk)
            }
        )
    }
}

/// Block attributes `attrs` with a `pwfc-<flag>` entry for each flag record of `recs`.
pub fn xa_air_pwf_carry_attrs(recs: Val, attrs: Val) -> Val {
    if recs.is_none() {
        attrs
    } else {
        xa_air_pwf_carry_attrs(tail(recs), cons(concat("pwfc-", nth(0, head(recs))), attrs))
    }
}

/// i64 flag parameters of the records `recs`.
pub fn xa_air_pwf_flag_params(recs: Val, acc: Val) -> Val {
    if recs.is_none() {
        reverse(acc)
    } else {
        xa_air_pwf_flag_params(tail(recs), cons(vec![nth(0, head(recs)), "i64", None], acc))
    }
}

/// Rewrite the blocks `b..nb-1` (`xa-air-pwf-rw-block`) into a list.
pub fn xa_air_pwf_rw_blocks(blocks: Val, b: Val, nb: Val, blkidx: Val, bflags: Val, hdrs: Val, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        xa_air_pwf_rw_blocks(blocks, al_wrap((b + 1)), nb, blkidx, bflags, hdrs, cons(xa_air_pwf_rw_block(al_vec_ref(blocks, b), b, blkidx, bflags, hdrs), acc))
    }
}

/// Instructions `i..n-1` of `insts` followed by the list `tail`, as a vector.
pub fn xa_air_pwf_take(insts: Val, i: Val, n: Val, tail_2: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(xa_rev_prepend(acc, tail_2))
    } else {
        xa_air_pwf_take(insts, al_wrap((i + 1)), n, tail_2, cons(xa_air_v_inst_at(insts, i), acc))
    }
}

/// Number of trailing instructions of H that form its single-use sandbox check (`s = tc.load sandbox; c = s != 2`,
/// or just `c`): those move into the check block H2 (or die with H's checks).
pub fn xa_air_pwf_sb_tail(insts: Val, c: Val, uses: Val) -> Val {
    let n = xa_air_v_ninsts(insts);
    let last = (if (n > 0) { xa_air_v_inst_at(insts, al_wrap((n - 1))) } else { None });
    let c_p = ((!last.is_none()) && ((xa_air_pwf_dst(last) == c) && (uses.get(c) == 1)));
    let prev = (if (al_truthy(&(c_p)) && (n > 1)) { xa_air_v_inst_at(insts, al_wrap((n - 2))) } else { None });
    let s = (if prev.is_none() { None } else { xa_air_pwf_dst(prev) });
    if (!al_truthy(&(c_p))) {
        0
    } else if ((!s.is_none()) &&
        (xa_air_pwf_op(prev) == "l.tc.load") &&
        (uses.get(s) == 1) &&
        (xa_air_pwf_var(head(xa_air_inst_args(last))) == s)) {
        2
    } else {
        1
    }
}

/// Block `blk` with `"pwf-cold"` prepended to its attributes when not already present (layout-only hint for RA; leaves
/// AIR-L `"cold"` queries in `loop_slp` untouched).
pub fn xa_air_pwf_mark_cold(blk: Val) -> Val {
    let at = xa_air_blk_attrs(blk);
    if al_truthy(&(xa_air_v_has_attr_p(at, "pwf-cold"))) {
        blk
    } else {
        xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_blk_insts(blk),
            xa_air_blk_term(blk),
            cons("pwf-cold", at)
        )
    }
}

/// Mark every block id in `bs` (a flagged site's private probe/guard chain) as `"pwf-cold"` in `hmap`.
pub fn xa_air_pwf_cold_ids(bs: Val, bv: Val, hmap: Val) -> Val {
    if bs.is_none() {
        hmap
    } else {
        let id = head(bs);
        let cur = hmap.get(id);
        xa_air_pwf_cold_ids(tail(bs), bv, map_put(hmap, id, xa_air_pwf_mark_cold((if cur.is_none() { al_vec_ref(bv, id) } else { cur }))))
    }
}

/// Apply one decision to its check block H (read from the rewritten blocks `bv`): H's checks become
/// `br (flag == 0) H2 P` (P on the false arm, so the proven path is the fall-through) with the new block H2 (block
/// index `nid`, marked `"pwf-cold"` so RA sinks all rare check diamonds off the hot fall-through) holding H's sandbox
/// check and original terminator, or a plain `jump P` for a proof t. Returns `(fl new-h h2-or-nil)`.
pub fn xa_air_pwf_rw_site(dec: Val, bv: Val, uses: Val, fl: Val, nid: Val) -> Val {
    let s = head(dec);
    let h = nth(0, s);
    let hb = al_vec_ref(bv, h);
    let insts = xa_air_blk_insts(hb);
    let n = xa_air_v_ninsts(insts);
    let term = xa_air_blk_term(hb);
    let k = xa_air_pwf_sb_tail(insts, xa_air_pwf_var(head(xa_air_term_args(term))), uses);
    let pref = vec![sym("blk-ref"), xa_air_blk_name(al_vec_ref(bv, nth(2, s))), None];
    if al_eq(tail(dec), true) {
        vec![
            fl,
            xa_air_mk_blk(
                h,
                xa_air_blk_name(hb),
                xa_air_blk_params(hb),
                xa_air_pwf_take(insts, 0, al_wrap((n - k)), None, None),
                xa_air_mk_term("jump", vec![pref], xa_air_term_src(term), None),
                xa_air_blk_attrs(hb)
            ),
            None
        ]
    } else {
        let tr = xa_air_pwf_fresh("pwt_", fl);
        let br = xa_air_pwf_fresh("pwfb_", tail(tr));
        let tst = xa_air_mk_inst(
            vec![vec![head(tr), "b1"]],
            "l.eq",
            vec![vec![sym("var"), tail(dec)], vec![sym("imm-i"), 0]],
            None,
            None,
            None
        );
        vec![
            tail(br),
            xa_air_mk_blk(
                h,
                xa_air_blk_name(hb),
                xa_air_blk_params(hb),
                xa_air_pwf_take(insts, 0, al_wrap((n - k)), vec![tst], None),
                xa_air_mk_term(
                    "br",
                    vec![vec![sym("var"), head(tr)], vec![sym("blk-ref"), head(br), None], pref],
                    xa_air_term_src(term),
                    None
                ),
                xa_air_blk_attrs(hb)
            ),
            xa_air_mk_blk(
                nid,
                head(br),
                None,
                xa_air_pwf_take(insts, al_wrap((n - k)), n, None, None),
                term,
                vec!["pwf-cold"]
            )
        ]
    }
}

/// Apply every decision: `(fl hmap extra)` with `hmap` mapping each check block index (and flagged sites' private
/// probe/guard blocks, marked `"pwf-cold"`) to its new block and `extra` the new H2 blocks (reverse order, indices from `nid`).
pub fn xa_air_pwf_rw_sites(decs: Val, bv: Val, uses: Val, fl: Val, hmap: Val, extra: Val, nid: Val) -> Val {
    if decs.is_none() {
        vec![fl, hmap, extra]
    } else {
        let dec = head(decs);
        let s = head(dec);
        let r = xa_air_pwf_rw_site(dec, bv, uses, fl, nid);
        let hm1 = map_put(hmap, nth(0, s), nth(1, r));
        let hm2 = if (nth(2, r)).is_none() {
            hm1
        } else {
            xa_air_pwf_cold_ids(cons(nth(1, s), nth(6, s)), bv, hm1)
        };
        xa_air_pwf_rw_sites(tail(decs), bv, uses, nth(0, r), hm2, (if (nth(2, r)).is_none() { extra } else { cons(nth(2, r), extra) }), (if (nth(2, r)).is_none() { nid } else { al_wrap((nid + 1)) }))
    }
}

/// Final block list: each block of `bv` (or its rewritten check block from `hmap`) followed by the new H2 blocks.
pub fn xa_air_pwf_assemble(bv: Val, i: Val, nb: Val, hmap: Val, extra: Val, acc: Val) -> Val {
    if (i >= nb) {
        xa_air_list_to_vec(xa_rev_prepend(acc, reverse(extra)))
    } else {
        let nbk = hmap.get(i);
        xa_air_pwf_assemble(bv, al_wrap((i + 1)), nb, hmap, extra, cons((if nbk.is_none() { al_vec_ref(bv, i) } else { nbk }), acc))
    }
}

/// Three-walk proof pass: walk 1 treats cycle headers as barriers (discovering proofs established inside loops);
/// walk 2 seeds walk 1's exits to create loop-carried header flags `pwf_H` and propagate them along safe non-writing
/// paths; walk 3 seeds walk 2's exits with the same flag-name memo so safe non-writing back-edges preserve `pwf_H`
/// instead of resetting it to 0 (any unsafe op still kills proofs to 0). Returns `(exits fl hdrs)`.
pub fn xa_air_pwf_walks(rr: Val, blocks: Val, preds: Val, irr: Val, wsite: Val, fl0: Val, sites: Val, ro_fns: Val) -> Val {
    let ev = xa_air_pwf_every_hdrs(head(rr), blocks, preds, tail(rr), xa_air_sroa_defs_dsts(sites, HashMap::new()), xa_air_pwf_succ_map(map_keys(preds), preds, HashMap::new()), HashMap::new());
    let w1 = xa_air_pwf_walk(head(rr), blocks, preds, irr, tail(rr), wsite, HashMap::new(), fl0, None, HashMap::new(), ev, ro_fns);
    if ((nth(2, w1)).len() == 0) {
        w1
    } else {
        let dom = xa_air_pwf_dom_info(rr, blocks, blocks.len(), preds);
        let fl1 = nth(1, w1);
        let w2 = xa_air_pwf_walk(head(rr), blocks, preds, irr, tail(rr), wsite, nth(0, w1), vec![nth(0, fl1), None, nth(2, fl1), nth(3, fl1), nth(4, fl1)], dom, HashMap::new(), ev, ro_fns);
        let fl2 = nth(1, w2);
        if (nth(1, fl2)).is_none() {
            w2
        } else {
            xa_air_pwf_walk(head(rr), blocks, preds, irr, tail(rr), wsite, nth(0, w2), vec![nth(0, fl2), None, nth(2, fl2), nth(3, fl2), nth(4, fl2)], dom, HashMap::new(), ev, ro_fns)
        }
    }
}

/// Flag records `recs` with every forwarded incoming flag that no record of `names` defines replaced by 0 (a
/// first-walk flag that the second walk did not recreate; a 0 always runs the checks).
pub fn xa_air_pwf_sanitize(recs: Val, names: Val, acc: Val) -> Val {
    if recs.is_none() {
        reverse(acc)
    } else {
        let r = head(recs);
        xa_air_pwf_sanitize(tail(recs), names, cons(vec![nth(0, r), nth(1, r), nth(2, r), xa_air_pwf_sanitize_args(nth(3, r), names, None)], acc))
    }
}

/// Edge arguments `args` of one flag record with undefined incoming flags replaced by 0.
pub fn xa_air_pwf_sanitize_args(args: Val, names: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        let o = tail(head(args));
        xa_air_pwf_sanitize_args(tail(args), names, cons(
            if (al_eq(xa_air_v_op_tag(o), sym("var")) && (!names.contains_key(xa_air_v_op_arg1(o)))) {
                cons(head(head(args)), vec![sym("imm-i"), 0])
            } else {
                head(args)
            },
            acc
        ))
    }
}

/// Run the pass on a function that has at least one ownership probe: first fuse straight-line store chains, then
/// run site discovery, proof walks, decisions, needed flags and the rewrite (followed by CFG cleanup when needed).
pub fn xa_air_pwf_run(fn_: Val, blocks: Val, nb: Val, ro_fns: Val) -> Val {
    let blkidx0 = xa_air_fn_blkidx(fn_);
    let cfg0 = xa_air_pwf_cfg(blocks, 0, nb, blkidx0, HashMap::new(), HashMap::new());
    let preds0 = head(cfg0);
    let defs0 = xa_air_pwf_defs(blocks, 0, nb, None, 0, HashMap::new());
    let uses0 = xa_air_pwf_uses(blocks, 0, nb, HashMap::new());
    let sites0 = xa_air_pwf_sites(blocks, 0, nb, preds0, defs0, uses0, blkidx0, None);
    let fn_c = if ((xa_list_len(sites0) >= 2) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "opt-size"))))) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "wasm-compact")))))) {
        xa_air_pwf_fuse_chains(fn_, blocks, nb, blkidx0, preds0, tail(cfg0), uses0, sites0)
    } else {
        fn_
    };
    let fused = (!(al_eq(fn_c, fn_)));
    let fn__2 = fn_c;
    let blocks_2 = (if al_truthy(&(fused)) { xa_air_fn_blocks(fn__2) } else { blocks });
    let nb_2 = (if al_truthy(&(fused)) { blocks_2.len() } else { nb });
    let blkidx = (if al_truthy(&(fused)) { xa_air_fn_blkidx(fn__2) } else { blkidx0 });
    let cfg = if al_truthy(&(fused)) {
        xa_air_pwf_cfg(blocks_2, 0, nb_2, blkidx, HashMap::new(), HashMap::new())
    } else {
        cfg0
    };
    let preds = head(cfg);
    let defs = if al_truthy(&(fused)) {
        xa_air_pwf_defs(blocks_2, 0, nb_2, None, 0, HashMap::new())
    } else {
        defs0
    };
    let uses = (if al_truthy(&(fused)) { xa_air_pwf_uses(blocks_2, 0, nb_2, HashMap::new()) } else { uses0 });
    let sites = if al_truthy(&(fused)) {
        xa_air_pwf_sites(blocks_2, 0, nb_2, preds, defs, uses, blkidx, None)
    } else {
        sites0
    };
    let rr = (if sites.is_none() { None } else { xa_air_opt_blks_rpo(blocks_2, blkidx) });
    let wr = if sites.is_none() {
        None
    } else {
        xa_air_pwf_walks(rr, blocks_2, preds, tail(cfg), xa_air_pwf_wsite(sites, HashMap::new()), vec![0, None, xa_air_fn_valtbl(fn__2), blkidx, HashMap::new()], sites, ro_fns)
    };
    let decs = (if wr.is_none() { None } else { xa_air_pwf_decide(sites, nth(0, wr), None) });
    if decs.is_none() {
        fn__2
    } else {
        let fl = nth(1, wr);
        let fm = xa_obj_x64_sym_map(nth(1, fl), HashMap::new());
        let recs = xa_air_pwf_sanitize(nth(1, fl), fm, None);
        let need = xa_air_pwf_need(xa_air_pwf_dec_flags(decs, None), xa_obj_x64_sym_map(recs, HashMap::new()), HashMap::new());
        let bv = xa_air_list_to_vec(xa_air_pwf_rw_blocks(blocks_2, 0, nb_2, blkidx, xa_air_pwf_bflags(recs, need, HashMap::new()), nth(2, wr), None));
        let sr = xa_air_pwf_rw_sites(decs, bv, uses, fl, HashMap::new(), None, nb_2);
        let fn1 = xa_air_opt_rebuild_fn(fn__2, xa_air_pwf_assemble(bv, 0, nb_2, nth(1, sr), nth(2, sr), None));
        if al_truthy(&(xa_air_pwf_any_elim_p(decs))) {
            xa_air_opt_l_cfg_dce(fn1)
        } else {
            fn1
        }
    }
}

/// True when some decision is a proof t (a site whose checks the rewrite bypasses entirely).
pub fn xa_air_pwf_any_elim_p(decs: Val) -> Val {
    if decs.is_none() {
        None
    } else if al_eq(tail(head(decs)), true) {
        true
    } else {
        xa_air_pwf_any_elim_p(tail(decs))
    }
}

/// Thread writable-container proofs between the chained inline FBIP updates of AIR-L function `fn` (see the module
/// header), preserving proofs across calls to read-only leaves. The module pipeline schedules loop passes afterward.
pub fn xa_air_opt_pwf_fn_ro(fn_: Val, ro_fns: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    if ((nb < 4) || (!(al_truthy(&(xa_air_pwf_any_probe_p(blocks, 0, nb)))))) {
        fn_
    } else if (!(al_truthy(&(xa_air_pwf_entry_loop_p(blocks, 0, nb, xa_air_blk_name(blocks[0])))))) {
        xa_air_pwf_run(fn_, blocks, nb, ro_fns)
    } else {
        let fn1 = xa_air_opt_rebuild_fn(
            fn_,
            xa_air_list_to_vec(
                xa_air_opt_licm_entry_pre(
                    xa_air_opt_licm_vec_to_list(blocks, al_wrap((nb - 1)), None),
                    None,
                    xa_air_fn_blkidx(fn_),
                    xa_air_fn_valtbl(fn_)
                )
            )
        );
        let b1 = xa_air_fn_blocks(fn1);
        let fn2 = xa_air_pwf_run(fn1, b1, b1.len(), ro_fns);
        if al_eq(fn2, fn1) {
            fn_
        } else {
            fn2
        }
    }
}

/// Apply writable-check elision without assuming any read-only callees.
pub fn xa_air_opt_pwf_fn(fn_: Val) -> Val {
    xa_air_opt_pwf_fn_ro(fn_, None)
}

/// True when the terminator of some block of `b..nb-1` names the entry block `ename` (a loop through the entry).
pub fn xa_air_pwf_entry_loop_p(blocks: Val, b: Val, nb: Val, ename: Val) -> Val {
    if (b >= nb) {
        None
    } else if al_truthy(&({
        let term = xa_air_blk_term(al_vec_ref(blocks, b));
        (if (!term.is_none()) { xa_air_pwf_names_blk_p(xa_air_term_args(term), ename) } else { None })
    })) {
        true
    } else {
        xa_air_pwf_entry_loop_p(blocks, al_wrap((b + 1)), nb, ename)
    }
}

/// True when some `blk-ref` operand of `ops` (including `sw-arm` targets) names `bname`.
pub fn xa_air_pwf_names_blk_p(ops: Val, bname: Val) -> Val {
    if ops.is_none() {
        None
    } else if (pairp(head(ops)) &&
        al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")) &&
        (xa_air_v_op_arg1(head(ops)) == bname)) {
        true
    } else if (pairp(head(ops)) &&
        al_eq(xa_air_v_op_tag(head(ops)), sym("sw-arm")) &&
        pairp(tail(head(ops))) &&
        pairp(tail(tail(head(ops)))) &&
        pairp(nth(2, head(ops))) &&
        al_eq(xa_air_v_op_tag(nth(2, head(ops))), sym("blk-ref")) &&
        (xa_air_v_op_arg1(nth(2, head(ops))) == bname)) {
        true
    } else {
        xa_air_pwf_names_blk_p(tail(ops), bname)
    }
}

/// `(cm . dead)` over the blocks `b..nb-1`: `cm` maps each block name with `pwfc-` flags to the set of their parameter
/// indices, `dead` is the set of those flag names.
pub fn xa_air_pwf_carry_map(blocks: Val, b: Val, nb: Val, cm: Val, dead: Val) -> Val {
    if (b >= nb) {
        cons(cm, dead)
    } else {
        let blk = al_vec_ref(blocks, b);
        let names = xa_air_pwf_carry_names(xa_air_blk_attrs(blk), HashMap::new());
        if (names.len() == 0) {
            xa_air_pwf_carry_map(blocks, al_wrap((b + 1)), nb, cm, dead)
        } else {
            xa_air_pwf_carry_map(blocks, al_wrap((b + 1)), nb, map_put(cm, xa_air_blk_name(blk), xa_air_pwf_carry_idx(xa_air_blk_params(blk), 0, names, HashMap::new())), xa_obj_x64_str_set(map_keys(names), dead))
        }
    }
}

/// Set of the flag names that the `pwfc-` attributes of `attrs` name.
pub fn xa_air_pwf_carry_names(attrs: Val, acc: Val) -> Val {
    if attrs.is_none() {
        acc
    } else if (stringp(head(attrs)) && al_truthy(&(string_eq_at(head(attrs), 0, "pwfc-")))) {
        xa_air_pwf_carry_names(tail(attrs), map_put(acc, (&head(attrs)[5..head(attrs).len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), true))
    } else {
        xa_air_pwf_carry_names(tail(attrs), acc)
    }
}

/// Set of the indices (from `j`) of the parameters of `params` named in `names`.
pub fn xa_air_pwf_carry_idx(params: Val, j: Val, names: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        xa_air_pwf_carry_idx(tail(params), al_wrap((j + 1)), names, if names.contains_key(xa_air_v_param_name(head(params))) {
            map_put(acc, j, true)
        } else {
            acc
        })
    }
}

/// The elements of `xs` (from index `j`) whose indices are not in the set `ix`.
pub fn xa_air_pwf_drop_idx(xs: Val, j: Val, ix: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_air_pwf_drop_idx(tail(xs), al_wrap((j + 1)), ix, (if ix.contains_key(j) { acc } else { cons(head(xs), acc) }))
    }
}

/// Terminator operands `targs` with the flag arguments of every edge into a flagged header (`cm`) dropped.
pub fn xa_air_pwf_uncarry_targs(targs: Val, cm: Val, acc: Val) -> Val {
    if targs.is_none() {
        reverse(acc)
    } else {
        let o = head(targs);
        let ix = if (pairp(o) && al_eq(xa_air_v_op_tag(o), sym("blk-ref"))) {
            cm.get(xa_air_v_op_arg1(o))
        } else {
            None
        };
        xa_air_pwf_uncarry_targs(tail(targs), cm, cons(
            if ix.is_none() {
                o
            } else {
                vec![sym("blk-ref"), xa_air_v_op_arg1(o), xa_air_pwf_drop_idx(xa_air_v_op_arg2(o), 0, ix, None)]
            },
            acc
        ))
    }
}

/// Instructions of a block whose terminator `br c T F` tests `c = (l.eq 0 0)`, a revoked flag's site test: the
/// test's definition dropped when it is `c`'s only use, else unchanged (`(insts . jump-p)`).
pub fn xa_air_pwf_uncarry_test(insts: Val, term: Val, uses: Val) -> Val {
    let n = xa_air_v_ninsts(insts);
    let last = (if (n > 0) { xa_air_v_inst_at(insts, al_wrap((n - 1))) } else { None });
    let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
    let c = if ((!term.is_none()) && (xa_air_term_op(term).to_string() == "br") && (xa_list_len(targs) == 3)) {
        xa_air_pwf_var(head(targs))
    } else {
        None
    };
    let largs = (if last.is_none() { None } else { xa_air_inst_args(last) });
    if ((!c.is_none()) &&
        (xa_air_pwf_dst(last) == c) &&
        (xa_air_pwf_op(last) == "l.eq") &&
        (uses.get(c) == 1) &&
        (xa_list_len(largs) == 2) &&
        al_truthy(&(xa_air_opt_licm_sink_imm_is_p(nth(0, largs), 0))) &&
        al_truthy(&(xa_air_opt_licm_sink_imm_is_p(nth(1, largs), 0)))) {
        cons(xa_air_pwf_take(insts, 0, al_wrap((n - 1)), None, None), true)
    } else {
        cons(insts, None)
    }
}

/// The blocks `b..nb-1` of `bv` (flag substitution already applied) without the flag parameters of the headers in
/// `cm`, without their in-edge flag arguments, and with each site test on a revoked flag folded to a jump to its
/// check block, as a list.
pub fn xa_air_pwf_uncarry_blocks(bv: Val, b: Val, nb: Val, cm: Val, uses: Val, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(bv, b);
        let term = xa_air_blk_term(blk);
        let ix = cm.get(xa_air_blk_name(blk));
        let tr = xa_air_pwf_uncarry_test(xa_air_blk_insts(blk), term, uses);
        let nterm = (if term.is_none() { term } else { (if al_truthy(&(tail(tr))) { xa_air_mk_term("jump", vec![nth(1, xa_air_term_args(term))], xa_air_term_src(term), None) } else { xa_air_mk_term(
            xa_air_term_op(term),
            xa_air_pwf_uncarry_targs(xa_air_term_args(term), cm, None),
            xa_air_term_src(term),
            xa_air_term_attrs(term)
        ) }) });
        xa_air_pwf_uncarry_blocks(bv, al_wrap((b + 1)), nb, cm, uses, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                if ix.is_none() {
                    xa_air_blk_params(blk)
                } else {
                    xa_air_pwf_drop_idx(xa_air_blk_params(blk), 0, ix, None)
                },
                head(tr),
                nterm,
                xa_air_blk_attrs(blk)
            ),
            acc
        ))
    }
}

/// Substitution map that replaces each flag name of `ns` by the immediate 0.
pub fn xa_air_pwf_zero_subst(ns: Val, m: Val) -> Val {
    if ns.is_none() {
        m
    } else {
        xa_air_pwf_zero_subst(tail(ns), map_put(m, head(ns), vec![sym("imm-i"), 0]))
    }
}

/// Revoke every loop-carried writable flag of AIR-L function `fn`: the `pwfc-` flag parameters of each cycle header
/// are removed with their edge arguments, every use becomes 0 and each site test on one jumps to its full checks,
/// which then run on every iteration. The ACR pass calls this before it puts a preemption poll, a GC safepoint that
/// may move or retire a container, at every cycle header.
pub fn xa_air_pwf_uncarry_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    let cd = xa_air_pwf_carry_map(blocks, 0, nb, HashMap::new(), HashMap::new());
    if (head(cd).len() == 0) {
        fn_
    } else {
        let bv = xa_air_opt_apply_subst_blks(
            blocks,
            0,
            nb,
            xa_air_pwf_zero_subst(map_keys(tail(cd)), HashMap::new()),
            None
        );
        let uses = xa_air_pwf_uses(bv, 0, nb, HashMap::new());
        xa_air_opt_rebuild_fn(
            fn_,
            xa_air_list_to_vec(xa_air_pwf_uncarry_blocks(bv, 0, nb, head(cd), uses, None))
        )
    }
}

/// True when AIR-H instruction `ins` is a freeze site (a call of `rt_fbip_strbuf_to_str` on one variable).
pub fn xa_air_sbf_site_p(ins: Val) -> Val {
    let args = xa_air_inst_args(ins);
    (
        (xa_air_pwf_op(ins) == "call.rt") &&
        (
            (xa_list_len(args) == 2) &&
            (
                (xa_air_v_callee_name(args) == "rt_fbip_strbuf_to_str") &&
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))
            )
        )
    )
}

/// True when some instruction of the blocks `b..nb-1` (from instruction `i` of block `b`) is a freeze site.
pub fn xa_air_sbf_any_p(blocks: Val, b: Val, nb: Val, i: Val) -> Val {
    if (b >= nb) {
        None
    } else if (i >= xa_air_v_ninsts(xa_air_blk_insts(al_vec_ref(blocks, b)))) {
        xa_air_sbf_any_p(blocks, al_wrap((b + 1)), nb, 0)
    } else if al_truthy(&(xa_air_sbf_site_p(xa_air_v_inst_at(xa_air_blk_insts(al_vec_ref(blocks, b)), i)))) {
        true
    } else {
        xa_air_sbf_any_p(blocks, b, nb, al_wrap((i + 1)))
    }
}

/// Operands whose value instruction `ins` may return: the operand of a check, a refinement or a copy, both arms of a
/// select, and the builder of a builder routine (an append or clear returns its builder when it reuses it in place;
/// `strbuf-new` takes a capacity, not a builder, and always returns a fresh one).
pub fn xa_air_sbf_alias_ops(ins: Val) -> Val {
    let op = xa_air_pwf_op(ins);
    let args = xa_air_inst_args(ins);
    let rtn = (if ((op == "call.rt") && pairp(tail(args))) { xa_air_v_callee_name(args) } else { None });
    if ((op == "h.check") || (op == "h.refine") || (op == "l.copy")) {
        args
    } else if ((op == "h.select") || (op == "l.select")) {
        tail(args)
    } else if ((!rtn.is_none()) && (!(rtn == "rt_b_strbuf_new")) && al_truthy(&(xa_word_strbuf_rt_p(rtn)))) {
        vec![nth(1, args)]
    } else {
        None
    }
}

/// True when the SSA name `m` is a variable operand of `ops` (at any depth).
pub fn xa_air_sbf_names_p(m: Val, ops: Val) -> Val {
    xa_air_h2l_bce_mem_p(m, xa_air_sbf_vars(ops, None))
}

/// Key of parameter `j` of block `b` in the incoming-argument map.
pub fn xa_air_sbf_pkey(b: Val, j: Val) -> Val {
    concat(b.to_string(), concat(" ", j.to_string()))
}

/// Map `m` with use record `u` added to the list of SSA name `n`.
pub fn xa_air_sbf_add(m: Val, n: Val, u: Val) -> Val {
    let old = m.get(n);
    map_put(m, n, cons(u, (if old.is_none() { None } else { old })))
}

/// True when operand worklist `stk` contains a block reference at any depth.
pub fn xa_air_sbf_blkref_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else if (!pairp(head(stk))) {
        xa_air_sbf_blkref_p(tail(stk))
    } else if al_eq(head(head(stk)), sym("blk-ref")) {
        true
    } else {
        xa_air_sbf_blkref_p(xa_append_fast(head(stk), tail(stk)))
    }
}

/// Use records `(b pos kind x)` of every `var` (at any depth) of operand worklist `stk` into map `m`.
pub fn xa_air_sbf_use_stk(stk: Val, b: Val, pos: Val, kind: Val, x: Val, m: Val) -> Val {
    if stk.is_none() {
        m
    } else {
        let o = head(stk);
        if (!pairp(o)) {
            xa_air_sbf_use_stk(tail(stk), b, pos, kind, x, m)
        } else if (al_eq(head(o), sym("var")) && pairp(tail(o))) {
            xa_air_sbf_use_stk(tail(stk), b, pos, kind, x, xa_air_sbf_add(m, nth(1, o), vec![b, pos, kind, x]))
        } else {
            xa_air_sbf_use_stk(xa_append_fast(o, tail(stk)), b, pos, kind, x, m)
        }
    }
}

/// Variable names (at any depth) of operand worklist `stk`, consed onto `acc`.
pub fn xa_air_sbf_vars(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let o = head(stk);
        if (!pairp(o)) {
            xa_air_sbf_vars(tail(stk), acc)
        } else if (al_eq(head(o), sym("var")) && pairp(tail(o))) {
            xa_air_sbf_vars(tail(stk), cons(nth(1, o), acc))
        } else {
            xa_air_sbf_vars(xa_append_fast(o, tail(stk)), acc)
        }
    }
}

/// Scan state `(defs uses pin)` with the arguments `args` (from index `j`) of an edge into block index `tg`: each
/// variable gets an 'arg use `(tg . j)` and joins the incoming list of that parameter.
pub fn xa_air_sbf_arg_uses(args: Val, j: Val, tg: Val, b: Val, pos: Val, sc: Val) -> Val {
    if args.is_none() {
        sc
    } else {
        let a = head(args);
        xa_air_sbf_arg_uses(tail(args), al_wrap((j + 1)), tg, b, pos, if al_eq(xa_air_v_op_tag(a), sym("var")) {
            vec![
                nth(0, sc),
                xa_air_sbf_add(nth(1, sc), xa_air_v_op_arg1(a), vec![b, pos, sym("arg"), cons(tg, j)]),
                xa_air_sbf_add(nth(2, sc), xa_air_sbf_pkey(tg, j), xa_air_v_op_arg1(a))
            ]
        } else {
            sc
        })
    }
}

/// Scan state with the terminator operands `targs` of block `b`: jump and br targets bind arguments, and any other
/// operand is an opaque use.
pub fn xa_air_sbf_term_uses(targs: Val, b: Val, pos: Val, blkidx: Val, sc: Val) -> Val {
    if targs.is_none() {
        sc
    } else {
        let o = head(targs);
        let tg = if (pairp(o) && al_eq(xa_air_v_op_tag(o), sym("blk-ref"))) {
            blkidx.get(xa_air_v_op_arg1(o))
        } else {
            None
        };
        xa_air_sbf_term_uses(tail(targs), b, pos, blkidx, if tg.is_none() {
            vec![nth(0, sc), xa_air_sbf_use_stk(vec![o], b, pos, sym("opaque"), None, nth(1, sc)), nth(2, sc)]
        } else {
            xa_air_sbf_arg_uses(xa_air_v_op_arg2(o), 0, tg, b, pos, sc)
        })
    }
}

/// Definition records `(b -1 nil j)` of the parameters `ps` (from index `j`) of block `b` into map `m`.
pub fn xa_air_sbf_param_defs(ps: Val, j: Val, b: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        xa_air_sbf_param_defs(tail(ps), al_wrap((j + 1)), b, map_put(m, xa_air_v_param_name(head(ps)), vec![b, -1, None, j]))
    }
}

/// Scan state with the instructions `i..n-1` of block `b`: definitions `(b i ins)` and their operand uses ('inst,
/// or 'opaque for an instruction that names a block).
pub fn xa_air_sbf_scan_insts(insts: Val, i: Val, n: Val, b: Val, sc: Val) -> Val {
    if (i >= n) {
        sc
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let args = xa_air_inst_args(ins);
        let d = xa_air_pwf_dst(ins);
        xa_air_sbf_scan_insts(insts, al_wrap((i + 1)), n, b, vec![
            (if d.is_none() { nth(0, sc) } else { map_put(nth(0, sc), d, vec![b, i, ins]) }),
            xa_air_sbf_use_stk(args, b, i, (if al_truthy(&(xa_air_sbf_blkref_p(args))) { sym("opaque") } else { sym("inst") }), ins, nth(1, sc)),
            nth(2, sc)
        ])
    }
}

/// Scan state `(defs uses pin)` of the blocks `b..nb-1`; terminator uses sit at position `ninsts`.
pub fn xa_air_sbf_scan(blocks: Val, b: Val, nb: Val, blkidx: Val, sc: Val) -> Val {
    if (b >= nb) {
        sc
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let n = xa_air_v_ninsts(insts);
        let sc1 = xa_air_sbf_scan_insts(insts, 0, n, b, vec![xa_air_sbf_param_defs(xa_air_blk_params(blk), 0, b, nth(0, sc)), nth(1, sc), nth(2, sc)]);
        let term = xa_air_blk_term(blk);
        xa_air_sbf_scan(blocks, al_wrap((b + 1)), nb, blkidx, if term.is_none() {
            sc1
        } else {
            xa_air_sbf_term_uses(xa_air_term_args(term), b, n, blkidx, sc1)
        })
    }
}

/// Names the definition record `d` aliases: the alias operands of its instruction (xa-air-sbf-alias-ops), or every
/// argument passed to a block parameter.
pub fn xa_air_sbf_def_links(d: Val, pin: Val) -> Val {
    if d.is_none() {
        None
    } else if (nth(1, d) == -1) {
        pin.get(xa_air_sbf_pkey(nth(0, d), nth(3, d)))
    } else {
        xa_air_sbf_vars(xa_air_sbf_alias_ops(nth(2, d)), None)
    }
}

/// Names the use records `us` of the SSA name `m` alias (the destination of an instruction that may return `m`, the
/// parameter a block argument binds), consed onto `acc`.
pub fn xa_air_sbf_use_links(m: Val, us: Val, blocks: Val, acc: Val) -> Val {
    if us.is_none() {
        acc
    } else {
        let u = head(us);
        let k = nth(2, u);
        let p = if al_eq(k, sym("arg")) {
            nth(tail(nth(3, u)), xa_air_blk_params(al_vec_ref(blocks, head(nth(3, u)))))
        } else {
            None
        };
        let nm = (if al_eq(k, sym("arg")) { (if p.is_none() { None } else { xa_air_v_param_name(p) }) } else { (if (al_eq(k, sym("inst")) && al_truthy(&(xa_air_sbf_names_p(m, xa_air_sbf_alias_ops(nth(3, u)))))) { xa_air_pwf_dst(nth(3, u)) } else { None }) });
        xa_air_sbf_use_links(m, tail(us), blocks, (if nm.is_none() { acc } else { cons(nm, acc) }))
    }
}

/// Class `cls` (name -> t) closed over the worklist `wl` (see xa-air-sbf-def-links and xa-air-sbf-use-links).
pub fn xa_air_sbf_class(wl: Val, cls: Val, defs: Val, uses: Val, pin: Val, blocks: Val) -> Val {
    if wl.is_none() {
        cls
    } else if cls.contains_key(head(wl)) {
        xa_air_sbf_class(tail(wl), cls, defs, uses, pin, blocks)
    } else {
        let m = head(wl);
        xa_air_sbf_class(xa_append_fast(
            xa_air_sbf_def_links(defs.get(m), pin),
            xa_air_sbf_use_links(m, uses.get(m), blocks, tail(wl))
        ), map_put(cls, m, true), defs, uses, pin, blocks)
    }
}

/// True when every occurrence of SSA name `m` among call arguments `xs` (starting at 0-based index `j`) sits in a
/// direct `(var m)` operand whose bit is set in borrow mask `bm` (guaranteed non-escaping by `xa_comp_borrow.aln`).
pub fn xa_air_sbf_borrow_args_ok_p(m: Val, xs: Val, j: Val, bm: Val) -> Val {
    if xs.is_none() {
        true
    } else {
        let a = head(xs);
        if (pairp(a) && al_eq(head(a), sym("var")) && pairp(tail(a)) && tail(tail(a)).is_none()) {
            if (nth(1, a) == m) {
                if (j < 60) {
                    if (!((bm & al_wrap((1 << (j & 63)))) == 0)) {
                        xa_air_sbf_borrow_args_ok_p(m, tail(xs), al_wrap((j + 1)), bm)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                xa_air_sbf_borrow_args_ok_p(m, tail(xs), al_wrap((j + 1)), bm)
            }
        } else if al_truthy(&(xa_air_sbf_names_p(m, vec![a]))) {
            None
        } else {
            xa_air_sbf_borrow_args_ok_p(m, tail(xs), al_wrap((j + 1)), bm)
        }
    }
}

/// True when `ins` is a direct `call` carrying a verified `(attr bmask B)` and every occurrence of `m` in its
/// operands is lent to a proven `&` borrow slot (never a non-borrowing sibling argument or callee).
pub fn xa_air_sbf_borrow_call_p(m: Val, ins: Val) -> Val {
    if (!(xa_air_pwf_op(ins) == "call")) {
        None
    } else {
        let bh = xa_air_v_get_attr(xa_air_inst_attrs(ins), "bmask");
        let args = xa_air_inst_args(ins);
        if pairp(bh) {
            if numberp(tail(bh)) {
                if (tail(bh) > 0) {
                    if pairp(args) {
                        if (!(al_truthy(&(xa_air_sbf_names_p(m, vec![head(args)]))))) {
                            xa_air_sbf_borrow_args_ok_p(m, tail(args), 0, tail(bh))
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

/// True when the use record `u` of the class member `m` neither extends the class (a block argument, an alias
/// operand) nor only reads its value (the builder length, predicate, both to-str calls, identity/nil tests, or a
/// verified `&` borrow slot of a direct `call`).
pub fn xa_air_sbf_escape_p(m: Val, u: Val) -> Val {
    let k = nth(2, u);
    if al_eq(k, sym("arg")) {
        None
    } else if (!(al_eq(k, sym("inst")))) {
        true
    } else {
        let ins = nth(3, u);
        let op = xa_air_pwf_op(ins);
        let rtn = (if (op == "call.rt") { xa_air_v_callee_name(xa_air_inst_args(ins)) } else { None });
        (!(al_truthy(&(xa_air_sbf_names_p(m, xa_air_sbf_alias_ops(ins)))) ||
            (op == "h.is") ||
            (op == "h.eq") ||
            (op == "h.null") ||
            (rtn == "rt_b_strbuf_len") ||
            (rtn == "rt_b_strbufp") ||
            (rtn == "rt_b_strbuf_to_str") ||
            (rtn == "rt_fbip_strbuf_to_str") ||
            al_truthy(&(xa_air_sbf_borrow_call_p(m, ins)))))
    }
}

/// True when some use record of `us` (the uses of class member `m`) escapes.
pub fn xa_air_sbf_any_escape_p(m: Val, us: Val) -> Val {
    if us.is_none() {
        None
    } else if al_truthy(&(xa_air_sbf_escape_p(m, head(us)))) {
        true
    } else {
        xa_air_sbf_any_escape_p(m, tail(us))
    }
}

/// True when some use record of `us` lies in block `x` after position `pos` (-2: anywhere in the block).
pub fn xa_air_sbf_use_in_p(us: Val, x: Val, pos: Val) -> Val {
    if us.is_none() {
        None
    } else if ((nth(0, head(us)) == x) && (nth(1, head(us)) > pos)) {
        true
    } else {
        xa_air_sbf_use_in_p(tail(us), x, pos)
    }
}

/// Block indices of `xs` not in the set `seen`, consed onto `acc`.
pub fn xa_air_sbf_unseen(xs: Val, seen: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else if seen.contains_key(head(xs)) {
        xa_air_sbf_unseen(tail(xs), seen, acc)
    } else {
        xa_air_sbf_unseen(tail(xs), map_put(seen, head(xs), true), cons(head(xs), acc))
    }
}

/// True when a use of `us` is reachable along the blocks of worklist `wl` before the path enters block `db` (the
/// value's definition block, nil when unknown); `seen` holds the blocks already queued.
pub fn xa_air_sbf_reach_p(wl: Val, db: Val, us: Val, succ: Val, seen: Val) -> Val {
    if wl.is_none() {
        None
    } else {
        let x = head(wl);
        if ((!db.is_none()) && (x == db)) {
            xa_air_sbf_reach_p(tail(wl), db, us, succ, seen)
        } else if al_truthy(&(xa_air_sbf_use_in_p(us, x, -2))) {
            true
        } else {
            let nx = xa_air_sbf_unseen(succ.get(x), seen, None);
            xa_air_sbf_reach_p(xa_append_fast(nx, tail(wl)), db, us, succ, xa_obj_x64_str_set(nx, seen))
        }
    }
}

/// True when class member `m` may be used after the freeze site at instruction `si` of block `sb`: a later use in
/// that block (unless `m` is only defined there after the site), or a use reachable from the block's successors.
pub fn xa_air_sbf_live_after_p(m: Val, sb: Val, si: Val, defs: Val, uses: Val, succ: Val) -> Val {
    let d = defs.get(m);
    let db = (if d.is_none() { None } else { nth(0, d) });
    let us = uses.get(m);
    if ((!db.is_none()) && (db == sb) && (nth(1, d) > si)) {
        None
    } else if al_truthy(&(xa_air_sbf_use_in_p(us, sb, si))) {
        true
    } else {
        let s0 = succ.get(sb);
        xa_air_sbf_reach_p(s0, db, us, succ, xa_obj_x64_str_set(s0, HashMap::new()))
    }
}

/// True when no member of `ms` escapes or is live after the freeze site at instruction `i` of block `b`.
pub fn xa_air_sbf_members_ok_p(ms: Val, b: Val, i: Val, defs: Val, uses: Val, succ: Val) -> Val {
    if ms.is_none() {
        true
    } else if al_truthy(&(xa_air_sbf_any_escape_p(head(ms), uses.get(head(ms))))) {
        None
    } else if al_truthy(&(xa_air_sbf_live_after_p(head(ms), b, i, defs, uses, succ))) {
        None
    } else {
        xa_air_sbf_members_ok_p(tail(ms), b, i, defs, uses, succ)
    }
}

/// Successor map (block index -> list) of the blocks `b..nb-1`: every block an instruction or the terminator names,
/// plus each handler block of `hl` (an exception may reach a handler from anywhere).
pub fn xa_air_sbf_succ(blocks: Val, b: Val, nb: Val, blkidx: Val, hl: Val, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        let r0 = xa_air_pwf_irr_insts(insts, 0, xa_air_v_ninsts(insts), blkidx, HashMap::new());
        let r1 = (if term.is_none() { r0 } else { xa_air_pwf_irr_stk(xa_air_term_args(term), blkidx, r0) });
        xa_air_sbf_succ(blocks, al_wrap((b + 1)), nb, blkidx, hl, map_put(m, b, xa_append_fast(hl, map_keys(r1))))
    }
}

/// Indices of the handler blocks of `b..nb-1`, consed onto `acc`.
pub fn xa_air_sbf_handlers(blocks: Val, b: Val, nb: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "handler"))) {
        xa_air_sbf_handlers(blocks, al_wrap((b + 1)), nb, cons(b, acc))
    } else {
        xa_air_sbf_handlers(blocks, al_wrap((b + 1)), nb, acc)
    }
}

/// Demoted site set ("b i" -> t) of the freeze sites among the instructions of the blocks `b..nb-1` (from
/// instruction `i`) that fail xa-air-sbf-members-ok-p.
pub fn xa_air_sbf_demote(blocks: Val, b: Val, nb: Val, i: Val, sc: Val, succ: Val, dem: Val) -> Val {
    if (b >= nb) {
        dem
    } else if (i >= xa_air_v_ninsts(xa_air_blk_insts(al_vec_ref(blocks, b)))) {
        xa_air_sbf_demote(blocks, al_wrap((b + 1)), nb, 0, sc, succ, dem)
    } else {
        let ins = xa_air_v_inst_at(xa_air_blk_insts(al_vec_ref(blocks, b)), i);
        xa_air_sbf_demote(blocks, b, nb, al_wrap((i + 1)), sc, succ, if (al_truthy(&(xa_air_sbf_site_p(ins))) &&
                (!(al_truthy(&(xa_air_sbf_members_ok_p(map_keys(xa_air_sbf_class(vec![xa_air_v_op_arg1(nth(1, xa_air_inst_args(ins)))], HashMap::new(), nth(0, sc), nth(1, sc), nth(2, sc), blocks)), b, i, nth(0, sc), nth(1, sc), succ)))))) {
            map_put(dem, xa_air_sbf_pkey(b, i), true)
        } else {
            dem
        })
    }
}

/// The instructions `i..n-1` of block `b` (list `acc` reversed in front) with every demoted site calling the copying
/// `rt_b_strbuf_to_str`, as a vector.
pub fn xa_air_sbf_rw_insts(insts: Val, i: Val, n: Val, b: Val, dem: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        xa_air_sbf_rw_insts(insts, al_wrap((i + 1)), n, b, dem, cons(
            if dem.contains_key(xa_air_sbf_pkey(b, i)) {
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    xa_air_inst_op(ins),
                    cons(vec![sym("imm-sym"), "rt_b_strbuf_to_str"], tail(xa_air_inst_args(ins))),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
            } else {
                ins
            },
            acc
        ))
    }
}

/// The blocks `b..nb-1` with their demoted sites rewritten (xa-air-sbf-rw-insts), as a list.
pub fn xa_air_sbf_rw_blocks(blocks: Val, b: Val, nb: Val, dem: Val, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        xa_air_sbf_rw_blocks(blocks, al_wrap((b + 1)), nb, dem, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_sbf_rw_insts(insts, 0, xa_air_v_ninsts(insts), b, dem, None),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))
    }
}

/// Check every freeze site of AIR-H function `fn` (see the section header): a site that fails calls the copying
/// `rt_b_strbuf_to_str` instead. A function without a site is returned unchanged after one scan.
pub fn xa_air_sbf_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    if (!(al_truthy(&(xa_air_sbf_any_p(blocks, 0, nb, 0))))) {
        fn_
    } else {
        let blkidx = xa_air_fn_blkidx(fn_);
        let sc = xa_air_sbf_scan(blocks, 0, nb, blkidx, vec![HashMap::new(), HashMap::new(), HashMap::new()]);
        let succ = xa_air_sbf_succ(blocks, 0, nb, blkidx, xa_air_sbf_handlers(blocks, 0, nb, None), HashMap::new());
        let dem = xa_air_sbf_demote(blocks, 0, nb, 0, sc, succ, HashMap::new());
        if (dem.len() == 0) {
            fn_
        } else {
            xa_air_opt_rebuild_fn(fn_, xa_air_list_to_vec(xa_air_sbf_rw_blocks(blocks, 0, nb, dem, None)))
        }
    }
}

/// Occurrences of the names of want among the edge arguments args of block b into block tgt (from position k),
/// prepended to acc as `(name b (tgt . position))`.
pub fn xa_air_pwf_memo_occ_args(args: Val, b: i64, tgt: Val, k: i64, want: Val, acc: Val) -> Val {
    if args.is_none() {
        acc
    } else if (pairp(head(args)) &&
        al_eq(head(head(args)), sym("var")) &&
        want.contains_key(nth(1, head(args)))) {
        xa_air_pwf_memo_occ_args(tail(args), b, tgt, al_wrap((k + 1)), want, cons(vec![nth(1, head(args)), b, cons(tgt, k)], acc))
    } else {
        xa_air_pwf_memo_occ_args(tail(args), b, tgt, al_wrap((k + 1)), want, acc)
    }
}

/// Occurrences of the names of want among operands ops of block b, prepended to acc as `(name b where)`: where is
/// the instruction index, `(target . position)` for an edge argument, -1 for another terminator operand and -2 for a
/// parameter fact.
pub fn xa_air_pwf_memo_occ_ops(ops: Val, b: i64, where_: Val, want: Val, acc: Val) -> Val {
    if ops.is_none() {
        acc
    } else {
        let op = head(ops);
        if (!pairp(op)) {
            xa_air_pwf_memo_occ_ops(tail(ops), b, where_, want, acc)
        } else if al_eq(head(op), sym("var")) {
            xa_air_pwf_memo_occ_ops(tail(ops), b, where_, want, (if want.contains_key(nth(1, op)) { cons(vec![nth(1, op), b, where_], acc) } else { acc }))
        } else if al_eq(head(op), sym("blk-ref")) {
            xa_air_pwf_memo_occ_ops(tail(ops), b, where_, want, xa_air_pwf_memo_occ_args(nth(2, op), b, nth(1, op), 0, want, acc))
        } else if al_eq(head(op), sym("sw-arm")) {
            xa_air_pwf_memo_occ_ops(cons(nth(2, op), tail(ops)), b, where_, want, acc)
        } else {
            xa_air_pwf_memo_occ_ops(tail(ops), b, where_, want, acc)
        }
    }
}

/// xa-air-pwf-memo-occ-ops over the operands and `len-of` facts of insts[i..n) of block b.
pub fn xa_air_pwf_memo_occ_insts(insts: Vec<Val>, i: i64, n: i64, b: i64, want: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        xa_air_pwf_memo_occ_insts(insts, al_wrap((i + 1)), n, b, want, xa_air_pwf_memo_occ_ops(xa_air_opt_licm_sink_fact_ops(xa_air_inst_facts(ins), xa_air_inst_args(ins)), b, i, want, acc))
    }
}

/// Every occurrence (xa-air-pwf-memo-occ-ops) of the names of want in blocks[b..nb), as a name -> list map.
pub fn xa_air_pwf_memo_occ(blocks: Vec<Val>, b: i64, nb: i64, want: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_pwf_memo_group(acc, HashMap::new())
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        let a1 = xa_air_pwf_memo_occ_ops(xa_air_opt_licm_sink_pfact_ops(xa_air_blk_params(blk), None), b, -2, want, acc);
        let a2 = xa_air_pwf_memo_occ_insts(insts, 0, insts.len(), b, want, a1);
        xa_air_pwf_memo_occ(blocks, al_wrap((b + 1)), nb, want, if term.is_none() {
            a2
        } else {
            xa_air_pwf_memo_occ_ops(xa_air_term_args(term), b, -1, want, a2)
        })
    }
}

/// Groups occurrence records by name.
pub fn xa_air_pwf_memo_group(os: Val, acc: Val) -> Val {
    if os.is_none() {
        acc
    } else {
        xa_air_pwf_memo_group(tail(os), map_put(acc, head(head(os)), cons(head(os), acc.get(head(head(os))))))
    }
}

/// Position of the parameter named v in the parameter list ps (from k), or -1.
pub fn xa_air_pwf_memo_ppos(ps: Val, v: Val, k: i64) -> i64 {
    if ps.is_none() {
        -1
    } else if (xa_air_v_param_name(head(ps)) == v) {
        k
    } else {
        xa_air_pwf_memo_ppos(tail(ps), v, al_wrap((k + 1)))
    }
}

/// True when instruction ins is `(l.val.bits m)`, with m its only operand.
pub fn xa_air_pwf_memo_bits_of_p(ins: Val, m: Val) -> Val {
    let args = xa_air_inst_args(ins);
    if (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.val.bits") {
        if pairp(args) {
            (if tail(args).is_none() { xa_air_opt_licm_sink_var_is_p(head(args), m) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Classifies the occurrences os of memo parameter m (position k of the block named hn): `(x w keeps)` with x the block
/// of its single nil test `(= (W i64) (l.val.bits m))` (w = its index) and keeps the occurrences outside the test and
/// the self edges (into hn at k); nil when m has a second test or a parameter-fact read.
pub fn xa_air_pwf_memo_classify(os: Val, m: Val, hn: Val, k: i64, blocks: Vec<Val>, st: Val) -> Val {
    if os.is_none() {
        st
    } else {
        let o = head(os);
        let where_ = nth(2, o);
        if (pairp(where_) && (head(where_) == hn) && (tail(where_) == k)) {
            xa_air_pwf_memo_classify(tail(os), m, hn, k, blocks, st)
        } else if (numberp(where_) &&
            (where_ >= 0) &&
            (nth(0, st) < 0) &&
            al_truthy(&(xa_air_pwf_memo_bits_of_p(al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, nth(1, o))), where_), m)))) {
            xa_air_pwf_memo_classify(tail(os), m, hn, k, blocks, vec![nth(1, o), where_, nth(2, st)])
        } else if (numberp(where_) && (where_ == -2)) {
            None
        } else {
            xa_air_pwf_memo_classify(tail(os), m, hn, k, blocks, vec![nth(0, st), nth(1, st), cons(o, nth(2, st))])
        }
    }
}

/// Raw parameter position of the pure memo parameter at position k of header block h (see the section header), or -1.
/// The memo m is pure when it has no parameter fact (nil must fit it), it is read only by one nil test (see
/// xa-air-pwf-memo-test-pos) and by the not-nil arm of that test, and every edge passing it back into h passes the raw
/// parameter unchanged too (xa-air-pwf-memo-pairs-ok-p).
pub fn xa_air_pwf_memo_raw_pos(h: i64, k: i64, blocks: Vec<Val>, blkidx: Val, unsafe_: Val) -> i64 {
    let hb = al_vec_ref(blocks, h);
    let ps = xa_air_blk_params(hb);
    let m = if ((k < xa_list_len(ps)) && (xa_air_v_param_facts(nth(k, ps))).is_none()) {
        xa_air_v_param_name(nth(k, ps))
    } else {
        None
    };
    let cl = if m.is_none() {
        None
    } else {
        xa_air_pwf_memo_classify((xa_air_pwf_memo_occ(blocks, 0, blocks.len(), map_put(HashMap::new(), m, true), None)).get(m), m, xa_air_blk_name(hb), k, blocks, vec![-1, -1, None])
    };
    let pr = if (cl.is_none() || (nth(0, cl) < 0) || (nth(2, cl)).is_none() || pairp(tail(nth(2, cl)))) {
        -1
    } else {
        xa_air_pwf_memo_test_pos(nth(0, cl), nth(1, cl), head(nth(2, cl)), m, ps, blocks, blkidx, unsafe_)
    };
    if ((pr >= 0) &&
        al_truthy(&(xa_air_pwf_memo_pairs_ok_p(blocks, 0, blocks.len(), xa_air_blk_name(hb), k, pr, m, xa_air_v_param_name(nth(pr, ps)))))) {
        pr
    } else {
        -1
    }
}

/// True when every edge into the block named hn that passes the memo m at position k also passes the raw parameter
/// rn at position pr, checked over the terminators of blocks[b..nb): the memo then always boxes the current raw value,
/// or is nil.
pub fn xa_air_pwf_memo_pairs_ok_p(blocks: Vec<Val>, b: i64, nb: i64, hn: Val, k: i64, pr: i64, m: Val, rn: Val) -> Val {
    if (b >= nb) {
        true
    } else if al_truthy(&({
        let term = xa_air_blk_term(al_vec_ref(blocks, b));
        (
            (!term.is_none()) &&
            (!(al_truthy(&(xa_air_pwf_memo_pairs_ops_p(xa_air_term_args(term), hn, k, pr, m, rn)))))
        )
    })) {
        None
    } else {
        xa_air_pwf_memo_pairs_ok_p(blocks, al_wrap((b + 1)), nb, hn, k, pr, m, rn)
    }
}

/// xa-air-pwf-memo-pairs-ok-p over the terminator operands ops (`blk-ref` targets, alone or in a `sw-arm`).
pub fn xa_air_pwf_memo_pairs_ops_p(ops: Val, hn: Val, k: i64, pr: i64, m: Val, rn: Val) -> Val {
    if ops.is_none() {
        true
    } else {
        let op = head(ops);
        let br = (if al_eq(xa_air_v_op_tag(op), sym("blk-ref")) { op } else { (if (al_eq(xa_air_v_op_tag(op), sym("sw-arm")) &&
            al_eq(xa_air_v_op_tag(nth(2, op)), sym("blk-ref"))) { nth(2, op) } else { None }) });
        let args = (if ((!br.is_none()) && (nth(1, br) == hn)) { nth(2, br) } else { None });
        if al_truthy(&(if args.is_none() {
                true
            } else {
                if (!(al_truthy(&(xa_air_opt_licm_sink_var_is_p(nth(k, args), m))))) {
                    true
                } else {
                    xa_air_opt_licm_sink_var_is_p(nth(pr, args), rn)
                }
            })) {
            xa_air_pwf_memo_pairs_ops_p(tail(ops), hn, k, pr, m, rn)
        } else {
            None
        }
    }
}

/// Raw parameter position for the nil test at index w of block x and the single other read kp of the memo m: the test
/// is `(= (W i64) (l.val.bits m))`, `(= (C b1) (l.eq W (i 7)))` and the terminator `br C T F` of x (W and C read
/// nowhere else), x lies off every cycle (it runs at most once per call), and the arms qualify
/// (xa-air-pwf-memo-arms); else -1.
pub fn xa_air_pwf_memo_test_pos(x: i64, w: i64, kp: Val, m: Val, ps: Val, blocks: Vec<Val>, blkidx: Val, unsafe_: Val) -> i64 {
    let xb = al_vec_ref(blocks, x);
    let insts = xa_air_blk_insts(xb);
    let wn = xa_air_v_dst_name(xa_air_opt_licm_sink_dst(al_vec_ref(insts, w)));
    let term = xa_air_blk_term(xb);
    let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
    let cn = if ((!wn.is_none()) &&
            (xa_list_len(targs) == 3) &&
            al_eq(xa_air_v_op_tag(head(targs)), sym("var"))) {
        nth(1, head(targs))
    } else {
        None
    };
    let ow = if cn.is_none() {
        None
    } else {
        xa_air_pwf_memo_occ(blocks, 0, blocks.len(), map_put(map_put(HashMap::new(), wn, true), cn, true), None)
    };
    if (cn.is_none() || (!(xa_air_term_op(term).to_string() == "br"))) {
        -1
    } else if (!(al_truthy(&(xa_air_pwf_memo_eq7_p(ow.get(wn), wn, cn, insts, x))))) {
        -1
    } else if (!((xa_list_len(ow.get(cn)) == 1) && (nth(2, head(ow.get(cn))) == -1))) {
        -1
    } else if al_truthy(&(xa_air_opt_licm_sink_cyc_p(
        xa_air_opt_blk_succs_opt(xb, blkidx, None),
        x,
        -1,
        HashMap::new(),
        blocks,
        blkidx
    ))) {
        -1
    } else {
        xa_air_pwf_memo_arms(nth(1, targs), nth(2, targs), kp, m, ps, x, blocks, blkidx, unsafe_)
    }
}

/// True when the only read of wn (occurrences os) is `(= (C b1) (l.eq wn (i 7)))` in block x, C named cn.
pub fn xa_air_pwf_memo_eq7_p(os: Val, wn: Val, cn: Val, insts: Vec<Val>, x: i64) -> Val {
    let o = (if (xa_list_len(os) == 1) { head(os) } else { None });
    let i = (if ((!o.is_none()) && (nth(1, o) == x) && numberp(nth(2, o))) { nth(2, o) } else { -1 });
    let ins = (if (i >= 0) { al_vec_ref(insts, i) } else { None });
    let ds = (if ins.is_none() { None } else { xa_air_opt_licm_sink_dst(ins) });
    let args = (if ds.is_none() { None } else { xa_air_inst_args(ins) });
    if (!ds.is_none()) {
        if (xa_air_v_dst_name(ds) == cn) {
            if (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.eq") {
                if (xa_list_len(args) == 2) {
                    if al_truthy(&(xa_air_opt_licm_sink_var_is_p(head(args), wn))) {
                        xa_air_opt_licm_sink_imm_is_p(nth(1, args), 7)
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

/// Raw parameter position for the arms of the nil test in block x: the nil arm tr (a `blk-ref` without arguments)
/// holds exactly the box triple of a raw `f64` parameter of the header (ps; its position is the result), runs its
/// allocation where no raw pointer bits are live (it is not in the set unsafe) and joins the not-nil arm fr like m's
/// other read kp does (xa-air-pwf-memo-join-p); else -1.
pub fn xa_air_pwf_memo_arms(tr: Val, fr: Val, kp: Val, m: Val, ps: Val, x: i64, blocks: Vec<Val>, blkidx: Val, unsafe_: Val) -> i64 {
    let t0 = if (al_eq(xa_air_v_op_tag(tr), sym("blk-ref")) && (nth(2, tr)).is_none()) {
        blkidx.get(nth(1, tr))
    } else {
        None
    };
    let ti = (if (t0.is_none() || unsafe_.contains_key(t0)) { None } else { t0 });
    let fi = (if al_eq(xa_air_v_op_tag(fr), sym("blk-ref")) { blkidx.get(nth(1, fr)) } else { None });
    let tb = (if ti.is_none() { None } else { al_vec_ref(blocks, ti) });
    let tis = (if tb.is_none() { None } else { xa_air_blk_insts(tb) });
    let bx = if ((!tis.is_none()) && (tis.len() == 3)) {
        xa_air_opt_licm_sink_box_at(tis, 0, 3)
    } else {
        None
    };
    let xv = (if bx.is_none() { None } else { nth(3, xa_air_inst_args(tis[1])) });
    let pr = if al_eq(xa_air_v_op_tag(xv), sym("var")) {
        xa_air_pwf_memo_ppos(ps, nth(1, xv), 0)
    } else {
        -1
    };
    if ((pr >= 0) &&
        (!fi.is_none()) &&
        ((xa_air_v_param_type(nth(pr, ps))).to_string() == "f64") &&
        al_truthy(&(xa_air_pwf_memo_join_p(xa_air_blk_term(tb), head(bx), fr, fi, kp, m, x, blocks)))) {
        pr
    } else {
        -1
    }
}

/// True when the nil arm's terminator tterm joins the not-nil arm fr (block fi) as m's other read kp does: either kp
/// is m passed at position q of x's edge into fr and tterm jumps to fr with the same arguments but the box r at q, or
/// kp is `ret m`, the whole of fr (entered from x without arguments), and tterm returns r.
pub fn xa_air_pwf_memo_join_p(tterm: Val, r: Val, fr: Val, fi: i64, kp: Val, m: Val, x: i64, blocks: Vec<Val>) -> Val {
    let where_ = nth(2, kp);
    let top = (if tterm.is_none() { "" } else { xa_air_term_op(tterm).to_string() });
    let targs = (if tterm.is_none() { None } else { xa_air_term_args(tterm) });
    let fb = al_vec_ref(blocks, fi);
    let fterm = xa_air_blk_term(fb);
    let fargs = (if fterm.is_none() { None } else { xa_air_term_args(fterm) });
    if (pairp(where_) &&
        (nth(1, kp) == x) &&
        (head(where_) == nth(1, fr)) &&
        (top == "jump") &&
        (xa_list_len(targs) == 1) &&
        al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")) &&
        (nth(1, head(targs)) == nth(1, fr))) {
        xa_air_pwf_memo_same_args(nth(2, fr), nth(2, head(targs)), tail(where_), 0, m, r)
    } else if ((where_ == -1) &&
        (nth(1, kp) == fi) &&
        (nth(2, fr)).is_none() &&
        (top == "ret") &&
        (xa_list_len(targs) == 1) &&
        al_truthy(&(xa_air_opt_licm_sink_var_is_p(head(targs), r)))) {
        if (xa_air_blk_insts(fb).len() == 0) {
            if (xa_air_term_op(fterm).to_string() == "ret") {
                (if (xa_list_len(fargs) == 1) { xa_air_opt_licm_sink_var_is_p(head(fargs), m) } else { None })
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

/// True when the edge argument lists xs (of the test block) and ys (of the nil arm) agree everywhere but at position
/// q (counting from k), where xs passes m and ys passes r.
pub fn xa_air_pwf_memo_same_args(xs: Val, ys: Val, q: i64, k: i64, m: Val, r: Val) -> Val {
    if (xs.is_none() && ys.is_none()) {
        true
    } else if (xs.is_none() || ys.is_none()) {
        None
    } else if (k == q) {
        if al_truthy(&(xa_air_opt_licm_sink_var_is_p(head(xs), m))) {
            if al_truthy(&(xa_air_opt_licm_sink_var_is_p(head(ys), r))) {
                xa_air_pwf_memo_same_args(tail(xs), tail(ys), q, al_wrap((k + 1)), m, r)
            } else {
                None
            }
        } else {
            None
        }
    } else {
        if (head(xs) == head(ys)) {
            xa_air_pwf_memo_same_args(tail(xs), tail(ys), q, al_wrap((k + 1)), m, r)
        } else {
            None
        }
    }
}

/// True when every occurrence among os that lies in block b or s is an edge argument into block hn at position k.
pub fn xa_air_pwf_memo_only_p(os: Val, b: i64, s: i64, hn: Val, k: i64) -> Val {
    if os.is_none() {
        true
    } else if ((!(nth(1, head(os)) == b)) && (!(nth(1, head(os)) == s))) {
        xa_air_pwf_memo_only_p(tail(os), b, s, hn, k)
    } else if al_truthy(&({
        let w = nth(2, head(os));
        (pairp(w) && ((head(w) == hn) && (tail(w) == k)))
    })) {
        xa_air_pwf_memo_only_p(tail(os), b, s, hn, k)
    } else {
        None
    }
}

/// Set of the blocks of the occurrence records os.
pub fn xa_air_pwf_memo_blks(os: Val, acc: Val) -> Val {
    if os.is_none() {
        acc
    } else {
        xa_air_pwf_memo_blks(tail(os), map_put(acc, nth(1, head(os)), true))
    }
}

/// True when a walk over successors from the blocks wl reaches a block of the set us without entering block b: the box
/// defined in b (read in us) is then still live where the walk starts (the header), so a nil memo there could give
/// one value two boxes. A path through b meets a fresh definition of the box instead.
pub fn xa_air_pwf_memo_live_p(wl: Val, b: i64, us: Val, seen: Val, blocks: Vec<Val>, blkidx: Val) -> Val {
    if wl.is_none() {
        None
    } else if ((head(wl) == b) || seen.contains_key(head(wl))) {
        xa_air_pwf_memo_live_p(tail(wl), b, us, seen, blocks, blkidx)
    } else if us.contains_key(head(wl)) {
        true
    } else {
        xa_air_pwf_memo_live_p(xa_rev_prepend(xa_air_opt_blk_succs_opt(al_vec_ref(blocks, head(wl)), blkidx, None), tail(wl)), b, us, map_put(seen, head(wl), true), blocks, blkidx)
    }
}

/// True when block b is the only predecessor in the list ps.
pub fn xa_air_pwf_memo_sole_pred_p(ps: Val, b: i64) -> Val {
    if ps.is_none() {
        true
    } else if (head(ps) == b) {
        xa_air_pwf_memo_sole_pred_p(tail(ps), b)
    } else {
        None
    }
}

/// Memo-nil edges of box candidate c among its occurrences os (all occurrences: oc): `(s hn k r xr pr)` for each edge
/// argument r of block s at position k into block hn whose parameter there is a pure memo pairing the raw position pr
/// (cache mc: "h:k" -> pr), when s is r's block or its single successor, r has no other read in either, and r is dead
/// at hn (xa-air-pwf-memo-live-p). Prepended to acc; returns `(acc . mc)`.
pub fn xa_air_pwf_memo_cand(c: Val, os: Val, oc: Val, blocks: Vec<Val>, blkidx: Val, preds: Val, mc: Val, unsafe_: Val, acc: Val) -> Val {
    if os.is_none() {
        cons(acc, mc)
    } else {
        let where_ = nth(2, head(os));
        let s = nth(1, head(os));
        let h = (if pairp(where_) { blkidx.get(head(where_)) } else { None });
        let key = if h.is_none() {
            ""
        } else {
            concat(number_to_string(h), concat(":", number_to_string(tail(where_))))
        };
        let pr = (if h.is_none() { -1 } else { (if mc.contains_key(key) { mc.get(key) } else { xa_air_pwf_memo_raw_pos(h, tail(where_), blocks, blkidx, unsafe_) }) });
        let xop = nth(
            3,
            xa_air_inst_args(al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, nth(2, c))), al_wrap((nth(3, c) + 1))))
        );
        let xr = (if al_eq(xa_air_v_op_tag(xop), sym("var")) { nth(1, xop) } else { None });
        let ok = if (pr >= 0) {
            if (!xr.is_none()) {
                if al_truthy(&(if (s == nth(2, c)) {
                        true
                    } else {
                        (if pairp(preds.get(s)) { xa_air_pwf_memo_sole_pred_p(preds.get(s), nth(2, c)) } else { None })
                    })) {
                    if al_truthy(&(xa_air_pwf_memo_only_p(oc.get(nth(0, c)), nth(2, c), s, head(where_), tail(where_)))) {
                        (!(al_truthy(&(xa_air_pwf_memo_live_p(vec![h], nth(2, c), xa_air_pwf_memo_blks(oc.get(nth(0, c)), HashMap::new()), HashMap::new(), blocks, blkidx)))))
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
        xa_air_pwf_memo_cand(c, tail(os), oc, blocks, blkidx, preds, (if h.is_none() { mc } else { map_put(mc, key, pr) }), unsafe_, if al_truthy(&(ok)) {
            cons(vec![s, head(where_), tail(where_), nth(0, c), xr, pr], acc)
        } else {
            acc
        })
    }
}

/// Memo-nil plan over the candidates: block -> list of its edges `(s hn k r xr pr)` (xa-air-pwf-memo-cand).
pub fn xa_air_pwf_memo_plan(cands: Val, oc: Val, blocks: Vec<Val>, blkidx: Val, preds: Val, mc: Val, unsafe_: Val, acc: Val) -> Val {
    if cands.is_none() {
        acc
    } else {
        let r = xa_air_pwf_memo_cand(head(cands), oc.get(nth(0, head(cands))), oc, blocks, blkidx, preds, mc, unsafe_, None);
        xa_air_pwf_memo_plan(tail(cands), oc, blocks, blkidx, preds, tail(r), unsafe_, xa_air_pwf_memo_group(head(r), acc))
    }
}

/// args with position k replaced by v (from position i).
pub fn xa_air_pwf_memo_set_nth(args: Val, k: i64, v: Val, i: i64, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else if (i == k) {
        xa_air_pwf_memo_set_nth(tail(args), k, v, al_wrap((i + 1)), cons(v, acc))
    } else {
        xa_air_pwf_memo_set_nth(tail(args), k, v, al_wrap((i + 1)), cons(head(args), acc))
    }
}

/// Edge arguments args into block hn with each memo-nil edge of es that matches (its box at k, its raw value at pr)
/// passing the nil constant nv at k.
pub fn xa_air_pwf_memo_rw_args(hn: Val, args: Val, es: Val, nv: Val) -> Val {
    if es.is_none() {
        args
    } else if al_truthy(&({
        let e = head(es);
        if (nth(1, e) == hn) {
            if al_truthy(&(xa_air_opt_licm_sink_var_is_p(nth(nth(2, e), args), nth(3, e)))) {
                xa_air_opt_licm_sink_var_is_p(nth(nth(5, e), args), nth(4, e))
            } else {
                None
            }
        } else {
            None
        }
    })) {
        xa_air_pwf_memo_rw_args(hn, xa_air_pwf_memo_set_nth(args, nth(2, head(es)), vec![sym("var"), nv], 0, None), tail(es), nv)
    } else {
        xa_air_pwf_memo_rw_args(hn, args, tail(es), nv)
    }
}

/// Terminator operand op with the memo-nil edges es applied: a `blk-ref` (alone or as a `sw-arm` target) gets its
/// arguments rewritten (xa-air-pwf-memo-rw-args); any other operand is returned as is.
pub fn xa_air_pwf_memo_rw_op(op: Val, es: Val, nv: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("blk-ref")) {
        vec![sym("blk-ref"), nth(1, op), xa_air_pwf_memo_rw_args(nth(1, op), nth(2, op), es, nv)]
    } else if (al_eq(xa_air_v_op_tag(op), sym("sw-arm")) &&
        al_eq(xa_air_v_op_tag(nth(2, op)), sym("blk-ref"))) {
        let br = nth(2, op);
        vec![
            sym("sw-arm"),
            nth(1, op),
            vec![sym("blk-ref"), nth(1, br), xa_air_pwf_memo_rw_args(nth(1, br), nth(2, br), es, nv)]
        ]
    } else {
        op
    }
}

/// Terminator operands ops with the memo-nil edges es applied (xa-air-pwf-memo-rw-op).
pub fn xa_air_pwf_memo_rw_ops(ops: Val, es: Val, nv: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        xa_air_pwf_memo_rw_ops(tail(ops), es, nv, cons(xa_air_pwf_memo_rw_op(head(ops), es, nv), acc))
    }
}

/// Applies the memo-nil plan to blocks[b..nb): each planned block ends with a fresh `(h.const nil)` that its edges pass
/// (names from id, kept clear of valtbl). Returns the new block vector.
pub fn xa_air_pwf_memo_apply(blocks: Vec<Val>, b: i64, nb: i64, plan: Val, valtbl: Val, id: i64, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let es = plan.get(b);
        if es.is_none() {
            xa_air_pwf_memo_apply(blocks, al_wrap((b + 1)), nb, plan, valtbl, id, cons(blk, acc))
        } else {
            let fr = xa_air_opt_fresh_var("kn_", id, valtbl);
            let insts = xa_air_blk_insts(blk);
            let term = xa_air_blk_term(blk);
            let nc = xa_air_mk_inst(
                vec![vec![head(fr), "val"]],
                "h.const",
                vec![vec![sym("imm-nil")]],
                vec![vec!["tag", 7]],
                None,
                None
            );
            let ninsts = xa_air_list_to_vec(xa_append_fast(xa_air_opt_licm_vec_to_list(insts, al_wrap((insts.len() - 1)), None), vec![nc]));
            let nterm = xa_air_mk_term(
                xa_air_term_op(term),
                xa_air_pwf_memo_rw_ops(xa_air_term_args(term), es, head(fr), None),
                xa_air_term_src(term),
                xa_air_term_attrs(term)
            );
            xa_air_pwf_memo_apply(blocks, al_wrap((b + 1)), nb, plan, valtbl, tail(fr), cons(
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    ninsts,
                    nterm,
                    xa_air_blk_attrs(blk)
                ),
                acc
            ))
        }
    }
}

/// Blocks with the memo-nil edges of the candidates applied (see the section header), or blocks itself; no re-boxing
/// site may sit in a block of the set unsafe (xa-air-pwf-gc-unsafe).
pub fn xa_air_pwf_memo_run(blocks: Vec<Val>, nb: i64, cands: Val, blkidx: Val, valtbl: Val, unsafe_: Val) -> Val {
    let oc = xa_air_pwf_memo_occ(blocks, 0, nb, xa_air_sroa_defs_dsts(cands, HashMap::new()), None);
    let plan = xa_air_pwf_memo_plan(cands, oc, blocks, blkidx, nth(0, xa_air_opt_blks_pri(blocks, blkidx)), HashMap::new(), unsafe_, HashMap::new());
    if (plan.len() == 0) {
        blocks
    } else {
        xa_air_pwf_memo_apply(blocks, 0, nb, plan, valtbl, 0, None)
    }
}

/// True when a value of type ty is raw bits that a moving GC does not update: anything but `val` (rooted), `b1` and
/// `ptr` (which never crosses a block, rule P1).
pub fn xa_air_pwf_gc_raw_ty_p(ty: Val) -> Val {
    let s = ty.to_string();
    (!((s == "val") || (s == "b1") || (s == "ptr")))
}

/// True when an operand is an immediate within the low 3 tag bits (0..7).
pub fn xa_air_pwf_gc_low_imm_p(op: Val) -> Val {
    (
        al_eq(xa_air_v_op_tag(op), sym("imm-i")) &&
        (numberp(xa_air_v_op_arg1(op)) && ((xa_air_v_op_arg1(op) >= 0) && (xa_air_v_op_arg1(op) <= 7)))
    )
}

/// True when instruction ins (opcode opstr) yields pointer bits: `l.val.bits` of a `val` not proven a non-pointer (by
/// its facts in valtbl or a definition in the set np), `l.ptr.to.i64`, the heap pointer or limit, or any other non-load
/// instruction with a tainted operand (set tm), except `(l.and w m)` with 0 <= m <= 7: an object moves to another
/// 8-aligned address, so its tag bits stay.
pub fn xa_air_pwf_gc_taints_p(ins: Val, opstr: Val, tm: Val, np: Val, valtbl: Val) -> Val {
    let args = xa_air_inst_args(ins);
    if (opstr == "l.val.bits") {
        let a = (if pairp(args) { head(args) } else { None });
        (
            al_eq(xa_air_v_op_tag(a), sym("var")) &&
            (
                (!np.contains_key(xa_air_v_op_arg1(a))) &&
                (!(al_truthy(&(xa_air_opt_licm_nonptr_facts_p(xa_air_opt_licm_facts_of(xa_air_v_op_arg1(a), valtbl))))))
            )
        )
    } else if ((opstr == "l.ptr.to.i64") || (opstr == "l.hp.get") || (opstr == "l.hl.get")) {
        true
    } else if (al_truthy(&(string_eq_at(opstr, 0, "l.load"))) || (opstr == "l.tc.load")) {
        None
    } else if ((opstr == "l.and") &&
        pairp(args) &&
        pairp(tail(args)) &&
        (al_truthy(&(xa_air_pwf_gc_low_imm_p(head(args)))) ||
            al_truthy(&(xa_air_pwf_gc_low_imm_p(nth(1, args)))))) {
        None
    } else {
        xa_air_l_r1w_any_tainted_p(args, tm)
    }
}

/// tm with every raw-typed destination of ds added.
pub fn xa_air_pwf_gc_taint_dsts(ds: Val, tm: Val) -> Val {
    if ds.is_none() {
        tm
    } else if al_truthy(&(xa_air_pwf_gc_raw_ty_p(xa_air_v_param_type(head(ds))))) {
        xa_air_pwf_gc_taint_dsts(tail(ds), map_put(tm, xa_air_v_dst_name(head(ds)), true))
    } else {
        xa_air_pwf_gc_taint_dsts(tail(ds), tm)
    }
}

/// Taint of the instructions insts[i..n) (see xa-air-pwf-gc-taints-p), added to tm.
pub fn xa_air_pwf_gc_taint_insts(insts: Vec<Val>, i: i64, n: i64, tm: Val, np: Val, valtbl: Val) -> Val {
    if (i >= n) {
        tm
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        xa_air_pwf_gc_taint_insts(insts, al_wrap((i + 1)), n, if (pairp(ds) &&
                al_truthy(&(xa_air_pwf_gc_taints_p(ins, xa_air_opt_licm_opstr(xa_air_inst_op(ins)), tm, np, valtbl)))) {
            xa_air_pwf_gc_taint_dsts(ds, tm)
        } else {
            tm
        }, np, valtbl)
    }
}

/// tm with each raw-typed parameter of ps added whose edge argument (args, in order) is tainted.
pub fn xa_air_pwf_gc_taint_params(ps: Val, args: Val, tm: Val) -> Val {
    if (ps.is_none() || args.is_none()) {
        tm
    } else if (al_truthy(&(xa_air_pwf_gc_raw_ty_p(xa_air_v_param_type(head(ps))))) &&
        al_truthy(&(xa_air_l_r1w_tainted_op_p(head(args), tm)))) {
        xa_air_pwf_gc_taint_params(tail(ps), tail(args), map_put(tm, xa_air_v_param_name(head(ps)), true))
    } else {
        xa_air_pwf_gc_taint_params(tail(ps), tail(args), tm)
    }
}

/// Taint of the block parameters fed by the edges among terminator operands ops (`blk-ref` and `sw-arm` targets).
pub fn xa_air_pwf_gc_taint_edges(ops: Val, tm: Val, blocks: Vec<Val>, blkidx: Val) -> Val {
    if ops.is_none() {
        tm
    } else {
        let op = head(ops);
        if al_eq(xa_air_v_op_tag(op), sym("blk-ref")) {
            let bi = blkidx.get(nth(1, op));
            xa_air_pwf_gc_taint_edges(tail(ops), if bi.is_none() {
                tm
            } else {
                xa_air_pwf_gc_taint_params(xa_air_blk_params(al_vec_ref(blocks, bi)), nth(2, op), tm)
            }, blocks, blkidx)
        } else if al_eq(xa_air_v_op_tag(op), sym("sw-arm")) {
            xa_air_pwf_gc_taint_edges(cons(nth(2, op), tail(ops)), tm, blocks, blkidx)
        } else {
            xa_air_pwf_gc_taint_edges(tail(ops), tm, blocks, blkidx)
        }
    }
}

/// Set of the `val`s that non-pointer instructions (xa-air-opt-licm-nonptr-def-p) define in insts[i..n), added to acc.
pub fn xa_air_pwf_gc_np_insts(insts: Vec<Val>, i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_opt_licm_sink_dst(ins);
        xa_air_pwf_gc_np_insts(insts, al_wrap((i + 1)), n, if ((!ds.is_none()) &&
                al_truthy(&(xa_air_opt_licm_nonptr_def_p(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), xa_air_inst_args(ins))))) {
            map_put(acc, xa_air_v_dst_name(ds), true)
        } else {
            acc
        })
    }
}

/// xa-air-pwf-gc-np-insts over blocks[b..nb).
pub fn xa_air_pwf_gc_np_blks(blocks: Vec<Val>, b: i64, nb: i64, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_pwf_gc_np_blks(blocks, al_wrap((b + 1)), nb, xa_air_pwf_gc_np_insts(insts, 0, insts.len(), acc))
    }
}

/// One taint round over blocks[b..nb): instructions in order, then the edges into block parameters.
pub fn xa_air_pwf_gc_taint_blks(blocks: Vec<Val>, b: i64, nb: i64, tm: Val, np: Val, valtbl: Val, blkidx: Val) -> Val {
    if (b >= nb) {
        tm
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let tm1 = xa_air_pwf_gc_taint_insts(insts, 0, insts.len(), tm, np, valtbl);
        let term = xa_air_blk_term(blk);
        xa_air_pwf_gc_taint_blks(blocks, al_wrap((b + 1)), nb, if term.is_none() {
            tm1
        } else {
            xa_air_pwf_gc_taint_edges(xa_air_term_args(term), tm1, blocks, blkidx)
        }, np, valtbl, blkidx)
    }
}

/// Taint set of a function: the raw values that may hold moving-GC pointer bits, a fixpoint of
/// xa-air-pwf-gc-taint-blks (the set only grows); np is xa-air-pwf-gc-np-blks of the whole function.
pub fn xa_air_pwf_gc_taint(blocks: Vec<Val>, nb: i64, np: Val, valtbl: Val, blkidx: Val, tm: Val) -> Val {
    let tm1 = xa_air_pwf_gc_taint_blks(blocks, 0, nb, tm, np, valtbl, blkidx);
    if (tm1.len() == tm.len()) {
        tm1
    } else {
        xa_air_pwf_gc_taint(blocks, nb, np, valtbl, blkidx, tm1)
    }
}

/// Tainted operands among ops (edge arguments included) that the set def does not hold, added to the set acc.
pub fn xa_air_pwf_gc_exposed_ops(ops: Val, tm: Val, def: Val, acc: Val) -> Val {
    if ops.is_none() {
        acc
    } else {
        let op = head(ops);
        if (!pairp(op)) {
            xa_air_pwf_gc_exposed_ops(tail(ops), tm, def, acc)
        } else if al_eq(head(op), sym("var")) {
            xa_air_pwf_gc_exposed_ops(tail(ops), tm, def, if (tm.contains_key(nth(1, op)) && (!(def.contains_key(nth(1, op))))) {
                map_put(acc, nth(1, op), true)
            } else {
                acc
            })
        } else if al_eq(head(op), sym("blk-ref")) {
            xa_air_pwf_gc_exposed_ops(xa_rev_prepend(nth(2, op), tail(ops)), tm, def, acc)
        } else if al_eq(head(op), sym("sw-arm")) {
            xa_air_pwf_gc_exposed_ops(cons(nth(2, op), tail(ops)), tm, def, acc)
        } else {
            xa_air_pwf_gc_exposed_ops(tail(ops), tm, def, acc)
        }
    }
}

/// Set of the destination names of ds added to acc.
pub fn xa_air_pwf_gc_def_dsts(ds: Val, acc: Val) -> Val {
    if ds.is_none() {
        acc
    } else {
        xa_air_pwf_gc_def_dsts(tail(ds), map_put(acc, xa_air_v_dst_name(head(ds)), true))
    }
}

/// `(ub . db)` of a block from insts[i..n) and its terminator term: ub the tainted values it reads before any
/// definition in the block (its parameters count as read), db the names its instructions define.
pub fn xa_air_pwf_gc_ubdb(insts: Vec<Val>, i: i64, n: i64, term: Val, tm: Val, ub: Val, db: Val) -> Val {
    if (i >= n) {
        cons(
            if term.is_none() {
                ub
            } else {
                xa_air_pwf_gc_exposed_ops(xa_air_term_args(term), tm, db, ub)
            },
            db
        )
    } else {
        let ins = al_vec_ref(insts, i);
        xa_air_pwf_gc_ubdb(insts, al_wrap((i + 1)), n, term, tm, xa_air_pwf_gc_exposed_ops(xa_air_inst_args(ins), tm, db, ub), xa_air_pwf_gc_def_dsts(xa_air_inst_dsts(ins), db))
    }
}

/// Union of the live-in sets lin of the blocks of the successor list ss, added to acc.
pub fn xa_air_pwf_gc_out(ss: Val, lin: Val, acc: Val) -> Val {
    if ss.is_none() {
        acc
    } else {
        let s = lin.get(head(ss));
        xa_air_pwf_gc_out(tail(ss), lin, if s.is_none() {
            acc
        } else {
            xa_air_opt_licm_optional_loop(map_keys(s), HashMap::new(), acc)
        })
    }
}

/// Tainted values live at the top of block b, after its parameters: ub(b) and the values live out of b that b does
/// not define (ubdm: block -> `(ub . db)`, lin: block -> live-in set).
pub fn xa_air_pwf_gc_top(b: i64, blocks: Vec<Val>, blkidx: Val, ubdm: Val, lin: Val) -> Val {
    let ud = ubdm.get(b);
    xa_air_opt_licm_optional_loop(
        map_keys(xa_air_pwf_gc_out(xa_air_opt_blk_succs_opt(al_vec_ref(blocks, b), blkidx, None), lin, HashMap::new())),
        tail(ud),
        head(ud)
    )
}

/// One backward liveness round over the block list ord; returns `(lin . changed)`. A block's live-in set is its top
/// set (xa-air-pwf-gc-top) without its own parameters; the sets only grow.
pub fn xa_air_pwf_gc_live_round(ord: Val, blocks: Vec<Val>, blkidx: Val, ubdm: Val, lin: Val, changed: Val) -> Val {
    if ord.is_none() {
        cons(lin, changed)
    } else {
        let b = head(ord);
        let top = xa_air_pwf_gc_top(b, blocks, blkidx, ubdm, lin);
        let in_ = xa_air_opt_licm_optional_loop(
            map_keys(top),
            xa_be_leaf_nnz_pmap(xa_air_blk_params(al_vec_ref(blocks, b)), HashMap::new()),
            HashMap::new()
        );
        let old = lin.get(b);
        if (in_.len() > (if old.is_none() { 0 } else { old.len() })) {
            xa_air_pwf_gc_live_round(tail(ord), blocks, blkidx, ubdm, map_put(lin, b, in_), true)
        } else {
            xa_air_pwf_gc_live_round(tail(ord), blocks, blkidx, ubdm, lin, changed)
        }
    }
}

/// Fixpoint of xa-air-pwf-gc-live-round.
pub fn xa_air_pwf_gc_live_fix(ord: Val, blocks: Vec<Val>, blkidx: Val, ubdm: Val, lin: Val) -> Val {
    let r = xa_air_pwf_gc_live_round(ord, blocks, blkidx, ubdm, lin, None);
    if al_truthy(&(tail(r))) {
        xa_air_pwf_gc_live_fix(ord, blocks, blkidx, ubdm, head(r))
    } else {
        head(r)
    }
}

/// Block -> `(ub . db)` map (xa-air-pwf-gc-ubdb) of the blocks of the list ord.
pub fn xa_air_pwf_gc_ubdm(ord: Val, blocks: Vec<Val>, tm: Val, acc: Val) -> Val {
    if ord.is_none() {
        acc
    } else {
        let blk = al_vec_ref(blocks, head(ord));
        let insts = xa_air_blk_insts(blk);
        xa_air_pwf_gc_ubdm(tail(ord), blocks, tm, map_put(acc, head(ord), xa_air_pwf_gc_ubdb(insts, 0, insts.len(), xa_air_blk_term(blk), tm, HashMap::new(), HashMap::new())))
    }
}

/// Set of the blocks of ord whose top (xa-air-pwf-gc-top) holds a live tainted value, added to acc.
pub fn xa_air_pwf_gc_unsafe_set(ord: Val, blocks: Vec<Val>, blkidx: Val, ubdm: Val, lin: Val, acc: Val) -> Val {
    if ord.is_none() {
        acc
    } else {
        xa_air_pwf_gc_unsafe_set(tail(ord), blocks, blkidx, ubdm, lin, if ((xa_air_pwf_gc_top(head(ord), blocks, blkidx, ubdm, lin)).len() > 0) {
            map_put(acc, head(ord), true)
        } else {
            acc
        })
    }
}

/// Blocks where a new allocation at the top would be a safepoint crossed by raw pointer bits (taint set tm): after a
/// moving GC there, such a value would still hold the object's old address. rpo is the reachable block order.
pub fn xa_air_pwf_gc_unsafe(rpo: Val, blocks: Vec<Val>, blkidx: Val, tm: Val) -> Val {
    let ord = reverse(rpo);
    let ubdm = xa_air_pwf_gc_ubdm(ord, blocks, tm, HashMap::new());
    xa_air_pwf_gc_unsafe_set(ord, blocks, blkidx, ubdm, xa_air_pwf_gc_live_fix(ord, blocks, blkidx, ubdm, HashMap::new()), HashMap::new())
}

/// Wrapping-safe signed 64-bit interval addition or subtraction of two known intervals `(lo . hi)`, else nil.
/// Pre-checks all bounds against `[-2^63, 2^63-1]` before adding/subtracting and enforces `lo <= hi`.
pub fn xa_air_opt_l_dp_srng_binop(sub_p: Val, ra: Val, rb: Val) -> Val {
    if (ra.is_none() ||
        rb.is_none() ||
        head(ra).is_none() ||
        tail(ra).is_none() ||
        head(rb).is_none() ||
        tail(rb).is_none()) {
        None
    } else {
        let alo = head(ra);
        let ahi = tail(ra);
        let blo = head(rb);
        let bhi = tail(rb);
        if (!(al_truthy(&(xa_air_opt_kb_word_p(alo))) &&
            al_truthy(&(xa_air_opt_kb_word_p(ahi))) &&
            (alo <= ahi) &&
            al_truthy(&(xa_air_opt_kb_word_p(blo))) &&
            al_truthy(&(xa_air_opt_kb_word_p(bhi))) &&
            (blo <= bhi))) {
            None
        } else if al_truthy(&(sub_p)) {
            if (((bhi <= 0) || (alo >= (-9223372036854775808 + bhi))) &&
                ((blo >= 0) || (ahi <= (9223372036854775807 + blo)))) {
                let lo = (alo - bhi);
                let hi = (ahi - blo);
                if ((lo <= hi) && (lo >= -9223372036854775808) && (hi <= 9223372036854775807)) {
                    cons(lo, hi)
                } else {
                    None
                }
            } else {
                None
            }
        } else if (((blo >= 0) || (alo >= (-9223372036854775808 - blo))) &&
            ((bhi <= 0) || (ahi <= (9223372036854775807 - bhi)))) {
            let lo = (alo + blo);
            let hi = (ahi + bhi);
            if ((lo <= hi) && (lo >= -9223372036854775808) && (hi <= 9223372036854775807)) {
                cons(lo, hi)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Binds `i64` block parameter names in `params` to their edge argument intervals evaluated under `srng0`.
pub fn xa_air_opt_l_dp_bind_params(params: Val, eargs: Val, srng0: Val, srng: Val) -> Val {
    if (params.is_none() || eargs.is_none()) {
        srng
    } else {
        let p = head(params);
        let pn = xa_air_v_param_name(p);
        let ty = xa_air_v_param_type(p).to_string();
        let r = (if (ty == "i64") { xa_air_opt_l_dp_op_srng(head(eargs), srng0) } else { None });
        let s1 = if r.is_none() {
            (if srng.contains_key(pn) { map_del(srng, pn) } else { srng })
        } else {
            map_put(srng, pn, r)
        };
        xa_air_opt_l_dp_bind_params(tail(params), tail(eargs), srng0, s1)
    }
}

/// Computes the interval hull of two `(lo . hi)` intervals (nil = unbounded endpoint or top).
// local
fn xa_air_opt_l_dp_rng_hull(r1: Val, r2: Val) -> Val {
    if (r1.is_none() || r2.is_none()) {
        None
    } else {
        let l1 = head(r1);
        let h1 = tail(r1);
        let l2 = head(r2);
        let h2 = tail(r2);
        let lo = (if (l1.is_none() || l2.is_none()) { None } else { (if (l1 < l2) { l1 } else { l2 }) });
        let hi = (if (h1.is_none() || h2.is_none()) { None } else { (if (h1 > h2) { h1 } else { h2 }) });
        if (lo.is_none() && hi.is_none()) {
            None
        } else {
            cons(lo, hi)
        }
    }
}

/// Tail-recursive key walk joining two `srng` interval maps into their sound intersection hull.
// local
fn xa_air_opt_l_dp_srng_join_loop(ks: Val, s1: Val, s2: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let h = (if s2.contains_key(k) { xa_air_opt_l_dp_rng_hull(s1.get(k), s2.get(k)) } else { None });
        xa_air_opt_l_dp_srng_join_loop(tail(ks), s1, s2, (if h.is_none() { acc } else { map_put(acc, k, h) }))
    }
}

/// Sound interval-map join across two predecessor CFG edges.
// local
fn xa_air_opt_l_dp_srng_join(s1: Val, s2: Val) -> Val {
    if al_eq(s1, s2) {
        s1
    } else if ((s1.len() == 0) || (s2.len() == 0)) {
        HashMap::new()
    } else if (s1.len() <= s2.len()) {
        xa_air_opt_l_dp_srng_join_loop(map_keys(s1), s1, s2, HashMap::new())
    } else {
        xa_air_opt_l_dp_srng_join_loop(map_keys(s2), s2, s1, HashMap::new())
    }
}

/// Collects all backedge predecessors of `tid` (predecessors other than `from-b`).
pub fn xa_air_opt_l_dp_back_preds(ps: Val, from_b: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else if (head(ps) == from_b) {
        xa_air_opt_l_dp_back_preds(tail(ps), from_b, acc)
    } else {
        xa_air_opt_l_dp_back_preds(tail(ps), from_b, cons(head(ps), acc))
    }
}

/// True when `blk` has only `jump`/`br`/`ret`/`trap`/`unreachable` terminators and zero `h.case`/`h.catch.enter` ops.
// local
fn xa_air_opt_l_dp_loop_blk_ok_p(blk: Val) -> Val {
    let tm = xa_air_blk_term(blk);
    let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
    if ((top == "jump") ||
            (top == "br") ||
            (top == "ret") ||
            (top == "trap") ||
            (top == "unreachable")) {
        xa_air_opt_su_no_abn_insts_p(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len())
    } else {
        None
    }
}

/// Backward BFS from backedge predecessors `wl` to collect a bounded natural loop body (<= 32 blocks) dominated by `tid`.
// local
fn xa_air_opt_l_dp_collect_bfs(wl: Val, tid: Val, preds_m: Val, idom: Val, blocks: Val, rpo_pos: Val, body: Val) -> Val {
    if wl.is_none() {
        body
    } else {
        let b = head(wl);
        if body.contains_key(b) {
            xa_air_opt_l_dp_collect_bfs(tail(wl), tid, preds_m, idom, blocks, rpo_pos, body)
        } else if ((body.len() >= 32) ||
            (xa_air_opt_rn_get(rpo_pos, b)).is_none() ||
            (!(al_truthy(&(xa_air_v_dom_p(tid, b, idom))))) ||
            (!(al_truthy(&(xa_air_opt_l_dp_loop_blk_ok_p(al_vec_ref(blocks, b))))))) {
            None
        } else {
            let ps = (if (b == tid) { None } else { preds_m.get(b) });
            xa_air_opt_l_dp_collect_bfs(append(ps, tail(wl)), tid, preds_m, idom, blocks, rpo_pos, map_put(body, b, true))
        }
    }
}

/// Inserts block id `b` into ascending `rpo-pos`-sorted list `xs`.
// local
fn xa_air_opt_l_dp_ins_rpo(b: Val, xs: Val, rpo_pos: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(cons(b, acc))
    } else {
        let rb = xa_air_opt_rn_get(rpo_pos, b);
        let rx = xa_air_opt_rn_get(rpo_pos, head(xs));
        if ((!rb.is_none()) && (!rx.is_none()) && (rb < rx)) {
            xa_rev_prepend(acc, cons(b, xs))
        } else {
            xa_air_opt_l_dp_ins_rpo(b, tail(xs), rpo_pos, cons(head(xs), acc))
        }
    }
}

/// Sorts block IDs `ks` in ascending RPO rank order.
// local
fn xa_air_opt_l_dp_sort_rpo(ks: Val, rpo_pos: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_air_opt_l_dp_sort_rpo(tail(ks), rpo_pos, xa_air_opt_l_dp_ins_rpo(head(ks), acc, rpo_pos, None))
    }
}

/// Returns the sole `blk-ref` to `tname` in block `bid`'s `jump`/`br` terminator, or nil if absent or ambiguous.
// local
fn xa_air_opt_l_dp_sole_bref(bid: Val, tname: Val, blocks: Val) -> Val {
    let tm = xa_air_blk_term(al_vec_ref(blocks, bid));
    let op = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
    let args = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    if ((op == "jump") &&
        pairp(args) &&
        al_eq(xa_air_v_op_tag(head(args)), sym("blk-ref")) &&
        (xa_air_v_op_arg1(head(args)) == tname)) {
        head(args)
    } else if ((op == "br") && pairp(args) && pairp(tail(args)) && pairp(tail(tail(args)))) {
        let t1 = nth(1, args);
        let f1 = nth(2, args);
        let mt = (al_eq(xa_air_v_op_tag(t1), sym("blk-ref")) && (xa_air_v_op_arg1(t1) == tname));
        let mf = (al_eq(xa_air_v_op_tag(f1), sym("blk-ref")) && (xa_air_v_op_arg1(f1) == tname));
        if (al_truthy(&(mt)) && (!al_truthy(&(mf)))) {
            t1
        } else if (al_truthy(&(mf)) && (!al_truthy(&(mt)))) {
            f1
        } else {
            None
        }
    } else {
        None
    }
}

/// Finds the defining `(op a b)` comparison for SSA name `cname` in `blk` (or fallback `cmp-m`), else nil.
// local
fn xa_air_opt_l_dp_find_cmp_loop(insts: Vec<Val>, i: i64, cname: Val) -> Val {
    if (i < 0) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        if (pairp(ds) && tail(ds).is_none() && (xa_air_v_dst_name(head(ds)) == cname)) {
            let op = xa_air_inst_op(ins).to_string();
            let as_ = xa_air_inst_args(ins);
            if (al_truthy(&(xa_air_opt_l_cmp_op_p(op))) && pairp(as_) && pairp(tail(as_))) {
                vec![op, head(as_), nth(1, as_)]
            } else {
                None
            }
        } else {
            xa_air_opt_l_dp_find_cmp_loop(insts, al_wrap((i - 1)), cname)
        }
    }
}

/// Returns constant step `K > 0` (<= 1048576) if `arg` is `(l.add p K)` defined in `blk`, else nil.
// local
fn xa_air_opt_l_dp_find_step_loop(insts: Vec<Val>, i: i64, vn: Val, pn: Val) -> Val {
    if (i < 0) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        if (pairp(ds) && tail(ds).is_none() && (xa_air_v_dst_name(head(ds)) == vn)) {
            let op = xa_air_inst_op(ins).to_string();
            let as_ = xa_air_inst_args(ins);
            if ((op == "l.add") && pairp(as_) && pairp(tail(as_))) {
                let a = head(as_);
                let b = nth(1, as_);
                if (al_eq(xa_air_v_op_tag(a), sym("var")) &&
                    (xa_air_v_op_arg1(a) == pn) &&
                    al_eq(xa_air_v_op_tag(b), sym("imm-i")) &&
                    numberp(xa_air_v_op_arg1(b)) &&
                    (!f64p(xa_air_v_op_arg1(b))) &&
                    (xa_air_v_op_arg1(b) > 0) &&
                    (xa_air_v_op_arg1(b) <= 1048576)) {
                    xa_air_v_op_arg1(b)
                } else if (al_eq(xa_air_v_op_tag(b), sym("var")) &&
                    (xa_air_v_op_arg1(b) == pn) &&
                    al_eq(xa_air_v_op_tag(a), sym("imm-i")) &&
                    numberp(xa_air_v_op_arg1(a)) &&
                    (!f64p(xa_air_v_op_arg1(a))) &&
                    (xa_air_v_op_arg1(a) > 0) &&
                    (xa_air_v_op_arg1(a) <= 1048576)) {
                    xa_air_v_op_arg1(a)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            xa_air_opt_l_dp_find_step_loop(insts, al_wrap((i - 1)), vn, pn)
        }
    }
}

/// Derives a candidate upper bound for `pn` on backedge `bp -> tid` (from `bp`'s own branch guard or `tid`'s header guard).
// local
fn xa_air_opt_l_dp_be_cand_hi(bp: Val, tid: Val, tname: Val, pn: Val, k: Val, body_set: Val, base_srng: Val, cmp_m: Val, blocks: Val, blkidx: Val, valtbl: Val) -> Val {
    let bblk = al_vec_ref(blocks, bp);
    let tm = xa_air_blk_term(bblk);
    let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
    let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    let bref = xa_air_opt_l_dp_sole_bref(bp, tname, blocks);
    let ea = (if bref.is_none() { None } else { xa_air_v_op_arg2(bref) });
    let ba = (if (pairp(ea) && (k < xa_list_len(ea))) { nth(k, ea) } else { None });
    let bav = if ((!ba.is_none()) && al_eq(xa_air_v_op_tag(ba), sym("var"))) {
        xa_air_v_op_arg1(ba)
    } else {
        None
    };
    let bi = xa_air_blk_insts(bblk);
    if bav.is_none() {
        None
    } else if ((top == "br") && al_eq(xa_air_v_op_tag(head(targs)), sym("var"))) {
        let cn = xa_air_v_op_arg1(head(targs));
        let ci0 = xa_air_opt_l_dp_find_cmp_loop(bi, al_wrap((bi.len() - 1)), cn);
        let ci = (if ci0.is_none() { cmp_m.get(cn) } else { ci0 });
        let pol = (xa_air_v_op_arg1(nth(1, targs)) == tname);
        let sr1 = (if pairp(ci) { xa_air_opt_l_dp_srng_edge(ci, pol, valtbl, base_srng) } else { None });
        let r = (if sr1.is_none() { None } else { sr1.get(bav) });
        if (pairp(r) && (!tail(r).is_none())) {
            tail(r)
        } else {
            None
        }
    } else {
        let step = xa_air_opt_l_dp_find_step_loop(bi, al_wrap((bi.len() - 1)), bav, pn);
        let hblk = al_vec_ref(blocks, tid);
        let htm = xa_air_blk_term(hblk);
        let htargs = if ((!htm.is_none()) && (xa_air_term_op(htm).to_string() == "br")) {
            xa_air_term_args(htm)
        } else {
            None
        };
        if (step.is_none() || htargs.is_none() || (!(al_eq(xa_air_v_op_tag(head(htargs)), sym("var"))))) {
            None
        } else {
            let hcn = xa_air_v_op_arg1(head(htargs));
            let hi = xa_air_blk_insts(hblk);
            let hci0 = xa_air_opt_l_dp_find_cmp_loop(hi, al_wrap((hi.len() - 1)), hcn);
            let hci = (if hci0.is_none() { cmp_m.get(hcn) } else { hci0 });
            let tid1 = blkidx.get(xa_air_v_op_arg1(nth(1, htargs)));
            let fid1 = blkidx.get(xa_air_v_op_arg1(nth(2, htargs)));
            let in_t = ((!tid1.is_none()) && body_set.contains_key(tid1));
            let in_f = ((!fid1.is_none()) && body_set.contains_key(fid1));
            if (hci.is_none() || al_eq(in_t, in_f)) {
                None
            } else {
                let sr1 = xa_air_opt_l_dp_srng_edge(hci, in_t, valtbl, base_srng);
                let r = sr1.get(pn);
                if (pairp(r) && (!tail(r).is_none()) && (tail(r) <= (4611686018427387903 - step))) {
                    (tail(r) + step)
                } else {
                    None
                }
            }
        }
    }
}

/// Computes the max candidate upper bound across all backedges `bps` for param `pn` (nil if any backedge has none).
// local
fn xa_air_opt_l_dp_all_be_hi(bps: Val, tid: Val, tname: Val, pn: Val, k: Val, body_set: Val, base_srng: Val, cmp_m: Val, blocks: Val, blkidx: Val, valtbl: Val, cur: Val) -> Val {
    if bps.is_none() {
        cur
    } else {
        let h = xa_air_opt_l_dp_be_cand_hi(head(bps), tid, tname, pn, k, body_set, base_srng, cmp_m, blocks, blkidx, valtbl);
        if (h.is_none() || (h > 4611686018427387903)) {
            None
        } else {
            xa_air_opt_l_dp_all_be_hi(tail(bps), tid, tname, pn, k, body_set, base_srng, cmp_m, blocks, blkidx, valtbl, (if (h > cur) { h } else { cur }))
        }
    }
}

/// Builds candidate `(elo . H)` intervals for `i64` loop params of `tid` with non-negative entry bounds.
// local
fn xa_air_opt_l_dp_cand_params(params: Val, eargs: Val, k: i64, tid: Val, tname: Val, bps: Val, body_set: Val, base_srng: Val, cmp_m: Val, blocks: Val, blkidx: Val, valtbl: Val, acc: Val) -> Val {
    if (params.is_none() || eargs.is_none()) {
        acc
    } else {
        let p = head(params);
        let pn = xa_air_v_param_name(p);
        let ty = xa_air_v_param_type(p).to_string();
        let er = (if (ty == "i64") { xa_air_opt_l_dp_op_srng(head(eargs), base_srng) } else { None });
        let h = if (pairp(er) &&
                (!head(er).is_none()) &&
                (head(er) >= 0) &&
                (!tail(er).is_none()) &&
                (tail(er) <= 4611686018427387903)) {
            xa_air_opt_l_dp_all_be_hi(bps, tid, tname, pn, k, body_set, base_srng, cmp_m, blocks, blkidx, valtbl, tail(er))
        } else {
            None
        };
        xa_air_opt_l_dp_cand_params(tail(params), tail(eargs), al_wrap((k + 1)), tid, tname, bps, body_set, base_srng, cmp_m, blocks, blkidx, valtbl, (if h.is_none() { acc } else { map_put(acc, pn, cons(head(er), h)) }))
    }
}

/// Steps `srng` and `cmp-m` across all instructions of one block inside loop-IV post-fixpoint verification.
// local
fn xa_air_opt_l_dp_vfy_insts(insts: Vec<Val>, i: i64, n: i64, srng: Val, cmp_m: Val, valtbl: Val) -> Val {
    if (i >= n) {
        cons(srng, cmp_m)
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let attrs = xa_air_inst_attrs(ins);
        if (pairp(ds) && tail(ds).is_none() && attrs.is_none()) {
            let d0 = xa_air_v_dst_name(head(ds));
            let dty = xa_air_v_param_type(head(ds)).to_string();
            let op = xa_air_inst_op(ins).to_string();
            let as_ = xa_air_inst_args(ins);
            let sr1 = (if (dty == "i64") { xa_air_opt_l_dp_srng_inst(d0, op, as_, valtbl, srng) } else { srng });
            let cm1 = if ((dty == "b1") &&
                    al_truthy(&(xa_air_opt_l_cmp_op_p(op))) &&
                    pairp(as_) &&
                    pairp(tail(as_)) &&
                    al_truthy(&(xa_air_opt_l_dp_i64_op_p(head(as_), valtbl))) &&
                    al_truthy(&(xa_air_opt_l_dp_i64_op_p(nth(1, as_), valtbl)))) {
                map_put(cmp_m, d0, vec![op, head(as_), nth(1, as_)])
            } else {
                cmp_m
            };
            xa_air_opt_l_dp_vfy_insts(insts, al_wrap((i + 1)), n, sr1, cm1, valtbl)
        } else {
            xa_air_opt_l_dp_vfy_insts(insts, al_wrap((i + 1)), n, srng, cmp_m, valtbl)
        }
    }
}

/// Checks every candidate param `(pn . (elo . H))` in `cand-m` against backedge args `ea` under `esrng`, updating `ok-m`.
// local
fn xa_air_opt_l_dp_vfy_be(params: Val, ea: Val, cand_m: Val, esrng: Val, ok_m: Val) -> Val {
    if (params.is_none() || ea.is_none()) {
        ok_m
    } else {
        let pn = xa_air_v_param_name(head(params));
        let want = cand_m.get(pn);
        let ok1 = if (want.is_none() || (!al_truthy(&(ok_m.get(pn))))) {
            ok_m
        } else {
            {
                let got = xa_air_opt_l_dp_op_srng(head(ea), esrng);
                if (pairp(got) &&
                    (!head(got).is_none()) &&
                    (!tail(got).is_none()) &&
                    (head(got) >= head(want)) &&
                    (tail(got) <= tail(want))) {
                    ok_m
                } else {
                    map_put(ok_m, pn, None)
                }
            }
        };
        xa_air_opt_l_dp_vfy_be(tail(params), tail(ea), cand_m, esrng, ok1)
    }
}

/// True when block `b` has a predecessor inside `body-set` with `rpo-pos[p] >= rpo-pos[b]` (nested loop header).
// local
fn xa_air_opt_l_dp_nested_hdr_p(ps: Val, b: Val, body_set: Val, rpo_pos: Val) -> Val {
    if ps.is_none() {
        None
    } else if (body_set.contains_key(head(ps)) &&
        al_truthy(&({
            let rp = xa_air_opt_rn_get(rpo_pos, head(ps));
            let rb = xa_air_opt_rn_get(rpo_pos, b);
            ((!rp.is_none()) && ((!rb.is_none()) && (rp >= rb)))
        }))) {
        true
    } else {
        xa_air_opt_l_dp_nested_hdr_p(tail(ps), b, body_set, rpo_pos)
    }
}

/// Finds the unique non-backedge entry pred of nested header `b` inside `body-set`, or nil.
// local
fn xa_air_opt_l_dp_nested_entry(ps: Val, b: Val, body_set: Val, rpo_pos: Val, found: Val) -> Val {
    if ps.is_none() {
        found
    } else {
        let p = head(ps);
        let rp = xa_air_opt_rn_get(rpo_pos, p);
        let rb = xa_air_opt_rn_get(rpo_pos, b);
        if ((!rp.is_none()) && (!rb.is_none()) && (rp < rb)) {
            if (found.is_none() && body_set.contains_key(p)) {
                xa_air_opt_l_dp_nested_entry(tail(ps), b, body_set, rpo_pos, p)
            } else {
                None
            }
        } else {
            xa_air_opt_l_dp_nested_entry(tail(ps), b, body_set, rpo_pos, found)
        }
    }
}

/// Pushes one active edge `(bref, esrng)` during loop-IV verification (checking backedges to `tid`, joining body targets).
// local
fn xa_air_opt_l_dp_vfy_edge(bref: Val, esrng: Val, tid: Val, params: Val, cand_m: Val, body_set: Val, nest_m: Val, cfg: Val, in_m: Val, ok_m: Val) -> Val {
    let blocks = al_at(cfg, 0);
    let blkidx = al_at(cfg, 1);
    let s = if (pairp(bref) && al_eq(xa_air_v_op_tag(bref), sym("blk-ref"))) {
        blkidx.get(xa_air_v_op_arg1(bref))
    } else {
        None
    };
    if s.is_none() {
        cons(in_m, ok_m)
    } else if (s == tid) {
        cons(in_m, xa_air_opt_l_dp_vfy_be(params, xa_air_v_op_arg2(bref), cand_m, esrng, ok_m))
    } else if (!body_set.contains_key(s)) {
        cons(in_m, ok_m)
    } else {
        let sblk = al_vec_ref(blocks, s);
        let es1 = if nest_m.contains_key(s) {
            xa_air_opt_l_sbpos_del_params(xa_air_blk_params(sblk), esrng)
        } else {
            xa_air_opt_l_dp_bind_params(xa_air_blk_params(sblk), xa_air_v_op_arg2(bref), esrng, esrng)
        };
        let old = in_m.get(s);
        let jn = (if old.is_none() { es1 } else { xa_air_opt_l_dp_srng_join(old, es1) });
        cons(map_put(in_m, s, jn), ok_m)
    }
}

/// Walks blocks `rpo` in RPO order to verify candidate invariants `cand-m` across all reachable loop backedges.
// local
fn xa_air_opt_l_dp_vfy_walk(rpo: Val, tid: Val, params: Val, cand_m: Val, body_set: Val, nest_m: Val, cfg: Val, in_m: Val, cmp_m: Val, ok_m: Val, depth: i64) -> Val {
    if rpo.is_none() {
        ok_m
    } else {
        let b = head(rpo);
        let blocks = al_at(cfg, 0);
        let preds_m = al_at(cfg, 3);
        let idom = al_at(cfg, 4);
        let valtbl = al_at(cfg, 5);
        let rpo_pos = al_at(cfg, 6);
        let sb0 = in_m.get(b);
        if sb0.is_none() {
            xa_air_opt_l_dp_vfy_walk(tail(rpo), tid, params, cand_m, body_set, nest_m, cfg, in_m, cmp_m, ok_m, depth)
        } else {
            let blk = al_vec_ref(blocks, b);
            let sb = if ((!(b == tid)) && nest_m.contains_key(b) && (depth > 0)) {
                {
                    let ep = xa_air_opt_l_dp_nested_entry(preds_m.get(b), b, body_set, rpo_pos, None);
                    if ((!ep.is_none()) && al_truthy(&(xa_air_opt_l_dp_loop_entry_p(ep, b, preds_m, idom)))) {
                        xa_air_opt_l_dp_loop_srng_rec(ep, b, cfg, sb0, cmp_m, al_wrap((depth - 1)))
                    } else {
                        sb0
                    }
                }
            } else {
                sb0
            };
            let ir = xa_air_opt_l_dp_vfy_insts(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), sb, cmp_m, valtbl);
            let sb1 = head(ir);
            let cm1 = tail(ir);
            let tm = xa_air_blk_term(blk);
            let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
            let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
            if ((top == "jump") && pairp(targs)) {
                let r = xa_air_opt_l_dp_vfy_edge(head(targs), sb1, tid, params, cand_m, body_set, nest_m, cfg, in_m, ok_m);
                xa_air_opt_l_dp_vfy_walk(tail(rpo), tid, params, cand_m, body_set, nest_m, cfg, head(r), cm1, tail(r), depth)
            } else if ((top == "br") &&
                pairp(targs) &&
                pairp(tail(targs)) &&
                pairp(tail(tail(targs))) &&
                al_eq(xa_air_v_op_tag(head(targs)), sym("var"))) {
                let ci = cm1.get(xa_air_v_op_arg1(head(targs)));
                let ev = if pairp(ci) {
                    xa_air_opt_l_dp_eval_srng_cmp(head(ci), nth(1, ci), nth(2, ci), sb1)
                } else {
                    None
                };
                let srt = (if pairp(ci) { xa_air_opt_l_dp_srng_edge(ci, true, valtbl, sb1) } else { sb1 });
                let srf = (if pairp(ci) { xa_air_opt_l_dp_srng_edge(ci, None, valtbl, sb1) } else { sb1 });
                let r1 = if al_eq(ev, sym("false")) {
                    cons(in_m, ok_m)
                } else {
                    xa_air_opt_l_dp_vfy_edge(nth(1, targs), srt, tid, params, cand_m, body_set, nest_m, cfg, in_m, ok_m)
                };
                let r2 = if al_eq(ev, sym("true")) {
                    r1
                } else {
                    xa_air_opt_l_dp_vfy_edge(nth(2, targs), srf, tid, params, cand_m, body_set, nest_m, cfg, head(r1), tail(r1))
                };
                xa_air_opt_l_dp_vfy_walk(tail(rpo), tid, params, cand_m, body_set, nest_m, cfg, head(r2), cm1, tail(r2), depth)
            } else {
                xa_air_opt_l_dp_vfy_walk(tail(rpo), tid, params, cand_m, body_set, nest_m, cfg, in_m, cm1, ok_m, depth)
            }
        }
    }
}

/// True when every backward/self edge `(p -> b)` in `body-set \ {tid}` satisfies `b dom p` (strictly reducible body).
// local
fn xa_air_opt_l_dp_reducible_preds_p(ps: Val, b: Val, rb: Val, body_set: Val, rpo_pos: Val, idom: Val) -> Val {
    if ps.is_none() {
        true
    } else {
        let p = head(ps);
        let rp = xa_air_opt_rn_get(rpo_pos, p);
        if (rp.is_none() ||
            (!body_set.contains_key(p)) ||
            ((rp >= rb) && (!(al_truthy(&(xa_air_v_dom_p(b, p, idom))))))) {
            None
        } else {
            xa_air_opt_l_dp_reducible_preds_p(tail(ps), b, rb, body_set, rpo_pos, idom)
        }
    }
}

/// Verifies strict reducibility across every non-header block in `loop-rpo` so one RPO pass is sound.
// local
fn xa_air_opt_l_dp_reducible_p(rpo: Val, tid: Val, preds_m: Val, body_set: Val, rpo_pos: Val, idom: Val) -> Val {
    if rpo.is_none() {
        true
    } else if (head(rpo) == tid) {
        xa_air_opt_l_dp_reducible_p(tail(rpo), tid, preds_m, body_set, rpo_pos, idom)
    } else {
        let b = head(rpo);
        let rb = xa_air_opt_rn_get(rpo_pos, b);
        if ((!rb.is_none()) &&
            al_truthy(&(xa_air_opt_l_dp_reducible_preds_p(preds_m.get(b), b, rb, body_set, rpo_pos, idom)))) {
            xa_air_opt_l_dp_reducible_p(tail(rpo), tid, preds_m, body_set, rpo_pos, idom)
        } else {
            None
        }
    }
}

/// Builds the set of nested loop headers inside `body-set` (excluding `tid` itself).
// local
fn xa_air_opt_l_dp_nest_map(rpo: Val, tid: Val, preds_m: Val, body_set: Val, rpo_pos: Val, acc: Val) -> Val {
    if rpo.is_none() {
        acc
    } else {
        let b = head(rpo);
        xa_air_opt_l_dp_nest_map(tail(rpo), tid, preds_m, body_set, rpo_pos, if ((!(b == tid)) &&
                al_truthy(&(xa_air_opt_l_dp_nested_hdr_p(preds_m.get(b), b, body_set, rpo_pos)))) {
            map_put(acc, b, true)
        } else {
            acc
        })
    }
}

/// Installs all `(k . v)` entries of `cand-m` into `srng` and initializes `ok-m` to all `t`.
// local
fn xa_air_opt_l_dp_seed_cand(ks: Val, cand_m: Val, srng: Val, ok_m: Val) -> Val {
    if ks.is_none() {
        cons(srng, ok_m)
    } else {
        let k = head(ks);
        xa_air_opt_l_dp_seed_cand(tail(ks), cand_m, map_put(srng, k, cand_m.get(k)), map_put(ok_m, k, true))
    }
}

/// Filters `cand-m` to only the keys that stayed `t` in `ok-m`.
// local
fn xa_air_opt_l_dp_keep_ok(ks: Val, cand_m: Val, ok_m: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        xa_air_opt_l_dp_keep_ok(tail(ks), cand_m, ok_m, (if al_truthy(&(ok_m.get(k))) { map_put(acc, k, cand_m.get(k)) } else { acc }))
    }
}

/// Verifies candidate loop-IV invariants `cand-m` by Tarski post-fixpoint check (re-verifying on partial failure).
// local
fn xa_air_opt_l_dp_vfy_fix(tid: Val, params: Val, loop_rpo: Val, body_set: Val, nest_m: Val, base_srng: Val, cand_m: Val, cmp_m: Val, cfg: Val, depth: i64) -> Val {
    if (cand_m.len() == 0) {
        base_srng
    } else {
        let seeded = xa_air_opt_l_dp_seed_cand(map_keys(cand_m), cand_m, base_srng, HashMap::new());
        let sr_hdr = head(seeded);
        let ok0 = tail(seeded);
        let ok1 = xa_air_opt_l_dp_vfy_walk(loop_rpo, tid, params, cand_m, body_set, nest_m, cfg, map_put(HashMap::new(), tid, sr_hdr), cmp_m, ok0, depth);
        let kept = xa_air_opt_l_dp_keep_ok(map_keys(cand_m), cand_m, ok1, HashMap::new());
        if (kept.len() == cand_m.len()) {
            sr_hdr
        } else {
            xa_air_opt_l_dp_vfy_fix(tid, params, loop_rpo, body_set, nest_m, base_srng, kept, cmp_m, cfg, depth)
        }
    }
}

/// Recursive bounded-depth prover for natural-loop header `tid` entered from `from-b`; returns updated `srng`.
// local
fn xa_air_opt_l_dp_loop_srng_rec(from_b: Val, tid: Val, cfg: Val, srng: Val, cmp_m: Val, depth: i64) -> Val {
    let blocks = al_at(cfg, 0);
    let blkidx = al_at(cfg, 1);
    let pred_cnt = al_at(cfg, 2);
    let preds_m = al_at(cfg, 3);
    let idom = al_at(cfg, 4);
    let valtbl = al_at(cfg, 5);
    let rpo_pos = al_at(cfg, 6);
    let hblk = al_vec_ref(blocks, tid);
    let tname = xa_air_blk_name(hblk);
    let params = xa_air_blk_params(hblk);
    let base = xa_air_opt_l_sbpos_del_params(params, srng);
    let all_ps = preds_m.get(tid);
    let bps = xa_air_opt_l_dp_back_preds(all_ps, from_b, None);
    let pc = pred_cnt.get(tid);
    let ebref = if (pairp(params) && pairp(bps) && (!pc.is_none()) && (pc == xa_list_len(all_ps))) {
        xa_air_opt_l_dp_sole_bref(from_b, tname, blocks)
    } else {
        None
    };
    if ebref.is_none() {
        base
    } else {
        let body_set = xa_air_opt_l_dp_collect_bfs(bps, tid, preds_m, idom, blocks, rpo_pos, map_put(HashMap::new(), tid, true));
        if (body_set.is_none() || (!al_truthy(&(xa_air_opt_l_dp_loop_blk_ok_p(hblk))))) {
            base
        } else {
            let cand_m = xa_air_opt_l_dp_cand_params(params, xa_air_v_op_arg2(ebref), 0, tid, tname, bps, body_set, base, cmp_m, blocks, blkidx, valtbl, HashMap::new());
            if (cand_m.len() == 0) {
                base
            } else {
                let loop_rpo = xa_air_opt_l_dp_sort_rpo(map_keys(body_set), rpo_pos, None);
                if (!(al_truthy(&(xa_air_opt_l_dp_reducible_p(loop_rpo, tid, preds_m, body_set, rpo_pos, idom))))) {
                    base
                } else {
                    let nest_m = xa_air_opt_l_dp_nest_map(loop_rpo, tid, preds_m, body_set, rpo_pos, HashMap::new());
                    xa_air_opt_l_dp_vfy_fix(tid, params, loop_rpo, body_set, nest_m, base, cand_m, cmp_m, cfg, depth)
                }
            }
        }
    }
}

/// Entry point called by `xa-air-opt-l-dp-push-edge` to seed proven inductive `i64` IV intervals at natural loop `tid`.
pub fn xa_air_opt_l_dp_loop_srng(from_b: Val, tid: Val, cfg: Val, srng: Val, cmp_m: Val) -> Val {
    xa_air_opt_l_dp_loop_srng_rec(from_b, tid, cfg, srng, cmp_m, 2)
}

/// Collect Alien function names targeted by `(export-c ...)` declarations into `acc` set.
// local
fn xa_air_l_expc_fn_set(exps: Val, acc: Val) -> Val {
    if exps.is_none() {
        acc
    } else {
        xa_air_l_expc_fn_set(tail(exps), map_put(acc, string_downcase(xa_ffi_exp_alien_fn(head(exps)).to_string()), true))
    }
}

/// Build lowercased set of Alien function names targeted by static `ffi-callback` declarations.
// local
fn xa_air_l_cb_fn_set(names: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        xa_air_l_cb_fn_set(tail(names), map_put(acc, string_downcase(head(names).to_string()), true))
    }
}

/// Attach `"mod-local"` to strictly private `def-` AIR functions (not entry, not hook, not `(export ...)`,
/// not `(export-c ...)`, not an `ffi-callback` target) so AIR-L may propagate closed-world call-site ranges.
// local
fn xa_air_l_tag_mod_locals_loop(fns: Val, locals: Val, exports: Val, expc_m: Val, cb_set: Val, tfn: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_).to_string();
        let dnm = string_downcase(nm);
        let attrs = xa_air_fn_attrs(fn_);
        let ok = if al_truthy(&(xa_sb_get_val(nm, locals))) {
            (
                (!(nm == tfn)) &&
                (
                    (!al_truthy(&(xa_air_l_cw_hook_name_p(nm)))) &&
                    (
                        (!(al_truthy(&(xa_sb_has_p(nm, exports))))) &&
                        (
                            (!expc_m.contains_key(dnm)) &&
                            (
                                (!cb_set.contains_key(dnm)) &&
                                (
                                    (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "entry"))))) &&
                                    (
                                        (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "ffi-export"))))) &&
                                        (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "mod-local")))))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        } else {
            None
        };
        let nfn = if al_truthy(&(ok)) {
            xa_air_mk_fn(
                xa_air_fn_name(fn_),
                xa_air_fn_params(fn_),
                xa_air_fn_rets(fn_),
                xa_air_fn_effects(fn_),
                xa_air_fn_caps(fn_),
                xa_air_fn_blocks(fn_),
                xa_air_fn_valtbl(fn_),
                xa_air_fn_valord(fn_),
                xa_air_fn_blkidx(fn_),
                cons("mod-local", attrs)
            )
        } else {
            fn_
        };
        xa_air_l_tag_mod_locals_loop(tail(fns), locals, exports, expc_m, cb_set, tfn, cons(nfn, acc))
    }
}

/// Tag strictly private `def-` AIR functions in `fns` with `"mod-local"` for closed-world seeding.
pub fn xa_air_l_tag_mod_locals(fns: Val, cmod: Val, tfn: Val, cb_map: Val) -> Val {
    let locals = xa_cmod_xcmlocals(cmod);
    let exports = xa_air_l_cw_export_set(xa_cmod_xcmexports(cmod), HashMap::new());
    let expc_m = xa_air_l_expc_fn_set(tail(xa_ffi_collect_decls(xa_cmod_xcmtops(cmod))), HashMap::new());
    let cb_set = xa_air_l_cb_fn_set(xa_obj_cb_fn_names(xa_ffi_collect_callbacks(cmod), None), HashMap::new());
    xa_air_l_tag_mod_locals_loop(fns, locals, exports, expc_m, cb_set, tfn, None)
}

/// Mark any `imm-sym` (and its checked wproof partner, if a worker symbol) in operand worklist `stk` as escaped.
pub fn xa_air_opt_kd_mark_esc_ops(stk: Val, esc_m: Val) -> Val {
    if stk.is_none() {
        esc_m
    } else {
        let a = head(stk);
        let r = tail(stk);
        let tg = xa_air_v_op_tag(a);
        if al_eq(tg, sym("imm-sym")) {
            let s = xa_air_v_op_arg1(a).to_string();
            let pt = xa_air_wproof_partner(s);
            let e1 = map_put(esc_m, s, true);
            xa_air_opt_kd_mark_esc_ops(r, (if pt.is_none() { e1 } else { map_put(e1, pt, true) }))
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_opt_kd_mark_esc_ops(xa_append_fast(xa_air_v_op_arg2(a), r), esc_m)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_opt_kd_mark_esc_ops(cons(nth(2, a), r), esc_m)
        } else {
            xa_air_opt_kd_mark_esc_ops(r, esc_m)
        }
    }
}

/// Collect constant integer values defined locally in a caller block (respecting destination width and l.fix.word tag masking).
pub fn xa_air_opt_kd_caller_consts(insts: Vec<Val>, i: i64, n: i64, cm: Val) -> Val {
    if (i >= n) {
        cm
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        let dn = (if (pairp(dsts) && tail(dsts).is_none()) { xa_air_v_dst_name(head(dsts)) } else { None });
        let dty = (if dn.is_none() { "" } else { xa_air_v_param_type(head(dsts)).to_string() });
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let tag0_p = xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(ins), "tag0");
        let ncm = (if dn.is_none() { cm } else { (if ((op == "h.const") &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")) &&
            al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(args)))))) { {
            let w = (8 * xa_air_v_op_arg1(head(args)));
            map_put(cm, dn, cons(w, w))
        } } else { (if ((op == "l.add") &&
            (dty == "i64") &&
            pairp(args) &&
            pairp(tail(args)) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-i")) &&
            (nth(1, args) == vec![sym("imm-i"), 0])) { {
            let w = xa_air_opt_kb_wrap(xa_air_v_op_arg1(nth(0, args)));
            map_put(cm, dn, cons(w, w))
        } } else { (if ((op == "l.fix.word") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-i"))) { {
            let w0 = xa_air_opt_kb_wrap(xa_air_v_op_arg1(head(args)));
            let w = (if al_truthy(&(tag0_p)) { w0 } else { xa_air_opt_kb_and(w0, -8) });
            map_put(cm, dn, cons(w, w))
        } } else { (if ((op == "l.fix.word") &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
            cm.contains_key(xa_air_v_op_arg1(head(args)))) { {
            let r = cm.get(xa_air_v_op_arg1(head(args)));
            if al_truthy(&(tag0_p)) {
                map_put(cm, dn, r)
            } else if (pairp(r) && (head(r) == tail(r))) {
                let w = xa_air_opt_kb_and(head(r), -8);
                map_put(cm, dn, cons(w, w))
            } else {
                cm
            }
        } } else { (if (((op == "l.val.bits") || (op == "h.refine")) &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
            cm.contains_key(xa_air_v_op_arg1(head(args)))) { map_put(cm, dn, cm.get(xa_air_v_op_arg1(head(args)))) } else { (if (op == "call.rt") { xa_word_kd_caller_u64_const(dn, args, cm) } else { cm }) }) }) }) }) }) });
        xa_air_opt_kd_caller_consts(insts, al_wrap((i + 1)), n, ncm)
    }
}

/// Resolve call argument operands under `cm` into a list of intervals (nil per unknown slot).
pub fn xa_air_opt_kd_eval_cargs(args: Val, cm: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        let a = head(args);
        let tg = xa_air_v_op_tag(a);
        let r = (if al_eq(tg, sym("var")) { cm.get(xa_air_v_op_arg1(a)) } else { (if al_eq(tg, sym("imm-i")) { {
            let w = xa_air_opt_kb_wrap(xa_air_v_op_arg1(a));
            cons(w, w)
        } } else { None }) });
        xa_air_opt_kd_eval_cargs(tail(args), cm, cons(r, acc))
    }
}

/// Join two equal-length interval lists elementwise.
pub fn xa_air_opt_kd_join_tuples(a: Val, b: Val, acc: Val) -> Val {
    if (a.is_none() || b.is_none()) {
        reverse(acc)
    } else {
        let x = head(a);
        let y = head(b);
        let j = if (x.is_none() || y.is_none()) {
            None
        } else {
            cons(
                (if (head(x) < head(y)) { head(x) } else { head(y) }),
                (if (tail(x) > tail(y)) { tail(x) } else { tail(y) })
            )
        };
        xa_air_opt_kd_join_tuples(tail(a), tail(b), cons(j, acc))
    }
}

/// Record one direct call's evaluated arg tuple `tup` into `seed-m` under `tgt`.
pub fn xa_air_opt_kd_add_one(tgt: Val, tup: Val, seed_m: Val) -> Val {
    if (!seed_m.contains_key(tgt)) {
        map_put(seed_m, tgt, tup)
    } else {
        let old = seed_m.get(tgt);
        if ((!(al_eq(old, sym("bad")))) && (xa_list_len(old) == xa_list_len(tup))) {
            map_put(seed_m, tgt, xa_air_opt_kd_join_tuples(old, tup, None))
        } else {
            map_put(seed_m, tgt, sym("bad"))
        }
    }
}

/// Record one external direct call to `tgt` (and its checked wproof fallback partner, if `tgt` is a worker symbol).
pub fn xa_air_opt_kd_add_seed(tgt: Val, tup: Val, seed_m: Val) -> Val {
    let sm1 = xa_air_opt_kd_add_one(tgt, tup, seed_m);
    let pt = xa_air_wproof_partner(tgt);
    if pt.is_none() {
        sm1
    } else {
        xa_air_opt_kd_add_one(pt, tup, sm1)
    }
}

/// Scan instructions of caller `self` for escapes and ALL direct calls (including self-calls, which are fresh activations).
// local
fn xa_air_opt_kd_scan_call_insts(insts: Vec<Val>, i: i64, n: i64, self_: Val, cm: Val, esc_m: Val, seed_m: Val) -> Val {
    if (i >= n) {
        cons(esc_m, seed_m)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        if ((op == "call") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
            xa_air_opt_kd_scan_call_insts(insts, al_wrap((i + 1)), n, self_, cm, xa_air_opt_kd_mark_esc_ops(tail(args), esc_m), xa_air_opt_kd_add_seed(xa_air_v_op_arg1(head(args)).to_string(), xa_air_opt_kd_eval_cargs(tail(args), cm, None), seed_m))
        } else {
            xa_air_opt_kd_scan_call_insts(insts, al_wrap((i + 1)), n, self_, cm, xa_air_opt_kd_mark_esc_ops(args, esc_m), seed_m)
        }
    }
}

/// Scan blocks `b..nb-1` of caller `self` for escapes and direct calls/tailcalls into `mod-local` callees.
// local
fn xa_air_opt_kd_scan_call_blks(blocks: Vec<Val>, b: i64, nb: i64, self_: Val, cm: Val, esc_m: Val, seed_m: Val) -> Val {
    if (b >= nb) {
        cons(esc_m, seed_m)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let cm1 = xa_air_opt_kd_caller_consts(insts, 0, insts.len(), cm);
        let ir = xa_air_opt_kd_scan_call_insts(insts, 0, insts.len(), self_, cm1, esc_m, seed_m);
        let term = xa_air_blk_term(blk);
        let top = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        if ((top == "tailcall") && pairp(targs) && al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))) {
            xa_air_opt_kd_scan_call_blks(blocks, al_wrap((b + 1)), nb, self_, cm1, xa_air_opt_kd_mark_esc_ops(tail(targs), head(ir)), xa_air_opt_kd_add_seed(xa_air_v_op_arg1(head(targs)).to_string(), xa_air_opt_kd_eval_cargs(tail(targs), cm1, None), tail(ir)))
        } else {
            xa_air_opt_kd_scan_call_blks(blocks, al_wrap((b + 1)), nb, self_, cm1, xa_air_opt_kd_mark_esc_ops(targs, head(ir)), tail(ir))
        }
    }
}

/// Scan all module functions `fns` for escapes and call-site constant seeds.
// local
fn xa_air_opt_kd_scan_fns(fns: Val, esc_m: Val, seed_m: Val) -> Val {
    if fns.is_none() {
        cons(esc_m, seed_m)
    } else {
        let fn_ = head(fns);
        let blks = xa_air_fn_blocks(fn_);
        let r = xa_air_opt_kd_scan_call_blks(blks, 0, blks.len(), xa_air_fn_name(fn_).to_string(), HashMap::new(), esc_m, seed_m);
        xa_air_opt_kd_scan_fns(tail(fns), head(r), tail(r))
    }
}

/// Tail-recursively mark any `(sym name)` or `(imm-sym name)` inside module `data` records as escaped.
pub fn xa_air_opt_kd_scan_data_stk(stk: Val, esc_m: Val) -> Val {
    if stk.is_none() {
        esc_m
    } else {
        let x = head(stk);
        let r = tail(stk);
        if (!pairp(x)) {
            xa_air_opt_kd_scan_data_stk(r, esc_m)
        } else if ((al_eq(head(x), sym("sym")) || al_eq(head(x), sym("imm-sym"))) && pairp(tail(x))) {
            xa_air_opt_kd_scan_data_stk(r, map_put(esc_m, head(tail(x)).to_string(), true))
        } else {
            xa_air_opt_kd_scan_data_stk(cons(head(x), cons(tail(x), r)), esc_m)
        }
    }
}

/// True when `fn` is an eligible non-entry, non-FFI `mod-local` candidate for KD seeding.
pub fn xa_air_opt_kd_mod_local_ok_p(fn_: Val) -> Val {
    let a = xa_air_fn_attrs(fn_);
    if al_truthy(&(xa_air_v_has_attr_p(a, "mod-local"))) {
        (
            (!(al_truthy(&(xa_air_v_has_attr_p(a, "entry"))))) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(a, "ffi-export")))))
        )
    } else {
        None
    }
}

/// Apply `xa-air-opt-kd-apply-one` across a list of AIR-L functions `fns`.
// local
fn xa_air_opt_kd_apply_mod_fns(fns: Val, kd_ctx: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_kd_apply_mod_fns(tail(fns), kd_ctx, cons(xa_air_opt_kd_apply_one(head(fns), kd_ctx), acc))
    }
}

/// Collect `(esc-m . seed-m)` for closed-world `mod-local` functions once across a module's functions + data,
/// attaching AIR-H relational `(prng . lsub)` IPA seeds under `'__hrel_ipa__` in `esc-m` when `fns` are AIR-H.
pub fn xa_air_opt_kd_collect_seeds(fns: Val, data: Val) -> Val {
    let sr = xa_air_opt_kd_scan_fns(fns, xa_air_opt_kd_scan_data_stk(data, HashMap::new()), HashMap::new());
    let hr = xa_air_ipa_hrel_mod(fns, data);
    if hr.is_none() {
        sr
    } else {
        cons(map_put(head(sr), sym("__hrel_ipa__"), hr), tail(sr))
    }
}

/// Return base function name only when `fn` is a compiler-generated `<base>__pwf` PTW twin (verified via `ipa-owner`), else `nm`.
// local
fn xa_air_opt_kd_pwf_owner(fn_: Val, nm: Val) -> Val {
    let n = nm.len();
    if ((n > 5) && al_truthy(&(string_eq_at(nm, al_wrap((n - 5)), "__pwf")))) {
        let base = (&nm[0..al_wrap((n - 5))] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if (xa_air_v_get_attr(xa_air_fn_attrs(fn_), "ipa-owner") == cons(true, base)) {
            base
        } else {
            nm
        }
    } else {
        nm
    }
}

/// Apply `xa-air-opt-kd-fn-seeded` (plus singleton-fix stamp and AIR-H relational/range seeds if present) to one AIR-L function `fn`.
pub fn xa_air_opt_kd_apply_one(fn_: Val, kd_ctx: Val) -> Val {
    if kd_ctx.is_none() {
        fn_
    } else {
        let nm = xa_air_fn_name(fn_).to_string();
        let bnm = xa_air_opt_kd_pwf_owner(fn_, nm);
        let ok_esc = ((!head(kd_ctx).contains_key(nm)) && (!head(kd_ctx).contains_key(bnm)));
        let ok_ml = (if al_truthy(&(ok_esc)) { xa_air_opt_kd_mod_local_ok_p(fn_) } else { None });
        let fn1 = if ((!al_truthy(&(ok_ml))) || (tail(kd_ctx).len() == 0) || (!tail(kd_ctx).contains_key(nm))) {
            fn_
        } else {
            {
                let tup = tail(kd_ctx).get(nm);
                if (pairp(tup) &&
                    (xa_list_len(tup) == xa_list_len(xa_air_fn_params(fn_))) &&
                    al_truthy(&(xa_air_l_has_nonnil_p(tup)))) {
                    let f0 = xa_air_opt_kd_fn_seeded(fn_, tup);
                    if al_eq(f0, fn_) {
                        fn_
                    } else {
                        xa_air_opt_kd_stamp_fix_fn(f0, tup)
                    }
                } else {
                    fn_
                }
            }
        };
        let hr = (if al_truthy(&(ok_ml)) { head(kd_ctx).get(sym("__hrel_ipa__")) } else { None });
        if hr.is_none() {
            fn1
        } else {
            xa_air_ipa_hrel_apply_one(fn1, bnm, hr)
        }
    }
}

/// Module-level pass: propagate closed-world external call-site constant ranges into non-escaping `mod-local` functions.
pub fn xa_air_opt_kd_mod_pass(fns: Val, data: Val) -> Val {
    let sr = xa_air_opt_kd_collect_seeds(fns, data);
    if (tail(sr).len() == 0) {
        fns
    } else {
        xa_air_opt_kd_apply_mod_fns(fns, sr, None)
    }
}

/// Meet two relational `len-sub` entries `(s_idx . K)` (`nil` = top, `'bot` = conflict).
// local
fn xa_air_ipa_lsub_meet(old: Val, new: Val) -> Val {
    if old.is_none() {
        new
    } else if (al_eq(old, sym("bot")) || al_eq(new, sym("bot"))) {
        sym("bot")
    } else if (pairp(old) && pairp(new) && (head(old) == head(new))) {
        cons(head(old), (if (tail(old) < tail(new)) { tail(old) } else { tail(new) }))
    } else {
        sym("bot")
    }
}

/// Find arg index `si` in `args` whose `ref:` root in `st` equals `rv`, or -1.
// local
fn xa_air_ipa_lsub_find_ref(args: Val, si: i64, rv: Val, st: Val) -> Val {
    if args.is_none() {
        -1
    } else if (al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
        (xa_air_opt_dp_ref_get(xa_air_v_op_arg1(head(args)), st) == rv)) {
        si
    } else {
        xa_air_ipa_lsub_find_ref(tail(args), al_wrap((si + 1)), rv, st)
    }
}

/// Merge one call/tailcall site's `lbv:` bounds into candidate `tgt` (and its wproof partner if any).
// local
fn xa_air_ipa_lsub_merge_args(tgt: Val, all_args: Val, rem: Val, j: i64, st: Val, nrel: Val, chg: Val) -> Val {
    if rem.is_none() {
        cons(nrel, chg)
    } else {
        let a = head(rem);
        let k = concat(tgt, ":", j.to_string());
        let old = nrel.get(k);
        let lbv = if al_eq(xa_air_v_op_tag(a), sym("var")) {
            st.get(concat("lbv:", xa_air_v_op_arg1(a)))
        } else {
            None
        };
        let si = (if pairp(lbv) { xa_air_ipa_lsub_find_ref(all_args, 0, head(lbv), st) } else { -1 });
        let nv = if al_eq(lbv, sym("top")) {
            old
        } else {
            xa_air_ipa_lsub_meet(old, (if (si >= 0) { cons(si, tail(lbv)) } else { sym("bot") }))
        };
        let c1 = (!(old == nv));
        xa_air_ipa_lsub_merge_args(tgt, all_args, tail(rem), al_wrap((j + 1)), st, (if al_truthy(&(c1)) { map_put(nrel, k, nv) } else { nrel }), (if al_truthy(&(chg)) { chg } else { c1 }))
    }
}

/// Public site merger for relational `len-sub` IPA (`xa-air-ipa-lsub-mod` and `xa-air-ipa-hrel-mod`).
pub fn xa_air_ipa_lsub_site(tgt: Val, args: Val, cands: Val, st: Val, nrel: Val, chg: Val) -> Val {
    let r1 = if cands.contains_key(tgt) {
        xa_air_ipa_lsub_merge_args(tgt, args, args, 0, st, nrel, chg)
    } else {
        cons(nrel, chg)
    };
    let pt = xa_air_wproof_partner(tgt);
    if ((!pt.is_none()) && cands.contains_key(pt)) {
        xa_air_ipa_lsub_merge_args(pt, args, args, 0, st, head(r1), tail(r1))
    } else {
        r1
    }
}

/// Seed block-0 `lbv:` entries for candidate `fn` from `rel-m` (`top-p` seeds unseen fixnum params as `'top` during fixpoint).
pub fn xa_air_ipa_lsub_seed_ps(nm: Val, ps: Val, j: i64, all_ps: Val, rel_m: Val, top_p: Val, st: Val) -> Val {
    if ps.is_none() {
        st
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let v = rel_m.get(concat(nm, ":", j.to_string()));
        let fix_p = xa_air_v_has_fact_p(xa_air_v_param_facts(p), "fix");
        let sp = if (al_truthy(&(fix_p)) && pairp(v) && (head(v) >= 0) && (head(v) < xa_list_len(all_ps))) {
            nth(head(v), all_ps)
        } else {
            None
        };
        let ok = if (!sp.is_none()) {
            {
                let sfs = xa_air_v_param_facts(sp);
                al_or(xa_air_opt_licm_str_kind_p(sfs), || xa_air_opt_licm_pvec_kind_p(sfs))
            }
        } else {
            None
        };
        let st1 = (if al_truthy(&(ok)) { map_put(st, concat("lbv:", pn), cons(xa_air_v_param_name(sp), tail(v))) } else { (if (al_truthy(&(top_p)) && al_truthy(&(fix_p)) && v.is_none()) { map_put(st, concat("lbv:", pn), sym("top")) } else { st }) });
        xa_air_ipa_lsub_seed_ps(nm, tail(ps), al_wrap((j + 1)), all_ps, rel_m, top_p, st1)
    }
}

/// Transfer instructions of one block for relational `len-sub` IPA.
// local
fn xa_air_ipa_lsub_insts(insts: Val, i: i64, n: i64, valtbl: Val, cands: Val, st: Val, nrel: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![st, nrel, chg]
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        let one = (pairp(dsts) && tail(dsts).is_none());
        let d0 = (if al_truthy(&(one)) { xa_air_v_dst_name(head(dsts)) } else { None });
        let dty = (if al_truthy(&(one)) { xa_air_v_param_type(head(dsts)).to_string() } else { "" });
        let st1 = (if (!al_truthy(&(one))) { st } else { (if ((op == "h.refine") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("var"))) { {
            let av = xa_air_v_op_arg1(head(args));
            let s1 = map_put(st, concat("ref:", d0), xa_air_opt_dp_ref_get(av, st));
            let lb = st.get(concat("lbv:", av));
            if lb.is_none() {
                s1
            } else {
                map_put(s1, concat("lbv:", d0), lb)
            }
        } } else { xa_air_opt_dp_track_rel(d0, dty, op, args, valtbl, st) }) });
        let mr = if (((op == "call") || (op == "call.u")) &&
                pairp(args) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
            xa_air_ipa_lsub_site(xa_air_v_op_arg1(head(args)).to_string(), tail(args), cands, st1, nrel, chg)
        } else {
            cons(nrel, chg)
        };
        xa_air_ipa_lsub_insts(insts, al_wrap((i + 1)), n, valtbl, cands, st1, head(mr), tail(mr))
    }
}

/// Whole-module relational `len-sub` IPA fixpoint (`lim <= len(s) - K`, `0 <= K <= 64`) over non-escaping `cands`.
pub fn xa_air_ipa_lsub_mod(fns: Val, pris: Val, cands: Val) -> Val {
    xa_air_ipa_lsub_fp(fns, pris, cands, HashMap::new(), 0)
}

/// Iterates AIR-L inter-procedural `len(s) - K` relational fixpoint (fail-closed at 12 rounds).
// local
fn xa_air_ipa_lsub_fp(fns: Val, pris: Val, cands: Val, rel_m: Val, rnd: i64) -> Val {
    if (rnd >= 12) {
        HashMap::new()
    } else {
        let r = xa_air_ipa_lsub_round(fns, pris, cands, rel_m, rel_m, None);
        if al_truthy(&(tail(r))) {
            xa_air_ipa_lsub_fp(fns, pris, cands, head(r), al_wrap((rnd + 1)))
        } else {
            head(r)
        }
    }
}

/// Runs one whole-module AIR-L `len(s) - K` propagation round across all functions.
// local
fn xa_air_ipa_lsub_round(fns: Val, pris: Val, cands: Val, rel_m: Val, nrel: Val, chg: Val) -> Val {
    if fns.is_none() {
        cons(nrel, chg)
    } else {
        let fn_ = head(fns);
        let pi = pris.get(xa_air_fn_name(fn_).to_string());
        let blks = xa_air_fn_blocks(fn_);
        let pc = if pi.is_none() {
            None
        } else {
            xa_air_opt_l_dp_pred_counts(blks, 0, blks.len(), xa_air_fn_blkidx(fn_), HashMap::new())
        };
        let r = if pi.is_none() {
            cons(nrel, chg)
        } else {
            xa_air_ipa_lsub_rpo(fn_, nth(0, pi), pi, pc, cands, rel_m, HashMap::new(), nrel, chg)
        };
        xa_air_ipa_lsub_round(tail(fns), pris, cands, rel_m, head(r), tail(r))
    }
}

/// Merges any terminator edges (`jump`/`br`/`switch`) targeting block 0 (`b0n`) into `rel-m` for candidate `nm`.
// local
fn xa_air_ipa_lsub_b0_ops(ops: Val, nm: Val, b0n: Val, cands: Val, st: Val, nrel: Val, chg: Val) -> Val {
    if ops.is_none() {
        cons(nrel, chg)
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(op).to_string() == b0n)) {
            let r = xa_air_ipa_lsub_site(nm, xa_air_v_op_arg2(op), cands, st, nrel, chg);
            xa_air_ipa_lsub_b0_ops(tail(ops), nm, b0n, cands, st, head(r), tail(r))
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_ipa_lsub_b0_ops(cons(nth(2, op), tail(ops)), nm, b0n, cands, st, nrel, chg)
        } else {
            xa_air_ipa_lsub_b0_ops(tail(ops), nm, b0n, cands, st, nrel, chg)
        }
    }
}

/// Propagates `len(s) - K` relational facts across one function's RPO blocks, call sites, and block-0 back-edges.
// local
fn xa_air_ipa_lsub_rpo(fn_: Val, rpo: Val, pi: Val, pred_cnt: Val, cands: Val, rel_m: Val, ex_m: Val, nrel: Val, chg: Val) -> Val {
    if rpo.is_none() {
        cons(nrel, chg)
    } else {
        let b = head(rpo);
        let blks = xa_air_fn_blocks(fn_);
        let blk = al_vec_ref(blks, b);
        let bn = xa_air_blk_name(blk).to_string();
        let b0n = xa_air_blk_name(blks[0]).to_string();
        let idom = nth(1, pi);
        let be_m = nth(2, pi);
        let it = nth(3, pi);
        let nm = xa_air_fn_name(fn_).to_string();
        let bad = al_or(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"), || it.contains_key(bn));
        let d = (if ((b > 0) && (!al_truthy(&(bad)))) { idom.get(b) } else { None });
        let st0 = (if al_truthy(&(bad)) { HashMap::new() } else { (if (b == 0) { if cands.contains_key(nm) {
            xa_air_ipa_lsub_seed_ps(nm, xa_air_blk_params(blk), 0, xa_air_blk_params(blk), rel_m, true, HashMap::new())
        } else {
            HashMap::new()
        } } else { (if d.is_none() { HashMap::new() } else { {
            let dst = {
                let v = ex_m.get(d);
                if v.is_none() {
                    HashMap::new()
                } else {
                    v
                }
            };
            let bps = xa_air_blk_params(blk);
            let ea = (if pairp(bps) { xa_air_opt_dp_pred_eargs(d, bn, blks) } else { None });
            let aps = (if pairp(ea) { xa_air_ipa_lsub_preds(blks, 0, blks.len(), bn, None) } else { None });
            let pc_ok = (pairp(aps) && (pred_cnt.get(b) == xa_list_len(aps)));
            if (pairp(ea) && al_truthy(&(pc_ok)) && tail(aps).is_none()) {
                xa_air_opt_dp_bind_rel(bps, ea, 0, None, bn, blks, dst, dst)
            } else if (pairp(ea) &&
                al_truthy(&(pc_ok)) &&
                be_m.contains_key(b) &&
                al_truthy(&(xa_air_opt_l_dp_all_entry_or_be_p(aps, d, b, idom)))) {
                xa_air_opt_dp_bind_rel(bps, ea, 0, xa_air_opt_l_dp_back_preds(aps, d, None), bn, blks, dst, dst)
            } else {
                dst
            }
        } }) }) });
        let ir = xa_air_ipa_lsub_insts(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), xa_air_fn_valtbl(fn_), cands, st0, nrel, chg);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let mr = (if (((top == "tailcall") || (top == "tailcall.u")) &&
            pairp(tas) &&
            al_eq(xa_air_v_op_tag(head(tas)), sym("imm-sym"))) { xa_air_ipa_lsub_site(xa_air_v_op_arg1(head(tas)).to_string(), tail(tas), cands, nth(0, ir), nth(1, ir), nth(2, ir)) } else { (if (cands.contains_key(nm) && ((top == "jump") || (top == "br") || (top == "switch"))) { xa_air_ipa_lsub_b0_ops(tas, nm, b0n, cands, nth(0, ir), nth(1, ir), nth(2, ir)) } else { cons(nth(1, ir), nth(2, ir)) }) });
        xa_air_ipa_lsub_rpo(fn_, tail(rpo), pi, pred_cnt, cands, rel_m, map_put(ex_m, b, nth(0, ir)), head(mr), tail(mr))
    }
}

/// Builds block predecessor-count map for single-predecessor relational inheritance.
// local
fn xa_air_ipa_lsub_preds(blks: Val, b: i64, nb: i64, bn: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        xa_air_ipa_lsub_preds(blks, al_wrap((b + 1)), nb, bn, (if (xa_air_opt_dp_pred_eargs(b, bn, blks)).is_none() { acc } else { cons(b, acc) }))
    }
}

