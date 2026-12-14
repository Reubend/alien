// [Alien pure view (go) | 16 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

func alSym(s string) AlSym { return AlSym(s) }

// Static error strings for invalid midstate/block arguments passed to HMAC-SHA256 and SHA-256 midstate builtins.
func xaAirRtW1dHmacData() any {
	return []any{
		[]any{
			alSym("data"),
			"rt_d_hmac_sha256_bad_st",
			"string",
			"bytes-hmac-sha256-mac: state must be 64 bytes\n",
		},
		[]any{
			alSym("data"),
			"rt_d_sha256_mid_bad_blk",
			"string",
			"bytes-sha256-midstate: input length must be a positive multiple of 64\n",
		},
		[]any{
			alSym("data"),
			"rt_d_sha256_mid_bad_arg",
			"string",
			"bytes-sha256-from-midstate: invalid state, prefix, or output length\n",
		},
		[]any{
			alSym("data"),
			"rt_d_sha256_slice_bad_arg",
			"string",
			"bytes-sha256-slice: invalid offset, length, or total size\n",
		},
	}
}

// Precompute 64-byte opaque HMAC-SHA256 midstate `ipad_st[32] || opad_st[32]` into `out_obj + 16`, wiping scratch.
// local
func xaAirRtW1dHmacInitRawRoutine() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_hmac_sha256_init_raw",
			[]any{
				[]any{alSym("kp"), alSym("i64")},
				[]any{alSym("klen"), alSym("i64")},
				[]any{alSym("out_obj"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("scratch"), alSym("ptr"), []any{alSym("alloca"), 128}},
					[]any{alSym("opad"), alSym("ptr"), []any{alSym("ptr+"), alSym("scratch"), 64}},
					[]any{
						alSym("shani"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_sha_ni"}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("klen"), 32},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("kptr"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("kp")}},
							[]any{alSym("k0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("kptr"), 0}},
							[]any{alSym("k1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("kptr"), 8}},
							[]any{alSym("k2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("kptr"), 16}},
							[]any{alSym("k3"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("kptr"), 24}},
							[]any{
								alSym("hcp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_hmac_consts"}}},
							},
							[]any{
								alSym("ip16"),
								[]any{alSym("vec"), alSym("i8"), 16},
								[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("hcp"), 0},
							},
							[]any{
								alSym("op16"),
								[]any{alSym("vec"), alSym("i8"), 16},
								[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("hcp"), 16},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("scratch"),
							0,
							[]any{alSym("xor"), alSym("k0"), 3906369333256140342},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("scratch"),
							8,
							[]any{alSym("xor"), alSym("k1"), 3906369333256140342},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("scratch"),
							16,
							[]any{alSym("xor"), alSym("k2"), 3906369333256140342},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("scratch"),
							24,
							[]any{alSym("xor"), alSym("k3"), 3906369333256140342},
						},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i8"), 16},
							alSym("scratch"),
							32,
							alSym("ip16"),
						},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i8"), 16},
							alSym("scratch"),
							48,
							alSym("ip16"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("scratch"),
							64,
							[]any{alSym("xor"), alSym("k0"), 6655295901103053916},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("scratch"),
							72,
							[]any{alSym("xor"), alSym("k1"), 6655295901103053916},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("scratch"),
							80,
							[]any{alSym("xor"), alSym("k2"), 6655295901103053916},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("scratch"),
							88,
							[]any{alSym("xor"), alSym("k3"), 6655295901103053916},
						},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i8"), 16},
							alSym("scratch"),
							96,
							alSym("op16"),
						},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i8"), 16},
							alSym("scratch"),
							112,
							alSym("op16"),
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("klen"), 64},
						[]any{
							alSym("progn"),
							[]any{
								alSym("call-void"),
								"rt_sha256_raw",
								alSym("kp"),
								alSym("klen"),
								[]any{alSym("ptr->i64"), alSym("scratch")},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("k0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("scratch"), 0}},
									[]any{alSym("k1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("scratch"), 8}},
									[]any{alSym("k2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("scratch"), 16}},
									[]any{alSym("k3"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("scratch"), 24}},
									[]any{
										alSym("hcp"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_hmac_consts"}}},
									},
									[]any{
										alSym("ip16"),
										[]any{alSym("vec"), alSym("i8"), 16},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("hcp"), 0},
									},
									[]any{
										alSym("op16"),
										[]any{alSym("vec"), alSym("i8"), 16},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("hcp"), 16},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("scratch"),
									0,
									[]any{alSym("xor"), alSym("k0"), 3906369333256140342},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("scratch"),
									8,
									[]any{alSym("xor"), alSym("k1"), 3906369333256140342},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("scratch"),
									16,
									[]any{alSym("xor"), alSym("k2"), 3906369333256140342},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("scratch"),
									24,
									[]any{alSym("xor"), alSym("k3"), 3906369333256140342},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("scratch"),
									32,
									alSym("ip16"),
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("scratch"),
									48,
									alSym("ip16"),
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("scratch"),
									64,
									[]any{alSym("xor"), alSym("k0"), 6655295901103053916},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("scratch"),
									72,
									[]any{alSym("xor"), alSym("k1"), 6655295901103053916},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("scratch"),
									80,
									[]any{alSym("xor"), alSym("k2"), 6655295901103053916},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("scratch"),
									88,
									[]any{alSym("xor"), alSym("k3"), 6655295901103053916},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("scratch"),
									96,
									alSym("op16"),
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("scratch"),
									112,
									alSym("op16"),
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("kptr"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("kp")}},
								[]any{alSym("i"), alSym("i64"), 0},
							},
							[]any{alSym("store"), alSym("i64"), alSym("scratch"), 0, 0},
							[]any{alSym("store"), alSym("i64"), alSym("scratch"), 8, 0},
							[]any{alSym("store"), alSym("i64"), alSym("scratch"), 16, 0},
							[]any{alSym("store"), alSym("i64"), alSym("scratch"), 24, 0},
							[]any{alSym("store"), alSym("i64"), alSym("scratch"), 32, 0},
							[]any{alSym("store"), alSym("i64"), alSym("scratch"), 40, 0},
							[]any{alSym("store"), alSym("i64"), alSym("scratch"), 48, 0},
							[]any{alSym("store"), alSym("i64"), alSym("scratch"), 56, 0},
							[]any{
								alSym("while"),
								[]any{alSym("<="), []any{alSym("+"), alSym("i"), 8}, alSym("klen")},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("scratch"),
									alSym("i"),
									[]any{alSym("load"), alSym("i64"), alSym("kptr"), alSym("i")},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("klen")},
								[]any{
									alSym("store"),
									alSym("i8"),
									alSym("scratch"),
									alSym("i"),
									[]any{alSym("load"), alSym("i8"), alSym("kptr"), alSym("i")},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("j"), alSym("i64"), 0}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("j"), 8},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("kw"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i64"), alSym("scratch"), alSym("j"), 8, 0},
											},
										},
										[]any{
											alSym("storex"),
											alSym("i64"),
											alSym("scratch"),
											alSym("j"),
											8,
											0,
											[]any{alSym("xor"), alSym("kw"), 3906369333256140342},
										},
										[]any{
											alSym("storex"),
											alSym("i64"),
											alSym("opad"),
											alSym("j"),
											8,
											0,
											[]any{alSym("xor"), alSym("kw"), 6655295901103053916},
										},
									},
									[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
								},
							},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("h0p"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_sha_h0"}}},
						},
						[]any{
							alSym("h0a"),
							[]any{alSym("vec"), alSym("i8"), 16},
							[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("h0p"), 0},
						},
						[]any{
							alSym("h0b"),
							[]any{alSym("vec"), alSym("i8"), 16},
							[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("h0p"), 16},
						},
						[]any{
							alSym("op"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("out_obj"), 16}},
						},
					},
					[]any{alSym("vstore"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 0, alSym("h0a")},
					[]any{alSym("vstore"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 16, alSym("h0b")},
					[]any{alSym("vstore"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 32, alSym("h0a")},
					[]any{alSym("vstore"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 48, alSym("h0b")},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("shani"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("call-void"),
								"rt_sha256_blocks_shani",
								alSym("op"),
								[]any{alSym("ptr->i64"), alSym("scratch")},
								1,
							},
							[]any{
								alSym("call-void"),
								"rt_sha256_blocks_shani",
								[]any{alSym("ptr+"), alSym("op"), 32},
								[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 64},
								1,
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("call-void"),
								"rt_w1d_sha256_blocks_scalar",
								alSym("op"),
								[]any{alSym("ptr->i64"), alSym("scratch")},
								1,
							},
							[]any{
								alSym("call-void"),
								"rt_w1d_sha256_blocks_scalar",
								[]any{alSym("ptr+"), alSym("op"), 32},
								[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 64},
								1,
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("base"), alSym("i64"), []any{alSym("ptr->i64"), alSym("scratch")}},
						[]any{alSym("wi"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("wi"), 128},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), alSym("wi")}},
							0,
							0,
						},
						[]any{alSym("set!"), alSym("wi"), []any{alSym("+"), alSym("wi"), 8}},
					},
				},
				[]any{alSym("fence")},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("out_obj"), 2}}},
			},
		},
	}
}

// Frameless tailcall entrypoint `bytes-hmac-sha256-init(key) -> str(64)` plus GC-safe slow/sandbox helper.
// local
func xaAirRtW1dHmacInitBuiltin() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_hmac_sha256_init_slow",
			[]any{[]any{alSym("key"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("klen0"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("key")}, 2}},
								8,
							},
						},
						[]any{
							alSym("kcost"),
							alSym("i64"),
							[]any{alSym("select"), []any{alSym(">"), alSym("klen0"), 64}, alSym("klen0"), 0},
						},
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_sb_charge",
						[]any{alSym("+"), 2, []any{alSym("shr"), alSym("kcost"), 6}},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", 64}},
					[]any{alSym("ok"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("key")}, 2}},
					[]any{
						alSym("klen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ok")}, 8},
					},
					[]any{alSym("oo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1d_hmac_sha256_init_raw",
					[]any{alSym("+"), alSym("ok"), 16},
					alSym("klen"),
					alSym("oo"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_hmac_sha256_init",
			[]any{[]any{alSym("key"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wk"), alSym("i64"), []any{alSym("val->i64"), alSym("key")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wk"), 7}, 2},
					[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("hp0"), alSym("i64"), []any{alSym("hp-get")}},
						[]any{alSym("lim"), alSym("i64"), []any{alSym("hl-get")}},
						[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("hp0"), 88}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
							[]any{alSym("u<"), alSym("nxt"), alSym("hp0")},
							[]any{alSym("u>"), alSym("nxt"), alSym("lim")},
						},
						[]any{alSym("tailcall"), "rt_w1d_hmac_sha256_init_slow", alSym("key")},
					},
					[]any{alSym("hp-set"), alSym("nxt")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hp0")}},
							[]any{alSym("ok"), alSym("i64"), []any{alSym("-"), alSym("wk"), 2}},
							[]any{
								alSym("klen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ok")}, 8},
							},
						},
						[]any{alSym("store"), alSym("i64"), alSym("op"), 0, 22544},
						[]any{alSym("store"), alSym("i64"), alSym("op"), 8, 64},
						[]any{alSym("store"), alSym("i64"), alSym("op"), 80, 0},
						[]any{
							alSym("tailcall"),
							"rt_w1d_hmac_sha256_init_raw",
							[]any{alSym("+"), alSym("ok"), 16},
							alSym("klen"),
							alSym("hp0"),
						},
					},
				},
			},
		},
	}
}

