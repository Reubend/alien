# [Alien pure view (python) | 36 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Emit worker-local pooling and initial actor context setup.
# local
def xa_acr_rt_sched_init_tc():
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
                [[sym("phead"), sym("i64"), [sym("@l"), sym("w"), 128]]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("phead"), 0],
                        [sym("=="), [sym("@l"), [sym("+"), sym("phead"), 122960], 0], sym("ssz")]
                    ],
                    [
                        sym("let"),
                        [[sym("pcnt"), sym("i64"), [sym("@l"), sym("w"), 136]]],
                        [sym("@s"), sym("w"), 128, [sym("@l"), [sym("+"), sym("phead"), 122944], 0]],
                        [sym("if"), [sym(">"), sym("pcnt"), 0], [sym("@s"), sym("w"), 136, [sym("-"), sym("pcnt"), 1]]],
                        [sym("call-void"), "rt_spin_unlock", sym("w")],
                        [
                            sym("ret"),
                            sym("phead"),
                            [sym("@l"), [sym("+"), sym("phead"), 122952], 0],
                            [sym("@l"), [sym("+"), sym("phead"), 122968], 0],
                            [sym("@l"), [sym("+"), sym("phead"), 122976], 0]
                        ]
                    ]
                ]
            ],
            [sym("call-void"), "rt_spin_unlock", sym("w")],
            [sym("ret"), 0, 0, 0, 0]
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
                    [sym("tc"), sym("i64"), [sym("@l"), sym("act"), 32]],
                    [sym("stk"), sym("i64"), [sym("@l"), sym("act"), 40]],
                    [sym("ssz"), sym("i64"), [sym("@l"), sym("act"), 48]],
                    [sym("slab_on"), sym("i64"), [sym("@gla"), "acr_slab_enabled"]],
                    [
                        sym("top"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("=="), sym("slab_on"), 0],
                            sym("tc"),
                            [sym("+"), [sym("+"), sym("stk"), sym("ssz")], 2560]
                        ]
                    ],
                    [sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("tc")]],
                    [sym("nsz"), sym("i64"), [sym("@gla"), "acr_nursery_bytes"]],
                    [sym("guard_off"), sym("i64"), [sym("@gla"), "acr_guard_bytes"]],
                    [sym("nid"), sym("i64"), [sym("@gla"), "rt_node_id"]]
                ],
                [sym("@s"), [sym("+"), sym("tc"), 63392], 0, 0],
                [sym("store"), sym("i64"), sym("tp"), 0, sym("tc")],
                [
                    sym("store"),
                    sym("i64"),
                    sym("tp"),
                    8,
                    [sym("or"), [sym("shl"), sym("nid"), 32], [sym("and"), [sym("@l"), sym("act"), 0], 4294967295]]
                ],
                [sym("store"), sym("i64"), sym("tp"), 16, sym("ns")],
                [sym("store"), sym("i64"), sym("tp"), 24, [sym("+"), sym("ns"), sym("nsz")]],
                [sym("store"), sym("i64"), sym("tp"), 32, sym("nsz")],
                [sym("store"), sym("i64"), sym("tp"), 80, sym("nsz")],
                [sym("store"), sym("i64"), sym("tp"), 120, sym("rb")],
                [sym("store"), sym("i64"), sym("tp"), 136, 512],
                [sym("store"), sym("val"), sym("tp"), 232, [None]],
                [sym("store"), sym("val"), sym("tp"), 240, [None]],
                [sym("store"), sym("val"), sym("tp"), 248, [None]],
                [sym("store"), sym("val"), sym("tp"), 256, [None]],
                [sym("store"), sym("i64"), sym("tp"), 272, 1],
                [sym("store"), sym("i64"), sym("tp"), 504, [sym("+"), sym("stk"), sym("guard_off")]],
                [sym("@s"), [sym("+"), sym("tc"), 122880], 0, [sym("@gla"), "acr_slice_budget"]],
                [sym("@s"), [sym("+"), sym("tc"), 122888], 0, sym("act")],
                [sym("@s"), [sym("+"), sym("tc"), 122896], 0, sym("w")],
                [sym("@s"), [sym("+"), sym("tc"), 122904], 0, 0],
                [sym("@s"), [sym("+"), sym("tc"), 122912], 0, 0],
                [sym("@s"), [sym("+"), sym("tc"), 122920], 0, 0],
                [sym("@s"), [sym("+"), sym("tc"), 122928], 0, 0],
                [sym("@s"), [sym("+"), sym("tc"), 122936], 0, 0],
                [sym("@s"), [sym("+"), sym("tc"), 122944], 0, 0],
                [sym("@s"), [sym("+"), sym("tc"), 122952], 0, 0],
                [sym("@s"), [sym("+"), sym("tc"), 122960], 0, 0],
                [sym("@s"), [sym("+"), sym("tc"), 122968], 0, 0],
                [sym("@s"), [sym("+"), sym("tc"), 122976], 0, 0],
                [sym("@s"), [sym("+"), sym("tc"), 184], 0, 0],
                [
                    sym("let"),
                    [[sym("pol"), sym("i64"), [sym("@gla"), "acr_nursery_max"]]],
                    [
                        sym("@s"),
                        [sym("+"), sym("tc"), 122992],
                        0,
                        [sym("if"), [sym("<"), sym("pol"), 0], [sym("-"), 0, sym("pol")], sym("pol")]
                    ]
                ],
                [sym("@s"), [sym("+"), sym("tc"), 123000], 0, 0],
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
    ]

# Build locked mailbox admission, inline publication, and enqueue forms.
# local
def xa_acr_rt_sched_delivery_mailbox():
    return [sym("let*"), [[sym("mlen"), sym("i64"), [sym("@l"), sym("act"), 168]], [sym("plen"), sym("i64"), [sym("if"), [sym("=="), [sym("@la"), sym("act"), 112], 0], [sym("@la"), sym("act"), 224], 0]], [sym("mcap"), sym("i64"), [sym("@gla"), "acr_max_mbox"]], [sym("tot"), sym("i64"), [sym("+"), sym("mlen"), sym("plen")]]], [sym("if"), [sym(">="), [sym("+"), sym("tot"), 1], sym("mcap")], [sym("let"), [[sym("dlen"), sym("i64"), 0]], [sym("if"), [sym("<"), sym("tot"), sym("mcap")], [sym("let"), [[sym("btc0"), sym("i64"), [sym("@la"), sym("act"), 32]]], [sym("if"), [sym("and"), [sym("!="), sym("btc0"), 0], [sym("!="), [sym("@la"), [sym("+"), sym("btc0"), 122960], 0], 0]], [sym("set!"), sym("dlen"), 1]]]], [sym("if"), [sym(">="), [sym("+"), sym("tot"), sym("dlen")], sym("mcap")], [sym("progn"), [sym("@unspin"), sym("mlk")], [sym("ret"), -1]]]]], [sym("if"), [sym("and"), [sym("=="), sym("immediate"), 1], [sym("=="), sym("mlen"), 0], [sym("=="), sym("plen"), 0], [sym(">"), sym("mcap"), 1], [sym("=="), [sym("@la"), sym("act"), 16], 4], [sym("=="), [sym("@l"), sym("act"), 144], 0], [sym("!="), [sym("@l"), sym("act"), 128], -2]], [sym("let*"), [[sym("cur_tc"), sym("i64"), [sym("tc-load"), sym("base")]], [sym("cur_act"), sym("i64"), [sym("@l"), [sym("+"), sym("cur_tc"), 122888], 0]], [sym("cur_w"), sym("i64"), [sym("@l"), [sym("+"), sym("cur_tc"), 122896], 0]]], [sym("if"), [sym("and"), [sym("!="), sym("cur_act"), 0], [sym("!="), sym("cur_w"), 0], [sym("=="), [sym("@la"), sym("act"), 8], [sym("@l"), sym("cur_w"), 72]], [sym("=="), [sym("@l"), sym("cur_w"), 80], 0], [sym("=="), [sym("@la"), sym("cur_w"), 8], 0], [sym("=="), [sym("@gla"), "acr_sim_seed"], 0]], [sym("let"), [[sym("cl_em0"), sym("i64"), 0]], xa_acr_cl_owner_empty_form(sym("cur_w"), sym("cl_em0")), [sym("if"), [sym("!="), sym("cl_em0"), 0], [sym("let"), [[sym("btc"), sym("i64"), [sym("@l"), sym("act"), 32]]], [sym("if"), [sym("and"), [sym("!="), sym("btc"), 0], [sym("!="), [sym("@l"), sym("act"), 24], 0], [sym("=="), [sym("@l"), sym("act"), 248], 0], [sym("=="), [sym("@l"), [sym("+"), sym("btc"), 122960], 0], 0]], [sym("progn"), [sym("@s"), sym("act"), 16, 0], [sym("@s"), [sym("+"), sym("btc"), 122960], 0, [sym("xor"), sym("payload"), 3]], [sym("let"), [[sym("old_rn"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 80, sym("act")]]], [sym("if"), [sym("!="), sym("old_rn"), 0], xa_acr_cl_push_pub_form(sym("cur_w"), sym("old_rn"), None)], [sym("let"), [[sym("wake_i"), sym("i64"), [sym("if"), [sym("and"), [sym("=="), [sym("@gla"), "acr_idle_nappers"], 0], [sym("!="), [sym("@gla"), "acr_idle_sleepers"], 0]], 1, 0]]], [sym("@unspin"), sym("mlk")], [sym("if"), [sym("!="), sym("old_rn"), 0], [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("cur_w")], [sym("if"), [sym("!="), sym("wake_i"), 0], [sym("call-void"), "rt_acr_signal_sleeping_peer", sym("cur_w")]]], [sym("ret"), 1]]]]]]]]]]], [sym("if"), [sym("and"), [sym("=="), sym("immediate"), 1], [sym("=="), sym("mlen"), 0]], [sym("progn"), [sym("@s"), sym("act"), 200, [sym("xor"), sym("payload"), 3]], [sym("if"), [sym("and"), [sym("=="), sym("plen"), 0], [sym(">"), sym("mcap"), 1]], [sym("set!"), sym("can_direct"), 1]]], [sym("let"), [[sym("tl"), sym("i64"), [sym("@l"), sym("act"), 80]], [sym("msg"), sym("i64"), sym("payload")], [sym("append_node"), sym("i64"), 1]], [sym("if"), [sym("=="), sym("immediate"), 1], [sym("let"), [[sym("wi"), sym("i64"), [sym("if"), [sym("and"), [sym("!="), sym("tl"), 0], [sym("!="), [sym("and"), [sym("@l"), sym("tl"), 16], [sym("shl"), 1, 59]], 0]], [sym("@l"), sym("tl"), 32], 256]]], [sym("if"), [sym("<"), sym("wi"), 256], [sym("progn"), [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("tl")], sym("wi"), 8, 40, sym("payload")], [sym("@s"), sym("tl"), 32, [sym("+"), sym("wi"), 1]], [sym("set!"), sym("append_node"), 0]], [sym("progn"), [sym("set!"), sym("msg"), [sym("call"), "rt_acr_msg_alloc"]], [sym("if"), [sym("=="), sym("msg"), 0], [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("mlk")], [sym("ret"), -2]]], [sym("@s"), sym("msg"), 16, [sym("shl"), 1, 59]], [sym("@s"), sym("msg"), 24, 0], [sym("@s"), sym("msg"), 32, 1], [sym("@s"), sym("msg"), 40, sym("payload")]]]], [sym("if"), [sym("=="), sym("immediate"), 2], [sym("let"), [[sym("c0"), sym("i64"), [sym("@l"), sym("payload"), 0]], [sym("c1"), sym("i64"), [sym("@l"), sym("payload"), 8]], [sym("wi"), sym("i64"), [sym("if"), [sym("and"), [sym("!="), sym("tl"), 0], [sym("!="), [sym("and"), [sym("@l"), sym("tl"), 16], [sym("shl"), 1, 59]], 0]], [sym("@l"), sym("tl"), 32], 256]]], [sym("if"), [sym("<="), sym("wi"), 253], [sym("progn"), [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("tl")], sym("wi"), 8, 40, 4], [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("tl")], [sym("+"), sym("wi"), 1], 8, 40, sym("c0")], [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("tl")], [sym("+"), sym("wi"), 2], 8, 40, sym("c1")], [sym("@s"), sym("tl"), 32, [sym("+"), sym("wi"), 3]], [sym("set!"), sym("append_node"), 0]], [sym("progn"), [sym("set!"), sym("msg"), [sym("call"), "rt_acr_msg_alloc"]], [sym("if"), [sym("=="), sym("msg"), 0], [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("mlk")], [sym("ret"), -2]]], [sym("@s"), sym("msg"), 16, [sym("shl"), 1, 59]], [sym("@s"), sym("msg"), 24, 0], [sym("@s"), sym("msg"), 32, 3], [sym("@s"), sym("msg"), 40, 4], [sym("@s"), sym("msg"), 48, sym("c0")], [sym("@s"), sym("msg"), 56, sym("c1")]]]]]], [sym("if"), [sym("!="), sym("append_node"), 0], [sym("progn"), [sym("@s"), sym("msg"), 0, 0], [sym("if"), [sym("=="), sym("tl"), 0], [sym("@s"), sym("act"), 72, sym("msg")], [sym("@s"), sym("tl"), 0, sym("msg")]], [sym("@s"), sym("act"), 80, sym("msg")]]]]], [sym("set!"), sym("notify"), [sym("if"), [sym("=="), sym("mlen"), 0], 1, 0]], [sym("@s"), sym("act"), 168, [sym("+"), sym("mlen"), 1]]]

