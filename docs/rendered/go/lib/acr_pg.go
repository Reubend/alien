// [Alien pure view (go) | 94 fns, 7 structs | 16 effectful]
// effects: spawn=1
package acr_pg

// Alien semantics helpers used below
type AlSym string

type AlPid[M any] any

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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
func alRecv() any { return nil }
func alRecvTimeout(ms int64) any { _ = ms; return nil }

// module acr_pg

// export: pg-protocol-v3, pg-max-msg-len, pg-max-cols, pg-max-rows, pg-max-result-bytes, pg-max-startup-msgs, pg-max-query-msgs, pg-max-startup-len, pg-max-err-fields, pg-max-timeout-ms, pgcoldesc, make-pgcoldesc, pgcoldesc-p, pgcoldesc-name, pgcoldesc-table-oid, pgcoldesc-attr-num, pgcoldesc-type-oid, pgcoldesc-type-size, pgcoldesc-type-mod, pgcoldesc-fmt-code, pgmsg, pgauthok, pgauthcleartext, pgauthmd5, pgauthunsupported, pgparamstatus, pgbackendkey, pgreadyforquery, pgrowdesc, pgdatarow, pgcmdcomplete, pgemptyquery, pgerrorresp, pgnoticeresp, pgunknown, pgqueryresult, make-pgqueryresult, pgqueryresult-p, pgqueryresult-cols, pgqueryresult-rows, pgqueryresult-command-tag, pgconn, make-pgconn, pgconn-p, pgconn-actor, pgconn-backend-pid, pgconn-backend-secret, pgconn-params, pgconn-timeout-ms, pgconnmsg, pgreqquery, pgreqclose, pgconnreply, pgqueryreply, pgclosereply, pg-md5-hex, pg-md5-password, pg-error-message, pg-encode-startup, pg-encode-password, pg-encode-query, pg-encode-terminate, pg-encode-copy-fail, pg-encode-auth-ok, pg-encode-auth-cleartext, pg-encode-auth-md5, pg-encode-param-status, pg-encode-backend-key, pg-encode-ready, pg-encode-row-desc, pg-encode-data-row, pg-encode-cmd-complete, pg-encode-error, pg-decode-msg-at, pg-decode-msg, pg-connect, pg-query, pg-close

// import acr_net as net

// import acr_ref as ref

// import result

// PostgreSQL v3.0 protocol version number (3 << 16 = 196608).
func pgProtocolV3() int64 {
	return 196608
}

// Maximum wire message length accepted (16 MiB, including the 4-byte length field).
func pgMaxMsgLen() int64 {
	return 16777216
}

// Maximum number of columns accepted in RowDescription or DataRow.
func pgMaxCols() int64 {
	return 4096
}

// Maximum number of rows buffered in a single simple-query result.
func pgMaxRows() int64 {
	return 100000
}

// Maximum DataRow payload bytes buffered in a single simple-query result (64 MiB).
func pgMaxResultBytes() int64 {
	return 67108864
}

// Maximum backend messages accepted during startup before ReadyForQuery.
func pgMaxStartupMsgs() int64 {
	return 4096
}

// Maximum non-DataRow backend messages accepted while one simple query awaits ReadyForQuery.
func pgMaxQueryMsgs() int64 {
	return 65536
}

// Maximum StartupMessage length (the PostgreSQL server's own MAX_STARTUP_PACKET_LENGTH).
func pgMaxStartupLen() int64 {
	return 10000
}

// Maximum field pairs accepted in a single ErrorResponse or NoticeResponse message.
func pgMaxErrFields() int64 {
	return 256
}

// Largest accepted per-request timeout-ms for PostgreSQL connections (1 hour); timeouts must be >= 1.
func pgMaxTimeoutMs() int64 {
	return 3600000
}

// Metadata describing one column from a PostgreSQL RowDescription message.
type PgColDesc struct {
	Name string
	TableOid int64
	AttrNum int64
	TypeOid int64
	TypeSize int64
	TypeMod int64
	FmtCode int64
}

func makePgcoldesc(name string, tableOid int64, attrNum int64, typeOid int64, typeSize int64, typeMod int64, fmtCode int64) PgColDesc {
	return PgColDesc{Name: name, TableOid: tableOid, AttrNum: attrNum, TypeOid: typeOid, TypeSize: typeSize, TypeMod: typeMod, FmtCode: fmtCode}
}

// Decoded PostgreSQL v3.0 backend wire message.
type PgMsg interface {
	isPgMsg()
}

type PgAuthOk struct{}

func (PgAuthOk) isPgMsg() {}

type PgAuthCleartext struct{}

func (PgAuthCleartext) isPgMsg() {}

type PgAuthMD5 struct {
	Salt string
}

func (PgAuthMD5) isPgMsg() {}

type PgAuthUnsupported struct {
	Code int64
}

func (PgAuthUnsupported) isPgMsg() {}

type PgParamStatus struct {
	Name string
	Val string
}

func (PgParamStatus) isPgMsg() {}

type PgBackendKey struct {
	Pid int64
	Secret int64
}

func (PgBackendKey) isPgMsg() {}

type PgReadyForQuery struct {
	Status int64
}

func (PgReadyForQuery) isPgMsg() {}

type PgRowDesc struct {
	Cols []PgColDesc
}

func (PgRowDesc) isPgMsg() {}

type PgDataRow struct {
	Fields []*string
}

func (PgDataRow) isPgMsg() {}

type PgCmdComplete struct {
	Tag string
}

func (PgCmdComplete) isPgMsg() {}

type PgEmptyQuery struct{}

func (PgEmptyQuery) isPgMsg() {}

type PgErrorResp struct {
	Fields []struct{ Head int64; Tail string }
}

func (PgErrorResp) isPgMsg() {}

type PgNoticeResp struct {
	Fields []struct{ Head int64; Tail string }
}

func (PgNoticeResp) isPgMsg() {}

type PgUnknown struct {
	Tag int64
	Body string
}

func (PgUnknown) isPgMsg() {}

// Result of a PostgreSQL simple query containing columns, rows (nil = SQL NULL), and command tag.
type PgQueryResult struct {
	Cols []PgColDesc
	Rows [][]*string
	CommandTag string
}

func makePgqueryresult(cols []PgColDesc, rows [][]*string, commandTag string) PgQueryResult {
	return PgQueryResult{Cols: cols, Rows: rows, CommandTag: commandTag}
}

// Typed request protocol sent to a PostgreSQL connection actor.
type PgConnMsg interface {
	isPgConnMsg()
}

type PgReqQuery struct {
	Reply AlPid[PgConnReply]
	Ref int64
	Sql string
}

func (PgReqQuery) isPgConnMsg() {}

type PgReqClose struct {
	Reply AlPid[PgConnReply]
	Ref int64
}

func (PgReqClose) isPgConnMsg() {}

// Typed response protocol returned by a PostgreSQL connection actor.
type PgConnReply interface {
	isPgConnReply()
}

type PgQueryReply struct {
	Ref int64
	Res Result[PgQueryResult, string]
}

func (PgQueryReply) isPgConnReply() {}

type PgCloseReply struct {
	Ref int64
	Ok bool
}

func (PgCloseReply) isPgConnReply() {}

// Live PostgreSQL connection handle wrapping its typed actor, startup session metadata, and the
// per-request timeout bounding each query end to end.
type PgConn struct {
	Actor AlPid[PgConnMsg]
	BackendPid int64
	BackendSecret int64
	Params []struct{ Head string; Tail string }
	TimeoutMs int64
}

func makePgconn(actor AlPid[PgConnMsg], backendPid int64, backendSecret int64, params []struct{ Head string; Tail string }, timeoutMs int64) PgConn {
	return PgConn{Actor: actor, BackendPid: backendPid, BackendSecret: backendSecret, Params: params, TimeoutMs: timeoutMs}
}

// Internal startup state accumulated between authentication and ReadyForQuery.
type PgStartupState struct {
	Pid int64
	Secret int64
	Params []struct{ Head string; Tail string }
	Buf string
}

func makePgstartupstate(pid int64, secret int64, params []struct{ Head string; Tail string }, buf string) PgStartupState {
	return PgStartupState{Pid: pid, Secret: secret, Params: params, Buf: buf}
}

// Mask an integer to unsigned 32-bit range (0 .. 4294967295).
// local
func u32(x int64) int64 {
	return (x & 4294967295)
}

// Wrapping unsigned 32-bit addition.
// local
func u32Plus(a int64, b int64) int64 {
	return u32(alWrap((a + b)))
}

// Unsigned 32-bit left rotation by n bits (1 <= n <= 31).
// local
func u32Rotl(v int64, n int64) int64 {
	return u32((alWrap(alShl(v, n)) | alShr(u32(v), alWrap((32 - n)))))
}

// Encode an integer as 2 big-endian bytes via a single bytes-u32 slice.
// local
func encodeI16Be(v int64) string {
	return alSub(bytesU32(((alShr(v, 8) & 255) | alWrap(alShl((v & 255), 8)))), 0, 2)
}

