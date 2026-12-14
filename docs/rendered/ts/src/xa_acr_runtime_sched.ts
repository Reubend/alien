// [Alien pure view (ts) | 36 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/** Emit worker-local pooling and initial actor context setup. */
// local
function xaAcrRtSchedInitTc(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_pool_pop",
      [[sym("w"), sym("i64")], [sym("ssz"), sym("i64")]],
      sym("->"),
      [sym("i64"), sym("i64"), sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("call-void"), "rt_spin_lock", sym("w")],
      [
        sym("let"),
        [[sym("phead"), sym("i64"), [sym("@l"), sym("w"), 128n]]],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("phead"), 0n],
            [sym("=="), [sym("@l"), [sym("+"), sym("phead"), 122960n], 0n], sym("ssz")]
          ],
          [
            sym("let"),
            [[sym("pcnt"), sym("i64"), [sym("@l"), sym("w"), 136n]]],
            [sym("@s"), sym("w"), 128n, [sym("@l"), [sym("+"), sym("phead"), 122944n], 0n]],
            [sym("if"), [sym(">"), sym("pcnt"), 0n], [sym("@s"), sym("w"), 136n, [sym("-"), sym("pcnt"), 1n]]],
            [sym("call-void"), "rt_spin_unlock", sym("w")],
            [
              sym("ret"),
              sym("phead"),
              [sym("@l"), [sym("+"), sym("phead"), 122952n], 0n],
              [sym("@l"), [sym("+"), sym("phead"), 122968n], 0n],
              [sym("@l"), [sym("+"), sym("phead"), 122976n], 0n]
            ]
          ]
        ]
      ],
      [sym("call-void"), "rt_spin_unlock", sym("w")],
      [sym("ret"), 0n, 0n, 0n, 0n]
    ],
    [
      sym("routine"),
      "rt_acr_init_tc",
      [[sym("act"), sym("i64")], [sym("w"), sym("i64")], [sym("ns"), sym("i64")], [sym("rb"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("@l"), sym("act"), 32n]],
          [sym("stk"), sym("i64"), [sym("@l"), sym("act"), 40n]],
          [sym("ssz"), sym("i64"), [sym("@l"), sym("act"), 48n]],
          [sym("slab_on"), sym("i64"), [sym("@gla"), "acr_slab_enabled"]],
          [
            sym("top"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), sym("slab_on"), 0n],
              sym("tc"),
              [sym("+"), [sym("+"), sym("stk"), sym("ssz")], 2560n]
            ]
          ],
          [sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("tc")]],
          [sym("nsz"), sym("i64"), [sym("@gla"), "acr_nursery_bytes"]],
          [sym("guard_off"), sym("i64"), [sym("@gla"), "acr_guard_bytes"]],
          [sym("nid"), sym("i64"), [sym("@gla"), "rt_node_id"]]
        ],
        [sym("@s"), [sym("+"), sym("tc"), 63392n], 0n, 0n],
        [sym("store"), sym("i64"), sym("tp"), 0n, sym("tc")],
        [
          sym("store"),
          sym("i64"),
          sym("tp"),
          8n,
          [sym("or"), [sym("shl"), sym("nid"), 32n], [sym("and"), [sym("@l"), sym("act"), 0n], 4294967295n]]
        ],
        [sym("store"), sym("i64"), sym("tp"), 16n, sym("ns")],
        [sym("store"), sym("i64"), sym("tp"), 24n, [sym("+"), sym("ns"), sym("nsz")]],
        [sym("store"), sym("i64"), sym("tp"), 32n, sym("nsz")],
        [sym("store"), sym("i64"), sym("tp"), 80n, sym("nsz")],
        [sym("store"), sym("i64"), sym("tp"), 120n, sym("rb")],
        [sym("store"), sym("i64"), sym("tp"), 136n, 512n],
        [sym("store"), sym("val"), sym("tp"), 232n, [null]],
        [sym("store"), sym("val"), sym("tp"), 240n, [null]],
        [sym("store"), sym("val"), sym("tp"), 248n, [null]],
        [sym("store"), sym("val"), sym("tp"), 256n, [null]],
        [sym("store"), sym("i64"), sym("tp"), 272n, 1n],
        [sym("store"), sym("i64"), sym("tp"), 504n, [sym("+"), sym("stk"), sym("guard_off")]],
        [sym("@s"), [sym("+"), sym("tc"), 122880n], 0n, [sym("@gla"), "acr_slice_budget"]],
        [sym("@s"), [sym("+"), sym("tc"), 122888n], 0n, sym("act")],
        [sym("@s"), [sym("+"), sym("tc"), 122896n], 0n, sym("w")],
        [sym("@s"), [sym("+"), sym("tc"), 122904n], 0n, 0n],
        [sym("@s"), [sym("+"), sym("tc"), 122912n], 0n, 0n],
        [sym("@s"), [sym("+"), sym("tc"), 122920n], 0n, 0n],
        [sym("@s"), [sym("+"), sym("tc"), 122928n], 0n, 0n],
        [sym("@s"), [sym("+"), sym("tc"), 122936n], 0n, 0n],
        [sym("@s"), [sym("+"), sym("tc"), 122944n], 0n, 0n],
        [sym("@s"), [sym("+"), sym("tc"), 122952n], 0n, 0n],
        [sym("@s"), [sym("+"), sym("tc"), 122960n], 0n, 0n],
        [sym("@s"), [sym("+"), sym("tc"), 122968n], 0n, 0n],
        [sym("@s"), [sym("+"), sym("tc"), 122976n], 0n, 0n],
        [sym("@s"), [sym("+"), sym("tc"), 184n], 0n, 0n],
        [
          sym("let"),
          [[sym("pol"), sym("i64"), [sym("@gla"), "acr_nursery_max"]]],
          [
            sym("@s"),
            [sym("+"), sym("tc"), 122992n],
            0n,
            [sym("if"), [sym("<"), sym("pol"), 0n], [sym("-"), 0n, sym("pol")], sym("pol")]
          ]
        ],
        [sym("@s"), [sym("+"), sym("tc"), 123000n], 0n, 0n],
        [
          sym("ret"),
          [
            sym("call"),
            "rt_acr_ctx_init_frame",
            sym("top"),
            [sym("sym-addr"), "rt_acr_actor_entry"],
            sym("ns"),
            [sym("+"), sym("ns"), sym("nsz")]
          ]
        ]
      ]
    ]
  ];
}

/** Build locked mailbox admission, inline publication, and enqueue forms. */
// local
function xaAcrRtSchedDeliveryMailbox(): unknown {
  return [sym("let*"), [[sym("mlen"), sym("i64"), [sym("@l"), sym("act"), 168n]], [sym("plen"), sym("i64"), [sym("if"), [sym("=="), [sym("@la"), sym("act"), 112n], 0n], [sym("@la"), sym("act"), 224n], 0n]], [sym("mcap"), sym("i64"), [sym("@gla"), "acr_max_mbox"]], [sym("tot"), sym("i64"), [sym("+"), sym("mlen"), sym("plen")]]], [sym("if"), [sym(">="), [sym("+"), sym("tot"), 1n], sym("mcap")], [sym("let"), [[sym("dlen"), sym("i64"), 0n]], [sym("if"), [sym("<"), sym("tot"), sym("mcap")], [sym("let"), [[sym("btc0"), sym("i64"), [sym("@la"), sym("act"), 32n]]], [sym("if"), [sym("and"), [sym("!="), sym("btc0"), 0n], [sym("!="), [sym("@la"), [sym("+"), sym("btc0"), 122960n], 0n], 0n]], [sym("set!"), sym("dlen"), 1n]]]], [sym("if"), [sym(">="), [sym("+"), sym("tot"), sym("dlen")], sym("mcap")], [sym("progn"), [sym("@unspin"), sym("mlk")], [sym("ret"), -1n]]]]], [sym("if"), [sym("and"), [sym("=="), sym("immediate"), 1n], [sym("=="), sym("mlen"), 0n], [sym("=="), sym("plen"), 0n], [sym(">"), sym("mcap"), 1n], [sym("=="), [sym("@la"), sym("act"), 16n], 4n], [sym("=="), [sym("@l"), sym("act"), 144n], 0n], [sym("!="), [sym("@l"), sym("act"), 128n], -2n]], [sym("let*"), [[sym("cur_tc"), sym("i64"), [sym("tc-load"), sym("base")]], [sym("cur_act"), sym("i64"), [sym("@l"), [sym("+"), sym("cur_tc"), 122888n], 0n]], [sym("cur_w"), sym("i64"), [sym("@l"), [sym("+"), sym("cur_tc"), 122896n], 0n]]], [sym("if"), [sym("and"), [sym("!="), sym("cur_act"), 0n], [sym("!="), sym("cur_w"), 0n], [sym("=="), [sym("@la"), sym("act"), 8n], [sym("@l"), sym("cur_w"), 72n]], [sym("=="), [sym("@l"), sym("cur_w"), 80n], 0n], [sym("=="), [sym("@la"), sym("cur_w"), 8n], 0n], [sym("=="), [sym("@gla"), "acr_sim_seed"], 0n]], [sym("let"), [[sym("cl_em0"), sym("i64"), 0n]], xaAcrClOwnerEmptyForm(sym("cur_w"), sym("cl_em0")), [sym("if"), [sym("!="), sym("cl_em0"), 0n], [sym("let"), [[sym("btc"), sym("i64"), [sym("@l"), sym("act"), 32n]]], [sym("if"), [sym("and"), [sym("!="), sym("btc"), 0n], [sym("!="), [sym("@l"), sym("act"), 24n], 0n], [sym("=="), [sym("@l"), sym("act"), 248n], 0n], [sym("=="), [sym("@l"), [sym("+"), sym("btc"), 122960n], 0n], 0n]], [sym("progn"), [sym("@s"), sym("act"), 16n, 0n], [sym("@s"), [sym("+"), sym("btc"), 122960n], 0n, [sym("xor"), sym("payload"), 3n]], [sym("let"), [[sym("old_rn"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 80n, sym("act")]]], [sym("if"), [sym("!="), sym("old_rn"), 0n], xaAcrClPushPubForm(sym("cur_w"), sym("old_rn"), null)], [sym("let"), [[sym("wake_i"), sym("i64"), [sym("if"), [sym("and"), [sym("=="), [sym("@gla"), "acr_idle_nappers"], 0n], [sym("!="), [sym("@gla"), "acr_idle_sleepers"], 0n]], 1n, 0n]]], [sym("@unspin"), sym("mlk")], [sym("if"), [sym("!="), sym("old_rn"), 0n], [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("cur_w")], [sym("if"), [sym("!="), sym("wake_i"), 0n], [sym("call-void"), "rt_acr_signal_sleeping_peer", sym("cur_w")]]], [sym("ret"), 1n]]]]]]]]]]], [sym("if"), [sym("and"), [sym("=="), sym("immediate"), 1n], [sym("=="), sym("mlen"), 0n]], [sym("progn"), [sym("@s"), sym("act"), 200n, [sym("xor"), sym("payload"), 3n]], [sym("if"), [sym("and"), [sym("=="), sym("plen"), 0n], [sym(">"), sym("mcap"), 1n]], [sym("set!"), sym("can_direct"), 1n]]], [sym("let"), [[sym("tl"), sym("i64"), [sym("@l"), sym("act"), 80n]], [sym("msg"), sym("i64"), sym("payload")], [sym("append_node"), sym("i64"), 1n]], [sym("if"), [sym("=="), sym("immediate"), 1n], [sym("let"), [[sym("wi"), sym("i64"), [sym("if"), [sym("and"), [sym("!="), sym("tl"), 0n], [sym("!="), [sym("and"), [sym("@l"), sym("tl"), 16n], [sym("shl"), 1n, 59n]], 0n]], [sym("@l"), sym("tl"), 32n], 256n]]], [sym("if"), [sym("<"), sym("wi"), 256n], [sym("progn"), [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("tl")], sym("wi"), 8n, 40n, sym("payload")], [sym("@s"), sym("tl"), 32n, [sym("+"), sym("wi"), 1n]], [sym("set!"), sym("append_node"), 0n]], [sym("progn"), [sym("set!"), sym("msg"), [sym("call"), "rt_acr_msg_alloc"]], [sym("if"), [sym("=="), sym("msg"), 0n], [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("mlk")], [sym("ret"), -2n]]], [sym("@s"), sym("msg"), 16n, [sym("shl"), 1n, 59n]], [sym("@s"), sym("msg"), 24n, 0n], [sym("@s"), sym("msg"), 32n, 1n], [sym("@s"), sym("msg"), 40n, sym("payload")]]]], [sym("if"), [sym("=="), sym("immediate"), 2n], [sym("let"), [[sym("c0"), sym("i64"), [sym("@l"), sym("payload"), 0n]], [sym("c1"), sym("i64"), [sym("@l"), sym("payload"), 8n]], [sym("wi"), sym("i64"), [sym("if"), [sym("and"), [sym("!="), sym("tl"), 0n], [sym("!="), [sym("and"), [sym("@l"), sym("tl"), 16n], [sym("shl"), 1n, 59n]], 0n]], [sym("@l"), sym("tl"), 32n], 256n]]], [sym("if"), [sym("<="), sym("wi"), 253n], [sym("progn"), [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("tl")], sym("wi"), 8n, 40n, 4n], [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("tl")], [sym("+"), sym("wi"), 1n], 8n, 40n, sym("c0")], [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("tl")], [sym("+"), sym("wi"), 2n], 8n, 40n, sym("c1")], [sym("@s"), sym("tl"), 32n, [sym("+"), sym("wi"), 3n]], [sym("set!"), sym("append_node"), 0n]], [sym("progn"), [sym("set!"), sym("msg"), [sym("call"), "rt_acr_msg_alloc"]], [sym("if"), [sym("=="), sym("msg"), 0n], [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("mlk")], [sym("ret"), -2n]]], [sym("@s"), sym("msg"), 16n, [sym("shl"), 1n, 59n]], [sym("@s"), sym("msg"), 24n, 0n], [sym("@s"), sym("msg"), 32n, 3n], [sym("@s"), sym("msg"), 40n, 4n], [sym("@s"), sym("msg"), 48n, sym("c0")], [sym("@s"), sym("msg"), 56n, sym("c1")]]]]]], [sym("if"), [sym("!="), sym("append_node"), 0n], [sym("progn"), [sym("@s"), sym("msg"), 0n, 0n], [sym("if"), [sym("=="), sym("tl"), 0n], [sym("@s"), sym("act"), 72n, sym("msg")], [sym("@s"), sym("tl"), 0n, sym("msg")]], [sym("@s"), sym("act"), 80n, sym("msg")]]]]], [sym("set!"), sym("notify"), [sym("if"), [sym("=="), sym("mlen"), 0n], 1n, 0n]], [sym("@s"), sym("act"), 168n, [sym("+"), sym("mlen"), 1n]]];
}

