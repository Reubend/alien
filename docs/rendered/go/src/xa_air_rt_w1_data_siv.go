// [Alien pure view (go) | 34 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

func alSym(s string) AlSym { return AlSym(s) }

// Static data for AES-256-GCM-SIV and the lazily mapped non-moving SecretSlot table.
func xaAirRtW1dSivData() any {
	return []any{
		[]any{
			alSym("data"),
			"rt_d_sslot_hdr",
			"raw",
			[]any{
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
			},
		},
		[]any{
			alSym("data"),
			"rt_d_sslot_bad",
			"string",
			"secret-slot: invalid handle, length, algorithm, or table full\n",
		},
		[]any{alSym("data"), "rt_d_eb_wrong_thr", "string", "ext-bytes: wrong-thread\n"},
		[]any{alSym("data"), "rt_d_eb_revoked", "string", "ext-bytes: revoked\n"},
		[]any{alSym("data"), "rt_d_eb_len_max", "string", "ext-bytes: length-exceeds-max\n"},
		[]any{
			alSym("data"),
			"rt_d_eb_escape",
			"string",
			"ext-bytes: cannot escape thread-local host-mapped view\n",
		},
		[]any{
			alSym("data"),
			"rt_d_eb_bad_thr",
			"string",
			"ext-bytes: host registration/wrap rejected on this thread\n",
		},
	}
}

// local
func xaAirRtW1dSivCore() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_siv_rev16",
			[]any{[]any{alSym("src"), alSym("i64")}, []any{alSym("dst"), alSym("ptr")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("src")}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 16},
					[]any{
						alSym("store"),
						alSym("i8"),
						alSym("dst"),
						alSym("i"),
						[]any{alSym("load"), alSym("i8"), alSym("sp"), []any{alSym("-"), 15, alSym("i")}},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_siv_mulx_ghash",
			[]any{[]any{alSym("h"), alSym("ptr")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("lsb"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("h"), 15}},
							1,
						},
					},
					[]any{alSym("mask"), alSym("i64"), []any{alSym("-"), 0, alSym("lsb")}},
					[]any{alSym("i"), alSym("i64"), 15},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("i"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("cur"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("h"), alSym("i")}},
							},
							[]any{
								alSym("prev"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), alSym("h"), []any{alSym("-"), alSym("i"), 1}},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("h"),
							alSym("i"),
							[]any{
								alSym("trunc"),
								alSym("i8"),
								[]any{
									alSym("or"),
									[]any{alSym("shr"), alSym("cur"), 1},
									[]any{alSym("shl"), []any{alSym("and"), alSym("prev"), 1}, 7},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("-"), alSym("i"), 1}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("b0"),
							alSym("i64"),
							[]any{
								alSym("shr"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("h"), 0}},
								1,
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i8"),
						alSym("h"),
						0,
						[]any{
							alSym("trunc"),
							alSym("i8"),
							[]any{alSym("xor"), alSym("b0"), []any{alSym("and"), 225, alSym("mask")}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_siv_pv_buf",
			[]any{
				[]any{alSym("acc"), alSym("ptr")},
				[]any{alSym("h"), alSym("ptr")},
				[]any{alSym("p"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("blk"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{alSym("rev"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{alSym("off"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<="), []any{alSym("+"), alSym("off"), 16}, alSym("n")},
					[]any{
						alSym("call-void"),
						"rt_w1d_siv_rev16",
						[]any{alSym("+"), alSym("p"), alSym("off")},
						alSym("rev"),
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("acc"),
						0,
						[]any{
							alSym("xor"),
							[]any{alSym("load"), alSym("i64"), alSym("acc"), 0},
							[]any{alSym("bswap64"), []any{alSym("load"), alSym("i64"), alSym("rev"), 0}},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("acc"),
						8,
						[]any{
							alSym("xor"),
							[]any{alSym("load"), alSym("i64"), alSym("acc"), 8},
							[]any{alSym("bswap64"), []any{alSym("load"), alSym("i64"), alSym("rev"), 8}},
						},
					},
					[]any{alSym("call-void"), "rt_w1d_ghash_mul_sw", alSym("acc"), alSym("h")},
					[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), 16}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("off"), alSym("n")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("n"), alSym("off")}}},
						[]any{alSym("store"), alSym("i64"), alSym("blk"), 0, 0},
						[]any{alSym("store"), alSym("i64"), alSym("blk"), 8, 0},
						[]any{
							alSym("memcpy"),
							alSym("blk"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), alSym("off")}},
							alSym("rem"),
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_siv_rev16",
							[]any{alSym("ptr->i64"), alSym("blk")},
							alSym("rev"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("acc"),
							0,
							[]any{
								alSym("xor"),
								[]any{alSym("load"), alSym("i64"), alSym("acc"), 0},
								[]any{alSym("bswap64"), []any{alSym("load"), alSym("i64"), alSym("rev"), 0}},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("acc"),
							8,
							[]any{
								alSym("xor"),
								[]any{alSym("load"), alSym("i64"), alSym("acc"), 8},
								[]any{alSym("bswap64"), []any{alSym("load"), alSym("i64"), alSym("rev"), 8}},
							},
						},
						[]any{alSym("call-void"), "rt_w1d_ghash_mul_sw", alSym("acc"), alSym("h")},
					},
				},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("blk"), 16},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("rev"), 16},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_siv_ctr_sw",
			[]any{
				[]any{alSym("rk"), alSym("ptr")},
				[]any{alSym("ctr"), alSym("ptr")},
				[]any{alSym("ip"), alSym("i64")},
				[]any{alSym("ilen"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ks"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{alSym("off"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("off"), alSym("ilen")},
					[]any{
						alSym("call-void"),
						"rt_w1d_aes_enc_sw",
						alSym("rk"),
						14,
						[]any{alSym("ptr->i64"), alSym("ctr")},
						[]any{alSym("ptr->i64"), alSym("ks")},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("c32"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("ctr"), 0}},
									1,
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i32"),
							alSym("ctr"),
							0,
							[]any{alSym("trunc"), alSym("i32"), alSym("c32")},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("ilen"), alSym("off")}},
							[]any{alSym("k"), alSym("i64"), 0},
						},
						[]any{alSym("if"), []any{alSym(">"), alSym("rem"), 16}, []any{alSym("set!"), alSym("rem"), 16}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("rem")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("b"),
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
														[]any{alSym("+"), alSym("ip"), []any{alSym("+"), alSym("off"), alSym("k")}},
													},
													0,
												},
											},
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ks"), alSym("k")}},
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{
										alSym("i64->ptr"),
										[]any{alSym("+"), alSym("op"), []any{alSym("+"), alSym("off"), alSym("k")}},
									},
									0,
									[]any{alSym("trunc"), alSym("i8"), alSym("b")},
								},
							},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
						},
					},
					[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), 16}},
				},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("ks"), 16},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_siv_tag_sw",
			[]any{
				[]any{alSym("h"), alSym("ptr")},
				[]any{alSym("rk"), alSym("ptr")},
				[]any{alSym("np"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("alen"), alSym("i64")},
				[]any{alSym("pp"), alSym("i64")},
				[]any{alSym("plen"), alSym("i64")},
				[]any{alSym("out_tag"), alSym("ptr")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("acc"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{alSym("accb"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{alSym("lblk"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{alSym("s"), alSym("ptr"), []any{alSym("alloca"), 16}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("acc"), 0, 0},
				[]any{alSym("store"), alSym("i64"), alSym("acc"), 8, 0},
				[]any{
					alSym("call-void"),
					"rt_w1d_siv_pv_buf",
					alSym("acc"),
					alSym("h"),
					alSym("ap"),
					alSym("alen"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_siv_pv_buf",
					alSym("acc"),
					alSym("h"),
					alSym("pp"),
					alSym("plen"),
				},
				[]any{alSym("store"), alSym("i64"), alSym("lblk"), 0, []any{alSym("shl"), alSym("alen"), 3}},
				[]any{alSym("store"), alSym("i64"), alSym("lblk"), 8, []any{alSym("shl"), alSym("plen"), 3}},
				[]any{
					alSym("call-void"),
					"rt_w1d_siv_pv_buf",
					alSym("acc"),
					alSym("h"),
					[]any{alSym("ptr->i64"), alSym("lblk")},
					16,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("accb"),
					0,
					[]any{alSym("bswap64"), []any{alSym("load"), alSym("i64"), alSym("acc"), 0}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("accb"),
					8,
					[]any{alSym("bswap64"), []any{alSym("load"), alSym("i64"), alSym("acc"), 8}},
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_siv_rev16",
					[]any{alSym("ptr->i64"), alSym("accb")},
					alSym("s"),
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("s"),
					0,
					[]any{
						alSym("xor"),
						[]any{alSym("load"), alSym("i64"), alSym("s"), 0},
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("np")}, 0},
					},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("s"),
					8,
					[]any{
						alSym("trunc"),
						alSym("i32"),
						[]any{
							alSym("xor"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("s"), 8}},
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("np")}, 8},
							},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i8"),
					alSym("s"),
					15,
					[]any{
						alSym("trunc"),
						alSym("i8"),
						[]any{
							alSym("and"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("s"), 15}},
							127,
						},
					},
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_aes_enc_sw",
					alSym("rk"),
					14,
					[]any{alSym("ptr->i64"), alSym("s")},
					[]any{alSym("ptr->i64"), alSym("out_tag")},
				},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("acc"), 16},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("accb"), 16},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("lblk"), 16},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("s"), 16},
			},
		},
	}
}

// local
func xaAirRtW1dSivDrivers() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_aes256_gcm_siv_sw_inner",
			[]any{[]any{alSym("ctx"), alSym("ptr")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noinline")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("kp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 0}},
					[]any{alSym("np"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 8}},
					[]any{alSym("ap"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 16}},
					[]any{alSym("alen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 24}},
					[]any{alSym("ip"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 32}},
					[]any{alSym("ilen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 40}},
					[]any{alSym("op"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 48}},
					[]any{alSym("tagp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 56}},
					[]any{alSym("isdec"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 64}},
					[]any{alSym("rk"), alSym("ptr"), []any{alSym("alloca"), 240}},
					[]any{alSym("blk"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{alSym("tmp"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{alSym("akey"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{alSym("ekey"), alSym("ptr"), []any{alSym("alloca"), 32}},
					[]any{alSym("h"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{alSym("ctr"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{alSym("etag"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{alSym("bi"), alSym("i64"), 0},
					[]any{alSym("ok"), alSym("i64"), 1},
				},
				[]any{alSym("call-void"), "rt_w1d_aes256_expand_sw", alSym("kp"), alSym("rk")},
				[]any{
					alSym("memcpy"),
					[]any{alSym("ptr+"), alSym("blk"), 4},
					[]any{alSym("i64->ptr"), alSym("np")},
					12,
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("bi"), 6},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("blk"),
						0,
						[]any{alSym("trunc"), alSym("i32"), alSym("bi")},
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_aes_enc_sw",
						alSym("rk"),
						14,
						[]any{alSym("ptr->i64"), alSym("blk")},
						[]any{alSym("ptr->i64"), alSym("tmp")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("bi"), 2},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("akey"),
							[]any{alSym("shl"), alSym("bi"), 3},
							[]any{alSym("load"), alSym("i64"), alSym("tmp"), 0},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("ekey"),
							[]any{alSym("shl"), []any{alSym("-"), alSym("bi"), 2}, 3},
							[]any{alSym("load"), alSym("i64"), alSym("tmp"), 0},
						},
					},
					[]any{alSym("set!"), alSym("bi"), []any{alSym("+"), alSym("bi"), 1}},
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_aes256_expand_sw",
					[]any{alSym("ptr->i64"), alSym("ekey")},
					alSym("rk"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_siv_rev16",
					[]any{alSym("ptr->i64"), alSym("akey")},
					alSym("h"),
				},
				[]any{alSym("call-void"), "rt_w1d_siv_mulx_ghash", alSym("h")},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("h"),
					0,
					[]any{alSym("bswap64"), []any{alSym("load"), alSym("i64"), alSym("h"), 0}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("h"),
					8,
					[]any{alSym("bswap64"), []any{alSym("load"), alSym("i64"), alSym("h"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("isdec"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("call-void"),
							"rt_w1d_siv_tag_sw",
							alSym("h"),
							alSym("rk"),
							alSym("np"),
							alSym("ap"),
							alSym("alen"),
							alSym("ip"),
							alSym("ilen"),
							alSym("etag"),
						},
						[]any{alSym("memcpy"), []any{alSym("i64->ptr"), alSym("tagp")}, alSym("etag"), 16},
						[]any{alSym("memcpy"), alSym("ctr"), alSym("etag"), 16},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("ctr"),
							15,
							[]any{
								alSym("trunc"),
								alSym("i8"),
								[]any{
									alSym("or"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ctr"), 15}},
									128,
								},
							},
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_siv_ctr_sw",
							alSym("rk"),
							alSym("ctr"),
							alSym("ip"),
							alSym("ilen"),
							alSym("op"),
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("memcpy"), alSym("ctr"), []any{alSym("i64->ptr"), alSym("tagp")}, 16},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("ctr"),
							15,
							[]any{
								alSym("trunc"),
								alSym("i8"),
								[]any{
									alSym("or"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ctr"), 15}},
									128,
								},
							},
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_siv_ctr_sw",
							alSym("rk"),
							alSym("ctr"),
							alSym("ip"),
							alSym("ilen"),
							alSym("op"),
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_siv_tag_sw",
							alSym("h"),
							alSym("rk"),
							alSym("np"),
							alSym("ap"),
							alSym("alen"),
							alSym("op"),
							alSym("ilen"),
							alSym("etag"),
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("call"),
									"rt_w1d_aead_tag_eq",
									[]any{alSym("ptr->i64"), alSym("etag")},
									alSym("tagp"),
								},
								1,
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("ilen"), 0},
									[]any{
										alSym("memset"),
										[]any{alSym("i64->ptr"), alSym("op")},
										[]any{alSym("trunc"), alSym("i8"), 0},
										alSym("ilen"),
									},
								},
								[]any{alSym("set!"), alSym("ok"), 0},
							},
						},
					},
				},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("rk"), 240},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("blk"), 16},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("tmp"), 16},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("akey"), 16},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("ekey"), 32},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("h"), 16},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("ctr"), 16},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("etag"), 16},
				[]any{alSym("ret"), alSym("ok")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_aes256_gcm_siv_sw",
			[]any{[]any{alSym("ctx"), alSym("ptr")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("ok"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1d_aes256_gcm_siv_sw_inner", alSym("ctx")},
					},
				},
				[]any{alSym("call-void"), "rt_w1d_aes_scrub_stack"},
				[]any{alSym("ret"), alSym("ok")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_aes256_gcm_siv_run",
			[]any{
				[]any{alSym("kp"), alSym("i64")},
				[]any{alSym("np"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("alen"), alSym("i64")},
				[]any{alSym("ip"), alSym("i64")},
				[]any{alSym("ilen"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
				[]any{alSym("tagp"), alSym("i64")},
				[]any{alSym("isdec"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("flags"), alSym("i64"), []any{alSym("call"), "rt_w1d_aead_hw_flags"}},
					[]any{alSym("ctx"), alSym("ptr"), []any{alSym("alloca"), 80}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 0, alSym("kp")},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 8, alSym("np")},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 16, alSym("ap")},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 24, alSym("alen")},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 32, alSym("ip")},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 40, alSym("ilen")},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 48, alSym("op")},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 56, alSym("tagp")},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 64, alSym("isdec")},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 72, alSym("flags")},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("flags"), 2}, 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("r"),
								alSym("i64"),
								[]any{alSym("call"), "rt_aead_aes256_gcm_siv_hw", []any{alSym("ptr->i64"), alSym("ctx")}},
							},
						},
						[]any{alSym("if"), []any{alSym(">="), alSym("r"), 0}, []any{alSym("ret"), alSym("r")}},
					},
				},
				[]any{alSym("ret"), []any{alSym("call"), "rt_w1d_aes256_gcm_siv_sw", alSym("ctx")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_aes256_gcm_siv_seal",
			[]any{
				[]any{alSym("key"), alSym("val")},
				[]any{alSym("nonce"), alSym("val")},
				[]any{alSym("aad"), alSym("val")},
				[]any{alSym("pt"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wk"), alSym("i64"), []any{alSym("val->i64"), alSym("key")}},
					[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("nonce")}},
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("aad")}},
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pt")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wk"), 7}, 2},
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wn"), 7}, 2},
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), alSym("wa"), 7}, 2},
								[]any{alSym("!="), []any{alSym("and"), alSym("wp"), 7}, 2},
							},
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wk"), 2}},
							8,
						},
						32,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_bad_key"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wn"), 2}},
							8,
						},
						12,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_bad_nonce"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("alen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 2}},
								8,
							},
						},
						[]any{
							alSym("plen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wp"), 2}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym(">"), alSym("plen"), 68719476736},
							[]any{alSym(">"), alSym("alen"), 68719476736},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_too_long"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("+"), alSym("alen"), alSym("plen")}, 4}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("out"),
								alSym("val"),
								[]any{alSym("call"), "rt_str_alloc", []any{alSym("+"), alSym("plen"), 16}},
							},
							[]any{
								alSym("op"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
							},
						},
						[]any{
							alSym("call"),
							"rt_w1d_aes256_gcm_siv_run",
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("key")}, 2}, 16},
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("nonce")}, 2}, 16},
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("aad")}, 2}, 16},
							alSym("alen"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pt")}, 2}, 16},
							alSym("plen"),
							alSym("op"),
							[]any{alSym("+"), alSym("op"), alSym("plen")},
							0,
						},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_aes256_gcm_siv_open",
			[]any{
				[]any{alSym("key"), alSym("val")},
				[]any{alSym("nonce"), alSym("val")},
				[]any{alSym("aad"), alSym("val")},
				[]any{alSym("ct"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wk"), alSym("i64"), []any{alSym("val->i64"), alSym("key")}},
					[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("nonce")}},
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("aad")}},
					[]any{alSym("wc"), alSym("i64"), []any{alSym("val->i64"), alSym("ct")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wk"), 7}, 2},
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wn"), 7}, 2},
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), alSym("wa"), 7}, 2},
								[]any{alSym("!="), []any{alSym("and"), alSym("wc"), 7}, 2},
							},
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wk"), 2}},
							8,
						},
						32,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_bad_key"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wn"), 2}},
							8,
						},
						12,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_bad_nonce"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("alen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 2}},
								8,
							},
						},
						[]any{
							alSym("clen0"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wc"), 2}},
								8,
							},
						},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("clen0"), 16}, []any{alSym("ret"), []any{nil}}},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("clen"), alSym("i64"), []any{alSym("-"), alSym("clen0"), 16}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym(">"), alSym("clen"), 68719476736},
								[]any{alSym(">"), alSym("alen"), 68719476736},
							},
							[]any{alSym("ret"), []any{nil}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("call-void"),
								"rt_w1d_sb_charge",
								[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("+"), alSym("alen"), alSym("clen")}, 4}},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("clen")}},
								[]any{
									alSym("cp"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ct")}, 2}, 16},
								},
								[]any{
									alSym("op"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
								},
								[]any{
									alSym("ok"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1d_aes256_gcm_siv_run",
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("key")}, 2}, 16},
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("nonce")}, 2}, 16},
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("aad")}, 2}, 16},
										alSym("alen"),
										alSym("cp"),
										alSym("clen"),
										alSym("op"),
										[]any{alSym("+"), alSym("cp"), alSym("clen")},
										1,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("ok"), 1},
								[]any{alSym("ret"), alSym("out")},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
				},
			},
		},
	}
}

// Core SecretSlot header, allocator spinlock, per-slot seqlock write helpers, and lazy table allocator.
// local
func xaAirRtW1dSslotCore() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_hdr",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noinline")},
			[]any{alSym("ret"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_sslot_hdr"}}},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_lock",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("wasm32"), []any{alSym("ret")}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("lp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("call"), "rt_w1d_sslot_hdr"}},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("=="), 1, 1},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
								[]any{alSym("cas"), alSym("i64"), alSym("lp"), 0, 0, 1},
								[]any{alSym("if"), alSym("ok"), []any{alSym("break")}},
							},
							[]any{alSym("spin-hint")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_unlock",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("wasm32"), []any{alSym("ret")}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("call"), "rt_w1d_sslot_hdr"}},
						0,
						0,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_slot_wlock",
			[]any{[]any{alSym("sp"), alSym("ptr")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("wasm32"), []any{alSym("ret"), 0}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("while"),
						[]any{alSym("=="), 1, 1},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("s"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("sp"), 112}}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("s"), 1}, 0},
								[]any{
									alSym("let-mv"),
									[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
									[]any{
										alSym("cas"),
										alSym("i64"),
										alSym("sp"),
										112,
										alSym("s"),
										[]any{alSym("+"), alSym("s"), 1},
									},
									[]any{alSym("if"), alSym("ok"), []any{alSym("ret"), alSym("s")}},
								},
							},
						},
						[]any{alSym("spin-hint")},
					},
					[]any{alSym("ret"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_slot_wunlock",
			[]any{[]any{alSym("sp"), alSym("ptr")}, []any{alSym("s"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("wasm32"), []any{alSym("ret")}},
				[]any{
					alSym("portable"),
					[]any{alSym("store-rel"), alSym("i64"), alSym("sp"), 112, []any{alSym("+"), alSym("s"), 2}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_table",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("hdr"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("call"), "rt_w1d_sslot_hdr"}},
					},
					[]any{alSym("tbl"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("hdr"), 8}},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("tbl"), 0}, []any{alSym("ret"), alSym("tbl")}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("m"), alSym("i64"), []any{alSym("call"), "rt_pal_mmap_anon", 524288}}},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
						[]any{alSym("ret"), 0},
					},
					[]any{alSym("call"), "rt_pal_madvise", alSym("m"), 524288, 16},
					[]any{alSym("call"), "rt_pal_madvise", alSym("m"), 524288, 18},
					[]any{alSym("store"), alSym("i64"), alSym("hdr"), 16, 1},
					[]any{alSym("store"), alSym("i64"), alSym("hdr"), 24, 0},
					[]any{alSym("store-rel"), alSym("i64"), alSym("hdr"), 8, alSym("m")},
					[]any{alSym("ret"), alSym("m")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_alloc_copy",
			[]any{[]any{alSym("src"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_w1d_sslot_lock"},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("hdr"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("call"), "rt_w1d_sslot_hdr"}},
					},
					[]any{alSym("tbl"), alSym("i64"), []any{alSym("call"), "rt_w1d_sslot_table"}},
					[]any{alSym("cur"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("hdr"), 24}},
					[]any{alSym("k"), alSym("i64"), 0},
					[]any{alSym("h"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("tbl"), 0},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), 4096},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("idx"),
									alSym("i64"),
									[]any{alSym("and"), []any{alSym("+"), alSym("cur"), alSym("k")}, 4095},
								},
								[]any{
									alSym("sp"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tbl"), []any{alSym("shl"), alSym("idx"), 7}}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("load-acq"), alSym("i64"), alSym("sp"), 0}, 0},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("seq"), alSym("i64"), []any{alSym("call"), "rt_w1d_sslot_slot_wlock", alSym("sp")}}},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}, 0},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("g"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("hdr"), 16}}},
											[]any{alSym("store"), alSym("i64"), alSym("hdr"), 16, []any{alSym("+"), alSym("g"), 1}},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("hdr"),
												24,
												[]any{alSym("and"), []any{alSym("+"), alSym("idx"), 1}, 4095},
											},
											[]any{alSym("store"), alSym("i64"), alSym("sp"), 8, alSym("n")},
											[]any{
												alSym("memcpy"),
												[]any{alSym("ptr+"), alSym("sp"), 16},
												[]any{alSym("i64->ptr"), alSym("src")},
												alSym("n"),
											},
											[]any{alSym("store-rel"), alSym("i64"), alSym("sp"), 0, alSym("g")},
											[]any{alSym("call-void"), "rt_w1d_sslot_slot_wunlock", alSym("sp"), alSym("seq")},
											[]any{
												alSym("set!"),
												alSym("h"),
												[]any{alSym("or"), []any{alSym("shl"), alSym("g"), 12}, alSym("idx")},
											},
											[]any{alSym("set!"), alSym("k"), 4096},
										},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_w1d_sslot_slot_wunlock", alSym("sp"), alSym("seq")},
											[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
										},
									},
								},
								[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
							},
						},
					},
				},
				[]any{alSym("call-void"), "rt_w1d_sslot_unlock"},
				[]any{alSym("ret"), alSym("h")},
			},
		},
	}
}

// Lock-free seqlock SecretSlot readers (`rt_w1d_sslot_meta_len`, `rt_w1d_sslot_read`) with zero atomic writes.
// local
func xaAirRtW1dSslotRead() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_meta_len",
			[]any{[]any{alSym("h"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<="), alSym("h"), 0}, []any{alSym("ret"), -1}},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("idx"), alSym("i64"), []any{alSym("and"), alSym("h"), 4095}},
					[]any{alSym("gen"), alSym("i64"), []any{alSym("shr"), alSym("h"), 12}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym(">="), alSym("idx"), 4096}, []any{alSym("<="), alSym("gen"), 0}},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("tbl"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("call"), "rt_w1d_sslot_hdr"}},
								8,
							},
						},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("tbl"), 0}, []any{alSym("ret"), -1}},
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
							alSym("impl"),
							[]any{
								alSym("wasm32"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}, alSym("gen")},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 8}}},
										[]any{
											alSym("if"),
											[]any{alSym("and"), []any{alSym(">="), alSym("n"), 1}, []any{alSym("<="), alSym("n"), 96}},
											[]any{alSym("ret"), alSym("n")},
										},
									},
								},
								[]any{alSym("ret"), -1},
							},
							[]any{
								alSym("portable"),
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_multicore_active"}},
											0,
										},
										0,
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}, alSym("gen")},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("ln"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 8}}},
											[]any{
												alSym("if"),
												[]any{alSym("and"), []any{alSym(">="), alSym("ln"), 1}, []any{alSym("<="), alSym("ln"), 96}},
												[]any{alSym("ret"), alSym("ln")},
											},
										},
									},
									[]any{
										alSym("while"),
										[]any{alSym("=="), 1, 1},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("s1"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("sp"), 112}}},
											[]any{
												alSym("if"),
												[]any{alSym("!="), []any{alSym("and"), alSym("s1"), 1}, 0},
												[]any{alSym("progn"), []any{alSym("spin-hint")}, []any{alSym("continue")}},
											},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("n"), alSym("i64"), -1}},
												[]any{
													alSym("if"),
													[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}, alSym("gen")},
													[]any{
														alSym("let"),
														[]any{[]any{alSym("ln"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 8}}},
														[]any{
															alSym("if"),
															[]any{alSym("and"), []any{alSym(">="), alSym("ln"), 1}, []any{alSym("<="), alSym("ln"), 96}},
															[]any{alSym("set!"), alSym("n"), alSym("ln")},
														},
													},
												},
												[]any{
													alSym("impl"),
													[]any{alSym("x86-64"), []any{alSym("progn")}},
													[]any{alSym("portable"), []any{alSym("fence")}},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), []any{alSym("load-acq"), alSym("i64"), alSym("sp"), 112}, alSym("s1")},
													[]any{alSym("ret"), alSym("n")},
												},
											},
										},
									},
								},
								[]any{alSym("ret"), -1},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_read",
			[]any{[]any{alSym("h"), alSym("i64")}, []any{alSym("dst"), alSym("ptr")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<="), alSym("h"), 0}, []any{alSym("ret"), -1}},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("idx"), alSym("i64"), []any{alSym("and"), alSym("h"), 4095}},
					[]any{alSym("gen"), alSym("i64"), []any{alSym("shr"), alSym("h"), 12}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym(">="), alSym("idx"), 4096}, []any{alSym("<="), alSym("gen"), 0}},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("tbl"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("call"), "rt_w1d_sslot_hdr"}},
								8,
							},
						},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("tbl"), 0}, []any{alSym("ret"), -1}},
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
							alSym("impl"),
							[]any{
								alSym("wasm32"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}, alSym("gen")},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 8}}},
										[]any{
											alSym("if"),
											[]any{alSym("and"), []any{alSym(">="), alSym("n"), 1}, []any{alSym("<="), alSym("n"), 96}},
											[]any{
												alSym("progn"),
												[]any{alSym("memcpy"), alSym("dst"), []any{alSym("ptr+"), alSym("sp"), 16}, alSym("n")},
												[]any{alSym("ret"), alSym("n")},
											},
										},
									},
								},
								[]any{alSym("ret"), -1},
							},
							[]any{
								alSym("portable"),
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_multicore_active"}},
											0,
										},
										0,
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}, alSym("gen")},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("ln"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 8}}},
											[]any{
												alSym("if"),
												[]any{alSym("and"), []any{alSym(">="), alSym("ln"), 1}, []any{alSym("<="), alSym("ln"), 96}},
												[]any{
													alSym("progn"),
													[]any{alSym("memcpy"), alSym("dst"), []any{alSym("ptr+"), alSym("sp"), 16}, alSym("ln")},
													[]any{alSym("ret"), alSym("ln")},
												},
											},
										},
									},
									[]any{
										alSym("while"),
										[]any{alSym("=="), 1, 1},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("s1"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("sp"), 112}}},
											[]any{
												alSym("if"),
												[]any{alSym("!="), []any{alSym("and"), alSym("s1"), 1}, 0},
												[]any{alSym("progn"), []any{alSym("spin-hint")}, []any{alSym("continue")}},
											},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("n"), alSym("i64"), -1}},
												[]any{
													alSym("if"),
													[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}, alSym("gen")},
													[]any{
														alSym("let"),
														[]any{[]any{alSym("ln"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 8}}},
														[]any{
															alSym("if"),
															[]any{alSym("and"), []any{alSym(">="), alSym("ln"), 1}, []any{alSym("<="), alSym("ln"), 96}},
															[]any{
																alSym("progn"),
																[]any{alSym("memcpy"), alSym("dst"), []any{alSym("ptr+"), alSym("sp"), 16}, alSym("ln")},
																[]any{alSym("set!"), alSym("n"), alSym("ln")},
															},
														},
													},
												},
												[]any{
													alSym("impl"),
													[]any{alSym("x86-64"), []any{alSym("progn")}},
													[]any{alSym("portable"), []any{alSym("fence")}},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), []any{alSym("load-acq"), alSym("i64"), alSym("sp"), 112}, alSym("s1")},
													[]any{alSym("ret"), alSym("n")},
												},
												[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("dst"), 96},
											},
										},
									},
								},
								[]any{alSym("ret"), -1},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_borrow",
			[]any{
				[]any{alSym("h"), alSym("i64")},
				[]any{alSym("want"), alSym("i64")},
				[]any{alSym("kbuf"), alSym("ptr")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<="), alSym("h"), 0}, []any{alSym("ret"), 0}},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tbl"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("call"), "rt_w1d_sslot_hdr"}},
							8,
						},
					},
					[]any{alSym("mc"), alSym("i64"), 0},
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
					[]any{alSym("=="), alSym("mc"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("tbl"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("sp"),
										alSym("ptr"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("+"), alSym("tbl"), []any{alSym("shl"), []any{alSym("and"), alSym("h"), 4095}, 7}},
										},
									},
									[]any{alSym("gen"), alSym("i64"), []any{alSym("shr"), alSym("h"), 12}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym(">"), alSym("gen"), 0},
										[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}, alSym("gen")},
										[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("sp"), 8}, alSym("want")},
									},
									[]any{alSym("ret"), []any{alSym("+"), []any{alSym("ptr->i64"), alSym("sp")}, 16}},
								},
							},
						},
						[]any{alSym("ret"), 0},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{alSym("call"), "rt_w1d_sslot_read", alSym("h"), alSym("kbuf")},
					alSym("want"),
				},
				[]any{alSym("ret"), []any{alSym("ptr->i64"), alSym("kbuf")}},
			},
			[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("kbuf"), 96},
			[]any{alSym("ret"), 0},
		},
	}
}

