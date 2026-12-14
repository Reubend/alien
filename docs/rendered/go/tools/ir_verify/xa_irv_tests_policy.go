// [Alien pure view (go) | 84 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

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
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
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
func alPut(m any, k, v any) any {
	if mp, ok := m.(map[any]any); ok {
		out := make(map[any]any, len(mp)+1)
		for mk, mv := range mp { out[mk] = mv }
		out[k] = v
		return out
	}
	return m
}
func alValues(xs ...any) []any { return xs }

// Build a 6-element MIR dump fixture with explicit jump-table metadata `jtbls`.
// local
func xavPolJtblDump(fname string, ngc int64, insts []any, jtbls []any) []any {
	return []any{
		alSym("xa-air-mir-dump"),
		"v1pol",
		nil,
		nil,
		[]any{[]any{fname, ngc, 80, true, insts, jtbls}},
	}
}

// Build a 5-element MIR dump fixture (no jump-table metadata).
// local
func xavPolDump(fname string, ngc int64, insts []any) []any {
	return []any{alSym("xa-air-mir-dump"), "v1pol", nil, nil, []any{[]any{fname, ngc, 80, true, insts}}}
}

// Pin representative public ACR labels and their argument counts for both MIR backends.
// local
func xavPolAcrPublic() []struct{ Head string; Tail int64 } {
	return []any{
		alCons("rt_acr_io_fd_flock", 2),
		alCons("rt_acr_io_fd_fdatasync", 1),
		alCons("rt_acr_io_fd_fsync_dir", 1),
		alCons("rt_acr_udp_send_gso", 6),
		alCons("rt_acr_udp_recv_gro", 3),
		alCons("rt_acr_unix_read_line", 1),
		alCons("rt_acr_recv_deadline", 1),
		alCons("rt_acr_sys_time_ns", 0),
		alCons("rt_acr_sys_wall_seconds", 0),
	}
}

// Cover the former wildcard families as well as other internal ACR namespaces.
// local
func xavPolAcrInternal() []string {
	return []any{
		"rt_acr_udp_cqe",
		"rt_acr_udp_ring_dispose",
		"rt_acr_udp_reclaim",
		"rt_acr_udp_gro_split",
		"rt_acr_io_fake",
		"rt_acr_unix_fake",
		"rt_acr_zc_cqe",
		"rt_acr_upb_recycle_locked",
		"rt_acr_dio_flock_wait",
		"rt_acr_epoll_wait_fd",
	}
}

// Initialize the fixture's declared argument registers. The direct table assertion below pins arity.
// local
func xavPolAcrArgs(regs []int64, n int64, acc []any) []any {
	if (n == 0) {
		return reverse(acc)
	} else {
		return xavPolAcrArgs(alTail(regs), alWrap((n - 1)), alCons([]any{4, alHead(regs), 0}, acc))
	}
}

// Build a framed x86-64 call fixture after a call that clobbers the argument registers.
// local
func xavPolAcrCall(tgt string, arity int64) []any {
	return xavPolDump(
		"xfn_acr_policy",
		0,
		append(
			[]any{
				[]any{0, "xfn_acr_policy"},
				[]any{18, 5},
				[]any{1, 5, 4},
				[]any{20, 0},
				[]any{9, "rt_acr_self"},
			},
			append(
				xavPolAcrArgs([]any{7, 6, 2, 1, 8, 9}, arity, nil),
				[]any{[]any{9, tgt}, []any{1, 4, 5}, []any{19, 5}, []any{21}},
			),
		),
	)
}

// Check public call admission and assert the arity table separately.
// local
func xavPolAcrPos(specs []struct{ Head string; Tail int64 }, acc []any) []any {
	if (specs == nil) {
		return acc
	} else {
		spec := alHead(specs)
		tgt := alHead(spec)
		arity := alTail(spec)
		if (!(xavAmirRtArityAcr(tgt) == arity)) {
			panic(alCat("wrong public ACR arity: ", tgt))
		} else {
			return xavPolAcrPos(
				alTail(specs),
				alCons([]any{alCat("acr-public-", tgt), nil, xavPolAcrCall(tgt, arity)}, acc),
			)
		}
	}
}

// Reject every internal callee at the target policy, not due to malformed instructions.
// local
func xavPolAcrNeg(targets []string, acc []any) []any {
	if (targets == nil) {
		return acc
	} else {
		tgt := alHead(targets)
		return xavPolAcrNeg(
			alTail(targets),
			alCons([]any{
				alCat("acr-internal-", tgt),
				nil,
				xavPolAcrCall(tgt, 6),
				alCat("non-user-callable runtime routine: ", tgt),
			}, acc),
		)
	}
}