// Encode an integer as 4 big-endian bytes in one allocation via bytes-u32.
// local
func encodeI32Be(v int64) string {
	return bytesU32(((alShr(v, 24) & 255) | (alWrap(alShl((alShr(v, 16) & 255), 8)) | (alWrap(alShl((alShr(v, 8) & 255), 16)) | alWrap(alShl((v & 255), 24))))))
}

// Encode the 5-byte PostgreSQL message header (tag byte + 4-byte BE length) via bytes-u64.
// local
func encodeMsgHdr(tag int64, mlen int64) string {
	return alSub(bytesU64(((tag & 255) | (alWrap(alShl((alShr(mlen, 24) & 255), 8)) | (alWrap(alShl((alShr(mlen, 16) & 255), 16)) | (alWrap(alShl((alShr(mlen, 8) & 255), 24)) | alWrap(alShl((mlen & 255), 32))))))), 0, 5)
}

// Decode an unsigned 16-bit big-endian integer at pos.
// local
func decodeU16Be(s string, pos int64) int64 {
	return (alWrap(alShl(alAt(s, pos), 8)) | alAt(s, alWrap((pos + 1))))
}

// Decode a signed 16-bit big-endian integer at pos.
// local
func decodeI16Be(s string, pos int64) int64 {
	u := decodeU16Be(s, pos)
	if (u >= 32768) {
		return alWrap((u - 65536))
	} else {
		return u
	}
}

// Decode an unsigned 32-bit big-endian integer at pos.
// local
func decodeU32Be(s string, pos int64) int64 {
	return (alWrap(alShl(alAt(s, pos), 24)) | (alWrap(alShl(alAt(s, alWrap((pos + 1))), 16)) | (alWrap(alShl(alAt(s, alWrap((pos + 2))), 8)) | alAt(s, alWrap((pos + 3))))))
}

// Decode a signed 32-bit big-endian integer at pos.
// local
func decodeI32Be(s string, pos int64) int64 {
	u := decodeU32Be(s, pos)
	if (u >= 2147483648) {
		return alWrap((u - 4294967296))
	} else {
		return u
	}
}

// Decode an unsigned 32-bit little-endian integer at pos.
// local
func decodeU32Le(s string, pos int64) int64 {
	return (alAt(s, pos) | (alWrap(alShl(alAt(s, alWrap((pos + 1))), 8)) | (alWrap(alShl(alAt(s, alWrap((pos + 2))), 16)) | alWrap(alShl(alAt(s, alWrap((pos + 3))), 24)))))
}

// Return the 64-entry RFC 1321 MD5 sine constant table.
// local
func md5KTable() []int64 {
	return []any{
		3614090360,
		3905402710,
		606105819,
		3250441966,
		4118548399,
		1200080426,
		2821735955,
		4249261313,
		1770035416,
		2336552879,
		4294925233,
		2304563134,
		1804603682,
		4254626195,
		2792965006,
		1236535329,
		4129170786,
		3225465664,
		643717713,
		3921069994,
		3593408605,
		38016083,
		3634488961,
		3889429448,
		568446438,
		3275163606,
		4107603335,
		1163531501,
		2850285829,
		4243563512,
		1735328473,
		2368359562,
		4294588738,
		2272392833,
		1839030562,
		4259657740,
		2763975236,
		1272893353,
		4139469664,
		3200236656,
		681279174,
		3936430074,
		3572445317,
		76029189,
		3654602809,
		3873151461,
		530742520,
		3299628645,
		4096336452,
		1126891415,
		2878612391,
		4237533241,
		1700485571,
		2399980690,
		4293915773,
		2240044497,
		1873313359,
		4264355552,
		2734768916,
		1309151649,
		4149444226,
		3174756917,
		718787259,
		3951481745,
	}
}

// Return the 64-entry RFC 1321 MD5 per-round rotation shift counts.
// local
func md5STable() []int64 {
	return []any{
		7,
		12,
		17,
		22,
		7,
		12,
		17,
		22,
		7,
		12,
		17,
		22,
		7,
		12,
		17,
		22,
		5,
		9,
		14,
		20,
		5,
		9,
		14,
		20,
		5,
		9,
		14,
		20,
		5,
		9,
		14,
		20,
		4,
		11,
		16,
		23,
		4,
		11,
		16,
		23,
		4,
		11,
		16,
		23,
		4,
		11,
		16,
		23,
		6,
		10,
		15,
		21,
		6,
		10,
		15,
		21,
		6,
		10,
		15,
		21,
		6,
		10,
		15,
		21,
	}
}

// Produce a string of count zero bytes.
// local
func zeroBytes(count int64, acc []string) string {
	if (count <= 0) {
		return bytesConcat(acc)
	} else {
		return zeroBytes(alWrap((count - 1)), alCons(bytesByte(0), acc))
	}
}

// Pad input bytes per RFC 1321 (0x80 + zeros to 56 mod 64 + 64-bit LE bit length).
// local
func md5Pad(msg string) string {
	n := alLen(msg)
	rem := alMod(alWrap((n + 1)), 64)
	padZeros := func() any { if (rem <= 56) { return alWrap((56 - rem)) }; return alWrap((120 - rem)) }()
	bitLo := u32(alWrap(alShl(n, 3)))
	bitHi := u32(alShr(n, 29))
	return bytesConcat([]any{msg, bytesByte(128), zeroBytes(padZeros, nil), bytesU32(bitLo), bytesU32(bitHi)})
}

// Execute the 64 MD5 compression rounds on one 64-byte block at block-off.
// local
func md5Rounds(blk string, off int64, ktab []int64, stab []int64, i int64, a int64, b int64, c int64, d int64) []any {
	if (i == 64) {
		return []any{a, b, c, d}
	} else {
		f := func() any {
			if (i < 16) {
				return u32(((b & c) | ((b ^ 4294967295) & d)))
			} else if (i < 32) {
				return u32(((d & b) | ((d ^ 4294967295) & c)))
			} else if (i < 48) {
				return u32((b ^ (c ^ d)))
			} else {
				return u32((c ^ (b | (d ^ 4294967295))))
			}
		}()
		g := func() any {
			if (i < 16) {
				return i
			} else if (i < 32) {
				return alMod(alWrap((alWrap((5 * i)) + 1)), 16)
			} else if (i < 48) {
				return alMod(alWrap((alWrap((3 * i)) + 5)), 16)
			} else {
				return alMod(alWrap((7 * i)), 16)
			}
		}()
		mg := decodeU32Le(blk, alWrap((off + alWrap((g * 4)))))
		ki := alVecRef(ktab, i)
		si := alVecRef(stab, i)
		tmp := u32Plus(a, u32Plus(f, u32Plus(ki, mg)))
		nb := u32Plus(b, u32Rotl(tmp, si))
		return md5Rounds(blk, off, ktab, stab, alWrap((i + 1)), d, nb, b, c)
	}
}

// Process all 64-byte blocks of the padded message sequentially.
// local
func md5Blocks(padded string, n int64, off int64, ktab []int64, stab []int64, a int64, b int64, c int64, d int64) []any {
	if (off >= n) {
		return []any{a, b, c, d}
	} else {
		r := md5Rounds(padded, off, ktab, stab, 0, a, b, c, d)
		na := u32Plus(a, alAt(r, 0))
		nb := u32Plus(b, alAt(r, 1))
		nc := u32Plus(c, alAt(r, 2))
		nd := u32Plus(d, alAt(r, 3))
		return md5Blocks(padded, n, alWrap((off + 64)), ktab, stab, na, nb, nc, nd)
	}
}

// Convert a 4-bit nibble (0..15) to its lowercase ASCII hex character.
// local
func hexNibble(v int64) string {
	return bytesByte(func() any { if (v < 10) { return alWrap((48 + v)) }; return alWrap((87 + v)) }())
}

// Convert a byte string to lowercase hexadecimal.
// local
func bytesToHexLoop(s string, n int64, i int64, acc []string) string {
	if (i == n) {
		return bytesConcat(reverse(acc))
	} else {
		b := alAt(s, i)
		return bytesToHexLoop(
			s,
			n,
			alWrap((i + 1)),
			alCons(hexNibble((b & 15)), alCons(hexNibble(alShr(b, 4)), acc)),
		)
	}
}

// Compute the lowercase 32-character RFC 1321 MD5 hex digest of msg.
func pgMd5Hex(msg string) string {
	padded := md5Pad(msg)
	st := md5Blocks(
		padded,
		alLen(padded),
		0,
		md5KTable(),
		md5STable(),
		1732584193,
		4023233417,
		2562383102,
		271733878,
	)
	raw := bytesConcat(
		[]any{
			bytesU32(alAt(st, 0)),
			bytesU32(alAt(st, 1)),
			bytesU32(alAt(st, 2)),
			bytesU32(alAt(st, 3)),
		},
	)
	return bytesToHexLoop(raw, 16, 0, nil)
}