// Raw-pointer HMAC helper for SecretSlot SHA-256/384/512 (isolated shard for Phase 0 function caps).
// local
func xaAirRtW1dSslotHmacCore() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_hmac_raw",
			[]any{
				[]any{alSym("alg"), alSym("i64")},
				[]any{alSym("kp"), alSym("i64")},
				[]any{alSym("klen"), alSym("i64")},
				[]any{alSym("mp"), alSym("i64")},
				[]any{alSym("mlen"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("alg"), 1},
				[]any{
					alSym("progn"),
					[]any{
						alSym("call-void"),
						"rt_hmac_sha256_raw",
						alSym("kp"),
						alSym("klen"),
						alSym("mp"),
						alSym("mlen"),
						alSym("op"),
					},
					[]any{alSym("ret"), 32},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("olen"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), alSym("alg"), 2}, 48, 64},
					},
					[]any{alSym("kblk"), alSym("ptr"), []any{alSym("alloca"), 128}},
					[]any{alSym("ipad"), alSym("ptr"), []any{alSym("alloca"), 128}},
					[]any{alSym("opad"), alSym("ptr"), []any{alSym("alloca"), 128}},
					[]any{alSym("inner"), alSym("ptr"), []any{alSym("alloca"), 64}},
					[]any{alSym("obuf"), alSym("ptr"), []any{alSym("alloca"), 192}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{alSym("memset"), alSym("kblk"), []any{alSym("trunc"), alSym("i8"), 0}, 128},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("klen"), 128},
					[]any{
						alSym("call-void"),
						"rt_w1d_sha512_raw",
						alSym("kp"),
						alSym("klen"),
						[]any{alSym("ptr->i64"), alSym("kblk")},
						alSym("olen"),
					},
					[]any{alSym("memcpy"), alSym("kblk"), []any{alSym("i64->ptr"), alSym("kp")}, alSym("klen")},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 128},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("b"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("kblk"), alSym("i")}},
							},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("ipad"),
							alSym("i"),
							[]any{alSym("trunc"), alSym("i8"), []any{alSym("xor"), alSym("b"), 54}},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("opad"),
							alSym("i"),
							[]any{alSym("trunc"), alSym("i8"), []any{alSym("xor"), alSym("b"), 92}},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("ilen"), alSym("i64"), []any{alSym("+"), 128, alSym("mlen")}},
						[]any{
							alSym("ibuf"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("ilen"), 512},
								[]any{alSym("ptr->i64"), []any{alSym("alloca"), 512}},
								[]any{
									alSym("call"),
									"rt_pal_mmap_anon",
									[]any{alSym("and"), []any{alSym("+"), alSym("ilen"), 4095}, -4096},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<="), alSym("ibuf"), 0},
							[]any{alSym("u>"), alSym("ibuf"), -4096},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("kblk"), 128},
							[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("ipad"), 128},
							[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("opad"), 128},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{alSym("memcpy"), []any{alSym("i64->ptr"), alSym("ibuf")}, alSym("ipad"), 128},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("mlen"), 0},
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ibuf"), 128}},
							[]any{alSym("i64->ptr"), alSym("mp")},
							alSym("mlen"),
						},
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_sha512_raw",
						alSym("ibuf"),
						alSym("ilen"),
						[]any{alSym("ptr->i64"), alSym("inner")},
						alSym("olen"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_aead_zero_buf",
						[]any{alSym("i64->ptr"), alSym("ibuf")},
						[]any{alSym("and"), []any{alSym("+"), alSym("ilen"), 7}, -8},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("ilen"), 512},
						[]any{
							alSym("call"),
							"rt_pal_munmap",
							alSym("ibuf"),
							[]any{alSym("and"), []any{alSym("+"), alSym("ilen"), 4095}, -4096},
						},
					},
				},
				[]any{alSym("memcpy"), alSym("obuf"), alSym("opad"), 128},
				[]any{alSym("memcpy"), []any{alSym("ptr+"), alSym("obuf"), 128}, alSym("inner"), alSym("olen")},
				[]any{
					alSym("call-void"),
					"rt_w1d_sha512_raw",
					[]any{alSym("ptr->i64"), alSym("obuf")},
					[]any{alSym("+"), 128, alSym("olen")},
					alSym("op"),
					alSym("olen"),
				},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("kblk"), 128},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("ipad"), 128},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("opad"), 128},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("inner"), 64},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("obuf"), 192},
				[]any{alSym("ret"), alSym("olen")},
			},
		},
	}
}

// local
func xaAirRtW1dSslotBuiltins() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_secret_slot_from_bytes",
			[]any{[]any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 2}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<"), alSym("n"), 1}, []any{alSym(">"), alSym("n"), 96}},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("h"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_w1d_sslot_alloc_copy",
									[]any{alSym("+"), []any{alSym("-"), alSym("ws"), 2}, 16},
									alSym("n"),
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("h"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("h"), 3}}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_secret_slot_from_ffi",
			[]any{[]any{alSym("pv"), alSym("val")}, []any{alSym("nv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("nv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("p"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<"), alSym("n"), 1}, []any{alSym(">"), alSym("n"), 96}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("n")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("h"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1d_sslot_alloc_copy", alSym("p"), alSym("n")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("h"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("h"), 3}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_secret_slot_random",
			[]any{[]any{alSym("nv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("nv")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wn"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("sar"), alSym("wn"), 3}}},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<"), alSym("n"), 1}, []any{alSym(">"), alSym("n"), 96}},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("buf"), alSym("ptr"), []any{alSym("alloca"), 96}},
							[]any{alSym("off"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("off"), alSym("n")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("got"),
										alSym("i64"),
										[]any{
											alSym("sys"),
											alSym("getrandom"),
											[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("buf")}, alSym("off")},
											[]any{alSym("-"), alSym("n"), alSym("off")},
											0,
										},
									},
								},
								[]any{alSym("if"), []any{alSym("=="), alSym("got"), -4}, []any{alSym("continue")}},
								[]any{
									alSym("if"),
									[]any{alSym("<="), alSym("got"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("buf"), 96},
										[]any{alSym("call-void"), "rt_w1s_io_err"},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("got")}},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("h"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1d_sslot_alloc_copy",
										[]any{alSym("ptr->i64"), alSym("buf")},
										alSym("n"),
									},
								},
							},
							[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("buf"), 96},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("h"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("h"), 3}}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_secret_slot_len",
			[]any{[]any{alSym("hv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wh"), alSym("i64"), []any{alSym("val->i64"), alSym("hv")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wh"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1d_sslot_meta_len", []any{alSym("sar"), alSym("wh"), 3}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<"), alSym("n"), 1}, []any{alSym(">"), alSym("n"), 96}},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("n"), 3}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_secret_slot_live_p",
			[]any{[]any{alSym("hv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wh"), alSym("i64"), []any{alSym("val->i64"), alSym("hv")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wh"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym(">"),
						[]any{alSym("call"), "rt_w1d_sslot_meta_len", []any{alSym("sar"), alSym("wh"), 3}},
						0,
					},
					[]any{alSym("ret"), []any{alSym("true")}},
					[]any{alSym("ret"), []any{nil}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_secret_slot_slice",
			[]any{
				[]any{alSym("hv"), alSym("val")},
				[]any{alSym("offv"), alSym("val")},
				[]any{alSym("nv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wh"), alSym("i64"), []any{alSym("val->i64"), alSym("hv")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("offv")}},
					[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("nv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wh"), 7}, 0},
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wo"), 7}, 0},
							[]any{alSym("!="), []any{alSym("and"), alSym("wn"), 7}, 0},
						},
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
						[]any{alSym("off"), alSym("i64"), []any{alSym("sar"), alSym("wo"), 3}},
						[]any{alSym("n"), alSym("i64"), []any{alSym("sar"), alSym("wn"), 3}},
						[]any{alSym("tmp"), alSym("ptr"), []any{alSym("alloca"), 96}},
						[]any{
							alSym("sn"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1d_sslot_read", []any{alSym("sar"), alSym("wh"), 3}, alSym("tmp")},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("sn"), 1},
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("off"), 0},
								[]any{
									alSym("or"),
									[]any{alSym("<"), alSym("n"), 1},
									[]any{
										alSym("or"),
										[]any{alSym(">"), alSym("off"), alSym("sn")},
										[]any{alSym(">"), alSym("n"), []any{alSym("-"), alSym("sn"), alSym("off")}},
									},
								},
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("tmp"), 96},
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nh"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_w1d_sslot_alloc_copy",
									[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("tmp")}, alSym("off")},
									alSym("n"),
								},
							},
						},
						[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("tmp"), 96},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("nh"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("nh"), 3}}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_secret_slot_concat",
			[]any{[]any{alSym("h1v"), alSym("val")}, []any{alSym("h2v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("w1"), alSym("i64"), []any{alSym("val->i64"), alSym("h1v")}},
					[]any{alSym("w2"), alSym("i64"), []any{alSym("val->i64"), alSym("h2v")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("w1"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("w2"), 7}, 0},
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
						[]any{alSym("b1"), alSym("ptr"), []any{alSym("alloca"), 96}},
						[]any{alSym("b2"), alSym("ptr"), []any{alSym("alloca"), 96}},
						[]any{
							alSym("n1"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1d_sslot_read", []any{alSym("sar"), alSym("w1"), 3}, alSym("b1")},
						},
						[]any{
							alSym("n2"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1d_sslot_read", []any{alSym("sar"), alSym("w2"), 3}, alSym("b2")},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("n1"), 1},
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("n2"), 1},
								[]any{alSym(">"), []any{alSym("+"), alSym("n1"), alSym("n2")}, 96},
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("b1"), 96},
							[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("b2"), 96},
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{alSym("memcpy"), []any{alSym("ptr+"), alSym("b1"), alSym("n1")}, alSym("b2"), alSym("n2")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nh"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_w1d_sslot_alloc_copy",
									[]any{alSym("ptr->i64"), alSym("b1")},
									[]any{alSym("+"), alSym("n1"), alSym("n2")},
								},
							},
						},
						[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("b1"), 96},
						[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("b2"), 96},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("nh"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("nh"), 3}}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_secret_slot_wipe",
			[]any{[]any{alSym("hv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wh"), alSym("i64"), []any{alSym("val->i64"), alSym("hv")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wh"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("h"), alSym("i64"), []any{alSym("sar"), alSym("wh"), 3}},
						[]any{alSym("idx"), alSym("i64"), []any{alSym("and"), alSym("h"), 4095}},
						[]any{alSym("gen"), alSym("i64"), []any{alSym("shr"), alSym("h"), 12}},
						[]any{alSym("wiped"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym(">"), alSym("h"), 0},
							[]any{alSym("<"), alSym("idx"), 4096},
							[]any{alSym(">"), alSym("gen"), 0},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("hdr"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("call"), "rt_w1d_sslot_hdr"}},
								},
								[]any{alSym("tbl"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("hdr"), 8}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("tbl"), 0},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("sp"),
											alSym("ptr"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tbl"), []any{alSym("shl"), alSym("idx"), 7}}},
										},
										[]any{alSym("seq"), alSym("i64"), []any{alSym("call"), "rt_w1d_sslot_slot_wlock", alSym("sp")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}, alSym("gen")},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", []any{alSym("ptr+"), alSym("sp"), 16}, 96},
											[]any{alSym("store-rel"), alSym("i64"), alSym("sp"), 8, 0},
											[]any{alSym("store-rel"), alSym("i64"), alSym("sp"), 0, 0},
											[]any{alSym("fence")},
											[]any{alSym("set!"), alSym("wiped"), 1},
										},
									},
									[]any{alSym("call-void"), "rt_w1d_sslot_slot_wunlock", alSym("sp"), alSym("seq")},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("ctbl"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("hdr"), 32}},
									[]any{alSym("smask"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("hdr"), 40}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym("!="), alSym("ctbl"), 0}, []any{alSym("!="), alSym("smask"), 0}},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("sh"), alSym("i64"), 0}},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("sh"), 16},
											[]any{
												alSym("if"),
												[]any{alSym("!="), []any{alSym("and"), alSym("smask"), []any{alSym("shl"), 1, alSym("sh")}}, 0},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("sbase"),
															alSym("i64"),
															[]any{alSym("+"), alSym("ctbl"), []any{alSym("shl"), alSym("sh"), 15}},
														},
														[]any{alSym("k"), alSym("i64"), 0},
													},
													[]any{
														alSym("while"),
														[]any{alSym("<"), alSym("k"), 16},
														[]any{
															alSym("let"),
															[]any{
																[]any{
																	alSym("ep"),
																	alSym("ptr"),
																	[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sbase"), []any{alSym("shl"), alSym("k"), 11}}},
																},
															},
															[]any{alSym("call-void"), "rt_w1d_sslot_ent_lock", alSym("ep")},
															[]any{
																alSym("if"),
																[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("ep"), 0}, alSym("h")},
																[]any{
																	alSym("progn"),
																	[]any{alSym("store-rel"), alSym("i64"), alSym("ep"), 0, 0},
																	[]any{alSym("store-rel"), alSym("i64"), alSym("ep"), 16, 0},
																	[]any{
																		alSym("if"),
																		[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("ep"), 32}, 0},
																		[]any{alSym("call-void"), "rt_w1d_sslot_ent_zero", alSym("ep")},
																	},
																},
															},
															[]any{alSym("call-void"), "rt_w1d_sslot_ent_unlock", alSym("ep")},
														},
														[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
													},
												},
											},
											[]any{alSym("set!"), alSym("sh"), []any{alSym("+"), alSym("sh"), 1}},
										},
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("wiped"), 1},
						[]any{alSym("ret"), []any{alSym("true")}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
			},
		},
	}
}

// Per-entry lock/zero/shard helpers for the 16-shard MADV_DONTDUMP | MADV_WIPEONFORK AES-GCM/TLS1.3 cache.
// local
func xaAirRtW1dSslotGcmSync() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_shard",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("wasm32"), []any{alSym("ret"), 0}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{[]any{alSym("b"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
						[]any{
							alSym("ret"),
							[]any{
								alSym("and"),
								[]any{alSym("+"), []any{alSym("shr"), alSym("b"), 14}, []any{alSym("shr"), alSym("b"), 18}},
								15,
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_mark_shard",
			[]any{[]any{alSym("sh"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("hdr"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("call"), "rt_w1d_sslot_hdr"}},
					},
					[]any{alSym("bit"), alSym("i64"), []any{alSym("shl"), 1, alSym("sh")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("and"), []any{alSym("load-acq"), alSym("i64"), alSym("hdr"), 40}, alSym("bit")},
						0,
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("impl"),
					[]any{
						alSym("wasm32"),
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("hdr"),
							40,
							[]any{alSym("or"), []any{alSym("load"), alSym("i64"), alSym("hdr"), 40}, alSym("bit")},
						},
					},
					[]any{
						alSym("portable"),
						[]any{
							alSym("while"),
							[]any{alSym("=="), 1, 1},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("cur"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("hdr"), 40}}},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("cur"), alSym("bit")}, 0},
									[]any{alSym("break")},
								},
								[]any{
									alSym("let-mv"),
									[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
									[]any{
										alSym("cas"),
										alSym("i64"),
										alSym("hdr"),
										40,
										alSym("cur"),
										[]any{alSym("or"), alSym("cur"), alSym("bit")},
									},
									[]any{
										alSym("if"),
										alSym("ok"),
										[]any{alSym("progn"), []any{alSym("fence")}, []any{alSym("break")}},
									},
								},
							},
							[]any{alSym("spin-hint")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_ent_lock",
			[]any{[]any{alSym("e"), alSym("ptr")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("wasm32"), []any{alSym("ret")}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_multicore_active"}},
								0,
							},
							0,
						},
						[]any{alSym("ret")},
					},
					[]any{
						alSym("while"),
						[]any{alSym("=="), 1, 1},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
							[]any{alSym("cas"), alSym("i64"), alSym("e"), 56, 0, 1},
							[]any{alSym("if"), alSym("ok"), []any{alSym("break")}},
						},
						[]any{alSym("spin-hint")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_ent_unlock",
			[]any{[]any{alSym("e"), alSym("ptr")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("wasm32"), []any{alSym("ret")}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_multicore_active"}},
								0,
							},
							0,
						},
						[]any{alSym("ret")},
					},
					[]any{alSym("store-rel"), alSym("i64"), alSym("e"), 56, 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_ent_zero",
			[]any{[]any{alSym("e"), alSym("ptr")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("e"), 56},
			[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", []any{alSym("ptr+"), alSym("e"), 64}, 1984},
			[]any{alSym("fence")},
		},
	}
}

// Pre-expanded 16-shard MADV_DONTDUMP | MADV_WIPEONFORK AES-GCM cache table + release + exact byte-length wipe.
// local
func xaAirRtW1dSslotGcmCache() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_gcm_has_cache",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("x86-64"), []any{alSym("ret"), 1}},
				[]any{alSym("aarch64"), []any{alSym("ret"), 1}},
				[]any{alSym("portable"), []any{alSym("ret"), 0}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_zero_bytes",
			[]any{[]any{alSym("p"), alSym("ptr")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("n8"), alSym("i64"), []any{alSym("and"), alSym("n"), -8}},
					[]any{alSym("base"), alSym("i64"), []any{alSym("ptr->i64"), alSym("p")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("n8"), 0},
					[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("p"), alSym("n8")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("i"), alSym("i64"), alSym("n8")}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("n")},
						[]any{
							alSym("store-rel"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), alSym("i")}},
							0,
							[]any{alSym("trunc"), alSym("i8"), 0},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("fence")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_gcm_table",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("hdr"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("call"), "rt_w1d_sslot_hdr"}},
					},
					[]any{alSym("ctbl"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("hdr"), 32}},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("ctbl"), 0}, []any{alSym("ret"), alSym("ctbl")}},
				[]any{alSym("call-void"), "rt_w1d_sslot_lock"},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("c2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("hdr"), 32}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("c2"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1d_sslot_unlock"},
							[]any{alSym("ret"), alSym("c2")},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("m"), alSym("i64"), []any{alSym("call"), "rt_pal_mmap_anon", 524288}}},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_w1d_sslot_unlock"}, []any{alSym("ret"), 0}},
						},
						[]any{alSym("call"), "rt_pal_madvise", alSym("m"), 524288, 16},
						[]any{alSym("call"), "rt_pal_madvise", alSym("m"), 524288, 18},
						[]any{alSym("store-rel"), alSym("i64"), alSym("hdr"), 32, alSym("m")},
						[]any{alSym("call-void"), "rt_w1d_sslot_unlock"},
						[]any{alSym("ret"), alSym("m")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_gcm_release",
			[]any{[]any{alSym("ep"), alSym("i64")}, []any{alSym("mode"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("=="), alSym("ep"), 0}, []any{alSym("ret")}},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("e"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ep")}}},
				[]any{alSym("call-void"), "rt_w1d_sslot_ent_lock", alSym("e")},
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
						[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("e"), 0}, 0},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("u"), 0},
							[]any{alSym("call-void"), "rt_w1d_sslot_ent_zero", alSym("e")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("mode"), 1},
							[]any{alSym("store-rel"), alSym("i64"), alSym("e"), 16, 2},
						},
					},
				},
				[]any{alSym("call-void"), "rt_w1d_sslot_ent_unlock", alSym("e")},
			},
		},
	}
}

// Sharded zero-global-lock AES-GCM cache acquisition (`rt_w1d_sslot_gcm_acquire`).
// local
func xaAirRtW1dSslotGcmAcq() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_gcm_acquire",
			[]any{
				[]any{alSym("h"), alSym("i64")},
				[]any{alSym("alg"), alSym("i64")},
				[]any{alSym("fl"), alSym("i64")},
				[]any{alSym("kbuf"), alSym("ptr")},
				[]any{alSym("info"), alSym("ptr")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("store"), alSym("i64"), alSym("info"), 0, 0},
			[]any{alSym("store"), alSym("i64"), alSym("info"), 8, 0},
			[]any{alSym("if"), []any{alSym("<="), alSym("h"), 0}, []any{alSym("ret"), -1}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("wantk"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("alg"), 1}, []any{alSym("=="), alSym("alg"), 5}},
							16,
							32,
						},
					},
					[]any{alSym("idx"), alSym("i64"), []any{alSym("and"), alSym("h"), 4095}},
					[]any{alSym("gen"), alSym("i64"), []any{alSym("shr"), alSym("h"), 12}},
					[]any{
						alSym("hdr"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("call"), "rt_w1d_sslot_hdr"}},
					},
					[]any{alSym("tbl"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("hdr"), 8}},
					[]any{alSym("hasc"), alSym("i64"), 0},
				},
				[]any{
					alSym("impl"),
					[]any{alSym("x86-64"), []any{alSym("set!"), alSym("hasc"), 1}},
					[]any{
						alSym("aarch64"),
						[]any{alSym("if"), []any{alSym("!="), alSym("alg"), 5}, []any{alSym("set!"), alSym("hasc"), 1}},
					},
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
							[]any{alSym("!="), alSym("hasc"), 0},
							[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 2}, 0},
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
																	[]any{alSym("+"), []any{alSym("+"), alSym("h"), alSym("alg")}, alSym("k")},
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
															[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("e"), 8}, alSym("alg")},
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
																[]any{alSym("ret"), alSym("wantk")},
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
																		[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("e"), 8}, alSym("alg")},
																		[]any{
																			alSym("and"),
																			[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("e"), 24}, alSym("fl")},
																			[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("e"), 16}, 2},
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
																		[]any{alSym("ret"), alSym("wantk")},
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
											[]any{alSym("!="), []any{alSym("call"), "rt_w1d_sslot_meta_len", alSym("h")}, alSym("wantk")},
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
																	[]any{alSym("+"), []any{alSym("+"), alSym("h"), alSym("alg")}, alSym("k")},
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
																		[]any{alSym("call"), "rt_w1d_sslot_read", alSym("h"), alSym("kbuf")},
																	},
																},
																[]any{
																	alSym("if"),
																	[]any{
																		alSym("and"),
																		[]any{alSym("=="), alSym("got"), alSym("wantk")},
																		[]any{alSym("=="), []any{alSym("load-acq"), alSym("i64"), alSym("sp"), 0}, alSym("gen")},
																	},
																	[]any{
																		alSym("progn"),
																		[]any{
																			alSym("if"),
																			[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("e"), 16}, 0},
																			[]any{alSym("call-void"), "rt_w1d_sslot_ent_zero", alSym("e")},
																		},
																		[]any{alSym("store"), alSym("i64"), alSym("e"), 8, alSym("alg")},
																		[]any{alSym("store"), alSym("i64"), alSym("e"), 24, alSym("fl")},
																		[]any{alSym("store"), alSym("i64"), alSym("e"), 32, 1},
																		[]any{alSym("store-rel"), alSym("i64"), alSym("e"), 16, 1},
																		[]any{alSym("store-rel"), alSym("i64"), alSym("e"), 0, alSym("h")},
																		[]any{alSym("call-void"), "rt_w1d_sslot_ent_unlock", alSym("e")},
																		[]any{alSym("store"), alSym("i64"), alSym("info"), 0, alSym("ep")},
																		[]any{alSym("store"), alSym("i64"), alSym("info"), 8, 1},
																		[]any{alSym("ret"), alSym("wantk")},
																	},
																	[]any{
																		alSym("progn"),
																		[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("kbuf"), 96},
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
								alSym("got"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w1d_sslot_read", alSym("h"), alSym("kbuf")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("got"), alSym("wantk")},
							[]any{alSym("ret"), alSym("wantk")},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("kbuf"), 96},
								[]any{alSym("ret"), -1},
							},
						},
					},
				},
			},
		},
	}
}

// Shared zero-GC AEAD executor for SecretSlot (algs 1..4) and both str-returning and FBIP u8-vec-into entrypoints.
// local
func xaAirRtW1dSslotAead() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_aead_exec",
			[]any{
				[]any{alSym("alg"), alSym("i64")},
				[]any{alSym("h"), alSym("i64")},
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
			[]any{alSym("attrs"), alSym("noguard"), alSym("noinline")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("kbuf"), alSym("ptr"), []any{alSym("alloca"), 96}}},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("alg"), 1}, []any{alSym("=="), alSym("alg"), 2}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1d_aead_hw_flags"}},
							[]any{alSym("info"), alSym("ptr"), []any{alSym("alloca"), 16}},
							[]any{
								alSym("klen"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_w1d_sslot_gcm_acquire",
									alSym("h"),
									alSym("alg"),
									alSym("fl"),
									alSym("kbuf"),
									alSym("info"),
								},
							},
						},
						[]any{alSym("if"), []any{alSym("<"), alSym("klen"), 0}, []any{alSym("ret"), -1}},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("cep"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("info"), 0}},
								[]any{alSym("cmode"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("info"), 8}},
								[]any{alSym("ctx"), alSym("ptr"), []any{alSym("alloca"), 112}},
							},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 0, []any{alSym("ptr->i64"), alSym("kbuf")}},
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
								alSym("let"),
								[]any{
									[]any{
										alSym("ok"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 2}, 0},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("alg"), 1},
												[]any{alSym("call"), "rt_aead_aes128_gcm_hw", []any{alSym("ptr->i64"), alSym("ctx")}},
												[]any{alSym("call"), "rt_aead_aes256_gcm_hw", []any{alSym("ptr->i64"), alSym("ctx")}},
											},
											[]any{
												alSym("call"),
												"rt_w1d_aes_gcm_sw",
												alSym("ctx"),
												[]any{alSym("if"), []any{alSym("=="), alSym("alg"), 1}, 10, 14},
											},
										},
									},
									[]any{alSym("mc"), alSym("i64"), 0},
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
									[]any{alSym("call-void"), "rt_w1d_sslot_gcm_release", alSym("cep"), alSym("cmode")},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("cmode"), 2},
									[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("kbuf"), 32},
								},
								[]any{alSym("ret"), alSym("ok")},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("kp"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1d_sslot_borrow", alSym("h"), 32, alSym("kbuf")},
						},
						[]any{alSym("ok"), alSym("i64"), 0},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("kp"), 0}, []any{alSym("ret"), -1}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("alg"), 3},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("otk"), alSym("ptr"), []any{alSym("alloca"), 64}},
								[]any{alSym("tried"), alSym("i64"), 0},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1d_aead_hw_flags"}, 68}, 0},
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
										alSym("set!"),
										alSym("ok"),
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
									[]any{alSym("set!"), alSym("tried"), 1},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("tried"), 0},
								[]any{alSym("call-void"), "rt_w1d_chacha20_block_sw", alSym("kp"), alSym("np"), 0, alSym("otk")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("tried"), 0},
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
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("tried"), 0},
								[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("otk"), 64},
							},
						},
						[]any{
							alSym("set!"),
							alSym("ok"),
							[]any{
								alSym("call"),
								"rt_w1d_aes256_gcm_siv_run",
								alSym("kp"),
								alSym("np"),
								alSym("ap"),
								alSym("alen"),
								alSym("ip"),
								alSym("plen"),
								alSym("op"),
								alSym("tagp"),
								alSym("isdec"),
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("kp"), []any{alSym("ptr->i64"), alSym("kbuf")}},
						[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("kbuf"), 32},
					},
					[]any{alSym("ret"), alSym("ok")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_secret_slot_aead_seal",
			[]any{
				[]any{alSym("algv"), alSym("val")},
				[]any{alSym("hv"), alSym("val")},
				[]any{alSym("nonce"), alSym("val")},
				[]any{alSym("aad"), alSym("val")},
				[]any{alSym("pt"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa0"), alSym("i64"), []any{alSym("val->i64"), alSym("algv")}},
					[]any{alSym("wh"), alSym("i64"), []any{alSym("val->i64"), alSym("hv")}},
					[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("nonce")}},
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("aad")}},
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pt")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wa0"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("wh"), 7}, 0},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wn"), 7}, 2},
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wa"), 7}, 2},
							[]any{alSym("!="), []any{alSym("and"), alSym("wp"), 7}, 2},
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("alg"), alSym("i64"), []any{alSym("sar"), alSym("wa0"), 3}},
						[]any{alSym("h"), alSym("i64"), []any{alSym("sar"), alSym("wh"), 3}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<"), alSym("alg"), 1}, []any{alSym(">"), alSym("alg"), 4}},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wn"), 2}},
								8,
							},
							12,
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_bad_nonce"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("alen"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 2}},
									8,
								},
							},
							[]any{
								alSym("plen"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wp"), 2}},
									8,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym(">"), alSym("plen"), 68719476704},
								[]any{alSym(">"), alSym("alen"), 68719476736},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_too_long"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("call-void"),
								"rt_w1d_sb_charge",
								[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("+"), alSym("alen"), alSym("plen")}, 4}},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("out"),
									alSym("val"),
									[]any{alSym("call"), "rt_str_alloc", []any{alSym("+"), alSym("plen"), 16}},
								},
								[]any{
									alSym("op"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
								},
								[]any{
									alSym("rc"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1d_sslot_aead_exec",
										alSym("alg"),
										alSym("h"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("nonce")}, 2}, 16},
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("aad")}, 2}, 16},
										alSym("alen"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pt")}, 2}, 16},
										alSym("plen"),
										alSym("op"),
										[]any{alSym("+"), alSym("op"), alSym("plen")},
										0,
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
							[]any{alSym("ret"), alSym("out")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_secret_slot_aead_open",
			[]any{
				[]any{alSym("algv"), alSym("val")},
				[]any{alSym("hv"), alSym("val")},
				[]any{alSym("nonce"), alSym("val")},
				[]any{alSym("aad"), alSym("val")},
				[]any{alSym("ct"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa0"), alSym("i64"), []any{alSym("val->i64"), alSym("algv")}},
					[]any{alSym("wh"), alSym("i64"), []any{alSym("val->i64"), alSym("hv")}},
					[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("nonce")}},
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("aad")}},
					[]any{alSym("wc"), alSym("i64"), []any{alSym("val->i64"), alSym("ct")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wa0"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("wh"), 7}, 0},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wn"), 7}, 2},
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wa"), 7}, 2},
							[]any{alSym("!="), []any{alSym("and"), alSym("wc"), 7}, 2},
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("alg"), alSym("i64"), []any{alSym("sar"), alSym("wa0"), 3}},
						[]any{alSym("h"), alSym("i64"), []any{alSym("sar"), alSym("wh"), 3}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<"), alSym("alg"), 1}, []any{alSym(">"), alSym("alg"), 4}},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wn"), 2}},
								8,
							},
							12,
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_bad_nonce"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("alen"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 2}},
									8,
								},
							},
							[]any{
								alSym("clen0"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wc"), 2}},
									8,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("clen0"), 16},
								[]any{alSym(">"), alSym("alen"), 68719476736},
								[]any{alSym(">"), []any{alSym("-"), alSym("clen0"), 16}, 68719476704},
							},
							[]any{alSym("ret"), []any{nil}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("call-void"),
								"rt_w1d_sb_charge",
								[]any{
									alSym("+"),
									1,
									[]any{alSym("shr"), []any{alSym("+"), alSym("alen"), []any{alSym("-"), alSym("clen0"), 16}}, 4},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("clen"), alSym("i64"), []any{alSym("-"), alSym("clen0"), 16}},
								[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("clen")}},
								[]any{
									alSym("cp"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ct")}, 2}, 16},
								},
								[]any{
									alSym("op"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
								},
								[]any{
									alSym("rc"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1d_sslot_aead_exec",
										alSym("alg"),
										alSym("h"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("nonce")}, 2}, 16},
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("aad")}, 2}, 16},
										alSym("alen"),
										alSym("cp"),
										alSym("clen"),
										alSym("op"),
										[]any{alSym("+"), alSym("cp"), alSym("clen")},
										1,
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
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("rc"), 1},
								[]any{alSym("ret"), alSym("out")},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
				},
			},
		},
	}
}

