// [Alien pure view (go) | 36 fns, 2 structs | 20 effectful]
package acr_http_client

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
func alAnd(a any, b func() any) any { if alTruthy(a) { return b() }; return nil }
func alOr(a any, b func() any) any { if alTruthy(a) { return a }; return b() }
func alEq(a, b any) (eq bool) {
	switch a.(type) {
	case []any, map[any]any:
		return false
	}
	defer func() {
		if recover() != nil {
			eq = false
		}
	}()
	return a == b
}
func alEqual(a, b any) bool { // structural equality
	switch x := a.(type) {
	case []any:
		y, ok := b.([]any)
		if !ok || len(x) != len(y) {
			return false
		}
		for i := range x {
			if !alEqual(x[i], y[i]) {
				return false
			}
		}
		return true
	case map[any]any:
		y, ok := b.(map[any]any)
		if !ok || len(x) != len(y) {
			return false
		}
		for k, v := range x {
			yv, exists := y[k]
			if !exists || !alEqual(v, yv) {
				return false
			}
		}
		return true
	case AlPair:
		y, ok := b.(AlPair)
		return ok && alEqual(x.Head, y.Head) && alEqual(x.Tail, y.Tail)
	default:
		return alEq(a, b)
	}
}
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
func alAt(v any, i int64) any {
	switch x := v.(type) {
	case string:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	case []any:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []float64:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []int64:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []float32:
		if i < 0 { i += int64(len(x)) }
		return float64(x[i])
	case []int32:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	case []uint8:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	default:
		return nil
	}
}
func alLen(v any) int64 {
	switch x := v.(type) {
	case string:
		return int64(len(x))
	case []any:
		return int64(len(x))
	case []float64:
		return int64(len(x))
	case []int64:
		return int64(len(x))
	case []float32:
		return int64(len(x))
	case []int32:
		return int64(len(x))
	case []uint8:
		return int64(len(x))
	case map[any]any:
		return int64(len(x))
	case AlPair:
		var n int64
		cur := v
		for p, ok := cur.(AlPair); ok; p, ok = cur.(AlPair) {
			n++
			cur = p.Tail
		}
		if s, ok := cur.([]any); ok {
			n += int64(len(s))
		}
		return n
	default:
		return 0
	}
}
func alSub(s any, i, j int64) any {
	switch x := s.(type) {
	case string:
		return x[i:j]
	case []any:
		return x[i:j]
	default:
		return nil
	}
}
func alStr(x any) string {
	switch v := x.(type) {
	case string:
		return v
	case int64:
		if v == 0 { return "0" }
		neg := v < 0
		var u uint64
		if neg { u = uint64(-v) } else { u = uint64(v) }
		var buf [20]byte
		i := len(buf)
		for u > 0 { i--; buf[i] = byte('0' + u%10); u /= 10 }
		if neg { i--; buf[i] = '-' }
		return string(buf[i:])
	case int:
		return alStr(int64(v))
	case bool:
		if v { return "t" }
		return "nil"
	case nil:
		return "nil"
	default:
		return ""
	}
}
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }
func alGet(m any, k any) any { if mp, ok := m.(map[any]any); ok { return mp[k] }; panic("get: expected map[any]any") }
func alMapGetOr(m any, k any, d any) any {
	mp, ok := m.(map[any]any)
	if !ok {
		panic("map-get-or: expected map")
	}
	if v, found := mp[k]; found {
		return v
	}
	return d
}
func alPut(m any, k, v any) any {
	if mp, ok := m.(map[any]any); ok {
		out := make(map[any]any, len(mp)+1)
		for mk, mv := range mp { out[mk] = mv }
		out[k] = v
		return out
	}
	return m
}
func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic("map-has: expected map") }
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alNarrow[T any](x any) T {
	var zero T
	if x == nil { return zero }
	if v, ok := x.(T); ok { return v }
	switch any(zero).(type) {
	case int64:
		if n, ok := x.(int); ok { return any(int64(n)).(T) }
		if p, ok := x.(*int64); ok && p != nil { return any(*p).(T) }
	case *int64:
		switch n := x.(type) {
		case int64: return any(&n).(T)
		case int: v := int64(n); return any(&v).(T)
		}
	case *string:
		if s, ok := x.(string); ok { return any(&s).(T) }
	case *bool:
		if b, ok := x.(bool); ok { return any(&b).(T) }
	case *float64:
		if f, ok := x.(float64); ok { return any(&f).(T) }
	}
	return x.(T)
}

// module acr_http_client

// export: httpclientresp, format-http-request-wire, read-http-response-loop, read-http-response-cap, http-request-impl, tls-read-http-response-loop, tls-read-http-response-cap, https-fetch-pinned-impl, https-fetch-dial-impl, tls-connect-safe, http-ipv4-literal-p, http-authority-split, httprespex, make-httprespex, httprespex-p, httprespex-status, httprespex-version, httprespex-header-list, httprespex-head-bytes, httprespex-body, httprespex-keep-alive, httpreadex, make-httpreadex, httpreadex-p, httpreadex-tag, httpreadex-why, httpreadex-resp, httpreadex-rest, httpreadex-src, read-http-response-ex, tls-read-http-response-ex, httppoolidle, pool-expire-entries, pool-idle-count, pool-expire-idle, pool-exchange, pool-pop-live, pool-headers-safe-p

// import acr_net as net

// import acr_tls as tls

// import acr_http_parse

// Parsed HTTP/1.1 client response record returned by plain TCP and TLS 1.3 client readers.
type HttpClientResp = map[any]any /* record {:body string; :headers map[string]any; :reason string; :status int64; :version string} */

// Copies s[i..n) into sb omitting all ASCII whitespace and control bytes (<= 0x20 or 0x7F).
// local
// !unique: sb: !strbuf
func stripWireAtomLoop(s string, i int64, n int64, sb Strbuf) string {
	if (i >= n) {
		return strbufToStr(sb)
	} else {
		c := alAt(s, i)
		if ((c <= 32) || (c == 127)) {
			return stripWireAtomLoop(s, alWrap((i + 1)), n, sb)
		} else {
			return stripWireAtomLoop(s, alWrap((i + 1)), n, strbufPushByteBang(sb, c))
		}
	}
}