// Compute the PostgreSQL MD5 authentication password string: "md5" + md5(md5(pw + user) + salt).
func pgMd5Password(user string, password string, salt string) string {
	inner := pgMd5Hex(alCat(password, user))
	return alCat("md5", pgMd5Hex(alCat(inner, salt)))
}

// Return t iff s contains a NUL byte (which would truncate or inject C-string wire fields).
// local
func hasNul(s string) bool {
	return (bytesFindByte(s, 0, 0) >= 0)
}

// Return t iff v fits a signed 16-bit wire field.
// local
func i16P(v int64) bool {
	return ((v >= -32768) && (v <= 32767))
}

// Return t iff v fits a signed 32-bit wire field.
// local
func i32P(v int64) bool {
	return ((v >= -2147483648) && (v <= 2147483647))
}

// Return t iff v fits an unsigned 32-bit wire field (PostgreSQL OIDs).
// local
func u32P(v int64) bool {
	return ((v >= 0) && (v <= 4294967295))
}

// Validate extra startup parameters: reject empty keys, NUL bytes, and keys overriding user/database.
// local
func extraStartupParamsOkP(ps []struct{ Head string; Tail string }, hasDb bool) bool {
	if (ps == nil) {
		return true
	} else {
		k := alHead(alHead(ps))
		v := alTail(alHead(ps))
		if ((alLen(k) == 0) || alTruthy(hasNul(k)) || alTruthy(hasNul(v))) {
			return nil
		} else if alEqual(k, "user") {
			return nil
		} else if (alTruthy(hasDb) && alEqual(k, "database")) {
			return nil
		} else {
			return extraStartupParamsOkP(alTail(ps), hasDb)
		}
	}
}

// Compute exact wire size of startup parameters, stopping early once acc exceeds limit.
// local
func startupParamsSize(ps []struct{ Head string; Tail string }, acc int64, limit int64) int64 {
	if (acc > limit) {
		return acc
	} else if (ps == nil) {
		return acc
	} else {
		kv := alHead(ps)
		klen := alLen(alHead(kv))
		vlen := alLen(alTail(kv))
		if ((klen > limit) || (vlen > limit)) {
			return alWrap((limit + 1))
		} else {
			return startupParamsSize(alTail(ps), alWrap((alWrap((alWrap((acc + klen)) + vlen)) + 2)), limit)
		}
	}
}

// Encode a list of (key . val) startup parameter pairs as NUL-terminated C-strings.
// local
func encodeStartupParams(ps []struct{ Head string; Tail string }, acc []string) string {
	if (ps == nil) {
		return bytesConcat(reverse(acc))
	} else {
		kv := alHead(ps)
		return encodeStartupParams(
			alTail(ps),
			alCons(bytesByte(0), alCons(alTail(kv), alCons(bytesByte(0), alCons(alHead(kv), acc)))),
		)
	}
}

// Encode a PostgreSQL v3.0 StartupMessage frame (int32 len + int32 version + params + NUL), failing
// closed on an empty user, NUL bytes, empty/override parameter keys, or frames above PG-MAX-STARTUP-LEN.
func pgEncodeStartup(user string, database string, params []struct{ Head string; Tail string }) Result[string, string] {
	hasDb := (alLen(database) > 0)
	if (alLen(user) == 0) {
		return err("protocol: empty Postgres user")
	} else if (alTruthy(hasNul(user)) || alTruthy(hasNul(database))) {
		return err("protocol: NUL byte in Postgres user or database")
	} else if (!(alTruthy(extraStartupParamsOkP(params, hasDb)))) {
		return err("protocol: invalid, NUL, or reserved key in Postgres startup parameters")
	} else {
		base := alCons(alCons("user", user), func() any { if alTruthy(hasDb) { return alCons(alCons("database", database), params) }; return params }())
		total := startupParamsSize(base, 9, 10000)
		if (total > 10000) {
			return err("limit: Postgres StartupMessage exceeds 10000 bytes")
		} else {
			pbytes := alCat(encodeStartupParams(base, nil), bytesByte(0))
			return ok(bytesConcat([]any{encodeI32Be(total), encodeI32Be(196608), pbytes}))
		}
	}
}

// Encode a typed PostgreSQL message: tag(1) + int32(4 + len(body)) + body, failing closed when the
// frame would exceed PG-MAX-MSG-LEN (so the 32-bit length can never wrap).
// local
func encodeTaggedMsg(tag int64, body string) Result[string, string] {
	blen := alLen(body)
	if (blen > 16777212) {
		return err("limit: Postgres message body exceeds 16 MiB")
	} else {
		return ok(alCat(encodeMsgHdr(tag, alWrap((4 + blen))), body))
	}
}

// Encode a tagged message whose body is one NUL-terminated C-string in a single copy, rejecting embedded NULs.
// local
func encodeCstrMsg(tag int64, s string, what string) Result[string, string] {
	slen := alLen(s)
	if alTruthy(hasNul(s)) {
		return err(alCat("protocol: NUL byte in Postgres ", what))
	} else if (slen > 16777211) {
		return err("limit: Postgres message body exceeds 16 MiB")
	} else {
		return ok(alCat(encodeMsgHdr(tag, alWrap((5 + slen))), s, bytesByte(0)))
	}
}

// Encode a PostgreSQL PasswordMessage ('p') with NUL-terminated secret.
func pgEncodePassword(secret string) Result[string, string] {
	return encodeCstrMsg(112, secret, "password")
}

// Encode a PostgreSQL simple Query ('Q') message with NUL-terminated SQL string.
func pgEncodeQuery(sql string) Result[string, string] {
	return encodeCstrMsg(81, sql, "simple-query SQL")
}

// Encode a PostgreSQL Terminate ('X') message.
func pgEncodeTerminate() string {
	return encodeMsgHdr(88, 4)
}

// Encode a frontend CopyFail ('f') message refusing a server CopyIn/CopyBoth request.
func pgEncodeCopyFail(reason string) Result[string, string] {
	return encodeCstrMsg(102, reason, "CopyFail reason")
}

// Encode a backend AuthenticationOk ('R', code=0) message.
func pgEncodeAuthOk() string {
	return alCat(encodeMsgHdr(82, 8), bytesU32(0))
}

// Encode a backend AuthenticationCleartextPassword ('R', code=3) message.
func pgEncodeAuthCleartext() string {
	return alCat(encodeMsgHdr(82, 8), encodeI32Be(3))
}

// Encode a backend AuthenticationMD5Password ('R', code=5) message; salt must be exactly 4 bytes.
func pgEncodeAuthMd5(salt string) Result[string, string] {
	if (!(alLen(salt) == 4)) {
		return err("protocol: AuthenticationMD5Password salt must be 4 bytes")
	} else {
		return ok(alCat(encodeMsgHdr(82, 12), encodeI32Be(5), salt))
	}
}

// Encode a backend ParameterStatus ('S') message, rejecting NULs in name or value.
func pgEncodeParamStatus(name string, val string) Result[string, string] {
	blen := alWrap((alWrap((alLen(name) + alLen(val))) + 2))
	if (alTruthy(hasNul(name)) || alTruthy(hasNul(val))) {
		return err("protocol: NUL byte in Postgres ParameterStatus")
	} else if (blen > 16777212) {
		return err("limit: Postgres message body exceeds 16 MiB")
	} else {
		return ok(alCat(encodeMsgHdr(83, alWrap((4 + blen))), name, bytesByte(0), val, bytesByte(0)))
	}
}

// Encode a backend BackendKeyData ('K') message; pid and secret must fit signed 32 bits.
func pgEncodeBackendKey(pid int64, secret int64) Result[string, string] {
	if (alTruthy(i32P(pid)) && alTruthy(i32P(secret))) {
		return ok(alCat(encodeMsgHdr(75, 12), encodeI32Be(pid), encodeI32Be(secret)))
	} else {
		return err("protocol: BackendKeyData pid/secret outside signed 32-bit range")
	}
}

// Encode a backend ReadyForQuery ('Z') message; status must be 73 ('I'), 84 ('T'), or 69 ('E').
func pgEncodeReady(status int64) Result[string, string] {
	if ((status == 73) || (status == 84) || (status == 69)) {
		return ok(alSub(bytesU64((90 | (alWrap(alShl(5, 32)) | alWrap(alShl(status, 40))))), 0, 6))
	} else {
		return err("protocol: ReadyForQuery status must be I, T, or E")
	}
}

