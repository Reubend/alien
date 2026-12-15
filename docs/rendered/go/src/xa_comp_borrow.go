// [Alien pure view (go) | 130 fns, 0 structs | 0 effectful]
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
		} else if (alEqual(op, "l.select") && (xaListLen(args) == 3) && (!(dst == nil))) {
			va := xaAirPwfVar(nth(1, args))
			vb := xaAirPwfVar(nth(2, args))
			mv := func() any { if ((va == nil) || (vb == nil)) { return nil }; return xaAirPtwMeetVal(alGet(st, va), alGet(st, vb)) }()
			st1 := func() any { if (mv == nil) { return xaAirPwfKill(st, dst) }; return alPut(st, dst, mv) }()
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

// Self-test helper verifying root-PTW `cold-ok` `fbox` alignment (rejecting `fbox` after `call ro_id`, accepting clean `fbox`)
// and `ext-tc` kill-on-return in `xa-air-ptw-root-xfer`.
func xaAirPtwStRootFboxOkP() any {
	iRo := xaAirMkInst(
		[]any{[]any{"y", "i64"}},
		"call",
		[]any{[]any{alSym("imm-sym"), "ro_id"}, []any{alSym("var"), "i"}},
		nil,
		nil,
		nil,
	)
	iAl := xaAirMkInst(
		[]any{[]any{"p0", "ptr"}},
		"l.alloc",
		[]any{[]any{alSym("imm-i"), 16}, []any{alSym("imm-i"), 4312}},
		nil,
		nil,
		nil,
	)
	iSt := xaAirMkInst(
		nil,
		"l.store",
		[]any{
			[]any{alSym("imm-type"), "f64"},
			[]any{alSym("var"), "p0"},
			[]any{alSym("imm-i"), 8},
			[]any{alSym("var"), "fv"},
		},
		nil,
		nil,
		nil,
	)
	iTg := xaAirMkInst(
		[]any{[]any{"bx", "val"}},
		"l.tag",
		[]any{[]any{alSym("var"), "p0"}, []any{alSym("imm-i"), 5}},
		nil,
		nil,
		nil,
	)
	iFb := xaAirMkInst(
		[]any{[]any{"v1", "val"}},
		"call.rt",
		[]any{
			[]any{alSym("imm-sym"), "rt_fbip_f64_vec_set"},
			[]any{alSym("var"), "v"},
			[]any{alSym("var"), "i"},
			[]any{alSym("var"), "bx"},
		},
		nil,
		nil,
		nil,
	)
	iLf := xaAirMkInst(
		[]any{[]any{"v2", "val"}},
		"call",
		[]any{[]any{alSym("imm-sym"), "leaf_f"}, []any{alSym("var"), "v1"}, []any{alSym("var"), "i"}},
		nil,
		nil,
		nil,
	)
	iEx := xaAirMkInst(
		[]any{[]any{"c", "val"}},
		"call",
		[]any{[]any{alSym("imm-sym"), "b_ext"}, []any{alSym("var"), "v"}},
		nil,
		nil,
		nil,
	)
	iL2 := xaAirMkInst(
		[]any{[]any{"v3", "val"}},
		"call",
		[]any{[]any{alSym("imm-sym"), "leaf_f"}, []any{alSym("var"), "v"}, []any{alSym("var"), "i"}},
		nil,
		nil,
		nil,
	)
	recL := []any{nil, []any{alCons(0, "v")}, nil, alSym("f64"), nil, nil, nil, nil, nil, nil, nil}
	tw := alPut(alPut(map[any]any{}, "leaf_f", recL), "b_ext", recL)
	env := []any{
		tw,
		alPut(map[any]any{}, "ro_id", true),
		alPut(map[any]any{}, "leaf_f", alSym("f64")),
		alPut(map[any]any{}, "b_ext", true),
	}
	st0 := alPut(map[any]any{}, "v", alCons(alSym("f64"), "v"))
	uses := alPut(alPut(map[any]any{}, "p0", 2), "bx", 1)
	rNeg := xaAirPtwRootXfer(
		[]any{iRo, iAl, iSt, iTg, iFb, iLf},
		0,
		6,
		true,
		st0,
		env,
		uses,
		map[any]any{},
		nil,
		0,
		nil,
	)
	rPos := xaAirPtwRootXfer(
		[]any{iAl, iSt, iTg, iFb, iLf},
		0,
		5,
		true,
		st0,
		env,
		uses,
		map[any]any{},
		nil,
		0,
		nil,
	)
	rExt := xaAirPtwRootXfer([]any{iEx, iL2}, 0, 2, nil, st0, env, uses, map[any]any{}, nil, 0, nil)
	return ((alLen(alHead(rNeg)) == 0) &&
		(alHead(alTail(rNeg)) == 0) &&
		(alLen(alHead(rPos)) > 0) &&
		(alHead(alTail(rPos)) == 1) &&
		(alLen(alHead(rExt)) == 0) &&
		(alHead(alTail(rExt)) == 1))
}

// Construct a prefixed fresh block/SSA name `<pfx><tag>_<sfx>`.
func xaAirPtwNmP(pfx any, s any, fs any) any {
	return alCat(pfx, alCat(s, alCat("_", fs)))
}

// True when operand `op` is a `var` carrying the `"fix"` fact in `valtbl`.
func xaAirPtwValFixP(op any, valtbl any) any {
	return alAnd(
		(!(valtbl == nil)),
		func() any {
			return alAnd(
				alEq(xaAirVOpTag(op), alSym("var")),
				func() any {
					return xaAirOptLicmTagP(xaAirVValFacts(xaAirVOpArg1(op), valtbl), "fix")
				},
			)
		},
	)
}

// Match a 4-inst cold `fbox` sequence (`l.alloc 16 4312`, `l.store f64`, `l.tag 5`, `call.rt rt_fbip_f{64,32}_vec_set`)
// starting at `insts[k]`, verifying local-only uses of `p0` (2) and `bx` (1); returns `(kind v idx fv dst)` or nil.
func xaAirPtwMatchFboxAt(insts any, k int64, n int64, uses any) any {
	if (alWrap((k + 4)) > n) {
		return nil
	} else {
		i0 := xaAirVInstAt(insts, k)
		i1 := xaAirVInstAt(insts, alWrap((k + 1)))
		i2 := xaAirVInstAt(insts, alWrap((k + 2)))
		i3 := xaAirVInstAt(insts, alWrap((k + 3)))
		a0 := xaAirInstArgs(i0)
		a1 := xaAirInstArgs(i1)
		a2 := xaAirInstArgs(i2)
		a3 := xaAirInstArgs(i3)
		p0 := xaAirPwfDst(i0)
		bx := xaAirPwfDst(i2)
		dst := xaAirPwfDst(i3)
		rtn := func() any { if (alEqual(xaAirPwfOp(i3), "call.rt") && (xaListLen(a3) == 4) && (!(dst == nil))) { return xaAirVCalleeName(a3) }; return nil }()
		kind := func() any {
			if alEqual(rtn, "rt_fbip_f64_vec_set") {
				return alSym("f64")
			} else if alEqual(rtn, "rt_fbip_f32_vec_set") {
				return alSym("f32")
			} else {
				return nil
			}
		}()
		if ((!(kind == nil)) &&
			(!(p0 == nil)) &&
			(!(bx == nil)) &&
			(xaAirInstAttrs(i0) == nil) &&
			(xaAirInstAttrs(i1) == nil) &&
			(xaAirInstAttrs(i2) == nil) &&
			(xaAirInstAttrs(i3) == nil) &&
			alEqual(xaAirPwfOp(i0), "l.alloc") &&
			alEqual(a0, []any{[]any{alSym("imm-i"), 16}, []any{alSym("imm-i"), 4312}}) &&
			alEqual(xaAirPwfOp(i1), "l.store") &&
			(xaListLen(a1) == 4) &&
			alEqual(nth(0, a1), []any{alSym("imm-type"), "f64"}) &&
			alEqual(xaAirPwfVar(nth(1, a1)), p0) &&
			alEqual(nth(2, a1), []any{alSym("imm-i"), 8}) &&
			alEqual(xaAirPwfOp(i2), "l.tag") &&
			(xaListLen(a2) == 2) &&
			alEqual(xaAirPwfVar(nth(0, a2)), p0) &&
			alEqual(nth(1, a2), []any{alSym("imm-i"), 5}) &&
			alEqual(xaAirPwfVar(nth(3, a3)), bx) &&
			(xaAirIpaGetCnt(uses, p0) == 2) &&
			(xaAirIpaGetCnt(uses, bx) == 1)) {
			return []any{kind, nth(1, a3), nth(2, a3), nth(3, a1), dst}
		} else {
			return nil
		}
	}
}

// Add a `"fix"` fact to `vt` for every `l.fix.word` result of `insts[i..n)` (a fixnum by construction).
// local
func xaAirPtwFixwordVtInsts(insts any, i int64, n int64, vt any) any {
	if (i >= n) {
		return vt
	} else {
		ins := xaAirVInstAt(insts, i)
		d := xaAirPwfDst(ins)
		e := func() any { if (d == nil) { return nil }; return alGet(vt, d) }()
		return xaAirPtwFixwordVtInsts(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if ((!(d == nil)) && alEqual(xaAirPwfOp(ins), "l.fix.word")) { return alPut(vt, d, func() any { if pairp(e) { return []any{nth(0, e), nth(1, e), alCons("fix", nth(2, e))} }; return []any{d, "val", []any{"fix"}} }()) }; return vt }(),
		)
	}
}

// Fixnum-augmented value table over `blocks[b..nb)` for cold `rt_fbip_i64_vec_set` expansion.
func xaAirPtwFixwordVt(blocks any, b int64, nb int64, vt any) any {
	if (b >= nb) {
		return vt
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirPtwFixwordVt(
			blocks,
			alWrap((b + 1)),
			nb,
			xaAirPtwFixwordVtInsts(insts, 0, xaAirVNinsts(insts), vt),
		)
	}
}

// Match an expandable 1-inst `rt_fbip_*_vec_set` at `insts[k]`: `(tag rk v idx val dst width)` or nil.
func xaAirPtwMatchFbip1At(insts any, k int64, valtbl any) any {
	ins := xaAirVInstAt(insts, k)
	args := xaAirInstArgs(ins)
	dst := xaAirPwfDst(ins)
	rtn := func() any {
		if (alEqual(xaAirPwfOp(ins), "call.rt") &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaListLen(args) == 4) &&
			(!(dst == nil))) {
			return xaAirVCalleeName(args)
		} else {
			return nil
		}
	}()
	if (rtn == nil) {
		return nil
	} else if alEqual(rtn, "rt_fbip_i32_vec_set") {
		return []any{alSym("i32"), alSym("i32"), nth(1, args), nth(2, args), nth(3, args), dst, 0}
	} else if alEqual(rtn, "rt_fbip_u8_vec_set") {
		return []any{alSym("u8"), alSym("u8"), nth(1, args), nth(2, args), nth(3, args), dst, 0}
	} else if (alEqual(rtn, "rt_fbip_i64_vec_set") && alTruthy(xaAirPtwValFixP(nth(3, args), valtbl))) {
		return []any{alSym("i64"), alSym("i64"), nth(1, args), nth(2, args), nth(3, args), dst, 0}
	} else if alEqual(rtn, "rt_fbip_u8_vec_set_u16") {
		return []any{alSym("u8w"), alSym("u8"), nth(1, args), nth(2, args), nth(3, args), dst, 2}
	} else if alEqual(rtn, "rt_fbip_u8_vec_set_u32") {
		return []any{alSym("u8w"), alSym("u8"), nth(1, args), nth(2, args), nth(3, args), dst, 4}
	} else if alEqual(rtn, "rt_fbip_u8_vec_set_u56") {
		return []any{alSym("u8w"), alSym("u8"), nth(1, args), nth(2, args), nth(3, args), dst, 7}
	} else {
		return nil
	}
}

// Match any expandable cold FBIP setter at `insts[k]` whose container is proven of matching kind in `b-st`.
// Returns `(tag step rk v idx val-or-fv dst width)` or nil.
func xaAirPtwMatchColdAt(insts any, k int64, n int64, bSt any, uses any, valtbl any) any {
	fb := xaAirPtwMatchFboxAt(insts, k, n, uses)
	if (!(fb == nil)) {
		vnm := xaAirPwfVar(nth(1, fb))
		if ((!(vnm == nil)) && alEq(xaAirPtwVk(alGet(bSt, vnm)), nth(0, fb))) {
			return []any{alSym("fbox"), 4, nth(0, fb), nth(1, fb), nth(2, fb), nth(3, fb), nth(4, fb), 0}
		} else {
			return nil
		}
	} else {
		f1 := xaAirPtwMatchFbip1At(insts, k, valtbl)
		if (f1 == nil) {
			return nil
		} else {
			vnm := xaAirPwfVar(nth(2, f1))
			if ((!(vnm == nil)) && alEq(xaAirPtwVk(alGet(bSt, vnm)), nth(1, f1))) {
				return []any{nth(0, f1), 1, nth(1, f1), nth(2, f1), nth(3, f1), nth(4, f1), nth(5, f1), nth(6, f1)}
			} else {
				return nil
			}
		}
	}
}