// Compute 32-byte HMAC-SHA256 tag from precomputed 64-byte midstate `stp` into `out_obj + 16`, wiping scratch.
// local
func xaAirRtW1dHmacMacRawRoutine() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_hmac_sha256_mac_raw",
			[]any{
				[]any{alSym("stp"), alSym("i64")},
				[]any{alSym("mp"), alSym("i64")},
				[]any{alSym("mlen"), alSym("i64")},
				[]any{alSym("out_obj"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("scratch"), alSym("ptr"), []any{alSym("alloca"), 160}},
					[]any{alSym("mblk"), alSym("ptr"), []any{alSym("ptr+"), alSym("scratch"), 32}},
					[]any{alSym("sptr"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("stp")}},
					[]any{
						alSym("shani"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_sha_ni"}},
							0,
						},
					},
					[]any{alSym("pos"), alSym("i64"), 0},
				},
				[]any{
					alSym("vstore"),
					[]any{alSym("vec"), alSym("i8"), 16},
					alSym("scratch"),
					0,
					[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sptr"), 0},
				},
				[]any{
					alSym("vstore"),
					[]any{alSym("vec"), alSym("i8"), 16},
					alSym("scratch"),
					16,
					[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sptr"), 16},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("mlen"), 64},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("nblks"), alSym("i64"), []any{alSym("shr"), alSym("mlen"), 6}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("shani"), 0},
							[]any{
								alSym("call-void"),
								"rt_sha256_blocks_shani",
								alSym("scratch"),
								alSym("mp"),
								alSym("nblks"),
							},
							[]any{
								alSym("call-void"),
								"rt_w1d_sha256_blocks_scalar",
								alSym("scratch"),
								alSym("mp"),
								alSym("nblks"),
							},
						},
						[]any{alSym("set!"), alSym("pos"), []any{alSym("shl"), alSym("nblks"), 6}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("mlen"), alSym("pos")}},
						[]any{
							alSym("mptr"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("mp"), alSym("pos")}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("rem"), 56},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("mblk"),
								0,
								[]any{alSym("load"), alSym("i64"), alSym("mptr"), 0},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("mblk"),
								8,
								[]any{alSym("load"), alSym("i64"), alSym("mptr"), 8},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("mblk"),
								16,
								[]any{alSym("load"), alSym("i64"), alSym("mptr"), 16},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("mblk"),
								24,
								[]any{alSym("load"), alSym("i64"), alSym("mptr"), 24},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("mblk"),
								32,
								[]any{alSym("load"), alSym("i64"), alSym("mptr"), 32},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("mblk"),
								40,
								[]any{alSym("load"), alSym("i64"), alSym("mptr"), 40},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("mblk"),
								48,
								[]any{alSym("load"), alSym("i64"), alSym("mptr"), 48},
							},
							[]any{alSym("store"), alSym("i64"), alSym("mblk"), 56, 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("i"), alSym("i64"), 56}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("i"), alSym("rem")},
									[]any{
										alSym("store"),
										alSym("i8"),
										alSym("mblk"),
										alSym("i"),
										[]any{alSym("load"), alSym("i8"), alSym("mptr"), alSym("i")},
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("mblk"),
								alSym("rem"),
								[]any{alSym("trunc"), alSym("i8"), 128},
							},
							[]any{alSym("store"), alSym("i64"), alSym("mblk"), 64, 0},
							[]any{alSym("store"), alSym("i64"), alSym("mblk"), 72, 0},
							[]any{alSym("store"), alSym("i64"), alSym("mblk"), 80, 0},
							[]any{alSym("store"), alSym("i64"), alSym("mblk"), 88, 0},
							[]any{alSym("store"), alSym("i64"), alSym("mblk"), 96, 0},
							[]any{alSym("store"), alSym("i64"), alSym("mblk"), 104, 0},
							[]any{alSym("store"), alSym("i64"), alSym("mblk"), 112, 0},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("mblk"),
								120,
								[]any{alSym("bswap64"), []any{alSym("shl"), []any{alSym("+"), 64, alSym("mlen")}, 3}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("shani"), 0},
								[]any{
									alSym("call-void"),
									"rt_sha256_blocks_shani",
									alSym("scratch"),
									[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 32},
									2,
								},
								[]any{
									alSym("call-void"),
									"rt_w1d_sha256_blocks_scalar",
									alSym("scratch"),
									[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 32},
									2,
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("i"), alSym("i64"), 0}},
							[]any{
								alSym("while"),
								[]any{alSym("<="), []any{alSym("+"), alSym("i"), 8}, alSym("rem")},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("mblk"),
									alSym("i"),
									[]any{alSym("load"), alSym("i64"), alSym("mptr"), alSym("i")},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("z"), alSym("i64"), alSym("i")}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("z"), 56},
									[]any{alSym("store"), alSym("i64"), alSym("mblk"), alSym("z"), 0},
									[]any{alSym("set!"), alSym("z"), []any{alSym("+"), alSym("z"), 8}},
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("rem")},
								[]any{
									alSym("store"),
									alSym("i8"),
									alSym("mblk"),
									alSym("i"),
									[]any{alSym("load"), alSym("i8"), alSym("mptr"), alSym("i")},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("mblk"),
								alSym("rem"),
								[]any{alSym("trunc"), alSym("i8"), 128},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("mblk"),
								56,
								[]any{alSym("bswap64"), []any{alSym("shl"), []any{alSym("+"), 64, alSym("mlen")}, 3}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("shani"), 0},
								[]any{
									alSym("call-void"),
									"rt_sha256_blocks_shani",
									alSym("scratch"),
									[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 32},
									1,
								},
								[]any{
									alSym("call-void"),
									"rt_w1d_sha256_blocks_scalar",
									alSym("scratch"),
									[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 32},
									1,
								},
							},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("scratch"),
					32,
					[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 0}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("scratch"),
					36,
					[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 4}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("scratch"),
					40,
					[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 8}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("scratch"),
					44,
					[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 12}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("scratch"),
					48,
					[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 16}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("scratch"),
					52,
					[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 20}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("scratch"),
					56,
					[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 24}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("scratch"),
					60,
					[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 28}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("hcp"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_hmac_consts"}}},
						},
					},
					[]any{
						alSym("vstore"),
						[]any{alSym("vec"), alSym("i8"), 16},
						alSym("scratch"),
						64,
						[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("hcp"), 32},
					},
					[]any{
						alSym("vstore"),
						[]any{alSym("vec"), alSym("i8"), 16},
						alSym("scratch"),
						80,
						[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("hcp"), 48},
					},
				},
				[]any{
					alSym("vstore"),
					[]any{alSym("vec"), alSym("i8"), 16},
					alSym("scratch"),
					0,
					[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sptr"), 32},
				},
				[]any{
					alSym("vstore"),
					[]any{alSym("vec"), alSym("i8"), 16},
					alSym("scratch"),
					16,
					[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sptr"), 48},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("shani"), 0},
					[]any{
						alSym("call-void"),
						"rt_sha256_blocks_shani",
						alSym("scratch"),
						[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 32},
						1,
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_sha256_blocks_scalar",
						alSym("scratch"),
						[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 32},
						1,
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("op"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("out_obj"), 16}},
						},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("op"),
						0,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 0}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("op"),
						4,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 4}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("op"),
						8,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 8}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("op"),
						12,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 12}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("op"),
						16,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 16}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("op"),
						20,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 20}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("op"),
						24,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 24}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("op"),
						28,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 28}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("base"), alSym("i64"), []any{alSym("ptr->i64"), alSym("scratch")}},
						[]any{alSym("wi"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("wi"), 160},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), alSym("wi")}},
							0,
							0,
						},
						[]any{alSym("set!"), alSym("wi"), []any{alSym("+"), alSym("wi"), 8}},
					},
				},
				[]any{alSym("fence")},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("out_obj"), 2}}},
			},
		},
	}
}

// Frameless tailcall entrypoint `bytes-hmac-sha256-mac(state64, msg) -> str(32)` plus error and GC-safe slow helpers.
// local
func xaAirRtW1dHmacMacBuiltin() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_hmac_sha256_bad_st",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_hmac_sha256_bad_st"}},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_hmac_sha256_mac_slow",
			[]any{[]any{alSym("state64"), alSym("val")}, []any{alSym("msg"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{
					alSym("call-void"),
					"rt_w1d_sb_charge",
					[]any{
						alSym("+"),
						2,
						[]any{
							alSym("shr"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("msg")}, 2}},
								8,
							},
							6,
						},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", 32}},
					[]any{
						alSym("os"),
						alSym("i64"),
						[]any{alSym("-"), []any{alSym("val->i64"), alSym("state64")}, 2},
					},
					[]any{alSym("om"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("msg")}, 2}},
					[]any{
						alSym("mlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("om")}, 8},
					},
					[]any{alSym("oo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1d_hmac_sha256_mac_raw",
					[]any{alSym("+"), alSym("os"), 16},
					[]any{alSym("+"), alSym("om"), 16},
					alSym("mlen"),
					alSym("oo"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_hmac_sha256_mac",
			[]any{[]any{alSym("state64"), alSym("val")}, []any{alSym("msg"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("state64")}},
					[]any{alSym("wm"), alSym("i64"), []any{alSym("val->i64"), alSym("msg")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
						[]any{alSym("!="), []any{alSym("and"), alSym("wm"), 7}, 2},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("os0"), alSym("i64"), []any{alSym("-"), alSym("ws"), 2}},
						[]any{alSym("om0"), alSym("i64"), []any{alSym("-"), alSym("wm"), 2}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("os0")}, 8},
							64,
						},
						[]any{alSym("tailcall"), "rt_w1d_hmac_sha256_bad_st"},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("hp0"), alSym("i64"), []any{alSym("hp-get")}},
							[]any{alSym("lim"), alSym("i64"), []any{alSym("hl-get")}},
							[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("hp0"), 56}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
								[]any{alSym("u<"), alSym("nxt"), alSym("hp0")},
								[]any{alSym("u>"), alSym("nxt"), alSym("lim")},
							},
							[]any{alSym("tailcall"), "rt_w1d_hmac_sha256_mac_slow", alSym("state64"), alSym("msg")},
						},
						[]any{alSym("hp-set"), alSym("nxt")},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hp0")}},
								[]any{
									alSym("mlen0"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("om0")}, 8},
								},
							},
							[]any{alSym("store"), alSym("i64"), alSym("op"), 0, 14352},
							[]any{alSym("store"), alSym("i64"), alSym("op"), 8, 32},
							[]any{alSym("store"), alSym("i64"), alSym("op"), 48, 0},
							[]any{
								alSym("tailcall"),
								"rt_w1d_hmac_sha256_mac_raw",
								[]any{alSym("+"), alSym("os0"), 16},
								[]any{alSym("+"), alSym("om0"), 16},
								alSym("mlen0"),
								alSym("hp0"),
							},
						},
					},
				},
			},
		},
	}
}

// Compress `nblks` 64-byte blocks starting from SHA-256 IV into raw 32-byte midstate `out_obj + 16`.
// local
func xaAirRtW1dSha256MidstateRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sha256_mid_bad_blk",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sha256_mid_bad_blk"}},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sha256_midstate_raw",
			[]any{
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("nblks"), alSym("i64")},
				[]any{alSym("out_obj"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("h0p"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_sha_h0"}}},
					},
					[]any{
						alSym("op"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("out_obj"), 16}},
					},
					[]any{
						alSym("shani"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_sha_ni"}},
							0,
						},
					},
				},
				[]any{
					alSym("vstore"),
					[]any{alSym("vec"), alSym("i8"), 16},
					alSym("op"),
					0,
					[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("h0p"), 0},
				},
				[]any{
					alSym("vstore"),
					[]any{alSym("vec"), alSym("i8"), 16},
					alSym("op"),
					16,
					[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("h0p"), 16},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("shani"), 0},
					[]any{alSym("call-void"), "rt_sha256_blocks_shani", alSym("op"), alSym("bp"), alSym("nblks")},
					[]any{
						alSym("call-void"),
						"rt_w1d_sha256_blocks_scalar",
						alSym("op"),
						alSym("bp"),
						alSym("nblks"),
					},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("out_obj"), 2}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sha256_midstate_slow",
			[]any{[]any{alSym("blk"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{
					alSym("call-void"),
					"rt_w1d_sb_charge",
					[]any{
						alSym("shr"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("blk")}, 2}},
							8,
						},
						6,
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", 32}},
					[]any{alSym("ob"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("blk")}, 2}},
					[]any{
						alSym("nblks"),
						alSym("i64"),
						[]any{
							alSym("shr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ob")}, 8},
							6,
						},
					},
					[]any{alSym("oo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1d_sha256_midstate_raw",
					[]any{alSym("+"), alSym("ob"), 16},
					alSym("nblks"),
					alSym("oo"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_sha256_midstate",
			[]any{[]any{alSym("blk"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("blk")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wb"), 7}, 2},
					[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("ob"), alSym("i64"), []any{alSym("-"), alSym("wb"), 2}},
						[]any{
							alSym("blen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ob")}, 8},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<="), alSym("blen"), 0},
							[]any{alSym("!="), []any{alSym("and"), alSym("blen"), 63}, 0},
						},
						[]any{alSym("tailcall"), "rt_w1d_sha256_mid_bad_blk"},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("hp0"), alSym("i64"), []any{alSym("hp-get")}},
							[]any{alSym("lim"), alSym("i64"), []any{alSym("hl-get")}},
							[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("hp0"), 56}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
								[]any{alSym("u<"), alSym("nxt"), alSym("hp0")},
								[]any{alSym("u>"), alSym("nxt"), alSym("lim")},
							},
							[]any{alSym("tailcall"), "rt_w1d_sha256_midstate_slow", alSym("blk")},
						},
						[]any{alSym("hp-set"), alSym("nxt")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hp0")}}},
							[]any{alSym("store"), alSym("i64"), alSym("op"), 0, 14352},
							[]any{alSym("store"), alSym("i64"), alSym("op"), 8, 32},
							[]any{alSym("store"), alSym("i64"), alSym("op"), 48, 0},
							[]any{
								alSym("tailcall"),
								"rt_w1d_sha256_midstate_raw",
								[]any{alSym("+"), alSym("ob"), 16},
								[]any{alSym("shr"), alSym("blen"), 6},
								alSym("hp0"),
							},
						},
					},
				},
			},
		},
	}
}

