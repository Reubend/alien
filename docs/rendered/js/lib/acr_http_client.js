// [Alien pure view (js) | 36 fns, 2 structs | 20 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m, k, v) { const out = new Map(m); out.set(k, v); return out; }
function mapDel(m, k) { const out = new Map(m); out.delete(k); return out; }
function cons(a, b) { return [a, b]; }
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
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
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

// module acr_http_client

// export: httpclientresp, format-http-request-wire, read-http-response-loop, read-http-response-cap, http-request-impl, tls-read-http-response-loop, tls-read-http-response-cap, https-fetch-pinned-impl, https-fetch-dial-impl, tls-connect-safe, http-ipv4-literal-p, http-authority-split, httprespex, make-httprespex, httprespex-p, httprespex-status, httprespex-version, httprespex-header-list, httprespex-head-bytes, httprespex-body, httprespex-keep-alive, httpreadex, make-httpreadex, httpreadex-p, httpreadex-tag, httpreadex-why, httpreadex-resp, httpreadex-rest, httpreadex-src, read-http-response-ex, tls-read-http-response-ex, httppoolidle, pool-expire-entries, pool-idle-count, pool-expire-idle, pool-exchange, pool-pop-live, pool-headers-safe-p

// import acr_net as net

// import acr_tls as tls

// import acr_http_parse

/** Parsed HTTP/1.1 client response record returned by plain TCP and TLS 1.3 client readers. */
/** @typedef {Map<symbol, *>} AcrHttpClient__HttpClientResp */

/** Copies s[i..n) into sb omitting all ASCII whitespace and control bytes (<= 0x20 or 0x7F). */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {Strbuf} sb @unique sb: !strbuf @returns {string} */
function acr_http_client__stripWireAtomLoop(s, i, n, sb) {
  if ((i >= n)) {
    return strbufToStr(sb);
  } else {
    const c = al_at(s, i);
    if (((c <= 32n) || (c === 127n))) {
      return acr_http_client__stripWireAtomLoop(s, al_wrap((i + 1n)), n, sb);
    } else {
      return acr_http_client__stripWireAtomLoop(s, al_wrap((i + 1n)), n, strbufPushByteBang(sb, c));
    }
  }
}

/** Sanitizes a request-line or Host authority atom against CRLF/CTL/space smuggling (zero-copy when already clean). */
// local
/** @param {string} s @returns {string} */
function acr_http_client__sanitizeWireAtom(s) {
  if (al_truthy(wireAtomP(s))) {
    return s;
  } else {
    return acr_http_client__stripWireAtomLoop(s, 0n, al_len(s), strbufNew(al_len(s)));
  }
}

/**
 * Formats a validated HTTP/1.1 request wire message with sanitized request-line, headers, Host, Connection, and
 * Content-Length. Suppresses Content-Length when Transfer-Encoding is already supplied.
 */
/** @template K, U @param {string} host @param {bigint} port @param {string} method @param {string} reqPath @param {(ReadonlyMap<K, U> | null)} headers @param {string} body @param {boolean} keepAlive @returns {string} */
function acr_http_client__formatHttpRequestWire(host, port, method, reqPath, headers, body, keepAlive) {
  const hdrs = (mapp(headers) ? headers : new Map());
  const reqBody = (stringp(body) ? body : "");
  const safeMethod = acr_http_client__sanitizeWireAtom(method);
  const safePath = (() => {
    const sp = acr_http_client__sanitizeWireAtom(reqPath);
    if ((al_len(sp) > 0n)) {
      return sp;
    } else {
      return "/";
    }
  })();
  const safeHost = acr_http_client__sanitizeWireAtom(host);
  const reqLine = (safeMethod + " " + safePath + " HTTP/1.1\r\n");
  const ft = formatHeadersTracked(hdrs, mapKeys(hdrs), [reqLine], null, null, null, null, true, null);
  const h1 = al_at(ft, 0n);
  const hasCl = al_at(ft, 1n);
  const hasConn = al_at(ft, 2n);
  const hasTe = al_at(ft, 3n);
  const hasHost = al_at(ft, 4n);
  const hostHdr = (
    ((al_len(safeHost) > 0n) &&
      (bytesFindByte(safeHost, 0n, 58n) >= 0n) &&
      (!(al_at(safeHost, 0n) === 91n)))
      ? ("[" + safeHost + "]")
      : safeHost
  );
  const h2 = (al_truthy(hasHost) ? h1 : cons(("Host: " + hostHdr + ":" + al_str(port) + "\r\n"), h1));
  const h3 = (
    al_truthy(hasConn)
      ? h2
      : cons((al_truthy(keepAlive) ? "Connection: keep-alive\r\n" : "Connection: close\r\n"), h2)
  );
  const h4 = (
    (al_truthy(hasCl) ||
      al_truthy(hasTe) ||
      ((al_len(reqBody) === 0n) && (al_equal(safeMethod, "GET") || al_equal(safeMethod, "HEAD"))))
      ? h3
      : cons(("Content-Length: " + al_str(al_len(reqBody)) + "\r\n"), h3)
  );
  const parts = ((al_len(reqBody) > 0n) ? cons(reqBody, cons("\r\n", h4)) : cons("\r\n", h4));
  return bytesConcat(reverse(parts));
}

/**
 * Validates response Transfer-Encoding and Content-Length framing headers per RFC 9110 Section 8.6
 * and RFC 9112 Sections 6.1/6.3, including for bodyless responses (101, 204, 304, HEAD, CONNECT 2xx).
 */
// local
/** @param {bigint} status @param {boolean} upgrade @param {boolean} hasTe @param {string} te @param {boolean} hasCl @param {bigint} cl @returns {boolean} */
function acr_http_client__respFramingOkP(status, upgrade, hasTe, te, hasCl, cl) {
  if (((al_truthy(upgrade) || (status === 204n)) && (al_truthy(hasTe) || al_truthy(hasCl)))) {
    return null;
  } else if ((al_truthy(hasTe) && al_truthy(hasCl))) {
    return null;
  } else if ((al_truthy(hasTe) && (!(al_equal(httpAsciiLower(httpTrimOws(te)), "chunked"))))) {
    return null;
  } else if ((al_truthy(hasCl) && (cl < 0n))) {
    return null;
  } else {
    return true;
  }
}