// Positive Phase V1 policy fixtures: every case MUST pass Tier A (and those marked strict MUST pass Tier B too).
// local
func xavPolPosCases() []any {
	return []any{
		[]any{
			"v1-pos-jtbl-cmp-jae",
			true,
			xavPolJtblDump(
				"xfn_v1p1",
				0,
				[]any{
					[]any{0, "xfn_v1p1"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{10, 0, 2},
					[]any{5, "ae", "xjtd_v1p1"},
					[]any{15, 11, "xjtbl_v1p1"},
					[]any{44, 11, 11, 0},
					[]any{60, 11},
					[]any{0, "xjta_v1p1"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, "xjtd_v1p1"},
					[]any{4, 0, 15},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
				[]any{[]any{"xjtbl_v1p1", "xjta_v1p1", "xjtd_v1p1"}},
			),
		},
		[]any{
			"v1-pos-jtbl-and-mask",
			true,
			xavPolJtblDump(
				"xfn_v1p2",
				0,
				[]any{
					[]any{0, "xfn_v1p2"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{31, 0, 3},
					[]any{15, 11, "xjtbl_v1p2"},
					[]any{44, 11, 11, 0},
					[]any{60, 11},
					[]any{0, "xjta_v1p2"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, "xjtd_v1p2"},
					[]any{4, 0, 15},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
				[]any{[]any{"xjtbl_v1p2", "xjta_v1p2", "xjtd_v1p2", "xjtd_v1p2", "xjtd_v1p2"}},
			),
		},
		[]any{
			"v1-pos-jtbl-shr-63",
			true,
			xavPolJtblDump(
				"xfn_v1p3",
				0,
				[]any{
					[]any{0, "xfn_v1p3"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{35, 0, 63},
					[]any{15, 11, "xjtbl_v1p3"},
					[]any{44, 11, 11, 0},
					[]any{60, 11},
					[]any{0, "xjta_v1p3"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, "xjtd_v1p3"},
					[]any{4, 0, 15},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
				[]any{[]any{"xjtbl_v1p3", "xjta_v1p3", "xjtd_v1p3"}},
			),
		},
		[]any{
			"v1-pos-staged-vec-window",
			true,
			xavPolDump(
				"xfn_v1p4",
				2,
				[]any{
					[]any{0, "xfn_v1p4"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 2},
					[]any{12, 4, 16},
					[]any{142, 5, -16, 7},
					[]any{142, 5, -24, 7},
					[]any{4, 7, 2},
					[]any{14, 6, 5, -24},
					[]any{9, "rt_b_vec"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
		[]any{
			"v1-pos-strict-pure-clo",
			true,
			xavPolDump(
				"xfn_v1p5",
				0,
				[]any{
					[]any{0, "xfn_v1p5"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{15, 0, "rt_clo_car"},
					[]any{11, 0, 4},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
		[]any{
			"v1-pos-tierA-ffi",
			nil,
			xavPolDump(
				"xfn_v1p6",
				0,
				[]any{
					[]any{0, "xfn_v1p6"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 7, 0},
					[]any{4, 6, 0},
					[]any{9, "rt_ffi_read_u8"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
		[]any{
			"v1-pos-strict-u64-helpers",
			true,
			xavPolDump(
				"xfn_v1p7",
				0,
				[]any{
					[]any{0, "xfn_v1p7"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{9, "rt_w1d_val_to_low_u64"},
					[]any{1, 7, 0},
					[]any{9, "rt_w1d_u64_to_val"},
					[]any{15, 0, "rt_clo_u64_add"},
					[]any{11, 0, 4},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
	}
}

// Jump-table fixture (Opus R107): `pre` leaves the index in rax, then `cmp r11, 2; jae` bounds r11 and the table load
// indexes with rax. The x86-64 peephole leaves this shape after forwarding a spilled switch scrutinee into
// `mov rax, r11` (mat_hyper -O2): rax is bounded only while it is a same-block copy of r11.
// local
func xavPolJtblCopyDump(p string, pre []any) []any {
	f := alCat("xfn_", p)
	jt := alCat("xjtbl_", p)
	ja := alCat("xjta_", p)
	jd := alCat("xjtd_", p)
	return xavPolJtblDump(
		f,
		0,
		append(
			[]any{[]any{0, f}, []any{18, 5}, []any{1, 5, 4}, []any{20, 0}},
			append(
				pre,
				[]any{
					[]any{10, 11, 2},
					[]any{5, "ae", jd},
					[]any{15, 11, jt},
					[]any{44, 11, 11, 0},
					[]any{60, 11},
					[]any{0, ja},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, jd},
					[]any{4, 0, 15},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		),
		[]any{[]any{jt, ja, jd}},
	)
}

// Jump-table index copies (Opus R107): the bound of a compared register also covers its same-block copy.
// local
func xavPolPosJtblCopyCases() []any {
	return []any{
		[]any{
			"v1-pos-jtbl-copy-of-compared",
			true,
			xavPolJtblCopyDump("v1cp1", []any{[]any{1, 11, 0}, []any{36, 11, 3}, []any{1, 0, 11}}),
		},
		[]any{
			"v1-pos-jtbl-compared-is-copy",
			true,
			xavPolJtblCopyDump("v1cp2", []any{[]any{36, 0, 3}, []any{1, 11, 0}}),
		},
	}
}

// Negative Phase V1.1 jump-table bounds fixtures: `(name strict-only-p dump expected-substr)`.
// local
func xavPolNegJtblCases() []any {
	return []any{
		[]any{
			"v1-neg-jtbl-copy-index-rewritten",
			nil,
			xavPolJtblCopyDump(
				"v1cn1",
				[]any{[]any{1, 11, 0}, []any{36, 11, 3}, []any{1, 0, 11}, []any{36, 0, 1}},
			),
			"not proven in [0, 2)",
		},
		[]any{
			"v1-neg-jtbl-copy-source-rewritten",
			nil,
			xavPolJtblCopyDump(
				"v1cn2",
				[]any{[]any{1, 11, 0}, []any{36, 11, 3}, []any{1, 0, 11}, []any{11, 11, 1}},
			),
			"not proven in [0, 2)",
		},
		[]any{
			"v1-neg-jtbl-copy-before-join",
			nil,
			xavPolJtblCopyDump(
				"v1cn3",
				[]any{
					[]any{1, 11, 0},
					[]any{36, 11, 3},
					[]any{10, 0, 0},
					[]any{5, "ne", 7201},
					[]any{1, 0, 11},
					[]any{0, 7201},
				},
			),
			"not proven in [0, 2)",
		},
		[]any{
			"v1-neg-jtbl-test-ri",
			nil,
			xavPolJtblDump(
				"xfn_v1n1",
				0,
				[]any{
					[]any{0, "xfn_v1n1"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{13, 0, 1},
					[]any{15, 11, "xjtbl_v1n1"},
					[]any{44, 11, 11, 0},
					[]any{60, 11},
					[]any{0, "xjta_v1n1"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, "xjtd_v1n1"},
					[]any{4, 0, 15},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
				[]any{[]any{"xjtbl_v1n1", "xjta_v1n1", "xjtd_v1n1"}},
			),
			"not proven in [0, 2)",
		},
		[]any{
			"v1-neg-jtbl-sar-ri",
			nil,
			xavPolJtblDump(
				"xfn_v1n2",
				0,
				[]any{
					[]any{0, "xfn_v1n2"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{36, 0, 63},
					[]any{15, 11, "xjtbl_v1n2"},
					[]any{44, 11, 11, 0},
					[]any{60, 11},
					[]any{0, "xjta_v1n2"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, "xjtd_v1n2"},
					[]any{4, 0, 15},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
				[]any{[]any{"xjtbl_v1n2", "xjta_v1n2", "xjtd_v1n2"}},
			),
			"not proven in [0, 2)",
		},
		[]any{
			"v1-neg-jtbl-signed-jge",
			nil,
			xavPolJtblDump(
				"xfn_v1n3",
				0,
				[]any{
					[]any{0, "xfn_v1n3"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{10, 0, 2},
					[]any{5, "ge", "xjtd_v1n3"},
					[]any{15, 11, "xjtbl_v1n3"},
					[]any{44, 11, 11, 0},
					[]any{60, 11},
					[]any{0, "xjta_v1n3"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, "xjtd_v1n3"},
					[]any{4, 0, 15},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
				[]any{[]any{"xjtbl_v1n3", "xjta_v1n3", "xjtd_v1n3"}},
			),
			"not proven in [0, 2)",
		},
		[]any{
			"v1-neg-jtbl-oob-span",
			nil,
			xavPolJtblDump(
				"xfn_v1n4",
				0,
				[]any{
					[]any{0, "xfn_v1n4"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{10, 0, 3},
					[]any{5, "ae", "xjtd_v1n4"},
					[]any{15, 11, "xjtbl_v1n4"},
					[]any{44, 11, 11, 0},
					[]any{60, 11},
					[]any{0, "xjta_v1n4"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, "xjtd_v1n4"},
					[]any{4, 0, 15},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
				[]any{[]any{"xjtbl_v1n4", "xjta_v1n4", "xjtd_v1n4"}},
			),
			"exceeds table span 2",
		},
		[]any{
			"v1-neg-jtbl-nonadj-cmp",
			nil,
			xavPolJtblDump(
				"xfn_v1n5",
				0,
				[]any{
					[]any{0, "xfn_v1n5"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{10, 0, 2},
					[]any{1, 0, 3},
					[]any{5, "ae", "xjtd_v1n5"},
					[]any{15, 11, "xjtbl_v1n5"},
					[]any{44, 11, 11, 0},
					[]any{60, 11},
					[]any{0, "xjta_v1n5"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, "xjtd_v1n5"},
					[]any{4, 0, 15},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
				[]any{[]any{"xjtbl_v1n5", "xjta_v1n5", "xjtd_v1n5"}},
			),
			"not proven in [0, 2)",
		},
		[]any{
			"v1-neg-jtbl-and-too-wide",
			nil,
			xavPolJtblDump(
				"xfn_v1n6",
				0,
				[]any{
					[]any{0, "xfn_v1n6"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{31, 0, 3},
					[]any{15, 11, "xjtbl_v1n6"},
					[]any{44, 11, 11, 0},
					[]any{60, 11},
					[]any{0, "xjta_v1n6"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, "xjtd_v1n6"},
					[]any{4, 0, 15},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
				[]any{[]any{"xjtbl_v1n6", "xjta_v1n6", "xjtd_v1n6"}},
			),
			"exceeds table span 2",
		},
		[]any{
			"v1-neg-jtbl-nometa-failclosed",
			nil,
			xavPolDump(
				"xfn_v1n7",
				0,
				[]any{
					[]any{0, "xfn_v1n7"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 0, 0},
					[]any{15, 11, "xjtbl_v1n7"},
					[]any{44, 11, 11, 0},
					[]any{60, 11},
					[]any{0, "xjta_v1n7"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"missing jump-table metadata",
		},
	}
}

// Negative Phase V1.2 call.rt allowlist, --strict-unpriv, and argument provenance fixtures.
// local
func xavPolNegCallCases() []any {
	return []any{
		[]any{
			"v1-neg-call-rt-pal-mprotect",
			nil,
			xavPolDump(
				"xfn_v1n8",
				0,
				[]any{
					[]any{0, "xfn_v1n8"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 7, 0},
					[]any{4, 6, 4096},
					[]any{4, 2, 7},
					[]any{9, "rt_pal_mprotect"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"non-user-callable runtime routine: rt_pal_mprotect",
		},
		[]any{
			"v1-neg-call-rt-gc-run",
			nil,
			xavPolDump(
				"xfn_v1n9",
				0,
				[]any{
					[]any{0, "xfn_v1n9"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{9, "rt_gc_run"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"non-user-callable runtime routine: rt_gc_run",
		},
		[]any{
			"v1-neg-call-rt-acr-reactor",
			nil,
			xavPolDump(
				"xfn_v1n10",
				0,
				[]any{
					[]any{0, "xfn_v1n10"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{9, "rt_acr_reactor_poll"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"non-user-callable runtime routine: rt_acr_reactor_poll",
		},
		[]any{
			"v1-neg-strict-ffi",
			true,
			xavPolDump(
				"xfn_v1n11",
				0,
				[]any{
					[]any{0, "xfn_v1n11"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 7, 0},
					[]any{4, 6, 0},
					[]any{9, "rt_ffi_read_u8"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"forbidden effectful runtime routine under --strict-unpriv: rt_ffi_read_u8",
		},
		[]any{
			"v1-neg-strict-write-file",
			true,
			xavPolDump(
				"xfn_v1n12",
				0,
				[]any{
					[]any{0, "xfn_v1n12"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 7, 7},
					[]any{4, 6, 7},
					[]any{9, "rt_b_write_file"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"forbidden effectful runtime routine under --strict-unpriv: rt_b_write_file",
		},
		[]any{
			"v1-neg-strict-clo-write-file",
			true,
			xavPolDump(
				"xfn_v1n13",
				0,
				[]any{
					[]any{0, "xfn_v1n13"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{15, 0, "rt_clo_write_file"},
					[]any{11, 0, 4},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"forbidden lea-rip of effectful builtin closure under --strict-unpriv: rt_clo_write_file",
		},
		[]any{
			"v1-neg-prov-tc-to-cons",
			nil,
			xavPolDump(
				"xfn_v1n14",
				0,
				[]any{
					[]any{0, "xfn_v1n14"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{70, 7, 0},
					[]any{4, 6, 7},
					[]any{9, "rt_b_cons"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"thread-context pointer passed in rdi to rt_b_cons",
		},
		[]any{
			"v1-neg-prov-frame-to-cons",
			nil,
			xavPolDump(
				"xfn_v1n15",
				1,
				[]any{
					[]any{0, "xfn_v1n15"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1},
					[]any{12, 4, 8},
					[]any{142, 5, -16, 7},
					[]any{14, 7, 5, -16},
					[]any{4, 6, 7},
					[]any{9, "rt_b_cons"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"frame pointer passed in rdi to rt_b_cons",
		},
		[]any{
			"v1-neg-prov-staged-overrun",
			nil,
			xavPolDump(
				"xfn_v1n16",
				1,
				[]any{
					[]any{0, "xfn_v1n16"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1},
					[]any{12, 4, 8},
					[]any{142, 5, -16, 7},
					[]any{4, 7, 2},
					[]any{14, 6, 5, -16},
					[]any{9, "rt_b_vec"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"overlaps protected frame header for rt_b_vec",
		},
		[]any{
			"v1-neg-prov-tc-callr",
			nil,
			xavPolDump(
				"xfn_v1n17",
				0,
				[]any{
					[]any{0, "xfn_v1n17"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{70, 11, 0},
					[]any{59, 11},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"forbidden indirect transfer to thread-context pointer in r11",
		},
		[]any{
			"v1-neg-prov-frame-callr",
			nil,
			xavPolDump(
				"xfn_v1n17b",
				0,
				[]any{
					[]any{0, "xfn_v1n17b"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{14, 11, 5, -16},
					[]any{59, 11},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"forbidden indirect transfer to frame pointer in r11",
		},
		[]any{
			"v1-neg-prov-llbl-r10-callclo",
			nil,
			xavPolDump(
				"xfn_v1n18",
				0,
				[]any{
					[]any{0, "xfn_v1n18"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 7, 7},
					[]any{4, 6, 0},
					[]any{4, 2, 0},
					[]any{15, 10, 12},
					[]any{9, "rt_call_clo"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, 12},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"local code label passed in r10 to rt_call_clo",
		},
		[]any{
			"v1-neg-prov-staged-unbounded-cnt",
			nil,
			xavPolDump(
				"xfn_v1n19",
				1,
				[]any{
					[]any{0, "xfn_v1n19"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1},
					[]any{12, 4, 8},
					[]any{142, 5, -16, 7},
					[]any{4, 7, 2147483647},
					[]any{14, 6, 5, -16},
					[]any{9, "rt_b_vec"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"has no proven upper bound for rt_b_vec",
		},
		[]any{
			"v1-neg-prov-staged-forged-base",
			nil,
			xavPolDump(
				"xfn_v1n20",
				1,
				[]any{
					[]any{0, "xfn_v1n20"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1},
					[]any{12, 4, 8},
					[]any{142, 5, -16, 7},
					[]any{4, 7, 4},
					[]any{4, 6, 4096},
					[]any{9, "rt_b_vec"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"is not a counted frame pointer for rt_b_vec",
		},
		[]any{
			"v1-neg-call-rt-arena-unwind",
			nil,
			xavPolDump(
				"xfn_v1n21",
				0,
				[]any{
					[]any{0, "xfn_v1n21"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{1, 7, 5},
					[]any{70, 6, 0},
					[]any{9, "rt_arena_unwind_to"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"forbidden standalone call to rt_arena_unwind_to",
		},
		[]any{
			"v1-neg-strict-par-run",
			true,
			xavPolDump(
				"xfn_v1n22",
				0,
				[]any{
					[]any{0, "xfn_v1n22"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 7, 7},
					[]any{9, "rt_b_par_run"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"forbidden effectful runtime routine under --strict-unpriv: rt_b_par_run",
		},
		[]any{
			"v1-neg-strict-cross-unit",
			true,
			xavPolDump(
				"xfn_v1n23",
				0,
				[]any{
					[]any{0, "xfn_v1n23"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{9, "std_xfn:print_line"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"forbidden cross-unit call/jump under --strict-unpriv: std_xfn:print_line",
		},
		[]any{
			"v1-neg-strict-cross-unit-quad",
			true,
			xavPolDump(
				"xfn_v1n24",
				0,
				[]any{
					[]any{0, "xfn_v1n24"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{47, "xfn_other_unit"},
				},
			),
			"quad-label data word names a non-entry code label or forbidden runtime label: xfn_other_unit",
		},
		[]any{
			"v1-neg-ubnd-post-call",
			nil,
			xavPolJtblDump(
				"xfn_v1n25",
				0,
				[]any{
					[]any{0, "xfn_v1n25"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 0, 0},
					[]any{4, 7, 7},
					[]any{9, "rt_b_car"},
					[]any{15, 11, "xjtbl_v1n25"},
					[]any{44, 11, 11, 0},
					[]any{60, 11},
					[]any{0, "xjta_v1n25"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, "xjtd_v1n25"},
					[]any{4, 0, 15},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
				[]any{[]any{"xjtbl_v1n25", "xjta_v1n25", "xjtd_v1n25"}},
			),
			"not proven in [0, 2)",
		},
		[]any{
			"v1-neg-escape-xchg-rbp",
			nil,
			xavPolDump(
				"xfn_v1n26",
				0,
				[]any{
					[]any{0, "xfn_v1n26"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{73, 7, 0, 5},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"frame-derived address escapes through a memory store",
		},
	}
}

// Unit checks for 19-lane bit-packed rslots (slots 18, 19, 37, 38, 39, unknown tag overflow, ov-merge)
// and standalone `xav-amir-step-inst` call ubnd clearing.
// local
func xavRunRslotsUbndUnitTests(rtA []any) any {
	a18 := xavRsPut(0, -160, alSym("alloc"))
	a19 := xavRsPut(0, -168, alSym("alloc"))
	f19 := xavRsPut(0, -168, alSym("fx"))
	a37 := xavRsPut(0, -312, alSym("alloc"))
	a38 := xavRsPut(0, -320, alSym("alloc"))
	a39 := xavRsPut(0, -328, alSym("alloc"))
	f39 := xavRsPut(0, -328, alSym("fx"))
	c0 := xavRsPut(0, -16, alSym("custom"))
	c39 := xavRsPut(0, -328, alSym("custom"))
	d0 := xavRsPut(0, -16, alSym("adr"))
	d19 := xavRsPut(0, -168, alSym("adr"))
	d39 := xavRsPut(0, -328, alSym("adr"))
	cl0 := xavRsPut(0, -16, alSym("clob"))
	cl19 := xavRsPut(0, -168, alSym("clob"))
	n0 := xavRsPut(0, -16, alSym("nfx-nil"))
	n19 := xavRsPut(0, -168, alSym("nfx-nil"))
	n39 := xavRsPut(0, -328, alSym("nfx-nil"))
	t0 := xavRsPut(0, -16, true)
	t19 := xavRsPut(0, -168, true)
	stPre := xavAmirMkSt(
		-16,
		0,
		3,
		4096,
		0,
		1515543125,
		0,
		nil,
		0,
		0,
		map[any]any{},
		alPut(map[any]any{}, 0, 2),
		1,
		0,
	)
	okc, stPost, _ := xavAmirStepInst(
	[]any{9, "rt_b_car"},
	nil,
	1515543125,
	0,
	0,
	stPre,
	"u_call",
	0,
	0,
	nil,
	map[any]any{},
	rtA,
	map[any]any{},
	0,
)
	if (!(alEq(xavRsGet(xavRslotsMerge(a18, 0), -160), true) &&
		alEq(xavRsGet(xavRslotsMerge(a19, 0), -168), true) &&
		alEq(xavRsGet(xavRslotsMerge(a19, f19), -168), true) &&
		alEq(xavRsGet(xavRslotsMerge(a19, a19), -168), alSym("alloc")) &&
		alEq(xavRsGet(xavRslotsMerge(a37, 0), -312), true) &&
		alEq(xavRsGet(xavRslotsMerge(a38, 0), -320), true) &&
		alEq(xavRsGet(xavRslotsMerge(a39, 0), -328), true) &&
		alEq(xavRsGet(xavRslotsMerge(a39, f39), -328), true) &&
		alEq(xavRsGet(xavRslotsMerge(a39, a39), -328), alSym("alloc")))) {
		return alValues(nil, "rslots unit failed: slot 18/19/39 'alloc merge mismatch")
	} else if (!(numberp(d0) &&
		numberp(n0) &&
		numberp(cl0) &&
		alEq(xavRsGet(d0, -16), alSym("adr")) &&
		alEq(xavRsGet(n0, -16), alSym("nfx-nil")) &&
		alEq(xavRsGet(xavRslotsMerge(d0, t0), -16), alSym("adr")) &&
		alEq(xavRsGet(xavRslotsMerge(d19, t19), -168), alSym("adr")) &&
		alEq(xavRsGet(xavRslotsMerge(d0, cl0), -16), alSym("clob")) &&
		alEq(xavRsGet(xavRslotsMerge(cl19, d19), -168), alSym("clob")) &&
		alEq(xavRsGet(xavRslotsMerge(a19, d19), -168), alSym("adr")) &&
		alEq(xavRsGet(xavRslotsMerge(d39, f39), -328), alSym("adr")) &&
		alEq(xavRsGet(xavRslotsMerge(n0, 0), -16), alSym("nfx-nil")) &&
		alEq(xavRsGet(xavRslotsMerge(n19, f19), -168), alSym("nfx-nil")) &&
		alEq(xavRsGet(xavRslotsMerge(n39, f39), -328), alSym("nfx-nil")) &&
		alTruthy(xavAmirRslotsHasGcP(d0, true, true, 1)) &&
		alTruthy(xavAmirRslotsHasGcP(cl0, true, true, 1)) &&
		(!(alTruthy(xavAmirRslotsHasGcP(n0, true, true, 1)))))) {
		return alValues(nil, "rslots unit failed: packed 'clob/'adr/'nfx-nil lattice or GC-slot check mismatch")
	} else if (!(alEq(xavRsGet(c0, -16), alSym("custom")) &&
		alTruthy(xavAmirRslotsHasGcP(c0, true, true, 1)) &&
		(xavRsGet(xavRslotsMerge(f39, c39), -328) == nil) &&
		(xavRsGet(xavRslotsDropFx(f19), -168) == nil))) {
		return alValues(nil, "rslots unit failed: unknown tag overflow or drop-fx mismatch")
	} else if (!(alTruthy(okc) && (alAt(stPost, 12) == 0) && (alLen(alAt(stPost, 11)) == 0))) {
		return alValues(nil, "ubnd unit failed: standalone xav-amir-step-inst did not clear rax ubnd on call")
	} else {
		return alValues(true, nil)
	}
}

// Run all positive Phase V1 policy checks against Tier A and (where marked) Tier B tables.
// local
func xavRunPolPosLoop(cases []any, rtA []any, rtB []any, cnt int64) (any, any, any) {
	if (cases == nil) {
		return true, cnt, nil
	} else {
		c := alHead(cases)
		nm := nth(0, c)
		alsoB := nth(1, c)
		dump := nth(2, c)
		ok1, m1, _, _, _ := xavVerifyAirFormRt(dump, rtA)
		if (ok1 == nil) {
			return nil, cnt, alCat("V1 policy positive failed (Tier A): ", nm, " -> ", m1)
		} else if alTruthy(alsoB) {
			ok2, m2, _, _, _ := xavVerifyAirFormRt(dump, rtB)
			if (ok2 == nil) {
				return nil, cnt, alCat("V1 policy positive failed (Tier B): ", nm, " -> ", m2)
			} else {
				return xavRunPolPosLoop(alTail(cases), rtA, rtB, alWrap((cnt + 1)))
			}
		} else {
			return xavRunPolPosLoop(alTail(cases), rtA, rtB, alWrap((cnt + 1)))
		}
	}
}

// Run all negative Phase V1 policy checks, verifying every PoC fails with its pinned diagnostic substring.
// local
func xavRunPolNegLoop(cases []any, rtA []any, rtB []any, cnt int64) (any, any, any) {
	if (cases == nil) {
		return true, cnt, nil
	} else {
		c := alHead(cases)
		nm := nth(0, c)
		strictOnly := nth(1, c)
		dump := nth(2, c)
		want := nth(3, c)
		tbls := func() any { if alTruthy(strictOnly) { return rtB }; return rtA }()
		ok, msg, _, _, _ := xavVerifyAirFormRt(dump, tbls)
		if alTruthy(ok) {
			return nil, cnt, alCat("V1 policy negative unexpectedly passed: ", nm)
		} else if (!(alTruthy(xavStrContainsP(msg, want)))) {
			return nil, cnt, alCat("V1 policy negative wrong reason: ", nm, " (want \"", want, "\", got \"", msg, "\")")
		} else {
			return xavRunPolNegLoop(alTail(cases), rtA, rtB, alWrap((cnt + 1)))
		}
	}
}

// Build a multi-function MIR dump fixture from an explicit list of function entries.
// local
func xavPolFnsDump(fents []any) []any {
	return []any{alSym("xa-air-mir-dump"), "v1pol", nil, nil, fents}
}

// Positive V2 hardening regression fixtures (must pass both Tier A and Tier B --strict-unpriv).
// local
func xavPolPosV2Cases() []any {
	return []any{
		[]any{
			"v2-pos-setcc-movzx-clears-llbl",
			true,
			xavPolDump(
				"xfn_v2p7",
				0,
				[]any{
					[]any{0, "xfn_v2p7"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 16},
					[]any{15, 11, "xstr_v2p7"},
					[]any{10, 7, 7},
					[]any{140, "e", 11},
					[]any{141, 11},
					[]any{3, 5, -16, 11},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
		[]any{
			"v2-pos-f64-to-str-raw-dead-rdi",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_v2p8a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v2p8a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{9, "xfn_v2p8b"},
							[]any{9, "rt_f64_to_str_raw"},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{"xfn_v2p8b", 0, 80, true, []any{[]any{0, "xfn_v2p8b"}, []any{4, 0, 7}, []any{21}}},
				},
			),
		},
		[]any{
			"v2-pos-multi-jtbl-rebounded",
			true,
			xavPolJtblDump(
				"xfn_v2p9",
				0,
				[]any{
					[]any{0, "xfn_v2p9"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{31, 0, 3},
					[]any{15, 11, "xjtbl_v2p9a"},
					[]any{44, 11, 11, 0},
					[]any{60, 11},
					[]any{0, "xjta_v2p9a"},
					[]any{10, 0, 2},
					[]any{5, "ae", "xjtd_v2p9b"},
					[]any{15, 11, "xjtbl_v2p9b"},
					[]any{44, 11, 11, 0},
					[]any{60, 11},
					[]any{0, "xjta_v2p9b"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, "xjtd_v2p9b"},
					[]any{4, 0, 15},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
				[]any{
					[]any{"xjtbl_v2p9a", "xjta_v2p9a", "xjta_v2p9a", "xjtd_v2p9b", "xjtd_v2p9b"},
					[]any{"xjtbl_v2p9b", "xjta_v2p9b", "xjtd_v2p9b"},
				},
			),
		},
		[]any{
			"v2-pos-mv2-caller-reads-rdx",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_v2p10a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v2p10a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{9, "xfn_v2p10b"},
							[]any{1, 0, 2},
							[]any{150, 224, 0},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_v2p10b",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v2p10b"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{4, 0, 8},
							[]any{4, 2, 16},
							[]any{4, 11, 2},
							[]any{71, 216, 11},
							[]any{14, 11, 5, 16},
							[]any{71, 224, 11},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
				},
			),
		},
	}
}

// Negative V2 jump-table & bounds hardening regressions.
// local
func xavPolNegV2JtblCases() []any {
	return []any{
		[]any{
			"v2-neg-jtbl-clobber-ror64",
			nil,
			xavPolJtblDump(
				"xfn_v2n1",
				0,
				[]any{
					[]any{0, "xfn_v2n1"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{10, 0, 2},
					[]any{5, "ae", "xjtd_v2n1"},
					[]any{183, 0, 1},
					[]any{15, 11, "xjtbl_v2n1"},
					[]any{44, 11, 11, 0},
					[]any{60, 11},
					[]any{0, "xjta_v2n1"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, "xjtd_v2n1"},
					[]any{4, 0, 15},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
				[]any{[]any{"xjtbl_v2n1", "xjta_v2n1", "xjtd_v2n1"}},
			),
			"not proven in [0, 2)",
		},
		[]any{
			"v2-neg-jtbl-clobber-movsx",
			nil,
			xavPolJtblDump(
				"xfn_v2n2",
				0,
				[]any{
					[]any{0, "xfn_v2n2"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{31, 0, 1},
					[]any{145, 8, 0, 0},
					[]any{15, 11, "xjtbl_v2n2"},
					[]any{44, 11, 11, 0},
					[]any{60, 11},
					[]any{0, "xjta_v2n2"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, "xjtd_v2n2"},
					[]any{4, 0, 15},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
				[]any{[]any{"xjtbl_v2n2", "xjta_v2n2", "xjtd_v2n2"}},
			),
			"not proven in [0, 2)",
		},
		[]any{
			"v2-neg-jtbl-cmp-rr",
			nil,
			xavPolJtblDump(
				"xfn_v2n3",
				0,
				[]any{
					[]any{0, "xfn_v2n3"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 1, 2},
					[]any{22, 0, 1},
					[]any{5, "ae", "xjtd_v2n3"},
					[]any{15, 11, "xjtbl_v2n3"},
					[]any{44, 11, 11, 0},
					[]any{60, 11},
					[]any{0, "xjta_v2n3"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, "xjtd_v2n3"},
					[]any{4, 0, 15},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
				[]any{[]any{"xjtbl_v2n3", "xjta_v2n3", "xjtd_v2n3"}},
			),
			"not proven in [0, 2)",
		},
		[]any{
			"v2-neg-jtbl-neg-cmp-imm",
			nil,
			xavPolJtblDump(
				"xfn_v2n4",
				0,
				[]any{
					[]any{0, "xfn_v2n4"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{10, 0, -1},
					[]any{5, "ae", "xjtd_v2n4"},
					[]any{15, 11, "xjtbl_v2n4"},
					[]any{44, 11, 11, 0},
					[]any{60, 11},
					[]any{0, "xjta_v2n4"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, "xjtd_v2n4"},
					[]any{4, 0, 15},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
				[]any{[]any{"xjtbl_v2n4", "xjta_v2n4", "xjtd_v2n4"}},
			),
			"not proven in [0, 2)",
		},
		[]any{
			"v2-neg-jtbl-loop-widen",
			nil,
			xavPolJtblDump(
				"xfn_v2n5",
				0,
				[]any{
					[]any{0, "xfn_v2n5"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 0, 0},
					[]any{0, 10},
					[]any{15, 11, "xjtbl_v2n5"},
					[]any{44, 11, 11, 0},
					[]any{60, 11},
					[]any{0, "xjta_v2n5"},
					[]any{11, 0, 1},
					[]any{7, 10},
					[]any{0, "xjtd_v2n5"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
				[]any{[]any{"xjtbl_v2n5", "xjta_v2n5", "xjtd_v2n5"}},
			),
			"not proven in [0, 2)",
		},
		[]any{
			"v2-neg-jtbl-multi-stale",
			nil,
			xavPolJtblDump(
				"xfn_v2n6",
				0,
				[]any{
					[]any{0, "xfn_v2n6"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{31, 0, 3},
					[]any{15, 11, "xjtbl_v2n6a"},
					[]any{44, 11, 11, 0},
					[]any{60, 11},
					[]any{0, "xjta_v2n6a"},
					[]any{15, 11, "xjtbl_v2n6b"},
					[]any{44, 11, 11, 0},
					[]any{60, 11},
					[]any{0, "xjta_v2n6b"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, "xjtd_v2n6b"},
					[]any{4, 0, 15},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
				[]any{
					[]any{"xjtbl_v2n6a", "xjta_v2n6a", "xjta_v2n6a", "xjtd_v2n6b", "xjtd_v2n6b"},
					[]any{"xjtbl_v2n6b", "xjta_v2n6b", "xjtd_v2n6b"},
				},
			),
			"exceeds table span 2",
		},
		[]any{
			"v2-neg-jtbl-oob-load-no-jmp",
			nil,
			xavPolDump(
				"xfn_v2n7",
				0,
				[]any{
					[]any{0, "xfn_v2n7"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{15, 11, "xjtbl_v2n7"},
					[]any{44, 0, 11, 7},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"missing jump-table metadata",
		},
		[]any{
			"v2-neg-jtbl-quad-label",
			nil,
			xavPolDump(
				"xfn_v2n8",
				0,
				[]any{
					[]any{0, "xfn_v2n8"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{47, "xjtbl_v2n8"},
				},
			),
			"quad-label data word names a non-entry code label or forbidden runtime label",
		},
		[]any{
			"v2-neg-float-imm-mov",
			nil,
			xavPolDump(
				"xfn_v2n9",
				0,
				[]any{
					[]any{0, "xfn_v2n9"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 0, 1.5},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"invalid mov-ri operand/imm64",
		},
	}
}

// Negative V2 Tier A/B allowlist, staged-array, NHR unwind, and inter-procedural provenance regressions.
// local
func xavPolNegV2PolicyCases() []any {
	return []any{
		[]any{
			"v2-neg-strict-syscall",
			true,
			xavPolDump(
				"xfn_v2n10",
				0,
				[]any{
					[]any{0, "xfn_v2n10"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 0, 39},
					[]any{53},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"forbidden raw syscall under --strict-unpriv",
		},
		[]any{
			"v2-neg-strict-cross-xclo-lrip",
			true,
			xavPolDump(
				"xfn_v2n11",
				0,
				[]any{
					[]any{0, "xfn_v2n11"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{15, 0, "std_xclo:write_file"},
					[]any{11, 0, 4},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"forbidden cross-unit lea-rip under --strict-unpriv: std_xclo:write_file",
		},
		[]any{
			"v2-neg-strict-bare-xclo-lrip",
			true,
			xavPolDump(
				"xfn_v2n12",
				0,
				[]any{
					[]any{0, "xfn_v2n12"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{15, 0, "xclo:write_file"},
					[]any{11, 0, 4},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"forbidden cross-unit lea-rip under --strict-unpriv: xclo:write_file",
		},
		[]any{
			"v2-neg-strict-cross-xclo-quad",
			true,
			xavPolDump(
				"xfn_v2n13",
				0,
				[]any{
					[]any{0, "xfn_v2n13"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{47, "std_xclo:write_file"},
				},
			),
			"quad-label data word names a non-entry code label or forbidden runtime label: std_xclo:write_file",
		},
		[]any{
			"v2-neg-strict-cross-rrip",
			true,
			xavPolDump(
				"xfn_v2n14",
				0,
				[]any{
					[]any{0, "xfn_v2n14"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{16, 0, "std_xq_1"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"forbidden cross-unit mov-rrip under --strict-unpriv: std_xq_1",
		},
		[]any{
			"v2-neg-tierA-sha256-shani",
			nil,
			xavPolDump(
				"xfn_v2n15",
				0,
				[]any{
					[]any{0, "xfn_v2n15"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 7, 4096},
					[]any{4, 6, 8192},
					[]any{4, 2, 1},
					[]any{9, "rt_sha256_blocks_shani"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"non-user-callable runtime routine: rt_sha256_blocks_shani",
		},
		[]any{
			"v2-neg-tierA-acr-tcp-read-core",
			nil,
			xavPolDump(
				"xfn_v2n16",
				0,
				[]any{
					[]any{0, "xfn_v2n16"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 7, 4096},
					[]any{9, "rt_acr_tcp_read_core"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"non-user-callable runtime routine: rt_acr_tcp_read_core",
		},
		[]any{
			"v2-neg-tierA-ffi-memcpy-raw",
			nil,
			xavPolDump(
				"xfn_v2n17",
				0,
				[]any{
					[]any{0, "xfn_v2n17"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 7, 4096},
					[]any{4, 6, 8192},
					[]any{4, 2, 8},
					[]any{9, "rt_ffi_memcpy_raw"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"non-user-callable runtime routine: rt_ffi_memcpy_raw",
		},
		[]any{
			"v2-neg-rt-b-error-staged",
			nil,
			xavPolDump(
				"xfn_v2n18",
				0,
				[]any{
					[]any{0, "xfn_v2n18"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 7, 999999},
					[]any{70, 6, 0},
					[]any{9, "rt_b_error"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"is not a counted frame pointer for rt_b_error",
		},
		[]any{
			"v2-neg-staged-below-rsp",
			nil,
			xavPolDump(
				"xfn_v2n19",
				0,
				[]any{
					[]any{0, "xfn_v2n19"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1000},
					[]any{4, 7, 100},
					[]any{14, 6, 5, -8000},
					[]any{9, "rt_b_fx_sub_v"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"below allocated stack rsp for rt_b_fx_sub_v",
		},
		[]any{
			"v2-neg-staged-raw-slot",
			nil,
			xavPolDump(
				"xfn_v2n20",
				1,
				[]any{
					[]any{0, "xfn_v2n20"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1},
					[]any{12, 4, 8},
					[]any{4, 0, 1},
					[]any{3, 5, -16, 0},
					[]any{4, 7, 1},
					[]any{14, 6, 5, -16},
					[]any{9, "rt_b_fx_sub_v"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"contains raw/uninit slot for rt_b_fx_sub_v",
		},
		[]any{
			"v2-neg-staged-zero-cnt-frame",
			nil,
			xavPolDump(
				"xfn_v2n21",
				1,
				[]any{
					[]any{0, "xfn_v2n21"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1},
					[]any{12, 4, 8},
					[]any{142, 5, -16, 7},
					[]any{4, 7, 0},
					[]any{14, 6, 5, 8},
					[]any{9, "rt_b_vec"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"frame pointer passed in rsi to rt_b_vec",
		},
		[]any{
			"v2-neg-nhr-catch-ret-r12",
			nil,
			xavPolDump(
				"xfn_v2n22",
				0,
				[]any{
					[]any{0, "xfn_v2n22"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1515870755},
					[]any{12, 4, 32},
					[]any{3, 5, -16, 12},
					[]any{3, 5, -24, 13},
					[]any{4, 12, 4096},
					[]any{4, 13, 8192},
					[]any{4, 7, 7},
					[]any{4, 2, 7},
					[]any{70, 9, 208},
					[]any{10, 9, 0},
					[]any{5, "e", "rt_unwind_return"},
					[]any{4, 11, 2},
					[]any{71, 216, 11},
					[]any{2, 10, 9, 16},
					[]any{71, 224, 10},
					[]any{2, 10, 9, 0},
					[]any{71, 208, 10},
					[]any{2, 5, 9, 8},
					[]any{2, 4, 9, 16},
					[]any{2, 11, 9, 24},
					[]any{1, 0, 7},
					[]any{60, 11},
				},
			),
			"xfn_v2n22@3: R4 violation: no-heap-regs frame header push-i 1515870755 outside no-heap-regs function",
		},
		[]any{
			"v2-neg-user-call-tc-launder",
			nil,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_v2n23a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v2n23a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{70, 7, 0},
							[]any{9, "xfn_v2n23b"},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_v2n23b",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_v2n23b"}, []any{4, 0, 0}, []any{3, 7, 320, 0}, []any{4, 0, 7}, []any{21}},
					},
				},
			),
			"thread-context pointer passed in rdi to xfn_v2n23b",
		},
		[]any{
			"v2-neg-user-call-frame-launder",
			nil,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_v2n24a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v2n24a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{14, 7, 5, 8},
							[]any{9, "xfn_v2n24b"},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_v2n24b",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_v2n24b"}, []any{4, 0, 0}, []any{3, 7, 0, 0}, []any{4, 0, 7}, []any{21}},
					},
				},
			),
			"frame pointer passed in rdi to xfn_v2n24b",
		},
		[]any{
			"v2-neg-ret-tc-launder",
			nil,
			xavPolFnsDump(
				[]any{
					[]any{"xfn_v2n25a", 0, 80, true, []any{[]any{0, "xfn_v2n25a"}, []any{70, 0, 0}, []any{21}}},
					[]any{
						"xfn_v2n25b",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v2n25b"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{9, "xfn_v2n25a"},
							[]any{4, 6, 0},
							[]any{3, 0, 320, 6},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
				},
			),
			"thread-context pointer passed in rax to <return>",
		},
		[]any{
			"v2-neg-ret-mv-tc-launder",
			nil,
			xavPolDump(
				"xfn_v2n26",
				0,
				[]any{
					[]any{0, "xfn_v2n26"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 0, 7},
					[]any{70, 2, 0},
					[]any{4, 11, 2},
					[]any{71, 216, 11},
					[]any{14, 11, 5, 16},
					[]any{71, 224, 11},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"thread-context pointer passed in rdx to <mv-return>",
		},
		[]any{
			"v2-neg-clob-dead-rdx-deref",
			nil,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_v2n27a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v2n27a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{9, "xfn_v2n27b"},
							[]any{4, 6, 0},
							[]any{3, 2, 320, 6},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_v2n27b",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_v2n27b"}, []any{70, 2, 0}, []any{4, 0, 7}, []any{21}},
					},
				},
			),
			"memory access through call-clobbered register rdx",
		},
		[]any{
			"v2-neg-clob-dead-spill-reload",
			nil,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_v2n28a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v2n28a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{12, 4, 16},
							[]any{9, "xfn_v2n28b"},
							[]any{3, 5, -16, 6},
							[]any{2, 10, 5, -16},
							[]any{4, 7, 0},
							[]any{3, 10, 320, 7},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_v2n28b",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_v2n28b"}, []any{70, 6, 0}, []any{4, 0, 7}, []any{21}},
					},
				},
			),
			"memory access through call-clobbered register r10",
		},
	}
}

// Build a chain of `n` functions `xfn_v3c<i>` (i = 0..n-1, caller first) where each calls the next and the last
// reads rsi on entry, so rsi is live into `xfn_v3c0` only through n - 1 inter-procedural propagation steps.
// local
func xavPolV3Chain(i int64, n int64, acc []any) []any {
	if (i < 0) {
		return acc
	} else {
		nm := alCat("xfn_v3c", alStr(i))
		return xavPolV3Chain(
			alWrap((i - 1)),
			n,
			alCons([]any{
				nm,
				0,
				80,
				true,
				func() any {
					if (i == alWrap((n - 1))) {
						return []any{[]any{0, nm}, []any{1, 0, 6}, []any{21}}
					} else {
						return []any{
							[]any{0, nm},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{9, alCat("xfn_v3c", alStr(alWrap((i + 1))))},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						}
					}
				}(),
			}, acc),
		)
	}
}

// Positive Opus review regressions: dead call-clobbered registers a tail callee never reads may be forwarded.
// local
func xavPolPosV3Cases() []any {
	return []any{
		[]any{
			"v3-pos-tg-dead-unread",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_v3p1a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v3p1a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{4, 7, 7},
							[]any{9, "xfn_v3p1h"},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{4, 7, 7},
							[]any{15, 11, "xfn_v3p1g"},
							[]any{7, "rt_tail_guard"},
						},
					},
					[]any{
						"xfn_v3p1h",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_v3p1h"}, []any{70, 6, 0}, []any{4, 0, 7}, []any{21}},
					},
					[]any{"xfn_v3p1g", 0, 80, true, []any{[]any{0, "xfn_v3p1g"}, []any{1, 0, 7}, []any{21}}},
				},
			),
		},
		[]any{
			"v3-pos-tailjmp-dead-unread",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_v3p2a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v3p2a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{4, 7, 7},
							[]any{9, "xfn_v3p2h"},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{4, 7, 7},
							[]any{7, "xfn_v3p2g"},
						},
					},
					[]any{
						"xfn_v3p2h",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_v3p2h"}, []any{70, 6, 0}, []any{70, 1, 0}, []any{4, 0, 7}, []any{21}},
					},
					[]any{"xfn_v3p2g", 0, 80, true, []any{[]any{0, "xfn_v3p2g"}, []any{1, 0, 7}, []any{21}}},
				},
			),
		},
		[]any{
			"v3-pos-clo-arity-guarded",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_v3p3a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v3p3a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{4, 7, 7},
							[]any{9, "xfn_v3p3h"},
							[]any{4, 7, 7},
							[]any{9, "xfn_v3p3f"},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_v3p3h",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_v3p3h"}, []any{70, 6, 0}, []any{4, 0, 7}, []any{21}},
					},
					[]any{
						"xfn_v3p3f",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v3p3f"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{14, 10, 7, -4},
							[]any{13, 10, 7},
							[]any{5, "ne", "rt_type_err"},
							[]any{2, 10, 7, 12},
							[]any{10, 10, 0},
							[]any{5, "ne", "rt_type_err"},
							[]any{1, 10, 7},
							[]any{2, 0, 10, 4},
							[]any{59, 0},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
				},
			),
		},
		[]any{
			"v3-pos-ffi-allowlisted",
			nil,
			xavPolDump(
				"xfn_v3p4",
				0,
				[]any{
					[]any{0, "xfn_v3p4"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{9, "rt_ffi_null_ptr"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
		[]any{
			"v3-pos-ffi-exact-arity-dead-unused",
			nil,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_v3p5",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v3p5"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{4, 7, 7},
							[]any{9, "xfn_v3p5h"},
							[]any{4, 7, 0},
							[]any{4, 6, 0},
							[]any{9, "rt_ffi_read_u8"},
							[]any{4, 7, 0},
							[]any{4, 6, 0},
							[]any{4, 2, 0},
							[]any{9, "rt_ffi_write_u8"},
							[]any{4, 0, 0},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_v3p5h",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v3p5h"},
							[]any{70, 6, 0},
							[]any{70, 2, 0},
							[]any{70, 1, 0},
							[]any{70, 8, 0},
							[]any{4, 0, 7},
							[]any{21},
						},
					},
				},
			),
		},
		[]any{
			"v3-pos-bitcast-exact-arity-dead-unused",
			nil,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_v3p6",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v3p6"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{4, 7, 7},
							[]any{9, "xfn_v3p6h"},
							[]any{4, 7, 0},
							[]any{9, "rt_b_f64_to_bits"},
							[]any{4, 7, 0},
							[]any{9, "rt_b_bits_to_f64"},
							[]any{4, 0, 0},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_v3p6h",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v3p6h"},
							[]any{70, 6, 0},
							[]any{70, 2, 0},
							[]any{70, 1, 0},
							[]any{70, 8, 0},
							[]any{70, 9, 0},
							[]any{4, 0, 7},
							[]any{21},
						},
					},
				},
			),
		},
	}
}

// Negative Opus review regressions over the ported V2 soundness fixes (holes left open by the original port).
// local
func xavPolNegV3Cases() []any {
	return []any{
		[]any{
			"v3-neg-arity-xxh64-rcx",
			nil,
			xavPolDump(
				"xfn_v3n1",
				0,
				[]any{
					[]any{0, "xfn_v3n1"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 7, 7},
					[]any{4, 6, 7},
					[]any{4, 2, 7},
					[]any{70, 1, 0},
					[]any{9, "rt_b_bytes_xxh64"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"thread-context pointer passed in rcx to rt_b_bytes_xxh64",
		},
		[]any{
			"v3-neg-trap-leaf-rsp-reload",
			nil,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_v3n2a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v3n2a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{70, 7, 0},
							[]any{9, "xfn_v3n2b"},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_v3n2b",
						1,
						80,
						true,
						[]any{
							[]any{0, "xfn_v3n2b"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 1},
							[]any{12, 4, 8},
							[]any{3, 5, -16, 7},
							[]any{7, ".Lv3n2"},
							[]any{0, ".Lv3n2"},
							[]any{2, 0, 4, 0},
							[]any{3, 0, 0, 0},
							[]any{9, "rt_type_err"},
						},
					},
				},
			),
			"thread-context pointer passed in rdi to xfn_v3n2b",
		},
		[]any{
			"v3-neg-long-chain-liveness",
			nil,
			xavPolFnsDump(
				alCons([]any{
					"xfn_v3n3",
					0,
					80,
					true,
					[]any{
						[]any{0, "xfn_v3n3"},
						[]any{18, 5},
						[]any{1, 5, 4},
						[]any{20, 0},
						[]any{70, 6, 0},
						[]any{9, "xfn_v3c0"},
						[]any{4, 0, 7},
						[]any{1, 4, 5},
						[]any{19, 5},
						[]any{21},
					},
				}, xavPolV3Chain(19, 20, nil)),
			),
			"thread-context pointer passed in rsi to xfn_v3c0",
		},
		[]any{
			"v3-neg-mvmin-indirect-tail",
			nil,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_v3n4a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v3n4a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{4, 7, 0},
							[]any{9, "xfn_v3n4b"},
							[]any{1, 0, 2},
							[]any{150, 224, 0},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_v3n4b",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v3n4b"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{10, 7, 0},
							[]any{5, "e", ".Lv3n4"},
							[]any{4, 0, 8},
							[]any{4, 2, 16},
							[]any{4, 11, 2},
							[]any{71, 216, 11},
							[]any{14, 11, 5, 16},
							[]any{71, 224, 11},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
							[]any{0, ".Lv3n4"},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{2, 11, 7, 8},
							[]any{4, 10, 7},
							[]any{60, 11},
						},
					},
				},
			),
			"call-clobbered register passed in rax to <return>",
		},
		[]any{
			"v3-neg-mv-publish-then-call",
			nil,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_v3n5a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v3n5a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{4, 0, 8},
							[]any{4, 2, 16},
							[]any{4, 11, 2},
							[]any{71, 216, 11},
							[]any{14, 11, 5, 16},
							[]any{71, 224, 11},
							[]any{9, "xfn_v3n5b"},
							[]any{4, 0, 8},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{"xfn_v3n5b", 0, 80, true, []any{[]any{0, "xfn_v3n5b"}, []any{4, 0, 7}, []any{21}}},
				},
			),
			"call-clobbered register returned via published MV return",
		},
		[]any{
			"v3-neg-unwind-deliver-dead-rdi",
			nil,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_v3n6a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v3n6a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{9, "xfn_v3n6b"},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{7, "rt_unwind_return"},
						},
					},
					[]any{
						"xfn_v3n6b",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_v3n6b"}, []any{70, 7, 0}, []any{4, 0, 7}, []any{21}},
					},
				},
			),
			"catch-return value rdi is a call-clobbered dead register",
		},
		[]any{
			"v3-neg-handler-dead-rsi",
			nil,
			xavPolDump(
				"xfn_v3n7",
				0,
				append(
					[]any{[]any{0, "xfn_v3n7"}, []any{18, 5}, []any{1, 5, 4}, []any{20, 0}},
					append(
						xavAmirCatchEnterSeq(12, 9, 11),
						[]any{
							[]any{4, 7, 7},
							[]any{4, 6, 7},
							[]any{9, "rt_type_err"},
							[]any{0, 12},
							[]any{2, 0, 6, 0},
							[]any{9, "rt_type_err"},
						},
					),
				),
			),
			"memory access through call-clobbered register rsi",
		},
		[]any{
			"v3-neg-tg-forward-dead",
			nil,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_v3n8a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v3n8a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{4, 7, 7},
							[]any{9, "xfn_v3n8h"},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{4, 7, 7},
							[]any{15, 11, "xfn_v3n8g"},
							[]any{7, "rt_tail_guard"},
						},
					},
					[]any{
						"xfn_v3n8h",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_v3n8h"}, []any{70, 6, 0}, []any{4, 0, 7}, []any{21}},
					},
					[]any{"xfn_v3n8g", 0, 80, true, []any{[]any{0, "xfn_v3n8g"}, []any{1, 0, 6}, []any{21}}},
				},
			),
			"call-clobbered register rsi forwarded through rt_tail_guard to xfn_v3n8g",
		},
		[]any{
			"v3-neg-rep-movs-dead-rcx",
			nil,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_v3n9a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v3n9a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{9, "xfn_v3n9b"},
							[]any{4, 6, 4096},
							[]any{4, 7, 8192},
							[]any{54},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{"xfn_v3n9b", 0, 80, true, []any{[]any{0, "xfn_v3n9b"}, []any{4, 0, 7}, []any{21}}},
				},
			),
			"rep movs through call-clobbered rcx/rsi/rdi",
		},
		[]any{
			"v3-neg-clob-partial-reload",
			nil,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_v3n10a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v3n10a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{12, 4, 16},
							[]any{9, "xfn_v3n10b"},
							[]any{3, 5, -16, 6},
							[]any{38, 0, 5, -16},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_v3n10b",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_v3n10b"}, []any{70, 6, 0}, []any{4, 0, 7}, []any{21}},
					},
				},
			),
			"partial, vector or atomic access to a call-clobbered spill slot",
		},
		[]any{
			"v3-neg-clob-xchg-reload",
			nil,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_v3n11a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v3n11a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{12, 4, 16},
							[]any{9, "xfn_v3n11b"},
							[]any{3, 5, -16, 6},
							[]any{4, 0, 7},
							[]any{73, 5, -16, 0},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_v3n11b",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_v3n11b"}, []any{70, 6, 0}, []any{4, 0, 7}, []any{21}},
					},
				},
			),
			"partial, vector or atomic access to a call-clobbered spill slot",
		},
		[]any{
			"v3-neg-clo-arity-unguarded",
			nil,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_v3n12a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v3n12a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{4, 7, 7},
							[]any{70, 6, 0},
							[]any{9, "xfn_v3n12f"},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_v3n12f",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v3n12f"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{2, 10, 7, 12},
							[]any{10, 10, 0},
							[]any{2, 0, 7, 4},
							[]any{59, 0},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
				},
			),
			"thread-context pointer passed in rsi to xfn_v3n12f",
		},
		[]any{
			"v3-neg-mv-count-overwritten",
			nil,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_v3n13a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v3n13a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{9, "xfn_v3n13b"},
							[]any{4, 6, 0},
							[]any{3, 2, 320, 6},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_v3n13b",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v3n13b"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{4, 0, 8},
							[]any{70, 2, 0},
							[]any{4, 1, 16},
							[]any{4, 8, 16},
							[]any{150, 216, 4},
							[]any{14, 11, 5, 16},
							[]any{71, 224, 11},
							[]any{150, 216, 1},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
				},
			),
			"memory access through call-clobbered register rdx",
		},
		[]any{
			"v3-neg-ffi-not-allowlisted",
			nil,
			xavPolDump(
				"xfn_v3n14",
				0,
				[]any{
					[]any{0, "xfn_v3n14"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{9, "rt_ffi_trap_msg"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"non-user-callable runtime routine: rt_ffi_trap_msg",
		},
		[]any{
			"v3-neg-ffi-dead-live-arg",
			nil,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_v3n15",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v3n15"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{4, 7, 7},
							[]any{9, "xfn_v3n15h"},
							[]any{4, 7, 0},
							[]any{9, "rt_ffi_read_u8"},
							[]any{4, 0, 0},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_v3n15h",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_v3n15h"}, []any{70, 6, 0}, []any{4, 0, 7}, []any{21}},
					},
				},
			),
			"call-clobbered register passed in rsi to rt_ffi_read_u8",
		},
		[]any{
			"v3-neg-arity-dot-sel-dead-rdx",
			nil,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_v3n16",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_v3n16"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{4, 7, 7},
							[]any{9, "xfn_v3n16h"},
							[]any{4, 7, 0},
							[]any{4, 6, 0},
							[]any{9, "rt_b_f64_vec_dot_sel"},
							[]any{4, 0, 0},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_v3n16h",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_v3n16h"}, []any{70, 2, 0}, []any{4, 0, 7}, []any{21}},
					},
				},
			),
			"call-clobbered register passed in rdx to rt_b_f64_vec_dot_sel",
		},
	}
}

// Advance deterministic 31-bit LCG state for reproducible adversarial MIR fuzz generation.
// local
func xavFuzzNext(s int64) int64 {
	return (alWrap((alWrap((s * 1103515245)) + 12345)) & 2147483647)
}

// Pick an element from non-empty list `xs` indexed by `s mod (len xs)`.
// local
func xavFuzzPick(xs []any, s int64) any {
	return nth(alMod(s, xavListLen(xs)), xs)
}

// Family A generator: craft an unsound jump-table dispatch with randomized index reg, clobber op, or bad guard.
// local
func xavFuzzGenJtblNeg(i int64, s int64) []any {
	s1 := xavFuzzNext(s)
	s2 := xavFuzzNext(s1)
	ireg := xavFuzzPick([]any{0, 1, 2, 6, 7, 8, 9, 10}, s)
	mode := alMod(s1, 5)
	fname := alCat("xfn_fza_", alStr(i))
	tlbl := alCat("xjtbl_fza_", alStr(i))
	albl := alCat("xjta_fza_", alStr(i))
	dlbl := alCat("xjtd_fza_", alStr(i))
	span := alWrap((2 + alMod(s2, 4)))
	clobIns := xavFuzzPick(
		[]any{
			[]any{183, ireg, 1},
			[]any{145, 8, ireg, ireg},
			[]any{145, 32, ireg, ireg},
			[]any{140, "e", ireg},
			[]any{36, ireg, 1},
			[]any{34, ireg, 1},
			[]any{11, ireg, 1},
			[]any{12, ireg, 1},
			[]any{56, ireg, ireg},
			[]any{137, ireg, 3},
			[]any{138, ireg},
			[]any{61, ireg},
			[]any{62, ireg},
		},
		s2,
	)
	badCc := xavFuzzPick([]any{"g", "ge", "l", "le", "ne", "s", "ns", "o", "no"}, s2)
	guardSeq := func() any {
		__xar_case_k := mode
		switch __xar_case_k {
		case 0:
			return []any{[]any{10, ireg, span}, []any{5, "ae", dlbl}, clobIns}
		case 1:
			return []any{[]any{10, ireg, span}, []any{5, badCc, dlbl}}
		case 2:
			return []any{[]any{10, ireg, alWrap((span + 1))}, []any{5, "ae", dlbl}}
		case 3:
			return []any{[]any{10, ireg, -1}, []any{5, "ae", dlbl}}
		default:
			return []any{[]any{13, ireg, alWrap((span - 1))}}
		}
	}()
	slots := xavFuzzMkSlots(span, albl, dlbl, nil)
	return xavPolJtblDump(
		fname,
		0,
		append(
			[]any{[]any{0, fname}, []any{18, 5}, []any{1, 5, 4}, []any{20, 0}},
			guardSeq,
			[]any{
				[]any{15, 11, tlbl},
				[]any{44, 11, 11, ireg},
				[]any{60, 11},
				[]any{0, albl},
				[]any{4, 0, 7},
				[]any{1, 4, 5},
				[]any{19, 5},
				[]any{21},
				[]any{0, dlbl},
				[]any{4, 0, 15},
				[]any{1, 4, 5},
				[]any{19, 5},
				[]any{21},
			},
		),
		[]any{alCons(tlbl, slots)},
	)
}

// Build a jump-table target list of length `span` alternating `albl` and `dlbl`.
// local
func xavFuzzMkSlots(span int64, albl string, dlbl string, acc []any) []any {
	if (span <= 0) {
		return acc
	} else {
		return xavFuzzMkSlots(
			alWrap((span - 1)),
			albl,
			dlbl,
			alCons(func() any { if (span == 1) { return dlbl }; return albl }(), acc),
		)
	}
}

// Family B generator: craft a forbidden Tier A internal or Tier B --strict-unpriv transfer/data-word bypass.
// local
func xavFuzzGenSymNeg(i int64, s int64) struct{ Head bool; Tail []any } {
	s1 := xavFuzzNext(s)
	strictOnly := (alMod(s, 2) == 1)
	fname := alCat("xfn_fzb_", alStr(i))
	tierABad := []any{
		"rt_pal_mprotect",
		"rt_gc_run",
		"rt_sha256_blocks_shani",
		"rt_sha1_blocks_shani",
		"rt_crc32c_hw",
		"rt_cstr_to_num",
		"rt_acr_tcp_read_core",
		"rt_acr_node_write_frame",
		"rt_acr_recv_mbox_impl",
		"rt_ffi_memcpy_raw",
		"rt_ffi_cleanup_free_node",
		"rt_w1s_mmap_anon",
		"rt_w2s_install_jit",
	}
	tierBBad := []any{
		"rt_ffi_read_u8",
		"rt_b_write_file",
		"rt_b_sys_exec",
		"rt_b_par_run",
		"rt_acr_spawn",
		"std_xfn:print_line",
		"o9a_xfn_evil",
	}
	tierBLrip := []any{
		"rt_clo_write_file",
		"rt_clo_sys_exec",
		"std_xclo:write_file",
		"xclo:ext_io",
		"std_xfn:print_line",
		"std_xjtbl_1",
	}
	opMode := alMod(s1, 4)
	if alTruthy(strictOnly) {
		return struct{ Head bool; Tail []any }{Head: true, Tail: xavPolDump(
			fname,
			0,
			func() any {
				__xar_case_k := opMode
				switch __xar_case_k {
				case 0:
					return []any{
						[]any{0, fname},
						[]any{18, 5},
						[]any{1, 5, 4},
						[]any{20, 0},
						[]any{4, 0, 39},
						[]any{53},
						[]any{4, 0, 7},
						[]any{1, 4, 5},
						[]any{19, 5},
						[]any{21},
					}
				case 1:
					return []any{
						[]any{0, fname},
						[]any{18, 5},
						[]any{1, 5, 4},
						[]any{20, 0},
						[]any{9, xavFuzzPick(tierBBad, s1)},
						[]any{4, 0, 7},
						[]any{1, 4, 5},
						[]any{19, 5},
						[]any{21},
					}
				case 2:
					return []any{
						[]any{0, fname},
						[]any{18, 5},
						[]any{1, 5, 4},
						[]any{20, 0},
						[]any{15, 0, xavFuzzPick(tierBLrip, s1)},
						[]any{11, 0, 4},
						[]any{1, 4, 5},
						[]any{19, 5},
						[]any{21},
					}
				default:
					return []any{
						[]any{0, fname},
						[]any{18, 5},
						[]any{1, 5, 4},
						[]any{20, 0},
						[]any{4, 0, 7},
						[]any{1, 4, 5},
						[]any{19, 5},
						[]any{21},
						[]any{47, xavFuzzPick(tierBLrip, s1)},
					}
				}
			}(),
		)}
	} else {
		return struct{ Head bool; Tail []any }{Head: nil, Tail: xavPolDump(
			fname,
			0,
			[]any{
				[]any{0, fname},
				[]any{18, 5},
				[]any{1, 5, 4},
				[]any{20, 0},
				[]any{9, xavFuzzPick(tierABad, s1)},
				[]any{4, 0, 7},
				[]any{1, 4, 5},
				[]any{19, 5},
				[]any{21},
			},
		)}
	}
}

// Family C generator: craft an unsound staged-array call violating count, alignment, rsp, header, or raw-slot bounds.
// local
func xavFuzzGenStagedNeg(i int64, s int64) []any {
	s1 := xavFuzzNext(s)
	fname := alCat("xfn_fzc_", alStr(i))
	tgt := xavFuzzPick(
		[]any{
			"rt_b_vec",
			"rt_b_list",
			"rt_b_add",
			"rt_b_apply",
			"rt_b_funcall",
			"rt_b_fx_sub_v",
			"rt_b_error",
			"rt_call_clo",
		},
		s,
	)
	isClo := alEqual(tgt, "rt_call_clo")
	creg := func() any { if alTruthy(isClo) { return 6 }; return 7 }()
	breg := func() any { if alTruthy(isClo) { return 2 }; return 6 }()
	mode := alMod(s1, 6)
	setup := func() any {
		__xar_case_k := mode
		switch __xar_case_k {
		case 0:
			return []any{
				[]any{20, 1},
				[]any{12, 4, 8},
				[]any{142, 5, -16, 7},
				[]any{4, creg, 2},
				[]any{14, breg, 5, -16},
			}
		case 1:
			return []any{
				[]any{20, 1},
				[]any{12, 4, 8},
				[]any{142, 5, -16, 7},
				[]any{4, creg, -1},
				[]any{14, breg, 5, -16},
			}
		case 2:
			return []any{
				[]any{20, 1},
				[]any{12, 4, 8},
				[]any{142, 5, -16, 7},
				[]any{4, creg, 2147483647},
				[]any{14, breg, 5, -16},
			}
		case 3:
			return []any{
				[]any{20, 2},
				[]any{12, 4, 16},
				[]any{142, 5, -16, 7},
				[]any{142, 5, -24, 7},
				[]any{4, creg, 1},
				[]any{14, breg, 5, -20},
			}
		case 4:
			return []any{
				[]any{20, 1},
				[]any{12, 4, 8},
				[]any{142, 5, -16, 7},
				[]any{4, creg, 1},
				[]any{4, breg, 4096},
			}
		default:
			return []any{
				[]any{20, 1},
				[]any{12, 4, 8},
				[]any{142, 5, -16, 1},
				[]any{4, creg, 1},
				[]any{14, breg, 5, -16},
			}
		}
	}()
	return xavPolDump(
		fname,
		1,
		append(
			[]any{[]any{0, fname}, []any{18, 5}, []any{1, 5, 4}},
			setup,
			[]any{[]any{9, tgt}, []any{4, 0, 7}, []any{1, 4, 5}, []any{19, 5}, []any{21}},
		),
	)
}

// Family D generator: craft a 2-function provenance or call-clobber smuggling attack.
// local
func xavFuzzGenProvNeg(i int64, s int64) []any {
	s1 := xavFuzzNext(s)
	fa := alCat("xfn_fzd_a_", alStr(i))
	fb := alCat("xfn_fzd_b_", alStr(i))
	areg := xavFuzzPick([]any{7, 6, 2, 1, 8, 9}, s)
	mode := alMod(s1, 4)
	__xar_case_k := mode
	switch __xar_case_k {
	case 0:
		return xavPolFnsDump(
			[]any{
				[]any{
					fa,
					0,
					80,
					true,
					[]any{
						[]any{0, fa},
						[]any{18, 5},
						[]any{1, 5, 4},
						[]any{20, 0},
						[]any{70, areg, 0},
						[]any{9, fb},
						[]any{4, 0, 7},
						[]any{1, 4, 5},
						[]any{19, 5},
						[]any{21},
					},
				},
				[]any{
					fb,
					0,
					80,
					true,
					[]any{[]any{0, fb}, []any{4, 0, 0}, []any{3, areg, 320, 0}, []any{4, 0, 7}, []any{21}},
				},
			},
		)
	case 1:
		return xavPolFnsDump(
			[]any{
				[]any{
					fa,
					0,
					80,
					true,
					[]any{
						[]any{0, fa},
						[]any{18, 5},
						[]any{1, 5, 4},
						[]any{20, 0},
						[]any{14, areg, 5, 8},
						[]any{9, fb},
						[]any{4, 0, 7},
						[]any{1, 4, 5},
						[]any{19, 5},
						[]any{21},
					},
				},
				[]any{
					fb,
					0,
					80,
					true,
					[]any{[]any{0, fb}, []any{4, 0, 0}, []any{3, areg, 0, 0}, []any{4, 0, 7}, []any{21}},
				},
			},
		)
	case 2:
		return xavPolFnsDump(
			[]any{
				[]any{fa, 0, 80, true, []any{[]any{0, fa}, []any{70, 0, 0}, []any{21}}},
				[]any{
					fb,
					0,
					80,
					true,
					[]any{
						[]any{0, fb},
						[]any{18, 5},
						[]any{1, 5, 4},
						[]any{20, 0},
						[]any{9, fa},
						[]any{4, 6, 0},
						[]any{3, 0, 320, 6},
						[]any{4, 0, 7},
						[]any{1, 4, 5},
						[]any{19, 5},
						[]any{21},
					},
				},
			},
		)
	default:
		return xavPolFnsDump(
			[]any{
				[]any{
					fa,
					0,
					80,
					true,
					[]any{
						[]any{0, fa},
						[]any{18, 5},
						[]any{1, 5, 4},
						[]any{20, 0},
						[]any{9, fb},
						[]any{4, 11, 0},
						[]any{3, areg, 320, 11},
						[]any{4, 0, 7},
						[]any{1, 4, 5},
						[]any{19, 5},
						[]any{21},
					},
				},
				[]any{fb, 0, 80, true, []any{[]any{0, fb}, []any{70, areg, 0}, []any{4, 0, 7}, []any{21}}},
			},
		)
	}
}

// Family E generator: craft a randomized VALID pure MIR function (must pass both Tier A and Tier B --strict-unpriv);
// its input register is never r10, which a root entrypoint may not read (xav-env-ungrounded).
// local
func xavFuzzGenValidPos(i int64, s int64) []any {
	s1 := xavFuzzNext(s)
	fname := alCat("xfn_fze_", alStr(i))
	tlbl := alCat("xjtbl_fze_", alStr(i))
	albl := alCat("xjta_fze_", alStr(i))
	dlbl := alCat("xjtd_fze_", alStr(i))
	ireg := xavFuzzPick([]any{0, 1, 2, 6, 7, 8, 9}, s)
	mode := alMod(s1, 4)
	__xar_case_k := mode
	switch __xar_case_k {
	case 0:
		span := alWrap((2 + alMod(s, 5)))
		return xavPolJtblDump(
			fname,
			0,
			[]any{
				[]any{0, fname},
				[]any{18, 5},
				[]any{1, 5, 4},
				[]any{20, 0},
				[]any{10, ireg, span},
				[]any{5, "ae", dlbl},
				[]any{15, 11, tlbl},
				[]any{44, 11, 11, ireg},
				[]any{60, 11},
				[]any{0, albl},
				[]any{4, 0, 7},
				[]any{1, 4, 5},
				[]any{19, 5},
				[]any{21},
				[]any{0, dlbl},
				[]any{4, 0, 15},
				[]any{1, 4, 5},
				[]any{19, 5},
				[]any{21},
			},
			[]any{alCons(tlbl, xavFuzzMkSlots(span, albl, dlbl, nil))},
		)
	case 1:
		return xavPolJtblDump(
			fname,
			0,
			[]any{
				[]any{0, fname},
				[]any{18, 5},
				[]any{1, 5, 4},
				[]any{20, 0},
				[]any{31, ireg, 3},
				[]any{15, 11, tlbl},
				[]any{44, 11, 11, ireg},
				[]any{60, 11},
				[]any{0, albl},
				[]any{4, 0, 7},
				[]any{1, 4, 5},
				[]any{19, 5},
				[]any{21},
				[]any{0, dlbl},
				[]any{4, 0, 15},
				[]any{1, 4, 5},
				[]any{19, 5},
				[]any{21},
			},
			[]any{alCons(tlbl, xavFuzzMkSlots(4, albl, dlbl, nil))},
		)
	case 2:
		return xavPolDump(
			fname,
			2,
			[]any{
				[]any{0, fname},
				[]any{18, 5},
				[]any{1, 5, 4},
				[]any{20, 2},
				[]any{12, 4, 16},
				[]any{142, 5, -16, 7},
				[]any{142, 5, -24, 8},
				[]any{4, 7, 2},
				[]any{14, 6, 5, -24},
				[]any{9, "rt_b_vec"},
				[]any{1, 4, 5},
				[]any{19, 5},
				[]any{21},
			},
		)
	default:
		return xavPolDump(
			fname,
			0,
			[]any{
				[]any{0, fname},
				[]any{18, 5},
				[]any{1, 5, 4},
				[]any{20, 0},
				[]any{12, 4, 16},
				[]any{15, 11, "xstr_fze"},
				[]any{10, ireg, 7},
				[]any{140, "e", 11},
				[]any{141, 11},
				[]any{3, 5, -16, 11},
				[]any{4, 0, 7},
				[]any{1, 4, 5},
				[]any{19, 5},
				[]any{21},
			},
		)
	}
}

// Execute `n` deterministic fuzz seeds across Families A-E, failing closed on any unsound accept or false reject.
// local
func xavPolFuzzLoop(i int64, s int64, rtA []any, rtB []any) (bool, int64, *string) {
	if (i >= 160) {
		return true, i, nil
	} else {
		s1 := xavFuzzNext(s)
		if (i < 40) {
			ok, _, _, _, _ := xavVerifyAirFormRt(xavFuzzGenJtblNeg(i, s), rtA)
			if alTruthy(ok) {
				return nil, i, alCat("V2 fuzz Family A unexpectedly passed seed=", alStr(i))
			} else {
				return xavPolFuzzLoop(alWrap((i + 1)), s1, rtA, rtB)
			}
		} else if (i < 80) {
			c := xavFuzzGenSymNeg(i, s)
			ok, _, _, _, _ := xavVerifyAirFormRt(
	alTail(c),
	func() any { if alTruthy(alHead(c)) { return rtB }; return rtA }(),
)
			if alTruthy(ok) {
				return nil, i, alCat("V2 fuzz Family B unexpectedly passed seed=", alStr(i))
			} else {
				return xavPolFuzzLoop(alWrap((i + 1)), s1, rtA, rtB)
			}
		} else if (i < 110) {
			ok, _, _, _, _ := xavVerifyAirFormRt(xavFuzzGenStagedNeg(i, s), rtA)
			if alTruthy(ok) {
				return nil, i, alCat("V2 fuzz Family C unexpectedly passed seed=", alStr(i))
			} else {
				return xavPolFuzzLoop(alWrap((i + 1)), s1, rtA, rtB)
			}
		} else if (i < 140) {
			ok, _, _, _, _ := xavVerifyAirFormRt(xavFuzzGenProvNeg(i, s), rtA)
			if alTruthy(ok) {
				return nil, i, alCat("V2 fuzz Family D unexpectedly passed seed=", alStr(i))
			} else {
				return xavPolFuzzLoop(alWrap((i + 1)), s1, rtA, rtB)
			}
		} else {
			d := xavFuzzGenValidPos(i, s)
			ok1, m1, _, _, _ := xavVerifyAirFormRt(d, rtA)
			if (ok1 == nil) {
				return nil, i, alCat("V2 fuzz Family E failed Tier A seed=", alStr(i), " -> ", m1)
			} else {
				ok2, m2, _, _, _ := xavVerifyAirFormRt(d, rtB)
				if (ok2 == nil) {
					return nil, i, alCat("V2 fuzz Family E failed Tier B seed=", alStr(i), " -> ", m2)
				} else {
					return xavPolFuzzLoop(alWrap((i + 1)), s1, rtA, rtB)
				}
			}
		}
	}
}

// Positive regressions for exact arity-1 runtime routines previously over-checked (f64_to_bits, bits_to_f64,
// sys_random_bytes).
// local
func xavPolPosArityCases() []any {
	return []any{
		[]any{
			"arity-pos-f64-to-bits-1",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_artp1",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_artp1"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{4, 7, 7},
							[]any{9, "xfn_artp1h"},
							[]any{4, 7, 7},
							[]any{9, "rt_b_f64_to_bits"},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_artp1h",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_artp1h"}, []any{70, 6, 0}, []any{4, 0, 7}, []any{21}},
					},
				},
			),
		},
		[]any{
			"arity-pos-bits-to-f64-1",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_artp2",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_artp2"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{4, 7, 7},
							[]any{9, "xfn_artp2h"},
							[]any{4, 7, 7},
							[]any{9, "rt_b_bits_to_f64"},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_artp2h",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_artp2h"}, []any{70, 6, 0}, []any{70, 8, 0}, []any{4, 0, 7}, []any{21}},
					},
				},
			),
		},
		[]any{
			"arity-pos-sys-random-bytes-1",
			nil,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_artp3",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_artp3"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{4, 7, 7},
							[]any{9, "xfn_artp3h"},
							[]any{4, 7, 7},
							[]any{9, "rt_b_sys_random_bytes"},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_artp3h",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_artp3h"}, []any{70, 1, 0}, []any{4, 0, 7}, []any{21}},
					},
				},
			),
		},
	}
}

// Negative regressions for multi-arg runtime routines previously under-checked at arity 2 by broad prefix wildcards.
// local
func xavPolNegArityCases() []any {
	return []any{
		[]any{
			"arity-neg-strbuf-push-slice-arg4-frame",
			true,
			xavPolDump(
				"xfn_artn1",
				0,
				[]any{
					[]any{0, "xfn_artn1"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{14, 1, 5, -16},
					[]any{4, 7, 7},
					[]any{4, 6, 7},
					[]any{4, 2, 7},
					[]any{9, "rt_b_strbuf_push_slice"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"frame pointer passed in rcx to rt_b_strbuf_push_slice",
		},
		[]any{
			"arity-neg-f64-vec-dot-sel-arg3-dead",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_artn2",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_artn2"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{4, 7, 7},
							[]any{9, "xfn_artn2h"},
							[]any{4, 7, 7},
							[]any{4, 6, 7},
							[]any{9, "rt_b_f64_vec_dot_sel"},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_artn2h",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_artn2h"}, []any{70, 2, 0}, []any{4, 0, 7}, []any{21}},
					},
				},
			),
			"call-clobbered register passed in rdx to rt_b_f64_vec_dot_sel",
		},
		[]any{
			"arity-neg-i64-vec-hash-sum-arg4-dead",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_artn3",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_artn3"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{4, 7, 7},
							[]any{9, "xfn_artn3h"},
							[]any{4, 7, 7},
							[]any{4, 6, 7},
							[]any{4, 2, 7},
							[]any{9, "rt_b_i64_vec_hash_sum"},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_artn3h",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_artn3h"}, []any{70, 1, 0}, []any{4, 0, 7}, []any{21}},
					},
				},
			),
			"call-clobbered register passed in rcx to rt_b_i64_vec_hash_sum",
		},
	}
}

// Closure-arity fixture: `<p>a` calls helper `<p>h`, sets the argument registers with `args`, then calls `<p>f`, so
// every caller-saved argument register `args` does not set stays dead from the helper call and the dump passes
// exactly when `<p>f`'s closure dispatch is proven to read only its arguments.
// local
func xavPolCloFixtureArgs(p string, ngc int64, args []any, body []any) []any {
	return xavPolFnsDump(
		[]any{
			[]any{
				alCat(p, "a"),
				0,
				80,
				true,
				append(
					[]any{
						[]any{0, alCat(p, "a")},
						[]any{18, 5},
						[]any{1, 5, 4},
						[]any{20, 0},
						[]any{4, 7, 7},
						[]any{9, alCat(p, "h")},
					},
					append(
						args,
						[]any{[]any{9, alCat(p, "f")}, []any{4, 0, 7}, []any{1, 4, 5}, []any{19, 5}, []any{21}},
					),
				),
			},
			[]any{
				alCat(p, "h"),
				0,
				80,
				true,
				[]any{[]any{0, alCat(p, "h")}, []any{70, 6, 0}, []any{4, 0, 7}, []any{21}},
			},
			[]any{alCat(p, "f"), ngc, 80, true, alCons([]any{0, alCat(p, "f")}, body)},
		},
	)
}

// xav-pol-clo-fixture-args with every caller-saved argument register but rdi left dead.
// local
func xavPolCloFixture(p string, ngc int64, body []any) []any {
	return xavPolCloFixtureArgs(p, ngc, []any{[]any{4, 7, 7}}, body)
}

// Opus-2 R83 CRIT-1 fixture: `<p>f` spills its closure rdi to the frame slot `[rbp + off]` (`spill`), proves arity 0
// on a reload of that slot, then `clob` puts another word (rsi, its second argument, which may be any closure) in
// the slot before the dispatch reloads it. The caller passes valid rdi and rsi and leaves rdx, rcx, r8 and r9 dead.
// local
func xavPolCloSlotClob(p string, ngc int64, spill []any, off int64, clob []any) []any {
	return xavPolCloFixtureArgs(
		p,
		ngc,
		[]any{[]any{4, 7, 7}, []any{4, 6, 7}},
		append(
			spill,
			append(
				[]any{
					[]any{2, 11, 5, off},
					[]any{2, 11, 11, 12},
					[]any{10, 11, 0},
					[]any{5, "ne", "rt_type_err"},
				},
				append(
					clob,
					[]any{
						[]any{2, 10, 5, off},
						[]any{1, 11, 10},
						[]any{31, 11, 7},
						[]any{10, 11, 4},
						[]any{5, "ne", "rt_type_err"},
						[]any{2, 0, 10, 4},
						[]any{59, 0},
						[]any{4, 0, 7},
						[]any{1, 4, 5},
						[]any{19, 5},
						[]any{21},
					},
				),
			),
		),
	)
}

// `push rdi` spills the closure to [rbp-16]; `pop r11; push rsi` rewrites that slot.
// local
func xavPolCloPopPush(p string) []any {
	return xavPolCloSlotClob(
		p,
		0,
		[]any{[]any{18, 5}, []any{1, 5, 4}, []any{20, 0}, []any{18, 7}},
		-16,
		[]any{[]any{19, 11}, []any{18, 6}},
	)
}

// A spill slot [rbp-32] below the GC slot [rbp-16]: `add rsp, 8; push rsi` rewrites it.
// local
func xavPolCloAddRspPush(p string) []any {
	return xavPolCloSlotClob(
		p,
		1,
		[]any{
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 1},
			[]any{12, 4, 24},
			[]any{3, 5, -16, 7},
			[]any{3, 5, -32, 7},
		},
		-32,
		[]any{[]any{11, 4, 8}, []any{18, 6}},
	)
}

// Label-crossing closure fixture (Opus R107): `<p>f` copies its closure rdi to r8, runs `pre` (whose paths reach the
// numeric label `lbl`), then at `lbl` guards rdi (closure tag, exact arity 0) and dispatches through the copy r8. It
// passes exactly when every path into `lbl` is the scanned one, so r8 still holds the guarded closure (-O2 untyped
// higher-order calls copy the closure in the entry block, before the label of the call block).
// local
func xavPolCloCross(p string, pre []any, lbl int64) []any {
	return xavPolCloFixture(
		p,
		0,
		append(
			[]any{[]any{18, 5}, []any{1, 5, 4}, []any{20, 0}, []any{1, 8, 7}},
			append(
				pre,
				[]any{
					[]any{0, lbl},
					[]any{14, 10, 7, -4},
					[]any{13, 10, 7},
					[]any{5, "ne", "rt_type_err"},
					[]any{2, 10, 7, 12},
					[]any{10, 10, 0},
					[]any{5, "ne", "rt_type_err"},
					[]any{1, 10, 8},
					[]any{2, 0, 8, 4},
					[]any{59, 0},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		),
	)
}

// Tag check of r8 as a closure (tag 4), so the forward closure CFI accepts a later dispatch through it.
// local
func xavPolCloTagR8() []any {
	return []any{[]any{14, 11, 8, -4}, []any{13, 11, 7}, []any{5, "ne", "rt_type_err"}}
}

// r8 := another closure (a word loaded through rdi), tag-checked.
// local
func xavPolCloOtherR8() []any {
	return alCons([]any{2, 8, 7, 7}, xavPolCloTagR8())
}

// xav-pol-clo-cross with the jump-table metadata `jtbls` on `<p>f`.
// local
func xavPolCloCrossJt(p string, pre []any, lbl int64, jtbls []any) []any {
	d := xavPolCloCross(p, pre, lbl)
	fs := nth(4, d)
	return []any{
		nth(0, d),
		nth(1, d),
		nth(2, d),
		nth(3, d),
		[]any{nth(0, fs), nth(1, fs), append(nth(2, fs), []any{jtbls})},
	}
}

// Positive closure-arity regressions (Opus-2 R82): compiled dispatches whose arity guard tests a copy of the closure
// register, or a reload of the frame slot the dispatch reloads, take only their proven arguments.
// local
func xavPolPosCloCases() []any {
	return []any{
		[]any{
			"clo-pos-guard-before-copy-source",
			true,
			xavPolCloFixture(
				"xfn_clop1",
				0,
				[]any{
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{1, 8, 7},
					[]any{14, 10, 7, -4},
					[]any{13, 10, 7},
					[]any{5, "ne", "rt_type_err"},
					[]any{2, 10, 7, 12},
					[]any{10, 10, 0},
					[]any{5, "ne", "rt_type_err"},
					[]any{2, 7, 8, 7},
					[]any{1, 10, 8},
					[]any{2, 0, 8, 4},
					[]any{59, 0},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
		[]any{
			"clo-pos-guard-on-copy-target",
			true,
			xavPolCloFixture(
				"xfn_clop2",
				0,
				[]any{
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{14, 10, 7, -4},
					[]any{13, 10, 7},
					[]any{5, "ne", "rt_type_err"},
					[]any{1, 9, 7},
					[]any{2, 10, 9, 12},
					[]any{10, 10, 0},
					[]any{5, "ne", "rt_type_err"},
					[]any{2, 9, 7, 7},
					[]any{1, 10, 7},
					[]any{2, 0, 7, 4},
					[]any{59, 0},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
		[]any{
			"clo-pos-slot-reload-guard",
			true,
			xavPolCloFixture(
				"xfn_clop3",
				1,
				[]any{
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1},
					[]any{12, 4, 8},
					[]any{3, 5, -16, 7},
					[]any{2, 11, 5, -16},
					[]any{31, 11, 7},
					[]any{10, 11, 4},
					[]any{5, "ne", "rt_type_err"},
					[]any{2, 11, 5, -16},
					[]any{2, 11, 11, 12},
					[]any{10, 11, 1},
					[]any{5, "ne", "rt_type_err"},
					[]any{4, 7, 8},
					[]any{2, 10, 5, -16},
					[]any{2, 0, 10, 4},
					[]any{59, 0},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
		[]any{
			"clo-pos-label-single-jcc-pred",
			true,
			xavPolCloCross(
				"xfn_clop4",
				[]any{
					[]any{10, 7, 7},
					[]any{5, "ne", 7101},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
				7101,
			),
		},
		[]any{"clo-pos-label-fallthrough-only", true, xavPolCloCross("xfn_clop5", nil, 7102)},
		[]any{
			"clo-pos-slot-prespill-reg-guard",
			true,
			xavPolCloFixtureArgs(
				"xfn_clop6",
				1,
				[]any{[]any{4, 7, 7}, []any{4, 6, 7}},
				[]any{
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1},
					[]any{12, 4, 8},
					[]any{3, 5, -16, 7},
					[]any{14, 11, 7, -4},
					[]any{13, 11, 7},
					[]any{5, "ne", "rt_type_err"},
					[]any{2, 11, 7, 12},
					[]any{10, 11, 1},
					[]any{5, "ne", "rt_type_err"},
					[]any{1, 7, 6},
					[]any{2, 10, 5, -16},
					[]any{2, 0, 10, 4},
					[]any{59, 0},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
	}
}

// Negative closure-arity regressions (Opus-2 R82): a guard that may test another object proves nothing, so the
// dispatch may read all six argument registers.
// local
func xavPolNegCloCases() []any {
	return []any{
		[]any{
			"clo-neg-guard-source-rewritten",
			nil,
			xavPolCloFixture(
				"xfn_clon1",
				0,
				[]any{
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{14, 10, 7, -4},
					[]any{13, 10, 7},
					[]any{5, "ne", "rt_type_err"},
					[]any{1, 8, 7},
					[]any{2, 7, 8, 7},
					[]any{2, 10, 7, 12},
					[]any{10, 10, 0},
					[]any{5, "ne", "rt_type_err"},
					[]any{1, 10, 8},
					[]any{2, 0, 8, 4},
					[]any{59, 0},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"call-clobbered register passed in rcx to xfn_clon1f",
		},
		[]any{
			"clo-neg-slot-overwritten",
			nil,
			xavPolCloFixture(
				"xfn_clon2",
				1,
				[]any{
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1},
					[]any{12, 4, 8},
					[]any{3, 5, -16, 7},
					[]any{2, 11, 5, -16},
					[]any{2, 11, 11, 12},
					[]any{10, 11, 1},
					[]any{5, "ne", "rt_type_err"},
					[]any{2, 9, 7, 7},
					[]any{3, 5, -16, 9},
					[]any{4, 7, 8},
					[]any{2, 10, 5, -16},
					[]any{2, 0, 10, 4},
					[]any{59, 0},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"call-clobbered register passed in rcx to xfn_clon2f",
		},
		[]any{
			"clo-neg-slot-escaped-store",
			nil,
			xavPolCloFixture(
				"xfn_clon3",
				1,
				[]any{
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1},
					[]any{12, 4, 8},
					[]any{3, 5, -16, 7},
					[]any{2, 11, 5, -16},
					[]any{2, 11, 11, 12},
					[]any{10, 11, 1},
					[]any{5, "ne", "rt_type_err"},
					[]any{14, 2, 5, -16},
					[]any{2, 9, 7, 7},
					[]any{3, 2, 0, 9},
					[]any{4, 7, 8},
					[]any{2, 10, 5, -16},
					[]any{2, 0, 10, 4},
					[]any{59, 0},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"call-clobbered register passed in rcx to xfn_clon3f",
		},
		[]any{
			"clo-neg-slot-pop-push",
			nil,
			xavPolCloPopPush("xfn_clon4"),
			"call-clobbered register passed in rcx to xfn_clon4f",
		},
		[]any{
			"clo-neg-slot-pop-push-strict",
			true,
			xavPolCloPopPush("xfn_clon5"),
			"call-clobbered register passed in rcx to xfn_clon5f",
		},
		[]any{
			"clo-neg-slot-add-rsp-push",
			nil,
			xavPolCloAddRspPush("xfn_clon6"),
			"call-clobbered register passed in rcx to xfn_clon6f",
		},
		[]any{
			"clo-neg-slot-add-rsp-push-strict",
			true,
			xavPolCloAddRspPush("xfn_clon7"),
			"call-clobbered register passed in rcx to xfn_clon7f",
		},
		[]any{
			"clo-neg-slot-pop-push-imm",
			nil,
			xavPolCloSlotClob(
				"xfn_clon8",
				0,
				[]any{[]any{18, 5}, []any{1, 5, 4}, []any{20, 0}, []any{18, 7}},
				-16,
				[]any{[]any{19, 11}, []any{20, 4}},
			),
			"call-clobbered register passed in rcx to xfn_clon8f",
		},
		[]any{
			"clo-neg-slot-rbp-write",
			true,
			xavPolCloSlotClob(
				"xfn_clon9",
				0,
				[]any{[]any{18, 5}, []any{1, 5, 4}, []any{20, 0}, []any{18, 7}},
				-16,
				[]any{[]any{11, 5, 0}},
			),
			"call-clobbered register passed in rcx to xfn_clon9f",
		},
		[]any{
			"clo-neg-label-second-branch",
			nil,
			xavPolCloCross(
				"xfn_clon10",
				append(
					[]any{[]any{10, 7, 7}, []any{5, "ne", 7110}},
					append(
						xavPolCloOtherR8(),
						alCons([]any{7, 7103}, alCons([]any{0, 7110}, append(xavPolCloTagR8(), []any{[]any{7, 7103}}))),
					),
				),
				7103,
			),
			"call-clobbered register passed in rcx to xfn_clon10f",
		},
		[]any{
			"clo-neg-label-branch-and-fallthrough",
			nil,
			xavPolCloCross(
				"xfn_clon11",
				append(
					xavPolCloTagR8(),
					append([]any{[]any{10, 7, 7}, []any{5, "ne", 7104}}, xavPolCloOtherR8()),
				),
				7104,
			),
			"call-clobbered register passed in rcx to xfn_clon11f",
		},
		[]any{
			"clo-neg-label-jtbl-arm",
			nil,
			xavPolCloCrossJt(
				"xfn_clon13",
				append(
					xavPolCloTagR8(),
					append(
						[]any{[]any{10, 7, 7}, []any{5, "ne", 7106}},
						append(
							xavPolCloOtherR8(),
							[]any{[]any{4, 0, 1}, []any{15, 11, "xjtbl_clon13"}, []any{44, 11, 11, 0}, []any{60, 11}},
						),
					),
				),
				7106,
				[]any{[]any{"xjtbl_clon13", ".L#7106", ".L#7106"}},
			),
			"call-clobbered register passed in rcx to xfn_clon13f",
		},
		[]any{
			"clo-neg-label-key-alias-branch",
			nil,
			xavPolCloCross(
				"xfn_clon15",
				append(
					xavPolCloTagR8(),
					append(
						[]any{[]any{10, 7, 7}, []any{5, "ne", 7108}},
						append(xavPolCloOtherR8(), []any{[]any{7, ".L#7108"}}),
					),
				),
				7108,
			),
			"call-clobbered register passed in rcx to xfn_clon15f",
		},
		[]any{
			"clo-neg-label-lea-rip",
			nil,
			xavPolCloCross(
				"xfn_clon14",
				append(
					xavPolCloTagR8(),
					append(
						[]any{[]any{10, 7, 7}, []any{5, "ne", 7107}},
						append(
							xavPolCloOtherR8(),
							[]any{[]any{15, 11, 7107}, []any{4, 0, 7}, []any{1, 4, 5}, []any{19, 5}, []any{21}},
						),
					),
				),
				7107,
			),
			"call-clobbered register passed in rcx to xfn_clon14f",
		},
		[]any{
			"clo-neg-label-guard-taken-edge",
			nil,
			xavPolCloFixture(
				"xfn_clon12",
				0,
				[]any{
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{1, 8, 7},
					[]any{14, 10, 7, -4},
					[]any{13, 10, 7},
					[]any{5, "ne", "rt_type_err"},
					[]any{2, 10, 7, 12},
					[]any{10, 10, 0},
					[]any{5, "ne", 7105},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, 7105},
					[]any{1, 10, 8},
					[]any{2, 0, 8, 4},
					[]any{59, 0},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"call-clobbered register passed in rcx to xfn_clon12f",
		},
		[]any{
			"clo-neg-slot-prespill-reg-clobber",
			nil,
			xavPolCloFixtureArgs(
				"xfn_clon16",
				1,
				[]any{[]any{4, 7, 7}, []any{4, 6, 7}},
				[]any{
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1},
					[]any{12, 4, 8},
					[]any{14, 11, 7, -4},
					[]any{13, 11, 7},
					[]any{5, "ne", "rt_type_err"},
					[]any{3, 5, -16, 7},
					[]any{1, 7, 6},
					[]any{2, 11, 7, 12},
					[]any{10, 11, 1},
					[]any{5, "ne", "rt_type_err"},
					[]any{2, 10, 5, -16},
					[]any{2, 0, 10, 4},
					[]any{59, 0},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"call-clobbered register passed in rcx to xfn_clon16f",
		},
		[]any{
			"clo-neg-slot-prespill-slot-overwrite",
			nil,
			xavPolCloFixtureArgs(
				"xfn_clon17",
				1,
				[]any{[]any{4, 7, 7}, []any{4, 6, 7}},
				[]any{
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1},
					[]any{12, 4, 8},
					[]any{3, 5, -16, 7},
					[]any{14, 11, 6, -4},
					[]any{13, 11, 6},
					[]any{5, "ne", "rt_type_err"},
					[]any{2, 11, 7, 12},
					[]any{10, 11, 1},
					[]any{5, "ne", "rt_type_err"},
					[]any{3, 5, -16, 6},
					[]any{1, 7, 6},
					[]any{2, 10, 5, -16},
					[]any{2, 0, 10, 4},
					[]any{59, 0},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"call-clobbered register passed in rcx to xfn_clon17f",
		},
	}
}

// Positive regressions for x86-64 compact callee-save frames, module-local no-alloc calls, and verifier IPRA.
// Every fixture runs under both Tier A and Tier B (`--strict-unpriv`) via `xav-run-pol-pos-loop`.
// local
func xavPolPosS1Cases() []any {
	leafOk := []any{
		"xfn_s1p_leaf",
		0,
		80,
		true,
		[]any{[]any{0, "xfn_s1p_leaf"}, []any{1, 0, 7}, []any{11, 0, 1}, []any{21}},
	}
	return []any{
		[]any{
			"s1-pos-compact-cs-local-ipra-sib",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1p1",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1p1"},
							[]any{1, 10, 7},
							[]any{28, 6, 6},
							[]any{5, "e", 90},
							[]any{18, 3},
							[]any{1, 3, 2},
							[]any{9, "xfn_s1p_leaf"},
							[]any{188, 10, 3, 0},
							[]any{19, 3},
							[]any{21},
							[]any{0, 90},
							[]any{4, 0, -1},
							[]any{21},
						},
					},
					leafOk,
				},
			),
		},
		[]any{
			"s1-pos-compact-4cs-r12-sub8",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1p2",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1p2"},
							[]any{18, 3},
							[]any{18, 14},
							[]any{18, 15},
							[]any{18, 12},
							[]any{12, 4, 8},
							[]any{1, 3, 7},
							[]any{1, 14, 6},
							[]any{1, 15, 2},
							[]any{1, 12, 1},
							[]any{9, "xfn_s1p_leaf"},
							[]any{23, 0, 12},
							[]any{23, 0, 3},
							[]any{23, 0, 14},
							[]any{23, 0, 15},
							[]any{11, 4, 8},
							[]any{19, 12},
							[]any{19, 15},
							[]any{19, 14},
							[]any{19, 3},
							[]any{21},
						},
					},
					leafOk,
				},
			),
		},
		[]any{
			"s1-pos-unframed-sub8-local-call",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1p3",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1p3"},
							[]any{12, 4, 8},
							[]any{1, 9, 6},
							[]any{9, "xfn_s1p_leaf"},
							[]any{23, 0, 9},
							[]any{11, 4, 8},
							[]any{21},
						},
					},
					leafOk,
				},
			),
		},
		[]any{
			"s1-pos-framed-nhr-calls-compact-r12",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1p4",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1p4"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 1515870755},
							[]any{12, 4, 24},
							[]any{3, 5, -16, 12},
							[]any{3, 5, -24, 13},
							[]any{4, 12, 40},
							[]any{4, 13, 8},
							[]any{9, "xfn_s1p4_sub"},
							[]any{23, 0, 12},
							[]any{23, 0, 13},
							[]any{2, 12, 5, -16},
							[]any{2, 13, 5, -24},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_s1p4_sub",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1p4_sub"},
							[]any{18, 12},
							[]any{1, 12, 7},
							[]any{1, 0, 12},
							[]any{19, 12},
							[]any{21},
						},
					},
				},
			),
		},
		[]any{
			"s1-pos-guarded-framed-nhr-calls-guarded-framed-nhr",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1p4b",
						0,
						112,
						nil,
						[]any{
							[]any{0, "xfn_s1p4b"},
							[]any{70, 11, 504},
							[]any{22, 4, 11},
							[]any{5, "be", "rt_sb_stack_err"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 1515870752},
							[]any{12, 4, 24},
							[]any{3, 5, -16, 12},
							[]any{4, 12, 40},
							[]any{9, "xfn_s1p4b_sub"},
							[]any{23, 0, 12},
							[]any{2, 12, 5, -16},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_s1p4b_sub",
						0,
						112,
						nil,
						[]any{
							[]any{0, "xfn_s1p4b_sub"},
							[]any{70, 11, 504},
							[]any{22, 4, 11},
							[]any{5, "be", "rt_sb_stack_err"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 1515870755},
							[]any{12, 4, 24},
							[]any{3, 5, -16, 12},
							[]any{3, 5, -24, 13},
							[]any{4, 12, 1},
							[]any{4, 13, 2},
							[]any{1, 0, 12},
							[]any{23, 0, 13},
							[]any{2, 12, 5, -16},
							[]any{2, 13, 5, -24},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
				},
			),
		},
		[]any{
			"s1-pos-guarded-framed-nhr-setcc-zext",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1p4c",
						0,
						112,
						nil,
						[]any{
							[]any{0, "xfn_s1p4c"},
							[]any{70, 11, 504},
							[]any{22, 4, 11},
							[]any{5, "be", "rt_sb_stack_err"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 1515870755},
							[]any{12, 4, 24},
							[]any{3, 5, -16, 12},
							[]any{3, 5, -24, 13},
							[]any{28, 7, 7},
							[]any{140, "e", 13},
							[]any{141, 13},
							[]any{1, 0, 13},
							[]any{2, 12, 5, -16},
							[]any{2, 13, 5, -24},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
				},
			),
		},
		[]any{
			"s1-pos-guarded-framed-nhr-join-both-write",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1p4d",
						0,
						112,
						nil,
						[]any{
							[]any{0, "xfn_s1p4d"},
							[]any{70, 11, 504},
							[]any{22, 4, 11},
							[]any{5, "be", "rt_sb_stack_err"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 1515870755},
							[]any{12, 4, 24},
							[]any{3, 5, -16, 12},
							[]any{3, 5, -24, 13},
							[]any{28, 7, 7},
							[]any{5, "e", 91},
							[]any{140, "ne", 13},
							[]any{141, 13},
							[]any{7, 92},
							[]any{0, 91},
							[]any{4, 13, 2},
							[]any{7, 92},
							[]any{0, 92},
							[]any{1, 0, 13},
							[]any{2, 12, 5, -16},
							[]any{2, 13, 5, -24},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
				},
			),
		},
		[]any{
			"s1-pos-ipra-clean-preserves-r8-load",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1p5",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1p5"},
							[]any{12, 4, 8},
							[]any{1, 8, 7},
							[]any{9, "xfn_s1p5_clean"},
							[]any{2, 0, 8, 0},
							[]any{11, 4, 8},
							[]any{21},
						},
					},
					[]any{
						"xfn_s1p5_clean",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_s1p5_clean"}, []any{4, 0, 2}, []any{21}},
					},
				},
			),
		},
		[]any{
			"s1-pos-ipra-no-tc-leaf-preserves-r8",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1p6",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1p6"},
							[]any{12, 4, 8},
							[]any{1, 8, 7},
							[]any{9, "xfn_s1p6_leaf"},
							[]any{2, 0, 8, 0},
							[]any{11, 4, 8},
							[]any{21},
						},
					},
					[]any{"xfn_s1p6_leaf", 0, 80, true, []any{[]any{0, "xfn_s1p6_leaf"}, []any{4, 0, 7}, []any{21}}},
				},
			),
		},
		[]any{
			"s1-pos-jtbl-ubnd-without-ipra-call",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1p7",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1p7"},
							[]any{12, 4, 8},
							[]any{1, 8, 7},
							[]any{31, 8, 1},
							[]any{15, 11, "xjtbl_s1p7"},
							[]any{44, 11, 11, 8},
							[]any{60, 11},
							[]any{0, "xjta_s1p7"},
							[]any{11, 4, 8},
							[]any{4, 0, 1},
							[]any{21},
							[]any{0, "xjtd_s1p7"},
							[]any{11, 4, 8},
							[]any{4, 0, 2},
							[]any{21},
						},
						[]any{[]any{"xjtbl_s1p7", "xjta_s1p7", "xjtd_s1p7"}},
					},
				},
			),
		},
	}
}

// Negative security regressions attacking compact callee-save frames and unframed local-call rules.
// Field 2 (`t`) runs each case in Tier B (`--strict-unpriv`) to match the S1 positive controls (`S1-P1..S1-P7`).
// local
func xavPolNegS1FrameCases() []any {
	leafOk := []any{"xfn_s1nf_leaf", 0, 80, true, []any{[]any{0, "xfn_s1nf_leaf"}, []any{4, 0, 1}, []any{21}}}
	return []any{
		[]any{
			"s1-neg-compact-mismatched-pop-order",
			true,
			xavPolDump(
				"xfn_s1n1",
				0,
				[]any{
					[]any{0, "xfn_s1n1"},
					[]any{18, 3},
					[]any{18, 14},
					[]any{4, 3, 1},
					[]any{4, 14, 2},
					[]any{19, 3},
					[]any{19, 14},
					[]any{21},
				},
			),
			"R3/R4 violation: compact pop reg mismatch for saved callee-saved slot",
		},
		[]any{
			"s1-neg-compact-pop-wrong-reg",
			true,
			xavPolDump(
				"xfn_s1n2",
				0,
				[]any{[]any{0, "xfn_s1n2"}, []any{18, 3}, []any{4, 3, 1}, []any{19, 0}, []any{21}},
			),
			"R3/R4 violation: compact pop reg mismatch for saved callee-saved slot",
		},
		[]any{
			"s1-neg-compact-overwrite-save-slot",
			true,
			xavPolDump(
				"xfn_s1n3",
				0,
				[]any{
					[]any{0, "xfn_s1n3"},
					[]any{18, 3},
					[]any{3, 4, 0, 7},
					[]any{4, 3, 1},
					[]any{19, 3},
					[]any{21},
				},
			),
			"R3/R4 write overwrites saved callee-saved register slot",
		},
		[]any{
			"s1-neg-compact-add-rsp-skip-save",
			true,
			xavPolDump(
				"xfn_s1n4",
				0,
				[]any{[]any{0, "xfn_s1n4"}, []any{18, 3}, []any{4, 3, 1}, []any{11, 4, 8}, []any{21}},
			),
			"invalid add rsp, 8",
		},
		[]any{
			"s1-neg-compact-stack-underflow",
			true,
			xavPolDump(
				"xfn_s1n5",
				0,
				[]any{[]any{0, "xfn_s1n5"}, []any{18, 3}, []any{19, 3}, []any{19, 0}, []any{21}},
			),
			"pop underflow (rsp > 0)",
		},
		[]any{
			"s1-neg-compact-unpopped-ret",
			true,
			xavPolDump("xfn_s1n6", 0, []any{[]any{0, "xfn_s1n6"}, []any{18, 3}, []any{4, 3, 1}, []any{21}}),
			"R3 violation: ret with non-zero rsp=-8",
		},
		[]any{
			"s1-neg-compact-write-after-pop",
			true,
			xavPolDump(
				"xfn_s1n7",
				0,
				[]any{[]any{0, "xfn_s1n7"}, []any{18, 3}, []any{19, 3}, []any{4, 3, 1}, []any{21}},
			),
			"R3/R4 violation: write to unsaved callee-saved reg rbx",
		},
		[]any{
			"s1-neg-compact-merge-mismatch",
			true,
			xavPolDump(
				"xfn_s1n8",
				0,
				[]any{
					[]any{0, "xfn_s1n8"},
					[]any{28, 7, 7},
					[]any{5, "e", 80},
					[]any{18, 3},
					[]any{7, 81},
					[]any{0, 80},
					[]any{18, 0},
					[]any{0, 81},
					[]any{19, 0},
					[]any{21},
				},
			),
			"MIR frame state mismatch at merge",
		},
		[]any{
			"s1-neg-compact-push-rbp-after-cs",
			true,
			xavPolDump(
				"xfn_s1n9",
				0,
				[]any{
					[]any{0, "xfn_s1n9"},
					[]any{18, 3},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1515870755},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{19, 3},
					[]any{21},
				},
			),
			"non-canonical push rbp",
		},
		[]any{
			"s1-neg-compact-r12-alloc-before-dirty",
			true,
			xavPolDump(
				"xfn_s1n10",
				0,
				[]any{
					[]any{0, "xfn_s1n10"},
					[]any{18, 12},
					[]any{4, 12, 9},
					[]any{4, 7, 16},
					[]any{9, "rt_alloc"},
					[]any{19, 12},
					[]any{21},
				},
			),
			"R4 violation: unframed push of heap register r12 outside no-heap-regs function",
		},
		[]any{
			"s1-neg-framed-nhr-alloc-before-dirty",
			true,
			xavPolDump(
				"xfn_s1n10b",
				0,
				[]any{
					[]any{0, "xfn_s1n10b"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1515870755},
					[]any{12, 4, 24},
					[]any{3, 5, -16, 12},
					[]any{3, 5, -24, 13},
					[]any{4, 7, 16},
					[]any{9, "rt_alloc"},
					[]any{2, 12, 5, -16},
					[]any{2, 13, 5, -24},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"xfn_s1n10b@3: R4 violation: no-heap-regs frame header push-i 1515870755 outside no-heap-regs function",
		},
		[]any{
			"s1-neg-compact-r12-nursery-bump-before-save",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1n11",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_s1n11"}, []any{11, 12, 16}, []any{18, 12}, []any{19, 12}, []any{21}},
					},
				},
			),
			"unauthorized write to nursery pointer r12",
		},
		[]any{
			"s1-neg-unframed-unaligned-call-0",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1n12",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_s1n12"}, []any{9, "xfn_s1nf_leaf"}, []any{21}},
					},
					leafOk,
				},
			),
			"unaligned rsp=0 at unframed call",
		},
		[]any{
			"s1-neg-unframed-unaligned-call-16",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1n13",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1n13"},
							[]any{18, 3},
							[]any{18, 14},
							[]any{9, "xfn_s1nf_leaf"},
							[]any{19, 14},
							[]any{19, 3},
							[]any{21},
						},
					},
					leafOk,
				},
			),
			"unaligned rsp=-16 at unframed call",
		},
		[]any{
			"s1-neg-unframed-external-call-strict",
			true,
			xavPolDump(
				"xfn_s1n14",
				0,
				[]any{
					[]any{0, "xfn_s1n14"},
					[]any{12, 4, 8},
					[]any{9, "xfn_s1n14_ext"},
					[]any{11, 4, 8},
					[]any{21},
				},
			),
			"forbidden cross-unit call/jump under --strict-unpriv: xfn_s1n14_ext",
		},
		[]any{
			"s1-neg-unframed-alloc-local-call",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1n15",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1n15"},
							[]any{12, 4, 8},
							[]any{9, "xfn_s1n15_alloc"},
							[]any{11, 4, 8},
							[]any{21},
						},
					},
					[]any{
						"xfn_s1n15_alloc",
						1,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1n15_alloc"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 1},
							[]any{20, 7},
							[]any{4, 7, 24},
							[]any{9, "rt_alloc"},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
				},
			),
			"R4 violation: GC-capable call xfn_s1n15_alloc without counted frame header",
		},
	}
}

// Negative security regressions attacking IPRA clobber summaries, SIB provenance, and call-clobber soundness.
// local
func xavPolNegS1IpraCases() []any {
	return []any{
		[]any{
			"s1-neg-ipra-clobbered-ptr-deref",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1n16",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1n16"},
							[]any{12, 4, 8},
							[]any{1, 8, 7},
							[]any{9, "xfn_s1n16_leaf"},
							[]any{2, 0, 8, 0},
							[]any{11, 4, 8},
							[]any{21},
						},
					},
					[]any{
						"xfn_s1n16_leaf",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_s1n16_leaf"}, []any{4, 8, 0}, []any{4, 0, 1}, []any{21}},
					},
				},
			),
			"memory access through call-clobbered register r8",
		},
		[]any{
			"s1-neg-ipra-transitive-clobber-sib",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1n17",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1n17"},
							[]any{12, 4, 8},
							[]any{1, 10, 7},
							[]any{1, 8, 6},
							[]any{9, "xfn_s1n17_a"},
							[]any{188, 10, 8, 0},
							[]any{11, 4, 8},
							[]any{21},
						},
					},
					[]any{"xfn_s1n17_a", 0, 80, true, []any{[]any{0, "xfn_s1n17_a"}, []any{7, "xfn_s1n17_b"}}},
					[]any{
						"xfn_s1n17_b",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_s1n17_b"}, []any{4, 8, 99}, []any{4, 0, 1}, []any{21}},
					},
				},
			),
			"SIB store through call-clobbered register",
		},
		[]any{
			"s1-neg-ipra-implicit-rdx-clobber-sib",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1n18",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1n18"},
							[]any{12, 4, 8},
							[]any{1, 10, 7},
							[]any{1, 2, 6},
							[]any{9, "xfn_s1n18_mul"},
							[]any{187, 0, 10, 2},
							[]any{11, 4, 8},
							[]any{21},
						},
					},
					[]any{
						"xfn_s1n18_mul",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_s1n18_mul"}, []any{1, 0, 7}, []any{63, 7}, []any{21}},
					},
				},
			),
			"SIB load through call-clobbered register",
		},
		[]any{
			"s1-neg-ipra-frame-ptr-sib-launder",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1n19",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1n19"},
							[]any{18, 3},
							[]any{1, 3, 7},
							[]any{1, 10, 4},
							[]any{9, "xfn_s1n19_leaf"},
							[]any{188, 3, 10, 0},
							[]any{19, 3},
							[]any{21},
						},
					},
					[]any{
						"xfn_s1n19_leaf",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_s1n19_leaf"}, []any{4, 0, 1}, []any{21}},
					},
				},
			),
			"forbidden SIB store with frame-derived index",
		},
		[]any{
			"s1-neg-ipra-dead-not-revived-by-leaf",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1n20",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1n20"},
							[]any{12, 4, 8},
							[]any{1, 8, 7},
							[]any{9, "xfn_s1n20_clob"},
							[]any{9, "xfn_s1n20_clean"},
							[]any{2, 0, 8, 0},
							[]any{11, 4, 8},
							[]any{21},
						},
					},
					[]any{
						"xfn_s1n20_clob",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_s1n20_clob"}, []any{4, 8, 1}, []any{4, 0, 1}, []any{21}},
					},
					[]any{
						"xfn_s1n20_clean",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_s1n20_clean"}, []any{4, 0, 2}, []any{21}},
					},
				},
			),
			"memory access through call-clobbered register r8",
		},
		[]any{
			"s1-neg-ipra-noop-leaf-rax-frame-launder",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1n21",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1n21"},
							[]any{12, 4, 8},
							[]any{1, 0, 4},
							[]any{9, "xfn_s1n21_noop"},
							[]any{11, 4, 8},
							[]any{21},
						},
					},
					[]any{"xfn_s1n21_noop", 0, 80, true, []any{[]any{0, "xfn_s1n21_noop"}, []any{21}}},
				},
			),
			"frame pointer passed in rax to xfn_s1n21_noop",
		},
		[]any{
			"s1-neg-ipra-tc-callee-no-narrow",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1n22",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1n22"},
							[]any{12, 4, 8},
							[]any{1, 8, 7},
							[]any{9, "xfn_s1n22_tc"},
							[]any{2, 0, 8, 0},
							[]any{11, 4, 8},
							[]any{21},
						},
					},
					[]any{
						"xfn_s1n22_tc",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_s1n22_tc"}, []any{70, 11, 0}, []any{4, 0, 7}, []any{21}},
					},
				},
			),
			"memory access through call-clobbered register r8",
		},
		[]any{
			"s1-neg-ipra-vzeroupper-no-narrow",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1n39",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1n39"},
							[]any{12, 4, 8},
							[]any{1, 8, 7},
							[]any{9, "xfn_s1n39_vz"},
							[]any{2, 0, 8, 0},
							[]any{11, 4, 8},
							[]any{21},
						},
					},
					[]any{
						"xfn_s1n39_vz",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_s1n39_vz"}, []any{105}, []any{4, 0, 7}, []any{21}},
					},
				},
			),
			"memory access through call-clobbered register r8",
		},
		[]any{
			"s1-neg-ipra-cross-block-jtbl",
			true,
			xavPolJtblDump(
				"xfn_s1n40",
				0,
				[]any{
					[]any{0, "xfn_s1n40"},
					[]any{31, 7, 1},
					[]any{15, 11, "xjtbl_s1n40"},
					[]any{44, 11, 11, 7},
					[]any{0, 90},
					[]any{60, 11},
					[]any{0, "xjta_s1n40"},
					[]any{4, 0, 1},
					[]any{21},
					[]any{0, "xjtd_s1n40"},
					[]any{4, 0, 2},
					[]any{21},
				},
				[]any{[]any{"xjtbl_s1n40", "xjta_s1n40", "xjtd_s1n40"}},
			),
			"forbidden indirect jmp-r to local code label",
		},
		[]any{
			"s1-neg-ipra-ubnds-cleared-across-call",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1n41",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1n41"},
							[]any{12, 4, 8},
							[]any{1, 8, 7},
							[]any{31, 8, 1},
							[]any{9, "xfn_s1n41_leaf"},
							[]any{15, 11, "xjtbl_s1n41"},
							[]any{44, 11, 11, 8},
							[]any{60, 11},
							[]any{0, "xjta_s1n41"},
							[]any{11, 4, 8},
							[]any{4, 0, 1},
							[]any{21},
							[]any{0, "xjtd_s1n41"},
							[]any{11, 4, 8},
							[]any{4, 0, 2},
							[]any{21},
						},
						[]any{[]any{"xjtbl_s1n41", "xjta_s1n41", "xjtd_s1n41"}},
					},
					[]any{
						"xfn_s1n41_leaf",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_s1n41_leaf"}, []any{4, 0, 7}, []any{21}},
					},
				},
			),
			"not proven in [0, 2)",
		},
	}
}

