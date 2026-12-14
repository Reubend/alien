// [Alien pure view (go) | 74 fns, 0 structs | 0 effectful]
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
func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }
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

// True for the exact borrow head names (lowercased). Matching is by whole name, never by prefix, so `&rest`,
// `&open` and other `&` markers are never mistaken for a borrow type.
func xaBorHeadP(s any) any {
	return xaStrIn(
		s,
		"&vec",
		"&map",
		"&record",
		"&strbuf",
		"&i64-vec",
		"&f64-vec",
		"&f32-vec",
		"&i32-vec",
		"&u8-vec",
	)
}

// True when a raw type expression is a borrow type: a bare borrow symbol (`&strbuf`) or an application headed by
// one (`(&vec i64)`).
func xaBorTypeP(typ any) any {
	if alTruthy(xaNtNtbP(typ)) {
		return true
	} else if (symbolp(typ) && (!(typ == nil))) {
		return xaBorHeadP(stringDowncase(alStr(typ)))
	} else if (pairp(typ) && symbolp(alHead(typ)) && (!(alHead(typ) == nil))) {
		return xaBorHeadP(stringDowncase(alStr(alHead(typ))))
	} else {
		return nil
	}
}

// Name of a borrow head with its leading `&` removed (`&vec` -> `vec`).
func xaBorTail(s any) any {
	n := alStr(s)
	return alSub(n, 1, alLen(n))
}

// The base type a borrow type erases to: `(&vec T)` -> `(vec T)`, `&strbuf` -> `strbuf`, `(&record ...)` ->
// `(record ...)`. Any other type is returned unchanged.
func xaBorErase(typ any) any {
	if alTruthy(xaNtNtbP(typ)) {
		return nth(1, typ)
	} else if (xaBorTypeP(typ) == nil) {
		return typ
	} else if pairp(typ) {
		return alCons(alSym(xaBorTail(alHead(typ))), alTail(typ))
	} else {
		return alSym(xaBorTail(typ))
	}
}

// The `!` spelling of a borrow type, whose shape rules `xa-type-unique-base` already enforces.
func xaBorToBang(typ any) any {
	if pairp(typ) {
		return alCons(alSym(alCat("!", xaBorTail(alHead(typ)))), alTail(typ))
	} else {
		return alSym(alCat("!", xaBorTail(typ)))
	}
}

// True when the `!` spelling of a borrow type is a well-formed unique type (the same arities `!` accepts), so
// `xa-type-unique-base` on it cannot fail.
func xaBorValidBangP(bang any) any {
	if pairp(bang) {
		return alAnd(
			xaAsmProperListP(bang),
			func() any {
				return func() any {
					s := stringDowncase(alStr(alHead(bang)))
					base := alSub(s, 1, alLen(s))
					argc := xaListLen(alTail(bang))
					if alEqual(base, "record") {
						return true
					} else if alEqual(base, "vec") {
						return (alEqual(argc, 1) || (alEqual(argc, 2) && (!(xaVecnParse(bang) == nil))))
					} else if alEqual(base, "map") {
						return alEqual(argc, 2)
					} else if alTruthy(xaVecnPackedKindP(base)) {
						return (alEqual(argc, 1) && (!(xaVecnParse(bang) == nil)))
					} else {
						return nil
					}
				}()
			},
		)
	} else {
		s := stringDowncase(alStr(bang))
		return xaTypeFbipBaseP(alSub(s, 1, alLen(s)))
	}
}

// Container base code of a borrow type (`"vec"`, `"map"`, `"strbuf"`, a packed kind), raising
// `Type error: invalid borrow type <t>` for a malformed one.
func xaBorBase(typ any) any {
	bang := func() any { if alTruthy(xaNtNtbP(typ)) { return xaBorToBang(nth(2, typ)) }; return xaBorToBang(typ) }()
	if alTruthy(xaBorValidBangP(bang)) {
		return xaTypeUniqueBase(bang)
	} else {
		panic(alCat("Type error: invalid borrow type ", alStr(typ)))
	}
}

// Message for a borrow type outside the top level of a `def` parameter.
func xaBorPosMsg() any {
	return "Type error: borrow annotation & is only allowed at the top level of a def parameter"
}

// Rejects a borrow type in a non-parameter position (a return, binder, field or `&rest` type): returns `t`
// when `typ` is not a borrow type.
func xaBorChkNotHere(typ any) any {
	if alTruthy(xaBorTypeP(typ)) {
		panic(xaBorPosMsg())
	} else {
		return true
	}
}

// Rejects a borrow type on a lambda or `bind` parameter.
func xaBorChkLambdaParam(typ any) any {
	if alTruthy(xaBorTypeP(typ)) {
		panic("Type error: borrow annotation & is not supported in lambda/bind")
	} else {
		return true
	}
}

// True for a borrow slot: `(bor . base)` in a uniqueness table or `(bor base fname)` in a checker environment.
func xaBorSlotP(x any) any {
	return (pairp(x) && alEq(alHead(x), alSym("bor")))
}

// Uniqueness-table slot for a borrow parameter of container base `base`.
func xaBorMkSlot(base any) any {
	return alCons(alSym("bor"), base)
}

// Uniqueness-table slot of one parameter's raw type: a base string for `!`, `(bor . base)` for `&`, else nil.
func xaBorParamSlot(rawt any) any {
	if alTruthy(xaTypeIsUniqueP(rawt)) {
		return xaTypeUniqueBase(rawt)
	} else if alTruthy(xaBorTypeP(rawt)) {
		return xaBorMkSlot(xaBorBase(rawt))
	} else {
		return nil
	}
}

// 60-bit borrow mask of a uniqueness list: bit `i` set for a borrow slot at parameter index `i < 60`. A borrow at
// index 60 or above is checked inside its unit but never published (a cross-unit caller then consumes, which is
// sound).
func xaBorMask(pu any, idx any, acc any) any {
	if ((pu == nil) || (idx >= 60)) {
		return acc
	} else if alTruthy(xaBorSlotP(alHead(pu))) {
		return xaBorMask(alTail(pu), (idx + 1), (acc | alWrap(alShl(1, idx))))
	} else {
		return xaBorMask(alTail(pu), (idx + 1), acc)
	}
}

