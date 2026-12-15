// [Alien pure view (go) | 108 fns, 0 structs | 11 effectful]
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
func alList(xs ...any) []any { return xs }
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
func alApply(fn any, args any) any { _ = args; return fn }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }

// Hygienic Result short-circuiting binders for (cons t val) / (cons nil err).
// macro
func xaoLetOk(bnds any, body ...any) any {
	if (bnds == nil) {
		if (body == nil) {
			return nil
		} else if (alTail(body) == nil) {
			return alHead(body)
		} else {
			return alQuasiquote(alList(alSym("progn"), alUnquoteSplice(body)))
		}
	} else {
		b := alHead(bnds)
		return alQuasiquote(alList(alSym("let"), alList(alList(alSym("res#"), alUnquote(nth(1, b)))), alList(alSym("if"), alList(alSym("null"), alList(alSym("car"), alSym("res#"))), alSym("res#"), alList(alSym("let"), alList(alList(alUnquote(alHead(b)), alList(alSym("cdr"), alSym("res#")))), alList(alSym("xao-let-ok"), alUnquote(alTail(bnds)), alUnquoteSplice(body))))))
	}
}

// Hygienic Result short-circuiting binder that invokes a custom error handler on failure.
// macro
func xaoLetOkOr(errFn any, bnds any, body ...any) any {
	if (bnds == nil) {
		if (body == nil) {
			return nil
		} else if (alTail(body) == nil) {
			return alHead(body)
		} else {
			return alQuasiquote(alList(alSym("progn"), alUnquoteSplice(body)))
		}
	} else {
		b := alHead(bnds)
		return alQuasiquote(alList(alSym("let"), alList(alList(alSym("res#"), alUnquote(nth(1, b)))), alList(alSym("if"), alList(alSym("null"), alList(alSym("car"), alSym("res#"))), alList(alUnquote(errFn), alList(alSym("cdr"), alSym("res#"))), alList(alSym("let"), alList(alList(alUnquote(alHead(b)), alList(alSym("cdr"), alSym("res#")))), alList(alSym("xao-let-ok-or"), alUnquote(errFn), alUnquote(alTail(bnds)), alUnquoteSplice(body))))))
	}
}

// Checked fixnum binary constant-folding helper (single-eval, zero capture).
// macro
func xaoFoldFxBin(op any, a any, b any) any {
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("a#"), alUnquote(a)), alList(alSym("b#"), alUnquote(b))), alList(alSym("if"), alList(alSym("and"), alList(alSym("xao-fixnum-fits"), alSym("a#")), alList(alSym("xao-fixnum-fits"), alSym("b#"))), alList(alSym("xao-fold-fixnum-result"), alList(alUnquote(op), alSym("a#"), alSym("b#"))), alList(alSym("cons"), nil, nil))))
}

// Concise law builder: quotes name, vars, lhs, rhs, fwd-pure, bwd-pure.
// macro
func xaoDefLaw(name any, isBidi any, vars any, lhs any, rhs any, opts ...any) any {
	fp := alListHeadOr(opts, nil)
	bp := func() any { if (pairp(opts) && pairp(alTail(opts))) { return alHead(alTail(opts)) }; return nil }()
	fr := func() any { if (pairp(opts) && pairp(alTail(opts)) && pairp(alTail(alTail(opts)))) { return nth(2, opts) }; return nil }()
	br := func() any {
		if (pairp(opts) &&
			pairp(alTail(opts)) &&
			pairp(alTail(alTail(opts))) &&
			pairp(alTail(alTail(alTail(opts))))) {
			return nth(3, opts)
		} else {
			return nil
		}
	}()
	return alQuasiquote(alList(alSym("xao-make-law-ex"), alList(alSym("quote"), alUnquote(name)), alUnquote(isBidi), alList(alSym("quote"), alUnquote(vars)), alList(alSym("quote"), alUnquote(lhs)), alList(alSym("quote"), alUnquote(rhs)), alList(alSym("quote"), alUnquote(fp)), alList(alSym("quote"), alUnquote(bp)), alUnquote(fr), alUnquote(br)))
}

// Eager self-test runner (runs every form without short-circuiting) + kept check.
// macro
func xaoAllPass(forms ...any) any {
	if (forms == nil) {
		return alQuasiquote(alList(alSym("not"), nil))
	} else if (alTail(forms) == nil) {
		return alHead(forms)
	} else {
		return alQuasiquote(alList(alSym("let"), alList(alList(alSym("ok#"), alUnquote(alHead(forms))), alList(alSym("rest#"), alList(alSym("xao-all-pass"), alUnquoteSplice(alTail(forms))))), alList(alSym("and"), alSym("ok#"), alSym("rest#"))))
	}
}

// Self-test helper asserting that an expression survives optimization unchanged.
// macro
func xaoStKept(name any, expr any, laws any) any {
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("e#"), alUnquote(expr))), alList(alSym("xao-st-check-opt"), alUnquote(name), alSym("e#"), alSym("e#"), alUnquote(laws))))
}

// Discovered pure macro (via alien-fmt --discover-macros)
// Check that a form is a proper list of an exact length.
// macro
func xaoListLenEq(xs any, n any) any {
	return alQuasiquote(alList(alSym("fx="), alList(alSym("xao-proper-list-len"), alUnquote(xs)), alUnquote(n)))
}

// List of strings.
type XaoStrList = []string

// List of symbols.
type XaoSymList = []AlSym

// List of integer e-node / e-class IDs.
type XaoIntList = []int64

// List of rewrite guard requirements ((var . kind) pairs).
type XaoReqList = []struct{ Head AlSym; Tail AlSym }

// Set of string keys (type parameter scopes, seen theorem/binder names, visited module paths).
type XaoStrSet = map[string]bool

// Unique linear builder for string sets.
type XaoUniqStrSet = map[string]bool

// Set of symbol keys (built-in law names, relevant ops, impure functions, macro names).
type XaoSymSet = map[AlSym]bool

// Unique linear builder for symbol sets.
type XaoUniqSymSet = map[AlSym]bool

// Lexical/top-level shadow set: key present means the name is not the builtin; value `t` marks a genuine value
// binding, `'type` a struct/ADT type name that names no runtime value (referencing it traps).
type XaoShadowSet = map[any]any

// Unique linear builder for lexical/top-level shadow sets (same `t` vs `'type` value convention).
type XaoUniqShadowSet = map[any]any

// Set of integer node/class IDs (reduced markers, visited extraction classes).
type XaoIntSet = map[int64]bool

// Unique linear builder for integer ID sets.
type XaoUniqIntSet = map[int64]bool

// Union-find parent table mapping e-node/e-class IDs to parent IDs.
type XaoIntMap = map[int64]int64

// Unique linear builder for union-find parent tables.
type XaoUniqIntMap = map[int64]int64

// Substitution environment mapping pattern variable symbols to e-class/e-node IDs.
type XaoSymIntMap = map[AlSym]int64

// Unique linear builder for pattern-variable-to-ID environments.
type XaoUniqSymIntMap = map[AlSym]int64

// Symbol-keyed map to strings (Lean 4 certificate variable-to-term environment).
type XaoSymStrMap = map[AlSym]string

// Symbol-keyed map to arbitrary values (known int/fix/list var info, sexp substitution envs, pred envs).
type XaoSymAnyMap = map[AlSym]any

// Name-indexed map of compiled rewrite law vectors.
type XaoLawMap = map[AlSym][]any

// Unique linear builder for name-indexed law maps.
type XaoUniqLawMap = map[AlSym][]any

// E-graph raw node table mapping e-node IDs to node-data vectors.
type XaoRawTable = map[int64][]any

// E-graph hash-cons table mapping canonical e-nodes to canonical e-node IDs.
type XaoHconsMap = map[any]int64

// Unique linear builder for e-graph hash-cons tables.
type XaoUniqHconsMap = map[any]int64

// E-graph class membership table mapping root class IDs to member node ID lists.
type XaoClassMap = map[int64]XaoIntList

// Unique linear builder for e-graph class membership tables.
type XaoUniqClassMap = map[int64]XaoIntList

// Operator index mapping operator symbols to lists of canonical e-node IDs.
type XaoOpnidsMap = map[AlSym]XaoIntList

// Unique linear builder for operator-to-node-ID indices.
type XaoUniqOpnidsMap = map[AlSym]XaoIntList

// Operator index mapping operator symbols to lists of directed rewrite rule vectors.
type XaoOpRulesMap = map[AlSym][][]any

// Sparse extraction costs for graphs too large for the packed table.
type XaoSparseCosts = map[int64]struct{ Head int64; Tail int64 }

// Unique builder preserves the same cost and node tie-breaks beyond the packed capacity.
type XaoUniqSparseCosts = map[int64]struct{ Head int64; Tail int64 }

// Proof-graph adjacency table mapping e-node IDs to incident edge records.
type XaoAdjMap = map[int64][][]any

// Unique linear builder for proof-graph adjacency tables.
type XaoUniqAdjMap = map[int64][][]any

// BFS parent table mapping visited e-node IDs to (parent-nid . (fwd-p . edge)) records.
type XaoBfsParMap = map[int64]struct{ Head int64; Tail struct{ Head bool; Tail []any } }

// Unique linear builder for BFS parent tables.
type XaoUniqBfsParMap = map[int64]struct{ Head int64; Tail struct{ Head bool; Tail []any } }

// Module export table mapping lowercased module names to exported shadow symbol sets.
type XaoModExports = map[string]XaoShadowSet

// CLI options map keyed by option name strings.
type XaoOptsMap = map[string]any

// Write text to stdout without duplicating a trailing newline.
// !caps: !io
func xaoWriteStdout(s string) any {
	n := alLen(s)
	if (n == 0) {
		return nil
	} else if (alAt(s, -1) == 10) {
		return print(alSub(s, 0, alWrap((n - 1))))
	} else {
		return print(s)
	}
}