// Validate all column descriptors and compute total RowDescription body bytes (-1 on invalid column, -2 on > 4096 cols).
// local
func colDescsMeasure(cols []PgColDesc, cnt int64, blen int64) struct{ Head int64; Tail int64 } {
	if (cnt > 4096) {
		return struct{ Head int64; Tail int64 }{Head: -2, Tail: 0}
	} else if (cols == nil) {
		return struct{ Head int64; Tail int64 }{Head: cnt, Tail: blen}
	} else {
		c := alHead(cols)
		if ((!alTruthy(hasNul(pgcoldescName(c)))) &&
			alTruthy(u32P(pgcoldescTableOid(c))) &&
			alTruthy(i16P(pgcoldescAttrNum(c))) &&
			alTruthy(u32P(pgcoldescTypeOid(c))) &&
			alTruthy(i16P(pgcoldescTypeSize(c))) &&
			alTruthy(i32P(pgcoldescTypeMod(c))) &&
			alTruthy(i16P(pgcoldescFmtCode(c)))) {
			nlen := alLen(pgcoldescName(c))
			return colDescsMeasure(
				alTail(cols),
				alWrap((cnt + 1)),
				func() any { if ((blen > 16777212) || (nlen > 16777212)) { return 16777213 }; return alWrap((blen + alWrap((nlen + 19)))) }(),
			)
		} else {
			return struct{ Head int64; Tail int64 }{Head: -1, Tail: 0}
		}
	}
}

// Push all PgColDesc wire chunks onto reversed list acc for a single-pass bytes-concat.
// local
func pushColDescs(cols []PgColDesc, acc []string) []string {
	if (cols == nil) {
		return acc
	} else {
		c := alHead(cols)
		toid := pgcoldescTableOid(c)
		anum := pgcoldescAttrNum(c)
		tyoid := pgcoldescTypeOid(c)
		tsize := pgcoldescTypeSize(c)
		tmod := pgcoldescTypeMod(c)
		fcode := pgcoldescFmtCode(c)
		nulB := bytesByte(0)
		return pushColDescs(
			alTail(cols),
			alCons(encodeI16Be(fcode), alCons(encodeI32Be(tmod), alCons(encodeI16Be(tsize), alCons(encodeI32Be(tyoid), alCons(encodeI16Be(anum), alCons(encodeI32Be(toid), alCons(nulB, alCons(pgcoldescName(c), acc)))))))),
		)
	}
}

// Encode a backend RowDescription ('T') message with at most PG-MAX-COLS validated columns in one copy.
func pgEncodeRowDesc(cols []PgColDesc) Result[string, string] {
	m := colDescsMeasure(cols, 0, 2)
	cnt := alHead(m)
	blen := alTail(m)
	if (cnt == -2) {
		return err("limit: RowDescription exceeds 4096 columns")
	} else if (cnt == -1) {
		return err("protocol: invalid RowDescription column descriptor")
	} else if (blen > 16777212) {
		return err("limit: Postgres message body exceeds 16 MiB")
	} else {
		return ok(bytesConcat(reverse(pushColDescs(cols, alCons(encodeI16Be(cnt), []any{encodeMsgHdr(84, alWrap((4 + blen)))})))))
	}
}

// Count DataRow fields and compute total body byte length in one pass.
// local
func dataRowMeasure(fields []*string, cnt int64, blen int64) struct{ Head int64; Tail int64 } {
	if (cnt > 4096) {
		return struct{ Head int64; Tail int64 }{Head: -2, Tail: 0}
	} else if (fields == nil) {
		return struct{ Head int64; Tail int64 }{Head: cnt, Tail: blen}
	} else {
		f := alHead(fields)
		flen := func() any { if (f == nil) { return 0 }; return alLen(f) }()
		return dataRowMeasure(
			alTail(fields),
			alWrap((cnt + 1)),
			func() any { if ((blen > 16777212) || (flen > 16777212)) { return 16777213 }; return alWrap((blen + alWrap((4 + flen)))) }(),
		)
	}
}

// Push all DataRow field chunks onto reversed list acc for a single-pass bytes-concat.
// local
func pushRowFields(fields []*string, acc []string) []string {
	if (fields == nil) {
		return acc
	} else {
		f := alHead(fields)
		if (f == nil) {
			return pushRowFields(alTail(fields), alCons(bytesU32(4294967295), acc))
		} else {
			return pushRowFields(alTail(fields), alCons(f, alCons(encodeI32Be(alLen(f)), acc)))
		}
	}
}

// Encode a backend DataRow ('D') message with at most PG-MAX-COLS fields in a single copy.
func pgEncodeDataRow(fields []*string) Result[string, string] {
	m := dataRowMeasure(fields, 0, 2)
	cnt := alHead(m)
	blen := alTail(m)
	if (cnt == -2) {
		return err("limit: DataRow exceeds 4096 fields")
	} else if (blen > 16777212) {
		return err("limit: Postgres message body exceeds 16 MiB")
	} else {
		return ok(bytesConcat(reverse(pushRowFields(fields, alCons(encodeI16Be(cnt), []any{encodeMsgHdr(68, alWrap((4 + blen)))})))))
	}
}

// Encode a backend CommandComplete ('C') message.
func pgEncodeCmdComplete(tag string) Result[string, string] {
	return encodeCstrMsg(67, tag, "CommandComplete tag")
}

// Return t iff every error field has a non-zero code byte and a NUL-free value.
// local
func errFieldsOkP(fields []struct{ Head int64; Tail string }) bool {
	if (fields == nil) {
		return true
	} else if ((alHead(alHead(fields)) < 1) ||
		(alHead(alHead(fields)) > 255) ||
		alTruthy(hasNul(alTail(alHead(fields))))) {
		return nil
	} else {
		return errFieldsOkP(alTail(fields))
	}
}

// Compute exact ErrorResponse body byte length, stopping early once acc exceeds limit.
// local
func errFieldsBodySize(fields []struct{ Head int64; Tail string }, acc int64, limit int64) int64 {
	if (acc > limit) {
		return acc
	} else if (fields == nil) {
		return acc
	} else {
		vlen := alLen(alTail(alHead(fields)))
		if (vlen > limit) {
			return alWrap((limit + 1))
		} else {
			return errFieldsBodySize(alTail(fields), alWrap((alWrap((acc + 2)) + vlen)), limit)
		}
	}
}

// Encode error/notice field pairs followed by a terminating NUL byte.
// local
func encodeErrFields(fields []struct{ Head int64; Tail string }, acc []string) string {
	if (fields == nil) {
		return bytesConcat(reverse(alCons(bytesByte(0), acc)))
	} else {
		kv := alHead(fields)
		return encodeErrFields(
			alTail(fields),
			alCons(bytesByte(0), alCons(alTail(kv), alCons(bytesByte(alHead(kv)), acc))),
		)
	}
}

// Encode a backend ErrorResponse ('E') message from at most PG-MAX-ERR-FIELDS (code . text) pairs.
func pgEncodeError(fields []struct{ Head int64; Tail string }) Result[string, string] {
	if (alLen(fields) > 256) {
		return err("limit: ErrorResponse exceeds 256 fields")
	} else if (!alTruthy(errFieldsOkP(fields))) {
		return err("protocol: invalid ErrorResponse field code or NUL in text")
	} else if (errFieldsBodySize(fields, 1, 16777212) > 16777212) {
		return err("limit: Postgres message body exceeds 16 MiB")
	} else {
		return encodeTaggedMsg(69, encodeErrFields(fields, nil))
	}
}

// Unwrap Result bindings sequentially, short-circuiting immediately on Err.
// macro
func letOk(bnds any, body ...any) any {
	go_ := func(self any, bs any) any {
		if (bs == nil) {
			if (alTail(body) == nil) {
				return alHead(body)
			} else {
				return alCons(alSym("progn"), body)
			}
		} else {
			v := alHead(alHead(bs))
			expr := alHead(alTail(alHead(bs)))
			return []any{
				alSym("match"),
				expr,
				[]any{[]any{alSym("err"), alSym("__e")}, []any{alSym("err"), alSym("__e")}},
				[]any{[]any{alSym("ok"), v}, self(self, alTail(bs))},
			}
		}
	}
	return go_(go_, bnds)
}

// Decode a 2-byte-counted Postgres table payload (RowDescription or DataRow) with 0..4096 bounds.
// macro
func decodePgCounted(blen any, buf any, bstart any, bend any, label any, decFn any, ctor any) any {
	return []any{
		alSym("if"),
		[]any{alSym("fx<"), blen, 2},
		[]any{alSym("err"), alCat("protocol: truncated ", label, " header")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("ncols"), []any{alSym("decode-i16-be"), buf, bstart}}},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("fx<"), alSym("ncols"), 0},
					[]any{alSym("fx>"), alSym("ncols"), 4096},
				},
				[]any{alSym("err"), alCat("limit: ", label, " column count out of bounds")},
				[]any{
					alSym("let-ok"),
					[]any{
						[]any{
							alSym("items"),
							[]any{decFn, buf, []any{alSym("fx+"), bstart, 2}, bend, alSym("ncols"), nil},
						},
					},
					[]any{alSym("ok"), []any{ctor, alSym("items")}},
				},
			},
		},
	}
}