// Pure FBIP `!u8-vec` in-place AEAD builtins (`secret-slot-aead-seal-into` and `secret-slot-aead-open-into`).
// local
func xaAirRtW1dSslotAeadInto() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_aead_into",
			[]any{
				[]any{alSym("affine"), alSym("i64")},
				[]any{alSym("isdec"), alSym("i64")},
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("algv"), alSym("val")},
				[]any{alSym("hv"), alSym("val")},
				[]any{alSym("nonce"), alSym("val")},
				[]any{alSym("aad"), alSym("val")},
				[]any{alSym("src"), alSym("val")},
				[]any{alSym("slenv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
					[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("src")}},
					[]any{alSym("wa0"), alSym("i64"), []any{alSym("val->i64"), alSym("algv")}},
					[]any{alSym("wh"), alSym("i64"), []any{alSym("val->i64"), alSym("hv")}},
					[]any{alSym("wsl"), alSym("i64"), []any{alSym("val->i64"), alSym("slenv")}},
					[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("nonce")}},
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("aad")}},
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
							[]any{alSym("or"), []any{alSym("or"), alSym("wa0"), alSym("wh")}, alSym("wsl")},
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
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wn"), 7}, 2},
						[]any{alSym("!="), []any{alSym("and"), alSym("wa"), 7}, 2},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("alg"), alSym("i64"), []any{alSym("sar"), alSym("wa0"), 3}},
						[]any{alSym("h"), alSym("i64"), []any{alSym("sar"), alSym("wh"), 3}},
						[]any{alSym("slen"), alSym("i64"), []any{alSym("sar"), alSym("wsl"), 3}},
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
							alSym("alen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 2}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<"), alSym("alg"), 1}, []any{alSym(">"), alSym("alg"), 4}},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wn"), 2}},
								8,
							},
							12,
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_bad_nonce"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("slen"), 0},
							[]any{alSym(">"), alSym("slen"), alSym("srclen")},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("=="), alSym("isdec"), 1}, []any{alSym("<"), alSym("slen"), 16}},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("plen"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("isdec"), 0},
									alSym("slen"),
									[]any{alSym("-"), alSym("slen"), 16},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym(">"), alSym("plen"), 68719476704},
								[]any{alSym(">"), alSym("alen"), 68719476736},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_too_long"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("isdec"), 0},
							[]any{
								alSym("if"),
								[]any{alSym(">"), []any{alSym("+"), alSym("plen"), 16}, alSym("dlen")},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("plen"), alSym("dlen")},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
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
								[]any{alSym("=="), alSym("sb"), 2},
								[]any{
									alSym("call-void"),
									"rt_w1d_sb_charge",
									[]any{
										alSym("+"),
										[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("+"), alSym("alen"), alSym("plen")}, 4}},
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
									[]any{alSym("ip"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("src")}, 11}},
									[]any{alSym("op"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("res")}, 11}},
									[]any{
										alSym("tagp"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("isdec"), 0},
											[]any{alSym("+"), alSym("op"), alSym("plen")},
											[]any{alSym("+"), alSym("ip"), alSym("plen")},
										},
									},
									[]any{
										alSym("rc"),
										alSym("i64"),
										[]any{
											alSym("call"),
											"rt_w1d_sslot_aead_exec",
											alSym("alg"),
											alSym("h"),
											[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("nonce")}, 2}, 16},
											[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("aad")}, 2}, 16},
											alSym("alen"),
											alSym("ip"),
											alSym("plen"),
											alSym("op"),
											alSym("tagp"),
											alSym("isdec"),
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
								[]any{alSym("if"), []any{alSym("=="), alSym("isdec"), 0}, []any{alSym("ret"), alSym("res")}},
								[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 1}, []any{alSym("ret"), alSym("res")}},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym(">"), alSym("plen"), 0}, []any{alSym("!="), alSym("alg"), 3}},
									[]any{
										alSym("call-void"),
										"rt_w1d_sslot_zero_bytes",
										[]any{alSym("i64->ptr"), alSym("op")},
										alSym("plen"),
									},
								},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_secret_slot_aead_seal_into",
			[]any{
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("alg"), alSym("val")},
				[]any{alSym("h"), alSym("val")},
				[]any{alSym("nonce"), alSym("val")},
				[]any{alSym("aad"), alSym("val")},
				[]any{alSym("src"), alSym("val")},
				[]any{alSym("slen"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_sslot_aead_into",
				0,
				0,
				alSym("dst"),
				alSym("alg"),
				alSym("h"),
				alSym("nonce"),
				alSym("aad"),
				alSym("src"),
				alSym("slen"),
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_secret_slot_aead_seal_into",
			[]any{
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("alg"), alSym("val")},
				[]any{alSym("h"), alSym("val")},
				[]any{alSym("nonce"), alSym("val")},
				[]any{alSym("aad"), alSym("val")},
				[]any{alSym("src"), alSym("val")},
				[]any{alSym("slen"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_sslot_aead_into",
				1,
				0,
				alSym("dst"),
				alSym("alg"),
				alSym("h"),
				alSym("nonce"),
				alSym("aad"),
				alSym("src"),
				alSym("slen"),
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_secret_slot_aead_open_into",
			[]any{
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("alg"), alSym("val")},
				[]any{alSym("h"), alSym("val")},
				[]any{alSym("nonce"), alSym("val")},
				[]any{alSym("aad"), alSym("val")},
				[]any{alSym("src"), alSym("val")},
				[]any{alSym("slen"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_sslot_aead_into",
				0,
				1,
				alSym("dst"),
				alSym("alg"),
				alSym("h"),
				alSym("nonce"),
				alSym("aad"),
				alSym("src"),
				alSym("slen"),
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_secret_slot_aead_open_into",
			[]any{
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("alg"), alSym("val")},
				[]any{alSym("h"), alSym("val")},
				[]any{alSym("nonce"), alSym("val")},
				[]any{alSym("aad"), alSym("val")},
				[]any{alSym("src"), alSym("val")},
				[]any{alSym("slen"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_sslot_aead_into",
				1,
				1,
				alSym("dst"),
				alSym("alg"),
				alSym("h"),
				alSym("nonce"),
				alSym("aad"),
				alSym("src"),
				alSym("slen"),
			},
		},
	}
}

// Cached RFC 8446 TLS 1.3 record key derivation and MADV_DONTDUMP cache acquisition helpers.
// local
func xaAirRtW1dSslotTls13Core() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_tls13_kdf",
			[]any{
				[]any{alSym("halg"), alSym("i64")},
				[]any{alSym("sec"), alSym("ptr")},
				[]any{alSym("hl"), alSym("i64")},
				[]any{alSym("kl"), alSym("i64")},
				[]any{alSym("kout"), alSym("ptr")},
				[]any{alSym("ivout"), alSym("ptr")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("mbuf"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{alSym("obuf"), alSym("ptr"), []any{alSym("alloca"), 64}},
				},
				[]any{alSym("store"), alSym("i8"), alSym("mbuf"), 0, []any{alSym("trunc"), alSym("i8"), 0}},
				[]any{
					alSym("store"),
					alSym("i8"),
					alSym("mbuf"),
					1,
					[]any{alSym("trunc"), alSym("i8"), alSym("kl")},
				},
				[]any{alSym("store"), alSym("i8"), alSym("mbuf"), 2, []any{alSym("trunc"), alSym("i8"), 9}},
				[]any{alSym("store"), alSym("i8"), alSym("mbuf"), 3, []any{alSym("trunc"), alSym("i8"), 116}},
				[]any{alSym("store"), alSym("i8"), alSym("mbuf"), 4, []any{alSym("trunc"), alSym("i8"), 108}},
				[]any{alSym("store"), alSym("i8"), alSym("mbuf"), 5, []any{alSym("trunc"), alSym("i8"), 115}},
				[]any{alSym("store"), alSym("i8"), alSym("mbuf"), 6, []any{alSym("trunc"), alSym("i8"), 49}},
				[]any{alSym("store"), alSym("i8"), alSym("mbuf"), 7, []any{alSym("trunc"), alSym("i8"), 51}},
				[]any{alSym("store"), alSym("i8"), alSym("mbuf"), 8, []any{alSym("trunc"), alSym("i8"), 32}},
				[]any{alSym("store"), alSym("i8"), alSym("mbuf"), 9, []any{alSym("trunc"), alSym("i8"), 107}},
				[]any{alSym("store"), alSym("i8"), alSym("mbuf"), 10, []any{alSym("trunc"), alSym("i8"), 101}},
				[]any{alSym("store"), alSym("i8"), alSym("mbuf"), 11, []any{alSym("trunc"), alSym("i8"), 121}},
				[]any{alSym("store"), alSym("i8"), alSym("mbuf"), 12, []any{alSym("trunc"), alSym("i8"), 0}},
				[]any{alSym("store"), alSym("i8"), alSym("mbuf"), 13, []any{alSym("trunc"), alSym("i8"), 1}},
				[]any{
					alSym("call"),
					"rt_w1d_sslot_hmac_raw",
					alSym("halg"),
					[]any{alSym("ptr->i64"), alSym("sec")},
					alSym("hl"),
					[]any{alSym("ptr->i64"), alSym("mbuf")},
					14,
					[]any{alSym("ptr->i64"), alSym("obuf")},
				},
				[]any{alSym("memcpy"), alSym("kout"), alSym("obuf"), alSym("kl")},
				[]any{alSym("store"), alSym("i8"), alSym("mbuf"), 1, []any{alSym("trunc"), alSym("i8"), 12}},
				[]any{alSym("store"), alSym("i8"), alSym("mbuf"), 2, []any{alSym("trunc"), alSym("i8"), 8}},
				[]any{alSym("store"), alSym("i8"), alSym("mbuf"), 9, []any{alSym("trunc"), alSym("i8"), 105}},
				[]any{alSym("store"), alSym("i8"), alSym("mbuf"), 10, []any{alSym("trunc"), alSym("i8"), 118}},
				[]any{alSym("store"), alSym("i8"), alSym("mbuf"), 11, []any{alSym("trunc"), alSym("i8"), 0}},
				[]any{alSym("store"), alSym("i8"), alSym("mbuf"), 12, []any{alSym("trunc"), alSym("i8"), 1}},
				[]any{
					alSym("call"),
					"rt_w1d_sslot_hmac_raw",
					alSym("halg"),
					[]any{alSym("ptr->i64"), alSym("sec")},
					alSym("hl"),
					[]any{alSym("ptr->i64"), alSym("mbuf")},
					13,
					[]any{alSym("ptr->i64"), alSym("obuf")},
				},
				[]any{alSym("memcpy"), alSym("ivout"), alSym("obuf"), 12},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("mbuf"), 16},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("obuf"), 64},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_tls13_acquire",
			[]any{
				[]any{alSym("h"), alSym("i64")},
				[]any{alSym("suite"), alSym("i64")},
				[]any{alSym("dir"), alSym("i64")},
				[]any{alSym("fl"), alSym("i64")},
				[]any{alSym("sbuf"), alSym("ptr")},
				[]any{alSym("ivout"), alSym("ptr")},
				[]any{alSym("kbuf"), alSym("ptr")},
				[]any{alSym("info"), alSym("ptr")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("store"), alSym("i64"), alSym("info"), 0, 0},
			[]any{alSym("store"), alSym("i64"), alSym("info"), 8, 0},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("hl"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), alSym("suite"), 2}, 48, 32},
					},
					[]any{alSym("wantp"), alSym("i64"), []any{alSym("shl"), alSym("hl"), 1}},
					[]any{
						alSym("kl"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), alSym("suite"), 1}, 16, 32},
					},
					[]any{
						alSym("calg"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{alSym("if"), []any{alSym("=="), alSym("dir"), 0}, 10, 20},
							alSym("suite"),
						},
					},
					[]any{
						alSym("soff"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), alSym("dir"), 0}, 0, alSym("hl")},
					},
					[]any{
						alSym("gcm_hw"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("or"), []any{alSym("=="), alSym("suite"), 1}, []any{alSym("=="), alSym("suite"), 2}},
								[]any{
									alSym("and"),
									[]any{alSym("!="), []any{alSym("call"), "rt_w1d_sslot_gcm_has_cache"}, 0},
									[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 2}, 0},
								},
							},
							1,
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("call"), "rt_w1d_sslot_meta_len", alSym("h")}, alSym("wantp")},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("idx"), alSym("i64"), []any{alSym("and"), alSym("h"), 4095}},
						[]any{alSym("gen"), alSym("i64"), []any{alSym("shr"), alSym("h"), 12}},
						[]any{
							alSym("hdr"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("call"), "rt_w1d_sslot_hdr"}},
						},
						[]any{alSym("tbl"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("hdr"), 8}},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("tbl"), 0}, []any{alSym("ret"), -1}},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tbl"), []any{alSym("shl"), alSym("idx"), 7}}},
							},
							[]any{alSym("ctbl"), alSym("i64"), []any{alSym("call"), "rt_w1d_sslot_gcm_table"}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("ctbl"), 0},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("sh"), alSym("i64"), []any{alSym("call"), "rt_w1d_sslot_shard"}},
									[]any{
										alSym("sbase"),
										alSym("i64"),
										[]any{alSym("+"), alSym("ctbl"), []any{alSym("shl"), alSym("sh"), 15}},
									},
									[]any{alSym("k"), alSym("i64"), 0},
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
													[]any{alSym("shl"), []any{alSym("and"), []any{alSym("+"), alSym("h"), alSym("k")}, 15}, 11},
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
																[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("e"), 16}, 2},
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
															[]any{alSym("memcpy"), alSym("ivout"), []any{alSym("ptr+"), alSym("e"), 40}, 12},
															[]any{
																alSym("if"),
																[]any{alSym("=="), alSym("gcm_hw"), 0},
																[]any{alSym("memcpy"), alSym("kbuf"), []any{alSym("ptr+"), alSym("e"), 64}, alSym("kl")},
															},
															[]any{alSym("call-void"), "rt_w1d_sslot_ent_unlock", alSym("e")},
															[]any{alSym("store"), alSym("i64"), alSym("info"), 0, alSym("ep")},
															[]any{alSym("store"), alSym("i64"), alSym("info"), 8, 2},
															[]any{alSym("ret"), alSym("hl")},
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
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
								[]any{alSym("call-void"), "rt_w1d_sslot_mark_shard", alSym("sh")},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("pass"), alSym("i64"), 0},
										[]any{alSym("full"), alSym("ptr"), []any{alSym("alloca"), 96}},
									},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("pass"), 2},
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
															[]any{alSym("shl"), []any{alSym("and"), []any{alSym("+"), alSym("h"), alSym("k")}, 15}, 11},
														},
													},
													[]any{alSym("e"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ep")}},
													[]any{alSym("eh0"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("e"), 0}},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("and"),
														[]any{alSym("=="), []any{alSym("load-acq"), alSym("i64"), alSym("e"), 32}, 0},
														[]any{
															alSym("or"),
															[]any{alSym("!="), alSym("pass"), 0},
															[]any{
																alSym("or"),
																[]any{alSym("=="), alSym("eh0"), 0},
																[]any{alSym("!="), alSym("eh0"), alSym("h")},
															},
														},
													},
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
																		[]any{alSym("call"), "rt_w1d_sslot_read", alSym("h"), alSym("full")},
																	},
																},
																[]any{
																	alSym("if"),
																	[]any{
																		alSym("and"),
																		[]any{alSym("=="), alSym("got"), alSym("wantp")},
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
																		[]any{alSym("store-rel"), alSym("i64"), alSym("e"), 16, 1},
																		[]any{alSym("store-rel"), alSym("i64"), alSym("e"), 0, alSym("h")},
																		[]any{
																			alSym("memcpy"),
																			alSym("sbuf"),
																			[]any{alSym("ptr+"), alSym("full"), alSym("soff")},
																			alSym("hl"),
																		},
																		[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("full"), 96},
																		[]any{alSym("call-void"), "rt_w1d_sslot_ent_unlock", alSym("e")},
																		[]any{alSym("store"), alSym("i64"), alSym("info"), 0, alSym("ep")},
																		[]any{alSym("store"), alSym("i64"), alSym("info"), 8, 1},
																		[]any{alSym("ret"), alSym("hl")},
																	},
																	[]any{
																		alSym("progn"),
																		[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("full"), 96},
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
										[]any{alSym("set!"), alSym("pass"), []any{alSym("+"), alSym("pass"), 1}},
									},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("full"), alSym("ptr"), []any{alSym("alloca"), 96}},
								[]any{
									alSym("got"),
									alSym("i64"),
									[]any{alSym("call"), "rt_w1d_sslot_read", alSym("h"), alSym("full")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("got"), alSym("wantp")},
								[]any{
									alSym("progn"),
									[]any{
										alSym("memcpy"),
										alSym("sbuf"),
										[]any{alSym("ptr+"), alSym("full"), alSym("soff")},
										alSym("hl"),
									},
									[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("full"), 96},
									[]any{alSym("ret"), alSym("hl")},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("full"), 96},
									[]any{alSym("ret"), -1},
								},
							},
						},
					},
				},
			},
		},
	}
}

// Cached RFC 8446 TLS 1.3 record AEAD executor and `secret-slot-tls13-{seal,open}` builtin entrypoints.
// local
func xaAirRtW1dSslotTls13Ops() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sslot_tls13_exec",
			[]any{
				[]any{alSym("suite"), alSym("i64")},
				[]any{alSym("h"), alSym("i64")},
				[]any{alSym("dir"), alSym("i64")},
				[]any{alSym("seq"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("alen"), alSym("i64")},
				[]any{alSym("ip"), alSym("i64")},
				[]any{alSym("plen"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
				[]any{alSym("tagp"), alSym("i64")},
				[]any{alSym("isdec"), alSym("i64")},
				[]any{alSym("tail_ict"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noinline")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("hl"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), alSym("suite"), 2}, 48, 32},
					},
					[]any{
						alSym("halg"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), alSym("suite"), 2}, 2, 1},
					},
					[]any{
						alSym("kl"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), alSym("suite"), 1}, 16, 32},
					},
					[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1d_aead_hw_flags"}},
					[]any{
						alSym("gcm_hw"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("or"), []any{alSym("=="), alSym("suite"), 1}, []any{alSym("=="), alSym("suite"), 2}},
								[]any{
									alSym("and"),
									[]any{alSym("!="), []any{alSym("call"), "rt_w1d_sslot_gcm_has_cache"}, 0},
									[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 2}, 0},
								},
							},
							1,
							0,
						},
					},
					[]any{alSym("sbuf"), alSym("ptr"), []any{alSym("alloca"), 48}},
					[]any{alSym("ivbuf"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{alSym("kbuf"), alSym("ptr"), []any{alSym("alloca"), 32}},
					[]any{alSym("nonce"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{alSym("info"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{
						alSym("rc"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_w1d_sslot_tls13_acquire",
							alSym("h"),
							alSym("suite"),
							alSym("dir"),
							alSym("fl"),
							alSym("sbuf"),
							alSym("ivbuf"),
							alSym("kbuf"),
							alSym("info"),
						},
					},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("rc"), 0}, []any{alSym("ret"), -1}},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("cep"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("info"), 0}},
						[]any{alSym("cmode"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("info"), 8}},
						[]any{alSym("ok"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("cmode"), 2},
						[]any{
							alSym("progn"),
							[]any{
								alSym("call-void"),
								"rt_w1d_sslot_tls13_kdf",
								alSym("halg"),
								alSym("sbuf"),
								alSym("hl"),
								alSym("kl"),
								alSym("kbuf"),
								alSym("ivbuf"),
							},
							[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("sbuf"), 48},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("cmode"), 1},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("ce"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cep")}}},
									[]any{alSym("memcpy"), []any{alSym("ptr+"), alSym("ce"), 40}, alSym("ivbuf"), 12},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("gcm_hw"), 0},
										[]any{alSym("memcpy"), []any{alSym("ptr+"), alSym("ce"), 64}, alSym("kbuf"), alSym("kl")},
									},
								},
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("nonce"),
						0,
						[]any{alSym("load"), alSym("i32"), alSym("ivbuf"), 0},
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
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("ivbuf"), 4}},
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("bswap32"),
										[]any{alSym("trunc"), alSym("i32"), []any{alSym("shr"), alSym("seq"), 32}},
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
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("ivbuf"), 8}},
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("bswap32"), []any{alSym("trunc"), alSym("i32"), alSym("seq")}},
								},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("e_ip"), alSym("i64"), alSym("ip")},
							[]any{alSym("e_plen"), alSym("i64"), alSym("plen")},
							[]any{alSym("e_tail"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("tail_ict"), 0},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("gcm_hw"), 1},
								[]any{alSym("set!"), alSym("e_tail"), alSym("tail_ict")},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("plen"), 0},
										[]any{
											alSym("memcpy"),
											[]any{alSym("i64->ptr"), alSym("op")},
											[]any{alSym("i64->ptr"), alSym("ip")},
											alSym("plen"),
										},
									},
									[]any{
										alSym("store"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("op"), alSym("plen")}},
										0,
										[]any{alSym("trunc"), alSym("i8"), []any{alSym("and"), alSym("tail_ict"), 255}},
									},
									[]any{alSym("set!"), alSym("e_ip"), alSym("op")},
									[]any{alSym("set!"), alSym("e_plen"), []any{alSym("+"), alSym("plen"), 1}},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("suite"), 1}, []any{alSym("=="), alSym("suite"), 2}},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("ctx"), alSym("ptr"), []any{alSym("alloca"), 112}}},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 0, []any{alSym("ptr->i64"), alSym("kbuf")}},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 8, []any{alSym("ptr->i64"), alSym("nonce")}},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 16, alSym("ap")},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 24, alSym("alen")},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 32, alSym("e_ip")},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 40, alSym("e_plen")},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 48, alSym("op")},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 56, alSym("tagp")},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 64, alSym("isdec")},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 72, alSym("fl")},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 80, 12},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("ctx"),
									88,
									[]any{alSym("if"), []any{alSym("=="), alSym("gcm_hw"), 1}, alSym("cep"), 0},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("ctx"),
									96,
									[]any{alSym("if"), []any{alSym("=="), alSym("gcm_hw"), 1}, alSym("cmode"), 0},
								},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 104, alSym("e_tail")},
								[]any{
									alSym("set!"),
									alSym("ok"),
									[]any{
										alSym("call"),
										"rt_w1d_aes_gcm_dispatch",
										alSym("ctx"),
										[]any{alSym("if"), []any{alSym("=="), alSym("suite"), 1}, 10, 14},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("kp"), alSym("i64"), []any{alSym("ptr->i64"), alSym("kbuf")}},
									[]any{alSym("np"), alSym("i64"), []any{alSym("ptr->i64"), alSym("nonce")}},
									[]any{alSym("otk"), alSym("ptr"), []any{alSym("alloca"), 64}},
									[]any{alSym("tried"), alSym("i64"), 0},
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
											alSym("set!"),
											alSym("ok"),
											[]any{
												alSym("call"),
												"rt_w1d_cc_aead_hw",
												alSym("ctx"),
												alSym("e_ip"),
												alSym("e_plen"),
												alSym("op"),
												alSym("isdec"),
											},
										},
										[]any{alSym("set!"), alSym("tried"), 1},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("tried"), 0},
									[]any{alSym("call-void"), "rt_w1d_chacha20_block_sw", alSym("kp"), alSym("np"), 0, alSym("otk")},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("tried"), 0},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("isdec"), 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("if"),
												[]any{alSym(">"), alSym("e_plen"), 0},
												[]any{
													alSym("call-void"),
													"rt_w1d_chacha20_xor_sw",
													alSym("kp"),
													alSym("np"),
													1,
													alSym("e_ip"),
													alSym("e_plen"),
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
												alSym("e_plen"),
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
												alSym("e_ip"),
												alSym("e_plen"),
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
														[]any{alSym(">"), alSym("e_plen"), 0},
														[]any{
															alSym("call-void"),
															"rt_w1d_chacha20_xor_sw",
															alSym("kp"),
															alSym("np"),
															1,
															alSym("e_ip"),
															alSym("e_plen"),
															alSym("op"),
														},
													},
													[]any{alSym("set!"), alSym("ok"), 1},
												},
											},
											[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("tag"), 16},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("tried"), 0},
									[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("otk"), 64},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("cep"), 0},
						[]any{alSym("call-void"), "rt_w1d_sslot_gcm_release", alSym("cep"), alSym("cmode")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), alSym("cmode"), 2},
							[]any{alSym("=="), alSym("gcm_hw"), 0},
						},
						[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("kbuf"), 32},
					},
					[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("ivbuf"), 16},
					[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("nonce"), 16},
					[]any{alSym("ret"), alSym("ok")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_secret_slot_tls13_seal",
			[]any{
				[]any{alSym("sv"), alSym("val")},
				[]any{alSym("hv"), alSym("val")},
				[]any{alSym("seqv"), alSym("val")},
				[]any{alSym("ictv"), alSym("val")},
				[]any{alSym("body"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("sv")}},
					[]any{alSym("wh"), alSym("i64"), []any{alSym("val->i64"), alSym("hv")}},
					[]any{alSym("wq"), alSym("i64"), []any{alSym("val->i64"), alSym("seqv")}},
					[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("ictv")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("body")}},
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
								[]any{alSym("or"), alSym("wq"), alSym("wi")},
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
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wb"), 7}, 2},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("suite"), alSym("i64"), []any{alSym("sar"), alSym("ws"), 3}},
						[]any{alSym("h"), alSym("i64"), []any{alSym("sar"), alSym("wh"), 3}},
						[]any{alSym("seq"), alSym("i64"), []any{alSym("sar"), alSym("wq"), 3}},
						[]any{alSym("ict"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
						[]any{
							alSym("plen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 2}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("suite"), 1},
							[]any{alSym(">"), alSym("suite"), 3},
							[]any{alSym("<"), alSym("seq"), 0},
							[]any{alSym("<"), alSym("ict"), 0},
							[]any{alSym(">"), alSym("ict"), 255},
							[]any{alSym(">"), alSym("plen"), 16384},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("+"), alSym("plen"), 6}, 4}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("out"),
								alSym("val"),
								[]any{alSym("call"), "rt_str_alloc", []any{alSym("+"), alSym("plen"), 22}},
							},
							[]any{
								alSym("bp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("body")}, 2}, 16},
							},
							[]any{
								alSym("op"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
							},
							[]any{alSym("wlen"), alSym("i64"), []any{alSym("+"), alSym("plen"), 17}},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("op")},
							0,
							[]any{alSym("trunc"), alSym("i8"), 23},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("op")},
							1,
							[]any{alSym("trunc"), alSym("i8"), 3},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("op")},
							2,
							[]any{alSym("trunc"), alSym("i8"), 3},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("op")},
							3,
							[]any{alSym("trunc"), alSym("i8"), []any{alSym("shr"), alSym("wlen"), 8}},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("op")},
							4,
							[]any{alSym("trunc"), alSym("i8"), []any{alSym("and"), alSym("wlen"), 255}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("rc"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1d_sslot_tls13_exec",
										alSym("suite"),
										alSym("h"),
										0,
										alSym("seq"),
										alSym("op"),
										5,
										alSym("bp"),
										alSym("plen"),
										[]any{alSym("+"), alSym("op"), 5},
										[]any{alSym("+"), alSym("op"), []any{alSym("+"), 6, alSym("plen")}},
										0,
										[]any{alSym("+"), 256, alSym("ict")},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("rc"), 1},
								[]any{
									alSym("progn"),
									[]any{
										alSym("call-void"),
										"rt_w1d_sslot_zero_bytes",
										[]any{alSym("i64->ptr"), alSym("op")},
										[]any{alSym("+"), alSym("plen"), 22},
									},
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{alSym("ret"), alSym("out")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_secret_slot_tls13_open",
			[]any{
				[]any{alSym("sv"), alSym("val")},
				[]any{alSym("hv"), alSym("val")},
				[]any{alSym("seqv"), alSym("val")},
				[]any{alSym("rec"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("sv")}},
					[]any{alSym("wh"), alSym("i64"), []any{alSym("val->i64"), alSym("hv")}},
					[]any{alSym("wq"), alSym("i64"), []any{alSym("val->i64"), alSym("seqv")}},
					[]any{alSym("wr"), alSym("i64"), []any{alSym("val->i64"), alSym("rec")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("or"), []any{alSym("or"), alSym("ws"), alSym("wh")}, alSym("wq")},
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
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wr"), 7}, 2},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("suite"), alSym("i64"), []any{alSym("sar"), alSym("ws"), 3}},
						[]any{alSym("h"), alSym("i64"), []any{alSym("sar"), alSym("wh"), 3}},
						[]any{alSym("seq"), alSym("i64"), []any{alSym("sar"), alSym("wq"), 3}},
						[]any{
							alSym("rlen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wr"), 2}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("suite"), 1},
							[]any{alSym(">"), alSym("suite"), 3},
							[]any{alSym("<"), alSym("seq"), 0},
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
							[]any{alSym("<"), alSym("rlen"), 22},
							[]any{alSym(">"), alSym("rlen"), 16645},
						},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("clen"), alSym("i64"), []any{alSym("-"), alSym("rlen"), 21}}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("call-void"),
								"rt_w1d_sb_charge",
								[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("+"), 5, alSym("clen")}, 4}},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("clen")}},
								[]any{
									alSym("rp"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("rec")}, 2}, 16},
								},
								[]any{alSym("rpp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("rp")}},
								[]any{
									alSym("op"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
								},
								[]any{
									alSym("b0"),
									alSym("i64"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("rpp"), 0}},
								},
								[]any{
									alSym("b1"),
									alSym("i64"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("rpp"), 1}},
								},
								[]any{
									alSym("b2"),
									alSym("i64"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("rpp"), 2}},
								},
								[]any{
									alSym("wlen"),
									alSym("i64"),
									[]any{
										alSym("or"),
										[]any{
											alSym("shl"),
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("rpp"), 3}},
											8,
										},
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("rpp"), 4}},
									},
								},
								[]any{
									alSym("hbad"),
									alSym("i64"),
									[]any{
										alSym("or"),
										[]any{alSym("or"), []any{alSym("xor"), alSym("b0"), 23}, []any{alSym("xor"), alSym("b1"), 3}},
										[]any{
											alSym("or"),
											[]any{alSym("xor"), alSym("b2"), 3},
											[]any{alSym("xor"), alSym("wlen"), []any{alSym("-"), alSym("rlen"), 5}},
										},
									},
								},
								[]any{
									alSym("rc"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1d_sslot_tls13_exec",
										alSym("suite"),
										alSym("h"),
										1,
										alSym("seq"),
										alSym("rp"),
										5,
										[]any{alSym("+"), alSym("rp"), 5},
										alSym("clen"),
										alSym("op"),
										[]any{alSym("+"), alSym("rp"), []any{alSym("+"), 5, alSym("clen")}},
										1,
										0,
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
							[]any{
								alSym("if"),
								[]any{alSym("and"), []any{alSym("=="), alSym("rc"), 1}, []any{alSym("=="), alSym("hbad"), 0}},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("i"), alSym("i64"), []any{alSym("-"), alSym("clen"), 1}}},
									[]any{
										alSym("while"),
										[]any{
											alSym("and"),
											[]any{alSym(">="), alSym("i"), 0},
											[]any{
												alSym("=="),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i8"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("op"), alSym("i")}},
														0,
													},
												},
												0,
											},
										},
										[]any{alSym("set!"), alSym("i"), []any{alSym("-"), alSym("i"), 1}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("i"), 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("call-void"),
												"rt_w1d_sslot_zero_bytes",
												[]any{alSym("i64->ptr"), alSym("op")},
												alSym("clen"),
											},
											[]any{
												alSym("tailcall"),
												"rt_b_cons",
												[]any{alSym("fix-word"), 0},
												[]any{alSym("data"), "rt_d_empty"},
											},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("ict"),
													alSym("i64"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{
															alSym("load"),
															alSym("i8"),
															[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("op"), alSym("i")}},
															0,
														},
													},
												},
												[]any{alSym("j"), alSym("i64"), alSym("i")},
											},
											[]any{
												alSym("while"),
												[]any{alSym("<"), alSym("j"), alSym("clen")},
												[]any{
													alSym("store"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("op"), alSym("j")}},
													0,
													[]any{alSym("trunc"), alSym("i8"), 0},
												},
												[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("i"), 0},
												[]any{
													alSym("tailcall"),
													"rt_b_cons",
													[]any{alSym("fix-word"), []any{alSym("shl"), alSym("ict"), 3}},
													[]any{alSym("data"), "rt_d_empty"},
												},
												[]any{
													alSym("progn"),
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}},
														8,
														alSym("i"),
													},
													[]any{
														alSym("tailcall"),
														"rt_b_cons",
														[]any{alSym("fix-word"), []any{alSym("shl"), alSym("ict"), 3}},
														alSym("out"),
													},
												},
											},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("clen"), 0},
								[]any{
									alSym("call-void"),
									"rt_w1d_sslot_zero_bytes",
									[]any{alSym("i64->ptr"), alSym("op")},
									alSym("clen"),
								},
							},
							[]any{alSym("ret"), []any{nil}},
						},
					},
				},
			},
		},
	}
}

