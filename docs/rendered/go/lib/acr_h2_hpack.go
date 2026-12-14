// [Alien pure view (go) | 75 fns, 8 structs | 0 effectful]
package acr_h2_hpack

// Alien semantics helpers used below
type AlPair struct {
	Head any
	Tail any
}

func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
func alAnd(a any, b func() any) any { if alTruthy(a) { return b() }; return nil }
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
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }
func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }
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
func alVecRef(v any, i int64) any { return alAt(v, i) }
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

// module acr_h2_hpack

// export: h2frame, make-h2frame, h2frame-ftype, h2frame-flags, h2frame-stream-id, h2frame-payload, hpintok, hpinterr, hpackctx, hpdecok, hpdecerr, h2settingsvals, make-h2settingsvals, h2settingsvals-ok, h2settingsvals-err-code, h2settingsvals-hdr-tbl, h2settingsvals-init-win, h2settingsvals-max-frame, h2settingsvals-max-streams, h2settingsvals-min-hdr-tbl, h2settingsvals-peak-init-win, acr-h2-preface, read-u24-be, read-u32-be, read-u31-be, parse-dec, fx-min, fx-max, acr-h2-encode-frame, validate-h2-frame, acr-h2-frame-settings, acr-h2-frame-settings-ack, acr-h2-frame-ping, acr-h2-frame-goaway, acr-h2-frame-rst-stream, acr-h2-frame-window-update, strip-data-padding, strip-headers-envelope, parse-settings-loop, parse-settings-for-role, acr-h2-hpack-int-encode, hpack-int-decode, acr-h2-huffman-encode, acr-h2-huffman-decode, acr-h2-hpack-new, acr-h2-hpack-set-max-size, acr-h2-hpack-set-proto-max, acr-h2-hpack-encode, acr-h2-max-header-list, hpack-decode-block, acr-h2-default-max-body, acr-h2-max-conn-buffer, acr-h2-max-pending-ctl, acr-h2-max-ctl-frames, acr-h2-reader-window, hpackctx-entries, hpackctx-size, hpackctx-max-size, hpintres, hpackstrres, hpdecres, h2hufftable, hufftrieacc

// Decoded RFC 9113 HTTP/2 frame header and payload bytes.
type H2Frame struct {
	Ftype int64
	Flags int64
	StreamId int64
	Payload string
}

func makeH2frame(ftype int64, flags int64, streamId int64, payload string) H2Frame {
	return H2Frame{Ftype: ftype, Flags: flags, StreamId: streamId, Payload: payload}
}

// Internal result of decoding an HPACK prefix-coded integer (mirrors HpackIntRes).
type HpIntRes interface {
	isHpIntRes()
}

type HpIntOk struct {
	Val int64
	NextPos int64
}

func (HpIntOk) isHpIntRes() {}

type HpIntErr struct {
	Detail string
}

func (HpIntErr) isHpIntRes() {}

// Result of decoding an HPACK string literal (value and next byte offset).
type HpackStrRes interface {
	isHpackStrRes()
}

type HpackStrOk struct {
	Val string
	NextPos int64
}

func (HpackStrOk) isHpackStrRes() {}

type HpackStrErr struct {
	Detail string
}

func (HpackStrErr) isHpackStrRes() {}

// RFC 7541 HPACK dynamic table state stored as an O(1)-indexed sequence map [tail..head) (head - 1 is newest).
type HpackCtx struct {
	Table map[int64]struct{ Head string; Tail string }
	Tail int64
	Head int64
	Size int64
	MaxSize int64
	ProtoMaxSize int64
	Huff H2HuffTable
	PendingUpd int64
	StaticNames map[string]int64
}

func makeHpackctx(table map[int64]struct{ Head string; Tail string }, tail int64, head int64, size int64, maxSize int64, protoMaxSize int64, huff H2HuffTable, pendingUpd int64, staticNames map[string]int64) HpackCtx {
	return HpackCtx{Table: table, Tail: tail, Head: head, Size: size, MaxSize: maxSize, ProtoMaxSize: protoMaxSize, Huff: huff, PendingUpd: pendingUpd, StaticNames: staticNames}
}

// Internal result of decoding an HPACK header block (mirrors HpackDecodeRes).
type HpDecRes interface {
	isHpDecRes()
}

type HpDecOk struct {
	Headers []struct{ Head string; Tail string }
	Ctx HpackCtx
}

func (HpDecOk) isHpDecRes() {}

type HpDecErr struct {
	Detail string
}

func (HpDecErr) isHpDecRes() {}

// Parsed SETTINGS frame values threaded across updates, tracking minimum HEADER_TABLE_SIZE and
// peak INITIAL_WINDOW_SIZE across duplicate entries in one frame (RFC 9113 Section 6.5.3).
type H2SettingsVals struct {
	Ok bool
	ErrCode int64
	HdrTbl int64
	InitWin int64
	MaxFrame int64
	MaxStreams int64
	MinHdrTbl int64
	PeakInitWin int64
}

func makeH2settingsvals(ok bool, errCode int64, hdrTbl int64, initWin int64, maxFrame int64, maxStreams int64, minHdrTbl int64, peakInitWin int64) H2SettingsVals {
	return H2SettingsVals{Ok: ok, ErrCode: errCode, HdrTbl: hdrTbl, InitWin: initWin, MaxFrame: maxFrame, MaxStreams: maxStreams, MinHdrTbl: minHdrTbl, PeakInitWin: peakInitWin}
}

// Precomputed RFC 7541 Appendix B Huffman encode/decode tables.
type H2HuffTable struct {
	Codes []int64
	Lens []int64
	TrieLeft []int64
	TrieRight []int64
	TrieSym []int64
}

func makeH2hufftable(codes []int64, lens []int64, trieLeft []int64, trieRight []int64, trieSym []int64) H2HuffTable {
	return H2HuffTable{Codes: codes, Lens: lens, TrieLeft: trieLeft, TrieRight: trieRight, TrieSym: trieSym}
}

// State threaded while inserting symbols into the Huffman binary decode trie.
type HuffTrieAcc struct {
	Left []int64
	Right []int64
	Syms []int64
	Alloc int64
}

func makeHufftrieacc(left []int64, right []int64, syms []int64, alloc int64) HuffTrieAcc {
	return HuffTrieAcc{Left: left, Right: right, Syms: syms, Alloc: alloc}
}

// Return the 24-byte RFC 9113 client connection preface.
func acrH2Preface() string {
	return "PRI * HTTP/2.0\r\n\r\nSM\r\n\r\n"
}

// Encode an unsigned 16-bit integer as 2 big-endian bytes.
// local
func u16Be(v int64) string {
	return bytesConcat([]any{bytesByte((alShr(v, 8) & 255)), bytesByte((v & 255))})
}

// Reverse an unsigned 32-bit word for network-order reads and writes.
// local
func swapU32(v int64) int64 {
	return (alWrap(alShl((v & 255), 24)) | (alWrap(alShl((v & 65280), 8)) | ((alShr(v, 8) & 65280) | (alShr(v, 24) & 255))))
}

// Encode an unsigned 32-bit integer as 4 big-endian bytes.
// local
func u32Be(v int64) string {
	return bytesU32(swapU32(v))
}

// Read an unsigned 16-bit big-endian integer from s at offset off.
// local
func readU16Be(s string, off int64) int64 {
	return (alWrap(alShl(alAt(s, off), 8)) | alAt(s, alWrap((off + 1))))
}

// Read an unsigned 24-bit big-endian integer from s at offset off.
func readU24Be(s string, off int64) int64 {
	return (alWrap(alShl(alAt(s, off), 16)) | (alWrap(alShl(alAt(s, alWrap((off + 1))), 8)) | alAt(s, alWrap((off + 2)))))
}

