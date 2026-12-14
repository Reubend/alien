// [Alien pure view (go) | 259 fns, 0 structs | 3 effectful]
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

// Caps the monomorphization chain so mutually instantiating constrained generics fail closed instead of
// specializing forever.
func xaTrDepthCap() any {
	return 16
}

// Tests whether a character code is ASCII lowercase or a digit, the bytes a z-encoded component keeps verbatim
// (`z` itself excepted, which `xa-tr-zenc-loop` doubles).
func xaTrMangleOkP(c any) any {
	return (((c >= 97) && (c <= 122)) || ((c >= 48) && (c <= 57)))
}

// Lowercase hex digit of one nibble, the alphabet of the `z<hh>` byte escape.
func xaTrHexDigit(v any) any {
	return alSub("0123456789abcdef", v, (v + 1))
}

// Z-encodes a lowercased component byte by byte: `z` doubles to `zz`, `[a-y0-9]` is kept and any other byte
// becomes `z` plus its two hex digits. Decoding is left to right and unambiguous (a `z` is followed by `z` or by
// a hex digit), and the result never contains `_`, the separator of every generated name.
func xaTrZencLoop(s any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		c := alAt(s, i)
		return xaTrZencLoop(
			s,
			(i + 1),
			n,
			alCat(acc, func() any {
				if alEqual(c, 122) {
					return "zz"
				} else if alTruthy(xaTrMangleOkP(c)) {
					return alSub(s, i, (i + 1))
				} else {
					return alCat("z", alCat(xaTrHexDigit(alDiv(c, 16)), xaTrHexDigit((c - (16 * alDiv(c, 16))))))
				}
			}()),
		)
	}
}

// Lowercases a trait, type or method name and z-encodes it into one component of a generated name.
func xaTrZenc(s any) any {
	low := stringDowncase(s)
	return xaTrZencLoop(low, 0, alLen(low), "")
}

// Value of one lowercase hex digit of a `z<hh>` escape, or -1 for any other byte.
func xaTrHexVal(c any) any {
	if ((c >= 48) && (c <= 57)) {
		return (c - 48)
	} else if ((c >= 97) && (c <= 102)) {
		return (c - 87)
	} else {
		return -1
	}
}

// Decodes one z-encoded component left to right, the inverse of `xa-tr-zenc-loop` (`zz` is `z`, `z<hh>` the byte
// with those hex digits, any other byte itself); nil when the component is not a well-formed encoding.
func xaTrZdecLoop(s any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else if (!(alEqual(alAt(s, i), 122))) {
		return xaTrZdecLoop(s, (i + 1), n, alCat(acc, alSub(s, i, (i + 1))))
	} else if (((i + 1) < n) && alEqual(alAt(s, (i + 1)), 122)) {
		return xaTrZdecLoop(s, (i + 2), n, alCat(acc, "z"))
	} else if ((i + 2) >= n) {
		return nil
	} else {
		hi := xaTrHexVal(alAt(s, (i + 1)))
		lo := xaTrHexVal(alAt(s, (i + 2)))
		if ((hi < 0) || (lo < 0)) {
			return nil
		} else {
			return xaTrZdecLoop(s, (i + 3), n, alCat(acc, bytesByte(((hi * 16) + lo))))
		}
	}
}

// Returns the trait-name start offset in an impl helper (`__xat_impl_` -> 11) or parameterized-impl template
// (`__xat_bimpl_` -> 12), or 0 for any other symbol name.
func xaTrHelperTraitOff(nm any) any {
	if ((alLen(nm) > 11) &&
		alEqual(alAt(nm, 0), 95) &&
		alEqual(alAt(nm, 4), 116) &&
		alEqual(alSub(nm, 0, 11), "__xat_impl_")) {
		return 11
	} else if ((alLen(nm) > 12) &&
		alEqual(alAt(nm, 0), 95) &&
		alEqual(alAt(nm, 4), 116) &&
		alEqual(alSub(nm, 0, 12), "__xat_bimpl_")) {
		return 12
	} else {
		return 0
	}
}

// Trait an impl helper `__xat_impl_<trait>_<type>_<method>` or parameterized-impl template
// `__xat_bimpl_<trait>_<ctor>_<method>` implements a method of, decoded from the first component (`mz2ford` -> `m/ord`),
// or nil for any other name. Module privacy checks a helper reference as this trait (`xa-mod-priv-fail`).
func xaTrHelperTrait(nm any) any {
	off := xaTrHelperTraitOff(nm)
	if (off == 0) {
		return nil
	} else {
		e := stringFind(nm, "_", off)
		if (e <= off) {
			return nil
		} else {
			return xaTrZdecLoop(alSub(nm, off, e), 0, (e - off), "")
		}
	}
}

// Base name of a possibly module-qualified lowercase name: everything after the last `/`, the name itself when
// it carries no module prefix.
func xaTrBaseName(nm any) any {
	sl := xaModLastSlash(nm, 0, -1)
	if (sl < 0) {
		return nm
	} else {
		return alSub(nm, (sl + 1), alLen(nm))
	}
}

// Module a qualified lowercase name belongs to, or nil for an unqualified one.
func xaTrNameMod(nm any) any {
	sl := xaModLastSlash(nm, 0, -1)
	if (sl <= 0) {
		return nil
	} else {
		return alSub(nm, 0, sl)
	}
}

// Tests whether a declared trait or trait-method name is a plain name, or the `mod/name` form module flattening
// gives a declaration written inside `(module ...)`: one `/`, a valid module name before it and a non-empty base
// name after it. User source can spell neither (`xa-mod-rw-mem-name` rejects a `/` in a declared name), so this
// keeps a forged qualified name out of the trait table.
func xaTrQualNameOkP(nm any) any {
	sl := xaModLastSlash(nm, 0, -1)
	if alEqual(alLen(nm), 0) {
		return nil
	} else if (sl < 0) {
		return true
	} else if (alEqual(sl, 0) || alEqual(sl, (alLen(nm) - 1))) {
		return nil
	} else if (stringFind(alSub(nm, 0, sl), "/", 0) >= 0) {
		return nil
	} else {
		return xaModValidNameP(alSub(nm, 0, sl))
	}
}

// Builds the impl helper name `__xat_impl_<trait>_<type>_<method>` of the shared naming contract from an
// already-mangled type component, which is one z-encoded name for a named target and the `_`-joined components
// of the constructor and its arguments for a structured one (`list_i64`).
func xaTrImplNameC(tr any, comp any, m any) any {
	return alCat("__xat_impl_", alCat(xaTrZenc(tr), alCat("_", alCat(comp, alCat("_", xaTrZenc(xaTrBaseName(m)))))))
}

// Builds the impl helper name `__xat_impl_<trait>_<type>_<method>` of the shared naming contract. The method
// component is the trait's own base name: a trait declared inside `(module m ...)` names its methods `m/cmp`
// and an impl written inside another module defines them under its own prefix, while both describe the one
// method `cmp` of the one trait `m/Ord`, whose qualified name already keeps the helper apart from every other
// trait's.
func xaTrImplName(tr any, ty any, m any) any {
	return xaTrImplNameC(tr, xaTrZenc(ty), m)
}

// Name of the template definition one method of a parameterized impl lowers to. The template is an ordinary
// constrained generic over the impl's own type parameters, from which Pass B monomorphizes the
// `__xat_impl_<trait>_<target>_<method>` helper of each concrete target type it is asked for.
func xaTrBimplName(tr any, hcomp any, m any) any {
	return alCat("__xat_bimpl_", alCat(xaTrZenc(tr), alCat("_", alCat(hcomp, alCat("_", xaTrZenc(xaTrBaseName(m)))))))
}

// Tests whether a lowered name is a parameterized impl's method template. Pass B registers one as a
// constrained generic even when the impl constrains none of its type parameters, so an unconstrained blanket
// impl is monomorphized through the same worklist as a constrained one.
func xaTrBimplNameP(nm any) any {
	return ((!(nm == nil)) && (alLen(nm) > 12) && alEqual(alSub(nm, 0, 12), "__xat_bimpl_"))
}

// Appends one `_<component>` per concrete type argument of a monomorphized instance.
func xaTrSpecSfx(comps any, acc any) any {
	if (comps == nil) {
		return acc
	} else {
		return xaTrSpecSfx(alTail(comps), alCat(acc, alCat("_", alHead(comps))))
	}
}

// Builds the specialization name `<fn>__xat_<type>...` of the shared naming contract from the mangled
// components of its concrete type arguments.
func xaTrSpecName(fn any, comps any) any {
	return alCat(stringDowncase(fn), alCat("__xat", xaTrSpecSfx(comps, "")))
}

// Builds the name `<fn>__xat__chk` of a template's abstract check copy. Its empty first type component sets it
// apart from every specialization, whose components are never empty.
func xaTrChkName(fn any) any {
	return alCat(stringDowncase(fn), "__xat__chk")
}

// Primitive types a trait may be implemented for, alongside named struct and ADT types. `int` and `num` are the
// long-form spellings of the numeric builtins: an impl may target either, and a trait method signature or a
// specialization may name either. Each keys as itself, so `int` and `i64` never share one impl.
func xaTrPrimTypeP(s any) any {
	return xaStrIn(s, "i64", "f64", "str", "sym", "bool", "int", "num")
}

// Tests whether a type expression is a `(struct X)` reference, the spelling the alias expander gives a bare struct
// or ADT name inside an alias body.
func xaTrStructRefP(ty any) any {
	return (pairp(ty) &&
		symbolp(alHead(ty)) &&
		(!(alHead(ty) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(ty))), "struct") &&
		pairp(alTail(ty)) &&
		(alTail(alTail(ty)) == nil) &&
		symbolp(alHead(alTail(ty))) &&
		(!(alHead(alTail(ty)) == nil)))
}

// Returns the lowercase name of a named type expression (a `(struct X)` reference names `x`), or nil for compound
// and non-type shapes.
func xaTrTyname(ty any) any {
	if (ty == nil) {
		return nil
	} else if symbolp(ty) {
		return stringDowncase(alStr(ty))
	} else if alTruthy(xaTrStructRefP(ty)) {
		return stringDowncase(alStr(alHead(alTail(ty))))
	} else {
		return nil
	}
}

// Renders a type expression for an error message or for structural type comparison.
func xaTrTyShow(ty any) any {
	if (ty == nil) {
		return "?"
	} else if symbolp(ty) {
		return alStr(ty)
	} else if stringp(ty) {
		return ty
	} else {
		return formatSexp(ty)
	}
}

// Case-insensitive structural key of a type expression, the comparison used by every signature check. A
// `(struct X)` reference left by alias expansion keys as `x`, the type it names, and every structural record keys
// in its canonical field order, so two spellings of one record type share one key.
func xaTrTyKey(ty any) any {
	return stringDowncase(xaTrTyShow(xaTrUnstruct(xaTrRecCanon(ty), nil)))
}

// Canonical spelling of a type expression: every `(record ...)` inside it with its fields sorted by key label
// (`&open`, its row variable and `!record` kept, via Feature B's `xa-rec-sort-raw`); the identity when none.
func xaTrRecCanon(ty any) any {
	if alTruthy(xaTrHasRecP([]any{ty})) {
		return xaRecSortRaw(ty)
	} else {
		return ty
	}
}

// Explicit-stack test for a `record` / `!record` head anywhere inside a type expression.
func xaTrHasRecP(stk any) any {
	if (stk == nil) {
		return nil
	} else if (pairp(alHead(stk)) == nil) {
		return xaTrHasRecP(alTail(stk))
	} else if alTruthy(xaRecTypeP(alHead(stk))) {
		return true
	} else {
		return xaTrHasRecP(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))))
	}
}

// Replaces every `(struct X)` reference inside a type expression with `X` itself, unless `X` is one of the type
// variables `tvs` in scope (there the reference is what keeps the struct apart from the variable).
func xaTrUnstruct(ty any, tvs any) any {
	if (pairp(ty) == nil) {
		return ty
	} else if alTruthy(xaTrStructRefP(ty)) {
		if alTruthy(xaStrInListP(stringDowncase(alStr(alHead(alTail(ty)))), tvs)) {
			return ty
		} else {
			return alHead(alTail(ty))
		}
	} else {
		return xaTrUnstructList(ty, tvs, nil)
	}
}

// Spine walk of `xa-tr-unstruct`, preserving a dotted tail.
func xaTrUnstructList(xs any, tvs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(xs) == nil) {
		return xaTrRevOnto(acc, xs)
	} else {
		return xaTrUnstructList(alTail(xs), tvs, alCons(xaTrUnstruct(alHead(xs), tvs), acc))
	}
}

// Canonical identity of an impl target type: the lowercase name of a named type, or the structural key of a
// constructor application such as `(list i64)`. It keys the `i:` impl table and the `im:` method table, so a
// concrete impl and the call site that dispatches to it always agree on one spelling for one type.
func xaTrTyIdent(ty any) any {
	nm := xaTrTyname(ty)
	if (!(nm == nil)) {
		return nm
	} else if pairp(ty) {
		return xaTrTyKey(ty)
	} else {
		return nil
	}
}

// Mangled name component of a type expression: a named type gives its own z-encoding, and a constructor
// application joins the z-encoded head and arguments with `_`, so `(list i64)` reads `list_i64` and
// `(pair i64 str)` reads `pair_i64_str`. A `_` separator is the one byte a component may contain that a
// z-encoded name may not, so two types of different nesting could in principle share a component;
// `xa-tr-chk-impl-name-uniq` and `xa-tr-enqueue` compare the canonical owner key and reject that fail-closed,
// which keeps one generated helper from silently answering two targets. Records mangle in canonical field order,
// and the empty closed record `(record)` reads `record`. An argument no component spells gets one anyway
// (`xa-tr-ty-arg-comp`), so `(list (fn (i64) i64))` reads `list_fn_z28i64z29_i64`. Every `(struct X)` reference is
// read as `X` first, as `xa-tr-ty-key` reads it, so an alias-expanded `(fn ((struct Pt) i64) i64)` and the written
// `(fn (Pt i64) i64)` share one component. nil for a non-type shape.
func xaTrTyComp(ty any) any {
	return xaTrTyComp1(xaTrUnstruct(xaTrRecCanon(ty), nil))
}

// Worker of `xa-tr-ty-comp` over an already canonical type expression with no `(struct X)` reference.
func xaTrTyComp1(ty any) any {
	nm := xaTrTyname(ty)
	if (!(nm == nil)) {
		return xaTrZenc(nm)
	} else if (alTruthy(xaRecTypeP(ty)) && (alTail(ty) == nil)) {
		return xaTrZenc(stringDowncase(alStr(alHead(ty))))
	} else if (pairp(ty) &&
		alTruthy(xaProperListP(ty)) &&
		symbolp(alHead(ty)) &&
		(!(alHead(ty) == nil)) &&
		pairp(alTail(ty))) {
		return xaTrTyCompArgs(alTail(ty), xaTrZenc(alStr(alHead(ty))))
	} else {
		return nil
	}
}

// Appends one `_<component>` per type argument of a constructor application (`xa-tr-ty-arg-comp`).
func xaTrTyCompArgs(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else if ((pairp(xs) == nil) || (acc == nil)) {
		return nil
	} else {
		return xaTrTyCompArgs(alTail(xs), xaTrTyCompJoin(acc, xaTrTyArgComp(alHead(xs))))
	}
}

// Component of one constructor argument: its own (`xa-tr-ty-comp-1`), else the z-encoding of its printed form (`()`
// for nil) for a shape no component spells, such as a `fn` type's parameter list `(i64)`, `()` or
// `((list i64) str)`, a pure `()` effect set or a literal vector length. Printing is injective under the One Reader
// rule and the encoding holds no `_`, so no two such arguments share a component; a printed form can still meet a type
// name (`(i64)` and a struct named `|(i64)|`) or a `_` join, which the owner-key checks above and in
// `xa-trdyn-thunk` reject.
func xaTrTyArgComp(x any) any {
	c := xaTrTyComp1(x)
	if (!(c == nil)) {
		return c
	} else if (x == nil) {
		return xaTrZenc("()")
	} else {
		return xaTrZenc(formatSexp(x))
	}
}

// Joins one more mangled component onto a constructor's; a nil component (none since `xa-tr-ty-arg-comp`) propagates.
func xaTrTyCompJoin(acc any, c any) any {
	if (c == nil) {
		return nil
	} else {
		return alCat(acc, alCat("_", c))
	}
}

// Arity of a built-in impl target constructor, or -1 when the head names no built-in container. These are the
// container types a parameterized or structured impl may target besides the program's own generic types.
func xaTrCtorArity(h any) any {
	if alTruthy(xaStrIn(h, "list", "vec", "pvec", "?")) {
		return 1
	} else if alEqual(h, "pair") {
		return 2
	} else {
		return -1
	}
}

// Diagnostic for a structured impl target whose constructor is applied to the wrong number of arguments.
func xaTrCtorArityErr(h any, n any, tdisp any, tydisp any) any {
	panic(alCat("Impl error: target ", alCat(tydisp, alCat(" of trait ", alCat(tdisp, alCat(" applies ", alCat(h, alCat(" to ", alCat(alStr(n), " type arguments")))))))))
}

// Validates the constructor of a structured impl target: one of the built-in containers at its own arity, or a
// declared generic struct or ADT at its declared arity. A type seeded from a sibling interface publishes no
// arity, so any non-empty one is accepted there and the typechecker reports a wrong one.
func xaTrChkCtor(h any, n any, tdisp any, tydisp any, ctx any) any {
	a := xaTrCtorArity(h)
	hit := xaAvlGet(alCat("tyn:", h), ctx)
	if (a >= 0) {
		if alEqual(a, n) {
			return true
		} else {
			return xaTrCtorArityErr(h, n, tdisp, tydisp)
		}
	} else if (xaSbHasP(alCat("ty:", h), ctx) == nil) {
		panic(alCat("Impl error: unknown target constructor ", alCat(h, alCat(" in ", alCat(tydisp, alCat(" for trait ", tdisp))))))
	} else if ((hit == nil) || alEqual(alTail(hit), n)) {
		return true
	} else {
		return xaTrCtorArityErr(h, n, tdisp, tydisp)
	}
}

// Records the program's type aliases in the trait table when it has any: its own `(type ...)` declarations and the
// `__xa_type_meta` records of the sibling interface `xa-tr-seed-ctx` stashed, with the struct and ADT names they
// may not shadow. Pass A runs before the alias pass, so it expands trait signatures, impl signatures and field
// types with the same tables the alias pass then applies to the rest of the program.
func xaTrAliasEnv(forms any, ctx any) any {
	hit := xaAvlGet(" ?ifm", ctx)
	ifm := func() any { if (hit == nil) { return nil }; return alTail(hit) }()
	if (xaTaHasAliasP(forms, ifm) == nil) {
		return ctx
	} else {
		sdmap := xaTaCollectSdLoop(ifm, xaTaCollectSdLoop(forms, nil))
		tamap := alHead(xaTaCollectAliases(forms, sdmap, xaTaSeedMetas(ifm, sdmap, nil), nil))
		ctx1 := xaAvlPut(" ?ta", alCons(sdmap, tamap), ctx)
		return xaTrExpSeeded(xaAvlKeysStk([]any{ctx1}, nil), ctx1)
	}
}

// Re-reads every trait seeded from a sibling interface through the alias tables, so a sibling's signature written
// against an alias it exports compares like this unit's own (expansion is idempotent on expanded types).
func xaTrExpSeeded(ks any, ctx any) any {
	if (ks == nil) {
		return ctx
	} else {
		k := alHead(ks)
		hit := func() any { if (stringp(k) && (alLen(k) > 2) && alEqual(alSub(k, 0, 2), "t:")) { return xaAvlGet(k, ctx) }; return nil }()
		return xaTrExpSeeded(
			alTail(ks),
			func() any {
				if (hit == nil) {
					return ctx
				} else {
					rec := alTail(hit)
					return xaAvlPut(
						k,
						alCons(nth(0, rec), alCons(nth(1, rec), alCons(xaTrExpRecs(nth(2, rec), xaTrmpTrecTps(rec), ctx, nil), alTail(alTail(alTail(rec)))))),
						ctx,
					)
				}
			}(),
		)
	}
}

// Expands the type aliases of one type expression the trait passes compare, the type variables `tvs` in scope
// shadowing aliases of the same name, and unwraps the `(struct X)` references expansion writes. The identity
// when the program declares no alias.
func xaTrExpTy(ty any, tvs any, ctx any) any {
	ta := xaAvlGet(" ?ta", ctx)
	if ((ta == nil) || (ty == nil)) {
		return ty
	} else {
		return xaTrUnstruct(
			xaTaRwType(
				ty,
				xaTaTpsetSubmap(tvs, nil),
				alHead(alTail(ta)),
				alTail(alTail(ta)),
				xaTaTypeLim(0),
			),
			tvs,
		)
	}
}

// Expands the declared type of every `(name . type)` parameter pair.
func xaTrExpParams(ps any, tvs any, ctx any, acc any) any {
	if (pairp(ps) == nil) {
		return reverse(acc)
	} else {
		return xaTrExpParams(
			alTail(ps),
			tvs,
			ctx,
			alCons(alCons(alHead(alHead(ps)), xaTrExpTy(alTail(alHead(ps)), tvs, ctx)), acc),
		)
	}
}

// Re-reads a trait's method signatures after alias expansion (the trait parameter shadowing any alias of the same
// name), so call sites, impl checks and interface metadata all see the types the alias pass gives the program: a
// `(k Num)` parameter under `(type Num i64)` then accepts an `i64` argument as an ordinary function does. A
// defaulted method keeps its body in the eighth slot untouched: only its signature is expanded.
func xaTrExpRecs(recs any, tp any, ctx any, acc any) any {
	if (xaAvlGet(" ?ta", ctx) == nil) {
		return recs
	} else if (recs == nil) {
		return reverse(acc)
	} else {
		r := alHead(recs)
		tvs := func() any { if pairp(tp) { return tp }; return []any{tp} }()
		return xaTrExpRecs(
			alTail(recs),
			tp,
			ctx,
			alCons([]any{
				nth(0, r),
				nth(1, r),
				xaTrExpParams(nth(2, r), tvs, ctx, nil),
				xaTrExpTy(nth(3, r), tvs, ctx),
				nth(4, r),
				nth(5, r),
				xaNthSafe(6, r),
				xaNthSafe(7, r),
				xaNthSafe(8, r),
			}, acc),
		)
	}
}

// Lowercase names of the type parameters of a struct or ADT header `(Name a ...)`, nil for a plain name.
func xaTrHdrTvs(hdr any, acc any) any {
	if (pairp(hdr) == nil) {
		return reverse(acc)
	} else if (symbolp(alHead(hdr)) && (!(alHead(hdr) == nil))) {
		return xaTrHdrTvs(alTail(hdr), alCons(stringDowncase(alStr(alHead(hdr))), acc))
	} else {
		return xaTrHdrTvs(alTail(hdr), acc)
	}
}