// Sanitizes a request-line or Host authority atom against CRLF/CTL/space smuggling (zero-copy when already clean).
// local
func sanitizeWireAtom(s string) string {
	if alTruthy(wireAtomP(s)) {
		return s
	} else {
		return stripWireAtomLoop(s, 0, alLen(s), strbufNew(alLen(s)))
	}
}

// Formats a validated HTTP/1.1 request wire message with sanitized request-line, headers, Host, Connection, and
// Content-Length. Suppresses Content-Length when Transfer-Encoding is already supplied.
func formatHttpRequestWire[K any, U any](host string, port int64, method string, reqPath string, headers *map[K]U, body string, keepAlive bool) string {
	hdrs := func() any { if mapp(headers) { return headers }; return map[any]any{} }()
	reqBody := func() any { if stringp(body) { return body }; return "" }()
	safeMethod := sanitizeWireAtom(method)
	safePath := func() any {
		sp := sanitizeWireAtom(reqPath)
		if (alLen(sp) > 0) {
			return sp
		} else {
			return "/"
		}
	}()
	safeHost := sanitizeWireAtom(host)
	reqLine := alCat(safeMethod, " ", safePath, " HTTP/1.1\r\n")
	ft := formatHeadersTracked(hdrs, mapKeys(hdrs), []any{reqLine}, nil, nil, nil, nil, true, nil)
	h1 := alAt(ft, 0)
	hasCl := alAt(ft, 1)
	hasConn := alAt(ft, 2)
	hasTe := alAt(ft, 3)
	hasHost := alAt(ft, 4)
	hostHdr := func() any { if ((alLen(safeHost) > 0) && (bytesFindByte(safeHost, 0, 58) >= 0) && (!(alAt(safeHost, 0) == 91))) { return alCat("[", safeHost, "]") }; return safeHost }()
	h2 := func() any { if alTruthy(hasHost) { return h1 }; return alCons(alCat("Host: ", hostHdr, ":", alStr(port), "\r\n"), h1) }()
	h3 := func() any { if alTruthy(hasConn) { return h2 }; return alCons(func() any { if alTruthy(keepAlive) { return "Connection: keep-alive\r\n" }; return "Connection: close\r\n" }(), h2) }()
	h4 := func() any {
		if (alTruthy(hasCl) ||
			alTruthy(hasTe) ||
			((alLen(reqBody) == 0) && (alEqual(safeMethod, "GET") || alEqual(safeMethod, "HEAD")))) {
			return h3
		} else {
			return alCons(alCat("Content-Length: ", alStr(alLen(reqBody)), "\r\n"), h3)
		}
	}()
	parts := func() any { if (alLen(reqBody) > 0) { return alCons(reqBody, alCons("\r\n", h4)) }; return alCons("\r\n", h4) }()
	return bytesConcat(reverse(parts))
}

// Validates response Transfer-Encoding and Content-Length framing headers per RFC 9110 Section 8.6
// and RFC 9112 Sections 6.1/6.3, including for bodyless responses (101, 204, 304, HEAD, CONNECT 2xx).
// local
func respFramingOkP(status int64, upgrade bool, hasTe bool, te string, hasCl bool, cl int64) bool {
	if ((alTruthy(upgrade) || (status == 204)) && (alTruthy(hasTe) || alTruthy(hasCl))) {
		return nil
	} else if (alTruthy(hasTe) && alTruthy(hasCl)) {
		return nil
	} else if (alTruthy(hasTe) && (!(alEqual(httpAsciiLower(httpTrimOws(te)), "chunked")))) {
		return nil
	} else if (alTruthy(hasCl) && (cl < 0)) {
		return nil
	} else {
		return true
	}
}

// read-http-response-cap with the default 16 MiB response body bound.
// !caps: !io
func readHttpResponseLoop(fd int64, buf string, method string, timeoutMs int64, rem1xx int64) struct{ Head *HttpClientResp; Tail bool } {
	return readHttpResponseCap(fd, buf, method, timeoutMs, rem1xx, 16777216)
}

