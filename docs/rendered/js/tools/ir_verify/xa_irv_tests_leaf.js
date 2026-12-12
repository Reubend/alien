// [Alien pure view (js) | 2 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/** Leaf-verifier negative AIR fixtures, each `(name . air-module-form)`. */
// local
/** @returns {readonly unknown[]} */
function xavAirNegLeafCases() {
  return [
    cons(
      "air-neg-leaf-noguard-only",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [sym("attrs"), sym("noguard")],
          [sym("block"), sym("entry"), [[sym("x"), sym("val")]], [sym("ret"), sym("x")]]
        ]
      ]
    ),
    cons(
      "air-neg-leaf-no-tc-only",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [sym("attrs"), sym("no-tc")],
          [sym("block"), sym("entry"), [[sym("x"), sym("val")]], [sym("ret"), sym("x")]]
        ]
      ]
    ),
    cons(
      "air-neg-leaf-bail-str",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [sym("block"), sym("entry"), [[sym("x"), sym("val")]], [sym("trap"), "leaf_bail"]]
        ]
      ]
    ),
    cons(
      "air-neg-leaf-bail-sym",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("leaf_bail"), sym("val")]],
          sym("->"),
          [sym("val")],
          [sym("block"), sym("entry"), [[sym("leaf_bail"), sym("val")]], [sym("trap"), sym("leaf_bail")]]
        ]
      ]
    ),
    cons(
      "air-neg-leaf-bail-imm-sym",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("trap"), [sym("sym"), sym("leaf_bail")]]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-leaf-bail-imm-kind",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("trap"), [sym("kind"), sym("leaf_bail")]]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-leaf-bail-imm-str",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [sym("block"), sym("entry"), [[sym("x"), sym("val")]], [sym("trap"), [sym("str"), "leaf_bail"]]]
        ]
      ]
    ),
    cons(
      "air-neg-leaf-bail-cold-branch",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("w"), sym("i64")], [sym("l.val.bits"), sym("x")]],
            [sym("="), [sym("c"), sym("b1")], [sym("l.eq"), sym("w"), [sym("i"), 7n]]],
            [sym("br"), sym("c"), sym("bail"), sym("ok")]
          ],
          [sym("block"), sym("ok"), null, [sym("ret"), sym("x")]],
          [sym("block"), sym("bail"), null, [sym("attrs"), sym("cold")], [sym("trap"), "leaf_bail"]]
        ]
      ]
    )
  ];
}

/** Expected rejection reasons for `xav-air-neg-leaf-cases`. */
/** @returns {XaiStrPairList} */
function xavAirNegExpectedLeaf() {
  return [
    cons("air-neg-leaf-noguard-only", "f: function attr noguard requires a privileged module"),
    cons("air-neg-leaf-no-tc-only", "f: function attr no-tc requires a privileged module"),
    cons("air-neg-leaf-bail-str", "trap kind leaf_bail is reserved for compiler leaf clones"),
    cons("air-neg-leaf-bail-sym", "trap kind leaf_bail is reserved for compiler leaf clones"),
    cons("air-neg-leaf-bail-imm-sym", "trap kind leaf_bail is reserved for compiler leaf clones"),
    cons("air-neg-leaf-bail-imm-kind", "trap kind leaf_bail is reserved for compiler leaf clones"),
    cons("air-neg-leaf-bail-imm-str", "trap kind leaf_bail is reserved for compiler leaf clones"),
    cons("air-neg-leaf-bail-cold-branch", "trap kind leaf_bail is reserved for compiler leaf clones")
  ];
}

