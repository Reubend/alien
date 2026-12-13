// [Alien pure view (go) | 112 fns, 17 structs | 70 effectful]
// effects: spawn=4
package acr_http_pool

// Alien semantics helpers used below
type AlSym string

type AlPid[M any] any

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
func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored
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
func alIsPair(x any) bool { _, ok := x.(AlPair); return ok }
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
func alRecv() any { return nil }
func alRecvTimeout(ms int64) any { _ = ms; return nil }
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

// module acr_http_pool

// export: httppoolopts, make-httppoolopts, httppoolopts-max-conns-per-origin, httppoolopts-max-idle-ms, httppoolopts-request-timeout-ms, httppoolopts-max-concurrent-streams, httppoolopts-tls-opts, httppoolresp, make-httppoolresp, httppoolresp-status, httppoolresp-headers, httppoolresp-body, httppoolresp-reused, httppoolresp-resumed, httppoolresp-protocol, httppoolstats, make-httppoolstats, httppoolstats-requests, httppoolstats-connects, httppoolstats-reuses, httppoolstats-stale-retries, httppoolstats-idle-evictions, httppoolstats-psk-resumptions, httppoolstats-psk-tickets-cached, httppoolstats-h2-conns-opened, httppoolstats-h2-streams-muxed, httppoolstats-idle-conns, httppoolstats-active-conns, httppool, httppooldial, make-httppooldial, httppooldial-dial-ip, httppooldial-authority, httppooldial-partition-key, httppooldial-tls-opts, httppooldial-max-response-bytes, http-pool-default-opts, http-pool-new, http-pool-request, http-pool-request-opts, http-pool-dial, http-pool-dial-error, http-pool-request-pinned, http-pool-stats, http-pool-close, httppoolreqopts, make-httppoolreqopts, httppoolreqopts-p, httppoolreqopts-deadline-ns, httppoolreqopts-max-header-bytes, httppoolreqopts-max-response-bytes, httppoolreqopts-no-reuse, http-pool-req-opts-default, httppoolrespex, make-httppoolrespex, httppoolrespex-p, httppoolrespex-status, httppoolrespex-header-list, httppoolrespex-head-bytes, httppoolrespex-body, httppoolerr, poolerrinvalid, poolerrtrust, poolerrconnect, poolerrtlsorconnect, poolerrreset0, poolerrreset, poolerrtimeout, poolerrheadtoolarge, poolerrbodytoolarge, poolerrprotocol, poolerrbusy, poolerrclosed, http-pool-request-pinned-ex

// import result as res

// import acr_net as net

// import acr_tls as tls

// import acr_tls_asn1 as asn1

// import acr_tls_psk as psk

// import acr_http_parse as hp

// import acr_http_client as hc

// import acr_h2 as h2

// import acr_grpc_tls as gt

// Heterogeneous response map value type returned by acr_http_client readers.
type RespVal = any /* int64 | string | map[string]string */

// Pool configuration bounds and default TLS client options.
type HttpPoolOpts struct {
	MaxConnsPerOrigin int64
	MaxIdleMs int64
	RequestTimeoutMs int64
	MaxConcurrentStreams int64
	TlsOpts map[AlSym]string
}

func makeHttppoolopts(maxConnsPerOrigin int64, maxIdleMs int64, requestTimeoutMs int64, maxConcurrentStreams int64, tlsOpts map[AlSym]string) HttpPoolOpts {
	return HttpPoolOpts{MaxConnsPerOrigin: maxConnsPerOrigin, MaxIdleMs: maxIdleMs, RequestTimeoutMs: requestTimeoutMs, MaxConcurrentStreams: maxConcurrentStreams, TlsOpts: tlsOpts}
}

// Strongly-typed pooled HTTP/HTTPS/H2 response with reuse, PSK resumption, and protocol telemetry.
type HttpPoolResp struct {
	Status int64
	Headers map[string]string
	Body string
	Reused bool
	Resumed bool
	Protocol string
}

func makeHttppoolresp(status int64, headers map[string]string, body string, reused bool, resumed bool, protocol string) HttpPoolResp {
	return HttpPoolResp{Status: status, Headers: headers, Body: body, Reused: reused, Resumed: resumed, Protocol: protocol}
}

// Opt-in pinned dial target: dial-ip (IPv4 literal) is dialed verbatim, authority ("host[:port]") is sent as
// Host / :authority with its host as TLS SNI, partition-key isolates per top-level site, tls-opts overlays the
// pool TLS options, and max-response-bytes > 0 caps the returned body (0 keeps the 16 MiB reader bound).
type HttpPoolDial struct {
	DialIp string
	Authority string
	PartitionKey string
	TlsOpts map[AlSym]string
	MaxResponseBytes int64
}

func makeHttppooldial(dialIp string, authority string, partitionKey string, tlsOpts map[AlSym]string, maxResponseBytes int64) HttpPoolDial {
	return HttpPoolDial{DialIp: dialIp, Authority: authority, PartitionKey: partitionKey, TlsOpts: tlsOpts, MaxResponseBytes: maxResponseBytes}
}

// Aggregate runtime statistics snapshot returned by http-pool-stats.
type HttpPoolStats struct {
	Requests int64
	Connects int64
	Reuses int64
	StaleRetries int64
	IdleEvictions int64
	PskResumptions int64
	PskTicketsCached int64
	H2ConnsOpened int64
	H2StreamsMuxed int64
	IdleConns int64
	ActiveConns int64
}

func makeHttppoolstats(requests int64, connects int64, reuses int64, staleRetries int64, idleEvictions int64, pskResumptions int64, pskTicketsCached int64, h2ConnsOpened int64, h2StreamsMuxed int64, idleConns int64, activeConns int64) HttpPoolStats {
	return HttpPoolStats{Requests: requests, Connects: connects, Reuses: reuses, StaleRetries: staleRetries, IdleEvictions: idleEvictions, PskResumptions: pskResumptions, PskTicketsCached: pskTicketsCached, H2ConnsOpened: h2ConnsOpened, H2StreamsMuxed: h2StreamsMuxed, IdleConns: idleConns, ActiveConns: activeConns}
}

// Monotonic checkout token allocator messages.
type TokReply interface {
	isTokReply()
}

type TokVal struct {
	Tok int64
}

func (TokVal) isTokReply() {}

type TokCmd interface {
	isTokCmd()
}

type TokNext struct {
	ReplyTo AlPid[TokReply]
}

func (TokNext) isTokCmd() {}

type TokStop struct{}

func (TokStop) isTokCmd() {}

// Opaque handle to an actor-supervised connection pool.
type HttpPool struct {
	Coord AlPid[PoolCmd]
	TokGen AlPid[TokCmd]
	Opts HttpPoolOpts
}

func makeHttppool(coord AlPid[PoolCmd], tokGen AlPid[TokCmd], opts HttpPoolOpts) HttpPool {
	return HttpPool{Coord: coord, TokGen: tokGen, Opts: opts}
}

// Default pool configuration: 8 conns/origin, 30 s idle TTL, 10 s request timeout, 100 H2 streams/conn.
func httpPoolDefaultOpts() HttpPoolOpts {
	return makeHttppoolopts(8, 30000, 10000, 100, map[any]any{})
}

// Clamp positive option value into [lo, hi], substituting dflt when non-positive.
// local
func clampPos(v int64, dflt int64, lo int64, hi int64) int64 {
	x := func() any { if (v > 0) { return v }; return dflt }()
	if (x < lo) {
		return lo
	} else if (x > hi) {
		return hi
	} else {
		return x
	}
}

// Normalize user pool options into safe operational bounds.
// local
func normOpts(o HttpPoolOpts) HttpPoolOpts {
	return makeHttppoolopts(
		clampPos(httppooloptsMaxConnsPerOrigin(o), 8, 1, 256),
		clampPos(httppooloptsMaxIdleMs(o), 30000, 10, 86400000),
		clampPos(httppooloptsRequestTimeoutMs(o), 10000, 50, 86400000),
		clampPos(httppooloptsMaxConcurrentStreams(o), 100, 1, 1024),
		httppooloptsTlsOpts(o),
	)
}

// Actor loop handing out strictly monotonic 64-bit sequence tokens; exits when coord stops or TokStop arrives.
// local
// !caps: !actors
func tokGenLoop(seq int64, coord AlPid[PoolCmd]) AlSym {
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(TokNext); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		send(replyTo, TokVal{Tok: seq})
		return tokGenLoop(alWrap((seq + 1)), coord)
	}
	if _, ok := __xar_msg.(TokStop); ok {
		return alSym("stopped")
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		p := alHead(alTail(__xar_msg))
		_ = p
		if alEqual(p, coord) {
			return alSym("stopped")
		}
	}
	panic("non-exhaustive")
}

// Allocate the next globally unique monotonic token for pool, or -1 if the pool is already stopped.
// local
// !caps: !actors
func nextTok(pool HttpPool) int64 {
	var me AlPid[TokReply] = self()
	send(httppoolTokGen(pool), TokNext{ReplyTo: me})
	__xar_msg := alRecvTimeout(2000) // recv-match
	if __xar_msg == nil {
		return -1
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(TokVal); ok {
			t0 := __xar_v.Tok
			_ = t0
			return t0
		}
		panic("non-exhaustive")
	}
}

// Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to the runtime's registration-free liveness probe
// (no monitor): whether a local pid names a live actor.
// local
// !caps: !actors
func __acr_rt_pid_alive[M any](p AlPid[M]) bool {
	_s := self()
	if alEq(p, _s) {
		return true
	} else {
		return pidp(p)
	}
}

// Compare two ASCII/UTF-8 strings lexicographically by byte value.
// local
func strLtLoop(a string, b string, i int64, na int64, nb int64) bool {
	if ((i >= na) && (i >= nb)) {
		return nil
	} else if (i >= na) {
		return true
	} else if (i >= nb) {
		return nil
	} else if (alAt(a, i) < alAt(b, i)) {
		return true
	} else if (alAt(a, i) > alAt(b, i)) {
		return nil
	} else {
		return strLtLoop(a, b, alWrap((i + 1)), na, nb)
	}
}

// Reverse-prepend a prefix of (key-str . sym) pairs onto tail in O(1) stack.
// local
func revSymOnto(pre []struct{ Head string; Tail AlSym }, tail []struct{ Head string; Tail AlSym }) []struct{ Head string; Tail AlSym } {
	if (pre == nil) {
		return tail
	} else {
		return revSymOnto(alTail(pre), alCons(alHead(pre), tail))
	}
}

// Tail-recursive insertion of (cons key-str sym) into a sorted list ascending by key-str (O(1) stack).
// local
func insertSymKeyLoop(item struct{ Head string; Tail AlSym }, xs []struct{ Head string; Tail AlSym }, pre []struct{ Head string; Tail AlSym }) []struct{ Head string; Tail AlSym } {
	if (xs == nil) {
		return revSymOnto(pre, []any{item})
	} else if alTruthy(strLtLoop(item.Head, alHead(alHead(xs)), 0, alLen(item.Head), alLen(alHead(alHead(xs))))) {
		return revSymOnto(pre, alCons(item, xs))
	} else {
		return insertSymKeyLoop(item, alTail(xs), alCons(alHead(xs), pre))
	}
}

// Insert (cons key-str sym) into a sorted list ascending by key-str.
// local
func insertSymKey(item struct{ Head string; Tail AlSym }, xs []struct{ Head string; Tail AlSym }) []struct{ Head string; Tail AlSym } {
	return insertSymKeyLoop(item, xs, nil)
}

// Sort symbol keys deterministically by their string names.
// local
func sortSymKeys(ks []AlSym, acc []struct{ Head string; Tail AlSym }) []struct{ Head string; Tail AlSym } {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		return sortSymKeys(alTail(ks), insertSymKey(alCons(alStr(k), k), acc))
	}
}

// Hash every sorted TLS security option key/value pair into acc.
// local
func hashTlsOptsLoop(m map[AlSym]string, ks []struct{ Head string; Tail AlSym }, acc []string) []string {
	if (ks == nil) {
		return reverse(acc)
	} else {
		k := alTail(alHead(ks))
		ks0 := alHead(alHead(ks))
		v := m[k]
		return hashTlsOptsLoop(m, alTail(ks), alCons(alCat(sha256(ks0), sha256(v)), acc))
	}
}

// Compute a canonical 32-byte SHA-256 digest binding scheme, host, port, SNI, ALPN, and ALL TLS security
// options (excluding transient 'session-ticket and 'timeout-ms) so distinct trust scopes never share conns.
// local
func tlsScopeDigest(scheme string, host string, port int64, topts map[AlSym]string, alpn string) string {
	sni := alMapGetOr(topts, alSym("sni"), host)
	insec := func() any { if alEqual(alMapGetOr(topts, alSym("insecure-skip-verify"), "false"), "true") { return "true" }; return "false" }()
	m0 := alDel(alDel(topts, alSym("session-ticket")), alSym("timeout-ms"))
	m1 := alPut(alPut(alPut(m0, alSym("sni"), sni), alSym("alpn"), alpn), alSym("insecure-skip-verify"), insec)
	sorted := sortSymKeys(mapKeys(m1), nil)
	hdr := alCat("alien-http-pool-tls-scope-v1", sha256(scheme), sha256(host), sha256(alStr(port)))
	parts := hashTlsOptsLoop(m1, sorted, []any{hdr})
	return sha256(bytesConcat(parts))
}

// Canonical origin + security scope key; TLS schemes ("https", "h2") include full TLS scope digest.
// local
func originKeyFor(scheme string, host string, port int64, topts map[AlSym]string) string {
	if alEqual(scheme, "https") {
		return alCat("https://", host, ":", alStr(port), "#", tlsScopeDigest("https", host, port, topts, "http/1.1"))
	} else if alEqual(scheme, "h2") {
		return alCat("h2://", host, ":", alStr(port), "#", tlsScopeDigest("h2", host, port, topts, "h2"))
	} else {
		return alCat(scheme, "://", host, ":", alStr(port))
	}
}

// True when s[i, n) holds no control byte, space or DEL (partition keys are opaque visible strings).
// local
func visibleP(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else if ((alAt(s, i) <= 32) || (alAt(s, i) == 127)) {
		return nil
	} else {
		return visibleP(s, alWrap((i + 1)), n)
	}
}

// Drop every caller header whose OWS-trimmed name is "host" (any case) so only the pinned authority is sent.
// local
func stripHostHeaders(hdrs map[string]string, ks []string, acc map[string]string) map[string]string {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		return stripHostHeaders(
			hdrs,
			alTail(ks),
			func() any { if alEqual(hp.httpAsciiLower(hp.httpTrimOws(k)), "host") { return acc }; return alPut(acc, k, hdrs[k]) }(),
		)
	}
}

// Reject caller-controlled HTTP/1.1 framing and connection headers (case-insensitive, OWS-trimmed) so a
// caller cannot smuggle pipelined requests or desynchronize keep-alive state on a pooled connection.
// local
func poolH1HeadersSafeP(headers map[string]string, keys []string) bool {
	if (keys == nil) {
		return true
	} else {
		name := hp.httpAsciiLower(hp.httpTrimOws(alHead(keys)))
		return ((!(alEqual(name, "transfer-encoding") ||
				alEqual(name, "content-length") ||
				alEqual(name, "connection"))) &&
			alTruthy(poolH1HeadersSafeP(headers, alTail(keys))))
	}
}

// Pool key binding partition-key, scheme, dial-ip, port, authority, body cap (an H2 connection's max-body) and,
// for TLS, the full TLS scope digest; the "dial:" prefix keeps it disjoint from every legacy origin key.
// local
func dialOriginKey(scheme string, ip string, port int64, auth string, part string, topts map[AlSym]string, cap_2 int64) string {
	tlsD := func() any {
		if alEqual(scheme, "https") {
			return tlsScopeDigest("https", ip, port, topts, "http/1.1")
		} else if alEqual(scheme, "h2") {
			return tlsScopeDigest("h2", ip, port, topts, "h2")
		} else {
			return ""
		}
	}()
	return alCat("dial:", scheme, "://", ip, ":", alStr(port), "#", sha256(
		bytesConcat(
			[]any{
				"alien-http-pool-dial-v1",
				sha256(scheme),
				sha256(ip),
				sha256(alStr(port)),
				sha256(auth),
				sha256(part),
				sha256(tlsD),
				sha256(alStr(cap_2)),
			},
		),
	))
}

// One idle HTTP/1.1 or HTTPS connection awaiting reuse before its expiry deadline.
type IdleConn interface {
	isIdleConn()
}

type IdleTcp struct {
	Fd int64
	ExpiresNs int64
}

func (IdleTcp) isIdleConn() {}

type IdleTls struct {
	Conn tls.Tlsconnection
	ExpiresNs int64
}

func (IdleTls) isIdleConn() {}

// One active multiplexed HTTP/2 client connection for an h2c/h2 origin (draining stops new checkouts).
type H2Slot struct {
	Id int64
	Client h2.H2client
	InFlight int64
	LastUsedNs int64
	Draining bool
}

func makeH2slot(id int64, client h2.H2client, inFlight int64, lastUsedNs int64, draining bool) H2Slot {
	return H2Slot{Id: id, Client: client, InFlight: inFlight, LastUsedNs: lastUsedNs, Draining: draining}
}

// A lease retains the generation-checked TCP handle, even as the borrower spends TLS epochs.
type PoolLease interface {
	isPoolLease()
}

type LeaseH1 struct {
	Origin string
	Handle *int64
}

func (LeaseH1) isPoolLease() {}

type LeaseH2Conn struct {
	Origin string
}

func (LeaseH2Conn) isPoolLease() {}

type LeaseH2Stream struct {
	Origin string
	SlotId int64
}

func (LeaseH2Stream) isPoolLease() {}

// Replies sent from the pool coordinator to caller actors.
type PoolReply interface {
	isPoolReply()
}

