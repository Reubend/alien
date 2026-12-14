// [Alien pure view (js) | 52 fns, 0 structs | 0 effectful]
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
function al_sub(s, i, j) { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_div(a, b) { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * True for an accepted legacy prefix byte (lock, rep, segment and operand size). The address-size prefix `67` is
 * rejected: no emitter uses it and it changes the length of `moffs` and ModRM forms, so accepting it could desync.
 */
/** @param {bigint} b @returns {boolean} */
function xaXaoAeLegacyPfxP(b) {
  return (
    al_bool((b === 240n)) ||
    (
      al_bool((b === 242n)) ||
      (
        al_bool((b === 243n)) ||
        (
          al_bool((b === 46n)) ||
          (
            al_bool((b === 54n)) ||
            (
              al_bool((b === 62n)) ||
              (
                al_bool((b === 38n)) ||
                (al_bool((b === 100n)) || (al_bool((b === 101n)) || al_bool((b === 102n))))
              )
            )
          )
        )
      )
    )
  );
}

/**
 * Byte length of the ModRM operand (ModRM, SIB and displacement) at `p` of `t` bounded by `n`, as `(vec len dlen)`
 * with the displacement length, or nil when truncated.
 */
/** @param {string} tx @param {bigint} p @param {bigint} n @returns {unknown} */
function xaXaoAeModrm(tx, p, n) {
  if ((p >= n)) {
    return null;
  } else {
    const m = al_at(tx, p);
    const md = (m >> 6n);
    const rm = (m & 7n);
    const sib = (al_bool((!(md === 3n))) && al_bool((rm === 4n)));
    const base = ((al_truthy(sib) && (al_wrap((p + 1n)) < n)) ? (al_at(tx, al_wrap((p + 1n))) & 7n) : -1n);
    const dl = ((md === 3n) ? 0n : ((md === 1n) ? 1n : ((md === 2n) ? 4n : (((md === 0n) && (rm === 5n)) ? 4n : (((md === 0n) && al_truthy(sib) && (base === 5n)) ? 4n : 0n)))));
    const ln = al_wrap((1n + al_wrap(((al_truthy(sib) ? 1n : 0n) + dl))));
    if (((al_truthy(sib) && (al_wrap((p + 1n)) >= n)) || (al_wrap((p + ln)) > n))) {
      return null;
    } else {
      return [ln, dl];
    }
  }
}

/**
 * Operand shape of one-byte opcode `b` as `(vec modrm-p imm-len)` given REX.W `w` and an operand-size prefix `o16`,
 * or nil for an opcode invalid in 64-bit mode. A negative immediate length `-k` marks `F6`/`F7`, whose `/0` and `/1`
 * (`test`) carry a `k`-byte immediate. REX.W overrides `66`, so a 16-bit immediate needs `66` without REX.W; a
 * `66`-prefixed `E8`/`E9` (a `rel16` form) is rejected outright.
 */
/** @param {bigint} b @param {boolean} w @param {boolean} o16 @returns {unknown} */
function xaXaoAeOp1(b, w, o16) {
  const iz = ((al_truthy(o16) && (!al_truthy(w))) ? 2n : 4n);
  if ((b < 64n)) {
    const lo = (b & 7n);
    if (((b === 6n) ||
      (b === 7n) ||
      (b === 14n) ||
      (b === 22n) ||
      (b === 23n) ||
      (b === 30n) ||
      (b === 31n) ||
      (b === 39n) ||
      (b === 47n) ||
      (b === 55n) ||
      (b === 63n) ||
      (b === 15n))) {
      return null;
    } else if ((lo < 4n)) {
      return [true, 0n];
    } else if ((lo === 4n)) {
      return [null, 1n];
    } else if ((lo === 5n)) {
      return [null, iz];
    } else {
      return null;
    }
  } else if ((b < 80n)) {
    return null;
  } else if ((b < 96n)) {
    return [null, 0n];
  } else if ((b === 99n)) {
    return [true, 0n];
  } else if ((b === 104n)) {
    return [null, iz];
  } else if ((b === 105n)) {
    return [true, iz];
  } else if ((b === 106n)) {
    return [null, 1n];
  } else if ((b === 107n)) {
    return [true, 1n];
  } else if (((b >= 108n) && (b <= 111n))) {
    return [null, 0n];
  } else if (((b >= 112n) && (b <= 127n))) {
    return [null, 1n];
  } else if (((b === 128n) || (b === 131n))) {
    return [true, 1n];
  } else if ((b === 129n)) {
    return [true, iz];
  } else if (((b >= 132n) && (b <= 143n))) {
    return [true, 0n];
  } else if (((b >= 144n) && (b <= 153n))) {
    return [null, 0n];
  } else if (((b >= 155n) && (b <= 159n))) {
    return [null, 0n];
  } else if (((b >= 160n) && (b <= 163n))) {
    return [null, 8n];
  } else if (((b >= 164n) && (b <= 167n))) {
    return [null, 0n];
  } else if ((b === 168n)) {
    return [null, 1n];
  } else if ((b === 169n)) {
    return [null, iz];
  } else if (((b >= 170n) && (b <= 175n))) {
    return [null, 0n];
  } else if (((b >= 176n) && (b <= 183n))) {
    return [null, 1n];
  } else if (((b >= 184n) && (b <= 191n))) {
    return [null, (al_truthy(w) ? 8n : iz)];
  } else if (((b === 192n) || (b === 193n) || (b === 198n))) {
    return [true, 1n];
  } else if ((b === 194n)) {
    return [null, 2n];
  } else if ((b === 195n)) {
    return [null, 0n];
  } else if ((b === 199n)) {
    return [true, iz];
  } else if ((b === 200n)) {
    return [null, 3n];
  } else if (((b === 201n) || (b === 203n) || (b === 204n) || (b === 207n))) {
    return [null, 0n];
  } else if ((b === 202n)) {
    return [null, 2n];
  } else if ((b === 205n)) {
    return [null, 1n];
  } else if (((b >= 208n) && (b <= 211n))) {
    return [true, 0n];
  } else if ((b === 215n)) {
    return [null, 0n];
  } else if (((b >= 216n) && (b <= 223n))) {
    return [true, 0n];
  } else if (((b >= 224n) && (b <= 231n))) {
    return [null, 1n];
  } else if (((b === 232n) || (b === 233n))) {
    if (al_truthy(o16)) {
      return null;
    } else {
      return [null, 4n];
    }
  } else if ((b === 235n)) {
    return [null, 1n];
  } else if (((b >= 236n) && (b <= 239n))) {
    return [null, 0n];
  } else if (((b === 241n) || (b === 244n) || (b === 245n))) {
    return [null, 0n];
  } else if ((b === 246n)) {
    return [true, -1n];
  } else if ((b === 247n)) {
    return [true, al_wrap((0n - iz))];
  } else if (((b >= 248n) && (b <= 253n))) {
    return [null, 0n];
  } else if (((b === 254n) || (b === 255n))) {
    return [true, 0n];
  } else {
    return null;
  }
}

/**
 * Operand shape of two-byte opcode `0F b` (as xa-xao-ae-op1; 0F 38 / 0F 3A are handled by the caller), or nil for
 * an opcode outside the accepted set (system, invalid or unused encodings) or a `66`-prefixed `jcc rel16`.
 */
/** @param {bigint} b @param {boolean} o16 @returns {unknown} */
function xaXaoAeOp2(b, o16) {
  if ((al_truthy(o16) && (b >= 128n) && (b <= 143n))) {
    return null;
  } else if (((b === 5n) || (b === 11n) || (b === 49n) || (b === 162n) || (b === 119n))) {
    return [null, 0n];
  } else if ((b === 1n)) {
    return [true, 0n];
  } else if ((b === 13n)) {
    return [true, 0n];
  } else if (((b >= 16n) && (b <= 31n))) {
    return [true, 0n];
  } else if (((b >= 40n) && (b <= 47n))) {
    return [true, 0n];
  } else if (((b >= 64n) && (b <= 79n))) {
    return [true, 0n];
  } else if (((b >= 80n) && (b <= 111n))) {
    return [true, 0n];
  } else if (((b >= 112n) && (b <= 115n))) {
    return [true, 1n];
  } else if (((b >= 116n) && (b <= 118n))) {
    return [true, 0n];
  } else if (((b >= 124n) && (b <= 127n))) {
    return [true, 0n];
  } else if (((b >= 128n) && (b <= 143n))) {
    return [null, 4n];
  } else if (((b >= 144n) && (b <= 159n))) {
    return [true, 0n];
  } else if (((b === 163n) || (b === 165n) || (b === 171n) || (b === 173n) || (b === 174n) || (b === 175n))) {
    return [true, 0n];
  } else if (((b === 164n) ||
    (b === 172n) ||
    (b === 186n) ||
    (b === 194n) ||
    (b === 196n) ||
    (b === 197n) ||
    (b === 198n))) {
    return [true, 1n];
  } else if (((b === 176n) || (b === 177n) || (b === 179n) || (b === 182n) || (b === 183n) || (b === 184n))) {
    return [true, 0n];
  } else if (((b >= 187n) && (b <= 193n))) {
    return [true, 0n];
  } else if (((b === 195n) || (b === 199n))) {
    return [true, 0n];
  } else if (((b >= 200n) && (b <= 207n))) {
    return [null, 0n];
  } else if (((b >= 208n) && (b <= 254n))) {
    return [true, 0n];
  } else {
    return null;
  }
}

/**
 * Decoded instruction (see the section comment) from the operand shape `sh` of the opcode whose last byte sits at
 * `q - 1` (`op` its class), the instruction starting at `s`; nil when truncated, past 15 bytes, or invalid (`FF /7`,
 * `FE /2..7`, `8F /1..7`, `C6`/`C7` with a nonzero reg).
 */
/** @param {string} tx @param {bigint} s @param {bigint} q @param {bigint} n @param {bigint} op @returns {unknown} */
function xaXaoAeFinish(tx, s, q, n, sh, op) {
  if ((sh === null)) {
    return null;
  } else {
    const mr = (al_truthy(al_at(sh, 0n)) ? xaXaoAeModrm(tx, q, n) : null);
    const reg = ((al_truthy(al_at(sh, 0n)) && (q < n)) ? ((al_at(tx, q) >> 3n) & 7n) : 0n);
    const bad = al_or(
      (al_truthy(al_at(sh, 0n)) ? al_bool((mr === null)) : null),
      () => (
        (al_bool((op === 255n)) && al_bool((reg === 7n))) ||
        (
          (al_bool((op === 254n)) && al_bool((reg > 1n))) ||
          (
            (al_bool((op === 143n)) && al_bool((reg > 0n))) ||
            ((al_bool((op === 198n)) || al_bool((op === 199n))) && al_bool((reg > 0n)))
          )
        )
      )
    );
    const ml = ((mr === null) ? 0n : al_at(mr, 0n));
    const il0 = al_at(sh, 1n);
    const il = ((il0 < 0n) ? ((reg <= 1n) ? al_wrap((0n - il0)) : 0n) : il0);
    const e = al_wrap((q + al_wrap((ml + il))));
    if ((al_truthy(bad) || (e > n) || (al_wrap((e - s)) > 15n))) {
      return null;
    } else {
      return [
        s,
        al_wrap((e - s)),
        (((mr === null) || (al_at(mr, 1n) === 0n)) ? -1n : al_wrap((al_wrap((q + ml)) - al_at(mr, 1n)))),
        ((mr === null) ? 0n : al_at(mr, 1n)),
        ((il === 0n) ? -1n : al_wrap((q + ml))),
        il,
        op
      ];
    }
  }
}

/** Decoded VEX instruction at `s` whose VEX prefix byte (`C4` or `C5`) sits at `p`, or nil. */
/** @param {string} tx @param {bigint} s @param {bigint} p @param {bigint} n @returns {unknown} */
function xaXaoAeVex(tx, s, p, n) {
  const c4 = al_bool((al_at(tx, p) === 196n));
  const mp = ((!al_truthy(c4)) ? 1n : ((al_wrap((p + 1n)) < n) ? (al_at(tx, al_wrap((p + 1n))) & 31n) : -1n));
  const o = al_wrap((p + (al_truthy(c4) ? 3n : 2n)));
  if (((mp < 1n) || (mp > 3n) || (o >= n))) {
    return null;
  } else {
    const b = al_at(tx, o);
    const nomr = (al_bool((mp === 1n)) && al_bool((b === 119n)));
    const imm = (
      al_bool((mp === 3n)) ||
      (
        al_bool((mp === 1n)) &&
        (
          (al_bool((b >= 112n)) && al_bool((b <= 115n))) ||
          (
            al_bool((b === 194n)) ||
            (al_bool((b === 196n)) || (al_bool((b === 197n)) || al_bool((b === 198n))))
          )
        )
      )
    );
    return xaXaoAeFinish(tx, s, al_wrap((o + 1n)), n, [al_bool((!al_truthy(nomr))), (al_truthy(imm) ? 1n : 0n)], al_wrap((512n + b)));
  }
}

/**
 * Decoded EVEX (AVX-512) instruction at `s` whose `62` prefix byte sits at `p`: three payload bytes, an opcode in map
 * 1, 2 or 3 (`0F`, `0F38`, `0F3A`), a ModRM operand (a compressed `disp8*N` is still one byte), and an `imm8` for map 3
 * and the immediate forms of map 1 (map 2 has none); nil otherwise, so the unused `MAP5`/`MAP6` fail closed.
 */
/** @param {string} tx @param {bigint} s @param {bigint} p @param {bigint} n @returns {unknown} */
function xaXaoAeEvex(tx, s, p, n) {
  if ((al_wrap((p + 4n)) >= n)) {
    return null;
  } else {
    const p0 = al_at(tx, al_wrap((p + 1n)));
    const p1 = al_at(tx, al_wrap((p + 2n)));
    const mp = (p0 & 7n);
    const b = al_at(tx, al_wrap((p + 4n)));
    const imm = (
      al_bool((mp === 3n)) ||
      (
        al_bool((mp === 1n)) &&
        (
          (al_bool((b >= 112n)) && al_bool((b <= 115n))) ||
          (
            al_bool((b === 194n)) ||
            (al_bool((b === 196n)) || (al_bool((b === 197n)) || al_bool((b === 198n))))
          )
        )
      )
    );
    if (((!((p0 & 12n) === 0n)) || ((p1 & 4n) === 0n) || (!((mp === 1n) || (mp === 2n) || (mp === 3n))))) {
      return null;
    } else {
      return xaXaoAeFinish(tx, s, al_wrap((p + 5n)), n, [true, (al_truthy(imm) ? 1n : 0n)], al_wrap((1280n + b)));
    }
  }
}

/** Decoded instruction at offset `s` of text `t` (length `n`), or nil for an unknown, invalid or truncated encoding. */
/** @param {string} tx @param {bigint} s @param {bigint} n @returns {unknown} */
function xaXaoAeDecode(tx, s, n) {
  return xaXaoAeDecodePfx(tx, s, s, n, null, null, 0n);
}

/** Prefix scan of xa-xao-ae-decode at `p` (`o16` operand-size prefix seen, `rex` the REX byte or nil, `k` prefixes). */
/** @param {string} tx @param {bigint} s @param {bigint} p @param {bigint} n @param {boolean} o16 @param {bigint} k @returns {unknown} */
function xaXaoAeDecodePfx(tx, s, p, n, o16, rex, k) {
  if (((p >= n) || (k > 14n))) {
    return null;
  } else {
    const b = al_at(tx, p);
    if (((rex === null) && al_truthy(xaXaoAeLegacyPfxP(b)))) {
      return xaXaoAeDecodePfx(tx, s, al_wrap((p + 1n)), n, (al_truthy(o16) ? o16 : al_bool((b === 102n))), null, al_wrap((k + 1n)));
    } else if (((rex === null) && (b >= 64n) && (b <= 79n))) {
      return xaXaoAeDecodePfx(tx, s, al_wrap((p + 1n)), n, o16, b, al_wrap((k + 1n)));
    } else if (((b === 196n) || (b === 197n))) {
      if (((!(rex === null)) || (k > 0n))) {
        return null;
      } else {
        return xaXaoAeVex(tx, s, p, n);
      }
    } else if ((b === 98n)) {
      if (((!(rex === null)) || (k > 0n))) {
        return null;
      } else {
        return xaXaoAeEvex(tx, s, p, n);
      }
    } else if ((b === 15n)) {
      return xaXaoAeDecode0f(tx, s, al_wrap((p + 1n)), n, o16);
    } else {
      return xaXaoAeFinish(tx, s, al_wrap((p + 1n)), n, xaXaoAeOp1(b, (al_bool((!(rex === null))) && al_bool(((rex & 8n) === 8n))), o16), b);
    }
  }
}

/** Two- and three-byte (`0F 38`, `0F 3A`) opcodes whose `0F` escape ends at `p` (`o16`: a `66` prefix was seen). */
/** @param {string} tx @param {bigint} s @param {bigint} p @param {bigint} n @param {boolean} o16 @returns {unknown} */
function xaXaoAeDecode0f(tx, s, p, n, o16) {
  if ((p >= n)) {
    return null;
  } else {
    const b = al_at(tx, p);
    if ((b === 56n)) {
      if ((al_wrap((p + 1n)) >= n)) {
        return null;
      } else {
        return xaXaoAeFinish(tx, s, al_wrap((p + 2n)), n, [true, 0n], al_wrap((768n + al_at(tx, al_wrap((p + 1n))))));
      }
    } else if ((b === 58n)) {
      if ((al_wrap((p + 1n)) >= n)) {
        return null;
      } else {
        return xaXaoAeFinish(tx, s, al_wrap((p + 2n)), n, [true, 1n], al_wrap((1024n + al_at(tx, al_wrap((p + 1n))))));
      }
    } else {
      return xaXaoAeFinish(tx, s, al_wrap((p + 1n)), n, xaXaoAeOp2(b, o16), al_wrap((256n + b)));
    }
  }
}

/**
 * Linear decode of `t` from offset `s` to exactly `n`: `(vec insts nil)` with the instructions in order (a vector), or
 * `(vec nil off)` with the offset of the first byte no valid instruction covers.
 */
/** @param {string} tx @param {bigint} s @param {bigint} n @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xaXaoAeDecodeAll(tx, s, n, acc) {
  if ((s >= n)) {
    return [vec(...reverse(acc)), null];
  } else {
    const ins = xaXaoAeDecode(tx, s, n);
    if ((ins === null)) {
      return [null, s];
    } else {
      return xaXaoAeDecodeAll(tx, al_wrap((s + al_at(ins, 1n))), n, cons(ins, acc));
    }
  }
}

/** Index of the decoded instruction (of `iv`, sorted by start) containing byte offset `off`, else -1. */
/** @param {readonly unknown[]} iv @param {bigint} off @param {bigint} lo @param {bigint} hi @returns {bigint} */
function xaXaoAeFind(iv, off, lo, hi) {
  if ((lo > hi)) {
    return -1n;
  } else {
    const mid = al_wrap(al_div(al_wrap((lo + hi)), 2n));
    const ins = al_at(iv, mid);
    const s = al_at(ins, 0n);
    if ((off < s)) {
      return xaXaoAeFind(iv, off, lo, al_wrap((mid - 1n)));
    } else if ((off >= al_wrap((s + al_at(ins, 1n))))) {
      return xaXaoAeFind(iv, off, al_wrap((mid + 1n)), hi);
    } else {
      return mid;
    }
  }
}

/** True when `off` is the start of a decoded instruction of `iv`. */
/** @param {readonly unknown[]} iv @param {bigint} off @returns {boolean} */
function xaXaoAeBoundaryP(iv, off) {
  const k = xaXaoAeFind(iv, off, 0n, al_wrap((al_len(iv) - 1n)));
  return (al_bool((k >= 0n)) && al_bool((al_at(al_at(iv, k), 0n) === off)));
}

/** True when the 4-byte field at `off` is exactly the displacement or the 32-bit immediate of one decoded instruction. */
/** @param {readonly unknown[]} iv @param {bigint} off @returns {boolean} */
function xaXaoAeFieldOkP(iv, off) {
  const k = xaXaoAeFind(iv, off, 0n, al_wrap((al_len(iv) - 1n)));
  return (
    (k >= 0n)
      ? (() => {
        const ins = al_at(iv, k);
        return (
          (al_bool((al_at(ins, 2n) === off)) && al_bool((al_at(ins, 3n) === 4n))) ||
          (al_bool((al_at(ins, 4n) === off)) && al_bool((al_at(ins, 5n) === 4n)))
        );
      })()
      : null
  );
}

/** True when the field at `off` is the `rel32` of a 5-byte unprefixed `E8` / `E9` that starts at `off - 1`. */
/** @param {readonly unknown[]} iv @param {bigint} off @returns {boolean} */
function xaXaoAeDirectP(iv, off) {
  const k = xaXaoAeFind(iv, off, 0n, al_wrap((al_len(iv) - 1n)));
  return (
    (k >= 0n)
      ? (() => {
        const ins = al_at(iv, k);
        return (
          al_bool((al_at(ins, 0n) === al_wrap((off - 1n)))) &&
          (
            al_bool((al_at(ins, 1n) === 5n)) &&
            (al_bool((al_at(ins, 6n) === 232n)) || al_bool((al_at(ins, 6n) === 233n)))
          )
        );
      })()
      : null
  );
}

/** Index of `sym` in the packed external symbol table `bin` (`[u32 slen, bytes]*`) from position `pos`, else -1. */
/** @param {string} bin @param {bigint} pos @param {bigint} n @param {bigint} k @param {string} sym_2 @returns {bigint} */
function xaXaoAeSymIdx(bin, pos, n, k, sym_2) {
  if ((pos >= n)) {
    return -1n;
  } else {
    const [s, npos] = xalReadStrAt(bin, pos);
    if (al_equal(s, sym_2)) {
      return k;
    } else {
      return xaXaoAeSymIdx(bin, npos, n, al_wrap((k + 1n)), sym_2);
    }
  }
}

/**
 * Offsets (raw packed offset words) of the `[u32 off, u32 target]` relocations of `rbin` (from `pos`) whose target
 * code is the external symbol index `k`.
 */
/** @param {string} rbin @param {bigint} pos @param {bigint} k @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xaXaoAeRelsTo(rbin, pos, k, acc) {
  if ((al_wrap((pos + 8n)) > al_len(rbin))) {
    return reverse(acc);
  } else {
    return xaXaoAeRelsTo(rbin, al_wrap((pos + 8n)), k, ((bytesU32At(rbin, al_wrap((pos + 4n))) === k) ? cons(bytesU32At(rbin, pos), acc) : acc));
  }
}

/** Every relocation field offset of the packed text relocation table `rbin` (x86-64: raw offsets). */
/** @param {string} rbin @param {bigint} pos @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xaXaoAeAllOffs(rbin, pos, acc) {
  if ((al_wrap((pos + 8n)) > al_len(rbin))) {
    return reverse(acc);
  } else {
    return xaXaoAeAllOffs(rbin, al_wrap((pos + 8n)), cons(bytesU32At(rbin, pos), acc));
  }
}

/** Local `.text` targets (`bit31` set, section 0) of the relocations of `rbin` (text or cdata), as offsets. */
/** @param {string} rbin @param {bigint} pos @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xaXaoAeLocalTextTgts(rbin, pos, acc) {
  if ((al_wrap((pos + 8n)) > al_len(rbin))) {
    return acc;
  } else {
    const tc = bytesU32At(rbin, al_wrap((pos + 4n)));
    return xaXaoAeLocalTextTgts(rbin, al_wrap((pos + 8n)), (
      ((((tc >> 31n) & 1n) === 1n) && (((tc >> 29n) & 3n) === 0n))
        ? cons((tc & 536870911n), acc)
        : acc
    ));
  }
}

/**
 * Offsets of the global definitions of the packed table `bin` (`[u32 off, u32 slen, sym]*`), returning `(vec ok offs)`
 * and failing closed (`ok = nil`) on truncated headers or overflowing `slen` instead of silently dropping entries.
 */
/** @param {string} bin @param {bigint} pos @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xaXaoAeDefOffs(bin, pos, acc) {
  const n = al_len(bin);
  if ((pos === n)) {
    return [true, acc];
  } else if ((al_wrap((pos + 8n)) > n)) {
    return [null, null];
  } else {
    const slen = bytesU32At(bin, al_wrap((pos + 4n)));
    if (((slen < 0n) || (slen > al_wrap((n - al_wrap((pos + 8n))))))) {
      return [null, null];
    } else {
      return xaXaoAeDefOffs(bin, al_wrap((al_wrap((pos + 8n)) + slen)), cons(bytesU32At(bin, pos), acc));
    }
  }
}

/** First offset of `offs` that is not a decoded instruction boundary of `iv`, else -1. */
/** @param {readonly unknown[]} iv @param {readonly unknown[]} offs @returns {bigint} */
function xaXaoAeOffNotBoundary(iv, offs) {
  if ((offs === null)) {
    return -1n;
  } else if (al_truthy(xaXaoAeBoundaryP(iv, head(offs)))) {
    return xaXaoAeOffNotBoundary(iv, tail(offs));
  } else {
    return head(offs);
  }
}

/** First relocation field offset of `offs` not lying on a decoded displacement or 32-bit immediate, else -1. */
/** @param {readonly unknown[]} iv @param {readonly unknown[]} offs @returns {bigint} */
function xaXaoAeFieldBad(iv, offs) {
  if ((offs === null)) {
    return -1n;
  } else if (al_truthy(xaXaoAeFieldOkP(iv, head(offs)))) {
    return xaXaoAeFieldBad(iv, tail(offs));
  } else {
    return head(offs);
  }
}

/**
 * Diagnostic (or nil) of the x86-64 text layout of object `obj` (steps 1 to 3 of Section 7.4): one uninterrupted
 * linear decode of `[0, |text|)`, every text definition and local text target on a decoded boundary, and every
 * `text-rel32` field wholly inside one instruction's displacement or immediate. Also returns the decode: `(vec err iv)`.
 */
/** @param {readonly unknown[]} obj @returns {readonly unknown[]} */
function xaXaoAeX64Layout(obj) {
  const tx = al_at(obj, 3n);
  const d = xaXaoAeDecodeAll(tx, 0n, al_len(tx), null);
  const oid = al_str(al_at(obj, 0n));
  if ((al_at(d, 0n) === null)) {
    return [
      ("Link error: " + (oid + (": .text does not decode as one linear instruction chain at offset " + al_str(al_at(d, 1n))))),
      null
    ];
  } else {
    const iv = al_at(d, 0n);
    const dr = xaXaoAeDefOffs(al_at(obj, 7n), 0n, xaXaoAeLocalTextTgts(al_at(obj, 11n), 0n, xaXaoAeLocalTextTgts(al_at(obj, 12n), 0n, null)));
    const defsOk = al_at(dr, 0n);
    const nb = (al_truthy(defsOk) ? xaXaoAeOffNotBoundary(iv, al_at(dr, 1n)) : -1n);
    const fb = (
      (al_truthy(defsOk) && (nb < 0n))
        ? xaXaoAeFieldBad(iv, xaXaoAeAllOffs(al_at(obj, 11n), 0n, null))
        : -1n
    );
    if ((!al_truthy(defsOk))) {
      return [("Link error: " + (oid + ": malformed or truncated text_defs table")), iv];
    } else if ((nb >= 0n)) {
      return [
        ("Link error: " + (oid + (": text definition at " + (al_str(nb) + " is not on a decoded instruction boundary")))),
        iv
      ];
    } else if ((fb >= 0n)) {
      return [
        ("Link error: " + (oid + (": text relocation at " + (al_str(fb) + " splits a decoded instruction")))),
        iv
      ];
    } else {
      return [null, iv];
    }
  }
}

/** Diagnostic (or nil) for the relocation fields `offs` of `obj` against a worker alias on x86-64 (step 4). */
/** @param {readonly unknown[]} iv @param {readonly unknown[]} offs @param {string} oid @param {string} sym_2 @returns {unknown} */
function xaXaoAeX64Direct(iv, offs, oid, sym_2) {
  if ((offs === null)) {
    return null;
  } else if (al_truthy(xaXaoAeDirectP(iv, head(offs)))) {
    return xaXaoAeX64Direct(iv, tail(offs), oid, sym_2);
  } else {
    return ("Link error: relocation against guard-eliding worker alias " + (sym_2 + (" in " + (oid + (" at " + (al_str(head(offs)) + " is not the rel32 of a direct call or jump"))))));
  }
}

/**
 * Diagnostic (or nil) for the packed AArch64 relocations `raws` of `obj` against a worker alias: kind `CALL26` (0) on
 * a `bl` word or `JUMP26` (1) on a `b` word, 4-aligned and inside `.text`; `ADR21`, `ABS64` and mismatches fail.
 */
/** @param {string} tx @param {readonly unknown[]} raws @param {string} oid @param {string} sym_2 @returns {unknown} */
function xaXaoAeA64Direct(tx, raws, oid, sym_2) {
  if ((raws === null)) {
    return null;
  } else {
    const raw = head(raws);
    const kind = (raw >> 29n);
    const off = (raw & 536870911n);
    const w = ((((off & 3n) === 0n) && (al_wrap((off + 4n)) <= al_len(tx))) ? bytesU32At(tx, off) : -1n);
    const top = ((w < 0n) ? -1n : (w & 4227858432n));
    const ok = (
      (al_bool((kind === 0n)) && al_bool((top === 2483027968n))) ||
      (al_bool((kind === 1n)) && al_bool((top === 335544320n)))
    );
    if (al_truthy(ok)) {
      return xaXaoAeA64Direct(tx, tail(raws), oid, sym_2);
    } else {
      return ("Link error: AArch64 relocation against guard-eliding worker alias " + (sym_2 + (" in " + (oid + " is not a CALL26 bl or JUMP26 b"))));
    }
  }
}

/**
 * Emitter descriptor (`abi-desc`) the provider object `prov` carries for worker alias `sym`, or nil. The object
 * format has no descriptor slot before W13-Z (B's `xa-air-dual-abi-desc` emits none), so every lookup fails closed.
 */
/** @param {readonly unknown[]} prov @param {string} sym_2 @returns {unknown} */
function xaXaoAeProviderDesc(prov, sym_2) {
  return null;
}

/** Cached x86-64 layout lookup for object `obj` (index `oi`), decoding `.text` at most once per object index. */
/** @param {bigint} oi @param {readonly unknown[]} obj @param {ReadonlyMap<bigint, readonly unknown[]>} lcache @returns {[readonly unknown[], ReadonlyMap<bigint, readonly unknown[]>]} */
function xaXaoAeX64LayoutCached(oi, obj, lcache) {
  if (lcache.has(oi)) {
    return [(lcache.get(oi) ?? null), lcache];
  } else {
    const lay = xaXaoAeX64Layout(obj);
    return [lay, mapPut(lcache, oi, lay)];
  }
}

/** Memoized diagnostic (or nil) plus updated layout cache for relocations against worker alias `sym` in `obj` (`oi`). */
/** @param {string} sym_2 @param {bigint} oi @param {readonly unknown[]} obj @param {readonly unknown[]} ctx @param {ReadonlyMap<bigint, readonly unknown[]>} lcache @returns {[unknown, ReadonlyMap<bigint, readonly unknown[]>]} */
function xaXaoAeRelDiagCached(sym_2, oi, obj, ctx, lcache) {
  const k = xaXaoAeSymIdx(al_at(obj, 13n), 0n, al_len(al_at(obj, 13n)), 0n, sym_2);
  const trels = ((k < 0n) ? null : xaXaoAeRelsTo(al_at(obj, 11n), 0n, k, null));
  const crels = ((k < 0n) ? null : xaXaoAeRelsTo(al_at(obj, 12n), 0n, k, null));
  const owner = ((al_at(ctx, 2n)).get(sym_2) ?? null);
  const oid = al_str(al_at(obj, 0n));
  const isA64 = al_at(ctx, 1n);
  if (pairp(crels)) {
    return [("Link error: data relocation against guard-eliding worker alias " + (sym_2 + (" in " + oid))), lcache];
  } else if ((owner === null)) {
    return [("Link error: guard-eliding worker alias " + (sym_2 + " has no defining object")), lcache];
  } else if ((owner === oi)) {
    return [("Link error: object " + (oid + (" references its own worker alias " + sym_2))), lcache];
  } else if (al_truthy(isA64)) {
    const derr = xaXaoAeA64Direct(al_at(obj, 3n), trels, oid, sym_2);
    if (al_truthy(derr)) {
      return [derr, lcache];
    } else {
      return xaXaoAeProviderDiagCached(sym_2, owner, ctx, lcache);
    }
  } else {
    const [lay, lc1] = xaXaoAeX64LayoutCached(oi, obj, lcache);
    const derr = al_or(al_at(lay, 0n), () => xaXaoAeX64Direct(al_at(lay, 1n), trels, oid, sym_2));
    if (al_truthy(derr)) {
      return [derr, lc1];
    } else {
      return xaXaoAeProviderDiagCached(sym_2, owner, ctx, lc1);
    }
  }
}

/** Memoized diagnostic (or nil) plus updated layout cache for the provider object `owner` of worker alias `sym`. */
/** @param {string} sym_2 @param {bigint} owner @param {readonly unknown[]} ctx @param {ReadonlyMap<bigint, readonly unknown[]>} lcache @returns {[unknown, ReadonlyMap<bigint, readonly unknown[]>]} */
function xaXaoAeProviderDiagCached(sym_2, owner, ctx, lcache) {
  const prov = xaXaoAeObjAt(al_at(ctx, 0n), owner);
  if ((prov === null)) {
    return [("Link error: provider of guard-eliding worker alias " + (sym_2 + " is not linked")), lcache];
  } else if ((!(al_truthy(al_at(ctx, 1n))))) {
    const [lay, lc1] = xaXaoAeX64LayoutCached(owner, prov, lcache);
    if (stringp(al_at(lay, 0n))) {
      return [al_at(lay, 0n), lc1];
    } else if ((xaXaoAeProviderDesc(prov, sym_2) === null)) {
      return [("Link error: stale abi-entry for " + (sym_2 + ("; rebuild " + (al_str(al_at(prov, 0n)) + " importers (provider has no abi-desc)")))), lc1];
    } else {
      return [null, lc1];
    }
  } else if ((xaXaoAeProviderDesc(prov, sym_2) === null)) {
    return [("Link error: stale abi-entry for " + (sym_2 + ("; rebuild " + (al_str(al_at(prov, 0n)) + " importers (provider has no abi-desc)")))), lcache];
  } else {
    return [null, lcache];
  }
}

/** Linked object with index `oi` among `iobjs`, else nil. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {bigint} oi @returns {unknown} */
function xaXaoAeObjAt(iobjs, oi) {
  if ((iobjs === null)) {
    return null;
  } else if ((head(head(iobjs)) === oi)) {
    return tail(head(iobjs));
  } else {
    return xaXaoAeObjAt(tail(iobjs), oi);
  }
}

/**
 * True when every `M` line of the XIF1 interface `text` from position `pos` that holds an `abi-entry` form (head in
 * any case, any spacing) is exactly one well-formed current record (xa-xao-abi-entry-form-ok-p); other lines are left
 * to the interface parser.
 */
/** @param {string} text @param {bigint} pos @returns {boolean} */
function xaXaoAbiEntryCheckAt(text, pos) {
  if ((pos >= al_len(text))) {
    return true;
  } else {
    const le0 = stringFind(text, "\n", pos);
    const le = ((le0 < 0n) ? al_len(text) : le0);
    return (
      al_truthy(xaXaoAeLineOkP(text, pos, le))
        ? xaXaoAbiEntryCheckAt(text, al_wrap((le + 1n)))
        : null
    );
  }
}

/** True unless line `[s, e)` of an interface is an `M` line naming an `abi-entry` that is not one valid record. */
/** @param {string} text @param {bigint} s @param {bigint} e @returns {boolean} */
function xaXaoAeLineOkP(text, s, e) {
  const mP = ((al_wrap((e - s)) > 2n) ? stringEqAt(text, s, "M ") : null);
  const body = (al_truthy(mP) ? xalXifUnescLine(text, al_wrap((s + 2n)), e) : null);
  const r = (stringp(body) ? tryParseLisp(body) : null);
  const fs = ((vecp(r) && al_eq(al_at(r, 0n), sym("ok"))) ? al_at(r, 1n) : null);
  if ((!al_truthy(xaXaoAeAnyEntryP(fs)))) {
    return true;
  } else if (pairp(tail(fs))) {
    return null;
  } else {
    return xaXaoAbiEntryFormOkP(head(fs));
  }
}

/** True when a form of `fs` is a list whose head symbol is `abi-entry` in any case. */
/** @returns {boolean} */
function xaXaoAeAnyEntryP(fs) {
  if ((!pairp(fs))) {
    return null;
  } else if ((pairp(head(fs)) &&
    symbolp(head(head(fs))) &&
    al_equal(stringDowncase(al_str(head(head(fs)))), "abi-entry"))) {
    return true;
  } else {
    return xaXaoAeAnyEntryP(tail(fs));
  }
}

/** Field `(k ...)` (head compared in lower case) of the record field list `fs`, else nil. */
/** @param {string} k @returns {unknown} */
function xaXaoAeField(fs, k) {
  if ((!pairp(fs))) {
    return null;
  } else if ((pairp(head(fs)) &&
    symbolp(head(head(fs))) &&
    al_equal(stringDowncase(al_str(head(head(fs)))), k))) {
    return head(fs);
  } else {
    return xaXaoAeField(tail(fs), k);
  }
}

/** True when every field of `fs` is a proper list with one of the nine record heads and no head repeats. */
/** @returns {boolean} */
function xaXaoAeFieldsOkP(fs, seen) {
  if ((fs === null)) {
    return al_bool((al_len(seen) === 9n));
  } else if ((!(pairp(fs) &&
    pairp(head(fs)) &&
    al_truthy(xalXifProperListP(head(fs))) &&
    symbolp(head(head(fs)))))) {
    return null;
  } else {
    const h = stringDowncase(al_str(head(head(fs))));
    return (
      (!seen.has(h))
        ? (
          (al_equal(h, "abi") ||
            al_equal(h, "provider") ||
            al_equal(h, "target") ||
            al_equal(h, "opts") ||
            al_equal(h, "obj") ||
            al_equal(h, "worker-kind") ||
            al_equal(h, "params") ||
            al_equal(h, "rets") ||
            al_equal(h, "dropped-guards"))
            ? xaXaoAeFieldsOkP(tail(fs), mapPut(seen, h, true))
            : null
        )
        : null
    );
  }
}

/** True when field `f` is `(k "<non-empty string>")`. */
/** @returns {boolean} */
function xaXaoAeStr1P(f) {
  return (
    pairp(f) &&
    (
      pairp(tail(f)) &&
      (
        al_bool((tail(tail(f)) === null)) &&
        (stringp(nth(1n, f)) && al_bool((al_len(nth(1n, f)) > 0n)))
      )
    )
  );
}

/** True when every element of `xs` is a rep symbol `val`, `i64` or `f64`. */
/** @returns {boolean} */
function xaXaoAeRepsP(xs) {
  if ((xs === null)) {
    return true;
  } else if ((!(pairp(xs) && symbolp(head(xs))))) {
    return null;
  } else if (al_truthy((() => {
    const r = al_str(head(xs));
    return (al_equal(r, "val") || (al_equal(r, "i64") || al_equal(r, "f64")));
  })())) {
    return xaXaoAeRepsP(tail(xs));
  } else {
    return null;
  }
}

/** True when every element of `xs` is a dropped guard `(I FACT)` with a fixnum `I >= 0`. */
/** @returns {boolean} */
function xaXaoAeGuardsP(xs) {
  if ((xs === null)) {
    return true;
  } else if ((!(pairp(xs) && pairp(head(xs)) && pairp(tail(head(xs))) && (tail(tail(head(xs))) === null)))) {
    return null;
  } else if ((numberp(head(head(xs))) && (!f64p(head(head(xs)))) && (head(head(xs)) >= 0n))) {
    return xaXaoAeGuardsP(tail(xs));
  } else {
    return null;
  }
}

/** True when `s` is 64 lowercase hex digits. */
/** @returns {boolean} */
function xaXaoAeHex64P(s) {
  return (stringp(s) ? ((al_len(s) === 64n) ? xaXaoAeHexFromP(s, 0n) : null) : null);
}

/** True when bytes `i..` of `s` are lowercase hex digits. */
/** @param {string} s @param {bigint} i @returns {boolean} */
function xaXaoAeHexFromP(s, i) {
  if ((i >= al_len(s))) {
    return true;
  } else if (al_truthy((() => {
    const c = al_at(s, i);
    return ((al_bool((c >= 48n)) && al_bool((c <= 57n))) || (al_bool((c >= 97n)) && al_bool((c <= 102n))));
  })())) {
    return xaXaoAeHexFromP(s, al_wrap((i + 1n)));
  } else {
    return null;
  }
}

/** Lowercase hex text of bytes `[i, n)` of the byte string `b`. */
/** @param {string} b @param {bigint} i @param {bigint} n @param {readonly unknown[]} acc @returns {string} */
function xaXaoAeHex(b, i, n, acc) {
  if ((i >= n)) {
    return bytesConcat(reverse(acc));
  } else {
    return xaXaoAeHex(b, al_wrap((i + 1n)), n, cons(
      al_sub("0123456789abcdef", (al_at(b, i) & 15n), al_wrap(((al_at(b, i) & 15n) + 1n))),
      cons(al_sub("0123456789abcdef", (al_at(b, i) >> 4n), al_wrap(((al_at(b, i) >> 4n) + 1n))), acc)
    ));
  }
}

/** Record fields `fs` without the `obj` field, in order. */
/** @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xaXaoAeNoObj(fs, acc) {
  if ((fs === null)) {
    return reverse(acc);
  } else if ((pairp(head(fs)) && al_equal(stringDowncase(al_str(head(head(fs)))), "obj"))) {
    return xaXaoAeNoObj(tail(fs), acc);
  } else {
    return xaXaoAeNoObj(tail(fs), cons(head(fs), acc));
  }
}

/**
 * Alias `__air_w_<h16>_<name>` recomputed from record `f` with the builtin `sha256` over the same canonical text the
 * compiler hashes (xa-xif-abi-entry-h16: the record without its worker symbol and `obj`, provider identity included).
 */
/** @returns {string} */
function xaXaoAeAlias(f) {
  const d = sha256(formatSexp(cons(sym("abi-entry"), cons(nth(1n, f), xaXaoAeNoObj(tail(tail(tail(f))), null)))));
  return ("__air_w_" + (xaXaoAeHex(d, 0n, 8n, null) + ("_" + nth(1n, f))));
}

/** Count `(ngpr . nfp)` representations in rep list `rs`. */
// local
/** @param {bigint} ng @param {bigint} nf @returns {XalIntpair} */
function xaXaoAeCntReps(rs, ng, nf) {
  if ((rs === null)) {
    return cons(ng, nf);
  } else if (al_equal(al_str(head(rs)), "f64")) {
    return xaXaoAeCntReps(tail(rs), ng, al_wrap((nf + 1n)));
  } else {
    return xaXaoAeCntReps(tail(rs), al_wrap((ng + 1n)), nf);
  }
}

/** True when `(k, tgt, ps, rs)` satisfies target-aware worker-kind representation consistency. */
// local
/** @param {string} k @param {string} tgt @returns {boolean} */
function xaXaoAeWorkerKindOkP(k, tgt, ps, rs) {
  const nrs = al_len(rs);
  const nps = al_len(ps);
  const rc = xaXaoAeCntReps(rs, 0n, 0n);
  const ng = head(rc);
  const nf = tail(rc);
  const win64 = (al_bool((stringFind(tgt, "windows", 0n) >= 0n)) || al_equal(tgt, "win64"));
  const x64 = (
    al_truthy(win64)
      ? win64
      : (
        al_bool((stringFind(tgt, "x86_64", 0n) >= 0n)) ||
        al_bool((stringFind(tgt, "x86-64", 0n) >= 0n))
      )
  );
  const mvOk = (
    al_bool((nrs >= 2n)) &&
    (
      al_bool((nrs <= 8n)) &&
      (
        (al_bool((!al_truthy(x64))) || al_bool((ng <= 4n))) &&
        (al_bool((!al_truthy(win64))) || al_bool((nf <= 6n)))
      )
    )
  );
  const v2Ok = (
    al_bool((!al_truthy(win64))) &&
    (al_bool((nps <= 32n)) && al_bool((tail(xaXaoAeCntReps(ps, 0n, 0n)) > 0n)))
  );
  if ((al_equal(k, "raw-f64") || al_equal(k, "raw-f64+unchecked"))) {
    return (
      al_bool((nrs === 1n)) &&
      (al_bool((tail(xaXaoAeCntReps(ps, 0n, 0n)) > 0n)) || al_bool((nf > 0n)))
    );
  } else if (al_equal(k, "unchecked")) {
    return al_bool((nrs === 1n));
  } else if ((al_equal(k, "raw-f64-v2") || al_equal(k, "raw-f64-v2+unchecked"))) {
    return ((nrs === 1n) ? v2Ok : null);
  } else if ((al_equal(k, "raw-mv") || al_equal(k, "raw-mv+unchecked"))) {
    return mvOk;
  } else if ((al_equal(k, "raw-f64-v2+raw-mv") || al_equal(k, "raw-f64-v2+raw-mv+unchecked"))) {
    return (al_truthy(mvOk) ? v2Ok : null);
  } else {
    return null;
  }
}

/**
 * True for a well-formed current `(abi-entry "<name>" "<worker-sym>" FIELD ...)` record: the full schema (each of the
 * nine fields exactly once, ABI 1, non-empty provider, target and opts, a 64-hex `obj`, a known worker kind matching
 * its target and rep lists, dropped guards) and a worker symbol equal to the recomputed alias.
 */
/** @returns {boolean} */
function xaXaoAbiEntryFormOkP(f) {
  return (
    pairp(f)
      ? (
        al_truthy(xalXifProperListP(f))
          ? (
            pairp(tail(f))
              ? (
                pairp(tail(tail(f)))
                  ? (
                    stringp(nth(1n, f))
                      ? (
                        stringp(nth(2n, f))
                          ? (
                            (al_len(nth(1n, f)) > 0n)
                              ? (() => {
                                const fs = tail(tail(tail(f)));
                                const ab = xaXaoAeField(fs, "abi");
                                const ob = xaXaoAeField(fs, "obj");
                                const tg = xaXaoAeField(fs, "target");
                                const wk = xaXaoAeField(fs, "worker-kind");
                                const pf = xaXaoAeField(fs, "params");
                                const rf = xaXaoAeField(fs, "rets");
                                const ps = (pairp(pf) ? tail(pf) : null);
                                const rs = (pairp(rf) ? tail(rf) : null);
                                const k = ((pairp(wk) && pairp(tail(wk)) && symbolp(nth(1n, wk))) ? al_str(nth(1n, wk)) : "");
                                return (
                                  al_truthy(xaXaoAeFieldsOkP(fs, new Map()))
                                    ? (
                                      pairp(ab)
                                        ? (
                                          pairp(tail(ab))
                                            ? (
                                              al_equal(nth(1n, ab), 1n)
                                                ? (
                                                  (tail(tail(ab)) === null)
                                                    ? (
                                                      al_truthy(xaXaoAeStr1P(xaXaoAeField(fs, "provider")))
                                                        ? (
                                                          al_truthy(xaXaoAeStr1P(tg))
                                                            ? (
                                                              al_truthy(xaXaoAeStr1P(xaXaoAeField(fs, "opts")))
                                                                ? (
                                                                  al_truthy(xaXaoAeStr1P(ob))
                                                                    ? (
                                                                      al_truthy(xaXaoAeHex64P(nth(1n, ob)))
                                                                        ? (
                                                                          al_truthy(xaXaoAeRepsP(ps))
                                                                            ? (
                                                                              al_truthy(xaXaoAeRepsP(rs))
                                                                                ? (
                                                                                  (tail(tail(wk)) === null)
                                                                                    ? (
                                                                                      al_truthy(xaXaoAeWorkerKindOkP(k, nth(1n, tg), ps, rs))
                                                                                        ? (
                                                                                          al_truthy(xaXaoAeGuardsP(tail(xaXaoAeField(fs, "dropped-guards"))))
                                                                                            ? al_equal(nth(2n, f), xaXaoAeAlias(f))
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
  );
}

/** Vet the `abi-entry` records of one XIF1 interface text before it is parsed. */
/** @param {string} text @returns {boolean} */
function xaXaoAbiEntryCheck(text) {
  return xaXaoAbiEntryCheckAt(text, 0n);
}

/**
 * `(vec owners err)` after recording every `__air_w_*` definition of the packed `[u32 off, u32 slen, sym]*` table
 * `bin` of object `oi` in `owners`; `err` names any duplicate definition (same or foreign object), else nil.
 */
/** @param {string} bin @param {bigint} pos @param {bigint} n @param {bigint} oi @param {XalIntmap} owners @returns {readonly unknown[]} */
function xaXaoAbiEntryOwnersBin(bin, pos, n, oi, owners) {
  if ((pos >= n)) {
    return [owners, null];
  } else {
    const slen = xalReadU32At(bin, al_wrap((pos + 4n)));
    const s0 = al_wrap((pos + 8n));
    const sym_2 = xalReadSliceAt(bin, s0, slen, "def sym");
    const wP = stringEqAt(sym_2, 0n, "__air_w_");
    const prev = (al_truthy(wP) ? (owners.get(sym_2) ?? null) : null);
    if ((!al_truthy(wP))) {
      return xaXaoAbiEntryOwnersBin(bin, al_wrap((s0 + slen)), n, oi, owners);
    } else if ((!(prev === null))) {
      return [
        owners,
        ("Link error: guard-eliding worker alias " + sym_2 + " is defined twice or by a foreign object")
      ];
    } else {
      return xaXaoAbiEntryOwnersBin(bin, al_wrap((s0 + slen)), n, oi, mapPut(owners, sym_2, oi));
    }
  }
}

/**
 * `(vec owners err)` over the global text and deferred closure definition tables of every non-runtime object of
 * `iobjs`, pinning each worker alias to its one defining object (including objects lacking a local prefix).
 */
/** @param {readonly XalIdxobjpair[]} iobjs @param {XalIntmap} owners @returns {readonly unknown[]} */
function xaXaoAbiEntryOwners(iobjs, owners) {
  if ((iobjs === null)) {
    return [owners, null];
  } else {
    const oi = head(head(iobjs));
    const obj = tail(head(iobjs));
    if (al_truthy(al_at(obj, 2n))) {
      return xaXaoAbiEntryOwners(tail(iobjs), owners);
    } else {
      const r1 = xaXaoAbiEntryOwnersBin(al_at(obj, 7n), 0n, al_len(al_at(obj, 7n)), oi, owners);
      const r2 = (
        al_truthy(al_at(r1, 1n))
          ? r1
          : xaXaoAbiEntryOwnersBin(al_at(obj, 15n), 0n, al_len(al_at(obj, 15n)), oi, al_at(r1, 0n))
      );
      if (al_truthy(al_at(r2, 1n))) {
        return r2;
      } else {
        return xaXaoAbiEntryOwners(tail(iobjs), al_at(r2, 0n));
      }
    }
  }
}

/** First diagnostic (plus updated layout cache) for a relocation of object `obj` (`oi`) against a worker alias. */
/** @param {string} rbin @param {bigint} pos @param {bigint} n @param {bigint} oi @param {readonly unknown[]} obj @param {readonly unknown[]} ctx @param {ReadonlyMap<bigint, readonly unknown[]>} lcache @returns {[unknown, ReadonlyMap<bigint, readonly unknown[]>]} */
function xaXaoAbiEntryObjRels(rbin, pos, n, oi, obj, ctx, lcache) {
  if ((pos >= n)) {
    return [null, lcache];
  } else {
    const [sym_2, npos] = xalReadStrAt(rbin, pos);
    if (al_truthy(stringEqAt(sym_2, 0n, "__air_w_"))) {
      const [err, lc1] = xaXaoAeRelDiagCached(sym_2, oi, obj, ctx, lcache);
      if (al_truthy(err)) {
        return [err, lc1];
      } else {
        return xaXaoAbiEntryObjRels(rbin, npos, n, oi, obj, ctx, lc1);
      }
    } else {
      return xaXaoAbiEntryObjRels(rbin, npos, n, oi, obj, ctx, lcache);
    }
  }
}

/** First relocation diagnostic over the final packed relocation tables of the objects `xs` (fresh or decoded), or nil. */
/** @param {readonly XalIdxobjpair[]} xs @param {readonly unknown[]} ctx @param {ReadonlyMap<bigint, readonly unknown[]>} lcache @returns {unknown} */
function xaXaoAbiEntryRelsLoop(xs, ctx, lcache) {
  if ((xs === null)) {
    return null;
  } else {
    const oi = head(head(xs));
    const obj = tail(head(xs));
    const [err, lc1] = xaXaoAbiEntryObjRels(al_at(obj, 13n), 0n, al_len(al_at(obj, 13n)), oi, obj, ctx, lcache);
    if (al_truthy(err)) {
      return err;
    } else {
      return xaXaoAbiEntryRelsLoop(tail(xs), ctx, lc1);
    }
  }
}

/**
 * Full `abi-entry` link check over every linked object `iobjs` for the target `is-a64`: pin each worker alias to one
 * defining object, then check every relocation against one; returns the first diagnostic or nil.
 */
/** @param {readonly XalIdxobjpair[]} iobjs @param {boolean} isA64 @returns {unknown} */
function xaXaoAbiEntryVerifyLinks(iobjs, isA64) {
  const ow = xaXaoAbiEntryOwners(iobjs, new Map());
  if (al_truthy(al_at(ow, 1n))) {
    return al_at(ow, 1n);
  } else {
    return xaXaoAbiEntryRelsLoop(iobjs, [iobjs, isA64, al_at(ow, 0n)], new Map());
  }
}