// Write text to stderr, falling back to stdout if /dev/stderr is absent.
// !caps: (!io !fs)
func xaoWriteStderr(s string) any {
	n := alLen(s)
	if (n == 0) {
		return nil
	} else if (!(sysStat("/dev/stderr") == nil)) {
		if (alAt(s, -1) == 10) {
			return printErr(alSub(s, 0, alWrap((n - 1))))
		} else {
			return printErr(s)
		}
	} else {
		return xaoWriteStdout(s)
	}
}

// Report a fatal xa_opt CLI error to stderr and return exit code 1.
// !caps: (!io !fs)
func xaoErr(msg string) int64 {
	xaoWriteStderr(alCat("xa_opt: error: ", msg, "\n"))
	return 1
}

// Tail-recursively prepend reversed list elements onto a tail (proper list or dotted atom) without stack growth.
func xaoRevAppend(rxs any, tail any) any {
	if (rxs == nil) {
		return tail
	} else {
		return xaoRevAppend(alTail(rxs), alCons(alHead(rxs), tail))
	}
}

// Concatenate two proper lists in O(n) via tail-recursive reverse-append.
func xaoAppendFast[A any](xs []A, ys []A) []A {
	return xaoRevAppend(reverse(xs), ys)
}

// Check that a value is a proper list whose every element satisfies a checked predicate.
func xaoProperListAllP(xs any, pred func(any) bool) bool {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && alTruthy(pred(alHead(xs)))) {
		return xaoProperListAllP(alTail(xs), pred)
	} else {
		return nil
	}
}

// Tail-recursive proper-list length counter returning -1 on dotted lists.
func xaoProperListLenLoop(xs any, acc int64) int64 {
	if (xs == nil) {
		return acc
	} else if pairp(xs) {
		return xaoProperListLenLoop(alTail(xs), alWrap((acc + 1)))
	} else {
		return -1
	}
}

// Return the length of a proper list, or -1 if the value is improper/dotted.
func xaoProperListLen(xs any) int64 {
	return xaoProperListLenLoop(xs, 0)
}

// Return true if a value is a non-nil symbol.
func xaoNonNilSymP(x any) bool {
	return (symbolp(x) && (!(x == nil)))
}

// Verify that every element of a proper list is a symbol (used for law variable lists).
func xaoAllSymbolsP(xs any) bool {
	return xaoProperListAllP(xs, symbolp)
}

// Return true if a symbol is a valid effect parameter (!e, not a builtin cap, !pure, unique base, or containing '/').
func xaoEparamSymP(x any) bool {
	return (alTruthy(xaoNonNilSymP(x)) &&
		alTruthy(func() any {
			raw := alStr(x)
			return alAnd(
				(alLen(raw) > 1),
				func() any {
					return alAnd(
						(alAt(raw, 0) == 33),
						func() any {
							return alAnd(
								(!alTruthy(xaoStrHasSlash(raw))),
								func() any {
									return func() any {
										low := stringDowncase(alSub(raw, 1, alLen(raw)))
										return ((!alTruthy(xaoCapNameValidP(low))) &&
											(!(alEqual(low, "pure"))) &&
											(!alTruthy(xaoTypeFbipBaseP(low))))
									}()
								},
							)
						},
					)
				},
			)
		}()))
}

// Trait names name a Wave-T9C trait, never a builtin type, effect sigil or module-qualified symbol, so a constraint
// naming one of those is malformed and must fail closed rather than silently type-check.
func xaoTraitNameP(x any) bool {
	return (alTruthy(xaoNonNilSymP(x)) &&
		alTruthy(func() any {
			low := stringDowncase(alStr(x))
			return ((alLen(low) > 0) &&
				(!(alAt(low, 0) == 33)) &&
				(!alTruthy(xaoStrHasSlash(low))) &&
				(!alTruthy(xaoReservedTypeAliasNameP(low))))
		}()))
}

// Validate every trait name in a constrained generic binder `(tyvar Trait1 Trait2 ...)`, rejecting
// non-trait names and duplicate trait bounds on the same type variable.
// local
func xaoTraitNamesValidLoop(xs any, seen any) bool {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else if (!alTruthy(xaoTraitNameP(alHead(xs)))) {
		return nil
	} else {
		low := stringDowncase(alStr(alHead(xs)))
		if alHas(seen, low) {
			return nil
		} else {
			return xaoTraitNamesValidLoop(alTail(xs), alPut(seen, low, true))
		}
	}
}

// Recognize a Wave-T9C constrained generic binder `(tyvar Trait1 ...)` in a def header tail; empty or
// 1-element lists, non-symbol members, builtin types in trait position, or duplicate trait bounds are rejected.
func xaoFnHdrConstraintP(x any) bool {
	return (pairp(x) &&
		alTruthy(xaoProperListP(x)) &&
		pairp(alTail(x)) &&
		alTruthy(xaoNonNilSymP(alHead(x))) &&
		alTruthy(xaoTraitNamesValidLoop(alTail(x), map[any]any{})))
}

// Reduce a header-tail entry to the binder it introduces: the tyvar of a `(tyvar TraitName)` constraint, else itself.
func xaoFnHdrParamBinder(p any) any {
	if pairp(p) {
		return alHead(p)
	} else {
		return p
	}
}

// Validate generic type, constrained `(tyvar TraitName)`, and effect parameter symbols in a function header,
// rejecting empty, duplicate, and invalid ! names.
func xaoFnHdrParamsValidLoop(xs any, seen any) bool {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else {
		p0 := alHead(xs)
		cstr := pairp(p0)
		p := xaoFnHdrParamBinder(p0)
		if ((alTruthy(cstr) && (!alTruthy(xaoFnHdrConstraintP(p0)))) || (!alTruthy(xaoNonNilSymP(p)))) {
			return nil
		} else {
			low := stringDowncase(alStr(p))
			if (alLen(low) == 0) {
				return nil
			} else if (alAt(low, 0) == 58) {
				return nil
			} else if alTruthy(xaoStrHasSlash(low)) {
				return nil
			} else if alHas(seen, low) {
				return nil
			} else if (alAt(low, 0) == 33) {
				if ((!alTruthy(cstr)) && alTruthy(xaoEparamSymP(p))) {
					return xaoFnHdrParamsValidLoop(alTail(xs), alPut(seen, low, true))
				} else {
					panic("non-exhaustive")
				}
			} else if alTruthy(xaoReservedTypeAliasNameP(low)) {
				return nil
			} else {
				return xaoFnHdrParamsValidLoop(alTail(xs), alPut(seen, low, true))
			}
		}
	}
}

// Tail-recursively extract either value type params (want-eff=nil) or effect params (want-eff=t) from a header tail,
// reporting a constrained `(tyvar TraitName)` binder as the plain value type param `tyvar`.
func xaoFnHdrFilterParamsLoop(xs any, wantEff bool, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		p0 := alHead(xs)
		isEff := alAnd((!pairp(p0)), func() any { return xaoSymBangP(p0) })
		return xaoFnHdrFilterParamsLoop(
			alTail(xs),
			wantEff,
			func() any { if alEq(isEff, wantEff) { return alCons(xaoFnHdrParamBinder(p0), acc) }; return acc }(),
		)
	}
}

// Validate a def/def-/defun/defun-local header: a non-empty symbol or (name p1 ...) of unique type, constrained
// `(tyvar TraitName)`, and effect params, optionally followed by a non-empty Wave-T15 `:where` constraint tail.
func xaoFnHdrValidP(hdr any) any {
	if (alTruthy(xaoNonNilSymP(hdr)) && (alLen(alStr(hdr)) > 0)) {
		return true
	} else if (pairp(hdr) &&
		alTruthy(xaoProperListP(hdr)) &&
		alTruthy(xaoNonNilSymP(alHead(hdr))) &&
		(alLen(alStr(alHead(hdr))) > 0) &&
		pairp(alTail(hdr)) &&
		pairp(xaoT15HdrPre(alTail(hdr))) &&
		alTruthy(xaoFnHdrParamsValidLoop(xaoT15HdrPre(alTail(hdr)), map[any]any{})) &&
		alTruthy(xaoT15HdrWhereOkP(alTail(hdr)))) {
		return true
	} else {
		return nil
	}
}

// Extract the function name symbol from a plain or parameterized (name p1 ...) function header, or nil if invalid.
func xaoFnHdrName(hdr any) any {
	if alTruthy(xaoFnHdrValidP(hdr)) {
		if pairp(hdr) {
			return alHead(hdr)
		} else {
			return hdr
		}
	} else {
		return nil
	}
}

// Extract value type parameters (excluding !e effect params, constrained binders reduced to their tyvar) from a
// parameterized function header, or nil.
func xaoFnHdrTparams(hdr any) any {
	if (pairp(hdr) && alTruthy(xaoFnHdrValidP(hdr))) {
		return xaoFnHdrFilterParamsLoop(xaoT15HdrPre(alTail(hdr)), nil, nil)
	} else {
		return nil
	}
}

// Extract !e effect parameters from a parameterized function header, or nil.
func xaoFnHdrEparams(hdr any) any {
	if (pairp(hdr) && alTruthy(xaoFnHdrValidP(hdr))) {
		return xaoFnHdrFilterParamsLoop(xaoT15HdrPre(alTail(hdr)), true, nil)
	} else {
		return nil
	}
}

// Prepend an element onto a list only if not already present (preserving membership uniqueness).
func xaoAddUniqElem[A any](x A, xs []A) []A {
	if alTruthy(member(x, xs)) {
		return xs
	} else {
		return alCons(x, xs)
	}
}

// Prepend a symbol onto a list only if not already present.
func xaoAddUniqSym(s AlSym, xs XaoSymList) XaoSymList {
	return xaoAddUniqElem(s, xs)
}

// Check whether an integer falls within Alien's signed 61-bit tagged fixnum range.
func xaoFixnumFits(n any) any {
	return (numberp(n) && (n >= -1152921504606846976) && (n <= 1152921504606846975))
}