/** read-http-response-cap with the default 16 MiB response body bound. */
/** @param {bigint} fd @param {string} buf @param {string} method @param {bigint} timeoutMs @param {bigint} rem1xx @caps !io @returns {[(AcrHttpClient__HttpClientResp | null), boolean]} */
function acr_http_client__readHttpResponseLoop(fd, buf, method, timeoutMs, rem1xx) {
  return acr_http_client__readHttpResponseCap(fd, buf, method, timeoutMs, rem1xx, 16777216n);
}

/**
 * Reads and parses an HTTP/1.1 response from connected socket fd, skipping bounded 1xx interim
 * responses (other than 101 Switching Protocols) per RFC 9110/9112 before parsing the final response;
 * a body (declared or read) over max-body fails the read.
 */
/** @param {bigint} fd @param {string} buf @param {string} method @param {bigint} timeoutMs @param {bigint} rem1xx @param {bigint} maxBody @caps !io @returns {[(AcrHttpClient__HttpClientResp | null), boolean]} */
function acr_http_client__readHttpResponseCap(fd, buf, method, timeoutMs, rem1xx, maxBody) {
  const hr = readHeaderBlock(fd, buf, 65536n, timeoutMs, 0n);
  if ((!(al_eq(al_at(hr, 0n), sym("ok"))))) {
    return cons(null, null);
  } else {
    const hdrBlock = al_at(hr, 1n);
    const rest0 = al_at(hr, 2n);
    const hblen = al_len(hdrBlock);
    const firstCrlf = stringFind(hdrBlock, "\r\n", 0n);
    const sline = ((firstCrlf >= 0n) ? al_sub(hdrBlock, 0n, firstCrlf) : hdrBlock);
    const hdrStart = ((firstCrlf >= 0n) ? al_wrap((firstCrlf + 2n)) : hblen);
    const sl = (
      al_truthy(httpHeadFramingOkP(hdrBlock))
        ? parseStatusLine(sline)
        : [sym("err"), "invalid header framing", 0n, ""]
    );
    if ((!(al_eq(al_at(sl, 0n), sym("ok"))))) {
      return cons(null, null);
    } else {
      const version = al_at(sl, 1n);
      const status = al_at(sl, 2n);
      const reason = al_at(sl, 3n);
      const headers0 = httpParseHeaders(hdrBlock, hdrStart, hblen);
      const headers = ((headers0 === null) ? new Map() : headers0);
      const hasTe = al_bool(headers.has("transfer-encoding"));
      const te0 = (al_truthy(hasTe) ? (headers.get("transfer-encoding") ?? null) : "");
      const te = (stringp(te0) ? te0 : "");
      const hasCl = al_bool(headers.has("content-length"));
      const cl0 = (al_truthy(hasCl) ? (headers.get("content-length") ?? null) : "");
      const cl = ((al_truthy(hasCl) && stringp(cl0)) ? httpParseNonnegInt(cl0) : -1n);
      const isInterim = (al_bool((status >= 100n)) && (al_bool((status < 200n)) && al_bool((!(status === 101n)))));
      const upgrade = (
        al_bool((status === 101n)) ||
        (al_equal(method, "CONNECT") && (al_bool((status >= 200n)) && al_bool((status < 300n))))
      );
      const noBody = (
        al_truthy(upgrade)
          ? upgrade
          : (al_equal(method, "HEAD") || (al_bool((status === 204n)) || al_bool((status === 304n))))
      );
      if ((headers0 === null)) {
        return cons(null, null);
      } else if (al_truthy(isInterim)) {
        if ((al_truthy(hasTe) || al_truthy(hasCl) || (rem1xx <= 0n))) {
          return cons(null, null);
        } else {
          return acr_http_client__readHttpResponseCap(fd, rest0, method, timeoutMs, al_wrap((rem1xx - 1n)), maxBody);
        }
      } else if ((!(al_truthy(acr_http_client__respFramingOkP(status, upgrade, hasTe, te, hasCl, cl))))) {
        return cons(null, null);
      } else if (al_truthy(noBody)) {
        return cons(
          new Map([
            [sym(":status"), status],
            [sym(":reason"), reason],
            [sym(":version"), version],
            [sym(":headers"), headers],
            [sym(":body"), ""]
          ]),
          null
        );
      } else {
        const br = (al_truthy(hasTe) ? httpReadChunked(fd, rest0, maxBody, timeoutMs) : (al_truthy(hasCl) ? (
          (cl <= maxBody)
            ? httpReadExactBody(fd, rest0, cl, timeoutMs)
            : [sym("err"), "invalid content length", ""]
        ) : ((al_len(rest0) > 0n) ? readUntilEofLoop(fd, maxBody, timeoutMs, al_len(rest0), [rest0]) : readUntilEofLoop(fd, maxBody, timeoutMs, 0n, null))));
        if ((!(al_eq(al_at(br, 0n), sym("ok"))))) {
          return cons(null, null);
        } else {
          return cons(
            new Map([
              [sym(":status"), status],
              [sym(":reason"), reason],
              [sym(":version"), version],
              [sym(":headers"), headers],
              [sym(":body"), al_at(br, 1n)]
            ]),
            (
              al_truthy((al_truthy(hasTe) ? hasTe : hasCl))
                ? (
                  (al_len(al_at(br, 2n)) === 0n)
                    ? (
                      (!(al_truthy(hasTe) && al_equal(version, "HTTP/1.0")))
                        ? httpShouldKeepAliveP(version, headers)
                        : null
                    )
                    : null
                )
                : null
            )
          );
        }
      }
    }
  }
}