// Finalize SHA-256 from precomputed 32-byte midstate over `hdr || span[mp_i64..mp_i64+mlen)` with total byte length
// `pfx + len(hdr) + mlen`, writing `out_len` (`1..32`) bytes into `out_obj + 16` and scrubbing stack scratch.
// local
func xaAirRtW1dSha256FromMidRawRoutine() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sha256_from_mid_raw",
			[]any{
				[]any{alSym("st_p"), alSym("i64")},
				[]any{alSym("hdr_obj"), alSym("i64")},
				[]any{alSym("mp_i64"), alSym("i64")},
				[]any{alSym("mlen"), alSym("i64")},
				[]any{alSym("pfx"), alSym("i64")},
				[]any{alSym("out_obj"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("scratch"), alSym("ptr"), []any{alSym("alloca"), 160}},
					[]any{alSym("mblk"), alSym("ptr"), []any{alSym("ptr+"), alSym("scratch"), 32}},
					[]any{alSym("sptr"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("st_p")}},
					[]any{
						alSym("hp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("hdr_obj"), 16}},
					},
					[]any{
						alSym("hlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hdr_obj")}, 8},
					},
					[]any{alSym("mp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("mp_i64")}},
					[]any{
						alSym("olen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("out_obj")}, 8},
					},
					[]any{alSym("tot_tail"), alSym("i64"), []any{alSym("+"), alSym("hlen"), alSym("mlen")}},
					[]any{
						alSym("tot_bits_be"),
						alSym("i64"),
						[]any{
							alSym("bswap64"),
							[]any{alSym("shl"), []any{alSym("+"), alSym("pfx"), alSym("tot_tail")}, 3},
						},
					},
					[]any{
						alSym("shani"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_sha_ni"}},
							0,
						},
					},
					[]any{alSym("wipe_n"), alSym("i64"), 96},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("scratch"),
					0,
					[]any{alSym("load"), alSym("i64"), alSym("sptr"), 0},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("scratch"),
					8,
					[]any{alSym("load"), alSym("i64"), alSym("sptr"), 8},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("scratch"),
					16,
					[]any{alSym("load"), alSym("i64"), alSym("sptr"), 16},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("scratch"),
					24,
					[]any{alSym("load"), alSym("i64"), alSym("sptr"), 24},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("tot_tail"), 56},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), alSym("mblk"), 0, 0},
						[]any{alSym("store"), alSym("i64"), alSym("mblk"), 8, 0},
						[]any{alSym("store"), alSym("i64"), alSym("mblk"), 16, 0},
						[]any{alSym("store"), alSym("i64"), alSym("mblk"), 24, 0},
						[]any{alSym("store"), alSym("i64"), alSym("mblk"), 32, 0},
						[]any{alSym("store"), alSym("i64"), alSym("mblk"), 40, 0},
						[]any{alSym("store"), alSym("i64"), alSym("mblk"), 48, 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("i"), alSym("i64"), 0}},
							[]any{
								alSym("while"),
								[]any{alSym("<="), []any{alSym("+"), alSym("i"), 8}, alSym("hlen")},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("mblk"),
									alSym("i"),
									[]any{alSym("load"), alSym("i64"), alSym("hp"), alSym("i")},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("hlen")},
								[]any{
									alSym("store"),
									alSym("i8"),
									alSym("mblk"),
									alSym("i"),
									[]any{alSym("load"), alSym("i8"), alSym("hp"), alSym("i")},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("j"), alSym("i64"), 0},
								[]any{alSym("dst"), alSym("ptr"), []any{alSym("ptr+"), alSym("mblk"), alSym("hlen")}},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<="), []any{alSym("+"), alSym("j"), 8}, alSym("mlen")},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("dst"),
									alSym("j"),
									[]any{alSym("load"), alSym("i64"), alSym("mp"), alSym("j")},
								},
								[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 8}},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("j"), alSym("mlen")},
								[]any{
									alSym("store"),
									alSym("i8"),
									alSym("dst"),
									alSym("j"),
									[]any{alSym("load"), alSym("i8"), alSym("mp"), alSym("j")},
								},
								[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
							},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("mblk"),
							alSym("tot_tail"),
							[]any{alSym("trunc"), alSym("i8"), 128},
						},
						[]any{alSym("store"), alSym("i64"), alSym("mblk"), 56, alSym("tot_bits_be")},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("shani"), 0},
							[]any{
								alSym("call-void"),
								"rt_sha256_blocks_shani",
								alSym("scratch"),
								[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 32},
								1,
							},
							[]any{
								alSym("call-void"),
								"rt_w1d_sha256_blocks_scalar",
								alSym("scratch"),
								[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 32},
								1,
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("fill"), alSym("i64"), 0},
							[]any{alSym("hpos"), alSym("i64"), 0},
							[]any{alSym("mpos"), alSym("i64"), 0},
						},
						[]any{alSym("set!"), alSym("wipe_n"), 160},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("hlen"), 64},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("nb"), alSym("i64"), []any{alSym("shr"), alSym("hlen"), 6}}},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("shani"), 0},
									[]any{
										alSym("call-void"),
										"rt_sha256_blocks_shani",
										alSym("scratch"),
										[]any{alSym("+"), alSym("hdr_obj"), 16},
										alSym("nb"),
									},
									[]any{
										alSym("call-void"),
										"rt_w1d_sha256_blocks_scalar",
										alSym("scratch"),
										[]any{alSym("+"), alSym("hdr_obj"), 16},
										alSym("nb"),
									},
								},
								[]any{alSym("set!"), alSym("hpos"), []any{alSym("shl"), alSym("nb"), 6}},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("hrem"), alSym("i64"), []any{alSym("-"), alSym("hlen"), alSym("hpos")}},
								[]any{alSym("hsrc"), alSym("ptr"), []any{alSym("ptr+"), alSym("hp"), alSym("hpos")}},
								[]any{alSym("hi"), alSym("i64"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("hi"), alSym("hrem")},
								[]any{
									alSym("store"),
									alSym("i8"),
									alSym("mblk"),
									alSym("hi"),
									[]any{alSym("load"), alSym("i8"), alSym("hsrc"), alSym("hi")},
								},
								[]any{alSym("set!"), alSym("hi"), []any{alSym("+"), alSym("hi"), 1}},
							},
							[]any{alSym("set!"), alSym("fill"), alSym("hrem")},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("fill"), 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("need"), alSym("i64"), []any{alSym("-"), 64, alSym("fill")}}},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("mlen"), alSym("need")},
									[]any{
										alSym("let"),
										[]any{
											[]any{alSym("k"), alSym("i64"), 0},
											[]any{alSym("dst"), alSym("ptr"), []any{alSym("ptr+"), alSym("mblk"), alSym("fill")}},
										},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("k"), alSym("need")},
											[]any{
												alSym("store"),
												alSym("i8"),
												alSym("dst"),
												alSym("k"),
												[]any{alSym("load"), alSym("i8"), alSym("mp"), alSym("k")},
											},
											[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("shani"), 0},
											[]any{
												alSym("call-void"),
												"rt_sha256_blocks_shani",
												alSym("scratch"),
												[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 32},
												1,
											},
											[]any{
												alSym("call-void"),
												"rt_w1d_sha256_blocks_scalar",
												alSym("scratch"),
												[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 32},
												1,
											},
										},
										[]any{alSym("set!"), alSym("fill"), 0},
										[]any{alSym("set!"), alSym("mpos"), alSym("need")},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{alSym("k"), alSym("i64"), 0},
											[]any{alSym("dst"), alSym("ptr"), []any{alSym("ptr+"), alSym("mblk"), alSym("fill")}},
										},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("k"), alSym("mlen")},
											[]any{
												alSym("store"),
												alSym("i8"),
												alSym("dst"),
												alSym("k"),
												[]any{alSym("load"), alSym("i8"), alSym("mp"), alSym("k")},
											},
											[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
										},
										[]any{alSym("set!"), alSym("fill"), []any{alSym("+"), alSym("fill"), alSym("mlen")}},
										[]any{alSym("set!"), alSym("mpos"), alSym("mlen")},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), []any{alSym("-"), alSym("mlen"), alSym("mpos")}, 64},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("nb"),
										alSym("i64"),
										[]any{alSym("shr"), []any{alSym("-"), alSym("mlen"), alSym("mpos")}, 6},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("shani"), 0},
									[]any{
										alSym("call-void"),
										"rt_sha256_blocks_shani",
										alSym("scratch"),
										[]any{alSym("+"), alSym("mp_i64"), alSym("mpos")},
										alSym("nb"),
									},
									[]any{
										alSym("call-void"),
										"rt_w1d_sha256_blocks_scalar",
										alSym("scratch"),
										[]any{alSym("+"), alSym("mp_i64"), alSym("mpos")},
										alSym("nb"),
									},
								},
								[]any{
									alSym("set!"),
									alSym("mpos"),
									[]any{alSym("+"), alSym("mpos"), []any{alSym("shl"), alSym("nb"), 6}},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("mrem"), alSym("i64"), []any{alSym("-"), alSym("mlen"), alSym("mpos")}},
								[]any{alSym("msrc"), alSym("ptr"), []any{alSym("ptr+"), alSym("mp"), alSym("mpos")}},
								[]any{alSym("mi"), alSym("i64"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("mi"), alSym("mrem")},
								[]any{
									alSym("store"),
									alSym("i8"),
									alSym("mblk"),
									[]any{alSym("+"), alSym("fill"), alSym("mi")},
									[]any{alSym("load"), alSym("i8"), alSym("msrc"), alSym("mi")},
								},
								[]any{alSym("set!"), alSym("mi"), []any{alSym("+"), alSym("mi"), 1}},
							},
							[]any{alSym("set!"), alSym("fill"), []any{alSym("+"), alSym("fill"), alSym("mrem")}},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("mblk"),
							alSym("fill"),
							[]any{alSym("trunc"), alSym("i8"), 128},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("zi"), alSym("i64"), []any{alSym("+"), alSym("fill"), 1}}},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("fill"), 56},
								[]any{
									alSym("progn"),
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("zi"), 120},
										[]any{
											alSym("store"),
											alSym("i8"),
											alSym("mblk"),
											alSym("zi"),
											[]any{alSym("trunc"), alSym("i8"), 0},
										},
										[]any{alSym("set!"), alSym("zi"), []any{alSym("+"), alSym("zi"), 1}},
									},
									[]any{alSym("store"), alSym("i64"), alSym("mblk"), 120, alSym("tot_bits_be")},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("shani"), 0},
										[]any{
											alSym("call-void"),
											"rt_sha256_blocks_shani",
											alSym("scratch"),
											[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 32},
											2,
										},
										[]any{
											alSym("call-void"),
											"rt_w1d_sha256_blocks_scalar",
											alSym("scratch"),
											[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 32},
											2,
										},
									},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("zi"), 56},
										[]any{
											alSym("store"),
											alSym("i8"),
											alSym("mblk"),
											alSym("zi"),
											[]any{alSym("trunc"), alSym("i8"), 0},
										},
										[]any{alSym("set!"), alSym("zi"), []any{alSym("+"), alSym("zi"), 1}},
									},
									[]any{alSym("store"), alSym("i64"), alSym("mblk"), 56, alSym("tot_bits_be")},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("shani"), 0},
										[]any{
											alSym("call-void"),
											"rt_sha256_blocks_shani",
											alSym("scratch"),
											[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 32},
											1,
										},
										[]any{
											alSym("call-void"),
											"rt_w1d_sha256_blocks_scalar",
											alSym("scratch"),
											[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 32},
											1,
										},
									},
								},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("op"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("out_obj"), 16}},
						},
						[]any{alSym("wi"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<="), []any{alSym("+"), alSym("wi"), 4}, alSym("olen")},
						[]any{
							alSym("store"),
							alSym("i32"),
							alSym("op"),
							alSym("wi"),
							[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), alSym("wi")}},
						},
						[]any{alSym("set!"), alSym("wi"), []any{alSym("+"), alSym("wi"), 4}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("wi"), alSym("olen")},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i32"),
								alSym("mblk"),
								0,
								[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), alSym("wi")}},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("bi"), alSym("i64"), 0},
									[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("olen"), alSym("wi")}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("bi"), alSym("rem")},
									[]any{
										alSym("store"),
										alSym("i8"),
										alSym("op"),
										[]any{alSym("+"), alSym("wi"), alSym("bi")},
										[]any{alSym("load"), alSym("i8"), alSym("mblk"), alSym("bi")},
									},
									[]any{alSym("set!"), alSym("bi"), []any{alSym("+"), alSym("bi"), 1}},
								},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("base"), alSym("i64"), []any{alSym("ptr->i64"), alSym("scratch")}},
						[]any{alSym("zi"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("zi"), alSym("wipe_n")},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), alSym("zi")}},
							0,
							0,
						},
						[]any{alSym("set!"), alSym("zi"), []any{alSym("+"), alSym("zi"), 8}},
					},
				},
				[]any{alSym("fence")},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("out_obj"), 2}}},
			},
		},
	}
}

// Frameless tailcall entrypoint `bytes-sha256-from-midstate(st32, hdr, msg, prefix_bytes, out_len)` plus slow/error helpers.
// local
func xaAirRtW1dSha256FromMidBuiltin() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sha256_mid_bad_arg",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sha256_mid_bad_arg"}},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sha256_from_mid_slow",
			[]any{
				[]any{alSym("st32"), alSym("val")},
				[]any{alSym("hdr"), alSym("val")},
				[]any{alSym("msg"), alSym("val")},
				[]any{alSym("pfx_v"), alSym("val")},
				[]any{alSym("olen_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("pfx"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("pfx_v")}, 3},
					},
					[]any{
						alSym("olen"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("olen_v")}, 3},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("hl"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hdr")}, 2}},
									8,
								},
							},
							[]any{
								alSym("ml"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("msg")}, 2}},
									8,
								},
							},
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{
								alSym("+"),
								1,
								[]any{alSym("shr"), []any{alSym("+"), []any{alSym("+"), alSym("hl"), alSym("ml")}, 8}, 6},
							},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("olen")}},
						[]any{alSym("os"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("st32")}, 2}},
						[]any{alSym("oh"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hdr")}, 2}},
						[]any{alSym("om"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("msg")}, 2}},
						[]any{
							alSym("ml"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("om")}, 8},
						},
						[]any{alSym("oo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_sha256_from_mid_raw",
						[]any{alSym("+"), alSym("os"), 16},
						alSym("oh"),
						[]any{alSym("+"), alSym("om"), 16},
						alSym("ml"),
						alSym("pfx"),
						alSym("oo"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_sha256_from_midstate",
			[]any{
				[]any{alSym("st32"), alSym("val")},
				[]any{alSym("hdr"), alSym("val")},
				[]any{alSym("msg"), alSym("val")},
				[]any{alSym("pfx_v"), alSym("val")},
				[]any{alSym("olen_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("st32")}},
					[]any{alSym("wh"), alSym("i64"), []any{alSym("val->i64"), alSym("hdr")}},
					[]any{alSym("wm"), alSym("i64"), []any{alSym("val->i64"), alSym("msg")}},
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pfx_v")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("olen_v")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
						[]any{alSym("!="), []any{alSym("and"), alSym("wh"), 7}, 2},
						[]any{alSym("!="), []any{alSym("and"), alSym("wm"), 7}, 2},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wp"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("wo"), 7}, 0},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("os0"), alSym("i64"), []any{alSym("-"), alSym("ws"), 2}},
						[]any{alSym("oh0"), alSym("i64"), []any{alSym("-"), alSym("wh"), 2}},
						[]any{alSym("om0"), alSym("i64"), []any{alSym("-"), alSym("wm"), 2}},
						[]any{alSym("pfx"), alSym("i64"), []any{alSym("sar"), alSym("wp"), 3}},
						[]any{alSym("olen"), alSym("i64"), []any{alSym("sar"), alSym("wo"), 3}},
						[]any{
							alSym("hlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("oh0")}, 8},
						},
						[]any{
							alSym("mlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("om0")}, 8},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("os0")}, 8},
								32,
							},
							[]any{alSym("<"), alSym("pfx"), 0},
							[]any{alSym("!="), []any{alSym("and"), alSym("pfx"), 63}, 0},
							[]any{alSym(">"), alSym("pfx"), 72057594037927936},
							[]any{alSym("<"), alSym("olen"), 1},
							[]any{alSym(">"), alSym("olen"), 32},
							[]any{alSym(">"), []any{alSym("+"), alSym("hlen"), alSym("mlen")}, 536870912},
						},
						[]any{alSym("tailcall"), "rt_w1d_sha256_mid_bad_arg"},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("totb"),
								alSym("i64"),
								[]any{alSym("and"), []any{alSym("+"), alSym("olen"), 24}, -8},
							},
							[]any{alSym("hp0"), alSym("i64"), []any{alSym("hp-get")}},
							[]any{alSym("lim"), alSym("i64"), []any{alSym("hl-get")}},
							[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("hp0"), alSym("totb")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
								[]any{alSym("u<"), alSym("nxt"), alSym("hp0")},
								[]any{alSym("u>"), alSym("nxt"), alSym("lim")},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_sha256_from_mid_slow",
								alSym("st32"),
								alSym("hdr"),
								alSym("msg"),
								alSym("pfx_v"),
								alSym("olen_v"),
							},
						},
						[]any{alSym("hp-set"), alSym("nxt")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hp0")}}},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("op"),
								0,
								[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 16},
							},
							[]any{alSym("store"), alSym("i64"), alSym("op"), 8, alSym("olen")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("nxt")}, -8, 0},
							[]any{
								alSym("tailcall"),
								"rt_w1d_sha256_from_mid_raw",
								[]any{alSym("+"), alSym("os0"), 16},
								alSym("oh0"),
								[]any{alSym("+"), alSym("om0"), 16},
								alSym("mlen"),
								alSym("pfx"),
								alSym("hp0"),
							},
						},
					},
				},
			},
		},
	}
}