/** Build the worker-locked wake and handoff retry loop. */
// local
function xaAcrRtSchedDeliveryWakeLoop(): unknown {
  return [sym("while"), [sym("=="), 1n, 1n], [sym("set!"), sym("w"), [sym("+"), sym("warr"), [sym("*"), sym("widx"), 192n]]], [sym("@spin"), sym("w")], [sym("let"), [[sym("widx2"), sym("i64"), [sym("@l"), sym("act"), 8n]]], [sym("if"), [sym("=="), sym("widx2"), sym("widx")], [sym("let"), [[sym("timed"), sym("i64"), [sym("if"), [sym("or"), [sym("!="), [sym("@l"), sym("act"), 144n], 0n], [sym("=="), [sym("@l"), sym("act"), 128n], -2n]], 1n, 0n]], [sym("sim_d"), sym("i64"), [sym("@gla"), "acr_sim_seed"]]], [sym("if"), [sym("and"), [sym("!="), sym("timed"), 0n], [sym("=="), [sym("@l"), sym("act"), 16n], 4n]], [sym("call-void"), "rt_acr_timer_remove_locked", sym("w"), sym("act")]], [sym("if"), [sym("=="), [sym("@l"), sym("act"), 16n], 4n], [sym("progn"), [sym("@s"), sym("act"), 16n, 0n], [sym("if"), [sym("and"), [sym("!="), sym("can_direct"), 0n], [sym("=="), sym("timed"), 0n]], [sym("let"), [[sym("btc"), sym("i64"), [sym("@l"), sym("act"), 32n]]], [sym("if"), [sym("and"), [sym("!="), sym("btc"), 0n], [sym("!="), [sym("@l"), sym("act"), 24n], 0n], [sym("=="), [sym("@l"), sym("act"), 248n], 0n], [sym("=="), [sym("@l"), [sym("+"), sym("btc"), 122960n], 0n], 0n]], [sym("progn"), [sym("@s"), [sym("+"), sym("btc"), 122960n], 0n, [sym("xor"), sym("payload"), 3n]], [sym("@s"), sym("act"), 200n, 0n], [sym("@s"), sym("act"), 168n, 0n]]]]], [sym("let"), [[sym("cw_cl"), sym("i64"), 0n]], [sym("if"), [sym("!="), sym("cur_w"), 0n], xaAcrClLenSetForm(sym("cur_w"), sym("cw_cl"))], [sym("if"), [sym("and"), [sym("!="), sym("cur_act"), 0n], [sym("!="), sym("cur_w"), 0n], [sym("=="), sym("sim_d"), 0n], [sym("or"), [sym("=="), sym("timed"), 0n], [sym("and"), [sym("=="), [sym("@l"), sym("w"), 8n], 0n], [sym("=="), [sym("@la"), sym("cur_w"), 8n], 0n], [sym("=="), sym("cw_cl"), 0n]]], [sym("=="), [sym("@l"), sym("cur_w"), 80n], 0n]], [sym("progn"), [sym("@s"), sym("act"), 128n, 0n], [sym("if"), [sym("!="), sym("w"), sym("cur_w")], [sym("progn"), [sym("@sr"), sym("act"), 8n, [sym("@l"), sym("cur_w"), 72n]], [sym("@s"), sym("w"), 56n, [sym("-"), [sym("@l"), sym("w"), 56n], 1n]], [sym("@unspin"), sym("w")], [sym("set!"), sym("w"), sym("cur_w")], [sym("@spin"), sym("w")], [sym("@s"), sym("w"), 56n, [sym("+"), [sym("@l"), sym("w"), 56n], 1n]]]], [sym("@s"), sym("act"), 56n, 0n], [sym("let"), [[sym("old_next"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 80n, sym("act")]], [sym("w_cl0"), sym("i64"), 0n]], [sym("if"), [sym("!="), sym("old_next"), 0n], xaAcrClPushPubForm(sym("w"), sym("old_next"), true)], xaAcrClLenSetForm(sym("w"), sym("w_cl0")), [sym("if"), [sym("or"), [sym("!="), [sym("@l"), sym("w"), 8n], 0n], [sym("!="), sym("w_cl0"), 0n]], [sym("set!"), sym("wake_peer"), 1n], [sym("if"), [sym("and"), [sym("!="), [sym("@gla"), "acr_idle_sleepers"], 0n], [sym("=="), [sym("@gla"), "acr_idle_nappers"], 0n]], [sym("set!"), sym("wake_idle"), 1n]]]], [sym("@unspin"), sym("w")], [sym("set!"), sym("handoff"), 1n]], [sym("progn"), [sym("@s"), sym("act"), 128n, 0n], [sym("let"), [[sym("cdep"), sym("i64"), [sym("if"), [sym("!="), sym("cur_w"), 0n], [sym("+"), [sym("@la"), sym("cur_w"), 152n], sym("cw_cl")], 0n]]], [sym("if"), [sym("and"), [sym("!="), sym("w"), sym("cur_w")], [sym("!="), sym("cur_act"), 0n], [sym("!="), sym("cur_w"), 0n], [sym("=="), sym("timed"), 0n], [sym("<"), sym("cdep"), 64n], [sym("=="), sym("sim_d"), 0n]], [sym("progn"), [sym("@sr"), sym("act"), 8n, [sym("@l"), sym("cur_w"), 72n]], [sym("@s"), sym("w"), 56n, [sym("-"), [sym("@l"), sym("w"), 56n], 1n]], [sym("@unspin"), sym("w")], [sym("set!"), sym("w"), sym("cur_w")], [sym("@spin"), sym("w")], [sym("@s"), sym("w"), 56n, [sym("+"), [sym("@l"), sym("w"), 56n], 1n]]]], [sym("let"), [[sym("nwk"), sym("i64"), [sym("@gla"), "acr_nworkers"]]], [sym("if"), [sym("and"), [sym("=="), sym("w"), sym("cur_w")], [sym("!="), sym("cur_act"), 0n], [sym(">"), sym("nwk"), 1n], [sym("=="), sym("timed"), 0n], [sym(">="), sym("cdep"), 64n]], [sym("let*"), [[sym("cidx"), sym("i64"), [sym("@l"), sym("cur_w"), 72n]], [sym("aid"), sym("i64"), [sym("@l"), sym("act"), 0n]], [sym("nmask"), sym("i64"), [sym("-"), sym("nwk"), 1n]], [sym("r"), sym("i64"), [sym("and"), sym("aid"), sym("nmask")]], [sym("oidx"), sym("i64"), [sym("if"), [sym("=="), [sym("and"), sym("nwk"), sym("nmask")], 0n], [sym("if"), [sym("=="), sym("r"), sym("cidx")], [sym("and"), [sym("+"), sym("r"), 1n], sym("nmask")], sym("r")], [sym("urem"), [sym("+"), [sym("+"), sym("cidx"), 1n], [sym("urem"), sym("aid"), sym("nmask")]], sym("nwk")]]], [sym("ow"), sym("i64"), [sym("+"), sym("warr"), [sym("*"), sym("oidx"), 192n]]]], [sym("@sr"), sym("act"), 8n, sym("oidx")], [sym("@s"), sym("w"), 56n, [sym("-"), [sym("@l"), sym("w"), 56n], 1n]], [sym("@unspin"), sym("w")], [sym("set!"), sym("w"), sym("ow")], [sym("@spin"), sym("w")], [sym("@s"), sym("w"), 56n, [sym("+"), [sym("@l"), sym("w"), 56n], 1n]]]]]], [sym("if"), [sym("and"), [sym("=="), sym("w"), sym("cur_w")], [sym("=="), sym("sim_d"), 0n], [sym("=="), sym("timed"), 0n]], xaAcrClPushPubForm(sym("w"), sym("act"), true), [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")]], [sym("let"), [[sym("w_cl1"), sym("i64"), 0n]], [sym("if"), [sym("=="), sym("w"), sym("cur_w")], xaAcrClLenSetForm(sym("w"), sym("w_cl1"))], [sym("let"), [[sym("ql"), sym("i64"), [sym("+"), [sym("@l"), sym("w"), 152n], sym("w_cl1")]]], [sym("if"), [sym("or"), [sym("<="), sym("ql"), 2n], [sym("=="), [sym("and"), sym("ql"), 255n], 0n], [sym("!="), [sym("@gla"), "acr_idle_sleepers"], 0n], [sym("<="), [sym("@gl"), "acr_live_actors"], 256n]], [sym("set!"), sym("wake_peer"), 1n]]]], [sym("if"), [sym("and"), [sym("!="), sym("w"), sym("cur_w")], [sym("!="), [sym("@la"), sym("w"), 176n], 0n]], [sym("set!"), sym("need_wake"), [sym("call"), "rt_acr_claim_worker_wake_ex", sym("w")]]]]]]]], [sym("if"), [sym("=="), sym("handoff"), 0n], [sym("@unspin"), sym("w")]], [sym("break")]], [sym("progn"), [sym("@unspin"), sym("w")], [sym("set!"), sym("widx"), sym("widx2")]]]]];
}

/** Build lock-free cur_w local wake fast paths (empty-queue runnext handoff OR shallow Chase-Lev push, zero cur_w.lock). */
// local
function xaAcrRtSchedDeliveryLocalFast(): unknown {
  return [sym("if"), [sym("and"), [sym("!="), sym("cur_act"), 0n], [sym("!="), sym("cur_w"), 0n], [sym("=="), sym("widx"), [sym("@l"), sym("cur_w"), 72n]], [sym("=="), [sym("@l"), sym("act"), 144n], 0n], [sym("!="), [sym("@l"), sym("act"), 128n], -2n], [sym("=="), [sym("@gla"), "acr_sim_seed"], 0n]], [sym("let"), [[sym("cl_em1"), sym("i64"), 0n]], xaAcrClOwnerEmptyForm(sym("cur_w"), sym("cl_em1")), [sym("if"), [sym("and"), [sym("=="), [sym("@l"), sym("cur_w"), 80n], 0n], [sym("=="), [sym("@la"), sym("cur_w"), 8n], 0n], [sym("!="), sym("cl_em1"), 0n]], [sym("progn"), [sym("@s"), sym("act"), 16n, 0n], [sym("if"), [sym("!="), sym("can_direct"), 0n], [sym("let"), [[sym("btc"), sym("i64"), [sym("@l"), sym("act"), 32n]]], [sym("if"), [sym("and"), [sym("!="), sym("btc"), 0n], [sym("!="), [sym("@l"), sym("act"), 24n], 0n], [sym("=="), [sym("@l"), sym("act"), 248n], 0n], [sym("=="), [sym("@l"), [sym("+"), sym("btc"), 122960n], 0n], 0n]], [sym("progn"), [sym("@s"), [sym("+"), sym("btc"), 122960n], 0n, [sym("xor"), sym("payload"), 3n]], [sym("@s"), sym("act"), 200n, 0n], [sym("@s"), sym("act"), 168n, 0n]]]]], [sym("@s"), sym("act"), 128n, 0n], [sym("@s"), sym("act"), 56n, 0n], [sym("let"), [[sym("old_rn"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 80n, sym("act")]]], [sym("if"), [sym("!="), sym("old_rn"), 0n], xaAcrClPushPubForm(sym("cur_w"), sym("old_rn"), null)], [sym("let"), [[sym("wake_i"), sym("i64"), [sym("if"), [sym("and"), [sym("=="), [sym("@gla"), "acr_idle_nappers"], 0n], [sym("!="), [sym("@gla"), "acr_idle_sleepers"], 0n]], 1n, 0n]]], [sym("@unspin"), sym("mlk")], [sym("if"), [sym("!="), sym("old_rn"), 0n], [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("cur_w")], [sym("if"), [sym("!="), sym("wake_i"), 0n], [sym("call-void"), "rt_acr_signal_sleeping_peer", sym("cur_w")]]], [sym("ret"), 1n]]]], [sym("let"), [[sym("cw_cl1"), sym("i64"), 0n]], xaAcrClOwnerDepthForm(sym("cur_w"), sym("cw_cl1")), [sym("let"), [[sym("cdep1"), sym("i64"), [sym("+"), [sym("@la"), sym("cur_w"), 152n], sym("cw_cl1")]]], [sym("if"), [sym("or"), [sym("<"), sym("cdep1"), 128n], [sym("<="), [sym("@gla"), "acr_nworkers"], 1n]], [sym("progn"), [sym("@s"), sym("act"), 16n, 0n], [sym("if"), [sym("!="), sym("can_direct"), 0n], [sym("let"), [[sym("btc"), sym("i64"), [sym("@l"), sym("act"), 32n]]], [sym("if"), [sym("and"), [sym("!="), sym("btc"), 0n], [sym("!="), [sym("@l"), sym("act"), 24n], 0n], [sym("=="), [sym("@l"), sym("act"), 248n], 0n], [sym("=="), [sym("@l"), [sym("+"), sym("btc"), 122960n], 0n], 0n]], [sym("progn"), [sym("@s"), [sym("+"), sym("btc"), 122960n], 0n, [sym("xor"), sym("payload"), 3n]], [sym("@s"), sym("act"), 200n, 0n], [sym("@s"), sym("act"), 168n, 0n]]]]], [sym("@s"), sym("act"), 128n, 0n], [sym("@s"), sym("act"), 56n, 0n], xaAcrClPushPubForm(sym("cur_w"), sym("act"), null), [sym("@unspin"), sym("mlk")], [sym("if"), [sym("and"), [sym("!="), [sym("@gla"), "acr_steal_enabled"], 0n], [sym(">"), [sym("@gla"), "acr_nworkers"], 1n]], [sym("progn"), [sym("fence")], [sym("if"), [sym("and"), [sym("=="), [sym("@gla"), "acr_idle_nappers"], 0n], [sym("!="), [sym("@gla"), "acr_idle_sleepers"], 0n]], [sym("call-void"), "rt_acr_signal_sleeping_peer", sym("cur_w")]]]], [sym("ret"), 1n]]]]]]]];
}

/** Assemble the mailbox delivery routine without introducing runtime calls. */
// local
function xaAcrRtSchedDelivery(): unknown {
  return [[sym("routine"), "rt_acr_deliver_msg", [[sym("act"), sym("i64")], [sym("payload"), sym("i64")], [sym("immediate"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("if"), [sym("!="), [sym("@gla"), "acr_glane_any"], 0n], [sym("if"), [sym("and"), [sym("=="), sym("immediate"), 1n], [sym(">="), [sym("@l"), sym("act"), 8n], 0n]], [sym("let"), [[sym("gh0"), sym("i64"), [sym("@la"), sym("act"), 152n]]], [sym("if"), [sym("!="), [sym("and"), sym("gh0"), 1n], 0n], [sym("ret"), 0n]], [sym("if"), [sym("and"), [sym("!="), [sym("and"), sym("gh0"), 2n], 0n], [sym("!="), [sym("@la"), sym("act"), 16n], 4n]], [sym("let"), [[sym("gr"), sym("i64"), [sym("call"), "rt_acr_glane_push", sym("act"), sym("payload")]]], [sym("if"), [sym(">"), sym("gr"), 0n], [sym("ret"), 1n]], [sym("if"), [sym("=="), sym("gr"), -3n], [sym("ret"), 0n]]]]]]], [sym("let"), [[sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64n]], [sym("notify"), sym("i64"), 0n], [sym("can_direct"), sym("i64"), 0n]], [sym("if"), [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0n, 1n], 0n], [sym("progn"), [sym("if"), [sym("and"), [sym("!="), [sym("@gla"), "acr_glane_any"], 0n], [sym("=="), sym("immediate"), 1n], [sym(">="), [sym("@l"), sym("act"), 8n], 0n], [sym("!="), [sym("and"), [sym("@la"), sym("act"), 152n], 2n], 0n]], [sym("let"), [[sym("gr"), sym("i64"), [sym("call"), "rt_acr_glane_push", sym("act"), sym("payload")]]], [sym("if"), [sym(">"), sym("gr"), 0n], [sym("ret"), 1n]], [sym("if"), [sym("=="), sym("gr"), -3n], [sym("ret"), 0n]]]], [sym("call-void"), "rt_spin_lock", sym("mlk")], [sym("impl"), [sym("acr-lib"), [sym("progn")]], [sym("portable"), [sym("if"), [sym("and"), [sym("=="), sym("immediate"), 1n], [sym("!="), [sym("@l"), sym("act"), 88n], 0n], [sym(">="), [sym("@l"), sym("act"), 8n], 0n], [sym("!="), [sym("@la"), sym("act"), 16n], 4n], [sym("=="), [sym("@l"), sym("act"), 152n], 0n], [sym(">="), [sym("@gl"), "acr_live_actors"], 256n], [sym(">="), [sym("@gla"), "acr_max_mbox"], 65536n], [sym("=="), [sym("@gla"), "acr_sim_seed"], 0n]], [sym("progn"), [sym("@gsr"), "acr_glane_any", 1n], [sym("@sr"), sym("act"), 152n, 2n]]]]]]], [sym("if"), [sym("=="), [sym("@l"), sym("act"), 88n], 0n], [sym("progn"), [sym("@unspin"), sym("mlk")], [sym("ret"), 0n]]], [sym("if"), [sym("<"), [sym("@l"), sym("act"), 8n], 0n], [sym("progn"), [sym("if"), [sym("or"), [sym("!="), [sym("@gla"), "acr_mlane_head"], 0n], [sym("!="), [sym("@gl"), "acr_mlane_ovf"], 0n]], [sym("if"), [sym("<"), [sym("call"), "rt_acr_mlane_spill_locked", sym("act")], 0n], [sym("progn"), [sym("@unspin"), sym("mlk")], [sym("ret"), -2n]]]], xaAcrRtSchedDeliveryMailbox(), [sym("if"), [sym("!="), sym("notify"), 0n], [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("act")], 152n, 1n]], [sym("call-void"), "rt_spin_unlock", sym("mlk")], [sym("if"), [sym("and"), [sym("!="), sym("notify"), 0n], [sym("!="), [sym("@la"), sym("act"), 120n], 0n]], [sym("sys-void"), sym("futex"), [sym("+"), sym("act"), 152n], 129n, 1n, 0n, 0n, 0n]], [sym("ret"), 1n]]], [sym("if"), [sym("!="), [sym("@gla"), "acr_glane_any"], 0n], [sym("let"), [[sym("gh"), sym("i64"), [sym("@la"), sym("act"), 152n]]], [sym("if"), [sym("and"), [sym("!="), [sym("shr"), sym("gh"), 48n], 0n], [sym("=="), [sym("and"), sym("gh"), 1n], 0n]], [sym("if"), [sym("<"), [sym("call"), "rt_acr_glane_spill_locked", sym("act")], 0n], [sym("progn"), [sym("@unspin"), sym("mlk")], [sym("ret"), -2n]]]]]], xaAcrRtSchedDeliveryMailbox(), [sym("if"), [sym("!="), [sym("@la"), sym("act"), 16n], 4n], [sym("progn"), [sym("impl"), [sym("acr-lib"), [sym("progn")]], [sym("portable"), [sym("if"), [sym("and"), [sym("=="), sym("immediate"), 1n], [sym(">="), [sym("@l"), sym("act"), 168n], 128n], [sym("=="), [sym("@l"), sym("act"), 152n], 0n], [sym(">="), [sym("@gla"), "acr_max_mbox"], 65536n], [sym("=="), [sym("@gla"), "acr_sim_seed"], 0n]], [sym("progn"), [sym("@gsr"), "acr_glane_any", 1n], [sym("@sr"), sym("act"), 152n, 2n]]]]], [sym("@unspin"), sym("mlk")], [sym("ret"), 1n]]], [sym("let*"), [[sym("widx"), sym("i64"), [sym("@la"), sym("act"), 8n]], [sym("warr"), sym("i64"), [sym("@gla"), "acr_workers_ptr"]], [sym("cur_tc"), sym("i64"), [sym("tc-load"), sym("base")]], [sym("cur_act"), sym("i64"), [sym("@l"), [sym("+"), sym("cur_tc"), 122888n], 0n]], [sym("cur_w"), sym("i64"), [sym("@l"), [sym("+"), sym("cur_tc"), 122896n], 0n]], [sym("w"), sym("i64"), 0n], [sym("need_wake"), sym("i64"), 0n], [sym("wake_peer"), sym("i64"), 0n], [sym("wake_idle"), sym("i64"), 0n], [sym("handoff"), sym("i64"), 0n]], xaAcrRtSchedDeliveryLocalFast(), [sym("if"), [sym("and"), [sym("=="), [sym("@la"), sym("act"), 128n], 0n], [sym("=="), [sym("@la"), sym("act"), 144n], 0n], [sym("=="), [sym("@la"), sym("act"), 16n], 4n], [sym("or"), [sym("=="), sym("cur_w"), 0n], [sym("!="), sym("widx"), [sym("@l"), sym("cur_w"), 72n]], [sym("!="), sym("cur_act"), 0n]], [sym("=="), [sym("@gla"), "acr_sim_seed"], 0n]], [sym("if"), [sym("!="), [sym("call"), "rt_acr_deliver_remote_lf", sym("act"), sym("mlk"), [sym("+"), sym("warr"), [sym("*"), sym("widx"), 192n]], sym("cur_w"), sym("cur_act"), sym("can_direct"), sym("payload"), [sym("if"), [sym("and"), [sym("!="), sym("cur_w"), 0n], [sym("=="), sym("widx"), [sym("@l"), sym("cur_w"), 72n]]], 1n, 0n]], 0n], [sym("ret"), 1n]]], xaAcrRtSchedDeliveryWakeLoop(), [sym("@unspin"), sym("mlk")], [sym("if"), [sym("!="), sym("need_wake"), 0n], [sym("call-void"), "rt_acr_signal_worker", sym("w"), sym("need_wake")]], [sym("if"), [sym("and"), [sym("!="), sym("wake_peer"), 0n], [sym("=="), sym("need_wake"), 0n]], [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]], [sym("if"), [sym("!="), sym("wake_idle"), 0n], [sym("call-void"), "rt_acr_signal_sleeping_peer", sym("w")]], [sym("ret"), 1n]]]]];
}

/** Emit receiver handoff and local monitor delivery routines. */
// local
function xaAcrRtSchedHandoff(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_finish_handoff",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("@l"), [sym("+"), [sym("tc-load"), sym("base")], 122896n], 0n]]],
        [
          sym("if"),
          [sym("!="), sym("w"), 0n],
          [
            sym("let"),
            [[sym("prev"), sym("i64"), [sym("@l"), sym("w"), 96n]]],
            [
              sym("if"),
              [sym("!="), sym("prev"), 0n],
              [sym("progn"), [sym("@s"), sym("w"), 96n, 0n], [sym("@sr"), sym("prev"), 64n, 0n]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_try_recv_handoff",
      [[sym("act"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [sym("w"), sym("i64"), [sym("@l"), [sym("+"), sym("tc"), 122896n], 0n]],
          [sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("w"), 0n],
          [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("mlk")], [sym("ret"), 0n]]
        ],
        [
          sym("let"),
          [[sym("streak"), sym("i64"), [sym("@l"), sym("w"), 120n]]],
          [
            sym("if"),
            [
              sym("or"),
              [sym(">="), sym("streak"), 64n],
              [sym("=="), [sym("@la"), sym("w"), 80n], 0n],
              [sym("=="), [sym("@la"), sym("act"), 192n], 2n],
              [sym("!="), [sym("shr"), [sym("@la"), sym("act"), 152n], 48n], 0n],
              [sym(">"), [sym("@gl"), "acr_tc_attached"], [sym("@gl"), "acr_tc_eff_cap"]]
            ],
            [sym("progn"), [sym("@unspin"), sym("mlk")], [sym("ret"), 0n]]
          ],
          [
            sym("let"),
            [[sym("next"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 80n, 0n]]],
            [
              sym("if"),
              [sym("=="), sym("next"), 0n],
              [sym("progn"), [sym("@unspin"), sym("mlk")], [sym("ret"), 0n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), [sym("@l"), sym("next"), 24n], 0n],
                [sym("=="), [sym("@l"), sym("next"), 32n], 0n]
              ],
              [
                sym("progn"),
                [sym("@sr"), sym("w"), 80n, sym("next")],
                [sym("@unspin"), sym("mlk")],
                [sym("ret"), 0n]
              ]
            ],
            [
              sym("if"),
              [sym("=="), [sym("@la"), sym("act"), 152n], 0n],
              [sym("@sr"), sym("act"), 16n, 4n],
              [
                sym("progn"),
                [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("act")], 16n, 4n],
                [
                  sym("if"),
                  [sym("!="), [sym("shr"), [sym("@la"), sym("act"), 152n], 48n], 0n],
                  [
                    sym("progn"),
                    [sym("@s"), sym("act"), 16n, 1n],
                    [sym("@sr"), sym("w"), 80n, sym("next")],
                    [sym("@unspin"), sym("mlk")],
                    [sym("ret"), 0n]
                  ]
                ]
              ]
            ],
            [
              sym("let"),
              [[sym("ntc"), sym("i64"), [sym("@l"), sym("next"), 32n]]],
              [sym("@s"), [sym("+"), sym("ntc"), 122896n], 0n, sym("w")],
              [sym("@s"), sym("act"), 120n, [sym("+"), [sym("@l"), sym("act"), 120n], 1n]],
              [sym("@s"), sym("act"), 128n, 0n],
              [sym("@s"), sym("next"), 16n, 1n],
              [sym("@s"), [sym("+"), sym("ntc"), 122912n], 0n, 0n],
              [sym("@s"), [sym("+"), sym("ntc"), 122928n], 0n, 0n],
              [
                sym("if"),
                [sym("=="), [sym("@la"), sym("next"), 192n], 2n],
                [sym("@s"), [sym("+"), sym("ntc"), 122880n], 0n, 0n]
              ],
              [sym("@s"), sym("w"), 88n, sym("next")],
              [sym("@s"), sym("w"), 96n, sym("act")],
              [sym("@sr"), sym("w"), 120n, [sym("+"), sym("streak"), 1n]],
              [
                sym("call-void"),
                "rt_acr_ctx_switch",
                [sym("+"), sym("act"), 24n],
                [sym("@l"), sym("next"), 24n],
                sym("ntc")
              ],
              [
                sym("let"),
                [[sym("w2"), sym("i64"), [sym("@l"), [sym("+"), [sym("tc-load"), sym("base")], 122896n], 0n]]],
                [
                  sym("if"),
                  [sym("!="), sym("w2"), 0n],
                  [
                    sym("let"),
                    [[sym("prev"), sym("i64"), [sym("@l"), sym("w2"), 96n]]],
                    [
                      sym("if"),
                      [sym("!="), sym("prev"), 0n],
                      [sym("progn"), [sym("@s"), sym("w2"), 96n, 0n], [sym("@sr"), sym("prev"), 64n, 0n]]
                    ]
                  ]
                ]
              ],
              [sym("ret"), 1n]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_decode_local_down",
      [[sym("word"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("lid"), sym("i64"), [sym("shr"), sym("word"), 4n]],
          [sym("err_bit"), sym("i64"), [sym("and"), [sym("shr"), sym("word"), 3n], 1n]],
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 16n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("p"), 0n],
          [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [null]]]
        ],
        [sym("@s"), sym("p"), 0n, 4168n],
        [sym("@s"), sym("p"), 8n, sym("lid")],
        [
          sym("let"),
          [
            [sym("pid_val"), sym("val"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]],
            [sym("dn_w"), sym("i64"), [sym("@gla"), "acr_sym_down"]],
            [
              sym("rsn_addr"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("err_bit"), 0n],
                [sym("sym-addr"), "acr_sym_normal"],
                [sym("sym-addr"), "acr_sym_error"]
              ]
            ],
            [sym("rsn_w"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym("=="), sym("dn_w"), 0n],
            [
              sym("progn"),
              [
                sym("set!"),
                sym("dn_w"),
                [sym("val->i64"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_down"]]]
              ],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("dn_w"), 7n], 3n],
                [sym("@gsr"), "acr_sym_down", sym("dn_w")]
              ]
            ]
          ],
          [sym("set!"), sym("rsn_w"), [sym("@la"), sym("rsn_addr"), 0n]],
          [
            sym("if"),
            [sym("=="), sym("rsn_w"), 0n],
            [
              sym("progn"),
              [
                sym("set!"),
                sym("rsn_w"),
                [
                  sym("val->i64"),
                  [
                    sym("call"),
                    "rt_b_string_to_symbol",
                    [
                      sym("if"),
                      [sym("=="), sym("err_bit"), 0n],
                      [sym("data"), "acr_d_sym_normal"],
                      [sym("data"), "acr_d_sym_error"]
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("rsn_w"), 7n], 3n],
                [sym("@sr"), sym("rsn_addr"), 0n, sym("rsn_w")]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("tail1"), sym("val"), [sym("call"), "rt_b_cons", [sym("i64->val"), sym("rsn_w")], [null]]],
              [sym("tail2"), sym("val"), [sym("call"), "rt_b_cons", sym("pid_val"), sym("tail1")]]
            ],
            [sym("ret"), [sym("call"), "rt_b_cons", [sym("i64->val"), sym("dn_w")], sym("tail2")]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_deliver_local_down",
      [
        [sym("w"), sym("i64")],
        [sym("wid"), sym("i64")],
        [sym("raw_pid"), sym("i64")],
        [sym("is_err"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("cached"), sym("i64"), [sym("@l"), sym("w"), 104n]],
          [
            sym("borrowed"),
            sym("b1"),
            [
              sym("and"),
              [sym("!="), sym("cached"), 0n],
              [sym("=="), [sym("@l"), sym("w"), 112n], sym("wid")],
              [sym("!="), [sym("@la"), sym("cached"), 88n], 0n]
            ]
          ],
          [
            sym("wact"),
            sym("i64"),
            [sym("if"), sym("borrowed"), sym("cached"), [sym("call"), "rt_acr_tbl_lookup", sym("wid")]]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("wact"), 0n],
          [
            sym("progn"),
            [
              sym("if"),
              [sym("!="), [sym("@la"), sym("wact"), 88n], 0n],
              [
                sym("if"),
                [sym("=="), [sym("shr"), sym("raw_pid"), 32n], 0n],
                [
                  sym("let"),
                  [
                    [
                      sym("packed"),
                      sym("i64"),
                      [
                        sym("or"),
                        [sym("shl"), sym("raw_pid"), 4n],
                        [sym("or"), [sym("if"), [sym("=="), sym("is_err"), 0n], 0n, 8n], 2n]
                      ]
                    ]
                  ],
                  [sym("call"), "rt_acr_deliver_msg", sym("wact"), sym("packed"), 1n]
                ],
                [
                  sym("let"),
                  [[sym("enc"), sym("i64"), [sym("call"), "rt_acr_msg_alloc"]]],
                  [
                    sym("if"),
                    [sym("!="), sym("enc"), 0n],
                    [
                      sym("let"),
                      [
                        [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("enc"), 24n]]],
                        [
                          sym("msg"),
                          sym("i64"),
                          [
                            sym("val->i64"),
                            [
                              sym("if"),
                              [sym("=="), sym("is_err"), 0n],
                              [sym("data"), "acr_d_down_normal"],
                              [sym("data"), "acr_d_down_error"]
                            ]
                          ]
                        ]
                      ],
                      [sym("memcpy"), sym("p"), [sym("i64->ptr"), sym("msg")], 32n],
                      [sym("store"), sym("i64"), sym("p"), 12n, sym("raw_pid")],
                      [
                        sym("if"),
                        [sym("=="), sym("is_err"), 0n],
                        [sym("store"), sym("i8"), sym("p"), 32n, [sym("trunc"), sym("i8"), 0n]]
                      ],
                      [sym("@s"), sym("enc"), 16n, [sym("if"), [sym("=="), sym("is_err"), 0n], 33n, 32n]],
                      [
                        sym("if"),
                        [sym("<="), [sym("call"), "rt_acr_deliver_msg", sym("wact"), sym("enc"), 0n], 0n],
                        [sym("call-void"), "rt_acr_msg_free", sym("enc")]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [sym("if"), [sym("not"), sym("borrowed")], [sym("call-void"), "rt_acr_desc_release", sym("wact")]]
          ]
        ]
      ]
    ]
  ];
}

/** Emit off-stack actor cleanup and descriptor retirement. */
// local
function xaAcrRtSchedReap(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_reap_actor",
      [[sym("w"), sym("i64")], [sym("act"), sym("i64")], [sym("is_err"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("sb"), sym("i64"), [sym("@l"), sym("act"), 40n]],
          [sym("ssz"), sym("i64"), [sym("@l"), sym("act"), 48n]],
          [sym("atc"), sym("i64"), [sym("@l"), sym("act"), 32n]],
          [
            sym("saved_ns"),
            sym("i64"),
            [sym("if"), [sym("!="), sym("atc"), 0n], [sym("@l"), [sym("+"), sym("atc"), 122968n], 0n], 0n]
          ],
          [
            sym("saved_rb"),
            sym("i64"),
            [sym("if"), [sym("!="), sym("atc"), 0n], [sym("@l"), [sym("+"), sym("atc"), 122976n], 0n], 0n]
          ],
          [sym("pcap"), sym("i64"), [sym("@gla"), "acr_pool_cap"]],
          [sym("cur_stk_sz"), sym("i64"), [sym("@gla"), "acr_stack_bytes"]],
          [sym("pooled"), sym("i64"), 0n],
          [sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64n]],
          [sym("mons"), sym("i64"), 0n],
          [sym("imon"), sym("i64"), 0n],
          [sym("mhead"), sym("i64"), 0n],
          [sym("ghead"), sym("i64"), 0n],
          [sym("amsg"), sym("i64"), 0n]
        ],
        [sym("@s"), sym("act"), 24n, 0n],
        [
          sym("let"),
          [[sym("pblk"), sym("i64"), [sym("@l"), sym("act"), 248n]]],
          [
            sym("if"),
            [sym("!="), sym("pblk"), 0n],
            [
              sym("progn"),
              [sym("@s"), sym("act"), 248n, 0n],
              [sym("call-void"), "rt_acr_cblk_free", sym("pblk")]
            ]
          ]
        ],
        [sym("@spin"), sym("mlk")],
        [sym("@s"), sym("act"), 32n, 0n],
        [sym("@sr"), sym("act"), 88n, 0n],
        [
          sym("if"),
          [sym("!="), [sym("@l"), sym("act"), 152n], 0n],
          [
            sym("set!"),
            sym("ghead"),
            [sym("and"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("act")], 152n, 1n], 281474976710652n]
          ]
        ],
        [sym("set!"), sym("mons"), [sym("@l"), sym("act"), 96n]],
        [sym("@s"), sym("act"), 96n, 0n],
        [sym("set!"), sym("imon"), [sym("@l"), sym("act"), 240n]],
        [sym("@s"), sym("act"), 240n, 0n],
        [sym("set!"), sym("mhead"), [sym("@l"), sym("act"), 72n]],
        [sym("@s"), sym("act"), 72n, 0n],
        [sym("@s"), sym("act"), 80n, 0n],
        [sym("@s"), sym("act"), 168n, 0n],
        [sym("@s"), sym("act"), 200n, 0n],
        [sym("set!"), sym("amsg"), [sym("@l"), sym("act"), 112n]],
        [sym("@s"), sym("act"), 112n, 0n],
        [sym("store"), sym("val"), [sym("i64->ptr"), sym("act")], 104n, [null]],
        [sym("@unspin"), sym("mlk")],
        [sym("@s"), sym("act"), 40n, 0n],
        [sym("@s"), sym("act"), 48n, 0n],
        [
          sym("if"),
          [sym("!="), sym("atc"), 0n],
          [
            sym("let"),
            [
              [sym("sc_act"), sym("i64"), [sym("@l"), [sym("+"), sym("atc"), 122944n], 0n]],
              [sym("sc_lid"), sym("i64"), [sym("@l"), [sym("+"), sym("atc"), 122952n], 0n]]
            ],
            [
              sym("if"),
              [sym("!="), sym("sc_act"), 0n],
              [
                sym("progn"),
                [sym("@s"), [sym("+"), sym("atc"), 122944n], 0n, 0n],
                [sym("@s"), [sym("+"), sym("atc"), 122952n], 0n, 0n],
                [
                  sym("let"),
                  [[sym("old_wc"), sym("i64"), [sym("@l"), sym("w"), 104n]]],
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("=="), sym("sc_act"), sym("act")],
                      [sym("=="), sym("old_wc"), sym("sc_act")],
                      [sym("=="), [sym("@la"), sym("sc_act"), 88n], 0n]
                    ],
                    [sym("call-void"), "rt_acr_desc_release", sym("sc_act")],
                    [
                      sym("progn"),
                      [sym("@s"), sym("w"), 104n, sym("sc_act")],
                      [sym("@s"), sym("w"), 112n, sym("sc_lid")],
                      [
                        sym("if"),
                        [sym("!="), sym("old_wc"), 0n],
                        [sym("call-void"), "rt_acr_desc_release", sym("old_wc")]
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ]
        ],
        [sym("if"), [sym("!="), sym("atc"), 0n], [sym("call-void"), "rt_acr_tc_ffi_release", sym("atc")]],
        [
          sym("if"),
          [sym("!="), sym("atc"), 0n],
          [
            sym("let*"),
            [
              [sym("slab_r"), sym("i64"), [sym("@gla"), "acr_slab_enabled"]],
              [
                sym("cns"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("=="), sym("slab_r"), 0n],
                  [sym("+"), sym("atc"), 123008n],
                  [sym("+"), [sym("+"), sym("sb"), sym("ssz")], 3456n]
                ]
              ],
              [sym("bnsz"), sym("i64"), [sym("@gla"), "acr_nursery_bytes"]]
            ],
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("saved_ns"), 0n], [sym("!="), sym("saved_ns"), sym("cns")]],
              [
                sym("progn"),
                [sym("call-void"), "rt_acr_nur_free", sym("saved_ns"), sym("bnsz")],
                [sym("set!"), sym("saved_ns"), 0n]
              ]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("saved_rb"), 0n],
                [sym("!="), sym("saved_rb"), [sym("+"), sym("cns"), sym("bnsz")]]
              ],
              [
                sym("progn"),
                [sym("sys-void"), sym("munmap"), sym("saved_rb"), 4096n],
                [sym("set!"), sym("saved_rb"), 0n]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym(">"), sym("pcap"), 0n],
            [sym("!="), sym("sb"), 0n],
            [sym("!="), sym("atc"), 0n],
            [sym("=="), sym("ssz"), sym("cur_stk_sz")],
            [sym(">"), sym("ssz"), 4096n],
            [sym("=="), [sym("@gla"), "acr_slab_enabled"], 0n],
            [sym("<"), [sym("@la"), sym("w"), 136n], sym("pcap")]
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_acr_scrub_tc", sym("atc")],
            [sym("call-void"), "rt_spin_lock", sym("w")],
            [
              sym("let"),
              [[sym("pcnt"), sym("i64"), [sym("@l"), sym("w"), 136n]]],
              [
                sym("if"),
                [sym("<"), sym("pcnt"), sym("pcap")],
                [
                  sym("let"),
                  [[sym("phead"), sym("i64"), [sym("@l"), sym("w"), 128n]]],
                  [sym("@s"), [sym("+"), sym("atc"), 122944n], 0n, sym("phead")],
                  [sym("@s"), [sym("+"), sym("atc"), 122952n], 0n, sym("sb")],
                  [sym("@s"), [sym("+"), sym("atc"), 122960n], 0n, sym("ssz")],
                  [sym("@s"), [sym("+"), sym("atc"), 122968n], 0n, sym("saved_ns")],
                  [sym("@s"), [sym("+"), sym("atc"), 122976n], 0n, sym("saved_rb")],
                  [sym("@s"), sym("w"), 128n, sym("atc")],
                  [sym("@s"), sym("w"), 136n, [sym("+"), sym("pcnt"), 1n]],
                  [sym("set!"), sym("pooled"), 1n]
                ]
              ]
            ],
            [sym("call-void"), "rt_spin_unlock", sym("w")]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym("!="), [sym("@gla"), "acr_slab_enabled"], 0n], [sym("!="), sym("atc"), 0n]],
          [
            sym("if"),
            [sym("!="), sym("atc"), [sym("@l"), [sym("@l"), sym("w"), 48n], 124104n]],
            [sym("call-void"), "rt_acr_tc_put", sym("atc")]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("pooled"), 0n],
          [
            sym("call-void"),
            "rt_acr_free_actor_region",
            sym("sb"),
            sym("atc"),
            sym("saved_ns"),
            sym("saved_rb"),
            sym("ssz")
          ]
        ],
        [sym("call-void"), "rt_acr_tbl_unlink", sym("act")],
        [
          sym("let*"),
          [
            [sym("stc_r"), sym("i64"), [sym("@l"), sym("w"), 48n]],
            [sym("ldp"), sym("i64"), [sym("+"), sym("stc_r"), 127576n]]
          ],
          [sym("@s"), sym("ldp"), 0n, [sym("-"), [sym("@l"), sym("ldp"), 0n], 1n]],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), [sym("@l"), [sym("+"), sym("stc_r"), 127592n], 0n], 0n],
              [sym("<="), [sym("@gl"), "acr_live_actors"], 256n],
              [sym("=="), [sym("@gl"), "acr_tc_eff_cap"], [sym("@gl"), "acr_tc_cache"]]
            ],
            [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0n, -1n],
            [sym("call-void"), "rt_acr_live_put", sym("stc_r"), 0n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("ghead"), 0n],
          [sym("call-void"), "rt_acr_mlane_free_list", sym("ghead")]
        ],
        [sym("if"), [sym("u>"), sym("amsg"), 15n], [sym("call-void"), "rt_acr_sarg_free", sym("amsg")]],
        [
          sym("let"),
          [[sym("cur"), sym("i64"), sym("mhead")]],
          [
            sym("while"),
            [sym("!="), sym("cur"), 0n],
            [
              sym("let"),
              [[sym("nxt"), sym("i64"), [sym("@l"), sym("cur"), 0n]]],
              [
                sym("if"),
                [sym("!="), [sym("and"), [sym("@l"), sym("cur"), 16n], [sym("shl"), 1n, 57n]], 0n],
                [sym("call-void"), "rt_acr_mv_drop", sym("cur")],
                [sym("call-void"), "rt_acr_msg_free", sym("cur")]
              ],
              [sym("set!"), sym("cur"), sym("nxt")]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("@la"), sym("act"), 176n], 0n],
          [sym("call-void"), "rt_acr_propagate_links", sym("act"), sym("is_err")]
        ],
        [
          sym("impl"),
          [sym("acr-no-node"), [sym("progn")]],
          [
            sym("portable"),
            [
              sym("let"),
              [[sym("lid_r"), sym("i64"), [sym("and"), [sym("@l"), sym("act"), 0n], 4294967295n]]],
              [
                sym("if"),
                [sym("!="), [sym("@gla"), "acr_rwatch_cnt"], 0n],
                [sym("call-void"), "rt_acr_rwatch_on_exit", sym("lid_r"), sym("is_err")]
              ],
              [
                sym("if"),
                [sym("!="), [sym("@gla"), "acr_rmon_head"], 0n],
                [sym("call-void"), "rt_acr_rmon_purge_watcher", sym("lid_r")]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("!="), sym("imon"), 0n], [sym("!="), sym("mons"), 0n]],
          [
            sym("let*"),
            [
              [sym("nid"), sym("i64"), [sym("@gla"), "rt_node_id"]],
              [sym("lid"), sym("i64"), [sym("and"), [sym("@l"), sym("act"), 0n], 4294967295n]],
              [sym("raw_pid"), sym("i64"), [sym("or"), [sym("shl"), sym("nid"), 32n], sym("lid")]]
            ],
            [
              sym("if"),
              [sym("!="), sym("imon"), 0n],
              [
                sym("call-void"),
                "rt_acr_deliver_local_down",
                sym("w"),
                sym("imon"),
                sym("raw_pid"),
                sym("is_err")
              ]
            ],
            [
              sym("let"),
              [[sym("mc"), sym("i64"), sym("mons")]],
              [
                sym("while"),
                [sym("!="), sym("mc"), 0n],
                [
                  sym("let"),
                  [
                    [sym("wid"), sym("i64"), [sym("@l"), sym("mc"), 0n]],
                    [sym("nxt"), sym("i64"), [sym("@l"), sym("mc"), 8n]]
                  ],
                  [sym("call-void"), "rt_w2p_mon_free", sym("mc")],
                  [sym("call-void"), "rt_acr_deliver_local_down", sym("w"), sym("wid"), sym("raw_pid"), sym("is_err")],
                  [sym("set!"), sym("mc"), sym("nxt")]
                ]
              ]
            ]
          ]
        ],
        [sym("call-void"), "rt_acr_desc_release", sym("act")]
      ]
    ]
  ];
}

/** Emit the allocation failure path for an actor without a slab slot. */
// local
function xaAcrRtSchedSlotOom(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_slot_oom",
      [[sym("w"), sym("i64")], [sym("act"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tc"), sym("i64"), [sym("@l"), sym("act"), 32n]]],
        [
          sym("if"),
          [sym("!="), sym("tc"), 0n],
          [
            sym("let"),
            [
              [sym("os"), sym("i64"), [sym("@l"), sym("tc"), 40n]],
              [sym("oe"), sym("i64"), [sym("@l"), sym("tc"), 48n]],
              [sym("ob"), sym("i64"), [sym("@l"), sym("tc"), 56n]]
            ],
            [sym("call-void"), "rt_w2p_sbin_release_all_tc", sym("tc"), 1n],
            [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 0n],
            [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")],
            [sym("call-void"), "rt_w1s_fut_weak_unmap_tab", sym("tc")],
            [
              sym("let"),
              [[sym("os_split"), sym("i64"), [sym("@l"), [sym("+"), sym("tc"), 184n], 0n]]],
              [sym("if"), [sym("!="), sym("os_split"), 0n], [sym("@s"), [sym("+"), sym("tc"), 184n], 0n, 0n]],
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("os"), 0n], [sym("u>"), sym("oe"), sym("os")]],
                [
                  sym("if"),
                  [sym("!="), sym("os_split"), 0n],
                  [sym("sys-void"), sym("munmap"), sym("os"), [sym("-"), sym("oe"), sym("os")]],
                  [
                    sym("call-void"),
                    "rt_acr_old_free",
                    sym("os"),
                    [sym("-"), sym("oe"), sym("os")],
                    [
                      sym("if"),
                      [sym("u>="), sym("ob"), sym("os")],
                      [sym("-"), sym("ob"), sym("os")],
                      [sym("-"), sym("oe"), sym("os")]
                    ]
                  ]
                ]
              ]
            ],
            [sym("@s"), sym("tc"), 40n, 0n],
            [sym("@s"), sym("tc"), 48n, 0n],
            [sym("@s"), sym("tc"), 56n, 0n]
          ]
        ],
        [sym("call-void"), "rt_acr_reap_actor", sym("w"), sym("act"), 1n]
      ]
    ]
  ];
}

/** Build the locked timer-scan, seeded-simulator, and fallback actor selection branch. */
// local
function xaAcrRtSchedWorkerSelectLocked(): unknown {
  return [sym("let"), [[sym("preempt_hog"), sym("i64"), [sym("if"), [sym("=="), sym("w_locked"), 2n], 1n, 0n]]], [sym("if"), [sym("=="), sym("w_locked"), 0n], [sym("@spin"), sym("w")], [sym("set!"), sym("w_locked"), 0n]], xaAcrClFlushLoadLockedForm(sym("w"), sym("tc")), [sym("let"), [[sym("th"), sym("i64"), [sym("@l"), sym("w"), 24n]], [sym("now"), sym("i64"), 0n], [sym("cl_em"), sym("i64"), 0n]], xaAcrClOwnerEmptyForm(sym("w"), sym("cl_em")), [sym("if"), [sym("!="), [sym("@l"), [sym("+"), sym("tc"), 126472n], 0n], 0n], [sym("let"), [[sym("all_p"), sym("i64"), [sym("if"), [sym("or"), [sym("=="), [sym("and"), sym("tk"), 15n], 0n], [sym("and"), [sym("=="), [sym("@l"), sym("w"), 80n], 0n], [sym("=="), [sym("@l"), sym("w"), 8n], 0n], [sym("!="), sym("cl_em"), 0n], [sym("=="), [sym("@la"), [sym("+"), sym("tc"), 130304n], 0n], 0n]]], 1n, 0n]]], [sym("if"), [sym("or"), [sym("!="), sym("all_p"), 0n], [sym(">="), [sym("-"), sym("tk"), [sym("@l"), [sym("+"), sym("tc"), 126480n], 0n]], 2n]], [sym("let-mv"), [[sym("rq"), sym("i64")], [sym("anow"), sym("i64")]], [sym("call"), "rt_acr_arm_pending_locked", sym("w"), sym("tc"), sym("tk"), sym("all_p")], [sym("if"), [sym("!="), sym("rq"), 0n], [sym("set!"), sym("pushed_timer"), 1n]], [sym("set!"), sym("now"), sym("anow")], [sym("set!"), sym("th"), [sym("@l"), sym("w"), 24n]]]]]], [sym("if"), [sym("and"), [sym("!="), sym("th"), 0n], [sym("!="), [sym("@l"), sym("th"), 0n], 0n], [sym("or"), [sym("=="), [sym("and"), sym("tk"), 15n], 0n], [sym("and"), [sym("=="), [sym("@l"), sym("w"), 80n], 0n], [sym("=="), [sym("@l"), sym("w"), 8n], 0n], [sym("!="), sym("cl_em"), 0n], [sym("=="), [sym("@la"), [sym("+"), sym("tc"), 130304n], 0n], 0n]]]], [sym("let"), [[sym("fired"), sym("i64"), 0n]], [sym("if"), [sym("=="), sym("now"), 0n], [sym("set!"), sym("now"), [sym("call"), "rt_acr_clock_now", sym("tc")]]], [sym("while"), [sym("and"), [sym("!="), sym("th"), 0n], [sym("!="), [sym("@l"), sym("th"), 0n], 0n], [sym("<"), sym("fired"), 1024n], [sym("or"), [sym("<"), sym("now"), 0n], [sym(">="), sym("now"), [sym("@l"), sym("th"), 16n]]]], [sym("let"), [[sym("cur"), sym("i64"), [sym("@l"), sym("th"), 24n]], [sym("dl"), sym("i64"), [sym("@l"), sym("th"), 16n]]], [sym("call-void"), "rt_acr_theap_delete", sym("th"), 0n], [sym("@s"), sym("cur"), 136n, 0n], [sym("@s"), sym("cur"), 144n, 0n], [sym("if"), [sym("and"), [sym("=="), [sym("@l"), sym("cur"), 16n], 4n], [sym("=="), [sym("@l"), sym("cur"), 128n], sym("dl")]], [sym("let-mv"), [[sym("_old_tm"), sym("i64")], [sym("tm_ok"), sym("b1")]], [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n, 4n, 0n], [sym("if"), sym("tm_ok"), [sym("progn"), [sym("@s"), sym("cur"), 128n, -1n], [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("cur")], [sym("set!"), sym("pushed_timer"), 1n]]]]], [sym("call-void"), "rt_acr_desc_release", sym("cur")], [sym("set!"), sym("fired"), [sym("+"), sym("fired"), 1n]]]], [sym("if"), [sym("and"), [sym("!="), sym("th"), 0n], [sym("!="), [sym("@l"), sym("th"), 0n], 0n]], [sym("set!"), sym("min_dl"), [sym("@l"), sym("th"), 16n]]]]]], [sym("let"), [[sym("unlocked"), sym("i64"), 0n]], [sym("if"), [sym("!="), sym("sim"), 0n], [sym("if"), [sym("!="), [sym("@gla"), "acr_sim_started"], 0n], [sym("set!"), sym("act"), [sym("call"), "rt_acr_pop_ready", sym("w")]]], [sym("progn"), [sym("if"), [sym("and"), [sym("!="), sym("preempt_hog"), 0n], [sym("=="), [sym("@l"), sym("w"), 8n], [sym("@l"), sym("w"), 16n]]], [sym("progn"), xaAcrClPopTopForm(sym("w"), sym("act")), [sym("if"), [sym("!="), sym("act"), 0n], [sym("@s"), sym("act"), 16n, 1n]]]], [sym("if"), [sym("and"), [sym("=="), sym("act"), 0n], [sym("=="), sym("pushed_timer"), 0n], [sym("or"), [sym(">="), sym("streak"), 64n], [sym("=="), [sym("and"), sym("tk"), 127n], 64n]], [sym("!="), [sym("@la"), [sym("+"), sym("tc"), 130304n], 0n], 0n]], [sym("progn"), [sym("@unspin"), sym("w")], [sym("set!"), sym("unlocked"), 1n], [sym("set!"), sym("act"), [sym("call"), "rt_acr_inbox_drain", sym("w"), sym("tc")]]]], [sym("if"), [sym("=="), sym("act"), 0n], [sym("if"), [sym("and"), [sym("!="), [sym("@l"), sym("w"), 8n], 0n], [sym("or"), [sym("!="), sym("pushed_timer"), 0n], [sym(">="), sym("streak"), 64n], [sym("=="), [sym("and"), sym("tk"), 63n], 0n]]], [sym("let"), [[sym("rn"), sym("i64"), [sym("if"), [sym("and"), [sym("=="), sym("preempt_hog"), 0n], [sym("!="), [sym("@la"), sym("w"), 80n], 0n]], [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 80n, 0n], 0n]]], [sym("if"), [sym("!="), sym("rn"), 0n], [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("rn")]], xaAcrClDrainOvfUnlockForm(sym("w"), sym("tc"), sym("act")), [sym("set!"), sym("unlocked"), 1n]], [sym("progn"), [sym("if"), [sym("and"), [sym("=="), [sym("and"), sym("tk"), 15n], 0n], [sym("=="), sym("preempt_hog"), 0n]], [sym("progn"), xaAcrClPopTopForm(sym("w"), sym("act")), [sym("if"), [sym("!="), sym("act"), 0n], [sym("@s"), sym("act"), 16n, 1n]]]], [sym("if"), [sym("=="), sym("act"), 0n], [sym("progn"), [sym("set!"), sym("act"), [sym("if"), [sym("!="), [sym("@la"), sym("w"), 80n], 0n], [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 80n, 0n], 0n]], [sym("if"), [sym("!="), sym("act"), 0n], [sym("@s"), sym("act"), 16n, 1n], [sym("progn"), xaAcrClPopBottomForm(sym("w"), sym("act")), [sym("if"), [sym("!="), sym("act"), 0n], [sym("@s"), sym("act"), 16n, 1n], [sym("if"), [sym("!="), [sym("@l"), sym("w"), 8n], 0n], [sym("progn"), xaAcrClDrainOvfUnlockForm(sym("w"), sym("tc"), sym("act")), [sym("set!"), sym("unlocked"), 1n]]]]]]]]]]]]], [sym("if"), [sym("=="), sym("unlocked"), 0n], [sym("@unspin"), sym("w")]], [sym("if"), [sym("and"), [sym("=="), sym("act"), 0n], [sym("=="), sym("sim"), 0n], [sym("!="), [sym("@la"), [sym("+"), sym("tc"), 130304n], 0n], 0n]], [sym("set!"), sym("act"), [sym("call"), "rt_acr_inbox_drain", sym("w"), sym("tc")]]], [sym("if"), [sym("and"), [sym("!="), sym("pushed_timer"), 0n], [sym("or"), [sym("!="), [sym("@la"), sym("w"), 8n], 0n], [sym(">"), [sym("@l"), [sym("+"), sym("tc"), 128064n], 0n], [sym("@l"), [sym("+"), sym("tc"), 128072n], 0n]]]], [sym("set!"), sym("wake_peer_t"), 1n]], [sym("if"), [sym("!="), sym("wake_peer_t"), 0n], [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]]]];
}

/** Build lock-free Split Chase-Lev actor selection with fallback to the locked timer/inbox path. */
// local
function xaAcrRtSchedWorkerSelect(): unknown {
  return [sym("let*"), [[sym("tk"), sym("i64"), [sym("+"), [sym("@l"), sym("w"), 144n], 1n]], [sym("streak"), sym("i64"), [sym("@l"), sym("w"), 120n]], [sym("th0"), sym("i64"), [sym("@la"), sym("w"), 24n]], [sym("has_arm"), sym("i64"), [sym("if"), [sym("!="), [sym("@l"), [sym("+"), sym("tc"), 126472n], 0n], 0n], 1n, 0n]], [sym("has_th"), sym("i64"), [sym("if"), [sym("and"), [sym("!="), sym("th0"), 0n], [sym("!="), [sym("@la"), sym("th0"), 0n], 0n]], 1n, 0n]], [sym("cl_has"), sym("i64"), [sym("if"), [sym(">"), [sym("@l"), [sym("+"), sym("tc"), 128064n], 0n], [sym("@l"), [sym("+"), sym("tc"), 128072n], 0n]], 1n, 0n]], [sym("rn_has"), sym("i64"), [sym("if"), [sym("!="), [sym("@la"), sym("w"), 80n], 0n], 1n, 0n]], [sym("ovf_has"), sym("i64"), [sym("if"), [sym("!="), [sym("@la"), sym("w"), 8n], 0n], 1n, 0n]], [sym("inb_chk"), sym("i64"), [sym("if"), [sym("or"), [sym("=="), [sym("and"), sym("tk"), 15n], 8n], [sym("and"), [sym("=="), sym("rn_has"), 0n], [sym("=="), sym("cl_has"), 0n], [sym("=="), sym("ovf_has"), 0n]]], 1n, 0n]], [sym("inb_has"), sym("i64"), [sym("if"), [sym("and"), [sym("!="), sym("inb_chk"), 0n], [sym("!="), [sym("@la"), [sym("+"), sym("tc"), 130304n], 0n], 0n]], 1n, 0n]], [sym("need_tm"), sym("i64"), [sym("if"), [sym("or"), [sym("!="), sym("has_arm"), 0n], [sym("and"), [sym("!="), sym("has_th"), 0n], [sym("or"), [sym("=="), [sym("and"), sym("tk"), 15n], 0n], [sym("and"), [sym("=="), sym("rn_has"), 0n], [sym("=="), sym("cl_has"), 0n], [sym("=="), sym("ovf_has"), 0n], [sym("=="), sym("inb_has"), 0n]]]]], 1n, 0n]]], [sym("@sr"), sym("w"), 144n, sym("tk")], [sym("@s"), sym("w"), 120n, 0n], [sym("if"), [sym("and"), [sym("=="), sym("sim"), 0n], [sym("=="), sym("w_locked"), 0n], [sym("=="), sym("need_tm"), 0n]], [sym("progn"), [sym("if"), [sym("and"), [sym("<"), sym("streak"), 64n], [sym("!="), [sym("and"), sym("tk"), 15n], 0n], [sym("!="), [sym("and"), sym("tk"), 15n], 8n], [sym("!="), sym("rn_has"), 0n]], [sym("progn"), [sym("set!"), sym("act"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 80n, 0n]], [sym("if"), [sym("!="), sym("act"), 0n], [sym("@s"), sym("act"), 16n, 1n]]]], [sym("if"), [sym("and"), [sym("=="), sym("act"), 0n], [sym("or"), [sym(">="), sym("streak"), 64n], [sym("=="), [sym("and"), sym("tk"), 15n], 8n]], [sym("!="), sym("inb_has"), 0n]], [sym("set!"), sym("act"), [sym("call"), "rt_acr_inbox_drain", sym("w"), sym("tc")]]], [sym("if"), [sym("and"), [sym("=="), sym("act"), 0n], [sym("or"), [sym(">="), sym("streak"), 64n], [sym("=="), [sym("and"), sym("tk"), 15n], 0n]]], [sym("if"), [sym("or"), [sym("=="), sym("ovf_has"), 0n], [sym("and"), [sym("<"), sym("streak"), 64n], [sym("!="), [sym("and"), sym("tk"), 63n], 0n]]], [sym("progn"), xaAcrClPopTopForm(sym("w"), sym("act")), [sym("if"), [sym("!="), sym("act"), 0n], [sym("@s"), sym("act"), 16n, 1n]]]]], [sym("if"), [sym("and"), [sym("=="), sym("act"), 0n], [sym("<"), sym("streak"), 64n], [sym("!="), [sym("and"), sym("tk"), 15n], 0n]], [sym("progn"), xaAcrClPopBottomForm(sym("w"), sym("act")), [sym("if"), [sym("!="), sym("act"), 0n], [sym("@s"), sym("act"), 16n, 1n]]]], [sym("if"), [sym("and"), [sym("=="), sym("act"), 0n], [sym("!="), [sym("@la"), [sym("+"), sym("tc"), 130304n], 0n], 0n]], [sym("set!"), sym("act"), [sym("call"), "rt_acr_inbox_drain", sym("w"), sym("tc")]]], [sym("if"), [sym("and"), [sym("=="), sym("act"), 0n], [sym("!="), [sym("@la"), sym("w"), 8n], 0n]], [sym("progn"), [sym("@spin"), sym("w")], xaAcrClFlushLoadLockedForm(sym("w"), sym("tc")), [sym("if"), [sym("and"), [sym("or"), [sym(">="), sym("streak"), 64n], [sym("=="), [sym("and"), sym("tk"), 15n], 0n]], [sym("!="), [sym("@la"), sym("w"), 80n], 0n]], [sym("let"), [[sym("rn"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 80n, 0n]]], [sym("if"), [sym("!="), sym("rn"), 0n], [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("rn")]]]], xaAcrClDrainOvfUnlockForm(sym("w"), sym("tc"), sym("act"))]], [sym("if"), [sym("and"), [sym("=="), sym("act"), 0n], [sym("!="), [sym("@la"), sym("w"), 80n], 0n]], [sym("progn"), [sym("set!"), sym("act"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 80n, 0n]], [sym("if"), [sym("!="), sym("act"), 0n], [sym("@s"), sym("act"), 16n, 1n]]]], [sym("if"), [sym("=="), sym("act"), 0n], [sym("progn"), xaAcrClPopBottomForm(sym("w"), sym("act")), [sym("if"), [sym("!="), sym("act"), 0n], [sym("@s"), sym("act"), 16n, 1n]]]], [sym("if"), [sym("and"), [sym("=="), sym("act"), 0n], [sym("!="), [sym("@la"), [sym("+"), sym("tc"), 130304n], 0n], 0n]], [sym("set!"), sym("act"), [sym("call"), "rt_acr_inbox_drain", sym("w"), sym("tc")]]]], xaAcrRtSchedWorkerSelectLocked()], [sym("impl"), [sym("acr-no-reactor"), [sym("progn")]], [sym("portable"), [sym("if"), [sym("and"), [sym("!="), sym("act"), 0n], [sym("=="), sym("sim"), 0n], [sym("or"), [sym("=="), [sym("and"), sym("tk"), 7n], 0n], [sym("and"), [sym(">="), sym("streak"), 32n], [sym("=="), [sym("@la"), sym("w"), 8n], 0n]]], [sym("!="), [sym("@gla"), "acr_reactor_wshards"], 0n]], [sym("progn"), [sym("if"), [sym("!="), [sym("call"), "rt_acr_reactor_shard_has_waiters", sym("w")], 0n], [sym("call-void"), "rt_acr_reactor_poll_shard", sym("w"), 0n, 0n, 0n, 0n]], [sym("if"), [sym("=="), [sym("and"), sym("tk"), 63n], 0n], [sym("call-void"), "rt_acr_reactor_steal_poll_peers", sym("w"), 0n, 0n, 0n]]]]]]];
}

/** Build the epoll/futex blocking sleep tail for xa-acr-rt-sched-worker-idle (keeps each helper under 150 LOC). */
// local
function xaAcrRtSchedWorkerSleep(): unknown {
  return [
    sym("if"),
    [sym("=="), sym("smode"), 2n],
    [
      sym("impl"),
      [sym("acr-no-reactor"), [sym("progn")]],
      [
        sym("portable"),
        [sym("@s"), sym("oa_i"), 0n, 0n],
        [sym("call-void"), "rt_acr_reactor_poll_shard", sym("w"), 1n, sym("min_dl"), 1n, sym("oa_i")],
        [
          sym("if"),
          [sym("!="), sym("cand"), 0n],
          [
            sym("progn"),
            [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0n, -1n],
            [sym("@s"), sym("lg_p"), 0n, 4n]
          ]
        ],
        [sym("@sr"), sym("w"), 176n, 0n],
        [sym("call-void"), "rt_acr_sleep_bit", [sym("@l"), sym("w"), 72n], 0n],
        [sym("set!"), sym("act"), [sym("@l"), sym("oa_i"), 0n]],
        [sym("if"), [sym("=="), sym("act"), 0n], [sym("continue")]]
      ]
    ],
    [
      sym("progn"),
      [
        sym("if"),
        [sym(">"), sym("min_dl"), 0n],
        [
          sym("let*"),
          [
            [sym("sec"), sym("i64"), [sym("udiv"), sym("min_dl"), 1000000000n]],
            [sym("nsec"), sym("i64"), [sym("-"), sym("min_dl"), [sym("*"), sym("sec"), 1000000000n]]],
            [sym("tsp"), sym("ptr"), [sym("i64->ptr"), sym("ts_i")]]
          ],
          [sym("store"), sym("i64"), sym("tsp"), 0n, sym("sec")],
          [sym("store"), sym("i64"), sym("tsp"), 8n, sym("nsec")],
          [
            sym("sys-void"),
            sym("futex"),
            [sym("+"), sym("w"), 32n],
            137n,
            sym("wseq_s"),
            sym("ts_i"),
            0n,
            -1n
          ]
        ],
        [sym("sys-void"), sym("futex"), [sym("+"), sym("w"), 32n], 128n, sym("wseq_s"), 0n, 0n, 0n]
      ],
      [
        sym("if"),
        [sym("!="), sym("cand"), 0n],
        [
          sym("progn"),
          [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0n, -1n],
          [sym("@s"), sym("lg_p"), 0n, 4n]
        ]
      ],
      [sym("@sr"), sym("w"), 176n, 0n],
      [sym("call-void"), "rt_acr_sleep_bit", [sym("@l"), sym("w"), 72n], 0n],
      [sym("continue")]
    ]
  ];
}

/** Build the idle recheck and sleep path. */
// local
function xaAcrRtSchedWorkerIdle(): unknown {
  return [sym("if"), [sym("=="), sym("act"), 0n], [sym("let"), [[sym("wseq_s"), sym("i64"), [sym("@la"), sym("w"), 32n]], [sym("smode"), sym("i64"), 1n]], [sym("set!"), sym("ran"), 0n], [sym("impl"), [sym("acr-no-reactor"), [sym("progn")]], [sym("portable"), [sym("if"), [sym("and"), [sym("=="), sym("sim"), 0n], [sym("!="), [sym("call"), "rt_acr_reactor_shard_has_waiters", sym("w")], 0n]], [sym("set!"), sym("smode"), 2n]]]], [sym("if"), [sym("!="), [sym("@l"), [sym("+"), sym("tc"), 127536n], 0n], 0n], [sym("call-void"), "rt_acr_wsc_clear", sym("tc")]], [sym("if"), [sym("!="), [sym("@l"), [sym("+"), sym("tc"), 127592n], 0n], 0n], [sym("call-void"), "rt_acr_live_put", sym("tc"), 1n]], [sym("impl"), [sym("acr-lib"), [sym("if"), [sym("!="), [sym("@gla"), "acr_lib_stopping"], 0n], [sym("break")]]]], [sym("let*"), [[sym("tdp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("@l"), sym("w"), 48n], 124112n]]], [sym("td"), sym("i64"), [sym("load"), sym("i64"), sym("tdp"), 0n]]], [sym("if"), [sym("!="), sym("td"), 0n], [sym("progn"), [sym("store"), sym("i64"), sym("tdp"), 0n, 0n], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_attached"]], 0n, sym("td")]]]], [sym("call-void"), "rt_acr_sleep_bit", [sym("@l"), sym("w"), 72n], 1n], [sym("let-mv"), [[sym("_sf_old"), sym("i64")], [sym("_sf_ok"), sym("b1")]], [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("w")], 176n, 0n, sym("smode")], [sym("call-void"), "rt_spin_lock", sym("w")], xaAcrClFlushLoadLockedForm(sym("w"), sym("tc")), [sym("let*"), [[sym("local_head"), sym("i64"), [sym("@l"), sym("w"), 8n]], [sym("local_next"), sym("i64"), [sym("@l"), sym("w"), 80n]], [sym("local_cl"), sym("i64"), [sym("if"), [sym(">"), [sym("@l"), [sym("+"), sym("tc"), 128064n], 0n], [sym("@la"), [sym("+"), sym("tc"), 127936n], 0n]], 1n, 0n]], [sym("local_inb"), sym("i64"), [sym("@la"), [sym("+"), sym("tc"), 130304n], 0n]], [sym("thx"), sym("i64"), [sym("@l"), sym("w"), 24n]], [sym("local_tm"), sym("i64"), [sym("if"), [sym("or"), [sym("!="), [sym("@l"), [sym("+"), sym("tc"), 126472n], 0n], 0n], [sym("and"), [sym("!="), sym("thx"), 0n], [sym("!="), [sym("@l"), sym("thx"), 0n], 0n], [sym("or"), [sym("=="), sym("min_dl"), 0n], [sym("<"), [sym("@l"), sym("thx"), 16n], sym("min_dl")]]]], 1n, 0n]]], [sym("call-void"), "rt_spin_unlock", sym("w")], [sym("if"), [sym("and"), [sym("or"), [sym("!="), sym("local_head"), 0n], [sym("!="), sym("local_next"), 0n], [sym("!="), sym("local_cl"), 0n], [sym("!="), sym("local_inb"), 0n], [sym("!="), sym("local_tm"), 0n]], [sym("or"), [sym("=="), sym("sim"), 0n], [sym("!="), [sym("@gla"), "acr_sim_started"], 0n]]], [sym("progn"), [sym("@sr"), sym("w"), 176n, 0n], [sym("call-void"), "rt_acr_sleep_bit", [sym("@l"), sym("w"), 72n], 0n], [sym("continue")]]]], [sym("impl"), [sym("acr-no-reactor"), [sym("progn")]], [sym("portable"), [sym("if"), [sym("and"), [sym("=="), sym("smode"), 1n], [sym("=="), sym("sim"), 0n], [sym("!="), [sym("call"), "rt_acr_reactor_shard_has_waiters", sym("w")], 0n]], [sym("progn"), [sym("@sr"), sym("w"), 176n, 0n], [sym("call-void"), "rt_acr_sleep_bit", [sym("@l"), sym("w"), 72n], 0n], [sym("continue")]]]]], [sym("let*"), [[sym("lg_p"), sym("i64"), [sym("+"), [sym("@l"), sym("w"), 48n], 124080n]], [sym("lg"), sym("i64"), [sym("@l"), sym("lg_p"), 0n]], [sym("mw"), sym("i64"), [sym("if"), [sym("and"), [sym("!="), [sym("@gla"), "acr_steal_enabled"], 0n], [sym(">"), [sym("@gla"), "acr_nworkers"], 1n]], 1n, 0n]], [sym("cand"), sym("i64"), [sym("if"), [sym("and"), [sym("!="), sym("mw"), 0n], [sym("=="), sym("lg"), 0n]], 1n, 0n]]], [sym("if"), [sym("!="), sym("cand"), 0n], [sym("progn"), [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0n, 1n], [sym("fence")]]], [sym("set!"), sym("act"), [sym("call"), "rt_acr_try_steal", sym("w"), 1n]], [sym("impl"), [sym("acr-no-reactor"), [sym("progn")]], [sym("portable"), [sym("if"), [sym("and"), [sym("=="), sym("act"), 0n], [sym("=="), sym("sim"), 0n]], [sym("progn"), [sym("@s"), sym("oa_i"), 0n, 0n], [sym("call-void"), "rt_acr_reactor_steal_poll_peers", sym("w"), 1n, sym("oa_i"), sym("pdl_i")], [sym("set!"), sym("act"), [sym("@l"), sym("oa_i"), 0n]]]]]], [sym("if"), [sym("!="), sym("act"), 0n], [sym("progn"), [sym("if"), [sym("!="), sym("cand"), 0n], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0n, -1n]], [sym("@sr"), sym("w"), 176n, 0n], [sym("call-void"), "rt_acr_sleep_bit", [sym("@l"), sym("w"), 72n], 0n]], [sym("let*"), [[sym("seen"), sym("i64"), [sym("@l"), sym("w"), 168n]], [sym("short"), sym("i64"), [sym("if"), [sym("or"), [sym("!="), [sym("and"), sym("seen"), 1n], 0n], [sym("and"), [sym("!="), sym("mw"), 0n], [sym("=="), sym("cand"), 0n]]], 1n, 0n]], [sym("watch"), sym("i64"), [sym("if"), [sym("and"), [sym("=="), sym("short"), 0n], [sym("!="), [sym("and"), sym("seen"), 2n], 0n], [sym("!="), sym("cand"), 0n], [sym("=="), [sym("-"), [sym("@gla"), "acr_idle_nappers"], sym("probing")], 0n]], 1n, 0n]]], [sym("impl"), [sym("acr-no-reactor"), [sym("progn")]], [sym("portable"), [sym("let"), [[sym("pdl"), sym("i64"), [sym("@l"), sym("pdl_i"), 0n]]], [sym("if"), [sym("and"), [sym(">"), sym("pdl"), 0n], [sym("or"), [sym("=="), sym("min_dl"), 0n], [sym("<"), sym("pdl"), sym("min_dl")]]], [sym("set!"), sym("min_dl"), sym("pdl")]]]]], [sym("if"), [sym("and"), [sym("=="), sym("short"), 0n], [sym("=="), sym("watch"), 0n], [sym("!="), sym("cand"), 0n]], [sym("progn"), [sym("if"), [sym("!="), sym("probing"), 0n], [sym("progn"), [sym("set!"), sym("probing"), 0n], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_nappers"]], 0n, -1n]]], [sym("if"), [sym("!="), [sym("call"), "rt_acr_peer_runnext_locked", sym("w")], 0n], [sym("set!"), sym("watch"), 1n]]]], [sym("if"), [sym("or"), [sym("!="), sym("short"), 0n], [sym("!="), sym("watch"), 0n]], [sym("let"), [[sym("bd"), sym("i64"), [sym("+"), [sym("call"), "rt_acr_clock_now", sym("tc")], [sym("if"), [sym("!="), sym("short"), 0n], 250000n, 2000000n]]]], [sym("if"), [sym("=="), sym("probing"), 0n], [sym("progn"), [sym("set!"), sym("probing"), 1n], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_nappers"]], 0n, 1n]]], [sym("if"), [sym("!="), sym("cand"), 0n], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0n, -1n]], [sym("@s"), sym("lg_p"), 0n, [sym("if"), [sym("!="), [sym("and"), sym("seen"), 1n], 0n], 4n, [sym("if"), [sym(">"), sym("lg"), 0n], [sym("-"), sym("lg"), 1n], 0n]]], [sym("set!"), sym("cand"), 0n], [sym("if"), [sym("or"), [sym("=="), sym("min_dl"), 0n], [sym("<"), sym("bd"), sym("min_dl")]], [sym("set!"), sym("min_dl"), sym("bd")]]]], [sym("if"), [sym("and"), [sym("=="), sym("sim"), 0n], [sym("=="), [sym("and"), sym("seen"), 1n], 0n], [sym("=="), sym("lg"), 0n]], [sym("progn"), [sym("if"), [sym("and"), [sym("=="), sym("short"), 0n], [sym("=="), sym("watch"), 0n]], [sym("call-void"), "rt_acr_cap_reclaim_idle", sym("w"), sym("wseq_s"), sym("min_dl")]], [sym("call-void"), "rt_acr_slab_reclaim_idle", sym("w"), sym("wseq_s"), sym("min_dl")], [sym("let"), [[sym("td"), sym("i64"), [sym("call"), "rt_acr_all_trim_due"]]], [sym("if"), [sym("and"), [sym(">"), sym("td"), 0n], [sym("or"), [sym("=="), sym("min_dl"), 0n], [sym("<"), sym("td"), sym("min_dl")]]], [sym("set!"), sym("min_dl"), sym("td")]]]]], xaAcrRtSchedWorkerSleep()]]]]]];
}

/** Build the YIELD_PARK / YIELD_PARK_RECV commit, TC/stack detachment, and Dekker lane recheck. */
// local
function xaAcrRtSchedWorkerPark(): unknown {
  return [sym("let*"), [[sym("park_dl"), sym("i64"), [sym("@l"), [sym("+"), sym("atc"), 122936n], 0n]], [sym("stk_c"), sym("i64"), [sym("@l"), sym("act"), 40n]], [sym("ssz_c"), sym("i64"), [sym("@l"), sym("act"), 48n]], [sym("detach"), sym("i64"), [sym("if"), [sym("and"), [sym("=="), sym("yk"), 6n], [sym("!="), [sym("@gla"), "acr_slab_enabled"], 0n], [sym("!="), sym("stk_c"), 0n]], [sym("if"), [sym("and"), [sym(">"), [sym("@gl"), "acr_tc_attached"], [sym("@gl"), "acr_tc_eff_cap"]], [sym("=="), [sym("@la"), sym("act"), 168n], 0n], [sym("=="), [sym("shr"), [sym("@la"), sym("act"), 152n], 48n], 0n], [sym("!="), [sym("@la"), sym("act"), 192n], 2n], [sym("!="), [sym("call"), "rt_acr_tc_clean", sym("atc")], 0n]], 1n, 0n], 0n]], [sym("b"), sym("i64"), [sym("+"), [sym("+"), sym("stk_c"), [sym("@l"), sym("act"), 48n]], 2560n]], [sym("blk_c"), sym("i64"), [sym("@l"), sym("act"), 248n]], [sym("sdet"), sym("i64"), 0n]], [sym("if"), [sym("!="), sym("detach"), 0n], [sym("let"), [[sym("sc_act"), sym("i64"), [sym("@l"), [sym("+"), sym("atc"), 122944n], 0n]], [sym("sc_lid"), sym("i64"), [sym("@l"), [sym("+"), sym("atc"), 122952n], 0n]]], [sym("if"), [sym("!="), sym("sc_act"), 0n], [sym("progn"), [sym("@s"), [sym("+"), sym("atc"), 122944n], 0n, 0n], [sym("@s"), [sym("+"), sym("atc"), 122952n], 0n, 0n], [sym("if"), [sym("and"), [sym("!="), sym("sc_act"), sym("act")], [sym("!="), [sym("@la"), sym("sc_act"), 88n], 0n]], [sym("call-void"), "rt_acr_wsc_set", sym("w"), sym("sc_act"), sym("sc_lid")], [sym("call-void"), "rt_acr_desc_release", sym("sc_act")]]]]]], [sym("if"), [sym("and"), [sym("!="), sym("detach"), 0n], [sym("=="), sym("blk_c"), 0n]], [sym("set!"), sym("blk_c"), [sym("call"), "rt_acr_park_evac_direct", sym("act"), sym("atc")]]], [sym("if"), [sym("and"), [sym("!="), sym("detach"), 0n], [sym("!="), sym("blk_c"), 0n]], [sym("set!"), sym("sdet"), [sym("call"), "rt_acr_stk_detach", sym("act"), sym("atc"), sym("blk_c")]]], [sym("if"), [sym("and"), [sym("!="), sym("detach"), 0n], [sym("=="), sym("sdet"), 0n]], [sym("call-void"), "rt_acr_tc_snapshot", sym("atc"), sym("b"), 0n]], [sym("let"), [[sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64n]], [sym("wake_p"), sym("i64"), 0n]], [sym("@spin"), sym("mlk")], [sym("if"), [sym("!="), sym("detach"), 0n], [sym("@s"), sym("act"), 32n, 0n]], [sym("if"), [sym("!="), sym("sdet"), 0n], [sym("@s"), sym("act"), 40n, 0n]], [sym("let*"), [[sym("gh"), sym("i64"), [sym("@la"), sym("act"), 152n]], [sym("ready"), sym("i64"), [sym("if"), [sym("or"), [sym("!="), [sym("@l"), sym("act"), 168n], 0n], [sym("!="), [sym("shr"), sym("gh"), 48n], 0n], [sym("=="), [sym("@la"), sym("act"), 192n], 2n]], 1n, 0n]]], [sym("if"), [sym("and"), [sym(">"), sym("park_dl"), -2n], [sym("<="), sym("park_dl"), 0n], [sym("=="), sym("ready"), 0n], [sym("=="), [sym("@l"), sym("act"), 144n], 0n]], [sym("progn"), [sym("@s"), sym("act"), 128n, 0n], [sym("@s"), sym("act"), 120n, [sym("+"), [sym("@l"), sym("act"), 120n], 1n]], [sym("if"), [sym("=="), sym("gh"), 0n], [sym("@sr"), sym("act"), 16n, 4n], [sym("progn"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("act")], 16n, 4n], [sym("if"), [sym("!="), [sym("shr"), [sym("@la"), sym("act"), 152n], 48n], 0n], [sym("if"), [sym("=="), sym("sim"), 0n], [sym("progn"), [sym("@s"), sym("act"), 16n, 0n], xaAcrClPushForm(sym("w"), sym("act"), null), [sym("set!"), sym("wake_p"), 1n]], [sym("progn"), [sym("@spin"), sym("w")], [sym("@s"), sym("act"), 16n, 0n], [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")], [sym("if"), [sym("!="), [sym("@l"), sym("w"), 8n], [sym("@l"), sym("w"), 16n]], [sym("set!"), sym("wake_p"), 1n]], [sym("@unspin"), sym("w")]]]]]]], [sym("if"), [sym("and"), [sym("!="), sym("ready"), 0n], [sym("=="), [sym("@l"), sym("act"), 144n], 0n], [sym("=="), sym("sim"), 0n]], [sym("progn"), [sym("@s"), sym("act"), 16n, 0n], [sym("@s"), sym("act"), 128n, 0n], xaAcrClPushForm(sym("w"), sym("act"), null), [sym("set!"), sym("wake_p"), 1n]], [sym("progn"), [sym("@spin"), sym("w")], [sym("if"), [sym("!="), sym("ready"), 0n], [sym("progn"), [sym("call-void"), "rt_acr_timer_remove_locked", sym("w"), sym("act")], [sym("@s"), sym("act"), 16n, 0n], [sym("@s"), sym("act"), 128n, 0n], [sym("if"), [sym("=="), sym("sim"), 0n], xaAcrClPushForm(sym("w"), sym("act"), true), [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")]], [sym("let"), [[sym("wp_cl"), sym("i64"), 0n]], xaAcrClLenSetForm(sym("w"), sym("wp_cl")), [sym("if"), [sym("or"), [sym("!="), [sym("@l"), sym("w"), 8n], [sym("@l"), sym("w"), 16n]], [sym(">"), sym("wp_cl"), 1n]], [sym("set!"), sym("wake_p"), 1n]]]], [sym("progn"), [sym("@s"), sym("act"), 120n, [sym("+"), [sym("@l"), sym("act"), 120n], 1n]], [sym("let"), [[sym("gl_hit"), sym("i64"), 0n]], [sym("if"), [sym("=="), sym("gh"), 0n], [sym("@sr"), sym("act"), 16n, 4n], [sym("progn"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("act")], 16n, 4n], [sym("if"), [sym("!="), [sym("shr"), [sym("@la"), sym("act"), 152n], 48n], 0n], [sym("set!"), sym("gl_hit"), 1n]]]], [sym("if"), [sym("or"), [sym("!="), sym("gl_hit"), 0n], [sym("=="), [sym("call"), "rt_acr_park_timer_locked", sym("w"), sym("act"), sym("park_dl")], 0n]], [sym("progn"), [sym("call-void"), "rt_acr_timer_remove_locked", sym("w"), sym("act")], [sym("@s"), sym("act"), 16n, 0n], [sym("@s"), sym("act"), 128n, 0n], [sym("if"), [sym("=="), sym("sim"), 0n], xaAcrClPushForm(sym("w"), sym("act"), true), [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")]], [sym("let"), [[sym("wp_cl2"), sym("i64"), 0n]], xaAcrClLenSetForm(sym("w"), sym("wp_cl2")), [sym("if"), [sym("or"), [sym("!="), [sym("@l"), sym("w"), 8n], [sym("@l"), sym("w"), 16n]], [sym(">"), sym("wp_cl2"), 1n]], [sym("set!"), sym("wake_p"), 1n]]]]]]]], [sym("@unspin"), sym("w")]]]]], [sym("@unspin"), sym("mlk")], [sym("if"), [sym("!="), sym("detach"), 0n], [sym("call-void"), "rt_acr_tc_put", sym("atc")]], [sym("if"), [sym("!="), sym("sdet"), 0n], [sym("let"), [[sym("cn"), sym("i64"), [sym("+"), sym("b"), 896n]]], [sym("call-void"), "rt_acr_free_actor_region", sym("stk_c"), 0n, sym("cn"), [sym("+"), sym("cn"), [sym("@gla"), "acr_nursery_bytes"]], sym("ssz_c")]]], [sym("if"), [sym("!="), sym("wake_p"), 0n], [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]]]];
}

/** Build the context switch and post-switch yield handling. */
// local
function xaAcrRtSchedWorkerDispatch(): unknown {
  return [sym("let*"), [[sym("atc"), sym("i64"), [sym("@l"), sym("act"), 32n]], [sym("budget"), sym("i64"), [sym("@gla"), "acr_slice_budget"]], [sym("slice"), sym("i64"), [sym("if"), [sym("=="), [sym("@l"), sym("w"), 184n], 0n], sym("budget"), [sym("+"), 1n, [sym("urem"), [sym("call"), "rt_acr_sim_rand"], sym("budget")]]]]], [sym("@s"), [sym("+"), sym("atc"), 122880n], 0n, sym("slice")], [sym("@s"), [sym("+"), sym("atc"), 122896n], 0n, sym("w")], [sym("@s"), [sym("+"), sym("atc"), 122912n], 0n, 0n], [sym("@s"), [sym("+"), sym("atc"), 122928n], 0n, 0n], [sym("@s"), sym("w"), 88n, sym("act")], [sym("call-void"), "rt_acr_ctx_switch", [sym("+"), sym("w"), 40n], [sym("@l"), sym("act"), 24n], sym("atc")], [sym("let"), [[sym("hprev"), sym("i64"), [sym("@l"), sym("w"), 96n]]], [sym("if"), [sym("!="), sym("hprev"), 0n], [sym("progn"), [sym("@s"), sym("w"), 96n, 0n], [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("hprev"), 64n]]]]], [sym("set!"), sym("act"), [sym("@l"), sym("w"), 88n]], [sym("set!"), sym("atc"), [sym("@l"), sym("act"), 32n]], [sym("let"), [[sym("yk"), sym("i64"), [sym("@l"), [sym("+"), sym("atc"), 122928n], 0n]]], [sym("if"), [sym("=="), sym("yk"), 1n], [sym("let"), [[sym("wake_p"), sym("i64"), 0n]], [sym("let"), [[sym("cl_pb"), sym("i64"), [sym("@l"), [sym("+"), sym("tc"), 128064n], 0n]]], [sym("if"), [sym(">"), sym("cl_pb"), [sym("@l"), [sym("+"), sym("tc"), 128000n], 0n]], [sym("@sr"), [sym("+"), sym("tc"), 128000n], 0n, sym("cl_pb")]]], [sym("call-void"), "rt_spin_lock", sym("w")], [sym("@s"), sym("act"), 16n, 0n], [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")], [sym("if"), [sym("or"), [sym("!="), [sym("@l"), sym("w"), 8n], [sym("@l"), sym("w"), 16n]], [sym(">"), [sym("@l"), [sym("+"), sym("tc"), 128064n], 0n], [sym("@l"), [sym("+"), sym("tc"), 128072n], 0n]], [sym("!="), [sym("@la"), [sym("+"), sym("tc"), 130304n], 0n], 0n]], [sym("set!"), sym("wake_p"), 1n]], [sym("if"), [sym("!="), sym("wake_p"), 0n], [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("w")], [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]], [sym("set!"), sym("w_locked"), 2n]]], [sym("if"), [sym("or"), [sym("=="), sym("yk"), 2n], [sym("=="), sym("yk"), 6n]], xaAcrRtSchedWorkerPark(), [sym("if"), [sym("or"), [sym("=="), sym("yk"), 3n], [sym("=="), sym("yk"), 4n]], [sym("call-void"), "rt_acr_reap_actor", sym("w"), sym("act"), [sym("if"), [sym("=="), sym("yk"), 3n], 0n, 1n]], [sym("if"), [sym("=="), sym("yk"), 5n], [sym("let"), [[sym("wake_p"), sym("i64"), 0n]], [sym("call-void"), "rt_spin_lock", sym("w")], [sym("if"), [sym("!="), [sym("@l"), sym("act"), 144n], 0n], [sym("call-void"), "rt_acr_timer_remove_locked", sym("w"), sym("act")]], [sym("if"), [sym("!="), [sym("@la"), sym("act"), 216n], 0n], [sym("progn"), [sym("@s"), sym("act"), 16n, 0n], [sym("@s"), sym("act"), 128n, 0n], [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")], [sym("if"), [sym("!="), [sym("@l"), sym("w"), 8n], [sym("@l"), sym("w"), 16n]], [sym("set!"), sym("wake_p"), 1n]]], [sym("progn"), [sym("@s"), sym("act"), 16n, 5n], [sym("@s"), sym("act"), 120n, [sym("+"), [sym("@l"), sym("act"), 120n], 1n]], [sym("@s"), sym("act"), 128n, 0n]]], [sym("if"), [sym("!="), sym("wake_p"), 0n], [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("w")], [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]], [sym("set!"), sym("w_locked"), 1n]]], [sym("sys-void"), sym("exit_group"), 125n]]]]]]];
}

/** Build the adaptive post-run spin of an idle worker (delegated to xa-acr-links-worker-spin). */
// local
function xaAcrRtSchedWorkerSpin(): unknown {
  return xaAcrLinksWorkerSpin();
}

/** Assemble the worker loop with the original lexical scopes. */
// local
function xaAcrRtSchedWorkerLoop(): unknown {
  return [[sym("routine"), "rt_acr_worker_entry", [[sym("w"), sym("i64")]], sym("->"), null, [sym("attrs"), sym("noguard")], [sym("let"), [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]], [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]], [sym("oa_i"), sym("i64"), 0n], [sym("pdl_i"), sym("i64"), 0n], [sym("probing"), sym("i64"), 0n], [sym("ran"), sym("i64"), 0n], [sym("w_locked"), sym("i64"), 0n]], [sym("impl"), [sym("acr-no-reactor"), [sym("progn")]], [sym("portable"), [sym("set!"), sym("oa_i"), [sym("ptr->i64"), [sym("alloca"), 8n]]], [sym("set!"), sym("pdl_i"), [sym("ptr->i64"), [sym("alloca"), 8n]]]]], [sym("@s"), sym("w"), 48n, sym("tc")], [sym("@s"), [sym("+"), sym("tc"), 122888n], 0n, 0n], [sym("@s"), [sym("+"), sym("tc"), 122896n], 0n, sym("w")], [sym("@s"), [sym("+"), sym("tc"), 114688n], 0n, 0n], [sym("@s"), [sym("+"), sym("tc"), 118784n], 0n, 0n], [sym("@sr"), sym("w"), 64n, 1n], [sym("sys-void"), sym("futex"), [sym("+"), sym("w"), 64n], 129n, 2147483647n, 0n, 0n, 0n], [sym("while"), [sym("=="), 1n, 1n], [sym("let"), [[sym("act"), sym("i64"), 0n], [sym("min_dl"), sym("i64"), 0n], [sym("pushed_timer"), sym("i64"), 0n], [sym("wake_peer_t"), sym("i64"), 0n], [sym("sim"), sym("i64"), [sym("@l"), sym("w"), 184n]]], xaAcrRtSchedWorkerSelect(), xaAcrRtSchedWorkerPoll(), [sym("if"), [sym("=="), sym("act"), 0n], [sym("set!"), sym("act"), [sym("call"), "rt_acr_try_steal", sym("w"), 0n]]], xaAcrRtSchedWorkerSpin(), xaAcrRtSchedWorkerIdle(), [sym("if"), [sym("or"), [sym("=="), sym("ran"), 0n], [sym("!="), sym("probing"), 0n]], [sym("let*"), [[sym("np"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_nappers"]]], [sym("left"), sym("i64"), [sym("if"), [sym("!="), sym("probing"), 0n], [sym("-"), [sym("xadd"), sym("i64"), sym("np"), 0n, -1n], 1n], [sym("load-acq"), sym("i64"), sym("np"), 0n]]]], [sym("set!"), sym("probing"), 0n], [sym("if"), [sym("and"), [sym("=="), sym("left"), 0n], [sym("!="), [sym("@gla"), "acr_idle_sleepers"], 0n], [sym("!="), [sym("call"), "rt_acr_peer_runnext_locked", sym("w")], 0n]], [sym("call-void"), "rt_acr_signal_sleeping_peer", sym("w")]]]], [sym("set!"), sym("ran"), 1n], [sym("if"), [sym("and"), [sym("=="), [sym("@l"), sym("act"), 32n], 0n], [sym("=="), [sym("@l"), sym("act"), 40n], 0n], [sym("!="), [sym("@l"), sym("act"), 24n], 0n], [sym("!="), [sym("@l"), sym("act"), 248n], 0n]], [sym("if"), [sym("=="), [sym("call"), "rt_acr_stk_attach", sym("act")], 0n], [sym("progn"), [sym("call-void"), "rt_acr_reap_actor", sym("w"), sym("act"), 1n], [sym("continue")]]]], [sym("if"), [sym("=="), [sym("@l"), sym("act"), 32n], 0n], [sym("let*"), [[sym("started"), sym("i64"), [sym("@l"), sym("act"), 24n]], [sym("ntc"), sym("i64"), [sym("if"), [sym("=="), sym("started"), 0n], [sym("call"), "rt_acr_tc_fresh"], [sym("if"), [sym("=="), [sym("@gl"), "acr_sim_tc_oom"], 0n], [sym("call"), "rt_acr_tc_alloc"], 0n]]]], [sym("if"), [sym("=="), sym("ntc"), 0n], [sym("progn"), [sym("set!"), sym("ntc"), [sym("@l"), [sym("@l"), sym("w"), 48n], 124104n]], [sym("call-void"), "rt_acr_clear_tc", sym("ntc")], [sym("@s"), sym("ntc"), 0n, sym("ntc")], [sym("store"), sym("val"), [sym("i64->ptr"), sym("ntc")], 65480n, [null]], [sym("@sr"), sym("act"), 192n, 2n]]], [sym("if"), [sym("!="), sym("started"), 0n], [sym("progn"), [sym("call-void"), "rt_acr_tc_snapshot", sym("ntc"), [sym("+"), [sym("+"), [sym("@l"), sym("act"), 40n], [sym("@l"), sym("act"), 48n]], 2560n], 1n], [sym("let"), [[sym("pol"), sym("i64"), [sym("@gla"), "acr_nursery_max"]]], [sym("@s"), [sym("+"), sym("ntc"), 122992n], 0n, [sym("if"), [sym("<"), sym("pol"), 0n], [sym("-"), 0n, sym("pol")], sym("pol")]]], [sym("@s"), [sym("+"), sym("ntc"), 123000n], 0n, 0n]]], [sym("@sr"), sym("act"), 32n, sym("ntc")]]], [sym("if"), [sym("and"), [sym("=="), [sym("@l"), sym("act"), 24n], 0n], [sym("=="), [sym("@l"), sym("act"), 40n], 0n]], [sym("let-mv"), [[sym("fstk"), sym("i64")], [sym("_ftc"), sym("i64")], [sym("_fns"), sym("i64")], [sym("_frb"), sym("i64")]], [sym("call"), "rt_acr_alloc_actor_region"], [sym("if"), [sym("=="), sym("fstk"), 0n], [sym("progn"), [sym("call-void"), "rt_acr_slot_oom", sym("w"), sym("act")], [sym("continue")]]], [sym("@s"), sym("act"), 40n, sym("fstk")]]], [sym("if"), [sym("=="), [sym("@l"), sym("act"), 24n], 0n], [sym("let*"), [[sym("lns"), sym("i64"), [sym("+"), [sym("+"), [sym("@l"), sym("act"), 40n], [sym("@l"), sym("act"), 48n]], 3456n]], [sym("srsp"), sym("i64"), [sym("call"), "rt_acr_init_tc", sym("act"), sym("w"), sym("lns"), [sym("+"), sym("lns"), [sym("@gla"), "acr_nursery_bytes"]]]]], [sym("@s"), sym("act"), 24n, sym("srsp")]]], xaAcrRtSchedWorkerDispatch()]]]]];
}

/** Emit simulator release and scheduler I/O parking/wake paths. */
// local
function xaAcrRtSchedIoAndSim(): unknown {
  return [[sym("routine"), "rt_acr_sim_release", null, sym("->"), null, [sym("attrs"), sym("noguard")], [sym("if"), [sym("=="), [sym("@gla"), "acr_sim_seed"], 0n], [sym("ret")]], [sym("let"), [[sym("sw"), sym("i64"), [sym("@gla"), "acr_workers_ptr"]]], [sym("if"), [sym("=="), sym("sw"), 0n], [sym("ret")]], [sym("if"), [sym("=="), [sym("@gla"), "acr_sim_started"], 0n], [sym("progn"), [sym("@gsr"), "acr_sim_started", 1n], [sym("fence")]]], [sym("let"), [[sym("wk"), sym("i64"), [sym("call"), "rt_acr_claim_worker_wake_ex", sym("sw")]]], [sym("if"), [sym("!="), sym("wk"), 0n], [sym("call-void"), "rt_acr_signal_worker", sym("sw"), sym("wk")]]]]], [sym("routine"), "rt_acr_park_wait_io", [[sym("act"), sym("i64")]], sym("->"), null, [sym("attrs"), sym("noguard")], [sym("let"), [[sym("oa_p"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]]], [sym("while"), [sym("=="), [sym("if"), [sym("=="), [sym("@la"), sym("act"), 216n], 0n], 0n, [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("act")], 216n, 0n]], 0n], [sym("if"), [sym("<"), [sym("@l"), sym("act"), 8n], 0n], [sym("progn"), [sym("call-void"), "rt_acr_sim_release"], [sym("sys-void"), sym("futex"), [sym("+"), sym("act"), 216n], 128n, 0n, 0n, 0n, 0n]], [sym("let*"), [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]], [sym("w"), sym("i64"), [sym("@l"), [sym("+"), sym("tc"), 122896n], 0n]], [sym("streak"), sym("i64"), [sym("@l"), sym("w"), 120n]], [sym("handed"), sym("i64"), 0n]], xaAcrClParkIoHandoffForm(), [sym("if"), [sym("=="), sym("handed"), 0n], [sym("let"), [[sym("sched_rsp"), sym("i64"), [sym("@l"), sym("w"), 40n]], [sym("sched_tc"), sym("i64"), [sym("@l"), sym("w"), 48n]]], [sym("@s"), [sym("+"), sym("tc"), 122928n], 0n, 5n], [sym("call-void"), "rt_acr_ctx_switch", [sym("+"), sym("act"), 24n], sym("sched_rsp"), sym("sched_tc")], [sym("let"), [[sym("w2"), sym("i64"), [sym("@l"), [sym("+"), [sym("tc-load"), sym("base")], 122896n], 0n]]], [sym("if"), [sym("!="), sym("w2"), 0n], [sym("let"), [[sym("prev"), sym("i64"), [sym("@l"), sym("w2"), 96n]]], [sym("if"), [sym("!="), sym("prev"), 0n], [sym("progn"), [sym("@s"), sym("w2"), 96n, 0n], [sym("@sr"), sym("prev"), 64n, 0n]]]]]]]], [sym("if"), [sym("!="), [sym("@l"), sym("act"), 128n], 0n], [sym("progn"), [sym("@s"), sym("act"), 128n, 0n], [sym("break")]]]]]]], [sym("if"), [sym("and"), [sym(">="), [sym("@l"), sym("act"), 8n], 0n], [sym("=="), [sym("@la"), sym("act"), 192n], 2n]], [sym("@s"), [sym("+"), [sym("tc-load"), sym("base")], 122880n], 0n, 0n]]]];
}

/** Emit cross-thread I/O wake helper. */
// local
function xaAcrRtSchedIoWake(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_wake_from_io",
      [[sym("act"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64n]]],
        [sym("call-void"), "rt_spin_lock", sym("mlk")],
        [sym("@sr"), sym("act"), 216n, 1n],
        [
          sym("let"),
          [[sym("widx"), sym("i64"), [sym("@la"), sym("act"), 8n]]],
          [
            sym("if"),
            [sym("<"), sym("widx"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_spin_unlock", sym("mlk")],
              [sym("sys-void"), sym("futex"), [sym("+"), sym("act"), 216n], 129n, 1n, 0n, 0n, 0n],
              [sym("ret")]
            ],
            [
              sym("let"),
              [
                [sym("warr"), sym("i64"), [sym("@gla"), "acr_workers_ptr"]],
                [sym("w"), sym("i64"), 0n],
                [sym("need_wake"), sym("i64"), 0n],
                [sym("wake_peer"), sym("i64"), 0n]
              ],
              [
                sym("while"),
                [sym("=="), 1n, 1n],
                [sym("set!"), sym("w"), [sym("+"), sym("warr"), [sym("*"), sym("widx"), 192n]]],
                [sym("call-void"), "rt_spin_lock", sym("w")],
                [
                  sym("let"),
                  [[sym("widx2"), sym("i64"), [sym("@la"), sym("act"), 8n]]],
                  [
                    sym("if"),
                    [sym("=="), sym("widx2"), sym("widx")],
                    [
                      sym("progn"),
                      [
                        sym("if"),
                        [sym("=="), [sym("@l"), sym("act"), 16n], 5n],
                        [
                          sym("progn"),
                          [sym("@s"), sym("act"), 16n, 0n],
                          [sym("@s"), sym("act"), 128n, 0n],
                          [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")],
                          [sym("set!"), sym("wake_peer"), 1n],
                          [sym("set!"), sym("need_wake"), [sym("call"), "rt_acr_claim_worker_wake_ex", sym("w")]],
                          [
                            sym("if"),
                            [
                              sym("and"),
                              [sym("!="), sym("need_wake"), 0n],
                              [sym("=="), [sym("@l"), sym("w"), 8n], [sym("@l"), sym("w"), 16n]]
                            ],
                            [sym("set!"), sym("wake_peer"), 0n]
                          ]
                        ]
                      ],
                      [sym("call-void"), "rt_spin_unlock", sym("w")],
                      [sym("break")]
                    ],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_spin_unlock", sym("w")],
                      [sym("set!"), sym("widx"), sym("widx2")],
                      [sym("if"), [sym("<"), sym("widx"), 0n], [sym("break")]]
                    ]
                  ]
                ]
              ],
              [sym("call-void"), "rt_spin_unlock", sym("mlk")],
              [
                sym("if"),
                [sym("!="), sym("need_wake"), 0n],
                [sym("call-void"), "rt_acr_signal_worker", sym("w"), sym("need_wake")]
              ],
              [
                sym("if"),
                [sym("!="), sym("wake_peer"), 0n],
                [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit hardware and kernel probes used during initialization. */
// local
function xaAcrRtSchedPlatformProbes(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_probe_fsgsbase",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("!="), [sym("arch-id")], 0n], [sym("ret"), 0n]],
      [
        sym("let"),
        [
          [
            sym("afd"),
            sym("i64"),
            [sym("sys"), sym("openat"), -100n, [sym("val->i64"), [sym("data"), "acr_d_auxv_path"]], 524288n, 0n]
          ]
        ],
        [sym("if"), [sym("<"), sym("afd"), 0n], [sym("ret"), 0n]],
        [
          sym("let"),
          [
            [sym("abuf"), sym("ptr"), [sym("alloca"), 1024n]],
            [sym("rem"), sym("i64"), 0n],
            [sym("use_fsgs"), sym("i64"), 0n],
            [sym("done_aux"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("=="), sym("done_aux"), 0n],
            [
              sym("let"),
              [
                [
                  sym("nr"),
                  sym("i64"),
                  [
                    sym("sys"),
                    sym("read"),
                    sym("afd"),
                    [sym("+"), [sym("ptr->i64"), sym("abuf")], sym("rem")],
                    [sym("-"), 1024n, sym("rem")]
                  ]
                ]
              ],
              [sym("if"), [sym("=="), sym("nr"), -4n], [sym("continue")]],
              [sym("if"), [sym("<="), sym("nr"), 0n], [sym("break")]],
              [
                sym("let"),
                [[sym("tot"), sym("i64"), [sym("+"), sym("rem"), sym("nr")]], [sym("off"), sym("i64"), 0n]],
                [
                  sym("while"),
                  [sym("<="), [sym("+"), sym("off"), 16n], sym("tot")],
                  [
                    sym("let"),
                    [
                      [sym("at"), sym("i64"), [sym("load"), sym("i64"), sym("abuf"), sym("off")]],
                      [sym("av"), sym("i64"), [sym("load"), sym("i64"), sym("abuf"), [sym("+"), sym("off"), 8n]]]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("at"), 0n],
                      [sym("progn"), [sym("set!"), sym("done_aux"), 1n], [sym("break")]]
                    ],
                    [
                      sym("if"),
                      [sym("and"), [sym("=="), sym("at"), 26n], [sym("!="), [sym("and"), sym("av"), 2n], 0n]],
                      [
                        sym("progn"),
                        [sym("set!"), sym("use_fsgs"), 1n],
                        [sym("set!"), sym("done_aux"), 1n],
                        [sym("break")]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("off"), [sym("+"), sym("off"), 16n]]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("done_aux"), 0n],
                  [
                    sym("let"),
                    [[sym("new_rem"), sym("i64"), [sym("-"), sym("tot"), sym("off")]]],
                    [
                      sym("if"),
                      [sym(">"), sym("off"), 0n],
                      [
                        sym("let"),
                        [[sym("j"), sym("i64"), 0n]],
                        [
                          sym("while"),
                          [sym("<"), sym("j"), sym("new_rem")],
                          [
                            sym("store"),
                            sym("i8"),
                            sym("abuf"),
                            sym("j"),
                            [sym("load"), sym("i8"), sym("abuf"), [sym("+"), sym("off"), sym("j")]]
                          ],
                          [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                        ]
                      ]
                    ],
                    [sym("set!"), sym("rem"), sym("new_rem")]
                  ]
                ]
              ]
            ]
          ],
          [sym("sys-void"), sym("close"), sym("afd")],
          [sym("ret"), sym("use_fsgs")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_probe_pagesz",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("apple"), [sym("ret"), 16384n]],
        [sym("android"), [sym("tailcall"), "rt_acr_auxv_pagesz"]],
        [
          sym("portable"),
          [sym("if"), [sym("=="), [sym("arch-id")], 0n], [sym("ret"), 4096n]],
          [sym("tailcall"), "rt_acr_auxv_pagesz"]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_auxv_pagesz",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("apple"), [sym("ret"), 0n]],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [
                sym("afd"),
                sym("i64"),
                [sym("sys"), sym("openat"), -100n, [sym("val->i64"), [sym("data"), "acr_d_auxv_path"]], 524288n, 0n]
              ]
            ],
            [sym("if"), [sym("<"), sym("afd"), 0n], [sym("ret"), 65536n]],
            [
              sym("let"),
              [
                [sym("ent"), sym("ptr"), [sym("alloca"), 16n]],
                [sym("got"), sym("i64"), 0n],
                [sym("pg"), sym("i64"), 65536n]
              ],
              [
                sym("while"),
                [sym("<"), sym("got"), 16n],
                [
                  sym("let"),
                  [
                    [
                      sym("nr"),
                      sym("i64"),
                      [
                        sym("sys"),
                        sym("read"),
                        sym("afd"),
                        [sym("+"), [sym("ptr->i64"), sym("ent")], sym("got")],
                        [sym("-"), 16n, sym("got")]
                      ]
                    ]
                  ],
                  [sym("if"), [sym("=="), sym("nr"), -4n], [sym("continue")]],
                  [sym("if"), [sym("<="), sym("nr"), 0n], [sym("break")]],
                  [sym("set!"), sym("got"), [sym("+"), sym("got"), sym("nr")]],
                  [
                    sym("if"),
                    [sym("=="), sym("got"), 16n],
                    [
                      sym("let"),
                      [[sym("at"), sym("i64"), [sym("load"), sym("i64"), sym("ent"), 0n]]],
                      [
                        sym("if"),
                        [sym("=="), sym("at"), 6n],
                        [sym("set!"), sym("pg"), [sym("load"), sym("i64"), sym("ent"), 8n]]
                      ],
                      [
                        sym("if"),
                        [sym("and"), [sym("!="), sym("at"), 0n], [sym("!="), sym("at"), 6n]],
                        [sym("set!"), sym("got"), 0n]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("sys-void"), sym("close"), sym("afd")],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), sym("pg"), 4096n],
                  [sym("=="), sym("pg"), 16384n],
                  [sym("=="), sym("pg"), 65536n]
                ],
                [sym("ret"), sym("pg")]
              ],
              [sym("ret"), 0n]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Build allocation and platform-specific worker launch, including lib teardown tracking. */
// local
function xaAcrRtSchedStartupWorkers(): unknown {
  return [
    sym("let*"),
    [
      [sym("wbytes"), sym("i64"), [sym("and"), [sym("+"), [sym("*"), sym("nw"), 192n], 4095n], -4096n]],
      [sym("warr"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("wbytes"), 3n, 34n, -1n, 0n]]
    ],
    [
      sym("if"),
      [sym("or"), [sym("<="), sym("warr"), 0n], [sym("u>"), sym("warr"), -4096n]],
      [
        sym("progn"),
        [sym("call-void"), "rt_spin_unlock", sym("slk")],
        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_sched_err"]],
        [sym("ret")]
      ]
    ],
    [sym("@gsr"), "acr_workers_ptr", sym("warr")],
    [
      sym("let"),
      [[sym("i"), sym("i64"), 0n]],
      [
        sym("while"),
        [sym("<"), sym("i"), sym("nw")],
        [
          sym("impl"),
          [
            sym("apple"),
            [
              sym("let"),
              [
                [sym("w"), sym("i64"), [sym("+"), sym("warr"), [sym("*"), sym("i"), 192n]]],
                [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0n, 3n, 0n, 0n, 0n, 0n, 0n]],
                [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]]
              ],
              [
                sym("if"),
                [sym("=="), sym("tc"), 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_spin_unlock", sym("slk")],
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_sched_err"]],
                  [sym("ret")]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("slab_en"), 0n],
                [
                  sym("let"),
                  [[sym("etc"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 131072n, 3n, 34n, -1n, 0n]]],
                  [
                    sym("if"),
                    [sym("or"), [sym("<="), sym("etc"), 0n], [sym("u>"), sym("etc"), -4096n]],
                    [
                      sym("progn"),
                      [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
                      [sym("call-void"), "rt_spin_unlock", sym("slk")],
                      [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_sched_err"]],
                      [sym("ret")]
                    ]
                  ],
                  [sym("@s"), sym("tc"), 124104n, sym("etc")]
                ]
              ],
              [sym("@s"), sym("w"), 72n, sym("i")],
              [sym("@s"), sym("w"), 184n, sym("sim_seed")],
              [sym("@s"), sym("w"), 48n, sym("tc")],
              [sym("@s"), [sym("+"), sym("tc"), 122880n], 0n, 1125899906842624n],
              [sym("@s"), [sym("+"), sym("tc"), 122888n], 0n, 0n],
              [sym("@s"), [sym("+"), sym("tc"), 122896n], 0n, sym("w")],
              [
                sym("if"),
                [
                  sym("<"),
                  [
                    sym("call"),
                    "rt_pal_thread_spawn_tc",
                    [sym("sym-addr"), "rt_acr_worker_entry"],
                    sym("w"),
                    sym("tc"),
                    sym("tid_out")
                  ],
                  0n
                ],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym("!="), sym("slab_en"), 0n],
                    [sym("sys-void"), sym("munmap"), [sym("@l"), sym("tc"), 124104n], 131072n]
                  ],
                  [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
                  [sym("call-void"), "rt_spin_unlock", sym("slk")],
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_sched_err"]],
                  [sym("ret")]
                ]
              ]
            ]
          ],
          [
            sym("android"),
            [
              sym("let"),
              [
                [sym("w"), sym("i64"), [sym("+"), sym("warr"), [sym("*"), sym("i"), 192n]]],
                [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0n, 3n, 0n, 0n, 0n, 0n, 0n]],
                [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]]
              ],
              [
                sym("if"),
                [sym("=="), sym("tc"), 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_spin_unlock", sym("slk")],
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_sched_err"]],
                  [sym("ret")]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("slab_en"), 0n],
                [
                  sym("let"),
                  [[sym("etc"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 131072n, 3n, 34n, -1n, 0n]]],
                  [
                    sym("if"),
                    [sym("or"), [sym("<="), sym("etc"), 0n], [sym("u>"), sym("etc"), -4096n]],
                    [
                      sym("progn"),
                      [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
                      [sym("call-void"), "rt_spin_unlock", sym("slk")],
                      [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_sched_err"]],
                      [sym("ret")]
                    ]
                  ],
                  [sym("@s"), sym("tc"), 124104n, sym("etc")]
                ]
              ],
              [sym("@s"), sym("w"), 72n, sym("i")],
              [sym("@s"), sym("w"), 184n, sym("sim_seed")],
              [sym("@s"), sym("w"), 48n, sym("tc")],
              [sym("@s"), [sym("+"), sym("tc"), 122880n], 0n, 1125899906842624n],
              [sym("@s"), [sym("+"), sym("tc"), 122888n], 0n, 0n],
              [sym("@s"), [sym("+"), sym("tc"), 122896n], 0n, sym("w")],
              [
                sym("if"),
                [
                  sym("<"),
                  [
                    sym("call"),
                    "rt_pal_thread_spawn_tc",
                    [sym("sym-addr"), "rt_acr_worker_entry"],
                    sym("w"),
                    sym("tc"),
                    sym("tid_out")
                  ],
                  0n
                ],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym("!="), sym("slab_en"), 0n],
                    [sym("sys-void"), sym("munmap"), [sym("@l"), sym("tc"), 124104n], 131072n]
                  ],
                  [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
                  [sym("call-void"), "rt_spin_unlock", sym("slk")],
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_sched_err"]],
                  [sym("ret")]
                ]
              ]
            ]
          ],
          [
            sym("portable"),
            [
              sym("let*"),
              [
                [sym("w"), sym("i64"), [sym("+"), sym("warr"), [sym("*"), sym("i"), 192n]]],
                [sym("map_sz"), sym("i64"), [sym("if"), [sym("=="), sym("slab_en"), 0n], 2097152n, 2228224n]],
                [sym("stk"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("map_sz"), 3n, 34n, -1n, 0n]]
              ],
              [
                sym("if"),
                [sym("or"), [sym("<="), sym("stk"), 0n], [sym("u>"), sym("stk"), -4096n]],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_spin_unlock", sym("slk")],
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_sched_err"]],
                  [sym("ret")]
                ]
              ],
              [
                sym("if"),
                [sym("<"), [sym("sys"), sym("mprotect"), sym("stk"), 4096n, 0n], 0n],
                [
                  sym("progn"),
                  [sym("sys-void"), sym("munmap"), sym("stk"), sym("map_sz")],
                  [sym("call-void"), "rt_spin_unlock", sym("slk")],
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_sched_err"]],
                  [sym("ret")]
                ]
              ],
              [
                sym("let"),
                [
                  [
                    sym("tc"),
                    sym("i64"),
                    [sym("call"), "rt_w2p_alloc_thread_tc", 0n, 3n, 0n, [sym("+"), sym("stk"), 131072n], 0n, 0n, 0n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("tc"), 0n],
                  [
                    sym("progn"),
                    [sym("sys-void"), sym("munmap"), sym("stk"), sym("map_sz")],
                    [sym("call-void"), "rt_spin_unlock", sym("slk")],
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_sched_err"]],
                    [sym("ret")]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("slab_en"), 0n],
                  [sym("@s"), sym("tc"), 124104n, [sym("+"), sym("stk"), 2097152n]]
                ],
                [sym("@s"), sym("w"), 72n, sym("i")],
                [sym("@s"), sym("w"), 184n, sym("sim_seed")],
                [sym("@s"), sym("w"), 48n, sym("tc")],
                [sym("@s"), [sym("+"), sym("tc"), 122880n], 0n, 1125899906842624n],
                [sym("@s"), [sym("+"), sym("tc"), 122888n], 0n, 0n],
                [sym("@s"), [sym("+"), sym("tc"), 122896n], 0n, sym("w")],
                [
                  sym("let"),
                  [
                    [
                      sym("tid"),
                      sym("i64"),
                      [
                        sym("call"),
                        "rt_clone_thread",
                        [sym("sym-addr"), "rt_acr_worker_entry"],
                        sym("w"),
                        [sym("+"), sym("stk"), 2097136n],
                        sym("tc")
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("<"), sym("tid"), 0n],
                    [
                      sym("progn"),
                      [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
                      [sym("sys-void"), sym("munmap"), sym("stk"), sym("map_sz")],
                      [sym("call-void"), "rt_spin_unlock", sym("slk")],
                      [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_sched_err"]],
                      [sym("ret")]
                    ]
                  ]
                ]
              ]
            ]
          ]
        ],
        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
      ]
    ],
    [
      sym("let"),
      [[sym("j"), sym("i64"), 0n]],
      [
        sym("while"),
        [sym("<"), sym("j"), sym("nw")],
        [
          sym("let"),
          [[sym("w"), sym("i64"), [sym("+"), sym("warr"), [sym("*"), sym("j"), 192n]]]],
          [
            sym("while"),
            [sym("=="), [sym("@la"), sym("w"), 64n], 0n],
            [sym("sys-void"), sym("futex"), [sym("+"), sym("w"), 64n], 128n, 0n, 0n, 0n, 0n]
          ]
        ],
        [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
      ]
    ],
    [sym("@gsr"), "acr_inited", 1n],
    [sym("call-void"), "rt_spin_unlock", sym("slk")]
  ];
}

/** Assemble scheduler initialization, including joinable library workers. */
// local
function xaAcrRtSchedStartup(): unknown {
  return [[sym("routine"), "rt_acr_ensure_sched", null, sym("->"), null, [sym("if"), [sym("!="), [sym("@gla"), "acr_inited"], 0n], [sym("ret")]], [sym("call-void"), "rt_w2p_enter_multicore"], [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_ok"]], [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_err"]], [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_down"]], [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_normal"]], [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_error"]], [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_noproc"]], [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_exit"]], [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_kill"]], [sym("call"), "rt_acr_tbl_ensure"], [sym("call"), "rt_acr_ensure_main"], [sym("let"), [[sym("slk"), sym("i64"), [sym("sym-addr"), "acr_sched_lock"]]], [sym("call-void"), "rt_spin_lock", sym("slk")], [sym("if"), [sym("!="), [sym("@gla"), "acr_inited"], 0n], [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("slk")], [sym("ret")]]], [sym("let"), [[sym("tfd"), sym("i64"), [sym("sys"), sym("fcntl"), 0n, 1030n, 512n]]], [sym("if"), [sym(">="), sym("tfd"), 0n], [sym("sys-void"), sym("close"), sym("tfd")]]], [sym("let*"), [[sym("ncpu"), sym("i64"), [sym("call"), "rt_w2p_count_online_cpus"]], [sym("def_w"), sym("i64"), [sym("if"), [sym("<="), sym("ncpu"), 0n], 1n, [sym("if"), [sym(">"), sym("ncpu"), 4n], 4n, sym("ncpu")]]], [sym("sim_seed"), sym("i64"), [sym("call"), "rt_acr_parse_sim_seed"]], [sym("nw_env"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_workers"]], 18n, sym("def_w"), 1n, 256n]], [sym("nw"), sym("i64"), [sym("if"), [sym("!="), sym("sim_seed"), 0n], 1n, sym("nw_env")]], [sym("nur_budget"), sym("i64"), [sym("if"), [sym("<"), sym("nw"), 8n], 33554432n, [sym("*"), sym("nw"), 4194304n]]], [sym("budget"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_budget"]], 17n, 2000n, 1n, 100000000n]], [sym("stk_kb"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_stack_kb"]], 19n, 256n, 64n, 2048n]], [sym("mframe"), sym("i64"), [sym("@gla"), "acr_max_frame"]], [sym("guard_bytes"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], [sym("+"), 278528n, [sym("and"), [sym("+"), sym("mframe"), 16383n], -16384n]], [sym("+"), 266240n, [sym("and"), [sym("+"), sym("mframe"), 4095n], -4096n]]]], [sym("stk_bytes"), sym("i64"), [sym("+"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], [sym("and"), [sym("+"), [sym("*"), sym("stk_kb"), 1024n], 16383n], -16384n], [sym("and"), [sym("+"), [sym("*"), sym("stk_kb"), 1024n], 4095n], -4096n]], sym("guard_bytes")]], [sym("max_live"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_max_live"]], 19n, 100000n, 1n, 1000000n]], [sym("max_mbox"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_max_mbox"]], 19n, 1000000n, 1n, 100000000n]], [sym("pool_cap_def"), sym("i64"), [sym("if"), [sym(">"), sym("nw"), 32n], [sym("if"), [sym(">"), [sym("shl"), sym("nw"), 3n], 1024n], 1024n, [sym("shl"), sym("nw"), 3n]], 256n]], [sym("pool_cap"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_pool_cap"]], 19n, sym("pool_cap_def"), 0n, 1024n]], [sym("steal_env"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_work_steal"]], 21n, 1n, 0n, 1n]], [sym("steal_en"), sym("i64"), [sym("if"), [sym("!="), sym("sim_seed"), 0n], 0n, sym("steal_env")]], [sym("guard_pg"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_guard_pages"]], 22n, 0n, 0n, 1n]], [sym("slab_en"), sym("i64"), [sym("if"), [sym("!="), sym("guard_pg"), 0n], 0n, [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_slab"]], 15n, 1n, 0n, 1n]]], [sym("nur_kb"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_nursery_kb"]], 21n, 16n, 16n, 256n]], [sym("nur_bytes"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], [sym("and"), [sym("+"), [sym("*"), sym("nur_kb"), 1024n], 16383n], -16384n], [sym("and"), [sym("+"), [sym("*"), sym("nur_kb"), 1024n], 4095n], -4096n]]], [sym("tc_cache_def"), sym("i64"), [sym("if"), [sym(">"), sym("nw"), 128n], [sym("shl"), sym("nw"), 3n], 1024n]], [sym("tc_cache"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_tc_cache"]], 19n, sym("tc_cache_def"), 0n, 1000000n]], [sym("msg_cap_base"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 1024n, 4096n]], [sym("msg_cap_s"), sym("i64"), [sym("if"), [sym(">"), sym("nw"), 8n], [sym("*"), sym("msg_cap_base"), [sym("shr"), [sym("+"), sym("nw"), 7n], 3n]], sym("msg_cap_base")]], [sym("msg_cap_def"), sym("i64"), [sym("if"), [sym(">"), sym("msg_cap_s"), 65536n], 65536n, sym("msg_cap_s")]], [sym("msg_cap"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_msg_pool_cap"]], 23n, sym("msg_cap_def"), 0n, 65536n]], [sym("old_cap_def"), sym("i64"), [sym("if"), [sym(">"), sym("nw"), 8n], [sym("if"), [sym(">"), [sym("shl"), sym("nw"), 23n], 536870912n], 536870912n, [sym("shl"), sym("nw"), 23n]], 67108864n]], [sym("old_cap"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_old_pool_cap"]], 23n, sym("old_cap_def"), 0n, 1073741824n]], [sym("fsgs_env"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_fsgsbase"]], 19n, 1n, 0n, 1n]], [sym("use_fsgs"), sym("i64"), [sym("if"), [sym("!="), sym("fsgs_env"), 0n], [sym("call"), "rt_acr_probe_fsgsbase"], 0n]]], [sym("@gsr"), "acr_use_fsgsbase", sym("use_fsgs")], [sym("call"), "rt_acr_pagesz"], [sym("call-void"), "rt_acr_vdso_init"], [sym("@gsr"), "acr_sim_seed", sym("sim_seed")], [sym("@gs"), "acr_sim_rng", sym("sim_seed")], [sym("@gs"), "acr_sim_started", 0n], [sym("if"), [sym("!="), sym("sim_seed"), 0n], [sym("let"), [[sym("fail_reattach"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_sim_tc_oom"]], 21n, 0n, 0n, 1n]]], [sym("@gs"), "acr_sim_tc_oom", sym("fail_reattach")]]], [sym("@gsr"), "acr_slab_enabled", sym("slab_en")], [sym("@gsr"), "acr_nursery_bytes", sym("nur_bytes")], [sym("let*"), [[sym("raw_nur"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_nursery_max"]], 22n, -1n, 0n, 262144n]], [sym("max_nur"), sym("i64"), [sym("if"), [sym("<"), sym("raw_nur"), 0n], 262144n, sym("raw_nur")]], [sym("main_nur"), sym("i64"), [sym("tc-load"), sym("nursery-size")]], [sym("cap"), sym("i64"), [sym("if"), [sym("and"), [sym(">"), sym("main_nur"), 0n], [sym("<"), sym("main_nur"), sym("max_nur")]], sym("main_nur"), sym("max_nur")]], [sym("aligned"), sym("i64"), [sym("and"), sym("cap"), -16384n]]], [sym("@gsr"), "acr_nursery_max", [sym("if"), [sym("=="), sym("slab_en"), 0n], 0n, [sym("if"), [sym("<"), sym("raw_nur"), 0n], [sym("-"), 0n, sym("aligned")], sym("aligned")]]]], [sym("@gsr"), "acr_tc_cache", sym("tc_cache")], [sym("@gsr"), "acr_tc_eff_cap", sym("tc_cache")], [sym("@gsr"), "acr_msg_cap", [sym("+"), sym("msg_cap"), 1n]], [sym("@gsr"), "acr_old_pool_cap", [sym("+"), sym("old_cap"), 1n]], [sym("@gsr"), "acr_nur_pool_cap", 0n], [sym("@gsr"), "acr_pool_cap", sym("pool_cap")], [sym("@gsr"), "acr_steal_enabled", sym("steal_en")], [sym("@gsr"), "acr_nworkers", sym("nw")], [sym("@gsr"), "acr_nur_budget", sym("nur_budget")], [sym("@gsr"), "acr_slice_budget", sym("budget")], [sym("@gsr"), "acr_stack_bytes", sym("stk_bytes")], [sym("@gsr"), "acr_guard_bytes", sym("guard_bytes")], [sym("@gsr"), "acr_max_live", sym("max_live")], [sym("@gsr"), "acr_max_mbox", sym("max_mbox")], xaAcrRtSchedStartupWorkers()]]]];
}