/** Reads and parses an HTTP/1.1 response from connected socket fd, returning response record or nil. */
// local
/** @param {bigint} fd @param {string} method @param {bigint} timeoutMs @caps !io @returns {(AcrHttpClient__HttpClientResp | null)} */
function acr_http_client__readHttpResponse(fd, method, timeoutMs) {
  return head(acr_http_client__readHttpResponseLoop(fd, "", method, timeoutMs, 16n));
}

/** Validates the request target and performs the request for acr-http-request, returning the response or nil. */
/** @template K, U @param {string} host @param {bigint} port @param {string} method @param {string} path @param {(ReadonlyMap<K, U> | null)} headers @param {string} body @param {bigint} timeoutMs @caps !io @returns {(AcrHttpClient__HttpClientResp | null)} */
function acr_http_client__httpRequestImpl(host, port, method, path, headers, body, timeoutMs) {
  const reqPath = ((stringp(path) && (al_len(path) > 0n)) ? path : "/");
  if ((!(stringp(method) &&
    al_truthy(httpTokenRangeP(method, 0n, al_len(method))) &&
    al_truthy(wireAtomP(reqPath)) &&
    al_truthy(wireAtomP(host))))) {
    return null;
  } else {
    return acr_http_client__acrHttpSendRequest(host, port, method, reqPath, headers, body, timeoutMs);
  }
}

/** Connects, writes one validated HTTP/1.1 request, and reads the response for acr-http-request. */
// local
/** @template K, U @param {string} host @param {bigint} port @param {string} method @param {string} reqPath @param {(ReadonlyMap<K, U> | null)} headers @param {string} body @param {bigint} timeoutMs @caps !io @returns {(AcrHttpClient__HttpClientResp | null)} */
function acr_http_client__acrHttpSendRequest(host, port, method, reqPath, headers, body, timeoutMs) {
  const fd = net.acrTcpConnectOpt(host, port, timeoutMs);
  if ((fd === null)) {
    return null;
  } else {
    const wire = acr_http_client__formatHttpRequestWire(host, port, method, reqPath, headers, body, null);
    const nw = net.acrTcpWriteOpt(fd, wire, timeoutMs);
    if (((nw === null) || (!(nw === al_len(wire))))) {
      net.acrTcpClose(fd);
      return null;
    } else {
      const resp = acr_http_client__readHttpResponse(fd, method, timeoutMs);
      net.acrTcpClose(fd);
      return resp;
    }
  }
}

/** tls-read-http-response-cap with the default 16 MiB response body bound. */
/** @param {tls.Tlsconnection} conn @param {string} buf @param {string} method @param {bigint} timeoutMs @param {bigint} rem1xx @caps !io @returns {[string, (AcrHttpClient__HttpClientResp | null), string, tls.Tlsconnection]} */
function acr_http_client__tlsReadHttpResponseLoop(conn, buf, method, timeoutMs, rem1xx) {
  return acr_http_client__tlsReadHttpResponseCap(conn, buf, method, timeoutMs, rem1xx, 16777216n);
}

/**
 * Reads and parses an HTTP/1.1 response over TLS 1.3, skipping bounded 1xx interim responses
 * (other than 101 Switching Protocols) per RFC 9110/9112; a body over max-body fails the read.
 * Returns #('ok resp next-buf conn1) or #('err nil "" conn1).
 */