// local
func xaAirRtW1dSslotKdf() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_secret_slot_hmac_into",
			[]any{
				[]any{alSym("algv"), alSym("val")},
				[]any{alSym("hv"), alSym("val")},
				[]any{alSym("msg"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa0"), alSym("i64"), []any{alSym("val->i64"), alSym("algv")}},
					[]any{alSym("wh"), alSym("i64"), []any{alSym("val->i64"), alSym("hv")}},
					[]any{alSym("wm"), alSym("i64"), []any{alSym("val->i64"), alSym("msg")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wa0"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("wh"), 7}, 0},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wm"), 7}, 2},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("alg"), alSym("i64"), []any{alSym("sar"), alSym("wa0"), 3}},
						[]any{
							alSym("mlen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wm"), 2}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<"), alSym("alg"), 1}, []any{alSym(">"), alSym("alg"), 3}},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("shr"), alSym("mlen"), 6}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("kbuf"), alSym("ptr"), []any{alSym("alloca"), 96}},
							[]any{alSym("obuf"), alSym("ptr"), []any{alSym("alloca"), 64}},
							[]any{
								alSym("klen"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w1d_sslot_read", []any{alSym("sar"), alSym("wh"), 3}, alSym("kbuf")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("klen"), 1},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("kbuf"), 96},
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("olen"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1d_sslot_hmac_raw",
										alSym("alg"),
										[]any{alSym("ptr->i64"), alSym("kbuf")},
										alSym("klen"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("msg")}, 2}, 16},
										alSym("mlen"),
										[]any{alSym("ptr->i64"), alSym("obuf")},
									},
								},
								[]any{
									alSym("nh"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("olen"), 0},
										[]any{
											alSym("call"),
											"rt_w1d_sslot_alloc_copy",
											[]any{alSym("ptr->i64"), alSym("obuf")},
											alSym("olen"),
										},
										0,
									},
								},
							},
							[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("kbuf"), 96},
							[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("obuf"), 64},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("nh"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("nh"), 3}}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_secret_slot_hkdf_expand",
			[]any{
				[]any{alSym("algv"), alSym("val")},
				[]any{alSym("hv"), alSym("val")},
				[]any{alSym("info"), alSym("val")},
				[]any{alSym("olenv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa0"), alSym("i64"), []any{alSym("val->i64"), alSym("algv")}},
					[]any{alSym("wh"), alSym("i64"), []any{alSym("val->i64"), alSym("hv")}},
					[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("info")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("olenv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wa0"), 7}, 0},
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wh"), 7}, 0},
							[]any{alSym("!="), []any{alSym("and"), alSym("wo"), 7}, 0},
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 2},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("alg"), alSym("i64"), []any{alSym("sar"), alSym("wa0"), 3}},
						[]any{alSym("olen"), alSym("i64"), []any{alSym("sar"), alSym("wo"), 3}},
						[]any{
							alSym("ilen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wi"), 2}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("alg"), 1},
							[]any{alSym(">"), alSym("alg"), 3},
							[]any{alSym("<"), alSym("olen"), 1},
							[]any{alSym(">"), alSym("olen"), 96},
							[]any{alSym(">"), alSym("ilen"), 400},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("call-void"), "rt_w1d_sb_charge", 16},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("kbuf"), alSym("ptr"), []any{alSym("alloca"), 96}},
							[]any{
								alSym("klen"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w1d_sslot_read", []any{alSym("sar"), alSym("wh"), 3}, alSym("kbuf")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("klen"), 1},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("kbuf"), 96},
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("hlen"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("alg"), 1},
										32,
										[]any{alSym("if"), []any{alSym("=="), alSym("alg"), 2}, 48, 64},
									},
								},
								[]any{alSym("tprev"), alSym("ptr"), []any{alSym("alloca"), 64}},
								[]any{alSym("mbuf"), alSym("ptr"), []any{alSym("alloca"), 512}},
								[]any{alSym("okm"), alSym("ptr"), []any{alSym("alloca"), 128}},
								[]any{alSym("pos"), alSym("i64"), 0},
								[]any{alSym("ctr"), alSym("i64"), 1},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("pos"), alSym("olen")},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("ml"), alSym("i64"), 0}},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("ctr"), 1},
										[]any{
											alSym("progn"),
											[]any{alSym("memcpy"), alSym("mbuf"), alSym("tprev"), alSym("hlen")},
											[]any{alSym("set!"), alSym("ml"), alSym("hlen")},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("ilen"), 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("memcpy"),
												[]any{alSym("ptr+"), alSym("mbuf"), alSym("ml")},
												[]any{
													alSym("i64->ptr"),
													[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("info")}, 2}, 16},
												},
												alSym("ilen"),
											},
											[]any{alSym("set!"), alSym("ml"), []any{alSym("+"), alSym("ml"), alSym("ilen")}},
										},
									},
									[]any{
										alSym("store"),
										alSym("i8"),
										alSym("mbuf"),
										alSym("ml"),
										[]any{alSym("trunc"), alSym("i8"), alSym("ctr")},
									},
									[]any{alSym("set!"), alSym("ml"), []any{alSym("+"), alSym("ml"), 1}},
									[]any{
										alSym("call"),
										"rt_w1d_sslot_hmac_raw",
										alSym("alg"),
										[]any{alSym("ptr->i64"), alSym("kbuf")},
										alSym("klen"),
										[]any{alSym("ptr->i64"), alSym("mbuf")},
										alSym("ml"),
										[]any{alSym("ptr->i64"), alSym("tprev")},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("take"), alSym("i64"), []any{alSym("-"), alSym("olen"), alSym("pos")}}},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("take"), alSym("hlen")},
											[]any{alSym("set!"), alSym("take"), alSym("hlen")},
										},
										[]any{
											alSym("memcpy"),
											[]any{alSym("ptr+"), alSym("okm"), alSym("pos")},
											alSym("tprev"),
											alSym("take"),
										},
										[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), alSym("take")}},
									},
									[]any{alSym("set!"), alSym("ctr"), []any{alSym("+"), alSym("ctr"), 1}},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("nh"),
										alSym("i64"),
										[]any{
											alSym("call"),
											"rt_w1d_sslot_alloc_copy",
											[]any{alSym("ptr->i64"), alSym("okm")},
											alSym("olen"),
										},
									},
								},
								[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("kbuf"), 96},
								[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("tprev"), 64},
								[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("mbuf"), 512},
								[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("okm"), 128},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("nh"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("nh"), 3}}},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_secret_slot_hkdf_iv12",
			[]any{
				[]any{alSym("algv"), alSym("val")},
				[]any{alSym("hv"), alSym("val")},
				[]any{alSym("info"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa0"), alSym("i64"), []any{alSym("val->i64"), alSym("algv")}},
					[]any{alSym("wh"), alSym("i64"), []any{alSym("val->i64"), alSym("hv")}},
					[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("info")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wa0"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("wh"), 7}, 0},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 2},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("alg"), alSym("i64"), []any{alSym("sar"), alSym("wa0"), 3}},
						[]any{alSym("h"), alSym("i64"), []any{alSym("sar"), alSym("wh"), 3}},
						[]any{
							alSym("ilen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wi"), 2}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("alg"), 1},
							[]any{alSym(">"), alSym("alg"), 3},
							[]any{alSym(">"), alSym("ilen"), 400},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("call-void"), "rt_w1d_sb_charge", 8},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", 12}},
							[]any{alSym("kbuf"), alSym("ptr"), []any{alSym("alloca"), 96}},
							[]any{alSym("mbuf"), alSym("ptr"), []any{alSym("alloca"), 448}},
							[]any{alSym("obuf"), alSym("ptr"), []any{alSym("alloca"), 64}},
							[]any{
								alSym("klen"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w1d_sslot_read", alSym("h"), alSym("kbuf")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("klen"), 1},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("kbuf"), 96},
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("ilen"), 0},
							[]any{
								alSym("memcpy"),
								alSym("mbuf"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("info")}, 2}, 16},
								},
								alSym("ilen"),
							},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("mbuf"),
							alSym("ilen"),
							[]any{alSym("trunc"), alSym("i8"), 1},
						},
						[]any{
							alSym("call"),
							"rt_w1d_sslot_hmac_raw",
							alSym("alg"),
							[]any{alSym("ptr->i64"), alSym("kbuf")},
							alSym("klen"),
							[]any{alSym("ptr->i64"), alSym("mbuf")},
							[]any{alSym("+"), alSym("ilen"), 1},
							[]any{alSym("ptr->i64"), alSym("obuf")},
						},
						[]any{
							alSym("memcpy"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
							},
							alSym("obuf"),
							12,
						},
						[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("kbuf"), 96},
						[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("mbuf"), 448},
						[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("obuf"), 64},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_secret_slot_aes128_ecb",
			[]any{[]any{alSym("hv"), alSym("val")}, []any{alSym("blk"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wh"), alSym("i64"), []any{alSym("val->i64"), alSym("hv")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("blk")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wh"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wb"), 7}, 2},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 2}},
							8,
						},
						16,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("call-void"), "rt_w1d_sb_charge", 4},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("h"), alSym("i64"), []any{alSym("sar"), alSym("wh"), 3}},
						[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", 16}},
						[]any{
							alSym("op"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
						},
						[]any{
							alSym("bp"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("blk")}, 2}, 16},
						},
						[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1d_aead_hw_flags"}},
						[]any{alSym("kbuf"), alSym("ptr"), []any{alSym("alloca"), 96}},
						[]any{alSym("info"), alSym("ptr"), []any{alSym("alloca"), 16}},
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
							[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 2}, 0},
							[]any{alSym("!="), alSym("c5"), 0},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("klen"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1d_sslot_gcm_acquire",
										alSym("h"),
										5,
										alSym("fl"),
										alSym("kbuf"),
										alSym("info"),
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("klen"), 16},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("kbuf"), 96},
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("cep"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("info"), 0}},
									[]any{alSym("cmode"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("info"), 8}},
									[]any{alSym("ctx"), alSym("ptr"), []any{alSym("alloca"), 40}},
									[]any{alSym("mc"), alSym("i64"), 0},
								},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 0, []any{alSym("ptr->i64"), alSym("kbuf")}},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 8, alSym("bp")},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 16, alSym("op")},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 24, alSym("cep")},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 32, alSym("cmode")},
								[]any{alSym("call"), "rt_aead_aes128_ecb_hw", []any{alSym("ptr->i64"), alSym("ctx")}},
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
									[]any{alSym("call-void"), "rt_w1d_sslot_gcm_release", alSym("cep"), alSym("cmode")},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("cmode"), 2},
									[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("kbuf"), 16},
								},
								[]any{alSym("ret"), alSym("out")},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("kp"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w1d_sslot_borrow", alSym("h"), 16, alSym("kbuf")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("kp"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 2}, 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("ctx"), alSym("ptr"), []any{alSym("alloca"), 40}}},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 0, alSym("kp")},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 8, alSym("bp")},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 16, alSym("op")},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 24, 0},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 32, 0},
								[]any{alSym("call"), "rt_aead_aes128_ecb_hw", []any{alSym("ptr->i64"), alSym("ctx")}},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("call-void"),
									"rt_w1d_aes_ecb_enc_sw_run",
									alSym("kp"),
									10,
									alSym("bp"),
									alSym("op"),
								},
								[]any{alSym("call-void"), "rt_w1d_aes_scrub_stack"},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("kp"), []any{alSym("ptr->i64"), alSym("kbuf")}},
							[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("kbuf"), 16},
						},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_secret_slot_ct_eq",
			[]any{[]any{alSym("h1v"), alSym("val")}, []any{alSym("h2v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("w1"), alSym("i64"), []any{alSym("val->i64"), alSym("h1v")}},
					[]any{alSym("w2"), alSym("i64"), []any{alSym("val->i64"), alSym("h2v")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("w1"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("w2"), 7}, 0},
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
						[]any{alSym("b1"), alSym("ptr"), []any{alSym("alloca"), 96}},
						[]any{alSym("b2"), alSym("ptr"), []any{alSym("alloca"), 96}},
						[]any{
							alSym("n1"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1d_sslot_read", []any{alSym("sar"), alSym("w1"), 3}, alSym("b1")},
						},
						[]any{
							alSym("n2"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1d_sslot_read", []any{alSym("sar"), alSym("w2"), 3}, alSym("b2")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<"), alSym("n1"), 0}, []any{alSym("<"), alSym("n2"), 0}},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("b1"), 96},
							[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("b2"), 96},
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_sslot_bad"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("diff"), alSym("i64"), []any{alSym("xor"), alSym("n1"), alSym("n2")}},
							[]any{alSym("i"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("n1"), alSym("n2")},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("n1")},
								[]any{
									alSym("set!"),
									alSym("diff"),
									[]any{
										alSym("or"),
										alSym("diff"),
										[]any{
											alSym("xor"),
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("b1"), alSym("i")}},
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("b2"), alSym("i")}},
										},
									},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
						},
						[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("b1"), 96},
						[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("b2"), 96},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("diff"), 0},
							[]any{alSym("ret"), []any{alSym("true")}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
				},
			},
		},
	}
}

// AVX-512VL Keccak-f[1600] dispatch helpers (kept here to preserve the file-size cap on `xa_air_rt_w1_data_aead.aln`).
// local
func xaAirRtW1dKeccakAvx512() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_keccak_p_hw",
			[]any{[]any{alSym("stp"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1d_pqc_hw_flags"}},
					[]any{
						alSym("rcp"),
						alSym("i64"),
						[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_keccak_rc"}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 8}, 0},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("call"), "rt_keccak1x_avx512", alSym("stp"), alSym("rcp")}, 1},
						[]any{alSym("ret"), 1},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 4}, 0},
					[]any{alSym("ret"), []any{alSym("call"), "rt_keccak1x_hw", alSym("stp"), alSym("rcp")}},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_keccak_absorb_hw",
			[]any{
				[]any{alSym("stp"), alSym("i64")},
				[]any{alSym("mp"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("rate"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<"), alSym("n"), alSym("rate")},
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("call"), "rt_w1d_pqc_hw_flags"}, 8}, 0},
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("nblk"), alSym("i64"), []any{alSym("udiv"), alSym("n"), alSym("rate")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("call"),
							"rt_keccak1x_absorb_avx512",
							alSym("stp"),
							alSym("mp"),
							alSym("nblk"),
							alSym("rate"),
							[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_keccak_rc"}},
						},
						1,
					},
					[]any{alSym("ret"), []any{alSym("*"), alSym("nblk"), alSym("rate")}},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p256_comb",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("tp"), alSym("i64")},
				[]any{alSym("kp"), alSym("i64")},
				[]any{alSym("hw"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("k"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("kp")}},
					[]any{alSym("k0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("k"), 0}},
					[]any{alSym("k1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("k"), 8}},
					[]any{alSym("k2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("k"), 16}},
					[]any{alSym("k3"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("k"), 24}},
					[]any{alSym("k4"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("k"), 32}},
					[]any{
						alSym("w0"),
						alSym("i64"),
						[]any{alSym("or"), alSym("k0"), []any{alSym("shl"), alSym("k1"), 52}},
					},
					[]any{
						alSym("w1"),
						alSym("i64"),
						[]any{alSym("or"), []any{alSym("shr"), alSym("k1"), 12}, []any{alSym("shl"), alSym("k2"), 40}},
					},
					[]any{
						alSym("w2"),
						alSym("i64"),
						[]any{alSym("or"), []any{alSym("shr"), alSym("k2"), 24}, []any{alSym("shl"), alSym("k3"), 28}},
					},
					[]any{
						alSym("w3"),
						alSym("i64"),
						[]any{alSym("or"), []any{alSym("shr"), alSym("k3"), 36}, []any{alSym("shl"), alSym("k4"), 16}},
					},
					[]any{alSym("u"), alSym("ptr"), []any{alSym("alloca"), 32}},
					[]any{alSym("z0"), alSym("ptr"), []any{alSym("alloca"), 32}},
					[]any{alSym("ny"), alSym("ptr"), []any{alSym("alloca"), 32}},
					[]any{alSym("z0i"), alSym("i64"), []any{alSym("ptr->i64"), alSym("z0")}},
					[]any{alSym("nyi"), alSym("i64"), []any{alSym("ptr->i64"), alSym("ny")}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("u"),
					0,
					[]any{alSym("or"), []any{alSym("shr"), alSym("w0"), 1}, []any{alSym("shl"), alSym("w1"), 63}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("u"),
					8,
					[]any{alSym("or"), []any{alSym("shr"), alSym("w1"), 1}, []any{alSym("shl"), alSym("w2"), 63}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("u"),
					16,
					[]any{alSym("or"), []any{alSym("shr"), alSym("w2"), 1}, []any{alSym("shl"), alSym("w3"), 63}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("u"), 24, []any{alSym("shr"), alSym("w3"), 1}},
				[]any{alSym("memset"), alSym("z0"), 0, 32},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("v0"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("u"), 0}, 15},
						},
						[]any{alSym("neg0"), alSym("i64"), []any{alSym("xor"), []any{alSym("shr"), alSym("v0"), 3}, 1}},
						[]any{
							alSym("idx0"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("xor"), alSym("v0"), []any{alSym("-"), 0, alSym("neg0")}}, 7},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("hw"), 0},
						[]any{alSym("call-void"), "rt_ecc_lookup_hw", alSym("sb"), alSym("tp"), 2, 8, alSym("idx0")},
						[]any{alSym("call-void"), "rt_w1d_ecc_lookup", alSym("sb"), alSym("tp"), 8, 8, alSym("idx0")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("hw"), 0},
						[]any{
							alSym("call-void"),
							"rt_p256_sub_hw",
							alSym("nyi"),
							alSym("z0i"),
							[]any{alSym("+"), alSym("sb"), 32},
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_ecc_sub",
							alSym("nyi"),
							alSym("z0i"),
							[]any{alSym("+"), alSym("sb"), 32},
							1,
						},
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_cmov",
						[]any{alSym("+"), alSym("sb"), 32},
						alSym("nyi"),
						4,
						[]any{alSym("-"), 0, alSym("neg0")},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sb"), 64}},
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sb"), 672}},
						32,
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("j"), alSym("i64"), 1}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("j"), 63},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("wj"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										alSym("u"),
										[]any{alSym("shl"), []any{alSym("shr"), alSym("j"), 4}, 3},
									},
								},
								[]any{
									alSym("vj"),
									alSym("i64"),
									[]any{
										alSym("and"),
										[]any{alSym("shr"), alSym("wj"), []any{alSym("shl"), []any{alSym("and"), alSym("j"), 15}, 2}},
										15,
									},
								},
								[]any{alSym("neg"), alSym("i64"), []any{alSym("xor"), []any{alSym("shr"), alSym("vj"), 3}, 1}},
								[]any{
									alSym("idx"),
									alSym("i64"),
									[]any{alSym("and"), []any{alSym("xor"), alSym("vj"), []any{alSym("-"), 0, alSym("neg")}}, 7},
								},
								[]any{
									alSym("tj"),
									alSym("i64"),
									[]any{alSym("+"), alSym("tp"), []any{alSym("shl"), alSym("j"), 9}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("hw"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("call-void"),
										"rt_ecc_lookup_hw",
										[]any{alSym("+"), alSym("sb"), 96},
										alSym("tj"),
										2,
										8,
										alSym("idx"),
									},
									[]any{
										alSym("call-void"),
										"rt_p256_madd_hw",
										alSym("sb"),
										[]any{alSym("+"), alSym("sb"), 96},
										alSym("neg"),
										[]any{alSym("+"), alSym("sb"), 320},
									},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("call-void"),
										"rt_w1d_ecc_lookup",
										[]any{alSym("+"), alSym("sb"), 96},
										alSym("tj"),
										8,
										8,
										alSym("idx"),
									},
									[]any{
										alSym("call-void"),
										"rt_w1d_ecc_p256_madd_sw",
										alSym("sb"),
										[]any{alSym("+"), alSym("sb"), 96},
										alSym("neg"),
										[]any{alSym("+"), alSym("sb"), 320},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("idx63"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("shr"), []any{alSym("load"), alSym("i64"), alSym("u"), 24}, 60},
								7,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("hw"), 0},
						[]any{
							alSym("call-void"),
							"rt_ecc_lookup_hw",
							[]any{alSym("+"), alSym("sb"), 192},
							[]any{alSym("+"), alSym("tp"), 32256},
							2,
							8,
							alSym("idx63"),
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_ecc_lookup",
							[]any{alSym("+"), alSym("sb"), 192},
							[]any{alSym("+"), alSym("tp"), 32256},
							8,
							8,
							alSym("idx63"),
						},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sb"), 256}},
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sb"), 672}},
						32,
					},
				},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("u"), 32},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("ny"), 32},
			},
		},
	}
}

// Portable fallback stubs for the seven x86-64 SIMD leaves (return -1 / 0 -> callers take AVX2/A64/SW paths).
func xaAirRtW1dSimdX64Stubs() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_aead_chacha20_avx512",
			[]any{[]any{alSym("ctx"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("ret"), -1},
		},
		[]any{
			alSym("routine"),
			"rt_sha512_blocks_avx512",
			[]any{
				[]any{alSym("st"), alSym("i64")},
				[]any{alSym("blk"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("kp"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_aead_aes256_gcm_siv_hw",
			[]any{[]any{alSym("ctx"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("ret"), -1},
		},
		[]any{
			alSym("routine"),
			"rt_keccak1x_avx512",
			[]any{[]any{alSym("stp"), alSym("i64")}, []any{alSym("rcp"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_keccak1x_absorb_avx512",
			[]any{
				[]any{alSym("stp"), alSym("i64")},
				[]any{alSym("mp"), alSym("i64")},
				[]any{alSym("nblk"), alSym("i64")},
				[]any{alSym("rate"), alSym("i64")},
				[]any{alSym("rcp"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_argon2_fill_block_avx512",
			[]any{
				[]any{alSym("dstp"), alSym("i64")},
				[]any{alSym("prevp"), alSym("i64")},
				[]any{alSym("refp"), alSym("i64")},
				[]any{alSym("xorp"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_argon2_fill_block_avx2",
			[]any{
				[]any{alSym("dstp"), alSym("i64")},
				[]any{alSym("prevp"), alSym("i64")},
				[]any{alSym("refp"), alSym("i64")},
				[]any{alSym("xorp"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("ret"), 0},
		},
	}
}

// R2 ext-bytes core resolver, predicate, constructors, and scalar/word accessors.
// local
func xaAirRtW1dExtBytesCore() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ext_bytes_resolve",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_type"}, []any{alSym("ret"), 0, 0}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}}},
						[]any{
							alSym("sub"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("op"), 0}, 248},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("sub"), 64},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_type"}, []any{alSym("ret"), 0, 0}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("bk"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 8}},
							[]any{alSym("bo"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 16}},
							[]any{alSym("blen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 24}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("bk"), 7},
							[]any{
								alSym("ret"),
								[]any{alSym("+"), []any{alSym("+"), []any{alSym("-"), alSym("bk"), 2}, 16}, alSym("bo")},
								alSym("blen"),
							},
						},
						[]any{
							alSym("impl"),
							[]any{
								alSym("wasm32"),
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_eb_revoked"}},
									[]any{alSym("ret"), 0, 0},
								},
							},
							[]any{
								alSym("portable"),
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("oid"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 40}},
										[]any{alSym("tc_oid"), alSym("i64"), []any{alSym("tc-load"), alSym("ext-bytes-owner-id")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("oid"), alSym("tc_oid")},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_eb_wrong_thr"}},
											[]any{alSym("ret"), 0, 0},
										},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("sg"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 32}},
											[]any{alSym("sidx"), alSym("i64"), []any{alSym("and"), alSym("sg"), 4095}},
											[]any{alSym("egen"), alSym("i64"), []any{alSym("shr"), alSym("sg"), 12}},
											[]any{alSym("tptr"), alSym("i64"), []any{alSym("tc-load"), alSym("ext-bytes-tab-ptr")}},
											[]any{alSym("tcap"), alSym("i64"), []any{alSym("tc-load"), alSym("ext-bytes-tab-cap")}},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym("=="), alSym("tptr"), 0},
												[]any{alSym("u>="), alSym("sidx"), alSym("tcap")},
											},
											[]any{
												alSym("progn"),
												[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_eb_revoked"}},
												[]any{alSym("ret"), 0, 0},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("!="),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{
														alSym("i64->ptr"),
														[]any{alSym("+"), alSym("tptr"), []any{alSym("shl"), alSym("sidx"), 6}},
													},
													0,
												},
												[]any{alSym("or"), []any{alSym("shl"), alSym("egen"), 8}, 1},
											},
											[]any{
												alSym("progn"),
												[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_eb_revoked"}},
												[]any{alSym("ret"), 0, 0},
											},
										},
										[]any{alSym("ret"), alSym("bo"), alSym("blen")},
									},
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ext_bytes_p",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("and"), alSym("w"), 7}, 5},
						[]any{
							alSym("=="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
									0,
								},
								248,
							},
							64,
						},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_val_t"}},
							0,
						},
					},
					[]any{alSym("ret"), []any{nil}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ext_bytes_from_str",
			[]any{[]any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("sw"), 7}, 2},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("sw"), 2}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("slen"), 1073741824},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_eb_len_max"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", 48}},
							[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
						},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 12352},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, 7},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 16, 0},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 24, alSym("slen")},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 32, 0},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 40, 0},
						[]any{
							alSym("call-void"),
							"rt_rem_slot",
							[]any{alSym("+"), alSym("p"), 8},
							[]any{alSym("val->i64"), alSym("s")},
						},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ext_bytes_len",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("blen"), alSym("i64")}},
				[]any{alSym("call"), "rt_ext_bytes_resolve", alSym("v")},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("shl"), alSym("blen"), 3}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ext_bytes_u8_at",
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("off_v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ow"), alSym("i64"), []any{alSym("val->i64"), alSym("off_v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ow"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("blen"), alSym("i64")}},
					[]any{alSym("call"), "rt_ext_bytes_resolve", alSym("v")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("off"), alSym("i64"), []any{alSym("sar"), alSym("ow"), 3}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("off"), 0},
								[]any{alSym("<"), alSym("blen"), 1},
								[]any{alSym("u>"), alSym("off"), []any{alSym("-"), alSym("blen"), 1}},
							},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("i64->val"),
								[]any{
									alSym("shl"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), alSym("off")}},
											0,
										},
									},
									3,
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ext_bytes_u16_at",
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("off_v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ow"), alSym("i64"), []any{alSym("val->i64"), alSym("off_v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ow"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("blen"), alSym("i64")}},
					[]any{alSym("call"), "rt_ext_bytes_resolve", alSym("v")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("off"), alSym("i64"), []any{alSym("sar"), alSym("ow"), 3}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("off"), 0},
								[]any{alSym("<"), alSym("blen"), 2},
								[]any{alSym("u>"), alSym("off"), []any{alSym("-"), alSym("blen"), 2}},
							},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("i64->val"),
								[]any{
									alSym("shl"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i16"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), alSym("off")}},
											0,
										},
									},
									3,
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ext_bytes_u32_at",
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("off_v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ow"), alSym("i64"), []any{alSym("val->i64"), alSym("off_v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ow"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("blen"), alSym("i64")}},
					[]any{alSym("call"), "rt_ext_bytes_resolve", alSym("v")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("off"), alSym("i64"), []any{alSym("sar"), alSym("ow"), 3}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("off"), 0},
								[]any{alSym("<"), alSym("blen"), 4},
								[]any{alSym("u>"), alSym("off"), []any{alSym("-"), alSym("blen"), 4}},
							},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("i64->val"),
								[]any{
									alSym("shl"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i32"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), alSym("off")}},
											0,
										},
									},
									3,
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ext_bytes_i64_at",
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("off_v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ow"), alSym("i64"), []any{alSym("val->i64"), alSym("off_v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ow"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("blen"), alSym("i64")}},
					[]any{alSym("call"), "rt_ext_bytes_resolve", alSym("v")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("off"), alSym("i64"), []any{alSym("sar"), alSym("ow"), 3}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("off"), 0},
								[]any{alSym("<"), alSym("blen"), 8},
								[]any{alSym("u>"), alSym("off"), []any{alSym("-"), alSym("blen"), 8}},
							},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("raw"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), alSym("off")}},
										0,
									},
								},
							},
							[]any{alSym("tailcall"), "rt_w1d_i64_to_val", alSym("raw")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ext_bytes_u64_at",
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("off_v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ow"), alSym("i64"), []any{alSym("val->i64"), alSym("off_v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ow"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("blen"), alSym("i64")}},
					[]any{alSym("call"), "rt_ext_bytes_resolve", alSym("v")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("off"), alSym("i64"), []any{alSym("sar"), alSym("ow"), 3}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("off"), 0},
								[]any{alSym("<"), alSym("blen"), 8},
								[]any{alSym("u>"), alSym("off"), []any{alSym("-"), alSym("blen"), 8}},
							},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("raw"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), alSym("off")}},
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u<"), alSym("raw"), 1152921504606846976},
								[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("shl"), alSym("raw"), 3}}},
							},
							[]any{alSym("tailcall"), "rt_w1d_u64_to_val", alSym("raw")},
						},
					},
				},
			},
		},
	}
}

// R2 ext-bytes slice, materialize, crc32c, comparison, and !ffi wrap leaves.
// local
func xaAirRtW1dExtBytesOps() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ext_bytes_slice",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("off_v"), alSym("val")},
				[]any{alSym("n_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ow"), alSym("i64"), []any{alSym("val->i64"), alSym("off_v")}},
					[]any{alSym("nw"), alSym("i64"), []any{alSym("val->i64"), alSym("n_v")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("ow"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("nw"), 7}, 0},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("blen"), alSym("i64")}},
					[]any{alSym("call"), "rt_ext_bytes_resolve", alSym("v")},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("off"), alSym("i64"), []any{alSym("sar"), alSym("ow"), 3}},
							[]any{alSym("n"), alSym("i64"), []any{alSym("sar"), alSym("nw"), 3}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("off"), 0},
								[]any{alSym("<"), alSym("n"), 0},
								[]any{alSym("u>"), alSym("n"), alSym("blen")},
								[]any{alSym("u>"), alSym("off"), []any{alSym("-"), alSym("blen"), alSym("n")}},
							},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", 48}},
								[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
								[]any{
									alSym("vp"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
								},
								[]any{alSym("bk"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("vp"), 8}},
								[]any{alSym("bo"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("vp"), 16}},
								[]any{alSym("sg"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("vp"), 32}},
								[]any{alSym("oid"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("vp"), 40}},
							},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 12352},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, 7},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("pp"),
								16,
								[]any{alSym("+"), alSym("bo"), alSym("off")},
							},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 24, alSym("n")},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 32, alSym("sg")},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 40, alSym("oid")},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("bk"), 7},
								[]any{alSym("call-void"), "rt_rem_slot", []any{alSym("+"), alSym("p"), 8}, alSym("bk")},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ext_bytes_to_str",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("off_v"), alSym("val")},
				[]any{alSym("n_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ow"), alSym("i64"), []any{alSym("val->i64"), alSym("off_v")}},
					[]any{alSym("nw"), alSym("i64"), []any{alSym("val->i64"), alSym("n_v")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("ow"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("nw"), 7}, 0},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("blen"), alSym("i64")}},
					[]any{alSym("call"), "rt_ext_bytes_resolve", alSym("v")},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("off"), alSym("i64"), []any{alSym("sar"), alSym("ow"), 3}},
							[]any{alSym("n"), alSym("i64"), []any{alSym("sar"), alSym("nw"), 3}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("off"), 0},
								[]any{alSym("<"), alSym("n"), 0},
								[]any{alSym("u>"), alSym("n"), alSym("blen")},
								[]any{alSym("u>"), alSym("off"), []any{alSym("-"), alSym("blen"), alSym("n")}},
							},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("call-void"),
								"rt_w1d_sb_charge",
								[]any{alSym("+"), []any{alSym("shr"), alSym("n"), 12}, 1},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("n"), 0},
							[]any{
								alSym("ret"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_val_empty_str"}},
									0,
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("n")}},
								[]any{
									alSym("vp"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
								},
								[]any{alSym("bk"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("vp"), 8}},
								[]any{alSym("bo"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("vp"), 16}},
								[]any{
									alSym("src"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("bk"), 7},
										[]any{alSym("+"), alSym("bo"), alSym("off")},
										[]any{
											alSym("+"),
											[]any{alSym("+"), []any{alSym("-"), alSym("bk"), 2}, 16},
											[]any{alSym("+"), alSym("bo"), alSym("off")},
										},
									},
								},
							},
							[]any{
								alSym("memcpy"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
								},
								[]any{alSym("i64->ptr"), alSym("src")},
								alSym("n"),
							},
							[]any{alSym("ret"), alSym("out")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ext_bytes_crc32c",
			[]any{
				[]any{alSym("seed_v"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("off_v"), alSym("val")},
				[]any{alSym("n_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("seed_v")}},
					[]any{alSym("ow"), alSym("i64"), []any{alSym("val->i64"), alSym("off_v")}},
					[]any{alSym("nw"), alSym("i64"), []any{alSym("val->i64"), alSym("n_v")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("sw"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("ow"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("nw"), 7}, 0},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("blen"), alSym("i64")}},
					[]any{alSym("call"), "rt_ext_bytes_resolve", alSym("v")},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("off"), alSym("i64"), []any{alSym("sar"), alSym("ow"), 3}},
							[]any{alSym("n"), alSym("i64"), []any{alSym("sar"), alSym("nw"), 3}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("off"), 0},
								[]any{alSym("<"), alSym("n"), 0},
								[]any{alSym("u>"), alSym("n"), alSym("blen")},
								[]any{alSym("u>"), alSym("off"), []any{alSym("-"), alSym("blen"), alSym("n")}},
							},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("call-void"),
								"rt_w1d_sb_charge",
								[]any{alSym("+"), []any{alSym("shr"), alSym("n"), 12}, 1},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("c"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_crc32c_raw",
										[]any{alSym("and"), []any{alSym("sar"), alSym("sw"), 3}, 4294967295},
										[]any{alSym("+"), alSym("base"), alSym("off")},
										alSym("n"),
									},
								},
							},
							[]any{
								alSym("ret"),
								[]any{alSym("i64->val"), []any{alSym("shl"), []any{alSym("and"), alSym("c"), 4294967295}, 3}},
							},
						},
					},
				},
			},
		},
	}
}