// R2 adversarial hardening negatives covering H-new-1 (compact tk=2 traps), C1 (push/pop/push and dead-block pop),
// R2-H1 (compact calling rt-nhr-safe helpers directly/transitively), and R2-M1 (arbitrary framed spill & compact read).
// local
func xavPolNegS1R2Cases() []any {
	return []any{
		[]any{
			"s1-neg-r2-compact-direct-tk2-trap",
			true,
			xavPolDump(
				"xfn_s1n42",
				0,
				[]any{
					[]any{0, "xfn_s1n42"},
					[]any{18, 12},
					[]any{4, 12, 9},
					[]any{9, "rt_type_err"},
					[]any{19, 12},
					[]any{21},
				},
			),
			"R4 violation: unframed push of heap register r12 outside no-heap-regs function",
		},
		[]any{
			"s1-neg-r2-compact-calls-tk2-sibling",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1n42b",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1n42b"},
							[]any{18, 12},
							[]any{4, 12, 9},
							[]any{9, "xfn_s1n42b_te"},
							[]any{19, 12},
							[]any{21},
						},
					},
					[]any{"xfn_s1n42b_te", 0, 80, true, []any{[]any{0, "xfn_s1n42b_te"}, []any{7, "rt_type_err"}}},
				},
			),
			"R4 violation: unframed push of heap register r12 outside no-heap-regs function",
		},
		[]any{
			"s1-neg-r3-b1-framed-calls-compact-tk2-pruned",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1n42c_top",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1n42c_top"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 1515870755},
							[]any{12, 4, 24},
							[]any{3, 5, -16, 12},
							[]any{3, 5, -24, 13},
							[]any{4, 12, 1},
							[]any{9, "xfn_s1n42c_mid"},
							[]any{2, 12, 5, -16},
							[]any{2, 13, 5, -24},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_s1n42c_mid",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1n42c_mid"},
							[]any{18, 12},
							[]any{4, 12, 2},
							[]any{9, "xfn_s1n42c_bot"},
							[]any{19, 12},
							[]any{21},
						},
					},
					[]any{
						"xfn_s1n42c_bot",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1n42c_bot"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 1515870752},
							[]any{12, 4, 24},
							[]any{3, 5, -16, 12},
							[]any{7, "rt_type_err"},
						},
					},
				},
			),
			"xfn_s1n42c_top@3: R4 violation: no-heap-regs frame header push-i 1515870755 outside no-heap-regs function",
		},
		[]any{
			"s1-neg-r2-compact-push-pop-push-r12",
			true,
			xavPolDump(
				"xfn_s1n43",
				0,
				[]any{
					[]any{0, "xfn_s1n43"},
					[]any{18, 12},
					[]any{19, 12},
					[]any{18, 12},
					[]any{4, 12, 1},
					[]any{19, 0},
					[]any{21},
				},
			),
			"R3/R4 violation: compact pop reg mismatch for saved callee-saved slot",
		},
		[]any{
			"s1-neg-r2-compact-dead-block-pop-r12",
			true,
			xavPolDump(
				"xfn_s1n44",
				0,
				[]any{
					[]any{0, "xfn_s1n44"},
					[]any{18, 12},
					[]any{4, 12, 1},
					[]any{19, 0},
					[]any{21},
					[]any{0, 90},
					[]any{19, 12},
					[]any{21},
				},
			),
			"R3/R4 violation: compact pop reg mismatch for saved callee-saved slot",
		},
		[]any{
			"s1-neg-r2-compact-calls-rt-nhr-safe-sibling",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_s1n45",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1n45"},
							[]any{18, 12},
							[]any{4, 12, 9},
							[]any{9, "xfn_s1n45_car"},
							[]any{19, 12},
							[]any{21},
						},
					},
					[]any{
						"xfn_s1n45_car",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_s1n45_car"},
							[]any{12, 4, 8},
							[]any{9, "rt_b_car"},
							[]any{11, 4, 8},
							[]any{21},
						},
					},
				},
			),
			"R4 violation: unframed push of heap register r12 outside no-heap-regs function",
		},
		[]any{
			"s1-neg-r2-compact-direct-rt-nhr-safe",
			true,
			xavPolDump(
				"xfn_s1n45b",
				0,
				[]any{
					[]any{0, "xfn_s1n45b"},
					[]any{18, 12},
					[]any{4, 12, 9},
					[]any{9, "rt_b_car"},
					[]any{19, 12},
					[]any{21},
				},
			),
			"R4 violation: unframed push of heap register r12 outside no-heap-regs function",
		},
		[]any{
			"s1-neg-r2-framed-arbitrary-r12-spill",
			true,
			xavPolDump(
				"xfn_s1n46",
				0,
				[]any{
					[]any{0, "xfn_s1n46"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1515870752},
					[]any{12, 4, 40},
					[]any{3, 5, -32, 12},
					[]any{2, 0, 5, -32},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"R4 violation: read of unsaved/uninitialized heap reg r12 in no-heap-regs function",
		},
		[]any{
			"s1-neg-r2-compact-read-saved-r12-slot",
			true,
			xavPolDump(
				"xfn_s1n47",
				0,
				[]any{[]any{0, "xfn_s1n47"}, []any{18, 12}, []any{2, 0, 4, 0}, []any{19, 12}, []any{21}},
			),
			"R4 violation: unframed read of saved heap-register slot",
		},
		[]any{
			"s1-neg-r3-compact-read-saved-r13-slot-off8",
			true,
			xavPolDump(
				"xfn_s1n47b",
				0,
				[]any{
					[]any{0, "xfn_s1n47b"},
					[]any{18, 13},
					[]any{18, 3},
					[]any{2, 0, 4, 8},
					[]any{19, 3},
					[]any{19, 13},
					[]any{21},
				},
			),
			"R4 violation: unframed read of saved heap-register slot",
		},
		[]any{
			"s1-neg-r2-unframed-push-r12-pop-rax-leak",
			true,
			xavPolDump("xfn_s1n48", 0, []any{[]any{0, "xfn_s1n48"}, []any{18, 12}, []any{19, 0}, []any{21}}),
			"R4 violation: unframed push of heap register r12 outside no-heap-regs function",
		},
	}
}