# Build the worker-locked wake and handoff retry loop.
# local
def xa_acr_rt_sched_delivery_wake_loop():
    return [sym("while"), [sym("=="), 1, 1], [sym("set!"), sym("w"), [sym("+"), sym("warr"), [sym("*"), sym("widx"), 192]]], [sym("@spin"), sym("w")], [sym("let"), [[sym("widx2"), sym("i64"), [sym("@l"), sym("act"), 8]]], [sym("if"), [sym("=="), sym("widx2"), sym("widx")], [sym("let"), [[sym("timed"), sym("i64"), [sym("if"), [sym("or"), [sym("!="), [sym("@l"), sym("act"), 144], 0], [sym("=="), [sym("@l"), sym("act"), 128], -2]], 1, 0]], [sym("sim_d"), sym("i64"), [sym("@gla"), "acr_sim_seed"]]], [sym("if"), [sym("and"), [sym("!="), sym("timed"), 0], [sym("=="), [sym("@l"), sym("act"), 16], 4]], [sym("call-void"), "rt_acr_timer_remove_locked", sym("w"), sym("act")]], [sym("if"), [sym("=="), [sym("@l"), sym("act"), 16], 4], [sym("progn"), [sym("@s"), sym("act"), 16, 0], [sym("if"), [sym("and"), [sym("!="), sym("can_direct"), 0], [sym("=="), sym("timed"), 0]], [sym("let"), [[sym("btc"), sym("i64"), [sym("@l"), sym("act"), 32]]], [sym("if"), [sym("and"), [sym("!="), sym("btc"), 0], [sym("!="), [sym("@l"), sym("act"), 24], 0], [sym("=="), [sym("@l"), sym("act"), 248], 0], [sym("=="), [sym("@l"), [sym("+"), sym("btc"), 122960], 0], 0]], [sym("progn"), [sym("@s"), [sym("+"), sym("btc"), 122960], 0, [sym("xor"), sym("payload"), 3]], [sym("@s"), sym("act"), 200, 0], [sym("@s"), sym("act"), 168, 0]]]]], [sym("let"), [[sym("cw_cl"), sym("i64"), 0]], [sym("if"), [sym("!="), sym("cur_w"), 0], xa_acr_cl_len_set_form(sym("cur_w"), sym("cw_cl"))], [sym("if"), [sym("and"), [sym("!="), sym("cur_act"), 0], [sym("!="), sym("cur_w"), 0], [sym("=="), sym("sim_d"), 0], [sym("or"), [sym("=="), sym("timed"), 0], [sym("and"), [sym("=="), [sym("@l"), sym("w"), 8], 0], [sym("=="), [sym("@la"), sym("cur_w"), 8], 0], [sym("=="), sym("cw_cl"), 0]]], [sym("=="), [sym("@l"), sym("cur_w"), 80], 0]], [sym("progn"), [sym("@s"), sym("act"), 128, 0], [sym("if"), [sym("!="), sym("w"), sym("cur_w")], [sym("progn"), [sym("@sr"), sym("act"), 8, [sym("@l"), sym("cur_w"), 72]], [sym("@s"), sym("w"), 56, [sym("-"), [sym("@l"), sym("w"), 56], 1]], [sym("@unspin"), sym("w")], [sym("set!"), sym("w"), sym("cur_w")], [sym("@spin"), sym("w")], [sym("@s"), sym("w"), 56, [sym("+"), [sym("@l"), sym("w"), 56], 1]]]], [sym("@s"), sym("act"), 56, 0], [sym("let"), [[sym("old_next"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 80, sym("act")]], [sym("w_cl0"), sym("i64"), 0]], [sym("if"), [sym("!="), sym("old_next"), 0], xa_acr_cl_push_pub_form(sym("w"), sym("old_next"), True)], xa_acr_cl_len_set_form(sym("w"), sym("w_cl0")), [sym("if"), [sym("or"), [sym("!="), [sym("@l"), sym("w"), 8], 0], [sym("!="), sym("w_cl0"), 0]], [sym("set!"), sym("wake_peer"), 1], [sym("if"), [sym("and"), [sym("!="), [sym("@gla"), "acr_idle_sleepers"], 0], [sym("=="), [sym("@gla"), "acr_idle_nappers"], 0]], [sym("set!"), sym("wake_idle"), 1]]]], [sym("@unspin"), sym("w")], [sym("set!"), sym("handoff"), 1]], [sym("progn"), [sym("@s"), sym("act"), 128, 0], [sym("let"), [[sym("cdep"), sym("i64"), [sym("if"), [sym("!="), sym("cur_w"), 0], [sym("+"), [sym("@la"), sym("cur_w"), 152], sym("cw_cl")], 0]]], [sym("if"), [sym("and"), [sym("!="), sym("w"), sym("cur_w")], [sym("!="), sym("cur_act"), 0], [sym("!="), sym("cur_w"), 0], [sym("=="), sym("timed"), 0], [sym("<"), sym("cdep"), 64], [sym("=="), sym("sim_d"), 0]], [sym("progn"), [sym("@sr"), sym("act"), 8, [sym("@l"), sym("cur_w"), 72]], [sym("@s"), sym("w"), 56, [sym("-"), [sym("@l"), sym("w"), 56], 1]], [sym("@unspin"), sym("w")], [sym("set!"), sym("w"), sym("cur_w")], [sym("@spin"), sym("w")], [sym("@s"), sym("w"), 56, [sym("+"), [sym("@l"), sym("w"), 56], 1]]]], [sym("let"), [[sym("nwk"), sym("i64"), [sym("@gla"), "acr_nworkers"]]], [sym("if"), [sym("and"), [sym("=="), sym("w"), sym("cur_w")], [sym("!="), sym("cur_act"), 0], [sym(">"), sym("nwk"), 1], [sym("=="), sym("timed"), 0], [sym(">="), sym("cdep"), 64]], [sym("let*"), [[sym("cidx"), sym("i64"), [sym("@l"), sym("cur_w"), 72]], [sym("aid"), sym("i64"), [sym("@l"), sym("act"), 0]], [sym("nmask"), sym("i64"), [sym("-"), sym("nwk"), 1]], [sym("r"), sym("i64"), [sym("and"), sym("aid"), sym("nmask")]], [sym("oidx"), sym("i64"), [sym("if"), [sym("=="), [sym("and"), sym("nwk"), sym("nmask")], 0], [sym("if"), [sym("=="), sym("r"), sym("cidx")], [sym("and"), [sym("+"), sym("r"), 1], sym("nmask")], sym("r")], [sym("urem"), [sym("+"), [sym("+"), sym("cidx"), 1], [sym("urem"), sym("aid"), sym("nmask")]], sym("nwk")]]], [sym("ow"), sym("i64"), [sym("+"), sym("warr"), [sym("*"), sym("oidx"), 192]]]], [sym("@sr"), sym("act"), 8, sym("oidx")], [sym("@s"), sym("w"), 56, [sym("-"), [sym("@l"), sym("w"), 56], 1]], [sym("@unspin"), sym("w")], [sym("set!"), sym("w"), sym("ow")], [sym("@spin"), sym("w")], [sym("@s"), sym("w"), 56, [sym("+"), [sym("@l"), sym("w"), 56], 1]]]]]], [sym("if"), [sym("and"), [sym("=="), sym("w"), sym("cur_w")], [sym("=="), sym("sim_d"), 0], [sym("=="), sym("timed"), 0]], xa_acr_cl_push_pub_form(sym("w"), sym("act"), True), [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")]], [sym("let"), [[sym("w_cl1"), sym("i64"), 0]], [sym("if"), [sym("=="), sym("w"), sym("cur_w")], xa_acr_cl_len_set_form(sym("w"), sym("w_cl1"))], [sym("let"), [[sym("ql"), sym("i64"), [sym("+"), [sym("@l"), sym("w"), 152], sym("w_cl1")]]], [sym("if"), [sym("or"), [sym("<="), sym("ql"), 2], [sym("=="), [sym("and"), sym("ql"), 255], 0], [sym("!="), [sym("@gla"), "acr_idle_sleepers"], 0], [sym("<="), [sym("@gl"), "acr_live_actors"], 256]], [sym("set!"), sym("wake_peer"), 1]]]], [sym("if"), [sym("and"), [sym("!="), sym("w"), sym("cur_w")], [sym("!="), [sym("@la"), sym("w"), 176], 0]], [sym("set!"), sym("need_wake"), [sym("call"), "rt_acr_claim_worker_wake_ex", sym("w")]]]]]]]], [sym("if"), [sym("=="), sym("handoff"), 0], [sym("@unspin"), sym("w")]], [sym("break")]], [sym("progn"), [sym("@unspin"), sym("w")], [sym("set!"), sym("widx"), sym("widx2")]]]]]

# Build lock-free cur_w local wake fast paths (empty-queue runnext handoff OR shallow Chase-Lev push, zero cur_w.lock).
# local
def xa_acr_rt_sched_delivery_local_fast():
    return [sym("if"), [sym("and"), [sym("!="), sym("cur_act"), 0], [sym("!="), sym("cur_w"), 0], [sym("=="), sym("widx"), [sym("@l"), sym("cur_w"), 72]], [sym("=="), [sym("@l"), sym("act"), 144], 0], [sym("!="), [sym("@l"), sym("act"), 128], -2], [sym("=="), [sym("@gla"), "acr_sim_seed"], 0]], [sym("let"), [[sym("cl_em1"), sym("i64"), 0]], xa_acr_cl_owner_empty_form(sym("cur_w"), sym("cl_em1")), [sym("if"), [sym("and"), [sym("=="), [sym("@l"), sym("cur_w"), 80], 0], [sym("=="), [sym("@la"), sym("cur_w"), 8], 0], [sym("!="), sym("cl_em1"), 0]], [sym("progn"), [sym("@s"), sym("act"), 16, 0], [sym("if"), [sym("!="), sym("can_direct"), 0], [sym("let"), [[sym("btc"), sym("i64"), [sym("@l"), sym("act"), 32]]], [sym("if"), [sym("and"), [sym("!="), sym("btc"), 0], [sym("!="), [sym("@l"), sym("act"), 24], 0], [sym("=="), [sym("@l"), sym("act"), 248], 0], [sym("=="), [sym("@l"), [sym("+"), sym("btc"), 122960], 0], 0]], [sym("progn"), [sym("@s"), [sym("+"), sym("btc"), 122960], 0, [sym("xor"), sym("payload"), 3]], [sym("@s"), sym("act"), 200, 0], [sym("@s"), sym("act"), 168, 0]]]]], [sym("@s"), sym("act"), 128, 0], [sym("@s"), sym("act"), 56, 0], [sym("let"), [[sym("old_rn"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 80, sym("act")]]], [sym("if"), [sym("!="), sym("old_rn"), 0], xa_acr_cl_push_pub_form(sym("cur_w"), sym("old_rn"), None)], [sym("let"), [[sym("wake_i"), sym("i64"), [sym("if"), [sym("and"), [sym("=="), [sym("@gla"), "acr_idle_nappers"], 0], [sym("!="), [sym("@gla"), "acr_idle_sleepers"], 0]], 1, 0]]], [sym("@unspin"), sym("mlk")], [sym("if"), [sym("!="), sym("old_rn"), 0], [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("cur_w")], [sym("if"), [sym("!="), sym("wake_i"), 0], [sym("call-void"), "rt_acr_signal_sleeping_peer", sym("cur_w")]]], [sym("ret"), 1]]]], [sym("let"), [[sym("cw_cl1"), sym("i64"), 0]], xa_acr_cl_owner_depth_form(sym("cur_w"), sym("cw_cl1")), [sym("let"), [[sym("cdep1"), sym("i64"), [sym("+"), [sym("@la"), sym("cur_w"), 152], sym("cw_cl1")]]], [sym("if"), [sym("or"), [sym("<"), sym("cdep1"), 128], [sym("<="), [sym("@gla"), "acr_nworkers"], 1]], [sym("progn"), [sym("@s"), sym("act"), 16, 0], [sym("if"), [sym("!="), sym("can_direct"), 0], [sym("let"), [[sym("btc"), sym("i64"), [sym("@l"), sym("act"), 32]]], [sym("if"), [sym("and"), [sym("!="), sym("btc"), 0], [sym("!="), [sym("@l"), sym("act"), 24], 0], [sym("=="), [sym("@l"), sym("act"), 248], 0], [sym("=="), [sym("@l"), [sym("+"), sym("btc"), 122960], 0], 0]], [sym("progn"), [sym("@s"), [sym("+"), sym("btc"), 122960], 0, [sym("xor"), sym("payload"), 3]], [sym("@s"), sym("act"), 200, 0], [sym("@s"), sym("act"), 168, 0]]]]], [sym("@s"), sym("act"), 128, 0], [sym("@s"), sym("act"), 56, 0], xa_acr_cl_push_pub_form(sym("cur_w"), sym("act"), None), [sym("@unspin"), sym("mlk")], [sym("if"), [sym("and"), [sym("!="), [sym("@gla"), "acr_steal_enabled"], 0], [sym(">"), [sym("@gla"), "acr_nworkers"], 1]], [sym("progn"), [sym("fence")], [sym("if"), [sym("and"), [sym("=="), [sym("@gla"), "acr_idle_nappers"], 0], [sym("!="), [sym("@gla"), "acr_idle_sleepers"], 0]], [sym("call-void"), "rt_acr_signal_sleeping_peer", sym("cur_w")]]]], [sym("ret"), 1]]]]]]]]

# Assemble the mailbox delivery routine without introducing runtime calls.
# local
def xa_acr_rt_sched_delivery():
    return [[sym("routine"), "rt_acr_deliver_msg", [[sym("act"), sym("i64")], [sym("payload"), sym("i64")], [sym("immediate"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("if"), [sym("!="), [sym("@gla"), "acr_glane_any"], 0], [sym("if"), [sym("and"), [sym("=="), sym("immediate"), 1], [sym(">="), [sym("@l"), sym("act"), 8], 0]], [sym("let"), [[sym("gh0"), sym("i64"), [sym("@la"), sym("act"), 152]]], [sym("if"), [sym("!="), [sym("and"), sym("gh0"), 1], 0], [sym("ret"), 0]], [sym("if"), [sym("and"), [sym("!="), [sym("and"), sym("gh0"), 2], 0], [sym("!="), [sym("@la"), sym("act"), 16], 4]], [sym("let"), [[sym("gr"), sym("i64"), [sym("call"), "rt_acr_glane_push", sym("act"), sym("payload")]]], [sym("if"), [sym(">"), sym("gr"), 0], [sym("ret"), 1]], [sym("if"), [sym("=="), sym("gr"), -3], [sym("ret"), 0]]]]]]], [sym("let"), [[sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64]], [sym("notify"), sym("i64"), 0], [sym("can_direct"), sym("i64"), 0]], [sym("if"), [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0, 1], 0], [sym("progn"), [sym("if"), [sym("and"), [sym("!="), [sym("@gla"), "acr_glane_any"], 0], [sym("=="), sym("immediate"), 1], [sym(">="), [sym("@l"), sym("act"), 8], 0], [sym("!="), [sym("and"), [sym("@la"), sym("act"), 152], 2], 0]], [sym("let"), [[sym("gr"), sym("i64"), [sym("call"), "rt_acr_glane_push", sym("act"), sym("payload")]]], [sym("if"), [sym(">"), sym("gr"), 0], [sym("ret"), 1]], [sym("if"), [sym("=="), sym("gr"), -3], [sym("ret"), 0]]]], [sym("call-void"), "rt_spin_lock", sym("mlk")], [sym("impl"), [sym("acr-lib"), [sym("progn")]], [sym("portable"), [sym("if"), [sym("and"), [sym("=="), sym("immediate"), 1], [sym("!="), [sym("@l"), sym("act"), 88], 0], [sym(">="), [sym("@l"), sym("act"), 8], 0], [sym("!="), [sym("@la"), sym("act"), 16], 4], [sym("=="), [sym("@l"), sym("act"), 152], 0], [sym(">="), [sym("@gl"), "acr_live_actors"], 256], [sym(">="), [sym("@gla"), "acr_max_mbox"], 65536], [sym("=="), [sym("@gla"), "acr_sim_seed"], 0]], [sym("progn"), [sym("@gsr"), "acr_glane_any", 1], [sym("@sr"), sym("act"), 152, 2]]]]]]], [sym("if"), [sym("=="), [sym("@l"), sym("act"), 88], 0], [sym("progn"), [sym("@unspin"), sym("mlk")], [sym("ret"), 0]]], [sym("if"), [sym("<"), [sym("@l"), sym("act"), 8], 0], [sym("progn"), [sym("if"), [sym("or"), [sym("!="), [sym("@gla"), "acr_mlane_head"], 0], [sym("!="), [sym("@gl"), "acr_mlane_ovf"], 0]], [sym("if"), [sym("<"), [sym("call"), "rt_acr_mlane_spill_locked", sym("act")], 0], [sym("progn"), [sym("@unspin"), sym("mlk")], [sym("ret"), -2]]]], xa_acr_rt_sched_delivery_mailbox(), [sym("if"), [sym("!="), sym("notify"), 0], [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("act")], 152, 1]], [sym("call-void"), "rt_spin_unlock", sym("mlk")], [sym("if"), [sym("and"), [sym("!="), sym("notify"), 0], [sym("!="), [sym("@la"), sym("act"), 120], 0]], [sym("sys-void"), sym("futex"), [sym("+"), sym("act"), 152], 129, 1, 0, 0, 0]], [sym("ret"), 1]]], [sym("if"), [sym("!="), [sym("@gla"), "acr_glane_any"], 0], [sym("let"), [[sym("gh"), sym("i64"), [sym("@la"), sym("act"), 152]]], [sym("if"), [sym("and"), [sym("!="), [sym("shr"), sym("gh"), 48], 0], [sym("=="), [sym("and"), sym("gh"), 1], 0]], [sym("if"), [sym("<"), [sym("call"), "rt_acr_glane_spill_locked", sym("act")], 0], [sym("progn"), [sym("@unspin"), sym("mlk")], [sym("ret"), -2]]]]]], xa_acr_rt_sched_delivery_mailbox(), [sym("if"), [sym("!="), [sym("@la"), sym("act"), 16], 4], [sym("progn"), [sym("impl"), [sym("acr-lib"), [sym("progn")]], [sym("portable"), [sym("if"), [sym("and"), [sym("=="), sym("immediate"), 1], [sym(">="), [sym("@l"), sym("act"), 168], 128], [sym("=="), [sym("@l"), sym("act"), 152], 0], [sym(">="), [sym("@gla"), "acr_max_mbox"], 65536], [sym("=="), [sym("@gla"), "acr_sim_seed"], 0]], [sym("progn"), [sym("@gsr"), "acr_glane_any", 1], [sym("@sr"), sym("act"), 152, 2]]]]], [sym("@unspin"), sym("mlk")], [sym("ret"), 1]]], [sym("let*"), [[sym("widx"), sym("i64"), [sym("@la"), sym("act"), 8]], [sym("warr"), sym("i64"), [sym("@gla"), "acr_workers_ptr"]], [sym("cur_tc"), sym("i64"), [sym("tc-load"), sym("base")]], [sym("cur_act"), sym("i64"), [sym("@l"), [sym("+"), sym("cur_tc"), 122888], 0]], [sym("cur_w"), sym("i64"), [sym("@l"), [sym("+"), sym("cur_tc"), 122896], 0]], [sym("w"), sym("i64"), 0], [sym("need_wake"), sym("i64"), 0], [sym("wake_peer"), sym("i64"), 0], [sym("wake_idle"), sym("i64"), 0], [sym("handoff"), sym("i64"), 0]], xa_acr_rt_sched_delivery_local_fast(), [sym("if"), [sym("and"), [sym("=="), [sym("@la"), sym("act"), 128], 0], [sym("=="), [sym("@la"), sym("act"), 144], 0], [sym("=="), [sym("@la"), sym("act"), 16], 4], [sym("or"), [sym("=="), sym("cur_w"), 0], [sym("!="), sym("widx"), [sym("@l"), sym("cur_w"), 72]], [sym("!="), sym("cur_act"), 0]], [sym("=="), [sym("@gla"), "acr_sim_seed"], 0]], [sym("if"), [sym("!="), [sym("call"), "rt_acr_deliver_remote_lf", sym("act"), sym("mlk"), [sym("+"), sym("warr"), [sym("*"), sym("widx"), 192]], sym("cur_w"), sym("cur_act"), sym("can_direct"), sym("payload"), [sym("if"), [sym("and"), [sym("!="), sym("cur_w"), 0], [sym("=="), sym("widx"), [sym("@l"), sym("cur_w"), 72]]], 1, 0]], 0], [sym("ret"), 1]]], xa_acr_rt_sched_delivery_wake_loop(), [sym("@unspin"), sym("mlk")], [sym("if"), [sym("!="), sym("need_wake"), 0], [sym("call-void"), "rt_acr_signal_worker", sym("w"), sym("need_wake")]], [sym("if"), [sym("and"), [sym("!="), sym("wake_peer"), 0], [sym("=="), sym("need_wake"), 0]], [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]], [sym("if"), [sym("!="), sym("wake_idle"), 0], [sym("call-void"), "rt_acr_signal_sleeping_peer", sym("w")]], [sym("ret"), 1]]]]]

# Emit receiver handoff and local monitor delivery routines.
# local
def xa_acr_rt_sched_handoff():
    return [
        [
            sym("routine"),
            "rt_acr_finish_handoff",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("@l"), [sym("+"), [sym("tc-load"), sym("base")], 122896], 0]]],
                [
                    sym("if"),
                    [sym("!="), sym("w"), 0],
                    [
                        sym("let"),
                        [[sym("prev"), sym("i64"), [sym("@l"), sym("w"), 96]]],
                        [
                            sym("if"),
                            [sym("!="), sym("prev"), 0],
                            [sym("progn"), [sym("@s"), sym("w"), 96, 0], [sym("@sr"), sym("prev"), 64, 0]]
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
                    [sym("w"), sym("i64"), [sym("@l"), [sym("+"), sym("tc"), 122896], 0]],
                    [sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("w"), 0],
                    [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("mlk")], [sym("ret"), 0]]
                ],
                [
                    sym("let"),
                    [[sym("streak"), sym("i64"), [sym("@l"), sym("w"), 120]]],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym(">="), sym("streak"), 64],
                            [sym("=="), [sym("@la"), sym("w"), 80], 0],
                            [sym("=="), [sym("@la"), sym("act"), 192], 2],
                            [sym("!="), [sym("shr"), [sym("@la"), sym("act"), 152], 48], 0],
                            [sym(">"), [sym("@gl"), "acr_tc_attached"], [sym("@gl"), "acr_tc_eff_cap"]]
                        ],
                        [sym("progn"), [sym("@unspin"), sym("mlk")], [sym("ret"), 0]]
                    ],
                    [
                        sym("let"),
                        [[sym("next"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 80, 0]]],
                        [
                            sym("if"),
                            [sym("=="), sym("next"), 0],
                            [sym("progn"), [sym("@unspin"), sym("mlk")], [sym("ret"), 0]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), [sym("@l"), sym("next"), 24], 0],
                                [sym("=="), [sym("@l"), sym("next"), 32], 0]
                            ],
                            [
                                sym("progn"),
                                [sym("@sr"), sym("w"), 80, sym("next")],
                                [sym("@unspin"), sym("mlk")],
                                [sym("ret"), 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("@la"), sym("act"), 152], 0],
                            [sym("@sr"), sym("act"), 16, 4],
                            [
                                sym("progn"),
                                [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("act")], 16, 4],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("shr"), [sym("@la"), sym("act"), 152], 48], 0],
                                    [
                                        sym("progn"),
                                        [sym("@s"), sym("act"), 16, 1],
                                        [sym("@sr"), sym("w"), 80, sym("next")],
                                        [sym("@unspin"), sym("mlk")],
                                        [sym("ret"), 0]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("ntc"), sym("i64"), [sym("@l"), sym("next"), 32]]],
                            [sym("@s"), [sym("+"), sym("ntc"), 122896], 0, sym("w")],
                            [sym("@s"), sym("act"), 120, [sym("+"), [sym("@l"), sym("act"), 120], 1]],
                            [sym("@s"), sym("act"), 128, 0],
                            [sym("@s"), sym("next"), 16, 1],
                            [sym("@s"), [sym("+"), sym("ntc"), 122912], 0, 0],
                            [sym("@s"), [sym("+"), sym("ntc"), 122928], 0, 0],
                            [
                                sym("if"),
                                [sym("=="), [sym("@la"), sym("next"), 192], 2],
                                [sym("@s"), [sym("+"), sym("ntc"), 122880], 0, 0]
                            ],
                            [sym("@s"), sym("w"), 88, sym("next")],
                            [sym("@s"), sym("w"), 96, sym("act")],
                            [sym("@sr"), sym("w"), 120, [sym("+"), sym("streak"), 1]],
                            [
                                sym("call-void"),
                                "rt_acr_ctx_switch",
                                [sym("+"), sym("act"), 24],
                                [sym("@l"), sym("next"), 24],
                                sym("ntc")
                            ],
                            [
                                sym("let"),
                                [[sym("w2"), sym("i64"), [sym("@l"), [sym("+"), [sym("tc-load"), sym("base")], 122896], 0]]],
                                [
                                    sym("if"),
                                    [sym("!="), sym("w2"), 0],
                                    [
                                        sym("let"),
                                        [[sym("prev"), sym("i64"), [sym("@l"), sym("w2"), 96]]],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("prev"), 0],
                                            [sym("progn"), [sym("@s"), sym("w2"), 96, 0], [sym("@sr"), sym("prev"), 64, 0]]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("ret"), 1]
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
                    [sym("lid"), sym("i64"), [sym("shr"), sym("word"), 4]],
                    [sym("err_bit"), sym("i64"), [sym("and"), [sym("shr"), sym("word"), 3], 1]],
                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 16]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("p"), 0],
                    [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [None]]]
                ],
                [sym("@s"), sym("p"), 0, 4168],
                [sym("@s"), sym("p"), 8, sym("lid")],
                [
                    sym("let"),
                    [
                        [sym("pid_val"), sym("val"), [sym("i64->val"), [sym("or"), sym("p"), 5]]],
                        [sym("dn_w"), sym("i64"), [sym("@gla"), "acr_sym_down"]],
                        [
                            sym("rsn_addr"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("err_bit"), 0],
                                [sym("sym-addr"), "acr_sym_normal"],
                                [sym("sym-addr"), "acr_sym_error"]
                            ]
                        ],
                        [sym("rsn_w"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("dn_w"), 0],
                        [
                            sym("progn"),
                            [
                                sym("set!"),
                                sym("dn_w"),
                                [sym("val->i64"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_down"]]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("dn_w"), 7], 3],
                                [sym("@gsr"), "acr_sym_down", sym("dn_w")]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("rsn_w"), [sym("@la"), sym("rsn_addr"), 0]],
                    [
                        sym("if"),
                        [sym("=="), sym("rsn_w"), 0],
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
                                            [sym("=="), sym("err_bit"), 0],
                                            [sym("data"), "acr_d_sym_normal"],
                                            [sym("data"), "acr_d_sym_error"]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("rsn_w"), 7], 3],
                                [sym("@sr"), sym("rsn_addr"), 0, sym("rsn_w")]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("tail1"), sym("val"), [sym("call"), "rt_b_cons", [sym("i64->val"), sym("rsn_w")], [None]]],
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
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("cached"), sym("i64"), [sym("@l"), sym("w"), 104]],
                    [
                        sym("borrowed"),
                        sym("b1"),
                        [
                            sym("and"),
                            [sym("!="), sym("cached"), 0],
                            [sym("=="), [sym("@l"), sym("w"), 112], sym("wid")],
                            [sym("!="), [sym("@la"), sym("cached"), 88], 0]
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
                    [sym("!="), sym("wact"), 0],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym("!="), [sym("@la"), sym("wact"), 88], 0],
                            [
                                sym("if"),
                                [sym("=="), [sym("shr"), sym("raw_pid"), 32], 0],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("packed"),
                                            sym("i64"),
                                            [
                                                sym("or"),
                                                [sym("shl"), sym("raw_pid"), 4],
                                                [sym("or"), [sym("if"), [sym("=="), sym("is_err"), 0], 0, 8], 2]
                                            ]
                                        ]
                                    ],
                                    [sym("call"), "rt_acr_deliver_msg", sym("wact"), sym("packed"), 1]
                                ],
                                [
                                    sym("let"),
                                    [[sym("enc"), sym("i64"), [sym("call"), "rt_acr_msg_alloc"]]],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("enc"), 0],
                                        [
                                            sym("let"),
                                            [
                                                [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("enc"), 24]]],
                                                [
                                                    sym("msg"),
                                                    sym("i64"),
                                                    [
                                                        sym("val->i64"),
                                                        [
                                                            sym("if"),
                                                            [sym("=="), sym("is_err"), 0],
                                                            [sym("data"), "acr_d_down_normal"],
                                                            [sym("data"), "acr_d_down_error"]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [sym("memcpy"), sym("p"), [sym("i64->ptr"), sym("msg")], 32],
                                            [sym("store"), sym("i64"), sym("p"), 12, sym("raw_pid")],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("is_err"), 0],
                                                [sym("store"), sym("i8"), sym("p"), 32, [sym("trunc"), sym("i8"), 0]]
                                            ],
                                            [sym("@s"), sym("enc"), 16, [sym("if"), [sym("=="), sym("is_err"), 0], 33, 32]],
                                            [
                                                sym("if"),
                                                [sym("<="), [sym("call"), "rt_acr_deliver_msg", sym("wact"), sym("enc"), 0], 0],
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
    ]

# Emit off-stack actor cleanup and descriptor retirement.
# local
def xa_acr_rt_sched_reap():
    return [
        [
            sym("routine"),
            "rt_acr_reap_actor",
            [[sym("w"), sym("i64")], [sym("act"), sym("i64")], [sym("is_err"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("sb"), sym("i64"), [sym("@l"), sym("act"), 40]],
                    [sym("ssz"), sym("i64"), [sym("@l"), sym("act"), 48]],
                    [sym("atc"), sym("i64"), [sym("@l"), sym("act"), 32]],
                    [
                        sym("saved_ns"),
                        sym("i64"),
                        [sym("if"), [sym("!="), sym("atc"), 0], [sym("@l"), [sym("+"), sym("atc"), 122968], 0], 0]
                    ],
                    [
                        sym("saved_rb"),
                        sym("i64"),
                        [sym("if"), [sym("!="), sym("atc"), 0], [sym("@l"), [sym("+"), sym("atc"), 122976], 0], 0]
                    ],
                    [sym("pcap"), sym("i64"), [sym("@gla"), "acr_pool_cap"]],
                    [sym("cur_stk_sz"), sym("i64"), [sym("@gla"), "acr_stack_bytes"]],
                    [sym("pooled"), sym("i64"), 0],
                    [sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64]],
                    [sym("mons"), sym("i64"), 0],
                    [sym("imon"), sym("i64"), 0],
                    [sym("mhead"), sym("i64"), 0],
                    [sym("ghead"), sym("i64"), 0],
                    [sym("amsg"), sym("i64"), 0]
                ],
                [sym("@s"), sym("act"), 24, 0],
                [
                    sym("let"),
                    [[sym("pblk"), sym("i64"), [sym("@l"), sym("act"), 248]]],
                    [
                        sym("if"),
                        [sym("!="), sym("pblk"), 0],
                        [sym("progn"), [sym("@s"), sym("act"), 248, 0], [sym("call-void"), "rt_acr_cblk_free", sym("pblk")]]
                    ]
                ],
                [sym("@spin"), sym("mlk")],
                [sym("@s"), sym("act"), 32, 0],
                [sym("@sr"), sym("act"), 88, 0],
                [
                    sym("if"),
                    [sym("!="), [sym("@l"), sym("act"), 152], 0],
                    [
                        sym("set!"),
                        sym("ghead"),
                        [sym("and"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("act")], 152, 1], 281474976710652]
                    ]
                ],
                [sym("set!"), sym("mons"), [sym("@l"), sym("act"), 96]],
                [sym("@s"), sym("act"), 96, 0],
                [sym("set!"), sym("imon"), [sym("@l"), sym("act"), 240]],
                [sym("@s"), sym("act"), 240, 0],
                [sym("set!"), sym("mhead"), [sym("@l"), sym("act"), 72]],
                [sym("@s"), sym("act"), 72, 0],
                [sym("@s"), sym("act"), 80, 0],
                [sym("@s"), sym("act"), 168, 0],
                [sym("@s"), sym("act"), 200, 0],
                [sym("set!"), sym("amsg"), [sym("@l"), sym("act"), 112]],
                [sym("@s"), sym("act"), 112, 0],
                [sym("store"), sym("val"), [sym("i64->ptr"), sym("act")], 104, [None]],
                [sym("@unspin"), sym("mlk")],
                [sym("@s"), sym("act"), 40, 0],
                [sym("@s"), sym("act"), 48, 0],
                [
                    sym("if"),
                    [sym("!="), sym("atc"), 0],
                    [
                        sym("let"),
                        [
                            [sym("sc_act"), sym("i64"), [sym("@l"), [sym("+"), sym("atc"), 122944], 0]],
                            [sym("sc_lid"), sym("i64"), [sym("@l"), [sym("+"), sym("atc"), 122952], 0]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("sc_act"), 0],
                            [
                                sym("progn"),
                                [sym("@s"), [sym("+"), sym("atc"), 122944], 0, 0],
                                [sym("@s"), [sym("+"), sym("atc"), 122952], 0, 0],
                                [
                                    sym("let"),
                                    [[sym("old_wc"), sym("i64"), [sym("@l"), sym("w"), 104]]],
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("=="), sym("sc_act"), sym("act")],
                                            [sym("=="), sym("old_wc"), sym("sc_act")],
                                            [sym("=="), [sym("@la"), sym("sc_act"), 88], 0]
                                        ],
                                        [sym("call-void"), "rt_acr_desc_release", sym("sc_act")],
                                        [
                                            sym("progn"),
                                            [sym("@s"), sym("w"), 104, sym("sc_act")],
                                            [sym("@s"), sym("w"), 112, sym("sc_lid")],
                                            [sym("if"), [sym("!="), sym("old_wc"), 0], [sym("call-void"), "rt_acr_desc_release", sym("old_wc")]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("if"), [sym("!="), sym("atc"), 0], [sym("call-void"), "rt_acr_tc_ffi_release", sym("atc")]],
                [
                    sym("if"),
                    [sym("!="), sym("atc"), 0],
                    [
                        sym("let*"),
                        [
                            [sym("slab_r"), sym("i64"), [sym("@gla"), "acr_slab_enabled"]],
                            [
                                sym("cns"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("slab_r"), 0],
                                    [sym("+"), sym("atc"), 123008],
                                    [sym("+"), [sym("+"), sym("sb"), sym("ssz")], 3456]
                                ]
                            ],
                            [sym("bnsz"), sym("i64"), [sym("@gla"), "acr_nursery_bytes"]]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("!="), sym("saved_ns"), 0], [sym("!="), sym("saved_ns"), sym("cns")]],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_acr_nur_free", sym("saved_ns"), sym("bnsz")],
                                [sym("set!"), sym("saved_ns"), 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("saved_rb"), 0],
                                [sym("!="), sym("saved_rb"), [sym("+"), sym("cns"), sym("bnsz")]]
                            ],
                            [
                                sym("progn"),
                                [sym("sys-void"), sym("munmap"), sym("saved_rb"), 4096],
                                [sym("set!"), sym("saved_rb"), 0]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym(">"), sym("pcap"), 0],
                        [sym("!="), sym("sb"), 0],
                        [sym("!="), sym("atc"), 0],
                        [sym("=="), sym("ssz"), sym("cur_stk_sz")],
                        [sym(">"), sym("ssz"), 4096],
                        [sym("=="), [sym("@gla"), "acr_slab_enabled"], 0],
                        [sym("<"), [sym("@la"), sym("w"), 136], sym("pcap")]
                    ],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_acr_scrub_tc", sym("atc")],
                        [sym("call-void"), "rt_spin_lock", sym("w")],
                        [
                            sym("let"),
                            [[sym("pcnt"), sym("i64"), [sym("@l"), sym("w"), 136]]],
                            [
                                sym("if"),
                                [sym("<"), sym("pcnt"), sym("pcap")],
                                [
                                    sym("let"),
                                    [[sym("phead"), sym("i64"), [sym("@l"), sym("w"), 128]]],
                                    [sym("@s"), [sym("+"), sym("atc"), 122944], 0, sym("phead")],
                                    [sym("@s"), [sym("+"), sym("atc"), 122952], 0, sym("sb")],
                                    [sym("@s"), [sym("+"), sym("atc"), 122960], 0, sym("ssz")],
                                    [sym("@s"), [sym("+"), sym("atc"), 122968], 0, sym("saved_ns")],
                                    [sym("@s"), [sym("+"), sym("atc"), 122976], 0, sym("saved_rb")],
                                    [sym("@s"), sym("w"), 128, sym("atc")],
                                    [sym("@s"), sym("w"), 136, [sym("+"), sym("pcnt"), 1]],
                                    [sym("set!"), sym("pooled"), 1]
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_spin_unlock", sym("w")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), [sym("@gla"), "acr_slab_enabled"], 0], [sym("!="), sym("atc"), 0]],
                    [
                        sym("if"),
                        [sym("!="), sym("atc"), [sym("@l"), [sym("@l"), sym("w"), 48], 124104]],
                        [sym("call-void"), "rt_acr_tc_put", sym("atc")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("pooled"), 0],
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
                        [sym("stc_r"), sym("i64"), [sym("@l"), sym("w"), 48]],
                        [sym("ldp"), sym("i64"), [sym("+"), sym("stc_r"), 127576]]
                    ],
                    [sym("@s"), sym("ldp"), 0, [sym("-"), [sym("@l"), sym("ldp"), 0], 1]],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), [sym("@l"), [sym("+"), sym("stc_r"), 127592], 0], 0],
                            [sym("<="), [sym("@gl"), "acr_live_actors"], 256],
                            [sym("=="), [sym("@gl"), "acr_tc_eff_cap"], [sym("@gl"), "acr_tc_cache"]]
                        ],
                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0, -1],
                        [sym("call-void"), "rt_acr_live_put", sym("stc_r"), 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("ghead"), 0],
                    [sym("call-void"), "rt_acr_mlane_free_list", sym("ghead")]
                ],
                [sym("if"), [sym("u>"), sym("amsg"), 15], [sym("call-void"), "rt_acr_sarg_free", sym("amsg")]],
                [
                    sym("let"),
                    [[sym("cur"), sym("i64"), sym("mhead")]],
                    [
                        sym("while"),
                        [sym("!="), sym("cur"), 0],
                        [
                            sym("let"),
                            [[sym("nxt"), sym("i64"), [sym("@l"), sym("cur"), 0]]],
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("@l"), sym("cur"), 16], [sym("shl"), 1, 57]], 0],
                                [sym("call-void"), "rt_acr_mv_drop", sym("cur")],
                                [sym("call-void"), "rt_acr_msg_free", sym("cur")]
                            ],
                            [sym("set!"), sym("cur"), sym("nxt")]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("@la"), sym("act"), 176], 0],
                    [sym("call-void"), "rt_acr_propagate_links", sym("act"), sym("is_err")]
                ],
                [
                    sym("impl"),
                    [sym("acr-no-node"), [sym("progn")]],
                    [
                        sym("portable"),
                        [
                            sym("let"),
                            [[sym("lid_r"), sym("i64"), [sym("and"), [sym("@l"), sym("act"), 0], 4294967295]]],
                            [
                                sym("if"),
                                [sym("!="), [sym("@gla"), "acr_rwatch_cnt"], 0],
                                [sym("call-void"), "rt_acr_rwatch_on_exit", sym("lid_r"), sym("is_err")]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("@gla"), "acr_rmon_head"], 0],
                                [sym("call-void"), "rt_acr_rmon_purge_watcher", sym("lid_r")]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), sym("imon"), 0], [sym("!="), sym("mons"), 0]],
                    [
                        sym("let*"),
                        [
                            [sym("nid"), sym("i64"), [sym("@gla"), "rt_node_id"]],
                            [sym("lid"), sym("i64"), [sym("and"), [sym("@l"), sym("act"), 0], 4294967295]],
                            [sym("raw_pid"), sym("i64"), [sym("or"), [sym("shl"), sym("nid"), 32], sym("lid")]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("imon"), 0],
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
                                [sym("!="), sym("mc"), 0],
                                [
                                    sym("let"),
                                    [
                                        [sym("wid"), sym("i64"), [sym("@l"), sym("mc"), 0]],
                                        [sym("nxt"), sym("i64"), [sym("@l"), sym("mc"), 8]]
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
    ]

# Emit the allocation failure path for an actor without a slab slot.
# local
def xa_acr_rt_sched_slot_oom():
    return [
        [
            sym("routine"),
            "rt_acr_slot_oom",
            [[sym("w"), sym("i64")], [sym("act"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("tc"), sym("i64"), [sym("@l"), sym("act"), 32]]],
                [
                    sym("if"),
                    [sym("!="), sym("tc"), 0],
                    [
                        sym("let"),
                        [
                            [sym("os"), sym("i64"), [sym("@l"), sym("tc"), 40]],
                            [sym("oe"), sym("i64"), [sym("@l"), sym("tc"), 48]],
                            [sym("ob"), sym("i64"), [sym("@l"), sym("tc"), 56]]
                        ],
                        [sym("call-void"), "rt_w2p_sbin_release_all_tc", sym("tc"), 1],
                        [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 0],
                        [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")],
                        [sym("call-void"), "rt_w1s_fut_weak_unmap_tab", sym("tc")],
                        [
                            sym("let"),
                            [[sym("os_split"), sym("i64"), [sym("@l"), [sym("+"), sym("tc"), 184], 0]]],
                            [sym("if"), [sym("!="), sym("os_split"), 0], [sym("@s"), [sym("+"), sym("tc"), 184], 0, 0]],
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("os"), 0], [sym("u>"), sym("oe"), sym("os")]],
                                [
                                    sym("if"),
                                    [sym("!="), sym("os_split"), 0],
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
                        [sym("@s"), sym("tc"), 40, 0],
                        [sym("@s"), sym("tc"), 48, 0],
                        [sym("@s"), sym("tc"), 56, 0]
                    ]
                ],
                [sym("call-void"), "rt_acr_reap_actor", sym("w"), sym("act"), 1]
            ]
        ]
    ]

# Build the locked timer-scan, seeded-simulator, and fallback actor selection branch.
# local
def xa_acr_rt_sched_worker_select_locked():
    return [sym("let"), [[sym("preempt_hog"), sym("i64"), [sym("if"), [sym("=="), sym("w_locked"), 2], 1, 0]]], [sym("if"), [sym("=="), sym("w_locked"), 0], [sym("@spin"), sym("w")], [sym("set!"), sym("w_locked"), 0]], xa_acr_cl_flush_load_locked_form(sym("w"), sym("tc")), [sym("let"), [[sym("th"), sym("i64"), [sym("@l"), sym("w"), 24]], [sym("now"), sym("i64"), 0], [sym("cl_em"), sym("i64"), 0]], xa_acr_cl_owner_empty_form(sym("w"), sym("cl_em")), [sym("if"), [sym("!="), [sym("@l"), [sym("+"), sym("tc"), 126472], 0], 0], [sym("let"), [[sym("all_p"), sym("i64"), [sym("if"), [sym("or"), [sym("=="), [sym("and"), sym("tk"), 15], 0], [sym("and"), [sym("=="), [sym("@l"), sym("w"), 80], 0], [sym("=="), [sym("@l"), sym("w"), 8], 0], [sym("!="), sym("cl_em"), 0], [sym("=="), [sym("@la"), [sym("+"), sym("tc"), 130304], 0], 0]]], 1, 0]]], [sym("if"), [sym("or"), [sym("!="), sym("all_p"), 0], [sym(">="), [sym("-"), sym("tk"), [sym("@l"), [sym("+"), sym("tc"), 126480], 0]], 2]], [sym("let-mv"), [[sym("rq"), sym("i64")], [sym("anow"), sym("i64")]], [sym("call"), "rt_acr_arm_pending_locked", sym("w"), sym("tc"), sym("tk"), sym("all_p")], [sym("if"), [sym("!="), sym("rq"), 0], [sym("set!"), sym("pushed_timer"), 1]], [sym("set!"), sym("now"), sym("anow")], [sym("set!"), sym("th"), [sym("@l"), sym("w"), 24]]]]]], [sym("if"), [sym("and"), [sym("!="), sym("th"), 0], [sym("!="), [sym("@l"), sym("th"), 0], 0], [sym("or"), [sym("=="), [sym("and"), sym("tk"), 15], 0], [sym("and"), [sym("=="), [sym("@l"), sym("w"), 80], 0], [sym("=="), [sym("@l"), sym("w"), 8], 0], [sym("!="), sym("cl_em"), 0], [sym("=="), [sym("@la"), [sym("+"), sym("tc"), 130304], 0], 0]]]], [sym("let"), [[sym("fired"), sym("i64"), 0]], [sym("if"), [sym("=="), sym("now"), 0], [sym("set!"), sym("now"), [sym("call"), "rt_acr_clock_now", sym("tc")]]], [sym("while"), [sym("and"), [sym("!="), sym("th"), 0], [sym("!="), [sym("@l"), sym("th"), 0], 0], [sym("<"), sym("fired"), 1024], [sym("or"), [sym("<"), sym("now"), 0], [sym(">="), sym("now"), [sym("@l"), sym("th"), 16]]]], [sym("let"), [[sym("cur"), sym("i64"), [sym("@l"), sym("th"), 24]], [sym("dl"), sym("i64"), [sym("@l"), sym("th"), 16]]], [sym("call-void"), "rt_acr_theap_delete", sym("th"), 0], [sym("@s"), sym("cur"), 136, 0], [sym("@s"), sym("cur"), 144, 0], [sym("if"), [sym("and"), [sym("=="), [sym("@l"), sym("cur"), 16], 4], [sym("=="), [sym("@l"), sym("cur"), 128], sym("dl")]], [sym("let-mv"), [[sym("_old_tm"), sym("i64")], [sym("tm_ok"), sym("b1")]], [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16, 4, 0], [sym("if"), sym("tm_ok"), [sym("progn"), [sym("@s"), sym("cur"), 128, -1], [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("cur")], [sym("set!"), sym("pushed_timer"), 1]]]]], [sym("call-void"), "rt_acr_desc_release", sym("cur")], [sym("set!"), sym("fired"), [sym("+"), sym("fired"), 1]]]], [sym("if"), [sym("and"), [sym("!="), sym("th"), 0], [sym("!="), [sym("@l"), sym("th"), 0], 0]], [sym("set!"), sym("min_dl"), [sym("@l"), sym("th"), 16]]]]]], [sym("let"), [[sym("unlocked"), sym("i64"), 0]], [sym("if"), [sym("!="), sym("sim"), 0], [sym("if"), [sym("!="), [sym("@gla"), "acr_sim_started"], 0], [sym("set!"), sym("act"), [sym("call"), "rt_acr_pop_ready", sym("w")]]], [sym("progn"), [sym("if"), [sym("and"), [sym("!="), sym("preempt_hog"), 0], [sym("=="), [sym("@l"), sym("w"), 8], [sym("@l"), sym("w"), 16]]], [sym("progn"), xa_acr_cl_pop_top_form(sym("w"), sym("act")), [sym("if"), [sym("!="), sym("act"), 0], [sym("@s"), sym("act"), 16, 1]]]], [sym("if"), [sym("and"), [sym("=="), sym("act"), 0], [sym("=="), sym("pushed_timer"), 0], [sym("or"), [sym(">="), sym("streak"), 64], [sym("=="), [sym("and"), sym("tk"), 127], 64]], [sym("!="), [sym("@la"), [sym("+"), sym("tc"), 130304], 0], 0]], [sym("progn"), [sym("@unspin"), sym("w")], [sym("set!"), sym("unlocked"), 1], [sym("set!"), sym("act"), [sym("call"), "rt_acr_inbox_drain", sym("w"), sym("tc")]]]], [sym("if"), [sym("=="), sym("act"), 0], [sym("if"), [sym("and"), [sym("!="), [sym("@l"), sym("w"), 8], 0], [sym("or"), [sym("!="), sym("pushed_timer"), 0], [sym(">="), sym("streak"), 64], [sym("=="), [sym("and"), sym("tk"), 63], 0]]], [sym("let"), [[sym("rn"), sym("i64"), [sym("if"), [sym("and"), [sym("=="), sym("preempt_hog"), 0], [sym("!="), [sym("@la"), sym("w"), 80], 0]], [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 80, 0], 0]]], [sym("if"), [sym("!="), sym("rn"), 0], [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("rn")]], xa_acr_cl_drain_ovf_unlock_form(sym("w"), sym("tc"), sym("act")), [sym("set!"), sym("unlocked"), 1]], [sym("progn"), [sym("if"), [sym("and"), [sym("=="), [sym("and"), sym("tk"), 15], 0], [sym("=="), sym("preempt_hog"), 0]], [sym("progn"), xa_acr_cl_pop_top_form(sym("w"), sym("act")), [sym("if"), [sym("!="), sym("act"), 0], [sym("@s"), sym("act"), 16, 1]]]], [sym("if"), [sym("=="), sym("act"), 0], [sym("progn"), [sym("set!"), sym("act"), [sym("if"), [sym("!="), [sym("@la"), sym("w"), 80], 0], [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 80, 0], 0]], [sym("if"), [sym("!="), sym("act"), 0], [sym("@s"), sym("act"), 16, 1], [sym("progn"), xa_acr_cl_pop_bottom_form(sym("w"), sym("act")), [sym("if"), [sym("!="), sym("act"), 0], [sym("@s"), sym("act"), 16, 1], [sym("if"), [sym("!="), [sym("@l"), sym("w"), 8], 0], [sym("progn"), xa_acr_cl_drain_ovf_unlock_form(sym("w"), sym("tc"), sym("act")), [sym("set!"), sym("unlocked"), 1]]]]]]]]]]]]], [sym("if"), [sym("=="), sym("unlocked"), 0], [sym("@unspin"), sym("w")]], [sym("if"), [sym("and"), [sym("=="), sym("act"), 0], [sym("=="), sym("sim"), 0], [sym("!="), [sym("@la"), [sym("+"), sym("tc"), 130304], 0], 0]], [sym("set!"), sym("act"), [sym("call"), "rt_acr_inbox_drain", sym("w"), sym("tc")]]], [sym("if"), [sym("and"), [sym("!="), sym("pushed_timer"), 0], [sym("or"), [sym("!="), [sym("@la"), sym("w"), 8], 0], [sym(">"), [sym("@l"), [sym("+"), sym("tc"), 128064], 0], [sym("@l"), [sym("+"), sym("tc"), 128072], 0]]]], [sym("set!"), sym("wake_peer_t"), 1]], [sym("if"), [sym("!="), sym("wake_peer_t"), 0], [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]]]]

# Build lock-free Split Chase-Lev actor selection with fallback to the locked timer/inbox path.
# local
def xa_acr_rt_sched_worker_select():
    return [sym("let*"), [[sym("tk"), sym("i64"), [sym("+"), [sym("@l"), sym("w"), 144], 1]], [sym("streak"), sym("i64"), [sym("@l"), sym("w"), 120]], [sym("th0"), sym("i64"), [sym("@la"), sym("w"), 24]], [sym("has_arm"), sym("i64"), [sym("if"), [sym("!="), [sym("@l"), [sym("+"), sym("tc"), 126472], 0], 0], 1, 0]], [sym("has_th"), sym("i64"), [sym("if"), [sym("and"), [sym("!="), sym("th0"), 0], [sym("!="), [sym("@la"), sym("th0"), 0], 0]], 1, 0]], [sym("cl_has"), sym("i64"), [sym("if"), [sym(">"), [sym("@l"), [sym("+"), sym("tc"), 128064], 0], [sym("@l"), [sym("+"), sym("tc"), 128072], 0]], 1, 0]], [sym("rn_has"), sym("i64"), [sym("if"), [sym("!="), [sym("@la"), sym("w"), 80], 0], 1, 0]], [sym("ovf_has"), sym("i64"), [sym("if"), [sym("!="), [sym("@la"), sym("w"), 8], 0], 1, 0]], [sym("inb_chk"), sym("i64"), [sym("if"), [sym("or"), [sym("=="), [sym("and"), sym("tk"), 15], 8], [sym("and"), [sym("=="), sym("rn_has"), 0], [sym("=="), sym("cl_has"), 0], [sym("=="), sym("ovf_has"), 0]]], 1, 0]], [sym("inb_has"), sym("i64"), [sym("if"), [sym("and"), [sym("!="), sym("inb_chk"), 0], [sym("!="), [sym("@la"), [sym("+"), sym("tc"), 130304], 0], 0]], 1, 0]], [sym("need_tm"), sym("i64"), [sym("if"), [sym("or"), [sym("!="), sym("has_arm"), 0], [sym("and"), [sym("!="), sym("has_th"), 0], [sym("or"), [sym("=="), [sym("and"), sym("tk"), 15], 0], [sym("and"), [sym("=="), sym("rn_has"), 0], [sym("=="), sym("cl_has"), 0], [sym("=="), sym("ovf_has"), 0], [sym("=="), sym("inb_has"), 0]]]]], 1, 0]]], [sym("@sr"), sym("w"), 144, sym("tk")], [sym("@s"), sym("w"), 120, 0], [sym("if"), [sym("and"), [sym("=="), sym("sim"), 0], [sym("=="), sym("w_locked"), 0], [sym("=="), sym("need_tm"), 0]], [sym("progn"), [sym("if"), [sym("and"), [sym("<"), sym("streak"), 64], [sym("!="), [sym("and"), sym("tk"), 15], 0], [sym("!="), [sym("and"), sym("tk"), 15], 8], [sym("!="), sym("rn_has"), 0]], [sym("progn"), [sym("set!"), sym("act"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 80, 0]], [sym("if"), [sym("!="), sym("act"), 0], [sym("@s"), sym("act"), 16, 1]]]], [sym("if"), [sym("and"), [sym("=="), sym("act"), 0], [sym("or"), [sym(">="), sym("streak"), 64], [sym("=="), [sym("and"), sym("tk"), 15], 8]], [sym("!="), sym("inb_has"), 0]], [sym("set!"), sym("act"), [sym("call"), "rt_acr_inbox_drain", sym("w"), sym("tc")]]], [sym("if"), [sym("and"), [sym("=="), sym("act"), 0], [sym("or"), [sym(">="), sym("streak"), 64], [sym("=="), [sym("and"), sym("tk"), 15], 0]]], [sym("if"), [sym("or"), [sym("=="), sym("ovf_has"), 0], [sym("and"), [sym("<"), sym("streak"), 64], [sym("!="), [sym("and"), sym("tk"), 63], 0]]], [sym("progn"), xa_acr_cl_pop_top_form(sym("w"), sym("act")), [sym("if"), [sym("!="), sym("act"), 0], [sym("@s"), sym("act"), 16, 1]]]]], [sym("if"), [sym("and"), [sym("=="), sym("act"), 0], [sym("<"), sym("streak"), 64], [sym("!="), [sym("and"), sym("tk"), 15], 0]], [sym("progn"), xa_acr_cl_pop_bottom_form(sym("w"), sym("act")), [sym("if"), [sym("!="), sym("act"), 0], [sym("@s"), sym("act"), 16, 1]]]], [sym("if"), [sym("and"), [sym("=="), sym("act"), 0], [sym("!="), [sym("@la"), [sym("+"), sym("tc"), 130304], 0], 0]], [sym("set!"), sym("act"), [sym("call"), "rt_acr_inbox_drain", sym("w"), sym("tc")]]], [sym("if"), [sym("and"), [sym("=="), sym("act"), 0], [sym("!="), [sym("@la"), sym("w"), 8], 0]], [sym("progn"), [sym("@spin"), sym("w")], xa_acr_cl_flush_load_locked_form(sym("w"), sym("tc")), [sym("if"), [sym("and"), [sym("or"), [sym(">="), sym("streak"), 64], [sym("=="), [sym("and"), sym("tk"), 15], 0]], [sym("!="), [sym("@la"), sym("w"), 80], 0]], [sym("let"), [[sym("rn"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 80, 0]]], [sym("if"), [sym("!="), sym("rn"), 0], [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("rn")]]]], xa_acr_cl_drain_ovf_unlock_form(sym("w"), sym("tc"), sym("act"))]], [sym("if"), [sym("and"), [sym("=="), sym("act"), 0], [sym("!="), [sym("@la"), sym("w"), 80], 0]], [sym("progn"), [sym("set!"), sym("act"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 80, 0]], [sym("if"), [sym("!="), sym("act"), 0], [sym("@s"), sym("act"), 16, 1]]]], [sym("if"), [sym("=="), sym("act"), 0], [sym("progn"), xa_acr_cl_pop_bottom_form(sym("w"), sym("act")), [sym("if"), [sym("!="), sym("act"), 0], [sym("@s"), sym("act"), 16, 1]]]], [sym("if"), [sym("and"), [sym("=="), sym("act"), 0], [sym("!="), [sym("@la"), [sym("+"), sym("tc"), 130304], 0], 0]], [sym("set!"), sym("act"), [sym("call"), "rt_acr_inbox_drain", sym("w"), sym("tc")]]]], xa_acr_rt_sched_worker_select_locked()], [sym("impl"), [sym("acr-no-reactor"), [sym("progn")]], [sym("portable"), [sym("if"), [sym("and"), [sym("!="), sym("act"), 0], [sym("=="), sym("sim"), 0], [sym("or"), [sym("=="), [sym("and"), sym("tk"), 7], 0], [sym("and"), [sym(">="), sym("streak"), 32], [sym("=="), [sym("@la"), sym("w"), 8], 0]]], [sym("!="), [sym("@gla"), "acr_reactor_wshards"], 0]], [sym("progn"), [sym("if"), [sym("!="), [sym("call"), "rt_acr_reactor_shard_has_waiters", sym("w")], 0], [sym("call-void"), "rt_acr_reactor_poll_shard", sym("w"), 0, 0, 0, 0]], [sym("if"), [sym("=="), [sym("and"), sym("tk"), 63], 0], [sym("call-void"), "rt_acr_reactor_steal_poll_peers", sym("w"), 0, 0, 0]]]]]]]

# Build the epoll/futex blocking sleep tail for xa-acr-rt-sched-worker-idle (keeps each helper under 150 LOC).
# local
def xa_acr_rt_sched_worker_sleep():
    return [
        sym("if"),
        [sym("=="), sym("smode"), 2],
        [
            sym("impl"),
            [sym("acr-no-reactor"), [sym("progn")]],
            [
                sym("portable"),
                [sym("@s"), sym("oa_i"), 0, 0],
                [sym("call-void"), "rt_acr_reactor_poll_shard", sym("w"), 1, sym("min_dl"), 1, sym("oa_i")],
                [
                    sym("if"),
                    [sym("!="), sym("cand"), 0],
                    [
                        sym("progn"),
                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0, -1],
                        [sym("@s"), sym("lg_p"), 0, 4]
                    ]
                ],
                [sym("@sr"), sym("w"), 176, 0],
                [sym("call-void"), "rt_acr_sleep_bit", [sym("@l"), sym("w"), 72], 0],
                [sym("set!"), sym("act"), [sym("@l"), sym("oa_i"), 0]],
                [sym("if"), [sym("=="), sym("act"), 0], [sym("continue")]]
            ]
        ],
        [
            sym("progn"),
            [
                sym("if"),
                [sym(">"), sym("min_dl"), 0],
                [
                    sym("let*"),
                    [
                        [sym("sec"), sym("i64"), [sym("udiv"), sym("min_dl"), 1000000000]],
                        [sym("nsec"), sym("i64"), [sym("-"), sym("min_dl"), [sym("*"), sym("sec"), 1000000000]]],
                        [sym("tsp"), sym("ptr"), [sym("i64->ptr"), sym("ts_i")]]
                    ],
                    [sym("store"), sym("i64"), sym("tsp"), 0, sym("sec")],
                    [sym("store"), sym("i64"), sym("tsp"), 8, sym("nsec")],
                    [sym("sys-void"), sym("futex"), [sym("+"), sym("w"), 32], 137, sym("wseq_s"), sym("ts_i"), 0, -1]
                ],
                [sym("sys-void"), sym("futex"), [sym("+"), sym("w"), 32], 128, sym("wseq_s"), 0, 0, 0]
            ],
            [
                sym("if"),
                [sym("!="), sym("cand"), 0],
                [
                    sym("progn"),
                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0, -1],
                    [sym("@s"), sym("lg_p"), 0, 4]
                ]
            ],
            [sym("@sr"), sym("w"), 176, 0],
            [sym("call-void"), "rt_acr_sleep_bit", [sym("@l"), sym("w"), 72], 0],
            [sym("continue")]
        ]
    ]

# Build the idle recheck and sleep path.
# local
def xa_acr_rt_sched_worker_idle():
    return [sym("if"), [sym("=="), sym("act"), 0], [sym("let"), [[sym("wseq_s"), sym("i64"), [sym("@la"), sym("w"), 32]], [sym("smode"), sym("i64"), 1]], [sym("set!"), sym("ran"), 0], [sym("impl"), [sym("acr-no-reactor"), [sym("progn")]], [sym("portable"), [sym("if"), [sym("and"), [sym("=="), sym("sim"), 0], [sym("!="), [sym("call"), "rt_acr_reactor_shard_has_waiters", sym("w")], 0]], [sym("set!"), sym("smode"), 2]]]], [sym("if"), [sym("!="), [sym("@l"), [sym("+"), sym("tc"), 127536], 0], 0], [sym("call-void"), "rt_acr_wsc_clear", sym("tc")]], [sym("if"), [sym("!="), [sym("@l"), [sym("+"), sym("tc"), 127592], 0], 0], [sym("call-void"), "rt_acr_live_put", sym("tc"), 1]], [sym("impl"), [sym("acr-lib"), [sym("if"), [sym("!="), [sym("@gla"), "acr_lib_stopping"], 0], [sym("break")]]]], [sym("let*"), [[sym("tdp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("@l"), sym("w"), 48], 124112]]], [sym("td"), sym("i64"), [sym("load"), sym("i64"), sym("tdp"), 0]]], [sym("if"), [sym("!="), sym("td"), 0], [sym("progn"), [sym("store"), sym("i64"), sym("tdp"), 0, 0], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_attached"]], 0, sym("td")]]]], [sym("call-void"), "rt_acr_sleep_bit", [sym("@l"), sym("w"), 72], 1], [sym("let-mv"), [[sym("_sf_old"), sym("i64")], [sym("_sf_ok"), sym("b1")]], [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("w")], 176, 0, sym("smode")], [sym("call-void"), "rt_spin_lock", sym("w")], xa_acr_cl_flush_load_locked_form(sym("w"), sym("tc")), [sym("let*"), [[sym("local_head"), sym("i64"), [sym("@l"), sym("w"), 8]], [sym("local_next"), sym("i64"), [sym("@l"), sym("w"), 80]], [sym("local_cl"), sym("i64"), [sym("if"), [sym(">"), [sym("@l"), [sym("+"), sym("tc"), 128064], 0], [sym("@la"), [sym("+"), sym("tc"), 127936], 0]], 1, 0]], [sym("local_inb"), sym("i64"), [sym("@la"), [sym("+"), sym("tc"), 130304], 0]], [sym("thx"), sym("i64"), [sym("@l"), sym("w"), 24]], [sym("local_tm"), sym("i64"), [sym("if"), [sym("or"), [sym("!="), [sym("@l"), [sym("+"), sym("tc"), 126472], 0], 0], [sym("and"), [sym("!="), sym("thx"), 0], [sym("!="), [sym("@l"), sym("thx"), 0], 0], [sym("or"), [sym("=="), sym("min_dl"), 0], [sym("<"), [sym("@l"), sym("thx"), 16], sym("min_dl")]]]], 1, 0]]], [sym("call-void"), "rt_spin_unlock", sym("w")], [sym("if"), [sym("and"), [sym("or"), [sym("!="), sym("local_head"), 0], [sym("!="), sym("local_next"), 0], [sym("!="), sym("local_cl"), 0], [sym("!="), sym("local_inb"), 0], [sym("!="), sym("local_tm"), 0]], [sym("or"), [sym("=="), sym("sim"), 0], [sym("!="), [sym("@gla"), "acr_sim_started"], 0]]], [sym("progn"), [sym("@sr"), sym("w"), 176, 0], [sym("call-void"), "rt_acr_sleep_bit", [sym("@l"), sym("w"), 72], 0], [sym("continue")]]]], [sym("impl"), [sym("acr-no-reactor"), [sym("progn")]], [sym("portable"), [sym("if"), [sym("and"), [sym("=="), sym("smode"), 1], [sym("=="), sym("sim"), 0], [sym("!="), [sym("call"), "rt_acr_reactor_shard_has_waiters", sym("w")], 0]], [sym("progn"), [sym("@sr"), sym("w"), 176, 0], [sym("call-void"), "rt_acr_sleep_bit", [sym("@l"), sym("w"), 72], 0], [sym("continue")]]]]], [sym("let*"), [[sym("lg_p"), sym("i64"), [sym("+"), [sym("@l"), sym("w"), 48], 124080]], [sym("lg"), sym("i64"), [sym("@l"), sym("lg_p"), 0]], [sym("mw"), sym("i64"), [sym("if"), [sym("and"), [sym("!="), [sym("@gla"), "acr_steal_enabled"], 0], [sym(">"), [sym("@gla"), "acr_nworkers"], 1]], 1, 0]], [sym("cand"), sym("i64"), [sym("if"), [sym("and"), [sym("!="), sym("mw"), 0], [sym("=="), sym("lg"), 0]], 1, 0]]], [sym("if"), [sym("!="), sym("cand"), 0], [sym("progn"), [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0, 1], [sym("fence")]]], [sym("set!"), sym("act"), [sym("call"), "rt_acr_try_steal", sym("w"), 1]], [sym("impl"), [sym("acr-no-reactor"), [sym("progn")]], [sym("portable"), [sym("if"), [sym("and"), [sym("=="), sym("act"), 0], [sym("=="), sym("sim"), 0]], [sym("progn"), [sym("@s"), sym("oa_i"), 0, 0], [sym("call-void"), "rt_acr_reactor_steal_poll_peers", sym("w"), 1, sym("oa_i"), sym("pdl_i")], [sym("set!"), sym("act"), [sym("@l"), sym("oa_i"), 0]]]]]], [sym("if"), [sym("!="), sym("act"), 0], [sym("progn"), [sym("if"), [sym("!="), sym("cand"), 0], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0, -1]], [sym("@sr"), sym("w"), 176, 0], [sym("call-void"), "rt_acr_sleep_bit", [sym("@l"), sym("w"), 72], 0]], [sym("let*"), [[sym("seen"), sym("i64"), [sym("@l"), sym("w"), 168]], [sym("short"), sym("i64"), [sym("if"), [sym("or"), [sym("!="), [sym("and"), sym("seen"), 1], 0], [sym("and"), [sym("!="), sym("mw"), 0], [sym("=="), sym("cand"), 0]]], 1, 0]], [sym("watch"), sym("i64"), [sym("if"), [sym("and"), [sym("=="), sym("short"), 0], [sym("!="), [sym("and"), sym("seen"), 2], 0], [sym("!="), sym("cand"), 0], [sym("=="), [sym("-"), [sym("@gla"), "acr_idle_nappers"], sym("probing")], 0]], 1, 0]]], [sym("impl"), [sym("acr-no-reactor"), [sym("progn")]], [sym("portable"), [sym("let"), [[sym("pdl"), sym("i64"), [sym("@l"), sym("pdl_i"), 0]]], [sym("if"), [sym("and"), [sym(">"), sym("pdl"), 0], [sym("or"), [sym("=="), sym("min_dl"), 0], [sym("<"), sym("pdl"), sym("min_dl")]]], [sym("set!"), sym("min_dl"), sym("pdl")]]]]], [sym("if"), [sym("and"), [sym("=="), sym("short"), 0], [sym("=="), sym("watch"), 0], [sym("!="), sym("cand"), 0]], [sym("progn"), [sym("if"), [sym("!="), sym("probing"), 0], [sym("progn"), [sym("set!"), sym("probing"), 0], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_nappers"]], 0, -1]]], [sym("if"), [sym("!="), [sym("call"), "rt_acr_peer_runnext_locked", sym("w")], 0], [sym("set!"), sym("watch"), 1]]]], [sym("if"), [sym("or"), [sym("!="), sym("short"), 0], [sym("!="), sym("watch"), 0]], [sym("let"), [[sym("bd"), sym("i64"), [sym("+"), [sym("call"), "rt_acr_clock_now", sym("tc")], [sym("if"), [sym("!="), sym("short"), 0], 250000, 2000000]]]], [sym("if"), [sym("=="), sym("probing"), 0], [sym("progn"), [sym("set!"), sym("probing"), 1], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_nappers"]], 0, 1]]], [sym("if"), [sym("!="), sym("cand"), 0], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0, -1]], [sym("@s"), sym("lg_p"), 0, [sym("if"), [sym("!="), [sym("and"), sym("seen"), 1], 0], 4, [sym("if"), [sym(">"), sym("lg"), 0], [sym("-"), sym("lg"), 1], 0]]], [sym("set!"), sym("cand"), 0], [sym("if"), [sym("or"), [sym("=="), sym("min_dl"), 0], [sym("<"), sym("bd"), sym("min_dl")]], [sym("set!"), sym("min_dl"), sym("bd")]]]], [sym("if"), [sym("and"), [sym("=="), sym("sim"), 0], [sym("=="), [sym("and"), sym("seen"), 1], 0], [sym("=="), sym("lg"), 0]], [sym("progn"), [sym("if"), [sym("and"), [sym("=="), sym("short"), 0], [sym("=="), sym("watch"), 0]], [sym("call-void"), "rt_acr_cap_reclaim_idle", sym("w"), sym("wseq_s"), sym("min_dl")]], [sym("call-void"), "rt_acr_slab_reclaim_idle", sym("w"), sym("wseq_s"), sym("min_dl")], [sym("let"), [[sym("td"), sym("i64"), [sym("call"), "rt_acr_all_trim_due"]]], [sym("if"), [sym("and"), [sym(">"), sym("td"), 0], [sym("or"), [sym("=="), sym("min_dl"), 0], [sym("<"), sym("td"), sym("min_dl")]]], [sym("set!"), sym("min_dl"), sym("td")]]]]], xa_acr_rt_sched_worker_sleep()]]]]]]