// Compute clamped non-negative elapsed milliseconds since a sys-time-ns timestamp.
// !caps: !io
func xaoMsSince(t0 any) any {
	dt := (sysTimeNs() - t0)
	if (dt < 0) {
		return 0
	} else {
		return alDiv(dt, 1000000)
	}
}

// Format a nanosecond duration as milliseconds with one decimal place.
func xaoFormatMs(dtNs any) any {
	safeDt := func() any { if (dtNs < 0) { return 0 }; return dtNs }()
	tenths := alDiv((safeDt + 50000), 100000)
	whole := alDiv(tenths, 10)
	frac := alMod(tenths, 10)
	return alCat(alStr(whole), ".", alStr(frac))
}

// Accumulate an unsigned decimal integer in signed 61-bit fixnum range, returning nil on invalid bytes or overflow.
func xaoParseUintLoop(s any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		c := alAt(s, i)
		if ((c >= 48) && (c <= 57)) {
			d := alWrap((c - 48))
			if ((acc > 115292150460684697) || ((acc == 115292150460684697) && (d > 5))) {
				return nil
			} else {
				return xaoParseUintLoop(s, alWrap((i + 1)), n, alWrap((alWrap((acc * 10)) + d)))
			}
		} else {
			return nil
		}
	}
}

// Parse a non-empty unsigned decimal string for CLI integer flags (--iters, --node-cap).
func xaoParseUint(s any) any {
	n := alLen(s)
	if (n == 0) {
		return nil
	} else {
		return xaoParseUintLoop(s, 0, n, 0)
	}
}

// Find the index of the final '/' byte in a path string, or -1 if none.
func xaoLastSlash(s any, i any) any {
	if (i < 0) {
		return -1
	} else if (alAt(s, i) == 47) {
		return i
	} else {
		return xaoLastSlash(s, alWrap((i - 1)))
	}
}

// Return the parent directory of a file path (used to locate sibling imported modules).
func xaoDirname(path any) any {
	n := alLen(path)
	idx := xaoLastSlash(path, alWrap((n - 1)))
	if (idx < 0) {
		return "."
	} else if (idx == 0) {
		return "/"
	} else {
		return alSub(path, 0, idx)
	}
}

// Join a directory path and filename with a single slash separator.
func xaoPathJoin(dir any, name any) any {
	n := alLen(dir)
	if (n == 0) {
		return name
	} else if (alAt(dir, -1) == 47) {
		return alCat(dir, name)
	} else {
		return alCat(dir, "/", name)
	}
}

// Return true if path exists and is not a directory according to sys-stat.
// !caps: !fs-ro
func xaoRegularFileP(path any) any {
	st := sysStat(path)
	return ((!(st == nil)) && (!(alTruthy(nth(3, st)))))
}

// Stat a path safely under xa-try, returning #(ok stat) on success or #(err msg) on I/O errors (EACCES/ELOOP).
// !caps: (!fs-ro !try)
func xaoTryStat(path string) any {
	return xaTry(
		func() any {
			return sysStat(path)
		},
	)
}

// Probe whether path is an existing regular file, returning t, nil, or 'err on a stat I/O failure.
// !caps: (!fs-ro !try)
func xaoModFileProbe(path string) any {
	r := xaoTryStat(path)
	if (!(alEq(alAt(r, 0), alSym("ok")))) {
		return alSym("err")
	} else {
		st := alAt(r, 1)
		return ((!(st == nil)) && ((nth(2, st) & 61440) == 32768))
	}
}

// Return true if path exists and is a regular file (S_IFREG) according to sys-stat.
// !caps: (!fs-ro !try)
func xaoModFileP(path string) bool {
	return alEq(xaoModFileProbe(path), true)
}

// Return true if path exists and is a directory according to sys-stat, failing closed on stat I/O errors.
// !caps: (!fs-ro !try)
func xaoDirP(path string) bool {
	r := xaoTryStat(path)
	if (!(alEq(alAt(r, 0), alSym("ok")))) {
		return nil
	} else {
		st := alAt(r, 1)
		return ((!(st == nil)) && (!(nth(3, st) == nil)))
	}
}

// Byte-scan loop checking for ASCII control bytes (< 32 or 127) in CLI paths.
func xaoHasBadPathCtrlLoop(s string, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else {
		c := alAt(s, i)
		if ((c < 32) || (c == 127)) {
			return true
		} else {
			return xaoHasBadPathCtrlLoop(s, alWrap((i + 1)), n)
		}
	}
}

// Return true if a CLI path contains ASCII control bytes.
func xaoHasBadPathCtrlP(s string) bool {
	return xaoHasBadPathCtrlLoop(s, 0, alLen(s))
}

// Validate every --lib-dir entry is non-empty, control-char-free, and an existing directory; return nil or an error message.
// !caps: (!fs-ro !try)
func xaoValidateLibDirs(dirs XaoStrList) any {
	if (dirs == nil) {
		return nil
	} else {
		ld := alHead(dirs)
		if ((alLen(ld) == 0) || alTruthy(xaoHasBadPathCtrlP(ld))) {
			return alCat("--lib-dir is invalid: ", ld)
		} else if (!alTruthy(xaoDirP(ld))) {
			return alCat("--lib-dir is not an existing directory: ", ld)
		} else {
			return xaoValidateLibDirs(alTail(dirs))
		}
	}
}

// Return true if path is a regular file with at least one execute permission bit set.
// !caps: !fs-ro
func xaoExecutableP(path any) any {
	st := sysStat(path)
	return ((!(st == nil)) && (!(alTruthy(nth(3, st)))) && (!((nth(2, st) & 73) == 0)))
}

// Push vector elements in reverse index order onto an explicit traversal stack.
func xaoPushVecElems[A any](v []A, idx int64, stk []A) []A {
	if (idx < 0) {
		return stk
	} else {
		return xaoPushVecElems(v, alWrap((idx - 1)), alCons(alAt(v, idx), stk))
	}
}

// Count atom children directly and queue only nested lists, treating a dotted tail as another atom.
func xaoAstSizeSpine(xs any, stk any, acc int64) int64 {
	if (xs == nil) {
		return xaoAstSizeLoop(stk, acc)
	} else if (!pairp(xs)) {
		return xaoAstSizeLoop(stk, alWrap((acc + 1)))
	} else {
		e := alHead(xs)
		if (pairp(e) && (!(alEq(alHead(e), alSym("quote"))))) {
			return xaoAstSizeSpine(alTail(xs), alCons(e, stk), acc)
		} else {
			return xaoAstSizeSpine(alTail(xs), stk, alWrap((acc + 1)))
		}
	}
}

// Count queued, unquoted lists without allocating worklist cells for their atoms.
func xaoAstSizeLoop(stk any, acc int64) int64 {
	if (stk == nil) {
		return acc
	} else {
		return xaoAstSizeSpine(alHead(stk), alTail(stk), acc)
	}
}

// Compute the AST node count of a single expression for cost and stats reporting.
func xaoAstSize(expr any) int64 {
	if (pairp(expr) && (!(alEq(alHead(expr), alSym("quote"))))) {
		return xaoAstSizeSpine(expr, nil, 0)
	} else {
		return 1
	}
}

// Sum AST node counts across a list of top-level forms.
func xaoProgAstSizeLoop(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		return xaoProgAstSizeLoop(alTail(forms), alWrap((acc + xaoAstSize(alHead(forms)))))
	}
}

// Compute total AST node count across an entire program for --stats.
func xaoProgAstSize(forms any) any {
	return xaoProgAstSizeLoop(forms, 0)
}

// f64 literals. The e-graph hash-conses leaves with `equal`, which identifies 0.0 with -0.0 (and never matches NaN), so
// a raw f64 atom would let two different literals share one e-class. Literals are therefore carried through the
// optimizer as the pure private call (%f64 "<canonical text>") -- distinct text, distinct leaf -- and turned back into
// f64 atoms by xao-fl-dec before anything is printed. No built-in law rewrites an f64 expression: every arithmetic law
// demands a proven fixnum/integer operand, and the folder only folds integer literals.
func xaoFlEnc(s any) any {
	return []any{alSym("%f64"), alStr(f64(s))}
}

// Recognize the internal (%f64 "<text>") wrapper used to keep float leaves distinct in the e-graph.
func xaoFlFormP(x any) any {
	return (pairp(x) &&
		alEq(alHead(x), alSym("%f64")) &&
		pairp(alTail(x)) &&
		stringp(alHead(alTail(x))) &&
		(alTail(alTail(x)) == nil))
}

// The encoding must be unforgeable: user symbols whose name starts with "%f64" are escaped by inserting a "~" after that
// prefix ("%f64" -> "%f64~", "%f64~" -> "%f64~~", "%f64x" -> "%f64~x"), so the bare symbol %f64 (and the print-time
// sentinels %f64pinf / %f64ninf) can only ever come from the encoder itself. Escaping is injective and undone on decode.
func xaoF64PfxP(n any, k any) any {
	return (stringp(n) &&
		(alLen(n) >= k) &&
		(alAt(n, 0) == 37) &&
		(alAt(n, 1) == 102) &&
		(alAt(n, 2) == 54) &&
		(alAt(n, 3) == 52) &&
		((k == 4) || (alAt(n, 4) == 126)))
}

// Fast byte-scan helper looking for any `%f64` substring starting at `i` via `bytes-find-byte` on `'%'`.
func xaoStrHasF64PfxLoop(s any, i any, n any) any {
	if (alWrap((i + 4)) > n) {
		return nil
	} else {
		hit := bytesFindByte(s, i, 37)
		if ((hit < 0) || (alWrap((hit + 4)) > n)) {
			return nil
		} else if ((alAt(s, alWrap((hit + 1))) == 102) &&
			(alAt(s, alWrap((hit + 2))) == 54) &&
			(alAt(s, alWrap((hit + 3))) == 52)) {
			return true
		} else {
			return xaoStrHasF64PfxLoop(s, alWrap((hit + 1)), n)
		}
	}
}

