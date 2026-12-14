// [Alien pure view (go) | 229 fns, 0 structs | 0 effectful]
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
func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored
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

// Canonical lowercase spelling of a trait, type, method, or binder symbol, used as the key of every T9C table.
func xanT9cLc(x any) any {
	return stringDowncase(alStr(x))
}

// Canonical key of a type an impl may be written for. A named type keys by its lowercase spelling; a
// container type keys by the lowercase rendering of its whole expression, so `(list i64)` names exactly one
// impl and can never collide with a declared name (a declared name holds no parenthesis).
func xanT9cTyKey(ty any) any {
	c := xanCanonPrimTypeExpr(ty)
	if symbolp(c) {
		return xanT9cLc(c)
	} else {
		return stringDowncase(formatSexp(c))
	}
}

// Membership of a type in a list of types, compared by canonical key so container types compare structurally.
func xanT9cTyMemP(ty any, tys any) any {
	if (tys == nil) {
		return nil
	} else if alEqual(xanT9cTyKey(ty), xanT9cTyKey(alHead(tys))) {
		return true
	} else {
		return xanT9cTyMemP(ty, alTail(tys))
	}
}

// The scalars this verifier models exactly, the base case of every modelled type. Wave-T11 adds the exact
// unbounded `int`; `num` and `f64` stay out, so an impl on either fails closed as unmodelled.
func xanT9cScalarTypeP(s any) any {
	return (alEqual(s, "i64") || alEqual(s, "int") || alEqual(s, "bool") || alEqual(s, "str"))
}

// Only types this verifier models exactly may carry a trait impl, so no obligation is discharged vacuously:
// the modelled scalars plus the declared pure struct and data types collected in `mts`.
func xanT9cModeledTypeP(ty any, mts any) any {
	return alAnd(
		xanNameSymP(ty),
		func() any {
			return func() any {
				s := xanT9cTyKey(ty)
				return alOr(xanT9cScalarTypeP(s), func() any { return alHas(mts, s) })
			}()
		},
	)
}

// A readable type expression: a plain symbol, or a proper list of such shapes and numeric lengths. Anything
// else (a sigil, a qualified name, a value) is refused so no junk can reach the receiver resolver.
func xanT9cTypeExprP(ty any) any {
	if alTruthy(xanNameSymP(ty)) {
		return ((!alTruthy(xanSymBangP(ty))) && (!alTruthy(xanHasSlashP(alStr(ty)))))
	} else if (pairp(ty) && alTruthy(xanProperListP(ty))) {
		return xanT9cTypeExprsP(ty)
	} else {
		return nil
	}
}

// Component check of `xan-t9c-type-expr-p`; a numeric component is the length of a `(vec T N)`.
func xanT9cTypeExprsP(xs any) any {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else if numberp(alHead(xs)) {
		return xanT9cTypeExprsP(alTail(xs))
	} else if (!alTruthy(xanT9cTypeExprP(alHead(xs)))) {
		return nil
	} else {
		return xanT9cTypeExprsP(alTail(xs))
	}
}

// Canonical head of a container type expression, or the empty string for anything else.
func xanT9cTyHead(ty any) any {
	if (pairp(ty) && alTruthy(xanProperListP(ty)) && symbolp(alHead(ty)) && (!(alHead(ty) == nil))) {
		return xanT9cLc(alHead(ty))
	} else {
		return ""
	}
}

// Type `car` reads: the element of a `(list T)` or `(pvec T)`, or the left component of a `(pair A B)`.
// This mirrors the compiler's own `xa-tr-elem-ty`, so the verifier types the receiver it will lower.
func xanT9cCarTy(ty any) any {
	h := xanT9cTyHead(ty)
	n := xanProperListLen(ty)
	if ((n == 2) && (alEqual(h, "list") || alEqual(h, "pvec"))) {
		return nth(1, ty)
	} else if ((n == 3) && alEqual(h, "pair")) {
		return nth(1, ty)
	} else {
		return nil
	}
}

// Type `cdr` returns: a list spine keeps its own type, a `(pair A B)` yields its right component.
func xanT9cCdrTy(ty any) any {
	h := xanT9cTyHead(ty)
	n := xanProperListLen(ty)
	if ((n == 2) && alEqual(h, "list")) {
		return ty
	} else if ((n == 3) && alEqual(h, "pair")) {
		return nth(2, ty)
	} else {
		return nil
	}
}

// Element type `at`/`vec-ref` reads from a `(vec T)`, a length-indexed `(vec T N)`, or a `(pvec T)`.
func xanT9cVecElemTy(ty any) any {
	h := xanT9cTyHead(ty)
	n := xanProperListLen(ty)
	if ((n == 2) && (alEqual(h, "vec") || alEqual(h, "pvec"))) {
		return nth(1, ty)
	} else if ((n == 3) && alEqual(h, "vec") && numberp(nth(2, ty))) {
		return nth(1, ty)
	} else {
		return nil
	}
}

// A type the receiver environment may carry: a modelled type, or a container of modelled types whose
// elements `car`, `cdr`, `at` and `vec-ref` can be read back at a known type.
func xanT9cEnvTypeP(ty any, mts any) any {
	if alTruthy(xanT9cModeledTypeP(ty, mts)) {
		return true
	} else if (!pairp(ty)) {
		return nil
	} else {
		h := xanT9cTyHead(ty)
		n := xanProperListLen(ty)
		if ((n == 2) && (alEqual(h, "list") || alEqual(h, "vec") || alEqual(h, "pvec"))) {
			return xanT9cEnvTypeP(nth(1, ty), mts)
		} else if ((n == 3) && alEqual(h, "vec") && numberp(nth(2, ty))) {
			return xanT9cEnvTypeP(nth(1, ty), mts)
		} else if ((n == 3) && alEqual(h, "pair")) {
			return alAnd(xanT9cEnvTypeP(nth(1, ty), mts), func() any { return xanT9cEnvTypeP(nth(2, ty), mts) })
		} else {
			return nil
		}
	}
}

// Field types one struct declaration declares, paired with a readability flag: a field spec that is not a
// `(name type ...)` pair leaves the whole declaration unmodelled rather than modelled with a guessed field.
func xanT9cMtsSfields(fs any, acc any) any {
	if (fs == nil) {
		return alCons(true, reverse(acc))
	} else if (!(pairp(fs) &&
		pairp(alHead(fs)) &&
		alTruthy(xanProperListP(alHead(fs))) &&
		(xanProperListLen(alHead(fs)) >= 2) &&
		symbolp(alHead(alHead(fs))) &&
		(!(alHead(alHead(fs)) == nil)))) {
		return alCons(nil, nil)
	} else {
		return xanT9cMtsSfields(alTail(fs), alCons(nth(1, alHead(fs)), acc))
	}
}

// Field types of every variant of one data declaration, with the same readability flag.
func xanT9cMtsDfields(vars any, acc any) any {
	if (vars == nil) {
		return alCons(true, acc)
	} else if alTruthy(xanNameSymP(alHead(vars))) {
		return xanT9cMtsDfields(alTail(vars), acc)
	} else if (pairp(alHead(vars)) &&
		alTruthy(xanProperListP(alHead(vars))) &&
		symbolp(alHead(alHead(vars))) &&
		(!(alHead(alHead(vars)) == nil))) {
		r := xanT9cMtsSfields(alTail(alHead(vars)), nil)
		if (alHead(r) == nil) {
			return alCons(nil, nil)
		} else {
			return xanT9cMtsDfields(alTail(vars), xanAppendFast(acc, alTail(r)))
		}
	} else {
		return alCons(nil, nil)
	}
}

// Candidate declared types with their field types. A parameterized header or an unreadable field shape is
// left out of the candidate set, so such a type is never modelled and every impl on it fails closed.
func xanT9cMtsCands(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		return xanT9cMtsCands(
			alTail(forms),
			func() any {
				if (!(pairp(f) &&
					alTruthy(xanProperListP(f)) &&
					symbolp(alHead(f)) &&
					pairp(alTail(f)) &&
					alTruthy(xanNameSymP(alHead(alTail(f)))))) {
					return acc
				} else {
					hd := alHead(f)
					nm := alHead(alTail(f))
					if (alEq(hd, alSym("struct")) || alEq(hd, alSym("defstruct"))) {
						r := xanT9cMtsSfields(alTail(alTail(f)), nil)
						if alTruthy(alHead(r)) {
							return alPut(acc, xanT9cLc(nm), alTail(r))
						} else {
							return acc
						}
					} else if alEq(hd, alSym("data")) {
						r := xanT9cMtsDfields(alTail(alTail(f)), nil)
						if alTruthy(alHead(r)) {
							return alPut(acc, xanT9cLc(nm), alTail(r))
						} else {
							return acc
						}
					} else {
						return acc
					}
				}
			}(),
		)
	}
}

// Seed the fixpoint with every candidate, which the removal rounds then narrow.
func xanT9cMtsSeed(keys any, acc any) any {
	if (keys == nil) {
		return acc
	} else {
		return xanT9cMtsSeed(alTail(keys), alPut(acc, alHead(keys), true))
	}
}

// True when every field type of one candidate is a modelled scalar or a type still in the candidate set.
func xanT9cMtsFieldsOkP(tys any, cur any) any {
	if (tys == nil) {
		return true
	} else if (!(alTruthy(xanNameSymP(alHead(tys))) &&
		alTruthy(func() any {
			s := xanT9cLc(alHead(tys))
			return alOr(xanT9cScalarTypeP(s), func() any { return alHas(cur, s) })
		}()))) {
		return nil
	} else {
		return xanT9cMtsFieldsOkP(alTail(tys), cur)
	}
}

// One removal round over the surviving set, dropping every type that declares an unmodelled field type.
func xanT9cMtsRound(keys any, cands any, cur any, acc any) any {
	if (keys == nil) {
		return acc
	} else {
		return xanT9cMtsRound(
			alTail(keys),
			cands,
			cur,
			func() any { if alTruthy(xanT9cMtsFieldsOkP(alMapGetOr(cands, alHead(keys), nil), cur)) { return alPut(acc, alHead(keys), true) }; return acc }(),
		)
	}
}

// Greatest fixpoint of the removal round: a declared type survives only when every field type is modelled,
// so one unmodelled field (f64, pid, future, a container, an unknown name) removes its owner and every
// type that reaches it, while mutually recursive declarations of modelled fields stay modelled.
func xanT9cMtsFix(cands any, cur any, fuel any) any {
	nxt := xanT9cMtsRound(mapKeys(cur), cands, cur, map[any]any{})
	if ((alLen(nxt) == alLen(cur)) || (fuel <= 0)) {
		return nxt
	} else {
		return xanT9cMtsFix(cands, nxt, alWrap((fuel - 1)))
	}
}

// Adds the Wave-T21 newtypes over a modelled scalar (`xan-t21a-nominal-scalars`) as field-free candidates, so
// `(impl (Trait UserId) ...)`, a struct field of such a type and the `dyn` ADT a `(pack-dyn Trait (make-port p))`
// generates all resolve on the newtype's own nominal key.
func xanT9cMtsAddNominal(ks any, cands any) any {
	if (ks == nil) {
		return cands
	} else {
		return xanT9cMtsAddNominal(alTail(ks), alPut(cands, alHead(ks), nil))
	}
}

// Declared struct and data types (plus the nominal newtypes `nts`) this verifier models exactly, keyed by name.
func xanT9cMts(forms any, nts any) any {
	cands := xanT9cMtsAddNominal(mapKeys(nts), xanT9cMtsCands(forms, map[any]any{}))
	ks := mapKeys(cands)
	return xanT9cMtsFix(cands, xanT9cMtsSeed(ks, map[any]any{}), xanProperListLen(ks))
}

// Result types of the accessors and functional updaters one struct declaration generates.
func xanT9cSopFields(nstr any, nm any, fs any, acc any) any {
	if (fs == nil) {
		return acc
	} else {
		fnm := xanT9cLc(alHead(alHead(fs)))
		fty := nth(1, alHead(fs))
		return xanT9cSopFields(
			nstr,
			nm,
			alTail(fs),
			alPut(func() any { if alTruthy(xanT9cTypeExprP(fty)) { return alPut(acc, alCat(nstr, "-", fnm), fty) }; return acc }(), alCat(nstr, "-with-", fnm), nm),
		)
	}
}

// Result types of every operation one struct declaration generates, so a trait call on a field read or on a
// freshly constructed record resolves at the type the compiler gives it.
func xanT9cSopStruct(nm any, fs any, acc any) any {
	nstr := xanT9cLc(nm)
	return xanT9cSopFields(
		nstr,
		nm,
		fs,
		xanT9cPutSymKeys(xanStructMakeSyms(nm), nm, alPut(acc, alCat(nstr, "-p"), alSym("bool"))),
	)
}

// Result types of the constructor, predicate and accessors of one data variant.
func xanT9cSopVar(dnm any, v any, acc any) any {
	if alTruthy(xanNameSymP(v)) {
		return alPut(alPut(acc, xanT9cLc(v), dnm), alCat(xanT9cLc(v), "-p"), alSym("bool"))
	} else {
		vstr := xanT9cLc(alHead(v))
		return xanT9cSopVfields(
			vstr,
			alTail(v),
			alPut(alPut(acc, vstr, dnm), alCat(vstr, "-p"), alSym("bool")),
		)
	}
}

// Accessor result types of one data variant's fields.
func xanT9cSopVfields(vstr any, fs any, acc any) any {
	if (fs == nil) {
		return acc
	} else {
		fnm := xanT9cLc(alHead(alHead(fs)))
		fty := nth(1, alHead(fs))
		return xanT9cSopVfields(
			vstr,
			alTail(fs),
			func() any { if alTruthy(xanT9cTypeExprP(fty)) { return alPut(acc, alCat(vstr, "-", fnm), fty) }; return acc }(),
		)
	}
}

// Result types of every operation one data declaration generates, variant by variant.
func xanT9cSopData(nm any, vars any, acc any) any {
	if (vars == nil) {
		return acc
	} else {
		return xanT9cSopData(nm, alTail(vars), xanT9cSopVar(nm, alHead(vars), acc))
	}
}

// Index the operations every readable struct and data declaration generates with their result types.
func xanT9cSops(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		return xanT9cSops(
			alTail(forms),
			func() any {
				if (!(pairp(f) &&
					alTruthy(xanProperListP(f)) &&
					symbolp(alHead(f)) &&
					pairp(alTail(f)) &&
					alTruthy(xanNameSymP(alHead(alTail(f)))))) {
					return acc
				} else {
					hd := alHead(f)
					nm := alHead(alTail(f))
					if (alEq(hd, alSym("struct")) || alEq(hd, alSym("defstruct"))) {
						r := xanT9cMtsSfields(alTail(alTail(f)), nil)
						if alTruthy(alHead(r)) {
							return xanT9cSopStruct(nm, alTail(alTail(f)), acc)
						} else {
							return acc
						}
					} else if alEq(hd, alSym("data")) {
						r := xanT9cMtsDfields(alTail(alTail(f)), nil)
						if alTruthy(alHead(r)) {
							return xanT9cSopData(nm, alTail(alTail(f)), alPut(acc, alCat(xanT9cLc(nm), "-p"), alSym("bool")))
						} else {
							return acc
						}
					} else {
						return acc
					}
				}
			}(),
		)
	}
}

// Lowercase hex digit of one nibble, the alphabet of the `z<hh>` escape of the shared naming contract.
func xanT9cHex(v any) any {
	return alSub("0123456789abcdef", v, alWrap((v + 1)))
}

// Z-encodes one lowercased name component exactly as the compiler's `xa-tr-zenc` does: `[a-y0-9]` is kept, `z`
// doubles and every other byte becomes `z<hh>`, so components never contain `_` and the names are injective.
func xanT9cZencLoop(s any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		c := alAt(s, i)
		return xanT9cZencLoop(
			s,
			alWrap((i + 1)),
			n,
			alCat(acc, func() any {
				if (c == 122) {
					return "zz"
				} else if (((c >= 97) && (c <= 122)) || ((c >= 48) && (c <= 57))) {
					return alSub(s, i, alWrap((i + 1)))
				} else {
					return alCat("z", xanT9cHex(alDiv(c, 16)), xanT9cHex(alMod(c, 16)))
				}
			}()),
		)
	}
}

// Z-encoded component of a generated name.
func xanT9cZenc(s any) any {
	return xanT9cZencLoop(s, 0, alLen(s), "")
}

// Index just past the last `__` of a flattened name, or 0 when it carries none. Module flattening joins a
// module name to a member name with exactly that separator.
func xanT9cLastUu(s any, i any, last any) any {
	if (alWrap((i + 1)) >= alLen(s)) {
		return last
	} else if ((alAt(s, i) == 95) && (alAt(s, alWrap((i + 1))) == 95)) {
		return xanT9cLastUu(s, alWrap((i + 2)), alWrap((i + 2)))
	} else {
		return xanT9cLastUu(s, alWrap((i + 1)), last)
	}
}

// Method component of a lowered impl name: the method's own base name, with its trait's module prefix
// stripped. The trait component already carries that prefix, so stripping it keeps the generated name both
// injective and identical to the compiler's, which also names the method by its base name.
func xanT9cMethBase(trlc any, mlc any) any {
	cut := xanT9cLastUu(trlc, 0, 0)
	if ((cut > 0) && (alLen(mlc) > cut) && alTruthy(stringEqAt(mlc, 0, alSub(trlc, 0, cut)))) {
		return alSub(mlc, cut, alLen(mlc))
	} else {
		return mlc
	}
}

// Mangled name of a lowered impl method, the only entry point through which a trait call is ever verified. It is
// the compiler's own `__xat_impl_<trait>_<type>_<method>` name, so a verified model names the binary's function.
func xanT9cImplName(trlc any, tylc any, mlc any) any {
	return alSym(alCat("__xat_impl_", xanT9cZenc(trlc), "_", xanT9cZenc(tylc), "_", xanT9cZenc(xanT9cMethBase(trlc, mlc))))
}

// Suffix accumulator naming one monomorphic instance, one `_<type>` per constrained type parameter.
func xanT9cInstSfx(tys any, acc any) any {
	if (tys == nil) {
		return acc
	} else {
		return xanT9cInstSfx(alTail(tys), alCat(acc, "_", xanT9cZenc(xanT9cTyKey(alHead(tys)))))
	}
}

// Mangled name of one monomorphic instance of a constrained generic, for example max-of__xat_i64.
func xanT9cInstName(f any, tys any) any {
	return alSym(alCat(alStr(f), "__xat", xanT9cInstSfx(tys, "")))
}

// Impl table key pairing a trait with the concrete type it is implemented for.
func xanT9cImplKey(trlc any, tylc any) any {
	return alCat(trlc, "|", tylc)
}

// Impl table key of one lowered method inside a (trait, type) impl block.
func xanT9cMethKey(trlc any, tylc any, mlc any) any {
	return alCat(trlc, "|", tylc, "|", mlc)
}

// Declared traits, keyed by canonical trait name.
func xanT9cGtTraits(gt any) any {
	return alAt(gt, 0)
}

// Owning trait of every globally unique trait method name.
func xanT9cGtMmap(gt any) any {
	return alAt(gt, 1)
}

// Set of (trait, type) pairs that have an impl block.
func xanT9cGtImplset(gt any) any {
	return alAt(gt, 2)
}

// Lowered record of every impl method, keyed by trait, type, and method.
func xanT9cGtImplmeth(gt any) any {
	return alAt(gt, 3)
}

// Constrained generic records, keyed by canonical function name.
func xanT9cGtGmap(gt any) any {
	return alAt(gt, 5)
}

// Declared return types of every callable name, used to infer trait receivers through calls.
func xanT9cGtRmap(gt any) any {
	return alAt(gt, 6)
}

// Concrete type tuples each constrained generic is monomorphized at.
func xanT9cGtImap(gt any) any {
	return alAt(gt, 7)
}

// Declared struct and data types this verifier models exactly, the types an impl may be written for.
func xanT9cGtMts(gt any) any {
	return alAt(gt, 8)
}

// Signatures of the program's plain parametric defs, so a call through one still types its result.
func xanT9cGtSmap(gt any) any {
	return alAt(gt, 9)
}

// Name of a plain or parameterized def header without validating it, for error context and collision checks.
func xanT9cHdrName(hdr any) any {
	if symbolp(hdr) {
		return hdr
	} else if (pairp(hdr) && symbolp(alHead(hdr))) {
		return alHead(hdr)
	} else {
		return nil
	}
}

// Scan a def header's parameter list for a `(tyvar Trait ...)` constraint list that marks the header as constrained.
func xanT9cAnyConstraintP(ps any) any {
	if (ps == nil) {
		return nil
	} else if (pairp(alHead(ps)) &&
		alTruthy(xanProperListP(alHead(ps))) &&
		(xanProperListLen(alHead(ps)) >= 2)) {
		return true
	} else {
		return xanT9cAnyConstraintP(alTail(ps))
	}
}

// A def header is a constrained generic exactly when it binds at least one (tyvar Trait) constraint pair.
func xanT9cConstrainedHdrP(hdr any) any {
	return alAnd(
		pairp(hdr),
		func() any {
			return alAnd(
				xanProperListP(hdr),
				func() any {
					return alAnd(symbolp(alHead(hdr)), func() any { return xanT9cAnyConstraintP(alTail(hdr)) })
				},
			)
		},
	)
}

// True when a program uses any Wave-T9C form, so programs without traits take the untouched fast path.
func xanT9cPresentP(forms any) any {
	if (forms == nil) {
		return nil
	} else if (!(pairp(alHead(forms)) &&
		alTruthy(xanProperListP(alHead(forms))) &&
		symbolp(alHead(alHead(forms))))) {
		return xanT9cPresentP(alTail(forms))
	} else {
		f := alHead(forms)
		if (alEq(alHead(f), alSym("trait")) || alEq(alHead(f), alSym("impl"))) {
			return true
		} else if (alTruthy(xanDefHeadP(alHead(f))) &&
			pairp(alTail(f)) &&
			alTruthy(xanT9cConstrainedHdrP(alHead(alTail(f))))) {
			return true
		} else {
			return xanT9cPresentP(alTail(forms))
		}
	}
}

// Push a vector literal's elements onto a traversal stack so the reserved-name scan sees vector contents too.
func xanT9cPushVec(v any, i any, acc any) any {
	if (i < 0) {
		return acc
	} else {
		return xanT9cPushVec(v, alWrap((i - 1)), alCons(alAt(v, i), acc))
	}
}

// Find any source symbol inside the reserved __xat_ namespace, which would let a program forge a lowered name.
func xanT9cScanReserved(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		if pairp(e) {
			return xanT9cScanReserved(alCons(alHead(e), alCons(alTail(e), alTail(stk))))
		} else if vecp(e) {
			return xanT9cScanReserved(xanT9cPushVec(e, alWrap((alLen(e) - 1)), alTail(stk)))
		} else if (symbolp(e) && (!(e == nil)) && alTruthy(xanStrContainsP(xanT9cLc(e), "__xat_"))) {
			return alStr(e)
		} else {
			return xanT9cScanReserved(alTail(stk))
		}
	}
}

// True when a lowercased name holds at least one ASCII letter, so a punctuation operator never passes.
func xanT9cHasLetterP(s any, i any) any {
	if (i >= alLen(s)) {
		return nil
	} else if ((alAt(s, i) >= 97) && (alAt(s, i) <= 122)) {
		return true
	} else {
		return xanT9cHasLetterP(s, alWrap((i + 1)))
	}
}