type CheckoutTcp struct {
	Tok int64
	Fd int64
}

func (CheckoutTcp) isPoolReply() {}

type CheckoutTls struct {
	Tok int64
	Conn tls.Tlsconnection
	Ticket string
}

func (CheckoutTls) isPoolReply() {}

type CheckoutFresh struct {
	Tok int64
	Ticket string
}

func (CheckoutFresh) isPoolReply() {}

type H1Opened struct {
	Tok int64
	Conn *hp.Dlsrc
}

func (H1Opened) isPoolReply() {}

type CheckoutH2Use struct {
	Tok int64
	SlotId int64
	Client h2.H2client
	Reused bool
}

func (CheckoutH2Use) isPoolReply() {}

type CheckoutH2Connect struct {
	Tok int64
	Ticket string
}

func (CheckoutH2Connect) isPoolReply() {}

type CheckoutDenied struct {
	Tok int64
	Reason string
}

func (CheckoutDenied) isPoolReply() {}

type PoolCancelAck struct {
	Tok int64
}

func (PoolCancelAck) isPoolReply() {}

type PoolStatsRes struct {
	Tok int64
	Stats HttpPoolStats
}

func (PoolStatsRes) isPoolReply() {}

type PoolAck struct {
	Tok int64
	Ok bool
}

func (PoolAck) isPoolReply() {}

// Commands accepted by the pool coordinator actor.
type PoolCmd interface {
	isPoolCmd()
}

type PoolCheckout struct {
	Origin string
	H2P bool
	ReplyTo AlPid[PoolReply]
	Tok int64
}

func (PoolCheckout) isPoolCmd() {}

type PoolWaitCancel struct {
	Origin string
	H2P bool
	ReplyTo AlPid[PoolReply]
	Tok int64
}

func (PoolWaitCancel) isPoolCmd() {}

type PoolH1Opened struct {
	Holder AlPid[PoolReply]
	Tok int64
	Conn *hp.Dlsrc
}

func (PoolH1Opened) isPoolCmd() {}

type PoolReleaseH1 struct {
	Origin string
	Conn *IdleConn
	Connected bool
	Resumed bool
	StaleRetry bool
	Ticket string
	Holder AlPid[PoolReply]
	Tok int64
}

func (PoolReleaseH1) isPoolCmd() {}

type PoolH2Register struct {
	Origin string
	Client *h2.H2client
	Resumed bool
	Ticket string
	ReplyTo AlPid[PoolReply]
	ConnTok int64
	RegTok int64
}

func (PoolH2Register) isPoolCmd() {}

type PoolH2Done struct {
	Origin string
	SlotId int64
	Health AlSym
	StaleRetry bool
	Holder AlPid[PoolReply]
	Tok int64
}

func (PoolH2Done) isPoolCmd() {}

type PoolStatsReq struct {
	ReplyTo AlPid[PoolReply]
	Tok int64
}

func (PoolStatsReq) isPoolCmd() {}

type PoolClose struct {
	ReplyTo AlPid[PoolReply]
	Tok int64
}

func (PoolClose) isPoolCmd() {}

// Per-origin state: HTTP/1.1+HTTPS idle queue, active count, H2 slots, PSK ticket, and waiters.
type OriginSt struct {
	Idle []IdleConn
	Active int64
	Waiters []struct{ Head AlPid[PoolReply]; Tail int64 }
	H2Slots []H2Slot
	H2Connecting int64
	H2Waiters []struct{ Head AlPid[PoolReply]; Tail int64 }
	Ticket string
}

func makeOriginst(idle []IdleConn, active int64, waiters []struct{ Head AlPid[PoolReply]; Tail int64 }, h2Slots []H2Slot, h2Connecting int64, h2Waiters []struct{ Head AlPid[PoolReply]; Tail int64 }, ticket string) OriginSt {
	return OriginSt{Idle: idle, Active: active, Waiters: waiters, H2Slots: h2Slots, H2Connecting: h2Connecting, H2Waiters: h2Waiters, Ticket: ticket}
}

// Complete pool coordinator state including active holder leases, monitored PIDs, and graceful-close drain state.
type PoolSt struct {
	Opts HttpPoolOpts
	Origins map[string]OriginSt
	Leases map[AlPid[PoolReply]]map[int64]PoolLease
	Monitored map[AlPid[PoolReply]]bool
	Closing bool
	CloseWaiters []struct{ Head AlPid[PoolReply]; Tail int64 }
	NextH2Id int64
	Requests int64
	Connects int64
	Reuses int64
	StaleRetries int64
	IdleEvictions int64
	PskResumptions int64
	H2ConnsOpened int64
	H2StreamsMuxed int64
}

func makePoolst(opts HttpPoolOpts, origins map[string]OriginSt, leases map[AlPid[PoolReply]]map[int64]PoolLease, monitored map[AlPid[PoolReply]]bool, closing bool, closeWaiters []struct{ Head AlPid[PoolReply]; Tail int64 }, nextH2Id int64, requests int64, connects int64, reuses int64, staleRetries int64, idleEvictions int64, pskResumptions int64, h2ConnsOpened int64, h2StreamsMuxed int64) PoolSt {
	return PoolSt{Opts: opts, Origins: origins, Leases: leases, Monitored: monitored, Closing: closing, CloseWaiters: closeWaiters, NextH2Id: nextH2Id, Requests: requests, Connects: connects, Reuses: reuses, StaleRetries: staleRetries, IdleEvictions: idleEvictions, PskResumptions: pskResumptions, H2ConnsOpened: h2ConnsOpened, H2StreamsMuxed: h2StreamsMuxed}
}

// Empty per-origin state record.
// local
func emptyOrigin() OriginSt {
	return makeOriginst(nil, 0, nil, nil, 0, nil, "")
}

// True when method is safe for one transparent retry after a 0-byte stale keep-alive EOF/reset.
// local
func idempotentMethodP(method string) bool {
	return (alEqual(method, "GET") ||
		alEqual(method, "HEAD") ||
		alEqual(method, "PUT") ||
		alEqual(method, "DELETE"))
}

// Remaining milliseconds until deadline-ns (0 when expired).
// local
// !caps: !io
func msLeft(deadlineNs int64) int64 {
	rem := alWrap((deadlineNs - net.acrMonotonicNs()))
	if (rem <= 0) {
		return 0
	} else {
		return alWrap(alDiv(alWrap((rem + 999999)), 1000000))
	}
}

// Safe send ignoring full/dead mailboxes on cleanup or cancel paths.
// local
// !caps: (!actors !try)
func safeSend[M any](to_2 AlPid[M], msg M) bool {
	r := xaTry(
		func() bool {
			send(to_2, msg)
			return true
		},
	)
	return (vecp(r) && alEq(alAt(r, 0), alSym("ok")))
}

// Close one IdleConn (plain TCP fd or TLSConnection) cleanly.
// local
// !caps: (!io !try)
func closeIdleConn(c IdleConn) bool {
	__xar_m := c
	if __xar_v, ok := __xar_m.(IdleTcp); ok {
		fd := __xar_v.Fd
		_ = fd
		return net.acrTcpClose(fd)
	}
	if __xar_v, ok := __xar_m.(IdleTls); ok {
		conn := __xar_v.Conn
		_ = conn
		_ = xaTry(
			func() bool {
				return tls.acrTlsClose(conn)
			},
		)
		return true
	}
	panic("non-exhaustive")
}

// Close one H2Client asynchronously so the coordinator never blocks on transport teardown.
// local
// !caps: (!io !actors !try)
func closeH2Async(cli h2.H2client) bool {
	spawn(
		func() any {
			xaTry(
				func() bool {
					return h2.acrH2Close(cli)
				},
			)
			return alSym("closed")
		},
		nil,
	)
	return true
}

// Extract the stable transport handle without relying on an old TLS epoch to close it.
// local
func srcHandle(s hp.Dlsrc) int64 {
	_ = s
	if false {
		return fd
	}
	if false {
		_ = tc
		if false {
			return fd
		}
		panic("non-exhaustive")
	}
	panic("non-exhaustive")
}

// The handle remains safe to close after another path closes the same generation.
// local
func idleHandle(c IdleConn) int64 {
	__xar_m := c
	if __xar_v, ok := __xar_m.(IdleTcp); ok {
		fd := __xar_v.Fd
		_ = fd
		return fd
	}
	if __xar_v, ok := __xar_m.(IdleTls); ok {
		tc := __xar_v.Conn
		_ = tc
		return srcHandle(hp.dltls(tc))
	}
	panic("non-exhaustive")
}

// Expiry timestamp in ns of an IdleConn.
// local
func idleExpires(c IdleConn) int64 {
	__xar_m := c
	if __xar_v, ok := __xar_m.(IdleTcp); ok {
		exp := __xar_v.ExpiresNs
		_ = exp
		return exp
	}
	if __xar_v, ok := __xar_m.(IdleTls); ok {
		exp := __xar_v.ExpiresNs
		_ = exp
		return exp
	}
	panic("non-exhaustive")
}

// Close every IdleConn in xs and return the count closed.
// local
// !caps: (!io !try)
func closeIdleList(xs []IdleConn, acc int64) int64 {
	if (xs == nil) {
		return acc
	} else {
		closeIdleConn(alHead(xs))
		return closeIdleList(alTail(xs), alWrap((acc + 1)))
	}
}

// Partition idle entries into unexpired (kept in order) and expired (closed immediately).
// local
// !caps: (!io !try)
func pruneIdleList(xs []IdleConn, now int64, keep []IdleConn, evicted int64) struct{ Head []IdleConn; Tail int64 } {
	if (xs == nil) {
		return struct{ Head []IdleConn; Tail int64 }{Head: reverse(keep), Tail: evicted}
	} else {
		c := alHead(xs)
		if (idleExpires(c) <= now) {
			closeIdleConn(c)
			return pruneIdleList(alTail(xs), now, keep, alWrap((evicted + 1)))
		} else {
			return pruneIdleList(alTail(xs), now, alCons(c, keep), evicted)
		}
	}
}

// Evict idle H2 slots (in-flight == 0) that are past idle-ns or draining; returns (cons kept evicted).
// local
// !caps: (!io !actors !try)
func pruneH2Slots(slots []H2Slot, now int64, idleNs int64, keep []H2Slot, evicted int64) struct{ Head []H2Slot; Tail int64 } {
	if (slots == nil) {
		return struct{ Head []H2Slot; Tail int64 }{Head: reverse(keep), Tail: evicted}
	} else {
		s := alHead(slots)
		if ((h2slotInFlight(s) == 0) &&
			(alTruthy(h2slotDraining(s)) || (alWrap((h2slotLastUsedNs(s) + idleNs)) <= now))) {
			closeH2Async(h2slotClient(s))
			return pruneH2Slots(alTail(slots), now, idleNs, keep, alWrap((evicted + 1)))
		} else {
			return pruneH2Slots(alTail(slots), now, idleNs, alCons(s, keep), evicted)
		}
	}
}

// No outstanding work can depend on an origin once its leases and waiters are gone.
// local
func originQuiescentP(o OriginSt) bool {
	return ((originstActive(o) == 0) &&
		(originstH2Connecting(o) == 0) &&
		(originstWaiters(o) == nil) &&
		(originstH2Waiters(o) == nil) &&
		alTruthy(h2SlotsIdleP(originstH2Slots(o))))
}

// Do not evict an H2 origin while any multiplexed stream still uses it.
// local
func h2SlotsIdleP(xs []H2Slot) bool {
	return ((xs == nil) || ((h2slotInFlight(alHead(xs)) == 0) && alTruthy(h2SlotsIdleP(alTail(xs)))))
}

// Evict expired connections and tickets, then drop origins with no remaining state.
// local
// !caps: (!io !actors !try)
func pruneAllOrigins(st PoolSt, ks []string, now int64) PoolSt {
	if (ks == nil) {
		return st
	} else {
		k := alHead(ks)
		o := alGet(poolstOrigins(st), k)
		idleNs := alWrap((httppooloptsMaxIdleMs(poolstOpts(st)) * 1000000))
		pr1 := pruneIdleList(originstIdle(o), now, nil, 0)
		pr2 := pruneH2Slots(originstH2Slots(o), now, idleNs, nil, 0)
		ticket := freshTicketOrEmpty(originstTicket(o))
		o1 := originstWithTicket(originstWithH2Slots(originstWithIdle(o, alHead(pr1)), alHead(pr2)), ticket)
		ev := alWrap((alTail(pr1) + alTail(pr2)))
		empty := alAnd(
			(alHead(pr1) == nil),
			func() any {
				return alAnd(
					(alHead(pr2) == nil),
					func() any {
						return alAnd(alEqual(ticket, ""), func() any { return originQuiescentP(o1) })
					},
				)
			},
		)
		origins := poolstOrigins(st)
		st1 := poolstWithIdleEvictions(
			poolstWithOrigins(
				st,
				func() any { if alTruthy(empty) { return alDel(origins, k) }; return alPut(origins, k, o1) }(),
			),
			alWrap((poolstIdleEvictions(st) + ev)),
		)
		return pruneAllOrigins(st1, alTail(ks), now)
	}
}

// Bound retained origin keys, including those holding only idle sockets or TLS tickets.
// local
func maxOrigins() int64 {
	return 256
}

// Evict one quiescent origin under table pressure, even if it still has idle sockets or a fresh ticket.
// local
// !caps: (!io !actors !try)
func evictOrigin(st PoolSt, ks []string) PoolSt {
	if (ks == nil) {
		return st
	} else {
		os := poolstOrigins(st)
		k := alHead(ks)
		o := alGet(os, k)
		if (!alTruthy(originQuiescentP(o))) {
			return evictOrigin(st, alTail(ks))
		} else {
			h1 := closeIdleList(originstIdle(o), 0)
			h2_2 := originstH2Slots(o)
			drainH2SlotsOnClose(h2_2, nil)
			return poolstWithIdleEvictions(
				poolstWithOrigins(st, alDel(os, k)),
				alWrap((poolstIdleEvictions(st) + alWrap((h1 + alLen(h2_2))))),
			)
		}
	}
}

// Earliest idle expiry timestamp across a single H1 idle list.
// local
func minIdleExp(xs []IdleConn, best int64) int64 {
	if (xs == nil) {
		return best
	} else {
		e := idleExpires(alHead(xs))
		return minIdleExp(
			alTail(xs),
			func() any { if ((best == 0) || (e < best)) { return e }; return best }(),
		)
	}
}

// Earliest idle expiry timestamp across idle (in-flight == 0) H2 slots.
// local
func minH2Exp(slots []H2Slot, idleNs int64, best int64) int64 {
	if (slots == nil) {
		return best
	} else {
		s := alHead(slots)
		if (h2slotInFlight(s) == 0) {
			e := alWrap((h2slotLastUsedNs(s) + idleNs))
			return minH2Exp(
				alTail(slots),
				idleNs,
				func() any { if ((best == 0) || (e < best)) { return e }; return best }(),
			)
		} else {
			return minH2Exp(alTail(slots), idleNs, best)
		}
	}
}

// Earliest idle expiry timestamp across all origins (0 when no idle connections exist).
// local
func nextEvictNs(origins map[string]OriginSt, ks []string, idleNs int64, best int64) int64 {
	if (ks == nil) {
		return best
	} else {
		o := origins[alHead(ks)]
		b1 := minIdleExp(originstIdle(o), best)
		b2 := minH2Exp(originstH2Slots(o), idleNs, b1)
		return nextEvictNs(origins, alTail(ks), idleNs, b2)
	}
}

// Remove a waiter matching both reply-to pid and tok from a waiter queue.
// local
func dropWaiter(ws []struct{ Head AlPid[PoolReply]; Tail int64 }, who AlPid[PoolReply], tok int64, acc []struct{ Head AlPid[PoolReply]; Tail int64 }) []struct{ Head AlPid[PoolReply]; Tail int64 } {
	if (ws == nil) {
		return reverse(acc)
	} else if (alEqual(alHead(alHead(ws)), who) && (alTail(alHead(ws)) == tok)) {
		return dropWaiter(alTail(ws), who, tok, acc)
	} else {
		return dropWaiter(alTail(ws), who, tok, alCons(alHead(ws), acc))
	}
}

// Remove every waiter belonging to exited actor who from a waiter queue.
// local
func dropWaitersOf(ws []struct{ Head AlPid[PoolReply]; Tail int64 }, who AlPid[PoolReply], acc []struct{ Head AlPid[PoolReply]; Tail int64 }) []struct{ Head AlPid[PoolReply]; Tail int64 } {
	if (ws == nil) {
		return reverse(acc)
	} else if alEqual(alHead(alHead(ws)), who) {
		return dropWaitersOf(alTail(ws), who, acc)
	} else {
		return dropWaitersOf(alTail(ws), who, alCons(alHead(ws), acc))
	}
}

// Reply CheckoutDenied to every waiting actor in ws.
// local
// !caps: (!actors !try)
func failWaiters(ws []struct{ Head AlPid[PoolReply]; Tail int64 }, reason string) bool {
	if (ws == nil) {
		return true
	} else {
		safeSend(alHead(alHead(ws)), CheckoutDenied{Tok: alTail(alHead(ws)), Reason: reason})
		return failWaiters(alTail(ws), reason)
	}
}

// Reply PoolAck to every pending PoolClose caller.
// local
// !caps: (!actors !try)
func ackCloseWaiters(ws []struct{ Head AlPid[PoolReply]; Tail int64 }, ok bool) bool {
	if (ws == nil) {
		return true
	} else {
		safeSend(alHead(alHead(ws)), PoolAck{Tok: alTail(alHead(ws)), Ok: ok})
		return ackCloseWaiters(alTail(ws), ok)
	}
}