// Reads and parses an HTTP/1.1 response from connected socket fd, skipping bounded 1xx interim
// responses (other than 101 Switching Protocols) per RFC 9110/9112 before parsing the final response;
// a body (declared or read) over max-body fails the read.
// !caps: !io
func readHttpResponseCap(fd int64, buf string, method string, timeoutMs int64, rem1xx int64, maxBody int64) struct{ Head *HttpClientResp; Tail bool } {
	hr := readHeaderBlock(fd, buf, 65536, timeoutMs, 0)
	if (!(alEq(alAt(hr, 0), alSym("ok")))) {
		return struct{ Head *HttpClientResp; Tail bool }{Head: nil, Tail: nil}
	} else {
		hdrBlock := alAt(hr, 1)
		rest0 := alAt(hr, 2)
		hblen := alLen(hdrBlock)
		firstCrlf := stringFind(hdrBlock, "\r\n", 0)
		sline := func() any { if (firstCrlf >= 0) { return alSub(hdrBlock, 0, firstCrlf) }; return hdrBlock }()
		hdrStart := func() any { if (firstCrlf >= 0) { return alWrap((firstCrlf + 2)) }; return hblen }()
		sl := func() any { if alTruthy(httpHeadFramingOkP(hdrBlock)) { return parseStatusLine(sline) }; return []any{alSym("err"), "invalid header framing", 0, ""} }()
		if (!(alEq(alAt(sl, 0), alSym("ok")))) {
			return struct{ Head *HttpClientResp; Tail bool }{Head: nil, Tail: nil}
		} else {
			version := alAt(sl, 1)
			status := alAt(sl, 2)
			reason := alAt(sl, 3)
			headers0 := httpParseHeaders(hdrBlock, hdrStart, hblen)
			headers := func() any { if (headers0 == nil) { return map[any]any{} }; return headers0 }()
			hasTe := alHas(headers, "transfer-encoding")
			te0 := func() any { if alTruthy(hasTe) { return alGet(headers, "transfer-encoding") }; return "" }()
			te := func() any { if stringp(te0) { return te0 }; return "" }()
			hasCl := alHas(headers, "content-length")
			cl0 := func() any { if alTruthy(hasCl) { return alGet(headers, "content-length") }; return "" }()
			cl := func() any { if (alTruthy(hasCl) && stringp(cl0)) { return httpParseNonnegInt(cl0) }; return -1 }()
			isInterim := ((status >= 100) && (status < 200) && (!(status == 101)))
			upgrade := ((status == 101) || (alEqual(method, "CONNECT") && (status >= 200) && (status < 300)))
			noBody := alOr(
				upgrade,
				func() any {
					return (alEqual(method, "HEAD") || (status == 204) || (status == 304))
				},
			)
			if (headers0 == nil) {
				return struct{ Head *HttpClientResp; Tail bool }{Head: nil, Tail: nil}
			} else if alTruthy(isInterim) {
				if (alTruthy(hasTe) || alTruthy(hasCl) || (rem1xx <= 0)) {
					return struct{ Head *HttpClientResp; Tail bool }{Head: nil, Tail: nil}
				} else {
					return readHttpResponseCap(fd, rest0, method, timeoutMs, alWrap((rem1xx - 1)), maxBody)
				}
			} else if (!(alTruthy(respFramingOkP(status, upgrade, hasTe, te, hasCl, cl)))) {
				return struct{ Head *HttpClientResp; Tail bool }{Head: nil, Tail: nil}
			} else if alTruthy(noBody) {
				return struct{ Head *HttpClientResp; Tail bool }{Head: map[any]any{
					alSym(":status"): status,
					alSym(":reason"): reason,
					alSym(":version"): version,
					alSym(":headers"): headers,
					alSym(":body"): "",
				}, Tail: nil}
			} else {
				br := func() any {
					if alTruthy(hasTe) {
						return httpReadChunked(fd, rest0, maxBody, timeoutMs)
					} else if alTruthy(hasCl) {
						if (cl <= maxBody) {
							return httpReadExactBody(fd, rest0, cl, timeoutMs)
						} else {
							return []any{alSym("err"), "invalid content length", ""}
						}
					} else if (alLen(rest0) > 0) {
						return readUntilEofLoop(fd, maxBody, timeoutMs, alLen(rest0), []any{rest0})
					} else {
						return readUntilEofLoop(fd, maxBody, timeoutMs, 0, nil)
					}
				}()
				if (!(alEq(alAt(br, 0), alSym("ok")))) {
					return struct{ Head *HttpClientResp; Tail bool }{Head: nil, Tail: nil}
				} else {
					return struct{ Head *HttpClientResp; Tail bool }{Head: map[any]any{
						alSym(":status"): status,
						alSym(":reason"): reason,
						alSym(":version"): version,
						alSym(":headers"): headers,
						alSym(":body"): alAt(br, 1),
					}, Tail: alAnd(
						alOr(hasTe, func() any { return hasCl }),
						func() any {
							return alAnd(
								(alLen(alAt(br, 2)) == 0),
								func() any {
									return alAnd(
										(!(alTruthy(hasTe) && alEqual(version, "HTTP/1.0"))),
										func() any {
											return httpShouldKeepAliveP(version, headers)
										},
									)
								},
							)
						},
					)}
				}
			}
		}
	}
}

// Reads and parses an HTTP/1.1 response from connected socket fd, returning response record or nil.
// local
// !caps: !io
func readHttpResponse(fd int64, method string, timeoutMs int64) *HttpClientResp {
	return alHead(readHttpResponseLoop(fd, "", method, timeoutMs, 16))
}

// Validates the request target and performs the request for acr-http-request, returning the response or nil.
// !caps: !io
func httpRequestImpl[K any, U any](host string, port int64, method string, path string, headers *map[K]U, body string, timeoutMs int64) *HttpClientResp {
	reqPath := func() any { if (stringp(path) && (alLen(path) > 0)) { return path }; return "/" }()
	if (!(stringp(method) &&
		alTruthy(httpTokenRangeP(method, 0, alLen(method))) &&
		alTruthy(wireAtomP(reqPath)) &&
		alTruthy(wireAtomP(host)))) {
		return nil
	} else {
		return acrHttpSendRequest(host, port, method, reqPath, headers, body, timeoutMs)
	}
}

// Connects, writes one validated HTTP/1.1 request, and reads the response for acr-http-request.
// local
// !caps: !io
func acrHttpSendRequest[K any, U any](host string, port int64, method string, reqPath string, headers *map[K]U, body string, timeoutMs int64) *HttpClientResp {
	fd := net.acrTcpConnectOpt(host, port, timeoutMs)
	if (fd == nil) {
		return nil
	} else {
		wire := formatHttpRequestWire(host, port, method, reqPath, headers, body, nil)
		nw := net.acrTcpWriteOpt(fd, wire, timeoutMs)
		if ((nw == nil) || (!(nw == alLen(wire)))) {
			net.acrTcpClose(fd)
			return nil
		} else {
			resp := readHttpResponse(fd, method, timeoutMs)
			net.acrTcpClose(fd)
			return resp
		}
	}
}

// tls-read-http-response-cap with the default 16 MiB response body bound.
// !caps: !io
func tlsReadHttpResponseLoop(conn tls.Tlsconnection, buf string, method string, timeoutMs int64, rem1xx int64) []any {
	return tlsReadHttpResponseCap(conn, buf, method, timeoutMs, rem1xx, 16777216)
}