# Build the YIELD_PARK / YIELD_PARK_RECV commit, TC/stack detachment, and Dekker lane recheck.
# local
def xa_acr_rt_sched_worker_park():
    return [sym("let*"), [[sym("park_dl"), sym("i64"), [sym("@l"), [sym("+"), sym("atc"), 122936], 0]], [sym("stk_c"), sym("i64"), [sym("@l"), sym("act"), 40]], [sym("ssz_c"), sym("i64"), [sym("@l"), sym("act"), 48]], [sym("detach"), sym("i64"), [sym("if"), [sym("and"), [sym("=="), sym("yk"), 6], [sym("!="), [sym("@gla"), "acr_slab_enabled"], 0], [sym("!="), sym("stk_c"), 0]], [sym("if"), [sym("and"), [sym(">"), [sym("@gl"), "acr_tc_attached"], [sym("@gl"), "acr_tc_eff_cap"]], [sym("=="), [sym("@la"), sym("act"), 168], 0], [sym("=="), [sym("shr"), [sym("@la"), sym("act"), 152], 48], 0], [sym("!="), [sym("@la"), sym("act"), 192], 2], [sym("!="), [sym("call"), "rt_acr_tc_clean", sym("atc")], 0]], 1, 0], 0]], [sym("b"), sym("i64"), [sym("+"), [sym("+"), sym("stk_c"), [sym("@l"), sym("act"), 48]], 2560]], [sym("blk_c"), sym("i64"), [sym("@l"), sym("act"), 248]], [sym("sdet"), sym("i64"), 0]], [sym("if"), [sym("!="), sym("detach"), 0], [sym("let"), [[sym("sc_act"), sym("i64"), [sym("@l"), [sym("+"), sym("atc"), 122944], 0]], [sym("sc_lid"), sym("i64"), [sym("@l"), [sym("+"), sym("atc"), 122952], 0]]], [sym("if"), [sym("!="), sym("sc_act"), 0], [sym("progn"), [sym("@s"), [sym("+"), sym("atc"), 122944], 0, 0], [sym("@s"), [sym("+"), sym("atc"), 122952], 0, 0], [sym("if"), [sym("and"), [sym("!="), sym("sc_act"), sym("act")], [sym("!="), [sym("@la"), sym("sc_act"), 88], 0]], [sym("call-void"), "rt_acr_wsc_set", sym("w"), sym("sc_act"), sym("sc_lid")], [sym("call-void"), "rt_acr_desc_release", sym("sc_act")]]]]]], [sym("if"), [sym("and"), [sym("!="), sym("detach"), 0], [sym("=="), sym("blk_c"), 0]], [sym("set!"), sym("blk_c"), [sym("call"), "rt_acr_park_evac_direct", sym("act"), sym("atc")]]], [sym("if"), [sym("and"), [sym("!="), sym("detach"), 0], [sym("!="), sym("blk_c"), 0]], [sym("set!"), sym("sdet"), [sym("call"), "rt_acr_stk_detach", sym("act"), sym("atc"), sym("blk_c")]]], [sym("if"), [sym("and"), [sym("!="), sym("detach"), 0], [sym("=="), sym("sdet"), 0]], [sym("call-void"), "rt_acr_tc_snapshot", sym("atc"), sym("b"), 0]], [sym("let"), [[sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64]], [sym("wake_p"), sym("i64"), 0]], [sym("@spin"), sym("mlk")], [sym("if"), [sym("!="), sym("detach"), 0], [sym("@s"), sym("act"), 32, 0]], [sym("if"), [sym("!="), sym("sdet"), 0], [sym("@s"), sym("act"), 40, 0]], [sym("let*"), [[sym("gh"), sym("i64"), [sym("@la"), sym("act"), 152]], [sym("ready"), sym("i64"), [sym("if"), [sym("or"), [sym("!="), [sym("@l"), sym("act"), 168], 0], [sym("!="), [sym("shr"), sym("gh"), 48], 0], [sym("=="), [sym("@la"), sym("act"), 192], 2]], 1, 0]]], [sym("if"), [sym("and"), [sym(">"), sym("park_dl"), -2], [sym("<="), sym("park_dl"), 0], [sym("=="), sym("ready"), 0], [sym("=="), [sym("@l"), sym("act"), 144], 0]], [sym("progn"), [sym("@s"), sym("act"), 128, 0], [sym("@s"), sym("act"), 120, [sym("+"), [sym("@l"), sym("act"), 120], 1]], [sym("if"), [sym("=="), sym("gh"), 0], [sym("@sr"), sym("act"), 16, 4], [sym("progn"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("act")], 16, 4], [sym("if"), [sym("!="), [sym("shr"), [sym("@la"), sym("act"), 152], 48], 0], [sym("if"), [sym("=="), sym("sim"), 0], [sym("progn"), [sym("@s"), sym("act"), 16, 0], xa_acr_cl_push_form(sym("w"), sym("act"), None), [sym("set!"), sym("wake_p"), 1]], [sym("progn"), [sym("@spin"), sym("w")], [sym("@s"), sym("act"), 16, 0], [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")], [sym("if"), [sym("!="), [sym("@l"), sym("w"), 8], [sym("@l"), sym("w"), 16]], [sym("set!"), sym("wake_p"), 1]], [sym("@unspin"), sym("w")]]]]]]], [sym("if"), [sym("and"), [sym("!="), sym("ready"), 0], [sym("=="), [sym("@l"), sym("act"), 144], 0], [sym("=="), sym("sim"), 0]], [sym("progn"), [sym("@s"), sym("act"), 16, 0], [sym("@s"), sym("act"), 128, 0], xa_acr_cl_push_form(sym("w"), sym("act"), None), [sym("set!"), sym("wake_p"), 1]], [sym("progn"), [sym("@spin"), sym("w")], [sym("if"), [sym("!="), sym("ready"), 0], [sym("progn"), [sym("call-void"), "rt_acr_timer_remove_locked", sym("w"), sym("act")], [sym("@s"), sym("act"), 16, 0], [sym("@s"), sym("act"), 128, 0], [sym("if"), [sym("=="), sym("sim"), 0], xa_acr_cl_push_form(sym("w"), sym("act"), True), [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")]], [sym("let"), [[sym("wp_cl"), sym("i64"), 0]], xa_acr_cl_len_set_form(sym("w"), sym("wp_cl")), [sym("if"), [sym("or"), [sym("!="), [sym("@l"), sym("w"), 8], [sym("@l"), sym("w"), 16]], [sym(">"), sym("wp_cl"), 1]], [sym("set!"), sym("wake_p"), 1]]]], [sym("progn"), [sym("@s"), sym("act"), 120, [sym("+"), [sym("@l"), sym("act"), 120], 1]], [sym("let"), [[sym("gl_hit"), sym("i64"), 0]], [sym("if"), [sym("=="), sym("gh"), 0], [sym("@sr"), sym("act"), 16, 4], [sym("progn"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("act")], 16, 4], [sym("if"), [sym("!="), [sym("shr"), [sym("@la"), sym("act"), 152], 48], 0], [sym("set!"), sym("gl_hit"), 1]]]], [sym("if"), [sym("or"), [sym("!="), sym("gl_hit"), 0], [sym("=="), [sym("call"), "rt_acr_park_timer_locked", sym("w"), sym("act"), sym("park_dl")], 0]], [sym("progn"), [sym("call-void"), "rt_acr_timer_remove_locked", sym("w"), sym("act")], [sym("@s"), sym("act"), 16, 0], [sym("@s"), sym("act"), 128, 0], [sym("if"), [sym("=="), sym("sim"), 0], xa_acr_cl_push_form(sym("w"), sym("act"), True), [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")]], [sym("let"), [[sym("wp_cl2"), sym("i64"), 0]], xa_acr_cl_len_set_form(sym("w"), sym("wp_cl2")), [sym("if"), [sym("or"), [sym("!="), [sym("@l"), sym("w"), 8], [sym("@l"), sym("w"), 16]], [sym(">"), sym("wp_cl2"), 1]], [sym("set!"), sym("wake_p"), 1]]]]]]]], [sym("@unspin"), sym("w")]]]]], [sym("@unspin"), sym("mlk")], [sym("if"), [sym("!="), sym("detach"), 0], [sym("call-void"), "rt_acr_tc_put", sym("atc")]], [sym("if"), [sym("!="), sym("sdet"), 0], [sym("let"), [[sym("cn"), sym("i64"), [sym("+"), sym("b"), 896]]], [sym("call-void"), "rt_acr_free_actor_region", sym("stk_c"), 0, sym("cn"), [sym("+"), sym("cn"), [sym("@gla"), "acr_nursery_bytes"]], sym("ssz_c")]]], [sym("if"), [sym("!="), sym("wake_p"), 0], [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]]]]

# Build the context switch and post-switch yield handling.
# local
def xa_acr_rt_sched_worker_dispatch():
    return [sym("let*"), [[sym("atc"), sym("i64"), [sym("@l"), sym("act"), 32]], [sym("budget"), sym("i64"), [sym("@gla"), "acr_slice_budget"]], [sym("slice"), sym("i64"), [sym("if"), [sym("=="), [sym("@l"), sym("w"), 184], 0], sym("budget"), [sym("+"), 1, [sym("urem"), [sym("call"), "rt_acr_sim_rand"], sym("budget")]]]]], [sym("@s"), [sym("+"), sym("atc"), 122880], 0, sym("slice")], [sym("@s"), [sym("+"), sym("atc"), 122896], 0, sym("w")], [sym("@s"), [sym("+"), sym("atc"), 122912], 0, 0], [sym("@s"), [sym("+"), sym("atc"), 122928], 0, 0], [sym("@s"), sym("w"), 88, sym("act")], [sym("call-void"), "rt_acr_ctx_switch", [sym("+"), sym("w"), 40], [sym("@l"), sym("act"), 24], sym("atc")], [sym("let"), [[sym("hprev"), sym("i64"), [sym("@l"), sym("w"), 96]]], [sym("if"), [sym("!="), sym("hprev"), 0], [sym("progn"), [sym("@s"), sym("w"), 96, 0], [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("hprev"), 64]]]]], [sym("set!"), sym("act"), [sym("@l"), sym("w"), 88]], [sym("set!"), sym("atc"), [sym("@l"), sym("act"), 32]], [sym("let"), [[sym("yk"), sym("i64"), [sym("@l"), [sym("+"), sym("atc"), 122928], 0]]], [sym("if"), [sym("=="), sym("yk"), 1], [sym("let"), [[sym("wake_p"), sym("i64"), 0]], [sym("let"), [[sym("cl_pb"), sym("i64"), [sym("@l"), [sym("+"), sym("tc"), 128064], 0]]], [sym("if"), [sym(">"), sym("cl_pb"), [sym("@l"), [sym("+"), sym("tc"), 128000], 0]], [sym("@sr"), [sym("+"), sym("tc"), 128000], 0, sym("cl_pb")]]], [sym("call-void"), "rt_spin_lock", sym("w")], [sym("@s"), sym("act"), 16, 0], [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")], [sym("if"), [sym("or"), [sym("!="), [sym("@l"), sym("w"), 8], [sym("@l"), sym("w"), 16]], [sym(">"), [sym("@l"), [sym("+"), sym("tc"), 128064], 0], [sym("@l"), [sym("+"), sym("tc"), 128072], 0]], [sym("!="), [sym("@la"), [sym("+"), sym("tc"), 130304], 0], 0]], [sym("set!"), sym("wake_p"), 1]], [sym("if"), [sym("!="), sym("wake_p"), 0], [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("w")], [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]], [sym("set!"), sym("w_locked"), 2]]], [sym("if"), [sym("or"), [sym("=="), sym("yk"), 2], [sym("=="), sym("yk"), 6]], xa_acr_rt_sched_worker_park(), [sym("if"), [sym("or"), [sym("=="), sym("yk"), 3], [sym("=="), sym("yk"), 4]], [sym("call-void"), "rt_acr_reap_actor", sym("w"), sym("act"), [sym("if"), [sym("=="), sym("yk"), 3], 0, 1]], [sym("if"), [sym("=="), sym("yk"), 5], [sym("let"), [[sym("wake_p"), sym("i64"), 0]], [sym("call-void"), "rt_spin_lock", sym("w")], [sym("if"), [sym("!="), [sym("@l"), sym("act"), 144], 0], [sym("call-void"), "rt_acr_timer_remove_locked", sym("w"), sym("act")]], [sym("if"), [sym("!="), [sym("@la"), sym("act"), 216], 0], [sym("progn"), [sym("@s"), sym("act"), 16, 0], [sym("@s"), sym("act"), 128, 0], [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")], [sym("if"), [sym("!="), [sym("@l"), sym("w"), 8], [sym("@l"), sym("w"), 16]], [sym("set!"), sym("wake_p"), 1]]], [sym("progn"), [sym("@s"), sym("act"), 16, 5], [sym("@s"), sym("act"), 120, [sym("+"), [sym("@l"), sym("act"), 120], 1]], [sym("@s"), sym("act"), 128, 0]]], [sym("if"), [sym("!="), sym("wake_p"), 0], [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("w")], [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]], [sym("set!"), sym("w_locked"), 1]]], [sym("sys-void"), sym("exit_group"), 125]]]]]]]

# Build the adaptive post-run spin of an idle worker (delegated to xa-acr-links-worker-spin).
# local
def xa_acr_rt_sched_worker_spin():
    return xa_acr_links_worker_spin()

# Assemble the worker loop with the original lexical scopes.
# local
def xa_acr_rt_sched_worker_loop():
    return [[sym("routine"), "rt_acr_worker_entry", [[sym("w"), sym("i64")]], sym("->"), None, [sym("attrs"), sym("noguard")], [sym("let"), [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]], [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]], [sym("oa_i"), sym("i64"), 0], [sym("pdl_i"), sym("i64"), 0], [sym("probing"), sym("i64"), 0], [sym("ran"), sym("i64"), 0], [sym("w_locked"), sym("i64"), 0]], [sym("impl"), [sym("acr-no-reactor"), [sym("progn")]], [sym("portable"), [sym("set!"), sym("oa_i"), [sym("ptr->i64"), [sym("alloca"), 8]]], [sym("set!"), sym("pdl_i"), [sym("ptr->i64"), [sym("alloca"), 8]]]]], [sym("@s"), sym("w"), 48, sym("tc")], [sym("@s"), [sym("+"), sym("tc"), 122888], 0, 0], [sym("@s"), [sym("+"), sym("tc"), 122896], 0, sym("w")], [sym("@s"), [sym("+"), sym("tc"), 114688], 0, 0], [sym("@s"), [sym("+"), sym("tc"), 118784], 0, 0], [sym("@sr"), sym("w"), 64, 1], [sym("sys-void"), sym("futex"), [sym("+"), sym("w"), 64], 129, 2147483647, 0, 0, 0], [sym("while"), [sym("=="), 1, 1], [sym("let"), [[sym("act"), sym("i64"), 0], [sym("min_dl"), sym("i64"), 0], [sym("pushed_timer"), sym("i64"), 0], [sym("wake_peer_t"), sym("i64"), 0], [sym("sim"), sym("i64"), [sym("@l"), sym("w"), 184]]], xa_acr_rt_sched_worker_select(), xa_acr_rt_sched_worker_poll(), [sym("if"), [sym("=="), sym("act"), 0], [sym("set!"), sym("act"), [sym("call"), "rt_acr_try_steal", sym("w"), 0]]], xa_acr_rt_sched_worker_spin(), xa_acr_rt_sched_worker_idle(), [sym("if"), [sym("or"), [sym("=="), sym("ran"), 0], [sym("!="), sym("probing"), 0]], [sym("let*"), [[sym("np"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_nappers"]]], [sym("left"), sym("i64"), [sym("if"), [sym("!="), sym("probing"), 0], [sym("-"), [sym("xadd"), sym("i64"), sym("np"), 0, -1], 1], [sym("load-acq"), sym("i64"), sym("np"), 0]]]], [sym("set!"), sym("probing"), 0], [sym("if"), [sym("and"), [sym("=="), sym("left"), 0], [sym("!="), [sym("@gla"), "acr_idle_sleepers"], 0], [sym("!="), [sym("call"), "rt_acr_peer_runnext_locked", sym("w")], 0]], [sym("call-void"), "rt_acr_signal_sleeping_peer", sym("w")]]]], [sym("set!"), sym("ran"), 1], [sym("if"), [sym("and"), [sym("=="), [sym("@l"), sym("act"), 32], 0], [sym("=="), [sym("@l"), sym("act"), 40], 0], [sym("!="), [sym("@l"), sym("act"), 24], 0], [sym("!="), [sym("@l"), sym("act"), 248], 0]], [sym("if"), [sym("=="), [sym("call"), "rt_acr_stk_attach", sym("act")], 0], [sym("progn"), [sym("call-void"), "rt_acr_reap_actor", sym("w"), sym("act"), 1], [sym("continue")]]]], [sym("if"), [sym("=="), [sym("@l"), sym("act"), 32], 0], [sym("let*"), [[sym("started"), sym("i64"), [sym("@l"), sym("act"), 24]], [sym("ntc"), sym("i64"), [sym("if"), [sym("=="), sym("started"), 0], [sym("call"), "rt_acr_tc_fresh"], [sym("if"), [sym("=="), [sym("@gl"), "acr_sim_tc_oom"], 0], [sym("call"), "rt_acr_tc_alloc"], 0]]]], [sym("if"), [sym("=="), sym("ntc"), 0], [sym("progn"), [sym("set!"), sym("ntc"), [sym("@l"), [sym("@l"), sym("w"), 48], 124104]], [sym("call-void"), "rt_acr_clear_tc", sym("ntc")], [sym("@s"), sym("ntc"), 0, sym("ntc")], [sym("store"), sym("val"), [sym("i64->ptr"), sym("ntc")], 65480, [None]], [sym("@sr"), sym("act"), 192, 2]]], [sym("if"), [sym("!="), sym("started"), 0], [sym("progn"), [sym("call-void"), "rt_acr_tc_snapshot", sym("ntc"), [sym("+"), [sym("+"), [sym("@l"), sym("act"), 40], [sym("@l"), sym("act"), 48]], 2560], 1], [sym("let"), [[sym("pol"), sym("i64"), [sym("@gla"), "acr_nursery_max"]]], [sym("@s"), [sym("+"), sym("ntc"), 122992], 0, [sym("if"), [sym("<"), sym("pol"), 0], [sym("-"), 0, sym("pol")], sym("pol")]]], [sym("@s"), [sym("+"), sym("ntc"), 123000], 0, 0]]], [sym("@sr"), sym("act"), 32, sym("ntc")]]], [sym("if"), [sym("and"), [sym("=="), [sym("@l"), sym("act"), 24], 0], [sym("=="), [sym("@l"), sym("act"), 40], 0]], [sym("let-mv"), [[sym("fstk"), sym("i64")], [sym("_ftc"), sym("i64")], [sym("_fns"), sym("i64")], [sym("_frb"), sym("i64")]], [sym("call"), "rt_acr_alloc_actor_region"], [sym("if"), [sym("=="), sym("fstk"), 0], [sym("progn"), [sym("call-void"), "rt_acr_slot_oom", sym("w"), sym("act")], [sym("continue")]]], [sym("@s"), sym("act"), 40, sym("fstk")]]], [sym("if"), [sym("=="), [sym("@l"), sym("act"), 24], 0], [sym("let*"), [[sym("lns"), sym("i64"), [sym("+"), [sym("+"), [sym("@l"), sym("act"), 40], [sym("@l"), sym("act"), 48]], 3456]], [sym("srsp"), sym("i64"), [sym("call"), "rt_acr_init_tc", sym("act"), sym("w"), sym("lns"), [sym("+"), sym("lns"), [sym("@gla"), "acr_nursery_bytes"]]]]], [sym("@s"), sym("act"), 24, sym("srsp")]]], xa_acr_rt_sched_worker_dispatch()]]]]]

# Emit simulator release and scheduler I/O parking/wake paths.
# local
def xa_acr_rt_sched_io_and_sim():
    return [[sym("routine"), "rt_acr_sim_release", None, sym("->"), None, [sym("attrs"), sym("noguard")], [sym("if"), [sym("=="), [sym("@gla"), "acr_sim_seed"], 0], [sym("ret")]], [sym("let"), [[sym("sw"), sym("i64"), [sym("@gla"), "acr_workers_ptr"]]], [sym("if"), [sym("=="), sym("sw"), 0], [sym("ret")]], [sym("if"), [sym("=="), [sym("@gla"), "acr_sim_started"], 0], [sym("progn"), [sym("@gsr"), "acr_sim_started", 1], [sym("fence")]]], [sym("let"), [[sym("wk"), sym("i64"), [sym("call"), "rt_acr_claim_worker_wake_ex", sym("sw")]]], [sym("if"), [sym("!="), sym("wk"), 0], [sym("call-void"), "rt_acr_signal_worker", sym("sw"), sym("wk")]]]]], [sym("routine"), "rt_acr_park_wait_io", [[sym("act"), sym("i64")]], sym("->"), None, [sym("attrs"), sym("noguard")], [sym("let"), [[sym("oa_p"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]]], [sym("while"), [sym("=="), [sym("if"), [sym("=="), [sym("@la"), sym("act"), 216], 0], 0, [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("act")], 216, 0]], 0], [sym("if"), [sym("<"), [sym("@l"), sym("act"), 8], 0], [sym("progn"), [sym("call-void"), "rt_acr_sim_release"], [sym("sys-void"), sym("futex"), [sym("+"), sym("act"), 216], 128, 0, 0, 0, 0]], [sym("let*"), [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]], [sym("w"), sym("i64"), [sym("@l"), [sym("+"), sym("tc"), 122896], 0]], [sym("streak"), sym("i64"), [sym("@l"), sym("w"), 120]], [sym("handed"), sym("i64"), 0]], xa_acr_cl_park_io_handoff_form(), [sym("if"), [sym("=="), sym("handed"), 0], [sym("let"), [[sym("sched_rsp"), sym("i64"), [sym("@l"), sym("w"), 40]], [sym("sched_tc"), sym("i64"), [sym("@l"), sym("w"), 48]]], [sym("@s"), [sym("+"), sym("tc"), 122928], 0, 5], [sym("call-void"), "rt_acr_ctx_switch", [sym("+"), sym("act"), 24], sym("sched_rsp"), sym("sched_tc")], [sym("let"), [[sym("w2"), sym("i64"), [sym("@l"), [sym("+"), [sym("tc-load"), sym("base")], 122896], 0]]], [sym("if"), [sym("!="), sym("w2"), 0], [sym("let"), [[sym("prev"), sym("i64"), [sym("@l"), sym("w2"), 96]]], [sym("if"), [sym("!="), sym("prev"), 0], [sym("progn"), [sym("@s"), sym("w2"), 96, 0], [sym("@sr"), sym("prev"), 64, 0]]]]]]]], [sym("if"), [sym("!="), [sym("@l"), sym("act"), 128], 0], [sym("progn"), [sym("@s"), sym("act"), 128, 0], [sym("break")]]]]]]], [sym("if"), [sym("and"), [sym(">="), [sym("@l"), sym("act"), 8], 0], [sym("=="), [sym("@la"), sym("act"), 192], 2]], [sym("@s"), [sym("+"), [sym("tc-load"), sym("base")], 122880], 0, 0]]]]

# Emit cross-thread I/O wake helper.
# local
def xa_acr_rt_sched_io_wake():
    return [
        [
            sym("routine"),
            "rt_acr_wake_from_io",
            [[sym("act"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64]]],
                [sym("call-void"), "rt_spin_lock", sym("mlk")],
                [sym("@sr"), sym("act"), 216, 1],
                [
                    sym("let"),
                    [[sym("widx"), sym("i64"), [sym("@la"), sym("act"), 8]]],
                    [
                        sym("if"),
                        [sym("<"), sym("widx"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_spin_unlock", sym("mlk")],
                            [sym("sys-void"), sym("futex"), [sym("+"), sym("act"), 216], 129, 1, 0, 0, 0],
                            [sym("ret")]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("warr"), sym("i64"), [sym("@gla"), "acr_workers_ptr"]],
                                [sym("w"), sym("i64"), 0],
                                [sym("need_wake"), sym("i64"), 0],
                                [sym("wake_peer"), sym("i64"), 0]
                            ],
                            [
                                sym("while"),
                                [sym("=="), 1, 1],
                                [sym("set!"), sym("w"), [sym("+"), sym("warr"), [sym("*"), sym("widx"), 192]]],
                                [sym("call-void"), "rt_spin_lock", sym("w")],
                                [
                                    sym("let"),
                                    [[sym("widx2"), sym("i64"), [sym("@la"), sym("act"), 8]]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("widx2"), sym("widx")],
                                        [
                                            sym("progn"),
                                            [
                                                sym("if"),
                                                [sym("=="), [sym("@l"), sym("act"), 16], 5],
                                                [
                                                    sym("progn"),
                                                    [sym("@s"), sym("act"), 16, 0],
                                                    [sym("@s"), sym("act"), 128, 0],
                                                    [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")],
                                                    [sym("set!"), sym("wake_peer"), 1],
                                                    [sym("set!"), sym("need_wake"), [sym("call"), "rt_acr_claim_worker_wake_ex", sym("w")]],
                                                    [
                                                        sym("if"),
                                                        [
                                                            sym("and"),
                                                            [sym("!="), sym("need_wake"), 0],
                                                            [sym("=="), [sym("@l"), sym("w"), 8], [sym("@l"), sym("w"), 16]]
                                                        ],
                                                        [sym("set!"), sym("wake_peer"), 0]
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
                                            [sym("if"), [sym("<"), sym("widx"), 0], [sym("break")]]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("call-void"), "rt_spin_unlock", sym("mlk")],
                            [
                                sym("if"),
                                [sym("!="), sym("need_wake"), 0],
                                [sym("call-void"), "rt_acr_signal_worker", sym("w"), sym("need_wake")]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("wake_peer"), 0],
                                [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit hardware and kernel probes used during initialization.
# local
def xa_acr_rt_sched_platform_probes():
    return [
        [
            sym("routine"),
            "rt_acr_probe_fsgsbase",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("!="), [sym("arch-id")], 0], [sym("ret"), 0]],
            [
                sym("let"),
                [
                    [
                        sym("afd"),
                        sym("i64"),
                        [sym("sys"), sym("openat"), -100, [sym("val->i64"), [sym("data"), "acr_d_auxv_path"]], 524288, 0]
                    ]
                ],
                [sym("if"), [sym("<"), sym("afd"), 0], [sym("ret"), 0]],
                [
                    sym("let"),
                    [
                        [sym("abuf"), sym("ptr"), [sym("alloca"), 1024]],
                        [sym("rem"), sym("i64"), 0],
                        [sym("use_fsgs"), sym("i64"), 0],
                        [sym("done_aux"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("=="), sym("done_aux"), 0],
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
                                        [sym("-"), 1024, sym("rem")]
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("=="), sym("nr"), -4], [sym("continue")]],
                            [sym("if"), [sym("<="), sym("nr"), 0], [sym("break")]],
                            [
                                sym("let"),
                                [[sym("tot"), sym("i64"), [sym("+"), sym("rem"), sym("nr")]], [sym("off"), sym("i64"), 0]],
                                [
                                    sym("while"),
                                    [sym("<="), [sym("+"), sym("off"), 16], sym("tot")],
                                    [
                                        sym("let"),
                                        [
                                            [sym("at"), sym("i64"), [sym("load"), sym("i64"), sym("abuf"), sym("off")]],
                                            [sym("av"), sym("i64"), [sym("load"), sym("i64"), sym("abuf"), [sym("+"), sym("off"), 8]]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("at"), 0],
                                            [sym("progn"), [sym("set!"), sym("done_aux"), 1], [sym("break")]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("and"), [sym("=="), sym("at"), 26], [sym("!="), [sym("and"), sym("av"), 2], 0]],
                                            [sym("progn"), [sym("set!"), sym("use_fsgs"), 1], [sym("set!"), sym("done_aux"), 1], [sym("break")]]
                                        ]
                                    ],
                                    [sym("set!"), sym("off"), [sym("+"), sym("off"), 16]]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("done_aux"), 0],
                                    [
                                        sym("let"),
                                        [[sym("new_rem"), sym("i64"), [sym("-"), sym("tot"), sym("off")]]],
                                        [
                                            sym("if"),
                                            [sym(">"), sym("off"), 0],
                                            [
                                                sym("let"),
                                                [[sym("j"), sym("i64"), 0]],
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
                                                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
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
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("apple"), [sym("ret"), 16384]],
                [sym("android"), [sym("tailcall"), "rt_acr_auxv_pagesz"]],
                [
                    sym("portable"),
                    [sym("if"), [sym("=="), [sym("arch-id")], 0], [sym("ret"), 4096]],
                    [sym("tailcall"), "rt_acr_auxv_pagesz"]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_auxv_pagesz",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("apple"), [sym("ret"), 0]],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [
                                sym("afd"),
                                sym("i64"),
                                [sym("sys"), sym("openat"), -100, [sym("val->i64"), [sym("data"), "acr_d_auxv_path"]], 524288, 0]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("afd"), 0], [sym("ret"), 65536]],
                        [
                            sym("let"),
                            [
                                [sym("ent"), sym("ptr"), [sym("alloca"), 16]],
                                [sym("got"), sym("i64"), 0],
                                [sym("pg"), sym("i64"), 65536]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("got"), 16],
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
                                                [sym("-"), 16, sym("got")]
                                            ]
                                        ]
                                    ],
                                    [sym("if"), [sym("=="), sym("nr"), -4], [sym("continue")]],
                                    [sym("if"), [sym("<="), sym("nr"), 0], [sym("break")]],
                                    [sym("set!"), sym("got"), [sym("+"), sym("got"), sym("nr")]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("got"), 16],
                                        [
                                            sym("let"),
                                            [[sym("at"), sym("i64"), [sym("load"), sym("i64"), sym("ent"), 0]]],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("at"), 6],
                                                [sym("set!"), sym("pg"), [sym("load"), sym("i64"), sym("ent"), 8]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("and"), [sym("!="), sym("at"), 0], [sym("!="), sym("at"), 6]],
                                                [sym("set!"), sym("got"), 0]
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
                                    [sym("=="), sym("pg"), 4096],
                                    [sym("=="), sym("pg"), 16384],
                                    [sym("=="), sym("pg"), 65536]
                                ],
                                [sym("ret"), sym("pg")]
                            ],
                            [sym("ret"), 0]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Build allocation and platform-specific worker launch, including lib teardown tracking.
# local
def xa_acr_rt_sched_startup_workers():
    return [
        sym("let*"),
        [
            [sym("wbytes"), sym("i64"), [sym("and"), [sym("+"), [sym("*"), sym("nw"), 192], 4095], -4096]],
            [sym("warr"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("wbytes"), 3, 34, -1, 0]]
        ],
        [
            sym("if"),
            [sym("or"), [sym("<="), sym("warr"), 0], [sym("u>"), sym("warr"), -4096]],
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
            [[sym("i"), sym("i64"), 0]],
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
                                [sym("w"), sym("i64"), [sym("+"), sym("warr"), [sym("*"), sym("i"), 192]]],
                                [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                                [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("tc"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_spin_unlock", sym("slk")],
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_sched_err"]],
                                    [sym("ret")]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("slab_en"), 0],
                                [
                                    sym("let"),
                                    [[sym("etc"), sym("i64"), [sym("sys"), sym("mmap"), 0, 131072, 3, 34, -1, 0]]],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("<="), sym("etc"), 0], [sym("u>"), sym("etc"), -4096]],
                                        [
                                            sym("progn"),
                                            [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                            [sym("call-void"), "rt_spin_unlock", sym("slk")],
                                            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_sched_err"]],
                                            [sym("ret")]
                                        ]
                                    ],
                                    [sym("@s"), sym("tc"), 124104, sym("etc")]
                                ]
                            ],
                            [sym("@s"), sym("w"), 72, sym("i")],
                            [sym("@s"), sym("w"), 184, sym("sim_seed")],
                            [sym("@s"), sym("w"), 48, sym("tc")],
                            [sym("@s"), [sym("+"), sym("tc"), 122880], 0, 1125899906842624],
                            [sym("@s"), [sym("+"), sym("tc"), 122888], 0, 0],
                            [sym("@s"), [sym("+"), sym("tc"), 122896], 0, sym("w")],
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
                                    0
                                ],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("!="), sym("slab_en"), 0],
                                        [sym("sys-void"), sym("munmap"), [sym("@l"), sym("tc"), 124104], 131072]
                                    ],
                                    [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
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
                                [sym("w"), sym("i64"), [sym("+"), sym("warr"), [sym("*"), sym("i"), 192]]],
                                [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                                [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("tc"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_spin_unlock", sym("slk")],
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_sched_err"]],
                                    [sym("ret")]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("slab_en"), 0],
                                [
                                    sym("let"),
                                    [[sym("etc"), sym("i64"), [sym("sys"), sym("mmap"), 0, 131072, 3, 34, -1, 0]]],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("<="), sym("etc"), 0], [sym("u>"), sym("etc"), -4096]],
                                        [
                                            sym("progn"),
                                            [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                            [sym("call-void"), "rt_spin_unlock", sym("slk")],
                                            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_sched_err"]],
                                            [sym("ret")]
                                        ]
                                    ],
                                    [sym("@s"), sym("tc"), 124104, sym("etc")]
                                ]
                            ],
                            [sym("@s"), sym("w"), 72, sym("i")],
                            [sym("@s"), sym("w"), 184, sym("sim_seed")],
                            [sym("@s"), sym("w"), 48, sym("tc")],
                            [sym("@s"), [sym("+"), sym("tc"), 122880], 0, 1125899906842624],
                            [sym("@s"), [sym("+"), sym("tc"), 122888], 0, 0],
                            [sym("@s"), [sym("+"), sym("tc"), 122896], 0, sym("w")],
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
                                    0
                                ],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("!="), sym("slab_en"), 0],
                                        [sym("sys-void"), sym("munmap"), [sym("@l"), sym("tc"), 124104], 131072]
                                    ],
                                    [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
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
                                [sym("w"), sym("i64"), [sym("+"), sym("warr"), [sym("*"), sym("i"), 192]]],
                                [sym("map_sz"), sym("i64"), [sym("if"), [sym("=="), sym("slab_en"), 0], 2097152, 2228224]],
                                [sym("stk"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("map_sz"), 3, 34, -1, 0]]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("<="), sym("stk"), 0], [sym("u>"), sym("stk"), -4096]],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_spin_unlock", sym("slk")],
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_sched_err"]],
                                    [sym("ret")]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<"), [sym("sys"), sym("mprotect"), sym("stk"), 4096, 0], 0],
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
                                        [sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, [sym("+"), sym("stk"), 131072], 0, 0, 0]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("tc"), 0],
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
                                    [sym("!="), sym("slab_en"), 0],
                                    [sym("@s"), sym("tc"), 124104, [sym("+"), sym("stk"), 2097152]]
                                ],
                                [sym("@s"), sym("w"), 72, sym("i")],
                                [sym("@s"), sym("w"), 184, sym("sim_seed")],
                                [sym("@s"), sym("w"), 48, sym("tc")],
                                [sym("@s"), [sym("+"), sym("tc"), 122880], 0, 1125899906842624],
                                [sym("@s"), [sym("+"), sym("tc"), 122888], 0, 0],
                                [sym("@s"), [sym("+"), sym("tc"), 122896], 0, sym("w")],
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
                                                [sym("+"), sym("stk"), 2097136],
                                                sym("tc")
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("tid"), 0],
                                        [
                                            sym("progn"),
                                            [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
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
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
            ]
        ],
        [
            sym("let"),
            [[sym("j"), sym("i64"), 0]],
            [
                sym("while"),
                [sym("<"), sym("j"), sym("nw")],
                [
                    sym("let"),
                    [[sym("w"), sym("i64"), [sym("+"), sym("warr"), [sym("*"), sym("j"), 192]]]],
                    [
                        sym("while"),
                        [sym("=="), [sym("@la"), sym("w"), 64], 0],
                        [sym("sys-void"), sym("futex"), [sym("+"), sym("w"), 64], 128, 0, 0, 0, 0]
                    ]
                ],
                [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
            ]
        ],
        [sym("@gsr"), "acr_inited", 1],
        [sym("call-void"), "rt_spin_unlock", sym("slk")]
    ]

# Assemble scheduler initialization, including joinable library workers.
# local
def xa_acr_rt_sched_startup():
    return [[sym("routine"), "rt_acr_ensure_sched", None, sym("->"), None, [sym("if"), [sym("!="), [sym("@gla"), "acr_inited"], 0], [sym("ret")]], [sym("call-void"), "rt_w2p_enter_multicore"], [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_ok"]], [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_err"]], [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_down"]], [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_normal"]], [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_error"]], [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_noproc"]], [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_exit"]], [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_kill"]], [sym("call"), "rt_acr_tbl_ensure"], [sym("call"), "rt_acr_ensure_main"], [sym("let"), [[sym("slk"), sym("i64"), [sym("sym-addr"), "acr_sched_lock"]]], [sym("call-void"), "rt_spin_lock", sym("slk")], [sym("if"), [sym("!="), [sym("@gla"), "acr_inited"], 0], [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("slk")], [sym("ret")]]], [sym("let"), [[sym("tfd"), sym("i64"), [sym("sys"), sym("fcntl"), 0, 1030, 512]]], [sym("if"), [sym(">="), sym("tfd"), 0], [sym("sys-void"), sym("close"), sym("tfd")]]], [sym("let*"), [[sym("ncpu"), sym("i64"), [sym("call"), "rt_w2p_count_online_cpus"]], [sym("def_w"), sym("i64"), [sym("if"), [sym("<="), sym("ncpu"), 0], 1, [sym("if"), [sym(">"), sym("ncpu"), 4], 4, sym("ncpu")]]], [sym("sim_seed"), sym("i64"), [sym("call"), "rt_acr_parse_sim_seed"]], [sym("nw_env"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_workers"]], 18, sym("def_w"), 1, 256]], [sym("nw"), sym("i64"), [sym("if"), [sym("!="), sym("sim_seed"), 0], 1, sym("nw_env")]], [sym("nur_budget"), sym("i64"), [sym("if"), [sym("<"), sym("nw"), 8], 33554432, [sym("*"), sym("nw"), 4194304]]], [sym("budget"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_budget"]], 17, 2000, 1, 100000000]], [sym("stk_kb"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_stack_kb"]], 19, 256, 64, 2048]], [sym("mframe"), sym("i64"), [sym("@gla"), "acr_max_frame"]], [sym("guard_bytes"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1], [sym("+"), 278528, [sym("and"), [sym("+"), sym("mframe"), 16383], -16384]], [sym("+"), 266240, [sym("and"), [sym("+"), sym("mframe"), 4095], -4096]]]], [sym("stk_bytes"), sym("i64"), [sym("+"), [sym("if"), [sym("=="), [sym("arch-id")], 1], [sym("and"), [sym("+"), [sym("*"), sym("stk_kb"), 1024], 16383], -16384], [sym("and"), [sym("+"), [sym("*"), sym("stk_kb"), 1024], 4095], -4096]], sym("guard_bytes")]], [sym("max_live"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_max_live"]], 19, 100000, 1, 1000000]], [sym("max_mbox"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_max_mbox"]], 19, 1000000, 1, 100000000]], [sym("pool_cap_def"), sym("i64"), [sym("if"), [sym(">"), sym("nw"), 32], [sym("if"), [sym(">"), [sym("shl"), sym("nw"), 3], 1024], 1024, [sym("shl"), sym("nw"), 3]], 256]], [sym("pool_cap"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_pool_cap"]], 19, sym("pool_cap_def"), 0, 1024]], [sym("steal_env"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_work_steal"]], 21, 1, 0, 1]], [sym("steal_en"), sym("i64"), [sym("if"), [sym("!="), sym("sim_seed"), 0], 0, sym("steal_env")]], [sym("guard_pg"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_guard_pages"]], 22, 0, 0, 1]], [sym("slab_en"), sym("i64"), [sym("if"), [sym("!="), sym("guard_pg"), 0], 0, [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_slab"]], 15, 1, 0, 1]]], [sym("nur_kb"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_nursery_kb"]], 21, 16, 16, 256]], [sym("nur_bytes"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1], [sym("and"), [sym("+"), [sym("*"), sym("nur_kb"), 1024], 16383], -16384], [sym("and"), [sym("+"), [sym("*"), sym("nur_kb"), 1024], 4095], -4096]]], [sym("tc_cache_def"), sym("i64"), [sym("if"), [sym(">"), sym("nw"), 128], [sym("shl"), sym("nw"), 3], 1024]], [sym("tc_cache"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_tc_cache"]], 19, sym("tc_cache_def"), 0, 1000000]], [sym("msg_cap_base"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 1024, 4096]], [sym("msg_cap_s"), sym("i64"), [sym("if"), [sym(">"), sym("nw"), 8], [sym("*"), sym("msg_cap_base"), [sym("shr"), [sym("+"), sym("nw"), 7], 3]], sym("msg_cap_base")]], [sym("msg_cap_def"), sym("i64"), [sym("if"), [sym(">"), sym("msg_cap_s"), 65536], 65536, sym("msg_cap_s")]], [sym("msg_cap"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_msg_pool_cap"]], 23, sym("msg_cap_def"), 0, 65536]], [sym("old_cap_def"), sym("i64"), [sym("if"), [sym(">"), sym("nw"), 8], [sym("if"), [sym(">"), [sym("shl"), sym("nw"), 23], 536870912], 536870912, [sym("shl"), sym("nw"), 23]], 67108864]], [sym("old_cap"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_old_pool_cap"]], 23, sym("old_cap_def"), 0, 1073741824]], [sym("fsgs_env"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_fsgsbase"]], 19, 1, 0, 1]], [sym("use_fsgs"), sym("i64"), [sym("if"), [sym("!="), sym("fsgs_env"), 0], [sym("call"), "rt_acr_probe_fsgsbase"], 0]]], [sym("@gsr"), "acr_use_fsgsbase", sym("use_fsgs")], [sym("call"), "rt_acr_pagesz"], [sym("call-void"), "rt_acr_vdso_init"], [sym("@gsr"), "acr_sim_seed", sym("sim_seed")], [sym("@gs"), "acr_sim_rng", sym("sim_seed")], [sym("@gs"), "acr_sim_started", 0], [sym("if"), [sym("!="), sym("sim_seed"), 0], [sym("let"), [[sym("fail_reattach"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_sim_tc_oom"]], 21, 0, 0, 1]]], [sym("@gs"), "acr_sim_tc_oom", sym("fail_reattach")]]], [sym("@gsr"), "acr_slab_enabled", sym("slab_en")], [sym("@gsr"), "acr_nursery_bytes", sym("nur_bytes")], [sym("let*"), [[sym("raw_nur"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_nursery_max"]], 22, -1, 0, 262144]], [sym("max_nur"), sym("i64"), [sym("if"), [sym("<"), sym("raw_nur"), 0], 262144, sym("raw_nur")]], [sym("main_nur"), sym("i64"), [sym("tc-load"), sym("nursery-size")]], [sym("cap"), sym("i64"), [sym("if"), [sym("and"), [sym(">"), sym("main_nur"), 0], [sym("<"), sym("main_nur"), sym("max_nur")]], sym("main_nur"), sym("max_nur")]], [sym("aligned"), sym("i64"), [sym("and"), sym("cap"), -16384]]], [sym("@gsr"), "acr_nursery_max", [sym("if"), [sym("=="), sym("slab_en"), 0], 0, [sym("if"), [sym("<"), sym("raw_nur"), 0], [sym("-"), 0, sym("aligned")], sym("aligned")]]]], [sym("@gsr"), "acr_tc_cache", sym("tc_cache")], [sym("@gsr"), "acr_tc_eff_cap", sym("tc_cache")], [sym("@gsr"), "acr_msg_cap", [sym("+"), sym("msg_cap"), 1]], [sym("@gsr"), "acr_old_pool_cap", [sym("+"), sym("old_cap"), 1]], [sym("@gsr"), "acr_nur_pool_cap", 0], [sym("@gsr"), "acr_pool_cap", sym("pool_cap")], [sym("@gsr"), "acr_steal_enabled", sym("steal_en")], [sym("@gsr"), "acr_nworkers", sym("nw")], [sym("@gsr"), "acr_nur_budget", sym("nur_budget")], [sym("@gsr"), "acr_slice_budget", sym("budget")], [sym("@gsr"), "acr_stack_bytes", sym("stk_bytes")], [sym("@gsr"), "acr_guard_bytes", sym("guard_bytes")], [sym("@gsr"), "acr_max_live", sym("max_live")], [sym("@gsr"), "acr_max_mbox", sym("max_mbox")], xa_acr_rt_sched_startup_workers()]]]]