// Quick pre-check for whether serialized text contains `%f64` so the print-mode float fixup pass can be skipped when absent.
func xaoStrHasF64PfxP(s any) any {
	return xaoStrHasF64PfxLoop(s, 0, alLen(s))
}

// Escape user symbols starting with "%f64" by inserting '~' so the internal float wrapper is unforgeable.
func xaoEscSym(x any) any {
	n := alStr(x)
	if alTruthy(xaoF64PfxP(n, 4)) {
		return alSym(alCat("%f64~", alSub(n, 4, alLen(n))))
	} else {
		return x
	}
}

// Undo the "%f64~" escape on user symbols when decoding ASTs back to external form.
func xaoUnescSym(x any) any {
	n := alStr(x)
	if alTruthy(xaoF64PfxP(n, 5)) {
		return alSym(alCat("%f64", alSub(n, 5, alLen(n))))
	} else {
		return x
	}
}

// Decoders. mode 1 ("compare"): real f64 atoms (inf included), symbols unescaped -- equals the compiler reader's output.
// mode 0 ("print"): +-inf become the symbols %f64pinf / %f64ninf and escaped symbols stay escaped; xao-format-out then
// prints and rewrites those tokens to the literals 1e999 / -1e999 (format-program would print a bare, unreadable inf).
func xaoFlLit(text any, mode any) any {
	if ((mode == 0) && alEqual(text, "inf")) {
		return alSym("%f64pinf")
	} else if ((mode == 0) && alEqual(text, "-inf")) {
		return alSym("%f64ninf")
	} else {
		return f64(text)
	}
}

// Check whether any element of a vector AST node requires float-wrapper decoding or `%f64~` symbol unescaping.
func xaoNeedsDecVecP(v any, i any, mode any) any {
	if (i < 0) {
		return nil
	} else if alTruthy(xaoNeedsDecLoop([]any{alAt(v, i)}, mode)) {
		return true
	} else {
		return xaoNeedsDecVecP(v, alWrap((i - 1)), mode)
	}
}

// Worklist scan checking whether an AST contains any `%f64` float wrapper (or escaped `%f64~` symbol in compare mode) so unchanged trees avoid rebuilding.
func xaoNeedsDecLoop(stk any, mode any) any {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if alTruthy(xaoFlFormP(x)) {
			return true
		} else if pairp(x) {
			return xaoNeedsDecLoop(alCons(alHead(x), alCons(alTail(x), rem)), mode)
		} else if vecp(x) {
			if alTruthy(xaoNeedsDecVecP(x, alWrap((alLen(x) - 1)), mode)) {
				return true
			} else {
				return xaoNeedsDecLoop(rem, mode)
			}
		} else if ((mode == 1) && symbolp(x) && alTruthy(xaoF64PfxP(alStr(x), 5))) {
			return true
		} else {
			return xaoNeedsDecLoop(rem, mode)
		}
	}
}

// Self-tail-recursive O(1)-stack float-wrapper decoder over explicit list/vector continuation frames.
// Frame kinds: 0 list spine #(0 tail rev-acc), 1 dotted tail #(1 rev-acc), 2 vector #(2 vec idx rev-acc).
// local
func xaoFlDecWork(retP bool, val any, stk [][]any, mode int64) any {
	if alTruthy(retP) {
		if (stk == nil) {
			return val
		} else {
			fr := alHead(stk)
			rest := alTail(stk)
			k := alAt(fr, 0)
			if (k == 0) {
				tail := alAt(fr, 1)
				acc := alCons(val, alAt(fr, 2))
				if alTruthy(xaoFlFormP(tail)) {
					return xaoFlDecWork(true, xaoRevAppend(acc, xaoFlLit(alHead(alTail(tail)), mode)), rest, mode)
				} else if pairp(tail) {
					return xaoFlDecWork(nil, alHead(tail), alCons([]any{0, alTail(tail), acc}, rest), mode)
				} else if (tail == nil) {
					return xaoFlDecWork(true, reverse(acc), rest, mode)
				} else {
					return xaoFlDecWork(nil, tail, alCons([]any{1, acc}, rest), mode)
				}
			} else if (k == 1) {
				return xaoFlDecWork(true, xaoRevAppend(alAt(fr, 1), val), rest, mode)
			} else {
				v := alAt(fr, 1)
				i := alAt(fr, 2)
				acc := alCons(val, alAt(fr, 3))
				if (i < 0) {
					return xaoFlDecWork(true, alApply(vec, acc), rest, mode)
				} else {
					return xaoFlDecWork(nil, alAt(v, i), alCons([]any{2, v, alWrap((i - 1)), acc}, rest), mode)
				}
			}
		}
	} else if alTruthy(xaoFlFormP(val)) {
		return xaoFlDecWork(true, xaoFlLit(alHead(alTail(val)), mode), stk, mode)
	} else if pairp(val) {
		return xaoFlDecWork(nil, alHead(val), alCons([]any{0, alTail(val), nil}, stk), mode)
	} else if vecp(val) {
		n := alLen(val)
		if (n == 0) {
			return xaoFlDecWork(true, val, stk, mode)
		} else {
			return xaoFlDecWork(
				nil,
				alAt(val, alWrap((n - 1))),
				alCons([]any{2, val, alWrap((n - 2)), nil}, stk),
				mode,
			)
		}
	} else if ((mode == 1) && symbolp(val)) {
		return xaoFlDecWork(true, xaoUnescSym(val), stk, mode)
	} else {
		return xaoFlDecWork(true, val, stk, mode)
	}
}

// Decode `(%f64 <text>)` wrappers back into `f64` literals (or print sentinels) and unescape `%f64~` symbols in O(1) stack.
func xaoFlDecMCore(x any, mode any) any {
	return xaoFlDecWork(nil, x, nil, mode)
}

// Recursively decode internal float wrappers and symbol escapes in compare (1) or print (0) mode.
func xaoFlDecM(x any, mode any) any {
	if alTruthy(xaoNeedsDecLoop([]any{x}, mode)) {
		return xaoFlDecMCore(x, mode)
	} else {
		return x
	}
}

// Decode an optimizer AST back into compiler-equivalent S-expressions with real f64 atoms.
func xaoFlDec(x any) any {
	return xaoFlDecM(x, 1)
}

// ---- print-back: format-program on the print-mode tree, then a string/|sym|-aware token rewrite ----
// Return true if a byte delimits S-expression atoms during print-back token fixup.
func xaoTokDelimP(c any) any {
	return ((c == 32) ||
		(c == 9) ||
		(c == 10) ||
		(c == 13) ||
		(c == 40) ||
		(c == 41) ||
		(c == 59) ||
		(c == 34) ||
		(c == 39) ||
		(c == 44) ||
		(c == 96))
}

// Advance past a line comment up to the terminating newline or end of text.
func xaoSkipComment(s string, i int64, n int64) int64 {
	if (i >= n) {
		return n
	} else if (alAt(s, i) == 10) {
		return i
	} else {
		return xaoSkipComment(s, alWrap((i + 1)), n)
	}
}