// Read an unsigned 32-bit big-endian integer from s at offset off.
func readU32Be(s string, off int64) int64 {
	return swapU32(bytesU32At(s, off))
}

// Read a 31-bit big-endian integer (masking the reserved MSB) from s at offset off.
func readU31Be(s string, off int64) int64 {
	return (readU32Be(s, off) & 2147483647)
}

// Parse a non-negative ASCII decimal integer string, returning -1 on invalid input.
// local
func parseDecLoop(s string, i int64, n int64, acc int64) int64 {
	if (i >= n) {
		return acc
	} else {
		c := alAt(s, i)
		if ((c < 48) || (c > 57)) {
			return -1
		} else {
			return parseDecLoop(s, alWrap((i + 1)), n, alWrap((alWrap((acc * 10)) + alWrap((c - 48)))))
		}
	}
}

// Parse a non-empty ASCII decimal string into an integer, or -1 if malformed.
func parseDec(s string) int64 {
	n := alLen(s)
	if ((n <= 0) || (n > 12)) {
		return -1
	} else {
		return parseDecLoop(s, 0, n, 0)
	}
}

// Return the smaller of two fixnums.
func fxMin(a int64, b int64) int64 {
	if (a < b) {
		return a
	} else {
		return b
	}
}

// Return the larger of two fixnums.
func fxMax(a int64, b int64) int64 {
	if (a > b) {
		return a
	} else {
		return b
	}
}

// Encode one RFC 9113 frame with 9-byte header (24-bit len, 8-bit type, 8-bit flags, 31-bit stream ID).
func acrH2EncodeFrame(ftype int64, flags int64, streamId int64, payload string) string {
	plen := alLen(payload)
	sid := (streamId & 2147483647)
	return alCat(u32Be((alWrap(alShl((plen & 16777215), 8)) | (ftype & 255))), bytesByte((flags & 255)), u32Be(sid), payload)
}

// Validate padding length inside a PADDED DATA or HEADERS payload, returning t if valid.
// local
func validatePaddedPayload(ftype int64, flags int64, payload string) bool {
	plen := alLen(payload)
	isPadded := (!((flags & 8) == 0))
	isPrio := ((ftype == 1) && (!((flags & 32) == 0)))
	prioBytes := func() any { if alTruthy(isPrio) { return 5 }; return 0 }()
	if (!alTruthy(isPadded)) {
		return (plen >= prioBytes)
	} else if (plen < alWrap((1 + prioBytes))) {
		return nil
	} else {
		padLen := alAt(payload, 0)
		return (alWrap((1 + alWrap((prioBytes + padLen)))) <= plen)
	}
}

// Validate RFC 9113 stream ID, length, and flag constraints for one decoded frame.
func validateH2Frame(frame H2Frame) *struct{ Head int64; Tail string } {
	ftype := h2frameFtype(frame)
	flags := h2frameFlags(frame)
	sid := h2frameStreamId(frame)
	payload := h2framePayload(frame)
	plen := alLen(h2framePayload(frame))
	if (ftype == 0) {
		if (sid == 0) {
			return alCons(1, "DATA frame on stream 0")
		} else if (!(alTruthy(validatePaddedPayload(0, flags, payload)))) {
			return alCons(1, "DATA pad length exceeds payload")
		} else {
			return nil
		}
	} else if (ftype == 1) {
		if (sid == 0) {
			return alCons(1, "HEADERS frame on stream 0")
		} else if (!(alTruthy(validatePaddedPayload(1, flags, payload)))) {
			return alCons(1, "HEADERS pad/priority exceeds payload")
		} else if ((!((flags & 32) == 0)) &&
			(readU31Be(payload, func() any { if (!((flags & 8) == 0)) { return 1 }; return 0 }()) == sid)) {
			return alCons(1, "HEADERS stream cannot depend on itself")
		} else {
			return nil
		}
	} else if (ftype == 2) {
		if (sid == 0) {
			return alCons(1, "PRIORITY frame on stream 0")
		} else if (!(plen == 5)) {
			return alCons(6, "PRIORITY frame length must be 5")
		} else if (readU31Be(payload, 0) == sid) {
			return alCons(1, "PRIORITY stream cannot depend on itself")
		} else {
			return nil
		}
	} else if (ftype == 3) {
		if (sid == 0) {
			return alCons(1, "RST_STREAM frame on stream 0")
		} else if (!(plen == 4)) {
			return alCons(6, "RST_STREAM frame length must be 4")
		} else {
			return nil
		}
	} else if (ftype == 4) {
		ack := (!((flags & 1) == 0))
		if (!(sid == 0)) {
			return alCons(1, "SETTINGS frame on non-zero stream")
		} else if (alTruthy(ack) && (!(plen == 0))) {
			return alCons(6, "SETTINGS ACK must have zero length")
		} else if (!(alMod(plen, 6) == 0)) {
			return alCons(6, "SETTINGS length must be a multiple of 6")
		} else {
			return nil
		}
	} else if (ftype == 5) {
		padded := (!((flags & 8) == 0))
		hdr := func() any { if alTruthy(padded) { return 5 }; return 4 }()
		if (sid == 0) {
			return alCons(1, "PUSH_PROMISE frame on stream 0")
		} else if (plen < hdr) {
			return alCons(6, "PUSH_PROMISE frame too short")
		} else if (alTruthy(padded) && (alWrap((hdr + alAt(payload, 0))) > plen)) {
			return alCons(1, "PUSH_PROMISE padding exceeds payload")
		} else if (readU31Be(payload, func() any { if alTruthy(padded) { return 1 }; return 0 }()) == 0) {
			return alCons(1, "PUSH_PROMISE promised stream ID is 0")
		} else {
			return nil
		}
	} else if (ftype == 6) {
		if (!(sid == 0)) {
			return alCons(1, "PING frame on non-zero stream")
		} else if (!(plen == 8)) {
			return alCons(6, "PING frame length must be 8")
		} else {
			return nil
		}
	} else if (ftype == 7) {
		if (!(sid == 0)) {
			return alCons(1, "GOAWAY frame on non-zero stream")
		} else if (plen < 8) {
			return alCons(6, "GOAWAY frame length must be >= 8")
		} else {
			return nil
		}
	} else if (ftype == 8) {
		if (!(plen == 4)) {
			return alCons(6, "WINDOW_UPDATE frame length must be 4")
		} else if (readU31Be(payload, 0) == 0) {
			return alCons(1, "WINDOW_UPDATE increment must be > 0")
		} else {
			return nil
		}
	} else if (ftype == 9) {
		if (sid == 0) {
			return alCons(1, "CONTINUATION frame on stream 0")
		} else {
			panic("non-exhaustive")
		}
	} else {
		return nil
	}
}

// Encode a list of (id . value) settings pairs into a SETTINGS frame payload.
// local
func encodeSettingsLoop(pairs []struct{ Head int64; Tail int64 }, acc []string) string {
	if (pairs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		p := alHead(pairs)
		chunk := alCat(u16Be(alHead(p)), u32Be(alTail(p)))
		return encodeSettingsLoop(alTail(pairs), alCons(chunk, acc))
	}
}

// Build a SETTINGS frame from a list of (setting-id . value) pairs.
func acrH2FrameSettings(pairs []struct{ Head int64; Tail int64 }) string {
	return acrH2EncodeFrame(4, 0, 0, encodeSettingsLoop(pairs, nil))
}

// Build an empty SETTINGS ACK frame.
func acrH2FrameSettingsAck() string {
	return acrH2EncodeFrame(4, 1, 0, "")
}

