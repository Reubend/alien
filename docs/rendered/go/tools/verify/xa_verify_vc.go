// [Alien pure view (go) | 204 fns, 0 structs | 0 effectful]
package alien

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
func alVecGetOr(v any, i any, d any) any {
	xs, ok := v.([]any)
	if !ok {
		panic("vec-get-or: expected vec")
	}
	var idx int64
	switch iv := i.(type) {
	case int64:
		idx = iv
	case int:
		idx = int64(iv)
	default:
		panic("vec-get-or: expected integer index")
	}
	if idx < 0 {
		idx += int64(len(xs))
	}
	if idx < 0 || idx >= int64(len(xs)) {
		return d
	}
	return xs[idx]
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
func alListHeadOr(xs any, d any) any {
	if xs == nil {
		return d
	}
	switch v := xs.(type) {
	case AlPair:
		return v.Head
	case []any:
		if len(v) == 0 {
			return d
		}
		return v[0]
	default:
		panic("list-head-or: expected list")
	}
}
func alTail(x any) any { return x.(AlPair).Tail }
func alGet(m any, k any) any { if mp, ok := m.(map[any]any); ok { return mp[k] }; panic("get: expected map[any]any") }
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

// Create the initial symbolic state with canonical boolean literal terms t (id 0), nil (id 1), and t != nil.
func xanStInit() any {
	t0 := alPut(alPut(map[any]any{}, 0, []any{alSym("app"), alCons(alSym("bool-lit"), true), nil, alSym("bool")}), 1, []any{alSym("app"), alCons(alSym("bool-lit"), nil), nil, alSym("bool")})
	c0 := alPut(alPut(map[any]any{}, "bool:t", 0), "bool:nil", 1)
	return []any{2, t0, c0, nil, nil, []any{alCons(0, 1)}, 0, 0, nil, nil}
}

// Return the reserved symbolic term ID (0) representing boolean true.
func xanStTrueId() any {
	return 0
}

// Return the reserved symbolic term ID (1) representing boolean false/nil.
func xanStFalseId() any {
	return 1
}

// Return the path's trap-event log: (vec kind term-ids) entries for runtime checks that definitely executed.
func xanStEvs(st any) any {
	return alVecGetOr(st, 8, nil)
}

// Return the equivalence check-mode flag (non-nil: event sites must be justified by the log, never extend it).
func xanStMode(st any) any {
	return alVecGetOr(st, 9, nil)
}

// Allocate a new uncached symbolic term ID with the given descriptor in the state.
func xanStAllocFresh(st any, desc any) any {
	id := alAt(st, 0)
	return alCons(id, []any{
		alWrap((id + 1)),
		alPut(alAt(st, 1), id, desc),
		alAt(st, 2),
		alAt(st, 3),
		alAt(st, 4),
		alAt(st, 5),
		alAt(st, 6),
		alAt(st, 7),
		xanStEvs(st),
		xanStMode(st),
	})
}

// Hash-cons a deterministic symbolic term by string key so identical expressions share one term ID.
func xanStAllocCached(st any, key any, desc any) any {
	tc := alAt(st, 2)
	if alHas(tc, key) {
		return alCons(alGet(tc, key), st)
	} else {
		id := alAt(st, 0)
		return alCons(id, []any{
			alWrap((id + 1)),
			alPut(alAt(st, 1), id, desc),
			alPut(tc, key, id),
			alAt(st, 3),
			alAt(st, 4),
			alAt(st, 5),
			alAt(st, 6),
			alAt(st, 7),
			xanStEvs(st),
			xanStMode(st),
		})
	}
}

// Conjoin a canonical linear inequality hypothesis (lin <= 0) onto a symbolic path state.
func xanStAddLe(st any, lin any) any {
	return []any{
		alAt(st, 0),
		alAt(st, 1),
		alAt(st, 2),
		alCons(lin, alAt(st, 3)),
		alAt(st, 4),
		alAt(st, 5),
		alAt(st, 6),
		alAt(st, 7),
		xanStEvs(st),
		xanStMode(st),
	}
}

// Conjoin an exact integer equality (lin = 0) as both lin <= 0 and -lin <= 0.
func xanStAddEqInt(st any, lin any) any {
	return xanStAddLe(xanStAddLe(st, lin), xanLinNeg(lin))
}

// Record a term equality hypothesis (t1 = t2), also adding linear equalities when both terms are integers.
func xanStAddTeq(st any, t1 any, t2 any) any {
	if (t1 == t2) {
		return st
	} else {
		s1 := []any{
			alAt(st, 0),
			alAt(st, 1),
			alAt(st, 2),
			alAt(st, 3),
			alCons(alCons(t1, t2), alAt(st, 4)),
			alAt(st, 5),
			alAt(st, 6),
			alAt(st, 7),
			xanStEvs(st),
			xanStMode(st),
		}
		terms := alAt(s1, 1)
		if (alTruthy(xanTermIsIntP(t1, terms)) && alTruthy(xanTermIsIntP(t2, terms))) {
			return xanStAddEqInt(s1, xanLinDiff(t1, t2))
		} else {
			return s1
		}
	}
}

// Record a term disequality hypothesis (t1 != t2) onto a symbolic path state.
func xanStAddTne(st any, t1 any, t2 any) any {
	return []any{
		alAt(st, 0),
		alAt(st, 1),
		alAt(st, 2),
		alAt(st, 3),
		alAt(st, 4),
		alCons(alCons(t1, t2), alAt(st, 5)),
		alAt(st, 6),
		alAt(st, 7),
		xanStEvs(st),
		xanStMode(st),
	}
}

// Increment the state's verified VC and kernel-checked certificate counters.
func xanStBumpVc(st any, nVc any, nCert any) any {
	return []any{
		alAt(st, 0),
		alAt(st, 1),
		alAt(st, 2),
		alAt(st, 3),
		alAt(st, 4),
		alAt(st, 5),
		alWrap((alAt(st, 6) + nVc)),
		alWrap((alAt(st, 7) + nCert)),
		xanStEvs(st),
		xanStMode(st),
	}
}

// Return the state with a replaced trap-event log and check-mode flag (all path facts and counters kept).
func xanStWithEvs(st any, evs any, mode any) any {
	return []any{
		alAt(st, 0),
		alAt(st, 1),
		alAt(st, 2),
		alAt(st, 3),
		alAt(st, 4),
		alAt(st, 5),
		alAt(st, 6),
		alAt(st, 7),
		evs,
		mode,
	}
}

// Intern a cached symbolic term constrained to equal a specific exact BigInt constant.
func xanStIntConst(st any, n any) any {
	key := alCat("int:", alStr(n))
	tc := alAt(st, 2)
	if alHas(tc, key) {
		return alCons(alGet(tc, key), st)
	} else {
		ar := xanStAllocCached(st, key, []any{alSym("var"), alCat("__c_", alStr(n)), alSym("int")})
		id := alHead(ar)
		s1 := alTail(ar)
		s2 := xanStAddEqInt(s1, xanLinAdd(xanLinVar(id), xanLinConst((0 - n))))
		return alCons(id, s2)
	}
}

// Intern a cached symbolic literal term (string, symbol, or empty list) with its semantic kind.
func xanStLit(st any, val any, kind any) any {
	key := alCat("lit:", alStr(kind), ":", alStr(val))
	return xanStAllocCached(st, key, []any{alSym("app"), alCons(alSym("lit"), val), nil, kind})
}

// Conjoin lower and upper integer range hypotheses (lo <= vid <= hi) onto a symbolic state.
func xanStAssumeRange(st any, vid any, lo any, hi any) any {
	s1 := xanStAddLe(st, xanLinAdd(xanLinVarC(vid, -1), xanLinConst(lo)))
	s2 := xanStAddLe(s1, xanLinAdd(xanLinVar(vid), xanLinConst((0 - hi))))
	return s2
}

// Intern the cached non-negative container length term vlen(vid) bounded by [0, xan-vlen-max].
func xanStVlen(st any, vid any) any {
	key := alCat("vlen:", alStr(vid))
	tc := alAt(st, 2)
	if alHas(tc, key) {
		return alCons(alGet(tc, key), st)
	} else {
		ar := xanStAllocCached(st, key, []any{alSym("app"), alSym("vlen"), []any{vid}, alSym("int")})
		lid := alHead(ar)
		s1 := xanStAssumeRange(alTail(ar), lid, 0, xanVlenMax())
		return alCons(lid, s1)
	}
}

// Intern the cached positive ADT structural size term sizeof(tid) >= 1 for termination proofs.
func xanStSizeof(st any, tid any) any {
	key := alCat("sizeof:", alStr(tid))
	tc := alAt(st, 2)
	if alHas(tc, key) {
		return alCons(alGet(tc, key), st)
	} else {
		ar := xanStAllocCached(st, key, []any{alSym("app"), alSym("sizeof"), []any{tid}, alSym("int")})
		sid := alHead(ar)
		s1 := xanStAddLe(alTail(ar), xanLinAdd(xanLinVarC(sid, -1), xanLinConst(1)))
		return alCons(sid, s1)
	}
}

// Format a list of argument term IDs into a comma-separated hash-cons key fragment.
func xanIdsKey(ids any, acc any) any {
	if (ids == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xanIdsKey(alTail(ids), alCons(alCat(",", alStr(alHead(ids))), acc))
	}
}

// Intern a cached uninterpreted/interpreted application term (app op arg-ids kind) in the state, keyed by kind.
func xanStApp(st any, opKey any, op any, argIds any, kind0 any) any {
	kind := xanT12TermKindView(kind0)
	key := alCat(opKey, ":", formatSexp(kind), "(", xanIdsKey(argIds, nil), ")")
	return xanStAllocCached(st, key, []any{alSym("app"), op, argIds, kind})
}

// Check if a state is dead (contradictory under current path hypotheses)
// Returns (cons 'dead st-bumped) | (cons 'alive st) | (cons 'kernel-err msg)
func xanStCheckDead(st any) any {
	r := xanProveRefutation(alAt(st, 3), alAt(st, 4), alAt(st, 5), alAt(st, 0), alAt(st, 1))
	if alEq(alHead(r), alSym("ok")) {
		return alCons(alSym("dead"), xanStBumpVc(st, 0, 1))
	} else if alEq(alHead(r), alSym("kernel-err")) {
		return r
	} else {
		return alCons(alSym("alive"), st)
	}
}

// Discharge one VC by refuting the state's facts plus the negated-goal hypotheses `hyps`, counting one certified VC.
// local
func xanVcProveByRefuting(st any, hyps any, desc any) any {
	r := xanProveRefutation(hyps, alAt(st, 4), alAt(st, 5), alAt(st, 0), alAt(st, 1))
	if alEq(alHead(r), alSym("ok")) {
		return alCons(true, xanStBumpVc(st, 1, 1))
	} else if alEq(alHead(r), alSym("kernel-err")) {
		return alCons(nil, alTail(r))
	} else {
		return xanErrCat("Verification failed: could not prove ", desc)
	}
}

// Prove a single linear inequality lin <= 0 on state st (by refuting -lin + 1 <= 0, i.e., lin >= 1)
func xanVcProveLe(st any, lin any, desc any) any {
	return xanVcProveByRefuting(st, alCons(xanLinAdd(xanLinNeg(lin), xanLinConst(1)), alAt(st, 3)), desc)
}

// Prove integer non-zero (v != 0) by refuting v = 0
func xanVcProveNz(st any, vid any, desc any) any {
	return xanVcProveByRefuting(st, alCons(xanLinVar(vid), alCons(xanLinVarC(vid, -1), alAt(st, 3))), desc)
}

// Prove 0 <= idx < len for a vector/tuple access, labelling both VCs with the access description prefix.
// local
func xanVcProveIndex(st any, idx any, lenId any, what any) any {
	return xanLetOk(
		(r1(xanVcProveLe(st, xanLinVarC(idx, -1), alCat(what, " index >= 0"))))(),
		xanVcProveLe(r1, xanLinLt(idx, lenId), alCat(what, " index < len")),
	)
}

// Prove integer equality v1 = v2
func xanVcProveIntEq(st any, v1 any, v2 any, desc any) any {
	return xanLetOk(
		(r1(xanVcProveLe(st, xanLinDiff(v1, v2), desc)))(),
		xanVcProveLe(r1, xanLinDiff(v2, v1), desc),
	)
}

// Prove range lo <= vid <= hi
func xanVcProveRange(st any, vid any, lo any, hi any, desc any) any {
	return xanLetOk(
		(r1(
			xanVcProveLe(
				st,
				xanLinAdd(xanLinVarC(vid, -1), xanLinConst(lo)),
				alCat(desc, " >= ", alStr(lo)),
			),
		))(),
		xanVcProveLe(
			r1,
			xanLinAdd(xanLinVar(vid), xanLinConst((0 - hi))),
			alCat(desc, " <= ", alStr(hi)),
		),
	)
}

// Prove all states in a list are dead (used for proving any boolean condition!)
func xanVcRefuteAllStates(sts any, desc any, vcAcc any, certAcc any) any {
	if (sts == nil) {
		return alCons(true, alCons(vcAcc, certAcc))
	} else {
		st := alHead(sts)
		r := xanProveRefutation(alAt(st, 3), alAt(st, 4), alAt(st, 5), alAt(st, 0), alAt(st, 1))
		if alEq(alHead(r), alSym("ok")) {
			return xanVcRefuteAllStates(alTail(sts), desc, alWrap((vcAcc + 1)), alWrap((certAcc + 1)))
		} else if alEq(alHead(r), alSym("kernel-err")) {
			return alCons(nil, alTail(r))
		} else {
			return xanErrCat("Verification failed: could not prove ", desc)
		}
	}
}

// Filter out provably dead states from a list (with branch limit!)
func xanVcPruneStates(sts any, acc any) any {
	if (sts == nil) {
		return alCons(true, reverse(acc))
	} else {
		dr := xanStCheckDead(alHead(sts))
		if alEq(alHead(dr), alSym("kernel-err")) {
			return alCons(nil, alTail(dr))
		} else if alEq(alHead(dr), alSym("dead")) {
			return xanVcPruneStates(alTail(sts), acc)
		} else {
			return xanVcPruneStates(alTail(sts), alCons(alTail(dr), acc))
		}
	}
}

// Filter out provably dead (value, kind, state) evaluation branches using the kernel-gated refuter.
func xanVcPruneBranches(brs any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		br := alHead(brs)
		dr := xanStCheckDead(alAt(br, 2))
		if alEq(alHead(dr), alSym("kernel-err")) {
			return alCons(nil, alTail(dr))
		} else if alEq(alHead(dr), alSym("dead")) {
			return xanVcPruneBranches(alTail(brs), acc)
		} else {
			return xanVcPruneBranches(alTail(brs), alCons([]any{alAt(br, 0), alAt(br, 1), alTail(dr)}, acc))
		}
	}
}

// Does kind k occur in the kind list ks (exact `equal`, kinds may carry pattern or type text)?
func xanEvKindInP(k any, ks any) any {
	if (ks == nil) {
		return nil
	} else if alEqual(k, alHead(ks)) {
		return true
	} else {
		return xanEvKindInP(k, alTail(ks))
	}
}

// Are terms a and b provably equal on this path (identical ids, or a kernel-certified refutation of a != b)?
func xanEvTermEqP(st any, a any, b any) any {
	if (a == b) {
		return true
	} else if (!(alEqual(xanTermKind(a, alAt(st, 1)), xanTermKind(b, alAt(st, 1))))) {
		return nil
	} else {
		return alEq(alHead(xanStCheckDead(xanStAddTne(st, a, b))), alSym("dead"))
	}
}

// Are two term-id lists of equal length pairwise provably equal on this path?
func xanEvTermsEqP(st any, as any, bs any) any {
	if ((as == nil) && (bs == nil)) {
		return true
	} else if ((as == nil) || (bs == nil)) {
		return nil
	} else if alTruthy(xanEvTermEqP(st, alHead(as), alHead(bs))) {
		return xanEvTermsEqP(st, alTail(as), alTail(bs))
	} else {
		return nil
	}
}

// Does the event log hold an event whose kind is in ks and whose terms are provably equal to tids?
func xanEvLoggedP(st any, ks any, tids any, evs any) any {
	if (evs == nil) {
		return nil
	} else if (alTruthy(xanEvKindInP(alAt(alHead(evs), 0), ks)) &&
		alTruthy(xanEvTermsEqP(st, alAt(alHead(evs), 1), tids))) {
		return true
	} else {
		return xanEvLoggedP(st, ks, tids, alTail(evs))
	}
}

// Append a path fact (never a runtime check) to the trap-event log in every mode, e.g. a `deriv` (r a b) entry.
func xanStAddEvFact(st any, kind any, tids any) any {
	return xanStWithEvs(st, alCons([]any{kind, tids}, xanStEvs(st)), xanStMode(st))
}

// Record an `int-ok` fact for every validated i64 constructor argument: a payload or generic field read back from the
// freshly built value is bound unvalidated, yet is that same integer term. The fact only ever justifies such an exact
// read-back (xan-ev-int-ok-rb-p), never a term that is merely provably equal to the argument.
func xanStAddIntFacts(st any, aids any, aks any) any {
	if ((aids == nil) || (aks == nil)) {
		return st
	} else if alTruthy(xanIntKP(alHead(aks))) {
		return xanStAddIntFacts(
			xanStAddEvFact(st, alSym("int-ok"), []any{alHead(aids)}),
			alTail(aids),
			alTail(aks),
		)
	} else {
		return xanStAddIntFacts(st, alTail(aids), alTail(aks))
	}
}

// Is term id x in the id list xs?
func xanEvIdInP(x any, xs any) any {
	if (xs == nil) {
		return nil
	} else if (x == alHead(xs)) {
		return true
	} else {
		return xanEvIdInP(x, alTail(xs))
	}
}

// Seed the integer-known id set with the terms of logged int/fix61/raw64 checks (runtime checks that executed).
func xanEvIntSeed(evs any, acc any) any {
	if (evs == nil) {
		return acc
	} else if alTruthy(xanEvKindInP(alAt(alHead(evs), 0), []any{alSym("int"), alSym("fix"), alSym("raw")})) {
		return xanEvIntSeed(alTail(evs), alCons(alHead(alAt(alHead(evs), 1)), acc))
	} else {
		return xanEvIntSeed(alTail(evs), acc)
	}
}

// Collect the argument term ids of the `int-ok` facts on this path (validated i64 constructor arguments).
func xanEvIntOkIds(evs any, acc any) any {
	if (evs == nil) {
		return acc
	} else if alEq(alAt(alHead(evs), 0), alSym("int-ok")) {
		return xanEvIntOkIds(alTail(evs), alCons(alHead(alAt(alHead(evs), 1)), acc))
	} else {
		return xanEvIntOkIds(alTail(evs), acc)
	}
}