// Positive ISR callee-save exemption regressions: saving/reloading caller-saved GPRs (never rax, zero gs: ops) in
// entry block / epilogue tail does not mark those registers live-on-entry for callers.
// local
func xavPolPosIsrCases() []any {
	return []any{
		[]any{
			"isr-pos-save-reload-caller-saved",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_isrp1a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_isrp1a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{4, 7, 7},
							[]any{4, 6, 7},
							[]any{9, "rt_b_cons"},
							[]any{4, 7, 8},
							[]any{9, "xfn_isrp1b"},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_isrp1b",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_isrp1b"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{12, 4, 24},
							[]any{3, 5, -16, 1},
							[]any{3, 5, -24, 2},
							[]any{3, 5, -32, 10},
							[]any{1, 0, 7},
							[]any{2, 1, 5, -16},
							[]any{2, 2, 5, -24},
							[]any{2, 10, 5, -32},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
				},
			),
		},
	}
}

// Build one x86-64 negative case where caller passes `rsp` in exempt GPR `(reg . rname)` and callee tries to launder
// the saved slot via `pop rcx` before epilogue reload.
// local
func xavPolNegIsrPopFpCases(regs []any) []any {
	if (regs == nil) {
		return nil
	} else {
		r := alHead(alHead(regs))
		rn := alTail(alHead(regs))
		fa := alCat("xfn_isrfpa_", rn)
		fb := alCat("xfn_isrfpb_", rn)
		popR := func() any { if (r == 1) { return 2 }; return 1 }()
		return alCons([]any{
			alCat("isr-neg-pop-fp-", rn),
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						fa,
						0,
						80,
						true,
						[]any{
							[]any{0, fa},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{12, 4, 8},
							[]any{1, r, 4},
							[]any{9, fb},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						fb,
						0,
						80,
						true,
						[]any{
							[]any{0, fb},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{12, 4, 16},
							[]any{3, 5, -16, r},
							[]any{19, popR},
							[]any{4, 6, 4919},
							[]any{3, popR, 16, 6},
							[]any{4, 0, 7},
							[]any{2, r, 5, -16},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
				},
			),
			func() any { if (r == 10) { return alCat("function ", fb, " reads r10 as its closure environment") }; return alCat("frame pointer passed in ", rn, " to ", fb) }(),
		}, xavPolNegIsrPopFpCases(alTail(regs)))
	}
}