// Build a PING (ack=nil) or PING ACK (ack=t) frame with an 8-byte opaque payload.
func acrH2FramePing(opaque8 string, ack bool) string {
	n := alLen(opaque8)
	p8 := func() any {
		if (n == 8) {
			return opaque8
		} else if (n > 8) {
			return alSub(opaque8, 0, 8)
		} else {
			return alCat(opaque8, alSub(alCat(bytesU32(0), bytesU32(0)), 0, alWrap((8 - n))))
		}
	}()
	return acrH2EncodeFrame(6, func() any { if alTruthy(ack) { return 1 }; return 0 }(), 0, p8)
}

// Build a GOAWAY frame carrying last-stream-id, error-code, and optional debug bytes.
func acrH2FrameGoaway(lastSid int64, errCode int64, debug string) string {
	payload := alCat(u32Be((lastSid & 2147483647)), u32Be(errCode), debug)
	return acrH2EncodeFrame(7, 0, 0, payload)
}

// Build a RST_STREAM frame for stream-id with a 32-bit error code.
func acrH2FrameRstStream(sid int64, errCode int64) string {
	return acrH2EncodeFrame(3, 0, sid, u32Be(errCode))
}

// Build a WINDOW_UPDATE frame for stream-id (0 for connection) with a 31-bit increment.
func acrH2FrameWindowUpdate(sid int64, inc int64) string {
	return acrH2EncodeFrame(8, 0, sid, u32Be((inc & 2147483647)))
}

// Strip optional PADDED bytes from a DATA frame payload, failing closed to "" on malformed bounds.
func stripDataPadding(flags int64, payload string) string {
	if ((flags & 8) == 0) {
		return payload
	} else {
		plen := alLen(payload)
		if (plen < 1) {
			return ""
		} else {
			end := alWrap((plen - alAt(payload, 0)))
			if (end <= 1) {
				return ""
			} else {
				return alSub(payload, 1, end)
			}
		}
	}
}

// Strip optional PADDED and PRIORITY fields from a HEADERS frame payload, failing closed to "" on bad bounds.
func stripHeadersEnvelope(flags int64, payload string) string {
	plen := alLen(payload)
	isPadded := (!((flags & 8) == 0))
	isPrio := (!((flags & 32) == 0))
	start := alWrap((func() any { if alTruthy(isPadded) { return 1 }; return 0 }() + func() any { if alTruthy(isPrio) { return 5 }; return 0 }()))
	if (plen < start) {
		return ""
	} else {
		end := alWrap((plen - func() any { if alTruthy(isPadded) { return alAt(payload, 0) }; return 0 }()))
		if (end <= start) {
			return ""
		} else {
			return alSub(payload, start, end)
		}
	}
}

// Inner loop parsing validated 6-byte SETTINGS entries from payload[off..plen).
// local
func parseSettingsForRoleLoop(payload string, off int64, plen int64, st H2SettingsVals, fromServer bool) H2SettingsVals {
	if (off >= plen) {
		return st
	} else {
		id := readU16Be(payload, off)
		val := readU32Be(payload, alWrap((off + 2)))
		next := alWrap((off + 6))
		if (id == 1) {
			return parseSettingsForRoleLoop(
				payload,
				next,
				plen,
				h2settingsvalsWithMinHdrTbl(
					h2settingsvalsWithHdrTbl(st, val),
					fxMin(h2settingsvalsMinHdrTbl(st), val),
				),
				fromServer,
			)
		} else if (id == 2) {
			if ((val == 0) || ((!alTruthy(fromServer)) && (val == 1))) {
				return parseSettingsForRoleLoop(payload, next, plen, st, fromServer)
			} else {
				return makeH2settingsvals(nil, 1, 0, 0, 0, 0, 0, 0)
			}
		} else if (id == 3) {
			return parseSettingsForRoleLoop(payload, next, plen, h2settingsvalsWithMaxStreams(st, val), fromServer)
		} else if (id == 4) {
			if (val > 2147483647) {
				return makeH2settingsvals(nil, 3, 0, 0, 0, 0, 0, 0)
			} else {
				return parseSettingsForRoleLoop(
					payload,
					next,
					plen,
					h2settingsvalsWithPeakInitWin(
						h2settingsvalsWithInitWin(st, val),
						fxMax(h2settingsvalsPeakInitWin(st), val),
					),
					fromServer,
				)
			}
		} else if (id == 5) {
			if ((val < 16384) || (val > 16777215)) {
				return makeH2settingsvals(nil, 1, 0, 0, 0, 0, 0, 0)
			} else {
				return parseSettingsForRoleLoop(payload, next, plen, h2settingsvalsWithMaxFrame(st, val), fromServer)
			}
		} else {
			return parseSettingsForRoleLoop(payload, next, plen, st, fromServer)
		}
	}
}

// Parse and validate a SETTINGS payload into H2SettingsVals (RFC 9113 Section 6.5.2 and 6.5.3).
// When from-server is t, SETTINGS_ENABLE_PUSH must be 0 per Section 6.5.2.
func parseSettingsForRole(payload string, off int64, plen int64, st H2SettingsVals, fromServer bool) H2SettingsVals {
	if ((off < 0) ||
		(plen < off) ||
		(plen > alLen(payload)) ||
		(!(alMod(alWrap((plen - off)), 6) == 0))) {
		return makeH2settingsvals(nil, 6, 0, 0, 0, 0, 0, 0)
	} else {
		return parseSettingsForRoleLoop(payload, off, plen, st, fromServer)
	}
}

// Parse and validate a client SETTINGS payload into H2SettingsVals (RFC 9113 Section 6.5.2).
func parseSettingsLoop(payload string, off int64, plen int64, st H2SettingsVals) H2SettingsVals {
	return parseSettingsForRole(payload, off, plen, st, nil)
}

// Encode continuation octets of a multi-byte HPACK integer after the prefix byte.
// local
func hpackIntContLoop(rem int64, acc []string) string {
	if (rem < 128) {
		return bytesConcat(reverse(alCons(bytesByte(rem), acc)))
	} else {
		return hpackIntContLoop(alShr(rem, 7), alCons(bytesByte(((rem & 127) | 128)), acc))
	}
}

// Encode non-negative integer val using RFC 7541 N-bit prefix coding ORed with prefix-bits.
func acrH2HpackIntEncode(val int64, prefixBits int64, n int64) string {
	v := func() any { if (val < 0) { return 0 }; return val }()
	nb := func() any {
		if (n < 1) {
			return 1
		} else if (n > 8) {
			return 8
		} else {
			return n
		}
	}()
	maxP := alWrap((alWrap(alShl(1, nb)) - 1))
	if (v < maxP) {
		return bytesByte((prefixBits | v))
	} else {
		return hpackIntContLoop(alWrap((v - maxP)), []any{bytesByte((prefixBits | maxP))})
	}
}

// Decode continuation octets of a multi-byte HPACK integer with 31-bit overflow protection.
// local
func hpackIntDecLoop(s string, pos int64, end int64, acc int64, shift int64) HpIntRes {
	if (pos >= end) {
		return HpIntErr{Detail: "truncated HPACK integer"}
	} else {
		b := alAt(s, pos)
		low7 := (b & 127)
		if ((shift > 28) || ((shift == 28) && (low7 > 7))) {
			return HpIntErr{Detail: "HPACK integer overflow"}
		} else {
			nacc := alWrap((acc + alWrap(alShl(low7, shift))))
			if (nacc > 2147483647) {
				return HpIntErr{Detail: "HPACK integer exceeds 31-bit limit"}
			} else if ((b & 128) == 0) {
				return HpIntOk{Val: nacc, NextPos: alWrap((pos + 1))}
			} else {
				return hpackIntDecLoop(s, alWrap((pos + 1)), end, nacc, alWrap((shift + 7)))
			}
		}
	}
}

