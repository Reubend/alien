// [Alien pure view (rust) | 157 fns, 15 structs | 90 effectful]
// effects: spawn=11
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

pub mod acr_raft {
    // export: raftcommand, raftlogentry, raftnodestate, raftcluster, raftrole, make-raftlogentry, make-raftnodestate, raftlogentry-term, raftlogentry-index, raftlogentry-cmd, raftnodestate-id, raftnodestate-term, raftnodestate-role, raftnodestate-voted-for, raftnodestate-log, raftnodestate-last-index, raftnodestate-last-term, raftnodestate-commit-index, raftnodestate-last-applied, raftnodestate-snapshot-index, raftnodestate-snapshot-term, raftnodestate-snapshot-kv, raftnodestate-kv, raftnodestate-next-index, raftnodestate-match-index, raftnodestate-alive, raft-role-of, raft-majority, raft-log-up-to-date, raft-term-at, raft-log-length, raft-log-entries, raft-make-node, raft-request-vote, raft-handle-vote-reply, raft-become-leader, raft-client-append, raft-append-entries, raft-handle-append-reply, raft-advance-commit, raft-install-snapshot, raft-handle-snapshot-reply, raft-compact-log, raft-apply-committed, raft-read-ready, raft-cluster-start, raft-start-persistent, raft-kv-put, raft-kv-get, raft-kv-del, raft-kv-cas, raft-kv-put-on, raft-kv-get-on, raft-kv-del-on, raft-kv-cas-on, raft-add-voter, raft-add-voter-on, raft-remove-voter, raft-remove-voter-on, raft-voters, raft-node-voters, raft-partition, raft-heal, raft-kill-node, raft-restart-node, raft-set-chaos, raft-chaos-stats, raft-leader, raft-await-leader, raft-node-state, raft-snapshot, raft-cluster-stop

    use acr_ref as ref_;

    use acr_raft_store as rs;

    use acr_raft_wire as rw;

    use result::*;

    /// Raft server role (section 5.1); a closed union so role dispatch is exhaustive and typo-proof.
    pub type RaftRole = Symbol /* 'follower | 'candidate | 'leader */;

    /// Fixed-shape command tuple storing tag, key, expected/current value, and replacement value.
    pub type RaftCommand = (Symbol, String, String, String);

    /// A Raft log record carrying its originating term, absolute index, and state-machine command.
    pub struct RaftLogEntry {
        pub term: i64,
        pub index: i64,
        pub cmd: RaftCommand,
    }

    pub fn make_raftlogentry(term: i64, index: i64, cmd: RaftCommand) -> RaftLogEntry {
        RaftLogEntry { term, index, cmd }
    }

    /// Complete persistent and volatile state for one Raft replica. The log is an absolute-index
    /// map holding entries in (snapshot-index, last-index], with the tail term cached for O(1) access.
    pub struct RaftNodeState {
        pub id: i64,
        pub term: i64,
        pub role: RaftRole,
        pub voted_for: Option<i64>,
        pub log: HashMap<i64, RaftLogEntry>,
        pub last_index: i64,
        pub last_term: i64,
        pub commit_index: i64,
        pub last_applied: i64,
        pub snapshot_index: i64,
        pub snapshot_term: i64,
        pub snapshot_kv: HashMap<String, String>,
        pub kv: HashMap<String, String>,
        pub next_index: HashMap<i64, i64>,
        pub match_index: HashMap<i64, i64>,
        pub alive: bool,
    }

    pub fn make_raftnodestate(id: i64, term: i64, role: RaftRole, voted_for: Option<i64>, log: HashMap<i64, RaftLogEntry>, last_index: i64, last_term: i64, commit_index: i64, last_applied: i64, snapshot_index: i64, snapshot_term: i64, snapshot_kv: HashMap<String, String>, kv: HashMap<String, String>, next_index: HashMap<i64, i64>, match_index: HashMap<i64, i64>, alive: bool) -> RaftNodeState {
        RaftNodeState { id, term, role, voted_for, log, last_index, last_term, commit_index, last_applied, snapshot_index, snapshot_term, snapshot_kv, kv, next_index, match_index, alive }
    }

    /// Typed result payload for one correlated request (ResNotReady: a leader whose current-term no-op is uncommitted).
    #[derive(Debug, Clone, PartialEq)]
    pub enum RaftResult {
        ResBool(bool),
        ResVal(Option<String>),
        ResNotLeader(i64),
        ResNotReady,
        ResLeader(i64),
        ResState(Option<RaftNodeState>),
        ResVoters(Vec<i64>),
        ResStats(i64, i64, i64, i64),
    }

    /// Reply messages delivered to client actors; every RaftReply carries its request reference.
    #[derive(Debug, Clone, PartialEq)]
    pub enum RaftReplyControl {
        RaftRefReply(i64),
        RaftReply(i64, RaftResult),
    }

    pub type RaftReplyMsg = AlienVal<(RaftReplyControl, (Symbol /* 'raft-write-ok */, i64))>;

    /// Raft peer-to-peer RPCs and replies; rounds let a leader confirm ReadIndex heartbeat quorums.
    #[derive(Debug, Clone, PartialEq)]
    pub enum RaftRpc {
        RpcVoteReq(i64, i64, i64),
        RpcVoteResp(i64, bool),
        RpcAppendReq(i64, i64, i64, Vec<RaftLogEntry>, i64, i64),
        RpcAppendResp(i64, bool, i64, i64),
        RpcSnapReq(i64, i64, i64, HashMap<String, String>, Vec<i64>, i64),
        RpcSnapResp(i64, bool, i64, i64),
    }

    /// Client commands accepted by a leader replica.
    #[derive(Debug, Clone, PartialEq)]
    pub enum RaftClientReq {
        ClientWrite(RaftCommand),
        ClientRead(String),
    }

    /// Messages accepted by each autonomous replica actor.
    #[derive(Debug, Clone, PartialEq)]
    pub enum RaftNodeControl {
        NodeRpc(i64, RaftRpc),
        NodeClient(Pid<RaftReplyMsg>, i64, RaftClientReq),
        NodeInspect(Pid<RaftReplyMsg>, i64),
        NodeVoters(Pid<RaftReplyMsg>, i64),
        NodeCompact(Pid<RaftReplyMsg>, i64),
        NodeStoreDone(i64, rs::Raftstorereply),
        NodeTick,
        NodeCrash(Pid<RaftReplyMsg>, i64),
        NodeRestart(Pid<RaftReplyMsg>, i64),
        NodeStop,
    }

    /// Both mailbox hops can carry an inline AppendEntries reply unchanged.
    pub type RaftNodeMsg = AlienVal<(RaftNodeControl, rw::Packedappend)>;

    /// The router holds either format during reordering; this wrapper never goes on the wire.
    #[derive(Debug, Clone, PartialEq)]
    pub enum RaftTransport {
        TransportRpc(RaftRpc),
        TransportPacked(rw::Packedappend),
    }

    /// Messages accepted by a replica's private heartbeat ticker actor.
    #[derive(Debug, Clone, PartialEq)]
    pub enum RaftTickMsg {
        TickStop,
    }

    /// Messages accepted by the transport router (peer RPC forwarding, discovery, and test controls).
    #[derive(Debug, Clone, PartialEq)]
    pub enum RaftRouterControl {
        RouterAttach(HashMap<i64, Pid<RaftNodeMsg>>),
        RouterRpc(i64, i64, RaftRpc),
        RouterRole(i64, i64, RaftRole),
        RouterVoters(Vec<i64>),
        RouterNewRef(Pid<RaftReplyMsg>),
        RouterClient(Pid<RaftReplyMsg>, i64, i64, RaftClientReq),
        RouterInspect(Pid<RaftReplyMsg>, i64, i64),
        RouterNodeVoters(Pid<RaftReplyMsg>, i64, i64),
        RouterGetVoters(Pid<RaftReplyMsg>, i64),
        RouterSpawnNode(Pid<RaftReplyMsg>, i64, i64),
        RouterLeader(Pid<RaftReplyMsg>, i64),
        RouterPartition(Pid<RaftReplyMsg>, i64, Vec<i64>, Vec<i64>),
        RouterHeal(Pid<RaftReplyMsg>, i64),
        RouterAlive(Pid<RaftReplyMsg>, i64, i64, bool),
        RouterSnapshot(Pid<RaftReplyMsg>, i64),
        RouterChaos(Pid<RaftReplyMsg>, i64, i64, i64, i64),
        RouterStats(Pid<RaftReplyMsg>, i64),
        RouterStoreDone(i64, bool),
        RouterStop(Pid<RaftReplyMsg>, i64),
    }

    /// Packed replies carry the two routing ids alongside the reply itself.
    pub type RaftRouterMsg = AlienVal<(RaftRouterControl, rw::Packedappend)>;

    /// Opaque handle to a running Raft transport router and its replica actors.
    pub struct RaftCluster {
        pub size: i64,
        pub router: Pid<RaftRouterMsg>,
    }

    pub fn make_raftcluster(size: i64, router: Pid<RaftRouterMsg>) -> RaftCluster {
        RaftCluster { size, router }
    }

    /// A leader-side client write waiting for its log index to commit in the recorded term.
    pub struct RaftPendWrite {
        pub term: i64,
        pub reply_to: Pid<RaftReplyMsg>,
        pub ref_: i64,
    }

    pub fn make_raftpendwrite(term: i64, reply_to: Pid<RaftReplyMsg>, ref_: i64) -> RaftPendWrite {
        RaftPendWrite { term, reply_to, ref_ }
    }

    /// A leader-side ReadIndex read waiting for a heartbeat quorum acknowledging round or later.
    pub struct RaftPendRead {
        pub round: i64,
        pub reply_to: Pid<RaftReplyMsg>,
        pub ref_: i64,
        pub key: String,
    }

    pub fn make_raftpendread(round: i64, reply_to: Pid<RaftReplyMsg>, ref_: i64, key: String) -> RaftPendRead {
        RaftPendRead { round, reply_to, ref_, key }
    }

    /// Actor-private runtime of one replica: Raft state, dynamic voters, storage handle, and pending calls.
    pub struct RaftNodeRt {
        pub st: RaftNodeState,
        pub n: i64,
        pub router: Pid<RaftRouterMsg>,
        pub votes: HashMap<i64, bool>,
        pub leader_hint: i64,
        pub round: i64,
        pub acked: HashMap<i64, i64>,
        pub pend_w: HashMap<i64, RaftPendWrite>,
        pub pend_r: Vec<RaftPendRead>,
        pub down: bool,
        pub idle: i64,
        pub leader_idle: i64,
        pub ticker: Option<Pid<RaftTickMsg>>,
        pub voters: Vec<i64>,
        pub snap_voters: Vec<i64>,
        pub config_index: i64,
        pub store: Option<Pid<rs::Raftstoremsg>>,
        pub store_seq: i64,
    }

    pub fn make_raftnodert(st: RaftNodeState, n: i64, router: Pid<RaftRouterMsg>, votes: HashMap<i64, bool>, leader_hint: i64, round: i64, acked: HashMap<i64, i64>, pend_w: HashMap<i64, RaftPendWrite>, pend_r: Vec<RaftPendRead>, down: bool, idle: i64, leader_idle: i64, ticker: Option<Pid<RaftTickMsg>>, voters: Vec<i64>, snap_voters: Vec<i64>, config_index: i64, store: Option<Pid<rs::Raftstoremsg>>, store_seq: i64) -> RaftNodeRt {
        RaftNodeRt { st, n, router, votes, leader_hint, round, acked, pend_w, pend_r, down, idle, leader_idle, ticker, voters, snap_voters, config_index, store, store_seq }
    }

    /// Transport router state: replica pids, dynamic voters, immutable init-voters, liveness, discovery, storage, chaos.
    pub struct RaftRouterSt {
        pub n: i64,
        pub nodes: HashMap<i64, Pid<RaftNodeMsg>>,
        pub voters: Vec<i64>,
        pub init_voters: Vec<i64>,
        pub store: Option<Pid<rs::Raftstoremsg>>,
        pub groups: HashMap<i64, i64>,
        pub alive: HashMap<i64, bool>,
        pub terms: HashMap<i64, i64>,
        pub roles: HashMap<i64, RaftRole>,
        pub cached_leader: i64,
        pub next_ref: i64,
        pub drop_every: i64,
        pub dup_every: i64,
        pub reorder_every: i64,
        pub counter_offset: i64,
        pub held_from: i64,
        pub held_to: i64,
        pub held: Option<RaftTransport>,
        pub stat_fwd: i64,
        pub stat_drop: i64,
        pub stat_dup: i64,
        pub stat_reord: i64,
    }

    pub fn make_raftrouterst(n: i64, nodes: HashMap<i64, Pid<RaftNodeMsg>>, voters: Vec<i64>, init_voters: Vec<i64>, store: Option<Pid<rs::Raftstoremsg>>, groups: HashMap<i64, i64>, alive: HashMap<i64, bool>, terms: HashMap<i64, i64>, roles: HashMap<i64, RaftRole>, cached_leader: i64, next_ref: i64, drop_every: i64, dup_every: i64, reorder_every: i64, counter_offset: i64, held_from: i64, held_to: i64, held: Option<RaftTransport>, stat_fwd: i64, stat_drop: i64, stat_dup: i64, stat_reord: i64) -> RaftRouterSt {
        RaftRouterSt { n, nodes, voters, init_voters, store, groups, alive, terms, roles, cached_leader, next_ref, drop_every, dup_every, reorder_every, counter_offset, held_from, held_to, held, stat_fwd, stat_drop, stat_dup, stat_reord }
    }

    /// Thread a struct through a sequence of (setter-fn value) updates in left-to-right order.
    // macro
    pub fn set_st(st: Val, updates: Val) -> Val {
        let go = (|self_, acc, us| {
            if us.is_none() {
                acc
            } else {
                self_(self_, vec![head(head(us)), acc, head(tail(head(us)))], tail(us))
            }
        });
        go(go, st, updates)
    }

    /// Emit a correlated router control RPC allocating ref via new-ref and awaiting reply up to 2000 ms.
    // macro
    pub fn rcall(cluster: Val, msg_ctor: Val, args: Val) -> Val {
        vec![
            sym("let"),
            vec![vec![sym("__ref"), vec![sym("new-ref"), cluster]]],
            vec![
                sym("router-call"),
                cluster,
                sym("__ref"),
                cons(msg_ctor, cons(vec![sym("self")], cons(sym("__ref"), args))),
                2000
            ]
        ]
    }

    /// Emit a correlated router RPC and extract one RaftResult variant, returning default on nil or mismatch.
    // macro
    pub fn rcall_as(cluster: Val, msg_ctor: Val, args: Val, default: Val, pat: Val, expr: Val) -> Val {
        vec![
            sym("let"),
            vec![vec![sym("__res"), cons(sym("rcall"), cons(cluster, cons(msg_ctor, args)))]],
            vec![
                sym("if"),
                vec![sym("null"), sym("__res")],
                default,
                vec![sym("match"), sym("__res"), vec![pat, expr], vec![sym("_"), default]]
            ]
        ]
    }

    /// Deterministic staggered election timeout in ticks (6..6+2(n-1) in-memory, 10..10+4(n-1) persistent), rotated by term.
    /// so replicas rarely split votes.
    // local
    fn election_ticks(st: RaftNodeState, n: i64, has_store: bool) -> i64 {
        let slots = (if (n > 0) { n } else { 1 });
        let r0 = al_mod((raftnodestate_id(st) & 1152921504606846975), slots);
        let r1 = al_mod((raftnodestate_term(st) & 1152921504606846975), slots);
        al_wrap((rw::min_election_ticks_for(has_store) + al_wrap((rw::election_stagger_for(has_store) * al_mod(al_wrap((r0 + al_wrap((3 * r1)))), slots)))))
    }

    /// Return true when votes form a strict majority of total replicas without 61-bit multiply overflow.
    pub fn raft_majority(votes: i64, total: i64) -> bool {
        ((total > 0) && (votes > al_wrap(al_div(total, 2))))
    }

    /// Compare candidate and voter log tails using Raft's term-first ordering.
    pub fn raft_log_up_to_date(candidate_term: i64, candidate_index: i64, voter_term: i64, voter_index: i64) -> bool {
        (
            (candidate_term > voter_term) ||
            ((candidate_term == voter_term) && (candidate_index >= voter_index))
        )
    }

    /// Return the term at an absolute index honoring the snapshot boundary, or -1 when absent.
    pub fn raft_term_at(st: RaftNodeState, index: i64) -> i64 {
        let snap = raftnodestate_snapshot_index(st);
        if (index < snap) {
            -1
        } else if (index == snap) {
            raftnodestate_snapshot_term(st)
        } else if (index > raftnodestate_last_index(st)) {
            -1
        } else if (index == raftnodestate_last_index(st)) {
            raftnodestate_last_term(st)
        } else {
            let entry = al_map_get_or(raftnodestate_log(st), index, None);
            if entry.is_none() {
                -1
            } else {
                raftlogentry_term(entry)
            }
        }
    }

    /// Count entries retained after the snapshot boundary.
    pub fn raft_log_length(st: RaftNodeState) -> i64 {
        al_wrap((raftnodestate_last_index(st) - raftnodestate_snapshot_index(st)))
    }

    /// Collect retained entries with indices in [from, to] into a chronological list (wrap-safe).
    // local
    fn log_range(m: HashMap<i64, RaftLogEntry>, from: i64, to: i64, acc: Vec<RaftLogEntry>) -> Vec<RaftLogEntry> {
        if (to < from) {
            acc
        } else {
            let e = al_map_get_or(m, to, None);
            let acc1 = (if e.is_none() { acc } else { cons(e, acc) });
            if (to == from) {
                acc1
            } else {
                log_range(m, from, al_wrap((to - 1)), acc1)
            }
        }
    }

    /// Return every retained entry of a replica as a chronological list (tests and inspection).
    pub fn raft_log_entries(st: RaftNodeState) -> Vec<RaftLogEntry> {
        let snap = raftnodestate_snapshot_index(st);
        let last = raftnodestate_last_index(st);
        if (last <= snap) {
            None
        } else {
            log_range(raftnodestate_log(st), al_wrap((snap + 1)), last, None)
        }
    }