// R2 ext-bytes comparison and !ffi wrap leaves.
// local
func xaAirRtW1dExtBytesOpsB() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ext_bytes_eq",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("aw"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("bw"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("aw"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("aw"), 5}},
									0,
								},
								248,
							},
							64,
						},
						[]any{alSym("!="), []any{alSym("and"), alSym("bw"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("bw"), 5}},
									0,
								},
								248,
							},
							64,
						},
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_type"}, []any{alSym("ret"), []any{nil}}},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("ba"), alSym("i64")}, []any{alSym("la"), alSym("i64")}},
					[]any{alSym("call"), "rt_ext_bytes_resolve", alSym("a")},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("bb"), alSym("i64")}, []any{alSym("lb"), alSym("i64")}},
						[]any{alSym("call"), "rt_ext_bytes_resolve", alSym("b")},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("la"), alSym("lb")},
							[]any{alSym("ret"), []any{nil}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("la"), 0},
							[]any{
								alSym("ret"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_val_t"}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("call-void"),
								"rt_w1d_sb_charge",
								[]any{alSym("+"), []any{alSym("shr"), alSym("la"), 12}, 1},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("call"), "rt_w1d_eq_bytes_raw", alSym("ba"), alSym("la"), alSym("bb"), alSym("lb")},
								0,
							},
							[]any{
								alSym("ret"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_val_t"}},
									0,
								},
							},
							[]any{alSym("ret"), []any{nil}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ext_bytes_eq_str_at",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("off_v"), alSym("val")},
				[]any{alSym("s"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ow"), alSym("i64"), []any{alSym("val->i64"), alSym("off_v")}},
					[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ow"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("sw"), 7}, 2},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("blen"), alSym("i64")}},
					[]any{alSym("call"), "rt_ext_bytes_resolve", alSym("v")},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("off"), alSym("i64"), []any{alSym("sar"), alSym("ow"), 3}},
							[]any{
								alSym("slen"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("sw"), 2}},
									8,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("off"), 0},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("u>"), alSym("off"), alSym("blen")},
								[]any{alSym("u>"), alSym("slen"), []any{alSym("-"), alSym("blen"), alSym("off")}},
							},
							[]any{alSym("ret"), []any{nil}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("slen"), 0},
							[]any{
								alSym("ret"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_val_t"}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("call-void"),
								"rt_w1d_sb_charge",
								[]any{alSym("+"), []any{alSym("shr"), alSym("slen"), 12}, 1},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("call"),
									"rt_w1d_eq_bytes_raw",
									[]any{alSym("+"), alSym("base"), alSym("off")},
									alSym("slen"),
									[]any{alSym("+"), []any{alSym("-"), alSym("sw"), 2}, 16},
									alSym("slen"),
								},
								0,
							},
							[]any{
								alSym("ret"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_val_t"}},
									0,
								},
							},
							[]any{alSym("ret"), []any{nil}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ext_bytes_cmp_str_range",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("off_v"), alSym("val")},
				[]any{alSym("n_v"), alSym("val")},
				[]any{alSym("key"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ow"), alSym("i64"), []any{alSym("val->i64"), alSym("off_v")}},
					[]any{alSym("nw"), alSym("i64"), []any{alSym("val->i64"), alSym("n_v")}},
					[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("key")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("ow"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("nw"), 7}, 0},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("kw"), 7}, 2},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("blen"), alSym("i64")}},
					[]any{alSym("call"), "rt_ext_bytes_resolve", alSym("v")},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("off"), alSym("i64"), []any{alSym("sar"), alSym("ow"), 3}},
							[]any{alSym("n"), alSym("i64"), []any{alSym("sar"), alSym("nw"), 3}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("off"), 0},
								[]any{alSym("<"), alSym("n"), 0},
								[]any{alSym("u>"), alSym("n"), alSym("blen")},
								[]any{alSym("u>"), alSym("off"), []any{alSym("-"), alSym("blen"), alSym("n")}},
							},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("klen"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("kw"), 2}},
										8,
									},
								},
								[]any{
									alSym("mlen"),
									alSym("i64"),
									[]any{alSym("if"), []any{alSym("<"), alSym("n"), alSym("klen")}, alSym("n"), alSym("klen")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								[]any{
									alSym("call-void"),
									"rt_w1d_sb_charge",
									[]any{alSym("+"), []any{alSym("shr"), alSym("mlen"), 12}, 1},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("p1"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), alSym("off")}},
									},
									[]any{
										alSym("p2"),
										alSym("ptr"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("key")}, 2}, 16},
										},
									},
									[]any{alSym("i"), alSym("i64"), 0},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("i"), alSym("mlen")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("b1"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("loadx"), alSym("i8"), alSym("p1"), alSym("i"), 1, 0},
												},
											},
											[]any{
												alSym("b2"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("loadx"), alSym("i8"), alSym("p2"), alSym("i"), 1, 0},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("b1"), alSym("b2")},
											[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("b1"), alSym("b2")},
											[]any{alSym("ret"), []any{alSym("i64->val"), 8}},
										},
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("n"), alSym("klen")},
									[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("n"), alSym("klen")},
									[]any{alSym("ret"), []any{alSym("i64->val"), 8}},
								},
								[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_ext_bytes_wrap",
			[]any{[]any{alSym("tok_v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("wasm32"),
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_eb_bad_thr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
							[]any{alSym("tw"), alSym("i64"), []any{alSym("val->i64"), alSym("tok_v")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("non-main")}, 2},
								[]any{
									alSym("!="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122888}},
										0,
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70072}},
										0,
									},
									0,
								},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_eb_bad_thr"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("tw"), 7}, 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_err_not_num"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("tok"), alSym("i64"), []any{alSym("sar"), alSym("tw"), 3}},
								[]any{alSym("sidx"), alSym("i64"), []any{alSym("and"), alSym("tok"), 4095}},
								[]any{alSym("gen"), alSym("i64"), []any{alSym("shr"), alSym("tok"), 12}},
								[]any{alSym("oid"), alSym("i64"), []any{alSym("tc-load"), alSym("ext-bytes-owner-id")}},
								[]any{alSym("tptr"), alSym("i64"), []any{alSym("tc-load"), alSym("ext-bytes-tab-ptr")}},
								[]any{alSym("tcap"), alSym("i64"), []any{alSym("tc-load"), alSym("ext-bytes-tab-cap")}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("<="), alSym("tok"), 0},
									[]any{alSym("=="), alSym("gen"), 0},
									[]any{alSym("u>="), alSym("gen"), 281474976710656},
									[]any{alSym("=="), alSym("oid"), 0},
									[]any{alSym("=="), alSym("tptr"), 0},
									[]any{alSym("u>="), alSym("sidx"), alSym("tcap")},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_eb_revoked"}},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("sp"),
										alSym("ptr"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("+"), alSym("tptr"), []any{alSym("shl"), alSym("sidx"), 6}},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{alSym("load"), alSym("i64"), alSym("sp"), 0},
										[]any{alSym("or"), []any{alSym("shl"), alSym("gen"), 8}, 1},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_eb_revoked"}},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("bptr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 8}},
										[]any{alSym("mlen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 16}},
										[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", 48}},
										[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
									},
									[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 12352},
									[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, 7},
									[]any{alSym("store"), alSym("i64"), alSym("pp"), 16, alSym("bptr")},
									[]any{alSym("store"), alSym("i64"), alSym("pp"), 24, alSym("mlen")},
									[]any{alSym("store"), alSym("i64"), alSym("pp"), 32, alSym("tok")},
									[]any{alSym("store"), alSym("i64"), alSym("pp"), 40, alSym("oid")},
									[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
								},
							},
						},
					},
				},
			},
		},
	}
}

// R2 sticky-gated deep transitive pre-scan (off-heap worklist + off-heap visited hash set, zero header writes).
// local
func xaAirRtW1dExtBytesPrescan() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_eb_vis_add",
			[]any{
				[]any{alSym("obj"), alSym("i64")},
				[]any{alSym("vp_slot"), alSym("i64")},
				[]any{alSym("vc_slot"), alSym("i64")},
				[]any{alSym("vn_slot"), alSym("i64")},
				[]any{alSym("vm_slot"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("wasm32"), []any{alSym("ret"), 0}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("vptr"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("vp_slot")}, 0},
							},
							[]any{
								alSym("vcap"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("vc_slot")}, 0},
							},
							[]any{
								alSym("vcnt"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("vn_slot")}, 0},
							},
							[]any{alSym("mask"), alSym("i64"), []any{alSym("-"), alSym("vcap"), 1}},
							[]any{
								alSym("j"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{
										alSym("shr"),
										[]any{alSym("*"), []any{alSym("shr"), alSym("obj"), 3}, -7046029254386353131},
										32,
									},
									alSym("mask"),
								},
							},
							[]any{
								alSym("k"),
								alSym("i64"),
								[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("vptr")}, alSym("j"), 8, 0},
							},
						},
						[]any{
							alSym("while"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("k"), 0},
								[]any{alSym("!="), alSym("k"), alSym("obj")},
							},
							[]any{
								alSym("set!"),
								alSym("j"),
								[]any{alSym("and"), []any{alSym("+"), alSym("j"), 1}, alSym("mask")},
							},
							[]any{
								alSym("set!"),
								alSym("k"),
								[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("vptr")}, alSym("j"), 8, 0},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("k"), alSym("obj")}, []any{alSym("ret"), 1}},
						[]any{
							alSym("if"),
							[]any{alSym("u>="), []any{alSym("shl"), []any{alSym("+"), alSym("vcnt"), 1}, 1}, alSym("vcap")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("ncap"), alSym("i64"), []any{alSym("shl"), alSym("vcap"), 1}},
									[]any{
										alSym("nbuf"),
										alSym("i64"),
										[]any{alSym("call"), "rt_pal_mmap_anon", []any{alSym("shl"), alSym("ncap"), 3}},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("<="), alSym("nbuf"), 0},
										[]any{alSym("u>"), alSym("nbuf"), -4096},
									},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("nmask"), alSym("i64"), []any{alSym("-"), alSym("ncap"), 1}},
										[]any{alSym("i"), alSym("i64"), 0},
									},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("i"), alSym("vcap")},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("ok"),
													alSym("i64"),
													[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("vptr")}, alSym("i"), 8, 0},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("ok"), 0},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("nj"),
															alSym("i64"),
															[]any{
																alSym("and"),
																[]any{
																	alSym("shr"),
																	[]any{alSym("*"), []any{alSym("shr"), alSym("ok"), 3}, -7046029254386353131},
																	32,
																},
																alSym("nmask"),
															},
														},
													},
													[]any{
														alSym("while"),
														[]any{
															alSym("!="),
															[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("nbuf")}, alSym("nj"), 8, 0},
															0,
														},
														[]any{
															alSym("set!"),
															alSym("nj"),
															[]any{alSym("and"), []any{alSym("+"), alSym("nj"), 1}, alSym("nmask")},
														},
													},
													[]any{
														alSym("storex"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), alSym("nbuf")},
														alSym("nj"),
														8,
														0,
														alSym("ok"),
													},
												},
											},
										},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("vm_slot")}, 0},
										0,
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("_u"),
												alSym("i64"),
												[]any{alSym("call"), "rt_pal_munmap", alSym("vptr"), []any{alSym("shl"), alSym("vcap"), 3}},
											},
										},
										[]any{alSym("progn")},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("vp_slot")},
									0,
									alSym("nbuf"),
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("vc_slot")},
									0,
									alSym("ncap"),
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("vm_slot")}, 0, 1},
								[]any{alSym("set!"), alSym("vptr"), alSym("nbuf")},
								[]any{alSym("set!"), alSym("mask"), []any{alSym("-"), alSym("ncap"), 1}},
								[]any{
									alSym("set!"),
									alSym("j"),
									[]any{
										alSym("and"),
										[]any{
											alSym("shr"),
											[]any{alSym("*"), []any{alSym("shr"), alSym("obj"), 3}, -7046029254386353131},
											32,
										},
										alSym("mask"),
									},
								},
								[]any{
									alSym("while"),
									[]any{
										alSym("!="),
										[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("vptr")}, alSym("j"), 8, 0},
										0,
									},
									[]any{
										alSym("set!"),
										alSym("j"),
										[]any{alSym("and"), []any{alSym("+"), alSym("j"), 1}, alSym("mask")},
									},
								},
							},
						},
						[]any{
							alSym("storex"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("vptr")},
							alSym("j"),
							8,
							0,
							alSym("obj"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("vn_slot")},
							0,
							[]any{alSym("+"), alSym("vcnt"), 1},
						},
						[]any{alSym("ret"), 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ext_bytes_prescan_no_host_chk",
			[]any{[]any{alSym("root_i"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("wasm32"), []any{alSym("ret"), 0}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_ext_bytes_state"}},
									0,
								},
								2,
							},
							0,
						},
						[]any{alSym("ret"), 0},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("rtg"), alSym("i64"), []any{alSym("and"), alSym("root_i"), 7}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("rtg"), 0},
								[]any{alSym("=="), alSym("root_i"), 7},
								[]any{alSym("=="), alSym("rtg"), 3},
							},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("wl_stk"), alSym("ptr"), []any{alSym("alloca"), 512}},
							[]any{alSym("vis_stk"), alSym("ptr"), []any{alSym("alloca"), 1024}},
							[]any{alSym("vp_slot"), alSym("ptr"), []any{alSym("alloca"), 8}},
							[]any{alSym("vc_slot"), alSym("ptr"), []any{alSym("alloca"), 8}},
							[]any{alSym("vn_slot"), alSym("ptr"), []any{alSym("alloca"), 8}},
							[]any{alSym("vm_slot"), alSym("ptr"), []any{alSym("alloca"), 8}},
							[]any{alSym("wl_ptr"), alSym("i64"), []any{alSym("ptr->i64"), alSym("wl_stk")}},
							[]any{alSym("wl_cap"), alSym("i64"), 64},
							[]any{alSym("wl_len"), alSym("i64"), 1},
							[]any{alSym("wl_mmap"), alSym("i64"), 0},
							[]any{alSym("found"), alSym("i64"), 0},
						},
						[]any{alSym("memset"), alSym("vis_stk"), []any{alSym("trunc"), alSym("i8"), 0}, 1024},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("vp_slot"),
							0,
							[]any{alSym("ptr->i64"), alSym("vis_stk")},
						},
						[]any{alSym("store"), alSym("i64"), alSym("vc_slot"), 0, 128},
						[]any{alSym("store"), alSym("i64"), alSym("vn_slot"), 0, 0},
						[]any{alSym("store"), alSym("i64"), alSym("vm_slot"), 0, 0},
						[]any{alSym("store"), alSym("i64"), alSym("wl_stk"), 0, alSym("root_i")},
						[]any{
							alSym("while"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("found"), 0},
								[]any{alSym(">"), alSym("wl_len"), 0},
							},
							[]any{alSym("set!"), alSym("wl_len"), []any{alSym("-"), alSym("wl_len"), 1}},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("w"),
										alSym("i64"),
										[]any{
											alSym("loadx"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("wl_ptr")},
											alSym("wl_len"),
											8,
											0,
										},
									},
									[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("=="), alSym("tg"), 0},
										[]any{alSym("=="), alSym("w"), 7},
										[]any{alSym("=="), alSym("tg"), 3},
									},
									[]any{alSym("continue")},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("w"), alSym("tg")}},
										[]any{
											alSym("seen"),
											alSym("i64"),
											[]any{
												alSym("call"),
												"rt_w1d_eb_vis_add",
												alSym("obj"),
												[]any{alSym("ptr->i64"), alSym("vp_slot")},
												[]any{alSym("ptr->i64"), alSym("vc_slot")},
												[]any{alSym("ptr->i64"), alSym("vn_slot")},
												[]any{alSym("ptr->i64"), alSym("vm_slot")},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("seen"), 0},
										[]any{alSym("progn"), []any{alSym("set!"), alSym("found"), 1}, []any{alSym("break")}},
									},
									[]any{alSym("if"), []any{alSym("!="), alSym("seen"), 0}, []any{alSym("continue")}},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("hdr"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 0},
											},
											[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
											[]any{alSym("totb"), alSym("i64"), []any{alSym("shr"), alSym("hdr"), 8}},
											[]any{alSym("sb"), alSym("i64"), 0},
											[]any{alSym("se"), alSym("i64"), 0},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym("=="), alSym("sub"), 96},
												[]any{
													alSym("and"),
													[]any{alSym("=="), alSym("sub"), 64},
													[]any{
														alSym("=="),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
														7,
													},
												},
											},
											[]any{alSym("progn"), []any{alSym("set!"), alSym("found"), 1}, []any{alSym("break")}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("sub"), 8},
											[]any{
												alSym("progn"),
												[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("obj"), 8}},
												[]any{alSym("set!"), alSym("se"), []any{alSym("+"), alSym("obj"), 24}},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("=="), alSym("sub"), 24},
													[]any{alSym("=="), alSym("sub"), 40},
													[]any{alSym("=="), alSym("sub"), 64},
													[]any{alSym("=="), alSym("sub"), 120},
													[]any{alSym("=="), alSym("sub"), 152},
													[]any{alSym("=="), alSym("sub"), 176},
													[]any{alSym("=="), alSym("sub"), 200},
												},
												[]any{
													alSym("progn"),
													[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("obj"), 8}},
													[]any{alSym("set!"), alSym("se"), []any{alSym("+"), alSym("obj"), 16}},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("sub"), 168},
													[]any{
														alSym("progn"),
														[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("obj"), 16}},
														[]any{alSym("set!"), alSym("se"), []any{alSym("+"), alSym("obj"), 24}},
													},
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("sub"), 32},
														[]any{
															alSym("progn"),
															[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("obj"), 32}},
															[]any{alSym("set!"), alSym("se"), []any{alSym("+"), alSym("obj"), alSym("totb")}},
														},
														[]any{
															alSym("if"),
															[]any{alSym("=="), alSym("sub"), 104},
															[]any{
																alSym("progn"),
																[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("obj"), 16}},
																[]any{
																	alSym("set!"),
																	alSym("se"),
																	[]any{
																		alSym("+"),
																		[]any{alSym("+"), alSym("obj"), 16},
																		[]any{
																			alSym("shl"),
																			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
																			3,
																		},
																	},
																},
															},
															[]any{
																alSym("if"),
																[]any{alSym("=="), alSym("sub"), 232},
																[]any{
																	alSym("progn"),
																	[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("obj"), 16}},
																	[]any{alSym("set!"), alSym("se"), []any{alSym("+"), alSym("obj"), alSym("totb")}},
																},
															},
														},
													},
												},
											},
										},
										[]any{
											alSym("while"),
											[]any{alSym("u<"), alSym("sb"), alSym("se")},
											[]any{
												alSym("let*"),
												[]any{
													[]any{
														alSym("cw"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 0},
													},
													[]any{alSym("ctg"), alSym("i64"), []any{alSym("and"), alSym("cw"), 7}},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("and"),
														[]any{alSym("!="), alSym("ctg"), 0},
														[]any{alSym("!="), alSym("cw"), 7},
														[]any{alSym("!="), alSym("ctg"), 3},
													},
													[]any{
														alSym("progn"),
														[]any{
															alSym("if"),
															[]any{alSym(">="), alSym("wl_len"), alSym("wl_cap")},
															[]any{
																alSym("let*"),
																[]any{
																	[]any{alSym("ncap"), alSym("i64"), []any{alSym("shl"), alSym("wl_cap"), 1}},
																	[]any{
																		alSym("nbuf"),
																		alSym("i64"),
																		[]any{alSym("call"), "rt_pal_mmap_anon", []any{alSym("shl"), alSym("ncap"), 3}},
																	},
																},
																[]any{
																	alSym("if"),
																	[]any{
																		alSym("or"),
																		[]any{alSym("<="), alSym("nbuf"), 0},
																		[]any{alSym("u>"), alSym("nbuf"), -4096},
																	},
																	[]any{alSym("progn"), []any{alSym("set!"), alSym("found"), 1}, []any{alSym("break")}},
																},
																[]any{
																	alSym("memcpy"),
																	[]any{alSym("i64->ptr"), alSym("nbuf")},
																	[]any{alSym("i64->ptr"), alSym("wl_ptr")},
																	[]any{alSym("shl"), alSym("wl_len"), 3},
																},
																[]any{
																	alSym("if"),
																	[]any{alSym("!="), alSym("wl_mmap"), 0},
																	[]any{
																		alSym("let"),
																		[]any{
																			[]any{
																				alSym("_u1"),
																				alSym("i64"),
																				[]any{alSym("call"), "rt_pal_munmap", alSym("wl_ptr"), []any{alSym("shl"), alSym("wl_cap"), 3}},
																			},
																		},
																		[]any{alSym("progn")},
																	},
																},
																[]any{alSym("set!"), alSym("wl_ptr"), alSym("nbuf")},
																[]any{alSym("set!"), alSym("wl_cap"), alSym("ncap")},
																[]any{alSym("set!"), alSym("wl_mmap"), 1},
															},
														},
														[]any{
															alSym("storex"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), alSym("wl_ptr")},
															alSym("wl_len"),
															8,
															0,
															alSym("cw"),
														},
														[]any{alSym("set!"), alSym("wl_len"), []any{alSym("+"), alSym("wl_len"), 1}},
													},
												},
											},
											[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("sb"), 8}},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("wl_mmap"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("_u2"),
										alSym("i64"),
										[]any{alSym("call"), "rt_pal_munmap", alSym("wl_ptr"), []any{alSym("shl"), alSym("wl_cap"), 3}},
									},
								},
								[]any{alSym("progn")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("vm_slot"), 0}, 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("_u3"),
										alSym("i64"),
										[]any{
											alSym("call"),
											"rt_pal_munmap",
											[]any{alSym("load"), alSym("i64"), alSym("vp_slot"), 0},
											[]any{alSym("shl"), []any{alSym("load"), alSym("i64"), alSym("vc_slot"), 0}, 3},
										},
									},
								},
								[]any{alSym("progn")},
							},
						},
						[]any{alSym("ret"), alSym("found")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ext_bytes_prescan_no_host",
			[]any{[]any{alSym("root_i"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("wasm32"), []any{alSym("ret")}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_ext_bytes_state"}},
									0,
								},
								2,
							},
							0,
						},
						[]any{alSym("ret")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("call"), "rt_ext_bytes_prescan_no_host_chk", alSym("root_i")}, 0},
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_eb_escape"}},
					},
					[]any{alSym("ret")},
				},
			},
		},
	}
}

// Windows x64 2-accumulator AVX2+FMA arm of `rt_w1x_f32_dot_ext_simd` (stays within Win64's 6 volatile xmm0..xmm5).
// local
func xaAirRtW1dExtBytesF32DotWin() any {
	return []any{
		alSym("windows"),
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("pa"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pa_i")}},
				[]any{alSym("pb"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pb_i")}},
				[]any{alSym("k"), alSym("i64"), 0},
				[]any{alSym("acc"), alSym("f64"), []any{alSym("f"), 0.0}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
							0,
						},
						0,
					},
					[]any{alSym(">="), alSym("dim"), 8},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("y0"),
							[]any{alSym("vec"), alSym("f32"), 8},
							[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 8}},
						},
						[]any{
							alSym("y1"),
							[]any{alSym("vec"), alSym("f32"), 8},
							[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 8}},
						},
						[]any{alSym("lim16"), alSym("i64"), []any{alSym("and"), alSym("dim"), -16}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("lim16")},
						[]any{
							alSym("set!"),
							alSym("y0"),
							[]any{
								alSym("vfma"),
								[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 0},
								[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 0},
								alSym("y0"),
							},
						},
						[]any{
							alSym("set!"),
							alSym("y1"),
							[]any{
								alSym("vfma"),
								[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 32},
								[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 32},
								alSym("y1"),
							},
						},
						[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 64}},
						[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 64}},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 16}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<="), []any{alSym("+"), alSym("k"), 8}, alSym("dim")},
						[]any{
							alSym("progn"),
							[]any{
								alSym("set!"),
								alSym("y0"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 0},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 0},
									alSym("y0"),
								},
							},
							[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 32}},
							[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 32}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("sv"),
								[]any{alSym("vec"), alSym("f32"), 8},
								[]any{alSym("vadd"), alSym("y0"), alSym("y1")},
							},
							[]any{
								alSym("wv"),
								[]any{alSym("vec"), alSym("f64"), 4},
								[]any{
									alSym("vadd"),
									[]any{
										alSym("vwiden"),
										[]any{alSym("vec"), alSym("f64"), 4},
										[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 4}, alSym("sv"), 0},
									},
									[]any{
										alSym("vwiden"),
										[]any{alSym("vec"), alSym("f64"), 4},
										[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 4}, alSym("sv"), 1},
									},
								},
							},
							[]any{
								alSym("hv"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{
									alSym("vadd"),
									[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wv"), 0},
									[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wv"), 1},
								},
							},
						},
						[]any{alSym("vzeroupper")},
						[]any{
							alSym("set!"),
							alSym("acc"),
							[]any{
								alSym("fadd"),
								[]any{alSym("vget"), alSym("f64"), alSym("hv"), 0},
								[]any{alSym("vget"), alSym("f64"), alSym("hv"), 1},
							},
						},
					},
				},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("k"), alSym("dim")},
				[]any{
					alSym("set!"),
					alSym("acc"),
					[]any{
						alSym("fadd"),
						alSym("acc"),
						[]any{
							alSym("fmul"),
							[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 0}},
							[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pb"), 0}},
						},
					},
				},
				[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 4}},
				[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 4}},
				[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
			},
			[]any{alSym("ret"), alSym("acc")},
		},
	}
}

// Wave P2-1b SIMD f32 dot kernel over unaligned raw byte pointer `pa` (`ext-bytes`) and `pb` (`f32-vec`).
// local
func xaAirRtW1dExtBytesF32DotSimd() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1x_f32_dot_ext_simd",
			[]any{
				[]any{alSym("pa_i"), alSym("i64")},
				[]any{alSym("pb_i"), alSym("i64")},
				[]any{alSym("dim"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				xaAirRtW1dExtBytesF32DotWin(),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("pa"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pa_i")}},
							[]any{alSym("pb"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pb_i")}},
							[]any{alSym("k"), alSym("i64"), 0},
							[]any{alSym("acc"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("!="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
										0,
									},
									0,
								},
								[]any{alSym(">="), alSym("dim"), 8},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("y0"),
										[]any{alSym("vec"), alSym("f32"), 8},
										[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 8}},
									},
									[]any{
										alSym("y1"),
										[]any{alSym("vec"), alSym("f32"), 8},
										[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 8}},
									},
									[]any{
										alSym("y2"),
										[]any{alSym("vec"), alSym("f32"), 8},
										[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 8}},
									},
									[]any{
										alSym("y3"),
										[]any{alSym("vec"), alSym("f32"), 8},
										[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 8}},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("lim64"), alSym("i64"), []any{alSym("and"), alSym("dim"), -64}}},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("k"), alSym("lim64")},
										[]any{
											alSym("set!"),
											alSym("y0"),
											[]any{
												alSym("vfma"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 0},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 0},
												alSym("y0"),
											},
										},
										[]any{
											alSym("set!"),
											alSym("y1"),
											[]any{
												alSym("vfma"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 32},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 32},
												alSym("y1"),
											},
										},
										[]any{
											alSym("set!"),
											alSym("y2"),
											[]any{
												alSym("vfma"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 64},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 64},
												alSym("y2"),
											},
										},
										[]any{
											alSym("set!"),
											alSym("y3"),
											[]any{
												alSym("vfma"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 96},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 96},
												alSym("y3"),
											},
										},
										[]any{
											alSym("set!"),
											alSym("y0"),
											[]any{
												alSym("vfma"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 128},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 128},
												alSym("y0"),
											},
										},
										[]any{
											alSym("set!"),
											alSym("y1"),
											[]any{
												alSym("vfma"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 160},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 160},
												alSym("y1"),
											},
										},
										[]any{
											alSym("set!"),
											alSym("y2"),
											[]any{
												alSym("vfma"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 192},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 192},
												alSym("y2"),
											},
										},
										[]any{
											alSym("set!"),
											alSym("y3"),
											[]any{
												alSym("vfma"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 224},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 224},
												alSym("y3"),
											},
										},
										[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 256}},
										[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 256}},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 64}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<="), []any{alSym("+"), alSym("k"), 32}, alSym("dim")},
									[]any{
										alSym("progn"),
										[]any{
											alSym("set!"),
											alSym("y0"),
											[]any{
												alSym("vfma"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 0},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 0},
												alSym("y0"),
											},
										},
										[]any{
											alSym("set!"),
											alSym("y1"),
											[]any{
												alSym("vfma"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 32},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 32},
												alSym("y1"),
											},
										},
										[]any{
											alSym("set!"),
											alSym("y2"),
											[]any{
												alSym("vfma"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 64},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 64},
												alSym("y2"),
											},
										},
										[]any{
											alSym("set!"),
											alSym("y3"),
											[]any{
												alSym("vfma"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 96},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 96},
												alSym("y3"),
											},
										},
										[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 128}},
										[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 128}},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 32}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<="), []any{alSym("+"), alSym("k"), 16}, alSym("dim")},
									[]any{
										alSym("progn"),
										[]any{
											alSym("set!"),
											alSym("y0"),
											[]any{
												alSym("vfma"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 0},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 0},
												alSym("y0"),
											},
										},
										[]any{
											alSym("set!"),
											alSym("y1"),
											[]any{
												alSym("vfma"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 32},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 32},
												alSym("y1"),
											},
										},
										[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 64}},
										[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 64}},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 16}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<="), []any{alSym("+"), alSym("k"), 8}, alSym("dim")},
									[]any{
										alSym("progn"),
										[]any{
											alSym("set!"),
											alSym("y0"),
											[]any{
												alSym("vfma"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 0},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 0},
												alSym("y0"),
											},
										},
										[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 32}},
										[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 32}},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
									},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("sv"),
											[]any{alSym("vec"), alSym("f32"), 8},
											[]any{
												alSym("vadd"),
												[]any{alSym("vadd"), alSym("y0"), alSym("y2")},
												[]any{alSym("vadd"), alSym("y1"), alSym("y3")},
											},
										},
										[]any{
											alSym("wv"),
											[]any{alSym("vec"), alSym("f64"), 4},
											[]any{
												alSym("vadd"),
												[]any{
													alSym("vwiden"),
													[]any{alSym("vec"), alSym("f64"), 4},
													[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 4}, alSym("sv"), 0},
												},
												[]any{
													alSym("vwiden"),
													[]any{alSym("vec"), alSym("f64"), 4},
													[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 4}, alSym("sv"), 1},
												},
											},
										},
										[]any{
											alSym("hv"),
											[]any{alSym("vec"), alSym("f64"), 2},
											[]any{
												alSym("vadd"),
												[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wv"), 0},
												[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wv"), 1},
											},
										},
									},
									[]any{alSym("vzeroupper")},
									[]any{
										alSym("set!"),
										alSym("acc"),
										[]any{
											alSym("fadd"),
											[]any{alSym("vget"), alSym("f64"), alSym("hv"), 0},
											[]any{alSym("vget"), alSym("f64"), alSym("hv"), 1},
										},
									},
								},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("dim")},
							[]any{
								alSym("set!"),
								alSym("acc"),
								[]any{
									alSym("fadd"),
									alSym("acc"),
									[]any{
										alSym("fmul"),
										[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 0}},
										[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pb"), 0}},
									},
								},
							},
							[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 4}},
							[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 4}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
						},
						[]any{alSym("ret"), alSym("acc")},
					},
				},
				[]any{
					alSym("aarch64"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("pa"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pa_i")}},
							[]any{alSym("pb"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pb_i")}},
							[]any{
								alSym("n0"),
								[]any{alSym("vec"), alSym("f32"), 4},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 4}},
							},
							[]any{
								alSym("n1"),
								[]any{alSym("vec"), alSym("f32"), 4},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 4}},
							},
							[]any{
								alSym("n2"),
								[]any{alSym("vec"), alSym("f32"), 4},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 4}},
							},
							[]any{
								alSym("n3"),
								[]any{alSym("vec"), alSym("f32"), 4},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 4}},
							},
							[]any{alSym("lim16"), alSym("i64"), []any{alSym("and"), alSym("dim"), -16}},
							[]any{alSym("k"), alSym("i64"), 0},
							[]any{alSym("acc"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("lim16")},
							[]any{
								alSym("set!"),
								alSym("n0"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pa"), 0},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pb"), 0},
									alSym("n0"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("n1"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pa"), 16},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pb"), 16},
									alSym("n1"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("n2"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pa"), 32},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pb"), 32},
									alSym("n2"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("n3"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pa"), 48},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pb"), 48},
									alSym("n3"),
								},
							},
							[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 64}},
							[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 64}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 16}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<="), []any{alSym("+"), alSym("k"), 8}, alSym("dim")},
							[]any{
								alSym("progn"),
								[]any{
									alSym("set!"),
									alSym("n0"),
									[]any{
										alSym("vfma"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pa"), 0},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pb"), 0},
										alSym("n0"),
									},
								},
								[]any{
									alSym("set!"),
									alSym("n1"),
									[]any{
										alSym("vfma"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pa"), 16},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pb"), 16},
										alSym("n1"),
									},
								},
								[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 32}},
								[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 32}},
								[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<="), []any{alSym("+"), alSym("k"), 4}, alSym("dim")},
							[]any{
								alSym("progn"),
								[]any{
									alSym("set!"),
									alSym("n0"),
									[]any{
										alSym("vfma"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pa"), 0},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pb"), 0},
										alSym("n0"),
									},
								},
								[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 16}},
								[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 16}},
								[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 4}},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("lo"),
									[]any{alSym("vec"), alSym("f32"), 4},
									[]any{alSym("vadd"), alSym("n0"), alSym("n2")},
								},
								[]any{
									alSym("hi"),
									[]any{alSym("vec"), alSym("f32"), 4},
									[]any{alSym("vadd"), alSym("n1"), alSym("n3")},
								},
								[]any{
									alSym("w01"),
									[]any{alSym("vec"), alSym("f64"), 2},
									[]any{
										alSym("vadd"),
										[]any{
											alSym("vwiden"),
											[]any{alSym("vec"), alSym("f64"), 2},
											[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 2}, alSym("lo"), 0},
										},
										[]any{
											alSym("vwiden"),
											[]any{alSym("vec"), alSym("f64"), 2},
											[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 2}, alSym("hi"), 0},
										},
									},
								},
								[]any{
									alSym("w23"),
									[]any{alSym("vec"), alSym("f64"), 2},
									[]any{
										alSym("vadd"),
										[]any{
											alSym("vwiden"),
											[]any{alSym("vec"), alSym("f64"), 2},
											[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 2}, alSym("lo"), 1},
										},
										[]any{
											alSym("vwiden"),
											[]any{alSym("vec"), alSym("f64"), 2},
											[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 2}, alSym("hi"), 1},
										},
									},
								},
								[]any{
									alSym("h"),
									[]any{alSym("vec"), alSym("f64"), 2},
									[]any{alSym("vadd"), alSym("w01"), alSym("w23")},
								},
							},
							[]any{
								alSym("set!"),
								alSym("acc"),
								[]any{
									alSym("fadd"),
									[]any{alSym("vget"), alSym("f64"), alSym("h"), 0},
									[]any{alSym("vget"), alSym("f64"), alSym("h"), 1},
								},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("dim")},
							[]any{
								alSym("set!"),
								alSym("acc"),
								[]any{
									alSym("fadd"),
									alSym("acc"),
									[]any{
										alSym("fmul"),
										[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 0}},
										[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pb"), 0}},
									},
								},
							},
							[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 4}},
							[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 4}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
						},
						[]any{alSym("ret"), alSym("acc")},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("pa"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pa_i")}},
							[]any{alSym("pb"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pb_i")}},
							[]any{alSym("k"), alSym("i64"), 0},
							[]any{alSym("acc"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("dim")},
							[]any{
								alSym("set!"),
								alSym("acc"),
								[]any{
									alSym("fadd"),
									alSym("acc"),
									[]any{
										alSym("fmul"),
										[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 0}},
										[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pb"), 0}},
									},
								},
							},
							[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 4}},
							[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 4}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
						},
						[]any{alSym("ret"), alSym("acc")},
					},
				},
			},
		},
	}
}