// Reads and parses an HTTP/1.1 response over TLS 1.3, skipping bounded 1xx interim responses
// (other than 101 Switching Protocols) per RFC 9110/9112; a body over max-body fails the read.
// Returns #('ok resp next-buf conn1) or #('err nil "" conn1).
// !caps: !io
func tlsReadHttpResponseCap(conn tls.Tlsconnection, buf string, method string, timeoutMs int64, rem1xx int64, maxBody int64) []any {
	_ = tlsReadHeaderBlock(conn, buf, 65536, timeoutMs, 0)
	if false {
		return []any{alSym("err"), nil, "", c1}
	}
	if false {
		hblen := alLen(hdrBlock)
		firstCrlf := stringFind(hdrBlock, "\r\n", 0)
		sline := func() any { if (firstCrlf >= 0) { return alSub(hdrBlock, 0, firstCrlf) }; return hdrBlock }()
		hdrStart := func() any { if (firstCrlf >= 0) { return alWrap((firstCrlf + 2)) }; return hblen }()
		sl := func() any { if alTruthy(httpHeadFramingOkP(hdrBlock)) { return parseStatusLine(sline) }; return []any{alSym("err"), "invalid header framing", 0, ""} }()
		if (!(alEq(alAt(sl, 0), alSym("ok")))) {
			return []any{alSym("err"), nil, "", c1}
		} else {
			version := alAt(sl, 1)
			status := alAt(sl, 2)
			reason := alAt(sl, 3)
			headers0 := httpParseHeaders(hdrBlock, hdrStart, hblen)
			headers := func() any { if (headers0 == nil) { return map[any]any{} }; return headers0 }()
			hasTe := alHas(headers, "transfer-encoding")
			te0 := func() any { if alTruthy(hasTe) { return alGet(headers, "transfer-encoding") }; return "" }()
			te := func() any { if stringp(te0) { return te0 }; return "" }()
			hasCl := alHas(headers, "content-length")
			cl0 := func() any { if alTruthy(hasCl) { return alGet(headers, "content-length") }; return "" }()
			cl := func() any { if (alTruthy(hasCl) && stringp(cl0)) { return httpParseNonnegInt(cl0) }; return -1 }()
			isInterim := ((status >= 100) && (status < 200) && (!(status == 101)))
			upgrade := ((status == 101) || (alEqual(method, "CONNECT") && (status >= 200) && (status < 300)))
			noBody := alOr(
				upgrade,
				func() any {
					return (alEqual(method, "HEAD") || (status == 204) || (status == 304))
				},
			)
			if (headers0 == nil) {
				return []any{alSym("err"), nil, "", c1}
			} else if alTruthy(isInterim) {
				if (alTruthy(hasTe) || alTruthy(hasCl) || (rem1xx <= 0)) {
					return []any{alSym("err"), nil, "", c1}
				} else {
					return tlsReadHttpResponseCap(c1, rest0, method, timeoutMs, alWrap((rem1xx - 1)), maxBody)
				}
			} else if (!(alTruthy(respFramingOkP(status, upgrade, hasTe, te, hasCl, cl)))) {
				return []any{alSym("err"), nil, "", c1}
			} else if alTruthy(noBody) {
				return []any{
					alSym("ok"),
					map[any]any{
						alSym(":status"): status,
						alSym(":reason"): reason,
						alSym(":version"): version,
						alSym(":headers"): headers,
						alSym(":body"): "",
					},
					rest0,
					c1,
				}
			} else if alTruthy(hasTe) {
				_ = tlsReadChunkedLoop(c1, rest0, maxBody, timeoutMs, 0, nil)
				if false {
					return []any{alSym("err"), nil, "", c2}
				}
				if false {
					return []any{alSym("err"), nil, "", c2}
				}
				if false {
					return []any{
						alSym("ok"),
						map[any]any{
							alSym(":status"): status,
							alSym(":reason"): reason,
							alSym(":version"): version,
							alSym(":headers"): headers,
							alSym(":body"): body,
						},
						rest1,
						c2,
					}
				}
				panic("non-exhaustive")
			} else if alTruthy(hasCl) {
				if (cl > maxBody) {
					return []any{alSym("err"), nil, "", c1}
				} else {
					_ = tlsReadExactBody(c1, rest0, cl, timeoutMs)
					if false {
						return []any{alSym("err"), nil, "", c2}
					}
					if false {
						return []any{alSym("err"), nil, "", c2}
					}
					if false {
						return []any{
							alSym("ok"),
							map[any]any{
								alSym(":status"): status,
								alSym(":reason"): reason,
								alSym(":version"): version,
								alSym(":headers"): headers,
								alSym(":body"): body,
							},
							rest1,
							c2,
						}
					}
					panic("non-exhaustive")
				}
			} else {
				br := func() any { if (alLen(rest0) > 0) { return tlsReadUntilEofLoop(c1, maxBody, timeoutMs, alLen(rest0), []any{rest0}) }; return tlsReadUntilEofLoop(c1, maxBody, timeoutMs, 0, nil) }()
				_ = br
				if false {
					return []any{alSym("err"), nil, "", c2}
				}
				if false {
					return []any{alSym("err"), nil, "", c2}
				}
				if false {
					return []any{
						alSym("ok"),
						map[any]any{
							alSym(":status"): status,
							alSym(":reason"): reason,
							alSym(":version"): version,
							alSym(":headers"): headers,
							alSym(":body"): body,
						},
						rest1,
						c2,
					}
				}
				panic("non-exhaustive")
			}
		}
	}
	panic("non-exhaustive")
}

// Decimal value of s[i, hi), or -1 when any byte is not an ASCII digit.
// local
func decVal(s string, i int64, hi int64, acc int64) int64 {
	if (i >= hi) {
		return acc
	} else if ((alAt(s, i) < 48) || (alAt(s, i) > 57)) {
		return -1
	} else {
		return decVal(s, alWrap((i + 1)), hi, alWrap((alWrap((acc * 10)) + alWrap((alAt(s, i) - 48)))))
	}
}