// Tests whether any `!`-prefixed uniqueness or effect token appears inside a type expression.
func xaTrHasBangLoop(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (x == nil) {
			return xaTrHasBangLoop(rem)
		} else if symbolp(x) {
			if (alTruthy(xaSymBangP(x)) && (xaTrefEfftokP(x) == nil)) {
				return true
			} else {
				return xaTrHasBangLoop(rem)
			}
		} else if pairp(x) {
			return xaTrHasBangLoop(alCons(alHead(x), alCons(alTail(x), rem)))
		} else {
			return xaTrHasBangLoop(rem)
		}
	}
}

// Entry point of the `!unique` / `!effect` ban inside trait method parameter and return types.
func xaTrHasBangP(x any) any {
	return xaTrHasBangLoop([]any{x})
}

// Substitutes one type-parameter name with a concrete type inside a declared type expression.
func xaTrSubstTp(ty any, tp any, tysym any) any {
	if (tp == nil) {
		return xaTrmpSubstMode(ty, tysym)
	} else if (ty == nil) {
		return ty
	} else if symbolp(ty) {
		if alEqual(stringDowncase(alStr(ty)), tp) {
			return tysym
		} else {
			return ty
		}
	} else if pairp(ty) {
		return alCons(xaTrSubstTp1(alHead(ty), tp, tysym), xaTrSubstTp1(alTail(ty), tp, tysym))
	} else {
		return ty
	}
}

// Indirection keeping `xa-tr-subst-tp` free of non-tail direct self-recursion.
func xaTrSubstTp1(ty any, tp any, tysym any) any {
	return xaTrSubstTp(ty, tp, tysym)
}

// Substitutes a whole type-parameter environment inside a declared type expression.
func xaTrSubstEnv(ty any, tyenv any) any {
	if (ty == nil) {
		return ty
	} else if symbolp(ty) {
		hit := xaAvlGet(stringDowncase(alStr(ty)), tyenv)
		if (hit == nil) {
			return ty
		} else {
			return alTail(hit)
		}
	} else if pairp(ty) {
		return alCons(xaTrSubstOne(alHead(ty), tyenv), xaTrSubstOne(alTail(ty), tyenv))
	} else {
		return ty
	}
}

// Indirection keeping `xa-tr-subst-env` free of non-tail direct self-recursion.
func xaTrSubstOne(ty any, tyenv any) any {
	return xaTrSubstEnv(ty, tyenv)
}

// Flattens a `(!io !fs)` capability list into lowercase names for order-insensitive comparison.
func xaTrNormEffsLoop(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if pairp(xs) {
		return xaTrNormEffsLoop(alTail(xs), alCons(stringDowncase(alStr(alHead(xs))), acc))
	} else {
		return reverse(acc)
	}
}

// Normalizes the optional effect clause of a trait or impl method into a comparable name list.
func xaTrNormEffs(has any, raw any) any {
	if (has == nil) {
		return nil
	} else if symbolp(raw) {
		return []any{stringDowncase(alStr(raw))}
	} else {
		return xaTrNormEffsLoop(raw, nil)
	}
}

// Tests membership of one effect name inside a normalized clause.
func xaTrEffMemberP(e any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(e, alHead(xs)) {
		return true
	} else {
		return xaTrEffMemberP(e, alTail(xs))
	}
}

// Tests that every effect of the first clause appears in the second.
func xaTrEffSubsetP(as any, bs any) any {
	if (as == nil) {
		return true
	} else if alTruthy(xaTrEffMemberP(alHead(as), bs)) {
		return xaTrEffSubsetP(alTail(as), bs)
	} else {
		return nil
	}
}

// Compares two effect clauses as sets so declaration order never changes acceptance.
func xaTrEffSameP(as any, bs any) any {
	return alAnd(xaTrEffSubsetP(as, bs), func() any { return xaTrEffSubsetP(bs, as) })
}

// Validates one typed trait method parameter, returning `(name . type)`. A parameter may not be named `result`,
// the name a contract gives the return value: carried onto an impl, an `ensures` clause would read the argument.
func xaTrParseParam(p any, mdisp any, tdisp any) any {
	if (pairp(p) &&
		alTruthy(xaProperListP(p)) &&
		symbolp(alHead(p)) &&
		pairp(alTail(p)) &&
		(alTail(alTail(p)) == nil)) {
		if alEqual(stringDowncase(alStr(alHead(p))), "result") {
			panic(alCat("Trait error: method ", alCat(mdisp, alCat(" of trait ", alCat(tdisp, " may not name a parameter result (result names the return value in contracts)")))))
		} else {
			return alCons(stringDowncase(alStr(alHead(p))), nth(1, p))
		}
	} else {
		panic(alCat("Trait error: method ", alCat(mdisp, alCat(" of trait ", alCat(tdisp, " requires typed parameters ((x a) ...)")))))
	}
}

// Tests whether a parameter list binds the name `result`.
func xaTrParamsBindResultP(ps any) any {
	if (pairp(ps) == nil) {
		return nil
	} else if (symbolp(alHead(ps)) && alEqual(stringDowncase(alStr(alHead(ps))), "result")) {
		return true
	} else if (pairp(alHead(ps)) &&
		symbolp(alHead(alHead(ps))) &&
		alEqual(stringDowncase(alStr(alHead(alHead(ps)))), "result")) {
		return true
	} else {
		return xaTrParamsBindResultP(alTail(ps))
	}
}

// Collects and validates the typed parameter list of one trait method.
func xaTrParseParams(ps any, mdisp any, tdisp any, seen any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else if (pairp(ps) == nil) {
		panic(alCat("Trait error: method ", alCat(mdisp, alCat(" of trait ", alCat(tdisp, " has a malformed parameter list")))))
	} else {
		pr := xaTrParseParam(alHead(ps), mdisp, tdisp)
		_dup := func() any { if alTruthy(xaSbHasP(alHead(pr), seen)) { return func() any { panic(alCat("Trait error: duplicate parameter ", alCat(alHead(pr), alCat(" in method ", alCat(mdisp, alCat(" of trait ", tdisp)))))) }() }; return true }()
		return xaTrParseParams(alTail(ps), mdisp, tdisp, xaAvlPut(alHead(pr), true, seen), alCons(pr, acc))
	}
}

// Index of the first parameter declared with the trait's own type parameter: the dispatch position.
func xaTrDispIdx(ps any, tp any, i any) any {
	if (ps == nil) {
		return -1
	} else if alEqual(xaTrTyname(alTail(alHead(ps))), tp) {
		return i
	} else {
		return xaTrDispIdx(alTail(ps), tp, (i + 1))
	}
}