// Scan forward to the next delimiter byte to isolate one printed atom token.
func xaoTokEnd(s any, i any, n any) any {
	if ((i < n) && (!(alTruthy(xaoTokDelimP(alAt(s, i)))))) {
		return xaoTokEnd(s, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Scan past a double-quoted string literal (honoring backslash escapes) during print-back fixup.
func xaoStrEnd(s any, i any, n any) any {
	if (i >= n) {
		return n
	} else if (alAt(s, i) == 92) {
		return xaoStrEnd(s, alWrap((i + 2)), n)
	} else if (alAt(s, i) == 34) {
		return alWrap((i + 1))
	} else {
		return xaoStrEnd(s, alWrap((i + 1)), n)
	}
}

// Scan past a |...| bar-quoted symbol (honoring backslash escapes), returning -1 if unterminated.
func xaoBarEnd(s any, i any, n any) any {
	if (i >= n) {
		return -1
	} else if (alAt(s, i) == 92) {
		return xaoBarEnd(s, alWrap((i + 2)), n)
	} else if (alAt(s, i) == 124) {
		return alWrap((i + 1))
	} else {
		return xaoBarEnd(s, alWrap((i + 1)), n)
	}
}

// Rewrite print-mode inf sentinels to readable 1e999/-1e999 literals and unescape %f64~ atoms.
func xaoRewriteAtom(tok any) any {
	if alEqual(tok, "%f64pinf") {
		return "1e999"
	} else if alEqual(tok, "%f64ninf") {
		return "-1e999"
	} else if alTruthy(xaoF64PfxP(tok, 5)) {
		return alCat("%f64", alSub(tok, 5, alLen(tok)))
	} else {
		return tok
	}
}

// Append the pending unmodified source slice followed by a rewritten token into the string-builder accumulator.
func xaoFixupFlush(s any, start any, end any, repl any, acc any) any {
	acc1 := func() any { if (end > start) { return alCons(alSub(s, start, end), acc) }; return acc }()
	return alCons(repl, acc1)
}

// String- and |sym|-aware post-pass rewriting print-mode float sentinels without altering literal text.
func xaoFixupLoop(s any, i any, n any, start any, acc any) any {
	if (i >= n) {
		if ((acc == nil) && (start == 0)) {
			return s
		} else {
			acc1 := func() any { if (start < n) { return alCons(alSub(s, start, n), acc) }; return acc }()
			return bytesConcat(reverse(acc1))
		}
	} else {
		c := alAt(s, i)
		if (c == 34) {
			return xaoFixupLoop(s, xaoStrEnd(s, alWrap((i + 1)), n), n, start, acc)
		} else if (c == 59) {
			return xaoFixupLoop(s, xaoSkipComment(s, alWrap((i + 1)), n), n, start, acc)
		} else if (c == 124) {
			e := xaoBarEnd(s, alWrap((i + 1)), n)
			if (e < 0) {
				return xaoFixupLoop(s, n, n, start, acc)
			} else if ((alWrap((e - i)) >= 7) &&
				(alAt(s, alWrap((i + 1))) == 37) &&
				(alAt(s, alWrap((i + 2))) == 102) &&
				(alAt(s, alWrap((i + 3))) == 54) &&
				(alAt(s, alWrap((i + 4))) == 52) &&
				(alAt(s, alWrap((i + 5))) == 126)) {
				repl := alCat("|%f64", alSub(s, alWrap((i + 6)), alWrap((e - 1))), "|")
				return xaoFixupLoop(s, e, n, e, xaoFixupFlush(s, start, i, repl, acc))
			} else {
				return xaoFixupLoop(s, e, n, start, acc)
			}
		} else if alTruthy(xaoTokDelimP(c)) {
			return xaoFixupLoop(s, alWrap((i + 1)), n, start, acc)
		} else if (c == 37) {
			e := xaoTokEnd(s, i, n)
			tok := alSub(s, i, e)
			rtok := xaoRewriteAtom(tok)
			if alEq(rtok, tok) {
				return xaoFixupLoop(s, e, n, start, acc)
			} else {
				return xaoFixupLoop(s, e, n, e, xaoFixupFlush(s, start, i, rtok, acc))
			}
		} else {
			return xaoFixupLoop(s, xaoTokEnd(s, i, n), n, start, acc)
		}
	}
}

// Render optimized AST forms to readable Alien source with exact f64 and escaped-symbol round-tripping.
func xaoFormatOut(forms any) any {
	txt := formatProgram(xaoFlDecM(forms, 0))
	if alTruthy(xaoStrHasF64PfxP(txt)) {
		return xaoFixupLoop(txt, 0, alLen(txt), 0, nil)
	} else {
		return txt
	}
}

// Reader: the compiler's own builtin parse-lisp (authoritative: |...| symbols, strings, comments, #( ), quotes, dots and
// f64 literals all tokenize exactly as the compiler does). f64 atoms are then carried as (%f64 "text") leaves (see above).
func xaoNeedsEncVecP(v any, i any, checkSym any) any {
	if (i < 0) {
		return nil
	} else if alTruthy(xaoNeedsEncLoop([]any{alAt(v, i)}, checkSym)) {
		return true
	} else {
		return xaoNeedsEncVecP(v, alWrap((i - 1)), checkSym)
	}
}

// Worklist scan checking whether an AST contains any `f64` value (or `%f64`-prefixed symbol when `check-sym` is set) so float-free trees skip encoding.
func xaoNeedsEncLoop(stk any, checkSym any) any {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if pairp(x) {
			return xaoNeedsEncLoop(alCons(alHead(x), alCons(alTail(x), rem)), checkSym)
		} else if f64p(x) {
			return true
		} else if (alTruthy(checkSym) && symbolp(x)) {
			if alTruthy(xaoF64PfxP(alStr(x), 4)) {
				return true
			} else {
				return xaoNeedsEncLoop(rem, checkSym)
			}
		} else if vecp(x) {
			if alTruthy(xaoNeedsEncVecP(x, alWrap((alLen(x) - 1)), checkSym)) {
				return true
			} else {
				return xaoNeedsEncLoop(rem, checkSym)
			}
		} else {
			return xaoNeedsEncLoop(rem, checkSym)
		}
	}
}

// Self-tail-recursive O(1)-stack float-wrapper encoder over explicit list/vector continuation frames.
// Frame kinds: 0 list spine #(0 tail rev-acc), 1 dotted tail #(1 rev-acc), 2 vector #(2 vec idx rev-acc).
// local
func xaoEncWork(retP bool, val any, stk [][]any) any {
	if alTruthy(retP) {
		if (stk == nil) {
			return val
		} else {
			fr := alHead(stk)
			rest := alTail(stk)
			k := alAt(fr, 0)
			if (k == 0) {
				tail := alAt(fr, 1)
				acc := alCons(val, alAt(fr, 2))
				if pairp(tail) {
					return xaoEncWork(nil, alHead(tail), alCons([]any{0, alTail(tail), acc}, rest))
				} else if (tail == nil) {
					return xaoEncWork(true, reverse(acc), rest)
				} else if f64p(tail) {
					return xaoEncWork(true, xaoRevAppend(acc, xaoFlEnc(tail)), rest)
				} else {
					return xaoEncWork(nil, tail, alCons([]any{1, acc}, rest))
				}
			} else if (k == 1) {
				return xaoEncWork(true, xaoRevAppend(alAt(fr, 1), val), rest)
			} else {
				v := alAt(fr, 1)
				i := alAt(fr, 2)
				acc := alCons(val, alAt(fr, 3))
				if (i < 0) {
					return xaoEncWork(true, alApply(vec, acc), rest)
				} else {
					return xaoEncWork(nil, alAt(v, i), alCons([]any{2, v, alWrap((i - 1)), acc}, rest))
				}
			}
		}
	} else if pairp(val) {
		return xaoEncWork(nil, alHead(val), alCons([]any{0, alTail(val), nil}, stk))
	} else if vecp(val) {
		n := alLen(val)
		if (n == 0) {
			return xaoEncWork(true, val, stk)
		} else {
			return xaoEncWork(nil, alAt(val, alWrap((n - 1))), alCons([]any{2, val, alWrap((n - 2)), nil}, stk))
		}
	} else if f64p(val) {
		return xaoEncWork(true, []any{alSym("%f64"), alStr(val)}, stk)
	} else if symbolp(val) {
		return xaoEncWork(true, xaoEscSym(val), stk)
	} else {
		return xaoEncWork(true, val, stk)
	}
}

// Wrap `f64` literals as `(%f64 <text>)` and escape `%f64`-prefixed user symbols in O(1) call stack.
func xaoEncCore(x any) any {
	return xaoEncWork(nil, x, nil)
}

// Encode an AST for e-graph rewriting only when a fast pre-scan finds floats or (if `check-sym`) `%f64`-prefixed symbols.
func xaoEncWithHint(x any, checkSym any) any {
	if alTruthy(xaoNeedsEncLoop([]any{x}, checkSym)) {
		return xaoEncCore(x)
	} else {
		return x
	}
}

// Unquoted dotted code (a . b) is not a program the optimizer can walk: return the first offending form, else nil.
func xaoProperListP(l any) any {
	if (l == nil) {
		return true
	} else if pairp(l) {
		return xaoProperListP(alTail(l))
	} else {
		return nil
	}
}

// Push the elements of a list onto the improper-check worklist as (form . qq-depth) items.
func xaoImproperPush(xs any, d int64, stk any) any {
	if pairp(xs) {
		return xaoImproperPush(alTail(xs), d, alCons(alCons(alHead(xs), d), stk))
	} else {
		return stk
	}
}

// Push the elements of a vector (quasiquote templates evaluate unquotes inside #(...)) at qq depth d.
func xaoImproperPushVec(v any, i int64, d int64, stk any) any {
	if (i < 0) {
		return stk
	} else {
		return xaoImproperPushVec(v, alWrap((i - 1)), d, alCons(alCons(alAt(v, i), d), stk))
	}
}

// True when a code list spine is proper and does not end in an encoded dotted float tail (the reader's (a . 1.5)).
func xaoCodeSpineOkP(l any) bool {
	if (l == nil) {
		return true
	} else if (!pairp(l)) {
		return nil
	} else if alTruthy(xaoFlFormP(l)) {
		return nil
	} else {
		return xaoCodeSpineOkP(alTail(l))
	}
}

// Accept a defmacro parameter list that is proper or ends in a dotted rest symbol `(a . rest)`, as the compiler does
// (an encoded dotted float tail `(a . 1.5)` is not a rest symbol).
func xaoMacroParamsOkP(ps any) any {
	if (ps == nil) {
		return true
	} else if alTruthy(xaoFlFormP(ps)) {
		return nil
	} else if pairp(ps) {
		return xaoMacroParamsOkP(alTail(ps))
	} else {
		return (symbolp(ps) && (!(alEq(ps, true))))
	}
}

// Push case/match/recv-match clauses as code while skipping their data slots (case keys, match patterns); a
// recv-match `((:after ms) ...)` head is code. Returns the new worklist, or (nil . clause) for a malformed clause.
func xaoImproperPushClauses(cls any, kind AlSym, stk any) any {
	if (!pairp(cls)) {
		return alCons(true, stk)
	} else if (!pairp(alHead(cls))) {
		return xaoImproperPushClauses(alTail(cls), kind, stk)
	} else {
		cl := alHead(cls)
		afterP := (alEq(kind, alSym("recv-match")) &&
			pairp(alHead(cl)) &&
			symbolp(alHead(alHead(cl))) &&
			alEqual(stringDowncase(alStr(alHead(alHead(cl)))), ":after"))
		if (!alTruthy(xaoCodeSpineOkP(cl))) {
			return alCons(nil, cl)
		} else {
			s0 := func() any { if (alEq(kind, alSym("match")) || (alEq(kind, alSym("recv-match")) && (!alTruthy(afterP)))) { return xaoT18ImproperPushPat(alHead(cl), stk) }; return stk }()
			return xaoImproperPushClauses(
				alTail(cls),
				kind,
				xaoImproperPush(func() any { if alTruthy(afterP) { return cl }; return alTail(cl) }(), 0, s0),
			)
		}
	}
}

// Check one quasiquote template node at depth d >= 1: dotted data is fine, (unquote x) at depth 1 is code again.
func xaoImproperQq(x any, d int64, rest any, macros any) any {
	hd := alHead(x)
	if alEq(hd, alSym("quasiquote")) {
		if alTruthy(xaoCodeSpineOkP(alTail(x))) {
			return xaoImproperLoop(xaoImproperPush(alTail(x), alWrap((d + 1)), rest), macros)
		} else {
			return x
		}
	} else if (alEq(hd, alSym("unquote")) || alEq(hd, alSym("unquote-splicing"))) {
		if alTruthy(xaoCodeSpineOkP(alTail(x))) {
			return xaoImproperLoop(xaoImproperPush(alTail(x), alWrap((d - 1)), rest), macros)
		} else {
			return x
		}
	} else {
		return xaoImproperLoop(alCons(alCons(alHead(x), d), alCons(alCons(alTail(x), d), rest)), macros)
	}
}

// Iterative worklist of (form . qq-depth) items: depth 0 is code where dotted lists are rejected, depth > 0 is
// quasiquote template data (dotted allowed). Data slots are skipped: quote, case keys, match patterns, defmacro rest
// params and the arguments of calls headed by a name in `macros`.
func xaoImproperLoop(stack any, macros any) any {
	if (stack == nil) {
		return nil
	} else {
		it := alHead(stack)
		x := alHead(it)
		d := alTail(it)
		rest := alTail(stack)
		if vecp(x) {
			return xaoImproperLoop(
				func() any { if (d > 0) { return xaoImproperPushVec(x, alWrap((alLen(x) - 1)), d, rest) }; return rest }(),
				macros,
			)
		} else if (!pairp(x)) {
			return xaoImproperLoop(rest, macros)
		} else if alTruthy(xaoFlFormP(x)) {
			return xaoImproperLoop(rest, macros)
		} else if (d > 0) {
			return xaoImproperQq(x, d, rest, macros)
		} else if alEq(alHead(x), alSym("quote")) {
			if alTruthy(xaoCodeSpineOkP(alTail(x))) {
				return xaoImproperLoop(rest, macros)
			} else {
				return x
			}
		} else if alEq(alHead(x), alSym("quasiquote")) {
			return xaoImproperQq(x, 0, rest, macros)
		} else if (alEq(alHead(x), alSym("defmacro")) &&
			alTruthy(xaoCodeSpineOkP(x)) &&
			pairp(alTail(x)) &&
			pairp(alTail(alTail(x)))) {
			if alTruthy(xaoMacroParamsOkP(nth(2, x))) {
				return xaoImproperLoop(xaoImproperPush(alTail(alTail(alTail(x))), 0, rest), macros)
			} else {
				return nth(2, x)
			}
		} else if (alEq(alHead(x), alSym("case")) ||
			alEq(alHead(x), alSym("match")) ||
			alEq(alHead(x), alSym("recv-match"))) {
			if (!alTruthy(xaoCodeSpineOkP(x))) {
				return x
			} else {
				recv := alEq(alHead(x), alSym("recv-match"))
				stk1 := func() any { if ((!alTruthy(recv)) && pairp(alTail(x))) { return alCons(alCons(alHead(alTail(x)), 0), rest) }; return rest }()
				pc := xaoImproperPushClauses(
					func() any {
						if alTruthy(recv) {
							return alTail(x)
						} else if pairp(alTail(x)) {
							return alTail(alTail(x))
						} else {
							return nil
						}
					}(),
					alHead(x),
					stk1,
				)
				if alTruthy(alHead(pc)) {
					return xaoImproperLoop(alTail(pc), macros)
				} else {
					return alTail(pc)
				}
			}
		} else if (alEq(alHead(x), alSym("if-match")) || alEq(alHead(x), alSym("when-match"))) {
			if (!alTruthy(xaoCodeSpineOkP(x))) {
				return x
			} else {
				s1 := func() any { if pairp(alTail(x)) { return xaoT18ImproperPushPat(alHead(alTail(x)), xaoImproperPush(alTail(alTail(x)), 0, rest)) }; return rest }()
				return xaoImproperLoop(s1, macros)
			}
		} else if (symbolp(alHead(x)) && alTruthy(xaoReaderMacroP(alHead(x), macros))) {
			if alTruthy(xaoCodeSpineOkP(x)) {
				return xaoImproperLoop(rest, macros)
			} else {
				return x
			}
		} else {
			return xaoImproperWalk(x, rest, x, macros)
		}
	}
}

// Traverse one code list spine looking for a non-nil dotted tail outside quote.
func xaoImproperWalk(l any, rest any, whole any, macros any) any {
	if pairp(l) {
		if alTruthy(xaoFlFormP(l)) {
			return whole
		} else {
			return xaoImproperWalk(alTail(l), alCons(alCons(alHead(l), 0), rest), whole, macros)
		}
	} else if (l == nil) {
		return xaoImproperLoop(rest, macros)
	} else {
		return whole
	}
}

// Return the first improper (dotted) code form in a program treating calls to `macros` as data, or nil if none.
func xaoImproperCodeM(forms []any, macros any) any {
	return xaoImproperLoop(xaoImproperPush(forms, 0, nil), macros)
}

// Return the first unquoted improper (dotted) code form in a program (no macro knowledge), or nil if none.
func xaoImproperCode(forms any) any {
	return xaoImproperCodeM(forms, map[any]any{})
}

// the compiler's error messages start with a capital letter; this tool reports them lower-cased (its historical wording)
func xaoLcFirst(msg any) any {
	if (stringp(msg) && (alLen(msg) > 0)) {
		return alCat(stringDowncase(alSub(msg, 0, 1)), alSub(msg, 1, alLen(msg)))
	} else {
		return msg
	}
}

// Parse Alien source via pure builtin try-parse-lisp and encode f64 leaves for the e-graph.
func xaoParseLisp(src string) struct{ Head bool; Tail any } {
	r := tryParseLisp(src)
	if alEq(alAt(r, 0), alSym("ok")) {
		return struct{ Head bool; Tail any }{Head: true, Tail: xaoEncWithHint(alAt(r, 1), (bytesFindByte(src, 0, 37) >= 0))}
	} else {
		return struct{ Head bool; Tail any }{Head: nil, Tail: xaoLcFirst(alAt(r, 1))}
	}
}

// Thread-last (->>) step heads the compiler's xa-mac-thread-bad-head-p rejects (One Reader parity; a bound `t` is a
// valid step, only `nil` is refused separately).
func xaoThreadBadHeadP(hn string) bool {
	return (alEqual(hn, "quote") ||
		alEqual(hn, "__xa_vec_lit") ||
		alEqual(hn, "if") ||
		alEqual(hn, "cond") ||
		alEqual(hn, "pack-dyn") ||
		alEqual(hn, "case") ||
		alEqual(hn, "match") ||
		alEqual(hn, "recv-match") ||
		alEqual(hn, "if-some") ||
		alEqual(hn, "when-some") ||
		alEqual(hn, "if-match") ||
		alEqual(hn, "when-match") ||
		alEqual(hn, "let") ||
		alEqual(hn, "let*") ||
		alEqual(hn, "par-let") ||
		alEqual(hn, "mv-let") ||
		alEqual(hn, "bind") ||
		alEqual(hn, "lambda") ||
		alEqual(hn, "progn") ||
		alEqual(hn, "and") ||
		alEqual(hn, "or") ||
		alEqual(hn, "def") ||
		alEqual(hn, "defun") ||
		alEqual(hn, "def-") ||
		alEqual(hn, "defun-local") ||
		alEqual(hn, "struct") ||
		alEqual(hn, "defstruct") ||
		alEqual(hn, "data") ||
		alEqual(hn, "newtype") ||
		alEqual(hn, "module") ||
		alEqual(hn, "import") ||
		alEqual(hn, "export") ||
		alEqual(hn, "setq") ||
		alEqual(hn, "defvar") ||
		alEqual(hn, "while") ||
		alEqual(hn, "with-arena") ||
		alEqual(hn, "catch-return") ||
		alEqual(hn, "return-val") ||
		alEqual(hn, "values") ||
		alEqual(hn, "future") ||
		alEqual(hn, "map") ||
		alEqual(hn, "->>") ||
		alEqual(hn, "quasiquote") ||
		alEqual(hn, "unquote") ||
		alEqual(hn, "unquote-splicing") ||
		alEqual(hn, "defmacro"))
}

// Validate ->> steps across a list of expressions, returning the first error string or nil.
func xaoCheckThreadList(xs any, macros any) any {
	if (xs == nil) {
		return nil
	} else {
		err := xaoCheckThreadExpr(alHead(xs), macros)
		if (err == nil) {
			return xaoCheckThreadList(alTail(xs), macros)
		} else {
			return err
		}
	}
}

// Validate ->> steps inside unquoted expressions nested within a quasiquoted vector literal.
func xaoCheckThreadQqVec(v any, i int64, n int64, depth int64, macros any) any {
	if (i >= n) {
		return nil
	} else {
		err := xaoCheckThreadQq(alAt(v, i), depth, macros)
		if (err == nil) {
			return xaoCheckThreadQqVec(v, alWrap((i + 1)), n, depth, macros)
		} else {
			return err
		}
	}
}

// Validate ->> steps inside unquoted expressions nested within a quasiquoted list.
func xaoCheckThreadQqList(xs any, depth int64, macros any) any {
	if (xs == nil) {
		return nil
	} else {
		err := xaoCheckThreadQq(alHead(xs), depth, macros)
		if (err == nil) {
			return xaoCheckThreadQqList(alTail(xs), depth, macros)
		} else {
			return err
		}
	}
}

// Track quasiquote nesting depth and validate ->> forms only when unquoted back to depth 0.
func xaoCheckThreadQq(e any, depth int64, macros any) any {
	if vecp(e) {
		return xaoCheckThreadQqVec(e, 0, alLen(e), depth, macros)
	} else if (!pairp(e)) {
		return nil
	} else if alTruthy(xaoFlFormP(e)) {
		return nil
	} else if (symbolp(alHead(e)) && alEq(alHead(e), alSym("quasiquote"))) {
		if alTruthy(xaoProperListP(alTail(e))) {
			return xaoCheckThreadQqList(alTail(e), alWrap((depth + 1)), macros)
		} else {
			return nil
		}
	} else if (symbolp(alHead(e)) &&
		(alEq(alHead(e), alSym("unquote")) || alEq(alHead(e), alSym("unquote-splicing")))) {
		if alTruthy(xaoProperListP(alTail(e))) {
			if (depth <= 1) {
				return xaoCheckThreadList(alTail(e), macros)
			} else {
				return xaoCheckThreadQqList(alTail(e), alWrap((depth - 1)), macros)
			}
		} else {
			return nil
		}
	} else {
		err := xaoCheckThreadQq(alHead(e), depth, macros)
		if (err == nil) {
			return xaoCheckThreadQq(alTail(e), depth, macros)
		} else {
			return err
		}
	}
}

// Validate every pipeline step of a ->> form against forbidden heads and malformed step shapes. The compiler never
// macro-expands a step head, so step arguments are code even when the head names a macro.
func xaoCheckThreadSteps(steps any, macros any) any {
	if (steps == nil) {
		return nil
	} else {
		st := alHead(steps)
		if symbolp(st) {
			if ((st == nil) || alTruthy(xaoThreadBadHeadP(stringDowncase(alStr(st))))) {
				return alCat("Invalid ->> step: ", formatSexp(xaoFlDec(st)))
			} else {
				return xaoCheckThreadSteps(alTail(steps), macros)
			}
		} else if (pairp(st) && (!alTruthy(xaoFlFormP(st))) && alTruthy(xaoProperListP(st))) {
			shd := alHead(st)
			if ((pairp(shd) && (!alTruthy(xaoFlFormP(shd)))) ||
				(symbolp(shd) && (!(shd == nil)) && (!alTruthy(xaoThreadBadHeadP(stringDowncase(alStr(shd))))))) {
				err := xaoCheckThreadList(st, macros)
				if (err == nil) {
					return xaoCheckThreadSteps(alTail(steps), macros)
				} else {
					return err
				}
			} else {
				return alCat("Invalid ->> step: ", formatSexp(xaoFlDec(st)))
			}
		} else {
			return alCat("Invalid ->> step: ", formatSexp(xaoFlDec(st)))
		}
	}
}

// Validate ->> steps in the RHS expressions of let/let*/par-let bindings.
func xaoCheckThreadBnds(bnds any, macros any) any {
	if (bnds == nil) {
		return nil
	} else {
		b := alHead(bnds)
		if (pairp(b) && alTruthy(xaoProperListP(b)) && (xaoProperListLen(b) == 2)) {
			err := xaoCheckThreadExpr(alHead(alTail(b)), macros)
			if (err == nil) {
				return xaoCheckThreadBnds(alTail(bnds), macros)
			} else {
				return err
			}
		} else {
			return xaoCheckThreadBnds(alTail(bnds), macros)
		}
	}
}

// Validate ->> steps across all clauses of a cond form.
func xaoCheckThreadCond(cls any, macros any) any {
	if (cls == nil) {
		return nil
	} else {
		cl := alHead(cls)
		if (pairp(cl) && alTruthy(xaoProperListP(cl))) {
			err := xaoCheckThreadList(cl, macros)
			if (err == nil) {
				return xaoCheckThreadCond(alTail(cls), macros)
			} else {
				return err
			}
		} else {
			return xaoCheckThreadCond(alTail(cls), macros)
		}
	}
}

// Validate ->> steps across case branch bodies while skipping match key lists.
func xaoCheckThreadCase(cls any, macros any) any {
	if (cls == nil) {
		return nil
	} else {
		cl := alHead(cls)
		if (pairp(cl) && alTruthy(xaoProperListP(cl))) {
			err := xaoCheckThreadList(alTail(cl), macros)
			if (err == nil) {
				return xaoCheckThreadCase(alTail(cls), macros)
			} else {
				return err
			}
		} else {
			return xaoCheckThreadCase(alTail(cls), macros)
		}
	}
}

// Validate ->> steps across match :when guards and clause bodies while skipping patterns.
func xaoCheckThreadMatch(cls any, macros any) any {
	if (cls == nil) {
		return nil
	} else {
		cl := alHead(cls)
		if (pairp(cl) && alTruthy(xaoProperListP(cl)) && pairp(alTail(cl))) {
			de := xaoT18CheckThreadPat(alHead(cl), macros)
			if (!(de == nil)) {
				return de
			} else {
				rest := alTail(cl)
				if (symbolp(alHead(rest)) &&
					alEqual(stringDowncase(alStr(alHead(rest))), ":when") &&
					pairp(alTail(rest)) &&
					pairp(alTail(alTail(rest)))) {
					err := xaoCheckThreadExpr(alHead(alTail(rest)), macros)
					if (err == nil) {
						err2 := xaoCheckThreadList(alTail(alTail(rest)), macros)
						if (err2 == nil) {
							return xaoCheckThreadMatch(alTail(cls), macros)
						} else {
							return err2
						}
					} else {
						return err
					}
				} else {
					err := xaoCheckThreadList(rest, macros)
					if (err == nil) {
						return xaoCheckThreadMatch(alTail(cls), macros)
					} else {
						return err
					}
				}
			}
		} else {
			return xaoCheckThreadMatch(alTail(cls), macros)
		}
	}
}

// Validate ->> steps across recv-match timeout expressions, :when guards, and branch bodies.
func xaoCheckThreadRecv(cls any, macros any) any {
	if (cls == nil) {
		return nil
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xaoProperListP(cl)))) {
			return xaoCheckThreadRecv(alTail(cls), macros)
		} else if (pairp(alHead(cl)) &&
			symbolp(alHead(alHead(cl))) &&
			alTruthy(func() any {
				kw := stringDowncase(alStr(alHead(alHead(cl))))
				return (alEqual(kw, ":after") || alEqual(kw, ":timeout"))
			}())) {
			err := func() any { if pairp(alTail(alHead(cl))) { return xaoCheckThreadExpr(alHead(alTail(alHead(cl))), macros) }; return nil }()
			if (err == nil) {
				err2 := xaoCheckThreadList(alTail(cl), macros)
				if (err2 == nil) {
					return xaoCheckThreadRecv(alTail(cls), macros)
				} else {
					return err2
				}
			} else {
				return err
			}
		} else {
			err := xaoCheckThreadMatch([]any{cl}, macros)
			if (err == nil) {
				return xaoCheckThreadRecv(alTail(cls), macros)
			} else {
				return err
			}
		}
	}
}