// Emit a synchronous connection-actor RPC: fast-fail if dead, drain stale replies, send req, await matching ref
// via sliced liveness probing (zero leaked monitors) so a mid-RPC actor exit unblocks within 25 ms.
// macro
func pgConnRpc(conn any, reqCtor any, reqArgs any, awaitFn any, deadVal any, timeoutVal any) any {
	return []any{
		alSym("let"),
		[]any{[]any{alSym("actor"), []any{alSym("pgconn-actor"), conn}}},
		[]any{
			alSym("if"),
			[]any{alSym("not"), []any{alSym("__acr_rt_pid_alive"), alSym("actor")}},
			deadVal,
			[]any{
				alSym("progn"),
				[]any{alSym("drain-pg-replies")},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("ref"), []any{alSym("fresh-ref")}},
						[]any{alSym("wait"), []any{alSym("reply-wait-ms"), conn}},
					},
					[]any{
						alSym("send"),
						alSym("actor"),
						alCons(reqCtor, alCons([]any{alSym("self")}, alCons(alSym("ref"), reqArgs))),
					},
					[]any{awaitFn, alSym("actor"), alSym("ref"), 25, alSym("wait"), deadVal, timeoutVal},
				},
			},
		},
	}
}

// Read a NUL-terminated C-string starting at pos within [pos, end), returning (Ok (cons str next-pos)).
// local
func readCstr(buf string, pos int64, end int64) Result[struct{ Head string; Tail int64 }, string] {
	if (pos >= end) {
		return err("protocol: missing NUL terminator in Postgres string")
	} else {
		nul := bytesFindByte(buf, pos, 0)
		if ((nul < 0) || (nul >= end)) {
			return err("protocol: unterminated C-string in Postgres message")
		} else {
			return ok(alCons(alSub(buf, pos, nul), alWrap((nul + 1))))
		}
	}
}

// Decode rem column descriptors from a RowDescription body that must end exactly at end.
// local
func decodeRowDescCols(buf string, pos int64, end int64, rem int64, acc []PgColDesc) Result[[]PgColDesc, string] {
	if (rem == 0) {
		if (pos == end) {
			return ok(reverse(acc))
		} else {
			return err("protocol: trailing bytes in RowDescription")
		}
	} else if (pos >= end) {
		return err("protocol: missing NUL terminator in Postgres string")
	} else {
		nul := bytesFindByte(buf, pos, 0)
		if ((nul < 0) || (nul >= end)) {
			return err("protocol: unterminated C-string in Postgres message")
		} else {
			p := alWrap((nul + 1))
			if (alWrap((p + 18)) > end) {
				return err("protocol: truncated RowDescription column metadata")
			} else {
				col := makePgcoldesc(
					alSub(buf, pos, nul),
					decodeU32Be(buf, p),
					decodeI16Be(buf, alWrap((p + 4))),
					decodeU32Be(buf, alWrap((p + 6))),
					decodeI16Be(buf, alWrap((p + 10))),
					decodeI32Be(buf, alWrap((p + 12))),
					decodeI16Be(buf, alWrap((p + 16))),
				)
				return decodeRowDescCols(buf, alWrap((p + 18)), end, alWrap((rem - 1)), alCons(col, acc))
			}
		}
	}
}

// Decode rem column values from a DataRow body that must end exactly at end.
// local
func decodeDataRowFields(buf string, pos int64, end int64, rem int64, acc []*string) Result[[]*string, string] {
	if (rem == 0) {
		if (pos == end) {
			return ok(reverse(acc))
		} else {
			return err("protocol: trailing bytes in DataRow")
		}
	} else if (alWrap((pos + 4)) > end) {
		return err("protocol: truncated DataRow column length")
	} else {
		flen := decodeI32Be(buf, pos)
		vstart := alWrap((pos + 4))
		if (flen == -1) {
			return decodeDataRowFields(buf, vstart, end, alWrap((rem - 1)), alCons(nil, acc))
		} else if (flen < -1) {
			return err("protocol: invalid negative DataRow field length")
		} else if (flen > alWrap((end - vstart))) {
			return err("protocol: DataRow field length exceeds message body")
		} else {
			return decodeDataRowFields(
				buf,
				alWrap((vstart + flen)),
				end,
				alWrap((rem - 1)),
				alCons(alSub(buf, vstart, alWrap((vstart + flen))), acc),
			)
		}
	}
}

// Decode at most PG-MAX-ERR-FIELDS (code . text) pairs from an ErrorResponse or NoticeResponse body.
// local
func decodeErrFields(buf string, pos int64, end int64, count int64, acc []struct{ Head int64; Tail string }) Result[[]struct{ Head int64; Tail string }, string] {
	if (pos >= end) {
		return err("protocol: ErrorResponse missing terminating NUL byte")
	} else {
		code := alAt(buf, pos)
		if (code == 0) {
			if (alWrap((pos + 1)) == end) {
				return ok(reverse(acc))
			} else {
				return err("protocol: trailing bytes in ErrorResponse")
			}
		} else if (count >= 256) {
			return err("limit: ErrorResponse exceeds 256 fields")
		} else {
			return letOk(
				(sp(readCstr(buf, alWrap((pos + 1)), end)))(),
				decodeErrFields(
					buf,
					alTail(sp),
					end,
					alWrap((count + 1)),
					alCons(alCons(code, alHead(sp)), acc),
				),
			)
		}
	}
}

// Decode a framed backend message body given its tag byte and body bounds [bstart, bend), requiring
// every known message to consume its body exactly.
// local
func decodePgBody(tag int64, buf string, bstart int64, bend int64) Result[PgMsg, string] {
	blen := alWrap((bend - bstart))
	if (tag == 82) {
		if (blen < 4) {
			return err("protocol: truncated Authentication message")
		} else {
			code := decodeI32Be(buf, bstart)
			if (code == 0) {
				if (blen == 4) {
					return ok(PgAuthOk{})
				} else {
					return err("protocol: AuthenticationOk must be 4 bytes")
				}
			} else if (code == 3) {
				if (blen == 4) {
					return ok(PgAuthCleartext{})
				} else {
					return err("protocol: AuthenticationCleartextPassword must be 4 bytes")
				}
			} else if (code == 5) {
				if (!(blen == 8)) {
					return err("protocol: AuthenticationMD5Password requires 4-byte salt")
				} else {
					return ok(PgAuthMD5{Salt: alSub(buf, alWrap((bstart + 4)), bend)})
				}
			} else {
				return ok(PgAuthUnsupported{Code: code})
			}
		}
	} else if (tag == 83) {
		return letOk(
			(np(readCstr(buf, bstart, bend)))(vp(readCstr(buf, alTail(np), bend))),
			func() any { if (alTail(vp) == bend) { return ok(PgParamStatus{Name: alHead(np), Val: alHead(vp)}) }; return err("protocol: trailing bytes in ParameterStatus") }(),
		)
	} else if (tag == 75) {
		if (!(blen == 8)) {
			return err("protocol: BackendKeyData must be 8 bytes")
		} else {
			return ok(PgBackendKey{Pid: decodeI32Be(buf, bstart), Secret: decodeI32Be(buf, alWrap((bstart + 4)))})
		}
	} else if (tag == 90) {
		if (!(blen == 1)) {
			return err("protocol: ReadyForQuery must be 1 byte")
		} else {
			st := alAt(buf, bstart)
			if ((st == 73) || (st == 84) || (st == 69)) {
				return ok(PgReadyForQuery{Status: st})
			} else {
				return err("protocol: invalid ReadyForQuery transaction status")
			}
		}
	} else if (tag == 84) {
		return decodePgCounted(blen, buf, bstart, bend, "RowDescription", decodeRowDescCols, pgrowdesc)
	} else if (tag == 68) {
		return decodePgCounted(blen, buf, bstart, bend, "DataRow", decodeDataRowFields, pgdatarow)
	} else if (tag == 67) {
		if (bstart >= bend) {
			return err("protocol: missing NUL terminator in Postgres string")
		} else {
			nul := bytesFindByte(buf, bstart, 0)
			if ((nul < 0) || (nul >= bend)) {
				return err("protocol: unterminated C-string in Postgres message")
			} else if (alWrap((nul + 1)) == bend) {
				return ok(PgCmdComplete{Tag: alSub(buf, bstart, nul)})
			} else {
				return err("protocol: trailing bytes in CommandComplete")
			}
		}
	} else if (tag == 73) {
		if (blen == 0) {
			return ok(PgEmptyQuery{})
		} else {
			return err("protocol: EmptyQueryResponse must be empty")
		}
	} else if (tag == 69) {
		return letOk((fs(decodeErrFields(buf, bstart, bend, 0, nil)))(), ok(PgErrorResp{Fields: fs}))
	} else if (tag == 78) {
		return letOk((fs(decodeErrFields(buf, bstart, bend, 0, nil)))(), ok(PgNoticeResp{Fields: fs}))
	} else {
		return ok(PgUnknown{Tag: tag, Body: alSub(buf, bstart, bend)})
	}
}