// Frameless tailcall entrypoint `bytes-sha256-slice(hdr, data, off, slen) -> str(32)` computing zero-copy
// SHA-256(hdr || data[off..off+slen)) via the shared SHA-NI / scalar streaming core.
// local
func xaAirRtW1dSha256SliceBuiltin() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sha256_slice_bad_arg",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sha256_slice_bad_arg"}},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sha256_slice_slow",
			[]any{
				[]any{alSym("hdr"), alSym("val")},
				[]any{alSym("data"), alSym("val")},
				[]any{alSym("off_v"), alSym("val")},
				[]any{alSym("slen_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("off"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("off_v")}, 3},
					},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("slen_v")}, 3},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("hl"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hdr")}, 2}},
									8,
								},
							},
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{
								alSym("+"),
								1,
								[]any{alSym("shr"), []any{alSym("+"), []any{alSym("+"), alSym("hl"), alSym("slen")}, 8}, 6},
							},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", 32}},
						[]any{alSym("oh"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hdr")}, 2}},
						[]any{alSym("od"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("data")}, 2}},
						[]any{alSym("oo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_sha256_from_mid_raw",
						[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_sha_h0"}},
						alSym("oh"),
						[]any{alSym("+"), []any{alSym("+"), alSym("od"), 16}, alSym("off")},
						alSym("slen"),
						0,
						alSym("oo"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_sha256_slice",
			[]any{
				[]any{alSym("hdr"), alSym("val")},
				[]any{alSym("data"), alSym("val")},
				[]any{alSym("off_v"), alSym("val")},
				[]any{alSym("slen_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wh"), alSym("i64"), []any{alSym("val->i64"), alSym("hdr")}},
					[]any{alSym("wd"), alSym("i64"), []any{alSym("val->i64"), alSym("data")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("off_v")}},
					[]any{alSym("wl"), alSym("i64"), []any{alSym("val->i64"), alSym("slen_v")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wh"), 7}, 2},
						[]any{alSym("!="), []any{alSym("and"), alSym("wd"), 7}, 2},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wo"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("wl"), 7}, 0},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("oh0"), alSym("i64"), []any{alSym("-"), alSym("wh"), 2}},
						[]any{alSym("od0"), alSym("i64"), []any{alSym("-"), alSym("wd"), 2}},
						[]any{alSym("off"), alSym("i64"), []any{alSym("sar"), alSym("wo"), 3}},
						[]any{alSym("slen"), alSym("i64"), []any{alSym("sar"), alSym("wl"), 3}},
						[]any{
							alSym("hlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("oh0")}, 8},
						},
						[]any{
							alSym("dlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("od0")}, 8},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("off"), 0},
							[]any{alSym("<"), alSym("slen"), 0},
							[]any{alSym(">"), alSym("off"), alSym("dlen")},
							[]any{alSym(">"), alSym("slen"), []any{alSym("-"), alSym("dlen"), alSym("off")}},
							[]any{alSym(">"), []any{alSym("+"), alSym("hlen"), alSym("slen")}, 536870912},
						},
						[]any{alSym("tailcall"), "rt_w1d_sha256_slice_bad_arg"},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("hp0"), alSym("i64"), []any{alSym("hp-get")}},
							[]any{alSym("lim"), alSym("i64"), []any{alSym("hl-get")}},
							[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("hp0"), 56}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
								[]any{alSym("u<"), alSym("nxt"), alSym("hp0")},
								[]any{alSym("u>"), alSym("nxt"), alSym("lim")},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_sha256_slice_slow",
								alSym("hdr"),
								alSym("data"),
								alSym("off_v"),
								alSym("slen_v"),
							},
						},
						[]any{alSym("hp-set"), alSym("nxt")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hp0")}}},
							[]any{alSym("store"), alSym("i64"), alSym("op"), 0, 14352},
							[]any{alSym("store"), alSym("i64"), alSym("op"), 8, 32},
							[]any{alSym("store"), alSym("i64"), alSym("op"), 48, 0},
							[]any{
								alSym("tailcall"),
								"rt_w1d_sha256_from_mid_raw",
								[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_sha_h0"}},
								alSym("oh0"),
								[]any{alSym("+"), []any{alSym("+"), alSym("od0"), 16}, alSym("off")},
								alSym("slen"),
								0,
								alSym("hp0"),
							},
						},
					},
				},
			},
		},
	}
}

// Sharded MADV_DONTDUMP cache acquisition and rollback helpers for QUIC v1 packet protection SecretSlots.
// Bundle layout in SecretSlot `h`: `aead_key(16/32) || iv(12) || hp_key(16/32)` (44 B suite 1, 76 B suites 2..3).
// local
func xaAirRtW1dSslotQuicCache() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_gcm_abort",
			[]any{[]any{alSym("ep"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("=="), alSym("ep"), 0}, []any{alSym("ret")}},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("e"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ep")}}},
				[]any{alSym("call-void"), "rt_w1d_sslot_ent_lock", alSym("e")},
				[]any{alSym("store-rel"), alSym("i64"), alSym("e"), 0, 0},
				[]any{alSym("store-rel"), alSym("i64"), alSym("e"), 16, 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("u"),
							alSym("i64"),
							[]any{alSym("-"), []any{alSym("load"), alSym("i64"), alSym("e"), 32}, 1},
						},
					},
					[]any{alSym("store"), alSym("i64"), alSym("e"), 32, alSym("u")},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("u"), 0},
						[]any{alSym("call-void"), "rt_w1d_sslot_ent_zero", alSym("e")},
					},
				},
				[]any{alSym("call-void"), "rt_w1d_sslot_ent_unlock", alSym("e")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_quic_acquire",
			[]any{
				[]any{alSym("h"), alSym("i64")},
				[]any{alSym("suite"), alSym("i64")},
				[]any{alSym("fl"), alSym("i64")},
				[]any{alSym("rawbuf"), alSym("ptr")},
				[]any{alSym("info"), alSym("ptr")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("store"), alSym("i64"), alSym("info"), 0, 0},
			[]any{alSym("store"), alSym("i64"), alSym("info"), 8, 0},
			[]any{alSym("store"), alSym("i64"), alSym("info"), 16, 0},
			[]any{alSym("if"), []any{alSym("<="), alSym("h"), 0}, []any{alSym("ret"), -1}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("kl"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), alSym("suite"), 1}, 16, 32},
					},
					[]any{
						alSym("want"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("+"), alSym("kl"), 12}, alSym("kl")},
					},
					[]any{alSym("calg"), alSym("i64"), []any{alSym("+"), 30, alSym("suite")}},
					[]any{alSym("idx"), alSym("i64"), []any{alSym("and"), alSym("h"), 4095}},
					[]any{alSym("gen"), alSym("i64"), []any{alSym("shr"), alSym("h"), 12}},
					[]any{
						alSym("hdr"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("call"), "rt_w1d_sslot_hdr"}},
					},
					[]any{alSym("tbl"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("hdr"), 8}},
					[]any{alSym("hasc"), alSym("i64"), 0},
					[]any{alSym("x64p"), alSym("i64"), 0},
				},
				[]any{
					alSym("impl"),
					[]any{
						alSym("x86-64"),
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("hasc"), 1},
							[]any{alSym("set!"), alSym("x64p"), 1},
						},
					},
					[]any{alSym("aarch64"), []any{alSym("set!"), alSym("hasc"), 1}},
					[]any{alSym("portable"), []any{alSym("set!"), alSym("hasc"), 0}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<="), alSym("gen"), 0}, []any{alSym("=="), alSym("tbl"), 0}},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("sp"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tbl"), []any{alSym("shl"), alSym("idx"), 7}}},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("or"), []any{alSym("=="), alSym("suite"), 1}, []any{alSym("=="), alSym("suite"), 2}},
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("hasc"), 0},
								[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 2}, 0},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("c0"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("hdr"), 32}},
								[]any{
									alSym("ctbl"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("c0"), 0},
										alSym("c0"),
										[]any{alSym("call"), "rt_w1d_sslot_gcm_table"},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("ctbl"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("sh"), alSym("i64"), 0},
										[]any{alSym("st_p"), alSym("i64"), 1},
										[]any{alSym("k"), alSym("i64"), 0},
									},
									[]any{
										alSym("impl"),
										[]any{alSym("wasm32"), []any{alSym("progn")}},
										[]any{
											alSym("portable"),
											[]any{
												alSym("let"),
												[]any{[]any{alSym("b"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
												[]any{
													alSym("set!"),
													alSym("sh"),
													[]any{
														alSym("and"),
														[]any{alSym("+"), []any{alSym("shr"), alSym("b"), 14}, []any{alSym("shr"), alSym("b"), 18}},
														15,
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("!="),
													[]any{
														alSym("load"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_multicore_active"}},
														0,
													},
													0,
												},
												[]any{alSym("set!"), alSym("st_p"), 0},
											},
										},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("sbase"),
												alSym("i64"),
												[]any{alSym("+"), alSym("ctbl"), []any{alSym("shl"), alSym("sh"), 15}},
											},
										},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("k"), 4},
											[]any{
												alSym("let*"),
												[]any{
													[]any{
														alSym("ep"),
														alSym("i64"),
														[]any{
															alSym("+"),
															alSym("sbase"),
															[]any{
																alSym("shl"),
																[]any{
																	alSym("and"),
																	[]any{alSym("+"), []any{alSym("+"), alSym("h"), alSym("calg")}, alSym("k")},
																	15,
																},
																11,
															},
														},
													},
													[]any{alSym("e"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ep")}},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("and"),
														[]any{alSym("=="), []any{alSym("load-acq"), alSym("i64"), alSym("e"), 0}, alSym("h")},
														[]any{
															alSym("and"),
															[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("e"), 8}, alSym("calg")},
															[]any{
																alSym("and"),
																[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("e"), 24}, alSym("fl")},
																[]any{alSym("=="), []any{alSym("load-acq"), alSym("i64"), alSym("e"), 16}, 2},
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym("!="), alSym("st_p"), 0},
														[]any{
															alSym("if"),
															[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}, alSym("gen")},
															[]any{
																alSym("progn"),
																[]any{alSym("store"), alSym("i64"), alSym("info"), 0, alSym("ep")},
																[]any{alSym("store"), alSym("i64"), alSym("info"), 8, 2},
																[]any{alSym("ret"), 1},
															},
															[]any{alSym("ret"), -1},
														},
														[]any{
															alSym("progn"),
															[]any{alSym("call-void"), "rt_w1d_sslot_ent_lock", alSym("e")},
															[]any{
																alSym("if"),
																[]any{
																	alSym("and"),
																	[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("e"), 0}, alSym("h")},
																	[]any{
																		alSym("and"),
																		[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("e"), 8}, alSym("calg")},
																		[]any{
																			alSym("and"),
																			[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("e"), 24}, alSym("fl")},
																			[]any{alSym("=="), []any{alSym("load-acq"), alSym("i64"), alSym("e"), 16}, 2},
																		},
																	},
																},
																[]any{
																	alSym("if"),
																	[]any{alSym("=="), []any{alSym("load-acq"), alSym("i64"), alSym("sp"), 0}, alSym("gen")},
																	[]any{
																		alSym("progn"),
																		[]any{
																			alSym("store"),
																			alSym("i64"),
																			alSym("e"),
																			32,
																			[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("e"), 32}, 1},
																		},
																		[]any{alSym("call-void"), "rt_w1d_sslot_ent_unlock", alSym("e")},
																		[]any{alSym("store"), alSym("i64"), alSym("info"), 0, alSym("ep")},
																		[]any{alSym("store"), alSym("i64"), alSym("info"), 8, 2},
																		[]any{alSym("ret"), 1},
																	},
																	[]any{
																		alSym("progn"),
																		[]any{alSym("call-void"), "rt_w1d_sslot_ent_unlock", alSym("e")},
																		[]any{alSym("ret"), -1},
																	},
																},
															},
															[]any{alSym("call-void"), "rt_w1d_sslot_ent_unlock", alSym("e")},
														},
													},
												},
											},
											[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("call"), "rt_w1d_sslot_meta_len", alSym("h")}, alSym("want")},
											[]any{alSym("ret"), -1},
										},
										[]any{alSym("call-void"), "rt_w1d_sslot_mark_shard", alSym("sh")},
										[]any{alSym("set!"), alSym("k"), 0},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("k"), 4},
											[]any{
												alSym("let*"),
												[]any{
													[]any{
														alSym("ep"),
														alSym("i64"),
														[]any{
															alSym("+"),
															alSym("sbase"),
															[]any{
																alSym("shl"),
																[]any{
																	alSym("and"),
																	[]any{alSym("+"), []any{alSym("+"), alSym("h"), alSym("calg")}, alSym("k")},
																	15,
																},
																11,
															},
														},
													},
													[]any{alSym("e"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ep")}},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), []any{alSym("load-acq"), alSym("i64"), alSym("e"), 32}, 0},
													[]any{
														alSym("progn"),
														[]any{alSym("call-void"), "rt_w1d_sslot_ent_lock", alSym("e")},
														[]any{
															alSym("if"),
															[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("e"), 32}, 0},
															[]any{
																alSym("let"),
																[]any{
																	[]any{
																		alSym("got"),
																		alSym("i64"),
																		[]any{alSym("call"), "rt_w1d_sslot_read", alSym("h"), alSym("rawbuf")},
																	},
																},
																[]any{
																	alSym("if"),
																	[]any{
																		alSym("and"),
																		[]any{alSym("=="), alSym("got"), alSym("want")},
																		[]any{alSym("=="), []any{alSym("load-acq"), alSym("i64"), alSym("sp"), 0}, alSym("gen")},
																	},
																	[]any{
																		alSym("progn"),
																		[]any{
																			alSym("if"),
																			[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("e"), 16}, 0},
																			[]any{alSym("call-void"), "rt_w1d_sslot_ent_zero", alSym("e")},
																		},
																		[]any{alSym("store"), alSym("i64"), alSym("e"), 8, alSym("calg")},
																		[]any{alSym("store"), alSym("i64"), alSym("e"), 24, alSym("fl")},
																		[]any{alSym("store"), alSym("i64"), alSym("e"), 32, 1},
																		[]any{
																			alSym("memcpy"),
																			[]any{alSym("ptr+"), alSym("e"), 40},
																			[]any{alSym("ptr+"), alSym("rawbuf"), alSym("kl")},
																			12,
																		},
																		[]any{
																			alSym("if"),
																			[]any{alSym("or"), []any{alSym("=="), alSym("suite"), 2}, []any{alSym("=="), alSym("x64p"), 0}},
																			[]any{
																				alSym("memcpy"),
																				[]any{alSym("ptr+"), alSym("e"), 1600},
																				[]any{alSym("ptr+"), alSym("rawbuf"), []any{alSym("+"), alSym("kl"), 12}},
																				alSym("kl"),
																			},
																		},
																		[]any{alSym("store-rel"), alSym("i64"), alSym("e"), 16, 1},
																		[]any{alSym("store-rel"), alSym("i64"), alSym("e"), 0, alSym("h")},
																		[]any{alSym("call-void"), "rt_w1d_sslot_ent_unlock", alSym("e")},
																		[]any{alSym("store"), alSym("i64"), alSym("info"), 0, alSym("ep")},
																		[]any{alSym("store"), alSym("i64"), alSym("info"), 8, 1},
																		[]any{
																			alSym("store"),
																			alSym("i64"),
																			alSym("info"),
																			16,
																			[]any{alSym("ptr->i64"), alSym("rawbuf")},
																		},
																		[]any{alSym("ret"), 1},
																	},
																	[]any{
																		alSym("progn"),
																		[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("rawbuf"), 96},
																		[]any{alSym("call-void"), "rt_w1d_sslot_ent_unlock", alSym("e")},
																		[]any{alSym("ret"), -1},
																	},
																},
															},
														},
														[]any{alSym("call-void"), "rt_w1d_sslot_ent_unlock", alSym("e")},
													},
												},
											},
											[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
										},
									},
								},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("bp"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w1d_sslot_borrow", alSym("h"), alSym("want"), alSym("rawbuf")},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("bp"), 0}, []any{alSym("ret"), -1}},
						[]any{alSym("store"), alSym("i64"), alSym("info"), 16, alSym("bp")},
						[]any{alSym("ret"), 1},
					},
				},
			},
		},
	}
}