// Negative ISR callee-save exemption regressions: rax, multi-value (gs:[216]), and pop laundering of r10 and frame
// pointers across all 8 exempt GPRs must never bypass liveness checks.
// local
func xavPolNegIsrCases() []any {
	return append(
		[]any{
			[]any{
				"isr-neg-save-reload-rax",
				true,
				xavPolFnsDump(
					[]any{
						[]any{
							"xfn_isrn1a",
							0,
							80,
							true,
							[]any{
								[]any{0, "xfn_isrn1a"},
								[]any{18, 5},
								[]any{1, 5, 4},
								[]any{20, 0},
								[]any{12, 4, 8},
								[]any{1, 0, 4},
								[]any{9, "xfn_isrn1b"},
								[]any{1, 7, 0},
								[]any{1, 6, 0},
								[]any{9, "rt_b_cons"},
								[]any{1, 4, 5},
								[]any{19, 5},
								[]any{21},
							},
						},
						[]any{
							"xfn_isrn1b",
							0,
							80,
							true,
							[]any{
								[]any{0, "xfn_isrn1b"},
								[]any{18, 5},
								[]any{1, 5, 4},
								[]any{20, 0},
								[]any{12, 4, 8},
								[]any{3, 5, -16, 0},
								[]any{2, 0, 5, -16},
								[]any{1, 4, 5},
								[]any{19, 5},
								[]any{21},
							},
						},
					},
				),
				"frame pointer passed in rax to xfn_isrn1b",
			},
			[]any{
				"isr-neg-save-reload-mv-rdx",
				true,
				xavPolFnsDump(
					[]any{
						[]any{
							"xfn_isrn2a",
							0,
							80,
							true,
							[]any{
								[]any{0, "xfn_isrn2a"},
								[]any{18, 5},
								[]any{1, 5, 4},
								[]any{20, 0},
								[]any{12, 4, 8},
								[]any{1, 2, 4},
								[]any{9, "xfn_isrn2b"},
								[]any{1, 7, 0},
								[]any{1, 6, 2},
								[]any{9, "rt_b_cons"},
								[]any{1, 4, 5},
								[]any{19, 5},
								[]any{21},
							},
						},
						[]any{
							"xfn_isrn2b",
							0,
							80,
							true,
							[]any{
								[]any{0, "xfn_isrn2b"},
								[]any{18, 5},
								[]any{1, 5, 4},
								[]any{20, 0},
								[]any{12, 4, 8},
								[]any{3, 5, -16, 2},
								[]any{4, 2, 8},
								[]any{4, 0, 8},
								[]any{4, 11, 2},
								[]any{71, 216, 11},
								[]any{14, 11, 5, 16},
								[]any{71, 224, 11},
								[]any{2, 2, 5, -16},
								[]any{1, 4, 5},
								[]any{19, 5},
								[]any{21},
							},
						},
					},
				),
				"frame pointer passed in rdx to xfn_isrn2b",
			},
			[]any{
				"isr-neg-pop-r10-clo",
				true,
				xavPolFnsDump(
					[]any{
						[]any{
							"xfn_isrn3a",
							0,
							80,
							true,
							[]any{
								[]any{0, "xfn_isrn3a"},
								[]any{18, 5},
								[]any{1, 5, 4},
								[]any{20, 0},
								[]any{4, 10, 4096},
								[]any{9, "xfn_isrn3b"},
								[]any{4, 0, 7},
								[]any{1, 4, 5},
								[]any{19, 5},
								[]any{21},
							},
						},
						[]any{
							"xfn_isrn3b",
							0,
							80,
							true,
							[]any{
								[]any{0, "xfn_isrn3b"},
								[]any{18, 5},
								[]any{1, 5, 4},
								[]any{20, 0},
								[]any{12, 4, 16},
								[]any{3, 5, -16, 10},
								[]any{19, 1},
								[]any{2, 2, 1, 36},
								[]any{4, 0, 7},
								[]any{2, 10, 5, -16},
								[]any{1, 4, 5},
								[]any{19, 5},
								[]any{21},
							},
						},
					},
				),
				"reads r10",
			},
		},
		xavPolNegIsrPopFpCases(
			[]any{
				alCons(1, "rcx"),
				alCons(2, "rdx"),
				alCons(6, "rsi"),
				alCons(7, "rdi"),
				alCons(8, "r8"),
				alCons(9, "r9"),
				alCons(10, "r10"),
				alCons(11, "r11"),
			},
		),
	)
}