// Decode an RFC 7541 N-bit prefix-coded integer from s starting at pos (1 <= n <= 8, 0 <= pos < len s).
func hpackIntDecode(s string, pos int64, n int64) HpIntRes {
	end := alLen(s)
	if ((pos < 0) || (pos >= end)) {
		return HpIntErr{Detail: "empty input for HPACK integer"}
	} else if ((n < 1) || (n > 8)) {
		return HpIntErr{Detail: "invalid HPACK integer prefix bits"}
	} else {
		maxP := alWrap((alWrap(alShl(1, n)) - 1))
		val := (alAt(s, pos) & maxP)
		if (val < maxP) {
			return HpIntOk{Val: val, NextPos: alWrap((pos + 1))}
		} else {
			return hpackIntDecLoop(s, alWrap((pos + 1)), end, val, 0)
		}
	}
}

// Return the 257-element RFC 7541 Appendix B Huffman code bit-length vector (0..255 + EOS=256).
// local
func huffBitlensVec() []int64 {
	return []any{
		13,
		23,
		28,
		28,
		28,
		28,
		28,
		28,
		28,
		24,
		30,
		28,
		28,
		30,
		28,
		28,
		28,
		28,
		28,
		28,
		28,
		28,
		30,
		28,
		28,
		28,
		28,
		28,
		28,
		28,
		28,
		28,
		6,
		10,
		10,
		12,
		13,
		6,
		8,
		11,
		10,
		10,
		8,
		11,
		8,
		6,
		6,
		6,
		5,
		5,
		5,
		6,
		6,
		6,
		6,
		6,
		6,
		6,
		7,
		8,
		15,
		6,
		12,
		10,
		13,
		6,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		8,
		7,
		8,
		13,
		19,
		13,
		14,
		6,
		15,
		5,
		6,
		5,
		6,
		5,
		6,
		6,
		6,
		5,
		7,
		7,
		6,
		6,
		6,
		5,
		6,
		7,
		6,
		5,
		5,
		6,
		7,
		7,
		7,
		7,
		7,
		15,
		11,
		14,
		13,
		28,
		20,
		22,
		20,
		20,
		22,
		22,
		22,
		23,
		22,
		23,
		23,
		23,
		23,
		23,
		24,
		23,
		24,
		24,
		22,
		23,
		24,
		23,
		23,
		23,
		23,
		21,
		22,
		23,
		22,
		23,
		23,
		24,
		22,
		21,
		20,
		22,
		22,
		23,
		23,
		21,
		23,
		22,
		22,
		24,
		21,
		22,
		23,
		23,
		21,
		21,
		22,
		21,
		23,
		22,
		23,
		23,
		20,
		22,
		22,
		22,
		23,
		22,
		22,
		23,
		26,
		26,
		20,
		19,
		22,
		23,
		22,
		25,
		26,
		26,
		26,
		27,
		27,
		26,
		24,
		25,
		19,
		21,
		26,
		27,
		27,
		26,
		27,
		24,
		21,
		21,
		26,
		26,
		28,
		27,
		27,
		27,
		20,
		24,
		20,
		21,
		22,
		21,
		21,
		23,
		22,
		22,
		25,
		25,
		24,
		24,
		26,
		23,
		26,
		27,
		26,
		26,
		27,
		27,
		27,
		27,
		27,
		28,
		27,
		27,
		27,
		27,
		27,
		26,
		30,
	}
}

// Count how many Huffman symbols have each bit length 1..30.
// local
func huffCountLens(lens []int64, i int64, counts []int64) []int64 {
	if (i >= 257) {
		return counts
	} else {
		bl := alAt(lens, i)
		c1 := i64VecSet(counts, bl, alWrap((alVecRef(counts, bl) + 1)))
		return huffCountLens(lens, alWrap((i + 1)), c1)
	}
}

// Compute the starting canonical Huffman code for each bit length 1..30.
// local
func huffNextCodes(counts []int64, bl int64, code int64, nextC []int64) []int64 {
	if (bl > 30) {
		return nextC
	} else {
		nc := alWrap(alShl(alWrap((code + alVecRef(counts, alWrap((bl - 1))))), 1))
		nextC1 := i64VecSet(nextC, bl, nc)
		return huffNextCodes(counts, alWrap((bl + 1)), nc, nextC1)
	}
}

// Assign canonical Huffman codewords for symbols 0..256 in ascending symbol order.
// local
func huffAssignCodes(lens []int64, nextC []int64, i int64, codes []int64) []int64 {
	if (i >= 257) {
		return codes
	} else {
		bl := alAt(lens, i)
		c := alVecRef(nextC, bl)
		codes1 := i64VecSet(codes, i, c)
		nextC1 := i64VecSet(nextC, bl, alWrap((c + 1)))
		return huffAssignCodes(lens, nextC1, alWrap((i + 1)), codes1)
	}
}

// Insert one Huffman symbol codeword into the binary decode trie, returning updated HuffTrieAcc.
// local
func huffTrieInsertBits(left []int64, right []int64, syms []int64, node int64, code int64, bitIdx int64, sym int64, alloc int64) HuffTrieAcc {
	if (bitIdx < 0) {
		return makeHufftrieacc(left, right, i64VecSet(syms, node, sym), alloc)
	} else {
		b := (alShr(code, bitIdx) & 1)
		child := func() any { if (b == 0) { return alVecRef(left, node) }; return alVecRef(right, node) }()
		if (child >= 0) {
			return huffTrieInsertBits(left, right, syms, child, code, alWrap((bitIdx - 1)), sym, alloc)
		} else {
			nn := alloc
			if (b == 0) {
				return huffTrieInsertBits(
					i64VecSet(left, node, nn),
					right,
					syms,
					nn,
					code,
					alWrap((bitIdx - 1)),
					sym,
					alWrap((alloc + 1)),
				)
			} else {
				return huffTrieInsertBits(
					left,
					i64VecSet(right, node, nn),
					syms,
					nn,
					code,
					alWrap((bitIdx - 1)),
					sym,
					alWrap((alloc + 1)),
				)
			}
		}
	}
}

// Populate the Huffman decode trie for all 257 symbols (0..255 + EOS=256).
// local
func huffTrieBuild(codes []int64, lens []int64, left []int64, right []int64, syms []int64, i int64, alloc int64) HuffTrieAcc {
	if (i >= 257) {
		return makeHufftrieacc(left, right, syms, alloc)
	} else {
		acc1 := huffTrieInsertBits(
			left,
			right,
			syms,
			0,
			alVecRef(codes, i),
			alWrap((alAt(lens, i) - 1)),
			i,
			alloc,
		)
		return huffTrieBuild(
			codes,
			lens,
			hufftrieaccLeft(acc1),
			hufftrieaccRight(acc1),
			hufftrieaccSyms(acc1),
			alWrap((i + 1)),
			hufftrieaccAlloc(acc1),
		)
	}
}

// Construct the complete RFC 7541 Appendix B Huffman encode and decode tables.
// local
func buildHuffTable() H2HuffTable {
	lens := huffBitlensVec()
	counts := huffCountLens(lens, 0, i64VecMake(32, 0))
	nextC := huffNextCodes(counts, 1, 0, i64VecMake(32, 0))
	codes := huffAssignCodes(lens, nextC, 0, i64VecMake(257, 0))
	tacc := huffTrieBuild(codes, lens, i64VecMake(520, -1), i64VecMake(520, -1), i64VecMake(520, -1), 0, 1)
	return makeH2hufftable(
		codes,
		lens,
		hufftrieaccLeft(tacc),
		hufftrieaccRight(tacc),
		hufftrieaccSyms(tacc),
	)
}