// Windows x64 2-accumulator AVX2+FMA arm of `rt_w1x_f32_l2_ext_simd` (peak 5 YMMs, fits Win64 xmm0..xmm5).
// local
func xaAirRtW1dExtBytesF32L2Win() any {
	return []any{
		alSym("windows"),
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("pa"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pa_i")}},
				[]any{alSym("pb"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pb_i")}},
				[]any{alSym("k"), alSym("i64"), 0},
				[]any{alSym("acc"), alSym("f64"), []any{alSym("f"), 0.0}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
							0,
						},
						0,
					},
					[]any{alSym(">="), alSym("dim"), 8},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("y0"),
							[]any{alSym("vec"), alSym("f32"), 8},
							[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 8}},
						},
						[]any{
							alSym("y1"),
							[]any{alSym("vec"), alSym("f32"), 8},
							[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 8}},
						},
						[]any{
							alSym("neg1"),
							[]any{alSym("vec"), alSym("f32"), 8},
							[]any{
								alSym("vbcast"),
								[]any{alSym("vec"), alSym("f32"), 8},
								[]any{alSym("f64->f32"), []any{alSym("f"), -1.0}},
							},
						},
						[]any{alSym("lim16"), alSym("i64"), []any{alSym("and"), alSym("dim"), -16}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("lim16")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("d0"),
									[]any{alSym("vec"), alSym("f32"), 8},
									[]any{
										alSym("vfma"),
										alSym("neg1"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 0},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 0},
									},
								},
							},
							[]any{alSym("set!"), alSym("y0"), []any{alSym("vfma"), alSym("d0"), alSym("d0"), alSym("y0")}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("d1"),
									[]any{alSym("vec"), alSym("f32"), 8},
									[]any{
										alSym("vfma"),
										alSym("neg1"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 32},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 32},
									},
								},
							},
							[]any{alSym("set!"), alSym("y1"), []any{alSym("vfma"), alSym("d1"), alSym("d1"), alSym("y1")}},
						},
						[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 64}},
						[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 64}},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 16}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<="), []any{alSym("+"), alSym("k"), 8}, alSym("dim")},
						[]any{
							alSym("progn"),
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("d0"),
										[]any{alSym("vec"), alSym("f32"), 8},
										[]any{
											alSym("vfma"),
											alSym("neg1"),
											[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 0},
											[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 0},
										},
									},
								},
								[]any{alSym("set!"), alSym("y0"), []any{alSym("vfma"), alSym("d0"), alSym("d0"), alSym("y0")}},
							},
							[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 32}},
							[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 32}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("sv"),
								[]any{alSym("vec"), alSym("f32"), 8},
								[]any{alSym("vadd"), alSym("y0"), alSym("y1")},
							},
							[]any{
								alSym("wv"),
								[]any{alSym("vec"), alSym("f64"), 4},
								[]any{
									alSym("vadd"),
									[]any{
										alSym("vwiden"),
										[]any{alSym("vec"), alSym("f64"), 4},
										[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 4}, alSym("sv"), 0},
									},
									[]any{
										alSym("vwiden"),
										[]any{alSym("vec"), alSym("f64"), 4},
										[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 4}, alSym("sv"), 1},
									},
								},
							},
							[]any{
								alSym("hv"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{
									alSym("vadd"),
									[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wv"), 0},
									[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wv"), 1},
								},
							},
						},
						[]any{alSym("vzeroupper")},
						[]any{
							alSym("set!"),
							alSym("acc"),
							[]any{
								alSym("fadd"),
								[]any{alSym("vget"), alSym("f64"), alSym("hv"), 0},
								[]any{alSym("vget"), alSym("f64"), alSym("hv"), 1},
							},
						},
					},
				},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("k"), alSym("dim")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("df"),
							alSym("f64"),
							[]any{
								alSym("fsub"),
								[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 0}},
								[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pb"), 0}},
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("acc"),
						[]any{alSym("fadd"), alSym("acc"), []any{alSym("fmul"), alSym("df"), alSym("df")}},
					},
				},
				[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 4}},
				[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 4}},
				[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
			},
			[]any{alSym("ret"), alSym("acc")},
		},
	}
}

// Wave P2-1b SIMD f32 squared L2 kernel over unaligned raw byte pointer `pa` (`ext-bytes`) and `pb` (`f32-vec`).
// local
func xaAirRtW1dExtBytesF32L2Simd() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1x_f32_l2_ext_simd",
			[]any{
				[]any{alSym("pa_i"), alSym("i64")},
				[]any{alSym("pb_i"), alSym("i64")},
				[]any{alSym("dim"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				xaAirRtW1dExtBytesF32L2Win(),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("pa"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pa_i")}},
							[]any{alSym("pb"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pb_i")}},
							[]any{alSym("k"), alSym("i64"), 0},
							[]any{alSym("acc"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("!="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
										0,
									},
									0,
								},
								[]any{alSym(">="), alSym("dim"), 8},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("y0"),
										[]any{alSym("vec"), alSym("f32"), 8},
										[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 8}},
									},
									[]any{
										alSym("y1"),
										[]any{alSym("vec"), alSym("f32"), 8},
										[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 8}},
									},
									[]any{
										alSym("y2"),
										[]any{alSym("vec"), alSym("f32"), 8},
										[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 8}},
									},
									[]any{
										alSym("y3"),
										[]any{alSym("vec"), alSym("f32"), 8},
										[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 8}},
									},
									[]any{
										alSym("neg1"),
										[]any{alSym("vec"), alSym("f32"), 8},
										[]any{
											alSym("vbcast"),
											[]any{alSym("vec"), alSym("f32"), 8},
											[]any{alSym("f64->f32"), []any{alSym("f"), -1.0}},
										},
									},
									[]any{alSym("lim32"), alSym("i64"), []any{alSym("and"), alSym("dim"), -32}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("lim32")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("d0"),
												[]any{alSym("vec"), alSym("f32"), 8},
												[]any{
													alSym("vfma"),
													alSym("neg1"),
													[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 0},
													[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 0},
												},
											},
											[]any{
												alSym("d1"),
												[]any{alSym("vec"), alSym("f32"), 8},
												[]any{
													alSym("vfma"),
													alSym("neg1"),
													[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 32},
													[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 32},
												},
											},
											[]any{
												alSym("d2"),
												[]any{alSym("vec"), alSym("f32"), 8},
												[]any{
													alSym("vfma"),
													alSym("neg1"),
													[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 64},
													[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 64},
												},
											},
											[]any{
												alSym("d3"),
												[]any{alSym("vec"), alSym("f32"), 8},
												[]any{
													alSym("vfma"),
													alSym("neg1"),
													[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 96},
													[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 96},
												},
											},
										},
										[]any{alSym("set!"), alSym("y0"), []any{alSym("vfma"), alSym("d0"), alSym("d0"), alSym("y0")}},
										[]any{alSym("set!"), alSym("y1"), []any{alSym("vfma"), alSym("d1"), alSym("d1"), alSym("y1")}},
										[]any{alSym("set!"), alSym("y2"), []any{alSym("vfma"), alSym("d2"), alSym("d2"), alSym("y2")}},
										[]any{alSym("set!"), alSym("y3"), []any{alSym("vfma"), alSym("d3"), alSym("d3"), alSym("y3")}},
									},
									[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 128}},
									[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 128}},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 32}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<="), []any{alSym("+"), alSym("k"), 16}, alSym("dim")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("d0"),
												[]any{alSym("vec"), alSym("f32"), 8},
												[]any{
													alSym("vfma"),
													alSym("neg1"),
													[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 0},
													[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 0},
												},
											},
											[]any{
												alSym("d1"),
												[]any{alSym("vec"), alSym("f32"), 8},
												[]any{
													alSym("vfma"),
													alSym("neg1"),
													[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 32},
													[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 32},
												},
											},
										},
										[]any{alSym("set!"), alSym("y0"), []any{alSym("vfma"), alSym("d0"), alSym("d0"), alSym("y0")}},
										[]any{alSym("set!"), alSym("y1"), []any{alSym("vfma"), alSym("d1"), alSym("d1"), alSym("y1")}},
										[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 64}},
										[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 64}},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 16}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<="), []any{alSym("+"), alSym("k"), 8}, alSym("dim")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("d0"),
												[]any{alSym("vec"), alSym("f32"), 8},
												[]any{
													alSym("vfma"),
													alSym("neg1"),
													[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 0},
													[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 0},
												},
											},
										},
										[]any{alSym("set!"), alSym("y0"), []any{alSym("vfma"), alSym("d0"), alSym("d0"), alSym("y0")}},
										[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 32}},
										[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 32}},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
									},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("sv"),
											[]any{alSym("vec"), alSym("f32"), 8},
											[]any{
												alSym("vadd"),
												[]any{alSym("vadd"), alSym("y0"), alSym("y2")},
												[]any{alSym("vadd"), alSym("y1"), alSym("y3")},
											},
										},
										[]any{
											alSym("wv"),
											[]any{alSym("vec"), alSym("f64"), 4},
											[]any{
												alSym("vadd"),
												[]any{
													alSym("vwiden"),
													[]any{alSym("vec"), alSym("f64"), 4},
													[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 4}, alSym("sv"), 0},
												},
												[]any{
													alSym("vwiden"),
													[]any{alSym("vec"), alSym("f64"), 4},
													[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 4}, alSym("sv"), 1},
												},
											},
										},
										[]any{
											alSym("hv"),
											[]any{alSym("vec"), alSym("f64"), 2},
											[]any{
												alSym("vadd"),
												[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wv"), 0},
												[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wv"), 1},
											},
										},
									},
									[]any{alSym("vzeroupper")},
									[]any{
										alSym("set!"),
										alSym("acc"),
										[]any{
											alSym("fadd"),
											[]any{alSym("vget"), alSym("f64"), alSym("hv"), 0},
											[]any{alSym("vget"), alSym("f64"), alSym("hv"), 1},
										},
									},
								},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("dim")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("df"),
										alSym("f64"),
										[]any{
											alSym("fsub"),
											[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 0}},
											[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pb"), 0}},
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("acc"),
									[]any{alSym("fadd"), alSym("acc"), []any{alSym("fmul"), alSym("df"), alSym("df")}},
								},
							},
							[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 4}},
							[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 4}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
						},
						[]any{alSym("ret"), alSym("acc")},
					},
				},
				[]any{
					alSym("aarch64"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("pa"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pa_i")}},
							[]any{alSym("pb"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pb_i")}},
							[]any{
								alSym("n0"),
								[]any{alSym("vec"), alSym("f32"), 4},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 4}},
							},
							[]any{
								alSym("n1"),
								[]any{alSym("vec"), alSym("f32"), 4},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 4}},
							},
							[]any{
								alSym("n2"),
								[]any{alSym("vec"), alSym("f32"), 4},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 4}},
							},
							[]any{
								alSym("n3"),
								[]any{alSym("vec"), alSym("f32"), 4},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 4}},
							},
							[]any{
								alSym("neg1"),
								[]any{alSym("vec"), alSym("f32"), 4},
								[]any{
									alSym("vbcast"),
									[]any{alSym("vec"), alSym("f32"), 4},
									[]any{alSym("f64->f32"), []any{alSym("f"), -1.0}},
								},
							},
							[]any{alSym("lim16"), alSym("i64"), []any{alSym("and"), alSym("dim"), -16}},
							[]any{alSym("k"), alSym("i64"), 0},
							[]any{alSym("acc"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("lim16")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("d0"),
										[]any{alSym("vec"), alSym("f32"), 4},
										[]any{
											alSym("vfma"),
											alSym("neg1"),
											[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pb"), 0},
											[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pa"), 0},
										},
									},
									[]any{
										alSym("d1"),
										[]any{alSym("vec"), alSym("f32"), 4},
										[]any{
											alSym("vfma"),
											alSym("neg1"),
											[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pb"), 16},
											[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pa"), 16},
										},
									},
									[]any{
										alSym("d2"),
										[]any{alSym("vec"), alSym("f32"), 4},
										[]any{
											alSym("vfma"),
											alSym("neg1"),
											[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pb"), 32},
											[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pa"), 32},
										},
									},
									[]any{
										alSym("d3"),
										[]any{alSym("vec"), alSym("f32"), 4},
										[]any{
											alSym("vfma"),
											alSym("neg1"),
											[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pb"), 48},
											[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pa"), 48},
										},
									},
								},
								[]any{alSym("set!"), alSym("n0"), []any{alSym("vfma"), alSym("d0"), alSym("d0"), alSym("n0")}},
								[]any{alSym("set!"), alSym("n1"), []any{alSym("vfma"), alSym("d1"), alSym("d1"), alSym("n1")}},
								[]any{alSym("set!"), alSym("n2"), []any{alSym("vfma"), alSym("d2"), alSym("d2"), alSym("n2")}},
								[]any{alSym("set!"), alSym("n3"), []any{alSym("vfma"), alSym("d3"), alSym("d3"), alSym("n3")}},
							},
							[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 64}},
							[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 64}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 16}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<="), []any{alSym("+"), alSym("k"), 8}, alSym("dim")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("d0"),
										[]any{alSym("vec"), alSym("f32"), 4},
										[]any{
											alSym("vfma"),
											alSym("neg1"),
											[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pb"), 0},
											[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pa"), 0},
										},
									},
									[]any{
										alSym("d1"),
										[]any{alSym("vec"), alSym("f32"), 4},
										[]any{
											alSym("vfma"),
											alSym("neg1"),
											[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pb"), 16},
											[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pa"), 16},
										},
									},
								},
								[]any{alSym("set!"), alSym("n0"), []any{alSym("vfma"), alSym("d0"), alSym("d0"), alSym("n0")}},
								[]any{alSym("set!"), alSym("n1"), []any{alSym("vfma"), alSym("d1"), alSym("d1"), alSym("n1")}},
								[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 32}},
								[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 32}},
								[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<="), []any{alSym("+"), alSym("k"), 4}, alSym("dim")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("d0"),
										[]any{alSym("vec"), alSym("f32"), 4},
										[]any{
											alSym("vfma"),
											alSym("neg1"),
											[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pb"), 0},
											[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pa"), 0},
										},
									},
								},
								[]any{alSym("set!"), alSym("n0"), []any{alSym("vfma"), alSym("d0"), alSym("d0"), alSym("n0")}},
								[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 16}},
								[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 16}},
								[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 4}},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("lo"),
									[]any{alSym("vec"), alSym("f32"), 4},
									[]any{alSym("vadd"), alSym("n0"), alSym("n2")},
								},
								[]any{
									alSym("hi"),
									[]any{alSym("vec"), alSym("f32"), 4},
									[]any{alSym("vadd"), alSym("n1"), alSym("n3")},
								},
								[]any{
									alSym("w01"),
									[]any{alSym("vec"), alSym("f64"), 2},
									[]any{
										alSym("vadd"),
										[]any{
											alSym("vwiden"),
											[]any{alSym("vec"), alSym("f64"), 2},
											[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 2}, alSym("lo"), 0},
										},
										[]any{
											alSym("vwiden"),
											[]any{alSym("vec"), alSym("f64"), 2},
											[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 2}, alSym("hi"), 0},
										},
									},
								},
								[]any{
									alSym("w23"),
									[]any{alSym("vec"), alSym("f64"), 2},
									[]any{
										alSym("vadd"),
										[]any{
											alSym("vwiden"),
											[]any{alSym("vec"), alSym("f64"), 2},
											[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 2}, alSym("lo"), 1},
										},
										[]any{
											alSym("vwiden"),
											[]any{alSym("vec"), alSym("f64"), 2},
											[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 2}, alSym("hi"), 1},
										},
									},
								},
								[]any{
									alSym("h"),
									[]any{alSym("vec"), alSym("f64"), 2},
									[]any{alSym("vadd"), alSym("w01"), alSym("w23")},
								},
							},
							[]any{
								alSym("set!"),
								alSym("acc"),
								[]any{
									alSym("fadd"),
									[]any{alSym("vget"), alSym("f64"), alSym("h"), 0},
									[]any{alSym("vget"), alSym("f64"), alSym("h"), 1},
								},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("dim")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("df"),
										alSym("f64"),
										[]any{
											alSym("fsub"),
											[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 0}},
											[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pb"), 0}},
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("acc"),
									[]any{alSym("fadd"), alSym("acc"), []any{alSym("fmul"), alSym("df"), alSym("df")}},
								},
							},
							[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 4}},
							[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 4}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
						},
						[]any{alSym("ret"), alSym("acc")},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("pa"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pa_i")}},
							[]any{alSym("pb"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pb_i")}},
							[]any{alSym("k"), alSym("i64"), 0},
							[]any{alSym("acc"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("dim")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("df"),
										alSym("f64"),
										[]any{
											alSym("fsub"),
											[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 0}},
											[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pb"), 0}},
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("acc"),
									[]any{alSym("fadd"), alSym("acc"), []any{alSym("fmul"), alSym("df"), alSym("df")}},
								},
							},
							[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 4}},
							[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 4}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
						},
						[]any{alSym("ret"), alSym("acc")},
					},
				},
			},
		},
	}
}

// Wave P2-1b `ext-bytes-f32-{dot,l2}-at` boxed and unboxed (`nogc`) entry points.
// local
func xaAirRtW1dExtBytesF32Api() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ext_bytes_f32_dot_at_u",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("off_v"), alSym("val")},
				[]any{alSym("q"), alSym("val")},
				[]any{alSym("dim_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("vw"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("ow"), alSym("i64"), []any{alSym("val->i64"), alSym("off_v")}},
					[]any{alSym("qw"), alSym("i64"), []any{alSym("val->i64"), alSym("q")}},
					[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dim_v")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("vw"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("vw"), 5}},
									0,
								},
								248,
							},
							64,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_type"},
						[]any{alSym("ret"), []any{alSym("f"), 0.0}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ow"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{alSym("f"), 0.0}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("qw"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("qw"), 5}},
									0,
								},
								248,
							},
							88,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_type"},
						[]any{alSym("ret"), []any{alSym("f"), 0.0}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{alSym("f"), 0.0}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("vw"), 5}}},
						[]any{alSym("bk"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 8}},
						[]any{alSym("bo"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 16}},
						[]any{alSym("blen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 24}},
						[]any{
							alSym("base"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), []any{alSym("-"), alSym("bk"), 2}, 16}, alSym("bo")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("bk"), 7},
						[]any{
							alSym("impl"),
							[]any{
								alSym("wasm32"),
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_eb_revoked"}},
									[]any{alSym("ret"), []any{alSym("f"), 0.0}},
								},
							},
							[]any{
								alSym("portable"),
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("oid"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 40}},
										[]any{alSym("sg"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 32}},
										[]any{alSym("sidx"), alSym("i64"), []any{alSym("and"), alSym("sg"), 4095}},
										[]any{alSym("egen"), alSym("i64"), []any{alSym("shr"), alSym("sg"), 12}},
										[]any{alSym("tptr"), alSym("i64"), []any{alSym("tc-load"), alSym("ext-bytes-tab-ptr")}},
										[]any{alSym("tcap"), alSym("i64"), []any{alSym("tc-load"), alSym("ext-bytes-tab-cap")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("oid"), []any{alSym("tc-load"), alSym("ext-bytes-owner-id")}},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_eb_wrong_thr"}},
											[]any{alSym("ret"), []any{alSym("f"), 0.0}},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("=="), alSym("tptr"), 0},
											[]any{alSym("u>="), alSym("sidx"), alSym("tcap")},
											[]any{
												alSym("!="),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{
														alSym("i64->ptr"),
														[]any{alSym("+"), alSym("tptr"), []any{alSym("shl"), alSym("sidx"), 6}},
													},
													0,
												},
												[]any{alSym("or"), []any{alSym("shl"), alSym("egen"), 8}, 1},
											},
										},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_eb_revoked"}},
											[]any{alSym("ret"), []any{alSym("f"), 0.0}},
										},
									},
									[]any{alSym("set!"), alSym("base"), alSym("bo")},
								},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("off"), alSym("i64"), []any{alSym("sar"), alSym("ow"), 3}},
							[]any{alSym("dim"), alSym("i64"), []any{alSym("sar"), alSym("dw"), 3}},
							[]any{
								alSym("qlen"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("qw"), 5}},
									8,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("off"), 0},
								[]any{alSym("<"), alSym("dim"), 0},
								[]any{alSym(">"), alSym("dim"), alSym("qlen")},
								[]any{alSym(">"), alSym("dim"), 268435456},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_prim_oob"},
								[]any{alSym("ret"), []any{alSym("f"), 0.0}},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("nbytes"), alSym("i64"), []any{alSym("shl"), alSym("dim"), 2}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("u>"), alSym("nbytes"), alSym("blen")},
									[]any{alSym("u>"), alSym("off"), []any{alSym("-"), alSym("blen"), alSym("nbytes")}},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_prim_oob"},
									[]any{alSym("ret"), []any{alSym("f"), 0.0}},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("call-void"),
								"rt_w1d_sb_charge",
								[]any{alSym("+"), []any{alSym("shr"), alSym("dim"), 8}, 1},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("dim"), 0},
							[]any{alSym("ret"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1x_f32_dot_ext_simd",
							[]any{alSym("+"), alSym("base"), alSym("off")},
							[]any{alSym("+"), alSym("qw"), 11},
							alSym("dim"),
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ext_bytes_f32_l2_at_u",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("off_v"), alSym("val")},
				[]any{alSym("q"), alSym("val")},
				[]any{alSym("dim_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("vw"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("ow"), alSym("i64"), []any{alSym("val->i64"), alSym("off_v")}},
					[]any{alSym("qw"), alSym("i64"), []any{alSym("val->i64"), alSym("q")}},
					[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dim_v")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("vw"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("vw"), 5}},
									0,
								},
								248,
							},
							64,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_type"},
						[]any{alSym("ret"), []any{alSym("f"), 0.0}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ow"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{alSym("f"), 0.0}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("qw"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("qw"), 5}},
									0,
								},
								248,
							},
							88,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_type"},
						[]any{alSym("ret"), []any{alSym("f"), 0.0}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{alSym("f"), 0.0}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("vw"), 5}}},
						[]any{alSym("bk"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 8}},
						[]any{alSym("bo"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 16}},
						[]any{alSym("blen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 24}},
						[]any{
							alSym("base"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), []any{alSym("-"), alSym("bk"), 2}, 16}, alSym("bo")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("bk"), 7},
						[]any{
							alSym("impl"),
							[]any{
								alSym("wasm32"),
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_eb_revoked"}},
									[]any{alSym("ret"), []any{alSym("f"), 0.0}},
								},
							},
							[]any{
								alSym("portable"),
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("oid"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 40}},
										[]any{alSym("sg"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 32}},
										[]any{alSym("sidx"), alSym("i64"), []any{alSym("and"), alSym("sg"), 4095}},
										[]any{alSym("egen"), alSym("i64"), []any{alSym("shr"), alSym("sg"), 12}},
										[]any{alSym("tptr"), alSym("i64"), []any{alSym("tc-load"), alSym("ext-bytes-tab-ptr")}},
										[]any{alSym("tcap"), alSym("i64"), []any{alSym("tc-load"), alSym("ext-bytes-tab-cap")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("oid"), []any{alSym("tc-load"), alSym("ext-bytes-owner-id")}},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_eb_wrong_thr"}},
											[]any{alSym("ret"), []any{alSym("f"), 0.0}},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("=="), alSym("tptr"), 0},
											[]any{alSym("u>="), alSym("sidx"), alSym("tcap")},
											[]any{
												alSym("!="),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{
														alSym("i64->ptr"),
														[]any{alSym("+"), alSym("tptr"), []any{alSym("shl"), alSym("sidx"), 6}},
													},
													0,
												},
												[]any{alSym("or"), []any{alSym("shl"), alSym("egen"), 8}, 1},
											},
										},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_eb_revoked"}},
											[]any{alSym("ret"), []any{alSym("f"), 0.0}},
										},
									},
									[]any{alSym("set!"), alSym("base"), alSym("bo")},
								},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("off"), alSym("i64"), []any{alSym("sar"), alSym("ow"), 3}},
							[]any{alSym("dim"), alSym("i64"), []any{alSym("sar"), alSym("dw"), 3}},
							[]any{
								alSym("qlen"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("qw"), 5}},
									8,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("off"), 0},
								[]any{alSym("<"), alSym("dim"), 0},
								[]any{alSym(">"), alSym("dim"), alSym("qlen")},
								[]any{alSym(">"), alSym("dim"), 268435456},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_prim_oob"},
								[]any{alSym("ret"), []any{alSym("f"), 0.0}},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("nbytes"), alSym("i64"), []any{alSym("shl"), alSym("dim"), 2}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("u>"), alSym("nbytes"), alSym("blen")},
									[]any{alSym("u>"), alSym("off"), []any{alSym("-"), alSym("blen"), alSym("nbytes")}},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_prim_oob"},
									[]any{alSym("ret"), []any{alSym("f"), 0.0}},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("call-void"),
								"rt_w1d_sb_charge",
								[]any{alSym("+"), []any{alSym("shr"), alSym("dim"), 8}, 1},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("dim"), 0},
							[]any{alSym("ret"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1x_f32_l2_ext_simd",
							[]any{alSym("+"), alSym("base"), alSym("off")},
							[]any{alSym("+"), alSym("qw"), 11},
							alSym("dim"),
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ext_bytes_f32_dot_at",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("off_v"), alSym("val")},
				[]any{alSym("q"), alSym("val")},
				[]any{alSym("dim_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("s"),
						alSym("f64"),
						[]any{
							alSym("call"),
							"rt_ext_bytes_f32_dot_at_u",
							alSym("v"),
							alSym("off_v"),
							alSym("q"),
							alSym("dim_v"),
						},
					},
				},
				[]any{alSym("tailcall"), "rt_f64_box", alSym("s")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ext_bytes_f32_l2_at",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("off_v"), alSym("val")},
				[]any{alSym("q"), alSym("val")},
				[]any{alSym("dim_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("s"),
						alSym("f64"),
						[]any{
							alSym("call"),
							"rt_ext_bytes_f32_l2_at_u",
							alSym("v"),
							alSym("off_v"),
							alSym("q"),
							alSym("dim_v"),
						},
					},
				},
				[]any{alSym("tailcall"), "rt_f64_box", alSym("s")},
			},
		},
	}
}

// Wave P2-1b batched gather-dot API (`ext-bytes-f32-dot-batch`) reusing 4-row AVX2+FMA / NEON `rt_w1d_f32_dots`.
// local
func xaAirRtW1dExtBytesF32BatchApi() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_eb_f32_dots_chk",
			[]any{
				[]any{alSym("q"), alSym("val")},
				[]any{alSym("eb"), alSym("val")},
				[]any{alSym("bo_v"), alSym("val")},
				[]any{alSym("dim_v"), alSym("val")},
				[]any{alSym("rs_v"), alSym("val")},
				[]any{alSym("ids"), alSym("val")},
				[]any{alSym("off_v"), alSym("val")},
				[]any{alSym("cnt_v"), alSym("val")},
				[]any{alSym("out"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wq"), alSym("i64"), []any{alSym("val->i64"), alSym("q")}},
					[]any{alSym("we"), alSym("i64"), []any{alSym("val->i64"), alSym("eb")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("bo_v")}},
					[]any{alSym("wd"), alSym("i64"), []any{alSym("val->i64"), alSym("dim_v")}},
					[]any{alSym("wr"), alSym("i64"), []any{alSym("val->i64"), alSym("rs_v")}},
					[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("ids")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("off_v")}},
					[]any{alSym("wc"), alSym("i64"), []any{alSym("val->i64"), alSym("cnt_v")}},
					[]any{alSym("wt"), alSym("i64"), []any{alSym("val->i64"), alSym("out")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wq"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wq")}, -5},
								248,
							},
							88,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_f32v", alSym("wq")},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("we"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("we")}, -5},
								248,
							},
							64,
						},
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_type"}, []any{alSym("ret"), 0}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wi")}, -5},
								248,
							},
							184,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_i32v", alSym("wi")},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wt"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wt")}, -5},
								248,
							},
							56,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_f64v", alSym("wt")},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								alSym("wb"),
								[]any{
									alSym("or"),
									alSym("wd"),
									[]any{alSym("or"), alSym("wr"), []any{alSym("or"), alSym("wo"), alSym("wc")}},
								},
							},
							7,
						},
						0,
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_not_num"}, []any{alSym("ret"), 0}},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("_base"), alSym("i64")}, []any{alSym("blen"), alSym("i64")}},
					[]any{alSym("call"), "rt_ext_bytes_resolve", alSym("eb")},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("bo"), alSym("i64"), []any{alSym("sar"), alSym("wb"), 3}},
							[]any{alSym("dim"), alSym("i64"), []any{alSym("sar"), alSym("wd"), 3}},
							[]any{alSym("rs"), alSym("i64"), []any{alSym("sar"), alSym("wr"), 3}},
							[]any{alSym("off"), alSym("i64"), []any{alSym("sar"), alSym("wo"), 3}},
							[]any{alSym("cnt"), alSym("i64"), []any{alSym("sar"), alSym("wc"), 3}},
							[]any{
								alSym("qlen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wq")}, 3},
							},
							[]any{
								alSym("ilen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wi")}, 3},
							},
							[]any{
								alSym("olen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wt")}, 3},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("bo"), 0},
								[]any{alSym(">"), alSym("bo"), alSym("blen")},
								[]any{alSym("<"), alSym("dim"), 0},
								[]any{alSym(">"), alSym("dim"), alSym("qlen")},
								[]any{alSym(">"), alSym("dim"), 268435456},
								[]any{alSym("<"), alSym("rs"), 0},
								[]any{alSym(">"), alSym("rs"), 268435456},
								[]any{alSym("<"), alSym("cnt"), 0},
								[]any{alSym(">"), alSym("cnt"), alSym("olen")},
								[]any{alSym("<"), alSym("off"), 0},
								[]any{alSym(">"), alSym("off"), alSym("ilen")},
								[]any{alSym(">"), alSym("cnt"), []any{alSym("-"), alSym("ilen"), alSym("off")}},
							},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("cnt"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("avail"), alSym("i64"), []any{alSym("-"), alSym("blen"), alSym("bo")}},
									[]any{alSym("dbytes"), alSym("i64"), []any{alSym("shl"), alSym("dim"), 2}},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("dbytes"), alSym("avail")},
									[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("max_off"), alSym("i64"), []any{alSym("-"), alSym("avail"), alSym("dbytes")}},
										[]any{alSym("sbytes"), alSym("i64"), []any{alSym("shl"), alSym("rs"), 2}},
										[]any{
											alSym("max_id"),
											alSym("i64"),
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("sbytes"), 0},
												2147483647,
												[]any{alSym("udiv"), alSym("max_off"), alSym("sbytes")},
											},
										},
										[]any{alSym("ip"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("wi"), 11}}},
										[]any{alSym("i"), alSym("i64"), 0},
									},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("i"), alSym("cnt")},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("id"),
													alSym("i64"),
													[]any{
														alSym("sext"),
														alSym("i64"),
														[]any{
															alSym("loadx"),
															alSym("i32"),
															alSym("ip"),
															[]any{alSym("+"), alSym("off"), alSym("i")},
															4,
															0,
														},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("<"), alSym("id"), 0},
													[]any{alSym(">"), alSym("id"), alSym("max_id")},
												},
												[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
											},
										},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("call-void"),
								"rt_w1d_sb_charge",
								[]any{
									alSym("+"),
									1,
									[]any{alSym("*"), alSym("cnt"), []any{alSym("+"), []any{alSym("shr"), alSym("dim"), 4}, 1}},
								},
							},
						},
						[]any{alSym("ret"), 1},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_ext_bytes_f32_dot_batch",
			[]any{
				[]any{alSym("q"), alSym("val")},
				[]any{alSym("eb"), alSym("val")},
				[]any{alSym("bo_v"), alSym("val")},
				[]any{alSym("dim_v"), alSym("val")},
				[]any{alSym("rs_v"), alSym("val")},
				[]any{alSym("ids"), alSym("val")},
				[]any{alSym("off_v"), alSym("val")},
				[]any{alSym("cnt_v"), alSym("val")},
				[]any{alSym("out"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{
						alSym("call"),
						"rt_w1d_eb_f32_dots_chk",
						alSym("q"),
						alSym("eb"),
						alSym("bo_v"),
						alSym("dim_v"),
						alSym("rs_v"),
						alSym("ids"),
						alSym("off_v"),
						alSym("cnt_v"),
						alSym("out"),
					},
					0,
				},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("out")}},
							3,
						},
					},
					[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 3}}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), alSym("p")},
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 5}},
					alSym("totb"),
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("p")},
					0,
					[]any{
						alSym("and"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0},
						-5,
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("_blen"), alSym("i64")}},
					[]any{alSym("call"), "rt_ext_bytes_resolve", alSym("eb")},
					[]any{
						alSym("call-void"),
						"rt_w1d_f32_dots",
						[]any{alSym("+"), []any{alSym("val->i64"), alSym("q")}, 11},
						[]any{
							alSym("+"),
							alSym("base"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("bo_v")}, 3},
						},
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("dim_v")}, 3},
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rs_v")}, 3},
						[]any{
							alSym("+"),
							[]any{alSym("+"), []any{alSym("val->i64"), alSym("ids")}, 11},
							[]any{alSym("shl"), []any{alSym("sar"), []any{alSym("val->i64"), alSym("off_v")}, 3}, 2},
						},
						0,
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
						[]any{alSym("+"), alSym("p"), 16},
					},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_ext_bytes_f32_dot_batch",
			[]any{
				[]any{alSym("q"), alSym("val")},
				[]any{alSym("eb"), alSym("val")},
				[]any{alSym("bo_v"), alSym("val")},
				[]any{alSym("dim_v"), alSym("val")},
				[]any{alSym("rs_v"), alSym("val")},
				[]any{alSym("ids"), alSym("val")},
				[]any{alSym("off_v"), alSym("val")},
				[]any{alSym("cnt_v"), alSym("val")},
				[]any{alSym("out"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_w1d_f64v_inplace", alSym("out")}, 0},
				[]any{
					alSym("tailcall"),
					"rt_b_ext_bytes_f32_dot_batch",
					alSym("q"),
					alSym("eb"),
					alSym("bo_v"),
					alSym("dim_v"),
					alSym("rs_v"),
					alSym("ids"),
					alSym("off_v"),
					alSym("cnt_v"),
					alSym("out"),
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{
						alSym("call"),
						"rt_w1d_eb_f32_dots_chk",
						alSym("q"),
						alSym("eb"),
						alSym("bo_v"),
						alSym("dim_v"),
						alSym("rs_v"),
						alSym("ids"),
						alSym("off_v"),
						alSym("cnt_v"),
						alSym("out"),
					},
					0,
				},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("_blen"), alSym("i64")}},
				[]any{alSym("call"), "rt_ext_bytes_resolve", alSym("eb")},
				[]any{
					alSym("call-void"),
					"rt_w1d_f32_dots",
					[]any{alSym("+"), []any{alSym("val->i64"), alSym("q")}, 11},
					[]any{
						alSym("+"),
						alSym("base"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("bo_v")}, 3},
					},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("dim_v")}, 3},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rs_v")}, 3},
					[]any{
						alSym("+"),
						[]any{alSym("+"), []any{alSym("val->i64"), alSym("ids")}, 11},
						[]any{alSym("shl"), []any{alSym("sar"), []any{alSym("val->i64"), alSym("off_v")}, 3}, 2},
					},
					0,
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
					[]any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11},
				},
			},
			[]any{alSym("ret"), alSym("out")},
		},
	}
}