// Positive regressions for the three sound IR-verifier refinements: (a) `and r, imm; je` zero-equality refinement,
// (b) aligned 8-byte `movsd` store overwriting a `'clob` spill slot, and (c) signed `cmp r, imm; jcc` proving `r != 7`
// clearing nil-only `nfx` (when `cd.ptr60` is clear).
// local
func xavPolPosFp3Cases() []any {
	return []any{
		[]any{
			"fp3-pos-and-ri-je-zero",
			true,
			xavPolDump(
				"xfn_fp3p1",
				2,
				[]any{
					[]any{0, "xfn_fp3p1"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 2},
					[]any{18, 3},
					[]any{20, 7},
					[]any{12, 4, 64},
					[]any{1, 6, 7},
					[]any{31, 6, 7},
					[]any{5, "e", 9},
					[]any{4, 0, 7},
					[]any{2, 3, 5, -16},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, 9},
					[]any{3, 5, -24, 6},
					[]any{9, "rt_b_cons"},
					[]any{2, 3, 5, -16},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
		[]any{
			"fp3-pos-movsd-overwrite-clob",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_fp3p2a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_fp3p2a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{12, 4, 32},
							[]any{9, "xfn_fp3p2b"},
							[]any{3, 5, -16, 6},
							[]any{96, 5, -16, 0},
							[]any{95, 1, 5, -16},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_fp3p2b",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_fp3p2b"}, []any{70, 6, 0}, []any{4, 0, 7}, []any{21}},
					},
				},
			),
		},
		[]any{
			"fp3-pos-nonnil-cmp-lea-extra-arg",
			true,
			xavPolDump(
				"xfn_fp3p3",
				0,
				[]any{
					[]any{0, "xfn_fp3p3"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 16},
					[]any{4, 1, 16},
					[]any{10, 7, 0},
					[]any{5, "e", 8},
					[]any{4, 1, 7},
					[]any{0, 8},
					[]any{10, 1, 8},
					[]any{5, "l", 9},
					[]any{14, 0, 1, -8},
					[]any{71, 512, 0},
					[]any{150, 200, 1},
					[]any{0, 9},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
		[]any{
			"fp3-pos-nonnil-je7-fall",
			true,
			xavPolDump(
				"xfn_fp3p4",
				0,
				[]any{
					[]any{0, "xfn_fp3p4"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 16},
					[]any{4, 1, 16},
					[]any{10, 7, 0},
					[]any{5, "e", 8},
					[]any{4, 1, 7},
					[]any{0, 8},
					[]any{10, 1, 7},
					[]any{5, "e", 10},
					[]any{14, 0, 1, -8},
					[]any{71, 512, 0},
					[]any{150, 200, 1},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, 10},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
		[]any{
			"fp3-pos-nonnil-jg6-fall",
			true,
			xavPolDump(
				"xfn_fp3p5",
				0,
				[]any{
					[]any{0, "xfn_fp3p5"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 16},
					[]any{4, 1, 16},
					[]any{10, 7, 0},
					[]any{5, "e", 8},
					[]any{4, 1, 7},
					[]any{0, 8},
					[]any{10, 1, 6},
					[]any{5, "g", 10},
					[]any{14, 0, 1, -8},
					[]any{71, 512, 0},
					[]any{150, 200, 1},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, 10},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
		[]any{
			"fp3-pos-nonnil-je7-trap-target",
			true,
			xavPolDump(
				"xfn_fp3p6",
				0,
				[]any{
					[]any{0, "xfn_fp3p6"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 16},
					[]any{4, 1, 16},
					[]any{10, 7, 0},
					[]any{5, "e", 8},
					[]any{4, 1, 7},
					[]any{0, 8},
					[]any{10, 1, 7},
					[]any{5, "e", "rt_fx_ovf"},
					[]any{14, 0, 1, -8},
					[]any{71, 512, 0},
					[]any{150, 200, 1},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
		[]any{
			"fp3-pos-and-ri-jne-fall",
			true,
			xavPolDump(
				"xfn_fp3p7",
				2,
				[]any{
					[]any{0, "xfn_fp3p7"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 2},
					[]any{18, 3},
					[]any{20, 7},
					[]any{12, 4, 64},
					[]any{1, 6, 7},
					[]any{31, 6, 7},
					[]any{5, "ne", 9},
					[]any{3, 5, -24, 6},
					[]any{9, "rt_b_cons"},
					[]any{4, 0, 7},
					[]any{2, 3, 5, -16},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, 9},
					[]any{4, 0, 7},
					[]any{2, 3, 5, -16},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
		[]any{
			"fp3-pos-and-ri-copy-fx7",
			true,
			xavPolDump(
				"xfn_fp3p8",
				2,
				[]any{
					[]any{0, "xfn_fp3p8"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 2},
					[]any{18, 3},
					[]any{20, 7},
					[]any{12, 4, 64},
					[]any{1, 1, 7},
					[]any{1, 2, 1},
					[]any{31, 2, 7},
					[]any{5, "e", 9},
					[]any{4, 0, 7},
					[]any{2, 3, 5, -16},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, 9},
					[]any{23, 1, 1},
					[]any{3, 5, -24, 1},
					[]any{9, "rt_b_cons"},
					[]any{2, 3, 5, -16},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
		[]any{
			"fp3-pos-and-ri-setcc-movzx-jne",
			true,
			xavPolDump(
				"xfn_fp3p9",
				2,
				[]any{
					[]any{0, "xfn_fp3p9"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 2},
					[]any{18, 3},
					[]any{20, 7},
					[]any{12, 4, 64},
					[]any{1, 1, 7},
					[]any{1, 2, 1},
					[]any{31, 2, 7},
					[]any{140, "e", 6},
					[]any{141, 6},
					[]any{5, "ne", 9},
					[]any{23, 1, 1},
					[]any{3, 5, -24, 1},
					[]any{4, 6, 7},
					[]any{9, "rt_b_cons"},
					[]any{2, 3, 5, -16},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, 9},
					[]any{3, 5, -24, 6},
					[]any{9, "rt_b_cons"},
					[]any{2, 3, 5, -16},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
		[]any{
			"fp3-pos-fx-guard-slot-intervening-load",
			true,
			xavPolDump(
				"xfn_fp3p10",
				2,
				[]any{
					[]any{0, "xfn_fp3p10"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 2},
					[]any{18, 3},
					[]any{20, 7},
					[]any{12, 4, 64},
					[]any{3, 5, -48, 6},
					[]any{3, 5, -56, 7},
					[]any{2, 1, 5, -56},
					[]any{2, 2, 5, -48},
					[]any{13, 1, 7},
					[]any{5, "ne", 9},
					[]any{9, "rt_b_cons"},
					[]any{2, 0, 5, -56},
					[]any{12, 0, 8},
					[]any{3, 5, -24, 0},
					[]any{4, 7, 7},
					[]any{4, 6, 7},
					[]any{9, "rt_b_cons"},
					[]any{0, 9},
					[]any{4, 0, 7},
					[]any{2, 3, 5, -16},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
	}
}

// Companion negative cases for `and r, 7; setcc; movzx; jcc` copy-clobber and `xav-fx-guard-slot` intervening
// store / register-clobber boundaries.
// local
func xavPolNegFp3bCases() []any {
	return []any{
		[]any{
			"fp3-neg-and-ri-setcc-clobbers-copy",
			true,
			xavPolDump(
				"xfn_fp3n3b",
				2,
				[]any{
					[]any{0, "xfn_fp3n3b"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 2},
					[]any{18, 3},
					[]any{20, 7},
					[]any{12, 4, 64},
					[]any{1, 1, 7},
					[]any{1, 2, 1},
					[]any{31, 2, 7},
					[]any{140, "e", 1},
					[]any{141, 1},
					[]any{5, "ne", 9},
					[]any{3, 5, -24, 1},
					[]any{9, "rt_b_cons"},
					[]any{0, 9},
					[]any{4, 0, 7},
					[]any{2, 3, 5, -16},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"R1 violation",
		},
		[]any{
			"fp3-neg-fx-guard-slot-intervening-store",
			true,
			xavPolDump(
				"xfn_fp3n3c",
				2,
				[]any{
					[]any{0, "xfn_fp3n3c"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 2},
					[]any{18, 3},
					[]any{20, 7},
					[]any{12, 4, 64},
					[]any{4, 6, 7},
					[]any{3, 5, -56, 7},
					[]any{2, 1, 5, -56},
					[]any{3, 5, -56, 6},
					[]any{13, 1, 7},
					[]any{5, "ne", 9},
					[]any{2, 0, 5, -56},
					[]any{12, 0, 8},
					[]any{3, 5, -24, 0},
					[]any{9, "rt_b_cons"},
					[]any{0, 9},
					[]any{4, 0, 7},
					[]any{2, 3, 5, -16},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"R1 violation",
		},
		[]any{
			"fp3-neg-fx-guard-slot-intervening-clobber-tr",
			true,
			xavPolDump(
				"xfn_fp3n3d",
				2,
				[]any{
					[]any{0, "xfn_fp3n3d"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 2},
					[]any{18, 3},
					[]any{20, 7},
					[]any{12, 4, 64},
					[]any{4, 6, 7},
					[]any{3, 5, -56, 6},
					[]any{3, 5, -64, 7},
					[]any{2, 1, 5, -56},
					[]any{2, 1, 5, -64},
					[]any{13, 1, 7},
					[]any{5, "ne", 9},
					[]any{2, 0, 5, -56},
					[]any{12, 0, 8},
					[]any{3, 5, -24, 0},
					[]any{9, "rt_b_cons"},
					[]any{0, 9},
					[]any{4, 0, 7},
					[]any{2, 3, 5, -16},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"R1 violation",
		},
	}
}

// Crafted adversarial negatives ensuring none of the three IR-verifier refinements (a/b/c) can be bypassed.
// local
func xavPolNegFp3Cases() []any {
	return []any{
		[]any{
			"fp3-neg-and-ri-wrong-polarity",
			true,
			xavPolDump(
				"xfn_fp3n1",
				2,
				[]any{
					[]any{0, "xfn_fp3n1"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 2},
					[]any{18, 3},
					[]any{20, 7},
					[]any{12, 4, 64},
					[]any{1, 6, 7},
					[]any{31, 6, 7},
					[]any{5, "e", 9},
					[]any{3, 5, -24, 6},
					[]any{9, "rt_b_cons"},
					[]any{0, 9},
					[]any{4, 0, 7},
					[]any{2, 3, 5, -16},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"R1 violation",
		},
		[]any{
			"fp3-neg-and-ri-copy-not-refined",
			true,
			xavPolDump(
				"xfn_fp3n2",
				2,
				[]any{
					[]any{0, "xfn_fp3n2"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 2},
					[]any{18, 3},
					[]any{20, 7},
					[]any{12, 4, 64},
					[]any{4, 2, 8},
					[]any{31, 2, 1},
					[]any{1, 6, 2},
					[]any{31, 6, 8},
					[]any{5, "e", 9},
					[]any{4, 0, 7},
					[]any{2, 3, 5, -16},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, 9},
					[]any{3, 5, -24, 2},
					[]any{9, "rt_b_cons"},
					[]any{2, 3, 5, -16},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"R1 violation",
		},
		[]any{
			"fp3-neg-and-ri-retaddr-adr",
			true,
			xavPolDump(
				"xfn_fp3n3",
				2,
				[]any{
					[]any{0, "xfn_fp3n3"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 2},
					[]any{18, 3},
					[]any{20, 7},
					[]any{12, 4, 64},
					[]any{2, 0, 5, 8},
					[]any{31, 0, -8},
					[]any{5, "e", 9},
					[]any{4, 0, 7},
					[]any{2, 3, 5, -16},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, 9},
					[]any{3, 5, -24, 0},
					[]any{9, "rt_b_cons"},
					[]any{2, 3, 5, -16},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"R1 violation",
		},
		[]any{
			"fp3-neg-clob-movsd-load",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_fp3n4a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_fp3n4a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{12, 4, 32},
							[]any{9, "xfn_fp3n4b"},
							[]any{3, 5, -16, 6},
							[]any{95, 0, 5, -16},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_fp3n4b",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_fp3n4b"}, []any{70, 6, 0}, []any{4, 0, 7}, []any{21}},
					},
				},
			),
			"partial, vector or atomic access to a call-clobbered spill slot",
		},
		[]any{
			"fp3-neg-clob-movsd-unaligned",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_fp3n5a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_fp3n5a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{12, 4, 32},
							[]any{9, "xfn_fp3n5b"},
							[]any{3, 5, -24, 6},
							[]any{96, 5, -20, 0},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_fp3n5b",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_fp3n5b"}, []any{70, 6, 0}, []any{4, 0, 7}, []any{21}},
					},
				},
			),
			"partial, vector or atomic access to a call-clobbered spill slot",
		},
		[]any{
			"fp3-neg-clob-movsd-reload-gpr-root",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_fp3n6a",
						2,
						80,
						true,
						[]any{
							[]any{0, "xfn_fp3n6a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 2},
							[]any{18, 3},
							[]any{20, 7},
							[]any{12, 4, 64},
							[]any{9, "xfn_fp3n6b"},
							[]any{3, 5, -40, 6},
							[]any{96, 5, -40, 0},
							[]any{2, 0, 5, -40},
							[]any{3, 5, -24, 0},
							[]any{9, "rt_b_cons"},
							[]any{2, 3, 5, -16},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_fp3n6b",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_fp3n6b"}, []any{70, 6, 0}, []any{4, 0, 7}, []any{21}},
					},
				},
			),
			"R1 violation",
		},
		[]any{
			"fp3-neg-clob-movsd-k57-adr",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_fp3n7a",
						2,
						80,
						true,
						[]any{
							[]any{0, "xfn_fp3n7a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 2},
							[]any{18, 3},
							[]any{20, 7},
							[]any{12, 4, 64},
							[]any{9, "xfn_fp3n7b"},
							[]any{3, 5, -40, 6},
							[]any{2, 1, 5, 8},
							[]any{79, 0, 1},
							[]any{96, 5, -40, 0},
							[]any{2, 0, 5, -40},
							[]any{35, 0, 3},
							[]any{34, 0, 3},
							[]any{3, 5, -24, 0},
							[]any{9, "rt_b_cons"},
							[]any{2, 3, 5, -16},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_fp3n7b",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_fp3n7b"}, []any{70, 6, 0}, []any{4, 0, 7}, []any{21}},
					},
				},
			),
			"R1 violation",
		},
		[]any{
			"fp3-neg-nonnil-heap-ptr-cmp8",
			true,
			xavPolDump(
				"xfn_fp3n8",
				0,
				[]any{
					[]any{0, "xfn_fp3n8"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 16},
					[]any{9, "rt_b_cons"},
					[]any{10, 0, 8},
					[]any{5, "l", 9},
					[]any{14, 1, 0, -8},
					[]any{71, 512, 1},
					[]any{150, 200, 1},
					[]any{0, 9},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"raw word stored into the GC-scanned extra-args gs:[512..8704)",
		},
		[]any{
			"fp3-neg-nonnil-sym-ptr-cmp8",
			true,
			xavPolDump(
				"xfn_fp3n9",
				0,
				[]any{
					[]any{0, "xfn_fp3n9"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 16},
					[]any{16, 0, "xsym_1"},
					[]any{10, 0, 8},
					[]any{5, "l", 9},
					[]any{14, 1, 0, -8},
					[]any{71, 512, 1},
					[]any{150, 200, 1},
					[]any{0, 9},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"raw word stored into the GC-scanned extra-args gs:[512..8704)",
		},
		[]any{
			"fp3-neg-nonnil-wrong-bound-cmp7",
			true,
			xavPolDump(
				"xfn_fp3n10",
				0,
				[]any{
					[]any{0, "xfn_fp3n10"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 16},
					[]any{4, 0, 7},
					[]any{10, 0, 7},
					[]any{5, "l", 9},
					[]any{14, 1, 0, -8},
					[]any{71, 512, 1},
					[]any{150, 200, 1},
					[]any{0, 9},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"raw word stored into the GC-scanned extra-args gs:[512..8704)",
		},
		[]any{
			"fp3-neg-nonnil-wrong-polarity-jge",
			true,
			xavPolDump(
				"xfn_fp3n11",
				0,
				[]any{
					[]any{0, "xfn_fp3n11"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 16},
					[]any{4, 0, 7},
					[]any{10, 0, 8},
					[]any{5, "ge", 9},
					[]any{14, 1, 0, -8},
					[]any{71, 512, 1},
					[]any{150, 200, 1},
					[]any{0, 9},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"raw word stored into the GC-scanned extra-args gs:[512..8704)",
		},
		[]any{
			"fp3-neg-nonnil-je7-target",
			true,
			xavPolDump(
				"xfn_fp3n12",
				0,
				[]any{
					[]any{0, "xfn_fp3n12"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 16},
					[]any{4, 1, 16},
					[]any{10, 7, 0},
					[]any{5, "e", 8},
					[]any{4, 1, 7},
					[]any{0, 8},
					[]any{10, 1, 7},
					[]any{5, "e", 10},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, 10},
					[]any{14, 0, 1, -8},
					[]any{71, 512, 0},
					[]any{150, 200, 1},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"raw word stored into the GC-scanned extra-args gs:[512..8704)",
		},
		[]any{
			"fp3-neg-nonnil-jle7-target",
			true,
			xavPolDump(
				"xfn_fp3n13",
				0,
				[]any{
					[]any{0, "xfn_fp3n13"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 16},
					[]any{4, 1, 16},
					[]any{10, 7, 0},
					[]any{5, "e", 8},
					[]any{4, 1, 7},
					[]any{0, 8},
					[]any{10, 1, 7},
					[]any{5, "le", 10},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, 10},
					[]any{14, 0, 1, -8},
					[]any{71, 512, 0},
					[]any{150, 200, 1},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"raw word stored into the GC-scanned extra-args gs:[512..8704)",
		},
		[]any{
			"fp3-neg-nonnil-jg7-fall",
			true,
			xavPolDump(
				"xfn_fp3n14",
				0,
				[]any{
					[]any{0, "xfn_fp3n14"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 16},
					[]any{4, 1, 16},
					[]any{10, 7, 0},
					[]any{5, "e", 8},
					[]any{4, 1, 7},
					[]any{0, 8},
					[]any{10, 1, 7},
					[]any{5, "g", 10},
					[]any{14, 0, 1, -8},
					[]any{71, 512, 0},
					[]any{150, 200, 1},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, 10},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"raw word stored into the GC-scanned extra-args gs:[512..8704)",
		},
		[]any{
			"fp3-neg-nonnil-jge7-target",
			true,
			xavPolDump(
				"xfn_fp3n15",
				0,
				[]any{
					[]any{0, "xfn_fp3n15"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 16},
					[]any{4, 1, 16},
					[]any{10, 7, 0},
					[]any{5, "e", 8},
					[]any{4, 1, 7},
					[]any{0, 8},
					[]any{10, 1, 7},
					[]any{5, "ge", 10},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, 10},
					[]any{14, 0, 1, -8},
					[]any{71, 512, 0},
					[]any{150, 200, 1},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"raw word stored into the GC-scanned extra-args gs:[512..8704)",
		},
		[]any{
			"fp3-neg-and-ri-jne-target",
			true,
			xavPolDump(
				"xfn_fp3n16",
				2,
				[]any{
					[]any{0, "xfn_fp3n16"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 2},
					[]any{18, 3},
					[]any{20, 7},
					[]any{12, 4, 64},
					[]any{1, 6, 7},
					[]any{31, 6, 7},
					[]any{5, "ne", 9},
					[]any{4, 0, 7},
					[]any{2, 3, 5, -16},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
					[]any{0, 9},
					[]any{3, 5, -24, 6},
					[]any{9, "rt_b_cons"},
					[]any{4, 0, 7},
					[]any{2, 3, 5, -16},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"R1 violation",
		},
	}
}

// A caller passing `rdi` = fixnum 1 (and `pre`, extra setup before it) and directly calling `callee`, whose leaf body
// `pair` computes a clz-style value into `d` from rdi (r11 = 127) and returns it tagged.
// local
func xavPolBsxDump(caller string, callee string, pre []any, pair []any, d int64) []any {
	return xavPolFnsDump(
		[]any{
			[]any{
				caller,
				0,
				80,
				true,
				append(
					[]any{[]any{0, caller}, []any{18, 5}, []any{1, 5, 4}, []any{20, 0}, []any{12, 4, 16}},
					append(pre, []any{[]any{4, 7, 8}, []any{9, callee}, []any{1, 4, 5}, []any{19, 5}, []any{21}}),
				),
			},
			[]any{
				callee,
				0,
				80,
				true,
				append(
					[]any{[]any{0, callee}, []any{4, 11, 127}},
					append(pair, []any{[]any{33, d, 63}, []any{1, 0, d}, []any{35, 0, 3}, []any{21}}),
				),
			},
		},
	)
}

// Positives: `bsf`/`bsr d, s` + `cmove d, t` (the x86-64 clz/ctz lowering) fully defines `d`, so a destination r10 does
// not make its function a closure-environment reader and a destination argument register is not passed by its callers.
// local
func xavPolPosBsxCases() []any {
	return []any{
		[]any{
			"bsx-pos-bsr-cmove-r10-direct-call",
			true,
			xavPolBsxDump(
				"xfn_bsxp1a",
				"xfn_bsxp1b",
				nil,
				[]any{[]any{139, 10, 7}, []any{76, "e", 10, 11}},
				10,
			),
		},
		[]any{
			"bsx-pos-bsf-cmove-r10-direct-call",
			true,
			xavPolBsxDump(
				"xfn_bsxp2a",
				"xfn_bsxp2b",
				nil,
				[]any{[]any{78, 10, 7}, []any{76, "e", 10, 11}},
				10,
			),
		},
		[]any{
			"bsx-pos-bsr-cmove-rsi-frame-ptr-not-passed",
			true,
			xavPolBsxDump(
				"xfn_bsxp3a",
				"xfn_bsxp3b",
				[]any{[]any{1, 6, 5}},
				[]any{[]any{139, 6, 7}, []any{76, "e", 6, 11}},
				6,
			),
		},
	}
}

// Negatives: every variant of the pair that lets the old destination survive (or reads it) still reads it on entry.
// local
func xavPolNegBsxCases() []any {
	return []any{
		[]any{
			"bsx-neg-cmovne-keeps-r10",
			true,
			xavPolBsxDump(
				"xfn_bsxn1a",
				"xfn_bsxn1b",
				nil,
				[]any{[]any{139, 10, 7}, []any{76, "ne", 10, 11}},
				10,
			),
			"xfn_bsxn1a@6: function xfn_bsxn1b reads r10 as its closure environment",
		},
		[]any{
			"bsx-neg-src-is-dst",
			true,
			xavPolBsxDump(
				"xfn_bsxn2a",
				"xfn_bsxn2b",
				nil,
				[]any{[]any{139, 10, 10}, []any{76, "e", 10, 11}},
				10,
			),
			"xfn_bsxn2a@6: function xfn_bsxn2b reads r10 as its closure environment",
		},
		[]any{
			"bsx-neg-cmove-src-is-dst",
			true,
			xavPolBsxDump(
				"xfn_bsxn3a",
				"xfn_bsxn3b",
				nil,
				[]any{[]any{78, 10, 7}, []any{76, "e", 10, 10}},
				10,
			),
			"xfn_bsxn3a@6: function xfn_bsxn3b reads r10 as its closure environment",
		},
		[]any{
			"bsx-neg-flags-rewritten-between",
			true,
			xavPolBsxDump(
				"xfn_bsxn4a",
				"xfn_bsxn4b",
				nil,
				[]any{[]any{139, 10, 7}, []any{10, 6, 0}, []any{76, "e", 10, 11}},
				10,
			),
			"xfn_bsxn4a@6: function xfn_bsxn4b reads r10 as its closure environment",
		},
		[]any{
			"bsx-neg-cmove-first",
			true,
			xavPolBsxDump(
				"xfn_bsxn5a",
				"xfn_bsxn5b",
				nil,
				[]any{[]any{76, "e", 10, 11}, []any{139, 10, 7}},
				10,
			),
			"xfn_bsxn5a@6: function xfn_bsxn5b reads r10 as its closure environment",
		},
		[]any{
			"bsx-neg-cmove-other-dst",
			true,
			xavPolBsxDump(
				"xfn_bsxn6a",
				"xfn_bsxn6b",
				nil,
				[]any{[]any{78, 10, 7}, []any{76, "e", 6, 11}},
				10,
			),
			"xfn_bsxn6a@6: function xfn_bsxn6b reads r10 as its closure environment",
		},
		[]any{
			"bsx-neg-cmovne-frame-ptr-passed",
			true,
			xavPolBsxDump(
				"xfn_bsxn7a",
				"xfn_bsxn7b",
				[]any{[]any{1, 6, 5}},
				[]any{[]any{139, 6, 7}, []any{76, "ne", 6, 11}},
				6,
			),
			"xfn_bsxn7a@7: frame pointer passed in rsi to xfn_bsxn7b",
		},
		[]any{
			"bsx-neg-src-reads-frame-ptr",
			true,
			xavPolBsxDump(
				"xfn_bsxn8a",
				"xfn_bsxn8b",
				[]any{[]any{1, 6, 5}},
				[]any{[]any{139, 0, 6}, []any{76, "e", 0, 11}},
				0,
			),
			"xfn_bsxn8a@7: frame pointer passed in rsi to xfn_bsxn8b",
		},
		[]any{
			"bsx-neg-cmove-src-reads-frame-ptr",
			true,
			xavPolBsxDump(
				"xfn_bsxn9a",
				"xfn_bsxn9b",
				[]any{[]any{1, 6, 5}},
				[]any{[]any{78, 0, 7}, []any{76, "e", 0, 6}},
				0,
			),
			"xfn_bsxn9a@7: frame pointer passed in rsi to xfn_bsxn9b",
		},
	}
}

// Caller passing a dead rcx, clobbered by its call to the TC-reading (so not IPRA-clean) `xfn_tsv_clob`, to callee
// `cb`, whose body `insts` runs inside a `push rbp; mov rbp, rsp; push 0; sub rsp, 24` frame after it parks rcx in
// [rbp-16]; `xfn_tsv_leaf` reads no argument.
// local
func xavPolTsvPair(ca string, cb string, insts []any) []any {
	return xavPolFnsDump(
		[]any{
			[]any{
				ca,
				0,
				80,
				true,
				[]any{
					[]any{0, ca},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 8},
					[]any{4, 7, 7},
					[]any{9, "xfn_tsv_clob"},
					[]any{4, 7, 7},
					[]any{4, 6, 7},
					[]any{4, 2, 7},
					[]any{9, cb},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			},
			[]any{
				cb,
				0,
				80,
				true,
				append(
					[]any{
						[]any{0, cb},
						[]any{18, 5},
						[]any{1, 5, 4},
						[]any{20, 0},
						[]any{12, 4, 24},
						[]any{3, 5, -16, 1},
					},
					append(insts, []any{[]any{4, 0, 7}, []any{1, 4, 5}, []any{19, 5}, []any{21}}),
				),
			},
			[]any{
				"xfn_tsv_clob",
				0,
				80,
				true,
				[]any{[]any{0, "xfn_tsv_clob"}, []any{70, 6, 0}, []any{4, 0, 7}, []any{21}},
			},
			[]any{"xfn_tsv_leaf", 0, 80, true, []any{[]any{0, "xfn_tsv_leaf"}, []any{4, 0, 7}, []any{21}}},
		},
	)
}

// Positive temporary-save regressions (xav-amir-tsv-save-p): a spill of a caller-saved register whose every reload
// leaves it dead reads no argument, so a caller may pass that register dead, clobbered, or holding a frame pointer.
// local
func xavPolPosTsvCases() []any {
	return []any{
		[]any{
			"tsv-pos-park-around-temp",
			true,
			xavPolTsvPair(
				"xfn_tsvp1a",
				"xfn_tsvp1b",
				[]any{[]any{1, 1, 7}, []any{37, 1, 7}, []any{3, 5, -24, 1}, []any{2, 1, 5, -16}},
			),
		},
		[]any{
			"tsv-pos-guarded-loop-preheader",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_tsvp2a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_tsvp2a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{12, 4, 8},
							[]any{4, 7, 7},
							[]any{9, "xfn_tsv_clob"},
							[]any{4, 7, 7},
							[]any{4, 6, 8},
							[]any{4, 2, 16},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{7, "xfn_tsvp2b"},
						},
					},
					[]any{
						"xfn_tsv_clob",
						0,
						80,
						true,
						[]any{[]any{0, "xfn_tsv_clob"}, []any{70, 6, 0}, []any{4, 0, 7}, []any{21}},
					},
					[]any{
						"xfn_tsvp2b",
						1,
						80,
						nil,
						[]any{
							[]any{0, "xfn_tsvp2b"},
							[]any{70, 11, 504},
							[]any{22, 4, 11},
							[]any{5, "be", "rt_sb_stack_err"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 1},
							[]any{12, 4, 40},
							[]any{3, 5, -16, 7},
							[]any{3, 5, -48, 1},
							[]any{1, 1, 6},
							[]any{37, 1, 6},
							[]any{3, 5, -40, 1},
							[]any{2, 1, 5, -48},
							[]any{4, 2, 16},
							[]any{7, 9201},
							[]any{0, 9200},
							[]any{2, 1, 5, -40},
							[]any{11, 1, 8},
							[]any{3, 5, -40, 1},
							[]any{11, 2, -8},
							[]any{0, 9201},
							[]any{10, 2, 8},
							[]any{5, "g", 9200},
							[]any{4, 7, 7},
							[]any{4, 6, 7},
							[]any{9, "rt_b_cons"},
							[]any{2, 0, 5, -16},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
				},
			),
		},
		[]any{
			"tsv-pos-post-save-sub-rsp",
			true,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_isrn4a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_isrn4a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{12, 4, 8},
							[]any{1, 2, 4},
							[]any{9, "xfn_isrn4b"},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_isrn4b",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_isrn4b"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{12, 4, 16},
							[]any{3, 5, -16, 2},
							[]any{12, 4, 8},
							[]any{4, 0, 7},
							[]any{2, 2, 5, -16},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
				},
			),
		},
		[]any{"nhr-pos-calls-guarded-framed-nhr", nil, xavPolNhrGuardPair("xfn_nhrgp", nil, nil)},
		[]any{
			"nhr-pos-calls-shrink-wrapped-nhr",
			nil,
			xavPolNhrShrinkPair("xfn_nhrsp", []any{[]any{22, 6, 2}}),
		},
		[]any{
			"nhr-pos-guard-not-before-frame",
			nil,
			xavPolNhrGuardPair("xfn_nhrgp2", []any{[]any{4, 0, 7}}, nil),
		},
		[]any{
			"nhr-pos-shrink-prefix-moves-rsp",
			nil,
			xavPolNhrShrinkPair("xfn_nhrsp2", []any{[]any{12, 4, 8}, []any{11, 4, 8}, []any{22, 6, 2}}),
		},
	}
}

// Framed no-heap-regs caller borrowing r12 across a call to a callee that runs `pre`, then `jge` to a frameless
// return, then the sunk stack guard and the frame of xav-pol-nhr-guard-pair's callee.
// local
func xavPolNhrShrinkPair(nm string, pre []any) []any {
	ca := alCat(nm, "_a")
	cb := alCat(nm, "_b")
	return xavPolFnsDump(
		[]any{
			[]any{
				ca,
				0,
				80,
				true,
				[]any{
					[]any{0, ca},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1515870752},
					[]any{12, 4, 24},
					[]any{3, 5, -16, 12},
					[]any{4, 12, 40},
					[]any{4, 7, 8},
					[]any{4, 6, 16},
					[]any{9, cb},
					[]any{23, 0, 12},
					[]any{2, 12, 5, -16},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			},
			[]any{
				cb,
				0,
				80,
				nil,
				append(
					alCons([]any{0, cb}, pre),
					[]any{
						[]any{5, "ge", 9400},
						[]any{70, 11, 504},
						[]any{22, 4, 11},
						[]any{5, "be", "rt_sb_stack_err"},
						[]any{18, 5},
						[]any{1, 5, 4},
						[]any{20, 1515870752},
						[]any{12, 4, 24},
						[]any{3, 5, -16, 12},
						[]any{22, 7, 6},
						[]any{140, "l", 12},
						[]any{141, 12},
						[]any{4, 0, 7},
						[]any{2, 12, 5, -16},
						[]any{1, 4, 5},
						[]any{19, 5},
						[]any{21},
						[]any{0, 9400},
						[]any{4, 0, 7},
						[]any{21},
					},
				),
			},
		},
	)
}

// Framed no-heap-regs caller borrowing r12 across a call to a guarded framed no-heap-regs callee that parks r12 in
// [rbp-16] (header 0x5A5A5A20) and computes `rdi < rsi` into r12; the instructions `pre` go between the guard and the
// frame push, and `nozx` replaces the zero-extension with a full read of r12.
// local
func xavPolNhrGuardPair(nm string, pre []any, nozx bool) []any {
	ca := alCat(nm, "_a")
	cb := alCat(nm, "_b")
	return xavPolFnsDump(
		[]any{
			[]any{
				ca,
				0,
				80,
				true,
				[]any{
					[]any{0, ca},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1515870752},
					[]any{12, 4, 24},
					[]any{3, 5, -16, 12},
					[]any{4, 12, 40},
					[]any{4, 7, 8},
					[]any{4, 6, 16},
					[]any{9, cb},
					[]any{23, 0, 12},
					[]any{2, 12, 5, -16},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			},
			[]any{
				cb,
				0,
				80,
				nil,
				append(
					[]any{[]any{0, cb}, []any{70, 11, 504}, []any{22, 4, 11}, []any{5, "be", "rt_sb_stack_err"}},
					append(
						pre,
						[]any{
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 1515870752},
							[]any{12, 4, 24},
							[]any{3, 5, -16, 12},
							[]any{22, 7, 6},
							[]any{140, "l", 12},
							func() any { if alTruthy(nozx) { return []any{1, 0, 12} }; return []any{141, 12} }(),
							[]any{4, 0, 7},
							[]any{2, 12, 5, -16},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					),
				),
			},
		},
	)
}

// Negative temporary-save regressions: each lets the parked rcx reach a use or the slot reach another reader, so the
// spill reads rcx and the caller's clobbered rcx is rejected; plus guarded no-heap-regs prologue bypasses.
// local
func xavPolNegTsvCases() []any {
	want := "call-clobbered register passed in rcx to xfn_tsvn"
	return []any{
		[]any{
			"tsv-neg-reload-read",
			nil,
			xavPolTsvPair(
				"xfn_tsvn1a",
				"xfn_tsvn1b",
				[]any{[]any{4, 1, 7}, []any{2, 1, 5, -16}, []any{1, 0, 1}},
			),
			alCat(want, "1b"),
		},
		[]any{
			"tsv-neg-slot-other-reg",
			nil,
			xavPolTsvPair(
				"xfn_tsvn2a",
				"xfn_tsvn2b",
				[]any{[]any{4, 1, 7}, []any{2, 1, 5, -16}, []any{2, 0, 5, -16}},
			),
			alCat(want, "2b"),
		},
		[]any{
			"tsv-neg-slot-lea-escape",
			nil,
			xavPolTsvPair(
				"xfn_tsvn3a",
				"xfn_tsvn3b",
				[]any{[]any{4, 1, 7}, []any{2, 1, 5, -16}, []any{14, 6, 5, -16}, []any{4, 6, 7}},
			),
			alCat(want, "3b"),
		},
		[]any{
			"tsv-neg-pop-in-body",
			nil,
			xavPolTsvPair(
				"xfn_tsvn4a",
				"xfn_tsvn4b",
				[]any{[]any{4, 1, 7}, []any{18, 2}, []any{19, 2}, []any{2, 1, 5, -16}},
			),
			alCat(want, "4b"),
		},
		[]any{
			"tsv-neg-rsp-based-load",
			nil,
			xavPolTsvPair(
				"xfn_tsvn5a",
				"xfn_tsvn5b",
				[]any{[]any{4, 1, 7}, []any{3, 4, 0, 7}, []any{2, 6, 4, 0}, []any{2, 1, 5, -16}},
			),
			alCat(want, "5b"),
		},
		[]any{
			"tsv-neg-mv-count-reads-rcx",
			nil,
			xavPolTsvPair(
				"xfn_tsvn6a",
				"xfn_tsvn6b",
				[]any{[]any{4, 1, 7}, []any{2, 1, 5, -16}, []any{150, 216, 3}},
			),
			alCat(want, "6b"),
		},
		[]any{
			"tsv-neg-user-call-after-reload",
			nil,
			xavPolTsvPair(
				"xfn_tsvn7a",
				"xfn_tsvn7b",
				[]any{[]any{4, 1, 7}, []any{2, 1, 5, -16}, []any{9, "xfn_tsv_leaf"}},
			),
			alCat(want, "7b"),
		},
		[]any{
			"tsv-neg-loop-reads-after-reload",
			nil,
			xavPolTsvPair(
				"xfn_tsvn8a",
				"xfn_tsvn8b",
				[]any{
					[]any{4, 1, 7},
					[]any{2, 1, 5, -16},
					[]any{4, 2, 0},
					[]any{7, 9301},
					[]any{0, 9300},
					[]any{1, 0, 1},
					[]any{11, 2, 8},
					[]any{0, 9301},
					[]any{10, 2, 24},
					[]any{5, "l", 9300},
				},
			),
			alCat(want, "8b"),
		},
		[]any{
			"tsv-neg-second-store",
			nil,
			xavPolTsvPair(
				"xfn_tsvn9a",
				"xfn_tsvn9b",
				[]any{[]any{4, 1, 7}, []any{2, 1, 5, -16}, []any{3, 5, -16, 2}},
			),
			alCat(want, "9b"),
		},
		[]any{
			"nhr-neg-setcc-without-zext",
			nil,
			xavPolNhrGuardPair("xfn_nhrgn2", nil, true),
			"xfn_nhrgn2_b@11: R4 violation: read of unsaved/uninitialized heap reg r12",
		},
		[]any{
			"nhr-neg-shrink-prefix-reads-r12",
			nil,
			xavPolNhrShrinkPair("xfn_nhrsn1", []any{[]any{22, 6, 12}}),
			"xfn_nhrsn1_b@1: R4 violation: read of unsaved/uninitialized heap reg r12",
		},
		[]any{
			"nhr-neg-guard-pre-reads-r12",
			nil,
			xavPolNhrGuardPair("xfn_nhrgn3", []any{[]any{22, 6, 12}}, nil),
			"xfn_nhrgn3_b@4: R4 violation: read of unsaved/uninitialized heap reg r12",
		},
	}
}

// Caller passing the thread-context base in rcx to callee `cb`, whose frame (`ngc` declared GC slots, push-i `hdr`,
// `sub rsp, 40`) parks rcx in `[rbp + off]` and then runs `insts` and `tail` (nil: return nil).
// local
func xavPolTsvTcPair(nm string, ngc int64, hdr int64, off int64, insts []any, tail []any) []any {
	return xavPolTsvTcPro(nm, ngc, []any{[]any{20, hdr}, []any{12, 4, 40}}, off, insts, tail)
}

// xav-pol-tsv-tc-pair with the callee prologue after `push rbp; mov rbp, rsp` given as `pro`.
// local
func xavPolTsvTcPro(nm string, ngc int64, pro []any, off int64, insts []any, tail []any) []any {
	ca := alCat(nm, "a")
	cb := alCat(nm, "b")
	return xavPolFnsDump(
		[]any{
			[]any{
				ca,
				0,
				80,
				true,
				[]any{
					[]any{0, ca},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 8},
					[]any{70, 1, 0},
					[]any{4, 7, 7},
					[]any{4, 6, 7},
					[]any{4, 2, 7},
					[]any{9, cb},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			},
			[]any{
				cb,
				ngc,
				80,
				true,
				append(
					append([]any{[]any{0, cb}, []any{18, 5}, []any{1, 5, 4}}, pro),
					alCons([]any{3, 5, off, 1}, append(
						insts,
						func() any { if (tail == nil) { return []any{[]any{4, 0, 7}, []any{1, 4, 5}, []any{19, 5}, []any{21}} }; return tail }(),
					)),
				),
			},
		},
	)
}

// Caller passing its frame pointer in r10 to callee `cb`, which parks r10 in [rbp-16], reloads it and tail-calls
// itself through rt_tail_guard (guard code 1) with the reloaded r10 as the closure environment.
// local
func xavPolTsvTgPair(nm string) []any {
	ca := alCat(nm, "a")
	cb := alCat(nm, "b")
	return xavPolFnsDump(
		[]any{
			[]any{
				ca,
				0,
				80,
				true,
				[]any{
					[]any{0, ca},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 8},
					[]any{1, 10, 4},
					[]any{4, 7, 7},
					[]any{4, 6, 7},
					[]any{4, 2, 7},
					[]any{9, cb},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			},
			[]any{
				cb,
				0,
				80,
				true,
				[]any{
					[]any{0, cb},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 8},
					[]any{3, 5, -16, 10},
					[]any{4, 10, 7},
					[]any{2, 10, 5, -16},
					[]any{15, 11, cb},
					[]any{4, 0, 1},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{7, "rt_tail_guard"},
				},
			},
		},
	)
}

// Positive temporary-save bounds: a park in the first frame word below the GC slots a collection scans, across that
// collection, and a multi-value return whose count store follows a rewrite of the parked register.
// local
func xavPolPosTsvR2Cases() []any {
	return []any{
		[]any{
			"tsv-pos-slot-below-gc-window",
			true,
			xavPolTsvTcPair(
				"xfn_tsvq1",
				1,
				1,
				-24,
				[]any{
					[]any{142, 5, -16, 7},
					[]any{4, 7, 7},
					[]any{4, 6, 7},
					[]any{9, "rt_b_cons"},
					[]any{2, 1, 5, -24},
				},
				nil,
			),
		},
		[]any{
			"tsv-pos-mv-count-after-rewrite",
			true,
			xavPolTsvTcPair(
				"xfn_tsvq2",
				0,
				0,
				-16,
				[]any{[]any{4, 1, 7}, []any{2, 1, 5, -16}, []any{4, 1, 7}, []any{4, 2, 7}, []any{150, 216, 3}},
				nil,
			),
		},
		[]any{
			"tsv-pos-nil-init-push-no-header",
			true,
			xavPolTsvTcPro(
				"xfn_tsvq3",
				1,
				[]any{[]any{20, 1}, []any{20, 7}, []any{12, 4, 24}},
				-24,
				[]any{[]any{4, 7, 7}, []any{4, 6, 7}, []any{9, "rt_b_cons"}, []any{2, 1, 5, -24}},
				nil,
			),
		},
	}
}

// Negative temporary-save regressions found by the R131 review, each passing before the fix: a park in a GC root slot
// across a collection (reloaded, never reloaded, or covered by a later running-count store), a park with no reload, a
// reload a multi-value `ret` or rt_unwind_return delivers to the caller, and an r10 park rt_tail_guard forwards.
// local
func xavPolNegTsvR2Cases() []any {
	want := "thread-context pointer passed in rcx to xfn_tsvg"
	return []any{
		[]any{
			"tsv-neg-gc-root-slot",
			nil,
			xavPolTsvTcPair(
				"xfn_tsvg1",
				1,
				1,
				-16,
				[]any{[]any{4, 7, 7}, []any{4, 6, 7}, []any{9, "rt_b_cons"}, []any{2, 1, 5, -16}},
				nil,
			),
			alCat("xfn_tsvg1a@9: ", want, "1b"),
		},
		[]any{
			"tsv-neg-gc-root-slot-no-reload",
			nil,
			xavPolTsvTcPair(
				"xfn_tsvg2",
				1,
				1,
				-16,
				[]any{[]any{4, 7, 7}, []any{4, 6, 7}, []any{9, "rt_b_cons"}},
				nil,
			),
			alCat("xfn_tsvg2a@9: ", want, "2b"),
		},
		[]any{
			"tsv-neg-running-count-window",
			nil,
			xavPolTsvTcPair(
				"xfn_tsvg3",
				1,
				0,
				-32,
				[]any{
					[]any{142, 5, -16, 7},
					[]any{142, 5, -24, 7},
					[]any{142, 5, -8, 3},
					[]any{4, 7, 7},
					[]any{4, 6, 7},
					[]any{9, "rt_b_cons"},
					[]any{2, 1, 5, -32},
				},
				nil,
			),
			alCat("xfn_tsvg3a@9: ", want, "3b"),
		},
		[]any{
			"tsv-neg-no-reload",
			nil,
			xavPolTsvTcPair("xfn_tsvg4", 0, 0, -16, []any{[]any{4, 1, 7}}, nil),
			alCat("xfn_tsvg4a@9: ", want, "4b"),
		},
		[]any{
			"tsv-neg-mv-ret-after-reload",
			nil,
			xavPolTsvTcPair(
				"xfn_tsvg5",
				0,
				0,
				-16,
				[]any{[]any{4, 1, 7}, []any{4, 2, 7}, []any{150, 216, 3}, []any{2, 1, 5, -16}},
				nil,
			),
			alCat("xfn_tsvg5a@9: ", want, "5b"),
		},
		[]any{
			"tsv-neg-mv-unwind-return",
			nil,
			xavPolTsvTcPair(
				"xfn_tsvg6",
				0,
				0,
				-16,
				[]any{[]any{4, 1, 7}, []any{4, 2, 7}, []any{150, 216, 3}, []any{2, 1, 5, -16}, []any{4, 7, 7}},
				[]any{[]any{1, 4, 5}, []any{19, 5}, []any{7, "rt_unwind_return"}},
			),
			alCat("xfn_tsvg6a@9: ", want, "6b"),
		},
		[]any{
			"tsv-neg-late-header-window",
			nil,
			xavPolTsvTcPro(
				"xfn_tsvg8",
				0,
				[]any{[]any{4, 0, 0}, []any{20, 3}, []any{12, 4, 40}},
				-32,
				[]any{
					[]any{142, 5, -16, 7},
					[]any{142, 5, -24, 7},
					[]any{4, 7, 7},
					[]any{4, 6, 7},
					[]any{9, "rt_b_cons"},
					[]any{2, 1, 5, -32},
				},
				nil,
			),
			alCat("xfn_tsvg8a@9: ", want, "8b"),
		},
		[]any{
			"tsv-neg-tail-guard-r10",
			nil,
			xavPolTsvTgPair("xfn_tsvg7"),
			"xfn_tsvg7a@9: function xfn_tsvg7b reads r10 as its closure environment but is entered with an r10 that is not a guarded closure",
		},
	}
}

// Caller passing the thread-context base in `reg` to callee `cb`, whose `push 0; sub rsp, 40` frame parks `reg` in
// [rbp-16] and then runs `insts` and `tail` (nil: return nil).
// local
func xavPolTsvTcrPair(nm string, reg int64, insts []any, tail []any) []any {
	ca := alCat(nm, "a")
	cb := alCat(nm, "b")
	return xavPolFnsDump(
		[]any{
			[]any{
				ca,
				0,
				80,
				true,
				[]any{
					[]any{0, ca},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 8},
					[]any{70, reg, 0},
					[]any{4, 7, 7},
					[]any{4, 6, 7},
					[]any{4, 2, 7},
					[]any{9, cb},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			},
			[]any{
				cb,
				0,
				80,
				true,
				append(
					[]any{
						[]any{0, cb},
						[]any{18, 5},
						[]any{1, 5, 4},
						[]any{20, 0},
						[]any{12, 4, 40},
						[]any{3, 5, -16, reg},
					},
					append(
						insts,
						func() any { if (tail == nil) { return []any{[]any{4, 0, 7}, []any{1, 4, 5}, []any{19, 5}, []any{21}} }; return tail }(),
					),
				),
			},
		},
	)
}

// The R174 end-to-end launder: caller `a` calls 2-value callee `c` (count 2, marker = a's rsp), passes the TC base in
// rcx to `b`, which parks rcx, raises the count to 3 through `[tcb+216]` and reloads rcx, then reads rcx through the
// standard multi-value clamp (`cmp r11, 2; cmovle rcx, r9`) and returns it as a value.
// local
func xavPolTsvLaunder(nm string) []any {
	ca := alCat(nm, "a")
	cb := alCat(nm, "b")
	cc := alCat(nm, "c")
	return xavPolFnsDump(
		[]any{
			[]any{
				ca,
				0,
				80,
				true,
				[]any{
					[]any{0, ca},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 8},
					[]any{9, cc},
					[]any{70, 1, 0},
					[]any{4, 7, 7},
					[]any{4, 6, 7},
					[]any{4, 2, 7},
					[]any{9, cb},
					[]any{4, 0, 7},
					[]any{70, 10, 224},
					[]any{22, 10, 4},
					[]any{5, "ne", 9600},
					[]any{70, 11, 216},
					[]any{4, 9, 7},
					[]any{10, 11, 2},
					[]any{76, "le", 1, 9},
					[]any{1, 0, 1},
					[]any{0, 9600},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			},
			[]any{
				cc,
				0,
				80,
				true,
				[]any{
					[]any{0, cc},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 8},
					[]any{4, 0, 7},
					[]any{4, 2, 7},
					[]any{4, 11, 2},
					[]any{71, 216, 11},
					[]any{14, 11, 5, 16},
					[]any{71, 224, 11},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			},
			[]any{
				cb,
				0,
				80,
				true,
				[]any{
					[]any{0, cb},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 40},
					[]any{3, 5, -16, 1},
					[]any{70, 9, 0},
					[]any{142, 9, 216, 3},
					[]any{2, 1, 5, -16},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			},
		},
	)
}

// Negative temporary-save regressions found by the R174 review, each passing before the fix: a multi-value count or
// marker store through the TC base gs:[0] (immediate, register, XMM, offset-folded base or a base copy; before or after
// the reload; rcx or r8) or at an unaligned direct gs:[220], the end-to-end launder through a stale multi-value
// marker, and a reload that reads the caller's frame after the epilogue (directly or through a local jump) or on a path
// that skips the frame setup.
// local
func xavPolNegTsvR3Cases() []any {
	want := "thread-context pointer passed in rcx to xfn_tsvh"
	return []any{
		[]any{
			"tsv-neg-tcb-count-before-reload",
			nil,
			xavPolTsvTcrPair(
				"xfn_tsvh1",
				1,
				[]any{[]any{70, 9, 0}, []any{142, 9, 216, 3}, []any{2, 1, 5, -16}},
				nil,
			),
			alCat(want, "1b"),
		},
		[]any{
			"tsv-neg-tcb-count-after-reload",
			nil,
			xavPolTsvTcrPair(
				"xfn_tsvh2",
				1,
				[]any{[]any{2, 1, 5, -16}, []any{70, 9, 0}, []any{142, 9, 216, 3}},
				nil,
			),
			alCat(want, "2b"),
		},
		[]any{
			"tsv-neg-tcb-count-before-rt-tail",
			nil,
			xavPolTsvTcrPair(
				"xfn_tsvh12",
				1,
				[]any{
					[]any{2, 1, 5, -16},
					[]any{70, 9, 0},
					[]any{142, 9, 216, 3},
					[]any{4, 7, 7},
					[]any{4, 6, 7},
				},
				[]any{[]any{1, 4, 5}, []any{19, 5}, []any{7, "rt_b_cons"}},
			),
			alCat(want, "12b"),
		},
		[]any{
			"tsv-neg-tcb-count-reg-store",
			nil,
			xavPolTsvTcrPair(
				"xfn_tsvh3",
				1,
				[]any{[]any{70, 9, 0}, []any{4, 11, 3}, []any{3, 9, 216, 11}, []any{2, 1, 5, -16}},
				nil,
			),
			alCat(want, "3b"),
		},
		[]any{
			"tsv-neg-tcb-count-xmm-store",
			nil,
			xavPolTsvTcrPair(
				"xfn_tsvh4",
				1,
				[]any{[]any{70, 9, 0}, []any{96, 9, 216, 0}, []any{2, 1, 5, -16}},
				nil,
			),
			alCat(want, "4b"),
		},
		[]any{
			"tsv-neg-tcb-offset-folded-store",
			nil,
			xavPolTsvTcrPair(
				"xfn_tsvh5",
				1,
				[]any{[]any{70, 9, 0}, []any{11, 9, 216}, []any{142, 9, 0, 3}, []any{2, 1, 5, -16}},
				nil,
			),
			alCat(want, "5b"),
		},
		[]any{
			"tsv-neg-tcb-r8-marker-via-copy",
			nil,
			xavPolTsvTcrPair(
				"xfn_tsvh6",
				8,
				[]any{[]any{2, 8, 5, -16}, []any{70, 9, 0}, []any{1, 10, 9}, []any{142, 10, 224, 0}},
				nil,
			),
			"xfn_tsvh6a@9: thread-context pointer passed in r8 to xfn_tsvh6b",
		},
		[]any{
			"tsv-neg-tcb-launder-e2e",
			nil,
			xavPolTsvLaunder("xfn_tsvh7"),
			"xfn_tsvh7a@10: thread-context pointer passed in rcx to xfn_tsvh7b",
		},
		[]any{
			"tsv-neg-gs-unaligned-count",
			nil,
			xavPolTsvTcrPair(
				"xfn_tsvh8",
				1,
				[]any{[]any{2, 1, 5, -16}, []any{4, 11, 1}, []any{71, 220, 11}},
				nil,
			),
			alCat(want, "8b"),
		},
		[]any{
			"tsv-neg-post-epilogue-reload",
			nil,
			xavPolTsvTcrPair(
				"xfn_tsvh9",
				1,
				[]any{[]any{4, 1, 7}},
				[]any{[]any{1, 4, 5}, []any{19, 5}, []any{2, 1, 5, -16}, []any{4, 0, 7}, []any{21}},
			),
			alCat(want, "9b"),
		},
		[]any{
			"tsv-neg-epilogue-local-jump",
			nil,
			xavPolTsvTcrPair(
				"xfn_tsvh10",
				1,
				[]any{[]any{4, 1, 7}},
				[]any{
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{7, 9601},
					[]any{0, 9601},
					[]any{2, 1, 5, -16},
					[]any{4, 0, 7},
					[]any{21},
				},
			),
			alCat(want, "10b"),
		},
		[]any{
			"tsv-neg-unframed-path-reload",
			nil,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_tsvh11a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_tsvh11a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{12, 4, 8},
							[]any{70, 1, 0},
							[]any{4, 7, 7},
							[]any{4, 6, 7},
							[]any{4, 2, 7},
							[]any{9, "xfn_tsvh11b"},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
					[]any{
						"xfn_tsvh11b",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_tsvh11b"},
							[]any{28, 7, 7},
							[]any{5, "e", 9602},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{12, 4, 40},
							[]any{3, 5, -16, 1},
							[]any{4, 1, 7},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
							[]any{0, 9602},
							[]any{2, 1, 5, -16},
							[]any{4, 1, 7},
							[]any{4, 0, 7},
							[]any{21},
						},
					},
				},
			),
			alCat(want, "11b"),
		},
	}
}

// Positive R174 temporary-save bounds: a function that loads the TC base keeps the exemption when the parked register
// is rewritten before every exit, and an epilogue may end in a runtime tail transfer that ignores the register.
// local
func xavPolPosTsvR3Cases() []any {
	return []any{
		[]any{
			"tsv-pos-tcb-load-reg-rewritten",
			true,
			xavPolTsvTcrPair(
				"xfn_tsvq4",
				1,
				[]any{[]any{70, 9, 0}, []any{2, 1, 5, -16}, []any{4, 1, 7}},
				nil,
			),
		},
		[]any{
			"tsv-pos-epilogue-rt-tail",
			true,
			xavPolTsvTcrPair(
				"xfn_tsvq5",
				1,
				[]any{[]any{2, 1, 5, -16}, []any{4, 7, 7}, []any{4, 6, 7}},
				[]any{[]any{1, 4, 5}, []any{19, 5}, []any{7, "rt_b_cons"}},
			),
		},
	}
}

// Every positive temporary-save fixture group: the R131 shapes, the R154 bounds and the R174 bounds.
// local
func xavPolPosTsvAll() []any {
	return append(xavPolPosTsvCases(), append(xavPolPosTsvR2Cases(), xavPolPosTsvR3Cases()))
}

// Every negative temporary-save fixture group: the R131 shapes, the R154 bypasses and the R174 bypasses.
// local
func xavPolNegTsvAll() []any {
	return append(xavPolNegTsvCases(), append(xavPolNegTsvR2Cases(), xavPolNegTsvR3Cases()))
}

// Framed GC-capable fixture of the frame-link cases: `push rbp; mov rbp, rsp; push-i 1; push-i nil` (one counted GC slot,
// rsp = -24, `body` from index 5), then a `rt_b_cons` safepoint and the epilogue.
// local
func xavPolLinkGcDump(fname string, body []any) []any {
	return xavPolDump(
		fname,
		1,
		append(
			[]any{[]any{0, fname}, []any{18, 5}, []any{1, 5, 4}, []any{20, 1}, []any{20, 7}},
			append(
				body,
				[]any{
					[]any{4, 7, 7},
					[]any{4, 6, 7},
					[]any{9, "rt_b_cons"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		),
	)
}

// Frame-link taint, first half: a load that may read the saved rbp (through rbp, its rsp alias, any width, partial or
// misaligned), a SIB frame base or index, or a caller-frame word through XMM is a frame address of unknown offset, so the
// store through it into the caller's frame (its return address included) is refused, and its XMM load is refused outright.
// local
func xavPolNegLinkCasesA() []any {
	st := "store through frame-derived address of unknown offset"
	xm := "saved frame link escapes into an XMM register"
	return []any{
		[]any{
			"link-neg-saved-rbp-store-retaddr",
			true,
			xavPolLinkGcDump("xfn_lnk01", []any{[]any{2, 9, 5, 0}, []any{4, 0, 4096}, []any{3, 9, 8, 0}}),
			alCat("xfn_lnk01@7: ", st),
		},
		[]any{
			"link-neg-saved-rbp-store-caller-slot",
			true,
			xavPolLinkGcDump("xfn_lnk02", []any{[]any{2, 9, 5, 0}, []any{3, 9, -16, 7}}),
			alCat("xfn_lnk02@6: ", st),
		},
		[]any{
			"link-neg-saved-rbp-rsp-alias",
			true,
			xavPolLinkGcDump(
				"xfn_lnk03",
				[]any{[]any{12, 4, 16}, []any{2, 9, 4, 32}, []any{3, 9, 8, 7}, []any{11, 4, 16}},
			),
			alCat("xfn_lnk03@7: ", st),
		},
		[]any{
			"link-neg-saved-rbp-partial-halves",
			true,
			xavPolLinkGcDump(
				"xfn_lnk04",
				[]any{
					[]any{135, 9, 5, 0},
					[]any{135, 10, 5, 4},
					[]any{34, 10, 32},
					[]any{25, 10, 9},
					[]any{3, 10, 8, 7},
				},
			),
			alCat("xfn_lnk04@9: ", st),
		},
		[]any{
			"link-neg-saved-rbp-movzx8",
			true,
			xavPolLinkGcDump("xfn_lnk05", []any{[]any{38, 9, 5, 0}, []any{3, 9, 8, 7}}),
			alCat("xfn_lnk05@6: ", st),
		},
		[]any{
			"link-neg-saved-rbp-movsx16",
			true,
			xavPolLinkGcDump("xfn_lnk06", []any{[]any{143, 9, 5, 0}, []any{3, 9, 8, 7}}),
			alCat("xfn_lnk06@6: ", st),
		},
		[]any{
			"link-neg-saved-rbp-misaligned",
			true,
			xavPolLinkGcDump("xfn_lnk07", []any{[]any{2, 9, 5, -4}, []any{3, 9, 8, 7}}),
			alCat("xfn_lnk07@6: ", st),
		},
		[]any{
			"link-neg-sib-frame-base",
			true,
			xavPolLinkGcDump("xfn_lnk08", []any{[]any{4, 10, 0}, []any{44, 9, 5, 10}, []any{3, 9, 8, 7}}),
			alCat("xfn_lnk08@7: ", st),
		},
		[]any{
			"link-neg-sib-frame-index",
			true,
			xavPolLinkGcDump(
				"xfn_lnk09",
				[]any{[]any{14, 11, 5, 0}, []any{4, 10, 0}, []any{44, 9, 10, 11}, []any{3, 9, 8, 7}},
			),
			alCat("xfn_lnk09@8: ", st),
		},
		[]any{
			"link-neg-sib32-frame-base",
			true,
			xavPolLinkGcDump("xfn_lnk10", []any{[]any{4, 10, 0}, []any{42, 9, 5, 10}, []any{3, 9, 8, 7}}),
			alCat("xfn_lnk10@7: ", st),
		},
		[]any{
			"link-neg-xmm-saved-rbp",
			true,
			xavPolLinkGcDump("xfn_lnk11", []any{[]any{95, 0, 5, 0}, []any{80, 9, 0}, []any{3, 9, 8, 7}}),
			alCat("xfn_lnk11@5: ", xm),
		},
		[]any{
			"link-neg-ymm-span-saved-rbp",
			true,
			xavPolLinkGcDump("xfn_lnk12", []any{[]any{106, 0, 5, -8}}),
			alCat("xfn_lnk12@5: ", xm),
		},
		[]any{
			"link-neg-xmm16-retaddr-caller-word",
			true,
			xavPolLinkGcDump("xfn_lnk13", []any{[]any{97, 0, 5, 8}}),
			alCat("xfn_lnk13@5: ", xm),
		},
		[]any{
			"link-neg-xmm-caller-word",
			true,
			xavPolLinkGcDump("xfn_lnk14", []any{[]any{95, 0, 5, 16}}),
			alCat("xfn_lnk14@5: ", xm),
		},
	}
}

// Frame-link taint, second half: caller-frame words read by an unframed function (through rsp or the caller's rbp,
// directly or through a copy) or deep in the frame, two-hop, copy, lea and cmov chains stay frame addresses of unknown
// offset, and the loaded link can be neither stored (xchg), returned, passed, pushed, moved into an XMM register nor used
// by rep movs. The unframed cases tail-call rt_b_cons, so none is a no-heap-regs leaf with stack-read rules of its own.
// local
func xavPolNegLinkCasesB() []any {
	st := "store through frame-derived address of unknown offset"
	return []any{
		[]any{
			"link-neg-unframed-caller-word",
			true,
			xavPolDump(
				"xfn_lnk15",
				0,
				[]any{
					[]any{0, "xfn_lnk15"},
					[]any{2, 9, 4, 8},
					[]any{3, 9, 8, 7},
					[]any{4, 7, 7},
					[]any{4, 6, 7},
					[]any{7, "rt_b_cons"},
				},
			),
			alCat("xfn_lnk15@2: ", st),
		},
		[]any{
			"link-neg-unframed-caller-rbp",
			true,
			xavPolDump(
				"xfn_lnk16",
				0,
				[]any{
					[]any{0, "xfn_lnk16"},
					[]any{2, 9, 5, 0},
					[]any{3, 9, 8, 7},
					[]any{4, 7, 7},
					[]any{4, 6, 7},
					[]any{7, "rt_b_cons"},
				},
			),
			alCat("xfn_lnk16@2: ", st),
		},
		[]any{
			"link-neg-unframed-rbp-copy",
			true,
			xavPolDump(
				"xfn_lnk17",
				0,
				[]any{
					[]any{0, "xfn_lnk17"},
					[]any{1, 9, 5},
					[]any{2, 10, 9, 16},
					[]any{3, 10, 0, 7},
					[]any{4, 7, 7},
					[]any{4, 6, 7},
					[]any{7, "rt_b_cons"},
				},
			),
			alCat("xfn_lnk17@3: ", st),
		},
		[]any{
			"link-neg-caller-frame-deep",
			true,
			xavPolLinkGcDump("xfn_lnk18", []any{[]any{2, 9, 5, 64}, []any{3, 9, 0, 7}}),
			alCat("xfn_lnk18@6: ", st),
		},
		[]any{
			"link-neg-two-hop",
			true,
			xavPolLinkGcDump("xfn_lnk19", []any{[]any{2, 9, 5, 0}, []any{2, 10, 9, 0}, []any{3, 10, 8, 7}}),
			alCat("xfn_lnk19@7: ", st),
		},
		[]any{
			"link-neg-copy-add",
			true,
			xavPolLinkGcDump(
				"xfn_lnk20",
				[]any{[]any{2, 9, 5, 0}, []any{1, 10, 9}, []any{11, 10, 8}, []any{3, 10, 0, 7}},
			),
			alCat("xfn_lnk20@8: ", st),
		},
		[]any{
			"link-neg-lea-copy",
			true,
			xavPolLinkGcDump(
				"xfn_lnk21",
				[]any{[]any{14, 11, 5, 8}, []any{2, 9, 11, -8}, []any{3, 9, 8, 7}},
			),
			alCat("xfn_lnk21@7: ", st),
		},
		[]any{
			"link-neg-cmov-join",
			true,
			xavPolLinkGcDump(
				"xfn_lnk22",
				[]any{[]any{2, 9, 5, 0}, []any{4, 10, 0}, []any{76, "e", 10, 9}, []any{3, 10, 8, 7}},
			),
			alCat("xfn_lnk22@8: ", st),
		},
		[]any{
			"link-neg-xchg-escape",
			true,
			xavPolLinkGcDump("xfn_lnk23", []any{[]any{2, 9, 5, 0}, []any{2, 10, 7, 0}, []any{73, 7, 0, 9}}),
			"xfn_lnk23@7: frame-derived address escapes through a memory store",
		},
		[]any{
			"link-neg-return-saved-rbp",
			true,
			xavPolDump(
				"xfn_lnk24",
				1,
				[]any{
					[]any{0, "xfn_lnk24"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1},
					[]any{20, 7},
					[]any{4, 7, 7},
					[]any{4, 6, 7},
					[]any{9, "rt_b_cons"},
					[]any{2, 0, 5, 0},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"xfn_lnk24@11: frame pointer passed in rax to <return>",
		},
		[]any{
			"link-neg-arg-saved-rbp",
			true,
			xavPolLinkGcDump("xfn_lnk25", []any{[]any{2, 7, 5, 0}, []any{4, 6, 7}, []any{9, "rt_b_cons"}}),
			"xfn_lnk25@7: frame pointer passed in rdi to rt_b_cons",
		},
		[]any{
			"link-neg-push-saved-rbp",
			true,
			xavPolLinkGcDump("xfn_lnk26", []any{[]any{2, 9, 5, 0}, []any{18, 9}, []any{19, 9}}),
			"xfn_lnk26@6: frame-derived address escapes through push",
		},
		[]any{
			"link-neg-movq-saved-rbp",
			true,
			xavPolLinkGcDump("xfn_lnk27", []any{[]any{2, 9, 5, 0}, []any{79, 0, 9}}),
			"xfn_lnk27@6: frame-derived address escapes into an XMM register",
		},
		[]any{
			"link-neg-rep-movs-saved-rbp",
			true,
			xavPolLinkGcDump(
				"xfn_lnk28",
				[]any{[]any{2, 6, 5, 0}, []any{1, 7, 12}, []any{4, 1, 1}, []any{54}},
			),
			"xfn_lnk28@8: rep movs through a frame-derived rsi/rdi",
		},
	}
}

// R2-03 fixture of the frame-link companions (the rbx-saving frame of the R2-03 negatives: push-i 2, push rbx, push-i nil,
// sub rsp 64; `body` from index 7), then a `rt_b_cons` safepoint (followed by the label 9 for the register-root cases,
// `reg-p`) and the epilogue reloading rbx.
// local
func xavPolLinkR2Dump(fname string, regP bool, body []any) []any {
	return xavPolDump(
		fname,
		2,
		append(
			[]any{
				[]any{0, fname},
				[]any{18, 5},
				[]any{1, 5, 4},
				[]any{20, 2},
				[]any{18, 3},
				[]any{20, 7},
				[]any{12, 4, 64},
			},
			append(
				body,
				append(
					func() any { if alTruthy(regP) { return []any{[]any{9, "rt_b_cons"}, []any{0, 9}} }; return []any{[]any{9, "rt_b_cons"}} }(),
					[]any{[]any{2, 3, 5, -16}, []any{1, 4, 5}, []any{19, 5}, []any{21}},
				),
			),
		),
	)
}

// R2-03 twins of the 20 address-provenance negatives that the frame-link taint now refuses before their R1 check (the
// saved rbp, a caller word, a SIB frame load and any load through a frame address of unknown offset are frame links):
// each repeats its laundering route from a raw frame word that is no link (the return address, own frame bytes or the
// push-i header), so the R1 slot and register-root rules stay covered.
// local
func xavPolNegLinkAdrCases() []any {
	sl := "R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
	rg := "R1 violation: raw unboxed value in callee-saved GC root reg at call rt_b_cons"
	return []any{
		[]any{
			"link-adr-hdr-mask-frame-bytes",
			true,
			xavPolLinkR2Dump(
				"xfn_lnac28",
				nil,
				[]any{[]any{2, 0, 5, -17}, []any{35, 0, 8}, []any{12, 0, 8}, []any{3, 5, -24, 0}},
			),
			alCat("xfn_lnac28@11: ", sl),
		},
		[]any{
			"link-adr-untag-frame-bytes",
			true,
			xavPolLinkR2Dump(
				"xfn_lnac55",
				nil,
				[]any{
					[]any{14, 11, 5, -17},
					[]any{2, 0, 11, 0},
					[]any{35, 0, 8},
					[]any{12, 0, 8},
					[]any{3, 5, -24, 0},
				},
			),
			alCat("xfn_lnac55@12: ", sl),
		},
		[]any{
			"link-adr-untag-frame-copy",
			true,
			xavPolLinkR2Dump(
				"xfn_lnac58",
				nil,
				[]any{
					[]any{1, 11, 5},
					[]any{14, 11, 11, -17},
					[]any{2, 0, 11, 0},
					[]any{35, 0, 8},
					[]any{12, 0, 8},
					[]any{3, 5, -24, 0},
				},
			),
			alCat("xfn_lnac58@13: ", sl),
		},
		[]any{
			"link-adr-retaddr-header-launder",
			true,
			xavPolLinkR2Dump(
				"xfn_lnac76",
				nil,
				[]any{
					[]any{2, 11, 5, 8},
					[]any{14, 11, 11, -1},
					[]any{2, 0, 11, 0},
					[]any{35, 0, 8},
					[]any{12, 0, 8},
					[]any{3, 5, -24, 0},
				},
			),
			alCat("xfn_lnac76@13: ", sl),
		},
		[]any{
			"link-adr-chain-retaddr",
			true,
			xavPolLinkR2Dump(
				"xfn_lnac105",
				nil,
				[]any{[]any{1, 0, 5}, []any{1, 1, 0}, []any{2, 0, 1, 8}, []any{3, 5, -24, 0}},
			),
			alCat("xfn_lnac105@11: ", sl),
		},
		[]any{
			"link-adr-sib-frame-retaddr-reg",
			true,
			xavPolLinkR2Dump("xfn_lnac81", true, []any{[]any{4, 1, 1}, []any{44, 0, 5, 1}, []any{1, 3, 0}}),
			alCat("xfn_lnac81@10: ", rg),
		},
		[]any{
			"link-adr-cmov-copy-reg",
			true,
			xavPolLinkR2Dump(
				"xfn_lnac106",
				true,
				[]any{[]any{13, 7, 7}, []any{76, "e", 0, 5}, []any{2, 0, 0, 8}, []any{1, 3, 0}},
			),
			alCat("xfn_lnac106@11: ", rg),
		},
		[]any{
			"link-adr-add-rr-reg",
			true,
			xavPolLinkR2Dump(
				"xfn_lnac107",
				true,
				[]any{[]any{1, 0, 5}, []any{23, 0, 7}, []any{2, 0, 0, 0}, []any{1, 3, 0}},
			),
			alCat("xfn_lnac107@11: ", rg),
		},
		[]any{
			"link-adr-and-raw-reg",
			true,
			xavPolLinkR2Dump(
				"xfn_lnac108",
				true,
				[]any{[]any{1, 0, 5}, []any{31, 0, -8}, []any{2, 0, 0, 0}, []any{1, 3, 0}},
			),
			alCat("xfn_lnac108@11: ", rg),
		},
		[]any{
			"link-adr-lea-sib-reg",
			true,
			xavPolLinkR2Dump(
				"xfn_lnac109",
				true,
				[]any{[]any{148, 0, 5, 7, 3, 0}, []any{2, 0, 0, 0}, []any{1, 3, 0}},
			),
			alCat("xfn_lnac109@10: ", rg),
		},
		[]any{
			"link-adr-sib-fp-idx-reg",
			true,
			xavPolLinkR2Dump(
				"xfn_lnac440",
				true,
				[]any{[]any{4, 1, 0}, []any{1, 2, 5}, []any{44, 0, 1, 2}, []any{1, 3, 0}},
			),
			alCat("xfn_lnac440@11: ", rg),
		},
		[]any{
			"link-adr-unframed-retaddr-launder",
			true,
			xavPolDump(
				"xfn_lnac126",
				2,
				[]any{
					[]any{0, "xfn_lnac126"},
					[]any{18, 5},
					[]any{2, 10, 4, 8},
					[]any{1, 5, 4},
					[]any{20, 2},
					[]any{18, 3},
					[]any{20, 7},
					[]any{12, 4, 64},
					[]any{3, 5, -24, 10},
					[]any{9, "rt_b_cons"},
					[]any{2, 3, 5, -16},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			alCat("xfn_lnac126@9: ", sl),
		},
		[]any{
			"link-adr-unframed-caller-word-reg",
			true,
			xavPolDump(
				"xfn_lnac135",
				2,
				[]any{
					[]any{0, "xfn_lnac135"},
					[]any{2, 10, 4, 8},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 2},
					[]any{18, 3},
					[]any{20, 7},
					[]any{12, 4, 64},
					[]any{1, 3, 10},
					[]any{9, "rt_b_cons"},
					[]any{0, 9},
					[]any{2, 3, 5, -16},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			alCat("xfn_lnac135@9: ", rg),
		},
		[]any{
			"link-adr-xmm95-retaddr-andrr",
			true,
			xavPolLinkR2Dump(
				"xfn_lnac698",
				true,
				[]any{[]any{95, 0, 5, 8}, []any{80, 0, 0}, []any{4, 2, -8}, []any{26, 0, 2}, []any{1, 3, 0}},
			),
			alCat("xfn_lnac698@12: ", rg),
		},
		[]any{
			"link-adr-xmm97-header-andrr",
			true,
			xavPolLinkR2Dump(
				"xfn_lnac709",
				true,
				[]any{[]any{97, 0, 5, -16}, []any{80, 0, 0}, []any{4, 2, -8}, []any{26, 0, 2}, []any{1, 3, 0}},
			),
			alCat("xfn_lnac709@12: ", rg),
		},
		[]any{
			"link-adr-xmm114-retaddr-shl3",
			true,
			xavPolLinkR2Dump(
				"xfn_lnac710",
				true,
				[]any{[]any{114, 0, 5, 8}, []any{80, 0, 0}, []any{34, 0, 3}, []any{1, 3, 0}},
			),
			alCat("xfn_lnac710@11: ", rg),
		},
		[]any{
			"link-adr-cvt92-93-retaddr-andri",
			true,
			xavPolLinkR2Dump(
				"xfn_lnac715",
				true,
				[]any{[]any{2, 0, 5, 8}, []any{92, 1, 0}, []any{93, 0, 1}, []any{31, 0, -8}, []any{1, 3, 0}},
			),
			alCat("xfn_lnac715@12: ", rg),
		},
		[]any{
			"link-adr-ymm127-header-span-hi",
			true,
			xavPolLinkR2Dump(
				"xfn_lnac721",
				true,
				[]any{
					[]any{127, 0, 5, -32},
					[]any{112, 1, 0, 1},
					[]any{80, 2, 1},
					[]any{35, 2, 3},
					[]any{34, 2, 3},
					[]any{1, 3, 2},
				},
			),
			alCat("xfn_lnac721@13: ", rg),
		},
		[]any{
			"link-adr-ymm106-header-lane3",
			true,
			xavPolLinkR2Dump(
				"xfn_lnac722",
				true,
				[]any{
					[]any{106, 0, 5, -32},
					[]any{112, 1, 0, 1},
					[]any{153, 1, 1},
					[]any{80, 2, 1},
					[]any{35, 2, 3},
					[]any{34, 2, 3},
					[]any{1, 3, 2},
				},
			),
			alCat("xfn_lnac722@14: ", rg),
		},
	}
}

// Positive twins of the frame-link negatives: the own return address word and push-i header, own slots (GPR and XMM),
// heap loads (plain and SIB) and a saved rbp only compared with rbp (no store, pass, return or escape) still verify.
// local
func xavPolPosLinkCases() []any {
	return []any{
		[]any{
			"link-pos-own-retaddr-load",
			true,
			xavPolLinkGcDump("xfn_lnkp1", []any{[]any{2, 9, 5, 8}, []any{10, 9, 0}}),
		},
		[]any{
			"link-pos-own-slot-reload",
			true,
			xavPolLinkGcDump("xfn_lnkp2", []any{[]any{3, 5, -16, 7}, []any{2, 9, 5, -16}, []any{1, 7, 9}}),
		},
		[]any{
			"link-pos-heap-load-store",
			true,
			xavPolLinkGcDump("xfn_lnkp3", []any{[]any{2, 9, 7, 0}, []any{3, 9, 8, 7}}),
		},
		[]any{
			"link-pos-saved-rbp-compare-only",
			true,
			xavPolLinkGcDump("xfn_lnkp4", []any{[]any{2, 9, 5, 0}, []any{22, 9, 5}, []any{4, 9, 0}}),
		},
		[]any{
			"link-pos-header-word-load",
			true,
			xavPolLinkGcDump("xfn_lnkp5", []any{[]any{2, 9, 5, -8}, []any{10, 9, 0}}),
		},
		[]any{
			"link-pos-unframed-retaddr-load",
			true,
			xavPolDump(
				"xfn_lnkp6",
				0,
				[]any{[]any{0, "xfn_lnkp6"}, []any{2, 9, 4, 0}, []any{10, 9, 0}, []any{4, 0, 7}, []any{21}},
			),
		},
		[]any{
			"link-pos-sib-heap-load",
			true,
			xavPolLinkGcDump("xfn_lnkp7", []any{[]any{4, 10, 2}, []any{44, 9, 7, 10}, []any{1, 7, 9}}),
		},
		[]any{
			"link-pos-xmm-own-slot",
			true,
			xavPolLinkGcDump("xfn_lnkp8", []any{[]any{3, 5, -16, 7}, []any{95, 0, 5, -16}}),
		},
	}
}

// Positive cases for raw-pointer vector software helpers (`rt_fma_soft_v2f64`, `rt_fma_soft_v4f32`, `rt_f16_narrow_v`,
// `rt_f16_widen_v`) and exact boxed FMA/FP16 arities (`rt_b_f32_to_f16_bits`, `rt_b_f16_bits_to_f32`).
// local
func xavPolPosVscrCases() []any {
	return []any{
		[]any{
			"vscr-pos-fma-v2f64",
			true,
			xavPolDump(
				"xfn_vscrp1",
				0,
				[]any{
					[]any{0, "xfn_vscrp1"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 64},
					[]any{14, 7, 5, -64},
					[]any{98, 7, 0, 0},
					[]any{98, 7, 16, 0},
					[]any{98, 7, 32, 0},
					[]any{9, "rt_fma_soft_v2f64"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
		[]any{
			"vscr-pos-fma-v4f32",
			true,
			xavPolDump(
				"xfn_vscrp2",
				0,
				[]any{
					[]any{0, "xfn_vscrp2"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 64},
					[]any{14, 7, 5, -64},
					[]any{98, 7, 0, 0},
					[]any{98, 7, 16, 0},
					[]any{98, 7, 32, 0},
					[]any{9, "rt_fma_soft_v4f32"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
		[]any{
			"vscr-pos-f16-narrow",
			true,
			xavPolDump(
				"xfn_vscrp3",
				0,
				[]any{
					[]any{0, "xfn_vscrp3"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 48},
					[]any{14, 7, 5, -48},
					[]any{98, 7, 0, 0},
					[]any{98, 7, 16, 0},
					[]any{9, "rt_f16_narrow_v"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
		[]any{
			"vscr-pos-f16-widen-01",
			true,
			xavPolDump(
				"xfn_vscrp4",
				0,
				[]any{
					[]any{0, "xfn_vscrp4"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 32},
					[]any{14, 7, 5, -32},
					[]any{98, 7, 0, 0},
					[]any{163, 6, 6},
					[]any{9, "rt_f16_widen_v"},
					[]any{14, 7, 5, -32},
					[]any{98, 7, 0, 0},
					[]any{4, 8, 1},
					[]any{1, 6, 8},
					[]any{9, "rt_f16_widen_v"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
		[]any{
			"vscr-pos-rsp-base-fma",
			true,
			xavPolDump(
				"xfn_vscrp5",
				0,
				[]any{
					[]any{0, "xfn_vscrp5"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 48},
					[]any{14, 7, 4, 0},
					[]any{98, 7, 0, 0},
					[]any{98, 7, 16, 0},
					[]any{98, 7, 32, 0},
					[]any{9, "rt_fma_soft_v2f64"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
		[]any{
			"vscr-pos-f32-to-f16-dead-rsi",
			true,
			xavPolDump(
				"xfn_vscrp6",
				0,
				[]any{
					[]any{0, "xfn_vscrp6"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 7, 7},
					[]any{14, 6, 5, -16},
					[]any{9, "rt_b_f32_to_f16_bits"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
		},
	}
}

// Negative cases for raw-pointer vector helpers (forged ptr, retaddr/GC/soffs/rsp overlap, uninit/fx output, OOB/TC
// half selector, unframed CFI taint), returning pseudo-trap `rt_err_i64_msg`, and 3-arg `rt_b_f64_fma`/`rt_b_f32_fma`.
// local
func xavPolNegVscrCases() []any {
	return []any{
		[]any{
			"vscr-neg-fma-forged-int",
			true,
			xavPolDump(
				"xfn_vscrn1",
				0,
				[]any{
					[]any{0, "xfn_vscrn1"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 7, 4096},
					[]any{9, "rt_fma_soft_v2f64"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"is not a known-offset frame pointer for rt_fma_soft_v2f64",
		},
		[]any{
			"vscr-neg-fma-retaddr",
			true,
			xavPolDump(
				"xfn_vscrn2",
				0,
				[]any{
					[]any{0, "xfn_vscrn2"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{14, 7, 5, 8},
					[]any{9, "rt_fma_soft_v4f32"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"overlaps protected frame header for rt_fma_soft_v4f32",
		},
		[]any{
			"vscr-neg-f16n-tc",
			true,
			xavPolDump(
				"xfn_vscrn3",
				0,
				[]any{
					[]any{0, "xfn_vscrn3"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{70, 7, 0},
					[]any{9, "rt_f16_narrow_v"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"thread-context pointer passed in rdi to rt_f16_narrow_v",
		},
		[]any{
			"vscr-neg-f16w-half-oob",
			true,
			xavPolDump(
				"xfn_vscrn4",
				0,
				[]any{
					[]any{0, "xfn_vscrn4"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 32},
					[]any{14, 7, 5, -32},
					[]any{98, 7, 0, 0},
					[]any{4, 6, 2},
					[]any{9, "rt_f16_widen_v"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"rt_f16_widen_v half selector in rsi is not proven in {0, 1}",
		},
		[]any{
			"vscr-neg-f16w-half-neg",
			true,
			xavPolDump(
				"xfn_vscrn5",
				0,
				[]any{
					[]any{0, "xfn_vscrn5"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 32},
					[]any{14, 7, 5, -32},
					[]any{98, 7, 0, 0},
					[]any{4, 6, -1},
					[]any{9, "rt_f16_widen_v"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"rt_f16_widen_v half selector in rsi is not proven in {0, 1}",
		},
		[]any{
			"vscr-neg-f16w-half-tc",
			true,
			xavPolDump(
				"xfn_vscrn6",
				0,
				[]any{
					[]any{0, "xfn_vscrn6"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 32},
					[]any{14, 7, 5, -32},
					[]any{98, 7, 0, 0},
					[]any{70, 6, 0},
					[]any{9, "rt_f16_widen_v"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"rt_f16_widen_v half selector in rsi is not proven in {0, 1}",
		},
		[]any{
			"vscr-neg-fma-below-rsp",
			true,
			xavPolDump(
				"xfn_vscrn7",
				0,
				[]any{
					[]any{0, "xfn_vscrn7"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 32},
					[]any{14, 7, 5, -64},
					[]any{9, "rt_fma_soft_v2f64"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"below allocated stack rsp for rt_fma_soft_v2f64",
		},
		[]any{
			"vscr-neg-fma-gc-overlap",
			true,
			xavPolDump(
				"xfn_vscrn8",
				1,
				[]any{
					[]any{0, "xfn_vscrn8"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1},
					[]any{20, 7},
					[]any{12, 4, 48},
					[]any{14, 7, 5, -56},
					[]any{98, 7, 0, 0},
					[]any{9, "rt_fma_soft_v2f64"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"overlaps GC-root slots for rt_fma_soft_v2f64",
		},
		[]any{
			"vscr-neg-fma-soffs-overlap",
			true,
			xavPolDump(
				"xfn_vscrn9",
				0,
				[]any{
					[]any{0, "xfn_vscrn9"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 56},
					[]any{3, 5, -16, 3},
					[]any{14, 7, 5, -56},
					[]any{98, 7, 0, 0},
					[]any{9, "rt_fma_soft_v2f64"},
					[]any{2, 3, 5, -16},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"overlaps saved callee-saved register slot for rt_fma_soft_v2f64",
		},
		[]any{
			"vscr-neg-fma-uninit-out",
			true,
			xavPolDump(
				"xfn_vscrn10",
				0,
				[]any{
					[]any{0, "xfn_vscrn10"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 64},
					[]any{14, 7, 5, -64},
					[]any{9, "rt_fma_soft_v2f64"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"is not pre-initialized raw scratch for rt_fma_soft_v2f64",
		},
		[]any{
			"vscr-neg-fma-fx-out",
			true,
			xavPolDump(
				"xfn_vscrn11",
				0,
				[]any{
					[]any{0, "xfn_vscrn11"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 64},
					[]any{142, 5, -64, 8},
					[]any{142, 5, -56, 8},
					[]any{14, 7, 5, -64},
					[]any{9, "rt_fma_soft_v2f64"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"is not pre-initialized raw scratch for rt_fma_soft_v2f64",
		},
		[]any{
			"vscr-neg-fma-cfi-reload",
			true,
			xavPolDump(
				"xfn_vscrn12",
				0,
				[]any{
					[]any{0, "xfn_vscrn12"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{12, 4, 64},
					[]any{14, 7, 5, -64},
					[]any{98, 7, 0, 0},
					[]any{98, 7, 16, 0},
					[]any{98, 7, 32, 0},
					[]any{9, "rt_fma_soft_v2f64"},
					[]any{2, 10, 5, -64},
					[]any{14, 11, 10, -4},
					[]any{13, 11, 7},
					[]any{5, "ne", "rt_err_notfn"},
					[]any{2, 11, 10, 4},
					[]any{59, 11},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"unverified call-r target r11",
		},
		[]any{
			"vscr-neg-err-i64-msg",
			true,
			xavPolDump(
				"xfn_vscrn13",
				0,
				[]any{
					[]any{0, "xfn_vscrn13"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 7, 0},
					[]any{9, "rt_err_i64_msg"},
					[]any{70, 11, 0},
					[]any{4, 0, 999999999},
					[]any{3, 11, 328, 0},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"non-user-callable runtime routine: rt_err_i64_msg",
		},
		[]any{
			"vscr-neg-f64-fma-rdx-tc",
			true,
			xavPolDump(
				"xfn_vscrn14",
				0,
				[]any{
					[]any{0, "xfn_vscrn14"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 7, 7},
					[]any{4, 6, 7},
					[]any{70, 2, 0},
					[]any{9, "rt_b_f64_fma"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"thread-context pointer passed in rdx to rt_b_f64_fma",
		},
		[]any{
			"vscr-neg-f32-fma-rdx-fp",
			true,
			xavPolDump(
				"xfn_vscrn15",
				0,
				[]any{
					[]any{0, "xfn_vscrn15"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 7, 7},
					[]any{4, 6, 7},
					[]any{14, 2, 5, -16},
					[]any{9, "rt_b_f32_fma"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"frame pointer passed in rdx to rt_b_f32_fma",
		},
	}
}

// Negative soundness regressions for raw-return GC-root forgery, Tier A pal/lib wildcards, strict-unpriv
// capability bypasses (`secret_slot_random`, `make_pid`, `rt_clo_pal_*`), and raw pointers into `rt_b_map_*_raw`.
// local
func xavPolNegR360Cases() []any {
	return []any{
		[]any{
			"r360-neg-i64-bit-raw-gc-forge",
			nil,
			xavPolDump(
				"xfn_r360n1",
				1,
				[]any{
					[]any{0, "xfn_r360n1"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1},
					[]any{20, 7},
					[]any{4, 7, 16},
					[]any{9, "rt_b_i64_bit_raw"},
					[]any{3, 5, -16, 0},
					[]any{4, 7, 7},
					[]any{9, "rt_b_str"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"r360-neg-cmp-gc-forge",
			nil,
			xavPolDump(
				"xfn_r360n2",
				1,
				[]any{
					[]any{0, "xfn_r360n2"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1},
					[]any{20, 7},
					[]any{4, 7, 8},
					[]any{4, 6, 16},
					[]any{9, "rt_cmp"},
					[]any{3, 5, -16, 0},
					[]any{4, 7, 7},
					[]any{9, "rt_b_str"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"r360-neg-f64-unbox-gc-forge",
			nil,
			xavPolDump(
				"xfn_r360n3",
				1,
				[]any{
					[]any{0, "xfn_r360n3"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1},
					[]any{20, 7},
					[]any{4, 7, 8},
					[]any{9, "rt_f64_unbox"},
					[]any{3, 5, -16, 0},
					[]any{4, 7, 7},
					[]any{9, "rt_b_str"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"r360-neg-arena-enter-gc-forge",
			nil,
			xavPolDump(
				"xfn_r360n4",
				1,
				[]any{
					[]any{0, "xfn_r360n4"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 1},
					[]any{20, 7},
					[]any{9, "rt_arena_enter"},
					[]any{3, 5, -16, 0},
					[]any{4, 7, 7},
					[]any{9, "rt_b_str"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"R1 violation: raw/uninit value live in GC-root slot",
		},
		[]any{
			"r360-neg-strict-secret-slot-random",
			true,
			xavPolDump(
				"xfn_r360n5",
				0,
				[]any{
					[]any{0, "xfn_r360n5"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 7, 256},
					[]any{9, "rt_b_secret_slot_random"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"forbidden effectful runtime routine under --strict-unpriv: rt_b_secret_slot_random",
		},
		[]any{
			"r360-neg-strict-make-pid",
			true,
			xavPolDump(
				"xfn_r360n6",
				0,
				[]any{
					[]any{0, "xfn_r360n6"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 7, 8},
					[]any{9, "rt_b_make_pid"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"forbidden effectful runtime routine under --strict-unpriv: rt_b_make_pid",
		},
		[]any{
			"r360-neg-strict-clo-pal-mmap",
			true,
			xavPolDump(
				"xfn_r360n7",
				0,
				[]any{
					[]any{0, "xfn_r360n7"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{15, 0, "rt_clo_pal_mmap"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"forbidden lea-rip of effectful builtin closure under --strict-unpriv: rt_clo_pal_mmap",
		},
		[]any{
			"r360-neg-tiera-fbip-lib",
			nil,
			xavPolDump(
				"xfn_r360n8",
				0,
				[]any{
					[]any{0, "xfn_r360n8"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 7, 0},
					[]any{9, "rt_fbip_lib_init"},
					[]any{4, 0, 7},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"non-user-callable runtime routine: rt_fbip_lib_init",
		},
		[]any{
			"r360-neg-raw-map-get-raw",
			nil,
			xavPolDump(
				"xfn_r360n9",
				0,
				[]any{
					[]any{0, "xfn_r360n9"},
					[]any{18, 5},
					[]any{1, 5, 4},
					[]any{20, 0},
					[]any{4, 7, 4098},
					[]any{4, 6, 7},
					[]any{9, "rt_b_map_get_raw"},
					[]any{1, 4, 5},
					[]any{19, 5},
					[]any{21},
				},
			),
			"raw/unboxed value passed in rdi to rt_b_map_get_raw",
		},
		[]any{
			"r956-neg-bt-clob-dead-je",
			nil,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_r956c",
						0,
						0,
						true,
						[]any{[]any{0, "xfn_r956c"}, []any{4, 2, 99}, []any{4, 0, 7}, []any{21}},
					},
					[]any{
						"xfn_r956a",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_r956a"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{12, 4, 8},
							[]any{9, "xfn_r956c"},
							[]any{4, 7, 15},
							[]any{4, 6, 3},
							[]any{263, 7, 6},
							[]any{4, 2, 0},
							[]any{5, "e", ".Lb"},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
							[]any{0, ".Lb"},
							[]any{4, 0, 15},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
				},
			),
			"condition code 'e' reads non-CF flag after bt-rr (op 263)",
		},
		[]any{
			"r956-neg-bt-clob-dead-cmove",
			nil,
			xavPolFnsDump(
				[]any{
					[]any{
						"xfn_r956c2",
						0,
						0,
						true,
						[]any{[]any{0, "xfn_r956c2"}, []any{4, 2, 99}, []any{4, 0, 7}, []any{21}},
					},
					[]any{
						"xfn_r956b",
						0,
						80,
						true,
						[]any{
							[]any{0, "xfn_r956b"},
							[]any{18, 5},
							[]any{1, 5, 4},
							[]any{20, 0},
							[]any{12, 4, 8},
							[]any{9, "xfn_r956c2"},
							[]any{4, 7, 15},
							[]any{4, 6, 3},
							[]any{263, 7, 6},
							[]any{4, 2, 0},
							[]any{76, "e", 0, 7},
							[]any{4, 0, 7},
							[]any{1, 4, 5},
							[]any{19, 5},
							[]any{21},
						},
					},
				},
			),
			"condition code 'e' reads non-CF flag after bt-rr (op 263)",
		},
	}
}

// Execute the complete Phase V1/V2 MIR soundness policy self-test suite (rslots/ubnd units, positives, negatives and
// the 160-seed adversarial fuzzer). Positive ACR cases use public entries; negative ACR cases use internal entries.
func xavRunV1PolicyTests(rtA []any) (any, any, any, any) {
	rtB := xavMakeRtTablesOpts(true)
	poss := xavPolAcrPos(
		xavPolAcrPublic(),
		append(
			xavPolPosCases(),
			append(
				xavPolPosV2Cases(),
				append(
					xavPolPosV3Cases(),
					append(
						xavPolPosArityCases(),
						append(
							xavPolPosCloCases(),
							append(
								append(
									xavPolPosS1Cases(),
									append(
										xavPolPosS1NhrSlotCases(),
										append(
											xavPolPosS1NhrDeadCases(),
											append(xavPolPosS1NhrScopeCases(), xavPolPosS1NhrFphdrCases()),
										),
									),
								),
								append(
									xavPolPosJtblCopyCases(),
									append(
										xavPolPosIsrCases(),
										append(
											append(xavPolPosTsvAll(), xavPolPosFp3Cases()),
											append(
												append(xavPolPosBsxCases(), xavPolPosLinkCases()),
												append(xavPolPosVscrCases(), xavPolPosVscrExtCases()),
											),
										),
									),
								),
							),
						),
					),
				),
			),
		),
	)
	negs := xavPolAcrNeg(
		xavPolAcrInternal(),
		append(
			xavPolNegJtblCases(),
			append(
				xavPolNegCallCases(),
				append(
					xavPolNegV2JtblCases(),
					append(
						xavPolNegV2PolicyCases(),
						append(
							xavPolNegV3Cases(),
							append(
								xavPolNegArityCases(),
								append(
									xavPolNegCloCases(),
									append(
										xavPolNegS1FrameCases(),
										append(
											append(
												xavPolNegS1NhrCases(),
												append(
													xavPolNegS1NhrJoinCases(),
													append(
														xavPolNegS1NhrSlotCases(),
														append(
															xavPolNegS1NhrSlot2Cases(),
															append(
																xavPolNegS1NhrDeadCases(),
																append(
																	xavPolNegS1NhrDead2Cases(),
																	append(
																		xavPolNegS1NhrScopeCases(),
																		append(
																			xavPolNegS1NhrLaneSlotCases(),
																			append(xavPolNegS1NhrFphdrCases(), xavPolNegS1NhrCmpCases()),
																		),
																	),
																),
															),
														),
													),
												),
											),
											append(
												xavPolNegS1IpraCases(),
												append(
													xavPolNegS1R2Cases(),
													append(
														xavPolNegIsrCases(),
														append(
															append(xavPolNegTsvAll(), append(xavPolNegFp3Cases(), xavPolNegFp3bCases())),
															append(
																xavPolNegBsxCases(),
																append(
																	append(xavPolNegLinkCasesA(), xavPolNegLinkCasesB()),
																	append(
																		xavPolNegLinkAdrCases(),
																		append(
																			xavPolNegVscrCases(),
																			append(xavPolNegVscrExtCases(), append(xavPolNegR191Low4Cases(), xavPolNegR360Cases())),
																		),
																	),
																),
															),
														),
													),
												),
											),
										),
									),
								),
							),
						),
					),
				),
			),
		),
	)
	oku, erru := xavRunRslotsUbndUnitTests(rtA)
	if (oku == nil) {
		return nil, 0, 0, erru
	} else {
		okv, errv := xavRunVscrUnitTests()
		if (okv == nil) {
			return nil, 0, 0, errv
		} else {
			okp, np, errp := xavRunPolPosLoop(poss, rtA, rtB, 0)
			if (okp == nil) {
				return nil, 0, 0, errp
			} else {
				okn, nn, errn := xavRunPolNegLoop(negs, rtA, rtB, 0)
				if (okn == nil) {
					return nil, np, nn, errn
				} else {
					okf, nf, errf := xavPolFuzzLoop(0, 20261206, rtA, rtB)
					if (okf == nil) {
						return nil, np, alWrap((nn + nf)), errf
					} else {
						return true, np, alWrap((nn + nf)), nil
					}
				}
			}
		}
	}
}