// Drain the up-to-four trailing bytes (lowest byte first) and join output once.
// local
func huffFinish(word int64, n int64, out []string) string {
	if (n == 0) {
		return bytesConcat(reverse(out))
	} else {
		return huffFinish(alShr(word, 8), alWrap((n - 1)), alCons(bytesByte(word), out))
	}
}

// Encode full words without a temporary per input byte; keeps nbits <= 23 so nb1 <= 53 << 60 (never touches bit 60).
// local
func huffEncodeLoop(s string, i int64, n int64, codes []int64, lens []int64, acc int64, nbits int64, out []string) string {
	if (i >= n) {
		pad := (alWrap((0 - nbits)) & 7)
		tail := (alWrap(alShl(acc, pad)) | alWrap((alWrap(alShl(1, pad)) - 1)))
		bits := alWrap((nbits + pad))
		if (bits == 0) {
			return huffFinish(0, 0, out)
		} else {
			return huffFinish(swapU32(alWrap(alShl(tail, alWrap((32 - bits))))), alShr(bits, 3), out)
		}
	} else {
		b := alAt(s, i)
		bl := alAt(lens, b)
		acc1 := (alWrap(alShl(acc, bl)) | alVecRef(codes, b))
		nb1 := alWrap((nbits + bl))
		if (nb1 >= 32) {
			rem := alWrap((nb1 - 32))
			word := (alShr(acc1, rem) & 4294967295)
			return huffEncodeLoop(
				s,
				alWrap((i + 1)),
				n,
				codes,
				lens,
				func() any { if (rem == 0) { return 0 }; return (acc1 & alWrap((alWrap(alShl(1, rem)) - 1))) }(),
				rem,
				alCons(u32Be(word), out),
			)
		} else if (nb1 >= 24) {
			rem := alWrap((nb1 - 16))
			w16 := (alShr(acc1, rem) & 65535)
			return huffEncodeLoop(
				s,
				alWrap((i + 1)),
				n,
				codes,
				lens,
				(acc1 & alWrap((alWrap(alShl(1, rem)) - 1))),
				rem,
				alCons(alCat(bytesByte(alShr(w16, 8)), bytesByte((w16 & 255))), out),
			)
		} else {
			return huffEncodeLoop(s, alWrap((i + 1)), n, codes, lens, acc1, nb1, out)
		}
	}
}

// Encode s using a prebuilt RFC 7541 Appendix B Huffman table.
// local
func huffEncodeWithTable(ht H2HuffTable, s string) string {
	return huffEncodeLoop(s, 0, alLen(s), h2hufftableCodes(ht), h2hufftableLens(ht), 0, 0, nil)
}

// Encode s using RFC 7541 Appendix B Huffman coding.
func acrH2HuffmanEncode(s string) string {
	return huffEncodeWithTable(buildHuffTable(), s)
}

// Traverse the trie within each input byte, carrying scalar state across byte boundaries.
// Check the output limit before accepting each symbol, even when the word is not yet flushed.
// local
func huffDecodeLoop(s string, i int64, n int64, oct int64, bitIdx int64, node int64, bitsInSym int64, allOnes bool, left []int64, right []int64, syms []int64, word int64, out []string, count int64, limit int64) HpackStrRes {
	if (bitIdx < 0) {
		if (i >= n) {
			if ((bitsInSym <= 7) && ((bitsInSym == 0) || alTruthy(allOnes))) {
				return HpackStrOk{Val: huffFinish(word, (count & 3), out), NextPos: n}
			} else {
				return HpackStrErr{Detail: "invalid HPACK Huffman string"}
			}
		} else {
			return huffDecodeLoop(
				s,
				alWrap((i + 1)),
				n,
				alAt(s, i),
				7,
				node,
				bitsInSym,
				allOnes,
				left,
				right,
				syms,
				word,
				out,
				count,
				limit,
			)
		}
	} else {
		b := (alShr(oct, bitIdx) & 1)
		next := func() any { if (b == 0) { return alVecRef(left, node) }; return alVecRef(right, node) }()
		bit1 := alWrap((bitIdx - 1))
		if (next < 0) {
			return HpackStrErr{Detail: "invalid HPACK Huffman string"}
		} else {
			symbol := alVecRef(syms, next)
			if (symbol == 256) {
				return HpackStrErr{Detail: "invalid HPACK Huffman string"}
			} else if (symbol < 0) {
				return huffDecodeLoop(
					s,
					i,
					n,
					oct,
					bit1,
					next,
					alWrap((bitsInSym + 1)),
					alAnd(allOnes, func() any { return (b == 1) }),
					left,
					right,
					syms,
					word,
					out,
					count,
					limit,
				)
			} else if (count >= limit) {
				return HpackStrErr{Detail: hpackListErr()}
			} else {
				slot := (count & 3)
				word1 := (word | alWrap(alShl(symbol, alWrap(alShl(slot, 3)))))
				if (slot == 3) {
					return huffDecodeLoop(
						s,
						i,
						n,
						oct,
						bit1,
						0,
						0,
						true,
						left,
						right,
						syms,
						0,
						alCons(bytesU32(word1), out),
						alWrap((count + 1)),
						limit,
					)
				} else {
					return huffDecodeLoop(
						s,
						i,
						n,
						oct,
						bit1,
						0,
						0,
						true,
						left,
						right,
						syms,
						word1,
						out,
						alWrap((count + 1)),
						limit,
					)
				}
			}
		}
	}
}

// Decode directly from a checked input range, allowing at most limit decoded bytes.
// local
func huffDecodeBounded(ht H2HuffTable, s string, start int64, end int64, limit int64) HpackStrRes {
	return huffDecodeLoop(
		s,
		start,
		end,
		0,
		-1,
		0,
		0,
		true,
		h2hufftableTrieLeft(ht),
		h2hufftableTrieRight(ht),
		h2hufftableTrieSym(ht),
		0,
		nil,
		0,
		limit,
	)
}

// Decode a Huffman-encoded string using a prebuilt RFC 7541 Appendix B Huffman table.
// local
func huffDecodeWithTable(ht H2HuffTable, s string) *string {
	__xar_m := huffDecodeBounded(ht, s, 0, alLen(s), alWrap((alLen(s) * 2)))
	if __xar_v, ok := __xar_m.(HpackStrOk); ok {
		v := __xar_v.Val
		_ = v
		np := __xar_v.NextPos
		_ = np
		return v
	}
	if __xar_v, ok := __xar_m.(HpackStrErr); ok {
		detail := __xar_v.Detail
		_ = detail
		return nil
	}
	panic("non-exhaustive")
}

// Decode an RFC 7541 Appendix B Huffman-encoded byte string, returning nil on invalid code or padding.
func acrH2HuffmanDecode(s string) *string {
	return huffDecodeWithTable(buildHuffTable(), s)
}