// Decode one PostgreSQL backend wire frame starting at pos, enforcing the 16 MiB message bound.
// Bounds are written as `pos > n - k` so an extreme pos can never wrap the 61-bit fixnum sum.
func pgDecodeMsgAt(buf string, pos int64) Result[struct{ Head PgMsg; Tail int64 }, string] {
	n := alLen(buf)
	if (pos < 0) {
		return err("protocol: negative decode offset")
	} else if (pos > alWrap((n - 5))) {
		return err("incomplete: awaiting 5-byte Postgres header")
	} else {
		tag := alAt(buf, pos)
		mlen := decodeI32Be(buf, alWrap((pos + 1)))
		if (mlen < 4) {
			return err("limit: Postgres message length < 4")
		} else if (mlen > 16777216) {
			return err("limit: Postgres message length exceeds 16 MiB")
		} else if (mlen > alWrap((n - alWrap((pos + 1))))) {
			return err("incomplete: awaiting Postgres message payload")
		} else {
			bstart := alWrap((pos + 5))
			bend := alWrap((alWrap((pos + 1)) + mlen))
			return letOk((msg(decodePgBody(tag, buf, bstart, bend)))(), ok(alCons(msg, bend)))
		}
	}
}

// Decode a single PostgreSQL backend wire message starting at offset 0.
func pgDecodeMsg(buf string) Result[PgMsg, string] {
	return letOk((p(pgDecodeMsgAt(buf, 0)))(), ok(alHead(p)))
}

// Find the first field value matching byte code in an ErrorResponse field list.
// local
func findErrField(fields []struct{ Head int64; Tail string }, code int64) *string {
	if (fields == nil) {
		return nil
	} else {
		kv := alHead(fields)
		if (alHead(kv) == code) {
			return alTail(kv)
		} else {
			return findErrField(alTail(fields), code)
		}
	}
}

// Format a PostgreSQL ErrorResponse field list into a human-readable diagnostic string, falling back
// to the non-localized 'V' severity field when localized 'S' is absent.
func pgErrorMessage(fields []struct{ Head int64; Tail string }) string {
	sevS := findErrField(fields, 83)
	sev := func() any { if (sevS == nil) { return findErrField(fields, 86) }; return sevS }()
	sqlstate := findErrField(fields, 67)
	msg := findErrField(fields, 77)
	return alCat(func() any { if (sev == nil) { return "ERROR" }; return sev }(), func() any { if (sqlstate == nil) { return "" }; return alCat(" [", sqlstate, "]") }(), ": ", func() any { if (msg == nil) { return "unknown Postgres error" }; return msg }())
}

// Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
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

// Process-wide unique correlation ref via acr-make-ref (falling back to monotonic clock on stock runtime).
// local
// !caps: (!io !actors)
func freshRef() int64 {
	r := ref.acrMakeRef()
	if (r == nil) {
		return sysTimeNs()
	} else {
		return r
	}
}

// Return t iff err starts with "incomplete:" (indicating more socket bytes are needed).
// local
func errIncompleteP(err string) bool {
	return stringEqAt(err, 0, "incomplete:")
}

// Monotonic deadline in nanoseconds timeout-ms from now.
// local
// !caps: !io
func deadlineAfter(timeoutMs int64) int64 {
	return alWrap((sysTimeNs() + alWrap((timeoutMs * 1000000))))
}

// Milliseconds left before deadline (rounded up), or 0 once it has passed.
// local
// !caps: !io
func remainingMs(deadline int64) int64 {
	left := alWrap((deadline - sysTimeNs()))
	if (left <= 0) {
		return 0
	} else {
		return alWrap((alWrap(alDiv(left, 1000000)) + 1))
	}
}

// Write all bytes of data to fd before deadline.
// local
// !caps: !io
func tcpWriteAll(fd int64, data string, deadline int64) bool {
	tmo := remainingMs(deadline)
	if (tmo <= 0) {
		return nil
	} else {
		w := net.acrTcpWriteOpt(fd, data, tmo)
		return ((!(w == nil)) && (w == alLen(data)))
	}
}

// Encode a fallible frontend message and write it before deadline, returning nil on any failure.
// local
// !caps: !io
func writeMsg(fd int64, msg Result[string, string], deadline int64) bool {
	_ = msg
	if false {
		return nil
	}
	if false {
		return tcpWriteAll(fd, wire, deadline)
	}
	panic("non-exhaustive")
}

// Join a newest-first chunk list into one buffer with a single copy.
// local
func joinChunks(chunks []string) string {
	if (alTail(chunks) == nil) {
		return alHead(chunks)
	} else {
		return bytesConcat(reverse(chunks))
	}
}

// Total bytes buf must reach before its leading frame can decode: the 5-byte header, then the exact
// frame size the header declares.
// local
func pgNeed(buf string) int64 {
	n := alLen(buf)
	if (n < 5) {
		return 5
	} else {
		mlen := decodeI32Be(buf, 1)
		if ((mlen < 4) || (mlen > 16777216)) {
			return alWrap((n + 1))
		} else {
			return alWrap((1 + mlen))
		}
	}
}

// Accumulate socket chunks without re-copying until total reaches need, then join once and decode.
// local
// !caps: !io
func pgFill(fd int64, chunks []string, total int64, need int64, deadline int64) Result[struct{ Head PgMsg; Tail struct{ Head string; Tail int64 } }, string] {
	if (total >= need) {
		return readOnePgMsg(fd, alCons(joinChunks(chunks), 0), deadline)
	} else {
		tmo := remainingMs(deadline)
		if (tmo <= 0) {
			return err("io: Postgres request deadline exceeded")
		} else {
			chunk := net.acrTcpReadOpt(fd, 65536, tmo)
			if (chunk == nil) {
				return err("io: TCP read timeout or error")
			} else if (alLen(chunk) == 0) {
				return err("io: unexpected EOF from Postgres server")
			} else {
				return pgFill(fd, alCons(chunk, chunks), alWrap((total + alLen(chunk))), need, deadline)
			}
		}
	}
}

// Read one complete PostgreSQL backend message at cursor cur (buffer . offset). Buffered messages
// decode in place without copying; otherwise the unread tail is compacted once and more is read.
// local
// !caps: !io
func readOnePgMsg(fd int64, cur struct{ Head string; Tail int64 }, deadline int64) Result[struct{ Head PgMsg; Tail struct{ Head string; Tail int64 } }, string] {
	buf := cur.Head
	pos := cur.Tail
	_ = pgDecodeMsgAt(buf, pos)
	if false {
		return ok(alCons(alHead(p), alCons(buf, alTail(p))))
	}
	if false {
		if alTruthy(errIncompleteP(e)) {
			rest := func() any { if (pos == 0) { return buf }; return alSub(buf, pos, alLen(buf)) }()
			return pgFill(fd, []any{rest}, alLen(rest), pgNeed(rest), deadline)
		} else {
			return err(e)
		}
	}
	panic("non-exhaustive")
}

// Compact a cursor to its unread tail, copying at most once per request.
// local
func curRest(cur struct{ Head string; Tail int64 }) string {
	buf := cur.Head
	pos := cur.Tail
	if (pos == 0) {
		return buf
	} else if (pos >= alLen(buf)) {
		return ""
	} else {
		return alSub(buf, pos, alLen(buf))
	}
}