// Emit prefixed `u8` word-store instructions for `width` in `{2, 4, 7}`.
// local
func xaAirPtwU8wStP(width any, vOp any, vBi any, vIv any, pfx any, fs any) any {
	t1 := xaAirPtwNmP(pfx, "wt1", fs)
	s1 := xaAirPtwNmP(pfx, "ws1", fs)
	t2 := xaAirPtwNmP(pfx, "wt2", fs)
	s2 := xaAirPtwNmP(pfx, "ws2", fs)
	t3 := xaAirPtwNmP(pfx, "wt3", fs)
	if (width == 2) {
		return []any{
			xaAirMkInst(
				[]any{[]any{t1, "i16"}},
				"l.trunc",
				[]any{[]any{alSym("imm-type"), "i16"}, []any{alSym("var"), vIv}},
				nil,
				nil,
				nil,
			),
			xaAirMkInst(
				nil,
				"l.storex",
				[]any{
					[]any{alSym("imm-type"), "i16"},
					vOp,
					[]any{alSym("var"), vBi},
					[]any{alSym("imm-i"), 1},
					[]any{alSym("imm-i"), 11},
					[]any{alSym("var"), t1},
				},
				nil,
				nil,
				nil,
			),
		}
	} else if (width == 4) {
		return []any{
			xaAirMkInst(
				[]any{[]any{t1, "i32"}},
				"l.trunc",
				[]any{[]any{alSym("imm-type"), "i32"}, []any{alSym("var"), vIv}},
				nil,
				nil,
				nil,
			),
			xaAirMkInst(
				nil,
				"l.storex",
				[]any{
					[]any{alSym("imm-type"), "i32"},
					vOp,
					[]any{alSym("var"), vBi},
					[]any{alSym("imm-i"), 1},
					[]any{alSym("imm-i"), 11},
					[]any{alSym("var"), t1},
				},
				nil,
				nil,
				nil,
			),
		}
	} else {
		return []any{
			xaAirMkInst(
				[]any{[]any{t1, "i32"}},
				"l.trunc",
				[]any{[]any{alSym("imm-type"), "i32"}, []any{alSym("var"), vIv}},
				nil,
				nil,
				nil,
			),
			xaAirMkInst(
				nil,
				"l.storex",
				[]any{
					[]any{alSym("imm-type"), "i32"},
					vOp,
					[]any{alSym("var"), vBi},
					[]any{alSym("imm-i"), 1},
					[]any{alSym("imm-i"), 11},
					[]any{alSym("var"), t1},
				},
				nil,
				nil,
				nil,
			),
			xaAirMkInst(
				[]any{[]any{s1, "i64"}},
				"l.shr",
				[]any{[]any{alSym("var"), vIv}, []any{alSym("imm-i"), 32}},
				nil,
				nil,
				nil,
			),
			xaAirMkInst(
				[]any{[]any{t2, "i16"}},
				"l.trunc",
				[]any{[]any{alSym("imm-type"), "i16"}, []any{alSym("var"), s1}},
				nil,
				nil,
				nil,
			),
			xaAirMkInst(
				nil,
				"l.storex",
				[]any{
					[]any{alSym("imm-type"), "i16"},
					vOp,
					[]any{alSym("var"), vBi},
					[]any{alSym("imm-i"), 1},
					[]any{alSym("imm-i"), 15},
					[]any{alSym("var"), t2},
				},
				nil,
				nil,
				nil,
			),
			xaAirMkInst(
				[]any{[]any{s2, "i64"}},
				"l.shr",
				[]any{[]any{alSym("var"), vIv}, []any{alSym("imm-i"), 48}},
				nil,
				nil,
				nil,
			),
			xaAirMkInst(
				[]any{[]any{t3, "i8"}},
				"l.trunc",
				[]any{[]any{alSym("imm-type"), "i8"}, []any{alSym("var"), s2}},
				nil,
				nil,
				nil,
			),
			xaAirMkInst(
				nil,
				"l.storex",
				[]any{
					[]any{alSym("imm-type"), "i8"},
					vOp,
					[]any{alSym("var"), vBi},
					[]any{alSym("imm-i"), 1},
					[]any{alSym("imm-i"), 17},
					[]any{alSym("var"), t3},
				},
				nil,
				nil,
				nil,
			),
		}
	}
}

// Build zero-alloc `nogc` index-check + negative-wrap prefix `(b0 b1 b2 b2b b-oob)` jumping to `b-ok(bi)` or `b-oob`.
// local
func xaAirPtwExpIdxBlks(enm any, bid any, vOp any, idxOp any, bOk any, pfx any, fs any) any {
	bIdx := xaAirPtwNmP(pfx, "idx", fs)
	bNeg := xaAirPtwNmP(pfx, "neg", fs)
	bNg2 := xaAirPtwNmP(pfx, "ng2", fs)
	bOob := xaAirPtwNmP(pfx, "oob", fs)
	vWi := xaAirPtwNmP(pfx, "wi", fs)
	vItg := xaAirPtwNmP(pfx, "itg", fs)
	vIok := xaAirPtwNmP(pfx, "iok", fs)
	vI := xaAirPtwNmP(pfx, "i", fs)
	vN := xaAirPtwNmP(pfx, "n", fs)
	vIc := xaAirPtwNmP(pfx, "ic", fs)
	vLt0 := xaAirPtwNmP(pfx, "lt0", fs)
	vI2 := xaAirPtwNmP(pfx, "i2", fs)
	vU2 := xaAirPtwNmP(pfx, "u2", fs)
	b0 := xaAirMkBlk(
		bid,
		enm,
		nil,
		xaAirListToVec(
			[]any{
				xaAirMkInst([]any{[]any{vWi, "i64"}}, "l.val.bits", []any{idxOp}, nil, nil, nil),
				xaAirMkInst(
					[]any{[]any{vItg, "i64"}},
					"l.and",
					[]any{[]any{alSym("var"), vWi}, []any{alSym("imm-i"), 7}},
					nil,
					nil,
					nil,
				),
				xaAirMkInst(
					[]any{[]any{vIok, "b1"}},
					"l.eq",
					[]any{[]any{alSym("var"), vItg}, []any{alSym("imm-i"), 0}},
					nil,
					nil,
					nil,
				),
			},
		),
		xaAirMkTerm(
			"br",
			[]any{
				[]any{alSym("var"), vIok},
				[]any{alSym("blk-ref"), bIdx, nil},
				[]any{alSym("blk-ref"), bOob, nil},
			},
			nil,
			nil,
		),
		[]any{"cold"},
	)
	b1 := xaAirMkBlk(
		0,
		bIdx,
		nil,
		xaAirListToVec(
			[]any{
				xaAirMkInst(
					[]any{[]any{vI, "i64"}},
					"l.sar",
					[]any{[]any{alSym("var"), vWi}, []any{alSym("imm-i"), 3}},
					nil,
					nil,
					nil,
				),
				xaAirMkInst(
					[]any{[]any{vN, "i64"}},
					"l.load",
					[]any{[]any{alSym("imm-type"), "i64"}, vOp, []any{alSym("imm-i"), 3}},
					nil,
					nil,
					nil,
				),
				xaAirMkInst(
					[]any{[]any{vIc, "b1"}},
					"l.ult",
					[]any{[]any{alSym("var"), vI}, []any{alSym("var"), vN}},
					nil,
					nil,
					nil,
				),
			},
		),
		xaAirMkTerm(
			"br",
			[]any{
				[]any{alSym("var"), vIc},
				[]any{alSym("blk-ref"), bOk, []any{[]any{alSym("var"), vI}}},
				[]any{alSym("blk-ref"), bNeg, nil},
			},
			nil,
			nil,
		),
		[]any{"cold"},
	)
	b2 := xaAirMkBlk(
		0,
		bNeg,
		nil,
		xaAirListToVec(
			[]any{
				xaAirMkInst(
					[]any{[]any{vLt0, "b1"}},
					"l.lt",
					[]any{[]any{alSym("var"), vI}, []any{alSym("imm-i"), 0}},
					nil,
					nil,
					nil,
				),
			},
		),
		xaAirMkTerm(
			"br",
			[]any{
				[]any{alSym("var"), vLt0},
				[]any{alSym("blk-ref"), bNg2, nil},
				[]any{alSym("blk-ref"), bOob, nil},
			},
			nil,
			nil,
		),
		[]any{"cold"},
	)
	b2b := xaAirMkBlk(
		0,
		bNg2,
		nil,
		xaAirListToVec(
			[]any{
				xaAirMkInst(
					[]any{[]any{vI2, "i64"}},
					"l.add",
					[]any{[]any{alSym("var"), vI}, []any{alSym("var"), vN}},
					nil,
					nil,
					nil,
				),
				xaAirMkInst(
					[]any{[]any{vU2, "b1"}},
					"l.ult",
					[]any{[]any{alSym("var"), vI2}, []any{alSym("var"), vN}},
					nil,
					nil,
					nil,
				),
			},
		),
		xaAirMkTerm(
			"br",
			[]any{
				[]any{alSym("var"), vU2},
				[]any{alSym("blk-ref"), bOk, []any{[]any{alSym("var"), vI2}}},
				[]any{alSym("blk-ref"), bOob, nil},
			},
			nil,
			nil,
		),
		[]any{"cold"},
	)
	bOb := xaAirMkBlk(
		0,
		bOob,
		nil,
		xaAirListToVec(nil),
		xaAirMkTerm("trap", []any{[]any{alSym("imm-sym"), "bounds"}}, nil, nil),
		[]any{"cold"},
	)
	return []any{b0, b1, b2, b2b, bOb}
}

// Build zero-alloc `nogc` blocks for an `i32`/`u8`/`i64` cold FBIP match `m`, jumping to `(blk-ref jbn jargs)`.
// local
func xaAirPtwExpIntBlks(m any, enm any, bid any, pfx any, fs any, jbn any, jargs any) any {
	tag := nth(0, m)
	vOp := nth(3, m)
	idxOp := nth(4, m)
	valOp := nth(5, m)
	isI32 := alEq(tag, alSym("i32"))
	isI64 := alEq(tag, alSym("i64"))
	bCv := xaAirPtwNmP(pfx, "cv", fs)
	bNv := xaAirPtwNmP(pfx, "nv", fs)
	bRg := xaAirPtwNmP(pfx, "rg", fs)
	bSt := xaAirPtwNmP(pfx, "st", fs)
	bTi := xaAirPtwNmP(pfx, "ti", fs)
	bRng := xaAirPtwNmP(pfx, "rng", fs)
	vBi := xaAirPtwNmP(pfx, "bi", fs)
	vWv := xaAirPtwNmP(pfx, "wv", fs)
	vVtg := xaAirPtwNmP(pfx, "vtg", fs)
	vVok := xaAirPtwNmP(pfx, "vok", fs)
	vBig := xaAirPtwNmP(pfx, "big", fs)
	vIv := xaAirPtwNmP(pfx, "iv", fs)
	vTr := xaAirPtwNmP(pfx, "tr", fs)
	vSx := xaAirPtwNmP(pfx, "sx", fs)
	vRok := xaAirPtwNmP(pfx, "rok", fs)
	ib := xaAirPtwExpIdxBlks(enm, bid, vOp, idxOp, bCv, pfx, fs)
	b3 := xaAirMkBlk(
		0,
		bCv,
		[]any{[]any{vBi, "i64", nil}},
		xaAirListToVec(
			[]any{
				xaAirMkInst([]any{[]any{vWv, "i64"}}, "l.val.bits", []any{valOp}, nil, nil, nil),
				xaAirMkInst(
					[]any{[]any{vVtg, "i64"}},
					"l.and",
					[]any{[]any{alSym("var"), vWv}, []any{alSym("imm-i"), 7}},
					nil,
					nil,
					nil,
				),
				xaAirMkInst(
					[]any{[]any{vVok, "b1"}},
					"l.eq",
					[]any{[]any{alSym("var"), vVtg}, []any{alSym("imm-i"), 0}},
					nil,
					nil,
					nil,
				),
			},
		),
		xaAirMkTerm(
			"br",
			[]any{
				[]any{alSym("var"), vVok},
				[]any{alSym("blk-ref"), func() any { if alTruthy(isI64) { return bSt }; return bRg }(), nil},
				[]any{alSym("blk-ref"), func() any { if alTruthy(isI64) { return bTi }; return bNv }(), nil},
			},
			nil,
			nil,
		),
		[]any{"cold"},
	)
	b6 := xaAirMkBlk(
		0,
		bSt,
		nil,
		xaAirListToVec(
			func() any {
				if alTruthy(isI64) {
					return []any{
						xaAirMkInst(
							[]any{[]any{vIv, "i64"}},
							"l.sar",
							[]any{[]any{alSym("var"), vWv}, []any{alSym("imm-i"), 3}},
							nil,
							nil,
							nil,
						),
						xaAirMkInst(
							nil,
							"l.storex",
							[]any{
								[]any{alSym("imm-type"), "i64"},
								vOp,
								[]any{alSym("var"), vBi},
								[]any{alSym("imm-i"), 8},
								[]any{alSym("imm-i"), 11},
								[]any{alSym("var"), vIv},
							},
							nil,
							nil,
							nil,
						),
					}
				} else if alTruthy(isI32) {
					return []any{
						xaAirMkInst(
							nil,
							"l.storex",
							[]any{
								[]any{alSym("imm-type"), "i32"},
								vOp,
								[]any{alSym("var"), vBi},
								[]any{alSym("imm-i"), 4},
								[]any{alSym("imm-i"), 11},
								[]any{alSym("var"), vTr},
							},
							nil,
							nil,
							nil,
						),
					}
				} else {
					return []any{
						xaAirMkInst(
							[]any{[]any{vTr, "i8"}},
							"l.trunc",
							[]any{[]any{alSym("imm-type"), "i8"}, []any{alSym("var"), vIv}},
							nil,
							nil,
							nil,
						),
						xaAirMkInst(
							nil,
							"l.storex",
							[]any{
								[]any{alSym("imm-type"), "i8"},
								vOp,
								[]any{alSym("var"), vBi},
								[]any{alSym("imm-i"), 1},
								[]any{alSym("imm-i"), 11},
								[]any{alSym("var"), vTr},
							},
							nil,
							nil,
							nil,
						),
					}
				}
			}(),
		),
		xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), jbn, jargs}}, nil, nil),
		[]any{"cold"},
	)
	b8 := xaAirMkBlk(
		0,
		bTi,
		nil,
		xaAirListToVec(nil),
		xaAirMkTerm("trap", []any{[]any{alSym("imm-sym"), "int"}}, nil, nil),
		[]any{"cold"},
	)
	if alTruthy(isI64) {
		return alCons(alHead(ib), xaAppendFast(alTail(ib), []any{b3, b6, b8}))
	} else {
		b4 := xaAirMkBlk(
			0,
			bNv,
			nil,
			xaAirListToVec(
				[]any{
					xaAirMkInst(
						[]any{[]any{vBig, "b1"}},
						"l.eq",
						[]any{[]any{alSym("var"), vVtg}, []any{alSym("imm-i"), 6}},
						nil,
						nil,
						nil,
					),
				},
			),
			xaAirMkTerm(
				"br",
				[]any{
					[]any{alSym("var"), vBig},
					[]any{alSym("blk-ref"), bRng, nil},
					[]any{alSym("blk-ref"), bTi, nil},
				},
				nil,
				nil,
			),
			[]any{"cold"},
		)
		b5 := xaAirMkBlk(
			0,
			bRg,
			nil,
			xaAirListToVec(
				func() any {
					if alTruthy(isI32) {
						return []any{
							xaAirMkInst(
								[]any{[]any{vIv, "i64"}},
								"l.sar",
								[]any{[]any{alSym("var"), vWv}, []any{alSym("imm-i"), 3}},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								[]any{[]any{vTr, "i32"}},
								"l.trunc",
								[]any{[]any{alSym("imm-type"), "i32"}, []any{alSym("var"), vIv}},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								[]any{[]any{vSx, "i64"}},
								"l.sext",
								[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), vTr}},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								[]any{[]any{vRok, "b1"}},
								"l.eq",
								[]any{[]any{alSym("var"), vSx}, []any{alSym("var"), vIv}},
								nil,
								nil,
								nil,
							),
						}
					} else {
						return []any{
							xaAirMkInst(
								[]any{[]any{vIv, "i64"}},
								"l.sar",
								[]any{[]any{alSym("var"), vWv}, []any{alSym("imm-i"), 3}},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								[]any{[]any{vRok, "b1"}},
								"l.ule",
								[]any{[]any{alSym("var"), vIv}, []any{alSym("imm-i"), 255}},
								nil,
								nil,
								nil,
							),
						}
					}
				}(),
			),
			xaAirMkTerm(
				"br",
				[]any{
					[]any{alSym("var"), vRok},
					[]any{alSym("blk-ref"), bSt, nil},
					[]any{alSym("blk-ref"), bRng, nil},
				},
				nil,
				nil,
			),
			[]any{"cold"},
		)
		b9 := xaAirMkBlk(
			0,
			bRng,
			nil,
			xaAirListToVec(
				[]any{
					xaAirMkInst(
						nil,
						"call.rt",
						[]any{
							[]any{
								alSym("imm-sym"),
								func() any { if alTruthy(isI32) { return "rt_err_i32_rng" }; return "rt_err_u8_rng" }(),
							},
						},
						nil,
						nil,
						nil,
					),
				},
			),
			xaAirMkTerm("unreachable", nil, nil, nil),
			[]any{"cold"},
		)
		return alCons(alHead(ib), xaAppendFast(alTail(ib), []any{b3, b4, b5, b6, b8, b9}))
	}
}