// Is term tid an exact read-back of a validated i64 constructor argument (an `int-ok` id in oks)? Either that argument's
// own term (a match binder on a constructor term binds the payload term itself) or a struct accessor applied directly to
// an `smake` term whose accessed argument is one. Structural only: a term that is merely provably equal to such an
// argument (through a requires equality that never ran, say) is not a read-back, so an unrelated constructor call on a
// validated x can never stand in for an integer check on an unvalidated element (rev-1 R34 HIGH-2).
func xanEvIntOkRbP(st any, tid any, oks any) any {
	return alOr(
		xanEvIdInP(tid, oks),
		func() any {
			return func() any {
				d := alGet(alAt(st, 1), tid)
				return alAnd(
					(!(d == nil)),
					func() any {
						return alAnd(
							alEq(alAt(d, 0), alSym("app")),
							func() any {
								return alAnd(
									pairp(alAt(d, 1)),
									func() any {
										return alAnd(
											alEq(alHead(alAt(d, 1)), alSym("sget")),
											func() any {
												return alAnd(
													pairp(alAt(d, 2)),
													func() any {
														return func() any {
															sd := alGet(alAt(st, 1), alHead(alAt(d, 2)))
															return alAnd(
																(!(sd == nil)),
																func() any {
																	return alAnd(
																		alEq(alAt(sd, 0), alSym("app")),
																		func() any {
																			return alAnd(
																				pairp(alAt(sd, 1)),
																				func() any {
																					return alAnd(
																						alEq(alHead(alAt(sd, 1)), alSym("smake")),
																						func() any {
																							return alAnd(
																								alEq(alTail(alAt(sd, 1)), alHead(alTail(alAt(d, 1)))),
																								func() any {
																									return func() any {
																										aid := nth(alTail(alTail(alAt(d, 1))), alAt(sd, 2))
																										return alAnd((!(aid == nil)), func() any { return xanEvIdInP(aid, oks) })
																									}()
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
														}()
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
			}()
		},
	)
}

// Add every derivation operand that is an exact int-ok read-back to an integer-known id set.
func xanEvIntRbSeed(st any, evs any, oks any, acc any) any {
	if (evs == nil) {
		return acc
	} else if alEq(alAt(alHead(evs), 0), alSym("deriv")) {
		ids := alAt(alHead(evs), 1)
		a1 := func() any { if ((!(alTruthy(xanEvIdInP(nth(1, ids), acc)))) && alTruthy(xanEvIntOkRbP(st, nth(1, ids), oks))) { return alCons(nth(1, ids), acc) }; return acc }()
		a2 := func() any { if ((!(alTruthy(xanEvIdInP(nth(2, ids), a1)))) && alTruthy(xanEvIntOkRbP(st, nth(2, ids), oks))) { return alCons(nth(2, ids), a1) }; return a1 }()
		return xanEvIntRbSeed(st, alTail(evs), oks, a2)
	} else {
		return xanEvIntRbSeed(st, alTail(evs), oks, acc)
	}
}

// One closure step over `deriv` (r a b) facts: r known gives a and b; a and b known give r.
func xanEvIntStep(k any, evs any) any {
	if (evs == nil) {
		return k
	} else {
		e := alHead(evs)
		if (!(alEq(alAt(e, 0), alSym("deriv")))) {
			return xanEvIntStep(k, alTail(evs))
		} else {
			ids := alAt(e, 1)
			r := nth(0, ids)
			a := nth(1, ids)
			b := nth(2, ids)
			k1 := func() any {
				if alTruthy(xanEvIdInP(r, k)) {
					ka := func() any { if alTruthy(xanEvIdInP(a, k)) { return k }; return alCons(a, k) }()
					if alTruthy(xanEvIdInP(b, ka)) {
						return ka
					} else {
						return alCons(b, ka)
					}
				} else if (alTruthy(xanEvIdInP(a, k)) && alTruthy(xanEvIdInP(b, k))) {
					return alCons(r, k)
				} else {
					return k
				}
			}()
			return xanEvIntStep(k1, alTail(evs))
		}
	}
}

// Saturate the integer-known id set (each step only grows it; the ids are finite).
func xanEvIntClose(k any, evs any) any {
	k2 := xanEvIntStep(k, evs)
	if (xanProperListLen(k2) == xanProperListLen(k)) {
		return k
	} else {
		return xanEvIntClose(k2, evs)
	}
}

// Does some id of k provably equal term tid on this path?
func xanEvAnyEqP(st any, tid any, k any) any {
	if (k == nil) {
		return nil
	} else if alTruthy(xanEvTermEqP(st, tid, alHead(k))) {
		return true
	} else {
		return xanEvAnyEqP(st, tid, alTail(k))
	}
}

// Is "term tid is an exact integer" established on this path? Either by a logged int, fix61 or raw64 check (on tid or a
// provably equal term), closed under derivations, or by an exact read-back of a validated constructor argument (the
// read-back term itself, or a derivation closed over such read-backs and checks). int-ok facts never close through
// provable equality: an argument x that some constructor received is not an integer check on any term equal to x.
func xanEvIntKnownP(st any, tid any) any {
	evs := xanStEvs(st)
	kc := xanEvIntClose(xanEvIntSeed(evs, nil), evs)
	if alTruthy(xanEvIdInP(tid, kc)) {
		return true
	} else {
		oks := xanEvIntOkIds(evs, nil)
		if ((!(oks == nil)) && alTruthy(xanEvIntOkRbP(st, tid, oks))) {
			return true
		} else if ((!(oks == nil)) &&
			alTruthy(xanEvIdInP(tid, xanEvIntClose(xanEvIntRbSeed(st, evs, oks, kc), evs)))) {
			return true
		} else {
			return xanEvAnyEqP(st, tid, kc)
		}
	}
}

// Is term tid integer-known from exact read-backs alone (an int-ok read-back, or a derivation closed over such
// read-backs only), with no logged check and no provable equality involved?
func xanEvIntRbKnownP(st any, tid any, oks any) any {
	return alOr(
		xanEvIntOkRbP(st, tid, oks),
		func() any {
			return xanEvIdInP(tid, xanEvIntClose(xanEvIntRbSeed(st, xanStEvs(st), oks, nil), xanStEvs(st)))
		},
	)
}

// Can this runtime check never trap? An integer check on an exact read-back of a validated constructor argument (or on a
// derivation over such read-backs), a two-operand numeric check on two of them, or a fix61/raw64 check on one whose range
// is provable. Such a vacuous check is no trap event, so normal mode never logs it: re-reading x out of a constructor of x
// tests nothing, and must never stand in for a real check on another term that a requires equality equates with x
// (rev-1 R34 HIGH-2). In check mode the same check is still justified through xan-ev-int-known-p.
func xanEvVacuousP(st any, kind any, tids any) any {
	oks := xanEvIntOkIds(xanStEvs(st), nil)
	if (oks == nil) {
		return nil
	} else if alEq(kind, alSym("int")) {
		return xanEvIntRbKnownP(st, alHead(tids), oks)
	} else if (alEq(kind, alSym("num2")) || alEq(kind, alSym("num2d")) || alEq(kind, alSym("num2i"))) {
		return alAnd(
			xanEvIntRbKnownP(st, alHead(tids), oks),
			func() any {
				return xanEvIntRbKnownP(st, alHead(alTail(tids)), oks)
			},
		)
	} else if (alEq(kind, alSym("fix")) || alEq(kind, alSym("raw"))) {
		return alAnd(
			xanEvIntRbKnownP(st, alHead(tids), oks),
			func() any {
				return alHead(func() any { if alEq(kind, alSym("fix")) { return xanVcProveRange(st, alHead(tids), xanFxMin(), xanFxMax(), "vacuous fix61 check") }; return xanVcProveRange(st, alHead(tids), xanI64RawMin(), xanI64RawMax(), "vacuous raw64 check") }())
			},
		)
	} else {
		return nil
	}
}

// Error for a runtime check that the other body never performed (so one body may trap where the other returns); the
// equivalence driver prefixes the function name.
func xanEvFail(kind any) any {
	return alCons(nil, alCat("runtime check (", formatSexp(kind), ") performed by one body is missing from the other, so one may trap where the other returns"))
}

// Justify one check-mode event: an identical-kind logged event on provably equal terms, an integer check implied
// by a logged integer/range check (two known-integer operands never trap: a divisor was proved nonzero on this path),
// or a fix61/raw64 range provable from the path once integrality is known.
func xanEvJustify(st any, kind any, tids any) any {
	if alTruthy(xanEvLoggedP(
		st,
		func() any { if alEq(kind, alSym("raw")) { return []any{alSym("raw"), alSym("fix")} }; return []any{kind} }(),
		tids,
		xanStEvs(st),
	)) {
		return alCons(true, st)
	} else if (alEq(kind, alSym("int")) && alTruthy(xanEvIntKnownP(st, alHead(tids)))) {
		return alCons(true, st)
	} else if ((alEq(kind, alSym("num2")) || alEq(kind, alSym("num2d")) || alEq(kind, alSym("num2i"))) &&
		alTruthy(xanEvIntKnownP(st, alHead(tids))) &&
		alTruthy(xanEvIntKnownP(st, alHead(alTail(tids))))) {
		return alCons(true, st)
	} else if ((alEq(kind, alSym("fix")) || alEq(kind, alSym("raw"))) &&
		alTruthy(xanEvIntKnownP(st, alHead(tids)))) {
		r := func() any { if alEq(kind, alSym("fix")) { return xanVcProveRange(st, alHead(tids), xanFxMin(), xanFxMax(), "equivalence fix61 check") }; return xanVcProveRange(st, alHead(tids), xanI64RawMin(), xanI64RawMax(), "equivalence raw64 check") }()
		if alTruthy(alHead(r)) {
			return r
		} else {
			return xanEvFail(kind)
		}
	} else {
		return xanEvFail(kind)
	}
}

// Record (normal mode), justify (check mode) or ignore (mode 'off) one runtime-check event on a path state; a check that
// can never trap (xan-ev-vacuous-p) is not recorded.
func xanStEvent(st any, kind any, tids any) any {
	m := xanStMode(st)
	if (m == nil) {
		if alTruthy(xanEvVacuousP(st, kind, tids)) {
			return alCons(true, st)
		} else {
			return alCons(true, xanStWithEvs(st, alCons([]any{kind, tids}, xanStEvs(st)), nil))
		}
	} else if alEq(m, alSym("off")) {
		return alCons(true, st)
	} else {
		return xanEvJustify(st, kind, tids)
	}
}

// Silence event logging/checking on a state (contract evaluation is never executed by compiled code).
func xanStEvOff(st any) any {
	return xanStWithEvs(st, xanStEvs(st), alSym("off"))
}

// Restore the trap-event log and mode of `from` onto `st` after a silenced contract evaluation.
func xanStEvRestore(st any, from any) any {
	return xanStWithEvs(st, xanStEvs(from), xanStMode(from))
}

// Restore the trap-event log and mode of `from` onto every state in a list.
func xanStEvRestoreList(sts any, from any, acc any) any {
	if (sts == nil) {
		return reverse(acc)
	} else {
		return xanStEvRestoreList(alTail(sts), from, alCons(xanStEvRestore(alHead(sts), from), acc))
	}
}

// Reset each (env . state) pair to an empty trap-event log in normal mode (the entry state after a silenced requires).
func xanStEvResetEsts(ests any, acc any) any {
	if (ests == nil) {
		return reverse(acc)
	} else {
		return xanStEvResetEsts(
			alTail(ests),
			alCons(alCons(alHead(alHead(ests)), xanStWithEvs(alTail(alHead(ests)), nil, nil)), acc),
		)
	}
}

// Global VC Environment accessors
// genv = (vec smap dmap vmap fnmap tsigs cg cur-fn cur-p-ids cur-decs cur-adt-ps inline-depth sopmap tctx)
// Return the struct declarations map from the global VC environment.
func xanGeSmap(g any) any {
	return alAt(g, 0)
}

// Return the ADT data declarations map from the global VC environment.
func xanGeDmap(g any) any {
	return alAt(g, 1)
}

// Return the ADT variant-to-declaration map from the global VC environment.
func xanGeVmap(g any) any {
	return alAt(g, 2)
}

// Return the parsed defun declarations map from the global VC environment.
func xanGeFnmap(g any) any {
	return alAt(g, 3)
}

// Return the verified typed function signatures map from the global VC environment.
func xanGeTsigs(g any) any {
	return alAt(g, 4)
}

// Return the pure function call graph from the global VC environment.
func xanGeCg(g any) any {
	return alAt(g, 5)
}

// Return the currently verified function name (or nil in contract/equiv contexts to disable self-IH).
func xanGeCurFn(g any) any {
	return alAt(g, 6)
}

// Return the symbolic parameter term IDs of the currently verified function.
func xanGeCurPids(g any) any {
	return alAt(g, 7)
}

// Return the evaluated entry decreases-measure term IDs for the currently verified recursive function.
func xanGeCurDecs(g any) any {
	return alAt(g, 8)
}

// Return the (param-index . term-id) list of ADT parameters used for structural termination.
func xanGeCurAdts(g any) any {
	return alAt(g, 9)
}

// Return the current non-recursive callee inlining depth (capped at 4).
func xanGeIdepth(g any) any {
	return alAt(g, 10)
}

// Return the struct operator lookup table (make-S, S-f, S-with-f) from the global VC environment.
func xanGeSopmap(g any) any {
	return alAt(g, 11)
}

// Return the type resolution context (vec tmap norm-amap tp-bind tp-set ep-set) from the global VC environment.
func xanGeTctx(g any) any {
	return alAt(g, 12)
}

// Return type parameter kinds for annotations in the current function's expressions.
func xanGeTparams(g any) any {
	tc := alVecGetOr(g, 12, nil)
	if (tc == nil) {
		return nil
	} else {
		return alAt(tc, 2)
	}
}

// Change lexical type scope when entering a callee while preserving the verification context.
func xanGeWithScope(g any, depth any, tpBind any) any {
	otctx := alVecGetOr(g, 12, nil)
	ntctx := func() any { if (otctx == nil) { return nil }; return []any{alAt(otctx, 0), alAt(otctx, 1), tpBind, alAt(otctx, 3), alAt(otctx, 4)} }()
	return []any{
		alAt(g, 0),
		alAt(g, 1),
		alAt(g, 2),
		alAt(g, 3),
		alAt(g, 4),
		alAt(g, 5),
		alAt(g, 6),
		alAt(g, 7),
		alAt(g, 8),
		alAt(g, 9),
		depth,
		alAt(g, 11),
		ntctx,
	}
}

// Clone the global VC environment for inlining a callee with updated depth and callee type context.
func xanGeWithInline(g any, d any, newTctx any) any {
	return []any{
		alAt(g, 0),
		alAt(g, 1),
		alAt(g, 2),
		alAt(g, 3),
		alAt(g, 4),
		alAt(g, 5),
		alAt(g, 6),
		alAt(g, 7),
		alAt(g, 8),
		alAt(g, 9),
		d,
		alAt(g, 11),
		newTctx,
	}
}

// Clone the global VC environment for verifying a lambda body with self-recursion IH disabled.
func xanGeForLambda(g any) any {
	return []any{
		alAt(g, 0),
		alAt(g, 1),
		alAt(g, 2),
		alAt(g, 3),
		alAt(g, 4),
		alAt(g, 5),
		nil,
		alAt(g, 7),
		nil,
		alAt(g, 9),
		alAt(g, 10),
		alAt(g, 11),
		alAt(g, 12),
	}
}

// Constrain vlen(vid) = n exactly (a literal or fixed-arity vector/tuple term).
func xanStAssumeVlen(st any, vid any, n any) any {
	lr := xanStVlen(st, vid)
	return xanStAddEqInt(alTail(lr), xanLinAdd(xanLinVar(alHead(lr)), xanLinConst((0 - n))))
}

// Constrain vlen(vid) = N for a fixed-arity (tuple T1 ... TN) symbolic term.
func xanStAssumeTupleLen(st any, vid any, tk any) any {
	return xanStAssumeVlen(st, vid, xanProperListLen(alTail(tk)))
}

// Resolve a raw type expression inside a function body (bind/mv-let/lambda) into (expanded-type . kind).
func xanVcResolveLocalKind(rawTy any, genv any, allowVal any, ctx any) any {
	tctx := xanGeTctx(genv)
	tmap := alAt(tctx, 0)
	normAmap := alAt(tctx, 1)
	tpBind := alAt(tctx, 2)
	tpSet := alAt(tctx, 3)
	epSet := alAt(tctx, 4)
	return xanLetOk(
		(exp(func() any { if alTruthy(allowVal) { return xanResolveRetTypeExpr(rawTy, tmap, normAmap, tpSet, epSet, ctx) }; return xanResolveTypeExpr(rawTy, tmap, normAmap, tpSet, epSet, ctx) }()))(),
		func() any {
			if alTruthy(xanTypeMentionsFutureP(exp, xanGeSmap(genv), xanGeDmap(genv), map[any]any{})) {
				return alCons(nil, alCat("Verification error in ", ctx, ": future / (future T) is impure concurrency and fails closed"))
			} else {
				k := xanTypeKind(exp, xanGeSmap(genv), xanGeDmap(genv), tpBind)
				if (k == nil) {
					return alCons(nil, alCat("Unmodeled type in ", ctx, ": ", alStr(exp)))
				} else {
					return alCons(true, alCons(exp, k))
				}
			}
		}(),
	)
}

// Build type-param binding map from formal tparams and actual type-arg kinds
func xanBindTparams(tps any, ks any, m any) any {
	if ((tps == nil) || (ks == nil)) {
		return m
	} else {
		return xanBindTparams(alTail(tps), alTail(ks), alPut(m, alHead(tps), alHead(ks)))
	}
}

// Unify formal type expression against actual kind to infer polymorphic type parameters (an unvalidated actual
// binds through its validated shape; trust is tracked on values, never inside type arguments).
func xanUnifyOne(fty0 any, ak0 any, tpSet any, bind any) any {
	ak := xanStripUtd(ak0)
	fty := xanT12FtyBase(fty0)
	if (symbolp(fty) && alHas(tpSet, fty)) {
		if alHas(bind, fty) {
			prev := alGet(bind, fty)
			if alTruthy(xanKindCompatP(ak, prev)) {
				return alCons(true, bind)
			} else if (alTruthy(xanT12RefKP(prev)) && alTruthy(xanKindCompatP(ak, xanT12RefKBase(prev)))) {
				return alCons(true, bind)
			} else if (alEq(prev, alSym("empty-list")) && alTruthy(xanListKindP(ak))) {
				return alCons(true, alPut(bind, fty, ak))
			} else if (alEq(prev, alSym("null")) &&
				(alTruthy(xanListKindP(ak)) || alTruthy(xanOptKindP(ak)) || alEq(ak, alSym("bool")))) {
				return alCons(true, alPut(bind, fty, ak))
			} else {
				return alCons(nil, nil)
			}
		} else {
			return alCons(true, alPut(bind, fty, ak))
		}
	} else if (pairp(fty) && alTruthy(xanProperListP(fty)) && symbolp(alHead(fty))) {
		hs := stringDowncase(alStr(alHead(fty)))
		n := xanProperListLen(fty)
		if (alEqual(hs, "?") && (n == 2)) {
			if alTruthy(xanOptKindP(ak)) {
				return xanUnifyOne(alHead(alTail(fty)), alTail(ak), tpSet, bind)
			} else if alEq(ak, alSym("null")) {
				return alCons(true, bind)
			} else {
				return xanUnifyOne(alHead(alTail(fty)), ak, tpSet, bind)
			}
		} else if (alEqual(hs, "tuple") && (n >= 2) && alTruthy(xanTupleKindP(ak))) {
			return xanUnifyList(alTail(fty), alTail(ak), tpSet, bind)
		} else if (alEqual(hs, "values") && (n >= 2) && alTruthy(xanValuesKindP(ak))) {
			return xanUnifyList(alTail(fty), alTail(ak), tpSet, bind)
		} else if (alEqual(hs, "list") && (n == 2) && pairp(ak) && alEq(alHead(ak), alSym("list"))) {
			return xanUnifyOne(alHead(alTail(fty)), alTail(ak), tpSet, bind)
		} else if (alEqual(hs, "pid") && (n == 2) && pairp(ak) && alEq(alHead(ak), alSym("pid"))) {
			return xanUnifyOne(alHead(alTail(fty)), alTail(ak), tpSet, bind)
		} else if (alEqual(hs, "or") &&
			(n >= 3) &&
			alTruthy(xanUnionKindP(ak)) &&
			(xanProperListLen(alTail(fty)) == xanProperListLen(alTail(ak)))) {
			return xanUnifyList(alTail(fty), alTail(ak), tpSet, bind)
		} else if ((alEqual(hs, "vec") || alEqual(hs, "!vec")) &&
			(n == 2) &&
			pairp(ak) &&
			alEq(alHead(ak), alSym("vec"))) {
			return xanUnifyOne(alHead(alTail(fty)), alTail(ak), tpSet, bind)
		} else if (alEqual(hs, "pvec") && (n == 2) && pairp(ak) && alEq(alHead(ak), alSym("pvec"))) {
			return xanUnifyOne(alHead(alTail(fty)), alTail(ak), tpSet, bind)
		} else if ((alEqual(hs, "map") || alEqual(hs, "!map")) &&
			(n == 3) &&
			pairp(ak) &&
			alEq(alHead(ak), alSym("map")) &&
			pairp(alTail(ak))) {
			return xanLetOk(
				(b1(xanUnifyOne(nth(1, fty), alHead(alTail(ak)), tpSet, bind)))(),
				xanUnifyOne(nth(2, fty), alTail(alTail(ak)), tpSet, b1),
			)
		} else if (alEqual(hs, "pair") &&
			(n == 3) &&
			pairp(ak) &&
			alEq(alHead(ak), alSym("pair")) &&
			pairp(alTail(ak))) {
			return xanLetOk(
				(b1(xanUnifyOne(nth(1, fty), alHead(alTail(ak)), tpSet, bind)))(),
				xanUnifyOne(nth(2, fty), alTail(alTail(ak)), tpSet, b1),
			)
		} else if (alEqual(hs, "fn") &&
			((n == 3) || (n == 4)) &&
			alTruthy(xanProperListP(nth(1, fty))) &&
			pairp(ak) &&
			(alEq(alHead(ak), alSym("fn")) || alEq(alHead(ak), alSym("fn-eff")))) {
			akBody := func() any { if alEq(alHead(ak), alSym("fn-eff")) { return alTail(alTail(ak)) }; return alTail(ak) }()
			if pairp(akBody) {
				return xanLetOk(
					(b1(xanUnifyList(nth(1, fty), alHead(akBody), tpSet, bind)))(),
					xanUnifyOne(nth(2, fty), alTail(akBody), tpSet, b1),
				)
			} else {
				return alCons(true, bind)
			}
		} else if (pairp(ak) &&
			(alEq(alHead(ak), alSym("struct")) || alEq(alHead(ak), alSym("data"))) &&
			alEq(alHead(fty), alHead(alTail(ak)))) {
			return xanUnifyList(alTail(fty), alTail(alTail(ak)), tpSet, bind)
		} else {
			return alCons(true, bind)
		}
	} else {
		return alCons(true, bind)
	}
}

// Pointwise-unify formal field types against actual argument kinds to infer generic type parameters.
func xanUnifyList(ftys any, aks any, tpSet any, bind any) any {
	if ((ftys == nil) && (aks == nil)) {
		return alCons(true, bind)
	} else if ((ftys == nil) || (aks == nil)) {
		return alCons(nil, nil)
	} else {
		return xanLetOk(
			(r(xanUnifyOne(alHead(ftys), alHead(aks), tpSet, bind)))(),
			xanUnifyList(alTail(ftys), alTail(aks), tpSet, r),
		)
	}
}

// Extract the list of raw field type expressions from (field-name . field-type) specs.
func xanExtractFieldTypes(fspecs any, acc any) any {
	if (fspecs == nil) {
		return reverse(acc)
	} else {
		return xanExtractFieldTypes(alTail(fspecs), alCons(alTail(alHead(fspecs)), acc))
	}
}

// Resolve every formal type parameter against a unification map, failing if any remains unconstrained.
func xanResolveTpArgs(tps any, bind any, acc any) any {
	if (tps == nil) {
		return alCons(true, reverse(acc))
	} else if alHas(bind, alHead(tps)) {
		return xanResolveTpArgs(alTail(tps), bind, alCons(alGet(bind, alHead(tps)), acc))
	} else {
		return alCons(nil, nil)
	}
}

// Lookup struct op kind: returns nil or (vec 'make sname) | (vec 'get sname fidx fty) | (vec 'with sname fidx fty)
func xanLookupStructOp(sym any, smap any, snames any) any {
	if (snames == nil) {
		return nil
	} else {
		sn := alHead(snames)
		sstr := stringDowncase(alStr(sn))
		srec := alGet(smap, sn)
		fields := alAt(srec, 1)
		if alEq(sym, sym(alCat("make-", sstr))) {
			return []any{alSym("make"), sn, srec}
		} else {
			fr := xanLookupStructFieldOp(sym, sstr, sn, srec, fields, 0)
			if (!(fr == nil)) {
				return fr
			} else {
				return xanLookupStructOp(sym, smap, alTail(snames))
			}
		}
	}
}

// Match a symbol against a struct's generated field accessor (S-f) or updater (S-with-f) names.
func xanLookupStructFieldOp(sym any, sstr any, sn any, srec any, fields any, idx any) any {
	if (fields == nil) {
		return nil
	} else {
		f := alHead(fields)
		fstr := stringDowncase(alStr(alHead(f)))
		if alEq(sym, sym(alCat(sstr, "-", fstr))) {
			return []any{alSym("get"), sn, srec, idx, alTail(f)}
		} else if alEq(sym, sym(alCat(sstr, "-with-", fstr))) {
			return []any{alSym("with"), sn, srec, idx, alTail(f)}
		} else {
			return xanLookupStructFieldOp(sym, sstr, sn, srec, alTail(fields), alWrap((idx + 1)))
		}
	}
}

// Evaluate a list of argument expressions sequentially across branches
// Returns (cons t (list (vec arg-ids arg-kinds st))) | (cons nil err)
// Evaluate argument expressions with optional per-argument expected kinds (bidirectional inference)
func xanVcEvalArgsTyped(args any, expKs any, env any, st any, genv any) any {
	return xanVcEvalArgsTypedLoop(args, expKs, env, []any{[]any{nil, nil, st}}, genv)
}

// Sequentially symbolically evaluate argument expressions across live branches with a 128-branch explosion cap.
func xanVcEvalArgsTypedLoop(args []any, expKs []any, env any, accBrs any, genv any) any {
	if (args == nil) {
		return alCons(true, xanVcRevArgBrs(accBrs, nil))
	} else {
		ek := alListHeadOr(expKs, nil)
		nextEks := func() any { if pairp(expKs) { return alTail(expKs) }; return nil }()
		return xanLetOk(
			(r(xanVcEvalArgsStepK(alHead(args), ek, env, accBrs, genv, nil)))(),
			func() any { if (xanProperListLen(r) > 128) { return alCons(nil, "Verification failed: branch explosion limit (128) exceeded") }; return xanVcEvalArgsTypedLoop(alTail(args), nextEks, env, r, genv) }(),
		)
	}
}

// Evaluate one argument expression with its expected kind across all currently accumulated branches.
func xanVcEvalArgsStepK(arg any, ek any, env any, brs any, genv any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(brs)
		return xanLetOk(
			(er(xanVcEval(arg, env, alAt(b, 2), genv, ek)))(nacc(xanVcAppendArgResults(er, alAt(b, 0), alAt(b, 1), acc))),
			xanVcEvalArgsStepK(arg, ek, env, alTail(brs), genv, nacc),
		)
	}
}

// Derive bidirectional expected field kinds for an ADT constructor call from an outer expected data kind.
func xanVcExpectedAdtArgKs(cname any, genv any, expK any) any {
	vrec := alGet(xanGeVmap(genv), cname)
	dname := alAt(vrec, 0)
	fspecs := alAt(vrec, 2)
	if (pairp(expK) && alEq(alHead(expK), alSym("data")) && alEq(alHead(alTail(expK)), dname)) {
		drec := alGet(xanGeDmap(genv), dname)
		tpBind := xanBindTparams(alAt(drec, 0), alTail(alTail(expK)), map[any]any{})
		fkr := xanVcFieldKinds(fspecs, xanGeSmap(genv), xanGeDmap(genv), tpBind, nil)
		if alTruthy(alHead(fkr)) {
			return alTail(fkr)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Derive bidirectional expected field kinds for a make-S call from an outer expected struct kind.
func xanVcExpectedStructArgKs(sinfo any, genv any, expK any) any {
	if alEq(alAt(sinfo, 0), alSym("make")) {
		sn := alAt(sinfo, 1)
		srec := alAt(sinfo, 2)
		fspecs := alAt(srec, 1)
		if (pairp(expK) && alEq(alHead(expK), alSym("struct")) && alEq(alHead(alTail(expK)), sn)) {
			tpBind := xanBindTparams(alAt(srec, 0), alTail(alTail(expK)), map[any]any{})
			fkr := xanVcFieldKinds(fspecs, xanGeSmap(genv), xanGeDmap(genv), tpBind, nil)
			if alTruthy(alHead(fkr)) {
				return alTail(fkr)
			} else {
				return nil
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Symbolically evaluate a call's argument list without bidirectional expected kinds.
func xanVcEvalArgs(args any, env any, st any, genv any) any {
	return xanVcEvalArgsTyped(args, nil, env, st, genv)
}

// Untyped-expectation sequential argument evaluator enforcing the 128-branch cap.
func xanVcEvalArgsLoop(args any, env any, accBrs any, genv any) any {
	if (args == nil) {
		return alCons(true, xanVcRevArgBrs(accBrs, nil))
	} else {
		return xanLetOk(
			(r(xanVcEvalArgsStep(alHead(args), env, accBrs, genv, nil)))(),
			func() any { if (xanProperListLen(r) > 128) { return alCons(nil, "Verification failed: branch explosion limit (128) exceeded") }; return xanVcEvalArgsLoop(alTail(args), env, r, genv) }(),
		)
	}
}

// Reverse accumulated per-branch argument ID and kind lists back into left-to-right argument order.
func xanVcRevArgBrs(brs any, acc any) any {
	if (brs == nil) {
		return reverse(acc)
	} else {
		b := alHead(brs)
		return xanVcRevArgBrs(
			alTail(brs),
			alCons([]any{reverse(alAt(b, 0)), reverse(alAt(b, 1)), alAt(b, 2)}, acc),
		)
	}
}

// Evaluate one argument expression without an expected kind across all current branches.
func xanVcEvalArgsStep(arg any, env any, brs any, genv any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(brs)
		return xanLetOk(
			(er(xanVcEval(arg, env, alAt(b, 2), genv, nil)))(nacc(xanVcAppendArgResults(er, alAt(b, 0), alAt(b, 1), acc))),
			xanVcEvalArgsStep(arg, env, alTail(brs), genv, nacc),
		)
	}
}

// Extend accumulated argument ID/kind prefixes with each branch, rejecting multi-value (values ...) args.
func xanVcAppendArgResults(resBrs any, prevIds any, prevKs any, acc any) any {
	if (resBrs == nil) {
		return alCons(true, acc)
	} else {
		rb := alHead(resBrs)
		if alTruthy(xanValuesKindP(alAt(rb, 1))) {
			return alCons(nil, "Multi-value (values ...) cannot be used in a single-value argument position")
		} else {
			return xanVcAppendArgResults(
				alTail(resBrs),
				prevIds,
				prevKs,
				alCons([]any{alCons(alAt(rb, 0), prevIds), alCons(alAt(rb, 1), prevKs), alAt(rb, 2)}, acc),
			)
		}
	}
}

// Prove predicate pred holds on state st -> (cons t st-bumped) | (cons nil err)
func xanVcProvePred(pred any, env any, st any, genv any, desc any) any {
	return xanLetOk(
		(cr(xanVcEvalCond(pred, env, st, genv)))(),
		func() any {
			fsts := alTail(cr)
			return xanLetOk(
				(counts(xanVcRefuteAllStates(fsts, desc, 0, 0)))(),
				alCons(true, xanStBumpVc(
					st,
					func() any { if (alHead(counts) == 0) { return 1 }; return alHead(counts) }(),
					alTail(counts),
				)),
			)
		}(),
	)
}

// Assume predicate pred holds on a list of states -> (cons t true-states) | (cons nil err)
func xanVcAssumePredList(pred any, env any, sts any, genv any, acc any) any {
	if (sts == nil) {
		return xanVcPruneStates(reverse(acc), nil)
	} else {
		return xanLetOk(
			(cr(xanVcEvalCond(pred, env, alHead(sts), genv)))(),
			xanVcAssumePredList(pred, env, alTail(sts), genv, xanRevAppend(alHead(cr), acc)),
		)
	}
}

// Progressively assume a sequence of contract precondition predicates, pruning dead states after each.
func xanVcAssumePreds(preds any, env any, sts any, genv any) any {
	if (preds == nil) {
		return alCons(true, sts)
	} else {
		return xanLetOk(
			(r(xanVcAssumePredList(alHead(preds), env, sts, genv, nil)))(),
			xanVcAssumePreds(alTail(preds), env, r, genv),
		)
	}
}

// Prove every predicate in a contract clause list (requires or ensures) holds on a symbolic state.
func xanVcProvePredsOnSt(preds any, env any, st any, genv any, ctx any) any {
	if (preds == nil) {
		return alCons(true, st)
	} else {
		return xanLetOk(
			(r(xanVcProvePred(alHead(preds), env, st, genv, ctx)))(),
			xanVcProvePredsOnSt(alTail(preds), env, r, genv, ctx),
		)
	}
}

// Evaluate a condition expression into (cons t (cons true-states false-states)) | (cons nil err)
func xanVcEvalCond(expr any, env any, st any, genv any) any {
	if alEq(expr, true) {
		return alCons(true, alCons([]any{st}, nil))
	} else if (expr == nil) {
		return alCons(true, alCons(nil, []any{st}))
	} else if symbolp(expr) {
		if (!(alHas(env, expr))) {
			return xanErrCat("Unbound variable in condition: ", alStr(expr))
		} else {
			bk := alGet(env, expr)
			vid := alHead(bk)
			k := alTail(bk)
			if alEq(k, alSym("null")) {
				return alCons(true, alCons(nil, []any{st}))
			} else if (!alTruthy(xanBoolishKindP(k))) {
				return xanErrCat("Non-bool variable used as condition: ", alStr(expr))
			} else {
				return xanLetOk(
					(tPr(xanVcPruneStates([]any{xanStAddTne(st, vid, xanStFalseId())}, nil)))(fPr(xanVcPruneStates([]any{xanStAddTeq(st, vid, xanStFalseId())}, nil))),
					alCons(true, alCons(tPr, fPr)),
				)
			}
		}
	} else if (pairp(expr) && alTruthy(xanProperListP(expr)) && symbolp(alHead(expr))) {
		hd := alHead(expr)
		args := alTail(expr)
		alen := xanProperListLen(args)
		if alHas(env, hd) {
			return alCons(nil, alCat("Hygiene violation: cannot call local variable '", alStr(hd), "' in condition"))
		} else if alEq(hd, alSym("not")) {
			if (!(alen == 1)) {
				return xanErrCat("Arity error: 'not' expects 1 argument, got ", alStr(alen))
			} else {
				return xanLetOk(
					(r(xanVcEvalCond(alHead(args), env, st, genv)))(),
					alCons(true, alCons(alTail(r), alHead(r))),
				)
			}
		} else if alEq(hd, alSym("and")) {
			return xanVcCondAnd(args, env, []any{st}, nil, genv)
		} else if alEq(hd, alSym("or")) {
			return xanVcCondOr(args, env, nil, []any{st}, genv)
		} else if (alEq(hd, alSym("<")) ||
			alEq(hd, alSym("<=")) ||
			alEq(hd, alSym(">")) ||
			alEq(hd, alSym(">=")) ||
			alEq(hd, alSym("=")) ||
			alEq(hd, alSym("fx<")) ||
			alEq(hd, alSym("fx<=")) ||
			alEq(hd, alSym("fx>")) ||
			alEq(hd, alSym("fx>=")) ||
			alEq(hd, alSym("fx="))) {
			if (!(alen == 2)) {
				return alCons(nil, alCat("Arity error: '", alStr(hd), "' expects 2 arguments, got ", alStr(alen)))
			} else {
				isFx := (alEq(hd, alSym("fx<")) ||
					alEq(hd, alSym("fx<=")) ||
					alEq(hd, alSym("fx>")) ||
					alEq(hd, alSym("fx>=")) ||
					alEq(hd, alSym("fx=")))
				return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanVcCondCmpBrs(hd, isFx, ar, nil, nil))
			}
		} else if alEq(hd, alSym("equal")) {
			if (!(alen == 2)) {
				return xanErrCat("Arity error: 'equal' expects 2 arguments, got ", alStr(alen))
			} else {
				return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanVcCondEqualBrs(ar, genv, nil, nil))
			}
		} else if alEq(hd, alSym("eq")) {
			if (!(alen == 2)) {
				return xanErrCat("Arity error: 'eq' expects 2 arguments, got ", alStr(alen))
			} else {
				return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanVcCondEqBrs(ar, nil, nil))
			}
		} else if (alEq(hd, alSym("null")) || alEq(hd, alSym("pairp"))) {
			if (!(alen == 1)) {
				return alCons(nil, alCat("Arity error: '", alStr(hd), "' expects 1 argument, got ", alStr(alen)))
			} else {
				return xanLetOk(
					(ar(xanVcEval(alHead(args), env, st, genv, nil)))(),
					xanVcCondListPred(hd, ar, nil, nil),
				)
			}
		} else if alEq(hd, alSym("fixnump")) {
			if (!(alen == 1)) {
				return alCons(nil, alCat("Arity error: 'fixnump' expects 1 argument, got ", alStr(alen)))
			} else {
				return xanLetOk((ar(xanVcEval(alHead(args), env, st, genv, nil)))(), xanVcCondFixnump(ar, nil, nil))
			}
		} else if alTruthy(xanTypePredOpP(hd)) {
			if (!(alen == 1)) {
				return alCons(nil, alCat("Arity error: '", alStr(hd), "' expects 1 argument, got ", alStr(alen)))
			} else {
				return xanLetOk(
					(ar(xanVcEval(alHead(args), env, st, genv, nil)))(),
					xanVcCondTypePred(hd, ar, nil, nil),
				)
			}
		} else if (alEq(hd, alSym("let")) || alEq(hd, alSym("par-let")) || alEq(hd, alSym("let*"))) {
			if (alen < 2) {
				return alCons(nil, alCat("Malformed ", alStr(hd), " in condition"))
			} else {
				return xanLetOk(
					(br(xanVcEvalLetBinds(alHead(args), env, []any{alCons(env, st)}, alEq(hd, alSym("let*")), genv)))(),
					xanVcCondOverEnvSts(alTail(args), br, genv, nil, nil),
				)
			}
		} else {
			return xanLetOk(
				(er(xanVcEval(expr, env, st, genv, alSym("bool"))))(),
				xanVcCondFromBoolBrs(er, nil, nil),
			)
		}
	} else {
		return alCons(nil, "Unsupported expression in boolean condition")
	}
}

// Extract bare states from a list of (env . state) pairs.
func xanVcEstsStates(ests any, acc any) any {
	if (ests == nil) {
		return reverse(acc)
	} else {
		return xanVcEstsStates(alTail(ests), alCons(alTail(alHead(ests)), acc))
	}
}

// Symbolically split states across short-circuiting (and ...), narrowing non-null vars across conjuncts.
func xanVcCondAndEsts(args any, tests any, fsts any, genv any) any {
	if ((args == nil) || (tests == nil)) {
		return alCons(true, alCons(xanVcEstsStates(tests, nil), fsts))
	} else {
		return xanLetOk(
			(r(xanVcCondMapEsts(alHead(args), tests, genv, nil, nil)))(),
			xanVcCondAndEsts(
				alTail(args),
				alHead(r),
				xanAppendFast(fsts, xanVcEstsStates(alTail(r), nil)),
				genv,
			),
		)
	}
}

// Symbolically split states across short-circuiting (and ...), collecting surviving true and false path sets.
func xanVcCondAnd(args any, env any, tsts any, fsts any, genv any) any {
	return xanVcCondAndEsts(args, xanVcTagEnv(env, tsts, nil), fsts, genv)
}

// Symbolically split states across short-circuiting (or ...), narrowing non-null vars across falsy disjuncts.
func xanVcCondOrEsts(args any, tsts any, fests any, genv any) any {
	if ((args == nil) || (fests == nil)) {
		return alCons(true, alCons(tsts, xanVcEstsStates(fests, nil)))
	} else {
		return xanLetOk(
			(r(xanVcCondMapEsts(alHead(args), fests, genv, nil, nil)))(),
			xanVcCondOrEsts(
				alTail(args),
				xanAppendFast(tsts, xanVcEstsStates(alHead(r), nil)),
				alTail(r),
				genv,
			),
		)
	}
}

// Symbolically split states across short-circuiting (or ...), collecting surviving true and false path sets.
func xanVcCondOr(args any, env any, tsts any, fsts any, genv any) any {
	return xanVcCondOrEsts(args, tsts, xanVcTagEnv(env, fsts, nil), genv)
}

// Evaluate a boolean predicate across a list of states and partition into true- and false-state lists.
func xanVcCondMapList(pred any, env any, sts any, genv any, tacc any, facc any) any {
	if (sts == nil) {
		return alCons(true, alCons(reverse(tacc), reverse(facc)))
	} else {
		return xanLetOk(
			(r(xanVcEvalCond(pred, env, alHead(sts), genv)))(),
			xanVcCondMapList(
				pred,
				env,
				alTail(sts),
				genv,
				xanRevAppend(alHead(r), tacc),
				xanRevAppend(alTail(r), facc),
			),
		)
	}
}

// Evaluate a let/let* body as a boolean condition across each bound (env . state) branch.
func xanVcCondOverEnvSts(body any, ests any, genv any, tacc any, facc any) any {
	if (ests == nil) {
		return alCons(true, alCons(reverse(tacc), reverse(facc)))
	} else {
		es := alHead(ests)
		env1 := alHead(es)
		st1 := alTail(es)
		if (alTail(body) == nil) {
			return xanLetOk(
				(r(xanVcEvalCond(alHead(body), env1, st1, genv)))(),
				xanVcCondOverEnvSts(
					body,
					alTail(ests),
					genv,
					xanRevAppend(alHead(r), tacc),
					xanRevAppend(alTail(r), facc),
				),
			)
		} else {
			return xanLetOk(
				(er(xanVcEvalProgn(body, env1, st1, genv, alSym("bool"))))(fr(xanVcCondFromBoolBrs(er, nil, nil))),
				xanVcCondOverEnvSts(
					body,
					alTail(ests),
					genv,
					xanRevAppend(alHead(fr), tacc),
					xanRevAppend(alTail(fr), facc),
				),
			)
		}
	}
}

// Finish a condition split: prune the reversed true/false state accumulators and return (cons t (true . false)).
// local
func xanVcPruneSplit(tacc any, facc any) any {
	return xanLetOk(
		(tp(xanVcPruneStates(reverse(tacc), nil)))(fp(xanVcPruneStates(reverse(facc), nil))),
		alCons(true, alCons(tp, fp)),
	)
}

// Prepend the two strict-inequality states a < b and b < a (the integer disequality a != b) onto acc.
// local
func xanStIntNeStates(st any, a any, b any, acc any) any {
	return alCons(xanStAddLe(st, xanLinLt(b, a)), alCons(xanStAddLe(st, xanLinLt(a, b)), acc))
}

// Split bool-valued expression branches into truthy (val != nil) and falsy (val = nil) path states.
func xanVcCondFromBoolBrs(brs any, tacc any, facc any) any {
	if (brs == nil) {
		return xanVcPruneSplit(tacc, facc)
	} else {
		b := alHead(brs)
		vid := alAt(b, 0)
		k := alAt(b, 1)
		st := alAt(b, 2)
		if (!alTruthy(xanBoolishKindP(k))) {
			return xanErrCat("Expected bool expression in condition, got ", alStr(k))
		} else {
			return xanVcCondFromBoolBrs(
				alTail(brs),
				alCons(xanStAddTne(st, vid, xanStFalseId()), tacc),
				alCons(xanStAddTeq(st, vid, xanStFalseId()), facc),
			)
		}
	}
}

// Admissible int operand kinds for a comparison (or a validated-result arithmetic op): both validated, or exactly
// one unvalidated and non-fx (the runtime traps on any non-integer operand there, so exact integer semantics hold).
func xanIntOperandsOkP(ka any, kb any, isFx any) any {
	if alTruthy(isFx) {
		return (alEq(ka, alSym("int")) && alEq(kb, alSym("int")))
	} else {
		return alOr(
			alAnd(xanIntKP(ka), func() any { return xanIntKP(kb) }),
			func() any {
				return alOr(
					alAnd(xanIntKP(ka), func() any { return xanUtdIntP(kb) }),
					func() any {
						return alAnd(xanUtdIntP(ka), func() any { return xanIntKP(kb) })
					},
				)
			},
		)
	}
}

// True for the exact unbounded integer kind, validated or read back unvalidated. Arithmetic over one may never
// report the fix61-bounded `i64` kind: a downstream `i64` boundary assumes a range from that kind, and nothing
// ever proved one for an exact `int`.
func xanExintIshP(k any) any {
	return alOr(
		alEq(k, alSym("exint")),
		func() any {
			return alAnd(xanUtdP(k), func() any { return alEq(alTail(k), alSym("exint")) })
		},
	)
}

// Result kind of a non-fx int arithmetic op, or nil when inadmissible: two unvalidated operands give an unvalidated
// result (float + float does not trap), any validated operand gives a validated int (mixed operands trap). An
// exact `int` operand carries its exactness into the result, so the result never crosses an `i64` boundary free.
func xanArithResultKind(ka any, kb any, isFx any) any {
	ex := alOr(xanExintIshP(ka), func() any { return xanExintIshP(kb) })
	if alTruthy(xanIntOperandsOkP(ka, kb, isFx)) {
		if alTruthy(ex) {
			return alSym("exint")
		} else {
			return alSym("int")
		}
	} else if ((!alTruthy(isFx)) && alTruthy(xanUtdIntP(ka)) && alTruthy(xanUtdIntP(kb))) {
		if alTruthy(ex) {
			return alCons(alSym("utd"), alSym("exint"))
		} else {
			return alCons(alSym("utd"), alSym("int"))
		}
	} else {
		return nil
	}
}

// Split numeric comparison branches (<, <=, >, >=, =, fx*) into true/false linear constraints, proving fixnum bounds on fx*.
func xanVcCondCmpBrs(op any, isFx any, brs any, tacc any, facc any) any {
	if (brs == nil) {
		return xanVcPruneSplit(tacc, facc)
	} else {
		b := alHead(brs)
		a := nth(0, alAt(b, 0))
		v2 := nth(1, alAt(b, 0))
		ka := nth(0, alAt(b, 1))
		kb := nth(1, alAt(b, 1))
		st0 := alAt(b, 2)
		if (!(alTruthy(xanIntOperandsOkP(ka, kb, isFx)))) {
			return alCons(nil, alCat("Numeric comparison '", alStr(op), "' requires int operands, got ", alStr(ka), " and ", alStr(kb)))
		} else {
			return xanLetOk(
				(sr(
					func() any {
						if alTruthy(isFx) {
							return xanLetOk(
								(r1(xanVcProveRange(st0, a, xanFxMin(), xanFxMax(), alCat(alStr(op), " lhs fixnum"))))(),
								xanVcProveRange(r1, v2, xanFxMin(), xanFxMax(), alCat(alStr(op), " rhs fixnum")),
							)
						} else if alTruthy(xanUtdP(ka)) {
							return xanStEvent(st0, alSym("int"), []any{a})
						} else if alTruthy(xanUtdP(kb)) {
							return xanStEvent(st0, alSym("int"), []any{v2})
						} else {
							return alCons(true, st0)
						}
					}(),
				))(),
				func() any {
					st := sr
					isLt := (alEq(op, alSym("<")) ||
						alEq(op, alSym("fx<")) ||
						alEq(op, alSym("<=")) ||
						alEq(op, alSym("fx<=")))
					isGt := (alEq(op, alSym(">")) ||
						alEq(op, alSym("fx>")) ||
						alEq(op, alSym(">=")) ||
						alEq(op, alSym("fx>=")))
					strict := (alEq(op, alSym("<")) ||
						alEq(op, alSym("fx<")) ||
						alEq(op, alSym(">")) ||
						alEq(op, alSym("fx>")))
					x := func() any { if alTruthy(isGt) { return v2 }; return a }()
					y := func() any { if alTruthy(isGt) { return a }; return v2 }()
					if (alTruthy(isLt) || alTruthy(isGt)) {
						return xanVcCondCmpBrs(
							op,
							isFx,
							alTail(brs),
							alCons(xanStAddLe(
								st,
								func() any { if alTruthy(strict) { return xanLinLt(x, y) }; return xanLinDiff(x, y) }(),
							), tacc),
							alCons(xanStAddLe(
								st,
								func() any { if alTruthy(strict) { return xanLinDiff(y, x) }; return xanLinLt(y, x) }(),
							), facc),
						)
					} else {
						return xanVcCondCmpBrs(
							op,
							isFx,
							alTail(brs),
							alCons(xanStAddTeq(st, a, v2), tacc),
							xanStIntNeStates(st, a, v2, facc),
						)
					}
				}(),
			)
		}
	}
}

// Coinductive check: does kind k have exact mathematical equality (no IEEE-754 floats or untyped containers)?
func xanKindListDecidableEqP(ks any, smap any, dmap any, seen any) any {
	if (ks == nil) {
		return true
	} else if alTruthy(xanKindDecidableEqP(alHead(ks), smap, dmap, seen)) {
		return xanKindListDecidableEqP(alTail(ks), smap, dmap, seen)
	} else {
		return nil
	}
}

// Coinductively check that every field of every variant of an ADT supports exact mathematical equality.
func xanDataVariantsDecidableEqP(vs any, tpBind any, smap any, dmap any, seen any) any {
	if (vs == nil) {
		return true
	} else {
		fkr := xanVcFieldKinds(alTail(alHead(vs)), smap, dmap, tpBind, nil)
		if (alTruthy(alHead(fkr)) && alTruthy(xanKindListDecidableEqP(alTail(fkr), smap, dmap, seen))) {
			return xanDataVariantsDecidableEqP(alTail(vs), tpBind, smap, dmap, seen)
		} else {
			return nil
		}
	}
}

// Coinductively decide whether a semantic kind has exact equality (forbidding IEEE-754 floats and untyped containers).
func xanKindDecidableEqP(k any, smap any, dmap any, seen any) any {
	if (alTruthy(xanIntKP(k)) ||
		alEq(k, alSym("bool")) ||
		alEq(k, alSym("null")) ||
		alEq(k, alSym("str")) ||
		alEq(k, alSym("sym")) ||
		alEq(k, alSym("empty-list")) ||
		alEq(k, alSym("i64vec")) ||
		alEq(k, alSym("i32vec")) ||
		alEq(k, alSym("u8vec"))) {
		return true
	} else if alTruthy(xanT12SymsetKP(k)) {
		return true
	} else if (alEq(k, alSym("float")) ||
		alEq(k, alSym("num")) ||
		alEq(k, alSym("f32vec")) ||
		alEq(k, alSym("f64vec")) ||
		alEq(k, alSym("vec")) ||
		alEq(k, alSym("map")) ||
		alEq(k, alSym("list"))) {
		return nil
	} else if (pairp(k) && alEq(alHead(k), alSym("list"))) {
		return xanKindDecidableEqP(alTail(k), smap, dmap, seen)
	} else if (pairp(k) && alEq(alHead(k), alSym("opt"))) {
		return xanKindDecidableEqP(alTail(k), smap, dmap, seen)
	} else if (pairp(k) && alEq(alHead(k), alSym("union"))) {
		return xanKindListDecidableEqP(alTail(k), smap, dmap, seen)
	} else if (pairp(k) && alEq(alHead(k), alSym("pair"))) {
		return alAnd(
			xanKindDecidableEqP(alHead(alTail(k)), smap, dmap, seen),
			func() any {
				return xanKindDecidableEqP(alTail(alTail(k)), smap, dmap, seen)
			},
		)
	} else if (pairp(k) && (alEq(alHead(k), alSym("tuple")) || alEq(alHead(k), alSym("values")))) {
		return xanKindListDecidableEqP(alTail(k), smap, dmap, seen)
	} else if (pairp(k) && alEq(alHead(k), alSym("struct"))) {
		key := alStr(k)
		if alHas(seen, key) {
			return true
		} else if (!(alHas(smap, alHead(alTail(k))))) {
			return nil
		} else {
			srec := alGet(smap, alHead(alTail(k)))
			tpBind := xanBindTparams(alAt(srec, 0), alTail(alTail(k)), map[any]any{})
			fkr := xanVcFieldKinds(alAt(srec, 1), smap, dmap, tpBind, nil)
			return alAnd(
				alHead(fkr),
				func() any {
					return xanKindListDecidableEqP(alTail(fkr), smap, dmap, alPut(seen, key, true))
				},
			)
		}
	} else if (pairp(k) && alEq(alHead(k), alSym("data"))) {
		key := alStr(k)
		if alHas(seen, key) {
			return true
		} else if (!(alHas(dmap, alHead(alTail(k))))) {
			return nil
		} else {
			drec := alGet(dmap, alHead(alTail(k)))
			tpBind := xanBindTparams(alAt(drec, 0), alTail(alTail(k)), map[any]any{})
			return xanDataVariantsDecidableEqP(alAt(drec, 1), tpBind, smap, dmap, alPut(seen, key, true))
		}
	} else {
		return nil
	}
}

// May runtime `equal` on validated values of kind k be modelled as term equality? Only for scalars: elements,
// fields and payloads are never checked (NaN, floats, forged slots), so structural equal can be non-reflexive.
func xanKindRuntimeEqualP(k any) any {
	return alOr(
		xanIntKP(k),
		func() any {
			return alOr(
				alEq(k, alSym("bool")),
				func() any {
					return alOr(
						alEq(k, alSym("str")),
						func() any {
							return alOr(
								alEq(k, alSym("sym")),
								func() any {
									return alOr(
										alEq(k, alSym("empty-list")),
										func() any {
											return alOr(
												xanT12SymsetKP(k),
												func() any {
													return (alEq(k, alSym("i64vec")) || alEq(k, alSym("i32vec")) || alEq(k, alSym("u8vec")))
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
	)
}

// Split (equal a b) branches into equality and disequality states, failing closed on floats or mismatched types.
func xanVcCondEqualBrs(brs any, genv any, tacc any, facc any) any {
	if (brs == nil) {
		return xanVcPruneSplit(tacc, facc)
	} else {
		b := alHead(brs)
		a := nth(0, alAt(b, 0))
		v2 := nth(1, alAt(b, 0))
		ka := nth(0, alAt(b, 1))
		kb := nth(1, alAt(b, 1))
		st := alAt(b, 2)
		if (alTruthy(xanUtdP(ka)) || alTruthy(xanUtdP(kb))) {
			return alCons(nil, alCat("equal is unmodeled on an unvalidated value (container element, ADT payload, generic field or bool): ", alStr(ka), " / ", alStr(kb)))
		} else if ((alEq(ka, alSym("bool")) || alEq(ka, alSym("null"))) &&
			(alEq(kb, alSym("bool")) || alEq(kb, alSym("null")))) {
			return xanVcCondEqualBrs(
				alTail(brs),
				genv,
				alCons(xanStAddTeq(st, a, v2), tacc),
				alCons(xanStAddTne(st, a, v2), facc),
			)
		} else if (!(alTruthy(xanKindCompatP(ka, kb)) || alTruthy(xanKindCompatP(kb, ka)))) {
			return alCons(nil, alCat("equal requires matching types, got ", alStr(ka), " and ", alStr(kb)))
		} else if (!((alEq(ka, alSym("empty-list")) && alTruthy(xanListKindP(kb))) ||
			(alEq(kb, alSym("empty-list")) && alTruthy(xanListKindP(ka))) ||
			(alTruthy(xanKindRuntimeEqualP(ka)) && alTruthy(xanKindRuntimeEqualP(kb))))) {
			return alCons(nil, alCat("equal is unmodeled on float/container/struct/ADT type: ", alStr(ka), " / ", alStr(kb)))
		} else if alTruthy(xanIntKP(ka)) {
			return xanVcCondEqualBrs(
				alTail(brs),
				genv,
				alCons(xanStAddTeq(st, a, v2), tacc),
				xanStIntNeStates(st, a, v2, facc),
			)
		} else {
			return xanVcCondEqualBrs(
				alTail(brs),
				genv,
				alCons(xanStAddTeq(st, a, v2), tacc),
				alCons(xanStAddTne(st, a, v2), facc),
			)
		}
	}
}

// Split (eq a b) branches safely on proven 61-bit fixnums, booleans, and symbols, rejecting heap/BigInt eq.
func xanVcCondEqBrs(brs any, tacc any, facc any) any {
	if (brs == nil) {
		return xanVcPruneSplit(tacc, facc)
	} else {
		b := alHead(brs)
		a := nth(0, alAt(b, 0))
		v2 := nth(1, alAt(b, 0))
		ka := nth(0, alAt(b, 1))
		kb := nth(1, alAt(b, 1))
		st0 := alAt(b, 2)
		if (alTruthy(xanIntKP(ka)) && alTruthy(xanIntKP(kb))) {
			return xanLetOk(
				(r1(xanVcProveRange(st0, a, xanFxMin(), xanFxMax(), "eq lhs fixnum")))(r2(xanVcProveRange(r1, v2, xanFxMin(), xanFxMax(), "eq rhs fixnum"))),
				xanVcCondEqBrs(
					alTail(brs),
					alCons(xanStAddTeq(r2, a, v2), tacc),
					xanStIntNeStates(r2, a, v2, facc),
				),
			)
		} else if (((alEq(ka, alSym("bool")) || alEq(ka, alSym("null"))) &&
				(alEq(kb, alSym("bool")) || alEq(kb, alSym("null")))) ||
			(alEq(xanT12SymView(ka), alSym("sym")) && alEq(xanT12SymView(kb), alSym("sym"))) ||
			(alEq(xanT12SymView(xanStripUtd(ka)), alSym("sym")) && alEq(xanT12SymView(kb), alSym("sym"))) ||
			(alEq(xanT12SymView(ka), alSym("sym")) && alEq(xanT12SymView(xanStripUtd(kb)), alSym("sym"))) ||
			(pairp(ka) &&
				alEq(alHead(ka), alSym("tparam")) &&
				(alEq(kb, alSym("bool")) || alEq(kb, alSym("null")) || alEq(xanT12SymView(kb), alSym("sym")))) ||
			(pairp(kb) &&
				alEq(alHead(kb), alSym("tparam")) &&
				(alEq(ka, alSym("bool")) || alEq(ka, alSym("null")) || alEq(xanT12SymView(ka), alSym("sym"))))) {
			return xanVcCondEqBrs(
				alTail(brs),
				alCons(xanStAddTeq(st0, a, v2), tacc),
				alCons(xanStAddTne(st0, a, v2), facc),
			)
		} else {
			return alCons(nil, alCat("eq is unmodeled/unsafe on heap or mismatched types: ", alStr(ka), ", ", alStr(kb)))
		}
	}
}

// Return true if every member kind in a list is a validated non-null kind.
func xanAllNonnullValidatedP(ks any) any {
	if (ks == nil) {
		return true
	} else if alTruthy(xanNonnullValidatedKindP(alHead(ks))) {
		return xanAllNonnullValidatedP(alTail(ks))
	} else {
		return nil
	}
}

// Return true if a validated kind can never hold runtime nil (so (null x) is always false).
func xanNonnullValidatedKindP(k any) any {
	if alTruthy(xanT12SymsetKP(k)) {
		return true
	} else if (alTruthy(xanIntKP(k)) ||
		alEq(k, alSym("num")) ||
		alEq(k, alSym("float")) ||
		alEq(k, alSym("str")) ||
		alEq(k, alSym("sym")) ||
		alEq(k, alSym("slice")) ||
		alEq(k, alSym("strbuf")) ||
		alEq(k, alSym("ext-bytes")) ||
		alEq(k, alSym("mut-bytes")) ||
		alEq(k, alSym("pid")) ||
		alEq(k, alSym("i64vec")) ||
		alEq(k, alSym("i32vec")) ||
		alEq(k, alSym("u8vec")) ||
		alEq(k, alSym("f32vec")) ||
		alEq(k, alSym("f64vec")) ||
		alEq(k, alSym("vec")) ||
		alEq(k, alSym("pvec")) ||
		alEq(k, alSym("map")) ||
		alEq(k, alSym("pair")) ||
		alEq(k, alSym("fn"))) {
		return true
	} else if pairp(k) {
		tag := alHead(k)
		return alOr(
			alEq(tag, alSym("vec")),
			func() any {
				return alOr(
					alEq(tag, alSym("pvec")),
					func() any {
						return alOr(
							alEq(tag, alSym("map")),
							func() any {
								return alOr(
									alEq(tag, alSym("pair")),
									func() any {
										return alOr(
											alEq(tag, alSym("pid")),
											func() any {
												return alOr(
													alEq(tag, alSym("fn")),
													func() any {
														return alOr(
															alEq(tag, alSym("fn-eff")),
															func() any {
																return alOr(
																	alEq(tag, alSym("tuple")),
																	func() any {
																		return alOr(
																			alEq(tag, alSym("struct")),
																			func() any {
																				return alOr(
																					alEq(tag, alSym("data")),
																					func() any {
																						return alAnd(alEq(tag, alSym("union")), func() any { return xanAllNonnullValidatedP(alTail(k)) })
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
										)
									},
								)
							},
						)
					},
				)
			},
		)
	} else {
		return nil
	}
}

// Recognize the 1-argument runtime type-discriminating predicates modeled for union and optional narrowing.
func xanTypePredOpP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("stringp"):
		return true
	case alSym("numberp"):
		return true
	case alSym("f64p"):
		return true
	case alSym("symbolp"):
		return true
	case alSym("pidp"):
		return true
	case alSym("slicep"):
		return true
	case alSym("strbufp"):
		return true
	case alSym("ext-bytes-p"):
		return true
	case alSym("mut-bytes-p"):
		return true
	case alSym("mapp"):
		return true
	case alSym("functionp"):
		return true
	case alSym("vecp"):
		return true
	case alSym("pvecp"):
		return true
	case alSym("i64-vecp"):
		return true
	case alSym("i32-vecp"):
		return true
	case alSym("u8-vecp"):
		return true
	case alSym("f32-vecp"):
		return true
	case alSym("f64-vecp"):
		return true
	default:
		return nil
	}
}

// Recognize any 1-argument narrowing predicate (null, pairp, fixnump, or a runtime type predicate).
func xanNarrowPredOpP(op any) any {
	return alOr(
		alEq(op, alSym("null")),
		func() any {
			return alOr(
				alEq(op, alSym("pairp")),
				func() any {
					return alOr(alEq(op, alSym("fixnump")), func() any { return xanTypePredOpP(op) })
				},
			)
		},
	)
}

// Kind a `fixnump` receiver takes in the TRUE branch, or `nil` when nothing is learned. `fixnump`
// holds exactly for an exact integer inside the 61-bit tagged-fixnum range `[-2^60, 2^60 - 1]`, so
// an `int` (`exint`), `num` or untyped receiver narrows to the bounded `i64` kind there. It is a
// refinement, not a disjoint runtime tag, so no branch is ever pruned and the false branch and any
// unvalidated (`utd`) operand keep the kind they already had.
func xanFixnumpTrueKind(k any) any {
	if alTruthy(xanUtdP(k)) {
		return nil
	} else if alEq(k, alSym("int")) {
		return alSym("int")
	} else if alEq(k, alSym("exint")) {
		return alSym("int")
	} else if alEq(k, alSym("num")) {
		return alSym("int")
	} else if alEq(k, alSym("any")) {
		return alSym("int")
	} else {
		return nil
	}
}

// True when a `fixnump` receiver's kind is an exact-integer kind, so the narrowed term may be
// equated with the original one in LIA instead of standing free.
func xanFixnumpIntSrcP(k any) bool {
	return (alEq(k, alSym("int")) || alEq(k, alSym("exint")))
}

// Classify whether runtime predicate op holds on an atomic (non-opt, non-union) kind k: 'yes (always), 'no (never), or 'maybe.
func xanPredKindMatch(op any, k any) any {
	if (alEq(k, alSym("any")) || (pairp(k) && alEq(alHead(k), alSym("tparam")))) {
		return alSym("maybe")
	} else if alEq(op, alSym("null")) {
		if (alEq(k, alSym("null")) || alEq(k, alSym("empty-list"))) {
			return alSym("yes")
		} else if (alEq(k, alSym("bool")) || alTruthy(xanListKindP(k))) {
			return alSym("maybe")
		} else {
			return alSym("no")
		}
	} else if alEq(op, alSym("pairp")) {
		if (alEq(k, alSym("pair")) || (pairp(k) && alEq(alHead(k), alSym("pair")))) {
			return alSym("yes")
		} else if (alEq(k, alSym("list")) || (pairp(k) && alEq(alHead(k), alSym("list")))) {
			return alSym("maybe")
		} else {
			return alSym("no")
		}
	} else if alEq(op, alSym("stringp")) {
		if alEq(k, alSym("str")) {
			return alSym("yes")
		} else {
			return alSym("no")
		}
	} else if alEq(op, alSym("numberp")) {
		if alTruthy(xanIntKP(k)) {
			return alSym("yes")
		} else if alEq(k, alSym("num")) {
			return alSym("maybe")
		} else {
			return alSym("no")
		}
	} else if alEq(op, alSym("f64p")) {
		if alEq(k, alSym("float")) {
			return alSym("yes")
		} else if alEq(k, alSym("num")) {
			return alSym("maybe")
		} else {
			return alSym("no")
		}
	} else if alEq(op, alSym("symbolp")) {
		if alEq(k, alSym("sym")) {
			return alSym("yes")
		} else if alTruthy(xanT12SymsetKP(k)) {
			return alSym("yes")
		} else if alEq(k, alSym("bool")) {
			return alSym("maybe")
		} else {
			return alSym("no")
		}
	} else if alEq(op, alSym("pidp")) {
		if alTruthy(xanPidKindP(k)) {
			return alSym("yes")
		} else {
			return alSym("no")
		}
	} else if alEq(op, alSym("slicep")) {
		if alEq(k, alSym("slice")) {
			return alSym("yes")
		} else {
			return alSym("no")
		}
	} else if alEq(op, alSym("strbufp")) {
		if alEq(k, alSym("strbuf")) {
			return alSym("yes")
		} else {
			return alSym("no")
		}
	} else if alEq(op, alSym("ext-bytes-p")) {
		if alEq(k, alSym("ext-bytes")) {
			return alSym("yes")
		} else {
			return alSym("no")
		}
	} else if alEq(op, alSym("mut-bytes-p")) {
		if alEq(k, alSym("mut-bytes")) {
			return alSym("yes")
		} else {
			return alSym("no")
		}
	} else if alEq(op, alSym("mapp")) {
		if (alEq(k, alSym("map")) ||
			(pairp(k) && alEq(alHead(k), alSym("map"))) ||
			alTruthy(xanT15RecKindP(k))) {
			return alSym("yes")
		} else {
			return alSym("no")
		}
	} else if alEq(op, alSym("functionp")) {
		if (alEq(k, alSym("fn")) ||
			(pairp(k) && (alEq(alHead(k), alSym("fn")) || alEq(alHead(k), alSym("fn-eff"))))) {
			return alSym("yes")
		} else {
			return alSym("no")
		}
	} else if alEq(op, alSym("i64-vecp")) {
		if alEq(k, alSym("i64vec")) {
			return alSym("yes")
		} else {
			return alSym("no")
		}
	} else if alEq(op, alSym("i32-vecp")) {
		if alEq(k, alSym("i32vec")) {
			return alSym("yes")
		} else {
			return alSym("no")
		}
	} else if alEq(op, alSym("u8-vecp")) {
		if alEq(k, alSym("u8vec")) {
			return alSym("yes")
		} else {
			return alSym("no")
		}
	} else if alEq(op, alSym("f32-vecp")) {
		if alEq(k, alSym("f32vec")) {
			return alSym("yes")
		} else {
			return alSym("no")
		}
	} else if alEq(op, alSym("f64-vecp")) {
		if alEq(k, alSym("f64vec")) {
			return alSym("yes")
		} else {
			return alSym("no")
		}
	} else if alEq(op, alSym("pvecp")) {
		if (alEq(k, alSym("pvec")) || (pairp(k) && alEq(alHead(k), alSym("pvec")))) {
			return alSym("yes")
		} else if (alTruthy(xanVecKindP(k)) || alTruthy(xanTupleKindP(k))) {
			return alSym("maybe")
		} else {
			return alSym("no")
		}
	} else if alEq(op, alSym("vecp")) {
		if ((!alTruthy(xanT15RecKindP(k))) &&
			(alTruthy(xanVecKindP(k)) ||
				alTruthy(xanTupleKindP(k)) ||
				alEq(k, alSym("pvec")) ||
				(pairp(k) && alEq(alHead(k), alSym("pvec"))) ||
				(pairp(k) && (alEq(alHead(k), alSym("struct")) || alEq(alHead(k), alSym("data")))))) {
			return alSym("yes")
		} else {
			return alSym("no")
		}
	} else {
		return alSym("maybe")
	}
}

// Expand a validated kind (including opt and union) into its flat list of atomic member kinds (with 'null for opt).
func xanKindAtomicMembers(k any) any {
	if alTruthy(xanOptKindP(k)) {
		return alCons(alSym("null"), xanKindAtomicMembers(alTail(k)))
	} else if alTruthy(xanUnionKindP(k)) {
		return alTail(k)
	} else {
		return []any{k}
	}
}

// Filter atomic member kinds according to predicate op and branch polarity (t keeps 'yes/'maybe; nil keeps 'no/'maybe).
func xanFilterPredMembers(op any, polarity any, ms any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else {
		m := alHead(ms)
		r := xanPredKindMatch(op, m)
		keep := func() any { if alTruthy(polarity) { return (!(alEq(r, alSym("no")))) }; return (!(alEq(r, alSym("yes")))) }()
		return xanFilterPredMembers(
			op,
			polarity,
			alTail(ms),
			func() any { if alTruthy(keep) { return alCons(m, acc) }; return acc }(),
		)
	}
}

// Compute the narrowed semantic kind for a stripped kind k under (op x) = polarity, or nil if that branch is empty.
func xanNarrowKindByPred(op any, polarity any, k any) any {
	kept := xanFilterPredMembers(op, polarity, xanKindAtomicMembers(k), nil)
	if (kept == nil) {
		return nil
	} else {
		return xanMakeUnionKind(kept)
	}
}

// Return the unique disjoint runtime type-tag ID (1..19) for a pairwise-exclusive predicate, or nil for pvecp.
func xanPredDisjointTag(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("numberp"):
		return 1
	case alSym("stringp"):
		return 2
	case alSym("symbolp"):
		return 3
	case alSym("f64p"):
		return 4
	case alSym("pidp"):
		return 5
	case alSym("slicep"):
		return 6
	case alSym("mapp"):
		return 7
	case alSym("functionp"):
		return 8
	case alSym("i64-vecp"):
		return 9
	case alSym("i32-vecp"):
		return 10
	case alSym("u8-vecp"):
		return 11
	case alSym("f32-vecp"):
		return 12
	case alSym("f64-vecp"):
		return 13
	case alSym("null"):
		return 14
	case alSym("pairp"):
		return 15
	case alSym("vecp"):
		return 16
	case alSym("strbufp"):
		return 17
	case alSym("ext-bytes-p"):
		return 18
	case alSym("mut-bytes-p"):
		return 19
	default:
		return nil
	}
}

// Return the unique disjoint runtime type-tag ID (1..19) guaranteed for every value of validated kind k, or nil.
func xanKindDisjointTag(k any) any {
	if alTruthy(xanIntKP(k)) {
		return 1
	} else if alEq(k, alSym("str")) {
		return 2
	} else if alEq(k, alSym("sym")) {
		return 3
	} else if alTruthy(xanT12SymsetKP(k)) {
		return 3
	} else if alEq(k, alSym("float")) {
		return 4
	} else if alTruthy(xanPidKindP(k)) {
		return 5
	} else if alEq(k, alSym("slice")) {
		return 6
	} else if (alEq(k, alSym("map")) ||
		(pairp(k) && alEq(alHead(k), alSym("map"))) ||
		alTruthy(xanT15RecKindP(k))) {
		return 7
	} else if (alEq(k, alSym("fn")) ||
		(pairp(k) && (alEq(alHead(k), alSym("fn")) || alEq(alHead(k), alSym("fn-eff"))))) {
		return 8
	} else if alEq(k, alSym("i64vec")) {
		return 9
	} else if alEq(k, alSym("i32vec")) {
		return 10
	} else if alEq(k, alSym("u8vec")) {
		return 11
	} else if alEq(k, alSym("f32vec")) {
		return 12
	} else if alEq(k, alSym("f64vec")) {
		return 13
	} else if (alEq(k, alSym("null")) || alEq(k, alSym("empty-list"))) {
		return 14
	} else if (alEq(k, alSym("pair")) || (pairp(k) && alEq(alHead(k), alSym("pair")))) {
		return 15
	} else if ((!alTruthy(xanT15RecKindP(k))) &&
		(alTruthy(xanVecKindP(k)) ||
			alTruthy(xanTupleKindP(k)) ||
			alEq(k, alSym("pvec")) ||
			(pairp(k) && alEq(alHead(k), alSym("pvec"))) ||
			(pairp(k) && (alEq(alHead(k), alSym("struct")) || alEq(alHead(k), alSym("data")))))) {
		return 16
	} else if alEq(k, alSym("strbuf")) {
		return 17
	} else if alEq(k, alSym("ext-bytes")) {
		return 18
	} else if alEq(k, alSym("mut-bytes")) {
		return 19
	} else {
		return nil
	}
}

// Record val-tag(root-vid) = tag-num in both LIA and CC tables for kernel-certified predicate disjointness.
func xanStAssertValTagEq(st any, rootVid any, tagNum any) any {
	tr := xanStApp(st, "val-tag", alSym("val-tag"), []any{rootVid}, alSym("int"))
	tid := alHead(tr)
	cr := xanStIntConst(alTail(tr), tagNum)
	cid := alHead(cr)
	s1 := xanStAddTeq(alTail(cr), tid, cid)
	return xanStAddEqInt(s1, xanLinAdd(xanLinVar(tid), xanLinConst((0 - tagNum))))
}

// Record val-tag(root-vid) != tag-num in CC without introducing extra linear branch splits.
func xanStAssertValTagNe(st any, rootVid any, tagNum any) any {
	tr := xanStApp(st, "val-tag", alSym("val-tag"), []any{rootVid}, alSym("int"))
	tid := alHead(tr)
	cr := xanStIntConst(alTail(tr), tagNum)
	return xanStAddTne(alTail(cr), tid, alHead(cr))
}

// Build one true-state and false-state pair for a 1-arg predicate on (vid, k, st), respecting utd non-pruning.
func xanVcSplitTypePredOne(op any, vid any, k any, st any) any {
	rootVid := xanVcNarrowRootVid(vid, alAt(st, 1))
	ar := xanStApp(
		st,
		alCat("pred:", alStr(op)),
		alCons(alSym("pred"), op),
		[]any{rootVid},
		alSym("bool"),
	)
	pid := alHead(ar)
	s1 := alTail(ar)
	dtag := xanPredDisjointTag(op)
	tBase := func() any {
		stT := xanStAddTne(s1, pid, xanStFalseId())
		if (dtag == nil) {
			return stT
		} else {
			return xanStAssertValTagEq(stT, rootVid, dtag)
		}
	}()
	fBase := func() any {
		stF := xanStAddTeq(s1, pid, xanStFalseId())
		if (dtag == nil) {
			return stF
		} else {
			return xanStAssertValTagNe(stF, rootVid, dtag)
		}
	}()
	if alTruthy(xanUtdP(k)) {
		return alCons([]any{tBase}, []any{fBase})
	} else {
		posK := xanNarrowKindByPred(op, true, k)
		negK := xanNarrowKindByPred(op, nil, k)
		ptag := func() any { if (posK == nil) { return nil }; return xanKindDisjointTag(posK) }()
		ntag := func() any { if (negK == nil) { return nil }; return xanKindDisjointTag(negK) }()
		tSt := func() any { if ((posK == nil) || (ptag == nil)) { return tBase }; return xanStAssertValTagEq(tBase, rootVid, ptag) }()
		fSt := func() any { if ((negK == nil) || (ntag == nil)) { return fBase }; return xanStAssertValTagEq(fBase, rootVid, ntag) }()
		if (posK == nil) {
			return alCons(nil, []any{fSt})
		} else if (negK == nil) {
			return alCons([]any{tSt}, nil)
		} else {
			return alCons([]any{tSt}, []any{fSt})
		}
	}
}

// True when semantic kind `k` is the Wave-T15 struct encoding of a structural record (a map at runtime).
func xanT15RecKindP(k any) bool {
	return (pairp(k) &&
		alEq(alHead(k), alSym("struct")) &&
		symbolp(alHead(alTail(k))) &&
		alTruthy(xanStrContainsP(stringDowncase(alStr(alHead(alTail(k)))), xanT15RecPfx())))
}

// Split `(fixnump x)` into true/false states. For a validated exact-integer operand (`'int` / `'exint`),
// `fixnump` is equivalent to `fx-min <= x <= fx-max`, so the true state asserts that range and the false
// state splits into `x < fx-min` and `x > fx-max`. For other kinds (`num`, `any`, `utd`, non-ints), the
// true state asserts `val-tag(root) = 1` (pruning provably non-integer kinds) and the false state keeps `pid = false`.
func xanVcCondFixnump(brs any, tacc any, facc any) any {
	if (brs == nil) {
		return xanVcPruneSplit(tacc, facc)
	} else {
		b := alHead(brs)
		vid := alAt(b, 0)
		k := alAt(b, 1)
		st := alAt(b, 2)
		if alTruthy(xanValuesKindP(xanStripUtd(k))) {
			return alCons(nil, "fixnump cannot take multi-value (values ...) operand")
		} else {
			rootVid := xanVcNarrowRootVid(vid, alAt(st, 1))
			ar := xanStApp(
				st,
				"pred:fixnump",
				alCons(alSym("pred"), alSym("fixnump")),
				[]any{rootVid},
				alSym("bool"),
			)
			pid := alHead(ar)
			s1 := alTail(ar)
			tBase := xanStAssertValTagEq(xanStAddTne(s1, pid, xanStFalseId()), rootVid, 1)
			fBase := xanStAddTeq(s1, pid, xanStFalseId())
			if alTruthy(xanIntKP(k)) {
				tSt := xanStAssumeRange(tBase, vid, xanFxMin(), xanFxMax())
				fLo := xanStAddLe(fBase, xanLinAdd(xanLinVar(vid), xanLinConst((1 - xanFxMin()))))
				fHi := xanStAddLe(fBase, xanLinAdd(xanLinVarC(vid, -1), xanLinConst((xanFxMax() + 1))))
				return xanVcCondFixnump(alTail(brs), alCons(tSt, tacc), alCons(fLo, alCons(fHi, facc)))
			} else {
				dtag := func() any { if alTruthy(xanUtdP(k)) { return nil }; return xanKindDisjointTag(k) }()
				if ((!(dtag == nil)) && (!(dtag == 1))) {
					return xanVcCondFixnump(alTail(brs), tacc, alCons(fBase, facc))
				} else {
					return xanVcCondFixnump(alTail(brs), alCons(tBase, tacc), alCons(fBase, facc))
				}
			}
		}
	}
}

// Split 1-arg type-predicate branches (stringp, numberp, symbolp, pidp, vecp, etc.) into true/false states;
// unvalidated (utd) operands never prune branches as dead so unverified container elements cannot prove false VCs.
func xanVcCondTypePred(op any, brs any, tacc any, facc any) any {
	if (brs == nil) {
		return xanVcPruneSplit(tacc, facc)
	} else {
		b := alHead(brs)
		vid := alAt(b, 0)
		k := alAt(b, 1)
		st := alAt(b, 2)
		if alTruthy(xanValuesKindP(xanStripUtd(k))) {
			return alCons(nil, alCat(alStr(op), " cannot take multi-value (values ...) operand"))
		} else {
			sp := xanVcSplitTypePredOne(op, vid, k, st)
			return xanVcCondTypePred(
				op,
				alTail(brs),
				xanRevAppend(alHead(sp), tacc),
				xanRevAppend(alTail(sp), facc),
			)
		}
	}
}

// Split (null x) and (pairp x) branches using exact list-length, nullable (? T), union (or ...), or bool nil constraints.
func xanVcCondListPred(op any, brs any, tacc any, facc any) any {
	if (brs == nil) {
		return xanVcPruneSplit(tacc, facc)
	} else {
		b := alHead(brs)
		vid := alAt(b, 0)
		k := alAt(b, 1)
		st := alAt(b, 2)
		if (alEq(op, alSym("null")) && alEq(k, alSym("null"))) {
			return xanVcCondListPred(op, alTail(brs), alCons(st, tacc), facc)
		} else if (alEq(op, alSym("pairp")) && alEq(k, alSym("null"))) {
			return xanVcCondListPred(op, alTail(brs), tacc, alCons(st, facc))
		} else if (alEq(op, alSym("null")) && alTruthy(xanBoolishKindP(k))) {
			return xanVcCondListPred(
				op,
				alTail(brs),
				alCons(xanStAddTeq(st, vid, xanStFalseId()), tacc),
				alCons(xanStAddTne(st, vid, xanStFalseId()), facc),
			)
		} else if (alEq(op, alSym("null")) &&
			(alTruthy(xanOptKindP(k)) || (alTruthy(xanUtdP(k)) && alTruthy(xanOptKindP(alTail(k)))))) {
			bk := xanStripUtd(k)
			nlr := xanStLit(st, nil, bk)
			nid := alHead(nlr)
			s1 := alTail(nlr)
			return xanVcCondListPred(
				op,
				alTail(brs),
				alCons(xanStAddTeq(s1, vid, nid), tacc),
				alCons(xanStAddTne(s1, vid, nid), facc),
			)
		} else if (alEq(op, alSym("null")) && alTruthy(xanNonnullValidatedKindP(k))) {
			return xanVcCondListPred(op, alTail(brs), tacc, alCons(st, facc))
		} else if alTruthy(xanListKindP(k)) {
			lr := xanStVlen(st, vid)
			lid := alHead(lr)
			s1 := alTail(lr)
			eq0 := xanStAddEqInt(s1, xanLinVar(lid))
			ge1 := xanStAddLe(s1, xanLinAdd(xanLinVarC(lid, -1), xanLinConst(1)))
			if alEq(op, alSym("null")) {
				return xanVcCondListPred(op, alTail(brs), alCons(eq0, tacc), alCons(ge1, facc))
			} else {
				return xanVcCondListPred(op, alTail(brs), alCons(ge1, tacc), alCons(eq0, facc))
			}
		} else if (alTruthy(xanUnionKindP(xanStripUtd(k))) ||
			(pairp(xanStripUtd(k)) && alEq(alHead(xanStripUtd(k)), alSym("tparam"))) ||
			(alEq(op, alSym("pairp")) &&
				(alTruthy(xanOptKindP(xanStripUtd(k))) || alTruthy(xanNonnullValidatedKindP(xanStripUtd(k)))))) {
			sp := xanVcSplitTypePredOne(op, vid, k, st)
			return xanVcCondListPred(
				op,
				alTail(brs),
				xanRevAppend(alHead(sp), tacc),
				xanRevAppend(alTail(sp), facc),
			)
		} else {
			return alCons(nil, alCat(alStr(op), " requires list, union, or nullable operand in verified contract, got ", alStr(k)))
		}
	}
}

// Evaluate let / par-let / let* bindings -> (cons t (list (cons new-env st))) | (cons nil err)
func xanVcEvalLetBinds(binds any, outerEnv any, ests any, seqP any, genv any) any {
	if (binds == nil) {
		return alCons(true, ests)
	} else {
		b := alHead(binds)
		lp := xanLetLhsParts(alHead(b))
		nm := alHead(lp)
		ty := alTail(lp)
		want := func() any { if alTruthy(ty) { return xanTypeKind(ty, xanGeSmap(genv), xanGeDmap(genv), xanGeTparams(genv)) }; return nil }()
		rhs := alHead(alTail(b))
		return xanLetOk(
			(_ty(
				func() any {
					if (alTruthy(ty) &&
						alTruthy(xanTypeMentionsFutureP(ty, xanGeSmap(genv), xanGeDmap(genv), map[any]any{}))) {
						return alCons(nil, alCat("Verification error in let binding ", alStr(nm), ": future / (future T) is impure concurrency and fails closed"))
					} else if (alTruthy(ty) && (want == nil)) {
						return xanErrCat("Unsupported typed let binding: ", alStr(nm))
					} else {
						return alCons(true, nil)
					}
				}(),
			))(r(xanVcEvalOneBind(nm, rhs, want, outerEnv, ests, seqP, genv, nil))),
			func() any { if (xanProperListLen(r) > 128) { return alCons(nil, "Verification failed: branch explosion limit (128) exceeded in let") }; return xanVcEvalLetBinds(alTail(binds), outerEnv, r, seqP, genv) }(),
		)
	}
}

// Symbolically evaluate one let/let*/par-let binding RHS across active (env . state) pairs and bind its result.
func xanVcEvalOneBind(nm any, rhs any, want any, outerEnv any, ests any, seqP any, genv any, acc any) any {
	if (ests == nil) {
		return alCons(true, reverse(acc))
	} else {
		es := alHead(ests)
		curEnv := alHead(es)
		st := alTail(es)
		evalEnv := func() any { if alTruthy(seqP) { return curEnv }; return outerEnv }()
		return xanLetOk(
			(er(
				xanVcEval(
					rhs,
					evalEnv,
					st,
					genv,
					func() any { if alEq(want, alSym("any")) { return nil }; return want }(),
				),
			))(
				_ty(xanVcCheckLetKinds(nm, want, er)),
				nacc(xanVcBindResults(nm, want, curEnv, er, acc)),
			),
			xanVcEvalOneBind(nm, rhs, want, outerEnv, alTail(ests), seqP, genv, nacc),
		)
	}
}

// Check all RHS exit kinds without granting runtime validation that a let annotation does not perform.
func xanVcCheckLetKinds(nm any, want any, brs any) any {
	if ((want == nil) || alEq(want, alSym("any")) || (brs == nil)) {
		return alCons(true, nil)
	} else {
		got := xanStripUtd(alAt(alHead(brs), 1))
		if (alTruthy(xanKindCompatP(got, want)) || (pairp(got) && alEq(alHead(got), want))) {
			return xanVcCheckLetKinds(nm, want, alTail(brs))
		} else {
			return alCons(nil, alCat("Type mismatch in let binding ", alStr(nm), ": expected ", alStr(want), ", got ", alStr(got)))
		}
	}
}

// Kind a binder carrying an explicit `int` or `num` annotation takes. Those two annotations are the binder's
// whole type: `int` grants no fix61 range and `num` is not modelled numerically, so a narrower initializer
// kind is widened back to the declaration instead of leaking a fixnum fact the declared type does not carry.
func xanVcDeclaredBindKind(want any, rk any) any {
	if ((alEq(want, alSym("exint")) || alEq(want, alSym("num"))) && (!alTruthy(xanValuesKindP(rk)))) {
		if alTruthy(xanUtdP(rk)) {
			return alCons(alSym("utd"), want)
		} else {
			return want
		}
	} else {
		return rk
	}
}

// Extend a lexical symbolic environment with a newly bound variable across all result branches, rejecting multi-value (values ...).
func xanVcBindResults(nm any, want any, baseEnv any, brs any, acc any) any {
	if (brs == nil) {
		return alCons(true, acc)
	} else {
		b := alHead(brs)
		if alTruthy(xanValuesKindP(alAt(b, 1))) {
			return alCons(nil, alCat("Multi-value (values ...) cannot be bound in let/let*/par-let for '", alStr(nm), "' (use bind/mv-let)"))
		} else {
			return xanVcBindResults(
				nm,
				want,
				baseEnv,
				alTail(brs),
				alCons(alCons(alPut(baseEnv, nm, alCons(alAt(b, 0), xanVcDeclaredBindKind(want, alAt(b, 1)))), alAt(b, 2)), acc),
			)
		}
	}
}

// Evaluate progn over a list of expressions (checking safety on all non-final exprs!)
func xanVcEvalProgn(exprs any, env any, st any, genv any, expK any) any {
	if (exprs == nil) {
		return alCons(nil, "Empty progn")
	} else if (alTail(exprs) == nil) {
		return xanVcEval(alHead(exprs), env, st, genv, expK)
	} else {
		return xanLetOk(
			(er(xanVcEval(alHead(exprs), env, st, genv, nil)))(),
			xanVcEvalPrognRest(alTail(exprs), env, er, genv, expK, nil),
		)
	}
}

// Continue evaluating remaining progn expressions across each branch produced by an earlier side expression.
func xanVcEvalPrognRest(exprs any, env any, brs any, genv any, expK any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xanLetOk(
			(er(xanVcEvalProgn(exprs, env, alAt(alHead(brs), 2), genv, expK)))(),
			xanVcEvalPrognRest(exprs, env, alTail(brs), genv, expK, xanRevAppend(er, acc)),
		)
	}
}

// Symbolically evaluate a body expression sequence across every bound (env . state) pair.
func xanVcEvalOverEsts(body any, ests any, genv any, expK any, acc any) any {
	if (ests == nil) {
		return alCons(true, reverse(acc))
	} else {
		es := alHead(ests)
		return xanLetOk(
			(er(xanVcEvalProgn(body, alHead(es), alTail(es), genv, expK)))(),
			xanVcEvalOverEsts(body, alTail(ests), genv, expK, xanRevAppend(er, acc)),
		)
	}
}

// Check constant value of an integer var-id from its term/hyps (for constant divisor/mul detection)
func xanVcKnownConst(vid any, hypsLe any) any {
	return xanVcKnownConstLoop(vid, hypsLe, nil, nil)
}

// Scan unit bounds in linear hypotheses to detect when an integer variable is pinned to an exact constant.
func xanVcKnownConstLoop(vid any, hyps any, lo any, hi any) any {
	if (hyps == nil) {
		if ((!(lo == nil)) && (!(hi == nil)) && (lo == hi)) {
			return lo
		} else {
			return nil
		}
	} else {
		l := alHead(hyps)
		cs := alTail(l)
		if (pairp(cs) && (alTail(cs) == nil) && (alHead(alHead(cs)) == vid)) {
			s := alTail(alHead(cs))
			k := alHead(l)
			if (s == -1) {
				return xanVcKnownConstLoop(
					vid,
					alTail(hyps),
					func() any { if ((lo == nil) || (k > lo)) { return k }; return lo }(),
					hi,
				)
			} else if (s == 1) {
				u := (0 - k)
				return xanVcKnownConstLoop(
					vid,
					alTail(hyps),
					lo,
					func() any { if ((hi == nil) || (u < hi)) { return u }; return hi }(),
				)
			} else {
				return xanVcKnownConstLoop(vid, alTail(hyps), lo, hi)
			}
		} else {
			return xanVcKnownConstLoop(vid, alTail(hyps), lo, hi)
		}
	}
}

// Evaluate binary arithmetic op on arg branches
// Compute exact BigInt 2^k for constant fxshl shift multiplication.
func xanPow2Loop(k any, acc any) any {
	if (k <= 0) {
		return acc
	} else {
		return xanPow2Loop(alWrap((k - 1)), (acc * 2))
	}
}

// Prove every integer-typed argument in a call or constructor fits within its required runtime domain [lo, hi].
func xanVcProveIntArgsRange(aids any, ks any, lo any, hi any, st any, desc any) any {
	if (aids == nil) {
		return alCons(true, st)
	} else {
		aid := alHead(aids)
		k := alHead(ks)
		if alEq(k, alSym("int")) {
			return xanLetOk(
				(r(xanVcProveRange(st, aid, lo, hi, desc)))(),
				xanVcProveIntArgsRange(alTail(aids), alTail(ks), lo, hi, r, desc),
			)
		} else {
			return xanVcProveIntArgsRange(alTail(aids), alTail(ks), lo, hi, st, desc)
		}
	}
}

// Discharge the i64 range of int and (? i64) boundary args: prove it for validated actuals; assume it for unvalidated
// int args where the boundary has a runtime guard (gs flag); reject unvalidated values at (? i64) boundaries.
func xanVcGuardIntArgs(aids any, aks any, ks any, gs any, lo any, hi any, st any, desc any) any {
	if (aids == nil) {
		return alCons(true, st)
	} else {
		aid := alHead(aids)
		ak := alHead(aks)
		k := alHead(ks)
		g := alHead(gs)
		if alTruthy(xanKindOptOrUnionHasIntP(k)) {
			if alEq(ak, alSym("int")) {
				return xanLetOk(
					(r(xanVcProveRange(st, aid, lo, hi, desc)))(),
					xanVcGuardIntArgs(alTail(aids), alTail(aks), alTail(ks), alTail(gs), lo, hi, r, desc),
				)
			} else if alTruthy(xanUtdP(ak)) {
				return alCons(nil, alCat("Unvalidated value cannot cross ", alStr(k), " boundary in ", desc))
			} else {
				return xanVcGuardIntArgs(alTail(aids), alTail(aks), alTail(ks), alTail(gs), lo, hi, st, desc)
			}
		} else if (!(alEq(k, alSym("int")))) {
			return xanVcGuardIntArgs(alTail(aids), alTail(aks), alTail(ks), alTail(gs), lo, hi, st, desc)
		} else if alTruthy(xanUtdIntP(ak)) {
			return xanVcGuardIntArgs(
				alTail(aids),
				alTail(aks),
				alTail(ks),
				alTail(gs),
				lo,
				hi,
				func() any { if (alTruthy(g) && (xanStMode(st) == nil)) { return xanStAssumeRange(st, aid, lo, hi) }; return st }(),
				desc,
			)
		} else {
			return xanLetOk(
				(r(xanVcProveRange(st, aid, lo, hi, desc)))(),
				xanVcGuardIntArgs(alTail(aids), alTail(aks), alTail(ks), alTail(gs), lo, hi, r, desc),
			)
		}
	}
}

// Allocate a fresh int term named nm constrained equal to linear form x, returning (term-id . state).
// local
func xanStFreshIntEq(st any, nm any, x any) any {
	ar := xanStAllocFresh(st, []any{alSym("var"), nm, alSym("int")})
	rid := alHead(ar)
	return alCons(rid, xanStAddEqInt(alTail(ar), xanLinSub(xanLinVar(rid), x)))
}

// Result term of an exact-integer arithmetic op on validated operands a, v2: Ok (term-id . state) after proving any
// nonzero divisor, or an error for a non-constant fxshl count or an unsupported op. Fixnum range checks are the caller's.
// local
func xanVcArithIntTerm(op any, a any, v2 any, st any) any {
	if (alEq(op, alSym("+")) || alEq(op, alSym("fx+"))) {
		return alCons(true, xanStFreshIntEq(st, "__add", xanLinAdd(xanLinVar(a), xanLinVar(v2))))
	} else if (alEq(op, alSym("-")) || alEq(op, alSym("fx-"))) {
		return alCons(true, xanStFreshIntEq(st, "__sub", xanLinDiff(a, v2)))
	} else if (alEq(op, alSym("*")) || alEq(op, alSym("fx*"))) {
		ca := xanVcKnownConst(a, alAt(st, 3))
		cb := xanVcKnownConst(v2, alAt(st, 3))
		return alCons(true, func() any {
			if (!(ca == nil)) {
				return xanStFreshIntEq(st, "__mulc", xanLinVarC(v2, ca))
			} else if (!(cb == nil)) {
				return xanStFreshIntEq(st, "__mulc", xanLinVarC(a, cb))
			} else {
				return xanStAllocCached(st, alCat("mul:", alStr(a), ":", alStr(v2)), []any{alSym("mul"), a, v2})
			}
		}())
	} else if (alEq(op, alSym("/")) ||
		alEq(op, alSym("mod")) ||
		alEq(op, alSym("fx/")) ||
		alEq(op, alSym("fxmod"))) {
		return xanLetOk(
			(s1(xanVcProveNz(st, v2, alCat(alStr(op), " divisor != 0"))))(),
			func() any {
				cd := xanVcKnownConst(v2, alAt(s1, 3))
				isDiv := (alEq(op, alSym("/")) || alEq(op, alSym("fx/")))
				return alCons(true, func() any {
					if ((!(cd == nil)) && (!(cd == 0))) {
						qr := xanStAllocCached(s1, alCat("fdivc:", alStr(a), ":", alStr(cd)), []any{alSym("fdiv-c"), a, cd})
						if alTruthy(isDiv) {
							return qr
						} else {
							return xanStAllocCached(
								alTail(qr),
								alCat("fmodc:", alStr(a), ":", alStr(cd)),
								[]any{alSym("fmod-c"), a, cd},
							)
						}
					} else {
						qr := xanStAllocCached(s1, alCat("fdiv:", alStr(a), ":", alStr(v2)), []any{alSym("fdiv"), a, v2})
						qid := alHead(qr)
						rr := xanStAllocCached(
							alTail(qr),
							alCat("fmod:", alStr(a), ":", alStr(v2)),
							[]any{alSym("fmod"), a, v2},
						)
						pr := xanStAllocCached(
							alTail(rr),
							alCat("mul:", alStr(qid), ":", alStr(v2)),
							[]any{alSym("mul"), qid, v2},
						)
						return alCons(func() any { if alTruthy(isDiv) { return qid }; return alHead(rr) }(), alTail(pr))
					}
				}())
			}(),
		)
	} else if alEq(op, alSym("fxshl")) {
		ck := xanVcKnownConst(v2, alAt(st, 3))
		if ((ck == nil) || (ck < 0) || (ck > 60)) {
			return alCons(nil, "fxshl requires provably constant shift count in 0..60")
		} else {
			return alCons(true, xanStFreshIntEq(st, "__fxshl", xanLinVarC(a, xanPow2Loop(ck, 1))))
		}
	} else {
		return alCons(nil, alCat("Unsupported arithmetic op: ", alStr(op)))
	}
}

// Symbolically evaluate exact and fixnum arithmetic (+, -, *, /, mod, fx*, fxshl), generating overflow and div!=0 VCs.
func xanVcEvalArithOp(op any, isFx any, brs any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(brs)
		ids := alAt(b, 0)
		ks := alAt(b, 1)
		st0 := alAt(b, 2)
		a := nth(0, ids)
		v2 := nth(1, ids)
		ka := nth(0, ks)
		kb := nth(1, ks)
		rk := xanArithResultKind(ka, kb, isFx)
		if (rk == nil) {
			return alCons(nil, alCat("Arithmetic op '", alStr(op), "' requires int operands, got ", alStr(ka), " and ", alStr(kb)))
		} else {
			return xanLetOk(
				(st(
					func() any {
						if alTruthy(isFx) {
							return xanLetOk(
								(r1(xanVcProveRange(st0, a, xanFxMin(), xanFxMax(), alCat(alStr(op), " lhs fixnum"))))(),
								xanVcProveRange(r1, v2, xanFxMin(), xanFxMax(), alCat(alStr(op), " rhs fixnum")),
							)
						} else if alTruthy(xanUtdP(rk)) {
							return xanStEvent(
								st0,
								func() any {
									if alEq(op, alSym("mod")) {
										return alSym("num2i")
									} else if alEq(op, alSym("/")) {
										return alSym("num2d")
									} else {
										return alSym("num2")
									}
								}(),
								[]any{a, v2},
							)
						} else if alTruthy(xanUtdP(ka)) {
							return xanStEvent(st0, alSym("int"), []any{a})
						} else if alTruthy(xanUtdP(kb)) {
							return xanStEvent(st0, alSym("int"), []any{v2})
						} else {
							return alCons(true, st0)
						}
					}(),
				))(),
				func() any {
					if alTruthy(xanUtdP(rk)) {
						return xanLetOk(
							(s1(func() any { if (alEq(op, alSym("/")) || alEq(op, alSym("mod"))) { return xanVcProveNz(st, v2, alCat(alStr(op), " divisor != 0")) }; return alCons(true, st) }()))(),
							func() any {
								ar := xanStAllocCached(
									s1,
									alCat("utdarith:", alStr(op), ":", alStr(a), ":", alStr(v2)),
									[]any{alSym("var"), "__utd_arith", alSym("int")},
								)
								s2 := xanStAddEvFact(alTail(ar), alSym("deriv"), []any{alHead(ar), a, v2})
								return xanVcEvalArithOp(op, isFx, alTail(brs), alCons([]any{alHead(ar), rk, s2}, acc))
							}(),
						)
					} else {
						return xanLetOk(
							(rp(xanVcArithIntTerm(op, a, v2, st)))(),
							func() any {
								rid := alHead(rp)
								s1 := alTail(rp)
								return xanLetOk(
									(sr1(func() any { if (alTruthy(isFx) || alEq(op, alSym("fxshl"))) { return xanVcProveRange(s1, rid, xanFxMin(), xanFxMax(), alCat(alStr(op), " result fixnum")) }; return alCons(true, s1) }()))(),
									xanVcEvalArithOp(op, isFx, alTail(brs), alCons([]any{rid, rk, sr1}, acc)),
								)
							}(),
						)
					}
				}(),
			)
		}
	}
}

// Evaluate typed vector operations with FULL runtime bounds, cap & domain safety VCs
// Return the runtime maximum allocation length cap for a typed vector kind.
func xanVcVecCapFor(vt any) any {
	__xar_case_k := vt
	switch __xar_case_k {
	case alSym("i64vec"):
		return xanI64vecCap()
	case alSym("i32vec"):
		return xanI32vecCap()
	case alSym("u8vec"):
		return xanU8vecCap()
	case alSym("f32vec"):
		return xanF32vecCap()
	case alSym("f64vec"):
		return xanI64vecCap()
	default:
		return 0
	}
}

// Prove a vector element value fits within the domain of i64-vec, i32-vec, u8-vec, or f32-vec.
func xanVcProveVecElemRange(st any, vt any, valId any, valK any) any {
	if alEq(vt, alSym("i64vec")) {
		if (!(alEq(valK, alSym("int")))) {
			return alCons(nil, "i64-vec element must be int")
		} else {
			return xanVcProveRange(st, valId, xanI64RawMin(), xanI64RawMax(), "i64-vec element i64")
		}
	} else if alEq(vt, alSym("i32vec")) {
		if (!(alEq(valK, alSym("int")))) {
			return alCons(nil, "i32-vec element must be int")
		} else {
			return xanVcProveRange(st, valId, xanI32Min(), xanI32Max(), "i32-vec element i32")
		}
	} else if alEq(vt, alSym("u8vec")) {
		if (!(alEq(valK, alSym("int")))) {
			return alCons(nil, "u8-vec element must be int")
		} else {
			return xanVcProveRange(st, valId, 0, 255, "u8-vec element u8")
		}
	} else if alEq(vt, alSym("f32vec")) {
		if (alEq(valK, alSym("float")) || alEq(valK, alSym("int"))) {
			return alCons(true, st)
		} else {
			return alCons(nil, "f32-vec element must be float or int")
		}
	} else {
		return alCons(nil, "unknown vector type")
	}
}

// Return the symbolic element kind ('float for f32-vec, 'int for integer vectors).
func xanVcVecElemKind(vt any) any {
	if alEq(vt, alSym("f32vec")) {
		return alSym("float")
	} else {
		return alSym("int")
	}
}

// Return true if every kind in a non-empty list is equal to the first element's kind.
func xanAllKindsEqualLoop(k0 any, ks any) any {
	if (ks == nil) {
		return true
	} else if alEqual(k0, alHead(ks)) {
		return xanAllKindsEqualLoop(k0, alTail(ks))
	} else {
		return nil
	}
}

// Return true if a non-empty tuple element-kind list is homogeneous.
func xanAllKindsEqualP(ks any) any {
	return alAnd(pairp(ks), func() any { return xanAllKindsEqualLoop(alHead(ks), alTail(ks)) })
}

// Length branch (vec len-id 'int st) of a vector/str/list operand, first pinning a tuple operand's fixed length.
// local
func xanVcLenBr(st any, vid any, k any) any {
	lr := xanStVlen(
		func() any { if alTruthy(xanTupleKindP(k)) { return xanStAssumeTupleLen(st, vid, k) }; return st }(),
		vid,
	)
	return []any{alHead(lr), alSym("int"), alTail(lr)}
}

// Length-style vector ops (*-vec-len, vec-len, len, length): type-check the operand and return its length branch.
func xanVcVecOpLenBr(op any, ids any, ks any, st any, nargs any) any {
	if (alEq(op, alSym("i64-vec-len")) ||
		alEq(op, alSym("i32-vec-len")) ||
		alEq(op, alSym("u8-vec-len")) ||
		alEq(op, alSym("f32-vec-len"))) {
		want := func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("i64-vec-len"):
				return alSym("i64vec")
			case alSym("i32-vec-len"):
				return alSym("i32vec")
			case alSym("u8-vec-len"):
				return alSym("u8vec")
			default:
				return alSym("f32vec")
			}
		}()
		if (!((nargs == 1) && alEq(nth(0, ks), want))) {
			return alCons(nil, alCat(alStr(op), " requires 1 arg of type ", alStr(want)))
		} else {
			return alCons(true, xanVcLenBr(st, nth(0, ids), want))
		}
	} else if alEq(op, alSym("vec-len")) {
		if (!(nargs == 1)) {
			return alCons(nil, "vec-len requires 1 arg")
		} else {
			k0 := nth(0, ks)
			v0 := nth(0, ids)
			if (alTruthy(xanTupleKindP(k0)) || alTruthy(xanVecKindP(k0))) {
				return alCons(true, xanVcLenBr(st, v0, k0))
			} else {
				return xanErrCat("vec-len unsupported on type ", alStr(k0))
			}
		}
	} else if alEq(op, alSym("len")) {
		if (!(nargs == 1)) {
			return alCons(nil, "len requires 1 arg")
		} else {
			k0 := nth(0, ks)
			v0 := nth(0, ids)
			if (alTruthy(xanTupleKindP(k0)) ||
				alEq(k0, alSym("i64vec")) ||
				alEq(k0, alSym("i32vec")) ||
				alEq(k0, alSym("u8vec")) ||
				alEq(k0, alSym("f32vec")) ||
				alEq(k0, alSym("f64vec")) ||
				alEq(k0, alSym("str")) ||
				alTruthy(xanVecKindP(k0)) ||
				alTruthy(xanListKindP(k0))) {
				return alCons(true, xanVcLenBr(st, v0, k0))
			} else {
				return xanErrCat("len unsupported on type ", alStr(k0))
			}
		}
	} else if alEq(op, alSym("length")) {
		if (!(nargs == 1)) {
			return alCons(nil, "length requires 1 arg")
		} else {
			k0 := nth(0, ks)
			v0 := nth(0, ids)
			if (alTruthy(xanTupleKindP(k0)) ||
				alEq(k0, alSym("str")) ||
				alTruthy(xanVecKindP(k0)) ||
				alTruthy(xanListKindP(k0))) {
				return alCons(true, xanVcLenBr(st, v0, k0))
			} else {
				return alCons(nil, alCat("length unsupported on typed vector/type ", alStr(k0), " (use len)"))
			}
		}
	} else {
		return xanErrCat("Unsupported vector op: ", alStr(op))
	}
}

// vec-ref branch: constant-index or homogeneous tuple indexing and bounds-checked (vec T) indexing.
func xanVcVecOpRefBr(op any, ids any, ks any, st any, nargs any) any {
	if alEq(op, alSym("vec-ref")) {
		if (!(nargs == 2)) {
			return alCons(nil, "vec-ref requires 2 args")
		} else {
			k0 := nth(0, ks)
			k1 := nth(1, ks)
			vId := nth(0, ids)
			iId := nth(1, ids)
			if (!(alEq(k1, alSym("int")))) {
				return alCons(nil, alCat("vec-ref requires int index, got ", alStr(k1)))
			} else if alTruthy(xanTupleKindP(k0)) {
				elemKs := alTail(k0)
				tn := xanProperListLen(elemKs)
				s1 := xanStAssumeTupleLen(st, vId, k0)
				lr := xanStVlen(s1, vId)
				lid := alHead(lr)
				s1b := alTail(lr)
				c := xanVcKnownConst(iId, alAt(s1b, 3))
				if (!(c == nil)) {
					if ((c < 0) || (c >= tn)) {
						return alCons(nil, alCat("vec-ref tuple index ", alStr(c), " out of bounds for tuple of length ", alStr(tn)))
					} else {
						return xanLetOk(
							(r2(xanVcProveIndex(s1b, iId, lid, "vec-ref tuple")))(),
							func() any {
								ek := nth(c, elemKs)
								vd := alGet(alAt(r2, 1), vId)
								if (alEq(alAt(vd, 0), alSym("app")) &&
									alEq(alAt(vd, 1), alSym("tuple")) &&
									(c < xanProperListLen(alAt(vd, 2)))) {
									return alCons(true, []any{nth(c, alAt(vd, 2)), ek, r2})
								} else {
									ar := xanStApp(r2, alCat("tup-ref:", alStr(c)), alCons(alSym("tup-ref"), c), []any{vId}, ek)
									return alCons(true, []any{alHead(ar), xanUtdKind(ek), alTail(ar)})
								}
							}(),
						)
					}
				} else if (!alTruthy(xanAllKindsEqualP(elemKs))) {
					return alCons(nil, "vec-ref on heterogeneous tuple requires a provably constant index")
				} else {
					return xanLetOk(
						(r2(xanVcProveIndex(s1b, iId, lid, "vec-ref tuple")))(),
						func() any {
							ek := alHead(elemKs)
							ar := xanStApp(r2, "vref:tuple", alCons(alSym("vref"), alSym("tuple")), []any{vId, iId}, ek)
							return alCons(true, []any{alHead(ar), xanUtdKind(ek), alTail(ar)})
						}(),
					)
				}
			} else if (pairp(k0) && alEq(alHead(k0), alSym("vec"))) {
				ek := alTail(k0)
				lr := xanStVlen(st, vId)
				lid := alHead(lr)
				s1 := alTail(lr)
				return xanLetOk(
					(r2(xanVcProveIndex(s1, iId, lid, "vec-ref")))(),
					func() any {
						ar := xanStApp(r2, "vref:vec", alCons(alSym("vref"), alSym("vec")), []any{vId, iId}, ek)
						return alCons(true, []any{alHead(ar), xanUtdKind(ek), alTail(ar)})
					}(),
				)
			} else {
				return alCons(nil, alCat("vec-ref requires tuple or parameterized (vec T), got ", alStr(k0)))
			}
		}
	} else {
		return xanErrCat("Unsupported vector op: ", alStr(op))
	}
}

// Typed vector constructors and accessors (*-vec-make, *-vec-ref, *-vec-set) with cap, bounds and domain VCs.
func xanVcVecOpTypedBr(op any, ids any, ks any, st any, nargs any) any {
	if (alEq(op, alSym("i64-vec-make")) ||
		alEq(op, alSym("i32-vec-make")) ||
		alEq(op, alSym("u8-vec-make")) ||
		alEq(op, alSym("f32-vec-make"))) {
		if (!(nargs == 2)) {
			return xanErrCat(alStr(op), " requires 2 args")
		} else {
			vt := func() any {
				__xar_case_k := op
				switch __xar_case_k {
				case alSym("i64-vec-make"):
					return alSym("i64vec")
				case alSym("i32-vec-make"):
					return alSym("i32vec")
				case alSym("u8-vec-make"):
					return alSym("u8vec")
				default:
					return alSym("f32vec")
				}
			}()
			nId := nth(0, ids)
			vId := nth(1, ids)
			if (!(alEq(nth(0, ks), alSym("int")))) {
				return xanErrCat(alStr(op), " size must be int")
			} else {
				return xanLetOk(
					(r1(xanVcProveRange(st, nId, 0, xanVcVecCapFor(vt), alCat(alStr(op), " length cap"))))(r2(xanVcProveVecElemRange(r1, vt, vId, nth(1, ks)))),
					func() any {
						ar := xanStApp(r2, alCat("vmake:", alStr(vt)), alCons(alSym("vmake"), vt), []any{nId, vId}, vt)
						vid := alHead(ar)
						lr := xanStVlen(alTail(ar), vid)
						s3 := xanStAddEqInt(alTail(lr), xanLinSub(xanLinVar(alHead(lr)), xanLinVar(nId)))
						return alCons(true, []any{vid, vt, s3})
					}(),
				)
			}
		}
	} else if (alEq(op, alSym("i64-vec-ref")) ||
		alEq(op, alSym("i32-vec-ref")) ||
		alEq(op, alSym("u8-vec-ref")) ||
		alEq(op, alSym("f32-vec-ref"))) {
		if (!(nargs == 2)) {
			return xanErrCat(alStr(op), " requires 2 args")
		} else {
			vt := func() any {
				__xar_case_k := op
				switch __xar_case_k {
				case alSym("i64-vec-ref"):
					return alSym("i64vec")
				case alSym("i32-vec-ref"):
					return alSym("i32vec")
				case alSym("u8-vec-ref"):
					return alSym("u8vec")
				default:
					return alSym("f32vec")
				}
			}()
			vId := nth(0, ids)
			iId := nth(1, ids)
			if (!(alEq(nth(0, ks), vt) && alEq(nth(1, ks), alSym("int")))) {
				return xanErrCat(alStr(op), " type mismatch")
			} else {
				lr := xanStVlen(st, vId)
				lid := alHead(lr)
				s1 := alTail(lr)
				return xanLetOk(
					(r2(xanVcProveIndex(s1, iId, lid, alStr(op))))(),
					func() any {
						ek := xanVcVecElemKind(vt)
						ar := xanStApp(r2, alCat("vref:", alStr(vt)), alCons(alSym("vref"), vt), []any{vId, iId}, ek)
						rid := alHead(ar)
						s2 := alTail(ar)
						s3 := func() any {
							if alEq(vt, alSym("u8vec")) {
								return xanStAddLe(xanStAddLe(s2, xanLinVarC(rid, -1)), xanLinAdd(xanLinVar(rid), xanLinConst(-255)))
							} else if alEq(vt, alSym("i32vec")) {
								return xanStAddLe(
									xanStAddLe(s2, xanLinAdd(xanLinVarC(rid, -1), xanLinConst(xanI32Min()))),
									xanLinAdd(xanLinVar(rid), xanLinConst((0 - xanI32Max()))),
								)
							} else if alEq(vt, alSym("i64vec")) {
								return xanStAssumeRange(s2, rid, xanI64RawMin(), xanI64RawMax())
							} else {
								return s2
							}
						}()
						return alCons(true, []any{rid, ek, s3})
					}(),
				)
			}
		}
	} else if (alEq(op, alSym("i64-vec-set")) ||
		alEq(op, alSym("i32-vec-set")) ||
		alEq(op, alSym("u8-vec-set")) ||
		alEq(op, alSym("f32-vec-set"))) {
		if (!(nargs == 3)) {
			return xanErrCat(alStr(op), " requires 3 args")
		} else {
			vt := func() any {
				__xar_case_k := op
				switch __xar_case_k {
				case alSym("i64-vec-set"):
					return alSym("i64vec")
				case alSym("i32-vec-set"):
					return alSym("i32vec")
				case alSym("u8-vec-set"):
					return alSym("u8vec")
				default:
					return alSym("f32vec")
				}
			}()
			vId := nth(0, ids)
			iId := nth(1, ids)
			xId := nth(2, ids)
			if (!(alEq(nth(0, ks), vt) && alEq(nth(1, ks), alSym("int")))) {
				return xanErrCat(alStr(op), " type mismatch")
			} else {
				lr := xanStVlen(st, vId)
				lid := alHead(lr)
				s1 := alTail(lr)
				return xanLetOk(
					(r2(xanVcProveIndex(s1, iId, lid, alStr(op))))(r3(xanVcProveVecElemRange(r2, vt, xId, nth(2, ks)))),
					func() any {
						ar := xanStApp(r3, alCat("vset:", alStr(vt)), alCons(alSym("vset"), vt), []any{vId, iId, xId}, vt)
						nid := alHead(ar)
						nlr := xanStVlen(alTail(ar), nid)
						s4 := xanStAddEqInt(alTail(nlr), xanLinSub(xanLinVar(alHead(nlr)), xanLinVar(lid)))
						return alCons(true, []any{nid, vt, s4})
					}(),
				)
			}
		}
	} else {
		return xanErrCat("Unsupported vector op: ", alStr(op))
	}
}

// Typed vector arithmetic and scans (add/dot, f32 scale, u8 find, *-vec-sum) with length and range facts.
func xanVcVecOpArithBr(op any, ids any, ks any, st any, nargs any) any {
	if (alEq(op, alSym("i32-vec-add")) ||
		alEq(op, alSym("f32-vec-add")) ||
		alEq(op, alSym("i32-vec-dot"))) {
		if (!(nargs == 2)) {
			return xanErrCat(alStr(op), " requires 2 args")
		} else {
			vt := func() any { if alEq(op, alSym("f32-vec-add")) { return alSym("f32vec") }; return alSym("i32vec") }()
			aId := nth(0, ids)
			bId := nth(1, ids)
			if (!(alEq(nth(0, ks), vt) && alEq(nth(1, ks), vt))) {
				return xanErrCat(alStr(op), " type mismatch")
			} else {
				la := xanStVlen(st, aId)
				lb := xanStVlen(alTail(la), bId)
				return xanLetOk(
					(er(xanVcProveIntEq(alTail(lb), alHead(la), alHead(lb), alCat(alStr(op), " equal lengths"))))(),
					func() any {
						if alEq(op, alSym("i32-vec-dot")) {
							ar := xanStApp(er, "i32dot", alSym("i32dot"), []any{aId, bId}, alSym("int"))
							return alCons(true, []any{alHead(ar), alSym("int"), alTail(ar)})
						} else {
							ar := xanStApp(er, alCat("vadd:", alStr(vt)), alCons(alSym("vadd"), vt), []any{aId, bId}, vt)
							nid := alHead(ar)
							nlr := xanStVlen(alTail(ar), nid)
							s3 := xanStAddEqInt(alTail(nlr), xanLinSub(xanLinVar(alHead(nlr)), xanLinVar(alHead(la))))
							return alCons(true, []any{nid, vt, s3})
						}
					}(),
				)
			}
		}
	} else if alEq(op, alSym("f32-vec-scale")) {
		if (!(nargs == 2)) {
			return alCons(nil, "f32-vec-scale requires 2 args")
		} else {
			aId := nth(0, ids)
			kId := nth(1, ids)
			if (!(alEq(nth(0, ks), alSym("f32vec")) && alEq(nth(1, ks), alSym("float")))) {
				return alCons(nil, "f32-vec-scale type mismatch (expected f32-vec and f64)")
			} else {
				la := xanStVlen(st, aId)
				ar := xanStApp(alTail(la), "f32scale", alSym("f32scale"), []any{aId, kId}, alSym("f32vec"))
				nid := alHead(ar)
				nlr := xanStVlen(alTail(ar), nid)
				s3 := xanStAddEqInt(alTail(nlr), xanLinSub(xanLinVar(alHead(nlr)), xanLinVar(alHead(la))))
				return alCons(true, []any{nid, alSym("f32vec"), s3})
			}
		}
	} else if alEq(op, alSym("u8-vec-find")) {
		if (!(nargs == 3)) {
			return alCons(nil, "u8-vec-find requires 3 args")
		} else {
			vId := nth(0, ids)
			bId := nth(1, ids)
			sId := nth(2, ids)
			if (!(alEq(nth(0, ks), alSym("u8vec")) &&
				alEq(nth(1, ks), alSym("int")) &&
				alEq(nth(2, ks), alSym("int")))) {
				return alCons(nil, "u8-vec-find type mismatch")
			} else {
				lr := xanStVlen(st, vId)
				lid := alHead(lr)
				s1 := alTail(lr)
				return xanLetOk(
					(r1(xanVcProveRange(s1, bId, 0, 255, "u8-vec-find byte")))(
						r2(xanVcProveLe(r1, xanLinVarC(sId, -1), "u8-vec-find start >= 0")),
						r3(xanVcProveLe(r2, xanLinDiff(sId, lid), "u8-vec-find start <= len")),
					),
					func() any {
						ar := xanStApp(r3, "u8find", alSym("u8find"), []any{vId, bId, sId}, alSym("int"))
						rid := alHead(ar)
						s4 := xanStAddLe(alTail(ar), xanLinAdd(xanLinVarC(rid, -1), xanLinConst(-1)))
						s5 := xanStAddLe(s4, xanLinLt(rid, lid))
						return alCons(true, []any{rid, alSym("int"), s5})
					}(),
				)
			}
		}
	} else if (alEq(op, alSym("i64-vec-sum")) ||
		alEq(op, alSym("i32-vec-sum")) ||
		alEq(op, alSym("u8-vec-sum"))) {
		want := func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("i64-vec-sum"):
				return alSym("i64vec")
			case alSym("i32-vec-sum"):
				return alSym("i32vec")
			default:
				return alSym("u8vec")
			}
		}()
		if (!((nargs == 1) && alEq(nth(0, ks), want))) {
			return alCons(nil, alCat(alStr(op), " requires 1 arg of type ", alStr(want)))
		} else {
			vid := nth(0, ids)
			lr := xanStVlen(st, vid)
			lid := alHead(lr)
			ar := xanStApp(
				alTail(lr),
				alCat("vsum:", alStr(want)),
				alCons(alSym("vsum"), want),
				[]any{vid},
				alSym("int"),
			)
			rid := alHead(ar)
			s0 := alTail(ar)
			s1 := func() any {
				if alEq(op, alSym("u8-vec-sum")) {
					return xanStAddLe(xanStAddLe(s0, xanLinVarC(rid, -1)), xanLinSub(xanLinVar(rid), xanLinVarC(lid, 255)))
				} else if alEq(op, alSym("i32-vec-sum")) {
					return xanStAddLe(
						xanStAddLe(s0, xanLinAdd(xanLinVarC(lid, xanI32Min()), xanLinVarC(rid, -1))),
						xanLinSub(xanLinVar(rid), xanLinVarC(lid, xanI32Max())),
					)
				} else {
					return xanStAddLe(
						xanStAddLe(s0, xanLinAdd(xanLinVarC(lid, xanI64RawMin()), xanLinVarC(rid, -1))),
						xanLinSub(xanLinVar(rid), xanLinVarC(lid, xanI64RawMax())),
					)
				}
			}()
			return alCons(true, []any{rid, alSym("int"), s1})
		}
	} else {
		return xanErrCat("Unsupported vector op: ", alStr(op))
	}
}

// Route one vector-op branch to its group evaluator, returning (cons t branch) or a (cons nil msg) rejection.
func xanVcVecOpBr(op any, ids any, ks any, st any, nargs any) any {
	if (alEq(op, alSym("i64-vec-len")) ||
		alEq(op, alSym("i32-vec-len")) ||
		alEq(op, alSym("u8-vec-len")) ||
		alEq(op, alSym("f32-vec-len")) ||
		alEq(op, alSym("vec-len")) ||
		alEq(op, alSym("len")) ||
		alEq(op, alSym("length"))) {
		return xanVcVecOpLenBr(op, ids, ks, st, nargs)
	} else if alEq(op, alSym("vec-ref")) {
		return xanVcVecOpRefBr(op, ids, ks, st, nargs)
	} else if (alEq(op, alSym("i64-vec-make")) ||
		alEq(op, alSym("i32-vec-make")) ||
		alEq(op, alSym("u8-vec-make")) ||
		alEq(op, alSym("f32-vec-make")) ||
		alEq(op, alSym("i64-vec-ref")) ||
		alEq(op, alSym("i32-vec-ref")) ||
		alEq(op, alSym("u8-vec-ref")) ||
		alEq(op, alSym("f32-vec-ref")) ||
		alEq(op, alSym("i64-vec-set")) ||
		alEq(op, alSym("i32-vec-set")) ||
		alEq(op, alSym("u8-vec-set")) ||
		alEq(op, alSym("f32-vec-set"))) {
		return xanVcVecOpTypedBr(op, ids, ks, st, nargs)
	} else {
		return xanVcVecOpArithBr(op, ids, ks, st, nargs)
	}
}

// Symbolically evaluate typed vector ops, tuple vec-len/vec-ref, and len/length, discharging bounds, cap, and domain VCs.
func xanVcEvalVecOp(op any, brs any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(brs)
		ids := alAt(b, 0)
		return xanLetOk(
			(br(xanVcVecOpBr(op, ids, alAt(b, 1), alAt(b, 2), xanProperListLen(ids))))(),
			xanVcEvalVecOp(op, alTail(brs), alCons(br, acc)),
		)
	}
}

// Shared result of the *-get-or / list-head-or lookups: prove an int default fix61 where the element kind ek may
// hold an int, then return the lookup branch, whose value is unvalidated (stored values are never checked against T).
// local
func xanVcGetOrBr(op any, appOp any, ids any, dfltId any, dk any, ek any, st any) any {
	return xanLetOk(
		(s1(func() any { if (alEq(dk, alSym("int")) && (alEq(ek, alSym("int")) || alTruthy(xanKindOptOrUnionHasIntP(ek)))) { return xanVcProveRange(st, dfltId, xanFxMin(), xanFxMax(), alCat(alStr(op), " default fix61")) }; return alCons(true, st) }()))(),
		func() any {
			ar := xanStApp(s1, alStr(appOp), appOp, ids, ek)
			return alCons(true, []any{alHead(ar), xanUtdKind(ek), alTail(ar)})
		}(),
	)
}

// Symbolically evaluate safe stdlib helpers (map-get-or, get-or, vec-get-or, pvec-get-or, list-head-or, try-parse-lisp),
// checking argument types and fix61 defaults; element results are opaque terms of unvalidated (utd) kind.
func xanVcEvalSafeStdlib(op any, brs any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(brs)
		ids := alAt(b, 0)
		ks := alAt(b, 1)
		st := alAt(b, 2)
		nargs := xanProperListLen(ids)
		if (alEq(op, alSym("map-get-or")) || alEq(op, alSym("get-or"))) {
			if (!(nargs == 3)) {
				return xanErrCat(alStr(op), " requires 3 args")
			} else {
				mk := nth(0, ks)
				kk := nth(1, ks)
				dk := nth(2, ks)
				if (!(pairp(mk) && alEq(alHead(mk), alSym("map")) && pairp(alTail(mk)))) {
					return xanErrCat(alStr(op), " requires parameterized (map K V) container")
				} else if (!(alTruthy(xanKindCompatP(kk, alHead(alTail(mk)))) &&
					alTruthy(xanKindCompatP(dk, alTail(alTail(mk)))))) {
					return xanErrCat(alStr(op), " key/default type mismatch")
				} else {
					return xanLetOk(
						(br(xanVcGetOrBr(op, alSym("map-get-or"), ids, nth(2, ids), dk, alTail(alTail(mk)), st)))(),
						xanVcEvalSafeStdlib(op, alTail(brs), alCons(br, acc)),
					)
				}
			}
		} else if (alEq(op, alSym("vec-get-or")) || alEq(op, alSym("pvec-get-or"))) {
			if (!(nargs == 3)) {
				return xanErrCat(alStr(op), " requires 3 args")
			} else {
				tag := func() any { if alEq(op, alSym("vec-get-or")) { return alSym("vec") }; return alSym("pvec") }()
				vk := nth(0, ks)
				ik := nth(1, ks)
				dk := nth(2, ks)
				if (!(pairp(vk) && alEq(alHead(vk), tag) && alEq(ik, alSym("int")))) {
					return alCons(nil, alCat(alStr(op), " requires parameterized (", alStr(tag), " T) and i64 index"))
				} else if (!(alTruthy(xanKindCompatP(dk, alTail(vk))))) {
					return xanErrCat(alStr(op), " default type mismatch")
				} else {
					return xanLetOk(
						(br(xanVcGetOrBr(op, op, ids, nth(2, ids), dk, alTail(vk), st)))(),
						xanVcEvalSafeStdlib(op, alTail(brs), alCons(br, acc)),
					)
				}
			}
		} else if alEq(op, alSym("list-head-or")) {
			if (!(nargs == 2)) {
				return alCons(nil, "list-head-or requires 2 args")
			} else {
				lk := nth(0, ks)
				dk := nth(1, ks)
				if alEq(lk, alSym("empty-list")) {
					return xanVcEvalSafeStdlib(op, alTail(brs), alCons([]any{nth(1, ids), dk, st}, acc))
				} else if (pairp(lk) && alEq(alHead(lk), alSym("list"))) {
					ek := alTail(lk)
					if (!(alTruthy(xanKindCompatP(dk, ek)))) {
						return alCons(nil, "list-head-or default type mismatch")
					} else {
						return xanLetOk(
							(br(xanVcGetOrBr(op, op, ids, nth(1, ids), dk, ek, st)))(),
							xanVcEvalSafeStdlib(op, alTail(brs), alCons(br, acc)),
						)
					}
				} else {
					return alCons(nil, "list-head-or requires parameterized (list T) container")
				}
			}
		} else if alEq(op, alSym("try-parse-lisp")) {
			if (!((nargs == 1) && alEq(nth(0, ks), alSym("str")))) {
				return alCons(nil, "try-parse-lisp requires 1 str argument")
			} else {
				ar := xanStApp(st, "try-parse-lisp", alSym("try-parse-lisp"), ids, alSym("vec"))
				rid := alHead(ar)
				return xanVcEvalSafeStdlib(op, alTail(brs), alCons([]any{rid, alSym("vec"), alTail(ar)}, acc))
			}
		} else {
			return xanErrCat("Unsupported safe stdlib op: ", alStr(op))
		}
	}
}

// Extract (ctor-name . field-ids) if a term ID directly denotes an ADT constructor application.
func xanVcCtorInfoOf(tid any, terms any) any {
	if (!(alHas(terms, tid))) {
		return nil
	} else {
		d := alGet(terms, tid)
		if (alEq(alAt(d, 0), alSym("app")) && pairp(alAt(d, 1)) && alEq(alHead(alAt(d, 1)), alSym("ctor"))) {
			return alCons(alTail(alAt(d, 1)), alAt(d, 2))
		} else {
			return nil
		}
	}
}

// Search path term-equality hypotheses to find a known ADT constructor bound to a scrutinee term.
func xanVcFindBoundCtorLoop(sv any, teqs any, terms any) any {
	if (teqs == nil) {
		return nil
	} else {
		p := alHead(teqs)
		other := func() any {
			if (alHead(p) == sv) {
				return alTail(p)
			} else if (alTail(p) == sv) {
				return alHead(p)
			} else {
				return nil
			}
		}()
		if (other == nil) {
			return xanVcFindBoundCtorLoop(sv, alTail(teqs), terms)
		} else {
			ci := xanVcCtorInfoOf(other, terms)
			if (!(ci == nil)) {
				return ci
			} else {
				return xanVcFindBoundCtorLoop(sv, alTail(teqs), terms)
			}
		}
	}
}

// Return the known ADT constructor and field IDs for a scrutinee term from its descriptor or path equalities.
func xanVcFindBoundCtor(sv any, st any) any {
	c0 := xanVcCtorInfoOf(sv, alAt(st, 1))
	if (!(c0 == nil)) {
		return c0
	} else {
		return xanVcFindBoundCtorLoop(sv, alAt(st, 4), alAt(st, 1))
	}
}

// Is a match pattern catch-all-like (_, else, t, a binding variable, or an (or ...) with such an alternative)?
func xanPatWildLikeP(pat any, vmap any) any {
	if (alEq(pat, alSym("_")) || alEq(pat, alSym("else")) || alEq(pat, true)) {
		return true
	} else if alEq(pat, alSym("__xt18a_end")) {
		return nil
	} else if (symbolp(pat) && (!(pat == nil))) {
		return (!(alHas(vmap, pat) && (alAt(alGet(vmap, pat), 2) == nil)))
	} else if (pairp(pat) && alEq(alHead(pat), alSym("or"))) {
		return xanPatsAnyWildLikeP(alTail(pat), vmap)
	} else {
		return nil
	}
}

// Does any pattern in a list look like a catch-all (see xan-pat-wild-like-p)?
func xanPatsAnyWildLikeP(ps any, vmap any) any {
	if (!pairp(ps)) {
		return nil
	} else if alTruthy(xanPatWildLikeP(alHead(ps), vmap)) {
		return true
	} else {
		return xanPatsAnyWildLikeP(alTail(ps), vmap)
	}
}

// Match an arm against scrutinee (sv, sk0) -> (cons t (vec matched-env-sts fallthrough-sts)) | (cons nil err); a utd
// scrutinee matches on its stripped kind, binders stay utd, and catch-all or t/nil arms on it fail closed.
// `trust-inv` tracks whether the scrutinee comes from a validated ADT value so variant field invariants may be assumed.
func xanVcMatchPat(pat any, sv any, sk0 any, env any, st any, genv any, fromOr any, isTop any, trustInv any) any {
	u := xanUtdP(sk0)
	sk := xanStripUtd(sk0)
	if alTruthy(xanT18aPatP(pat)) {
		return xanT18aVcMatchPat(pat, sv, sk0, env, st, genv, trustInv)
	} else if (alTruthy(u) &&
		alTruthy(isTop) &&
		pairp(sk) &&
		(alEq(alHead(sk), alSym("data")) || alEq(alHead(sk), alSym("struct"))) &&
		alTruthy(xanPatWildLikeP(pat, xanGeVmap(genv)))) {
		return alCons(nil, alCat("Catch-all match arm on an unvalidated ADT/struct value (payload, element or generic field) is unmodeled; match every constructor explicitly: ", alStr(sk)))
	} else if (alTruthy(u) && (alEq(pat, true) || (pat == nil))) {
		return alCons(nil, alCat("Pattern t/nil on an unvalidated value is unmodeled: ", alStr(sk)))
	} else if (alTruthy(u) && (numberp(pat) || stringp(pat))) {
		return alCons(nil, alCat("Literal pattern on an unvalidated value (payload, element or generic field) is unmodeled: ", alStr(sk)))
	} else if alEq(pat, alSym("_")) {
		return alCons(true, []any{[]any{alCons(env, st)}, nil})
	} else if alTruthy(xanNameSymP(pat)) {
		vmap := xanGeVmap(genv)
		if (alHas(vmap, pat) && (alAt(alGet(vmap, pat), 2) == nil)) {
			if (!(pairp(sk) &&
				alEq(alHead(sk), alSym("data")) &&
				alEq(alHead(alTail(sk)), alAt(alGet(vmap, pat), 0)))) {
				return alCons(nil, alCat("ADT pattern '", alStr(pat), "' does not match scrutinee type ", alStr(sk)))
			} else {
				bc := xanVcFindBoundCtor(sv, st)
				if (!(bc == nil)) {
					if alEq(alHead(bc), pat) {
						return alCons(true, []any{[]any{alCons(env, st)}, nil})
					} else {
						return alCons(true, []any{nil, []any{st}})
					}
				} else {
					cr := xanStApp(st, alCat("ctor:", alStr(pat)), alCons(alSym("ctor"), pat), nil, sk)
					cid := alHead(cr)
					s1 := alTail(cr)
					mSt := xanStAddTeq(s1, sv, cid)
					fSt := xanStAddTne(s1, sv, cid)
					return xanLetOk(
						(mp(xanVcPruneStates([]any{mSt}, nil)))(fp(xanVcPruneStates([]any{fSt}, nil))),
						alCons(true, []any{xanVcTagEnv(env, mp, nil), fp}),
					)
				}
			}
		} else {
			return alCons(true, []any{[]any{alCons(alPut(env, pat, alCons(sv, sk0)), st)}, nil})
		}
	} else if alEq(pat, true) {
		if alEq(sk, alSym("bool")) {
			return xanLetOk(
				(mp(xanVcPruneStates([]any{xanStAddTeq(st, sv, xanStTrueId())}, nil)))(fp(xanVcPruneStates([]any{xanStAddTne(st, sv, xanStTrueId())}, nil))),
				alCons(true, []any{xanVcTagEnv(env, mp, nil), fp}),
			)
		} else if (alTruthy(isTop) && (!alTruthy(fromOr)) && pairp(sk) && alEq(alHead(sk), alSym("data"))) {
			return alCons(true, []any{[]any{alCons(env, st)}, nil})
		} else {
			return xanErrCat("Pattern 't' is not a valid wildcard for type ", alStr(sk))
		}
	} else if (pat == nil) {
		if alEq(sk, alSym("bool")) {
			return xanLetOk(
				(mp(xanVcPruneStates([]any{xanStAddTeq(st, sv, xanStFalseId())}, nil)))(fp(xanVcPruneStates([]any{xanStAddTne(st, sv, xanStFalseId())}, nil))),
				alCons(true, []any{xanVcTagEnv(env, mp, nil), fp}),
			)
		} else if alTruthy(xanListKindP(sk)) {
			lr := xanStVlen(st, sv)
			lid := alHead(lr)
			s1 := alTail(lr)
			return xanLetOk(
				(mp(xanVcPruneStates([]any{xanStAddEqInt(s1, xanLinVar(lid))}, nil)))(fp(xanVcPruneStates([]any{xanStAddLe(s1, xanLinAdd(xanLinVarC(lid, -1), xanLinConst(1)))}, nil))),
				alCons(true, []any{xanVcTagEnv(env, mp, nil), fp}),
			)
		} else {
			return xanErrCat("Pattern 'nil' does not match type ", alStr(sk))
		}
	} else if numberp(pat) {
		if (!alTruthy(xanIntKP(sk))) {
			return alCons(nil, alCat("Integer pattern ", alStr(pat), " does not match type ", alStr(sk)))
		} else {
			mSt := xanStAddEqInt(st, xanLinAdd(xanLinVar(sv), xanLinConst((0 - pat))))
			f1 := xanStAddLe(st, xanLinAdd(xanLinVar(sv), xanLinConst((1 + (0 - pat)))))
			f2 := xanStAddLe(st, xanLinAdd(xanLinVarC(sv, -1), xanLinConst((pat + 1))))
			return xanLetOk(
				(mp(xanVcPruneStates([]any{mSt}, nil)))(fp(xanVcPruneStates([]any{f1, f2}, nil))),
				alCons(true, []any{xanVcTagEnv(env, mp, nil), fp}),
			)
		}
	} else if stringp(pat) {
		if (!(alEq(sk, alSym("str")))) {
			return xanErrCat("String pattern does not match type ", alStr(sk))
		} else {
			lr := xanStLit(st, pat, alSym("str"))
			lid := alHead(lr)
			s1 := alTail(lr)
			return xanLetOk(
				(mp(xanVcPruneStates([]any{xanStAddTeq(s1, sv, lid)}, nil)))(fp(xanVcPruneStates([]any{xanStAddTne(s1, sv, lid)}, nil))),
				alCons(true, []any{xanVcTagEnv(env, mp, nil), fp}),
			)
		}
	} else if (pairp(pat) && alTruthy(xanProperListP(pat)) && symbolp(alHead(pat))) {
		hd := alHead(pat)
		if alEq(hd, alSym("or")) {
			return xanVcMatchOrAlts(alTail(pat), sv, sk0, env, []any{st}, genv, trustInv, nil)
		} else if alHas(xanGeVmap(genv), hd) {
			return xanVcMatchAdtCtor(hd, alTail(pat), sv, sk, env, st, genv, trustInv)
		} else {
			return xanErrCat("Unsupported match pattern: ", alStr(hd))
		}
	} else {
		return alCons(nil, "Unsupported match pattern")
	}
}

// Match an ADT constructor pattern `(hd pats...)` against scrutinee `(sv, sk)`, assuming declared and instantiated
// field invariants on non-wildcard binders whenever `trust-inv` holds and `sv` was not passed unvalidated.
func xanVcMatchAdtCtor(hd any, pats any, sv any, sk any, env any, st any, genv any, trustInv any) any {
	vrec := alGet(xanGeVmap(genv), hd)
	dname := alAt(vrec, 0)
	fspecs := alAt(vrec, 2)
	if (!(pairp(sk) && alEq(alHead(sk), alSym("data")) && alEq(alHead(alTail(sk)), dname))) {
		return alCons(nil, alCat("ADT pattern '", alStr(hd), "' does not match scrutinee type ", alStr(sk)))
	} else {
		drec := alGet(xanGeDmap(genv), dname)
		tpBind := xanBindTparams(alAt(drec, 0), alTail(alTail(sk)), map[any]any{})
		fksR := xanVcFieldKinds(fspecs, xanGeSmap(genv), xanGeDmap(genv), tpBind, nil)
		if (alHead(fksR) == nil) {
			return xanErrCat("Could not resolve ADT field types for ", alStr(hd))
		} else {
			fks := alTail(fksR)
			bc := xanVcFindBoundCtor(sv, st)
			effTrust := alAnd(trustInv, func() any { return (!(alTruthy(xanT12EvUtdArgP(sv, st)))) })
			if (!(bc == nil)) {
				if alEq(alHead(bc), hd) {
					return xanLetOk(
						(msts(func() any { if alTruthy(effTrust) { return xanT12MatchFieldInvs(pats, fspecs, tpBind, alTail(bc), fks, []any{st}, genv) }; return alCons(true, []any{st}) }()))(),
						xanVcMatchSubpats(pats, alTail(bc), fks, xanVcTagEnv(env, msts, nil), nil, genv, effTrust),
					)
				} else {
					return alCons(true, []any{nil, []any{st}})
				}
			} else {
				ar := xanVcAllocAdtFields(pats, fks, st, nil)
				fids := alHead(ar)
				s1 := alTail(ar)
				cr := xanStApp(s1, alCat("ctor:", alStr(hd)), alCons(alSym("ctor"), hd), fids, sk)
				cid := alHead(cr)
				s2 := alTail(cr)
				srSv := xanStSizeof(s2, sv)
				s3 := xanVcAddAdtSizeofEq(alHead(srSv), fids, fks, alTail(srSv))
				mSt := xanStAddTeq(s3, sv, cid)
				fSt := xanStAddTne(s2, sv, cid)
				return xanLetOk(
					(mp(xanVcPruneStates([]any{mSt}, nil)))(
						fp(xanVcPruneStates([]any{fSt}, nil)),
						msts(func() any { if alTruthy(effTrust) { return xanT12MatchFieldInvs(pats, fspecs, tpBind, fids, fks, mp, genv) }; return alCons(true, mp) }()),
					),
					xanVcMatchSubpats(pats, fids, fks, xanVcTagEnv(env, msts, nil), fp, genv, effTrust),
				)
			}
		}
	}
}

// Pair a symbolic environment with every state in a list.
func xanVcTagEnv(env any, sts any, acc any) any {
	if (sts == nil) {
		return reverse(acc)
	} else {
		return xanVcTagEnv(env, alTail(sts), alCons(alCons(env, alHead(sts)), acc))
	}
}

// Resolve formal struct/ADT field type specs into concrete semantic kinds under a type-parameter binding map.
func xanVcFieldKinds(fspecs any, smap any, dmap any, tpBind any, acc any) any {
	if (fspecs == nil) {
		return alCons(true, reverse(acc))
	} else {
		k := xanTypeKind(alTail(alHead(fspecs)), smap, dmap, tpBind)
		if (k == nil) {
			return alCons(nil, nil)
		} else {
			return xanVcFieldKinds(alTail(fspecs), smap, dmap, tpBind, alCons(k, acc))
		}
	}
}

// Allocate fresh symbolic variables for unpacked ADT constructor fields. No range is assumed: payloads are never
// checked by `match` (a forged or generic payload may be a BigInt, float or any other value).
func xanVcAllocAdtFields(pats any, fks any, st any, acc any) any {
	if (fks == nil) {
		return alCons(reverse(acc), st)
	} else {
		fk := alHead(fks)
		ar := xanStAllocFresh(st, []any{alSym("var"), "__adt_f", xanT12TermKindView(fk)})
		return xanVcAllocAdtFields(alTail(pats), alTail(fks), alTail(ar), alCons(alHead(ar), acc))
	}
}

// Constrain sizeof(ctor) = 1 + sum(sizeof(adt_field_i)) to enable structural termination proofs.
func xanVcAddAdtSizeofEq(svSz any, fids any, fks any, st any) any {
	r := xanVcSumAdtSizes(fids, fks, st, xanLinConst(1))
	return xanStAddEqInt(alTail(r), xanLinSub(xanLinVar(svSz), alHead(r)))
}

// Sum the structural sizeof terms of all ADT-typed fields of a constructor.
func xanVcSumAdtSizes(fids any, fks any, st any, linAcc any) any {
	if (fids == nil) {
		return alCons(linAcc, st)
	} else {
		k := alHead(fks)
		if (pairp(k) && alEq(alHead(k), alSym("data"))) {
			sr := xanStSizeof(st, alHead(fids))
			return xanVcSumAdtSizes(
				alTail(fids),
				alTail(fks),
				alTail(sr),
				xanLinAdd(linAcc, xanLinVar(alHead(sr))),
			)
		} else {
			return xanVcSumAdtSizes(alTail(fids), alTail(fks), st, linAcc)
		}
	}
}

// Match constructor sub-patterns left-to-right against unpacked field IDs, collecting matched and fallthrough states.
func xanVcMatchSubpats(pats any, fids any, fks any, ests any, fsts any, genv any, trustInv any) any {
	if ((pats == nil) || (ests == nil)) {
		return alCons(true, []any{ests, fsts})
	} else {
		return xanLetOk(
			(r(xanVcMatchSubpatOne(alHead(pats), alHead(fids), alHead(fks), ests, genv, trustInv, nil, fsts)))(),
			xanVcMatchSubpats(
				alTail(pats),
				alTail(fids),
				alTail(fks),
				alAt(r, 0),
				alAt(r, 1),
				genv,
				trustInv,
			),
		)
	}
}

// Match one constructor field pattern, expanding nested ADT fields into disjoint variants when refutable.
// The field value is bound as unvalidated (utd): `match` never checks payload types.
func xanVcMatchSubpatOne(pat any, fid any, fk any, ests any, genv any, trustInv any, macc any, facc any) any {
	if (ests == nil) {
		return alCons(true, []any{reverse(macc), facc})
	} else {
		es := alHead(ests)
		env1 := alHead(es)
		st1 := alTail(es)
		childTrust := alAnd(trustInv, func() any { return (!(alTruthy(xanT12EvUtdArgP(fid, st1)))) })
		st1_2 := func() any { if alTruthy(childTrust) { return xanStAddEvFact(st1, alSym("inv-ok"), []any{fid}) }; return st1 }()
		needExp := (pairp(fk) &&
			alEq(alHead(fk), alSym("data")) &&
			(!(alTruthy(xanPatIrrefutableP(pat, xanGeVmap(genv))))))
		return xanLetOk(
			(er(func() any { if alTruthy(needExp) { return xanVcExpandAdtSts(fid, fk, []any{st1_2}, genv, nil) }; return alCons(true, []any{st1_2}) }()))(sr(xanVcMatchArmSts(pat, fid, xanUtdKind(fk), env1, er, genv, nil, childTrust, nil, nil))),
			xanVcMatchSubpatOne(
				pat,
				fid,
				fk,
				alTail(ests),
				genv,
				trustInv,
				xanRevAppend(alAt(sr, 0), macc),
				xanRevAppend(alAt(sr, 1), facc),
			),
		)
	}
}

// Evaluate (or ...) pattern alternatives sequentially, threading unmatched states to subsequent alternatives.
func xanVcMatchOrAlts(alts any, sv any, sk any, env any, remSts any, genv any, trustInv any, macc any) any {
	if ((alts == nil) || (remSts == nil)) {
		return alCons(true, []any{reverse(macc), remSts})
	} else {
		return xanLetOk(
			(r(xanVcMatchOrStep(alHead(alts), sv, sk, env, remSts, genv, trustInv, nil, nil)))(),
			xanVcMatchOrAlts(
				alTail(alts),
				sv,
				sk,
				env,
				alAt(r, 1),
				genv,
				trustInv,
				xanRevAppend(alAt(r, 0), macc),
			),
		)
	}
}

// Match one (or ...) alternative pattern across all remaining unmatched states.
func xanVcMatchOrStep(pat any, sv any, sk any, env any, sts any, genv any, trustInv any, macc any, facc any) any {
	if (sts == nil) {
		return alCons(true, []any{reverse(macc), reverse(facc)})
	} else {
		return xanLetOk(
			(r(xanVcMatchPat(pat, sv, sk, env, alHead(sts), genv, true, nil, trustInv)))(),
			xanVcMatchOrStep(
				pat,
				sv,
				sk,
				env,
				alTail(sts),
				genv,
				trustInv,
				xanRevAppend(alAt(r, 0), macc),
				xanRevAppend(alAt(r, 1), facc),
			),
		)
	}
}

// Expand a data-typed value sv into disjoint variant states so nested ADT matches close cleanly!
func xanVcExpandAdtVariants(vlist any, sv any, sk any, tpBind any, st any, genv any, acc any) any {
	if (vlist == nil) {
		return xanVcPruneStates(reverse(acc), nil)
	} else {
		v := alHead(vlist)
		vn := alHead(v)
		fspecs := alTail(v)
		fkr := xanVcFieldKinds(fspecs, xanGeSmap(genv), xanGeDmap(genv), tpBind, nil)
		if (alHead(fkr) == nil) {
			return xanErrCat("Could not resolve ADT variant field types for ", alStr(vn))
		} else {
			fks := alTail(fkr)
			ar := xanVcAllocAdtFields(fspecs, fks, st, nil)
			fids := alHead(ar)
			s1 := alTail(ar)
			cr := xanStApp(s1, alCat("ctor:", alStr(vn)), alCons(alSym("ctor"), vn), fids, sk)
			cid := alHead(cr)
			s2 := alTail(cr)
			srSv := xanStSizeof(s2, sv)
			s3 := xanVcAddAdtSizeofEq(alHead(srSv), fids, fks, alTail(srSv))
			s4 := xanStAddTeq(s3, sv, cid)
			return xanVcExpandAdtVariants(alTail(vlist), sv, sk, tpBind, st, genv, alCons(s4, acc))
		}
	}
}

// Expand every unexpanded ADT scrutinee state into disjoint variant cases before matching.
func xanVcExpandAdtSts(sv any, sk any, sts any, genv any, acc any) any {
	if (sts == nil) {
		return alCons(true, reverse(acc))
	} else {
		st := alHead(sts)
		if (pairp(sk) &&
			alEq(alHead(sk), alSym("data")) &&
			alHas(xanGeDmap(genv), alHead(alTail(sk))) &&
			(xanVcFindBoundCtor(sv, st) == nil)) {
			drec := alGet(xanGeDmap(genv), alHead(alTail(sk)))
			tpBind := xanBindTparams(alAt(drec, 0), alTail(alTail(sk)), map[any]any{})
			return xanLetOk(
				(er(xanVcExpandAdtVariants(alAt(drec, 1), sv, sk, tpBind, st, genv, nil)))(),
				xanVcExpandAdtSts(sv, sk, alTail(sts), genv, xanRevAppend(er, acc)),
			)
		} else {
			return xanVcExpandAdtSts(sv, sk, alTail(sts), genv, alCons(st, acc))
		}
	}
}

// Check if pattern `p` is a refutable ADT/struct constructor pattern (directly or inside `(or ...)`).
func xanPatIsCtorRefutP(p any, vmap any, smap any) any {
	if (symbolp(p) && (!(p == nil)) && alHas(vmap, p) && (alAt(alGet(vmap, p), 2) == nil)) {
		return true
	} else if (pairp(p) && alEq(alHead(p), alSym("or"))) {
		return xanPatsAnyCtorRefutP(alTail(p), vmap, smap)
	} else if (pairp(p) && symbolp(alHead(p)) && (alHas(vmap, alHead(p)) || alHas(smap, alHead(p)))) {
		return true
	} else {
		return nil
	}
}

// True iff any pattern in `ps` is a refutable ADT/struct constructor pattern.
func xanPatsAnyCtorRefutP(ps any, vmap any, smap any) any {
	if (!pairp(ps)) {
		return nil
	} else if alTruthy(xanPatIsCtorRefutP(alHead(ps), vmap, smap)) {
		return true
	} else {
		return xanPatsAnyCtorRefutP(alTail(ps), vmap, smap)
	}
}

// Pre-scan nested constructor sub-patterns inside `pat`, threading `marks` left-to-right across `(or ...)` alternatives.
func xanPrescanNestedPat(pat any, vmap any, smap any, marks any) any {
	if (pairp(pat) && symbolp(alHead(pat)) && (alHas(vmap, alHead(pat)) || alHas(smap, alHead(pat)))) {
		return xanPrescanCtorArgs(alStr(alHead(pat)), alTail(pat), 0, vmap, smap, marks)
	} else {
		return alCons(true, marks)
	}
}

// Pre-scan one constructor argument at key `k = "ctor:idx"`, walking nested `(or ...)` alternatives sequentially.
func xanPrescanCtorArg(k any, a any, vmap any, smap any, marks any) any {
	if (pairp(a) && alEq(alHead(a), alSym("or"))) {
		return xanPrescanArgOr(k, alTail(a), vmap, smap, marks)
	} else if (alHas(marks, k) && alTruthy(xanPatWildLikeP(a, vmap))) {
		return alCons(nil, "Nested catch-all sub-pattern on an unvalidated ADT/struct payload is unmodeled; match every constructor explicitly")
	} else {
		return xanLetOk(
			(m1(xanPrescanNestedPat(a, vmap, smap, marks)))(),
			alCons(true, func() any { if alTruthy(xanPatIsCtorRefutP(a, vmap, smap)) { return alPut(m1, k, true) }; return m1 }()),
		)
	}
}

// Walk alternatives of a nested `(or ...)` inside a constructor argument, updating `marks` after each alternative.
func xanPrescanArgOr(k any, alts any, vmap any, smap any, marks any) any {
	if (!pairp(alts)) {
		return alCons(true, marks)
	} else {
		return xanLetOk(
			(m1(xanPrescanCtorArg(k, alHead(alts), vmap, smap, marks)))(),
			xanPrescanArgOr(k, alTail(alts), vmap, smap, m1),
		)
	}
}

// Walk constructor sub-patterns `args` from left to right, rejecting marked catch-alls and updating `marks`.
func xanPrescanCtorArgs(cname any, args any, idx any, vmap any, smap any, marks any) any {
	if (!pairp(args)) {
		return alCons(true, marks)
	} else {
		k := alCat(cname, alCat(":", alStr(idx)))
		return xanLetOk(
			(m1(xanPrescanCtorArg(k, alHead(args), vmap, smap, marks)))(),
			xanPrescanCtorArgs(cname, alTail(args), alWrap((idx + 1)), vmap, smap, m1),
		)
	}
}

// Pre-scan one top-level clause pattern, threading `marks` sequentially across top-level `(or ...)` alternatives.
func xanPrescanTopPat(pat any, sk any, utdAdtP any, vmap any, smap any, marks any) any {
	if (pairp(pat) && alEq(alHead(pat), alSym("or"))) {
		return xanPrescanTopOr(alTail(pat), sk, utdAdtP, vmap, smap, marks)
	} else if (alTruthy(utdAdtP) && alTruthy(xanPatWildLikeP(pat, vmap))) {
		return alCons(nil, alCat("Catch-all match arm on an unvalidated ADT/struct value (payload, element or generic field) is unmodeled; match every constructor explicitly: ", alStr(sk)))
	} else if ((alLen(marks) > 0) && alTruthy(xanPatWildLikeP(pat, vmap))) {
		return alCons(nil, "Catch-all match arm after a nested ADT/struct payload pattern is unmodeled (forged payload fallthrough); match every constructor explicitly")
	} else {
		return xanPrescanNestedPat(pat, vmap, smap, marks)
	}
}

// Walk top-level `(or ...)` alternatives sequentially so later catch-alls after refutable patterns fail closed.
func xanPrescanTopOr(alts any, sk any, utdAdtP any, vmap any, smap any, marks any) any {
	if (!pairp(alts)) {
		return alCons(true, marks)
	} else {
		return xanLetOk(
			(m1(xanPrescanTopPat(alHead(alts), sk, utdAdtP, vmap, smap, marks)))(),
			xanPrescanTopOr(alTail(alts), sk, utdAdtP, vmap, smap, m1),
		)
	}
}

// Pre-scan ALL clauses of a match before state-reduction short-circuiting so V-05 rejects:
// (1) any catch-all arm on an unvalidated ADT/struct scrutinee (even trailing after exhaustive constructors), and
// (2) any catch-all arm (outer, nested, or later inside an `(or ...)`) following a refutable nested ADT/struct pattern.
func xanVcPrescanMatchUtd(cls any, sk any, utdAdtP any, vmap any, smap any, marks any) any {
	if (cls == nil) {
		return alCons(true, nil)
	} else {
		sr := xanSplitMatchClause(alHead(cls))
		if (alAt(sr, 0) == nil) {
			return alCons(nil, "Malformed match clause")
		} else {
			return xanLetOk(
				(marks2(xanPrescanTopPat(alAt(sr, 1), sk, utdAdtP, vmap, smap, marks)))(),
				xanVcPrescanMatchUtd(alTail(cls), sk, utdAdtP, vmap, smap, marks2),
			)
		}
	}
}

// Match arm dispatcher across all clauses (pre-scans all arms for V-05 soundness, then expands ADT scrutinee!)
func xanVcEvalMatchClauses(cls any, sv any, sk any, env any, sts any, covAdts any, genv any, expK any, accBrs any) any {
	bk := xanStripUtd(sk)
	utdAdtP := alAnd(
		xanUtdP(sk),
		func() any {
			return (pairp(bk) && (alEq(alHead(bk), alSym("data")) || alEq(alHead(bk), alSym("struct"))))
		},
	)
	isAdt := (pairp(bk) && alEq(alHead(bk), alSym("data")))
	return xanLetOk(
		(_chk(xanVcPrescanMatchUtd(cls, bk, utdAdtP, xanGeVmap(genv), xanGeSmap(genv), map[any]any{})))(
			ests(
				func() any {
					if (alTruthy(isAdt) &&
						(!(alTruthy(xanEvCtorTermP(sv, alHead(sts))) && alTruthy(xanEvPatsFlatP(cls, xanGeVmap(genv)))))) {
						return xanStEventList(sts, xanEvMatchKind(cls, xanGeVmap(genv), alHead(sts)), []any{sv}, nil)
					} else {
						return alCons(true, sts)
					}
				}(),
			),
		),
		xanLetOk(
			(er(func() any { if alTruthy(isAdt) { return xanVcExpandAdtSts(sv, bk, ests, genv, nil) }; return alCons(true, ests) }()))(),
			xanVcEvalMatchClausesLoop(cls, sv, sk, env, er, covAdts, genv, expK, accBrs),
		),
	)
}

// Record or justify one trap event on every state of a list.
func xanStEventList(sts any, kind any, tids any, acc any) any {
	if (sts == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xanLetOk(
			(s1(xanStEvent(alHead(sts), kind, tids)))(),
			xanStEventList(alTail(sts), kind, tids, alCons(s1, acc)),
		)
	}
}

// Canonical arity-check shape of a match pattern: binders become `_` (they never trap), constructor heads and
// literals stay, so matches differing only in binder names share one trap-event kind.
func xanEvPatShape(pat any, vmap any) any {
	if alTruthy(xanNameSymP(pat)) {
		if (alHas(vmap, pat) && (alAt(alGet(vmap, pat), 2) == nil)) {
			return pat
		} else {
			return alSym("_")
		}
	} else if (pairp(pat) && alTruthy(xanProperListP(pat)) && (!(alEq(alHead(pat), alSym("quote"))))) {
		return alCons(alHead(pat), xanListMap(
			func(p any) any {
				return xanEvPatShape(p, vmap)
			},
			alTail(pat),
		))
	} else {
		return pat
	}
}

// Is term sv an ADT constructor application built on this path (a freshly constructed, well-formed value)?
func xanEvCtorTermP(sv any, st any) any {
	d := alGet(alAt(st, 1), sv)
	return ((!(d == nil)) &&
		alEq(alAt(d, 0), alSym("app")) &&
		pairp(alAt(d, 1)) &&
		alEq(alHead(alAt(d, 1)), alSym("ctor")))
}

// Is a canonical pattern shape flat: a top-level constructor (or `_`) whose arguments are only `_` or literals, so
// matching it checks just the scrutinee's own tag/arity and never inspects a payload?
func xanEvPatFlatP(sh any, top any) any {
	if alEq(sh, alSym("_")) {
		return true
	} else if ((sh == nil) || alEq(sh, true) || numberp(sh) || stringp(sh)) {
		return true
	} else if symbolp(sh) {
		return top
	} else if (alTruthy(top) && pairp(sh) && alEq(alHead(sh), alSym("or"))) {
		return xanListAllP(
			func(x any) any {
				return xanEvPatFlatP(x, true)
			},
			alTail(sh),
		)
	} else if (alTruthy(top) && pairp(sh) && symbolp(alHead(sh)) && (!(alEq(alHead(sh), alSym("quote"))))) {
		return xanListAllP(
			func(x any) any {
				return xanEvPatFlatP(x, nil)
			},
			alTail(sh),
		)
	} else {
		return nil
	}
}

// Are all clause patterns flat (see xan-ev-pat-flat-p)?
func xanEvPatsFlatP(cls any, vmap any) any {
	return xanListAllP(
		func(cl any) any {
			return xanEvPatFlatP(xanEvPatShape(alAt(xanSplitMatchClause(cl), 1), vmap), true)
		},
		cls,
	)
}

// Trap-event kind of an ADT match: the clause pattern shapes; a `:when` guard decides which later arm runs its checks,
// so a guarded match gets a site-unique kind that no other evaluation can justify (fail closed).
func xanEvMatchKind(cls any, vmap any, st any) any {
	if alTruthy(xanListAnyP(
		func(cl any) any {
			return alAt(xanSplitMatchClause(cl), 2)
		},
		cls,
	)) {
		return alCons(alSym("match-guarded"), alAt(st, 0))
	} else {
		return alCons(alSym("match"), formatSexp(
			xanListMap(
				func(cl any) any {
					return xanEvPatShape(alAt(xanSplitMatchClause(cl), 1), vmap)
				},
				cls,
			),
		))
	}
}

// Retype a matched-ADT branch returning a known constructor `vn` from `(data D s1..sn)` to `exp-k = (data D t1..tn)`
// when `vn`'s instantiated field kinds are identical under both parameter lists (e.g. `(Err e)` / `(None)` short-circuit).
func xanVcRetypeCtorBrs(brs any, expK any, genv any, acc any) any {
	if (brs == nil) {
		return reverse(acc)
	} else {
		b := alHead(brs)
		rid := alAt(b, 0)
		rk := alAt(b, 1)
		st := alAt(b, 2)
		bk := xanStripUtd(rk)
		ek := xanStripUtd(expK)
		b2 := func() any {
			if (pairp(bk) &&
				alEq(alHead(bk), alSym("data")) &&
				pairp(ek) &&
				alEq(alHead(ek), alSym("data")) &&
				alEq(alHead(alTail(bk)), alHead(alTail(ek))) &&
				(!(alEqual(bk, ek)))) {
				ci := xanVcFindBoundCtor(rid, st)
				if (ci == nil) {
					return b
				} else {
					vn := alHead(ci)
					drec := alGet(xanGeDmap(genv), alHead(alTail(bk)))
					vrec := func() any { if (drec == nil) { return nil }; return assoc(vn, alAt(drec, 1)) }()
					if (vrec == nil) {
						return b
					} else {
						fspecs := alTail(vrec)
						tpB := xanBindTparams(alAt(drec, 0), alTail(alTail(bk)), map[any]any{})
						tpE := xanBindTparams(alAt(drec, 0), alTail(alTail(ek)), map[any]any{})
						fkb := xanVcFieldKinds(fspecs, xanGeSmap(genv), xanGeDmap(genv), tpB, nil)
						fke := xanVcFieldKinds(fspecs, xanGeSmap(genv), xanGeDmap(genv), tpE, nil)
						if (alTruthy(alHead(fkb)) &&
							alTruthy(alHead(fke)) &&
							alEqual(alTail(fkb), alTail(fke)) &&
							alEqual(xanT12FieldRefs(fspecs, tpB, nil), xanT12FieldRefs(fspecs, tpE, nil))) {
							return []any{rid, func() any { if alTruthy(xanUtdP(rk)) { return xanUtdKind(ek) }; return ek }(), st}
						} else {
							return b
						}
					}
				}
			} else {
				return b
			}
		}()
		return xanVcRetypeCtorBrs(alTail(brs), expK, genv, alCons(b2, acc))
	}
}

// Walk match clauses, evaluating :when guards and bodies on matched states and failing on reachable fallthrough.
func xanVcEvalMatchClausesLoop(cls any, sv any, sk any, env any, sts any, covAdts any, genv any, expK any, accBrs any) any {
	if (sts == nil) {
		return alCons(true, reverse(accBrs))
	} else if (cls == nil) {
		return alCons(nil, "Match error: reachable non-exhaustive fallthrough in verified function")
	} else {
		sr := xanSplitMatchClause(alHead(cls))
		if (alAt(sr, 0) == nil) {
			return alCons(nil, "Malformed match clause")
		} else {
			pat := alAt(sr, 1)
			hasg := alAt(sr, 2)
			guard := alAt(sr, 3)
			body := alAt(sr, 4)
			return xanLetOk(
				(mr(xanVcMatchArmSts(pat, sv, sk, env, sts, genv, true, (!alTruthy(xanUtdP(sk))), nil, nil)))(),
				func() any {
					mEsts := alAt(mr, 0)
					fSts := alAt(mr, 1)
					return xanLetOk(
						(gr(xanT18aGuardEsts(hasg, guard, mEsts, env, genv)))(),
						func() any {
							runEsts := alHead(gr)
							gfailSts := alTail(gr)
							return xanLetOk(
								(br0(xanVcEvalOverEsts(body, runEsts, genv, expK, nil)))(),
								func() any {
									br := func() any { if (expK == nil) { return br0 }; return xanVcRetypeCtorBrs(br0, expK, genv, nil) }()
									nextSts := xanAppendFast(fSts, gfailSts)
									cv := func() any { if alTruthy(hasg) { return nil }; return xanPatTopCtorCovered(pat, xanGeVmap(genv)) }()
									ncov := func() any { if (cv == nil) { return covAdts }; return alPut(covAdts, cv, true) }()
									return xanVcEvalMatchClausesLoop(
										alTail(cls),
										sv,
										sk,
										env,
										nextSts,
										ncov,
										genv,
										expK,
										xanRevAppend(br, accBrs),
									)
								}(),
							)
						}(),
					)
				}(),
			)
		}
	}
}

// Match a single clause's top-level pattern against every currently surviving fallthrough state.
func xanVcMatchArmSts(pat any, sv any, sk any, env any, sts any, genv any, isTop any, trustInv any, macc any, facc any) any {
	if (sts == nil) {
		return alCons(true, []any{reverse(macc), reverse(facc)})
	} else {
		return xanLetOk(
			(r(xanVcMatchPat(pat, sv, sk, env, alHead(sts), genv, nil, isTop, trustInv)))(),
			xanVcMatchArmSts(
				pat,
				sv,
				sk,
				env,
				alTail(sts),
				genv,
				isTop,
				trustInv,
				xanRevAppend(alAt(r, 0), macc),
				xanRevAppend(alAt(r, 1), facc),
			),
		)
	}
}

// Split pattern-matched (env . state) pairs across a :when guard into guard-true and guard-false paths.
func xanVcEvalGuardEsts(guard any, ests any, genv any, tacc any, facc any) any {
	if (ests == nil) {
		return alCons(true, alCons(reverse(tacc), reverse(facc)))
	} else {
		es := alHead(ests)
		env1 := alHead(es)
		st1 := alTail(es)
		return xanLetOk(
			(r(xanVcEvalCond(guard, env1, st1, genv)))(),
			xanVcEvalGuardEsts(
				guard,
				alTail(ests),
				genv,
				xanRevAppend(xanVcTagEnv(env1, alHead(r), nil), tacc),
				xanRevAppend(alTail(r), facc),
			),
		)
	}
}

// Termination & Decreases Measure Verification on Self-Recursive Calls
func xanVcEvalMeasureExpr(mexpr any, env any, st any, genv any) any {
	return xanLetOk(
		(er(xanVcEval(mexpr, env, st, genv, nil)))(),
		func() any {
			if (!(xanProperListLen(er) == 1)) {
				return alCons(nil, "decreases measure must be deterministic (single branch)")
			} else {
				b := alHead(er)
				id := alAt(b, 0)
				k := alAt(b, 1)
				s1 := alAt(b, 2)
				if alTruthy(xanIntKP(k)) {
					return alCons(true, alCons(id, s1))
				} else if (alEq(k, alSym("i64vec")) ||
					alEq(k, alSym("i32vec")) ||
					alEq(k, alSym("u8vec")) ||
					alEq(k, alSym("f32vec")) ||
					alTruthy(xanListKindP(k))) {
					lr := xanStVlen(s1, id)
					return alCons(true, alCons(alHead(lr), alTail(lr)))
				} else if (pairp(k) && alEq(alHead(k), alSym("data"))) {
					sr := xanStSizeof(s1, id)
					return alCons(true, alCons(alHead(sr), alTail(sr)))
				} else {
					return alCons(nil, alCat("Unsupported decreases measure type: ", alStr(k)))
				}
			}
		}(),
	)
}