// Validate ->> forms recursively within an expression, respecting quoting and special binding forms; the
// arguments of a known macro call are unevaluated syntax handed to the macro, so they are never checked.
func xaoCheckThreadExpr(expr any, macros any) any {
	if (!pairp(expr)) {
		return nil
	} else if alTruthy(xaoFlFormP(expr)) {
		return nil
	} else if (!alTruthy(xaoProperListP(expr))) {
		return nil
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (!symbolp(hd)) {
			return xaoCheckThreadList(expr, macros)
		} else if alTruthy(xaoReaderMacroP(hd, macros)) {
			return nil
		} else {
			hn := stringDowncase(alStr(hd))
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return nil
			} else if alEqual(hn, "quasiquote") {
				if pairp(args) {
					return xaoCheckThreadQq(alHead(args), 1, macros)
				} else {
					return nil
				}
			} else if alEqual(hn, "->>") {
				if (args == nil) {
					return "Syntax error: ->> requires at least 1 argument"
				} else {
					err := xaoCheckThreadExpr(alHead(args), macros)
					if (err == nil) {
						return xaoCheckThreadSteps(alTail(args), macros)
					} else {
						return err
					}
				}
			} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) &&
				pairp(args) &&
				alTruthy(xaoProperListP(alHead(args)))) {
				err := xaoCheckThreadBnds(alHead(args), macros)
				if (err == nil) {
					return xaoCheckThreadList(alTail(args), macros)
				} else {
					return err
				}
			} else if ((alEqual(hn, "mv-let") || alEqual(hn, "bind")) && pairp(args) && pairp(alTail(args))) {
				err := xaoCheckThreadExpr(alHead(alTail(args)), macros)
				if (err == nil) {
					return xaoCheckThreadList(alTail(alTail(args)), macros)
				} else {
					return err
				}
			} else if (alEqual(hn, "lambda") && pairp(args)) {
				rest := alTail(args)
				if (pairp(rest) &&
					symbolp(alHead(rest)) &&
					alEqual(stringDowncase(alStr(alHead(rest))), "->") &&
					pairp(alTail(rest)) &&
					pairp(alTail(alTail(rest)))) {
					return xaoCheckThreadList(alTail(alTail(rest)), macros)
				} else {
					return xaoCheckThreadList(rest, macros)
				}
			} else if alEqual(hn, "cond") {
				return xaoCheckThreadCond(args, macros)
			} else if (alEqual(hn, "case") && pairp(args)) {
				err := xaoCheckThreadExpr(alHead(args), macros)
				if (err == nil) {
					return xaoCheckThreadCase(alTail(args), macros)
				} else {
					return err
				}
			} else if (alEqual(hn, "pack-dyn") && alTruthy(xaoListLenEqFast(args, 2))) {
				return xaoCheckThreadExpr(alHead(alTail(args)), macros)
			} else if (alEqual(hn, "match") && pairp(args)) {
				err := xaoCheckThreadExpr(alHead(args), macros)
				if (err == nil) {
					return xaoCheckThreadMatch(alTail(args), macros)
				} else {
					return err
				}
			} else if alEqual(hn, "recv-match") {
				return xaoCheckThreadRecv(args, macros)
			} else if (alEqual(hn, "if-some") || alEqual(hn, "when-some")) {
				return xaoT18CheckThreadSome(args, macros)
			} else if (alEqual(hn, "if-match") || alEqual(hn, "when-match")) {
				return xaoT18CheckThreadIfmatch(args, macros)
			} else {
				return xaoCheckThreadList(args, macros)
			}
		}
	}
}