/** Emit heap reclamation and actor exception handling. */
// local
function xaAcrRtSchedActorCatch(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_reclaim_heap_keep_rb",
      [[sym("tc"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("call-void"), "rt_w2p_pool_reset_scratch"],
      [sym("tc-store"), sym("is-major"), 0n],
      [
        sym("if"),
        [sym("=="), [sym("@l"), [sym("+"), sym("tc"), 69632n], 0n], 0n],
        [
          sym("let"),
          [
            [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
            [sym("oe"), sym("i64"), [sym("tc-load"), sym("old-end")]],
            [sym("alt_s"), sym("i64"), [sym("tc-load"), sym("old-alt-start")]],
            [sym("alt_e"), sym("i64"), [sym("tc-load"), sym("old-alt-end")]],
            [sym("rb"), sym("i64"), [sym("tc-load"), sym("remset-buf")]],
            [sym("rc"), sym("i64"), [sym("tc-load"), sym("remset-cap")]],
            [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]]
          ],
          [
            sym("let"),
            [[sym("os_split"), sym("i64"), [sym("@l"), [sym("+"), sym("tc"), 184n], 0n]]],
            [sym("if"), [sym("!="), sym("os_split"), 0n], [sym("@s"), [sym("+"), sym("tc"), 184n], 0n, 0n]],
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("os"), 0n], [sym("u>"), sym("oe"), sym("os")]],
              [
                sym("if"),
                [sym("!="), sym("os_split"), 0n],
                [sym("sys-void"), sym("munmap"), sym("os"), [sym("-"), sym("oe"), sym("os")]],
                [sym("call-void"), "rt_acr_old_free", sym("os"), [sym("-"), sym("oe"), sym("os")], -1n]
              ]
            ]
          ],
          [sym("tc-store"), sym("old-start"), 0n],
          [sym("tc-store"), sym("old-end"), 0n],
          [sym("tc-store"), sym("old-bump"), 0n],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), sym("alt_s"), 0n],
              [sym("!="), sym("alt_s"), sym("os")],
              [sym("!="), sym("alt_s"), sym("ns")],
              [sym("u>"), sym("alt_e"), sym("alt_s")]
            ],
            [sym("sys-void"), sym("munmap"), sym("alt_s"), [sym("-"), sym("alt_e"), sym("alt_s")]]
          ],
          [sym("tc-store"), sym("old-alt-start"), 0n],
          [sym("tc-store"), sym("old-alt-end"), 0n],
          [sym("tc-store"), sym("remset-count"), 0n],
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("rb"), 0n], [sym("!="), sym("rc"), 512n]],
            [
              sym("progn"),
              [
                sym("if"),
                [sym(">"), sym("rc"), 0n],
                [sym("sys-void"), sym("munmap"), sym("rb"), [sym("shl"), sym("rc"), 3n]]
              ],
              [sym("tc-store"), sym("remset-buf"), 0n],
              [sym("tc-store"), sym("remset-cap"), 0n]
            ]
          ],
          [sym("tc-store"), sym("semi-size"), [sym("@gla"), "acr_nursery_bytes"]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_actor_catch",
      [[sym("msg"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [sym("sv"), sym("i64"), [sym("@l"), [sym("+"), sym("tc"), 122920n], 0n]]
        ],
        [
          sym("@s"),
          [sym("+"), sym("tc"), 122904n],
          0n,
          [sym("+"), [sym("@l"), [sym("+"), sym("tc"), 122904n], 0n], 1n]
        ],
        [sym("@s"), [sym("+"), sym("tc"), 63392n], 0n, 0n],
        [sym("@s"), [sym("+"), sym("tc"), 504n], 0n, 0n],
        [
          sym("if"),
          [sym("!="), [sym("@l"), [sym("+"), sym("tc"), 69632n], 0n], 0n],
          [sym("progn"), [sym("sys-void"), sym("exit_group"), 125n], [sym("ret")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("sv"), 0n],
          [
            sym("progn"),
            [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "acr_d_err_pfx"]],
            [sym("call-void"), "rt_write_cstr", 2n, sym("msg")],
            [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "acr_d_nl"]],
            [sym("sys-void"), sym("exit_group"), 1n],
            [sym("ret")]
          ]
        ],
        [sym("@s"), [sym("+"), sym("tc"), 344n], 0n, [sym("@l"), sym("sv"), 0n]],
        [sym("@s"), [sym("+"), sym("tc"), 352n], 0n, [sym("@l"), sym("sv"), 8n]],
        [sym("@s"), [sym("+"), sym("tc"), 360n], 0n, [sym("@l"), sym("sv"), 16n]],
        [sym("@s"), [sym("+"), sym("tc"), 376n], 0n, [sym("@l"), sym("sv"), 24n]],
        [sym("@s"), [sym("+"), sym("tc"), 384n], 0n, [sym("@l"), sym("sv"), 32n]],
        [sym("@s"), [sym("+"), sym("tc"), 392n], 0n, [sym("@l"), sym("sv"), 40n]],
        [sym("call-void"), "rt_sb_unlock_locks", sym("msg")],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [[sym("node"), sym("i64"), [sym("@l"), [sym("+"), sym("tc"), 400n], 0n]]],
            [sym("if"), [sym("=="), sym("node"), 0n], [sym("break")]],
            [sym("@s"), [sym("+"), sym("tc"), 400n], 0n, [sym("@l"), [sym("+"), sym("node"), 33554424n], 0n]],
            [sym("sys-void"), sym("munmap"), sym("node"), 33554432n]
          ]
        ],
        [sym("@s"), [sym("+"), sym("tc"), 280n], 0n, 0n],
        [sym("@s"), [sym("+"), sym("tc"), 288n], 0n, 0n],
        [sym("@s"), [sym("+"), sym("tc"), 296n], 0n, 0n],
        [sym("@s"), [sym("+"), sym("tc"), 304n], 0n, 0n],
        [sym("@s"), [sym("+"), sym("tc"), 480n], 0n, 0n],
        [sym("@s"), [sym("+"), sym("tc"), 488n], 0n, 0n],
        [
          sym("let"),
          [[sym("sblim"), sym("i64"), [sym("tc-load"), sym("sb-stack-limit")]]],
          [
            sym("if"),
            [sym("!="), sym("sblim"), 0n],
            [
              sym("progn"),
              [sym("tc-store"), sym("sb-stack-limit"), 0n],
              [sym("sys-void"), sym("munmap"), [sym("-"), sym("sblim"), 131072n], 16777216n]
            ]
          ]
        ],
        [sym("call-void"), "rt_acr_reclaim_heap_keep_rb", sym("tc")],
        [sym("hp-set"), [sym("tc-load"), sym("nursery-start")]],
        [sym("hl-set"), [sym("tc-load"), sym("nursery-end")]],
        [sym("@s"), [sym("+"), sym("tc"), 122904n], 0n, 0n],
        [sym("call-void"), "rt_acr_actor_finish", 1n],
        [sym("ret")]
      ]
    ]
  ];
}