// Drive the PostgreSQL v3.0 startup and authentication loop until ReadyForQuery. auth-st is 0 before
// any challenge, 1 after answering the single permitted challenge, and 2 after AuthenticationOk;
// ReadyForQuery, ParameterStatus, and BackendKeyData are accepted only once authenticated, and the
// loop fails closed after PG-MAX-STARTUP-MSGS messages.
// local
// !caps: !io
func pgStartupLoop(fd int64, cur struct{ Head string; Tail int64 }, user string, password string, deadline int64, bpid int64, bsec int64, params []struct{ Head string; Tail string }, steps int64, authSt int64) Result[PgStartupState, string] {
	__xar_m := func() any { if (steps >= 4096) { return err("limit: Postgres startup exceeded 4096 messages") }; return readOnePgMsg(fd, cur, deadline) }()
	if false {
		return err(e)
	}
	if false {
		msg := alHead(p)
		nbuf := alTail(p)
		next := alWrap((steps + 1))
		__xar_m_2 := msg
		if _, ok := __xar_m_2.(PgAuthOk); ok {
			if (authSt == 2) {
				return err("protocol: duplicate AuthenticationOk")
			} else {
				return pgStartupLoop(fd, nbuf, user, password, deadline, bpid, bsec, params, next, 2)
			}
		}
		if _, ok := __xar_m_2.(PgAuthCleartext); ok {
			if (!(authSt == 0)) {
				return err("auth: repeated or post-authentication challenge rejected")
			} else if (!(alTruthy(writeMsg(fd, pgEncodePassword(password), deadline)))) {
				return err("io: failed sending cleartext PasswordMessage")
			} else {
				return pgStartupLoop(fd, nbuf, user, password, deadline, bpid, bsec, params, next, 1)
			}
		}
		if __xar_v, ok := __xar_m_2.(PgAuthMD5); ok {
			salt := __xar_v.Salt
			_ = salt
			if (!(authSt == 0)) {
				return err("auth: repeated or post-authentication challenge rejected")
			} else if (!(alTruthy(writeMsg(fd, pgEncodePassword(pgMd5Password(user, password, salt)), deadline)))) {
				return err("io: failed sending MD5 PasswordMessage")
			} else {
				return pgStartupLoop(fd, nbuf, user, password, deadline, bpid, bsec, params, next, 1)
			}
		}
		if __xar_v, ok := __xar_m_2.(PgAuthUnsupported); ok {
			code := __xar_v.Code
			_ = code
			return err(alCat("auth: unsupported Postgres auth method ", alStr(code)))
		}
		if __xar_v, ok := __xar_m_2.(PgParamStatus); ok {
			k := __xar_v.Name
			_ = k
			v := __xar_v.Val
			_ = v
			if (authSt == 2) {
				return pgStartupLoop(
					fd,
					nbuf,
					user,
					password,
					deadline,
					bpid,
					bsec,
					alCons(alCons(k, v), params),
					next,
					authSt,
				)
			} else {
				return err("protocol: ParameterStatus before AuthenticationOk")
			}
		}
		if __xar_v, ok := __xar_m_2.(PgBackendKey); ok {
			pid := __xar_v.Pid
			_ = pid
			sec := __xar_v.Secret
			_ = sec
			if (authSt == 2) {
				return pgStartupLoop(fd, nbuf, user, password, deadline, pid, sec, params, next, authSt)
			} else {
				return err("protocol: BackendKeyData before AuthenticationOk")
			}
		}
		if __xar_v, ok := __xar_m_2.(PgErrorResp); ok {
			fs := __xar_v.Fields
			_ = fs
			return err(pgErrorMessage(fs))
		}
		if _, ok := __xar_m_2.(PgNoticeResp); ok {
			return pgStartupLoop(fd, nbuf, user, password, deadline, bpid, bsec, params, next, authSt)
		}
		if _, ok := __xar_m_2.(PgReadyForQuery); ok {
			if (authSt == 2) {
				return ok(makePgstartupstate(bpid, bsec, reverse(params), curRest(nbuf)))
			} else {
				return err("auth: ReadyForQuery before AuthenticationOk")
			}
		}
		if __xar_v, ok := __xar_m_2.(PgUnknown); ok {
			utag := __xar_v.Tag
			_ = utag
			if (utag == 118) {
				return pgStartupLoop(fd, nbuf, user, password, deadline, bpid, bsec, params, next, authSt)
			} else {
				return err("protocol: unexpected backend message during Postgres startup")
			}
		}
		return err("protocol: unexpected backend message during Postgres startup")
	}
	panic("non-exhaustive")
}

// Sum the payload bytes of one DataRow (SQL NULL counts as 0) plus 16 bytes per-field overhead.
// local
func rowBytes(fs []*string, acc int64) int64 {
	if (fs == nil) {
		return acc
	} else {
		f := alHead(fs)
		return rowBytes(
			alTail(fs),
			alWrap((acc + alWrap((16 + func() any { if (f == nil) { return 0 }; return alLen(f) }())))),
		)
	}
}

// Collect RowDescription, DataRow*, CommandComplete, and ErrorResponse until ReadyForQuery.
// Rows of a multi-statement query are concatenated (cols and tag come from the last statement).
// Each DataRow must match the active RowDescription column count. Results are bounded by PG-MAX-ROWS,
// PG-MAX-RESULT-BYTES, and PG-MAX-QUERY-MSGS. One CopyIn/CopyBoth request is refused with CopyFail;
// CopyOut, stray CopyData/CopyDone, or repeated CopyIn fail closed.
// local
// !caps: !io
func pgQueryLoop(fd int64, cur struct{ Head string; Tail int64 }, deadline int64, cols []PgColDesc, hasRd bool, ncols int64, rows [][]*string, nrows int64, nbytes int64, tag string, errMsg *string, steps int64, copyFailed bool) Result[struct{ Head Result[PgQueryResult, string]; Tail struct{ Head string; Tail int64 } }, string] {
	__xar_m := func() any { if (steps >= 65536) { return err("limit: Postgres query exceeded 65536 non-DataRow messages") }; return readOnePgMsg(fd, cur, deadline) }()
	if false {
		if (errMsg == nil) {
			return err(e)
		} else {
			return err(alCat(errMsg, " (connection lost: ", e, ")"))
		}
	}
	if false {
		msg := alHead(p)
		nbuf := alTail(p)
		next := alWrap((steps + 1))
		__xar_m_2 := msg
		if __xar_v, ok := __xar_m_2.(PgRowDesc); ok {
			cs := __xar_v.Cols
			_ = cs
			return pgQueryLoop(
				fd,
				nbuf,
				deadline,
				cs,
				true,
				alLen(cs),
				rows,
				nrows,
				nbytes,
				tag,
				errMsg,
				next,
				copyFailed,
			)
		}
		if __xar_v, ok := __xar_m_2.(PgDataRow); ok {
			fs := __xar_v.Fields
			_ = fs
			nb := rowBytes(fs, nbytes)
			if ((!alTruthy(hasRd)) || (!(alLen(fs) == ncols))) {
				return err("protocol: DataRow column count does not match RowDescription")
			} else if (nrows >= 100000) {
				return err("limit: Postgres query result exceeded 100000 rows")
			} else if (nb > 67108864) {
				return err("limit: Postgres query result exceeded 64 MiB")
			} else {
				return pgQueryLoop(
					fd,
					nbuf,
					deadline,
					cols,
					hasRd,
					ncols,
					alCons(fs, rows),
					alWrap((nrows + 1)),
					nb,
					tag,
					errMsg,
					steps,
					copyFailed,
				)
			}
		}
		if __xar_v, ok := __xar_m_2.(PgCmdComplete); ok {
			ctag := __xar_v.Tag
			_ = ctag
			return pgQueryLoop(
				fd,
				nbuf,
				deadline,
				cols,
				nil,
				0,
				rows,
				nrows,
				nbytes,
				ctag,
				errMsg,
				next,
				copyFailed,
			)
		}
		if _, ok := __xar_m_2.(PgEmptyQuery); ok {
			return pgQueryLoop(fd, nbuf, deadline, cols, nil, 0, rows, nrows, nbytes, "", errMsg, next, copyFailed)
		}
		if __xar_v, ok := __xar_m_2.(PgErrorResp); ok {
			fs := __xar_v.Fields
			_ = fs
			firstErr := func() any { if (errMsg == nil) { return pgErrorMessage(fs) }; return errMsg }()
			return pgQueryLoop(
				fd,
				nbuf,
				deadline,
				cols,
				nil,
				0,
				rows,
				nrows,
				nbytes,
				tag,
				firstErr,
				next,
				copyFailed,
			)
		}
		if _, ok := __xar_m_2.(PgReadyForQuery); ok {
			if (!(errMsg == nil)) {
				return ok(alCons(err(errMsg), nbuf))
			} else {
				return ok(alCons(ok(makePgqueryresult(cols, reverse(rows), tag)), nbuf))
			}
		}
		if __xar_v, ok := __xar_m_2.(PgUnknown); ok {
			utag := __xar_v.Tag
			_ = utag
			if ((utag == 71) || (utag == 87)) {
				if alTruthy(copyFailed) {
					return err("protocol: repeated CopyInResponse after CopyFail")
				} else if alTruthy(writeMsg(fd, pgEncodeCopyFail("COPY is not supported by acr_pg"), deadline)) {
					return pgQueryLoop(
						fd,
						nbuf,
						deadline,
						cols,
						hasRd,
						ncols,
						rows,
						nrows,
						nbytes,
						tag,
						errMsg,
						next,
						true,
					)
				} else {
					return err("io: failed sending CopyFail")
				}
			} else if (utag == 72) {
				return err("protocol: COPY TO STDOUT (CopyOutResponse) is not supported by acr_pg")
			} else if ((utag == 100) || (utag == 99)) {
				return err("protocol: unexpected CopyData/CopyDone outside COPY")
			} else {
				return pgQueryLoop(
					fd,
					nbuf,
					deadline,
					cols,
					hasRd,
					ncols,
					rows,
					nrows,
					nbytes,
					tag,
					errMsg,
					next,
					copyFailed,
				)
			}
		}
		return pgQueryLoop(
			fd,
			nbuf,
			deadline,
			cols,
			hasRd,
			ncols,
			rows,
			nrows,
			nbytes,
			tag,
			errMsg,
			next,
			copyFailed,
		)
	}
	panic("non-exhaustive")
}