// True when s[lo, hi) is a canonical decimal (1-5 digits, no leading zero) within [min-v, max-v].
// local
func decOkP(s string, lo int64, hi int64, minV int64, maxV int64) bool {
	n := alWrap((hi - lo))
	return ((n > 0) &&
		(n <= 5) &&
		((n == 1) || (!(alAt(s, lo) == 48))) &&
		alTruthy(func() any {
			v := decVal(s, lo, hi, 0)
			return ((v >= minV) && (v <= maxV))
		}()))
}

// True when ip[i..] completes a canonical IPv4 dotted quad.
// local
func ipv4OctetsP(ip string, i int64, n int64, parts int64) bool {
	d := bytesFindByte(ip, i, 46)
	e := func() any { if (d < 0) { return n }; return d }()
	if (!(alTruthy(decOkP(ip, i, e, 0, 255)))) {
		return nil
	} else if (d < 0) {
		return (parts == 3)
	} else {
		return ((parts < 3) && alTruthy(ipv4OctetsP(ip, alWrap((d + 1)), n, alWrap((parts + 1)))))
	}
}

// True when ip is a canonical IPv4 dotted quad (no leading zeros), the only literal ACR TCP and TLS dial verbatim.
func httpIpv4LiteralP(ip string) bool {
	return ((alLen(ip) <= 15) && alTruthy(ipv4OctetsP(ip, 0, alLen(ip), 0)))
}

// True when every byte of s[i, hi) is an ASCII letter, digit, '.', '-', or '_' (reg-name host byte).
// local
func hostCharsP(s string, i int64, hi int64) bool {
	if (i >= hi) {
		return true
	} else {
		c := alAt(s, i)
		return ((((c >= 48) && (c <= 57)) ||
				((c >= 97) && (c <= 122)) ||
				((c >= 65) && (c <= 90)) ||
				(c == 46) ||
				(c == 45) ||
				(c == 95)) &&
			alTruthy(hostCharsP(s, alWrap((i + 1)), hi)))
	}
}

// Split a "host[:port]" or "[v6][:port]" authority into (host . port) with brackets stripped and port 0 when
// absent; host is "" when the authority is invalid (CTL, space, userinfo, path, bad IPv6/port, or over 262 bytes).
func httpAuthoritySplit(a string) struct{ Head string; Tail int64 } {
	n := alLen(a)
	if ((n == 0) || (n > 262)) {
		return struct{ Head string; Tail int64 }{Head: "", Tail: 0}
	} else if (alAt(a, 0) == 91) {
		rb := bytesFindByte(a, 0, 93)
		lit := func() any { if (rb > 1) { return alSub(a, 0, alWrap((rb + 1))) }; return "" }()
		if (!((rb > 1) &&
			(bytesFindByte(lit, 1, 58) >= 0) &&
			alTruthy(tls.acrTlsHostnameMatch(lit, []any{lit}, "", true)))) {
			return struct{ Head string; Tail int64 }{Head: "", Tail: 0}
		} else if (alWrap((rb + 1)) == n) {
			return struct{ Head string; Tail int64 }{Head: alSub(a, 1, rb), Tail: 0}
		} else if ((alAt(a, alWrap((rb + 1))) == 58) && alTruthy(decOkP(a, alWrap((rb + 2)), n, 1, 65535))) {
			return struct{ Head string; Tail int64 }{Head: alSub(a, 1, rb), Tail: decVal(a, alWrap((rb + 2)), n, 0)}
		} else {
			return struct{ Head string; Tail int64 }{Head: "", Tail: 0}
		}
	} else {
		c := bytesFindByte(a, 0, 58)
		if (c < 0) {
			return struct{ Head string; Tail int64 }{Head: func() any { if alTruthy(hostCharsP(a, 0, n)) { return a }; return "" }(), Tail: 0}
		} else if ((c > 0) && alTruthy(hostCharsP(a, 0, c)) && alTruthy(decOkP(a, alWrap((c + 1)), n, 1, 65535))) {
			return struct{ Head string; Tail int64 }{Head: alSub(a, 0, c), Tail: decVal(a, alWrap((c + 1)), n, 0)}
		} else {
			return struct{ Head string; Tail int64 }{Head: "", Tail: 0}
		}
	}
}

// Write one request on an established TLS connection, read the response and close the connection.
// local
// !caps: !io
func tlsExchangeOnce[K any, U any](conn tls.Tlsconnection, host string, port int64, method string, reqPath string, headers *map[K]U, body string, timeoutMs int64) *HttpClientResp {
	wire := formatHttpRequestWire(host, port, method, reqPath, headers, body, nil)
	c2 := tls.acrTlsWrite(conn, wire)
	if (c2 == nil) {
		return nil
	} else {
		rr := tlsReadHttpResponseLoop(c2, "", method, timeoutMs, 16)
		tls.acrTlsClose(alAt(rr, 3))
		if alEq(alAt(rr, 0), alSym("ok")) {
			return alNarrow[*HttpClientResp](alAt(rr, 1))
		} else {
			panic("non-exhaustive")
		}
	}
}

// True when method and request target are valid for one HTTP/1.1 request line.
// local
func requestTargetOkP(method string, reqPath string) bool {
	return (stringp(method) &&
		alTruthy(httpTokenRangeP(method, 0, alLen(method))) &&
		alTruthy(wireAtomP(reqPath)))
}

// Internal implementation of acr-https-fetch-pinned returning (? HttpClientResp).
// !caps: (!io !fs-ro)
func httpsFetchPinnedImpl[K any, U any](host string, port int64, method string, path string, headers *map[K]U, body string, expectedPub string, timeoutMs int64) *HttpClientResp {
	reqPath := func() any { if (stringp(path) && (alLen(path) > 0)) { return path }; return "/" }()
	if (!(alTruthy(requestTargetOkP(method, reqPath)) &&
		alTruthy(wireAtomP(host)) &&
		(alLen(expectedPub) == 32))) {
		return nil
	} else {
		conn := tls.acrTlsConnectPinned(host, port, expectedPub, timeoutMs)
		if (conn == nil) {
			return nil
		} else {
			return tlsExchangeOnce(conn, host, port, method, reqPath, headers, body, timeoutMs)
		}
	}
}