// Close idle H2 slots immediately and mark busy H2 slots as draining during PoolClose.
// local
// !caps: (!io !actors !try)
func drainH2SlotsOnClose(slots []H2Slot, keep []H2Slot) []H2Slot {
	if (slots == nil) {
		return reverse(keep)
	} else {
		s := alHead(slots)
		if (h2slotInFlight(s) == 0) {
			closeH2Async(h2slotClient(s))
			return drainH2SlotsOnClose(alTail(slots), keep)
		} else {
			return drainH2SlotsOnClose(alTail(slots), alCons(h2slotWithDraining(s, true), keep))
		}
	}
}

// Begin graceful close across all origins: close idle conns/H2 slots, mark busy H2 draining, fail waiters.
// local
// !caps: (!io !actors !try)
func beginCloseOrigins(origins map[string]OriginSt, ks []string) map[string]OriginSt {
	if (ks == nil) {
		return origins
	} else {
		k := alHead(ks)
		o := origins[k]
		closeIdleList(originstIdle(o), 0)
		failWaiters(originstWaiters(o), "pool closed")
		failWaiters(originstH2Waiters(o), "pool closed")
		remH2 := drainH2SlotsOnClose(originstH2Slots(o), nil)
		o1 := originstWithH2Waiters(
			originstWithH2Slots(originstWithWaiters(originstWithIdle(o, nil), nil), remH2),
			nil,
		)
		return beginCloseOrigins(alPut(origins, k, o1), alTail(ks))
	}
}

// True when zero in-flight H1 requests, zero H2 connects, and zero busy H2 slots remain across all origins.
// local
func originsDrainedP(origins map[string]OriginSt, ks []string) bool {
	if (ks == nil) {
		return true
	} else {
		o := origins[alHead(ks)]
		if ((originstActive(o) > 0) || (originstH2Connecting(o) > 0) || (!(originstH2Slots(o) == nil))) {
			return nil
		} else {
			return originsDrainedP(origins, alTail(ks))
		}
	}
}

// Record a holder's active lease, monitoring each caller PID at most once until its 'down arrives.
// local
// !caps: !actors
func trackLease(st PoolSt, holder AlPid[PoolReply], tok int64, lease PoolLease) PoolSt {
	ls := poolstLeases(st)
	hm := alMapGetOr(ls, holder, nil)
	mon := poolstMonitored(st)
	st0 := func() any {
		if alHas(mon, holder) {
			return st
		} else {
			monitor(holder)
			return poolstWithMonitored(st, alPut(mon, holder, true))
		}
	}()
	return poolstWithLeases(
		st0,
		alPut(ls, holder, alPut(func() any { if (hm == nil) { return map[any]any{} }; return hm }(), tok, lease)),
	)
}

// Look up the lease before accepting a socket from a fresh connector or releasing a handle.
// local
func holderLease(st PoolSt, holder AlPid[PoolReply], tok int64) *PoolLease {
	hm := alMapGetOr(poolstLeases(st), holder, nil)
	if (hm == nil) {
		return nil
	} else {
		return alNarrow[*PoolLease](alMapGetOr(hm, tok, nil))
	}
}

// Remove a holder's lease for tok; returns (cons updated-st found-bool).
// local
func untrackLease(st PoolSt, holder AlPid[PoolReply], tok int64) struct{ Head PoolSt; Tail bool } {
	ls := poolstLeases(st)
	hm := alMapGetOr(ls, holder, nil)
	if ((hm == nil) || (!(alHas(hm, tok)))) {
		return struct{ Head PoolSt; Tail bool }{Head: st, Tail: nil}
	} else {
		hm1 := alDel(hm, tok)
		ls1 := func() any { if (alLen(hm1) == 0) { return alDel(ls, holder) }; return alPut(ls, holder, hm1) }()
		return struct{ Head PoolSt; Tail bool }{Head: poolstWithLeases(st, ls1), Tail: true}
	}
}

// Aggregate idle/active/ticket counts across origins for http-pool-stats.
// local
func sumOriginCounts(origins map[string]OriginSt, ks []string, idleC int64, actC int64, tktC int64) []any {
	if (ks == nil) {
		return []any{idleC, actC, tktC}
	} else {
		o := origins[alHead(ks)]
		ic := alWrap((idleC + alLen(originstIdle(o))))
		ac := alWrap((actC + alWrap((originstActive(o) + alLen(originstH2Slots(o))))))
		tc := func() any { if (alLen(originstTicket(o)) > 0) { return alWrap((tktC + 1)) }; return tktC }()
		return sumOriginCounts(origins, alTail(ks), ic, ac, tc)
	}
}

// Build an HttpPoolStats snapshot from current coordinator state.
// local
func buildStats(st PoolSt) HttpPoolStats {
	c := sumOriginCounts(poolstOrigins(st), mapKeys(poolstOrigins(st)), 0, 0, 0)
	return makeHttppoolstats(
		poolstRequests(st),
		poolstConnects(st),
		poolstReuses(st),
		poolstStaleRetries(st),
		poolstIdleEvictions(st),
		poolstPskResumptions(st),
		alAt(c, 2),
		poolstH2ConnsOpened(st),
		poolstH2StreamsMuxed(st),
		alAt(c, 0),
		alAt(c, 1),
	)
}

// Count non-draining H2 slots for an origin.
// local
func h2LiveSlotCount(slots []H2Slot, acc int64) int64 {
	if (slots == nil) {
		return acc
	} else {
		return h2LiveSlotCount(
			alTail(slots),
			func() any { if alTruthy(h2slotDraining(alHead(slots))) { return acc }; return alWrap((acc + 1)) }(),
		)
	}
}

// Find the first non-draining H2Slot with in-flight < max-streams, returning (cons matched updated-slots).
// local
func h2AcquireSlot(slots []H2Slot, maxS int64, now int64, acc []H2Slot) struct{ Head *H2Slot; Tail []H2Slot } {
	if (slots == nil) {
		return struct{ Head *H2Slot; Tail []H2Slot }{Head: nil, Tail: reverse(acc)}
	} else {
		s := alHead(slots)
		if ((!alTruthy(h2slotDraining(s))) && (h2slotInFlight(s) < maxS)) {
			s1 := h2slotWithLastUsedNs(h2slotWithInFlight(s, alWrap((h2slotInFlight(s) + 1))), now)
			return struct{ Head *H2Slot; Tail []H2Slot }{Head: s1, Tail: append(reverse(acc), alCons(s1, alTail(slots)))}
		} else {
			return h2AcquireSlot(alTail(slots), maxS, now, alCons(s, acc))
		}
	}
}

// Transfer a checked-out connection without dropping the coordinator's closeable reference.
// local
// !caps: (!actors !try)
func grantH1(st PoolSt, origin string, holder AlPid[PoolReply], tok int64, c *IdleConn, ticket string) struct{ Head PoolSt; Tail bool } {
	next := trackLease(
		st,
		holder,
		tok,
		LeaseH1{Origin: origin, Handle: func() any { if (c == nil) { return nil }; return idleHandle(c) }()},
	)
	ok := alAnd(
		__acr_rt_pid_alive(holder),
		func() any {
			return func() any {
				__xar_m := c
				if __xar_v, ok := __xar_m.(IdleTcp); ok {
					fd := __xar_v.Fd
					_ = fd
					return safeSend(holder, CheckoutTcp{Tok: tok, Fd: fd})
				}
				if __xar_v, ok := __xar_m.(IdleTls); ok {
					tc := __xar_v.Conn
					_ = tc
					return safeSend(holder, CheckoutTls{Tok: tok, Conn: tc, Ticket: ticket})
				}
				return safeSend(holder, CheckoutFresh{Tok: tok, Ticket: ticket})
			}()
		},
	)
	return struct{ Head PoolSt; Tail bool }{Head: next, Tail: ok}
}

// Abandon an undelivered grant; close the handle before freeing the slot.
// local
// !caps: (!io !actors !try)
func abandonH1(st PoolSt, origin string, holder AlPid[PoolReply], tok int64, handle *int64) PoolSt {
	if (handle == nil) {
		_ = nil
	} else {
		net.acrTcpClose(handle)
	}
	return releaseH1Core(alHead(untrackLease(st, holder, tok)), origin, nil)
}

// Handle an HTTP/1.1 or HTTPS checkout request for origin.
// local
// !caps: (!io !actors !try)
func coordCheckoutH1(st PoolSt, origin string, replyTo AlPid[PoolReply], tok int64, now int64) PoolSt {
	if alTruthy(poolstClosing(st)) {
		safeSend(replyTo, CheckoutDenied{Tok: tok, Reason: "pool closed"})
		return st
	} else {
		o0 := alMapGetOr(poolstOrigins(st), origin, emptyOrigin())
		pr := pruneIdleList(originstIdle(o0), now, nil, 0)
		o := originstWithIdle(o0, alHead(pr))
		st0 := poolstWithIdleEvictions(
			poolstWithRequests(st, alWrap((poolstRequests(st) + 1))),
			alWrap((poolstIdleEvictions(st) + alTail(pr))),
		)
		idle := originstIdle(o)
		maxC := httppooloptsMaxConnsPerOrigin(poolstOpts(st0))
		if (!(idle == nil)) {
			c := alHead(idle)
			o1 := originstWithActive(originstWithIdle(o, alTail(idle)), alWrap((originstActive(o) + 1)))
			st1 := poolstWithReuses(
				poolstWithOrigins(st0, alPut(poolstOrigins(st0), origin, o1)),
				alWrap((poolstReuses(st0) + 1)),
			)
			g := grantH1(st1, origin, replyTo, tok, c, originstTicket(o))
			if alTruthy(alTail(g)) {
				return alHead(g)
			} else {
				return abandonH1(alHead(g), origin, replyTo, tok, idleHandle(c))
			}
		} else if (originstActive(o) < maxC) {
			o1 := originstWithActive(o, alWrap((originstActive(o) + 1)))
			st1 := poolstWithOrigins(st0, alPut(poolstOrigins(st0), origin, o1))
			g := grantH1(st1, origin, replyTo, tok, nil, originstTicket(o))
			if alTruthy(alTail(g)) {
				return alHead(g)
			} else {
				return abandonH1(alHead(g), origin, replyTo, tok, nil)
			}
		} else if alTruthy(__acr_rt_pid_alive(replyTo)) {
			o1 := originstWithWaiters(o, append(originstWaiters(o), []any{alCons(replyTo, tok)}))
			return poolstWithOrigins(st0, alPut(poolstOrigins(st0), origin, o1))
		} else {
			return st0
		}
	}
}

// Handle an H2 (h2c or h2 over TLS) checkout request for origin, sharing non-draining slots up to max-streams.
// local
// !caps: (!actors !try)
func coordCheckoutH2(st PoolSt, origin string, replyTo AlPid[PoolReply], tok int64, now int64) PoolSt {
	if alTruthy(poolstClosing(st)) {
		safeSend(replyTo, CheckoutDenied{Tok: tok, Reason: "pool closed"})
		return st
	} else {
		o := alMapGetOr(poolstOrigins(st), origin, emptyOrigin())
		st0 := poolstWithRequests(st, alWrap((poolstRequests(st) + 1)))
		maxC := httppooloptsMaxConnsPerOrigin(poolstOpts(st0))
		maxS := httppooloptsMaxConcurrentStreams(poolstOpts(st0))
		liveCnt := h2LiveSlotCount(originstH2Slots(o), 0)
		acq := h2AcquireSlot(originstH2Slots(o), maxS, now, nil)
		slot := alHead(acq)
		if (!alTruthy(__acr_rt_pid_alive(replyTo))) {
			return st0
		} else if (!(slot == nil)) {
			if alTruthy(safeSend(
				replyTo,
				CheckoutH2Use{Tok: tok, SlotId: h2slotId(slot), Client: h2slotClient(slot), Reused: true},
			)) {
				return trackLease(
					poolstWithH2StreamsMuxed(
						poolstWithReuses(
							poolstWithOrigins(st0, alPut(poolstOrigins(st0), origin, originstWithH2Slots(o, alTail(acq)))),
							alWrap((poolstReuses(st0) + 1)),
						),
						alWrap((poolstH2StreamsMuxed(st0) + 1)),
					),
					replyTo,
					tok,
					LeaseH2Stream{Origin: origin, SlotId: h2slotId(slot)},
				)
			} else {
				return st0
			}
		} else if ((liveCnt == 0) && (originstH2Connecting(o) > 0)) {
			o1 := originstWithH2Waiters(o, append(originstH2Waiters(o), []any{alCons(replyTo, tok)}))
			return poolstWithOrigins(st0, alPut(poolstOrigins(st0), origin, o1))
		} else if (alWrap((liveCnt + originstH2Connecting(o))) < maxC) {
			if alTruthy(safeSend(replyTo, CheckoutH2Connect{Tok: tok, Ticket: originstTicket(o)})) {
				o1 := originstWithH2Connecting(o, alWrap((originstH2Connecting(o) + 1)))
				return trackLease(
					poolstWithOrigins(st0, alPut(poolstOrigins(st0), origin, o1)),
					replyTo,
					tok,
					LeaseH2Conn{Origin: origin},
				)
			} else {
				return st0
			}
		} else {
			o1 := originstWithH2Waiters(o, append(originstH2Waiters(o), []any{alCons(replyTo, tok)}))
			return poolstWithOrigins(st0, alPut(poolstOrigins(st0), origin, o1))
		}
	}
}

// Dispatch waiting H2 actors onto available non-draining slots or allow one to open a fresh H2 connection.
// local
// !caps: (!actors !try)
func h2WakeWaiters(st PoolSt, origin string, o OriginSt, now int64) PoolSt {
	ws := originstH2Waiters(o)
	if ((ws == nil) || alTruthy(poolstClosing(st))) {
		return poolstWithOrigins(st, alPut(poolstOrigins(st), origin, o))
	} else {
		w := alHead(ws)
		maxS := httppooloptsMaxConcurrentStreams(poolstOpts(st))
		maxC := httppooloptsMaxConnsPerOrigin(poolstOpts(st))
		liveCnt := h2LiveSlotCount(originstH2Slots(o), 0)
		acq := h2AcquireSlot(originstH2Slots(o), maxS, now, nil)
		slot := alHead(acq)
		if (!alTruthy(__acr_rt_pid_alive(alHead(w)))) {
			return h2WakeWaiters(st, origin, originstWithH2Waiters(o, alTail(ws)), now)
		} else if (!(slot == nil)) {
			if alTruthy(safeSend(
				alHead(w),
				CheckoutH2Use{Tok: alTail(w), SlotId: h2slotId(slot), Client: h2slotClient(slot), Reused: true},
			)) {
				o1 := originstWithH2Waiters(originstWithH2Slots(o, alTail(acq)), alTail(ws))
				st1 := trackLease(
					poolstWithH2StreamsMuxed(
						poolstWithReuses(st, alWrap((poolstReuses(st) + 1))),
						alWrap((poolstH2StreamsMuxed(st) + 1)),
					),
					alHead(w),
					alTail(w),
					LeaseH2Stream{Origin: origin, SlotId: h2slotId(slot)},
				)
				return h2WakeWaiters(st1, origin, o1, now)
			} else {
				return h2WakeWaiters(st, origin, originstWithH2Waiters(o, alTail(ws)), now)
			}
		} else if ((originstH2Connecting(o) == 0) && (liveCnt < maxC)) {
			if alTruthy(safeSend(alHead(w), CheckoutH2Connect{Tok: alTail(w), Ticket: originstTicket(o)})) {
				o1 := originstWithH2Connecting(originstWithH2Waiters(o, alTail(ws)), 1)
				return trackLease(
					poolstWithOrigins(st, alPut(poolstOrigins(st), origin, o1)),
					alHead(w),
					alTail(w),
					LeaseH2Conn{Origin: origin},
				)
			} else {
				return h2WakeWaiters(st, origin, originstWithH2Waiters(o, alTail(ws)), now)
			}
		} else {
			return poolstWithOrigins(st, alPut(poolstOrigins(st), origin, o))
		}
	}
}

// Release one H1 slot on origin (handing conn directly to next waiter, pooling, or closing if pool closing).
// local
// !caps: (!io !actors !try)
func releaseH1Core(st PoolSt, origin string, conn *IdleConn) PoolSt {
	o1 := alMapGetOr(poolstOrigins(st), origin, emptyOrigin())
	ws := originstWaiters(o1)
	if alTruthy(poolstClosing(st)) {
		if (!(conn == nil)) {
			closeIdleConn(conn)
		}
		act := func() any { if (originstActive(o1) > 0) { return alWrap((originstActive(o1) - 1)) }; return 0 }()
		o2 := originstWithActive(o1, act)
		return poolstWithOrigins(st, alPut(poolstOrigins(st), origin, o2))
	} else if (!(ws == nil)) {
		w := alHead(ws)
		o2 := originstWithWaiters(o1, alTail(ws))
		st1 := poolstWithOrigins(st, alPut(poolstOrigins(st), origin, o2))
		st2 := func() any { if (conn == nil) { return st1 }; return poolstWithReuses(st1, alWrap((poolstReuses(st1) + 1))) }()
		g := grantH1(st2, origin, alHead(w), alTail(w), conn, originstTicket(o2))
		if alTruthy(alTail(g)) {
			return alHead(g)
		} else {
			if (conn == nil) {
				_ = nil
			} else {
				net.acrTcpClose(idleHandle(conn))
			}
			return releaseH1Core(alHead(untrackLease(alHead(g), alHead(w), alTail(w))), origin, nil)
		}
	} else {
		act := func() any { if (originstActive(o1) > 0) { return alWrap((originstActive(o1) - 1)) }; return 0 }()
		idle1 := func() any { if (conn == nil) { return originstIdle(o1) }; return alCons(conn, originstIdle(o1)) }()
		o2 := originstWithActive(originstWithIdle(o1, idle1), act)
		return poolstWithOrigins(st, alPut(poolstOrigins(st), origin, o2))
	}
}