// Validate ->> steps inside inline parameter refinement predicates.
func xaoCheckThreadParams(ps any, macros any) any {
	if (ps == nil) {
		return nil
	} else {
		p := alHead(ps)
		if (pairp(p) && alTruthy(xaoProperListP(p)) && (xaoProperListLen(p) == 3)) {
			err := xaoCheckThreadExpr(nth(2, p), macros)
			if (err == nil) {
				return xaoCheckThreadParams(alTail(ps), macros)
			} else {
				return err
			}
		} else {
			return xaoCheckThreadParams(alTail(ps), macros)
		}
	}
}

// Validate ->> steps in a defun tail with in-scope type/effect params: at most one `-> ret` (its refinement predicate
// checked) and one capability slot are skipped exactly like xao-split-def-parts, then the whole remaining tail is code.
func xaoCheckThreadDefRestWithEff(rest any, tpset any, epset any, macros any) any {
	hasRet := (pairp(rest) &&
		symbolp(alHead(rest)) &&
		alEqual(stringDowncase(alStr(alHead(rest))), "->") &&
		pairp(alTail(rest)) &&
		pairp(alTail(alTail(rest))))
	pred := func() any { if alTruthy(hasRet) { return alTail(xaoSplitRetRefinementWithEff(alHead(alTail(rest)), tpset, epset)) }; return nil }()
	err0 := func() any { if (pred == nil) { return nil }; return xaoCheckThreadExpr(pred, macros) }()
	rem0 := func() any { if alTruthy(hasRet) { return alTail(alTail(rest)) }; return rest }()
	rem1 := func() any { if (pairp(rem0) && pairp(alTail(rem0)) && alTruthy(xaoCapSlotP(alHead(rem0)))) { return alTail(rem0) }; return rem0 }()
	if (err0 == nil) {
		return xaoCheckThreadList(rem1, macros)
	} else {
		return err0
	}
}