// RFC 9001 Section 5 header protection (AES-128/256-ECB & ChaCha20), AEAD slow dispatch, and RFC 9000 App A.3 PN.
// local
func xaAirRtW1dSslotQuicOps() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_quic_decode_pn",
			[]any{
				[]any{alSym("largest"), alSym("i64")},
				[]any{alSym("trunc_pn"), alSym("i64")},
				[]any{alSym("pn_len"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("exp_pn"), alSym("i64"), []any{alSym("+"), alSym("largest"), 1}},
					[]any{
						alSym("pn_win"),
						alSym("i64"),
						[]any{alSym("shl"), 1, []any{alSym("shl"), alSym("pn_len"), 3}},
					},
					[]any{alSym("pn_hwin"), alSym("i64"), []any{alSym("shr"), alSym("pn_win"), 1}},
					[]any{alSym("pn_mask"), alSym("i64"), []any{alSym("-"), alSym("pn_win"), 1}},
					[]any{alSym("lim"), alSym("i64"), []any{alSym("shl"), 1, 62}},
					[]any{
						alSym("cand"),
						alSym("i64"),
						[]any{
							alSym("or"),
							[]any{alSym("and"), alSym("exp_pn"), []any{alSym("xor"), alSym("pn_mask"), -1}},
							[]any{alSym("and"), alSym("trunc_pn"), alSym("pn_mask")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("<="), alSym("cand"), []any{alSym("-"), alSym("exp_pn"), alSym("pn_hwin")}},
						[]any{alSym("<"), alSym("cand"), []any{alSym("-"), alSym("lim"), alSym("pn_win")}},
					},
					[]any{alSym("ret"), []any{alSym("+"), alSym("cand"), alSym("pn_win")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("cand"), []any{alSym("+"), alSym("exp_pn"), alSym("pn_hwin")}},
						[]any{alSym(">="), alSym("cand"), alSym("pn_win")},
					},
					[]any{alSym("ret"), []any{alSym("-"), alSym("cand"), alSym("pn_win")}},
				},
				[]any{alSym("ret"), alSym("cand")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_quic_hp",
			[]any{
				[]any{alSym("suite"), alSym("i64")},
				[]any{alSym("fl"), alSym("i64")},
				[]any{alSym("hpp"), alSym("i64")},
				[]any{alSym("cep"), alSym("i64")},
				[]any{alSym("cmode"), alSym("i64")},
				[]any{alSym("samplep"), alSym("i64")},
				[]any{alSym("maskp"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("suite"), 1},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("c5"), alSym("i64"), 0}},
					[]any{
						alSym("impl"),
						[]any{alSym("x86-64"), []any{alSym("set!"), alSym("c5"), 1}},
						[]any{alSym("portable"), []any{alSym("set!"), alSym("c5"), 0}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 2}, 0},
							[]any{alSym("!="), alSym("c5"), 0},
							[]any{alSym("!="), alSym("cep"), 0},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("ctx"), alSym("ptr"), []any{alSym("alloca"), 40}}},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 0, alSym("hpp")},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 8, alSym("samplep")},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 16, alSym("maskp")},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 24, []any{alSym("+"), alSym("cep"), 1536}},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 32, alSym("cmode")},
							[]any{alSym("call"), "rt_aead_aes128_ecb_hw", []any{alSym("ptr->i64"), alSym("ctx")}},
							[]any{alSym("ret")},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("kp_use"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym("!="), alSym("cep"), 0}, []any{alSym("=="), alSym("cmode"), 2}},
									[]any{alSym("+"), alSym("cep"), 1600},
									alSym("hpp"),
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 2}, 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("ctx"), alSym("ptr"), []any{alSym("alloca"), 40}}},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 0, alSym("kp_use")},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 8, alSym("samplep")},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 16, alSym("maskp")},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 24, 0},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 32, 0},
								[]any{alSym("call"), "rt_aead_aes128_ecb_hw", []any{alSym("ptr->i64"), alSym("ctx")}},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("call-void"),
									"rt_w1d_aes_ecb_enc_sw_run",
									alSym("kp_use"),
									10,
									alSym("samplep"),
									alSym("maskp"),
								},
								[]any{alSym("call-void"), "rt_w1d_aes_scrub_stack"},
							},
						},
					},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("suite"), 2},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("kp_use"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("and"), []any{alSym("!="), alSym("cep"), 0}, []any{alSym("=="), alSym("cmode"), 2}},
								[]any{alSym("+"), alSym("cep"), 1600},
								alSym("hpp"),
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 2}, 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("ctx"), alSym("ptr"), []any{alSym("alloca"), 40}}},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 0, alSym("kp_use")},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 8, alSym("samplep")},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 16, alSym("maskp")},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 24, 14},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 32, 0},
							[]any{alSym("call"), "rt_aead_aes_ecb_hw", []any{alSym("ptr->i64"), alSym("ctx")}},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("call-void"),
								"rt_w1d_aes_ecb_enc_sw_run",
								alSym("kp_use"),
								14,
								alSym("samplep"),
								alSym("maskp"),
							},
							[]any{alSym("call-void"), "rt_w1d_aes_scrub_stack"},
						},
					},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("ctr"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("samplep")}, 0},
						},
					},
					[]any{alSym("blk"), alSym("ptr"), []any{alSym("alloca"), 64}},
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_chacha20_block_sw",
					alSym("hpp"),
					[]any{alSym("+"), alSym("samplep"), 4},
					alSym("ctr"),
					alSym("blk"),
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("maskp")},
					0,
					[]any{alSym("load"), alSym("i64"), alSym("blk"), 0},
				},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("blk"), 64},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_quic_aead",
			[]any{
				[]any{alSym("suite"), alSym("i64")},
				[]any{alSym("fl"), alSym("i64")},
				[]any{alSym("kp"), alSym("i64")},
				[]any{alSym("cep"), alSym("i64")},
				[]any{alSym("cmode"), alSym("i64")},
				[]any{alSym("np"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("alen"), alSym("i64")},
				[]any{alSym("ip"), alSym("i64")},
				[]any{alSym("plen"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
				[]any{alSym("tagp"), alSym("i64")},
				[]any{alSym("isdec"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("=="), alSym("suite"), 1}, []any{alSym("=="), alSym("suite"), 2}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ctx"), alSym("ptr"), []any{alSym("alloca"), 112}}},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 0, alSym("kp")},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 8, alSym("np")},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 16, alSym("ap")},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 24, alSym("alen")},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 32, alSym("ip")},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 40, alSym("plen")},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 48, alSym("op")},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 56, alSym("tagp")},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 64, alSym("isdec")},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 72, alSym("fl")},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 80, 12},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 88, alSym("cep")},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 96, alSym("cmode")},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 104, 0},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 2}, 0},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("suite"), 1},
							[]any{
								alSym("ret"),
								[]any{alSym("call"), "rt_aead_aes128_gcm_hw", []any{alSym("ptr->i64"), alSym("ctx")}},
							},
							[]any{
								alSym("ret"),
								[]any{alSym("call"), "rt_aead_aes256_gcm_hw", []any{alSym("ptr->i64"), alSym("ctx")}},
							},
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("call"),
								"rt_w1d_aes_gcm_sw",
								alSym("ctx"),
								[]any{alSym("if"), []any{alSym("=="), alSym("suite"), 1}, 10, 14},
							},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 68}, 0},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ctx"), alSym("ptr"), []any{alSym("alloca"), 88}}},
					[]any{
						alSym("call-void"),
						"rt_w1d_cc_ctx_init",
						alSym("ctx"),
						alSym("kp"),
						alSym("np"),
						alSym("ap"),
						alSym("alen"),
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("call"),
							"rt_w1d_cc_aead_hw",
							alSym("ctx"),
							alSym("ip"),
							alSym("plen"),
							alSym("op"),
							alSym("isdec"),
						},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("otk"), alSym("ptr"), []any{alSym("alloca"), 64}},
					[]any{alSym("ok"), alSym("i64"), 0},
				},
				[]any{alSym("call-void"), "rt_w1d_chacha20_block_sw", alSym("kp"), alSym("np"), 0, alSym("otk")},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("isdec"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("plen"), 0},
							[]any{
								alSym("call-void"),
								"rt_w1d_chacha20_xor_sw",
								alSym("kp"),
								alSym("np"),
								1,
								alSym("ip"),
								alSym("plen"),
								alSym("op"),
							},
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_poly1305_aead",
							alSym("otk"),
							alSym("ap"),
							alSym("alen"),
							alSym("op"),
							alSym("plen"),
							alSym("tagp"),
						},
						[]any{alSym("set!"), alSym("ok"), 1},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("tag"), alSym("ptr"), []any{alSym("alloca"), 16}}},
						[]any{
							alSym("call-void"),
							"rt_w1d_poly1305_aead",
							alSym("otk"),
							alSym("ap"),
							alSym("alen"),
							alSym("ip"),
							alSym("plen"),
							[]any{alSym("ptr->i64"), alSym("tag")},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("call"),
									"rt_w1d_aead_tag_eq",
									[]any{alSym("ptr->i64"), alSym("tag")},
									alSym("tagp"),
								},
								1,
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("plen"), 0},
									[]any{
										alSym("call-void"),
										"rt_w1d_chacha20_xor_sw",
										alSym("kp"),
										alSym("np"),
										1,
										alSym("ip"),
										alSym("plen"),
										alSym("op"),
									},
								},
								[]any{alSym("set!"), alSym("ok"), 1},
							},
						},
						[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("tag"), 16},
					},
				},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("otk"), 64},
				[]any{alSym("ret"), alSym("ok")},
			},
		},
	}
}