/** Emit green-actor entry and apply-list dispatch. */
// local
function xaAcrRtSchedActorStart(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_apply_list_entry",
      null,
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("tc0"), sym("i64"), [sym("tc-load"), sym("base")]],
          [sym("act"), sym("i64"), [sym("@l"), [sym("+"), sym("tc0"), 122888n], 0n]],
          [sym("sv"), sym("ptr"), [sym("alloca"), 48n]],
          [sym("ab"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
          [sym("sw0"), sym("i64"), [sym("@l"), sym("act"), 224n]],
          [sym("sw1"), sym("i64"), [sym("@l"), sym("act"), 232n]]
        ],
        [sym("@s"), sym("act"), 232n, 0n],
        [sym("@sr"), sym("act"), 224n, 0n],
        [sym("store"), sym("i64"), sym("sv"), 0n, [sym("@l"), [sym("+"), sym("tc0"), 344n], 0n]],
        [sym("store"), sym("i64"), sym("sv"), 8n, [sym("@l"), [sym("+"), sym("tc0"), 352n], 0n]],
        [sym("store"), sym("i64"), sym("sv"), 16n, [sym("@l"), [sym("+"), sym("tc0"), 360n], 0n]],
        [sym("store"), sym("i64"), sym("sv"), 24n, [sym("@l"), [sym("+"), sym("tc0"), 376n], 0n]],
        [sym("store"), sym("i64"), sym("sv"), 32n, [sym("@l"), [sym("+"), sym("tc0"), 384n], 0n]],
        [sym("store"), sym("i64"), sym("sv"), 40n, [sym("@l"), [sym("+"), sym("tc0"), 392n], 0n]],
        [sym("@s"), [sym("+"), sym("tc0"), 122920n], 0n, [sym("ptr->i64"), sym("sv")]],
        [
          sym("if"),
          [sym("=="), [sym("@la"), sym("act"), 192n], 2n],
          [
            sym("let"),
            [[sym("kmsg"), sym("i64"), [sym("@l"), sym("act"), 112n]]],
            [sym("store"), sym("val"), [sym("i64->ptr"), sym("act")], 104n, [null]],
            [sym("@sr"), sym("act"), 112n, 0n],
            [sym("call-void"), "rt_acr_sarg_free", sym("kmsg")],
            [sym("call-void"), "rt_acr_actor_finish", 1n]
          ]
        ],
        [sym("@s"), [sym("+"), sym("tc0"), 63392n], 0n, [sym("sym-addr"), "rt_acr_actor_catch"]],
        [sym("tc-store"), sym("sandbox"), 0n],
        [
          sym("let*"),
          [
            [sym("fn"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("act")], 104n]],
            [sym("amsg"), sym("i64"), [sym("@l"), sym("act"), 112n]]
          ],
          [sym("store"), sym("val"), [sym("i64->ptr"), sym("act")], 104n, [null]],
          [
            sym("let"),
            [[sym("args"), sym("val"), [null]]],
            [
              sym("if"),
              [sym("!="), sym("amsg"), 0n],
              [
                sym("if"),
                [sym("u<="), sym("amsg"), 15n],
                [
                  sym("let"),
                  [
                    [sym("w0"), sym("i64"), sym("sw0")],
                    [sym("w1"), sym("i64"), sym("sw1")],
                    [sym("argc"), sym("i64"), [sym("and"), sym("amsg"), 3n]],
                    [sym("v0"), sym("val"), [null]]
                  ],
                  [sym("@sr"), sym("act"), 112n, 0n],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("amsg"), 4n], 0n],
                    [
                      sym("let"),
                      [[sym("p0"), sym("i64"), [sym("call"), "rt_alloc", 16n]]],
                      [
                        sym("if"),
                        [sym("=="), sym("p0"), 0n],
                        [sym("call-void"), "rt_gc_oom"],
                        [
                          sym("progn"),
                          [sym("@s"), sym("p0"), 0n, 4168n],
                          [sym("@s"), sym("p0"), 8n, sym("w0")],
                          [sym("set!"), sym("v0"), [sym("i64->val"), [sym("or"), sym("p0"), 5n]]]
                        ]
                      ]
                    ],
                    [
                      sym("set!"),
                      sym("v0"),
                      [sym("if"), [sym("=="), sym("w0"), 6n], [sym("true")], [sym("i64->val"), sym("w0")]]
                    ]
                  ],
                  [
                    sym("let"),
                    [
                      [sym("v1"), sym("val"), [null]],
                      [sym("n"), sym("i64"), [sym("if"), [sym("=="), sym("argc"), 1n], 1n, 2n]]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("n"), 2n],
                      [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("amsg"), 8n], 0n],
                        [
                          sym("let"),
                          [[sym("p1"), sym("i64"), [sym("call"), "rt_alloc", 16n]]],
                          [
                            sym("if"),
                            [sym("=="), sym("p1"), 0n],
                            [sym("call-void"), "rt_gc_oom"],
                            [
                              sym("progn"),
                              [sym("@s"), sym("p1"), 0n, 4168n],
                              [sym("@s"), sym("p1"), 8n, sym("w1")],
                              [sym("set!"), sym("v1"), [sym("i64->val"), [sym("or"), sym("p1"), 5n]]]
                            ]
                          ]
                        ],
                        [
                          sym("set!"),
                          sym("v1"),
                          [sym("if"), [sym("=="), sym("w1"), 6n], [sym("true")], [sym("i64->val"), sym("w1")]]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("=="), [sym("and"), [sym("val->i64"), sym("fn")], 7n], 4n],
                        [sym("=="), [sym("@l"), [sym("-"), [sym("val->i64"), sym("fn")], 4n], 16n], sym("n")]
                      ],
                      [
                        sym("progn"),
                        [sym("store"), sym("val"), [sym("i64->ptr"), sym("ab")], 0n, sym("v0")],
                        [sym("store"), sym("val"), [sym("i64->ptr"), sym("ab")], 8n, sym("v1")],
                        [
                          sym("let"),
                          [[sym("_r"), sym("val"), [sym("call-rt"), "rt_call_clo", sym("fn"), sym("n"), sym("ab")]]],
                          [sym("ret"), [null]]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("n"), 1n],
                      [sym("set!"), sym("args"), [sym("call"), "rt_b_cons", sym("v0"), [null]]],
                      [
                        sym("let"),
                        [[sym("tail1"), sym("val"), [sym("call"), "rt_b_cons", sym("v1"), [null]]]],
                        [sym("set!"), sym("args"), [sym("call"), "rt_b_cons", sym("v0"), sym("tail1")]]
                      ]
                    ]
                  ]
                ],
                [
                  sym("let-mv"),
                  [[sym("dec"), sym("val")], [sym("ok"), sym("i64")]],
                  [sym("call"), "rt_wire_decode", sym("amsg")],
                  [sym("@sr"), sym("act"), 112n, 0n],
                  [sym("call-void"), "rt_acr_sarg_free", sym("amsg")],
                  [sym("if"), [sym("!="), sym("ok"), 0n], [sym("set!"), sym("args"), sym("dec")]]
                ]
              ]
            ],
            [
              sym("let"),
              [[sym("_ign"), sym("val"), [sym("call-rt"), "rt_apply_list", sym("fn"), sym("args")]]],
              [sym("ret"), [null]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_actor_entry",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("call-void"), "rt_acr_finish_handoff"],
      [
        sym("let"),
        [[sym("_res"), sym("val"), [sym("call"), "rt_acr_apply_list_entry"]]],
        [sym("call-void"), "rt_acr_actor_finish", 0n],
        [sym("ret")]
      ]
    ]
  ];
}