/** @param {tls.Tlsconnection} conn @param {string} buf @param {string} method @param {bigint} timeoutMs @param {bigint} rem1xx @param {bigint} maxBody @caps !io @returns {[string, (AcrHttpClient__HttpClientResp | null), string, tls.Tlsconnection]} */
function acr_http_client__tlsReadHttpResponseCap(conn, buf, method, timeoutMs, rem1xx, maxBody) {
  const __xar_m = tlsReadHeaderBlock(conn, buf, 65536n, timeoutMs, 0n);
  if (false) {
    return [sym("err"), null, "", c1];
  }
  if (false) {
    const hblen = al_len(hdrBlock);
    const firstCrlf = stringFind(hdrBlock, "\r\n", 0n);
    const sline = ((firstCrlf >= 0n) ? al_sub(hdrBlock, 0n, firstCrlf) : hdrBlock);
    const hdrStart = ((firstCrlf >= 0n) ? al_wrap((firstCrlf + 2n)) : hblen);
    const sl = (
      al_truthy(httpHeadFramingOkP(hdrBlock))
        ? parseStatusLine(sline)
        : [sym("err"), "invalid header framing", 0n, ""]
    );
    if ((!(al_eq(al_at(sl, 0n), sym("ok"))))) {
      return [sym("err"), null, "", c1];
    } else {
      const version = al_at(sl, 1n);
      const status = al_at(sl, 2n);
      const reason = al_at(sl, 3n);
      const headers0 = httpParseHeaders(hdrBlock, hdrStart, hblen);
      const headers = ((headers0 === null) ? new Map() : headers0);
      const hasTe = al_bool(headers.has("transfer-encoding"));
      const te0 = (al_truthy(hasTe) ? (headers.get("transfer-encoding") ?? null) : "");
      const te = (stringp(te0) ? te0 : "");
      const hasCl = al_bool(headers.has("content-length"));
      const cl0 = (al_truthy(hasCl) ? (headers.get("content-length") ?? null) : "");
      const cl = ((al_truthy(hasCl) && stringp(cl0)) ? httpParseNonnegInt(cl0) : -1n);
      const isInterim = (al_bool((status >= 100n)) && (al_bool((status < 200n)) && al_bool((!(status === 101n)))));
      const upgrade = (
        al_bool((status === 101n)) ||
        (al_equal(method, "CONNECT") && (al_bool((status >= 200n)) && al_bool((status < 300n))))
      );
      const noBody = (
        al_truthy(upgrade)
          ? upgrade
          : (al_equal(method, "HEAD") || (al_bool((status === 204n)) || al_bool((status === 304n))))
      );
      if ((headers0 === null)) {
        return [sym("err"), null, "", c1];
      } else if (al_truthy(isInterim)) {
        if ((al_truthy(hasTe) || al_truthy(hasCl) || (rem1xx <= 0n))) {
          return [sym("err"), null, "", c1];
        } else {
          return acr_http_client__tlsReadHttpResponseCap(c1, rest0, method, timeoutMs, al_wrap((rem1xx - 1n)), maxBody);
        }
      } else if ((!(al_truthy(acr_http_client__respFramingOkP(status, upgrade, hasTe, te, hasCl, cl))))) {
        return [sym("err"), null, "", c1];
      } else if (al_truthy(noBody)) {
        return [
          sym("ok"),
          new Map([
            [sym(":status"), status],
            [sym(":reason"), reason],
            [sym(":version"), version],
            [sym(":headers"), headers],
            [sym(":body"), ""]
          ]),
          rest0,
          c1
        ];
      } else if (al_truthy(hasTe)) {
        const __xar_m_2 = tlsReadChunkedLoop(c1, rest0, maxBody, timeoutMs, 0n, null);
        if (false) {
          return [sym("err"), null, "", c2];
        }
        if (false) {
          return [sym("err"), null, "", c2];
        }
        if (false) {
          return [
            sym("ok"),
            new Map([
              [sym(":status"), status],
              [sym(":reason"), reason],
              [sym(":version"), version],
              [sym(":headers"), headers],
              [sym(":body"), body]
            ]),
            rest1,
            c2
          ];
        }
        return null;
      } else if (al_truthy(hasCl)) {
        if ((cl > maxBody)) {
          return [sym("err"), null, "", c1];
        } else {
          const __xar_m_2 = tlsReadExactBody(c1, rest0, cl, timeoutMs);
          if (false) {
            return [sym("err"), null, "", c2];
          }
          if (false) {
            return [sym("err"), null, "", c2];
          }
          if (false) {
            return [
              sym("ok"),
              new Map([
                [sym(":status"), status],
                [sym(":reason"), reason],
                [sym(":version"), version],
                [sym(":headers"), headers],
                [sym(":body"), body]
              ]),
              rest1,
              c2
            ];
          }
          return null;
        }
      } else {
        const br = (
          (al_len(rest0) > 0n)
            ? tlsReadUntilEofLoop(c1, maxBody, timeoutMs, al_len(rest0), [rest0])
            : tlsReadUntilEofLoop(c1, maxBody, timeoutMs, 0n, null)
        );
        const __xar_m_2 = br;
        if (false) {
          return [sym("err"), null, "", c2];
        }
        if (false) {
          return [sym("err"), null, "", c2];
        }
        if (false) {
          return [
            sym("ok"),
            new Map([
              [sym(":status"), status],
              [sym(":reason"), reason],
              [sym(":version"), version],
              [sym(":headers"), headers],
              [sym(":body"), body]
            ]),
            rest1,
            c2
          ];
        }
        return null;
      }
    }
  }
  return null;
}

/** Decimal value of s[i, hi), or -1 when any byte is not an ASCII digit. */
// local
/** @param {string} s @param {bigint} i @param {bigint} hi @param {bigint} acc @returns {bigint} */
function acr_http_client__decVal(s, i, hi, acc) {
  if ((i >= hi)) {
    return acc;
  } else if (((al_at(s, i) < 48n) || (al_at(s, i) > 57n))) {
    return -1n;
  } else {
    return acr_http_client__decVal(s, al_wrap((i + 1n)), hi, al_wrap((al_wrap((acc * 10n)) + al_wrap((al_at(s, i) - 48n)))));
  }
}

/** True when s[lo, hi) is a canonical decimal (1-5 digits, no leading zero) within [min-v, max-v]. */
// local
/** @param {string} s @param {bigint} lo @param {bigint} hi @param {bigint} minV @param {bigint} maxV @returns {boolean} */
function acr_http_client__decOkP(s, lo, hi, minV, maxV) {
  const n = al_wrap((hi - lo));
  return (
    (n > 0n)
      ? (
        (n <= 5n)
          ? (
            ((n === 1n) || (!(al_at(s, lo) === 48n)))
              ? (() => {
                const v = acr_http_client__decVal(s, lo, hi, 0n);
                return (al_bool((v >= minV)) && al_bool((v <= maxV)));
              })()
              : null
          )
          : null
      )
      : null
  );
}

/** True when ip[i..] completes a canonical IPv4 dotted quad. */
// local
/** @param {string} ip @param {bigint} i @param {bigint} n @param {bigint} parts @returns {boolean} */
function acr_http_client__ipv4OctetsP(ip, i, n, parts) {
  const d = bytesFindByte(ip, i, 46n);
  const e = ((d < 0n) ? n : d);
  if ((!(al_truthy(acr_http_client__decOkP(ip, i, e, 0n, 255n))))) {
    return null;
  } else if ((d < 0n)) {
    return al_bool((parts === 3n));
  } else {
    return (
      (parts < 3n)
        ? acr_http_client__ipv4OctetsP(ip, al_wrap((d + 1n)), n, al_wrap((parts + 1n)))
        : null
    );
  }
}

/** True when ip is a canonical IPv4 dotted quad (no leading zeros), the only literal ACR TCP and TLS dial verbatim. */
/** @param {string} ip @returns {boolean} */
function acr_http_client__httpIpv4LiteralP(ip) {
  return ((al_len(ip) <= 15n) ? acr_http_client__ipv4OctetsP(ip, 0n, al_len(ip), 0n) : null);
}

/** True when every byte of s[i, hi) is an ASCII letter, digit, '.', '-', or '_' (reg-name host byte). */
// local
/** @param {string} s @param {bigint} i @param {bigint} hi @returns {boolean} */
function acr_http_client__hostCharsP(s, i, hi) {
  if ((i >= hi)) {
    return true;
  } else {
    const c = al_at(s, i);
    return (
      (((c >= 48n) && (c <= 57n)) ||
        ((c >= 97n) && (c <= 122n)) ||
        ((c >= 65n) && (c <= 90n)) ||
        (c === 46n) ||
        (c === 45n) ||
        (c === 95n))
        ? acr_http_client__hostCharsP(s, al_wrap((i + 1n)), hi)
        : null
    );
  }
}