# Emit heap reclamation and actor exception handling.
# local
def xa_acr_rt_sched_actor_catch():
    return [
        [
            sym("routine"),
            "rt_acr_reclaim_heap_keep_rb",
            [[sym("tc"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_w2p_pool_reset_scratch"],
            [sym("tc-store"), sym("is-major"), 0],
            [
                sym("if"),
                [sym("=="), [sym("@l"), [sym("+"), sym("tc"), 69632], 0], 0],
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
                        [[sym("os_split"), sym("i64"), [sym("@l"), [sym("+"), sym("tc"), 184], 0]]],
                        [sym("if"), [sym("!="), sym("os_split"), 0], [sym("@s"), [sym("+"), sym("tc"), 184], 0, 0]],
                        [
                            sym("if"),
                            [sym("and"), [sym("!="), sym("os"), 0], [sym("u>"), sym("oe"), sym("os")]],
                            [
                                sym("if"),
                                [sym("!="), sym("os_split"), 0],
                                [sym("sys-void"), sym("munmap"), sym("os"), [sym("-"), sym("oe"), sym("os")]],
                                [sym("call-void"), "rt_acr_old_free", sym("os"), [sym("-"), sym("oe"), sym("os")], -1]
                            ]
                        ]
                    ],
                    [sym("tc-store"), sym("old-start"), 0],
                    [sym("tc-store"), sym("old-end"), 0],
                    [sym("tc-store"), sym("old-bump"), 0],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("alt_s"), 0],
                            [sym("!="), sym("alt_s"), sym("os")],
                            [sym("!="), sym("alt_s"), sym("ns")],
                            [sym("u>"), sym("alt_e"), sym("alt_s")]
                        ],
                        [sym("sys-void"), sym("munmap"), sym("alt_s"), [sym("-"), sym("alt_e"), sym("alt_s")]]
                    ],
                    [sym("tc-store"), sym("old-alt-start"), 0],
                    [sym("tc-store"), sym("old-alt-end"), 0],
                    [sym("tc-store"), sym("remset-count"), 0],
                    [
                        sym("if"),
                        [sym("and"), [sym("!="), sym("rb"), 0], [sym("!="), sym("rc"), 512]],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [sym(">"), sym("rc"), 0],
                                [sym("sys-void"), sym("munmap"), sym("rb"), [sym("shl"), sym("rc"), 3]]
                            ],
                            [sym("tc-store"), sym("remset-buf"), 0],
                            [sym("tc-store"), sym("remset-cap"), 0]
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
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [
                sym("let*"),
                [
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [sym("sv"), sym("i64"), [sym("@l"), [sym("+"), sym("tc"), 122920], 0]]
                ],
                [
                    sym("@s"),
                    [sym("+"), sym("tc"), 122904],
                    0,
                    [sym("+"), [sym("@l"), [sym("+"), sym("tc"), 122904], 0], 1]
                ],
                [sym("@s"), [sym("+"), sym("tc"), 63392], 0, 0],
                [sym("@s"), [sym("+"), sym("tc"), 504], 0, 0],
                [
                    sym("if"),
                    [sym("!="), [sym("@l"), [sym("+"), sym("tc"), 69632], 0], 0],
                    [sym("progn"), [sym("sys-void"), sym("exit_group"), 125], [sym("ret")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("sv"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "acr_d_err_pfx"]],
                        [sym("call-void"), "rt_write_cstr", 2, sym("msg")],
                        [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "acr_d_nl"]],
                        [sym("sys-void"), sym("exit_group"), 1],
                        [sym("ret")]
                    ]
                ],
                [sym("@s"), [sym("+"), sym("tc"), 344], 0, [sym("@l"), sym("sv"), 0]],
                [sym("@s"), [sym("+"), sym("tc"), 352], 0, [sym("@l"), sym("sv"), 8]],
                [sym("@s"), [sym("+"), sym("tc"), 360], 0, [sym("@l"), sym("sv"), 16]],
                [sym("@s"), [sym("+"), sym("tc"), 376], 0, [sym("@l"), sym("sv"), 24]],
                [sym("@s"), [sym("+"), sym("tc"), 384], 0, [sym("@l"), sym("sv"), 32]],
                [sym("@s"), [sym("+"), sym("tc"), 392], 0, [sym("@l"), sym("sv"), 40]],
                [sym("call-void"), "rt_sb_unlock_locks", sym("msg")],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [[sym("node"), sym("i64"), [sym("@l"), [sym("+"), sym("tc"), 400], 0]]],
                        [sym("if"), [sym("=="), sym("node"), 0], [sym("break")]],
                        [sym("@s"), [sym("+"), sym("tc"), 400], 0, [sym("@l"), [sym("+"), sym("node"), 33554424], 0]],
                        [sym("sys-void"), sym("munmap"), sym("node"), 33554432]
                    ]
                ],
                [sym("@s"), [sym("+"), sym("tc"), 280], 0, 0],
                [sym("@s"), [sym("+"), sym("tc"), 288], 0, 0],
                [sym("@s"), [sym("+"), sym("tc"), 296], 0, 0],
                [sym("@s"), [sym("+"), sym("tc"), 304], 0, 0],
                [sym("@s"), [sym("+"), sym("tc"), 480], 0, 0],
                [sym("@s"), [sym("+"), sym("tc"), 488], 0, 0],
                [
                    sym("let"),
                    [[sym("sblim"), sym("i64"), [sym("tc-load"), sym("sb-stack-limit")]]],
                    [
                        sym("if"),
                        [sym("!="), sym("sblim"), 0],
                        [
                            sym("progn"),
                            [sym("tc-store"), sym("sb-stack-limit"), 0],
                            [sym("sys-void"), sym("munmap"), [sym("-"), sym("sblim"), 131072], 16777216]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_acr_reclaim_heap_keep_rb", sym("tc")],
                [sym("hp-set"), [sym("tc-load"), sym("nursery-start")]],
                [sym("hl-set"), [sym("tc-load"), sym("nursery-end")]],
                [sym("@s"), [sym("+"), sym("tc"), 122904], 0, 0],
                [sym("call-void"), "rt_acr_actor_finish", 1],
                [sym("ret")]
            ]
        ]
    ]