// Decodes a cross-unit borrow mask into a uniqueness list of arity `ar`, keeping every slot `pu0` already gives
// and turning a set bit over a nil slot into `(bor . "!any")`.
func xaBorMaskMerge(bmask any, pu0 any, idx any, ar any, acc any) any {
	if (idx >= ar) {
		return reverse(acc)
	} else {
		s0 := func() any { if pairp(pu0) { return alHead(pu0) }; return nil }()
		bit := ((idx < 60) && (!(alEqual((bmask & alWrap(alShl(1, idx))), 0))))
		s1 := func() any { if (alTruthy(bit) && (s0 == nil)) { return xaBorMkSlot("!any") }; return s0 }()
		return xaBorMaskMerge(
			bmask,
			func() any { if pairp(pu0) { return alTail(pu0) }; return nil }(),
			(idx + 1),
			ar,
			alCons(s1, acc),
		)
	}
}

// Checker-environment form of a function's uniqueness list: every borrow slot `(bor . base)` becomes
// `(bor base fname)` so later diagnostics can name the borrowing function.
func xaBorEnvPu(pu any, fname any, acc any) any {
	if (pu == nil) {
		return reverse(acc)
	} else {
		s := alHead(pu)
		return xaBorEnvPu(
			alTail(pu),
			fname,
			alCons(func() any { if alTruthy(xaBorSlotP(s)) { return []any{alSym("bor"), alTail(s), fname} }; return s }(), acc),
		)
	}
}

// True for a `ubor` checker value (a borrowed container read outside a borrow position).
func xaBorValP(v any) any {
	return (pairp(v) && alEq(alHead(v), alSym("ubor")))
}

// Raises the borrow-escape diagnostic for value `v` with `verb` (`be returned`, `be stored in vec` ...).
func xaBorErr(v any, verb any) any {
	panic(alCat("Borrow error: borrowed parameter ", alCat(nth(3, v), alCat(" of ", alCat(nth(4, v), alCat(" cannot ", verb))))))
}

// Raises the borrow-escape diagnostic for a borrowed environment entry slot `(bor base fname)` read as `nm`.
func xaBorErrSlot(nm any, slot any, verb any) any {
	return xaBorErr([]any{alSym("ubor"), nth(1, slot), 0, nm, nth(2, slot)}, verb)
}

// Reads a borrowed variable: a read inside a closure body is a capture (checked first, so even a borrow position
// inside a `lambda` is rejected); a borrow position yields `'shared`; anything else yields a `ubor` value.
func xaBorRead(nm any, slot any, vuid any, borrowP any, env any) any {
	if (vuid < xaUqEnvLamfloor(env)) {
		return xaBorErrSlot(nm, slot, "be captured by a closure")
	} else if alTruthy(borrowP) {
		return alSym("shared")
	} else {
		return []any{alSym("ubor"), nth(1, slot), vuid, nm, nth(2, slot)}
	}
}

// Environment slot 0 of a borrowed alias bound from `ubor` value `v`: the alias obeys the same rules.
func xaBorAliasSlot(v any) any {
	return []any{alSym("bor"), nth(1, v), nth(4, v)}
}

// Binds every name of `pnames` as a borrowed alias with slot `slot` (an `mv-let` destructuring a borrowed value).
func xaBorBindAliasList(pnames any, vars any, ld any, ad any, uid any, slot any) any {
	if (pnames == nil) {
		return alCons(vars, uid)
	} else {
		return xaBorBindAliasList(
			alTail(pnames),
			xaAvlPut(alStr(alHead(pnames)), []any{slot, ld, ad, uid}, vars),
			ld,
			ad,
			(uid + 1),
			slot,
		)
	}
}

// Builtins that store an argument inside the container they build or update.
func xaBorStoreCtorP(fname any) any {
	return alAnd(
		stringp(fname),
		func() any {
			return xaStrIn(
				fname,
				"cons",
				"list",
				"list*",
				"vec",
				"map",
				"make-map",
				"pvec",
				"pvec-conj",
				"pvec-set",
				"append",
				"put",
				"map-put",
				"vec-set",
				"vec-set!",
				"vec-push",
				"vec-make",
				"__xa_par_vec",
				"make-vec",
				"hash-set",
				"send",
				"spawn",
				"atom",
				"reset!",
				"box",
				"set-box!",
			)
		},
	)
}

// Decides a `ubor` value reaching a call argument of `fname` at 1-based index `i` with uniqueness slot `pt`:
// a borrow slot re-lends (accepted, `t`); a result-position form (`return-val`, `values`, `catch-return`)
// returns it; a constructor stores it; any other slot passes it to a non-borrowing parameter.
func xaBorCallArg(v any, pt any, i any, fname any) any {
	if alTruthy(xaBorSlotP(pt)) {
		return true
	} else if alTruthy(xaStrIn(
		func() any { if stringp(fname) { return fname }; return "" }(),
		"return-val",
		"values",
		"catch-return",
	)) {
		return xaBorErr(v, "be returned")
	} else if ((pt == nil) && alTruthy(xaBorStoreCtorP(fname))) {
		return xaBorErr(v, alCat("be stored in ", fname))
	} else {
		return xaBorErr(
			v,
			alCat("be passed to non-borrowing parameter ", alCat(alStr(i), alCat(" of ", func() any { if stringp(fname) { return fname }; return "funcall" }()))),
		)
	}
}

// Collects `(vuid . name)` for every bare-symbol `!T` variable an argument list lends to a borrow slot of `pu`,
// so the call's `chk-borrows` frame rejects a sibling argument that consumes or updates it.
func xaBorCollectLent(args any, pu any, env any, acc any) any {
	if ((args == nil) || (pu == nil)) {
		return acc
	} else {
		a0 := alHead(args)
		if (alTruthy(xaBorSlotP(alHead(pu))) && symbolp(a0) && (!(a0 == nil))) {
			hit := xaAvlGet(alStr(a0), xaUqEnvVars(env))
			if ((!(hit == nil)) && stringp(nth(0, alTail(hit)))) {
				return xaBorCollectLent(
					alTail(args),
					alTail(pu),
					env,
					alCons(alCons(nth(3, alTail(hit)), alStr(a0)), acc),
				)
			} else {
				return xaBorCollectLent(alTail(args), alTail(pu), env, acc)
			}
		} else {
			return xaBorCollectLent(alTail(args), alTail(pu), env, acc)
		}
	}
}