/** Emit actor termination and deferred preemption. */
// local
function xaAcrRtSchedActorExit(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_actor_finish",
      [[sym("err_in"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [
        sym("let*"),
        [
          [sym("tc1"), sym("i64"), [sym("tc-load"), sym("base")]],
          [sym("act"), sym("i64"), [sym("@l"), [sym("+"), sym("tc1"), 122888n], 0n]]
        ],
        [
          sym("let"),
          [
            [
              sym("is_err"),
              sym("i64"),
              [
                sym("if"),
                [sym("and"), [sym("=="), sym("err_in"), 0n], [sym("!="), [sym("@la"), sym("act"), 192n], 2n]],
                0n,
                1n
              ]
            ],
            [sym("pbatch"), sym("i64"), [sym("@l"), sym("act"), 232n]]
          ],
          [
            sym("if"),
            [sym("!="), sym("pbatch"), 0n],
            [
              sym("progn"),
              [sym("@sr"), sym("act"), 224n, 0n],
              [sym("@s"), sym("act"), 232n, 0n],
              [
                sym("if"),
                [sym("!="), [sym("and"), sym("pbatch"), 1n], 0n],
                [sym("call-void"), "rt_acr_mlane_free_list", [sym("-"), sym("pbatch"), 1n]],
                [sym("call-void"), "rt_acr_msg_free", sym("pbatch")]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("@l"), [sym("+"), sym("tc1"), 63392n], 0n], 0n],
            [sym("@s"), [sym("+"), sym("tc1"), 63392n], 0n, 0n]
          ],
          [sym("@s"), [sym("+"), sym("tc1"), 122920n], 0n, 0n],
          [sym("@s"), [sym("+"), sym("tc1"), 122904n], 0n, 1n],
          [
            sym("while"),
            [sym("=="), 1n, 1n],
            [
              sym("let"),
              [[sym("node"), sym("i64"), [sym("@l"), [sym("+"), sym("tc1"), 400n], 0n]]],
              [sym("if"), [sym("=="), sym("node"), 0n], [sym("break")]],
              [sym("@s"), [sym("+"), sym("tc1"), 400n], 0n, [sym("@l"), [sym("+"), sym("node"), 33554424n], 0n]],
              [sym("sys-void"), sym("munmap"), sym("node"), 33554432n]
            ]
          ],
          [
            sym("let"),
            [[sym("sblim"), sym("i64"), [sym("tc-load"), sym("sb-stack-limit")]]],
            [
              sym("if"),
              [sym("!="), sym("sblim"), 0n],
              [
                sym("progn"),
                [sym("tc-store"), sym("sb-stack-limit"), 0n],
                [sym("sys-void"), sym("munmap"), [sym("-"), sym("sblim"), 131072n], 16777216n]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("@l"), [sym("+"), sym("tc1"), 69648n], 0n], 0n],
            [sym("call-void"), "rt_w2p_sbin_release_all", 1n],
            [
              sym("progn"),
              [
                sym("if"),
                [sym("!="), [sym("@l"), [sym("+"), sym("tc1"), 69704n], 0n], 0n],
                [sym("@s"), [sym("+"), sym("tc1"), 69704n], 0n, 0n]
              ],
              [
                sym("if"),
                [sym("!="), [sym("@l"), [sym("+"), sym("tc1"), 69712n], 0n], 0n],
                [sym("@s"), [sym("+"), sym("tc1"), 69712n], 0n, 0n]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("@l"), [sym("+"), sym("tc1"), 69720n], 0n], 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc1"), 0n],
              [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc1")],
              [sym("call-void"), "rt_w1s_fut_weak_unmap_tab", sym("tc1")]
            ]
          ],
          [
            sym("let"),
            [
              [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
              [sym("nsz"), sym("i64"), [sym("tc-load"), sym("nursery-size")]],
              [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
              [sym("oe"), sym("i64"), [sym("tc-load"), sym("old-end")]],
              [sym("ob"), sym("i64"), [sym("tc-load"), sym("old-bump")]],
              [sym("alt_s"), sym("i64"), [sym("tc-load"), sym("old-alt-start")]],
              [sym("alt_e"), sym("i64"), [sym("tc-load"), sym("old-alt-end")]],
              [sym("rb"), sym("i64"), [sym("tc-load"), sym("remset-buf")]],
              [sym("rc"), sym("i64"), [sym("tc-load"), sym("remset-cap")]]
            ],
            [sym("hp-set"), 0n],
            [sym("hl-set"), 0n],
            [sym("tc-store"), sym("nursery-start"), 0n],
            [sym("tc-store"), sym("nursery-end"), 0n],
            [sym("tc-store"), sym("nursery-size"), 0n],
            [sym("tc-store"), sym("old-start"), 0n],
            [sym("tc-store"), sym("old-end"), 0n],
            [sym("tc-store"), sym("old-bump"), 0n],
            [sym("tc-store"), sym("old-alt-start"), 0n],
            [sym("tc-store"), sym("old-alt-end"), 0n],
            [sym("tc-store"), sym("remset-buf"), 0n],
            [sym("tc-store"), sym("remset-count"), 0n],
            [sym("tc-store"), sym("remset-cap"), 0n],
            [
              sym("let*"),
              [
                [sym("base_nsz"), sym("i64"), [sym("@gla"), "acr_nursery_bytes"]],
                [sym("stk1"), sym("i64"), [sym("@l"), sym("act"), 40n]],
                [sym("ssz1"), sym("i64"), [sym("@l"), sym("act"), 48n]],
                [
                  sym("slab1"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("stk1"), 0n], [sym("!="), [sym("@gla"), "acr_slab_enabled"], 0n]],
                    1n,
                    0n
                  ]
                ],
                [
                  sym("cns"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("!="), sym("slab1"), 0n],
                    [sym("+"), [sym("+"), sym("stk1"), sym("ssz1")], 3456n],
                    [sym("+"), sym("tc1"), 123008n]
                  ]
                ],
                [sym("keep_ns"), sym("i64"), [sym("if"), [sym("=="), sym("ns"), sym("cns")], 1n, 0n]],
                [
                  sym("keep_rb"),
                  sym("i64"),
                  [sym("if"), [sym("=="), sym("rb"), [sym("+"), sym("cns"), sym("base_nsz")]], 1n, 0n]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("keep_ns"), 0n],
                [sym("@s"), [sym("+"), sym("tc1"), 122968n], 0n, sym("ns")],
                [
                  sym("progn"),
                  [sym("@s"), [sym("+"), sym("tc1"), 122968n], 0n, 0n],
                  [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("ns"), 0n], [sym(">"), sym("nsz"), 0n]],
                    [
                      sym("if"),
                      [sym("!="), sym("slab1"), 0n],
                      [
                        sym("progn"),
                        [sym("call-void"), "rt_acr_nur_free", sym("ns"), sym("nsz")],
                        [
                          sym("xadd"),
                          sym("i64"),
                          [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_grown"]],
                          0n,
                          [sym("-"), 0n, sym("nsz")]
                        ]
                      ],
                      [sym("sys-void"), sym("munmap"), sym("ns"), sym("nsz")]
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("keep_rb"), 0n],
                [sym("@s"), [sym("+"), sym("tc1"), 122976n], 0n, sym("rb")],
                [
                  sym("progn"),
                  [sym("@s"), [sym("+"), sym("tc1"), 122976n], 0n, 0n],
                  [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("rb"), 0n], [sym(">"), sym("rc"), 0n]],
                    [sym("sys-void"), sym("munmap"), sym("rb"), [sym("shl"), sym("rc"), 3n]]
                  ]
                ]
              ]
            ],
            [
              sym("let"),
              [[sym("os_split"), sym("i64"), [sym("@l"), [sym("+"), sym("tc1"), 184n], 0n]]],
              [sym("if"), [sym("!="), sym("os_split"), 0n], [sym("@s"), [sym("+"), sym("tc1"), 184n], 0n, 0n]],
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("os"), 0n], [sym("u>"), sym("oe"), sym("os")]],
                [
                  sym("if"),
                  [sym("!="), sym("os_split"), 0n],
                  [sym("sys-void"), sym("munmap"), sym("os"), [sym("-"), sym("oe"), sym("os")]],
                  [
                    sym("call-void"),
                    "rt_acr_old_free",
                    sym("os"),
                    [sym("-"), sym("oe"), sym("os")],
                    [
                      sym("if"),
                      [sym("u>="), sym("ob"), sym("os")],
                      [sym("-"), sym("ob"), sym("os")],
                      [sym("-"), sym("oe"), sym("os")]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("alt_s"), 0n],
                [sym("!="), sym("alt_s"), sym("os")],
                [sym("!="), sym("alt_s"), sym("ns")],
                [sym("u>"), sym("alt_e"), sym("alt_s")]
              ],
              [sym("sys-void"), sym("munmap"), sym("alt_s"), [sym("-"), sym("alt_e"), sym("alt_s")]]
            ]
          ],
          [
            sym("if"),
            [sym("and"), [sym("=="), sym("is_err"), 0n], [sym("=="), [sym("@la"), sym("act"), 192n], 2n]],
            [sym("set!"), sym("is_err"), 1n]
          ],
          [
            sym("@s"),
            [sym("+"), sym("tc1"), 122928n],
            0n,
            [sym("if"), [sym("=="), sym("is_err"), 0n], 3n, 4n]
          ],
          [
            sym("let*"),
            [
              [sym("w1"), sym("i64"), [sym("@l"), [sym("+"), sym("tc1"), 122896n], 0n]],
              [sym("sched_rsp"), sym("i64"), [sym("@l"), sym("w1"), 40n]],
              [sym("sched_tc"), sym("i64"), [sym("@l"), sym("w1"), 48n]]
            ],
            [
              sym("call-void"),
              "rt_acr_ctx_switch",
              [sym("+"), sym("act"), 24n],
              sym("sched_rsp"),
              sym("sched_tc")
            ]
          ],
          [sym("sys-void"), sym("exit_group"), 124n],
          [sym("ret")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_poll_slow",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [sym("act"), sym("i64"), [sym("@l"), [sym("+"), sym("tc"), 122888n], 0n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("act"), 0n],
          [sym("progn"), [sym("@s"), [sym("+"), sym("tc"), 122880n], 0n, 1125899906842624n], [sym("ret")]]
        ],
        [
          sym("if"),
          [sym(">"), [sym("@l"), [sym("+"), sym("tc"), 122904n], 0n], 0n],
          [sym("progn"), [sym("@s"), [sym("+"), sym("tc"), 122912n], 0n, 1n], [sym("ret")]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("@la"), sym("act"), 192n], 2n],
          [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_killed"]], [sym("ret")]]
        ],
        [
          sym("let*"),
          [
            [sym("w"), sym("i64"), [sym("@l"), [sym("+"), sym("tc"), 122896n], 0n]],
            [sym("sched_rsp"), sym("i64"), [sym("@l"), sym("w"), 40n]],
            [sym("sched_tc"), sym("i64"), [sym("@l"), sym("w"), 48n]]
          ],
          [sym("@s"), [sym("+"), sym("tc"), 122912n], 0n, 0n],
          [sym("@s"), [sym("+"), sym("tc"), 122928n], 0n, 1n],
          [
            sym("call-void"),
            "rt_acr_ctx_switch",
            [sym("+"), sym("act"), 24n],
            sym("sched_rsp"),
            sym("sched_tc")
          ],
          [sym("call-void"), "rt_acr_finish_handoff"],
          [sym("ret")]
        ]
      ]
    ]
  ];
}