// RFC 7541 Appendix A in wire-index order; slot zero is not a valid index.
// local
func hpackStaticEntries() []struct{ Head string; Tail string } {
	return []any{
		""(""),
		":authority"(""),
		":method"("GET"),
		":method"("POST"),
		":path"("/"),
		":path"("/index.html"),
		":scheme"("http"),
		":scheme"("https"),
		":status"("200"),
		":status"("204"),
		":status"("206"),
		":status"("304"),
		":status"("400"),
		":status"("404"),
		":status"("500"),
		"accept-charset"(""),
		"accept-encoding"("gzip, deflate"),
		"accept-language"(""),
		"accept-ranges"(""),
		"accept"(""),
		"access-control-allow-origin"(""),
		"age"(""),
		"allow"(""),
		"authorization"(""),
		"cache-control"(""),
		"content-disposition"(""),
		"content-encoding"(""),
		"content-language"(""),
		"content-length"(""),
		"content-location"(""),
		"content-range"(""),
		"content-type"(""),
		"cookie"(""),
		"date"(""),
		"etag"(""),
		"expect"(""),
		"expires"(""),
		"from"(""),
		"host"(""),
		"if-match"(""),
		"if-modified-since"(""),
		"if-none-match"(""),
		"if-range"(""),
		"if-unmodified-since"(""),
		"last-modified"(""),
		"link"(""),
		"location"(""),
		"max-forwards"(""),
		"proxy-authenticate"(""),
		"proxy-authorization"(""),
		"range"(""),
		"referer"(""),
		"refresh"(""),
		"retry-after"(""),
		"server"(""),
		"set-cookie"(""),
		"strict-transport-security"(""),
		"transfer-encoding"(""),
		"user-agent"(""),
		"vary"(""),
		"via"(""),
		"www-authenticate"(""),
	}
}

// Build the name-to-first-index lookup once when creating a context, from the wire table.
// local
func hpackIndexNames(idx int64, names map[string]int64) map[string]int64 {
	if (idx == 0) {
		return names
	} else {
		return hpackIndexNames(alWrap((idx - 1)), alPut(names, alHead(alAt(hpackStaticEntries(), idx)), idx))
	}
}

// Compute the RFC 7541 Section 4.1 size of a dynamic table entry (name + value + 32).
// local
func hpackEntrySize(name string, val string) int64 {
	return alWrap((alWrap((alLen(name) + alLen(val))) + 32))
}

// Collect dynamic table entries from seq up to head - 1 into newest-first list acc.
// local
func hpackEntriesLoop(tbl map[int64]struct{ Head string; Tail string }, seq int64, head int64, acc []struct{ Head string; Tail string }) []struct{ Head string; Tail string } {
	if (seq >= head) {
		return acc
	} else {
		return hpackEntriesLoop(tbl, alWrap((seq + 1)), head, alCons(tbl[seq], acc))
	}
}

// Return dynamic table entries in newest-first RFC 7541 order.
func hpackctxEntries(ctx HpackCtx) []struct{ Head string; Tail string } {
	return hpackEntriesLoop(hpackctxTable(ctx), hpackctxTail(ctx), hpackctxHead(ctx), nil)
}

// Construct a fresh HPACK context with the given initial and protocol max dynamic table size (clamped >= 0).
func acrH2HpackNew(maxTableSize int64) HpackCtx {
	msz := func() any { if (maxTableSize < 0) { return 0 }; return maxTableSize }()
	return makeHpackctx(
		map[any]any{},
		0,
		0,
		0,
		msz,
		msz,
		buildHuffTable(),
		-1,
		hpackIndexNames(61, map[any]any{}),
	)
}

// Evict oldest entries in O(1) per evicted entry until dynamic table size fits within target-max;
// emptying the table resets sequence indices to 0 in O(1) to prevent O(N^2) churn and 61-bit growth.
// local
func hpackEvict(tbl map[int64]struct{ Head string; Tail string }, tail int64, head int64, sz int64, targetMax int64) (map[int64]struct{ Head string; Tail string }, int64, int64, int64) {
	if ((targetMax <= 0) || (tail >= head)) {
		return map[any]any{}, 0, 0, 0
	} else if (sz <= targetMax) {
		return tbl, tail, head, sz
	} else {
		old := tbl[tail]
		esz := hpackEntrySize(alHead(old), alTail(old))
		ntail := alWrap((tail + 1))
		if (ntail >= head) {
			return map[any]any{}, 0, 0, 0
		} else {
			return hpackEvict(alDel(tbl, tail), ntail, head, alWrap((sz - esz)), targetMax)
		}
	}
}

// Update the HPACK context's active max dynamic table size (clamped >= 0), evicting entries as needed.
func acrH2HpackSetMaxSize(ctx HpackCtx, newMax int64) HpackCtx {
	nm := func() any { if (newMax < 0) { return 0 }; return newMax }()
	tbl, tail, head, sz := hpackEvict(hpackctxTable(ctx), hpackctxTail(ctx), hpackctxHead(ctx), hpackctxSize(ctx), nm)
	return makeHpackctx(
		tbl,
		tail,
		head,
		sz,
		nm,
		hpackctxProtoMaxSize(ctx),
		hpackctxHuff(ctx),
		hpackctxPendingUpd(ctx),
		hpackctxStaticNames(ctx),
	)
}

// Apply a peer SETTINGS_HEADER_TABLE_SIZE to an encoder context (clamped >= 0); a shrink evicts entries and
// queues the RFC 7541 Section 4.2 dynamic table size update for the next header block.
func acrH2HpackSetProtoMax(ctx HpackCtx, protoMax int64) HpackCtx {
	pm := func() any { if (protoMax < 0) { return 0 }; return protoMax }()
	oldMax := hpackctxMaxSize(ctx)
	effMax := fxMin(oldMax, pm)
	pend := func() any { if (effMax == oldMax) { return hpackctxPendingUpd(ctx) }; return effMax }()
	tbl, tail, head, sz := hpackEvict(hpackctxTable(ctx), hpackctxTail(ctx), hpackctxHead(ctx), hpackctxSize(ctx), effMax)
	return makeHpackctx(tbl, tail, head, sz, effMax, pm, hpackctxHuff(ctx), pend, hpackctxStaticNames(ctx))
}

// Insert (name . val) at the front of the HPACK dynamic table per RFC 7541 Section 4.4 in amortized O(1).
// local
func hpackInsert(ctx HpackCtx, name string, val string) HpackCtx {
	esz := hpackEntrySize(name, val)
	msz := hpackctxMaxSize(ctx)
	pmsz := hpackctxProtoMaxSize(ctx)
	ht := hpackctxHuff(ctx)
	if (esz > msz) {
		return makeHpackctx(
			map[any]any{},
			0,
			0,
			0,
			msz,
			pmsz,
			ht,
			hpackctxPendingUpd(ctx),
			hpackctxStaticNames(ctx),
		)
	} else {
		tbl, tail, head, sz := hpackEvict(
	hpackctxTable(ctx),
	hpackctxTail(ctx),
	hpackctxHead(ctx),
	hpackctxSize(ctx),
	alWrap((msz - esz)),
)
		return makeHpackctx(
			alPut(tbl, head, alCons(name, val)),
			tail,
			alWrap((head + 1)),
			alWrap((sz + esz)),
			msz,
			pmsz,
			ht,
			hpackctxPendingUpd(ctx),
			hpackctxStaticNames(ctx),
		)
	}
}

// Look up 1-based HPACK index across static (1..61) and dynamic (62..) tables in O(1).
// local
func hpackTableGet(ctx HpackCtx, idx int64) *struct{ Head string; Tail string } {
	if (idx <= 0) {
		return nil
	} else if (idx <= 61) {
		return alNarrow[*struct{ Head string; Tail string }](alAt(hpackStaticEntries(), idx))
	} else {
		rel := alWrap((idx - 62))
		head := hpackctxHead(ctx)
		tail := hpackctxTail(ctx)
		if (rel >= alWrap((head - tail))) {
			return nil
		} else {
			return alNarrow[*struct{ Head string; Tail string }](alGet(hpackctxTable(ctx), alWrap((alWrap((head - 1)) - rel))))
		}
	}
}