// Fail-closed acr-tls-connect-opts: a CA or client identity load that throws (non-PEM string read as a path,
// NUL byte, missing or unreadable file) yields nil before any socket is opened instead of unwinding the caller.
// !caps: (!io !fs-ro !try)
func tlsConnectSafe(host string, port int64, sni string, opts map[AlSym]string) *tls.Tlsconnection {
	r := xaTry(
		func() *tls.Tlsconnection {
			return tls.acrTlsConnectOpts(host, port, sni, opts)
		},
	)
	if (vecp(r) && alEq(alAt(r, 0), alSym("ok"))) {
		return alNarrow[*tls.Tlsconnection](alAt(r, 1))
	} else {
		panic("non-exhaustive")
	}
}

// One-shot DNS-rebind-safe HTTPS: dials the canonical IPv4 dial-ip verbatim while sending the non-empty DNS name
// sni as TLS server name (and as the default Host). tls-opts are acr-tls-connect-opts options that must carry a
// 32-byte 'pin or a 'ca-pem (checked against sni) and never 'insecure-skip-verify; returns nil (never throws) on
// bad input before connecting, on an unloadable 'ca-pem or client identity, or on any TLS/HTTP failure.
// !caps: (!io !fs-ro !try)
func httpsFetchDialImpl[K any, U any](dialIp string, port int64, sni string, method string, path string, headers *map[K]U, body string, tlsOpts map[AlSym]string, timeoutMs int64) *HttpClientResp {
	reqPath := func() any { if (stringp(path) && (alLen(path) > 0)) { return path }; return "/" }()
	pin := alMapGetOr(tlsOpts, alSym("pin"), "")
	if (!(alTruthy(requestTargetOkP(method, reqPath)) &&
		alTruthy(httpIpv4LiteralP(dialIp)) &&
		(port > 0) &&
		(port <= 65535) &&
		(alLen(sni) > 0) &&
		alEqual(httpAuthoritySplit(sni), alCons(sni, 0)) &&
		alEqual(alMapGetOr(tlsOpts, alSym("insecure-skip-verify"), "false"), "false") &&
		((alLen(pin) == 32) ||
			(alEqual(pin, "") && (alLen(alMapGetOr(tlsOpts, alSym("ca-pem"), "")) > 0))))) {
		return nil
	} else {
		conn := tlsConnectSafe(dialIp, port, sni, alPut(tlsOpts, alSym("timeout-ms"), alStr(timeoutMs)))
		if (conn == nil) {
			return nil
		} else {
			return tlsExchangeOnce(conn, sni, port, method, reqPath, headers, body, timeoutMs)
		}
	}
}

// Typed final response: status, version, raw header lines (name . value) in wire order, the final head's raw byte
// count, the body, and whether the connection may be pooled (RFC 9112 framing, no bytes past the body).
type HttpRespEx struct {
	Status int64
	Version string
	HeaderList []struct{ Head string; Tail string }
	HeadBytes int64
	Body string
	KeepAlive bool
}

func makeHttprespex(status int64, version string, headerList []struct{ Head string; Tail string }, headBytes int64, body string, keepAlive bool) HttpRespEx {
	return HttpRespEx{Status: status, Version: version, HeaderList: headerList, HeadBytes: headBytes, Body: body, KeepAlive: keepAlive}
}

// Outcome of an -ex read: tag 'ok (resp set), 'timeout, 'head-too-large, 'body-too-large, 'protocol, 'closed (clean
// EOF before any response byte), 'reset0 (a read failure before any byte) or 'reset; a detail, the rest and the source.
type HttpReadEx struct {
	Tag AlSym
	Why string
	Resp *HttpRespEx
	Rest string
	Src Dlsrc
}

func makeHttpreadex(tag AlSym, why string, resp *HttpRespEx, rest string, src Dlsrc) HttpReadEx {
	return HttpReadEx{Tag: tag, Why: why, Resp: resp, Rest: rest, Src: src}
}

// HttpReadEx of a failed -dl read: 'too-large becomes big, a clean EOF or read failure before any byte of the first
// head becomes 'closed / 'reset0. EOF or transport failure after any response bytes is 'reset.
// local
func exFail(r Dlres, first bool, big AlSym) HttpReadEx {
	tg := dlresTag(r)
	return makeHttpreadex(
		func() any {
			if alEq(tg, alSym("timeout")) {
				return alSym("timeout")
			} else if alEq(tg, alSym("too-large")) {
				return big
			} else if (alTruthy(first) && alEq(tg, alSym("eof"))) {
				return alSym("closed")
			} else if (alTruthy(first) && alEq(tg, alSym("err"))) {
				return alSym("reset0")
			} else if (alEq(tg, alSym("err")) ||
				alEq(tg, alSym("err-partial")) ||
				alEq(tg, alSym("eof")) ||
				alEq(tg, alSym("eof-partial"))) {
				return alSym("reset")
			} else {
				return alSym("protocol")
			}
		}(),
		dlresData(r),
		nil,
		"",
		dlresSrc(r),
	)
}

// Raw (name . OWS-trimmed value) header lines of the validated head blk[i, n) in wire order.
// local
func rawHeaderList(blk string, i int64, n int64, acc []struct{ Head string; Tail string }) []struct{ Head string; Tail string } {
	if (i >= n) {
		return reverse(acc)
	} else {
		e0 := stringFind(blk, "\r\n", i)
		e := func() any { if ((e0 < 0) || (e0 > n)) { return n }; return e0 }()
		c := bytesFindByte(blk, i, 58)
		return rawHeaderList(
			blk,
			alWrap((e + 2)),
			n,
			func() any { if ((c < 0) || (c > e)) { return acc }; return alCons(alCons(alSub(blk, i, c), httpTrimOws(alSub(blk, alWrap((c + 1)), e))), acc) }(),
		)
	}
}