// Tests whether a lowercase name belongs to the language itself: a runtime builtin, a special form or definition
// keyword, a builtin type, a public embedded-stdlib helper, or a contract or declaration keyword. Calls resolve
// by head name, so a trait method so named would redirect every ordinary call of the builtin (in this unit and in
// every sibling seeded with the trait) to an impl of the trait author's choosing.
func xaTrBuiltinNameP(nm any) any {
	return alOr(
		(!(xaBuiltinInfo(nm) == nil)),
		func() any {
			return alOr(
				xaMacThreadBadHeadP(nm),
				func() any {
					return alOr(
						xaChkShapeSpecialP(nm),
						func() any {
							return alOr(
								xaBuiltinTypeNameP(nm),
								func() any {
									return alOr(
										xaPubStdNameP(nm),
										func() any {
											return xaStrIn(
												nm,
												"t",
												"nil",
												"result",
												"requires",
												"ensures",
												"decreases",
												"trait",
												"impl",
												"type",
												"extern-c",
												"export-c",
												"law",
												"bidi-law",
												"verify-theorem",
												"->",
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

// Tests whether a datum is a capability clause: a `!cap` symbol or a list headed by one.
func xaTrCapSpecP(x any) any {
	return alOr(
		xaSymBangP(x),
		func() any {
			return alAnd(pairp(x), func() any { return xaSymBangP(alHead(x)) })
		},
	)
}

// Validates the contract clauses that may follow a trait method's return type and effect clause: each must be a
// `(requires e)`, `(ensures e)` or `(decreases e ...)` form; anything else is a malformed effect clause.
func xaTrChkContracts(cs any, mdisp any, tdisp any) any {
	if (cs == nil) {
		return true
	} else if (pairp(cs) &&
		pairp(alHead(cs)) &&
		alTruthy(xaProperListP(alHead(cs))) &&
		symbolp(alHead(alHead(cs))) &&
		pairp(alTail(alHead(cs))) &&
		alTruthy(xaStrIn(stringDowncase(alStr(alHead(alHead(cs)))), "requires", "ensures", "decreases"))) {
		return xaTrChkContracts(alTail(cs), mdisp, tdisp)
	} else {
		panic(alCat("Trait error: method ", alCat(mdisp, alCat(" of trait ", alCat(tdisp, " has a malformed effect clause")))))
	}
}

// Validates one trait method form `(m ((x a) ...) -> R [!eff] [(requires ...) (ensures ...) ...])` into
// `(mlow mdisp params ret effs dispatch-index contracts)`. The method name may not contain `/`, take a reserved
// `__xat_` name, or name a builtin, so a trait can never capture a module helper or a builtin call.
func xaTrParseMethod(m any, tdisp any, tp any) any {
	_sh := func() any {
		if (pairp(m) &&
			alTruthy(xaProperListP(m)) &&
			symbolp(alHead(m)) &&
			(!(alHead(m) == nil)) &&
			pairp(alTail(m))) {
			return true
		} else {
			panic(alCat("Trait error: malformed method in trait ", tdisp))
		}
	}()
	mdisp := alStr(alHead(m))
	mlow := stringDowncase(mdisp)
	_nm := func() any {
		if (alEqual(alLen(mdisp), 0) || (xaTrQualNameOkP(mlow) == nil) || alTruthy(xaSymBangP(alHead(m)))) {
			panic(alCat("Trait error: invalid method name ", alCat(mdisp, alCat(" in trait ", tdisp))))
		} else if alTruthy(xaTrReservedNameP(mlow)) {
			panic(alCat("Trait error: forbidden internal compiler name ", alCat(mlow, ": the __xat_ prefix is reserved for trait lowering")))
		} else if alTruthy(xaTrBuiltinNameP(xaTrBaseName(mlow))) {
			panic(alCat("Trait error: method ", alCat(mdisp, alCat(" of trait ", alCat(tdisp, " may not take the name of a builtin, special form or keyword")))))
		} else {
			return true
		}
	}()
	ps := nth(1, m)
	rest := alTail(alTail(m))
	_ret := func() any {
		if (pairp(rest) &&
			symbolp(alHead(rest)) &&
			alEqual(alStr(alHead(rest)), "->") &&
			pairp(alTail(rest))) {
			return true
		} else {
			panic(alCat("Trait error: method ", alCat(mdisp, alCat(" of trait ", alCat(tdisp, " must declare a return type")))))
		}
	}()
	ret := nth(1, rest)
	tail := alTail(alTail(rest))
	has := alAnd(pairp(tail), func() any { return xaTrCapSpecP(alHead(tail)) })
	ctrs := func() any { if alTruthy(has) { return alTail(tail) }; return tail }()
	_eok := xaTrChkContracts(ctrs, mdisp, tdisp)
	effs := xaTrNormEffs(has, func() any { if alTruthy(has) { return alHead(tail) }; return nil }())
	_bor := xaBorChkTraitSig(ps, ret, mdisp, tdisp)
	_bang := func() any { if (alTruthy(xaTrHasBangP(ps)) || alTruthy(xaTrHasBangP(ret))) { return func() any { panic(alCat("Trait error: uniqueness annotation ! is not supported in the signature of method ", alCat(mdisp, alCat(" of trait ", tdisp)))) }() }; return true }()
	params := xaTrParseParams(ps, mdisp, tdisp, nil, nil)
	idx := xaTrDispIdx(params, tp, 0)
	_idx := func() any { if (alTruthy(tp) && (idx < 0)) { return func() any { panic(alCat("Trait error: method ", alCat(mdisp, alCat(" of trait ", alCat(tdisp, alCat(" must take a parameter of type ", tp)))))) }() }; return true }()
	return []any{mlow, mdisp, params, ret, effs, idx, ctrs}
}

// Tests whether a trait body entry is a default method definition rather than a body-less method header. The
// head is matched by base name: module flattening qualifies the method name (`m/le`) and leaves the `def`
// keyword bare, but a lowered form carrying an older qualified head (`m/def`) still reads as a default.
func xaTrDmethodP(m any) any {
	return alAnd(
		pairp(m),
		func() any {
			return alAnd(
				xaProperListP(m),
				func() any {
					return alAnd(
						symbolp(alHead(m)),
						func() any {
							return alAnd(
								(!(alHead(m) == nil)),
								func() any {
									return alAnd(
										xaStrIn(xaTrBaseName(stringDowncase(alStr(alHead(m)))), "def", "defun"),
										func() any {
											return (pairp(alTail(m)) && symbolp(nth(1, m)) && (!(nth(1, m) == nil)) && pairp(alTail(alTail(m))))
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

// Splits the leading `requires` / `ensures` / `decreases` clauses off a default method body, returning
// `(contract-clauses . remaining-body)`.
func xaTrSplitCtrs(body any, acc any) any {
	if (pairp(body) &&
		pairp(alHead(body)) &&
		symbolp(alHead(alHead(body))) &&
		(!(alHead(alHead(body)) == nil)) &&
		alTruthy(xaStrIn(stringDowncase(alStr(alHead(alHead(body)))), "requires", "ensures", "decreases"))) {
		return xaTrSplitCtrs(alTail(body), alCons(alHead(body), acc))
	} else {
		return alCons(reverse(acc), body)
	}
}

// Validates one default method `(def m ((x a) ...) -> R [!eff] [contracts] body ...)` written inside a trait.
// Its signature is rebuilt into the body-less header shape and validated by `xa-tr-parse-method`, so a default
// is held to the same rules as a required method (declared return type, typed parameters, no `!unique`, a
// parameter at the trait's own type parameter). The record's eighth slot keeps the body, which an impl that
// omits the method inherits at its own target type.
func xaTrParseDmethod(m any, tdisp any, tp any) any {
	mdisp := alStr(nth(1, m))
	sig := xaSplitDefunSig(alTail(alTail(alTail(m))))
	_r := func() any { if alTruthy(nth(0, sig)) { return true }; return func() any { panic(alCat("Trait error: default method ", alCat(mdisp, alCat(" of trait ", alCat(tdisp, " must declare a return type"))))) }() }()
	sp := xaTrSplitCtrs(nth(4, sig), nil)
	body := alTail(sp)
	_b := func() any { if pairp(body) { return true }; return func() any { panic(alCat("Trait error: default method ", alCat(mdisp, alCat(" of trait ", alCat(tdisp, " has no body"))))) }() }()
	hdr := xaAppendFast(
		[]any{nth(1, m), nth(2, m), alSym("->"), nth(1, sig)},
		xaAppendFast(
			func() any { if alTruthy(nth(2, sig)) { return []any{nth(3, sig)} }; return nil }(),
			alHead(sp),
		),
	)
	return xaAppendFast(xaTrParseMethod(hdr, tdisp, tp), []any{body})
}

// Validates every method of one trait, rejecting duplicates and collisions with other traits in scope. A
// `(def m ...)` entry declares a default method, a bare `(m ((x a) ...) -> R)` entry a required one.
// True for the two definition heads a `(trait ...)` body may use to introduce a default method. A trait method
// is always a member of the trait, so the private `def-` and `defun-local` heads are not among them. Module
// flattening, the interface scanner, the CLI scanners, the self-test audit and Stage-0 all answer this same
// question, so none of them ever reads an entry as a default method that Pass A then rejects.
func xaTrTraitDefHeadP(hn any) any {
	return xaStrIn(xaTrBaseName(hn), "def", "defun")
}

// Rejects a `def-` or `defun-local` entry in a trait body by name, instead of letting it fall through to the
// bare-signature parser and be reported as a method called `def-`.
func xaTrChkTraitEntry(m any, tdisp any) any {
	if (pairp(m) &&
		symbolp(alHead(m)) &&
		(!(alHead(m) == nil)) &&
		alTruthy(xaStrIn(xaTrBaseName(stringDowncase(alStr(alHead(m)))), "def-", "defun-local"))) {
		panic(alCat("Trait error: trait ", alCat(tdisp, alCat(" may not declare a private ", alCat(alStr(alHead(m)), " method; every method of a trait is a member of it, so a default method is written (def ...)")))))
	} else {
		return true
	}
}

// Parses and validates all required and default method entries of a trait declaration, rejecting duplicates.
func xaTrParseMethods(ms any, tdisp any, tp any, ctx any, seen any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else if (pairp(ms) == nil) {
		panic(alCat("Trait error: malformed trait ", tdisp))
	} else {
		_pv := xaTrChkTraitEntry(alHead(ms), tdisp)
		rec := func() any { if alTruthy(xaTrDmethodP(alHead(ms))) { return xaTrParseDmethod(alHead(ms), tdisp, tp) }; return xaTrParseMethod(alHead(ms), tdisp, tp) }()
		mlow := nth(0, rec)
		_bal := xaBorChkTraitRec(rec, tdisp, ctx)
		_dup := func() any { if alTruthy(xaSbHasP(mlow, seen)) { return func() any { panic(alCat("Trait error: duplicate method ", alCat(nth(1, rec), alCat(" in trait ", tdisp)))) }() }; return true }()
		hit := func() any { if alTruthy(xaSbHasP(alCat("at:", mlow), ctx)) { return xaAvlGet(alCat("at:", mlow), ctx) }; return xaAvlGet(alCat("m:", mlow), ctx) }()
		_col := func() any { if (hit == nil) { return true }; return func() any { panic(alCat("Trait error: method ", alCat(nth(1, rec), alCat(" of trait ", alCat(tdisp, alCat(" collides with trait ", alTail(hit))))))) }() }()
		return xaTrParseMethods(alTail(ms), tdisp, tp, ctx, xaAvlPut(mlow, true, seen), alCons(rec, acc))
	}
}

// Registers each method of a trait in the global method-to-trait index.
func xaTrAddMethods(recs any, tlow any, ctx any) any {
	if (recs == nil) {
		return ctx
	} else {
		return xaTrAddMethods(alTail(recs), tlow, xaAvlPut(alCat("m:", nth(0, alHead(recs))), tlow, ctx))
	}
}

// Fails closed when a trait method is not owned by the trait's own module: module flattening qualifies every
// method of a trait declared inside `(module m ...)` with that module, so a record naming another module (or a
// qualified method on an unqualified trait) could only come from a forged lowered form. A default method is
// the one exception: module flattening puts the module prefix on the `def` keyword that heads its entry
// rather than on the method name, so its name arrives unqualified and stays a plain global call name.
func xaTrChkMethodMods(recs any, tmod any, tdisp any) any {
	if (recs == nil) {
		return true
	} else if alEqual(xaTrNameMod(nth(0, alHead(recs))), tmod) {
		return xaTrChkMethodMods(alTail(recs), tmod, tdisp)
	} else if ((!(xaNthSafe(7, alHead(recs)) == nil)) && (xaTrNameMod(nth(0, alHead(recs))) == nil)) {
		return xaTrChkMethodMods(alTail(recs), tmod, tdisp)
	} else {
		panic(alCat("Trait error: method ", alCat(nth(1, alHead(recs)), alCat(" of trait ", alCat(tdisp, " is not owned by the module declaring the trait")))))
	}
}

// Bound on the supertrait closure walk, so a forged or future cyclic trait table stops instead of looping.
func xaTrSuperCap() any {
	return 256
}

// Tests whether a trait body entry is the `:super` keyword introducing the supertrait clause.
func xaTrSuperKwP(x any) any {
	return (symbolp(x) && (!(x == nil)) && alEqual(stringDowncase(alStr(x)), ":super"))
}

// Splits an optional `:super <spec>` clause off a trait body, returning `(spec-entries . remaining-methods)`.
// A single supertrait may be written `(Eq a)` and several `((Eq a) (Show a))`; the two are told apart by
// whether the first element of the spec is the trait name or a nested clause.
func xaTrSplitSuper(xs any, disp any) any {
	if (alAnd(pairp(xs), func() any { return xaTrSuperKwP(alHead(xs)) }) == nil) {
		return alCons(nil, xs)
	} else {
		_p := func() any { if pairp(alTail(xs)) { return true }; return func() any { panic(alCat("Trait error: trait ", alCat(disp, " declares :super with no supertrait"))) }() }()
		spec := nth(1, xs)
		_s := func() any { if (pairp(spec) && alTruthy(xaProperListP(spec))) { return true }; return func() any { panic(alCat("Trait error: trait ", alCat(disp, " has a malformed :super clause"))) }() }()
		entries := func() any { if symbolp(alHead(spec)) { return []any{spec} }; return spec }()
		return alCons(entries, alTail(alTail(xs)))
	}
}

// Validates one `(Super a)` entry of a `:super` clause into the supertrait's lowercase name: the name must be
// a trait already declared (a module-qualified `m/Eq` included) and must be applied to the declaring trait's
// own type parameter, so a supertrait can never constrain an unrelated type.
func xaTrSuperName(e any, disp any, tp any, low any, ctx any) any {
	_sh := func() any {
		if (pairp(e) &&
			alTruthy(xaProperListP(e)) &&
			symbolp(alHead(e)) &&
			(!(alHead(e) == nil)) &&
			pairp(alTail(e)) &&
			(alTail(alTail(e)) == nil) &&
			symbolp(nth(1, e)) &&
			(!(nth(1, e) == nil))) {
			return true
		} else {
			panic(alCat("Trait error: trait ", alCat(disp, " has a malformed :super clause")))
		}
	}()
	sdisp := alStr(alHead(e))
	slow := stringDowncase(sdisp)
	_tv := func() any { if alEqual(stringDowncase(alStr(nth(1, e))), tp) { return true }; return func() any { panic(alCat("Trait error: supertrait ", alCat(sdisp, alCat(" of trait ", alCat(disp, alCat(" must be applied to the type parameter ", tp)))))) }() }()
	_self := func() any { if alEqual(slow, low) { return func() any { panic(alCat("Trait error: trait ", alCat(disp, " is its own supertrait"))) }() }; return true }()
	_k := func() any { if alTruthy(xaSbHasP(alCat("t:", slow), ctx)) { return true }; return func() any { panic(alCat("Trait error: unknown supertrait ", alCat(sdisp, alCat(" of trait ", disp)))) }() }()
	_cy := func() any { if alTruthy(xaTrEffMemberP(low, xaTrAllSupers(slow, ctx))) { return func() any { panic(alCat("Trait error: supertrait cycle between ", alCat(disp, alCat(" and ", sdisp)))) }() }; return true }()
	return slow
}

// Validates every entry of a `:super` clause, dropping a repeated supertrait.
func xaTrSuperNames(es any, disp any, tp any, low any, ctx any, acc any) any {
	if (pairp(es) == nil) {
		return reverse(acc)
	} else {
		s := xaTrSuperName(alHead(es), disp, tp, low, ctx)
		return xaTrSuperNames(
			alTail(es),
			disp,
			tp,
			low,
			ctx,
			func() any { if alTruthy(xaTrEffMemberP(s, acc)) { return acc }; return alCons(s, acc) }(),
		)
	}
}

// Direct supertraits recorded for one trait, nil for a trait with none and for one seeded from a sibling
// interface (the XIF1 metadata carries no supertrait slot, so a seeded trait is read as having none).
func xaTrSupersOf(tlow any, ctx any) any {
	h := xaAvlGet(alCat("t:", tlow), ctx)
	if (h == nil) {
		return nil
	} else {
		return xaNthSafe(3, alTail(h))
	}
}

// Breadth-first supertrait closure of a work list, each trait visited once and the walk bounded.
func xaTrSuperClose(work any, ctx any, seen any, acc any, n any) any {
	if ((pairp(work) == nil) || (n > xaTrSuperCap())) {
		return reverse(acc)
	} else if alTruthy(xaSbHasP(alHead(work), seen)) {
		return xaTrSuperClose(alTail(work), ctx, seen, acc, (n + 1))
	} else {
		return xaTrSuperClose(
			xaAppendFast(alTail(work), xaTrSupersOf(alHead(work), ctx)),
			ctx,
			xaAvlPut(alHead(work), true, seen),
			alCons(alHead(work), acc),
			(n + 1),
		)
	}
}

// Every supertrait of one trait, transitively and without the trait itself: the constraints a `(a Ord)` bound
// implies and the impls an `(impl (Ord T) ...)` must find for `T`.
func xaTrAllSupers(tlow any, ctx any) any {
	return xaTrSuperClose(xaTrSupersOf(tlow, ctx), ctx, xaAvlPut(tlow, true, nil), nil, 0)
}

// Display name of a declared trait, falling back to its lowercase name for one seeded without a record.
func xaTrTraitDisp(tlow any, ctx any) any {
	h := xaAvlGet(alCat("t:", tlow), ctx)
	if (h == nil) {
		return tlow
	} else {
		return nth(0, alTail(h))
	}
}

// Validates one `(trait (Name a) [:super ...] (method ...) ...)` declaration into the shared trait table.
func xaTrAddTrait(f any, ctx any) any {
	if alTruthy(xaTrmpTraitFormP(f)) {
		return xaTrmpAddTrait(f, ctx)
	} else {
		return xaTrAddTrait1(f, ctx)
	}
}

// The Wave-T11 single-parameter path of `xa-tr-add-trait`.
func xaTrAddTrait1(f any, ctx any) any {
	hdr := func() any { if pairp(alTail(f)) { return nth(1, f) }; return nil }()
	_sh := func() any {
		if (alTruthy(xaProperListP(f)) &&
			pairp(hdr) &&
			alTruthy(xaProperListP(hdr)) &&
			symbolp(alHead(hdr))) {
			return true
		} else {
			panic("Trait error: expected (trait (Name a) (method ((x a) ...) -> R) ...)")
		}
	}()
	disp := alStr(alHead(hdr))
	low := stringDowncase(disp)
	_sp := xaRecChkDeclName(disp)
	tps := alTail(hdr)
	_np := func() any { if (pairp(tps) && (alTail(tps) == nil) && symbolp(alHead(tps))) { return true }; return func() any { panic(alCat("Trait error: trait ", alCat(disp, " expects exactly 1 type parameter"))) }() }()
	_eff := func() any {
		if (xaSymBangP(alHead(tps)) == nil) {
			return true
		} else if alTruthy(xaTrefEvarName(alHead(tps))) {
			panic(alCat("Trait error: trait ", alCat(disp, " expects at least 1 type parameter")))
		} else {
			panic(alCat("Trait error: invalid effect parameter ", alCat(alStr(alHead(tps)), alCat(" in the header of trait ", disp))))
		}
	}()
	tpraw := alStr(alHead(tps))
	tp := stringDowncase(tpraw)
	_tpok := func() any { if (alTruthy(xaPrimTypeNameP(tp)) || (stringFind(tpraw, "/", 0) >= 0)) { return func() any { panic(alCat("Trait error: invalid type parameter ", alCat(tpraw, alCat(" in trait ", disp)))) }() }; return true }()
	_nmok := func() any {
		if (alTruthy(xaBuiltinTypeNameP(xaTrBaseName(low))) ||
			(xaTrQualNameOkP(low) == nil) ||
			alTruthy(xaDeclNameBadP(alHead(hdr)))) {
			panic(alCat("Trait error: invalid trait name ", disp))
		} else {
			return true
		}
	}()
	_dup := func() any { if alTruthy(xaSbHasP(alCat("t:", low), ctx)) { return func() any { panic(alCat("Trait error: duplicate trait ", disp)) }() }; return true }()
	sp := xaTrSplitSuper(alTail(alTail(f)), disp)
	supers := xaTrSuperNames(alHead(sp), disp, tp, low, ctx, nil)
	ms := alTail(sp)
	_m0 := func() any { if pairp(ms) { return true }; return func() any { panic(alCat("Trait error: trait ", alCat(disp, " declares no methods"))) }() }()
	recs := xaTrExpRecs(xaTrParseMethods(ms, disp, tp, ctx, nil, nil), tp, ctx, nil)
	_mm := xaTrChkMethodMods(recs, xaTrNameMod(low), disp)
	_ef := xaTrefChkTrait(recs, nil, disp)
	ctx1 := xaAvlPut(alCat("t:", low), []any{disp, tp, recs, supers}, ctx)
	return xaTrAddMethods(recs, low, ctx1)
}

// Records a struct or variant field accessor so monomorphization can infer the type it reads back (after alias
// expansion, the owner's type parameters `tvs` shadowing aliases of the same name).
func xaTrAddFields(owner any, fields any, tvs any, ctx any) any {
	if (pairp(fields) == nil) {
		return ctx
	} else {
		fl := alHead(fields)
		fname := func() any {
			if symbolp(fl) {
				return stringDowncase(alStr(fl))
			} else if (pairp(fl) && symbolp(alHead(fl))) {
				return stringDowncase(alStr(alHead(fl)))
			} else {
				return nil
			}
		}()
		fty := func() any { if (pairp(fl) && pairp(alTail(fl))) { return xaTrExpTy(xaNtStripMarker(nth(1, fl)), tvs, ctx) }; return nil }()
		ctx1 := func() any { if (fname == nil) { return ctx }; return xaAvlPut(alCat("acc:", alCat(owner, alCat("-", fname))), fty, ctx) }()
		return xaTrAddFields(owner, alTail(fields), tvs, ctx1)
	}
}

// Records every ADT variant constructor and its accessors under the owning data type.
func xaTrAddVariants(tlow any, vars any, tvs any, ctx any) any {
	if (pairp(vars) == nil) {
		return ctx
	} else {
		v := alHead(vars)
		vlow := func() any {
			if symbolp(v) {
				return stringDowncase(alStr(v))
			} else if (pairp(v) && symbolp(alHead(v))) {
				return stringDowncase(alStr(alHead(v)))
			} else {
				return nil
			}
		}()
		ctx1 := func() any { if (vlow == nil) { return ctx }; return xaAvlPut(alCat("var:", vlow), tlow, ctx) }()
		ctx2 := func() any {
			if (alTruthy(vlow) && pairp(v)) {
				return xaTrmpNoteFields(
					alCat("vf:", vlow),
					tlow,
					tvs,
					alTail(v),
					xaTrAddFields(vlow, alTail(v), tvs, ctx1),
				)
			} else {
				return ctx1
			}
		}()
		return xaTrAddVariants(tlow, alTail(vars), tvs, ctx2)
	}
}

// Display name of a user type header, or nil when the header is malformed.
func xaTrHdrDisp(hdr any) any {
	if (hdr == nil) {
		return nil
	} else if symbolp(hdr) {
		return alStr(hdr)
	} else if (pairp(hdr) && symbolp(alHead(hdr))) {
		return alStr(alHead(hdr))
	} else {
		return nil
	}
}

// Collects every user type name, constructor and accessor a trait impl or type inference may name.
func xaTrCollectTypes(forms any, ctx any) any {
	if (forms == nil) {
		return ctx
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			disp := xaTrHdrDisp(nth(1, f))
			if (alTruthy(disp) && (alEqual(hn, "struct") || alEqual(hn, "defstruct"))) {
				low := stringDowncase(disp)
				tvs := xaTrHdrTvs(func() any { if pairp(nth(1, f)) { return alTail(nth(1, f)) }; return nil }(), nil)
				c1 := xaAvlPut(alCat("ty:", low), disp, ctx)
				c2 := xaAvlPut(alCat("tyn:", low), xaListLen(tvs), xaAvlPut(alCat("mk:make-", low), low, c1))
				return xaTrCollectTypes(
					alTail(forms),
					xaTrmpNoteFields(
						alCat("mkf:make-", low),
						low,
						tvs,
						alTail(alTail(f)),
						xaTrAddFields(low, alTail(alTail(f)), tvs, c2),
					),
				)
			} else if (alTruthy(disp) && alEqual(hn, "data")) {
				low := stringDowncase(disp)
				tvs := xaTrHdrTvs(func() any { if pairp(nth(1, f)) { return alTail(nth(1, f)) }; return nil }(), nil)
				c1 := xaAvlPut(alCat("tyn:", low), xaListLen(tvs), xaAvlPut(alCat("ty:", low), disp, ctx))
				return xaTrCollectTypes(alTail(forms), xaTrAddVariants(low, alTail(alTail(f)), tvs, c1))
			} else if (alEqual(hn, "__xa_struct_meta") && stringp(nth(1, f))) {
				low := stringDowncase(nth(1, f))
				return xaTrCollectTypes(
					alTail(forms),
					xaAvlPut(alCat("mk:make-", low), low, xaAvlPut(alCat("ty:", low), low, ctx)),
				)
			} else if (alEqual(hn, "__xa_data_meta") && stringp(nth(1, f))) {
				low := stringDowncase(nth(1, f))
				return xaTrCollectTypes(alTail(forms), xaAvlPut(alCat("ty:", low), low, ctx))
			} else if (alTruthy(disp) && alEqual(hn, "type")) {
				return xaTrCollectTypes(alTail(forms), xaTratNoteAlias(f, disp, ctx))
			} else {
				return xaTrCollectTypes(alTail(forms), ctx)
			}
		} else {
			return xaTrCollectTypes(alTail(forms), ctx)
		}
	}
}

// Collects and validates every `(trait ...)` declaration of the program.
func xaTrCollectTraits(forms any, ctx any) any {
	if (forms == nil) {
		return ctx
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f)) && alEqual(stringDowncase(alStr(alHead(f))), "trait")) {
			return xaTrCollectTraits(alTail(forms), xaTrAddTrait(f, ctx))
		} else {
			return xaTrCollectTraits(alTail(forms), ctx)
		}
	}
}

// Display name of an impl target type, falling back to the lowercase name for primitives.
func xaTrTypeDisp(tylow any, ctx any) any {
	hit := func() any { if (tylow == nil) { return nil }; return xaAvlGet(alCat("ty:", tylow), ctx) }()
	if (hit == nil) {
		if (tylow == nil) {
			return "?"
		} else {
			return tylow
		}
	} else {
		return alTail(hit)
	}
}

// Looks up one declared method of a trait by its lowercase name.
func xaTrFindMethod(recs any, mlow any) any {
	if (recs == nil) {
		return nil
	} else if alEqual(nth(0, alHead(recs)), mlow) {
		return alHead(recs)
	} else if alEqual(xaTrBaseName(nth(0, alHead(recs))), xaTrBaseName(mlow)) {
		return alHead(recs)
	} else {
		return xaTrFindMethod(alTail(recs), mlow)
	}
}

// Lowercase names of a parameterized impl's type parameters, read from its lowered header parameters `hps` (`a` or
// `(a Trait ...)`), so the impl's method signatures expand aliases with those variables shadowing same-named aliases.
func xaTrHpsNames(hps any, acc any) any {
	if (pairp(hps) == nil) {
		return reverse(acc)
	} else if pairp(alHead(hps)) {
		return xaTrHpsNames(alTail(hps), alCons(stringDowncase(alStr(alHead(alHead(hps)))), acc))
	} else {
		return xaTrHpsNames(alTail(hps), alCons(stringDowncase(alStr(alHead(hps))), acc))
	}
}

// Validates that an impl method's declared parameters match the trait signature at the target type, both sides
// compared after type alias expansion (the impl's type variables `tvs` shadowing aliases of the same name).
func xaTrChkParams(ips any, tps any, tp any, tysym any, mdisp any, tdisp any, tydisp any, i any, ctx any, tvs any) any {
	if ((ips == nil) && (tps == nil)) {
		return true
	} else if ((ips == nil) || (tps == nil)) {
		panic(alCat("Impl error: method ", alCat(mdisp, alCat(" of trait ", alCat(tdisp, alCat(" for ", alCat(tydisp, " has the wrong parameter count")))))))
	} else {
		ip := alHead(ips)
		want := xaTrSubstTp(alTail(alHead(tps)), tp, tysym)
		_sh := func() any { if (pairp(ip) && alTruthy(xaProperListP(ip)) && symbolp(alHead(ip)) && pairp(alTail(ip))) { return true }; return func() any { panic(alCat("Impl error: method ", alCat(mdisp, alCat(" of trait ", alCat(tdisp, alCat(" for ", alCat(tydisp, " requires typed parameters"))))))) }() }()
		_ty := func() any { if alEqual(xaTrTyKey(xaTrExpTy(nth(1, ip), tvs, ctx)), xaTrTyKey(want)) { return true }; return func() any { panic(alCat("Impl error: parameter ", alCat(alStr(alHead(ip)), alCat(" of method ", alCat(mdisp, alCat(" of trait ", alCat(tdisp, alCat(" for ", alCat(tydisp, alCat(" must have type ", xaTrTyShow(want))))))))))) }() }()
		return xaTrChkParams(alTail(ips), alTail(tps), tp, tysym, mdisp, tdisp, tydisp, (i + 1), ctx, tvs)
	}
}

// Generated name of one lowered impl method: the shared `__xat_impl_` contract for a concrete target, or the
// `__xat_bimpl_` template name when `hps` names the type parameters of a parameterized impl.
func xaTrMethodSym(tlow any, tycomp any, mlow any, hps any) any {
	return alSym(func() any { if (hps == nil) { return xaTrImplNameC(tlow, tycomp, mlow) }; return xaTrBimplName(tlow, tycomp, mlow) }())
}

// Header of one lowered impl method: the bare helper name, or a constrained generic header over the type
// parameters of a parameterized impl.
func xaTrMethodHdr(nm any, hps any) any {
	if (hps == nil) {
		return nm
	} else {
		return alCons(nm, hps)
	}
}

// Lowers one impl method `def` to its mangled definition after checking it against the trait signature.
func xaTrLowerMethod(d any, trec any, tlow any, tdisp any, tycomp any, tydisp any, tysym any, hps any, seen any, ctx any) any {
	_sh := func() any {
		if (pairp(d) &&
			symbolp(alHead(d)) &&
			alTruthy(xaProperListP(d)) &&
			alTruthy(xaStrIn(stringDowncase(alStr(alHead(d))), "def", "defun", "def-", "defun-local")) &&
			pairp(alTail(d)) &&
			symbolp(nth(1, d)) &&
			pairp(alTail(alTail(d)))) {
			return true
		} else {
			panic(alCat("Impl error: expected (def method ((x T) ...) -> R body) in impl of trait ", alCat(tdisp, alCat(" for ", tydisp))))
		}
	}()
	mdisp := alStr(nth(1, d))
	mlow0 := stringDowncase(mdisp)
	tp := nth(1, trec)
	mrec := xaTrFindMethod(nth(2, trec), mlow0)
	mlow := func() any { if (mrec == nil) { return mlow0 }; return nth(0, mrec) }()
	_known := func() any { if (mrec == nil) { return func() any { panic(alCat("Impl error: trait ", alCat(tdisp, alCat(" has no method ", mdisp)))) }() }; return true }()
	_dup := func() any { if alTruthy(xaSbHasP(mlow, seen)) { return func() any { panic(alCat("Impl error: duplicate method ", alCat(mdisp, alCat(" in impl of trait ", alCat(tdisp, alCat(" for ", tydisp)))))) }() }; return true }()
	ips := nth(2, d)
	sig := xaSplitDefunSig(alTail(alTail(alTail(d))))
	hasret := nth(0, sig)
	rawret := nth(1, sig)
	hascap := nth(2, sig)
	rawcap := nth(3, sig)
	body := nth(4, sig)
	_r := func() any { if alTruthy(hasret) { return true }; return func() any { panic(alCat("Impl error: method ", alCat(mdisp, alCat(" of trait ", alCat(tdisp, alCat(" for ", alCat(tydisp, " must declare a return type"))))))) }() }()
	_b := func() any { if pairp(body) { return true }; return func() any { panic(alCat("Impl error: method ", alCat(mdisp, alCat(" of trait ", alCat(tdisp, alCat(" for ", alCat(tydisp, " has no body"))))))) }() }()
	_res := func() any { if alTruthy(xaTrParamsBindResultP(ips)) { return func() any { panic(alCat("Impl error: method ", alCat(mdisp, alCat(" of trait ", alCat(tdisp, alCat(" for ", alCat(tydisp, " may not name a parameter result (result names the return value in contracts)"))))))) }() }; return true }()
	tvs := xaTrHpsNames(hps, nil)
	_p := xaTrChkParams(ips, nth(2, mrec), tp, tysym, mdisp, tdisp, tydisp, 0, ctx, tvs)
	_cc := xaTrChkCtrCapture(xaNthSafe(6, mrec), nth(2, mrec), ips, mdisp, tdisp, tydisp, xaTrRefTn(ctx))
	want := xaTrSubstTp(nth(3, mrec), tp, tysym)
	_rt := func() any { if alEqual(xaTrTyKey(xaTrExpTy(rawret, tvs, ctx)), xaTrTyKey(want)) { return true }; return func() any { panic(alCat("Impl error: method ", alCat(mdisp, alCat(" of trait ", alCat(tdisp, alCat(" for ", alCat(tydisp, alCat(" must return ", xaTrTyShow(want))))))))) }() }()
	_ef := func() any {
		if alTruthy(xaTrefSetEqP(
			xaTrefNorm(func() any { if alTruthy(hascap) { return rawcap }; return nil }(), nil),
			xaTrefNorm(nth(4, mrec), nil),
		)) {
			return true
		} else {
			panic(alCat("Impl error: method ", alCat(mdisp, alCat(" of trait ", alCat(tdisp, alCat(" for ", alCat(tydisp, " declares effects that differ from the trait")))))))
		}
	}()
	nm := xaTrMethodSym(tlow, tycomp, mlow, hps)
	tctr := xaTrCarryCtrs(xaNthSafe(6, mrec), xaTrCtrBinds(nth(2, mrec), ips, nil), nil)
	body2 := xaAppendFast(tctr, body)
	tail := func() any { if alTruthy(hascap) { return alCons(rawcap, body2) }; return body2 }()
	return alCons(mlow, alCons(alSym("def"), alCons(xaTrMethodHdr(nm, hps), alCons(ips, alCons(alSym("->"), alCons(rawret, tail))))))
}

// Positional `let` bindings carrying a trait method's parameters onto one impl's: `(x n)` binds the trait's name
// `x` to the impl parameter `n` in the same slot. Slots whose names agree, and `result`, need no binding.
func xaTrCtrBinds(tps any, ips any, acc any) any {
	if ((pairp(tps) == nil) || (pairp(ips) == nil)) {
		return reverse(acc)
	} else {
		tn := alHead(alHead(tps))
		ip := alHead(ips)
		in := func() any { if (pairp(ip) && symbolp(alHead(ip)) && (!(alHead(ip) == nil))) { return alHead(ip) }; return nil }()
		return xaTrCtrBinds(
			alTail(tps),
			alTail(ips),
			func() any { if ((in == nil) || (tn == nil) || alEqual(tn, stringDowncase(alStr(in))) || alEqual(tn, "result")) { return acc }; return alCons([]any{alSym(tn), in}, acc) }(),
		)
	}
}

// Pushes the reversed prefix back onto a list tail, rebuilding a list in source order.
func xaTrRevOnto(acc any, tail any) any {
	if (acc == nil) {
		return tail
	} else {
		return xaTrRevOnto(alTail(acc), alCons(alHead(acc), tail))
	}
}

// Rejects an impl method parameter named like a function the trait's carried `requires` / `ensures` clauses call, or
// like any other free name they read. The clauses run inside the impl method, where that parameter shadows the name: a
// trait method refined with `Even`, or written `(requires (even-p y))` or `(requires (funcall even-p y))`, reached an
// impl parameter `even-p` instead, waiving the contract or trapping "Not callable" on valid data. A trait parameter's
// name is exempt, since the carried clause rebinds it to the impl argument in its slot (`xa-tr-ctr-binds`). `tn` holds
// the unit's ADT variants (`xa-tr-ref-tn`), so a nullary variant `F1` in a carried `match` arm is a constructor, not a
// pattern variable that hid the arm's `(F1)` call from the check.
func xaTrChkCtrCapture(cs any, tps any, ips any, mdisp any, tdisp any, tydisp any, tn any) any {
	tset := xaTrPnameSet(tps, nil)
	iset := xaRefFvAddNames(ips, nil)
	hit := xaTrCtrCaptureHit(cs, tset, iset, nil, tn)
	vhit := func() any { if (hit == nil) { return xaTrCtrCaptureHit(cs, tset, iset, true, tn) }; return nil }()
	if ((hit == nil) && (vhit == nil)) {
		return true
	} else {
		panic(alCat("Impl error: a contract of method ", alCat(mdisp, alCat(" of trait ", alCat(tdisp, alCat(" carried onto its impl for ", alCat(tydisp, alCat(func() any { if (hit == nil) { return " references " }; return " calls " }(), alCat(func() any { if (hit == nil) { return vhit }; return hit }(), ", which an impl parameter of the same name shadows there; rename that parameter")))))))))
	}
}

// Lowercase names of a trait method's parsed `(name . type)` parameters as a lookup set.
func xaTrPnameSet(tps any, acc any) any {
	if (pairp(tps) == nil) {
		return acc
	} else {
		return xaTrPnameSet(alTail(tps), xaAvlPut(alHead(alHead(tps)), true, acc))
	}
}

// First function name a `requires` / `ensures` clause of `cs` calls (or, with `refs`, first free name it calls or reads)
// that an impl parameter of `iset` binds and no trait parameter of `tset` does, or nil.
func xaTrCtrCaptureHit(cs any, tset any, iset any, refs any, tn any) any {
	if (pairp(cs) == nil) {
		return nil
	} else if (pairp(alHead(cs)) &&
		symbolp(alHead(alHead(cs))) &&
		alTruthy(xaStrIn(stringDowncase(alStr(alHead(alHead(cs)))), "requires", "ensures"))) {
		hit := xaTrCapturePreds(alTail(alHead(cs)), tset, iset, refs, tn)
		if (hit == nil) {
			return xaTrCtrCaptureHit(alTail(cs), tset, iset, refs, tn)
		} else {
			return hit
		}
	} else {
		return xaTrCtrCaptureHit(alTail(cs), tset, iset, refs, tn)
	}
}

// `xa-tr-ctr-capture-hit` over the predicates of one clause, each read for its free call heads (`xa-ref-hy-heads`) or,
// with `refs`, for every free name, a function passed by value included (`xa-ref-free-refs`).
func xaTrCapturePreds(ps any, tset any, iset any, refs any, tn any) any {
	if (pairp(ps) == nil) {
		return nil
	} else {
		ns := func() any { if alTruthy(refs) { return xaRefFreeRefs(alHead(ps), tn) }; return xaRefHyHeads(alHead(ps), tn) }()
		hit := xaTrCaptureKey(xaAvlKeysStk([]any{ns}, nil), tset, iset)
		if (hit == nil) {
			return xaTrCapturePreds(alTail(ps), tset, iset, refs, tn)
		} else {
			return hit
		}
	}
}

// The unit's ADT variant names under `__data_var:`, the key the refinement scans read (`xa-ref-collect-vars`), as Pass
// A records them under `" ?rtn"`, or nil.
func xaTrRefTn(ctx any) any {
	h := xaAvlGet(" ?rtn", ctx)
	if (h == nil) {
		return nil
	} else {
		return alTail(h)
	}
}

// First key of `ks` that `iset` binds and `tset` does not, or nil.
func xaTrCaptureKey(ks any, tset any, iset any) any {
	if (ks == nil) {
		return nil
	} else if ((!(xaSbHasP(alHead(ks), iset) == nil)) && (xaSbHasP(alHead(ks), tset) == nil)) {
		return alHead(ks)
	} else {
		return xaTrCaptureKey(alTail(ks), tset, iset)
	}
}

// Wraps every predicate of one contract clause in the `let` of `binds`.
func xaTrWrapPreds(ps any, binds any, acc any) any {
	if (pairp(ps) == nil) {
		return reverse(acc)
	} else {
		return xaTrWrapPreds(alTail(ps), binds, alCons([]any{alSym("let"), binds, alHead(ps)}, acc))
	}
}

// The `requires`/`ensures` clauses of a trait method carried onto one impl, in declaration order, every predicate
// in scope of the trait's parameter names bound to the impl's: capture-free by construction (a local binder of the
// contract shadows nothing it should not), the meaning alien-lean's capture-avoiding substitution gives the same
// contract. They precede the impl's own contracts in its lowered body, so `--check-contracts` checks every impl
// against the trait; a `decreases` clause only describes the trait and is skipped.
func xaTrCarryCtrs(cs any, binds any, acc any) any {
	if (pairp(cs) == nil) {
		return reverse(acc)
	} else if alTruthy(xaStrIn(stringDowncase(alStr(alHead(alHead(cs)))), "requires", "ensures")) {
		return xaTrCarryCtrs(
			alTail(cs),
			binds,
			alCons(func() any { if (binds == nil) { return alHead(cs) }; return alCons(alHead(alHead(cs)), xaTrWrapPreds(alTail(alHead(cs)), binds, nil)) }(), acc),
		)
	} else {
		return xaTrCarryCtrs(alTail(cs), binds, acc)
	}
}

// Lowers each method of one impl, returning `(lowered-defs . implemented-method-set)`.
func xaTrLowerMethods(ds any, trec any, tlow any, tdisp any, tycomp any, tydisp any, tysym any, hps any, seen any, acc any, ctx any) any {
	if (ds == nil) {
		return alCons(reverse(acc), seen)
	} else {
		r := xaTrLowerMethod(alHead(ds), trec, tlow, tdisp, tycomp, tydisp, tysym, hps, seen, ctx)
		return xaTrLowerMethods(
			alTail(ds),
			trec,
			tlow,
			tdisp,
			tycomp,
			tydisp,
			tysym,
			hps,
			xaAvlPut(alHead(r), true, seen),
			alCons(alTail(r), acc),
			ctx,
		)
	}
}

// Typed parameters of an inherited default method at one impl's target type: the trait's own parameter names
// keep their spelling, so the default body binds exactly the names it was written against.
func xaTrDefaultParams(ps any, tp any, tysym any, acc any) any {
	if (pairp(ps) == nil) {
		return reverse(acc)
	} else {
		return xaTrDefaultParams(
			alTail(ps),
			tp,
			tysym,
			alCons([]any{alSym(alHead(alHead(ps))), xaTrSubstTp(alTail(alHead(ps)), tp, tysym)}, acc),
		)
	}
}

// Substitutes the trait's type parameter `tp` with one impl's target type inside every type annotation of an
// inherited default method body. Module flattening already qualified the body's member references when the
// trait was declared inside `(module m ...)` (`xa-mod-rw-trait-method` rewrites a default entry exactly as an
// impl method), so nothing here touches a call head, a binder name or quoted data: re-qualifying them here
// renamed the `cmp` of `(let ((cmp ...)) ...)` into a module member and unbound the body's own local.
func xaTrDmSubst(xs any, tp any, tysym any) any {
	if (pairp(xs) == nil) {
		return xs
	} else {
		return xaTrDmList(xs, tp, tysym, nil)
	}
}

// Rewrites each element of a form's spine, preserving a dotted tail.
func xaTrDmList(xs any, tp any, tysym any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(xs) == nil) {
		return xaTrRevOnto(acc, xs)
	} else {
		return xaTrDmList(alTail(xs), tp, tysym, alCons(xaTrDmExpr(alHead(xs), tp, tysym), acc))
	}
}

// Rewrites one expression, descending into the binding forms that carry type annotations and stopping at
// quoted data.
func xaTrDmExpr(x any, tp any, tysym any) any {
	if (pairp(x) == nil) {
		return x
	} else {
		hn := func() any { if symbolp(alHead(x)) { return stringDowncase(alStr(alHead(x))) }; return nil }()
		if (hn == nil) {
			return xaTrDmList(x, tp, tysym, nil)
		} else if alTruthy(xaStrIn(hn, "quote", "quasiquote", "__xa_vec_lit")) {
			return x
		} else if (alTruthy(xaStrIn(hn, "let", "let*", "par-let")) && pairp(alTail(x)) && pairp(nth(1, x))) {
			return alCons(alHead(x), alCons(xaTrDmBnds(nth(1, x), tp, tysym, nil), xaTrDmList(alTail(alTail(x)), tp, tysym, nil)))
		} else if (alEqual(hn, "lambda") && pairp(alTail(x))) {
			return xaTrDmLambda(x, tp, tysym)
		} else if (alTruthy(xaStrIn(hn, "bind", "mv-let")) && pairp(alTail(x)) && pairp(alTail(alTail(x)))) {
			return alCons(alHead(x), alCons(xaTrDmBinders(nth(1, x), tp, tysym, nil), xaTrDmList(alTail(alTail(x)), tp, tysym, nil)))
		} else {
			return xaTrDmList(x, tp, tysym, nil)
		}
	}
}

// Rewrites one `let`/`let*`/`par-let` binding list: a typed `((x T) init)` binder substitutes `T` and every
// initializer is rewritten, while the binder's own name is left exactly as written.
func xaTrDmBnds(bs any, tp any, tysym any, acc any) any {
	if (pairp(bs) == nil) {
		return reverse(acc)
	} else {
		return xaTrDmBnds(alTail(bs), tp, tysym, alCons(xaTrDmBnd(alHead(bs), tp, tysym), acc))
	}
}

// Rewrites one binding entry's binder and initializer.
func xaTrDmBnd(b any, tp any, tysym any) any {
	if (pairp(b) == nil) {
		return b
	} else {
		return alCons(xaTrDmBinder(alHead(b), tp, tysym), xaTrDmList(alTail(b), tp, tysym, nil))
	}
}

// Rewrites one binder: `(x T)` and `(x T pred)` substitute `T` (and rewrite the refinement predicate); a bare
// `x` is a value name and is never substituted, so a local spelled like the type parameter keeps its name.
func xaTrDmBinder(v any, tp any, tysym any) any {
	if (pairp(v) && pairp(alTail(v))) {
		return alCons(alHead(v), alCons(xaTrSubstTp(nth(1, v), tp, tysym), xaTrDmList(alTail(alTail(v)), tp, tysym, nil)))
	} else {
		return v
	}
}

// Rewrites a typed binder list (`lambda` parameters, `bind` and `mv-let` binders).
func xaTrDmBinders(ps any, tp any, tysym any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else if (pairp(ps) == nil) {
		return xaTrRevOnto(acc, ps)
	} else {
		return xaTrDmBinders(alTail(ps), tp, tysym, alCons(xaTrDmBinder(alHead(ps), tp, tysym), acc))
	}
}

// Rewrites a nested `lambda`: its typed parameters, then its optional `-> R` return annotation and body.
func xaTrDmLambda(x any, tp any, tysym any) any {
	return alCons(alHead(x), alCons(xaTrDmBinders(nth(1, x), tp, tysym, nil), xaTrDmLamRest(alTail(alTail(x)), tp, tysym)))
}

// Rewrites a lambda's optional `-> R` return annotation and then everything after it.
func xaTrDmLamRest(rest any, tp any, tysym any) any {
	if (pairp(rest) &&
		symbolp(alHead(rest)) &&
		alEqual(alStr(alHead(rest)), "->") &&
		pairp(alTail(rest))) {
		return alCons(alHead(rest), alCons(xaTrSubstTp(nth(1, rest), tp, tysym), xaTrDmList(alTail(alTail(rest)), tp, tysym, nil)))
	} else {
		return xaTrDmList(rest, tp, tysym, nil)
	}
}

// Capability clause of an inherited default method, or nil when the trait declares it pure: the clause a `def`
// takes, which names no capability at all for a pure method.
func xaTrDefaultCaps(effs any) any {
	if (effs == nil) {
		return nil
	} else if (alTail(effs) == nil) {
		return alSym(alHead(effs))
	} else {
		return xaTrSyms(effs, nil)
	}
}

// Builds the lowered definition one impl inherits for a defaulted trait method it omits: the trait's own
// parameter names, signature, contracts and body at the impl's target type, under the impl helper name of the
// shared naming contract. Every parameter is concrete there, so Pass B resolves the sibling and supertrait
// method calls of the body to the target's own impls and the inherited method dispatches no more than a
// written one. The trait's `requires`/`ensures`/`decreases` clauses travel with the body, exactly as
// `xa-tr-lower-method` carries them onto a written impl method, and the trait's type parameter is substituted
// through every type annotation the body declares.
func xaTrDefaultDef(mrec any, tlow any, tp any, tycomp any, tysym any, hps any, ctx any) any {
	nm := xaTrMethodSym(tlow, tycomp, nth(0, mrec), hps)
	ps := xaTrDefaultParams(nth(2, mrec), tp, tysym, nil)
	ret := xaTrSubstTp(nth(3, mrec), tp, tysym)
	cap_2 := xaTrDefaultCaps(nth(4, mrec))
	ctrs := xaTrDmSubst(xaTrCarryCtrs(xaNthSafe(6, mrec), nil, nil), tp, tysym)
	body := xaTrDmSubst(nth(7, mrec), tp, tysym)
	body2 := xaAppendFast(ctrs, body)
	tail := func() any { if (cap_2 == nil) { return body2 }; return alCons(cap_2, body2) }()
	return alCons(alSym("def"), alCons(xaTrMethodHdr(nm, hps), alCons(ps, alCons(alSym("->"), alCons(ret, tail)))))
}

// Fails closed when an impl leaves a required trait method unimplemented, and generates the inherited
// definition of every defaulted method it omits.
func xaTrInheritMethods(recs any, seen any, tlow any, tp any, tdisp any, tycomp any, tydisp any, tysym any, hps any, ctx any, acc any) any {
	if (recs == nil) {
		return reverse(acc)
	} else if alTruthy(xaSbHasP(nth(0, alHead(recs)), seen)) {
		return xaTrInheritMethods(alTail(recs), seen, tlow, tp, tdisp, tycomp, tydisp, tysym, hps, ctx, acc)
	} else if (xaNthSafe(7, alHead(recs)) == nil) {
		return xaTrInheritMethods(
			alTail(recs),
			seen,
			tlow,
			tp,
			tdisp,
			tycomp,
			tydisp,
			tysym,
			hps,
			ctx,
			alCons(xaTrxuInheritX(alHead(recs), tlow, tp, tdisp, tycomp, tydisp, tysym, hps, ctx), acc),
		)
	} else {
		return xaTrInheritMethods(
			alTail(recs),
			seen,
			tlow,
			tp,
			tdisp,
			tycomp,
			tydisp,
			tysym,
			hps,
			ctx,
			alCons(xaTrDefaultDef(alHead(recs), tlow, tp, tycomp, tysym, hps, ctx), acc),
		)
	}
}

// Fail-closed backstop for the naming contract: rejects two distinct `(trait, type, method)` triples that would
// generate one `__xat_impl_` name. The z-encoding of `xa-tr-zenc` is injective, so `(impl (Ord A-B) ...)` and
// `(impl (Ord A_B) ...)` lower to `__xat_impl_ord_az2db_cmp` and `__xat_impl_ord_az5fb_cmp` and this never fires;
// it keeps a later generated `def` from silently answering both dispatch sites should the encoding ever regress.
func xaTrChkImplNameUniq(mangled any, owner any, ctx any) any {
	prev := xaAvlGet(alCat("mn:", mangled), ctx)
	if ((prev == nil) || alEqual(alTail(prev), owner)) {
		return xaAvlPut(alCat("mn:", mangled), owner, ctx)
	} else {
		panic(alCat("Impl error: trait impl methods ", alCat(alTail(prev), alCat(" and ", alCat(owner, alCat(" both generate ", alCat(mangled, "; rename one so the generated names stay distinct")))))))
	}
}

// Binds each of a trait's methods for one impl target to its generated helper name, checking first that no
// other impl method already claims that name.
func xaTrRegImplMethods(recs any, tlow any, tyident any, tycomp any, ctx any) any {
	if (recs == nil) {
		return ctx
	} else {
		m := nth(0, alHead(recs))
		owner := xaTrK3(tlow, tyident, m)
		mangled := xaTrImplNameC(tlow, tycomp, m)
		ctx1 := xaTrChkImplNameUniq(mangled, owner, ctx)
		return xaTrRegImplMethods(
			alTail(recs),
			tlow,
			tyident,
			tycomp,
			xaAvlPut(alCat("im:", owner), mangled, ctx1),
		)
	}
}

// Records one impl of the program for the supertrait check that runs once the whole top level is lowered.
func xaTrNoteImpl(tlow any, tdisp any, tysym any, tydisp any, pat any, ctx any) any {
	return xaAvlPut(" ?impls", alCons([]any{tlow, tdisp, tysym, tydisp, pat}, xaTrImplNotes(ctx)), ctx)
}

// The impl records noted so far, in reverse declaration order.
func xaTrImplNotes(ctx any) any {
	h := xaAvlGet(" ?impls", ctx)
	if (h == nil) {
		return nil
	} else {
		return alTail(h)
	}
}

// Validates one `(impl (Trait Type) (def method ...) ...)` and returns `(lowered-defs . ctx)`. The target is a
// named type: a structured one such as `(list i64)` is implemented through a parameterized impl of its
// constructor (`xa-tr-lower-pimpl`), which keeps one impl per trait and constructor and so keeps coherence
// decidable without an overlap search.
func xaTrLowerImpl(f any, ctx any) any {
	hdr := func() any { if pairp(alTail(f)) { return nth(1, f) }; return nil }()
	_sh := func() any {
		if (alTruthy(xaProperListP(f)) &&
			pairp(hdr) &&
			alTruthy(xaProperListP(hdr)) &&
			symbolp(alHead(hdr)) &&
			pairp(alTail(hdr)) &&
			(alTail(alTail(hdr)) == nil)) {
			return true
		} else {
			panic("Impl error: expected (impl (Trait Type) (def method ((x T) ...) -> R body) ...)")
		}
	}()
	tdisp := alStr(alHead(hdr))
	tlow := stringDowncase(tdisp)
	trhit := xaAvlGet(alCat("t:", tlow), ctx)
	_tk := func() any { if (trhit == nil) { return func() any { panic(alCat("Impl error: unknown trait ", tdisp)) }() }; return true }()
	trec := alTail(trhit)
	tysym := nth(1, hdr)
	tydisp := xaTrTyShow(tysym)
	tylow := xaTrTyname(tysym)
	tyhit := func() any { if (tylow == nil) { return nil }; return xaAvlGet(alCat("ty:", tylow), ctx) }()
	_tyk := func() any { if ((alTruthy(tylow) && alTruthy(xaTrPrimTypeP(tylow))) || (!(tyhit == nil))) { return true }; return func() any { panic(alCat("Impl error: invalid target type ", alCat(tydisp, alCat(" for trait ", alCat(tdisp, "; a structured target is implemented by (impl ((a Trait) ...) (Trait (C a ...)) ...)"))))) }() }()
	tycomp := xaTrZenc(tylow)
	ikey := alCat("i:", xaTrK2(tlow, tylow))
	_dup := func() any { if alTruthy(xaSbHasP(ikey, ctx)) { return func() any { panic(alCat("Impl error: duplicate impl of trait ", alCat(tdisp, alCat(" for ", tydisp)))) }() }; return true }()
	ds := alTail(alTail(f))
	_d0 := func() any { if pairp(ds) { return true }; return func() any { panic(alCat("Impl error: impl of trait ", alCat(tdisp, alCat(" for ", alCat(tydisp, " has no methods"))))) }() }()
	lr := xaTrLowerMethods(ds, trec, tlow, tdisp, tycomp, tydisp, tysym, nil, nil, nil, ctx)
	inh := xaTrInheritMethods(
		nth(2, trec),
		alTail(lr),
		tlow,
		nth(1, trec),
		tdisp,
		tycomp,
		tydisp,
		tysym,
		nil,
		ctx,
		nil,
	)
	ctx1 := xaAvlPut(ikey, tydisp, ctx)
	return alCons(xaAppendFast(alHead(lr), inh), xaTrRegImplMethods(
		nth(2, trec),
		tlow,
		tylow,
		tycomp,
		xaTrNoteImpl(tlow, tdisp, tysym, tydisp, nil, xaTrNoteInherited(inh, xaTrNameMod(tlow), ctx1)),
	))
}

// Tests whether an `(impl ...)` form is parameterized: its second element is the trait application and its
// first the type-parameter list, where a concrete impl already holds a method definition.
func xaTrPimplFormP(f any) any {
	return xaTrmpPimplFormP(f)
}

// Parses the type-parameter list of a parameterized impl into `((name Trait ...) ...)` in declaration order,
// accepting a bare `a` for an unconstrained parameter and `(a Ord ...)` for a constrained one.
func xaTrPimplTps(xs any, disp any, seen any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(xs) == nil) {
		panic(alCat("Impl error: malformed type parameter list of impl of trait ", disp))
	} else {
		p := alHead(xs)
		s := func() any {
			if (symbolp(p) && (!(p == nil))) {
				return p
			} else if (pairp(p) && alTruthy(xaProperListP(p)) && symbolp(alHead(p)) && (!(alHead(p) == nil))) {
				return alHead(p)
			} else {
				panic(alCat("Impl error: malformed type parameter list of impl of trait ", disp))
			}
		}()
		nm := stringDowncase(alStr(s))
		_v := func() any {
			if (alTruthy(xaPrimTypeNameP(nm)) ||
				alTruthy(xaSymBangP(s)) ||
				(stringFind(alStr(s), "/", 0) >= 0) ||
				alTruthy(xaSbHasP(nm, seen))) {
				panic(alCat("Impl error: invalid type parameter ", alCat(alStr(s), alCat(" of impl of trait ", disp))))
			} else {
				return true
			}
		}()
		ts := func() any { if pairp(p) { return xaTrCnames(alTail(p), alCat("impl of trait ", disp), alStr(s), nil) }; return nil }()
		return xaTrPimplTps(alTail(xs), disp, xaAvlPut(nm, true, seen), alCons(alCons(nm, ts), acc))
	}
}

// Header type parameters of the templates one parameterized impl lowers to, mirroring its own declaration.
func xaTrPimplHps(tps any, acc any) any {
	if (tps == nil) {
		return reverse(acc)
	} else {
		p := alHead(tps)
		return xaTrPimplHps(
			alTail(tps),
			alCons(func() any { if (alTail(p) == nil) { return alSym(alHead(p)) }; return alCons(alSym(alHead(p)), xaTrSyms(alTail(p), nil)) }(), acc),
		)
	}
}

// Lowercase names of the target arguments of a parameterized impl `(C a b)`, or nil when any argument is not a
// distinct type parameter the impl declares: a blanket impl abstracts over its whole target, never over part.
func xaTrTargNames(xs any, tps any, seen any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(xs) == nil) {
		return nil
	} else if ((symbolp(alHead(xs)) && (!(alHead(xs) == nil))) == nil) {
		return nil
	} else {
		nm := stringDowncase(alStr(alHead(xs)))
		if ((xaTrCpMemberP(nm, tps) == nil) || alTruthy(xaSbHasP(nm, seen))) {
			return nil
		} else {
			return xaTrTargNames(alTail(xs), tps, xaAvlPut(nm, true, seen), alCons(nm, acc))
		}
	}
}

// Validates every constraint of a parameterized impl's type parameters against the declared traits.
func xaTrChkPimplTps(tps any, disp any, ctx any) any {
	if (tps == nil) {
		return true
	} else {
		_c := xaTrChkTraits(alTail(alHead(tps)), alHead(alHead(tps)), alCat("impl of trait ", disp), ctx)
		return xaTrChkPimplTps(alTail(tps), disp, ctx)
	}
}

// Validates one `(impl ((a Trait) ...) (Trait (C a ...)) (def method ...) ...)` and returns
// `(method-templates . ctx)`. Coherence is enforced here: one parameterized impl per trait and constructor,
// and never alongside a concrete impl of the same trait for a target of that constructor.
func xaTrLowerPimpl(f any, ctx any) any {
	tpsraw := nth(1, f)
	hdr := nth(2, f)
	_sh := func() any {
		if (alTruthy(xaProperListP(f)) &&
			alTruthy(xaProperListP(hdr)) &&
			symbolp(alHead(hdr)) &&
			pairp(alTail(hdr)) &&
			(alTail(alTail(hdr)) == nil)) {
			return true
		} else {
			panic("Impl error: expected (impl ((a Trait) ...) (Trait (C a ...)) (def method ...) ...)")
		}
	}()
	tdisp := alStr(alHead(hdr))
	tlow := stringDowncase(tdisp)
	trhit := xaAvlGet(alCat("t:", tlow), ctx)
	_tk := func() any { if (trhit == nil) { return func() any { panic(alCat("Impl error: unknown trait ", tdisp)) }() }; return true }()
	trec := alTail(trhit)
	psplit := xaTrefPimplSplit(tpsraw, tdisp, nil, nil, nil)
	tps0 := xaTrPimplTps(alHead(psplit), tdisp, nil, nil)
	_ct := xaTrChkPimplTps(tps0, tdisp, ctx)
	_cs := xaTrefChkShorthand(tps0, alCat("impl of trait ", tdisp), ctx)
	wcons := xaTrefWcons(nth(2, psplit), nth(1, psplit), alCat("impl of trait ", tdisp), ctx, nil)
	_dt := xaTrefChkDetermined(nth(1, psplit), wcons, tdisp)
	tps := xaTrefMergeIvars(tps0, wcons, nil)
	tysym := nth(1, hdr)
	tydisp := xaTrTyShow(tysym)
	_tc := func() any {
		if (pairp(tysym) &&
			alTruthy(xaProperListP(tysym)) &&
			symbolp(alHead(tysym)) &&
			(!(alHead(tysym) == nil)) &&
			pairp(alTail(tysym))) {
			return true
		} else {
			panic(alCat("Impl error: invalid target type ", alCat(tydisp, alCat(" for trait ", tdisp))))
		}
	}()
	chead := stringDowncase(alStr(alHead(tysym)))
	targs := xaTrTargNames(alTail(tysym), tps, nil, nil)
	_ta := func() any { if (alTruthy(targs) && alEqual(xaListLen(targs), xaListLen(tps))) { return true }; return func() any { panic(alCat("Impl error: target ", alCat(tydisp, alCat(" of trait ", alCat(tdisp, " must apply its constructor to each declared type parameter exactly once"))))) }() }()
	_ca := xaTrChkCtor(chead, xaListLen(targs), tdisp, tydisp, ctx)
	pkey := alCat("p:", xaTrK2(tlow, chead))
	_dup := func() any { if alTruthy(xaSbHasP(pkey, ctx)) { return func() any { panic(alCat("Impl error: overlapping impls of trait ", alCat(tdisp, alCat(" for ", alCat(tydisp, " and for an earlier target of the same constructor"))))) }() }; return true }()
	hps := xaTrefPimplHps(xaTrPimplHps(tps0, nil), nth(1, psplit), nth(2, psplit))
	hcomp := xaTrZenc(chead)
	ds := alTail(alTail(alTail(f)))
	_d0 := func() any { if pairp(ds) { return true }; return func() any { panic(alCat("Impl error: impl of trait ", alCat(tdisp, alCat(" for ", alCat(tydisp, " has no methods"))))) }() }()
	lr := xaTrLowerMethods(ds, trec, tlow, tdisp, hcomp, tydisp, tysym, hps, nil, nil, ctx)
	inh := xaTrInheritMethods(
		nth(2, trec),
		alTail(lr),
		tlow,
		nth(1, trec),
		tdisp,
		hcomp,
		tydisp,
		tysym,
		hps,
		ctx,
		nil,
	)
	ctx1 := xaAvlPut(pkey, []any{tps, targs, tysym, tydisp}, ctx)
	return alCons(xaAppendFast(alHead(lr), inh), xaTrNoteImpl(tlow, tdisp, tysym, tydisp, tps, xaTrNoteInherited(inh, xaTrNameMod(tlow), ctx1)))
}

// Tests whether any header parameter carries a `(a Trait ...)` constraint list.
func xaTrCparamListP(ps any) any {
	if (ps == nil) {
		return nil
	} else if (pairp(ps) == nil) {
		return nil
	} else if pairp(alHead(ps)) {
		return true
	} else if (symbolp(alHead(ps)) &&
		(!(alHead(ps) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(ps))), ":where")) {
		return true
	} else {
		return xaTrCparamListP(alTail(ps))
	}
}

// Tests whether a `def` header declares at least one trait-constrained type parameter.
func xaTrCparamHdrP(hdr any) any {
	if (pairp(hdr) && alTruthy(xaProperListP(hdr))) {
		return xaTrCparamListP(alTail(hdr))
	} else {
		return nil
	}
}

// Lowercase name a `def`/`def-`/`defun`/`defun-local` header declares, or nil for a malformed header; both the
// plain `(def f ...)` and the generic `(def (f a) ...)` spellings are accepted without validating them yet.
func xaTrDefName(f any) any {
	nm := xaDefHdrName(nth(1, f))
	if ((nm == nil) || (symbolp(nm) == nil)) {
		return nil
	} else {
		return stringDowncase(alStr(nm))
	}
}

// Tests whether a name intrudes on the `__xat_` namespace the trait lowering owns (impl helpers
// `__xat_impl_<trait>_<type>_<method>`, specializations `<fn>__xat_<type>...` and template checks).
func xaTrReservedNameP(nm any) any {
	if (nm == nil) {
		return nil
	} else {
		return (stringFind(nm, "__xat_", 0) >= 0)
	}
}

// Lowercase names of the fields of a struct or of one ADT variant (`f` or `(f T)` entries): every generated
// accessor and updater name is derived from one of them.
func xaTrFieldNames(fields any, acc any) any {
	if (pairp(fields) == nil) {
		return acc
	} else {
		fl := alHead(fields)
		nm := func() any {
			if (symbolp(fl) && (!(fl == nil))) {
				return stringDowncase(alStr(fl))
			} else if (pairp(fl) && symbolp(alHead(fl)) && (!(alHead(fl) == nil))) {
				return stringDowncase(alStr(alHead(fl)))
			} else {
				return nil
			}
		}()
		return xaTrFieldNames(
			alTail(fields),
			func() any { if (nm == nil) { return acc }; return alCons(nm, acc) }(),
		)
	}
}

// Lowercase names the variants of one `data` declaration bind: each constructor and its field names.
func xaTrVariantNames(vars any, acc any) any {
	if (pairp(vars) == nil) {
		return acc
	} else {
		v := alHead(vars)
		return xaTrVariantNames(
			alTail(vars),
			func() any {
				if (symbolp(v) && (!(v == nil))) {
					return alCons(stringDowncase(alStr(v)), acc)
				} else if (pairp(v) && symbolp(alHead(v)) && (!(alHead(v) == nil))) {
					return xaTrFieldNames(alTail(v), alCons(stringDowncase(alStr(alHead(v))), acc))
				} else {
					return acc
				}
			}(),
		)
	}
}

// Lowercase names of the methods a trait declaration introduces as global call names, a default method's own
// name included (its entry is headed by the `def` keyword, not by the method name).
func xaTrMethodNames(ms any, acc any) any {
	if (pairp(ms) == nil) {
		return acc
	} else {
		return xaTrMethodNames(alTail(ms), xaTrConsMethodName(alHead(ms), acc))
	}
}

// Name one trait body entry binds as a global call name, or the accumulator unchanged for an entry that binds
// none (the `:super` keyword and the supertrait clauses that follow it).
func xaTrConsMethodName(m any, acc any) any {
	if alTruthy(xaTrDmethodP(m)) {
		return alCons(stringDowncase(alStr(nth(1, m))), acc)
	} else if (pairp(m) && symbolp(alHead(m)) && (!(alHead(m) == nil))) {
		return alCons(stringDowncase(alStr(alHead(m))), acc)
	} else {
		return acc
	}
}

// Lowercase names one top-level form binds: a definition, macro, FFI import or `defvar` name, a struct or ADT
// with its fields, variants and variant fields, a type alias, or a trait with its methods. A form left wrapped
// by module flattening is read through its `__xa_mod_top` wrapper. Every name a generated helper (`make-`, `-p`,
// accessor, updater, constructor) can be derived from is included.
func xaTrBinderNames(f any) any {
	if ((pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) == nil) {
		return nil
	} else {
		hn := stringDowncase(alStr(alHead(f)))
		disp := xaTrHdrDisp(nth(1, f))
		if alEqual(hn, "__xa_mod_top") {
			if pairp(alTail(alTail(f))) {
				return xaTrBinderNames(nth(2, f))
			} else {
				return nil
			}
		} else if alTruthy(xaStrIn(hn, "def", "def-", "defun", "defun-local")) {
			nm := xaTrDefName(f)
			if (nm == nil) {
				return nil
			} else {
				return []any{nm}
			}
		} else if alTruthy(xaStrIn(hn, "defmacro", "extern-c", "defvar")) {
			if (symbolp(nth(1, f)) && (!(nth(1, f) == nil))) {
				return []any{stringDowncase(alStr(nth(1, f)))}
			} else {
				return nil
			}
		} else if (disp == nil) {
			return nil
		} else if alTruthy(xaStrIn(hn, "struct", "defstruct")) {
			return xaTrFieldNames(alTail(alTail(f)), []any{stringDowncase(disp)})
		} else if alEqual(hn, "data") {
			return xaTrVariantNames(alTail(alTail(f)), []any{stringDowncase(disp)})
		} else if alEqual(hn, "type") {
			return []any{stringDowncase(disp)}
		} else if alEqual(hn, "trait") {
			return xaTrMethodNames(alTail(alTail(f)), []any{stringDowncase(disp)})
		} else {
			return nil
		}
	}
}

// First name of a list that intrudes on the reserved `__xat_` namespace, or nil.
func xaTrFirstReserved(nms any) any {
	if (nms == nil) {
		return nil
	} else if alTruthy(xaTrReservedNameP(alHead(nms))) {
		return alHead(nms)
	} else {
		return xaTrFirstReserved(alTail(nms))
	}
}

// Fails closed before the trait passes lower anything when user source binds a `__xat_` name at the top level:
// a definition, an ADT constructor or field, a struct, macro, FFI import or alias so named would otherwise
// silently take the place of a generated impl helper or specialization. Only binders are rejected, so a program
// may still call a generated name by the shared naming contract.
func xaTrChkReserved(forms any) any {
	if (forms == nil) {
		return true
	} else {
		bad := xaTrFirstReserved(xaTrBinderNames(alHead(forms)))
		if (bad == nil) {
			return xaTrChkReserved(alTail(forms))
		} else {
			panic(alCat("Trait error: forbidden internal compiler name ", alCat(bad, ": the __xat_ prefix is reserved for trait lowering")))
		}
	}
}

// Detects forms the compiler itself prepared: the embedded stdlib region `(__xa_std_begin)` is only added by
// `xa-prep-std-forms` after a full expansion, and user source can never spell an `__xa_` form. The sandbox and
// JIT front ends re-scan their own expansion through `xa-scan-top-loop`, so this marks a second run in which
// every `__xat_` definition is a helper the first run generated.
func xaTrPreparedP(forms any) any {
	if (forms == nil) {
		return nil
	} else if (pairp(alHead(forms)) && alEqual(alHead(alHead(forms)), alSym("__xa_std_begin"))) {
		return true
	} else {
		return xaTrPreparedP(alTail(forms))
	}
}

// Scans the top level for trait syntax, constrained generic headers, or a binder taking a reserved name.
func xaTrNeedsLoop(forms any) any {
	if (forms == nil) {
		return nil
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "trait") || alEqual(hn, "impl")) {
				return true
			} else if (alTruthy(xaStrIn(hn, "def", "def-", "defun", "defun-local")) &&
				alTruthy(xaTrCparamHdrP(nth(1, f)))) {
				return true
			} else if (!(xaTrFirstReserved(xaTrBinderNames(f)) == nil)) {
				return true
			} else if alTruthy(xaTrdynNeedsP([]any{f}, 0)) {
				return true
			} else {
				return xaTrNeedsLoop(alTail(forms))
			}
		} else {
			return xaTrNeedsLoop(alTail(forms))
		}
	}
}

// Whole-program gate: both trait passes are skipped unless the program uses the feature at all. A binder taking
// a reserved `__xat_` name counts, so Pass A reaches it and rejects it even in a trait-free program. Forms the
// compiler already expanded (`xa-tr-prepared-p`) never need the passes again: re-running Pass A there would
// reject the impl helpers and specializations the first run generated, so the passes are idempotent.
func xaTrNeedsP(forms any) any {
	if alTruthy(xaTrPreparedP(forms)) {
		return nil
	} else {
		return xaTrNeedsLoop(forms)
	}
}

// Separate-compilation gate: a unit with no trait syntax of its own still needs both passes when a sibling's
// XIF1 preamble carries trait or impl metadata, which is the only way its trait-method calls resolve.
func xaTrIfmNeedsP(ifm any) any {
	if (ifm == nil) {
		return nil
	} else {
		f := alHead(ifm)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alTruthy(xaStrIn(
				stringDowncase(alStr(alHead(f))),
				"__xa_trait_meta",
				"__xa_impl_meta",
				"__xa_trait_meta2",
				"__xa_impl_meta2",
			))) {
			return true
		} else {
			return xaTrIfmNeedsP(alTail(ifm))
		}
	}
}

// Module a surface `(impl ...)` block was written in: the prefix module flattening gave its method definitions,
// or nil for an impl written at the top level. The lowered helpers of a module's impl keep that module's
// privacy, so its methods may call the module's own private helpers exactly as its functions do.
func xaTrImplOwner(f any) any {
	return xaTrImplOwnerLoop(alTail(f))
}

// First module prefix a method definition inside an impl block carries, skipping the header forms that
// precede it (a parameterized impl writes its type parameters and target before the first `def`).
func xaTrImplOwnerLoop(xs any) any {
	if (pairp(xs) == nil) {
		return nil
	} else if (pairp(alHead(xs)) &&
		symbolp(alHead(alHead(xs))) &&
		(!(alHead(alHead(xs)) == nil)) &&
		alTruthy(xaStrIn(stringDowncase(alStr(alHead(alHead(xs)))), "def", "defun", "def-", "defun-local")) &&
		pairp(alTail(alHead(xs))) &&
		symbolp(nth(1, alHead(xs))) &&
		(!(nth(1, alHead(xs)) == nil))) {
		return xaTrNameMod(stringDowncase(alStr(nth(1, alHead(xs)))))
	} else {
		return xaTrImplOwnerLoop(alTail(xs))
	}
}

// Records the module that wrote one impl against each helper its methods lowered to, under the `io:` keys
// `xa-tr-own-privs` reads back. The helpers carry the shared global naming contract, so their own names cannot
// say which module's private helpers their bodies may call.
func xaTrNoteOwners(ds any, owner any, ctx any) any {
	if (ds == nil) {
		return ctx
	} else {
		nm := xaTrDefName(alHead(ds))
		return xaTrNoteOwners(
			alTail(ds),
			owner,
			func() any { if ((nm == nil) || alTruthy(xaSbHasP(alCat("io:", nm), ctx))) { return ctx }; return xaAvlPut(alCat("io:", nm), owner, ctx) }(),
		)
	}
}

// Records the trait's own module as the owner of every default method body an impl inherits. That body is the
// trait declaration's code, copied verbatim from inside `(module m ...)`, so it keeps the privacy of the
// module that wrote it and may call that module's `def-` helpers even when the impl itself is written outside
// `m`. A written impl method records the module that wrote the impl instead, which `xa-tr-lower-loop` does
// afterwards and which never overwrites an owner recorded here.
func xaTrNoteInherited(ds any, tmod any, ctx any) any {
	if (tmod == nil) {
		return ctx
	} else {
		return xaTrNoteOwners(ds, tmod, ctx)
	}
}

// Rewrites the program, dropping trait declarations and replacing each impl with its lowered methods.
func xaTrLowerLoop(forms any, ctx any, acc any) any {
	if (forms == nil) {
		return alCons(reverse(acc), ctx)
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "trait") {
				return xaTrLowerLoop(alTail(forms), ctx, acc)
			} else if alEqual(hn, "impl") {
				_rt := xaTrmpChkRecTargets(f, ctx)
				r := func() any {
					if alTruthy(xaTrmpImplFormP(f, ctx)) {
						return xaTrmpLowerImpl(f, ctx)
					} else if alTruthy(xaTrPimplFormP(f)) {
						return xaTrLowerPimpl(f, ctx)
					} else {
						return xaTrLowerImpl(f, ctx)
					}
				}()
				own := xaTrImplOwner(f)
				ctx1 := func() any { if (own == nil) { return alTail(r) }; return xaTrNoteOwners(alHead(r), own, alTail(r)) }()
				return xaTrLowerLoop(alTail(forms), ctx1, xaAppendFast(reverse(alHead(r)), acc))
			} else {
				return xaTrLowerLoop(alTail(forms), ctx, alCons(f, acc))
			}
		} else {
			return xaTrLowerLoop(alTail(forms), ctx, alCons(f, acc))
		}
	}
}

// Tests whether a type implements a trait through a registered impl of its exact shape, or through the
// parameterized impl of its constructor: the structural coherence question a supertrait obligation asks.
func xaTrHasAnyImplP(tlow any, ty any, ctx any) any {
	ident := xaTrTyIdent(ty)
	head := xaTrTyHead(ty)
	return alOr(
		alAnd(ident, func() any { return xaSbHasP(alCat("i:", xaTrK2(tlow, ident)), ctx) }),
		func() any {
			return alAnd(
				pairp(ty),
				func() any {
					return alAnd(head, func() any { return xaSbHasP(alCat("p:", xaTrK2(tlow, head)), ctx) })
				},
			)
		},
	)
}

// Fails closed when one impl's target type implements the trait but not every supertrait the trait requires.
func xaTrChkSuperList(ss any, rec any, ctx any) any {
	if (ss == nil) {
		return true
	} else if alTruthy(xaTrSuperOkP(alHead(ss), rec, ctx)) {
		return xaTrChkSuperList(alTail(ss), rec, ctx)
	} else {
		panic(alCat("Impl error: type ", alCat(nth(3, rec), alCat(" must implement supertrait ", alCat(xaTrTraitDisp(alHead(ss), ctx), alCat(" required by ", nth(1, rec)))))))
	}
}

// Tests one supertrait obligation of one impl. A concrete impl asks only whether its target implements the
// supertrait; a parameterized impl is held to the same obligation structurally, over its whole constructor.
func xaTrSuperOkP(slow any, rec any, ctx any) any {
	ty := nth(2, rec)
	cps := xaNthSafe(4, rec)
	if (cps == nil) {
		return xaTrHasAnyImplP(slow, ty, ctx)
	} else {
		return xaTrPsuperOkP(slow, ty, cps, ctx)
	}
}

// Tests the supertrait obligation of a parameterized impl `(impl ((a Bounds) ...) (Trait (C a ...)) ...)`.
// A concrete impl of the exact target satisfies it; otherwise the supertrait needs a parameterized impl of
// the same constructor whose own element constraints this impl's bounds already entail. That is what rejects
// `(impl (a) (Ord (list a)) ...)` beside `(impl ((a Eq)) (Eq (list a)) ...)`: the unconstrained `a` cannot
// promise the `Eq a` the supertrait's impl demands, so no `Eq (list a)` exists for every `a`.
func xaTrPsuperOkP(slow any, ty any, cps any, ctx any) any {
	ident := xaTrTyIdent(ty)
	head := func() any { if (pairp(ty) && alTruthy(xaProperListP(ty))) { return xaTrTyHead(ty) }; return nil }()
	hit := func() any { if (head == nil) { return nil }; return xaAvlGet(alCat("p:", xaTrK2(slow, head)), ctx) }()
	if (alTruthy(ident) && alTruthy(xaSbHasP(alCat("i:", xaTrK2(slow, ident)), ctx))) {
		return true
	} else if (hit == nil) {
		return nil
	} else {
		return xaTrEntailArgs(nth(0, alTail(hit)), alTail(ty), cps, ctx)
	}
}

// Tests that every element constraint the supertrait's parameterized impl places on its type argument in one
// position is already carried by the bound this impl declares on the parameter in that position.
func xaTrEntailArgs(stps any, targs any, cps any, ctx any) any {
	if (stps == nil) {
		return true
	} else if (pairp(targs) == nil) {
		return nil
	} else if alTruthy(xaTrEntailOne(alTail(alHead(stps)), alHead(targs), cps, ctx)) {
		return xaTrEntailArgs(alTail(stps), alTail(targs), cps, ctx)
	} else {
		return nil
	}
}

// Tests that the bounds this impl declares on one of its type parameters cover every trait `need` lists, the
// supertrait closure of those bounds included.
func xaTrEntailOne(need any, a any, cps any, ctx any) any {
	nm := func() any { if (symbolp(a) && (!(a == nil))) { return stringDowncase(alStr(a)) }; return nil }()
	hit := func() any { if (nm == nil) { return nil }; return xaTrCpAssoc(nm, cps) }()
	have := func() any { if (hit == nil) { return nil }; return xaTrLowList(xaTrCloseBounds(alTail(hit), ctx), nil) }()
	return xaTrTraitsCoverP(xaTrLowList(need, nil), have)
}

// The `(name . bounds)` entry one type parameter has in a constraint list, or nil when it is not there.
func xaTrCpAssoc(nm any, cps any) any {
	if (cps == nil) {
		return nil
	} else if alEqual(nm, alHead(alHead(cps))) {
		return alHead(cps)
	} else {
		return xaTrCpAssoc(nm, alTail(cps))
	}
}

// Tests that every lowercase trait name of `need` occurs in `have`.
func xaTrTraitsCoverP(need any, have any) any {
	if (need == nil) {
		return true
	} else if alTruthy(xaTrEffMemberP(alHead(need), have)) {
		return xaTrTraitsCoverP(alTail(need), have)
	} else {
		return nil
	}
}

// Checks the supertrait obligation of every impl the unit lowered, concrete and parameterized alike. It runs
// once the whole top level is lowered, so an `(impl (Eq T) ...)` may be written after the `(impl (Ord T) ...)`
// whose supertrait it satisfies, and a parameterized target is satisfied by a parameterized supertrait impl of
// the same constructor.
func xaTrChkSupers(notes any, ctx any) any {
	if (notes == nil) {
		return true
	} else {
		_c := xaTrChkSuperList(xaTrAllSupers(nth(0, alHead(notes)), ctx), alHead(notes), ctx)
		return xaTrChkSupers(alTail(notes), ctx)
	}
}

// Pass A entry point: `(forms . ctx)` with traits validated, impls lowered and declarations removed. The unit's ADT
// variants ride in the context for the carried-contract capture check (`xa-tr-ref-tn`).
func xaTrPassA(forms any, seedctx any) any {
	_rsv := xaTrChkReserved(forms)
	ctx00 := xaTrAliasEnv(forms, seedctx)
	ctx0 := xaAvlPut(" ?rtn", xaRefCollectVars(forms, nil), ctx00)
	r := xaTrdynPassA(
		forms,
		xaTrLowerLoop(forms, xaTrCollectTraits(forms, xaTrCollectTypes(forms, ctx0)), nil),
	)
	_sup := xaTrChkSupers(xaTrImplNotes(alTail(r)), alTail(r))
	_msup := xaTrmpChkSupers(xaTrmpNotes(alTail(r)), alTail(r))
	return xaTrxuPassAPost(forms, r)
}

// Renders one trait method as its metadata tuple `(<method> ((<param> <type>) ...) <ret> (<effect> ...))`, with a
// fifth `((requires ...) (ensures ...) ...)` slot when the method declares contracts, so an impl in a sibling
// unit carries the trait's contracts exactly as an impl in the declaring unit does.
func xaTrMetaMethods(recs any, acc any) any {
	if (recs == nil) {
		return reverse(acc)
	} else {
		r := alHead(recs)
		ctrs := xaNthSafe(6, r)
		base := []any{nth(1, r), xaTrMetaParams(nth(2, r), nil), nth(3, r), nth(4, r)}
		return xaTrMetaMethods(
			alTail(recs),
			alCons(func() any { if (ctrs == nil) { return base }; return xaAppendFast(base, []any{ctrs}) }(), acc),
		)
	}
}

// Renders a trait method's parameters as `(<name> <type>)` lists, the one shape the XIF1 line protocol, the
// linker's validator and `xa-tr-seed-params` all agree on (the trait table's own `(name . type)` pairs never
// cross a unit boundary).
func xaTrMetaParams(ps any, acc any) any {
	if (pairp(ps) == nil) {
		return reverse(acc)
	} else {
		return xaTrMetaParams(alTail(ps), alCons([]any{alHead(alHead(ps)), alTail(alHead(ps))}, acc))
	}
}

// Rebuilds the `(name . type)` parameter pairs of a seeded trait method from its metadata tuple.
func xaTrSeedParams(ps any, acc any) any {
	if (pairp(ps) == nil) {
		return reverse(acc)
	} else {
		return xaTrSeedParams(alTail(ps), alCons(alCons(nth(0, alHead(ps)), nth(1, alHead(ps))), acc))
	}
}

// Metadata record of one trait the unit declares itself, read back from the validated trait table. A trait
// with supertraits carries them in a sixth slot, so a sibling unit's `(impl (Ord T) ...)` is held to the same
// supertrait obligation as one written beside the declaration; a trait with none keeps the five-slot record.
func xaTrTraitMeta(tlow any, ctx any) any {
	hit := xaAvlGet(alCat("t:", tlow), ctx)
	if (hit == nil) {
		return nil
	} else {
		v := alTail(hit)
		sup := xaNthSafe(3, v)
		base := []any{alSym("__xa_trait_meta"), tlow, nth(0, v), nth(1, v), xaTrMetaMethods(nth(2, v), nil)}
		if (sup == nil) {
			return base
		} else {
			return xaAppendFast(base, []any{sup})
		}
	}
}

// Metadata record of one impl the unit provides, naming each method it defines under the shared mangling contract,
// read from the impl block itself rather than the trait table. A parameterized impl passes its type-parameter list as `bp`: its record names the target CONSTRUCTOR, lists the `__xat_bimpl_` templates and carries a fifth constraint slot, so the linker rejects two units implementing one trait for one whole constructor.
func xaTrImplMeta(f any, tlow any, tylow any, bp any) any {
	ms := func() any {
		if (tylow == nil) {
			return nil
		} else {
			return xaTrImplMetaMethods(
				func() any { if alTruthy(bp) { return alTail(alTail(alTail(f))) }; return alTail(alTail(f)) }(),
				tlow,
				tylow,
				bp,
				nil,
			)
		}
	}()
	if (ms == nil) {
		return nil
	} else if alTruthy(bp) {
		return []any{alSym("__xa_impl_meta"), tlow, tylow, ms, xaTrBimplCons(bp, nil)}
	} else {
		return []any{alSym("__xa_impl_meta"), tlow, tylow, ms}
	}
}

// Collects the `(<method> <mangled>)` pairs of the methods one impl block defines.
func xaTrImplMetaMethods(ds any, tlow any, tylow any, bp any, acc any) any {
	if (pairp(ds) == nil) {
		return reverse(acc)
	} else {
		d := alHead(ds)
		nm := func() any {
			if (pairp(d) &&
				symbolp(alHead(d)) &&
				pairp(alTail(d)) &&
				symbolp(nth(1, d)) &&
				alTruthy(xaStrIn(stringDowncase(alStr(alHead(d))), "def", "defun", "def-", "defun-local"))) {
				return xaTrBaseName(stringDowncase(alStr(nth(1, d))))
			} else {
				return nil
			}
		}()
		return xaTrImplMetaMethods(
			alTail(ds),
			tlow,
			tylow,
			bp,
			func() any {
				if (nm == nil) {
					return acc
				} else {
					return alCons([]any{
						nm,
						func() any { if alTruthy(bp) { return xaTrBimplName(tlow, xaTrZenc(tylow), nm) }; return xaTrImplName(tlow, tylow, nm) }(),
					}, acc)
				}
			}(),
		)
	}
}

// Walks the unit's own top level, emitting one metadata record per `trait` and per `impl` it declares. A trait
// or impl seeded from a sibling's interface is deliberately not re-emitted: exactly one unit owns each, which
// is what lets the linker reject a duplicate across units.
func xaTrMetasLoop(forms any, ctx any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			hdr := nth(1, f)
			hok := (pairp(hdr) && symbolp(alHead(hdr)))
			if (alEqual(hn, "trait") && alTruthy(hok)) {
				return xaTrMetasLoop(
					alTail(forms),
					ctx,
					xaTrConsMeta(xaTrmpTraitMetaAny(stringDowncase(alStr(alHead(hdr))), ctx), acc),
				)
			} else if alEqual(hn, "impl") {
				return xaTrMetasLoop(alTail(forms), ctx, xaTrConsMeta(xaTrmpImplMetaAny(f, hdr, ctx), acc))
			} else {
				return xaTrMetasLoop(alTail(forms), ctx, acc)
			}
		} else {
			return xaTrMetasLoop(alTail(forms), ctx, acc)
		}
	}
}

// Accumulates one metadata record, dropping the nil a malformed declaration yields (the unit's own compile
// reports it; interface derivation never turns a diagnostic into a crash).
func xaTrConsMeta(m any, acc any) any {
	if (m == nil) {
		return acc
	} else {
		return alCons(m, acc)
	}
}

// Exposes a unit's own trait and impl metadata for cross-unit seeding, nil for the common unit that declares
// neither. `xa-xao-iface` emits each record as an XIF1 `M` line.
func xaTrMetas(forms any) any {
	if (xaTrDeclP(forms) == nil) {
		return nil
	} else {
		return xaTrMetasLoop(
			forms,
			xaTrCollectTraits(forms, xaAvlPut(" ?iface", true, xaTrAliasEnv(forms, nil))),
			nil,
		)
	}
}

// Cheap gate: does the unit declare any `trait` or `impl` of its own?
func xaTrDeclP(forms any) any {
	if (forms == nil) {
		return nil
	} else if (pairp(alHead(forms)) &&
		symbolp(alHead(alHead(forms))) &&
		pairp(alTail(alHead(forms))) &&
		alTruthy(xaStrIn(stringDowncase(alStr(alHead(alHead(forms)))), "trait", "impl"))) {
		return true
	} else {
		return xaTrDeclP(alTail(forms))
	}
}

// Rebuilds the trait table of a sibling unit from its `__xa_trait_meta` records, the supertraits of its
// optional sixth slot included, so a supertrait obligation a sibling unit declared is enforced on an impl
// written here exactly as on one written beside the declaration.
func xaTrSeedTrait(f any, ctx any) any {
	tlow := nth(1, f)
	recs := xaTrSeedMethods(nth(4, f), nth(3, f), nil)
	sup := xaTrSeedSupers(xaNthSafe(5, f), nil)
	ctx1 := xaAvlPut(alCat("t:", tlow), []any{nth(2, f), nth(3, f), recs, sup}, ctx)
	return xaTrAddMethods(recs, tlow, ctx1)
}

// Lowercases the supertrait names of a seeded trait record; the trait table holds every trait name lowercased.
func xaTrSeedSupers(ss any, acc any) any {
	if (pairp(ss) == nil) {
		return reverse(acc)
	} else if stringp(alHead(ss)) {
		return xaTrSeedSupers(alTail(ss), alCons(stringDowncase(alHead(ss)), acc))
	} else {
		return xaTrSeedSupers(alTail(ss), acc)
	}
}

// Rebuilds the method records of a seeded trait, recomputing each dispatch index and keeping the contracts its
// optional fifth slot carries.
func xaTrSeedMethods(ms any, tp any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else {
		m := alHead(ms)
		ps := xaTrSeedParams(nth(1, m), nil)
		return xaTrSeedMethods(
			alTail(ms),
			tp,
			alCons([]any{
				stringDowncase(nth(0, m)),
				nth(0, m),
				ps,
				nth(2, m),
				nth(3, m),
				xaTrDispIdx(ps, tp, 0),
				xaNthSafe(4, m),
			}, acc),
		)
	}
}

// Registers one seeded `__xa_impl_meta` record so its methods dispatch like a local impl. Seeded impls always name a
// plain type, so the mangled component is that name's own z-encoding; a 5-slot blanket-impl coherence record names a constructor, not a type, and seeds nothing (the linker alone enforces it).
func xaTrSeedImpl(f any, ctx any) any {
	trhit := xaAvlGet(alCat("t:", nth(1, f)), ctx)
	if ((trhit == nil) || alEqual(xaListLen(f), 5)) {
		return ctx
	} else {
		return xaTrmpSeedNoteOld(
			f,
			alTail(trhit),
			xaTrRegImplMethods(
				nth(2, alTail(trhit)),
				nth(1, f),
				nth(2, f),
				xaTrZenc(nth(2, f)),
				xaAvlPut(alCat("i:", xaTrK2(nth(1, f), nth(2, f))), nth(2, f), ctx),
			),
		)
	}
}

// Tests whether a metadata slot holds a non-empty string, the shape every name slot of a trait or impl record
// must take before it may seed this unit's trait table.
func xaTrMetaStrP(x any) any {
	return (stringp(x) && (alLen(x) > 0))
}

// Validates the `(("<param>" <type>) ...)` parameter list of one seeded trait method.
func xaTrValidParamsP(ps any) any {
	if (ps == nil) {
		return true
	} else if (pairp(ps) == nil) {
		return nil
	} else if (pairp(alHead(ps)) &&
		alTruthy(xaProperListP(alHead(ps))) &&
		alEqual(xaListLen(alHead(ps)), 2) &&
		alTruthy(xaTrMetaStrP(alHead(alHead(ps))))) {
		return xaTrValidParamsP(alTail(ps))
	} else {
		return nil
	}
}

// Validates the effect clause of one seeded trait method: a list of lowercase effect names.
func xaTrValidEffsP(es any) any {
	if (es == nil) {
		return true
	} else if (pairp(es) == nil) {
		return nil
	} else if alTruthy(xaTrMetaStrP(alHead(es))) {
		return xaTrValidEffsP(alTail(es))
	} else {
		return nil
	}
}

// Validates the optional contract slot of a seeded trait method: a non-empty proper list of `requires` / `ensures`
// / `decreases` clauses, each a proper list with at least one predicate.
func xaTrValidCtrsP(cs any) any {
	if (cs == nil) {
		return true
	} else if (pairp(cs) == nil) {
		return nil
	} else if (pairp(alHead(cs)) &&
		alTruthy(xaProperListP(alHead(cs))) &&
		symbolp(alHead(alHead(cs))) &&
		pairp(alTail(alHead(cs))) &&
		alTruthy(xaStrIn(stringDowncase(alStr(alHead(alHead(cs)))), "requires", "ensures", "decreases"))) {
		return xaTrValidCtrsP(alTail(cs))
	} else {
		return nil
	}
}

// Validates the optional supertrait slot of a seeded `__xa_trait_meta` record: a proper list of non-empty
// trait names. It mirrors `xal-xif-trait-supers-p` in `tools/xa_xao_linker.aln` exactly, so both ends of the
// XIF1 interface accept the same records.
func xaTrValidSupersP(ss any) any {
	if (ss == nil) {
		return true
	} else if (pairp(ss) == nil) {
		return nil
	} else if alTruthy(xaTrMetaStrP(alHead(ss))) {
		return xaTrValidSupersP(alTail(ss))
	} else {
		return nil
	}
}

// Validates the method list of a seeded `__xa_trait_meta` record (four slots, or five with contracts).
func xaTrValidMethodsP(ms any) any {
	if (ms == nil) {
		return true
	} else if (pairp(ms) == nil) {
		return nil
	} else if (pairp(alHead(ms)) &&
		alTruthy(xaProperListP(alHead(ms))) &&
		(alEqual(xaListLen(alHead(ms)), 4) ||
			(alEqual(xaListLen(alHead(ms)), 5) &&
				pairp(nth(4, alHead(ms))) &&
				alTruthy(xaTrValidCtrsP(nth(4, alHead(ms)))))) &&
		alTruthy(xaTrMetaStrP(nth(0, alHead(ms)))) &&
		alTruthy(xaTrValidParamsP(nth(1, alHead(ms)))) &&
		(!(nth(2, alHead(ms)) == nil)) &&
		alTruthy(xaTrValidEffsP(nth(3, alHead(ms))))) {
		return xaTrValidMethodsP(alTail(ms))
	} else {
		return nil
	}
}

// Validates the `(("<method>" "<mangled>") ...)` list of a seeded `__xa_impl_meta` record.
func xaTrValidImplMethodsP(ms any) any {
	if (ms == nil) {
		return true
	} else if (pairp(ms) == nil) {
		return nil
	} else if (pairp(alHead(ms)) &&
		alTruthy(xaProperListP(alHead(ms))) &&
		alEqual(xaListLen(alHead(ms)), 2) &&
		alTruthy(xaTrMetaStrP(nth(0, alHead(ms)))) &&
		alTruthy(xaTrMetaStrP(nth(1, alHead(ms))))) {
		return xaTrValidImplMethodsP(alTail(ms))
	} else {
		return nil
	}
}

// Tests whether a sibling unit's interface record is a well-formed trait or impl record; `xa-xao-chk-ifitems`
// fails closed on anything else, so `xa-tr-seed-ctx` only ever walks shapes it can trust. The checks mirror
// `xal-xif-valid-meta-p` in `tools/xa_xao_linker.aln` exactly, so both ends accept the same records.
func xaTrValidMetaP(m any) any {
	h := stringDowncase(alStr(alHead(m)))
	if alTruthy(xaStrIn(h, "__xa_trait_meta2", "__xa_impl_meta2", "__xa_xif_feat")) {
		return xaTrmpValidMetaP(m)
	} else if alEqual(h, "__xa_trait_meta") {
		return alAnd(
			xaProperListP(m),
			func() any {
				return alAnd(
					(xaListLen(m) >= 5),
					func() any {
						return alAnd(
							(xaListLen(m) <= 6),
							func() any {
								return alAnd(
									xaTrMetaStrP(nth(1, m)),
									func() any {
										return alAnd(
											xaTrMetaStrP(nth(2, m)),
											func() any {
												return alAnd(
													xaTrMetaStrP(nth(3, m)),
													func() any {
														return alAnd(
															pairp(nth(4, m)),
															func() any {
																return alAnd(
																	xaProperListP(nth(4, m)),
																	func() any {
																		return alAnd(
																			xaTrValidMethodsP(nth(4, m)),
																			func() any {
																				return alOr(
																					alEqual(xaListLen(m), 5),
																					func() any {
																						return alAnd(xaProperListP(nth(5, m)), func() any { return xaTrValidSupersP(nth(5, m)) })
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
	} else if alEqual(h, "__xa_impl_meta") {
		return alAnd(
			xaProperListP(m),
			func() any {
				return alAnd(
					(xaListLen(m) >= 4),
					func() any {
						return alAnd(
							(xaListLen(m) <= 5),
							func() any {
								return alAnd(
									xaTrMetaStrP(nth(1, m)),
									func() any {
										return alAnd(
											xaTrMetaStrP(nth(2, m)),
											func() any {
												return alAnd(
													pairp(nth(3, m)),
													func() any {
														return alAnd(
															xaProperListP(nth(3, m)),
															func() any {
																return alAnd(
																	xaTrValidImplMethodsP(nth(3, m)),
																	func() any {
																		return alOr(alEqual(xaListLen(m), 4), func() any { return xaTrValidImplConsP(nth(4, m)) })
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

// Seeds the trait table from a sibling unit's interface metadata before Pass A validates this unit, stashing the
// interface forms themselves so `xa-tr-alias-env` can read the type aliases they export.
func xaTrSeedCtx(forms any, ctx any) any {
	return xaTrSeedLoop(xaTrmpImplsLast(forms, nil, nil), xaAvlPut(" ?ifm", forms, ctx))
}

// Records the variant constructors of a sibling ADT (`(("<variant>" tag (field ...) ...) ...)` of its
// `__xa_data_meta`) so a constructor call there infers the data type, as for a local `data` declaration.
func xaTrSeedVariants(vs any, tlow any, ctx any) any {
	if (pairp(vs) == nil) {
		return ctx
	} else if (pairp(alHead(vs)) && stringp(alHead(alHead(vs)))) {
		return xaTrSeedVariants(
			alTail(vs),
			tlow,
			xaAvlPut(alCat("var:", stringDowncase(alHead(alHead(vs)))), tlow, ctx),
		)
	} else {
		return xaTrSeedVariants(alTail(vs), tlow, ctx)
	}
}

// Seeds the trait table with every trait and impl the sibling interface exports, and with the struct and ADT types
// its `__xa_struct_meta` / `__xa_data_meta` records declare, so this unit may implement a trait for a sibling's type.
func xaTrSeedLoop(forms any, ctx any) any {
	if (forms == nil) {
		return ctx
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "__xa_trait_meta") {
				return xaTrSeedLoop(alTail(forms), xaTrSeedTrait(f, ctx))
			} else if alEqual(hn, "__xa_impl_meta") {
				return xaTrSeedLoop(alTail(forms), xaTrSeedImpl(f, ctx))
			} else if alEqual(hn, "__xa_trait_meta2") {
				return xaTrSeedLoop(alTail(forms), xaTrmpSeedTrait2(f, ctx))
			} else if alEqual(hn, "__xa_impl_meta2") {
				return xaTrSeedLoop(alTail(forms), xaTrmpSeedImpl2(f, ctx))
			} else if alTruthy(xaTrxuTdefHeadP(hn)) {
				return xaTrSeedLoop(alTail(forms), xaTrxuSeedTdef(f, ctx))
			} else if (alEqual(hn, "__xa_struct_meta") && stringp(nth(1, f))) {
				low := stringDowncase(nth(1, f))
				return xaTrSeedLoop(
					alTail(forms),
					xaAvlPut(alCat("mk:make-", low), low, xaAvlPut(alCat("ty:", low), low, ctx)),
				)
			} else if (alEqual(hn, "__xa_data_meta") && stringp(nth(1, f))) {
				low := stringDowncase(nth(1, f))
				return xaTrSeedLoop(
					alTail(forms),
					xaTrxuSeedVfields(
						f,
						low,
						xaTrSeedVariants(
							func() any { if pairp(alTail(alTail(alTail(f)))) { return nth(3, f) }; return nil }(),
							low,
							xaAvlPut(alCat("ty:", low), low, xaTrCollectDmeta(f, ctx)),
						),
					),
				)
			} else {
				return xaTrSeedLoop(alTail(forms), ctx)
			}
		} else {
			return xaTrSeedLoop(alTail(forms), ctx)
		}
	}
}

// Unwraps a definition module flattening left inside a `__xa_mod_top` wrapper.
func xaTgxUnwrap(f any) any {
	if (pairp(f) &&
		alEqual(alHead(f), alSym("__xa_mod_top")) &&
		pairp(alTail(f)) &&
		pairp(alTail(alTail(f)))) {
		return nth(2, f)
	} else {
		return f
	}
}

// Lowercase name of a well-formed `def`/`def-`/`defun`/`defun-local` form, or nil for any other form.
func xaTgxDefName(f any) any {
	if (pairp(f) &&
		symbolp(alHead(f)) &&
		pairp(alTail(f)) &&
		pairp(alTail(alTail(f))) &&
		alTruthy(xaStrIn(stringDowncase(alStr(alHead(f))), "def", "def-", "defun", "defun-local"))) {
		return xaTrDefName(f)
	} else {
		return nil
	}
}

// Maps every definition name of an expanded unit to its form (a later definition wins, as it does when compiled);
// generated `__xat_` names (impl helpers, blanket templates) never cross a unit boundary this way.
func xaTgxDefTable(forms any, acc any) any {
	if (pairp(forms) == nil) {
		return acc
	} else {
		f := xaTgxUnwrap(alHead(forms))
		nm := xaTgxDefName(f)
		return xaTgxDefTable(
			alTail(forms),
			func() any { if ((nm == nil) || alTruthy(xaTrReservedNameP(nm))) { return acc }; return xaAvlPut(nm, f, acc) }(),
		)
	}
}

// Tests whether a definition is public: a `def`/`defun` head the module privacy map does not mark private.
func xaTgxPubP(f any, nm any, privmap any) any {
	return alAnd(
		xaStrIn(stringDowncase(alStr(alHead(f))), "def", "defun"),
		func() any {
			return ((privmap == nil) || (xaModPrivHit(nm, privmap) == nil))
		},
	)
}

// Tests whether a definition is a trait-constrained generic template.
func xaTgxTmplP(f any) any {
	return xaTrCparamHdrP(nth(1, f))
}

// Pushes every element of a (possibly dotted) list onto a walk stack, a non-nil dotted tail included.
func xaTgxPushElems(xs any, stk any) any {
	if pairp(xs) {
		return xaTgxPushElems(alTail(xs), alCons(alHead(xs), stk))
	} else if (xs == nil) {
		return stk
	} else {
		return alCons(xs, stk)
	}
}

// Explicit-stack walk collecting the lowercase names of every symbol a form mentions outside quoted data.
func xaTgxSyms(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (symbolp(x) && (!(x == nil))) {
			return xaTgxSyms(rem, xaAvlPut(stringDowncase(alStr(x)), true, acc))
		} else if (pairp(x) == nil) {
			return xaTgxSyms(rem, acc)
		} else if (symbolp(alHead(x)) &&
			(!(alHead(x) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(x))), "quote")) {
			return xaTgxSyms(rem, acc)
		} else {
			return xaTgxSyms(xaTgxPushElems(x, rem), acc)
		}
	}
}

// Sorted lowercase names one definition's parameters, signature and body mention.
func xaTgxDefSyms(f any) any {
	return xaAvlKeysStk([]any{xaTgxSyms([]any{alTail(alTail(f))}, nil)}, nil)
}

// Sorts the names one template body mentions into templates still to visit and ordinary unit functions.
func xaTgxClassify(ks any, self any, dtab any, work any, fs any) any {
	if (ks == nil) {
		return alCons(work, fs)
	} else {
		k := alHead(ks)
		hit := func() any { if alEqual(k, self) { return nil }; return xaAvlGet(k, dtab) }()
		if (hit == nil) {
			return xaTgxClassify(alTail(ks), self, dtab, work, fs)
		} else if alTruthy(xaTgxTmplP(alTail(hit))) {
			return xaTgxClassify(alTail(ks), self, dtab, alCons(k, work), fs)
		} else {
			return xaTgxClassify(alTail(ks), self, dtab, work, xaAvlPut(k, true, fs))
		}
	}
}

// Template closure of a worklist: `(templates . functions)`, the templates reachable through template bodies and
// the ordinary unit functions those bodies name, both as AVL name sets.
func xaTgxClosure(work any, dtab any, ts any, fs any) any {
	if (work == nil) {
		return alCons(ts, fs)
	} else {
		nm := alHead(work)
		if alTruthy(xaSbHasP(nm, ts)) {
			return xaTgxClosure(alTail(work), dtab, ts, fs)
		} else {
			r := xaTgxClassify(xaTgxDefSyms(alTail(xaAvlGet(nm, dtab))), nm, dtab, alTail(work), fs)
			return xaTgxClosure(alHead(r), dtab, xaAvlPut(nm, true, ts), alTail(r))
		}
	}
}

// Tests whether an ordinary function a template calls can be linked from a sibling unit: a private one only when
// module-qualified, and never a variadic or effect-polymorphic definition whose calling convention an untyped
// extern call cannot reproduce (its `&rest` packing and effect instantiation live in the defining unit).
func xaTgxLinkableP(nm any, f any, privmap any) any {
	hdr := nth(1, f)
	ps := nth(2, f)
	return alAnd(
		xaProperListP(ps),
		func() any {
			return alAnd(
				(xaRestMarkerIdx(ps, 0) < 0),
				func() any {
					return alAnd(
						((pairp(hdr) == nil) || (xaXifHdrHasEffvarP(alTail(hdr)) == nil)),
						func() any {
							return alOr(xaTgxPubP(f, nm, privmap), func() any { return (stringFind(nm, "/", 0) > 0) })
						},
					)
				},
			)
		},
	)
}

// Tests every function of a closure with `xa-tgx-linkable-p`.
func xaTgxAllLinkableP(ks any, dtab any, privmap any) any {
	if (ks == nil) {
		return true
	} else if alTruthy(xaTgxLinkableP(alHead(ks), alTail(xaAvlGet(alHead(ks), dtab)), privmap)) {
		return xaTgxAllLinkableP(alTail(ks), dtab, privmap)
	} else {
		return nil
	}
}

// Adds every name of a list to an AVL set.
func xaTgxUnion(ks any, set any) any {
	if (ks == nil) {
		return set
	} else {
		return xaTgxUnion(alTail(ks), xaAvlPut(alHead(ks), true, set))
	}
}

// Names of the public constrained generics of a unit, the roots of everything it publishes.
func xaTgxPubRoots(ks any, dtab any, privmap any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		f := alTail(xaAvlGet(alHead(ks), dtab))
		return xaTgxPubRoots(
			alTail(ks),
			dtab,
			privmap,
			func() any { if (alTruthy(xaTgxTmplP(f)) && alTruthy(xaTgxPubP(f, alHead(ks), privmap))) { return alCons(alHead(ks), acc) }; return acc }(),
		)
	}
}

// Unions the closures of the roots whose closure is entirely linkable: `(templates functions refused)`, where
// `refused` pairs every other root with the first function of its closure a sibling unit cannot link.
func xaTgxPlanRoots(roots any, dtab any, privmap any, ts any, fs any, bad any) any {
	if (roots == nil) {
		return []any{ts, fs, reverse(bad)}
	} else {
		c := xaTgxClosure([]any{alHead(roots)}, dtab, nil, nil)
		fks := xaAvlKeysStk([]any{alTail(c)}, nil)
		nk := xaTgxFirstUnlinkable(fks, dtab, privmap)
		return xaTgxPlanRoots(
			alTail(roots),
			dtab,
			privmap,
			func() any { if (nk == nil) { return xaTgxUnion(xaAvlKeysStk([]any{alHead(c)}, nil), ts) }; return ts }(),
			func() any { if (nk == nil) { return xaTgxUnion(fks, fs) }; return fs }(),
			func() any { if (nk == nil) { return bad }; return alCons(alCons(alHead(roots), nk), bad) }(),
		)
	}
}

// First function of a closure that fails `xa-tgx-linkable-p`, or nil when all of them link.
func xaTgxFirstUnlinkable(ks any, dtab any, privmap any) any {
	if (ks == nil) {
		return nil
	} else if alTruthy(xaTgxLinkableP(alHead(ks), alTail(xaAvlGet(alHead(ks), dtab)), privmap)) {
		return xaTgxFirstUnlinkable(alTail(ks), dtab, privmap)
	} else {
		return alHead(ks)
	}
}

// `(__xa_tgen_none "<name>" "<reason>")` records for the public constrained generics a unit cannot publish, so a
// sibling that calls one gets this diagnostic at compile time instead of an unresolved symbol at link time.
func xaTgxNoneRecords(bad any, acc any) any {
	if (bad == nil) {
		return reverse(acc)
	} else {
		return xaTgxNoneRecords(
			alTail(bad),
			alCons([]any{
				alSym("__xa_tgen_none"),
				alHead(alHead(bad)),
				alCat("it calls ", alCat(alTail(alHead(bad)), ", which no sibling unit can link (a private top-level helper, or a variadic or effect-polymorphic one)")),
			}, acc),
		)
	}
}

// Link-list entry `("<fn>" <arity> <umask> <cmask> <pub> <stub>)` of one ordinary function a published template
// calls: the arity, unique-parameter mask and declared capability mask its compiled export carries, and its
// body-less signature stub (parameters, return type and capability spec), from which a caller's Pass B infers the
// types the call returns and its compile records the unique, typed and effectful signature, exactly as a sibling's
// `S` line would (`xa-tgx-ext-items`).
func xaTgxLinkEntry(nm any, f any, privmap any) any {
	ps := nth(2, f)
	sig := xaSplitDefunSig(alTail(alTail(alTail(f))))
	caps := func() any { if alTruthy(nth(2, sig)) { return alHead(alHead(xaParseFnCapSpecIn(nth(3, sig), nil))) }; return nil }()
	sp := xaXifStripParams(ps, nil)
	ctail := func() any { if alTruthy(nth(2, sig)) { return []any{nth(3, sig), nil} }; return []any{nil} }()
	stub := alCons(alSym("defun"), alCons(nth(1, f), alCons(sp, func() any { if alTruthy(nth(0, sig)) { return alCons(alSym("->"), alCons(nth(1, sig), ctail)) }; return ctail }())))
	return []any{
		nm,
		xaXifParamCount(ps, 0),
		xaXaoPuMask(alHead(xaParseParamUniques(ps, nil, nil)), 0, 0),
		xaCapsToMask(caps),
		func() any { if alTruthy(xaTgxPubP(f, nm, privmap)) { return true }; return nil }(),
		stub,
	}
}

// Link list of one template: an entry for every ordinary unit function its body names.
func xaTgxLinks(ks any, self any, dtab any, privmap any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		hit := func() any { if alEqual(alHead(ks), self) { return nil }; return xaAvlGet(alHead(ks), dtab) }()
		return xaTgxLinks(
			alTail(ks),
			self,
			dtab,
			privmap,
			func() any { if ((hit == nil) || alTruthy(xaTgxTmplP(alTail(hit)))) { return acc }; return alCons(xaTgxLinkEntry(alHead(ks), alTail(hit), privmap), acc) }(),
		)
	}
}

// Builds the `__xa_tgen_meta` records of a set of template names.
func xaTgxRecords(ks any, dtab any, privmap any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		f := alTail(xaAvlGet(alHead(ks), dtab))
		return xaTgxRecords(
			alTail(ks),
			dtab,
			privmap,
			alCons([]any{
				alSym("__xa_tgen_meta"),
				alHead(ks),
				func() any { if alTruthy(xaTgxPubP(f, alHead(ks), privmap)) { return true }; return nil }(),
				f,
				xaTgxLinks(xaTgxDefSyms(f), alHead(ks), dtab, privmap, nil),
				xaTgxFrees(f, dtab),
			}, acc),
		)
	}
}

// Free references of a template outside its own unit's definitions, sorted and lowercased: the stdlib, builtin
// and sibling-unit names its instances call in the caller's scope. The linker turns exactly these (with the link
// list) into the caller's candidate references, and the caller refuses to define any of them, so every instance of
// one specialization resolves them to the same symbols whichever unit emits it.
func xaTgxFrees(f any, dtab any) any {
	sig := xaSplitDefunSig(alTail(alTail(alTail(f))))
	bnd := xaSymSetAddList(xaPureParamNames(nth(2, f), nil), nil)
	fv := xaFreeVarsLoop(xaPushExprsWith(bnd, nil, nth(4, sig)), nil, nil, nil)
	return xaTgxFreesKeep(xaAvlKeysStk([]any{xaTgxLowerSet(alTail(fv), nil)}, nil), dtab, nil)
}

// Lowercases a list of names into an AVL set.
func xaTgxLowerSet(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaTgxLowerSet(alTail(xs), xaAvlPut(stringDowncase(alStr(alHead(xs))), true, acc))
	}
}

// Keeps the free names that are not definitions of the template's own unit (templates and linked functions
// travel by their own records), nor the reserved `__xat_` names Pass B generates.
func xaTgxFreesKeep(ks any, dtab any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else if ((!(xaAvlGet(alHead(ks), dtab) == nil)) ||
		alTruthy(xaTrReservedNameP(alHead(ks))) ||
		alEqual(alHead(ks), "")) {
		return xaTgxFreesKeep(alTail(ks), dtab, acc)
	} else {
		return xaTgxFreesKeep(alTail(ks), dtab, alCons(alHead(ks), acc))
	}
}

// The private functions of a set, which the defining unit must compile as linkable symbols.
func xaTgxPrivateFns(ks any, dtab any, privmap any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		return xaTgxPrivateFns(
			alTail(ks),
			dtab,
			privmap,
			func() any { if alTruthy(xaTgxPubP(alTail(xaAvlGet(alHead(ks), dtab)), alHead(ks), privmap)) { return acc }; return alCons(alHead(ks), acc) }(),
		)
	}
}

// Plans a unit's cross-unit templates from its forms before Pass B: `(records linked private)`, the published
// records, every unit function they call and the private ones among those. Interface derivation and the unit's
// own compile both call it on the same expansion, so the interface promises exactly the symbols the object defines.
// `ctx` is the unit's Pass A trait table, from which the Wave-T18E parameterized impls and default methods are
// planned too (`xa-trxu-plan-xu`).
func xaTgxPlan(forms any, privmap any, ctx any) any {
	dtab := xaTgxDefTable(forms, nil)
	roots := xaTgxPubRoots(xaAvlKeysStk([]any{dtab}, nil), dtab, privmap, nil)
	pr := xaTgxPlanRoots(roots, dtab, privmap, nil, nil, nil)
	xu := xaTrxuPlanXu(forms, dtab, privmap, ctx, nth(0, pr), nth(1, pr))
	if ((roots == nil) && (nth(0, xu) == nil)) {
		return []any{nil, nil, nil}
	} else {
		fks := xaAvlKeysStk([]any{nth(2, xu)}, nil)
		return []any{
			xaAppendFast(
				xaTgxRecords(xaAvlKeysStk([]any{nth(1, xu)}, nil), dtab, privmap, nil),
				xaAppendFast(xaTgxNoneRecords(nth(2, pr), nil), nth(0, xu)),
			),
			fks,
			xaTgxPrivateFns(fks, dtab, privmap, nil),
		}
	}
}

// Cheap gate: does a unit's source (a `module` body included) define any public constrained generic?
func xaTgxMaybeP(forms any) any {
	if (pairp(forms) == nil) {
		return nil
	} else if (pairp(alHead(forms)) && symbolp(alHead(alHead(forms))) && pairp(alTail(alHead(forms)))) {
		hn := stringDowncase(alStr(alHead(alHead(forms))))
		if (alTruthy(xaStrIn(hn, "def", "defun")) && alTruthy(xaTrCparamHdrP(nth(1, alHead(forms))))) {
			return true
		} else if alTruthy(xaTrxuMaybeFormP(hn, alHead(forms))) {
			return true
		} else if (alEqual(hn, "module") && alTruthy(xaProperListP(alHead(forms)))) {
			return xaTgxMaybeP(xaAppendFast(alTail(alTail(alHead(forms))), alTail(forms)))
		} else {
			return xaTgxMaybeP(alTail(forms))
		}
	} else {
		return xaTgxMaybeP(alTail(forms))
	}
}

// Whole-program (sibling-free) expansion entry of a unit compile: `(forms . linked)` as
// `xa-expand-macros-seeded-x` returns it.
func xaTgxExpandPlain(forms any, privmap any, planP any) any {
	if ((xaMacTopNeedsP(forms) == nil) && (xaTrNeedsP(forms) == nil)) {
		return alCons(forms, nil)
	} else if ((planP == nil) || (xaTgxMaybeP(forms) == nil)) {
		return alCons(xaExpandMacrosBody(forms, 0), nil)
	} else {
		pre := xaExpandMacrosPreB(forms, 0)
		return alCons(xaExpandMacrosPostB(pre, 0), func() any { if (nth(1, pre) == nil) { return nil }; return alTail(xaTgxPlan(nth(0, pre), privmap, alTail(nth(1, pre)))) }())
	}
}

// Expanded forms of a unit before Pass B for interface derivation, through the same front end its compile runs
// (`xa-expand-program-if`, module flattening, seeded or whole-program expansion), paired with its Pass A trait
// table as `(forms . ctx)`, or nil when it uses no traits.
// !caps: !jit
func xaTgxIfacePreB(forms0 any, ifm any, pins any) any {
	mf0 := xaExpandProgramIf(forms0, ifm)
	mf := func() any { if alTruthy(xaModHasFormsP(mf0)) { return xaExpandModulesIf(mf0, ifm) }; return mf0 }()
	ifa := xaAppendFast(ifm, pins)
	if ((xaMacTopNeedsP(mf) == nil) && (xaTrNeedsP(mf) == nil)) {
		return nil
	} else if (ifa == nil) {
		pre := xaExpandMacrosPreB(mf, 0)
		if (nth(1, pre) == nil) {
			return nil
		} else {
			return alCons(nth(0, pre), alTail(nth(1, pre)))
		}
	} else {
		pre := xaExpandSeededPreB(mf, ifa, nil)
		if (alTail(pre) == nil) {
			return nil
		} else {
			return alCons(alHead(pre), alTail(alTail(pre)))
		}
	}
}

// The `__xa_tgen_meta` records a unit publishes. Without sibling metas (interface phase 1, `partial`) a unit whose
// templates need sibling declarations cannot expand yet: the attempt is trapped, and the unit publishes the
// `(__xa_tgen_retry)` marker instead, which makes the linker re-derive its interface with sibling metas (phase 2),
// where any failure is the real diagnostic its own compile would report.
// !caps: (!jit !try)
func xaTgxIfaceRecords(forms0 any, ifm any, pins any, privmap any, partial any) any {
	if (xaTgxMaybeP(forms0) == nil) {
		return nil
	} else if alTruthy(partial) {
		r := xaTry(
			func() any {
				return xaTgxIfaceRecordsCore(forms0, ifm, pins, privmap)
			},
		)
		if alEqual(alAt(r, 0), alSym("ok")) {
			return alAt(r, 1)
		} else {
			return []any{[]any{alSym("__xa_tgen_retry")}}
		}
	} else {
		return xaTgxIfaceRecordsCore(forms0, ifm, pins, privmap)
	}
}

// Untrapped body of `xa-tgx-iface-records`.
// !caps: !jit
func xaTgxIfaceRecordsCore(forms0 any, ifm any, pins any, privmap any) any {
	pre := xaTgxIfacePreB(forms0, ifm, pins)
	if (pre == nil) {
		return nil
	} else {
		return alHead(xaTgxPlan(alHead(pre), privmap, alTail(pre)))
	}
}

// Lowercase names of the published templates of a record list, the extra `T` triggers of their unit.
func xaTgxTriggerNames(recs any, acc any) any {
	if (recs == nil) {
		return acc
	} else if (alTruthy(xaStrIn(stringDowncase(alStr(alHead(alHead(recs)))), "__xa_tgen_meta", "__xa_tgen_none")) &&
		stringp(nth(1, alHead(recs)))) {
		return xaTgxTriggerNames(alTail(recs), alCons(nth(1, alHead(recs)), acc))
	} else {
		return xaTgxTriggerNames(alTail(recs), acc)
	}
}

// The `__xa_tgen_meta` records of a list of interface items, the template imports of a unit compile.
func xaTgxPickItems(items any, acc any) any {
	if (items == nil) {
		return reverse(acc)
	} else {
		it := alHead(items)
		m := func() any { if (alTruthy(xaXifItemKindP(it, "xif-meta")) && pairp(alTail(it))) { return nth(1, it) }; return nil }()
		return xaTgxPickItems(
			alTail(items),
			func() any { if (alTruthy(xaTgxMetaP(m)) || alTruthy(xaTrxuTdefHeadP(xaTrxuHead(m)))) { return alCons(m, acc) }; return acc }(),
		)
	}
}

// Tests whether a metadata form is a Wave-T14 record (`__xa_tgen_meta`, `__xa_tgen_none` or the
// `__xa_tgen_retry` marker) or a Wave-T18E parameterized-impl record, case-insensitively: the records that reach
// Pass B only, never the trait table seeding (`xa-xif-pick-item-metas`).
func xaTgxMetaP(m any) any {
	return alAnd(
		pairp(m),
		func() any {
			return alAnd(
				symbolp(alHead(m)),
				func() any {
					return alAnd(
						(!(alHead(m) == nil)),
						func() any {
							return alOr(
								xaStrIn(stringDowncase(alStr(alHead(m))), "__xa_tgen_meta", "__xa_tgen_none", "__xa_tgen_retry"),
								func() any {
									return xaTrxuPimplHeadP(stringDowncase(alStr(alHead(m))))
								},
							)
						},
					)
				},
			)
		},
	)
}

// Tests whether a Wave-T14 record is a refusal (`__xa_tgen_none`).
func xaTgxNoneP(m any) any {
	return alEqual(stringDowncase(alStr(alHead(m))), "__xa_tgen_none")
}

// Splits Wave-T14 records into `(templates . refusals)`.
func xaTgxSplitNone(recs any, ts any, ns any) any {
	if (recs == nil) {
		return alCons(reverse(ts), reverse(ns))
	} else if alTruthy(xaTgxNoneP(alHead(recs))) {
		return xaTgxSplitNone(alTail(recs), ts, alCons(alHead(recs), ns))
	} else {
		return xaTgxSplitNone(alTail(recs), alCons(alHead(recs), ts), ns)
	}
}

// Rejects this unit's call of a constrained generic its defining unit could not publish, with that unit's reason.
func xaTgxChkNone(ns any, used any) any {
	if (ns == nil) {
		return true
	} else if alTruthy(xaSbHasP(nth(1, alHead(ns)), used)) {
		panic(alCat("Trait error: constrained generic ", alCat(nth(1, alHead(ns)), alCat(" of a separately compiled unit cannot be instantiated across units: ", nth(2, alHead(ns))))))
	} else {
		return xaTgxChkNone(alTail(ns), used)
	}
}

// Validates a `(__xa_tgen_none "<name>" "<reason>")` record.
func xaTgxValidNoneP(m any) any {
	return alAnd(
		pairp(m),
		func() any {
			return alAnd(
				xaProperListP(m),
				func() any {
					return alAnd(
						alEqual(xaListLen(m), 3),
						func() any {
							return alAnd(
								symbolp(alHead(m)),
								func() any {
									return alAnd(
										xaTgxNoneP(m),
										func() any {
											return alAnd(
												xaTgxValidNameP(nth(1, m)),
												func() any {
													return (stringp(nth(2, m)) && (alLen(nth(2, m)) > 0))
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

// Tests whether an imported template or linked function is private to its unit: its record says so, or it is
// module-qualified and its module's `__xa_mod_meta` (when this unit sees it) does not export it, which wins over a
// record claiming otherwise.
func xaTgxPrivP(nm any, pub any, mods any) any {
	return alOr(
		(pub == nil),
		func() any {
			return func() any {
				m := xaTrNameMod(nm)
				if (m == nil) {
					return nil
				} else {
					hit := xaAvlGet(m, mods)
					return ((!(hit == nil)) && (xaSbHasP(alTail(xaSplitModPrefix(nm)), nth(0, alTail(hit))) == nil))
				}
			}()
		},
	)
}

// Rejects an imported template or linked function name this unit defines itself: the unit's definition would stand
// in for the one the template calls, capturing every instance (a public twin is a duplicate definition anyway).
func xaTgxChkCapture(nm any, own any) any {
	if alTruthy(xaSbHasP(nm, own)) {
		panic(alCat("Trait error: this unit defines ", alCat(nm, ", which a constrained generic of a separately compiled unit calls; rename the local definition")))
	} else {
		return true
	}
}

// Rejects every free reference of an imported template that this unit defines privately (`def-`, `defun-local`, a
// private module member, a private stdlib override): the instance would call this unit's local definition instead
// of the one every other instance of the same specialization calls. A public definition is the one global symbol of
// that name in the manifest, so it is exactly what the reference means in every unit.
func xaTgxChkCaptureAll(names any, own any) any {
	if (pairp(names) == nil) {
		return true
	} else {
		hit := xaAvlGet(alHead(names), own)
		_c := func() any { if (alTruthy(hit) && (xaTgxPubP(alTail(hit), alHead(names), nil) == nil)) { return xaTgxChkCapture(alHead(names), own) }; return true }()
		return xaTgxChkCaptureAll(alTail(names), own)
	}
}

// Folds one template's link list into the private-name set, rejecting any linked name this unit redefines and any
// entry that claims a module function public which its module does not export (`xa-trxu-chk-pub-link`).
func xaTgxLinkPrivs(ls any, own any, mods any, priv any) any {
	if (pairp(ls) == nil) {
		return priv
	} else {
		e := alHead(ls)
		_cap := xaTgxChkCapture(nth(0, e), own)
		_pub := xaTrxuChkPubLink(nth(0, e), nth(4, e), mods)
		return xaTgxLinkPrivs(
			alTail(ls),
			own,
			mods,
			func() any { if alTruthy(xaTgxPrivP(nth(0, e), nth(4, e), mods)) { return xaAvlPut(nth(0, e), true, priv) }; return priv }(),
		)
	}
}

// Prepends the signature stubs of one template's link list onto `acc`.
func xaTgxLinkStubs(ls any, acc any) any {
	if (pairp(ls) == nil) {
		return acc
	} else {
		return xaTgxLinkStubs(alTail(ls), alCons(nth(5, alHead(ls)), acc))
	}
}

// Collects the imported template definitions with the signature stubs of the functions they link, and the private
// names among them: `(defs . private-set)`.
func xaTgxImports(recs any, own any, mods any, defs any, priv any) any {
	if (recs == nil) {
		return alCons(reverse(defs), priv)
	} else {
		r := alHead(recs)
		nm := nth(1, r)
		_cap := xaTgxChkCapture(nm, own)
		_fcap := xaTgxChkCaptureAll(nth(5, r), own)
		priv1 := func() any { if alTruthy(xaTgxPrivP(nm, nth(2, r), mods)) { return xaAvlPut(nm, true, priv) }; return priv }()
		return xaTgxImports(
			alTail(recs),
			own,
			mods,
			xaTgxLinkStubs(nth(4, r), alCons(nth(3, r), defs)),
			xaTgxLinkPrivs(nth(4, r), own, mods, priv1),
		)
	}
}

// First name of a sorted list that a private set holds, or nil.
func xaTgxFirstPriv(ks any, priv any) any {
	if (ks == nil) {
		return nil
	} else if alTruthy(xaSbHasP(alHead(ks), priv)) {
		return alHead(ks)
	} else {
		return xaTgxFirstPriv(alTail(ks), priv)
	}
}

// Templates imported from sibling units for Pass B (`xa-tr-pass-b-x`). This unit's own code (`forms`, before the
// templates join it) may name neither a private template nor a private linked function, exactly as module privacy
// forbids in a whole-program build, while the instances Pass B builds from a template keep its module-qualified
// name and so belong to the template's own module.
func xaTgxInject(forms any, ifm any, tgen any) any {
	if (tgen == nil) {
		return nil
	} else {
		own := xaTgxDefTable(forms, nil)
		sp := xaTgxSplitNone(xaTrxuNormRecs(tgen, nil), nil, nil)
		used := xaTgxSyms([]any{forms}, nil)
		_none := xaTgxChkNone(alTail(sp), used)
		r := xaTgxImports(alHead(sp), own, xaModIfmMods(ifm, nil), nil, nil)
		hit := func() any { if (alTail(r) == nil) { return nil }; return xaTgxFirstPriv(xaAvlKeysStk([]any{used}, nil), alTail(r)) }()
		if (hit == nil) {
			return alHead(r)
		} else {
			panic(alCat("Module error: ", alCat(hit, " is private to the separately compiled unit that defines it")))
		}
	}
}

// Rewrites the definitions of a unit's linked private functions to the public `defun` head, after privacy checks
// and module-private localization ran, so the object defines them as linkable symbols with the ordinary calling
// convention and guards (no closed-world assumption about their callers).
func xaTgxGlobalize(forms any, names any, acc any) any {
	if (names == nil) {
		return forms
	} else if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		nm := xaTgxDefName(f)
		return xaTgxGlobalize(
			alTail(forms),
			names,
			alCons(func() any { if (alTruthy(nm) && alTruthy(xaSbHasP(nm, names))) { return alCons(alSym("defun"), alTail(f)) }; return f }(), acc),
		)
	}
}

// Records a unit's linked functions `(linked private)` in its globals: every one under `" ?tgx-keep"`, the roots tree
// shaking keeps (`xa-shake-mod-opts`), and the private ones under `" ?tgx"`, which the name-addressable export table
// leaves out (`xa-export-names-for`).
func xaTgxMarkMod(lk any, mod any) any {
	if (alHead(lk) == nil) {
		return mod
	} else {
		return xaCmodUpd(
			mod,
			_globs,
			xaSbPut(" ?tgx-keep", alHead(lk), xaSbPut(" ?tgx", nth(1, lk), xaCmodXcmglobs(mod))),
		)
	}
}

// The linked private functions recorded by `xa-tgx-mark-mod` (left out of the export table), or nil.
func xaTgxMarked(mod any) any {
	globs := xaCmodXcmglobs(mod)
	if (globs == nil) {
		return nil
	} else {
		return xaSbGetVal(" ?tgx", globs)
	}
}

// Every linked function recorded by `xa-tgx-mark-mod`, public ones included (tree-shaking roots), or nil.
func xaTgxKeep(mod any) any {
	globs := xaCmodXcmglobs(mod)
	if (globs == nil) {
		return nil
	} else {
		return xaSbGetVal(" ?tgx-keep", globs)
	}
}

// Tests whether a value is an integer in `[lo, hi)` (fixnum bounds, so the value is a fixnum).
func xaTgxFxInP(x any, lo any, hi any) any {
	return (numberp(x) && (f64p(x) == nil) && (x >= lo) && (x < hi))
}

// Validates one generic header entry of a published template: a bare type or effect parameter, or a constrained
// `(a Trait ...)` list of symbols.
func xaTgxValidTpP(x any) any {
	return alOr(
		(symbolp(x) && (!(x == nil))),
		func() any {
			return alAnd(
				pairp(x),
				func() any {
					return alAnd(
						xaProperListP(x),
						func() any {
							return alAnd(pairp(alTail(x)), func() any { return xaTgxAllSymsP(x) })
						},
					)
				},
			)
		},
	)
}

// Tests whether a proper list holds only non-nil symbols.
func xaTgxAllSymsP(xs any) any {
	if (xs == nil) {
		return true
	} else if (symbolp(alHead(xs)) && (!(alHead(xs) == nil))) {
		return xaTgxAllSymsP(alTail(xs))
	} else {
		return nil
	}
}

// Tests every entry of a generic header tail with `xa-tgx-valid-tp-p`.
func xaTgxValidTpsP(xs any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && alTruthy(xaTrmpKwP(alHead(xs)))) {
		return xaTrmpTgxWhereP(alHead(xs), alTail(xs))
	} else if (pairp(xs) && alTruthy(xaTgxValidTpP(alHead(xs)))) {
		return xaTgxValidTpsP(alTail(xs))
	} else {
		return nil
	}
}

// Validates a published name: a non-empty lowercase string outside the reserved `__xat_` namespace.
func xaTgxValidNameP(nm any) any {
	return (stringp(nm) &&
		(alLen(nm) > 0) &&
		alEqual(nm, stringDowncase(nm)) &&
		(xaTrReservedNameP(nm) == nil))
}

// Validates the template definition of a `__xa_tgen_meta` record: a proper `def`/`def-`/`defun`/`defun-local`
// form defining exactly `nm` under a constrained generic header, with a proper parameter list and a body.
func xaTgxValidDefP(f any, nm any) any {
	return alAnd(
		pairp(f),
		func() any {
			return alAnd(
				xaProperListP(f),
				func() any {
					return alAnd(
						(xaListLen(f) >= 4),
						func() any {
							return alAnd(
								symbolp(alHead(f)),
								func() any {
									return alAnd(
										(!(alHead(f) == nil)),
										func() any {
											return alAnd(
												xaStrIn(stringDowncase(alStr(alHead(f))), "def", "def-", "defun", "defun-local"),
												func() any {
													return alAnd(
														pairp(nth(1, f)),
														func() any {
															return alAnd(
																xaProperListP(nth(1, f)),
																func() any {
																	return alAnd(
																		symbolp(alHead(nth(1, f))),
																		func() any {
																			return alAnd(
																				(!(alHead(nth(1, f)) == nil)),
																				func() any {
																					return alAnd(
																						alEqual(stringDowncase(alStr(alHead(nth(1, f)))), nm),
																						func() any {
																							return alAnd(
																								xaTgxValidTpsP(alTail(nth(1, f))),
																								func() any {
																									return alAnd(
																										xaTrCparamHdrP(nth(1, f)),
																										func() any {
																											return alAnd(xaProperListP(nth(2, f)), func() any { return xaTgxHasBodyP(alTail(alTail(alTail(f)))) })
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
}

// Tests whether a body follows a definition's parameters, an optional `-> <ret>` and an optional capability spec,
// mirroring the linker's `xal-tgen-has-body-p`.
func xaTgxHasBodyP(xs any) any {
	r1 := func() any { if (pairp(xs) && alEqual(alHead(xs), alSym("->")) && pairp(alTail(xs))) { return alTail(alTail(xs)) }; return xs }()
	r2 := func() any { if (pairp(r1) && pairp(alTail(r1)) && alTruthy(xaTgxCapSpecP(alHead(r1)))) { return alTail(r1) }; return r1 }()
	return pairp(r2)
}

// Validates a template's link list: `("<fn>" <arity> <umask> <cmask> <pub> <stub>)` entries naming functions of the
// template's own module (a top-level template may link only public top-level functions), with an in-range arity,
// a unique mask of at most 60 parameter bits, a capability mask of defined bits (0..9) and a body-less `defun` stub
// of exactly that name and arity.
func xaTgxValidLinksP(ls any, mod any) any {
	if (ls == nil) {
		return true
	} else if (pairp(ls) == nil) {
		return nil
	} else {
		e := alHead(ls)
		return alAnd(
			pairp(e),
			func() any {
				return alAnd(
					xaProperListP(e),
					func() any {
						return alAnd(
							alEqual(xaListLen(e), 6),
							func() any {
								return alAnd(
									xaTgxValidNameP(nth(0, e)),
									func() any {
										return alAnd(
											alEqual(xaTrNameMod(nth(0, e)), mod),
											func() any {
												return alAnd(
													xaTgxFxInP(nth(1, e), 0, 4096),
													func() any {
														return alAnd(
															numberp(nth(2, e)),
															func() any {
																return alAnd(
																	(f64p(nth(2, e)) == nil),
																	func() any {
																		return alAnd(
																			xaFixnumFits(nth(2, e)),
																			func() any {
																				return alAnd(
																					(nth(2, e) >= 0),
																					func() any {
																						return alAnd(
																							xaTgxFxInP(nth(3, e), 0, 1024),
																							func() any {
																								return alAnd(
																									((nth(4, e) == nil) || alEqual(nth(4, e), true)),
																									func() any {
																										return alAnd(
																											((!(mod == nil)) || alEqual(nth(4, e), true)),
																											func() any {
																												return alAnd(
																													xaTgxValidStubP(nth(5, e), nth(0, e), nth(1, e)),
																													func() any {
																														return xaTgxValidLinksP(alTail(ls), mod)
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
	}
}

// Validates a link-list signature stub: `(defun <hdr> (<params>) [-> <ret>] [<caps>] nil)` defining exactly `nm` (a
// plain or generic header without trait constraints) with `ar` parameters and no `&rest` tail.
// Validates the tail of a signature stub after its parameter list: an optional `-> <ret>`, an optional capability
// spec (a `!cap` symbol or a proper list of them), then the `nil` body and nothing else.
func xaTgxValidStubTailP(xs any) any {
	r1 := func() any { if (pairp(xs) && alEqual(alHead(xs), alSym("->")) && pairp(alTail(xs))) { return alTail(alTail(xs)) }; return xs }()
	r2 := func() any { if (pairp(r1) && pairp(alTail(r1)) && alTruthy(xaTgxCapSpecP(alHead(r1)))) { return alTail(r1) }; return r1 }()
	return (pairp(r2) && (alHead(r2) == nil) && (alTail(r2) == nil))
}

// A capability spec: a `!cap` symbol or a non-empty proper list of them.
func xaTgxCapSpecP(x any) any {
	return alOr(
		xaSymBangP(x),
		func() any {
			return alAnd(
				pairp(x),
				func() any {
					return alAnd(xaProperListP(x), func() any { return xaTgxAllBangP(x) })
				},
			)
		},
	)
}

// Tests whether a proper list holds only `!`-prefixed symbols.
func xaTgxAllBangP(xs any) any {
	if (xs == nil) {
		return true
	} else if alTruthy(xaSymBangP(alHead(xs))) {
		return xaTgxAllBangP(alTail(xs))
	} else {
		return nil
	}
}

func xaTgxValidStubP(st any, nm any, ar any) any {
	return alAnd(
		pairp(st),
		func() any {
			return alAnd(
				xaProperListP(st),
				func() any {
					return alAnd(
						symbolp(alHead(st)),
						func() any {
							return alAnd(
								alEqual(alHead(st), alSym("defun")),
								func() any {
									return alAnd(
										(xaListLen(st) >= 4),
										func() any {
											return alAnd(
												xaTgxValidStubTailP(alTail(alTail(alTail(st)))),
												func() any {
													return alAnd(
														func() any {
															hdr := nth(1, st)
															return alOr(
																(symbolp(hdr) && (!(hdr == nil)) && alEqual(stringDowncase(alStr(hdr)), nm)),
																func() any {
																	return alAnd(
																		pairp(hdr),
																		func() any {
																			return alAnd(
																				xaProperListP(hdr),
																				func() any {
																					return alAnd(
																						symbolp(alHead(hdr)),
																						func() any {
																							return alAnd(
																								(!(alHead(hdr) == nil)),
																								func() any {
																									return alAnd(
																										alEqual(stringDowncase(alStr(alHead(hdr))), nm),
																										func() any {
																											return xaTgxAllSymsP(alTail(hdr))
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
														}(),
														func() any {
															return alAnd(
																xaProperListP(nth(2, st)),
																func() any {
																	return ((xaRestMarkerIdx(nth(2, st), 0) < 0) && alEqual(xaXifParamCount(nth(2, st), 0), ar))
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

// Validates a sibling's `__xa_tgen_meta` record before it may join this unit's Pass B, mirroring
// `xal-tgen-valid-p` in `tools/xao_linker/xa_xao_build.aln`, so both ends accept the same records.
func xaTgxValidMetaP(m any) any {
	return alAnd(
		pairp(m),
		func() any {
			return alAnd(
				xaProperListP(m),
				func() any {
					return alAnd(
						alEqual(xaListLen(m), 6),
						func() any {
							return alAnd(
								symbolp(alHead(m)),
								func() any {
									return alAnd(
										alEqual(stringDowncase(alStr(alHead(m))), "__xa_tgen_meta"),
										func() any {
											return alAnd(
												xaTgxValidNameP(nth(1, m)),
												func() any {
													return alAnd(
														((nth(2, m) == nil) || alEqual(nth(2, m), true)),
														func() any {
															return alAnd(
																xaTgxValidDefP(nth(3, m), nth(1, m)),
																func() any {
																	return alAnd(
																		xaTgxValidLinksP(nth(4, m), xaTrNameMod(nth(1, m))),
																		func() any {
																			return xaTgxValidFreesP(nth(5, m))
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

// Validates a template's free-reference list: a proper list of non-empty lowercase names outside `__xat_`.
func xaTgxValidFreesP(xs any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && alTruthy(xaTgxValidNameP(alHead(xs)))) {
		return xaTgxValidFreesP(alTail(xs))
	} else {
		return nil
	}
}

// Drops every name an AVL set holds from a list, keeping order.
func xaTgxDropNames(names any, set any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else if alTruthy(xaSbHasP(alHead(names), set)) {
		return xaTgxDropNames(alTail(names), set, acc)
	} else {
		return xaTgxDropNames(alTail(names), set, alCons(alHead(names), acc))
	}
}

// Check-copy stubs for the imported templates this unit's own template check copies call. A check copy rewrites a
// call of another template to that template's `<fn>__xat__chk` copy (`xa-tr-rw-generic`), which an imported
// template never gets here (its defining unit checked it), so each one named is declared as a never-called
// `defun-local` with the template's abstract header, parameters, return type and capability spec, enough for the
// caller's check copy to typecheck and capability-check against.
func xaTgxChkStubs(out any, extra any, ctx any) any {
	used := xaTgxSyms([]any{out}, nil)
	return xaTgxChkStubsLoop(extra, used, ctx, nil)
}

// Builds one stub per imported template definition whose check-copy name `used` holds.
func xaTgxChkStubsLoop(defs any, used any, ctx any, acc any) any {
	if (defs == nil) {
		return reverse(acc)
	} else {
		nm := xaTgxDefName(alHead(defs))
		hit := func() any { if ((nm == nil) || (xaTgxTmplP(alHead(defs)) == nil)) { return nil }; return xaAvlGet(alCat("g:", nm), ctx) }()
		return xaTgxChkStubsLoop(
			alTail(defs),
			used,
			ctx,
			func() any { if (alTruthy(hit) && alTruthy(xaSbHasP(xaTrChkName(nm), used))) { return alCons(xaTgxChkStub(nm, alTail(hit), ctx), acc) }; return acc }(),
		)
	}
}

// The check-copy stub of one imported template from its Pass B signature record `g`.
func xaTgxChkStub(nm any, g any, ctx any) any {
	ab := xaTrmpChkTps(nm, g, xaAvlPut(" ?abs", true, xaTrAbsTps(nth(10, g), nth(8, g), nil)), ctx)
	hps := xaAppendFast(xaTrSyms(nth(10, g), nil), xaAppendFast(alTail(ab), xaTrEffSyms(nth(11, g), nil)))
	nhdr := alCons(alSym(xaTrChkName(nm)), hps)
	body := []any{[]any{alSym("error"), "unreachable: cross-unit template check stub"}}
	tail := func() any { if alTruthy(nth(5, g)) { return alCons(nth(6, g), body) }; return body }()
	ret := xaTratFixTy(nth(4, g), alHead(ab), ctx)
	full := func() any { if alTruthy(nth(3, g)) { return alCons(alSym("->"), alCons(alHead(xaTrSplitRet(ret)), tail)) }; return tail }()
	return alCons(alSym("defun-local"), alCons(nhdr, alCons(xaTrmpFixParams(nth(2, g), alHead(ab), ctx, nil), full)))
}

// Interface items of a unit compile extended with one `(xif-sig "<fn>" <arity> <stub>)` item per function the link
// lists of its imported templates name that no sibling `S` line already covers, so a linked private helper's unique
// return, typed parameters and capability spec reach the unit's signature tables like any sibling function's.
func xaTgxExtItems(items any) any {
	recs := xaTrxuNormRecs(xaTgxPickItems(items, nil), nil)
	if (recs == nil) {
		return items
	} else {
		return xaAppendFast(items, xaTgxLinkSigItems(recs, xaTgxSigNames(items, nil), nil))
	}
}

// Names the `xif-sig` items of an item list declare, as an AVL set.
func xaTgxSigNames(items any, acc any) any {
	if (items == nil) {
		return acc
	} else if (alTruthy(xaXifItemKindP(alHead(items), "xif-sig")) && stringp(nth(1, alHead(items)))) {
		return xaTgxSigNames(alTail(items), xaAvlPut(stringDowncase(nth(1, alHead(items))), true, acc))
	} else {
		return xaTgxSigNames(alTail(items), acc)
	}
}

// Builds the `xif-sig` items of the link lists of a record list, skipping names `seen` already holds.
func xaTgxLinkSigItems(recs any, seen any, acc any) any {
	if (recs == nil) {
		return reverse(acc)
	} else if alTruthy(xaTgxNoneP(alHead(recs))) {
		return xaTgxLinkSigItems(alTail(recs), seen, acc)
	} else {
		r := xaTgxLinkSigOne(nth(4, alHead(recs)), seen, acc)
		return xaTgxLinkSigItems(alTail(recs), alHead(r), alTail(r))
	}
}

// Adds one link list's `xif-sig` items: `(seen . acc)`.
func xaTgxLinkSigOne(ls any, seen any, acc any) any {
	if (pairp(ls) == nil) {
		return alCons(seen, acc)
	} else if alTruthy(xaSbHasP(nth(0, alHead(ls)), seen)) {
		return xaTgxLinkSigOne(alTail(ls), seen, acc)
	} else {
		return xaTgxLinkSigOne(
			alTail(ls),
			xaAvlPut(nth(0, alHead(ls)), true, seen),
			alCons([]any{alSym("xif-sig"), nth(0, alHead(ls)), nth(1, alHead(ls)), nth(5, alHead(ls))}, acc),
		)
	}
}

// Key part `<len>:<s>`, whose byte-length prefix delimits `s` whatever bytes it holds.
func xaTrKlen(s any) any {
	return alCat(alStr(alLen(s)), alCat(":", s))
}

// Injective trait-table key of two components, `<len a>:<a>|<b>`. `|` is legal inside a symbol (`a|b` reads as one
// name), so the old `<a>|<b>` spelling let trait `a|b` at type `c` and trait `a` at type `b|c` share one key (a false
// duplicate impl, or one impl's method helper answering another impl's call); the length prefix rules that out.
func xaTrK2(a any, b any) any {
	return alCat(xaTrKlen(a), alCat("|", b))
}

// Injective key of three components (`im:` method helpers, `normalize|` paths): `xa-tr-k2` nested on the last two.
func xaTrK3(a any, b any, c any) any {
	return xaTrK2(a, xaTrK2(b, c))
}

// Decimal value of the bytes of `k` in [i, e), or -1 when one of them is not a digit.
func xaTrKNum(k any, i any, e any, acc any) any {
	if (i >= e) {
		return acc
	} else if ((alAt(k, i) >= 48) && (alAt(k, i) <= 57)) {
		return xaTrKNum(k, (i + 1), e, ((acc * 10) + (alAt(k, i) - 48)))
	} else {
		return -1
	}
}

// Components `(a . b)` of the `xa-tr-k2` key that starts at byte `off` of `k` (after its table tag), or nil when the
// text there is not one.
func xaTrK2Split(k any, off any) any {
	c := stringFind(k, ":", off)
	n := func() any { if (c > off) { return xaTrKNum(k, off, c, 0) }; return -1 }()
	e := (c + (1 + n))
	if ((n < 0) || (e >= alLen(k)) || (!(alEqual(alAt(k, e), 124)))) {
		return nil
	} else {
		return alCons(alSub(k, (c + 1), e), alSub(k, (e + 1), alLen(k)))
	}
}

