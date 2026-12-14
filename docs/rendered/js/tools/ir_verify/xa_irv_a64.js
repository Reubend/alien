// [Alien pure view (js) | 136 fns, 0 structs | 4 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a, b) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
const al_eq = (a, b) => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a, b) { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s) { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out = [];
  for (const ch of s) {
    const c = ch.codePointAt(0);
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i) { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_at(v, i) { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_map_fold(fn, init, m) { // unordered fold calling fn(acc, k, v) for each entry
  if (typeof fn !== "function") throw new TypeError("map-fold: expected function");
  if (!(m instanceof Map)) throw new TypeError("map-fold: expected map");
  let acc = init;
  for (const [k, v] of m.entries()) acc = fn(acc, k, v);
  return acc;
}
function al_mod(a, b) { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Return true when `x` is a fixnum integer (not a float or BigInt). */
// local
/** @returns {boolean} */
function xavA64FxP(x) {
  return fixnump(x);
}

/** Return true when `r` is a valid AArch64 register index in `0..31`. */
// local
/** @returns {boolean} */
function xavA64Reg31P(r) {
  return (al_truthy(fixnump(r)) ? (al_bool((r >= 0n)) && al_bool((r <= 31n))) : null);
}

/** Return true when `r` is a valid non-SP/XZR GPR index in `0..30`. */
// local
/** @returns {boolean} */
function xavA64Gpr30P(r) {
  return (al_truthy(fixnump(r)) ? (al_bool((r >= 0n)) && al_bool((r <= 30n))) : null);
}

/** Return true when `cc` is a valid ARMv8 condition code string. */
// local
/** @returns {boolean} */
function xavA64CcP(cc) {
  return (
    stringp(cc) &&
    (
      al_equal(cc, "eq") ||
      (
        al_equal(cc, "e") ||
        (
          al_equal(cc, "ne") ||
          (
            al_equal(cc, "cs") ||
            (
              al_equal(cc, "hs") ||
              (
                al_equal(cc, "ae") ||
                (
                  al_equal(cc, "cc") ||
                  (
                    al_equal(cc, "lo") ||
                    (
                      al_equal(cc, "b") ||
                      (
                        al_equal(cc, "mi") ||
                        (
                          al_equal(cc, "s") ||
                          (
                            al_equal(cc, "pl") ||
                            (
                              al_equal(cc, "ns") ||
                              (
                                al_equal(cc, "vs") ||
                                (
                                  al_equal(cc, "o") ||
                                  (
                                    al_equal(cc, "vc") ||
                                    (
                                      al_equal(cc, "no") ||
                                      (
                                        al_equal(cc, "hi") ||
                                        (
                                          al_equal(cc, "a") ||
                                          (
                                            al_equal(cc, "ls") ||
                                            (
                                              al_equal(cc, "be") ||
                                              (
                                                al_equal(cc, "ge") ||
                                                (
                                                  al_equal(cc, "lt") ||
                                                  (
                                                    al_equal(cc, "l") ||
                                                    (al_equal(cc, "gt") || (al_equal(cc, "g") || (al_equal(cc, "le") || al_equal(cc, "al"))))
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
  );
}

/** Return true when `op` is a forbidden privileged, exception, system-register, PAC/BTI, or cache-maintenance mnemonic. */
/** @returns {boolean} */
function xavA64PrivOpP(op) {
  switch (op) {
    case sym("svc"):
    case sym("hvc"):
    case sym("smc"):
    case sym("eret"):
    case sym("wfi"):
    case sym("msr"):
    case sym("mrs"):
    case sym("msr-tpidr"):
    case sym("mrs-tpidr"):
    case sym("mrs-ctr-el0"):
    case sym("mrs-cntvct"):
    case sym("mrs-sysreg"):
    case sym("msr-sysreg"):
    case sym("dc-cvau"):
    case sym("dc-zva"):
    case sym("dc-civac"):
    case sym("dc-cvac"):
    case sym("dc-ivac"):
    case sym("ic-ivau"):
    case sym("ic-iallu"):
    case sym("sys"):
    case sym("sysl"):
    case sym("at"):
    case sym("tlbi"):
    case sym("tlbi-aside1is"):
    case sym("tlbi-vae1is"):
    case sym("msr-daifset"):
    case sym("msr-daifclr"):
    case sym("paciasp"):
    case sym("autiasp"):
    case sym("pacibsp"):
    case sym("autibsp"):
    case sym("pacia"):
    case sym("autia"):
    case sym("pacib"):
    case sym("autib"):
    case sym("bti"):
    case sym("retaa"):
    case sym("retab"):
    case sym("braa"):
    case sym("brab"):
    case sym("blraa"):
    case sym("blrab"):
    case sym("xpaclri"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Return true when `arr` is an encodable NEON arrangement for vector opcode `op`. */
// local
/** @returns {boolean} */
function xavA64VArrP(op, arr) {
  switch (op) {
    case sym("v-fmls"):
    {
      return (al_eq(arr, sym("s4")) || al_eq(arr, sym("d2")));
    }
    case sym("v-fadd"):
    case sym("v-fsub"):
    case sym("v-fmul"):
    case sym("v-fdiv"):
    case sym("v-fsqrt"):
    case sym("v-fmla"):
    case sym("v-fcmeq"):
    case sym("v-fcmgt"):
    {
      return (al_eq(arr, sym("s2")) || (al_eq(arr, sym("s4")) || al_eq(arr, sym("d2"))));
    }
    case sym("v-mul"):
    case sym("v-mla"):
    case sym("v-smin"):
    case sym("v-smax"):
    {
      return (
        al_eq(arr, sym("b8")) ||
        (
          al_eq(arr, sym("b16")) ||
          (
            al_eq(arr, sym("h4")) ||
            (al_eq(arr, sym("h8")) || (al_eq(arr, sym("s2")) || al_eq(arr, sym("s4"))))
          )
        )
      );
    }
    case sym("v-addv"):
    case sym("v-sminv"):
    case sym("v-smaxv"):
    {
      return (
        al_eq(arr, sym("b8")) ||
        (
          al_eq(arr, sym("b16")) ||
          (al_eq(arr, sym("h4")) || (al_eq(arr, sym("h8")) || al_eq(arr, sym("s4"))))
        )
      );
    }
    case sym("v-orr"):
    case sym("v-and"):
    case sym("v-eor"):
    case sym("v-bsl"):
    {
      return (al_eq(arr, sym("b8")) || al_eq(arr, sym("b16")));
    }
    default:
    {
      return (
        al_eq(arr, sym("b8")) ||
        (
          al_eq(arr, sym("b16")) ||
          (
            al_eq(arr, sym("h4")) ||
            (
              al_eq(arr, sym("h8")) ||
              (al_eq(arr, sym("s2")) || (al_eq(arr, sym("s4")) || al_eq(arr, sym("d2"))))
            )
          )
        )
      );
    }
  }
}

/** Return the element bit-width for a NEON arrangement symbol, or 0 if invalid. */
// local
/** @returns {bigint} */
function xavA64VEbits(arr) {
  switch (arr) {
    case sym("b8"):
    case sym("b16"):
    {
      return 8n;
    }
    case sym("h4"):
    case sym("h8"):
    {
      return 16n;
    }
    case sym("s2"):
    case sym("s4"):
    {
      return 32n;
    }
    case sym("d2"):
    {
      return 64n;
    }
    default:
    {
      return 0n;
    }
  }
}

/** Return true when `idx` is a valid lane index for `ebits`-bit elements inside a 128-bit NEON register. */
// local
/** @param {bigint} ebits @returns {boolean} */
function xavA64VLaneP(ebits, idx) {
  return (
    al_truthy(fixnump(idx))
      ? (
        al_bool((idx >= 0n)) &&
        al_bool((idx <= (() => {
          switch (ebits) {
            case 8n:
            {
              return 15n;
            }
            case 16n:
            {
              return 7n;
            }
            case 32n:
            {
              return 3n;
            }
            case 64n:
            {
              return 1n;
            }
            default:
            {
              return -1n;
            }
          }
        })()))
      )
      : null
  );
}

/** Return scaled byte alignment for a scaled AArch64 load/store mnemonic. */
// local
/** @returns {bigint} */
function xavA64MemScale(op) {
  switch (op) {
    case sym("ldr-x"):
    case sym("str-x"):
    case sym("ldr-d"):
    case sym("str-d"):
    {
      return 8n;
    }
    case sym("ldr-w"):
    case sym("str-w"):
    case sym("ldrsw-x"):
    case sym("ldr-s"):
    case sym("str-s"):
    {
      return 4n;
    }
    case sym("ldr-h"):
    case sym("str-h"):
    case sym("ldrsh-x"):
    {
      return 2n;
    }
    case sym("ldr-q"):
    case sym("str-q"):
    {
      return 16n;
    }
    default:
    {
      return 1n;
    }
  }
}

/** Validate operands for AArch64 instruction group 1 (ALU, bitfield, select, scalar/vector memory). */
// local
/** @param {readonly unknown[]} ins @param {string} fnName @param {bigint} idx @returns {string} */
function xavA64ChkInstG1(ins, fnName, idx, op) {
  const n = xavListLen(ins);
  switch (op) {
    case sym("lbl"):
    {
      const l = xavI1(ins);
      if ((!((n === 2n) && (!(l === null))))) {
        return (fnName + "@" + al_str(idx) + ": invalid lbl");
      } else if (al_truthy(fixnump(l))) {
        return "";
      } else if ((!stringp(l))) {
        return (fnName + "@" + al_str(idx) + ": invalid lbl");
      } else if ((al_equal(l, fnName) && ((idx === 0n) || (idx === 1n)))) {
        return "";
      } else if ((al_truthy(xavA64LocalLblP(l)) &&
        (!al_truthy(xavAmirRtReservedLblP(l))) &&
        (!(al_truthy(xavStrContainsP(l, "#")))))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": forbidden AArch64 label definition outside local code namespaces: " + l);
      }
    }
    case sym("movz"):
    case sym("movk"):
    case sym("movn"):
    {
      if (((n === 4n) &&
        al_truthy(xavA64Reg31P(xavI1(ins))) &&
        al_truthy(xavA64FxP(xavI2(ins))) &&
        (xavI2(ins) >= 0n) &&
        (xavI2(ins) <= 65535n) &&
        al_truthy(xavA64FxP(xavI3(ins))) &&
        (xavI3(ins) >= 0n) &&
        (xavI3(ins) <= 3n))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid movw operand");
      }
    }
    case sym("mov-rr"):
    case sym("mvn-r"):
    case sym("neg-r"):
    case sym("clz"):
    case sym("rbit"):
    case sym("rev"):
    case sym("rev32"):
    case sym("fsqrt-d"):
    case sym("frintm-d"):
    case sym("frintp-d"):
    case sym("frintz-d"):
    case sym("fmov-dd"):
    case sym("fmov-dx"):
    case sym("fmov-xd"):
    case sym("scvtf-dx"):
    case sym("fcvtzs-xd"):
    case sym("fsqrt-s"):
    case sym("fmov-ss"):
    case sym("fmov-sx"):
    case sym("fmov-xs"):
    case sym("fcvt-ds"):
    case sym("fcvt-sd"):
    case sym("fcvt-sh"):
    case sym("fcvt-hs"):
    case sym("cnt-8b"):
    case sym("addv-8b"):
    case sym("ldar-x"):
    case sym("stlr-x"):
    case sym("ldar-w"):
    case sym("stlr-w"):
    case sym("ldar-h"):
    case sym("stlr-h"):
    case sym("ldar-b"):
    case sym("stlr-b"):
    case sym("ldaxr-x"):
    case sym("ldaxr-w"):
    case sym("ldaxr-h"):
    case sym("ldaxr-b"):
    case sym("fcmp-d"):
    case sym("fcmp-s"):
    case sym("cmp-r"):
    case sym("cmp-sp"):
    case sym("cmp-r-asr63"):
    case sym("tst-r"):
    {
      if (((n === 3n) && al_truthy(xavA64Reg31P(xavI1(ins))) && al_truthy(xavA64Reg31P(xavI2(ins))))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid 2-reg operand");
      }
    }
    case sym("stlxr-x"):
    case sym("stlxr-w"):
    case sym("stlxr-h"):
    case sym("stlxr-b"):
    {
      if (((n === 4n) &&
        al_truthy(xavA64Reg31P(xavI1(ins))) &&
        al_truthy(xavA64Reg31P(xavI2(ins))) &&
        al_truthy(xavA64Reg31P(xavI3(ins))) &&
        (!(xavI1(ins) === xavI2(ins))) &&
        (!(xavI1(ins) === xavI3(ins))))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid stlxr operand");
      }
    }
    case sym("add-r"):
    case sym("adds-r"):
    case sym("sub-r"):
    case sym("subs-r"):
    case sym("add-ext"):
    case sym("sub-ext"):
    case sym("and-r"):
    case sym("bic-r"):
    case sym("orr-r"):
    case sym("eor-r"):
    case sym("orn-r"):
    case sym("mul"):
    case sym("smulh"):
    case sym("umulh"):
    case sym("sdiv"):
    case sym("udiv"):
    case sym("udiv32"):
    case sym("lslv"):
    case sym("lsrv"):
    case sym("asrv"):
    case sym("rorv"):
    case sym("rorv32"):
    case sym("fadd-d"):
    case sym("fsub-d"):
    case sym("fmul-d"):
    case sym("fdiv-d"):
    case sym("fadd-s"):
    case sym("fsub-s"):
    case sym("fmul-s"):
    case sym("fdiv-s"):
    case sym("crc32cb"):
    case sym("crc32ch"):
    case sym("crc32cw"):
    case sym("crc32cx"):
    case sym("v-sha1c"):
    case sym("v-sha1p"):
    case sym("v-sha1m"):
    case sym("v-sha1su0"):
    case sym("v-sha256h"):
    case sym("v-sha256h2"):
    case sym("v-sha256su1"):
    case sym("v-smull-h8"):
    case sym("v-smull2-h8"):
    case sym("v-smull-s4"):
    case sym("v-smull2-s4"):
    case sym("v-addp-s4"):
    case sym("v-sdot-s4"):
    case sym("v-zip1-d"):
    case sym("casal-x"):
    case sym("casal-w"):
    case sym("casal-h"):
    case sym("casal-b"):
    case sym("ldaddal-x"):
    case sym("ldaddal-w"):
    case sym("ldaddal-h"):
    case sym("ldaddal-b"):
    case sym("swpal-x"):
    case sym("swpal-w"):
    case sym("swpal-h"):
    case sym("swpal-b"):
    case sym("ldsetal-x"):
    case sym("ldsetal-w"):
    case sym("ldclral-x"):
    case sym("ldclral-w"):
    {
      if (((n === 4n) &&
        al_truthy(xavA64Reg31P(xavI1(ins))) &&
        al_truthy(xavA64Reg31P(xavI2(ins))) &&
        al_truthy(xavA64Reg31P(xavI3(ins))))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid 3-reg operand");
      }
    }
    case sym("add-r-lsl"):
    case sym("add-r-lsr"):
    case sym("add-r-asr"):
    case sym("sub-r-lsl"):
    case sym("sub-r-lsr"):
    case sym("sub-r-asr"):
    case sym("and-r-lsl"):
    case sym("and-r-lsr"):
    case sym("and-r-asr"):
    case sym("orr-r-lsl"):
    case sym("orr-r-lsr"):
    case sym("orr-r-asr"):
    case sym("eor-r-lsl"):
    case sym("eor-r-lsr"):
    case sym("eor-r-asr"):
    {
      if (((n === 5n) &&
        al_truthy(xavA64Reg31P(xavI1(ins))) &&
        al_truthy(xavA64Reg31P(xavI2(ins))) &&
        al_truthy(xavA64Reg31P(xavI3(ins))) &&
        al_truthy(xavA64FxP(xavI4(ins))) &&
        (xavI4(ins) >= 0n) &&
        (xavI4(ins) <= 63n))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid shifted 3-reg operand");
      }
    }
    case sym("cmp-r-lsl"):
    case sym("cmp-r-lsr"):
    case sym("cmp-r-asr"):
    case sym("tst-r-lsl"):
    case sym("tst-r-lsr"):
    case sym("tst-r-asr"):
    {
      if (((n === 4n) &&
        al_truthy(xavA64Reg31P(xavI1(ins))) &&
        al_truthy(xavA64Reg31P(xavI2(ins))) &&
        al_truthy(xavA64FxP(xavI3(ins))) &&
        (xavI3(ins) >= 0n) &&
        (xavI3(ins) <= 63n))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid shifted cmp/tst operand");
      }
    }
    case sym("msub"):
    case sym("madd"):
    case sym("fmadd-d"):
    case sym("fmadd-s"):
    case sym("fmsub-d"):
    case sym("fmsub-s"):
    {
      if (((n === 5n) &&
        al_truthy(xavA64Reg31P(xavI1(ins))) &&
        al_truthy(xavA64Reg31P(xavI2(ins))) &&
        al_truthy(xavA64Reg31P(xavI3(ins))) &&
        al_truthy(xavA64Reg31P(xavI4(ins))))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid 4-reg operand");
      }
    }
    case sym("add-i"):
    case sym("add-i12"):
    case sym("sub-i"):
    case sym("sub-i12"):
    case sym("adds-i"):
    case sym("adds-i12"):
    case sym("subs-i"):
    case sym("subs-i12"):
    {
      if (((n === 4n) &&
        al_truthy(xavA64Reg31P(xavI1(ins))) &&
        al_truthy(xavA64Reg31P(xavI2(ins))) &&
        al_truthy(xavA64FxP(xavI3(ins))) &&
        (xavI3(ins) >= 0n) &&
        (xavI3(ins) <= 4095n))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid imm12 operand");
      }
    }
    case sym("cmp-i"):
    case sym("cmp-i12"):
    case sym("cmn-i"):
    case sym("cmn-i12"):
    {
      if (((n === 3n) &&
        al_truthy(xavA64Reg31P(xavI1(ins))) &&
        al_truthy(xavA64FxP(xavI2(ins))) &&
        (xavI2(ins) >= 0n) &&
        (xavI2(ins) <= 4095n))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid cmp-i operand");
      }
    }
    case sym("ccmp-i"):
    {
      if (((n === 5n) &&
        al_truthy(xavA64Reg31P(xavI1(ins))) &&
        al_truthy(xavA64FxP(xavI2(ins))) &&
        (xavI2(ins) >= 0n) &&
        (xavI2(ins) <= 31n) &&
        al_truthy(xavA64FxP(xavI3(ins))) &&
        (xavI3(ins) >= 0n) &&
        (xavI3(ins) <= 15n) &&
        al_truthy(xavA64CcP(xavI4(ins))))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid ccmp-i operand");
      }
    }
    case sym("ror-i32"):
    case sym("ror-i64"):
    {
      const lim = (al_eq(op, sym("ror-i32")) ? 31n : 63n);
      if (((n === 4n) &&
        al_truthy(xavA64Reg31P(xavI1(ins))) &&
        al_truthy(xavA64Reg31P(xavI2(ins))) &&
        al_truthy(xavA64FxP(xavI3(ins))) &&
        (xavI3(ins) >= 0n) &&
        (xavI3(ins) <= lim))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid rotate operand");
      }
    }
    case sym("and-bm"):
    case sym("orr-bm"):
    case sym("eor-bm"):
    case sym("and-bm0"):
    case sym("orr-bm0"):
    case sym("eor-bm0"):
    {
      if (((n === 5n) &&
        al_truthy(xavA64Gpr30P(xavI1(ins))) &&
        al_truthy(xavA64Reg31P(xavI2(ins))) &&
        al_truthy(xavA64FxP(xavI3(ins))) &&
        (xavI3(ins) >= 0n) &&
        (xavI3(ins) <= 63n) &&
        al_truthy(xavA64FxP(xavI4(ins))) &&
        (xavI4(ins) >= 0n) &&
        (xavI4(ins) <= 63n))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid logical bitmask operand (rd=31 writes sp)");
      }
    }
    case sym("ubfm"):
    case sym("sbfm"):
    {
      if (((n === 5n) &&
        al_truthy(xavA64Reg31P(xavI1(ins))) &&
        al_truthy(xavA64Reg31P(xavI2(ins))) &&
        al_truthy(xavA64FxP(xavI3(ins))) &&
        (xavI3(ins) >= 0n) &&
        (xavI3(ins) <= 63n) &&
        al_truthy(xavA64FxP(xavI4(ins))) &&
        (xavI4(ins) >= 0n) &&
        (xavI4(ins) <= 63n))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid bitfield operand");
      }
    }
    case sym("tst-bm"):
    case sym("tst-bm0"):
    {
      if (((n === 4n) &&
        al_truthy(xavA64Reg31P(xavI1(ins))) &&
        al_truthy(xavA64FxP(xavI2(ins))) &&
        (xavI2(ins) >= 0n) &&
        (xavI2(ins) <= 63n) &&
        al_truthy(xavA64FxP(xavI3(ins))) &&
        (xavI3(ins) >= 0n) &&
        (xavI3(ins) <= 63n))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid tst-bm operand");
      }
    }
    case sym("csel"):
    case sym("csinc"):
    case sym("csinv"):
    case sym("csneg"):
    case sym("fcsel-d"):
    {
      if (((n === 5n) &&
        al_truthy(xavA64Reg31P(xavI1(ins))) &&
        al_truthy(xavA64Reg31P(xavI2(ins))) &&
        al_truthy(xavA64Reg31P(xavI3(ins))) &&
        al_truthy(xavA64CcP(xavI4(ins))))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid csel operand");
      }
    }
    case sym("cset"):
    {
      if (((n === 3n) && al_truthy(xavA64Reg31P(xavI1(ins))) && al_truthy(xavA64CcP(xavI2(ins))))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid cset operand");
      }
    }
    default:
    {
      return xavA64ChkInstG2(ins, fnName, idx, op, n);
    }
  }
}

/** Validate operands for AArch64 instruction group 2 (loads/stores, pairs, branches, barriers, NEON). */
// local
/** @param {readonly unknown[]} ins @param {string} fnName @param {bigint} idx @param {bigint} n @returns {string} */
function xavA64ChkInstG2(ins, fnName, idx, op, n) {
  switch (op) {
    case sym("ldur-x"):
    case sym("stur-x"):
    case sym("ldur-w"):
    case sym("stur-w"):
    case sym("ldursw-x"):
    case sym("ldur-h"):
    case sym("stur-h"):
    case sym("ldursh-x"):
    case sym("ldur-b"):
    case sym("stur-b"):
    case sym("ldursb-x"):
    case sym("ldur-d"):
    case sym("stur-d"):
    case sym("ldur-s"):
    case sym("stur-s"):
    case sym("ldur-q"):
    case sym("stur-q"):
    {
      if (((n === 4n) &&
        al_truthy(xavA64Reg31P(xavI1(ins))) &&
        al_truthy(xavA64Reg31P(xavI2(ins))) &&
        al_truthy(xavA64FxP(xavI3(ins))) &&
        (xavI3(ins) >= -256n) &&
        (xavI3(ins) <= 255n))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid unscaled mem simm9 operand");
      }
    }
    case sym("ldr-x"):
    case sym("str-x"):
    case sym("ldr-w"):
    case sym("str-w"):
    case sym("ldrsw-x"):
    case sym("ldr-h"):
    case sym("str-h"):
    case sym("ldrsh-x"):
    case sym("ldr-b"):
    case sym("str-b"):
    case sym("ldrsb-x"):
    case sym("ldr-d"):
    case sym("str-d"):
    case sym("ldr-s"):
    case sym("str-s"):
    case sym("ldr-q"):
    case sym("str-q"):
    {
      const sc = xavA64MemScale(op);
      if (((n === 4n) &&
        al_truthy(xavA64Reg31P(xavI1(ins))) &&
        al_truthy(xavA64Reg31P(xavI2(ins))) &&
        al_truthy(xavA64FxP(xavI3(ins))) &&
        (xavI3(ins) >= 0n) &&
        (xavI3(ins) <= al_wrap((4095n * sc))) &&
        (al_mod(xavI3(ins), sc) === 0n))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid scaled mem operand");
      }
    }
    case sym("ldr-rx"):
    case sym("str-rx"):
    case sym("ldr-rw"):
    case sym("str-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rh"):
    case sym("str-rh"):
    case sym("ldrsh-rx"):
    case sym("ldr-rb"):
    case sym("str-rb"):
    case sym("ldrsb-rx"):
    case sym("ldr-rd"):
    case sym("str-rd"):
    case sym("ldr-rs"):
    case sym("str-rs"):
    case sym("ldr-rq"):
    case sym("str-rq"):
    {
      if (((n === 5n) &&
        al_truthy(xavA64Reg31P(xavI1(ins))) &&
        al_truthy(xavA64Reg31P(xavI2(ins))) &&
        al_truthy(xavA64Reg31P(xavI3(ins))) &&
        al_truthy(xavA64FxP(xavI4(ins))) &&
        ((xavI4(ins) === 0n) || (xavI4(ins) === 1n)))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid reg-offset mem operand");
      }
    }
    case sym("stp-pre"):
    {
      if ((!((n === 5n) &&
        al_truthy(xavA64Reg31P(xavI1(ins))) &&
        al_truthy(xavA64Reg31P(xavI2(ins))) &&
        al_truthy(xavA64Reg31P(xavI3(ins))) &&
        al_truthy(xavA64FxP(xavI4(ins))) &&
        (xavI4(ins) >= -64n) &&
        (xavI4(ins) <= 63n)))) {
        return (fnName + "@" + al_str(idx) + ": invalid stp-pre operand");
      } else if ((!(xavI3(ins) === 31n))) {
        return (fnName + "@" + al_str(idx) + ": forbidden stp-pre writeback on non-sp base x" + al_str(xavI3(ins)));
      } else {
        return "";
      }
    }
    case sym("stp-off"):
    case sym("stp-d-off"):
    case sym("stp-q-off"):
    {
      if (((n === 5n) &&
        al_truthy(xavA64Reg31P(xavI1(ins))) &&
        al_truthy(xavA64Reg31P(xavI2(ins))) &&
        al_truthy(xavA64Reg31P(xavI3(ins))) &&
        al_truthy(xavA64FxP(xavI4(ins))) &&
        (xavI4(ins) >= -64n) &&
        (xavI4(ins) <= 63n))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid stp pair operand");
      }
    }
    case sym("ldp-post"):
    {
      if ((!((n === 5n) &&
        al_truthy(xavA64Reg31P(xavI1(ins))) &&
        al_truthy(xavA64Reg31P(xavI2(ins))) &&
        (!(xavI1(ins) === xavI2(ins))) &&
        al_truthy(xavA64Reg31P(xavI3(ins))) &&
        al_truthy(xavA64FxP(xavI4(ins))) &&
        (xavI4(ins) >= -64n) &&
        (xavI4(ins) <= 63n)))) {
        return (fnName + "@" + al_str(idx) + ": invalid ldp-post operand");
      } else if ((!(xavI3(ins) === 31n))) {
        return (fnName + "@" + al_str(idx) + ": forbidden ldp-post writeback on non-sp base x" + al_str(xavI3(ins)));
      } else {
        return "";
      }
    }
    case sym("ldp-off"):
    case sym("ldp-d-off"):
    case sym("ldp-q-off"):
    {
      if (((n === 5n) &&
        al_truthy(xavA64Reg31P(xavI1(ins))) &&
        al_truthy(xavA64Reg31P(xavI2(ins))) &&
        (!(xavI1(ins) === xavI2(ins))) &&
        al_truthy(xavA64Reg31P(xavI3(ins))) &&
        al_truthy(xavA64FxP(xavI4(ins))) &&
        (xavI4(ins) >= -64n) &&
        (xavI4(ins) <= 63n))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid ldp pair operand");
      }
    }
    case sym("b"):
    case sym("bl"):
    {
      if (((n === 2n) && (!(xavI1(ins) === null)))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": missing branch target");
      }
    }
    case sym("bcond"):
    {
      if (((n === 3n) && al_truthy(xavA64CcP(xavI1(ins))) && (!(xavI2(ins) === null)))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid bcond operand");
      }
    }
    case sym("cbz"):
    case sym("cbnz"):
    {
      if (((n === 3n) && al_truthy(xavA64Gpr30P(xavI1(ins))) && (!(xavI2(ins) === null)))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid cbz/cbnz operand");
      }
    }
    case sym("tbz"):
    case sym("tbnz"):
    {
      if (((n === 4n) &&
        al_truthy(xavA64Gpr30P(xavI1(ins))) &&
        al_truthy(xavA64FxP(xavI2(ins))) &&
        (xavI2(ins) >= 0n) &&
        (xavI2(ins) <= 63n) &&
        (!(xavI3(ins) === null)))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid tbz/tbnz operand");
      }
    }
    case sym("adr-lbl"):
    {
      if (((n === 3n) && al_truthy(xavA64Reg31P(xavI1(ins))) && (!(xavI2(ins) === null)))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid adr-lbl operand");
      }
    }
    case sym("adr-lbl-add"):
    {
      if (((n === 4n) &&
        al_truthy(xavA64Gpr30P(xavI1(ins))) &&
        (!(xavI2(ins) === null)) &&
        al_truthy(xavA64FxP(xavI3(ins))) &&
        (xavI3(ins) >= 0n) &&
        (xavI3(ins) <= 7n))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid adr-lbl-add operand");
      }
    }
    case sym("adr-ldr-x"):
    {
      if (((n === 3n) && al_truthy(xavA64Gpr30P(xavI1(ins))) && (!(xavI2(ins) === null)))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid adr-ldr-x operand");
      }
    }
    case sym("adr-str-x"):
    {
      if (((n === 4n) &&
        al_truthy(xavA64Reg31P(xavI1(ins))) &&
        al_truthy(xavA64Gpr30P(xavI2(ins))) &&
        (!(xavI1(ins) === xavI2(ins))) &&
        (!(xavI3(ins) === null)))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid adr-str-x operand");
      }
    }
    case sym("br"):
    case sym("blr"):
    {
      if (((n === 2n) && al_truthy(xavA64Gpr30P(xavI1(ins))))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid indirect branch operand");
      }
    }
    case sym("ret"):
    case sym("nop"):
    case sym("dmb-ish"):
    case sym("dmb-ishld"):
    case sym("dmb-oshld"):
    case sym("dmb-osh"):
    case sym("dsb-ish"):
    case sym("dsb-ishst"):
    case sym("dsb-sy"):
    case sym("isb"):
    case sym("yield"):
    case sym("clrex"):
    {
      if ((n === 1n)) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": unexpected operand on nullary op");
      }
    }
    case sym("align32"):
    {
      if (((n === 1n) && (idx === 0n))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": align32 is only allowed at function entry (index 0)");
      }
    }
    case sym("brk"):
    {
      if (((n === 2n) && al_truthy(xavA64FxP(xavI1(ins))) && (xavI1(ins) === 0n))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid brk immediate");
      }
    }
    case sym("v-add"):
    case sym("v-sub"):
    case sym("v-mul"):
    case sym("v-mla"):
    case sym("v-smin"):
    case sym("v-smax"):
    case sym("v-cmeq"):
    case sym("v-cmgt"):
    case sym("v-fadd"):
    case sym("v-fsub"):
    case sym("v-fmul"):
    case sym("v-fdiv"):
    case sym("v-fmla"):
    case sym("v-fmls"):
    case sym("v-fcmeq"):
    case sym("v-fcmgt"):
    case sym("v-orr"):
    case sym("v-and"):
    case sym("v-bsl"):
    {
      if (((n === 5n) &&
        al_truthy(xavA64VArrP(op, xavI1(ins))) &&
        al_truthy(xavA64Reg31P(xavI2(ins))) &&
        al_truthy(xavA64Reg31P(xavI3(ins))) &&
        al_truthy(xavA64Reg31P(xavI4(ins))))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid NEON 3-reg operand");
      }
    }
    case sym("v-eor"):
    {
      if ((((n === 5n) &&
          al_truthy(xavA64VArrP(op, xavI1(ins))) &&
          al_truthy(xavA64Reg31P(xavI2(ins))) &&
          al_truthy(xavA64Reg31P(xavI3(ins))) &&
          al_truthy(xavA64Reg31P(xavI4(ins)))) ||
        ((n === 4n) &&
          al_truthy(xavA64Reg31P(xavI1(ins))) &&
          al_truthy(xavA64Reg31P(xavI2(ins))) &&
          al_truthy(xavA64Reg31P(xavI3(ins)))))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid NEON v-eor operand");
      }
    }
    case sym("v-mov"):
    case sym("v-fcvtl"):
    case sym("v-fcvtl2"):
    case sym("v-fcvtl-h"):
    case sym("v-fcvtl2-h"):
    case sym("v-fcvtn-h"):
    case sym("v-fcvtn2-h"):
    case sym("v-sxtl"):
    case sym("v-addp-d"):
    case sym("v-faddp-d"):
    case sym("v-rev32"):
    case sym("v-sha1h"):
    case sym("v-sha1su1"):
    case sym("v-sha256su0"):
    case sym("v-saddlp-s4"):
    {
      if (((n === 3n) && al_truthy(xavA64Reg31P(xavI1(ins))) && al_truthy(xavA64Reg31P(xavI2(ins))))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid NEON 2-reg operand");
      }
    }
    case sym("v-addv"):
    case sym("v-sminv"):
    case sym("v-smaxv"):
    case sym("v-dup-gpr"):
    case sym("v-fsqrt"):
    {
      if (((n === 4n) &&
        al_truthy(xavA64VArrP(op, xavI1(ins))) &&
        al_truthy(xavA64Reg31P(xavI2(ins))) &&
        al_truthy(xavA64Reg31P(xavI3(ins))))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid NEON 2-reg-arr operand");
      }
    }
    case sym("v-ushr"):
    case sym("v-usra"):
    {
      if (((n === 5n) &&
        al_truthy(xavA64VArrP(op, xavI1(ins))) &&
        al_truthy(xavA64Reg31P(xavI2(ins))) &&
        al_truthy(xavA64Reg31P(xavI3(ins))) &&
        al_truthy(xavA64FxP(xavI4(ins))) &&
        (xavI4(ins) >= 1n) &&
        (xavI4(ins) <= xavA64VEbits(xavI1(ins))))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid NEON shift operand");
      }
    }
    case sym("v-dup-elt"):
    {
      if (((n === 5n) &&
        al_truthy(xavA64VArrP(op, xavI1(ins))) &&
        al_truthy(xavA64Reg31P(xavI2(ins))) &&
        al_truthy(xavA64Reg31P(xavI3(ins))) &&
        al_truthy(xavA64VLaneP(xavA64VEbits(xavI1(ins)), xavI4(ins))))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid NEON dup-elt operand");
      }
    }
    case sym("v-dup-s"):
    case sym("v-dup-d"):
    case sym("v-umov-b"):
    case sym("v-umov-h"):
    case sym("v-umov-s"):
    case sym("v-umov-d"):
    case sym("v-smov-b"):
    case sym("v-smov-h"):
    case sym("v-smov-s"):
    {
      const eb = (() => {
        switch (op) {
          case sym("v-umov-b"):
          case sym("v-smov-b"):
          {
            return 8n;
          }
          case sym("v-umov-h"):
          case sym("v-smov-h"):
          {
            return 16n;
          }
          case sym("v-dup-s"):
          case sym("v-umov-s"):
          case sym("v-smov-s"):
          {
            return 32n;
          }
          default:
          {
            return 64n;
          }
        }
      })();
      if (((n === 4n) &&
        al_truthy(xavA64Reg31P(xavI1(ins))) &&
        al_truthy(xavA64Reg31P(xavI2(ins))) &&
        al_truthy(xavA64VLaneP(eb, xavI3(ins))))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid NEON lane operand");
      }
    }
    case sym("v-movi0"):
    {
      if (((n === 2n) && al_truthy(xavA64Reg31P(xavI1(ins))))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid NEON movi0 operand");
      }
    }
    case sym("fmov-di"):
    {
      if (((n === 3n) &&
        al_truthy(xavA64Reg31P(xavI1(ins))) &&
        al_truthy(xavA64FxP(xavI2(ins))) &&
        (xavI2(ins) >= 0n) &&
        (xavI2(ins) <= 255n))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid fmov immediate operand");
      }
    }
    default:
    {
      return (fnName + "@" + al_str(idx) + ": unknown or disallowed AArch64 opcode: " + al_str(op));
    }
  }
}

/** Validate one symbolic AArch64 instruction for privileged opcodes, standalone `brk`, and operand legality. */
/** @param {string} fnName @param {bigint} idx @param {boolean} prevTrapBl @param {boolean} strictP @param {boolean} allowPriv @returns {string} */
function xavA64CheckInstOp(ins, fnName, idx, prevTrapBl, strictP, allowPriv) {
  if ((!pairp(ins))) {
    return (fnName + "@" + al_str(idx) + ": non-list AArch64 instruction");
  } else if (al_truthy(xavA64D4aPrivOpP(head(ins)))) {
    return xavA64ChkD4aOp(ins, fnName, idx, strictP, allowPriv);
  } else if (al_truthy(xavA64PrivOpP(head(ins)))) {
    return (fnName + "@" + al_str(idx) + ": forbidden privileged/system instruction: " + al_str(head(ins)));
  } else if ((al_eq(head(ins), sym("brk")) && (!al_truthy(prevTrapBl)))) {
    return (fnName + "@" + al_str(idx) + ": forbidden standalone brk instruction outside trap stub");
  } else {
    return xavA64ChkInstG1(ins, fnName, idx, head(ins));
  }
}

/** Return true when `lbl` names an intra-function local block or trampoline label. */
/** @returns {boolean} */
function xavA64LocalLblP(lbl) {
  if (al_truthy(fixnump(lbl))) {
    return true;
  } else if ((!stringp(lbl))) {
    return null;
  } else if (((al_len(lbl) >= 2n) && al_truthy(stringEqAt(lbl, 0n, ".L")))) {
    return true;
  } else if (((al_len(lbl) >= 5n) &&
    (al_truthy(stringEqAt(lbl, 0n, "xjta_")) ||
      al_truthy(stringEqAt(lbl, 0n, "xjtd_")) ||
      al_truthy(stringEqAt(lbl, 0n, "xjtb_"))))) {
    return true;
  } else {
    return null;
  }
}

/** Return true when `lbl` names a static data/table/closure object that must never be jumped or called directly. */
// local
/** @returns {boolean} */
function xavA64DataLblP(lbl) {
  if ((!stringp(lbl))) {
    return null;
  } else {
    return al_or(
      xavStrStartsWithP(lbl, "xjtbl_"),
      () => al_or(
        xavStrStartsWithP(lbl, "xstr_"),
        () => al_or(
          xavStrStartsWithP(lbl, "xraw_"),
          () => al_or(
            xavStrStartsWithP(lbl, "xglb_"),
            () => al_or(
              xavStrStartsWithP(lbl, "xbig_"),
              () => al_or(
                xavStrStartsWithP(lbl, "xsym_"),
                () => al_or(
                  xavStrStartsWithP(lbl, "xquo_"),
                  () => al_or(
                    xavStrStartsWithP(lbl, "xf64_"),
                    () => al_or(
                      xavStrStartsWithP(lbl, "xclo_"),
                      () => al_or(
                        xavStrStartsWithP(lbl, "xrt_"),
                        () => al_or(xavStrStartsWithP(lbl, "rt_clo_"), () => xavStrStartsWithP(lbl, "rt_acr_clo_"))
                      )
                    )
                  )
                )
              )
            )
          )
        )
      )
    );
  }
}

/**
 * Return true when `lbl` is a noreturn runtime trap or unwind label (never wildcarding `rt_sb_`, since
 * `rt_sandbox_tick` and `rt_sb_chk_cap` return normally).
 */
/** @returns {boolean} */
function xavA64TrapLblP(lbl) {
  return (
    stringp(lbl)
      ? (
        (!(al_equal(lbl, "rt_err_i64_msg")))
          ? al_or(
            xavTrapLabelP(lbl),
            () => al_or(
              xavStrStartsWithP(lbl, "rt_err_"),
              () => (
                al_equal(lbl, "rt_sb_stack_err") ||
                (
                  al_equal(lbl, "rt_sb_cap_err") ||
                  (
                    al_equal(lbl, "rt_sandbox_fuel_err") ||
                    (
                      al_equal(lbl, "rt_prim_oob") ||
                      (
                        al_equal(lbl, "rt_div_zero") ||
                        (
                          al_equal(lbl, "rt_fx_ovf") ||
                          (
                            al_equal(lbl, "rt_type_err") ||
                            (
                              al_equal(lbl, "rt_gc_oom") ||
                              (
                                al_equal(lbl, "rt_fatal_str") ||
                                (
                                  al_equal(lbl, "rt_bad_ret") ||
                                  (
                                    al_equal(lbl, "rt_error") ||
                                    (al_equal(lbl, "rt_b_error") || al_equal(lbl, "rt_unwind_return"))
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
          : null
      )
      : null
  );
}

/**
 * Check call/tail-branch target `tgt` against Tier A (defined function entries, callable `rt_*`, or externally
 * callable entries xav-env-ext-call-p) and Tier B (`--strict-unpriv`) runtime/module policies.
 */
/** @param {XaiStrSet} fnEntries @param {boolean} strictP @param {string} fnName @param {bigint} idx @returns {string} */
function xavA64TargetPolicyErr(tgt, fnEntries, strictP, fnName, idx) {
  if ((!stringp(tgt))) {
    return (fnName + "@" + al_str(idx) + ": invalid non-string external target: " + al_str(tgt));
  } else if (al_truthy(xavA64DataLblP(tgt))) {
    return (fnName + "@" + al_str(idx) + ": forbidden transfer to data/closure label: " + tgt);
  } else if (al_truthy(xavStrStartsWithP(tgt, "rt_"))) {
    if ((xavAmirVecScratchSize(tgt) > 0n)) {
      return (fnName + "@" + al_str(idx) + ": x86-64-only scratch helper on AArch64: " + tgt);
    } else if (al_equal(tgt, "rt_x64_wr_slow")) {
      return (fnName + "@" + al_str(idx) + ": x86-64-only helper on AArch64: " + tgt);
    } else if ((!al_truthy(xavAmirRtCallableP(tgt)))) {
      return (fnName + "@" + al_str(idx) + ": non-user-callable runtime routine: " + tgt);
    } else if ((al_truthy(strictP) && (!al_truthy(xavAmirRtStrictUnprivP(tgt))))) {
      return (fnName + "@" + al_str(idx) + ": forbidden effectful runtime routine under --strict-unpriv: " + tgt);
    } else {
      return "";
    }
  } else if (fnEntries.has(tgt)) {
    return "";
  } else if (al_truthy(strictP)) {
    return (fnName + "@" + al_str(idx) + ": forbidden cross-unit call/jump under --strict-unpriv: " + tgt);
  } else if ((!al_truthy(xavEnvExtCallP(tgt)))) {
    return (fnName + "@" + al_str(idx) + ": forbidden cross-unit call/jump to non-exported label: " + tgt);
  } else {
    return "";
  }
}

/**
 * Check `adr-lbl` / `adr-lbl-add` target `lbl` against Tier A/B closure and cross-unit policies, and (both tiers)
 * reject runtime data, trampoline, or internal labels other than static closures and user-callable routines (the
 * address of a runtime cell such as `rt_sa_main_tc` would hand MIR an untracked thread-context alias).
 */
// local
/** @param {XaiStrSet} fnEntries @param {XaiStrSet} localLbls @param {boolean} strictP @param {string} fnName @param {bigint} idx @returns {string} */
function xavA64AdrPolicyErr(lbl, fnEntries, localLbls, strictP, fnName, idx) {
  if ((!stringp(lbl))) {
    if ((al_truthy(fixnump(lbl)) && localLbls.has(xavLblKey(lbl)))) {
      return "";
    } else {
      return (fnName + "@" + al_str(idx) + ": adr-lbl references undefined local label: " + al_str(lbl));
    }
  } else if (al_truthy(xavA64LocalLblP(lbl))) {
    if (localLbls.has(lbl)) {
      return "";
    } else {
      return (fnName + "@" + al_str(idx) + ": adr-lbl references undefined local label: " + lbl);
    }
  } else if ((al_truthy(xavAmirRtReservedLblP(lbl)) || al_truthy(xavAmirRtTrampCodeLblP(lbl)))) {
    return (fnName + "@" + al_str(idx) + ": forbidden adr-lbl of runtime or trampoline label: " + lbl);
  } else if ((al_truthy(xavStrStartsWithP(lbl, "rt_")) &&
    (!al_truthy(xavA64CloLblP(lbl))) &&
    ((!al_truthy(xavAmirRtCallableP(lbl))) ||
      (xavAmirVecScratchSize(lbl) > 0n) ||
      al_equal(lbl, "rt_x64_wr_slow")))) {
    return (fnName + "@" + al_str(idx) + ": forbidden adr-lbl of runtime data or internal label: " + lbl);
  } else if ((al_truthy(strictP) && (!al_truthy(xavAmirCloStrictUnprivP(lbl))))) {
    return (fnName + "@" + al_str(idx) + ": forbidden adr-lbl of effectful builtin closure under --strict-unpriv: " + lbl);
  } else if (((al_truthy(xavAmirUserNsP(lbl, "xfn_")) || al_truthy(xavAmirUserNsP(lbl, "xfn:"))) &&
    (!fnEntries.has(lbl)))) {
    if (al_truthy(strictP)) {
      return (fnName + "@" + al_str(idx) + ": forbidden cross-unit code address under --strict-unpriv: " + lbl);
    } else if ((!al_truthy(xavEnvExtCallP(lbl)))) {
      return (fnName + "@" + al_str(idx) + ": forbidden cross-unit adr-lbl of non-exported code label: " + lbl);
    } else {
      return "";
    }
  } else {
    return "";
  }
}

/**
 * Check the `adr-ldr-x` (PC-relative load) label: only static value cells (module data, `rt_val_*`) may be read, never
 * a local or function code label, a jump table, or another runtime cell (e.g. the thread-context pointer
 * `rt_sa_main_tc`, which would escape TC provenance tracking).
 */
// local
/** @param {XaiStrSet} fnEntries @param {string} fnName @param {bigint} idx @returns {string} */
function xavA64AdrLdrPolicyErr(lbl, fnEntries, fnName, idx) {
  if ((!stringp(lbl))) {
    return (fnName + "@" + al_str(idx) + ": forbidden adr-ldr-x of local code label: " + al_str(lbl));
  } else if ((al_truthy(xavA64LocalLblP(lbl)) ||
    fnEntries.has(lbl) ||
    al_truthy(xavAmirUserNsP(lbl, "xfn_")) ||
    al_truthy(xavAmirUserNsP(lbl, "xfn:")) ||
    al_truthy(xavAmirUserNsP(lbl, "xjtbl_")) ||
    al_truthy(xavAmirRtTrampCodeLblP(lbl)))) {
    return (fnName + "@" + al_str(idx) + ": forbidden adr-ldr-x of code or jump-table label: " + lbl);
  } else if ((al_truthy(xavAmirRtReservedLblP(lbl)) ||
    (al_truthy(xavStrStartsWithP(lbl, "rt_")) && (!(al_truthy(xavStrStartsWithP(lbl, "rt_val_"))))))) {
    return (fnName + "@" + al_str(idx) + ": forbidden adr-ldr-x of runtime cell: " + lbl);
  } else {
    return "";
  }
}

/**
 * True when `adr-ldr-x` label `lbl` names a cell holding a tagged Alien value (module global `xglb_*`, interned symbol
 * `xsym_*`, quoted constant `xq_*`, bignum `xbig_*`, runtime constant `rt_val_*`), not raw constant-pool bits.
 */
// local
/** @returns {boolean} */
function xavA64ValueCellLblP(lbl) {
  return (
    stringp(lbl)
      ? al_or(
        xavStrStartsWithP(lbl, "xglb_"),
        () => al_or(
          xavStrStartsWithP(lbl, "xsym_"),
          () => al_or(
            xavStrStartsWithP(lbl, "xq_"),
            () => al_or(xavStrStartsWithP(lbl, "xbig_"), () => xavStrStartsWithP(lbl, "rt_val_"))
          )
        )
      )
      : null
  );
}

/**
 * Return the bitmask of GPRs `0..30` written by `ins` (excluding `sp=31`, including `stp-pre`/`ldp-post` base
 * writeback and `bl`/`blr` caller-saved `x0..x17` + `x30`).
 */
// local
/** @param {readonly unknown[]} ins @returns {bigint} */
function xavA64GprWriteMask(ins) {
  const op = head(ins);
  switch (op) {
    case sym("add-i"):
    case sym("mov-rr"):
    case sym("movz"):
    case sym("adr-lbl-add"):
    case sym("sub-i"):
    case sym("ldur-x"):
    case sym("ldr-x"):
    case sym("and-bm"):
    case sym("ubfm"):
    case sym("sbfm"):
    case sym("add-r"):
    case sym("sub-r"):
    case sym("cset"):
    case sym("adr-ldr-x"):
    case sym("movk"):
    case sym("csel"):
    case sym("orr-r"):
    case sym("eor-r"):
    case sym("and-r"):
    case sym("mul"):
    case sym("adr-lbl"):
    case sym("add-i12"):
    case sym("sub-i12"):
    case sym("movn"):
    case sym("neg-r"):
    case sym("mvn-r"):
    case sym("bic-r"):
    case sym("orr-bm"):
    case sym("eor-bm"):
    case sym("adds-i"):
    case sym("subs-i"):
    case sym("adds-r"):
    case sym("subs-r"):
    case sym("sdiv"):
    case sym("udiv"):
    {
      const r1 = xavI1(ins);
      if ((al_truthy(fixnump(r1)) && (r1 >= 0n) && (r1 < 31n))) {
        return xavBit(r1);
      } else {
        return 0n;
      }
    }
    case sym("stp-off"):
    case sym("stur-x"):
    case sym("str-x"):
    case sym("lbl"):
    case sym("bcond"):
    case sym("cmp-i"):
    case sym("b"):
    case sym("cmp-r"):
    case sym("cbz"):
    case sym("cbnz"):
    case sym("tst-bm"):
    case sym("ret"):
    case sym("brk"):
    {
      return 0n;
    }
    case sym("bl"):
    case sym("blr"):
    {
      return (262143n | xavBit(30n));
    }
    case sym("ldp-off"):
    {
      const r1 = xavI1(ins);
      const r2 = xavI2(ins);
      return (((r1 < 31n) ? xavBit(r1) : 0n) | ((r2 < 31n) ? xavBit(r2) : 0n));
    }
    case sym("stp-pre"):
    {
      const rb = xavI3(ins);
      if ((rb < 31n)) {
        return xavBit(rb);
      } else {
        return 0n;
      }
    }
    case sym("ldp-post"):
    {
      const r1 = xavI1(ins);
      const r2 = xavI2(ins);
      const rb = xavI3(ins);
      return (((r1 < 31n) ? xavBit(r1) : 0n) | (((r2 < 31n) ? xavBit(r2) : 0n) | ((rb < 31n) ? xavBit(rb) : 0n)));
    }
    case sym("tbz"):
    case sym("tbnz"):
    case sym("br"):
    case sym("nop"):
    case sym("align32"):
    case sym("dmb-ish"):
    case sym("dmb-ishld"):
    case sym("dmb-oshld"):
    case sym("dmb-osh"):
    case sym("dsb-ish"):
    case sym("dsb-ishst"):
    case sym("dsb-sy"):
    case sym("isb"):
    case sym("wfi"):
    case sym("yield"):
    case sym("clrex"):
    case sym("msr-sysreg"):
    case sym("dc-cvac"):
    case sym("dc-civac"):
    case sym("dc-ivac"):
    case sym("ic-ivau"):
    case sym("tlbi-aside1is"):
    case sym("tlbi-vae1is"):
    case sym("msr-daifset"):
    case sym("msr-daifclr"):
    case sym("cmp-sp"):
    case sym("cmp-r-asr63"):
    case sym("cmp-r-lsl"):
    case sym("cmp-r-lsr"):
    case sym("cmp-r-asr"):
    case sym("cmp-i12"):
    case sym("cmn-i"):
    case sym("cmn-i12"):
    case sym("ccmp-i"):
    case sym("tst-r"):
    case sym("tst-r-lsl"):
    case sym("tst-r-lsr"):
    case sym("tst-r-asr"):
    case sym("tst-bm0"):
    case sym("str-w"):
    case sym("str-h"):
    case sym("str-b"):
    case sym("str-d"):
    case sym("str-s"):
    case sym("str-q"):
    case sym("stur-w"):
    case sym("stur-h"):
    case sym("stur-b"):
    case sym("stur-d"):
    case sym("stur-s"):
    case sym("stur-q"):
    case sym("str-rx"):
    case sym("str-rw"):
    case sym("str-rh"):
    case sym("str-rb"):
    case sym("str-rd"):
    case sym("str-rs"):
    case sym("str-rq"):
    case sym("stp-d-off"):
    case sym("stp-q-off"):
    case sym("stlr-x"):
    case sym("stlr-w"):
    case sym("stlr-h"):
    case sym("stlr-b"):
    case sym("ldr-d"):
    case sym("ldr-s"):
    case sym("ldr-q"):
    case sym("ldur-d"):
    case sym("ldur-s"):
    case sym("ldur-q"):
    case sym("ldr-rd"):
    case sym("ldr-rs"):
    case sym("ldr-rq"):
    case sym("ldp-d-off"):
    case sym("ldp-q-off"):
    case sym("fadd-d"):
    case sym("fsub-d"):
    case sym("fmul-d"):
    case sym("fdiv-d"):
    case sym("fsqrt-d"):
    case sym("frintm-d"):
    case sym("frintp-d"):
    case sym("frintz-d"):
    case sym("fmadd-d"):
    case sym("fmsub-d"):
    case sym("fcmp-d"):
    case sym("fcsel-d"):
    case sym("fmov-dd"):
    case sym("fmov-dx"):
    case sym("scvtf-dx"):
    case sym("fadd-s"):
    case sym("fsub-s"):
    case sym("fmul-s"):
    case sym("fdiv-s"):
    case sym("fsqrt-s"):
    case sym("fmadd-s"):
    case sym("fmsub-s"):
    case sym("fcmp-s"):
    case sym("fmov-ss"):
    case sym("fmov-sx"):
    case sym("fcvt-ds"):
    case sym("fcvt-sd"):
    case sym("fcvt-sh"):
    case sym("fcvt-hs"):
    case sym("cnt-8b"):
    case sym("addv-8b"):
    case sym("v-add"):
    case sym("v-sub"):
    case sym("v-mul"):
    case sym("v-mla"):
    case sym("v-smin"):
    case sym("v-smax"):
    case sym("v-cmeq"):
    case sym("v-cmgt"):
    case sym("v-fadd"):
    case sym("v-fsub"):
    case sym("v-fmul"):
    case sym("v-fdiv"):
    case sym("v-fsqrt"):
    case sym("v-fmla"):
    case sym("v-fmls"):
    case sym("v-fcmeq"):
    case sym("v-fcmgt"):
    case sym("v-orr"):
    case sym("v-and"):
    case sym("v-eor"):
    case sym("v-bsl"):
    case sym("v-mov"):
    case sym("v-fcvtl"):
    case sym("v-fcvtl2"):
    case sym("v-sxtl"):
    case sym("v-ushr"):
    case sym("v-usra"):
    case sym("v-addv"):
    case sym("v-sminv"):
    case sym("v-smaxv"):
    case sym("v-addp-d"):
    case sym("v-faddp-d"):
    case sym("v-dup-gpr"):
    case sym("v-dup-elt"):
    case sym("v-dup-s"):
    case sym("v-dup-d"):
    case sym("v-movi0"):
    case sym("fmov-di"):
    case sym("v-smull-h8"):
    case sym("v-smull2-h8"):
    case sym("v-smull-s4"):
    case sym("v-smull2-s4"):
    case sym("v-addp-s4"):
    case sym("v-saddlp-s4"):
    case sym("v-sdot-s4"):
    case sym("v-zip1-d"):
    case sym("v-fcvtl-h"):
    case sym("v-fcvtl2-h"):
    case sym("v-fcvtn-h"):
    case sym("v-fcvtn2-h"):
    case sym("v-rev32"):
    case sym("v-sha1c"):
    case sym("v-sha1p"):
    case sym("v-sha1m"):
    case sym("v-sha1su0"):
    case sym("v-sha1h"):
    case sym("v-sha1su1"):
    case sym("v-sha256h"):
    case sym("v-sha256h2"):
    case sym("v-sha256su0"):
    case sym("v-sha256su1"):
    {
      return 0n;
    }
    case sym("hvc"):
    case sym("smc"):
    {
      return 262143n;
    }
    case sym("adr-str-x"):
    {
      const r2 = xavI2(ins);
      if ((r2 < 31n)) {
        return xavBit(r2);
      } else {
        return 0n;
      }
    }
    case sym("casal-x"):
    case sym("casal-w"):
    case sym("casal-h"):
    case sym("casal-b"):
    {
      const rs = xavI1(ins);
      if ((rs < 31n)) {
        return xavBit(rs);
      } else {
        return 0n;
      }
    }
    case sym("ldaddal-x"):
    case sym("ldaddal-w"):
    case sym("ldaddal-h"):
    case sym("ldaddal-b"):
    case sym("swpal-x"):
    case sym("swpal-w"):
    case sym("swpal-h"):
    case sym("swpal-b"):
    case sym("ldsetal-x"):
    case sym("ldsetal-w"):
    case sym("ldclral-x"):
    case sym("ldclral-w"):
    {
      const rt = xavI2(ins);
      if ((rt < 31n)) {
        return xavBit(rt);
      } else {
        return 0n;
      }
    }
    default:
    {
      const r1 = xavI1(ins);
      if ((al_truthy(fixnump(r1)) && (r1 >= 0n) && (r1 < 31n))) {
        return xavBit(r1);
      } else {
        return 0n;
      }
    }
  }
}

/** Return bitmask `(1 << r)` for GPR `r`, including bit 31 only when `sp-p` is true (`reg 31` is SP, not XZR). */
// local
/** @param {bigint} r @param {boolean} spP @returns {bigint} */
function xavA64RegBit(r, spP) {
  if (((r < 0n) || (r > 31n))) {
    return 0n;
  } else if ((r === 31n)) {
    if (al_truthy(spP)) {
      return xavBit(31n);
    } else {
      return 0n;
    }
  } else {
    return xavBit(r);
  }
}

/**
 * Return the bitmask of GPR value-source operands read by `ins` (excluding memory base registers on loads/stores,
 * and distinguishing `reg 31` = SP vs XZR per opcode matching `xa-be-a64-inst-word`).
 */
// local
/** @param {readonly unknown[]} ins @returns {bigint} */
function xavA64GprValReadMask(ins) {
  const op = head(ins);
  switch (op) {
    case sym("movz"):
    case sym("adr-lbl-add"):
    case sym("lbl"):
    case sym("bl"):
    case sym("bcond"):
    case sym("ldur-x"):
    case sym("ldr-x"):
    case sym("ldp-off"):
    case sym("b"):
    case sym("ret"):
    case sym("cset"):
    case sym("adr-lbl"):
    case sym("adr-ldr-x"):
    case sym("ldp-post"):
    case sym("brk"):
    {
      return 0n;
    }
    case sym("add-i"):
    case sym("mov-rr"):
    case sym("sub-i"):
    {
      return xavA64RegBit(xavI2(ins), true);
    }
    case sym("and-bm"):
    case sym("ubfm"):
    case sym("sbfm"):
    case sym("orr-bm"):
    case sym("eor-bm"):
    case sym("mvn-r"):
    case sym("neg-r"):
    {
      return xavA64RegBit(xavI2(ins), null);
    }
    case sym("add-r"):
    case sym("sub-r"):
    case sym("orr-r"):
    case sym("eor-r"):
    case sym("and-r"):
    case sym("bic-r"):
    case sym("mul"):
    case sym("csel"):
    case sym("adds-r"):
    case sym("subs-r"):
    {
      return (xavA64RegBit(xavI2(ins), null) | xavA64RegBit(xavI3(ins), null));
    }
    case sym("stp-off"):
    {
      return (xavA64RegBit(xavI1(ins), null) | xavA64RegBit(xavI2(ins), null));
    }
    case sym("stur-x"):
    case sym("str-x"):
    case sym("msr-sysreg"):
    case sym("dc-cvac"):
    case sym("dc-civac"):
    case sym("dc-ivac"):
    case sym("ic-ivau"):
    case sym("tlbi-aside1is"):
    case sym("tlbi-vae1is"):
    {
      return xavA64RegBit(xavI1(ins), null);
    }
    case sym("cmp-i"):
    {
      return xavA64RegBit(xavI1(ins), true);
    }
    case sym("hvc"):
    case sym("smc"):
    {
      return 15n;
    }
    case sym("nop"):
    case sym("align32"):
    case sym("dmb-ish"):
    case sym("dmb-ishld"):
    case sym("dmb-oshld"):
    case sym("dmb-osh"):
    case sym("dsb-ish"):
    case sym("dsb-ishst"):
    case sym("dsb-sy"):
    case sym("isb"):
    case sym("wfi"):
    case sym("yield"):
    case sym("clrex"):
    case sym("movn"):
    case sym("mrs-sysreg"):
    case sym("msr-daifset"):
    case sym("msr-daifclr"):
    case sym("ldr-w"):
    case sym("ldrsw-x"):
    case sym("ldr-h"):
    case sym("ldrsh-x"):
    case sym("ldr-b"):
    case sym("ldrsb-x"):
    case sym("ldr-d"):
    case sym("ldr-s"):
    case sym("ldr-q"):
    case sym("ldur-w"):
    case sym("ldursw-x"):
    case sym("ldur-h"):
    case sym("ldursh-x"):
    case sym("ldur-b"):
    case sym("ldursb-x"):
    case sym("ldur-d"):
    case sym("ldur-s"):
    case sym("ldur-q"):
    case sym("ldp-d-off"):
    case sym("ldp-q-off"):
    case sym("ldar-x"):
    case sym("ldar-w"):
    case sym("ldar-h"):
    case sym("ldar-b"):
    case sym("ldaxr-x"):
    case sym("ldaxr-w"):
    case sym("ldaxr-h"):
    case sym("ldaxr-b"):
    case sym("ldr-rx"):
    case sym("ldr-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rh"):
    case sym("ldrsh-rx"):
    case sym("ldr-rb"):
    case sym("ldrsb-rx"):
    case sym("ldr-rd"):
    case sym("ldr-rs"):
    case sym("ldr-rq"):
    case sym("fadd-d"):
    case sym("fsub-d"):
    case sym("fmul-d"):
    case sym("fdiv-d"):
    case sym("fsqrt-d"):
    case sym("frintm-d"):
    case sym("frintp-d"):
    case sym("frintz-d"):
    case sym("fmadd-d"):
    case sym("fmsub-d"):
    case sym("fcmp-d"):
    case sym("fcsel-d"):
    case sym("fmov-dd"):
    case sym("fmov-xd"):
    case sym("fcvtzs-xd"):
    case sym("fadd-s"):
    case sym("fsub-s"):
    case sym("fmul-s"):
    case sym("fdiv-s"):
    case sym("fsqrt-s"):
    case sym("fmadd-s"):
    case sym("fmsub-s"):
    case sym("fcmp-s"):
    case sym("fmov-ss"):
    case sym("fmov-xs"):
    case sym("fcvt-ds"):
    case sym("fcvt-sd"):
    case sym("fcvt-sh"):
    case sym("fcvt-hs"):
    case sym("cnt-8b"):
    case sym("addv-8b"):
    case sym("v-add"):
    case sym("v-sub"):
    case sym("v-mul"):
    case sym("v-mla"):
    case sym("v-smin"):
    case sym("v-smax"):
    case sym("v-cmeq"):
    case sym("v-cmgt"):
    case sym("v-fadd"):
    case sym("v-fsub"):
    case sym("v-fmul"):
    case sym("v-fdiv"):
    case sym("v-fsqrt"):
    case sym("v-fmla"):
    case sym("v-fmls"):
    case sym("v-fcmeq"):
    case sym("v-fcmgt"):
    case sym("v-orr"):
    case sym("v-and"):
    case sym("v-eor"):
    case sym("v-bsl"):
    case sym("v-mov"):
    case sym("v-fcvtl"):
    case sym("v-fcvtl2"):
    case sym("v-sxtl"):
    case sym("v-ushr"):
    case sym("v-usra"):
    case sym("v-addv"):
    case sym("v-sminv"):
    case sym("v-smaxv"):
    case sym("v-addp-d"):
    case sym("v-faddp-d"):
    case sym("v-dup-elt"):
    case sym("v-dup-s"):
    case sym("v-dup-d"):
    case sym("v-movi0"):
    case sym("fmov-di"):
    case sym("v-smull-h8"):
    case sym("v-smull2-h8"):
    case sym("v-smull-s4"):
    case sym("v-smull2-s4"):
    case sym("v-addp-s4"):
    case sym("v-saddlp-s4"):
    case sym("v-sdot-s4"):
    case sym("v-zip1-d"):
    case sym("v-umov-b"):
    case sym("v-umov-h"):
    case sym("v-umov-s"):
    case sym("v-umov-d"):
    case sym("v-smov-b"):
    case sym("v-smov-h"):
    case sym("v-smov-s"):
    case sym("v-fcvtl-h"):
    case sym("v-fcvtl2-h"):
    case sym("v-fcvtn-h"):
    case sym("v-fcvtn2-h"):
    case sym("v-rev32"):
    case sym("v-sha1c"):
    case sym("v-sha1p"):
    case sym("v-sha1m"):
    case sym("v-sha1su0"):
    case sym("v-sha1h"):
    case sym("v-sha1su1"):
    case sym("v-sha256h"):
    case sym("v-sha256h2"):
    case sym("v-sha256su0"):
    case sym("v-sha256su1"):
    {
      return 0n;
    }
    case sym("movk"):
    {
      return xavA64RegBit(xavI1(ins), null);
    }
    case sym("add-i12"):
    case sym("sub-i12"):
    case sym("adds-i"):
    case sym("adds-i12"):
    case sym("subs-i"):
    case sym("subs-i12"):
    {
      return xavA64RegBit(xavI2(ins), true);
    }
    case sym("add-ext"):
    case sym("sub-ext"):
    {
      return (xavA64RegBit(xavI2(ins), true) | xavA64RegBit(xavI3(ins), null));
    }
    case sym("cmp-i12"):
    case sym("cmn-i"):
    case sym("cmn-i12"):
    {
      return xavA64RegBit(xavI1(ins), true);
    }
    case sym("cmp-sp"):
    {
      return (xavA64RegBit(xavI1(ins), true) | xavA64RegBit(xavI2(ins), null));
    }
    case sym("clz"):
    case sym("rbit"):
    case sym("rev"):
    case sym("rev32"):
    case sym("fmov-dx"):
    case sym("fmov-sx"):
    case sym("scvtf-dx"):
    case sym("ror-i32"):
    case sym("ror-i64"):
    case sym("and-bm0"):
    case sym("orr-bm0"):
    case sym("eor-bm0"):
    {
      return xavA64RegBit(xavI2(ins), null);
    }
    case sym("v-dup-gpr"):
    {
      return xavA64RegBit(xavI3(ins), null);
    }
    case sym("add-r-lsl"):
    case sym("add-r-lsr"):
    case sym("add-r-asr"):
    case sym("sub-r-lsl"):
    case sym("sub-r-lsr"):
    case sym("sub-r-asr"):
    case sym("orn-r"):
    case sym("and-r-lsl"):
    case sym("and-r-lsr"):
    case sym("and-r-asr"):
    case sym("orr-r-lsl"):
    case sym("orr-r-lsr"):
    case sym("orr-r-asr"):
    case sym("eor-r-lsl"):
    case sym("eor-r-lsr"):
    case sym("eor-r-asr"):
    case sym("smulh"):
    case sym("umulh"):
    case sym("sdiv"):
    case sym("udiv"):
    case sym("udiv32"):
    case sym("lslv"):
    case sym("lsrv"):
    case sym("asrv"):
    case sym("rorv"):
    case sym("rorv32"):
    case sym("crc32cb"):
    case sym("crc32ch"):
    case sym("crc32cw"):
    case sym("crc32cx"):
    case sym("csinc"):
    case sym("csinv"):
    case sym("csneg"):
    {
      return (xavA64RegBit(xavI2(ins), null) | xavA64RegBit(xavI3(ins), null));
    }
    case sym("madd"):
    case sym("msub"):
    {
      return (xavA64RegBit(xavI2(ins), null) | (xavA64RegBit(xavI3(ins), null) | xavA64RegBit(xavI4(ins), null)));
    }
    case sym("cmp-r"):
    case sym("cmp-r-asr63"):
    case sym("cmp-r-lsl"):
    case sym("cmp-r-lsr"):
    case sym("cmp-r-asr"):
    case sym("tst-r"):
    case sym("tst-r-lsl"):
    case sym("tst-r-lsr"):
    case sym("tst-r-asr"):
    {
      return (xavA64RegBit(xavI1(ins), null) | xavA64RegBit(xavI2(ins), null));
    }
    case sym("ccmp-i"):
    case sym("tst-bm"):
    case sym("tst-bm0"):
    case sym("cbz"):
    case sym("cbnz"):
    case sym("tbz"):
    case sym("tbnz"):
    case sym("br"):
    case sym("blr"):
    case sym("adr-str-x"):
    case sym("str-w"):
    case sym("str-h"):
    case sym("str-b"):
    case sym("stur-w"):
    case sym("stur-h"):
    case sym("stur-b"):
    case sym("stlr-x"):
    case sym("stlr-w"):
    case sym("stlr-h"):
    case sym("stlr-b"):
    case sym("str-rx"):
    case sym("str-rw"):
    case sym("str-rh"):
    case sym("str-rb"):
    {
      return xavA64RegBit(xavI1(ins), null);
    }
    case sym("stp-pre"):
    {
      return (xavA64RegBit(xavI1(ins), null) | xavA64RegBit(xavI2(ins), null));
    }
    case sym("stlxr-x"):
    case sym("stlxr-w"):
    case sym("stlxr-h"):
    case sym("stlxr-b"):
    {
      return xavA64RegBit(xavI2(ins), null);
    }
    case sym("casal-x"):
    case sym("casal-w"):
    case sym("casal-h"):
    case sym("casal-b"):
    {
      return (xavA64RegBit(xavI1(ins), null) | xavA64RegBit(xavI2(ins), null));
    }
    case sym("ldaddal-x"):
    case sym("ldaddal-w"):
    case sym("ldaddal-h"):
    case sym("ldaddal-b"):
    case sym("swpal-x"):
    case sym("swpal-w"):
    case sym("swpal-h"):
    case sym("swpal-b"):
    case sym("ldsetal-x"):
    case sym("ldsetal-w"):
    case sym("ldclral-x"):
    case sym("ldclral-w"):
    {
      return xavA64RegBit(xavI1(ins), null);
    }
    default:
    {
      return 0n;
    }
  }
}

/**
 * Construct a 32-slot AArch64 abstract state vector:
 *   0:sp-off 1:framed 2:fp-saved 3:fp-off 4:cs-dirty (bits 0..6 x19..x25, 7..14 d8..d15)
 *   5:cs-saves (keys 19..25 GPR, 108..115 d8..d15) 6:ubnds 7:um 8:hp-pre 9:hp-cand 10:hp-rem 11:clo-m 12:clofn-m
 *   13:consts 14:tc-ptrs 15:stk-ptrs 16:unk-m 17:ctop-m 18:ccand-m 19:crec-m
 *   20:flags 21:x9-save-sp (0 when unsaved, else exact negative sp-off of saved x9)
 *   22:elig-m (closure-eligible GPRs) 23:eslots (stack words: bit 1 eligible, bit 2 static-address tainted, bit 4
 *      a spilled dead scratch register, xav-a64-dead-spill-p)
 *   24:tcf (TC words written here: bit 1 forged / not eligible, bit 2 static-address tainted)
 *   25:sa-m (GPRs holding or derived from a static label address)
 *   26:hstk (own installed catch handlers: nil never installed, (h (blk sp fp) ...) innermost first, or unk)
 *   27:ftop-m (GPRs holding the current catch top, loaded from [x28 + 208] since the last catch-top store or call)
 *   28:fsa-m (FP/SIMD registers v0..v31 holding bits derived from a static label address)
 *   29:fuel-m (sandbox fuel copies, xav-a64-step-fuel: bits 0..29 x0..x29 equal [x28 + 328], bits 30..59 x0..x29
 *      hold it minus a positive immediate)
 *   30:env-w (closure-environment identity, xav-a64-step-env: bits 0..28 Q (x0..x28 other than x9 known bit-identical
 *      to x9), bits 29..57 WR (clofn-m code words of a guarded closure bit-identical to the current x9), bit 58 EN (x9
 *      still holds the closure an x9 reader was entered with, xav-a64-env-en-p)) 31:hdlv (xav-a64-hdlv-post)
 *   32:us (allocated but unwritten stack bytes as ascending disjoint entry-SP-relative `(lo . hi)` ranges, xav-a64-step-us)
 *   33:cd-m (call-clobbered-dead GPR bitmask for x0..x30, mirroring x86-64 slot 13, xav-a64-step-cd)
 *   flags (20): 1 after rt_alloc, 2 x9 verified non-null catch top, 4 x9 spilled, 8 catch top proven null (ztop), 16 mv-marker cleared
 */
// local
/** @param {bigint} spOff @param {bigint} fpOff @param {bigint} csDirty @param {XaiIntIntMap} csSaves @param {XaiIntIntMap} ubnds @param {bigint} um @param {XaiIntIntMap} hpPre @param {bigint} hpCand @param {bigint} hpRem @param {bigint} cloM @param {bigint} clofnM @param {XaiIntIntMap} consts @param {XaiIntIntMap} tcPtrs @param {XaiIntIntMap} stkPtrs @param {bigint} unkM @param {bigint} ctopM @param {bigint} ccandM @param {bigint} crecM @param {bigint} flags @param {bigint} x9SaveSp @param {bigint} eligM @param {XaiIntIntMap} eslots @param {XaiIntIntMap} tcf @param {bigint} saM @param {bigint} ftopM @param {bigint} fsaM @param {bigint} fuelM @param {bigint} envW @param {bigint} hdlv @param {bigint} cdM @returns {readonly unknown[]} */
function xavA64MkSt(spOff, framed, fpSaved, fpOff, csDirty, csSaves, ubnds, um, hpPre, hpCand, hpRem, cloM, clofnM, consts, tcPtrs, stkPtrs, unkM, ctopM, ccandM, crecM, flags, x9SaveSp, eligM, eslots, tcf, saM, hstk, ftopM, fsaM, fuelM, envW, hdlv, us, cdM) {
  return [
    spOff,
    framed,
    fpSaved,
    fpOff,
    csDirty,
    csSaves,
    ubnds,
    um,
    hpPre,
    hpCand,
    hpRem,
    cloM,
    clofnM,
    consts,
    tcPtrs,
    stkPtrs,
    unkM,
    ctopM,
    ccandM,
    crecM,
    flags,
    x9SaveSp,
    eligM,
    eslots,
    tcf,
    saM,
    hstk,
    ftopM,
    fsaM,
    fuelM,
    envW,
    hdlv,
    us,
    cdM
  ];
}

/**
 * Return the initial AArch64 entry state (sp-off=0, unframed, all callee-saved clean, x28 -> TC+0, only the
 * parameter registers x0..x7 closure-eligible).
 */
// local
/** @returns {readonly unknown[]} */
function xavA64EntrySt() {
  return xavA64MkSt(0n, null, null, 0n, 0n, new Map(), new Map(), 0n, new Map(), 0n, 0n, 0n, 0n, new Map(), mapPut(new Map(), 28n, 0n), new Map(), 0n, 0n, 0n, 0n, 31744n, 0n, 255n, new Map(), new Map(), 0n, null, 0n, 0n, 0n, 0n, 0n, null, 0n);
}

/**
 * True when catch-handler stack `h` may hold a record this function installed (or is unknown), so the frame must not
 * be left and a potential throw reaches one of its handlers.
 */
// local
/** @returns {boolean} */
function xavA64HstkLiveP(h) {
  return (al_eq(h, sym("unk")) || (pairp(h) && pairp(tail(h))));
}

/**
 * Merge two catch-handler stacks at a CFG join: equal stacks stay, two empty ones become installed-before `(h)`, and
 * any other pair is a mismatch (`unk`, which the caller rejects).
 */
// local
function xavA64HstkMerge(a, b) {
  if (al_equal(a, b)) {
    return a;
  } else if (((!al_truthy(xavA64HstkLiveP(a))) && (!al_truthy(xavA64HstkLiveP(b))))) {
    return [sym("h")];
  } else {
    return sym("unk");
  }
}

/** Intersect two `int -> int` maps keeping only keys mapped to the exact same value on both sides. */
// local
/** @param {XaiIntList} ks @param {XaiIntIntMap} a @param {XaiIntIntMap} b @param {XaiIntIntMap} acc @returns {XaiIntIntMap} */
function xavA64MapEqInterLoop(ks, a, b, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    if ((b.has(k) && ((a.get(k) ?? null) === (b.get(k) ?? null)))) {
      return xavA64MapEqInterLoop(tail(ks), a, b, mapPut(acc, k, (a.get(k) ?? null)));
    } else {
      return xavA64MapEqInterLoop(tail(ks), a, b, acc);
    }
  }
}

/**
 * Compare two `int -> int` maps by pointer identity, length, then entries (every entry of `a` in `b` with the same
 * value: an unordered map-fold, so no sorted key list is built).
 */
// local
/** @param {XaiIntIntMap} a @param {XaiIntIntMap} b @returns {boolean} */
function xavA64ImapEqP(a, b) {
  if (al_eq(a, b)) {
    return true;
  } else if ((!(al_len(a) === al_len(b)))) {
    return null;
  } else if ((al_len(a) === 0n)) {
    return true;
  } else {
    return al_map_fold(((acc, k, v) => {
      return (al_truthy(acc) ? (al_bool(b.has(k)) && al_bool((v === (b.get(k) ?? null)))) : null);
    }), true, a);
  }
}

/** Merge two AArch64 unsigned upper-bound maps (`r in 0..30`, bitmask `um`), keeping `max` on common regs. */
// local
/** @param {XaiIntList} ks @param {XaiIntIntMap} u1 @param {XaiIntIntMap} u2 @param {XaiIntIntMap} acc @param {bigint} am @returns {[XaiIntIntMap, bigint]} */
function xavA64UbndMergeLoop(ks, u1, u2, acc, am) {
  if ((ks === null)) {
    return [acc, am];
  } else {
    const r = head(ks);
    if (u2.has(r)) {
      const v1 = (u1.get(r) ?? null);
      const v2 = (u2.get(r) ?? null);
      if (((!(v1 === v2)) && ((v1 >= 2147483648n) || (v2 >= 2147483648n)))) {
        return xavA64UbndMergeLoop(tail(ks), u1, u2, acc, am);
      } else {
        return xavA64UbndMergeLoop(tail(ks), u1, u2, mapPut(acc, r, ((v2 > v1) ? v2 : v1)), (am | xavBit(r)));
      }
    } else {
      return xavA64UbndMergeLoop(tail(ks), u1, u2, acc, am);
    }
  }
}

/** Delete every GPR in 31-bit mask `kill` from an `int -> int` map. */
// local
/** @param {XaiIntIntMap} m @param {bigint} kill @param {bigint} r @returns {XaiIntIntMap} */
function xavA64DelMaskLoop(m, kill, r) {
  if (((kill === 0n) || (al_len(m) === 0n))) {
    return m;
  } else if (((kill & 1n) === 0n)) {
    return xavA64DelMaskLoop(m, (kill >> 1n), al_wrap((r + 1n)));
  } else {
    return xavA64DelMaskLoop(mapDel(m, r), (kill >> 1n), al_wrap((r + 1n)));
  }
}

/** Clear bitmask `kill` from `(ubnds, um)` for GPRs `0..30`. */
// local
/** @param {XaiIntIntMap} ubnds @param {bigint} um @param {bigint} kill @returns {[XaiIntIntMap, bigint]} */
function xavA64UbndKill(ubnds, um, kill) {
  const k = (um & kill);
  if ((k === 0n)) {
    return [ubnds, um];
  } else {
    return [xavA64DelMaskLoop(ubnds, k, 0n), (um & (k ^ 2147483647n))];
  }
}

/** Tighten GPR `r`'s exclusive unsigned upper bound (`0 <= unsigned(r) < u`, `u > 0`). */
// local
/** @param {XaiIntIntMap} ubnds @param {bigint} um @param {bigint} r @param {bigint} u @returns {[XaiIntIntMap, bigint]} */
function xavA64UbndTighten(ubnds, um, r, u) {
  if (((r < 0n) || (r >= 31n) || (u <= 0n))) {
    return [ubnds, um];
  } else {
    const bit = xavBit(r);
    if ((!((um & bit) === 0n))) {
      if ((u < (ubnds.get(r) ?? null))) {
        return [mapPut(ubnds, r, u), um];
      } else {
        return [ubnds, um];
      }
    } else {
      return [mapPut(ubnds, r, u), (um | bit)];
    }
  }
}

/** Exact structural equality of two AArch64 abstract states. */
// local
/** @param {readonly unknown[]} a @param {readonly unknown[]} b @returns {boolean} */
function xavA64StEqP(a, b) {
  return (
    al_eq(a, b)
      ? true
      : (
        (al_at(a, 0n) === al_at(b, 0n))
          ? (
            al_eq(al_at(a, 1n), al_at(b, 1n))
              ? (
                al_eq(al_at(a, 2n), al_at(b, 2n))
                  ? (
                    (al_at(a, 3n) === al_at(b, 3n))
                      ? (
                        (al_at(a, 4n) === al_at(b, 4n))
                          ? (
                            (al_at(a, 7n) === al_at(b, 7n))
                              ? (
                                (al_at(a, 9n) === al_at(b, 9n))
                                  ? (
                                    (al_at(a, 10n) === al_at(b, 10n))
                                      ? (
                                        (al_at(a, 11n) === al_at(b, 11n))
                                          ? (
                                            (al_at(a, 12n) === al_at(b, 12n))
                                              ? (
                                                (al_at(a, 16n) === al_at(b, 16n))
                                                  ? (
                                                    (al_at(a, 17n) === al_at(b, 17n))
                                                      ? (
                                                        (al_at(a, 18n) === al_at(b, 18n))
                                                          ? (
                                                            (al_at(a, 19n) === al_at(b, 19n))
                                                              ? (
                                                                (al_at(a, 20n) === al_at(b, 20n))
                                                                  ? (
                                                                    (al_at(a, 21n) === al_at(b, 21n))
                                                                      ? (
                                                                        (al_at(a, 22n) === al_at(b, 22n))
                                                                          ? (
                                                                            (al_at(a, 25n) === al_at(b, 25n))
                                                                              ? (
                                                                                (al_eq(al_at(a, 26n), al_at(b, 26n)) || al_equal(al_at(a, 26n), al_at(b, 26n)))
                                                                                  ? (
                                                                                    (al_at(a, 27n) === al_at(b, 27n))
                                                                                      ? (
                                                                                        (al_at(a, 28n) === al_at(b, 28n))
                                                                                          ? (
                                                                                            (al_at(a, 29n) === al_at(b, 29n))
                                                                                              ? (
                                                                                                (al_at(a, 30n) === al_at(b, 30n))
                                                                                                  ? (
                                                                                                    (al_at(a, 31n) === al_at(b, 31n))
                                                                                                      ? (
                                                                                                        (al_at(a, 33n) === al_at(b, 33n))
                                                                                                          ? (
                                                                                                            (al_eq(al_at(a, 32n), al_at(b, 32n)) || al_equal(al_at(a, 32n), al_at(b, 32n)))
                                                                                                              ? (
                                                                                                                al_truthy((al_eq(al_at(a, 23n), al_at(b, 23n)) ? true : xavA64ImapEqP(al_at(a, 23n), al_at(b, 23n))))
                                                                                                                  ? (
                                                                                                                    al_truthy((al_eq(al_at(a, 24n), al_at(b, 24n)) ? true : xavA64ImapEqP(al_at(a, 24n), al_at(b, 24n))))
                                                                                                                      ? (
                                                                                                                        al_truthy((al_eq(al_at(a, 5n), al_at(b, 5n)) ? true : xavA64ImapEqP(al_at(a, 5n), al_at(b, 5n))))
                                                                                                                          ? (
                                                                                                                            al_truthy((al_eq(al_at(a, 6n), al_at(b, 6n)) ? true : xavA64ImapEqP(al_at(a, 6n), al_at(b, 6n))))
                                                                                                                              ? (
                                                                                                                                al_truthy((al_eq(al_at(a, 8n), al_at(b, 8n)) ? true : xavA64ImapEqP(al_at(a, 8n), al_at(b, 8n))))
                                                                                                                                  ? (
                                                                                                                                    al_truthy((al_eq(al_at(a, 13n), al_at(b, 13n)) ? true : xavA64ImapEqP(al_at(a, 13n), al_at(b, 13n))))
                                                                                                                                      ? (
                                                                                                                                        al_truthy((al_eq(al_at(a, 14n), al_at(b, 14n)) ? true : xavA64ImapEqP(al_at(a, 14n), al_at(b, 14n))))
                                                                                                                                          ? (al_eq(al_at(a, 15n), al_at(b, 15n)) ? true : xavA64ImapEqP(al_at(a, 15n), al_at(b, 15n)))
                                                                                                                                          : null
                                                                                                                                      )
                                                                                                                                      : null
                                                                                                                                  )
                                                                                                                                  : null
                                                                                                                              )
                                                                                                                              : null
                                                                                                                          )
                                                                                                                          : null
                                                                                                                      )
                                                                                                                      : null
                                                                                                                  )
                                                                                                                  : null
                                                                                                              )
                                                                                                              : null
                                                                                                          )
                                                                                                          : null
                                                                                                      )
                                                                                                      : null
                                                                                                  )
                                                                                                  : null
                                                                                              )
                                                                                              : null
                                                                                          )
                                                                                          : null
                                                                                      )
                                                                                      : null
                                                                                  )
                                                                                  : null
                                                                              )
                                                                              : null
                                                                          )
                                                                          : null
                                                                      )
                                                                      : null
                                                                  )
                                                                  : null
                                                              )
                                                              : null
                                                          )
                                                          : null
                                                      )
                                                      : null
                                                  )
                                                  : null
                                              )
                                              : null
                                          )
                                          : null
                                      )
                                      : null
                                  )
                                  : null
                              )
                              : null
                          )
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      )
  );
}

/** Collect bitmask of keys in `ks` that are missing from `other`, for union tainting at CFG merge. */
// local
/** @param {XaiIntList} ks @param {XaiIntIntMap} other @param {bigint} unk @returns {bigint} */
function xavA64PtrOnlyBLoop(ks, other, unk) {
  if ((ks === null)) {
    return unk;
  } else {
    const k = head(ks);
    return xavA64PtrOnlyBLoop(tail(ks), other, (other.has(k) ? unk : (unk | xavBit(k))));
  }
}

/**
 * Merge two `tc-ptrs` or `stk-ptrs` maps over their key UNION: identical offsets stay exact; one-sided or
 * disagreeing keys are tainted into `unk` (with `crec-keep` masking registers proven valid catch records on both edges).
 */
// local
/** @param {XaiIntList} ks @param {XaiIntIntMap} a @param {XaiIntIntMap} b @param {bigint} crecKeep @param {XaiIntIntMap} acc @param {bigint} unk @returns {[XaiIntIntMap, bigint]} */
function xavA64PtrMergeA(ks, a, b, crecKeep, acc, unk) {
  if ((ks === null)) {
    return [acc, unk];
  } else {
    const k = head(ks);
    if ((b.has(k) && ((a.get(k) ?? null) === (b.get(k) ?? null)))) {
      return xavA64PtrMergeA(tail(ks), a, b, crecKeep, mapPut(acc, k, (a.get(k) ?? null)), unk);
    } else if ((!((crecKeep & xavBit(k)) === 0n))) {
      return xavA64PtrMergeA(tail(ks), a, b, crecKeep, acc, unk);
    } else {
      return xavA64PtrMergeA(tail(ks), a, b, crecKeep, acc, (unk | xavBit(k)));
    }
  }
}

/** Collect bitmask of GPRs mapped to exact catch-record base offset `8704` in `tc-ptrs`. */
// local
/** @param {XaiIntList} ks @param {XaiIntIntMap} tc @param {bigint} acc @returns {bigint} */
function xavA64TcCrecMask(ks, tc, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    return xavA64TcCrecMask(tail(ks), tc, (((tc.get(k) ?? null) === 8704n) ? (acc | xavBit(k)) : acc));
  }
}

/** Merge two AArch64 abstract states at a CFG join; fails closed when stack depth or frame status disagrees. */
// local
/** @param {readonly unknown[]} a @param {readonly unknown[]} b @param {string} fnName @param {bigint} blk @returns {[boolean, readonly unknown[], string]} */
function xavA64StMerge(a, b, fnName, blk) {
  if ((!((al_at(a, 0n) === al_at(b, 0n)) &&
    al_eq(al_at(a, 1n), al_at(b, 1n)) &&
    al_eq(al_at(a, 2n), al_at(b, 2n)) &&
    (al_at(a, 3n) === al_at(b, 3n))))) {
    return [null, a, (fnName + "@B" + al_str(blk) + ": stack/frame mismatch at CFG merge (sp=" + al_str(al_at(a, 0n)) + " vs " + al_str(al_at(b, 0n)) + ", framed=" + al_str(al_at(a, 1n)) + " vs " + al_str(al_at(b, 1n)) + ")")];
  } else if (al_truthy(xavA64StEqP(a, b))) {
    return [true, a, ""];
  } else if (al_eq(xavA64HstkMerge(al_at(a, 26n), al_at(b, 26n)), sym("unk"))) {
    return [null, a, (fnName + "@B" + al_str(blk) + ": catch handler stack mismatch at CFG merge")];
  } else {
    const [nu, num] = (al_eq(al_at(a, 6n), al_at(b, 6n)) ? [al_at(a, 6n), al_at(a, 7n)] : (((al_at(a, 7n) & al_at(b, 7n)) === 0n) ? [new Map(), 0n] : xavA64UbndMergeLoop(mapKeys(al_at(a, 6n)), al_at(a, 6n), al_at(b, 6n), new Map(), 0n)));
    const crecA = (al_at(a, 19n) | (
      ((al_at(a, 20n) & 8n) === 0n)
        ? 0n
        : xavA64TcCrecMask(mapKeys(al_at(a, 14n)), al_at(a, 14n), 0n)
    ));
    const crecB = (al_at(b, 19n) | (
      ((al_at(b, 20n) & 8n) === 0n)
        ? 0n
        : xavA64TcCrecMask(mapKeys(al_at(b, 14n)), al_at(b, 14n), 0n)
    ));
    const ncrec = (crecA & crecB);
    const notCrec = (ncrec ^ 2147483647n);
    const diffBm = (((al_at(a, 17n) ^ al_at(b, 17n)) | ((al_at(a, 18n) ^ al_at(b, 18n)) | (crecA ^ crecB))) & notCrec);
    const unk0 = (((al_at(a, 16n) | al_at(b, 16n)) & notCrec) | diffBm);
    const [ntc, unk1b] = (
  al_eq(al_at(a, 14n), al_at(b, 14n))
    ? [al_at(a, 14n), (unk0 & notCrec)]
    : (() => {
      const [ntc0, unk1] = xavA64PtrMergeA(mapKeys(al_at(a, 14n)), al_at(a, 14n), al_at(b, 14n), ncrec, new Map(), unk0);
      return [ntc0, (xavA64PtrOnlyBLoop(mapKeys(al_at(b, 14n)), al_at(a, 14n), unk1) & notCrec)];
    })()
);
    const [nstk, unk3] = (
  al_eq(al_at(a, 15n), al_at(b, 15n))
    ? [al_at(a, 15n), unk1b]
    : (() => {
      const [nstk0, unk2] = xavA64PtrMergeA(mapKeys(al_at(a, 15n)), al_at(a, 15n), al_at(b, 15n), 0n, new Map(), unk1b);
      return [nstk0, xavA64PtrOnlyBLoop(mapKeys(al_at(b, 15n)), al_at(a, 15n), unk2)];
    })()
);
    const csSaves = (al_eq(al_at(a, 5n), al_at(b, 5n)) ? al_at(a, 5n) : (((al_len(al_at(a, 5n)) === 0n) || (al_len(al_at(b, 5n)) === 0n)) ? new Map() : xavA64MapEqInterLoop(mapKeys(al_at(a, 5n)), al_at(a, 5n), al_at(b, 5n), new Map())));
    const hpPre = xavA64HpPreMerge(al_at(a, 8n), al_at(b, 8n));
    const consts0 = (al_eq(al_at(a, 13n), al_at(b, 13n)) ? al_at(a, 13n) : (((al_len(al_at(a, 13n)) === 0n) || (al_len(al_at(b, 13n)) === 0n)) ? new Map() : xavA64MapEqInterLoop(mapKeys(al_at(a, 13n)), al_at(a, 13n), al_at(b, 13n), new Map())));
    const consts = xavA64MergeDiscConsts(
      consts0,
      al_at(a, 13n),
      al_at(b, 13n),
      al_at(a, 23n),
      al_at(b, 23n),
      al_at(a, 25n),
      al_at(b, 25n)
    );
    const hpRem = ((al_at(a, 10n) < al_at(b, 10n)) ? al_at(a, 10n) : al_at(b, 10n));
    const sameX9s = (al_bool((al_at(a, 21n) < 0n)) && al_bool((al_at(a, 21n) === al_at(b, 21n))));
    const nx9s = (al_truthy(sameX9s) ? al_at(a, 21n) : 0n);
    const nflags = xavA64FlagsMerge(al_at(a, 20n), al_at(b, 20n), sameX9s);
    const [nelig, neslots, ntcf] = xavA64EligMerge(a, b);
    return [true, xavA64MkSt(al_at(a, 0n), al_at(a, 1n), al_at(a, 2n), al_at(a, 3n), (al_at(a, 4n) | al_at(b, 4n)), csSaves, nu, num, hpPre, (al_at(a, 9n) & al_at(b, 9n)), hpRem, (al_at(a, 11n) & al_at(b, 11n)), (al_at(a, 12n) & al_at(b, 12n)), consts, ntc, nstk, unk3, (al_at(a, 17n) & al_at(b, 17n)), (al_at(a, 18n) & al_at(b, 18n)), ncrec, nflags, nx9s, nelig, neslots, ntcf, (al_at(a, 25n) | al_at(b, 25n)), xavA64HstkMerge(al_at(a, 26n), al_at(b, 26n)), (al_at(a, 27n) & al_at(b, 27n)), (al_at(a, 28n) | al_at(b, 28n)), (al_at(a, 29n) & al_at(b, 29n)), (al_at(a, 30n) & al_at(b, 30n)), xavA64HdlvMerge(a, b), xavUsUnion(al_at(a, 32n), al_at(b, 32n)), (al_at(a, 33n) | al_at(b, 33n))), ""];
  }
}

/**
 * Return true when byte span `[elo, ehi)` is completely contained within audited public writable Thread-Context
 * (`x28`) slots (Appendix B of docs/AIR.md: 200=extra-argc, 208=catch-top, 216=mv-count, 224=mv-marker,
 * 232..263=mv-roots, 328=sandbox-fuel, 512..8703=extra-args [zero control/cap fields], 8704..8735=initial
 * catch frame; FFI slots 70016/70024/70056 forbidden under --strict-unpriv). Rejects wide stores spilling out.
 */
// local
/** @param {bigint} elo @param {bigint} ehi @param {boolean} strictP @returns {boolean} */
function xavA64TcStoreSpanOkP(elo, ehi, strictP) {
  const w = al_wrap((ehi - elo));
  return (
    (
      al_bool((w === 8n)) &&
      (
        al_bool((elo === 200n)) ||
        (
          al_bool((elo === 208n)) ||
          (
            al_bool((elo === 216n)) ||
            (
              al_bool((elo === 224n)) ||
              (
                al_bool((elo === 328n)) ||
                (
                  al_bool((!al_truthy(strictP))) &&
                  (al_bool((elo === 70016n)) || (al_bool((elo === 70024n)) || al_bool((elo === 70056n))))
                )
              )
            )
          )
        )
      )
    ) ||
    (
      (al_bool((elo >= 232n)) && (al_bool((ehi <= 264n)) && al_bool(((elo & 7n) === 0n)))) ||
      (
        (al_bool((elo >= 512n)) && (al_bool((ehi <= 8704n)) && al_bool(((elo & 7n) === 0n)))) ||
        (al_bool((elo >= 8704n)) && (al_bool((ehi <= 8736n)) && al_bool(((elo & 7n) === 0n))))
      )
    )
  );
}

/** Compute `[lo, hi)` byte bounds of a memory store relative to its base register, or `(values nil -1 0 0)`. */
// local
/** @param {readonly unknown[]} ins @returns {[boolean, bigint, bigint, bigint]} */
function xavA64StoreSpan(ins) {
  const op = head(ins);
  switch (op) {
    case sym("stur-x"):
    case sym("str-x"):
    case sym("stur-d"):
    case sym("str-d"):
    {
      const o = xavI3(ins);
      return [true, xavI2(ins), o, al_wrap((o + 8n))];
    }
    case sym("stur-w"):
    case sym("str-w"):
    case sym("stur-s"):
    case sym("str-s"):
    {
      const o = xavI3(ins);
      return [true, xavI2(ins), o, al_wrap((o + 4n))];
    }
    case sym("stur-h"):
    case sym("str-h"):
    {
      const o = xavI3(ins);
      return [true, xavI2(ins), o, al_wrap((o + 2n))];
    }
    case sym("stur-b"):
    case sym("str-b"):
    {
      const o = xavI3(ins);
      return [true, xavI2(ins), o, al_wrap((o + 1n))];
    }
    case sym("stur-q"):
    case sym("str-q"):
    {
      const o = xavI3(ins);
      return [true, xavI2(ins), o, al_wrap((o + 16n))];
    }
    case sym("stp-off"):
    case sym("stp-d-off"):
    {
      const o = al_wrap((8n * xavI4(ins)));
      return [true, xavI3(ins), o, al_wrap((o + 16n))];
    }
    case sym("stp-q-off"):
    {
      const o = al_wrap((16n * xavI4(ins)));
      return [true, xavI3(ins), o, al_wrap((o + 32n))];
    }
    case sym("stp-pre"):
    {
      const o = al_wrap((8n * xavI4(ins)));
      return [true, xavI3(ins), o, al_wrap((o + 16n))];
    }
    default:
    {
      return [null, -1n, 0n, 0n];
    }
  }
}

/**
 * Return the index register `Rm` of a register-offset load or store (`ldr-r*`, `ldrs*-r*`, `str-r*`), or -1. The
 * address is `Rn + (Rm << s)`, so with `s = 0` the index is as much an address operand as the base.
 */
// local
/** @param {readonly unknown[]} ins @returns {bigint} */
function xavA64DynIndex(ins) {
  switch (head(ins)) {
    case sym("str-rx"):
    case sym("str-rw"):
    case sym("str-rh"):
    case sym("str-rb"):
    case sym("str-rd"):
    case sym("str-rs"):
    case sym("str-rq"):
    case sym("ldr-rx"):
    case sym("ldr-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rh"):
    case sym("ldrsh-rx"):
    case sym("ldr-rb"):
    case sym("ldrsb-rx"):
    case sym("ldr-rd"):
    case sym("ldr-rs"):
    case sym("ldr-rq"):
    {
      return xavI3(ins);
    }
    default:
    {
      return -1n;
    }
  }
}

/**
 * True when GPR `r` (0..30) holds a frame, stack, TC, catch or unknown-offset pointer (x28, x29, `tc-ptrs`, `stk-ptrs`,
 * `unk-m`, `ctop-m`, `ccand-m`, `crec-m`), which no indexed or atomic store may use as an address operand.
 */
// local
/** @param {bigint} r @param {readonly unknown[]} st @returns {boolean} */
function xavA64FramePtrRegP(r, st) {
  return (
    al_bool((r === 28n)) ||
    (
      al_bool((r === 29n)) ||
      (
        al_bool((r === 30n)) ||
        (
          al_bool((al_at(st, 14n)).has(r)) ||
          (
            al_bool((al_at(st, 15n)).has(r)) ||
            (
              al_bool((r < 31n)) &&
              al_bool((!(((al_at(st, 16n) | (al_at(st, 17n) | (al_at(st, 18n) | al_at(st, 19n)))) & xavBit(r)) === 0n)))
            )
          )
        )
      )
    )
  );
}

/** Return base register for an indexed or atomic store (`str-r*`, `stlr-*`, `stlxr-*`, LSE atomics), or -1. */
// local
/** @param {readonly unknown[]} ins @returns {bigint} */
function xavA64DynStoreBase(ins) {
  const op = head(ins);
  switch (op) {
    case sym("str-rx"):
    case sym("str-rw"):
    case sym("str-rh"):
    case sym("str-rb"):
    case sym("str-rd"):
    case sym("str-rs"):
    case sym("str-rq"):
    case sym("stlr-x"):
    case sym("stlr-w"):
    case sym("stlr-h"):
    case sym("stlr-b"):
    {
      return xavI2(ins);
    }
    case sym("stlxr-x"):
    case sym("stlxr-w"):
    case sym("stlxr-h"):
    case sym("stlxr-b"):
    case sym("casal-x"):
    case sym("casal-w"):
    case sym("casal-h"):
    case sym("casal-b"):
    case sym("ldaddal-x"):
    case sym("ldaddal-w"):
    case sym("ldaddal-h"):
    case sym("ldaddal-b"):
    case sym("swpal-x"):
    case sym("swpal-w"):
    case sym("swpal-h"):
    case sym("swpal-b"):
    case sym("ldsetal-x"):
    case sym("ldsetal-w"):
    case sym("ldclral-x"):
    case sym("ldclral-w"):
    {
      return xavI3(ins);
    }
    default:
    {
      return -1n;
    }
  }
}

/** Return the bitmask of the GPR keys (0..30) of register map `m` (an unordered map-fold over its keys). */
// local
/** @param {XaiIntIntMap} m @returns {bigint} */
function xavA64MapBitmask(m) {
  if ((al_len(m) === 0n)) {
    return 0n;
  } else {
    return al_map_fold(((acc, r, _v) => {
      if (((r >= 0n) && (r < 31n))) {
        return (acc | xavBit(r));
      } else {
        return acc;
      }
    }), 0n, m);
  }
}

/** Return the bitmask of all GPRs (0..30) holding tracked or unknown TC/frame/stack/catch pointer provenance. */
// local
/** @param {readonly unknown[]} st @returns {bigint} */
function xavA64AllPtrMask(st) {
  return (1879048192n | (al_at(st, 16n) | (al_at(st, 17n) | (al_at(st, 18n) | (al_at(st, 19n) | (((al_len(al_at(st, 14n)) <= 1n) ? 0n : xavA64MapBitmask(al_at(st, 14n))) | xavA64MapBitmask(al_at(st, 15n))))))));
}

/** Resolve a stack base register (`31`=SP, `29`=FP when framed, or `stk-ptrs`) to its entry-SP-relative offset. */
// local
/** @param {bigint} base @param {readonly unknown[]} st @returns {[boolean, bigint]} */
function xavA64StkBaseOff(base, st) {
  if ((base === 31n)) {
    return [true, al_at(st, 0n)];
  } else if (((base === 29n) && al_truthy(al_at(st, 1n)))) {
    return [true, al_at(st, 3n)];
  } else if ((al_at(st, 15n)).has(base)) {
    return [true, ((al_at(st, 15n)).get(base) ?? null)];
  } else {
    return [null, 0n];
  }
}

/**
 * True when `[base + disp]` is the thread-context word at byte offset `off` in state `st` (through x28 or an exact
 * `tc-ptrs` copy of it).
 */
// local
/** @param {readonly unknown[]} st @param {bigint} off @returns {boolean} */
function xavA64TcOffP(st, base, disp, off) {
  return (
    al_truthy(fixnump(base))
      ? (
        al_truthy(fixnump(disp))
          ? (
            (al_bool((base === 28n)) && al_bool((disp === off))) ||
            (
              al_bool((al_at(st, 14n)).has(base)) &&
              al_bool((al_wrap((((al_at(st, 14n)).get(base) ?? null) + disp)) === off))
            )
          )
          : null
      )
      : null
  );
}

/**
 * True when TC store `ins` at offset `elo` may write the sandbox fuel word: only a whole `str-x` / `stur-x` of a GPR
 * holding the current fuel minus a positive immediate (fuel-m bits 30..59), the compiler's fuel tick, so guest code
 * can never reset or raise its own budget (W6-A R3).
 */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} elo @returns {boolean} */
function xavA64FuelStoreOkP(ins, st, elo) {
  const rt = xavI1(ins);
  return (
    (al_eq(head(ins), sym("str-x")) || al_eq(head(ins), sym("stur-x")))
      ? (
        (elo === 328n)
          ? (
            al_truthy(fixnump(rt))
              ? (al_bool((rt < 30n)) && al_bool((!(((al_at(st, 29n) >> 30n) & xavBit(rt)) === 0n))))
              : null
          )
          : null
      )
      : null
  );
}

/**
 * True when local label `lbl` of `imap` starts a block whose first instruction calls or branches to
 * rt_sandbox_fuel_err (a cold fuel-exhaustion stub).
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} i @param {bigint} n @returns {boolean} */
function xavA64FuelStubP(imap, lbl, i, n) {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const ins = al_at(imap, i);
    return (al_eq(head(ins), sym("lbl")) && al_equal(xavLblKey(xavI1(ins)), xavLblKey(lbl)));
  })())) {
    const j = xavA64SkipLblIdx(imap, al_wrap((i + 1n)), n);
    return (
      (j < n)
        ? (() => {
          const nx = al_at(imap, j);
          return (
            (al_eq(head(nx), sym("bl")) || al_eq(head(nx), sym("b"))) &&
            al_equal(xavI1(nx), "rt_sandbox_fuel_err")
          );
        })()
        : null
    );
  } else {
    return xavA64FuelStubP(imap, lbl, al_wrap((i + 1n)), n);
  }
}

/** First index at or after `i` (below `n`) of `imap` that is no `lbl` pseudo-instruction. */
// local
/** @param {readonly unknown[]} imap @param {bigint} i @param {bigint} n @returns {bigint} */
function xavA64SkipLblIdx(imap, i, n) {
  if (((i < n) && al_eq(head(al_at(imap, i)), sym("lbl")))) {
    return xavA64SkipLblIdx(imap, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/**
 * Fuel tick shape check of instruction `i` of block `[s, ..)` in state `st` (before it): "" unless it stores to the
 * fuel word [x28 + 328] without the instruction before it being the `subs-i` that produced the stored register (its
 * flags reach the check) and the one after it `b.lt` to rt_sandbox_fuel_err or a cold stub calling it, the compiler
 * fuel tick; without that trap a guest could keep storing smaller budgets past zero until the signed fuel wraps.
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} s @param {bigint} i @param {readonly unknown[]} st @param {string} fnName @returns {string} */
function xavA64FuelTickErr(imap, s, i, st, fnName) {
  const ins = al_at(imap, i);
  if ((!((al_eq(head(ins), sym("str-x")) || al_eq(head(ins), sym("stur-x"))) &&
    al_truthy(xavA64TcOffP(st, xavI2(ins), xavI3(ins), 328n))))) {
    return "";
  } else {
    const n = al_len(imap);
    const rt = xavI1(ins);
    const pv = ((i > s) ? al_at(imap, al_wrap((i - 1n))) : [sym("none")]);
    const nx = ((al_wrap((i + 1n)) < n) ? al_at(imap, al_wrap((i + 1n))) : [sym("none")]);
    const tgt = (al_eq(head(nx), sym("bcond")) ? xavI2(nx) : null);
    if ((!(al_eq(head(pv), sym("subs-i")) && al_equal(xavI1(pv), rt)))) {
      return (fnName + "@" + al_str(i) + ": sandbox fuel [x28 + 328] store not directly after the subs-i of its fuel tick");
    } else if ((!(al_eq(head(nx), sym("bcond")) &&
      (al_equal(xavI1(nx), "lt") || al_equal(xavI1(nx), "l")) &&
      (al_equal(tgt, "rt_sandbox_fuel_err") || al_truthy(xavA64FuelStubP(imap, tgt, 0n, n)))))) {
      return (fnName + "@" + al_str(i) + ": sandbox fuel [x28 + 328] store not directly followed by the b.lt" + " rt_sandbox_fuel_err trap of its fuel tick");
    } else {
      return "";
    }
  }
}

/**
 * Sandbox fuel copies (slot 29) after `ins` from state `st` (`wmask` its GPR write mask): bits 0..29 mark x0..x29
 * equal to the current fuel [x28 + 328] (a qword load of it, or a copy), bits 30..59 mark them holding it minus a
 * positive immediate (one flag-setting `subs-i` of a current-fuel copy, the compiler tick, or a copy); the fuel store
 * leaves its source the only copy equal to the new fuel, and a call (whose callee ticks the fuel) or any other write
 * drops the marks.
 */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} wmask @returns {bigint} */
function xavA64StepFuel(ins, st, wmask) {
  const op = head(ins);
  const fm = al_at(st, 29n);
  const keep = ((wmask ^ -1n) & 1073741823n);
  const f0 = ((fm & keep) | al_wrap((((fm >> 30n) & keep) << 30n)));
  switch (op) {
    case sym("bl"):
    case sym("blr"):
    {
      return 0n;
    }
    case sym("ldr-x"):
    case sym("ldur-x"):
    {
      const rd = xavI1(ins);
      if ((al_truthy(fixnump(rd)) &&
        (rd < 30n) &&
        al_truthy(xavA64TcOffP(st, xavI2(ins), xavI3(ins), 328n)))) {
        return (f0 | xavBit(rd));
      } else {
        return f0;
      }
    }
    case sym("subs-i"):
    {
      const rd = xavI1(ins);
      const rn = xavI2(ins);
      const k = xavI3(ins);
      if (((rd < 30n) &&
        (rn < 30n) &&
        al_truthy(fixnump(k)) &&
        (k >= 1n) &&
        (!((fm & xavBit(rn)) === 0n)))) {
        return (f0 | al_wrap((xavBit(rd) << 30n)));
      } else {
        return f0;
      }
    }
    case sym("mov-rr"):
    {
      const rd = xavI1(ins);
      const rn = xavI2(ins);
      if (((rd < 30n) && (rn < 30n))) {
        return (f0 | ((((fm & xavBit(rn)) === 0n) ? 0n : xavBit(rd)) | ((((fm >> 30n) & xavBit(rn)) === 0n) ? 0n : al_wrap((xavBit(rd) << 30n)))));
      } else {
        return f0;
      }
    }
    case sym("str-x"):
    case sym("stur-x"):
    {
      const rt = xavI1(ins);
      if ((al_truthy(fixnump(rt)) &&
        (rt < 30n) &&
        al_truthy(xavA64TcOffP(st, xavI2(ins), xavI3(ins), 328n)))) {
        return xavBit(rt);
      } else {
        return f0;
      }
    }
    default:
    {
      return f0;
    }
  }
}

/** Invalidate any callee-saved slot entry in `cs-saves` whose 8-byte slot overlaps `[lo, hi)` (except `keep1`/`keep2`). */
// local
/** @param {XaiIntList} ks @param {XaiIntIntMap} cs @param {bigint} lo @param {bigint} hi @param {bigint} keep1 @param {bigint} keep2 @returns {XaiIntIntMap} */
function xavA64InvalCsSlots(ks, cs, lo, hi, keep1, keep2) {
  if ((ks === null)) {
    return cs;
  } else {
    const r = head(ks);
    const off = (cs.get(r) ?? null);
    if (((!(r === keep1)) && (!(r === keep2)) && (off < hi) && (al_wrap((off + 8n)) > lo))) {
      return xavA64InvalCsSlots(tail(ks), mapDel(cs, r), lo, hi, keep1, keep2);
    } else {
      return xavA64InvalCsSlots(tail(ks), cs, lo, hi, keep1, keep2);
    }
  }
}

/**
 * Update callee-saved `(cs-dirty, cs-saves)` across one instruction in unified entry-SP-relative coordinates
 * (covering `x29`, `sp`, and derived `stk-ptrs` saves, reloads, and clobbering stores).
 */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} wmask @returns {[bigint, XaiIntIntMap]} */
function xavA64StepCs(ins, st, wmask) {
  const op = head(ins);
  const dirty = al_at(st, 4n);
  const saves = al_at(st, 5n);
  if ((al_eq(op, sym("stur-x")) || al_eq(op, sym("str-x")))) {
    const [isStk, boff] = xavA64StkBaseOff(xavI2(ins), st);
    if ((!al_truthy(isStk))) {
      return [dirty, saves];
    } else {
      const rt = xavI1(ins);
      const off = al_wrap((boff + xavI3(ins)));
      const isSave = (
        al_bool((rt >= 19n)) &&
        (al_bool((rt <= 25n)) && al_bool(((dirty & xavBit(al_wrap((rt - 19n)))) === 0n)))
      );
      const s1 = xavA64InvalCsSlots(mapKeys(saves), saves, off, al_wrap((off + 8n)), (al_truthy(isSave) ? rt : -1n), -1n);
      return [dirty, (al_truthy(isSave) ? mapPut(s1, rt, off) : s1)];
    }
  } else if (al_eq(op, sym("stp-off"))) {
    const [isStk, boff] = xavA64StkBaseOff(xavI3(ins), st);
    if ((!al_truthy(isStk))) {
      return [dirty, saves];
    } else {
      const r1 = xavI1(ins);
      const r2 = xavI2(ins);
      const off = al_wrap((boff + al_wrap((8n * xavI4(ins)))));
      const s1Ok = (
        al_bool((r1 >= 19n)) &&
        (al_bool((r1 <= 25n)) && al_bool(((dirty & xavBit(al_wrap((r1 - 19n)))) === 0n)))
      );
      const s2Ok = (
        al_bool((r2 >= 19n)) &&
        (al_bool((r2 <= 25n)) && al_bool(((dirty & xavBit(al_wrap((r2 - 19n)))) === 0n)))
      );
      const s0 = xavA64InvalCsSlots(mapKeys(saves), saves, off, al_wrap((off + 16n)), (al_truthy(s1Ok) ? r1 : -1n), (al_truthy(s2Ok) ? r2 : -1n));
      const s1 = (al_truthy(s1Ok) ? mapPut(s0, r1, off) : s0);
      const s2 = (al_truthy(s2Ok) ? mapPut(s1, r2, al_wrap((off + 8n))) : s1);
      return [dirty, s2];
    }
  } else if ((al_eq(op, sym("ldur-x")) || al_eq(op, sym("ldr-x")))) {
    const rt = xavI1(ins);
    const [isStk, boff] = xavA64StkBaseOff(xavI2(ins), st);
    if ((al_truthy(isStk) && (rt >= 19n) && (rt <= 25n))) {
      const b = xavBit(al_wrap((rt - 19n)));
      const off = al_wrap((boff + xavI3(ins)));
      if ((saves.has(rt) && ((saves.get(rt) ?? null) === off))) {
        return [(dirty & (b ^ 32767n)), saves];
      } else {
        return [(dirty | b), saves];
      }
    } else {
      return [(dirty | ((wmask >> 19n) & 127n)), saves];
    }
  } else if (al_eq(op, sym("ldp-off"))) {
    const [isStk, boff] = xavA64StkBaseOff(xavI3(ins), st);
    if ((!al_truthy(isStk))) {
      return [(dirty | ((wmask >> 19n) & 127n)), saves];
    } else {
      const r1 = xavI1(ins);
      const r2 = xavI2(ins);
      const off = al_wrap((boff + al_wrap((8n * xavI4(ins)))));
      const d1 = (
        ((r1 >= 19n) && (r1 <= 25n))
          ? (() => {
            const b = xavBit(al_wrap((r1 - 19n)));
            if ((saves.has(r1) && ((saves.get(r1) ?? null) === off))) {
              return (dirty & (b ^ 32767n));
            } else {
              return (dirty | b);
            }
          })()
          : dirty
      );
      const d2 = (
        ((r2 >= 19n) && (r2 <= 25n))
          ? (() => {
            const b = xavBit(al_wrap((r2 - 19n)));
            if ((saves.has(r2) && ((saves.get(r2) ?? null) === al_wrap((off + 8n))))) {
              return (d1 & (b ^ 32767n));
            } else {
              return (d1 | b);
            }
          })()
          : d1
      );
      return [d2, saves];
    }
  } else if ((al_eq(op, sym("movz")) ||
    al_eq(op, sym("mov-rr")) ||
    al_eq(op, sym("add-i")) ||
    al_eq(op, sym("sub-i")) ||
    al_eq(op, sym("cmp-i")) ||
    al_eq(op, sym("cmp-r")) ||
    al_eq(op, sym("lbl")) ||
    al_eq(op, sym("bl")) ||
    al_eq(op, sym("blr")) ||
    al_eq(op, sym("tst-bm")) ||
    al_eq(op, sym("and-bm")) ||
    al_eq(op, sym("cset")) ||
    al_eq(op, sym("movk")) ||
    al_eq(op, sym("ubfm")) ||
    al_eq(op, sym("sbfm")))) {
    return [(dirty | ((wmask >> 19n) & 127n)), saves];
  } else {
    const [isSt, base, lo, hi] = xavA64StoreSpan(ins);
    const [isStk, boff] = (al_truthy(isSt) ? xavA64StkBaseOff(base, st) : [null, 0n]);
    const s1 = (
      al_truthy(isStk)
        ? xavA64InvalCsSlots(mapKeys(saves), saves, al_wrap((boff + lo)), al_wrap((boff + hi)), -1n, -1n)
        : saves
    );
    const csW = ((wmask >> 19n) & 127n);
    return [(dirty | csW), s1];
  }
}

/**
 * Return the `cs-dirty` bit (7..14) of callee-saved FP/SIMD register `r` in 8..15 (AAPCS64 preserves the low 64 bits
 * d8..d15 of v8..v15), or 0 for any other register.
 */
// local
/** @returns {bigint} */
function xavA64FpCsBit(r) {
  if ((al_truthy(fixnump(r)) && (r >= 8n) && (r <= 15n))) {
    return xavBit(al_wrap((r - 1n)));
  } else {
    return 0n;
  }
}

/** Return the bit of FP/SIMD register `r` (0..31), or 0. */
// local
/** @returns {bigint} */
function xavA64Vbit(r) {
  if ((al_truthy(fixnump(r)) && (r >= 0n) && (r <= 31n))) {
    return xavBit(r);
  } else {
    return 0n;
  }
}

/**
 * Return the bitmask of FP/SIMD destination registers v0..v31 written by `ins` (scalar FP ops, FP loads, NEON lane and
 * vector ops, `fmov-dx`/`scvtf-dx`/`v-dup-gpr` from a GPR); `bl`/`blr` count none here.
 */
/** @param {readonly unknown[]} ins @returns {bigint} */
function xavA64FpDestMask(ins) {
  switch (head(ins)) {
    case sym("add-i"):
    case sym("mov-rr"):
    case sym("stp-off"):
    case sym("movz"):
    case sym("stur-x"):
    case sym("adr-lbl-add"):
    case sym("str-x"):
    case sym("lbl"):
    case sym("sub-i"):
    case sym("ldur-x"):
    case sym("bl"):
    case sym("bcond"):
    case sym("ldp-off"):
    case sym("cmp-i"):
    case sym("b"):
    case sym("ldr-x"):
    case sym("cmp-r"):
    case sym("and-bm"):
    {
      return 0n;
    }
    case sym("fsqrt-d"):
    case sym("frintm-d"):
    case sym("frintp-d"):
    case sym("frintz-d"):
    case sym("fmov-dd"):
    case sym("fmov-dx"):
    case sym("scvtf-dx"):
    case sym("fsqrt-s"):
    case sym("fmov-ss"):
    case sym("fmov-sx"):
    case sym("fcvt-ds"):
    case sym("fcvt-sd"):
    case sym("fcvt-sh"):
    case sym("fcvt-hs"):
    case sym("cnt-8b"):
    case sym("addv-8b"):
    case sym("fadd-d"):
    case sym("fsub-d"):
    case sym("fmul-d"):
    case sym("fdiv-d"):
    case sym("fadd-s"):
    case sym("fsub-s"):
    case sym("fmul-s"):
    case sym("fdiv-s"):
    case sym("v-sha1c"):
    case sym("v-sha1p"):
    case sym("v-sha1m"):
    case sym("v-sha1su0"):
    case sym("v-sha256h"):
    case sym("v-sha256h2"):
    case sym("v-sha256su1"):
    case sym("fmadd-d"):
    case sym("fmadd-s"):
    case sym("fmsub-d"):
    case sym("fmsub-s"):
    case sym("fcsel-d"):
    case sym("ldr-d"):
    case sym("ldr-s"):
    case sym("ldr-q"):
    case sym("ldur-d"):
    case sym("ldur-s"):
    case sym("ldur-q"):
    case sym("ldr-rd"):
    case sym("ldr-rs"):
    case sym("ldr-rq"):
    case sym("v-mov"):
    case sym("v-fcvtl"):
    case sym("v-fcvtl2"):
    case sym("v-sxtl"):
    case sym("v-addp-d"):
    case sym("v-faddp-d"):
    case sym("v-rev32"):
    case sym("v-sha1h"):
    case sym("v-sha1su1"):
    case sym("v-sha256su0"):
    case sym("v-dup-s"):
    case sym("v-dup-d"):
    case sym("v-movi0"):
    case sym("fmov-di"):
    case sym("v-fcvtl-h"):
    case sym("v-fcvtl2-h"):
    case sym("v-fcvtn-h"):
    case sym("v-fcvtn2-h"):
    case sym("v-smull-h8"):
    case sym("v-smull2-h8"):
    case sym("v-smull-s4"):
    case sym("v-smull2-s4"):
    case sym("v-addp-s4"):
    case sym("v-sdot-s4"):
    case sym("v-zip1-d"):
    case sym("v-saddlp-s4"):
    {
      return xavA64Vbit(xavI1(ins));
    }
    case sym("ldp-d-off"):
    case sym("ldp-q-off"):
    {
      return (xavA64Vbit(xavI1(ins)) | xavA64Vbit(xavI2(ins)));
    }
    case sym("v-add"):
    case sym("v-sub"):
    case sym("v-mul"):
    case sym("v-mla"):
    case sym("v-smin"):
    case sym("v-smax"):
    case sym("v-cmeq"):
    case sym("v-cmgt"):
    case sym("v-fadd"):
    case sym("v-fsub"):
    case sym("v-fmul"):
    case sym("v-fmla"):
    case sym("v-fmls"):
    case sym("v-fcmeq"):
    case sym("v-fcmgt"):
    case sym("v-orr"):
    case sym("v-and"):
    case sym("v-bsl"):
    case sym("v-addv"):
    case sym("v-sminv"):
    case sym("v-smaxv"):
    case sym("v-dup-gpr"):
    case sym("v-ushr"):
    case sym("v-usra"):
    case sym("v-dup-elt"):
    case sym("v-fdiv"):
    case sym("v-fsqrt"):
    {
      return xavA64Vbit(xavI2(ins));
    }
    case sym("v-eor"):
    {
      return xavA64Vbit(((xavListLen(ins) === 4n) ? xavI1(ins) : xavI2(ins)));
    }
    default:
    {
      return 0n;
    }
  }
}

/** Return the d8..d15 `cs-dirty` bits (7..14) for the FP/SIMD destinations of `ins` (xav-a64-fp-dest-mask). */
// local
/** @param {readonly unknown[]} ins @returns {bigint} */
function xavA64FpCsWmask(ins) {
  return ((xavA64FpDestMask(ins) >> 1n) & 32640n);
}

/**
 * Return the bitmask of FP/SIMD source registers of an FP/SIMD compute op or FP-to-GPR move `ins` (accumulating,
 * SHA and high-half-inserting `v-fcvtn2-h` ops also read their destination); 0 for loads/stores, GPR-to-FP moves, immediates.
 */
// local
/** @param {readonly unknown[]} ins @returns {bigint} */
function xavA64FpSrcMask(ins) {
  switch (head(ins)) {
    case sym("fsqrt-d"):
    case sym("frintm-d"):
    case sym("frintp-d"):
    case sym("frintz-d"):
    case sym("fmov-dd"):
    case sym("fsqrt-s"):
    case sym("fmov-ss"):
    case sym("fcvt-ds"):
    case sym("fcvt-sd"):
    case sym("fcvt-sh"):
    case sym("fcvt-hs"):
    case sym("cnt-8b"):
    case sym("addv-8b"):
    case sym("v-mov"):
    case sym("v-fcvtl"):
    case sym("v-fcvtl2"):
    case sym("v-fcvtl-h"):
    case sym("v-fcvtl2-h"):
    case sym("v-fcvtn-h"):
    case sym("v-sxtl"):
    case sym("v-addp-d"):
    case sym("v-faddp-d"):
    case sym("v-rev32"):
    case sym("v-sha1h"):
    case sym("v-dup-s"):
    case sym("v-dup-d"):
    case sym("fmov-xd"):
    case sym("fmov-xs"):
    case sym("fcvtzs-xd"):
    case sym("v-umov-b"):
    case sym("v-umov-h"):
    case sym("v-umov-s"):
    case sym("v-umov-d"):
    case sym("v-smov-b"):
    case sym("v-smov-h"):
    case sym("v-smov-s"):
    case sym("v-saddlp-s4"):
    {
      return xavA64Vbit(xavI2(ins));
    }
    case sym("fadd-d"):
    case sym("fsub-d"):
    case sym("fmul-d"):
    case sym("fdiv-d"):
    case sym("fadd-s"):
    case sym("fsub-s"):
    case sym("fmul-s"):
    case sym("fdiv-s"):
    case sym("fcsel-d"):
    case sym("v-smull-h8"):
    case sym("v-smull2-h8"):
    case sym("v-smull-s4"):
    case sym("v-smull2-s4"):
    case sym("v-addp-s4"):
    case sym("v-zip1-d"):
    {
      return (xavA64Vbit(xavI2(ins)) | xavA64Vbit(xavI3(ins)));
    }
    case sym("v-sha1c"):
    case sym("v-sha1p"):
    case sym("v-sha1m"):
    case sym("v-sha1su0"):
    case sym("v-sha256h"):
    case sym("v-sha256h2"):
    case sym("v-sha256su1"):
    case sym("v-sdot-s4"):
    {
      return (xavA64Vbit(xavI1(ins)) | (xavA64Vbit(xavI2(ins)) | xavA64Vbit(xavI3(ins))));
    }
    case sym("v-sha1su1"):
    case sym("v-sha256su0"):
    case sym("v-fcvtn2-h"):
    {
      return (xavA64Vbit(xavI1(ins)) | xavA64Vbit(xavI2(ins)));
    }
    case sym("fmadd-d"):
    case sym("fmadd-s"):
    case sym("fmsub-d"):
    case sym("fmsub-s"):
    {
      return (xavA64Vbit(xavI2(ins)) | (xavA64Vbit(xavI3(ins)) | xavA64Vbit(xavI4(ins))));
    }
    case sym("v-add"):
    case sym("v-sub"):
    case sym("v-mul"):
    case sym("v-smin"):
    case sym("v-smax"):
    case sym("v-cmeq"):
    case sym("v-cmgt"):
    case sym("v-fadd"):
    case sym("v-fsub"):
    case sym("v-fmul"):
    case sym("v-fdiv"):
    case sym("v-fcmeq"):
    case sym("v-fcmgt"):
    case sym("v-orr"):
    case sym("v-and"):
    {
      return (xavA64Vbit(xavI3(ins)) | xavA64Vbit(xavI4(ins)));
    }
    case sym("v-eor"):
    {
      if ((xavListLen(ins) === 4n)) {
        return (xavA64Vbit(xavI2(ins)) | xavA64Vbit(xavI3(ins)));
      } else {
        return (xavA64Vbit(xavI3(ins)) | xavA64Vbit(xavI4(ins)));
      }
    }
    case sym("v-mla"):
    case sym("v-fmla"):
    case sym("v-fmls"):
    case sym("v-bsl"):
    {
      return (xavA64Vbit(xavI2(ins)) | (xavA64Vbit(xavI3(ins)) | xavA64Vbit(xavI4(ins))));
    }
    case sym("v-addv"):
    case sym("v-sminv"):
    case sym("v-smaxv"):
    case sym("v-ushr"):
    case sym("v-dup-elt"):
    case sym("v-fsqrt"):
    {
      return xavA64Vbit(xavI3(ins));
    }
    case sym("v-usra"):
    {
      return (xavA64Vbit(xavI2(ins)) | xavA64Vbit(xavI3(ins)));
    }
    default:
    {
      return 0n;
    }
  }
}

/**
 * Advance `fsa-m` (FP/SIMD registers holding bits of a static label address): a GPR-to-FP move or conversion of a
 * `sa-m` register, an FP load of a tainted own stack/TC word, and any FP compute op with a tainted source taint their
 * destination; other writes clean it, and calls keep v8..v15 plus any callee-returned `fsa`.
 */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} csa @returns {bigint} */
function xavA64StepFsa(ins, st, csa) {
  const op = head(ins);
  const f = al_at(st, 28n);
  switch (op) {
    case sym("movz"):
    case sym("mov-rr"):
    case sym("add-i"):
    case sym("sub-i"):
    case sym("cmp-i"):
    case sym("cmp-r"):
    case sym("ldur-x"):
    case sym("ldr-x"):
    case sym("ldp-off"):
    case sym("stur-x"):
    case sym("str-x"):
    case sym("stp-off"):
    case sym("lbl"):
    case sym("tst-bm"):
    case sym("and-bm"):
    case sym("cset"):
    case sym("movk"):
    case sym("ubfm"):
    case sym("sbfm"):
    {
      return f;
    }
    case sym("bl"):
    case sym("blr"):
    {
      return ((f & 65280n) | ((csa >> 8n) & 4294902015n));
    }
    default:
    {
      const dm = xavA64FpDestMask(ins);
      if ((dm === 0n)) {
        return f;
      } else {
        const f0 = (f & (dm ^ 4294967295n));
        const saRaw = al_at(st, 25n);
        const saAll = ((saRaw & 1073741823n) | (saRaw >> 30n));
        const taint = (() => {
          switch (op) {
            case sym("fmov-dx"):
            case sym("fmov-sx"):
            case sym("scvtf-dx"):
            {
              return al_bool((!((saAll & xavA64RegBit(xavI2(ins), null)) === 0n)));
            }
            case sym("v-dup-gpr"):
            {
              return al_bool((!((saAll & xavA64RegBit(xavI3(ins), null)) === 0n)));
            }
            case sym("ldr-d"):
            case sym("ldur-d"):
            case sym("ldr-s"):
            case sym("ldur-s"):
            case sym("ldr-q"):
            case sym("ldur-q"):
            case sym("ldr-rd"):
            case sym("ldr-rs"):
            case sym("ldr-rq"):
            case sym("ldp-d-off"):
            case sym("ldp-q-off"):
            {
              const b = nth(((al_eq(op, sym("ldp-d-off")) || al_eq(op, sym("ldp-q-off"))) ? 3n : 2n), ins);
              const roF64 = xavA64RoLoadOkP(ins, al_map_get_or(al_at(st, 13n), b, 0n), al_at(st, 6n), al_at(st, 7n));
              const bT = (al_truthy(roF64) ? 0n : xavA64RegBit(b, null));
              const iT = ((xavA64DynIndex(ins) >= 0n) ? xavA64RegBit(xavI3(ins), null) : 0n);
              return al_or(
                (
                  (!al_truthy(roF64))
                    ? al_or(
                      xavA64LoadReadsSaP(ins, st),
                      () => ((al_len(al_at(st, 23n)) > 0n) ? xavA64LoadReadsHiP(ins, st) : null)
                    )
                    : null
                ),
                () => al_bool((!((saAll & (bT | iT)) === 0n)))
              );
            }
            default:
            {
              return al_bool((!((f & xavA64FpSrcMask(ins)) === 0n)));
            }
          }
        })();
        if (al_truthy(taint)) {
          return (f0 | dm);
        } else {
          return f0;
        }
      }
    }
  }
}

/** True when FP register `r` is a clean (unclobbered) callee-saved d8..d15 register, so storing it records a save. */
// local
/** @param {bigint} dirty @returns {boolean} */
function xavA64FpCsCleanP(r, dirty) {
  const b = xavA64FpCsBit(r);
  return (al_bool((b > 0n)) && al_bool(((dirty & b) === 0n)));
}

/**
 * Reload transfer for callee-saved FP register `r` from entry-SP-relative slot `off`: restoring from the exact slot its
 * clean value was saved to clears its dirty bit, any other write of d8..d15 sets it.
 */
// local
/** @param {boolean} stk @param {bigint} off @param {bigint} dirty @param {XaiIntIntMap} saves @returns {bigint} */
function xavA64FpCsReload(r, stk, off, dirty, saves) {
  const b = xavA64FpCsBit(r);
  if ((b === 0n)) {
    return dirty;
  } else if ((al_truthy(stk) &&
    saves.has(al_wrap((100n + r))) &&
    ((saves.get(al_wrap((100n + r))) ?? null) === off))) {
    return (dirty & (b ^ 32767n));
  } else {
    return (dirty | b);
  }
}

/**
 * Update the d8..d15 part of `(cs-dirty, cs-saves)` (keys 108..115) after the GPR step `xav-a64-step-cs` (which already
 * invalidated every save slot a store overlaps): stack saves by `str-d`/`stur-d`/`str-q`/`stur-q`/`stp-d-off`/
 * `stp-q-off` of a clean register, exact-slot reloads by `ldr-d`/`ldur-d`/`ldr-q`/`ldur-q`/`ldp-d-off`/`ldp-q-off`.
 */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} dirty @param {XaiIntIntMap} saves @returns {[bigint, XaiIntIntMap]} */
function xavA64StepCsFp(ins, st, dirty, saves) {
  const op = head(ins);
  switch (op) {
    case sym("movz"):
    case sym("mov-rr"):
    case sym("add-i"):
    case sym("sub-i"):
    case sym("cmp-i"):
    case sym("cmp-r"):
    case sym("ldur-x"):
    case sym("ldr-x"):
    case sym("ldp-off"):
    case sym("stur-x"):
    case sym("str-x"):
    case sym("stp-off"):
    case sym("lbl"):
    case sym("bl"):
    case sym("blr"):
    case sym("tst-bm"):
    case sym("and-bm"):
    case sym("cset"):
    case sym("movk"):
    case sym("ubfm"):
    case sym("sbfm"):
    {
      return [dirty, saves];
    }
    case sym("str-d"):
    case sym("stur-d"):
    case sym("str-q"):
    case sym("stur-q"):
    {
      const [isStk, boff] = xavA64StkBaseOff(xavI2(ins), st);
      if ((al_truthy(isStk) && al_truthy(xavA64FpCsCleanP(xavI1(ins), dirty)))) {
        return [dirty, mapPut(saves, al_wrap((100n + xavI1(ins))), al_wrap((boff + xavI3(ins))))];
      } else {
        return [dirty, saves];
      }
    }
    case sym("stp-d-off"):
    case sym("stp-q-off"):
    {
      const [isStk, boff] = xavA64StkBaseOff(xavI3(ins), st);
      if ((!al_truthy(isStk))) {
        return [dirty, saves];
      } else {
        const sc = (al_eq(op, sym("stp-d-off")) ? 8n : 16n);
        const off = al_wrap((boff + al_wrap((sc * xavI4(ins)))));
        const r1 = xavI1(ins);
        const r2 = xavI2(ins);
        const s1 = (al_truthy(xavA64FpCsCleanP(r1, dirty)) ? mapPut(saves, al_wrap((100n + r1)), off) : saves);
        return [dirty, (
          al_truthy(xavA64FpCsCleanP(r2, dirty))
            ? mapPut(s1, al_wrap((100n + r2)), al_wrap((off + sc)))
            : s1
        )];
      }
    }
    case sym("ldr-d"):
    case sym("ldur-d"):
    case sym("ldr-q"):
    case sym("ldur-q"):
    {
      const [isStk, boff] = xavA64StkBaseOff(xavI2(ins), st);
      return [xavA64FpCsReload(xavI1(ins), isStk, al_wrap((boff + xavI3(ins))), dirty, saves), saves];
    }
    case sym("ldp-d-off"):
    case sym("ldp-q-off"):
    {
      const [isStk, boff] = xavA64StkBaseOff(xavI3(ins), st);
      const sc = (al_eq(op, sym("ldp-d-off")) ? 8n : 16n);
      const off = al_wrap((boff + al_wrap((sc * xavI4(ins)))));
      const d1 = xavA64FpCsReload(xavI1(ins), isStk, off, dirty, saves);
      return [xavA64FpCsReload(xavI2(ins), isStk, al_wrap((off + sc)), d1, saves), saves];
    }
    default:
    {
      return [(dirty | xavA64FpCsWmask(ins)), saves];
    }
  }
}

/** Advance per-GPR unsigned upper bounds `(ubnds, um)` across one AArch64 instruction. */
// local
/** @param {readonly unknown[]} ins @param {XaiIntIntMap} ubnds @param {bigint} um @param {bigint} wmask @returns {[XaiIntIntMap, bigint]} */
function xavA64StepUbnds(ins, ubnds, um, wmask) {
  const op = head(ins);
  switch (op) {
    case sym("movz"):
    {
      const rd = xavI1(ins);
      const imm = xavI2(ins);
      const hw = xavI3(ins);
      if (((rd < 31n) && (hw === 0n))) {
        return [mapPut(ubnds, rd, al_wrap((imm + 1n))), (um | xavBit(rd))];
      } else {
        return xavA64UbndKill(ubnds, um, wmask);
      }
    }
    case sym("mov-rr"):
    {
      const rd = xavI1(ins);
      const rn = xavI2(ins);
      if (((rd < 31n) && (rn < 31n) && (!((um & xavBit(rn)) === 0n)))) {
        return [mapPut(ubnds, rd, (ubnds.get(rn) ?? null)), (um | xavBit(rd))];
      } else {
        return xavA64UbndKill(ubnds, um, wmask);
      }
    }
    case sym("and-bm"):
    case sym("ubfm"):
    {
      const rd = xavI1(ins);
      const rn = xavI2(ins);
      const sub = (((rn < 31n) && (!((um & xavBit(rn)) === 0n))) ? (ubnds.get(rn) ?? null) : 0n);
      const ub = ((rd < 31n) ? xavA64UbndAluVal(op, ins, sub) : 0n);
      if ((ub > 0n)) {
        return [mapPut(ubnds, rd, ub), (um | xavBit(rd))];
      } else {
        return xavA64UbndKill(ubnds, um, wmask);
      }
    }
    case sym("sbfm"):
    case sym("add-i"):
    {
      const rd = xavI1(ins);
      const rn = xavI2(ins);
      if (((rd < 31n) && (rn < 31n) && (!((um & xavBit(rn)) === 0n)))) {
        const ub = xavA64UbndAluVal(op, ins, (ubnds.get(rn) ?? null));
        if ((ub > 0n)) {
          return [mapPut(ubnds, rd, ub), (um | xavBit(rd))];
        } else {
          return xavA64UbndKill(ubnds, um, wmask);
        }
      } else {
        return xavA64UbndKill(ubnds, um, wmask);
      }
    }
    case sym("ldr-b"):
    case sym("ldur-b"):
    case sym("ldr-rb"):
    {
      const rd = xavI1(ins);
      if ((rd < 31n)) {
        return [mapPut(ubnds, rd, 256n), (um | xavBit(rd))];
      } else {
        return [ubnds, um];
      }
    }
    case sym("ldr-h"):
    case sym("ldur-h"):
    case sym("ldr-rh"):
    {
      const rd = xavI1(ins);
      if ((rd < 31n)) {
        return [mapPut(ubnds, rd, 65536n), (um | xavBit(rd))];
      } else {
        return [ubnds, um];
      }
    }
    case sym("cset"):
    {
      const rd = xavI1(ins);
      if ((rd < 31n)) {
        return [mapPut(ubnds, rd, 2n), (um | xavBit(rd))];
      } else {
        return [ubnds, um];
      }
    }
    default:
    {
      return xavA64UbndKill(ubnds, um, wmask);
    }
  }
}

/**
 * Advance tracked small GPR constants `consts` (used for large `sub-ext sp` and `add-r x27` checks), plus the code
 * address markers of `adr-lbl` (local labels, and verified function entries / closure dispatchers for the A7 sinks; an
 * x9 reader's own entry gets the self marker). `movz`/`movn`/`movk` keep an exact 48-bit sign-extended word exact
 * (xav-a64-put-k48); a `movk` on a far-negative marker would drop its high bits and turn a code address into a small
 * exact constant (W9-3), so it untracks the register.
 */
// local
/** @param {readonly unknown[]} ins @param {XaiIntIntMap} consts @param {bigint} wmask @param {XaiStrSet} fnEntries @param {boolean} strictP @param {string} fnName @param {boolean} roP @param {XaiStrIntMap} xlens @returns {XaiIntIntMap} */
function xavA64StepConsts(ins, consts, wmask, fnEntries, strictP, fnName, roP, xlens) {
  const op = head(ins);
  const c0 = xavA64ConstsInvalCset(consts, wmask);
  if ((al_eq(op, sym("adr-lbl")) && (xavI1(ins) < 31n) && al_truthy(xavA64LocalLblP(xavI2(ins))))) {
    return mapPut(c0, xavI1(ins), xavA64CodeLblMark());
  } else if ((al_eq(op, sym("adr-lbl")) &&
    (xavI1(ins) < 31n) &&
    (!(xavA64CodeAddrMark(xavI2(ins), fnEntries, strictP) === 0n)))) {
    const mk = xavA64CodeAddrMark(xavI2(ins), fnEntries, strictP);
    return mapPut(c0, xavI1(ins), (((mk === xavA64EnvEntryMark()) && al_equal(xavI2(ins), fnName)) ? xavA64SelfEntryMark() : mk));
  } else if ((al_truthy(roP) &&
    al_eq(op, sym("adr-lbl")) &&
    (xavI1(ins) < 31n) &&
    stringp(xavI2(ins)) &&
    al_truthy(xavAmirUserNsP(xavI2(ins), "xba_dfk_")))) {
    return mapPut(c0, xavI1(ins), -281474976710667n);
  } else if ((al_truthy(roP) &&
    al_eq(op, sym("adr-lbl-add")) &&
    (xavI1(ins) < 31n) &&
    al_equal(xavI3(ins), 2n) &&
    stringp(xavI2(ins)) &&
    al_truthy(xavAmirUserNsP(xavI2(ins), "xstr_")))) {
    const bl = al_map_get_or(xlens, xavI2(ins), -1n);
    if (((bl > 0n) && (bl <= 16777215n))) {
      return mapPut(c0, xavI1(ins), al_wrap((-281474976720000n - bl)));
    } else {
      return xavA64DelMaskLoop(c0, wmask, 0n);
    }
  } else if (((al_eq(op, sym("add-i")) || al_eq(op, sym("add-i12"))) &&
    (xavI1(ins) < 31n) &&
    (xavI2(ins) < 31n) &&
    (!(xavA64XstrStepAdd(op, ins, al_map_get_or(c0, xavI2(ins), 0n)) === 0n)))) {
    return mapPut(c0, xavI1(ins), xavA64XstrStepAdd(op, ins, al_map_get_or(c0, xavI2(ins), 0n)));
  } else if (((al_eq(op, sym("movz")) || al_eq(op, sym("movn"))) && (xavI1(ins) < 31n))) {
    return xavA64PutK48(
      c0,
      xavI1(ins),
      xavA64MovwLo(op, xavI2(ins), xavI3(ins)),
      xavA64MovwHi(op, xavI2(ins), xavI3(ins))
    );
  } else if ((al_eq(op, sym("movk")) &&
    (xavI1(ins) < 31n) &&
    c0.has(xavI1(ins)) &&
    al_truthy(xavA64K48P((c0.get(xavI1(ins)) ?? null))))) {
    const rd = xavI1(ins);
    const old = (c0.get(rd) ?? null);
    const hw = xavI3(ins);
    const lo = (old & 281474976710655n);
    if ((hw <= 2n)) {
      return xavA64PutK48(
        c0,
        rd,
        ((lo & (al_wrap((65535n << (al_wrap((hw * 16n)) & 63n))) ^ 281474976710655n)) | al_wrap((xavI2(ins) << (al_wrap((hw * 16n)) & 63n)))),
        ((old < 0n) ? 65535n : 0n)
      );
    } else {
      return xavA64PutK48(c0, rd, lo, xavI2(ins));
    }
  } else if ((al_eq(op, sym("mov-rr")) && (xavI1(ins) < 31n) && (xavI2(ins) < 31n) && c0.has(xavI2(ins)))) {
    return mapPut(c0, xavI1(ins), (c0.get(xavI2(ins)) ?? null));
  } else {
    return xavA64DelMaskLoop(c0, wmask, 0n);
  }
}

/** Advance stack/frame fields `(sp-off framed fp-saved fp-off)` and check `x29`/`x30`/`sp` invariants. */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} wmask @param {string} fnName @param {bigint} idx @param {boolean} nextBrk @returns {[boolean, bigint, boolean, boolean, bigint, string]} */
function xavA64StepFrame(ins, st, wmask, fnName, idx, nextBrk) {
  const op = head(ins);
  const sp = al_at(st, 0n);
  const fr = al_at(st, 1n);
  const fps = al_at(st, 2n);
  const fpo = al_at(st, 3n);
  const consts = al_at(st, 13n);
  if ((al_eq(head(ins), sym("stp-pre")) && al_equal(ins, [sym("stp-pre"), 29n, 30n, 31n, -2n]))) {
    if ((al_truthy(fr) || al_truthy(fps))) {
      return [null, sp, fr, fps, fpo, (fnName + "@" + al_str(idx) + ": nested stp-pre x29/x30 while frame is active")];
    } else {
      return [true, al_wrap((sp - 16n)), null, true, al_wrap((sp - 16n)), ""];
    }
  } else if ((al_eq(op, sym("stp-pre")) && (xavI3(ins) === 31n))) {
    const d = al_wrap((8n * xavI4(ins)));
    if (((d < 0n) && ((d & 15n) === 0n))) {
      return [true, al_wrap((sp + d)), fr, fps, fpo, ""];
    } else {
      return [null, sp, fr, fps, fpo, (fnName + "@" + al_str(idx) + ": unaligned or non-negative stp-pre on sp")];
    }
  } else if ((al_eq(head(ins), sym("ldp-post")) && al_equal(ins, [sym("ldp-post"), 29n, 30n, 31n, 2n]))) {
    if ((al_truthy(fps) && (sp === fpo))) {
      return [true, al_wrap((sp + 16n)), null, null, 0n, ""];
    } else {
      return [null, sp, fr, fps, fpo, (fnName + "@" + al_str(idx) + ": unbalanced ldp-post x29/x30 (fps=" + al_str(fps) + " sp=" + al_str(sp) + " fp=" + al_str(fpo) + ")")];
    }
  } else if ((al_eq(op, sym("ldp-post")) && (xavI3(ins) === 31n))) {
    const d = al_wrap((8n * xavI4(ins)));
    const nsp = al_wrap((sp + d));
    if (((!((wmask & (xavBit(29n) | xavBit(30n))) === 0n)) &&
      (!(al_eq(head(ins), sym("ldp-post")) &&
        al_equal(ins, [sym("ldp-post"), 9n, 30n, 31n, 2n]) &&
        (!((al_at(st, 20n) & 4n) === 0n)) &&
        (al_at(st, 21n) < 0n) &&
        (sp === al_at(st, 21n)))))) {
      return [null, sp, fr, fps, fpo, (fnName + "@" + al_str(idx) + ": ldp-post reloads x29/x30 from an unverified stack slot")];
    } else if (((d > 0n) && ((d & 15n) === 0n) && (nsp <= ((al_truthy(fr) || al_truthy(fps)) ? fpo : 0n)))) {
      return [true, nsp, fr, fps, fpo, ""];
    } else {
      return [null, sp, fr, fps, fpo, (fnName + "@" + al_str(idx) + ": unbalanced ldp-post on sp")];
    }
  } else if ((al_eq(head(ins), sym("mov-rr")) && al_equal(ins, [sym("mov-rr"), 29n, 31n]))) {
    if ((al_truthy(fps) && (!al_truthy(fr)) && (sp === fpo))) {
      return [true, sp, true, true, fpo, ""];
    } else {
      return [null, sp, fr, fps, fpo, (fnName + "@" + al_str(idx) + ": corrupted frame pointer x29 setup")];
    }
  } else if ((al_eq(head(ins), sym("mov-rr")) && al_equal(ins, [sym("mov-rr"), 31n, 29n]))) {
    if (al_truthy(fr)) {
      return [true, fpo, fr, fps, fpo, ""];
    } else {
      return [null, sp, fr, fps, fpo, (fnName + "@" + al_str(idx) + ": mov sp, x29 without active frame")];
    }
  } else if ((al_eq(op, sym("mov-rr")) && (xavI1(ins) === 31n))) {
    return [null, sp, fr, fps, fpo, (fnName + "@" + al_str(idx) + ": untracked modification of sp")];
  } else if (((al_eq(op, sym("sub-i")) ||
      al_eq(op, sym("sub-i12")) ||
      al_eq(op, sym("add-i")) ||
      al_eq(op, sym("add-i12"))) &&
    (xavI1(ins) === 31n))) {
    if ((!(xavI2(ins) === 31n))) {
      return [null, sp, fr, fps, fpo, (fnName + "@" + al_str(idx) + ": sp set from non-sp base register")];
    } else {
      const mag = (
        (al_eq(op, sym("sub-i12")) || al_eq(op, sym("add-i12")))
          ? al_wrap((xavI3(ins) * 4096n))
          : xavI3(ins)
      );
      const nsp = (
        (al_eq(op, sym("sub-i")) || al_eq(op, sym("sub-i12")))
          ? al_wrap((sp - mag))
          : al_wrap((sp + mag))
      );
      if ((!((nsp & 15n) === 0n))) {
        return [null, sp, fr, fps, fpo, (fnName + "@" + al_str(idx) + ": unaligned stack pointer sp (" + al_str(nsp) + ")")];
      } else if ((nsp > ((al_truthy(fr) || al_truthy(fps)) ? fpo : 0n))) {
        return [null, sp, fr, fps, fpo, (fnName + "@" + al_str(idx) + ": stack pointer sp raised above frame base")];
      } else {
        return [true, nsp, fr, fps, fpo, ""];
      }
    }
  } else if (((al_eq(op, sym("sub-ext")) || al_eq(op, sym("add-ext"))) && (xavI1(ins) === 31n))) {
    if (((xavI2(ins) === 31n) && consts.has(xavI3(ins)))) {
      const mag = (consts.get(xavI3(ins)) ?? null);
      const nsp = (al_eq(op, sym("sub-ext")) ? al_wrap((sp - mag)) : al_wrap((sp + mag)));
      if (((mag > 0n) && ((nsp & 15n) === 0n) && (nsp <= ((al_truthy(fr) || al_truthy(fps)) ? fpo : 0n)))) {
        return [true, nsp, fr, fps, fpo, ""];
      } else {
        return [null, sp, fr, fps, fpo, (fnName + "@" + al_str(idx) + ": unaligned or out-of-range sp ext adjustment")];
      }
    } else {
      return [null, sp, fr, fps, fpo, (fnName + "@" + al_str(idx) + ": unknown dynamic sp adjustment")];
    }
  } else if ((!((wmask & xavBit(29n)) === 0n))) {
    return [null, sp, fr, fps, fpo, (fnName + "@" + al_str(idx) + ": corrupted frame pointer x29")];
  } else if ((al_eq(op, sym("bl")) || al_eq(op, sym("blr")))) {
    const noreturnTrap = (al_eq(op, sym("bl")) ? (al_truthy(xavA64TrapLblP(xavI1(ins))) ? nextBrk : null) : null);
    if ((!((sp & 15n) === 0n))) {
      return [null, sp, fr, fps, fpo, (fnName + "@" + al_str(idx) + ": unaligned stack pointer sp at call")];
    } else if (((!al_truthy(fps)) && (!al_truthy(noreturnTrap)))) {
      return [null, sp, fr, fps, fpo, (fnName + "@" + al_str(idx) + ": call clobbers unsaved link register x30")];
    } else if (((!al_truthy(fr)) &&
      (!al_truthy(noreturnTrap)) &&
      (!(al_eq(op, sym("bl")) && al_truthy(xavA64RtMvClrP(xavI1(ins))))))) {
      return [null, sp, fr, fps, fpo, (fnName + "@" + al_str(idx) + ": call before frame pointer x29 is set up")];
    } else {
      return [true, sp, fr, fps, fpo, ""];
    }
  } else if ((!((wmask & xavBit(30n)) === 0n))) {
    return [null, sp, fr, fps, fpo, (fnName + "@" + al_str(idx) + ": corrupted link register x30")];
  } else {
    return [true, sp, fr, fps, fpo, ""];
  }
}

/** Check function exit invariants at `ret`, non-trap tail-`b`, or closure tail-`br`. */
// local
/** @param {readonly unknown[]} st @param {string} fnName @param {bigint} idx @param {string} what @param {bigint} retM @returns {string} */
function xavA64CheckExit(st, fnName, idx, what, retM) {
  if ((al_truthy(al_at(st, 1n)) || al_truthy(al_at(st, 2n)))) {
    return (fnName + "@" + al_str(idx) + ": " + what + " with unbalanced x29/x30 frame still active");
  } else if ((!(al_at(st, 0n) === 0n))) {
    return (fnName + "@" + al_str(idx) + ": " + what + " with unbalanced stack pointer sp (" + al_str(al_at(st, 0n)) + ")");
  } else if ((!(al_at(st, 4n) === 0n))) {
    return (fnName + "@" + al_str(idx) + ": " + what + " with unrestored callee-saved register(s) mask=" + al_str(al_at(st, 4n)));
  } else if (al_truthy(xavA64HstkLiveP(al_at(st, 26n)))) {
    return (fnName + "@" + al_str(idx) + ": " + what + " with own catch record still installed");
  } else if ((!(al_equal(xavA64ExitPtrErr(st, what, retM), "")))) {
    return (fnName + "@" + al_str(idx) + ": " + xavA64ExitPtrErr(st, what, retM));
  } else {
    return "";
  }
}

/**
 * Advance exact `tc-ptrs`, `stk-ptrs` (unified entry-SP-relative, framed or unframed), `unk-m`, and catch-record
 * provenance `(ctop-m, ccand-m, crec-m)` using a strict whitelist: ANY non-whitelisted op reading a pointer value
 * taints its written GPRs into `unk-m`, and non-plain TC loads taint their destination into `unk-m`.
 */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} wmask @param {boolean} framed @param {bigint} spOff @param {bigint} fpOff @param {bigint} t2InB @returns {[XaiIntIntMap, XaiIntIntMap, bigint, bigint, bigint, bigint]} */
function xavA64StepPtrs(ins, st, wmask, framed, spOff, fpOff, t2InB) {
  if (((wmask & 2147483647n) === 0n)) {
    return [al_at(st, 14n), al_at(st, 15n), al_at(st, 16n), al_at(st, 17n), al_at(st, 18n), al_at(st, 19n)];
  } else {
    const op = head(ins);
    const keep = (wmask ^ 2147483647n);
    const tcIn = al_at(st, 14n);
    const stkIn = al_at(st, 15n);
    const unkIn = al_at(st, 16n);
    const ctopIn = al_at(st, 17n);
    const ccandIn = al_at(st, 18n);
    const crecIn = al_at(st, 19n);
    const tc0 = ((al_len(tcIn) <= 1n) ? tcIn : mapPut(xavA64DelMaskLoop(tcIn, wmask, 0n), 28n, 0n));
    const stk0 = xavA64DelMaskLoop(stkIn, wmask, 0n);
    const unk0 = (unkIn & keep);
    const ctop0 = (ctopIn & keep);
    const ccand0 = (ccandIn & keep);
    const crec0 = (crecIn & keep);
    const consts = al_at(st, 13n);
    const rd = ((pairp(tail(ins)) && al_truthy(fixnump(xavI1(ins)))) ? xavI1(ins) : -1n);
    const rbit = (((rd >= 0n) && (rd < 31n)) ? xavBit(rd) : 0n);
    if ((al_eq(head(ins), sym("ldp-post")) &&
      al_equal(ins, [sym("ldp-post"), 9n, 30n, 31n, 2n]) &&
      (!((al_at(st, 20n) & 4n) === 0n)) &&
      (al_at(st, 21n) < 0n) &&
      (al_at(st, 0n) === al_at(st, 21n)))) {
      return [tc0, stk0, (unk0 | xavBit(9n)), (ctop0 | xavBit(9n)), ccand0, crec0];
    } else if (((al_eq(op, sym("ldr-x")) ||
        al_eq(op, sym("ldur-x")) ||
        al_eq(op, sym("ldr-w")) ||
        al_eq(op, sym("ldur-w")) ||
        al_eq(op, sym("ldrsw-x")) ||
        al_eq(op, sym("ldursw-x")) ||
        al_eq(op, sym("ldr-h")) ||
        al_eq(op, sym("ldur-h")) ||
        al_eq(op, sym("ldrsh-x")) ||
        al_eq(op, sym("ldursh-x")) ||
        al_eq(op, sym("ldr-b")) ||
        al_eq(op, sym("ldur-b")) ||
        al_eq(op, sym("ldrsb-x")) ||
        al_eq(op, sym("ldursb-x"))) &&
      (rbit > 0n))) {
      const [isTc, toff] = xavA64TcBaseOff(xavI2(ins), tcIn);
      if (((!al_truthy(isTc)) &&
        al_eq(op, sym("ldr-x")) &&
        (xavI3(ins) === 0n) &&
        (xavI2(ins) < 31n) &&
        (!(((ctopIn | crecIn) & xavBit(xavI2(ins))) === 0n)))) {
        return [tc0, stk0, (unk0 | rbit), (ctop0 | rbit), ccand0, crec0];
      } else if ((!al_truthy(isTc))) {
        return [tc0, stk0, (unk0 | xavA64LinkTaintMask(ins, st, wmask, t2InB)), ctop0, ccand0, crec0];
      } else if ((al_eq(op, sym("ldr-x")) && (al_wrap((toff + xavI3(ins))) === 208n))) {
        return [tc0, stk0, (unk0 | rbit), (ctop0 | rbit), ccand0, crec0];
      } else if (al_truthy(xavA64TcPlainLoadP(ins, toff))) {
        return [tc0, stk0, unk0, ctop0, ccand0, crec0];
      } else {
        return [tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0];
      }
    } else if (((al_eq(op, sym("ldp-off")) || al_eq(op, sym("ldp-post"))) &&
      ((xavI3(ins) === 28n) || tcIn.has(xavI3(ins))))) {
      return [tc0, stk0, (unk0 | wmask), ctop0, ccand0, crec0];
    } else if (((wmask & 2147483647n) === 0n)) {
      return [tc0, stk0, unk0, ctop0, ccand0, crec0];
    } else if ((al_eq(op, sym("mov-rr")) && (rbit > 0n))) {
      const rn = xavI2(ins);
      if ((rn === 28n)) {
        return [mapPut(tc0, rd, 0n), stk0, unk0, ctop0, ccand0, crec0];
      } else if (tcIn.has(rn)) {
        return [mapPut(tc0, rd, (tcIn.get(rn) ?? null)), stk0, unk0, ctop0, ccand0, crec0];
      } else if ((al_truthy(framed) && (rn === 29n))) {
        return [tc0, mapPut(stk0, rd, fpOff), unk0, ctop0, ccand0, crec0];
      } else if (((rn === 29n) || (rn === 30n))) {
        return [tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0];
      } else if ((rn === 31n)) {
        return [tc0, mapPut(stk0, rd, spOff), unk0, ctop0, ccand0, crec0];
      } else if (stkIn.has(rn)) {
        return [tc0, mapPut(stk0, rd, (stkIn.get(rn) ?? null)), unk0, ctop0, ccand0, crec0];
      } else if (((rn < 31n) && (!((crecIn & xavBit(rn)) === 0n)))) {
        return [tc0, stk0, unk0, ctop0, ccand0, (crec0 | rbit)];
      } else if (((rn < 31n) && (!((ctopIn & xavBit(rn)) === 0n)))) {
        return [tc0, stk0, (unk0 | rbit), (ctop0 | rbit), ccand0, crec0];
      } else if (((rn < 31n) && (!((ccandIn & xavBit(rn)) === 0n)))) {
        return [tc0, stk0, (unk0 | rbit), ctop0, (ccand0 | rbit), crec0];
      } else if (((rn < 31n) && (!((unkIn & xavBit(rn)) === 0n)))) {
        return [tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0];
      } else {
        return [tc0, stk0, unk0, ctop0, ccand0, crec0];
      }
    } else if (((al_eq(op, sym("add-i")) ||
        al_eq(op, sym("add-i12")) ||
        al_eq(op, sym("sub-i")) ||
        al_eq(op, sym("sub-i12"))) &&
      (rbit > 0n))) {
      const rn = xavI2(ins);
      const mag = (
        (al_eq(op, sym("add-i12")) || al_eq(op, sym("sub-i12")))
          ? al_wrap((xavI3(ins) * 4096n))
          : xavI3(ins)
      );
      const delta = ((al_eq(op, sym("sub-i")) || al_eq(op, sym("sub-i12"))) ? al_wrap((0n - mag)) : mag);
      if (((rn === 28n) || tcIn.has(rn))) {
        return [mapPut(tc0, rd, al_wrap((((rn === 28n) ? 0n : (tcIn.get(rn) ?? null)) + delta))), stk0, unk0, ctop0, ccand0, crec0];
      } else if (((al_truthy(framed) && (rn === 29n)) || (rn === 31n) || stkIn.has(rn))) {
        const bo = ((rn === 29n) ? fpOff : ((rn === 31n) ? spOff : (stkIn.get(rn) ?? null)));
        return [tc0, mapPut(stk0, rd, al_wrap((bo + delta))), unk0, ctop0, ccand0, crec0];
      } else if ((al_eq(op, sym("add-i")) &&
        (delta === 32n) &&
        (rn < 31n) &&
        (!((al_at(st, 27n) & xavBit(rn)) === 0n)))) {
        return [tc0, stk0, (unk0 | rbit), ctop0, (ccand0 | rbit), crec0];
      } else if (((rn === 29n) ||
        (rn === 30n) ||
        ((rn < 31n) && (!(((unkIn | (ctopIn | (ccandIn | crecIn))) & xavBit(rn)) === 0n))))) {
        return [tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0];
      } else {
        return [tc0, stk0, unk0, ctop0, ccand0, crec0];
      }
    } else if (((al_eq(op, sym("add-r")) ||
        al_eq(op, sym("sub-r")) ||
        al_eq(op, sym("add-ext")) ||
        al_eq(op, sym("sub-ext"))) &&
      (rbit > 0n))) {
      const rn = xavI2(ins);
      const rm = xavI3(ins);
      const isSub = (al_eq(op, sym("sub-r")) || al_eq(op, sym("sub-ext")));
      const hasC = (al_bool(consts.has(rm)) && al_bool(((consts.get(rm) ?? null) >= 0n)));
      const delta = (
        al_truthy(hasC)
          ? (al_truthy(isSub) ? al_wrap((0n - (consts.get(rm) ?? null))) : (consts.get(rm) ?? null))
          : 0n
      );
      const pm = (xavA64AllPtrMask(st) | ((al_eq(op, sym("add-ext")) || al_eq(op, sym("sub-ext"))) ? xavBit(31n) : 0n));
      const rmPtr = (al_bool((rm < 31n)) && al_bool((!((pm & xavBit(rm)) === 0n))));
      if (((!al_truthy(rmPtr)) && ((rn === 28n) || tcIn.has(rn)))) {
        if (al_truthy(hasC)) {
          return [mapPut(tc0, rd, al_wrap((((rn === 28n) ? 0n : (tcIn.get(rn) ?? null)) + delta))), stk0, unk0, ctop0, ccand0, crec0];
        } else {
          return [tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0];
        }
      } else if (((!al_truthy(rmPtr)) &&
        ((al_truthy(framed) && (rn === 29n)) ||
          ((al_eq(op, sym("add-ext")) || al_eq(op, sym("sub-ext"))) && (rn === 31n)) ||
          stkIn.has(rn)))) {
        if (al_truthy(hasC)) {
          const bo = ((rn === 29n) ? fpOff : ((rn === 31n) ? spOff : (stkIn.get(rn) ?? null)));
          return [tc0, mapPut(stk0, rd, al_wrap((bo + delta))), unk0, ctop0, ccand0, crec0];
        } else {
          return [tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0];
        }
      } else if ((!((xavA64GprValReadMask(ins) & pm) === 0n))) {
        return [tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0];
      } else {
        return [tc0, stk0, unk0, ctop0, ccand0, crec0];
      }
    } else {
      const pm = (xavA64AllPtrMask(st) | xavBit(31n));
      const readsPtr = al_bool((!((xavA64GprValReadMask(ins) & pm) === 0n)));
      return [tc0, stk0, (unk0 | (al_truthy(readsPtr) ? (wmask & 2147483647n) : xavA64LinkTaintMask(ins, st, wmask, t2InB))), ctop0, ccand0, crec0];
    }
  }
}

/**
 * Write mask of `ins` for facts anchored on the current `x27` (`hp-pre`, `hp-cand`): a call may allocate or collect,
 * moving `x27` and `x26`, so `bl`/`blr` count as writing both.
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} wmask @returns {bigint} */
function xavA64HpWmask(ins, wmask) {
  if ((al_eq(head(ins), sym("bl")) || al_eq(head(ins), sym("blr")))) {
    return (wmask | (xavBit(27n) | xavBit(26n)));
  } else {
    return wmask;
  }
}

/** Advance `hp-pre` (positive 8-byte-aligned deltas above `x27` and dynamic alignment mask `100`, xav-a64-hp-pre-step). */
// local
/** @param {readonly unknown[]} ins @param {XaiIntIntMap} hpPre @param {XaiIntIntMap} consts @param {XaiIntIntMap} ubnds @param {bigint} um @param {bigint} wmask @returns {XaiIntIntMap} */
function xavA64StepHpPre(ins, hpPre, consts, ubnds, um, wmask) {
  const op = head(ins);
  if (((al_len(hpPre) === 0n) &&
    (!(al_eq(op, sym("add-i")) ||
      al_eq(op, sym("add-i12")) ||
      al_eq(op, sym("add-r")) ||
      al_eq(op, sym("add-ext")) ||
      al_eq(op, sym("ubfm")) ||
      (al_eq(op, sym("and-bm")) && al_equal(xavI3(ins), 61n) && al_equal(xavI4(ins), 60n)))))) {
    return hpPre;
  } else {
    return xavA64HpPreStep(ins, hpPre, consts, ubnds, um, wmask);
  }
}

/**
 * True when `lbl` names a static closure object (`rt_clo_*` excluding code routines `rt_clo_name` and
 * `rt_clo_name_in_table`, `rt_acr_clo_*`, `xclo_*` / `xclo:*` bare or behind an object prefix, xav-sclo-lbl-p),
 * whose tagged address `+ 4` is a real closure value.
 */
// local
/** @returns {boolean} */
function xavA64CloLblP(lbl) {
  return (
    stringp(lbl)
      ? al_or(
        (
          al_truthy(xavStrStartsWithP(lbl, "rt_clo_"))
            ? (
              al_bool((!(al_equal(lbl, "rt_clo_name")))) &&
              al_bool((!(al_equal(lbl, "rt_clo_name_in_table"))))
            )
            : null
        ),
        () => al_or(xavStrStartsWithP(lbl, "rt_acr_clo_"), () => xavScloLblP(lbl))
      )
      : null
  );
}

/**
 * Return how runtime routine `lbl` receives the closure it calls after only a tag check (so a forged tag-4 word reaches
 * an arbitrary code address, exactly like an inline `blr`): 1 in x0 (`rt_call_clo*`), 2 as `argv[0]` of the variadic
 * `(x0 = argc, x1 = argv)` convention (`rt_b_funcall`, `rt_b_apply`), or 0 for any other label.
 */
// local
/** @returns {bigint} */
function xavA64CloDispKind(lbl) {
  if ((!stringp(lbl))) {
    return 0n;
  } else if ((al_equal(lbl, "rt_call_clo") ||
    al_equal(lbl, "rt_call_clo_vec") ||
    al_equal(lbl, "rt_call_clo_task") ||
    al_equal(lbl, "rt_call_clo_task_vec"))) {
    return 1n;
  } else if ((al_equal(lbl, "rt_b_funcall") || al_equal(lbl, "rt_b_apply"))) {
    return 2n;
  } else {
    return 0n;
  }
}

/**
 * Marker value in `consts` of a register holding the address of a verified, callable function entry or runtime routine
 * from `adr-lbl` (a legal rt_tail_guard target or rt_alloc_clo code pointer); far negative like xav-a64-code-lbl-mark.
 */
// local
/** @returns {bigint} */
function xavA64FnEntryMark() {
  return -1152921504606846973n;
}

/**
 * Marker value in `consts` of a register holding the address of a verified function entry that reads x9 as its
 * closure environment (xav-a64-env-fn-p): a legal rt_alloc_clo code pointer, never a rt_tail_guard target (W9-3: only
 * the reader's own entry, xav-a64-self-entry-mark, while x9 is its unmodified entry closure).
 */
// local
/** @returns {bigint} */
function xavA64EnvEntryMark() {
  return -1152921504606846972n;
}

/**
 * Marker value in `consts` of a register holding the address of a closure dispatcher of kind `k` (xav-a64-clo-disp-kind)
 * from `adr-lbl`: a legal rt_tail_guard target only when xav-a64-clo-disp-ok-p holds, never closure code.
 */
// local
/** @param {bigint} k @returns {bigint} */
function xavA64DispMark(k) {
  return al_wrap((-1152921504606846973n + al_wrap((2n * k))));
}

/**
 * Return the `consts` marker for `adr-lbl` of non-local label `lbl`: the dispatcher or function-entry marker when a
 * direct `bl`/`b` to it would pass xav-a64-target-policy-err, or 0 for trap/unwind labels, the register-target
 * trampolines (`rt_tail_guard*`, `rt_alloc_clo`) and every rejected or data label.
 */
// local
/** @param {XaiStrSet} fnEntries @param {boolean} strictP @returns {bigint} */
function xavA64CodeAddrMark(lbl, fnEntries, strictP) {
  if ((!stringp(lbl))) {
    return 0n;
  } else if ((al_truthy(xavA64TrapLblP(lbl)) ||
    al_truthy(xavStrStartsWithP(lbl, "rt_tail_guard")) ||
    al_equal(lbl, "rt_alloc_clo") ||
    al_equal(lbl, "rt_arena_unwind_to"))) {
    return 0n;
  } else if ((!(al_equal(xavA64TargetPolicyErr(lbl, fnEntries, strictP, "", 0n), "")))) {
    return 0n;
  } else if ((xavA64CloDispKind(lbl) > 0n)) {
    return xavA64DispMark(xavA64CloDispKind(lbl));
  } else if (al_truthy(xavRtVariadicNameP(lbl))) {
    return 0n;
  } else if (al_truthy(xavA64EnvFnP(lbl, fnEntries))) {
    return xavA64EnvEntryMark();
  } else {
    return xavA64FnEntryMark();
  }
}

/**
 * `m` without every key whose 8-byte word `[k, k + 8)` overlaps the byte span `[lo, hi)` (an unordered map-fold: the
 * deletions do not depend on the visiting order, so no sorted key list is built).
 */
// local
/** @param {XaiIntIntMap} m @param {bigint} lo @param {bigint} hi @returns {XaiIntIntMap} */
function xavA64DelOverlap(m, lo, hi) {
  if ((al_len(m) === 0n)) {
    return m;
  } else {
    return al_map_fold(((acc, k, _v) => {
      if (((k < hi) && (al_wrap((k + 8n)) > lo))) {
        return mapDel(acc, k);
      } else {
        return acc;
      }
    }), m, m);
  }
}

/**
 * `m` with every key below `lim` released (stack words under sp, which a callee, the unwinder or a signal frame may
 * overwrite): such a word loses its eligibility (bit 1) but keeps its static-address (bit 2) and dead scratch (bit 4)
 * taint, since lowering sp again exposes the same bytes; a key left with no bit is dropped.
 */
// local
/** @param {XaiIntIntMap} m @param {bigint} lim @returns {XaiIntIntMap} */
function xavA64DelBelow(m, lim) {
  return al_map_fold(((acc, k, v) => {
    if ((k >= lim)) {
      return acc;
    } else if (((v & 6n) === 0n)) {
      return mapDel(acc, k);
    } else if (((v & 1n) === 0n)) {
      return acc;
    } else {
      return mapPut(acc, k, (v & 6n));
    }
  }), m, m);
}

/** True when GPR `r` (0..30) is closure-eligible in mask `em`. */
// local
/** @param {bigint} em @returns {boolean} */
function xavA64EligRegP(r, em) {
  return (
    al_truthy(fixnump(r))
      ? (al_bool((r >= 0n)) && (al_bool((r < 31n)) && al_bool((!((em & xavBit(r)) === 0n)))))
      : null
  );
}

/**
 * True when a 64-bit load of `[base + off]` may yield a closure-eligible word: an own stack slot only when it was last
 * written whole by an eligible register, a TC word only in the extra-argument (512..8703) or multi-value root
 * (232..263) areas and not forged in this function, never through x26/x27 or a TC/frame/catch pointer of unknown
 * offset, and otherwise heap or global memory under the AIR-verified typed-value invariant.
 */
// local
/** @param {bigint} base @param {bigint} off @param {readonly unknown[]} st @returns {boolean} */
function xavA64LoadEligP(base, off, st) {
  const [isStk, boff] = xavA64StkBaseOff(base, st);
  if (al_truthy(isStk)) {
    return al_bool(((al_map_get_or(al_at(st, 23n), al_wrap((boff + off)), 0n) & 1n) === 1n));
  } else {
    const [isTc, toff] = xavA64TcBaseOff(base, al_at(st, 14n));
    if (al_truthy(isTc)) {
      const w = al_wrap((toff + off));
      return (
        al_bool(((w & 7n) === 0n)) &&
        (
          al_bool(((al_map_get_or(al_at(st, 24n), w, 0n) & 1n) === 0n)) &&
          (
            al_bool((!((al_at(st, 24n)).has(-16n)))) &&
            (
              (al_bool((w >= 232n)) && al_bool((w < 264n))) ||
              (al_bool((w >= 512n)) && al_bool((w < 8704n)))
            )
          )
        )
      );
    } else {
      const saRaw = al_at(st, 25n);
      const saAll = ((saRaw & 1073741823n) | (saRaw >> 30n));
      return (
        al_bool((base < 31n)) &&
        (
          al_bool((!(base === 26n))) &&
          (
            al_bool((!(base === 27n))) &&
            al_bool((((saAll | xavA64AllPtrMask(st)) & xavBit(base)) === 0n))
          )
        )
      );
    }
  }
}

/**
 * True when register-offset index `x` keeps a load in heap memory: XZR, or a register that is neither a frame / stack /
 * TC / catch pointer, x26/x27, nor a static label address (with shift 0 the index is a full address operand).
 */
// local
/** @param {bigint} x @param {readonly unknown[]} st @returns {boolean} */
function xavA64HeapIndexP(x, st) {
  return (
    (x === 31n)
      ? true
      : (() => {
        const saRaw = al_at(st, 25n);
        const saAll = ((saRaw & 1073741823n) | (saRaw >> 30n));
        return (
          al_bool((!(x === 26n))) &&
          (
            al_bool((!(x === 27n))) &&
            (al_bool((!(al_truthy(xavA64FramePtrRegP(x, st))))) && al_bool(((saAll & xavBit(x)) === 0n)))
          )
        );
      })()
  );
}

/**
 * Return the closure-eligibility bits a GPR-writing `ins` generates (A7). A register is eligible when, if its low 3
 * bits are the closure tag 4, it holds a real closure: call results x0..x7, copies and `csel` of eligible registers,
 * 64-bit loads passing xav-a64-load-elig-p (a dynamic `ldr-rx` only from heap memory), an `adr-lbl-add` of a closure
 * label + 4, an `adr-ldr-x` of a value cell, `cset`, and an exact `movz`/`movk` constant (post-step `nconsts`)
 * whose low 3 bits are not 4; 0 for every other op.
 */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} rbit @param {XaiIntIntMap} nconsts @returns {bigint} */
function xavA64EligGen(ins, st, rbit, nconsts) {
  const op = head(ins);
  const em = al_at(st, 22n);
  switch (op) {
    case sym("bl"):
    case sym("blr"):
    {
      return 255n;
    }
    case sym("cset"):
    {
      return rbit;
    }
    case sym("movz"):
    case sym("movk"):
    {
      const rd = xavI1(ins);
      if ((nconsts.has(rd) &&
        ((nconsts.get(rd) ?? null) >= 0n) &&
        (!(((nconsts.get(rd) ?? null) & 7n) === 4n)))) {
        return rbit;
      } else {
        return 0n;
      }
    }
    case sym("mov-rr"):
    {
      if (al_truthy(xavA64EligRegP(xavI2(ins), em))) {
        return rbit;
      } else {
        return 0n;
      }
    }
    case sym("csel"):
    {
      if ((al_truthy(xavA64EligRegP(xavI2(ins), em)) && al_truthy(xavA64EligRegP(xavI3(ins), em)))) {
        return rbit;
      } else {
        return 0n;
      }
    }
    case sym("ldr-x"):
    case sym("ldur-x"):
    {
      if (al_truthy(xavA64LoadEligP(xavI2(ins), xavI3(ins), st))) {
        return rbit;
      } else {
        return 0n;
      }
    }
    case sym("ldar-x"):
    case sym("ldaxr-x"):
    {
      if (al_truthy(xavA64LoadEligP(xavI2(ins), 0n, st))) {
        return rbit;
      } else {
        return 0n;
      }
    }
    case sym("ldr-rx"):
    {
      const b = xavI2(ins);
      const x = xavI3(ins);
      if (((!(b === 31n)) &&
        (!(b === 29n)) &&
        (!(b === 28n)) &&
        (!((al_at(st, 14n)).has(b))) &&
        (!((al_at(st, 15n)).has(b))) &&
        al_truthy(xavA64HeapIndexP(x, st)) &&
        al_truthy(xavA64LoadEligP(b, 0n, st)))) {
        return rbit;
      } else {
        return 0n;
      }
    }
    case sym("ldp-off"):
    case sym("ldp-post"):
    {
      const r1 = xavI1(ins);
      const r2 = xavI2(ins);
      const b = xavI3(ins);
      const off = (al_eq(op, sym("ldp-post")) ? 0n : al_wrap((8n * xavI4(ins))));
      return ((((r1 < 31n) && al_truthy(xavA64LoadEligP(b, off, st))) ? xavBit(r1) : 0n) | (((r2 < 31n) && al_truthy(xavA64LoadEligP(b, al_wrap((off + 8n)), st))) ? xavBit(r2) : 0n));
    }
    case sym("adr-lbl-add"):
    {
      if ((al_truthy(xavA64CloLblP(xavI2(ins))) && (xavI3(ins) === 4n))) {
        return rbit;
      } else {
        return 0n;
      }
    }
    case sym("adr-ldr-x"):
    {
      if (al_truthy(xavA64ValueCellLblP(xavI2(ins)))) {
        return rbit;
      } else {
        return 0n;
      }
    }
    default:
    {
      return 0n;
    }
  }
}

/** Return the address-register bitmask (base, plus index for `ldr-r*`) of a GPR load `ins`, or -1 for any other op. */
// local
/** @param {readonly unknown[]} ins @returns {bigint} */
function xavA64LoadAddrMask(ins) {
  switch (head(ins)) {
    case sym("ldr-x"):
    case sym("ldr-w"):
    case sym("ldrsw-x"):
    case sym("ldr-h"):
    case sym("ldrsh-x"):
    case sym("ldr-b"):
    case sym("ldrsb-x"):
    case sym("ldur-x"):
    case sym("ldur-w"):
    case sym("ldursw-x"):
    case sym("ldur-h"):
    case sym("ldursh-x"):
    case sym("ldur-b"):
    case sym("ldursb-x"):
    case sym("ldar-x"):
    case sym("ldar-w"):
    case sym("ldar-h"):
    case sym("ldar-b"):
    case sym("ldaxr-x"):
    case sym("ldaxr-w"):
    case sym("ldaxr-h"):
    case sym("ldaxr-b"):
    {
      return xavA64RegBit(xavI2(ins), null);
    }
    case sym("ldr-rx"):
    case sym("ldr-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rh"):
    case sym("ldrsh-rx"):
    case sym("ldr-rb"):
    case sym("ldrsb-rx"):
    {
      return (xavA64RegBit(xavI2(ins), null) | xavA64RegBit(xavI3(ins), null));
    }
    case sym("ldp-off"):
    case sym("ldp-post"):
    {
      return xavA64RegBit(xavI3(ins), null);
    }
    default:
    {
      return -1n;
    }
  }
}

/**
 * Advance `ftop-m`: a 64-bit load of the catch top word [x28 + 208] (directly or through an exact TC pointer) and copies
 * of it hold the current top; any catch-top store or call clears the mask (the top may have changed).
 */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} wmask @returns {bigint} */
function xavA64StepFtop(ins, st, wmask) {
  const op = head(ins);
  const f0 = (al_at(st, 27n) & ((wmask & 2147483647n) ^ 2147483647n));
  const rd = ((pairp(tail(ins)) && al_truthy(fixnump(xavI1(ins)))) ? xavI1(ins) : -1n);
  if ((al_eq(op, sym("bl")) || al_eq(op, sym("blr")) || al_truthy(xavA64TopStoreP(ins, st)))) {
    return 0n;
  } else if (((rd < 0n) || (rd >= 31n))) {
    return f0;
  } else if ((al_eq(op, sym("mov-rr")) &&
    (xavI2(ins) < 31n) &&
    (!((al_at(st, 27n) & xavBit(xavI2(ins))) === 0n)))) {
    return (f0 | xavBit(rd));
  } else if ((al_eq(op, sym("ldr-x")) || al_eq(op, sym("ldur-x")))) {
    const [isTc, toff] = xavA64TcBaseOff(xavI2(ins), al_at(st, 14n));
    if ((al_truthy(isTc) && (al_wrap((toff + xavI3(ins))) === 208n))) {
      return (f0 | xavBit(rd));
    } else {
      return f0;
    }
  } else {
    return f0;
  }
}

/**
 * Advance the static-label-address taint `sa-m` (bits 0..29 intra-procedural and direct-call static addresses; bits
 * 30..59 imprecise `clo-gen` union from indirect `blr`/`rt_call_clo`/`rt_b_funcall`/`rt_b_apply` calls): stores through
 * either half are rejected (xav-a64-check-store), and loads through low `sa-m` propagate taint and block closure
 * eligibility (xav-a64-load-elig-p).
 */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} wmask @param {bigint} csa @param {boolean} xstrB @returns {bigint} */
function xavA64StepSa(ins, st, wmask, csa, xstrB) {
  const op = head(ins);
  const saRaw = al_at(st, 25n);
  const w30 = (wmask & 1073741823n);
  if ((w30 === 0n)) {
    return saRaw;
  } else if ((al_eq(op, sym("bl")) || al_eq(op, sym("blr")))) {
    const keep = (w30 ^ 1073741823n);
    const isInd = (
      al_eq(op, sym("blr")) ||
      (
        al_equal(xavI1(ins), "rt_call_clo") ||
        (al_equal(xavI1(ins), "rt_b_funcall") || al_equal(xavI1(ins), "rt_b_apply"))
      )
    );
    const indHi = (al_truthy(isInd) ? al_bool(((csa & 2199023255552n) === 0n)) : null);
    const g8 = (csa & 255n);
    const x0Hi = al_bool((!((csa & 8796093022208n) === 0n)));
    const x1Hi = al_bool((!((csa & 4398046511104n) === 0n)));
    const hiM = ((al_truthy(x0Hi) ? 1n : 0n) | (al_truthy(x1Hi) ? 2n : 0n));
    const lo = ((saRaw & keep) | (al_truthy(indHi) ? 0n : (al_truthy(isInd) ? g8 : (g8 & (hiM ^ 255n)))));
    const hi = (((saRaw >> 30n) & keep) | (al_truthy(indHi) ? g8 : (al_truthy(isInd) ? 0n : hiM)));
    return (lo | al_wrap((hi << 30n)));
  } else if ((al_eq(op, sym("adr-lbl")) || al_eq(op, sym("adr-lbl-add")))) {
    const keep = (w30 ^ 1073741823n);
    const lo = ((saRaw & keep) | w30);
    const hi = ((saRaw >> 30n) & keep);
    return (lo | al_wrap((hi << 30n)));
  } else if (((saRaw === 0n) &&
    (al_at(st, 28n) === 0n) &&
    al_truthy((() => {
      switch (op) {
        case sym("movz"):
        case sym("movn"):
        case sym("mov-rr"):
        case sym("add-i"):
        case sym("sub-i"):
        case sym("add-i12"):
        case sym("sub-i12"):
        case sym("add-r"):
        case sym("sub-r"):
        case sym("orr-r"):
        case sym("eor-r"):
        case sym("and-r"):
        case sym("and-bm"):
        case sym("orr-bm"):
        case sym("eor-bm"):
        case sym("ubfm"):
        case sym("sbfm"):
        case sym("cset"):
        case sym("movk"):
        case sym("csel"):
        case sym("neg-r"):
        case sym("mvn-r"):
        case sym("mul"):
        case sym("adds-i"):
        case sym("subs-i"):
        {
          return true;
        }
        default:
        {
          return al_bool((xavA64LoadAddrMask(ins) < 0n));
        }
      }
    })()))) {
    return 0n;
  } else {
    const keep = (w30 ^ 1073741823n);
    const sa = (saRaw & 1073741823n);
    const hi = (saRaw >> 30n);
    const sa0 = (sa & keep);
    const hi0 = (hi & keep);
    const lm = xavA64LoadAddrMask(ins);
    if (al_truthy(xavA64FpToGprOpP(op))) {
      if (((al_at(st, 28n) & xavA64FpSrcMask(ins)) === 0n)) {
        return (sa0 | al_wrap((hi0 << 30n)));
      } else {
        return ((sa0 | w30) | al_wrap((hi0 << 30n)));
      }
    } else if ((al_eq(op, sym("ldp-off")) || al_eq(op, sym("ldp-post")))) {
      if (((saRaw === 0n) &&
        (al_len(al_at(st, 23n)) === 0n) &&
        (al_len(al_at(st, 24n)) === 0n) &&
        al_eq(op, sym("ldp-off")) &&
        al_equal(xavI3(ins), 29n) &&
        al_truthy(al_at(st, 1n)) &&
        (al_wrap((al_at(st, 3n) + al_wrap((8n * xavI4(ins))))) >= al_at(st, 0n)))) {
        return 0n;
      } else {
        return xavA64StepSaLdp(ins, st, sa0, sa, hi0, hi, w30);
      }
    } else if ((lm >= 0n)) {
      const lm1 = (al_truthy(xstrB) ? (lm & (xavA64RegBit(xavI2(ins), null) ^ 2147483647n)) : lm);
      const lSa = ((!((lm1 & sa) === 0n)) ? true : ((!al_truthy(xstrB)) ? xavA64LoadReadsSaP(ins, st) : null));
      const lHi = (
        (!((lm1 & hi) === 0n))
          ? true
          : (
            (!al_truthy(xstrB))
              ? ((al_len(al_at(st, 23n)) > 0n) ? xavA64LoadReadsHiP(ins, st) : null)
              : null
          )
      );
      return ((al_truthy(lSa) ? (sa0 | w30) : sa0) | al_wrap(((al_truthy(lHi) ? (hi0 | w30) : hi0) << 30n)));
    } else if ((al_eq(op, sym("and-bm")) &&
      (xavI4(ins) <= 15n) &&
      ((al_wrap((xavI4(ins) + (al_wrap((64n - xavI3(ins))) & 63n))) < 16n) || (xavI3(ins) === 61n)))) {
      return (sa0 | al_wrap((hi0 << 30n)));
    } else {
      const rm = xavA64GprValReadMask(ins);
      const nlo = (((rm & sa) === 0n) ? sa0 : (sa0 | w30));
      const nhi = (((rm & hi) === 0n) ? hi0 : (hi0 | w30));
      return (nlo | al_wrap((nhi << 30n)));
    }
  }
}

/** True when `op` moves or converts an FP/SIMD register into a GPR. */
// local
/** @returns {boolean} */
function xavA64FpToGprOpP(op) {
  switch (op) {
    case sym("fmov-xd"):
    case sym("fmov-xs"):
    case sym("fcvtzs-xd"):
    case sym("v-umov-b"):
    case sym("v-umov-h"):
    case sym("v-umov-s"):
    case sym("v-umov-d"):
    case sym("v-smov-b"):
    case sym("v-smov-h"):
    case sym("v-smov-s"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/**
 * True when load `ins` may read a static-address tainted word of the own frame or thread context: an overlapping tainted
 * stack or TC word, a frame read below sp (a callee's stale data), or a register-offset load whose base or index is a
 * frame/stack/TC pointer (its slot is unknown). Spilling a label address and reloading it therefore keeps the taint.
 */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @returns {boolean} */
function xavA64LoadReadsSaP(ins, st) {
  const op = head(ins);
  const w = xavA64LoadWidth(op);
  const di = xavA64DynIndex(ins);
  if ((w === 0n)) {
    return null;
  } else if ((di >= 0n)) {
    const b = xavI2(ins);
    return (
      (b === 31n)
        ? true
        : al_or(xavA64FramePtrRegP(b, st), () => ((di < 31n) ? xavA64FramePtrRegP(di, st) : null))
    );
  } else {
    const b = (
      (al_eq(op, sym("ldp-off")) ||
        al_eq(op, sym("ldp-post")) ||
        al_eq(op, sym("ldp-d-off")) ||
        al_eq(op, sym("ldp-q-off")))
        ? xavI3(ins)
        : xavI2(ins)
    );
    const off = xavA64LoadOff(ins);
    const [isStk, boff] = xavA64StkBaseOff(b, st);
    if (al_truthy(isStk)) {
      const lo = al_wrap((boff + off));
      return ((lo < al_at(st, 0n)) ? true : xavA64WordBitOverlapP(al_at(st, 23n), lo, al_wrap((lo + w)), 2n));
    } else {
      const [isTc, toff] = xavA64TcBaseOff(b, al_at(st, 14n));
      return (
        al_truthy(isTc)
          ? (() => {
            const lo = al_wrap((toff + off));
            return al_or(
              xavA64WordBitOverlapP(al_at(st, 24n), lo, al_wrap((lo + w)), 2n),
              () => ((al_at(st, 24n)).has(-16n) ? xavA64TcWrOverlapP(lo, al_wrap((lo + w))) : null)
            );
          })()
          : null
      );
    }
  }
}

/**
 * Return the data register stored whole into the 8-byte word at `w` by a GPR store `ins` spanning from `elo`
 * (`str-x`/`stur-x` Rt, `stp-off`/`stp-pre` Rt1 or Rt2), or -1 for any partial, FP/SIMD or other store.
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} w @param {bigint} elo @returns {bigint} */
function xavA64WordSrc(ins, w, elo) {
  const op = head(ins);
  if ((!((elo & 7n) === 0n))) {
    return -1n;
  } else if (((al_eq(op, sym("str-x")) || al_eq(op, sym("stur-x"))) && (w === elo))) {
    return xavI1(ins);
  } else if (((al_eq(op, sym("stp-off")) || al_eq(op, sym("stp-pre"))) && (w === elo))) {
    return xavI1(ins);
  } else if (((al_eq(op, sym("stp-off")) || al_eq(op, sym("stp-pre"))) && (w === al_wrap((elo + 8n))))) {
    return xavI2(ins);
  } else {
    return -1n;
  }
}

/** True when a GPR store `ins` writes a static-address tainted data register (`sa`) into memory (Rt, and Rt2 of a pair). */
// local
/** @param {readonly unknown[]} ins @param {bigint} sa @returns {boolean} */
function xavA64StoreDataSaP(ins, sa) {
  switch (head(ins)) {
    case sym("str-x"):
    case sym("str-w"):
    case sym("str-h"):
    case sym("str-b"):
    case sym("stur-x"):
    case sym("stur-w"):
    case sym("stur-h"):
    case sym("stur-b"):
    {
      return al_bool((!((sa & xavA64RegBit(xavI1(ins), null)) === 0n)));
    }
    case sym("stp-off"):
    case sym("stp-pre"):
    {
      return al_bool((!((sa & (xavA64RegBit(xavI1(ins), null) | xavA64RegBit(xavI2(ins), null))) === 0n)));
    }
    default:
    {
      return null;
    }
  }
}

/**
 * True when x9 of `st` is a guarded closure that is no static closure record: no static-label-address taint (sa-m),
 * which every `adr-lbl` / `adr-lbl-add` result carries, so a 40-byte record without captured slots never becomes the
 * environment of a function that reads x9 (xav-sclo-err).
 */
// local
/** @param {readonly unknown[]} st @returns {boolean} */
function xavA64EnvX9OkP(st) {
  return (
    al_bool((!((al_at(st, 11n) & 512n) === 0n))) &&
    al_bool(((al_at(st, 25n) & 549755814400n) === 0n))
  );
}

/** Check per-instruction policy rules (calls, indirect calls, `adr-lbl`/`adr-str-x`, and FP/SIMD pointer escape). */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {XaiStrSet} fnEntries @param {XaiStrSet} localLbls @param {boolean} strictP @param {string} fnName @param {bigint} idx @param {readonly unknown[]} ctx @returns {string} */
function xavA64CheckInstPolicy(ins, st, fnEntries, localLbls, strictP, fnName, idx, ctx) {
  const op = head(ins);
  if (al_eq(op, sym("bl"))) {
    const pe = xavA64TargetPolicyErr(xavI1(ins), fnEntries, strictP, fnName, idx);
    if (al_equal(pe, "")) {
      return xavA64SinkErr(xavI1(ins), st, fnEntries, ctx, fnName, idx);
    } else {
      return pe;
    }
  } else if (al_eq(op, sym("blr"))) {
    const bad0 = (255n & (xavA64AllPtrMask(st) | al_at(st, 33n)));
    const am = (
      ((!(bad0 === 0n)) || (!(al_at(al_at(ctx, 9n), 4n) === 0n)))
        ? xavEnvACloUse(al_at(ctx, 3n), al_wrap((idx - 1n)), 32n, xavI1(ins), true)
        : 0n
    );
    const bad = (bad0 & am);
    if (((al_at(st, 12n) & xavBit(xavI1(ins))) === 0n)) {
      return (fnName + "@" + al_str(idx) + ": unvalidated indirect call blr x" + al_str(xavI1(ins)));
    } else if (((al_at(st, 11n) & xavBit(9n)) === 0n)) {
      return (fnName + "@" + al_str(idx) + ": closure call blr x" + al_str(xavI1(ins)) + " without a guarded closure environment in x9");
    } else if ((!(al_truthy(xavA64EnvWrP(st, xavI1(ins)))))) {
      return (fnName + "@" + al_str(idx) + ": closure call blr x" + al_str(xavI1(ins)) + " with the code word of a guarded closure" + " other than the closure environment x9 (mixed closure code word and environment)");
    } else if ((!(bad === 0n))) {
      return (fnName + "@" + al_str(idx) + ": frame/stack/TC pointer passed in x" + al_str(xavFirstBitLoop(bad, 0n)) + " to closure call blr");
    } else {
      return xavA64SaIndStoreErr(st, ctx, am, fnName, idx, "closure call blr");
    }
  } else if ((al_eq(op, sym("adr-lbl")) || al_eq(op, sym("adr-lbl-add")))) {
    return xavA64AdrPolicyErr(xavI2(ins), fnEntries, localLbls, strictP, fnName, idx);
  } else if (al_eq(op, sym("adr-ldr-x"))) {
    return xavA64AdrLdrPolicyErr(xavI2(ins), fnEntries, fnName, idx);
  } else if (al_eq(op, sym("adr-str-x"))) {
    const glbl = xavI3(ins);
    if ((!(stringp(glbl) &&
      (al_truthy(xavStrStartsWithP(glbl, "xglb_")) || al_truthy(xavStrStartsWithP(glbl, "xpc_")))))) {
      return (fnName + "@" + al_str(idx) + ": forbidden adr-str-x to non-global/counter label: " + al_str(glbl));
    } else if ((!((xavA64GprValReadMask(ins) & (xavA64AllPtrMask(st) | al_at(st, 33n))) === 0n))) {
      return (fnName + "@" + al_str(idx) + ": forbidden adr-str-x escaping TC/frame/stack pointer to global: " + glbl);
    } else {
      return "";
    }
  } else if ((al_eq(op, sym("fmov-dx")) ||
    al_eq(op, sym("fmov-sx")) ||
    al_eq(op, sym("scvtf-dx")) ||
    al_eq(op, sym("v-dup-gpr")))) {
    if ((!((xavA64GprValReadMask(ins) & (xavA64AllPtrMask(st) | al_at(st, 33n))) === 0n))) {
      return (fnName + "@" + al_str(idx) + ": forbidden move of TC/frame/stack pointer into FP/SIMD register");
    } else {
      return "";
    }
  } else {
    return "";
  }
}

/**
 * Update saved catch-top spill tracking `(flags, x9-save-sp)` across one instruction, invalidating `x9-save-sp`
 * if any stack store overlaps `[x9-save-sp, x9-save-sp + 16)` or if `sp` rises above it.
 */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} wmask @param {bigint} nsp @param {bigint} f1 @returns {[bigint, bigint]} */
function xavA64StepX9Save(ins, st, wmask, nsp, f1) {
  const x9s = al_at(st, 21n);
  if ((al_eq(head(ins), sym("stp-pre")) &&
    al_equal(ins, [sym("stp-pre"), 9n, 30n, 31n, -2n]) &&
    (!((f1 & 2n) === 0n)))) {
    return [(f1 | 4n), nsp];
  } else if ((al_eq(head(ins), sym("ldp-post")) &&
    al_equal(ins, [sym("ldp-post"), 9n, 30n, 31n, 2n]) &&
    (!((f1 & 4n) === 0n)) &&
    (x9s < 0n) &&
    (al_at(st, 0n) === x9s))) {
    return [((f1 & (4n ^ 67108863n)) | 2n), 0n];
  } else {
    const fW9 = ((!((wmask & xavBit(9n)) === 0n)) ? (f1 & (2n ^ 67108863n)) : f1);
    const clob = (
      (x9s >= 0n)
        ? null
        : (
          (nsp > x9s)
            ? true
            : (() => {
              const [isSt, base, lo, hi] = xavA64StoreSpan(ins);
              if ((!al_truthy(isSt))) {
                return null;
              } else {
                const [isStk, boff] = xavA64StkBaseOff(base, st);
                return (
                  al_truthy(isStk)
                    ? (
                      al_bool((al_wrap((boff + lo)) < al_wrap((x9s + 16n)))) &&
                      al_bool((al_wrap((boff + hi)) > x9s))
                    )
                    : null
                );
              }
            })()
        )
    );
    if (al_truthy(clob)) {
      return [(fW9 & (4n ^ 67108863n)), 0n];
    } else {
      return [fW9, x9s];
    }
  }
}

/**
 * Advance the closure masks across one instruction: `clo-m` (guarded closures, kept by copies), `clofn-m` (code words
 * loaded by `ldur-x d s 4` from a guarded, untainted closure) and `elig-m` (xav-a64-elig-gen on written GPRs).
 */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} wmask @param {XaiIntIntMap} nconsts @returns {[bigint, bigint, bigint]} */
function xavA64StepClo(ins, st, wmask, nconsts) {
  const op = head(ins);
  const keep = (wmask ^ 2147483647n);
  const rd = ((pairp(tail(ins)) && al_truthy(fixnump(xavI1(ins)))) ? xavI1(ins) : -1n);
  const rbit = (((rd >= 0n) && (rd < 31n) && (!((wmask & xavBit(rd)) === 0n))) ? xavBit(rd) : 0n);
  const clo0 = (al_at(st, 11n) & keep);
  const clofn0 = (al_at(st, 12n) & keep);
  return [((al_eq(op, sym("mov-rr")) &&
    (rbit > 0n) &&
    (xavI2(ins) < 31n) &&
    (!((al_at(st, 11n) & xavBit(xavI2(ins))) === 0n))) ? (clo0 | rbit) : ((al_eq(op, sym("adr-lbl-add")) &&
    (rbit > 0n) &&
    al_truthy(xavA64CloLblP(xavI2(ins))) &&
    (xavI3(ins) === 4n)) ? (clo0 | rbit) : clo0)), (
    (al_eq(op, sym("ldur-x")) &&
      (rbit > 0n) &&
      (xavI3(ins) === 4n) &&
      (!((al_at(st, 11n) & xavBit(xavI2(ins))) === 0n)) &&
      (((xavA64AllPtrMask(st) | al_at(st, 33n)) & xavBit(xavI2(ins))) === 0n))
      ? (clofn0 | rbit)
      : clofn0
  ), ((al_at(st, 22n) & keep) | (xavA64EligGen(ins, st, rbit, nconsts) & wmask))];
}

/** True when GPR `s` holds the value of x9 in environment word `e` (x9 itself or a Q copy among x0..x28). */
// local
/** @param {bigint} e @returns {boolean} */
function xavA64EnvX9P(e, s) {
  return (
    al_truthy(fixnump(s))
      ? (
        al_bool((s >= 0n)) &&
        (al_bool((s < 29n)) && (al_bool((s === 9n)) || al_bool((!((e & xavBit(s)) === 0n)))))
      )
      : null
  );
}

/**
 * Environment word (slot 30) after `ins` from `st` (`wmask` its GPR write mask, `nclofn` the post-step clofn-m): a
 * write that may change x9 empties Q and WR (`mov-rr x9, s` of a register outside Q restarts Q as {s}; a copy from x9
 * or a Q register keeps x9's value); a `mov-rr` copy of x9 or a Q register joins Q, any other write leaves it; the
 * code-word load `ldur-x d s 4` of a guarded closure is WR when `s` is x9 or in Q. WR stays a subset of clofn-m, so
 * a blr / br / rt_tail_guard closure transfer passes the very closure its code word came from as the environment;
 * EN survives exactly while x9 keeps its value.
 */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} wmask @param {bigint} nclofn @returns {bigint} */
function xavA64StepEnv(ins, st, wmask, nclofn) {
  const ew = al_at(st, 30n);
  if (((wmask & 1073741823n) === 0n)) {
    return (ew & (288230376151711744n | (536870911n | al_wrap(((nclofn & 536870911n) << 29n)))));
  } else {
    const op = head(ins);
    const en = (ew & 288230376151711744n);
    const q = (ew & 536870911n);
    const wr = ((ew >> 29n) & 536870911n);
    const keep = ((wmask ^ -1n) & 536870911n);
    const q1 = (q & keep);
    const wr1 = ((wr & keep) & nclofn);
    const mv = al_eq(op, sym("mov-rr"));
    const d = (pairp(tail(ins)) ? xavI1(ins) : -1n);
    const s = (((al_truthy(mv) || al_eq(op, sym("ldur-x"))) && pairp(tail(tail(ins)))) ? xavI2(ins) : -1n);
    const sX9 = xavA64EnvX9P(q, s);
    if ((!((wmask & 512n) === 0n))) {
      if ((al_truthy(mv) && al_equal(d, 9n) && al_truthy(sX9))) {
        return (en | (q | al_wrap(((wr & nclofn) << 29n))));
      } else if ((al_truthy(mv) && al_equal(d, 9n) && al_truthy(fixnump(s)) && (s >= 0n) && (s < 29n))) {
        return xavBit(s);
      } else {
        return 0n;
      }
    } else if ((al_truthy(mv) && al_truthy(sX9) && al_truthy(fixnump(d)) && (d >= 0n) && (d < 29n))) {
      return (en | ((q1 | xavBit(d)) | al_wrap((wr1 << 29n))));
    } else if ((al_eq(op, sym("ldur-x")) &&
      al_truthy(sX9) &&
      al_equal(xavI3(ins), 4n) &&
      al_truthy(fixnump(d)) &&
      (d >= 0n) &&
      (d < 29n))) {
      return (en | (q1 | al_wrap((((wr1 | xavBit(d)) & nclofn) << 29n))));
    } else {
      return (en | (q1 | al_wrap((wr1 << 29n))));
    }
  }
}

/** True when code-word register `r` holds the code word of a guarded closure bit-identical to x9 (env-w WR, slot 30). */
// local
/** @param {readonly unknown[]} st @returns {boolean} */
function xavA64EnvWrP(st, r) {
  return (
    al_truthy(fixnump(r))
      ? (
        al_bool((r >= 0n)) &&
        (al_bool((r < 29n)) && al_bool((!(((al_at(st, 30n) >> 29n) & xavBit(r)) === 0n))))
      )
      : null
  );
}

/** Step one non-branch AArch64 instruction (including `bl`/`blr`), returning `(values ok next-st err)`. */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {XaiStrSet} fnEntries @param {XaiStrSet} localLbls @param {boolean} strictP @param {string} fnName @param {bigint} idx @param {boolean} nextBrk @param {boolean} inPat @param {bigint} t2InB @param {readonly unknown[]} ctx @returns {[boolean, readonly unknown[], string]} */
function xavA64StepInst(ins, st, fnEntries, localLbls, strictP, fnName, idx, nextBrk, inPat, t2InB, ctx) {
  const op = head(ins);
  const wmask = xavA64GprWriteMask(ins);
  const w30 = (wmask & 1073741823n);
  const isCall = (al_eq(op, sym("bl")) || al_eq(op, sym("blr")));
  const nonstGpr = (
    al_bool((!(w30 === 0n))) &&
    (
      al_bool((!al_truthy(isCall))) &&
      al_bool((!(al_truthy((() => {
        switch (op) {
          case sym("stlxr-x"):
          case sym("stlxr-w"):
          case sym("stlxr-h"):
          case sym("stlxr-b"):
          case sym("casal-x"):
          case sym("casal-w"):
          case sym("casal-h"):
          case sym("casal-b"):
          case sym("swpal-x"):
          case sym("swpal-w"):
          case sym("swpal-h"):
          case sym("swpal-b"):
          case sym("ldaddal-x"):
          case sym("ldaddal-w"):
          case sym("ldaddal-h"):
          case sym("ldaddal-b"):
          case sym("ldsetal-x"):
          case sym("ldsetal-w"):
          case sym("ldclral-x"):
          case sym("ldclral-w"):
          case sym("stp-pre"):
          case sym("adr-str-x"):
          {
            return true;
          }
          default:
          {
            return null;
          }
        }
      })()))))
    )
  );
  const pureAlu = (
    al_truthy(nonstGpr)
      ? (() => {
        switch (op) {
          case sym("movn"):
          case sym("and-bm"):
          case sym("orr-bm"):
          case sym("eor-bm"):
          case sym("ubfm"):
          case sym("sbfm"):
          case sym("sub-i"):
          case sym("add-i12"):
          case sym("sub-i12"):
          case sym("adds-i"):
          case sym("subs-i"):
          case sym("neg-r"):
          case sym("mvn-r"):
          case sym("add-r"):
          case sym("sub-r"):
          case sym("orr-r"):
          case sym("eor-r"):
          case sym("and-r"):
          case sym("bic-r"):
          case sym("mul"):
          case sym("sdiv"):
          case sym("udiv"):
          {
            return true;
          }
          default:
          {
            return null;
          }
        }
      })()
      : null
  );
  const eSt = (
    al_truthy(nonstGpr)
      ? ""
      : xavA64CheckStore(ins, st, strictP, fnName, idx, inPat, al_at(ctx, 10n))
  );
  if ((!(al_equal(eSt, "")))) {
    return [null, st, eSt];
  } else {
    const [eRes, nhpRem] = (
  (((wmask & 470024192n) === 0n) && (!al_truthy(isCall)))
    ? ["", al_at(st, 10n)]
    : xavA64CheckReservedWrites(ins, st, wmask, strictP, fnName, idx)
);
    const ePol = ((!(al_equal(eRes, ""))) ? eRes : (al_truthy(pureAlu) ? "" : xavA64InstPolicyErr(ins, st, fnEntries, localLbls, strictP, fnName, idx, t2InB, ctx)));
    if ((!(al_equal(ePol, "")))) {
      return [null, st, ePol];
    } else {
      const [okf, nsp, nfr, nfps, nfpo, ef] = (
  (((wmask & 1610612736n) === 0n) &&
    (!(al_eq(op, sym("stp-pre")) || al_eq(op, sym("ldp-post")) || al_truthy(isCall))) &&
    (!(pairp(tail(ins)) && al_equal(xavI1(ins), 31n))))
    ? [true, al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), al_at(st, 3n), ""]
    : xavA64StepFrame(ins, st, wmask, fnName, idx, nextBrk)
);
      if ((!al_truthy(okf))) {
        return [null, st, ef];
      } else {
        const [ndirty0, nsaves0] = (
  (al_truthy(nonstGpr) && ((wmask & 66584576n) === 0n))
    ? [al_at(st, 4n), al_at(st, 5n)]
    : xavA64StepCs(ins, st, wmask)
);
        const [ndirty, nsaves1] = ((!(w30 === 0n)) ? [ndirty0, nsaves0] : xavA64StepCsFp(ins, st, ndirty0, nsaves0));
        const nsaves = ((al_truthy(al_at(st, 2n)) && (!al_truthy(nfps))) ? new Map() : nsaves1);
        const [nub, num] = (
  (((wmask & 2147483647n) === 0n) ||
    ((al_at(st, 7n) === 0n) &&
      al_truthy((() => {
        switch (op) {
          case sym("mov-rr"):
          case sym("movn"):
          case sym("movk"):
          case sym("add-i"):
          case sym("sub-i"):
          case sym("add-i12"):
          case sym("sub-i12"):
          case sym("adds-i"):
          case sym("subs-i"):
          case sym("orr-bm"):
          case sym("eor-bm"):
          case sym("sbfm"):
          case sym("neg-r"):
          case sym("mvn-r"):
          case sym("add-r"):
          case sym("sub-r"):
          case sym("orr-r"):
          case sym("eor-r"):
          case sym("and-r"):
          case sym("bic-r"):
          case sym("mul"):
          case sym("sdiv"):
          case sym("udiv"):
          case sym("csel"):
          case sym("ldur-x"):
          case sym("ldr-x"):
          case sym("ldp-off"):
          case sym("adr-lbl"):
          case sym("adr-lbl-add"):
          {
            return true;
          }
          default:
          {
            return null;
          }
        }
      })())))
    ? [al_at(st, 6n), al_at(st, 7n)]
    : xavA64StepUbnds(ins, al_at(st, 6n), al_at(st, 7n), wmask)
);
        const [ntc, nstk, nunk, nctop, nccand, ncrec] = (
  ((nsp === al_at(st, 0n)) &&
    al_eq(nfr, al_at(st, 1n)) &&
    (nfpo === al_at(st, 3n)) &&
    (((wmask & 2147483647n) === 0n) ||
      ((al_len(al_at(st, 14n)) === 0n) &&
        (al_len(al_at(st, 15n)) === 0n) &&
        (al_at(st, 16n) === 0n) &&
        (al_at(st, 17n) === 0n) &&
        (al_at(st, 18n) === 0n) &&
        (al_at(st, 19n) === 0n) &&
        al_truthy((() => {
          switch (op) {
            case sym("movz"):
            case sym("movn"):
            case sym("cset"):
            case sym("movk"):
            case sym("and-bm"):
            case sym("orr-bm"):
            case sym("eor-bm"):
            case sym("ubfm"):
            case sym("sbfm"):
            case sym("neg-r"):
            case sym("mvn-r"):
            case sym("mul"):
            case sym("sdiv"):
            case sym("udiv"):
            case sym("adr-lbl"):
            case sym("adr-lbl-add"):
            {
              return true;
            }
            default:
            {
              return null;
            }
          }
        })()))))
    ? [al_at(st, 14n), al_at(st, 15n), al_at(st, 16n), al_at(st, 17n), al_at(st, 18n), al_at(st, 19n)]
    : xavA64StepPtrs(ins, st, wmask, nfr, nsp, nfpo, t2InB)
);
        const nconsts0 = (
          (((wmask & 2147483647n) === 0n) ||
            ((al_len(al_at(st, 13n)) === 0n) &&
              (!(al_eq(op, sym("movz")) ||
                al_eq(op, sym("movn")) ||
                al_eq(op, sym("adr-lbl")) ||
                al_eq(op, sym("adr-lbl-add"))))))
            ? al_at(st, 13n)
            : xavA64StepConsts(ins, al_at(st, 13n), wmask, fnEntries, strictP, fnName, al_bool((al_at(al_at(ctx, 9n), 7n)).has(fnName)), al_at(al_at(ctx, 9n), 9n))
        );
        const nconsts1 = ((!nconsts0.has(101n)) ? nconsts0 : xavA64InvalDiscConsts(nconsts0, ins, st, wmask, nsp));
        const hwm = xavA64HpWmask(ins, wmask);
        const nhpPre = xavA64StepHpPre(ins, al_at(st, 8n), al_at(st, 13n), al_at(st, 6n), al_at(st, 7n), hwm);
        const keep = (wmask ^ 2147483647n);
        const hpCand = ((!((hwm & (xavBit(27n) | xavBit(26n))) === 0n)) ? 0n : (al_at(st, 9n) & keep));
        const f0 = (al_at(st, 20n) & (
          (al_truthy(isCall) ||
            ((al_eq(op, sym("str-x")) ||
                al_eq(op, sym("stur-x")) ||
                al_eq(op, sym("stp-off")) ||
                al_eq(op, sym("stp-pre"))) &&
              al_truthy(xavA64TopStoreP(ins, st))))
            ? (9n ^ 67108863n)
            : (1n ^ 67108863n)
        ));
        const f0b = ((al_eq(op, sym("bl")) && al_equal(xavI1(ins), "rt_alloc")) ? (f0 | 1n) : f0);
        const f1 = (
          al_truthy(xavA64MvFlagsActiveP(op, ins, f0b, isCall, ctx))
            ? xavA64StepMvFlags(ins, st, f0b, wmask, al_at(ctx, 4n), al_at(ctx, 2n))
            : f0b
        );
        const ncd = (al_truthy(isCall) ? xavA64StepCd(ins, st, wmask, al_at(ctx, 1n)) : (((al_at(st, 33n) === 0n) || ((wmask & 2147483647n) === 0n)) ? al_at(st, 33n) : xavA64StepCd(ins, st, wmask, al_at(ctx, 1n))));
        const nus = (((al_at(st, 32n) === null) && (nsp === al_at(st, 0n))) ? null : xavA64StepUs(ins, st, nsp));
        const [cloM, clofnM, nelig] = (((wmask & 2147483647n) === 0n) ? [al_at(st, 11n), al_at(st, 12n), al_at(st, 22n)] : (al_truthy(pureAlu) ? [(al_at(st, 11n) & keep), (al_at(st, 12n) & keep), (al_at(st, 22n) & keep)] : xavA64StepClo(ins, st, wmask, nconsts1)));
        const csa = (al_truthy(isCall) ? xavA64CallSaPack(ins, st, ctx) : 0n);
        const [neslots, ntcf] = (
  (al_truthy(nonstGpr) && (nsp === al_at(st, 0n)))
    ? [al_at(st, 23n), al_at(st, 24n)]
    : xavA64StepWords(ins, st, nsp, csa, al_at(al_at(ctx, 9n), 8n))
);
        const [f2, nx9s] = (
  ((al_at(st, 21n) >= 0n) && ((wmask & 512n) === 0n) && (!(al_eq(op, sym("stp-pre")))))
    ? [f1, al_at(st, 21n)]
    : xavA64StepX9Save(ins, st, wmask, nsp, f1)
);
        const f2b = (
          al_truthy(isCall)
            ? ((f2 & (33554432n ^ 67108863n)) | ((!((csa & 2199023255552n) === 0n)) ? 33554432n : 0n))
            : f2
        );
        const nconsts = (() => {
          const nc1 = (
            ((!al_truthy(nonstGpr)) && nconsts1.has(4000n))
              ? xavA64ConstsSlotInval(nconsts1, ins, st)
              : nconsts1
          );
          switch (op) {
            case sym("bl"):
            case sym("csel"):
            case sym("cset"):
            case sym("stur-x"):
            case sym("str-x"):
            case sym("stp-off"):
            case sym("ldur-x"):
            case sym("ldr-x"):
            case sym("ldp-off"):
            case sym("adr-lbl-add"):
            {
              return xavA64StepConstsExtra(op, ins, st, ctx, csa, nc1, idx);
            }
            default:
            {
              return nc1;
            }
          }
        })();
        const saZero = (
          al_bool((al_at(st, 25n) === 0n)) &&
          (al_bool((csa === 0n)) && al_bool((al_at(st, 28n) === 0n)))
        );
        const lw = (
          (al_truthy(saZero) &&
            (!al_truthy(pureAlu)) &&
            (!(al_eq(op, sym("mov-rr")))) &&
            (!(al_eq(op, sym("add-i")))))
            ? xavA64LoadWidth(op)
            : 0n
        );
        const nsa = ((w30 === 0n) ? al_at(st, 25n) : ((al_truthy(saZero) &&
          (lw === 0n) &&
          (!(al_eq(op, sym("adr-lbl")))) &&
          (!(al_eq(op, sym("adr-lbl-add"))))) ? 0n : xavA64StepSa(ins, st, wmask, csa, (
          (al_eq(op, sym("ldr-rb")) ||
            al_eq(op, sym("ldr-rx")) ||
            al_eq(op, sym("ldr-rw")) ||
            al_eq(op, sym("ldr-rh")))
            ? xavA64RoLoadOkP(ins, al_map_get_or(al_at(st, 13n), xavI2(ins), 0n), al_at(st, 6n), al_at(st, 7n))
            : null
        ))));
        const nfsa = ((al_truthy(saZero) && ((!(w30 === 0n)) || (lw === 0n))) ? 0n : xavA64StepFsa(ins, st, csa));
        const nst0 = xavA64MkSt(nsp, nfr, nfps, nfpo, ndirty, nsaves, nub, num, nhpPre, hpCand, nhpRem, cloM, clofnM, nconsts, ntc, nstk, nunk, nctop, nccand, ncrec, f2b, nx9s, ((ncd === 0n) ? nelig : (nelig & (ncd ^ 2147483647n))), neslots, ntcf, nsa, al_at(st, 26n), (
          ((al_at(st, 27n) === 0n) && (!(al_eq(op, sym("ldr-x")))) && (!(al_eq(op, sym("ldur-x")))))
            ? 0n
            : xavA64StepFtop(ins, st, wmask)
        ), nfsa, (
          ((al_at(st, 29n) === 0n) && (!(al_eq(op, sym("ldr-x")))) && (!(al_eq(op, sym("ldur-x")))))
            ? 0n
            : xavA64StepFuel(ins, st, wmask)
        ), (
          ((al_at(st, 30n) === 0n) && (!(al_eq(op, sym("mov-rr")))) && (!(al_eq(op, sym("ldur-x")))))
            ? 0n
            : xavA64StepEnv(ins, st, wmask, clofnM)
        ), al_at(st, 31n), nus, ncd);
        return [true, (
          ((al_at(st, 31n) === 0n) &&
            ((al_truthy(nonstGpr) &&
                ((al_len(al_at(st, 23n)) === 0n) || (!(al_eq(op, sym("ldr-x")) || al_eq(op, sym("ldur-x")))))) ||
              (!(al_truthy(isCall) ||
                al_eq(op, sym("str-x")) ||
                al_eq(op, sym("stur-x")) ||
                al_eq(op, sym("stp-off")) ||
                al_eq(op, sym("stp-pre")) ||
                ((al_eq(op, sym("ldr-x")) || al_eq(op, sym("ldur-x"))) && (al_len(al_at(st, 23n)) > 0n))))))
            ? nst0
            : xavA64StepPost(ins, st, nst0, al_at(ctx, 7n))
        ), ""];
      }
    }
  }
}

/** Return true when AArch64 opcode `op` terminates a basic block. */
// local
/** @returns {boolean} */
function xavA64TermOpP(op) {
  switch (op) {
    case sym("b"):
    case sym("br"):
    case sym("ret"):
    case sym("bcond"):
    case sym("cbz"):
    case sym("cbnz"):
    case sym("tbz"):
    case sym("tbnz"):
    case sym("brk"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Build `(imap bmap l2b local-lbls)` for one AArch64 function's instruction list. */
// local
/** @param {readonly unknown[]} insts @param {bigint} idx @param {bigint} curS @param {bigint} nb @param {boolean} prevTerm @param {readonly unknown[]} blksRev @param {XaiStrIntMap} l2b @param {XaiStrSet} llbls @returns {readonly unknown[]} */
function xavA64IndexLoop(insts, idx, curS, nb, prevTerm, blksRev, l2b, llbls) {
  if ((insts === null)) {
    const b2 = ((idx > curS) ? cons(cons(curS, idx), blksRev) : blksRev);
    return [reverse(b2), l2b, llbls];
  } else {
    const ins = head(insts);
    const op = (pairp(ins) ? head(ins) : null);
    const isLbl = al_eq(op, sym("lbl"));
    const split = ((idx > curS) ? (al_truthy(isLbl) ? isLbl : prevTerm) : null);
    const blks1 = (al_truthy(split) ? cons(cons(curS, idx), blksRev) : blksRev);
    const ns = (al_truthy(split) ? idx : curS);
    const nb1 = (al_truthy(split) ? al_wrap((nb + 1n)) : nb);
    const lk = (al_truthy(isLbl) ? xavLblKey(xavI1(ins)) : null);
    const l2b1 = (al_truthy(isLbl) ? mapPut(l2b, lk, nb1) : l2b);
    const ll1 = (al_truthy(isLbl) ? mapPut(llbls, lk, true) : llbls);
    return xavA64IndexLoop(tail(insts), al_wrap((idx + 1n)), ns, nb1, xavA64TermOpP(op), blks1, l2b1, ll1);
  }
}

/** Validate all instructions in `imap` linearly (opcode legality, operand bounds, `brk`, `--strict-unpriv`, `--allow-priv-isa`). */
// local
/** @param {readonly unknown[]} imap @param {bigint} i @param {bigint} n @param {boolean} prevTrapBl @param {string} fnName @param {boolean} strictP @param {boolean} allowPriv @returns {string} */
function xavA64PrecheckLoopOpts(imap, i, n, prevTrapBl, fnName, strictP, allowPriv) {
  if ((i >= n)) {
    return "";
  } else {
    const ins = al_at(imap, i);
    const e = xavA64CheckInstOp(ins, fnName, i, prevTrapBl, strictP, allowPriv);
    if ((!(al_equal(e, "")))) {
      return e;
    } else {
      const isTrapBl = (pairp(ins) ? (al_eq(head(ins), sym("bl")) ? xavA64TrapLblP(xavI1(ins)) : null) : null);
      return xavA64PrecheckLoopOpts(imap, al_wrap((i + 1n)), n, isTrapBl, fnName, strictP, allowPriv);
    }
  }
}

/** Validate all instructions in `imap` linearly with `--allow-priv-isa` disabled (interprocedural CFG builder entrypoint). */
// local
/** @param {readonly unknown[]} imap @param {bigint} i @param {bigint} n @param {boolean} prevTrapBl @param {string} fnName @param {boolean} strictP @returns {string} */
function xavA64PrecheckLoop(imap, i, n, prevTrapBl, fnName, strictP) {
  return xavA64PrecheckLoopOpts(imap, i, n, prevTrapBl, fnName, strictP, null);
}

/** Clone an AArch64 34-slot abstract state vector for an edge refinement. */
// local
/** @param {readonly unknown[]} st @returns {readonly unknown[]} */
function xavA64StClone(st) {
  return [
    al_at(st, 0n),
    al_at(st, 1n),
    al_at(st, 2n),
    al_at(st, 3n),
    al_at(st, 4n),
    al_at(st, 5n),
    al_at(st, 6n),
    al_at(st, 7n),
    al_at(st, 8n),
    al_at(st, 9n),
    al_at(st, 10n),
    al_at(st, 11n),
    al_at(st, 12n),
    al_at(st, 13n),
    al_at(st, 14n),
    al_at(st, 15n),
    al_at(st, 16n),
    al_at(st, 17n),
    al_at(st, 18n),
    al_at(st, 19n),
    al_at(st, 20n),
    al_at(st, 21n),
    al_at(st, 22n),
    al_at(st, 23n),
    al_at(st, 24n),
    al_at(st, 25n),
    al_at(st, 26n),
    al_at(st, 27n),
    al_at(st, 28n),
    al_at(st, 29n),
    al_at(st, 30n),
    al_at(st, 31n),
    al_at(st, 32n),
    al_at(st, 33n)
  ];
}

/** Apply `(r < u)` to `st`, also tightening `sr` to `u - c` when `imap[i0 - 2]` is `(add-i r sr c)` on non-wrapping `sr`. */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} imap @param {bigint} s @param {bigint} i0 @param {bigint} r @param {bigint} u @returns {readonly unknown[]} */
function xavA64StWithUbndAdd(st, imap, s, i0, r, u) {
  const st1 = xavA64StWithUbnd(st, r, u);
  if ((i0 < al_wrap((s + 2n)))) {
    return st1;
  } else {
    const p2 = al_at(imap, al_wrap((i0 - 2n)));
    if ((al_eq(head(p2), sym("add-i")) &&
      al_equal(xavI1(p2), r) &&
      al_truthy(fixnump(xavI2(p2))) &&
      (xavI2(p2) >= 0n) &&
      (xavI2(p2) < 30n) &&
      (!(xavI2(p2) === r)) &&
      al_truthy(fixnump(xavI3(p2))) &&
      (xavI3(p2) >= 1n) &&
      (xavI3(p2) < u) &&
      (!((al_at(st, 7n) & xavBit(xavI2(p2))) === 0n)))) {
      return xavA64StWithUbnd(st1, xavI2(p2), al_wrap((u - xavI3(p2))));
    } else {
      return st1;
    }
  }
}

/** Apply an unsigned upper-bound refinement `(r < u)` onto an AArch64 abstract state. */
// local
/** @param {readonly unknown[]} st @param {bigint} r @param {bigint} u @returns {readonly unknown[]} */
function xavA64StWithUbnd(st, r, u) {
  const [nu, nm] = xavA64UbndTighten(al_at(st, 6n), al_at(st, 7n), r, u);
  return mapPut(mapPut(xavA64StClone(st), 6n, nu), 7n, nm);
}

/**
 * `st` with the static-label taint (both `sa-m` halves) of `r` dropped: used only on edges that prove `r` equals a
 * small constant (`cbz` taken, `cmp-i r k` + `eq` taken / `ne` fallthrough), never on range bounds, since a value in
 * `[0, 4096)` may still carry bits of a label address (e.g. its low 12 bits).
 */
// local
/** @param {readonly unknown[]} st @param {bigint} r @returns {readonly unknown[]} */
function xavA64StDropSa(st, r) {
  const sa = al_at(st, 25n);
  if (((!(sa === 0n)) &&
    (r >= 0n) &&
    (r < 30n) &&
    (!((((sa & 1073741823n) | (sa >> 30n)) & xavBit(r)) === 0n)))) {
    const k = (xavBit(r) ^ 1073741823n);
    return mapPut(xavA64StClone(st), 25n, ((sa & k) | al_wrap((((sa >> 30n) & k) << 30n))));
  } else {
    return st;
  }
}

/** Set bit `bit` on slot `slot` of an AArch64 abstract state (for `hp-cand`, `clo-m`, `flags` edge refinements). */
// local
/** @param {readonly unknown[]} st @param {bigint} slot @param {bigint} bit @returns {readonly unknown[]} */
function xavA64StSetBit(st, slot, bit) {
  const nv = xavA64StClone(st);
  return mapPut(nv, slot, (al_at(st, slot) | bit));
}

/** Promote `r` to verified catch-record `crec-m` (clearing `unk-m` and `ccand-m` bits) on a proven `< x28+63392` edge. */
// local
/** @param {readonly unknown[]} st @param {bigint} r @returns {readonly unknown[]} */
function xavA64StPromoteCrec(st, r) {
  const b = xavBit(r);
  const clr = (b ^ 2147483647n);
  const nv = xavA64StClone(st);
  return mapPut(mapPut(mapPut(nv, 16n, (al_at(st, 16n) & clr)), 18n, (al_at(st, 18n) & clr)), 19n, (al_at(st, 19n) | b));
}

/** Record a proven nursery limit check (`r <= x26`): set `hp-cand` bit and lift `hp-rem` if `hp-pre[r] > 0`. */
// local
/** @param {readonly unknown[]} st @param {bigint} r @returns {readonly unknown[]} */
function xavA64StProveHp(st, r) {
  const nv = xavA64StSetBit(st, 9n, xavBit(r));
  const d = al_map_get_or(al_at(st, 8n), r, 0n);
  if ((d > al_at(st, 10n))) {
    return mapPut(nv, 10n, d);
  } else {
    return nv;
  }
}

/** Compute taken and fallthrough refined states for a conditional branch ending block `[s, e)`. */
// local
/** @param {readonly unknown[]} imap @param {bigint} s @param {bigint} e @param {readonly unknown[]} st @returns {[readonly unknown[], readonly unknown[]]} */
function xavA64RefineBranch(imap, s, e, st) {
  const i0 = al_wrap((e - 1n));
  const ins0 = al_at(imap, i0);
  const op0 = head(ins0);
  if (al_eq(op0, sym("cbz"))) {
    const r = xavI1(ins0);
    const stT0 = xavA64StDropSa(xavA64StWithUbnd(st, r, 1n), r);
    const stT = (
      ((r < 31n) && (!((al_at(st, 27n) & xavBit(r)) === 0n)))
        ? mapPut(stT0, 20n, (al_at(stT0, 20n) | 8n))
        : stT0
    );
    const isCatch = (al_bool((r === 9n)) && al_bool((!((al_at(st, 17n) & xavBit(9n)) === 0n))));
    const stF0 = (al_truthy(isCatch) ? xavA64StSetBit(st, 20n, 2n) : st);
    const wr = (
      ((r === 0n) &&
        (i0 >= al_wrap((s + 2n))) &&
        al_eq(head(al_at(imap, al_wrap((i0 - 1n)))), sym("bl")))
        ? xavA64SaBlWrReg(xavI1(al_at(imap, al_wrap((i0 - 1n)))), imap, s, al_wrap((i0 - 1n)))
        : 31n
    );
    const stF1 = ((wr < 31n) ? xavA64StDropSa(stF0, wr) : stF0);
    const stF = (
      ((al_at(st, 13n)).has(5030n) && (al_at(st, 13n)).has(al_wrap((5000n + r))))
        ? (() => {
          const pv = ((al_at(st, 13n)).get(al_wrap((5000n + r))) ?? null);
          return xavA64StWithUbnd(stF1, ((pv >> 12n) & 31n), (pv & 4095n));
        })()
        : stF1
    );
    return [stT, stF];
  } else if (al_eq(op0, sym("bcond"))) {
    const cc = xavI1(ins0);
    if ((i0 < al_wrap((s + 1n)))) {
      return [st, st];
    } else {
      const ins1 = al_at(imap, al_wrap((i0 - 1n)));
      const op1 = head(ins1);
      if ((al_eq(op1, sym("cmp-i")) && (xavI1(ins1) < 31n))) {
        const r = xavI1(ins1);
        const k = xavI2(ins1);
        const cloSrc = (
          ((k === 4n) && (i0 >= al_wrap((s + 2n))))
            ? (() => {
              const ins2 = al_at(imap, al_wrap((i0 - 2n)));
              if ((al_eq(head(ins2), sym("and-bm")) &&
                (xavI1(ins2) === r) &&
                (xavI2(ins2) < 31n) &&
                (!(xavI2(ins2) === r)) &&
                (xavI3(ins2) === 0n) &&
                (xavI4(ins2) === 2n) &&
                al_truthy(xavA64EligRegP(xavI2(ins2), al_at(st, 22n))))) {
                return xavI2(ins2);
              } else {
                return -1n;
              }
            })()
            : -1n
        );
        if (((al_equal(cc, "cs") || al_equal(cc, "hs") || al_equal(cc, "ae")) && (k >= 1n))) {
          return [st, xavA64StWithUbndAdd(st, imap, s, i0, r, k)];
        } else if ((al_equal(cc, "hi") || al_equal(cc, "a"))) {
          return [st, xavA64StWithUbndAdd(st, imap, s, i0, r, al_wrap((k + 1n)))];
        } else if (((al_equal(cc, "cc") || al_equal(cc, "lo") || al_equal(cc, "b")) && (k >= 1n))) {
          return [xavA64StWithUbndAdd(st, imap, s, i0, r, k), st];
        } else if ((al_equal(cc, "ls") || al_equal(cc, "be"))) {
          return [xavA64StWithUbndAdd(st, imap, s, i0, r, al_wrap((k + 1n))), st];
        } else if ((al_equal(cc, "eq") || al_equal(cc, "e"))) {
          const stT1 = (
            ((k >= 0n) && (k < 4096n))
              ? xavA64StDropSlotFromLd(
                xavA64StDropSa(xavA64StWithUbnd(st, r, al_wrap((k + 1n))), r),
                imap,
                al_wrap((i0 - 2n)),
                r,
                true
              )
              : xavA64StWithUbnd(st, r, al_wrap((k + 1n)))
          );
          return [((cloSrc >= 0n) ? xavA64StSetBit(stT1, 11n, xavBit(cloSrc)) : stT1), st];
        } else if (al_equal(cc, "ne")) {
          const stF0 = (
            ((k >= 0n) && (k < 4096n))
              ? xavA64StDropSlotFromLd(
                xavA64StDropSa(xavA64StWithUbnd(st, r, al_wrap((k + 1n))), r),
                imap,
                al_wrap((i0 - 2n)),
                r,
                true
              )
              : xavA64StWithUbnd(st, r, al_wrap((k + 1n)))
          );
          return [st, ((cloSrc >= 0n) ? xavA64StSetBit(stF0, 11n, xavBit(cloSrc)) : stF0)];
        } else {
          return [st, st];
        }
      } else if ((al_eq(op1, sym("cmp-r")) &&
        (xavI2(ins1) === 26n) &&
        (xavI1(ins1) < 31n) &&
        (al_at(st, 8n)).has(xavI1(ins1)))) {
        const r = xavI1(ins1);
        if ((al_equal(cc, "hi") || al_equal(cc, "a"))) {
          return [st, xavA64StProveHp(st, r)];
        } else if ((al_equal(cc, "ls") || al_equal(cc, "be"))) {
          return [xavA64StProveHp(st, r), st];
        } else {
          return [st, st];
        }
      } else if ((al_eq(op1, sym("cmp-r")) &&
        (xavI1(ins1) < 31n) &&
        (!((al_at(st, 18n) & xavBit(xavI1(ins1))) === 0n)) &&
        (al_at(st, 14n)).has(xavI2(ins1)) &&
        (((al_at(st, 14n)).get(xavI2(ins1)) ?? null) === 63392n))) {
        const r = xavI1(ins1);
        if ((al_equal(cc, "cs") || al_equal(cc, "hs") || al_equal(cc, "ae"))) {
          return [st, xavA64StPromoteCrec(st, r)];
        } else if ((al_equal(cc, "cc") || al_equal(cc, "lo") || al_equal(cc, "b"))) {
          return [xavA64StPromoteCrec(st, r), st];
        } else {
          return [st, st];
        }
      } else if ((al_eq(op1, sym("cmp-r")) &&
        (xavI1(ins1) < 31n) &&
        (xavI2(ins1) < 31n) &&
        (al_at(st, 13n)).has(xavI2(ins1)))) {
        const r = xavI1(ins1);
        const k = ((al_at(st, 13n)).get(xavI2(ins1)) ?? null);
        if (((k <= 0n) || (k > 1073741824n))) {
          return [st, st];
        } else if ((al_equal(cc, "hi") || al_equal(cc, "a"))) {
          return [st, xavA64StWithUbnd(st, r, al_wrap((k + 1n)))];
        } else if ((al_equal(cc, "ls") || al_equal(cc, "be"))) {
          return [xavA64StWithUbnd(st, r, al_wrap((k + 1n))), st];
        } else if ((al_equal(cc, "cs") || al_equal(cc, "hs") || al_equal(cc, "ae"))) {
          return [st, xavA64StWithUbnd(st, r, k)];
        } else if ((al_equal(cc, "cc") || al_equal(cc, "lo") || al_equal(cc, "b"))) {
          return [xavA64StWithUbnd(st, r, k), st];
        } else {
          return [st, st];
        }
      } else {
        return [st, st];
      }
    }
  } else {
    return [st, st];
  }
}

/**
 * Match a jump-table dispatch ending at `(br dst)` (`adr-lbl base xjtbl_*` -> `ldr-rx dst base idx 1` -> `br dst`),
 * returning `(values t jtbl-lbl idx-reg)` or `(values nil nil -1)`.
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} s @param {bigint} i0 @param {bigint} dst @returns {[boolean, string, bigint]} */
function xavA64MatchJtblBr(imap, s, i0, dst) {
  if ((i0 < al_wrap((s + 2n)))) {
    return [null, "", -1n];
  } else {
    const ld = al_at(imap, al_wrap((i0 - 1n)));
    const ad = al_at(imap, al_wrap((i0 - 2n)));
    if ((al_eq(head(ld), sym("ldr-rx")) &&
      (xavI1(ld) === dst) &&
      (xavI4(ld) === 1n) &&
      (xavI3(ld) < 31n) &&
      (!(xavI2(ld) === xavI3(ld))) &&
      al_eq(head(ad), sym("adr-lbl")) &&
      (xavI1(ad) === xavI2(ld)) &&
      stringp(xavI2(ad)) &&
      al_truthy(xavStrStartsWithP(xavI2(ad), "xjtbl_")))) {
      return [true, xavI2(ad), xavI3(ld)];
    } else {
      return [null, "", -1n];
    }
  }
}

/** Resolve every slot target in a jump-table manifest to its local block index, rejecting any non-local/undefined slot. */
// local
/** @param {readonly unknown[]} slots @param {XaiStrIntMap} l2b @param {readonly unknown[]} st @param {string} tlbl @param {string} fnName @param {bigint} idx @param {readonly unknown[]} acc @returns {[boolean, readonly unknown[], string]} */
function xavA64JtblTargets(slots, l2b, st, tlbl, fnName, idx, acc) {
  if ((slots === null)) {
    return [true, acc, ""];
  } else {
    const t0 = head(slots);
    const tk = xavLblKey(t0);
    if ((!l2b.has(tk))) {
      return [null, null, (fnName + "@" + al_str(idx) + ": jump-table " + tlbl + " target " + al_str(t0) + " is not a local label")];
    } else {
      return xavA64JtblTargets(tail(slots), l2b, st, tlbl, fnName, idx, cons(cons((l2b.get(tk) ?? null), st), acc));
    }
  }
}

/**
 * True when `[k, k + 6)` inside `[s, lim)` is the exact compiler catch-enter sequence installing record R with handler
 * L: `(stp-off P 29 R 0) (mov-rr T 31) (str-x T R 16) (adr-lbl T L) (str-x T R 24) (str-x R 28 208)`, so the record
 * holds the current x29 and sp and the unwinder lands at a block verified with exactly that frame.
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} s @param {bigint} lim @param {bigint} k @returns {boolean} */
function xavA64CatchEnterAtP(imap, s, lim, k) {
  return (
    (k >= s)
      ? (
        (al_wrap((k + 5n)) < lim)
          ? (() => {
            const i0 = al_at(imap, k);
            const i1 = al_at(imap, al_wrap((k + 1n)));
            const i3 = al_at(imap, al_wrap((k + 3n)));
            return (
              al_eq(head(i0), sym("stp-off"))
                ? (
                  (xavI2(i0) === 29n)
                    ? (
                      (xavI4(i0) === 0n)
                        ? (
                          (xavI3(i0) < 31n)
                            ? (
                              al_eq(head(i1), sym("mov-rr"))
                                ? (
                                  (xavI2(i1) === 31n)
                                    ? (
                                      (xavI1(i1) < 31n)
                                        ? (
                                          (!(xavI1(i1) === xavI3(i0)))
                                            ? (() => {
                                              const r = xavI3(i0);
                                              const tt = xavI1(i1);
                                              return (
                                                al_equal(al_at(imap, al_wrap((k + 2n))), [sym("str-x"), tt, r, 16n])
                                                  ? (
                                                    al_eq(head(i3), sym("adr-lbl"))
                                                      ? (
                                                        (nth(1n, i3) === tt)
                                                          ? (
                                                            al_truthy(xavA64LocalLblP(nth(2n, i3)))
                                                              ? (
                                                                al_equal(al_at(imap, al_wrap((k + 4n))), [sym("str-x"), tt, r, 24n]) &&
                                                                al_equal(al_at(imap, al_wrap((k + 5n))), [sym("str-x"), r, 28n, 208n])
                                                              )
                                                              : null
                                                          )
                                                          : null
                                                      )
                                                      : null
                                                  )
                                                  : null
                                              );
                                            })()
                                            : null
                                        )
                                        : null
                                    )
                                    : null
                                )
                                : null
                            )
                            : null
                        )
                        : null
                    )
                    : null
                )
                : null
            );
          })()
          : null
      )
      : null
  );
}

/**
 * True when `[k, k + 5)` inside `[s, lim)` is the 5-instruction paired catch-enter sequence:
 * `(stp-off P 29 R 0) (mov-rr T1 31) (adr-lbl T2 L) (stp-off T1 T2 R 2) (str-x R 28 208)`.
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} s @param {bigint} lim @param {bigint} k @returns {boolean} */
function xavA64CatchEnter5AtP(imap, s, lim, k) {
  return (
    (k >= s)
      ? (
        (al_wrap((k + 4n)) < lim)
          ? (() => {
            const i0 = al_at(imap, k);
            const i1 = al_at(imap, al_wrap((k + 1n)));
            const i2 = al_at(imap, al_wrap((k + 2n)));
            return (
              al_eq(head(i0), sym("stp-off"))
                ? (
                  (xavI2(i0) === 29n)
                    ? (
                      (xavI4(i0) === 0n)
                        ? (
                          (xavI3(i0) < 31n)
                            ? (
                              al_eq(head(i1), sym("mov-rr"))
                                ? (
                                  (xavI2(i1) === 31n)
                                    ? (
                                      (xavI1(i1) < 31n)
                                        ? (
                                          (!(xavI1(i1) === xavI3(i0)))
                                            ? (
                                              al_eq(head(i2), sym("adr-lbl"))
                                                ? (
                                                  (xavI1(i2) < 31n)
                                                    ? (
                                                      (!(xavI1(i2) === xavI3(i0)))
                                                        ? (
                                                          (!(xavI1(i2) === xavI1(i1)))
                                                            ? (
                                                              al_truthy(xavA64LocalLblP(nth(2n, i2)))
                                                                ? (() => {
                                                                  const r = xavI3(i0);
                                                                  const t1 = xavI1(i1);
                                                                  const t2 = xavI1(i2);
                                                                  return (
                                                                    al_equal(al_at(imap, al_wrap((k + 3n))), [sym("stp-off"), t1, t2, r, 2n]) &&
                                                                    al_equal(al_at(imap, al_wrap((k + 4n))), [sym("str-x"), r, 28n, 208n])
                                                                  );
                                                                })()
                                                                : null
                                                            )
                                                            : null
                                                        )
                                                        : null
                                                    )
                                                    : null
                                                )
                                                : null
                                            )
                                            : null
                                        )
                                        : null
                                    )
                                    : null
                                )
                                : null
                            )
                            : null
                        )
                        : null
                    )
                    : null
                )
                : null
            );
          })()
          : null
      )
      : null
  );
}

/** Return the start of the 6- or 5-instruction catch-enter sequence that store instruction `i` belongs to, or -1. */
// local
/** @param {readonly unknown[]} imap @param {bigint} s @param {bigint} lim @param {bigint} i @returns {bigint} */
function xavA64CatchEnterK(imap, s, lim, i) {
  const op = head(al_at(imap, i));
  if ((!(al_eq(op, sym("str-x")) || al_eq(op, sym("stp-off"))))) {
    return -1n;
  } else if (al_truthy(xavA64CatchEnterAtP(imap, s, lim, i))) {
    return i;
  } else if (al_truthy(xavA64CatchEnterAtP(imap, s, lim, al_wrap((i - 2n))))) {
    return al_wrap((i - 2n));
  } else if (al_truthy(xavA64CatchEnterAtP(imap, s, lim, al_wrap((i - 4n))))) {
    return al_wrap((i - 4n));
  } else if (al_truthy(xavA64CatchEnterAtP(imap, s, lim, al_wrap((i - 5n))))) {
    return al_wrap((i - 5n));
  } else if (al_truthy(xavA64CatchEnter5AtP(imap, s, lim, i))) {
    return i;
  } else if (al_truthy(xavA64CatchEnter5AtP(imap, s, lim, al_wrap((i - 3n))))) {
    return al_wrap((i - 3n));
  } else if (al_truthy(xavA64CatchEnter5AtP(imap, s, lim, al_wrap((i - 4n))))) {
    return al_wrap((i - 4n));
  } else {
    return -1n;
  }
}

/**
 * True when store `i` is the compiler's catch-record pop `(ldr-x R 28 208) (ldr-x R R 0) (str-x R 28 208)`: it
 * reinstalls the link word of the current catch top.
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} s @param {bigint} i @returns {boolean} */
function xavA64CatchPopAtP(imap, s, i) {
  const ins = al_at(imap, i);
  return (
    (i >= al_wrap((s + 2n)))
      ? (
        al_eq(head(ins), sym("str-x"))
          ? (
            (xavI2(ins) === 28n)
              ? (
                (xavI3(ins) === 208n)
                  ? (() => {
                    const r = xavI1(ins);
                    return (
                      al_bool((r < 28n)) &&
                      (
                        al_equal(al_at(imap, al_wrap((i - 1n))), [sym("ldr-x"), r, r, 0n]) &&
                        al_equal(al_at(imap, al_wrap((i - 2n))), [sym("ldr-x"), r, 28n, 208n])
                      )
                    );
                  })()
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Build the CFG edge from a potential throw point in state `st` (a call, or with `trap-p` a trap branch) to the
 * innermost own catch handler of stack `h`: the unwinder pops the record and lands with the record's sp and x29, every
 * callee-saved register dirty (skipped frames never restore them). It restores nothing else: x0 is the delivered value
 * (on a trap edge this function's own x0), every x1..x25 is an unknown-offset pointer (the lanes x1..x7 dead until a
 * verified multi-value receive revives them, x9/x10 the popped record and its prev link, x19..x25 and the caller-saved
 * scratch what the thrower or the unwinder left; xav-a64-hdl-unk-m, xav-a64-hdl-hdlv), and pre-throw pointers and
 * static addresses (FP/SIMD ones too) stay tainted (xav-a64-hdl-sa-m), like the stack words below the record's sp
 * (released by xav-a64-del-below). Fails on an unknown stack, a dead frame or an sp above the record's.
 */
// local
/** @param {readonly unknown[]} st @param {string} fnName @param {bigint} idx @param {boolean} trapP @returns {[boolean, readonly unknown[], string]} */
function xavA64UnwindEdges(st, h, fnName, idx, trapP) {
  if (al_eq(h, sym("unk"))) {
    return [null, null, (fnName + "@" + al_str(idx) + ": potential throw with an unknown catch handler stack")];
  } else if ((!al_truthy(xavA64HstkLiveP(h)))) {
    return [true, null, ""];
  } else {
    const e = head(tail(h));
    const hsp = nth(1n, e);
    const hfp = nth(2n, e);
    if ((!(al_truthy(al_at(st, 1n)) &&
      al_truthy(al_at(st, 2n)) &&
      (al_at(st, 3n) === hfp) &&
      (al_at(st, 0n) <= hsp)))) {
      return [null, null, (fnName + "@" + al_str(idx) + ": potential throw outside the frame of its installed catch record")];
    } else {
      return [true, [
        cons(
          head(e),
          xavA64MkSt(hsp, true, true, hfp, 32767n, xavA64InvalCsSlots(mapKeys(al_at(st, 5n)), al_at(st, 5n), -1099511627776n, hsp, -1n, -1n), new Map(), 0n, new Map(), 0n, 0n, 0n, 0n, new Map(), mapPut(new Map(), 28n, 0n), new Map(), xavA64HdlUnkM(st, trapP), 0n, 0n, 0n, 31744n, 0n, xavA64HdlEligM(st, trapP), ((al_len(al_at(st, 23n)) === 0n) ? al_at(st, 23n) : xavA64DelBelow(al_at(st, 23n), hsp)), al_at(st, 24n), xavA64HdlSaM(st, trapP), cons(sym("h"), tail(tail(h))), 0n, al_at(st, 28n), 0n, 0n, xavA64HdlHdlv(st), xavUsDropBelow(al_at(st, 32n), hsp), (al_at(st, 33n) & (al_truthy(trapP) ? 2415918849n : 2415918848n)))
        )
      ], ""];
    }
  }
}

/**
 * Advance the catch-handler stack across instruction `i` (pre-state `st`, post-state `nst`): the catch-enter install
 * pushes `(handler-block sp fp)`, the compiler pop idiom pops, any other catch-top store makes an installed stack
 * unknown, and a call (a potential throw) yields an unwind edge to the innermost own handler (a trap edge for a direct
 * call of rt_unwind_return, which delivers this function's own x0).
 */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {readonly unknown[]} nst @param {readonly unknown[]} imap @param {bigint} s @param {bigint} lim @param {bigint} k @param {bigint} i @param {XaiStrIntMap} l2b @param {string} fnName @returns {[boolean, readonly unknown[], string, readonly unknown[]]} */
function xavA64CatchStep(ins, st, nst, imap, s, lim, k, i, l2b, fnName) {
  const op = head(ins);
  const h = al_at(st, 26n);
  if ((al_eq(op, sym("bl")) || al_eq(op, sym("blr")))) {
    const [ok, edges, err] = xavA64UnwindEdges(st, h, fnName, i, (al_eq(op, sym("bl")) && al_equal(xavI1(ins), "rt_unwind_return")));
    return [ok, nst, err, edges];
  } else if ((!(al_truthy(xavA64TopStoreP(ins, st))))) {
    return [true, nst, "", null];
  } else if (((k >= 0n) &&
    (((i === al_wrap((k + 5n))) && al_truthy(xavA64CatchEnterAtP(imap, s, lim, k))) ||
      ((i === al_wrap((k + 4n))) && al_truthy(xavA64CatchEnter5AtP(imap, s, lim, k)))))) {
    const lk = xavLblKey(nth(2n, al_at(imap, al_wrap((i - 2n)))));
    const r = xavI1(ins);
    if ((!l2b.has(lk))) {
      return [null, nst, (fnName + "@" + al_str(i) + ": catch handler label is not a local block"), null];
    } else if ((!(al_truthy(al_at(st, 1n))))) {
      return [null, nst, (fnName + "@" + al_str(i) + ": catch record installed outside an active x29 frame"), null];
    } else if ((((al_at(st, 19n) & xavBit(r)) === 0n) && ((al_at(st, 20n) & 8n) === 0n))) {
      return [null, nst, (fnName + "@" + al_str(i) + ": TC initial catch frame installed while the catch top may be non-null"), null];
    } else if (al_eq(h, sym("unk"))) {
      return [true, xavA64TopStoreClear(nst), "", null];
    } else {
      return [true, mapPut(xavA64TopStoreClear(nst), 26n, cons(
        sym("h"),
        cons([(l2b.get(lk) ?? null), al_at(st, 0n), al_at(st, 3n)], (pairp(h) ? tail(h) : null))
      )), "", null];
    }
  } else if (al_truthy(xavA64CatchPopAtP(imap, s, i))) {
    const n2 = xavA64TopStoreClear(nst);
    return [true, (
      al_truthy(xavA64HstkLiveP(h))
        ? mapPut(n2, 26n, (al_eq(h, sym("unk")) ? h : cons(sym("h"), tail(tail(h)))))
        : n2
    ), "", null];
  } else if ((h === null)) {
    return [true, xavA64TopStoreClear(nst), "", null];
  } else {
    return [true, mapPut(xavA64TopStoreClear(nst), 26n, sym("unk")), "", null];
  }
}

/**
 * State after any store to the catch top: every record built so far (`crec-m`) or about to be (`ccand-m`) may now alias
 * a live record and keeps only its unknown-pointer taint, and `ftop-m` plus the proven-null top flag 8 are void, so a
 * new record must be rebuilt from a fresh catch-top load (it then lies strictly above every live record).
 */
// local
/** @param {readonly unknown[]} nst @returns {readonly unknown[]} */
function xavA64TopStoreClear(nst) {
  const n2 = xavA64StClone(nst);
  return mapPut(mapPut(mapPut(mapPut(mapPut(n2, 16n, (al_at(nst, 16n) | (al_at(nst, 18n) | al_at(nst, 19n)))), 18n, 0n), 19n, 0n), 27n, 0n), 20n, (al_at(nst, 20n) & (8n ^ 67108863n)));
}

/** True when `ins` stores to the catch top word [x28 + 208] (directly or through an exact TC pointer). */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @returns {boolean} */
function xavA64TopStoreP(ins, st) {
  const op = head(ins);
  if ((al_eq(op, sym("str-x")) ||
    al_eq(op, sym("stur-x")) ||
    al_eq(op, sym("stp-off")) ||
    al_eq(op, sym("stp-pre")) ||
    al_eq(op, sym("str-w")) ||
    al_eq(op, sym("stur-w")) ||
    al_eq(op, sym("str-h")) ||
    al_eq(op, sym("stur-h")) ||
    al_eq(op, sym("str-b")) ||
    al_eq(op, sym("stur-b")) ||
    al_eq(op, sym("str-d")) ||
    al_eq(op, sym("stur-d")) ||
    al_eq(op, sym("str-s")) ||
    al_eq(op, sym("stur-s")) ||
    al_eq(op, sym("str-q")) ||
    al_eq(op, sym("stur-q")) ||
    al_eq(op, sym("stp-d-off")) ||
    al_eq(op, sym("stp-q-off")))) {
    const [isSt, base, lo, hi] = xavA64StoreSpan(ins);
    return (
      al_truthy(isSt)
        ? (() => {
          const [isTc, toff] = xavA64TcBaseOff(base, al_at(st, 14n));
          return (
            al_truthy(isTc)
              ? (al_bool((al_wrap((toff + lo)) < 216n)) && al_bool((al_wrap((toff + hi)) > 208n)))
              : null
          );
        })()
        : null
    );
  } else {
    return null;
  }
}

/**
 * Return the unwind edges of a block terminator that is a potential throw (a direct or conditional branch to a
 * noreturn trap / unwind label), taken from the pre-terminator state `st`.
 */
// local
/** @param {readonly unknown[]} ins0 @param {readonly unknown[]} st @param {string} fnName @param {bigint} idx @returns {[boolean, readonly unknown[], string]} */
function xavA64TermThrowEdges(ins0, st, fnName, idx) {
  const op0 = head(ins0);
  const tgt = (() => {
    switch (op0) {
      case sym("b"):
      {
        return xavI1(ins0);
      }
      case sym("bcond"):
      case sym("cbz"):
      case sym("cbnz"):
      {
        return xavI2(ins0);
      }
      case sym("tbz"):
      case sym("tbnz"):
      {
        return xavI3(ins0);
      }
      default:
      {
        return null;
      }
    }
  })();
  if ((stringp(tgt) && al_truthy(xavA64TrapLblP(tgt)))) {
    return xavA64TrapUnwindEdges(st, tgt, fnName, idx);
  } else {
    return [true, null, ""];
  }
}

/**
 * Step all non-terminator instructions in block `[s, lim)`, returning `(values ok st err extra-edges dead)` where the
 * extra edges lead from potential throw points to the function's own catch handlers and `dead` marks a block cut short
 * by a call to a noreturn trap / unwind label (xav-a64-trap-lbl-p), whose fallthrough never executes.
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} s @param {bigint} i @param {bigint} lim @param {readonly unknown[]} st @param {XaiStrSet} fnEntries @param {XaiStrSet} localLbls @param {XaiStrIntMap} l2b @param {boolean} strictP @param {string} fnName @param {readonly unknown[]} acc @param {bigint} t2InB @param {readonly unknown[]} ctx @returns {[boolean, readonly unknown[], string, readonly unknown[], boolean]} */
function xavA64StepBlkBody(imap, s, i, lim, st, fnEntries, localLbls, l2b, strictP, fnName, acc, t2InB, ctx) {
  if ((i >= lim)) {
    return [true, st, "", acc, null];
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    if ((al_truthy((() => {
        switch (op) {
          case sym("lbl"):
          case sym("nop"):
          case sym("align32"):
          case sym("cmp-i"):
          case sym("cmp-r"):
          case sym("cmp-r-lsl"):
          case sym("tst-bm"):
          case sym("tst-r"):
          case sym("ccmp-i"):
          case sym("cmp-sp"):
          case sym("fcmp-d"):
          case sym("fcmp-s"):
          case sym("cmn-i"):
          case sym("cmn-r"):
          {
            return true;
          }
          default:
          {
            return null;
          }
        }
      })()) &&
      ((al_at(st, 20n) & 65537n) === 0n) &&
      (al_at(st, 31n) === 0n) &&
      ((!(al_truthy(al_at(ctx, 8n)))) || (((al_at(st, 20n) >> 10n) & 31n) >= 30n)))) {
      return xavA64StepBlkBody(imap, s, al_wrap((i + 1n)), lim, st, fnEntries, localLbls, l2b, strictP, fnName, acc, t2InB, ctx);
    } else {
      const nextBrk = (
        al_eq(op, sym("bl")) &&
        (
          al_bool((al_wrap((i + 1n)) < al_len(imap))) &&
          al_equal(al_at(imap, al_wrap((i + 1n))), [sym("brk"), 0n])
        )
      );
      const k = (
        (al_eq(op, sym("str-x")) || al_eq(op, sym("stp-off")))
          ? xavA64CatchEnterK(imap, s, lim, i)
          : -1n
      );
      const [ok, nst, err] = xavA64StepInst(ins, st, fnEntries, localLbls, strictP, fnName, i, nextBrk, al_bool((k >= 0n)), t2InB, ctx);
      const fe = (
        (al_truthy(ok) && (al_eq(op, sym("str-x")) || al_eq(op, sym("stur-x"))))
          ? xavA64FuelTickErr(imap, s, i, st, fnName)
          : ""
      );
      if (((!al_truthy(ok)) || (!(al_equal(fe, ""))))) {
        return [null, st, ((!al_truthy(ok)) ? err : fe), acc, null];
      } else if ((!(al_truthy((() => {
        switch (op) {
          case sym("bl"):
          case sym("blr"):
          case sym("str-x"):
          case sym("stur-x"):
          case sym("stp-off"):
          case sym("stp-pre"):
          case sym("str-w"):
          case sym("stur-w"):
          case sym("str-h"):
          case sym("stur-h"):
          case sym("str-b"):
          case sym("stur-b"):
          case sym("str-d"):
          case sym("stur-d"):
          case sym("str-s"):
          case sym("stur-s"):
          case sym("str-q"):
          case sym("stur-q"):
          case sym("stp-d-off"):
          case sym("stp-q-off"):
          {
            return true;
          }
          default:
          {
            return null;
          }
        }
      })())))) {
        return xavA64StepBlkBody(imap, s, al_wrap((i + 1n)), lim, nst, fnEntries, localLbls, l2b, strictP, fnName, acc, t2InB, ctx);
      } else {
        const [okc, nst2, errc, edges] = xavA64CatchStep(ins, st, nst, imap, s, lim, k, i, l2b, fnName);
        const acc1 = ((edges === null) ? acc : append(edges, acc));
        if ((!al_truthy(okc))) {
          return [null, st, errc, acc, null];
        } else if ((al_eq(op, sym("bl")) && al_truthy(xavA64TrapLblP(xavI1(ins))))) {
          return [true, nst2, "", acc1, true];
        } else {
          return xavA64StepBlkBody(imap, s, al_wrap((i + 1n)), lim, nst2, fnEntries, localLbls, l2b, strictP, fnName, acc1, t2InB, ctx);
        }
      }
    }
  }
}

/** Validate a block terminator and return its outgoing `(dst-blk . dst-st)` edge list. */
// local
/** @param {readonly unknown[]} imap @param {bigint} b @param {bigint} nb @param {bigint} s @param {bigint} e @param {readonly unknown[]} st @param {XaiStrIntMap} l2b @param {ReadonlyMap<string, readonly unknown[]>} jtblM @param {XaiStrSet} fnEntries @param {boolean} strictP @param {string} fnName @param {readonly unknown[]} ctx @returns {[boolean, readonly unknown[], string]} */
function xavA64StepTerm(imap, b, nb, s, e, st, l2b, jtblM, fnEntries, strictP, fnName, ctx) {
  const i0 = al_wrap((e - 1n));
  const ins0 = al_at(imap, i0);
  const op0 = head(ins0);
  switch (op0) {
    case sym("ret"):
    {
      const ee = xavA64CheckExit(st, fnName, i0, "ret", al_at(ctx, 6n));
      if (al_equal(ee, "")) {
        return [true, null, ""];
      } else {
        return [null, null, ee];
      }
    }
    case sym("brk"):
    {
      return [true, null, ""];
    }
    case sym("b"):
    {
      const tgt = xavI1(ins0);
      const tk = xavLblKey(tgt);
      if (l2b.has(tk)) {
        return [true, [cons((l2b.get(tk) ?? null), st)], ""];
      } else if (al_truthy(xavA64LocalLblP(tgt))) {
        return [null, null, (fnName + "@" + al_str(i0) + ": branch to undefined local label: " + al_str(tgt))];
      } else {
        const pe = xavA64TargetPolicyErr(tgt, fnEntries, strictP, fnName, i0);
        const ee = (
          al_truthy(xavA64TrapLblP(tgt))
            ? ""
            : xavA64CheckExit(st, fnName, i0, ("tail branch to " + al_str(tgt)), al_at(ctx, 6n))
        );
        const se = xavA64SinkErr(tgt, st, fnEntries, ctx, fnName, i0);
        const re = xavA64RmvTailErr(tgt, al_at(ctx, 1n), al_at(ctx, 6n), fnName, i0);
        if ((!(al_equal(pe, "")))) {
          return [null, null, pe];
        } else if (((!(al_equal(ee, ""))) &&
          (!(al_truthy(xavStrStartsWithP(tgt, "rt_")))) &&
          (!(al_truthy(xavA64EnvFnP(tgt, fnEntries)))))) {
          return [null, null, ee];
        } else if ((!(al_equal(se, "")))) {
          return [null, null, se];
        } else if (al_truthy(xavA64TrapLblP(tgt))) {
          return [true, null, ""];
        } else if ((!(al_equal(ee, "")))) {
          return [null, null, ee];
        } else if ((!(al_equal(re, "")))) {
          return [null, null, re];
        } else {
          return [true, null, ""];
        }
      }
    }
    case sym("bcond"):
    case sym("cbz"):
    case sym("cbnz"):
    case sym("tbz"):
    case sym("tbnz"):
    {
      if ((al_wrap((b + 1n)) >= nb)) {
        return [null, null, (fnName + "@" + al_str(i0) + ": conditional branch falls off end of function")];
      } else {
        const tgt = ((al_eq(op0, sym("tbz")) || al_eq(op0, sym("tbnz"))) ? xavI3(ins0) : xavI2(ins0));
        const tk = xavLblKey(tgt);
        const [stT, stF] = xavA64RefineBranchMv(imap, s, e, st, al_at(ctx, 9n));
        if (l2b.has(tk)) {
          const ck = (
            (al_eq(op0, sym("bcond")) && (i0 >= al_wrap((s + 1n))))
              ? (() => {
                const ins1 = al_at(imap, al_wrap((i0 - 1n)));
                const cs = al_at(st, 13n);
                if ((al_eq(head(ins1), sym("cmp-r")) &&
                  cs.has(xavI1(ins1)) &&
                  cs.has(xavI2(ins1)) &&
                  al_truthy(xavA64K48P((cs.get(xavI1(ins1)) ?? null))) &&
                  al_truthy(xavA64K48P((cs.get(xavI2(ins1)) ?? null))))) {
                  const eqp = al_bool(((cs.get(xavI1(ins1)) ?? null) === (cs.get(xavI2(ins1)) ?? null)));
                  const cc = xavI1(ins0);
                  if (((al_equal(cc, "eq") && al_truthy(eqp)) || (al_equal(cc, "ne") && (!al_truthy(eqp))))) {
                    return 1n;
                  } else if (((al_equal(cc, "eq") && (!al_truthy(eqp))) || (al_equal(cc, "ne") && al_truthy(eqp)))) {
                    return 2n;
                  } else {
                    return 0n;
                  }
                } else {
                  return 0n;
                }
              })()
              : 0n
          );
          if ((ck === 1n)) {
            return [true, [cons((l2b.get(tk) ?? null), stT)], ""];
          } else if ((ck === 2n)) {
            return [true, [cons(al_wrap((b + 1n)), stF)], ""];
          } else {
            return [true, [cons((l2b.get(tk) ?? null), stT), cons(al_wrap((b + 1n)), stF)], ""];
          }
        } else if (al_truthy(xavA64LocalLblP(tgt))) {
          return [null, null, (fnName + "@" + al_str(i0) + ": conditional branch to undefined local label: " + al_str(tgt))];
        } else {
          const pe = xavA64TargetPolicyErr(tgt, fnEntries, strictP, fnName, i0);
          const ee = (
            al_truthy(xavA64TrapLblP(tgt))
              ? ""
              : xavA64CheckExit(stT, fnName, i0, ("conditional tail branch to " + al_str(tgt)), al_at(ctx, 6n))
          );
          const se = xavA64SinkErr(tgt, stT, fnEntries, ctx, fnName, i0);
          const re = xavA64RmvTailErr(tgt, al_at(ctx, 1n), al_at(ctx, 6n), fnName, i0);
          if ((!(al_equal(pe, "")))) {
            return [null, null, pe];
          } else if (((!(al_equal(ee, ""))) &&
            (!(al_truthy(xavStrStartsWithP(tgt, "rt_")))) &&
            (!(al_truthy(xavA64EnvFnP(tgt, fnEntries)))))) {
            return [null, null, ee];
          } else if ((!(al_equal(se, "")))) {
            return [null, null, se];
          } else if (al_truthy(xavA64TrapLblP(tgt))) {
            return [true, [cons(al_wrap((b + 1n)), stF)], ""];
          } else if ((!(al_equal(ee, "")))) {
            return [null, null, ee];
          } else if ((!(al_equal(re, "")))) {
            return [null, null, re];
          } else {
            return [true, [cons(al_wrap((b + 1n)), stF)], ""];
          }
        }
      }
    }
    case sym("br"):
    {
      const r = xavI1(ins0);
      const [isJt, tlbl, ireg] = xavA64MatchJtblBr(imap, s, i0, r);
      if (al_truthy(isJt)) {
        const slots = al_map_get_or(jtblM, tlbl, null);
        if ((!pairp(slots))) {
          return [null, null, (fnName + "@" + al_str(i0) + ": missing jump-table metadata for " + al_str(tlbl))];
        } else {
          const span = xavListLen(slots);
          const ubnds = al_at(st, 6n);
          const um = al_at(st, 7n);
          if (((um & xavBit(ireg)) === 0n)) {
            return [null, null, (fnName + "@" + al_str(i0) + ": jump-table " + al_str(tlbl) + " index x" + al_str(ireg) + " not proven in [0, " + al_str(span) + ")")];
          } else if (((ubnds.get(ireg) ?? null) > span)) {
            return [null, null, (fnName + "@" + al_str(i0) + ": jump-table " + al_str(tlbl) + " index x" + al_str(ireg) + " bound " + al_str((ubnds.get(ireg) ?? null)) + " exceeds table span " + al_str(span))];
          } else {
            return xavA64JtblTargets(slots, l2b, st, tlbl, fnName, i0, null);
          }
        }
      } else if (((!((al_at(st, 12n) & xavBit(r)) === 0n)) && ((al_at(st, 11n) & xavBit(9n)) === 0n))) {
        return [null, null, (fnName + "@" + al_str(i0) + ": closure tail br x" + al_str(r) + " without a guarded closure environment in x9")];
      } else if (((!((al_at(st, 12n) & xavBit(r)) === 0n)) && (!(al_truthy(xavA64EnvWrP(st, r)))))) {
        return [null, null, (fnName + "@" + al_str(i0) + ": closure tail br x" + al_str(r) + " with the code word of a guarded" + " closure other than the closure environment x9 (mixed closure code word and environment)")];
      } else if ((!((al_at(st, 12n) & xavBit(r)) === 0n))) {
        const ee = xavA64CheckExit(st, fnName, i0, "closure tail br", al_at(ctx, 6n));
        const re = xavA64RmvTailErr("closure", al_at(ctx, 1n), al_at(ctx, 6n), fnName, i0);
        const bad0 = (255n & (xavA64AllPtrMask(st) | al_at(st, 33n)));
        const am = (
          ((!(bad0 === 0n)) || (!(al_at(al_at(ctx, 9n), 4n) === 0n)))
            ? xavEnvACloUse(imap, al_wrap((i0 - 1n)), 32n, r, true)
            : 0n
        );
        const bad = (bad0 & am);
        const ie = xavA64SaIndStoreErr(st, ctx, am, fnName, i0, "closure tail br");
        if ((!(al_equal(ee, "")))) {
          return [null, null, ee];
        } else if ((!(al_equal(re, "")))) {
          return [null, null, re];
        } else if ((!(bad === 0n))) {
          return [null, null, (fnName + "@" + al_str(i0) + ": frame/stack/TC pointer passed in x" + al_str(xavFirstBitLoop(bad, 0n)) + " to closure tail br")];
        } else if ((!(al_equal(ie, "")))) {
          return [null, null, ie];
        } else {
          return [true, null, ""];
        }
      } else {
        return [null, null, (fnName + "@" + al_str(i0) + ": unvalidated indirect branch br x" + al_str(r))];
      }
    }
    default:
    {
      if ((al_wrap((b + 1n)) >= nb)) {
        return [null, null, (fnName + "@" + al_str(i0) + ": control falls off end of function")];
      } else {
        return [true, [cons(al_wrap((b + 1n)), st)], ""];
      }
    }
  }
}

/** Push outgoing CFG edges into the worklist, merging states at already-visited blocks. */
// local
/** @param {readonly unknown[]} edges @param {ReadonlyMap<bigint, readonly unknown[]>} inMap @param {readonly unknown[]} wl @param {string} fnName @returns {[boolean, ReadonlyMap<bigint, readonly unknown[]>, readonly unknown[], string]} */
function xavA64PushEdges(edges, inMap, wl, fnName) {
  if ((edges === null)) {
    return [true, inMap, wl, ""];
  } else {
    const ed = head(edges);
    const dst = head(ed);
    const nst = tail(ed);
    if ((!inMap.has(dst))) {
      return xavA64PushEdges(tail(edges), mapPut(inMap, dst, nst), cons(dst, wl), fnName);
    } else {
      const old = (inMap.get(dst) ?? null);
      const [okm, mst, em] = xavA64StMerge(old, nst, fnName, dst);
      if ((!al_truthy(okm))) {
        return [null, inMap, null, em];
      } else if (al_truthy(xavA64StEqP(old, mst))) {
        return xavA64PushEdges(tail(edges), inMap, wl, fnName);
      } else {
        return xavA64PushEdges(tail(edges), mapPut(inMap, dst, mst), cons(dst, wl), fnName);
      }
    }
  }
}

/**
 * The state of the first edge of `edges` that enters block 0 (the function entry) without the unmodified entry closure
 * in x9 (EN, xav-a64-env-en-p), or nil.
 */
// local
/** @param {readonly unknown[]} edges */
function xavA64EntryEdgesBad(edges) {
  if ((edges === null)) {
    return null;
  } else if (((head(head(edges)) === 0n) && (!al_truthy(xavA64EnvEnP(tail(head(edges))))))) {
    return tail(head(edges));
  } else {
    return xavA64EntryEdgesBad(tail(edges));
  }
}

/**
 * xav-a64-push-edges after the entry check of a function that reads x9 on entry (xav-a64-env-fn-p): a branch back to
 * its entry block re-enters its body with that environment, so it must still carry its unmodified entry closure in
 * x9 (instruction `i` names the branch in the diagnostic).
 */
// local
/** @param {readonly unknown[]} edges @param {ReadonlyMap<bigint, readonly unknown[]>} inMap @param {readonly unknown[]} wl @param {string} fnName @param {XaiStrSet} fnEntries @param {bigint} i @returns {[boolean, ReadonlyMap<bigint, readonly unknown[]>, readonly unknown[], string]} */
function xavA64PushEdgesEnv(edges, inMap, wl, fnName, fnEntries, i) {
  const bad = xavA64EntryEdgesBad(edges);
  if (((!(bad === null)) && al_truthy(xavA64EnvFnP(fnName, fnEntries)))) {
    return [null, inMap, null, (fnName + "@" + al_str(i) + ": branch back to the entry of a function that reads x9 as its closure" + " environment with an x9 " + (
      al_truthy(xavA64EnvX9OkP(bad))
        ? "other than its unmodified entry closure"
        : "that is not a guarded closure (or is a static closure record)"
    ))];
  } else {
    return xavA64PushEdges(edges, inMap, wl, fnName);
  }
}

/** Run worklist fixpoint dataflow verification over all reachable AArch64 basic blocks. */
// local
/** @param {readonly unknown[]} wl @param {ReadonlyMap<bigint, readonly unknown[]>} inMap @param {readonly unknown[]} bmap @param {readonly unknown[]} imap @param {XaiStrIntMap} l2b @param {XaiStrSet} llbls @param {ReadonlyMap<string, readonly unknown[]>} jtblM @param {XaiStrSet} fnEntries @param {boolean} strictP @param {string} fnName @param {bigint} steps @param {bigint} maxSteps @param {bigint} t2InB @param {readonly unknown[]} ctx @returns {[boolean, string]} */
function xavA64WlLoop(wl, inMap, bmap, imap, l2b, llbls, jtblM, fnEntries, strictP, fnName, steps, maxSteps, t2InB, ctx) {
  if ((wl === null)) {
    return [true, "OK"];
  } else if ((steps > maxSteps)) {
    return [null, (fnName + ": AArch64 CFG dataflow exceeded step budget")];
  } else {
    const b = head(wl);
    const nb = al_len(bmap);
    const rng = al_at(bmap, b);
    const s = head(rng);
    const e = tail(rng);
    const st0 = (inMap.get(b) ?? null);
    const tailN = xavA64CatchUnwindLen(imap, s, e);
    const isCatchTail = al_bool((tailN > 0n));
    const lastOp = head(al_at(imap, al_wrap((e - 1n))));
    const bodyEnd = (al_truthy(isCatchTail) ? al_wrap((e - tailN)) : (al_truthy(xavA64TermOpP(lastOp)) ? al_wrap((e - 1n)) : e));
    const [okb, st1, eb, xedges, dead] = xavA64StepBlkBody(imap, s, s, bodyEnd, st0, fnEntries, llbls, l2b, strictP, fnName, null, t2InB, ctx);
    if ((!al_truthy(okb))) {
      return [null, eb];
    } else if (al_truthy(dead)) {
      const [okp, nim, nwl, ep] = xavA64PushEdgesEnv(xedges, inMap, tail(wl), fnName, fnEntries, al_wrap((e - 1n)));
      if ((!al_truthy(okp))) {
        return [null, ep];
      } else {
        return xavA64WlLoop(nwl, nim, bmap, imap, l2b, llbls, jtblM, fnEntries, strictP, fnName, al_wrap((steps + 1n)), maxSteps, t2InB, ctx);
      }
    } else if (al_truthy(isCatchTail)) {
      const ce = xavA64CatchTailErr(st1, imap, s, bodyEnd);
      if ((!(al_equal(ce, "")))) {
        return [null, (fnName + "@" + al_str(al_wrap((e - tailN))) + ": " + ce)];
      } else {
        const [okp, nim, nwl, ep] = xavA64PushEdgesEnv(xedges, inMap, tail(wl), fnName, fnEntries, al_wrap((e - 1n)));
        if ((!al_truthy(okp))) {
          return [null, ep];
        } else {
          return xavA64WlLoop(nwl, nim, bmap, imap, l2b, llbls, jtblM, fnEntries, strictP, fnName, al_wrap((steps + 1n)), maxSteps, t2InB, ctx);
        }
      }
    } else {
      const [okt, edges, et] = xavA64StepTerm(imap, b, nb, s, e, st1, l2b, jtblM, fnEntries, strictP, fnName, ctx);
      const [okw, wedges, ew] = (
  al_truthy(okt)
    ? xavA64TermThrowEdges(al_at(imap, al_wrap((e - 1n))), st1, fnName, al_wrap((e - 1n)))
    : [true, null, ""]
);
      if ((!al_truthy(okt))) {
        return [null, et];
      } else if ((!al_truthy(okw))) {
        return [null, ew];
      } else {
        const [okp, nim, nwl, ep] = xavA64PushEdgesEnv(append(wedges, append(xedges, edges)), inMap, tail(wl), fnName, fnEntries, al_wrap((e - 1n)));
        if ((!al_truthy(okp))) {
          return [null, ep];
        } else {
          return xavA64WlLoop(nwl, nim, bmap, imap, l2b, llbls, jtblM, fnEntries, strictP, fnName, al_wrap((steps + 1n)), maxSteps, t2InB, ctx);
        }
      }
    }
  }
}

/** Build a map `xjtbl-lbl -> ordered slot target list` from a function's 6th-element jump-table manifest. */
// local
/** @param {ReadonlyMap<string, readonly unknown[]>} acc @returns {ReadonlyMap<string, readonly unknown[]>} */
function xavA64BuildJtblMap(jtbls, acc) {
  if ((!pairp(jtbls))) {
    return acc;
  } else {
    const jt = head(jtbls);
    if ((pairp(jt) && stringp(head(jt)))) {
      return xavA64BuildJtblMap(tail(jtbls), mapPut(acc, head(jt), tail(jt)));
    } else {
      return xavA64BuildJtblMap(tail(jtbls), acc);
    }
  }
}

/** Collect all declared function entry labels from an AArch64 MIR function list. */
// local
/** @param {XaiStrSet} m @returns {XaiStrSet} */
function xavA64CollectEntries(fents, m) {
  if ((!pairp(fents))) {
    return m;
  } else {
    const fe = head(fents);
    if ((pairp(fe) && stringp(head(fe)))) {
      return xavA64CollectEntries(tail(fents), mapPut(m, head(fe), true));
    } else {
      return xavA64CollectEntries(tail(fents), m);
    }
  }
}

/** Check for malformed, forbidden-namespace (xav-a64-fn-lbl-ok-p), or duplicate function entry labels in an AArch64 MIR dump. */
// local
/** @param {XaiStrSet} seen @param {boolean} sModeP @returns {(string | null)} */
function xavA64DupEntryErr(fents, seen, sModeP) {
  if ((!pairp(fents))) {
    return null;
  } else {
    const fe = head(fents);
    if ((!(pairp(fe) && stringp(head(fe))))) {
      return "malformed AArch64 MIR function entry";
    } else if ((!(al_truthy(xavA64FnLblOkP(head(fe), sModeP))))) {
      return ("forbidden AArch64 MIR function label outside the user code namespaces: " + head(fe));
    } else if (seen.has(head(fe))) {
      return ("duplicate AArch64 MIR function label: " + head(fe));
    } else {
      return xavA64DupEntryErr(tail(fents), mapPut(seen, head(fe), true), sModeP);
    }
  }
}

/** Verify one AArch64 MIR function entry `(fn-lbl n-gc tot-bytes noguard insts [jtbls])`. */
/** @param {readonly unknown[]} fent @param {XaiStrSet} fnEntries @param {boolean} strictP @returns {[boolean, string, bigint]} */
function xavA64VerifyFn(fent, fnEntries, strictP) {
  return xavA64VerifyFnCfg(fent, fnEntries, strictP, null, null, [
    null,
    new Map(),
    null,
    null,
    [new Map(), new Map(), new Map()],
    new Map(),
    1n,
    null,
    true,
    [new Map(), 0n, new Map(), new Map(), 0n, new Map(), new Map(), new Map(), null],
    new Map()
  ]);
}

/**
 * xav-a64-verify-fn with the function's liveness CFG `cfg` (xav-a64-x9-cfg, nil when absent): a CFG that exists already
 * passed the operand pre-check over the same instruction vector, so its vector, blocks and label maps are reused.
 * A verified body is then handed to the W13 cold-safepoint and Tier-2 shards with the dump's AIR-L module `lmod`.
 */
// local
/** @param {readonly unknown[]} fent @param {XaiStrSet} fnEntries @param {boolean} strictP @param {readonly unknown[]} ctx @returns {[boolean, string, bigint]} */
function xavA64VerifyFnCfg(fent, fnEntries, strictP, cfg, lmod, ctx) {
  const flen = xavListLen(fent);
  if ((!(((flen === 5n) || (flen === 6n) || ((flen === 7n) && al_truthy(xavMirEvElemP(nth(6n, fent))))) &&
    stringp(nth(0n, fent)) &&
    al_truthy(fixnump(nth(1n, fent))) &&
    al_truthy(fixnump(nth(2n, fent))) &&
    pairp(nth(4n, fent))))) {
    return [null, "malformed AArch64 MIR function entry shape", 0n];
  } else {
    const fnName = nth(0n, fent);
    const insts = nth(4n, fent);
    const jtbls = ((flen >= 6n) ? nth(5n, fent) : null);
    const n = xavListLen(insts);
    if ((n <= 0n)) {
      return [null, (fnName + ": empty or dotted AArch64 instruction list"), 0n];
    } else {
      const imap = (pairp(cfg) ? nth(0n, cfg) : vec(...insts));
      const i0 = al_at(imap, 0n);
      const hasAlign = (pairp(i0) && (al_eq(head(i0), sym("align32")) && al_bool((n > 1n))));
      const entryIns = (al_truthy(hasAlign) ? al_at(imap, 1n) : i0);
      if ((!(pairp(entryIns) && al_eq(head(entryIns), sym("lbl")) && al_equal(nth(1n, entryIns), fnName)))) {
        return [null, (fnName + ": AArch64 function must start with (lbl \"" + fnName + "\")"), 0n];
      } else {
        const allowPriv = (al_bool((al_len(ctx) > 11n)) && al_bool((!(al_at(ctx, 11n) === null))));
        const pe = (
          (pairp(cfg) && (!al_truthy(allowPriv)))
            ? ""
            : xavA64PrecheckLoopOpts(imap, 0n, n, null, fnName, strictP, allowPriv)
        );
        if ((!(al_equal(pe, "")))) {
          return [null, pe, 0n];
        } else {
          const ix = (pairp(cfg) ? null : xavA64IndexLoop(insts, 0n, 0n, 0n, null, null, new Map(), new Map()));
          const bmap = (pairp(cfg) ? nth(1n, cfg) : vec(...(nth(0n, ix))));
          const l2b = (pairp(cfg) ? nth(3n, cfg) : nth(1n, ix));
          const llbls = (pairp(cfg) ? nth(7n, cfg) : nth(2n, ix));
          const nb = al_len(bmap);
          const jtblM = xavA64BuildJtblMap(jtbls, new Map());
          const envP = xavA64EnvFnP(fnName, fnEntries);
          const t2Pm = al_at(ctx, 5n);
          const ecd = ((al_truthy(envP) ? 523520n : 524032n) | (((!(t2Pm === null)) && t2Pm.has(fnName)) ? (255n & ((t2Pm.get(fnName) ?? null) ^ 255n)) : 0n));
          const est0 = (
            al_truthy(envP)
              ? xavA64StSetBit(xavA64StSetBit(xavA64EntrySt(), 11n, xavBit(9n)), 30n, 288230376151711744n)
              : xavA64EntrySt()
          );
          const inMap = mapPut(new Map(), 0n, xavA64StSetBit(est0, 33n, ecd));
          const mvEn = (pairp(cfg) ? al_bool((al_at(al_at(ctx, 4n), 2n)).has(fnName)) : xavA64FnReadsMvP(imap, 0n, n));
          const mvWr = (pairp(cfg) ? al_bool((al_at(al_at(ctx, 4n), 0n)).has(fnName)) : true);
          const [ok, msg] = xavA64WlLoop([0n], inMap, bmap, imap, l2b, llbls, jtblM, fnEntries, strictP, fnName, 0n, al_wrap((256n + al_wrap((nb * 32n)))), xavT2FnInBytes(fent, lmod), [
  al_at(ctx, 0n),
  al_at(ctx, 1n),
  al_at(ctx, 2n),
  imap,
  al_at(ctx, 4n),
  t2Pm,
  al_map_get_or(al_at(ctx, 1n), fnName, 1n),
  mvEn,
  mvWr,
  al_at(ctx, 9n),
  al_bool((al_at(ctx, 10n)).has(fnName)),
  allowPriv
]);
          const [ok1, msg1] = (al_truthy(ok) ? xavA64CspCheck(fent, imap, cfg, lmod) : [ok, msg]);
          return [ok1, msg1, n];
        }
      }
    }
  }
}

/**
 * Verify all AArch64 MIR functions in a dump sequentially, totaling verified instruction count; a root entrypoint
 * that reads x9 on entry (`roots` value t, xav-a64-env-roots) or a function materializing a refused static closure
 * record (`roots` value its diagnostic) is rejected once its body verifies. `cfgm` maps each function to its liveness
 * CFG (xav-a64-env-cfgs) and `ctx` holds `(vec arg-masks raw-mv-map)`.
 */
// local
/** @param {XaiStrSet} fnEntries @param {boolean} strictP @param {ReadonlyMap<unknown, unknown>} roots @param {ReadonlyMap<unknown, unknown>} cfgm @param {readonly unknown[]} ctx @param {bigint} nf @param {bigint} ni @returns {[boolean, string, bigint, bigint]} */
function xavA64VerifyFnsLoop(fents, fnEntries, strictP, roots, cfgm, ctx, nf, ni, lmod) {
  if ((fents === null)) {
    return [true, "OK", nf, ni];
  } else {
    const [ok, msg, cnt] = xavA64VerifyFnCfg(head(fents), fnEntries, strictP, (
  (pairp(head(fents)) && stringp(nth(0n, head(fents))))
    ? al_map_get_or(cfgm, nth(0n, head(fents)), null)
    : null
), lmod, ctx);
    if ((!al_truthy(ok))) {
      return [null, msg, nf, ni];
    } else if (((al_len(roots) > 0n) && stringp(al_map_get_or(roots, nth(0n, head(fents)), null)))) {
      return [null, (nth(0n, head(fents)) + (roots.get(nth(0n, head(fents))) ?? null)), nf, ni];
    } else if (((al_len(roots) > 0n) && roots.has(nth(0n, head(fents))))) {
      const fn = nth(0n, head(fents));
      const rv = (roots.get(fn) ?? null);
      return [null, (al_truthy(xavEnvExtEntryP(fn)) ? (fn + ": externally callable entry reads x9 as its closure environment on entry;" + " another unit can enter it without a verified environment") : (al_eq(rv, sym("wp-top")) ? (fn + ": top-level function reads x9 as its closure environment on entry;" + " the host enters it through its static closure record") : (fn + ": root entrypoint reads x9 as its closure environment on entry, but no" + " verified caller in this dump passes it one (no function that does not read x9 itself reaches it" + " through direct transfers or entry addresses)"))), nf, ni];
    } else {
      return xavA64VerifyFnsLoop(tail(fents), fnEntries, strictP, roots, cfgm, ctx, al_wrap((nf + 1n)), al_wrap((ni + cnt)), lmod);
    }
  }
}

/** Verify a `(xa-air-a64-mir-dump[-v2] <mode> <air-h> <air-l> <mir-fns>)` form (`-v2` entries carry their evidence). */
/** @param {readonly unknown[]} rtTbls @returns {[boolean, string, bigint, bigint, bigint]} */
function xavA64VerifyFormRt(form, rtTbls) {
  if ((!(pairp(xavMirDumpRootOf(form, "a64")) &&
    al_truthy(xavMirDumpLenOkP(xavMirDumpRootOf(form, "a64"), form)) &&
    stringp(nth(1n, form))))) {
    return [null, "malformed xa-air-a64-mir-dump root form", 0n, 0n, 0n];
  } else if (((nth(2n, form) === null) && (nth(3n, form) === null) && (nth(4n, form) === null))) {
    return [null, "empty xa-air-a64-mir-dump (no AIR or AArch64 MIR input)", 0n, 0n, 0n];
  } else if ((al_equal(nth(1n, xavMirDumpRootOf(form, "a64")), 1n) && (!al_truthy(xavA64CspLegacyP(rtTbls))))) {
    return [null, "-v1 xa-air-a64-mir-dump root requires --legacy-dump (use the versioned -v2 dump)", 0n, 0n, 0n];
  } else if ((!(xavMirDumpFormEvErr(form, "a64") === null))) {
    return [null, ("[" + nth(1n, form) + " A64-MIR] " + al_str(xavMirDumpFormEvErr(form, "a64"))), 0n, 0n, 0n];
  } else {
    const mode = nth(1n, form);
    const hmod = nth(2n, form);
    const lmod = nth(3n, form);
    const mirFns = nth(4n, form);
    const strictP = xavRtStrictUnprivP(rtTbls);
    const allowPriv = xavRtAllowPrivIsaP(rtTbls);
    const [okH, msgH, nfH] = ((hmod === null) ? [true, "OK", 0n] : xavAirVerifyModOpts(hmod, al_bool((mirFns === null))));
    if ((okH === null)) {
      return [null, ("[" + mode + " AIR-H] " + msgH), 0n, 0n, 0n];
    } else {
      const [okL, msgL, nfL] = ((lmod === null) ? [true, "OK", 0n] : xavAirVerifyModOpts(lmod, al_bool((mirFns === null))));
      if ((okL === null)) {
        return [null, ("[" + mode + " AIR-L] " + msgL), nfH, 0n, 0n];
      } else if (((!(mirFns === null)) && (xavListLen(mirFns) < 0n))) {
        return [null, ("[" + mode + " A64-MIR] malformed mir-fns list"), al_wrap((nfH + nfL)), 0n, 0n];
      } else if ((mirFns === null)) {
        return [true, "OK", al_wrap((nfH + nfL)), 0n, 0n];
      } else {
        const dup = al_or(
          xavA64DupEntryErr(mirFns, new Map(), al_equal(mode, "a64-alien-s")),
          () => (
            ((!al_truthy(strictP)) && ((!(hmod === null)) || (!(lmod === null))))
              ? xavA64CheckUnprivD4aFns(mirFns)
              : null
          )
        );
        if ((!(dup === null))) {
          return [null, ("[" + mode + " A64-MIR] " + dup), al_wrap((nfH + nfL)), 0n, 0n];
        } else {
          const [cfgs, env1, added] = xavA64EnvCfgs(
  mirFns,
  xavA64CollectEntries(mirFns, new Map()),
  (al_truthy(strictP) ? al_bool((!al_truthy(allowPriv))) : null)
);
          const entries = ((al_len(added) === 0n) ? env1 : xavA64EnvFixRounds(cfgs, env1, added, 63n));
          const [roots, am] = xavA64AllocRootsAm(
  cfgs,
  entries,
  xavA64EnvExtents(cfgs, entries, new Map()),
  strictP,
  xavA64EnvRoots(cfgs, entries, strictP)
);
          const cfgm = xavListFold(
            ((acc, c) => {
              if (pairp(tail(c))) {
                return mapPut(acc, head(c), tail(c));
              } else {
                return acc;
              }
            }),
            new Map(),
            cfgs
          );
          const am1 = (
            ((am === null) &&
              al_truthy(xavListFold(
                ((acc, c) => {
                  return (al_truthy(acc) ? acc : (pairp(tail(c)) ? xavA64AnyInSetP(nth(6n, tail(c)), cfgm) : null));
                }),
                null,
                cfgs
              )))
              ? xavA64ArgMasks(cfgs)
              : am
          );
          const mvSets = xavA64BuildMvSets(cfgs, cfgm);
          const v2P = al_equal(nth(1n, xavMirDumpRootOf(form, "a64")), 2n);
          const [rmvM, t2Pm] = xavT2A64AirMaps(mirFns, lmod);
          const saInfo = xavA64BuildSaRet(cfgs, cfgm, mvSets, rmvM, mirFns, lmod);
          const ctx = [
            am1,
            rmvM,
            cfgm,
            null,
            mvSets,
            t2Pm,
            1n,
            null,
            null,
            saInfo,
            xavT2RawMvSet(mirFns, lmod),
            allowPriv
          ];
          const [okM, msgM, mf, mi] = xavA64VerifyFnsLoop(mirFns, entries, strictP, roots, cfgm, ctx, 0n, 0n, xavA64CspPrepForm(form, lmod, mirFns, rtTbls));
          if ((!al_truthy(okM))) {
            return [null, xavA64MirFailMsg(mirFns, lmod, v2P, mode, msgM), al_wrap((nfH + nfL)), mf, mi];
          } else {
            const [okT2, msgT2] = xavA64Tier2VerifyMod(mirFns, lmod, v2P);
            if ((!al_truthy(okT2))) {
              return [null, ("[" + mode + " A64-MIR-T2] " + msgT2), al_wrap((nfH + nfL)), mf, mi];
            } else {
              const [okGc, msgGc] = xavA64GcR14VerifyMod(mirFns, lmod, cfgm, xavRtStrictNoallocSet());
              if ((!al_truthy(okGc))) {
                return [null, ("[" + mode + " A64-MIR-GC] " + msgGc), al_wrap((nfH + nfL)), mf, mi];
              } else {
                return [true, "OK", al_wrap((nfH + nfL)), mf, mi];
              }
            }
          }
        }
      }
    }
  }
}

/** Verify a parsed dump file containing either an AArch64 MIR dump or a standard AIR/x86-64 MIR dump. */
/** @param {string} airPath @param {readonly unknown[]} rtTbls @caps (!fs-ro !try) @returns {[boolean, string, bigint, bigint, bigint]} */
function xavA64VerifyAirFileRt(airPath, rtTbls) {
  if ((!al_truthy(xavFileExistsP(airPath)))) {
    return [null, ("AIR file not found: " + airPath), 0n, 0n, 0n];
  } else {
    const rf = xaTry(
      (() => {
        return readFile(airPath);
      })
    );
    if ((!(vecp(rf) && al_eq(al_at(rf, 0n), sym("ok"))))) {
      return [null, ("AIR read error in " + airPath + ": " + al_str(al_at(rf, 1n))), 0n, 0n, 0n];
    } else {
      const pr = tryParseLisp(al_at(rf, 1n));
      if ((!(vecp(pr) && al_eq(al_at(pr, 0n), sym("ok"))))) {
        return [null, ("AIR parse error in " + airPath + ": " + al_str(al_at(pr, 1n))), 0n, 0n, 0n];
      } else {
        const forms = al_at(pr, 1n);
        if ((forms === null)) {
          return [null, ("empty AIR file: " + airPath), 0n, 0n, 0n];
        } else if ((!(tail(forms) === null))) {
          return [null, ("unexpected top-level forms after the AIR dump in " + airPath), 0n, 0n, 0n];
        } else if (pairp(xavMirDumpRootOf(head(forms), "a64"))) {
          return xavA64VerifyFormRt(head(forms), rtTbls);
        } else {
          return xavVerifyAirFormsRt(forms, rtTbls, airPath);
        }
      }
    }
  }
}

/** Dump and verify a `.aln` source file through AArch64 MIR at `-O1` or `-O2`. */
/** @param {string} comp @param {string} lispPath @param {string} td @param {string} tag @param {boolean} o2 @param {readonly unknown[]} rtTbls @caps (!fs-ro !exec !try) @returns {[boolean, string, bigint, bigint, bigint]} */
function xavA64VerifyLispRt(comp, lispPath, td, tag, o2, rtTbls) {
  const ap = xavPathJoin(td, (tag + ".a64dump"));
  const fnName = (al_truthy(o2) ? "xa-dump-air-a64-mir-o2-to" : "xa-dump-air-a64-mir-to");
  const [okD, msgD] = xavRunCmd([comp, "--call", fnName, "--aln-file-arg", lispPath, "--arg", ap], ("dump-a64 " + tag));
  if ((okD === null)) {
    return [null, msgD, 0n, 0n, 0n];
  } else {
    return xavA64VerifyAirFileRt(ap, rtTbls);
  }
}

/** Dump and verify a Typed Alien-S `.aln` module file through AArch64 MIR. */
/** @param {string} comp @param {string} sPath @param {string} td @param {string} tag @param {readonly unknown[]} rtTbls @caps (!fs-ro !exec !try) @returns {[boolean, string, bigint, bigint, bigint]} */
function xavA64VerifySLispRt(comp, sPath, td, tag, rtTbls) {
  const ap = xavPathJoin(td, (tag + ".a64sdump"));
  const [okD, msgD] = xavRunCmd(
  [comp, "--call", "xa-dump-air-a64-s-mir-to", "--aln-file-arg", sPath, "--arg", ap],
  ("dump-a64-s " + tag)
);
  if ((okD === null)) {
    return [null, msgD, 0n, 0n, 0n];
  } else {
    return xavA64VerifyAirFileRt(ap, rtTbls);
  }
}

/** CLI `--arch aarch64 --file <aln>` mode: verify AArch64 MIR at both `-O1` and `-O2`. */
/** @param {XaiCfgMap} cfg @param {string} td @caps (!io !fs-ro !exec !try) @returns {bigint} */
function xavA64RunFileMode(cfg, td, t0) {
  const comp = (cfg.get("compiler") ?? null);
  const lp = (cfg.get("file") ?? null);
  const lbl = xavFileLabel(cfg);
  if ((!al_truthy(xavFileExistsP(lp)))) {
    return xavFinish(td, t0, null, ("source file not found: " + lp));
  } else {
    const rtTbls = xavMakeRtTablesOpts((cfg.get("strict-unpriv") ?? null));
    const [ok1, m1, af1, mf1, mi1] = xavA64VerifyLispRt(comp, lp, td, "file_a64_o1", null, rtTbls);
    if ((ok1 === null)) {
      return xavFinish(td, t0, null, (lbl + " (AArch64 -O1): " + m1));
    } else {
      const [ok2, m2, af2, mf2, mi2] = xavA64VerifyLispRt(comp, lp, td, "file_a64_o2", true, rtTbls);
      if ((ok2 === null)) {
        return xavFinish(td, t0, null, (lbl + " (AArch64 -O2): " + m2));
      } else {
        return xavFinish(
          td,
          t0,
          true,
          ("file=" + lbl + " a64-o1(air_fns=" + al_str(af1) + ",mir_fns=" + al_str(mf1) + ",mir_insts=" + al_str(mi1) + ")" + " a64-o2(air_fns=" + al_str(af2) + ",mir_fns=" + al_str(mf2) + ",mir_insts=" + al_str(mi2) + ")")
        );
      }
    }
  }
}