// Binder name of the `let` / `let*` frame directly under a `uniq-cast` frame, for the unique-binder diagnostic.
func xaBorCastBinder(rem any) any {
	if (rem == nil) {
		return "?"
	} else {
		fr := alHead(rem)
		if (alEq(alHead(fr), alSym("let-bnd")) || alEq(alHead(fr), alSym("letstar-bnd"))) {
			return alStr(xaMacBndVar(nth(1, fr)))
		} else if alEq(alHead(fr), alSym("par-branch")) {
			return alCat("par-let branch ", alStr(nth(1, fr)))
		} else {
			return "?"
		}
	}
}

// Uniqueness-table update for the cross-unit borrow masks ` ?xb <name>` the linker seeded into `globs`: a callee
// without a local entry in `utbl0` (no XIF1 stub) gets `(bor . "!any")` slots, merged with any ` ?xu` slots
// `utbl` already holds for it, so a caller lends rather than consumes.
func xaBorBuildExt(ks any, globs any, funs any, utbl0 any, utbl any) any {
	if (ks == nil) {
		return utbl
	} else {
		k := alHead(ks)
		if (stringp(k) && (alLen(k) >= 6) && alTruthy(stringEqAt(k, 0, " ?xb "))) {
			nm := alSub(k, 5, alLen(k))
			vhit := xaSbGet(k, globs)
			bmask := func() any { if (vhit == nil) { return 0 }; return alTail(vhit) }()
			fhit := xaSbGet(nm, funs)
			if (numberp(bmask) &&
				(bmask > 0) &&
				(!(fhit == nil)) &&
				(xaSbHasP(nm, utbl0) == nil) &&
				(nth(1, alTail(fhit)) > 0)) {
				old := xaSbGetVal(nm, utbl)
				pu0 := func() any { if pairp(old) { return alHead(old) }; return nil }()
				pu := xaBorMaskMerge(bmask, pu0, 0, nth(1, alTail(fhit)), nil)
				ut1 := xaSbPut(
					" ?has_uniq",
					true,
					xaSbPut(nm, alCons(pu, func() any { if pairp(old) { return alTail(old) }; return nil }()), utbl),
				)
				return xaBorBuildExt(alTail(ks), globs, funs, utbl0, ut1)
			} else {
				return xaBorBuildExt(alTail(ks), globs, funs, utbl0, utbl)
			}
		} else {
			return xaBorBuildExt(alTail(ks), globs, funs, utbl0, utbl)
		}
	}
}

// Value of a `drop-shared` frame tagged `tag`: a `ubor` value assigned by `__xa_setq` escapes (`be stored by
// assignment`), one that is the value arm of `and` / `or` stays borrowed for the enclosing join, and every other
// dropped value is `'shared`.
func xaBorDrop(val any, tag any) any {
	if (xaBorValP(val) == nil) {
		return alSym("shared")
	} else if alEq(tag, alSym("setq")) {
		return xaBorErr(val, "be stored by assignment")
	} else if alEq(tag, alSym("andor")) {
		return val
	} else {
		return alSym("shared")
	}
}

// Value a body-less `cond` clause contributes: its test value when that is borrowed (the clause returns it), else
// `'shared`.
func xaBorTv(val any) any {
	if alTruthy(xaBorValP(val)) {
		return val
	} else {
		return alSym("shared")
	}
}

// Explicit-stack scan: true when any symbol inside a type tree is a borrow head, for positions such as trait method
// signatures where a borrow may appear at no depth.
func xaBorTreeHasLoop(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		if (symbolp(x) && (!(x == nil))) {
			if alTruthy(xaBorHeadP(stringDowncase(alStr(x)))) {
				return true
			} else {
				return xaBorTreeHasLoop(alTail(stk))
			}
		} else if pairp(x) {
			return xaBorTreeHasLoop(alCons(alHead(x), alCons(alTail(x), alTail(stk))))
		} else {
			return xaBorTreeHasLoop(alTail(stk))
		}
	}
}

// Rejects a borrow type anywhere in a trait method's parameter or return types.
func xaBorChkTraitSig(ps any, ret any, mdisp any, tdisp any) any {
	if alTruthy(xaBorTreeHasLoop([]any{ps, ret})) {
		panic(alCat("Trait error: borrow annotation & is not supported in the signature of method ", alCat(mdisp, alCat(" of trait ", tdisp))))
	} else {
		return true
	}
}

// Rejects a user type name beginning with `&` (borrow heads are reserved spellings).
func xaBorChkTypeName(nm any) any {
	if (stringp(nm) && (alLen(nm) > 0) && alEqual(alAt(nm, 0), 38)) {
		panic("Struct error: type names may not begin with &")
	} else {
		return true
	}
}

// The `!T` part of a uniqueness list: borrow slots become nil, and a list with no `!T` slot left becomes nil, for
// consumers (contract pre-state copies) that only track owned parameters.
func xaBorUniqOnly(pu any) any {
	if (xaUqAnyNonnullP(pu) == nil) {
		return nil
	} else {
		return xaBorUniqOnlyLoop(pu, nil)
	}
}

// Worker of `xa-bor-uniq-only`.
func xaBorUniqOnlyLoop(pu any, acc any) any {
	if (pu == nil) {
		return reverse(acc)
	} else {
		return xaBorUniqOnlyLoop(
			alTail(pu),
			alCons(func() any { if stringp(alHead(pu)) { return alHead(pu) }; return nil }(), acc),
		)
	}
}