// Contiguous 1-row sequential AVX2+FMA driver for `rt_w1d_f32_dots` (`idp == 0`): processes rows strictly one-by-one
// to saturate L3/DRAM hardware stream prefetchers while batching 4 sequential rows per `vzeroupper` (zero AVX-SSE
// transitions, 4x fewer `vzeroupper`s, incremental pointer stride, and 100% canonical 16-lane reduction order).
// local
func xaAirRtW1dF32DotsSeqX64() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_f32_dots_seq_x64",
			[]any{
				[]any{alSym("qp"), alSym("i64")},
				[]any{alSym("fp"), alSym("i64")},
				[]any{alSym("dim"), alSym("i64")},
				[]any{alSym("rb4"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("windows"), []any{alSym("ret")}},
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("lim16"), alSym("i64"), []any{alSym("and"), alSym("dim"), -16}},
							[]any{alSym("lim8"), alSym("i64"), []any{alSym("and"), alSym("dim"), -8}},
							[]any{
								alSym("rem"),
								alSym("i64"),
								[]any{alSym("-"), alSym("dim"), []any{alSym("and"), alSym("dim"), -8}},
							},
							[]any{alSym("i"), alSym("i64"), 0},
							[]any{alSym("rowp"), alSym("i64"), alSym("fp")},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<="), []any{alSym("+"), alSym("i"), 4}, alSym("cnt")},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("pa0"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("rowp")}},
									[]any{
										alSym("pa1"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("rowp"), alSym("rb4")}},
									},
									[]any{
										alSym("pa2"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("rowp"), []any{alSym("shl"), alSym("rb4"), 1}}},
									},
									[]any{
										alSym("pa3"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("rowp"), []any{alSym("*"), 3, alSym("rb4")}}},
									},
									[]any{
										alSym("l0"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
									},
									[]any{
										alSym("h0"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
									},
									[]any{
										alSym("l1"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
									},
									[]any{
										alSym("h1"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
									},
									[]any{
										alSym("l2"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
									},
									[]any{
										alSym("h2"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
									},
									[]any{
										alSym("l3"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
									},
									[]any{
										alSym("h3"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("r"), alSym("i64"), 0}},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("r"), 4},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("pa"),
													alSym("ptr"),
													[]any{
														alSym("i64->ptr"),
														[]any{alSym("+"), alSym("rowp"), []any{alSym("*"), alSym("r"), alSym("rb4")}},
													},
												},
												[]any{alSym("pq"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("qp")}},
												[]any{
													alSym("a0"),
													[]any{alSym("vec"), alSym("f32"), 8},
													[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 8}},
												},
												[]any{
													alSym("a1"),
													[]any{alSym("vec"), alSym("f32"), 8},
													[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 8}},
												},
												[]any{alSym("k"), alSym("i64"), 0},
											},
											[]any{
												alSym("while"),
												[]any{alSym("<"), alSym("k"), alSym("lim16")},
												[]any{
													alSym("set!"),
													alSym("a0"),
													[]any{
														alSym("vfma"),
														[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 0},
														[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pq"), 0},
														alSym("a0"),
													},
												},
												[]any{
													alSym("set!"),
													alSym("a1"),
													[]any{
														alSym("vfma"),
														[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 32},
														[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pq"), 32},
														alSym("a1"),
													},
												},
												[]any{alSym("set!"), alSym("pq"), []any{alSym("ptr+"), alSym("pq"), 64}},
												[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 64}},
												[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 16}},
											},
											[]any{
												alSym("if"),
												[]any{alSym("<"), alSym("k"), alSym("lim8")},
												[]any{
													alSym("set!"),
													alSym("a0"),
													[]any{
														alSym("vfma"),
														[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 0},
														[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pq"), 0},
														alSym("a0"),
													},
												},
											},
											[]any{
												alSym("let*"),
												[]any{
													[]any{
														alSym("sv"),
														[]any{alSym("vec"), alSym("f32"), 8},
														[]any{alSym("vadd"), alSym("a0"), alSym("a1")},
													},
													[]any{
														alSym("wv"),
														[]any{alSym("vec"), alSym("f64"), 4},
														[]any{
															alSym("vadd"),
															[]any{
																alSym("vwiden"),
																[]any{alSym("vec"), alSym("f64"), 4},
																[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 4}, alSym("sv"), 0},
															},
															[]any{
																alSym("vwiden"),
																[]any{alSym("vec"), alSym("f64"), 4},
																[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 4}, alSym("sv"), 1},
															},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("r"), 0},
													[]any{
														alSym("progn"),
														[]any{
															alSym("set!"),
															alSym("l0"),
															[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wv"), 0},
														},
														[]any{
															alSym("set!"),
															alSym("h0"),
															[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wv"), 1},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("r"), 1},
														[]any{
															alSym("progn"),
															[]any{
																alSym("set!"),
																alSym("l1"),
																[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wv"), 0},
															},
															[]any{
																alSym("set!"),
																alSym("h1"),
																[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wv"), 1},
															},
														},
														[]any{
															alSym("if"),
															[]any{alSym("=="), alSym("r"), 2},
															[]any{
																alSym("progn"),
																[]any{
																	alSym("set!"),
																	alSym("l2"),
																	[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wv"), 0},
																},
																[]any{
																	alSym("set!"),
																	alSym("h2"),
																	[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wv"), 1},
																},
															},
															[]any{
																alSym("progn"),
																[]any{
																	alSym("set!"),
																	alSym("l3"),
																	[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wv"), 0},
																},
																[]any{
																	alSym("set!"),
																	alSym("h3"),
																	[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wv"), 1},
																},
															},
														},
													},
												},
											},
										},
										[]any{alSym("set!"), alSym("r"), []any{alSym("+"), alSym("r"), 1}},
									},
								},
								[]any{alSym("vzeroupper")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("s0"),
											[]any{alSym("vec"), alSym("f64"), 2},
											[]any{alSym("vadd"), alSym("l0"), alSym("h0")},
										},
										[]any{
											alSym("d0"),
											alSym("f64"),
											[]any{
												alSym("fadd"),
												[]any{alSym("vget"), alSym("f64"), alSym("s0"), 0},
												[]any{alSym("vget"), alSym("f64"), alSym("s0"), 1},
											},
										},
										[]any{
											alSym("s1"),
											[]any{alSym("vec"), alSym("f64"), 2},
											[]any{alSym("vadd"), alSym("l1"), alSym("h1")},
										},
										[]any{
											alSym("d1"),
											alSym("f64"),
											[]any{
												alSym("fadd"),
												[]any{alSym("vget"), alSym("f64"), alSym("s1"), 0},
												[]any{alSym("vget"), alSym("f64"), alSym("s1"), 1},
											},
										},
										[]any{
											alSym("s2"),
											[]any{alSym("vec"), alSym("f64"), 2},
											[]any{alSym("vadd"), alSym("l2"), alSym("h2")},
										},
										[]any{
											alSym("d2"),
											alSym("f64"),
											[]any{
												alSym("fadd"),
												[]any{alSym("vget"), alSym("f64"), alSym("s2"), 0},
												[]any{alSym("vget"), alSym("f64"), alSym("s2"), 1},
											},
										},
										[]any{
											alSym("s3"),
											[]any{alSym("vec"), alSym("f64"), 2},
											[]any{alSym("vadd"), alSym("l3"), alSym("h3")},
										},
										[]any{
											alSym("d3"),
											alSym("f64"),
											[]any{
												alSym("fadd"),
												[]any{alSym("vget"), alSym("f64"), alSym("s3"), 0},
												[]any{alSym("vget"), alSym("f64"), alSym("s3"), 1},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("rem"), 0},
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("k"), alSym("i64"), alSym("lim8")},
												[]any{
													alSym("pq"),
													alSym("ptr"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("qp"), []any{alSym("shl"), alSym("lim8"), 2}}},
												},
												[]any{
													alSym("t0"),
													alSym("ptr"),
													[]any{alSym("ptr+"), alSym("pa0"), []any{alSym("shl"), alSym("lim8"), 2}},
												},
												[]any{
													alSym("t1"),
													alSym("ptr"),
													[]any{alSym("ptr+"), alSym("pa1"), []any{alSym("shl"), alSym("lim8"), 2}},
												},
												[]any{
													alSym("t2"),
													alSym("ptr"),
													[]any{alSym("ptr+"), alSym("pa2"), []any{alSym("shl"), alSym("lim8"), 2}},
												},
												[]any{
													alSym("t3"),
													alSym("ptr"),
													[]any{alSym("ptr+"), alSym("pa3"), []any{alSym("shl"), alSym("lim8"), 2}},
												},
											},
											[]any{
												alSym("while"),
												[]any{alSym("<"), alSym("k"), alSym("dim")},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("qv"),
															alSym("f64"),
															[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pq"), 0}},
														},
													},
													[]any{
														alSym("set!"),
														alSym("d0"),
														[]any{
															alSym("fadd"),
															alSym("d0"),
															[]any{
																alSym("fmul"),
																alSym("qv"),
																[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("t0"), 0}},
															},
														},
													},
													[]any{
														alSym("set!"),
														alSym("d1"),
														[]any{
															alSym("fadd"),
															alSym("d1"),
															[]any{
																alSym("fmul"),
																alSym("qv"),
																[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("t1"), 0}},
															},
														},
													},
													[]any{
														alSym("set!"),
														alSym("d2"),
														[]any{
															alSym("fadd"),
															alSym("d2"),
															[]any{
																alSym("fmul"),
																alSym("qv"),
																[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("t2"), 0}},
															},
														},
													},
													[]any{
														alSym("set!"),
														alSym("d3"),
														[]any{
															alSym("fadd"),
															alSym("d3"),
															[]any{
																alSym("fmul"),
																alSym("qv"),
																[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("t3"), 0}},
															},
														},
													},
												},
												[]any{alSym("set!"), alSym("pq"), []any{alSym("ptr+"), alSym("pq"), 4}},
												[]any{alSym("set!"), alSym("t0"), []any{alSym("ptr+"), alSym("t0"), 4}},
												[]any{alSym("set!"), alSym("t1"), []any{alSym("ptr+"), alSym("t1"), 4}},
												[]any{alSym("set!"), alSym("t2"), []any{alSym("ptr+"), alSym("t2"), 4}},
												[]any{alSym("set!"), alSym("t3"), []any{alSym("ptr+"), alSym("t3"), 4}},
												[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
											},
										},
									},
									[]any{
										alSym("storex"),
										alSym("f64"),
										[]any{alSym("i64->ptr"), alSym("op")},
										alSym("i"),
										8,
										0,
										alSym("d0"),
									},
									[]any{
										alSym("storex"),
										alSym("f64"),
										[]any{alSym("i64->ptr"), alSym("op")},
										[]any{alSym("+"), alSym("i"), 1},
										8,
										0,
										alSym("d1"),
									},
									[]any{
										alSym("storex"),
										alSym("f64"),
										[]any{alSym("i64->ptr"), alSym("op")},
										[]any{alSym("+"), alSym("i"), 2},
										8,
										0,
										alSym("d2"),
									},
									[]any{
										alSym("storex"),
										alSym("f64"),
										[]any{alSym("i64->ptr"), alSym("op")},
										[]any{alSym("+"), alSym("i"), 3},
										8,
										0,
										alSym("d3"),
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("rowp"),
								[]any{alSym("+"), alSym("rowp"), []any{alSym("shl"), alSym("rb4"), 2}},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 4}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("cnt")},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("pa"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("rowp")}},
									[]any{alSym("pq"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("qp")}},
									[]any{
										alSym("a0"),
										[]any{alSym("vec"), alSym("f32"), 8},
										[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 8}},
									},
									[]any{
										alSym("a1"),
										[]any{alSym("vec"), alSym("f32"), 8},
										[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 8}},
									},
									[]any{alSym("k"), alSym("i64"), 0},
									[]any{alSym("da"), alSym("f64"), []any{alSym("f"), 0.0}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("lim16")},
									[]any{
										alSym("set!"),
										alSym("a0"),
										[]any{
											alSym("vfma"),
											[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 0},
											[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pq"), 0},
											alSym("a0"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("a1"),
										[]any{
											alSym("vfma"),
											[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 32},
											[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pq"), 32},
											alSym("a1"),
										},
									},
									[]any{alSym("set!"), alSym("pq"), []any{alSym("ptr+"), alSym("pq"), 64}},
									[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 64}},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 16}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("k"), alSym("lim8")},
									[]any{
										alSym("progn"),
										[]any{
											alSym("set!"),
											alSym("a0"),
											[]any{
												alSym("vfma"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 0},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pq"), 0},
												alSym("a0"),
											},
										},
										[]any{alSym("set!"), alSym("pq"), []any{alSym("ptr+"), alSym("pq"), 32}},
										[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 32}},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
									},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("sv"),
											[]any{alSym("vec"), alSym("f32"), 8},
											[]any{alSym("vadd"), alSym("a0"), alSym("a1")},
										},
										[]any{
											alSym("wv"),
											[]any{alSym("vec"), alSym("f64"), 4},
											[]any{
												alSym("vadd"),
												[]any{
													alSym("vwiden"),
													[]any{alSym("vec"), alSym("f64"), 4},
													[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 4}, alSym("sv"), 0},
												},
												[]any{
													alSym("vwiden"),
													[]any{alSym("vec"), alSym("f64"), 4},
													[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 4}, alSym("sv"), 1},
												},
											},
										},
										[]any{
											alSym("lo2"),
											[]any{alSym("vec"), alSym("f64"), 2},
											[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wv"), 0},
										},
										[]any{
											alSym("hi2"),
											[]any{alSym("vec"), alSym("f64"), 2},
											[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wv"), 1},
										},
									},
									[]any{alSym("vzeroupper")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("hv"),
												[]any{alSym("vec"), alSym("f64"), 2},
												[]any{alSym("vadd"), alSym("lo2"), alSym("hi2")},
											},
										},
										[]any{
											alSym("set!"),
											alSym("da"),
											[]any{
												alSym("fadd"),
												[]any{alSym("vget"), alSym("f64"), alSym("hv"), 0},
												[]any{alSym("vget"), alSym("f64"), alSym("hv"), 1},
											},
										},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("dim")},
									[]any{
										alSym("set!"),
										alSym("da"),
										[]any{
											alSym("fadd"),
											alSym("da"),
											[]any{
												alSym("fmul"),
												[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pq"), 0}},
												[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 0}},
											},
										},
									},
									[]any{alSym("set!"), alSym("pq"), []any{alSym("ptr+"), alSym("pq"), 4}},
									[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 4}},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
								[]any{
									alSym("storex"),
									alSym("f64"),
									[]any{alSym("i64->ptr"), alSym("op")},
									alSym("i"),
									8,
									0,
									alSym("da"),
								},
							},
							[]any{alSym("set!"), alSym("rowp"), []any{alSym("+"), alSym("rowp"), alSym("rb4")}},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{alSym("ret")},
					},
				},
				[]any{alSym("portable"), []any{alSym("ret")}},
			},
		},
	}
}

// Portable scalar + exact norm2 helpers for `ext-bytes-f32-certify-slab`.
// local
func xaAirRtW1dExtBytesF32CertifySc() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_f32_row_norm2_exact",
			[]any{[]any{alSym("pr"), alSym("i64")}, []any{alSym("dim"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pr")}},
					[]any{alSym("k"), alSym("i64"), 0},
					[]any{alSym("acc"), alSym("f64"), []any{alSym("f"), 0.0}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("k"), alSym("dim")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("x"),
								alSym("f64"),
								[]any{alSym("f32->f64"), []any{alSym("loadx"), alSym("f32"), alSym("p"), alSym("k"), 4, 0}},
							},
						},
						[]any{
							alSym("set!"),
							alSym("acc"),
							[]any{alSym("fadd"), alSym("acc"), []any{alSym("fmul"), alSym("x"), alSym("x")}},
						},
					},
					[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
				},
				[]any{alSym("ret"), alSym("acc")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_f32_certify_slab_sc",
			[]any{
				[]any{alSym("fp"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("dim"), alSym("i64")},
				[]any{alSym("chk_cos"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("rbytes"), alSym("i64"), []any{alSym("shl"), alSym("dim"), 2}},
					[]any{alSym("u"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("u"), alSym("n")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("p"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("+"), alSym("fp"), []any{alSym("*"), alSym("u"), alSym("rbytes")}},
								},
							},
							[]any{alSym("k"), alSym("i64"), 0},
							[]any{alSym("n2"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("dim")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("b"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), alSym("p"), alSym("k"), 4, 0},
										},
									},
									[]any{alSym("ab"), alSym("i64"), []any{alSym("and"), alSym("b"), 2147483647}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym(">"), alSym("ab"), 1317011456},
										[]any{alSym("=="), alSym("b"), 2147483648},
									},
									[]any{alSym("ret"), 0},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("chk_cos"), 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("x"),
												alSym("f64"),
												[]any{alSym("f32->f64"), []any{alSym("loadx"), alSym("f32"), alSym("p"), alSym("k"), 4, 0}},
											},
										},
										[]any{
											alSym("set!"),
											alSym("n2"),
											[]any{alSym("fadd"), alSym("n2"), []any{alSym("fmul"), alSym("x"), alSym("x")}},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("chk_cos"), 0},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("dim"), 1},
								[]any{
									alSym("if"),
									[]any{alSym("f!="), alSym("n2"), []any{alSym("f"), 1.0}},
									[]any{alSym("ret"), 0},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("f!="), alSym("n2"), alSym("n2")},
										[]any{alSym("f<"), alSym("n2"), []any{alSym("f"), 0.999999}},
										[]any{alSym("f>"), alSym("n2"), []any{alSym("f"), 1.000001}},
									},
									[]any{alSym("ret"), 0},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("u"), []any{alSym("+"), alSym("u"), 1}},
				},
				[]any{alSym("ret"), 1},
			},
		},
	}
}

// Target-dispatched SIMD f32 vector-slab certifier (`rt_w1d_f32_certify_slab`, AVX2+FMA / NEON / scalar).
// local
func xaAirRtW1dExtBytesF32CertifySimd() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_f32_certify_slab",
			[]any{
				[]any{alSym("fp"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("dim"), alSym("i64")},
				[]any{alSym("chk_cos"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("windows"),
					[]any{
						alSym("tailcall"),
						"rt_w1d_f32_certify_slab_sc",
						alSym("fp"),
						alSym("n"),
						alSym("dim"),
						alSym("chk_cos"),
					},
				},
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("has"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("has"), 0}, []any{alSym("<"), alSym("dim"), 8}},
							[]any{
								alSym("tailcall"),
								"rt_w1d_f32_certify_slab_sc",
								alSym("fp"),
								alSym("n"),
								alSym("dim"),
								alSym("chk_cos"),
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("rbytes"), alSym("i64"), []any{alSym("shl"), alSym("dim"), 2}},
								[]any{alSym("lim8"), alSym("i64"), []any{alSym("and"), alSym("dim"), -8}},
								[]any{alSym("u"), alSym("i64"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("u"), alSym("n")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("row_addr"),
											alSym("i64"),
											[]any{alSym("+"), alSym("fp"), []any{alSym("*"), alSym("u"), alSym("rbytes")}},
										},
										[]any{
											alSym("p"),
											alSym("ptr"),
											[]any{
												alSym("i64->ptr"),
												[]any{alSym("+"), alSym("fp"), []any{alSym("*"), alSym("u"), alSym("rbytes")}},
											},
										},
										[]any{
											alSym("pos_lim"),
											[]any{alSym("vec"), alSym("i32"), 8},
											[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i32"), 8}, 1317011456},
										},
										[]any{
											alSym("sign_bit"),
											[]any{alSym("vec"), alSym("i32"), 8},
											[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i32"), 8}, -2147483648},
										},
										[]any{
											alSym("min_p1"),
											[]any{alSym("vec"), alSym("i32"), 8},
											[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i32"), 8}, -2147483647},
										},
										[]any{
											alSym("bad"),
											[]any{alSym("vec"), alSym("i32"), 8},
											[]any{alSym("vzero"), []any{alSym("vec"), alSym("i32"), 8}},
										},
										[]any{
											alSym("a0"),
											[]any{alSym("vec"), alSym("f64"), 4},
											[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 4}},
										},
										[]any{
											alSym("a1"),
											[]any{alSym("vec"), alSym("f64"), 4},
											[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 4}},
										},
										[]any{alSym("k"), alSym("i64"), 0},
										[]any{alSym("n2"), alSym("f64"), []any{alSym("f"), 0.0}},
									},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("k"), alSym("lim8")},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("vi"),
													[]any{alSym("vec"), alSym("i32"), 8},
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("p"), 0},
												},
											},
											[]any{
												alSym("set!"),
												alSym("bad"),
												[]any{
													alSym("vor"),
													alSym("bad"),
													[]any{
														alSym("vor"),
														[]any{
															alSym("vor"),
															[]any{alSym("vgt"), alSym("vi"), alSym("pos_lim")},
															[]any{alSym("vgt"), []any{alSym("vxor"), alSym("vi"), alSym("sign_bit")}, alSym("pos_lim")},
														},
														[]any{alSym("vgt"), alSym("min_p1"), alSym("vi")},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("chk_cos"), 0},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("vf0"),
															[]any{alSym("vec"), alSym("f64"), 4},
															[]any{
																alSym("vwiden"),
																[]any{alSym("vec"), alSym("f64"), 4},
																[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("p"), 0},
															},
														},
														[]any{
															alSym("vf1"),
															[]any{alSym("vec"), alSym("f64"), 4},
															[]any{
																alSym("vwiden"),
																[]any{alSym("vec"), alSym("f64"), 4},
																[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("p"), 16},
															},
														},
													},
													[]any{alSym("set!"), alSym("a0"), []any{alSym("vfma"), alSym("vf0"), alSym("vf0"), alSym("a0")}},
													[]any{alSym("set!"), alSym("a1"), []any{alSym("vfma"), alSym("vf1"), alSym("vf1"), alSym("a1")}},
												},
											},
										},
										[]any{alSym("set!"), alSym("p"), []any{alSym("ptr+"), alSym("p"), 32}},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("vmask"), alSym("bad")}, 0},
										[]any{alSym("progn"), []any{alSym("vzeroupper")}, []any{alSym("ret"), 0}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("chk_cos"), 0},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("wv"),
													[]any{alSym("vec"), alSym("f64"), 4},
													[]any{alSym("vadd"), alSym("a0"), alSym("a1")},
												},
												[]any{
													alSym("lo2"),
													[]any{alSym("vec"), alSym("f64"), 2},
													[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wv"), 0},
												},
												[]any{
													alSym("hi2"),
													[]any{alSym("vec"), alSym("f64"), 2},
													[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wv"), 1},
												},
											},
											[]any{alSym("vzeroupper")},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("hv"),
														[]any{alSym("vec"), alSym("f64"), 2},
														[]any{alSym("vadd"), alSym("lo2"), alSym("hi2")},
													},
												},
												[]any{
													alSym("set!"),
													alSym("n2"),
													[]any{
														alSym("fadd"),
														[]any{alSym("vget"), alSym("f64"), alSym("hv"), 0},
														[]any{alSym("vget"), alSym("f64"), alSym("hv"), 1},
													},
												},
											},
										},
										[]any{alSym("vzeroupper")},
									},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("k"), alSym("dim")},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("b"),
													alSym("i64"),
													[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("p"), 0}},
												},
												[]any{alSym("ab"), alSym("i64"), []any{alSym("and"), alSym("b"), 2147483647}},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym(">"), alSym("ab"), 1317011456},
													[]any{alSym("=="), alSym("b"), 2147483648},
												},
												[]any{alSym("ret"), 0},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("chk_cos"), 0},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("x"),
															alSym("f64"),
															[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("p"), 0}},
														},
													},
													[]any{
														alSym("set!"),
														alSym("n2"),
														[]any{alSym("fadd"), alSym("n2"), []any{alSym("fmul"), alSym("x"), alSym("x")}},
													},
												},
											},
										},
										[]any{alSym("set!"), alSym("p"), []any{alSym("ptr+"), alSym("p"), 4}},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("chk_cos"), 0},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("eps"),
													alSym("f64"),
													[]any{
														alSym("fadd"),
														[]any{alSym("f"), 1.0e-9},
														[]any{alSym("fmul"), []any{alSym("i64->f64"), alSym("dim")}, []any{alSym("f"), 1.0e-13}},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("f!="), alSym("n2"), alSym("n2")},
													[]any{alSym("f<"), alSym("n2"), []any{alSym("fsub"), []any{alSym("f"), 0.999999}, alSym("eps")}},
													[]any{alSym("f>"), alSym("n2"), []any{alSym("fadd"), []any{alSym("f"), 1.000001}, alSym("eps")}},
												},
												[]any{alSym("ret"), 0},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("f<"), alSym("n2"), []any{alSym("fadd"), []any{alSym("f"), 0.999999}, alSym("eps")}},
													[]any{alSym("f>"), alSym("n2"), []any{alSym("fsub"), []any{alSym("f"), 1.000001}, alSym("eps")}},
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("en2"),
															alSym("f64"),
															[]any{alSym("call"), "rt_w1d_f32_row_norm2_exact", alSym("row_addr"), alSym("dim")},
														},
													},
													[]any{
														alSym("if"),
														[]any{
															alSym("or"),
															[]any{alSym("f!="), alSym("en2"), alSym("en2")},
															[]any{alSym("f<"), alSym("en2"), []any{alSym("f"), 0.999999}},
															[]any{alSym("f>"), alSym("en2"), []any{alSym("f"), 1.000001}},
														},
														[]any{alSym("ret"), 0},
													},
												},
											},
										},
									},
								},
								[]any{alSym("set!"), alSym("u"), []any{alSym("+"), alSym("u"), 1}},
							},
							[]any{alSym("ret"), 1},
						},
					},
				},
				[]any{
					alSym("aarch64"),
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("dim"), 4},
						[]any{
							alSym("tailcall"),
							"rt_w1d_f32_certify_slab_sc",
							alSym("fp"),
							alSym("n"),
							alSym("dim"),
							alSym("chk_cos"),
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("rbytes"), alSym("i64"), []any{alSym("shl"), alSym("dim"), 2}},
							[]any{alSym("lim4"), alSym("i64"), []any{alSym("and"), alSym("dim"), -4}},
							[]any{alSym("u"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("u"), alSym("n")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("row_addr"),
										alSym("i64"),
										[]any{alSym("+"), alSym("fp"), []any{alSym("*"), alSym("u"), alSym("rbytes")}},
									},
									[]any{
										alSym("p"),
										alSym("ptr"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("+"), alSym("fp"), []any{alSym("*"), alSym("u"), alSym("rbytes")}},
										},
									},
									[]any{
										alSym("pos_lim"),
										[]any{alSym("vec"), alSym("i32"), 4},
										[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i32"), 4}, 1317011456},
									},
									[]any{
										alSym("sign_bit"),
										[]any{alSym("vec"), alSym("i32"), 4},
										[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i32"), 4}, -2147483648},
									},
									[]any{
										alSym("min_p1"),
										[]any{alSym("vec"), alSym("i32"), 4},
										[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i32"), 4}, -2147483647},
									},
									[]any{
										alSym("bad"),
										[]any{alSym("vec"), alSym("i32"), 4},
										[]any{alSym("vzero"), []any{alSym("vec"), alSym("i32"), 4}},
									},
									[]any{
										alSym("a0"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
									},
									[]any{
										alSym("a1"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
									},
									[]any{alSym("k"), alSym("i64"), 0},
									[]any{alSym("n2"), alSym("f64"), []any{alSym("f"), 0.0}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("lim4")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("vi"),
												[]any{alSym("vec"), alSym("i32"), 4},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("p"), 0},
											},
										},
										[]any{
											alSym("set!"),
											alSym("bad"),
											[]any{
												alSym("vor"),
												alSym("bad"),
												[]any{
													alSym("vor"),
													[]any{
														alSym("vor"),
														[]any{alSym("vgt"), alSym("vi"), alSym("pos_lim")},
														[]any{alSym("vgt"), []any{alSym("vxor"), alSym("vi"), alSym("sign_bit")}, alSym("pos_lim")},
													},
													[]any{alSym("vgt"), alSym("min_p1"), alSym("vi")},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("chk_cos"), 0},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("vf0"),
														[]any{alSym("vec"), alSym("f64"), 2},
														[]any{
															alSym("vwiden"),
															[]any{alSym("vec"), alSym("f64"), 2},
															[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 2}, alSym("p"), 0},
														},
													},
													[]any{
														alSym("vf1"),
														[]any{alSym("vec"), alSym("f64"), 2},
														[]any{
															alSym("vwiden"),
															[]any{alSym("vec"), alSym("f64"), 2},
															[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 2}, alSym("p"), 8},
														},
													},
												},
												[]any{alSym("set!"), alSym("a0"), []any{alSym("vfma"), alSym("vf0"), alSym("vf0"), alSym("a0")}},
												[]any{alSym("set!"), alSym("a1"), []any{alSym("vfma"), alSym("vf1"), alSym("vf1"), alSym("a1")}},
											},
										},
									},
									[]any{alSym("set!"), alSym("p"), []any{alSym("ptr+"), alSym("p"), 16}},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 4}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("vred"), alSym("or"), alSym("bad")}},
										0,
									},
									[]any{alSym("ret"), 0},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("chk_cos"), 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("hv"),
												[]any{alSym("vec"), alSym("f64"), 2},
												[]any{alSym("vadd"), alSym("a0"), alSym("a1")},
											},
										},
										[]any{
											alSym("set!"),
											alSym("n2"),
											[]any{
												alSym("fadd"),
												[]any{alSym("vget"), alSym("f64"), alSym("hv"), 0},
												[]any{alSym("vget"), alSym("f64"), alSym("hv"), 1},
											},
										},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("dim")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("b"),
												alSym("i64"),
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("p"), 0}},
											},
											[]any{alSym("ab"), alSym("i64"), []any{alSym("and"), alSym("b"), 2147483647}},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym(">"), alSym("ab"), 1317011456},
												[]any{alSym("=="), alSym("b"), 2147483648},
											},
											[]any{alSym("ret"), 0},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("chk_cos"), 0},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("x"),
														alSym("f64"),
														[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("p"), 0}},
													},
												},
												[]any{
													alSym("set!"),
													alSym("n2"),
													[]any{alSym("fadd"), alSym("n2"), []any{alSym("fmul"), alSym("x"), alSym("x")}},
												},
											},
										},
									},
									[]any{alSym("set!"), alSym("p"), []any{alSym("ptr+"), alSym("p"), 4}},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("chk_cos"), 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("eps"),
												alSym("f64"),
												[]any{
													alSym("fadd"),
													[]any{alSym("f"), 1.0e-9},
													[]any{alSym("fmul"), []any{alSym("i64->f64"), alSym("dim")}, []any{alSym("f"), 1.0e-13}},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym("f!="), alSym("n2"), alSym("n2")},
												[]any{alSym("f<"), alSym("n2"), []any{alSym("fsub"), []any{alSym("f"), 0.999999}, alSym("eps")}},
												[]any{alSym("f>"), alSym("n2"), []any{alSym("fadd"), []any{alSym("f"), 1.000001}, alSym("eps")}},
											},
											[]any{alSym("ret"), 0},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym("f<"), alSym("n2"), []any{alSym("fadd"), []any{alSym("f"), 0.999999}, alSym("eps")}},
												[]any{alSym("f>"), alSym("n2"), []any{alSym("fsub"), []any{alSym("f"), 1.000001}, alSym("eps")}},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("en2"),
														alSym("f64"),
														[]any{alSym("call"), "rt_w1d_f32_row_norm2_exact", alSym("row_addr"), alSym("dim")},
													},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("or"),
														[]any{alSym("f!="), alSym("en2"), alSym("en2")},
														[]any{alSym("f<"), alSym("en2"), []any{alSym("f"), 0.999999}},
														[]any{alSym("f>"), alSym("en2"), []any{alSym("f"), 1.000001}},
													},
													[]any{alSym("ret"), 0},
												},
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("u"), []any{alSym("+"), alSym("u"), 1}},
						},
						[]any{alSym("ret"), 1},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("tailcall"),
						"rt_w1d_f32_certify_slab_sc",
						alSym("fp"),
						alSym("n"),
						alSym("dim"),
						alSym("chk_cos"),
					},
				},
			},
		},
	}
}