/**
 * Split a "host[:port]" or "[v6][:port]" authority into (host . port) with brackets stripped and port 0 when
 * absent; host is "" when the authority is invalid (CTL, space, userinfo, path, bad IPv6/port, or over 262 bytes).
 */
/** @param {string} a @returns {[string, bigint]} */
function acr_http_client__httpAuthoritySplit(a) {
  const n = al_len(a);
  if (((n === 0n) || (n > 262n))) {
    return cons("", 0n);
  } else if ((al_at(a, 0n) === 91n)) {
    const rb = bytesFindByte(a, 0n, 93n);
    const lit = ((rb > 1n) ? al_sub(a, 0n, al_wrap((rb + 1n))) : "");
    if ((!((rb > 1n) &&
      (bytesFindByte(lit, 1n, 58n) >= 0n) &&
      al_truthy(tls.acrTlsHostnameMatch(lit, [lit], "", true))))) {
      return cons("", 0n);
    } else if ((al_wrap((rb + 1n)) === n)) {
      return cons(al_sub(a, 1n, rb), 0n);
    } else if (((al_at(a, al_wrap((rb + 1n))) === 58n) &&
      al_truthy(acr_http_client__decOkP(a, al_wrap((rb + 2n)), n, 1n, 65535n)))) {
      return cons(al_sub(a, 1n, rb), acr_http_client__decVal(a, al_wrap((rb + 2n)), n, 0n));
    } else {
      return cons("", 0n);
    }
  } else {
    const c = bytesFindByte(a, 0n, 58n);
    if ((c < 0n)) {
      return cons((al_truthy(acr_http_client__hostCharsP(a, 0n, n)) ? a : ""), 0n);
    } else if (((c > 0n) &&
      al_truthy(acr_http_client__hostCharsP(a, 0n, c)) &&
      al_truthy(acr_http_client__decOkP(a, al_wrap((c + 1n)), n, 1n, 65535n)))) {
      return cons(al_sub(a, 0n, c), acr_http_client__decVal(a, al_wrap((c + 1n)), n, 0n));
    } else {
      return cons("", 0n);
    }
  }
}

/** Write one request on an established TLS connection, read the response and close the connection. */
// local
/** @template K, U @param {tls.Tlsconnection} conn @param {string} host @param {bigint} port @param {string} method @param {string} reqPath @param {(ReadonlyMap<K, U> | null)} headers @param {string} body @param {bigint} timeoutMs @caps !io @returns {(AcrHttpClient__HttpClientResp | null)} */
function acr_http_client__tlsExchangeOnce(conn, host, port, method, reqPath, headers, body, timeoutMs) {
  const wire = acr_http_client__formatHttpRequestWire(host, port, method, reqPath, headers, body, null);
  const c2 = tls.acrTlsWrite(conn, wire);
  if ((c2 === null)) {
    return null;
  } else {
    const rr = acr_http_client__tlsReadHttpResponseLoop(c2, "", method, timeoutMs, 16n);
    tls.acrTlsClose(al_at(rr, 3n));
    if (al_eq(al_at(rr, 0n), sym("ok"))) {
      return al_at(rr, 1n);
    } else {
      return null;
    }
  }
}

/** True when method and request target are valid for one HTTP/1.1 request line. */
// local
/** @param {string} method @param {string} reqPath @returns {boolean} */
function acr_http_client__requestTargetOkP(method, reqPath) {
  return (
    stringp(method)
      ? (al_truthy(httpTokenRangeP(method, 0n, al_len(method))) ? wireAtomP(reqPath) : null)
      : null
  );
}

/** Internal implementation of acr-https-fetch-pinned returning (? HttpClientResp). */
/** @template K, U @param {string} host @param {bigint} port @param {string} method @param {string} path @param {(ReadonlyMap<K, U> | null)} headers @param {string} body @param {string} expectedPub @param {bigint} timeoutMs @caps (!io !fs-ro) @returns {(AcrHttpClient__HttpClientResp | null)} */
function acr_http_client__httpsFetchPinnedImpl(host, port, method, path, headers, body, expectedPub, timeoutMs) {
  const reqPath = ((stringp(path) && (al_len(path) > 0n)) ? path : "/");
  if ((!(al_truthy(acr_http_client__requestTargetOkP(method, reqPath)) &&
    al_truthy(wireAtomP(host)) &&
    (al_len(expectedPub) === 32n)))) {
    return null;
  } else {
    const conn = tls.acrTlsConnectPinned(host, port, expectedPub, timeoutMs);
    if ((conn === null)) {
      return null;
    } else {
      return acr_http_client__tlsExchangeOnce(conn, host, port, method, reqPath, headers, body, timeoutMs);
    }
  }
}

/**
 * Fail-closed acr-tls-connect-opts: a CA or client identity load that throws (non-PEM string read as a path,
 * NUL byte, missing or unreadable file) yields nil before any socket is opened instead of unwinding the caller.
 */
/** @param {string} host @param {bigint} port @param {string} sni @param {ReadonlyMap<string, string>} opts @caps (!io !fs-ro !try) @returns {(tls.Tlsconnection | null)} */
function acr_http_client__tlsConnectSafe(host, port, sni, opts) {
  const r = xaTry(
    (() => {
      return tls.acrTlsConnectOpts(host, port, sni, opts);
    })
  );
  if ((vecp(r) && al_eq(al_at(r, 0n), sym("ok")))) {
    return al_at(r, 1n);
  } else {
    return null;
  }
}

/**
 * One-shot DNS-rebind-safe HTTPS: dials the canonical IPv4 dial-ip verbatim while sending the non-empty DNS name
 * sni as TLS server name (and as the default Host). tls-opts are acr-tls-connect-opts options that must carry a
 * 32-byte 'pin or a 'ca-pem (checked against sni) and never 'insecure-skip-verify; returns nil (never throws) on
 * bad input before connecting, on an unloadable 'ca-pem or client identity, or on any TLS/HTTP failure.
 */