// Build zero-alloc `nogc` blocks for an `fbox` or `u8w` cold FBIP match `m`, jumping to `(blk-ref jbn jargs)`.
// local
func xaAirPtwExpOtherBlks(m any, enm any, bid any, pfx any, fs any, jbn any, jargs any) any {
	tag := nth(0, m)
	rk := nth(2, m)
	vOp := nth(3, m)
	idxOp := nth(4, m)
	valOp := nth(5, m)
	w := nth(7, m)
	if alEq(tag, alSym("fbox")) {
		bSt := xaAirPtwNmP(pfx, "fst", fs)
		vBi := xaAirPtwNmP(pfx, "fbi", fs)
		vF32 := xaAirPtwNmP(pfx, "ff32", fs)
		ib := xaAirPtwExpIdxBlks(enm, bid, vOp, idxOp, bSt, pfx, fs)
		bst := xaAirMkBlk(
			0,
			bSt,
			[]any{[]any{vBi, "i64", nil}},
			xaAirListToVec(
				func() any {
					if alEq(rk, alSym("f64")) {
						return []any{
							xaAirMkInst(
								nil,
								"l.storex",
								[]any{
									[]any{alSym("imm-type"), "f64"},
									vOp,
									[]any{alSym("var"), vBi},
									[]any{alSym("imm-i"), 8},
									[]any{alSym("imm-i"), 11},
									valOp,
								},
								nil,
								nil,
								nil,
							),
						}
					} else {
						return []any{
							xaAirMkInst([]any{[]any{vF32, "f32"}}, "l.cvt.f32.f64", []any{valOp}, nil, nil, nil),
							xaAirMkInst(
								nil,
								"l.storex",
								[]any{
									[]any{alSym("imm-type"), "f32"},
									vOp,
									[]any{alSym("var"), vBi},
									[]any{alSym("imm-i"), 4},
									[]any{alSym("imm-i"), 11},
									[]any{alSym("var"), vF32},
								},
								nil,
								nil,
								nil,
							),
						}
					}
				}(),
			),
			xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), jbn, jargs}}, nil, nil),
			[]any{"cold"},
		)
		return alCons(alHead(ib), xaAppendFast(alTail(ib), []any{bst}))
	} else {
		bI1 := xaAirPtwNmP(pfx, "wi1", fs)
		bI2 := xaAirPtwNmP(pfx, "wi2", fs)
		bCv := xaAirPtwNmP(pfx, "wcv", fs)
		bSt := xaAirPtwNmP(pfx, "wst", fs)
		bOob := xaAirPtwNmP(pfx, "woob", fs)
		bTi := xaAirPtwNmP(pfx, "wti", fs)
		vWi := xaAirPtwNmP(pfx, "wwi", fs)
		vItg := xaAirPtwNmP(pfx, "wit", fs)
		vIok := xaAirPtwNmP(pfx, "wik", fs)
		vI := xaAirPtwNmP(pfx, "wi", fs)
		vN := xaAirPtwNmP(pfx, "wn", fs)
		vOkn := xaAirPtwNmP(pfx, "won", fs)
		vLim := xaAirPtwNmP(pfx, "wlm", fs)
		vIc := xaAirPtwNmP(pfx, "wic", fs)
		vWv := xaAirPtwNmP(pfx, "wwv", fs)
		vVtg := xaAirPtwNmP(pfx, "wvt", fs)
		vVok := xaAirPtwNmP(pfx, "wvk", fs)
		vIv := xaAirPtwNmP(pfx, "wiv", fs)
		b0 := xaAirMkBlk(
			bid,
			enm,
			nil,
			xaAirListToVec(
				[]any{
					xaAirMkInst([]any{[]any{vWi, "i64"}}, "l.val.bits", []any{idxOp}, nil, nil, nil),
					xaAirMkInst(
						[]any{[]any{vItg, "i64"}},
						"l.and",
						[]any{[]any{alSym("var"), vWi}, []any{alSym("imm-i"), 7}},
						nil,
						nil,
						nil,
					),
					xaAirMkInst(
						[]any{[]any{vIok, "b1"}},
						"l.eq",
						[]any{[]any{alSym("var"), vItg}, []any{alSym("imm-i"), 0}},
						nil,
						nil,
						nil,
					),
				},
			),
			xaAirMkTerm(
				"br",
				[]any{
					[]any{alSym("var"), vIok},
					[]any{alSym("blk-ref"), bI1, nil},
					[]any{alSym("blk-ref"), bOob, nil},
				},
				nil,
				nil,
			),
			[]any{"cold"},
		)
		b1 := xaAirMkBlk(
			0,
			bI1,
			nil,
			xaAirListToVec(
				[]any{
					xaAirMkInst(
						[]any{[]any{vI, "i64"}},
						"l.sar",
						[]any{[]any{alSym("var"), vWi}, []any{alSym("imm-i"), 3}},
						nil,
						nil,
						nil,
					),
					xaAirMkInst(
						[]any{[]any{vN, "i64"}},
						"l.load",
						[]any{[]any{alSym("imm-type"), "i64"}, vOp, []any{alSym("imm-i"), 3}},
						nil,
						nil,
						nil,
					),
					xaAirMkInst(
						[]any{[]any{vOkn, "b1"}},
						"l.ule",
						[]any{[]any{alSym("imm-i"), alWrap((w - 1))}, []any{alSym("var"), vN}},
						nil,
						nil,
						nil,
					),
				},
			),
			xaAirMkTerm(
				"br",
				[]any{
					[]any{alSym("var"), vOkn},
					[]any{alSym("blk-ref"), bI2, nil},
					[]any{alSym("blk-ref"), bOob, nil},
				},
				nil,
				nil,
			),
			[]any{"cold"},
		)
		b2 := xaAirMkBlk(
			0,
			bI2,
			nil,
			xaAirListToVec(
				[]any{
					xaAirMkInst(
						[]any{[]any{vLim, "i64"}},
						"l.sub",
						[]any{[]any{alSym("var"), vN}, []any{alSym("imm-i"), alWrap((w - 1))}},
						nil,
						nil,
						nil,
					),
					xaAirMkInst(
						[]any{[]any{vIc, "b1"}},
						"l.ult",
						[]any{[]any{alSym("var"), vI}, []any{alSym("var"), vLim}},
						nil,
						nil,
						nil,
					),
				},
			),
			xaAirMkTerm(
				"br",
				[]any{
					[]any{alSym("var"), vIc},
					[]any{alSym("blk-ref"), bCv, nil},
					[]any{alSym("blk-ref"), bOob, nil},
				},
				nil,
				nil,
			),
			[]any{"cold"},
		)
		b3 := xaAirMkBlk(
			0,
			bCv,
			nil,
			xaAirListToVec(
				[]any{
					xaAirMkInst([]any{[]any{vWv, "i64"}}, "l.val.bits", []any{valOp}, nil, nil, nil),
					xaAirMkInst(
						[]any{[]any{vVtg, "i64"}},
						"l.and",
						[]any{[]any{alSym("var"), vWv}, []any{alSym("imm-i"), 7}},
						nil,
						nil,
						nil,
					),
					xaAirMkInst(
						[]any{[]any{vVok, "b1"}},
						"l.eq",
						[]any{[]any{alSym("var"), vVtg}, []any{alSym("imm-i"), 0}},
						nil,
						nil,
						nil,
					),
				},
			),
			xaAirMkTerm(
				"br",
				[]any{
					[]any{alSym("var"), vVok},
					[]any{alSym("blk-ref"), bSt, nil},
					[]any{alSym("blk-ref"), bTi, nil},
				},
				nil,
				nil,
			),
			[]any{"cold"},
		)
		b4 := xaAirMkBlk(
			0,
			bSt,
			nil,
			xaAirListToVec(
				alCons(xaAirMkInst(
					[]any{[]any{vIv, "i64"}},
					"l.sar",
					[]any{[]any{alSym("var"), vWv}, []any{alSym("imm-i"), 3}},
					nil,
					nil,
					nil,
				), xaAirPtwU8wStP(w, vOp, vI, vIv, pfx, fs)),
			),
			xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), jbn, jargs}}, nil, nil),
			[]any{"cold"},
		)
		b5 := xaAirMkBlk(
			0,
			bOob,
			nil,
			xaAirListToVec(nil),
			xaAirMkTerm("trap", []any{[]any{alSym("imm-sym"), "bounds"}}, nil, nil),
			[]any{"cold"},
		)
		b6 := xaAirMkBlk(
			0,
			bTi,
			nil,
			xaAirListToVec(nil),
			xaAirMkTerm("trap", []any{[]any{alSym("imm-sym"), "int"}}, nil, nil),
			[]any{"cold"},
		)
		return alCons(b0, []any{b1, b2, b3, b4, b5, b6})
	}
}

// Dispatch cold expansion block construction for any match `m` from `xa-air-ptw-match-cold-at`.
// local
func xaAirPtwBuildExpBlks(m any, enm any, bid any, pfx any, fs any, jbn any, jargs any) any {
	tag := nth(0, m)
	if (alEq(tag, alSym("i32")) || alEq(tag, alSym("u8")) || alEq(tag, alSym("i64"))) {
		return xaAirPtwExpIntBlks(m, enm, bid, pfx, fs, jbn, jargs)
	} else {
		return xaAirPtwExpOtherBlks(m, enm, bid, pfx, fs, jbn, jargs)
	}
}

// Step proven-writable state `st` across one non-matched prefix instruction `ins` inside a cold block (kills on unsafe ops).
// local
func xaAirPtwColdStepSt(ins any, st any) any {
	op := xaAirPwfOp(ins)
	args := xaAirInstArgs(ins)
	dst := xaAirPwfDst(ins)
	if (alEqual(op, "l.copy") || alEqual(op, "h.refine")) {
		v := func() any { if pairp(args) { return xaAirPwfVar(alHead(args)) }; return nil }()
		vk := func() any { if (v == nil) { return nil }; return alGet(st, v) }()
		if (dst == nil) {
			return st
		} else if (vk == nil) {
			return xaAirPwfKill(st, dst)
		} else {
			return alPut(st, dst, vk)
		}
	} else if (alEqual(op, "l.select") && (xaListLen(args) == 3) && (!(dst == nil))) {
		va := xaAirPwfVar(nth(1, args))
		vb := xaAirPwfVar(nth(2, args))
		mv := func() any { if ((va == nil) || (vb == nil)) { return nil }; return xaAirPtwMeetVal(alGet(st, va), alGet(st, vb)) }()
		if (mv == nil) {
			return xaAirPwfKill(st, dst)
		} else {
			return alPut(st, dst, mv)
		}
	} else if (alTruthy(xaAirPwfSafeInstP(ins)) ||
		alTruthy(xaAirPtwOvfAluP(op)) ||
		(alEqual(op, "call.rt") &&
			(alTruthy(xaAirPtwTrapRtP(xaAirVCalleeName(args))) ||
				alTruthy(xaAirPtwRoRtP(xaAirVCalleeName(args)))))) {
		return xaAirPtwKillDsts(xaAirInstDsts(ins), st)
	} else {
		return map[any]any{}
	}
}