    /// Copy retained entries in [from, to] into a fresh indexed map (wrap-safe at 2^60 - 1).
    // local
    fn log_copy_range(src: HashMap<i64, RaftLogEntry>, from: i64, to: i64, acc: HashMap<i64, RaftLogEntry>) -> HashMap<i64, RaftLogEntry> {
        if (from > to) {
            acc
        } else {
            let acc1 = (if src.contains_key(from) { map_put(acc, from, src.get(from)) } else { acc });
            if (from == to) {
                acc1
            } else {
                log_copy_range(src, al_wrap((from + 1)), to, acc1)
            }
        }
    }

    /// Remove every entry with index in [from, to] from the indexed log (wrap-safe at 2^60 - 1).
    // local
    fn log_drop_range(m: HashMap<i64, RaftLogEntry>, from: i64, to: i64) -> HashMap<i64, RaftLogEntry> {
        if (from > to) {
            m
        } else {
            let m1 = (if m.contains_key(from) { map_del(m, from) } else { m });
            if (from == to) {
                m1
            } else {
                log_drop_range(m1, al_wrap((from + 1)), to)
            }
        }
    }

    /// Change the indexed log and its cached tail together, allocating just one state record.
    // local
    fn st_with_log_tail(st: RaftNodeState, log: HashMap<i64, RaftLogEntry>, idx: i64, term: i64) -> RaftNodeState {
        make_raftnodestate(
            raftnodestate_id(st),
            raftnodestate_term(st),
            raftnodestate_role(st),
            raftnodestate_voted_for(st),
            log,
            idx,
            term,
            raftnodestate_commit_index(st),
            raftnodestate_last_applied(st),
            raftnodestate_snapshot_index(st),
            raftnodestate_snapshot_term(st),
            raftnodestate_snapshot_kv(st),
            raftnodestate_kv(st),
            raftnodestate_next_index(st),
            raftnodestate_match_index(st),
            raftnodestate_alive(st)
        )
    }

    /// Append one entry at last-index + 1 in O(log n), updating the cached tail index and term.
    // local
    fn st_append(st: RaftNodeState, e: RaftLogEntry) -> RaftNodeState {
        let idx = raftlogentry_index(e);
        st_with_log_tail(st, map_put(raftnodestate_log(st), idx, e), idx, raftlogentry_term(e))
    }

    /// Drop every entry after keep-index (conflict truncation), recomputing the cached tail.
    // local
    fn st_truncate_after(st: RaftNodeState, keep_index: i64) -> RaftNodeState {
        st_with_log_tail(st, log_drop_range(raftnodestate_log(st), al_wrap((keep_index + 1)), raftnodestate_last_index(st)), keep_index, raft_term_at(st, keep_index))
    }

    /// Insert chronological entries into an indexed log map.
    // local
    fn log_index_list(entries: Vec<RaftLogEntry>, acc: HashMap<i64, RaftLogEntry>) -> HashMap<i64, RaftLogEntry> {
        if entries.is_none() {
            acc
        } else {
            log_index_list(tail(entries), map_put(acc, raftlogentry_index(head(entries)), head(entries)))
        }
    }

    /// Return the last entry of a chronological list, or nil when empty.
    // local
    fn list_last_entry(entries: Vec<RaftLogEntry>) -> Option<RaftLogEntry> {
        if entries.is_none() {
            None
        } else if tail(entries).is_none() {
            head(entries)
        } else {
            list_last_entry(tail(entries))
        }
    }

    /// Narrow a caller-supplied role symbol for the typed API, aborting on unknown roles.
    pub fn raft_role_of(role: Symbol) -> RaftRole {
        let __xar_case_k = role;
        if __xar_case_k == sym("follower") {
            sym("follower")
        } else if __xar_case_k == sym("candidate") {
            sym("candidate")
        } else if __xar_case_k == sym("leader") {
            sym("leader")
        } else {
            panic!("{}", concat("raft: unknown role: ", role.to_string()));
        }
    }

    /// Build a replica from a chronological entry list and validate the caller's role symbol.
    pub fn raft_make_node(id: i64, term: i64, role0: Symbol, voted_for: Option<i64>, entries: Vec<RaftLogEntry>, commit_index: i64, snap_idx: i64, snap_term: i64) -> RaftNodeState {
        let role = raft_role_of(role0);
        let last = list_last_entry(entries);
        let last_index = (if last.is_none() { snap_idx } else { raftlogentry_index(last) });
        let last_term = (if last.is_none() { snap_term } else { raftlogentry_term(last) });
        make_raftnodestate(
            id,
            term,
            role,
            voted_for,
            log_index_list(entries, Map::new()),
            last_index,
            last_term,
            commit_index,
            snap_idx,
            snap_idx,
            snap_term,
            Map::new(),
            Map::new(),
            Map::new(),
            Map::new(),
            true
        )
    }

    /// Update term, step down to follower, and clear voted-for when rpc-term exceeds current term.
    // local
    fn step_down_if_higher(st: RaftNodeState, rpc_term: i64) -> RaftNodeState {
        if (rpc_term > raftnodestate_term(st)) {
            set_st(st, raftnodestate_with_term(rpc_term), raftnodestate_with_role(sym("follower")), raftnodestate_with_voted_for(None))
        } else {
            st
        }
    }

    /// Transition a replica to follower in its current term without clearing voted-for.
    // local
    fn become_follower(st: RaftNodeState) -> RaftNodeState {
        if al_eq(raftnodestate_role(st), sym("follower")) {
            st
        } else {
            raftnodestate_with_role(st, sym("follower"))
        }
    }

    /// Apply one replicated key/value command atomically, returning updated map and CAS status.
    // local
    fn apply_command_res(kv: HashMap<String, String>, cmd: RaftCommand) -> (HashMap<String, String>, bool) {
        let tag = al_at(cmd, 0);
        let key = al_at(cmd, 1);
        if al_eq(tag, sym("put")) {
            cons(map_put(kv, key, al_at(cmd, 2)), true)
        } else if al_eq(tag, sym("del")) {
            cons((if kv.contains_key(key) { map_del(kv, key) } else { kv }), true)
        } else if al_eq(tag, sym("cas")) {
            if (kv.contains_key(key) && (kv.get(key) == al_at(cmd, 2))) {
                cons(map_put(kv, key, al_at(cmd, 3)), true)
            } else {
                cons(kv, None)
            }
        } else {
            cons(kv, true)
        }
    }

    /// Advance the application cursor and its KV image in one state allocation.
    // local
    fn st_with_applied(st: RaftNodeState, idx: i64, kv: HashMap<String, String>) -> RaftNodeState {
        make_raftnodestate(
            raftnodestate_id(st),
            raftnodestate_term(st),
            raftnodestate_role(st),
            raftnodestate_voted_for(st),
            raftnodestate_log(st),
            raftnodestate_last_index(st),
            raftnodestate_last_term(st),
            raftnodestate_commit_index(st),
            idx,
            raftnodestate_snapshot_index(st),
            raftnodestate_snapshot_term(st),
            raftnodestate_snapshot_kv(st),
            kv,
            raftnodestate_next_index(st),
            raftnodestate_match_index(st),
            raftnodestate_alive(st)
        )
    }

    /// Apply entries in (last-applied, commit-index] one at a time, collecting (index . result) pairs if needed.
    // local
    fn apply_collect(st: RaftNodeState, collect: bool, results: Vec<(i64, bool)>) -> (RaftNodeState, Vec<(i64, bool)>) {
        let idx = al_wrap((raftnodestate_last_applied(st) + 1));
        let e = (if (idx <= raftnodestate_commit_index(st)) { raftnodestate_log(st).get(idx) } else { None });
        if e.is_none() {
            cons(st, results)
        } else {
            let res = apply_command_res(raftnodestate_kv(st), raftlogentry_cmd(e));
            apply_collect(st_with_applied(st, idx, head(res)), collect, (if al_truthy(&(collect)) { cons(cons(idx, tail(res)), results) } else { results }))
        }
    }

    /// Advance last-applied up to commit-index, applying newly committed entries to kv.
    pub fn raft_apply_committed(st: RaftNodeState) -> RaftNodeState {
        head(apply_collect(st, None, None))
    }

    /// Evaluate RequestVote without effects, enforcing term, single-vote, bounds, and log freshness rules.
    pub fn raft_request_vote(st: RaftNodeState, candidate: i64, term: i64, last_term: i64, last_index: i64) -> (RaftNodeState, bool) {
        if ((term < raftnodestate_term(st)) ||
            (term < 0) ||
            (term >= 1152921504606846974) ||
            (candidate < 0) ||
            (last_term < 0) ||
            (last_term > term) ||
            (last_index < 0) ||
            (last_index >= 1152921504606846974)) {
            cons(st, None)
        } else {
            let st1 = step_down_if_higher(st, term);
            let vf = raftnodestate_voted_for(st1);
            let vote_ok = (vf.is_none() || (vf == candidate));
            let log_ok = raft_log_up_to_date(last_term, last_index, raftnodestate_last_term(st1), raftnodestate_last_index(st1));
            let grant = (if al_truthy(&(vote_ok)) { log_ok } else { None });
            if al_truthy(&(grant)) {
                let voted = raftnodestate_with_voted_for(st1, candidate);
                cons((if (candidate == raftnodestate_id(st1)) { voted } else { become_follower(voted) }), true)
            } else {
                cons(st1, None)
            }
        }
    }

    /// Process RequestVoteReply: ignore out-of-range terms, step down on higher term, else count vote.
    pub fn raft_handle_vote_reply(st: RaftNodeState, reply_term: i64, granted: bool) -> (RaftNodeState, bool) {
        if (reply_term >= 1152921504606846974) {
            cons(st, None)
        } else if (reply_term > raftnodestate_term(st)) {
            cons(step_down_if_higher(st, reply_term), None)
        } else {
            cons(
                st,
                if al_truthy(&(granted)) {
                    (al_eq(raftnodestate_role(st), sym("candidate")) && (reply_term == raftnodestate_term(st)))
                } else {
                    None
                }
            )
        }
    }

    /// Append a client command at last-index + 1 in the leader's current term (O(log n), wrap-safe).
    pub fn raft_client_append(st: RaftNodeState, cmd: RaftCommand) -> RaftNodeState {
        if (raftnodestate_last_index(st) >= 1152921504606846973) {
            st
        } else {
            let idx = al_wrap((raftnodestate_last_index(st) + 1));
            let id = raftnodestate_id(st);
            let st1 = st_append(st, make_raftlogentry(raftnodestate_term(st), idx, cmd));
            raftnodestate_with_match_index(
                raftnodestate_with_next_index(st1, map_put(raftnodestate_next_index(st1), id, al_wrap((idx + 1)))),
                map_put(raftnodestate_match_index(st1), id, idx)
            )
        }
    }

    /// Promote a candidate: reset peer progress and append the current-term no-op entry so the
    /// new leader commits an entry of its own term (Raft section 8; required by ReadIndex).
    pub fn raft_become_leader(st: RaftNodeState, n: i64) -> RaftNodeState {
        become_leader_voters(st, rs::voters_init(n))
    }

    /// Single-pass contiguity check + conflict-only merge + entry count; returns (cons merged last-new)
    /// or nil if entries are non-contiguous, carry non-monotonic or invalid terms, or conflict with committed/snapshot state.
    // local
    fn merge_contiguous(st: RaftNodeState, entries: Vec<RaftLogEntry>, expected_index: i64, rpc_term: i64, prev_term: i64) -> Option<(RaftNodeState, i64)> {
        if entries.is_none() {
            cons(st, al_wrap((expected_index - 1)))
        } else {
            let e = head(entries);
            let i = raftlogentry_index(e);
            let et = raftlogentry_term(e);
            if ((!(i == expected_index)) || (et < 0) || (expected_index >= 1152921504606846974)) {
                None
            } else {
                let snap = raftnodestate_snapshot_index(st);
                let last = raftnodestate_last_index(st);
                let next_exp = al_wrap((expected_index + 1));
                if (i < snap) {
                    merge_contiguous(st, tail(entries), next_exp, rpc_term, prev_term)
                } else if ((et > rpc_term) || (et < prev_term)) {
                    None
                } else if (i == snap) {
                    if (et == raftnodestate_snapshot_term(st)) {
                        merge_contiguous(st, tail(entries), next_exp, rpc_term, et)
                    } else {
                        None
                    }
                } else if (i > al_wrap((last + 1))) {
                    None
                } else if (i == al_wrap((last + 1))) {
                    merge_contiguous(st_append(st, e), tail(entries), next_exp, rpc_term, et)
                } else if (raft_term_at(st, i) == et) {
                    merge_contiguous(st, tail(entries), next_exp, rpc_term, et)
                } else if (i <= raftnodestate_commit_index(st)) {
                    None
                } else {
                    merge_contiguous(st_append(st_truncate_after(st, al_wrap((i - 1))), e), tail(entries), next_exp, rpc_term, et)
                }
            }
        }
    }

    /// Evaluate AppendEntries: term monotonicity, prev-index/prev-term match, conflict-only
    /// truncation, and a monotonic commit-index bounded by the last new entry, then apply.
    pub fn raft_append_entries(st: RaftNodeState, term: i64, prev_index: i64, prev_term: i64, entries: Vec<RaftLogEntry>, leader_commit: i64) -> (RaftNodeState, bool) {
        if ((term < raftnodestate_term(st)) || (term >= 1152921504606846974)) {
            cons(st, None)
        } else {
            let st1 = become_follower(step_down_if_higher(st, term));
            if ((prev_index < 0) ||
                (prev_index >= 1152921504606846974) ||
                (prev_term < 0) ||
                (prev_term > term) ||
                (prev_index > raftnodestate_last_index(st1))) {
                cons(st1, None)
            } else if ((prev_index >= raftnodestate_snapshot_index(st1)) &&
                (!(raft_term_at(st1, prev_index) == prev_term))) {
                cons(st1, None)
            } else {
                let res = merge_contiguous(st1, entries, al_wrap((prev_index + 1)), term, prev_term);
                if res.is_none() {
                    cons(st1, None)
                } else {
                    let merged = head(res);
                    let last_new = tail(res);
                    let old_commit = raftnodestate_commit_index(merged);
                    let cand = (if (leader_commit < last_new) { leader_commit } else { last_new });
                    let new_commit = (if (cand > old_commit) { cand } else { old_commit });
                    let st2 = if (new_commit > old_commit) {
                        raftnodestate_with_commit_index(merged, new_commit)
                    } else {
                        merged
                    };
                    cons(
                        (if (new_commit > raftnodestate_last_applied(st2)) { raft_apply_committed(st2) } else { st2 }),
                        true
                    )
                }
            }
        }
    }

    /// Advance leader commit-index strictly under Raft's Figure 8 rule and apply committed entries.
    pub fn raft_advance_commit(st: RaftNodeState, n: i64) -> RaftNodeState {
        raft_apply_committed(advance_commit_voters(st, rs::voters_init(n), raftnodestate_last_index(st)))
    }

    /// Handle AppendEntriesReply on a leader and apply any newly committed entries.
    pub fn raft_handle_append_reply(st: RaftNodeState, peer: i64, reply_term: i64, success: bool, match_idx: i64, cluster_size: i64) -> RaftNodeState {
        raft_apply_committed(append_reply_voters(st, peer, reply_term, success, match_idx, rs::voters_init(cluster_size)))
    }

    /// Evaluate InstallSnapshot: enforce term monotonicity and bounds, ignore stale snapshots, and
    /// retain the log suffix only when the snapshot's last entry matches the local log.
    pub fn raft_install_snapshot(st: RaftNodeState, term: i64, last_included_index: i64, last_included_term: i64, snap_kv: HashMap<String, String>) -> (RaftNodeState, bool) {
        if ((term < raftnodestate_term(st)) ||
            (term >= 1152921504606846974) ||
            (last_included_index <= 0) ||
            (last_included_index >= 1152921504606846974) ||
            (last_included_term < 0) ||
            (last_included_term > term)) {
            cons(st, None)
        } else {
            let st1 = become_follower(step_down_if_higher(st, term));
            if ((last_included_index <= raftnodestate_commit_index(st1)) ||
                (last_included_index <= raftnodestate_snapshot_index(st1))) {
                cons(st1, true)
            } else {
                let same_entry = (raft_term_at(st1, last_included_index) == last_included_term);
                let new_log = if al_truthy(&(same_entry)) {
                    if (last_included_index == raftnodestate_last_index(st1)) {
                        Map::new()
                    } else {
                        log_drop_range(raftnodestate_log(st1), al_wrap((raftnodestate_snapshot_index(st1) + 1)), last_included_index)
                    }
                } else {
                    Map::new()
                };
                let last_index = (if al_truthy(&(same_entry)) { raftnodestate_last_index(st1) } else { last_included_index });
                let last_term = (if al_truthy(&(same_entry)) { raftnodestate_last_term(st1) } else { last_included_term });
                cons(
                    make_raftnodestate(
                        raftnodestate_id(st1),
                        raftnodestate_term(st1),
                        sym("follower"),
                        raftnodestate_voted_for(st1),
                        new_log,
                        last_index,
                        last_term,
                        last_included_index,
                        last_included_index,
                        last_included_index,
                        last_included_term,
                        snap_kv,
                        snap_kv,
                        raftnodestate_next_index(st1),
                        raftnodestate_match_index(st1),
                        raftnodestate_alive(st1)
                    ),
                    true
                )
            }
        }
    }

    /// Handle InstallSnapshotReply on a leader, ignoring failed installs, and apply commits.
    pub fn raft_handle_snapshot_reply(st: RaftNodeState, peer: i64, reply_term: i64, success: bool, snap_index: i64, cluster_size: i64) -> RaftNodeState {
        raft_apply_committed(snapshot_reply_voters(st, peer, reply_term, success, snap_index, rs::voters_init(cluster_size)))
    }

