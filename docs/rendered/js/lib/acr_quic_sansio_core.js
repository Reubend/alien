// [Alien pure view (js) | 103 fns, 8 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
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
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_int(x) { // int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; "12abc" -> 12, "abc" -> 0)
  if (typeof x === "bigint") return x;
  if (typeof x === "number") { if (!Number.isFinite(x)) throw new RangeError("int of a non-finite float"); return BigInt(Math.trunc(x)); }
  if (typeof x === "string") { const m = /^[ \t\n\r]*([+-]?[0-9]+)/.exec(x); return m ? BigInt(m[1]) : 0n; }
  throw new TypeError("int: unsupported operand");
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

// module acr_quic_sansio_core

// export: qso-suite-gcm128, qso-aead-limit-gcm, qso-space-initial, qso-space-handshake, qso-space-1rtt, qsopolicy, make-qsopolicy, qsopolicy-sni, qsopolicy-pins, qsopolicy-kex-policy, qsofacts, make-qsofacts, qsofacts-tls-ver, qsofacts-chain-ok, qsofacts-san-ok, qsofacts-pin-ok, qsofacts-kex-hybrid, qsofacts-alpn, qsofacts-resumed, qsofacts-key-ok, qsotlsstep, make-qsotlsstep, qsotlsstep-tx-crypto-init, qsotlsstep-tx-crypto-hs, qsotlsstep-hs-keys-ready, qsotlsstep-app-keys-ready, qsotlsstep-verified-id-fin, qsotlsstep-alpn, qsotlsstep-tp-init-scid, qsotlsstep-tp-orig-dcid, qsotlsstep-tp-retry-scid, qsotlsstep-tp-max-data, qsotlsstep-tp-max-stream-data, qsotlsstep-tp-max-bidi, qsotlsstep-tp-max-uni, qsotlsstep-tp-reset-token, qsotlsstep-facts, qsoctx, make-qsoctx, qsoctx-session-id, qsoctx-gen, qsoctx-suite-id, qsoctx-aead-limit, qsoctx-rx-ku-epoch, qsoctx-tx-ku-epoch, qsoctx-cur-rx-phase, qsoctx-cur-tx-phase, qsoctx-prev-key-live, qsoctx-scrubbed, qsoctx-opaque-handle, qsoctx-hs-state, qsocandtoken, qsocandtoken-session-id, qsocandtoken-gen, qsocandtoken-prev-rx-epoch, qsocandtoken-next-rx-epoch, qsocandtoken-next-phase, qsocandtoken-trigger-pn, qsocandtoken-valid, qso-init-ctx, qso-rekey-initial!, qso-discard-hs-keys!, qso-ku-retire-prev!, qso-scrub-keys!, qso-slots-live-p, qso-seal-initial, qso-open-initial, qso-seal-hs, qso-open-hs, qso-seal-1rtt, qso-open-1rtt-cur, qso-open-1rtt-prev, qso-open-1rtt-cand, qso-ku-commit-rx-and-respond-tx!, qso-ku-commit-port-epoch!, qso-ku-advance-tx!, qso-ku-advance-tx-port!, qso-hp-mask, qso-verify-retry-tag, qso-compute-retry-tag, qso-tls-step, qso-decode-transport-params, qso1rttkeys, qso1rttkeys-tx-epoch, qso1rttkeys-rx-epoch, qso1rttkeys-wiped, qso-epoch-keys-open, qso-epoch-keys-live-p, qso-epoch-seal-1rtt, qso-epoch-open-1rtt, qso-epoch-seal-1rtt-into, qso-epoch-open-1rtt-into, qso-epoch-open-1rtt-into!, qso-epoch-hp-mask, qso-epoch-hp-mask!, qso-epoch-protect-1rtt-into, qso-epoch-unprotect-1rtt-into, qso-epoch-unprotect-1rtt-into!, qso-epoch-keys-wipe!, qsosrvflight, make-qsosrvflight, qsosrvflight-sh, qsosrvflight-hs-flight, qsosrvflight-init-slot, qsosrvflight-hs-slot, qsosrvflight-app-slot, qsosrvflight-leaf-pin, qsosrvflight-leaf-ed-pub, qso-build-server-flight, qso-srv-seal-1rtt, qso-srv-open-1rtt, qso-srv-ku-advance!

// import result as r

// import crypto as c

// import crypto_mlkem as kem

// import acr_tls_crypto as tc

// import acr_tls_pqc as pqc

// import x509 as x509

// import x509_ext as xext

// import x509_verify as xver

// import x509_pqc as xpqc

/** TLS_AES_128_GCM_SHA256 (0x1301). */
/** @returns {bigint} */
function acr_quic_sansio_core__qsoSuiteGcm128() {
  return 4865n;
}

/** RFC 9001 Section 6.6 AEAD confidentiality packet limit for AES-GCM (2^23). */
/** @returns {bigint} */
function acr_quic_sansio_core__qsoAeadLimitGcm() {
  return 8388608n;
}

/** Packet number spaces matching os_net_quic_access. */
/** @returns {bigint} */
function acr_quic_sansio_core__qsoSpaceInitial() {
  return 0n;
}

/** Handshake packet number space. */
/** @returns {bigint} */
function acr_quic_sansio_core__qsoSpaceHandshake() {
  return 1n;
}

/** 1-RTT application packet number space. */
/** @returns {bigint} */
function acr_quic_sansio_core__qsoSpace1rtt() {
  return 2n;
}

/** Hard DoS limits for sans-I/O QUIC handshake buffering. */
// local
/** @returns {bigint} */
function acr_quic_sansio_core__maxHsBuf() {
  return 16384n;
}

// local
/** @returns {bigint} */
function acr_quic_sansio_core__maxTranscript() {
  return 24576n;
}

/** Per-connection TLS policy passed into qso-tls-step. */
class AcrQuicSansioCore__QsoPolicy {
  constructor(sni, pins, kexPolicy) {
    this.sni = sni;
    this.pins = pins;
    this.kexPolicy = kexPolicy;
    Object.freeze(this);
  }
}

/** Verified TLS 1.3 handshake facts returned on handshake completion. */
class AcrQuicSansioCore__QsoFacts {
  constructor(tlsVer, chainOk, sanOk, pinOk, kexHybrid, alpn, resumed, keyOk) {
    this.tlsVer = tlsVer;
    this.chainOk = chainOk;
    this.sanOk = sanOk;
    this.pinOk = pinOk;
    this.kexHybrid = kexHybrid;
    this.alpn = alpn;
    this.resumed = resumed;
    this.keyOk = keyOk;
    Object.freeze(this);
  }
}

/** Output of one pure TLS-over-QUIC handshake step including RFC 9000 Section 7.3 CID params. */
class AcrQuicSansioCore__QsoTlsStep {
  constructor(txCryptoInit, txCryptoHs, hsKeysReady, appKeysReady, verifiedIdFin, alpn, tpInitScid, tpOrigDcid, tpRetryScid, tpMaxData, tpMaxStreamData, tpMaxBidi, tpMaxUni, tpResetToken, facts) {
    this.txCryptoInit = txCryptoInit;
    this.txCryptoHs = txCryptoHs;
    this.hsKeysReady = hsKeysReady;
    this.appKeysReady = appKeysReady;
    this.verifiedIdFin = verifiedIdFin;
    this.alpn = alpn;
    this.tpInitScid = tpInitScid;
    this.tpOrigDcid = tpOrigDcid;
    this.tpRetryScid = tpRetryScid;
    this.tpMaxData = tpMaxData;
    this.tpMaxStreamData = tpMaxStreamData;
    this.tpMaxBidi = tpMaxBidi;
    this.tpMaxUni = tpMaxUni;
    this.tpResetToken = tpResetToken;
    this.facts = facts;
    Object.freeze(this);
  }
}

/**
 * Pure sans-I/O QUIC crypto context; post-handshake opaque-handle holds ONE 128-byte SecretSlot
 * (cur_tx_sec[32] || cur_rx_sec[32] || prev_rx_sec[32] || tx_hp[16] || rx_hp[16]) and hs-state == "".
 */
class AcrQuicSansioCore__QsoCtx {
  constructor(sessionId, gen, suiteId, aeadLimit, rxKuEpoch, txKuEpoch, curRxPhase, curTxPhase, prevKeyLive, scrubbed, opaqueHandle, hsState) {
    this.sessionId = sessionId;
    this.gen = gen;
    this.suiteId = suiteId;
    this.aeadLimit = aeadLimit;
    this.rxKuEpoch = rxKuEpoch;
    this.txKuEpoch = txKuEpoch;
    this.curRxPhase = curRxPhase;
    this.curTxPhase = curTxPhase;
    this.prevKeyLive = prevKeyLive;
    this.scrubbed = scrubbed;
    this.opaqueHandle = opaqueHandle;
    this.hsState = hsState;
    Object.freeze(this);
  }
}

/** Authenticated candidate KeyUpdate token minted ONLY on successful qso-open-1rtt-cand AEAD open. */
class AcrQuicSansioCore__QsoCandToken {
  constructor(sessionId, gen, prevRxEpoch, nextRxEpoch, nextPhase, triggerPn, valid) {
    this.sessionId = sessionId;
    this.gen = gen;
    this.prevRxEpoch = prevRxEpoch;
    this.nextRxEpoch = nextRxEpoch;
    this.nextPhase = nextPhase;
    this.triggerPn = triggerPn;
    this.valid = valid;
    Object.freeze(this);
  }
}

/** Deterministic RFC 9001 server flight bundle for self-tests and loopback interop. */
class AcrQuicSansioCore__QsoSrvFlight {
  constructor(sh, hsFlight, initSlot, hsSlot, appSlot, leafPin, leafEdPub) {
    this.sh = sh;
    this.hsFlight = hsFlight;
    this.initSlot = initSlot;
    this.hsSlot = hsSlot;
    this.appSlot = appSlot;
    this.leafPin = leafPin;
    this.leafEdPub = leafEdPub;
    Object.freeze(this);
  }
}

/** Wipe a SecretSlot handle if positive and live. */
// local
/** @param {bigint} h @returns {boolean} */
function acr_quic_sansio_core__wipeSl(h) {
  if (((h > 0n) && al_truthy(secretSlotLiveP(h)))) {
    return secretSlotWipeBang(h);
  } else {
    return null;
  }
}

/** Big-endian 16-bit encoding. */
// local
/** @param {bigint} v @returns {string} */
function acr_quic_sansio_core__u16be(v) {
  return (bytesByte(((v >> 8n) & 255n)) + bytesByte((v & 255n)));
}

/** Big-endian 24-bit encoding. */
// local
/** @param {bigint} v @returns {string} */
function acr_quic_sansio_core__u24be(v) {
  return (bytesByte(((v >> 16n) & 255n)) + bytesByte(((v >> 8n) & 255n)) + bytesByte((v & 255n)));
}

/** Read big-endian 16-bit integer at s[p..p+2). */
// local
/** @param {string} s @param {bigint} p @returns {bigint} */
function acr_quic_sansio_core__rd16(s, p) {
  return bytesU16beAt(s, p);
}

/** Read big-endian 24-bit integer at s[p..p+3). */
// local
/** @param {string} s @param {bigint} p @returns {bigint} */
function acr_quic_sansio_core__rd24(s, p) {
  return (al_wrap((bytesU16beAt(s, p) << 8n)) | al_at(s, al_wrap((p + 2n))));
}

/** Encode QUIC VLQ integer (RFC 9000 Section 16). */
// local
/** @param {bigint} v @returns {string} */
function acr_quic_sansio_core__encVlq(v) {
  if ((v < 64n)) {
    return bytesByte(v);
  } else if ((v < 16384n)) {
    return acr_quic_sansio_core__u16be((16384n | v));
  } else if ((v < 1073741824n)) {
    return (acr_quic_sansio_core__u16be((32768n | (v >> 16n))) + acr_quic_sansio_core__u16be((v & 65535n)));
  } else {
    return (acr_quic_sansio_core__u16be((49152n | (v >> 48n))) + acr_quic_sansio_core__u16be(((v >> 32n) & 65535n)) + acr_quic_sansio_core__u16be(((v >> 16n) & 65535n)) + acr_quic_sansio_core__u16be((v & 65535n)));
  }
}

/** Decode one QUIC VLQ integer at s[p..end), returning (val . next-p) or nil. */
// local
/** @param {string} s @param {bigint} p @param {bigint} end @returns {([bigint, bigint] | null)} */
function acr_quic_sansio_core__decVlq(s, p, end) {
  if ((p >= end)) {
    return null;
  } else {
    const b0 = al_at(s, p);
    const k = (b0 >> 6n);
    switch (k) {
      case 0n:
      {
        return cons((b0 & 63n), al_wrap((p + 1n)));
      }
      case 1n:
      {
        if ((al_wrap((p + 2n)) > end)) {
          return null;
        } else {
          return cons((al_wrap(((b0 & 63n) << 8n)) | al_at(s, al_wrap((p + 1n)))), al_wrap((p + 2n)));
        }
      }
      case 2n:
      {
        if ((al_wrap((p + 4n)) > end)) {
          return null;
        } else {
          return cons(
            (al_wrap(((b0 & 63n) << 24n)) | (al_wrap((al_at(s, al_wrap((p + 1n))) << 16n)) | bytesU16beAt(s, al_wrap((p + 2n))))),
            al_wrap((p + 4n))
          );
        }
      }
      default:
      {
        if ((al_wrap((p + 8n)) > end)) {
          return null;
        } else {
          const hi = (al_wrap(((b0 & 63n) << 24n)) | (al_wrap((al_at(s, al_wrap((p + 1n))) << 16n)) | bytesU16beAt(s, al_wrap((p + 2n)))));
          const lo = bytesU32beAt(s, al_wrap((p + 4n)));
          if ((hi > 268435455n)) {
            return null;
          } else {
            return cons((al_wrap((hi << 32n)) | lo), al_wrap((p + 8n)));
          }
        }
      }
    }
  }
}

/** Length-prefixed 16-bit TLS vector. */
// local
/** @param {string} s @returns {string} */
function acr_quic_sansio_core__vec16(s) {
  return (acr_quic_sansio_core__u16be(al_len(s)) + s);
}

/** Length-prefixed 24-bit TLS vector. */
// local
/** @param {string} s @returns {string} */
function acr_quic_sansio_core__vec24(s) {
  return (acr_quic_sansio_core__u24be(al_len(s)) + s);
}

/** TLS extension (type u16, len u16, body). */
// local
/** @param {bigint} etype @param {string} body @returns {string} */
function acr_quic_sansio_core__tlsExt(etype, body) {
  return (acr_quic_sansio_core__u16be(etype) + acr_quic_sansio_core__vec16(body));
}

/** Wrap a TLS handshake message (type u8, len u24, body). */
// local
/** @param {bigint} mt @param {string} body @returns {string} */
function acr_quic_sansio_core__hsWrap(mt, body) {
  return (bytesByte(mt) + acr_quic_sansio_core__vec24(body));
}

/** Decode known-valid constant hex string. */
// local
/** @param {string} s @returns {string} */
function acr_quic_sansio_core__hx(s) {
  const __xar_m = c.hexDecode(s);
  if (false) {
    return b;
  }
  if (false) {
    return "";
  }
  return null;
}

/** Produce n zero bytes. */
// local
/** @param {bigint} n @returns {string} */
function acr_quic_sansio_core__zbytes(n) {
  return acr_quic_sansio_core__zbytesLoop(strbufNew(n), n);
}

/** Append n zero bytes into sb. */
// local
/** @param {Strbuf} sb @param {bigint} n @unique sb: !strbuf @returns {string} */
function acr_quic_sansio_core__zbytesLoop(sb, n) {
  if ((n <= 0n)) {
    return strbufToStr(sb);
  } else {
    return acr_quic_sansio_core__zbytesLoop(strbufPushByteBang(sb, 0n), al_wrap((n - 1n)));
  }
}

/** RFC 8446 / 9001 HkdfLabel wire encoding (length u16 || "tls13 " + label || context). */
// local
/** @param {bigint} outLen @param {string} label @param {string} ctx @returns {string} */
function acr_quic_sansio_core__hkdfLabelInfo(outLen, label, ctx) {
  const full = ("tls13 " + label);
  return (acr_quic_sansio_core__u16be(outLen) + bytesByte(al_len(full)) + full + bytesByte(al_len(ctx)) + ctx);
}

/** Pre-encoded RFC 9001 HkdfLabel byte strings for hot packet-protection and KeyUpdate paths. */
// local
/** @returns {string} */
function acr_quic_sansio_core__hkdfQuicKey() {
  return acr_quic_sansio_core__hx("00100e746c7331332071756963206b657900");
}

// local
/** @returns {string} */
function acr_quic_sansio_core__hkdfQuicIv() {
  return acr_quic_sansio_core__hx("000c0d746c733133207175696320697600");
}

// local
/** @returns {string} */
function acr_quic_sansio_core__hkdfQuicHp() {
  return acr_quic_sansio_core__hx("00100d746c733133207175696320687000");
}

// local
/** @returns {string} */
function acr_quic_sansio_core__hkdfQuicKu() {
  return acr_quic_sansio_core__hx("00200d746c7331332071756963206b7500");
}

/** Byte-swap an unsigned 32-bit integer (little-endian <-> big-endian) without branching. */
// local
/** @param {bigint} x @returns {bigint} */
function acr_quic_sansio_core__bswap32(x) {
  return (al_wrap(((x & 255n) << 24n)) | (al_wrap((((x >> 8n) & 255n) << 16n)) | (al_wrap((((x >> 16n) & 255n) << 8n)) | ((x >> 24n) & 255n))));
}

/** XOR 12-byte base IV with 64-bit big-endian packet number pn (RFC 9001 Section 5.3; 3x u32 CT-verified). */
// local
/** @param {string} iv @param {bigint} pn @returns {string} */
function acr_quic_sansio_core__pnNonce(iv, pn) {
  const sb = strbufNew(12n); // !unique
  const sb_2 = strbufPushU32Bang(sb, bytesU32At(iv, 0n)); // !unique
  const sb_3 = strbufPushU32Bang(
    sb_2,
    (bytesU32At(iv, 4n) ^ acr_quic_sansio_core__bswap32(((pn >> 32n) & 4294967295n)))
  ); // !unique
  return strbufToStr(strbufPushU32Bang(sb_3, (bytesU32At(iv, 8n) ^ acr_quic_sansio_core__bswap32((pn & 4294967295n)))));
}

/** Derive RFC 9001 Section 5.2 Initial secrets (client_in[32] || server_in[32]) into ONE 64 B SecretSlot. */
// local
/** @param {string} odcid @returns {bigint} */
function acr_quic_sansio_core__deriveInitialPairSlot(odcid) {
  const salt = acr_quic_sansio_core__hx("38762cf7f55934b34d179ae6a4c80cadccbb7f0a");
  const initPrk = secretSlotFromBytes(c.hkdfExtract(salt, odcid));
  const cSl = secretSlotHkdfExpand(1n, initPrk, acr_quic_sansio_core__hkdfLabelInfo(32n, "client in", ""), 32n);
  const sSl = secretSlotHkdfExpand(1n, initPrk, acr_quic_sansio_core__hkdfLabelInfo(32n, "server in", ""), 32n);
  const pairSl = secretSlotConcat(cSl, sSl);
  const _w1 = acr_quic_sansio_core__wipeSl(initPrk);
  const _w2 = acr_quic_sansio_core__wipeSl(cSl);
  const _w3 = acr_quic_sansio_core__wipeSl(sSl);
  return pairSl;
}

/**
 * Pack 4 post-handshake 1-RTT secrets (cur_tx[32] || cur_rx[32] || tx_hp[16] || rx_hp[16])
 * into ONE 96-byte SecretSlot (exact SecretSlot payload capacity), wiping concat intermediates.
 */
// local
/** @param {bigint} txSl @param {bigint} rxSl @param {bigint} txHp @param {bigint} rxHp @returns {bigint} */
function acr_quic_sansio_core__pack1rtt96(txSl, rxSl, txHp, rxHp) {
  const ab = secretSlotConcat(txSl, rxSl);
  const cd = secretSlotConcat(txHp, rxHp);
  const all = secretSlotConcat(ab, cd);
  const _w1 = acr_quic_sansio_core__wipeSl(ab);
  const _w2 = acr_quic_sansio_core__wipeSl(cd);
  return all;
}

/** Seal one AES-128-GCM QUIC packet using 32-byte traffic secret at [off..off+32) inside slot-h. */
// local
/** @param {bigint} slotH @param {bigint} off @param {bigint} pn @param {string} hdr @param {string} pt @returns {(string | null)} */
function acr_quic_sansio_core__sealFromSecSlice(slotH, off, pn, hdr, pt) {
  if (((slotH <= 0n) || (!al_truthy(secretSlotLiveP(slotH))) || (pn < 0n))) {
    return null;
  } else {
    const sec = secretSlotSlice(slotH, off, 32n);
    const ks = secretSlotHkdfExpand(1n, sec, acr_quic_sansio_core__hkdfQuicKey(), 16n);
    const iv = secretSlotHkdfIv12(1n, sec, acr_quic_sansio_core__hkdfQuicIv());
    const ct = secretSlotAeadSeal(1n, ks, acr_quic_sansio_core__pnNonce(iv, pn), hdr, pt);
    const _w1 = acr_quic_sansio_core__wipeSl(ks);
    const _w2 = acr_quic_sansio_core__wipeSl(sec);
    return ct;
  }
}

/** Open one AES-128-GCM QUIC packet using 32-byte traffic secret at [off..off+32) inside slot-h. */
// local
/** @param {bigint} slotH @param {bigint} off @param {bigint} pn @param {string} hdr @param {string} ct @returns {(string | null)} */
function acr_quic_sansio_core__openFromSecSlice(slotH, off, pn, hdr, ct) {
  if (((slotH <= 0n) || (!al_truthy(secretSlotLiveP(slotH))) || (pn < 0n) || (al_len(ct) < 16n))) {
    return null;
  } else {
    const sec = secretSlotSlice(slotH, off, 32n);
    const ks = secretSlotHkdfExpand(1n, sec, acr_quic_sansio_core__hkdfQuicKey(), 16n);
    const iv = secretSlotHkdfIv12(1n, sec, acr_quic_sansio_core__hkdfQuicIv());
    const pt = secretSlotAeadOpen(1n, ks, acr_quic_sansio_core__pnNonce(iv, pn), hdr, ct);
    const _w1 = acr_quic_sansio_core__wipeSl(ks);
    const _w2 = acr_quic_sansio_core__wipeSl(sec);
    return pt;
  }
}

/** Compute 5-byte AES-128-ECB HP mask from 32-byte traffic secret at [off..off+32) inside slot-h. */
// local
/** @param {bigint} slotH @param {bigint} off @param {string} sample16 @returns {(string | null)} */
function acr_quic_sansio_core__hpFromSecSlice(slotH, off, sample16) {
  if (((slotH <= 0n) || (!al_truthy(secretSlotLiveP(slotH))) || (!(al_len(sample16) === 16n)))) {
    return null;
  } else {
    const sec = secretSlotSlice(slotH, off, 32n);
    const hps = secretSlotHkdfExpand(1n, sec, acr_quic_sansio_core__hkdfQuicHp(), 16n);
    const blk = secretSlotAes128Ecb(hps, sample16);
    const _w1 = acr_quic_sansio_core__wipeSl(hps);
    const _w2 = acr_quic_sansio_core__wipeSl(sec);
    return al_sub(blk, 0n, 5n);
  }
}

/** XOR 3 pre-decoded little-endian u32 IV words with 64-bit big-endian packet number pn. */
// local
/** @param {bigint} w0 @param {bigint} w1 @param {bigint} w2 @param {bigint} pn @returns {string} */
function acr_quic_sansio_core__pnNonceW(w0, w1, w2, pn) {
  const sb = strbufNew(12n); // !unique
  const sb_2 = strbufPushU32Bang(sb, w0); // !unique
  const sb_3 = strbufPushU32Bang(sb_2, (w1 ^ acr_quic_sansio_core__bswap32(((pn >> 32n) & 4294967295n)))); // !unique
  return strbufToStr(strbufPushU32Bang(sb_3, (w2 ^ acr_quic_sansio_core__bswap32((pn & 4294967295n)))));
}

/** XOR 12-byte base IV with 64-bit big-endian packet number pn using fast 1-call bytes-patch-u32 when pn < 2^32. */
// local
/** @param {string} iv @param {bigint} w0 @param {bigint} w1 @param {bigint} w2 @param {bigint} pn @returns {string} */
function acr_quic_sansio_core__pnNonceFast(iv, w0, w1, w2, pn) {
  if (((pn >> 32n) === 0n)) {
    return bytesPatchU32(iv, 8n, (w2 ^ acr_quic_sansio_core__bswap32(pn)));
  } else {
    return acr_quic_sansio_core__pnNonceW(w0, w1, w2, pn);
  }
}

/**
 * Cached per-epoch 1-RTT SecretSlot key set (persistent TX/RX AES-128-GCM key slots, pre-decoded IVs, HP slots,
 * and packed 44-byte `key(16) || iv(12) || hp(16)` bundles for single-call zero-allocation 1-RTT packet protection).
 */
class AcrQuicSansioCore__Qso1RttKeys {
  constructor(txEpoch, rxEpoch, txKeySl, txIv, txW0, txW1, txW2, rxKeySl, rxIv, rxW0, rxW1, rxW2, txHpSl, rxHpSl, txQuicSl, rxQuicSl, wiped) {
    this.txEpoch = txEpoch;
    this.rxEpoch = rxEpoch;
    this.txKeySl = txKeySl;
    this.txIv = txIv;
    this.txW0 = txW0;
    this.txW1 = txW1;
    this.txW2 = txW2;
    this.rxKeySl = rxKeySl;
    this.rxIv = rxIv;
    this.rxW0 = rxW0;
    this.rxW1 = rxW1;
    this.rxW2 = rxW2;
    this.txHpSl = txHpSl;
    this.rxHpSl = rxHpSl;
    this.txQuicSl = txQuicSl;
    this.rxQuicSl = rxQuicSl;
    this.wiped = wiped;
    Object.freeze(this);
  }
}

/** Pack `key(16) || iv(12) || hp(16)` into one 44-byte SecretSlot without copying secret bytes onto the GC heap. */
// local
/** @param {bigint} ks @param {bigint} sec @param {bigint} hp @returns {bigint} */
function acr_quic_sansio_core__packQuic44(ks, sec, hp) {
  const ivSl = secretSlotHkdfExpand(1n, sec, acr_quic_sansio_core__hkdfQuicIv(), 12n);
  const kiv = secretSlotConcat(ks, ivSl);
  const all = secretSlotConcat(kiv, hp);
  const _w1 = acr_quic_sansio_core__wipeSl(ivSl);
  const _w2 = acr_quic_sansio_core__wipeSl(kiv);
  return all;
}

/** Derive a persistent per-epoch Qso1RttKeys cache from an established 1-RTT QsoCtx. */
/** @param {AcrQuicSansioCore__QsoCtx} cr @returns {r.Result<AcrQuicSansioCore__Qso1RttKeys, string>} */
function acr_quic_sansio_core__qsoEpochKeysOpen(cr) {
  if ((!al_truthy(acr_quic_sansio_core__app1rttReadyP(cr)))) {
    return r.err("ERR_STATE");
  } else {
    const sl = acr_quic_sansio_core__qsoctxOpaqueHandle(cr);
    const txSec = secretSlotSlice(sl, 0n, 32n);
    const rxSec = secretSlotSlice(sl, 32n, 32n);
    const txKs = secretSlotHkdfExpand(1n, txSec, acr_quic_sansio_core__hkdfQuicKey(), 16n);
    const txIv = secretSlotHkdfIv12(1n, txSec, acr_quic_sansio_core__hkdfQuicIv());
    const rxKs = secretSlotHkdfExpand(1n, rxSec, acr_quic_sansio_core__hkdfQuicKey(), 16n);
    const rxIv = secretSlotHkdfIv12(1n, rxSec, acr_quic_sansio_core__hkdfQuicIv());
    const txHp = secretSlotSlice(sl, 64n, 16n);
    const rxHp = secretSlotSlice(sl, 80n, 16n);
    const txQsl = acr_quic_sansio_core__packQuic44(txKs, txSec, txHp);
    const rxQsl = acr_quic_sansio_core__packQuic44(rxKs, rxSec, rxHp);
    const _w1 = acr_quic_sansio_core__wipeSl(txSec);
    const _w2 = acr_quic_sansio_core__wipeSl(rxSec);
    return r.ok(
      acr_quic_sansio_core__makeQso1rttkeys(
        acr_quic_sansio_core__qsoctxTxKuEpoch(cr),
        acr_quic_sansio_core__qsoctxRxKuEpoch(cr),
        txKs,
        txIv,
        bytesU32At(txIv, 0n),
        bytesU32At(txIv, 4n),
        bytesU32At(txIv, 8n),
        rxKs,
        rxIv,
        bytesU32At(rxIv, 0n),
        bytesU32At(rxIv, 4n),
        bytesU32At(rxIv, 8n),
        txHp,
        rxHp,
        txQsl,
        rxQsl,
        null
      )
    );
  }
}

/** True iff every SecretSlot inside Qso1RttKeys k is live and unwiped. */
/** @param {AcrQuicSansioCore__Qso1RttKeys} k @returns {boolean} */
function acr_quic_sansio_core__qsoEpochKeysLiveP(k) {
  return (
    (!al_truthy(acr_quic_sansio_core__qso1rttkeysWiped(k)))
      ? (
        (acr_quic_sansio_core__qso1rttkeysTxKeySl(k) > 0n)
          ? (
            al_truthy(secretSlotLiveP(acr_quic_sansio_core__qso1rttkeysTxKeySl(k)))
              ? (
                (acr_quic_sansio_core__qso1rttkeysRxKeySl(k) > 0n)
                  ? (
                    al_truthy(secretSlotLiveP(acr_quic_sansio_core__qso1rttkeysRxKeySl(k)))
                      ? (
                        (acr_quic_sansio_core__qso1rttkeysTxHpSl(k) > 0n)
                          ? (
                            al_truthy(secretSlotLiveP(acr_quic_sansio_core__qso1rttkeysTxHpSl(k)))
                              ? (
                                (acr_quic_sansio_core__qso1rttkeysRxHpSl(k) > 0n)
                                  ? (
                                    al_truthy(secretSlotLiveP(acr_quic_sansio_core__qso1rttkeysRxHpSl(k)))
                                      ? (
                                        (acr_quic_sansio_core__qso1rttkeysTxQuicSl(k) > 0n)
                                          ? (
                                            al_truthy(secretSlotLiveP(acr_quic_sansio_core__qso1rttkeysTxQuicSl(k)))
                                              ? (
                                                (acr_quic_sansio_core__qso1rttkeysRxQuicSl(k) > 0n)
                                                  ? secretSlotLiveP(acr_quic_sansio_core__qso1rttkeysRxQuicSl(k))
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
}

/** Seal a 1-RTT packet using cached TX AES-128-GCM key slot (zero per-packet HKDF/slot churn). */
/** @param {AcrQuicSansioCore__Qso1RttKeys} k @param {bigint} pn @param {string} hdr @param {string} pt @returns {r.Result<string, string>} */
function acr_quic_sansio_core__qsoEpochSeal1rtt(k, pn, hdr, pt) {
  const ks = acr_quic_sansio_core__qso1rttkeysTxKeySl(k);
  if ((al_truthy(acr_quic_sansio_core__qso1rttkeysWiped(k)) ||
    (ks <= 0n) ||
    (!al_truthy(secretSlotLiveP(ks))) ||
    (pn < 0n))) {
    return r.err("ERR_STATE");
  } else {
    return r.ok(
      secretSlotAeadSeal(
        1n,
        ks,
        acr_quic_sansio_core__pnNonceW(acr_quic_sansio_core__qso1rttkeysTxW0(k), acr_quic_sansio_core__qso1rttkeysTxW1(k), acr_quic_sansio_core__qso1rttkeysTxW2(k), pn),
        hdr,
        pt
      )
    );
  }
}

/** Open a 1-RTT packet using cached RX AES-128-GCM key slot (zero per-packet HKDF/slot churn). */
/** @param {AcrQuicSansioCore__Qso1RttKeys} k @param {bigint} pn @param {string} hdr @param {string} ct @returns {r.Result<string, string>} */
function acr_quic_sansio_core__qsoEpochOpen1rtt(k, pn, hdr, ct) {
  const ks = acr_quic_sansio_core__qso1rttkeysRxKeySl(k);
  if ((al_truthy(acr_quic_sansio_core__qso1rttkeysWiped(k)) ||
    (ks <= 0n) ||
    (!al_truthy(secretSlotLiveP(ks))) ||
    (pn < 0n) ||
    (al_len(ct) < 16n))) {
    return r.err("ERR_STATE");
  } else {
    const pt = secretSlotAeadOpen(
      1n,
      ks,
      acr_quic_sansio_core__pnNonceW(acr_quic_sansio_core__qso1rttkeysRxW0(k), acr_quic_sansio_core__qso1rttkeysRxW1(k), acr_quic_sansio_core__qso1rttkeysRxW2(k), pn),
      hdr,
      ct
    );
    if ((pt === null)) {
      return r.err("ERR_PROTO");
    } else {
      return r.ok(pt);
    }
  }
}

/**
 * Zero-allocation FBIP 1-RTT seal directly into !u8-vec dst from &u8-vec pt[0..pt-len).
 * secret-slot-aead-seal-into validates handle generation atomically under the slot lock.
 */
/** @param {Uint8Array} dst @param {AcrQuicSansioCore__Qso1RttKeys} k @param {bigint} pn @param {string} hdr @param {Uint8Array} pt @param {bigint} ptLen @unique dst: !u8-vec, -> !u8-vec @returns {Uint8Array} */
function acr_quic_sansio_core__qsoEpochSeal1rttInto(dst, k, pn, hdr, pt, ptLen) {
  const ks = acr_quic_sansio_core__qso1rttkeysTxKeySl(k);
  if ((al_truthy(acr_quic_sansio_core__qso1rttkeysWiped(k)) || (ks <= 0n) || (pn < 0n))) {
    throw new Error("qso: wiped or invalid 1-RTT epoch key");
  } else {
    return secretSlotAeadSealInto(
      dst,
      1n,
      ks,
      acr_quic_sansio_core__pnNonceFast(acr_quic_sansio_core__qso1rttkeysTxIv(k), acr_quic_sansio_core__qso1rttkeysTxW0(k), acr_quic_sansio_core__qso1rttkeysTxW1(k), acr_quic_sansio_core__qso1rttkeysTxW2(k), pn),
      hdr,
      pt,
      ptLen
    );
  }
}

/** Zero-allocation FBIP 1-RTT open directly into !u8-vec dst from &u8-vec ct[0..ct-len); nil on auth failure. */
/** @param {Uint8Array} dst @param {AcrQuicSansioCore__Qso1RttKeys} k @param {bigint} pn @param {string} hdr @param {Uint8Array} ct @param {bigint} ctLen @unique dst: !u8-vec @returns {(Uint8Array | null)} */
function acr_quic_sansio_core__qsoEpochOpen1rttInto(dst, k, pn, hdr, ct, ctLen) {
  const ks = acr_quic_sansio_core__qso1rttkeysRxKeySl(k);
  if ((al_truthy(acr_quic_sansio_core__qso1rttkeysWiped(k)) ||
    (ks <= 0n) ||
    (!al_truthy(secretSlotLiveP(ks))) ||
    (pn < 0n) ||
    (ctLen < 16n))) {
    return null;
  } else {
    return secretSlotAeadOpenInto(
      dst,
      1n,
      ks,
      acr_quic_sansio_core__pnNonceFast(acr_quic_sansio_core__qso1rttkeysRxIv(k), acr_quic_sansio_core__qso1rttkeysRxW0(k), acr_quic_sansio_core__qso1rttkeysRxW1(k), acr_quic_sansio_core__qso1rttkeysRxW2(k), pn),
      hdr,
      ct,
      ctLen
    );
  }
}

/**
 * Zero-allocation FBIP 1-RTT open preserving !u8-vec uniqueness in-place (fails closed via error on auth failure).
 * secret-slot-aead-open-into validates handle generation atomically under the slot lock.
 */
/** @param {Uint8Array} dst @param {AcrQuicSansioCore__Qso1RttKeys} k @param {bigint} pn @param {string} hdr @param {Uint8Array} ct @param {bigint} ctLen @unique dst: !u8-vec, -> !u8-vec @returns {Uint8Array} */
function acr_quic_sansio_core__qsoEpochOpen1rttIntoBang(dst, k, pn, hdr, ct, ctLen) {
  const ks = acr_quic_sansio_core__qso1rttkeysRxKeySl(k);
  if ((al_truthy(acr_quic_sansio_core__qso1rttkeysWiped(k)) ||
    (ks <= 0n) ||
    (pn < 0n) ||
    (ctLen < 16n))) {
    throw new Error("qso: wiped or invalid 1-RTT epoch key");
  } else {
    const res = secretSlotAeadOpenInto(
      dst,
      1n,
      ks,
      acr_quic_sansio_core__pnNonceFast(acr_quic_sansio_core__qso1rttkeysRxIv(k), acr_quic_sansio_core__qso1rttkeysRxW0(k), acr_quic_sansio_core__qso1rttkeysRxW1(k), acr_quic_sansio_core__qso1rttkeysRxW2(k), pn),
      hdr,
      ct,
      ctLen
    );
    if ((res instanceof Uint8Array)) {
      return res;
    } else {
      throw new Error("qso: 1-RTT authentication failed");
    }
  }
}

/** Compute 5-byte 1-RTT AES-128-ECB header protection mask using cached HP key slot (tx-p=t for TX, nil for RX). */
/** @param {AcrQuicSansioCore__Qso1RttKeys} k @param {boolean} txP @param {string} sample16 @returns {r.Result<string, string>} */
function acr_quic_sansio_core__qsoEpochHpMask(k, txP, sample16) {
  const hps = (
    al_truthy(txP)
      ? acr_quic_sansio_core__qso1rttkeysTxHpSl(k)
      : acr_quic_sansio_core__qso1rttkeysRxHpSl(k)
  );
  if ((al_truthy(acr_quic_sansio_core__qso1rttkeysWiped(k)) ||
    (hps <= 0n) ||
    (!al_truthy(secretSlotLiveP(hps))) ||
    (!(al_len(sample16) === 16n)))) {
    return r.err("ERR_STATE");
  } else {
    return r.ok(al_sub((secretSlotAes128Ecb(hps, sample16)), 0n, 5n));
  }
}

/**
 * Fast non-Result 5-byte 1-RTT AES-128-ECB header protection mask (fails closed via error on wiped/invalid key).
 * secret-slot-aes128-ecb validates handle generation and sample length atomically.
 */
/** @param {AcrQuicSansioCore__Qso1RttKeys} k @param {boolean} txP @param {string} sample16 @returns {string} */
function acr_quic_sansio_core__qsoEpochHpMaskBang(k, txP, sample16) {
  const hps = (
    al_truthy(txP)
      ? acr_quic_sansio_core__qso1rttkeysTxHpSl(k)
      : acr_quic_sansio_core__qso1rttkeysRxHpSl(k)
  );
  if ((al_truthy(acr_quic_sansio_core__qso1rttkeysWiped(k)) || (hps <= 0n))) {
    throw new Error("qso: wiped or invalid 1-RTT HP key");
  } else {
    return al_sub((secretSlotAes128Ecb(hps, sample16)), 0n, 5n);
  }
}

/** Zero-allocation 1-RTT packet protection (AEAD seal + AES-128-ECB header protection in place inside `pkt`). */
/** @param {Uint8Array} pkt @param {AcrQuicSansioCore__Qso1RttKeys} k @param {bigint} pn @param {bigint} pnOff @param {bigint} pnLen @param {Uint8Array} pt @param {bigint} ptLen @unique pkt: !u8-vec, -> !u8-vec @returns {Uint8Array} */
function acr_quic_sansio_core__qsoEpochProtect1rttInto(pkt, k, pn, pnOff, pnLen, pt, ptLen) {
  const qsl = acr_quic_sansio_core__qso1rttkeysTxQuicSl(k);
  if ((al_truthy(acr_quic_sansio_core__qso1rttkeysWiped(k)) || (qsl <= 0n) || (pn < 0n))) {
    throw new Error("qso: wiped or invalid 1-RTT epoch key");
  } else {
    return secretSlotQuic1rttSealInto(pkt, 1n, qsl, pn, pnOff, pnLen, pt, ptLen);
  }
}

/** Zero-allocation 1-RTT packet unprotection (HP removal + RFC 9000 App A.3 PN recovery + AEAD open); nil on failure. */
/** @param {Uint8Array} dst @param {AcrQuicSansioCore__Qso1RttKeys} k @param {bigint} largestPn @param {bigint} pnOff @param {Uint8Array} pkt @param {bigint} pktLen @unique dst: !u8-vec @returns {(Uint8Array | null)} */
function acr_quic_sansio_core__qsoEpochUnprotect1rttInto(dst, k, largestPn, pnOff, pkt, pktLen) {
  const qsl = acr_quic_sansio_core__qso1rttkeysRxQuicSl(k);
  if ((al_truthy(acr_quic_sansio_core__qso1rttkeysWiped(k)) ||
    (qsl <= 0n) ||
    (!al_truthy(secretSlotLiveP(qsl))) ||
    (largestPn < -1n))) {
    return null;
  } else {
    return secretSlotQuic1rttOpenInto(dst, 1n, qsl, largestPn, pnOff, pkt, pktLen);
  }
}

/** Zero-allocation 1-RTT packet unprotection preserving `!u8-vec` uniqueness in-place (errors on auth failure). */
/** @param {Uint8Array} dst @param {AcrQuicSansioCore__Qso1RttKeys} k @param {bigint} largestPn @param {bigint} pnOff @param {Uint8Array} pkt @param {bigint} pktLen @unique dst: !u8-vec, -> !u8-vec @returns {Uint8Array} */
function acr_quic_sansio_core__qsoEpochUnprotect1rttIntoBang(dst, k, largestPn, pnOff, pkt, pktLen) {
  const qsl = acr_quic_sansio_core__qso1rttkeysRxQuicSl(k);
  if ((al_truthy(acr_quic_sansio_core__qso1rttkeysWiped(k)) || (qsl <= 0n) || (largestPn < -1n))) {
    throw new Error("qso: wiped or invalid 1-RTT epoch key");
  } else {
    const res = secretSlotQuic1rttOpenInto(dst, 1n, qsl, largestPn, pnOff, pkt, pktLen);
    if ((res instanceof Uint8Array)) {
      return res;
    } else {
      throw new Error("qso: 1-RTT authentication failed");
    }
  }
}

/** Deterministically wipe all six SecretSlots in Qso1RttKeys k. */
/** @param {AcrQuicSansioCore__Qso1RttKeys} k @returns {AcrQuicSansioCore__Qso1RttKeys} */
function acr_quic_sansio_core__qsoEpochKeysWipeBang(k) {
  const _1 = acr_quic_sansio_core__wipeSl(acr_quic_sansio_core__qso1rttkeysTxKeySl(k));
  const _2 = acr_quic_sansio_core__wipeSl(acr_quic_sansio_core__qso1rttkeysRxKeySl(k));
  const _3 = acr_quic_sansio_core__wipeSl(acr_quic_sansio_core__qso1rttkeysTxHpSl(k));
  const _4 = acr_quic_sansio_core__wipeSl(acr_quic_sansio_core__qso1rttkeysRxHpSl(k));
  const _5 = acr_quic_sansio_core__wipeSl(acr_quic_sansio_core__qso1rttkeysTxQuicSl(k));
  const _6 = acr_quic_sansio_core__wipeSl(acr_quic_sansio_core__qso1rttkeysRxQuicSl(k));
  return acr_quic_sansio_core__makeQso1rttkeys(
    acr_quic_sansio_core__qso1rttkeysTxEpoch(k),
    acr_quic_sansio_core__qso1rttkeysRxEpoch(k),
    0n,
    "",
    0n,
    0n,
    0n,
    0n,
    "",
    0n,
    0n,
    0n,
    0n,
    0n,
    0n,
    0n,
    true
  );
}

/** Compute 5-byte AES-128-ECB HP mask directly from 16-byte HP key at [off..off+16) inside 96 B 1-RTT slot. */
// local
/** @param {bigint} slot96 @param {bigint} off @param {string} sample16 @returns {(string | null)} */
function acr_quic_sansio_core__hpFrom1rttSlice(slot96, off, sample16) {
  if (((slot96 <= 0n) ||
    (!al_truthy(secretSlotLiveP(slot96))) ||
    (!(secretSlotLen(slot96) === 96n)) ||
    (!(al_len(sample16) === 16n)))) {
    return null;
  } else {
    const hps = secretSlotSlice(slot96, off, 16n);
    const blk = secretSlotAes128Ecb(hps, sample16);
    const _w = acr_quic_sansio_core__wipeSl(hps);
    return al_sub(blk, 0n, 5n);
  }
}

/**
 * Decoded non-secret handshake state (ALL secret keys live exclusively in SecretSlot handles;
 * wrapped-fkc is AEAD-sealed under wrap-sl so zero plaintext secrets reside in hs-state).
 */
class AcrQuicSansioCore__HsState {
  constructor(stage, initSl, hsSl, wrapSl, hsSecSl, clientScid, origDcid, transcript, hsBuf, wrappedFkc) {
    this.stage = stage;
    this.initSl = initSl;
    this.hsSl = hsSl;
    this.wrapSl = wrapSl;
    this.hsSecSl = hsSecSl;
    this.clientScid = clientScid;
    this.origDcid = origDcid;
    this.transcript = transcript;
    this.hsBuf = hsBuf;
    this.wrappedFkc = wrappedFkc;
    Object.freeze(this);
  }
}

/** Encode a length-prefixed field (u32be len || bytes). */
// local
/** @param {string} s @returns {string} */
function acr_quic_sansio_core__lpEnc(s) {
  const n = al_len(s);
  return (acr_quic_sansio_core__u16be((n >> 16n)) + acr_quic_sansio_core__u16be((n & 65535n)) + s);
}

/** Encode an integer field as decimal ASCII length-prefixed string. */
// local
/** @param {bigint} v @returns {string} */
function acr_quic_sansio_core__lpInt(v) {
  return acr_quic_sansio_core__lpEnc(al_str(v));
}

/** Decode one length-prefixed field at s[p..end) returning (bytes . next-p) or nil. */
// local
/** @param {string} s @param {bigint} p @param {bigint} end @returns {([string, bigint] | null)} */
function acr_quic_sansio_core__lpDec(s, p, end) {
  if ((al_wrap((p + 4n)) > end)) {
    return null;
  } else {
    const n = bytesU32beAt(s, p);
    if (((n < 0n) || (al_wrap((al_wrap((p + 4n)) + n)) > end))) {
      return null;
    } else {
      return cons(
        al_sub(s, al_wrap((p + 4n)), al_wrap((al_wrap((p + 4n)) + n))),
        al_wrap((al_wrap((p + 4n)) + n))
      );
    }
  }
}

/** Serialize HsState into hs-state string (non-secret handles + public TLS handshake bytes + AEAD-wrapped fk_c). */
// local
/** @param {AcrQuicSansioCore__HsState} h @returns {string} */
function acr_quic_sansio_core__encodeHsState(h) {
  return ("QSO1" + acr_quic_sansio_core__lpInt(acr_quic_sansio_core__hsstateStage(h)) + acr_quic_sansio_core__lpInt(acr_quic_sansio_core__hsstateInitSl(h)) + acr_quic_sansio_core__lpInt(acr_quic_sansio_core__hsstateHsSl(h)) + acr_quic_sansio_core__lpInt(acr_quic_sansio_core__hsstateWrapSl(h)) + acr_quic_sansio_core__lpInt(acr_quic_sansio_core__hsstateHsSecSl(h)) + acr_quic_sansio_core__lpEnc(acr_quic_sansio_core__hsstateClientScid(h)) + acr_quic_sansio_core__lpEnc(acr_quic_sansio_core__hsstateOrigDcid(h)) + acr_quic_sansio_core__lpEnc(acr_quic_sansio_core__hsstateTranscript(h)) + acr_quic_sansio_core__lpEnc(acr_quic_sansio_core__hsstateHsBuf(h)) + acr_quic_sansio_core__lpEnc(acr_quic_sansio_core__hsstateWrappedFkc(h)));
}

/** Extract string value from a proven non-null lp-dec pair. */
// local
/** @param {([string, bigint] | null)} p @returns {string} */
function acr_quic_sansio_core__lpVal(p) {
  if ((p === null)) {
    return "";
  } else {
    return head(p);
  }
}

/** Deserialize hs-state string back into HsState, or nil on empty/malformed state. */
// local
/** @param {string} s @returns {(AcrQuicSansioCore__HsState | null)} */
function acr_quic_sansio_core__decodeHsState(s) {
  const n = al_len(s);
  if (((n < 4n) || (!(al_equal(al_sub(s, 0n, 4n), "QSO1"))))) {
    return null;
  } else {
    const f0 = acr_quic_sansio_core__lpDec(s, 4n, n);
    const f1 = ((f0 === null) ? null : acr_quic_sansio_core__lpDec(s, tail(f0), n));
    const f2 = ((f1 === null) ? null : acr_quic_sansio_core__lpDec(s, tail(f1), n));
    const f3 = ((f2 === null) ? null : acr_quic_sansio_core__lpDec(s, tail(f2), n));
    const f4 = ((f3 === null) ? null : acr_quic_sansio_core__lpDec(s, tail(f3), n));
    const f5 = ((f4 === null) ? null : acr_quic_sansio_core__lpDec(s, tail(f4), n));
    const f6 = ((f5 === null) ? null : acr_quic_sansio_core__lpDec(s, tail(f5), n));
    const f7 = ((f6 === null) ? null : acr_quic_sansio_core__lpDec(s, tail(f6), n));
    const f8 = ((f7 === null) ? null : acr_quic_sansio_core__lpDec(s, tail(f7), n));
    const f9 = ((f8 === null) ? null : acr_quic_sansio_core__lpDec(s, tail(f8), n));
    if (((f9 === null) || (!(tail(f9) === n)))) {
      return null;
    } else {
      return acr_quic_sansio_core__makeHsstate(
        al_int(acr_quic_sansio_core__lpVal(f0)),
        al_int(acr_quic_sansio_core__lpVal(f1)),
        al_int(acr_quic_sansio_core__lpVal(f2)),
        al_int(acr_quic_sansio_core__lpVal(f3)),
        al_int(acr_quic_sansio_core__lpVal(f4)),
        acr_quic_sansio_core__lpVal(f5),
        acr_quic_sansio_core__lpVal(f6),
        acr_quic_sansio_core__lpVal(f7),
        acr_quic_sansio_core__lpVal(f8),
        acr_quic_sansio_core__lpVal(f9)
      );
    }
  }
}

/** Parse post-FIN pending Handshake TX handle "QHSF:<hs-sl>" (used solely to seal Client Finished once). */
// local
/** @param {string} s @returns {bigint} */
function acr_quic_sansio_core__parsePendingHsSl(s) {
  if (((al_len(s) > 5n) && al_equal(al_sub(s, 0n, 5n), "QHSF:"))) {
    return al_int(al_sub(s, 5n, al_len(s)));
  } else {
    return 0n;
  }
}

/** Parse previous-epoch 1-RTT RX secret handle "QPRV:<prev-sl>" (transient 3-PTO KU overlap window). */
// local
/** @param {string} s @returns {bigint} */
function acr_quic_sansio_core__parsePrevRxSl(s) {
  if (((al_len(s) > 5n) && al_equal(al_sub(s, 0n, 5n), "QPRV:"))) {
    return al_int(al_sub(s, 5n, al_len(s)));
  } else {
    return 0n;
  }
}

/** Wipe every SecretSlot referenced by HsState. */
// local
/** @param {(AcrQuicSansioCore__HsState | null)} h @returns {boolean} */
function acr_quic_sansio_core__wipeHsStateBang(h) {
  if ((h === null)) {
    return null;
  } else {
    const _1 = acr_quic_sansio_core__wipeSl(acr_quic_sansio_core__hsstateInitSl(h));
    const _2 = acr_quic_sansio_core__wipeSl(acr_quic_sansio_core__hsstateHsSl(h));
    const _3 = acr_quic_sansio_core__wipeSl(acr_quic_sansio_core__hsstateWrapSl(h));
    const _4 = acr_quic_sansio_core__wipeSl(acr_quic_sansio_core__hsstateHsSecSl(h));
    return true;
  }
}

/**
 * Initialize a pure sans-I/O QUIC crypto context from orig-dcid, client-scid, and a 32-byte seed.
 * Moves seed and Initial secrets immediately into non-moving wipeable SecretSlots.
 */
/** @param {bigint} sessionId @param {bigint} gen @param {string} origDcid @param {string} clientScid @param {string} seed32 @returns {r.Result<AcrQuicSansioCore__QsoCtx, string>} */
function acr_quic_sansio_core__qsoInitCtx(sessionId, gen, origDcid, clientScid, seed32) {
  if (((al_len(origDcid) < 1n) || (al_len(origDcid) > 20n))) {
    return r.err("ERR_ARG");
  } else if ((al_len(clientScid) > 20n)) {
    return r.err("ERR_ARG");
  } else if ((!(al_len(seed32) === 32n))) {
    return r.err("ERR_ARG");
  } else {
    const initSl = acr_quic_sansio_core__deriveInitialPairSlot(origDcid);
    const wrapSl = secretSlotFromBytes(c.sha256(("qso-wrap:" + seed32)));
    const hs = acr_quic_sansio_core__makeHsstate(0n, initSl, 0n, wrapSl, 0n, clientScid, origDcid, "", "", "");
    return r.ok(
      acr_quic_sansio_core__makeQsoctx(
        sessionId,
        gen,
        acr_quic_sansio_core__qsoSuiteGcm128(),
        acr_quic_sansio_core__qsoAeadLimitGcm(),
        0n,
        0n,
        0n,
        0n,
        null,
        null,
        initSl,
        acr_quic_sansio_core__encodeHsState(hs)
      )
    );
  }
}

/**
 * Re-key Initial secrets after a verified RFC 9000 Retry packet (Stage 0/1 only; wipes previous Initial
 * SecretSlot and resets handshake transcript/buffer for the post-Retry ClientHello).
 */
/** @param {AcrQuicSansioCore__QsoCtx} cr @param {string} retryScid @returns {r.Result<AcrQuicSansioCore__QsoCtx, string>} */
function acr_quic_sansio_core__qsoRekeyInitialBang(cr, retryScid) {
  const hs = acr_quic_sansio_core__decodeHsState(acr_quic_sansio_core__qsoctxHsState(cr));
  if ((al_truthy(acr_quic_sansio_core__qsoctxScrubbed(cr)) || (hs === null))) {
    return r.err("ERR_STATE");
  } else if (((!(acr_quic_sansio_core__hsstateStage(hs) === 0n)) &&
    (!(acr_quic_sansio_core__hsstateStage(hs) === 1n)))) {
    return r.err("ERR_STATE");
  } else if (((al_len(retryScid) < 1n) || (al_len(retryScid) > 20n))) {
    return r.err("ERR_ARG");
  } else {
    const _w = acr_quic_sansio_core__wipeSl(acr_quic_sansio_core__hsstateInitSl(hs));
    const ninit = acr_quic_sansio_core__deriveInitialPairSlot(retryScid);
    const hs2 = acr_quic_sansio_core__makeHsstate(
      0n,
      ninit,
      acr_quic_sansio_core__hsstateHsSl(hs),
      acr_quic_sansio_core__hsstateWrapSl(hs),
      acr_quic_sansio_core__hsstateHsSecSl(hs),
      acr_quic_sansio_core__hsstateClientScid(hs),
      acr_quic_sansio_core__hsstateOrigDcid(hs),
      "",
      "",
      ""
    );
    return r.ok(
      acr_quic_sansio_core__makeQsoctx(
        acr_quic_sansio_core__qsoctxSessionId(cr),
        acr_quic_sansio_core__qsoctxGen(cr),
        acr_quic_sansio_core__qsoctxSuiteId(cr),
        acr_quic_sansio_core__qsoctxAeadLimit(cr),
        acr_quic_sansio_core__qsoctxRxKuEpoch(cr),
        acr_quic_sansio_core__qsoctxTxKuEpoch(cr),
        acr_quic_sansio_core__qsoctxCurRxPhase(cr),
        acr_quic_sansio_core__qsoctxCurTxPhase(cr),
        acr_quic_sansio_core__qsoctxPrevKeyLive(cr),
        null,
        ninit,
        acr_quic_sansio_core__encodeHsState(hs2)
      )
    );
  }
}

/**
 * Discard Handshake keys upon RFC 9001 Section 4.9.2 handshake confirmation (HANDSHAKE_DONE):
 * wipes the retained post-FIN Handshake SecretSlot and clears hs-state to "".
 */
/** @param {AcrQuicSansioCore__QsoCtx} cr @returns {AcrQuicSansioCore__QsoCtx} */
function acr_quic_sansio_core__qsoDiscardHsKeysBang(cr) {
  const pendSl = acr_quic_sansio_core__parsePendingHsSl(acr_quic_sansio_core__qsoctxHsState(cr));
  if ((pendSl <= 0n)) {
    return cr;
  } else {
    const _w = acr_quic_sansio_core__wipeSl(pendSl);
    return acr_quic_sansio_core__makeQsoctx(
      acr_quic_sansio_core__qsoctxSessionId(cr),
      acr_quic_sansio_core__qsoctxGen(cr),
      acr_quic_sansio_core__qsoctxSuiteId(cr),
      acr_quic_sansio_core__qsoctxAeadLimit(cr),
      acr_quic_sansio_core__qsoctxRxKuEpoch(cr),
      acr_quic_sansio_core__qsoctxTxKuEpoch(cr),
      acr_quic_sansio_core__qsoctxCurRxPhase(cr),
      acr_quic_sansio_core__qsoctxCurTxPhase(cr),
      acr_quic_sansio_core__qsoctxPrevKeyLive(cr),
      acr_quic_sansio_core__qsoctxScrubbed(cr),
      acr_quic_sansio_core__qsoctxOpaqueHandle(cr),
      ""
    );
  }
}

/**
 * Retire previous-epoch 1-RTT RX SecretSlot after RFC 9001 Section 6.5 3-PTO reordering window,
 * restoring hs-state == "" and prev-key-live == nil for strict forward secrecy.
 */
/** @param {AcrQuicSansioCore__QsoCtx} cr @returns {AcrQuicSansioCore__QsoCtx} */
function acr_quic_sansio_core__qsoKuRetirePrevBang(cr) {
  const prevSl = acr_quic_sansio_core__parsePrevRxSl(acr_quic_sansio_core__qsoctxHsState(cr));
  if (((prevSl <= 0n) && (!al_truthy(acr_quic_sansio_core__qsoctxPrevKeyLive(cr))))) {
    return cr;
  } else {
    const _w = acr_quic_sansio_core__wipeSl(prevSl);
    return acr_quic_sansio_core__makeQsoctx(
      acr_quic_sansio_core__qsoctxSessionId(cr),
      acr_quic_sansio_core__qsoctxGen(cr),
      acr_quic_sansio_core__qsoctxSuiteId(cr),
      acr_quic_sansio_core__qsoctxAeadLimit(cr),
      acr_quic_sansio_core__qsoctxRxKuEpoch(cr),
      acr_quic_sansio_core__qsoctxTxKuEpoch(cr),
      acr_quic_sansio_core__qsoctxCurRxPhase(cr),
      acr_quic_sansio_core__qsoctxCurTxPhase(cr),
      null,
      acr_quic_sansio_core__qsoctxScrubbed(cr),
      acr_quic_sansio_core__qsoctxOpaqueHandle(cr),
      ""
    );
  }
}

/** Unconditionally wipe EVERY live SecretSlot (handshake + pending FIN + prev RX + 1-RTT) and clear hs-state to "". */
/** @param {AcrQuicSansioCore__QsoCtx} cr @returns {AcrQuicSansioCore__QsoCtx} */
function acr_quic_sansio_core__qsoScrubKeysBang(cr) {
  const _1 = acr_quic_sansio_core__wipeHsStateBang(acr_quic_sansio_core__decodeHsState(acr_quic_sansio_core__qsoctxHsState(cr)));
  const _2 = acr_quic_sansio_core__wipeSl(acr_quic_sansio_core__parsePendingHsSl(acr_quic_sansio_core__qsoctxHsState(cr)));
  const _3 = acr_quic_sansio_core__wipeSl(acr_quic_sansio_core__parsePrevRxSl(acr_quic_sansio_core__qsoctxHsState(cr)));
  const _4 = acr_quic_sansio_core__wipeSl(acr_quic_sansio_core__qsoctxOpaqueHandle(cr));
  return acr_quic_sansio_core__makeQsoctx(
    acr_quic_sansio_core__qsoctxSessionId(cr),
    acr_quic_sansio_core__qsoctxGen(cr),
    acr_quic_sansio_core__qsoctxSuiteId(cr),
    acr_quic_sansio_core__qsoctxAeadLimit(cr),
    acr_quic_sansio_core__qsoctxRxKuEpoch(cr),
    acr_quic_sansio_core__qsoctxTxKuEpoch(cr),
    acr_quic_sansio_core__qsoctxCurRxPhase(cr),
    acr_quic_sansio_core__qsoctxCurTxPhase(cr),
    null,
    true,
    0n,
    ""
  );
}

/** True iff cr is unwiped and its opaque-handle SecretSlot is live. */
/** @param {AcrQuicSansioCore__QsoCtx} cr @returns {boolean} */
function acr_quic_sansio_core__qsoSlotsLiveP(cr) {
  return (
    (!al_truthy(acr_quic_sansio_core__qsoctxScrubbed(cr)))
      ? (
        (acr_quic_sansio_core__qsoctxOpaqueHandle(cr) > 0n)
          ? secretSlotLiveP(acr_quic_sansio_core__qsoctxOpaqueHandle(cr))
          : null
      )
      : null
  );
}

/** Compute the 16-byte RFC 9001 Section 5.8 Retry Integrity Tag over orig-dcid and retry-pkt-without-tag. */
/** @param {string} origDcid @param {string} retryNoTag @returns {string} */
function acr_quic_sansio_core__qsoComputeRetryTag(origDcid, retryNoTag) {
  const key = acr_quic_sansio_core__hx("be0c690b9f66575a1d766b54e368c84e");
  const nonce = acr_quic_sansio_core__hx("461599d35d632bf2239825bb");
  const pseudo = (bytesByte(al_len(origDcid)) + origDcid + retryNoTag);
  return bytesAes128GcmSeal(key, nonce, pseudo, "");
}

/** Verify RFC 9001 Section 5.8 Retry Integrity Tag on raw-retry-pkt in constant time. */
/** @param {string} origDcid @param {string} rawRetryPkt @returns {boolean} */
function acr_quic_sansio_core__qsoVerifyRetryTag(origDcid, rawRetryPkt) {
  const n = al_len(rawRetryPkt);
  if (((al_len(origDcid) > 20n) || (n < 17n))) {
    return null;
  } else {
    const want = acr_quic_sansio_core__qsoComputeRetryTag(origDcid, al_sub(rawRetryPkt, 0n, al_wrap((n - 16n))));
    const got = al_sub(rawRetryPkt, al_wrap((n - 16n)), n);
    return c.ctEq(want, got);
  }
}

/** Seal an Initial packet (client TX = [0..32) of init-sl). */
/** @param {AcrQuicSansioCore__QsoCtx} cr @param {bigint} pn @param {string} hdr @param {string} pt @returns {r.Result<[AcrQuicSansioCore__QsoCtx, string], string>} */
function acr_quic_sansio_core__qsoSealInitial(cr, pn, hdr, pt) {
  const hs = acr_quic_sansio_core__decodeHsState(acr_quic_sansio_core__qsoctxHsState(cr));
  if ((al_truthy(acr_quic_sansio_core__qsoctxScrubbed(cr)) || (hs === null))) {
    return r.err("ERR_STATE");
  } else {
    const ct = acr_quic_sansio_core__sealFromSecSlice(acr_quic_sansio_core__hsstateInitSl(hs), 0n, pn, hdr, pt);
    if ((ct === null)) {
      return r.err("ERR_PROTO");
    } else {
      return r.ok(cons(cr, ct));
    }
  }
}

/** Open an Initial packet (client RX = [32..64) of init-sl). */
/** @param {AcrQuicSansioCore__QsoCtx} cr @param {bigint} pn @param {string} hdr @param {string} ct @returns {r.Result<[AcrQuicSansioCore__QsoCtx, string], string>} */
function acr_quic_sansio_core__qsoOpenInitial(cr, pn, hdr, ct) {
  const hs = acr_quic_sansio_core__decodeHsState(acr_quic_sansio_core__qsoctxHsState(cr));
  if ((al_truthy(acr_quic_sansio_core__qsoctxScrubbed(cr)) || (hs === null))) {
    return r.err("ERR_STATE");
  } else {
    const pt = acr_quic_sansio_core__openFromSecSlice(acr_quic_sansio_core__hsstateInitSl(hs), 32n, pn, hdr, ct);
    if ((pt === null)) {
      return r.err("ERR_PROTO");
    } else {
      return r.ok(cons(cr, pt));
    }
  }
}

/**
 * Seal a Handshake packet (client TX = [0..32) of hs-sl); keeps QHSF:<hs-sl> alive for HP masking and
 * Client Finished retransmission until explicit qso-discard-hs-keys! on HANDSHAKE_DONE or qso-scrub-keys!.
 */
/** @param {AcrQuicSansioCore__QsoCtx} cr @param {bigint} pn @param {string} hdr @param {string} pt @returns {r.Result<[AcrQuicSansioCore__QsoCtx, string], string>} */
function acr_quic_sansio_core__qsoSealHs(cr, pn, hdr, pt) {
  const hs = acr_quic_sansio_core__decodeHsState(acr_quic_sansio_core__qsoctxHsState(cr));
  const pendSl = acr_quic_sansio_core__parsePendingHsSl(acr_quic_sansio_core__qsoctxHsState(cr));
  if (al_truthy(acr_quic_sansio_core__qsoctxScrubbed(cr))) {
    return r.err("ERR_STATE");
  } else if (((!(hs === null)) && (acr_quic_sansio_core__hsstateHsSl(hs) > 0n))) {
    const ct = acr_quic_sansio_core__sealFromSecSlice(acr_quic_sansio_core__hsstateHsSl(hs), 0n, pn, hdr, pt);
    if ((ct === null)) {
      return r.err("ERR_PROTO");
    } else {
      return r.ok(cons(cr, ct));
    }
  } else if ((pendSl > 0n)) {
    const ct = acr_quic_sansio_core__sealFromSecSlice(pendSl, 0n, pn, hdr, pt);
    if ((ct === null)) {
      return r.err("ERR_PROTO");
    } else {
      return r.ok(cons(cr, ct));
    }
  } else {
    return r.err("ERR_STATE");
  }
}

/** Open a Handshake packet (client RX = [32..64) of hs-sl, including Handshake ACKs while QHSF:<hs-sl> is live). */
/** @param {AcrQuicSansioCore__QsoCtx} cr @param {bigint} pn @param {string} hdr @param {string} ct @returns {r.Result<[AcrQuicSansioCore__QsoCtx, string], string>} */
function acr_quic_sansio_core__qsoOpenHs(cr, pn, hdr, ct) {
  const hs = acr_quic_sansio_core__decodeHsState(acr_quic_sansio_core__qsoctxHsState(cr));
  const pendSl = acr_quic_sansio_core__parsePendingHsSl(acr_quic_sansio_core__qsoctxHsState(cr));
  if (al_truthy(acr_quic_sansio_core__qsoctxScrubbed(cr))) {
    return r.err("ERR_STATE");
  } else if (((!(hs === null)) && (acr_quic_sansio_core__hsstateHsSl(hs) > 0n))) {
    const pt = acr_quic_sansio_core__openFromSecSlice(acr_quic_sansio_core__hsstateHsSl(hs), 32n, pn, hdr, ct);
    if ((pt === null)) {
      return r.err("ERR_PROTO");
    } else {
      return r.ok(cons(cr, pt));
    }
  } else if ((pendSl > 0n)) {
    const pt = acr_quic_sansio_core__openFromSecSlice(pendSl, 32n, pn, hdr, ct);
    if ((pt === null)) {
      return r.err("ERR_PROTO");
    } else {
      return r.ok(cons(cr, pt));
    }
  } else {
    return r.err("ERR_STATE");
  }
}

/** True iff cr holds an active 96-byte post-handshake 1-RTT SecretSlot. */
// local
/** @param {AcrQuicSansioCore__QsoCtx} cr @returns {boolean} */
function acr_quic_sansio_core__app1rttReadyP(cr) {
  return (
    (!al_truthy(acr_quic_sansio_core__qsoctxScrubbed(cr)))
      ? (
        (acr_quic_sansio_core__qsoctxOpaqueHandle(cr) > 0n)
          ? (
            al_truthy(secretSlotLiveP(acr_quic_sansio_core__qsoctxOpaqueHandle(cr)))
              ? al_bool((secretSlotLen(acr_quic_sansio_core__qsoctxOpaqueHandle(cr)) === 96n))
              : null
          )
          : null
      )
      : null
  );
}

/** Seal a 1-RTT packet using cur_tx_sec at [0..32) of the 96 B SecretSlot. */
/** @param {AcrQuicSansioCore__QsoCtx} cr @param {bigint} pn @param {string} hdr @param {string} pt @returns {r.Result<[AcrQuicSansioCore__QsoCtx, string], string>} */
function acr_quic_sansio_core__qsoSeal1rtt(cr, pn, hdr, pt) {
  if ((!al_truthy(acr_quic_sansio_core__app1rttReadyP(cr)))) {
    return r.err("ERR_STATE");
  } else {
    const ct = acr_quic_sansio_core__sealFromSecSlice(acr_quic_sansio_core__qsoctxOpaqueHandle(cr), 0n, pn, hdr, pt);
    if ((ct === null)) {
      return r.err("ERR_PROTO");
    } else {
      return r.ok(cons(cr, ct));
    }
  }
}

/** Open a current-phase 1-RTT packet using cur_rx_sec at [32..64) of the 96 B SecretSlot. */
/** @param {AcrQuicSansioCore__QsoCtx} cr @param {bigint} pn @param {string} hdr @param {string} ct @returns {r.Result<[AcrQuicSansioCore__QsoCtx, string], string>} */
function acr_quic_sansio_core__qsoOpen1rttCur(cr, pn, hdr, ct) {
  if ((!al_truthy(acr_quic_sansio_core__app1rttReadyP(cr)))) {
    return r.err("ERR_STATE");
  } else {
    const pt = acr_quic_sansio_core__openFromSecSlice(acr_quic_sansio_core__qsoctxOpaqueHandle(cr), 32n, pn, hdr, ct);
    if ((pt === null)) {
      return r.err("ERR_PROTO");
    } else {
      return r.ok(cons(cr, pt));
    }
  }
}

/** Open a reordered previous-phase 1-RTT packet using the retained prev_rx SecretSlot (only when prev-key-live). */
/** @param {AcrQuicSansioCore__QsoCtx} cr @param {bigint} pn @param {string} hdr @param {string} ct @returns {r.Result<[AcrQuicSansioCore__QsoCtx, string], string>} */
function acr_quic_sansio_core__qsoOpen1rttPrev(cr, pn, hdr, ct) {
  const prevSl = acr_quic_sansio_core__parsePrevRxSl(acr_quic_sansio_core__qsoctxHsState(cr));
  if (((!al_truthy(acr_quic_sansio_core__app1rttReadyP(cr))) ||
    (!al_truthy(acr_quic_sansio_core__qsoctxPrevKeyLive(cr))) ||
    (prevSl <= 0n))) {
    return r.err("ERR_STATE");
  } else {
    const pt = acr_quic_sansio_core__openFromSecSlice(prevSl, 0n, pn, hdr, ct);
    if ((pt === null)) {
      return r.err("ERR_PROTO");
    } else {
      return r.ok(cons(cr, pt));
    }
  }
}

/**
 * Probe a candidate opposite-phase 1-RTT packet under ku(cur_rx_sec) WITHOUT mutating cr;
 * mints a valid QsoCandToken ONLY on AEAD authentication success.
 */
/** @param {AcrQuicSansioCore__QsoCtx} cr @param {bigint} pn @param {string} hdr @param {string} ct @returns {r.Result<[string, AcrQuicSansioCore__QsoCandToken], string>} */
function acr_quic_sansio_core__qsoOpen1rttCand(cr, pn, hdr, ct) {
  if (((!al_truthy(acr_quic_sansio_core__app1rttReadyP(cr))) || (pn < 0n) || (al_len(ct) < 16n))) {
    return r.err("ERR_STATE");
  } else {
    const sl = acr_quic_sansio_core__qsoctxOpaqueHandle(cr);
    const curRx = secretSlotSlice(sl, 32n, 32n);
    const candRx = secretSlotHkdfExpand(1n, curRx, acr_quic_sansio_core__hkdfLabelInfo(32n, "quic ku", ""), 32n);
    const ks = secretSlotHkdfExpand(1n, candRx, acr_quic_sansio_core__hkdfLabelInfo(16n, "quic key", ""), 16n);
    const iv = secretSlotHkdfIv12(1n, candRx, acr_quic_sansio_core__hkdfLabelInfo(12n, "quic iv", ""));
    const pt = secretSlotAeadOpen(1n, ks, acr_quic_sansio_core__pnNonce(iv, pn), hdr, ct);
    const _w1 = acr_quic_sansio_core__wipeSl(ks);
    const _w2 = acr_quic_sansio_core__wipeSl(candRx);
    const _w3 = acr_quic_sansio_core__wipeSl(curRx);
    if ((pt === null)) {
      return r.err("ERR_PROTO");
    } else {
      const rxEp = acr_quic_sansio_core__qsoctxRxKuEpoch(cr);
      return r.ok(
        cons(
          pt,
          acr_quic_sansio_core__makeQsocandtoken(
            acr_quic_sansio_core__qsoctxSessionId(cr),
            acr_quic_sansio_core__qsoctxGen(cr),
            rxEp,
            al_wrap((rxEp + 1n)),
            (acr_quic_sansio_core__qsoctxCurRxPhase(cr) ^ 1n),
            pn,
            true
          )
        )
      );
    }
  }
}

/**
 * Atomically commit a verified candidate RX Key Update and respond with TX rotation when rx_epoch' > tx_epoch
 * (RFC 9001 Section 6.2), rejecting pre-confirmation KU and wiping superseded SecretSlots deterministically.
 */
/** @param {AcrQuicSansioCore__QsoCtx} cr @param {AcrQuicSansioCore__QsoCandToken} tok @returns {r.Result<AcrQuicSansioCore__QsoCtx, string>} */
function acr_quic_sansio_core__qsoKuCommitRxAndRespondTxBang(cr, tok) {
  if (((!al_truthy(acr_quic_sansio_core__app1rttReadyP(cr))) ||
    (acr_quic_sansio_core__parsePendingHsSl(acr_quic_sansio_core__qsoctxHsState(cr)) > 0n))) {
    return r.err("ERR_STATE");
  } else if (((!al_truthy(acr_quic_sansio_core__qsocandtokenValid(tok))) ||
    (!(acr_quic_sansio_core__qsocandtokenSessionId(tok) === acr_quic_sansio_core__qsoctxSessionId(cr))) ||
    (!(acr_quic_sansio_core__qsocandtokenGen(tok) === acr_quic_sansio_core__qsoctxGen(cr))) ||
    (!(acr_quic_sansio_core__qsocandtokenPrevRxEpoch(tok) === acr_quic_sansio_core__qsoctxRxKuEpoch(cr))) ||
    (!(acr_quic_sansio_core__qsocandtokenNextRxEpoch(tok) === al_wrap((acr_quic_sansio_core__qsoctxRxKuEpoch(cr) + 1n)))) ||
    (!(acr_quic_sansio_core__qsocandtokenNextPhase(tok) === (acr_quic_sansio_core__qsoctxCurRxPhase(cr) ^ 1n))))) {
    return r.err("ERR_PROTO");
  } else {
    const oldSl = acr_quic_sansio_core__qsoctxOpaqueHandle(cr);
    const oldPrev = acr_quic_sansio_core__parsePrevRxSl(acr_quic_sansio_core__qsoctxHsState(cr));
    const nrxEp = acr_quic_sansio_core__qsocandtokenNextRxEpoch(tok);
    const rotTx = al_bool((nrxEp > acr_quic_sansio_core__qsoctxTxKuEpoch(cr)));
    const oldTx = secretSlotSlice(oldSl, 0n, 32n);
    const oldRx = secretSlotSlice(oldSl, 32n, 32n);
    const txHp = secretSlotSlice(oldSl, 64n, 16n);
    const rxHp = secretSlotSlice(oldSl, 80n, 16n);
    const newRx = secretSlotHkdfExpand(1n, oldRx, acr_quic_sansio_core__hkdfLabelInfo(32n, "quic ku", ""), 32n);
    const newTx = (
      al_truthy(rotTx)
        ? secretSlotHkdfExpand(1n, oldTx, acr_quic_sansio_core__hkdfLabelInfo(32n, "quic ku", ""), 32n)
        : oldTx
    );
    const newSl = acr_quic_sansio_core__pack1rtt96(newTx, newRx, txHp, rxHp);
    const _w0 = acr_quic_sansio_core__wipeSl(oldPrev);
    const _w1 = (al_truthy(rotTx) ? acr_quic_sansio_core__wipeSl(newTx) : null);
    const _w2 = acr_quic_sansio_core__wipeSl(newRx);
    const _w3 = acr_quic_sansio_core__wipeSl(oldTx);
    const _w5 = acr_quic_sansio_core__wipeSl(txHp);
    const _w6 = acr_quic_sansio_core__wipeSl(rxHp);
    const _w7 = acr_quic_sansio_core__wipeSl(oldSl);
    return r.ok(
      acr_quic_sansio_core__makeQsoctx(
        acr_quic_sansio_core__qsoctxSessionId(cr),
        acr_quic_sansio_core__qsoctxGen(cr),
        acr_quic_sansio_core__qsoctxSuiteId(cr),
        acr_quic_sansio_core__qsoctxAeadLimit(cr),
        nrxEp,
        (
          al_truthy(rotTx)
            ? al_wrap((acr_quic_sansio_core__qsoctxTxKuEpoch(cr) + 1n))
            : acr_quic_sansio_core__qsoctxTxKuEpoch(cr)
        ),
        acr_quic_sansio_core__qsocandtokenNextPhase(tok),
        (
          al_truthy(rotTx)
            ? (acr_quic_sansio_core__qsoctxCurTxPhase(cr) ^ 1n)
            : acr_quic_sansio_core__qsoctxCurTxPhase(cr)
        ),
        true,
        null,
        newSl,
        ("QPRV:" + al_str(oldRx))
      )
    );
  }
}

/**
 * Trusted QuicCryptoPort adapter bridge for os_net_quic_v1 Q8-verified peer Key Update: validates all
 * epoch/phase/session/gen/trigger-pn invariants BEFORE mutating or discarding any retained QHSF Handshake
 * SecretSlot (zero stale-slot side effects on error; callers must still authenticate via qso-open-1rtt-cand).
 */
/** @param {AcrQuicSansioCore__QsoCtx} cr @param {bigint} sid @param {bigint} gen @param {bigint} prevEp @param {bigint} nextEp @param {bigint} nextPhase @param {bigint} trigPn @param {boolean} valid @returns {r.Result<AcrQuicSansioCore__QsoCtx, string>} */
function acr_quic_sansio_core__qsoKuCommitPortEpochBang(cr, sid, gen, prevEp, nextEp, nextPhase, trigPn, valid) {
  if ((!al_truthy(acr_quic_sansio_core__app1rttReadyP(cr)))) {
    return r.err("ERR_STATE");
  } else if (((!al_truthy(valid)) ||
    (trigPn < 0n) ||
    (!(sid === acr_quic_sansio_core__qsoctxSessionId(cr))) ||
    (!(gen === acr_quic_sansio_core__qsoctxGen(cr))) ||
    (!(prevEp === acr_quic_sansio_core__qsoctxRxKuEpoch(cr))) ||
    (!(nextEp === al_wrap((acr_quic_sansio_core__qsoctxRxKuEpoch(cr) + 1n)))) ||
    (!(nextPhase === (acr_quic_sansio_core__qsoctxCurRxPhase(cr) ^ 1n))))) {
    return r.err("ERR_PROTO");
  } else {
    const cClean = acr_quic_sansio_core__qsoDiscardHsKeysBang(cr);
    return acr_quic_sansio_core__qsoKuCommitRxAndRespondTxBang(cClean, acr_quic_sansio_core__makeQsocandtoken(sid, gen, prevEp, nextEp, nextPhase, trigPn, true));
  }
}

/**
 * Trusted QuicCryptoPort adapter bridge for os_net_quic_v1 Q8-confirmed local TX Key Update:
 * validates 1-RTT readiness and tx_ku_epoch == rx_ku_epoch BEFORE discarding any retained QHSF slot.
 */
/** @param {AcrQuicSansioCore__QsoCtx} cr @returns {r.Result<AcrQuicSansioCore__QsoCtx, string>} */
function acr_quic_sansio_core__qsoKuAdvanceTxPortBang(cr) {
  if (((!al_truthy(acr_quic_sansio_core__app1rttReadyP(cr))) ||
    (!(acr_quic_sansio_core__qsoctxTxKuEpoch(cr) === acr_quic_sansio_core__qsoctxRxKuEpoch(cr))))) {
    return r.err("ERR_STATE");
  } else {
    return acr_quic_sansio_core__qsoKuAdvanceTxBang(acr_quic_sansio_core__qsoDiscardHsKeysBang(cr));
  }
}

/**
 * Locally initiate a 1-RTT TX Key Update (RFC 9001 Section 6.2): requires handshake confirmed
 * (hs keys discarded) and tx_ku_epoch == rx_ku_epoch (no unconfirmed local update in flight).
 */
/** @param {AcrQuicSansioCore__QsoCtx} cr @returns {r.Result<AcrQuicSansioCore__QsoCtx, string>} */
function acr_quic_sansio_core__qsoKuAdvanceTxBang(cr) {
  if (((!al_truthy(acr_quic_sansio_core__app1rttReadyP(cr))) ||
    (acr_quic_sansio_core__parsePendingHsSl(acr_quic_sansio_core__qsoctxHsState(cr)) > 0n) ||
    (!(acr_quic_sansio_core__qsoctxTxKuEpoch(cr) === acr_quic_sansio_core__qsoctxRxKuEpoch(cr))))) {
    return r.err("ERR_STATE");
  } else {
    const oldSl = acr_quic_sansio_core__qsoctxOpaqueHandle(cr);
    const oldTx = secretSlotSlice(oldSl, 0n, 32n);
    const curRx = secretSlotSlice(oldSl, 32n, 32n);
    const txHp = secretSlotSlice(oldSl, 64n, 16n);
    const rxHp = secretSlotSlice(oldSl, 80n, 16n);
    const newTx = secretSlotHkdfExpand(1n, oldTx, acr_quic_sansio_core__hkdfLabelInfo(32n, "quic ku", ""), 32n);
    const newSl = acr_quic_sansio_core__pack1rtt96(newTx, curRx, txHp, rxHp);
    const _w1 = acr_quic_sansio_core__wipeSl(newTx);
    const _w2 = acr_quic_sansio_core__wipeSl(oldTx);
    const _w3 = acr_quic_sansio_core__wipeSl(curRx);
    const _w5 = acr_quic_sansio_core__wipeSl(txHp);
    const _w6 = acr_quic_sansio_core__wipeSl(rxHp);
    const _w7 = acr_quic_sansio_core__wipeSl(oldSl);
    return r.ok(
      acr_quic_sansio_core__makeQsoctx(
        acr_quic_sansio_core__qsoctxSessionId(cr),
        acr_quic_sansio_core__qsoctxGen(cr),
        acr_quic_sansio_core__qsoctxSuiteId(cr),
        acr_quic_sansio_core__qsoctxAeadLimit(cr),
        acr_quic_sansio_core__qsoctxRxKuEpoch(cr),
        al_wrap((acr_quic_sansio_core__qsoctxTxKuEpoch(cr) + 1n)),
        acr_quic_sansio_core__qsoctxCurRxPhase(cr),
        (acr_quic_sansio_core__qsoctxCurTxPhase(cr) ^ 1n),
        acr_quic_sansio_core__qsoctxPrevKeyLive(cr),
        null,
        newSl,
        acr_quic_sansio_core__qsoctxHsState(cr)
      )
    );
  }
}

/** Compute 5-byte RFC 9001 Section 5.4.3 AES-128-ECB header protection mask for space (0/1/2 RX or 10/11/12 TX). */
/** @param {AcrQuicSansioCore__QsoCtx} cr @param {bigint} space @param {string} sample16 @returns {r.Result<string, string>} */
function acr_quic_sansio_core__qsoHpMask(cr, space, sample16) {
  if ((al_truthy(acr_quic_sansio_core__qsoctxScrubbed(cr)) || (!(al_len(sample16) === 16n)))) {
    return r.err("ERR_STATE");
  } else if (((space === 2n) || (space === 12n))) {
    const m = acr_quic_sansio_core__hpFrom1rttSlice(acr_quic_sansio_core__qsoctxOpaqueHandle(cr), ((space === 12n) ? 64n : 80n), sample16);
    if ((m === null)) {
      return r.err("ERR_STATE");
    } else {
      return r.ok(m);
    }
  } else {
    const hs = acr_quic_sansio_core__decodeHsState(acr_quic_sansio_core__qsoctxHsState(cr));
    const pendSl = acr_quic_sansio_core__parsePendingHsSl(acr_quic_sansio_core__qsoctxHsState(cr));
    if (((!(hs === null)) && ((space === 0n) || (space === 10n)))) {
      const m = acr_quic_sansio_core__hpFromSecSlice(acr_quic_sansio_core__hsstateInitSl(hs), ((space === 10n) ? 0n : 32n), sample16);
      if ((m === null)) {
        return r.err("ERR_STATE");
      } else {
        return r.ok(m);
      }
    } else if (((!(hs === null)) && ((space === 1n) || (space === 11n)))) {
      const m = acr_quic_sansio_core__hpFromSecSlice(acr_quic_sansio_core__hsstateHsSl(hs), ((space === 11n) ? 0n : 32n), sample16);
      if ((m === null)) {
        return r.err("ERR_STATE");
      } else {
        return r.ok(m);
      }
    } else if (((pendSl > 0n) && ((space === 1n) || (space === 11n)))) {
      const m = acr_quic_sansio_core__hpFromSecSlice(pendSl, ((space === 11n) ? 0n : 32n), sample16);
      if ((m === null)) {
        return r.err("ERR_STATE");
      } else {
        return r.ok(m);
      }
    } else {
      return r.err("ERR_STATE");
    }
  }
}

/** Empty default QsoFacts before handshake verification. */
// local
/** @returns {AcrQuicSansioCore__QsoFacts} */
function acr_quic_sansio_core__emptyFacts() {
  return acr_quic_sansio_core__makeQsofacts(0n, 0n, 0n, 0n, 0n, "", 0n, 0n);
}

/** Encode one QUIC transport parameter (id, bytes). */
// local
/** @param {bigint} id @param {string} b @returns {string} */
function acr_quic_sansio_core__tpBytes(id, b) {
  return (acr_quic_sansio_core__encVlq(id) + acr_quic_sansio_core__encVlq(al_len(b)) + b);
}

/** Encode one QUIC integer transport parameter. */
// local
/** @param {bigint} id @param {bigint} v @returns {string} */
function acr_quic_sansio_core__tpInt(id, v) {
  return acr_quic_sansio_core__tpBytes(id, acr_quic_sansio_core__encVlq(v));
}

/** Build client QUIC transport parameters carrying initial_source_connection_id and conservative limits. */
// local
/** @param {string} scid @returns {string} */
function acr_quic_sansio_core__buildClientTp(scid) {
  return (acr_quic_sansio_core__tpInt(1n, 30000n) + acr_quic_sansio_core__tpInt(3n, 1452n) + acr_quic_sansio_core__tpInt(4n, 1048576n) + acr_quic_sansio_core__tpInt(5n, 262144n) + acr_quic_sansio_core__tpInt(6n, 262144n) + acr_quic_sansio_core__tpInt(7n, 262144n) + acr_quic_sansio_core__tpInt(8n, 100n) + acr_quic_sansio_core__tpInt(9n, 100n) + acr_quic_sansio_core__tpInt(14n, 4n) + acr_quic_sansio_core__tpBytes(15n, scid));
}

/**
 * Decode QUIC transport parameters into (map id -> raw bytes), rejecting duplicates and truncation.
 * Parameter IDs span the full RFC 9000 62-bit VLQ range: IDs < 2^60 are stored by numeric i64 key in acc,
 * while unknown IDs in [2^60, 2^62-1] have unique 8-byte wire encodings tracked in seen-hi for exact
 * duplicate detection and skipped after checking their value length against remaining bytes (end - p).
 */
// local
/** @param {string} s @param {bigint} off @param {bigint} end @param {ReadonlyMap<bigint, string>} acc @param {ReadonlyMap<string, boolean>} seenHi @returns {(ReadonlyMap<bigint, string> | null)} */
function acr_quic_sansio_core__decodeTp(s, off, end, acc, seenHi) {
  if ((off >= end)) {
    return acc;
  } else {
    const b0 = al_at(s, off);
    const k = (b0 >> 6n);
    if (((k === 3n) &&
      (al_wrap((off + 8n)) <= end) &&
      ((al_wrap(((b0 & 63n) << 24n)) | (al_wrap((al_at(s, al_wrap((off + 1n))) << 16n)) | bytesU16beAt(s, al_wrap((off + 2n))))) > 268435455n))) {
      const rawId = al_sub(s, off, al_wrap((off + 8n)));
      const lenR = acr_quic_sansio_core__decVlq(s, al_wrap((off + 8n)), end);
      if (((lenR === null) || seenHi.has(rawId))) {
        return null;
      } else {
        const p = tail(lenR);
        const n = head(lenR);
        if (((n < 0n) || (n > al_wrap((end - p))))) {
          return null;
        } else {
          return acr_quic_sansio_core__decodeTp(s, al_wrap((p + n)), end, acc, mapPut(seenHi, rawId, true));
        }
      }
    } else {
      const idR = acr_quic_sansio_core__decVlq(s, off, end);
      if ((idR === null)) {
        return null;
      } else {
        const lenR = acr_quic_sansio_core__decVlq(s, tail(idR), end);
        if ((lenR === null)) {
          return null;
        } else {
          const p = tail(lenR);
          const n = head(lenR);
          if (((n < 0n) || (n > al_wrap((end - p))) || acc.has(head(idR)))) {
            return null;
          } else {
            return acr_quic_sansio_core__decodeTp(s, al_wrap((p + n)), end, mapPut(acc, head(idR), al_sub(s, p, al_wrap((p + n)))), seenHi);
          }
        }
      }
    }
  }
}

/**
 * Decode a raw QUIC transport_parameters extension body into (map id -> raw bytes) for IDs < 2^60, or nil on truncation or duplicates.
 * Unknown IDs >= 2^60 (up to 2^62 - 1) are duplicate-checked and length-checked, then skipped rather than inserted into the map.
 */
/** @param {string} s @returns {(ReadonlyMap<bigint, string> | null)} */
function acr_quic_sansio_core__qsoDecodeTransportParams(s) {
  return acr_quic_sansio_core__decodeTp(s, 0n, al_len(s), new Map(), new Map());
}

/** Decode integer transport parameter or default/error (-1). */
// local
/** @param {ReadonlyMap<bigint, string>} m @param {bigint} id @param {bigint} dflt @returns {bigint} */
function acr_quic_sansio_core__tpGetInt(m, id, dflt) {
  if ((!m.has(id))) {
    return dflt;
  } else {
    const raw = (m.get(id) ?? null);
    const r0 = acr_quic_sansio_core__decVlq(raw, 0n, al_len(raw));
    if (((!(r0 === null)) && (tail(r0) === al_len(raw)))) {
      return head(r0);
    } else {
      return -1n;
    }
  }
}

/** Build TLS 1.3 QUIC ClientHello (ALPN "h3", TLS_AES_128_GCM_SHA256, X25519MLKEM768 + X25519, ext 0x0039). */
// local
/** @param {string} sni @param {string} scid @param {string} seed32 @param {bigint} kexPolicy @returns {r.Result<string, string>} */
function acr_quic_sansio_core__buildQuicCh(sni, scid, seed32, kexPolicy) {
  const rnd = tc.hkdfExpandLabelH(32n, seed32, "qso ch random", "", 32n);
  const xpk = (
    (kexPolicy === 1n)
      ? ""
      : (() => {
        const xsk = tc.hkdfExpandLabelH(32n, seed32, "qso x25519", "", 32n);
        const __xar_m = c.x25519Base(xsk);
        if (false) {
          return p;
        }
        if (false) {
          return "";
        }
        return null;
      })()
  );
  const hybPk = (
    (kexPolicy === 2n)
      ? ""
      : (() => {
        const mlSeed = tc.hkdfExpandLabelH(32n, seed32, "qso mlkem seed", "", 64n);
        const hybXsk = tc.hkdfExpandLabelH(32n, seed32, "qso hyb x25519", "", 32n);
        const __xar_m = kem.x25519Mlkem768ClientShare(mlSeed, hybXsk);
        if (false) {
          return p;
        }
        if (false) {
          return "";
        }
        return null;
      })()
  );
  if (((!(kexPolicy === 1n)) && (!(al_len(xpk) === 32n)))) {
    return r.err("ERR_PROTO");
  } else if (((kexPolicy === 1n) && (!(al_len(hybPk) === 1216n)))) {
    return r.err("ERR_PROTO");
  } else {
    const sniExt = (
      (al_len(sni) === 0n)
        ? ""
        : acr_quic_sansio_core__tlsExt(0n, acr_quic_sansio_core__vec16((bytesByte(0n) + acr_quic_sansio_core__vec16(sni))))
    );
    const alpnExt = acr_quic_sansio_core__tlsExt(16n, acr_quic_sansio_core__vec16((bytesByte(2n) + "h3")));
    const svExt = acr_quic_sansio_core__tlsExt(43n, (bytesByte(2n) + acr_quic_sansio_core__u16be(772n)));
    const saExt = acr_quic_sansio_core__tlsExt(13n, acr_quic_sansio_core__vec16((acr_quic_sansio_core__u16be(2055n) + acr_quic_sansio_core__u16be(1027n) + acr_quic_sansio_core__u16be(1283n) + acr_quic_sansio_core__u16be(2052n) + acr_quic_sansio_core__u16be(2308n) + acr_quic_sansio_core__u16be(2309n) + acr_quic_sansio_core__u16be(2310n))));
    const useHyb = al_bool((al_len(hybPk) === 1216n));
    const onlyHyb = (al_truthy(useHyb) ? al_bool((kexPolicy === 1n)) : null);
    const groups = (al_truthy(onlyHyb) ? acr_quic_sansio_core__u16be(4588n) : (al_truthy(useHyb) ? (acr_quic_sansio_core__u16be(4588n) + acr_quic_sansio_core__u16be(29n)) : acr_quic_sansio_core__u16be(29n)));
    const shares = (al_truthy(onlyHyb) ? (acr_quic_sansio_core__u16be(4588n) + acr_quic_sansio_core__vec16(hybPk)) : (al_truthy(useHyb) ? (acr_quic_sansio_core__u16be(4588n) + acr_quic_sansio_core__vec16(hybPk) + acr_quic_sansio_core__u16be(29n) + acr_quic_sansio_core__vec16(xpk)) : (acr_quic_sansio_core__u16be(29n) + acr_quic_sansio_core__vec16(xpk))));
    const sgExt = acr_quic_sansio_core__tlsExt(10n, acr_quic_sansio_core__vec16(groups));
    const ksExt = acr_quic_sansio_core__tlsExt(51n, acr_quic_sansio_core__vec16(shares));
    const tpExt = acr_quic_sansio_core__tlsExt(57n, acr_quic_sansio_core__buildClientTp(scid));
    const exts = (sniExt + alpnExt + svExt + saExt + sgExt + ksExt + tpExt);
    const body = (acr_quic_sansio_core__u16be(771n) + rnd + bytesByte(0n) + acr_quic_sansio_core__vec16(acr_quic_sansio_core__u16be(4865n)) + (bytesByte(1n) + bytesByte(0n)) + acr_quic_sansio_core__vec16(exts));
    return r.ok(acr_quic_sansio_core__hsWrap(1n, body));
  }
}

/** Parse ServerHello extensions rejecting duplicates and malformed lengths on known extensions (43, 51). */
// local
/** @param {string} s @param {bigint} p @param {bigint} end @param {ReadonlyMap<bigint, boolean>} seen @param {bigint} ver @param {bigint} grp @param {string} sh @returns {([bigint, [bigint, string]] | null)} */
function acr_quic_sansio_core__parseShExts(s, p, end, seen, ver, grp, sh) {
  if ((p === end)) {
    return cons(ver, cons(grp, sh));
  } else if ((al_wrap((p + 4n)) > end)) {
    return null;
  } else {
    const et = acr_quic_sansio_core__rd16(s, p);
    const el = acr_quic_sansio_core__rd16(s, al_wrap((p + 2n)));
    const vp = al_wrap((p + 4n));
    const nxt = al_wrap((vp + el));
    if (((nxt > end) || seen.has(et))) {
      return null;
    } else if ((et === 43n)) {
      if ((!(el === 2n))) {
        return null;
      } else {
        return acr_quic_sansio_core__parseShExts(s, nxt, end, mapPut(seen, et, true), acr_quic_sansio_core__rd16(s, vp), grp, sh);
      }
    } else if ((et === 51n)) {
      if ((el < 4n)) {
        return null;
      } else {
        const g = acr_quic_sansio_core__rd16(s, vp);
        const kl = acr_quic_sansio_core__rd16(s, al_wrap((vp + 2n)));
        if ((!(al_wrap((4n + kl)) === el))) {
          return null;
        } else {
          return acr_quic_sansio_core__parseShExts(s, nxt, end, mapPut(seen, et, true), ver, g, al_sub(s, al_wrap((vp + 4n)), nxt));
        }
      }
    } else {
      return acr_quic_sansio_core__parseShExts(s, nxt, end, mapPut(seen, et, true), ver, grp, sh);
    }
  }
}

/**
 * Parse ServerHello body, verifying legacy_version 0x0303, 0-byte echoed session ID, TLS 1.3 (0x0304),
 * suite 0x1301, and rejecting HRR magic + RFC 8446 Section 4.1.3 downgrade sentinels.
 */
// local
/** @param {string} body @returns {([bigint, string] | null)} */
function acr_quic_sansio_core__parseSh(body) {
  const n = al_len(body);
  if ((n < 40n)) {
    return null;
  } else {
    const lver = acr_quic_sansio_core__rd16(body, 0n);
    const rnd = al_sub(body, 2n, 34n);
    const tail8 = al_sub(body, 26n, 34n);
    const sidLen = al_at(body, 34n);
    const p1 = al_wrap((35n + sidLen));
    if (((!(lver === 771n)) ||
      (!(sidLen === 0n)) ||
      al_equal(rnd, acr_quic_sansio_core__hx("cf21ad74e59a6111be1d8c021e65b891c2a211167abb8c5e079e09e2c8a8339c")) ||
      al_equal(tail8, acr_quic_sansio_core__hx("444f574e47524401")) ||
      al_equal(tail8, acr_quic_sansio_core__hx("444f574e47524400")) ||
      (al_wrap((p1 + 5n)) > n))) {
      return null;
    } else {
      const cs = acr_quic_sansio_core__rd16(body, p1);
      const comp = al_at(body, al_wrap((p1 + 2n)));
      const el = acr_quic_sansio_core__rd16(body, al_wrap((p1 + 3n)));
      if (((!(cs === 4865n)) || (!(comp === 0n)) || (!(al_wrap((al_wrap((p1 + 5n)) + el)) === n)))) {
        return null;
      } else {
        const ex = acr_quic_sansio_core__parseShExts(body, al_wrap((p1 + 5n)), n, new Map(), 0n, 0n, "");
        if (((ex === null) || (!(head(ex) === 772n)))) {
          return null;
        } else {
          return tail(ex);
        }
      }
    }
  }
}

/** Parse EncryptedExtensions rejecting duplicates and malformed ALPN lengths; returns (alpn . tp-bytes) or nil. */
// local
/** @param {string} s @param {bigint} p @param {bigint} end @param {ReadonlyMap<bigint, boolean>} seen @param {string} alpn @param {string} tp @returns {([string, string] | null)} */
function acr_quic_sansio_core__parseEeLoop(s, p, end, seen, alpn, tp) {
  if ((p === end)) {
    return cons(alpn, tp);
  } else if ((al_wrap((p + 4n)) > end)) {
    return null;
  } else {
    const et = acr_quic_sansio_core__rd16(s, p);
    const el = acr_quic_sansio_core__rd16(s, al_wrap((p + 2n)));
    const vp = al_wrap((p + 4n));
    const nxt = al_wrap((vp + el));
    if (((nxt > end) || seen.has(et))) {
      return null;
    } else if ((et === 16n)) {
      if ((el < 4n)) {
        return null;
      } else {
        const ll = acr_quic_sansio_core__rd16(s, vp);
        const pl = al_at(s, al_wrap((vp + 2n)));
        if (((!(al_wrap((2n + ll)) === el)) || (!(al_wrap((1n + pl)) === ll)) || (pl === 0n))) {
          return null;
        } else {
          return acr_quic_sansio_core__parseEeLoop(s, nxt, end, mapPut(seen, et, true), al_sub(s, al_wrap((vp + 3n)), nxt), tp);
        }
      }
    } else if ((et === 57n)) {
      return acr_quic_sansio_core__parseEeLoop(s, nxt, end, mapPut(seen, et, true), alpn, al_sub(s, vp, nxt));
    } else {
      return acr_quic_sansio_core__parseEeLoop(s, nxt, end, mapPut(seen, et, true), alpn, tp);
    }
  }
}

/**
 * Extract leaf DER certificate from a TLS 1.3 Certificate message body, requiring empty request context
 * (RFC 8446 Section 4.4.2) and valid CertificateEntry extensions bounds, or "".
 */
// local
/** @param {string} body @returns {string} */
function acr_quic_sansio_core__parseCertLeaf(body) {
  const n = al_len(body);
  if (((n < 4n) || (!(al_at(body, 0n) === 0n)))) {
    return "";
  } else {
    const clen = acr_quic_sansio_core__rd24(body, 1n);
    if (((!(al_wrap((4n + clen)) === n)) || (clen < 5n))) {
      return "";
    } else {
      const dlen = acr_quic_sansio_core__rd24(body, 4n);
      if (((dlen <= 0n) || (al_wrap((9n + dlen)) > n))) {
        return "";
      } else {
        const elen = acr_quic_sansio_core__rd16(body, al_wrap((7n + dlen)));
        if ((al_wrap((al_wrap((9n + dlen)) + elen)) > n)) {
          return "";
        } else {
          return al_sub(body, 7n, al_wrap((7n + dlen)));
        }
      }
    }
  }
}

/** True iff pins contains a 32-byte match for either SHA-256(spki-der) or raw 32-byte Ed25519 leaf pubkey. */
// local
/** @param {readonly string[]} pins @param {string} spkiPin @param {string} rawEd @returns {boolean} */
function acr_quic_sansio_core__pinMatchesP(pins, spkiPin, rawEd) {
  if ((pins === null)) {
    return null;
  } else if (((al_len(head(pins)) === 32n) &&
    (al_truthy(c.ctEq(head(pins), spkiPin)) ||
      ((al_len(rawEd) === 32n) && al_truthy(c.ctEq(head(pins), rawEd)))))) {
    return true;
  } else {
    return acr_quic_sansio_core__pinMatchesP(tail(pins), spkiPin, rawEd);
  }
}

/** Verify TLS 1.3 CertificateVerify signature over transcript hash th using parsed leaf cert public key. */
// local
/** @param {xext.X509cert} cert @param {bigint} scheme @param {string} sig @param {string} th @returns {boolean} */
function acr_quic_sansio_core__verifyLeafCv(cert, scheme, sig, th) {
  const msg = (acr_quic_sansio_core__zbytes(0n) + "                                                                " + "TLS 1.3, server CertificateVerify" + bytesByte(0n) + th);
  const pub = xext.x509certSpki(cert);
  const salg = ((scheme === 2055n) ? xext.makeSigalg("1.3.101.112", sym("ed25519"), null) : ((scheme === 1027n) ? xext.makeSigalg("1.2.840.10045.4.3.2", sym("ecdsa-sha256"), null) : ((scheme === 1283n) ? xext.makeSigalg("1.2.840.10045.4.3.3", sym("ecdsa-sha384"), null) : ((scheme === 2052n) ? xext.makeSigalg(
    "1.2.840.113549.1.1.10",
    sym("rsa-pss"),
    xext.makePssparams(sym("sha256"), sym("sha256"), 32n)
  ) : ((scheme === 2308n) ? xext.makeSigalg("2.16.840.1.101.3.4.3.17", sym("mldsa44"), null) : ((scheme === 2309n) ? xext.makeSigalg("2.16.840.1.101.3.4.3.18", sym("mldsa65"), null) : ((scheme === 2310n) ? xext.makeSigalg("2.16.840.1.101.3.4.3.19", sym("mldsa87"), null) : null)))))));
  if ((salg === null)) {
    return null;
  } else {
    const __xar_m = xver.x509VerifySignature(msg, salg, sig, pub, 2048n, null);
    if (false) {
      return ok;
    }
    if (false) {
      return null;
    }
    return null;
  }
}

/** Walk TLS 1.3 Handshake flight messages (EE, Certificate, CertificateVerify, Finished) from buf. */
// local
/** @param {string} buf @param {bigint} p @param {bigint} n @param {readonly [bigint, [string, string]][]} acc @returns {r.Result<[readonly [bigint, [string, string]][], string], string>} */
function acr_quic_sansio_core__parseHsFlight(buf, p, n, acc) {
  if ((al_wrap((n - p)) < 4n)) {
    return r.ok(cons(reverse(acc), al_sub(buf, p, n)));
  } else {
    const mt = al_at(buf, p);
    const ml = acr_quic_sansio_core__rd24(buf, al_wrap((p + 1n)));
    if ((ml > acr_quic_sansio_core__maxHsBuf())) {
      return r.err("ERR_PROTO");
    } else if ((al_wrap((al_wrap((p + 4n)) + ml)) > n)) {
      return r.ok(cons(reverse(acc), al_sub(buf, p, n)));
    } else {
      const end = al_wrap((al_wrap((p + 4n)) + ml));
      return acr_quic_sansio_core__parseHsFlight(buf, end, n, cons(cons(mt, cons(al_sub(buf, al_wrap((p + 4n)), end), al_sub(buf, p, end))), acc));
    }
  }
}

/**
 * Complete Handshake flight verification (EE + Cert + CV + Fin), derive 1-RTT 128 B SecretSlot,
 * wipe handshake SecretSlots, clear hs-state == "", and return Client Finished in tx-crypto-hs.
 */
// local
/** @param {AcrQuicSansioCore__QsoCtx} cr @param {AcrQuicSansioCore__HsState} hs @param {readonly [bigint, [string, string]][]} msgs @param {AcrQuicSansioCore__QsoPolicy} pol @returns {r.Result<[AcrQuicSansioCore__QsoCtx, AcrQuicSansioCore__QsoTlsStep], string>} */
function acr_quic_sansio_core__finishHsFlight(cr, hs, msgs, pol) {
  if ((!(al_len(msgs) === 4n))) {
    return r.err("ERR_PROTO");
  } else {
    const mEe = nth(0n, msgs);
    const mCt = nth(1n, msgs);
    const mCv = nth(2n, msgs);
    const mFn = nth(3n, msgs);
    if ((!((head(mEe) === 8n) && (head(mCt) === 11n) && (head(mCv) === 15n) && (head(mFn) === 20n)))) {
      return r.err("ERR_PROTO");
    } else {
      const eeB = head(tail(mEe));
      const eeR = (
        ((al_len(eeB) >= 2n) && (al_wrap((2n + acr_quic_sansio_core__rd16(eeB, 0n))) === al_len(eeB)))
          ? acr_quic_sansio_core__parseEeLoop(eeB, 2n, al_len(eeB), new Map(), "", "")
          : null
      );
      const tpm = ((eeR === null) ? null : acr_quic_sansio_core__qsoDecodeTransportParams(tail(eeR)));
      if (((eeR === null) || (tpm === null) || (al_len(tail(eeR)) === 0n))) {
        return r.err("ERR_PROTO");
      } else {
        const alpn = head(eeR);
        const tpOdcid = al_map_get_or(tpm, 0n, "");
        const tpIscid = al_map_get_or(tpm, 15n, "");
        const tpMd = acr_quic_sansio_core__tpGetInt(tpm, 4n, 0n);
        const tpSdBl = acr_quic_sansio_core__tpGetInt(tpm, 5n, 0n);
        const tpSdBr = acr_quic_sansio_core__tpGetInt(tpm, 6n, 0n);
        const tpSdU = acr_quic_sansio_core__tpGetInt(tpm, 7n, 0n);
        const tpMb = acr_quic_sansio_core__tpGetInt(tpm, 8n, 0n);
        const tpMu = acr_quic_sansio_core__tpGetInt(tpm, 9n, 0n);
        const tpAde = acr_quic_sansio_core__tpGetInt(tpm, 10n, 3n);
        const tpMad = acr_quic_sansio_core__tpGetInt(tpm, 11n, 25n);
        const tpAcl = acr_quic_sansio_core__tpGetInt(tpm, 14n, 2n);
        const tpMigBad = (al_bool(tpm.has(12n)) && al_bool((!(al_len((tpm.get(12n) ?? null)) === 0n))));
        const rtok = al_map_get_or(tpm, 2n, "");
        const tpOk = (
          al_equal(alpn, "h3")
            ? (
              tpm.has(0n)
                ? (
                  al_truthy(c.ctEq(tpOdcid, acr_quic_sansio_core__hsstateOrigDcid(hs)))
                    ? (
                      al_bool(tpm.has(15n)) &&
                      (
                        al_bool((al_len(tpIscid) > 0n)) &&
                        (
                          al_bool((al_len(tpIscid) <= 20n)) &&
                          (
                            (al_bool((!tpm.has(2n))) || al_bool((al_len(rtok) === 16n))) &&
                            (
                              al_bool((!al_truthy(tpMigBad))) &&
                              (
                                al_bool((tpMd >= 0n)) &&
                                (
                                  al_bool((tpSdBl >= 0n)) &&
                                  (
                                    al_bool((tpSdBr >= 0n)) &&
                                    (
                                      al_bool((tpSdU >= 0n)) &&
                                      (
                                        al_bool((tpMb >= 0n)) &&
                                        (
                                          al_bool((tpMu >= 0n)) &&
                                          (
                                            al_bool((tpAde >= 0n)) &&
                                            (
                                              al_bool((tpAde <= 20n)) &&
                                              (al_bool((tpMad >= 0n)) && (al_bool((tpMad < 16384n)) && al_bool((tpAcl >= 2n))))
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
            )
            : null
        );
        const leafDer = acr_quic_sansio_core__parseCertLeaf(head(tail(mCt)));
        const certR = ((al_truthy(tpOk) && (al_len(leafDer) > 0n)) ? x509.x509ParseDer(leafDer) : r.err("bad"));
        const cvB = head(tail(mCv));
        const trEe = (acr_quic_sansio_core__hsstateTranscript(hs) + tail(tail(mEe)));
        const trCt = (trEe + tail(tail(mCt)));
        const trCv = (trCt + tail(tail(mCv)));
        const trSf = (trCv + tail(tail(mFn)));
        const __xar_m = certR;
        if (false) {
          return r.err("ERR_PROTO");
        }
        if (false) {
          if (((al_len(cvB) < 4n) || (!(al_wrap((4n + acr_quic_sansio_core__rd16(cvB, 2n))) === al_len(cvB))))) {
            return r.err("ERR_PROTO");
          } else {
            const cvOk = acr_quic_sansio_core__verifyLeafCv(cert, acr_quic_sansio_core__rd16(cvB, 0n), al_sub(cvB, 4n, al_len(cvB)), c.sha256(trCt));
            const hasSni = al_bool((al_len(acr_quic_sansio_core__qsopolicySni(pol)) > 0n));
            const sanOk = (
              al_truthy(hasSni)
                ? (() => {
                  const __xar_m_2 = xext.x509VerifyHost(cert, acr_quic_sansio_core__qsopolicySni(pol), true);
                  if (false) {
                    return ok;
                  }
                  if (false) {
                    return null;
                  }
                  return null;
                })()
                : null
            );
            const spkiPin = c.sha256(xext.x509certSpkiDer(cert));
            const rawEd = (() => {
              const __xar_m_2 = xext.x509certSpki(cert);
              if (false) {
                return pk;
              }
              return "";
            })();
            const pinOk = acr_quic_sansio_core__pinMatchesP(acr_quic_sansio_core__qsopolicyPins(pol), spkiPin, rawEd);
            const sfinRaw = head(tail(mFn));
            const finOk = (
              (!(al_len(sfinRaw) === 32n))
                ? null
                : (() => {
                  const sHsSl = secretSlotSlice(acr_quic_sansio_core__hsstateHsSl(hs), 32n, 32n);
                  const fkSSl = secretSlotHkdfExpand(1n, sHsSl, acr_quic_sansio_core__hkdfLabelInfo(32n, "finished", ""), 32n);
                  const expSfinSl = secretSlotHmacInto(1n, fkSSl, c.sha256(trCv));
                  const gotSfinSl = secretSlotFromBytes(sfinRaw);
                  const eqOk = secretSlotCtEq(expSfinSl, gotSfinSl);
                  const _wf1 = acr_quic_sansio_core__wipeSl(sHsSl);
                  const _wf2 = acr_quic_sansio_core__wipeSl(fkSSl);
                  const _wf3 = acr_quic_sansio_core__wipeSl(expSfinSl);
                  const _wf4 = acr_quic_sansio_core__wipeSl(gotSfinSl);
                  return eqOk;
                })()
            );
            if (((!al_truthy(cvOk)) || (!al_truthy(finOk)))) {
              return r.err("ERR_PROTO");
            } else if (((!al_truthy(sanOk)) || (!al_truthy(pinOk)))) {
              return r.err("ERR_RIGHTS");
            } else {
              const hsSecSl = acr_quic_sansio_core__hsstateHsSecSl(hs);
              const dSl = secretSlotHkdfExpand(
                1n,
                hsSecSl,
                acr_quic_sansio_core__hkdfLabelInfo(32n, "derived", c.sha256("")),
                32n
              );
              const masterSl = secretSlotHmacInto(1n, dSl, acr_quic_sansio_core__zbytes(32n));
              const thSf = c.sha256(trSf);
              const cApSl = secretSlotHkdfExpand(
                1n,
                masterSl,
                acr_quic_sansio_core__hkdfLabelInfo(32n, "c ap traffic", thSf),
                32n
              );
              const sApSl = secretSlotHkdfExpand(
                1n,
                masterSl,
                acr_quic_sansio_core__hkdfLabelInfo(32n, "s ap traffic", thSf),
                32n
              );
              const txHpSl = secretSlotHkdfExpand(1n, cApSl, acr_quic_sansio_core__hkdfLabelInfo(16n, "quic hp", ""), 16n);
              const rxHpSl = secretSlotHkdfExpand(1n, sApSl, acr_quic_sansio_core__hkdfLabelInfo(16n, "quic hp", ""), 16n);
              const slot96 = acr_quic_sansio_core__pack1rtt96(cApSl, sApSl, txHpSl, rxHpSl);
              const fkC = secretSlotAeadOpen(
                2n,
                acr_quic_sansio_core__hsstateWrapSl(hs),
                acr_quic_sansio_core__zbytes(12n),
                "qso-fkc",
                acr_quic_sansio_core__hsstateWrappedFkc(hs)
              );
              const cfinVd = (((!(fkC === null)) && (al_len(fkC) === 32n)) ? c.hmacSha256(fkC, thSf) : "");
              const _wm1 = acr_quic_sansio_core__wipeSl(dSl);
              const _wm2 = acr_quic_sansio_core__wipeSl(masterSl);
              const _wm3 = acr_quic_sansio_core__wipeSl(cApSl);
              const _wm4 = acr_quic_sansio_core__wipeSl(sApSl);
              const _wm6 = acr_quic_sansio_core__wipeSl(txHpSl);
              const _wm7 = acr_quic_sansio_core__wipeSl(rxHpSl);
              const _wi = acr_quic_sansio_core__wipeSl(acr_quic_sansio_core__hsstateInitSl(hs));
              const _ww = acr_quic_sansio_core__wipeSl(acr_quic_sansio_core__hsstateWrapSl(hs));
              const _ws = acr_quic_sansio_core__wipeSl(acr_quic_sansio_core__hsstateHsSecSl(hs));
              const hybBit = ((acr_quic_sansio_core__hsstateStage(hs) === 2n) ? 1n : 0n);
              if ((!(al_len(cfinVd) === 32n))) {
                acr_quic_sansio_core__wipeSl(acr_quic_sansio_core__hsstateHsSl(hs));
                acr_quic_sansio_core__wipeSl(slot96);
                return r.err("ERR_STATE");
              } else {
                const cfinMsg = acr_quic_sansio_core__hsWrap(20n, cfinVd);
                const cr2 = acr_quic_sansio_core__makeQsoctx(
                  acr_quic_sansio_core__qsoctxSessionId(cr),
                  acr_quic_sansio_core__qsoctxGen(cr),
                  acr_quic_sansio_core__qsoSuiteGcm128(),
                  acr_quic_sansio_core__qsoctxAeadLimit(cr),
                  0n,
                  0n,
                  0n,
                  0n,
                  null,
                  null,
                  slot96,
                  ("QHSF:" + al_str(acr_quic_sansio_core__hsstateHsSl(hs)))
                );
                const facts = acr_quic_sansio_core__makeQsofacts(
                  772n,
                  0n,
                  (al_truthy(sanOk) ? 1n : 0n),
                  (al_truthy(pinOk) ? 1n : 0n),
                  hybBit,
                  alpn,
                  0n,
                  1n
                );
                const step = acr_quic_sansio_core__makeQsotlsstep(
                  "",
                  cfinMsg,
                  true,
                  true,
                  true,
                  alpn,
                  tpIscid,
                  tpOdcid,
                  al_map_get_or(tpm, 16n, ""),
                  tpMd,
                  tpSdBr,
                  tpMb,
                  tpMu,
                  rtok,
                  facts
                );
                return r.ok(cons(cr2, step));
              }
            }
          }
        }
        return null;
      }
    }
  }
}

/**
 * Execute one pure TLS-over-QUIC 1.3 handshake step (Initial CH/SH with fragmented SH buffering, or
 * Handshake EE+Cert+CV+Fin). Requires a 32-byte eph-seed32 during Stages 0 and 1.
 */
/** @param {AcrQuicSansioCore__QsoCtx} cr @param {bigint} space @param {string} inCrypto @param {AcrQuicSansioCore__QsoPolicy} pol @param {string} ephSeed32 @returns {r.Result<[AcrQuicSansioCore__QsoCtx, AcrQuicSansioCore__QsoTlsStep], string>} */
function acr_quic_sansio_core__qsoTlsStep(cr, space, inCrypto, pol, ephSeed32) {
  const hs = acr_quic_sansio_core__decodeHsState(acr_quic_sansio_core__qsoctxHsState(cr));
  if ((al_truthy(acr_quic_sansio_core__qsoctxScrubbed(cr)) || (hs === null))) {
    return r.err("ERR_STATE");
  } else if (((acr_quic_sansio_core__hsstateStage(hs) === 0n) &&
    (space === acr_quic_sansio_core__qsoSpaceInitial()) &&
    (al_len(inCrypto) === 0n))) {
    if ((!(al_len(ephSeed32) === 32n))) {
      return r.err("ERR_ARG");
    } else {
      const __xar_m = acr_quic_sansio_core__buildQuicCh(acr_quic_sansio_core__qsopolicySni(pol), acr_quic_sansio_core__hsstateClientScid(hs), ephSeed32, acr_quic_sansio_core__qsopolicyKexPolicy(pol));
      if (false) {
        return r.err(e);
      }
      if (false) {
        const hs2 = acr_quic_sansio_core__makeHsstate(
          1n,
          acr_quic_sansio_core__hsstateInitSl(hs),
          0n,
          acr_quic_sansio_core__hsstateWrapSl(hs),
          0n,
          acr_quic_sansio_core__hsstateClientScid(hs),
          acr_quic_sansio_core__hsstateOrigDcid(hs),
          ch,
          "",
          ""
        );
        const cr2 = acr_quic_sansio_core__makeQsoctx(
          acr_quic_sansio_core__qsoctxSessionId(cr),
          acr_quic_sansio_core__qsoctxGen(cr),
          acr_quic_sansio_core__qsoctxSuiteId(cr),
          acr_quic_sansio_core__qsoctxAeadLimit(cr),
          0n,
          0n,
          0n,
          0n,
          null,
          null,
          acr_quic_sansio_core__hsstateInitSl(hs),
          acr_quic_sansio_core__encodeHsState(hs2)
        );
        const st0 = acr_quic_sansio_core__makeQsotlsstep(
          ch,
          "",
          null,
          null,
          null,
          "",
          "",
          "",
          "",
          0n,
          0n,
          0n,
          0n,
          "",
          acr_quic_sansio_core__emptyFacts()
        );
        return r.ok(cons(cr2, st0));
      }
      return null;
    }
  } else if (((acr_quic_sansio_core__hsstateStage(hs) === 1n) &&
    (space === acr_quic_sansio_core__qsoSpaceInitial()))) {
    const shbuf = (acr_quic_sansio_core__hsstateHsBuf(hs) + inCrypto);
    if ((!(al_len(ephSeed32) === 32n))) {
      return r.err("ERR_ARG");
    } else if ((al_len(shbuf) > acr_quic_sansio_core__maxHsBuf())) {
      return r.err("ERR_PROTO");
    } else if ((al_len(shbuf) < 4n)) {
      const hs2 = acr_quic_sansio_core__makeHsstate(
        1n,
        acr_quic_sansio_core__hsstateInitSl(hs),
        0n,
        acr_quic_sansio_core__hsstateWrapSl(hs),
        0n,
        acr_quic_sansio_core__hsstateClientScid(hs),
        acr_quic_sansio_core__hsstateOrigDcid(hs),
        acr_quic_sansio_core__hsstateTranscript(hs),
        shbuf,
        ""
      );
      const cr2 = acr_quic_sansio_core__makeQsoctx(
        acr_quic_sansio_core__qsoctxSessionId(cr),
        acr_quic_sansio_core__qsoctxGen(cr),
        acr_quic_sansio_core__qsoctxSuiteId(cr),
        acr_quic_sansio_core__qsoctxAeadLimit(cr),
        0n,
        0n,
        0n,
        0n,
        null,
        null,
        acr_quic_sansio_core__hsstateInitSl(hs),
        acr_quic_sansio_core__encodeHsState(hs2)
      );
      return r.ok(
        cons(
          cr2,
          acr_quic_sansio_core__makeQsotlsstep(
            "",
            "",
            null,
            null,
            null,
            "",
            "",
            "",
            "",
            0n,
            0n,
            0n,
            0n,
            "",
            acr_quic_sansio_core__emptyFacts()
          )
        )
      );
    } else {
      const mt = al_at(shbuf, 0n);
      const ml = acr_quic_sansio_core__rd24(shbuf, 1n);
      if (((!(mt === 2n)) || (ml > acr_quic_sansio_core__maxHsBuf()))) {
        return r.err("ERR_PROTO");
      } else if ((al_len(shbuf) < al_wrap((4n + ml)))) {
        const hs2 = acr_quic_sansio_core__makeHsstate(
          1n,
          acr_quic_sansio_core__hsstateInitSl(hs),
          0n,
          acr_quic_sansio_core__hsstateWrapSl(hs),
          0n,
          acr_quic_sansio_core__hsstateClientScid(hs),
          acr_quic_sansio_core__hsstateOrigDcid(hs),
          acr_quic_sansio_core__hsstateTranscript(hs),
          shbuf,
          ""
        );
        const cr2 = acr_quic_sansio_core__makeQsoctx(
          acr_quic_sansio_core__qsoctxSessionId(cr),
          acr_quic_sansio_core__qsoctxGen(cr),
          acr_quic_sansio_core__qsoctxSuiteId(cr),
          acr_quic_sansio_core__qsoctxAeadLimit(cr),
          0n,
          0n,
          0n,
          0n,
          null,
          null,
          acr_quic_sansio_core__hsstateInitSl(hs),
          acr_quic_sansio_core__encodeHsState(hs2)
        );
        return r.ok(
          cons(
            cr2,
            acr_quic_sansio_core__makeQsotlsstep(
              "",
              "",
              null,
              null,
              null,
              "",
              "",
              "",
              "",
              0n,
              0n,
              0n,
              0n,
              "",
              acr_quic_sansio_core__emptyFacts()
            )
          )
        );
      } else if ((!(al_wrap((4n + ml)) === al_len(shbuf)))) {
        return r.err("ERR_PROTO");
      } else {
        const sh = acr_quic_sansio_core__parseSh(al_sub(shbuf, 4n, al_len(shbuf)));
        if ((sh === null)) {
          return r.err("ERR_PROTO");
        } else {
          const grp = head(sh);
          const peerShare = tail(sh);
          const isHyb = al_bool((grp === 4588n));
          const polOk = ((acr_quic_sansio_core__qsopolicyKexPolicy(pol) === 1n) ? isHyb : ((acr_quic_sansio_core__qsopolicyKexPolicy(pol) === 2n) ? al_bool((grp === 29n)) : (al_truthy(isHyb) ? isHyb : al_bool((grp === 29n)))));
          const ss = ((!al_truthy(polOk)) ? "" : ((al_truthy(isHyb) && (al_len(peerShare) === 1120n)) ? (() => {
            const mlSeed = tc.hkdfExpandLabelH(32n, ephSeed32, "qso mlkem seed", "", 64n);
            const hxsk = tc.hkdfExpandLabelH(32n, ephSeed32, "qso hyb x25519", "", 32n);
            const __xar_m = kem.x25519Mlkem768ClientDecaps(mlSeed, hxsk, peerShare);
            if (false) {
              return s;
            }
            if (false) {
              return "";
            }
            return null;
          })() : (((grp === 29n) && (al_len(peerShare) === 32n)) ? (() => {
            const xsk = tc.hkdfExpandLabelH(32n, ephSeed32, "qso x25519", "", 32n);
            const __xar_m = c.x25519(xsk, peerShare);
            if (false) {
              return s;
            }
            if (false) {
              return "";
            }
            return null;
          })() : "")));
          if ((al_len(ss) === 0n)) {
            return r.err("ERR_PROTO");
          } else {
            const tr = (acr_quic_sansio_core__hsstateTranscript(hs) + shbuf);
            const th = c.sha256(tr);
            const early = c.hkdfExtract(acr_quic_sansio_core__zbytes(32n), acr_quic_sansio_core__zbytes(32n));
            const d0 = tc.deriveSecretH(32n, early, "derived", "");
            const hsSecRaw = c.hkdfExtract(d0, ss);
            const hsSecSl = secretSlotFromBytes(hsSecRaw);
            const cHsRaw = tc.hkdfExpandLabelH(32n, hsSecRaw, "c hs traffic", th, 32n);
            const fkCRaw = tc.hkdfExpandLabelH(32n, cHsRaw, "finished", "", 32n);
            const wrappedFkc = secretSlotAeadSeal(
              2n,
              acr_quic_sansio_core__hsstateWrapSl(hs),
              acr_quic_sansio_core__zbytes(12n),
              "qso-fkc",
              fkCRaw
            );
            const cHsSl = secretSlotHkdfExpand(1n, hsSecSl, acr_quic_sansio_core__hkdfLabelInfo(32n, "c hs traffic", th), 32n);
            const sHsSl = secretSlotHkdfExpand(1n, hsSecSl, acr_quic_sansio_core__hkdfLabelInfo(32n, "s hs traffic", th), 32n);
            const hsPairSl = secretSlotConcat(cHsSl, sHsSl);
            const _w1 = acr_quic_sansio_core__wipeSl(cHsSl);
            const _w2 = acr_quic_sansio_core__wipeSl(sHsSl);
            const hs2 = acr_quic_sansio_core__makeHsstate(
              (al_truthy(isHyb) ? 2n : 3n),
              acr_quic_sansio_core__hsstateInitSl(hs),
              hsPairSl,
              acr_quic_sansio_core__hsstateWrapSl(hs),
              hsSecSl,
              acr_quic_sansio_core__hsstateClientScid(hs),
              acr_quic_sansio_core__hsstateOrigDcid(hs),
              tr,
              "",
              wrappedFkc
            );
            const cr2 = acr_quic_sansio_core__makeQsoctx(
              acr_quic_sansio_core__qsoctxSessionId(cr),
              acr_quic_sansio_core__qsoctxGen(cr),
              acr_quic_sansio_core__qsoctxSuiteId(cr),
              acr_quic_sansio_core__qsoctxAeadLimit(cr),
              0n,
              0n,
              0n,
              0n,
              null,
              null,
              hsPairSl,
              acr_quic_sansio_core__encodeHsState(hs2)
            );
            const st1 = acr_quic_sansio_core__makeQsotlsstep(
              "",
              "",
              true,
              null,
              null,
              "",
              "",
              "",
              "",
              0n,
              0n,
              0n,
              0n,
              "",
              acr_quic_sansio_core__emptyFacts()
            );
            return r.ok(cons(cr2, st1));
          }
        }
      }
    }
  } else if ((((acr_quic_sansio_core__hsstateStage(hs) === 2n) ||
      (acr_quic_sansio_core__hsstateStage(hs) === 3n)) &&
    (space === acr_quic_sansio_core__qsoSpaceHandshake()))) {
    const nbuf = (acr_quic_sansio_core__hsstateHsBuf(hs) + inCrypto);
    if ((al_len(nbuf) > acr_quic_sansio_core__maxHsBuf())) {
      return r.err("ERR_PROTO");
    } else {
      const __xar_m = acr_quic_sansio_core__parseHsFlight(nbuf, 0n, al_len(nbuf), null);
      if (false) {
        return r.err(e);
      }
      if (false) {
        const msgs = head(pr);
        const rem = tail(pr);
        if ((al_len(msgs) < 4n)) {
          const hs2 = acr_quic_sansio_core__makeHsstate(
            acr_quic_sansio_core__hsstateStage(hs),
            acr_quic_sansio_core__hsstateInitSl(hs),
            acr_quic_sansio_core__hsstateHsSl(hs),
            acr_quic_sansio_core__hsstateWrapSl(hs),
            acr_quic_sansio_core__hsstateHsSecSl(hs),
            acr_quic_sansio_core__hsstateClientScid(hs),
            acr_quic_sansio_core__hsstateOrigDcid(hs),
            acr_quic_sansio_core__hsstateTranscript(hs),
            nbuf,
            acr_quic_sansio_core__hsstateWrappedFkc(hs)
          );
          const cr2 = acr_quic_sansio_core__makeQsoctx(
            acr_quic_sansio_core__qsoctxSessionId(cr),
            acr_quic_sansio_core__qsoctxGen(cr),
            acr_quic_sansio_core__qsoctxSuiteId(cr),
            acr_quic_sansio_core__qsoctxAeadLimit(cr),
            0n,
            0n,
            0n,
            0n,
            null,
            null,
            acr_quic_sansio_core__qsoctxOpaqueHandle(cr),
            acr_quic_sansio_core__encodeHsState(hs2)
          );
          return r.ok(
            cons(
              cr2,
              acr_quic_sansio_core__makeQsotlsstep(
                "",
                "",
                true,
                null,
                null,
                "",
                "",
                "",
                "",
                0n,
                0n,
                0n,
                0n,
                "",
                acr_quic_sansio_core__emptyFacts()
              )
            )
          );
        } else if ((al_len(rem) > 0n)) {
          return r.err("ERR_PROTO");
        } else {
          return acr_quic_sansio_core__finishHsFlight(cr, hs, msgs, pol);
        }
      }
      return null;
    }
  } else {
    return r.err("ERR_STATE");
  }
}

/** Extract client key share (group . share-bytes) from a ClientHello built by build-quic-ch. */
// local
/** @param {string} s @param {bigint} p @param {bigint} end @returns {([bigint, string] | null)} */
function acr_quic_sansio_core__findChShare(s, p, end) {
  if ((al_wrap((p + 4n)) > end)) {
    return null;
  } else {
    const et = acr_quic_sansio_core__rd16(s, p);
    const el = acr_quic_sansio_core__rd16(s, al_wrap((p + 2n)));
    const vp = al_wrap((p + 4n));
    const nxt = al_wrap((vp + el));
    if ((nxt > end)) {
      return null;
    } else if (((et === 51n) && (el >= 6n))) {
      const g = acr_quic_sansio_core__rd16(s, al_wrap((vp + 2n)));
      const kl = acr_quic_sansio_core__rd16(s, al_wrap((vp + 4n)));
      if ((al_wrap((al_wrap((vp + 6n)) + kl)) > nxt)) {
        return null;
      } else {
        return cons(g, al_sub(s, al_wrap((vp + 6n)), al_wrap((al_wrap((vp + 6n)) + kl))));
      }
    } else {
      return acr_quic_sansio_core__findChShare(s, nxt, end);
    }
  }
}

/**
 * Build a complete RFC 9001 server handshake flight (SH + EE/Cert/CV/Fin) + server SecretSlots
 * answering client-ch for sni, orig-dcid, srv-scid, retry-scid ("" if no Retry), and 16-byte reset-token.
 */
/** @param {string} clientCh @param {string} sni @param {string} origDcid @param {string} srvScid @param {string} retryScid @param {string} resetTok16 @param {string} srvSeed32 @returns {r.Result<AcrQuicSansioCore__QsoSrvFlight, string>} */
function acr_quic_sansio_core__qsoBuildServerFlight(clientCh, sni, origDcid, srvScid, retryScid, resetTok16, srvSeed32) {
  if (((al_len(clientCh) < 45n) || (!(al_len(srvSeed32) === 32n)))) {
    return r.err("ERR_ARG");
  } else {
    const chB = al_sub(clientCh, 4n, al_len(clientCh));
    const p1 = al_wrap((35n + al_at(chB, 34n)));
    const p2 = al_wrap((al_wrap((p1 + 2n)) + acr_quic_sansio_core__rd16(chB, p1)));
    const p3 = al_wrap((al_wrap((p2 + 1n)) + al_at(chB, p2)));
    const exEnd = al_wrap((al_wrap((p3 + 2n)) + acr_quic_sansio_core__rd16(chB, p3)));
    const ks = (
      (exEnd <= al_len(chB))
        ? acr_quic_sansio_core__findChShare(chB, al_wrap((p3 + 2n)), exEnd)
        : null
    );
    if ((ks === null)) {
      return r.err("ERR_PROTO");
    } else {
      const grp = head(ks);
      const cliPub = tail(ks);
      const kexR = (
        (grp === 4588n)
          ? (() => {
            const __xar_m = kem.x25519Mlkem768ServerEncaps(
            cliPub,
            tc.hkdfExpandLabelH(32n, srvSeed32, "qso srv m", "", 32n),
            tc.hkdfExpandLabelH(32n, srvSeed32, "qso srv hyb x", "", 32n)
          );
            if (false) {
              return cons(kem.kemencCt(e), kem.kemencSs(e));
            }
            if (false) {
              return cons("", "");
            }
            return null;
          })()
          : (() => {
            const xsk = tc.hkdfExpandLabelH(32n, srvSeed32, "qso srv x", "", 32n);
            const __xar_m = c.x25519(xsk, cliPub);
            if (false) {
              const __xar_m_2 = c.x25519Base(xsk);
              if (false) {
                return cons(pk, ss);
              }
              if (false) {
                return cons("", "");
              }
              return null;
            }
            if (false) {
              return cons("", "");
            }
            return null;
          })()
      );
      const srvShare = head(kexR);
      const ss = tail(kexR);
      if ((al_len(ss) === 0n)) {
        return r.err("ERR_PROTO");
      } else {
        const srnd = tc.hkdfExpandLabelH(32n, srvSeed32, "qso sh rnd", "", 32n);
        const shExts = (acr_quic_sansio_core__tlsExt(43n, acr_quic_sansio_core__u16be(772n)) + acr_quic_sansio_core__tlsExt(51n, (acr_quic_sansio_core__u16be(grp) + acr_quic_sansio_core__vec16(srvShare))));
        const sh = acr_quic_sansio_core__hsWrap(2n, (acr_quic_sansio_core__u16be(771n) + srnd + bytesByte(0n) + acr_quic_sansio_core__u16be(4865n) + bytesByte(0n) + acr_quic_sansio_core__vec16(shExts)));
        const trSh = (clientCh + sh);
        const thSh = c.sha256(trSh);
        const early = c.hkdfExtract(acr_quic_sansio_core__zbytes(32n), acr_quic_sansio_core__zbytes(32n));
        const d0 = tc.deriveSecretH(32n, early, "derived", "");
        const hsSec = c.hkdfExtract(d0, ss);
        const cHs = tc.hkdfExpandLabelH(32n, hsSec, "c hs traffic", thSh, 32n);
        const sHs = tc.hkdfExpandLabelH(32n, hsSec, "s hs traffic", thSh, 32n);
        const edSeed = tc.hkdfExpandLabelH(32n, srvSeed32, "qso leaf ed25519", "", 32n);
        const edPub = (() => {
          const __xar_m = c.ed25519PublicKey(edSeed);
          if (false) {
            return p;
          }
          if (false) {
            return "";
          }
          return null;
        })();
        const dn = [cons("CN", sni)];
        const spec = x509.makeCertbuildspec(
          1n,
          dn,
          dn,
          1700000000n,
          1900000000n,
          null,
          null,
          0n,
          xext.kuDigitalSignature(),
          [xext.oidEkuServerAuth()],
          [sni],
          null,
          null,
          null,
          null,
          null,
          null,
          null
        );
        const leafDer = (() => {
          const __xar_m = x509.x509BuildCert(spec, xext.pked25519(edPub), x509.prived25519(edSeed, edPub));
          if (false) {
            return d;
          }
          if (false) {
            return "";
          }
          return null;
        })();
        const leafCert = (() => {
          const __xar_m = x509.x509ParseDer(leafDer);
          if (false) {
            return ct;
          }
          if (false) {
            throw new Error(e);
          }
          return null;
        })();
        const leafPin = c.sha256(xext.x509certSpkiDer(leafCert));
        const srvTp = (acr_quic_sansio_core__tpBytes(0n, origDcid) + ((al_len(resetTok16) === 16n) ? acr_quic_sansio_core__tpBytes(2n, resetTok16) : "") + acr_quic_sansio_core__tpInt(4n, 1048576n) + acr_quic_sansio_core__tpInt(5n, 262144n) + acr_quic_sansio_core__tpInt(6n, 262144n) + acr_quic_sansio_core__tpInt(7n, 262144n) + acr_quic_sansio_core__tpInt(8n, 100n) + acr_quic_sansio_core__tpInt(9n, 100n) + acr_quic_sansio_core__tpBytes(15n, srvScid) + ((al_len(retryScid) > 0n) ? acr_quic_sansio_core__tpBytes(16n, retryScid) : ""));
        const ee = acr_quic_sansio_core__hsWrap(8n, acr_quic_sansio_core__vec16((acr_quic_sansio_core__tlsExt(16n, acr_quic_sansio_core__vec16((bytesByte(2n) + "h3"))) + acr_quic_sansio_core__tlsExt(57n, srvTp))));
        const certMsg = acr_quic_sansio_core__hsWrap(11n, (bytesByte(0n) + acr_quic_sansio_core__vec24((acr_quic_sansio_core__vec24(leafDer) + acr_quic_sansio_core__u16be(0n)))));
        const trCt = (trSh + ee + certMsg);
        const cvMsgBytes = ("                                                                " + "TLS 1.3, server CertificateVerify" + bytesByte(0n) + c.sha256(trCt));
        const cvSig = (() => {
          const __xar_m = c.ed25519Sign(edSeed, cvMsgBytes);
          if (false) {
            return sg;
          }
          if (false) {
            return "";
          }
          return null;
        })();
        const cv = acr_quic_sansio_core__hsWrap(15n, (acr_quic_sansio_core__u16be(2055n) + acr_quic_sansio_core__vec16(cvSig)));
        const trCv = (trCt + cv);
        const sfin = acr_quic_sansio_core__hsWrap(20n, tc.tls13FinishedVerify(sHs, c.sha256(trCv)));
        const trSf = (trCv + sfin);
        const thSf = c.sha256(trSf);
        const d1 = tc.deriveSecretH(32n, hsSec, "derived", "");
        const master = c.hkdfExtract(d1, acr_quic_sansio_core__zbytes(32n));
        const cAp = tc.hkdfExpandLabelH(32n, master, "c ap traffic", thSf, 32n);
        const sAp = tc.hkdfExpandLabelH(32n, master, "s ap traffic", thSf, 32n);
        const sApSl = secretSlotFromBytes(sAp);
        const cApSl = secretSlotFromBytes(cAp);
        const txHp = secretSlotHkdfExpand(1n, sApSl, acr_quic_sansio_core__hkdfLabelInfo(16n, "quic hp", ""), 16n);
        const rxHp = secretSlotHkdfExpand(1n, cApSl, acr_quic_sansio_core__hkdfLabelInfo(16n, "quic hp", ""), 16n);
        const srvAppSl = acr_quic_sansio_core__pack1rtt96(sApSl, cApSl, txHp, rxHp);
        const srvInitSl = acr_quic_sansio_core__deriveInitialPairSlot(origDcid);
        const cHsSl = secretSlotFromBytes(cHs);
        const sHsSl = secretSlotFromBytes(sHs);
        const srvHsSl = secretSlotConcat(cHsSl, sHsSl);
        const _w1 = acr_quic_sansio_core__wipeSl(sApSl);
        const _w2 = acr_quic_sansio_core__wipeSl(cApSl);
        const _w4 = acr_quic_sansio_core__wipeSl(txHp);
        const _w5 = acr_quic_sansio_core__wipeSl(rxHp);
        const _w6 = acr_quic_sansio_core__wipeSl(cHsSl);
        const _w7 = acr_quic_sansio_core__wipeSl(sHsSl);
        return r.ok(
          acr_quic_sansio_core__makeQsosrvflight(
            sh,
            (ee + certMsg + cv + sfin),
            srvInitSl,
            srvHsSl,
            srvAppSl,
            leafPin,
            edPub
          )
        );
      }
    }
  }
}

/** Server-side 1-RTT seal using server 96 B SecretSlot ([0..32) = s_ap). */
/** @param {bigint} srvAppSl @param {bigint} pn @param {string} hdr @param {string} pt @returns {(string | null)} */
function acr_quic_sansio_core__qsoSrvSeal1rtt(srvAppSl, pn, hdr, pt) {
  return acr_quic_sansio_core__sealFromSecSlice(srvAppSl, 0n, pn, hdr, pt);
}

/** Server-side 1-RTT open using server 96 B SecretSlot ([32..64) = c_ap). */
/** @param {bigint} srvAppSl @param {bigint} pn @param {string} hdr @param {string} ct @returns {(string | null)} */
function acr_quic_sansio_core__qsoSrvOpen1rtt(srvAppSl, pn, hdr, ct) {
  return acr_quic_sansio_core__openFromSecSlice(srvAppSl, 32n, pn, hdr, ct);
}

/** Advance server 96 B SecretSlot (tx and/or rx) by one RFC 9001 Key Update generation, wiping old slot. */
/** @param {bigint} srvAppSl @param {boolean} advTx @param {boolean} advRx @returns {bigint} */
function acr_quic_sansio_core__qsoSrvKuAdvanceBang(srvAppSl, advTx, advRx) {
  const oldTx = secretSlotSlice(srvAppSl, 0n, 32n);
  const oldRx = secretSlotSlice(srvAppSl, 32n, 32n);
  const txHp = secretSlotSlice(srvAppSl, 64n, 16n);
  const rxHp = secretSlotSlice(srvAppSl, 80n, 16n);
  const newTx = (
    al_truthy(advTx)
      ? secretSlotHkdfExpand(1n, oldTx, acr_quic_sansio_core__hkdfLabelInfo(32n, "quic ku", ""), 32n)
      : oldTx
  );
  const newRx = (
    al_truthy(advRx)
      ? secretSlotHkdfExpand(1n, oldRx, acr_quic_sansio_core__hkdfLabelInfo(32n, "quic ku", ""), 32n)
      : oldRx
  );
  const newSl = acr_quic_sansio_core__pack1rtt96(newTx, newRx, txHp, rxHp);
  const _w1 = (al_truthy(advTx) ? acr_quic_sansio_core__wipeSl(newTx) : null);
  const _w2 = (al_truthy(advRx) ? acr_quic_sansio_core__wipeSl(newRx) : null);
  const _w3 = acr_quic_sansio_core__wipeSl(oldTx);
  const _w4 = acr_quic_sansio_core__wipeSl(oldRx);
  const _w6 = acr_quic_sansio_core__wipeSl(txHp);
  const _w7 = acr_quic_sansio_core__wipeSl(rxHp);
  const _w8 = acr_quic_sansio_core__wipeSl(srvAppSl);
  return newSl;
}