// Pure 5-arg builtin entrypoint `(ext-bytes-f32-certify-slab eb byte-off n-nodes dim check-cosine) -> bool`.
// local
func xaAirRtW1dExtBytesF32CertifyApi() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_ext_bytes_f32_certify_slab",
			[]any{
				[]any{alSym("eb"), alSym("val")},
				[]any{alSym("bo_v"), alSym("val")},
				[]any{alSym("n_v"), alSym("val")},
				[]any{alSym("dim_v"), alSym("val")},
				[]any{alSym("cos_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("we"), alSym("i64"), []any{alSym("val->i64"), alSym("eb")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("bo_v")}},
					[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("n_v")}},
					[]any{alSym("wd"), alSym("i64"), []any{alSym("val->i64"), alSym("dim_v")}},
					[]any{alSym("wc"), alSym("i64"), []any{alSym("val->i64"), alSym("cos_v")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("we"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("we")}, -5},
								248,
							},
							64,
						},
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_type"}, []any{alSym("ret"), []any{nil}}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								alSym("wb"),
								[]any{alSym("or"), alSym("wn"), []any{alSym("or"), alSym("wd"), alSym("wc")}},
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
					alSym("let-mv"),
					[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("blen"), alSym("i64")}},
					[]any{alSym("call"), "rt_ext_bytes_resolve", alSym("eb")},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("bo"), alSym("i64"), []any{alSym("sar"), alSym("wb"), 3}},
							[]any{alSym("n"), alSym("i64"), []any{alSym("sar"), alSym("wn"), 3}},
							[]any{alSym("dim"), alSym("i64"), []any{alSym("sar"), alSym("wd"), 3}},
							[]any{alSym("chk_cos"), alSym("i64"), []any{alSym("sar"), alSym("wc"), 3}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("bo"), 0},
								[]any{alSym(">"), alSym("bo"), alSym("blen")},
								[]any{alSym("<"), alSym("n"), 0},
								[]any{alSym("<"), alSym("dim"), 0},
								[]any{alSym(">"), alSym("dim"), 268435456},
							},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym(">"), alSym("n"), 0}, []any{alSym(">"), alSym("dim"), 0}},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("avail"), alSym("i64"), []any{alSym("-"), alSym("blen"), alSym("bo")}},
									[]any{alSym("rbytes"), alSym("i64"), []any{alSym("shl"), alSym("dim"), 2}},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("n"), []any{alSym("udiv"), alSym("avail"), alSym("rbytes")}},
									[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("call-void"),
								"rt_w1d_sb_charge",
								[]any{
									alSym("+"),
									1,
									[]any{alSym("*"), alSym("n"), []any{alSym("+"), []any{alSym("shr"), alSym("dim"), 3}, 1}},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("n"), 0},
							[]any{
								alSym("ret"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_val_t"}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("dim"), 0},
							[]any{
								alSym("ret"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("chk_cos"), 0},
									[]any{nil},
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_val_t"}},
										0,
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("call"),
									"rt_w1d_f32_certify_slab",
									[]any{alSym("+"), alSym("base"), alSym("bo")},
									alSym("n"),
									alSym("dim"),
									alSym("chk_cos"),
								},
								0,
							},
							[]any{
								alSym("ret"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_val_t"}},
									0,
								},
							},
							[]any{alSym("ret"), []any{nil}},
						},
					},
				},
			},
		},
	}
}

// Heap sift helpers for native zero-alloc `ext-bytes-f32-beam-search` (deterministic `(dist ASC, pk ASC)` order).
// local
func xaAirRtW1dExtBytesF32BeamHeaps() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_eb_res_up",
			[]any{
				[]any{alSym("rp"), alSym("i64")},
				[]any{alSym("pkb"), alSym("i64")},
				[]any{alSym("j0"), alSym("i64")},
				[]any{alSym("d"), alSym("f64")},
				[]any{alSym("u"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("rp")}},
					[]any{alSym("pkp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pkb")}},
					[]any{
						alSym("upk"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), alSym("pkp"), []any{alSym("*"), alSym("u"), 24}},
					},
					[]any{alSym("j"), alSym("i64"), alSym("j0")},
					[]any{alSym("go"), alSym("i64"), 1},
				},
				[]any{
					alSym("while"),
					[]any{alSym("and"), []any{alSym("!="), alSym("go"), 0}, []any{alSym(">"), alSym("j"), 0}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("par"), alSym("i64"), []any{alSym("shr"), []any{alSym("-"), alSym("j"), 1}, 1}},
							[]any{
								alSym("pd"),
								alSym("f64"),
								[]any{alSym("loadx"), alSym("f64"), alSym("p"), alSym("par"), 16, 0},
							},
							[]any{
								alSym("pu"),
								alSym("i64"),
								[]any{alSym("f64->i64"), []any{alSym("loadx"), alSym("f64"), alSym("p"), alSym("par"), 16, 8}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("f>"), alSym("d"), alSym("pd")},
								[]any{
									alSym("and"),
									[]any{alSym("f=="), alSym("d"), alSym("pd")},
									[]any{
										alSym(">"),
										alSym("upk"),
										[]any{alSym("load"), alSym("i64"), alSym("pkp"), []any{alSym("*"), alSym("pu"), 24}},
									},
								},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("storex"), alSym("f64"), alSym("p"), alSym("j"), 16, 0, alSym("pd")},
								[]any{
									alSym("storex"),
									alSym("f64"),
									alSym("p"),
									alSym("j"),
									16,
									8,
									[]any{alSym("i64->f64"), alSym("pu")},
								},
								[]any{alSym("set!"), alSym("j"), alSym("par")},
							},
							[]any{alSym("set!"), alSym("go"), 0},
						},
					},
				},
				[]any{alSym("storex"), alSym("f64"), alSym("p"), alSym("j"), 16, 0, alSym("d")},
				[]any{
					alSym("storex"),
					alSym("f64"),
					alSym("p"),
					alSym("j"),
					16,
					8,
					[]any{alSym("i64->f64"), alSym("u")},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_eb_res_down",
			[]any{
				[]any{alSym("rp"), alSym("i64")},
				[]any{alSym("pkb"), alSym("i64")},
				[]any{alSym("rn"), alSym("i64")},
				[]any{alSym("j0"), alSym("i64")},
				[]any{alSym("d"), alSym("f64")},
				[]any{alSym("u"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("rp")}},
					[]any{alSym("pkp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pkb")}},
					[]any{
						alSym("upk"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), alSym("pkp"), []any{alSym("*"), alSym("u"), 24}},
					},
					[]any{alSym("j"), alSym("i64"), alSym("j0")},
					[]any{alSym("go"), alSym("i64"), 1},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("go"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("l"), alSym("i64"), []any{alSym("+"), []any{alSym("shl"), alSym("j"), 1}, 1}}},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("l"), alSym("rn")},
							[]any{alSym("set!"), alSym("go"), 0},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("r"), alSym("i64"), []any{alSym("+"), alSym("l"), 1}},
									[]any{
										alSym("bd"),
										alSym("f64"),
										[]any{alSym("loadx"), alSym("f64"), alSym("p"), alSym("l"), 16, 0},
									},
									[]any{
										alSym("bu"),
										alSym("i64"),
										[]any{alSym("f64->i64"), []any{alSym("loadx"), alSym("f64"), alSym("p"), alSym("l"), 16, 8}},
									},
									[]any{
										alSym("bpk"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), alSym("pkp"), []any{alSym("*"), alSym("bu"), 24}},
									},
									[]any{alSym("bi"), alSym("i64"), alSym("l")},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("r"), alSym("rn")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("rd"),
												alSym("f64"),
												[]any{alSym("loadx"), alSym("f64"), alSym("p"), alSym("r"), 16, 0},
											},
											[]any{
												alSym("ru"),
												alSym("i64"),
												[]any{alSym("f64->i64"), []any{alSym("loadx"), alSym("f64"), alSym("p"), alSym("r"), 16, 8}},
											},
											[]any{
												alSym("rpk"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), alSym("pkp"), []any{alSym("*"), alSym("ru"), 24}},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym("f>"), alSym("rd"), alSym("bd")},
												[]any{
													alSym("and"),
													[]any{alSym("f=="), alSym("rd"), alSym("bd")},
													[]any{alSym(">"), alSym("rpk"), alSym("bpk")},
												},
											},
											[]any{
												alSym("progn"),
												[]any{alSym("set!"), alSym("bd"), alSym("rd")},
												[]any{alSym("set!"), alSym("bu"), alSym("ru")},
												[]any{alSym("set!"), alSym("bpk"), alSym("rpk")},
												[]any{alSym("set!"), alSym("bi"), alSym("r")},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("f>"), alSym("bd"), alSym("d")},
										[]any{
											alSym("and"),
											[]any{alSym("f=="), alSym("bd"), alSym("d")},
											[]any{alSym(">"), alSym("bpk"), alSym("upk")},
										},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("storex"), alSym("f64"), alSym("p"), alSym("j"), 16, 0, alSym("bd")},
										[]any{
											alSym("storex"),
											alSym("f64"),
											alSym("p"),
											alSym("j"),
											16,
											8,
											[]any{alSym("i64->f64"), alSym("bu")},
										},
										[]any{alSym("set!"), alSym("j"), alSym("bi")},
									},
									[]any{alSym("set!"), alSym("go"), 0},
								},
							},
						},
					},
				},
				[]any{alSym("storex"), alSym("f64"), alSym("p"), alSym("j"), 16, 0, alSym("d")},
				[]any{
					alSym("storex"),
					alSym("f64"),
					alSym("p"),
					alSym("j"),
					16,
					8,
					[]any{alSym("i64->f64"), alSym("u")},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_eb_cand_up",
			[]any{
				[]any{alSym("cp"), alSym("i64")},
				[]any{alSym("pkb"), alSym("i64")},
				[]any{alSym("j0"), alSym("i64")},
				[]any{alSym("d"), alSym("f64")},
				[]any{alSym("u"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cp")}},
					[]any{alSym("pkp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pkb")}},
					[]any{
						alSym("upk"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), alSym("pkp"), []any{alSym("*"), alSym("u"), 24}},
					},
					[]any{alSym("j"), alSym("i64"), alSym("j0")},
					[]any{alSym("go"), alSym("i64"), 1},
				},
				[]any{
					alSym("while"),
					[]any{alSym("and"), []any{alSym("!="), alSym("go"), 0}, []any{alSym(">"), alSym("j"), 0}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("par"), alSym("i64"), []any{alSym("shr"), []any{alSym("-"), alSym("j"), 1}, 1}},
							[]any{
								alSym("pd"),
								alSym("f64"),
								[]any{alSym("loadx"), alSym("f64"), alSym("p"), alSym("par"), 16, 0},
							},
							[]any{
								alSym("pu"),
								alSym("i64"),
								[]any{alSym("f64->i64"), []any{alSym("loadx"), alSym("f64"), alSym("p"), alSym("par"), 16, 8}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("f<"), alSym("d"), alSym("pd")},
								[]any{
									alSym("and"),
									[]any{alSym("f=="), alSym("d"), alSym("pd")},
									[]any{
										alSym("<"),
										alSym("upk"),
										[]any{alSym("load"), alSym("i64"), alSym("pkp"), []any{alSym("*"), alSym("pu"), 24}},
									},
								},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("storex"), alSym("f64"), alSym("p"), alSym("j"), 16, 0, alSym("pd")},
								[]any{
									alSym("storex"),
									alSym("f64"),
									alSym("p"),
									alSym("j"),
									16,
									8,
									[]any{alSym("i64->f64"), alSym("pu")},
								},
								[]any{alSym("set!"), alSym("j"), alSym("par")},
							},
							[]any{alSym("set!"), alSym("go"), 0},
						},
					},
				},
				[]any{alSym("storex"), alSym("f64"), alSym("p"), alSym("j"), 16, 0, alSym("d")},
				[]any{
					alSym("storex"),
					alSym("f64"),
					alSym("p"),
					alSym("j"),
					16,
					8,
					[]any{alSym("i64->f64"), alSym("u")},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_eb_cand_down",
			[]any{
				[]any{alSym("cp"), alSym("i64")},
				[]any{alSym("pkb"), alSym("i64")},
				[]any{alSym("cn"), alSym("i64")},
				[]any{alSym("j0"), alSym("i64")},
				[]any{alSym("d"), alSym("f64")},
				[]any{alSym("u"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cp")}},
					[]any{alSym("pkp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pkb")}},
					[]any{
						alSym("upk"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), alSym("pkp"), []any{alSym("*"), alSym("u"), 24}},
					},
					[]any{alSym("j"), alSym("i64"), alSym("j0")},
					[]any{alSym("go"), alSym("i64"), 1},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("go"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("l"), alSym("i64"), []any{alSym("+"), []any{alSym("shl"), alSym("j"), 1}, 1}}},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("l"), alSym("cn")},
							[]any{alSym("set!"), alSym("go"), 0},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("r"), alSym("i64"), []any{alSym("+"), alSym("l"), 1}},
									[]any{
										alSym("bd"),
										alSym("f64"),
										[]any{alSym("loadx"), alSym("f64"), alSym("p"), alSym("l"), 16, 0},
									},
									[]any{
										alSym("bu"),
										alSym("i64"),
										[]any{alSym("f64->i64"), []any{alSym("loadx"), alSym("f64"), alSym("p"), alSym("l"), 16, 8}},
									},
									[]any{
										alSym("bpk"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), alSym("pkp"), []any{alSym("*"), alSym("bu"), 24}},
									},
									[]any{alSym("bi"), alSym("i64"), alSym("l")},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("r"), alSym("cn")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("rd"),
												alSym("f64"),
												[]any{alSym("loadx"), alSym("f64"), alSym("p"), alSym("r"), 16, 0},
											},
											[]any{
												alSym("ru"),
												alSym("i64"),
												[]any{alSym("f64->i64"), []any{alSym("loadx"), alSym("f64"), alSym("p"), alSym("r"), 16, 8}},
											},
											[]any{
												alSym("rpk"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), alSym("pkp"), []any{alSym("*"), alSym("ru"), 24}},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym("f<"), alSym("rd"), alSym("bd")},
												[]any{
													alSym("and"),
													[]any{alSym("f=="), alSym("rd"), alSym("bd")},
													[]any{alSym("<"), alSym("rpk"), alSym("bpk")},
												},
											},
											[]any{
												alSym("progn"),
												[]any{alSym("set!"), alSym("bd"), alSym("rd")},
												[]any{alSym("set!"), alSym("bu"), alSym("ru")},
												[]any{alSym("set!"), alSym("bpk"), alSym("rpk")},
												[]any{alSym("set!"), alSym("bi"), alSym("r")},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("f<"), alSym("bd"), alSym("d")},
										[]any{
											alSym("and"),
											[]any{alSym("f=="), alSym("bd"), alSym("d")},
											[]any{alSym("<"), alSym("bpk"), alSym("upk")},
										},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("storex"), alSym("f64"), alSym("p"), alSym("j"), 16, 0, alSym("bd")},
										[]any{
											alSym("storex"),
											alSym("f64"),
											alSym("p"),
											alSym("j"),
											16,
											8,
											[]any{alSym("i64->f64"), alSym("bu")},
										},
										[]any{alSym("set!"), alSym("j"), alSym("bi")},
									},
									[]any{alSym("set!"), alSym("go"), 0},
								},
							},
						},
					},
				},
				[]any{alSym("storex"), alSym("f64"), alSym("p"), alSym("j"), 16, 0, alSym("d")},
				[]any{
					alSym("storex"),
					alSym("f64"),
					alSym("p"),
					alSym("j"),
					16,
					8,
					[]any{alSym("i64->f64"), alSym("u")},
				},
				[]any{alSym("ret")},
			},
		},
	}
}

// Native zero-alloc layer-0 CSR beam driver for `ext-bytes-f32-beam-search` (reusing `rt_w1d_f32_dots`).
// local
func xaAirRtW1dExtBytesF32BeamRun() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_eb_beam_stamp",
			[]any{
				[]any{alSym("nbrp"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
				[]any{alSym("visp"), alSym("i64")},
				[]any{alSym("idp"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("np"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("nbrp")}},
					[]any{alSym("vp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("visp")}},
					[]any{alSym("ip"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("idp")}},
					[]any{alSym("w"), alSym("i64"), 0},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("cnt")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("v"),
								alSym("i64"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("np"), alSym("i"), 4, 0},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<"), alSym("v"), 0}, []any{alSym(">="), alSym("v"), alSym("n")}},
							[]any{alSym("ret"), -1},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("wi"), alSym("i64"), []any{alSym("shr"), alSym("v"), 6}},
								[]any{alSym("bit"), alSym("i64"), []any{alSym("shl"), 1, []any{alSym("and"), alSym("v"), 63}}},
								[]any{
									alSym("old"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i64"), alSym("vp"), alSym("wi"), 8, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("old"), alSym("bit")}, 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("storex"),
										alSym("i64"),
										alSym("vp"),
										alSym("wi"),
										8,
										0,
										[]any{alSym("or"), alSym("old"), alSym("bit")},
									},
									[]any{
										alSym("storex"),
										alSym("i32"),
										alSym("ip"),
										alSym("w"),
										4,
										0,
										[]any{alSym("trunc"), alSym("i32"), alSym("v")},
									},
									[]any{alSym("set!"), alSym("w"), []any{alSym("+"), alSym("w"), 1}},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), alSym("w")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_eb_beam_merge",
			[]any{
				[]any{alSym("rp"), alSym("i64")},
				[]any{alSym("cp"), alSym("i64")},
				[]any{alSym("pkb"), alSym("i64")},
				[]any{alSym("ef"), alSym("i64")},
				[]any{alSym("ccap"), alSym("i64")},
				[]any{alSym("rn0"), alSym("i64")},
				[]any{alSym("cn0"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("idp"), alSym("i64")},
				[]any{alSym("w"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("rn"), alSym("i64"), alSym("rn0")},
					[]any{alSym("cn"), alSym("i64"), alSym("cn0")},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("w")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("dv"),
								alSym("f64"),
								[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("bp")}, alSym("i"), 8, 0},
							},
							[]any{
								alSym("v"),
								alSym("i64"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("idp")}, alSym("i"), 4, 0},
								},
							},
							[]any{
								alSym("wd"),
								alSym("f64"),
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("rn"), 0},
									[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("rp")}, 0},
									[]any{alSym("f"), 1.0e+300},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("f=="), alSym("dv"), alSym("dv")},
								[]any{
									alSym("or"),
									[]any{alSym("<"), alSym("rn"), alSym("ef")},
									[]any{alSym("f<="), alSym("dv"), alSym("wd")},
								},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("cn"), alSym("ccap")},
									[]any{
										alSym("progn"),
										[]any{
											alSym("call-void"),
											"rt_w1d_eb_cand_up",
											alSym("cp"),
											alSym("pkb"),
											alSym("cn"),
											alSym("dv"),
											alSym("v"),
										},
										[]any{alSym("set!"), alSym("cn"), []any{alSym("+"), alSym("cn"), 1}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("rn"), alSym("ef")},
									[]any{
										alSym("progn"),
										[]any{
											alSym("call-void"),
											"rt_w1d_eb_res_up",
											alSym("rp"),
											alSym("pkb"),
											alSym("rn"),
											alSym("dv"),
											alSym("v"),
										},
										[]any{alSym("set!"), alSym("rn"), []any{alSym("+"), alSym("rn"), 1}},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("wu"),
												alSym("i64"),
												[]any{
													alSym("f64->i64"),
													[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("rp")}, 8},
												},
											},
											[]any{
												alSym("wpk"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("pkb")},
													[]any{alSym("*"), alSym("wu"), 24},
												},
											},
											[]any{
												alSym("vpk"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("pkb")},
													[]any{alSym("*"), alSym("v"), 24},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym("f<"), alSym("dv"), alSym("wd")},
												[]any{
													alSym("and"),
													[]any{alSym("f=="), alSym("dv"), alSym("wd")},
													[]any{alSym("<"), alSym("vpk"), alSym("wpk")},
												},
											},
											[]any{
												alSym("call-void"),
												"rt_w1d_eb_res_down",
												alSym("rp"),
												alSym("pkb"),
												alSym("rn"),
												0,
												alSym("dv"),
												alSym("v"),
											},
										},
									},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), []any{alSym("or"), []any{alSym("shl"), alSym("rn"), 32}, alSym("cn")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_eb_beam_run",
			[]any{
				[]any{alSym("wq"), alSym("i64")},
				[]any{alSym("base"), alSym("i64")},
				[]any{alSym("wm"), alSym("i64")},
				[]any{alSym("ws"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("buf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
					[]any{alSym("ids"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 2048}}},
					[]any{alSym("ma"), alSym("i64"), []any{alSym("+"), alSym("wm"), 11}},
					[]any{alSym("sa"), alSym("i64"), []any{alSym("+"), alSym("ws"), 11}},
					[]any{
						alSym("vecb"),
						alSym("i64"),
						[]any{
							alSym("+"),
							alSym("base"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ma")}, 0},
						},
					},
					[]any{
						alSym("dim"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ma")}, 8},
					},
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ma")}, 16},
					},
					[]any{
						alSym("opos"),
						alSym("i64"),
						[]any{
							alSym("+"),
							alSym("base"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ma")}, 24},
						},
					},
					[]any{
						alSym("npos"),
						alSym("i64"),
						[]any{
							alSym("+"),
							alSym("base"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ma")}, 32},
						},
					},
					[]any{
						alSym("e0"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ma")}, 40},
					},
					[]any{
						alSym("pkb"),
						alSym("i64"),
						[]any{
							alSym("+"),
							alSym("base"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ma")}, 48},
						},
					},
					[]any{
						alSym("su"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ma")}, 56},
					},
					[]any{
						alSym("ef"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ma")}, 64},
					},
					[]any{
						alSym("ccap"),
						alSym("i64"),
						[]any{
							alSym("f64->i64"),
							[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("sa")}, 16},
						},
					},
					[]any{alSym("rp"), alSym("i64"), []any{alSym("+"), alSym("sa"), 32}},
					[]any{
						alSym("cp"),
						alSym("i64"),
						[]any{alSym("+"), alSym("rp"), []any{alSym("shl"), alSym("ef"), 4}},
					},
					[]any{
						alSym("vp"),
						alSym("i64"),
						[]any{alSym("+"), alSym("cp"), []any{alSym("shl"), alSym("ccap"), 4}},
					},
					[]any{alSym("vw"), alSym("i64"), []any{alSym("shr"), []any{alSym("+"), alSym("n"), 63}, 6}},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
					[]any{alSym("z"), alSym("i64"), 0},
					[]any{alSym("rn"), alSym("i64"), 1},
					[]any{alSym("cn"), alSym("i64"), 1},
					[]any{alSym("go"), alSym("i64"), 1},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sb"), 2},
					[]any{
						alSym("call-void"),
						"rt_w1d_sb_charge",
						[]any{
							alSym("+"),
							1,
							[]any{alSym("+"), alSym("vw"), []any{alSym("+"), []any{alSym("shr"), alSym("dim"), 4}, 1}},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("z"), alSym("vw")},
					[]any{alSym("storex"), alSym("i64"), []any{alSym("i64->ptr"), alSym("vp")}, alSym("z"), 8, 0, 0},
					[]any{alSym("set!"), alSym("z"), []any{alSym("+"), alSym("z"), 1}},
				},
				[]any{
					alSym("storex"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("vp")},
					[]any{alSym("shr"), alSym("su"), 6},
					8,
					0,
					[]any{alSym("shl"), 1, []any{alSym("and"), alSym("su"), 63}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					[]any{alSym("i64->ptr"), alSym("ids")},
					0,
					[]any{alSym("trunc"), alSym("i32"), alSym("su")},
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_f32_dots",
					[]any{alSym("+"), alSym("wq"), 11},
					alSym("vecb"),
					alSym("dim"),
					alSym("dim"),
					alSym("ids"),
					0,
					1,
					alSym("buf"),
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("sd"),
							alSym("f64"),
							[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("buf")}, 0},
						},
					},
					[]any{alSym("store"), alSym("f64"), []any{alSym("i64->ptr"), alSym("rp")}, 0, alSym("sd")},
					[]any{
						alSym("store"),
						alSym("f64"),
						[]any{alSym("i64->ptr"), alSym("rp")},
						8,
						[]any{alSym("i64->f64"), alSym("su")},
					},
					[]any{alSym("store"), alSym("f64"), []any{alSym("i64->ptr"), alSym("cp")}, 0, alSym("sd")},
					[]any{
						alSym("store"),
						alSym("f64"),
						[]any{alSym("i64->ptr"), alSym("cp")},
						8,
						[]any{alSym("i64->f64"), alSym("su")},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("and"), []any{alSym("!="), alSym("go"), 0}, []any{alSym(">"), alSym("cn"), 0}},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("cd"),
								alSym("f64"),
								[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("cp")}, 0},
							},
							[]any{
								alSym("cu"),
								alSym("i64"),
								[]any{
									alSym("f64->i64"),
									[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("cp")}, 8},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">="), alSym("rn"), alSym("ef")},
								[]any{
									alSym("f>"),
									alSym("cd"),
									[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("rp")}, 0},
								},
							},
							[]any{alSym("set!"), alSym("go"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("cn"), []any{alSym("-"), alSym("cn"), 1}},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("cn"), 0},
									[]any{
										alSym("call-void"),
										"rt_w1d_eb_cand_down",
										alSym("cp"),
										alSym("pkb"),
										alSym("cn"),
										0,
										[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("cp")}, alSym("cn"), 16, 0},
										[]any{
											alSym("f64->i64"),
											[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("cp")}, alSym("cn"), 16, 8},
										},
									},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("o0"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("opos")}, alSym("cu"), 4, 0},
											},
										},
										[]any{
											alSym("o1"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("loadx"),
													alSym("i32"),
													[]any{alSym("i64->ptr"), alSym("opos")},
													[]any{alSym("+"), alSym("cu"), 1},
													4,
													0,
												},
											},
										},
										[]any{alSym("pos"), alSym("i64"), alSym("o0")},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym(">"), alSym("o0"), alSym("o1")},
											[]any{alSym(">"), alSym("o1"), alSym("e0")},
										},
										[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
									},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("pos"), alSym("o1")},
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("o1"), alSym("pos")}},
												[]any{
													alSym("ck"),
													alSym("i64"),
													[]any{alSym("select"), []any{alSym(">"), alSym("rem"), 512}, 512, alSym("rem")},
												},
												[]any{
													alSym("w"),
													alSym("i64"),
													[]any{
														alSym("call"),
														"rt_w1d_eb_beam_stamp",
														[]any{alSym("+"), alSym("npos"), []any{alSym("shl"), alSym("pos"), 2}},
														alSym("ck"),
														alSym("vp"),
														alSym("ids"),
														alSym("n"),
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("<"), alSym("w"), 0},
												[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("sb"), 2},
												[]any{
													alSym("call-void"),
													"rt_w1d_sb_charge",
													[]any{
														alSym("+"),
														1,
														[]any{alSym("*"), alSym("ck"), []any{alSym("+"), []any{alSym("shr"), alSym("dim"), 4}, 1}},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">"), alSym("w"), 0},
												[]any{
													alSym("let"),
													[]any{[]any{alSym("rc"), alSym("i64"), 0}},
													[]any{
														alSym("call-void"),
														"rt_w1d_f32_dots",
														[]any{alSym("+"), alSym("wq"), 11},
														alSym("vecb"),
														alSym("dim"),
														alSym("dim"),
														alSym("ids"),
														0,
														alSym("w"),
														alSym("buf"),
													},
													[]any{
														alSym("set!"),
														alSym("rc"),
														[]any{
															alSym("call"),
															"rt_w1d_eb_beam_merge",
															alSym("rp"),
															alSym("cp"),
															alSym("pkb"),
															alSym("ef"),
															alSym("ccap"),
															alSym("rn"),
															alSym("cn"),
															alSym("buf"),
															alSym("ids"),
															alSym("w"),
														},
													},
													[]any{alSym("set!"), alSym("rn"), []any{alSym("shr"), alSym("rc"), 32}},
													[]any{alSym("set!"), alSym("cn"), []any{alSym("and"), alSym("rc"), 4294967295}},
												},
											},
										},
										[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 512}},
									},
								},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("m"), alSym("i64"), []any{alSym("-"), alSym("rn"), 1}}},
					[]any{
						alSym("while"),
						[]any{alSym(">"), alSym("m"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("td"),
									alSym("f64"),
									[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("rp")}, 0},
								},
								[]any{
									alSym("tu"),
									alSym("f64"),
									[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("rp")}, 8},
								},
								[]any{
									alSym("md"),
									alSym("f64"),
									[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("rp")}, alSym("m"), 16, 0},
								},
								[]any{
									alSym("mu"),
									alSym("i64"),
									[]any{
										alSym("f64->i64"),
										[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("rp")}, alSym("m"), 16, 8},
									},
								},
							},
							[]any{
								alSym("storex"),
								alSym("f64"),
								[]any{alSym("i64->ptr"), alSym("rp")},
								alSym("m"),
								16,
								0,
								alSym("td"),
							},
							[]any{
								alSym("storex"),
								alSym("f64"),
								[]any{alSym("i64->ptr"), alSym("rp")},
								alSym("m"),
								16,
								8,
								alSym("tu"),
							},
							[]any{
								alSym("call-void"),
								"rt_w1d_eb_res_down",
								alSym("rp"),
								alSym("pkb"),
								alSym("m"),
								0,
								alSym("md"),
								alSym("mu"),
							},
						},
						[]any{alSym("set!"), alSym("m"), []any{alSym("-"), alSym("m"), 1}},
					},
				},
				[]any{
					alSym("store"),
					alSym("f64"),
					[]any{alSym("i64->ptr"), alSym("sa")},
					0,
					[]any{alSym("i64->f64"), alSym("rn")},
				},
				[]any{
					alSym("store"),
					alSym("f64"),
					[]any{alSym("i64->ptr"), alSym("sa")},
					8,
					[]any{alSym("f"), 0.0},
				},
				[]any{alSym("ret"), 1},
			},
		},
	}
}

// Complete routine list merged into `xa-air-rt-w1d-routines`.
func xaAirRtW1dSivRoutines() any {
	return xaAirRtFlattenData(
		[]any{
			xaAirRtW1dSivCore(),
			xaAirRtW1dSivDrivers(),
			xaAirRtW1dSslotCore(),
			xaAirRtW1dSslotRead(),
			xaAirRtW1dSslotHmacCore(),
			xaAirRtW1dSslotBuiltins(),
			xaAirRtW1dSslotGcmSync(),
			xaAirRtW1dSslotGcmCache(),
			xaAirRtW1dSslotGcmAcq(),
			xaAirRtW1dSslotAead(),
			xaAirRtW1dSslotAeadInto(),
			xaAirRtW1dSslotTls13Core(),
			xaAirRtW1dSslotTls13Ops(),
			xaAirRtW1dSslotKdf(),
			xaAirRtW1dKeccakAvx512(),
			xaAirRtW1dExtBytesCore(),
			xaAirRtW1dExtBytesOps(),
			xaAirRtW1dExtBytesOpsB(),
			xaAirRtW1dExtBytesF32DotSimd(),
			xaAirRtW1dExtBytesF32L2Simd(),
			xaAirRtW1dExtBytesF32Api(),
			xaAirRtW1dExtBytesF32BatchApi(),
			xaAirRtW1dF32DotsSeqX64(),
			xaAirRtW1dExtBytesF32CertifySc(),
			xaAirRtW1dExtBytesF32CertifySimd(),
			xaAirRtW1dExtBytesF32CertifyApi(),
			xaAirRtW1dExtBytesF32BeamHeaps(),
			xaAirRtW1dExtBytesF32BeamRun(),
			xaAirRtW1dExtBytesF32BeamApi(),
			xaAirRtW1dExtBytesPrescan(),
		},
		nil,
	)
}