// Raw-pointer QUIC v1 packet seal executor (`rt_w1d_sslot_quic_seal_exec`).
// local
func xaAirRtW1dSslotQuicSealExec() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_quic_seal_exec",
			[]any{
				[]any{alSym("suite"), alSym("i64")},
				[]any{alSym("h"), alSym("i64")},
				[]any{alSym("pn"), alSym("i64")},
				[]any{alSym("pn_off"), alSym("i64")},
				[]any{alSym("pn_len"), alSym("i64")},
				[]any{alSym("ip"), alSym("i64")},
				[]any{alSym("pt_len"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noinline")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1d_aead_hw_flags"}},
					[]any{alSym("rawbuf"), alSym("ptr"), []any{alSym("alloca"), 96}},
					[]any{alSym("info"), alSym("ptr"), []any{alSym("alloca"), 24}},
					[]any{
						alSym("acq"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_w1d_sslot_quic_acquire",
							alSym("h"),
							alSym("suite"),
							alSym("fl"),
							alSym("rawbuf"),
							alSym("info"),
						},
					},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("acq"), 0}, []any{alSym("ret"), -1}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("cep"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("info"), 0}},
						[]any{alSym("cmode"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("info"), 8}},
						[]any{alSym("basep"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("info"), 16}},
						[]any{
							alSym("kl"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("=="), alSym("suite"), 1}, 16, 32},
						},
						[]any{
							alSym("kp"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("=="), alSym("cmode"), 2}, 0, alSym("basep")},
						},
						[]any{
							alSym("ivp"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("cmode"), 2},
								[]any{alSym("+"), alSym("cep"), 40},
								[]any{alSym("+"), alSym("basep"), alSym("kl")},
							},
						},
						[]any{
							alSym("hpp"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("cmode"), 2},
								[]any{alSym("+"), alSym("cep"), 1600},
								[]any{alSym("+"), alSym("basep"), []any{alSym("+"), alSym("kl"), 12}},
							},
						},
						[]any{alSym("hdr_len"), alSym("i64"), []any{alSym("+"), alSym("pn_off"), alSym("pn_len")}},
						[]any{alSym("optr"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("op")}},
						[]any{alSym("iv"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ivp")}},
						[]any{
							alSym("b0"),
							alSym("i64"),
							[]any{
								alSym("or"),
								[]any{
									alSym("and"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("optr"), 0}},
									252,
								},
								[]any{alSym("-"), alSym("pn_len"), 1},
							},
						},
						[]any{alSym("nonce"), alSym("ptr"), []any{alSym("alloca"), 16}},
						[]any{alSym("mask"), alSym("ptr"), []any{alSym("alloca"), 16}},
						[]any{alSym("ok"), alSym("i64"), 0},
						[]any{alSym("mc"), alSym("i64"), 0},
					},
					[]any{
						alSym("store"),
						alSym("i8"),
						alSym("optr"),
						0,
						[]any{alSym("trunc"), alSym("i8"), alSym("b0")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("pn_len"), 4},
						[]any{
							alSym("store"),
							alSym("i32"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("op"), alSym("pn_off")}},
							0,
							[]any{alSym("bswap32"), []any{alSym("trunc"), alSym("i32"), alSym("pn")}},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("j"), alSym("i64"), 0}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("j"), alSym("pn_len")},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{
										alSym("i64->ptr"),
										[]any{alSym("+"), alSym("op"), []any{alSym("+"), alSym("pn_off"), alSym("j")}},
									},
									0,
									[]any{
										alSym("trunc"),
										alSym("i8"),
										[]any{
											alSym("and"),
											[]any{
												alSym("shr"),
												alSym("pn"),
												[]any{alSym("shl"), []any{alSym("-"), []any{alSym("-"), alSym("pn_len"), 1}, alSym("j")}, 3},
											},
											255,
										},
									},
								},
								[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("nonce"),
						0,
						[]any{alSym("load"), alSym("i32"), alSym("iv"), 0},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("nonce"),
						4,
						[]any{
							alSym("trunc"),
							alSym("i32"),
							[]any{
								alSym("xor"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("iv"), 4}},
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("bswap32"),
										[]any{alSym("trunc"), alSym("i32"), []any{alSym("shr"), alSym("pn"), 32}},
									},
								},
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("nonce"),
						8,
						[]any{
							alSym("trunc"),
							alSym("i32"),
							[]any{
								alSym("xor"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("iv"), 8}},
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("bswap32"), []any{alSym("trunc"), alSym("i32"), alSym("pn")}},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("or"), []any{alSym("=="), alSym("suite"), 1}, []any{alSym("=="), alSym("suite"), 2}},
							[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 2}, 0},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("ctx"), alSym("ptr"), []any{alSym("alloca"), 112}}},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 0, alSym("kp")},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 8, []any{alSym("ptr->i64"), alSym("nonce")}},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 16, alSym("op")},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 24, alSym("hdr_len")},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 32, alSym("ip")},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 40, alSym("pt_len")},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("ctx"),
								48,
								[]any{alSym("+"), alSym("op"), alSym("hdr_len")},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("ctx"),
								56,
								[]any{alSym("+"), alSym("op"), []any{alSym("+"), alSym("hdr_len"), alSym("pt_len")}},
							},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 64, 0},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 72, alSym("fl")},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 80, 12},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 88, alSym("cep")},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 96, alSym("cmode")},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 104, 0},
							[]any{
								alSym("set!"),
								alSym("ok"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("suite"), 1},
									[]any{alSym("call"), "rt_aead_aes128_gcm_hw", []any{alSym("ptr->i64"), alSym("ctx")}},
									[]any{alSym("call"), "rt_aead_aes256_gcm_hw", []any{alSym("ptr->i64"), alSym("ctx")}},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("ok"),
							[]any{
								alSym("call"),
								"rt_w1d_sslot_quic_aead",
								alSym("suite"),
								alSym("fl"),
								alSym("kp"),
								alSym("cep"),
								alSym("cmode"),
								[]any{alSym("ptr->i64"), alSym("nonce")},
								alSym("op"),
								alSym("hdr_len"),
								alSym("ip"),
								alSym("pt_len"),
								[]any{alSym("+"), alSym("op"), alSym("hdr_len")},
								[]any{alSym("+"), alSym("op"), []any{alSym("+"), alSym("hdr_len"), alSym("pt_len")}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("ok"), 1},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("b0_mask"),
									alSym("i64"),
									[]any{alSym("-"), 31, []any{alSym("and"), []any{alSym("shr"), alSym("b0"), 3}, 16}},
								},
								[]any{alSym("c5"), alSym("i64"), 0},
							},
							[]any{
								alSym("impl"),
								[]any{alSym("x86-64"), []any{alSym("set!"), alSym("c5"), 1}},
								[]any{alSym("portable"), []any{alSym("set!"), alSym("c5"), 0}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("suite"), 1},
									[]any{
										alSym("and"),
										[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 2}, 0},
										[]any{alSym("and"), []any{alSym("!="), alSym("c5"), 0}, []any{alSym("!="), alSym("cep"), 0}},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("ectx"), alSym("ptr"), []any{alSym("alloca"), 40}}},
									[]any{alSym("store"), alSym("i64"), alSym("ectx"), 0, alSym("hpp")},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("ectx"),
										8,
										[]any{alSym("+"), alSym("op"), []any{alSym("+"), alSym("pn_off"), 4}},
									},
									[]any{alSym("store"), alSym("i64"), alSym("ectx"), 16, []any{alSym("ptr->i64"), alSym("mask")}},
									[]any{alSym("store"), alSym("i64"), alSym("ectx"), 24, []any{alSym("+"), alSym("cep"), 1536}},
									[]any{alSym("store"), alSym("i64"), alSym("ectx"), 32, alSym("cmode")},
									[]any{alSym("call"), "rt_aead_aes128_ecb_hw", []any{alSym("ptr->i64"), alSym("ectx")}},
								},
								[]any{
									alSym("call-void"),
									"rt_w1d_sslot_quic_hp",
									alSym("suite"),
									alSym("fl"),
									alSym("hpp"),
									alSym("cep"),
									alSym("cmode"),
									[]any{alSym("+"), alSym("op"), []any{alSym("+"), alSym("pn_off"), 4}},
									[]any{alSym("ptr->i64"), alSym("mask")},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("optr"),
								0,
								[]any{
									alSym("trunc"),
									alSym("i8"),
									[]any{
										alSym("xor"),
										alSym("b0"),
										[]any{
											alSym("and"),
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("mask"), 0}},
											alSym("b0_mask"),
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("pn_len"), 4},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("pptr"),
											alSym("ptr"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("op"), alSym("pn_off")}},
										},
									},
									[]any{
										alSym("store"),
										alSym("i32"),
										alSym("pptr"),
										0,
										[]any{
											alSym("trunc"),
											alSym("i32"),
											[]any{
												alSym("xor"),
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("pptr"), 0}},
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("mask"), 1}},
											},
										},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("j"), alSym("i64"), 0}},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("j"), alSym("pn_len")},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("pptr"),
													alSym("ptr"),
													[]any{
														alSym("i64->ptr"),
														[]any{alSym("+"), alSym("op"), []any{alSym("+"), alSym("pn_off"), alSym("j")}},
													},
												},
												[]any{
													alSym("cur"),
													alSym("i64"),
													[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("pptr"), 0}},
												},
											},
											[]any{
												alSym("store"),
												alSym("i8"),
												alSym("pptr"),
												0,
												[]any{
													alSym("trunc"),
													alSym("i8"),
													[]any{
														alSym("xor"),
														alSym("cur"),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i8"), alSym("mask"), []any{alSym("+"), 1, alSym("j")}},
														},
													},
												},
											},
										},
										[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
									},
								},
							},
						},
					},
					[]any{
						alSym("impl"),
						[]any{alSym("wasm32"), []any{alSym("progn")}},
						[]any{
							alSym("portable"),
							[]any{
								alSym("set!"),
								alSym("mc"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_multicore_active"}},
									0,
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("cep"), 0},
							[]any{alSym("or"), []any{alSym("!="), alSym("cmode"), 2}, []any{alSym("!="), alSym("mc"), 0}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("=="), alSym("cmode"), 1}, []any{alSym("!="), alSym("ok"), 1}},
							[]any{alSym("call-void"), "rt_w1d_sslot_gcm_abort", alSym("cep")},
							[]any{alSym("call-void"), "rt_w1d_sslot_gcm_release", alSym("cep"), alSym("cmode")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("basep"), []any{alSym("ptr->i64"), alSym("rawbuf")}},
						[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("rawbuf"), 96},
					},
					[]any{alSym("store-rel"), alSym("i64"), alSym("nonce"), 0, 0},
					[]any{alSym("store-rel"), alSym("i64"), alSym("nonce"), 8, 0},
					[]any{alSym("store-rel"), alSym("i64"), alSym("mask"), 0, 0},
					[]any{alSym("store-rel"), alSym("i64"), alSym("mask"), 8, 0},
					[]any{alSym("ret"), alSym("ok")},
				},
			},
		},
	}
}