# Emit green-actor entry and apply-list dispatch.
# local
def xa_acr_rt_sched_actor_start():
    return [
        [
            sym("routine"),
            "rt_acr_apply_list_entry",
            None,
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("tc0"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [sym("act"), sym("i64"), [sym("@l"), [sym("+"), sym("tc0"), 122888], 0]],
                    [sym("sv"), sym("ptr"), [sym("alloca"), 48]],
                    [sym("ab"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                    [sym("sw0"), sym("i64"), [sym("@l"), sym("act"), 224]],
                    [sym("sw1"), sym("i64"), [sym("@l"), sym("act"), 232]]
                ],
                [sym("@s"), sym("act"), 232, 0],
                [sym("@sr"), sym("act"), 224, 0],
                [sym("store"), sym("i64"), sym("sv"), 0, [sym("@l"), [sym("+"), sym("tc0"), 344], 0]],
                [sym("store"), sym("i64"), sym("sv"), 8, [sym("@l"), [sym("+"), sym("tc0"), 352], 0]],
                [sym("store"), sym("i64"), sym("sv"), 16, [sym("@l"), [sym("+"), sym("tc0"), 360], 0]],
                [sym("store"), sym("i64"), sym("sv"), 24, [sym("@l"), [sym("+"), sym("tc0"), 376], 0]],
                [sym("store"), sym("i64"), sym("sv"), 32, [sym("@l"), [sym("+"), sym("tc0"), 384], 0]],
                [sym("store"), sym("i64"), sym("sv"), 40, [sym("@l"), [sym("+"), sym("tc0"), 392], 0]],
                [sym("@s"), [sym("+"), sym("tc0"), 122920], 0, [sym("ptr->i64"), sym("sv")]],
                [
                    sym("if"),
                    [sym("=="), [sym("@la"), sym("act"), 192], 2],
                    [
                        sym("let"),
                        [[sym("kmsg"), sym("i64"), [sym("@l"), sym("act"), 112]]],
                        [sym("store"), sym("val"), [sym("i64->ptr"), sym("act")], 104, [None]],
                        [sym("@sr"), sym("act"), 112, 0],
                        [sym("call-void"), "rt_acr_sarg_free", sym("kmsg")],
                        [sym("call-void"), "rt_acr_actor_finish", 1]
                    ]
                ],
                [sym("@s"), [sym("+"), sym("tc0"), 63392], 0, [sym("sym-addr"), "rt_acr_actor_catch"]],
                [sym("tc-store"), sym("sandbox"), 0],
                [
                    sym("let*"),
                    [
                        [sym("fn"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("act")], 104]],
                        [sym("amsg"), sym("i64"), [sym("@l"), sym("act"), 112]]
                    ],
                    [sym("store"), sym("val"), [sym("i64->ptr"), sym("act")], 104, [None]],
                    [
                        sym("let"),
                        [[sym("args"), sym("val"), [None]]],
                        [
                            sym("if"),
                            [sym("!="), sym("amsg"), 0],
                            [
                                sym("if"),
                                [sym("u<="), sym("amsg"), 15],
                                [
                                    sym("let"),
                                    [
                                        [sym("w0"), sym("i64"), sym("sw0")],
                                        [sym("w1"), sym("i64"), sym("sw1")],
                                        [sym("argc"), sym("i64"), [sym("and"), sym("amsg"), 3]],
                                        [sym("v0"), sym("val"), [None]]
                                    ],
                                    [sym("@sr"), sym("act"), 112, 0],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("and"), sym("amsg"), 4], 0],
                                        [
                                            sym("let"),
                                            [[sym("p0"), sym("i64"), [sym("call"), "rt_alloc", 16]]],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("p0"), 0],
                                                [sym("call-void"), "rt_gc_oom"],
                                                [
                                                    sym("progn"),
                                                    [sym("@s"), sym("p0"), 0, 4168],
                                                    [sym("@s"), sym("p0"), 8, sym("w0")],
                                                    [sym("set!"), sym("v0"), [sym("i64->val"), [sym("or"), sym("p0"), 5]]]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("set!"),
                                            sym("v0"),
                                            [sym("if"), [sym("=="), sym("w0"), 6], [sym("true")], [sym("i64->val"), sym("w0")]]
                                        ]
                                    ],
                                    [
                                        sym("let"),
                                        [
                                            [sym("v1"), sym("val"), [None]],
                                            [sym("n"), sym("i64"), [sym("if"), [sym("=="), sym("argc"), 1], 1, 2]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("n"), 2],
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("and"), sym("amsg"), 8], 0],
                                                [
                                                    sym("let"),
                                                    [[sym("p1"), sym("i64"), [sym("call"), "rt_alloc", 16]]],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("p1"), 0],
                                                        [sym("call-void"), "rt_gc_oom"],
                                                        [
                                                            sym("progn"),
                                                            [sym("@s"), sym("p1"), 0, 4168],
                                                            [sym("@s"), sym("p1"), 8, sym("w1")],
                                                            [sym("set!"), sym("v1"), [sym("i64->val"), [sym("or"), sym("p1"), 5]]]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("set!"),
                                                    sym("v1"),
                                                    [sym("if"), [sym("=="), sym("w1"), 6], [sym("true")], [sym("i64->val"), sym("w1")]]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("=="), [sym("and"), [sym("val->i64"), sym("fn")], 7], 4],
                                                [sym("=="), [sym("@l"), [sym("-"), [sym("val->i64"), sym("fn")], 4], 16], sym("n")]
                                            ],
                                            [
                                                sym("progn"),
                                                [sym("store"), sym("val"), [sym("i64->ptr"), sym("ab")], 0, sym("v0")],
                                                [sym("store"), sym("val"), [sym("i64->ptr"), sym("ab")], 8, sym("v1")],
                                                [
                                                    sym("let"),
                                                    [[sym("_r"), sym("val"), [sym("call-rt"), "rt_call_clo", sym("fn"), sym("n"), sym("ab")]]],
                                                    [sym("ret"), [None]]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("n"), 1],
                                            [sym("set!"), sym("args"), [sym("call"), "rt_b_cons", sym("v0"), [None]]],
                                            [
                                                sym("let"),
                                                [[sym("tail1"), sym("val"), [sym("call"), "rt_b_cons", sym("v1"), [None]]]],
                                                [sym("set!"), sym("args"), [sym("call"), "rt_b_cons", sym("v0"), sym("tail1")]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let-mv"),
                                    [[sym("dec"), sym("val")], [sym("ok"), sym("i64")]],
                                    [sym("call"), "rt_wire_decode", sym("amsg")],
                                    [sym("@sr"), sym("act"), 112, 0],
                                    [sym("call-void"), "rt_acr_sarg_free", sym("amsg")],
                                    [sym("if"), [sym("!="), sym("ok"), 0], [sym("set!"), sym("args"), sym("dec")]]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("_ign"), sym("val"), [sym("call-rt"), "rt_apply_list", sym("fn"), sym("args")]]],
                            [sym("ret"), [None]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_actor_entry",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_acr_finish_handoff"],
            [
                sym("let"),
                [[sym("_res"), sym("val"), [sym("call"), "rt_acr_apply_list_entry"]]],
                [sym("call-void"), "rt_acr_actor_finish", 0],
                [sym("ret")]
            ]
        ]
    ]

# Emit actor termination and deferred preemption.
# local
def xa_acr_rt_sched_actor_exit():
    return [
        [
            sym("routine"),
            "rt_acr_actor_finish",
            [[sym("err_in"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [
                sym("let*"),
                [
                    [sym("tc1"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [sym("act"), sym("i64"), [sym("@l"), [sym("+"), sym("tc1"), 122888], 0]]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("is_err"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("and"), [sym("=="), sym("err_in"), 0], [sym("!="), [sym("@la"), sym("act"), 192], 2]],
                                0,
                                1
                            ]
                        ],
                        [sym("pbatch"), sym("i64"), [sym("@l"), sym("act"), 232]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("pbatch"), 0],
                        [
                            sym("progn"),
                            [sym("@sr"), sym("act"), 224, 0],
                            [sym("@s"), sym("act"), 232, 0],
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), sym("pbatch"), 1], 0],
                                [sym("call-void"), "rt_acr_mlane_free_list", [sym("-"), sym("pbatch"), 1]],
                                [sym("call-void"), "rt_acr_msg_free", sym("pbatch")]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("@l"), [sym("+"), sym("tc1"), 63392], 0], 0],
                        [sym("@s"), [sym("+"), sym("tc1"), 63392], 0, 0]
                    ],
                    [sym("@s"), [sym("+"), sym("tc1"), 122920], 0, 0],
                    [sym("@s"), [sym("+"), sym("tc1"), 122904], 0, 1],
                    [
                        sym("while"),
                        [sym("=="), 1, 1],
                        [
                            sym("let"),
                            [[sym("node"), sym("i64"), [sym("@l"), [sym("+"), sym("tc1"), 400], 0]]],
                            [sym("if"), [sym("=="), sym("node"), 0], [sym("break")]],
                            [sym("@s"), [sym("+"), sym("tc1"), 400], 0, [sym("@l"), [sym("+"), sym("node"), 33554424], 0]],
                            [sym("sys-void"), sym("munmap"), sym("node"), 33554432]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("sblim"), sym("i64"), [sym("tc-load"), sym("sb-stack-limit")]]],
                        [
                            sym("if"),
                            [sym("!="), sym("sblim"), 0],
                            [
                                sym("progn"),
                                [sym("tc-store"), sym("sb-stack-limit"), 0],
                                [sym("sys-void"), sym("munmap"), [sym("-"), sym("sblim"), 131072], 16777216]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("@l"), [sym("+"), sym("tc1"), 69648], 0], 0],
                        [sym("call-void"), "rt_w2p_sbin_release_all", 1],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [sym("!="), [sym("@l"), [sym("+"), sym("tc1"), 69704], 0], 0],
                                [sym("@s"), [sym("+"), sym("tc1"), 69704], 0, 0]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("@l"), [sym("+"), sym("tc1"), 69712], 0], 0],
                                [sym("@s"), [sym("+"), sym("tc1"), 69712], 0, 0]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("@l"), [sym("+"), sym("tc1"), 69720], 0], 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc1"), 0],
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
                        [sym("hp-set"), 0],
                        [sym("hl-set"), 0],
                        [sym("tc-store"), sym("nursery-start"), 0],
                        [sym("tc-store"), sym("nursery-end"), 0],
                        [sym("tc-store"), sym("nursery-size"), 0],
                        [sym("tc-store"), sym("old-start"), 0],
                        [sym("tc-store"), sym("old-end"), 0],
                        [sym("tc-store"), sym("old-bump"), 0],
                        [sym("tc-store"), sym("old-alt-start"), 0],
                        [sym("tc-store"), sym("old-alt-end"), 0],
                        [sym("tc-store"), sym("remset-buf"), 0],
                        [sym("tc-store"), sym("remset-count"), 0],
                        [sym("tc-store"), sym("remset-cap"), 0],
                        [
                            sym("let*"),
                            [
                                [sym("base_nsz"), sym("i64"), [sym("@gla"), "acr_nursery_bytes"]],
                                [sym("stk1"), sym("i64"), [sym("@l"), sym("act"), 40]],
                                [sym("ssz1"), sym("i64"), [sym("@l"), sym("act"), 48]],
                                [
                                    sym("slab1"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("stk1"), 0], [sym("!="), [sym("@gla"), "acr_slab_enabled"], 0]],
                                        1,
                                        0
                                    ]
                                ],
                                [
                                    sym("cns"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("!="), sym("slab1"), 0],
                                        [sym("+"), [sym("+"), sym("stk1"), sym("ssz1")], 3456],
                                        [sym("+"), sym("tc1"), 123008]
                                    ]
                                ],
                                [sym("keep_ns"), sym("i64"), [sym("if"), [sym("=="), sym("ns"), sym("cns")], 1, 0]],
                                [
                                    sym("keep_rb"),
                                    sym("i64"),
                                    [sym("if"), [sym("=="), sym("rb"), [sym("+"), sym("cns"), sym("base_nsz")]], 1, 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("keep_ns"), 0],
                                [sym("@s"), [sym("+"), sym("tc1"), 122968], 0, sym("ns")],
                                [
                                    sym("progn"),
                                    [sym("@s"), [sym("+"), sym("tc1"), 122968], 0, 0],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("ns"), 0], [sym(">"), sym("nsz"), 0]],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("slab1"), 0],
                                            [
                                                sym("progn"),
                                                [sym("call-void"), "rt_acr_nur_free", sym("ns"), sym("nsz")],
                                                [
                                                    sym("xadd"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_grown"]],
                                                    0,
                                                    [sym("-"), 0, sym("nsz")]
                                                ]
                                            ],
                                            [sym("sys-void"), sym("munmap"), sym("ns"), sym("nsz")]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("keep_rb"), 0],
                                [sym("@s"), [sym("+"), sym("tc1"), 122976], 0, sym("rb")],
                                [
                                    sym("progn"),
                                    [sym("@s"), [sym("+"), sym("tc1"), 122976], 0, 0],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("rb"), 0], [sym(">"), sym("rc"), 0]],
                                        [sym("sys-void"), sym("munmap"), sym("rb"), [sym("shl"), sym("rc"), 3]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("os_split"), sym("i64"), [sym("@l"), [sym("+"), sym("tc1"), 184], 0]]],
                            [sym("if"), [sym("!="), sym("os_split"), 0], [sym("@s"), [sym("+"), sym("tc1"), 184], 0, 0]],
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("os"), 0], [sym("u>"), sym("oe"), sym("os")]],
                                [
                                    sym("if"),
                                    [sym("!="), sym("os_split"), 0],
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
                                [sym("!="), sym("alt_s"), 0],
                                [sym("!="), sym("alt_s"), sym("os")],
                                [sym("!="), sym("alt_s"), sym("ns")],
                                [sym("u>"), sym("alt_e"), sym("alt_s")]
                            ],
                            [sym("sys-void"), sym("munmap"), sym("alt_s"), [sym("-"), sym("alt_e"), sym("alt_s")]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym("=="), sym("is_err"), 0], [sym("=="), [sym("@la"), sym("act"), 192], 2]],
                        [sym("set!"), sym("is_err"), 1]
                    ],
                    [sym("@s"), [sym("+"), sym("tc1"), 122928], 0, [sym("if"), [sym("=="), sym("is_err"), 0], 3, 4]],
                    [
                        sym("let*"),
                        [
                            [sym("w1"), sym("i64"), [sym("@l"), [sym("+"), sym("tc1"), 122896], 0]],
                            [sym("sched_rsp"), sym("i64"), [sym("@l"), sym("w1"), 40]],
                            [sym("sched_tc"), sym("i64"), [sym("@l"), sym("w1"), 48]]
                        ],
                        [
                            sym("call-void"),
                            "rt_acr_ctx_switch",
                            [sym("+"), sym("act"), 24],
                            sym("sched_rsp"),
                            sym("sched_tc")
                        ]
                    ],
                    [sym("sys-void"), sym("exit_group"), 124],
                    [sym("ret")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_poll_slow",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [sym("act"), sym("i64"), [sym("@l"), [sym("+"), sym("tc"), 122888], 0]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("act"), 0],
                    [sym("progn"), [sym("@s"), [sym("+"), sym("tc"), 122880], 0, 1125899906842624], [sym("ret")]]
                ],
                [
                    sym("if"),
                    [sym(">"), [sym("@l"), [sym("+"), sym("tc"), 122904], 0], 0],
                    [sym("progn"), [sym("@s"), [sym("+"), sym("tc"), 122912], 0, 1], [sym("ret")]]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("@la"), sym("act"), 192], 2],
                    [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_killed"]], [sym("ret")]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("w"), sym("i64"), [sym("@l"), [sym("+"), sym("tc"), 122896], 0]],
                        [sym("sched_rsp"), sym("i64"), [sym("@l"), sym("w"), 40]],
                        [sym("sched_tc"), sym("i64"), [sym("@l"), sym("w"), 48]]
                    ],
                    [sym("@s"), [sym("+"), sym("tc"), 122912], 0, 0],
                    [sym("@s"), [sym("+"), sym("tc"), 122928], 0, 1],
                    [
                        sym("call-void"),
                        "rt_acr_ctx_switch",
                        [sym("+"), sym("act"), 24],
                        sym("sched_rsp"),
                        sym("sched_tc")
                    ],
                    [sym("call-void"), "rt_acr_finish_handoff"],
                    [sym("ret")]
                ]
            ]
        ]
    ]