// Validate ->> steps across all top-level and module forms, skipping type/struct/data/import/export declarations
// and the unevaluated arguments of calls to the known macros in `macros`.
func xaoCheckThreadTop(forms any, macros any) any {
	if (forms == nil) {
		return nil
	} else {
		f := alHead(forms)
		err := func() any {
			if ((!pairp(f)) || (!alTruthy(xaoProperListP(f))) || (!symbolp(alHead(f)))) {
				return xaoCheckThreadExpr(f, macros)
			} else {
				hn := stringDowncase(alStr(alHead(f)))
				if (alEqual(hn, "struct") ||
					alEqual(hn, "defstruct") ||
					alEqual(hn, "data") ||
					alEqual(hn, "newtype") ||
					alEqual(hn, "type") ||
					alEqual(hn, "import") ||
					alEqual(hn, "export")) {
					return nil
				} else if (alEqual(hn, "module") && pairp(alTail(f))) {
					return xaoCheckThreadTop(alTail(alTail(f)), macros)
				} else if ((alEqual(hn, "def") ||
						alEqual(hn, "defun") ||
						alEqual(hn, "def-") ||
						alEqual(hn, "defun-local")) &&
					(xaoProperListLen(f) >= 4) &&
					alTruthy(xaoFnHdrValidP(alHead(alTail(f)))) &&
					alTruthy(xaoProperListP(nth(2, f)))) {
					tpset := xaoTparamsSet(xaoFnHdrTparams(alHead(alTail(f))), map[any]any{})
					epset := xaoEparamsSet(xaoFnHdrEparams(alHead(alTail(f))), map[any]any{})
					pe := xaoCheckThreadParams(nth(2, f), macros)
					if (pe == nil) {
						return xaoCheckThreadDefRestWithEff(alTail(alTail(alTail(f))), tpset, epset, macros)
					} else {
						return pe
					}
				} else if (alEqual(hn, "defmacro") && (xaoProperListLen(f) >= 4)) {
					return xaoCheckThreadList(alTail(alTail(alTail(f))), macros)
				} else if ((alEqual(hn, "law") || alEqual(hn, "bidi-law") || alEqual(hn, "verify-theorem")) &&
					(xaoProperListLen(f) >= 5)) {
					return xaoCheckThreadList(alTail(alTail(alTail(f))), macros)
				} else if (alEqual(hn, "defvar") && (xaoProperListLen(f) == 3)) {
					return xaoCheckThreadExpr(nth(2, f), macros)
				} else {
					return xaoCheckThreadExpr(f, macros)
				}
			}
		}()
		if (err == nil) {
			return xaoCheckThreadTop(alTail(forms), macros)
		} else {
			return err
		}
	}
}

// Clean error message for the first improper (dotted) code form found by xao-improper-code-m.
func xaoImproperMsg(bad any) string {
	if (pairp(bad) && alEq(alHead(bad), alSym("quote"))) {
		return "malformed quote: improper argument list"
	} else {
		return alCat("improper (dotted) list outside quote: ", formatSexp(xaoFlDec(bad)))
	}
}

// The lenient reader treats every non-reserved symbol in the input as a possible macro head.
// Check that case on demand rather than collecting, sorting and filtering the whole symbol set.
func xaoReaderMacroP(hd any, macros any) bool {
	if (macros == nil) {
		return ((!(hd == nil)) && (!alTruthy(xaoMacroReservedP(hd))))
	} else {
		return alHas(macros, hd)
	}
}

// Reader core: builtin parse plus a first, lenient dotted-code check (any non-reserved head may be a macro, so only
// special-form structure is checked), enough for import resolution to walk the forms safely.
func xaoParseProgramRaw(src string) struct{ Head bool; Tail any } {
	r := xaoParseLisp(src)
	if (alHead(r) == nil) {
		return r
	} else {
		bad := xaoImproperCodeM(alTail(r), nil)
		if (bad == nil) {
			return r
		} else {
			return struct{ Head bool; Tail any }{Head: nil, Tail: xaoImproperMsg(bad)}
		}
	}
}

// Names the compiler refuses as defmacro names (xa-umac-reserved-p), so a call headed by one is never a macro call.
func xaoMacroReservedP(s any) bool {
	hn := stringDowncase(alStr(s))
	n := alLen(hn)
	return (alEqual(hn, "nil") ||
		alEqual(hn, "t") ||
		alEqual(hn, "quote") ||
		alEqual(hn, "quasiquote") ||
		alEqual(hn, "unquote") ||
		alEqual(hn, "unquote-splicing") ||
		alEqual(hn, "if") ||
		alEqual(hn, "cond") ||
		alEqual(hn, "pack-dyn") ||
		alEqual(hn, "case") ||
		alEqual(hn, "match") ||
		alEqual(hn, "recv-match") ||
		alEqual(hn, "if-some") ||
		alEqual(hn, "when-some") ||
		alEqual(hn, "if-match") ||
		alEqual(hn, "when-match") ||
		alEqual(hn, "let") ||
		alEqual(hn, "let*") ||
		alEqual(hn, "par-let") ||
		alEqual(hn, "mv-let") ||
		alEqual(hn, "bind") ||
		alEqual(hn, "lambda") ||
		alEqual(hn, "progn") ||
		alEqual(hn, "and") ||
		alEqual(hn, "or") ||
		alEqual(hn, "def") ||
		alEqual(hn, "defun") ||
		alEqual(hn, "def-") ||
		alEqual(hn, "defun-local") ||
		alEqual(hn, "defmacro") ||
		alEqual(hn, "struct") ||
		alEqual(hn, "defstruct") ||
		alEqual(hn, "data") ||
		alEqual(hn, "newtype") ||
		alEqual(hn, "module") ||
		alEqual(hn, "import") ||
		alEqual(hn, "export") ||
		alEqual(hn, "law") ||
		alEqual(hn, "bidi-law") ||
		alEqual(hn, "verify-theorem") ||
		alEqual(hn, "requires") ||
		alEqual(hn, "ensures") ||
		alEqual(hn, "decreases") ||
		alEqual(hn, "setq") ||
		alEqual(hn, "defvar") ||
		alEqual(hn, "while") ||
		alEqual(hn, "with-arena") ||
		alEqual(hn, "catch-return") ||
		alEqual(hn, "return-val") ||
		alEqual(hn, "values") ||
		alEqual(hn, "future") ||
		alEqual(hn, "map") ||
		alEqual(hn, "->>") ||
		((n >= 5) && alEqual(alSub(hn, 0, 5), "__xa_")) ||
		((n >= 6) && alEqual(alSub(hn, 0, 6), "__xam_")) ||
		((n >= 7) && alEqual(alSub(hn, 0, 7), "xa-std-")))
}

// Post-resolution source checks (dotted code, then ->> shapes) outside macro-call arguments; returns an error or nil.
// When the guard keeps the program verbatim (unresolved import, external or local strict mode) any non-reserved head
// may be an unseen macro, so only special-form structure is checked.
func xaoCheckRes(forms []any, src string, res []any) any {
	sc := xaoMgScanToplevel(forms, nil, alAt(res, 0))
	fc := alOr(alAt(res, 1), func() any { return alOr(alAt(res, 4), func() any { return alHead(sc) }) })
	macros := func() any { if alTruthy(fc) { return nil }; return alTail(sc) }()
	bad := func() any { if alTruthy(fc) { return nil }; return xaoImproperCodeM(forms, macros) }()
	if (!(bad == nil)) {
		return xaoImproperMsg(bad)
	} else if (!(alTruthy(xaoStrContainsP(src, ">>")) || alTruthy(xaoStrContainsP(src, "|")))) {
		return nil
	} else {
		return xaoCheckThreadTop(forms, macros)
	}
}

// Program reader: like xao-parse-lisp, but unquoted dotted code and malformed ->> are clean errors. File-system
// free: in-file macros are known and any import counts as unresolved (the CLI uses xao-parse-program-file).
func xaoParseProgram(src string) struct{ Head bool; Tail any } {
	r := xaoParseProgramRaw(src)
	if (alHead(r) == nil) {
		return r
	} else {
		forms := alTail(r)
		res := []any{
			xaoMgCollect(forms, nil, nil, map[any]any{}),
			(!(xaoMgImports(forms, nil) == nil)),
			nil,
			nil,
			nil,
		}
		err := xaoCheckRes(forms, src, res)
		if (err == nil) {
			return r
		} else {
			return struct{ Head bool; Tail any }{Head: nil, Tail: err}
		}
	}
}