// Tail-recursive Wave-T9A connection actor serializing PostgreSQL queries and socket lifetime.
// Each query runs against one monotonic deadline of timeout-ms covering its write and all reads.
// local
// !caps: (!io !actors)
func pgConnLoop(fd int64, buf string, timeoutMs int64, closed bool) AlSym {
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(PgReqQuery); ok {
		reply := __xar_v.Reply
		_ = reply
		ref_2 := __xar_v.Ref
		_ = ref_2
		sql := __xar_v.Sql
		_ = sql
		if alTruthy(closed) {
			send(reply, PgQueryReply{Ref: ref_2, Res: err("io: Postgres connection closed")})
			return pgConnLoop(fd, buf, timeoutMs, true)
		} else {
			_ = pgEncodeQuery(sql)
			if false {
				send(reply, PgQueryReply{Ref: ref_2, Res: err(e)})
				return pgConnLoop(fd, buf, timeoutMs, nil)
			}
			if false {
				deadline := deadlineAfter(timeoutMs)
				if (!(alTruthy(tcpWriteAll(fd, wbytes, deadline)))) {
					net.acrTcpClose(fd)
					send(reply, PgQueryReply{Ref: ref_2, Res: err("io: failed writing Query message")})
					return pgConnLoop(fd, "", timeoutMs, true)
				} else {
					_ = pgQueryLoop(fd, alCons(buf, 0), deadline, nil, nil, 0, nil, 0, 0, "", nil, 0, nil)
					if false {
						send(reply, PgQueryReply{Ref: ref_2, Res: alHead(p)})
						return pgConnLoop(fd, curRest(alTail(p)), timeoutMs, nil)
					}
					if false {
						net.acrTcpClose(fd)
						send(reply, PgQueryReply{Ref: ref_2, Res: err(e)})
						return pgConnLoop(fd, "", timeoutMs, true)
					}
					panic("non-exhaustive")
				}
			}
			panic("non-exhaustive")
		}
	}
	if __xar_v, ok := __xar_msg.(PgReqClose); ok {
		reply := __xar_v.Reply
		_ = reply
		ref_2 := __xar_v.Ref
		_ = ref_2
		if (!alTruthy(closed)) {
			tcpWriteAll(fd, pgEncodeTerminate(), deadlineAfter(timeoutMs))
			net.acrTcpClose(fd)
		}
		send(reply, PgCloseReply{Ref: ref_2, Ok: true})
		return alSym("closed")
	}
	panic("non-exhaustive")
}

// Return t iff res is an Err.
// local
func isErrP(res Result[string, string]) bool {
	_ = res
	if false {
		return true
	}
	if false {
		return nil
	}
	panic("non-exhaustive")
}

// Connect to a PostgreSQL v3.0 server, complete authentication, and spawn a connection actor.
// timeout-ms (1..PG-MAX-TIMEOUT-MS) bounds the whole handshake and later each query end to end.
// !caps: (!io !actors)
func pgConnect(host string, port int64, user string, password string, database string, timeoutMs int64) Result[PgConn, string] {
	startup := pgEncodeStartup(user, database, nil)
	if ((timeoutMs < 1) || (timeoutMs > 3600000)) {
		return err("io: Postgres timeout-ms must be in 1..3600000")
	} else if alTruthy(hasNul(password)) {
		return err("protocol: NUL byte in Postgres password")
	} else if alTruthy(isErrP(startup)) {
		_ = startup
		if false {
			return err(e)
		}
		if false {
			return err("protocol: invalid StartupMessage")
		}
		panic("non-exhaustive")
	} else {
		deadline := deadlineAfter(timeoutMs)
		fd := net.acrTcpConnectOpt(host, port, timeoutMs)
		if (fd == nil) {
			return err("io: failed to connect to Postgres server")
		} else if (!(alTruthy(writeMsg(fd, startup, deadline)))) {
			net.acrTcpClose(fd)
			return err("io: failed sending Postgres StartupMessage")
		} else {
			_ = pgStartupLoop(fd, alCons("", 0), user, password, deadline, 0, 0, nil, 0, 0)
			if false {
				net.acrTcpClose(fd)
				return err(e)
			}
			if false {
				actor := spawn(
					func() any {
						return pgConnLoop(fd, pgstartupstateBuf(st), timeoutMs, nil)
					},
					nil,
				)
				return ok(
					makePgconn(
						actor,
						pgstartupstatePid(st),
						pgstartupstateSecret(st),
						pgstartupstateParams(st),
						timeoutMs,
					),
				)
			}
			panic("non-exhaustive")
		}
	}
}

// Caller-side reply wait: the actor's own request deadline plus queueing and scheduling slack.
// local
func replyWaitMs(conn PgConn) int64 {
	return alWrap((alWrap((2 * pgconnTimeoutMs(conn))) + 1000))
}

// Discard stale connection replies left by earlier timed-out requests of this (synchronous) caller.
// local
// !caps: !actors
func drainPgReplies() bool {
	got := func() any {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if _, ok := __xar_m.(PgQueryReply); ok {
				return true
			}
			if _, ok := __xar_m.(PgCloseReply); ok {
				return true
			}
			return nil
		}
	}()
	if alTruthy(got) {
		return drainPgReplies()
	} else {
		return true
	}
}

// Await PgQueryReply matching ref from actor up to rem ms, probing actor liveness on exponential slices
// (25..250 ms) so a dead connection actor never hangs callers until 2 * timeout-ms + 1000.
// local
// !caps: !actors
func awaitPgQuery(actor AlPid[PgConnMsg], ref int64, slice int64, rem int64, deadVal Result[PgQueryResult, string], timeoutVal Result[PgQueryResult, string]) Result[PgQueryResult, string] {
	w := func() any {
		if (rem <= 0) {
			return 0
		} else if (rem < slice) {
			return rem
		} else {
			return slice
		}
	}()
	got := func() any {
		__xar_msg := alRecvTimeout(w) // recv-match
		if __xar_msg == nil {
			return alCons(nil, timeoutVal)
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(PgQueryReply); ok {
				r := __xar_v.Ref
				_ = r
				val := __xar_v.Res
				_ = val
				if (r == ref) {
					return alCons(true, val)
				}
			}
			return nil
		}
	}()
	if alTruthy(alHead(got)) {
		return alTail(got)
	} else if (alWrap((rem - w)) <= 0) {
		return timeoutVal
	} else if alTruthy(__acr_rt_pid_alive(actor)) {
		return awaitPgQuery(
			actor,
			ref,
			func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 250 }(),
			alWrap((rem - w)),
			deadVal,
			timeoutVal,
		)
	} else {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return deadVal
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(PgQueryReply); ok {
				r := __xar_v.Ref
				_ = r
				val := __xar_v.Res
				_ = val
				if (r == ref) {
					return val
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Execute a simple SQL query on conn and return (Ok PgQueryResult) or (Err message).
// !caps: (!io !actors)
func pgQuery(conn PgConn, sql string) Result[PgQueryResult, string] {
	if alTruthy(hasNul(sql)) {
		return err("protocol: NUL byte in Postgres simple-query SQL")
	} else if (alLen(sql) > 16777211) {
		return err("limit: Postgres message body exceeds 16 MiB")
	} else {
		return pgConnRpc(
			conn,
			pgreqquery,
			sql(),
			awaitPgQuery,
			err("io: Postgres connection closed"),
			err("io: pg-query actor reply timeout"),
		)
	}
}

// Send PostgreSQL Terminate ('X'), close the TCP socket, stop the connection actor, and consume
// its DOWN so subsequent operations observe the closed actor immediately with zero stale mail.
// !caps: (!io !actors)
func pgClose(conn PgConn) bool {
	actor := pgconnActor(conn)
	if (!alTruthy(__acr_rt_pid_alive(actor))) {
		return nil
	} else {
		drainPgReplies()
		ref_2 := freshRef()
		wait := replyWaitMs(conn)
		monitor(actor)
		send(actor, PgReqClose{Reply: self(), Ref: ref_2})
		__xar_msg := alRecvTimeout(wait) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(PgCloseReply); ok {
				r := __xar_v.Ref
				_ = r
				ok := __xar_v.Ok
				_ = ok
				if (r == ref_2) {
					{
						__xar_msg_2 := alRecvTimeout(2000) // recv-match
						if __xar_msg_2 == nil {
							_ = nil
						} else {
							__xar_m_2 := alAt(__xar_msg_2, 1)
							if ((alIsPair(__xar_m_2) &&
									(alHead(__xar_m_2) == alSym("down")) &&
									(alIsPair(alTail(__xar_m_2)) &&
										(alIsPair(alTail(alTail(__xar_m_2))) && (alTail(alTail(alTail(__xar_m_2))) == nil)))) &&
								func() bool { p := alHead(alTail(__xar_m_2)); _ = p; return alEqual(p, actor) }()) {
								p := alHead(alTail(__xar_m_2))
								_ = p
								_ = true
							}
						}
					}
					return ok
				}
			}
			if (alIsPair(__xar_m) &&
				(alHead(__xar_m) == alSym("down")) &&
				(alIsPair(alTail(__xar_m)) &&
					(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
				p := alHead(alTail(__xar_m))
				_ = p
				if alEqual(p, actor) {
					return nil
				}
			}
			panic("non-exhaustive")
		}
	}
}

