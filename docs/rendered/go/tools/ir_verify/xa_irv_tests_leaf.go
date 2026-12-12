// [Alien pure view (go) | 2 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }

// Leaf-verifier negative AIR fixtures, each `(name . air-module-form)`.
// local
func xavAirNegLeafCases() []any {
	return []any{
		alCons("air-neg-leaf-noguard-only", []any{
			alSym("air-module"),
			alSym("m"),
			[]any{
				alSym("func"),
				alSym("f"),
				[]any{[]any{alSym("x"), alSym("val")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{[]any{alSym("x"), alSym("val")}},
					[]any{alSym("ret"), alSym("x")},
				},
			},
		}),
		alCons("air-neg-leaf-no-tc-only", []any{
			alSym("air-module"),
			alSym("m"),
			[]any{
				alSym("func"),
				alSym("f"),
				[]any{[]any{alSym("x"), alSym("val")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("no-tc")},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{[]any{alSym("x"), alSym("val")}},
					[]any{alSym("ret"), alSym("x")},
				},
			},
		}),
		alCons("air-neg-leaf-bail-str", []any{
			alSym("air-module"),
			alSym("m"),
			[]any{
				alSym("func"),
				alSym("f"),
				[]any{[]any{alSym("x"), alSym("val")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{[]any{alSym("x"), alSym("val")}},
					[]any{alSym("trap"), "leaf_bail"},
				},
			},
		}),
		alCons("air-neg-leaf-bail-sym", []any{
			alSym("air-module"),
			alSym("m"),
			[]any{
				alSym("func"),
				alSym("f"),
				[]any{[]any{alSym("leaf_bail"), alSym("val")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{[]any{alSym("leaf_bail"), alSym("val")}},
					[]any{alSym("trap"), alSym("leaf_bail")},
				},
			},
		}),
		alCons("air-neg-leaf-bail-imm-sym", []any{
			alSym("air-module"),
			alSym("m"),
			[]any{
				alSym("func"),
				alSym("f"),
				[]any{[]any{alSym("x"), alSym("val")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{[]any{alSym("x"), alSym("val")}},
					[]any{alSym("trap"), []any{alSym("sym"), alSym("leaf_bail")}},
				},
			},
		}),
		alCons("air-neg-leaf-bail-imm-kind", []any{
			alSym("air-module"),
			alSym("m"),
			[]any{
				alSym("func"),
				alSym("f"),
				[]any{[]any{alSym("x"), alSym("val")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{[]any{alSym("x"), alSym("val")}},
					[]any{alSym("trap"), []any{alSym("kind"), alSym("leaf_bail")}},
				},
			},
		}),
		alCons("air-neg-leaf-bail-imm-str", []any{
			alSym("air-module"),
			alSym("m"),
			[]any{
				alSym("func"),
				alSym("f"),
				[]any{[]any{alSym("x"), alSym("val")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{[]any{alSym("x"), alSym("val")}},
					[]any{alSym("trap"), []any{alSym("str"), "leaf_bail"}},
				},
			},
		}),
		alCons("air-neg-leaf-bail-cold-branch", []any{
			alSym("air-module"),
			alSym("m"),
			[]any{
				alSym("func"),
				alSym("f"),
				[]any{[]any{alSym("x"), alSym("val")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{[]any{alSym("x"), alSym("val")}},
					[]any{alSym("="), []any{alSym("w"), alSym("i64")}, []any{alSym("l.val.bits"), alSym("x")}},
					[]any{
						alSym("="),
						[]any{alSym("c"), alSym("b1")},
						[]any{alSym("l.eq"), alSym("w"), []any{alSym("i"), 7}},
					},
					[]any{alSym("br"), alSym("c"), alSym("bail"), alSym("ok")},
				},
				[]any{alSym("block"), alSym("ok"), nil, []any{alSym("ret"), alSym("x")}},
				[]any{
					alSym("block"),
					alSym("bail"),
					nil,
					[]any{alSym("attrs"), alSym("cold")},
					[]any{alSym("trap"), "leaf_bail"},
				},
			},
		}),
	}
}

// Expected rejection reasons for `xav-air-neg-leaf-cases`.
func xavAirNegExpectedLeaf() XaiStrPairList {
	return []any{
		alCons("air-neg-leaf-noguard-only", "f: function attr noguard requires a privileged module"),
		alCons("air-neg-leaf-no-tc-only", "f: function attr no-tc requires a privileged module"),
		alCons("air-neg-leaf-bail-str", "trap kind leaf_bail is reserved for compiler leaf clones"),
		alCons("air-neg-leaf-bail-sym", "trap kind leaf_bail is reserved for compiler leaf clones"),
		alCons("air-neg-leaf-bail-imm-sym", "trap kind leaf_bail is reserved for compiler leaf clones"),
		alCons("air-neg-leaf-bail-imm-kind", "trap kind leaf_bail is reserved for compiler leaf clones"),
		alCons("air-neg-leaf-bail-imm-str", "trap kind leaf_bail is reserved for compiler leaf clones"),
		alCons("air-neg-leaf-bail-cold-branch", "trap kind leaf_bail is reserved for compiler leaf clones"),
	}
}