// Check only the selected name's contiguous entries (at most seven, for :status).
// local
func hpackStaticExact(name string, val string, idx int64) int64 {
	if (idx > 61) {
		return 0
	} else {
		entry := alAt(hpackStaticEntries(), idx)
		if (!(alEqual(alHead(entry), name))) {
			return 0
		} else if alEqual(alTail(entry), val) {
			return idx
		} else {
			return hpackStaticExact(name, val, alWrap((idx + 1)))
		}
	}
}

// Search dynamic table entries from seq down to tail (newest first) for exact or name-only match.
// local
func hpackFindDynamic(tbl map[int64]struct{ Head string; Tail string }, seq int64, tail int64, name string, val string, idx int64, nameIdx int64) struct{ Head int64; Tail bool } {
	if (seq < tail) {
		return struct{ Head int64; Tail bool }{Head: nameIdx, Tail: nil}
	} else {
		e := tbl[seq]
		if alEqual(alHead(e), name) {
			if alEqual(alTail(e), val) {
				return struct{ Head int64; Tail bool }{Head: idx, Tail: true}
			} else {
				return hpackFindDynamic(
					tbl,
					alWrap((seq - 1)),
					tail,
					name,
					val,
					alWrap((idx + 1)),
					func() any { if (nameIdx == 0) { return idx }; return nameIdx }(),
				)
			}
		} else {
			return hpackFindDynamic(tbl, alWrap((seq - 1)), tail, name, val, alWrap((idx + 1)), nameIdx)
		}
	}
}

// Search static then dynamic table for (name . val), returning (cons index exact-match-p).
// local
func hpackFind(ctx HpackCtx, name string, val string) struct{ Head int64; Tail bool } {
	first := alMapGetOr(hpackctxStaticNames(ctx), name, 0)
	exact := func() any { if (first == 0) { return 0 }; return hpackStaticExact(name, val, first) }()
	if (exact > 0) {
		return struct{ Head int64; Tail bool }{Head: exact, Tail: true}
	} else {
		return hpackFindDynamic(
			hpackctxTable(ctx),
			alWrap((hpackctxHead(ctx) - 1)),
			hpackctxTail(ctx),
			name,
			val,
			62,
			first,
		)
	}
}

// Add the HPACK literal's prefix and body to the reverse wire list without copying the body.
// local
func hpackEncodeStr(ht H2HuffTable, s string, useHuffman bool, acc []string) []string {
	hs := func() any { if alTruthy(useHuffman) { return huffEncodeWithTable(ht, s) }; return s }()
	if (alLen(hs) < alLen(s)) {
		return alCons(hs, alCons(acrH2HpackIntEncode(alLen(hs), 128, 7), acc))
	} else {
		return alCons(s, alCons(acrH2HpackIntEncode(alLen(s), 0, 7), acc))
	}
}

// Encode header list sequentially, threading updated HpackCtx.
// local
func hpackEncodeLoop(ctx HpackCtx, hdrs []struct{ Head string; Tail string }, useHuffman bool, acc []string) struct{ Head string; Tail HpackCtx } {
	if (hdrs == nil) {
		return struct{ Head string; Tail HpackCtx }{Head: bytesConcat(reverse(acc)), Tail: ctx}
	} else {
		h := alHead(hdrs)
		name := alHead(h)
		val := alTail(h)
		found := hpackFind(ctx, name, val)
		idx := alHead(found)
		exact := alTail(found)
		ht := hpackctxHuff(ctx)
		if alTruthy(exact) {
			wire := acrH2HpackIntEncode(idx, 128, 7)
			return hpackEncodeLoop(ctx, alTail(hdrs), useHuffman, alCons(wire, acc))
		} else if (idx > 0) {
			chunks := hpackEncodeStr(ht, val, useHuffman, alCons(acrH2HpackIntEncode(idx, 64, 6), acc))
			ctx1 := hpackInsert(ctx, name, val)
			return hpackEncodeLoop(ctx1, alTail(hdrs), useHuffman, chunks)
		} else {
			nameChunks := hpackEncodeStr(ht, name, useHuffman, alCons(bytesByte(64), acc))
			chunks := hpackEncodeStr(ht, val, useHuffman, nameChunks)
			ctx1 := hpackInsert(ctx, name, val)
			return hpackEncodeLoop(ctx1, alTail(hdrs), useHuffman, chunks)
		}
	}
}

// Encode a list of (name . value) header pairs into an HPACK header block, returning (cons wire ctx).
func acrH2HpackEncode(ctx HpackCtx, headers []struct{ Head string; Tail string }, useHuffman bool) struct{ Head string; Tail HpackCtx } {
	pend := hpackctxPendingUpd(ctx)
	if (pend < 0) {
		return hpackEncodeLoop(ctx, headers, useHuffman, nil)
	} else {
		ctx1 := makeHpackctx(
			hpackctxTable(ctx),
			hpackctxTail(ctx),
			hpackctxHead(ctx),
			hpackctxSize(ctx),
			hpackctxMaxSize(ctx),
			hpackctxProtoMaxSize(ctx),
			hpackctxHuff(ctx),
			-1,
			hpackctxStaticNames(ctx),
		)
		return hpackEncodeLoop(ctx1, headers, useHuffman, []any{acrH2HpackIntEncode(pend, 32, 5)})
	}
}

// Error detail for a decoded header list past acr-h2-max-header-list.
// local
func hpackListErr() string {
	return "HPACK decoded header list exceeds acr-h2-max-header-list"
}

// Decode an HPACK string literal (raw or Huffman-coded) starting at pos in block, failing closed
// before slicing or decoding once its decoded length would exceed budget bytes.
// local
func hpackDecodeStr(ht H2HuffTable, block string, pos int64, budget int64) HpackStrRes {
	blen := alLen(block)
	if (pos >= blen) {
		return HpackStrErr{Detail: "truncated HPACK string"}
	} else if (budget < 0) {
		return HpackStrErr{Detail: hpackListErr()}
	} else {
		isHuff := (!((alAt(block, pos) & 128) == 0))
		__xar_m := hpackIntDecode(block, pos, 7)
		if __xar_v, ok := __xar_m.(HpIntErr); ok {
			detail := __xar_v.Detail
			_ = detail
			return HpackStrErr{Detail: detail}
		}
		if __xar_v, ok := __xar_m.(HpIntOk); ok {
			slen := __xar_v.Val
			_ = slen
			p1 := __xar_v.NextPos
			_ = p1
			if (alWrap((p1 + slen)) > blen) {
				return HpackStrErr{Detail: "HPACK string exceeds header block"}
			} else if (!alTruthy(isHuff)) {
				if (slen > budget) {
					return HpackStrErr{Detail: hpackListErr()}
				} else {
					return HpackStrOk{Val: alSub(block, p1, alWrap((p1 + slen))), NextPos: alWrap((p1 + slen))}
				}
			} else if (alWrap((slen * 8)) > alWrap((alWrap((budget * 30)) + 7))) {
				return HpackStrErr{Detail: hpackListErr()}
			} else {
				return huffDecodeBounded(ht, block, p1, alWrap((p1 + slen)), budget)
			}
		}
		panic("non-exhaustive")
	}
}

// Remaining decoded bytes available to the next field's name and value under the list bound.
// local
func hpackFieldBudget(used int64) int64 {
	return alWrap((alWrap((acrH2MaxHeaderList() - used)) - 32))
}