// Collect instruction slice `insts[i..n)` into a list.
// local
func xaAirPtwInstSlice(insts any, i int64, n int64, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaAirPtwInstSlice(insts, alWrap((i + 1)), n, alCons(xaAirVInstAt(insts, i), acc))
	}
}

// Find the first expandable cold FBIP setter in `insts[k..n)`: returns `(k m st-at-k)` or nil.
// local
func xaAirPtwFindColdSplit(insts any, k int64, n int64, st any, uses any, valtbl any) any {
	if ((k >= n) || (alLen(st) == 0)) {
		return nil
	} else {
		m := xaAirPtwMatchColdAt(insts, k, n, st, uses, valtbl)
		if (!(m == nil)) {
			return []any{k, m, st}
		} else {
			return xaAirPtwFindColdSplit(
				insts,
				alWrap((k + 1)),
				n,
				xaAirPtwColdStepSt(xaAirVInstAt(insts, k), st),
				uses,
				valtbl,
			)
		}
	}
}

// Strictly tail-recursive cold-block split loop accumulating `(head . extras)` in reverse into `acc`.
// local
func xaAirPtwSplitColdLoop(blk any, b int64, bSt any, uses any, valtbl any, pfx any, step int64, acc any) any {
	if ((step >= 64) ||
		(bSt == nil) ||
		(alLen(bSt) == 0) ||
		(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold")))) ||
		(!(xaAirBlkParams(blk) == nil))) {
		if (acc == nil) {
			return nil
		} else {
			rs := reverse(alCons(blk, acc))
			return alCons(alHead(rs), alTail(rs))
		}
	} else {
		insts := xaAirBlkInsts(blk)
		n := xaAirVNinsts(insts)
		hit := xaAirPtwFindColdSplit(insts, 0, n, bSt, uses, valtbl)
		if (hit == nil) {
			if (acc == nil) {
				return nil
			} else {
				rs := reverse(alCons(blk, acc))
				return alCons(alHead(rs), alTail(rs))
			}
		} else {
			k := nth(0, hit)
			m := nth(1, hit)
			st := nth(2, hit)
			slen := nth(1, m)
			vOp := nth(3, m)
			dst := nth(6, m)
			term := xaAirBlkTerm(blk)
			targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
			fs := func() any { if (step == 0) { return alStr(b) }; return alCat(alStr(b), alCat("_", alStr(step))) }()
			soleJump := ((k == 0) &&
				(slen == n) &&
				(!(term == nil)) &&
				alEqual(alStr(xaAirTermOp(term)), "jump") &&
				pairp(targs) &&
				(alTail(targs) == nil) &&
				alEq(xaAirVOpTag(alHead(targs)), alSym("blk-ref")) &&
				(xaAirIpaGetCnt(uses, dst) == xaAirPtwCountVarOps(xaAirVOpArg2(alHead(targs)), dst, 0)))
			if alTruthy(soleJump) {
				jbn := xaAirVOpArg1(alHead(targs))
				jargs := xaAirOptSubstOps(xaAirVOpArg2(alHead(targs)), alPut(map[any]any{}, dst, vOp), nil)
				er := xaAirPtwBuildExpBlks(
					m,
					xaAirBlkName(blk),
					func() any { if (acc == nil) { return b }; return 0 }(),
					pfx,
					fs,
					jbn,
					jargs,
				)
				if (acc == nil) {
					return er
				} else {
					rs := xaAppendFast(reverse(acc), alCons(alHead(er), alTail(er)))
					return alCons(alHead(rs), alTail(rs))
				}
			} else {
				ctNm := xaAirPtwNmP(pfx, "ct", fs)
				copyI := xaAirMkInst(
					[]any{[]any{dst, "val"}},
					"h.refine",
					[]any{vOp, []any{alSym("imm-fact"), []any{"kind", xaAirPtwKindStr(nth(2, m))}}},
					nil,
					nil,
					nil,
				)
				ctIns := xaAirListToVec(alCons(copyI, xaAirPtwInstSlice(insts, alWrap((k + slen)), n, nil)))
				ctBlk := xaAirMkBlk(0, ctNm, nil, ctIns, term, []any{"cold"})
				vnm := xaAirPwfVar(vOp)
				st1 := alPut(st, dst, alGet(st, vnm))
				if (k == 0) {
					er := xaAirPtwBuildExpBlks(
						m,
						xaAirBlkName(blk),
						func() any { if (acc == nil) { return b }; return 0 }(),
						pfx,
						fs,
						ctNm,
						nil,
					)
					return xaAirPtwSplitColdLoop(
						ctBlk,
						b,
						st1,
						uses,
						valtbl,
						pfx,
						alWrap((step + 1)),
						xaRevPrepend(alCons(alHead(er), alTail(er)), acc),
					)
				} else {
					enNm := xaAirPtwNmP(pfx, "en", fs)
					hdBlk := xaAirMkBlk(
						func() any { if (acc == nil) { return b }; return 0 }(),
						xaAirBlkName(blk),
						nil,
						xaAirListToVec(xaAirPtwInstSlice(insts, 0, k, nil)),
						xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), enNm, nil}}, nil, nil),
						xaAirBlkAttrs(blk),
					)
					er := xaAirPtwBuildExpBlks(m, enNm, 0, pfx, fs, ctNm, nil)
					return xaAirPtwSplitColdLoop(
						ctBlk,
						b,
						st1,
						uses,
						valtbl,
						pfx,
						alWrap((step + 1)),
						xaRevPrepend(alCons(hdBlk, alCons(alHead(er), alTail(er))), acc),
					)
				}
			}
		}
	}
}

// Generalized cold FBIP block splitter/expander: handles 1-inst, 4-inst fbox, prefix-sunk, and cfg-dce-merged
// cold blocks (up to 16 splits/block), returning `(head-blk . extra-blks)` or nil when no expansion applies.
func xaAirPtwSplitColdBlk(blk any, b int64, bSt any, uses any, valtbl any, pfx any, step int64) any {
	return xaAirPtwSplitColdLoop(blk, b, bSt, uses, valtbl, pfx, step, nil)
}

// Expand all proven cold FBIP blocks across `blocks[b..nb)` using `xa-air-ptw-split-cold-blk`.
func xaAirPtwInlineColdBlksEx(blocks any, b int64, nb int64, nameSt any, uses any, valtbl any, pfx any, acc any, extra any) any {
	if (b >= nb) {
		return xaAirListToVec(xaAppendFast(reverse(acc), extra))
	} else {
		blk := alVecRef(blocks, b)
		bSt := alGet(nameSt, xaAirBlkName(blk))
		er := xaAirPtwSplitColdBlk(blk, b, bSt, uses, valtbl, pfx, 0)
		if (er == nil) {
			return xaAirPtwInlineColdBlksEx(
				blocks,
				alWrap((b + 1)),
				nb,
				nameSt,
				uses,
				valtbl,
				pfx,
				alCons(blk, acc),
				extra,
			)
		} else {
			return xaAirPtwInlineColdBlksEx(
				blocks,
				alWrap((b + 1)),
				nb,
				nameSt,
				uses,
				valtbl,
				pfx,
				alCons(alHead(er), acc),
				xaAppendFast(extra, alTail(er)),
			)
		}
	}
}

// Compute block-name -> entry-state map from converged `exits`, `preds`, `est`, and `deadf`.
func xaAirPtwNameEntries(blocks any, i int64, nb int64, preds any, exits any, est any, deadf any, acc any) any {
	if (i >= nb) {
		return acc
	} else if alHas(deadf, i) {
		return xaAirPtwNameEntries(blocks, alWrap((i + 1)), nb, preds, exits, est, deadf, acc)
	} else {
		blk := alVecRef(blocks, i)
		es := alGet(preds, i)
		bps := xaAirBlkParams(blk)
		st0 := func() any {
			if ((i == 0) && (es == nil)) {
				return est
			} else if (i == 0) {
				return alTail(xaAirPtwJoinEdges(es, exits, bps, est, map[any]any{}, nil, true, deadf))
			} else {
				jr := xaAirPtwJoinEdges(es, exits, bps, map[any]any{}, map[any]any{}, true, true, deadf)
				return xaAirR2mMergeMap(mapKeys(alTail(jr)), alTail(jr), xaAirPtwKillParams(bps, alHead(jr)))
			}
		}()
		return xaAirPtwNameEntries(
			blocks,
			alWrap((i + 1)),
			nb,
			preds,
			exits,
			est,
			deadf,
			func() any { if (alLen(st0) > 0) { return alPut(acc, xaAirBlkName(blk), st0) }; return acc }(),
		)
	}
}

// Scan one reachable body block `insts[i..n)` for `lv-wdisp` safety, allowing expandable cold FBIP setters.
// local
func xaAirOptLoopWfScanInsts(insts any, i int64, n int64, coldP any, uses any, valtbl any, expCalls any, expReqs any, hasExp any) any {
	if (i >= n) {
		return []any{true, expCalls, expReqs, hasExp}
	} else {
		ins := alVecRef(insts, i)
		op := xaAirPwfOp(ins)
		args := xaAirInstArgs(ins)
		if alTruthy(xaAirPwfSafeInstP(ins)) {
			return xaAirOptLoopWfScanInsts(
				insts,
				alWrap((i + 1)),
				n,
				coldP,
				uses,
				valtbl,
				expCalls,
				expReqs,
				hasExp,
			)
		} else if (alEqual(op, "call.rt") &&
			(alTruthy(xaAirPtwTrapRtP(xaAirVCalleeName(args))) ||
				alTruthy(xaAirPtwRoRtP(xaAirVCalleeName(args))))) {
			return xaAirOptLoopWfScanInsts(
				insts,
				alWrap((i + 1)),
				n,
				coldP,
				uses,
				valtbl,
				expCalls,
				expReqs,
				hasExp,
			)
		} else if alTruthy(coldP) {
			fb := xaAirPtwMatchFboxAt(insts, i, n, uses)
			if ((!(fb == nil)) && (!(xaAirPwfVar(nth(1, fb)) == nil))) {
				return xaAirOptLoopWfScanInsts(
					insts,
					alWrap((i + 4)),
					n,
					coldP,
					uses,
					valtbl,
					alPut(expCalls, nth(4, fb), nth(1, fb)),
					alCons(alCons(xaAirPwfVar(nth(1, fb)), nth(0, fb)), expReqs),
					true,
				)
			} else {
				f1 := xaAirPtwMatchFbip1At(insts, i, valtbl)
				if ((!(f1 == nil)) && (!(xaAirPwfVar(nth(2, f1)) == nil))) {
					return xaAirOptLoopWfScanInsts(
						insts,
						alWrap((i + 1)),
						n,
						coldP,
						uses,
						valtbl,
						alPut(expCalls, nth(5, f1), nth(2, f1)),
						alCons(alCons(xaAirPwfVar(nth(2, f1)), nth(1, f1)), expReqs),
						true,
					)
				} else {
					return alSym("no")
				}
			}
		} else {
			return alSym("no")
		}
	}
}

// True when terminator `term` is safe inside a writable-versioned loop body.
// local
func xaAirOptLoopWfTermOkP(term any) any {
	top := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
	return (alEqual(top, "jump") ||
		alEqual(top, "br") ||
		alEqual(top, "switch") ||
		alEqual(top, "ret") ||
		alEqual(top, "trap") ||
		alEqual(top, "unreachable") ||
		alEqual(top, "tailcall"))
}

// Scan all reachable body blocks `ids` for `lv-wdisp` safety + expandable cold FBIP blocks; returns `(exp-blks exp-calls exp-reqs)` or `'no`.
func xaAirOptLoopWfScanRs(ids any, blocks any, uses any, valtbl any, expBlks any, expCalls any, expReqs any) any {
	if (ids == nil) {
		return []any{expBlks, expCalls, expReqs}
	} else {
		b := alHead(ids)
		blk := alVecRef(blocks, b)
		at := xaAirBlkAttrs(blk)
		coldP := alAnd(xaAirVHasAttrP(at, "cold"), func() any { return (xaAirBlkParams(blk) == nil) })
		if (alTruthy(xaAirVHasAttrP(at, "handler")) ||
			(!alTruthy(xaAirOptLoopWfTermOkP(xaAirBlkTerm(blk))))) {
			return alSym("no")
		} else {
			insts := xaAirBlkInsts(blk)
			r := xaAirOptLoopWfScanInsts(insts, 0, alLen(insts), coldP, uses, valtbl, expCalls, expReqs, nil)
			if alEq(r, alSym("no")) {
				return alSym("no")
			} else {
				return xaAirOptLoopWfScanRs(
					alTail(ids),
					blocks,
					uses,
					valtbl,
					func() any { if alTruthy(nth(3, r)) { return alPut(expBlks, b, true) }; return expBlks }(),
					nth(1, r),
					nth(2, r),
				)
			}
		}
	}
}

