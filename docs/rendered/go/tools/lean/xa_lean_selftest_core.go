// [Alien pure view (go) | 83 fns, 0 structs | 39 effectful]
// effects: spawn=1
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
func alInt(x any) int64 {
	switch v := x.(type) {
	case int64:
		return v
	case int:
		return int64(v)
	case float64:
		return int64(v)
	case string:
		var n int64
		neg := false
		i := 0
		if i < len(v) && v[i] == '-' { neg = true; i++ }
		for ; i < len(v) && v[i] >= '0' && v[i] <= '9'; i++ { n = n*10 + int64(v[i]-'0') }
		if neg { return -n }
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
func alValues(xs ...any) []any { return xs }

// Returns a precomputed Lean kernel result from the parallel pool map, or runs Lean serially with optional precompiled prelude.
// !caps: !exec
func xalStGetLeanRes(leanBin any, tmpDir any, resMap any, key any, path any, usePre any) any {
	if (resMap == nil) {
		return xalStRunLeanOpts(leanBin, tmpDir, path, 1, usePre, nil)
	} else {
		return alMapGetOr(resMap, key, []any{-1, "", alCat("missing Lean worker result for ", key)})
	}
}

// Actor worker loop executing queued Lean kernel verification jobs under `xa-try` and replying to the pool coordinator.
// !caps: (!actors !exec !try)
func xalStLeanWorker(parent any, leanBin any, tmpDir any, threads any, usePre any) any {
	cont := func() any {
		__xar_msg := alRecv() // recv-match
		if (__xar_msg == nil) {
			return nil
		}
		job := __xar_msg
		_ = job
		key := alHead(job)
		path := alHead(alTail(job))
		obj := func() any { if pairp(alTail(alTail(job))) { return nth(2, job) }; return nil }()
		tr := xaTry(
			func() any {
				return xalStRunLeanOpts(leanBin, tmpDir, path, threads, usePre, obj)
			},
		)
		ex := func() any { if (vecp(tr) && alEq(alAt(tr, 0), alSym("ok"))) { return alAt(tr, 1) }; return []any{-1, "", alCat("lean worker exception: ", alStr(alAt(tr, 1)))} }()
		send(parent, []any{self(), key, ex})
		return true
	}()
	if alTruthy(cont) {
		return xalStLeanWorker(parent, leanBin, tmpDir, threads, usePre)
	} else {
		return nil
	}
}

// Spawns and monitors a fixed pool of Lean kernel worker actors for parallel `--self-test` execution.
// !caps: (!actors !exec !try)
func xalStSpawnLeanWorkers(parent any, leanBin any, tmpDir any, threads any, usePre any, n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		pid := spawn(xalStLeanWorker, []any{parent, leanBin, tmpDir, threads, usePre})
		monitor(pid)
		return xalStSpawnLeanWorkers(
			parent,
			leanBin,
			tmpDir,
			threads,
			usePre,
			alWrap((n - 1)),
			alCons(pid, acc),
		)
	}
}

// Deals the initial wave of Lean self-test jobs to worker actors, shutting down excess idle workers.
// !caps: !actors
func xalStDispatchInit(pids any, jobs any, pending any, active any) any {
	if (pids == nil) {
		return alValues(jobs, pending, active)
	} else if (jobs == nil) {
		send(alHead(pids), nil)
		return xalStDispatchInit(alTail(pids), nil, pending, active)
	} else {
		wpid := alHead(pids)
		job := alHead(jobs)
		jkey := alHead(job)
		send(wpid, job)
		return xalStDispatchInit(alTail(pids), alTail(jobs), alWrap((pending + 1)), alPut(active, wpid, jkey))
	}
}

// Marks remaining queued jobs as failed if all worker actors crash before the queue drains.
func xalStFailQueued(remJobs any, reason any, resMap any) any {
	if (remJobs == nil) {
		return resMap
	} else {
		jkey := alHead(alHead(remJobs))
		return xalStFailQueued(
			alTail(remJobs),
			reason,
			alPut(resMap, jkey, []any{-1, "", alCat("lean worker crashed: ", alStr(reason))}),
		)
	}
}

// Builds the live-worker PID membership set used to filter monitor `down` notices in xal-st-pool-loop.
func xalStInitLive(pids any, m any) any {
	if (pids == nil) {
		return m
	} else {
		return xalStInitLive(alTail(pids), alPut(m, alHead(pids), true))
	}
}

// Coordinator loop collecting Lean worker results, dispatching queued jobs, and draining monitored actor `down` notices before exit.
// !caps: !actors
func xalStPoolLoop(remJobs any, pending any, alive any, resMap any, active any, live any) any {
	if ((pending <= 0) && (alive <= 0)) {
		return resMap
	} else {
		msg := recv()
		if (pairp(msg) && alEq(alHead(msg), alSym("down"))) {
			wpid := nth(1, msg)
			if (!(alHas(live, wpid))) {
				return xalStPoolLoop(remJobs, pending, alive, resMap, active, live)
			} else {
				reason := nth(2, msg)
				jkey := alGet(active, wpid)
				nlive := alDel(live, wpid)
				nalive := alWrap((alive - 1))
				if (jkey == nil) {
					return xalStPoolLoop(remJobs, pending, nalive, resMap, active, nlive)
				} else {
					nactive := func() any { if alHas(active, wpid) { return alDel(active, wpid) }; return active }()
					nrmap := alPut(resMap, jkey, []any{-1, "", alCat("lean worker crashed: ", alStr(reason))})
					npend := alWrap((pending - 1))
					if ((npend <= 0) && pairp(remJobs)) {
						return xalStPoolLoop(nil, 0, nalive, xalStFailQueued(remJobs, reason, nrmap), nactive, nlive)
					} else {
						return xalStPoolLoop(remJobs, npend, nalive, nrmap, nactive, nlive)
					}
				}
			}
		} else if (pairp(msg) && alHas(live, nth(0, msg))) {
			wpid := nth(0, msg)
			jkey := nth(1, msg)
			ex := nth(2, msg)
			nactive := func() any { if alHas(active, wpid) { return alDel(active, wpid) }; return active }()
			nrmap := alPut(resMap, jkey, ex)
			if (remJobs == nil) {
				send(wpid, nil)
				return xalStPoolLoop(nil, alWrap((pending - 1)), alive, nrmap, nactive, live)
			} else {
				njob := alHead(remJobs)
				njkey := alHead(njob)
				send(wpid, njob)
				return xalStPoolLoop(alTail(remJobs), pending, alive, nrmap, alPut(nactive, wpid, njkey), live)
			}
		} else {
			return xalStPoolLoop(remJobs, pending, alive, resMap, active, live)
		}
	}
}

// Runs a batch of Lean kernel check files in parallel across up to `max-jobs` monitored worker actors.
// !caps: (!actors !exec !try)
func xalStRunLeanPool(leanBin any, tmpDir any, jobs any, maxJobs any, threads any, usePre any) any {
	if (jobs == nil) {
		return map[any]any{}
	} else {
		nw := xalMin2(maxJobs, xalProperListLen(jobs))
		pids := xalStSpawnLeanWorkers(self(), leanBin, tmpDir, threads, usePre, nw, nil)
		live0 := xalStInitLive(pids, map[any]any{})
		rem, pend, active := xalStDispatchInit(pids, jobs, 0, map[any]any{})
		return xalStPoolLoop(rem, pend, nw, map[any]any{}, active, live0)
	}
}

// Gathers all `(key path)` Lean execution jobs from prepared self-test suites tagged `'run`.
func xalStCollectJobs(preps any, acc any) any {
	if (preps == nil) {
		return reverse(acc)
	} else {
		p := alHead(preps)
		if alEq(alAt(p, 0), alSym("run")) {
			return xalStCollectJobs(alTail(preps), xalRevAppend(alAt(p, 1), acc))
		} else {
			return xalStCollectJobs(alTail(preps), acc)
		}
	}
}

// Places handwritten kernel checks under the same arbitrary interpretation as the extracted program; a local
// coercion lets them write UTF-8 string literals `.str "abc"` for the byte lists the model carries.
// local
func xalStLeanModelScope(modName string) string {
	return alCat("\nset_option linter.unusedSectionVars false\n", "local instance : Coe String (List UInt8) := ⟨", modName, ".aUtf8⟩\n", "variable [", modName, ".AValModel]\n", "local macro \"model_decide\" : tactic =>\n", "  `(tactic| first | rfl | decide +kernel | (apply of_decide_eq_true; with_unfolding_all rfl))\n")
}

// Prepares the core live-kernel self-test covering maps, pure-Int companions, mutual recursion, and algebraic laws.
// !caps: !fs
func xalStPrepLive(leanBin any, tmpDir any, usePre any) any {
	if (leanBin == nil) {
		return []any{alSym("skip")}
	} else {
		src := alCat("(defun env-put (env k v) (if (symbolp k) (map-put env k v) env))\n", "(defun env-get (env k) (if (symbolp k) (map-get env k) nil))\n", "(defun poly-factored (a b c) (* a (+ b c)))\n", "(defun poly-expanded (a b c) (+ (* a b) (* a c)))\n", "(defun list-rev-acc (xs acc)\n", "  (if (null xs) acc (list-rev-acc (cdr xs) (cons (car xs) acc))))\n", "(defun list-rev (xs) (list-rev-acc xs nil))\n", "(defun even-p (n) (if (<= n 0) t (odd-p (- n 1))))\n", "(defun odd-p (n) (if (<= n 0) nil (even-p (- n 1))))\n", "(bidi-law mul-distrib (x y z) (* x (+ y z)) (+ (* x y) (* x z)))\n", "(law sub-add-cancel (x y) (- (+ x y) y) x)\n", "(law car-cons (a b) (car (cons a b)) a)\n", "(law cdr-cons (a b) (cdr (cons a b)) b)\n", "(law append-nil-l (xs) (append nil xs) xs)\n", "(law if-true (a b) (if t a b) a)\n")
		pres := xalParseLisp(src)
		if (alHead(pres) == nil) {
			return []any{alSym("done"), nil, alTail(pres)}
		} else {
			ok, leanCode, dcnt, lcnt := xalTranslateProgramOpts(alTail(pres), "SelfTest", usePre)
			if (ok == nil) {
				return []any{alSym("done"), nil, leanCode}
			} else {
				lpath := alCat(tmpDir, "/live.lean")
				extraChecks := alCat("\n-- Live kernel theorem checks on extracted defs\n", "theorem st_poly_eq (a b c : Int) : SelfTest.poly_expanded_int a b c = SelfTest.poly_factored_int a b c := by\n", "  simp [SelfTest.poly_expanded_int, SelfTest.poly_factored_int, Int.mul_add]\n", "theorem st_env_same (env v : SelfTest.AVal) (s : String) : SelfTest.env_get (SelfTest.env_put env (.sym s) v) (.sym s) = v := by\n", "  cases env <;> simp [SelfTest.env_get, SelfTest.env_put]\n", "theorem st_even_4 : SelfTest.even_p 10 (.int 4) = SelfTest.aTrue := by rfl\n", "theorem st_rev_123 : SelfTest.list_rev 10 (SelfTest.aList [.int 1, .int 2, .int 3]) = SelfTest.aList [.int 3, .int 2, .int 1] := by rfl\n", "#print axioms SelfTest.law_mul_distrib\n", "#print axioms SelfTest.law_sub_add_cancel\n", "#print axioms SelfTest.law_car_cons\n", "#print axioms st_poly_eq\n", "#print axioms st_env_same\n")
				fullLean := alCat(leanCode, xalStLeanModelScope("SelfTest"), extraChecks)
				noSorrySrc := (!(alTruthy(xalStrContainsP(fullLean, "sorry"))))
				writeFile(lpath, fullLean)
				return []any{alSym("run"), []any{[]any{"live", lpath}}, []any{lpath, dcnt, lcnt, noSorrySrc}}
			}
		}
	}
}

// Evaluates the Lean kernel output of the core live self-test and reports zero-sorry verification status.
// !caps: (!io !exec)
func xalStFinishLive(leanBin any, tmpDir any, prep any, resMap any, usePre any) any {
	tag := alAt(prep, 0)
	if alEq(tag, alSym("skip")) {
		return xalStSkip("live-lean4-kernel")
	} else if alEq(tag, alSym("done")) {
		return xalStReport("live-lean4-kernel", alAt(prep, 1), alAt(prep, 2))
	} else {
		st := alAt(prep, 2)
		lpath := alAt(st, 0)
		dcnt := alAt(st, 1)
		lcnt := alAt(st, 2)
		noSorrySrc := alAt(st, 3)
		ex := xalStGetLeanRes(leanBin, tmpDir, resMap, "live", lpath, usePre)
		rc := nth(0, ex)
		out := nth(1, ex)
		err := nth(2, ex)
		noSorryAx := xalStNoSorryAxP(out, err)
		pass := alAnd((rc == 0), func() any { return alAnd(noSorrySrc, func() any { return noSorryAx }) })
		return xalStReport(
			"live-lean4-kernel",
			pass,
			func() any { if alTruthy(pass) { return alCat("exit=0 sorry=0 defuns=", alStr(dcnt), " lean_lines=", alStr(lcnt), " bin=", leanBin) }; return alCat("rc=", alStr(rc), " err=", err, " out=", out) }(),
		)
	}
}

// Prepares the typed self-test covering structs, `fdiv`/`fmod`, fixnum wrapping, UTF-8 indexing, and map equality.
// !caps: !fs
func xalStPrepTyped(leanBin any, tmpDir any, usePre any) any {
	if (leanBin == nil) {
		return []any{alSym("skip")}
	} else {
		src := alCat("(defstruct tseg (a tfpt) (b tfpt))\n", "(defstruct tfpt (x f64) (y f64))\n", "(defstruct tpoint (x i64) (y i64))\n", "(defstruct tbox (val i64))\n", "(struct tpair (fst i64) (snd i64))\n", "(def nested-keys ()\n", "  (let* ((k (map 'a 1 'b 2)) (other (map 'b 2 'a 1))\n", "         (m (map k 7)) (updated (put m other 8)))\n", "    (list (get m other) (has m other) (len updated) (get updated k)\n", "          (len (del m other)) (length (member other (list k)))\n", "          (cdr (assoc other (list (cons k 7)))))))\n", "(defun tadd ((x i64) (y i64)) -> i64 (+ x y))\n", "(defun tdiv ((a i64) (b i64)) -> i64 (requires (not (= b 0))) (/ a b))\n", "(defun tmod ((a i64) (b i64)) -> i64 (requires (not (= b 0))) (mod a b))\n", "(defun safe-div ((a i64) (b i64)) -> i64 (if (= b 0) 0 (/ a b)))\n", "(defun tfxadd ((x i64) (y i64)) -> i64 (fx+ x y))\n", "(defun tplet (x) (let ((x 1) (y x)) (+ x y)))\n", "(defun tfpt-swap ((p tfpt)) -> tfpt (make-tfpt (tfpt-y p) (tfpt-x p)))\n", "(defun tclamp ((x i64) (lo i64) (hi i64)) -> i64 (if (< x lo) lo (if (> x hi) hi x)))\n", "(defun tin-range ((x i64) (lo i64) (hi i64)) -> bool (and (<= lo x) (<= x hi)))\n", "(defun-local tpt-sum ((p tpoint)) -> i64 (tadd (tpoint-x p) (tpoint-y p)))\n", "(def tpair-sum ((p tpair)) -> i64 (tadd (tpair-fst p) (tpair-snd p)))\n", "(def- short-demo (s xs)\n", "  (bind (a b) (values (len s) (byte s 0))\n", "    (let* ((m0 (map \"k\" a))\n", "           (m1 (put m0 \"b\" b))\n", "           (m2 (del m1 \"b\"))\n", "           (s1 (cat (sub s 0 2) (str (+ a (int 3))))))\n", "      (if (has m2 \"k\")\n", "        (list (get m2 \"k\") (at xs 0) (sym s1) (len (map)) (put xs 0 99))\n", "        nil))))\n")
		pres := xalParseLisp(src)
		if (alHead(pres) == nil) {
			return []any{alSym("done"), nil, alTail(pres)}
		} else {
			ok, leanCode, dcnt, lcnt := xalTranslateProgramOpts(alTail(pres), "TypedTest", usePre)
			if (ok == nil) {
				return []any{alSym("done"), nil, leanCode}
			} else {
				lpath := alCat(tmpDir, "/typed.lean")
				hasDoc := xalStrContainsP(leanCode, "/-- Alien type: (x : Int) -> (y : Int) -> Int -/")
				hasStruct := xalStrContainsP(leanCode, "structure Tpoint where")
				hasBox := xalStrContainsP(leanCode, "structure Tbox where")
				hasPair := xalStrContainsP(leanCode, "structure Tpair where")
				extraChecks := alCat("\n-- Typed native Lean 4 kernel checks\n", "example : TypedTest.Tpoint := { x := 3, y := 4 }\n", "example : TypedTest.Tbox := { val := 42 }\n", "example : TypedTest.Tpair := { fst := 1, snd := 2 }\n", "theorem st_tadd_comm (x y : Int) : TypedTest.tadd_typed x y = TypedTest.tadd_typed y x := by\n", "  simp [TypedTest.tadd_typed]; omega\n", "theorem st_tclamp_bounds (x lo hi : Int) (h : lo <= hi) :\n", "    lo <= TypedTest.tclamp_typed x lo hi ∧ TypedTest.tclamp_typed x lo hi <= hi := by\n", "  simp [TypedTest.tclamp_typed]; split <;> (try split) <;> omega\n", "theorem st_tin_range (x lo hi : Int) : TypedTest.tin_range_typed x lo hi = true <-> (lo <= x ∧ x <= hi) := by\n", "  simp [TypedTest.tin_range_typed]\n", "theorem st_tpoint_sum (a b : Int) (ha1 : -1152921504606846976 ≤ a) (ha2 : a ≤ 1152921504606846975) (hb1 : -1152921504606846976 ≤ b) (hb2 : b ≤ 1152921504606846975) (hs1 : -1152921504606846976 ≤ a + b) (hs2 : a + b ≤ 1152921504606846975) :\n", "    TypedTest.tpt_sum (TypedTest.make_tpoint (.int a) (.int b)) = .int (a + b) := by\n", "  have h1 : -9223372036854775808 ≤ a := by omega\n", "  have h2 : a ≤ 9223372036854775807 := by omega\n", "  have h3 : -9223372036854775808 ≤ b := by omega\n", "  have h4 : b ≤ 9223372036854775807 := by omega\n", "  simp [TypedTest.tpt_sum, TypedTest.tadd, ha1, ha2, hb1, hb2, hs1, hs2, h1, h2, h3, h4]\n", "theorem st_tpair_sum (a b : Int) (ha1 : -1152921504606846976 ≤ a) (ha2 : a ≤ 1152921504606846975) (hb1 : -1152921504606846976 ≤ b) (hb2 : b ≤ 1152921504606846975) (hs1 : -1152921504606846976 ≤ a + b) (hs2 : a + b ≤ 1152921504606846975) :\n", "    TypedTest.tpair_sum (TypedTest.make_tpair (.int a) (.int b)) = .int (a + b) := by\n", "  have h1 : -9223372036854775808 ≤ a := by omega\n", "  have h2 : a ≤ 9223372036854775807 := by omega\n", "  have h3 : -9223372036854775808 ≤ b := by omega\n", "  have h4 : b ≤ 9223372036854775807 := by omega\n", "  simp [TypedTest.tpair_sum, TypedTest.tadd, ha1, ha2, hb1, hb2, hs1, hs2, h1, h2, h3, h4]\n", "theorem st_short_demo :\n", "    TypedTest.short_demo (.str \"ABC\") (.vec [.int 7]) =\n", "      TypedTest.aList [.int 3, .int 7, .sym \"ab6\", .int 0, .vec [.int 99]] := by\n", "  model_decide\n", "theorem st_fdiv_neg : TypedTest.tdiv_typed 7 (-2) = -4 ∧ TypedTest.tmod_typed 7 (-2) = -1 := by model_decide\n", "theorem st_safe_div : TypedTest.safe_div_typed 7 (-2) = -4 ∧ TypedTest.safe_div_typed 7 0 = 0 := by model_decide\n", "theorem st_div0_err : TypedTest.aDiv (.int 7) (.int 0) = .err \"div0\" ∧ TypedTest.aMod (.int 7) (.int 0) = .err \"div0\" ∧ TypedTest.aFxDiv (.int 7) (.int 0) = .err \"div0\" ∧ TypedTest.aFxMod (.int 7) (.int 0) = .err \"div0\" := by model_decide\n", "theorem st_i64vec_disjoint : TypedTest.aI64VecP (.vec [.str \"a\"]) = .nil ∧ TypedTest.aVecP (TypedTest.aI64VecMake (.int 2) (.int 0)) = .nil ∧ TypedTest.aI64VecP (TypedTest.aI64VecMake (.int 2) (.int 0)) = TypedTest.aTrue := by model_decide\n", "theorem st_neg_idx_set : TypedTest.aVecSet (.vec [.int 1, .int 2]) (.int (-1)) (.int 9) = .vec [.int 1, .int 9] ∧ TypedTest.aI64VecRef (TypedTest.aI64VecSet (TypedTest.aI64VecMake (.int 3) (.int 1)) (.int (-1)) (.int 7)) (.int (-1)) = .int 7 := by model_decide\n", "theorem st_i64vec_sum_exact : TypedTest.aI64VecSum (TypedTest.aI64VecFromList (TypedTest.aList [.int 1152921504606846975, .int 1])) = .int 1152921504606846976 := by model_decide\n", "open TypedTest in\n", "theorem st_f32_int_single_round :\n", "    aValToF32Bits (.int 9007199791611904) = 1509949440 ∧\n", "    aValToF32Bits (.int (-9007199791611905)) = 3657433089 ∧\n", "    aPut (aF32VecMake (.int 1) (.int 0)) (.int 0) (.int 9007199791611905) = .f32vec [1509949441] := by model_decide\n", "theorem st_utf8_bytes : TypedTest.aLen (.str \"\\u00e9\") = .int 2 ∧ TypedTest.aCharCodeAt (.str \"\\u00e9\") (.int 0) = .int 195 ∧ TypedTest.aCharCodeAt (.str \"\\u00e9\") (.int 1) = .int 169 ∧ TypedTest.aCharCodeAt (.str \"\\u00e9\") (.int (-1)) = .int 169 ∧ TypedTest.aSubstring (.str \"\\u00e9a\") (.int 0) (.int 2) = .str \"\\u00e9\" := by model_decide\n", "theorem st_eq_heap_err : TypedTest.aEq (.pair (.int 1) (.int 2)) (.pair (.int 1) (.int 2)) = .err \"eq-heap\" ∧ TypedTest.aEq (.int 1152921504606846976) (.int 1152921504606846976) = .err \"eq-bigint\" ∧ TypedTest.aEqual (.pair (.int 1) (.int 2)) (.pair (.int 1) (.int 2)) = TypedTest.aTrue := by simp\n", "theorem st_map_eq_order : TypedTest.aEqual (TypedTest.aMapPut (TypedTest.aMapPut TypedTest.aMapEmpty (.sym \"a\") (.int 1)) (.sym \"b\") (.int 2)) (TypedTest.aMapPut (TypedTest.aMapPut TypedTest.aMapEmpty (.sym \"b\") (.int 2)) (.sym \"a\") (.int 1)) = TypedTest.aTrue := by simp\n", "open TypedTest in\n", "theorem st_extracted_nested_keys : nested_keys = aList [.int 7, aTrue, .int 1, .int 8, .int 0, .int 1, .int 7] := by simp [nested_keys]\n", "#print axioms st_extracted_nested_keys\n", "theorem st_fx_bigint_err : TypedTest.aFxAdd (.int 1152921504606846976) (.int 0) = .err \"not-fixnum\" ∧ TypedTest.aFxLt (.int 1152921504606846976) (.int 0) = .err \"not-fixnum\" := by model_decide\n", "theorem st_fx_wrap : TypedTest.tfxadd_typed 1152921504606846975 1 = -1152921504606846976 := by model_decide\n", "theorem st_plet_par : TypedTest.tplet_int 10 = 11 := by rfl\n", "theorem st_at_str_byte : TypedTest.aAt (.str \"ABC\") (.int 0) = .int 65 ∧ TypedTest.aAt (.str \"ABC\") (.int (-1)) = .int 67 := by model_decide\n", "theorem st_map_overwrite_len : TypedTest.aMapLen (TypedTest.aMapPut (TypedTest.aMapPut TypedTest.aMapEmpty (.str \"k\") (.int 1)) (.str \"k\") (.int 2)) = .int 1 := by model_decide\n", "#print axioms st_tadd_comm\n", "#print axioms st_tclamp_bounds\n", "#print axioms st_tpoint_sum\n", "#print axioms st_tpair_sum\n", "#print axioms st_short_demo\n", "#print axioms st_fdiv_neg\n", "#print axioms st_safe_div\n", "#print axioms st_div0_err\n", "#print axioms st_i64vec_disjoint\n", "#print axioms st_neg_idx_set\n", "#print axioms st_i64vec_sum_exact\n", "#print axioms st_f32_int_single_round\n", "#print axioms st_utf8_bytes\n", "#print axioms st_eq_heap_err\n", "#print axioms st_map_eq_order\n", "#print axioms st_fx_bigint_err\n", "#print axioms st_fx_wrap\n", "#print axioms st_plet_par\n", "#print axioms st_at_str_byte\n", "#print axioms st_map_overwrite_len\n")
				fullLean := alCat(leanCode, xalStLeanModelScope("TypedTest"), extraChecks)
				noSorrySrc := (!(alTruthy(xalStrContainsP(fullLean, "sorry"))))
				writeFile(lpath, fullLean)
				return []any{
					alSym("run"),
					[]any{[]any{"typed", lpath}},
					[]any{lpath, dcnt, lcnt, hasDoc, hasStruct, hasBox, hasPair, noSorrySrc},
				}
			}
		}
	}
}

// Verifies Lean kernel acceptance, emitted doc/structure signatures, and zero-sorry status for the typed suite.
// !caps: (!io !exec)
func xalStFinishTyped(leanBin any, tmpDir any, prep any, resMap any, usePre any) any {
	tag := alAt(prep, 0)
	if alEq(tag, alSym("skip")) {
		return xalStSkip("typed-lean4-kernel")
	} else if alEq(tag, alSym("done")) {
		return xalStReport("typed-lean4-kernel", alAt(prep, 1), alAt(prep, 2))
	} else {
		st := alAt(prep, 2)
		lpath := alAt(st, 0)
		dcnt := alAt(st, 1)
		lcnt := alAt(st, 2)
		hasDoc := alAt(st, 3)
		hasStruct := alAt(st, 4)
		hasBox := alAt(st, 5)
		hasPair := alAt(st, 6)
		noSorrySrc := alAt(st, 7)
		ex := xalStGetLeanRes(leanBin, tmpDir, resMap, "typed", lpath, usePre)
		rc := nth(0, ex)
		out := nth(1, ex)
		err := nth(2, ex)
		noSorryAx := xalStNoSorryAxP(out, err)
		pass := alAnd(
			(rc == 0),
			func() any {
				return alAnd(
					hasDoc,
					func() any {
						return alAnd(
							hasStruct,
							func() any {
								return alAnd(
									hasBox,
									func() any {
										return alAnd(hasPair, func() any { return alAnd(noSorrySrc, func() any { return noSorryAx }) })
									},
								)
							},
						)
					},
				)
			},
		)
		return xalStReport(
			"typed-lean4-kernel",
			pass,
			func() any { if alTruthy(pass) { return alCat("exit=0 sorry=0 typed_defuns=", alStr(dcnt), " lean_lines=", alStr(lcnt)) }; return alCat("rc=", alStr(rc), " has_doc=", func() any { if alTruthy(hasDoc) { return "t" }; return "nil" }(), " has_struct=", func() any { if alTruthy(hasStruct) { return "t" }; return "nil" }(), " has_box=", func() any { if alTruthy(hasBox) { return "t" }; return "nil" }(), " has_pair=", func() any { if alTruthy(hasPair) { return "t" }; return "nil" }(), " err=", err, " out=", out) }(),
		)
	}
}

// Prepares the contract auto-proof self-test covering 11 `requires`/`ensures` theorems over ints, lists, and `i64-vec`.
// !caps: !fs
func xalStPrepContracts(leanBin any, tmpDir any, usePre any) any {
	if (leanBin == nil) {
		return []any{alSym("skip")}
	} else {
		src := alCat("(def clamp ((x i64) (lo i64) (hi i64)) -> i64\n", "  (requires (<= lo hi))\n", "  (ensures (and (>= result lo) (<= result hi)))\n", "  (if (< x lo) lo (if (> x hi) hi x)))\n", "(def abs-val ((x i64)) -> i64\n", "  (ensures (>= result 0))\n", "  (if (< x 0) (- 0 x) x))\n", "(def max2 ((a i64) (b i64)) -> i64\n", "  (ensures (and (>= result a) (>= result b)))\n", "  (if (>= a b) a b))\n", "(def half-nonneg ((n i64)) -> i64\n", "  (requires (>= n 0))\n", "  (ensures (>= result 0))\n", "  (/ n 2))\n", "(def plet-contract ((x i64)) -> i64\n", "  (ensures (= result (let ((x 1) (y x)) (+ x y))))\n", "  (let ((x 1) (y x)) (+ x y)))\n", "(def sum-pos ((v i64-vec)) -> i64\n", "  (ensures (>= (i64-vec-len v) 0))\n", "  (i64-vec-sum v))\n", "(def make-len ((n i64)) -> i64\n", "  (requires (and (>= n 0) (<= n 33554432)))\n", "  (ensures (= result n))\n", "  (i64-vec-len (i64-vec-make n 7)))\n", "(def set-len ((v i64-vec) (i i64) (x i64)) -> i64\n", "  (requires (and (>= i 0) (< i (i64-vec-len v))))\n", "  (ensures (= result (i64-vec-len v)))\n", "  (i64-vec-len (i64-vec-set v i x)))\n", "(def ref-set-same ((v i64-vec) (x i64)) -> i64\n", "  (requires (> (i64-vec-len v) 0))\n", "  (ensures (= result x))\n", "  (i64-vec-ref (i64-vec-set v 0 x) 0))\n", "(def list-nonneg ((xs (list i64))) -> i64\n", "  (ensures (>= result 0))\n", "  (length xs))\n", "(def list-empty-len ((xs (list i64))) -> i64\n", "  (requires (null xs))\n", "  (ensures (= result 0))\n", "  (len xs))\n", "(def vec-smoke ((xs i64-vec) (_fv f64-vec)) -> i64\n", "  (+ (i64-vec-len xs) (i64-vec-sum xs)))\n", "(def vec-ops-smoke ()\n", "  (let* ((v0 (i64-vec-make 3 9223372036854775807))\n", "         (v1 (i64-vec-set v0 1 -9223372036854775808))\n", "         (v2 (i64-vec-from-list '(1 -9223372036854775808 9223372036854775807))))\n", "    (list (i64-vecp v1) (i64-vec-ref v1 1) (i64-vec-sum v2))))\n")
		pres := xalParseLisp(src)
		if (alHead(pres) == nil) {
			return []any{alSym("done"), nil, alTail(pres)}
		} else {
			ok, leanCode, dcnt, lcnt := xalTranslateProgramOpts(alTail(pres), "ContractsTest", usePre)
			if (ok == nil) {
				return []any{alSym("done"), nil, leanCode}
			} else {
				lpath := alCat(tmpDir, "/contracts.lean")
				hasClamp := xalStrContainsP(leanCode, "theorem clamp_spec")
				hasAbs := xalStrContainsP(leanCode, "theorem abs_val_spec")
				hasMax2 := xalStrContainsP(leanCode, "theorem max2_spec")
				hasHalf := xalStrContainsP(leanCode, "theorem half_nonneg_spec")
				hasPlet := xalStrContainsP(leanCode, "theorem plet_contract_spec")
				hasSumpos := xalStrContainsP(leanCode, "theorem sum_pos_spec")
				hasMakelen := xalStrContainsP(leanCode, "theorem make_len_spec")
				hasSetlen := xalStrContainsP(leanCode, "theorem set_len_spec")
				hasRefset := xalStrContainsP(leanCode, "theorem ref_set_same_spec")
				hasListnn := xalStrContainsP(leanCode, "theorem list_nonneg_spec")
				hasListemp := xalStrContainsP(leanCode, "theorem list_empty_len_spec")
				hasAxioms := xalStrContainsP(leanCode, "#print axioms clamp_spec")
				extraChecks := alCat("\n-- Contract auto-proof axiom verification\n", "#print axioms ContractsTest.clamp_spec\n", "#print axioms ContractsTest.abs_val_spec\n", "#print axioms ContractsTest.max2_spec\n", "#print axioms ContractsTest.half_nonneg_spec\n", "#print axioms ContractsTest.plet_contract_spec\n", "#print axioms ContractsTest.sum_pos_spec\n", "#print axioms ContractsTest.make_len_spec\n", "#print axioms ContractsTest.set_len_spec\n", "#print axioms ContractsTest.ref_set_same_spec\n", "#print axioms ContractsTest.list_nonneg_spec\n", "#print axioms ContractsTest.list_empty_len_spec\n", "theorem st_vec_smoke : ContractsTest.vec_smoke (ContractsTest.aI64VecFromList (ContractsTest.aList [.int 1, .int 2, .int 3])) (.f64vec []) = .int 9 := by rfl\n")
				fullLean := alCat(leanCode, xalStLeanModelScope("ContractsTest"), extraChecks)
				noSorrySrc := (!(alTruthy(xalStrContainsP(fullLean, "sorry"))))
				writeFile(lpath, fullLean)
				return []any{
					alSym("run"),
					[]any{[]any{"contracts", lpath}},
					[]any{
						lpath,
						dcnt,
						lcnt,
						hasClamp,
						hasAbs,
						hasMax2,
						hasHalf,
						hasPlet,
						hasSumpos,
						hasMakelen,
						hasSetlen,
						hasRefset,
						hasListnn,
						hasListemp,
						hasAxioms,
						noSorrySrc,
					},
				}
			}
		}
	}
}

// Verifies all 11 auto-proved `_spec` theorems pass Lean with zero `sorryAx` and zero warnings.
// !caps: (!io !exec)
func xalStFinishContracts(leanBin any, tmpDir any, prep any, resMap any, usePre any) any {
	tag := alAt(prep, 0)
	if alEq(tag, alSym("skip")) {
		return xalStSkip("contracts-lean4-auto-proof")
	} else if alEq(tag, alSym("done")) {
		return xalStReport("contracts-lean4-auto-proof", alAt(prep, 1), alAt(prep, 2))
	} else {
		st := alAt(prep, 2)
		lpath := alAt(st, 0)
		dcnt := alAt(st, 1)
		lcnt := alAt(st, 2)
		hasClamp := alAt(st, 3)
		hasAbs := alAt(st, 4)
		hasMax2 := alAt(st, 5)
		hasHalf := alAt(st, 6)
		hasPlet := alAt(st, 7)
		hasSumpos := alAt(st, 8)
		hasMakelen := alAt(st, 9)
		hasSetlen := alAt(st, 10)
		hasRefset := alAt(st, 11)
		hasListnn := alAt(st, 12)
		hasListemp := alAt(st, 13)
		hasAxioms := alAt(st, 14)
		noSorrySrc := alAt(st, 15)
		ex := xalStGetLeanRes(leanBin, tmpDir, resMap, "contracts", lpath, usePre)
		rc := nth(0, ex)
		out := nth(1, ex)
		err := nth(2, ex)
		noSorryAx := xalStNoSorryAxP(out, err)
		noWarn := xalStNoWarnP(out, err)
		pass := alAnd(
			(rc == 0),
			func() any {
				return alAnd(
					hasClamp,
					func() any {
						return alAnd(
							hasAbs,
							func() any {
								return alAnd(
									hasMax2,
									func() any {
										return alAnd(
											hasHalf,
											func() any {
												return alAnd(
													hasPlet,
													func() any {
														return alAnd(
															hasSumpos,
															func() any {
																return alAnd(
																	hasMakelen,
																	func() any {
																		return alAnd(
																			hasSetlen,
																			func() any {
																				return alAnd(
																					hasRefset,
																					func() any {
																						return alAnd(
																							hasListnn,
																							func() any {
																								return alAnd(
																									hasListemp,
																									func() any {
																										return alAnd(
																											hasAxioms,
																											func() any {
																												return alAnd(noSorrySrc, func() any { return alAnd(noSorryAx, func() any { return noWarn }) })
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
							},
						)
					},
				)
			},
		)
		return xalStReport(
			"contracts-lean4-auto-proof",
			pass,
			func() any { if alTruthy(pass) { return alCat("exit=0 sorry=0 theorems=11 defuns=", alStr(dcnt), " lean_lines=", alStr(lcnt)) }; return alCat("rc=", alStr(rc), " clamp=", func() any { if alTruthy(hasClamp) { return "t" }; return "nil" }(), " abs=", func() any { if alTruthy(hasAbs) { return "t" }; return "nil" }(), " max2=", func() any { if alTruthy(hasMax2) { return "t" }; return "nil" }(), " half=", func() any { if alTruthy(hasHalf) { return "t" }; return "nil" }(), " plet=", func() any { if alTruthy(hasPlet) { return "t" }; return "nil" }(), " sumpos=", func() any { if alTruthy(hasSumpos) { return "t" }; return "nil" }(), " makelen=", func() any { if alTruthy(hasMakelen) { return "t" }; return "nil" }(), " setlen=", func() any { if alTruthy(hasSetlen) { return "t" }; return "nil" }(), " refset=", func() any { if alTruthy(hasRefset) { return "t" }; return "nil" }(), " listnn=", func() any { if alTruthy(hasListnn) { return "t" }; return "nil" }(), " listemp=", func() any { if alTruthy(hasListemp) { return "t" }; return "nil" }(), " axioms=", func() any { if alTruthy(hasAxioms) { return "t" }; return "nil" }(), " no_sorry=", func() any { if alTruthy(noSorrySrc) { return "t" }; return "nil" }(), " no_warn=", func() any { if alTruthy(noWarn) { return "t" }; return "nil" }(), " err=", err, " out=", out) }(),
		)
	}
}

// Prepares the inductive ADT self-test verifying `Expr` emission, structural recursion, `t`/`else` wildcards, and `_spec`.
// !caps: !fs
func xalStPrepAdt(leanBin any, tmpDir any, usePre any) any {
	if (leanBin == nil) {
		return []any{alSym("skip")}
	} else {
		src := alCat("(data Expr (Lit (n i64)) (Add (a Expr) (b Expr)))\n", "(def eval-expr ((e Expr)) -> i64\n", "  (match e\n", "    ((Lit n) n)\n", "    ((Add a b) (+ (eval-expr a) (eval-expr b)))))\n", "(def size-expr ((e Expr)) -> i64\n", "  (ensures (>= result 1))\n", "  (match e\n", "    ((Lit _) 1)\n", "    ((Add a b) (+ 1 (+ (size-expr a) (size-expr b))))))\n", "(def is-lit ((e Expr)) -> i64\n", "  (match e\n", "    ((Lit _) 1)\n", "    (t 0)))\n", "(def is-add ((e Expr)) -> i64\n", "  (match e\n", "    ((Add _ _) 1)\n", "    (else 0)))\n", "(def sample-expr () -> Expr\n", "  (Add (Lit 2) (Lit 3)))\n")
		pres := xalParseLisp(src)
		if (alHead(pres) == nil) {
			return []any{alSym("done"), nil, alTail(pres)}
		} else {
			ok, leanCode, dcnt, lcnt := xalTranslateProgramOpts(alTail(pres), "AdtTest", usePre)
			if (ok == nil) {
				return []any{alSym("done"), nil, leanCode}
			} else {
				lpath := alCat(tmpDir, "/adt.lean")
				hasInd := xalStrContainsP(leanCode, "inductive Expr")
				hasEval := xalStrContainsP(leanCode, "def eval_expr_typed")
				hasSpec := xalStrContainsP(leanCode, "theorem size_expr_spec")
				extraChecks := alCat("\n-- Live ADT inductive + structural induction kernel checks\n", "theorem st_eval_expr_typed : AdtTest.eval_expr_typed AdtTest.sample_expr_typed = 5 := by rfl\n", "theorem st_eval_expr_aval : AdtTest.eval_expr 10 AdtTest.sample_expr = .int 5 := by rfl\n", "theorem st_size_expr_typed : AdtTest.size_expr_typed (.add (.lit 1) (.add (.lit 2) (.lit 3))) = 5 := by rfl\n", "theorem st_wild_t : AdtTest.is_lit_typed AdtTest.sample_expr_typed = 0 ∧ AdtTest.is_lit AdtTest.sample_expr = .int 0 := by model_decide\n", "theorem st_wild_else : AdtTest.is_add_typed (.lit 9) = 0 ∧ AdtTest.is_add (.vec [.err \"__data_4:expr:lit\", .int 9]) = .int 0 := by model_decide\n", "#print axioms AdtTest.size_expr_spec\n", "#print axioms st_eval_expr_typed\n", "#print axioms st_eval_expr_aval\n", "#print axioms st_wild_t\n", "#print axioms st_wild_else\n")
				fullLean := alCat(leanCode, xalStLeanModelScope("AdtTest"), extraChecks)
				noSorrySrc := (!(alTruthy(xalStrContainsP(fullLean, "sorry"))))
				writeFile(lpath, fullLean)
				return []any{
					alSym("run"),
					[]any{[]any{"adt", lpath}},
					[]any{lpath, dcnt, lcnt, hasInd, hasEval, hasSpec, noSorrySrc},
				}
			}
		}
	}
}

// Verifies Lean kernel acceptance and zero-sorry proofs for the inductive ADT self-test.
// !caps: (!io !exec)
func xalStFinishAdt(leanBin any, tmpDir any, prep any, resMap any, usePre any) any {
	tag := alAt(prep, 0)
	if alEq(tag, alSym("skip")) {
		return xalStSkip("adt-inductive-lean4")
	} else if alEq(tag, alSym("done")) {
		return xalStReport("adt-inductive-lean4", alAt(prep, 1), alAt(prep, 2))
	} else {
		st := alAt(prep, 2)
		lpath := alAt(st, 0)
		dcnt := alAt(st, 1)
		lcnt := alAt(st, 2)
		hasInd := alAt(st, 3)
		hasEval := alAt(st, 4)
		hasSpec := alAt(st, 5)
		noSorrySrc := alAt(st, 6)
		ex := xalStGetLeanRes(leanBin, tmpDir, resMap, "adt", lpath, usePre)
		rc := nth(0, ex)
		out := nth(1, ex)
		err := nth(2, ex)
		noSorryAx := xalStNoSorryAxP(out, err)
		pass := alAnd(
			(rc == 0),
			func() any {
				return alAnd(
					hasInd,
					func() any {
						return alAnd(
							hasEval,
							func() any {
								return alAnd(hasSpec, func() any { return alAnd(noSorrySrc, func() any { return noSorryAx }) })
							},
						)
					},
				)
			},
		)
		return xalStReport(
			"adt-inductive-lean4",
			pass,
			func() any { if alTruthy(pass) { return alCat("exit=0 sorry=0 inductive=Expr defuns=", alStr(dcnt), " lean_lines=", alStr(lcnt)) }; return alCat("rc=", alStr(rc), " ind=", func() any { if alTruthy(hasInd) { return "t" }; return "nil" }(), " eval=", func() any { if alTruthy(hasEval) { return "t" }; return "nil" }(), " spec=", func() any { if alTruthy(hasSpec) { return "t" }; return "nil" }(), " no_sorry=", func() any { if alTruthy(noSorrySrc) { return "t" }; return "nil" }(), " err=", err, " out=", out) }(),
		)
	}
}

// Prepares the `decreases` self-test with valid `termination_by`/`fun_induction` proofs plus a non-terminating negative.
// !caps: !fs
func xalStPrepDecreases(leanBin any, tmpDir any, usePre any) any {
	if (leanBin == nil) {
		return []any{alSym("skip")}
	} else {
		src := alCat("(def sum-to ((n i64)) -> i64\n", "  (requires (>= n 0))\n", "  (decreases n)\n", "  (ensures (>= result 0))\n", "  (if (= n 0) 0 (+ n (sum-to (- n 1)))))\n", "(def double-down ((n i64)) -> i64\n", "  (requires (>= n 0))\n", "  (decreases n)\n", "  (ensures (= result (* 2 n)))\n", "  (if (<= n 0) 0 (+ 2 (double-down (- n 1)))))\n", "(def fact ((n i64)) -> i64\n", "  (requires (>= n 0))\n", "  (decreases n)\n", "  (ensures (>= result 1))\n", "  (if (<= n 0) 1 (* n (fact (- n 1)))))\n")
		buggySrc := alCat("(def buggy-rec ((n i64)) -> i64\n", "  (requires (>= n 0))\n", "  (decreases n)\n", "  (ensures (>= result 0))\n", "  (if (= n 0) 0 (+ n (buggy-rec (- n 2)))))\n")
		pres := xalParseLisp(src)
		bpres := xalParseLisp(buggySrc)
		if ((alHead(pres) == nil) || (alHead(bpres) == nil)) {
			return []any{
				alSym("done"),
				nil,
				func() any { if (alHead(pres) == nil) { return alTail(pres) }; return alTail(bpres) }(),
			}
		} else {
			ok, leanCode, dcnt, lcnt := xalTranslateProgramOpts(alTail(pres), "DecTest", usePre)
			if (ok == nil) {
				return []any{alSym("done"), nil, leanCode}
			} else {
				bok, bleanCode, _, _ := xalTranslateProgramOpts(alTail(bpres), "BuggyTest", usePre)
				if (bok == nil) {
					return []any{alSym("done"), nil, bleanCode}
				} else {
					lpath := alCat(tmpDir, "/decreases.lean")
					bpath := alCat(tmpDir, "/decreases_invalid.lean")
					hasTerm := xalStrContainsP(leanCode, "termination_by")
					hasSum := xalStrContainsP(leanCode, "theorem sum_to_spec")
					hasDbl := xalStrContainsP(leanCode, "theorem double_down_spec")
					hasFact := xalStrContainsP(leanCode, "theorem fact_spec")
					extraChecks := alCat("\n-- Live recursive termination_by + fun_induction kernel checks\n", "theorem st_sum_to_5 : DecTest.sum_to_typed 5 = 15 := by simp [DecTest.sum_to_typed]\n", "theorem st_double_down_4 : DecTest.double_down_typed 4 = 8 := by simp [DecTest.double_down_typed]\n", "theorem st_fact_5 : DecTest.fact_typed 5 = 120 := by simp [DecTest.fact_typed]\n", "#print axioms DecTest.sum_to_spec\n", "#print axioms DecTest.double_down_spec\n", "#print axioms DecTest.fact_spec\n")
					fullLean := alCat(leanCode, xalStLeanModelScope("DecTest"), extraChecks)
					noSorrySrc := (!(alTruthy(xalStrContainsP(fullLean, "sorry"))))
					writeFile(lpath, fullLean)
					writeFile(bpath, bleanCode)
					return []any{
						alSym("run"),
						[]any{[]any{"decreases", lpath}, []any{"decreases_invalid", bpath}},
						[]any{lpath, bpath, dcnt, lcnt, hasTerm, hasSum, hasDbl, hasFact, noSorrySrc},
					}
				}
			}
		}
	}
}

// Verifies that valid `decreases` proofs pass Lean and that the non-terminating negative is rejected by the kernel.
// !caps: (!io !exec)
func xalStFinishDecreases(leanBin any, tmpDir any, prep any, resMap any, usePre any) any {
	tag := alAt(prep, 0)
	if alEq(tag, alSym("skip")) {
		return xalStSkip("recursive-decreases-lean4")
	} else if alEq(tag, alSym("done")) {
		return xalStReport("recursive-decreases-lean4", alAt(prep, 1), alAt(prep, 2))
	} else {
		st := alAt(prep, 2)
		lpath := alAt(st, 0)
		bpath := alAt(st, 1)
		dcnt := alAt(st, 2)
		lcnt := alAt(st, 3)
		hasTerm := alAt(st, 4)
		hasSum := alAt(st, 5)
		hasDbl := alAt(st, 6)
		hasFact := alAt(st, 7)
		noSorrySrc := alAt(st, 8)
		ex := xalStGetLeanRes(leanBin, tmpDir, resMap, "decreases", lpath, usePre)
		rc := nth(0, ex)
		out := nth(1, ex)
		err := nth(2, ex)
		bex := xalStGetLeanRes(leanBin, tmpDir, resMap, "decreases_invalid", bpath, usePre)
		brc := nth(0, bex)
		bdiag := alCat(nth(1, bex), "\n", nth(2, bex))
		buggyRejected := alAnd(
			(brc == 1),
			func() any {
				return alAnd(
					xalStrContainsP(bdiag, "could not synthesize default value for parameter '_h_req0'"),
					func() any {
						return (!(xalStErrLines(bdiag) == nil))
					},
				)
			},
		)
		noSorryAx := xalStNoSorryAxP(out, err)
		pass := alAnd(
			(rc == 0),
			func() any {
				return alAnd(
					hasTerm,
					func() any {
						return alAnd(
							hasSum,
							func() any {
								return alAnd(
									hasDbl,
									func() any {
										return alAnd(
											hasFact,
											func() any {
												return alAnd(noSorrySrc, func() any { return alAnd(noSorryAx, func() any { return buggyRejected }) })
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
		return xalStReport(
			"recursive-decreases-lean4",
			pass,
			func() any { if alTruthy(pass) { return alCat("exit=0 sorry=0 theorems=3 buggy_rejected=t defuns=", alStr(dcnt), " lean_lines=", alStr(lcnt)) }; return alCat("rc=", alStr(rc), " brc=", alStr(brc), " term=", func() any { if alTruthy(hasTerm) { return "t" }; return "nil" }(), " sum=", func() any { if alTruthy(hasSum) { return "t" }; return "nil" }(), " dbl=", func() any { if alTruthy(hasDbl) { return "t" }; return "nil" }(), " fact=", func() any { if alTruthy(hasFact) { return "t" }; return "nil" }(), " no_sorry=", func() any { if alTruthy(noSorrySrc) { return "t" }; return "nil" }(), " err=", err, " out=", out) }(),
		)
	}
}

// Build the positive hardening fixture used for both unboxed and AVal kernel checks.
// local
func xalStHardeningPositiveSrc() string {
	return alCat("(data Option (NoneV) (SomeV (x i64)))\n", "(def unwrap-or ((o Option) (d i64)) -> i64\n", "  (match o (NoneV d) ((SomeV v) v)))\n", "(def nonrec-inc ((n i64)) -> i64\n", "  (requires (>= n 0))\n", "  (ensures (>= result 1))\n", "  (+ n 1))\n", "(def call-nonrec ((x i64)) -> i64\n", "  (if (>= x 0) (nonrec-inc x) 0))\n", "(def mb ((x i64)) -> i64\n", "  (ensures (>= result 0))\n", "  (match (< x 1) (nil 0) (t 1)))\n", "(def mb-aval (b)\n", "  (match b (t 1) (_ 0)))\n", "(def match-or ((x i64)) -> i64\n", "  (ensures (or (= result 10) (= result 0)))\n", "  (match x ((or 1 2) 10) (_ 0)))\n", "(def match-or-nested (p)\n", "  (match p ((cons (or 1 2) y) y) (_ 0)))\n", "(def hy-temp ((__xal_m i64)) -> i64\n", "  (match __xal_m (1 (+ __xal_m 10)) (_ __xal_m)))\n", "(def string-identity ((s str)) -> str (ensures (equal result s)) s)\n", "(def cond-else ((else bool)) -> i64\n", "  (ensures (= result (if else 1 0))) (cond (else 1) (t 0)))\n", "(data WrapE (WrapElse (item i64)))\n", "(def else-pat ((w WrapE)) -> i64\n", "  (let ((else 1)) (match w ((WrapElse else) else))))\n", "(def else-pat-id ((n i64)) -> i64\n", "  (ensures (= result n)) (let ((else 1)) (match (WrapElse n) ((WrapElse else) else))))\n", "(def else-top ((n i64)) -> i64\n", "  (ensures (= result 7)) (let ((else 7)) (match n (else else))))\n", "(data W10 (A10 (x i64)) (B10 (x i64)) (C10))\n", "(data Wr10 (Wr10c (w W10)))\n", "(def or-nested-bind ((v Wr10)) -> i64\n", "  (let ((x 1)) (match v ((Wr10c (or (A10 x) (B10 x))) x) (_ 0))))\n", "(def or-direct-bind ((w W10)) -> i64\n", "  (let ((x 1)) (match w ((or (A10 x) (B10 x)) x) (C10 0))))\n", "(def guarded-or-disjoint ((e W10)) -> i64\n", "  (match e ((or (A10 x) (B10 x)) :when (> x 0) x) (_ 0)))\n", "(def hy-local ((x-y i64)) -> i64\n", "  (ensures (equal result x-y)) (let ((x_y 16)) x-y))\n", "(def hy-contract ((a-b i64)) -> i64\n", "  (ensures (let ((a_b 16)) (= result a-b))) a-b)\n", "(def f-kw ((noncomputable i64) (exists i64) (forall i64)) -> i64\n", "  (ensures (= result (+ noncomputable (+ exists forall))))\n", "  (+ noncomputable (+ exists forall)))\n", "(def res-inc ((result i64)) -> i64\n", "  (requires (>= result 0))\n", "  (ensures (>= result 1))\n", "  (+ result 1))\n", "(def proc-item ((x i64)) -> i64\n", "  (requires (>= x 0))\n", "  (ensures (>= result 1))\n", "  (+ x 1))\n", "(def call-proc-item ((x i64)) -> i64\n", "  (if (>= x 0) (proc-item x) 1))\n", "(def ok-i32-quoted () -> i64\n", "  (ensures (= result 3)) (i32-vec-len (i32-vec-from-list '(1 2 3))))\n", "(def ok-u8-quoted () -> i64\n", "  (ensures (= result 2)) (u8-vec-len (u8-vec-from-list '(7 255))))\n")
}

// Build the rejected hardening fixtures for contract, vector, shadowing, and naming checks.
// local
func xalStHardeningNegativeSrcs() []string {
	return []any{
		"(defun bad-ens (x) (ensures (= result x)) x)",
		"(def bad ((x i64)) -> i64 (ensures (= result -1)) (car (cons x 0)))",
		"(def bad-req ((x i64)) -> i64 (requires (> x 0)) (car (cons x 0)))",
		"(def bad-req-untyped (x) (requires (> x 0)) x)",
		"(def bad-bool-ret ((b bool)) -> bool (ensures (or (eq result t) (eq result nil))) b)",
		"(def bad-bool-eqt ((b bool)) -> i64 (ensures (= result 1)) (if b (if (eq b t) 1 0) 1))",
		"(def bad-bool-eqt2 ((b bool)) -> i64 (ensures (= result 1)) (if b (if (eq b t) 1 0) 1)) (def bad-bool-g ((x bool)) -> i64 (bad-bool-eqt2 x))",
		"(struct cfg (flag bool) (n i64)) (def bad-bool-field ((c cfg)) -> i64 (ensures (= result 1)) (if (cfg-flag c) (if (eq (cfg-flag c) t) 1 0) 1))",
		"(data (Opt a) (Non) (Som (val a))) (def bad-bool-payload ((o (Opt bool))) -> i64 (ensures (= result 1)) (match o ((Non) 1) ((Som b) (if b (if (eq b t) 1 0) 1))))",
		"(def bad-bool-match ((b bool)) -> i64 (ensures (>= result 0)) (match b (nil 0) (t 1)))",
		"(def bad-bool-and ((a bool) (b bool)) -> bool (ensures (or (eq result t) (eq result nil))) (and a b))",
		"(def bad-bool-or ((a bool) (b bool)) -> bool (ensures (or (eq result t) (eq result nil))) (or a b))",
		"(struct bcfg (flag bool)) (def bad-bool-structeq ((a bcfg) (b bcfg)) -> bool (ensures (not result)) (equal a b))",
		"(def need-pos ((x i64)) -> i64 (requires (and (>= x 0) (< x 100))) (ensures (>= result 1)) (+ x 1)) (def bad-untyped-caller () (need-pos -5))",
		"(def div0 ((x i64)) -> i64 (ensures (= result 0)) (/ x 0))",
		"(def mod0 ((x i64)) -> i64 (mod x 0))",
		"(def fxdiv0 ((x i64)) -> i64 (fx/ x 0))",
		"(def div-unguarded ((x i64) (y i64)) -> i64 (ensures (= result 0)) (/ x y))",
		"(def div-shadow ((x i64) (y i64)) -> i64 (requires (not (= y 0))) (ensures (= result 0)) (let ((y 0)) (/ x y)))",
		"(def bad-rec ((n i64)) -> i64 (ensures (>= result 0)) (if (<= n 0) 0 (bad-rec (- n 1))))",
		"(def bad-compare ((s str)) -> str (ensures (= result s)) s)",
		"(def bad-order ((s str)) -> str (requires (<= s s)) s)",
		"(def bad-measure ((s str)) -> str (decreases s) s)",
		"(data bad-data (cons (a i64) (b i64)))",
		"(def bad-truth (t) t)",
		"(def bad-default () (cond (else 0)))",
		"(def + ((x i64) (y i64)) -> i64 x)",
		"(def local-call (+ x) (+ x 1))",
		"(def local-let (x) (let ((+ x)) (+ x 1)))",
		"(def local-let-star (x) (let* ((+ x) (y (+ x 1))) y))",
		"(def local-match (x) (match x ((cons + y) (+ y 1)) (_ 0)))",
		"(def bad-int-t ((x i64)) -> i64 (ensures (= result 1)) (match x (0 1) (t 2)))",
		"(defstruct My-Pt (x i64)) (defstruct My_Pt (y i64))",
		"(data Option (NoneV) (SomeV (x i64))) (data Option-Val (Ov))",
		"(data Foo (Var-A)) (data Bar (Var_A))",
		"(defun my-fn (x) x) (defun my_fn (y) y)",
		"(defun dup-p (a-b a_b) (+ a-b a_b))",
		"(defun match-dup (e) (match e ((cons x x) x) (_ 0)))",
		"(defun match-san-dup (e) (match e ((cons a-b a_b) a-b) (_ 0)))",
		"(def eq-big () -> bool (ensures result) (eq (+ 1152921504606846975 1) (+ 1152921504606846975 1)))",
		"(def eq-heap () (let ((p (cons 1 2))) (eq p p)))",
		"(def fx-big () -> i64 (ensures (< result 0)) (fx+ (+ 1152921504606846975 1) 0))",
		"(def fx-big-lit () -> i64 (ensures (< result 0)) (fx+ 1152921504606846976 0))",
		"(def bad-iv-set ((v i64-vec) (i i64) (x i64)) -> i64 (ensures (= result (i64-vec-len v))) (i64-vec-len (i64-vec-set v i x)))",
		"(def bad-iv-ref () -> i64 (ensures (= result 0)) (i64-vec-ref (i64-vec-make 2 7) 99))",
		"(def bad-iv-ref-u () (i64-vec-ref (i64-vec-make 2 7) 99))",
		"(def bad-iv-neg () -> i64 (ensures (= result 0)) (i64-vec-len (i64-vec-make -5 1)))",
		"(def bad-iv-big () -> i64 (ensures (= result 1)) (i64-vec-len (i64-vec-make 1 9223372036854775808)))",
		"(def bad-iv-list () (i64-vec-from-list '(-9223372036854775809)))",
		"(def bad-iv-quoted () (i64-vec-from-list '((+ 1 2))))",
		"(def bad-i32-quoted () -> i64 (ensures (= result 1)) (i32-vec-len (i32-vec-from-list '((+ 1 2)))))",
		"(def bad-u8-quoted () -> i64 (ensures (= result 1)) (u8-vec-len (u8-vec-from-list '((+ 1 2)))))",
		"(def bad-f32-quoted () -> i64 (ensures (= result 1)) (f32-vec-len (f32-vec-from-list '((+ 1 2)))))",
		"(def bad-i32-qsym ((x i64)) -> i64 (requires (and (>= x 0) (< x 10))) (ensures (= result 1)) (i32-vec-len (i32-vec-from-list '(x))))",
		"(def bad-u8-qsym ((x i64)) -> i64 (requires (and (>= x 0) (< x 10))) (ensures (= result 1)) (u8-vec-len (u8-vec-from-list '(x))))",
		"(def bad-f32-qsym ((x i64)) -> i64 (requires (and (>= x 0) (< x 10))) (ensures (= result 1)) (f32-vec-len (f32-vec-from-list '(x))))",
		"(def proc-wait ((x i64)) -> i64 x) (def use-pw () -> i64 (proc-wait 1))",
		"(def use-pr ((h i64)) (proc-read-line h))",
		"(def bad-iv-cap ((n i64)) -> i64 (requires (>= n 0)) (ensures (= result n)) (i64-vec-len (i64-vec-make n 7)))",
		"(def bad-iv-shadow ((v i64-vec) (i i64)) -> i64 (requires (and (>= i 0) (< i (i64-vec-len v)))) (let ((i 999)) (i64-vec-ref v i)))",
		"(def bad-i32-ref ((v i32-vec)) -> i64 (ensures (= result 0)) (i32-vec-ref v 999))",
		"(def bad-i32-set ((v i32-vec) (i i64) (x i64)) -> i64 (ensures (= result (i32-vec-len v))) (i32-vec-len (i32-vec-set v i x)))",
		"(def bad-i32-add ((a i32-vec) (b i32-vec)) -> i32-vec (i32-vec-add a b))",
		"(def bad-i32-dot ((a i32-vec) (b i32-vec)) -> i64 (i32-vec-dot a b))",
		"(def bad-u8-ref ((v u8-vec)) -> i64 (ensures (= result 0)) (u8-vec-ref v 0))",
		"(def bad-u8-find ((v u8-vec)) -> i64 (ensures (= result -1)) (u8-vec-find v 65 999))",
		"(def bad-u8-byte ((v u8-vec)) -> i64 (requires (> (u8-vec-len v) 0)) (u8-vec-find v 300 0))",
		"(def bad-f32-ref ((v f32-vec)) -> f64 (f32-vec-ref v 0))",
		"(def bad-f32-add ((a f32-vec) (b f32-vec)) -> f32-vec (f32-vec-add a b))",
		"(def bad-f32-dot ((a f32-vec) (b f32-vec)) -> f64 (f32-vec-dot a b))",
		"(def bad-f32-sum ((a f32-vec)) -> f64 (f32-vec-sum a))",
		"(def bad-f32-div0 (x y) (f32-vec-make 4 (/ x y)))",
		"(def bad-guard-bool ((b bool) (x i64)) -> i64 (ensures (= result 0)) (match b (nil 0) (t :when (> x 0) 0)))",
		"(def bad-guard-bool-u (b) (match b (nil 0) (t :when (> 1 0) 1)))",
		"(data Opt2 (None2) (Some2 (v i64))) (def bad-guard-adt ((o Opt2)) -> i64 (match o (None2 0) ((Some2 n) :when (> n 0) n)))",
		"(def bad-bool-inc ((b bool)) -> i64 (match b (nil 0)))",
		"(def bad-parlet1 ((v i32-vec) (w i32-vec)) -> i64 (requires (> (i32-vec-len v) 0)) (let ((v w) (m (i32-vec-len v))) (i32-vec-ref v 0)))",
		"(def bad-parlet1b ((v i32-vec) (w i32-vec)) -> i64 (let ((v w) (m (i32-vec-len v))) (let ((i 0)) (if (< i m) (i32-vec-ref v i) 0))))",
		"(def bad-parlet2 ((v i32-vec) (w i32-vec)) -> i64 (let ((m (i32-vec-len v)) (v w)) (if (< 0 m) (i32-vec-ref v 0) 0)))",
		"(def bad-parlet2b ((v i32-vec) (w i32-vec)) -> i64 (let ((m (i32-vec-len v)) (v w)) (let ((i 0)) (if (< i m) (i32-vec-ref v i) 0))))",
		"(def bad-parlet-alias ((v i32-vec)) -> i64 (let ((v (i32-vec-make 5 0)) (a v)) (i32-vec-ref a 0)))",
		"(def bad-parlet1-par ((v i32-vec) (w i32-vec)) -> i64 (requires (> (i32-vec-len v) 0)) (par-let ((v w) (m (i32-vec-len v))) (i32-vec-ref v 0)))",
		"(def bad-parlet-typed ((n i64)) -> i64 (ensures (= result 0)) (par-let (((x str) n)) 0))",
		"(def bad-parlet-unknown ((n i64)) -> i64 (ensures (= result 0)) (par-let (((x BogusTy) n)) 0))",
		"(def bad-parlet-dup ((n i64)) -> i64 (par-let ((x 1) (x 2)) x))",
		"(def bad-let-dup ((n i64)) -> i64 (let ((x 1) (x 2)) x))",
		"(def bad-parlet-bogus-untyped () (par-let (((x BogusTy) 123)) (+ x 1)))",
		"(def bad-parlet-bang-i64 ((n i64)) -> i64 (par-let (((x !i64) n)) x))",
		"(def bad-parlet-bang-i64-c ((n i64)) -> i64 (ensures (= result 1)) (par-let (((y !i64) 1)) y))",
		"(data Opt3 (None3) (Some3 (v i64))) (def bad-or-t ((x Opt3)) -> i64 (match x ((or None3 t) 1)))",
		"(data Opt4 (None4) (Some4 (v i64))) (def bad-or-t2 ((x Opt4)) -> i64 (match x ((or None4 t) 1) ((Some4 v) v)))",
		"(data Opt5 (None5) (Some5 (v i64))) (def bad-or-else ((x Opt5)) -> i64 (match x ((or None5 else) 1)))",
		"(data Col6 (Red6) (Blue6)) (def bad-or-else-asym ((c Col6)) -> i64 (let ((else 1)) (match c ((or Red6 else) else))))",
		"(data W7 (A7 (x i64)) (B7 (y i64))) (def bad-or-asym ((v W7)) -> i64 (let ((x 1)) (match v ((or (A7 x) (B7 y)) x))))",
		"(data W8 (A8 (x i64)) (B8 (y i64))) (data Wr8 (Wr8c (w W8))) (def bad-or-nested-asym ((v Wr8)) -> i64 (let ((x 1)) (match v ((Wr8c (or (A8 x) (B8 y))) x) (_ 1))))",
		"(def bad-or-empty (p) (match p ((cons (or) y) y) (_ 0)))",
	}
}

// Prepares the hardening self-test rejecting unsafe contracts/vectors/shadowing/collisions and proving hygiene positives.
// !caps: !fs
func xalStPrepHardening(leanBin any, tmpDir any, usePre any) any {
	if (leanBin == nil) {
		return []any{alSym("skip")}
	} else {
		rejectSrcs := xalStHardeningNegativeSrcs()
		allRej := xalStAllRejectedP(rejectSrcs)
		rejCnt := xalProperListLen(rejectSrcs)
		goodSrc := xalStHardeningPositiveSrc()
		pres := xalParseLisp(goodSrc)
		if (alHead(pres) == nil) {
			return []any{alSym("done"), nil, alTail(pres)}
		} else {
			ok, leanCode, dcnt, _ := xalTranslateProgramOpts(alTail(pres), "HardTest", usePre)
			if (ok == nil) {
				return []any{alSym("done"), nil, leanCode}
			} else {
				lpath := alCat(tmpDir, "/hardening.lean")
				hasOpt := xalStrContainsP(leanCode, "inductive OptionVal")
				hasBoolTrue := xalStrContainsP(leanCode, "| true => 1")
				hasResBinder := xalStrContainsP(leanCode, "let __xal_result := res_inc_typed __xal_var_result")
				extraChecks := alCat("\n-- Hardening F1/F2/F5/F6/F7 + W4 checks\n", "theorem st_neg_vec_ref : HardTest.aVecRef (.vec [.int 10, .int 20]) (.int (-1)) = .int 20 ∧ HardTest.aVecRef (.vec [.int 10]) (.int (-2)) = .nil := by model_decide\n", "theorem st_mb_true : HardTest.mb_typed 0 = 1 ∧ HardTest.mb_typed 5 = 0 := by model_decide\n", "theorem st_mb_aval_strict : HardTest.mb_aval (.int 5) = .int 0 ∧ HardTest.mb_aval HardTest.aTrue = .int 1 := by model_decide\n", "theorem st_match_or : HardTest.match_or_typed 1 = 10 ∧ HardTest.match_or_typed 2 = 10 ∧ HardTest.match_or_typed 3 = 0 ∧ HardTest.match_or (.int 2) = .int 10 ∧ HardTest.match_or (.int 3) = .int 0 := by model_decide\n", "theorem st_match_or_nested : HardTest.match_or_nested (.pair (.int 2) (.int 42)) = .int 42 ∧ HardTest.match_or_nested (.pair (.int 9) (.int 42)) = .int 0 := by model_decide\n", "theorem st_hy_temp : HardTest.hy_temp_typed 1 = 11 ∧ HardTest.hy_temp (.int 1) = .int 11 := by model_decide\n", "theorem st_hy_local : HardTest.hy_local_typed 7 = 7 ∧ HardTest.hy_local (.int 7) = .int 7 ∧ HardTest.hy_local_int 7 = 7 := by model_decide\n", "#print axioms HardTest.hy_contract_spec\n", "#print axioms HardTest.string_identity_spec\n", "theorem st_cond_else : HardTest.cond_else_typed false = 0 ∧ HardTest.cond_else .nil = .int 0 := by model_decide\n", "theorem st_else_pat : HardTest.else_pat_typed (.wrapelse 99) = 99 ∧ HardTest.else_pat (.vec [.err \"__data_5:wrape:wrapelse\", .int 99]) = .int 99 := by model_decide\n", "#print axioms HardTest.else_pat_id_spec\n", "#print axioms HardTest.else_top_spec\n", "theorem st_or_nested_bind : HardTest.or_nested_bind (.vec [.err \"__data_4:wr10:wr10c\", .vec [.err \"__data_3:w10:a10\", .int 5]]) = .int 5 ∧ HardTest.or_nested_bind (.vec [.err \"__data_4:wr10:wr10c\", .vec [.err \"__data_3:w10:b10\", .int 6]]) = .int 6 ∧ HardTest.or_nested_bind (.vec [.err \"__data_4:wr10:wr10c\", .vec [.err \"__data_3:w10:c10\"]]) = .int 0 := by model_decide\n", "theorem st_or_direct_bind : HardTest.or_direct_bind_typed (.a10 5) = 5 ∧ HardTest.or_direct_bind_typed (.b10 6) = 6 ∧ HardTest.or_direct_bind_typed .c10 = 0 := by model_decide\n", "theorem st_guarded_or_disjoint : HardTest.guarded_or_disjoint_typed (.a10 5) = 5 ∧ HardTest.guarded_or_disjoint_typed (.b10 (-2)) = 0 ∧ HardTest.guarded_or_disjoint_typed (.b10 3) = 3 := by model_decide\n", "#print axioms HardTest.cond_else_spec\n", "#print axioms HardTest.nonrec_inc_spec\n", "#print axioms HardTest.mb_spec\n", "#print axioms HardTest.match_or_spec\n", "#print axioms HardTest.f_kw_spec\n", "#print axioms HardTest.res_inc_spec\n", "#print axioms HardTest.proc_item_spec\n", "#print axioms HardTest.ok_i32_quoted_spec\n", "#print axioms HardTest.ok_u8_quoted_spec\n", "theorem st_proc_item : HardTest.call_proc_item_typed 4 = 5 ∧ HardTest.call_proc_item_typed (-3) = 1 := by model_decide\n")
				fullLean := alCat(leanCode, xalStLeanModelScope("HardTest"), extraChecks)
				noSorrySrc := (!(alTruthy(xalStrContainsP(fullLean, "sorry"))))
				writeFile(lpath, fullLean)
				return []any{
					alSym("run"),
					[]any{[]any{"hardening", lpath}},
					[]any{lpath, dcnt, allRej, rejCnt, hasOpt, hasBoolTrue, hasResBinder, noSorrySrc},
				}
			}
		}
	}
}

// Evaluates negative rejections and live Lean kernel proofs for the F1–F7/W4 hardening suite.
// !caps: (!io !exec)
func xalStFinishHardening(leanBin any, tmpDir any, prep any, resMap any, usePre any) any {
	tag := alAt(prep, 0)
	if alEq(tag, alSym("skip")) {
		return xalStSkip("hardening-f1-f7-lean4")
	} else if alEq(tag, alSym("done")) {
		return xalStReport("hardening-f1-f7-lean4", alAt(prep, 1), alAt(prep, 2))
	} else {
		st := alAt(prep, 2)
		lpath := alAt(st, 0)
		dcnt := alAt(st, 1)
		allRej := alAt(st, 2)
		rejCnt := alAt(st, 3)
		hasOpt := alAt(st, 4)
		hasBoolTrue := alAt(st, 5)
		hasResBinder := alAt(st, 6)
		noSorrySrc := alAt(st, 7)
		ex := xalStGetLeanRes(leanBin, tmpDir, resMap, "hardening", lpath, usePre)
		rc := nth(0, ex)
		out := nth(1, ex)
		err := nth(2, ex)
		noSorryAx := xalStNoSorryAxP(out, err)
		pass := alAnd(
			allRej,
			func() any {
				return alAnd(
					(rc == 0),
					func() any {
						return alAnd(
							hasOpt,
							func() any {
								return alAnd(
									hasBoolTrue,
									func() any {
										return alAnd(hasResBinder, func() any { return alAnd(noSorrySrc, func() any { return noSorryAx }) })
									},
								)
							},
						)
					},
				)
			},
		)
		return xalStReport(
			"hardening-f1-f7-lean4",
			pass,
			func() any { if alTruthy(pass) { return alCat("exit=0 sorry=0 rejected=", alStr(rejCnt), " defuns=", alStr(dcnt)) }; return alCat("rc=", alStr(rc), " rej=", func() any { if alTruthy(allRej) { return "t" }; return "nil" }(), " opt=", func() any { if alTruthy(hasOpt) { return "t" }; return "nil" }(), " btrue=", func() any { if alTruthy(hasBoolTrue) { return "t" }; return "nil" }(), " resb=", func() any { if alTruthy(hasResBinder) { return "t" }; return "nil" }(), " err=", err, " out=", out) }(),
		)
	}
}

// Build the positive extraction fixture for module, generic, guard, and packed-vector parity.
// local
func xalStSprint234PositiveSrc() string {
	return alCat("(module math\n", "  (export Option None Some Result Ok Err Box make-Box Box-val add-pos)\n", "  (data (Option a) (None) (Some (val a)))\n", "  (data (Result o e) (Ok (val o)) (Err (msg e)))\n", "  (struct (Box a) (val a))\n", "  (def add-pos ((a i64 (> a 0)) (b i64 (> b 0))) -> (i64 (> result 0))\n", "    (+ a b))\n", "  (def box-id ((b (Box i64))) -> (Box i64)\n", "    (make-Box (Box-val b)))\n", "  (law add-zero (x) (+ x 0) x)\n", "  (law let-shadow (x) (let ((x (+ x 1))) x) (+ x 1)))\n", "(module app\n", "  (import math :as m :only (add-pos))\n", "  (export bumped)\n", "  (def bumped ((x i64 (> x 0))) -> (i64 (>= result 2))\n", "    (m/add-pos x 1)))\n", "(import math)\n", "(import app :only (bumped))\n", "(def io-logger ((msg str)) -> i64 (!io !fs-ro)\n", "  (print msg)\n", "  0)\n", "(def dyn-wrapper ((f (fn (i64) i64)) (x i64)) -> i64 !dyn\n", "  (funcall f x))\n", "(def opt-positive-or ((o (Option i64)) (d i64 (>= d 0))) -> (i64 (>= result 0))\n", "  (match o\n", "    (None d)\n", "    ((Some n) :when (> n 0) n)\n", "    ((Some _) 0)))\n", "(def nested-res ((flag bool) (x i64)) -> (Option (Box i64))\n", "  (if flag (Some (make-Box x)) (None)))\n", "(def when-fallthrough ((x i64)) -> (i64 (>= result 0))\n", "  (match x\n", "    (v :when (> v 10) (* v 2))\n", "    (v :when (> v 0) v)\n", "    (_ 0)))\n", "(def when-or-test ((x i64)) -> (i64 (>= result 1))\n", "  (match x\n", "    ((or 1 2) :when (> x 0) (+ x 10))\n", "    (_ 1)))\n", "(def arena-uniq-demo ((xs !i64-vec) (ys !i32-vec) (zs !u8-vec)) -> (i64 (>= result 0))\n", "  (requires (= (i64-vec-len xs) 2) (> (i64-vec-ref xs 0) 0) (> (i64-vec-ref xs 1) 0))\n", "  (with-arena\n", "    (let* ((a (i64-vec-ref xs 0))\n", "           (b (i64-vec-ref xs 1))\n", "           (d (+ (i32-vec-len ys) (u8-vec-len zs))))\n", "      (+ (+ a b) d))))\n", "(def str-len-ok ((s str)) -> (i64 (>= result 0)) (len s))\n", "(def box-str-len ((b (Box str))) -> (i64 (>= result 0))\n", "  (str-len-ok (Box-val b)))\n", "(def packed-aval-smoke (dummy)\n", "  (let* ((fv0 (f32-vec-make 2 3))\n", "         (fv1 (f32-vec-set fv0 1 4))\n", "         (iv0 (i32-vec-make 2 10))\n", "         (iv1 (i32-vec-add iv0 (i32-vec-from-list (list 5 7))))\n", "         (uv0 (u8-vec-from-list (list 10 65 20 65))))\n", "    (list (f32-vec-len fv1) (i32-vec-sum iv1) (u8-vec-find uv0 65 0) (u8-vec-sum uv0))))\n", "(def uniq-aval-smoke ((xs !vec) (m !map) (f !f32-vec) (i !i32-vec) (u !u8-vec) (iv !i64-vec) (fv !f64-vec))\n", "  (with-arena\n", "    (list (vecp xs) (mapp m) (f32-vecp f) (i32-vecp i) (u8-vecp u) (i64-vecp iv) (f64-vecp fv) (len fv))))\n", "(def f64v-len-nn ((fv f64-vec)) -> i64\n", "  (ensures (>= result 0))\n", "  (len fv))\n", "(def caller-bumped ((n i64 (> n 0))) -> (i64 (>= result 2))\n", "  (bumped n))\n", "(struct Point (x i64) (y i64))\n", "(def pt-pos ((x i64 (> x 0))) -> (Point (> (Point-x result) 0))\n", "  (make-Point x 0))\n", "(def list-ne ((xs list)) -> (list (not (null result)))\n", "  (requires (not (null xs)))\n", "  xs)\n", "(def i32-safe-add-len ((a i32-vec) (b i32-vec)) -> i64\n", "  (requires (= (i32-vec-len a) (i32-vec-len b)) (> (i32-vec-len a) 0))\n", "  (ensures (= result (i32-vec-len a)))\n", "  (i32-vec-len (i32-vec-add a b)))\n", "(def u8-safe-find ((v u8-vec) (s i64)) -> i64\n", "  (requires (and (>= s 0) (<= s (u8-vec-len v))))\n", "  (u8-vec-find v 65 s))\n", "(def f32-safe-add-len ((a f32-vec) (b f32-vec) (k f64)) -> i64\n", "  (requires (= (f32-vec-len a) (f32-vec-len b)))\n", "  (ensures (= result (f32-vec-len a)))\n", "  (f32-vec-len (f32-vec-scale (f32-vec-add a b) k)))\n", "(def req-pos ((x i64)) -> i64\n", "  (requires (> x 0))\n", "  (ensures (>= result 2))\n", "  (+ x 1))\n", "(def use-req-let ((a i64) (b i64)) -> i64\n", "  (requires (and (> a 0) (> b 0)))\n", "  (ensures (>= result 4))\n", "  (let ((p (req-pos a)) (q (req-pos b)))\n", "    (+ p q)))\n", "(def use-req-contract ((a i64)) -> i64\n", "  (ensures (= result (if (> a 0) (req-pos a) 1)))\n", "  (if (> a 0) (req-pos a) 1))\n", "(def par-let-shadow ((x i64) (y i64)) -> i64\n", "  (ensures (= result (+ (+ x 10) (+ x y))))\n", "  (par-let (((x i64) (+ x 10))\n", "            (y (+ x y)))\n", "    (+ x y)))\n", "(def par-let-aval (x)\n", "  (par-let ((x 10) (y x))\n", "    (list x y)))\n")
}

// Prepares the Sprint 2–4 parity self-test covering modules, capabilities, generics, `:when` guards, and packed vectors.
// !caps: !fs
func xalStPrepSprint234(leanBin any, tmpDir any, usePre any) any {
	if (leanBin == nil) {
		return []any{alSym("skip")}
	} else {
		rejectSrcs := []any{
			"(def bad-io-caller ((x i64)) -> i64 (eff x)) (def eff ((x i64)) -> i64 !io (print x) x)",
			"(def bad-dyn-caller ((x i64)) -> i64 (dyn-eff x)) (def dyn-eff ((x i64)) -> i64 !dyn (print x) x)",
			"(def bad-pure ((x i64)) -> i64 !pure x)",
			"(def bad-cap ((x i64)) -> i64 !bogus x)",
			"(def bad-mix ((x i64)) -> i64 (!pure !io) x)",
			"(def bad-when ((x i64)) -> i64 (match x (_ :when (> x 0)) (_ 0)))",
			"(def bad-dup-when ((p)) (match p ((cons x x) :when (> x 0) x) (_ 0)))",
			"(module ../evil (defun f (x) x))",
			"(module a (export ghost) (defun x () 1))",
			"(module a (import a) (defun x () 1))",
			"(module a (import b) (defun f () 1)) (module b (import a) (defun g () 1))",
			"(module a (export x) (defun x () 1)) (module b (export x) (defun x () 2)) (module c (import a) (import b) (defun y () (x)))",
			"(module a (export f) (defun f () 1) (defun priv () 2)) (def g () (a/priv))",
			"(module a (export f) (defun f () 1)) (def g () (a/f))",
			"(def bad-i32-oob ((v !i32-vec)) -> i64 (ensures (= result 0)) (i32-vec-ref v 99))",
			"(def bad-u8-oob ((v !u8-vec)) -> i64 (u8-vec-ref v 0))",
			"(def bad-i32-add ((a !i32-vec) (b !i32-vec)) -> !i32-vec (i32-vec-add a b))",
			"(def bad-u8-val ((v !u8-vec)) -> !u8-vec (requires (> (u8-vec-len v) 0)) (u8-vec-set v 0 256))",
			"(def bad-u8-find ((v !u8-vec)) -> i64 (u8-vec-find v 65 -1))",
			"(def eff (x) !io (print x)) (def leak-fn () eff)",
			"(def leak-bi () sys-exec)",
			"(def eff (x) !io (print x)) (def leak-let () (let ((eff 1)) eff) eff)",
			"(def eff (x) !io (print x)) (def leak-par () (let ((eff 1) (y eff)) y))",
			"(def eff (x) !io (print x)) (def leak-par2 () (par-let ((eff 1) (y eff)) y))",
			"(def bad-fut () (future 1))",
			"(def bad-frc (h) (force h))",
			"(def bad-futp (x) (futurep x))",
			"(def bad-pmv (f v) (pmap-vec f v))",
			"(def bad-pfold (f c i xs) (pfold f c i xs))",
			"(def leak-frc () force)",
			"(def leak-pmv () pmap-vec)",
		}
		allRej := xalStAllRejectedP(rejectSrcs)
		rejCnt := xalProperListLen(rejectSrcs)
		pureErrOk := func() any {
			p1 := xalParseLisp("(def bad-pure ((x i64)) -> i64 !pure x)")
			p2 := xalParseLisp("(def bad-mix ((x i64)) -> i64 (!pure !io) x)")
			return alAnd(
				alHead(p1),
				func() any {
					return alAnd(
						alHead(p2),
						func() any {
							return func() any {
								ok1, msg1, _, _ := xalTranslateProgram(alTail(p1), "RejPure")
								ok2, msg2, _, _ := xalTranslateProgram(alTail(p2), "RejMix")
								return alAnd(
									(ok1 == nil),
									func() any {
										return alAnd(
											(ok2 == nil),
											func() any {
												return alAnd(
													xalStrContainsP(msg1, "!pure is removed"),
													func() any {
														return xalStrContainsP(msg2, "!pure is removed")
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
		}()
		valLeakOk := func() any {
			p1 := xalParseLisp("(def eff (x) !io (print x)) (def leak-fn () eff)")
			p2 := xalParseLisp("(def leak-bi () sys-exec)")
			p3 := xalParseLisp(alCat("(def eff (x) !io (print x))", " (def ok-q () 'eff)", " (def ok-vl () (__xa_vec_lit eff sys-exec))", " (def ok-c (k) (case k (eff 1) (sys-exec 2) (else 0)))", " (def ok-p (sys-exec) sys-exec)", " (def ok-l () (let ((eff 1)) eff))", " (def ok-ls () (let* ((eff 1) (y eff)) y))", " (def ok-b () (bind (eff) (values 1) eff))", " (def ok-m (v) (match v ((cons eff _) eff) (_ 0)))"))
			return alAnd(
				alHead(p1),
				func() any {
					return alAnd(
						alHead(p2),
						func() any {
							return alAnd(
								alHead(p3),
								func() any {
									return func() any {
										r1 := xalVerifyPurityLoop(alTail(p1))
										r2 := xalVerifyPurityLoop(alTail(p2))
										r3 := xalVerifyPurityLoop(alTail(p3))
										return alAnd(
											(alHead(r1) == nil),
											func() any {
												return alAnd(
													(alHead(r2) == nil),
													func() any {
														return alAnd(
															(!(alHead(r3) == nil)),
															func() any {
																return alAnd(
																	xalStrContainsP(alTail(r1), "effectful op/function cannot be used as value"),
																	func() any {
																		return xalStrContainsP(alTail(r2), "effectful op/function cannot be used as value")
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
		}()
		goodSrc := xalStSprint234PositiveSrc()
		pres := xalParseLisp(goodSrc)
		if (alHead(pres) == nil) {
			return []any{alSym("done"), nil, alTail(pres)}
		} else {
			ok, leanCode, dcnt, lcnt := xalTranslateProgramOpts(alTail(pres), "Sprint234Test", usePre)
			if (ok == nil) {
				return []any{alSym("done"), nil, leanCode}
			} else {
				lpath := alCat(tmpDir, "/sprint234.lean")
				skippedIo := (!(alTruthy(xalStrContainsP(leanCode, "io_logger"))))
				skippedDyn := (!(alTruthy(xalStrContainsP(leanCode, "dyn_wrapper"))))
				hasGenOpt := xalStrContainsP(leanCode, "inductive MathOption (a : Type)")
				hasGenRes := xalStrContainsP(leanCode, "inductive MathResult (o : Type) (e : Type)")
				hasGenBox := xalStrContainsP(leanCode, "structure MathBox (a : Type)")
				hasAddSpec := xalStrContainsP(leanCode, "theorem math_add_pos_spec")
				hasBumpSpec := xalStrContainsP(leanCode, "theorem app_bumped_spec")
				hasOptSpec := xalStrContainsP(leanCode, "theorem opt_positive_or_spec")
				hasWhenSpec := xalStrContainsP(leanCode, "theorem when_fallthrough_spec")
				hasArenaSpec := xalStrContainsP(leanCode, "theorem arena_uniq_demo_spec")
				extraChecks := alCat("\n-- Sprint 2-4 Parity Lean 4 Kernel Verification\n", "#print axioms Sprint234Test.math_add_pos_spec\n", "#print axioms Sprint234Test.app_bumped_spec\n", "#print axioms Sprint234Test.caller_bumped_spec\n", "#print axioms Sprint234Test.opt_positive_or_spec\n", "#print axioms Sprint234Test.when_fallthrough_spec\n", "#print axioms Sprint234Test.when_or_test_spec\n", "#print axioms Sprint234Test.arena_uniq_demo_spec\n", "#print axioms Sprint234Test.box_str_len_spec\n", "#print axioms Sprint234Test.pt_pos_spec\n", "#print axioms Sprint234Test.list_ne_spec\n", "#print axioms Sprint234Test.i32_safe_add_len_spec\n", "#print axioms Sprint234Test.f32_safe_add_len_spec\n", "#print axioms Sprint234Test.req_pos_spec\n", "#print axioms Sprint234Test.use_req_let_spec\n", "#print axioms Sprint234Test.use_req_contract_spec\n", "#print axioms Sprint234Test.par_let_shadow_spec\n", "#print axioms Sprint234Test.law_math_add_zero\n", "theorem st_nested_res : Sprint234Test.nested_res_typed true 42 = .math_some ⟨42⟩ ∧ Sprint234Test.nested_res_typed false 42 = .math_none := by model_decide\n", "theorem st_when_fall : Sprint234Test.when_fallthrough_typed 12 = 24 ∧ Sprint234Test.when_fallthrough_typed 5 = 5 ∧ Sprint234Test.when_fallthrough_typed (-3) = 0 := by model_decide\n", "theorem st_when_or : Sprint234Test.when_or_test_typed 2 = 12 ∧ Sprint234Test.when_or_test_typed 9 = 1 := by model_decide\n", "theorem st_packed_smoke : Sprint234Test.packed_aval_smoke .nil = Sprint234Test.aList [.int 2, .int 32, .int 1, .int 160] := by model_decide\n", "theorem st_box_str : Sprint234Test.box_str_len_typed ⟨\"abcd\"⟩ = 4 := by model_decide\n", "theorem st_par_let_shadow : Sprint234Test.par_let_shadow_typed 5 3 = 23 ∧ Sprint234Test.par_let_shadow_int 5 3 = 23 := by model_decide\n", "theorem st_par_let_aval : Sprint234Test.par_let_aval (.int 5) = Sprint234Test.aList [.int 10, .int 5] := by model_decide\n", "#print axioms st_nested_res\n", "#print axioms st_when_fall\n", "#print axioms st_when_or\n", "#print axioms st_packed_smoke\n", "#print axioms st_box_str\n", "#print axioms st_par_let_shadow\n", "#print axioms st_par_let_aval\n")
				fullLean := alCat(leanCode, xalStLeanModelScope("Sprint234Test"), extraChecks)
				noSorrySrc := (!(alTruthy(xalStrContainsP(fullLean, "sorry"))))
				writeFile(lpath, fullLean)
				return []any{
					alSym("run"),
					[]any{[]any{"sprint234", lpath}},
					[]any{
						lpath,
						dcnt,
						lcnt,
						rejCnt,
						allRej,
						pureErrOk,
						valLeakOk,
						skippedIo,
						skippedDyn,
						hasGenOpt,
						hasGenRes,
						hasGenBox,
						hasAddSpec,
						hasBumpSpec,
						hasOptSpec,
						hasWhenSpec,
						hasArenaSpec,
						noSorrySrc,
					},
				}
			}
		}
	}
}

// Evaluates rejections, capability skipping, generic ADT emission, and zero-warning Lean proofs for Sprint 2–4 parity.
// !caps: (!io !exec)
func xalStFinishSprint234(leanBin any, tmpDir any, prep any, resMap any, usePre any) any {
	tag := alAt(prep, 0)
	if alEq(tag, alSym("skip")) {
		return xalStSkip("sprint234-parity-lean4")
	} else if alEq(tag, alSym("done")) {
		return xalStReport("sprint234-parity-lean4", alAt(prep, 1), alAt(prep, 2))
	} else {
		st := alAt(prep, 2)
		lpath := alAt(st, 0)
		dcnt := alAt(st, 1)
		lcnt := alAt(st, 2)
		rejCnt := alAt(st, 3)
		allRej := alAt(st, 4)
		pureErrOk := alAt(st, 5)
		valLeakOk := alAt(st, 6)
		skippedIo := alAt(st, 7)
		skippedDyn := alAt(st, 8)
		hasGenOpt := alAt(st, 9)
		hasGenRes := alAt(st, 10)
		hasGenBox := alAt(st, 11)
		hasAddSpec := alAt(st, 12)
		hasBumpSpec := alAt(st, 13)
		hasOptSpec := alAt(st, 14)
		hasWhenSpec := alAt(st, 15)
		hasArenaSpec := alAt(st, 16)
		noSorrySrc := alAt(st, 17)
		ex := xalStGetLeanRes(leanBin, tmpDir, resMap, "sprint234", lpath, usePre)
		rc := nth(0, ex)
		out := nth(1, ex)
		err := nth(2, ex)
		noSorryAx := xalStNoSorryAxP(out, err)
		noWarn := xalStNoWarnP(out, err)
		pass := alAnd(
			allRej,
			func() any {
				return alAnd(
					pureErrOk,
					func() any {
						return alAnd(
							valLeakOk,
							func() any {
								return alAnd(
									(rc == 0),
									func() any {
										return alAnd(
											skippedIo,
											func() any {
												return alAnd(
													skippedDyn,
													func() any {
														return alAnd(
															hasGenOpt,
															func() any {
																return alAnd(
																	hasGenRes,
																	func() any {
																		return alAnd(
																			hasGenBox,
																			func() any {
																				return alAnd(
																					hasAddSpec,
																					func() any {
																						return alAnd(
																							hasBumpSpec,
																							func() any {
																								return alAnd(
																									hasOptSpec,
																									func() any {
																										return alAnd(
																											hasWhenSpec,
																											func() any {
																												return alAnd(
																													hasArenaSpec,
																													func() any {
																														return alAnd(noSorrySrc, func() any { return alAnd(noSorryAx, func() any { return noWarn }) })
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
									},
								)
							},
						)
					},
				)
			},
		)
		return xalStReport(
			"sprint234-parity-lean4",
			pass,
			func() any { if alTruthy(pass) { return alCat("exit=0 sorry=0 warns=0 rejected=", alStr(rejCnt), " defuns=", alStr(dcnt), " lean_lines=", alStr(lcnt)) }; return alCat("rc=", alStr(rc), " rej=", func() any { if alTruthy(allRej) { return "t" }; return "nil" }(), " pure_err=", func() any { if alTruthy(pureErrOk) { return "t" }; return "nil" }(), " val_leak=", func() any { if alTruthy(valLeakOk) { return "t" }; return "nil" }(), " skip_io=", func() any { if alTruthy(skippedIo) { return "t" }; return "nil" }(), " skip_dyn=", func() any { if alTruthy(skippedDyn) { return "t" }; return "nil" }(), " gen_opt=", func() any { if alTruthy(hasGenOpt) { return "t" }; return "nil" }(), " gen_res=", func() any { if alTruthy(hasGenRes) { return "t" }; return "nil" }(), " gen_box=", func() any { if alTruthy(hasGenBox) { return "t" }; return "nil" }(), " add_spec=", func() any { if alTruthy(hasAddSpec) { return "t" }; return "nil" }(), " bump_spec=", func() any { if alTruthy(hasBumpSpec) { return "t" }; return "nil" }(), " opt_spec=", func() any { if alTruthy(hasOptSpec) { return "t" }; return "nil" }(), " when_spec=", func() any { if alTruthy(hasWhenSpec) { return "t" }; return "nil" }(), " arena_spec=", func() any { if alTruthy(hasArenaSpec) { return "t" }; return "nil" }(), " no_warn=", func() any { if alTruthy(noWarn) { return "t" }; return "nil" }(), " err=", err, " out=", out) }(),
		)
	}
}

// Model-fidelity regression: every expected value below was observed from the COMPILED runtime
// (build/alien --run), then proven here by the kernel. The negative file asserts the OLD wrong model
// values; the kernel must reject every one of them (and the opaque non-UTF-8 sub result).
// Returns Lean kernel theorems pinning runtime-observed `sym`, `int`, `str`, UTF-8 `sub`, and compound map-key semantics.
func xalStFidPosChecks() any {
	return alCat("\n-- Model-fidelity theorems (values observed from the compiled runtime)\n", "theorem st_fid_sym_fold : FidTest.aSym (.str \"Hello World\") = .sym \"hello world\" ∧ FidTest.aEqual (FidTest.aSym (.str \"ABC\")) (.sym \"abc\") = FidTest.aTrue ∧ FidTest.aSymToStr (FidTest.aSym (.str \"ABC\")) = .str \"abc\" ∧ FidTest.aStrToSym (.str \"Zz@[`{\") = .sym \"zz@[`{\" ∧ FidTest.aSym (.str \"\\u00c9\") = .sym \"\\u00c9\" ∧ FidTest.aSymToStr .nil = .str \"nil\" ∧ FidTest.aSymToStr FidTest.aTrue = .str \"t\" := by simp <;> model_decide\n", "theorem st_fid_int_parse : FidTest.aInt (.str \"abc\") = .int 0 ∧ FidTest.aInt (.str \"\") = .int 0 ∧ FidTest.aInt (.str \"12abc\") = .int 12 ∧ FidTest.aInt (.str \" 12\") = .int 12 ∧ FidTest.aInt (.str \"-\") = .int 0 ∧ FidTest.aInt (.str \"1.5\") = .int 1 ∧ FidTest.aInt (.str \"+5\") = .int 5 ∧ FidTest.aInt (.str \"1e3\") = .int 1 ∧ FidTest.aInt (.str \"-007\") = .int (-7) ∧ FidTest.aInt (.str \"\\t\\n\\r  9\") = .int 9 ∧ FidTest.aInt (.str \"\\x0b5\") = .int 0 ∧ FidTest.aInt (.str \"- 5\") = .int 0 ∧ FidTest.aInt (.str \"--5\") = .int 0 ∧ FidTest.aInt (.str \"5-\") = .int 5 ∧ FidTest.aInt (.str \"99999999999999999999999\") = .int 99999999999999999999999 ∧ FidTest.aInt (.str \"-99999999999999999999999\") = .int (-99999999999999999999999) ∧ FidTest.aInt (.str \"0x10\") = .int 0 := by model_decide\n", "theorem st_fid_str_print : FidTest.aStr (FidTest.aList [.int 1, .int 2]) = .str \"(1 2)\" ∧ FidTest.aStr (.pair (.int 1) (.int 2)) = .str \"(1 . 2)\" ∧ FidTest.aStr (.pair (.int 1) (.pair (.int 2) (.int 3))) = .str \"(1 2 . 3)\" ∧ FidTest.aStr (FidTest.aList [.int 1, FidTest.aList [.int 2, .int 3], .nil]) = .str \"(1 (2 3) nil)\" ∧ FidTest.aStr (FidTest.aList [.str \"a\\nb\\\"c\\\\\", .sym \"q\", .int (-5)]) = .str \"(\\\"a\\\\nb\\\\\\\"c\\\\\\\\\\\" q -5)\" ∧ FidTest.aStr (.vec [.int 1, .str \"a\", .sym \"b\", .vec []]) = .str \"#(1 \\\"a\\\" b #())\" ∧ FidTest.aStr (FidTest.aList [.sym \"quote\", .sym \"a\"]) = .str \"'a\" ∧ FidTest.aStr (FidTest.aList [.sym \"quote\", .int 1, .int 2]) = .str \"(quote 1 2)\" ∧ FidTest.aStr (.map []) = .str \"#<map:0>\" ∧ FidTest.aStr (FidTest.aI64VecMake (.int 3) (.int 0)) = .str \"#<i64-vec:3>\" ∧ FidTest.aStr (FidTest.aList [FidTest.aTrue, .nil, .int 100000000000000000000]) = .str \"(t nil 100000000000000000000)\" ∧ FidTest.aStr (.str \"raw\") = .str \"raw\" ∧ FidTest.aNumToStr (.int (-12)) = .str \"-12\" := by first | model_decide | (simp <;> model_decide)\n", "theorem st_fid_sub_valid : FidTest.aSubstring (.str \"h\\u00e9llo\") (.int 0) (.int 3) = .str \"h\\u00e9\" ∧ FidTest.aSubstring (.str \"h\\u00e9llo\") (.int 1) (.int 3) = .str \"\\u00e9\" := by model_decide\n", "theorem st_fid_sym_bar : FidTest.aStr (FidTest.aList [.sym \"a b\", .sym \"nil\", .sym \"12\", .sym \"\", .sym \"x|y\", .sym \"plain\"]) = .str \"(|a b| |nil| |12| || |x\\\\|y| plain)\" ∧ FidTest.aStr (FidTest.aList [.sym \"-3\", .sym \"-\", .sym \"#t\", .sym \"a.b\", .sym \"1.5\", .sym \"q)\"]) = .str \"(|-3| - |#t| a.b |1.5| |q)|)\" ∧ FidTest.aStr (.sym \"a b\") = .str \"a b\" := by first | model_decide | (simp <;> model_decide)\n", "theorem st_fid_sym_float : FidTest.aStr (FidTest.aList [.sym \"1.5\", .sym \"-0.0\", .sym \"1e5\", .sym \"2E-3\", .sym \"+1.25\", .sym \"1.0e+22\", .sym \"1.\", .sym \".5\", .sym \"1e\", .sym \"e5\", .sym \"1e+\", .sym \"1.2.3\", .sym \"0x1f\", .sym \"1/2\", .sym \"inf\", .sym \"nan\"]) = .str \"(|1.5| |-0.0| |1e5| |2E-3| |+1.25| |1.0e+22| 1. .5 1e e5 1e+ 1.2.3 0x1f 1/2 inf nan)\" := by first | model_decide | (simp <;> model_decide)\n", "#print axioms st_fid_sym_fold\n", "#print axioms st_fid_sym_float\n", "#print axioms st_fid_sym_bar\n", "#print axioms st_fid_int_parse\n", "#print axioms st_fid_str_print\n", "theorem st_fid_map_key_get : FidTest.mkey = .sym \"found\" := by simp [FidTest.mkey]\n", "theorem st_fid_map_key_len : FidTest.mlen = .int 1 := by simp [FidTest.mlen]\n", "theorem st_fid_map_key_assoc : FidTest.masc = .pair (.map [(.int 3, .int 4), (.int 1, .int 2)]) (.sym \"v\") := by simp [FidTest.masc]\n", "theorem st_fid_map_key_has : FidTest.mhas = .sym \"yes\" := by simp [FidTest.mhas]\n", "theorem st_fid_map_key_member : FidTest.mmem = .pair (.map [(.int 3, .int 4), (.int 1, .int 2)]) (.pair (.int 9) .nil) := by simp [FidTest.mmem]\n", "theorem st_fid_map_key_del : FidTest.mdel = .int 0 := by simp [FidTest.mdel]\n", "#print axioms st_fid_sub_valid\n", "#print axioms st_fid_map_key_get\n", "#print axioms st_fid_map_key_len\n", "#print axioms st_fid_map_key_assoc\n", "#print axioms st_fid_map_key_has\n", "#print axioms st_fid_map_key_member\n", "#print axioms st_fid_map_key_del\n")
}

// (The old `neg_f32_neg0_diff` -- aEqual of two f32 vectors = nil -- is intentionally NOT in the table: it needs Float.beq, which the
// kernel cannot evaluate, so neither it nor its true counterpart can be decided; a negative that cannot be paired with a
// provable counterpart would be vacuous.)
// Negative fidelity table: one entry per OLD (wrong) model value.  Each entry is
//   #(name lhs wrong-rhs right-rhs tactic)
// and yields two theorems proved/refuted with the SAME tactic: `neg_<name>` (lhs = wrong) which the kernel must REFUSE
// and `pos_<name>` (lhs = right) which it must ACCEPT.  The pair makes each negative non-vacuous: it can fail only
// because the statement is false, not because the tactic is too weak for the term.
// Shared Lean decision tactic used identically on paired positive and negative model-fidelity theorems.
func xalStFidTacDecide() any {
	return "first | model_decide | (try simp; try model_decide)"
}

// Constructs a paired positive/negative model-fidelity test entry comparing an old wrong value against the true value.
func xalStFidEntry(nm any, lhs any, wrong any, right any, tac any) any {
	return []any{nm, lhs, wrong, right, tac, nil}
}

// Entry whose TRUE counterpart is a custom proposition (`posfull`, text after "theorem pos_<name> : ") because the exact
// right-hand value is not kernel-evaluable (Lean's Float arithmetic is irreducible): the counterpart states the
// constructor shape instead, which is what refutes the old wrong value.
func xalStFidEntryShape(nm any, lhs any, wrong any, posfull any, tac any) any {
	return []any{nm, lhs, wrong, nil, tac, posfull}
}

// Table of paired runtime-fidelity assertions proving current semantics and refuting old erroneous model outputs.
func xalStFidTable() any {
	td := xalStFidTacDecide()
	subOk := ".str [104, 195]"
	subLhs := "FidTest.aSubstring (.str \"h\\u00e9llo\") (.int 0) (.int 2)"
	mp := "(.map [(.int 3, .int 4), (.int 1, .int 2)])"
	return []any{
		xalStFidEntry("sym_nofold", "FidTest.aSym (.str \"ABC\")", ".sym \"ABC\"", ".sym \"abc\"", td),
		xalStFidEntry("int_nil", "FidTest.aInt (.str \"abc\")", ".nil", ".int 0", td),
		xalStFidEntry("int_lenient", "FidTest.aInt (.str \"12abc\")", ".nil", ".int 12", td),
		xalStFidEntry(
			"sym_bar_raw",
			"FidTest.aStr (FidTest.aList [.sym \"a b\"])",
			".str \"(a b)\"",
			".str \"(|a b|)\"",
			td,
		),
		xalStFidEntry(
			"str_empty",
			"FidTest.aStr (FidTest.aList [.int 1, .int 2])",
			".str \"\"",
			".str \"(1 2)\"",
			td,
		),
		xalStFidEntry(
			"sub_err",
			subLhs,
			"FidTest.aUnmodelled \"non-utf8-sub\" (.pair (.str \"h\\u00e9llo\") (.pair (.int 0) (.int 2)))",
			subOk,
			td,
		),
		xalStFidEntry("sub_str", subLhs, ".str \"h\"", subOk, td),
		xalStFidEntry("symstr_nil", "FidTest.aSymToStr .nil", ".nil", ".str \"nil\"", td),
		xalStFidEntryShape(
			"f32_add_nil",
			"FidTest.aAdd (FidTest.aF32VecRef (FidTest.aF32VecMake (.int 1) (.int 1)) (.int 0)) (FidTest.aF32VecRef (FidTest.aF32VecMake (.int 1) (.int 2)) (.int 0))",
			".nil",
			"∃ b, FidTest.aAdd (FidTest.aF32VecRef (FidTest.aF32VecMake (.int 1) (.int 1)) (.int 0)) (FidTest.aF32VecRef (FidTest.aF32VecMake (.int 1) (.int 2)) (.int 0)) = FidTest.AVal.float b := ⟨_, rfl⟩",
			td,
		),
		xalStFidEntry("map_key_get", "FidTest.mkey", ".nil", ".sym \"found\"", "simp [FidTest.mkey]"),
		xalStFidEntry("map_key_len", "FidTest.mlen", ".int 2", ".int 1", "simp [FidTest.mlen]"),
		xalStFidEntry(
			"map_key_assoc",
			"FidTest.masc",
			".nil",
			alCat(".pair ", mp, " (.sym \"v\")"),
			"simp [FidTest.masc]",
		),
		xalStFidEntry(
			"map_key_has",
			"FidTest.mhas",
			".sym \"no\"",
			".sym \"yes\"",
			"simp [FidTest.mhas]",
		),
		xalStFidEntry(
			"map_key_member",
			"FidTest.mmem",
			".nil",
			alCat(".pair ", mp, " (.pair (.int 9) .nil)"),
			"simp [FidTest.mmem]",
		),
		xalStFidEntry("map_key_del", "FidTest.mdel", ".int 1", ".int 0", "simp [FidTest.mdel]"),
	}
}

// Renders positive `theorem pos_<name>` lines from a fidelity table to confirm tactics prove the true values.
func xalStFidPosLines(tab any) any {
	if (tab == nil) {
		return nil
	} else {
		e := alHead(tab)
		return alCons(func() any { if (alAt(e, 5) == nil) { return alCat("theorem pos_", alAt(e, 0), " : ", alAt(e, 1), " = ", alAt(e, 3), " := by ", alAt(e, 4)) }; return alCat("theorem pos_", alAt(e, 0), " : ", alAt(e, 5)) }(), xalStFidPosLines(alTail(tab)))
	}
}

// Renders negative `theorem neg_<name>` lines from a fidelity table that the Lean kernel must refute.
func xalStFidNegLines(tab any) any {
	if (tab == nil) {
		return nil
	} else {
		e := alHead(tab)
		return alCons(alCat("theorem neg_", alAt(e, 0), " : ", alAt(e, 1), " = ", alAt(e, 2), " := by ", alAt(e, 4)), xalStFidNegLines(alTail(tab)))
	}
}

// Counts newline bytes in a string prefix to compute exact 1-based line numbers for negative theorem files.
func xalStCountNl(s any, i any, n any, acc any) any {
	j := bytesFindByte(s, i, 10)
	if ((j < 0) || (j >= n)) {
		return acc
	} else {
		return xalStCountNl(s, alWrap((j + 1)), n, alWrap((acc + 1)))
	}
}

// Line numbers (1-based) of every Lean ": error" diagnostic in `out` ("<file>:<line>:<col>: error: ...").
// Tests whether a byte is an ASCII decimal digit (`0`..`9`) while parsing Lean diagnostic line numbers.
func xalStDigitP(c any) any {
	return ((c >= 48) && (c <= 57))
}

// Scans backwards over contiguous ASCII digits to locate the start of a line or column number in Lean diagnostics.
func xalStDigitsBack(s any, j any) any {
	if ((j >= 0) && alTruthy(xalStDigitP(alAt(s, j)))) {
		return xalStDigitsBack(s, alWrap((j - 1)))
	} else {
		return j
	}
}

// Parses every `<file>:<line>:<col>: error` diagnostic in Lean output into a list of 1-based error line numbers.
func xalStErrLinesLoop(out any, i any, n any, acc any) any {
	j := stringFind(out, ": error", i)
	if (j < 0) {
		return reverse(acc)
	} else {
		cend := alWrap((j - 1))
		cstart := xalStDigitsBack(out, cend)
		lend := alWrap((cstart - 1))
		lstart := xalStDigitsBack(out, lend)
		ok := ((cstart < cend) &&
			(cstart >= 0) &&
			(alAt(out, cstart) == 58) &&
			(lstart < lend) &&
			(lstart >= 0) &&
			(alAt(out, lstart) == 58))
		return xalStErrLinesLoop(
			out,
			alWrap((j + 7)),
			n,
			alCons(func() any { if alTruthy(ok) { return alInt(alSub(out, alWrap((lstart + 1)), alWrap((lend + 1)))) }; return -1 }(), acc),
		)
	}
}

// Extracts all 1-based line numbers carrying `: error` diagnostics from Lean kernel output.
func xalStErrLines(out any) any {
	return xalStErrLinesLoop(out, 0, alLen(out), nil)
}

// Checks whether every element of `xs` occurs in `ys` (used to verify exact line-set equality on negative tests).
func xalStSublistP(xs any, ys any) any {
	if (xs == nil) {
		return true
	} else if alTruthy(member(alHead(xs), ys)) {
		return xalStSublistP(alTail(xs), ys)
	} else {
		return nil
	}
}

// Builds the consecutive list of expected 1-based line numbers for a block of one-line negative theorems.
func xalStSeqLines(start any, n any, acc any) any {
	if (n <= 0) {
		return reverse(acc)
	} else {
		return xalStSeqLines(alWrap((start + 1)), alWrap((n - 1)), alCons(start, acc))
	}
}

// LOW-3: a negative theorem only counts as REFUTED when Lean reports a refutation-kind error (decide proved the
// proposition false / rfl failed / simp left an unsolved goal), never an elaboration error (unknown identifier or
// constructor, parse error, failed instance, ill-typed statement) -- those would "refute" the old value vacuously.
// Finds the byte offset of the next `: error` marker in Lean output to slice per-diagnostic chunks.
func xalStNextErr(out any, i any, n any) any {
	j := stringFind(out, ": error", i)
	if (j < 0) {
		return n
	} else {
		return j
	}
}

// Reports whether a diagnostic chunk contains any substring from a list of error-pattern markers.
func xalStAnyContainsP(hay any, needles any) any {
	if (needles == nil) {
		return nil
	} else if alTruthy(xalStrContainsP(hay, alHead(needles))) {
		return true
	} else {
		return xalStAnyContainsP(hay, alTail(needles))
	}
}

// Ensures a Lean error is a genuine proof refutation rather than a vacuous parse, name, or type-elaboration failure.
// A failed `_h_reqN` auto-parameter counts: Lean only reports it after the whole `first | ...` tactic block failed
// to discharge a real precondition at a call site, and its companion diagnostic is the losing tactic's own
// "could not prove the goal". Neither can be produced by an unknown name, a parse error or an ill-typed statement.
func xalStRefutationKindP(chunk any) any {
	return alAnd(
		(!(alTruthy(xalStAnyContainsP(
			chunk,
			[]any{
				"nknown identifier",
				"nknown constant",
				"nknown constructor",
				"nknown namespace",
				"lean.unknown",
				"lean.invalid",
				"nexpected token",
				"failed to synthesize",
				"Invalid dotted",
				"Type mismatch",
				"application type mismatch",
			},
		)))),
		func() any {
			return xalStAnyContainsP(
				chunk,
				[]any{
					"proved that the proposition",
					"made no progress",
					"unsolved goals",
					"`rfl` failed",
					"rfl' failed",
					"decide` failed",
					"failed to reduce",
					"could not synthesize default value for parameter",
					"could not prove the goal",
				},
			)
		},
	)
}

// Validates that every `: error` diagnostic chunk in Lean output satisfies `xal-st-refutation-kind-p`.
func xalStKindsLoop(out any, i any, n any) any {
	j := xalStNextErr(out, i, n)
	if (j >= n) {
		return true
	} else {
		k := xalStNextErr(out, alWrap((j + 7)), n)
		return alAnd(
			xalStRefutationKindP(alSub(out, j, k)),
			func() any {
				return xalStKindsLoop(out, alWrap((j + 7)), n)
			},
		)
	}
}

// Verifies that all errors reported on a negative fidelity file are genuine proof refutations.
func xalStErrKindsOk(out any) any {
	return xalStKindsLoop(out, 0, alLen(out))
}

// Prepares and writes the generated negative theorems (one per line, each starting at a known line)
// and returns (vec neg-path want).
// !caps: !fs
func xalStFidPrepNeg(tmpDir any, name any, leanCode any, negLines any) any {
	prefix := alCat(leanCode, "\n-- Old (wrong) model values: the kernel must refuse every one of these\n")
	base := xalStCountNl(prefix, 0, alLen(prefix), 0)
	negPath := alCat(tmpDir, "/", name, "_neg.lean")
	txt := alCat(prefix, xalJoin(negLines, "\n"), "\n")
	want := xalStSeqLines(alWrap((base + 1)), xalProperListLen(negLines), nil)
	writeFile(negPath, txt)
	return []any{negPath, want}
}

// Evaluates a negative theorem run result `nx` against expected error lines `want`,
// returning (vec ok detail): ok iff the kernel reports an error on EVERY negative line and on NO other line.
func xalStFidEvalNeg(nx any, want any) any {
	nout := alCat(nth(1, nx), nth(2, nx))
	got := xalStErrLines(nout)
	ok := alAnd(
		(!(alHead(nx) == 0)),
		func() any {
			return alAnd(
				xalStSublistP(want, got),
				func() any {
					return alAnd(xalStSublistP(got, want), func() any { return xalStErrKindsOk(nout) })
				},
			)
		},
	)
	return []any{
		ok,
		func() any { if alTruthy(ok) { return alCat("refused=", alStr(xalProperListLen(want))) }; return alCat("neg_rc=", alStr(alHead(nx)), " expected_error_lines=", alStr(want), " got=", alStr(got), " neg_out=", nout) }(),
	}
}

// Prepares the positive and paired-negative Lean files testing runtime-observed `sym`, `int`, `str`, `sub`, and map-key fidelity.
// !caps: !fs
func xalStPrepModelFidelity(leanBin any, tmpDir any, usePre any) any {
	if (leanBin == nil) {
		return []any{alSym("skip")}
	} else {
		src := alCat("(defun f-sym (s) (sym s))\n", "(defun f-int (s) (int s))\n", "(defun f-ston (s) (string-to-number s))\n", "(defun f-str (x) (str x))\n", "(defun f-sub (s i j) (sub s i j))\n", "(defun f-sym-eq () (equal (sym \"ABC\") 'abc))\n", "(defun f-symstr () (symbol-to-string (sym \"ABC\")))\n", "(defun f-pr () (str (list 1 2)))\n", "(def mkey () (map-get (map (map 1 2 3 4) 'found) (map 3 4 1 2)))\n", "(def mlen () (map-len (map-put (map-put (map) (map 1 2 3 4) 'a) (map 3 4 1 2) 'b)))\n", "(def masc () (assoc (map 3 4 1 2) (list (cons (map 1 2 3 4) 'v))))\n", "(def mhas () (if (map-has (map (map 1 2 3 4) 1) (map 3 4 1 2)) 'yes 'no))\n", "(def mmem () (member (map 3 4 1 2) (list 7 (map 1 2 3 4) 9)))\n", "(def mdel () (map-len (map-del (map (map 1 2 3 4) 'a) (map 3 4 1 2))))\n")
		pres := xalParseLisp(src)
		if (alHead(pres) == nil) {
			return []any{alSym("done"), nil, alTail(pres)}
		} else {
			ok, leanCode, _, _ := xalTranslateProgramOpts(alTail(pres), "FidTest", usePre)
			if (ok == nil) {
				return []any{alSym("done"), nil, leanCode}
			} else {
				scoped := alCat(leanCode, xalStLeanModelScope("FidTest"))
				tab := xalStFidTable()
				posPath := alCat(tmpDir, "/fid_pos.lean")
				posLean := alCat(scoped, "\ntheorem st_fid_ext : FidTest.f_sym_eq = FidTest.aTrue ∧ FidTest.f_symstr = .str \"abc\" ∧ FidTest.f_pr = .str \"(1 2)\" := by first | model_decide | (simp [FidTest.f_sym_eq, FidTest.f_symstr, FidTest.f_pr] <;> model_decide)\n", xalStFidPosChecks(), "\n-- TRUE counterparts of every negative below (same tactic): the negatives fail only because they are false\n", xalJoin(xalStFidPosLines(tab), "\n"), "\n")
				noSorrySrc := (!(alTruthy(xalStrContainsP(posLean, "sorry"))))
				negPrep := xalStFidPrepNeg(tmpDir, "fid", scoped, xalStFidNegLines(tab))
				negPath := alAt(negPrep, 0)
				want := alAt(negPrep, 1)
				writeFile(posPath, posLean)
				return []any{
					alSym("run"),
					[]any{[]any{"fid_pos", posPath}, []any{"fid_neg", negPath}},
					[]any{posPath, negPath, want, noSorrySrc},
				}
			}
		}
	}
}

// Verifies positive fidelity proofs pass Lean and every old wrong assertion is refuted on its exact line.
// !caps: (!io !exec)
func xalStFinishModelFidelity(leanBin any, tmpDir any, prep any, resMap any, usePre any) any {
	tag := alAt(prep, 0)
	if alEq(tag, alSym("skip")) {
		return xalStSkip("model-fidelity-lean4")
	} else if alEq(tag, alSym("done")) {
		return xalStReport("model-fidelity-lean4", alAt(prep, 1), alAt(prep, 2))
	} else {
		st := alAt(prep, 2)
		posPath := alAt(st, 0)
		negPath := alAt(st, 1)
		want := alAt(st, 2)
		noSorrySrc := alAt(st, 3)
		px := xalStGetLeanRes(leanBin, tmpDir, resMap, "fid_pos", posPath, usePre)
		nx := xalStGetLeanRes(leanBin, tmpDir, resMap, "fid_neg", negPath, usePre)
		nr := xalStFidEvalNeg(nx, want)
		prc := nth(0, px)
		pout := nth(1, px)
		perr := nth(2, px)
		noSorryAx := xalStNoSorryAxP(pout, perr)
		noWarn := xalStNoWarnP(pout, perr)
		pass := alAnd(
			(prc == 0),
			func() any {
				return alAnd(
					alAt(nr, 0),
					func() any {
						return alAnd(noSorrySrc, func() any { return alAnd(noSorryAx, func() any { return noWarn }) })
					},
				)
			},
		)
		return xalStReport(
			"model-fidelity-lean4",
			pass,
			func() any { if alTruthy(pass) { return alCat("exit=0 sorry=0 old_wrong_values_each_refused (true counterparts proved) ", alAt(nr, 1)) }; return alCat("pos_rc=", alStr(prc), " pos_err=", perr, " pos_out=", pout, " ", alAt(nr, 1)) }(),
		)
	}
}

// t iff the program translates and the emitted Lean contains `needle` ("" = any).
func xalStTranslatesWithP(forms any, mod any, needle any) any {
	ok, leanCode, _, _ := xalTranslateProgram(forms, mod)
	if (ok == nil) {
		return nil
	} else {
		return xalStrContainsP(leanCode, needle)
	}
}

// Reader parity + fail-closed constructor forms (no lean needed).
// Corpus of tricky Alien syntax (bar-escaped symbols, strings, dotted pairs, vectors, comments) for reader parity checks.
func xalStReaderCorpus() any {
	return []any{
		"(eq (quote |\"|) (quote |\"|))",
		"'|a b| '|a\\|b| |Mixed Case|",
		"\"x\\qy\\n\" \"tab\\there\" \"\"",
		"(a . b) (a b . c) (a |.| b)",
		"#(1 2 #(3)) '#(a)",
		"; comment with |bar and \"quote\n (x) ; trailing",
		"ABC aBc 'XyZ",
		"'''x ''(a)",
		"-5 +5 007 - -x 1/2 1e 1. .5 0x1f a.b e5",
		"'|1.5| '|-0.0| '|nil| '|| (quote |t|)",
	}
}

// Corpus of float literals (bare, quoted, nested in vectors/pairs) that `xal-parse-lisp` must reject.
func xalStReaderFloatBad() any {
	return []any{"1.5", "-0.0", "'(a 1e5)", "#(1 2.5e3)", "(f (list 2E-3 +1.25 1.0e+22))", "'(a . 1.5)"}
}

// Verifies `xal-parse-lisp` returns ASTs `equal` to the compiler's builtin `parse-lisp` on every corpus snippet.
func xalStReaderAllAgreeP(srcs XalStrlist) bool {
	return xalListAllP(
		func(s any) any {
			r := xalParseLisp(s)
			return alAnd(alHead(r), func() any { return alEqual(alTail(r), parseLisp(s)) })
		},
		srcs,
	)
}

// Offline self-test verifying reader parity with `parse-lisp`, bar-escaped symbol extraction, and f64 literal rejection.
// !caps: !io
func xalStReaderParity() any {
	agree := xalStReaderAllAgreeP(xalStReaderCorpus())
	badRej := xalStAllParseFailP(xalStReaderFloatBad())
	r1 := xalParseLisp("(eq (quote |\"|) (quote |\"|))")
	eqForm := alHead(alTail(r1))
	twoArgs := (xalProperListLen(alTail(eqForm)) == 2)
	qsym := alHead(alTail(alHead(alTail(eqForm))))
	symOk := alEqual(alStr(qsym), "\"")
	r2 := xalParseLisp("'|a\\|b|")
	escOk := alEqual(alStr(alHead(alTail(alHead(alTail(r2))))), "a|b")
	r3 := xalParseLisp("(def f (x) (if (eq (quote |\"|) (quote |\"|)) 111 222))")
	leanOk := func() any { if alTruthy(alHead(r3)) { return xalStTranslatesWithP(alTail(r3), "RdrTest", "(aEq (AVal.sym \"\\\"\") (AVal.sym \"\\\"\"))") }; return nil }()
	pass := alAnd(
		agree,
		func() any {
			return alAnd(
				badRej,
				func() any {
					return alAnd(
						twoArgs,
						func() any {
							return alAnd(symOk, func() any { return alAnd(escOk, func() any { return leanOk }) })
						},
					)
				},
			)
		},
	)
	return xalStReport(
		"reader-parity-parse-lisp",
		pass,
		func() any { if alTruthy(pass) { return alCat("corpus=", alStr(xalProperListLen(xalStReaderCorpus())), " agrees with builtin parse-lisp; |\"| and |a\\|b| symbols; float literals rejected") }; return alCat("agree=", func() any { if alTruthy(agree) { return "t" }; return "nil" }(), " bad_rej=", func() any { if alTruthy(badRej) { return "t" }; return "nil" }(), " two_args=", func() any { if alTruthy(twoArgs) { return "t" }; return "nil" }(), " sym=", func() any { if alTruthy(symOk) { return "t" }; return "nil" }(), " esc=", func() any { if alTruthy(escOk) { return "t" }; return "nil" }(), " lean=", func() any { if alTruthy(leanOk) { return "t" }; return "nil" }()) }(),
	)
}

// Offline self-test confirming the Lean kernel-output gate rejects every compiler-trust escape hatch, not only sorry.
// !caps: !io
func xalStKernelTrustReject() any {
	clean := xalStNoSorryAxP("'st_ok' does not depend on any axioms\n", "")
	sorryRej := (!(alTruthy(xalStNoSorryAxP("'st_bad' depends on axioms: [sorryAx]\n", ""))))
	natRej := (!(alTruthy(xalStNoSorryAxP("'st_bad' depends on axioms: [st_bad._native.decide.ax_1_1]\n", ""))))
	ndRej := (!(alTruthy(xalStNoSorryAxP("", "'st_bad' depends on axioms: [st_bad._native.native_decide.ax_1_1]\n"))))
	orbRej := (!(alTruthy(xalStNoSorryAxP("'st_bad' depends on axioms: [Lean.ofReduceBool]\n", ""))))
	tcRej := (!(alTruthy(xalStNoSorryAxP("'st_bad' depends on axioms: [Lean.trustCompiler]\n", ""))))
	allowOk := xalStNoSorryAxP("'st_ok' depends on axioms: [propext,\n Classical.choice,\n Quot.sound]\n", "")
	otherRej := (!(alTruthy(xalStNoSorryAxP("'st_bad' depends on axioms: [propext, Evil.ax]\n", ""))))
	pass := alAnd(
		clean,
		func() any {
			return alAnd(
				sorryRej,
				func() any {
					return alAnd(
						natRej,
						func() any {
							return alAnd(
								ndRej,
								func() any {
									return alAnd(
										orbRej,
										func() any {
											return alAnd(tcRej, func() any { return alAnd(allowOk, func() any { return otherRej }) })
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
	return xalStReport(
		"kernel-trust-axioms-rejected",
		pass,
		func() any { if alTruthy(pass) { return "sorryAx, _native.decide, native_decide, ofReduceBool and trustCompiler rejected; only propext/Classical.choice/Quot.sound allowed" }; return alCat("clean=", func() any { if alTruthy(clean) { return "t" }; return "nil" }(), " sorry=", func() any { if alTruthy(sorryRej) { return "t" }; return "nil" }(), " native=", func() any { if alTruthy(natRej) { return "t" }; return "nil" }(), " native_decide=", func() any { if alTruthy(ndRej) { return "t" }; return "nil" }(), " ofReduceBool=", func() any { if alTruthy(orbRej) { return "t" }; return "nil" }(), " trustCompiler=", func() any { if alTruthy(tcRej) { return "t" }; return "nil" }(), " allowlist=", func() any { if alTruthy(allowOk) { return "t" }; return "nil" }(), " other_axiom=", func() any { if alTruthy(otherRej) { return "t" }; return "nil" }()) }(),
	)
}

// Offline self-test confirming bare nullary ADT constructors fail closed in expression position while `(None)` works.
// !caps: !io
func xalStBareCtorReject() any {
	bad := []any{
		"(data Opt (Some (v i64)) None) (def m () (str None))",
		"(data Opt (Some (v i64)) None) (def m () (match None ((Some z) z) (None 0)))",
		"(data Opt (Some (v i64)) None) (def m () (equal None None))",
		"(data Opt (Some (v i64)) None) (def m () (list None (Some 1)))",
	}
	good := xalParseLisp("(data Opt (Some (v i64)) None) (def m () (str (None))) (def n () (match (None) ((Some z) z) (None 0)))")
	goodOk := func() any { if alTruthy(alHead(good)) { return xalStTranslatesWithP(alTail(good), "BareTest", "") }; return nil }()
	rej := xalStAllRejectedP(bad)
	pass := alAnd(rej, func() any { return goodOk })
	return xalStReport(
		"bare-nullary-ctor-fail-closed",
		pass,
		func() any { if alTruthy(pass) { return "bare nullary constructor in expression position rejected (function value at runtime); (None) and the pattern None accepted" }; return alCat("rejected=", func() any { if alTruthy(rej) { return "t" }; return "nil" }(), " good=", func() any { if alTruthy(goodOk) { return "t" }; return "nil" }()) }(),
	)
}

// One negative source per primitive name: a call with the parameter list `params` (also the argument list) when
// `call` is true, else a bare reference as a value.
// local
func xalStNativePrimSrcs(ops []string, call bool, params string, acc []string) []string {
	if (ops == nil) {
		return acc
	} else {
		return xalStNativePrimSrcs(
			alTail(ops),
			call,
			params,
			alCons(func() any { if alTruthy(call) { return alCat("(def f (", params, ") (", alHead(ops), " ", params, "))") }; return alCat("(def g () ", alHead(ops), ")") }(), acc),
		)
	}
}

// Offline self-test confirming every native byte/word primitive without a Lean model fails closed in call and in value
// position (a first-class reference would otherwise extract to an unbound or user-aliased Lean name), while a local
// binding that reuses a primitive's name is still an ordinary variable. A constrained generic returning a native byte
// scan's i64 as its type variable fails in the T9C audit itself, with the trait error.
// !caps: !io
func xalStNativePrimReject() any {
	ops := []any{
		"bytes-find-non-ascii",
		"bytes-find-html-special",
		"u8-vec-copy-str",
		"u8-vec-copy-str-2d",
		"u8-vec-blit-2d",
		"strbuf-push-backref!",
		"bytes-f64-at",
		"bytes-f32-at",
		"bytes-f64be-at",
		"bytes-ascii-upcase",
		"bytes-ascii-downcase",
		"strbuf-push-f64!",
		"strbuf-push-f32!",
	}
	ops4 := []any{"bytes-xxh32", "bytes-xxh64", "bytes-xxh64-low"}
	ops1 := []any{"f64->bits", "bits->f64"}
	calls := xalStNativePrimSrcs(
		ops,
		true,
		"a b",
		xalStNativePrimSrcs(ops4, true, "s a b k", xalStNativePrimSrcs(ops1, true, "a", nil)),
	)
	values := xalStNativePrimSrcs(
		ops,
		nil,
		"",
		xalStNativePrimSrcs(ops4, nil, "", xalStNativePrimSrcs(ops1, nil, "", nil)),
	)
	alias := []any{
		"(def bytes_ascii_upcase () 42) (def h () bytes-ascii-upcase)",
		"(def h ((xs (list i64))) -> (list i64) (cons bytes-f64-at xs))",
	}
	good := xalParseLisp("(def ok-p (bytes-f64-at) bytes-f64-at) (def ok-l () (let ((fxmulhi 3)) (+ fxmulhi 1)))")
	goodOk := func() any { if alTruthy(alHead(good)) { return xalStTranslatesWithP(alTail(good), "NativeOk", "") }; return nil }()
	needle := "No Lean model for native primitive "
	callRej := xalStAllRejectedWithP(calls, needle)
	valRej := xalStAllRejectedWithP(append(values, alias), needle)
	sh := "(trait (Sh a) (shw ((x a)) -> str)) (impl (Sh i64) (def shw ((x i64)) -> str \"i\")) (def (bad (a Sh)) ((x a) (s str)) -> a "
	t9cRej := alAnd(
		xalStAllRejectedWithP(
			[]any{
				alCat(sh, "(bytes-find-byte s 0 60))"),
				alCat(sh, "(bytes-find-html-special s 0))"),
				alCat(sh, "(crc32-ieee-str 0 s 0 0))"),
				alCat(sh, "(crc32-ieee-u8-vec 0 (u8-vec-make 0 0) 0 0))"),
				alCat(sh, "(adler32-update 1 s 0 0))"),
				alCat(sh, "(adler32-combine 1 1 0))"),
				alCat(sh, "(u8-vec-u16-at (u8-vec-make 8 0) 0))"),
				alCat(sh, "(u8-vec-u32-at (u8-vec-make 8 0) 0))"),
				alCat(sh, "(u8-vec-u56-at (u8-vec-make 8 0) 0))"),
			},
			"Trait error: return in constrained generic bad expected a, got i64",
		),
		func() any {
			return xalStAllRejectedWithP(
				[]any{
					alCat(sh, "(u8-vec-set-u16 (u8-vec-make 8 0) 0 1))"),
					alCat(sh, "(u8-vec-set-u32 (u8-vec-make 8 0) 0 1))"),
					alCat(sh, "(u8-vec-set-u56 (u8-vec-make 8 0) 0 1))"),
					alCat(sh, "(u8-vec-copy (u8-vec-make 8 0) 0 (u8-vec-make 8 0) 0 0))"),
					alCat(sh, "(u8-vec-fill (u8-vec-make 8 0) 0 0 0))"),
				},
				"Trait error: return in constrained generic bad expected a, got u8-vec",
			)
		},
	)
	pass := alAnd(
		callRej,
		func() any {
			return alAnd(valRej, func() any { return alAnd(goodOk, func() any { return t9cRej }) })
		},
	)
	return xalStReport(
		"native-primitive-fail-closed",
		pass,
		func() any { if alTruthy(pass) { return alCat("15 unmodeled native primitives rejected in call and value position; bound locals with their names accepted; ", "i64 byte-scan results returned as a type variable fail the T9C audit") }; return alCat("calls=", func() any { if alTruthy(callRej) { return "t" }; return "nil" }(), " values=", func() any { if alTruthy(valRej) { return "t" }; return "nil" }(), " good=", func() any { if alTruthy(goodOk) { return "t" }; return "nil" }(), " t9c=", func() any { if alTruthy(t9cRej) { return "t" }; return "nil" }()) }(),
	)
}

// Findings HIGH-1 (data-constructor representation), HIGH-2 (typed i64 range), LOW (bare nullary constructor).
// Every expected value was observed from the COMPILED runtime (build/alien --run); the runtime's numeric ADT tag ids
// (printed as numbers, compilation dependent) are unmodelled, and out-of-range typed i64 values trap (-> AVal.err).
// Paired fidelity table pinning opaque ADT tags, 61/64-bit typed i64 overflow guards, injective tags, and bigint literal shifts.
func xalStSound2Entries() any {
	td := xalStFidTacDecide()
	tagv := "Fid2.AVal.vec [.err \"__data_3:opt:some\", .int 5]"
	ovf := "Fid2.aUnmodelled \"vec-ref-err\" (.pair (.err \"i64-range\") (.int 1))"
	return []any{
		xalStFidEntry(
			"data_str",
			"Fid2.dstr",
			".str \"(#(__data_3:opt:some 5) #(__data_3:opt:none) #(__struct_pt 1 2))\"",
			alCat("Fid2.aUnmodelled \"str\" (Fid2.aList [", tagv, ", .vec [.err \"__data_3:opt:none\"], .rawStruct 0 \"__struct_pt\" [.int 1, .int 2]])"),
			td,
		),
		xalStFidEntry(
			"data_tag",
			"Fid2.dtag",
			".sym \"__data_3:opt:some\"",
			alCat("Fid2.aUnmodelled \"vec-ref-err\" (.pair (", tagv, ") (.int 0))"),
			td,
		),
		xalStFidEntry("i64_ret_ovf", "Fid2.fovf", ".int 1152921504606846976", ".err \"i64-range\"", td),
		xalStFidEntry(
			"i64_param_ovf",
			"Fid2.fnegovf",
			".int (-1152921504606846977)",
			".err \"i64-range\"",
			td,
		),
		xalStFidEntry("raw_struct_ovf", "Fid2.prawovf", ".int 9223372036854775808", ovf, td),
		xalStFidEntry("mixed_struct_ovf", "Fid2.mixovf", ".int 1152921504606846976", ovf, td),
		xalStFidEntry("struct_with_ovf", "Fid2.mixwith", ".int 1152921504606846976", ovf, td),
		xalStFidEntry("data_ctor_ovf", "Fid2.optovf", ".int 0", ".err \"i64-range\"", td),
		xalStFidEntry("tag_collision_equal", "Fid2.tce", "Fid2.aTrue", ".nil", td),
		xalStFidEntry("tag_collision_match", "Fid2.tcm", ".int 1", ".int 0", td),
		xalStFidEntry("fxshl_big_equal", "Fid2.fsl", ".nil", "Fid2.aTrue", td),
		xalStFidEntry("fxshl_big_val", "Fid2.fsl2", ".err \"not-fixnum\"", ".int 2", td),
		xalStFidEntry("fxshr_big_val", "Fid2.fsr", ".err \"not-fixnum\"", ".int 4", td),
		xalStFidEntry("fxshl_negbig_val", "Fid2.fsn", ".err \"not-fixnum\"", ".int 0", td),
		xalStFidEntry("fxshl_big_if", "Fid2.fsb", ".int 8", ".int 7", td),
		xalStFidEntry("fxshl_big_null", "Fid2.fsnull", "Fid2.aTrue", ".nil", td),
		xalStFidEntry("match_fall_if", "(Fid2.mfall (.int 42))", ".int 100", ".int 200", td),
		xalStFidEntry("match_fall_null", "(Fid2.mfallnull (.int 42))", ".nil", "Fid2.aTrue", td),
		xalStFidEntry(
			"equal_f64_nan",
			"(Fid2.aEqual (.float 0x7FF8000000000000) (.float 0x7FF8000000000000))",
			".nil",
			"(Fid2.aUnmodelled \"equal-nan\" (.pair (.float 0x7FF8000000000000) (.float 0x7FF8000000000000)))",
			td,
		),
		xalStFidEntry(
			"equal_f32v_nan",
			"(Fid2.aEqual (.f32vec [0x7FC00000]) (.f32vec [0x7FC00000]))",
			".nil",
			"(Fid2.aUnmodelled \"equal-nan\" (.pair (.f32vec [0x7FC00000]) (.f32vec [0x7FC00000])))",
			td,
		),
		xalStFidEntry(
			"map_get_nan",
			"(Fid2.aMapGet (.map [(.float 0x7FF8000000000000, .int 1)]) (.float 0x7FF8000000000000))",
			".nil",
			"(Fid2.aUnmodelled \"map-get-nan\" (.pair (.map [(.float 0x7FF8000000000000, .int 1)]) (.float 0x7FF8000000000000)))",
			td,
		),
		xalStFidEntry(
			"map_has_nan",
			"(Fid2.aMapHas (.map [(.float 0x7FF8000000000000, .int 1)]) (.float 0x7FF8000000000000))",
			".nil",
			"(Fid2.aUnmodelled \"map-has-nan\" (.pair (.map [(.float 0x7FF8000000000000, .int 1)]) (.float 0x7FF8000000000000)))",
			td,
		),
		xalStFidEntry(
			"assoc_nan",
			"(Fid2.aAssoc (.float 0x7FF8000000000000) (Fid2.aList [.pair (.float 0x7FF8000000000000) (.int 1)]))",
			".nil",
			"(Fid2.aUnmodelled \"assoc-nan\" (.pair (.float 0x7FF8000000000000) (Fid2.aList [.pair (.float 0x7FF8000000000000) (.int 1)])))",
			td,
		),
		xalStFidEntry(
			"member_nan",
			"(Fid2.aMember (.float 0x7FF8000000000000) (Fid2.aList [.float 0x7FF8000000000000]))",
			".nil",
			"(Fid2.aUnmodelled \"member-nan\" (.pair (.float 0x7FF8000000000000) (Fid2.aList [.float 0x7FF8000000000000])))",
			td,
		),
		xalStFidEntry(
			"vec_lit_quoted",
			"(Fid2.veclit (.int 5))",
			".vec [.int 6, .int 2]",
			".vec [Fid2.aList [.sym \"+\", .sym \"x\", .int 1], .int 2]",
			td,
		),
		xalStFidEntry(
			"member_data_tag",
			"(Fid2.aMember (.vec [.int 402664, .int 5]) (Fid2.aList [.vec [.err \"__data_3:opt:some\", .int 5]]))",
			".nil",
			"(Fid2.aUnmodelled \"member-data-tag\" (.pair (.vec [.int 402664, .int 5]) (Fid2.aList [.vec [.err \"__data_3:opt:some\", .int 5]])))",
			td,
		),
		xalStFidEntry(
			"assoc_data_tag",
			"(Fid2.aAssoc (.vec [.int 402664, .int 5]) (Fid2.aList [.pair (.vec [.err \"__data_3:opt:some\", .int 5]) (.int 42)]))",
			".nil",
			"(Fid2.aUnmodelled \"assoc-data-tag\" (.pair (.vec [.int 402664, .int 5]) (Fid2.aList [.pair (.vec [.err \"__data_3:opt:some\", .int 5]) (.int 42)])))",
			td,
		),
		xalStFidEntry(
			"map_get_data_tag",
			"(Fid2.aMapGet (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5]))",
			".nil",
			"(Fid2.aUnmodelled \"map-get-data-tag\" (.pair (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5])))",
			td,
		),
		xalStFidEntry(
			"map_get_or_data_tag",
			"(Fid2.aMapGetOr (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5]) (.int 99))",
			".int 99",
			"(Fid2.aUnmodelled \"map-get-or-data-tag\" (.pair (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5])))",
			td,
		),
		xalStFidEntry(
			"map_has_data_tag",
			"(Fid2.aMapHas (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5]))",
			".nil",
			"(Fid2.aUnmodelled \"map-has-data-tag\" (.pair (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5])))",
			td,
		),
		xalStFidEntry(
			"map_put_data_tag",
			"(Fid2.aMapPut (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5]) (.int 2))",
			"(.map [(.vec [.int 402664, .int 5], .int 2), (.vec [.err \"__data_3:opt:some\", .int 5], .int 1)])",
			"(Fid2.aUnmodelled \"map-put-data-tag\" (.pair (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.pair (.vec [.int 402664, .int 5]) (.int 2))))",
			td,
		),
		xalStFidEntry(
			"map_del_data_tag",
			"(Fid2.aMapDel (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5]))",
			"(.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)])",
			"(Fid2.aUnmodelled \"map-del-data-tag\" (.pair (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5])))",
			td,
		),
		xalStFidEntry(
			"adt_guard_corrupt_arity",
			"(Fid2.aBool (Fid2.aIsDataTag \"__data_3:opt:some\" (.vec [.err \"__data_3:opt:some\"])))",
			".nil",
			"Fid2.aTrue",
			td,
		),
		xalStFidEntry(
			"adt_guard_forged_int",
			"(Fid2.aBool (Fid2.aIsDataTag \"__data_3:opt:some\" (.vec [.int 402664, .int 5])))",
			".nil",
			"(Fid2.aBool (Fid2.aIsUnmodelledTag \"data:__data_3:opt:some\" (.vec [.int 402664, .int 5])))",
			td,
		),
		xalStFidEntry(
			"sym_bar_upper",
			"(Fid2.aStr (Fid2.aList [.sym \"Foo\"]))",
			".str \"(Foo)\"",
			".str \"(|Foo|)\"",
			td,
		),
	}
}

// Positive-only theorems confirming valid ADT equality/matching, in-range i64 values, raw structs, and `_` identifiers.
func xalStSound2Plain() any {
	td := xalStFidTacDecide()
	return []any{
		[]any{"data_eq", "Fid2.deq", "Fid2.aTrue", td},
		[]any{"data_ne", "Fid2.dne", ".nil", td},
		[]any{"data_len", "Fid2.dlen", "Fid2.aList [.int 2, .int 1, Fid2.aTrue]", td},
		[]any{"data_match", "Fid2.dmatch", ".int 5", td},
		[]any{"data_match_none", "Fid2.dmatch2", ".int 0", td},
		[]any{"i64_ok", "Fid2.fok", ".int 6", td},
		[]any{"tag_collision_match2", "Fid2.tcm2", ".int 1", td},
		[]any{"underscore_ident", "Fid2.usc", ".int 7", td},
		[]any{"i64_min_ok", "Fid2.fmin", ".int (-1152921504606846975)", td},
		[]any{"no_ret_annot_no_ret_check", "Fid2.gnr", ".int 1152921504606846976", td},
		[]any{"raw_struct_2p60_ok", "Fid2.praw", ".int 1152921504606846976", td},
		[]any{"raw_struct_with_i64max_ok", "Fid2.ptwith", ".int 9223372036854775807", td},
		[]any{"reader_bar_quote", "Fid2.rdr", "Fid2.aTrue", td},
	}
}

// Renders `theorem pos2_<name>` lines from the plain soundness2 positive theorem table.
func xalStSound2PlainLines(items any) any {
	if (items == nil) {
		return nil
	} else {
		e := alHead(items)
		return alCons(alCat("theorem pos2_", alAt(e, 0), " : ", alAt(e, 1), " = ", alAt(e, 2), " := by ", alAt(e, 3)), xalStSound2PlainLines(alTail(items)))
	}
}

// Prepares the positive and negative Lean files testing ADT tag opacity, i64 range guards, and literal bigint shifts.
// !caps: !fs
func xalStPrepSoundness2(leanBin any, tmpDir any, usePre any) any {
	if (leanBin == nil) {
		return []any{alSym("skip")}
	} else {
		src := alCat("(data Opt (Some (v i64)) None)\n", "(struct pt (x i64) (y i64))\n", "(struct mix (x i64) (s str))\n", "(def f ((x i64)) -> i64 (+ x 1))\n", "(def idf ((x i64)) -> i64 x)\n", "(def g ((x i64)) (+ x 1))\n", "(def dstr () (str (list (Some 5) (None) (make-pt 1 2))))\n", "(def dtag () (vec-ref (Some 5) 0))\n", "(def deq () (equal (Some 5) (Some 5)))\n", "(def dne () (equal (Some 5) (None)))\n", "(def dlen () (list (vec-len (Some 5)) (vec-len (None)) (vecp (Some 5))))\n", "(def dmatch () (match (Some 5) ((Some z) z) ((None) 0)))\n", "(def dmatch2 () (match (None) ((Some z) z) ((None) 0)))\n", "(def fovf () (f 1152921504606846975))\n", "(def fok () (f 5))\n", "(def fmin () (f -1152921504606846976))\n", "(def fnegovf () (idf -1152921504606846977))\n", "(def gnr () (g 1152921504606846975))\n", "(def praw () (pt-x (make-pt 1152921504606846976 1)))\n", "(def prawovf () (pt-x (make-pt 9223372036854775808 1)))\n", "(def mixovf () (mix-x (make-mix 1152921504606846976 \"a\")))\n", "(def mixwith () (mix-x (mix-with-x (make-mix 1 \"a\") 1152921504606846976)))\n", "(def ptwith () (pt-x (pt-with-x (make-pt 1 1) 9223372036854775807)))\n", "(def optovf () (match (Some 1152921504606846976) ((Some z) z) ((None) 0)))\n", "(def rdr () (eq (quote |\"|) (quote |\"|)))\n", "(data a_b (c))\n(data a (b_c))\n", "(def tce () (equal (c) (b_c)))\n(def isc (x) (match x ((c) 1) (_ 0)))\n(def tcm () (isc (b_c)))\n(def tcm2 () (isc (c)))\n", "(def fsl () (equal (fxshl 1 1152921504606846977) 2))\n(def fsl2 () (fxshl 1 1152921504606846977))\n", "(def fsr () (fxshr 8 1152921504606846977))\n(def fsn () (fxshl 1 -1152921504606846977))\n", "(def fsb () (if (fxshl 1 1152921504606846977) 7 8))\n(def fsnull () (null (fxshl 1 1152921504606846977)))\n", "(def _ (x) x)\n(def usc () (_ 7))\n", "(def mfall (x) (if (match x (1 10)) 100 200))\n", "(def mfallnull (x) (null (match x (1 10))))\n", "(def veclit (x) #((+ x 1) 2))\n")
		pres := xalParseLisp(src)
		if (alHead(pres) == nil) {
			return []any{alSym("done"), nil, alTail(pres)}
		} else {
			ok, leanCode, _, _ := xalTranslateProgramOpts(alTail(pres), "Fid2", usePre)
			if (ok == nil) {
				return []any{alSym("done"), nil, leanCode}
			} else {
				scoped := alCat(leanCode, xalStLeanModelScope("Fid2"))
				tab := xalStSound2Entries()
				posPath := alCat(tmpDir, "/sound2_pos.lean")
				posLean := alCat(scoped, "\n-- TRUE statements (runtime-observed values), same tactic as the negatives\n", xalJoin(xalStSound2PlainLines(xalStSound2Plain()), "\n"), "\n", xalJoin(xalStFidPosLines(tab), "\n"), "\n", "-- R29: aPrint has no depth-256 vector truncation (length at depth 257 is 772, matching rt_b_format_sexp).\n", "def mkNestR29 : Nat -> Fid2.AVal | 0 => .int 0 | n + 1 => .vec [mkNestR29 n]\n", "theorem pos2_print_nest_len (n : Nat) : (Fid2.aPrint (mkNestR29 n)).utf8ByteSize = 3 * n + 1 := by\n", "  induction n with\n", "  | zero => simp [mkNestR29, Fid2.aPrint]; decide\n", "  | succ k ih =>\n", "    have h1 : \"#(\".utf8ByteSize = 2 := by decide\n", "    have h2 : \")\".utf8ByteSize = 1 := by decide\n", "    simp [mkNestR29, Fid2.aPrint, Fid2.aPrintItems, Fid2.aPrintItemsTail, String.utf8ByteSize_append, ih, h1, h2]; omega\n", "theorem pos2_print_depth_257 : (Fid2.aPrint (mkNestR29 257)).utf8ByteSize = 772 := by\n", "  simpa using pos2_print_nest_len 257\n", "#print axioms pos_data_str\n#print axioms pos_i64_ret_ovf\n#print axioms pos2_data_match\n#print axioms pos2_print_depth_257\n")
				noSorrySrc := (!(alTruthy(xalStrContainsP(posLean, "sorry"))))
				negPrep := xalStFidPrepNeg(tmpDir, "sound2", scoped, xalStFidNegLines(tab))
				negPath := alAt(negPrep, 0)
				want := alAt(negPrep, 1)
				writeFile(posPath, posLean)
				return []any{
					alSym("run"),
					[]any{[]any{"sound2_pos", posPath}, []any{"sound2_neg", negPath}},
					[]any{posPath, negPath, want, noSorrySrc},
				}
			}
		}
	}
}

// Evaluates the Lean kernel results for the soundness2 positive proofs and paired negative refutations.
// !caps: (!io !exec)
func xalStFinishSoundness2(leanBin any, tmpDir any, prep any, resMap any, usePre any) any {
	tag := alAt(prep, 0)
	if alEq(tag, alSym("skip")) {
		return xalStSkip("soundness-data-i64-lean4")
	} else if alEq(tag, alSym("done")) {
		return xalStReport("soundness-data-i64-lean4", alAt(prep, 1), alAt(prep, 2))
	} else {
		st := alAt(prep, 2)
		posPath := alAt(st, 0)
		negPath := alAt(st, 1)
		want := alAt(st, 2)
		noSorrySrc := alAt(st, 3)
		px := xalStGetLeanRes(leanBin, tmpDir, resMap, "sound2_pos", posPath, usePre)
		nx := xalStGetLeanRes(leanBin, tmpDir, resMap, "sound2_neg", negPath, usePre)
		nr := xalStFidEvalNeg(nx, want)
		prc := nth(0, px)
		pout := nth(1, px)
		perr := nth(2, px)
		noSorryAx := xalStNoSorryAxP(pout, perr)
		noWarn := xalStNoWarnP(pout, perr)
		pass := alAnd(
			(prc == 0),
			func() any {
				return alAnd(
					alAt(nr, 0),
					func() any {
						return alAnd(noSorrySrc, func() any { return alAnd(noSorryAx, func() any { return noWarn }) })
					},
				)
			},
		)
		return xalStReport(
			"soundness-data-i64-lean4",
			pass,
			func() any { if alTruthy(pass) { return alCat("exit=0 sorry=0 true runtime values proved; old false statements each refused: ", alAt(nr, 1)) }; return alCat("pos_rc=", alStr(prc), " pos_err=", perr, " pos_out=", pout, " ", alAt(nr, 1)) }(),
		)
	}
}

// Prepares offline `->>` rejection checks and a live Lean kernel test verifying `->>` expansion and `cond` semantics.
// !caps: !fs
func xalStPrepThread(leanBin any, tmpDir any, usePre any) any {
	badOk := xalStAllRejectedP(
		[]any{
			"(def b1 () (->>))",
			"(def b2 () (->> 1 42))",
			"(def b3 () (->> 1 quote))",
			"(def b4 () (->> 1 (let ((x 2)) x)))",
			"(def b5 () (->> 1 (->> 2)))",
			"(def b6 () (->> 1 (nil 2)))",
			"(def b7 () (->> 1 (42 2)))",
			"(def b8 () (->> 1 (+ 2) . 3))",
			"(def b9 () (->> 1 t))",
			"(def b10 (x) (case x ((1 . 2) 1) (else 0)))",
		},
	)
	impRes := func() any {
		pr := xalParseLisp("(def b8 () (->> 1 (+ 2) . 3))")
		if alTruthy(alHead(pr)) {
			ok, msg, _, _ := xalTranslateProgram(alTail(pr), "ImpTest")
			return alAnd((ok == nil), func() any { return xalStrContainsP(msg, "Malformed ->>") })
		} else {
			return nil
		}
	}()
	cqOk := func() any {
		pr := xalParseLisp("(def cq (x) (case x (quote (->> 1 (+ 2))) (else 0)))")
		if alTruthy(alHead(pr)) {
			ok, _, _, _ := xalTranslateProgram(alTail(pr), "CaseQuoteThread")
			return (!(ok == nil))
		} else {
			return nil
		}
	}()
	src := alCat("(module mt (export run)\n", "  (def add1 ((n i64)) -> i64 (+ n 1))\n", "  (def run ((n i64)) -> i64 (->> n add1 (* 2))))\n", "(import mt)\n", "(def sub-from ((a i64) (b i64)) -> i64 (- a b))\n", "(def pipe-test ((x i64)) -> i64\n", "  (->> (->> x (+ 2)) (sub-from 20) mt/run))\n", "(def pipe-id ((x i64)) -> i64 (->> x))\n", "(def cond-t ((x i64)) -> i64 (cond ((= x 1) 10) (t 20)))\n", "(def cond-shadow-else () (let ((else nil)) (cond (else 1) (t 2))))\n")
	pres := xalParseLisp(src)
	if ((badOk == nil) || (impRes == nil) || (cqOk == nil) || (alHead(pres) == nil)) {
		return []any{
			alSym("done"),
			nil,
			func() any {
				if (badOk == nil) {
					return "malformed ->> accepted"
				} else if (impRes == nil) {
					return "improper ->> wrong error"
				} else if (cqOk == nil) {
					return "case-quote ->> expansion skipped"
				} else {
					return alTail(pres)
				}
			}(),
		}
	} else if (leanBin == nil) {
		return []any{alSym("skip")}
	} else {
		ok, leanCode, dcnt, _ := xalTranslateProgramOpts(alTail(pres), "ThreadTest", usePre)
		if (ok == nil) {
			return []any{alSym("done"), nil, leanCode}
		} else {
			p := alCat(tmpDir, "/thread_test.lean")
			full := alCat(leanCode, xalStLeanModelScope("ThreadTest"), "\ntheorem st_thread_eval : ThreadTest.pipe_test_typed 5 = 28 ∧ ThreadTest.pipe_id_typed 42 = 42 ∧ ThreadTest.mt_run_typed 3 = 8 ∧ ThreadTest.cond_t_typed 2 = 20 ∧ ThreadTest.cond_shadow_else = .int 2 := by model_decide\n", "#print axioms st_thread_eval\n")
			noSorrySrc := (!(alTruthy(xalStrContainsP(full, "sorry"))))
			writeFile(p, full)
			return []any{alSym("run"), []any{[]any{"thread_test", p}}, []any{p, dcnt, noSorrySrc}}
		}
	}
}

// Evaluates the Lean kernel result for the `->>` thread-last expansion self-test.
// !caps: (!io !exec)
func xalStFinishThread(leanBin any, tmpDir any, prep any, resMap any, usePre any) any {
	tag := alAt(prep, 0)
	if alEq(tag, alSym("skip")) {
		return xalStSkip("thread-last-lean4")
	} else if alEq(tag, alSym("done")) {
		return xalStReport("thread-last-lean4", alAt(prep, 1), alAt(prep, 2))
	} else {
		st := alAt(prep, 2)
		p := alAt(st, 0)
		dcnt := alAt(st, 1)
		noSorrySrc := alAt(st, 2)
		rx := xalStGetLeanRes(leanBin, tmpDir, resMap, "thread_test", p, usePre)
		rc := nth(0, rx)
		out := nth(1, rx)
		err := nth(2, rx)
		noSorryAx := xalStNoSorryAxP(out, err)
		noWarn := xalStNoWarnP(out, err)
		pass := alAnd(
			(rc == 0),
			func() any {
				return alAnd(noSorrySrc, func() any { return alAnd(noSorryAx, func() any { return noWarn }) })
			},
		)
		return xalStReport(
			"thread-last-lean4",
			pass,
			func() any { if alTruthy(pass) { return alCat("exit=0 sorry=0 bad_rejected=8 defuns=", alStr(dcnt)) }; return alCat("rc=", alStr(rc), " err=", err, " out=", out) }(),
		)
	}
}

// Prepares the W5 regression self-test covering (1) nested dependent-`if` auto-discharge
// (`agent-check`, mirroring `tests/regress/w5_lean_dependent_if_spec.aln`) and (2) a
// `requires`-only helper (`caller`/`helper`) that lives solely in `_h_req*` hypotheses.
// Guards the W5 `unfold` -> per-callee guarded `(try unfold <c> at *);` fix so a helper
// absent from the main goal never aborts the Lean 4 `_spec` tactic again.
// !caps: !fs
func xalStPrepDepIfReq(leanBin any, tmpDir any, usePre any) any {
	if (leanBin == nil) {
		return []any{alSym("skip")}
	} else {
		src := alCat(";; (1) Nested dependent-if (agent-check) auto-discharge.\n", "(def strict-eq ((x i64)) -> i64\n", "  (requires (and (>= x -2) (<= x 1)))\n", "  (ensures (and (>= result 0) (<= result 1)))\n", "  (if (= x 1) 1 0))\n", "(def strict-neq ((x i64)) -> i64\n", "  (requires (and (>= x -2) (<= x 1)))\n", "  (ensures (and (>= result 0) (<= result 1)))\n", "  (if (= x 0) 1 0))\n", "(def agent-check ((fw i64) (mode i64)) -> i64\n", "  (requires (and (and (>= fw -2) (<= fw 1)) (and (>= mode -2) (<= mode 1))))\n", "  (ensures (and (>= result 0) (<= result 1)))\n", "  (if (= (strict-eq fw) 1) (strict-neq mode) 0))\n", ";; (2) Helper called ONLY inside (requires ...), never in the body/ensures.\n", ";; With bare `unfold caller_typed helper_typed`, Lean 4 aborts because\n", ";; `helper_typed` does not occur in the main goal; guarded per-callee\n", ";; `(try unfold <c> at *);` emission must keep this `_spec` sorry-free.\n", "(def helper ((x i64)) -> i64 (+ x 1))\n", "(def caller ((x i64)) -> i64\n", "  (requires (> (helper x) 0))\n", "  (ensures (>= result 0))\n", "  (if (>= x 0) x 0))\n")
		pres := xalParseLisp(src)
		if (alHead(pres) == nil) {
			return []any{alSym("done"), nil, alTail(pres)}
		} else {
			ok, leanCode, dcnt, lcnt := xalTranslateProgramOpts(alTail(pres), "W5DepIfReq", usePre)
			if (ok == nil) {
				return []any{alSym("done"), nil, leanCode}
			} else {
				lpath := alCat(tmpDir, "/w5_dep_if_req.lean")
				hasAgent := xalStrContainsP(leanCode, "theorem agent_check_spec")
				hasCaller := xalStrContainsP(leanCode, "theorem caller_spec")
				hasTryUnfold := xalStrContainsP(leanCode, "try unfold")
				extraChecks := alCat("\n-- W5 dependent-if + requires-only helper axiom verification\n", "#print axioms W5DepIfReq.strict_eq_spec\n", "#print axioms W5DepIfReq.strict_neq_spec\n", "#print axioms W5DepIfReq.agent_check_spec\n", "#print axioms W5DepIfReq.caller_spec\n")
				fullLean := alCat(leanCode, xalStLeanModelScope("W5DepIfReq"), extraChecks)
				noSorrySrc := (!(alTruthy(xalStrContainsP(fullLean, "sorry"))))
				writeFile(lpath, fullLean)
				return []any{
					alSym("run"),
					[]any{[]any{"w5_dep_if_req", lpath}},
					[]any{lpath, dcnt, lcnt, hasAgent, hasCaller, hasTryUnfold, noSorrySrc},
				}
			}
		}
	}
}

// Verifies the W5 nested-dependent-if and requires-only-helper `_spec` theorems pass Lean
// with zero `sorryAx` and that the extractor emitted guarded `(try unfold ...);` tactics.
// !caps: (!io !exec)
func xalStFinishDepIfReq(leanBin any, tmpDir any, prep any, resMap any, usePre any) any {
	tag := alAt(prep, 0)
	if alEq(tag, alSym("skip")) {
		return xalStSkip("w5-dep-if-req-lean4")
	} else if alEq(tag, alSym("done")) {
		return xalStReport("w5-dep-if-req-lean4", alAt(prep, 1), alAt(prep, 2))
	} else {
		st := alAt(prep, 2)
		lpath := alAt(st, 0)
		dcnt := alAt(st, 1)
		lcnt := alAt(st, 2)
		hasAgent := alAt(st, 3)
		hasCaller := alAt(st, 4)
		hasTryUnfold := alAt(st, 5)
		noSorrySrc := alAt(st, 6)
		ex := xalStGetLeanRes(leanBin, tmpDir, resMap, "w5_dep_if_req", lpath, usePre)
		rc := nth(0, ex)
		out := nth(1, ex)
		err := nth(2, ex)
		noSorryAx := xalStNoSorryAxP(out, err)
		noWarn := xalStNoWarnP(out, err)
		pass := alAnd(
			(rc == 0),
			func() any {
				return alAnd(
					hasAgent,
					func() any {
						return alAnd(
							hasCaller,
							func() any {
								return alAnd(
									hasTryUnfold,
									func() any {
										return alAnd(noSorrySrc, func() any { return alAnd(noSorryAx, func() any { return noWarn }) })
									},
								)
							},
						)
					},
				)
			},
		)
		return xalStReport(
			"w5-dep-if-req-lean4",
			pass,
			func() any { if alTruthy(pass) { return alCat("exit=0 sorry=0 theorems=4 defuns=", alStr(dcnt), " lean_lines=", alStr(lcnt)) }; return alCat("rc=", alStr(rc), " agent=", func() any { if alTruthy(hasAgent) { return "t" }; return "nil" }(), " caller=", func() any { if alTruthy(hasCaller) { return "t" }; return "nil" }(), " try_unfold=", func() any { if alTruthy(hasTryUnfold) { return "t" }; return "nil" }(), " no_sorry=", func() any { if alTruthy(noSorrySrc) { return "t" }; return "nil" }(), " no_warn=", func() any { if alTruthy(noWarn) { return "t" }; return "nil" }(), " err=", err, " out=", out) }(),
		)
	}
}

// Unit self-test for SCC and fuel membership across branching dependencies, cycles, and declaration orders.
// !caps: !io
func xalStCallgraphCycles() any {
	diamond := []any{[]any{alSym("root")}, []any{alSym("left")}, []any{alSym("right")}, []any{alSym("leaf")}}
	cg := alPut(alPut(alPut(map[any]any{}, alSym("root"), []any{alSym("left"), alSym("right")}), alSym("left"), []any{alSym("leaf")}), alSym("right"), []any{alSym("leaf")})
	mixed := xalAppendFast(
		diamond,
		[]any{
			[]any{alSym("wrapper")},
			[]any{alSym("first")},
			[]any{alSym("second")},
			[]any{alSym("self")},
		},
	)
	mixedCg := alPut(alPut(alPut(alPut(cg, alSym("wrapper"), []any{alSym("first"), alSym("leaf")}), alSym("first"), []any{alSym("second")}), alSym("second"), []any{alSym("first")}), alSym("self"), []any{alSym("self")})
	forward := xalFindCycles(mixed, mixedCg)
	backward := xalFindCycles(reverse(mixed), mixedCg)
	fuelCg := alPut(alPut(alPut(mixedCg, alSym("second"), []any{alSym("first"), alSym("helper")}), alSym("helper"), []any{alSym("self"), alSym("leaf")}), alSym("outer"), []any{alSym("wrapper")})
	fuelOk := func() any {
		nf, mut := xalFuelClosures(fuelCg, forward)
		return ((alLen(nf) == 6) &&
			(alLen(mut) == 4) &&
			alHas(nf, alSym("outer")) &&
			alHas(nf, alSym("wrapper")) &&
			alHas(mut, alSym("helper")) &&
			(!(alHas(mut, alSym("wrapper")))) &&
			(!(alHas(nf, alSym("leaf")))) &&
			alEq(alGet(nf, alSym("first")), alSym("mutual")) &&
			alEq(alGet(mut, alSym("self")), alSym("self")))
	}()
	pass := alAnd(
		fuelOk,
		func() any {
			return ((alLen(xalFindCycles(diamond, cg)) == 0) &&
				(alLen(xalFindCycles(reverse(diamond), cg)) == 0) &&
				(alLen(forward) == 3) &&
				alEq(alGet(forward, alSym("first")), alSym("mutual")) &&
				alEq(alGet(forward, alSym("second")), alSym("mutual")) &&
				alEq(alGet(forward, alSym("self")), alSym("self")) &&
				(alGet(forward, alSym("wrapper")) == nil) &&
				(alGet(forward, alSym("leaf")) == nil) &&
				(alLen(backward) == 3) &&
				alEq(alGet(backward, alSym("first")), alSym("mutual")) &&
				alEq(alGet(backward, alSym("second")), alSym("mutual")) &&
				alEq(alGet(backward, alSym("self")), alSym("self")) &&
				(alGet(backward, alSym("wrapper")) == nil) &&
				(alGet(backward, alSym("leaf")) == nil))
		},
	)
	return xalStReport(
		"callgraph-cycles",
		pass,
		func() any { if alTruthy(pass) { return "diamond, mutual and self recursion in both declaration orders; fuel closure stays in its partition" }; return "incorrect cycle or fuel membership" }(),
	)
}

// Regression suite covering R5 soundness fixes (match nil fallthrough, NaN equal/map guards, quoted #(...) vecs, and ->> parity).
// !caps: !io
func xalStR5Soundness() any {
	src1 := "(def match-fall (x) (if (match x (1 10)) 100 200)) (def match-fall-null (x) (null (match x (1 10))))"
	p1 := xalParseLisp(src1)
	r1 := func() any {
		if alTruthy(alHead(p1)) {
			ok, lc, _, _ := xalTranslateProgram(alTail(p1), "R5M")
			return alAnd(
				ok,
				func() any {
					return alAnd(
						(!(alTruthy(xalStrContainsP(lc, "AVal.err \"match-failure\"")))),
						func() any {
							return xalStrContainsP(lc, "then (AVal.int 10) else AVal.nil")
						},
					)
				},
			)
		} else {
			return nil
		}
	}()
	src2 := alCat("(def nan-eq-self () (let* ((z (f32-vec-ref (f32-vec-make 1 0) 0)) (nan (/ z z))) (equal nan nan)))\n", "(def nan-f32v-eq () (let* ((z (f32-vec-ref (f32-vec-make 1 0) 0)) (nan (/ z z)) (v (f32-vec-from-list (list nan)))) (equal v v)))\n")
	p2 := xalParseLisp(src2)
	r2 := func() any {
		if alTruthy(alHead(p2)) {
			ok, lc, _, _ := xalTranslateProgram(alTail(p2), "R5N")
			return alAnd(
				ok,
				func() any {
					return alAnd(
						xalStrContainsP(lc, "aF64IsNaN"),
						func() any {
							return alAnd(
								xalStrContainsP(lc, "aF32IsNaN"),
								func() any {
									return alAnd(
										xalStrContainsP(lc, "aHasNaN"),
										func() any {
											return alAnd(
												xalStrContainsP(lc, "aUnmodelled \"equal-nan\""),
												func() any {
													return alAnd(
														xalStrContainsP(lc, "aUnmodelled \"map-get-nan\""),
														func() any {
															return alAnd(
																xalStrContainsP(lc, "aUnmodelled \"map-put-nan\""),
																func() any {
																	return alAnd(
																		xalStrContainsP(lc, "aUnmodelled \"map-has-nan\""),
																		func() any {
																			return alAnd(
																				xalStrContainsP(lc, "aUnmodelled \"map-del-nan\""),
																				func() any {
																					return alAnd(
																						xalStrContainsP(lc, "aUnmodelled \"assoc-nan\""),
																						func() any {
																							return xalStrContainsP(lc, "aUnmodelled \"member-nan\"")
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
	}()
	src3 := "(def vec-eval-test (x) #((+ x 1) 2)) (def vec-div0 () #((/ 1 0))) (def vec-impure () #((print 1)))"
	p3 := xalParseLisp(src3)
	r3 := func() any {
		if alTruthy(alHead(p3)) {
			ok, lc, _, _ := xalTranslateProgram(alTail(p3), "R5V")
			return alAnd(
				ok,
				func() any {
					return alAnd(
						(!(alTruthy(xalStrContainsP(lc, "aAdd __xal_var_x")))),
						func() any {
							return xalStrContainsP(
								lc,
								"(AVal.vec [(AVal.pair (AVal.sym \"+\") (AVal.pair (AVal.sym \"x\") (AVal.pair (AVal.int 1) AVal.nil))), (AVal.int 2)])",
							)
						},
					)
				},
			)
		} else {
			return nil
		}
	}()
	r4 := xalStAllRejectedP(
		[]any{
			"(def f (x) (->> x t))",
			"(def f (x) (->> x (defmacro a)))",
			"(def f (x) (->> x (quasiquote a)))",
		},
	)
	pass := alAnd(
		r1,
		func() any {
			return alAnd(r2, func() any { return alAnd(r3, func() any { return r4 }) })
		},
	)
	return xalStReport(
		"r5-soundness-regression",
		pass,
		func() any { if alTruthy(pass) { return "R5-1 match nil fallthrough, R5-2 NaN equal aUnmodelled, R5-3 quoted #(...) vec, R4-13 ->> parity" }; return alCat("r1=", func() any { if alTruthy(r1) { return "t" }; return "nil" }(), " r2=", func() any { if alTruthy(r2) { return "t" }; return "nil" }(), " r3=", func() any { if alTruthy(r3) { return "t" }; return "nil" }(), " r4=", func() any { if alTruthy(r4) { return "t" }; return "nil" }()) }(),
	)
}

// Verifies that every negative test snippet parses and fails translation with an error containing `needle`.
func xalStAllRejectedWithP(srcs any, needle any) any {
	if (srcs == nil) {
		return true
	} else {
		return xalLetOkNil(
			p(xalParseLisp(alHead(srcs)))(),
			func() any {
				ok, msg, _, _ := xalTranslateProgram(p, "RejectTest")
				if ((ok == nil) && alTruthy(xalStrContainsP(msg, needle))) {
					return xalStAllRejectedWithP(alTail(srcs), needle)
				} else {
					return nil
				}
			}(),
		)
	}
}

// Build the well-typed Wave 2 fixture for extraction and Lean kernel checking.
// local
func xalStWave2PositiveSrc() string {
	return alCat("(type TopScore i64)\n", "(module TopRefMod\n", "  (export WrapTop make-WrapTop WrapTop-v get-top)\n", "  (struct WrapTop (v TopScore))\n", "  (def get-top ((w WrapTop)) -> TopScore (WrapTop-v w)))\n", "(module ResMod\n", "  (export mod-res-tp)\n", "  (def (mod-res-tp result) ((xs (list result))) -> (list result) xs))\n", "(module M\n", "  (export MScore MTable mswap mbump)\n", "  (type MScore i64)\n", "  (type (MTable v) (map str v))\n", "  (def (mswap a b) ((p (pair a b))) -> (pair b a)\n", "    (cons (cdr p) (car p)))\n", "  (def mbump ((s MScore (> s 0))) -> (MScore (> result 1))\n", "    (+ s 1)))\n", "(module N\n", "  (import M :as mm)\n", "  (export use-m MBox make-MBox MBox-v)\n", "  (struct MBox (v mm/MScore))\n", "  (def use-m ((s mm/MScore (> s 0))) -> (mm/MScore (> result 1))\n", "    (mm/mbump s)))\n", "(import M)\n", "(import N :only (use-m))\n", "(import TopRefMod :as tr)\n", "(import ResMod :as rm)\n", "(type Score i64)\n", "(type Env (map str i64))\n", "(type (Table v) (map str v))\n", "(type ScoreTable (Table Score))\n", "(type (Pair2 x) (pair x x))\n", "(type (Quad x) (Pair2 (Pair2 x)))\n", "(type Thunk (fn () Score))\n", "(type BinOp (fn (Score Score) Score))\n", "(struct Player (name str) (score Score) (bag (Table Score)))\n", "(struct SingleScore (val Score))\n", "(struct Hook (run (fn () i64)) (prio Score))\n", "(struct ShadowT (a i64))\n", "(data Outcome (Win (pts Score)) (Lose (env Env)))\n", "(data (WOpt a) (WNone) (WSome (v a)))\n", "(type (WWrap x) (WOpt x))\n", "(def (id a) ((x a)) -> a x)\n", "(def (swap a b) ((p (pair a b))) -> (pair b a) (cons (cdr p) (car p)))\n", "(def (id-let a) ((x a)) -> a (let (((tmp a) x)) tmp))\n", "(def- (local-second a b) ((x a) (y b)) -> b y)\n", "(defun (dup a) ((x a)) -> (pair a a) (cons x x))\n", "(defun-local (snd-pair a b) ((p (pair a b))) -> b (cdr p))\n", "(def (quad-id a) ((q (Quad a))) -> (Quad a) q)\n", "(def (id-res-tp result) ((xs (list result))) -> (list result) xs)\n", "(def (len-shadow ShadowT) ((xs (list ShadowT))) -> (i64 (>= result 0)) (length xs))\n", "(def wrap-wopt ((w (WWrap a))) -> (WWrap (WOpt a)) (WSome w))\n", "(def is-nonempty ((xs list)) -> bool (not (null xs)))\n", "(def list-ref-pred ((xs list)) -> (list (is-nonempty result))\n", "  (requires (not (null xs)))\n", "  xs)\n", "(def add-scores ((a Score (> a 0)) (b Score (> b 0))) -> (Score (> result 0))\n", "  (let (((s Score) (+ a b))) s))\n", "(def outcome-pts ((o Outcome)) -> Score\n", "  (match o ((Win p) p) ((Lose _) 0)))\n", "(def env-get ((e Env)) -> Score (get-or e \"hp\" 0))\n", "(def tbl-get ((tb ScoreTable)) -> Score (get-or tb \"k\" 0))\n", "(def use-unqual ((s MScore) (tb (MTable MScore))) -> MScore (+ s (get-or tb \"x\" 0)))\n", "(def keep-thunk ((f (fn () i64))) -> (fn () i64) f)\n", "(def keep-binop ((f (fn (i64 i64) i64)) (x i64)) -> i64 (+ x 1))\n", "(def keep-alias-fn ((f Thunk) (g BinOp)) -> (pair Thunk BinOp) (cons f g))\n", "(def (keep-poly-fn a b) ((f (fn (a b) a))) -> (fn (a b) a) f)\n", "(def dyn-binop ((f (fn (i64 i64) i64)) (a i64) (b i64)) -> i64 !dyn (funcall f a b))\n", "(law id-self (x) (id x) x)\n", "(law swap-involutive (x y) (swap (swap (cons x y))) (cons x y))\n", "(law id-let-self (x) (id-let x) x)\n", "(law dup-swap (x) (swap (dup x)) (dup x))\n", "(law mod-swap-invol (x y) (mswap (mswap (cons x y))) (cons x y))\n")
}

// Prepares offline Wave 2 negative checks and a live Lean 4.36.0 kernel suite for polymorphic defs, type aliases, and fn types.
// !caps: !fs
func xalStPrepWave2(leanBin any, tmpDir any, usePre any) any {
	cycOk := xalStAllRejectedWithP(
		[]any{
			"(type A A) (def f ((x i64)) -> i64 x)",
			"(type A (list A)) (def f ((x i64)) -> i64 x)",
			"(type A B) (type B A) (def f ((x i64)) -> i64 x)",
			"(type (F a) (list (F a))) (def f ((x i64)) -> i64 x)",
			"(type (A x) (B x)) (type (B y) (list (A y))) (def f ((x i64)) -> i64 x)",
			"(type A (fn (A) i64)) (def f ((x i64)) -> i64 x)",
			"(module M (type A B) (type B A) (def f ((x i64)) -> i64 x))",
		},
		"Type error: cyclic type alias",
	)
	dosOk := xalStAllRejectedWithP(
		[]any{"(type (D0 x) (pair x x)) (type (D1 x) (D0 (D0 x))) (type (D2 x) (D1 (D1 x))) (type (D3 x) (D2 (D2 x))) (type (D4 x) (D3 (D3 x))) (type (D5 x) (D4 (D4 x))) (def f ((x (D5 i64))) -> i64 0)"},
		"Type error: type alias expansion limit exceeded",
	)
	terrOk := xalStAllRejectedWithP(
		[]any{
			"(type (Table v) (map str v)) (def f ((x Table)) -> i64 0)",
			"(type (Table v) (map str v)) (def f ((x (Table i64 str))) -> i64 0)",
			"(type (Table v) (map str v)) (def f ((x (Table))) -> i64 0)",
			"(type Score i64) (def f ((x (Score i64))) -> i64 0)",
			"(type Score i64) (def f ((x (Score))) -> i64 0)",
			"(type Score) (def f ((x i64)) -> i64 x)",
			"(type Score i64 str) (def f ((x i64)) -> i64 x)",
			"(type (Bad) i64) (def f ((x i64)) -> i64 x)",
			"(type (Bad a a) (pair a a)) (def f ((x i64)) -> i64 x)",
			"(type i64 str) (def f ((x i64)) -> i64 x)",
			"(type Foo i64) (type Foo str) (def f ((x i64)) -> i64 x)",
			"(type Foo i64) (struct Foo (x i64))",
			"(type Bad UnknownType) (def f ((x i64)) -> i64 x)",
			"(type BadNil nil) (def f ((x i64)) -> i64 x)",
			"(type BadT t) (def f ((x i64)) -> i64 x)",
			"(type BadWc _) (def f ((x i64)) -> i64 x)",
			"(def (bad) ((x i64)) -> i64 x)",
			"(def (bad a a) ((x a)) -> a x)",
			"(def (bad i64) ((x i64)) -> i64 x)",
			"(def (bad !io) ((x i64)) -> i64 x)",
			"(def (bad !vec) ((x i64)) -> i64 x)",
			"(type (Bad !io) i64)",
			"(def (bad a/b) ((x i64)) -> i64 x)",
			"(def (bad 123) ((x i64)) -> i64 x)",
			"(def (bad a . b) ((x a)) -> a x)",
			"(module M (def (bad) ((x i64)) -> i64 x))",
		},
		"Type error:",
	)
	leakOk := xalStAllRejectedP(
		[]any{
			"(def (id q) ((x q)) -> q x) (def leaked ((x q)) -> q x)",
			"(def (id q) ((x q)) -> q x) (def leaked-let ((x i64)) -> i64 (let (((y q) x)) y))",
			"(type (Table v) (map str v)) (def leaked-tp ((x v)) -> v x)",
			"(def bad-fn1 ((f (fn i64 i64))) -> i64 0)",
			"(def bad-fn2 ((f (fn (i64)))) -> i64 0)",
			"(module M (export f) (type Secret i64) (def f ((x Secret)) -> Secret x)) (import M :as m) (def leak ((x m/Secret)) -> i64 x)",
			"(def bad-nb1 ((v (!vec (!map str i64)))) -> i64 0)",
			"(def bad-nb2 ((v (vec (!vec i64)))) -> i64 0)",
			"(def bad-nb3 ((v (vec !vec))) -> i64 0)",
			"(def bad-nb4 ((v (map str !map))) -> i64 0)",
			"(def bad-nb5 ((v (!list i64))) -> i64 0)",
			"(def bad-arg-nil ((v (vec nil))) -> i64 0)",
			"(def bad-arg-t ((v (list t))) -> i64 0)",
			"(def bad-arg-wc ((v (pair i64 _))) -> i64 0)",
			"(def bad-fn-nil ((f (fn (nil) i64))) -> i64 0)",
			"(struct BadBang1 (v (!vec i64)))",
			"(struct BadBang2 (m (!map str i64)))",
			"(struct BadBang3 (v !vec))",
			"(type UV (!vec i64)) (struct BadBangAlias (v UV))",
			"(struct Foo (a i64)) (def (id Foo) ((x Foo)) -> Foo (ensures (= (Foo-a result) (Foo-a x))) x)",
			"(data Foo (MkFoo (a i64))) (def (id Foo) ((x Foo)) -> Foo (ensures (equal result x)) x)",
			"(data BadDataBang1 (Mk (v (!vec i64))))",
			"(data BadDataBang2 (Mk (v !vec)))",
			"(type UV (!vec i64)) (data BadDataBangAlias (Mk (v UV)))",
			"(def bad-ret1 () -> (list (Bogus)) nil)",
			"(def bad-ret2 () -> (vec (Bogus)) (vec))",
			"(def bad-ret3 () -> (vec (!vec i64)) (vec))",
			"(def bad-ret4 () -> (map (Bogus)) (map))",
			"(type UV (!vec i64)) (def bad-ret5 () -> (vec UV) (vec))",
			"(module M (def bad-ret-mod () -> (vec (Bogus)) (vec)))",
			"(struct (Box a) (v a)) (def bad-ret6 () -> (Box (Bogus)) (make-Box 1))",
			"(def bad-val0 () -> (values) 0)",
			"(def bad-st1 ((x (struct (list i64)))) -> i64 0)",
			"(module M (def bad-val0-m () -> (values) 0))",
			"(module M (def bad-st1-m ((x (struct (list i64)))) -> i64 0))",
			"(data (Opt a) (OEmpty) (OSome (v a))) (def (f b) ((x a)) -> b x)",
		},
	)
	src := xalStWave2PositiveSrc()
	pres := xalParseLisp(src)
	if ((cycOk == nil) ||
		(dosOk == nil) ||
		(terrOk == nil) ||
		(leakOk == nil) ||
		(alHead(pres) == nil)) {
		return []any{
			alSym("done"),
			nil,
			func() any {
				if (cycOk == nil) {
					return "cyclic type alias not rejected with expected error"
				} else if (dosOk == nil) {
					return "exponential type alias bomb not rejected with limit error"
				} else if (terrOk == nil) {
					return "arity mismatch or malformed header not rejected with Type error"
				} else if (leakOk == nil) {
					return "leaked type param, nested !, bad data !, bad ret, or malformed fn type not rejected"
				} else {
					return alTail(pres)
				}
			}(),
		}
	} else if (leanBin == nil) {
		return []any{alSym("skip")}
	} else {
		ok, leanCode, dcnt, _ := xalTranslateProgramOpts(alTail(pres), "Wave2Test", usePre)
		if (ok == nil) {
			return []any{alSym("done"), nil, leanCode}
		} else {
			p := alCat(tmpDir, "/wave2_test.lean")
			full := alCat(leanCode, xalStLeanModelScope("Wave2Test"), "\ntheorem st_wave2_eval :\n", "    Wave2Test.id (.int 7) = .int 7 ∧\n", "    Wave2Test.swap (.pair (.int 1) (.str \"a\")) = .pair (.str \"a\") (.int 1) ∧\n", "    Wave2Test.add_scores_typed 3 4 (by omega) (by omega) = 7 ∧\n", "    Wave2Test.outcome_pts_typed (Wave2Test.Outcome.win 99) = 99 ∧\n", "    Wave2Test.m_mbump_typed 41 (by omega) = 42 ∧\n", "    Wave2Test.n_use_m_typed 41 (by omega) = 42 ∧\n", "    Wave2Test.toprefmod_get_top_typed (Wave2Test.ToprefmodWraptop.mk 77) = 77 ∧\n", "    Wave2Test.len_shadow_typed [.int 1, .str \"b\"] = 2 ∧\n", "    Wave2Test.m_mswap (.pair (.int 2) (.int 3)) = .pair (.int 3) (.int 2) := by model_decide\n", "#print axioms st_wave2_eval\n")
			noSorrySrc := (!(alTruthy(xalStrContainsP(full, "sorry"))))
			hasSpecs := alAnd(
				xalStrContainsP(leanCode, "theorem add_scores_spec"),
				func() any {
					return alAnd(
						xalStrContainsP(leanCode, "theorem m_mbump_spec"),
						func() any {
							return alAnd(
								xalStrContainsP(leanCode, "theorem n_use_m_spec"),
								func() any {
									return alAnd(
										xalStrContainsP(leanCode, "theorem len_shadow_spec"),
										func() any {
											return alAnd(
												xalStrContainsP(leanCode, "def len_shadow_typed (__xal_var_xs : List AVal) : Int"),
												func() any {
													return alAnd(
														xalStrContainsP(leanCode, "theorem law_swap_involutive"),
														func() any {
															return xalStrContainsP(leanCode, "theorem law_mod_swap_invol")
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
			writeFile(p, full)
			return []any{alSym("run"), []any{[]any{"wave2_test", p}}, []any{p, dcnt, noSorrySrc, hasSpecs}}
		}
	}
}

// Evaluates the Lean 4.36.0 kernel result for the Wave 2 Haskell-style typing parity self-test.
// !caps: (!io !exec)
func xalStFinishWave2(leanBin any, tmpDir any, prep any, resMap any, usePre any) any {
	tag := alAt(prep, 0)
	if alEq(tag, alSym("skip")) {
		return xalStSkip("wave2-typing-parity-lean4")
	} else if alEq(tag, alSym("done")) {
		return xalStReport("wave2-typing-parity-lean4", alAt(prep, 1), alAt(prep, 2))
	} else {
		st := alAt(prep, 2)
		p := alAt(st, 0)
		dcnt := alAt(st, 1)
		noSorrySrc := alAt(st, 2)
		hasSpecs := alAt(st, 3)
		rx := xalStGetLeanRes(leanBin, tmpDir, resMap, "wave2_test", p, usePre)
		rc := nth(0, rx)
		out := nth(1, rx)
		err := nth(2, rx)
		noSorryAx := xalStNoSorryAxP(out, err)
		noWarn := xalStNoWarnP(out, err)
		pass := alAnd(
			(rc == 0),
			func() any {
				return alAnd(
					noSorrySrc,
					func() any {
						return alAnd(noSorryAx, func() any { return alAnd(noWarn, func() any { return hasSpecs }) })
					},
				)
			},
		)
		return xalStReport(
			"wave2-typing-parity-lean4",
			pass,
			func() any { if alTruthy(pass) { return alCat("exit=0 sorry=0 warns=0 neg_rejected=68 defuns=", alStr(dcnt)) }; return alCat("rc=", alStr(rc), " has_specs=", func() any { if alTruthy(hasSpecs) { return "t" }; return "nil" }(), " err=", err, " out=", out) }(),
		)
	}
}

// Types-audit (V-01..V-10) sound positives: payload/field arithmetic with validated ints, guarded boundaries, bool
// truthiness, explicit-ctor matches, non-negative decreases, inductive binder capture, double-paren structs.
func xalStTaPosSrc() any {
	return alCat("(data (Opt a) (ONone) (OSome (val a)))\n", "(struct (Bx a) (val a))\n", "(data Lst (Empty) (Link (h i64) (tl Lst)))\n", "(data Tk (TNum (n i64)) (TStr (s str)))\n", "(data (Res ok err) (ROk (val ok)) (RErr (err err)))\n", "(struct Pt2 ((x i64) (y i64)))\n", "(type (Wrap a) (list a))\n", "(def opt-clamp ((o (Opt i64))) -> (i64 (>= result 0)) (match o ((ONone) 0) ((OSome n) (if (< n 0) 0 n))))\n", "(def opt-sum2 ((o (Opt i64)) (p (Opt i64))) -> (i64 (>= result 0))\n", "  (match o ((ONone) 0) ((OSome a) (match p ((ONone) 0) ((OSome b) (let ((s (+ a b))) (if (< s 0) 0 s)))))))\n", "(def opt-add ((o (Opt i64)) (k i64 (and (>= k 0) (< k 10)))) -> (i64 (>= result 0))\n", "  (match o ((ONone) k) ((OSome n) (if (< n 0) k (+ n k)))))\n", "(def bx-clamp ((b (Bx i64))) -> (i64 (>= result 1)) (let ((x (Bx-val b))) (if (< x 1) 1 x)))\n", "(def str-len-ok2 ((s str)) -> (i64 (>= result 0)) (len s))\n", "(def bx-str-len ((b (Bx str))) -> (i64 (>= result 0)) (str-len-ok2 (Bx-val b)))\n", "(def b-truth ((b bool) (x i64 (and (>= x 0) (< x 1000)))) -> (i64 (>= result 0)) (if b x (+ x 1)))\n", "(def lst-len ((x Lst)) -> (i64 (>= result 0)) (match x ((Empty) 0) ((Link h tl) (+ 1 (lst-len tl)))))\n", "(def tk-ctor ((x Tk)) -> (i64 (>= result 0)) (match x ((TNum n) 0) ((TStr _) 2)))\n", "(def res-or ((r (Res i64 str))) -> (i64 (>= result 0)) (match r ((ROk v) (if (< v 0) 0 v)) ((RErr _) 0)))\n", "(def nr-dec ((x i64)) -> (i64 (= result x)) (requires (>= x 0)) (decreases x) x)\n", "(def down ((n i64)) -> (i64 (= result 0)) (requires (>= n 0)) (decreases n) (if (<= n 0) 0 (down (- n 1))))\n", "(def pt2-x0 ((p Pt2)) -> (i64 (>= result 0)) (requires (>= (pt2-x p) 0)) (pt2-x p))\n", "(def wrap-id ((xs (Wrap i64))) -> (Wrap i64) xs)\n", "(data P2or (Pr2 (a i64) (b i64)))\n", "(data Qor (QA (x i64) (y i64)) (QC))\n", "(def or-guard-twin () -> (i64 (= result 2)) (match (Pr2 1 9) ((or (Pr2 x _) (Pr2 _ x)) :when (> x 5) 1) (_ 2)))\n", "(def or-guard-multi () -> (i64 (= result 2))\n", "  (match (QA 1 9) ((or (QA x _) (QA _ x)) :when (> x 5) 1) ((QA _ _) 2) ((QC) 3)))\n", "(def or-guard-g (l) (match l ((or (cons x _) (cons _ (cons x _))) :when (> x 6) x) (_ 0)))\n", "(law or-guard-g-59 () (or-guard-g (list 5 9)) 0)\n", "(def opt-diff ((o (Opt i64))) -> (i64 (>= result 0)) (match o ((ONone) 0) ((OSome a) (let ((d (- a a))) (if (< d 0) 0 d)))))\n", "(data T2g (A2g (h i64) (tt T2g)) (B2g (h i64) (tt T2g)) (E2g))\n", "(def guard-shadow-pick ((o (Opt i64)) (n i64)) -> (i64 (or (= result 0) (= result n)))\n", "  (requires (and (>= n 2000) (< n 3000)))\n", "  (match o ((OSome n) :when (> n 1000) 0) ((OSome _) n) ((ONone) 0)))\n", "(def guard-shadow-ung-first ((o (Opt i64)) (n i64)) -> (i64 (or (= result 0) (= result n)))\n", "  (requires (and (>= n 2000) (< n 3000)))\n", "  (match o ((ONone) 0) ((OSome n) :when (> n 1000) 0) ((OSome _) n)))\n", "(def guard-shadow-scrut () -> (i64 (= result 3))\n", "  (let ((l (Link 5 (Link 6 (Empty)))))\n", "    (match l ((Link h l) :when (> h 100) 1) ((Link h l2) :when (> h 5) 2) (_ 3))))\n", "(def guard-shadow-or () -> (i64 (= result 3))\n", "  (let ((l (A2g 5 (B2g 6 (E2g)))))\n", "    (match l ((or (A2g h l) (B2g h l)) :when (> h 100) 1) ((or (A2g h l2) (B2g h l2)) :when (> h 5) 2) (_ 3))))\n", "(def guard-shadow-irref ((o i64) (n i64)) -> (i64 (or (= result 0) (= result n)))\n", "  (requires (and (>= n 2000) (< n 3000)))\n", "  (match o (n :when (> n 1000) 0) (_ n)))\n", "(def guard-shadow-struct ((p Pt2) (x i64)) -> (i64 (or (= result 0) (= result x)))\n", "  (requires (and (>= x 2000) (< x 3000)))\n", "  (match p ((Pt2 x y) :when (> x 1000) 0) (_ x)))\n", "(def guard-shadow-nested ((a (Opt i64)) (b (Opt i64)) (n i64)) -> (i64 (or (= result 0) (= result n)))\n", "  (requires (and (>= n 2000) (< n 3000)))\n", "  (match a ((OSome n) :when (match b ((OSome n) :when (> n 1000) t) (_ nil)) 0) ((OSome _) n) ((ONone) 0)))\n", "(def guard-shadow-aval (o n) (match o (n :when (> n 1000) 0) (_ n)))\n", "(law guard-shadow-aval-fall () (guard-shadow-aval 7 2500) 2500)\n", "(law guard-shadow-aval-hit () (guard-shadow-aval 1500 2500) 0)\n", "(def guard-shadow-aval-or (o n) (match o ((or (cons n _) (vec n _)) :when (> n 1000) 0) (_ n)))\n", "(law guard-shadow-aval-or-fall () (guard-shadow-aval-or (cons 7 9) 2500) 2500)\n", "(law guard-shadow-aval-or-hit () (guard-shadow-aval-or (cons 1500 9) 2500) 0)\n", "(def guard-let-rhs ((x i64)) -> (i64 (>= result 20))\n", "  (let ((v (match x (a :when (> a 100) 1) (_ 2)))) (if (= v 2) 20 30)))\n", "(def guard-outer-scrut ((x i64)) -> (i64 (>= result 10))\n", "  (match (match x (a :when (> a 100) 1) (_ 2)) (1 10) (_ 20)))\n", "(def guard-take-pos ((xs Lst)) -> (i64 (>= result 0))\n", "  (match xs ((Empty) 0) ((Link h tl) :when (> h 0) (+ 1 (guard-take-pos tl))) ((Link _ _) 0)))\n", "(def guard-take-pos-rec ((xs Lst)) -> i64\n", "  (match xs ((Empty) 0) ((Link h tl) :when (> h 0) (+ h (guard-take-pos-rec tl))) ((Link _ tl) (guard-take-pos-rec tl))))\n", "(data Tree3g (Leaf3g) (NodeAg (v i64) (s Tree3g)) (NodeBg (s Tree3g)))\n", "(def guard-count-a ((tr Tree3g)) -> (i64 (>= result 0))\n", "  (match tr ((Leaf3g) 0) ((NodeAg v s) :when (> v 0) (+ 1 (guard-count-a s))) ((NodeAg _ _) 0) ((NodeBg _) 0)))\n", "(def guard-count-a-rec ((tr Tree3g)) -> i64\n", "  (match tr ((Leaf3g) 0) ((NodeAg v s) :when (> v 0) (+ 1 (guard-count-a-rec s))) ((NodeAg _ s) (guard-count-a-rec s)) ((NodeBg s) (guard-count-a-rec s))))\n", "(def guard-cd ((m i64) (n i64)) -> (i64 (= result 0))\n", "  (requires (>= n 0))\n", "  (decreases n)\n", "  (match m (k :when (> k 100) 0) (_ (if (> n 0) (guard-cd m (- n 1)) 0))))\n", "(def u8-ref-set ((buf !u8-vec) (b i64)) -> i64 (requires (and (> (u8-vec-len buf) 0) (>= b 0) (<= b 255))) (ensures (= result b)) (u8-vec-ref (u8-vec-set buf 0 b) 0))\n", "(def i32-ref-set ((buf !i32-vec) (v i64)) -> i64 (requires (and (> (i32-vec-len buf) 0) (>= v -2147483648) (<= v 2147483647))) (ensures (= result v)) (i32-vec-ref (i32-vec-set buf 0 v) 0))\n")
}

// Types-audit negatives refused at extraction: equal/eq and two-unvalidated arithmetic on payloads/fields/bools,
// catch-all arms and `len` on unvalidated values, compiler-split refinements mentioning `result` (V-03), literal
// patterns (F1) and struct patterns (F3) on unvalidated values.
func xalStTaExtractNegs() any {
	return []any{
		"(struct (Cell a) (c a)) (def f ((x (Cell i64))) -> (i64 (= result 1)) (let ((v (cell-c x))) (match (- v v) (0 1) (_ 2))))",
		"(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 1)) (match b ((Bx v) (match (- v v) (0 1) (_ 2)))))",
		"(struct (Cell a) (c a)) (def f ((x (Cell i64))) -> (i64 (= result 1)) (let ((v (cell-c x))) (match (- v v) ((or 0 1) 1) (_ 2))))",
		"(data (Box a) (Bx (v a))) (def f ((x (Box i64))) -> (i64 (= result 1)) (match x ((Bx v) (match (Bx (- v v)) ((Bx 0) 1) ((Bx _) 2)))))",
		"(def f ((v (vec i64))) -> (i64 (= result 1)) (let ((a (vec-get-or v 0 0))) (match (- a a) (0 1) (_ 2))))",
		"(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 1)) (match b ((Bx v) (if (match (- v v) (0 t)) 1 2))))",
		"(data Tk (TNum (n i64)) (TStr (s str))) (def f ((x Tk)) -> (i64 (>= result 0)) (match x ((TNum n) 0) ((TStr \"a\") 1) ((TStr _) 2)))",
		"(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 1)) (match b ((Bx v) (match v (0 1) (_ 1)))))",
		"(struct Ps (a i64) (s str)) (struct (Cell a) (c a)) (def f ((x (Cell Ps))) -> (i64 (= result 1)) (if (match (cell-c x) ((Ps a s) t)) 1 2))",
		"(struct Ps (a i64) (s str)) (data (Box a) (Bx (v a))) (def f ((b (Box Ps))) -> (i64 (= result 1)) (match b ((Bx p) (if (match p ((Ps x y) t)) 1 2))))",
		"(struct Ps (a i64) (s str)) (struct Wrapper (inner Ps) (n i64)) (def f ((o Wrapper)) -> (i64 (= result 1)) (if (match o ((Wrapper (Ps a s) n) t)) 1 2))",
		"(def f ((xs (list i64))) -> (i64 (= result 1)) (if (equal xs xs) 1 0))",
		"(type Nums (list i64)) (def f ((xs Nums)) -> (i64 (= result 1)) (if (equal xs xs) 1 0))",
		"(struct Holder (xs (list i64))) (def f ((h Holder)) -> (i64 (= result 1)) (if (equal h h) 1 0))",
		"(data Wrap (Mk (xs (list i64)))) (def f ((w Wrap)) -> (i64 (= result 1)) (if (equal w w) 1 0))",
		"(struct (Bx a) (val a)) (def f ((b (Bx i64))) -> (i64 (= result 1)) (if (equal (Bx-val b) (Bx-val b)) 1 0))",
		"(data (Opt a) (ONone) (OSome (val a))) (def f ((o (Opt i64))) -> (i64 (= result 1)) (match o ((ONone) 1) ((OSome n) (if (= n n) 1 0))))",
		"(data (Opt a) (ONone) (OSome (val a))) (def f ((o (Opt i64)) (p (Opt i64))) -> (i64 (= result 1)) (match o ((ONone) 1) ((OSome a) (match p ((ONone) 1) ((OSome b) (if (= (+ a b) (+ b a)) 1 0))))))",
		"(def f ((b bool)) -> (i64 (= result 1)) (if (equal b b) 1 0))",
		"(def f ((a bool) (b bool)) -> (i64 (= result 1)) (if (equal a b) (if (eq a b) 1 0) 1))",
		"(struct Mixed (n i64) (tag str)) (def f ((m Mixed)) -> (i64 (= result 1)) (if (equal m m) 1 0))",
		"(data Tok (Num (n i64)) (NilTok)) (def f ((x Tok)) -> (i64 (= result 1)) (if (equal x x) 1 0))",
		"(data Tok2 (Num2 (n i64)) (Str2 (s str))) (def f ((x Tok2)) -> (i64 (= result 1)) (match x ((Num2 n) 1) ((Str2 s) (if (equal s s) 1 0))))",
		"(struct P2 (a i64) (b i64)) (def f ((p P2)) -> (i64 (= result 1)) (if (equal p p) 1 0))",
		"(data Lst (Empty) (Link (h i64) (tl Lst))) (def f ((x Lst)) -> (i64 (= result 1)) (match x ((Empty) 1) ((Link h tl) (match tl ((Empty) 1) ((Link a b) 1) (_ 0)))))",
		"(data Lst (Empty) (Link (h i64) (tl Lst))) (def f ((x Lst)) -> (i64 (= result 1)) (match x ((Empty) 1) ((Link h (Empty)) 1) ((Link h (Link a b)) 1) ((Link h _) 0)))",
		"(data Flag (FA) (FB)) (data Wrap (Mk (fl Flag))) (def f ((w Wrap)) -> (i64 (= result 1)) (match w ((Mk (FA)) :when (= 1 1) 1) ((Mk (FB)) 1) ((Mk _) 0)))",
		"(struct (Bx a) (val a)) (def f ((b (Bx str))) -> (i64 (>= result 0)) (len (Bx-val b)))",
		"(type result i64) (type (fail a) i64) (def fail ((xs (list i64))) -> bool nil) (def (bad z) ((x z)) -> (list (fail result)) nil)",
		"(type (result a) i64) (def result ((x i64)) -> bool nil) (def (bad a) ((a i64)) -> (list (result a)) nil)",
		"(data (Result o e) (Ok (v o)) (Err (e e))) (data (Opt a) (ONone) (OSome (val a))) (def f ((x i64)) -> (Opt (Result i64 str)) (ONone))",
		"(def boom ((m i64) (n i64)) -> (i64 (= result result)) (match m (n :when (= n 0) 0) (_ (/ 10 n))))",
		"(struct Pt (x i64) (y i64)) (def boom2 ((p Pt) (x i64)) -> (i64 (= result result)) (match p ((Pt x y) :when (= x 0) 0) (_ (/ 10 x))))",
	}
}

// Negatives that extract but whose spec theorem the Lean kernel must refute: no fix61 range on payloads or generic
// fields (V-02/V-05), decreases measures that are not provably non-negative on entry (V-06), a guarded `or` clause
// retried per alternative (F2, typed and AVal/law models), no integer identity on two unvalidated ints (F1), and
// shadowed `:when` guard continuations in typed and AVal models (single arm, unguarded-first, irrefutable var/struct,
// scrutinee shadowing, and guarded `(or ...)` groups).
func xalStTaKernelNegs() any {
	return []any{
		"(data P (Pr (a i64) (b i64))) (def f () -> (i64 (= result 1)) (match (Pr 1 9) ((or (Pr x _) (Pr _ x)) :when (> x 5) 1) (_ 2)))",
		"(data Q (QA (x i64) (y i64)) (QC)) (def f () -> (i64 (= result 1)) (match (QA 1 9) ((or (QA x _) (QA _ x)) :when (> x 5) 1) ((QA _ _) 2) ((QC) 3)))",
		"(def g (l) (match l ((or (cons x _) (cons _ (cons x _))) :when (> x 6) x) (_ 0))) (law g-59 () (g (list 5 9)) 9)",
		"(data (Opt a) (ONone) (OSome (val a))) (def pick ((o (Opt i64)) (n i64)) -> (i64 (<= result 1000)) (requires (and (>= n 2000) (< n 3000))) (match o ((OSome n) :when (> n 1000) 0) ((OSome _) n) ((ONone) 0)))",
		"(data (Opt a) (ONone) (OSome (val a))) (def pick2 ((o (Opt i64)) (n i64)) -> (i64 (<= result 1000)) (requires (and (>= n 2000) (< n 3000))) (match o ((ONone) 0) ((OSome n) :when (> n 1000) 0) ((OSome _) n)))",
		"(data Lst (Nl) (Cns (h i64) (tl Lst))) (def f () -> (i64 (= result 2)) (let ((l (Cns 5 (Cns 6 (Nl))))) (match l ((Cns h l) :when (> h 100) 1) ((Cns h l2) :when (> h 5) 2) (_ 3))))",
		"(data T2 (A2 (h i64) (tt T2)) (B2 (h i64) (tt T2)) (E2)) (def k () -> (i64 (= result 2)) (let ((l (A2 5 (B2 6 (E2))))) (match l ((or (A2 h l) (B2 h l)) :when (> h 100) 1) ((or (A2 h l2) (B2 h l2)) :when (> h 5) 2) (_ 3))))",
		"(def f ((o i64) (n i64)) -> (i64 (<= result 1000)) (requires (and (>= n 2000) (< n 3000))) (match o (n :when (> n 1000) 0) (_ n)))",
		"(struct Pt (x i64) (y i64)) (def spick ((p Pt) (x i64)) -> (i64 (<= result 1000)) (requires (and (>= x 2000) (< x 3000))) (match p ((Pt x y) :when (> x 1000) 0) (_ x)))",
		"(def k (o n) (match o (n :when (> n 1000) 0) (_ n))) (law k-capture () (k 7 2500) 7)",
		"(def ko (o n) (match o ((or (cons n _) (vec n _)) :when (> n 1000) 0) (_ n))) (law ko-capture () (ko (cons 7 9) 2500) 7)",
		"(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 0)) (match b ((Bx v) (- v v))))",
		"(data (Opt a) (ONone) (OSome (val a))) (def f ((o (Opt i64))) -> (i64 (= result 0)) (match o ((ONone) 0) ((OSome n) (if (> n 1152921504606846975) 1 0))))",
		"(struct (Bx a) (val a)) (def f ((b (Bx i64))) -> (i64 (= result 0)) (if (> (Bx-val b) 1152921504606846975) 1 0))",
		"(data Tok (Num (n i64)) (NilTok)) (def f ((x Tok)) -> (i64 (= result 0)) (match x ((NilTok) 0) ((Num n) (if (> n 1152921504606846975) 1 0))))",
		"(def f ((x i64)) -> (i64 (= result x)) (decreases -1) x)",
		"(def f ((n i64)) -> (i64 (= result 0)) (decreases n) (if (<= n 0) 0 (f (- n 1))))",
		"(def f ((n i64)) -> i64 (requires (>= n 0)) (decreases (- n 10)) n)",
	}
}

// Emit a few independently extracted negatives under distinct namespaces with a single prelude import.
// Record half-open source line spans; a missing extraction invalidates the batch, not a kernel result.
// local
func xalStNegChunk(srcs []string, prefix string, idx int64, remaining int64, line int64, texts []string, spans []struct{ Head int64; Tail int64 }) *[]any {
	if ((srcs == nil) || (remaining == 0)) {
		return []any{srcs, idx, bytesConcat(reverse(texts)), reverse(spans)}
	} else {
		pr := xalParseLisp(alHead(srcs))
		if (alHead(pr) == nil) {
			return nil
		} else {
			ok, code, _, _ := xalTranslateProgramOpts(alTail(pr), alCat(prefix, alStr(idx)), true)
			start := func() any { if alTruthy(ok) { return stringFind(code, "namespace ", 0) }; return -1 }()
			if (start < 0) {
				return nil
			} else {
				text := alCat(alSub(code, start, alLen(code)), "\n")
				next := xalStCountNl(text, 0, alLen(text), line)
				return xalStNegChunk(
					alTail(srcs),
					prefix,
					alWrap((idx + 1)),
					alWrap((remaining - 1)),
					next,
					alCons(text, texts),
					alCons(alCons(line, next), spans),
				)
			}
		}
	}
}

// Build N literal integer match arms `(0 0) ... (N-1 N-1)` tail-recursively for wide-match self-test fixtures.
// local
func xalStWideMatchArms(i int64, n int64, acc []string) string {
	if (i >= n) {
		return bytesConcat(reverse(acc))
	} else {
		return xalStWideMatchArms(alWrap((i + 1)), n, alCons(alCat("(", alStr(i), " ", alStr(i), ") "), acc))
	}
}

// Build N small typed defs `(def g0 ((x i64)) -> i64 (fx+ x 0)) ...` for O(N) `tsigs`-cache regression testing.
// local
func xalStManyTypedDefs(i int64, n int64, acc []string) string {
	if (i >= n) {
		return bytesConcat(reverse(acc))
	} else {
		return xalStManyTypedDefs(
			alWrap((i + 1)),
			n,
			alCons(alCat("(def g", alStr(i), " ((x i64)) -> i64 (fx+ x ", alStr(i), "))\n"), acc),
		)
	}
}

// Build a D-deep nested call string `open...open + leaf + close...close` in O(D) for regression tests.
// local
func xalStNestStr(open string, d int64, leaf string, close_2 string, pfxs []string, sfxs []string) string {
	if (d <= 0) {
		return bytesConcat(xalRevAppend(pfxs, alCons(leaf, sfxs)))
	} else {
		return xalStNestStr(open, alWrap((d - 1)), leaf, close_2, alCons(open, pfxs), alCons(close_2, sfxs))
	}
}

// Verify wide `match` extraction (1500 arms), 600 typed defs, and 1500-deep arithmetic/fix61 trees run in O(N).
// !caps: !io
func xalStWideMatch() any {
	arms := xalStWideMatchArms(0, 1500, nil)
	s1 := alCat("(def wm ((x i64)) -> i64 (match x ", arms, "(_ 0)))\n")
	s2 := alCat("(def wm ((x i64)) -> i64 (match x ", arms, "(_ 1)))\n")
	s3 := xalStManyTypedDefs(0, 600, nil)
	s4 := alCat("(def da (x) ", xalStNestStr("(+ 1 ", 1500, "x", ")", nil, nil), ")\n", "(def dfx ((x i64)) -> i64 ", xalStNestStr("(fx+ 1 ", 1500, "x", ")", nil, nil), ")\n")
	s5 := "(def bad ((x int)) -> i64 (fx+ (+ x 1) 2))\n"
	p1 := xalParseLisp(s1)
	p2 := xalParseLisp(s2)
	p3 := xalParseLisp(s3)
	p4 := xalParseLisp(s4)
	p5 := xalParseLisp(s5)
	ok := func() any {
		if (alTruthy(alHead(p1)) &&
			alTruthy(alHead(p2)) &&
			alTruthy(alHead(p3)) &&
			alTruthy(alHead(p4)) &&
			alTruthy(alHead(p5))) {
			ok1, c1, _, _ := xalTranslateProgramOpts(alTail(p1), "WideMatch1", true)
			ok2, c2, _, _ := xalTranslateProgramOpts(alTail(p2), "WideMatch2", true)
			ok3, c3, d3, _ := xalTranslateProgramOpts(alTail(p3), "WideTyped", true)
			ok4, c4, _, _ := xalTranslateProgramOpts(alTail(p4), "DeepArith", true)
			ok5, e5, _, _ := xalTranslateProgramOpts(alTail(p5), "DeepArithNeg", true)
			i1 := func() any { if alTruthy(ok1) { return stringFind(c1, "match:", 0) }; return -1 }()
			i2 := func() any { if alTruthy(ok2) { return stringFind(c2, "match:", 0) }; return -1 }()
			return alAnd(
				ok1,
				func() any {
					return alAnd(
						ok2,
						func() any {
							return alAnd(
								ok3,
								func() any {
									return alAnd(
										ok4,
										func() any {
											return alAnd(
												(!alTruthy(ok5)),
												func() any {
													return alAnd(
														xalStrContainsP(e5, "fixnum-only operator fx+"),
														func() any {
															return alAnd(
																(d3 == 600),
																func() any {
																	return alAnd(
																		xalStrContainsP(c3, "def g599_typed"),
																		func() any {
																			return alAnd(
																				xalStrContainsP(c4, "def dfx_typed"),
																				func() any {
																					return ((i1 >= 0) &&
																						(i2 >= 0) &&
																						(!(alEqual(alSub(c1, i1, alWrap((i1 + 48))), alSub(c2, i2, alWrap((i2 + 48)))))))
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
	}()
	return xalStReport(
		"wide-match-linear-digest",
		ok,
		func() any { if alTruthy(ok) { return "1500-arm match, 600 typed defs, and 1500-deep arith/fx trees extracted in O(N) with distinct Merkle digests" }; return "wide match, 600-def typed, or deep arith/fx extraction failed" }(),
	)
}

// Write bounded batches so Lean starts and imports fewer times without serializing all kernel negatives.
// local
// !caps: !fs
func xalStPrepNegBatches(srcs []string, tmpDir string, prefix string, idx int64, jobs [][]string, keys []any) struct{ Head []any; Tail []any } {
	if (srcs == nil) {
		return struct{ Head []any; Tail []any }{Head: reverse(jobs), Tail: reverse(keys)}
	} else {
		chunk := xalStNegChunk(srcs, prefix, idx, 10, 3, nil, nil)
		if (chunk == nil) {
			return struct{ Head []any; Tail []any }{Head: nil, Tail: []any{nil}}
		} else {
			key := alCat(prefix, alStr(idx))
			path := alCat(tmpDir, "/", key, ".lean")
			writeFile(path, alCat("import AlienPrelude\n\n", alAt(chunk, 2)))
			return xalStPrepNegBatches(
				alAt(chunk, 0),
				tmpDir,
				prefix,
				alAt(chunk, 1),
				alCons([]any{key, path}, jobs),
				alCons([]any{key, path, alAt(chunk, 3)}, keys),
			)
		}
	}
}