/** Emit Linux ELF64 vDSO auxv reader and symbol resolver. */
// local
function xaAcrRtSchedVdsoElf(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_auxv_ehdr",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("apple"), [sym("ret"), 0n]],
        [sym("android"), [sym("ret"), 0n]],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [
                sym("afd"),
                sym("i64"),
                [sym("sys"), sym("openat"), -100n, [sym("val->i64"), [sym("data"), "acr_d_auxv_path"]], 524288n, 0n]
              ]
            ],
            [sym("if"), [sym("<"), sym("afd"), 0n], [sym("ret"), 0n]],
            [
              sym("let"),
              [
                [sym("ent"), sym("ptr"), [sym("alloca"), 16n]],
                [sym("got"), sym("i64"), 0n],
                [sym("ehdr"), sym("i64"), 0n]
              ],
              [
                sym("while"),
                [sym("<"), sym("got"), 16n],
                [
                  sym("let"),
                  [
                    [
                      sym("nr"),
                      sym("i64"),
                      [
                        sym("sys"),
                        sym("read"),
                        sym("afd"),
                        [sym("+"), [sym("ptr->i64"), sym("ent")], sym("got")],
                        [sym("-"), 16n, sym("got")]
                      ]
                    ]
                  ],
                  [sym("if"), [sym("=="), sym("nr"), -4n], [sym("continue")]],
                  [sym("if"), [sym("<="), sym("nr"), 0n], [sym("break")]],
                  [sym("set!"), sym("got"), [sym("+"), sym("got"), sym("nr")]],
                  [
                    sym("if"),
                    [sym("=="), sym("got"), 16n],
                    [
                      sym("let"),
                      [[sym("at"), sym("i64"), [sym("load"), sym("i64"), sym("ent"), 0n]]],
                      [
                        sym("if"),
                        [sym("=="), sym("at"), 33n],
                        [sym("set!"), sym("ehdr"), [sym("load"), sym("i64"), sym("ent"), 8n]]
                      ],
                      [
                        sym("if"),
                        [sym("and"), [sym("!="), sym("at"), 0n], [sym("!="), sym("at"), 33n]],
                        [sym("set!"), sym("got"), 0n]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("sys-void"), sym("close"), sym("afd")],
              [sym("ret"), sym("ehdr")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_vdso_cstr_eq",
      [[sym("a"), sym("i64")], [sym("b"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("i"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("i"), 64n],
          [
            sym("let"),
            [
              [
                sym("ca"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("a")], sym("i")]]
              ],
              [
                sym("cb"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("b")], sym("i")]]
              ]
            ],
            [sym("if"), [sym("!="), sym("ca"), sym("cb")], [sym("ret"), 0n]],
            [sym("if"), [sym("=="), sym("ca"), 0n], [sym("ret"), 1n]],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_vdso_gnu_nsyms",
      [[sym("gh"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("gp"), sym("ptr"), [sym("i64->ptr"), sym("gh")]],
          [
            sym("nb"),
            sym("i64"),
            [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("gp"), 0n]], 4294967295n]
          ],
          [
            sym("symoff"),
            sym("i64"),
            [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("gp"), 4n]], 4294967295n]
          ],
          [
            sym("bsz"),
            sym("i64"),
            [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("gp"), 8n]], 4294967295n]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("nb"), 0n], [sym(">"), sym("nb"), 4096n], [sym(">"), sym("bsz"), 4096n]],
          [sym("ret"), 0n]
        ],
        [
          sym("let"),
          [
            [sym("buckets"), sym("i64"), [sym("+"), [sym("+"), sym("gh"), 16n], [sym("shl"), sym("bsz"), 3n]]],
            [sym("max_s"), sym("i64"), 0n],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("nb")],
            [
              sym("let"),
              [
                [
                  sym("b"),
                  sym("i64"),
                  [
                    sym("and"),
                    [
                      sym("zext"),
                      sym("i64"),
                      [sym("load"), sym("i32"), [sym("i64->ptr"), sym("buckets")], [sym("shl"), sym("i"), 2n]]
                    ],
                    4294967295n
                  ]
                ]
              ],
              [sym("if"), [sym(">"), sym("b"), sym("max_s")], [sym("set!"), sym("max_s"), sym("b")]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("if"), [sym("<"), sym("max_s"), sym("symoff")], [sym("ret"), sym("symoff")]],
          [
            sym("let"),
            [
              [sym("chains"), sym("i64"), [sym("+"), sym("buckets"), [sym("shl"), sym("nb"), 2n]]],
              [sym("cur"), sym("i64"), sym("max_s")],
              [sym("guard"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("guard"), 1024n],
              [
                sym("let"),
                [
                  [
                    sym("cv"),
                    sym("i64"),
                    [
                      sym("and"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [
                          sym("load"),
                          sym("i32"),
                          [sym("i64->ptr"), sym("chains")],
                          [sym("shl"), [sym("-"), sym("cur"), sym("symoff")], 2n]
                        ]
                      ],
                      4294967295n
                    ]
                  ]
                ],
                [sym("if"), [sym("!="), [sym("and"), sym("cv"), 1n], 0n], [sym("ret"), [sym("+"), sym("cur"), 1n]]],
                [sym("set!"), sym("cur"), [sym("+"), sym("cur"), 1n]],
                [sym("set!"), sym("guard"), [sym("+"), sym("guard"), 1n]]
              ]
            ],
            [sym("ret"), 0n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_vdso_lookup",
      [[sym("base"), sym("i64")], [sym("target"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("=="), sym("base"), 0n], [sym("ret"), 0n]],
      [
        sym("let"),
        [[sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("base")]]],
        [
          sym("if"),
          [
            sym("!="),
            [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 0n]], 4294967295n],
            1179403647n
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), 4n]], 2n],
            [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), 5n]], 1n]
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("let"),
          [
            [sym("phoff"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 32n]],
            [
              sym("phent"),
              sym("i64"),
              [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("bp"), 54n]], 65535n]
            ],
            [
              sym("phnum"),
              sym("i64"),
              [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("bp"), 56n]], 65535n]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), sym("phoff"), 0n],
              [sym("<"), sym("phent"), 56n],
              [sym("=="), sym("phnum"), 0n],
              [sym(">"), sym("phnum"), 64n]
            ],
            [sym("ret"), 0n]
          ],
          [
            sym("let"),
            [
              [sym("load_bias"), sym("i64"), 0n],
              [sym("has_load"), sym("i64"), 0n],
              [sym("dyn_va"), sym("i64"), 0n],
              [sym("has_dyn"), sym("i64"), 0n],
              [sym("i"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("phnum")],
              [
                sym("let*"),
                [
                  [
                    sym("ph"),
                    sym("ptr"),
                    [
                      sym("i64->ptr"),
                      [sym("+"), [sym("+"), sym("base"), sym("phoff")], [sym("*"), sym("i"), sym("phent")]]
                    ]
                  ],
                  [
                    sym("pt"),
                    sym("i64"),
                    [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("ph"), 0n]], 4294967295n]
                  ],
                  [sym("po"), sym("i64"), [sym("load"), sym("i64"), sym("ph"), 8n]],
                  [sym("pva"), sym("i64"), [sym("load"), sym("i64"), sym("ph"), 16n]]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("=="), sym("pt"), 1n], [sym("=="), sym("has_load"), 0n]],
                  [
                    sym("progn"),
                    [sym("set!"), sym("load_bias"), [sym("-"), [sym("+"), sym("base"), sym("po")], sym("pva")]],
                    [sym("set!"), sym("has_load"), 1n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("pt"), 2n],
                  [sym("progn"), [sym("set!"), sym("dyn_va"), sym("pva")], [sym("set!"), sym("has_dyn"), 1n]]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("has_load"), 0n], [sym("=="), sym("has_dyn"), 0n]],
              [sym("ret"), 0n]
            ],
            [
              sym("let"),
              [
                [sym("dyn"), sym("i64"), [sym("+"), sym("load_bias"), sym("dyn_va")]],
                [sym("strtab"), sym("i64"), 0n],
                [sym("symtab"), sym("i64"), 0n],
                [sym("sysv_h"), sym("i64"), 0n],
                [sym("gnu_h"), sym("i64"), 0n],
                [sym("di"), sym("i64"), 0n]
              ],
              [
                sym("while"),
                [sym("<"), sym("di"), 256n],
                [
                  sym("let"),
                  [
                    [sym("tag"), sym("i64"), [sym("@l"), [sym("+"), sym("dyn"), [sym("shl"), sym("di"), 4n]], 0n]],
                    [sym("dv"), sym("i64"), [sym("@l"), [sym("+"), sym("dyn"), [sym("shl"), sym("di"), 4n]], 8n]]
                  ],
                  [sym("if"), [sym("=="), sym("tag"), 0n], [sym("break")]],
                  [
                    sym("if"),
                    [sym("=="), sym("tag"), 5n],
                    [sym("set!"), sym("strtab"), [sym("+"), sym("load_bias"), sym("dv")]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("tag"), 6n],
                    [sym("set!"), sym("symtab"), [sym("+"), sym("load_bias"), sym("dv")]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("tag"), 4n],
                    [sym("set!"), sym("sysv_h"), [sym("+"), sym("load_bias"), sym("dv")]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("tag"), 1879047925n],
                    [sym("set!"), sym("gnu_h"), [sym("+"), sym("load_bias"), sym("dv")]]
                  ]
                ],
                [sym("set!"), sym("di"), [sym("+"), sym("di"), 1n]]
              ],
              [
                sym("if"),
                [sym("or"), [sym("=="), sym("strtab"), 0n], [sym("=="), sym("symtab"), 0n]],
                [sym("ret"), 0n]
              ],
              [
                sym("let"),
                [
                  [
                    sym("nsyms"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("!="), sym("sysv_h"), 0n],
                      [
                        sym("and"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("sysv_h")], 4n]],
                        4294967295n
                      ],
                      [sym("if"), [sym("!="), sym("gnu_h"), 0n], [sym("call"), "rt_acr_vdso_gnu_nsyms", sym("gnu_h")], 0n]
                    ]
                  ],
                  [sym("si"), sym("i64"), 1n]
                ],
                [
                  sym("if"),
                  [sym("or"), [sym("<="), sym("nsyms"), 1n], [sym(">"), sym("nsyms"), 1024n]],
                  [sym("ret"), 0n]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("si"), sym("nsyms")],
                  [
                    sym("let*"),
                    [
                      [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("symtab"), [sym("*"), sym("si"), 24n]]]],
                      [
                        sym("sname"),
                        sym("i64"),
                        [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("sp"), 0n]], 4294967295n]
                      ],
                      [sym("sinfo"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), 4n]]],
                      [
                        sym("shndx"),
                        sym("i64"),
                        [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("sp"), 6n]], 65535n]
                      ],
                      [sym("sval"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8n]],
                      [sym("stype"), sym("i64"), [sym("and"), sym("sinfo"), 15n]]
                    ],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("!="), sym("shndx"), 0n],
                        [sym("!="), sym("sval"), 0n],
                        [sym("or"), [sym("=="), sym("stype"), 2n], [sym("=="), sym("stype"), 0n]]
                      ],
                      [
                        sym("if"),
                        [
                          sym("!="),
                          [sym("call"), "rt_acr_vdso_cstr_eq", [sym("+"), sym("strtab"), sym("sname")], sym("target")],
                          0n
                        ],
                        [sym("ret"), [sym("+"), sym("load_bias"), sym("sval")]]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("si"), [sym("+"), sym("si"), 1n]]
                ],
                [sym("ret"), 0n]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit Linux vDSO clock_gettime initialization and fast monotonic nanosecond reader. */