// One HTTP/1.1 response from s (buf already buffered) before the absolute monotonic deadline dl: the raw bytes of every
// interim 1xx head (at most 8; 101 is 'protocol "switching-protocols") and of the final head count against one
// cumulative max-head cap, enforced before any body byte is parsed or read; the body is capped at max-body.
// !caps: !io
func readHttpResponseEx(s Dlsrc, buf string, method string, dl int64, maxHead int64, maxBody int64) HttpReadEx {
	return respExLoop(s, buf, method, dl, maxHead, maxBody, 0, 0)
}

// read-http-response-ex over a TLS 1.3 connection (the result's source carries the latest connection).
// !caps: !io
func tlsReadHttpResponseEx(conn tls.Tlsconnection, buf string, method string, dl int64, maxHead int64, maxBody int64) HttpReadEx {
	return readHttpResponseEx(dltls(conn), buf, method, dl, maxHead, maxBody)
}

// Head loop of read-http-response-ex: used raw head bytes so far and n interim heads consumed.
// local
// !caps: !io
func respExLoop(s Dlsrc, buf string, method string, dl int64, maxHead int64, maxBody int64, used int64, n int64) HttpReadEx {
	hr := func() any { if (alWrap((maxHead - used)) < 4) { return makeDlres(alSym("too-large"), "head too large", "", s) }; return readHeaderRangeDl(s, buf, "\r\n\r\n", alWrap((alWrap((maxHead - used)) - 4)), dl) }()
	if (!(alEq(dlresTag(hr), alSym("ok")))) {
		return exFail(hr, (used == 0), alSym("head-too-large"))
	} else {
		blk := dlresData(hr)
		s1 := dlresSrc(hr)
		fc0 := stringFind(blk, "\r\n", 0)
		fc := func() any { if (fc0 < 0) { return alLen(blk) }; return fc0 }()
		hs := func() any { if (fc0 < 0) { return alLen(blk) }; return alWrap((fc0 + 2)) }()
		sl := func() any { if alTruthy(httpHeadFramingOkP(blk)) { return parseStatusLine(alSub(blk, 0, fc)) }; return []any{alSym("err"), "invalid header framing", 0, ""} }()
		hm := httpParseHeaders(blk, hs, alLen(blk))
		st := alAt(sl, 2)
		if ((!(alEq(alAt(sl, 0), alSym("ok")))) || (hm == nil)) {
			return makeHttpreadex(alSym("protocol"), "malformed response head", nil, "", s1)
		} else if (st == 101) {
			return makeHttpreadex(alSym("protocol"), "switching-protocols", nil, "", s1)
		} else if ((st >= 100) && (st < 200)) {
			if (alHas(hm, "transfer-encoding") || alHas(hm, "content-length")) {
				return makeHttpreadex(alSym("protocol"), "framing header in interim response", nil, "", s1)
			} else if (n >= 8) {
				return makeHttpreadex(alSym("head-too-large"), "too many interim heads", nil, "", s1)
			} else {
				return respExLoop(
					s1,
					dlresRest(hr),
					method,
					dl,
					maxHead,
					maxBody,
					alWrap((used + alWrap((alLen(blk) + 4)))),
					alWrap((n + 1)),
				)
			}
		} else {
			return respExBody(
				s1,
				dlresRest(hr),
				method,
				dl,
				maxBody,
				alAt(sl, 1),
				st,
				hm,
				rawHeaderList(blk, hs, alLen(blk), nil),
				alWrap((alLen(blk) + 4)),
			)
		}
	}
}

// Body of a final response (RFC 9112 framing: HEAD, 204 and 304 have none; Transfer-Encoding with Content-Length,
// a non-chunked coding or a bad length is 'protocol; a declared length over max-body fails before any body read).
// local
// !caps: !io
func respExBody(s Dlsrc, rest string, method string, dl int64, maxBody int64, ver string, status int64, hm Httpheaders, hl []struct{ Head string; Tail string }, hb int64) HttpReadEx {
	hasTe := alHas(hm, "transfer-encoding")
	hasCl := alHas(hm, "content-length")
	te0 := func() any { if alTruthy(hasTe) { return alGet(hm, "transfer-encoding") }; return "" }()
	te := func() any { if stringp(te0) { return te0 }; return "" }()
	cl0 := func() any { if alTruthy(hasCl) { return alGet(hm, "content-length") }; return "" }()
	cl := func() any { if stringp(cl0) { return httpParseNonnegInt(cl0) }; return -1 }()
	connect2xx := (alEqual(method, "CONNECT") && (status >= 200) && (status < 300))
	noBody := alOr(
		alEqual(method, "HEAD"),
		func() any {
			return alOr(
				(status == 204),
				func() any {
					return alOr((status == 304), func() any { return connect2xx })
				},
			)
		},
	)
	br := func() any {
		if ((status == 204) && (alTruthy(hasTe) || alTruthy(hasCl))) {
			return makeDlres(alSym("bad"), "framing header in 204 response", "", s)
		} else if (alTruthy(connect2xx) && (alTruthy(hasTe) || alTruthy(hasCl))) {
			return makeDlres(alSym("bad"), "framing header in CONNECT 2xx response", "", s)
		} else if (alTruthy(hasTe) && alTruthy(hasCl)) {
			return makeDlres(alSym("bad"), "transfer-encoding with content-length", "", s)
		} else if (alTruthy(hasTe) && (!(alEqual(httpAsciiLower(httpTrimOws(te)), "chunked")))) {
			return makeDlres(alSym("bad"), "unsupported transfer encoding", "", s)
		} else if (alTruthy(hasCl) && (cl < 0)) {
			return makeDlres(alSym("bad"), "invalid content length", "", s)
		} else if alTruthy(noBody) {
			return makeDlres(alSym("ok"), "", rest, s)
		} else if alTruthy(hasTe) {
			return readChunkedLoopDl(s, rest, maxBody, dl, 0, nil)
		} else if (alTruthy(hasCl) && (cl > maxBody)) {
			return makeDlres(alSym("too-large"), "body too large", "", s)
		} else if alTruthy(hasCl) {
			return readExactLoopDl(s, rest, cl, dl)
		} else {
			return readUntilEofDl(
				s,
				func() any { if alEqual(rest, "") { return nil }; return []any{rest} }(),
				alLen(rest),
				maxBody,
				dl,
			)
		}
	}()
	if (!(alEq(dlresTag(br), alSym("ok")))) {
		return exFail(br, nil, alSym("body-too-large"))
	} else {
		return makeHttpreadex(
			alSym("ok"),
			"",
			makeHttprespex(
				status,
				ver,
				hl,
				hb,
				dlresData(br),
				alAnd(
					(!alTruthy(noBody)),
					func() any {
						return alAnd(
							(!(alEqual(method, "CONNECT"))),
							func() any {
								return alAnd(
									alOr(hasTe, func() any { return hasCl }),
									func() any {
										return alAnd(
											(alLen(dlresRest(br)) == 0),
											func() any {
												return alAnd(
													(!(alTruthy(hasTe) && alEqual(ver, "HTTP/1.0"))),
													func() any {
														return alAnd(
															func() any {
																_ = dlresSrc(br)
																if false {
																	return (alLen(tls.acrTlsReadAhead(c)) == 0)
																}
																return true
															}(),
															func() any {
																return httpShouldKeepAliveP(ver, hm)
															},
														)
													},
												)
											},
										)
									},
								)
							},
						)
					},
				),
			),
			dlresRest(br),
			dlresSrc(br),
		)
	}
}