# Emit Linux ELF64 vDSO auxv reader and symbol resolver.
# local
def xa_acr_rt_sched_vdso_elf():
    return [
        [
            sym("routine"),
            "rt_acr_auxv_ehdr",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("apple"), [sym("ret"), 0]],
                [sym("android"), [sym("ret"), 0]],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [
                                sym("afd"),
                                sym("i64"),
                                [sym("sys"), sym("openat"), -100, [sym("val->i64"), [sym("data"), "acr_d_auxv_path"]], 524288, 0]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("afd"), 0], [sym("ret"), 0]],
                        [
                            sym("let"),
                            [
                                [sym("ent"), sym("ptr"), [sym("alloca"), 16]],
                                [sym("got"), sym("i64"), 0],
                                [sym("ehdr"), sym("i64"), 0]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("got"), 16],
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
                                                [sym("-"), 16, sym("got")]
                                            ]
                                        ]
                                    ],
                                    [sym("if"), [sym("=="), sym("nr"), -4], [sym("continue")]],
                                    [sym("if"), [sym("<="), sym("nr"), 0], [sym("break")]],
                                    [sym("set!"), sym("got"), [sym("+"), sym("got"), sym("nr")]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("got"), 16],
                                        [
                                            sym("let"),
                                            [[sym("at"), sym("i64"), [sym("load"), sym("i64"), sym("ent"), 0]]],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("at"), 33],
                                                [sym("set!"), sym("ehdr"), [sym("load"), sym("i64"), sym("ent"), 8]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("and"), [sym("!="), sym("at"), 0], [sym("!="), sym("at"), 33]],
                                                [sym("set!"), sym("got"), 0]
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
                [[sym("i"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 64],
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
                        [sym("if"), [sym("!="), sym("ca"), sym("cb")], [sym("ret"), 0]],
                        [sym("if"), [sym("=="), sym("ca"), 0], [sym("ret"), 1]],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [sym("ret"), 0]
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
                        [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("gp"), 0]], 4294967295]
                    ],
                    [
                        sym("symoff"),
                        sym("i64"),
                        [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("gp"), 4]], 4294967295]
                    ],
                    [
                        sym("bsz"),
                        sym("i64"),
                        [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("gp"), 8]], 4294967295]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("nb"), 0], [sym(">"), sym("nb"), 4096], [sym(">"), sym("bsz"), 4096]],
                    [sym("ret"), 0]
                ],
                [
                    sym("let"),
                    [
                        [sym("buckets"), sym("i64"), [sym("+"), [sym("+"), sym("gh"), 16], [sym("shl"), sym("bsz"), 3]]],
                        [sym("max_s"), sym("i64"), 0],
                        [sym("i"), sym("i64"), 0]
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
                                            [sym("load"), sym("i32"), [sym("i64->ptr"), sym("buckets")], [sym("shl"), sym("i"), 2]]
                                        ],
                                        4294967295
                                    ]
                                ]
                            ],
                            [sym("if"), [sym(">"), sym("b"), sym("max_s")], [sym("set!"), sym("max_s"), sym("b")]]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [sym("if"), [sym("<"), sym("max_s"), sym("symoff")], [sym("ret"), sym("symoff")]],
                    [
                        sym("let"),
                        [
                            [sym("chains"), sym("i64"), [sym("+"), sym("buckets"), [sym("shl"), sym("nb"), 2]]],
                            [sym("cur"), sym("i64"), sym("max_s")],
                            [sym("guard"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("guard"), 1024],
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
                                                    [sym("shl"), [sym("-"), sym("cur"), sym("symoff")], 2]
                                                ]
                                            ],
                                            4294967295
                                        ]
                                    ]
                                ],
                                [sym("if"), [sym("!="), [sym("and"), sym("cv"), 1], 0], [sym("ret"), [sym("+"), sym("cur"), 1]]],
                                [sym("set!"), sym("cur"), [sym("+"), sym("cur"), 1]],
                                [sym("set!"), sym("guard"), [sym("+"), sym("guard"), 1]]
                            ]
                        ],
                        [sym("ret"), 0]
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
            [sym("if"), [sym("=="), sym("base"), 0], [sym("ret"), 0]],
            [
                sym("let"),
                [[sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("base")]]],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 0]], 4294967295],
                        1179403647
                    ],
                    [sym("ret"), 0]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), 4]], 2],
                        [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), 5]], 1]
                    ],
                    [sym("ret"), 0]
                ],
                [
                    sym("let"),
                    [
                        [sym("phoff"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 32]],
                        [
                            sym("phent"),
                            sym("i64"),
                            [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("bp"), 54]], 65535]
                        ],
                        [
                            sym("phnum"),
                            sym("i64"),
                            [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("bp"), 56]], 65535]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("=="), sym("phoff"), 0],
                            [sym("<"), sym("phent"), 56],
                            [sym("=="), sym("phnum"), 0],
                            [sym(">"), sym("phnum"), 64]
                        ],
                        [sym("ret"), 0]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("load_bias"), sym("i64"), 0],
                            [sym("has_load"), sym("i64"), 0],
                            [sym("dyn_va"), sym("i64"), 0],
                            [sym("has_dyn"), sym("i64"), 0],
                            [sym("i"), sym("i64"), 0]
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
                                        [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("ph"), 0]], 4294967295]
                                    ],
                                    [sym("po"), sym("i64"), [sym("load"), sym("i64"), sym("ph"), 8]],
                                    [sym("pva"), sym("i64"), [sym("load"), sym("i64"), sym("ph"), 16]]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("=="), sym("pt"), 1], [sym("=="), sym("has_load"), 0]],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("load_bias"), [sym("-"), [sym("+"), sym("base"), sym("po")], sym("pva")]],
                                        [sym("set!"), sym("has_load"), 1]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("pt"), 2],
                                    [sym("progn"), [sym("set!"), sym("dyn_va"), sym("pva")], [sym("set!"), sym("has_dyn"), 1]]
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("has_load"), 0], [sym("=="), sym("has_dyn"), 0]],
                            [sym("ret"), 0]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("dyn"), sym("i64"), [sym("+"), sym("load_bias"), sym("dyn_va")]],
                                [sym("strtab"), sym("i64"), 0],
                                [sym("symtab"), sym("i64"), 0],
                                [sym("sysv_h"), sym("i64"), 0],
                                [sym("gnu_h"), sym("i64"), 0],
                                [sym("di"), sym("i64"), 0]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("di"), 256],
                                [
                                    sym("let"),
                                    [
                                        [sym("tag"), sym("i64"), [sym("@l"), [sym("+"), sym("dyn"), [sym("shl"), sym("di"), 4]], 0]],
                                        [sym("dv"), sym("i64"), [sym("@l"), [sym("+"), sym("dyn"), [sym("shl"), sym("di"), 4]], 8]]
                                    ],
                                    [sym("if"), [sym("=="), sym("tag"), 0], [sym("break")]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("tag"), 5],
                                        [sym("set!"), sym("strtab"), [sym("+"), sym("load_bias"), sym("dv")]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("tag"), 6],
                                        [sym("set!"), sym("symtab"), [sym("+"), sym("load_bias"), sym("dv")]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("tag"), 4],
                                        [sym("set!"), sym("sysv_h"), [sym("+"), sym("load_bias"), sym("dv")]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("tag"), 1879047925],
                                        [sym("set!"), sym("gnu_h"), [sym("+"), sym("load_bias"), sym("dv")]]
                                    ]
                                ],
                                [sym("set!"), sym("di"), [sym("+"), sym("di"), 1]]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("strtab"), 0], [sym("=="), sym("symtab"), 0]],
                                [sym("ret"), 0]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("nsyms"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("!="), sym("sysv_h"), 0],
                                            [
                                                sym("and"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("sysv_h")], 4]],
                                                4294967295
                                            ],
                                            [sym("if"), [sym("!="), sym("gnu_h"), 0], [sym("call"), "rt_acr_vdso_gnu_nsyms", sym("gnu_h")], 0]
                                        ]
                                    ],
                                    [sym("si"), sym("i64"), 1]
                                ],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("<="), sym("nsyms"), 1], [sym(">"), sym("nsyms"), 1024]],
                                    [sym("ret"), 0]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("si"), sym("nsyms")],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("symtab"), [sym("*"), sym("si"), 24]]]],
                                            [
                                                sym("sname"),
                                                sym("i64"),
                                                [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("sp"), 0]], 4294967295]
                                            ],
                                            [sym("sinfo"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), 4]]],
                                            [
                                                sym("shndx"),
                                                sym("i64"),
                                                [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("sp"), 6]], 65535]
                                            ],
                                            [sym("sval"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8]],
                                            [sym("stype"), sym("i64"), [sym("and"), sym("sinfo"), 15]]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("!="), sym("shndx"), 0],
                                                [sym("!="), sym("sval"), 0],
                                                [sym("or"), [sym("=="), sym("stype"), 2], [sym("=="), sym("stype"), 0]]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("!="),
                                                    [sym("call"), "rt_acr_vdso_cstr_eq", [sym("+"), sym("strtab"), sym("sname")], sym("target")],
                                                    0
                                                ],
                                                [sym("ret"), [sym("+"), sym("load_bias"), sym("sval")]]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("si"), [sym("+"), sym("si"), 1]]
                                ],
                                [sym("ret"), 0]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit Linux vDSO clock_gettime initialization and fast monotonic nanosecond reader.