// local
function xaAcrRtSchedVdsoClock(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_vdso_init",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("apple"), [sym("ret")]],
        [sym("android"), [sym("ret")]],
        [
          sym("portable"),
          [
            sym("if"),
            [
              sym("!="),
              [
                sym("call"),
                "rt_acr_parse_env_u64",
                [sym("val->i64"), [sym("data"), "acr_d_env_no_vdso"]],
                18n,
                0n,
                0n,
                1n
              ],
              0n
            ],
            [sym("ret")]
          ],
          [
            sym("let"),
            [[sym("ehdr"), sym("i64"), [sym("call"), "rt_acr_auxv_ehdr"]]],
            [sym("if"), [sym("=="), sym("ehdr"), 0n], [sym("ret")]],
            [
              sym("let*"),
              [
                [
                  sym("tname"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("=="), [sym("arch-id")], 1n],
                    [sym("val->i64"), [sym("data"), "acr_d_vdso_sym_a64"]],
                    [sym("val->i64"), [sym("data"), "acr_d_vdso_sym_x64"]]
                  ]
                ],
                [sym("fn"), sym("i64"), [sym("call"), "rt_acr_vdso_lookup", sym("ehdr"), sym("tname")]]
              ],
              [
                sym("if"),
                [sym("!="), sym("fn"), 0n],
                [
                  sym("let"),
                  [[sym("clo"), sym("i64"), [sym("sym-addr"), "acr_vdso_clock_clo"]]],
                  [sym("@s"), sym("clo"), 0n, 8224n],
                  [sym("@s"), sym("clo"), 16n, 2n],
                  [sym("@s"), sym("clo"), 24n, 0n],
                  [sym("@sr"), sym("clo"), 8n, sym("fn")],
                  [sym("@gsr"), "acr_vdso_clock_fn", sym("fn")]
                ]
              ]
            ]
          ],
          [sym("ret")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_now_ns",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("apple"), [sym("tailcall"), "rt_w1s_now_ns"]],
        [sym("android"), [sym("tailcall"), "rt_w1s_now_ns"]],
        [
          sym("portable"),
          [
            sym("let"),
            [[sym("fn"), sym("i64"), [sym("@gla"), "acr_vdso_clock_fn"]]],
            [
              sym("if"),
              [sym("!="), sym("fn"), 0n],
              [
                sym("let*"),
                [
                  [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
                  [
                    sym("rc"),
                    sym("i64"),
                    [
                      sym("val->i64"),
                      [
                        sym("call-clo"),
                        [sym("i64->val"), [sym("or"), [sym("sym-addr"), "acr_vdso_clock_clo"], 4n]],
                        [sym("i64->val"), 1n],
                        [sym("i64->val"), sym("ts_i")]
                      ]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), sym("rc"), 4294967295n], 0n],
                  [
                    sym("ret"),
                    [sym("+"), [sym("*"), [sym("@l"), sym("ts_i"), 0n], 1000000000n], [sym("@l"), sym("ts_i"), 8n]]
                  ]
                ]
              ]
            ],
            [sym("tailcall"), "rt_w1s_now_ns"]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_sys_time_ns",
      null,
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 1n],
      [
        sym("let"),
        [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
        [sym("if"), [sym("<"), sym("now"), 0n], [sym("ret"), [sym("fix-word"), 0n]]],
        [
          sym("if"),
          [sym("=="), [sym("sar"), [sym("shl"), sym("now"), 3n], 3n], sym("now")],
          [sym("ret"), [sym("fix-word"), [sym("shl"), sym("now"), 3n]]]
        ],
        [sym("ret"), [sym("call-rt"), "rt_u64_to_val", sym("now")]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_wall_sec",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [[sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]],
            [sym("@s"), sym("ts_i"), 0n, 0n],
            [sym("@s"), sym("ts_i"), 8n, 0n],
            [sym("if"), [sym("<"), [sym("sys"), sym("clock_gettime"), 0n, sym("ts_i")], 0n], [sym("ret"), -1n]],
            [sym("ret"), [sym("@l"), sym("ts_i"), 0n]]
          ]
        ],
        [
          sym("android"),
          [
            sym("let"),
            [[sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]],
            [sym("@s"), sym("ts_i"), 0n, 0n],
            [sym("@s"), sym("ts_i"), 8n, 0n],
            [sym("if"), [sym("<"), [sym("sys"), sym("clock_gettime"), 0n, sym("ts_i")], 0n], [sym("ret"), -1n]],
            [sym("ret"), [sym("@l"), sym("ts_i"), 0n]]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [sym("fn"), sym("i64"), [sym("@gla"), "acr_vdso_clock_fn"]],
              [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]
            ],
            [sym("@s"), sym("ts_i"), 0n, 0n],
            [sym("@s"), sym("ts_i"), 8n, 0n],
            [
              sym("if"),
              [sym("!="), sym("fn"), 0n],
              [
                sym("let"),
                [
                  [
                    sym("rc"),
                    sym("i64"),
                    [
                      sym("val->i64"),
                      [
                        sym("call-clo"),
                        [sym("i64->val"), [sym("or"), [sym("sym-addr"), "acr_vdso_clock_clo"], 4n]],
                        [sym("i64->val"), 0n],
                        [sym("i64->val"), sym("ts_i")]
                      ]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), sym("rc"), 4294967295n], 0n],
                  [sym("ret"), [sym("@l"), sym("ts_i"), 0n]]
                ]
              ]
            ],
            [sym("if"), [sym("<"), [sym("sys"), sym("clock_gettime"), 0n, sym("ts_i")], 0n], [sym("ret"), -1n]],
            [sym("ret"), [sym("@l"), sym("ts_i"), 0n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_sys_wall_seconds",
      null,
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 1n],
      [
        sym("let"),
        [[sym("sec"), sym("i64"), [sym("call"), "rt_acr_wall_sec"]]],
        [
          sym("if"),
          [
            sym("and"),
            [sym(">="), sym("sec"), 0n],
            [sym("=="), [sym("sar"), [sym("shl"), sym("sec"), 3n], 3n], sym("sec")]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), sym("sec"), 3n]]]
        ],
        [sym("ret"), [sym("fix-word"), -8n]]
      ]
    ]
  ];
}