// `(name . bmask)` pairs of every public function `names` whose uniqueness slots carry a borrow (`UNIQ_BORROW`).
func xaBorCollectBexp(names any, utbl any, acc any) any {
	if ((names == nil) || (utbl == nil)) {
		return acc
	} else {
		fname := alHead(names)
		uhit := func() any {
			h1 := xaSbGet(fname, utbl)
			if (h1 == nil) {
				return xaSbGet(stringDowncase(fname), utbl)
			} else {
				return h1
			}
		}()
		bm := func() any { if ((uhit == nil) || (alTail(uhit) == nil)) { return 0 }; return xaBorMask(alHead(alTail(uhit)), 0, 0) }()
		return xaBorCollectBexp(
			alTail(names),
			utbl,
			func() any { if (bm > 0) { return alCons(alCons(stringDowncase(fname), bm), acc) }; return acc }(),
		)
	}
}

// `(name . bmask)` pairs of the ` ?xb <name>` extern borrow masks this unit's callers were checked against
// (`UNIQ_BORROW_CHECKED`).
func xaBorCollectBchk(ks any, globs any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		if (stringp(k) && (alLen(k) >= 6) && alTruthy(stringEqAt(k, 0, " ?xb "))) {
			vhit := xaSbGet(k, globs)
			bm := func() any { if (vhit == nil) { return 0 }; return alTail(vhit) }()
			return xaBorCollectBchk(
				alTail(ks),
				globs,
				func() any { if (numberp(bm) && (bm > 0)) { return alCons(alCons(alSub(k, 5, alLen(k)), bm), acc) }; return acc }(),
			)
		} else {
			return xaBorCollectBchk(alTail(ks), globs, acc)
		}
	}
}

// Checked borrow pairs of a module (empty without globals).
func xaBorModBchk(mod any) any {
	globs := xaCmodXcmglobs(mod)
	if (globs == nil) {
		return nil
	} else {
		return xaBorCollectBchk(mapKeys(globs), globs, nil)
	}
}

// Prepends one `<tag> <name> <mask>` XAO1 line per pair (sorted by name) onto `acc`.
func xaBorEmitLines(tag any, pairs any, acc any) any {
	if (pairs == nil) {
		return acc
	} else {
		p := alHead(pairs)
		return xaBorEmitLines(
			tag,
			alTail(pairs),
			alCons(xaCat5(tag, xaXaoEsc(alHead(p)), " ", alStr(alTail(p)), "\n"), acc),
		)
	}
}

// XAO1 borrow lines of a unit: `UNIQ_BORROW` for public borrowing functions, `UNIQ_BORROW_CHECKED` for checked
// externs, each only for a non-zero mask (a borrow-free unit's XAO1 text is unchanged).
func xaBorFmtXao(pubs any, mod any, acc any) any {
	__th_1 := acc
	__th_2 := xaBorEmitLines(
		"UNIQ_BORROW ",
		xaXaoSortPairs(xaBorCollectBexp(pubs, xaCmodUtbl(mod), nil), nil),
		__th_1,
	)
	return xaBorEmitLines("UNIQ_BORROW_CHECKED ", xaXaoSortPairs(xaBorModBchk(mod), nil), __th_2)
}

// Records an imported sibling's published borrow mask under ` ?xb <name>` (from its XIF1 stub), so this unit's
// `UNIQ_BORROW_CHECKED` names every borrow its callers relied on. A `&` at index 60 or above has no bit: the stub's
// slot is dropped to an ordinary parameter by `xa-bor-cap60`.
func xaBorRecordXb(name any, pu any, mod any) any {
	bm := xaBorMask(pu, 0, 0)
	if (bm > 0) {
		return xaCmodUpd(mod, _globs, xaSbPut(alCat(" ?xb ", stringDowncase(name)), bm, xaCmodXcmglobs(mod)))
	} else {
		return mod
	}
}

// A cross-unit uniqueness list with every borrow slot at index 60 or above turned into an ordinary parameter: such a
// borrow is never published, so a caller in another unit must consume rather than lend (sound, only less precise).
func xaBorCap60(pu any, idx any, acc any) any {
	if (pu == nil) {
		return reverse(acc)
	} else {
		return xaBorCap60(
			alTail(pu),
			(idx + 1),
			alCons(func() any { if ((idx >= 60) && alTruthy(xaBorSlotP(alHead(pu)))) { return nil }; return alHead(pu) }(), acc),
		)
	}
}

// Alias-expanded twin of `xa-bor-chk-trait-sig` over a parsed trait method record `(mlow mdisp params ret ...)`
// (`params` as `(name . type)` pairs): Pass A runs before alias expansion, so a `(type BV (&vec i64))` alias in a
// method signature is expanded through the trait context's alias table before the borrow ban is applied.
func xaBorChkTraitRec(rec any, tdisp any, ctx any) any {
	return xaBorChkTraitSig(
		xaBorExpParamTys(nth(2, rec), ctx, nil),
		xaTrExpTy(nth(3, rec), nil, ctx),
		nth(1, rec),
		tdisp,
	)
}

// Alias-expanded types of `(name . type)` parameter pairs.
func xaBorExpParamTys(ps any, ctx any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xaBorExpParamTys(
			alTail(ps),
			ctx,
			func() any { if pairp(p) { return alCons(xaTrExpTy(alTail(p), nil, ctx), acc) }; return acc }(),
		)
	}
}

// 60-bit borrow mask of `fname` in uniqueness table `ut` (0 when `ut` is nil or `fname` has no `&` parameters).
func xaBorUtblBmask(fname any, ut any) any {
	if (ut == nil) {
		return 0
	} else {
		uhit := xaUqUtblGet(fname, ut)
		if (pairp(uhit) && pairp(alTail(uhit)) && pairp(alHead(alTail(uhit)))) {
			return xaBorMask(alHead(alTail(uhit)), 0, 0)
		} else {
			return 0
		}
	}
}

// Returns `cmod` with cross-unit ` ?xu`/` ?xb` masks merged into its uniqueness table (a no-op when absent).
func xaBorCmodWithExt(cmod any) any {
	ut0 := xaCmodUtbl(cmod)
	ut1 := xaUqBuildTbl(xaCmodXcmfuns(cmod), ut0, xaCmodXcmglobs(cmod))
	if alEq(ut1, ut0) {
		return cmod
	} else {
		return xaCmodSetUtbl(cmod, ut1)
	}
}