// O(N) memoized identity worklist resolving `ws` to one common length-stable header param `hp`, stepping through `exp-calls`.
// local
func xaAirOptLoopIdentExWl(ws any, lp any, fx_2 any, rs any, expCalls any, seen any, hp any, n int64) any {
	if (ws == nil) {
		return hp
	} else if ((n > 256) || (!alTruthy(xaAirOptLicmVarP(alHead(ws))))) {
		return nil
	} else {
		vn := nth(1, alHead(ws))
		if alHas(seen, vn) {
			return xaAirOptLoopIdentExWl(alTail(ws), lp, fx_2, rs, expCalls, seen, hp, n)
		} else {
			site := xaAirOptLicmSite(vn, alVecRef(fx_2, 2), alVecRef(fx_2, 0))
			b := func() any { if pairp(site) { return nth(0, site) }; return nil }()
			ins := func() any { if pairp(site) { return nth(1, site) }; return nil }()
			if (b == nil) {
				return nil
			} else if (!(ins == nil)) {
				op := xaAirOptLicmOpstr(xaAirInstOp(ins))
				args := xaAirInstArgs(ins)
				ec := alGet(expCalls, vn)
				if (!(ec == nil)) {
					return xaAirOptLoopIdentExWl(
						alCons(ec, alTail(ws)),
						lp,
						fx_2,
						rs,
						expCalls,
						alPut(seen, vn, true),
						hp,
						alWrap((n + 1)),
					)
				} else if ((alEqual(op, "l.copy") || alEqual(op, "h.refine")) && pairp(args)) {
					return xaAirOptLoopIdentExWl(
						alCons(alHead(args), alTail(ws)),
						lp,
						fx_2,
						rs,
						expCalls,
						alPut(seen, vn, true),
						hp,
						alWrap((n + 1)),
					)
				} else if (alEqual(op, "l.select") && (xaListLen(args) == 3)) {
					return xaAirOptLoopIdentExWl(
						alCons(nth(1, args), alCons(nth(2, args), alTail(ws))),
						lp,
						fx_2,
						rs,
						expCalls,
						alPut(seen, vn, true),
						hp,
						alWrap((n + 1)),
					)
				} else {
					return nil
				}
			} else if (b == alVecRef(lp, 0)) {
				if (!(hp == nil)) {
					if alEqual(hp, vn) {
						return xaAirOptLoopIdentExWl(alTail(ws), lp, fx_2, rs, expCalls, seen, hp, n)
					} else {
						return nil
					}
				} else if alTruthy(xaAirOptLoopLenstableP(vn, lp, fx_2)) {
					return xaAirOptLoopIdentExWl(alTail(ws), lp, fx_2, rs, expCalls, seen, vn, n)
				} else {
					return nil
				}
			} else if (!(alHas(alVecRef(lp, 1), b))) {
				return nil
			} else {
				blk := alVecRef(alVecRef(fx_2, 0), b)
				as := xaAirOptLoopInArgs(
					xaAirOptLoopParamIdx(xaAirBlkParams(blk), vn, 0),
					xaAirOptLicmBodyOrder(alGet(alVecRef(fx_2, 3), b), rs, nil),
					alVecRef(fx_2, 0),
					xaAirBlkName(blk),
					nil,
				)
				if (alEq(as, alSym("no")) || (as == nil)) {
					return nil
				} else {
					return xaAirOptLoopIdentExWl(
						xaAppendFast(as, alTail(ws)),
						lp,
						fx_2,
						rs,
						expCalls,
						alPut(seen, vn, true),
						hp,
						alWrap((n + 1)),
					)
				}
			}
		}
	}
}

// Resolve every `(vnm . rk)` in `reqs` (setter sites + cold FBIP blocks) to length-stable `hps` (<= 4) with exact kind facts.
func xaAirOptLoopWfHpsEx(reqs any, lp any, fx_2 any, rs any, expCalls any, acc any, kmap any) any {
	if (reqs == nil) {
		if (acc == nil) {
			return alSym("no")
		} else {
			return alCons(acc, kmap)
		}
	} else {
		req := alHead(reqs)
		vnm := alHead(req)
		rk := alTail(req)
		kstr := xaAirPtwKindStr(rk)
		hp := func() any {
			if (kstr == nil) {
				return nil
			} else {
				return xaAirOptLoopIdentExWl(
					[]any{[]any{alSym("var"), vnm}},
					lp,
					fx_2,
					rs,
					expCalls,
					map[any]any{},
					nil,
					0,
				)
			}
		}()
		k := func() any { if (hp == nil) { return -1 }; return xaAirOptLoopParamIdx(xaAirBlkParams(alVecRef(alVecRef(fx_2, 0), alVecRef(lp, 0))), hp, 0) }()
		la := func() any { if (k < 0) { return nil }; return nth(k, alVecRef(lp, 6)) }()
		laOk := alAnd(
			(!(hp == nil)),
			func() any {
				return alAnd(
					xaAirOptLicmVarP(la),
					func() any {
						return alEqual(func() any { if alEqual(nth(1, la), hp) { return hp }; return xaAirOptLoopIdentExWl([]any{la}, lp, fx_2, rs, expCalls, map[any]any{}, nil, 0) }(), hp)
					},
				)
			},
		)
		kindOk := alAnd(
			laOk,
			func() any {
				return xaAirOptLoopKindP(xaAirOptLicmFactsOf(hp, alVecRef(fx_2, 2)), kstr)
			},
		)
		oldK := func() any { if alTruthy(kindOk) { return alGet(kmap, hp) }; return nil }()
		if ((!alTruthy(kindOk)) || ((!(oldK == nil)) && (!(alEq(oldK, rk))))) {
			return alSym("no")
		} else if (!(oldK == nil)) {
			return xaAirOptLoopWfHpsEx(alTail(reqs), lp, fx_2, rs, expCalls, acc, kmap)
		} else if (alLen(kmap) >= 4) {
			return alSym("no")
		} else {
			return xaAirOptLoopWfHpsEx(alTail(reqs), lp, fx_2, rs, expCalls, alCons(hp, acc), alPut(kmap, hp, rk))
		}
	}
}

// Collect `(v . kind)` requirements from setter sites `sites` onto `acc`.
func xaAirOptLoopWfSiteReqs(sites any, acc any) any {
	if (sites == nil) {
		return acc
	} else {
		return xaAirOptLoopWfSiteReqs(
			alTail(sites),
			alCons(alCons(nth(4, alHead(sites)), nth(5, alHead(sites))), acc),
		)
	}
}

// True when no key in map `m` starts with `pfx`.
// local
func xaAirOptLoopPfxFreeM(m any, pfx any) any {
	return xaAirOptBwPfxFreeM(m, pfx)
}

// Pick a fresh `"lvw<k>_"` prefix absent from `blkidx`, `valtbl`, and `taken`.
// local
func xaAirOptLoopLvwPfx(k int64, blkidx any, valtbl any, taken any) any {
	p := alCat("lvw", alCat(alStr(k), "_"))
	if (alTruthy(xaAirOptLoopPfxFreeM(blkidx, p)) &&
		alTruthy(xaAirOptLoopPfxFreeM(valtbl, p)) &&
		alTruthy(xaAirOptLoopPfxFreeM(taken, p))) {
		return p
	} else {
		return xaAirOptLoopLvwPfx(alWrap((k + 1)), blkidx, valtbl, taken)
	}
}

// Build cloned `c-bst` (`cloned_v -> (rk . hp)`) from `exp-reqs`, `vmap`, and `kmap`.
// local
func xaAirOptLoopWfCloneSt(expReqs any, vmap any, lp any, fx_2 any, rs any, expCalls any, kmap any, acc any) any {
	if (expReqs == nil) {
		return acc
	} else {
		req := alHead(expReqs)
		ov := alHead(req)
		rk := alTail(req)
		hp := xaAirOptLoopIdentExWl(
			[]any{[]any{alSym("var"), ov}},
			lp,
			fx_2,
			rs,
			expCalls,
			map[any]any{},
			nil,
			0,
		)
		cv0 := alGet(vmap, ov)
		cv := func() any { if (cv0 == nil) { return ov }; return xaAirPwfVar(cv0) }()
		return xaAirOptLoopWfCloneSt(
			alTail(expReqs),
			vmap,
			lp,
			fx_2,
			rs,
			expCalls,
			kmap,
			func() any { if (stringp(cv) && (!(hp == nil)) && alEq(alGet(kmap, hp), rk)) { return alPut(acc, cv, alCons(rk, hp)) }; return acc }(),
		)
	}
}

// Copy `"fix"` facts across `vmap` into cloned `valtbl` so `rt_fbip_i64_vec_set` expansion sees cloned `fix` vars.
// local
func xaAirOptLoopWfCloneVt(ks any, vmap any, vt0 any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		ov := alHead(ks)
		cv0 := alGet(vmap, ov)
		cv := func() any { if (cv0 == nil) { return nil }; return xaAirPwfVar(cv0) }()
		ent := alGet(vt0, ov)
		return xaAirOptLoopWfCloneVt(
			alTail(ks),
			vmap,
			vt0,
			func() any { if (stringp(cv) && pairp(ent)) { return alPut(acc, cv, ent) }; return acc }(),
		)
	}
}

// True when any instruction in `blks` still calls an `rt_fbip_*_vec_set` routine (fail-closed expansion check).
// local
func xaAirOptLoopHasFbipBlksP(blks any) any {
	if (blks == nil) {
		return nil
	} else {
		ins := xaAirBlkInsts(alHead(blks))
		n := alLen(ins)
		if alTruthy(xaAirOptLoopHasFbipInstsP(ins, 0, n)) {
			return true
		} else {
			return xaAirOptLoopHasFbipBlksP(alTail(blks))
		}
	}
}

// True when any instruction in `ins[i..n)` calls an `rt_fbip_*_vec_set` runtime routine.
// local
func xaAirOptLoopHasFbipInstsP(ins any, i int64, n int64) any {
	if (i >= n) {
		return nil
	} else {
		in0 := alVecRef(ins, i)
		if (alEqual(xaAirPwfOp(in0), "call.rt") &&
			alTruthy(xaAirPtwFbipRtP(xaAirVCalleeName(xaAirInstArgs(in0))))) {
			return true
		} else {
			return xaAirOptLoopHasFbipInstsP(ins, alWrap((i + 1)), n)
		}
	}
}

// Walk cloned blocks `cblks`, expanding every block in `cm` via `xa-air-ptw-split-cold-blk` (fails closed -> `'fail`).
// local
func xaAirOptLoopWfExpWalk(cblks any, cm any, cBst any, uses any, vt any, pfx any, bid int64, acc any, extra any) any {
	if (cblks == nil) {
		return xaAppendFast(reverse(acc), extra)
	} else {
		blk := alHead(cblks)
		bn := xaAirBlkName(blk)
		if (!(alHas(cm, bn))) {
			return xaAirOptLoopWfExpWalk(
				alTail(cblks),
				cm,
				cBst,
				uses,
				vt,
				pfx,
				alWrap((bid + 1)),
				alCons(blk, acc),
				extra,
			)
		} else {
			er := xaAirPtwSplitColdBlk(blk, bid, cBst, uses, vt, pfx, 0)
			if ((er == nil) || alTruthy(xaAirOptLoopHasFbipBlksP(alCons(alHead(er), alTail(er))))) {
				return alSym("fail")
			} else {
				return xaAirOptLoopWfExpWalk(
					alTail(cblks),
					cm,
					cBst,
					uses,
					vt,
					pfx,
					alWrap((bid + 1)),
					alCons(alHead(er), acc),
					xaAppendFast(extra, alTail(er)),
				)
			}
		}
	}
}

// Map original block ids `ids` through `blocks` and `bmap` into a set of cloned block names.
// local
func xaAirOptLoopWfCloneBset(ids any, blocks any, bmap any, acc any) any {
	if (ids == nil) {
		return acc
	} else {
		cn := alGet(bmap, xaAirBlkName(alVecRef(blocks, alHead(ids))))
		return xaAirOptLoopWfCloneBset(
			alTail(ids),
			blocks,
			bmap,
			func() any { if (cn == nil) { return acc }; return alPut(acc, cn, true) }(),
		)
	}
}

// Expand reachable cold FBIP blocks in fast-clone `cblks` under writable plan `wf`; returns expanded `cblks` or `'fail`.
func xaAirOptLoopWfExpandClone(cblks any, wf any, lp any, fx_2 any, blocks any, bmap any, vmap any, taken any) any {
	expBlks := nth(4, wf)
	if ((expBlks == nil) || (alLen(expBlks) == 0)) {
		return cblks
	} else {
		cv := xaAirListToVec(cblks)
		uses := xaAirPwfUses(cv, 0, alLen(cv), map[any]any{})
		vt := xaAirOptLoopWfCloneVt(mapKeys(vmap), vmap, alVecRef(fx_2, 2), alVecRef(fx_2, 2))
		cBst := xaAirOptLoopWfCloneSt(
			nth(7, wf),
			vmap,
			lp,
			fx_2,
			nth(8, wf),
			nth(5, wf),
			nth(6, wf),
			map[any]any{},
		)
		cm := xaAirOptLoopWfCloneBset(mapKeys(expBlks), blocks, bmap, map[any]any{})
		pfx := xaAirOptLoopLvwPfx(0, alVecRef(fx_2, 1), alVecRef(fx_2, 2), taken)
		return xaAirOptLoopWfExpWalk(cblks, cm, cBst, uses, vt, pfx, 0, nil, nil)
	}
}

// True when `fn` is already a whole-function zero-alloc leaf PTW candidate (PTW hoists writability at function entry
// without duplicating the loop inside the wrapper or blocking `uiv_` induction-variable descaling).
// local
func xaAirOptLoopWbcePtwInstsP(insts any, i int64, n int64, coldP any, uses any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		op := xaAirPwfOp(ins)
		args := xaAirInstArgs(ins)
		if (alTruthy(xaAirPwfSafeInstP(ins)) || alTruthy(xaAirPtwOvfAluP(op))) {
			return xaAirOptLoopWbcePtwInstsP(insts, alWrap((i + 1)), n, coldP, uses)
		} else if (alEqual(op, "call.rt") &&
			alTruthy(func() any {
				rtn := xaAirVCalleeName(args)
				return alOr(
					xaAirPtwTrapRtP(rtn),
					func() any {
						return alOr(xaAirPtwFbipRtP(rtn), func() any { return xaAirPtwRoRtP(rtn) })
					},
				)
			}())) {
			return xaAirOptLoopWbcePtwInstsP(insts, alWrap((i + 1)), n, coldP, uses)
		} else if (alTruthy(coldP) && (!(xaAirPtwMatchFboxAt(insts, i, n, uses) == nil))) {
			return xaAirOptLoopWbcePtwInstsP(insts, alWrap((i + 4)), n, coldP, uses)
		} else {
			return nil
		}
	}
}