/** Emit the GC-free restore of a stack-detached actor's pid/pair-only parked heap (a copy plus a linear root rebase). */
// local
function xaAcrRtSchedParkDirect(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_rebase_range",
      [
        [sym("s"), sym("i64")],
        [sym("e"), sym("i64")],
        [sym("hb"), sym("i64")],
        [sym("hlen"), sym("i64")],
        [sym("delta"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("p"), sym("i64"), sym("s")]],
        [
          sym("while"),
          [sym("u<"), sym("p"), sym("e")],
          [
            sym("let"),
            [[sym("v"), sym("i64"), [sym("@l"), sym("p"), 0n]]],
            [
              sym("if"),
              [
                sym("and"),
                [sym("u<"), [sym("-"), sym("v"), sym("hb")], sym("hlen")],
                [sym("u<"), [sym("-"), [sym("and"), sym("v"), 7n], 1n], 6n]
              ],
              [sym("@s"), sym("p"), 0n, [sym("+"), sym("v"), sym("delta")]]
            ]
          ],
          [sym("set!"), sym("p"), [sym("+"), sym("p"), 8n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_count_range",
      [[sym("s"), sym("i64")], [sym("e"), sym("i64")], [sym("hb"), sym("i64")], [sym("hlen"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("p"), sym("i64"), sym("s")], [sym("n"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("u<"), sym("p"), sym("e")],
          [
            sym("let"),
            [[sym("v"), sym("i64"), [sym("@l"), sym("p"), 0n]]],
            [
              sym("if"),
              [
                sym("and"),
                [sym("u<"), [sym("-"), sym("v"), sym("hb")], sym("hlen")],
                [sym("u<"), [sym("-"), [sym("and"), sym("v"), 7n], 1n], 6n]
              ],
              [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
            ]
          ],
          [sym("set!"), sym("p"), [sym("+"), sym("p"), 8n]]
        ],
        [sym("ret"), sym("n")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_rebase_pairs",
      [
        [sym("q"), sym("i64")],
        [sym("e"), sym("i64")],
        [sym("hb"), sym("i64")],
        [sym("hlen"), sym("i64")],
        [sym("delta"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("while"),
        [sym("u<"), sym("q"), sym("e")],
        [
          sym("if"),
          [sym("=="), [sym("@l"), sym("q"), 0n], 6152n],
          [
            sym("let"),
            [
              [sym("a"), sym("i64"), [sym("@l"), sym("q"), 8n]],
              [sym("d"), sym("i64"), [sym("@l"), sym("q"), 16n]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("u<"), [sym("-"), sym("a"), sym("hb")], sym("hlen")],
                [sym("u<"), [sym("-"), [sym("and"), sym("a"), 7n], 1n], 6n]
              ],
              [sym("@s"), sym("q"), 8n, [sym("+"), sym("a"), sym("delta")]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("u<"), [sym("-"), sym("d"), sym("hb")], sym("hlen")],
                [sym("u<"), [sym("-"), [sym("and"), sym("d"), 7n], 1n], 6n]
              ],
              [sym("@s"), sym("q"), 16n, [sym("+"), sym("d"), sym("delta")]]
            ],
            [sym("set!"), sym("q"), [sym("+"), sym("q"), 24n]]
          ],
          [sym("set!"), sym("q"), [sym("+"), sym("q"), 16n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_park_heap_direct",
      [
        [sym("tc"), sym("i64")],
        [sym("blk"), sym("i64")],
        [sym("srsp"), sym("i64")],
        [sym("ns"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("hlen"), sym("i64"), [sym("@l"), sym("blk"), 16n]],
          [sym("hb"), sym("i64"), [sym("+"), sym("blk"), 64n]],
          [sym("pairs"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<="), sym("hlen"), 0n],
            [sym(">"), sym("hlen"), 1024n],
            [sym("!="), [sym("and"), sym("hlen"), 7n], 0n]
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("let"),
          [[sym("p"), sym("i64"), sym("hb")]],
          [
            sym("while"),
            [sym("u<"), sym("p"), [sym("+"), sym("hb"), sym("hlen")]],
            [
              sym("let"),
              [[sym("h"), sym("i64"), [sym("@l"), sym("p"), 0n]]],
              [
                sym("if"),
                [sym("=="), sym("h"), 4168n],
                [sym("set!"), sym("p"), [sym("+"), sym("p"), 16n]],
                [
                  sym("if"),
                  [sym("=="), sym("h"), 6152n],
                  [sym("progn"), [sym("set!"), sym("p"), [sym("+"), sym("p"), 24n]], [sym("set!"), sym("pairs"), 1n]],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [sym("!="), [sym("@gl"), "acr_wake_stats"], 1n],
                      [sym("call-void"), "rt_acr_wake_stat_fb"]
                    ],
                    [sym("ret"), 0n]
                  ]
                ]
              ]
            ]
          ],
          [sym("if"), [sym("!="), sym("p"), [sym("+"), sym("hb"), sym("hlen")]], [sym("ret"), 0n]]
        ],
        [
          sym("let"),
          [[sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("tc")]]],
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 40n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 64n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 72n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 96n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 104n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 112n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 128n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 200n], 0n],
              [sym("=="), [sym("load"), sym("i64"), sym("tp"), 272n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 280n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 320n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 400n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 480n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 65496n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 69648n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 69720n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 70056n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 73696n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 73704n], 0n]
            ],
            [sym("ret"), 0n]
          ]
        ],
        [sym("memcpy"), [sym("i64->ptr"), sym("ns")], [sym("i64->ptr"), sym("hb")], sym("hlen")],
        [
          sym("let*"),
          [
            [sym("delta"), sym("i64"), [sym("-"), sym("ns"), sym("hb")]],
            [sym("x64"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 0n], 1n, 0n]],
            [sym("rs"), sym("i64"), [sym("+"), sym("srsp"), [sym("if"), [sym("!="), sym("x64"), 0n], 0n, 16n]]],
            [
              sym("fp"),
              sym("i64"),
              [sym("@l"), [sym("+"), sym("srsp"), [sym("if"), [sym("!="), sym("x64"), 0n], 40n, 0n]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("@gl"), "acr_wake_stats"], 1n],
            [
              sym("call-void"),
              "rt_acr_wake_stat_ok",
              sym("tc"),
              sym("srsp"),
              sym("hb"),
              sym("hlen"),
              sym("pairs")
            ]
          ],
          [
            sym("call-void"),
            "rt_acr_rebase_range",
            sym("rs"),
            [sym("+"), sym("rs"), [sym("if"), [sym("!="), sym("x64"), 0n], 16n, 32n]],
            sym("hb"),
            sym("hlen"),
            sym("delta")
          ],
          [
            sym("if"),
            [sym("!="), sym("x64"), 0n],
            [
              sym("call-void"),
              "rt_acr_rebase_range",
              [sym("+"), sym("srsp"), 32n],
              [sym("+"), sym("srsp"), 40n],
              sym("hb"),
              sym("hlen"),
              sym("delta")
            ]
          ],
          [
            sym("while"),
            [sym("and"), [sym("!="), sym("fp"), 0n], [sym("=="), [sym("and"), sym("fp"), 7n], 0n]],
            [
              sym("let"),
              [[sym("n"), sym("i64"), [sym("@l"), [sym("-"), sym("fp"), 8n], 0n]]],
              [
                sym("if"),
                [sym("and"), [sym(">"), sym("n"), 0n], [sym("<"), sym("n"), 65536n]],
                [
                  sym("call-void"),
                  "rt_acr_rebase_range",
                  [sym("-"), sym("fp"), [sym("shl"), [sym("+"), sym("n"), 1n], 3n]],
                  [sym("-"), sym("fp"), 8n],
                  sym("hb"),
                  sym("hlen"),
                  sym("delta")
                ]
              ]
            ],
            [sym("set!"), sym("fp"), [sym("@l"), sym("fp"), 0n]]
          ],
          [
            sym("call-void"),
            "rt_acr_rebase_range",
            [sym("+"), sym("tc"), 232n],
            [sym("+"), sym("tc"), 264n],
            sym("hb"),
            sym("hlen"),
            sym("delta")
          ],
          [
            sym("call-void"),
            "rt_acr_rebase_range",
            [sym("+"), sym("tc"), 65480n],
            [sym("+"), sym("tc"), 65488n],
            sym("hb"),
            sym("hlen"),
            sym("delta")
          ],
          [
            sym("call-void"),
            "rt_acr_rebase_range",
            [sym("+"), sym("tc"), 69744n],
            [sym("+"), sym("tc"), 69800n],
            sym("hb"),
            sym("hlen"),
            sym("delta")
          ],
          [
            sym("if"),
            [sym("!="), sym("pairs"), 0n],
            [
              sym("call-void"),
              "rt_acr_rebase_pairs",
              sym("ns"),
              [sym("+"), sym("ns"), sym("hlen")],
              sym("hb"),
              sym("hlen"),
              sym("delta")
            ]
          ],
          [sym("memset"), [sym("i64->ptr"), sym("hb")], [sym("trunc"), sym("i8"), 0n], sym("hlen")],
          [sym("ret"), 1n]
        ]
      ]
    ]
  ];
}

/** Emit the locked spill of native main's fan-in lane into its queue and main's own lane batch. */
// local
function xaAcrRtSchedMlaneDrain(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_mbox_append_imm_locked",
      [[sym("act"), sym("i64")], [sym("w"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tl"), sym("i64"), [sym("@l"), sym("act"), 80n]],
          [
            sym("wi"),
            sym("i64"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("tl"), 0n],
                [sym("!="), [sym("and"), [sym("@l"), sym("tl"), 16n], [sym("shl"), 1n, 59n]], 0n]
              ],
              [sym("@l"), sym("tl"), 32n],
              256n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("<"), sym("wi"), 256n],
          [
            sym("progn"),
            [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("tl")], sym("wi"), 8n, 40n, sym("w")],
            [sym("@s"), sym("tl"), 32n, [sym("+"), sym("wi"), 1n]],
            [sym("ret"), 1n]
          ]
        ],
        [
          sym("let"),
          [[sym("msg"), sym("i64"), [sym("call"), "rt_acr_msg_alloc"]]],
          [sym("if"), [sym("=="), sym("msg"), 0n], [sym("ret"), 0n]],
          [sym("@s"), sym("msg"), 0n, 0n],
          [sym("@s"), sym("msg"), 16n, [sym("shl"), 1n, 59n]],
          [sym("@s"), sym("msg"), 24n, 0n],
          [sym("@s"), sym("msg"), 32n, 1n],
          [sym("@s"), sym("msg"), 40n, sym("w")],
          [
            sym("if"),
            [sym("=="), sym("tl"), 0n],
            [sym("@s"), sym("act"), 72n, sym("msg")],
            [sym("@s"), sym("tl"), 0n, sym("msg")]
          ],
          [sym("@s"), sym("act"), 80n, sym("msg")],
          [sym("ret"), 1n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_mlane_append_chain",
      [[sym("act"), sym("i64")], [sym("first"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("p"), sym("i64"), sym("first")], [sym("last"), sym("i64"), 0n], [sym("k"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("!="), sym("p"), 0n],
          [
            sym("if"),
            [
              sym("=="),
              [sym("call"), "rt_acr_mbox_append_imm_locked", sym("act"), [sym("@l"), sym("p"), 8n]],
              0n
            ],
            [sym("break")]
          ],
          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]],
          [sym("set!"), sym("last"), sym("p")],
          [sym("set!"), sym("p"), [sym("@l"), sym("p"), 0n]]
        ],
        [sym("@s"), sym("act"), 168n, [sym("+"), [sym("@l"), sym("act"), 168n], sym("k")]],
        [
          sym("if"),
          [sym("!="), sym("last"), 0n],
          [sym("call-void"), "rt_acr_mlane_free_chain", sym("first"), sym("last")]
        ],
        [sym("ret"), sym("p")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_mlane_reverse",
      [[sym("c"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("prev"), sym("i64"), 0n], [sym("p"), sym("i64"), [sym("and"), sym("c"), 281474976710655n]]],
        [
          sym("while"),
          [sym("!="), sym("p"), 0n],
          [
            sym("let"),
            [[sym("nx"), sym("i64"), [sym("@l"), sym("p"), 0n]]],
            [sym("@s"), sym("p"), 0n, sym("prev")],
            [sym("set!"), sym("prev"), sym("p")],
            [sym("set!"), sym("p"), sym("nx")]
          ]
        ],
        [sym("ret"), sym("prev")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_mlane_spill_locked",
      [[sym("act"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("ovp"), sym("i64"), [sym("sym-addr"), "acr_mlane_ovf"]],
          [sym("mlen0"), sym("i64"), [sym("@l"), sym("act"), 168n]],
          [
            sym("r"),
            sym("i64"),
            [sym("call"), "rt_acr_mlane_append_chain", sym("act"), [sym("@l"), sym("ovp"), 0n]]
          ]
        ],
        [sym("@sr"), sym("ovp"), 0n, sym("r")],
        [
          sym("if"),
          [sym("=="), sym("r"), 0n],
          [
            sym("let"),
            [
              [
                sym("c"),
                sym("i64"),
                [sym("xchg"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_mlane_head"]], 0n, 0n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("c"), 0n],
              [
                sym("let"),
                [
                  [
                    sym("r2"),
                    sym("i64"),
                    [
                      sym("call"),
                      "rt_acr_mlane_append_chain",
                      sym("act"),
                      [sym("call"), "rt_acr_mlane_reverse", sym("c")]
                    ]
                  ]
                ],
                [sym("@sr"), sym("ovp"), 0n, sym("r2")]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), sym("mlen0"), 0n],
            [
              sym("or"),
              [sym("!="), [sym("@l"), sym("act"), 168n], 0n],
              [sym("!="), [sym("@la"), sym("ovp"), 0n], 0n]
            ]
          ],
          [
            sym("progn"),
            [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("act")], 152n, 1n],
            [
              sym("if"),
              [sym("!="), [sym("@la"), sym("act"), 120n], 0n],
              [sym("sys-void"), sym("futex"), [sym("+"), sym("act"), 152n], 129n, 1n, 0n, 0n, 0n]
            ]
          ]
        ],
        [sym("ret"), [sym("if"), [sym("!="), [sym("@l"), sym("ovp"), 0n], 0n], -2n, 0n]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_mlane_take_locked",
      [[sym("act"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("ovp"), sym("i64"), [sym("sym-addr"), "acr_mlane_ovf"]],
          [sym("f"), sym("i64"), [sym("@l"), sym("ovp"), 0n]],
          [sym("cnt"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("=="), sym("f"), 0n],
          [
            sym("let"),
            [[sym("hp"), sym("i64"), [sym("sym-addr"), "acr_mlane_head"]]],
            [sym("if"), [sym("=="), [sym("@la"), sym("hp"), 0n], 0n], [sym("ret"), 0n]],
            [
              sym("let"),
              [[sym("c"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0n, 0n]]],
              [sym("set!"), sym("cnt"), [sym("shr"), sym("c"), 48n]],
              [sym("set!"), sym("f"), [sym("call"), "rt_acr_mlane_reverse", sym("c")]]
            ]
          ],
          [
            sym("let"),
            [[sym("p"), sym("i64"), sym("f")]],
            [sym("@unspin"), sym("ovp")],
            [
              sym("while"),
              [sym("!="), sym("p"), 0n],
              [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1n]],
              [sym("set!"), sym("p"), [sym("@l"), sym("p"), 0n]]
            ]
          ]
        ],
        [sym("@sr"), sym("act"), 224n, sym("cnt")],
        [sym("@gs"), "acr_mlane_pfirst", sym("f")],
        [sym("@gs"), "acr_mlane_pcur", sym("f")],
        [sym("ret"), 1n]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_mlane_pop",
      [[sym("act"), sym("i64")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("cp"), sym("i64"), [sym("sym-addr"), "acr_mlane_pcur"]],
          [sym("c"), sym("i64"), [sym("@l"), sym("cp"), 0n]]
        ],
        [sym("if"), [sym("=="), sym("c"), 0n], [sym("ret"), 0n, 0n]],
        [
          sym("let"),
          [
            [sym("w"), sym("i64"), [sym("@l"), sym("c"), 8n]],
            [sym("nx"), sym("i64"), [sym("@l"), sym("c"), 0n]]
          ],
          [sym("@s"), sym("cp"), 0n, sym("nx")],
          [
            sym("if"),
            [sym("=="), sym("nx"), 0n],
            [
              sym("let"),
              [[sym("fp"), sym("i64"), [sym("sym-addr"), "acr_mlane_pfirst"]]],
              [sym("@sr"), sym("act"), 224n, 0n],
              [sym("call-void"), "rt_acr_mlane_free_chain", [sym("@l"), sym("fp"), 0n], sym("c")],
              [sym("@s"), sym("fp"), 0n, 0n]
            ],
            [sym("@sr"), sym("act"), 224n, [sym("-"), [sym("@l"), sym("act"), 224n], 1n]]
          ],
          [sym("ret"), sym("w"), 1n]
        ]
      ]
    ]
  ];
}

/**
 * Emit the template-delta codec of stack-detached parked images: actors parked at one code point share almost every
 * TC and stack word, so a block keeps only the words that differ from a per-worker template of the same shape.
 */
// local
function xaAcrRtSchedDimg(): unknown {
  return [...xaAcrLinksStplAlloc(), [sym("routine"), "rt_acr_stpl_fill", [[true, sym("i64")], [sym("p"), sym("i64")], [sym("n"), sym("i64")], [sym("bit0"), sym("i64")], [sym("otop"), sym("i64")], [sym("act"), sym("i64")]], sym("->"), null, [sym("attrs"), sym("noguard")], [sym("let"), [[sym("i"), sym("i64"), 0n]], [sym("while"), [sym("<"), sym("i"), sym("n")], [sym("let*"), [[sym("idx"), sym("i64"), [sym("+"), sym("bit0"), sym("i")]], [sym("wo"), sym("i64"), [sym("+"), true, [sym("shl"), [sym("shr"), sym("idx"), 6n], 3n]]], [sym("bit"), sym("i64"), [sym("shl"), 1n, [sym("and"), sym("idx"), 63n]]], [sym("v"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("p")], sym("i"), 8n, 0n]], [sym("dt"), sym("i64"), [sym("-"), sym("v"), sym("otop")]]], [sym("if"), [sym("u<"), [sym("+"), sym("dt"), 1048576n], 2097152n], [sym("progn"), [sym("@s"), sym("wo"), 32n, [sym("or"), [sym("@l"), sym("wo"), 32n], sym("bit")]], [sym("storex"), sym("i64"), [sym("i64->ptr"), true], sym("idx"), 8n, 176n, sym("dt")]], [sym("if"), [sym("u<"), [sym("-"), sym("v"), sym("act")], 256n], [sym("progn"), [sym("@s"), sym("wo"), 80n, [sym("or"), [sym("@l"), sym("wo"), 80n], sym("bit")]], [sym("storex"), sym("i64"), [sym("i64->ptr"), true], sym("idx"), 8n, 176n, [sym("-"), sym("v"), sym("act")]]], [sym("progn"), [sym("if"), [sym("!="), sym("v"), 0n], [sym("@s"), sym("wo"), 128n, [sym("or"), [sym("@l"), sym("wo"), 128n], sym("bit")]]], [sym("storex"), sym("i64"), [sym("i64->ptr"), true], sym("idx"), 8n, 176n, sym("v")]]]]], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]]]], [sym("routine"), "rt_acr_stpl_new", [[sym("tc"), sym("i64")], [sym("srsp"), sym("i64")], [sym("used"), sym("i64")], [sym("otop"), sym("i64")], [sym("act"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("let*"), [[sym("nw"), sym("i64"), [sym("+"), 110n, [sym("shr"), sym("used"), 3n]]], [true, sym("i64"), [sym("call"), "rt_acr_stpl_alloc", [sym("+"), 176n, [sym("shl"), sym("nw"), 3n]]]]], [sym("if"), [sym("=="), true, 0n], [sym("ret"), 0n]], [sym("@s"), true, 0n, sym("used")], [sym("@s"), true, 8n, sym("nw")], [sym("call-void"), "rt_acr_stpl_fill", true, [sym("+"), sym("tc"), 122880n], 14n, 0n, sym("otop"), sym("act")], [sym("call-void"), "rt_acr_stpl_fill", true, [sym("+"), sym("tc"), 8n], 63n, 14n, sym("otop"), sym("act")], [sym("call-void"), "rt_acr_stpl_fill", true, [sym("+"), sym("tc"), 63392n], 4n, 77n, sym("otop"), sym("act")], [sym("call-void"), "rt_acr_stpl_fill", true, [sym("+"), sym("tc"), 65472n], 8n, 81n, sym("otop"), sym("act")], [sym("call-void"), "rt_acr_stpl_fill", true, [sym("+"), sym("tc"), 69632n], 21n, 89n, sym("otop"), sym("act")], [sym("call-void"), "rt_acr_stpl_fill", true, sym("srsp"), [sym("shr"), sym("used"), 3n], 110n, sym("otop"), sym("act")], [sym("ret"), true]]]];
}

/** Emit the per-worker template choice of a detaching image and the shared block-class hints. */
// local
function xaAcrRtSchedDimgStore(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_dimg_store",
      [
        [sym("act"), sym("i64")],
        [sym("tc"), sym("i64")],
        [sym("blk"), sym("i64")],
        [sym("off"), sym("i64")],
        [sym("srsp"), sym("i64")],
        [sym("used"), sym("i64")],
        [sym("otop"), sym("i64")],
        [sym("lim"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("@s"), sym("blk"), 8n, 0n],
      [
        sym("let*"),
        [
          [sym("nw"), sym("i64"), [sym("+"), 110n, [sym("shr"), sym("used"), 3n]]],
          [sym("nbw"), sym("i64"), [sym("shr"), [sym("+"), sym("nw"), 63n], 6n]],
          [sym("bm"), sym("i64"), [sym("+"), sym("blk"), sym("off")]],
          [sym("mw"), sym("i64"), [sym("@l"), [sym("+"), [sym("tc-load"), sym("base")], 122896n], 0n]],
          [
            sym("slots"),
            sym("i64"),
            [sym("if"), [sym("!="), sym("mw"), 0n], [sym("+"), [sym("@l"), sym("mw"), 48n], 127616n], 0n]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("slots"), 0n],
            [sym(">"), sym("nw"), 384n],
            [sym("u>"), [sym("+"), sym("bm"), [sym("shl"), sym("nbw"), 3n]], sym("lim")]
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("let"),
          [
            [
              sym("q"),
              sym("i64"),
              [
                sym("call"),
                "rt_acr_dimg_scan",
                sym("slots"),
                sym("tc"),
                sym("srsp"),
                sym("used"),
                sym("bm"),
                sym("nbw"),
                sym("lim"),
                sym("otop"),
                sym("act"),
                1n
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), sym("q"), 0n],
              [sym("=="), [sym("shr"), [sym("@l"), sym("blk"), 56n], 40n], 0n]
            ],
            [
              sym("call-void"),
              "rt_acr_dimg_learn",
              [sym("and"), [sym("@l"), sym("blk"), 56n], 1099511627775n],
              [sym("shr"), [sym("+"), [sym("-"), sym("q"), sym("blk")], 31n], 6n]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("q"), 0n],
            [
              sym("let"),
              [
                [
                  sym("nt"),
                  sym("i64"),
                  [sym("call"), "rt_acr_stpl_new", sym("tc"), sym("srsp"), sym("used"), sym("otop"), sym("act")]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("nt"), 0n],
                [
                  sym("let"),
                  [[sym("k"), sym("i64"), [sym("call"), "rt_acr_dimg_free_slot", sym("slots")]]],
                  [sym("@s"), [sym("+"), sym("slots"), [sym("shl"), sym("k"), 3n]], 0n, sym("nt")],
                  [sym("@s"), [sym("+"), sym("slots"), [sym("shl"), sym("k"), 3n]], 112n, 0n],
                  [sym("@s"), sym("slots"), 72n, sym("k")],
                  [
                    sym("set!"),
                    sym("q"),
                    [
                      sym("call"),
                      "rt_acr_dimg_try",
                      sym("nt"),
                      sym("tc"),
                      sym("srsp"),
                      sym("used"),
                      sym("bm"),
                      sym("nbw"),
                      sym("lim"),
                      sym("otop"),
                      sym("act")
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("q"),
                  [
                    sym("call"),
                    "rt_acr_dimg_scan",
                    sym("slots"),
                    sym("tc"),
                    sym("srsp"),
                    sym("used"),
                    sym("bm"),
                    sym("nbw"),
                    sym("lim"),
                    sym("otop"),
                    sym("act"),
                    0n
                  ]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("q"), 0n],
            [
              sym("progn"),
              [
                sym("@s"),
                sym("blk"),
                8n,
                [sym("@l"), [sym("+"), sym("slots"), [sym("shl"), [sym("@l"), sym("slots"), 72n], 3n]], 0n]
              ],
              [
                sym("if"),
                [sym("!="), [sym("@gl"), "acr_wake_stats"], 1n],
                [sym("call-void"), "rt_acr_wake_stat_k", 4n]
              ]
            ]
          ],
          [sym("ret"), sym("q")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dimg_scan",
      [
        [sym("slots"), sym("i64")],
        [sym("tc"), sym("i64")],
        [sym("srsp"), sym("i64")],
        [sym("used"), sym("i64")],
        [sym("bm"), sym("i64")],
        [sym("nbw"), sym("i64")],
        [sym("lim"), sym("i64")],
        [sym("otop"), sym("i64")],
        [sym("act"), sym("i64")],
        [sym("strict"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("mru"), sym("i64"), [sym("and"), [sym("@l"), sym("slots"), 72n], 7n]],
          [sym("q0"), sym("i64"), [sym("+"), sym("bm"), [sym("shl"), sym("nbw"), 3n]]],
          [sym("s"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("s"), 8n],
          [
            sym("let*"),
            [
              [sym("k"), sym("i64"), [sym("and"), [sym("+"), sym("mru"), sym("s")], 7n]],
              [sym("sp"), sym("i64"), [sym("+"), sym("slots"), [sym("shl"), sym("k"), 3n]]],
              [true, sym("i64"), [sym("@l"), sym("sp"), 0n]]
            ],
            [
              sym("if"),
              [sym("and"), [sym("!="), true, 0n], [sym("=="), [sym("@l"), true, 0n], sym("used")]],
              [
                sym("let*"),
                [
                  [sym("base"), sym("i64"), [sym("@l"), sym("sp"), 112n]],
                  [sym("nw8"), sym("i64"), [sym("shr"), [sym("+"), 110n, [sym("shr"), sym("used"), 3n]], 3n]],
                  [
                    sym("allow"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("and"), [sym("!="), sym("base"), 0n], [sym(">"), [sym("+"), sym("base"), 15n], sym("nw8")]],
                      [sym("+"), sym("base"), 15n],
                      [sym("shl"), sym("nw8"), [sym("if"), [sym("=="), sym("base"), 0n], 1n, 0n]]
                    ]
                  ],
                  [sym("cap"), sym("i64"), [sym("+"), sym("q0"), [sym("shl"), sym("allow"), 3n]]],
                  [
                    sym("q"),
                    sym("i64"),
                    [
                      sym("call"),
                      "rt_acr_dimg_try",
                      true,
                      sym("tc"),
                      sym("srsp"),
                      sym("used"),
                      sym("bm"),
                      sym("nbw"),
                      [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("strict"), 0n], [sym("u<"), sym("lim"), sym("cap")]],
                        sym("lim"),
                        sym("cap")
                      ],
                      sym("otop"),
                      sym("act")
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("q"), 0n],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [sym("=="), sym("base"), 0n],
                      [sym("@s"), sym("sp"), 112n, [sym("+"), 1n, [sym("shr"), [sym("-"), sym("q"), sym("q0")], 3n]]]
                    ],
                    [sym("@s"), sym("slots"), 72n, sym("k")],
                    [sym("ret"), sym("q")]
                  ]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("s"), [sym("+"), sym("s"), 1n]]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dimg_hint",
      [[sym("key"), sym("i64")], [sym("cls"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("ep"),
            sym("i64"),
            [
              sym("+"),
              [sym("sym-addr"), "acr_dimg_hints"],
              [sym("shl"), [sym("shr"), [sym("*"), sym("key"), -7046029254386353131n], 58n], 3n]
            ]
          ],
          [sym("e"), sym("i64"), [sym("@la"), sym("ep"), 0n]],
          [sym("hc"), sym("i64"), [sym("-"), [sym("and"), sym("e"), 255n], 1n]]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), [sym("shr"), sym("e"), 8n], sym("key")],
            [sym(">="), sym("hc"), 0n],
            [sym("<"), sym("hc"), sym("cls")]
          ],
          [sym("ret"), sym("hc")]
        ],
        [sym("ret"), sym("cls")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dimg_learn",
      [[sym("key"), sym("i64")], [sym("cls"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("ep"),
            sym("i64"),
            [
              sym("+"),
              [sym("sym-addr"), "acr_dimg_hints"],
              [sym("shl"), [sym("shr"), [sym("*"), sym("key"), -7046029254386353131n], 58n], 3n]
            ]
          ],
          [sym("e"), sym("i64"), [sym("@la"), sym("ep"), 0n]],
          [sym("old"), sym("i64"), [sym("-"), [sym("and"), sym("e"), 255n], 1n]],
          [
            sym("nc"),
            sym("i64"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), [sym("shr"), sym("e"), 8n], sym("key")],
                [sym(">="), sym("cls"), 0n],
                [sym(">"), sym("old"), sym("cls")]
              ],
              sym("old"),
              sym("cls")
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("e"), [sym("or"), [sym("shl"), sym("key"), 8n], [sym("+"), sym("nc"), 1n]]],
          [sym("@sr"), sym("ep"), 0n, [sym("or"), [sym("shl"), sym("key"), 8n], [sym("+"), sym("nc"), 1n]]]
        ]
      ]
    ]
  ];
}

/** Emit template slot replacement and the restore and word lookup of a delta-coded parked image. */
// local
function xaAcrRtSchedDimgRestore(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_dimg_free_slot",
      [[sym("slots"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("s"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("s"), 8n],
          [
            sym("if"),
            [sym("=="), [sym("@l"), [sym("+"), sym("slots"), [sym("shl"), sym("s"), 3n]], 0n], 0n],
            [sym("ret"), sym("s")]
          ],
          [sym("set!"), sym("s"), [sym("+"), sym("s"), 1n]]
        ],
        [
          sym("let"),
          [[sym("c"), sym("i64"), [sym("@l"), sym("slots"), 64n]]],
          [sym("@s"), sym("slots"), 64n, [sym("+"), sym("c"), 1n]],
          [sym("ret"), [sym("and"), sym("c"), 7n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dimg_restore",
      [
        [sym("act"), sym("i64")],
        [sym("blk"), sym("i64")],
        [sym("tc"), sym("i64")],
        [sym("top"), sym("i64")],
        [sym("fresh"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [true, sym("i64"), [sym("@l"), sym("blk"), 8n]],
          [sym("used"), sym("i64"), [sym("@l"), sym("blk"), 32n]],
          [sym("otop"), sym("i64"), [sym("@l"), sym("blk"), 40n]],
          [sym("bm"), sym("i64"), [sym("+"), sym("blk"), [sym("@l"), sym("blk"), 48n]]],
          [
            sym("nbw"),
            sym("i64"),
            [sym("shr"), [sym("+"), [sym("+"), 110n, [sym("shr"), sym("used"), 3n]], 63n], 6n]
          ],
          [sym("ctx"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 40n]]]
        ],
        [sym("@s"), sym("ctx"), 0n, sym("bm")],
        [sym("@s"), sym("ctx"), 8n, 0n],
        [sym("@s"), sym("ctx"), 16n, true],
        [sym("@s"), sym("ctx"), 24n, sym("otop")],
        [sym("@s"), sym("ctx"), 32n, sym("act")],
        [
          sym("let*"),
          [
            [
              sym("q0"),
              sym("i64"),
              [
                sym("call"),
                "rt_acr_dimg_unpack",
                [sym("+"), sym("tc"), 122880n],
                14n,
                0n,
                [sym("+"), sym("bm"), [sym("shl"), sym("nbw"), 3n]],
                sym("ctx"),
                sym("fresh")
              ]
            ],
            [
              sym("q1"),
              sym("i64"),
              [
                sym("call"),
                "rt_acr_dimg_unpack",
                [sym("+"), sym("tc"), 8n],
                63n,
                14n,
                sym("q0"),
                sym("ctx"),
                sym("fresh")
              ]
            ],
            [
              sym("q2"),
              sym("i64"),
              [
                sym("call"),
                "rt_acr_dimg_unpack",
                [sym("+"), sym("tc"), 63392n],
                4n,
                77n,
                sym("q1"),
                sym("ctx"),
                sym("fresh")
              ]
            ],
            [
              sym("q3"),
              sym("i64"),
              [
                sym("call"),
                "rt_acr_dimg_unpack",
                [sym("+"), sym("tc"), 65472n],
                8n,
                81n,
                sym("q2"),
                sym("ctx"),
                sym("fresh")
              ]
            ],
            [
              sym("q4"),
              sym("i64"),
              [
                sym("call"),
                "rt_acr_dimg_unpack",
                [sym("+"), sym("tc"), 69632n],
                21n,
                89n,
                sym("q3"),
                sym("ctx"),
                sym("fresh")
              ]
            ]
          ],
          [
            sym("call"),
            "rt_acr_dimg_unpack",
            [sym("-"), sym("top"), sym("used")],
            [sym("shr"), sym("used"), 3n],
            110n,
            sym("q4"),
            sym("ctx"),
            0n
          ],
          [sym("@s"), sym("tc"), 0n, sym("tc")],
          [
            sym("if"),
            [sym("!="), [sym("@gl"), "acr_wake_stats"], 1n],
            [sym("call-void"), "rt_acr_wake_stat_k", 5n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dimg_word",
      [[sym("act"), sym("i64")], [sym("blk"), sym("i64")], [sym("idx"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [true, sym("i64"), [sym("@l"), sym("blk"), 8n]],
          [sym("bm"), sym("i64"), [sym("+"), sym("blk"), [sym("@l"), sym("blk"), 48n]]]
        ],
        [
          sym("if"),
          [sym("=="), true, 0n],
          [sym("ret"), [sym("call"), "rt_acr_snap_word", sym("bm"), sym("idx")]]
        ],
        [
          sym("let"),
          [
            [
              sym("q"),
              sym("i64"),
              [sym("+"), sym("bm"), [sym("shl"), [sym("shr"), [sym("+"), [sym("@l"), true, 8n], 63n], 6n], 3n]]
            ],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("idx")],
            [
              sym("if"),
              [
                sym("!="),
                [
                  sym("and"),
                  [sym("@l"), [sym("+"), sym("bm"), [sym("shl"), [sym("shr"), sym("i"), 6n], 3n]], 0n],
                  [sym("shl"), 1n, [sym("and"), sym("i"), 63n]]
                ],
                0n
              ],
              [sym("set!"), sym("q"), [sym("+"), sym("q"), 8n]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [
            sym("let*"),
            [
              [sym("wo"), sym("i64"), [sym("shl"), [sym("shr"), sym("idx"), 6n], 3n]],
              [sym("bit"), sym("i64"), [sym("shl"), 1n, [sym("and"), sym("idx"), 63n]]],
              [sym("tv"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), true], sym("idx"), 8n, 176n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), [sym("@l"), [sym("+"), sym("bm"), sym("wo")], 0n], sym("bit")], 0n],
              [sym("ret"), [sym("@l"), sym("q"), 0n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), [sym("@l"), [sym("+"), true, sym("wo")], 32n], sym("bit")], 0n],
              [sym("ret"), [sym("+"), sym("tv"), [sym("@l"), sym("blk"), 40n]]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), [sym("@l"), [sym("+"), true, sym("wo")], 80n], sym("bit")], 0n],
              [sym("ret"), [sym("+"), sym("tv"), sym("act")]]
            ],
            [sym("ret"), sym("tv")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Emit the opt-in ALIEN_ACR_WAKE_STATS wake-restore counters: a one-shot env probe and a counter bump that reports
 * each counter's first event on stderr, so tests can prove which restore path ran; all counting runs only when on.
 */
// local
function xaAcrRtSchedWakeStats(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_wake_stats_probe",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("st"),
            sym("i64"),
            [
              sym("+"),
              1n,
              [
                sym("call"),
                "rt_acr_parse_env_u64",
                [sym("val->i64"), [sym("data"), "acr_d_env_wake_stats"]],
                21n,
                0n,
                0n,
                1n
              ]
            ]
          ]
        ],
        [sym("@gsr"), "acr_wake_stats", sym("st")],
        [sym("ret"), sym("st")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_wake_stat",
      [[sym("k"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("old"),
            sym("i64"),
            [
              sym("xadd"),
              sym("i64"),
              [sym("i64->ptr"), [sym("sym-addr"), "acr_wake_stats"]],
              [sym("+"), 8n, [sym("shl"), sym("k"), 3n]],
              1n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("old"), 0n],
          [
            sym("sys-void"),
            sym("write"),
            2n,
            [sym("+"), [sym("val->i64"), [sym("data"), "acr_d_wake_stat_names"]], [sym("*"), sym("k"), 26n]],
            26n
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_wake_stat_k",
      [[sym("k"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("st"), sym("i64"), [sym("@gl"), "acr_wake_stats"]]],
        [
          sym("if"),
          [sym("=="), sym("st"), 0n],
          [sym("set!"), sym("st"), [sym("call"), "rt_acr_wake_stats_probe"]]
        ],
        [sym("if"), [sym("=="), sym("st"), 2n], [sym("call-void"), "rt_acr_wake_stat", sym("k")]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_wake_stat_fb",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("st"), sym("i64"), [sym("@gl"), "acr_wake_stats"]]],
        [
          sym("if"),
          [sym("=="), sym("st"), 0n],
          [sym("set!"), sym("st"), [sym("call"), "rt_acr_wake_stats_probe"]]
        ],
        [sym("if"), [sym("=="), sym("st"), 2n], [sym("call-void"), "rt_acr_wake_stat", 3n]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_wake_stat_ok",
      [
        [sym("tc"), sym("i64")],
        [sym("srsp"), sym("i64")],
        [sym("hb"), sym("i64")],
        [sym("hlen"), sym("i64")],
        [sym("pairs"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("st"), sym("i64"), [sym("@gl"), "acr_wake_stats"]]],
        [
          sym("if"),
          [sym("=="), sym("st"), 0n],
          [sym("set!"), sym("st"), [sym("call"), "rt_acr_wake_stats_probe"]]
        ],
        [
          sym("if"),
          [sym("=="), sym("st"), 2n],
          [
            sym("let*"),
            [
              [sym("x64"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 0n], 1n, 0n]],
              [sym("rs"), sym("i64"), [sym("+"), sym("srsp"), [sym("if"), [sym("!="), sym("x64"), 0n], 0n, 16n]]],
              [
                sym("rr"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_acr_count_range",
                  sym("rs"),
                  [sym("+"), sym("rs"), [sym("if"), [sym("!="), sym("x64"), 0n], 16n, 32n]],
                  sym("hb"),
                  sym("hlen")
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("x64"), 0n],
              [
                sym("set!"),
                sym("rr"),
                [
                  sym("+"),
                  sym("rr"),
                  [
                    sym("call"),
                    "rt_acr_count_range",
                    [sym("+"), sym("srsp"), 32n],
                    [sym("+"), sym("srsp"), 40n],
                    sym("hb"),
                    sym("hlen")
                  ]
                ]
              ]
            ],
            [
              sym("set!"),
              sym("rr"),
              [
                sym("+"),
                sym("rr"),
                [
                  sym("call"),
                  "rt_acr_count_range",
                  [sym("+"), sym("tc"), 232n],
                  [sym("+"), sym("tc"), 264n],
                  sym("hb"),
                  sym("hlen")
                ]
              ]
            ],
            [
              sym("set!"),
              sym("rr"),
              [
                sym("+"),
                sym("rr"),
                [
                  sym("call"),
                  "rt_acr_count_range",
                  [sym("+"), sym("tc"), 65480n],
                  [sym("+"), sym("tc"), 65488n],
                  sym("hb"),
                  sym("hlen")
                ]
              ]
            ],
            [
              sym("set!"),
              sym("rr"),
              [
                sym("+"),
                sym("rr"),
                [
                  sym("call"),
                  "rt_acr_count_range",
                  [sym("+"), sym("tc"), 69744n],
                  [sym("+"), sym("tc"), 69800n],
                  sym("hb"),
                  sym("hlen")
                ]
              ]
            ],
            [sym("call-void"), "rt_acr_wake_stat", 0n],
            [sym("if"), [sym("!="), sym("pairs"), 0n], [sym("call-void"), "rt_acr_wake_stat", 1n]],
            [sym("if"), [sym("!="), sym("rr"), 0n], [sym("call-void"), "rt_acr_wake_stat", 2n]]
          ]
        ]
      ]
    ]
  ];
}

/** Poll local and peer shards before stealing work; closed actor-only images have no shard deadlines. */
// local
function xaAcrRtSchedWorkerPoll(): unknown {
  return [
    sym("impl"),
    [sym("acr-no-reactor"), [sym("progn")]],
    [
      sym("portable"),
      [sym("@s"), sym("pdl_i"), 0n, 0n],
      [
        sym("let"),
        [[sym("skip_ep"), sym("i64"), [sym("@l"), [sym("+"), sym("tc"), 128080n], 0n]]],
        [sym("if"), [sym("!="), sym("skip_ep"), 0n], [sym("@s"), [sym("+"), sym("tc"), 128080n], 0n, 0n]],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), sym("act"), 0n],
            [sym("=="), sym("sim"), 0n],
            [sym("=="), sym("skip_ep"), 0n]
          ],
          [
            sym("progn"),
            [
              sym("if"),
              [sym("!="), [sym("call"), "rt_acr_reactor_shard_has_waiters", sym("w")], 0n],
              [
                sym("progn"),
                [sym("@s"), sym("oa_i"), 0n, 0n],
                [sym("call-void"), "rt_acr_reactor_poll_shard", sym("w"), 0n, 0n, 1n, sym("oa_i")],
                [sym("set!"), sym("act"), [sym("@l"), sym("oa_i"), 0n]]
              ],
              [
                sym("progn"),
                [sym("@s"), sym("oa_i"), 0n, 0n],
                [sym("call-void"), "rt_acr_reactor_steal_poll_peers", sym("w"), 1n, sym("oa_i"), sym("pdl_i")],
                [sym("set!"), sym("act"), [sym("@l"), sym("oa_i"), 0n]]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit the 4x64-bit cache-line-separated sleeping-worker bitset (256 workers max) into static .data. */
export function xaAcrRtDataSleepIr(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("acr_sleep_bits"),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n)
  );
}

/** Emit the 4x64-bit sleeping-worker bitset update and O(1)/O(4) ctz peer-wake scanner. */
// local
function xaAcrRtSchedSleepBits(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_sleep_bit",
      [[sym("wid"), sym("i64")], [sym("on"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("u>="), sym("wid"), 256n], [sym("ret")]],
      [
        sym("let"),
        [
          [
            sym("p"),
            sym("ptr"),
            [
              sym("i64->ptr"),
              [sym("+"), [sym("sym-addr"), "acr_sleep_bits"], [sym("shl"), [sym("shr"), sym("wid"), 6n], 6n]]
            ]
          ],
          [sym("bit"), sym("i64"), [sym("shl"), 1n, [sym("and"), sym("wid"), 63n]]]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let*"),
            [
              [sym("old"), sym("i64"), [sym("load-acq"), sym("i64"), sym("p"), 0n]],
              [
                sym("nxt"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("!="), sym("on"), 0n],
                  [sym("or"), sym("old"), sym("bit")],
                  [sym("and"), sym("old"), [sym("xor"), sym("bit"), -1n]]
                ]
              ]
            ],
            [sym("if"), [sym("=="), sym("nxt"), sym("old")], [sym("ret")]],
            [
              sym("let-mv"),
              [[sym("_s"), sym("i64")], [sym("ok"), sym("b1")]],
              [sym("cas"), sym("i64"), sym("p"), 0n, sym("old"), sym("nxt")],
              [sym("if"), sym("ok"), [sym("ret")]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_signal_sleeping_peer",
      [[sym("skip_w"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("nw"), sym("i64"), [sym("@gla"), "acr_nworkers"]]],
        [sym("if"), [sym("<="), sym("nw"), 1n], [sym("ret")]],
        [
          sym("let"),
          [[sym("warr"), sym("i64"), [sym("@gla"), "acr_workers_ptr"]]],
          [sym("if"), [sym("=="), sym("warr"), 0n], [sym("ret")]],
          [sym("fence")],
          [
            sym("let*"),
            [
              [sym("base_id"), sym("i64"), [sym("@l"), sym("skip_w"), 72n]],
              [sym("nwords"), sym("i64"), [sym("+"), [sym("shr"), [sym("-"), sym("nw"), 1n], 6n], 1n]],
              [sym("bits_base"), sym("i64"), [sym("sym-addr"), "acr_sleep_bits"]],
              [sym("start_w"), sym("i64"), [sym("shr"), sym("base_id"), 6n]],
              [sym("rot0"), sym("i64"), [sym("and"), [sym("+"), sym("base_id"), 1n], 63n]],
              [sym("wi"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("wi"), sym("nwords")],
              [
                sym("let*"),
                [
                  [sym("widx"), sym("i64"), [sym("+"), sym("start_w"), sym("wi")]],
                  [
                    sym("widx2"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym(">="), sym("widx"), sym("nwords")],
                      [sym("-"), sym("widx"), sym("nwords")],
                      sym("widx")
                    ]
                  ],
                  [
                    sym("m0"),
                    sym("i64"),
                    [sym("@la"), [sym("+"), sym("bits_base"), [sym("shl"), sym("widx2"), 6n]], 0n]
                  ],
                  [
                    sym("m"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("=="), sym("widx2"), sym("start_w")],
                      [sym("and"), sym("m0"), [sym("xor"), [sym("shl"), 1n, [sym("and"), sym("base_id"), 63n]], -1n]],
                      sym("m0")
                    ]
                  ],
                  [sym("rot"), sym("i64"), [sym("if"), [sym("=="), sym("widx2"), sym("start_w")], sym("rot0"), 0n]],
                  [
                    sym("rm"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("=="), sym("rot"), 0n],
                      sym("m"),
                      [sym("or"), [sym("shr"), sym("m"), sym("rot")], [sym("shl"), sym("m"), [sym("-"), 64n, sym("rot")]]]
                    ]
                  ]
                ],
                [
                  sym("while"),
                  [sym("!="), sym("rm"), 0n],
                  [
                    sym("let*"),
                    [
                      [sym("b"), sym("i64"), [sym("and"), [sym("+"), [sym("ctz"), sym("rm")], sym("rot")], 63n]],
                      [sym("pid"), sym("i64"), [sym("+"), [sym("shl"), sym("widx2"), 6n], sym("b")]]
                    ],
                    [sym("set!"), sym("rm"), [sym("and"), sym("rm"), [sym("-"), sym("rm"), 1n]]],
                    [
                      sym("if"),
                      [sym("<"), sym("pid"), sym("nw")],
                      [
                        sym("let*"),
                        [
                          [sym("peer"), sym("i64"), [sym("+"), sym("warr"), [sym("*"), sym("pid"), 192n]]],
                          [sym("wk"), sym("i64"), [sym("call"), "rt_acr_claim_worker_wake_ex", sym("peer")]]
                        ],
                        [
                          sym("if"),
                          [sym("!="), sym("wk"), 0n],
                          [sym("progn"), [sym("call-void"), "rt_acr_signal_worker", sym("peer"), sym("wk")], [sym("ret")]]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("wi"), [sym("+"), sym("wi"), 1n]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Return Alien-S v2 routines for message delivery, off-stack reaping, worker scheduling loop,
 * lazy scheduler startup, green-actor entry/catch, and preemption slow path.
 */
export function xaAcrRtSchedRoutines(): unknown {
  return xaAcrRtCoreExpand([...xaAcrRtSchedSleepBits(), ...xaAcrRtSchedInitTc(), ...xaAcrRtSchedDelivery(), ...xaAcrRtSchedHandoff(), ...xaAcrRtSchedReap(), ...xaAcrRtSchedSlotOom(), ...xaAcrRtSchedWorkerLoop(), ...xaAcrRtSchedIoAndSim(), ...xaAcrRtSchedIoWake(), ...xaAcrRtSchedPlatformProbes(), ...xaAcrRtSchedVdsoElf(), ...xaAcrRtSchedVdsoClock(), ...xaAcrRtSchedStartup(), ...xaAcrRtSchedActorCatch(), ...xaAcrRtSchedActorStart(), ...xaAcrRtSchedActorExit(), ...xaAcrRtSchedParkDirect(), ...xaAcrRtSchedDimg(), ...xaAcrLinksDimgPack(), ...xaAcrLinksDimgUnpack(), ...xaAcrRtSchedDimgStore(), ...xaAcrRtSchedDimgRestore(), ...xaAcrLinksMlane(), ...xaAcrRtSchedMlaneDrain(), ...xaAcrRtSchedWakeStats()]);
}