# local
def xa_acr_rt_sched_vdso_clock():
    return [
        [
            sym("routine"),
            "rt_acr_vdso_init",
            None,
            sym("->"),
            None,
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
                                18,
                                0,
                                0,
                                1
                            ],
                            0
                        ],
                        [sym("ret")]
                    ],
                    [
                        sym("let"),
                        [[sym("ehdr"), sym("i64"), [sym("call"), "rt_acr_auxv_ehdr"]]],
                        [sym("if"), [sym("=="), sym("ehdr"), 0], [sym("ret")]],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("tname"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("arch-id")], 1],
                                        [sym("val->i64"), [sym("data"), "acr_d_vdso_sym_a64"]],
                                        [sym("val->i64"), [sym("data"), "acr_d_vdso_sym_x64"]]
                                    ]
                                ],
                                [sym("fn"), sym("i64"), [sym("call"), "rt_acr_vdso_lookup", sym("ehdr"), sym("tname")]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("fn"), 0],
                                [
                                    sym("let"),
                                    [[sym("clo"), sym("i64"), [sym("sym-addr"), "acr_vdso_clock_clo"]]],
                                    [sym("@s"), sym("clo"), 0, 8224],
                                    [sym("@s"), sym("clo"), 16, 2],
                                    [sym("@s"), sym("clo"), 24, 0],
                                    [sym("@sr"), sym("clo"), 8, sym("fn")],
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
            None,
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
                            [sym("!="), sym("fn"), 0],
                            [
                                sym("let*"),
                                [
                                    [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                                    [
                                        sym("rc"),
                                        sym("i64"),
                                        [
                                            sym("val->i64"),
                                            [
                                                sym("call-clo"),
                                                [sym("i64->val"), [sym("or"), [sym("sym-addr"), "acr_vdso_clock_clo"], 4]],
                                                [sym("i64->val"), 1],
                                                [sym("i64->val"), sym("ts_i")]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("rc"), 4294967295], 0],
                                    [
                                        sym("ret"),
                                        [sym("+"), [sym("*"), [sym("@l"), sym("ts_i"), 0], 1000000000], [sym("@l"), sym("ts_i"), 8]]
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
            None,
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 1],
            [
                sym("let"),
                [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                [sym("if"), [sym("<"), sym("now"), 0], [sym("ret"), [sym("fix-word"), 0]]],
                [
                    sym("if"),
                    [sym("=="), [sym("sar"), [sym("shl"), sym("now"), 3], 3], sym("now")],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("now"), 3]]]
                ],
                [sym("ret"), [sym("call-rt"), "rt_u64_to_val", sym("now")]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_wall_sec",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [[sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]],
                        [sym("@s"), sym("ts_i"), 0, 0],
                        [sym("@s"), sym("ts_i"), 8, 0],
                        [sym("if"), [sym("<"), [sym("sys"), sym("clock_gettime"), 0, sym("ts_i")], 0], [sym("ret"), -1]],
                        [sym("ret"), [sym("@l"), sym("ts_i"), 0]]
                    ]
                ],
                [
                    sym("android"),
                    [
                        sym("let"),
                        [[sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]],
                        [sym("@s"), sym("ts_i"), 0, 0],
                        [sym("@s"), sym("ts_i"), 8, 0],
                        [sym("if"), [sym("<"), [sym("sys"), sym("clock_gettime"), 0, sym("ts_i")], 0], [sym("ret"), -1]],
                        [sym("ret"), [sym("@l"), sym("ts_i"), 0]]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [sym("fn"), sym("i64"), [sym("@gla"), "acr_vdso_clock_fn"]],
                            [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]
                        ],
                        [sym("@s"), sym("ts_i"), 0, 0],
                        [sym("@s"), sym("ts_i"), 8, 0],
                        [
                            sym("if"),
                            [sym("!="), sym("fn"), 0],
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
                                                [sym("i64->val"), [sym("or"), [sym("sym-addr"), "acr_vdso_clock_clo"], 4]],
                                                [sym("i64->val"), 0],
                                                [sym("i64->val"), sym("ts_i")]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("rc"), 4294967295], 0],
                                    [sym("ret"), [sym("@l"), sym("ts_i"), 0]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), [sym("sys"), sym("clock_gettime"), 0, sym("ts_i")], 0], [sym("ret"), -1]],
                        [sym("ret"), [sym("@l"), sym("ts_i"), 0]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_sys_wall_seconds",
            None,
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 1],
            [
                sym("let"),
                [[sym("sec"), sym("i64"), [sym("call"), "rt_acr_wall_sec"]]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym(">="), sym("sec"), 0],
                        [sym("=="), [sym("sar"), [sym("shl"), sym("sec"), 3], 3], sym("sec")]
                    ],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("sec"), 3]]]
                ],
                [sym("ret"), [sym("fix-word"), -8]]
            ]
        ]
    ]

# Emit the GC-free restore of a stack-detached actor's pid/pair-only parked heap (a copy plus a linear root rebase).
# local
def xa_acr_rt_sched_park_direct():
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
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("p"), sym("i64"), sym("s")]],
                [
                    sym("while"),
                    [sym("u<"), sym("p"), sym("e")],
                    [
                        sym("let"),
                        [[sym("v"), sym("i64"), [sym("@l"), sym("p"), 0]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("u<"), [sym("-"), sym("v"), sym("hb")], sym("hlen")],
                                [sym("u<"), [sym("-"), [sym("and"), sym("v"), 7], 1], 6]
                            ],
                            [sym("@s"), sym("p"), 0, [sym("+"), sym("v"), sym("delta")]]
                        ]
                    ],
                    [sym("set!"), sym("p"), [sym("+"), sym("p"), 8]]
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
                [[sym("p"), sym("i64"), sym("s")], [sym("n"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("u<"), sym("p"), sym("e")],
                    [
                        sym("let"),
                        [[sym("v"), sym("i64"), [sym("@l"), sym("p"), 0]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("u<"), [sym("-"), sym("v"), sym("hb")], sym("hlen")],
                                [sym("u<"), [sym("-"), [sym("and"), sym("v"), 7], 1], 6]
                            ],
                            [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                        ]
                    ],
                    [sym("set!"), sym("p"), [sym("+"), sym("p"), 8]]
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
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("while"),
                [sym("u<"), sym("q"), sym("e")],
                [
                    sym("if"),
                    [sym("=="), [sym("@l"), sym("q"), 0], 6152],
                    [
                        sym("let"),
                        [
                            [sym("a"), sym("i64"), [sym("@l"), sym("q"), 8]],
                            [sym("d"), sym("i64"), [sym("@l"), sym("q"), 16]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("u<"), [sym("-"), sym("a"), sym("hb")], sym("hlen")],
                                [sym("u<"), [sym("-"), [sym("and"), sym("a"), 7], 1], 6]
                            ],
                            [sym("@s"), sym("q"), 8, [sym("+"), sym("a"), sym("delta")]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("u<"), [sym("-"), sym("d"), sym("hb")], sym("hlen")],
                                [sym("u<"), [sym("-"), [sym("and"), sym("d"), 7], 1], 6]
                            ],
                            [sym("@s"), sym("q"), 16, [sym("+"), sym("d"), sym("delta")]]
                        ],
                        [sym("set!"), sym("q"), [sym("+"), sym("q"), 24]]
                    ],
                    [sym("set!"), sym("q"), [sym("+"), sym("q"), 16]]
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
                    [sym("hlen"), sym("i64"), [sym("@l"), sym("blk"), 16]],
                    [sym("hb"), sym("i64"), [sym("+"), sym("blk"), 64]],
                    [sym("pairs"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<="), sym("hlen"), 0],
                        [sym(">"), sym("hlen"), 1024],
                        [sym("!="), [sym("and"), sym("hlen"), 7], 0]
                    ],
                    [sym("ret"), 0]
                ],
                [
                    sym("let"),
                    [[sym("p"), sym("i64"), sym("hb")]],
                    [
                        sym("while"),
                        [sym("u<"), sym("p"), [sym("+"), sym("hb"), sym("hlen")]],
                        [
                            sym("let"),
                            [[sym("h"), sym("i64"), [sym("@l"), sym("p"), 0]]],
                            [
                                sym("if"),
                                [sym("=="), sym("h"), 4168],
                                [sym("set!"), sym("p"), [sym("+"), sym("p"), 16]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("h"), 6152],
                                    [sym("progn"), [sym("set!"), sym("p"), [sym("+"), sym("p"), 24]], [sym("set!"), sym("pairs"), 1]],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("@gl"), "acr_wake_stats"], 1],
                                            [sym("call-void"), "rt_acr_wake_stat_fb"]
                                        ],
                                        [sym("ret"), 0]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("if"), [sym("!="), sym("p"), [sym("+"), sym("hb"), sym("hlen")]], [sym("ret"), 0]]
                ],
                [
                    sym("let"),
                    [[sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("tc")]]],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 40], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 64], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 72], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 96], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 104], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 112], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 128], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 200], 0],
                            [sym("=="), [sym("load"), sym("i64"), sym("tp"), 272], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 280], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 320], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 400], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 480], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 65496], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 69648], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 69720], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 70056], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 73696], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 73704], 0]
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("memcpy"), [sym("i64->ptr"), sym("ns")], [sym("i64->ptr"), sym("hb")], sym("hlen")],
                [
                    sym("let*"),
                    [
                        [sym("delta"), sym("i64"), [sym("-"), sym("ns"), sym("hb")]],
                        [sym("x64"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 0], 1, 0]],
                        [sym("rs"), sym("i64"), [sym("+"), sym("srsp"), [sym("if"), [sym("!="), sym("x64"), 0], 0, 16]]],
                        [
                            sym("fp"),
                            sym("i64"),
                            [sym("@l"), [sym("+"), sym("srsp"), [sym("if"), [sym("!="), sym("x64"), 0], 40, 0]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("@gl"), "acr_wake_stats"], 1],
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
                        [sym("+"), sym("rs"), [sym("if"), [sym("!="), sym("x64"), 0], 16, 32]],
                        sym("hb"),
                        sym("hlen"),
                        sym("delta")
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("x64"), 0],
                        [
                            sym("call-void"),
                            "rt_acr_rebase_range",
                            [sym("+"), sym("srsp"), 32],
                            [sym("+"), sym("srsp"), 40],
                            sym("hb"),
                            sym("hlen"),
                            sym("delta")
                        ]
                    ],
                    [
                        sym("while"),
                        [sym("and"), [sym("!="), sym("fp"), 0], [sym("=="), [sym("and"), sym("fp"), 7], 0]],
                        [
                            sym("let"),
                            [[sym("n"), sym("i64"), [sym("@l"), [sym("-"), sym("fp"), 8], 0]]],
                            [
                                sym("if"),
                                [sym("and"), [sym(">"), sym("n"), 0], [sym("<"), sym("n"), 65536]],
                                [
                                    sym("call-void"),
                                    "rt_acr_rebase_range",
                                    [sym("-"), sym("fp"), [sym("shl"), [sym("+"), sym("n"), 1], 3]],
                                    [sym("-"), sym("fp"), 8],
                                    sym("hb"),
                                    sym("hlen"),
                                    sym("delta")
                                ]
                            ]
                        ],
                        [sym("set!"), sym("fp"), [sym("@l"), sym("fp"), 0]]
                    ],
                    [
                        sym("call-void"),
                        "rt_acr_rebase_range",
                        [sym("+"), sym("tc"), 232],
                        [sym("+"), sym("tc"), 264],
                        sym("hb"),
                        sym("hlen"),
                        sym("delta")
                    ],
                    [
                        sym("call-void"),
                        "rt_acr_rebase_range",
                        [sym("+"), sym("tc"), 65480],
                        [sym("+"), sym("tc"), 65488],
                        sym("hb"),
                        sym("hlen"),
                        sym("delta")
                    ],
                    [
                        sym("call-void"),
                        "rt_acr_rebase_range",
                        [sym("+"), sym("tc"), 69744],
                        [sym("+"), sym("tc"), 69800],
                        sym("hb"),
                        sym("hlen"),
                        sym("delta")
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("pairs"), 0],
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
                    [sym("memset"), [sym("i64->ptr"), sym("hb")], [sym("trunc"), sym("i8"), 0], sym("hlen")],
                    [sym("ret"), 1]
                ]
            ]
        ]
    ]

# Emit the locked spill of native main's fan-in lane into its queue and main's own lane batch.
# local
def xa_acr_rt_sched_mlane_drain():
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
                    [sym("tl"), sym("i64"), [sym("@l"), sym("act"), 80]],
                    [
                        sym("wi"),
                        sym("i64"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("tl"), 0],
                                [sym("!="), [sym("and"), [sym("@l"), sym("tl"), 16], [sym("shl"), 1, 59]], 0]
                            ],
                            [sym("@l"), sym("tl"), 32],
                            256
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("wi"), 256],
                    [
                        sym("progn"),
                        [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("tl")], sym("wi"), 8, 40, sym("w")],
                        [sym("@s"), sym("tl"), 32, [sym("+"), sym("wi"), 1]],
                        [sym("ret"), 1]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("msg"), sym("i64"), [sym("call"), "rt_acr_msg_alloc"]]],
                    [sym("if"), [sym("=="), sym("msg"), 0], [sym("ret"), 0]],
                    [sym("@s"), sym("msg"), 0, 0],
                    [sym("@s"), sym("msg"), 16, [sym("shl"), 1, 59]],
                    [sym("@s"), sym("msg"), 24, 0],
                    [sym("@s"), sym("msg"), 32, 1],
                    [sym("@s"), sym("msg"), 40, sym("w")],
                    [
                        sym("if"),
                        [sym("=="), sym("tl"), 0],
                        [sym("@s"), sym("act"), 72, sym("msg")],
                        [sym("@s"), sym("tl"), 0, sym("msg")]
                    ],
                    [sym("@s"), sym("act"), 80, sym("msg")],
                    [sym("ret"), 1]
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
                [[sym("p"), sym("i64"), sym("first")], [sym("last"), sym("i64"), 0], [sym("k"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("!="), sym("p"), 0],
                    [
                        sym("if"),
                        [sym("=="), [sym("call"), "rt_acr_mbox_append_imm_locked", sym("act"), [sym("@l"), sym("p"), 8]], 0],
                        [sym("break")]
                    ],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]],
                    [sym("set!"), sym("last"), sym("p")],
                    [sym("set!"), sym("p"), [sym("@l"), sym("p"), 0]]
                ],
                [sym("@s"), sym("act"), 168, [sym("+"), [sym("@l"), sym("act"), 168], sym("k")]],
                [
                    sym("if"),
                    [sym("!="), sym("last"), 0],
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
                [[sym("prev"), sym("i64"), 0], [sym("p"), sym("i64"), [sym("and"), sym("c"), 281474976710655]]],
                [
                    sym("while"),
                    [sym("!="), sym("p"), 0],
                    [
                        sym("let"),
                        [[sym("nx"), sym("i64"), [sym("@l"), sym("p"), 0]]],
                        [sym("@s"), sym("p"), 0, sym("prev")],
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
                    [sym("mlen0"), sym("i64"), [sym("@l"), sym("act"), 168]],
                    [
                        sym("r"),
                        sym("i64"),
                        [sym("call"), "rt_acr_mlane_append_chain", sym("act"), [sym("@l"), sym("ovp"), 0]]
                    ]
                ],
                [sym("@sr"), sym("ovp"), 0, sym("r")],
                [
                    sym("if"),
                    [sym("=="), sym("r"), 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("c"),
                                sym("i64"),
                                [sym("xchg"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_mlane_head"]], 0, 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("c"), 0],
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
                                [sym("@sr"), sym("ovp"), 0, sym("r2")]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), sym("mlen0"), 0],
                        [
                            sym("or"),
                            [sym("!="), [sym("@l"), sym("act"), 168], 0],
                            [sym("!="), [sym("@la"), sym("ovp"), 0], 0]
                        ]
                    ],
                    [
                        sym("progn"),
                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("act")], 152, 1],
                        [
                            sym("if"),
                            [sym("!="), [sym("@la"), sym("act"), 120], 0],
                            [sym("sys-void"), sym("futex"), [sym("+"), sym("act"), 152], 129, 1, 0, 0, 0]
                        ]
                    ]
                ],
                [sym("ret"), [sym("if"), [sym("!="), [sym("@l"), sym("ovp"), 0], 0], -2, 0]]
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
                    [sym("f"), sym("i64"), [sym("@l"), sym("ovp"), 0]],
                    [sym("cnt"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("f"), 0],
                    [
                        sym("let"),
                        [[sym("hp"), sym("i64"), [sym("sym-addr"), "acr_mlane_head"]]],
                        [sym("if"), [sym("=="), [sym("@la"), sym("hp"), 0], 0], [sym("ret"), 0]],
                        [
                            sym("let"),
                            [[sym("c"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0, 0]]],
                            [sym("set!"), sym("cnt"), [sym("shr"), sym("c"), 48]],
                            [sym("set!"), sym("f"), [sym("call"), "rt_acr_mlane_reverse", sym("c")]]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("p"), sym("i64"), sym("f")]],
                        [sym("@unspin"), sym("ovp")],
                        [
                            sym("while"),
                            [sym("!="), sym("p"), 0],
                            [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1]],
                            [sym("set!"), sym("p"), [sym("@l"), sym("p"), 0]]
                        ]
                    ]
                ],
                [sym("@sr"), sym("act"), 224, sym("cnt")],
                [sym("@gs"), "acr_mlane_pfirst", sym("f")],
                [sym("@gs"), "acr_mlane_pcur", sym("f")],
                [sym("ret"), 1]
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
                    [sym("c"), sym("i64"), [sym("@l"), sym("cp"), 0]]
                ],
                [sym("if"), [sym("=="), sym("c"), 0], [sym("ret"), 0, 0]],
                [
                    sym("let"),
                    [
                        [sym("w"), sym("i64"), [sym("@l"), sym("c"), 8]],
                        [sym("nx"), sym("i64"), [sym("@l"), sym("c"), 0]]
                    ],
                    [sym("@s"), sym("cp"), 0, sym("nx")],
                    [
                        sym("if"),
                        [sym("=="), sym("nx"), 0],
                        [
                            sym("let"),
                            [[sym("fp"), sym("i64"), [sym("sym-addr"), "acr_mlane_pfirst"]]],
                            [sym("@sr"), sym("act"), 224, 0],
                            [sym("call-void"), "rt_acr_mlane_free_chain", [sym("@l"), sym("fp"), 0], sym("c")],
                            [sym("@s"), sym("fp"), 0, 0]
                        ],
                        [sym("@sr"), sym("act"), 224, [sym("-"), [sym("@l"), sym("act"), 224], 1]]
                    ],
                    [sym("ret"), sym("w"), 1]
                ]
            ]
        ]
    ]