// Zero-allocation QUIC v1 packet seal builtin entrypoints (`secret-slot-quic-1rtt-seal-into`).
// local
func xaAirRtW1dSslotQuicSealInto() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_quic_seal_into",
			[]any{
				[]any{alSym("affine"), alSym("i64")},
				[]any{alSym("pkt"), alSym("val")},
				[]any{alSym("suitev"), alSym("val")},
				[]any{alSym("hv"), alSym("val")},
				[]any{alSym("pnv"), alSym("val")},
				[]any{alSym("pnoffv"), alSym("val")},
				[]any{alSym("pnlenv"), alSym("val")},
				[]any{alSym("pt"), alSym("val")},
				[]any{alSym("ptlenv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("pkt")}},
					[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("pt")}},
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("suitev")}},
					[]any{alSym("wh"), alSym("i64"), []any{alSym("val->i64"), alSym("hv")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("pnoffv")}},
					[]any{alSym("wl"), alSym("i64"), []any{alSym("val->i64"), alSym("pnlenv")}},
					[]any{alSym("wpl"), alSym("i64"), []any{alSym("val->i64"), alSym("ptlenv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						248,
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("sw"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("sw")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sw")}, -5},
							248,
						},
						248,
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("sw")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("or"), alSym("ws"), alSym("wh")},
								[]any{alSym("or"), []any{alSym("or"), alSym("wo"), alSym("wl")}, alSym("wpl")},
							},
							7,
						},
						0,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("pn"), alSym("i64"), []any{alSym("call"), "rt_w1d_val_to_i64", alSym("pnv")}},
						[]any{alSym("suite"), alSym("i64"), []any{alSym("sar"), alSym("ws"), 3}},
						[]any{alSym("h"), alSym("i64"), []any{alSym("sar"), alSym("wh"), 3}},
						[]any{alSym("pn_off"), alSym("i64"), []any{alSym("sar"), alSym("wo"), 3}},
						[]any{alSym("pn_len"), alSym("i64"), []any{alSym("sar"), alSym("wl"), 3}},
						[]any{alSym("pt_len"), alSym("i64"), []any{alSym("sar"), alSym("wpl"), 3}},
						[]any{
							alSym("dlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
						},
						[]any{
							alSym("srclen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sw")}, 3},
						},
						[]any{
							alSym("same"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("=="), alSym("dw"), alSym("sw")}, 1, 0},
						},
						[]any{alSym("u32lim"), alSym("i64"), []any{alSym("shl"), 1, 32}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("suite"), 1},
							[]any{alSym(">"), alSym("suite"), 3},
							[]any{alSym("<"), alSym("pn"), 0},
							[]any{alSym(">="), alSym("pn"), []any{alSym("shl"), 1, 62}},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("pn_off"), 1},
							[]any{alSym("<"), alSym("pn_len"), 1},
							[]any{alSym(">"), alSym("pn_len"), 4},
							[]any{alSym("<"), alSym("pt_len"), 0},
							[]any{alSym("<"), []any{alSym("+"), alSym("pn_len"), alSym("pt_len")}, 4},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym(">="), alSym("pt_len"), alSym("u32lim")},
							[]any{alSym(">"), alSym("pn_off"), []any{alSym("-"), alSym("dlen"), alSym("pn_len")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("pt_len"), alSym("u32lim")},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_too_long"}},
								[]any{alSym("ret"), []any{nil}},
							},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("hdr_len"), alSym("i64"), []any{alSym("+"), alSym("pn_off"), alSym("pn_len")}}},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("hdr_len"), alSym("u32lim")},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_too_long"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), []any{alSym("-"), alSym("dlen"), alSym("hdr_len")}, 16},
								[]any{
									alSym(">"),
									alSym("pt_len"),
									[]any{alSym("-"), []any{alSym("-"), alSym("dlen"), alSym("hdr_len")}, 16},
								},
							},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("same"), 0},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("pt_len"), alSym("srclen")},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("pt_len"), []any{alSym("-"), alSym("srclen"), alSym("hdr_len")}},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
								[]any{alSym("reuse"), alSym("i64"), 0},
								[]any{alSym("obj"), alSym("i64"), 0},
								[]any{alSym("dobj"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pkt")}, 5}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("affine"), 0},
									[]any{alSym("!="), alSym("sb"), 2},
									[]any{
										alSym("or"),
										[]any{
											alSym("and"),
											[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-base")}, 0},
											[]any{
												alSym("and"),
												[]any{alSym("u>="), alSym("dobj"), []any{alSym("tc-load"), alSym("nursery-start")}},
												[]any{alSym("u<"), alSym("dobj"), []any{alSym("tc-load"), alSym("nursery-end")}},
											},
										},
										[]any{alSym("=="), []any{alSym("call"), "rt_w1d_vec_writable", alSym("dobj")}, 1},
									},
								},
								[]any{alSym("set!"), alSym("reuse"), 1},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sb"), 2},
								[]any{
									alSym("call-void"),
									"rt_w1d_sb_charge",
									[]any{
										alSym("+"),
										[]any{
											alSym("+"),
											2,
											[]any{alSym("shr"), []any{alSym("+"), alSym("hdr_len"), alSym("pt_len")}, 4},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("reuse"), 0},
											[]any{alSym("shr"), []any{alSym("and"), []any{alSym("+"), alSym("dlen"), 23}, -8}, 6},
											0,
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("reuse"), 1},
								[]any{alSym("set!"), alSym("obj"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pkt")}, 5}},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("total"),
											alSym("i64"),
											[]any{alSym("and"), []any{alSym("+"), alSym("dlen"), 23}, -8},
										},
									},
									[]any{alSym("set!"), alSym("obj"), []any{alSym("call"), "rt_alloc", alSym("total")}},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("dsrc"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pkt")}, 5}}},
										[]any{
											alSym("memcpy"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("obj"), 8}},
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dsrc"), 8}},
											[]any{alSym("-"), alSym("total"), 8},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("obj")},
											0,
											[]any{
												alSym("and"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dsrc")}, 0},
												-5,
											},
										},
									},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("res"), alSym("val"), []any{alSym("i64->val"), []any{alSym("or"), alSym("obj"), 5}}},
									[]any{
										alSym("ip"),
										alSym("i64"),
										[]any{
											alSym("+"),
											[]any{alSym("+"), []any{alSym("val->i64"), alSym("pt")}, 11},
											[]any{alSym("if"), []any{alSym("=="), alSym("same"), 1}, alSym("hdr_len"), 0},
										},
									},
									[]any{alSym("op"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("res")}, 11}},
									[]any{
										alSym("rc"),
										alSym("i64"),
										[]any{
											alSym("call"),
											"rt_w1d_sslot_quic_seal_exec",
											alSym("suite"),
											alSym("h"),
											alSym("pn"),
											alSym("pn_off"),
											alSym("pn_len"),
											alSym("ip"),
											alSym("pt_len"),
											alSym("op"),
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("rc"), 1},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("rc"), 0},
											[]any{
												alSym("call-void"),
												"rt_w1d_sslot_zero_bytes",
												[]any{alSym("i64->ptr"), alSym("op")},
												[]any{alSym("+"), alSym("hdr_len"), []any{alSym("+"), alSym("pt_len"), 16}},
											},
										},
										[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{alSym("ret"), alSym("res")},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_secret_slot_quic_1rtt_seal_into",
			[]any{
				[]any{alSym("pkt"), alSym("val")},
				[]any{alSym("suite"), alSym("val")},
				[]any{alSym("h"), alSym("val")},
				[]any{alSym("pn"), alSym("val")},
				[]any{alSym("pnoff"), alSym("val")},
				[]any{alSym("pnlen"), alSym("val")},
				[]any{alSym("pt"), alSym("val")},
				[]any{alSym("ptlen"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_sslot_quic_seal_into",
				0,
				alSym("pkt"),
				alSym("suite"),
				alSym("h"),
				alSym("pn"),
				alSym("pnoff"),
				alSym("pnlen"),
				alSym("pt"),
				alSym("ptlen"),
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_secret_slot_quic_1rtt_seal_into",
			[]any{
				[]any{alSym("pkt"), alSym("val")},
				[]any{alSym("suite"), alSym("val")},
				[]any{alSym("h"), alSym("val")},
				[]any{alSym("pn"), alSym("val")},
				[]any{alSym("pnoff"), alSym("val")},
				[]any{alSym("pnlen"), alSym("val")},
				[]any{alSym("pt"), alSym("val")},
				[]any{alSym("ptlen"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_sslot_quic_seal_into",
				1,
				alSym("pkt"),
				alSym("suite"),
				alSym("h"),
				alSym("pn"),
				alSym("pnoff"),
				alSym("pnlen"),
				alSym("pt"),
				alSym("ptlen"),
			},
		},
	}
}

// Raw-pointer QUIC v1 packet open executor (`rt_w1d_sslot_quic_open_exec`).
// local
func xaAirRtW1dSslotQuicOpenExec() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_quic_open_exec",
			[]any{
				[]any{alSym("suite"), alSym("i64")},
				[]any{alSym("h"), alSym("i64")},
				[]any{alSym("largest"), alSym("i64")},
				[]any{alSym("pn_off"), alSym("i64")},
				[]any{alSym("sp"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
				[]any{alSym("pkt_len"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noinline")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1d_aead_hw_flags"}},
					[]any{alSym("rawbuf"), alSym("ptr"), []any{alSym("alloca"), 96}},
					[]any{alSym("info"), alSym("ptr"), []any{alSym("alloca"), 24}},
					[]any{
						alSym("acq"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_w1d_sslot_quic_acquire",
							alSym("h"),
							alSym("suite"),
							alSym("fl"),
							alSym("rawbuf"),
							alSym("info"),
						},
					},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("acq"), 0}, []any{alSym("ret"), -1}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("cep"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("info"), 0}},
						[]any{alSym("cmode"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("info"), 8}},
						[]any{alSym("basep"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("info"), 16}},
						[]any{
							alSym("kl"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("=="), alSym("suite"), 1}, 16, 32},
						},
						[]any{
							alSym("kp"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("=="), alSym("cmode"), 2}, 0, alSym("basep")},
						},
						[]any{
							alSym("ivp"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("cmode"), 2},
								[]any{alSym("+"), alSym("cep"), 40},
								[]any{alSym("+"), alSym("basep"), alSym("kl")},
							},
						},
						[]any{
							alSym("hpp"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("cmode"), 2},
								[]any{alSym("+"), alSym("cep"), 1600},
								[]any{alSym("+"), alSym("basep"), []any{alSym("+"), alSym("kl"), 12}},
							},
						},
						[]any{alSym("nonce"), alSym("ptr"), []any{alSym("alloca"), 16}},
						[]any{alSym("mask"), alSym("ptr"), []any{alSym("alloca"), 16}},
						[]any{alSym("sptr"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("sp")}},
						[]any{alSym("optr"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("op")}},
						[]any{alSym("iv"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ivp")}},
						[]any{alSym("c5"), alSym("i64"), 0},
					},
					[]any{
						alSym("impl"),
						[]any{alSym("x86-64"), []any{alSym("set!"), alSym("c5"), 1}},
						[]any{alSym("portable"), []any{alSym("set!"), alSym("c5"), 0}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("suite"), 1},
							[]any{
								alSym("and"),
								[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 2}, 0},
								[]any{alSym("and"), []any{alSym("!="), alSym("c5"), 0}, []any{alSym("!="), alSym("cep"), 0}},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("ectx"), alSym("ptr"), []any{alSym("alloca"), 40}}},
							[]any{alSym("store"), alSym("i64"), alSym("ectx"), 0, alSym("hpp")},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("ectx"),
								8,
								[]any{alSym("+"), alSym("sp"), []any{alSym("+"), alSym("pn_off"), 4}},
							},
							[]any{alSym("store"), alSym("i64"), alSym("ectx"), 16, []any{alSym("ptr->i64"), alSym("mask")}},
							[]any{alSym("store"), alSym("i64"), alSym("ectx"), 24, []any{alSym("+"), alSym("cep"), 1536}},
							[]any{alSym("store"), alSym("i64"), alSym("ectx"), 32, alSym("cmode")},
							[]any{alSym("call"), "rt_aead_aes128_ecb_hw", []any{alSym("ptr->i64"), alSym("ectx")}},
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_sslot_quic_hp",
							alSym("suite"),
							alSym("fl"),
							alSym("hpp"),
							alSym("cep"),
							alSym("cmode"),
							[]any{alSym("+"), alSym("sp"), []any{alSym("+"), alSym("pn_off"), 4}},
							[]any{alSym("ptr->i64"), alSym("mask")},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("prot_b0"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sptr"), 0}},
							},
							[]any{
								alSym("b0_mask"),
								alSym("i64"),
								[]any{alSym("-"), 31, []any{alSym("and"), []any{alSym("shr"), alSym("prot_b0"), 3}, 16}},
							},
							[]any{
								alSym("b0"),
								alSym("i64"),
								[]any{
									alSym("xor"),
									alSym("prot_b0"),
									[]any{
										alSym("and"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("mask"), 0}},
										alSym("b0_mask"),
									},
								},
							},
							[]any{alSym("pn_len"), alSym("i64"), []any{alSym("+"), []any{alSym("and"), alSym("b0"), 3}, 1}},
							[]any{alSym("hdr_len"), alSym("i64"), []any{alSym("+"), alSym("pn_off"), alSym("pn_len")}},
							[]any{
								alSym("pt_len"),
								alSym("i64"),
								[]any{alSym("-"), []any{alSym("-"), alSym("pkt_len"), alSym("hdr_len")}, 16},
							},
							[]any{alSym("trunc_pn"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("op"), alSym("sp")},
								[]any{alSym(">"), alSym("pn_off"), 1},
							},
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("op"), 1}},
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sp"), 1}},
								[]any{alSym("-"), alSym("pn_off"), 1},
							},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("optr"),
							0,
							[]any{alSym("trunc"), alSym("i8"), alSym("b0")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("pn_len"), 4},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("pnb32"),
										alSym("i32"),
										[]any{
											alSym("trunc"),
											alSym("i32"),
											[]any{
												alSym("xor"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i32"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sp"), alSym("pn_off")}},
														0,
													},
												},
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("mask"), 1}},
											},
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("i32"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("op"), alSym("pn_off")}},
									0,
									alSym("pnb32"),
								},
								[]any{
									alSym("set!"),
									alSym("trunc_pn"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("bswap32"), alSym("pnb32")}},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("j"), alSym("i64"), 0}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("j"), alSym("pn_len")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("pnb"),
												alSym("i64"),
												[]any{
													alSym("xor"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{
															alSym("load"),
															alSym("i8"),
															[]any{
																alSym("i64->ptr"),
																[]any{alSym("+"), alSym("sp"), []any{alSym("+"), alSym("pn_off"), alSym("j")}},
															},
															0,
														},
													},
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), alSym("mask"), []any{alSym("+"), 1, alSym("j")}},
													},
												},
											},
										},
										[]any{
											alSym("set!"),
											alSym("trunc_pn"),
											[]any{alSym("or"), []any{alSym("shl"), alSym("trunc_pn"), 8}, alSym("pnb")},
										},
										[]any{
											alSym("store"),
											alSym("i8"),
											[]any{
												alSym("i64->ptr"),
												[]any{alSym("+"), alSym("op"), []any{alSym("+"), alSym("pn_off"), alSym("j")}},
											},
											0,
											[]any{alSym("trunc"), alSym("i8"), alSym("pnb")},
										},
									},
									[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("full_pn"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1d_sslot_quic_decode_pn",
										alSym("largest"),
										alSym("trunc_pn"),
										alSym("pn_len"),
									},
								},
								[]any{alSym("ok"), alSym("i64"), 0},
								[]any{alSym("aead_ran"), alSym("i64"), 0},
								[]any{alSym("mc"), alSym("i64"), 0},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">="), alSym("full_pn"), 0},
									[]any{alSym("<"), alSym("full_pn"), []any{alSym("shl"), 1, 62}},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i32"),
										alSym("nonce"),
										0,
										[]any{alSym("load"), alSym("i32"), alSym("iv"), 0},
									},
									[]any{
										alSym("store"),
										alSym("i32"),
										alSym("nonce"),
										4,
										[]any{
											alSym("trunc"),
											alSym("i32"),
											[]any{
												alSym("xor"),
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("iv"), 4}},
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{
														alSym("bswap32"),
														[]any{alSym("trunc"), alSym("i32"), []any{alSym("shr"), alSym("full_pn"), 32}},
													},
												},
											},
										},
									},
									[]any{
										alSym("store"),
										alSym("i32"),
										alSym("nonce"),
										8,
										[]any{
											alSym("trunc"),
											alSym("i32"),
											[]any{
												alSym("xor"),
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("iv"), 8}},
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("bswap32"), []any{alSym("trunc"), alSym("i32"), alSym("full_pn")}},
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("or"), []any{alSym("=="), alSym("suite"), 1}, []any{alSym("=="), alSym("suite"), 2}},
											[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 2}, 0},
										},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("ctx"), alSym("ptr"), []any{alSym("alloca"), 112}}},
											[]any{alSym("store"), alSym("i64"), alSym("ctx"), 0, alSym("kp")},
											[]any{alSym("store"), alSym("i64"), alSym("ctx"), 8, []any{alSym("ptr->i64"), alSym("nonce")}},
											[]any{alSym("store"), alSym("i64"), alSym("ctx"), 16, alSym("op")},
											[]any{alSym("store"), alSym("i64"), alSym("ctx"), 24, alSym("hdr_len")},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("ctx"),
												32,
												[]any{alSym("+"), alSym("sp"), alSym("hdr_len")},
											},
											[]any{alSym("store"), alSym("i64"), alSym("ctx"), 40, alSym("pt_len")},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("ctx"),
												48,
												[]any{alSym("+"), alSym("op"), alSym("hdr_len")},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("ctx"),
												56,
												[]any{alSym("+"), alSym("sp"), []any{alSym("+"), alSym("hdr_len"), alSym("pt_len")}},
											},
											[]any{alSym("store"), alSym("i64"), alSym("ctx"), 64, 1},
											[]any{alSym("store"), alSym("i64"), alSym("ctx"), 72, alSym("fl")},
											[]any{alSym("store"), alSym("i64"), alSym("ctx"), 80, 12},
											[]any{alSym("store"), alSym("i64"), alSym("ctx"), 88, alSym("cep")},
											[]any{alSym("store"), alSym("i64"), alSym("ctx"), 96, alSym("cmode")},
											[]any{alSym("store"), alSym("i64"), alSym("ctx"), 104, 0},
											[]any{
												alSym("set!"),
												alSym("ok"),
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("suite"), 1},
													[]any{alSym("call"), "rt_aead_aes128_gcm_hw", []any{alSym("ptr->i64"), alSym("ctx")}},
													[]any{alSym("call"), "rt_aead_aes256_gcm_hw", []any{alSym("ptr->i64"), alSym("ctx")}},
												},
											},
										},
										[]any{
											alSym("set!"),
											alSym("ok"),
											[]any{
												alSym("call"),
												"rt_w1d_sslot_quic_aead",
												alSym("suite"),
												alSym("fl"),
												alSym("kp"),
												alSym("cep"),
												alSym("cmode"),
												[]any{alSym("ptr->i64"), alSym("nonce")},
												alSym("op"),
												alSym("hdr_len"),
												[]any{alSym("+"), alSym("sp"), alSym("hdr_len")},
												alSym("pt_len"),
												[]any{alSym("+"), alSym("op"), alSym("hdr_len")},
												[]any{alSym("+"), alSym("sp"), []any{alSym("+"), alSym("hdr_len"), alSym("pt_len")}},
												1,
											},
										},
									},
									[]any{alSym("set!"), alSym("aead_ran"), 1},
								},
							},
							[]any{
								alSym("impl"),
								[]any{alSym("wasm32"), []any{alSym("progn")}},
								[]any{
									alSym("portable"),
									[]any{
										alSym("set!"),
										alSym("mc"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_multicore_active"}},
											0,
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("cep"), 0},
									[]any{alSym("or"), []any{alSym("!="), alSym("cmode"), 2}, []any{alSym("!="), alSym("mc"), 0}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("cmode"), 1},
										[]any{alSym("=="), alSym("aead_ran"), 0},
									},
									[]any{alSym("call-void"), "rt_w1d_sslot_gcm_abort", alSym("cep")},
									[]any{alSym("call-void"), "rt_w1d_sslot_gcm_release", alSym("cep"), alSym("cmode")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("basep"), []any{alSym("ptr->i64"), alSym("rawbuf")}},
								[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("rawbuf"), 96},
							},
							[]any{alSym("store-rel"), alSym("i64"), alSym("nonce"), 0, 0},
							[]any{alSym("store-rel"), alSym("i64"), alSym("nonce"), 8, 0},
							[]any{alSym("store-rel"), alSym("i64"), alSym("mask"), 0, 0},
							[]any{alSym("store-rel"), alSym("i64"), alSym("mask"), 8, 0},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("ok"), 1},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("+"), alSym("op"), []any{alSym("-"), alSym("pkt_len"), 16}},
										},
										0,
										alSym("full_pn"),
									},
									[]any{
										alSym("store"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("op"), []any{alSym("-"), alSym("pkt_len"), 8}}},
										0,
										[]any{alSym("trunc"), alSym("i32"), alSym("hdr_len")},
									},
									[]any{
										alSym("store"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("op"), []any{alSym("-"), alSym("pkt_len"), 4}}},
										0,
										[]any{alSym("trunc"), alSym("i32"), alSym("pt_len")},
									},
									[]any{alSym("ret"), 1},
								},
							},
							[]any{alSym("call-void"), "rt_w1d_sslot_zero_bytes", alSym("optr"), alSym("pkt_len")},
							[]any{alSym("ret"), 0},
						},
					},
				},
			},
		},
	}
}