/** @template K, U @param {string} dialIp @param {bigint} port @param {string} sni @param {string} method @param {string} path @param {(ReadonlyMap<K, U> | null)} headers @param {string} body @param {ReadonlyMap<string, string>} tlsOpts @param {bigint} timeoutMs @caps (!io !fs-ro !try) @returns {(AcrHttpClient__HttpClientResp | null)} */
function acr_http_client__httpsFetchDialImpl(dialIp, port, sni, method, path, headers, body, tlsOpts, timeoutMs) {
  const reqPath = ((stringp(path) && (al_len(path) > 0n)) ? path : "/");
  const pin = al_map_get_or(tlsOpts, sym("pin"), "");
  if ((!(al_truthy(acr_http_client__requestTargetOkP(method, reqPath)) &&
    al_truthy(acr_http_client__httpIpv4LiteralP(dialIp)) &&
    (port > 0n) &&
    (port <= 65535n) &&
    (al_len(sni) > 0n) &&
    al_equal(acr_http_client__httpAuthoritySplit(sni), cons(sni, 0n)) &&
    al_equal(al_map_get_or(tlsOpts, sym("insecure-skip-verify"), "false"), "false") &&
    ((al_len(pin) === 32n) ||
      (al_equal(pin, "") && (al_len(al_map_get_or(tlsOpts, sym("ca-pem"), "")) > 0n)))))) {
    return null;
  } else {
    const conn = acr_http_client__tlsConnectSafe(dialIp, port, sni, mapPut(tlsOpts, sym("timeout-ms"), al_str(timeoutMs)));
    if ((conn === null)) {
      return null;
    } else {
      return acr_http_client__tlsExchangeOnce(conn, sni, port, method, reqPath, headers, body, timeoutMs);
    }
  }
}

/**
 * Typed final response: status, version, raw header lines (name . value) in wire order, the final head's raw byte
 * count, the body, and whether the connection may be pooled (RFC 9112 framing, no bytes past the body).
 */
class AcrHttpClient__HttpRespEx {
  constructor(status, version, headerList, headBytes, body, keepAlive) {
    this.status = status;
    this.version = version;
    this.headerList = headerList;
    this.headBytes = headBytes;
    this.body = body;
    this.keepAlive = keepAlive;
    Object.freeze(this);
  }
}

/**
 * Outcome of an -ex read: tag 'ok (resp set), 'timeout, 'head-too-large, 'body-too-large, 'protocol, 'closed (clean
 * EOF before any response byte), 'reset0 (a read failure before any byte) or 'reset; a detail, the rest and the source.
 */
class AcrHttpClient__HttpReadEx {
  constructor(tag, why, resp, rest, src) {
    this.tag = tag;
    this.why = why;
    this.resp = resp;
    this.rest = rest;
    this.src = src;
    Object.freeze(this);
  }
}

/**
 * HttpReadEx of a failed -dl read: 'too-large becomes big, a clean EOF or read failure before any byte of the first
 * head becomes 'closed / 'reset0. EOF or transport failure after any response bytes is 'reset.
 */
// local
/** @param {Dlres} r @param {boolean} first @param {string} big @returns {AcrHttpClient__HttpReadEx} */
function acr_http_client__exFail(r, first, big) {
  const tg = dlresTag(r);
  return acr_http_client__makeHttpreadex(
    (al_eq(tg, sym("timeout")) ? sym("timeout") : (al_eq(tg, sym("too-large")) ? big : ((al_truthy(first) && al_eq(tg, sym("eof"))) ? sym("closed") : ((al_truthy(first) && al_eq(tg, sym("err"))) ? sym("reset0") : ((al_eq(tg, sym("err")) ||
      al_eq(tg, sym("err-partial")) ||
      al_eq(tg, sym("eof")) ||
      al_eq(tg, sym("eof-partial"))) ? sym("reset") : sym("protocol")))))),
    dlresData(r),
    null,
    "",
    dlresSrc(r)
  );
}

/** Raw (name . OWS-trimmed value) header lines of the validated head blk[i, n) in wire order. */
// local
/** @param {string} blk @param {bigint} i @param {bigint} n @param {readonly [string, string][]} acc @returns {readonly [string, string][]} */
function acr_http_client__rawHeaderList(blk, i, n, acc) {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const e0 = stringFind(blk, "\r\n", i);
    const e = (((e0 < 0n) || (e0 > n)) ? n : e0);
    const c = bytesFindByte(blk, i, 58n);
    return acr_http_client__rawHeaderList(blk, al_wrap((e + 2n)), n, (
      ((c < 0n) || (c > e))
        ? acc
        : cons(cons(al_sub(blk, i, c), httpTrimOws(al_sub(blk, al_wrap((c + 1n)), e))), acc)
    ));
  }
}

/**
 * One HTTP/1.1 response from s (buf already buffered) before the absolute monotonic deadline dl: the raw bytes of every
 * interim 1xx head (at most 8; 101 is 'protocol "switching-protocols") and of the final head count against one
 * cumulative max-head cap, enforced before any body byte is parsed or read; the body is capped at max-body.
 */
/** @param {Dlsrc} s @param {string} buf @param {string} method @param {bigint} dl @param {bigint} maxHead @param {bigint} maxBody @caps !io @returns {AcrHttpClient__HttpReadEx} */
function acr_http_client__readHttpResponseEx(s, buf, method, dl, maxHead, maxBody) {
  return acr_http_client__respExLoop(s, buf, method, dl, maxHead, maxBody, 0n, 0n);
}

/** read-http-response-ex over a TLS 1.3 connection (the result's source carries the latest connection). */
/** @param {tls.Tlsconnection} conn @param {string} buf @param {string} method @param {bigint} dl @param {bigint} maxHead @param {bigint} maxBody @caps !io @returns {AcrHttpClient__HttpReadEx} */
function acr_http_client__tlsReadHttpResponseEx(conn, buf, method, dl, maxHead, maxBody) {
  return acr_http_client__readHttpResponseEx(dltls(conn), buf, method, dl, maxHead, maxBody);
}