// Reader sugar, compiler special forms, declaration keywords, and standard macro heads: syntax the verifier
// either models itself or refuses as unknown. Capturing one would turn a guard into an impl of the author's
// choosing, so none of them may name a trait method or a constrained generic.
func xanT9cSyntaxNameP(s any) any {
	return (alEqual(s, "when") ||
		alEqual(s, "unless") ||
		alEqual(s, "assert") ||
		alEqual(s, "defmacro") ||
		alEqual(s, "quasiquote") ||
		alEqual(s, "unquote") ||
		alEqual(s, "unquote-splicing") ||
		alEqual(s, "setq") ||
		alEqual(s, "defvar") ||
		alEqual(s, "while") ||
		alEqual(s, "loop") ||
		alEqual(s, "dotimes") ||
		alEqual(s, "catch-return") ||
		alEqual(s, "return-val") ||
		alEqual(s, "future") ||
		alEqual(s, "recv-match") ||
		alEqual(s, "try") ||
		alEqual(s, "xa-try") ||
		alEqual(s, "throw") ||
		alEqual(s, "newtype") ||
		alEqual(s, "uniq") ||
		alEqual(s, "if-let") ||
		alEqual(s, "when-let") ||
		alEqual(s, "and-let*") ||
		alEqual(s, "cond-let") ||
		alEqual(s, "let-ok") ||
		alEqual(s, "let-result") ||
		alEqual(s, "let-some") ||
		alEqual(s, "doto") ||
		alEqual(s, "do-with") ||
		alEqual(s, "as->") ||
		alEqual(s, "some->") ||
		alEqual(s, "cond->") ||
		alEqual(s, "->") ||
		alEqual(s, "->>") ||
		alEqual(s, "extern-c") ||
		alEqual(s, "export-c") ||
		alEqual(s, "law") ||
		alEqual(s, "bidi-law") ||
		alEqual(s, "verify-theorem") ||
		alEqual(s, "with-arena") ||
		alEqual(s, "par-let"))
}