// Zero-allocation QUIC v1 packet open builtin entrypoints (`secret-slot-quic-1rtt-open-into`).
// local
func xaAirRtW1dSslotQuicOpenInto() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_quic_open_into",
			[]any{
				[]any{alSym("affine"), alSym("i64")},
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("suitev"), alSym("val")},
				[]any{alSym("hv"), alSym("val")},
				[]any{alSym("largestv"), alSym("val")},
				[]any{alSym("pnoffv"), alSym("val")},
				[]any{alSym("pkt"), alSym("val")},
				[]any{alSym("pktlenv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
					[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("pkt")}},
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("suitev")}},
					[]any{alSym("wh"), alSym("i64"), []any{alSym("val->i64"), alSym("hv")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("pnoffv")}},
					[]any{alSym("wl"), alSym("i64"), []any{alSym("val->i64"), alSym("pktlenv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						248,
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("sw"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("sw")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sw")}, -5},
							248,
						},
						248,
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("sw")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("or"), alSym("ws"), alSym("wh")},
								[]any{alSym("or"), alSym("wo"), alSym("wl")},
							},
							7,
						},
						0,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("largest"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1d_val_to_i64", alSym("largestv")},
						},
						[]any{alSym("suite"), alSym("i64"), []any{alSym("sar"), alSym("ws"), 3}},
						[]any{alSym("h"), alSym("i64"), []any{alSym("sar"), alSym("wh"), 3}},
						[]any{alSym("pn_off"), alSym("i64"), []any{alSym("sar"), alSym("wo"), 3}},
						[]any{alSym("pkt_len"), alSym("i64"), []any{alSym("sar"), alSym("wl"), 3}},
						[]any{
							alSym("dlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
						},
						[]any{
							alSym("srclen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sw")}, 3},
						},
						[]any{alSym("u32lim"), alSym("i64"), []any{alSym("shl"), 1, 32}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("suite"), 1},
							[]any{alSym(">"), alSym("suite"), 3},
							[]any{alSym("<"), alSym("largest"), -1},
							[]any{alSym(">="), alSym("largest"), []any{alSym("shl"), 1, 62}},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("pn_off"), 1},
							[]any{alSym("<"), alSym("pkt_len"), 0},
							[]any{alSym(">"), alSym("pkt_len"), alSym("srclen")},
							[]any{alSym(">"), alSym("pkt_len"), alSym("dlen")},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym(">="), alSym("pn_off"), []any{alSym("-"), alSym("u32lim"), 4}},
							[]any{alSym(">="), alSym("pkt_len"), alSym("u32lim")},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_too_long"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
							[]any{alSym("reuse"), alSym("i64"), 0},
							[]any{alSym("obj"), alSym("i64"), 0},
							[]any{alSym("dobj"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("dst")}, 5}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("affine"), 0},
								[]any{alSym("!="), alSym("sb"), 2},
								[]any{
									alSym("or"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-base")}, 0},
										[]any{
											alSym("and"),
											[]any{alSym("u>="), alSym("dobj"), []any{alSym("tc-load"), alSym("nursery-start")}},
											[]any{alSym("u<"), alSym("dobj"), []any{alSym("tc-load"), alSym("nursery-end")}},
										},
									},
									[]any{alSym("=="), []any{alSym("call"), "rt_w1d_vec_writable", alSym("dobj")}, 1},
								},
							},
							[]any{alSym("set!"), alSym("reuse"), 1},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("pkt_len"), 21},
								[]any{alSym(">"), alSym("pn_off"), []any{alSym("-"), alSym("pkt_len"), 20}},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("reuse"), 1},
										[]any{alSym(">"), alSym("pkt_len"), 0},
									},
									[]any{
										alSym("call-void"),
										"rt_w1d_sslot_zero_bytes",
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("dst")}, 11}},
										alSym("pkt_len"),
									},
								},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sb"), 2},
							[]any{
								alSym("call-void"),
								"rt_w1d_sb_charge",
								[]any{
									alSym("+"),
									[]any{alSym("+"), 2, []any{alSym("shr"), alSym("pkt_len"), 4}},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("reuse"), 0},
										[]any{alSym("shr"), []any{alSym("and"), []any{alSym("+"), alSym("dlen"), 23}, -8}, 6},
										0,
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("reuse"), 1},
							[]any{alSym("set!"), alSym("obj"), []any{alSym("-"), []any{alSym("val->i64"), alSym("dst")}, 5}},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("total"),
										alSym("i64"),
										[]any{alSym("and"), []any{alSym("+"), alSym("dlen"), 23}, -8},
									},
								},
								[]any{alSym("set!"), alSym("obj"), []any{alSym("call"), "rt_alloc", alSym("total")}},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("dsrc"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("dst")}, 5}}},
									[]any{
										alSym("memcpy"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("obj"), 8}},
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dsrc"), 8}},
										[]any{alSym("-"), alSym("total"), 8},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("obj")},
										0,
										[]any{
											alSym("and"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dsrc")}, 0},
											-5,
										},
									},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("res"), alSym("val"), []any{alSym("i64->val"), []any{alSym("or"), alSym("obj"), 5}}},
								[]any{alSym("sp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("pkt")}, 11}},
								[]any{alSym("op"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("res")}, 11}},
								[]any{
									alSym("rc"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1d_sslot_quic_open_exec",
										alSym("suite"),
										alSym("h"),
										alSym("largest"),
										alSym("pn_off"),
										alSym("sp"),
										alSym("op"),
										alSym("pkt_len"),
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("rc"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 1}, []any{alSym("ret"), alSym("res")}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_secret_slot_quic_1rtt_open_into",
			[]any{
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("suite"), alSym("val")},
				[]any{alSym("h"), alSym("val")},
				[]any{alSym("largest"), alSym("val")},
				[]any{alSym("pnoff"), alSym("val")},
				[]any{alSym("pkt"), alSym("val")},
				[]any{alSym("pktlen"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_sslot_quic_open_into",
				0,
				alSym("dst"),
				alSym("suite"),
				alSym("h"),
				alSym("largest"),
				alSym("pnoff"),
				alSym("pkt"),
				alSym("pktlen"),
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_secret_slot_quic_1rtt_open_into",
			[]any{
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("suite"), alSym("val")},
				[]any{alSym("h"), alSym("val")},
				[]any{alSym("largest"), alSym("val")},
				[]any{alSym("pnoff"), alSym("val")},
				[]any{alSym("pkt"), alSym("val")},
				[]any{alSym("pktlen"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_sslot_quic_open_into",
				1,
				alSym("dst"),
				alSym("suite"),
				alSym("h"),
				alSym("largest"),
				alSym("pnoff"),
				alSym("pkt"),
				alSym("pktlen"),
			},
		},
	}
}

// Complete keyed HMAC-SHA256, SHA-256 midstate & QUIC 1-RTT routine list merged into `xa-air-rt-w1d-routines`.
func xaAirRtW1dHmacRoutines() any {
	return xaAirRtW1dConcat(
		[]any{
			xaAirRtW1dHmacInitRawRoutine(),
			xaAirRtW1dHmacInitBuiltin(),
			xaAirRtW1dHmacMacRawRoutine(),
			xaAirRtW1dHmacMacBuiltin(),
			xaAirRtW1dSha256MidstateRoutines(),
			xaAirRtW1dSha256FromMidRawRoutine(),
			xaAirRtW1dSha256FromMidBuiltin(),
			xaAirRtW1dSha256SliceBuiltin(),
			xaAirRtW1dSslotQuicCache(),
			xaAirRtW1dSslotQuicOps(),
			xaAirRtW1dSslotQuicSealExec(),
			xaAirRtW1dSslotQuicSealInto(),
			xaAirRtW1dSslotQuicOpenExec(),
			xaAirRtW1dSslotQuicOpenInto(),
		},
	)
}