/** Head loop of read-http-response-ex: used raw head bytes so far and n interim heads consumed. */
// local
/** @param {Dlsrc} s @param {string} buf @param {string} method @param {bigint} dl @param {bigint} maxHead @param {bigint} maxBody @param {bigint} used @param {bigint} n @caps !io @returns {AcrHttpClient__HttpReadEx} */
function acr_http_client__respExLoop(s, buf, method, dl, maxHead, maxBody, used, n) {
  const hr = (
    (al_wrap((maxHead - used)) < 4n)
      ? makeDlres(sym("too-large"), "head too large", "", s)
      : readHeaderRangeDl(s, buf, "\r\n\r\n", al_wrap((al_wrap((maxHead - used)) - 4n)), dl)
  );
  if ((!(al_eq(dlresTag(hr), sym("ok"))))) {
    return acr_http_client__exFail(hr, al_bool((used === 0n)), sym("head-too-large"));
  } else {
    const blk = dlresData(hr);
    const s1 = dlresSrc(hr);
    const fc0 = stringFind(blk, "\r\n", 0n);
    const fc = ((fc0 < 0n) ? al_len(blk) : fc0);
    const hs = ((fc0 < 0n) ? al_len(blk) : al_wrap((fc0 + 2n)));
    const sl = (
      al_truthy(httpHeadFramingOkP(blk))
        ? parseStatusLine(al_sub(blk, 0n, fc))
        : [sym("err"), "invalid header framing", 0n, ""]
    );
    const hm = httpParseHeaders(blk, hs, al_len(blk));
    const st = al_at(sl, 2n);
    if (((!(al_eq(al_at(sl, 0n), sym("ok")))) || (hm === null))) {
      return acr_http_client__makeHttpreadex(sym("protocol"), "malformed response head", null, "", s1);
    } else if ((st === 101n)) {
      return acr_http_client__makeHttpreadex(sym("protocol"), "switching-protocols", null, "", s1);
    } else if (((st >= 100n) && (st < 200n))) {
      if ((hm.has("transfer-encoding") || hm.has("content-length"))) {
        return acr_http_client__makeHttpreadex(sym("protocol"), "framing header in interim response", null, "", s1);
      } else if ((n >= 8n)) {
        return acr_http_client__makeHttpreadex(sym("head-too-large"), "too many interim heads", null, "", s1);
      } else {
        return acr_http_client__respExLoop(s1, dlresRest(hr), method, dl, maxHead, maxBody, al_wrap((used + al_wrap((al_len(blk) + 4n)))), al_wrap((n + 1n)));
      }
    } else {
      return acr_http_client__respExBody(s1, dlresRest(hr), method, dl, maxBody, al_at(sl, 1n), st, hm, acr_http_client__rawHeaderList(blk, hs, al_len(blk), null), al_wrap((al_len(blk) + 4n)));
    }
  }
}

/**
 * Body of a final response (RFC 9112 framing: HEAD, 204 and 304 have none; Transfer-Encoding with Content-Length,
 * a non-chunked coding or a bad length is 'protocol; a declared length over max-body fails before any body read).
 */