// Decode one literal header field name+value step without recursing back into hpack-decode-loop.
// Returns (values err-or-nil name val next-pos).
// local
func hpackDecodeLiteralStep(ctx HpackCtx, block string, pos int64, prefixBits int64, used int64) (*string, string, string, int64) {
	ht := hpackctxHuff(ctx)
	__xar_m := hpackIntDecode(block, pos, prefixBits)
	if __xar_v, ok := __xar_m.(HpIntErr); ok {
		detail := __xar_v.Detail
		_ = detail
		return detail, "", "", pos
	}
	if __xar_v, ok := __xar_m.(HpIntOk); ok {
		nameIdx := __xar_v.Val
		_ = nameIdx
		p1 := __xar_v.NextPos
		_ = p1
		if (nameIdx > 0) {
			entry := hpackTableGet(ctx, nameIdx)
			if (entry == nil) {
				return "HPACK literal name index out of bounds", "", "", p1
			} else {
				__xar_m_2 := hpackDecodeStr(ht, block, p1, alWrap((hpackFieldBudget(used) - alLen(alHead(entry)))))
				if __xar_v_2, ok := __xar_m_2.(HpackStrErr); ok {
					detail := __xar_v_2.Detail
					_ = detail
					return detail, "", "", p1
				}
				if __xar_v_2, ok := __xar_m_2.(HpackStrOk); ok {
					val := __xar_v_2.Val
					_ = val
					p2 := __xar_v_2.NextPos
					_ = p2
					return nil, alHead(entry), val, p2
				}
				panic("non-exhaustive")
			}
		} else {
			__xar_m_2 := hpackDecodeStr(ht, block, p1, hpackFieldBudget(used))
			if __xar_v_2, ok := __xar_m_2.(HpackStrErr); ok {
				detail := __xar_v_2.Detail
				_ = detail
				return detail, "", "", p1
			}
			if __xar_v_2, ok := __xar_m_2.(HpackStrOk); ok {
				name := __xar_v_2.Val
				_ = name
				p2 := __xar_v_2.NextPos
				_ = p2
				__xar_m_3 := hpackDecodeStr(ht, block, p2, alWrap((hpackFieldBudget(used) - alLen(name))))
				if __xar_v_3, ok := __xar_m_3.(HpackStrErr); ok {
					detail := __xar_v_3.Detail
					_ = detail
					return detail, "", "", p2
				}
				if __xar_v_3, ok := __xar_m_3.(HpackStrOk); ok {
					val := __xar_v_3.Val
					_ = val
					p3 := __xar_v_3.NextPos
					_ = p3
					return nil, name, val, p3
				}
				panic("non-exhaustive")
			}
			panic("non-exhaustive")
		}
	}
	panic("non-exhaustive")
}

// Decoded header list bound (RFC 7541 Section 4.1 sizes: name + value + 32 per field). Indexed
// references to one large dynamic entry would otherwise expand a 256 KiB block into gigabytes of
// repeated fields (an HPACK bomb), so decoding fails closed past this many bytes.
func acrH2MaxHeaderList() int64 {
	return 65536
}

// Decode an HPACK header block byte-by-byte in a single self-tail-recursive loop (O(1) Wasm32 stack), enforcing
// RFC 7541 rules, size update placement, a bound on consecutive leading dynamic table size updates (upds-left: -1
// after any field), and the acr-h2-max-header-list budget (used) that bounds dynamic-table bombs before they allocate.
// local
func hpackDecodeLoop(ctx HpackCtx, block string, pos int64, blen int64, updsLeft int64, acc []struct{ Head string; Tail string }, used int64) HpDecRes {
	if (pos >= blen) {
		return HpDecOk{Headers: reverse(acc), Ctx: ctx}
	} else {
		b := alAt(block, pos)
		if (!((b & 128) == 0)) {
			__xar_m := hpackIntDecode(block, pos, 7)
			if __xar_v, ok := __xar_m.(HpIntErr); ok {
				detail := __xar_v.Detail
				_ = detail
				return HpDecErr{Detail: detail}
			}
			if __xar_v, ok := __xar_m.(HpIntOk); ok {
				idx := __xar_v.Val
				_ = idx
				p1 := __xar_v.NextPos
				_ = p1
				entry := hpackTableGet(ctx, idx)
				if (entry == nil) {
					return HpDecErr{Detail: "HPACK indexed field out of bounds"}
				} else {
					used1 := alWrap((used + hpackEntrySize(alHead(entry), alTail(entry))))
					if (used1 > acrH2MaxHeaderList()) {
						return HpDecErr{Detail: hpackListErr()}
					} else {
						return hpackDecodeLoop(ctx, block, p1, blen, -1, alCons(entry, acc), used1)
					}
				}
			}
			panic("non-exhaustive")
		} else if (((b & 64) == 0) && (!((b & 32) == 0))) {
			if (updsLeft < 0) {
				return HpDecErr{Detail: "HPACK dynamic table size update after header field"}
			} else if (updsLeft == 0) {
				return HpDecErr{Detail: "too many HPACK dynamic table size updates"}
			} else {
				__xar_m := hpackIntDecode(block, pos, 5)
				if __xar_v, ok := __xar_m.(HpIntErr); ok {
					detail := __xar_v.Detail
					_ = detail
					return HpDecErr{Detail: detail}
				}
				if __xar_v, ok := __xar_m.(HpIntOk); ok {
					nsz := __xar_v.Val
					_ = nsz
					p1 := __xar_v.NextPos
					_ = p1
					if (nsz > hpackctxProtoMaxSize(ctx)) {
						return HpDecErr{Detail: "HPACK dynamic table size update exceeds protocol max"}
					} else {
						return hpackDecodeLoop(
							acrH2HpackSetMaxSize(ctx, nsz),
							block,
							p1,
							blen,
							alWrap((updsLeft - 1)),
							acc,
							used,
						)
					}
				}
				panic("non-exhaustive")
			}
		} else {
			doIndex := (!((b & 64) == 0))
			pbits := func() any { if (!((b & 64) == 0)) { return 6 }; return 4 }()
			err, name, val, p2 := hpackDecodeLiteralStep(ctx, block, pos, pbits, used)
			if (!(err == nil)) {
				return HpDecErr{Detail: err}
			} else {
				used1 := alWrap((used + hpackEntrySize(name, val)))
				if (used1 > acrH2MaxHeaderList()) {
					return HpDecErr{Detail: hpackListErr()}
				} else {
					return hpackDecodeLoop(
						func() any { if alTruthy(doIndex) { return hpackInsert(ctx, name, val) }; return ctx }(),
						block,
						p2,
						blen,
						-1,
						alCons(alCons(name, val), acc),
						used1,
					)
				}
			}
		}
	}
}

// Decode an HPACK header block with the internal result type used by the decoder loop.
func hpackDecodeBlock(ctx HpackCtx, block string) HpDecRes {
	return hpackDecodeLoop(ctx, block, 0, alLen(block), 32, nil, 0)
}

// Return the default receive body bound (16 MiB) applied by servers and clients.
func acrH2DefaultMaxBody() int64 {
	return 16777216
}

// Aggregate request-body bytes one connection may buffer across all of its streams before the server
// withholds connection-level WINDOW_UPDATE credit (16 MiB), so unread uploads cannot grow unbounded.
func acrH2MaxConnBuffer() int64 {
	return 16777216
}

// Control replies (PING ACK / SETTINGS ACK) a coordinator may hand to its writer before the writer
// has flushed them. Past this the peer is flooding faster than the socket drains: GOAWAY
// ENHANCE_YOUR_CALM (0x0b) and close instead of queueing without bound.
func acrH2MaxPendingCtl() int64 {
	return 128
}

// PING and SETTINGS frames one connection may send in total; a keep-alive peer needs a handful, so a
// flood past this earns GOAWAY ENHANCE_YOUR_CALM even when it drains every answer.
func acrH2MaxCtlFrames() int64 {
	return 1024
}

// Frames a reader actor may push to its coordinator before waiting for credit, and the batch size the
// coordinator refills after consuming. The window bounds the coordinator's mailbox under any flood.
func acrH2ReaderWindow() int64 {
	return 64
}