# Emit the template-delta codec of stack-detached parked images: actors parked at one code point share almost every
# TC and stack word, so a block keeps only the words that differ from a per-worker template of the same shape.
# local
def xa_acr_rt_sched_dimg():
    return [*xa_acr_links_stpl_alloc(), [sym("routine"), "rt_acr_stpl_fill", [[True, sym("i64")], [sym("p"), sym("i64")], [sym("n"), sym("i64")], [sym("bit0"), sym("i64")], [sym("otop"), sym("i64")], [sym("act"), sym("i64")]], sym("->"), None, [sym("attrs"), sym("noguard")], [sym("let"), [[sym("i"), sym("i64"), 0]], [sym("while"), [sym("<"), sym("i"), sym("n")], [sym("let*"), [[sym("idx"), sym("i64"), [sym("+"), sym("bit0"), sym("i")]], [sym("wo"), sym("i64"), [sym("+"), True, [sym("shl"), [sym("shr"), sym("idx"), 6], 3]]], [sym("bit"), sym("i64"), [sym("shl"), 1, [sym("and"), sym("idx"), 63]]], [sym("v"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("p")], sym("i"), 8, 0]], [sym("dt"), sym("i64"), [sym("-"), sym("v"), sym("otop")]]], [sym("if"), [sym("u<"), [sym("+"), sym("dt"), 1048576], 2097152], [sym("progn"), [sym("@s"), sym("wo"), 32, [sym("or"), [sym("@l"), sym("wo"), 32], sym("bit")]], [sym("storex"), sym("i64"), [sym("i64->ptr"), True], sym("idx"), 8, 176, sym("dt")]], [sym("if"), [sym("u<"), [sym("-"), sym("v"), sym("act")], 256], [sym("progn"), [sym("@s"), sym("wo"), 80, [sym("or"), [sym("@l"), sym("wo"), 80], sym("bit")]], [sym("storex"), sym("i64"), [sym("i64->ptr"), True], sym("idx"), 8, 176, [sym("-"), sym("v"), sym("act")]]], [sym("progn"), [sym("if"), [sym("!="), sym("v"), 0], [sym("@s"), sym("wo"), 128, [sym("or"), [sym("@l"), sym("wo"), 128], sym("bit")]]], [sym("storex"), sym("i64"), [sym("i64->ptr"), True], sym("idx"), 8, 176, sym("v")]]]]], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]]]], [sym("routine"), "rt_acr_stpl_new", [[sym("tc"), sym("i64")], [sym("srsp"), sym("i64")], [sym("used"), sym("i64")], [sym("otop"), sym("i64")], [sym("act"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("let*"), [[sym("nw"), sym("i64"), [sym("+"), 110, [sym("shr"), sym("used"), 3]]], [True, sym("i64"), [sym("call"), "rt_acr_stpl_alloc", [sym("+"), 176, [sym("shl"), sym("nw"), 3]]]]], [sym("if"), [sym("=="), True, 0], [sym("ret"), 0]], [sym("@s"), True, 0, sym("used")], [sym("@s"), True, 8, sym("nw")], [sym("call-void"), "rt_acr_stpl_fill", True, [sym("+"), sym("tc"), 122880], 14, 0, sym("otop"), sym("act")], [sym("call-void"), "rt_acr_stpl_fill", True, [sym("+"), sym("tc"), 8], 63, 14, sym("otop"), sym("act")], [sym("call-void"), "rt_acr_stpl_fill", True, [sym("+"), sym("tc"), 63392], 4, 77, sym("otop"), sym("act")], [sym("call-void"), "rt_acr_stpl_fill", True, [sym("+"), sym("tc"), 65472], 8, 81, sym("otop"), sym("act")], [sym("call-void"), "rt_acr_stpl_fill", True, [sym("+"), sym("tc"), 69632], 21, 89, sym("otop"), sym("act")], [sym("call-void"), "rt_acr_stpl_fill", True, sym("srsp"), [sym("shr"), sym("used"), 3], 110, sym("otop"), sym("act")], [sym("ret"), True]]]]

# Emit the per-worker template choice of a detaching image and the shared block-class hints.
# local
def xa_acr_rt_sched_dimg_store():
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
            [sym("@s"), sym("blk"), 8, 0],
            [
                sym("let*"),
                [
                    [sym("nw"), sym("i64"), [sym("+"), 110, [sym("shr"), sym("used"), 3]]],
                    [sym("nbw"), sym("i64"), [sym("shr"), [sym("+"), sym("nw"), 63], 6]],
                    [sym("bm"), sym("i64"), [sym("+"), sym("blk"), sym("off")]],
                    [sym("mw"), sym("i64"), [sym("@l"), [sym("+"), [sym("tc-load"), sym("base")], 122896], 0]],
                    [
                        sym("slots"),
                        sym("i64"),
                        [sym("if"), [sym("!="), sym("mw"), 0], [sym("+"), [sym("@l"), sym("mw"), 48], 127616], 0]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("slots"), 0],
                        [sym(">"), sym("nw"), 384],
                        [sym("u>"), [sym("+"), sym("bm"), [sym("shl"), sym("nbw"), 3]], sym("lim")]
                    ],
                    [sym("ret"), 0]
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
                                1
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("q"), 0],
                            [sym("=="), [sym("shr"), [sym("@l"), sym("blk"), 56], 40], 0]
                        ],
                        [
                            sym("call-void"),
                            "rt_acr_dimg_learn",
                            [sym("and"), [sym("@l"), sym("blk"), 56], 1099511627775],
                            [sym("shr"), [sym("+"), [sym("-"), sym("q"), sym("blk")], 31], 6]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("q"), 0],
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
                                [sym("!="), sym("nt"), 0],
                                [
                                    sym("let"),
                                    [[sym("k"), sym("i64"), [sym("call"), "rt_acr_dimg_free_slot", sym("slots")]]],
                                    [sym("@s"), [sym("+"), sym("slots"), [sym("shl"), sym("k"), 3]], 0, sym("nt")],
                                    [sym("@s"), [sym("+"), sym("slots"), [sym("shl"), sym("k"), 3]], 112, 0],
                                    [sym("@s"), sym("slots"), 72, sym("k")],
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
                                        0
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("q"), 0],
                        [
                            sym("progn"),
                            [
                                sym("@s"),
                                sym("blk"),
                                8,
                                [sym("@l"), [sym("+"), sym("slots"), [sym("shl"), [sym("@l"), sym("slots"), 72], 3]], 0]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("@gl"), "acr_wake_stats"], 1],
                                [sym("call-void"), "rt_acr_wake_stat_k", 4]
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
                    [sym("mru"), sym("i64"), [sym("and"), [sym("@l"), sym("slots"), 72], 7]],
                    [sym("q0"), sym("i64"), [sym("+"), sym("bm"), [sym("shl"), sym("nbw"), 3]]],
                    [sym("s"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("s"), 8],
                    [
                        sym("let*"),
                        [
                            [sym("k"), sym("i64"), [sym("and"), [sym("+"), sym("mru"), sym("s")], 7]],
                            [sym("sp"), sym("i64"), [sym("+"), sym("slots"), [sym("shl"), sym("k"), 3]]],
                            [True, sym("i64"), [sym("@l"), sym("sp"), 0]]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("!="), True, 0], [sym("=="), [sym("@l"), True, 0], sym("used")]],
                            [
                                sym("let*"),
                                [
                                    [sym("base"), sym("i64"), [sym("@l"), sym("sp"), 112]],
                                    [sym("nw8"), sym("i64"), [sym("shr"), [sym("+"), 110, [sym("shr"), sym("used"), 3]], 3]],
                                    [
                                        sym("allow"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("and"), [sym("!="), sym("base"), 0], [sym(">"), [sym("+"), sym("base"), 15], sym("nw8")]],
                                            [sym("+"), sym("base"), 15],
                                            [sym("shl"), sym("nw8"), [sym("if"), [sym("=="), sym("base"), 0], 1, 0]]
                                        ]
                                    ],
                                    [sym("cap"), sym("i64"), [sym("+"), sym("q0"), [sym("shl"), sym("allow"), 3]]],
                                    [
                                        sym("q"),
                                        sym("i64"),
                                        [
                                            sym("call"),
                                            "rt_acr_dimg_try",
                                            True,
                                            sym("tc"),
                                            sym("srsp"),
                                            sym("used"),
                                            sym("bm"),
                                            sym("nbw"),
                                            [
                                                sym("if"),
                                                [sym("or"), [sym("=="), sym("strict"), 0], [sym("u<"), sym("lim"), sym("cap")]],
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
                                    [sym("!="), sym("q"), 0],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [sym("=="), sym("base"), 0],
                                            [sym("@s"), sym("sp"), 112, [sym("+"), 1, [sym("shr"), [sym("-"), sym("q"), sym("q0")], 3]]]
                                        ],
                                        [sym("@s"), sym("slots"), 72, sym("k")],
                                        [sym("ret"), sym("q")]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("s"), [sym("+"), sym("s"), 1]]
                ],
                [sym("ret"), 0]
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
                            [sym("shl"), [sym("shr"), [sym("*"), sym("key"), -7046029254386353131], 58], 3]
                        ]
                    ],
                    [sym("e"), sym("i64"), [sym("@la"), sym("ep"), 0]],
                    [sym("hc"), sym("i64"), [sym("-"), [sym("and"), sym("e"), 255], 1]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("shr"), sym("e"), 8], sym("key")],
                        [sym(">="), sym("hc"), 0],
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
            None,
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
                            [sym("shl"), [sym("shr"), [sym("*"), sym("key"), -7046029254386353131], 58], 3]
                        ]
                    ],
                    [sym("e"), sym("i64"), [sym("@la"), sym("ep"), 0]],
                    [sym("old"), sym("i64"), [sym("-"), [sym("and"), sym("e"), 255], 1]],
                    [
                        sym("nc"),
                        sym("i64"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), [sym("shr"), sym("e"), 8], sym("key")],
                                [sym(">="), sym("cls"), 0],
                                [sym(">"), sym("old"), sym("cls")]
                            ],
                            sym("old"),
                            sym("cls")
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("e"), [sym("or"), [sym("shl"), sym("key"), 8], [sym("+"), sym("nc"), 1]]],
                    [sym("@sr"), sym("ep"), 0, [sym("or"), [sym("shl"), sym("key"), 8], [sym("+"), sym("nc"), 1]]]
                ]
            ]
        ]
    ]

# Emit template slot replacement and the restore and word lookup of a delta-coded parked image.
# local
def xa_acr_rt_sched_dimg_restore():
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
                [[sym("s"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("s"), 8],
                    [
                        sym("if"),
                        [sym("=="), [sym("@l"), [sym("+"), sym("slots"), [sym("shl"), sym("s"), 3]], 0], 0],
                        [sym("ret"), sym("s")]
                    ],
                    [sym("set!"), sym("s"), [sym("+"), sym("s"), 1]]
                ],
                [
                    sym("let"),
                    [[sym("c"), sym("i64"), [sym("@l"), sym("slots"), 64]]],
                    [sym("@s"), sym("slots"), 64, [sym("+"), sym("c"), 1]],
                    [sym("ret"), [sym("and"), sym("c"), 7]]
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
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [True, sym("i64"), [sym("@l"), sym("blk"), 8]],
                    [sym("used"), sym("i64"), [sym("@l"), sym("blk"), 32]],
                    [sym("otop"), sym("i64"), [sym("@l"), sym("blk"), 40]],
                    [sym("bm"), sym("i64"), [sym("+"), sym("blk"), [sym("@l"), sym("blk"), 48]]],
                    [
                        sym("nbw"),
                        sym("i64"),
                        [sym("shr"), [sym("+"), [sym("+"), 110, [sym("shr"), sym("used"), 3]], 63], 6]
                    ],
                    [sym("ctx"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 40]]]
                ],
                [sym("@s"), sym("ctx"), 0, sym("bm")],
                [sym("@s"), sym("ctx"), 8, 0],
                [sym("@s"), sym("ctx"), 16, True],
                [sym("@s"), sym("ctx"), 24, sym("otop")],
                [sym("@s"), sym("ctx"), 32, sym("act")],
                [
                    sym("let*"),
                    [
                        [
                            sym("q0"),
                            sym("i64"),
                            [
                                sym("call"),
                                "rt_acr_dimg_unpack",
                                [sym("+"), sym("tc"), 122880],
                                14,
                                0,
                                [sym("+"), sym("bm"), [sym("shl"), sym("nbw"), 3]],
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
                                [sym("+"), sym("tc"), 8],
                                63,
                                14,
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
                                [sym("+"), sym("tc"), 63392],
                                4,
                                77,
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
                                [sym("+"), sym("tc"), 65472],
                                8,
                                81,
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
                                [sym("+"), sym("tc"), 69632],
                                21,
                                89,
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
                        [sym("shr"), sym("used"), 3],
                        110,
                        sym("q4"),
                        sym("ctx"),
                        0
                    ],
                    [sym("@s"), sym("tc"), 0, sym("tc")],
                    [
                        sym("if"),
                        [sym("!="), [sym("@gl"), "acr_wake_stats"], 1],
                        [sym("call-void"), "rt_acr_wake_stat_k", 5]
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
                    [True, sym("i64"), [sym("@l"), sym("blk"), 8]],
                    [sym("bm"), sym("i64"), [sym("+"), sym("blk"), [sym("@l"), sym("blk"), 48]]]
                ],
                [
                    sym("if"),
                    [sym("=="), True, 0],
                    [sym("ret"), [sym("call"), "rt_acr_snap_word", sym("bm"), sym("idx")]]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("q"),
                            sym("i64"),
                            [sym("+"), sym("bm"), [sym("shl"), [sym("shr"), [sym("+"), [sym("@l"), True, 8], 63], 6], 3]]
                        ],
                        [sym("i"), sym("i64"), 0]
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
                                    [sym("@l"), [sym("+"), sym("bm"), [sym("shl"), [sym("shr"), sym("i"), 6], 3]], 0],
                                    [sym("shl"), 1, [sym("and"), sym("i"), 63]]
                                ],
                                0
                            ],
                            [sym("set!"), sym("q"), [sym("+"), sym("q"), 8]]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("wo"), sym("i64"), [sym("shl"), [sym("shr"), sym("idx"), 6], 3]],
                            [sym("bit"), sym("i64"), [sym("shl"), 1, [sym("and"), sym("idx"), 63]]],
                            [sym("tv"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), True], sym("idx"), 8, 176]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), [sym("@l"), [sym("+"), sym("bm"), sym("wo")], 0], sym("bit")], 0],
                            [sym("ret"), [sym("@l"), sym("q"), 0]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), [sym("@l"), [sym("+"), True, sym("wo")], 32], sym("bit")], 0],
                            [sym("ret"), [sym("+"), sym("tv"), [sym("@l"), sym("blk"), 40]]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), [sym("@l"), [sym("+"), True, sym("wo")], 80], sym("bit")], 0],
                            [sym("ret"), [sym("+"), sym("tv"), sym("act")]]
                        ],
                        [sym("ret"), sym("tv")]
                    ]
                ]
            ]
        ]
    ]

# Emit the opt-in ALIEN_ACR_WAKE_STATS wake-restore counters: a one-shot env probe and a counter bump that reports
# each counter's first event on stderr, so tests can prove which restore path ran; all counting runs only when on.
# local
def xa_acr_rt_sched_wake_stats():
    return [
        [
            sym("routine"),
            "rt_acr_wake_stats_probe",
            None,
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
                            1,
                            [
                                sym("call"),
                                "rt_acr_parse_env_u64",
                                [sym("val->i64"), [sym("data"), "acr_d_env_wake_stats"]],
                                21,
                                0,
                                0,
                                1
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
            None,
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
                            [sym("+"), 8, [sym("shl"), sym("k"), 3]],
                            1
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("old"), 0],
                    [
                        sym("sys-void"),
                        sym("write"),
                        2,
                        [sym("+"), [sym("val->i64"), [sym("data"), "acr_d_wake_stat_names"]], [sym("*"), sym("k"), 26]],
                        26
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_wake_stat_k",
            [[sym("k"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("st"), sym("i64"), [sym("@gl"), "acr_wake_stats"]]],
                [
                    sym("if"),
                    [sym("=="), sym("st"), 0],
                    [sym("set!"), sym("st"), [sym("call"), "rt_acr_wake_stats_probe"]]
                ],
                [sym("if"), [sym("=="), sym("st"), 2], [sym("call-void"), "rt_acr_wake_stat", sym("k")]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_wake_stat_fb",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("st"), sym("i64"), [sym("@gl"), "acr_wake_stats"]]],
                [
                    sym("if"),
                    [sym("=="), sym("st"), 0],
                    [sym("set!"), sym("st"), [sym("call"), "rt_acr_wake_stats_probe"]]
                ],
                [sym("if"), [sym("=="), sym("st"), 2], [sym("call-void"), "rt_acr_wake_stat", 3]]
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
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("st"), sym("i64"), [sym("@gl"), "acr_wake_stats"]]],
                [
                    sym("if"),
                    [sym("=="), sym("st"), 0],
                    [sym("set!"), sym("st"), [sym("call"), "rt_acr_wake_stats_probe"]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("st"), 2],
                    [
                        sym("let*"),
                        [
                            [sym("x64"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 0], 1, 0]],
                            [sym("rs"), sym("i64"), [sym("+"), sym("srsp"), [sym("if"), [sym("!="), sym("x64"), 0], 0, 16]]],
                            [
                                sym("rr"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_acr_count_range",
                                    sym("rs"),
                                    [sym("+"), sym("rs"), [sym("if"), [sym("!="), sym("x64"), 0], 16, 32]],
                                    sym("hb"),
                                    sym("hlen")
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("x64"), 0],
                            [
                                sym("set!"),
                                sym("rr"),
                                [
                                    sym("+"),
                                    sym("rr"),
                                    [
                                        sym("call"),
                                        "rt_acr_count_range",
                                        [sym("+"), sym("srsp"), 32],
                                        [sym("+"), sym("srsp"), 40],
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
                                    [sym("+"), sym("tc"), 232],
                                    [sym("+"), sym("tc"), 264],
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
                                    [sym("+"), sym("tc"), 65480],
                                    [sym("+"), sym("tc"), 65488],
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
                                    [sym("+"), sym("tc"), 69744],
                                    [sym("+"), sym("tc"), 69800],
                                    sym("hb"),
                                    sym("hlen")
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_acr_wake_stat", 0],
                        [sym("if"), [sym("!="), sym("pairs"), 0], [sym("call-void"), "rt_acr_wake_stat", 1]],
                        [sym("if"), [sym("!="), sym("rr"), 0], [sym("call-void"), "rt_acr_wake_stat", 2]]
                    ]
                ]
            ]
        ]
    ]

# Poll local and peer shards before stealing work; closed actor-only images have no shard deadlines.
# local
def xa_acr_rt_sched_worker_poll():
    return [
        sym("impl"),
        [sym("acr-no-reactor"), [sym("progn")]],
        [
            sym("portable"),
            [sym("@s"), sym("pdl_i"), 0, 0],
            [
                sym("let"),
                [[sym("skip_ep"), sym("i64"), [sym("@l"), [sym("+"), sym("tc"), 128080], 0]]],
                [sym("if"), [sym("!="), sym("skip_ep"), 0], [sym("@s"), [sym("+"), sym("tc"), 128080], 0, 0]],
                [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("act"), 0], [sym("=="), sym("sim"), 0], [sym("=="), sym("skip_ep"), 0]],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_acr_reactor_shard_has_waiters", sym("w")], 0],
                            [
                                sym("progn"),
                                [sym("@s"), sym("oa_i"), 0, 0],
                                [sym("call-void"), "rt_acr_reactor_poll_shard", sym("w"), 0, 0, 1, sym("oa_i")],
                                [sym("set!"), sym("act"), [sym("@l"), sym("oa_i"), 0]]
                            ],
                            [
                                sym("progn"),
                                [sym("@s"), sym("oa_i"), 0, 0],
                                [sym("call-void"), "rt_acr_reactor_steal_poll_peers", sym("w"), 1, sym("oa_i"), sym("pdl_i")],
                                [sym("set!"), sym("act"), [sym("@l"), sym("oa_i"), 0]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit the 4x64-bit cache-line-separated sleeping-worker bitset (256 workers max) into static .data.
def xa_acr_rt_data_sleep_ir(acc):
    return xa_asm(
        acc,
        label("acr_sleep_bits"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0)
    )

# Emit the 4x64-bit sleeping-worker bitset update and O(1)/O(4) ctz peer-wake scanner.
# local
def xa_acr_rt_sched_sleep_bits():
    return [
        [
            sym("routine"),
            "rt_acr_sleep_bit",
            [[sym("wid"), sym("i64")], [sym("on"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("u>="), sym("wid"), 256], [sym("ret")]],
            [
                sym("let"),
                [
                    [
                        sym("p"),
                        sym("ptr"),
                        [
                            sym("i64->ptr"),
                            [sym("+"), [sym("sym-addr"), "acr_sleep_bits"], [sym("shl"), [sym("shr"), sym("wid"), 6], 6]]
                        ]
                    ],
                    [sym("bit"), sym("i64"), [sym("shl"), 1, [sym("and"), sym("wid"), 63]]]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let*"),
                        [
                            [sym("old"), sym("i64"), [sym("load-acq"), sym("i64"), sym("p"), 0]],
                            [
                                sym("nxt"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("on"), 0],
                                    [sym("or"), sym("old"), sym("bit")],
                                    [sym("and"), sym("old"), [sym("xor"), sym("bit"), -1]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("nxt"), sym("old")], [sym("ret")]],
                        [
                            sym("let-mv"),
                            [[sym("_s"), sym("i64")], [sym("ok"), sym("b1")]],
                            [sym("cas"), sym("i64"), sym("p"), 0, sym("old"), sym("nxt")],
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
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("nw"), sym("i64"), [sym("@gla"), "acr_nworkers"]]],
                [sym("if"), [sym("<="), sym("nw"), 1], [sym("ret")]],
                [
                    sym("let"),
                    [[sym("warr"), sym("i64"), [sym("@gla"), "acr_workers_ptr"]]],
                    [sym("if"), [sym("=="), sym("warr"), 0], [sym("ret")]],
                    [sym("fence")],
                    [
                        sym("let*"),
                        [
                            [sym("base_id"), sym("i64"), [sym("@l"), sym("skip_w"), 72]],
                            [sym("nwords"), sym("i64"), [sym("+"), [sym("shr"), [sym("-"), sym("nw"), 1], 6], 1]],
                            [sym("bits_base"), sym("i64"), [sym("sym-addr"), "acr_sleep_bits"]],
                            [sym("start_w"), sym("i64"), [sym("shr"), sym("base_id"), 6]],
                            [sym("rot0"), sym("i64"), [sym("and"), [sym("+"), sym("base_id"), 1], 63]],
                            [sym("wi"), sym("i64"), 0]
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
                                        [sym("@la"), [sym("+"), sym("bits_base"), [sym("shl"), sym("widx2"), 6]], 0]
                                    ],
                                    [
                                        sym("m"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("=="), sym("widx2"), sym("start_w")],
                                            [sym("and"), sym("m0"), [sym("xor"), [sym("shl"), 1, [sym("and"), sym("base_id"), 63]], -1]],
                                            sym("m0")
                                        ]
                                    ],
                                    [sym("rot"), sym("i64"), [sym("if"), [sym("=="), sym("widx2"), sym("start_w")], sym("rot0"), 0]],
                                    [
                                        sym("rm"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("=="), sym("rot"), 0],
                                            sym("m"),
                                            [sym("or"), [sym("shr"), sym("m"), sym("rot")], [sym("shl"), sym("m"), [sym("-"), 64, sym("rot")]]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("while"),
                                    [sym("!="), sym("rm"), 0],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("b"), sym("i64"), [sym("and"), [sym("+"), [sym("ctz"), sym("rm")], sym("rot")], 63]],
                                            [sym("pid"), sym("i64"), [sym("+"), [sym("shl"), sym("widx2"), 6], sym("b")]]
                                        ],
                                        [sym("set!"), sym("rm"), [sym("and"), sym("rm"), [sym("-"), sym("rm"), 1]]],
                                        [
                                            sym("if"),
                                            [sym("<"), sym("pid"), sym("nw")],
                                            [
                                                sym("let*"),
                                                [
                                                    [sym("peer"), sym("i64"), [sym("+"), sym("warr"), [sym("*"), sym("pid"), 192]]],
                                                    [sym("wk"), sym("i64"), [sym("call"), "rt_acr_claim_worker_wake_ex", sym("peer")]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("wk"), 0],
                                                    [sym("progn"), [sym("call-void"), "rt_acr_signal_worker", sym("peer"), sym("wk")], [sym("ret")]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("wi"), [sym("+"), sym("wi"), 1]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Return Alien-S v2 routines for message delivery, off-stack reaping, worker scheduling loop,
# lazy scheduler startup, green-actor entry/catch, and preemption slow path.
def xa_acr_rt_sched_routines():
    return xa_acr_rt_core_expand([*xa_acr_rt_sched_sleep_bits(), *xa_acr_rt_sched_init_tc(), *xa_acr_rt_sched_delivery(), *xa_acr_rt_sched_handoff(), *xa_acr_rt_sched_reap(), *xa_acr_rt_sched_slot_oom(), *xa_acr_rt_sched_worker_loop(), *xa_acr_rt_sched_io_and_sim(), *xa_acr_rt_sched_io_wake(), *xa_acr_rt_sched_platform_probes(), *xa_acr_rt_sched_vdso_elf(), *xa_acr_rt_sched_vdso_clock(), *xa_acr_rt_sched_startup(), *xa_acr_rt_sched_actor_catch(), *xa_acr_rt_sched_actor_start(), *xa_acr_rt_sched_actor_exit(), *xa_acr_rt_sched_park_direct(), *xa_acr_rt_sched_dimg(), *xa_acr_links_dimg_pack(), *xa_acr_links_dimg_unpack(), *xa_acr_rt_sched_dimg_store(), *xa_acr_rt_sched_dimg_restore(), *xa_acr_links_mlane(), *xa_acr_rt_sched_mlane_drain(), *xa_acr_rt_sched_wake_stats()])