    /// Compact applied entries up to last-applied into a snapshot, preserving the unapplied suffix.
    /// O(1) when all retained entries are compacted, or O(min(prefix, suffix)) otherwise.
    pub fn raft_compact_log(st: RaftNodeState) -> RaftNodeState {
        let st1 = if (raftnodestate_commit_index(st) > raftnodestate_last_applied(st)) {
            raft_apply_committed(st)
        } else {
            st
        };
        let idx = raftnodestate_last_applied(st1);
        let snap = raftnodestate_snapshot_index(st1);
        let tm = raft_term_at(st1, idx);
        if ((idx <= snap) || (tm < 0)) {
            st1
        } else {
            let last = raftnodestate_last_index(st1);
            let new_log = (if (idx == last) { Map::new() } else { (if (al_wrap((last - idx)) < al_wrap((idx - snap))) { log_copy_range(raftnodestate_log(st1), al_wrap((idx + 1)), last, Map::new()) } else { log_drop_range(raftnodestate_log(st1), al_wrap((snap + 1)), idx) }) });
            raftnodestate_with_snapshot_kv(
                raftnodestate_with_snapshot_term(
                    raftnodestate_with_snapshot_index(raftnodestate_with_log(st1, new_log), idx),
                    tm
                ),
                raftnodestate_kv(st1)
            )
        }
    }

    /// ReadIndex gate (Raft section 6.4): a leader may serve reads only after committing an entry
    /// from its current term, so its commit-index covers every previously committed write.
    pub fn raft_read_ready(st: RaftNodeState) -> bool {
        (
            al_eq(raftnodestate_role(st), sym("leader")) &&
            (raft_term_at(st, raftnodestate_commit_index(st)) == raftnodestate_term(st))
        )
    }

    /// True when command cmd is a Raft §6 membership configuration entry.
    // local
    fn config_cmd_p(cmd: RaftCommand) -> bool {
        let tag = al_at(cmd, 0);
        (al_eq(tag, sym("cfg-add")) || al_eq(tag, sym("cfg-rem")))
    }

    /// Apply one config entry to voter list vs.
    // local
    fn apply_cfg_cmd(vs: Vec<i64>, cmd: RaftCommand) -> Vec<i64> {
        let tag = al_at(cmd, 0);
        let nid = rs::parse_node_id(al_at(cmd, 1));
        if (nid < 0) {
            vs
        } else if al_eq(tag, sym("cfg-add")) {
            rs::voters_add(vs, nid)
        } else if al_eq(tag, sym("cfg-rem")) {
            rs::voters_rem(vs, nid)
        } else {
            vs
        }
    }

    /// Replay configuration changes in chronological order, retaining the latest config index.
    // local
    fn replay_config(es: Vec<RaftLogEntry>, vs: Vec<i64>, cidx: i64) -> (Vec<i64>, i64) {
        if es.is_none() {
            cons(vs, cidx)
        } else {
            let e = head(es);
            let cmd = raftlogentry_cmd(e);
            if al_truthy(&(config_cmd_p(cmd))) {
                replay_config(tail(es), apply_cfg_cmd(vs, cmd), raftlogentry_index(e))
            } else {
                replay_config(tail(es), vs, cidx)
            }
        }
    }

    /// Recompute active voters and latest config index from snapshot voters and retained log.
    // local
    fn recompute_config(snap_voters: Vec<i64>, st: RaftNodeState) -> (Vec<i64>, i64) {
        replay_config(raft_log_entries(st), snap_voters, 0)
    }

    /// Convert RaftLogEntry list into WalEntry list for disk persistence.
    // local
    fn entries_to_wal(es: Vec<RaftLogEntry>, acc: Vec<rs::Walentry>) -> Vec<rs::Walentry> {
        if es.is_none() {
            reverse(acc)
        } else {
            let e = head(es);
            let c = raftlogentry_cmd(e);
            entries_to_wal(tail(es), cons(
                rs::make_walentry(
                    raftlogentry_term(e),
                    raftlogentry_index(e),
                    al_at(c, 0),
                    al_at(c, 1),
                    al_at(c, 2),
                    al_at(c, 3)
                ),
                acc
            ))
        }
    }

    /// Convert recovered WalEntry list into RaftLogEntry list.
    // local
    fn wal_to_entries(es: Vec<rs::Walentry>, acc: Vec<RaftLogEntry>) -> Vec<RaftLogEntry> {
        if es.is_none() {
            reverse(acc)
        } else {
            let e = head(es);
            wal_to_entries(tail(es), cons(
                make_raftlogentry(
                    rs::walentry_term(e),
                    rs::walentry_index(e),
                    vec![rs::walentry_tag(e), rs::walentry_key(e), rs::walentry_v1(e), rs::walentry_v2(e)]
                ),
                acc
            ))
        }
    }

    /// One-shot proxy awaiting one RaftStoreReply and delivering it to a replica actor mailbox.
    // local
    // !caps: !actors
    fn store_await_forward(back: Pid<RaftNodeMsg>, tok: i64) -> Symbol {
        let rep = {
            let __xar_msg = recv_timeout(10000); // recv-match
            match __xar_msg {
                None => {
                    rs::storeack(None, "store timeout")
                }
                Some(__xar_m) => {
                    match __xar_m {
                        r => {
                            r
                        }
                    }
                }
            }
        };
        send(back, acr_raft::RaftNodeControl::NodeStoreDone(tok, rep));
        sym("done")
    }

    /// One-shot proxy for StoreInitNode.
    // local
    // !caps: !actors
    fn proxy_init(store: Pid<rs::Raftstoremsg>, nid: i64, vs: Vec<i64>, back: Pid<RaftNodeMsg>, tok: i64) -> Symbol {
        send(store, rs::storeinitnode(nid, vs, self_()));
        store_await_forward(back, tok)
    }

    /// One-shot proxy for StoreSaveMeta.
    // local
    // !caps: !actors
    fn proxy_meta(store: Pid<rs::Raftstoremsg>, nid: i64, term: i64, vf: Option<i64>, vs: Vec<i64>, base_vs: Vec<i64>, back: Pid<RaftNodeMsg>, tok: i64) -> Symbol {
        send(store, rs::storesavemeta(nid, term, vf, vs, base_vs, self_()));
        store_await_forward(back, tok)
    }

    /// One-shot proxy for StoreAppend.
    // local
    // !caps: !actors
    fn proxy_append(store: Pid<rs::Raftstoremsg>, nid: i64, es: Vec<rs::Walentry>, back: Pid<RaftNodeMsg>, tok: i64) -> Symbol {
        send(store, rs::storeappend(nid, es, self_()));
        store_await_forward(back, tok)
    }

    /// One-shot proxy for StoreTruncate.
    // local
    // !caps: !actors
    fn proxy_trunc(store: Pid<rs::Raftstoremsg>, nid: i64, keep: i64, back: Pid<RaftNodeMsg>, tok: i64) -> Symbol {
        send(store, rs::storetruncate(nid, keep, self_()));
        store_await_forward(back, tok)
    }

    /// One-shot proxy for StoreSaveSnap.
    // local
    // !caps: !actors
    fn proxy_snap(store: Pid<rs::Raftstoremsg>, nid: i64, term: i64, vf: Option<i64>, vs: Vec<i64>, sidx: i64, sterm: i64, svs: Vec<i64>, skv: HashMap<String, String>, rem: Vec<rs::Walentry>, back: Pid<RaftNodeMsg>, tok: i64) -> Symbol {
        send(store, rs::storesavesnap(nid, term, vf, vs, sidx, sterm, svs, skv, rem, self_()));
        store_await_forward(back, tok)
    }

    /// One-shot proxy for StoreCloseNode.
    // local
    // !caps: !actors
    fn proxy_close(store: Pid<rs::Raftstoremsg>, nid: i64, back: Pid<RaftNodeMsg>, tok: i64) -> Symbol {
        send(store, rs::storeclosenode(nid, self_()));
        store_await_forward(back, tok)
    }