// A trait method or constrained generic may never take the name of a builtin, special form, declaration
// keyword, contract clause, or standard macro: the rewriter resolves calls by head name, so such a name
// would silently redirect ordinary calls (contracts included) to an impl and model a program the compiler
// never produces. Operator-shaped and reserved-prefix names are refused structurally, not by enumeration.
func xanT9cReservedNameP(nm any) any {
	return alOr(
		xanReservedOpP(nm),
		func() any {
			return func() any {
				s := xanT9cLc(nm)
				return alOr(
					alEqual(s, "type"),
					func() any {
						return alOr(
							alEqual(s, "trait"),
							func() any {
								return alOr(
									alEqual(s, "impl"),
									func() any {
										return alOr(
											alEqual(s, "result"),
											func() any {
												return alOr(
													alEqual(s, "->"),
													func() any {
														return alOr(
															alEqual(s, "&rest"),
															func() any {
																return alOr(
																	alEqual(s, "_"),
																	func() any {
																		return alOr(
																			alEqual(s, "t"),
																			func() any {
																				return alOr(
																					alEqual(s, "nil"),
																					func() any {
																						return alOr(
																							xanBuiltinTypeNameP(s),
																							func() any {
																								return alOr(
																									xanT9cSyntaxNameP(s),
																									func() any {
																										return alOr(stringEqAt(s, 0, "__"), func() any { return (!(alTruthy(xanT9cHasLetterP(s, 0)))) })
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
			}()
		},
	)
}

// True for an inline refinement type spelling `(T (>= result 0))`: a named base type followed by a
// refinement predicate, read exactly as the compiler's return splitter reads it so a container type
// such as `(list (list i64))` is never mistaken for one.
func xanT9cRefinedTyP(ty any) bool {
	return (pairp(ty) &&
		alTruthy(xanProperListP(ty)) &&
		(xanProperListLen(ty) == 2) &&
		alTruthy(xanNameSymP(alHead(ty))) &&
		alTruthy(xanCcRetPredHeadP(alHead(alTail(ty)))))
}

// Base type of a possibly inline-refined spelling: the refinement rides into the lowered function,
// while every trait/impl signature comparison looks at the base type alone.
func xanT9cTyBase(ty any) any {
	if alTruthy(xanT9cRefinedTyP(ty)) {
		return alHead(ty)
	} else {
		return ty
	}
}

// A trait method parameter or return type is either the trait's own type variable or a modelled type.
func xanT9cMtypeOkP(ty any, tvlc any, mts any) any {
	b := xanT9cTyBase(ty)
	return alOr(
		alAnd(xanNameSymP(b), func() any { return alEqual(xanT9cLc(b), tvlc) }),
		func() any {
			return xanT9cModeledTypeP(b, mts)
		},
	)
}

// Validate a trait method's typed parameter list: unique names, no sigils, and only modelled or self types.
func xanT9cParseMparams(ps any, tvlc any, seen any, acc any, ctx any, mts any) any {
	if (ps == nil) {
		return alCons(true, reverse(acc))
	} else if (!pairp(ps)) {
		return xanErrCat("Malformed parameter list in ", ctx)
	} else {
		p := alHead(ps)
		if (!(pairp(p) &&
			alTruthy(xanProperListP(p)) &&
			(xanProperListLen(p) == 2) &&
			alTruthy(xanNameSymP(alHead(p))) &&
			(!alTruthy(xanSymBangP(alHead(p)))))) {
			return xanErrCat("Every parameter must be a typed (name type) pair in ", ctx)
		} else if alHas(seen, xanT9cLc(alHead(p))) {
			return xanErrCat("Duplicate parameter in ", ctx)
		} else if alEqual(xanT9cLc(alHead(p)), "result") {
			return xanErrCat(
				"A trait method may not name a parameter result (result names the return value in contracts) in ",
				ctx,
			)
		} else if (!(alTruthy(xanT9cMtypeOkP(nth(1, p), tvlc, mts)))) {
			return xanErrCat("Unmodelled trait method parameter type in ", ctx)
		} else {
			return xanT9cParseMparams(
				alTail(ps),
				tvlc,
				alPut(seen, xanT9cLc(alHead(p)), true),
				alCons(p, acc),
				ctx,
				mts,
			)
		}
	}
}

// Collect the requires/ensures clauses of a trait method, refusing bodies and any capability annotation.
func xanT9cParseContracts(tail any, acc any, ctx any) any {
	if (tail == nil) {
		return alCons(true, reverse(acc))
	} else {
		c := alHead(tail)
		if alTruthy(xanCapFormP(c)) {
			return xanErrCat("Impure trait method: capability annotations are not allowed in ", ctx)
		} else if (pairp(c) &&
			alTruthy(xanProperListP(c)) &&
			symbolp(alHead(c)) &&
			(alEq(alHead(c), alSym("requires")) || alEq(alHead(c), alSym("ensures")))) {
			return xanT9cParseContracts(alTail(tail), alCons(c, acc), ctx)
		} else {
			return xanErrCat("Only requires/ensures clauses may follow the return type in ", ctx)
		}
	}
}

// Supertraits a trait declares, canonical and in declaration order.
func xanT9cTrecSupers(trec any) any {
	if (alLen(trec) >= 4) {
		return alAt(trec, 3)
	} else {
		return nil
	}
}

// Default body of a trait method, or nil for a bodyless declaration an impl must supply.
func xanT9cMrecDefault(mrec any) any {
	if (alLen(mrec) >= 5) {
		return alAt(mrec, 4)
	} else {
		return nil
	}
}

// Validate one bodyless trait method spec and return its (vec name params ret contracts nil) record.
func xanT9cParseMethod(spec any, tvlc any, tname any, mts any) any {
	ctx := alCat("trait method in trait ", alStr(tname))
	if (!(pairp(spec) && alTruthy(xanProperListP(spec)) && (xanProperListLen(spec) >= 4))) {
		return xanErrCat("Malformed ", ctx)
	} else if (!(alTruthy(xanNameSymP(alHead(spec))) &&
		(!alTruthy(xanSymBangP(alHead(spec)))) &&
		(!alTruthy(xanHasSlashP(alStr(alHead(spec))))))) {
		return xanErrCat("Invalid method name in ", ctx)
	} else if alTruthy(xanT9cReservedNameP(alHead(spec))) {
		return xanErrCat("A trait method may not redefine a builtin or special name: ", alStr(alHead(spec)))
	} else if (!(alTruthy(xanProperListP(nth(1, spec))))) {
		return xanErrCat("Malformed parameter list in ", alCat(ctx, alCat(": ", alStr(alHead(spec)))))
	} else if (nth(1, spec) == nil) {
		return xanErrCat(
			"A trait method needs a receiver parameter in ",
			alCat(ctx, alCat(": ", alStr(alHead(spec)))),
		)
	} else if (!(alTruthy(xanArrowSymP(nth(2, spec))))) {
		return xanErrCat("Missing -> return type in ", alCat(ctx, alCat(": ", alStr(alHead(spec)))))
	} else if (!(alTruthy(xanT9cMtypeOkP(nth(3, spec), tvlc, mts)))) {
		return xanErrCat(
			"Unmodelled trait method return type in ",
			alCat(ctx, alCat(": ", alStr(alHead(spec)))),
		)
	} else {
		mctx := alCat(ctx, alCat(": ", alStr(alHead(spec))))
		return xanLetOk(
			(pv(xanT9cParseMparams(nth(1, spec), tvlc, map[any]any{}, nil, mctx, mts)))(cs(xanT9cParseContracts(alTail(alTail(alTail(alTail(spec)))), nil, mctx))),
			func() any { if (!(alEqual(xanT9cLc(nth(1, alHead(pv))), tvlc))) { return xanErrCat("A trait method must take the trait type as its first parameter in ", mctx) }; return alCons(true, []any{alHead(spec), pv, nth(3, spec), cs, nil}) }(),
		)
	}
}

// Validate one Wave-T11 default trait method `(def m ((x a) ...) -> R contract... body...)`. Its signature is
// checked exactly as a bodyless spec; the body is kept so every impl that omits the method inherits it and
// proves the trait's contracts at its own concrete type.
func xanT9cParseDefaultMethod(d any, tvlc any, tname any, mts any) any {
	ctx := alCat("default method in trait ", alStr(tname))
	if (!(alTruthy(xanProperListP(d)) && (xanProperListLen(d) >= 5))) {
		return xanErrCat("Malformed ", ctx)
	} else {
		return xanLetOk(
			(mr(xanT9cParseMethodSig(alTail(d), tvlc, tname, mts, ctx)))(
				sp(
					xanT9cSplitImplTail(
						alTail(alTail(alTail(alTail(alTail(d))))),
						nil,
						alCat(ctx, alCat(": ", alStr(alHead(alTail(d))))),
					),
				),
			),
			alCons(true, []any{alAt(mr, 0), alAt(mr, 1), alAt(mr, 2), alHead(sp), alTail(sp)}),
		)
	}
}

// Shared signature check of a trait method, over the `(name params -> ret ...)` tail both the bodyless and
// the default spellings share. It returns the record without contracts or body, which each caller fills in.
func xanT9cParseMethodSig(spec any, tvlc any, tname any, mts any, ctx any) any {
	if (!(pairp(spec) && alTruthy(xanProperListP(spec)) && (xanProperListLen(spec) >= 4))) {
		return xanErrCat("Malformed ", ctx)
	} else if (!(symbolp(alHead(spec)) &&
		(!(alHead(spec) == nil)) &&
		(!(alEq(alHead(spec), true))) &&
		(!alTruthy(xanSymBangP(alHead(spec)))) &&
		(!alTruthy(xanHasSlashP(alStr(alHead(spec))))))) {
		return xanErrCat("Invalid method name in ", ctx)
	} else if alTruthy(xanT9cReservedNameP(alHead(spec))) {
		return xanErrCat("A trait method may not redefine a builtin or special name: ", alStr(alHead(spec)))
	} else if (!(alTruthy(xanProperListP(nth(1, spec))))) {
		return xanErrCat("Malformed parameter list in ", alCat(ctx, alCat(": ", alStr(alHead(spec)))))
	} else if (nth(1, spec) == nil) {
		return xanErrCat(
			"A trait method needs a receiver parameter in ",
			alCat(ctx, alCat(": ", alStr(alHead(spec)))),
		)
	} else if (!(alTruthy(xanArrowSymP(nth(2, spec))))) {
		return xanErrCat("Missing -> return type in ", alCat(ctx, alCat(": ", alStr(alHead(spec)))))
	} else if (!(alTruthy(xanT9cMtypeOkP(nth(3, spec), tvlc, mts)))) {
		return xanErrCat(
			"Unmodelled trait method return type in ",
			alCat(ctx, alCat(": ", alStr(alHead(spec)))),
		)
	} else {
		mctx := alCat(ctx, alCat(": ", alStr(alHead(spec))))
		return xanLetOk(
			(pv(xanT9cParseMparams(nth(1, spec), tvlc, map[any]any{}, nil, mctx, mts)))(),
			func() any { if (!(alEqual(xanT9cLc(nth(1, alHead(pv))), tvlc))) { return xanErrCat("A trait method must take the trait type as its first parameter in ", mctx) }; return alCons(true, []any{alHead(spec), pv, nth(3, spec)}) }(),
		)
	}
}

// Dispatch one trait member to the bodyless or the default-method parser.
func xanT9cParseTraitItem(spec any, tvlc any, tname any, mts any) any {
	if (pairp(spec) &&
		alTruthy(xanProperListP(spec)) &&
		symbolp(alHead(spec)) &&
		alTruthy(xanDefHeadP(alHead(spec)))) {
		return xanT9cParseDefaultMethod(spec, tvlc, tname, mts)
	} else {
		return xanT9cParseMethod(spec, tvlc, tname, mts)
	}
}

// Validate every method spec of a trait, refusing duplicate method names inside the declaration.
func xanT9cParseMethods(ms any, tvlc any, tname any, seen any, acc any, mts any) any {
	if (ms == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xanLetOk(
			(m(xanT9cParseTraitItem(alHead(ms), tvlc, tname, mts)))(),
			func() any {
				if alHas(seen, xanT9cLc(alAt(m, 0))) {
					return xanErrCat(
						"Duplicate trait method ",
						alCat(alStr(alAt(m, 0)), alCat(" in trait ", alStr(tname))),
					)
				} else {
					return xanT9cParseMethods(
						alTail(ms),
						tvlc,
						tname,
						alPut(seen, xanT9cLc(alAt(m, 0)), true),
						alCons(m, acc),
						mts,
					)
				}
			}(),
		)
	}
}

// Register a trait's methods as globally unique call names so every trait call has exactly one owning trait.
func xanT9cRegMethods(ms any, trlc any, mmap any) any {
	if (ms == nil) {
		return alCons(true, mmap)
	} else {
		mlc := xanT9cLc(alAt(alHead(ms), 0))
		if alHas(mmap, mlc) {
			return xanErrCat("Trait method name is not unique across traits: ", mlc)
		} else {
			return xanT9cRegMethods(alTail(ms), trlc, alPut(mmap, mlc, trlc))
		}
	}
}

// Validate one `:super` entry `(Eq a)`: the supertrait must already be declared and must be applied to the
// declaring trait's own type variable, which keeps a supertrait graph acyclic by construction (a trait can
// only name traits declared before it).
func xanT9cParseSuper(e any, traits any, tvlc any, tname any) any {
	if (!(pairp(e) &&
		alTruthy(xanProperListP(e)) &&
		(xanProperListLen(e) == 2) &&
		symbolp(alHead(e)) &&
		symbolp(nth(1, e)))) {
		return xanErrCat("Malformed :super entry in trait ", alStr(tname))
	} else if (!(alHas(traits, xanT9cLc(alHead(e))))) {
		return xanErrCat("Undeclared supertrait in trait ", alCat(alStr(tname), alCat(": ", alStr(alHead(e)))))
	} else if alEqual(xanT9cLc(alHead(e)), xanT9cLc(tname)) {
		return xanErrCat("A trait may not be its own supertrait: ", alStr(tname))
	} else if (!(alEqual(xanT9cLc(nth(1, e)), tvlc))) {
		return xanErrCat("A supertrait must be applied to the trait's own type parameter in ", alStr(tname))
	} else {
		return alCons(true, xanT9cLc(alHead(e)))
	}
}

// Collect every `:super` entry of one trait, refusing duplicates.
func xanT9cParseSupersLoop(es any, traits any, tvlc any, tname any, seen any, acc any) any {
	if (es == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xanLetOk(
			(sl(xanT9cParseSuper(alHead(es), traits, tvlc, tname)))(),
			func() any { if alHas(seen, sl) { return xanErrCat("Duplicate supertrait in trait ", alCat(alStr(tname), alCat(": ", sl))) }; return xanT9cParseSupersLoop(alTail(es), traits, tvlc, tname, alPut(seen, sl, true), alCons(sl, acc)) }(),
		)
	}
}

// Read a `:super` option in either the single `(Eq a)` or the grouped `((Eq a) (Show a))` spelling.
func xanT9cParseSupers(sv any, traits any, tvlc any, tname any) any {
	if (!(pairp(sv) && alTruthy(xanProperListP(sv)))) {
		return xanErrCat("Malformed :super option in trait ", alStr(tname))
	} else if symbolp(alHead(sv)) {
		return xanT9cParseSupersLoop([]any{sv}, traits, tvlc, tname, map[any]any{}, nil)
	} else {
		return xanT9cParseSupersLoop(sv, traits, tvlc, tname, map[any]any{}, nil)
	}
}

// Add one trait and all of its supertraits to a bound set, bounded by `fuel` so no table can loop the walk.
func xanT9cSuperAdd(trlc any, traits any, acc any, fuel any) any {
	if (fuel <= 0) {
		return acc
	} else if alTruthy(xanTypeMemberP(trlc, acc)) {
		return acc
	} else if (!(alHas(traits, trlc))) {
		return alCons(trlc, acc)
	} else {
		return xanT9cSuperList(
			xanT9cTrecSupers(alGet(traits, trlc)),
			traits,
			alCons(trlc, acc),
			alWrap((fuel - 1)),
		)
	}
}

// Walk a list of supertraits during the closure.
func xanT9cSuperList(trlcs any, traits any, acc any, fuel any) any {
	if (trlcs == nil) {
		return acc
	} else {
		return xanT9cSuperList(alTail(trlcs), traits, xanT9cSuperAdd(alHead(trlcs), traits, acc, fuel), fuel)
	}
}

// Transitive supertrait closure of a bound list: a bound on `Ord` grants every trait `Ord` declares as a
// supertrait, so a supertrait method call inside a constrained generic is justified by the bound written.
func xanT9cSuperClosure(trlcs any, traits any) any {
	return reverse(xanT9cSuperList(trlcs, traits, nil, 64))
}

// Every concrete type carrying an impl of `trlc` must also carry one of each supertrait, so a trait call the
// supertrait bound justifies always has a lowered target.
func xanT9cCheckSuperTypes(tys any, sups any, trlc any, implset any) any {
	if (tys == nil) {
		return alCons(true, nil)
	} else if (!(alTruthy(xanT9cHasAllImpls(sups, xanT9cTyKey(alHead(tys)), implset)))) {
		return xanErrCat(
			"Missing supertrait impl for ",
			alCat(trlc, alCat(" at type ", xanT9cTyKey(alHead(tys)))),
		)
	} else {
		return xanT9cCheckSuperTypes(alTail(tys), sups, trlc, implset)
	}
}

// Check the supertrait obligation of every declared trait against the program's impl set.
func xanT9cCheckSuperImpls(trkeys any, traits any, impltypes any, implset any) any {
	if (trkeys == nil) {
		return alCons(true, nil)
	} else {
		sups := xanT9cTrecSupers(alGet(traits, alHead(trkeys)))
		if (sups == nil) {
			return xanT9cCheckSuperImpls(alTail(trkeys), traits, impltypes, implset)
		} else {
			return xanLetOk(
				(_c(xanT9cCheckSuperTypes(alMapGetOr(impltypes, alHead(trkeys), nil), sups, alHead(trkeys), implset)))(),
				xanT9cCheckSuperImpls(alTail(trkeys), traits, impltypes, implset),
			)
		}
	}
}

// Validate a (trait (Name a) [:super ...] method ...) declaration and register its globally unique method names.
func xanT9cAddTrait(f any, traits any, mmap any, mts any) any {
	hdr := func() any { if pairp(alTail(f)) { return alHead(alTail(f)) }; return nil }()
	rest := func() any { if pairp(alTail(f)) { return alTail(alTail(f)) }; return nil }()
	supP := (pairp(rest) &&
		symbolp(alHead(rest)) &&
		alEqual(xanT9cLc(alHead(rest)), ":super") &&
		pairp(alTail(rest)))
	supV := func() any { if alTruthy(supP) { return alHead(alTail(rest)) }; return nil }()
	ms := func() any { if alTruthy(supP) { return alTail(alTail(rest)) }; return rest }()
	if (!(pairp(hdr) &&
		alTruthy(xanProperListP(hdr)) &&
		(xanProperListLen(hdr) == 2) &&
		symbolp(alHead(hdr)) &&
		symbolp(nth(1, hdr)))) {
		return alCons(nil, "Invalid trait header: expected (trait (Name a) method ...)")
	} else if ((alHead(hdr) == nil) ||
		alEq(alHead(hdr), true) ||
		alTruthy(xanSymBangP(alHead(hdr))) ||
		alTruthy(xanHasSlashP(alStr(alHead(hdr)))) ||
		alTruthy(xanDeclReservedTypeNameP(xanT9cLc(alHead(hdr))))) {
		return xanErrCat("Invalid trait name: ", alStr(alHead(hdr)))
	} else if ((nth(1, hdr) == nil) ||
		alEq(nth(1, hdr), true) ||
		alTruthy(xanSymBangP(nth(1, hdr))) ||
		alTruthy(xanHasSlashP(alStr(nth(1, hdr)))) ||
		alTruthy(xanBuiltinTypeNameP(xanT9cLc(nth(1, hdr))))) {
		return xanErrCat("Invalid trait type parameter in trait ", alStr(alHead(hdr)))
	} else if alHas(traits, xanT9cLc(alHead(hdr))) {
		return xanErrCat("Duplicate trait declaration: ", alStr(alHead(hdr)))
	} else if (ms == nil) {
		return xanErrCat("Trait declares no methods: ", alStr(alHead(hdr)))
	} else {
		return xanLetOk(
			(sups(func() any { if alTruthy(supP) { return xanT9cParseSupers(supV, traits, xanT9cLc(nth(1, hdr)), alHead(hdr)) }; return alCons(true, nil) }()))(
				mr(xanT9cParseMethods(ms, xanT9cLc(nth(1, hdr)), alHead(hdr), map[any]any{}, nil, mts)),
				nm(xanT9cRegMethods(mr, xanT9cLc(alHead(hdr)), mmap)),
			),
			alCons(true, alCons(alPut(traits, xanT9cLc(alHead(hdr)), []any{alHead(hdr), nth(1, hdr), mr, sups}), nm)),
		)
	}
}

// Look up one method record of a trait by its canonical name.
func xanT9cFindMethod(ms any, mlc any) any {
	if (ms == nil) {
		return nil
	} else if alEqual(xanT9cLc(alAt(alHead(ms), 0)), mlc) {
		return alHead(ms)
	} else {
		return xanT9cFindMethod(alTail(ms), mlc)
	}
}

// Compare an impl member's typed parameters against the trait's, requiring identical names and substituted types.
func xanT9cParamsMatchP(ips any, tps any, tvlc any, tylc any) any {
	if ((ips == nil) && (tps == nil)) {
		return true
	} else if ((ips == nil) || (tps == nil)) {
		return nil
	} else if (!(pairp(alHead(ips)) &&
		alTruthy(xanProperListP(alHead(ips))) &&
		((xanProperListLen(alHead(ips)) == 2) ||
			((xanProperListLen(alHead(ips)) == 3) && alTruthy(xanCcRetPredHeadP(nth(2, alHead(ips)))))) &&
		symbolp(alHead(alHead(ips))) &&
		alTruthy(xanT9cTypeExprP(nth(1, alHead(ips)))))) {
		return nil
	} else if (!(alEqual(xanT9cLc(alHead(alHead(ips))), xanT9cLc(alHead(alHead(tps)))))) {
		return nil
	} else if (!(alEqual(xanT9cTyKey(nth(1, alHead(ips))), func() any { if alEqual(xanT9cTyKey(nth(1, alHead(tps))), tvlc) { return tylc }; return xanT9cTyKey(nth(1, alHead(tps))) }()))) {
		return nil
	} else {
		return xanT9cParamsMatchP(alTail(ips), alTail(tps), tvlc, tylc)
	}
}

// Split an impl member's tail into its contract clauses and its body, refusing capability annotations.
func xanT9cSplitImplTail(tail any, acc any, ctx any) any {
	if (tail == nil) {
		return xanErrCat("Empty impl method body in ", ctx)
	} else if alTruthy(xanCapFormP(alHead(tail))) {
		return xanErrCat("Impure trait method: capability annotations are not allowed in ", ctx)
	} else if (pairp(alHead(tail)) &&
		alTruthy(xanProperListP(alHead(tail))) &&
		symbolp(alHead(alHead(tail))) &&
		(alEq(alHead(alHead(tail)), alSym("requires")) ||
			alEq(alHead(alHead(tail)), alSym("ensures")) ||
			alEq(alHead(alHead(tail)), alSym("decreases")))) {
		return xanT9cSplitImplTail(alTail(tail), alCons(alHead(tail), acc), ctx)
	} else {
		return alCons(true, alCons(reverse(acc), tail))
	}
}

// Tests whether a parameter list binds the name `result`, which a contract reads as the return value.
func xanT9cBindsResultP(ps any) any {
	if (!pairp(ps)) {
		return nil
	} else if (pairp(alHead(ps)) &&
		symbolp(alHead(alHead(ps))) &&
		(!(alHead(alHead(ps)) == nil)) &&
		alEqual(xanT9cLc(alHead(alHead(ps))), "result")) {
		return true
	} else if (symbolp(alHead(ps)) && (!(alHead(ps) == nil)) && alEqual(xanT9cLc(alHead(ps)), "result")) {
		return true
	} else {
		return xanT9cBindsResultP(alTail(ps))
	}
}

// Validate one impl member against its trait method spec and return its lowered record.
func xanT9cParseImplDef(d any, trec any, trlc any, tylc any, tname any) any {
	ctx := alCat("impl (", alCat(alStr(tname), alCat(" ", alCat(tylc, ")"))))
	if (!(pairp(d) &&
		alTruthy(xanProperListP(d)) &&
		(xanProperListLen(d) >= 6) &&
		symbolp(alHead(d)) &&
		alEq(alHead(d), alSym("def")))) {
		return xanErrCat("Every member must be a plain typed (def ...) method in ", ctx)
	} else if (!alTruthy(xanNameSymP(alHead(alTail(d))))) {
		return xanErrCat("An impl method may not carry type parameters in ", ctx)
	} else if (xanT9cFindMethod(alAt(trec, 2), xanT9cLc(alHead(alTail(d)))) == nil) {
		return xanErrCat("Unknown trait method in ", alCat(ctx, alCat(": ", alStr(alHead(alTail(d))))))
	} else {
		mrec := xanT9cFindMethod(alAt(trec, 2), xanT9cLc(alHead(alTail(d))))
		mctx := alCat(ctx, alCat(": ", alStr(alHead(alTail(d)))))
		ps := nth(2, d)
		tvlc := xanT9cLc(alAt(trec, 1))
		if (!alTruthy(xanProperListP(ps))) {
			return xanErrCat("Malformed parameter list in ", mctx)
		} else if alTruthy(xanT9cBindsResultP(ps)) {
			return xanErrCat(
				"An impl method may not name a parameter result (result names the return value in contracts) in ",
				mctx,
			)
		} else if (!(alTruthy(xanT9cParamsMatchP(ps, alAt(mrec, 1), tvlc, tylc)))) {
			return xanErrCat("Impl method signature does not match its trait method in ", mctx)
		} else if (!(alTruthy(xanArrowSymP(nth(3, d))))) {
			return xanErrCat("Missing -> return type in ", mctx)
		} else if (!(alEqual(xanT9cTyKey(xanT9cTyBase(nth(4, d))), func() any {
			b := xanT9cTyBase(alAt(mrec, 2))
			if alEqual(xanT9cTyKey(b), tvlc) {
				return tylc
			} else {
				return xanT9cTyKey(b)
			}
		}()))) {
			return xanErrCat("Impl method return type does not match its trait method in ", mctx)
		} else {
			return xanLetOk(
				(sp(xanT9cSplitImplTail(alTail(alTail(alTail(alTail(alTail(d))))), nil, mctx)))(),
				alCons(true, []any{
					alHead(alTail(d)),
					ps,
					nth(4, d),
					xanAppendFast(alAt(mrec, 3), alHead(sp)),
					alTail(sp),
					xanT9cImplName(trlc, tylc, xanT9cLc(alHead(alTail(d)))),
				}),
			)
		}
	}
}

// Validate every member of an impl block and index the lowered records by trait, type, and method.
func xanT9cParseImplDefs(ds any, trec any, trlc any, tylc any, tname any, seen any, implmeth any) any {
	if (ds == nil) {
		return alCons(true, alCons(seen, implmeth))
	} else {
		return xanLetOk(
			(r(xanT9cParseImplDef(alHead(ds), trec, trlc, tylc, tname)))(),
			func() any {
				mlc := xanT9cLc(alAt(r, 0))
				if alHas(seen, mlc) {
					return xanErrCat("Duplicate impl method ", alCat(mlc, alCat(" for ", tylc)))
				} else {
					return xanT9cParseImplDefs(
						alTail(ds),
						trec,
						trlc,
						tylc,
						tname,
						alPut(seen, mlc, true),
						alPut(implmeth, xanT9cMethKey(trlc, tylc, mlc), r),
					)
				}
			}(),
		)
	}
}

// Verify that an impl block implements every method its trait declares, failing closed on a missing one.
// A method the trait gives a Wave-T11 default body may be omitted: the default is instantiated instead.
func xanT9cCheckComplete(ms any, seen any, trlc any, tylc any) any {
	if (ms == nil) {
		return alCons(true, nil)
	} else if (alHas(seen, xanT9cLc(alAt(alHead(ms), 0))) || (!(xanT9cMrecDefault(alHead(ms)) == nil))) {
		return xanT9cCheckComplete(alTail(ms), seen, trlc, tylc)
	} else {
		return xanErrCat(
			"Missing impl method ",
			alCat(xanT9cLc(alAt(alHead(ms), 0)), alCat(" for ", alCat(trlc, alCat(" ", tylc)))),
		)
	}
}

// Instantiate every default method an impl block omitted at that impl's concrete type, so the lowered
// function the trait call resolves to exists and carries the trait's own contracts at that type.
func xanT9cFillDefaults(ms any, seen any, trlc any, tylc any, tyexpr any, tvlc any, implmeth any, mts any) any {
	if (ms == nil) {
		return alCons(true, implmeth)
	} else {
		m := alHead(ms)
		mlc := xanT9cLc(alAt(m, 0))
		body := xanT9cMrecDefault(m)
		if (alHas(seen, mlc) || (body == nil)) {
			return xanT9cFillDefaults(alTail(ms), seen, trlc, tylc, tyexpr, tvlc, implmeth, mts)
		} else {
			tymap := alPut(map[any]any{}, tvlc, tyexpr)
			rec := []any{
				alAt(m, 0),
				xanT9cSubstParams(alAt(m, 1), tymap, nil, mts),
				xanT9cSubstTy(alAt(m, 2), tymap),
				xanT9cSubstBodyList(alAt(m, 3), tymap, nil, mts),
				xanT9cSubstBodyList(body, tymap, nil, mts),
				xanT9cImplName(trlc, tylc, mlc),
			}
			return xanT9cFillDefaults(
				alTail(ms),
				seen,
				trlc,
				tylc,
				tyexpr,
				tvlc,
				alPut(implmeth, xanT9cMethKey(trlc, tylc, mlc), rec),
				mts,
			)
		}
	}
}

// Append one concrete type to a trait's impl list, keeping monomorphization deterministic.
func xanT9cAddImplType(impltypes any, trlc any, ty any) any {
	return alPut(impltypes, trlc, xanAppendFast(alMapGetOr(impltypes, trlc, nil), []any{ty}))
}

// Validate an (impl (Trait Type) def ...) block and lower each member into a verifiable __xat_impl_ function.
func xanT9cAddImpl(f any, traits any, implset any, implmeth any, impltypes any, mts any) any {
	hdr := func() any { if pairp(alTail(f)) { return alHead(alTail(f)) }; return nil }()
	ds := func() any { if pairp(alTail(f)) { return alTail(alTail(f)) }; return nil }()
	if (!(pairp(hdr) &&
		alTruthy(xanProperListP(hdr)) &&
		(xanProperListLen(hdr) == 2) &&
		symbolp(alHead(hdr)))) {
		return alCons(nil, "Invalid impl header: expected (impl (Trait Type) def ...)")
	} else if (!(alHas(traits, xanT9cLc(alHead(hdr))))) {
		return xanErrCat("Impl for undeclared trait: ", alStr(alHead(hdr)))
	} else if (!(alTruthy(xanT9cEnvTypeP(nth(1, hdr), mts)))) {
		return xanErrCat("Unmodelled trait type in impl of ", alStr(alHead(hdr)))
	} else if alHas(implset, xanT9cImplKey(xanT9cLc(alHead(hdr)), xanT9cTyKey(nth(1, hdr)))) {
		return xanErrCat("Duplicate impl: ", xanT9cImplKey(xanT9cLc(alHead(hdr)), xanT9cTyKey(nth(1, hdr))))
	} else if (ds == nil) {
		return xanErrCat("Impl block declares no methods: ", alStr(alHead(hdr)))
	} else {
		trlc := xanT9cLc(alHead(hdr))
		tylc := xanT9cTyKey(nth(1, hdr))
		trec := alGet(traits, trlc)
		return xanLetOk(
			(pr(xanT9cParseImplDefs(ds, trec, trlc, tylc, alHead(hdr), map[any]any{}, implmeth)))(
				_c(xanT9cCheckComplete(alAt(trec, 2), alHead(pr), trlc, tylc)),
				fm(
					xanT9cFillDefaults(
						alAt(trec, 2),
						alHead(pr),
						trlc,
						tylc,
						nth(1, hdr),
						xanT9cLc(alAt(trec, 1)),
						alTail(pr),
						mts,
					),
				),
			),
			alCons(true, []any{
				alPut(implset, xanT9cImplKey(trlc, tylc), true),
				fm,
				xanT9cAddImplType(
					impltypes,
					trlc,
					func() any { if symbolp(nth(1, hdr)) { return alSym(tylc) }; return nth(1, hdr) }(),
				),
			}),
		)
	}
}

// Nesting depth of a type expression, the measure Wave-T11 caps when it monomorphizes a parameterized impl
// on demand, so `(Ord (list a))` can never build an unbounded tower of list types.
func xanT9cTyDepth(ty any) any {
	if (!(pairp(ty) && alTruthy(xanProperListP(ty)))) {
		return 0
	} else {
		return alWrap((1 + xanT9cTyDepthList(alTail(ty), 0)))
	}
}

// Deepest component of a container type expression.
func xanT9cTyDepthList(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		d := xanT9cTyDepth(alHead(xs))
		return xanT9cTyDepthList(alTail(xs), func() any { if (d > acc) { return d }; return acc }())
	}
}

// Deepest type a parameterized impl may be monomorphized at.
func xanT9cPimplDepthCap() any {
	return 16
}

// Most monomorphic instances of parameterized impls one program may demand.
func xanT9cPimplCap() any {
	return 64
}

// True for the Wave-T11 parameterized impl spelling `(impl ((a Ord)) (Ord (list a)) def ...)`, whose first
// element is a constraint list rather than the `(Trait Type)` header of a plain impl.
func xanT9cPimplFormP(f any) any {
	return alAnd(
		pairp(alTail(f)),
		func() any {
			return alAnd(
				pairp(alHead(alTail(f))),
				func() any {
					return alAnd(xanProperListP(alHead(alTail(f))), func() any { return pairp(alHead(alHead(alTail(f)))) })
				},
			)
		},
	)
}

// True when every type parameter a parameterized impl binds really occurs in the type it implements, so no
// instance is ever selected with an unsolved parameter.
func xanT9cTvsAllUsedP(tvs any, tmpl any) any {
	if (tvs == nil) {
		return true
	} else if (!(alTruthy(xanTypeMemberP(xanT9cLc(alHead(tvs)), xanT9cTyTvs(tmpl, tvs, nil))))) {
		return nil
	} else {
		return xanT9cTvsAllUsedP(alTail(tvs), tmpl)
	}
}

// Validate one parameterized impl and return its (vec trlc tyvars bounds template defs trait-sym) record.
func xanT9cParsePimpl(f any, traits any) any {
	cps := alHead(alTail(f))
	hdr := func() any { if pairp(alTail(alTail(f))) { return nth(2, f) }; return nil }()
	ds := func() any { if pairp(alTail(alTail(f))) { return alTail(alTail(alTail(f))) }; return nil }()
	if (!(pairp(hdr) &&
		alTruthy(xanProperListP(hdr)) &&
		(xanProperListLen(hdr) == 2) &&
		symbolp(alHead(hdr)) &&
		(!(alHead(hdr) == nil)))) {
		return alCons(nil, "Invalid parameterized impl header: expected (impl ((a Trait)) (Trait (list a)) def ...)")
	} else if (!(alHas(traits, xanT9cLc(alHead(hdr))))) {
		return xanErrCat("Impl for undeclared trait: ", alStr(alHead(hdr)))
	} else if (ds == nil) {
		return xanErrCat("Impl block declares no methods: ", alStr(alHead(hdr)))
	} else {
		return xanLetOk(
			(hv(xanT9cParseGhdr(cps, traits, alHead(hdr), map[any]any{}, nil, nil, nil)))(),
			func() any {
				tvs := alAt(hv, 0)
				tmpl := nth(1, hdr)
				if (!(alAt(hv, 2) == nil)) {
					return alCons(nil, "A parameterized impl may not bind an effect parameter")
				} else if (tvs == nil) {
					return alCons(nil, "A parameterized impl must bind at least one constrained type parameter")
				} else if (!(pairp(tmpl) && alTruthy(xanT9cTypeExprP(tmpl)))) {
					return xanErrCat("A parameterized impl needs a container type in impl of ", alStr(alHead(hdr)))
				} else if (!(alTruthy(xanT9cTvsAllUsedP(tvs, tmpl)))) {
					return xanErrCat(
						"Every type parameter must occur in the implemented type in impl of ",
						alStr(alHead(hdr)),
					)
				} else {
					return xanLetOk(
						(pr(
							xanT9cParseImplDefs(
								ds,
								alGet(traits, xanT9cLc(alHead(hdr))),
								xanT9cLc(alHead(hdr)),
								xanT9cTyKey(tmpl),
								alHead(hdr),
								map[any]any{},
								map[any]any{},
							),
						))(
							_c(
								xanT9cCheckComplete(
									alAt(alGet(traits, xanT9cLc(alHead(hdr))), 2),
									alHead(pr),
									xanT9cLc(alHead(hdr)),
									xanT9cTyKey(tmpl),
								),
							),
						),
						alCons(true, []any{xanT9cLc(alHead(hdr)), tvs, alAt(hv, 1), tmpl, ds, alHead(hdr)}),
					)
				}
			}(),
		)
	}
}

// Overlap key of a parameterized impl: its trait plus the head and arity of the type it implements. Two
// impls sharing one would both match a single concrete type, so the later one is refused.
func xanT9cPimplKey(pi any) any {
	return alCat(alAt(pi, 0), "|", xanT9cTyHead(alAt(pi, 3)), "/", alStr(xanProperListLen(alAt(pi, 3))))
}

// Reject a second parameterized impl whose type could match the same concrete types as an earlier one.
func xanT9cCheckPimplOverlap(pis any, seen any) any {
	if (pis == nil) {
		return alCons(true, nil)
	} else if alHas(seen, xanT9cPimplKey(alHead(pis))) {
		return xanErrCat("Overlapping parameterized impls for ", xanT9cPimplKey(alHead(pis)))
	} else {
		return xanT9cCheckPimplOverlap(alTail(pis), alPut(seen, xanT9cPimplKey(alHead(pis)), true))
	}
}

// True when every type parameter of a parameterized impl was solved by matching its type.
func xanT9cBmCompleteP(tvs any, bm any) any {
	if (tvs == nil) {
		return true
	} else if (!(alHas(bm, xanT9cLc(alHead(tvs))))) {
		return nil
	} else {
		return xanT9cBmCompleteP(alTail(tvs), bm)
	}
}

// True when every solved type argument of a parameterized impl implements the bounds declared on it, so an
// instance is built only where each element type already carries the impls its methods will call.
func xanT9cBoundsOkP(tvs any, trs any, bm any, implset any) any {
	if ((tvs == nil) || (trs == nil)) {
		return true
	} else if (!(alTruthy(xanT9cHasAllImpls(alHead(trs), xanT9cTyKey(alGet(bm, xanT9cLc(alHead(tvs)))), implset)))) {
		return nil
	} else {
		return xanT9cBoundsOkP(alTail(tvs), alTail(trs), bm, implset)
	}
}

// Substitute solved type arguments through one impl member, covering its parameter types, its return type
// and every type position its contracts and body hold.
func xanT9cSubstDef(d any, tymap any, tvs any, mts any) any {
	if (!(pairp(d) &&
		alTruthy(xanProperListP(d)) &&
		(xanProperListLen(d) >= 4) &&
		alTruthy(xanProperListP(nth(2, d))))) {
		return d
	} else {
		return alCons(alHead(d), alCons(alHead(alTail(d)), alCons(xanT9cSubstParams(nth(2, d), tymap, nil, mts), xanT9cSubstTail(alTail(alTail(alTail(d))), tymap, tvs, mts))))
	}
}

// Substitute through every member of a parameterized impl block.
func xanT9cSubstDefs(ds any, tymap any, tvs any, mts any, acc any) any {
	if (ds == nil) {
		return reverse(acc)
	} else {
		return xanT9cSubstDefs(
			alTail(ds),
			tymap,
			tvs,
			mts,
			alCons(xanT9cSubstDef(alHead(ds), tymap, tvs, mts), acc),
		)
	}
}

// Monomorphize one parameterized impl at one demanded concrete type, or leave the tables untouched when the
// type does not match its template or its element types do not carry the bounds it declares.
func xanT9cPimplTry(pi any, ty any, traits any, implset any, implmeth any, impltypes any, genkeys any, mts any) any {
	if (alHas(genkeys, xanT9cImplKey(alAt(pi, 0), xanT9cTyKey(ty))) ||
		(xanT9cTyDepth(ty) > xanT9cPimplDepthCap())) {
		return alCons(true, nil)
	} else {
		u := xanT9cUnifyTy(alAt(pi, 3), ty, alAt(pi, 1), map[any]any{})
		if ((alHead(u) == nil) ||
			(!(alTruthy(xanT9cBmCompleteP(alAt(pi, 1), alTail(u))))) ||
			(!(alEqual(xanT9cTyKey(xanT9cSubstTy(alAt(pi, 3), alTail(u))), xanT9cTyKey(ty)))) ||
			(!(alTruthy(xanT9cBoundsOkP(alAt(pi, 1), alAt(pi, 2), alTail(u), implset))))) {
			return alCons(true, nil)
		} else if alHas(implset, xanT9cImplKey(alAt(pi, 0), xanT9cTyKey(ty))) {
			return xanErrCat(
				"Overlapping parameterized and concrete impls for ",
				xanT9cImplKey(alAt(pi, 0), xanT9cTyKey(ty)),
			)
		} else {
			return xanT9cAddImpl(
				alCons(alSym("impl"), alCons([]any{alAt(pi, 5), ty}, xanT9cSubstDefs(alAt(pi, 4), alTail(u), alAt(pi, 1), mts, nil))),
				traits,
				implset,
				implmeth,
				impltypes,
				mts,
			)
		}
	}
}

// Try every demanded type against one parameterized impl, accumulating the instances it produces.
func xanT9cPimplTys(pi any, tys any, traits any, st any, mts any) any {
	if (tys == nil) {
		return alCons(true, st)
	} else {
		return xanLetOk(
			(r(xanT9cPimplTry(pi, alHead(tys), traits, alAt(st, 0), alAt(st, 1), alAt(st, 2), alAt(st, 6), mts)))(),
			func() any {
				if (r == nil) {
					return xanT9cPimplTys(pi, alTail(tys), traits, st, mts)
				} else if (alAt(st, 3) >= xanT9cPimplCap()) {
					return alCons(nil, "Too many monomorphic instances of parameterized impls (limit 64)")
				} else {
					return xanT9cPimplTys(
						pi,
						alTail(tys),
						traits,
						[]any{
							alAt(r, 0),
							alAt(r, 1),
							alAt(r, 2),
							alWrap((alAt(st, 3) + 1)),
							true,
							alCons(alCons(alAt(pi, 0), xanT9cTyKey(alHead(tys))), alAt(st, 5)),
							alPut(alAt(st, 6), xanT9cImplKey(alAt(pi, 0), xanT9cTyKey(alHead(tys))), true),
						},
						mts,
					)
				}
			}(),
		)
	}
}

// One monomorphization round over every parameterized impl.
func xanT9cPimplRound(pis any, tys any, traits any, st any, mts any) any {
	if (pis == nil) {
		return alCons(true, st)
	} else {
		return xanLetOk(
			(r(xanT9cPimplTys(alHead(pis), tys, traits, st, mts)))(),
			xanT9cPimplRound(alTail(pis), tys, traits, r, mts),
		)
	}
}

// Monomorphize parameterized impls to a fixed point: each round may make a deeper type instantiable (an
// `(Ord (list a))` impl gives `(list i64)` an impl, which the next round turns into `(list (list i64))`),
// and the rounds stop at the depth cap or as soon as one adds nothing.
func xanT9cPimplFix(pis any, tys any, traits any, st any, mts any, fuel any) any {
	if ((pis == nil) || (fuel <= 0)) {
		return alCons(true, st)
	} else {
		return xanLetOk(
			(r(
				xanT9cPimplRound(
					pis,
					tys,
					traits,
					[]any{alAt(st, 0), alAt(st, 1), alAt(st, 2), alAt(st, 3), nil, alAt(st, 5), alAt(st, 6)},
					mts,
				),
			))(),
			func() any { if (alAt(r, 4) == nil) { return alCons(true, r) }; return xanT9cPimplFix(pis, tys, traits, r, mts, alWrap((fuel - 1))) }(),
		)
	}
}

// Record one candidate receiver type and, so a nested instance can be built from the inside out, every
// container type nested inside it.
func xanT9cDemandAdd(ty any, acc any) any {
	if ((!pairp(ty)) || (!alTruthy(xanT9cTypeExprP(ty))) || alTruthy(xanT9cTyMemP(ty, acc))) {
		return acc
	} else {
		return xanT9cDemandAddList(alTail(ty), alCons(ty, acc))
	}
}

// Walk the components of a collected type, recording the container types nested in it.
func xanT9cDemandAddList(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xanT9cDemandAddList(alTail(xs), xanT9cDemandAdd(alHead(xs), acc))
	}
}

// Collect every container type expression a program mentions, the only receiver types a trait call can
// resolve to. Over-collection is harmless: a candidate that matches no template, or whose element types
// carry no impl, simply builds nothing.
func xanT9cCollectDemand(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		e := alHead(stk)
		if vecp(e) {
			return xanT9cCollectDemand(xanT9cPushVec(e, alWrap((alLen(e) - 1)), alTail(stk)), acc)
		} else if (!pairp(e)) {
			return xanT9cCollectDemand(alTail(stk), acc)
		} else if (!alTruthy(xanProperListP(e))) {
			return xanT9cCollectDemand(alCons(alHead(e), alCons(alTail(e), alTail(stk))), acc)
		} else {
			return xanT9cCollectDemand(
				xanRevAppend(e, alTail(stk)),
				func() any { if alTruthy(xanT9cContainerTyP(e)) { return xanT9cDemandAdd(e, acc) }; return acc }(),
			)
		}
	}
}

// True for a readable container type expression, the shape a parameterized impl's template can match.
func xanT9cContainerTyP(e any) any {
	return alAnd(
		xanT9cTypeExprP(e),
		func() any {
			return func() any {
				h := xanT9cTyHead(e)
				return (alEqual(h, "list") || alEqual(h, "vec") || alEqual(h, "pvec") || alEqual(h, "pair"))
			}()
		},
	)
}

// Detect a &rest parameter, which monomorphization does not model.
func xanT9cRestParamP(ps any) any {
	if (ps == nil) {
		return nil
	} else if (symbolp(alHead(ps)) && alEqual(xanT9cLc(alHead(ps)), "&rest")) {
		return true
	} else {
		return xanT9cRestParamP(alTail(ps))
	}
}

// Validate one type parameter's list of trait bounds `(Trait1 Trait2 ...)`, rejecting undeclared or duplicate bounds.
func xanT9cParseTraitBounds(ts any, traits any, seen any, ctx any, acc any) any {
	if (ts == nil) {
		return alCons(true, reverse(acc))
	} else {
		tr := alHead(ts)
		if (!alTruthy(xanNameSymP(tr))) {
			return xanErrCat("Malformed trait constraint in ", ctx)
		} else if (!(alHas(traits, xanT9cLc(tr)))) {
			return xanErrCat("Undeclared trait constraint in ", alCat(ctx, alCat(": ", alStr(tr))))
		} else if alHas(seen, xanT9cLc(tr)) {
			return xanErrCat("Duplicate trait constraint in ", alCat(ctx, alCat(": ", alStr(tr))))
		} else {
			tlc := xanT9cLc(tr)
			return xanT9cParseTraitBounds(alTail(ts), traits, alPut(seen, tlc, true), ctx, alCons(tlc, acc))
		}
	}
}

// Trait bounds of one constrained type parameter, closed under supertraits: writing `(a Ord)` where `Ord`
// declares `:super (Eq a)` bounds `a` by both, so a supertrait method call on `a` is justified and every
// monomorphic instance is built only at types implementing the whole chain.
func xanT9cParseBoundsClosed(ts any, traits any, ctx any) any {
	return xanLetOk(
		(bs(xanT9cParseTraitBounds(ts, traits, map[any]any{}, ctx, nil)))(),
		alCons(true, xanT9cSuperClosure(bs, traits)),
	)
}

// Validate the parameters of a constrained generic header: every value parameter carries one or more trait bounds.
func xanT9cParseGhdr(ps any, traits any, gname any, seen any, tvs any, trs any, eps any) any {
	if (ps == nil) {
		return alCons(true, []any{reverse(tvs), reverse(trs), reverse(eps)})
	} else {
		p := alHead(ps)
		ctx := alCat("constrained generic ", alStr(gname))
		if (symbolp(p) && alTruthy(xanSymBangP(p))) {
			if (!alTruthy(xanEffVarP(p))) {
				return xanErrCat("Invalid effect parameter in ", ctx)
			} else if alHas(seen, xanT9cLc(p)) {
				return xanErrCat("Duplicate effect parameter in ", ctx)
			} else {
				return xanT9cParseGhdr(
					alTail(ps),
					traits,
					gname,
					alPut(seen, xanT9cLc(p), true),
					tvs,
					trs,
					alCons(p, eps),
				)
			}
		} else if symbolp(p) {
			return xanErrCat("Every value type parameter must carry a trait constraint in ", ctx)
		} else if (!(pairp(p) && alTruthy(xanProperListP(p)) && (xanProperListLen(p) >= 2) && symbolp(alHead(p)))) {
			return xanErrCat("Malformed type parameter constraint in ", ctx)
		} else if ((alHead(p) == nil) ||
			alEq(alHead(p), true) ||
			alTruthy(xanSymBangP(alHead(p))) ||
			alTruthy(xanHasSlashP(alStr(alHead(p)))) ||
			alTruthy(xanBuiltinTypeNameP(xanT9cLc(alHead(p))))) {
			return xanErrCat("Invalid constrained type parameter in ", ctx)
		} else if alHas(seen, xanT9cLc(alHead(p))) {
			return xanErrCat("Duplicate type parameter in ", ctx)
		} else {
			return xanLetOk(
				(bnds(xanT9cParseBoundsClosed(alTail(p), traits, ctx)))(),
				xanT9cParseGhdr(
					alTail(ps),
					traits,
					gname,
					alPut(seen, xanT9cLc(alHead(p)), true),
					alCons(alHead(p), tvs),
					alCons(bnds, trs),
					eps,
				),
			)
		}
	}
}

// Validate a constrained generic def and return its (vec head name tyvars traits eparams params tail) record.
func xanT9cParseGeneric(f any, traits any) any {
	hdr := alHead(alTail(f))
	gname := xanT9cHdrName(hdr)
	ps := nth(2, f)
	if ((gname == nil) || alEq(gname, true) || alTruthy(xanHasSlashP(alStr(gname)))) {
		return alCons(nil, "Invalid constrained generic function name")
	} else if alTruthy(xanT9cReservedNameP(gname)) {
		return xanErrCat("A constrained generic may not redefine a builtin or special name: ", alStr(gname))
	} else if (!alTruthy(xanProperListP(ps))) {
		return xanErrCat("Malformed parameter list in constrained generic ", alStr(gname))
	} else if alTruthy(xanT9cRestParamP(ps)) {
		return xanErrCat("&rest is not supported in constrained generic ", alStr(gname))
	} else {
		return xanLetOk(
			(hv(xanT9cParseGhdr(alTail(hdr), traits, gname, map[any]any{}, nil, nil, nil)))(),
			alCons(true, []any{alHead(f), gname, alAt(hv, 0), alAt(hv, 1), alAt(hv, 2), ps, alTail(alTail(alTail(f)))}),
		)
	}
}

// Unwrap an inline refined scalar return type `(T pred)` to `T` only when `T` is a modelled type or a
// type variable in `tvs`, so parameterized types such as `(vec (or i64 str))` are never misread as refinements.
func xanT9cRetRefP(rt any, tvs any, mts any) any {
	return alAnd(
		pairp(rt),
		func() any {
			return alAnd(
				xanProperListP(rt),
				func() any {
					return alAnd(
						(xanProperListLen(rt) == 2),
						func() any {
							return alAnd(
								symbolp(alHead(rt)),
								func() any {
									return alAnd(
										pairp(alHead(alTail(rt))),
										func() any {
											return alOr(
												xanT9cModeledTypeP(alHead(rt), mts),
												func() any {
													return alAnd((!(tvs == nil)), func() any { return xanT9cMemberLcP(alHead(rt), tvs) })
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

// Unwrap an inline refined scalar return type `(T pred)` to its base symbol `T`, leaving other shapes untouched.
func xanT9cRetBase(rt any, tvs any, mts any) any {
	if alTruthy(xanT9cRetRefP(rt, tvs, mts)) {
		return alHead(rt)
	} else {
		return rt
	}
}

// Declared return type of a plain def form, container types included, or nil when it declares none or is
// itself parameterized: a parametric def is typed from its signature record, never from an open return type.
func xanT9cDefRet(f any, mts any) any {
	tail := alTail(alTail(alTail(f)))
	if (pairp(tail) &&
		alTruthy(xanArrowSymP(alHead(tail))) &&
		pairp(alTail(tail)) &&
		symbolp(alHead(alTail(f)))) {
		base := xanT9cRetBase(alHead(alTail(tail)), nil, mts)
		if alTruthy(xanT9cTypeExprP(base)) {
			return base
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// A struct field spec must be a typed (name type) pair before its operator names can be derived.
func xanT9cFieldspecsOkP(es any) any {
	if (es == nil) {
		return true
	} else if (!pairp(es)) {
		return nil
	} else if (!(pairp(alHead(es)) &&
		alTruthy(xanProperListP(alHead(es))) &&
		(xanProperListLen(alHead(es)) >= 2) &&
		symbolp(alHead(alHead(es))))) {
		return nil
	} else {
		return xanT9cFieldspecsOkP(alTail(es))
	}
}

// Accessor names a data variant's fields introduce.
func xanT9cVarFieldNames(vlc any, fs any, acc any) any {
	if (fs == nil) {
		return acc
	} else {
		return xanT9cVarFieldNames(
			vlc,
			alTail(fs),
			alCons(alSym(alCat(vlc, "-", xanT9cLc(alHead(alHead(fs))))), acc),
		)
	}
}

// Every call head a data declaration introduces: variant constructors, their predicates, and their accessors.
// An unrecognized variant shape fails the whole program closed rather than leaving a capturable name.
func xanT9cDataNames(vars any, acc any) any {
	if (vars == nil) {
		return alCons(true, acc)
	} else if (symbolp(alHead(vars)) && (!(alHead(vars) == nil))) {
		return xanT9cDataNames(
			alTail(vars),
			alCons(alSym(alCat(xanT9cLc(alHead(vars)), "-p")), alCons(alHead(vars), acc)),
		)
	} else if (pairp(alHead(vars)) &&
		alTruthy(xanProperListP(alHead(vars))) &&
		symbolp(alHead(alHead(vars))) &&
		alTruthy(xanT9cFieldspecsOkP(alTail(alHead(vars))))) {
		vlc := xanT9cLc(alHead(alHead(vars)))
		return xanT9cDataNames(
			alTail(vars),
			xanT9cVarFieldNames(
				vlc,
				alTail(alHead(vars)),
				alCons(alSym(alCat(vlc, "-p")), alCons(alHead(alHead(vars)), acc)),
			),
		)
	} else {
		return alCons(nil, "Unsupported data variant shape in a program that declares traits")
	}
}

// Every call head a top-level declaration introduces, so no trait method or generic can capture one.
// Declaration shapes this check cannot read fail closed: silence here would hand the rewriter a free name.
func xanT9cDeclNames(f any) any {
	hd := alHead(f)
	hdr := func() any { if pairp(alTail(f)) { return alHead(alTail(f)) }; return nil }()
	nm := xanT9cHdrName(hdr)
	rest := func() any { if pairp(alTail(f)) { return alTail(alTail(f)) }; return nil }()
	if (nm == nil) {
		return alCons(true, nil)
	} else if alEq(hd, alSym("data")) {
		return xanT9cDataNames(rest, []any{nm, alSym(alCat(xanT9cLc(nm), "-p"))})
	} else if (alEq(hd, alSym("struct")) || alEq(hd, alSym("defstruct"))) {
		if alTruthy(xanT9cFieldspecsOkP(rest)) {
			return alCons(true, alCons(nm, xanStructOpSyms(nm, rest)))
		} else {
			return alCons(nil, "Unsupported struct field shape in a program that declares traits")
		}
	} else {
		return alCons(true, []any{nm})
	}
}

// Names a module body contributes to the top level once it is flattened or imported unqualified.
func xanT9cModuleNames(body any, acc any) any {
	if (body == nil) {
		return alCons(true, acc)
	} else {
		f := alHead(body)
		if (!(pairp(f) && alTruthy(xanProperListP(f)) && symbolp(alHead(f)))) {
			return xanT9cModuleNames(alTail(body), acc)
		} else if (alEq(alHead(f), alSym("export")) || alEq(alHead(f), alSym("export-c"))) {
			return xanT9cModuleNames(alTail(body), xanRevAppend(alTail(f), acc))
		} else if (alTruthy(xanDefHeadP(alHead(f))) ||
			alEq(alHead(f), alSym("struct")) ||
			alEq(alHead(f), alSym("defstruct")) ||
			alEq(alHead(f), alSym("data")) ||
			alEq(alHead(f), alSym("type")) ||
			alEq(alHead(f), alSym("extern-c"))) {
			return xanLetOk(ns(xanT9cDeclNames(f))(), xanT9cModuleNames(alTail(body), xanRevAppend(ns, acc)))
		} else {
			return xanT9cModuleNames(alTail(body), acc)
		}
	}
}

// Record declaration-introduced names in the clash table with no return type, so they only ever fail closed.
func xanT9cAddDeclNames(syms any, defret any) any {
	if (syms == nil) {
		return defret
	} else {
		return xanT9cAddDeclNames(
			alTail(syms),
			func() any { if symbolp(alHead(syms)) { return alPut(defret, xanT9cLc(alHead(syms)), alCons(nil, nil)) }; return defret }(),
		)
	}
}

// Collect every trait, impl, constrained generic, and plain def return type in one pass over the top level.
func xanT9cCollectLoop(forms any, traits any, mmap any, implset any, implmeth any, impltypes any, gmap any, defret any, smap any, mts any) any {
	if (forms == nil) {
		return alCons(true, []any{traits, mmap, implset, implmeth, impltypes, gmap, defret, smap})
	} else {
		f := alHead(forms)
		if (!(pairp(f) && alTruthy(xanProperListP(f)) && symbolp(alHead(f)))) {
			return xanT9cCollectLoop(
				alTail(forms),
				traits,
				mmap,
				implset,
				implmeth,
				impltypes,
				gmap,
				defret,
				smap,
				mts,
			)
		} else if alEq(alHead(f), alSym("trait")) {
			return xanLetOk(
				(tr(xanT9cAddTrait(f, traits, mmap, mts)))(),
				xanT9cCollectLoop(
					alTail(forms),
					alHead(tr),
					alTail(tr),
					implset,
					implmeth,
					impltypes,
					gmap,
					defret,
					smap,
					mts,
				),
			)
		} else if (alEq(alHead(f), alSym("impl")) && alTruthy(xanT9cPimplFormP(f))) {
			return xanT9cCollectLoop(
				alTail(forms),
				traits,
				mmap,
				implset,
				implmeth,
				impltypes,
				gmap,
				defret,
				smap,
				mts,
			)
		} else if alEq(alHead(f), alSym("impl")) {
			return xanLetOk(
				(ir(xanT9cAddImpl(f, traits, implset, implmeth, impltypes, mts)))(),
				xanT9cCollectLoop(
					alTail(forms),
					traits,
					mmap,
					alAt(ir, 0),
					alAt(ir, 1),
					alAt(ir, 2),
					gmap,
					defret,
					smap,
					mts,
				),
			)
		} else if (alEq(alHead(f), alSym("struct")) ||
			alEq(alHead(f), alSym("defstruct")) ||
			alEq(alHead(f), alSym("data")) ||
			alEq(alHead(f), alSym("type")) ||
			alEq(alHead(f), alSym("extern-c")) ||
			alEq(alHead(f), alSym("export")) ||
			alEq(alHead(f), alSym("export-c")) ||
			alEq(alHead(f), alSym("import"))) {
			return xanLetOk(
				(ns(func() any { if (alEq(alHead(f), alSym("export")) || alEq(alHead(f), alSym("export-c"))) { return alCons(true, alTail(f)) }; return xanT9cDeclNames(f) }()))(),
				xanT9cCollectLoop(
					alTail(forms),
					traits,
					mmap,
					implset,
					implmeth,
					impltypes,
					gmap,
					xanT9cAddDeclNames(ns, defret),
					smap,
					mts,
				),
			)
		} else if alEq(alHead(f), alSym("module")) {
			return xanLetOk(
				(ns(xanT9cModuleNames(alTail(alTail(f)), nil)))(),
				xanT9cCollectLoop(
					alTail(forms),
					traits,
					mmap,
					implset,
					implmeth,
					impltypes,
					gmap,
					xanT9cAddDeclNames(alCons(xanT9cHdrName(alHead(alTail(f))), ns), defret),
					smap,
					mts,
				),
			)
		} else if (alTruthy(xanDefHeadP(alHead(f))) &&
			(xanProperListLen(f) >= 4) &&
			alTruthy(xanT9cConstrainedHdrP(alHead(alTail(f))))) {
			return xanLetOk(
				(g(xanT9cParseGeneric(f, traits)))(),
				func() any {
					if alHas(gmap, xanT9cLc(alAt(g, 1))) {
						return xanErrCat("Duplicate constrained generic: ", alStr(alAt(g, 1)))
					} else {
						return xanT9cCollectLoop(
							alTail(forms),
							traits,
							mmap,
							implset,
							implmeth,
							impltypes,
							alPut(gmap, xanT9cLc(alAt(g, 1)), g),
							defret,
							smap,
							mts,
						)
					}
				}(),
			)
		} else if (alTruthy(xanDefHeadP(alHead(f))) &&
			(xanProperListLen(f) >= 4) &&
			(!(xanT9cHdrName(alHead(alTail(f))) == nil))) {
			return xanT9cCollectLoop(
				alTail(forms),
				traits,
				mmap,
				implset,
				implmeth,
				impltypes,
				gmap,
				alPut(defret, xanT9cLc(xanT9cHdrName(alHead(alTail(f)))), xanT9cDefRet(f, mts)),
				xanT9cAddSig(f, smap, mts),
				mts,
			)
		} else {
			return xanT9cCollectLoop(
				alTail(forms),
				traits,
				mmap,
				implset,
				implmeth,
				impltypes,
				gmap,
				defret,
				smap,
				mts,
			)
		}
	}
}

// Collect and validate every parameterized impl template of a program, in declaration order.
func xanT9cCollectPimpls(forms any, traits any, acc any) any {
	if (forms == nil) {
		return alCons(true, reverse(acc))
	} else {
		f := alHead(forms)
		if (!(pairp(f) &&
			alTruthy(xanProperListP(f)) &&
			symbolp(alHead(f)) &&
			alEq(alHead(f), alSym("impl")) &&
			alTruthy(xanT9cPimplFormP(f)))) {
			return xanT9cCollectPimpls(alTail(forms), traits, acc)
		} else {
			return xanLetOk(
				(pi(xanT9cParsePimpl(f, traits)))(),
				xanT9cCollectPimpls(alTail(forms), traits, alCons(pi, acc)),
			)
		}
	}
}

// Emit the lowered functions of every impl the monomorphization fixpoint generated, in the order it built
// them, so an instance of a parameterized impl is verified exactly like a hand-written one.
func xanT9cEmitGeninsts(pairs any, gt any, acc any) any {
	if (pairs == nil) {
		return alCons(true, reverse(acc))
	} else {
		trlc := alHead(alHead(pairs))
		tylc := alTail(alHead(pairs))
		trec := alGet(xanT9cGtTraits(gt), trlc)
		return xanLetOk(
			(ds(xanT9cEmitImpl(alAt(trec, 2), trlc, tylc, xanT9cGtImplmeth(gt), gt, nil)))(),
			xanT9cEmitGeninsts(alTail(pairs), gt, xanRevAppend(ds, acc)),
		)
	}
}

// Type variables of a plain parametric def header, effect variables excluded; nil when the header holds a
// shape this pass does not read, which leaves the definition without a signature and its calls untyped.
func xanT9cHdrTvs(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (!pairp(xs)) {
		return nil
	} else if (!alTruthy(xanNameSymP(alHead(xs)))) {
		return nil
	} else if alTruthy(xanSymBangP(alHead(xs))) {
		return xanT9cHdrTvs(alTail(xs), acc)
	} else {
		return xanT9cHdrTvs(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Index one plain parametric def's signature, so a call through it types its result from the call site:
// `(singletons xs nil)` on a `(list i64)` yields `(list (list i64))`, the receiver its caller dispatches on.
func xanT9cAddSig(f any, smap any, mts any) any {
	hdr := alHead(alTail(f))
	nm := xanT9cHdrName(hdr)
	tvs := func() any { if (pairp(hdr) && alTruthy(xanProperListP(hdr))) { return xanT9cHdrTvs(alTail(hdr), nil) }; return nil }()
	ps := nth(2, f)
	tail := alTail(alTail(alTail(f)))
	rt := func() any { if (pairp(tail) && alTruthy(xanArrowSymP(alHead(tail))) && pairp(alTail(tail))) { return xanT9cRetBase(alHead(alTail(tail)), tvs, mts) }; return nil }()
	if ((nm == nil) ||
		(tvs == nil) ||
		(rt == nil) ||
		(!alTruthy(xanProperListP(ps))) ||
		(!alTruthy(xanT9cTypeExprP(rt)))) {
		return smap
	} else {
		return alPut(smap, xanT9cLc(nm), []any{tvs, ps, rt})
	}
}

// Refuse a trait method or generic whose name is also an ordinary definition, which would make a call ambiguous.
func xanT9cCheckNameClashes(keys any, other any, what any) any {
	if (keys == nil) {
		return alCons(true, nil)
	} else if alHas(other, alHead(keys)) {
		return xanErrCat(alCat(what, " name collides with another definition: "), alHead(keys))
	} else {
		return xanT9cCheckNameClashes(alTail(keys), other, what)
	}
}

// Prefix one concrete type onto every tuple of the remaining constraints.
func xanT9cTupleCons(ty any, rest any, acc any) any {
	if (rest == nil) {
		return acc
	} else {
		return xanT9cTupleCons(ty, alTail(rest), alCons(alCons(ty, alHead(rest)), acc))
	}
}

// Join one constraint's impl types with the tuples of the remaining constraints.
func xanT9cTupleJoin(tys any, rest any, acc any) any {
	if (tys == nil) {
		return reverse(acc)
	} else {
		return xanT9cTupleJoin(alTail(tys), rest, xanT9cTupleCons(alHead(tys), rest, acc))
	}
}

// Filter a candidate concrete type list to those that also appear in `other`, preserving order.
func xanT9cFilterTypes(tys any, other any, acc any) any {
	if (tys == nil) {
		return reverse(acc)
	} else if alTruthy(xanT9cTyMemP(alHead(tys), other)) {
		return xanT9cFilterTypes(alTail(tys), other, alCons(alHead(tys), acc))
	} else {
		return xanT9cFilterTypes(alTail(tys), other, acc)
	}
}

// Concrete types implementing every trait in `tr-list`, in declaration order of the first trait.
func xanT9cIntersectTypesLoop(trs any, impltypes any, cur any) any {
	if ((trs == nil) || (cur == nil)) {
		return cur
	} else {
		return xanT9cIntersectTypesLoop(
			alTail(trs),
			impltypes,
			xanT9cFilterTypes(cur, alMapGetOr(impltypes, alHead(trs), nil), nil),
		)
	}
}

// Concrete types satisfying all trait bounds of one constrained type parameter.
func xanT9cIntersectTypes(trList any, impltypes any) any {
	if (trList == nil) {
		return nil
	} else {
		return xanT9cIntersectTypesLoop(alTail(trList), impltypes, alMapGetOr(impltypes, alHead(trList), nil))
	}
}

// Cartesian product of the impl types satisfying each constraint: the exact set of instances that must be verified.
func xanT9cTuples(trs any, impltypes any) any {
	if (trs == nil) {
		return []any{nil}
	} else {
		return xanT9cTupleJoin(
			xanT9cIntersectTypes(alHead(trs), impltypes),
			xanT9cTuples(alTail(trs), impltypes),
			nil,
		)
	}
}

// Every constraint set of a generic needs at least one concrete type implementing all its traits.
func xanT9cCheckConstraints(trs any, impltypes any, gname any) any {
	if (trs == nil) {
		return alCons(true, nil)
	} else if (xanT9cIntersectTypes(alHead(trs), impltypes) == nil) {
		return xanErrCat(
			"Missing impl for trait constraint ",
			alCat(alHead(alHead(trs)), alCat(" of ", alStr(gname))),
		)
	} else {
		return xanT9cCheckConstraints(alTail(trs), impltypes, gname)
	}
}

// Bind a generic's type variables to one concrete tuple for substitution.
func xanT9cBindTymap(tvs any, tys any, acc any) any {
	if ((tvs == nil) || (tys == nil)) {
		return acc
	} else {
		return xanT9cBindTymap(alTail(tvs), alTail(tys), alPut(acc, xanT9cLc(alHead(tvs)), alHead(tys)))
	}
}

// Substitute concrete types for type variables inside one type expression.
func xanT9cSubstTy(ty any, tymap any) any {
	if (symbolp(ty) && (!(ty == nil))) {
		return alMapGetOr(tymap, xanT9cLc(ty), ty)
	} else if (pairp(ty) && alTruthy(xanProperListP(ty))) {
		return xanT9cSubstTyList(ty, tymap, nil)
	} else {
		return ty
	}
}

// Substitute inside each element of a compound type expression.
func xanT9cSubstTyList(tys any, tymap any, acc any) any {
	if (tys == nil) {
		return reverse(acc)
	} else {
		return xanT9cSubstTyList(alTail(tys), tymap, alCons(xanT9cSubstTy(alHead(tys), tymap), acc))
	}
}

// Substitute type variables in a typed or inline-refined parameter list, leaving parameter names untouched.
func xanT9cSubstParams(ps any, tymap any, acc any, mts any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xanT9cSubstParams(
			alTail(ps),
			tymap,
			alCons(func() any {
				if (pairp(p) && alTruthy(xanProperListP(p)) && (xanProperListLen(p) == 2) && symbolp(alHead(p))) {
					return []any{alHead(p), xanT9cSubstTy(nth(1, p), tymap)}
				} else if (pairp(p) && alTruthy(xanProperListP(p)) && (xanProperListLen(p) == 3) && symbolp(alHead(p))) {
					return []any{alHead(p), xanT9cSubstTy(nth(1, p), tymap), xanT9cSubstBody(nth(2, p), tymap, mts)}
				} else {
					return p
				}
			}(), acc),
			mts,
		)
	}
}

// Substitute type variables in typed let binders, the only type positions a body can hold besides lambdas.
func xanT9cSubstBinds(bs any, tymap any, acc any, mts any) any {
	if (bs == nil) {
		return reverse(acc)
	} else {
		b := alHead(bs)
		return xanT9cSubstBinds(
			alTail(bs),
			tymap,
			alCons(func() any {
				if (pairp(b) && alTruthy(xanProperListP(b)) && (xanProperListLen(b) == 2)) {
					return []any{
						func() any {
							if (pairp(alHead(b)) &&
								alTruthy(xanProperListP(alHead(b))) &&
								(xanProperListLen(alHead(b)) == 2) &&
								symbolp(alHead(alHead(b)))) {
								return []any{alHead(alHead(b)), xanT9cSubstTy(nth(1, alHead(b)), tymap)}
							} else {
								return alHead(b)
							}
						}(),
						xanT9cSubstBody(nth(1, b), tymap, mts),
					}
				} else {
					return b
				}
			}(), acc),
			mts,
		)
	}
}

// Substitute type variables in the type positions of a body expression, never touching value symbols so a
// binder that happens to share a type variable's name keeps its meaning.
func xanT9cSubstBody(e any, tymap any, mts any) any {
	if (!pairp(e)) {
		return e
	} else if (!alTruthy(xanProperListP(e))) {
		return e
	} else if (!symbolp(alHead(e))) {
		return xanT9cSubstBodyList(e, tymap, nil, mts)
	} else if alEq(alHead(e), alSym("quote")) {
		return e
	} else if ((alEq(alHead(e), alSym("let")) ||
			alEq(alHead(e), alSym("let*")) ||
			alEq(alHead(e), alSym("par-let"))) &&
		(xanProperListLen(e) >= 3) &&
		alTruthy(xanProperListP(alHead(alTail(e))))) {
		return alCons(alHead(e), alCons(xanT9cSubstBinds(alHead(alTail(e)), tymap, nil, mts), xanT9cSubstBodyList(alTail(alTail(e)), tymap, nil, mts)))
	} else if ((alEq(alHead(e), alSym("bind")) || alEq(alHead(e), alSym("mv-let"))) &&
		(xanProperListLen(e) >= 4) &&
		alTruthy(xanProperListP(alHead(alTail(e))))) {
		return alCons(alHead(e), alCons(xanT9cSubstParams(alHead(alTail(e)), tymap, nil, mts), alCons(xanT9cSubstBody(nth(2, e), tymap, mts), xanT9cSubstBodyList(alTail(alTail(alTail(e))), tymap, nil, mts))))
	} else if (alEq(alHead(e), alSym("lambda")) &&
		(xanProperListLen(e) >= 3) &&
		alTruthy(xanProperListP(alHead(alTail(e))))) {
		return alCons(alHead(e), alCons(xanT9cSubstParams(alHead(alTail(e)), tymap, nil, mts), xanT9cSubstTail(alTail(alTail(e)), tymap, nil, mts)))
	} else {
		return xanT9cSubstBodyList(e, tymap, nil, mts)
	}
}

// Substitute inside each element of a body form list.
func xanT9cSubstBodyList(es any, tymap any, acc any, mts any) any {
	if (es == nil) {
		return reverse(acc)
	} else {
		return xanT9cSubstBodyList(
			alTail(es),
			tymap,
			alCons(xanT9cSubstBody(alHead(es), tymap, mts), acc),
			mts,
		)
	}
}

// Substitute type variables across a def tail, covering plain and refined return types and body type positions.
func xanT9cSubstTail(tail any, tymap any, tvs any, mts any) any {
	if (pairp(tail) && alTruthy(xanArrowSymP(alHead(tail))) && pairp(alTail(tail))) {
		rt := alHead(alTail(tail))
		return alCons(alHead(tail), alCons(func() any { if alTruthy(xanT9cRetRefP(rt, tvs, mts)) { return []any{xanT9cSubstTy(alHead(rt), tymap), xanT9cSubstBody(alHead(alTail(rt)), tymap, mts)} }; return xanT9cSubstTy(rt, tymap) }(), xanT9cSubstBodyList(alTail(alTail(tail)), tymap, nil, mts)))
	} else {
		return xanT9cSubstBodyList(tail, tymap, nil, mts)
	}
}

// Declared return base type of a constrained generic, before substitution.
func xanT9cGret(g any, mts any) any {
	tail := alAt(g, 6)
	if (pairp(tail) && alTruthy(xanArrowSymP(alHead(tail))) && pairp(alTail(tail))) {
		return xanT9cRetBase(alHead(alTail(tail)), alAt(g, 2), mts)
	} else {
		return nil
	}
}

// Total builtin predicates whose result is a boolean, keeping common receivers inferable. `and`/`or` are
// deliberately absent: they return their last operand, not a boolean, so inferring bool from them is unsound.
func xanT9cBoolOpP(s any) any {
	return (alEqual(s, "not") ||
		alEqual(s, "null") ||
		alEqual(s, "=") ||
		alEqual(s, "<") ||
		alEqual(s, ">") ||
		alEqual(s, "<=") ||
		alEqual(s, ">=") ||
		alEqual(s, "fx=") ||
		alEqual(s, "fx<") ||
		alEqual(s, "fx>") ||
		alEqual(s, "fx<=") ||
		alEqual(s, "fx>=") ||
		alEqual(s, "equal") ||
		alEqual(s, "eq"))
}

// Total builtin operators whose result is an exact integer.
func xanT9cIntOpP(s any) any {
	return (alEqual(s, "fx+") ||
		alEqual(s, "fx-") ||
		alEqual(s, "fx*") ||
		alEqual(s, "fxand") ||
		alEqual(s, "fxor") ||
		alEqual(s, "fxxor") ||
		alEqual(s, "fxshl") ||
		alEqual(s, "fxshr") ||
		alEqual(s, "len") ||
		alEqual(s, "string-length") ||
		alEqual(s, "char-code"))
}

// Total builtin operators whose result is a string.
func xanT9cStrOpP(s any) any {
	return (alEqual(s, "cat") || alEqual(s, "str") || alEqual(s, "string-append"))
}

// Membership test over a list of type variables by canonical name.
func xanT9cMemberLcP(x any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(xanT9cLc(x), xanT9cLc(alHead(xs))) {
		return true
	} else {
		return xanT9cMemberLcP(x, alTail(xs))
	}
}

// Exact integer arithmetic is i64-typed only when every operand is already known to be an integer, so a float
// or unknown operand never selects an impl.
func xanT9cRingOpP(s any) any {
	return (alEqual(s, "+") || alEqual(s, "-") || alEqual(s, "*"))
}

// True when every argument expression statically types as i64 (an empty list counts), so a ring op stays i64.
func xanT9cAllI64P(args any, env any, gt any) any {
	if (args == nil) {
		return true
	} else if (!pairp(args)) {
		return nil
	} else {
		ty := xanT9cTypeof(alHead(args), env, gt)
		return alAnd(
			(!(ty == nil)),
			func() any {
				return alAnd(alEqual(xanT9cLc(ty), "i64"), func() any { return xanT9cAllI64P(alTail(args), env, gt) })
			},
		)
	}
}

// Static type of an expression restricted to the modelled types an impl may be selected on; a container or
// unknown type leaves the receiver unresolved, which fails the trait call closed.
func xanT9cTypeof(e any, env any, gt any) any {
	ty := xanT9cFtypeof(e, env, gt)
	if alTruthy(xanT9cEnvTypeP(ty, xanT9cGtMts(gt))) {
		return ty
	} else {
		return nil
	}
}

// Full static type of an expression, container types included: what `car`, `cdr`, `at` and `vec-ref` read
// back out of a `(list T)`, `(vec T)`, `(vec T N)` or `(pair A B)`, and what solves a generic's type
// arguments. Anything unknown stays nil, so every consumer of a type still fails closed.
func xanT9cFtypeof(e any, env any, gt any) any {
	if numberp(e) {
		if alTruthy(xanBigintLitP(e)) {
			return alSym("int")
		} else {
			return alSym("i64")
		}
	} else if stringp(e) {
		return alSym("str")
	} else if alEq(e, true) {
		return alSym("bool")
	} else if (e == nil) {
		return nil
	} else if symbolp(e) {
		return alMapGetOr(env, xanT9cLc(e), nil)
	} else if (!pairp(e)) {
		return nil
	} else if (!alTruthy(xanProperListP(e))) {
		return nil
	} else if (!symbolp(alHead(e))) {
		return nil
	} else {
		return xanT9cFtypeofCall(e, env, gt)
	}
}

// Homogeneous list literals supply the element type for a generic parameter `(list T)`.
func xanT9cListElements(xs any, ty any, env any, gt any) any {
	if (xs == nil) {
		return []any{alSym("list"), ty}
	} else if (!pairp(xs)) {
		return nil
	} else if (!(alEqual(ty, xanT9cFtypeof(alHead(xs), env, gt)))) {
		return nil
	} else {
		return xanT9cListElements(alTail(xs), ty, env, gt)
	}
}

// Return type of a call: trait methods and generics resolve through their records, known functions through their
// declared return type or signature, container reads through their receiver, and total builtins through a table.
func xanT9cFtypeofCall(e any, env any, gt any) any {
	hd := alHead(e)
	hlc := xanT9cLc(alHead(e))
	if alHas(xanT9cGtMmap(gt), hlc) {
		trec := alGet(xanT9cGtTraits(gt), alGet(xanT9cGtMmap(gt), hlc))
		mrec := xanT9cFindMethod(alAt(trec, 2), hlc)
		if (mrec == nil) {
			return nil
		} else if (!(alEqual(xanT9cLc(alAt(mrec, 2)), xanT9cLc(alAt(trec, 1))))) {
			return alAt(mrec, 2)
		} else if (!pairp(alTail(e))) {
			return nil
		} else {
			return xanT9cTypeof(alHead(alTail(e)), env, gt)
		}
	} else if alHas(xanT9cGtGmap(gt), hlc) {
		g := alGet(xanT9cGtGmap(gt), hlc)
		sol := xanT9cSolve(g, alTail(e), env, gt)
		if (alHead(sol) == nil) {
			return nil
		} else {
			rt := xanT9cSubstTy(
				xanT9cGret(g, xanT9cGtMts(gt)),
				xanT9cBindTymap(alAt(g, 2), alTail(sol), map[any]any{}),
			)
			if alTruthy(xanT9cTypeExprP(rt)) {
				return rt
			} else {
				return nil
			}
		}
	} else if alHas(xanT9cGtSmap(gt), hlc) {
		return xanT9cSigRet(alGet(xanT9cGtSmap(gt), hlc), alTail(e), env, gt)
	} else if alHas(xanT9cGtRmap(gt), hlc) {
		return alGet(xanT9cGtRmap(gt), hlc)
	} else if (alEq(hd, alSym("list")) && pairp(alTail(e))) {
		ty := xanT9cFtypeof(alHead(alTail(e)), env, gt)
		if alTruthy(ty) {
			return xanT9cListElements(alTail(alTail(e)), ty, env, gt)
		} else {
			return nil
		}
	} else if alTruthy(xanT9cBoolOpP(hlc)) {
		return alSym("bool")
	} else if alTruthy(xanT9cIntOpP(hlc)) {
		return alSym("i64")
	} else if alTruthy(xanT9cStrOpP(hlc)) {
		return alSym("str")
	} else if (alTruthy(xanT9cRingOpP(hlc)) &&
		pairp(alTail(e)) &&
		alTruthy(xanT9cAllI64P(alTail(e), env, gt))) {
		return alSym("i64")
	} else if ((xanProperListLen(e) == 2) && (alEqual(hlc, "car") || alEqual(hlc, "cdr"))) {
		rty := xanT9cFtypeof(alHead(alTail(e)), env, gt)
		if alEqual(hlc, "car") {
			return xanT9cCarTy(rty)
		} else {
			return xanT9cCdrTy(rty)
		}
	} else if ((xanProperListLen(e) == 3) && (alEqual(hlc, "at") || alEqual(hlc, "vec-ref"))) {
		return xanT9cVecElemTy(xanT9cFtypeof(alHead(alTail(e)), env, gt))
	} else if (alEq(hd, alSym("if")) && (xanProperListLen(e) == 4)) {
		a := xanT9cFtypeof(nth(2, e), env, gt)
		b := xanT9cFtypeof(nth(3, e), env, gt)
		if ((!(a == nil)) && (!(b == nil)) && alEqual(xanT9cLc(a), xanT9cLc(b))) {
			return a
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Result type of a call to a plain parametric def: its declared return type with every type parameter the
// argument types solve substituted in, or nil while one stays open, exactly as the compiler's `xa-tr-inst-ret`.
func xanT9cSigRet(sig any, args any, env any, gt any) any {
	if (!(xanProperListLen(args) == xanProperListLen(alAt(sig, 1)))) {
		return nil
	} else {
		u := xanT9cUnifyParams(alAt(sig, 1), args, alAt(sig, 0), map[any]any{}, env, gt)
		if (alHead(u) == nil) {
			return nil
		} else {
			rt := xanT9cSubstTy(alAt(sig, 2), alTail(u))
			if (alTruthy(xanT9cTypeExprP(rt)) && (xanT9cTyTvs(rt, alAt(sig, 0), nil) == nil)) {
				return rt
			} else {
				return nil
			}
		}
	}
}

// Lowercase names of the type variables of `tvs` a type expression mentions, so a constraint carried by a
// container element is checked and an unsolved parameter is detected.
func xanT9cTyTvs(ty any, tvs any, acc any) any {
	if alTruthy(xanNameSymP(ty)) {
		if (alTruthy(xanT9cMemberLcP(ty, tvs)) && (!(alTruthy(xanTypeMemberP(xanT9cLc(ty), acc))))) {
			return alCons(xanT9cLc(ty), acc)
		} else {
			return acc
		}
	} else if (pairp(ty) && alTruthy(xanProperListP(ty))) {
		return xanT9cTyTvsList(ty, tvs, acc)
	} else {
		return acc
	}
}

// Component walk of `xan-t9c-ty-tvs`.
func xanT9cTyTvsList(xs any, tvs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xanT9cTyTvsList(alTail(xs), tvs, xanT9cTyTvs(alHead(xs), tvs, acc))
	}
}

// Bind type variables by matching one declared type against one inferred type, position by position, keeping
// the first binding of each variable. Unknown components and shape mismatches bind nothing, so a type the
// resolver cannot see through leaves its parameter unsolved and the call fails closed.
func xanT9cUnifyTy(pty any, aty any, tvs any, bm any) any {
	if (aty == nil) {
		return alCons(true, bm)
	} else if (symbolp(pty) && (!(pty == nil)) && alTruthy(xanT9cMemberLcP(pty, tvs))) {
		lc := xanT9cLc(pty)
		if (alHas(bm, lc) && (!(alEqual(xanT9cTyKey(alGet(bm, lc)), xanT9cTyKey(aty))))) {
			return alCons(nil, "Inconsistent type arguments at a parameter position")
		} else if alHas(bm, lc) {
			return alCons(true, bm)
		} else {
			return alCons(true, alPut(bm, lc, aty))
		}
	} else if symbolp(pty) {
		return alCons(true, bm)
	} else if (pairp(pty) &&
		alTruthy(xanProperListP(pty)) &&
		pairp(aty) &&
		alTruthy(xanProperListP(aty)) &&
		(xanProperListLen(pty) == xanProperListLen(aty)) &&
		symbolp(alHead(pty)) &&
		symbolp(alHead(aty)) &&
		alEqual(xanT9cLc(alHead(pty)), xanT9cLc(alHead(aty)))) {
		return xanT9cUnifyTyList(alTail(pty), alTail(aty), tvs, bm)
	} else {
		return alCons(true, bm)
	}
}

// Component walk of `xan-t9c-unify-ty`.
func xanT9cUnifyTyList(ps any, as any, tvs any, bm any) any {
	if ((ps == nil) || (as == nil)) {
		return alCons(true, bm)
	} else {
		return xanLetOk(
			(b1(xanT9cUnifyTy(alHead(ps), alHead(as), tvs, bm)))(),
			xanT9cUnifyTyList(alTail(ps), alTail(as), tvs, b1),
		)
	}
}

// Unify every declared parameter type of a signature with the inferred type of its argument.
func xanT9cUnifyParams(ps any, args any, tvs any, bm any, env any, gt any) any {
	if ((ps == nil) || (args == nil)) {
		return alCons(true, bm)
	} else {
		return xanLetOk(
			(b1(xanT9cUnifyTy(xanT9cParamType(alHead(ps)), xanT9cFtypeof(alHead(args), env, gt), tvs, bm)))(),
			xanT9cUnifyParams(alTail(ps), alTail(args), tvs, b1, env, gt),
		)
	}
}

// Extract the declared type from a typed `(name ty)` or inline-refined `(name ty pred)` parameter, or nil.
func xanT9cParamType(p any) any {
	if (pairp(p) &&
		alTruthy(xanProperListP(p)) &&
		symbolp(alHead(p)) &&
		alTruthy(func() any {
			n := xanProperListLen(p)
			return ((n == 2) || (n == 3))
		}())) {
		return nth(1, p)
	} else {
		return nil
	}
}

// Match declared parameter types against inferred argument types, binding each type variable consistently.
// A parameter typed at a bare type variable must have an argument whose modelled type is known, exactly as
// before; a parameter typed at a container of type variables is unified structurally, so `(xs (list a))`
// solves `a` from a `(list i64)` argument and an unseen shape simply leaves the variable unsolved.
func xanT9cSolveLoop(ps any, args any, env any, gt any, tvs any, bm any, gname any) any {
	if ((ps == nil) || (args == nil)) {
		return alCons(true, bm)
	} else {
		pty := xanT9cParamType(alHead(ps))
		if (symbolp(pty) && (!(pty == nil)) && alTruthy(xanT9cMemberLcP(pty, tvs))) {
			tvlc := xanT9cLc(pty)
			aty := xanT9cTypeof(alHead(args), env, gt)
			if (aty == nil) {
				return xanErrCat("Cannot infer the concrete type of an argument to constrained generic ", gname)
			} else if (alHas(bm, tvlc) && (!(alEqual(xanT9cTyKey(alGet(bm, tvlc)), xanT9cTyKey(aty))))) {
				return xanErrCat("Inconsistent type arguments for constrained generic ", gname)
			} else {
				return xanT9cSolveLoop(alTail(ps), alTail(args), env, gt, tvs, alPut(bm, tvlc, aty), gname)
			}
		} else if (xanT9cTyTvs(pty, tvs, nil) == nil) {
			return xanT9cSolveLoop(alTail(ps), alTail(args), env, gt, tvs, bm, gname)
		} else {
			u := xanT9cUnifyTy(pty, xanT9cFtypeof(alHead(args), env, gt), tvs, bm)
			if (alHead(u) == nil) {
				return xanErrCat("Inconsistent type arguments for constrained generic ", gname)
			} else {
				return xanT9cSolveLoop(alTail(ps), alTail(args), env, gt, tvs, alTail(u), gname)
			}
		}
	}
}

// True when `tylc` implements every trait in `tr-list`.
func xanT9cHasAllImpls(trList any, tylc any, implset any) any {
	if (trList == nil) {
		return true
	} else if (!(alHas(implset, xanT9cImplKey(alHead(trList), tylc)))) {
		return nil
	} else {
		return xanT9cHasAllImpls(alTail(trList), tylc, implset)
	}
}

// Order a solved binding into header order, checking every solution implements every trait bound on it.
func xanT9cOrderSol(tvs any, trs any, bm any, gt any, gname any, acc any) any {
	if (tvs == nil) {
		return alCons(true, reverse(acc))
	} else if (!(alHas(bm, xanT9cLc(alHead(tvs))))) {
		return xanErrCat("Unresolved type parameter in call to constrained generic ", gname)
	} else if (!(alTruthy(xanT9cHasAllImpls(
		alHead(trs),
		xanT9cTyKey(alGet(bm, xanT9cLc(alHead(tvs)))),
		xanT9cGtImplset(gt),
	)))) {
		return xanErrCat("Missing impl for the type argument of constrained generic ", gname)
	} else {
		return xanT9cOrderSol(
			alTail(tvs),
			alTail(trs),
			bm,
			gt,
			gname,
			alCons(alGet(bm, xanT9cLc(alHead(tvs))), acc),
		)
	}
}

// Solve a constrained generic's type variables from the inferred argument types at one call site.
func xanT9cSolve(g any, args any, env any, gt any) any {
	if (!(xanProperListLen(args) == xanProperListLen(alAt(g, 5)))) {
		return xanErrCat("Arity mismatch calling constrained generic ", alStr(alAt(g, 1)))
	} else {
		return xanLetOk(
			(bm(xanT9cSolveLoop(alAt(g, 5), args, env, gt, alAt(g, 2), map[any]any{}, alStr(alAt(g, 1)))))(),
			xanT9cOrderSol(alAt(g, 2), alAt(g, 3), bm, gt, alStr(alAt(g, 1)), nil),
		)
	}
}

// A map's annotation can solve a type argument without making a map a supported trait receiver.
func xanT9cParamEvidenceP(ty any, mts any) any {
	return alOr(
		xanT9cEnvTypeP(ty, mts),
		func() any {
			return alAnd(
				alEqual(xanT9cTyHead(ty), "map"),
				func() any {
					return alAnd(
						(xanProperListLen(ty) == 3),
						func() any {
							return alAnd(xanT9cEnvTypeP(nth(1, ty), mts), func() any { return xanT9cEnvTypeP(nth(2, ty), mts) })
						},
					)
				},
			)
		},
	)
}

// Type environment of a typed or refined parameter list, holding the modelled types and the containers of
// modelled types resolution can read an element back out of.
func xanT9cParamEnv(ps any, env any, mts any) any {
	if (ps == nil) {
		return env
	} else {
		p := alHead(ps)
		pty := xanT9cParamType(p)
		return xanT9cParamEnv(
			alTail(ps),
			func() any {
				if ((!(pty == nil)) && alTruthy(xanT9cParamEvidenceP(pty, mts))) {
					return alPut(env, xanT9cLc(alHead(p)), pty)
				} else if (pairp(p) && symbolp(alHead(p))) {
					return alDel(env, xanT9cLc(alHead(p)))
				} else if symbolp(p) {
					return alDel(env, xanT9cLc(p))
				} else {
					return env
				}
			}(),
			mts,
		)
	}
}

// Map each parameter whose declared type mentions type variables to those variables, so a trait or generic
// call inside a generic body is checked against the constraints the header declares, element reads included:
// a `(list a)` parameter carries `a` exactly as the compiler's template copy types `(car xs)` as `a`.
func xanT9cParamTvenv(ps any, tvs any, env any) any {
	if (ps == nil) {
		return env
	} else {
		p := alHead(ps)
		pty := xanT9cParamType(p)
		ptvs := xanT9cTyTvs(pty, tvs, nil)
		return xanT9cParamTvenv(
			alTail(ps),
			tvs,
			func() any { if ((!(ptvs == nil)) && pairp(p) && symbolp(alHead(p))) { return alPut(env, xanT9cLc(alHead(p)), ptvs) }; return env }(),
		)
	}
}

// Constraint map of a generic header, pairing each type variable with the list of traits it must satisfy.
func xanT9cCmap(tvs any, trs any, acc any) any {
	if ((tvs == nil) || (trs == nil)) {
		return acc
	} else {
		return xanT9cCmap(alTail(tvs), alTail(trs), alPut(acc, xanT9cLc(alHead(tvs)), alHead(trs)))
	}
}

// Drop every parameter name from an environment so an inner binder is never read with an outer type.
func xanT9cDropParams(ps any, env any) any {
	if (ps == nil) {
		return env
	} else {
		p := alHead(ps)
		return xanT9cDropParams(
			alTail(ps),
			func() any {
				if (pairp(p) && symbolp(alHead(p))) {
					return alDel(env, xanT9cLc(alHead(p)))
				} else if symbolp(p) {
					return alDel(env, xanT9cLc(p))
				} else {
					return env
				}
			}(),
		)
	}
}

// Forget every symbol a match pattern may bind, so a shadowed binder is never given a stale type.
func xanT9cDropPat(pat any, env any) any {
	if pairp(pat) {
		return xanT9cDropPat(alTail(pat), xanT9cDropPat(alHead(pat), env))
	} else if (symbolp(pat) && (!(pat == nil))) {
		return alDel(env, xanT9cLc(pat))
	} else {
		return env
	}
}

// Give every symbol a match pattern may bind the scrutinee's type-variable tags (or forget it when the scrutinee
// carries none), so a value destructured out of a tagged scrutinee keeps every constraint the scrutinee carries.
func xanT9cTagPat(pat any, tags any, env any) any {
	if (tags == nil) {
		return xanT9cDropPat(pat, env)
	} else if pairp(pat) {
		return xanT9cTagPat(alTail(pat), tags, xanT9cTagPat(alHead(pat), tags, env))
	} else if (symbolp(pat) && (!(pat == nil)) && (!(alEq(pat, true)))) {
		return alPut(env, xanT9cLc(pat), tags)
	} else {
		return env
	}
}

// A local binder may never shadow a trait method or constrained generic name: the call head would then be
// rewritten to a monomorphic target the binder was meant to hide.
func xanT9cCheckShadow(names any, gt any, ctx any) any {
	if (names == nil) {
		return alCons(true, nil)
	} else if (!symbolp(alHead(names))) {
		return xanT9cCheckShadow(alTail(names), gt, ctx)
	} else if alHas(xanT9cGtMmap(gt), xanT9cLc(alHead(names))) {
		return xanErrCat(
			"A binder may not shadow trait method ",
			alCat(alStr(alHead(names)), alCat(" in ", ctx)),
		)
	} else if alHas(xanT9cGtGmap(gt), xanT9cLc(alHead(names))) {
		return xanErrCat(
			"A binder may not shadow constrained generic ",
			alCat(alStr(alHead(names)), alCat(" in ", ctx)),
		)
	} else {
		return xanT9cCheckShadow(alTail(names), gt, ctx)
	}
}

// Names bound by a parameter list, used by the shadowing check.
func xanT9cParamNames(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xanT9cParamNames(
			alTail(ps),
			func() any {
				if (pairp(p) && symbolp(alHead(p))) {
					return alCons(alHead(p), acc)
				} else if symbolp(p) {
					return alCons(p, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Every symbol a pattern mentions, so a clause can never shadow a trait method name.
func xanT9cPatSyms(pat any, acc any) any {
	if pairp(pat) {
		return xanT9cPatSyms(alTail(pat), xanT9cPatSyms(alHead(pat), acc))
	} else if (symbolp(pat) && (!(pat == nil))) {
		return alCons(pat, acc)
	} else {
		return acc
	}
}

// An atom is rewritten only to refuse a trait method or generic used as a value, which has no monomorphic target.
func xanT9cRwAtom(e any, env any, gt any, ctx any) any {
	if (!symbolp(e)) {
		return alCons(true, e)
	} else if (e == nil) {
		return alCons(true, e)
	} else if alHas(env, xanT9cLc(e)) {
		return alCons(true, e)
	} else if alHas(xanT9cGtMmap(gt), xanT9cLc(e)) {
		return xanErrCat("Trait method used as a value: ", alCat(alStr(e), alCat(" in ", ctx)))
	} else if alHas(xanT9cGtGmap(gt), xanT9cLc(e)) {
		return xanErrCat("Constrained generic used as a value: ", alCat(alStr(e), alCat(" in ", ctx)))
	} else {
		return alCons(true, e)
	}
}

// Rewrite each element of a form list, preserving order.
func xanT9cRwItems(es any, env any, tvenv any, cmap any, gt any, ctx any, acc any) any {
	if (es == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xanLetOk(
			(x(xanT9cRw(alHead(es), env, tvenv, cmap, gt, ctx)))(),
			xanT9cRwItems(alTail(es), env, tvenv, cmap, gt, ctx, alCons(x, acc)),
		)
	}
}

// Deduplicated union of two lowercase type-variable tag lists.
func xanT9cTvsUnion(a any, b any) any {
	if (a == nil) {
		return b
	} else if alTruthy(xanTypeMemberP(alHead(a), b)) {
		return xanT9cTvsUnion(alTail(a), b)
	} else {
		return xanT9cTvsUnion(alTail(a), alCons(alHead(a), b))
	}
}

// Final expression of a non-empty body sequence, or nil when empty.
func xanT9cLastExpr(es any) any {
	if (es == nil) {
		return nil
	} else if (alTail(es) == nil) {
		return alHead(es)
	} else {
		return xanT9cLastExpr(alTail(es))
	}
}

// Propagate type-variable tags across `let`/`let*`/`par-let` bindings for expression-level constraint tracking.
func xanT9cTvsBinds(bs any, seq any, itv any, ctv any, gt any) any {
	if (bs == nil) {
		return ctv
	} else {
		b := alHead(bs)
		ut := func() any { if alTruthy(seq) { return ctv }; return itv }()
		if (!(pairp(b) && alTruthy(xanProperListP(b)) && (xanProperListLen(b) == 2))) {
			return xanT9cTvsBinds(alTail(bs), seq, itv, ctv, gt)
		} else {
			nm := func() any { if (pairp(alHead(b)) && alTruthy(xanProperListP(alHead(b))) && symbolp(alHead(alHead(b)))) { return alHead(alHead(b)) }; return alHead(b) }()
			tags := xanT9cTvsOf(nth(1, b), ut, gt)
			ntv := func() any {
				if (!symbolp(nm)) {
					return ctv
				} else if (tags == nil) {
					return alDel(ctv, xanT9cLc(nm))
				} else {
					return alPut(ctv, xanT9cLc(nm), tags)
				}
			}()
			return xanT9cTvsBinds(alTail(bs), seq, itv, ntv, gt)
		}
	}
}

// Give every binder of a `bind`/`mv-let` the same tag set, used when the producer is not a literal
// `(values ...)` and the pass cannot say which component reaches which binder.
func xanT9cTvsBindAll(ps any, tags any, env any) any {
	if (ps == nil) {
		return env
	} else {
		p := alHead(ps)
		nm := func() any {
			if (pairp(p) && symbolp(alHead(p))) {
				return alHead(p)
			} else if symbolp(p) {
				return p
			} else {
				return nil
			}
		}()
		return xanT9cTvsBindAll(
			alTail(ps),
			tags,
			func() any {
				if (nm == nil) {
					return env
				} else if (tags == nil) {
					return alDel(env, xanT9cLc(nm))
				} else {
					return alPut(env, xanT9cLc(nm), tags)
				}
			}(),
		)
	}
}

// Propagate positional `(values ...)` type-variable tags into `bind`/`mv-let` binders.
func xanT9cTvsBindVals(ps any, vs any, itv any, ctv any, gt any) any {
	if (ps == nil) {
		return ctv
	} else {
		p := alHead(ps)
		nm := func() any {
			if (pairp(p) && symbolp(alHead(p))) {
				return alHead(p)
			} else if symbolp(p) {
				return p
			} else {
				return nil
			}
		}()
		tags := func() any { if pairp(vs) { return xanT9cTvsOf(alHead(vs), itv, gt) }; return nil }()
		ntv := func() any {
			if (nm == nil) {
				return ctv
			} else if (tags == nil) {
				return alDel(ctv, xanT9cLc(nm))
			} else {
				return alPut(ctv, xanT9cLc(nm), tags)
			}
		}()
		return xanT9cTvsBindVals(
			alTail(ps),
			func() any { if pairp(vs) { return alTail(vs) }; return nil }(),
			itv,
			ntv,
			gt,
		)
	}
}

// Union of the type-variable tags of every expression in a list.
func xanT9cTvsItems(es any, tvenv any, gt any, acc any) any {
	if (es == nil) {
		return acc
	} else {
		return xanT9cTvsItems(alTail(es), tvenv, gt, xanT9cTvsUnion(xanT9cTvsOf(alHead(es), tvenv, gt), acc))
	}
}

// Union of the tags of every element of a form that is not a proper list with a symbol head (a call through a
// computed head such as `((lambda (w) w) x)`, or an improper list), walked to its final cdr.
func xanT9cTvsTree(e any, tvenv any, gt any, acc any) any {
	if pairp(e) {
		return xanT9cTvsTree(alTail(e), tvenv, gt, xanT9cTvsUnion(xanT9cTvsOf(alHead(e), tvenv, gt), acc))
	} else if (e == nil) {
		return acc
	} else {
		return xanT9cTvsUnion(xanT9cTvsOf(e, tvenv, gt), acc)
	}
}

// Union of type-variable tags produced across every clause of a `cond` expression: a clause's final body form, or
// the test itself for a body-less clause, which returns the test's own value.
func xanT9cTvsCond(cls any, tvenv any, gt any, acc any) any {
	if (cls == nil) {
		return acc
	} else {
		c := alHead(cls)
		return xanT9cTvsCond(
			alTail(cls),
			tvenv,
			gt,
			func() any {
				if (!(pairp(c) && alTruthy(xanProperListP(c)))) {
					return acc
				} else if (alTail(c) == nil) {
					return xanT9cTvsUnion(xanT9cTvsOf(alHead(c), tvenv, gt), acc)
				} else {
					return xanT9cTvsUnion(xanT9cTvsOf(xanT9cLastExpr(alTail(c)), tvenv, gt), acc)
				}
			}(),
		)
	}
}

// Union of type-variable tags produced across every clause body of a `case` expression.
func xanT9cTvsCase(cls any, tvenv any, gt any, acc any) any {
	if (cls == nil) {
		return acc
	} else {
		c := alHead(cls)
		return xanT9cTvsCase(
			alTail(cls),
			tvenv,
			gt,
			func() any { if (pairp(c) && alTruthy(xanProperListP(c)) && pairp(alTail(c))) { return xanT9cTvsUnion(xanT9cTvsOf(xanT9cLastExpr(alTail(c)), tvenv, gt), acc) }; return acc }(),
		)
	}
}

// Union of type-variable tags produced across every arm body of a `match` (or `recv-match`) expression, each arm read
// with its pattern binders carrying the scrutinee's tags `stags` (none for a received message).
func xanT9cTvsMatch(cls any, stags any, tvenv any, gt any, acc any) any {
	if (cls == nil) {
		return acc
	} else {
		c := alHead(cls)
		return xanT9cTvsMatch(
			alTail(cls),
			stags,
			tvenv,
			gt,
			func() any {
				if (pairp(c) && alTruthy(xanProperListP(c)) && pairp(alTail(c))) {
					ntv := xanT9cTagPat(alHead(c), stags, tvenv)
					return xanT9cTvsUnion(xanT9cTvsOf(xanT9cLastExpr(alTail(c)), ntv, gt), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Collect type-variable tags of the arguments passed at parameter positions whose declared type mentions one
// of the callee type variables in `gtvs`, the variables its return type is built from.
func xanT9cTvsGenRet(ps any, args any, gtvs any, tvenv any, gt any, acc any) any {
	if ((ps == nil) || (args == nil)) {
		return acc
	} else {
		pty := xanT9cParamType(alHead(ps))
		return xanT9cTvsGenRet(
			alTail(ps),
			alTail(args),
			gtvs,
			tvenv,
			gt,
			func() any { if (xanT9cTyTvs(pty, gtvs, nil) == nil) { return acc }; return xanT9cTvsUnion(xanT9cTvsOf(alHead(args), tvenv, gt), acc) }(),
		)
	}
}

// Compute all caller type variables an expression can evaluate to, closing constraint laundering. Binding forms carry
// tags into their binders (`let`/`let*`/`par-let`, `bind`/`mv-let` over any producer, nested non-literal ones
// included, `match` binders destructured out of a tagged scrutinee, `lambda` bodies), branching forms union their
// arms, and a trait method or generic whose declared result is concrete carries none, nor does a total builtin of any
// argument type with a fixed scalar result (`xan-t9c-poly-scalar-builtin-p`). Every other call or form
// (containers such as `list`, `vec`, `pvec`, `vec-make`, `vec-set`, `append`, `reverse`, `pvec-push`, `pvec-set`,
// accessors, helpers, closures and calls through a computed head) conservatively keeps the union of the tags of all
// its subexpressions, so no wrapper can silently drop a constraint.
func xanT9cTvsOf(e any, tvenv any, gt any) any {
	if ((tvenv == nil) || (alLen(tvenv) == 0)) {
		return nil
	} else if (symbolp(e) && (!(e == nil))) {
		return alMapGetOr(tvenv, xanT9cLc(e), nil)
	} else if (!pairp(e)) {
		return nil
	} else if (!(alTruthy(xanProperListP(e)) && symbolp(alHead(e)))) {
		return xanT9cTvsTree(e, tvenv, gt, nil)
	} else {
		hd := alHead(e)
		hlc := xanT9cLc(alHead(e))
		if (alEq(hd, alSym("quote")) || alEq(hd, alSym("__xa_vec_lit")) || alEq(hd, alSym("__xan_float"))) {
			return nil
		} else if (alEq(hd, alSym("if")) && (xanProperListLen(e) == 4)) {
			return xanT9cTvsUnion(xanT9cTvsOf(nth(2, e), tvenv, gt), xanT9cTvsOf(nth(3, e), tvenv, gt))
		} else if alEq(hd, alSym("cond")) {
			return xanT9cTvsCond(alTail(e), tvenv, gt, nil)
		} else if (alEq(hd, alSym("case")) && (xanProperListLen(e) >= 2)) {
			return xanT9cTvsCase(alTail(alTail(e)), tvenv, gt, nil)
		} else if (alEq(hd, alSym("match")) && (xanProperListLen(e) >= 2)) {
			return xanT9cTvsMatch(alTail(alTail(e)), xanT9cTvsOf(alHead(alTail(e)), tvenv, gt), tvenv, gt, nil)
		} else if alEq(hd, alSym("recv-match")) {
			return xanT9cTvsMatch(alTail(e), nil, tvenv, gt, nil)
		} else if ((alEq(hd, alSym("progn")) || alEq(hd, alSym("with-arena"))) && pairp(alTail(e))) {
			return xanT9cTvsOf(xanT9cLastExpr(alTail(e)), tvenv, gt)
		} else if alEq(hd, alSym("values")) {
			return xanT9cTvsItems(alTail(e), tvenv, gt, nil)
		} else if ((alEq(hd, alSym("let")) || alEq(hd, alSym("let*")) || alEq(hd, alSym("par-let"))) &&
			(xanProperListLen(e) >= 3) &&
			alTruthy(xanProperListP(alHead(alTail(e))))) {
			return xanT9cTvsOf(
				xanT9cLastExpr(alTail(alTail(e))),
				xanT9cTvsBinds(alHead(alTail(e)), alEq(hd, alSym("let*")), tvenv, tvenv, gt),
				gt,
			)
		} else if ((alEq(hd, alSym("bind")) || alEq(hd, alSym("mv-let"))) &&
			(xanProperListLen(e) >= 4) &&
			alTruthy(xanProperListP(alHead(alTail(e))))) {
			prod := nth(2, e)
			vs := func() any { if (pairp(prod) && alTruthy(xanProperListP(prod)) && alEq(alHead(prod), alSym("values"))) { return alTail(prod) }; return nil }()
			base := xanT9cDropParams(alHead(alTail(e)), tvenv)
			ntv := func() any { if (vs == nil) { return xanT9cTvsBindAll(alHead(alTail(e)), xanT9cTvsOf(prod, tvenv, gt), base) }; return xanT9cTvsBindVals(alHead(alTail(e)), vs, tvenv, base, gt) }()
			return xanT9cTvsOf(xanT9cLastExpr(alTail(alTail(alTail(e)))), ntv, gt)
		} else if (alEq(hd, alSym("lambda")) &&
			(xanProperListLen(e) >= 3) &&
			alTruthy(xanProperListP(alHead(alTail(e))))) {
			return xanT9cTvsOf(xanT9cLastExpr(alTail(alTail(e))), xanT9cDropParams(alHead(alTail(e)), tvenv), gt)
		} else if alHas(xanT9cGtMmap(gt), hlc) {
			trec := alGet(xanT9cGtTraits(gt), alGet(xanT9cGtMmap(gt), hlc))
			mrec := xanT9cFindMethod(alAt(trec, 2), hlc)
			if ((!(mrec == nil)) && (xanT9cTyTvs(alAt(mrec, 2), []any{alAt(trec, 1)}, nil) == nil)) {
				return nil
			} else {
				return xanT9cTvsItems(alTail(e), tvenv, gt, nil)
			}
		} else if alHas(xanT9cGtGmap(gt), hlc) {
			g := alGet(xanT9cGtGmap(gt), hlc)
			gr := xanT9cGret(g, xanT9cGtMts(gt))
			rtvs := xanT9cTyTvs(gr, alAt(g, 2), nil)
			if (gr == nil) {
				return xanT9cTvsItems(alTail(e), tvenv, gt, nil)
			} else if (rtvs == nil) {
				return nil
			} else {
				return xanT9cTvsGenRet(alAt(g, 5), alTail(e), rtvs, tvenv, gt, nil)
			}
		} else if alHas(xanT9cGtSmap(gt), hlc) {
			sig := alGet(xanT9cGtSmap(gt), hlc)
			rtvs := xanT9cTyTvs(alAt(sig, 2), alAt(sig, 0), nil)
			if (rtvs == nil) {
				return nil
			} else {
				return xanT9cTvsGenRet(alAt(sig, 1), alTail(e), rtvs, tvenv, gt, nil)
			}
		} else if ((!(alHas(tvenv, hlc))) &&
			alHas(xanT9cGtRmap(gt), hlc) &&
			alTruthy(func() any {
				rty := alGet(xanT9cGtRmap(gt), hlc)
				return ((!(rty == nil)) && (!alTruthy(xanT9cDynamicAnnP(rty))))
			}())) {
			return nil
		} else if ((alEqual(hlc, "get") || alEqual(hlc, "map-get")) &&
			(!(alHas(tvenv, hlc))) &&
			(!(alHas(xanT9cGtRmap(gt), hlc)))) {
			return nil
		} else if (alTruthy(xanT9cPolyScalarBuiltinP(hlc)) &&
			(!(alHas(tvenv, hlc))) &&
			(!(alHas(xanT9cGtRmap(gt), hlc)))) {
			return nil
		} else {
			return xanT9cTvsItems(e, tvenv, gt, nil)
		}
	}
}

// Total builtins that accept a value of any type and return a fixed scalar type, so their result never carries a
// caller type variable.
func xanT9cPolyScalarBuiltinP(hlc any) any {
	return alOr(
		xat9LengthP(hlc),
		func() any {
			return alOr(xat9PredicateP(hlc), func() any { return alEqual(hlc, "str") })
		},
	)
}

// True when every caller type variable in `tvs` declares trait `trlc` in `cmap`.
func xanT9cTvsHaveTraitP(tvs any, trlc any, cmap any) any {
	if (tvs == nil) {
		return true
	} else if (!(alTruthy(xanTypeMemberP(trlc, alMapGetOr(cmap, alHead(tvs), nil))))) {
		return nil
	} else {
		return xanT9cTvsHaveTraitP(alTail(tvs), trlc, cmap)
	}
}

// True when every caller type variable in `tvs` declares every trait required in `req-trs`.
func xanT9cTvsHaveAllP(tvs any, reqTrs any, cmap any) any {
	if (reqTrs == nil) {
		return true
	} else if (!(alTruthy(xanT9cTvsHaveTraitP(tvs, alHead(reqTrs), cmap)))) {
		return nil
	} else {
		return xanT9cTvsHaveAllP(tvs, alTail(reqTrs), cmap)
	}
}

// Every trait bound the callee type variables of one parameter position carry, so a constraint required
// through a container element is demanded of the caller exactly as one required directly is.
func xanT9cTvsBounds(ptvs any, gCmap any, acc any) any {
	if (ptvs == nil) {
		return acc
	} else {
		return xanT9cTvsBounds(alTail(ptvs), gCmap, xanAppendFast(acc, alMapGetOr(gCmap, alHead(ptvs), nil)))
	}
}

// Verify that every argument carrying a caller type variable satisfies all trait bounds of the callee generic,
// at a bare type-variable parameter and at a container of them alike, and reject a caller type variable passed
// at a concrete (non-`any`) parameter that mentions no callee type variable.
func xanT9cCheckGenArgs(ps any, args any, g any, tvenv any, cmap any, gt any, ctx any) any {
	if ((ps == nil) || (args == nil)) {
		return alCons(true, nil)
	} else {
		pty := xanT9cParamType(alHead(ps))
		ptvs := xanT9cTyTvs(pty, alAt(g, 2), nil)
		if (ptvs == nil) {
			epty := xat9ExpandAnn(pty, alAt(gt, 11), map[any]any{})
			if ((!(pty == nil)) &&
				(!alTruthy(xanT9cDynamicAnnP(epty))) &&
				(!(xanT9cTvsOf(alHead(args), tvenv, gt) == nil)) &&
				(!(alTruthy(xanT9cArgMixedOkP(epty, alHead(args), tvenv, gt))))) {
				return xanErrCat(
					"Unconstrained call to constrained generic ",
					alCat(alStr(alAt(g, 1)), alCat(" (caller type variable at concrete parameter) in ", ctx)),
				)
			} else {
				return xanT9cCheckGenArgs(alTail(ps), alTail(args), g, tvenv, cmap, gt, ctx)
			}
		} else {
			argTvs := xanT9cTvsOf(alHead(args), tvenv, gt)
			gCmap := xanT9cCmap(alAt(g, 2), alAt(g, 3), map[any]any{})
			reqTrs := xanT9cTvsBounds(ptvs, gCmap, nil)
			if (!(alTruthy(xanT9cTvsHaveAllP(argTvs, reqTrs, cmap)))) {
				return xanErrCat(
					"Unconstrained call to constrained generic ",
					alCat(alStr(alAt(g, 1)), alCat(" in ", ctx)),
				)
			} else {
				return xanT9cCheckGenArgs(alTail(ps), alTail(args), g, tvenv, cmap, gt, ctx)
			}
		}
	}
}

// Rewrite let/let*/par-let bindings, extending the type environment with each binder's declared or inferred type.
// A parallel `let` or `par-let` reads both environments from the entry scope, so one binder never sees another's tag.
func xanT9cRwBinds(bs any, cmap any, gt any, ctx any, seq any, ienv any, itv any, cenv any, ctv any, acc any) any {
	if (bs == nil) {
		return alCons(true, []any{reverse(acc), cenv, ctv})
	} else {
		b := alHead(bs)
		ue := func() any { if alTruthy(seq) { return cenv }; return ienv }()
		ut := func() any { if alTruthy(seq) { return ctv }; return itv }()
		if (!(pairp(b) && alTruthy(xanProperListP(b)) && (xanProperListLen(b) == 2))) {
			return alCons(nil, alCat("Malformed let binding in ", ctx))
		} else {
			return xanLetOk(
				(iv(xanT9cRw(nth(1, b), ue, ut, cmap, gt, ctx)))(),
				func() any {
					nm := func() any { if (pairp(alHead(b)) && alTruthy(xanProperListP(alHead(b))) && symbolp(alHead(alHead(b)))) { return alHead(alHead(b)) }; return alHead(b) }()
					dty := func() any { if (pairp(alHead(b)) && alTruthy(xanProperListP(alHead(b))) && (xanProperListLen(alHead(b)) == 2)) { return nth(1, alHead(b)) }; return nil }()
					ty := func() any {
						if alTruthy(xanT9cEnvTypeP(dty, xanT9cGtMts(gt))) {
							return dty
						} else if (!(dty == nil)) {
							return nil
						} else {
							return xanT9cFtypeof(nth(1, b), ue, gt)
						}
					}()
					tvs := xanT9cTvsOf(nth(1, b), ut, gt)
					if (!symbolp(nm)) {
						return alCons(nil, alCat("Malformed let binder in ", ctx))
					} else if (alHas(xanT9cGtMmap(gt), xanT9cLc(nm)) || alHas(xanT9cGtGmap(gt), xanT9cLc(nm))) {
						return xanErrCat("A let binder may not shadow a trait method or constrained generic: ", alStr(nm))
					} else {
						return xanT9cRwBinds(
							alTail(bs),
							cmap,
							gt,
							ctx,
							seq,
							ienv,
							itv,
							func() any { if alTruthy(xanT9cEnvTypeP(ty, xanT9cGtMts(gt))) { return alPut(cenv, xanT9cLc(nm), ty) }; return alDel(cenv, xanT9cLc(nm)) }(),
							func() any { if (!(tvs == nil)) { return alPut(ctv, xanT9cLc(nm), tvs) }; return alDel(ctv, xanT9cLc(nm)) }(),
							alCons([]any{alHead(b), iv}, acc),
						)
					}
				}(),
			)
		}
	}
}

// Rewrite a let/let*/par-let form under the environment its own binders establish.
func xanT9cRwLet(e any, env any, tvenv any, cmap any, gt any, ctx any) any {
	return xanLetOk(
		(br(
			xanT9cRwBinds(
				alHead(alTail(e)),
				cmap,
				gt,
				ctx,
				alEq(alHead(e), alSym("let*")),
				env,
				tvenv,
				env,
				tvenv,
				nil,
			),
		))(),
		xanLetOk(
			(bod(xanT9cRwItems(alTail(alTail(e)), alAt(br, 1), alAt(br, 2), cmap, gt, ctx, nil)))(),
			alCons(true, alCons(alHead(e), alCons(alAt(br, 0), bod))),
		),
	)
}

// Rewrite a `bind`/`mv-let` form, rejecting shadowed trait/generic names and updating binder environments.
func xanT9cRwBind(e any, env any, tvenv any, cmap any, gt any, ctx any) any {
	ps := alHead(alTail(e))
	prod := nth(2, e)
	return xanLetOk(
		(_s(xanT9cCheckShadow(xanT9cParamNames(ps, nil), gt, ctx)))(pr(xanT9cRw(prod, env, tvenv, cmap, gt, ctx))),
		func() any {
			vs := func() any { if (pairp(prod) && alTruthy(xanProperListP(prod)) && alEq(alHead(prod), alSym("values"))) { return alTail(prod) }; return nil }()
			nenv := xanT9cParamEnv(ps, env, xanT9cGtMts(gt))
			ntv := func() any { if (vs == nil) { return xanT9cTvsBindAll(ps, xanT9cTvsOf(prod, tvenv, gt), xanT9cDropParams(ps, tvenv)) }; return xanT9cTvsBindVals(ps, vs, tvenv, xanT9cDropParams(ps, tvenv), gt) }()
			return xanLetOk(
				(bod(xanT9cRwItems(alTail(alTail(alTail(e))), nenv, ntv, cmap, gt, ctx, nil)))(),
				alCons(true, alCons(alHead(e), alCons(ps, alCons(pr, bod)))),
			)
		}(),
	)
}

// Rewrite a lambda, typing its parameters and shadowing any outer binder of the same name.
func xanT9cRwLambda(e any, env any, tvenv any, cmap any, gt any, ctx any) any {
	return xanLetOk(
		(_s(xanT9cCheckShadow(xanT9cParamNames(alHead(alTail(e)), nil), gt, ctx)))(
			tl(
				xanT9cRwItems(
					alTail(alTail(e)),
					xanT9cParamEnv(alHead(alTail(e)), env, xanT9cGtMts(gt)),
					xanT9cDropParams(alHead(alTail(e)), tvenv),
					cmap,
					gt,
					ctx,
					nil,
				),
			),
		),
		alCons(true, alCons(alHead(e), alCons(alHead(alTail(e)), tl))),
	)
}

// Rewrite each match clause body under an environment with the clause's pattern binders removed from the type
// environment and given the scrutinee's type-variable tags `stags` (`xan-t9c-tag-pat`).
func xanT9cRwClauses(cs any, stags any, env any, tvenv any, cmap any, gt any, ctx any, acc any) any {
	if (cs == nil) {
		return alCons(true, reverse(acc))
	} else {
		c := alHead(cs)
		if (!(pairp(c) && alTruthy(xanProperListP(c)))) {
			return xanT9cRwClauses(alTail(cs), stags, env, tvenv, cmap, gt, ctx, alCons(c, acc))
		} else {
			return xanLetOk(
				(_s(xanT9cCheckShadow(xanT9cPatSyms(alHead(c), nil), gt, ctx)))(
					bod(
						xanT9cRwItems(
							alTail(c),
							xanT9cDropPat(alHead(c), env),
							xanT9cTagPat(alHead(c), stags, tvenv),
							cmap,
							gt,
							ctx,
							nil,
						),
					),
				),
				xanT9cRwClauses(
					alTail(cs),
					stags,
					env,
					tvenv,
					cmap,
					gt,
					ctx,
					alCons(alCons(alHead(c), bod), acc),
				),
			)
		}
	}
}

// Rewrite each case clause body, leaving every clause key untouched: a key is matched literally, never called.
func xanT9cRwCaseClauses(cs any, env any, tvenv any, cmap any, gt any, ctx any, acc any) any {
	if (cs == nil) {
		return alCons(true, reverse(acc))
	} else {
		c := alHead(cs)
		if (!(pairp(c) && alTruthy(xanProperListP(c)))) {
			return xanT9cRwCaseClauses(alTail(cs), env, tvenv, cmap, gt, ctx, alCons(c, acc))
		} else {
			return xanLetOk(
				(bod(xanT9cRwItems(alTail(c), env, tvenv, cmap, gt, ctx, nil)))(),
				xanT9cRwCaseClauses(alTail(cs), env, tvenv, cmap, gt, ctx, alCons(alCons(alHead(c), bod), acc)),
			)
		}
	}
}

// Rewrite a case form; its clause keys are data, so rewriting one would silently change which branch matches.
func xanT9cRwCase(e any, env any, tvenv any, cmap any, gt any, ctx any) any {
	return xanLetOk(
		(sc(xanT9cRw(alHead(alTail(e)), env, tvenv, cmap, gt, ctx)))(cs(xanT9cRwCaseClauses(alTail(alTail(e)), env, tvenv, cmap, gt, ctx, nil))),
		alCons(true, alCons(alHead(e), alCons(sc, cs))),
	)
}

// Rewrite a match form, keeping its patterns verbatim; a `match` arm's binders carry the scrutinee's tags.
func xanT9cRwMatch(e any, env any, tvenv any, cmap any, gt any, ctx any) any {
	return xanLetOk(
		(sc(xanT9cRw(alHead(alTail(e)), env, tvenv, cmap, gt, ctx)))(
			cs(
				xanT9cRwClauses(
					alTail(alTail(e)),
					func() any { if alEq(alHead(e), alSym("match")) { return xanT9cTvsOf(alHead(alTail(e)), tvenv, gt) }; return nil }(),
					env,
					tvenv,
					cmap,
					gt,
					ctx,
					nil,
				),
			),
		),
		alCons(true, alCons(alHead(e), alCons(sc, cs))),
	)
}

// Resolve a trait method call to its lowered impl function, failing closed on arity, constraint, and impl gaps.
func xanT9cRwTraitCall(e any, env any, tvenv any, cmap any, gt any, ctx any) any {
	m := alHead(e)
	mlc := xanT9cLc(alHead(e))
	trlc := alGet(xanT9cGtMmap(gt), mlc)
	trec := alGet(xanT9cGtTraits(gt), trlc)
	mrec := xanT9cFindMethod(alAt(trec, 2), mlc)
	args := alTail(e)
	if (!(xanProperListLen(args) == xanProperListLen(alAt(mrec, 1)))) {
		return xanErrCat("Trait method call arity mismatch for ", alCat(alStr(m), alCat(" in ", ctx)))
	} else if (!(alTruthy(xanT9cTvsHaveTraitP(xanT9cTvsOf(alHead(args), tvenv, gt), trlc, cmap)))) {
		return xanErrCat("Unconstrained trait method call: ", alCat(alStr(m), alCat(" in ", ctx)))
	} else {
		rty := xanT9cTypeof(alHead(args), env, gt)
		tvlc := xanT9cLc(alAt(trec, 1))
		if (rty == nil) {
			return xanErrCat(
				"Unconstrained trait method call (receiver type unknown): ",
				alCat(alStr(m), alCat(" in ", ctx)),
			)
		} else if (!(alHas(xanT9cGtImplset(gt), xanT9cImplKey(trlc, xanT9cTyKey(rty))))) {
			return xanErrCat(
				"Missing impl for trait method call ",
				alCat(alStr(m), alCat(" at type ", xanT9cTyKey(rty))),
			)
		} else {
			return xanLetOk(
				(_r(
					xanT9cCheckRecvArgs(
						alAt(mrec, 1),
						args,
						tvlc,
						rty,
						trlc,
						env,
						tvenv,
						cmap,
						gt,
						alCat(alStr(m), alCat(" in ", ctx)),
					),
				))(as(xanT9cRwItems(args, env, tvenv, cmap, gt, ctx, nil))),
				alCons(true, alCons(xanT9cImplName(trlc, xanT9cTyKey(rty), mlc), as)),
			)
		}
	}
}

// Every argument at a parameter the trait declares at its own type variable is a receiver: each must carry
// the same modelled type and the same trait constraint, so one impl is selected for all of them exactly as
// the compiler's own check copy demands. Non-receiver parameters declaring a concrete (non-`any`) type reject
// arguments carrying a caller type variable.
func xanT9cCheckRecvArgs(ps any, args any, tvlc any, rty any, trlc any, env any, tvenv any, cmap any, gt any, what any) any {
	if ((ps == nil) || (args == nil)) {
		return alCons(true, nil)
	} else if (!(symbolp(xanT9cParamType(alHead(ps))) && alEqual(xanT9cLc(xanT9cParamType(alHead(ps))), tvlc))) {
		pty := xanT9cParamType(alHead(ps))
		argTvs := xanT9cTvsOf(alHead(args), tvenv, gt)
		if ((!(pty == nil)) && (!(xanT9cTyTvs(pty, []any{alSym(tvlc)}, nil) == nil))) {
			if (!(alTruthy(xanT9cTvsHaveTraitP(argTvs, trlc, cmap)))) {
				return xanErrCat("Unconstrained trait method call: ", what)
			} else {
				return xanT9cCheckRecvArgs(alTail(ps), alTail(args), tvlc, rty, trlc, env, tvenv, cmap, gt, what)
			}
		} else if ((!(pty == nil)) &&
			alTruthy(func() any {
				epty := xat9ExpandAnn(pty, alAt(gt, 11), map[any]any{})
				return ((!alTruthy(xanT9cDynamicAnnP(epty))) &&
					(!(argTvs == nil)) &&
					(!(alTruthy(xanT9cArgMixedOkP(epty, alHead(args), tvenv, gt)))))
			}())) {
			return xanErrCat(
				"Unconstrained trait method call (caller type variable at concrete parameter): ",
				what,
			)
		} else {
			return xanT9cCheckRecvArgs(alTail(ps), alTail(args), tvlc, rty, trlc, env, tvenv, cmap, gt, what)
		}
	} else if (!(alTruthy(xanT9cTvsHaveTraitP(xanT9cTvsOf(alHead(args), tvenv, gt), trlc, cmap)))) {
		return xanErrCat("Unconstrained trait method call: ", what)
	} else if (!(alTruthy(func() any {
		aty := xanT9cTypeof(alHead(args), env, gt)
		return (((!(aty == nil)) && alEqual(xanT9cTyKey(aty), xanT9cTyKey(rty))) ||
			((alHead(args) == nil) && alEqual(xanT9cTyKey(rty), "bool")))
	}()))) {
		return xanErrCat("Inconsistent receiver types in trait method call ", what)
	} else {
		return xanT9cCheckRecvArgs(alTail(ps), alTail(args), tvlc, rty, trlc, env, tvenv, cmap, gt, what)
	}
}

// Resolve a call to a constrained generic into the monomorphic instance its argument types select,
// after checking that any caller type variable passed in satisfies the callee's trait bounds.
func xanT9cRwGenericCall(e any, env any, tvenv any, cmap any, gt any, ctx any) any {
	g := alGet(xanT9cGtGmap(gt), xanT9cLc(alHead(e)))
	return xanLetOk(
		(sol(xanT9cSolve(g, alTail(e), env, gt)))(
			_ck(xanT9cCheckGenArgs(alAt(g, 5), alTail(e), g, tvenv, cmap, gt, ctx)),
			as(xanT9cRwItems(alTail(e), env, tvenv, cmap, gt, ctx, nil)),
		),
		alCons(true, alCons(xanT9cInstName(alAt(g, 1), sol), as)),
	)
}

// Rewrite one expression, resolving every trait method call and constrained generic call to a monomorphic target.
func xanT9cRw(e any, env any, tvenv any, cmap any, gt any, ctx any) any {
	if (!pairp(e)) {
		return xanT9cRwAtom(e, env, gt, ctx)
	} else if (!alTruthy(xanProperListP(e))) {
		return alCons(true, e)
	} else if (!symbolp(alHead(e))) {
		return xanT9cRwItems(e, env, tvenv, cmap, gt, ctx, nil)
	} else if (alEq(alHead(e), alSym("quote")) ||
		alEq(alHead(e), alSym("__xa_vec_lit")) ||
		alEq(alHead(e), alSym("__xan_float"))) {
		return alCons(true, e)
	} else if ((alEq(alHead(e), alSym("let")) ||
			alEq(alHead(e), alSym("let*")) ||
			alEq(alHead(e), alSym("par-let"))) &&
		(xanProperListLen(e) >= 3) &&
		alTruthy(xanProperListP(alHead(alTail(e))))) {
		return xanT9cRwLet(e, env, tvenv, cmap, gt, ctx)
	} else if ((alEq(alHead(e), alSym("bind")) || alEq(alHead(e), alSym("mv-let"))) &&
		(xanProperListLen(e) >= 4) &&
		alTruthy(xanProperListP(alHead(alTail(e))))) {
		return xanT9cRwBind(e, env, tvenv, cmap, gt, ctx)
	} else if (alEq(alHead(e), alSym("lambda")) &&
		(xanProperListLen(e) >= 3) &&
		alTruthy(xanProperListP(alHead(alTail(e))))) {
		return xanT9cRwLambda(e, env, tvenv, cmap, gt, ctx)
	} else if ((alEq(alHead(e), alSym("match")) || alEq(alHead(e), alSym("recv-match"))) &&
		(xanProperListLen(e) >= 2)) {
		return xanT9cRwMatch(e, env, tvenv, cmap, gt, ctx)
	} else if (alEq(alHead(e), alSym("case")) && (xanProperListLen(e) >= 2)) {
		return xanT9cRwCase(e, env, tvenv, cmap, gt, ctx)
	} else if alHas(xanT9cGtMmap(gt), xanT9cLc(alHead(e))) {
		return xanT9cRwTraitCall(e, env, tvenv, cmap, gt, ctx)
	} else if alHas(xanT9cGtGmap(gt), xanT9cLc(alHead(e))) {
		return xanT9cRwGenericCall(e, env, tvenv, cmap, gt, ctx)
	} else {
		return xanT9cRwItems(e, env, tvenv, cmap, gt, ctx, nil)
	}
}

// Rewrite trait/generic calls inside inline parameter refinement predicates `(name ty pred)`.
func xanT9cRwParams(ps any, env any, tvenv any, cmap any, gt any, ctx any, acc any) any {
	if (ps == nil) {
		return alCons(true, reverse(acc))
	} else {
		p := alHead(ps)
		if (pairp(p) && alTruthy(xanProperListP(p)) && (xanProperListLen(p) == 3) && symbolp(alHead(p))) {
			return xanLetOk(
				(pr(xanT9cRw(nth(2, p), env, tvenv, cmap, gt, ctx)))(),
				xanT9cRwParams(
					alTail(ps),
					env,
					tvenv,
					cmap,
					gt,
					ctx,
					alCons([]any{alHead(p), nth(1, p), pr}, acc),
				),
			)
		} else {
			return xanT9cRwParams(alTail(ps), env, tvenv, cmap, gt, ctx, alCons(p, acc))
		}
	}
}

// Rewrite a def's contract/body forms, binding `result` to the return type only inside `ensures` clauses.
func xanT9cRwDefBody(es any, env any, tvenv any, cmap any, gt any, ctx any, retTy any, retTvs any, acc any) any {
	if (es == nil) {
		return alCons(true, reverse(acc))
	} else {
		e := alHead(es)
		isEns := alAnd(
			pairp(e),
			func() any {
				return alAnd(
					xanProperListP(e),
					func() any {
						return (symbolp(alHead(e)) && alEqual(xanT9cLc(alHead(e)), "ensures"))
					},
				)
			},
		)
		eEnv := func() any { if (alTruthy(isEns) && alTruthy(xanT9cEnvTypeP(retTy, xanT9cGtMts(gt)))) { return alPut(env, "result", retTy) }; return env }()
		eTv := func() any { if (alTruthy(isEns) && (!(retTvs == nil))) { return alPut(tvenv, "result", retTvs) }; return tvenv }()
		return xanLetOk(
			(r(xanT9cRw(e, eEnv, eTv, cmap, gt, ctx)))(),
			xanT9cRwDefBody(alTail(es), env, tvenv, cmap, gt, ctx, retTy, retTvs, alCons(r, acc)),
		)
	}
}

// Rewrite a def tail starting after params: preserve `-> RetType` (rewriting inline refinement preds with `result`),
// preserve any capability annotation, and rewrite contracts and body forms.
func xanT9cRwTail(tl any, env any, tvenv any, cmap any, gt any, ctx any, retTvs any) any {
	hasRet := alAnd(
		pairp(tl),
		func() any {
			return alAnd(xanArrowSymP(alHead(tl)), func() any { return pairp(alTail(tl)) })
		},
	)
	rt := func() any { if alTruthy(hasRet) { return alHead(alTail(tl)) }; return nil }()
	mts := xanT9cGtMts(gt)
	isRef := alAnd(hasRet, func() any { return xanT9cRetRefP(rt, nil, mts) })
	rbase := func() any { if alTruthy(hasRet) { return xanT9cRetBase(rt, nil, mts) }; return nil }()
	rest1 := func() any { if alTruthy(hasRet) { return alTail(alTail(tl)) }; return tl }()
	rEnv := func() any { if alTruthy(xanT9cEnvTypeP(rbase, mts)) { return alPut(env, "result", rbase) }; return env }()
	rTv := func() any { if (!(retTvs == nil)) { return alPut(tvenv, "result", retTvs) }; return tvenv }()
	return xanLetOk(
		(rt2(
			func() any {
				if alTruthy(isRef) {
					return xanLetOk(
						(pr(xanT9cRw(alHead(alTail(rt)), rEnv, rTv, cmap, gt, ctx)))(),
						alCons(true, []any{alHead(rt), pr}),
					)
				} else {
					return alCons(true, rt)
				}
			}(),
		))(bd(xanT9cRwDefBody(rest1, env, tvenv, cmap, gt, ctx, rbase, retTvs, nil))),
		alCons(true, func() any { if alTruthy(hasRet) { return alCons(alHead(tl), alCons(rt2, bd)) }; return bd }()),
	)
}

// Emit the lowered functions of one impl block in the order its trait declares them, carrying the trait's
// contracts ahead of the impl's own so every obligation of the trait is proved at the concrete type.
func xanT9cEmitImpl(ms any, trlc any, tylc any, implmeth any, gt any, acc any) any {
	if (ms == nil) {
		return alCons(true, reverse(acc))
	} else {
		r := alGet(implmeth, xanT9cMethKey(trlc, tylc, xanT9cLc(alAt(alHead(ms), 0))))
		nm := alAt(r, 5)
		env := xanT9cParamEnv(alAt(r, 1), map[any]any{}, xanT9cGtMts(gt))
		ctx := alCat("impl method ", alStr(nm))
		return xanLetOk(
			(_s(xanT9cCheckShadow(xanT9cParamNames(alAt(r, 1), nil), gt, ctx)))(
				cs(xanT9cRwDefBody(alAt(r, 3), env, map[any]any{}, map[any]any{}, gt, ctx, alAt(r, 2), nil, nil)),
				bd(xanT9cRwItems(alAt(r, 4), env, map[any]any{}, map[any]any{}, gt, ctx, nil)),
			),
			xanT9cEmitImpl(
				alTail(ms),
				trlc,
				tylc,
				implmeth,
				gt,
				alCons(alCons(alSym("def"), alCons(nm, alCons(alAt(r, 1), alCons(alSym("->"), alCons(alAt(r, 2), xanAppendFast(cs, bd)))))), acc),
			),
		)
	}
}

// Emit one monomorphic instance of a constrained generic at a concrete type tuple.
func xanT9cEmitInst(g any, tys any, gt any) any {
	tymap := xanT9cBindTymap(alAt(g, 2), tys, map[any]any{})
	nm := xanT9cInstName(alAt(g, 1), tys)
	ps0 := xanT9cSubstParams(alAt(g, 5), tymap, nil, xanT9cGtMts(gt))
	env := xanT9cParamEnv(ps0, map[any]any{}, xanT9cGtMts(gt))
	tvenv := xanT9cParamTvenv(alAt(g, 5), alAt(g, 2), map[any]any{})
	cmap := xanT9cCmap(alAt(g, 2), alAt(g, 3), map[any]any{})
	gret := xanT9cGret(g, xanT9cGtMts(gt))
	retTvs := xanT9cTyTvs(gret, alAt(g, 2), nil)
	ctx := alCat("constrained generic instance ", alStr(nm))
	return xanLetOk(
		(_s(xanT9cCheckShadow(xanT9cParamNames(ps0, nil), gt, ctx)))(
			ps(xanT9cRwParams(ps0, env, tvenv, cmap, gt, ctx, nil)),
			tl(
				xanT9cRwTail(
					xanT9cSubstTail(alAt(g, 6), tymap, alAt(g, 2), xanT9cGtMts(gt)),
					env,
					tvenv,
					cmap,
					gt,
					ctx,
					retTvs,
				),
			),
		),
		alCons(true, alCons(alAt(g, 0), alCons(func() any { if (alAt(g, 4) == nil) { return nm }; return alCons(nm, alAt(g, 4)) }(), alCons(ps, tl)))),
	)
}

// Emit every instance a constrained generic needs, one per concrete type tuple of its constraints.
func xanT9cEmitInsts(g any, tuples any, gt any, acc any) any {
	if (tuples == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xanLetOk(
			(i(xanT9cEmitInst(g, alHead(tuples), gt)))(),
			xanT9cEmitInsts(g, alTail(tuples), gt, alCons(i, acc)),
		)
	}
}

// Rewrite an ordinary def in place so its parameter refinements, contracts, and body call lowered targets.
func xanT9cEmitDef(f any, gt0 any) any {
	gt := xanT9cMaskGt(gt0, alHead(alTail(f)))
	ctx := alCat("function ", alStr(xanT9cHdrName(alHead(alTail(f)))))
	env := xanT9cParamEnv(nth(2, f), map[any]any{}, xanT9cGtMts(gt))
	return xanLetOk(
		(_s(xanT9cCheckShadow(xanT9cParamNames(nth(2, f), nil), gt, ctx)))(
			ps(xanT9cRwParams(nth(2, f), env, map[any]any{}, map[any]any{}, gt, ctx, nil)),
			tl(xanT9cRwTail(alTail(alTail(alTail(f))), env, map[any]any{}, map[any]any{}, gt, ctx, nil)),
		),
		alCons(true, alCons(alHead(f), alCons(alHead(alTail(f)), alCons(ps, tl)))),
	)
}

// Remove one definition's own type parameter names from the modelled-type set.
func xanT9cMaskMts(names any, mts any) any {
	if (!pairp(names)) {
		return mts
	} else if alTruthy(xanNameSymP(alHead(names))) {
		return xanT9cMaskMts(alTail(names), alDel(mts, xanT9cLc(alHead(names))))
	} else if (pairp(alHead(names)) && symbolp(alHead(alHead(names))) && (!(alHead(alHead(names)) == nil))) {
		return xanT9cMaskMts(alTail(names), alDel(mts, xanT9cLc(alHead(alHead(names)))))
	} else {
		return xanT9cMaskMts(alTail(names), mts)
	}
}

// Table of one definition: inside a parameterized def its own type variables shadow any declared type of
// the same name, so `(def (id a) ((x a)) -> a x)` never reads `a` as a declared struct and selects its impl.
func xanT9cMaskGt(gt any, hdr any) any {
	if (!(pairp(hdr) && alTruthy(xanProperListP(hdr)) && pairp(alTail(hdr)))) {
		return gt
	} else {
		return []any{
			alAt(gt, 0),
			alAt(gt, 1),
			alAt(gt, 2),
			alAt(gt, 3),
			alAt(gt, 4),
			alAt(gt, 5),
			alAt(gt, 6),
			alAt(gt, 7),
			xanT9cMaskMts(alTail(hdr), xanT9cGtMts(gt)),
			alAt(gt, 9),
			alAt(gt, 10),
			alAt(gt, 11),
		}
	}
}

// Rewrite one top-level form at a time, replacing trait and impl blocks and constrained generics with lowerings.
func xanT9cEmitLoop(forms any, gt any, acc any) any {
	if (forms == nil) {
		return alCons(true, reverse(acc))
	} else {
		f := alHead(forms)
		if (!(pairp(f) && alTruthy(xanProperListP(f)) && symbolp(alHead(f)))) {
			return xanT9cEmitLoop(alTail(forms), gt, alCons(f, acc))
		} else if alEq(alHead(f), alSym("trait")) {
			return xanT9cEmitLoop(alTail(forms), gt, acc)
		} else if (alEq(alHead(f), alSym("impl")) && alTruthy(xanT9cPimplFormP(f))) {
			return xanT9cEmitLoop(alTail(forms), gt, acc)
		} else if alEq(alHead(f), alSym("impl")) {
			trlc := xanT9cLc(alHead(alHead(alTail(f))))
			tylc := xanT9cTyKey(nth(1, alHead(alTail(f))))
			trec := alGet(xanT9cGtTraits(gt), trlc)
			return xanLetOk(
				(ds(xanT9cEmitImpl(alAt(trec, 2), trlc, tylc, xanT9cGtImplmeth(gt), gt, nil)))(),
				xanT9cEmitLoop(alTail(forms), gt, xanRevAppend(ds, acc)),
			)
		} else if (alTruthy(xanDefHeadP(alHead(f))) &&
			(xanProperListLen(f) >= 4) &&
			alTruthy(xanT9cConstrainedHdrP(alHead(alTail(f))))) {
			g := alGet(xanT9cGtGmap(gt), xanT9cLc(xanT9cHdrName(alHead(alTail(f)))))
			return xanLetOk(
				(_raw(xanT9cCheckGenericRaw(g, gt)))(is(xanT9cEmitInsts(g, alGet(xanT9cGtImap(gt), xanT9cLc(alAt(g, 1))), gt, nil))),
				xanT9cEmitLoop(alTail(forms), gt, xanRevAppend(is, acc)),
			)
		} else if (alTruthy(xanDefHeadP(alHead(f))) &&
			(xanProperListLen(f) >= 4) &&
			alTruthy(xanProperListP(nth(2, f)))) {
			return xanLetOk((nf(xanT9cEmitDef(f, gt)))(), xanT9cEmitLoop(alTail(forms), gt, alCons(nf, acc)))
		} else {
			return xanT9cEmitLoop(alTail(forms), gt, alCons(f, acc))
		}
	}
}

// Seed the return-type table from the program's plain defs, keeping every readable declared return type.
func xanT9cRmapDefs(keys any, defret any, rmap any) any {
	if (keys == nil) {
		return rmap
	} else {
		v := alGet(defret, alHead(keys))
		return xanT9cRmapDefs(
			alTail(keys),
			defret,
			alPut(rmap, alHead(keys), func() any { if alTruthy(xanT9cTypeExprP(v)) { return v }; return nil }()),
		)
	}
}

// Index the lowered impl functions with their concrete return types, so callers infer through a trait call.
func xanT9cRmapImpls(keys any, implmeth any, rmap any) any {
	if (keys == nil) {
		return rmap
	} else {
		r := alGet(implmeth, alHead(keys))
		return xanT9cRmapImpls(
			alTail(keys),
			implmeth,
			alPut(rmap, xanT9cLc(alAt(r, 5)), func() any { if alTruthy(xanT9cTypeExprP(alAt(r, 2))) { return alAt(r, 2) }; return nil }()),
		)
	}
}

// Index every monomorphic instance with its substituted return type.
func xanT9cRmapInsts(g any, tuples any, rmap any, mts any) any {
	if (tuples == nil) {
		return rmap
	} else {
		rt := xanT9cSubstTy(xanT9cGret(g, mts), xanT9cBindTymap(alAt(g, 2), alHead(tuples), map[any]any{}))
		return xanT9cRmapInsts(
			g,
			alTail(tuples),
			alPut(rmap, xanT9cLc(xanT9cInstName(alAt(g, 1), alHead(tuples))), func() any { if alTruthy(xanT9cTypeExprP(rt)) { return rt }; return nil }()),
			mts,
		)
	}
}

// Build the instance table of every constrained generic, bounding how many instances one program may demand.
func xanT9cBuildImap(gkeys any, gmap any, impltypes any, imap any, rmap any, total any, mts any) any {
	if (gkeys == nil) {
		return alCons(true, alCons(imap, rmap))
	} else {
		g := alGet(gmap, alHead(gkeys))
		return xanLetOk(
			(_c(xanT9cCheckConstraints(alAt(g, 3), impltypes, alAt(g, 1))))(),
			func() any {
				if (xanT9cTupleCount(alAt(g, 3), impltypes, 1, 64) > 64) {
					return alCons(nil, "Too many monomorphic instances of constrained generics (limit 64)")
				} else {
					tuples := xanT9cTuples(alAt(g, 3), impltypes)
					n := alWrap((total + xanProperListLen(tuples)))
					if (n > 64) {
						return alCons(nil, "Too many monomorphic instances of constrained generics (limit 64)")
					} else {
						return xanT9cBuildImap(
							alTail(gkeys),
							gmap,
							impltypes,
							alPut(imap, alHead(gkeys), tuples),
							xanT9cRmapInsts(g, tuples, rmap, mts),
							n,
							mts,
						)
					}
				}
			}(),
		)
	}
}

// Size of one generic's instance product, saturating at `cap` so a huge count is reported, never built.
func xanT9cTupleCount(trs any, impltypes any, acc any, cap_2 any) any {
	if (trs == nil) {
		return acc
	} else if (acc > cap_2) {
		return acc
	} else {
		return xanT9cTupleCount(
			alTail(trs),
			impltypes,
			alWrap((acc * xanProperListLen(xanT9cIntersectTypes(alHead(trs), impltypes)))),
			cap_2,
		)
	}
}

// Stable partition putting every trait declaration ahead of the rest of the program. Module flattening
// hoists whole modules above the top level, so without this a module's impl or constrained generic could be
// collected before the top-level trait it names. Traits keep their order among themselves, so a `:super`
// still has to name a trait declared before it.
func xanT9cTraitsFirst(forms any) any {
	return xanAppendFast(xanT9cPickTraits(forms, true, nil), xanT9cPickTraits(forms, nil, nil))
}

// One side of the trait partition: `want` selects the trait declarations, its negation everything else.
func xanT9cPickTraits(forms any, want any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		isTr := alAnd(
			pairp(alHead(forms)),
			func() any {
				return alAnd(
					xanProperListP(alHead(forms)),
					func() any {
						return (symbolp(alHead(alHead(forms))) && alEq(alHead(alHead(forms)), alSym("trait")))
					},
				)
			},
		)
		return xanT9cPickTraits(
			alTail(forms),
			want,
			func() any { if ((alTruthy(want) && alTruthy(isTr)) || ((want == nil) && (!alTruthy(isTr)))) { return alCons(alHead(forms), acc) }; return acc }(),
		)
	}
}

// Desugar Wave-T9C traits, impls, and constrained generics into ordinary verifiable functions, or fail closed.
// It runs after module flattening and thread expansion, so every trait, impl, method and constrained generic
// it sees already carries its module-qualified name and every threaded receiver is explicit. `nts` holds the newtypes
// over a modelled scalar, which carry impls on their own nominal key.
func xanT9cDesugar(forms0 any, nts any) any {
	if (!alTruthy(xanT9cPresentP(forms0))) {
		return alCons(true, forms0)
	} else {
		return xanLetOk(
			(forms1(alCons(true, forms0)))(),
			func() any {
				forms := xanT9cTraitsFirst(xanNormStructForms(forms1, nil))
				bad := xanT9cScanReserved([]any{forms})
				if (!(bad == nil)) {
					return xanErrCat("Reserved Wave-T9C name is not allowed in source: ", bad)
				} else {
					mts := xanT9cMts(forms, nts)
					sops := xanT9cSops(forms, map[any]any{})
					return xanLetOk(
						c(
							xanT9cCollectLoop(
								forms,
								map[any]any{},
								map[any]any{},
								map[any]any{},
								map[any]any{},
								map[any]any{},
								map[any]any{},
								map[any]any{},
								map[any]any{},
								mts,
							),
						)(),
						func() any {
							traits := alAt(c, 0)
							mmap := alAt(c, 1)
							gmap := alAt(c, 5)
							defret := alAt(c, 6)
							smap := alAt(c, 7)
							return xanLetOk(
								(pis(xanT9cCollectPimpls(forms, traits, nil)))(
									_po(xanT9cCheckPimplOverlap(pis, map[any]any{})),
									pst(
										xanT9cPimplFix(
											pis,
											xanT9cCollectDemand([]any{forms}, nil),
											traits,
											[]any{alAt(c, 2), alAt(c, 3), alAt(c, 4), 0, nil, nil, map[any]any{}},
											mts,
											xanT9cPimplDepthCap(),
										),
									),
								),
								func() any {
									implset := alAt(pst, 0)
									implmeth := alAt(pst, 1)
									impltypes := alAt(pst, 2)
									geninsts := reverse(alAt(pst, 5))
									return xanLetOk(
										(_c1(xanT9cCheckNameClashes(mapKeys(mmap), defret, "Trait method")))(
											_c2(xanT9cCheckNameClashes(mapKeys(gmap), defret, "Constrained generic")),
											_c3(xanT9cCheckNameClashes(mapKeys(mmap), gmap, "Trait method")),
											_c4(xanT9cCheckSuperImpls(mapKeys(traits), traits, impltypes, implset)),
											im(
												xanT9cBuildImap(
													mapKeys(gmap),
													gmap,
													impltypes,
													map[any]any{},
													xanT9cRmapSops(
														mapKeys(sops),
														sops,
														xanT9cRmapImpls(
															mapKeys(implmeth),
															implmeth,
															xanT9cRmapDefs(mapKeys(defret), defret, map[any]any{}),
														),
													),
													0,
													mts,
												),
											),
										),
										func() any {
											tsigs := xat9Signatures(forms, map[any]any{})
											aerr := xat9AliasError(tsigs)
											if alTruthy(aerr) {
												return alCons(nil, aerr)
											} else {
												gt := []any{
													traits,
													mmap,
													implset,
													implmeth,
													impltypes,
													gmap,
													alTail(im),
													alHead(im),
													mts,
													smap,
													xanT9cPmap(forms, map[any]any{}),
													tsigs,
												}
												return xanLetOk(
													(main(xanT9cEmitLoop(forms, gt, nil)))(gen(xanT9cEmitGeninsts(geninsts, gt, nil))),
													alCons(true, xanAppendFast(gen, main)),
												)
											}
										}(),
									)
								}(),
							)
						}(),
					)
				}
			}(),
		)
	}
}

// Carry the result types of the operations a struct or data declaration generates into the return-type
// table, never over a type a definition of the same name already supplied.
func xanT9cRmapSops(keys any, sops any, rmap any) any {
	if (keys == nil) {
		return rmap
	} else {
		return xanT9cRmapSops(
			alTail(keys),
			sops,
			func() any { if (alMapGetOr(rmap, alHead(keys), nil) == nil) { return alPut(rmap, alHead(keys), alGet(sops, alHead(keys))) }; return rmap }(),
		)
	}
}

// Prepare & audit parsed AST forms -> (cons t (vec smap dmap vmap defuns fnmap laws tsigs cg sopmap recursion tmap norm-amap allowed effects)) | (cons nil err)
func xanPrepareForms(rawForms0 any) any {
	return xanLetOk(rf(xanT21RefineDesugar(rawForms0))(), xanPrepareForms1(rf))
}

// Prepare & audit forms after the Wave-T21 refinement front end (see `xan-prepare-forms`).
func xanPrepareForms1(rawForms0 any) any {
	structForms := xanNormStructForms(rawForms0, nil)
	nts := xanT21aNominalScalars(structForms)
	return xanLetOk(
		t21af(xanT21aDesugar(structForms))(
			t18f(xanT18aDesugar(t21af)),
			nforms(func() any { if alTruthy(xanMnormNeededP(t18f, nil)) { return xanMnormEval(t18f, nil) }; return alCons(true, t18f) }()),
			flat(xanFlattenModules(nforms)),
			threaded(xanExpandThreadForms(flat)),
			t21f(func() any { if alTruthy(xat21HasDynP([]any{threaded})) { return xanT21DynDesugar(threaded, nforms, xanT18bComputeReach(threaded), nts) }; return alCons(true, threaded) }()),
			t18bf(xanT18bDesugar(t21f)),
			t15f(xanT15Desugar(t18bf)),
			forms(xanT9cDesugar(t15f, nts)),
			tav(xanCollectTypeArities(forms, map[any]any{}, map[any]any{}, nil, map[any]any{})),
			rr(xanT12CollectRefines(alAt(tav, 2), alAt(tav, 0), alAt(tav, 1), map[any]any{})),
			rawmap(xanT12InheritRefines(alAt(tav, 2), xanT12MaxRefDepth(), alTail(rr), alHead(rr))),
			_ar(xanT12CheckAliasRefines(alAt(tav, 2), alTail(rr), rawmap)),
			namap0(xanValidateAndNormAliases(alAt(tav, 2), alAt(tav, 0), alTail(rr))),
			normAmap(xanT12AttachRefines(alAt(tav, 2), rawmap, namap0, map[any]any{})),
			dv(
				xanCollectDecls(
					forms,
					alAt(tav, 0),
					normAmap,
					map[any]any{},
					nil,
					map[any]any{},
					map[any]any{},
					nil,
					map[any]any{},
					nil,
					map[any]any{},
					map[any]any{},
					map[any]any{},
				),
			),
		),
		func() any {
			tmap := alAt(tav, 0)
			smap := alAt(dv, 0)
			snames := alAt(dv, 1)
			dmap := alAt(dv, 2)
			vmap := alAt(dv, 3)
			defuns := alAt(dv, 4)
			fnmap := alAt(dv, 5)
			laws := alAt(dv, 6)
			effects := alAt(dv, 7)
			allowed := alAt(dv, 8)
			return xanLetOk(
				(_a1(xanAuditAllDefuns(defuns, allowed, effects, dmap, smap, vmap, tmap, normAmap)))(_a2(xanAuditAllLaws(laws, allowed, effects, dmap, smap, vmap, map[any]any{}, tmap, normAmap))),
				func() any {
					cg := xanBuildCg(defuns, fnmap, map[any]any{})
					recursion := xanCgScanTyped(defuns, cg, map[any]any{})
					return xanLetOk(
						(tsigs(xanBuildTsigs(defuns, smap, dmap, recursion, map[any]any{})))(),
						alCons(true, []any{
							smap,
							dmap,
							vmap,
							defuns,
							fnmap,
							laws,
							tsigs,
							cg,
							xanBuildSopmap(snames, smap, map[any]any{}),
							recursion,
							tmap,
							normAmap,
							allowed,
							effects,
						}),
					)
				}(),
			)
		}(),
	)
}

// Master Verification Entrypoint for parsed AST forms
// Returns (cons t (vec defun-cnt spec-cnt law-cnt vc-cnt cert-cnt)) | (cons nil err-msg)
func xanVerifyForms(rawForms any) any {
	return xanLetOk(
		p(xanPrepareForms(rawForms))(),
		func() any {
			smap := alAt(p, 0)
			dmap := alAt(p, 1)
			vmap := alAt(p, 2)
			defuns := alAt(p, 3)
			fnmap := alAt(p, 4)
			laws := alAt(p, 5)
			tsigs := alAt(p, 6)
			cg := alAt(p, 7)
			sopmap := alAt(p, 8)
			tmap := alAt(p, 10)
			normAmap := alAt(p, 11)
			return xanLetOk(
				(_cv(xanT12CheckCallVlens(defuns, fnmap)))(
					_ec(xanT12CheckEffCtorsIn(defuns, sopmap, vmap, smap, dmap, tsigs)),
					vd(
						xanVerifyAllDefuns(
							defuns,
							smap,
							dmap,
							vmap,
							fnmap,
							tsigs,
							cg,
							sopmap,
							alAt(p, 9),
							tmap,
							normAmap,
							0,
							0,
							0,
						),
					),
					vl(xanVerifyAllLaws(laws, smap, dmap, vmap, fnmap, tsigs, cg, sopmap, tmap, normAmap, 0, 0, 0)),
				),
				alCons(true, []any{
					xanProperListLen(defuns),
					alAt(vd, 0),
					alAt(vl, 0),
					alWrap((alAt(vd, 1) + alAt(vl, 1))),
					alWrap((alAt(vd, 2) + alAt(vl, 2))),
				}),
			)
		}(),
	)
}

// Parse an Alien source string with pure try-parse-lisp (failing closed on floats) and run full verification.
func xanVerifySource(src string) XanRespair {
	return xanLetOk(forms(xanParseLisp(src))(), xanVerifyForms(xanT18cEraseForms(forms, nil)))
}