// True when every block in `blocks[b..nb)` is a safe zero-alloc leaf block for whole-function PTW hoisting.
// local
func xaAirOptLoopWbcePtwBlksP(blocks any, b int64, nb int64, uses any) any {
	if (b >= nb) {
		return true
	} else {
		blk := alVecRef(blocks, b)
		at := xaAirBlkAttrs(blk)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		coldP := alAnd(xaAirVHasAttrP(at, "cold"), func() any { return (xaAirBlkParams(blk) == nil) })
		if (alTruthy(xaAirVHasAttrP(at, "handler")) ||
			(!(alEqual(top, "jump") ||
				alEqual(top, "br") ||
				alEqual(top, "switch") ||
				alEqual(top, "ret") ||
				alEqual(top, "trap") ||
				alEqual(top, "unreachable")))) {
			return nil
		} else {
			ins := xaAirBlkInsts(blk)
			if alTruthy(xaAirOptLoopWbcePtwInstsP(ins, 0, alLen(ins), coldP, uses)) {
				return xaAirOptLoopWbcePtwBlksP(blocks, alWrap((b + 1)), nb, uses)
			} else {
				return nil
			}
		}
	}
}

// Skip pre-PTW `'wbce` loop duplication when `fn` is already a self-contained zero-alloc leaf PTW candidate.
func xaAirOptLoopWbceSkipPtwP(fn any) any {
	nm := xaAirFnName(fn)
	nl := alLen(nm)
	at := xaAirFnAttrs(fn)
	blocks := xaAirFnBlocks(fn)
	nb := func() any { if vecp(blocks) { return alLen(blocks) }; return 0 }()
	return alAnd(
		(nb >= 2),
		func() any {
			return alAnd(
				xaAirVHasAttrP(at, "loop-opt"),
				func() any {
					return alAnd(
						(!(alTruthy(xaAirVHasAttrP(at, "entry")))),
						func() any {
							return alAnd(
								(!(alTruthy(xaAirVHasAttrP(at, "acr-preempt")))),
								func() any {
									return alAnd(
										(!(alTruthy(xaAirVHasAttrP(at, "wproof-calls")))),
										func() any {
											return alAnd(
												(!(alTruthy(xaAirVHasAttrP(at, "ffi-export")))),
												func() any {
													return alAnd(
														(!alTruthy(xaAirPtwForbidAttrP(fn))),
														func() any {
															return alAnd(
																(!((nl >= 5) && alTruthy(stringEqAt(nm, alWrap((nl - 5)), "__pwf")))),
																func() any {
																	return alAnd(
																		(!alTruthy(xaAirPtwHasPfxP(mapKeys(xaAirFnBlkidx(fn))))),
																		func() any {
																			return alAnd(
																				(!alTruthy(xaAirPtwHasPfxP(mapKeys(xaAirFnValtbl(fn))))),
																				func() any {
																					return alAnd(
																						(!(xaAirPtwPickParams(xaAirBlkParams(alVecRef(blocks, 0)), 0, 8, nil) == nil)),
																						func() any {
																							return xaAirOptLoopWbcePtwBlksP(blocks, 0, nb, xaAirPwfUses(blocks, 0, nb, map[any]any{}))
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
}

// IV-free writable-only loop versioning (`'wbce`) for non-counted/indirect loops: hoists `sandbox != 2`,
// `rt_w1d_vec_writable`, and pairwise disjointness into one `lv-wdisp` block and expands cold FBIP blocks in the clone.
func xaAirOptLoopWbce(fn any, fx_2 any, lp any) any {
	wf := xaAirOptLoopWfPlan(fx_2, lp, nil, nil, nil)
	if (wf == nil) {
		return nil
	} else {
		blocks := alVecRef(fx_2, 0)
		rg := xaAirOptLoopRegion(lp, fx_2)
		defs := xaAirOptLoopDefs(alTail(rg), blocks, map[any]any{})
		us := mapKeys(xaAirOptLoopOutUses(blocks, 0, alLen(blocks), alHead(rg), defs, map[any]any{}))
		lc := func() any { if (us == nil) { return alCons(map[any]any{}, map[any]any{}) }; return xaAirOptLoopLcssaMulti(lp, fx_2, rg, defs, map[any]any{}) }()
		if alEq(lc, alSym("no")) {
			return nil
		} else {
			dk := xaAirOptLoopDisp(lp, fx_2, alTail(lc))
			wc := xaAirOptLoopWfConds(wf, alVecRef(dk, 2), xaAirOptLoopMs(alVecRef(dk, 3)), nil, fx_2)
			ok := func() any { if (wc == nil) { return nil }; return xaAirOptLoopAll(alHead(wc), alTail(wc), fx_2) }()
			if (ok == nil) {
				return nil
			} else {
				ms := alTail(ok)
				cl := xaAirOptLoopClone(
					xaAirOptLoopCurBlks(alTail(rg), alHead(lc), blocks, nil),
					fx_2,
					"_lf",
					alVecRef(ms, 1),
				)
				bmap := alVecRef(cl, 1)
				hn := alVecRef(lp, 5)
				fh := alGet(bmap, hn)
				cb1 := xaAirOptLoopWfForce(nth(0, wf), alVecRef(cl, 0), blocks, bmap, nth(3, wf))
				cb2 := xaAirOptLoopWfExpandClone(cb1, wf, lp, fx_2, blocks, bmap, alVecRef(cl, 2), alVecRef(cl, 3))
				if alEq(cb2, alSym("fail")) {
					return nil
				} else {
					cb3 := xaAirOptLoopMarkFh(cb2, fh)
					dps := xaAirSroaParamVars(alVecRef(dk, 1), nil)
					d1 := xaAirMkBlk(
						-1,
						alVecRef(dk, 0),
						alVecRef(dk, 1),
						xaAirListToVec(reverse(alVecRef(ms, 0))),
						xaAirMkTerm(
							"br",
							[]any{alHead(ok), []any{alSym("blk-ref"), fh, dps}, []any{alSym("blk-ref"), hn, dps}},
							nil,
							nil,
						),
						[]any{"lv-wdisp"},
					)
					return alCons(xaAirOptLoopAssemble(fn, fx_2, lp, alHead(lc), alCons(d1, cb3), alVecRef(dk, 0)), []any{hn, fh})
				}
			}
		}
	}
}

// True when any block in `blocks[b..nb)` has a `"handler"` attribute.
// local
func xaAirPtwRootHasHandlerP(blocks any, b int64, nb int64) any {
	if (b >= nb) {
		return nil
	} else if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, b)), "handler")) {
		return true
	} else {
		return xaAirPtwRootHasHandlerP(blocks, alWrap((b + 1)), nb)
	}
}

// True when any instruction or tailcall in `blocks[b..nb)` directly calls a function in `twins`.
// local
func xaAirPtwRootHasTwinCallP(blocks any, b int64, nb int64, twins any) any {
	if ((b >= nb) || (alLen(twins) == 0)) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		ins := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		ta := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		tcHit := ((!(tm == nil)) &&
			alEqual(alStr(xaAirTermOp(tm)), "tailcall") &&
			pairp(ta) &&
			alEq(xaAirVOpTag(alHead(ta)), alSym("imm-sym")) &&
			alHas(twins, alStr(xaAirVOpArg1(alHead(ta)))))
		if (alTruthy(tcHit) || alTruthy(xaAirPtwRootInstsTwinP(ins, 0, xaAirVNinsts(ins), twins))) {
			return true
		} else {
			return xaAirPtwRootHasTwinCallP(blocks, alWrap((b + 1)), nb, twins)
		}
	}
}

// True when any direct `call` in `insts[i..n)` targets a function present in `twins`.
// local
func xaAirPtwRootInstsTwinP(insts any, i int64, n int64, twins any) any {
	if (i >= n) {
		return nil
	} else {
		in0 := xaAirVInstAt(insts, i)
		as := xaAirInstArgs(in0)
		if (alEqual(xaAirPwfOp(in0), "call") &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
			alHas(twins, alStr(xaAirVOpArg1(alHead(as))))) {
			return true
		} else {
			return xaAirPtwRootInstsTwinP(insts, alWrap((i + 1)), n, twins)
		}
	}
}

// Discovery-only kill-on-unsafe transfer for root PTW candidates (`env = (twins ro-fns retp ext-tc)`).
// local
func xaAirPtwRootProvInsts(insts any, i int64, n int64, coldOk any, st any, env any, uses any, valtbl any) any {
	if ((i >= n) || (alLen(st) == 0)) {
		return st
	} else {
		ins := xaAirVInstAt(insts, i)
		op := xaAirPwfOp(ins)
		args := xaAirInstArgs(ins)
		dst := xaAirPwfDst(ins)
		twins := nth(0, env)
		roFns := nth(1, env)
		retp := nth(2, env)
		extTc := nth(3, env)
		fb := func() any { if (alTruthy(coldOk) && (i < 64)) { return xaAirPtwMatchFboxAt(insts, i, n, uses) }; return nil }()
		if (!(fb == nil)) {
			v := xaAirPwfVar(nth(1, fb))
			ve := func() any { if (v == nil) { return nil }; return alGet(st, v) }()
			if (!(ve == nil)) {
				return xaAirPtwRootProvInsts(
					insts,
					alWrap((i + 4)),
					n,
					coldOk,
					alPut(st, nth(4, fb), ve),
					env,
					uses,
					valtbl,
				)
			} else {
				return map[any]any{}
			}
		} else if (alEqual(op, "l.copy") || alEqual(op, "h.refine")) {
			v := func() any { if pairp(args) { return xaAirPwfVar(alHead(args)) }; return nil }()
			vk := func() any { if (v == nil) { return nil }; return alGet(st, v) }()
			return xaAirPtwRootProvInsts(
				insts,
				alWrap((i + 1)),
				n,
				coldOk,
				func() any {
					if (dst == nil) {
						return st
					} else if (vk == nil) {
						return xaAirPwfKill(st, dst)
					} else {
						return alPut(st, dst, vk)
					}
				}(),
				env,
				uses,
				valtbl,
			)
		} else if (alEqual(op, "l.select") && (xaListLen(args) == 3) && (!(dst == nil))) {
			va := xaAirPwfVar(nth(1, args))
			vb := xaAirPwfVar(nth(2, args))
			mv := func() any { if ((va == nil) || (vb == nil)) { return nil }; return xaAirPtwMeetVal(alGet(st, va), alGet(st, vb)) }()
			return xaAirPtwRootProvInsts(
				insts,
				alWrap((i + 1)),
				n,
				coldOk,
				func() any { if (mv == nil) { return xaAirPwfKill(st, dst) }; return alPut(st, dst, mv) }(),
				env,
				uses,
				valtbl,
			)
		} else if (alEqual(op, "call.rt") && alTruthy(xaAirPtwFbipRtP(xaAirVCalleeName(args)))) {
			v := func() any { if (pairp(args) && pairp(alTail(args))) { return xaAirPwfVar(nth(1, args)) }; return nil }()
			ve := func() any { if (v == nil) { return nil }; return alGet(st, v) }()
			expOk := alAnd(coldOk, func() any { return (!(xaAirPtwMatchFbip1At(insts, i, valtbl) == nil)) })
			if (ve == nil) {
				return map[any]any{}
			} else {
				return xaAirPtwRootProvInsts(
					insts,
					alWrap((i + 1)),
					n,
					expOk,
					func() any { if (dst == nil) { return st }; return alPut(st, dst, ve) }(),
					env,
					uses,
					valtbl,
				)
			}
		} else if (alTruthy(xaAirPwfSafeInstP(ins)) ||
			alTruthy(xaAirPtwOvfAluP(op)) ||
			(alEqual(op, "call.rt") &&
				(alTruthy(xaAirPtwTrapRtP(xaAirVCalleeName(args))) ||
					alTruthy(xaAirPtwRoRtP(xaAirVCalleeName(args)))))) {
			return xaAirPtwRootProvInsts(
				insts,
				alWrap((i + 1)),
				n,
				coldOk,
				xaAirPtwKillDsts(xaAirInstDsts(ins), st),
				env,
				uses,
				valtbl,
			)
		} else if (alEqual(op, "call") &&
			pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
			(!(alTruthy(xaAirVHasAttrP(xaAirInstAttrs(ins), "wproof"))))) {
			cn := alStr(xaAirVOpArg1(alHead(args)))
			cr := alGet(twins, cn)
			if ((!(cr == nil)) && alHas(extTc, cn)) {
				return map[any]any{}
			} else if (!(cr == nil)) {
				rk := alGet(retp, cn)
				cpl := alVecRef(cr, 1)
				c0 := func() any { if ((!(rk == nil)) && pairp(cpl) && (alTail(cpl) == nil)) { return nth(alHead(alHead(cpl)), alTail(args)) }; return nil }()
				cv := func() any { if (c0 == nil) { return nil }; return xaAirPwfVar(c0) }()
				ve := func() any { if (cv == nil) { return nil }; return alGet(st, cv) }()
				st1 := func() any {
					if (dst == nil) {
						return st
					} else if (!(ve == nil)) {
						return alPut(st, dst, ve)
					} else {
						return xaAirPwfKill(st, dst)
					}
				}()
				return xaAirPtwRootProvInsts(insts, alWrap((i + 1)), n, nil, st1, env, uses, valtbl)
			} else if alHas(roFns, cn) {
				return xaAirPtwRootProvInsts(
					insts,
					alWrap((i + 1)),
					n,
					nil,
					xaAirPtwKillDsts(xaAirInstDsts(ins), st),
					env,
					uses,
					valtbl,
				)
			} else {
				return map[any]any{}
			}
		} else {
			return map[any]any{}
		}
	}
}

// Single RPO provenance discovery pass for root PTW candidates.
// local
func xaAirPtwRootProvPass(rpo any, blocks any, preds any, exits any, est any, env any, uses any, valtbl any) any {
	if (rpo == nil) {
		return exits
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		es := alGet(preds, b)
		bps := xaAirBlkParams(blk)
		coldP := alAnd(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold"), func() any { return (bps == nil) })
		st0 := func() any {
			if ((b == 0) && (es == nil)) {
				return est
			} else if (b == 0) {
				return alTail(xaAirPtwJoinEdges(es, exits, bps, est, map[any]any{}, nil, nil, map[any]any{}))
			} else {
				jr := xaAirPtwJoinEdges(es, exits, bps, map[any]any{}, map[any]any{}, true, nil, map[any]any{})
				return xaAirR2mMergeMap(mapKeys(alTail(jr)), alTail(jr), xaAirPtwKillParams(bps, alHead(jr)))
			}
		}()
		insts := xaAirBlkInsts(blk)
		st1 := xaAirPtwRootProvInsts(insts, 0, xaAirVNinsts(insts), coldP, st0, env, uses, valtbl)
		return xaAirPtwRootProvPass(alTail(rpo), blocks, preds, alPut(exits, b, st1), est, env, uses, valtbl)
	}
}

// Collect `kmap` demands from direct twin calls/tailcalls across `blocks[b..nb)` using flattened `prov-m`.
// local
func xaAirPtwRootCallKmap(blocks any, b int64, nb int64, twins any, provM any, kmap any) any {
	if ((b >= nb) || alEq(kmap, alSym("conflict"))) {
		return kmap
	} else {
		blk := alVecRef(blocks, b)
		ins := xaAirBlkInsts(blk)
		km1 := xaAirPtwRootInstKmap(ins, 0, xaAirVNinsts(ins), twins, provM, kmap)
		tm := xaAirBlkTerm(blk)
		ta := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		km2 := func() any {
			if ((!(alEq(km1, alSym("conflict")))) &&
				(!(tm == nil)) &&
				alEqual(alStr(xaAirTermOp(tm)), "tailcall") &&
				pairp(ta) &&
				alEq(xaAirVOpTag(alHead(ta)), alSym("imm-sym")) &&
				(!(alTruthy(xaAirVHasAttrP(xaAirTermAttrs(tm), "wproof"))))) {
				cr := alGet(twins, alStr(xaAirVOpArg1(alHead(ta))))
				if (cr == nil) {
					return km1
				} else {
					return xaAirPtwPropMergeArgs(alVecRef(cr, 1), alTail(ta), alVecRef(cr, 3), provM, km1)
				}
			} else {
				return km1
			}
		}()
		return xaAirPtwRootCallKmap(blocks, alWrap((b + 1)), nb, twins, provM, km2)
	}
}

// Accumulate `kmap` demands from direct `twins` calls across `insts[i..n)`.
// local
func xaAirPtwRootInstKmap(insts any, i int64, n int64, twins any, provM any, kmap any) any {
	if ((i >= n) || alEq(kmap, alSym("conflict"))) {
		return kmap
	} else {
		ins := xaAirVInstAt(insts, i)
		args := xaAirInstArgs(ins)
		cr := func() any {
			if (alEqual(xaAirPwfOp(ins), "call") &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
				(!(alTruthy(xaAirVHasAttrP(xaAirInstAttrs(ins), "wproof"))))) {
				return alGet(twins, alStr(xaAirVOpArg1(alHead(args))))
			} else {
				return nil
			}
		}()
		km1 := func() any { if (cr == nil) { return kmap }; return xaAirPtwPropMergeArgs(alVecRef(cr, 1), alTail(args), alVecRef(cr, 3), provM, kmap) }()
		return xaAirPtwRootInstKmap(insts, alWrap((i + 1)), n, twins, provM, km1)
	}
}

// Strict kill-on-unsafe instruction transfer for root PTW verification and call-site retargeting.
// `cold-ok` stays true only while every earlier op in the cold block is accepted by `xa-air-ptw-cold-step-st`/expander;
// non-tail calls to `ext-tc` twins retarget the call itself but kill `st1` to `(map)` on return.
// local
func xaAirPtwRootXfer(insts any, i int64, n int64, coldOk any, st any, env any, uses any, valtbl any, rwP any, nrt int64, acc any) any {
	if (i >= n) {
		return alCons(st, alCons(nrt, acc))
	} else {
		ins := xaAirVInstAt(insts, i)
		op := xaAirPwfOp(ins)
		args := xaAirInstArgs(ins)
		dst := xaAirPwfDst(ins)
		twins := nth(0, env)
		roFns := nth(1, env)
		retp := nth(2, env)
		extTc := nth(3, env)
		fb := func() any { if (alTruthy(coldOk) && (i < 64) && (alLen(st) > 0)) { return xaAirPtwMatchFboxAt(insts, i, n, uses) }; return nil }()
		if ((!(fb == nil)) &&
			alTruthy(func() any {
				v := xaAirPwfVar(nth(1, fb))
				return ((!(v == nil)) && alEq(xaAirPtwVk(alGet(st, v)), nth(0, fb)))
			}())) {
			v := xaAirPwfVar(nth(1, fb))
			ve := alGet(st, v)
			acc1 := func() any { if alTruthy(rwP) { return alCons(xaAirVInstAt(insts, alWrap((i + 3))), alCons(xaAirVInstAt(insts, alWrap((i + 2))), alCons(xaAirVInstAt(insts, alWrap((i + 1))), alCons(ins, acc)))) }; return acc }()
			return xaAirPtwRootXfer(
				insts,
				alWrap((i + 4)),
				n,
				coldOk,
				alPut(st, nth(4, fb), ve),
				env,
				uses,
				valtbl,
				rwP,
				nrt,
				acc1,
			)
		} else if (alEqual(op, "l.copy") || alEqual(op, "h.refine")) {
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
			return xaAirPtwRootXfer(
				insts,
				alWrap((i + 1)),
				n,
				coldOk,
				st1,
				env,
				uses,
				valtbl,
				rwP,
				nrt,
				func() any { if alTruthy(rwP) { return alCons(ins, acc) }; return acc }(),
			)
		} else if (alEqual(op, "l.select") && (xaListLen(args) == 3) && (!(dst == nil))) {
			va := xaAirPwfVar(nth(1, args))
			vb := xaAirPwfVar(nth(2, args))
			mv := func() any { if ((va == nil) || (vb == nil)) { return nil }; return xaAirPtwMeetVal(alGet(st, va), alGet(st, vb)) }()
			st1 := func() any { if (mv == nil) { return xaAirPwfKill(st, dst) }; return alPut(st, dst, mv) }()
			return xaAirPtwRootXfer(
				insts,
				alWrap((i + 1)),
				n,
				coldOk,
				st1,
				env,
				uses,
				valtbl,
				rwP,
				nrt,
				func() any { if alTruthy(rwP) { return alCons(ins, acc) }; return acc }(),
			)
		} else if (alEqual(op, "call.rt") && alTruthy(xaAirPtwFbipRtP(xaAirVCalleeName(args)))) {
			fk := xaAirPwfRtKind(xaAirVCalleeName(args))
			v := func() any { if (pairp(args) && pairp(alTail(args))) { return xaAirPwfVar(nth(1, args)) }; return nil }()
			ve := func() any { if (v == nil) { return nil }; return alGet(st, v) }()
			ok := ((!(v == nil)) && alEq(xaAirPtwVk(ve), fk))
			expOk := alAnd(
				coldOk,
				func() any {
					return alAnd(ok, func() any { return (!(xaAirPtwMatchFbip1At(insts, i, valtbl) == nil)) })
				},
			)
			st1 := func() any { if alTruthy(ok) { return func() any { if (dst == nil) { return st }; return alPut(st, dst, ve) }() }; return map[any]any{} }()
			return xaAirPtwRootXfer(
				insts,
				alWrap((i + 1)),
				n,
				expOk,
				st1,
				env,
				uses,
				valtbl,
				rwP,
				nrt,
				func() any { if alTruthy(rwP) { return alCons(ins, acc) }; return acc }(),
			)
		} else if (alTruthy(xaAirPwfSafeInstP(ins)) ||
			alTruthy(xaAirPtwOvfAluP(op)) ||
			(alEqual(op, "call.rt") &&
				(alTruthy(xaAirPtwTrapRtP(xaAirVCalleeName(args))) ||
					alTruthy(xaAirPtwRoRtP(xaAirVCalleeName(args)))))) {
			return xaAirPtwRootXfer(
				insts,
				alWrap((i + 1)),
				n,
				coldOk,
				xaAirPtwKillDsts(xaAirInstDsts(ins), st),
				env,
				uses,
				valtbl,
				rwP,
				nrt,
				func() any { if alTruthy(rwP) { return alCons(ins, acc) }; return acc }(),
			)
		} else if (alEqual(op, "call") &&
			pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
			(!(alTruthy(xaAirVHasAttrP(xaAirInstAttrs(ins), "wproof"))))) {
			cn := alStr(xaAirVOpArg1(alHead(args)))
			cr := alGet(twins, cn)
			ok := alAnd(
				(!(cr == nil)),
				func() any {
					return xaAirPtwCallArgsOkP(alVecRef(cr, 1), alTail(args), st, alVecRef(cr, 3))
				},
			)
			if alTruthy(ok) {
				rk := alGet(retp, cn)
				st1 := func() any {
					if alHas(extTc, cn) {
						return map[any]any{}
					} else if (dst == nil) {
						return st
					} else if (rk == nil) {
						return xaAirPwfKill(st, dst)
					} else {
						return alPut(st, dst, alCons(rk, nil))
					}
				}()
				nins := func() any {
					if alTruthy(rwP) {
						return xaAirMkInst(
							xaAirInstDsts(ins),
							xaAirInstOp(ins),
							alCons([]any{alSym("imm-sym"), alCat(cn, "__pwf")}, alTail(args)),
							xaAirInstFacts(ins),
							xaAirInstSrc(ins),
							xaAirInstAttrs(ins),
						)
					} else {
						return ins
					}
				}()
				return xaAirPtwRootXfer(
					insts,
					alWrap((i + 1)),
					n,
					nil,
					st1,
					env,
					uses,
					valtbl,
					rwP,
					alWrap((nrt + 1)),
					func() any { if alTruthy(rwP) { return alCons(nins, acc) }; return acc }(),
				)
			} else if alHas(roFns, cn) {
				return xaAirPtwRootXfer(
					insts,
					alWrap((i + 1)),
					n,
					nil,
					xaAirPtwKillDsts(xaAirInstDsts(ins), st),
					env,
					uses,
					valtbl,
					rwP,
					nrt,
					func() any { if alTruthy(rwP) { return alCons(ins, acc) }; return acc }(),
				)
			} else {
				return xaAirPtwRootXfer(
					insts,
					alWrap((i + 1)),
					n,
					nil,
					map[any]any{},
					env,
					uses,
					valtbl,
					rwP,
					nrt,
					func() any { if alTruthy(rwP) { return alCons(ins, acc) }; return acc }(),
				)
			}
		} else {
			return xaAirPtwRootXfer(
				insts,
				alWrap((i + 1)),
				n,
				nil,
				map[any]any{},
				env,
				uses,
				valtbl,
				rwP,
				nrt,
				func() any { if alTruthy(rwP) { return alCons(ins, acc) }; return acc }(),
			)
		}
	}
}

// Single RPO pass for strict kill-on-unsafe root PTW verification; returns `(exits . n-retargeted)`.
// local
func xaAirPtwRootVpass(rpo any, blocks any, preds any, exits any, est any, strictP any, env any, uses any, valtbl any, nrt int64) any {
	if (rpo == nil) {
		return alCons(exits, nrt)
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		es := alGet(preds, b)
		bps := xaAirBlkParams(blk)
		coldP := alAnd(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold"), func() any { return (bps == nil) })
		st0 := func() any {
			if ((b == 0) && (es == nil)) {
				return est
			} else if (b == 0) {
				return alTail(xaAirPtwJoinEdges(es, exits, bps, est, map[any]any{}, nil, strictP, map[any]any{}))
			} else {
				jr := xaAirPtwJoinEdges(es, exits, bps, map[any]any{}, map[any]any{}, true, strictP, map[any]any{})
				return xaAirR2mMergeMap(mapKeys(alTail(jr)), alTail(jr), xaAirPtwKillParams(bps, alHead(jr)))
			}
		}()
		insts := xaAirBlkInsts(blk)
		xr := xaAirPtwRootXfer(insts, 0, xaAirVNinsts(insts), coldP, st0, env, uses, valtbl, nil, 0, nil)
		st1 := alHead(xr)
		nrt1 := alWrap((nrt + alHead(alTail(xr))))
		twins := nth(0, env)
		tm := xaAirBlkTerm(blk)
		ta := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		tcOk := alAnd(
			(!(tm == nil)),
			func() any {
				return alAnd(
					alEqual(alStr(xaAirTermOp(tm)), "tailcall"),
					func() any {
						return alAnd(
							pairp(ta),
							func() any {
								return alAnd(
									alEq(xaAirVOpTag(alHead(ta)), alSym("imm-sym")),
									func() any {
										return alAnd(
											(!(alTruthy(xaAirVHasAttrP(xaAirTermAttrs(tm), "wproof")))),
											func() any {
												return func() any {
													cr := alGet(twins, alStr(xaAirVOpArg1(alHead(ta))))
													return alAnd(
														(!(cr == nil)),
														func() any {
															return xaAirPtwCallArgsOkP(alVecRef(cr, 1), alTail(ta), st1, alVecRef(cr, 3))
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
		return xaAirPtwRootVpass(
			alTail(rpo),
			blocks,
			preds,
			alPut(exits, b, st1),
			est,
			strictP,
			env,
			uses,
			valtbl,
			func() any { if alTruthy(tcOk) { return alWrap((nrt1 + 1)) }; return nrt1 }(),
		)
	}
}

// Bounded fixpoint for strict kill-on-unsafe root PTW verification; returns `(exits . n-retargeted)` or nil.
// local
func xaAirPtwRootVfp(rpo any, blocks any, preds any, est any, exits any, prev any, env any, uses any, valtbl any, rounds int64) any {
	if (rounds <= 0) {
		return nil
	} else {
		pr := xaAirPtwRootVpass(rpo, blocks, preds, exits, est, (!(prev == nil)), env, uses, valtbl, 0)
		nex := alHead(pr)
		if ((!(prev == nil)) && alEqual(nex, prev)) {
			return pr
		} else {
			return xaAirPtwRootVfp(rpo, blocks, preds, est, nex, nex, env, uses, valtbl, alWrap((rounds - 1)))
		}
	}
}

// Filter `sites` down to only those proven writable of their required kind at block `h` in `exits`.
// local
func xaAirPtwRootProvenSites(sites any, exits any, acc any) any {
	if (sites == nil) {
		return reverse(acc)
	} else {
		s := alHead(sites)
		st := alGet(exits, nth(0, s))
		return xaAirPtwRootProvenSites(
			alTail(sites),
			exits,
			func() any { if ((!(st == nil)) && alEq(xaAirPtwVk(alGet(st, nth(4, s))), nth(5, s))) { return alCons(s, acc) }; return acc }(),
		)
	}
}

// Retarget only verified `call`/`tailcall` sites to `twins` in `blocks[b..nb)` using `name-entries` + forward transfer.
// local
func xaAirPtwRootRetargetBlks(blocks any, b int64, nb int64, nent any, env any, uses any, valtbl any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		st0 := alGet(nent, xaAirBlkName(blk))
		if ((st0 == nil) || (alLen(st0) == 0)) {
			return xaAirPtwRootRetargetBlks(blocks, alWrap((b + 1)), nb, nent, env, uses, valtbl, alCons(blk, acc))
		} else {
			insts := xaAirBlkInsts(blk)
			bps := xaAirBlkParams(blk)
			coldP := alAnd(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold"), func() any { return (bps == nil) })
			xr := xaAirPtwRootXfer(insts, 0, xaAirVNinsts(insts), coldP, st0, env, uses, valtbl, true, 0, nil)
			st1 := alHead(xr)
			nins := xaAirListToVec(reverse(alTail(alTail(xr))))
			twins := nth(0, env)
			tm := xaAirBlkTerm(blk)
			ta := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
			ntm := func() any {
				if ((!(tm == nil)) &&
					alEqual(alStr(xaAirTermOp(tm)), "tailcall") &&
					pairp(ta) &&
					alEq(xaAirVOpTag(alHead(ta)), alSym("imm-sym")) &&
					(!(alTruthy(xaAirVHasAttrP(xaAirTermAttrs(tm), "wproof"))))) {
					cn := alStr(xaAirVOpArg1(alHead(ta)))
					cr := alGet(twins, cn)
					if ((!(cr == nil)) &&
						alTruthy(xaAirPtwCallArgsOkP(alVecRef(cr, 1), alTail(ta), st1, alVecRef(cr, 3)))) {
						return xaAirMkTerm(
							"tailcall",
							alCons([]any{alSym("imm-sym"), alCat(cn, "__pwf")}, alTail(ta)),
							xaAirTermSrc(tm),
							xaAirTermAttrs(tm),
						)
					} else {
						return tm
					}
				} else {
					return tm
				}
			}()
			nblk := xaAirMkBlk(xaAirBlkId(blk), xaAirBlkName(blk), bps, nins, ntm, xaAirBlkAttrs(blk))
			return xaAirPtwRootRetargetBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				nent,
				env,
				uses,
				valtbl,
				alCons(nblk, acc),
			)
		}
	}
}

// Fail-closed check: true when any proven cold block in `blocks[b..nb)` still holds an unexpanded matched `fbox`.
// local
func xaAirPtwRootUnexpFboxP(blocks any, b int64, nb int64, nent any, uses any, valtbl any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		st := alGet(nent, xaAirBlkName(blk))
		hit := func() any {
			if ((!(st == nil)) &&
				(alLen(st) > 0) &&
				alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold")) &&
				(xaAirBlkParams(blk) == nil)) {
				ins := xaAirBlkInsts(blk)
				return xaAirPtwFindColdSplit(ins, 0, xaAirVNinsts(ins), st, uses, valtbl)
			} else {
				return nil
			}
		}()
		if ((!(hit == nil)) && alEq(nth(0, nth(1, hit)), alSym("fbox"))) {
			return true
		} else {
			return xaAirPtwRootUnexpFboxP(blocks, alWrap((b + 1)), nb, nent, uses, valtbl)
		}
	}
}

// Analyze one non-`twins` function as a root (exit-allocating) PTW candidate; returns `(rec psites exits nent)` or nil.
// local
func xaAirPtwRootAnalyze(fn any, allNames any, env any) any {
	twins := nth(0, env)
	nm := xaAirFnName(fn)
	nl := alLen(nm)
	at := xaAirFnAttrs(fn)
	blocks := xaAirFnBlocks(fn)
	nb := func() any { if vecp(blocks) { return alLen(blocks) }; return 0 }()
	elig := alAnd(
		(nb >= 2),
		func() any {
			return alAnd(
				xaAirVHasAttrP(at, "loop-opt"),
				func() any {
					return alAnd(
						(!(alTruthy(xaAirVHasAttrP(at, "opt-size")))),
						func() any {
							return alAnd(
								(!(alTruthy(xaAirVHasAttrP(at, "wasm-compact")))),
								func() any {
									return alAnd(
										(!(alTruthy(xaAirVHasAttrP(at, "entry")))),
										func() any {
											return alAnd(
												(!(alTruthy(xaAirVHasAttrP(at, "acr-preempt")))),
												func() any {
													return alAnd(
														(!(alTruthy(xaAirVHasAttrP(at, "wproof-calls")))),
														func() any {
															return alAnd(
																(!(alTruthy(xaAirVHasAttrP(at, "ffi-export")))),
																func() any {
																	return alAnd(
																		(!alTruthy(xaAirPtwForbidAttrP(fn))),
																		func() any {
																			return alAnd(
																				(!((nl >= 5) && alTruthy(stringEqAt(nm, alWrap((nl - 5)), "__pwf")))),
																				func() any {
																					return alAnd(
																						(!(alHas(allNames, alCat(nm, "__pwf")))),
																						func() any {
																							return alAnd(
																								(!alTruthy(xaAirPtwHasPfxP(mapKeys(xaAirFnBlkidx(fn))))),
																								func() any {
																									return alAnd(
																										(!alTruthy(xaAirPtwHasPfxP(mapKeys(xaAirFnValtbl(fn))))),
																										func() any {
																											return alAnd(
																												xaAirPtwHasLoopP(blocks, 0, nb),
																												func() any {
																													return alAnd(
																														(!(alTruthy(xaAirPtwRootHasHandlerP(blocks, 0, nb)))),
																														func() any {
																															return alOr(
																																xaAirPwfAnyProbeP(blocks, 0, nb),
																																func() any {
																																	return xaAirPtwRootHasTwinCallP(blocks, 0, nb, twins)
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
				},
			)
		},
	)
	if (!alTruthy(elig)) {
		return nil
	} else {
		vps := xaAirPtwPickParams(xaAirBlkParams(alVecRef(blocks, 0)), 0, 8, nil)
		if (vps == nil) {
			return nil
		} else {
			blkidx := xaAirFnBlkidx(fn)
			preds := alHead(xaAirPwfCfg(blocks, 0, nb, blkidx, map[any]any{}, map[any]any{}))
			defs := xaAirPwfDefs(blocks, 0, nb, nil, 0, map[any]any{})
			uses := xaAirPwfUses(blocks, 0, nb, map[any]any{})
			sites := xaAirPwfSites(blocks, 0, nb, preds, defs, uses, blkidx, nil)
			if ((!alTruthy(xaAirPtwSitesKindOkP(sites))) ||
				((xaListLen(sites) < 2) && (!(alTruthy(xaAirPtwRootHasTwinCallP(blocks, 0, nb, twins)))))) {
				return nil
			} else {
				rr := xaAirOptBlksRpo(blocks, blkidx)
				rpo := alHead(rr)
				vt := xaAirPtwFixwordVt(blocks, 0, nb, xaAirFnValtbl(fn))
				pest := xaAirPtwSeedProv(vps, map[any]any{})
				ex1 := xaAirPtwRootProvPass(rpo, blocks, preds, map[any]any{}, pest, env, uses, vt)
				pm := xaAirPtwFlatExits(mapKeys(ex1), ex1, xaAirPtwFlatSt(mapKeys(pest), pest, map[any]any{}))
				kr := func() any { if (sites == nil) { return alCons(map[any]any{}, nil) }; return xaAirPtwSitesKmap(sites, ex1, map[any]any{}, nil) }()
				km0 := func() any { if alEq(kr, alSym("conflict")) { return alSym("conflict") }; return xaAirPtwRootCallKmap(blocks, 0, nb, twins, pm, alHead(kr)) }()
				if (alEq(km0, alSym("conflict")) || (alLen(km0) == 0)) {
					return nil
				} else {
					pl := xaAirPtwFilterVps(vps, km0, nil)
					est := func() any { if ((!(pl == nil)) && (xaListLen(pl) <= 4)) { return xaAirPtwSeedEst(pl, km0, map[any]any{}) }; return nil }()
					vp := func() any { if (est == nil) { return nil }; return xaAirPtwRootVfp(rpo, blocks, preds, est, map[any]any{}, nil, env, uses, vt, 16) }()
					if (vp == nil) {
						return nil
					} else {
						psites := xaAirPtwRootProvenSites(sites, alHead(vp), nil)
						if ((xaListLen(psites) < 2) && (alTail(vp) < 1)) {
							return nil
						} else {
							nent := xaAirPtwNameEntries(blocks, 0, nb, preds, alHead(vp), est, map[any]any{}, map[any]any{})
							rec := []any{fn, pl, vps, km0, psites, nil, blkidx, rr, preds, map[any]any{}, pm}
							return []any{rec, psites, alHead(vp), nent}
						}
					}
				}
			}
		}
	}
}

// Build a root (exit-allocating) `<fn>__pwf` twin from verified `rinfo`, returning nil fail-closed if any proven `fbox` stays unexpanded.
// local
func xaAirPtwBuildRootTwin(rinfo any, env any) any {
	rec := nth(0, rinfo)
	psites := nth(1, rinfo)
	exits := nth(2, rinfo)
	nent := nth(3, rinfo)
	fn := alVecRef(rec, 0)
	sk := alVecRef(rec, 3)
	blocks0 := xaAirFnBlocks(fn)
	nb := alLen(blocks0)
	uses0 := xaAirPwfUses(blocks0, 0, nb, map[any]any{})
	bv1 := func() any {
		if (psites == nil) {
			return blocks0
		} else {
			decs := xaAirPtwAllDecs(psites, nil)
			sr := xaAirPwfRwSites(
				decs,
				blocks0,
				uses0,
				[]any{0, nil, xaAirFnValtbl(fn), xaAirFnBlkidx(fn), map[any]any{}},
				map[any]any{},
				nil,
				nb,
			)
			return xaAirPwfAssemble(blocks0, 0, nb, nth(1, sr), nth(2, sr), nil)
		}
	}()
	uses1 := xaAirPwfUses(bv1, 0, alLen(bv1), map[any]any{})
	vt1 := xaAirPtwFixwordVt(bv1, 0, alLen(bv1), xaAirFnValtbl(fn))
	bv2 := xaAirPtwRootRetargetBlks(bv1, 0, alLen(bv1), nent, env, uses1, vt1, nil)
	tr := xaAirPtwTagPlist(alVecRef(rec, 1), rec, exits, sk, bv2, xaAirFnParams(fn))
	bv3 := alHead(tr)
	nparams := alTail(tr)
	tfn0 := xaAirMkFn(
		alCat(xaAirFnName(fn), "__pwf"),
		nparams,
		xaAirFnRets(fn),
		xaAirFnEffects(fn),
		xaAirFnCaps(fn),
		bv3,
		map[any]any{},
		nil,
		map[any]any{},
		xaAirPtwTwinAttrs(xaAirFnAttrs(fn), nil),
	)
	tfn1 := xaAirOptLCfgDce(xaAirOptRebuildFn(tfn0, bv3))
	b1 := xaAirFnBlocks(tfn1)
	b1b := xaAirPtwElideLvWdisp(b1, 0, alLen(b1), nent, nil)
	uses2 := xaAirPwfUses(b1b, 0, alLen(b1b), map[any]any{})
	vt2 := xaAirPtwFixwordVt(b1b, 0, alLen(b1b), xaAirFnValtbl(tfn1))
	b2 := xaAirPtwInlineColdBlksEx(b1b, 0, alLen(b1b), nent, uses2, vt2, "ptw_", nil, nil)
	uses3 := xaAirPwfUses(b2, 0, alLen(b2), map[any]any{})
	if alTruthy(xaAirPtwRootUnexpFboxP(b2, 0, alLen(b2), nent, uses3, vt2)) {
		return nil
	} else {
		tfn2 := xaAirOptLFnCore(xaAirOptRebuildFn(tfn1, b2))
		return xaAirOptLCfgDce(xaAirOptBwFn(xaAirOptLicmFn(xaAirOptLFnCore(xaAirOptLCfgDce(tfn2)))))
	}
}

// Collect root (exit-allocating) PTW candidates across `fns` not already in `twins` (`env = (twins ro-fns retp ext-tc)`).
func xaAirPtwRootCollect(fns any, allNames any, env any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		ri := func() any { if alHas(nth(0, env), nm) { return nil }; return xaAirPtwRootAnalyze(fn, allNames, env) }()
		return xaAirPtwRootCollect(
			alTail(fns),
			allNames,
			env,
			func() any { if (ri == nil) { return acc }; return alPut(acc, nm, ri) }(),
		)
	}
}

// Apply root PTW wrappers + twins across `fns`, appending newly built root twins onto `extra` (fail-closed if twin returns nil).
func xaAirPtwRootApply(fns any, roots any, env any, acc any, extra any) any {
	if (fns == nil) {
		return xaAppendFast(reverse(acc), reverse(extra))
	} else {
		fn := alHead(fns)
		ri := alGet(roots, xaAirFnName(fn))
		tw := func() any { if (ri == nil) { return nil }; return xaAirPtwBuildRootTwin(ri, env) }()
		if (tw == nil) {
			return xaAirPtwRootApply(alTail(fns), roots, env, alCons(fn, acc), extra)
		} else {
			return xaAirPtwRootApply(
				alTail(fns),
				roots,
				env,
				alCons(xaAirPtwWrapOrig(nth(0, ri)), acc),
				alCons(tw, extra),
			)
		}
	}
}