    /// One-shot proxy for StoreShutdown used by the router on cluster stop.
    // local
    // !caps: !actors
    fn proxy_shutdown(store: Pid<rs::Raftstoremsg>, back: Pid<RaftRouterMsg>, tok: i64) -> Symbol {
        send(store, rs::storeshutdown(self_()));
        let ok = {
            let __xar_msg = recv_timeout(5000); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    if false {
                        b
                    } else {
                        None
                    }
                }
            }
        };
        send(back, acr_raft::RaftRouterControl::RouterStoreDone(tok, ok));
        sym("done")
    }

    /// Discard stale NodeTick messages queued while a replica was blocked on synchronous disk I/O
    /// so a slow fsync cannot trigger an immediate burst of election ticks right after returning.
    // local
    // !caps: !actors
    fn drain_stale_ticks(rem: i64) -> bool {
        if (rem <= 0) {
            true
        } else {
            let __xar_msg = recv_timeout(0); // recv-match
            match __xar_msg {
                None => {
                    true
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_raft::RaftNodeControl::NodeTick => {
                            drain_stale_ticks(al_wrap((rem - 1)))
                        }
                    }
                }
            }
        }
    }

    /// Selectively await the NodeStoreDone reply matching tok without disturbing other mailbox messages.
    // local
    // !caps: !actors
    fn await_node_store(tok: i64) -> rs::Raftstorereply {
        let rep = {
            let __xar_msg = recv_timeout(10000); // recv-match
            match __xar_msg {
                None => {
                    rs::storeack(None, "store reply timeout")
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_raft::RaftNodeControl::NodeStoreDone(t0, rep) if (t0 == tok) => {
                            rep
                        }
                        _ => None
                    }
                }
            }
        };
        drain_stale_ticks(256);
        rep
    }

    /// Extract boolean acknowledgement from a RaftStoreReply (nil on failure or timeout).
    // local
    fn store_ack_ok(rep: rs::Raftstorereply) -> bool {
        let __xar_m = rep;
        if false {
            ok
        } else {
            None
        }
    }

    /// Persist hard state (term, voted-for, voters, immutable base-voters) synchronously; returns (cons rt ok).
    // local
    // !caps: !actors
    fn persist_meta(rt: RaftNodeRt) -> (RaftNodeRt, bool) {
        let store = raftnodert_store(rt);
        if store.is_none() {
            cons(rt, true)
        } else {
            let st = raftnodert_st(rt);
            let tok = al_wrap((raftnodert_store_seq(rt) + 1));
            spawn(
                proxy_meta,
                vec![
                    store,
                    raftnodestate_id(st),
                    raftnodestate_term(st),
                    raftnodestate_voted_for(st),
                    raftnodert_voters(rt),
                    raftnodert_snap_voters(rt),
                    self_(),
                    tok
                ]
            );
            cons(raftnodert_with_store_seq(rt, tok), store_ack_ok(await_node_store(tok)))
        }
    }

    /// Persist appended log entries synchronously; returns (cons rt ok).
    // local
    // !caps: !actors
    fn persist_append(rt: RaftNodeRt, es: Vec<RaftLogEntry>) -> (RaftNodeRt, bool) {
        let store = raftnodert_store(rt);
        if (store.is_none() || es.is_none()) {
            cons(rt, true)
        } else {
            let tok = al_wrap((raftnodert_store_seq(rt) + 1));
            spawn(
                proxy_append,
                vec![store, raftnodestate_id(raftnodert_st(rt)), entries_to_wal(es, None), self_(), tok]
            );
            cons(raftnodert_with_store_seq(rt, tok), store_ack_ok(await_node_store(tok)))
        }
    }

    /// Persist a conflict truncation record synchronously; returns (cons rt ok).
    // local
    // !caps: !actors
    fn persist_truncate(rt: RaftNodeRt, keep_idx: i64) -> (RaftNodeRt, bool) {
        let store = raftnodert_store(rt);
        if store.is_none() {
            cons(rt, true)
        } else {
            let tok = al_wrap((raftnodert_store_seq(rt) + 1));
            spawn(proxy_trunc, vec![store, raftnodestate_id(raftnodert_st(rt)), keep_idx, self_(), tok]);
            cons(raftnodert_with_store_seq(rt, tok), store_ack_ok(await_node_store(tok)))
        }
    }

    /// Persist snapshot + compacted WAL atomically; returns (cons rt ok).
    // local
    // !caps: !actors
    fn persist_snap(rt: RaftNodeRt) -> (RaftNodeRt, bool) {
        let store = raftnodert_store(rt);
        if store.is_none() {
            cons(rt, true)
        } else {
            let st = raftnodert_st(rt);
            let tok = al_wrap((raftnodert_store_seq(rt) + 1));
            let rem = entries_to_wal(raft_log_entries(st), None);
            spawn(
                proxy_snap,
                vec![
                    store,
                    raftnodestate_id(st),
                    raftnodestate_term(st),
                    raftnodestate_voted_for(st),
                    raftnodert_voters(rt),
                    raftnodestate_snapshot_index(st),
                    raftnodestate_snapshot_term(st),
                    raftnodert_snap_voters(rt),
                    raftnodestate_snapshot_kv(st),
                    rem,
                    self_(),
                    tok
                ]
            );
            cons(raftnodert_with_store_seq(rt, tok), store_ack_ok(await_node_store(tok)))
        }
    }

    /// Close a replica's WAL descriptor cleanly on crash simulation.
    // local
    // !caps: !actors
    fn persist_close(rt: RaftNodeRt) -> RaftNodeRt {
        let store = raftnodert_store(rt);
        if store.is_none() {
            rt
        } else {
            let tok = al_wrap((raftnodert_store_seq(rt) + 1));
            spawn(proxy_close, vec![store, raftnodestate_id(raftnodert_st(rt)), self_(), tok]);
            await_node_store(tok);
            raftnodert_with_store_seq(rt, tok)
        }
    }

    /// Recover a persistent replica's state from disk via StoreInitNode; uses immutable snap-voters as fallback base.
    // local
    // !caps: !actors
    fn persist_recover(rt: RaftNodeRt) -> (RaftNodeRt, bool) {
        let store = raftnodert_store(rt);
        if store.is_none() {
            cons(rt, true)
        } else {
            let st0 = raftnodert_st(rt);
            let nid = raftnodestate_id(st0);
            let tok = al_wrap((raftnodert_store_seq(rt) + 1));
            let rt0 = raftnodert_with_store_seq(rt, tok);
            spawn(proxy_init, vec![store, nid, raftnodert_snap_voters(rt0), self_(), tok]);
            let __xar_m = await_node_store(tok);
            if false {
                let entries = wal_to_entries(rs::raftrecovered_entries(rec), None);
                let sidx = rs::raftrecovered_snap_index(rec);
                let sterm = rs::raftrecovered_snap_term(rec);
                let skv = rs::raftrecovered_snap_kv(rec);
                let svs = rs::raftrecovered_snap_voters(rec);
                let last = list_last_entry(entries);
                let lidx = (if last.is_none() { sidx } else { raftlogentry_index(last) });
                let lterm = (if last.is_none() { sterm } else { raftlogentry_term(last) });
                let st1 = make_raftnodestate(
                    nid,
                    rs::raftrecovered_term(rec),
                    sym("follower"),
                    rs::raftrecovered_voted_for(rec),
                    log_index_list(entries, Map::new()),
                    lidx,
                    lterm,
                    sidx,
                    sidx,
                    sidx,
                    sterm,
                    skv,
                    skv,
                    Map::new(),
                    Map::new(),
                    true
                );
                let cfg = recompute_config(svs, st1);
                let vs = (if head(cfg).is_none() { rs::raftrecovered_voters(rec) } else { head(cfg) });
                let rt1 = set_st(rt0, raftnodert_with_st(st1), raftnodert_with_voters(vs), raftnodert_with_snap_voters(svs), raftnodert_with_config_index(tail(cfg)), raftnodert_with_n(vs.len()));
                cons(rt1, true)
            } else {
                cons(rt0, None)
            }
        }
    }

    /// Count voters in vs whose match-index is at least idx (leader counts itself only if in vs).
    // local
    fn count_replicated_voters(vs: Vec<i64>, idx: i64, leader_id: i64, leader_last: i64, match_map: HashMap<i64, i64>, acc: i64) -> i64 {
        if vs.is_none() {
            acc
        } else {
            let id = head(vs);
            let mi = (if (id == leader_id) { leader_last } else { al_map_get_or(match_map, id, 0) });
            count_replicated_voters(tail(vs), idx, leader_id, leader_last, match_map, (if (mi >= idx) { al_wrap((acc + 1)) } else { acc }))
        }
    }

    /// Scan current-term entries downward from start-idx for the highest majority-replicated index over vs.
    // local
    fn find_figure8_commit_voters(st: RaftNodeState, vs: Vec<i64>, cur_term: i64, cur_commit: i64, idx: i64) -> i64 {
        if (idx <= cur_commit) {
            cur_commit
        } else if (!(raft_term_at(st, idx) == cur_term)) {
            cur_commit
        } else if al_truthy(&(raft_majority(count_replicated_voters(vs, idx, raftnodestate_id(st), raftnodestate_last_index(st), raftnodestate_match_index(st), 0), vs.len()))) {
            idx
        } else {
            find_figure8_commit_voters(st, vs, cur_term, cur_commit, al_wrap((idx - 1)))
        }
    }

    /// Raise a leader's commit-index under Figure 8 using dynamic voter set vs.
    // local
    fn advance_commit_voters(st: RaftNodeState, vs: Vec<i64>, start_idx: i64) -> RaftNodeState {
        let cur_commit = raftnodestate_commit_index(st);
        if ((!(al_eq(raftnodestate_role(st), sym("leader")))) || (start_idx <= cur_commit)) {
            st
        } else {
            let best = find_figure8_commit_voters(st, vs, raftnodestate_term(st), cur_commit, start_idx);
            if (best > cur_commit) {
                raftnodestate_with_commit_index(st, best)
            } else {
                st
            }
        }
    }

    /// Initialize leader next-index and match-index maps for every voter in vs.
    // local
    fn init_leader_maps_voters(vs: Vec<i64>, next_val: i64, ni: HashMap<i64, i64>, mi: HashMap<i64, i64>) -> (HashMap<i64, i64>, HashMap<i64, i64>) {
        if vs.is_none() {
            cons(ni, mi)
        } else {
            init_leader_maps_voters(tail(vs), next_val, map_put(ni, head(vs), next_val), map_put(mi, head(vs), 0))
        }
    }

    /// Promote candidate to leader over dynamic voter set vs and append current-term no-op.
    // local
    fn become_leader_voters(st: RaftNodeState, vs: Vec<i64>) -> RaftNodeState {
        let maps = init_leader_maps_voters(vs, al_wrap((raftnodestate_last_index(st) + 1)), Map::new(), Map::new());
        let st1 = raftnodestate_with_match_index(
            raftnodestate_with_next_index(raftnodestate_with_role(st, sym("leader")), head(maps)),
            tail(maps)
        );
        raft_client_append(st1, vec![sym("noop"), "", "", ""])
    }

    /// AppendEntriesReply core using dynamic voter set vs.
    // local
    fn append_reply_voters(st: RaftNodeState, peer: i64, reply_term: i64, success: bool, match_idx: i64, vs: Vec<i64>) -> RaftNodeState {
        if (reply_term >= 1152921504606846974) {
            st
        } else if (reply_term > raftnodestate_term(st)) {
            step_down_if_higher(st, reply_term)
        } else if ((!(al_eq(raftnodestate_role(st), sym("leader")))) || (reply_term < raftnodestate_term(st))) {
            st
        } else if al_truthy(&(success)) {
            let old_match = al_map_get_or(raftnodestate_match_index(st), peer, 0);
            let new_match = (if (match_idx > old_match) { match_idx } else { old_match });
            let capped = if (new_match > raftnodestate_last_index(st)) {
                raftnodestate_last_index(st)
            } else {
                new_match
            };
            let st1 = raftnodestate_with_match_index(
                raftnodestate_with_next_index(
                    st,
                    map_put(raftnodestate_next_index(st), peer, al_wrap((capped + 1)))
                ),
                map_put(raftnodestate_match_index(st), peer, capped)
            );
            if ((capped > old_match) && (capped > raftnodestate_commit_index(st1))) {
                advance_commit_voters(st1, vs, capped)
            } else {
                st1
            }
        } else {
            let old_next = al_map_get_or(raftnodestate_next_index(st), peer, al_wrap((raftnodestate_last_index(st) + 1)));
            let floor = al_wrap((al_map_get_or(raftnodestate_match_index(st), peer, 0) + 1));
            let hinted = (if (match_idx < 0) { 1 } else { (if (match_idx >= 1152921504606846974) { 1152921504606846975 } else { al_wrap((match_idx + 1)) }) });
            let dec = (if (hinted < al_wrap((old_next - 1))) { hinted } else { al_wrap((old_next - 1)) });
            let next = (if (dec > floor) { dec } else { floor });
            raftnodestate_with_next_index(
                st,
                map_put(raftnodestate_next_index(st), peer, (if (next > 1) { next } else { 1 }))
            )
        }
    }

    /// InstallSnapshotReply core using dynamic voter set vs.
    // local
    fn snapshot_reply_voters(st: RaftNodeState, peer: i64, reply_term: i64, success: bool, snap_index: i64, vs: Vec<i64>) -> RaftNodeState {
        if (reply_term >= 1152921504606846974) {
            st
        } else if (reply_term > raftnodestate_term(st)) {
            step_down_if_higher(st, reply_term)
        } else if ((!(al_eq(raftnodestate_role(st), sym("leader")))) ||
            (reply_term < raftnodestate_term(st)) ||
            (!al_truthy(&(success)))) {
            st
        } else {
            let old_match = al_map_get_or(raftnodestate_match_index(st), peer, 0);
            let last_idx = raftnodestate_last_index(st);
            let raw_match = (if (snap_index > old_match) { snap_index } else { old_match });
            let capped = (if (raw_match < last_idx) { raw_match } else { last_idx });
            let st1 = raftnodestate_with_match_index(
                raftnodestate_with_next_index(
                    st,
                    map_put(raftnodestate_next_index(st), peer, al_wrap((capped + 1)))
                ),
                map_put(raftnodestate_match_index(st), peer, capped)
            );
            if ((capped > old_match) && (capped > raftnodestate_commit_index(st1))) {
                advance_commit_voters(st1, vs, capped)
            } else {
                st1
            }
        }
    }

    /// Count votes granted by members of vs.
    // local
    fn count_votes_voters(vs: Vec<i64>, votes: HashMap<i64, bool>, acc: i64) -> i64 {
        if vs.is_none() {
            acc
        } else {
            count_votes_voters(tail(vs), votes, (if al_truthy(&(al_map_get_or(votes, head(vs), None))) { al_wrap((acc + 1)) } else { acc }))
        }
    }

    /// Build the initial follower state for one replica.
    // local
    fn initial_state(id: i64) -> RaftNodeState {
        make_raftnodestate(
            id,
            0,
            sym("follower"),
            None,
            Map::new(),
            0,
            0,
            0,
            0,
            0,
            0,
            Map::new(),
            Map::new(),
            Map::new(),
            Map::new(),
            true
        )
    }

    /// Send one peer RPC through the transport router.
    // local
    // !caps: !actors
    fn rt_send(rt: RaftNodeRt, to: i64, rpc: RaftRpc) -> bool {
        send(
            raftnodert_router(rt),
            acr_raft::RaftRouterControl::RouterRpc(raftnodestate_id(raftnodert_st(rt)), to, rpc)
        );
        true
    }

    /// Build the AppendEntries (or InstallSnapshot when behind the snapshot) a leader owes a peer.
    // local
    fn replicate_rpc(rt: RaftNodeRt, peer: i64, round: i64) -> RaftRpc {
        let st = raftnodert_st(rt);
        let last = raftnodestate_last_index(st);
        let raw_ni = al_map_get_or(raftnodestate_next_index(st), peer, al_wrap((last + 1)));
        let ni = (if (raw_ni > al_wrap((last + 1))) { al_wrap((last + 1)) } else { raw_ni });
        let snap = raftnodestate_snapshot_index(st);
        if (ni <= snap) {
            acr_raft::RaftRpc::RpcSnapReq(
                raftnodestate_term(st),
                snap,
                raftnodestate_snapshot_term(st),
                raftnodestate_snapshot_kv(st),
                raftnodert_snap_voters(rt),
                round
            )
        } else {
            let prev = al_wrap((ni - 1));
            let hi = if (al_wrap((last - prev)) > rw::max_batch()) {
                al_wrap((prev + rw::max_batch()))
            } else {
                last
            };
            acr_raft::RaftRpc::RpcAppendReq(
                raftnodestate_term(st),
                prev,
                raft_term_at(st, prev),
                log_range(raftnodestate_log(st), ni, hi, None),
                raftnodestate_commit_index(st),
                round
            )
        }
    }

    /// Use the shared tail RPC for caught-up peers. On a new write, lagging peers continue from
    /// their own replies or the next heartbeat instead of getting an overlapping batch per write.
    // local
    // !caps: !actors
    fn broadcast_append_fast(rt: RaftNodeRt, peers: Vec<i64>, fast_ni: i64, fast_rpc: RaftRpc, tail_only: bool) -> bool {
        if peers.is_none() {
            true
        } else {
            let peer = head(peers);
            let st = raftnodert_st(rt);
            if (peer == raftnodestate_id(st)) {
                broadcast_append_fast(rt, tail(peers), fast_ni, fast_rpc, tail_only)
            } else {
                let last = raftnodestate_last_index(st);
                let raw_ni = al_map_get_or(raftnodestate_next_index(st), peer, al_wrap((last + 1)));
                let ni = (if (raw_ni > al_wrap((last + 1))) { al_wrap((last + 1)) } else { raw_ni });
                if (ni == fast_ni) {
                    rt_send(rt, peer, fast_rpc);
                } else if al_truthy(&(tail_only)) {
                    true;
                } else {
                    rt_send(rt, peer, replicate_rpc(rt, peer, raftnodert_round(rt)));
                }
                broadcast_append_fast(rt, tail(peers), fast_ni, fast_rpc, tail_only)
            }
        }
    }

    /// Replicate the new tail, or on a heartbeat send each voter its own outstanding suffix.
    // local
    // !caps: !actors
    fn broadcast_append(rt: RaftNodeRt, tail_only: bool) -> bool {
        let st = raftnodert_st(rt);
        let last = raftnodestate_last_index(st);
        let snap = raftnodestate_snapshot_index(st);
        let round = raftnodert_round(rt);
        let fast_ni = (if (last > snap) { last } else { al_wrap((last + 1)) });
        let fast_rpc = if (last > snap) {
            {
                let prev = al_wrap((last - 1));
                acr_raft::RaftRpc::RpcAppendReq(
                    raftnodestate_term(st),
                    prev,
                    raft_term_at(st, prev),
                    {
                        let entry = raftnodestate_log(st).get(last);
                        if entry.is_none() {
                            None
                        } else {
                            vec![entry]
                        }
                    },
                    raftnodestate_commit_index(st),
                    round
                )
            }
        } else {
            acr_raft::RaftRpc::RpcAppendReq(
                raftnodestate_term(st),
                last,
                raftnodestate_last_term(st),
                None,
                raftnodestate_commit_index(st),
                round
            )
        };
        broadcast_append_fast(rt, raftnodert_voters(rt), fast_ni, fast_rpc, tail_only)
    }

    /// Send RequestVote for the candidate's current term to every voter in peers (excluding self).
    // local
    // !caps: !actors
    fn broadcast_vote(rt: RaftNodeRt, peers: Vec<i64>) -> bool {
        if peers.is_none() {
            true
        } else {
            let peer = head(peers);
            let st = raftnodert_st(rt);
            if (peer == raftnodestate_id(st)) {
                broadcast_vote(rt, tail(peers))
            } else {
                rt_send(rt, peer, acr_raft::RaftRpc::RpcVoteReq(
                    raftnodestate_term(st),
                    raftnodestate_last_index(st),
                    raftnodestate_last_term(st)
                ));
                broadcast_vote(rt, tail(peers))
            }
        }
    }

    /// Start a new heartbeat/replication round (used by ticks and ReadIndex confirmation).
    // local
    // !caps: !actors
    fn leader_round(rt: RaftNodeRt) -> RaftNodeRt {
        let rt1 = raftnodert_with_round(rt, al_wrap((raftnodert_round(rt) + 1)));
        broadcast_append(rt1, None);
        rt1
    }

    /// Become leader once a strict majority of voters granted votes: append no-op, persist durably, replicate.
    // local
    // !caps: !actors
    fn maybe_win(rt: RaftNodeRt) -> RaftNodeRt {
        let st = raftnodert_st(rt);
        let vs = raftnodert_voters(rt);
        if (al_eq(raftnodestate_role(st), sym("candidate")) &&
            al_truthy(&(raft_majority(count_votes_voters(vs, raftnodert_votes(rt), 0), vs.len())))) {
            let st1 = become_leader_voters(st, vs);
            let noop_entries = if (raftnodestate_last_index(st1) > raftnodestate_last_index(st)) {
                vec![raftnodestate_log(st1).get(raftnodestate_last_index(st1))]
            } else {
                None
            };
            let rt1 = set_st(rt, raftnodert_with_st(st1), raftnodert_with_leader_hint(raftnodestate_id(st)), raftnodert_with_leader_idle(0), raftnodert_with_acked(Map::new()));
            let pr = persist_append(rt1, noop_entries);
            if (!al_truthy(&(tail(pr)))) {
                raftnodert_with_store_seq(rt, raftnodert_store_seq(head(pr)))
            } else {
                let rt2 = head(pr);
                send(raftnodert_router(rt2), acr_raft::RaftRouterControl::RouterVoters(raftnodert_voters(rt2)));
                leader_round(rt2)
            }
        } else {
            rt
        }
    }

    /// Election timeout: increment term, vote for self, persist hard state durably, and request votes.
    // local
    // !caps: !actors
    fn start_election(rt: RaftNodeRt) -> RaftNodeRt {
        let st = raftnodert_st(rt);
        if (raftnodestate_term(st) >= 1152921504606846973) {
            rt
        } else {
            let id = raftnodestate_id(st);
            let st1 = raftnodestate_with_voted_for(
                raftnodestate_with_role(
                    raftnodestate_with_term(st, al_wrap((raftnodestate_term(st) + 1))),
                    sym("candidate")
                ),
                id
            );
            let pr = persist_meta(raftnodert_with_leader_hint(
                raftnodert_with_votes(raftnodert_with_st(rt, st1), map_put(Map::new(), id, true)),
                -1
            ));
            if (!al_truthy(&(tail(pr)))) {
                raftnodert_with_store_seq(rt, raftnodert_store_seq(head(pr)))
            } else {
                let rt1 = head(pr);
                broadcast_vote(rt1, raftnodert_voters(rt1));
                maybe_win(rt1)
            }
        }
    }

    /// Record that a peer acknowledged leadership for a heartbeat round and refresh leader-idle on quorum.
    // local
    fn note_ack(rt: RaftNodeRt, peer: i64, round: i64) -> RaftNodeRt {
        let acked = raftnodert_acked(rt);
        let rt1 = if (round > al_map_get_or(acked, peer, 0)) {
            raftnodert_with_acked(rt, map_put(acked, peer, round))
        } else {
            rt
        };
        if (raftnodert_leader_idle(rt1) == 0) {
            rt1
        } else {
            let vs = raftnodert_voters(rt1);
            let cnt = count_acked_voters(vs, raftnodestate_id(raftnodert_st(rt1)), raftnodert_acked(rt1), round, 0);
            if al_truthy(&(raft_majority(cnt, vs.len()))) {
                raftnodert_with_leader_idle(rt1, 0)
            } else {
                rt1
            }
        }
    }

    /// Send a compact AppendEntries reply through the ordinary router, with a full-width fallback.
    // local
    // !caps: !actors
    fn send_append_reply(rt: RaftNodeRt, to: i64, ok: bool, idx: i64, round: i64) -> bool {
        let st = raftnodert_st(rt);
        let term = raftnodestate_term(st);
        let packed = rw::pack_append(raftnodestate_id(st), to, term, ok, idx, round);
        if packed.is_none() {
            rt_send(rt, to, acr_raft::RaftRpc::RpcAppendResp(term, ok, idx, round))
        } else {
            send(raftnodert_router(rt), packed);
            true
        }
    }

    /// Maintain the active configuration incrementally for a tail extension. Overwritten log
    /// suffixes can roll back membership and are recomputed from the snapshot instead.
    // local
    fn config_after_append(rt: RaftNodeRt, old: RaftNodeState, st: RaftNodeState, prev_index: i64, entries: Vec<RaftLogEntry>) -> (Vec<i64>, i64) {
        let old_last = raftnodestate_last_index(old);
        let log = raftnodestate_log(st);
        let vs = raftnodert_voters(rt);
        let ci = raftnodert_config_index(rt);
        if al_eq(log, raftnodestate_log(old)) {
            cons(vs, ci)
        } else if (prev_index == old_last) {
            replay_config(entries, vs, ci)
        } else {
            recompute_config(raftnodert_snap_voters(rt), st)
        }
    }

    /// Locate the first overwritten retained index in an accepted batch; 0 means no truncation.
    // local
    fn first_conflict(old: RaftNodeState, entries: Vec<RaftLogEntry>) -> i64 {
        if entries.is_none() {
            0
        } else {
            let e = head(entries);
            let i = raftlogentry_index(e);
            if (i > raftnodestate_last_index(old)) {
                0
            } else if ((i > raftnodestate_snapshot_index(old)) && (!(raft_term_at(old, i) == raftlogentry_term(e)))) {
                i
            } else {
                first_conflict(old, tail(entries))
            }
        }
    }

    /// Persist hard state and accepted log changes; report success only after every WAL write succeeds.
    // local
    // !caps: !actors
    fn persist_after_append(rt: RaftNodeRt, old: RaftNodeState, st1: RaftNodeState, prev_index: i64, entries: Vec<RaftLogEntry>, ok: bool) -> (RaftNodeRt, bool) {
        let cfg = config_after_append(rt, old, st1, prev_index, entries);
        let vs1 = head(cfg);
        let store = raftnodert_store(rt);
        let meta_chg = (
            (!store.is_none()) &&
            (
                (!(raftnodestate_term(old) == raftnodestate_term(st1))) ||
                (
                    (!(raftnodestate_voted_for(old) == raftnodestate_voted_for(st1))) ||
                    (!(raftnodert_voters(rt) == vs1))
                )
            )
        );
        let rt0 = (if al_eq(old, st1) { rt } else { raftnodert_with_st(rt, st1) });
        let rt1 = if (al_eq(vs1, raftnodert_voters(rt)) && (tail(cfg) == raftnodert_config_index(rt))) {
            rt0
        } else {
            set_st(rt0, raftnodert_with_voters(vs1), raftnodert_with_config_index(tail(cfg)), raftnodert_with_n(vs1.len()))
        };
        let mpr = (if al_truthy(&(meta_chg)) { persist_meta(rt1) } else { cons(rt1, true) });
        if (!al_truthy(&(tail(mpr)))) {
            cons(raftnodert_with_store_seq(rt, raftnodert_store_seq(head(mpr))), None)
        } else if (store.is_none() || (!al_truthy(&(ok))) || entries.is_none()) {
            mpr
        } else {
            let rt2 = head(mpr);
            let fail_rt = if al_truthy(&(meta_chg)) {
                raftnodert_with_st(rt, become_follower(step_down_if_higher(old, raftnodestate_term(st1))))
            } else {
                rt
            };
            let old_last = raftnodestate_last_index(old);
            let new_last = raftnodestate_last_index(st1);
            let conflict = (if (prev_index < old_last) { first_conflict(old, entries) } else { 0 });
            let tpr = (if (conflict > 0) { persist_truncate(rt2, al_wrap((conflict - 1))) } else { cons(rt2, true) });
            if (!al_truthy(&(tail(tpr)))) {
                cons(raftnodert_with_store_seq(fail_rt, raftnodert_store_seq(head(tpr))), None)
            } else {
                let rt3 = head(tpr);
                let append_from = (if (conflict > 0) { conflict } else { al_wrap((old_last + 1)) });
                let to_write = if (append_from <= new_last) {
                    log_range(raftnodestate_log(st1), append_from, new_last, None)
                } else {
                    None
                };
                let apr = persist_append(rt3, to_write);
                if (!al_truthy(&(tail(apr)))) {
                    cons(raftnodert_with_store_seq(fail_rt, raftnodert_store_seq(head(apr))), None)
                } else {
                    apr
                }
            }
        }
    }

    /// Persist a higher-term step-down meta change; on storage failure, drop leadership without faking persistence.
    // local
    // !caps: !actors
    fn persist_stepdown(rt: RaftNodeRt, st: RaftNodeState, st1: RaftNodeState) -> RaftNodeRt {
        if (raftnodestate_term(st) == raftnodestate_term(st1)) {
            if al_eq(st, st1) {
                rt
            } else {
                raftnodert_with_st(rt, st1)
            }
        } else {
            let pr = persist_meta(raftnodert_with_st(rt, st1));
            if al_truthy(&(tail(pr))) {
                head(pr)
            } else {
                raftnodert_with_store_seq(
                    raftnodert_with_st(rt, become_follower(st)),
                    raftnodert_store_seq(head(pr))
                )
            }
        }
    }

    /// Reset election clocks on leader contact, avoiding allocations when nothing changed.
    // local
    fn reset_leader_contact(rt: RaftNodeRt, from: i64) -> RaftNodeRt {
        if ((from == raftnodert_leader_hint(rt)) &&
            (raftnodert_idle(rt) == 0) &&
            (raftnodert_leader_idle(rt) == 0)) {
            rt
        } else {
            set_st(rt, raftnodert_with_leader_hint(from), raftnodert_with_idle(0), raftnodert_with_leader_idle(0))
        }
    }

    /// Only replies that make progress or back the cursor up may trigger another send.
    /// A duplicate/no-progress reply must not echo an outstanding batch indefinitely.
    // local
    fn append_retry_p(old: RaftNodeState, st: RaftNodeState, peer: i64, ok: bool) -> bool {
        let last = raftnodestate_last_index(st);
        if al_truthy(&(ok)) {
            let mi = al_map_get_or(raftnodestate_match_index(st), peer, 0);
            ((mi < last) && (mi > al_map_get_or(raftnodestate_match_index(old), peer, 0)))
        } else {
            let default_next = al_wrap((last + 1));
            (al_map_get_or(raftnodestate_next_index(st), peer, default_next) < al_map_get_or(raftnodestate_next_index(old), peer, default_next))
        }
    }

    /// Share the exact same replication, retry and leader-contact logic across both reply formats.
    // local
    // !caps: !actors
    fn on_append_reply(rt: RaftNodeRt, from: i64, term: i64, ok: bool, idx: i64, round: i64) -> RaftNodeRt {
        let st = raftnodert_st(rt);
        let st1 = append_reply_voters(st, from, term, ok, idx, raftnodert_voters(rt));
        let rt1 = persist_stepdown(rt, st, st1);
        let st2 = raftnodert_st(rt1);
        if ((term == raftnodestate_term(st)) && al_eq(raftnodestate_role(st2), sym("leader"))) {
            let rt2 = note_ack(rt1, from, round);
            if (((!al_truthy(&(ok))) || (idx < raftnodestate_last_index(st2))) &&
                al_truthy(&(append_retry_p(st, st2, from, ok)))) {
                rt_send(rt2, from, replicate_rpc(rt2, from, raftnodert_round(rt2)));
            } else {
                true;
            }
            rt2
        } else {
            rt1
        }
    }

    /// Handle one peer RPC or reply asynchronously, enforcing §4.2.3 leader-lease and durable persistence before reply.
    // local
    // !caps: !actors
    fn node_handle_rpc(rt: RaftNodeRt, from: i64, rpc: RaftRpc) -> RaftNodeRt {
        let st = raftnodert_st(rt);
        let cur = raftnodestate_term(st);
        let vs = raftnodert_voters(rt);
        match rpc {
            acr_raft::RaftRpc::RpcVoteReq(term, last_index, last_term) => {
                if (raftnodert_leader_idle(rt) < rw::min_election_ticks_for((!raftnodert_store(rt).is_none()))) {
                    rt
                } else {
                    let r = raft_request_vote(st, from, term, last_term, last_index);
                    let st1 = head(r);
                    let need_m = (
                        (!(raftnodestate_term(st) == raftnodestate_term(st1))) ||
                        (!(raftnodestate_voted_for(st) == raftnodestate_voted_for(st1)))
                    );
                    let pr = if al_truthy(&(need_m)) {
                        persist_meta(raftnodert_with_st(rt, st1))
                    } else {
                        cons(raftnodert_with_st(rt, st1), true)
                    };
                    if (!al_truthy(&(tail(pr)))) {
                        raftnodert_with_store_seq(rt, raftnodert_store_seq(head(pr)))
                    } else {
                        let rt1 = head(pr);
                        rt_send(rt1, from, acr_raft::RaftRpc::RpcVoteResp(raftnodestate_term(st1), tail(r)));
                        if al_truthy(&(tail(r))) {
                            raftnodert_with_idle(rt1, 0)
                        } else {
                            rt1
                        }
                    }
                }
            }
            acr_raft::RaftRpc::RpcVoteResp(term, granted) => {
                let r = raft_handle_vote_reply(st, term, granted);
                let rt1 = persist_stepdown(rt, st, head(r));
                if (al_truthy(&(tail(r))) && al_eq(raftnodestate_role(raftnodert_st(rt1)), sym("candidate"))) {
                    maybe_win(raftnodert_with_votes(rt1, map_put(raftnodert_votes(rt1), from, true)))
                } else {
                    rt1
                }
            }
            acr_raft::RaftRpc::RpcAppendReq(term, prev_index, prev_term, entries, leader_commit, round) => {
                let r = raft_append_entries(st, term, prev_index, prev_term, entries, leader_commit);
                let st1 = head(r);
                let ok = tail(r);
                let match_idx = if al_truthy(&(ok)) {
                    al_wrap((prev_index + entries.len()))
                } else {
                    raftnodestate_last_index(st1)
                };
                let pr = persist_after_append(rt, st, st1, prev_index, entries, ok);
                if (!al_truthy(&(tail(pr)))) {
                    head(pr)
                } else {
                    let rt1 = head(pr);
                    send_append_reply(rt1, from, ok, match_idx, round);
                    if (term >= cur) {
                        reset_leader_contact(rt1, from)
                    } else {
                        rt1
                    }
                }
            }
            acr_raft::RaftRpc::RpcAppendResp(term, success, match_idx, round) => {
                on_append_reply(rt, from, term, success, match_idx, round)
            }
            acr_raft::RaftRpc::RpcSnapReq(term, last_index, last_term, kv, snap_vs, round) => {
                let r = raft_install_snapshot(st, term, last_index, last_term, kv);
                let st1 = head(r);
                let installed = if al_truthy(&(tail(r))) {
                    (raftnodestate_snapshot_index(st1) > raftnodestate_snapshot_index(st))
                } else {
                    None
                };
                let svs1 = (if al_truthy(&(installed)) { snap_vs } else { raftnodert_snap_voters(rt) });
                let cfg = recompute_config(svs1, st1);
                let rt0 = set_st(rt, raftnodert_with_st(st1), raftnodert_with_snap_voters(svs1), raftnodert_with_voters(head(cfg)), raftnodert_with_config_index(tail(cfg)), raftnodert_with_n(head(cfg).len()));
                let pr = (if al_truthy(&(installed)) { persist_snap(rt0) } else { (if (!(raftnodestate_term(st) == raftnodestate_term(st1))) { persist_meta(rt0) } else { cons(rt0, true) }) });
                if (!al_truthy(&(tail(pr)))) {
                    raftnodert_with_store_seq(rt, raftnodert_store_seq(head(pr)))
                } else {
                    let rt1 = head(pr);
                    rt_send(rt1, from, acr_raft::RaftRpc::RpcSnapResp(raftnodestate_term(st1), tail(r), last_index, round));
                    if (term >= cur) {
                        reset_leader_contact(rt1, from)
                    } else {
                        rt1
                    }
                }
            }
            acr_raft::RaftRpc::RpcSnapResp(term, success, last_index, round) => {
                let st1 = snapshot_reply_voters(st, from, term, success, last_index, vs);
                let rt1 = persist_stepdown(rt, st, st1);
                let st2 = raftnodert_st(rt1);
                let current = ((term == cur) && al_eq(raftnodestate_role(st2), sym("leader")));
                if (!al_truthy(&(current))) {
                    rt1
                } else {
                    let rt2 = note_ack(rt1, from, round);
                    if (al_map_get_or(raftnodestate_match_index(st2), from, 0) < raftnodestate_last_index(st2)) {
                        rt_send(rt2, from, replicate_rpc(rt2, from, raftnodert_round(rt2)));
                    } else {
                        true;
                    }
                    rt2
                }
            }
        }
    }

    /// Handle a Raft §6 single-server dynamic membership change ('cfg-add or 'cfg-rem) on the leader.
    // local
    // !caps: !actors
    fn handle_config_write(rt: RaftNodeRt, reply_to: Pid<RaftReplyMsg>, ref_: i64, cmd: RaftCommand) -> RaftNodeRt {
        let st = raftnodert_st(rt);
        let tag = al_at(cmd, 0);
        let nid = rs::parse_node_id(al_at(cmd, 1));
        let vs = raftnodert_voters(rt);
        if ((raftnodert_config_index(rt) > raftnodestate_commit_index(st)) ||
            (raftnodestate_last_index(st) >= 1152921504606846973) ||
            (nid < 0) ||
            (al_eq(tag, sym("cfg-add")) && al_truthy(&(rs::voters_has(vs, nid)))) ||
            (al_eq(tag, sym("cfg-rem")) && ((!(al_truthy(&(rs::voters_has(vs, nid))))) || (vs.len() <= 1)))) {
            send(reply_to, acr_raft::RaftReplyControl::RaftReply(ref_, acr_raft::RaftResult::ResBool(None)));
            rt
        } else {
            let st0 = raft_client_append(st, cmd);
            let idx = raftnodestate_last_index(st0);
            let st1 = if al_eq(tag, sym("cfg-add")) {
                raftnodestate_with_match_index(
                    raftnodestate_with_next_index(st0, map_put(raftnodestate_next_index(st0), nid, al_wrap((idx + 1)))),
                    map_put(raftnodestate_match_index(st0), nid, 0)
                )
            } else {
                st0
            };
            let vs1 = apply_cfg_cmd(vs, cmd);
            let entry = raftnodestate_log(st1).get(idx);
            let pw = make_raftpendwrite(raftnodestate_term(st1), reply_to, ref_);
            let rt1 = set_st(rt, raftnodert_with_st(st1), raftnodert_with_voters(vs1), raftnodert_with_config_index(idx), raftnodert_with_n(vs1.len()), raftnodert_with_pend_w(map_put(raftnodert_pend_w(rt), idx, pw)));
            let _hb = (if (!raftnodert_store(rt).is_none()) { broadcast_append(rt, None) } else { true });
            let mpr = persist_meta(rt1);
            let apr = (if al_truthy(&(tail(mpr))) { persist_append(head(mpr), vec![entry]) } else { mpr });
            if (!al_truthy(&(tail(apr)))) {
                send(reply_to, acr_raft::RaftReplyControl::RaftReply(ref_, acr_raft::RaftResult::ResBool(None)));
                raftnodert_with_store_seq(rt, raftnodert_store_seq(head(apr)))
            } else {
                let rt2 = head(apr);
                send(raftnodert_router(rt2), acr_raft::RaftRouterControl::RouterVoters(vs1));
                broadcast_append(rt2, None);
                rt2
            }
        }
    }

    /// Accept a client write, membership change, or ReadIndex read on the leader, or redirect.
    // local
    // !caps: !actors
    fn node_handle_client(rt: RaftNodeRt, reply_to: Pid<RaftReplyMsg>, ref_: i64, req: RaftClientReq) -> RaftNodeRt {
        let st = raftnodert_st(rt);
        if (!(al_eq(raftnodestate_role(st), sym("leader")))) {
            send(
                reply_to,
                acr_raft::RaftReplyControl::RaftReply(
                    ref_,
                    acr_raft::RaftResult::ResNotLeader(raftnodert_leader_hint(rt))
                )
            );
            rt
        } else {
            match req {
                acr_raft::RaftClientReq::ClientWrite(cmd) => {
                    if (!al_truthy(&(raft_read_ready(st)))) {
                        send(reply_to, acr_raft::RaftReplyControl::RaftReply(ref_, acr_raft::RaftResult::ResNotReady));
                        rt
                    } else if (raftnodestate_last_index(st) >= 1152921504606846973) {
                        send(reply_to, acr_raft::RaftReplyControl::RaftReply(ref_, acr_raft::RaftResult::ResBool(None)));
                        rt
                    } else if al_truthy(&(config_cmd_p(cmd))) {
                        handle_config_write(rt, reply_to, ref_, cmd)
                    } else {
                        let st1 = raft_client_append(st, cmd);
                        let idx = raftnodestate_last_index(st1);
                        let entry = raftnodestate_log(st1).get(idx);
                        let pw = make_raftpendwrite(raftnodestate_term(st1), reply_to, ref_);
                        let pr = persist_append(raftnodert_with_pend_w(raftnodert_with_st(rt, st1), map_put(raftnodert_pend_w(rt), idx, pw)), vec![entry]);
                        if (!al_truthy(&(tail(pr)))) {
                            send(reply_to, acr_raft::RaftReplyControl::RaftReply(ref_, acr_raft::RaftResult::ResBool(None)));
                            raftnodert_with_store_seq(rt, raftnodert_store_seq(head(pr)))
                        } else {
                            let rt1 = head(pr);
                            broadcast_append(rt1, true);
                            rt1
                        }
                    }
                }
                acr_raft::RaftClientReq::ClientRead(key) => {
                    let round = al_wrap((raftnodert_round(rt) + 1));
                    let pr = make_raftpendread(round, reply_to, ref_, key);
                    leader_round(raftnodert_with_pend_r(rt, cons(pr, raftnodert_pend_r(rt))))
                }
            }
        }
    }

    /// Reply to pending writes whose indices were just applied, confirming only entries whose
    /// committed term matches the term in which the client's command was appended.
    // local
    // !caps: !actors
    fn answer_writes(rt: RaftNodeRt, results: Vec<(i64, bool)>) -> RaftNodeRt {
        if results.is_none() {
            rt
        } else {
            let idx = head(head(results));
            let ok = tail(head(results));
            let pend = raftnodert_pend_w(rt);
            let pw = pend.get(idx);
            if pw.is_none() {
                answer_writes(rt, tail(results))
            } else {
                send(
                    raftpendwrite_reply_to(pw),
                    if (al_truthy(&(ok)) && (raft_term_at(raftnodert_st(rt), idx) == raftpendwrite_term(pw))) {
                        cons(sym("raft-write-ok"), raftpendwrite_ref(pw))
                    } else {
                        acr_raft::RaftReplyControl::RaftReply(raftpendwrite_ref(pw), acr_raft::RaftResult::ResBool(None))
                    }
                );
                answer_writes(raftnodert_with_pend_w(rt, map_del(pend, idx)), tail(results))
            }
        }
    }

    /// Report every pending write in keys as not acknowledged (leadership lost or replica crashed).
    // local
    // !caps: !actors
    fn fail_writes(keys: Vec<i64>, pend: HashMap<i64, RaftPendWrite>) -> bool {
        if keys.is_none() {
            true
        } else {
            let pw = pend.get(head(keys));
            send(
                raftpendwrite_reply_to(pw),
                acr_raft::RaftReplyControl::RaftReply(raftpendwrite_ref(pw), acr_raft::RaftResult::ResBool(None))
            );
            fail_writes(tail(keys), pend)
        }
    }

    /// Report every pending read as unavailable after leadership loss.
    // local
    // !caps: !actors
    fn fail_reads(reads: Vec<RaftPendRead>) -> bool {
        if reads.is_none() {
            true
        } else {
            let pr = head(reads);
            send(
                raftpendread_reply_to(pr),
                acr_raft::RaftReplyControl::RaftReply(raftpendread_ref(pr), acr_raft::RaftResult::ResVal(None))
            );
            fail_reads(tail(reads))
        }
    }

    /// Count voters in vs (self included if in vs) that acknowledged a heartbeat round >= round.
    // local
    fn count_acked_voters(vs: Vec<i64>, self_id: i64, acked: HashMap<i64, i64>, round: i64, acc: i64) -> i64 {
        if vs.is_none() {
            acc
        } else {
            let id = head(vs);
            count_acked_voters(tail(vs), self_id, acked, round, if ((id == self_id) || (al_map_get_or(acked, id, 0) >= round)) {
                al_wrap((acc + 1))
            } else {
                acc
            })
        }
    }

    /// Serve every pending read whose heartbeat round reached a quorum once the ReadIndex gate holds.
    // local
    // !caps: !actors
    fn answer_reads(rt: RaftNodeRt, reads: Vec<RaftPendRead>, keep: Vec<RaftPendRead>) -> RaftNodeRt {
        if reads.is_none() {
            raftnodert_with_pend_r(rt, keep)
        } else {
            let pr = head(reads);
            let st = raftnodert_st(rt);
            let vs = raftnodert_voters(rt);
            let ready = if al_truthy(&(raft_read_ready(st))) {
                raft_majority(count_acked_voters(vs, raftnodestate_id(st), raftnodert_acked(rt), raftpendread_round(pr), 0), vs.len())
            } else {
                None
            };
            if al_truthy(&(ready)) {
                let kv = raftnodestate_kv(st);
                let key = raftpendread_key(pr);
                send(
                    raftpendread_reply_to(pr),
                    acr_raft::RaftReplyControl::RaftReply(
                        raftpendread_ref(pr),
                        acr_raft::RaftResult::ResVal((if kv.contains_key(key) { kv.get(key) } else { None }))
                    )
                );
                answer_reads(rt, tail(reads), keep)
            } else {
                answer_reads(rt, tail(reads), cons(pr, keep))
            }
        }
    }

    /// Announce a term or role change to the router's discovery table.
    // local
    // !caps: !actors
    fn announce(rt: RaftNodeRt) -> bool {
        let st = raftnodert_st(rt);
        send(
            raftnodert_router(rt),
            acr_raft::RaftRouterControl::RouterRole(
                raftnodestate_id(st),
                raftnodestate_term(st),
                raftnodestate_role(st)
            )
        );
        true
    }

    /// Compact applied log entries into a snapshot, updating snap-voters and persisting durably; returns (cons rt ok).
    // local
    // !caps: !actors
    fn node_compact_now(rt: RaftNodeRt) -> (RaftNodeRt, bool) {
        let st0 = raftnodert_st(rt);
        let old_snap = raftnodestate_snapshot_index(st0);
        let st1 = raft_compact_log(st0);
        let new_snap = raftnodestate_snapshot_index(st1);
        if (new_snap <= old_snap) {
            cons(rt, (old_snap > 0))
        } else {
            let prefix = log_range(raftnodestate_log(st0), al_wrap((old_snap + 1)), new_snap, None);
            let svs1 = head(replay_config(prefix, raftnodert_snap_voters(rt), 0));
            let rt1 = raftnodert_with_snap_voters(raftnodert_with_st(rt, st1), svs1);
            let rt2 = if (raftnodert_config_index(rt1) <= new_snap) {
                raftnodert_with_config_index(rt1, 0)
            } else {
                rt1
            };
            let pr = persist_snap(rt2);
            if al_truthy(&(tail(pr))) {
                pr
            } else {
                cons(raftnodert_with_store_seq(rt, raftnodert_store_seq(head(pr))), None)
            }
        }
    }

    /// After each event: commit (for 1-voter clusters), apply commits, step down on self-removal,
    /// answer/fail pending calls, auto-compact, and announce term/role changes.
    // local
    // !caps: !actors
    fn node_progress(old: RaftNodeState, rt: RaftNodeRt) -> RaftNodeRt {
        let st0 = raftnodert_st(rt);
        let vs = raftnodert_voters(rt);
        let st = if ((vs.len() == 1) && al_truthy(&(rs::voters_has(vs, raftnodestate_id(st0))))) {
            advance_commit_voters(st0, vs, raftnodestate_last_index(st0))
        } else {
            st0
        };
        let rt1 = (if (raftnodestate_commit_index(st) > raftnodestate_last_applied(st)) { {
            let ap = apply_collect(st, (raftnodert_pend_w(rt).len() > 0), None);
            answer_writes(raftnodert_with_st(rt, head(ap)), tail(ap))
        } } else { (if al_eq(st, st0) { rt } else { raftnodert_with_st(rt, st) }) });
        let st1 = raftnodert_st(rt1);
        let self_removed = (
            al_eq(raftnodestate_role(st1), sym("leader")) &&
            (
                (!(al_truthy(&(rs::voters_has(raftnodert_voters(rt1), raftnodestate_id(st1)))))) &&
                (raftnodestate_commit_index(st1) >= raftnodert_config_index(rt1))
            )
        );
        let rt1b = if al_truthy(&(self_removed)) {
            raftnodert_with_st(rt1, raftnodestate_with_role(st1, sym("follower")))
        } else {
            rt1
        };
        let leader = al_eq(raftnodestate_role(raftnodert_st(rt1b)), sym("leader"));
        let rt2 = (if al_truthy(&(leader)) { if raftnodert_pend_r(rt1b).is_none() {
            rt1b
        } else {
            answer_reads(rt1b, raftnodert_pend_r(rt1b), None)
        } } else { (if ((raftnodert_pend_w(rt1b).len() == 0) && raftnodert_pend_r(rt1b).is_none()) { rt1b } else { {
            fail_writes(map_keys(raftnodert_pend_w(rt1b)), raftnodert_pend_w(rt1b));
            fail_reads(raftnodert_pend_r(rt1b));
            raftnodert_with_pend_r(raftnodert_with_pend_w(rt1b, Map::new()), None)
        } }) });
        let st2 = raftnodert_st(rt2);
        let rt3 = if (al_wrap((raftnodestate_last_applied(st2) - raftnodestate_snapshot_index(st2))) >= rw::compact_threshold()) {
            head(node_compact_now(rt2))
        } else {
            rt2
        };
        if ((!(raftnodestate_term(old) == raftnodestate_term(st2))) ||
            (!(al_eq(raftnodestate_role(old), raftnodestate_role(st2))))) {
            announce(rt3);
        } else {
            true;
        }
        rt3
    }

    /// Crash: drop volatile state, close WAL fd if persistent, and announce follower/down.
    // local
    // !caps: !actors
    fn node_crash(rt: RaftNodeRt) -> RaftNodeRt {
        let st = raftnodert_st(rt);
        let st1 = raftnodestate_with_alive(raftnodestate_with_role(st, sym("follower")), None);
        let rt1 = persist_close(raftnodert_with_down(
            raftnodert_with_pend_r(
                raftnodert_with_pend_w(raftnodert_with_votes(raftnodert_with_st(rt, st1), Map::new()), Map::new()),
                None
            ),
            true
        ));
        announce(rt1);
        rt1
    }

    /// Restart: replay from disk WAL+snapshot if persistent (or recover in-memory persistent fields).
    /// Returns (cons updated-rt ok); ok is nil if disk replay failed due to corruption.
    // local
    // !caps: !actors
    fn node_restart(rt: RaftNodeRt) -> (RaftNodeRt, bool) {
        if (!raftnodert_store(rt).is_none()) {
            let rr = persist_recover(rt);
            if (!al_truthy(&(tail(rr)))) {
                cons(head(rr), None)
            } else {
                let rt1 = set_st(head(rr), raftnodert_with_down(None), raftnodert_with_acked(Map::new()), raftnodert_with_leader_hint(-1), raftnodert_with_idle(0), raftnodert_with_leader_idle(rw::min_election_ticks_for(true)));
                announce(rt1);
                cons(rt1, true)
            }
        } else {
            let st = raftnodert_st(rt);
            let snap = raftnodestate_snapshot_index(st);
            let st1 = make_raftnodestate(
                raftnodestate_id(st),
                raftnodestate_term(st),
                sym("follower"),
                raftnodestate_voted_for(st),
                raftnodestate_log(st),
                raftnodestate_last_index(st),
                raftnodestate_last_term(st),
                snap,
                snap,
                snap,
                raftnodestate_snapshot_term(st),
                raftnodestate_snapshot_kv(st),
                raftnodestate_snapshot_kv(st),
                Map::new(),
                Map::new(),
                true
            );
            let rt1 = set_st(rt, raftnodert_with_st(st1), raftnodert_with_down(None), raftnodert_with_acked(Map::new()), raftnodert_with_leader_hint(-1), raftnodert_with_idle(0), raftnodert_with_leader_idle(rw::min_election_ticks()));
            announce(rt1);
            cons(rt1, true)
        }
    }

    /// Logical clock tick: leaders heartbeat; voters count ticks and elect; removed nodes stay silent.
    // local
    // !caps: !actors
    fn node_tick(rt: RaftNodeRt) -> RaftNodeRt {
        let st = raftnodert_st(rt);
        let vs = raftnodert_voters(rt);
        let idle = al_wrap((raftnodert_idle(rt) + 1));
        let lidle0 = raftnodert_leader_idle(rt);
        let lidle = (if (lidle0 < 100) { al_wrap((lidle0 + 1)) } else { 100 });
        let __xar_case_k = raftnodestate_role(st);
        if __xar_case_k == sym("leader") {
            let rt0 = raftnodert_with_leader_idle(
                rt,
                if ((vs.len() == 1) && al_truthy(&(rs::voters_has(vs, raftnodestate_id(st))))) {
                    0
                } else {
                    lidle
                }
            );
            leader_round(rt0)
        } else if __xar_case_k == sym("follower") || __xar_case_k == sym("candidate") {
            let rt0 = raftnodert_with_leader_idle(rt, lidle);
            if (!(al_truthy(&(rs::voters_has(vs, raftnodestate_id(st)))))) {
                rt0
            } else if (idle >= election_ticks(st, vs.len(), (!raftnodert_store(rt).is_none()))) {
                start_election(raftnodert_with_idle(rt0, 0))
            } else {
                raftnodert_with_idle(rt0, idle)
            }
        } else {
            unreachable!("non-exhaustive case")
        }
    }

    /// Stop the private ticker actor, if one was started.
    // local
    // !caps: !actors
    fn stop_ticker(rt: RaftNodeRt) -> Symbol {
        let tk = raftnodert_ticker(rt);
        if tk.is_none() {
            sym("stopped")
        } else {
            send(tk, acr_raft::RaftTickMsg::TickStop);
            sym("stopped")
        }
    }

    /// Private ticker actor: sends one NodeTick per period until told to stop.
    // local
    // !caps: !actors
    fn tick_loop(node: Pid<RaftNodeMsg>) -> Symbol {
        let __xar_msg = recv_timeout(rw::tick_ms()); // recv-match
        match __xar_msg {
            None => {
                send(node, acr_raft::RaftNodeControl::NodeTick);
                tick_loop(node)
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_raft::RaftTickMsg::TickStop => {
                        sym("stopped")
                    }
                }
            }
        }
    }

    /// Crashed replica loop: no timers; drops RPCs and client calls until restarted or stopped.
    // local
    // !caps: !actors
    fn node_down_loop(rt: RaftNodeRt) -> Symbol {
        let __xar_msg = recv(); // recv-match
        if matches!(__xar_msg, acr_raft::RaftNodeControl::NodeRestart(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref__2 = __xar_msg.ref_;
            let rr = node_restart(rt);
            send(
                reply_to,
                acr_raft::RaftReplyControl::RaftReply(ref__2, acr_raft::RaftResult::ResBool(tail(rr)))
            );
            if al_truthy(&(tail(rr))) {
                node_loop(head(rr))
            } else {
                node_down_loop(head(rr))
            }
        } else if matches!(__xar_msg, acr_raft::RaftNodeControl::NodeInspect(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref__2 = __xar_msg.ref_;
            send(
                reply_to,
                acr_raft::RaftReplyControl::RaftReply(ref__2, acr_raft::RaftResult::ResState(raftnodert_st(rt)))
            );
            node_down_loop(rt)
        } else if matches!(__xar_msg, acr_raft::RaftNodeControl::NodeVoters(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref__2 = __xar_msg.ref_;
            send(
                reply_to,
                acr_raft::RaftReplyControl::RaftReply(
                    ref__2,
                    acr_raft::RaftResult::ResVoters(raftnodert_voters(rt))
                )
            );
            node_down_loop(rt)
        } else if matches!(__xar_msg, acr_raft::RaftNodeControl::NodeCompact(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref__2 = __xar_msg.ref_;
            send(reply_to, acr_raft::RaftReplyControl::RaftReply(ref__2, acr_raft::RaftResult::ResBool(None)));
            node_down_loop(rt)
        } else if matches!(__xar_msg, acr_raft::RaftNodeControl::NodeRpc(..)) {
            node_down_loop(rt)
        } else if is_pair(__xar_msg) {
            node_down_loop(rt)
        } else if matches!(__xar_msg, acr_raft::RaftNodeControl::NodeClient(..)) {
            node_down_loop(rt)
        } else if matches!(__xar_msg, acr_raft::RaftNodeControl::NodeStoreDone(..)) {
            node_down_loop(rt)
        } else if matches!(__xar_msg, acr_raft::RaftNodeControl::NodeTick) {
            node_down_loop(rt)
        } else if matches!(__xar_msg, acr_raft::RaftNodeControl::NodeCrash(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref__2 = __xar_msg.ref_;
            send(reply_to, acr_raft::RaftReplyControl::RaftReply(ref__2, acr_raft::RaftResult::ResBool(true)));
            node_down_loop(rt)
        } else if matches!(__xar_msg, acr_raft::RaftNodeControl::NodeStop) {
            stop_ticker(rt)
        } else {
            None
        }
    }

    /// Autonomous replica actor loop handling RPCs, client calls, timers, and fault injection.
    // local
    // !caps: !actors
    fn node_loop(rt: RaftNodeRt) -> Symbol {
        let old = raftnodert_st(rt);
        let __xar_msg = recv(); // recv-match
        if matches!(__xar_msg, acr_raft::RaftNodeControl::NodeRpc(..)) {
            let from = __xar_msg.from;
            let rpc = __xar_msg.rpc;
            node_loop(node_progress(old, node_handle_rpc(rt, from, rpc)))
        } else if is_pair(__xar_msg) {
            let a = head(__xar_msg);
            let b = tail(__xar_msg);
            if (al_truthy(&(fixnump(a))) &&
                al_truthy(&(fixnump(b))) &&
                (rw::packed_to(a) == raftnodestate_id(old))) {
                node_loop(node_progress(old, on_append_reply(rt, rw::packed_from(a), rw::packed_term(a), rw::packed_ok(a), rw::packed_match(b), rw::packed_round(b))))
            } else {
                node_loop(rt)
            }
        } else if matches!(__xar_msg, acr_raft::RaftNodeControl::NodeClient(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref__2 = __xar_msg.ref_;
            let req = __xar_msg.req;
            node_loop(node_progress(old, node_handle_client(rt, reply_to, ref__2, req)))
        } else if matches!(__xar_msg, acr_raft::RaftNodeControl::NodeInspect(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref__2 = __xar_msg.ref_;
            send(
                reply_to,
                acr_raft::RaftReplyControl::RaftReply(ref__2, acr_raft::RaftResult::ResState(raftnodert_st(rt)))
            );
            node_loop(rt)
        } else if matches!(__xar_msg, acr_raft::RaftNodeControl::NodeVoters(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref__2 = __xar_msg.ref_;
            send(
                reply_to,
                acr_raft::RaftReplyControl::RaftReply(
                    ref__2,
                    acr_raft::RaftResult::ResVoters(raftnodert_voters(rt))
                )
            );
            node_loop(rt)
        } else if matches!(__xar_msg, acr_raft::RaftNodeControl::NodeCompact(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref__2 = __xar_msg.ref_;
            let cr = node_compact_now(rt);
            send(
                reply_to,
                acr_raft::RaftReplyControl::RaftReply(ref__2, acr_raft::RaftResult::ResBool(tail(cr)))
            );
            node_loop(head(cr))
        } else if matches!(__xar_msg, acr_raft::RaftNodeControl::NodeCrash(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref__2 = __xar_msg.ref_;
            let rt1 = node_crash(rt);
            send(reply_to, acr_raft::RaftReplyControl::RaftReply(ref__2, acr_raft::RaftResult::ResBool(true)));
            node_down_loop(rt1)
        } else if matches!(__xar_msg, acr_raft::RaftNodeControl::NodeRestart(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref__2 = __xar_msg.ref_;
            send(reply_to, acr_raft::RaftReplyControl::RaftReply(ref__2, acr_raft::RaftResult::ResBool(true)));
            node_loop(rt)
        } else if matches!(__xar_msg, acr_raft::RaftNodeControl::NodeStoreDone(..)) {
            node_loop(rt)
        } else if matches!(__xar_msg, acr_raft::RaftNodeControl::NodeTick) {
            node_loop(node_progress(old, node_tick(rt)))
        } else if matches!(__xar_msg, acr_raft::RaftNodeControl::NodeStop) {
            persist_close(rt);
            stop_ticker(rt)
        } else {
            None
        }
    }

    /// Replica actor entry: recover from disk if persistent, start ticker, then enter event loop.
    // local
    // !caps: !actors
    fn node_start(rt: RaftNodeRt) -> Symbol {
        let rr = persist_recover(rt);
        let rt1 = raftnodert_with_ticker(head(rr), spawn(tick_loop, vec![self_()]));
        if al_truthy(&(tail(rr))) {
            announce(rt1);
            node_loop(rt1)
        } else {
            node_down_loop(raftnodert_with_down(rt1, true))
        }
    }

    /// Spawn one replica actor bound to router with immutable initial config vs and optional storage.
    // local
    // !caps: !actors
    fn spawn_one_node(id: i64, vs: Vec<i64>, router: Pid<RaftRouterMsg>, store: Option<Pid<rs::Raftstoremsg>>) -> Pid {
        let result = {
            let rt = make_raftnodert(
                initial_state(id),
                vs.len(),
                router,
                Map::new(),
                -1,
                0,
                Map::new(),
                Map::new(),
                None,
                None,
                0,
                rw::min_election_ticks_for((!store.is_none())),
                None,
                vs,
                vs,
                0,
                store,
                0
            );
            spawn(node_start, vec![rt])
        };
        debug_assert!((al_truthy(&(raftnodecontrol)) || al_truthy(&(rw::packedappend))));
        result
    }

    /// Spawn every initial replica actor bound to the router and return the id -> pid map.
    // local
    // !caps: !actors
    fn spawn_nodes(id: i64, n: i64, vs: Vec<i64>, router: Pid<RaftRouterMsg>, store: Option<Pid<rs::Raftstoremsg>>, nodes: HashMap<i64, Pid<RaftNodeMsg>>) -> HashMap<i64, Pid<RaftNodeMsg>> {
        if (id >= n) {
            nodes
        } else {
            spawn_nodes(al_wrap((id + 1)), n, vs, router, store, map_put(nodes, id, spawn_one_node(id, vs, router, store)))
        }
    }

    /// Return true when node id exists in the router and is currently alive.
    // local
    fn router_alive_p(rs: RaftRouterSt, id: i64) -> bool {
        if al_truthy(&(raftrouterst_alive(rs).get(id))) {
            raftrouterst_nodes(rs).contains_key(id)
        } else {
            None
        }
    }

    /// Find the destination of a live link; an empty group map means the cluster is not partitioned.
    // local
    fn router_destination(rs: RaftRouterSt, a: i64, b: i64) -> Option<Pid<RaftNodeMsg>> {
        if (al_truthy(&(router_alive_p(rs, a))) &&
            al_truthy(&(raftrouterst_alive(rs).get(b))) &&
            al_truthy(&({
                let groups = raftrouterst_groups(rs);
                ((groups.len() == 0) || (rw::node_group(groups, a) == rw::node_group(groups, b)))
            }))) {
            raftrouterst_nodes(rs).get(b)
        } else {
            None
        }
    }

    /// Count live voters in vs carrying one partition label.
    // local
    fn live_in_group_voters(rs: RaftRouterSt, vs: Vec<i64>, group: i64, acc: i64) -> i64 {
        if vs.is_none() {
            acc
        } else {
            let id = head(vs);
            live_in_group_voters(rs, tail(vs), group, if (al_truthy(&(router_alive_p(rs, id))) && (rw::node_group(raftrouterst_groups(rs), id) == group)) {
                al_wrap((acc + 1))
            } else {
                acc
            })
        }
    }

    /// Discovery: the highest-term live self-announced leader in voters whose component holds a majority.
    // local
    fn router_best_leader_voters(rs: RaftRouterSt, vs: Vec<i64>, best: i64, best_term: i64) -> i64 {
        if vs.is_none() {
            best
        } else {
            let id = head(vs);
            let term = al_map_get_or(raftrouterst_terms(rs), id, 0);
            if (al_truthy(&(router_alive_p(rs, id))) &&
                al_eq(al_map_get_or(raftrouterst_roles(rs), id, sym("follower")), sym("leader")) &&
                al_truthy(&(raft_majority(live_in_group_voters(rs, raftrouterst_voters(rs), rw::node_group(raftrouterst_groups(rs), id), 0), raftrouterst_voters(rs).len()))) &&
                (term > best_term)) {
                router_best_leader_voters(rs, tail(vs), id, term)
            } else {
                router_best_leader_voters(rs, tail(vs), best, best_term)
            }
        }
    }

    /// Recompute and cache the discovered majority-backed leader id after topology/role/voter changes.
    // local
    fn router_refresh_leader(rs: RaftRouterSt) -> RaftRouterSt {
        raftrouterst_with_cached_leader(rs, router_best_leader_voters(rs, raftrouterst_voters(rs), -1, -1))
    }

    /// Send an RPC on a link already checked by the router.
    // local
    // !caps: !actors
    fn deliver_rpc(p: Pid<RaftNodeMsg>, from: i64, rpc: RaftTransport) -> bool {
        {
            match rpc {
                acr_raft::RaftTransport::TransportPacked(packed) => {
                    send(p, packed);
                }
                acr_raft::RaftTransport::TransportRpc(full) => {
                    send(p, acr_raft::RaftNodeControl::NodeRpc(from, full));
                }
            }
        }
        true
    }

    /// Deliver one RPC to a node when the link is currently up.
    // local
    // !caps: !actors
    fn router_deliver(rs: RaftRouterSt, from: i64, to: i64, rpc: RaftTransport) -> bool {
        let p = router_destination(rs, from, to);
        if p.is_none() {
            None
        } else {
            deliver_rpc(p, from, rpc)
        }
    }

    /// Release a message held back for reordering (it is now delivered after a later message).
    // local
    // !caps: !actors
    fn release_held(rs: RaftRouterSt) -> RaftRouterSt {
        let held = raftrouterst_held(rs);
        if held.is_none() {
            rs
        } else {
            router_deliver(rs, raftrouterst_held_from(rs), raftrouterst_held_to(rs), held);
            raftrouterst_with_held(rs, None)
        }
    }

    /// Forward one peer RPC, applying partitions, liveness, and deterministic drop/dup/reorder chaos.
    /// Fast-paths the common zero-chaos case without modulo arithmetic or HAMT stat updates.
    // local
    // !caps: !actors
    fn router_forward(rs: RaftRouterSt, from: i64, to: i64, rpc: RaftTransport) -> RaftRouterSt {
        let p = router_destination(rs, from, to);
        if p.is_none() {
            raftrouterst_with_stat_drop(rs, al_wrap((raftrouterst_stat_drop(rs) + 1)))
        } else if ((raftrouterst_drop_every(rs) == 0) &&
            (raftrouterst_dup_every(rs) == 0) &&
            (raftrouterst_reorder_every(rs) == 0) &&
            raftrouterst_held(rs).is_none()) {
            deliver_rpc(p, from, rpc);
            raftrouterst_with_stat_fwd(rs, al_wrap((raftrouterst_stat_fwd(rs) + 1)))
        } else {
            let fwd = al_wrap((raftrouterst_stat_fwd(rs) + 1));
            let offset = raftrouterst_counter_offset(rs);
            let c = al_wrap((offset + fwd));
            if al_truthy(&(rw::chaos_hit(raftrouterst_drop_every(rs), c))) {
                set_st(rs, raftrouterst_with_counter_offset(al_wrap((offset + 1))), raftrouterst_with_stat_drop(al_wrap((raftrouterst_stat_drop(rs) + 1))))
            } else if al_truthy(&(rw::chaos_hit(raftrouterst_dup_every(rs), c))) {
                router_deliver(rs, from, to, rpc);
                router_deliver(rs, from, to, rpc);
                release_held(set_st(rs, raftrouterst_with_stat_fwd(fwd), raftrouterst_with_stat_dup(al_wrap((raftrouterst_stat_dup(rs) + 1)))))
            } else if (al_truthy(&(rw::chaos_hit(raftrouterst_reorder_every(rs), c))) &&
                raftrouterst_held(rs).is_none()) {
                set_st(rs, raftrouterst_with_counter_offset(al_wrap((offset + 1))), raftrouterst_with_stat_reord(al_wrap((raftrouterst_stat_reord(rs) + 1))), raftrouterst_with_held_from(from), raftrouterst_with_held_to(to), raftrouterst_with_held(rpc))
            } else {
                router_deliver(rs, from, to, rpc);
                release_held(raftrouterst_with_stat_fwd(rs, fwd))
            }
        }
    }

    /// Replace each listed known node's partition label.
    // local
    fn label_group(ids: Vec<i64>, label: i64, groups: HashMap<i64, i64>, nodes: HashMap<i64, Pid<RaftNodeMsg>>) -> HashMap<i64, i64> {
        if ids.is_none() {
            groups
        } else {
            let id = head(ids);
            label_group(tail(ids), label, (if nodes.contains_key(id) { map_put(groups, id, label) } else { groups }), nodes)
        }
    }

    /// Stop every replica actor in an id list.
    // local
    // !caps: !actors
    fn stop_nodes(ids: Vec<i64>, nodes: HashMap<i64, Pid<RaftNodeMsg>>) -> bool {
        if ids.is_none() {
            true
        } else {
            send(nodes.get(head(ids)), acr_raft::RaftNodeControl::NodeStop);
            stop_nodes(tail(ids), nodes)
        }
    }

    /// Forward a request to a node actor, or reply with the fallback result when it is absent.
    // local
    // !caps: !actors
    fn router_to_node(rs: RaftRouterSt, id: i64, msg: RaftNodeMsg, reply_to: Pid<RaftReplyMsg>, ref_: i64, fallback: RaftResult) -> bool {
        if raftrouterst_nodes(rs).contains_key(id) {
            send(raftrouterst_nodes(rs).get(id), msg);
        } else {
            send(reply_to, acr_raft::RaftReplyControl::RaftReply(ref_, fallback));
        }
        true
    }

    /// Spawn a new dynamic replica node id inside the router using immutable init-voters as its base config.
    // local
    // !caps: !actors
    fn router_spawn_node(rs: RaftRouterSt, id: i64) -> RaftRouterSt {
        if ((id < 0) || raftrouterst_nodes(rs).contains_key(id)) {
            rs
        } else {
            let p = spawn_one_node(id, raftrouterst_init_voters(rs), self_(), raftrouterst_store(rs));
            set_st(rs, raftrouterst_with_nodes(map_put(raftrouterst_nodes(rs), id, p)), raftrouterst_with_alive(map_put(raftrouterst_alive(rs), id, true)))
        }
    }

    /// Shut down the cluster's storage actor if one is attached.
    // local
    // !caps: !actors
    fn shutdown_store(store: Option<Pid<rs::Raftstoremsg>>) -> bool {
        if store.is_none() {
            true
        } else {
            spawn(proxy_shutdown, vec![store, self_(), 1]);
            let __xar_msg = recv_timeout(5000); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_raft::RaftRouterControl::RouterStoreDone(_, ok) => {
                            ok
                        }
                    }
                }
            }
        }
    }

    /// Transport router loop: blocks without timers, forwarding peer RPCs and serving controls.
    // local
    // !caps: !actors
    fn router_loop(rs: RaftRouterSt) -> Symbol {
        let __xar_msg = recv(); // recv-match
        if matches!(__xar_msg, acr_raft::RaftRouterControl::RouterRpc(..)) {
            let from = __xar_msg.from;
            let to = __xar_msg.to;
            let rpc = __xar_msg.rpc;
            router_loop(router_forward(rs, from, to, acr_raft::RaftTransport::TransportRpc(rpc)))
        } else if is_pair(__xar_msg) {
            let a = head(__xar_msg);
            let b = tail(__xar_msg);
            if (al_truthy(&(fixnump(a))) && al_truthy(&(fixnump(b)))) {
                router_loop(router_forward(rs, rw::packed_from(a), rw::packed_to(a), acr_raft::RaftTransport::TransportPacked(cons(a, b))))
            } else {
                router_loop(rs)
            }
        } else if matches!(__xar_msg, acr_raft::RaftRouterControl::RouterRole(..)) {
            let id = __xar_msg.id;
            let term = __xar_msg.term;
            let role = __xar_msg.role;
            router_loop(router_refresh_leader(raftrouterst_with_roles(
                raftrouterst_with_terms(rs, map_put(raftrouterst_terms(rs), id, term)),
                map_put(raftrouterst_roles(rs), id, role)
            )))
        } else if matches!(__xar_msg, acr_raft::RaftRouterControl::RouterVoters(..)) {
            let vs = __xar_msg.voters;
            router_loop(router_refresh_leader(raftrouterst_with_voters(rs, vs)))
        } else if matches!(__xar_msg, acr_raft::RaftRouterControl::RouterAttach(..)) {
            let nodes = __xar_msg.nodes;
            router_loop(raftrouterst_with_nodes(rs, nodes))
        } else if matches!(__xar_msg, acr_raft::RaftRouterControl::RouterNewRef(..)) {
            let reply_to = __xar_msg.reply_to;
            send(reply_to, acr_raft::RaftReplyControl::RaftRefReply(raftrouterst_next_ref(rs)));
            router_loop(raftrouterst_with_next_ref(rs, al_wrap((raftrouterst_next_ref(rs) + 1))))
        } else if matches!(__xar_msg, acr_raft::RaftRouterControl::RouterClient(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref__2 = __xar_msg.ref_;
            let target = __xar_msg.target;
            let req = __xar_msg.req;
            let tgt = (if (target >= 0) { target } else { raftrouterst_cached_leader(rs) });
            if al_truthy(&(router_alive_p(rs, tgt))) {
                router_to_node(rs, tgt, acr_raft::RaftNodeControl::NodeClient(reply_to, ref__2, req), reply_to, ref__2, acr_raft::RaftResult::ResNotLeader(-1));
            } else {
                send(
                    reply_to,
                    acr_raft::RaftReplyControl::RaftReply(ref__2, acr_raft::RaftResult::ResNotLeader(-1))
                );
                true;
            }
            router_loop(rs)
        } else if matches!(__xar_msg, acr_raft::RaftRouterControl::RouterInspect(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref__2 = __xar_msg.ref_;
            let id = __xar_msg.id;
            router_to_node(rs, id, acr_raft::RaftNodeControl::NodeInspect(reply_to, ref__2), reply_to, ref__2, acr_raft::RaftResult::ResState(None));
            router_loop(rs)
        } else if matches!(__xar_msg, acr_raft::RaftRouterControl::RouterNodeVoters(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref__2 = __xar_msg.ref_;
            let id = __xar_msg.id;
            router_to_node(rs, id, acr_raft::RaftNodeControl::NodeVoters(reply_to, ref__2), reply_to, ref__2, acr_raft::RaftResult::ResVoters(None));
            router_loop(rs)
        } else if matches!(__xar_msg, acr_raft::RaftRouterControl::RouterGetVoters(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref__2 = __xar_msg.ref_;
            send(
                reply_to,
                acr_raft::RaftReplyControl::RaftReply(
                    ref__2,
                    acr_raft::RaftResult::ResVoters(raftrouterst_voters(rs))
                )
            );
            router_loop(rs)
        } else if matches!(__xar_msg, acr_raft::RaftRouterControl::RouterSpawnNode(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref__2 = __xar_msg.ref_;
            let id = __xar_msg.id;
            let rs1 = router_spawn_node(rs, id);
            send(
                reply_to,
                acr_raft::RaftReplyControl::RaftReply(
                    ref__2,
                    acr_raft::RaftResult::ResBool(raftrouterst_nodes(rs1).contains_key(id))
                )
            );
            router_loop(rs1)
        } else if matches!(__xar_msg, acr_raft::RaftRouterControl::RouterLeader(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref__2 = __xar_msg.ref_;
            send(
                reply_to,
                acr_raft::RaftReplyControl::RaftReply(
                    ref__2,
                    acr_raft::RaftResult::ResLeader(raftrouterst_cached_leader(rs))
                )
            );
            router_loop(rs)
        } else if matches!(__xar_msg, acr_raft::RaftRouterControl::RouterPartition(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref__2 = __xar_msg.ref_;
            let a = __xar_msg.group_a;
            let b = __xar_msg.group_b;
            let nodes = raftrouterst_nodes(rs);
            let g = label_group(b, 1, label_group(a, 0, rw::fill_groups_ids(map_keys(nodes), 2, Map::new()), nodes), nodes);
            send(reply_to, acr_raft::RaftReplyControl::RaftReply(ref__2, acr_raft::RaftResult::ResBool(true)));
            router_loop(router_refresh_leader(raftrouterst_with_groups(rs, g)))
        } else if matches!(__xar_msg, acr_raft::RaftRouterControl::RouterHeal(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref__2 = __xar_msg.ref_;
            send(reply_to, acr_raft::RaftReplyControl::RaftReply(ref__2, acr_raft::RaftResult::ResBool(true)));
            router_loop(router_refresh_leader(raftrouterst_with_groups(rs, Map::new())))
        } else if matches!(__xar_msg, acr_raft::RaftRouterControl::RouterAlive(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref__2 = __xar_msg.ref_;
            let id = __xar_msg.id;
            let alive = __xar_msg.alive;
            if raftrouterst_nodes(rs).contains_key(id) {
                let rs1 = router_refresh_leader(raftrouterst_with_alive(rs, map_put(raftrouterst_alive(rs), id, alive)));
                send(
                    raftrouterst_nodes(rs1).get(id),
                    if al_truthy(&(alive)) {
                        acr_raft::RaftNodeControl::NodeRestart(reply_to, ref__2)
                    } else {
                        acr_raft::RaftNodeControl::NodeCrash(reply_to, ref__2)
                    }
                );
                router_loop(rs1)
            } else {
                send(reply_to, acr_raft::RaftReplyControl::RaftReply(ref__2, acr_raft::RaftResult::ResBool(None)));
                router_loop(rs)
            }
        } else if matches!(__xar_msg, acr_raft::RaftRouterControl::RouterSnapshot(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref__2 = __xar_msg.ref_;
            let lid = raftrouterst_cached_leader(rs);
            router_to_node(rs, lid, acr_raft::RaftNodeControl::NodeCompact(reply_to, ref__2), reply_to, ref__2, acr_raft::RaftResult::ResBool(None));
            router_loop(rs)
        } else if matches!(__xar_msg, acr_raft::RaftRouterControl::RouterChaos(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref__2 = __xar_msg.ref_;
            let drop_every = __xar_msg.drop_every;
            let dup_every = __xar_msg.dup_every;
            let reorder_every = __xar_msg.reorder_every;
            let rs1 = set_st(rs, raftrouterst_with_drop_every(drop_every), raftrouterst_with_dup_every(dup_every), raftrouterst_with_reorder_every(reorder_every));
            let rs2 = (if (reorder_every > 0) { rs1 } else { release_held(rs1) });
            send(reply_to, acr_raft::RaftReplyControl::RaftReply(ref__2, acr_raft::RaftResult::ResBool(true)));
            router_loop(rs2)
        } else if matches!(__xar_msg, acr_raft::RaftRouterControl::RouterStats(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref__2 = __xar_msg.ref_;
            send(
                reply_to,
                acr_raft::RaftReplyControl::RaftReply(
                    ref__2,
                    acr_raft::RaftResult::ResStats(
                        raftrouterst_stat_fwd(rs),
                        raftrouterst_stat_drop(rs),
                        raftrouterst_stat_dup(rs),
                        raftrouterst_stat_reord(rs)
                    )
                )
            );
            router_loop(rs)
        } else if matches!(__xar_msg, acr_raft::RaftRouterControl::RouterStop(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref__2 = __xar_msg.ref_;
            stop_nodes(map_keys(raftrouterst_nodes(rs)), raftrouterst_nodes(rs));
            sleep_ms(25);
            shutdown_store(raftrouterst_store(rs));
            send(reply_to, acr_raft::RaftReplyControl::RaftReply(ref__2, acr_raft::RaftResult::ResBool(true)));
            sym("stopped")
        } else {
            None
        }
    }

    /// Build the initial router state with every node alive in one component.
    // local
    fn initial_router_st(n: i64, store: Option<Pid<rs::Raftstoremsg>>) -> RaftRouterSt {
        let vs = rs::voters_init(n);
        make_raftrouterst(
            n,
            Map::new(),
            vs,
            vs,
            store,
            Map::new(),
            alive_all(0, n, Map::new()),
            Map::new(),
            Map::new(),
            -1,
            1,
            0,
            0,
            0,
            0,
            -1,
            -1,
            None,
            0,
            0,
            0,
            0
        )
    }

    /// Mark node ids [id, n) alive.
    // local
    fn alive_all(id: i64, n: i64, acc: HashMap<i64, bool>) -> HashMap<i64, bool> {
        if (id >= n) {
            acc
        } else {
            alive_all(al_wrap((id + 1)), n, map_put(acc, id, true))
        }
    }

    /// Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
    // local
    // !caps: !actors
    fn __acr_rt_pid_alive<M>(p: Pid<M>) -> bool {
        let _s = self_();
        if al_eq(p, _s) {
            true
        } else {
            pidp(p)
        }
    }

    /// Use a process-local reference on ACR; stock retains the router allocation protocol.
    // local
    // !caps: !actors
    fn new_ref(cluster: RaftCluster) -> i64 {
        let r = ref_::acr_make_ref();
        if (!r.is_none()) {
            r
        } else {
            let rt = raftcluster_router(cluster);
            if (!al_truthy(&(__acr_rt_pid_alive(rt)))) {
                -1
            } else {
                send(rt, acr_raft::RaftRouterControl::RouterNewRef(self_()));
                let __xar_msg = recv_timeout(2000); // recv-match
                match __xar_msg {
                    None => {
                        -1
                    }
                    Some(__xar_m) => {
                        match __xar_m {
                            acr_raft::RaftReplyControl::RaftRefReply(fallback) => {
                                fallback
                            }
                        }
                    }
                }
            }
        }
    }

    /// Discard queued replies to older (timed-out) requests so they never answer a later call.
    // local
    // !caps: !actors
    fn drain_stale(ref_: i64) -> bool {
        let __xar_msg = recv_timeout(0); // recv-match
        match __xar_msg {
            None => {
                true
            }
            Some(__xar_m) => {
                if (matches!(__xar_m, acr_raft::RaftReplyControl::RaftReply(..)) && (|r| (r < ref_))(__xar_m.ref_)) {
                    let r = __xar_m.ref_;
                    drain_stale(ref_)
                } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("raft-write-ok"))) &&
                    (|r| (al_truthy(&(fixnump(r))) && (r < ref_)))(tail(__xar_m))) {
                    let r = tail(__xar_m);
                    drain_stale(ref_)
                } else {
                    None
                }
            }
        }
    }

    /// Wait at most rem-ms for the reply carrying ref, probing router liveness on short slices (zero leaked monitors).
    // local
    // !caps: !actors
    fn await_reply(router: Pid<RaftRouterMsg>, ref_: i64, slice: i64, rem: i64) -> Option<RaftResult> {
        let w = (if (rem <= 0) { 0 } else { (if (rem < slice) { rem } else { slice }) });
        let got = {
            let __xar_msg = recv_timeout(w); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    if ((is_pair(__xar_m) && (head(__xar_m) == sym("raft-write-ok"))) &&
                        (|r| (al_truthy(&(fixnump(r))) && (r == ref_)))(tail(__xar_m))) {
                        let r = tail(__xar_m);
                        acr_raft::RaftResult::ResBool(true)
                    } else if (matches!(__xar_m, acr_raft::RaftReplyControl::RaftReply(..)) &&
                        (|r, res| (r == ref_))(__xar_m.ref_, __xar_m.res)) {
                        let r = __xar_m.ref_;
                        let res = __xar_m.res;
                        res
                    } else {
                        None
                    }
                }
            }
        };
        if (!got.is_none()) {
            got
        } else if (al_wrap((rem - w)) <= 0) {
            None
        } else if al_truthy(&(__acr_rt_pid_alive(router))) {
            await_reply(router, ref_, (if (slice < 250) { al_wrap((slice * 2)) } else { 500 }), al_wrap((rem - w)))
        } else {
            let __xar_msg = recv_timeout(0); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    if ((is_pair(__xar_m) && (head(__xar_m) == sym("raft-write-ok"))) &&
                        (|r| (al_truthy(&(fixnump(r))) && (r == ref_)))(tail(__xar_m))) {
                        let r = tail(__xar_m);
                        acr_raft::RaftResult::ResBool(true)
                    } else if (matches!(__xar_m, acr_raft::RaftReplyControl::RaftReply(..)) &&
                        (|r, res| (r == ref_))(__xar_m.ref_, __xar_m.res)) {
                        let r = __xar_m.ref_;
                        let res = __xar_m.res;
                        res
                    } else {
                        None
                    }
                }
            }
        }
    }

    /// Send one correlated control request to the router and await its typed result; fast-fails if router is dead.
    // local
    // !caps: !actors
    fn router_call(cluster: RaftCluster, ref_: i64, msg: RaftRouterMsg, timeout_ms: i64) -> Option<RaftResult> {
        let rt = raftcluster_router(cluster);
        if ((ref_ < 0) || (!al_truthy(&(__acr_rt_pid_alive(rt))))) {
            None
        } else {
            drain_stale(ref_);
            send(rt, msg);
            await_reply(rt, ref_, 25, (if (timeout_ms > 0) { timeout_ms } else { 0 }))
        }
    }

    /// Sleep for ms milliseconds without consuming any mailbox message.
    // local
    // !caps: !actors
    fn sleep_ms(ms: i64) -> bool {
        let __xar_msg = recv_timeout(ms); // recv-match
        match __xar_msg {
            None => {
                true
            }
            Some(__xar_m) => {
                            None
            }
        }
    }

    /// Route one client request (target -1 = discovered leader) with a strict per-attempt deadline; fast-fails if router died.
    // local
    // !caps: !actors
    fn client_call(cluster: RaftCluster, target: i64, req: RaftClientReq, budget: i64) -> Option<RaftResult> {
        let rt = raftcluster_router(cluster);
        if (!al_truthy(&(__acr_rt_pid_alive(rt)))) {
            None
        } else {
            let ref__2 = new_ref(cluster);
            if (ref__2 < 0) {
                None
            } else {
                drain_stale(ref__2);
                send(rt, acr_raft::RaftRouterControl::RouterClient(self_(), ref__2, target, req));
                let res = await_reply(rt, ref__2, 25, (if (budget > 0) { budget } else { 0 }));
                if res.is_none() {
                    None
                } else if ((budget > 20) &&
                    al_truthy(&({
                        match res {
                            acr_raft::RaftResult::ResNotLeader(_) => {
                                (target < 0)
                            }
                            acr_raft::RaftResult::ResNotReady => {
                                true
                            }
                            _ => {
                                None
                            }
                        }
                    }))) {
                    sleep_ms(15);
                    client_call(cluster, target, req, al_wrap((budget - 20)))
                } else {
                    res
                }
            }
        }
    }

    /// Extract a boolean outcome; any other result or a timeout is nil (not acknowledged).
    // local
    fn result_bool(res: Option<RaftResult>) -> bool {
        if res.is_none() {
            None
        } else {
            match res {
                acr_raft::RaftResult::ResBool(ok) => {
                    ok
                }
                _ => {
                    None
                }
            }
        }
    }

    /// Extract a read value; redirects, timeouts and other results are nil.
    // local
    fn result_val(res: Option<RaftResult>) -> Option<String> {
        if res.is_none() {
            None
        } else {
            match res {
                acr_raft::RaftResult::ResVal(v) => {
                    v
                }
                _ => {
                    None
                }
            }
        }
    }

    /// Start n autonomous replicas plus the router (in-memory) and wait (up to 3 s) for an elected leader.
    // !caps: !actors
    pub fn raft_cluster_start(n: i64) -> RaftCluster {
        if (n <= 0) {
            panic!("{}", "raft-cluster-start: n must be positive");
        } else {
            let vs = rs::voters_init(n);
            let router = spawn(router_loop, vec![initial_router_st(n, None)]);
            let nodes = spawn_nodes(0, n, vs, router, None, Map::new());
            let cluster = make_raftcluster(n, router);
            send(router, acr_raft::RaftRouterControl::RouterAttach(nodes));
            raft_await_leader(cluster, 3000);
            cluster
        }
    }

    /// Start n autonomous replicas backed by durable CRC32C WAL & disk snapshots in data-dir.
    /// Recovers term, vote, snapshot, log, and membership when restarted from an existing data-dir.
    // !caps: (!fs !actors !try)
    pub fn raft_start_persistent(n: i64, data_dir: String) -> RaftCluster {
        if (n <= 0) {
            panic!("{}", "raft-start-persistent: n must be positive");
        } else {
            let vs = rs::voters_init(n);
            let store = rs::raft_store_actor_start(data_dir);
            let router = spawn(router_loop, vec![initial_router_st(n, store)]);
            let nodes = spawn_nodes(0, n, vs, router, store, Map::new());
            let cluster = make_raftcluster(n, router);
            send(router, acr_raft::RaftRouterControl::RouterAttach(nodes));
            raft_await_leader(cluster, 3000);
            cluster
        }
    }

    /// Add voter node-id via Raft §6 single-server dynamic membership change (spawning node-id if needed).
    // !caps: !actors
    pub fn raft_add_voter(cluster: RaftCluster, node_id: i64, timeout_ms: i64) -> bool {
        if (!(al_truthy(&(result_bool(rcall(cluster, routerspawnnode, node_id)))))) {
            None
        } else {
            result_bool(client_call(cluster, -1, acr_raft::RaftClientReq::ClientWrite(vec![sym("cfg-add"), node_id.to_string(), "", ""]), timeout_ms))
        }
    }

    /// Submit an AddVoter config change directly to target-id (rejects overlapping uncommitted config changes).
    // !caps: !actors
    pub fn raft_add_voter_on(cluster: RaftCluster, target_id: i64, node_id: i64, timeout_ms: i64) -> bool {
        if (!(al_truthy(&(result_bool(rcall(cluster, routerspawnnode, node_id)))))) {
            None
        } else {
            result_bool(client_call(cluster, target_id, acr_raft::RaftClientReq::ClientWrite(vec![sym("cfg-add"), node_id.to_string(), "", ""]), timeout_ms))
        }
    }

    /// Remove voter node-id via Raft §6 single-server dynamic membership change (leader steps down on self-removal).
    // !caps: !actors
    pub fn raft_remove_voter(cluster: RaftCluster, node_id: i64, timeout_ms: i64) -> bool {
        result_bool(client_call(cluster, -1, acr_raft::RaftClientReq::ClientWrite(vec![sym("cfg-rem"), node_id.to_string(), "", ""]), timeout_ms))
    }

    /// Submit a RemoveVoter config change directly to target-id.
    // !caps: !actors
    pub fn raft_remove_voter_on(cluster: RaftCluster, target_id: i64, node_id: i64, timeout_ms: i64) -> bool {
        result_bool(client_call(cluster, target_id, acr_raft::RaftClientReq::ClientWrite(vec![sym("cfg-rem"), node_id.to_string(), "", ""]), timeout_ms))
    }

    /// Return the cluster's current active voter ID list.
    // !caps: !actors
    pub fn raft_voters(cluster: RaftCluster) -> Vec<i64> {
        rcall_as(cluster, routergetvoters, None, None, acr_raft::RaftResult::ResVoters(vs), vs)
    }

    /// Return one replica's current active voter ID list.
    // !caps: !actors
    pub fn raft_node_voters(cluster: RaftCluster, node_id: i64) -> Vec<i64> {
        rcall_as(cluster, routernodevoters, node_id(), None, acr_raft::RaftResult::ResVoters(vs), vs)
    }

    /// Linearizable put via the discovered leader; nil means not acknowledged within timeout-ms.
    // !caps: !actors
    pub fn raft_kv_put(cluster: RaftCluster, key: String, val: String, timeout_ms: i64) -> bool {
        result_bool(client_call(cluster, -1, acr_raft::RaftClientReq::ClientWrite(vec![sym("put"), key, val, ""]), timeout_ms))
    }

    /// Put submitted directly to one replica (fails on followers, stale or minority leaders).
    // !caps: !actors
    pub fn raft_kv_put_on(cluster: RaftCluster, node_id: i64, key: String, val: String, timeout_ms: i64) -> bool {
        result_bool(client_call(cluster, node_id, acr_raft::RaftClientReq::ClientWrite(vec![sym("put"), key, val, ""]), timeout_ms))
    }

    /// Linearizable ReadIndex get via the discovered leader (nil when absent or unavailable).
    // !caps: !actors
    pub fn raft_kv_get(cluster: RaftCluster, key: String, timeout_ms: i64) -> Option<String> {
        result_val(client_call(cluster, -1, acr_raft::RaftClientReq::ClientRead(key), timeout_ms))
    }

    /// ReadIndex get on one replica (nil on followers, partitioned or not-yet-ready leaders).
    // !caps: !actors
    pub fn raft_kv_get_on(cluster: RaftCluster, node_id: i64, key: String, timeout_ms: i64) -> Option<String> {
        result_val(client_call(cluster, node_id, acr_raft::RaftClientReq::ClientRead(key), timeout_ms))
    }

    /// Replicated delete via the discovered leader.
    // !caps: !actors
    pub fn raft_kv_del(cluster: RaftCluster, key: String, timeout_ms: i64) -> bool {
        result_bool(client_call(cluster, -1, acr_raft::RaftClientReq::ClientWrite(vec![sym("del"), key, "", ""]), timeout_ms))
    }

    /// Replicated delete submitted directly to one replica.
    // !caps: !actors
    pub fn raft_kv_del_on(cluster: RaftCluster, node_id: i64, key: String, timeout_ms: i64) -> bool {
        result_bool(client_call(cluster, node_id, acr_raft::RaftClientReq::ClientWrite(vec![sym("del"), key, "", ""]), timeout_ms))
    }

    /// Atomic compare-and-set through the replicated log (t only when committed and matched).
    // !caps: !actors
    pub fn raft_kv_cas(cluster: RaftCluster, key: String, expected: String, new_val: String, timeout_ms: i64) -> bool {
        result_bool(client_call(cluster, -1, acr_raft::RaftClientReq::ClientWrite(vec![sym("cas"), key, expected, new_val]), timeout_ms))
    }

    /// Atomic compare-and-set submitted directly to one replica.
    // !caps: !actors
    pub fn raft_kv_cas_on(cluster: RaftCluster, node_id: i64, key: String, expected: String, new_val: String, timeout_ms: i64) -> bool {
        result_bool(client_call(cluster, node_id, acr_raft::RaftClientReq::ClientWrite(vec![sym("cas"), key, expected, new_val]), timeout_ms))
    }

    /// Split the transport into group-a, group-b, and a third group of all unlisted nodes.
    // !caps: !actors
    pub fn raft_partition(cluster: RaftCluster, group_a: Vec<i64>, group_b: Vec<i64>) -> bool {
        result_bool(rcall(cluster, routerpartition, group_a, group_b))
    }

    /// Restore full transport connectivity.
    // !caps: !actors
    pub fn raft_heal(cluster: RaftCluster) -> bool {
        result_bool(rcall(cluster, routerheal))
    }

    /// Crash one replica: it stops participating but keeps persistent state for restart.
    // !caps: !actors
    pub fn raft_kill_node(cluster: RaftCluster, id: i64) -> bool {
        result_bool(rcall(cluster, routeralive, id, None))
    }

    /// Restart one replica; it catches up from AppendEntries or an InstallSnapshot.
    // !caps: !actors
    pub fn raft_restart_node(cluster: RaftCluster, id: i64) -> bool {
        result_bool(rcall(cluster, routeralive, id, true))
    }

    /// Enable deterministic transport chaos: drop, duplicate, or reorder every k-th peer RPC (0 = off).
    // !caps: !actors
    pub fn raft_set_chaos(cluster: RaftCluster, drop_every: i64, dup_every: i64, reorder_every: i64) -> bool {
        result_bool(rcall(cluster, routerchaos, drop_every, dup_every, reorder_every))
    }

    /// Return #(forwarded dropped duplicated reordered) peer RPC counters, or nil on timeout.
    // !caps: !actors
    pub fn raft_chaos_stats(cluster: RaftCluster) -> Option<(i64, i64, i64, i64)> {
        rcall_as(cluster, routerstats, None, None, acr_raft::RaftResult::ResStats(f, d, u, r), vec![f, d, u, r])
    }

    /// Return the discovered majority-backed leader id, or -1 while none is known.
    // !caps: !actors
    pub fn raft_leader(cluster: RaftCluster) -> i64 {
        rcall_as(cluster, routerleader, None, -1, acr_raft::RaftResult::ResLeader(id), id)
    }

    /// Poll for a majority-backed leader for up to timeout-ms, returning -1 immediately if the router stopped.
    // !caps: !actors
    pub fn raft_await_leader(cluster: RaftCluster, timeout_ms: i64) -> i64 {
        if (!al_truthy(&(__acr_rt_pid_alive(raftcluster_router(cluster))))) {
            -1
        } else {
            let lid = raft_leader(cluster);
            if ((lid >= 0) ||
                (timeout_ms <= 0) ||
                (!al_truthy(&(__acr_rt_pid_alive(raftcluster_router(cluster)))))) {
                lid
            } else {
                sleep_ms(10);
                raft_await_leader(cluster, al_wrap((timeout_ms - 10)))
            }
        }
    }

    /// Return a snapshot of one replica's Raft state (alive is nil while crashed), or nil.
    // !caps: !actors
    pub fn raft_node_state(cluster: RaftCluster, id: i64) -> Option<RaftNodeState> {
        rcall_as(cluster, routerinspect, id(), None, acr_raft::RaftResult::ResState(st), st)
    }

    /// Compact the discovered leader at lastApplied; lagging peers then receive InstallSnapshot.
    // !caps: !actors
    pub fn raft_snapshot(cluster: RaftCluster) -> bool {
        result_bool(rcall(cluster, routersnapshot))
    }

    /// Stop the router and every replica actor, consuming router's DOWN notice so follow-up calls see it dead at once.
    // !caps: !actors
    pub fn raft_cluster_stop(cluster: RaftCluster) -> bool {
        let rt = raftcluster_router(cluster);
        if (!al_truthy(&(__acr_rt_pid_alive(rt)))) {
            None
        } else {
            let ref__2 = new_ref(cluster);
            if (ref__2 < 0) {
                None
            } else {
                drain_stale(ref__2);
                monitor(rt);
                send(rt, acr_raft::RaftRouterControl::RouterStop(self_(), ref__2));
                let __xar_msg = recv_timeout(2000); // recv-match
                match __xar_msg {
                    None => {
                        None
                    }
                    Some(__xar_m) => {
                        if (matches!(__xar_m, acr_raft::RaftReplyControl::RaftReply(..)) &&
                            (|r, res| (r == ref__2))(__xar_m.ref_, __xar_m.res)) {
                            let r = __xar_m.ref_;
                            let res = __xar_m.res;
                            {
                                let __xar_msg_2 = recv_timeout(2000); // recv-match
                                match __xar_msg_2 {
                                    None => {
                                        None;
                                    }
                                    Some(__xar_m_2) => {
                                        if ((is_pair(__xar_m_2) && (head(__xar_m_2) == sym("down")) && (is_pair(tail(__xar_m_2)) && (is_pair(tail(tail(__xar_m_2))) && tail(tail(tail(__xar_m_2))).is_none()))) &&
                                            (|p| (p == rt))(head(tail(__xar_m_2)))) {
                                            let p = head(tail(__xar_m_2));
                                            true;
                                        }
                                    }
                                }
                            }
                            result_bool(res)
                        } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                            (|p| (p == rt))(head(tail(__xar_m)))) {
                            let p = head(tail(__xar_m));
                            None
                        } else {
                            None
                        }
                    }
                }
            }
        }
    }

}