// Handle PoolReleaseH1: untrack holder lease, update stats/ticket, and return/close conn.
// local
// !caps: (!io !actors !try)
func coordReleaseH1(st PoolSt, origin string, conn *IdleConn, connected bool, resumed bool, staleRetry bool, ticket string, holder AlPid[PoolReply], tok int64) PoolSt {
	lease := holderLease(st, holder, tok)
	st0 := alHead(untrackLease(st, holder, tok))
	if (lease == nil) {
		if (!(conn == nil)) {
			closeIdleConn(conn)
		}
		return st0
	} else {
		o0 := alMapGetOr(poolstOrigins(st0), origin, emptyOrigin())
		o1 := func() any { if (alLen(ticket) > 0) { return originstWithTicket(o0, ticket) }; return o0 }()
		st1 := poolstWithPskResumptions(
			poolstWithStaleRetries(
				poolstWithConnects(
					poolstWithOrigins(st0, alPut(poolstOrigins(st0), origin, o1)),
					func() any { if alTruthy(connected) { return alWrap((poolstConnects(st0) + 1)) }; return poolstConnects(st0) }(),
				),
				func() any { if alTruthy(staleRetry) { return alWrap((poolstStaleRetries(st0) + 1)) }; return poolstStaleRetries(st0) }(),
			),
			func() any { if alTruthy(resumed) { return alWrap((poolstPskResumptions(st0) + 1)) }; return poolstPskResumptions(st0) }(),
		)
		{
			__xar_m := lease
			if func() bool { _, ok := __xar_m.(LeaseH1); return ok }() {
				fd := __xar_m.(LeaseH1).Handle
				_ = fd
				if ((conn == nil) && (!(fd == nil))) {
					net.acrTcpClose(fd)
				}
			} else {
				_ = nil
			}
		}
		return releaseH1Core(st1, origin, conn)
	}
}

// Accept a worker's fresh socket only while the borrower still holds its slot. Register before replying.
// local
// !caps: (!io !actors !try)
func coordH1Opened(st PoolSt, holder AlPid[PoolReply], tok int64, src *hp.Dlsrc) PoolSt {
	fd := func() any { if (src == nil) { return nil }; return srcHandle(src) }()
	__xar_m := holderLease(st, holder, tok)
	if __xar_v, ok := __xar_m.(LeaseH1); ok {
		origin := __xar_v.Origin
		_ = origin
		prev := __xar_v.Handle
		_ = prev
		if (prev == nil) {
			_ = nil
		} else {
			net.acrTcpClose(prev)
		}
		next := trackLease(st, holder, tok, LeaseH1{Origin: origin, Handle: fd})
		if (alTruthy(__acr_rt_pid_alive(holder)) &&
			alTruthy(safeSend(holder, H1Opened{Tok: tok, Conn: src}))) {
			return next
		} else {
			return abandonH1(next, origin, holder, tok, fd)
		}
	}
	if (fd == nil) {
		_ = nil
	} else {
		net.acrTcpClose(fd)
	}
	return st
}

// Register a newly connected H2Client (or nil on failure) and wake queued H2 waiters.
// local
// !caps: (!io !actors !try)
func coordH2Register(st PoolSt, origin string, client *h2.H2client, resumed bool, ticket string, replyTo AlPid[PoolReply], connTok int64, regTok int64, now int64) PoolSt {
	ur := untrackLease(st, replyTo, connTok)
	st0 := alHead(ur)
	hadLease := alTail(ur)
	if ((!alTruthy(hadLease)) || alTruthy(poolstClosing(st0))) {
		o0 := alMapGetOr(poolstOrigins(st0), origin, emptyOrigin())
		o1 := func() any {
			if alTruthy(hadLease) {
				return originstWithH2Connecting(
					o0,
					func() any { if (originstH2Connecting(o0) > 0) { return alWrap((originstH2Connecting(o0) - 1)) }; return 0 }(),
				)
			} else {
				return o0
			}
		}()
		if (!(client == nil)) {
			closeH2Async(client)
		}
		safeSend(replyTo, CheckoutDenied{Tok: regTok, Reason: "pool closed"})
		if alTruthy(hadLease) {
			return poolstWithOrigins(st0, alPut(poolstOrigins(st0), origin, o1))
		} else {
			return st0
		}
	} else {
		o0 := alMapGetOr(poolstOrigins(st0), origin, emptyOrigin())
		o1 := originstWithH2Connecting(
			func() any { if (alLen(ticket) > 0) { return originstWithTicket(o0, ticket) }; return o0 }(),
			func() any { if (originstH2Connecting(o0) > 0) { return alWrap((originstH2Connecting(o0) - 1)) }; return 0 }(),
		)
		if (client == nil) {
			safeSend(replyTo, CheckoutDenied{Tok: regTok, Reason: "h2 connect failed"})
			return h2WakeWaiters(st0, origin, o1, now)
		} else {
			sid := poolstNextH2Id(st0)
			delivered := alAnd(
				__acr_rt_pid_alive(replyTo),
				func() any {
					return safeSend(replyTo, CheckoutH2Use{Tok: regTok, SlotId: sid, Client: client, Reused: nil})
				},
			)
			slot := makeH2slot(
				sid,
				client,
				func() any { if alTruthy(delivered) { return 1 }; return 0 }(),
				now,
				nil,
			)
			o2 := originstWithH2Slots(o1, alCons(slot, originstH2Slots(o1)))
			stBase := poolstWithH2ConnsOpened(
				poolstWithPskResumptions(
					poolstWithConnects(
						poolstWithNextH2Id(st0, alWrap((sid + 1))),
						alWrap((poolstConnects(st0) + 1)),
					),
					func() any { if alTruthy(resumed) { return alWrap((poolstPskResumptions(st0) + 1)) }; return poolstPskResumptions(st0) }(),
				),
				alWrap((poolstH2ConnsOpened(st0) + 1)),
			)
			st1 := func() any {
				if alTruthy(delivered) {
					return trackLease(
						poolstWithH2StreamsMuxed(stBase, alWrap((poolstH2StreamsMuxed(stBase) + 1))),
						replyTo,
						regTok,
						LeaseH2Stream{Origin: origin, SlotId: sid},
					)
				} else {
					return stBase
				}
			}()
			return h2WakeWaiters(st1, origin, o2, now)
		}
	}
}

// Update, drain, or evict an H2Slot when one multiplexed stream finishes.
// health is 'ok (healthy), 'drain (GOAWAY: no new checkouts, close once in-flight == 0), or 'dead (close now).
// local
func h2ReleaseSlot(slots []H2Slot, slotId int64, health AlSym, closing bool, now int64, acc []H2Slot) struct{ Head *h2.H2client; Tail []H2Slot } {
	if (slots == nil) {
		return struct{ Head *h2.H2client; Tail []H2Slot }{Head: nil, Tail: reverse(acc)}
	} else {
		s := alHead(slots)
		if (!(h2slotId(s) == slotId)) {
			return h2ReleaseSlot(alTail(slots), slotId, health, closing, now, alCons(s, acc))
		} else if alEq(health, alSym("dead")) {
			return struct{ Head *h2.H2client; Tail []H2Slot }{Head: h2slotClient(s), Tail: append(reverse(acc), alTail(slots))}
		} else {
			inf := func() any { if (h2slotInFlight(s) > 0) { return alWrap((h2slotInFlight(s) - 1)) }; return 0 }()
			dr := alOr(
				closing,
				func() any {
					return alOr(alEq(health, alSym("drain")), func() any { return h2slotDraining(s) })
				},
			)
			if (alTruthy(dr) && (inf == 0)) {
				return struct{ Head *h2.H2client; Tail []H2Slot }{Head: h2slotClient(s), Tail: append(reverse(acc), alTail(slots))}
			} else {
				s1 := h2slotWithDraining(h2slotWithLastUsedNs(h2slotWithInFlight(s, inf), now), dr)
				return struct{ Head *h2.H2client; Tail []H2Slot }{Head: nil, Tail: append(reverse(acc), alCons(s1, alTail(slots)))}
			}
		}
	}
}

// Release one H2 slot stream lease without untrack (shared by PoolH2Done and holder crash reclamation).
// local
// !caps: (!io !actors !try)
func releaseH2Core(st PoolSt, origin string, slotId int64, health AlSym, now int64) PoolSt {
	o := alMapGetOr(poolstOrigins(st), origin, emptyOrigin())
	res_2 := h2ReleaseSlot(originstH2Slots(o), slotId, health, poolstClosing(st), now, nil)
	deadCli := alHead(res_2)
	o1 := originstWithH2Slots(o, alTail(res_2))
	if (!(deadCli == nil)) {
		closeH2Async(deadCli)
	}
	return h2WakeWaiters(st, origin, o1, now)
}

// Handle completion of one H2 multiplexed stream, supporting graceful GOAWAY drain and fatal eviction.
// local
// !caps: (!io !actors !try)
func coordH2Done(st PoolSt, origin string, slotId int64, health AlSym, staleRetry bool, holder AlPid[PoolReply], tok int64, now int64) PoolSt {
	ur := untrackLease(st, holder, tok)
	st0 := alHead(ur)
	if (!alTruthy(alTail(ur))) {
		return st0
	} else {
		st1 := func() any { if alTruthy(staleRetry) { return poolstWithStaleRetries(st0, alWrap((poolstStaleRetries(st0) + 1))) }; return st0 }()
		return releaseH2Core(st1, origin, slotId, health, now)
	}
}

// Cancel a timed-out checkout waiter from origin's queue and send PoolCancelAck so the caller can drain races.
// local
// !caps: (!actors !try)
func coordCancelWait(st PoolSt, origin string, h2P bool, who AlPid[PoolReply], tok int64) PoolSt {
	st1 := func() any {
		if (!(alHas(poolstOrigins(st), origin))) {
			return st
		} else {
			o := alGet(poolstOrigins(st), origin)
			o1 := func() any { if alTruthy(h2P) { return originstWithH2Waiters(o, dropWaiter(originstH2Waiters(o), who, tok, nil)) }; return originstWithWaiters(o, dropWaiter(originstWaiters(o), who, tok, nil)) }()
			return poolstWithOrigins(st, alPut(poolstOrigins(st), origin, o1))
		}
	}()
	safeSend(who, PoolCancelAck{Tok: tok})
	return st1
}

// Remove exited actor who from all origin waiter queues.
// local
func purgeWaitersAll(origins map[string]OriginSt, ks []string, who AlPid[PoolReply]) map[string]OriginSt {
	if (ks == nil) {
		return origins
	} else {
		k := alHead(ks)
		o := origins[k]
		o1 := originstWithH2Waiters(
			originstWithWaiters(o, dropWaitersOf(originstWaiters(o), who, nil)),
			dropWaitersOf(originstH2Waiters(o), who, nil),
		)
		return purgeWaitersAll(alPut(origins, k, o1), alTail(ks), who)
	}
}

// Reclaim every active lease held by a crashed/killed caller actor.
// local
// !caps: (!io !actors !try)
func reclaimLeasesLoop(st PoolSt, hm map[int64]PoolLease, ks []int64, now int64) PoolSt {
	if (ks == nil) {
		return st
	} else {
		st1 := func() any {
			__xar_m := hm[alHead(ks)]
			if __xar_v, ok := __xar_m.(LeaseH1); ok {
				origin := __xar_v.Origin
				_ = origin
				fd := __xar_v.Handle
				_ = fd
				if (fd == nil) {
					_ = nil
				} else {
					net.acrTcpClose(fd)
				}
				return releaseH1Core(st, origin, nil)
			}
			if __xar_v, ok := __xar_m.(LeaseH2Conn); ok {
				origin := __xar_v.Origin
				_ = origin
				o0 := alMapGetOr(poolstOrigins(st), origin, emptyOrigin())
				o1 := originstWithH2Connecting(
					o0,
					func() any { if (originstH2Connecting(o0) > 0) { return alWrap((originstH2Connecting(o0) - 1)) }; return 0 }(),
				)
				return h2WakeWaiters(st, origin, o1, now)
			}
			if __xar_v, ok := __xar_m.(LeaseH2Stream); ok {
				origin := __xar_v.Origin
				_ = origin
				sid := __xar_v.SlotId
				_ = sid
				return releaseH2Core(st, origin, sid, alSym("ok"), now)
			}
			return nil
		}()
		return reclaimLeasesLoop(st1, hm, alTail(ks), now)
	}
}

// Handle 'down for a monitored checkout holder, clearing its monitor entry, reclaiming slots, and purging waiters.
// local
// !caps: (!io !actors !try)
func coordHolderDown(st PoolSt, who AlPid[PoolReply], now int64) PoolSt {
	ls := poolstLeases(st)
	hm := alMapGetOr(ls, who, nil)
	mon := poolstMonitored(st)
	mon1 := func() any { if alHas(mon, who) { return alDel(mon, who) }; return mon }()
	origins1 := purgeWaitersAll(poolstOrigins(st), mapKeys(poolstOrigins(st)), who)
	st0 := poolstWithMonitored(
		poolstWithOrigins(
			poolstWithLeases(st, func() any { if (hm == nil) { return ls }; return alDel(ls, who) }()),
			origins1,
		),
		mon1,
	)
	if (hm == nil) {
		return st0
	} else {
		return reclaimLeasesLoop(st0, hm, mapKeys(hm), now)
	}
}

// Handle PoolClose: close idle connections immediately, drain in-flight requests, and record close waiter.
// local
// !caps: (!io !actors !try)
func coordBeginClose(st PoolSt, replyTo AlPid[PoolReply], tok int64) PoolSt {
	origins1 := beginCloseOrigins(poolstOrigins(st), mapKeys(poolstOrigins(st)))
	st1 := poolstWithCloseWaiters(
		poolstWithClosing(poolstWithOrigins(st, origins1), true),
		alCons(alCons(replyTo, tok), poolstCloseWaiters(st)),
	)
	return st1
}

// Admit existing keys, or make room for a new key within the global cap without disturbing in-flight work.
// local
// !caps: (!io !actors !try)
func coordCheckout(st PoolSt, origin string, h2P bool, holder AlPid[PoolReply], tok int64) PoolSt {
	os := poolstOrigins(st)
	full := ((!(alHas(os, origin))) && (alLen(os) >= maxOrigins()))
	s := func() any { if (alTruthy(full) && (!alTruthy(poolstClosing(st)))) { return evictOrigin(st, mapKeys(os)) }; return st }()
	if alTruthy(poolstClosing(s)) {
		safeSend(holder, CheckoutDenied{Tok: tok, Reason: "pool closed"})
		return s
	} else if (alTruthy(full) && (alLen(poolstOrigins(s)) >= maxOrigins())) {
		safeSend(holder, CheckoutDenied{Tok: tok, Reason: "origin capacity"})
		return s
	} else if alTruthy(h2P) {
		return coordCheckoutH2(s, origin, holder, tok, net.acrMonotonicNs())
	} else {
		return coordCheckoutH1(s, origin, holder, tok, net.acrMonotonicNs())
	}
}