// Each origin has a bounded list of truly idle sockets with monotonic expiries.
type HttpPoolIdle = map[string][]struct{ Head int64; Tail int64 }

// Tail-recursive helper closing expired idle entries in O(1) stack while preserving live entry order.
// local
// !caps: !io
func poolExpireEntriesLoop(entries []struct{ Head int64; Tail int64 }, now int64, stop bool, acc []struct{ Head int64; Tail int64 }) []struct{ Head int64; Tail int64 } {
	if (entries == nil) {
		return reverse(acc)
	} else if (alTruthy(stop) || (alTail(alHead(entries)) <= now)) {
		net.acrTcpClose(alHead(alHead(entries)))
		return poolExpireEntriesLoop(alTail(entries), now, stop, acc)
	} else {
		return poolExpireEntriesLoop(alTail(entries), now, stop, alCons(alHead(entries), acc))
	}
}

// Closes expired entries without probing TCP or waiting for network activity.
// !caps: !io
func poolExpireEntries(entries []struct{ Head int64; Tail int64 }, now int64, stop bool) []struct{ Head int64; Tail int64 } {
	return poolExpireEntriesLoop(entries, now, stop, nil)
}

// Tail-recursive helper summing idle socket counts across origin keys in O(1) stack.
// local
func poolIdleCountLoop(idle HttpPoolIdle, keys []string, acc int64) int64 {
	if (keys == nil) {
		return acc
	} else {
		return poolIdleCountLoop(idle, alTail(keys), alWrap((acc + alLen(alGet(idle, alHead(keys))))))
	}
}

// Counts sockets rather than origins for the public idle statistic.
func poolIdleCount(idle HttpPoolIdle, keys []string) int64 {
	return poolIdleCountLoop(idle, keys, 0)
}

// Releases expired sockets during a sweep, or all sockets on graceful stop.
// !caps: !io
func poolExpireIdle(idle HttpPoolIdle, keys []string, nowNs int64, stop bool) HttpPoolIdle {
	if (keys == nil) {
		return idle
	} else {
		key := alHead(keys)
		entries := poolExpireEntries(alGet(idle, key), nowNs, stop)
		return poolExpireIdle(
			func() any { if (entries == nil) { return alDel(idle, key) }; return alPut(idle, key, entries) }(),
			alTail(keys),
			nowNs,
			stop,
		)
	}
}

// Reports write completion separately so stale-cache failures are not counted as hits.
// !caps: !io
func poolExchange(fd int64, wire string, method string, timeoutMs int64) []any {
	__xar_t18_tmp320 := net.acrTcpWriteOpt(fd, wire, timeoutMs)
	if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp320) {
		return []any{nil, nil, nil}
	} else {
		nw := __xar_t18_tmp320
		if (nw == alLen(wire)) {
			result := readHttpResponseLoop(fd, "", method, timeoutMs, 16)
			return []any{alHead(result), alTail(result), true}
		} else {
			return []any{nil, nil, nil}
		}
	}
}

// Pops the first non-expired idle socket for an origin, closing any expired entries found.
// !caps: !io
func poolPopLive(entries []struct{ Head int64; Tail int64 }, now int64) struct{ Head *int64; Tail []struct{ Head int64; Tail int64 } } {
	if (entries == nil) {
		return struct{ Head *int64; Tail []struct{ Head int64; Tail int64 } }{Head: nil, Tail: nil}
	} else if (alTail(alHead(entries)) <= now) {
		net.acrTcpClose(alHead(alHead(entries)))
		return poolPopLive(alTail(entries), now)
	} else {
		return struct{ Head *int64; Tail []struct{ Head int64; Tail int64 } }{Head: alHead(alHead(entries)), Tail: alTail(entries)}
	}
}

// Rejects caller-controlled framing and connection headers, including case aliases and lists.
func poolHeadersSafeP[K any, U any](headers map[K]U, keys []K) bool {
	if (keys == nil) {
		return true
	} else {
		name := httpAsciiLower(httpTrimOws(alStr(alHead(keys))))
		return ((!(alEqual(name, "transfer-encoding") ||
				alEqual(name, "content-length") ||
				alEqual(name, "connection"))) &&
			alTruthy(poolHeadersSafeP(headers, alTail(keys))))
	}
}