// True when `th` is a zero-arg compiler-generated `par-let` thunk `(lambda () body)`.
func xaBorpThunkP(th any) any {
	return (pairp(th) &&
		symbolp(alHead(th)) &&
		alEqual(alStr(alHead(th)), "lambda") &&
		pairp(alTail(th)) &&
		(nth(1, th) == nil) &&
		pairp(alTail(alTail(th))) &&
		(alTail(alTail(alTail(th))) == nil))
}

// True when every element of `ths` is a `(lambda () body)` thunk.
func xaBorpThunksP(ths any) any {
	if (ths == nil) {
		return true
	} else if (pairp(ths) == nil) {
		return nil
	} else if alTruthy(xaBorpThunkP(alHead(ths))) {
		return xaBorpThunksP(alTail(ths))
	} else {
		return nil
	}
}

// True when `args` of `__xa_par_run` is the compiler-generated shape `((__xa_par_vec (lambda () body) ...))`.
func xaBorpShapeP(args any) any {
	return alAnd(
		pairp(args),
		func() any {
			return alAnd(
				(alTail(args) == nil),
				func() any {
					return func() any {
						v := alHead(args)
						return alAnd(
							pairp(v),
							func() any {
								return alAnd(
									symbolp(alHead(v)),
									func() any {
										return alAnd(
											alEqual(alStr(alHead(v)), "__xa_par_vec"),
											func() any {
												return alAnd(pairp(alTail(v)), func() any { return xaBorpThunksP(alTail(v)) })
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
}

// True when `kstk` contains an enclosing `par-branch` frame (lexically nested `par-let`).
func xaBorpInBranchP(kstk any) any {
	if (kstk == nil) {
		return nil
	} else if (pairp(alHead(kstk)) && alEq(alHead(alHead(kstk)), alSym("par-branch"))) {
		return true
	} else {
		return xaBorpInBranchP(alTail(kstk))
	}
}

// Raises one of the exact Pillar B diagnostics (B1, B2, B3) for a branch index.
func xaBorpErr(kind any, ctx any, vnm any) any {
	panic(func() any {
	if alEq(kind, alSym("b1")) {
		return alCat("Borrow error: par-let branch ", alCat(alStr(ctx), alCat(" cannot return the borrowed variable ", vnm)))
	} else if alEq(kind, alSym("b2")) {
		return alCat("Borrow error: par-let branch ", alCat(alStr(ctx), alCat(" cannot consume or update the outer unique variable ", alCat(vnm, "; par-let branches may only read it"))))
	} else {
		return alCat("Borrow error: par-let branch ", alCat(alStr(ctx), alCat(" cannot assign the outer variable ", vnm)))
	}
}())
}

// Enters a compiler-generated `par-let` under the outer lambda floor, or falls back to closure capture when lexically nested.
func xaBorpEval(args any, env any, dead any, uid any, kstk any, state any) any {
	if alTruthy(xaBorpInBranchP(kstk)) {
		return xaUqEvalFnArgs(
			args,
			0,
			nil,
			"__xa_par_run",
			env,
			dead,
			uid,
			alCons([]any{alSym("ret-shared")}, kstk),
			state,
		)
	} else {
		bodies := xaMpatFieldSubs(alTail(alHead(args)), nil)
		return xaUqEval(
			alHead(bodies),
			nil,
			env,
			dead,
			uid,
			alCons([]any{alSym("par-branch"), 1, alTail(bodies), dead, uid, env}, kstk),
			state,
		)
	}
}

// Rejects a `par-let` branch result that is a borrowed `ubor` or an outer `!T` owner (`vuid < floor`) with B1.
func xaBorpChkResult(i any, val any, floor any) any {
	if alTruthy(xaBorValP(val)) {
		return xaBorpErr(alSym("b1"), i, nth(3, val))
	} else if (pairp(val) && alEq(alHead(val), alSym("uvar")) && (nth(2, val) < floor)) {
		return xaBorpErr(alSym("b1"), i, nth(3, val))
	} else {
		return true
	}
}

// Finds the outer variable name bound to `target-uid` in `vars` (or `"?"` if absent).
func xaBorpUidName(ks any, vars any, targetUid any) any {
	if (ks == nil) {
		return "?"
	} else {
		k := alHead(ks)
		ent := alGet(vars, k)
		if (pairp(ent) && alEqual(nth(3, ent), targetUid)) {
			return k
		} else {
			return xaBorpUidName(alTail(ks), vars, targetUid)
		}
	}
}

// Rejects any outer unique variable (`uid < floor` live before `par-let`) consumed inside branch `i` with B2.
func xaBorpOuterDead(i any, us any, stop any, preDead any, floor any, env any, found any) any {
	if ((us == nil) || alEq(us, stop)) {
		if (found == nil) {
			return true
		} else {
			vars := xaUqEnvVars(env)
			return xaBorpErr(
				alSym("b2"),
				i,
				xaBorpUidName(
					func() any { if (vars == nil) { return nil }; return mapKeys(vars) }(),
					vars,
					found,
				),
			)
		}
	} else {
		u := alHead(us)
		hit := ((u < floor) && (xaUqDeadHasP(u, preDead) == nil))
		return xaBorpOuterDead(
			i,
			alTail(us),
			stop,
			preDead,
			floor,
			env,
			func() any { if alTruthy(hit) { return u }; return found }(),
		)
	}
}

// Continuation for a `par-branch` frame: enforces B1/B2 on branch `i`, then advances to the next branch or exits with `'shared`.
func xaBorpCont(fr any, val any, dead any, uid any, rem any, state any) any {
	i := nth(1, fr)
	bodies := nth(2, fr)
	preDead := nth(3, fr)
	floor := nth(4, fr)
	env := nth(5, fr)
	_rchk := xaBorpChkResult(i, val, floor)
	_dchk := xaBorpOuterDead(i, alTail(dead), alTail(preDead), preDead, floor, env, nil)
	if (bodies == nil) {
		return xaUqCont(alSym("shared"), preDead, uid, rem, state)
	} else {
		return xaUqEval(
			alHead(bodies),
			nil,
			env,
			preDead,
			uid,
			alCons([]any{alSym("par-branch"), (i + 1), alTail(bodies), preDead, uid, env}, rem),
			state,
		)
	}
}

// Rejects `__xa_setq` of a global (`hit` nil) or outer local (`vuid < floor`) inside any enclosing `par-branch` with B3.
func xaBorpChkSetq(vn any, hit any, kstk any) any {
	if (kstk == nil) {
		return true
	} else if (pairp(alHead(kstk)) && alEq(alHead(alHead(kstk)), alSym("par-branch"))) {
		fr := alHead(kstk)
		i := nth(1, fr)
		floor := nth(4, fr)
		if ((hit == nil) || (nth(3, alTail(hit)) < floor)) {
			return xaBorpErr(alSym("b3"), i, vn)
		} else {
			return xaBorpChkSetq(vn, hit, alTail(kstk))
		}
	} else {
		return xaBorpChkSetq(vn, hit, alTail(kstk))
	}
}

// True when `sk` holds at least one valid PTW container kind (single kind symbol or non-empty `pidx -> kind` map).
func xaAirPtwSkNonemptyP(sk any) any {
	if (sk == nil) {
		return nil
	} else if symbolp(sk) {
		return xaAirPtwKindOkP(sk)
	} else if mapp(sk) {
		return (alLen(sk) > 0)
	} else {
		return nil
	}
}

// Uniform kind symbol when every entry in `kmap` shares one kind, else nil (heterogeneous `'mix` or empty).
// local
func xaAirPtwKmapUniform(ks any, kmap any, cur any) any {
	if (ks == nil) {
		return cur
	} else {
		k := alGet(kmap, alHead(ks))
		if (k == nil) {
			return nil
		} else if (cur == nil) {
			return xaAirPtwKmapUniform(alTail(ks), kmap, k)
		} else if alEq(k, cur) {
			return xaAirPtwKmapUniform(alTail(ks), kmap, cur)
		} else {
			return nil
		}
	}
}

// Return the single uniform kind symbol of `sk` (for GFP return-kind seeding), or nil for heterogeneous `'mix` maps.
func xaAirPtwSkUniform(sk any) any {
	if (sk == nil) {
		return nil
	} else if symbolp(sk) {
		if alTruthy(xaAirPtwKindOkP(sk)) {
			return sk
		} else {
			return nil
		}
	} else if mapp(sk) {
		return xaAirPtwKmapUniform(mapKeys(sk), sk, nil)
	} else {
		return nil
	}
}

// True when at least two entries of `plist` require the same container kind `want-k` (requiring disjoint provenance roots).
func xaAirPtwKindDupP(plist any, sk any, wantK any, seen any) any {
	if (plist == nil) {
		return nil
	} else if alEq(xaAirPtwParamKind(sk, alHead(alHead(plist))), wantK) {
		if alTruthy(seen) {
			return true
		} else {
			return xaAirPtwKindDupP(alTail(plist), sk, wantK, true)
		}
	} else {
		return xaAirPtwKindDupP(alTail(plist), sk, wantK, seen)
	}
}

// Seed entry provenance state `pnm -> ('any . pidx)` for local demand-driven writable-param discovery.
// local
func xaAirPtwSeedProv(vps any, acc any) any {
	if (vps == nil) {
		return acc
	} else {
		p := alHead(vps)
		return xaAirPtwSeedProv(alTail(vps), alPut(acc, alTail(p), alCons(alSym("any"), alHead(p))))
	}
}

// Transfer one block's instructions for local provenance discovery (propagates entry param index across copies and FBIP sets).
// local
func xaAirPtwProvXfer(insts any, i any, n any, st any) any {
	if (i >= n) {
		return st
	} else {
		ins := xaAirVInstAt(insts, i)
		op := xaAirPwfOp(ins)
		args := xaAirInstArgs(ins)
		dst := xaAirPwfDst(ins)
		if (alEqual(op, "l.copy") || alEqual(op, "h.refine")) {
			v := func() any { if pairp(args) { return xaAirPwfVar(alHead(args)) }; return nil }()
			vk := func() any { if (v == nil) { return nil }; return alGet(st, v) }()
			st1 := func() any {
				if (dst == nil) {
					return st
				} else if (vk == nil) {
					return xaAirPwfKill(st, dst)
				} else {
					return alPut(st, dst, vk)
				}
			}()
			return xaAirPtwProvXfer(insts, alWrap((i + 1)), n, st1)
		} else if (alEqual(op, "call.rt") && alTruthy(xaAirPtwFbipRtP(xaAirVCalleeName(args)))) {
			v := func() any { if (pairp(args) && pairp(alTail(args))) { return xaAirPwfVar(nth(1, args)) }; return nil }()
			ve := func() any { if (v == nil) { return nil }; return alGet(st, v) }()
			st1 := func() any { if ((!(ve == nil)) && (!(dst == nil))) { return alPut(st, dst, ve) }; return xaAirPtwKillDsts(xaAirInstDsts(ins), st) }()
			return xaAirPtwProvXfer(insts, alWrap((i + 1)), n, st1)
		} else {
			return xaAirPtwProvXfer(insts, alWrap((i + 1)), n, xaAirPtwKillDsts(xaAirInstDsts(ins), st))
		}
	}
}

// Single RPO pass for local entry-parameter provenance discovery.
// local
func xaAirPtwProvPass(rpo any, blocks any, preds any, deadf any, exits any, entrySt any, strictP any) any {
	if (rpo == nil) {
		return exits
	} else {
		b := alHead(rpo)
		if alHas(deadf, b) {
			return xaAirPtwProvPass(alTail(rpo), blocks, preds, deadf, exits, entrySt, strictP)
		} else {
			blk := alVecRef(blocks, b)
			es := alGet(preds, b)
			bps := xaAirBlkParams(blk)
			st0 := func() any {
				if ((b == 0) && (es == nil)) {
					return entrySt
				} else if (b == 0) {
					return alTail(xaAirPtwJoinEdges(es, exits, bps, entrySt, map[any]any{}, nil, strictP, deadf))
				} else {
					jr := xaAirPtwJoinEdges(es, exits, bps, map[any]any{}, map[any]any{}, true, strictP, deadf)
					return xaAirR2mMergeMap(mapKeys(alTail(jr)), alTail(jr), xaAirPtwKillParams(bps, alHead(jr)))
				}
			}()
			insts := xaAirBlkInsts(blk)
			st1 := xaAirPtwProvXfer(insts, 0, xaAirVNinsts(insts), st0)
			return xaAirPtwProvPass(alTail(rpo), blocks, preds, deadf, alPut(exits, b, st1), entrySt, strictP)
		}
	}
}

// Bounded fixpoint for local entry-parameter provenance discovery.
// local
func xaAirPtwProvFp(rpo any, blocks any, preds any, deadf any, est any, exits any, prev any, rounds any) any {
	if (rounds <= 0) {
		return nil
	} else {
		nex := xaAirPtwProvPass(rpo, blocks, preds, deadf, exits, est, (!(prev == nil)))
		if ((!(prev == nil)) && alEqual(nex, prev)) {
			return nex
		} else {
			return xaAirPtwProvFp(rpo, blocks, preds, deadf, est, nex, nex, alWrap((rounds - 1)))
		}
	}
}

// Flatten per-block provenance exits `ex` into a `var -> pidx` map for caller-to-callee argument resolution.
// local
func xaAirPtwFlatSt(ks any, st any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		r := xaAirPtwVroot(alGet(st, k))
		return xaAirPtwFlatSt(
			alTail(ks),
			st,
			func() any { if numberp(r) { return alPut(acc, k, r) }; return acc }(),
		)
	}
}

// Collect `var -> pidx` across all converged blocks in `ex` (seeded with direct entry params `vps`).
// local
func xaAirPtwFlatExits(bs any, ex any, acc any) any {
	if (bs == nil) {
		return acc
	} else {
		st := alGet(ex, alHead(bs))
		return xaAirPtwFlatExits(
			alTail(bs),
			ex,
			func() any { if (st == nil) { return acc }; return xaAirPtwFlatSt(mapKeys(st), st, acc) }(),
		)
	}
}

// Map each local setter site's container root to its required kind in `kmap`; returns `(kmap . unmatched-p)` or `'conflict`.
// local
func xaAirPtwSitesKmap(sites any, ex any, kmap any, unm any) any {
	if (sites == nil) {
		return alCons(kmap, unm)
	} else {
		s := alHead(sites)
		st := alGet(ex, nth(0, s))
		ve := func() any { if (st == nil) { return nil }; return alGet(st, nth(4, s)) }()
		pidx := xaAirPtwVroot(ve)
		sk := nth(5, s)
		if (!numberp(pidx)) {
			return xaAirPtwSitesKmap(alTail(sites), ex, kmap, true)
		} else {
			old := alGet(kmap, pidx)
			if ((!(old == nil)) && (!(alEq(old, sk)))) {
				return alSym("conflict")
			} else if ((old == nil) && (alLen(kmap) >= 4)) {
				return alSym("conflict")
			} else {
				return xaAirPtwSitesKmap(alTail(sites), ex, alPut(kmap, pidx, sk), unm)
			}
		}
	}
}

// Take at most `n` entries from list `xs` in order.
// local
func xaAirPtwTakeN(xs any, n int64, acc any) any {
	if ((xs == nil) || (n <= 0)) {
		return reverse(acc)
	} else {
		return xaAirPtwTakeN(alTail(xs), alWrap((n - 1)), alCons(alHead(xs), acc))
	}
}

// Build a uniform `pidx -> sk` map for every `(pidx . _)` in `plist`.
// local
func xaAirPtwUniformKmap(plist any, sk any, acc any) any {
	if (plist == nil) {
		return acc
	} else {
		return xaAirPtwUniformKmap(alTail(plist), sk, alPut(acc, alHead(alHead(plist)), sk))
	}
}

// Try uniform-kind prefixes of `vps` of lengths `k..4` in ascending order so unannotated non-container tail params stay out.
// local
func xaAirPtwTryUniformPrefix(k any, rpo any, blocks any, preds any, deadf any, sites any, vps any, sk0 any) any {
	if (k > 4) {
		return nil
	} else {
		vk := xaAirPtwTakeN(vps, k, nil)
		if alTruthy(xaAirPtwLocalSitesOkP(rpo, blocks, preds, deadf, sites, vk, sk0)) {
			return []any{vk, xaAirPtwUniformKmap(vk, sk0, map[any]any{})}
		} else if (xaListLen(vk) < k) {
			return nil
		} else {
			return xaAirPtwTryUniformPrefix(alWrap((k + 1)), rpo, blocks, preds, deadf, sites, vps, sk0)
		}
	}
}

// Discover exact `(plist kmap prov-m)` for one PTW candidate (supports `'mix` kinds and up to 4 writable params), or nil.
// Uses forward RPO pass `ex1` to seed `prov-m` (and callee-rejoined loop-param sites) so back-edges fed by callee twin
// returns do not erase entry-param provenance before `prop-kinds`; `xa-air-ptw-verify-fp` enforces full strict soundness.
func xaAirPtwInferLocal(rpo any, blocks any, preds any, deadf any, sites any, vps any, callees any) any {
	est := xaAirPtwSeedProv(vps, map[any]any{})
	ex1 := xaAirPtwProvPass(rpo, blocks, preds, deadf, map[any]any{}, est, nil)
	ex := xaAirPtwProvFp(rpo, blocks, preds, deadf, est, ex1, ex1, 7)
	pm0 := xaAirPtwFlatSt(mapKeys(est), est, map[any]any{})
	pm1 := xaAirPtwFlatExits(mapKeys(ex1), ex1, pm0)
	provM := func() any { if (ex == nil) { return pm1 }; return xaAirPtwFlatExits(mapKeys(ex), ex, pm1) }()
	if (sites == nil) {
		return []any{nil, map[any]any{}, provM}
	} else if (ex == nil) {
		return nil
	} else {
		kr0 := xaAirPtwSitesKmap(sites, ex, map[any]any{}, nil)
		kr := func() any { if (pairp(kr0) && alTruthy(alTail(kr0)) && pairp(callees)) { return xaAirPtwSitesKmap(sites, ex1, map[any]any{}, nil) }; return kr0 }()
		if alEq(kr, alSym("conflict")) {
			return nil
		} else if (!alTruthy(alTail(kr))) {
			km := alHead(kr)
			if (alLen(km) == 0) {
				return nil
			} else {
				return []any{xaAirPtwFilterVps(vps, km, nil), km, provM}
			}
		} else if pairp(callees) {
			return []any{xaAirPtwFilterVps(vps, alHead(kr), nil), alHead(kr), provM}
		} else {
			sk0 := xaAirPtwSitesKind(sites, nil)
			if ((sk0 == nil) || alEq(sk0, alSym("mix"))) {
				return nil
			} else {
				pr := xaAirPtwTryUniformPrefix(1, rpo, blocks, preds, deadf, sites, vps, sk0)
				if (pr == nil) {
					return nil
				} else {
					return []any{nth(0, pr), nth(1, pr), provM}
				}
			}
		}
	}
}

// Merge callee `cplist`/`csk` parameter demands for call args `cargs` into caller `kmap`, or return `'conflict`.
// local
func xaAirPtwPropMergeArgs(cplist any, cargs any, csk any, provM any, kmap any) any {
	if ((cplist == nil) || alEq(kmap, alSym("conflict"))) {
		return kmap
	} else {
		cidx := alHead(alHead(cplist))
		ck := xaAirPtwParamKind(csk, cidx)
		ca := nth(cidx, cargs)
		cv := func() any { if (ca == nil) { return nil }; return xaAirPwfVar(ca) }()
		pidx := func() any { if (cv == nil) { return nil }; return alGet(provM, cv) }()
		if ((ck == nil) || (!numberp(pidx))) {
			return xaAirPtwPropMergeArgs(alTail(cplist), cargs, csk, provM, kmap)
		} else {
			old := alGet(kmap, pidx)
			if ((!(old == nil)) && (!(alEq(old, ck)))) {
				return alSym("conflict")
			} else if ((old == nil) && (alLen(kmap) >= 4)) {
				return alSym("conflict")
			} else {
				return xaAirPtwPropMergeArgs(alTail(cplist), cargs, csk, provM, alPut(kmap, pidx, ck))
			}
		}
	}
}

// Propagate per-param writable kind demands from candidate callees `cs` into caller `kmap` (up to 4 writable params).
func xaAirPtwPropCallees(cs any, cands any, provM any, kmap any) any {
	if ((cs == nil) || alEq(kmap, alSym("conflict"))) {
		return kmap
	} else {
		c := alHead(cs)
		cr := alGet(cands, alHead(alTail(c)))
		if ((cr == nil) || (!(alTruthy(xaAirPtwSkNonemptyP(alVecRef(cr, 3)))))) {
			return xaAirPtwPropCallees(alTail(cs), cands, provM, kmap)
		} else {
			return xaAirPtwPropCallees(
				alTail(cs),
				cands,
				provM,
				xaAirPtwPropMergeArgs(alVecRef(cr, 1), alTail(alTail(c)), alVecRef(cr, 3), provM, kmap),
			)
		}
	}
}

// Self-test helper verifying 3-param same-kind pairwise aliasing rejection (`0==1`, `0==2`, `1==2`) and heterogeneous
// `'mix` kind-map validation (including mixed `{i64, f64, f64}` aliasing rejection) in `xa-air-ptw-call-args-ok-p`.
func xaAirPtwStMix3OkP() any {
	st := alPut(alPut(alPut(alPut(alPut(map[any]any{}, "a", alCons(alSym("f64"), "ra")), "b", alCons(alSym("f64"), "rb")), "c", alCons(alSym("f64"), "rc")), "iv", alCons(alSym("i64"), "ri")), "uv", alCons(alSym("u8"), "ru"))
	pl3 := []any{alCons(0, "p0"), alCons(1, "p1"), alCons(2, "p2")}
	km3 := alPut(alPut(alPut(map[any]any{}, 0, alSym("i64")), 1, alSym("f64")), 2, alSym("u8"))
	kmDup := alPut(alPut(alPut(map[any]any{}, 0, alSym("i64")), 1, alSym("f64")), 2, alSym("f64"))
	return alAnd(
		xaAirPtwCallArgsOkP(
			pl3,
			[]any{[]any{alSym("var"), "a"}, []any{alSym("var"), "b"}, []any{alSym("var"), "c"}},
			st,
			alSym("f64"),
		),
		func() any {
			return alAnd(
				(!(alTruthy(xaAirPtwCallArgsOkP(
					pl3,
					[]any{[]any{alSym("var"), "a"}, []any{alSym("var"), "a"}, []any{alSym("var"), "c"}},
					st,
					alSym("f64"),
				)))),
				func() any {
					return alAnd(
						(!(alTruthy(xaAirPtwCallArgsOkP(
							pl3,
							[]any{[]any{alSym("var"), "a"}, []any{alSym("var"), "b"}, []any{alSym("var"), "a"}},
							st,
							alSym("f64"),
						)))),
						func() any {
							return alAnd(
								(!(alTruthy(xaAirPtwCallArgsOkP(
									pl3,
									[]any{[]any{alSym("var"), "a"}, []any{alSym("var"), "b"}, []any{alSym("var"), "b"}},
									st,
									alSym("f64"),
								)))),
								func() any {
									return alAnd(
										xaAirPtwCallArgsOkP(
											pl3,
											[]any{[]any{alSym("var"), "iv"}, []any{alSym("var"), "a"}, []any{alSym("var"), "uv"}},
											st,
											km3,
										),
										func() any {
											return alAnd(
												(!(alTruthy(xaAirPtwCallArgsOkP(
													pl3,
													[]any{[]any{alSym("var"), "a"}, []any{alSym("var"), "iv"}, []any{alSym("var"), "uv"}},
													st,
													km3,
												)))),
												func() any {
													return alAnd(
														xaAirPtwCallArgsOkP(
															pl3,
															[]any{[]any{alSym("var"), "iv"}, []any{alSym("var"), "a"}, []any{alSym("var"), "b"}},
															st,
															kmDup,
														),
														func() any {
															return (!(alTruthy(xaAirPtwCallArgsOkP(
																pl3,
																[]any{[]any{alSym("var"), "iv"}, []any{alSym("var"), "a"}, []any{alSym("var"), "a"}},
																st,
																kmDup,
															))))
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
}