// Pool coordinator actor loop with automatic idle TTL eviction, holder crash reclamation, and drain-on-close.
// local
// !caps: (!io !actors !try)
func poolCoordLoop(st PoolSt) AlSym {
	if (alTruthy(poolstClosing(st)) &&
		alTruthy(originsDrainedP(poolstOrigins(st), mapKeys(poolstOrigins(st))))) {
		ackCloseWaiters(poolstCloseWaiters(st), true)
		return alSym("closed")
	} else {
		now := net.acrMonotonicNs()
		idleNs := alWrap((httppooloptsMaxIdleMs(poolstOpts(st)) * 1000000))
		st0 := func() any { if alTruthy(poolstClosing(st)) { return st }; return pruneAllOrigins(st, mapKeys(poolstOrigins(st)), now) }()
		nxt := func() any { if alTruthy(poolstClosing(st0)) { return 0 }; return nextEvictNs(poolstOrigins(st0), mapKeys(poolstOrigins(st0)), idleNs, 0) }()
		waitMs := func() any {
			if (nxt == 0) {
				return 60000
			} else {
				diff := alWrap((nxt - now))
				return clampPos(alWrap((alWrap(alDiv(diff, 1000000)) + 1)), 1, 1, 60000)
			}
		}()
		__xar_msg := alRecvTimeout(waitMs) // recv-match
		if __xar_msg == nil {
			return poolCoordLoop(st0)
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(PoolCheckout); ok {
				origin := __xar_v.Origin
				_ = origin
				h2P := __xar_v.H2P
				_ = h2P
				replyTo := __xar_v.ReplyTo
				_ = replyTo
				tok := __xar_v.Tok
				_ = tok
				return poolCoordLoop(coordCheckout(st0, origin, h2P, replyTo, tok))
			}
			if __xar_v, ok := __xar_m.(PoolH1Opened); ok {
				holder := __xar_v.Holder
				_ = holder
				tok := __xar_v.Tok
				_ = tok
				src := __xar_v.Conn
				_ = src
				return poolCoordLoop(coordH1Opened(st0, holder, tok, src))
			}
			if __xar_v, ok := __xar_m.(PoolWaitCancel); ok {
				origin := __xar_v.Origin
				_ = origin
				h2P := __xar_v.H2P
				_ = h2P
				who := __xar_v.ReplyTo
				_ = who
				tok := __xar_v.Tok
				_ = tok
				return poolCoordLoop(coordCancelWait(st0, origin, h2P, who, tok))
			}
			if __xar_v, ok := __xar_m.(PoolReleaseH1); ok {
				origin := __xar_v.Origin
				_ = origin
				conn := __xar_v.Conn
				_ = conn
				connected := __xar_v.Connected
				_ = connected
				resumed := __xar_v.Resumed
				_ = resumed
				staleRetry := __xar_v.StaleRetry
				_ = staleRetry
				ticket := __xar_v.Ticket
				_ = ticket
				holder := __xar_v.Holder
				_ = holder
				tok := __xar_v.Tok
				_ = tok
				return poolCoordLoop(coordReleaseH1(st0, origin, conn, connected, resumed, staleRetry, ticket, holder, tok))
			}
			if __xar_v, ok := __xar_m.(PoolH2Register); ok {
				origin := __xar_v.Origin
				_ = origin
				client := __xar_v.Client
				_ = client
				resumed := __xar_v.Resumed
				_ = resumed
				ticket := __xar_v.Ticket
				_ = ticket
				replyTo := __xar_v.ReplyTo
				_ = replyTo
				connTok := __xar_v.ConnTok
				_ = connTok
				regTok := __xar_v.RegTok
				_ = regTok
				return poolCoordLoop(
					coordH2Register(
						st0,
						origin,
						client,
						resumed,
						ticket,
						replyTo,
						connTok,
						regTok,
						net.acrMonotonicNs(),
					),
				)
			}
			if __xar_v, ok := __xar_m.(PoolH2Done); ok {
				origin := __xar_v.Origin
				_ = origin
				slotId := __xar_v.SlotId
				_ = slotId
				health := __xar_v.Health
				_ = health
				staleRetry := __xar_v.StaleRetry
				_ = staleRetry
				holder := __xar_v.Holder
				_ = holder
				tok := __xar_v.Tok
				_ = tok
				return poolCoordLoop(coordH2Done(st0, origin, slotId, health, staleRetry, holder, tok, net.acrMonotonicNs()))
			}
			if __xar_v, ok := __xar_m.(PoolStatsReq); ok {
				replyTo := __xar_v.ReplyTo
				_ = replyTo
				tok := __xar_v.Tok
				_ = tok
				st1 := func() any { if alTruthy(poolstClosing(st0)) { return st0 }; return pruneAllOrigins(st0, mapKeys(poolstOrigins(st0)), net.acrMonotonicNs()) }()
				safeSend(replyTo, PoolStatsRes{Tok: tok, Stats: buildStats(st1)})
				return poolCoordLoop(st1)
			}
			if __xar_v, ok := __xar_m.(PoolClose); ok {
				replyTo := __xar_v.ReplyTo
				_ = replyTo
				tok := __xar_v.Tok
				_ = tok
				return poolCoordLoop(coordBeginClose(st0, replyTo, tok))
			}
			if (alIsPair(__xar_m) &&
				(alHead(__xar_m) == alSym("down")) &&
				(alIsPair(alTail(__xar_m)) &&
					(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
				p := alHead(alTail(__xar_m))
				_ = p
				return poolCoordLoop(coordHolderDown(st0, p, net.acrMonotonicNs()))
			}
			panic("non-exhaustive")
		}
	}
}

// Fold raw (name . value) response headers into a lowercase map, joining duplicates with ", ".
// local
func exHeadersToMap(hl []struct{ Head string; Tail string }, acc map[string]string) map[string]string {
	if (hl == nil) {
		return acc
	} else {
		k := hp.httpAsciiLower(alHead(alHead(hl)))
		v := alTail(alHead(hl))
		return exHeadersToMap(
			alTail(hl),
			alPut(acc, k, func() any { if alHas(acc, k) { return alCat(acc[k], ", ", v) }; return v }()),
		)
	}
}

// Extract strongly-typed HttpPoolResp fields from a deadline-bounded HttpRespEx record.
// local
func respExToStruct(rp hc.Httprespex, reused bool, resumed bool) HttpPoolResp {
	return makeHttppoolresp(
		hc.httprespexStatus(rp),
		exHeadersToMap(hc.httprespexHeaderList(rp), map[any]any{}),
		hc.httprespexBody(rp),
		reused,
		resumed,
		"http/1.1",
	)
}

// Return ticket when it holds a valid unexpired ACT1 client ticket (after its 32-byte scope prefix), else "".
// local
// !caps: !io
func freshTicketOrEmpty(ticket string) string {
	if (alLen(ticket) <= 36) {
		return ""
	} else {
		now0 := asn1.x509NowSeconds()
		body := alSub(ticket, 32, alLen(ticket))
		d0 := func() any { if (now0 < 0) { return nil }; return psk.tlsPskDecodeClientTicket(body, now0) }()
		d1 := func() any { if ((d0 == nil) && (now0 >= 0)) { return psk.tlsPskDecodeClientTicket(body, alWrap((now0 + 1))) }; return d0 }()
		if ((!(d1 == nil)) &&
			alTruthy(psk.tlsPskClientFreshP(
				d1,
				func() any { if (d0 == nil) { return alWrap((now0 + 1)) }; return now0 }(),
			))) {
			return ticket
		} else {
			return ""
		}
	}
}

// Overlay keys from src onto dst.
// local
func mergeSymMap(dst map[AlSym]string, src map[AlSym]string, ks []AlSym) map[AlSym]string {
	if (ks == nil) {
		return dst
	} else {
		return mergeSymMap(alPut(dst, alHead(ks), src[alHead(ks)]), src, alTail(ks))
	}
}

// Merge caller TLS options with optional validated PSK ticket and ALPN override.
// Single-use 'ephemeral-seed is stripped so pooled connections and retries always use fresh OS CSPRNG entropy.
// local
// !caps: !io
func buildTlsOpts(base map[AlSym]string, override *map[AlSym]string, ticket string, alpn string) map[AlSym]string {
	m0 := alDel(func() any { if (override == nil) { return base }; return mergeSymMap(base, override, mapKeys(override)) }(), alSym("ephemeral-seed"))
	m1 := func() any { if (alLen(alpn) > 0) { return alPut(m0, alSym("alpn"), alpn) }; return m0 }()
	tkt := freshTicketOrEmpty(ticket)
	if (alLen(tkt) > 0) {
		return alNarrow[map[AlSym]string](alPut(m1, alSym("session-ticket"), tkt))
	} else {
		return m1
	}
}

// Release an H1 connection back to coord, closing it locally if coord is unreachable.
// local
// !caps: (!io !actors !try)
func sendReleaseH1(coord AlPid[PoolCmd], origin string, conn *IdleConn, connected bool, resumed bool, staleRetry bool, ticket string, me AlPid[PoolReply], tok int64) bool {
	if alTruthy(safeSend(
		coord,
		PoolReleaseH1{Origin: origin, Conn: conn, Connected: connected, Resumed: resumed, StaleRetry: staleRetry, Ticket: ticket, Holder: me, Tok: tok},
	)) {
		return true
	} else {
		if (!(conn == nil)) {
			closeIdleConn(conn)
		}
		return nil
	}
}

// Connect in an independent worker so borrower exit during a dial or TLS handshake cannot orphan the socket.
// Delivery to the coordinator transfers ownership, not to the borrower until its lease has the handle.
// local
// !caps: (!io !fs-ro !actors !try)
func openH1Worker(coord AlPid[PoolCmd], holder AlPid[PoolReply], tok int64, host string, port int64, topts *map[AlSym]string, dl int64) bool {
	ms := msLeft(dl)
	var src *hp.Dlsrc = func() any {
		if (ms <= 0) {
			return nil
		} else if (topts == nil) {
			fd := net.acrTcpConnectOpt(host, port, ms)
			if (fd == nil) {
				return nil
			} else {
				return hp.dlfd(fd)
			}
		} else {
			c := hc.tlsConnectSafe(
				host,
				port,
				alMapGetOr(topts, alSym("sni"), host),
				alPut(topts, alSym("timeout-ms"), alStr(ms)),
			)
			if (c == nil) {
				return nil
			} else {
				return hp.dltls(c)
			}
		}
	}()
	if (alTruthy(safeSend(coord, PoolH1Opened{Holder: holder, Tok: tok, Conn: src})) &&
		alTruthy(__acr_rt_pid_alive(coord))) {
		return true
	} else if (src == nil) {
		return nil
	} else {
		return net.acrTcpClose(srcHandle(src))
	}
}

// Fence a raced fresh grant after giving up its lease, so its reply cannot accumulate in the mailbox.
// local
// !caps: !actors
func drainH1Open(tok int64) bool {
	__xar_msg := alRecvTimeout(2000) // recv-match
	if __xar_msg == nil {
		return nil
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(H1Opened); ok {
			t0 := __xar_v.Tok
			_ = t0
			if (t0 == tok) {
				return drainH1Open(tok)
			}
		}
		if __xar_v, ok := __xar_m.(PoolCancelAck); ok {
			t0 := __xar_v.Tok
			_ = t0
			if (t0 == tok) {
				return true
			}
		}
		panic("non-exhaustive")
	}
}

// Wait for a registered fresh connection within the exchange deadline.
// local
// !caps: (!io !fs-ro !actors !try)
func openH1(coord AlPid[PoolCmd], origin string, holder AlPid[PoolReply], tok int64, host string, port int64, topts *map[AlSym]string, dl int64) *hp.Dlsrc {
	if (msLeft(dl) <= 0) {
		return nil
	} else {
		spawn(openH1Worker, []any{coord, holder, tok, host, port, topts, dl})
		left := msLeft(dl)
		__xar_msg := alRecvTimeout(left) // recv-match
		if __xar_msg == nil {
			sendReleaseH1(coord, origin, nil, nil, nil, nil, "", holder, tok)
			if (alTruthy(safeSend(coord, PoolWaitCancel{Origin: origin, H2P: nil, ReplyTo: holder, Tok: tok})) &&
				alTruthy(__acr_rt_pid_alive(coord))) {
				drainH1Open(tok)
			}
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(H1Opened); ok {
				t0 := __xar_v.Tok
				_ = t0
				src := __xar_v.Conn
				_ = src
				if (t0 == tok) {
					return src
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Execute one HTTP/1.1 exchange under deadline-ns; returns #(resp keep-alive stale-0byte-eof).
// Enforces absolute deadline-ns across write and every read; marks stale only on 0-byte EOF/reset before deadline.
// local
// !caps: !io
func exchangeHttp(fd int64, host string, port int64, method string, path string, headers map[string]string, body string, deadlineNs int64, cap_2 int64, reused bool) []any {
	if (msLeft(deadlineNs) <= 0) {
		return []any{nil, nil, nil}
	} else {
		wire := hc.formatHttpRequestWire(host, port, method, path, headers, body, true)
		r := exchangeEx(hp.dlfd(fd), wire, method, deadlineNs, 65536, cap_2)
		rp := hc.httpreadexResp(r)
		tg := hc.httpreadexTag(r)
		if (!(rp == nil)) {
			return []any{respExToStruct(rp, reused, nil), hc.httprespexKeepAlive(rp), nil}
		} else {
			return []any{
				nil,
				nil,
				alAnd(
					reused,
					func() any {
						return (alEq(tg, alSym("closed")) || (alEq(tg, alSym("reset0")) && (msLeft(deadlineNs) > 5)))
					},
				),
			}
		}
	}
}

// Execute one HTTPS exchange under deadline-ns; returns #(resp keep-alive next-conn ticket stale-0byte-eof).
// Enforces absolute deadline-ns across write and every read; marks stale only on 0-byte EOF/reset before deadline.
// local
// !caps: !io
func exchangeHttps(conn tls.Tlsconnection, host string, port int64, method string, path string, headers map[string]string, body string, deadlineNs int64, cap_2 int64, reused bool, resumed bool) []any {
	if (msLeft(deadlineNs) <= 0) {
		return []any{nil, nil, conn, "", nil}
	} else {
		wire := hc.formatHttpRequestWire(host, port, method, path, headers, body, true)
		r := exchangeEx(hp.dltls(conn), wire, method, deadlineNs, 65536, cap_2)
		rp := hc.httpreadexResp(r)
		tg := hc.httpreadexTag(r)
		c3 := func() any {
			_ = hc.httpreadexSrc(r)
			if false {
				return c
			}
			return conn
		}()
		tkt := tls.acrTlsTakeTicket(c3)
		if (!(rp == nil)) {
			return []any{respExToStruct(rp, reused, resumed), hc.httprespexKeepAlive(rp), c3, tkt, nil}
		} else {
			return []any{
				nil,
				nil,
				c3,
				tkt,
				alAnd(
					reused,
					func() any {
						return (alEq(tg, alSym("closed")) || (alEq(tg, alSym("reset0")) && (msLeft(deadlineNs) > 5)))
					},
				),
			}
		}
	}
}

// Perform one fresh HTTP/1.1 connect + exchange under deadline-ns and release back to pool.
// local
// !caps: (!io !fs-ro !actors !try)
func runFreshHttp(coord AlPid[PoolCmd], origin string, host string, port int64, method string, path string, headers map[string]string, body string, deadlineNs int64, cap_2 int64, idleNs int64, staleRetry bool, me AlPid[PoolReply], tok int64) *HttpPoolResp {
	_ = openH1(coord, origin, me, tok, host, port, nil, deadlineNs)
	if false {
		ex := exchangeHttp(fd, host, port, method, path, headers, body, deadlineNs, cap_2, nil)
		resp := alAt(ex, 0)
		ka := alAt(ex, 1)
		ret := func() any { if ((!(resp == nil)) && alTruthy(ka)) { return IdleTcp{Fd: fd, ExpiresNs: alWrap((net.acrMonotonicNs() + idleNs))} }; return nil }()
		if (ret == nil) {
			net.acrTcpClose(fd)
		}
		sendReleaseH1(coord, origin, ret, true, nil, staleRetry, "", me, tok)
		return resp
	}
	sendReleaseH1(coord, origin, nil, nil, nil, staleRetry, "", me, tok)
	return nil
}

// Perform one fresh HTTPS (TLS 1.3 + optional PSK ticket) connect + exchange under deadline-ns and release.
// local
// !caps: (!io !fs-ro !actors !try)
func runFreshHttps(coord AlPid[PoolCmd], origin string, host string, port int64, method string, path string, headers map[string]string, body string, deadlineNs int64, cap_2 int64, idleNs int64, topts map[AlSym]string, ticket string, staleRetry bool, me AlPid[PoolReply], tok int64) *HttpPoolResp {
	_ = openH1(
		coord,
		origin,
		me,
		tok,
		host,
		port,
		buildTlsOpts(topts, nil, ticket, "http/1.1"),
		deadlineNs,
	)
	if false {
		resumed := tls.acrTlsResumed(conn)
		ex := exchangeHttps(conn, host, port, method, path, headers, body, deadlineNs, cap_2, nil, resumed)
		resp := alAt(ex, 0)
		ka := alAt(ex, 1)
		c3 := alAt(ex, 2)
		tkt := alAt(ex, 3)
		ret := func() any { if ((!(resp == nil)) && alTruthy(ka)) { return IdleTls{Conn: c3, ExpiresNs: alWrap((net.acrMonotonicNs() + idleNs))} }; return nil }()
		if (ret == nil) {
			xaTry(
				func() bool {
					return tls.acrTlsClose(c3)
				},
			)
		}
		sendReleaseH1(coord, origin, ret, true, resumed, staleRetry, tkt, me, tok)
		return resp
	}
	sendReleaseH1(coord, origin, nil, nil, nil, staleRetry, "", me, tok)
	return nil
}

// Drain any racing H1 checkout reply delivered before PoolCancelAck, returning resources cleanly.
// local
// !caps: (!io !actors !try)
func drainCancelH1(coord AlPid[PoolCmd], origin string, idleNs int64, me AlPid[PoolReply], tok int64) bool {
	__xar_msg := alRecvTimeout(2000) // recv-match
	if __xar_msg == nil {
		return nil
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(PoolCancelAck); ok {
			t0 := __xar_v.Tok
			_ = t0
			if (t0 == tok) {
				return true
			}
		}
		if __xar_v, ok := __xar_m.(CheckoutTcp); ok {
			t0 := __xar_v.Tok
			_ = t0
			fd := __xar_v.Fd
			_ = fd
			if (t0 == tok) {
				sendReleaseH1(
					coord,
					origin,
					IdleTcp{Fd: fd, ExpiresNs: alWrap((net.acrMonotonicNs() + idleNs))},
					nil,
					nil,
					nil,
					"",
					me,
					tok,
				)
				return drainCancelH1(coord, origin, idleNs, me, tok)
			}
		}
		if __xar_v, ok := __xar_m.(CheckoutTls); ok {
			t0 := __xar_v.Tok
			_ = t0
			c := __xar_v.Conn
			_ = c
			tkt := __xar_v.Ticket
			_ = tkt
			if (t0 == tok) {
				sendReleaseH1(
					coord,
					origin,
					IdleTls{Conn: c, ExpiresNs: alWrap((net.acrMonotonicNs() + idleNs))},
					nil,
					nil,
					nil,
					tkt,
					me,
					tok,
				)
				return drainCancelH1(coord, origin, idleNs, me, tok)
			}
		}
		if __xar_v, ok := __xar_m.(CheckoutFresh); ok {
			t0 := __xar_v.Tok
			_ = t0
			if (t0 == tok) {
				sendReleaseH1(coord, origin, nil, nil, nil, nil, "", me, tok)
				return drainCancelH1(coord, origin, idleNs, me, tok)
			}
		}
		if __xar_v, ok := __xar_m.(CheckoutDenied); ok {
			t0 := __xar_v.Tok
			_ = t0
			if (t0 == tok) {
				return drainCancelH1(coord, origin, idleNs, me, tok)
			}
		}
		panic("non-exhaustive")
	}
}

// Execute an HTTP/1.1 or HTTPS request under deadline-ns, retrying strictly on 0-byte stale keep-alive EOF/reset.
// local
// !caps: (!io !fs-ro !actors !try)
func execH1(pool HttpPool, origin string, httpsP bool, host string, port int64, method string, path string, headers map[string]string, body string, deadlineNs int64, cap_2 int64, topts map[AlSym]string) *HttpPoolResp {
	coord := httppoolCoord(pool)
	idleNs := alWrap((httppooloptsMaxIdleMs(httppoolOpts(pool)) * 1000000))
	tok := nextTok(pool)
	wMs := msLeft(deadlineNs)
	var me AlPid[PoolReply] = self()
	if ((tok < 0) ||
		(wMs <= 0) ||
		(!(alTruthy(safeSend(coord, PoolCheckout{Origin: origin, H2P: nil, ReplyTo: me, Tok: tok}))))) {
		return nil
	} else {
		co := func() any {
			__xar_msg := alRecvTimeout(wMs) // recv-match
			if __xar_msg == nil {
				safeSend(coord, PoolWaitCancel{Origin: origin, H2P: nil, ReplyTo: me, Tok: tok})
				drainCancelH1(coord, origin, idleNs, me, tok)
				return CheckoutDenied{Tok: tok, Reason: "checkout timeout"}
			} else {
				__xar_m := alAt(__xar_msg, 1)
				if __xar_v, ok := __xar_m.(CheckoutTcp); ok {
					t0 := __xar_v.Tok
					_ = t0
					fd := __xar_v.Fd
					_ = fd
					if (t0 == tok) {
						return CheckoutTcp{Tok: t0, Fd: fd}
					}
				}
				if __xar_v, ok := __xar_m.(CheckoutTls); ok {
					t0 := __xar_v.Tok
					_ = t0
					c := __xar_v.Conn
					_ = c
					tkt := __xar_v.Ticket
					_ = tkt
					if (t0 == tok) {
						return CheckoutTls{Tok: t0, Conn: c, Ticket: tkt}
					}
				}
				if __xar_v, ok := __xar_m.(CheckoutFresh); ok {
					t0 := __xar_v.Tok
					_ = t0
					tkt := __xar_v.Ticket
					_ = tkt
					if (t0 == tok) {
						return CheckoutFresh{Tok: t0, Ticket: tkt}
					}
				}
				if __xar_v, ok := __xar_m.(CheckoutDenied); ok {
					t0 := __xar_v.Tok
					_ = t0
					r := __xar_v.Reason
					_ = r
					if (t0 == tok) {
						return CheckoutDenied{Tok: t0, Reason: r}
					}
				}
				return nil
			}
		}()
		__xar_m := co
		if __xar_v, ok := __xar_m.(CheckoutFresh); ok {
			tkt := __xar_v.Ticket
			_ = tkt
			if alTruthy(httpsP) {
				return runFreshHttps(
					coord,
					origin,
					host,
					port,
					method,
					path,
					headers,
					body,
					deadlineNs,
					cap_2,
					idleNs,
					topts,
					tkt,
					nil,
					me,
					tok,
				)
			} else {
				return runFreshHttp(
					coord,
					origin,
					host,
					port,
					method,
					path,
					headers,
					body,
					deadlineNs,
					cap_2,
					idleNs,
					nil,
					me,
					tok,
				)
			}
		}
		if __xar_v, ok := __xar_m.(CheckoutTcp); ok {
			fd := __xar_v.Fd
			_ = fd
			ex := exchangeHttp(fd, host, port, method, path, headers, body, deadlineNs, cap_2, true)
			resp := alAt(ex, 0)
			ka := alAt(ex, 1)
			stale := alAt(ex, 2)
			if (!(resp == nil)) {
				ret := func() any { if alTruthy(ka) { return IdleTcp{Fd: fd, ExpiresNs: alWrap((net.acrMonotonicNs() + idleNs))} }; return nil }()
				if (ret == nil) {
					net.acrTcpClose(fd)
				}
				sendReleaseH1(coord, origin, ret, nil, nil, nil, "", me, tok)
				return resp
			} else if (alTruthy(stale) && alTruthy(idempotentMethodP(method)) && (msLeft(deadlineNs) > 0)) {
				net.acrTcpClose(fd)
				return runFreshHttp(
					coord,
					origin,
					host,
					port,
					method,
					path,
					headers,
					body,
					deadlineNs,
					cap_2,
					idleNs,
					true,
					me,
					tok,
				)
			} else {
				net.acrTcpClose(fd)
				sendReleaseH1(coord, origin, nil, nil, nil, nil, "", me, tok)
				return nil
			}
		}
		if __xar_v, ok := __xar_m.(CheckoutTls); ok {
			conn := __xar_v.Conn
			_ = conn
			cachedTkt := __xar_v.Ticket
			_ = cachedTkt
			ex := exchangeHttps(conn, host, port, method, path, headers, body, deadlineNs, cap_2, true, nil)
			resp := alAt(ex, 0)
			ka := alAt(ex, 1)
			c3 := alAt(ex, 2)
			tkt := alAt(ex, 3)
			stale := alAt(ex, 4)
			bestTkt := func() any { if (alLen(tkt) > 0) { return tkt }; return cachedTkt }()
			if (!(resp == nil)) {
				ret := func() any { if alTruthy(ka) { return IdleTls{Conn: c3, ExpiresNs: alWrap((net.acrMonotonicNs() + idleNs))} }; return nil }()
				if (ret == nil) {
					xaTry(
						func() bool {
							return tls.acrTlsClose(c3)
						},
					)
				}
				sendReleaseH1(coord, origin, ret, nil, nil, nil, bestTkt, me, tok)
				return resp
			} else if (alTruthy(stale) && alTruthy(idempotentMethodP(method)) && (msLeft(deadlineNs) > 0)) {
				xaTry(
					func() bool {
						return tls.acrTlsClose(c3)
					},
				)
				return runFreshHttps(
					coord,
					origin,
					host,
					port,
					method,
					path,
					headers,
					body,
					deadlineNs,
					cap_2,
					idleNs,
					topts,
					bestTkt,
					true,
					me,
					tok,
				)
			} else {
				xaTry(
					func() bool {
						return tls.acrTlsClose(c3)
					},
				)
				sendReleaseH1(coord, origin, nil, nil, nil, nil, bestTkt, me, tok)
				return nil
			}
		}
		return nil
	}
}

// Open one fresh HTTP/2 client connection (h2c or TLS 1.3 ALPN h2) under deadline-ns; a non-empty auth is the
// RFC 9113 :authority (else host:port for h2c, sni:port for h2).
// local
// !caps: (!io !fs-ro !actors !try)
func connectH2One(tlsP bool, host string, auth string, port int64, topts map[AlSym]string, ticket string, deadlineNs int64, cap_2 int64) []any {
	cMs := msLeft(deadlineNs)
	if (cMs <= 0) {
		return []any{nil, nil, ""}
	} else if (!alTruthy(tlsP)) {
		fd := net.acrTcpConnectOpt(host, port, cMs)
		if (fd == nil) {
			return []any{nil, nil, ""}
		} else {
			return []any{
				h2.acrH2ConnectTransportOpts(
					h2.acrH2TcpTransport(fd),
					func() any { if (alLen(auth) > 0) { return auth }; return alCat(host, ":", alStr(port)) }(),
					"http",
					cap_2,
				),
				nil,
				"",
			}
		}
	} else {
		sni := alMapGetOr(topts, alSym("sni"), host)
		copts0 := buildTlsOpts(topts, nil, ticket, "h2")
		copts := alPut(copts0, alSym("timeout-ms"), alStr(cMs))
		conn := hc.tlsConnectSafe(host, port, sni, copts)
		if (conn == nil) {
			return []any{nil, nil, ""}
		} else if (!(alEqual(tls.acrTlsAlpn(conn), "h2"))) {
			xaTry(
				func() bool {
					return tls.acrTlsClose(conn)
				},
			)
			return []any{nil, nil, ""}
		} else {
			resumed := tls.acrTlsResumed(conn)
			tkt := tls.acrTlsTakeTicket(conn)
			sp := gt.tlsSplit(conn)
			if (sp == nil) {
				xaTry(
					func() bool {
						return tls.acrTlsClose(conn)
					},
				)
				return []any{nil, resumed, tkt}
			} else {
				a1 := func() any { if (alLen(auth) > 0) { return auth }; return alCat(func() any { if (alLen(sni) > 0) { return sni }; return host }(), ":", alStr(port)) }()
				cli := h2.acrH2ConnectTransportOpts(alHead(sp), a1, "https", cap_2)
				return []any{cli, resumed, tkt}
			}
		}
	}
}

// Drain any racing H2 checkout reply delivered before PoolCancelAck, returning slots cleanly.
// local
// !caps: (!io !actors !try)
func drainCancelH2(coord AlPid[PoolCmd], origin string, me AlPid[PoolReply], tok int64) bool {
	__xar_msg := alRecvTimeout(2000) // recv-match
	if __xar_msg == nil {
		return nil
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(PoolCancelAck); ok {
			t0 := __xar_v.Tok
			_ = t0
			if (t0 == tok) {
				return true
			}
		}
		if __xar_v, ok := __xar_m.(CheckoutH2Use); ok {
			t0 := __xar_v.Tok
			_ = t0
			sid := __xar_v.SlotId
			_ = sid
			if (t0 == tok) {
				safeSend(
					coord,
					PoolH2Done{Origin: origin, SlotId: sid, Health: alSym("ok"), StaleRetry: nil, Holder: me, Tok: tok},
				)
				return drainCancelH2(coord, origin, me, tok)
			}
		}
		if __xar_v, ok := __xar_m.(CheckoutH2Connect); ok {
			t0 := __xar_v.Tok
			_ = t0
			if (t0 == tok) {
				safeSend(
					coord,
					PoolH2Register{Origin: origin, Client: nil, Resumed: nil, Ticket: "", ReplyTo: me, ConnTok: tok, RegTok: tok},
				)
				return drainCancelH2(coord, origin, me, tok)
			}
		}
		if __xar_v, ok := __xar_m.(CheckoutDenied); ok {
			t0 := __xar_v.Tok
			_ = t0
			if (t0 == tok) {
				return drainCancelH2(coord, origin, me, tok)
			}
		}
		panic("non-exhaustive")
	}
}

// Execute an HTTP/2 request under one overall deadline-ns, with stream-isolated timeouts and GOAWAY drain.
// local
// !caps: (!io !fs-ro !actors !try)
func execH2(pool HttpPool, origin string, tlsP bool, host string, auth string, port int64, method string, path string, headers map[string]string, body string, deadlineNs int64, cap_2 int64, topts map[AlSym]string, canRetry bool) *HttpPoolResp {
	coord := httppoolCoord(pool)
	tok := nextTok(pool)
	wMs := msLeft(deadlineNs)
	var me AlPid[PoolReply] = self()
	if ((tok < 0) ||
		(wMs <= 0) ||
		(!(alTruthy(safeSend(coord, PoolCheckout{Origin: origin, H2P: true, ReplyTo: me, Tok: tok}))))) {
		return nil
	} else {
		co := func() any {
			__xar_msg := alRecvTimeout(wMs) // recv-match
			if __xar_msg == nil {
				safeSend(coord, PoolWaitCancel{Origin: origin, H2P: true, ReplyTo: me, Tok: tok})
				drainCancelH2(coord, origin, me, tok)
				return CheckoutDenied{Tok: tok, Reason: "checkout timeout"}
			} else {
				__xar_m := alAt(__xar_msg, 1)
				if __xar_v, ok := __xar_m.(CheckoutH2Use); ok {
					t0 := __xar_v.Tok
					_ = t0
					sid := __xar_v.SlotId
					_ = sid
					cli := __xar_v.Client
					_ = cli
					reused := __xar_v.Reused
					_ = reused
					if (t0 == tok) {
						return CheckoutH2Use{Tok: t0, SlotId: sid, Client: cli, Reused: reused}
					}
				}
				if __xar_v, ok := __xar_m.(CheckoutH2Connect); ok {
					t0 := __xar_v.Tok
					_ = t0
					tkt := __xar_v.Ticket
					_ = tkt
					if (t0 == tok) {
						return CheckoutH2Connect{Tok: t0, Ticket: tkt}
					}
				}
				if __xar_v, ok := __xar_m.(CheckoutDenied); ok {
					t0 := __xar_v.Tok
					_ = t0
					r := __xar_v.Reason
					_ = r
					if (t0 == tok) {
						return CheckoutDenied{Tok: t0, Reason: r}
					}
				}
				return nil
			}
		}()
		__xar_m := co
		if __xar_v, ok := __xar_m.(CheckoutH2Connect); ok {
			tkt := __xar_v.Ticket
			_ = tkt
			cr := connectH2One(tlsP, host, auth, port, topts, tkt, deadlineNs, cap_2)
			cli := alAt(cr, 0)
			resumed := alAt(cr, 1)
			tkt1 := alAt(cr, 2)
			tok2 := nextTok(pool)
			rMs := msLeft(deadlineNs)
			if (tok2 < 0) {
				if (!(cli == nil)) {
					closeH2Async(cli)
				}
				safeSend(
					coord,
					PoolH2Register{Origin: origin, Client: nil, Resumed: nil, Ticket: "", ReplyTo: me, ConnTok: tok, RegTok: 0},
				)
				return nil
			} else if (!(alTruthy(safeSend(
				coord,
				PoolH2Register{Origin: origin, Client: cli, Resumed: resumed, Ticket: tkt1, ReplyTo: me, ConnTok: tok, RegTok: tok2},
			)))) {
				if (!(cli == nil)) {
					closeH2Async(cli)
				}
				return nil
			} else {
				reg := func() any {
					__xar_msg := alRecvTimeout(func() any { if (rMs > 0) { return rMs }; return 500 }()) // recv-match
					if __xar_msg == nil {
						safeSend(coord, PoolWaitCancel{Origin: origin, H2P: true, ReplyTo: me, Tok: tok2})
						drainCancelH2(coord, origin, me, tok2)
						return CheckoutDenied{Tok: tok2, Reason: "register timeout"}
					} else {
						__xar_m_2 := alAt(__xar_msg, 1)
						if __xar_v_2, ok := __xar_m_2.(CheckoutH2Use); ok {
							t0 := __xar_v_2.Tok
							_ = t0
							sid := __xar_v_2.SlotId
							_ = sid
							c0 := __xar_v_2.Client
							_ = c0
							reused := __xar_v_2.Reused
							_ = reused
							if (t0 == tok2) {
								return CheckoutH2Use{Tok: t0, SlotId: sid, Client: c0, Reused: reused}
							}
						}
						if __xar_v_2, ok := __xar_m_2.(CheckoutDenied); ok {
							t0 := __xar_v_2.Tok
							_ = t0
							r := __xar_v_2.Reason
							_ = r
							if (t0 == tok2) {
								return CheckoutDenied{Tok: t0, Reason: r}
							}
						}
						return nil
					}
				}()
				__xar_m_2 := reg
				if __xar_v_2, ok := __xar_m_2.(CheckoutH2Use); ok {
					sid := __xar_v_2.SlotId
					_ = sid
					c0 := __xar_v_2.Client
					_ = c0
					reused := __xar_v_2.Reused
					_ = reused
					return runH2OnSlot(
						pool,
						origin,
						tlsP,
						host,
						auth,
						port,
						method,
						path,
						headers,
						body,
						deadlineNs,
						cap_2,
						topts,
						sid,
						c0,
						reused,
						resumed,
						canRetry,
						me,
						tok2,
					)
				}
				return nil
			}
		}
		if __xar_v, ok := __xar_m.(CheckoutH2Use); ok {
			sid := __xar_v.SlotId
			_ = sid
			cli := __xar_v.Client
			_ = cli
			reused := __xar_v.Reused
			_ = reused
			return runH2OnSlot(
				pool,
				origin,
				tlsP,
				host,
				auth,
				port,
				method,
				path,
				headers,
				body,
				deadlineNs,
				cap_2,
				topts,
				sid,
				cli,
				reused,
				nil,
				canRetry,
				me,
				tok,
			)
		}
		return nil
	}
}

// Run one H2 request strictly within deadline-ns, cancelling the stream via RST_STREAM on timeout.
// local
// !caps: (!io !actors)
func h2RequestUntil(cli h2.H2client, method string, path string, headers map[string]string, body string, deadlineNs int64) h2.H2result {
	aMs := msLeft(deadlineNs)
	if (aMs <= 0) {
		return h2.h2err("request timeout")
	} else {
		h := h2.acrH2RequestAsyncWithin(cli, method, path, headers, body, aMs)
		sid := h2.h2streamhandleStreamId(h)
		if (sid < 0) {
			return h2.h2err("stream failed to start")
		} else {
			rMs := msLeft(deadlineNs)
			r := func() any { if (rMs <= 0) { return h2.h2err("request timeout") }; return h2.acrH2Await(h, rMs) }()
			_ = r
			if false {
				if alEqual(d, "request timeout") {
					h2.acrH2CancelStream(cli, sid)
				}
				return r
			}
			return r
		}
	}
}

// Execute one HTTP/2 stream on a checked-out H2Slot:
//   - per-stream timeout / RST_STREAM keeps the shared H2 connection healthy ('ok), never killing siblings
//   - GOAWAY marks the slot draining ('drain) so sibling streams <= last-stream-id finish cleanly
//   - fatal transport/protocol errors evict & close immediately ('dead)
// local
// !caps: (!io !fs-ro !actors !try)
func runH2OnSlot(pool HttpPool, origin string, tlsP bool, host string, auth string, port int64, method string, path string, headers map[string]string, body string, deadlineNs int64, cap_2 int64, topts map[AlSym]string, slotId int64, cli h2.H2client, reused bool, resumed bool, canRetry bool, me AlPid[PoolReply], tok int64) *HttpPoolResp {
	coord := httppoolCoord(pool)
	res_2 := h2RequestUntil(cli, method, path, headers, body, deadlineNs)
	_ = res_2
	if false {
		safeSend(
			coord,
			PoolH2Done{Origin: origin, SlotId: slotId, Health: alSym("ok"), StaleRetry: nil, Holder: me, Tok: tok},
		)
		return makeHttppoolresp(status, hdrs, rbody, reused, resumed, "h2")
	}
	if false {
		safeSend(
			coord,
			PoolH2Done{Origin: origin, SlotId: slotId, Health: alSym("ok"), StaleRetry: nil, Holder: me, Tok: tok},
		)
		return nil
	}
	if false {
		retry := alAnd(
			canRetry,
			func() any {
				return alAnd(
					reused,
					func() any {
						return alAnd(idempotentMethodP(method), func() any { return (msLeft(deadlineNs) > 0) })
					},
				)
			},
		)
		safeSend(
			coord,
			PoolH2Done{Origin: origin, SlotId: slotId, Health: alSym("drain"), StaleRetry: retry, Holder: me, Tok: tok},
		)
		if alTruthy(retry) {
			return execH2(
				pool,
				origin,
				tlsP,
				host,
				auth,
				port,
				method,
				path,
				headers,
				body,
				deadlineNs,
				cap_2,
				topts,
				nil,
			)
		} else {
			panic("non-exhaustive")
		}
	}
	if false {
		if (alEqual(detail, "request timeout") || alEqual(detail, "response body exceeds max-body")) {
			safeSend(
				coord,
				PoolH2Done{Origin: origin, SlotId: slotId, Health: alSym("ok"), StaleRetry: nil, Holder: me, Tok: tok},
			)
			return nil
		} else if alEqual(detail, "stream failed to start") {
			retry := alAnd(canRetry, func() any { return (msLeft(deadlineNs) > 0) })
			safeSend(
				coord,
				PoolH2Done{Origin: origin, SlotId: slotId, Health: alSym("drain"), StaleRetry: retry, Holder: me, Tok: tok},
			)
			if alTruthy(retry) {
				return execH2(
					pool,
					origin,
					tlsP,
					host,
					auth,
					port,
					method,
					path,
					headers,
					body,
					deadlineNs,
					cap_2,
					topts,
					nil,
				)
			} else {
				panic("non-exhaustive")
			}
		} else {
			retry := alAnd(
				canRetry,
				func() any {
					return alAnd(
						reused,
						func() any {
							return alAnd(idempotentMethodP(method), func() any { return (msLeft(deadlineNs) > 0) })
						},
					)
				},
			)
			safeSend(
				coord,
				PoolH2Done{Origin: origin, SlotId: slotId, Health: alSym("dead"), StaleRetry: retry, Holder: me, Tok: tok},
			)
			if alTruthy(retry) {
				return execH2(
					pool,
					origin,
					tlsP,
					host,
					auth,
					port,
					method,
					path,
					headers,
					body,
					deadlineNs,
					cap_2,
					topts,
					nil,
				)
			} else {
				panic("non-exhaustive")
			}
		}
	}
	panic("non-exhaustive")
}

// Create a new actor-supervised persistent HTTP/1.1 + HTTPS/TLS-PSK + HTTP/2 connection pool.
// !caps: (!io !actors !try)
func httpPoolNew(opts HttpPoolOpts) HttpPool {
	o := normOpts(opts)
	st := makePoolst(o, map[any]any{}, map[any]any{}, map[any]any{}, nil, nil, 1, 0, 0, 0, 0, 0, 0, 0, 0)
	coord := spawn(poolCoordLoop, []any{st})
	tgen := spawn(
		func() any {
			monitor(coord)
			return tokGenLoop(1, coord)
		},
		nil,
	)
	return makeHttppool(coord, tgen, o)
}

// Validate the request line target and route one pooled request to the HTTP/1.1, HTTPS, h2c or h2 executor;
// host is the socket dial target, a non-empty auth overrides the HTTP/2 :authority, and cap bounds the body read.
// local
// !caps: (!io !fs-ro !actors !try)
func poolDispatch(pool HttpPool, scheme string, origin string, host string, auth string, port int64, method string, path string, headers map[string]string, body string, timeoutMs int64, topts map[AlSym]string, cap_2 int64) *HttpPoolResp {
	reqPath := func() any { if (alLen(path) > 0) { return path }; return "/" }()
	tmo := clampPos(timeoutMs, httppooloptsRequestTimeoutMs(httppoolOpts(pool)), 1, 86400000)
	deadlineNs := alWrap((net.acrMonotonicNs() + alWrap((tmo * 1000000))))
	if (!(alTruthy(hp.httpTokenRangeP(method, 0, alLen(method))) &&
		alTruthy(hp.wireAtomP(reqPath)) &&
		alTruthy(hp.wireAtomP(host)) &&
		(port > 0))) {
		return nil
	} else if alEqual(scheme, "http") {
		if alTruthy(poolH1HeadersSafeP(headers, mapKeys(headers))) {
			return execH1(pool, origin, nil, host, port, method, reqPath, headers, body, deadlineNs, cap_2, topts)
		} else {
			panic("non-exhaustive")
		}
	} else if alEqual(scheme, "https") {
		if alTruthy(poolH1HeadersSafeP(headers, mapKeys(headers))) {
			return execH1(pool, origin, true, host, port, method, reqPath, headers, body, deadlineNs, cap_2, topts)
		} else {
			panic("non-exhaustive")
		}
	} else if alEqual(scheme, "h2c") {
		return execH2(
			pool,
			origin,
			nil,
			host,
			auth,
			port,
			method,
			reqPath,
			headers,
			body,
			deadlineNs,
			cap_2,
			topts,
			true,
		)
	} else if alEqual(scheme, "h2") {
		return execH2(
			pool,
			origin,
			true,
			host,
			auth,
			port,
			method,
			reqPath,
			headers,
			body,
			deadlineNs,
			cap_2,
			topts,
			true,
		)
	} else {
		return nil
	}
}

// Perform a pooled HTTP/HTTPS/H2 request with explicit timeout-ms (<= 0 uses pool default) and optional TLS overrides.
// Supported schemes: "http" (HTTP/1.1), "https" (TLS 1.3 + PSK), "h2c" (cleartext HTTP/2), "h2" (TLS 1.3 ALPN h2).
// !caps: (!io !fs-ro !actors !try)
func httpPoolRequestOpts(pool HttpPool, scheme string, host string, port int64, method string, path string, headers map[string]string, body string, timeoutMs int64, tlsOverride *map[AlSym]string) *HttpPoolResp {
	base := httppooloptsTlsOpts(httppoolOpts(pool))
	hasSeed := (alHas(base, alSym("ephemeral-seed")) ||
		((!(tlsOverride == nil)) && alHas(tlsOverride, alSym("ephemeral-seed"))))
	if (alTruthy(hasSeed) && (alEqual(scheme, "https") || alEqual(scheme, "h2"))) {
		return nil
	} else {
		topts := buildTlsOpts(base, tlsOverride, "", "")
		return poolDispatch(
			pool,
			scheme,
			originKeyFor(scheme, host, port, topts),
			host,
			"",
			port,
			method,
			path,
			headers,
			body,
			timeoutMs,
			topts,
			16777216,
		)
	}
}

// Build a pinned dial target with no extra response cap (see HttpPoolDial for field semantics).
func httpPoolDial(dialIp string, authority string, partitionKey string, tlsOpts map[AlSym]string) HttpPoolDial {
	return makeHttppooldial(dialIp, authority, partitionKey, tlsOpts, 0)
}

// Fail-closed check of a pinned request: "" when valid, else the first defect as a stable ERR_POOL_* code. An
// authority port must equal port. TLS schemes need a DNS-name or IPv4 authority (no bracketed IPv6 SNI), a 32-byte
// 'pin or a 'ca-pem after merging pool defaults (CA contents are verified at connect), never
// 'insecure-skip-verify, and any explicit 'sni must equal the authority host.
// !caps: !io
func httpPoolDialError(pool HttpPool, scheme string, d HttpPoolDial, port int64) string {
	ip := httppooldialDialIp(d)
	asp := hc.httpAuthoritySplit(httppooldialAuthority(d))
	ah := alHead(asp)
	pk := httppooldialPartitionKey(d)
	to_2 := buildTlsOpts(httppooloptsTlsOpts(httppoolOpts(pool)), httppooldialTlsOpts(d), "", "")
	pin := alMapGetOr(to_2, alSym("pin"), "")
	if (!(alEqual(scheme, "http") ||
		alEqual(scheme, "https") ||
		alEqual(scheme, "h2c") ||
		alEqual(scheme, "h2"))) {
		return "ERR_POOL_SCHEME"
	} else if (!((port > 0) && (port <= 65535))) {
		return "ERR_POOL_PORT"
	} else if (!alTruthy(hc.httpIpv4LiteralP(ip))) {
		return "ERR_POOL_DIAL_IP"
	} else if (alEqual(ah, "") || (!((alTail(asp) == 0) || (alTail(asp) == port)))) {
		return "ERR_POOL_AUTHORITY"
	} else if (!((alLen(pk) <= 2048) && alTruthy(visibleP(pk, 0, alLen(pk))))) {
		return "ERR_POOL_PARTITION"
	} else if (httppooldialMaxResponseBytes(d) < 0) {
		return "ERR_POOL_LIMIT"
	} else if (alEqual(scheme, "http") || alEqual(scheme, "h2c")) {
		return ""
	} else if (alHas(httppooloptsTlsOpts(httppoolOpts(pool)), alSym("ephemeral-seed")) ||
		alHas(httppooldialTlsOpts(d), alSym("ephemeral-seed"))) {
		return "ERR_POOL_TLS_SEED"
	} else if ((alAt(httppooldialAuthority(d), 0) == 91) ||
		(!(alEqual(alMapGetOr(to_2, alSym("sni"), ah), ah)))) {
		return "ERR_POOL_SNI"
	} else if (!(alEqual(alMapGetOr(to_2, alSym("insecure-skip-verify"), "false"), "false"))) {
		return "ERR_POOL_TLS_INSECURE"
	} else if (!((alLen(pin) == 32) || (alEqual(pin, "") && (alLen(alMapGetOr(to_2, alSym("ca-pem"), "")) > 0)))) {
		return "ERR_POOL_TLS_TRUST"
	} else {
		return ""
	}
}

// DNS-rebind-safe pooled request: dials the validated dial-ip verbatim while sending the authority as the only
// HTTP/1.1 Host (caller host headers are dropped) or as HTTP/2 :authority, and its host as TLS SNI. Connections,
// H2 streams and PSK tickets are keyed by (partition-key, scheme, dial-ip, port, authority, cap, TLS scope), so
// distinct sites, vhosts or pins never share one (a caller or pool-default 'session-ticket is dropped). Returns nil
// on invalid input (before any I/O), on an unloadable 'ca-pem or client identity, on failure, or once a body exceeds
// max-response-bytes (the read stops there and that HTTP/1.1 connection is not pooled).
// !caps: (!io !fs-ro !actors !try)
func httpPoolRequestPinned(pool HttpPool, scheme string, d HttpPoolDial, port int64, method string, path string, headers map[string]string, body string, timeoutMs int64) *HttpPoolResp {
	if (!(alEqual(httpPoolDialError(pool, scheme, d, port), ""))) {
		return nil
	} else {
		auth := httppooldialAuthority(d)
		ip := httppooldialDialIp(d)
		to_2 := alDel(buildTlsOpts(httppooloptsTlsOpts(httppoolOpts(pool)), httppooldialTlsOpts(d), "", ""), alSym("session-ticket"))
		topts := alPut(to_2, alSym("sni"), alHead(hc.httpAuthoritySplit(auth)))
		h1P := (alEqual(scheme, "http") || alEqual(scheme, "https"))
		hdrs0 := stripHostHeaders(headers, mapKeys(headers), map[any]any{})
		cap0 := httppooldialMaxResponseBytes(d)
		cap_2 := func() any { if ((cap0 > 0) && (cap0 < 16777216)) { return cap0 }; return 16777216 }()
		origin := dialOriginKey(scheme, ip, port, auth, httppooldialPartitionKey(d), topts, cap_2)
		return poolDispatch(
			pool,
			scheme,
			origin,
			ip,
			func() any { if alTruthy(h1P) { return "" }; return auth }(),
			port,
			method,
			path,
			func() any { if alTruthy(h1P) { return alPut(hdrs0, "Host", auth) }; return hdrs0 }(),
			body,
			timeoutMs,
			topts,
			cap_2,
		)
	}
}

// Perform a pooled HTTP/HTTPS/H2 request using the pool's default timeout and TLS options.
// !caps: (!io !fs-ro !actors !try)
func httpPoolRequest(pool HttpPool, scheme string, host string, port int64, method string, path string, headers map[string]string, body string) *HttpPoolResp {
	return httpPoolRequestOpts(pool, scheme, host, port, method, path, headers, body, 0, nil)
}

// Return a point-in-time HttpPoolStats snapshot (evicting expired idle sockets first).
// !caps: (!io !actors)
func httpPoolStats(pool HttpPool) HttpPoolStats {
	coord := httppoolCoord(pool)
	tok := nextTok(pool)
	var me AlPid[PoolReply] = self()
	if (tok < 0) {
		return makeHttppoolstats(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
	} else {
		send(coord, PoolStatsReq{ReplyTo: me, Tok: tok})
		__xar_msg := alRecvTimeout(5000) // recv-match
		if __xar_msg == nil {
			return makeHttppoolstats(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(PoolStatsRes); ok {
				t0 := __xar_v.Tok
				_ = t0
				st := __xar_v.Stats
				_ = st
				if (t0 == tok) {
					return st
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Gracefully close all idle HTTP/1.1, HTTPS, and H2 connections, drain in-flight requests without leaking fds,
// and stop the pool coordinator.
// !caps: (!io !actors)
func httpPoolClose(pool HttpPool) bool {
	coord := httppoolCoord(pool)
	tok := nextTok(pool)
	var me AlPid[PoolReply] = self()
	monitor(coord)
	if (tok < 0) {
		return true
	} else {
		send(coord, PoolClose{ReplyTo: me, Tok: tok})
		ok := func() any {
			__xar_msg := alRecvTimeout(10000) // recv-match
			if __xar_msg == nil {
				return nil
			} else {
				__xar_m := alAt(__xar_msg, 1)
				if __xar_v, ok := __xar_m.(PoolAck); ok {
					t0 := __xar_v.Tok
					_ = t0
					ok0 := __xar_v.Ok
					_ = ok0
					if (t0 == tok) {
						{
							__xar_msg_2 := alRecvTimeout(5000) // recv-match
							if __xar_msg_2 == nil {
								_ = nil
							} else {
								__xar_m_2 := alAt(__xar_msg_2, 1)
								if ((alIsPair(__xar_m_2) &&
										(alHead(__xar_m_2) == alSym("down")) &&
										(alIsPair(alTail(__xar_m_2)) &&
											(alIsPair(alTail(alTail(__xar_m_2))) && (alTail(alTail(alTail(__xar_m_2))) == nil)))) &&
									func() bool { p := alHead(alTail(__xar_m_2)); _ = p; return alEqual(p, coord) }()) {
									p := alHead(alTail(__xar_m_2))
									_ = p
									_ = true
								}
							}
						}
						return ok0
					}
				}
				if (alIsPair(__xar_m) &&
					(alHead(__xar_m) == alSym("down")) &&
					(alIsPair(alTail(__xar_m)) &&
						(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
					p := alHead(alTail(__xar_m))
					_ = p
					if alEqual(p, coord) {
						return true
					}
				}
				return nil
			}
		}()
		send(httppoolTokGen(pool), TokStop{})
		return ok
	}
}

// Options of http-pool-request-pinned-ex: absolute monotonic deadline (net/acr-monotonic-ns), wire head cap
// (1..1 MiB, cumulative over interim heads), body cap (0 keeps 16 MiB) and no-reuse (fresh, closed after use).
type HttpPoolReqOpts struct {
	DeadlineNs int64
	MaxHeaderBytes int64
	MaxResponseBytes int64
	NoReuse bool
}

func makeHttppoolreqopts(deadlineNs int64, maxHeaderBytes int64, maxResponseBytes int64, noReuse bool) HttpPoolReqOpts {
	return HttpPoolReqOpts{DeadlineNs: deadlineNs, MaxHeaderBytes: maxHeaderBytes, MaxResponseBytes: maxResponseBytes, NoReuse: noReuse}
}

// Typed pinned response: status, raw header lines in wire order, the final head's raw byte count and the body.
type HttpPoolRespEx struct {
	Status int64
	HeaderList []struct{ Head string; Tail string }
	HeadBytes int64
	Body string
}

func makeHttppoolrespex(status int64, headerList []struct{ Head string; Tail string }, headBytes int64, body string) HttpPoolRespEx {
	return HttpPoolRespEx{Status: status, HeaderList: headerList, HeadBytes: headBytes, Body: body}
}

// Typed pinned failure. PoolErrTrust is a pre-I/O TLS policy refusal; PoolErrTlsOrConnect is every nil of the
// TLS connector (never retried); only plaintext dials report PoolErrConnect. PoolErrReset0 means no response byte
// arrived, unlike PoolErrReset. PoolErrBusy means all retained origin slots are in use.
type HttpPoolErr interface {
	isHttpPoolErr()
}

type PoolErrInvalid struct {
	Why string
}

func (PoolErrInvalid) isHttpPoolErr() {}

type PoolErrTrust struct{}

func (PoolErrTrust) isHttpPoolErr() {}

type PoolErrConnect struct{}

func (PoolErrConnect) isHttpPoolErr() {}

type PoolErrTlsOrConnect struct{}

func (PoolErrTlsOrConnect) isHttpPoolErr() {}

type PoolErrReset0 struct{}

func (PoolErrReset0) isHttpPoolErr() {}

type PoolErrReset struct{}

func (PoolErrReset) isHttpPoolErr() {}

type PoolErrTimeout struct{}

func (PoolErrTimeout) isHttpPoolErr() {}

type PoolErrHeadTooLarge struct{}

func (PoolErrHeadTooLarge) isHttpPoolErr() {}

type PoolErrBodyTooLarge struct{}

func (PoolErrBodyTooLarge) isHttpPoolErr() {}

type PoolErrProtocol struct {
	Why string
}

func (PoolErrProtocol) isHttpPoolErr() {}

type PoolErrBusy struct{}

func (PoolErrBusy) isHttpPoolErr() {}

type PoolErrClosed struct{}

func (PoolErrClosed) isHttpPoolErr() {}

// Default pinned-ex options: deadline timeout-ms from now (clamped to 1..86400000 ms), 64 KiB head cap,
// 16 MiB body cap, reuse allowed.
// !caps: !io
func httpPoolReqOptsDefault(timeoutMs int64) HttpPoolReqOpts {
	return makeHttppoolreqopts(
		alWrap((net.acrMonotonicNs() + alWrap((clampPos(timeoutMs, 10000, 1, 86400000) * 1000000)))),
		65536,
		16777216,
		nil,
	)
}

// HttpPoolErr of a failed -ex read outcome.
// local
func readErr(r hc.Httpreadex) HttpPoolErr {
	tg := hc.httpreadexTag(r)
	if alEq(tg, alSym("timeout")) {
		return PoolErrTimeout{}
	} else if alEq(tg, alSym("head-too-large")) {
		return PoolErrHeadTooLarge{}
	} else if alEq(tg, alSym("body-too-large")) {
		return PoolErrBodyTooLarge{}
	} else if alEq(tg, alSym("closed")) {
		return PoolErrClosed{}
	} else if alEq(tg, alSym("reset0")) {
		return PoolErrReset0{}
	} else if alEq(tg, alSym("reset")) {
		return PoolErrReset{}
	} else {
		return PoolErrProtocol{Why: hc.httpreadexWhy(r)}
	}
}

// Write wire[i..] to fd in slices of at most 16 KiB, the deadline checked before each slice: t iff all were sent.
// local
// !caps: !io
func writeSlicesDl(fd int64, wire string, i int64, dl int64) bool {
	if (i >= alLen(wire)) {
		return true
	} else {
		left := msLeft(dl)
		j := func() any { if (alWrap((i + 16384)) < alLen(wire)) { return alWrap((i + 16384)) }; return alLen(wire) }()
		nw := func() any { if (left <= 0) { return nil }; return net.acrTcpWriteOpt(fd, alSub(wire, i, j), left) }()
		if ((!(nw == nil)) && (nw == alWrap((j - i)))) {
			return writeSlicesDl(fd, wire, j, dl)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Outcome of a failed request write on src: 'reset0 (no response byte arrived) or 'timeout.
// local
// !caps: !io
func writeFail(src hp.Dlsrc, dl int64) hc.Httpreadex {
	return hc.makeHttpreadex(
		func() any { if (msLeft(dl) <= 0) { return alSym("timeout") }; return alSym("reset0") }(),
		"write failed",
		nil,
		"",
		src,
	)
}

// One request and response on src before dl.
// local
// !caps: !io
func exchangeEx(src hp.Dlsrc, wire string, method string, dl int64, mh int64, mb int64) hc.Httpreadex {
	_ = src
	if false {
		if alTruthy(writeSlicesDl(fd, wire, 0, dl)) {
			return hc.readHttpResponseEx(src, "", method, dl, mh, mb)
		} else {
			return writeFail(src, dl)
		}
	}
	if false {
		c2 := tls.acrTlsWriteDeadline(c, wire, dl)
		if (c2 == nil) {
			return writeFail(src, dl)
		} else {
			return hc.tlsReadHttpResponseEx(c2, "", method, dl, mh, mb)
		}
	}
	panic("non-exhaustive")
}

// Close the connection of src (TLS close_notify best effort).
// local
// !caps: (!io !try)
func closeSrc(src hp.Dlsrc) bool {
	_ = src
	if false {
		return net.acrTcpClose(fd)
	}
	if false {
		_ = xaTry(
			func() bool {
				return tls.acrTlsClose(c)
			},
		)
		return true
	}
	panic("non-exhaustive")
}

// Return src to the idle set when keep, else close it, then release the checkout slot (with any TLS ticket).
// local
// !caps: (!io !actors !try)
func releaseEx(coord AlPid[PoolCmd], origin string, src hp.Dlsrc, keep bool, connected bool, resumed bool, tkt string, idleNs int64, me AlPid[PoolReply], tok int64) bool {
	exp := alWrap((net.acrMonotonicNs() + idleNs))
	var ic *IdleConn = func() any {
		if alTruthy(keep) {
			_ = src
			if false {
				return IdleTcp{Fd: fd, ExpiresNs: exp}
			}
			if false {
				return IdleTls{Conn: c, ExpiresNs: exp}
			}
			return nil
		} else {
			return nil
		}
	}()
	if (ic == nil) {
		closeSrc(src)
	}
	return sendReleaseH1(coord, origin, ic, connected, resumed, nil, tkt, me, tok)
}

// Typed result of a finished exchange, releasing its connection (pooled only when ok, keep-alive and reusable); a
// no-reuse exchange stores no TLS session ticket, so no-reuse callers never share resumption state.
// local
// !caps: (!io !actors !try)
func finishEx(coord AlPid[PoolCmd], origin string, r hc.Httpreadex, reuse bool, connected bool, resumed bool, tkt0 string, idleNs int64, me AlPid[PoolReply], tok int64) res.Result[HttpPoolRespEx, HttpPoolErr] {
	src := hc.httpreadexSrc(r)
	rp := hc.httpreadexResp(r)
	tkt := func() any {
		if (!alTruthy(reuse)) {
			return ""
		} else {
			_ = src
			if false {
				t1 := tls.acrTlsTakeTicket(c)
				if (alLen(t1) > 0) {
					return t1
				} else {
					return tkt0
				}
			}
			return tkt0
		}
	}()
	releaseEx(
		coord,
		origin,
		src,
		alAnd(
			reuse,
			func() any {
				return alAnd((!(rp == nil)), func() any { return hc.httprespexKeepAlive(rp) })
			},
		),
		connected,
		resumed,
		tkt,
		idleNs,
		me,
		tok,
	)
	if (rp == nil) {
		return res.err(readErr(r))
	} else {
		return res.ok(
			makeHttppoolrespex(
				hc.httprespexStatus(rp),
				hc.httprespexHeaderList(rp),
				hc.httprespexHeadBytes(rp),
				hc.httprespexBody(rp),
			),
		)
	}
}

// Fresh connection and exchange: http dials under the deadline (nil is PoolErrConnect); https gives the TLS
// connector min(remaining, 15 s) as 'timeout-ms, and every nil it returns is PoolErrTlsOrConnect. A no-reuse
// request never offers a cached PSK ticket.
// local
// !caps: (!io !fs-ro !actors !try)
func freshEx(coord AlPid[PoolCmd], origin string, httpsP bool, ip string, port int64, topts map[AlSym]string, tkt string, wire string, method string, o HttpPoolReqOpts, mb int64, idleNs int64, me AlPid[PoolReply], tok int64) res.Result[HttpPoolRespEx, HttpPoolErr] {
	dl := httppoolreqoptsDeadlineNs(o)
	expired := (msLeft(dl) <= 0)
	mh := httppoolreqoptsMaxHeaderBytes(o)
	top := func() any {
		if alTruthy(httpsP) {
			return buildTlsOpts(
				topts,
				nil,
				func() any { if alTruthy(httppoolreqoptsNoReuse(o)) { return "" }; return tkt }(),
				"http/1.1",
			)
		} else {
			return nil
		}
	}()
	tlsDl := alWrap((net.acrMonotonicNs() + 15000000000))
	dialDl := func() any { if (alTruthy(httpsP) && (tlsDl < dl)) { return tlsDl }; return dl }()
	src := openH1(coord, origin, me, tok, ip, port, top, dialDl)
	if (src == nil) {
		sendReleaseH1(coord, origin, nil, nil, nil, nil, "", me, tok)
		return res.err(
			func() any {
				if alTruthy(expired) {
					return PoolErrTimeout{}
				} else if alTruthy(httpsP) {
					return PoolErrTlsOrConnect{}
				} else if (msLeft(dl) <= 0) {
					return PoolErrTimeout{}
				} else {
					return PoolErrConnect{}
				}
			}(),
		)
	} else {
		return finishEx(
			coord,
			origin,
			exchangeEx(src, wire, method, dl, mh, mb),
			(!alTruthy(httppoolreqoptsNoReuse(o))),
			true,
			func() any {
				_ = src
				if false {
					return tls.acrTlsResumed(c)
				}
				return nil
			}(),
			"",
			idleNs,
			me,
			tok,
		)
	}
}

// Exchange on a pooled connection; a 0-byte stale keep-alive EOF or reset of an idempotent request is retried once
// on a fresh connection under the same deadline and checkout slot.
// local
// !caps: (!io !fs-ro !actors !try)
func reusedEx(coord AlPid[PoolCmd], origin string, httpsP bool, ip string, port int64, topts map[AlSym]string, tkt string, src hp.Dlsrc, wire string, method string, o HttpPoolReqOpts, mb int64, idleNs int64, me AlPid[PoolReply], tok int64) res.Result[HttpPoolRespEx, HttpPoolErr] {
	dl := httppoolreqoptsDeadlineNs(o)
	r := exchangeEx(src, wire, method, dl, httppoolreqoptsMaxHeaderBytes(o), mb)
	tg := hc.httpreadexTag(r)
	if ((alEq(tg, alSym("closed")) || alEq(tg, alSym("reset0"))) &&
		alTruthy(idempotentMethodP(method)) &&
		(msLeft(dl) > 0)) {
		closeSrc(hc.httpreadexSrc(r))
		return freshEx(coord, origin, httpsP, ip, port, topts, tkt, wire, method, o, mb, idleNs, me, tok)
	} else {
		return finishEx(coord, origin, r, true, nil, nil, tkt, idleNs, me, tok)
	}
}

// Checkout under the absolute deadline (a timed-out wait is withdrawn by token and a late grant fenced) and dispatch.
// A closed pool (token allocator or coordinator gone) answers PoolErrClosed at once, before the deadline check.
// local
// !caps: (!io !fs-ro !actors !try)
func pinnedExRun(pool HttpPool, origin string, httpsP bool, ip string, port int64, topts map[AlSym]string, wire string, method string, o HttpPoolReqOpts, mb int64) res.Result[HttpPoolRespEx, HttpPoolErr] {
	coord := httppoolCoord(pool)
	idleNs := alWrap((httppooloptsMaxIdleMs(httppoolOpts(pool)) * 1000000))
	live := alAnd(__acr_rt_pid_alive(httppoolTokGen(pool)), func() any { return __acr_rt_pid_alive(coord) })
	tok := func() any { if alTruthy(live) { return nextTok(pool) }; return -1 }()
	wMs := msLeft(httppoolreqoptsDeadlineNs(o))
	var me AlPid[PoolReply] = self()
	if ((tok < 0) ||
		(wMs <= 0) ||
		(!(alTruthy(safeSend(coord, PoolCheckout{Origin: origin, H2P: nil, ReplyTo: me, Tok: tok}))))) {
		return res.err(func() any { if ((tok < 0) || (wMs > 0)) { return PoolErrClosed{} }; return PoolErrTimeout{} }())
	} else {
		__xar_m := func() any {
			__xar_msg := alRecvTimeout(wMs) // recv-match
			if __xar_msg == nil {
				safeSend(coord, PoolWaitCancel{Origin: origin, H2P: nil, ReplyTo: me, Tok: tok})
				drainCancelH1(coord, origin, idleNs, me, tok)
				return CheckoutDenied{Tok: tok, Reason: "checkout timeout"}
			} else {
				__xar_m := alAt(__xar_msg, 1)
				if __xar_v, ok := __xar_m.(CheckoutTcp); ok {
					t0 := __xar_v.Tok
					_ = t0
					fd := __xar_v.Fd
					_ = fd
					if (t0 == tok) {
						return CheckoutTcp{Tok: t0, Fd: fd}
					}
				}
				if __xar_v, ok := __xar_m.(CheckoutTls); ok {
					t0 := __xar_v.Tok
					_ = t0
					c := __xar_v.Conn
					_ = c
					tkt := __xar_v.Ticket
					_ = tkt
					if (t0 == tok) {
						return CheckoutTls{Tok: t0, Conn: c, Ticket: tkt}
					}
				}
				if __xar_v, ok := __xar_m.(CheckoutFresh); ok {
					t0 := __xar_v.Tok
					_ = t0
					tkt := __xar_v.Ticket
					_ = tkt
					if (t0 == tok) {
						return CheckoutFresh{Tok: t0, Ticket: tkt}
					}
				}
				if __xar_v, ok := __xar_m.(CheckoutDenied); ok {
					t0 := __xar_v.Tok
					_ = t0
					r := __xar_v.Reason
					_ = r
					if (t0 == tok) {
						return CheckoutDenied{Tok: t0, Reason: r}
					}
				}
				return nil
			}
		}()
		if __xar_v, ok := __xar_m.(CheckoutFresh); ok {
			tkt := __xar_v.Ticket
			_ = tkt
			return freshEx(coord, origin, httpsP, ip, port, topts, tkt, wire, method, o, mb, idleNs, me, tok)
		}
		if __xar_v, ok := __xar_m.(CheckoutTcp); ok {
			fd := __xar_v.Fd
			_ = fd
			return reusedEx(
				coord,
				origin,
				httpsP,
				ip,
				port,
				topts,
				"",
				hp.dlfd(fd),
				wire,
				method,
				o,
				mb,
				idleNs,
				me,
				tok,
			)
		}
		if __xar_v, ok := __xar_m.(CheckoutTls); ok {
			c := __xar_v.Conn
			_ = c
			tkt := __xar_v.Ticket
			_ = tkt
			return reusedEx(
				coord,
				origin,
				httpsP,
				ip,
				port,
				topts,
				tkt,
				hp.dltls(c),
				wire,
				method,
				o,
				mb,
				idleNs,
				me,
				tok,
			)
		}
		if __xar_v, ok := __xar_m.(CheckoutDenied); ok {
			r := __xar_v.Reason
			_ = r
			return res.err(
				func() any {
					if alEqual(r, "checkout timeout") {
						return PoolErrTimeout{}
					} else if alEqual(r, "origin capacity") {
						return PoolErrBusy{}
					} else {
						return PoolErrClosed{}
					}
				}(),
			)
		}
		return res.err(PoolErrClosed{})
	}
}

// http-pool-request-pinned with one absolute deadline, a wire head cap and typed errors (HTTP/1.1 schemes "http" and
// "https"): every dial, checkout, read, plaintext write slice and TLS write batch stops at o's deadline-ns (only the
// TLS handshake connector is bounded by min(remaining, 15 s)), 101 is refused, and the raw header list is returned.
// With no-reuse the connection is fresh and closed after the response. Validation happens before any I/O.
// !caps: (!io !fs-ro !actors !try)
func httpPoolRequestPinnedEx(pool HttpPool, scheme string, d HttpPoolDial, port int64, method string, path string, headers map[string]string, body string, o HttpPoolReqOpts) res.Result[HttpPoolRespEx, HttpPoolErr] {
	code := httpPoolDialError(pool, scheme, d, port)
	reqPath := func() any { if (alLen(path) > 0) { return path }; return "/" }()
	mh := httppoolreqoptsMaxHeaderBytes(o)
	mb0 := httppoolreqoptsMaxResponseBytes(o)
	cap0 := httppooldialMaxResponseBytes(d)
	mb := func() any {
		a := func() any { if (mb0 > 0) { return mb0 }; return 16777216 }()
		if ((cap0 > 0) && (cap0 < a)) {
			return cap0
		} else {
			return a
		}
	}()
	if (alEqual(code, "ERR_POOL_SNI") ||
		alEqual(code, "ERR_POOL_TLS_INSECURE") ||
		alEqual(code, "ERR_POOL_TLS_TRUST")) {
		return res.err(PoolErrTrust{})
	} else if (!(alEqual(code, ""))) {
		return res.err(PoolErrInvalid{Why: code})
	} else if (!(alEqual(scheme, "http") || alEqual(scheme, "https"))) {
		return res.err(PoolErrInvalid{Why: "ERR_POOL_SCHEME"})
	} else if (!(alTruthy(hp.httpTokenRangeP(method, 0, alLen(method))) &&
		(!(alEqual(method, "CONNECT"))) &&
		alTruthy(hp.wireAtomP(reqPath)) &&
		alTruthy(poolH1HeadersSafeP(headers, mapKeys(headers))))) {
		return res.err(PoolErrInvalid{Why: "ERR_POOL_REQUEST"})
	} else if ((mh < 64) || (mh > 1048576) || (mb0 < 0) || (mb0 > 1073741824) || (mb > 1073741824)) {
		return res.err(PoolErrInvalid{Why: "ERR_POOL_LIMIT"})
	} else if (msLeft(httppoolreqoptsDeadlineNs(o)) <= 0) {
		return res.err(PoolErrTimeout{})
	} else {
		auth := httppooldialAuthority(d)
		ip := httppooldialDialIp(d)
		to_2 := alDel(buildTlsOpts(httppooloptsTlsOpts(httppoolOpts(pool)), httppooldialTlsOpts(d), "", ""), alSym("session-ticket"))
		topts := alPut(to_2, alSym("sni"), alHead(hc.httpAuthoritySplit(auth)))
		nr := httppoolreqoptsNoReuse(o)
		origin := alCat(dialOriginKey(scheme, ip, port, auth, httppooldialPartitionKey(d), topts, mb), func() any { if alTruthy(nr) { return "#no-reuse" }; return "#ex" }())
		wire := hc.formatHttpRequestWire(
			ip,
			port,
			method,
			reqPath,
			alPut(stripHostHeaders(headers, mapKeys(headers), map[any]any{}), "Host", auth),
			body,
			(!alTruthy(nr)),
		)
		return pinnedExRun(pool, origin, alEqual(scheme, "https"), ip, port, topts, wire, method, o, mb)
	}
}