// local
/** @param {Dlsrc} s @param {string} rest @param {string} method @param {bigint} dl @param {bigint} maxBody @param {string} ver @param {bigint} status @param {Httpheaders} hm @param {readonly [string, string][]} hl @param {bigint} hb @caps !io @returns {AcrHttpClient__HttpReadEx} */
function acr_http_client__respExBody(s, rest, method, dl, maxBody, ver, status, hm, hl, hb) {
  const hasTe = al_bool(hm.has("transfer-encoding"));
  const hasCl = al_bool(hm.has("content-length"));
  const te0 = (al_truthy(hasTe) ? (hm.get("transfer-encoding") ?? null) : "");
  const te = (stringp(te0) ? te0 : "");
  const cl0 = (al_truthy(hasCl) ? (hm.get("content-length") ?? null) : "");
  const cl = (stringp(cl0) ? httpParseNonnegInt(cl0) : -1n);
  const connect2xx = (al_equal(method, "CONNECT") && (al_bool((status >= 200n)) && al_bool((status < 300n))));
  const noBody = (
    al_equal(method, "HEAD")
      ? true
      : ((status === 204n) ? true : ((status === 304n) ? true : connect2xx))
  );
  const br = (((status === 204n) && (al_truthy(hasTe) || al_truthy(hasCl))) ? makeDlres(sym("bad"), "framing header in 204 response", "", s) : ((al_truthy(connect2xx) && (al_truthy(hasTe) || al_truthy(hasCl))) ? makeDlres(sym("bad"), "framing header in CONNECT 2xx response", "", s) : ((al_truthy(hasTe) && al_truthy(hasCl)) ? makeDlres(sym("bad"), "transfer-encoding with content-length", "", s) : ((al_truthy(hasTe) && (!(al_equal(httpAsciiLower(httpTrimOws(te)), "chunked")))) ? makeDlres(sym("bad"), "unsupported transfer encoding", "", s) : ((al_truthy(hasCl) && (cl < 0n)) ? makeDlres(sym("bad"), "invalid content length", "", s) : (al_truthy(noBody) ? makeDlres(sym("ok"), "", rest, s) : (al_truthy(hasTe) ? readChunkedLoopDl(s, rest, maxBody, dl, 0n, null) : ((al_truthy(hasCl) && (cl > maxBody)) ? makeDlres(sym("too-large"), "body too large", "", s) : (al_truthy(hasCl) ? readExactLoopDl(s, rest, cl, dl) : readUntilEofDl(s, (al_equal(rest, "") ? null : [rest]), al_len(rest), maxBody, dl))))))))));
  if ((!(al_eq(dlresTag(br), sym("ok"))))) {
    return acr_http_client__exFail(br, null, sym("body-too-large"));
  } else {
    return acr_http_client__makeHttpreadex(
      sym("ok"),
      "",
      acr_http_client__makeHttprespex(
        status,
        ver,
        hl,
        hb,
        dlresData(br),
        (
          (!al_truthy(noBody))
            ? (
              (!(al_equal(method, "CONNECT")))
                ? (
                  al_truthy((al_truthy(hasTe) ? hasTe : hasCl))
                    ? (
                      (al_len(dlresRest(br)) === 0n)
                        ? (
                          (!(al_truthy(hasTe) && al_equal(ver, "HTTP/1.0")))
                            ? (
                              al_truthy((() => {
                                const __xar_m = dlresSrc(br);
                                if (false) {
                                  return al_bool((al_len(tls.acrTlsReadAhead(c)) === 0n));
                                }
                                return true;
                              })())
                                ? httpShouldKeepAliveP(ver, hm)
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
      ),
      dlresRest(br),
      dlresSrc(br)
    );
  }
}

/** Each origin has a bounded list of truly idle sockets with monotonic expiries. */
/** @typedef {ReadonlyMap<string, readonly [bigint, bigint][]>} AcrHttpClient__HttpPoolIdle */

/** Tail-recursive helper closing expired idle entries in O(1) stack while preserving live entry order. */
// local
/** @param {readonly [bigint, bigint][]} entries @param {bigint} now @param {boolean} stop @param {readonly [bigint, bigint][]} acc @caps !io @returns {readonly [bigint, bigint][]} */
function acr_http_client__poolExpireEntriesLoop(entries, now, stop, acc) {
  if ((entries === null)) {
    return reverse(acc);
  } else if ((al_truthy(stop) || (tail(head(entries)) <= now))) {
    net.acrTcpClose(head(head(entries)));
    return acr_http_client__poolExpireEntriesLoop(tail(entries), now, stop, acc);
  } else {
    return acr_http_client__poolExpireEntriesLoop(tail(entries), now, stop, cons(head(entries), acc));
  }
}

/** Closes expired entries without probing TCP or waiting for network activity. */
/** @param {readonly [bigint, bigint][]} entries @param {bigint} now @param {boolean} stop @caps !io @returns {readonly [bigint, bigint][]} */
function acr_http_client__poolExpireEntries(entries, now, stop) {
  return acr_http_client__poolExpireEntriesLoop(entries, now, stop, null);
}

/** Tail-recursive helper summing idle socket counts across origin keys in O(1) stack. */
// local
/** @param {AcrHttpClient__HttpPoolIdle} idle @param {readonly string[]} keys @param {bigint} acc @returns {bigint} */
function acr_http_client__poolIdleCountLoop(idle, keys, acc) {
  if ((keys === null)) {
    return acc;
  } else {
    return acr_http_client__poolIdleCountLoop(idle, tail(keys), al_wrap((acc + al_len((idle.get(head(keys)) ?? null)))));
  }
}

/** Counts sockets rather than origins for the public idle statistic. */
/** @param {AcrHttpClient__HttpPoolIdle} idle @param {readonly string[]} keys @returns {bigint} */
function acr_http_client__poolIdleCount(idle, keys) {
  return acr_http_client__poolIdleCountLoop(idle, keys, 0n);
}

/** Releases expired sockets during a sweep, or all sockets on graceful stop. */
/** @param {AcrHttpClient__HttpPoolIdle} idle @param {readonly string[]} keys @param {bigint} nowNs @param {boolean} stop @caps !io @returns {AcrHttpClient__HttpPoolIdle} */
function acr_http_client__poolExpireIdle(idle, keys, nowNs, stop) {
  if ((keys === null)) {
    return idle;
  } else {
    const key = head(keys);
    const entries = acr_http_client__poolExpireEntries((idle.get(key) ?? null), nowNs, stop);
    return acr_http_client__poolExpireIdle(((entries === null) ? mapDel(idle, key) : mapPut(idle, key, entries)), tail(keys), nowNs, stop);
  }
}

/** Reports write completion separately so stale-cache failures are not counted as hits. */
/** @param {bigint} fd @param {string} wire @param {string} method @param {bigint} timeoutMs @caps !io @returns {[(AcrHttpClient__HttpClientResp | null), boolean, boolean]} */
function acr_http_client__poolExchange(fd, wire, method, timeoutMs) {
  const __xar_t18_tmp320 = net.acrTcpWriteOpt(fd, wire, timeoutMs);
  if ((__xar_t18_tmp320 === null)) {
    return [null, null, null];
  } else {
    const nw = __xar_t18_tmp320;
    if ((nw === al_len(wire))) {
      const result = acr_http_client__readHttpResponseLoop(fd, "", method, timeoutMs, 16n);
      return [head(result), tail(result), true];
    } else {
      return [null, null, null];
    }
  }
}

/** Pops the first non-expired idle socket for an origin, closing any expired entries found. */
/** @param {readonly [bigint, bigint][]} entries @param {bigint} now @caps !io @returns {[(bigint | null), readonly [bigint, bigint][]]} */
function acr_http_client__poolPopLive(entries, now) {
  if ((entries === null)) {
    return cons(null, null);
  } else if ((tail(head(entries)) <= now)) {
    net.acrTcpClose(head(head(entries)));
    return acr_http_client__poolPopLive(tail(entries), now);
  } else {
    return cons(head(head(entries)), tail(entries));
  }
}

/** Rejects caller-controlled framing and connection headers, including case aliases and lists. */
/** @template K, U @param {ReadonlyMap<K, U>} headers @param {readonly K[]} keys @returns {boolean} */
function acr_http_client__poolHeadersSafeP(headers, keys) {
  if ((keys === null)) {
    return true;
  } else {
    const name = httpAsciiLower(httpTrimOws(al_str(head(keys))));
    return (
      (!(al_equal(name, "transfer-encoding") ||
        al_equal(name, "content-length") ||
        al_equal(name, "connection")))
        ? acr_http_client__poolHeadersSafeP(headers, tail(keys))
        : null
    );
  }
}

