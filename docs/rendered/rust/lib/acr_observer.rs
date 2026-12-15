// [Alien pure view (rust) | 112 fns, 16 structs | 64 effectful]
// effects: spawn=3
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

pub mod acr_observer {
    // export: observer, obsopts, obsprocess, obsevent, obssummary, obssupnode, obsinternals, obscmd, obsreply, wssubcmd, obswsattach, obswsdetach, obsshutdown, obstargetdown, obsack, obsidreply, make-obsopts, obsopts-event-cap, obsopts-allow-kill, obsopts-node-name, obsopts-ws-enabled, obsopts-read-timeout-ms, observer-default-opts, observer-port, observer-ws-port, observer-pid, observer-kill-token, obsprocess-id, obsprocess-pid, obsprocess-name, obsprocess-status, obsprocess-role, obsprocess-tags, obsprocess-msg-count, obsprocess-latency-us, obsprocess-registered-ms, obsprocess-exited-ms, obsprocess-exit-reason, obsevent-seq, obsevent-ts-ms, obsevent-kind, obsevent-pid-id, obsevent-name, obsevent-detail, obsevent-latency-us, obssummary-live, obssummary-dead, obssummary-crashes, obssummary-total-registered, obssummary-total-messages, obssummary-total-events, obssummary-event-count, obssummary-event-cap, obssummary-uptime-ms, obssummary-throughput-per-sec, obssummary-supervisors, obssummary-ws-clients, obssupnode-id, obssupnode-pid, obssupnode-name, obssupnode-strategy, obssupnode-parent-id, obssupnode-children, obssupnode-restarts, obssupnode-health, obsinternals-dead-queue-len, obsinternals-sup-dead-count, obsinternals-sup-dead-queue-len, obsinternals-monitored-count, observer-start, observer-start-opts, observer-start-opts-with-token, observer-stop, observer-register, observer-unregister, observer-record-metric, observer-record-event, observer-processes, observer-process-info, observer-summary, observer-internals, observer-register-supervisor, observer-unregister-supervisor, observer-record-restart, observer-tree, observer-events, obs-json-escape, obs-html-escape

    use acr_http as http;

    use acr_ws as ws;

    use acr_supervisor as sup;

    use acr_observer_http::{queryparamres, qpmissing, qpfound, qpduplicate, parse_nonneg_i64, parse_pos_i64, const_time_eq_p, origin_loopback_syntax_p, allowed_origin_p, host_header_ok_p, parse_unique_query_param, json_str, html_escape_str, json_escape_str, bytes_to_hex};

    /// Configuration options for an ACR observer instance.
    /// allow-kill defaults to nil (fail-closed) so POST /api/kill is disabled unless explicitly opted in.
    pub struct ObsOpts {
        pub event_cap: i64,
        pub allow_kill: bool,
        pub node_name: String,
        pub ws_enabled: bool,
        pub read_timeout_ms: i64,
    }

    pub fn make_obsopts(event_cap: i64, allow_kill: bool, node_name: String, ws_enabled: bool, read_timeout_ms: i64) -> ObsOpts {
        ObsOpts { event_cap, allow_kill, node_name, ws_enabled, read_timeout_ms }
    }

    /// Canonical string identity "#<pid:<node>.<local>>" for observed actors and supervisors.
    pub type ObsPidKey = String;

    /// Control messages sent from the observer engine to a typed per-target watch/kill proxy actor.
    #[derive(Debug, Clone, PartialEq)]
    pub enum ObsProxyCmd {
        ObsProxyArm(Pid<ObsCmd>),
        ObsProxyKill,
        ObsProxyStop,
    }

    /// One-shot readiness ack sent by a newly spawned proxy once its monitor on target is installed.
    #[derive(Debug, Clone, PartialEq)]
    pub enum ObsProxyAck {
        ObsProxyReady(Pid<ObsProxyCmd>),
    }

    /// Snapshot record for a tracked actor in the observer registry.
    pub struct ObsProcess {
        pub id: i64,
        pub pid: ObsPidKey,
        pub name: String,
        pub status: Symbol,
        pub role: String,
        pub tags: Vec<String>,
        pub msg_count: i64,
        pub latency_us: i64,
        pub registered_ms: i64,
        pub exited_ms: i64,
        pub exit_reason: String,
    }

    pub fn make_obsprocess(id: i64, pid: ObsPidKey, name: String, status: Symbol, role: String, tags: Vec<String>, msg_count: i64, latency_us: i64, registered_ms: i64, exited_ms: i64, exit_reason: String) -> ObsProcess {
        ObsProcess { id, pid, name, status, role, tags, msg_count, latency_us, registered_ms, exited_ms, exit_reason }
    }

    /// Single trace or lifecycle event stored in the bounded ring buffer.
    pub struct ObsEvent {
        pub seq: i64,
        pub ts_ms: i64,
        pub kind: String,
        pub pid_id: i64,
        pub name: String,
        pub detail: String,
        pub latency_us: i64,
    }

    pub fn make_obsevent(seq: i64, ts_ms: i64, kind: String, pid_id: i64, name: String, detail: String, latency_us: i64) -> ObsEvent {
        ObsEvent { seq, ts_ms, kind, pid_id, name, detail, latency_us }
    }

    /// Aggregate runtime telemetry returned by observer-summary and GET /api/summary.
    pub struct ObsSummary {
        pub live: i64,
        pub dead: i64,
        pub crashes: i64,
        pub total_registered: i64,
        pub total_messages: i64,
        pub total_events: i64,
        pub event_count: i64,
        pub event_cap: i64,
        pub uptime_ms: i64,
        pub throughput_per_sec: i64,
        pub supervisors: i64,
        pub ws_clients: i64,
    }

    pub fn make_obssummary(live: i64, dead: i64, crashes: i64, total_registered: i64, total_messages: i64, total_events: i64, event_count: i64, event_cap: i64, uptime_ms: i64, throughput_per_sec: i64, supervisors: i64, ws_clients: i64) -> ObsSummary {
        ObsSummary { live, dead, crashes, total_registered, total_messages, total_events, event_count, event_cap, uptime_ms, throughput_per_sec, supervisors, ws_clients }
    }

    /// Tracked supervisor node in the application topology tree.
    pub struct ObsSupNode {
        pub id: i64,
        pub pid: ObsPidKey,
        pub name: String,
        pub strategy: String,
        pub parent_id: i64,
        pub children: Vec<i64>,
        pub restarts: i64,
        pub health: String,
    }

    pub fn make_obssupnode(id: i64, pid: ObsPidKey, name: String, strategy: String, parent_id: i64, children: Vec<i64>, restarts: i64, health: String) -> ObsSupNode {
        ObsSupNode { id, pid, name, strategy, parent_id, children, restarts, health }
    }

    /// Internal queue and monitor-table telemetry for verifying bounded memory invariants.
    pub struct ObsInternals {
        pub dead_queue_len: i64,
        pub sup_dead_count: i64,
        pub sup_dead_queue_len: i64,
        pub monitored_count: i64,
    }

    pub fn make_obsinternals(dead_queue_len: i64, sup_dead_count: i64, sup_dead_queue_len: i64, monitored_count: i64) -> ObsInternals {
        ObsInternals { dead_queue_len, sup_dead_count, sup_dead_queue_len, monitored_count }
    }

    /// Running observer instance handle returned by observer-start / observer-start-opts. router is the
    /// stable, crash-free forwarder that owns the engine supervisor and always targets the live engine.
    pub struct Observer {
        pub router: Pid<ObsCmd>,
        pub http_port: i64,
        pub ws_port: i64,
        pub http_srv: http::Httpserverhandle,
        pub ws_srv: Option<ws::Wsserver>,
        pub opts: ObsOpts,
        pub kill_token: String,
    }

    pub fn make_observer(router: Pid<ObsCmd>, http_port: i64, ws_port: i64, http_srv: http::Httpserverhandle, ws_srv: Option<ws::Wsserver>, opts: ObsOpts, kill_token: String) -> Observer {
        Observer { router, http_port, ws_port, http_srv, ws_srv, opts, kill_token }
    }

    /// Fixed-capacity ring buffer storing at most cap latest events keyed by (seq - 1) mod cap.
    pub struct EventRing {
        pub cap: i64,
        pub next_seq: i64,
        pub slots: HashMap<i64, ObsEvent>,
    }

    pub fn make_eventring(cap: i64, next_seq: i64, slots: HashMap<i64, ObsEvent>) -> EventRing {
        EventRing { cap, next_seq, slots }
    }

    /// Result of evicting or compacting dead process records from the bounded dead-actor FIFO queue.
    pub struct DeadQueue {
        pub procs: HashMap<i64, ObsProcess>,
        pub p2id: HashMap<ObsPidKey, i64>,
        pub head: Vec<i64>,
        pub tail: Vec<i64>,
        pub count: i64,
        pub q_len: i64,
    }

    pub fn make_deadqueue(procs: HashMap<i64, ObsProcess>, p2id: HashMap<ObsPidKey, i64>, head: Vec<i64>, tail: Vec<i64>, count: i64, q_len: i64) -> DeadQueue {
        DeadQueue { procs, p2id, head, tail, count, q_len }
    }

    /// Result of evicting or compacting dead supervisor records from the bounded supervisor FIFO queue.
    pub struct SupDeadQueue {
        pub sups: HashMap<i64, ObsSupNode>,
        pub sp2id: HashMap<ObsPidKey, i64>,
        pub head: Vec<i64>,
        pub tail: Vec<i64>,
        pub count: i64,
        pub q_len: i64,
    }

    pub fn make_supdeadqueue(sups: HashMap<i64, ObsSupNode>, sp2id: HashMap<ObsPidKey, i64>, head: Vec<i64>, tail: Vec<i64>, count: i64, q_len: i64) -> SupDeadQueue {
        SupDeadQueue { sups, sp2id, head, tail, count, q_len }
    }

    /// Internal mutable-by-recursion state owned exclusively by the observer engine actor.
    pub struct ObsState {
        pub start_ns: i64,
        pub opts: ObsOpts,
        pub http_port: i64,
        pub my_node: i64,
        pub next_id: i64,
        pub next_sup_id: i64,
        pub procs: HashMap<i64, ObsProcess>,
        pub pid_to_id: HashMap<ObsPidKey, i64>,
        pub monitored: HashMap<ObsPidKey, Pid<ObsProxyCmd>>,
        pub dead_head: Vec<i64>,
        pub dead_tail: Vec<i64>,
        pub dead_count: i64,
        pub dead_q_len: i64,
        pub max_dead: i64,
        pub sups: HashMap<i64, ObsSupNode>,
        pub sup_pid_to_id: HashMap<ObsPidKey, i64>,
        pub sup_dead_head: Vec<i64>,
        pub sup_dead_tail: Vec<i64>,
        pub sup_dead_count: i64,
        pub sup_dead_q_len: i64,
        pub max_dead_sups: i64,
        pub ring: EventRing,
        pub total_messages: i64,
        pub crashes: i64,
        pub ws_subs: HashMap<ObsPidKey, (Pid<WsSubCmd>, i64)>,
    }

    pub fn make_obsstate(start_ns: i64, opts: ObsOpts, http_port: i64, my_node: i64, next_id: i64, next_sup_id: i64, procs: HashMap<i64, ObsProcess>, pid_to_id: HashMap<ObsPidKey, i64>, monitored: HashMap<ObsPidKey, Pid<ObsProxyCmd>>, dead_head: Vec<i64>, dead_tail: Vec<i64>, dead_count: i64, dead_q_len: i64, max_dead: i64, sups: HashMap<i64, ObsSupNode>, sup_pid_to_id: HashMap<ObsPidKey, i64>, sup_dead_head: Vec<i64>, sup_dead_tail: Vec<i64>, sup_dead_count: i64, sup_dead_q_len: i64, max_dead_sups: i64, ring: EventRing, total_messages: i64, crashes: i64, ws_subs: HashMap<ObsPidKey, (Pid<WsSubCmd>, i64)>) -> ObsState {
        ObsState { start_ns, opts, http_port, my_node, next_id, next_sup_id, procs, pid_to_id, monitored, dead_head, dead_tail, dead_count, dead_q_len, max_dead, sups, sup_pid_to_id, sup_dead_head, sup_dead_tail, sup_dead_count, sup_dead_q_len, max_dead_sups, ring, total_messages, crashes, ws_subs }
    }

    /// Messages sent from the observer engine to a per-client WebSocket pusher actor.
    #[derive(Debug, Clone, PartialEq)]
    pub enum WsSubCmd {
        WsPushJson(String),
        WsSubStop,
    }

    /// Messages accepted by the observer engine actor through its router (each RPC carries a unique
    /// correlation ref). ObsEngineUp, ObsGetEngine and ObsRouterStop are answered by the router itself.
    #[derive(Debug, Clone, PartialEq)]
    pub enum ObsCmd {
        ObsSetHttpPort(Pid<ObsReply>, i64, i64),
        ObsGetHttpPort(Pid<ObsReply>, i64),
        ObsReg(Pid<ObsReply>, i64, ObsPidKey, Pid<ObsProxyCmd>, String, String, Vec<String>),
        ObsUnreg(Pid<ObsReply>, i64, ObsPidKey),
        ObsMetric(Pid<ObsReply>, i64, ObsPidKey, i64, i64),
        ObsRecordEvent(Pid<ObsReply>, i64, String, i64, String, String, i64),
        ObsGetProcesses(Pid<ObsReply>, i64),
        ObsGetProcessInfo(Pid<ObsReply>, i64, ObsPidKey),
        ObsGetSummary(Pid<ObsReply>, i64),
        ObsGetInternals(Pid<ObsReply>, i64),
        ObsRegSup(Pid<ObsReply>, i64, ObsPidKey, Pid<ObsProxyCmd>, String, String, i64, Vec<i64>, i64, String),
        ObsUnregSup(Pid<ObsReply>, i64, ObsPidKey),
        ObsRecordRestart(Pid<ObsReply>, i64, i64, String),
        ObsGetTree(Pid<ObsReply>, i64),
        ObsGetEvents(Pid<ObsReply>, i64),
        ObsGetSnapshotJson(Pid<ObsReply>, i64),
        ObsGetSummaryJson(Pid<ObsReply>, i64),
        ObsGetProcessesJson(Pid<ObsReply>, i64),
        ObsGetTreeJson(Pid<ObsReply>, i64),
        ObsGetEventsJson(Pid<ObsReply>, i64),
        ObsKillById(Pid<ObsReply>, i64, i64, String),
        ObsWsAttach(Pid<ObsReply>, i64, Pid<WsSubCmd>),
        ObsWsAck(Pid<WsSubCmd>),
        ObsWsDetach(Pid<WsSubCmd>),
        ObsShutdown(Pid<ObsReply>, i64),
        ObsEngineUp(Pid<ObsCmd>),
        ObsPushHttpPort(i64),
        ObsTargetDown(ObsPidKey, Symbol),
        ObsGetEngine(Pid<ObsReply>, i64),
        ObsRouterStop(Pid<ObsReply>, i64),
    }

    /// Correlated replies sent back from the observer engine actor to callers.
    #[derive(Debug, Clone, PartialEq)]
    pub enum ObsReply {
        ObsAck(i64, bool),
        ObsIdReply(i64, i64),
        ObsProcessesReply(i64, Vec<ObsProcess>),
        ObsProcInfoReply(i64, Option<ObsProcess>),
        ObsSummaryReply(i64, ObsSummary),
        ObsInternalsReply(i64, ObsInternals),
        ObsTreeReply(i64, Vec<ObsSupNode>),
        ObsEventsReply(i64, Vec<ObsEvent>),
        ObsJsonReply(i64, String),
        ObsKillReply(i64, i64, String),
        ObsEngineReply(i64, Pid<ObsCmd>),
    }

    /// Escape string s for safe embedding inside double-quoted RFC 8259 JSON strings.
    pub fn obs_json_escape(s: String) -> String {
        json_escape_str(s)
    }

    /// Escape HTML metacharacters (&, <, >, ", ') to prevent XSS injection.
    pub fn obs_html_escape(s: String) -> String {
        html_escape_str(s)
    }

    /// Join a list of strings with separator sep using O(n) tail recursion.
    // local
    fn join_str_loop(xs: Vec<String>, sep: String, first: bool, acc: Vec<String>) -> String {
        if xs.is_none() {
            bytes_concat(reverse(acc))
        } else {
            let next_acc = (if al_truthy(&(first)) { cons(head(xs), acc) } else { cons(head(xs), cons(sep, acc)) });
            join_str_loop(tail(xs), sep, None, next_acc)
        }
    }

    /// Join string list xs with separator sep.
    // local
    fn join_str(xs: Vec<String>, sep: String) -> String {
        join_str_loop(xs, sep, true, None)
    }

    /// Format a symbol or fallback exit reason as a lowercase string.
    // local
    fn reason_to_str(r: Symbol) -> String {
        if al_eq(r, sym("normal")) {
            "normal"
        } else if al_eq(r, sym("error")) {
            "error"
        } else if al_eq(r, sym("noproc")) {
            "noproc"
        } else if al_eq(r, sym("kill")) {
            "kill"
        } else if al_eq(r, sym("killed")) {
            "killed"
        } else if al_eq(r, sym("shutdown")) {
            "shutdown"
        } else {
            r.to_string()
        }
    }

    /// Return non-negative elapsed milliseconds since start-ns using monotonic clock.
    // local
    // !caps: !io
    fn elapsed_ms(start_ns: i64) -> i64 {
        let d = al_div((sys_time_ns() - start_ns), 1000000);
        if (d < 0) {
            0
        } else {
            d
        }
    }

    /// Generate a 32-character lowercase hexadecimal CSPRNG token (128 bits of entropy).
    // local
    // !caps: !fs-ro
    fn generate_kill_token() -> String {
        let raw = ws::acr_ws_rand_bytes(16);
        bytes_to_hex(raw)
    }

    /// Parse "#<pid:<node>.<local>>" into (node . local), or (-1 . -1) on unexpected format.
    // local
    fn parse_pid_parts(s: ObsPidKey) -> (i64, i64) {
        let n = s.len();
        if ((n < 10) ||
            (!((&s[0..6] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "#<pid:")) ||
            (!(al_at(s, al_wrap((n - 1))) == 62))) {
            cons(-1, -1)
        } else {
            let dot = string_find(s, ".", 6);
            if ((dot <= 6) || (dot >= al_wrap((n - 1)))) {
                cons(-1, -1)
            } else {
                let node_id = parse_nonneg_i64((&s[6..dot] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                let local_id = parse_nonneg_i64((&s[al_wrap((dot + 1))..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                if ((node_id < 0) || (local_id < 0)) {
                    cons(-1, -1)
                } else {
                    cons(node_id, local_id)
                }
            }
        }
    }

    /// Create an empty bounded EventRing with capacity clamped to at least 1.
    // local
    fn make_empty_ring(cap: i64) -> EventRing {
        make_eventring((if (cap < 1) { 1 } else { cap }), 1, HashMap::new())
    }

    /// Push a new event into ring, overwriting the oldest slot once capacity is reached.
    // local
    fn ring_push(ring: EventRing, ts_ms: i64, kind: String, pid_id: i64, name: String, detail: String, latency_us: i64) -> (EventRing, ObsEvent) {
        let cap = eventring_cap(ring);
        let seq = eventring_next_seq(ring);
        let slot = al_mod(al_wrap((seq - 1)), cap);
        let ev = make_obsevent(seq, ts_ms, kind, pid_id, name, detail, latency_us);
        let new_slots = map_put(eventring_slots(ring), slot, ev);
        cons(make_eventring(cap, al_wrap((seq + 1)), new_slots), ev)
    }

    /// Collect retained ring events from seq cur up to end-seq in chronological order.
    // local
    fn ring_collect_loop(slots: HashMap<i64, ObsEvent>, cap: i64, cur: i64, end_seq: i64, acc: Vec<ObsEvent>) -> Vec<ObsEvent> {
        if (cur > end_seq) {
            reverse(acc)
        } else {
            let slot = al_mod(al_wrap((cur - 1)), cap);
            if slots.contains_key(slot) {
                ring_collect_loop(slots, cap, al_wrap((cur + 1)), end_seq, cons(slots.get(slot), acc))
            } else {
                ring_collect_loop(slots, cap, al_wrap((cur + 1)), end_seq, acc)
            }
        }
    }

    /// Return all retained events in chronological order (oldest retained to newest).
    // local
    fn ring_to_list(ring: EventRing) -> Vec<ObsEvent> {
        let cap = eventring_cap(ring);
        let total = al_wrap((eventring_next_seq(ring) - 1));
        let cnt = (if (total < cap) { total } else { cap });
        let start_seq = al_wrap((al_wrap((total - cnt)) + 1));
        if (cnt <= 0) {
            None
        } else {
            ring_collect_loop(eventring_slots(ring), cap, start_seq, total, None)
        }
    }

    /// Return the current number of events stored in ring (<= cap).
    // local
    fn ring_count(ring: EventRing) -> i64 {
        let total = al_wrap((eventring_next_seq(ring) - 1));
        let cap = eventring_cap(ring);
        if (total < cap) {
            total
        } else {
            cap
        }
    }

    /// Filter dead-queue IDs to only those still retained as non-alive in procs, preserving FIFO order.
    // local
    fn filter_live_dead_ids(procs: HashMap<i64, ObsProcess>, xs: Vec<i64>, acc: Vec<i64>, cnt: i64) -> (Vec<i64>, i64) {
        if xs.is_none() {
            cons(reverse(acc), cnt)
        } else {
            let id = head(xs);
            if (procs.contains_key(id) && (!(al_eq(obsprocess_status(procs.get(id)), sym("alive"))))) {
                filter_live_dead_ids(procs, tail(xs), cons(id, acc), al_wrap((cnt + 1)))
            } else {
                filter_live_dead_ids(procs, tail(xs), acc, cnt)
            }
        }
    }

    /// Compact dead-queue FIFO lists when stale unregistered IDs exceed 2 * max-dead or dead-count reaches 0.
    // local
    fn compact_dead_queue(procs: HashMap<i64, ObsProcess>, p2id: HashMap<ObsPidKey, i64>, head_2: Vec<i64>, tail_2: Vec<i64>, cnt: i64, q_len: i64, max_dead: i64) -> DeadQueue {
        if (cnt <= 0) {
            make_deadqueue(procs, p2id, None, None, 0, 0)
        } else if (q_len <= al_wrap((2 * max_dead))) {
            make_deadqueue(procs, p2id, head_2, tail_2, cnt, q_len)
        } else {
            let ordered = append(head_2, reverse(tail_2));
            let kept = filter_live_dead_ids(procs, ordered, None, 0);
            make_deadqueue(procs, p2id, head(kept), None, tail(kept), tail(kept))
        }
    }

    /// Evict oldest dead process records from the FIFO dead queue until dead-count <= max-dead, then compact.
    // local
    fn evict_dead_loop(procs: HashMap<i64, ObsProcess>, p2id: HashMap<ObsPidKey, i64>, head_2: Vec<i64>, tail_2: Vec<i64>, cnt: i64, q_len: i64, max_dead: i64) -> DeadQueue {
        if (cnt <= max_dead) {
            compact_dead_queue(procs, p2id, head_2, tail_2, cnt, q_len, max_dead)
        } else if (!head_2.is_none()) {
            let id = head(head_2);
            let rest = tail(head_2);
            let q1 = (if (q_len > 0) { al_wrap((q_len - 1)) } else { 0 });
            if (procs.contains_key(id) && (!(al_eq(obsprocess_status(procs.get(id)), sym("alive"))))) {
                let p = procs.get(id);
                let pid = obsprocess_pid(p);
                let procs1 = map_del(procs, id);
                let p2id1 = (if (p2id.contains_key(pid) && (p2id.get(pid) == id)) { map_del(p2id, pid) } else { p2id });
                evict_dead_loop(procs1, p2id1, rest, tail_2, al_wrap((cnt - 1)), q1, max_dead)
            } else {
                evict_dead_loop(procs, p2id, rest, tail_2, cnt, q1, max_dead)
            }
        } else if (!tail_2.is_none()) {
            evict_dead_loop(procs, p2id, reverse(tail_2), None, cnt, q_len, max_dead)
        } else {
            make_deadqueue(procs, p2id, None, None, 0, 0)
        }
    }

    /// Filter supervisor dead-queue IDs to only those still retained as "dead" in sups, preserving FIFO order.
    // local
    fn filter_live_dead_sup_ids(sups: HashMap<i64, ObsSupNode>, xs: Vec<i64>, acc: Vec<i64>, cnt: i64) -> (Vec<i64>, i64) {
        if xs.is_none() {
            cons(reverse(acc), cnt)
        } else {
            let sid = head(xs);
            if (sups.contains_key(sid) && (obssupnode_health(sups.get(sid)) == "dead")) {
                filter_live_dead_sup_ids(sups, tail(xs), cons(sid, acc), al_wrap((cnt + 1)))
            } else {
                filter_live_dead_sup_ids(sups, tail(xs), acc, cnt)
            }
        }
    }

    /// Compact dead-supervisor FIFO lists when stale unregistered IDs exceed 2 * max-dead-sups or count reaches 0.
    // local
    fn compact_dead_sup_queue(sups: HashMap<i64, ObsSupNode>, sp2id: HashMap<ObsPidKey, i64>, head_2: Vec<i64>, tail_2: Vec<i64>, cnt: i64, q_len: i64, max_dead: i64) -> SupDeadQueue {
        if (cnt <= 0) {
            make_supdeadqueue(sups, sp2id, None, None, 0, 0)
        } else if (q_len <= al_wrap((2 * max_dead))) {
            make_supdeadqueue(sups, sp2id, head_2, tail_2, cnt, q_len)
        } else {
            let ordered = append(head_2, reverse(tail_2));
            let kept = filter_live_dead_sup_ids(sups, ordered, None, 0);
            make_supdeadqueue(sups, sp2id, head(kept), None, tail(kept), tail(kept))
        }
    }

    /// Evict oldest dead supervisor records from the FIFO dead queue until sup-dead-count <= max-dead-sups.
    // local
    fn evict_dead_sups_loop(sups: HashMap<i64, ObsSupNode>, sp2id: HashMap<ObsPidKey, i64>, head_2: Vec<i64>, tail_2: Vec<i64>, cnt: i64, q_len: i64, max_dead: i64) -> SupDeadQueue {
        if (cnt <= max_dead) {
            compact_dead_sup_queue(sups, sp2id, head_2, tail_2, cnt, q_len, max_dead)
        } else if (!head_2.is_none()) {
            let sid = head(head_2);
            let rest = tail(head_2);
            let q1 = (if (q_len > 0) { al_wrap((q_len - 1)) } else { 0 });
            if (sups.contains_key(sid) && (obssupnode_health(sups.get(sid)) == "dead")) {
                let sn = sups.get(sid);
                let spid = obssupnode_pid(sn);
                let sups1 = map_del(sups, sid);
                let sp2id1 = if (sp2id.contains_key(spid) && (sp2id.get(spid) == sid)) {
                    map_del(sp2id, spid)
                } else {
                    sp2id
                };
                evict_dead_sups_loop(sups1, sp2id1, rest, tail_2, al_wrap((cnt - 1)), q1, max_dead)
            } else {
                evict_dead_sups_loop(sups, sp2id, rest, tail_2, cnt, q1, max_dead)
            }
        } else if (!tail_2.is_none()) {
            evict_dead_sups_loop(sups, sp2id, reverse(tail_2), None, cnt, q_len, max_dead)
        } else {
            make_supdeadqueue(sups, sp2id, None, None, 0, 0)
        }
    }

    /// Split a list of i64 keys into two halves for tail-recursive merge sort.
    // local
    fn split_i64_list(xs: Vec<i64>, a: Vec<i64>, b: Vec<i64>) -> (Vec<i64>, Vec<i64>) {
        if xs.is_none() {
            cons(a, b)
        } else {
            split_i64_list(tail(xs), b, cons(head(xs), a))
        }
    }

    /// Merge two ascending lists of i64 into ascending order using tail recursion.
    // local
    fn merge_i64_lists(a: Vec<i64>, b: Vec<i64>, acc: Vec<i64>) -> Vec<i64> {
        if a.is_none() {
            append(reverse(acc), b)
        } else if b.is_none() {
            append(reverse(acc), a)
        } else if (head(a) <= head(b)) {
            merge_i64_lists(tail(a), b, cons(head(a), acc))
        } else {
            merge_i64_lists(a, tail(b), cons(head(b), acc))
        }
    }

    /// Sort a list of i64 IDs in ascending order in O(k log k) time independent of historical ID churn.
    // local
    fn sort_i64_list(xs: Vec<i64>) -> Vec<i64> {
        if (xs.is_none() || tail(xs).is_none()) {
            xs
        } else {
            let halves = split_i64_list(xs, None, None);
            merge_i64_lists(sort_i64_list(head(halves)), sort_i64_list(tail(halves)), None)
        }
    }

    /// Collect processes for sorted ascending IDs from procs map.
    // local
    fn collect_procs_by_ids(procs: HashMap<i64, ObsProcess>, ids: Vec<i64>, acc: Vec<ObsProcess>) -> Vec<ObsProcess> {
        if ids.is_none() {
            reverse(acc)
        } else if procs.contains_key(head(ids)) {
            collect_procs_by_ids(procs, tail(ids), cons(procs.get(head(ids)), acc))
        } else {
            collect_procs_by_ids(procs, tail(ids), acc)
        }
    }

    /// Return all tracked processes ordered by registration ID.
    // local
    fn state_processes(st: ObsState) -> Vec<ObsProcess> {
        let procs = obsstate_procs(st);
        collect_procs_by_ids(procs, sort_i64_list(map_keys(procs)), None)
    }

    /// Collect supervisor nodes for sorted ascending IDs from sups map.
    // local
    fn collect_sups_by_ids(sups: HashMap<i64, ObsSupNode>, ids: Vec<i64>, acc: Vec<ObsSupNode>) -> Vec<ObsSupNode> {
        if ids.is_none() {
            reverse(acc)
        } else if sups.contains_key(head(ids)) {
            collect_sups_by_ids(sups, tail(ids), cons(sups.get(head(ids)), acc))
        } else {
            collect_sups_by_ids(sups, tail(ids), acc)
        }
    }

    /// Return all tracked supervisor nodes ordered by registration ID.
    // local
    fn state_supervisors(st: ObsState) -> Vec<ObsSupNode> {
        let sups = obsstate_sups(st);
        collect_sups_by_ids(sups, sort_i64_list(map_keys(sups)), None)
    }

    /// Count live and dead processes in procs list as (live . dead).
    // local
    fn count_status_loop(ps: Vec<ObsProcess>, live: i64, dead: i64) -> (i64, i64) {
        if ps.is_none() {
            cons(live, dead)
        } else if al_eq(obsprocess_status(head(ps)), sym("alive")) {
            count_status_loop(tail(ps), al_wrap((live + 1)), dead)
        } else {
            count_status_loop(tail(ps), live, al_wrap((dead + 1)))
        }
    }

    /// Compute an ObsSummary snapshot from current engine state and monotonic elapsed time.
    // local
    fn compute_summary(st: ObsState, now_ms: i64) -> ObsSummary {
        let ps = state_processes(st);
        let ld = count_status_loop(ps, 0, 0);
        let live = head(ld);
        let dead = tail(ld);
        let ring = obsstate_ring(st);
        let total_ev = al_wrap((eventring_next_seq(ring) - 1));
        let ev_cnt = ring_count(ring);
        let ev_cap = eventring_cap(ring);
        let total_msgs = obsstate_total_messages(st);
        let tput = (if (now_ms > 0) { al_div((total_msgs * 1000), now_ms) } else { 0 });
        let sup_cnt = obsstate_sups(st).len();
        let ws_cnt = obsstate_ws_subs(st).len();
        make_obssummary(
            live,
            dead,
            obsstate_crashes(st),
            al_wrap((live + dead)),
            total_msgs,
            total_ev,
            ev_cnt,
            ev_cap,
            now_ms,
            tput,
            sup_cnt,
            ws_cnt
        )
    }

    /// Serialize a list of strings as a JSON string array.
    // local
    fn json_str_list_loop(xs: Vec<String>, acc: Vec<String>) -> String {
        if xs.is_none() {
            concat("[", join_str(reverse(acc), ","), "]")
        } else {
            json_str_list_loop(tail(xs), cons(json_str(head(xs)), acc))
        }
    }

    /// Build static JSON field prefixes; values must already be JSON-encoded expressions.
    // macro
    pub fn obs_json_object(fields: Val) -> Val {
        let parts = (|loop_, remaining, prefix, acc| {
            if remaining.is_none() {
                reverse(cons("}", acc))
            } else {
                let field = head(remaining);
                loop_(loop_, tail(remaining), ",", cons(head(tail(field)), cons(concat(prefix, "\"", head(field), "\":"), acc)))
            }
        });
        if fields.is_none() {
            "{}"
        } else {
            vec![sym("bytes-concat"), vec![sym("list"), unquote_splicing(parts(parts, fields, "{", None))]]
        }
    }

    /// Serialize an ObsSummary record into a JSON object string.
    // local
    fn summary_to_json(s: ObsSummary, node_name: String, allow_kill: bool) -> String {
        obs_json_object("node"(json_str(node_name)), "live"(obssummary_live(s).to_string()), "dead"(obssummary_dead(s).to_string()), "crashes"(obssummary_crashes(s).to_string()), "total_registered"(obssummary_total_registered(s).to_string()), "total_messages"(obssummary_total_messages(s).to_string()), "total_events"(obssummary_total_events(s).to_string()), "event_count"(obssummary_event_count(s).to_string()), "event_cap"(obssummary_event_cap(s).to_string()), "uptime_ms"(obssummary_uptime_ms(s).to_string()), "throughput_per_sec"(obssummary_throughput_per_sec(s).to_string()), "supervisors"(obssummary_supervisors(s).to_string()), "ws_clients"(obssummary_ws_clients(s).to_string()), "allow_kill"((if al_truthy(&(allow_kill)) { "true" } else { "false" })))
    }

    /// Serialize one ObsProcess record into a JSON object string with live uptime calculation.
    // local
    fn process_to_json(p: ObsProcess, now_ms: i64) -> String {
        let alive_p = al_eq(obsprocess_status(p), sym("alive"));
        let end_ms = (if al_truthy(&(alive_p)) { now_ms } else { obsprocess_exited_ms(p) });
        let up0 = al_wrap((end_ms - obsprocess_registered_ms(p)));
        let up_ms = (if (up0 < 0) { 0 } else { up0 });
        obs_json_object("id"(obsprocess_id(p).to_string()), "pid"(json_str(concat("pid#", obsprocess_id(p).to_string()))), "name"(json_str(obsprocess_name(p))), "status"(json_str((if al_truthy(&(alive_p)) { "alive" } else { "dead" }))), "role"(json_str(obsprocess_role(p))), "tags"(json_str_list_loop(obsprocess_tags(p), None)), "msg_count"(obsprocess_msg_count(p).to_string()), "latency_us"(obsprocess_latency_us(p).to_string()), "uptime_ms"(up_ms.to_string()), "registered_ms"(obsprocess_registered_ms(p).to_string()), "exited_ms"(obsprocess_exited_ms(p).to_string()), "exit_reason"(json_str(obsprocess_exit_reason(p))))
    }

    /// Serialize a list of ObsProcess records into a JSON array string.
    // local
    fn processes_to_json_loop(ps: Vec<ObsProcess>, now_ms: i64, acc: Vec<String>) -> String {
        if ps.is_none() {
            concat("[", join_str(reverse(acc), ","), "]")
        } else {
            processes_to_json_loop(tail(ps), now_ms, cons(process_to_json(head(ps), now_ms), acc))
        }
    }

    /// Serialize one ObsEvent record into a JSON object string.
    // local
    fn event_to_json(ev: ObsEvent) -> String {
        obs_json_object("seq"(obsevent_seq(ev).to_string()), "ts_ms"(obsevent_ts_ms(ev).to_string()), "kind"(json_str(obsevent_kind(ev))), "pid_id"(obsevent_pid_id(ev).to_string()), "name"(json_str(obsevent_name(ev))), "detail"(json_str(obsevent_detail(ev))), "latency_us"(obsevent_latency_us(ev).to_string()))
    }

    /// Serialize a list of ObsEvent records into a JSON array string.
    // local
    fn events_to_json_loop(evs: Vec<ObsEvent>, acc: Vec<String>) -> String {
        if evs.is_none() {
            concat("[", join_str(reverse(acc), ","), "]")
        } else {
            events_to_json_loop(tail(evs), cons(event_to_json(head(evs)), acc))
        }
    }

    /// Serialize child process references for a supervisor node as JSON objects.
    // local
    fn sup_child_procs_json(child_ids: Vec<i64>, procs: HashMap<i64, ObsProcess>, acc: Vec<String>) -> String {
        if child_ids.is_none() {
            concat("[", join_str(reverse(acc), ","), "]")
        } else {
            let cid = head(child_ids);
            let item = if procs.contains_key(cid) {
                {
                    let p = procs.get(cid);
                    bytes_concat(
                        vec![
                            "{\"id\":",
                            cid.to_string(),
                            ",\"name\":",
                            json_str(obsprocess_name(p)),
                            ",\"status\":",
                            json_str((if al_eq(obsprocess_status(p), sym("alive")) { "alive" } else { "dead" })),
                            ",\"role\":",
                            json_str(obsprocess_role(p)),
                            "}"
                        ]
                    )
                }
            } else {
                bytes_concat(
                    vec![
                        "{\"id\":",
                        cid.to_string(),
                        ",\"name\":",
                        json_str(concat("actor#", cid.to_string())),
                        ",\"status\":\"unknown\",\"role\":\"actor\"}"
                    ]
                )
            };
            sup_child_procs_json(tail(child_ids), procs, cons(item, acc))
        }
    }

    /// Filter supervisor nodes whose parent-id equals target-parent.
    // local
    fn filter_child_sups(nodes: Vec<ObsSupNode>, target_parent: i64, acc: Vec<ObsSupNode>) -> Vec<ObsSupNode> {
        if nodes.is_none() {
            reverse(acc)
        } else {
            let n = head(nodes);
            if (obssupnode_parent_id(n) == target_parent) {
                filter_child_sups(tail(nodes), target_parent, cons(n, acc))
            } else {
                filter_child_sups(tail(nodes), target_parent, acc)
            }
        }
    }

    /// Serialize one supervisor node and its nested sub-supervisors (bounded depth for cycle safety).
    // local
    fn sup_node_to_json(node: ObsSupNode, all_sups: Vec<ObsSupNode>, procs: HashMap<i64, ObsProcess>, depth: i64) -> String {
        let sub_sups = (if (depth <= 0) { None } else { filter_child_sups(all_sups, obssupnode_id(node), None) });
        let sub_json = sup_list_to_json(sub_sups, all_sups, procs, al_wrap((depth - 1)), None);
        bytes_concat(
            vec![
                "{\"id\":",
                obssupnode_id(node).to_string(),
                ",\"pid\":",
                json_str(concat("sup#", obssupnode_id(node).to_string())),
                ",\"name\":",
                json_str(obssupnode_name(node)),
                ",\"strategy\":",
                json_str(obssupnode_strategy(node)),
                ",\"parent_id\":",
                obssupnode_parent_id(node).to_string(),
                ",\"restarts\":",
                obssupnode_restarts(node).to_string(),
                ",\"health\":",
                json_str(obssupnode_health(node)),
                ",\"children\":",
                sup_child_procs_json(obssupnode_children(node), procs, None),
                ",\"sub_supervisors\":",
                sub_json,
                "}"
            ]
        )
    }

    /// Serialize a list of supervisor nodes into a JSON array string.
    // local
    fn sup_list_to_json(nodes: Vec<ObsSupNode>, all_sups: Vec<ObsSupNode>, procs: HashMap<i64, ObsProcess>, depth: i64, acc: Vec<String>) -> String {
        if nodes.is_none() {
            concat("[", join_str(reverse(acc), ","), "]")
        } else {
            sup_list_to_json(tail(nodes), all_sups, procs, depth, cons(sup_node_to_json(head(nodes), all_sups, procs, depth), acc))
        }
    }

    /// Serialize the full supervisor topology starting from root supervisors (parent-id == 0).
    // local
    fn tree_to_json(st: ObsState) -> String {
        let all_sups = state_supervisors(st);
        let roots = filter_child_sups(all_sups, 0, None);
        sup_list_to_json(roots, all_sups, obsstate_procs(st), 16, None)
    }

    /// Serialize a full live snapshot JSON object for WebSocket initial sync and dashboard refresh.
    // local
    fn snapshot_to_json(st: ObsState, now_ms: i64) -> String {
        let opts = obsstate_opts(st);
        let sum_2 = compute_summary(st, now_ms);
        let ps = state_processes(st);
        let evs = ring_to_list(obsstate_ring(st));
        bytes_concat(
            vec![
                "{\"type\":\"snapshot\",\"summary\":",
                summary_to_json(sum_2, obsopts_node_name(opts), obsopts_allow_kill(opts)),
                ",\"processes\":",
                processes_to_json_loop(ps, now_ms, None),
                ",\"tree\":",
                tree_to_json(st),
                ",\"events\":",
                events_to_json_loop(evs, None),
                "}"
            ]
        )
    }

    /// Safely send a command to a WS pusher actor, catching mailbox-full errors without crashing engine.
    // local
    // !caps: (!actors !try)
    fn try_send_ws(sub: Pid<WsSubCmd>, msg: WsSubCmd) -> bool {
        let r = xa_try(
            (|| -> bool {
                send(sub, msg);
                true
            })
        );
        (vecp(r) && al_eq(al_at(r, 0), sym("ok")))
    }

    /// Safely send a reply to an RPC caller without letting a full caller mailbox crash the engine.
    // local
    // !caps: (!actors !try)
    fn try_send_reply(reply_to: Pid<ObsReply>, rep: ObsReply) -> bool {
        let r = xa_try(
            (|| -> bool {
                send(reply_to, rep);
                true
            })
        );
        (vecp(r) && al_eq(al_at(r, 0), sym("ok")))
    }

    /// Safely send a command to the observer engine actor, returning nil if send raises.
    // local
    // !caps: (!actors !try)
    fn try_send_engine(engine: Pid<ObsCmd>, cmd: ObsCmd) -> bool {
        let r = xa_try(
            (|| -> bool {
                send(engine, cmd);
                true
            })
        );
        (vecp(r) && al_eq(al_at(r, 0), sym("ok")))
    }

    /// Non-blocking bounded broadcast to WS subscribers: drops past 64 in-flight and auto-detaches failed sends.
    // local
    // !caps: (!actors !try)
    fn ws_broadcast_loop(keys: Vec<ObsPidKey>, subs: HashMap<ObsPidKey, (Pid<WsSubCmd>, i64)>, payload: String) -> HashMap<ObsPidKey, (Pid<WsSubCmd>, i64)> {
        if keys.is_none() {
            subs
        } else {
            let k = head(keys);
            if (!subs.contains_key(k)) {
                ws_broadcast_loop(tail(keys), subs, payload)
            } else {
                let ent = subs.get(k);
                let sub = head(ent);
                let inflight = tail(ent);
                if (inflight >= 64) {
                    ws_broadcast_loop(tail(keys), subs, payload)
                } else if al_truthy(&(try_send_ws(sub, acr_observer::WsSubCmd::WsPushJson(payload)))) {
                    ws_broadcast_loop(tail(keys), map_put(subs, k, cons(sub, al_wrap((inflight + 1)))), payload)
                } else {
                    ws_broadcast_loop(tail(keys), map_del(subs, k), payload)
                }
            }
        }
    }

    /// Broadcast a newly recorded event to all WS clients, returning the updated subscriber map.
    // local
    // !caps: (!actors !try)
    fn broadcast_event(st: ObsState, ev: ObsEvent) -> ObsState {
        let subs = obsstate_ws_subs(st);
        if (subs.len() == 0) {
            st
        } else {
            let subs1 = ws_broadcast_loop(map_keys(subs), subs, concat("{\"type\":\"event\",\"event\":", event_to_json(ev), "}"));
            obsstate_with_ws_subs(st, subs1)
        }
    }

    /// Send WsSubStop to all attached WebSocket subscriber actors during observer shutdown.
    // local
    // !caps: (!actors !try)
    fn ws_stop_all_loop(keys: Vec<ObsPidKey>, subs: HashMap<ObsPidKey, (Pid<WsSubCmd>, i64)>) -> bool {
        if keys.is_none() {
            true
        } else {
            if subs.contains_key(head(keys)) {
                try_send_ws(head(subs.get(head(keys))), acr_observer::WsSubCmd::WsSubStop);
            }
            ws_stop_all_loop(tail(keys), subs)
        }
    }

    /// Safely send a control message to a per-target watch/kill proxy actor without crashing the engine.
    // local
    // !caps: (!actors !try)
    fn try_send_proxy(px: Pid<ObsProxyCmd>, cmd: ObsProxyCmd) -> bool {
        let r = xa_try(
            (|| -> bool {
                send(px, cmd);
                true
            })
        );
        (vecp(r) && al_eq(al_at(r, 0), sym("ok")))
    }

    /// Active typed watcher/kill proxy loop: relays target DOWN/exit notices to engine and 'kill on request.
    // local
    // !caps: !actors
    fn obs_proxy_armed<M>(target: Pid<M>, engine: Pid<ObsCmd>, key: ObsPidKey, mref: i64) -> Symbol {
        let __xar_msg = recv(); // recv-match
        if matches!(__xar_msg, acr_observer::ObsProxyCmd::ObsProxyKill) {
            sup::exit_actor(target, sym("kill"));
            obs_proxy_armed(target, engine, key, mref)
        } else if matches!(__xar_msg, acr_observer::ObsProxyCmd::ObsProxyStop) {
            if (mref > 0) {
                __acr_rt_demonitor(mref);
            }
            sym("stopped")
        } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|p, reason| ((p == target) && symbolp(reason)))(head(tail(__xar_msg)), head(tail(tail(__xar_msg))))) {
            let p = head(tail(__xar_msg));
            let reason = head(tail(tail(__xar_msg)));
            send(engine, acr_observer::ObsCmd::ObsTargetDown(key, reason));
            sym("target-down")
        } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("exit")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|p, reason| ((p == target) && symbolp(reason)))(head(tail(__xar_msg)), head(tail(tail(__xar_msg))))) {
            let p = head(tail(__xar_msg));
            let reason = head(tail(tail(__xar_msg)));
            send(engine, acr_observer::ObsCmd::ObsTargetDown(key, reason));
            sym("target-down")
        } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym(":down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && (is_pair(tail(tail(tail(__xar_msg)))) && tail(tail(tail(tail(__xar_msg)))).is_none())))) &&
            (|_ref, p, reason| ((p == target) && symbolp(reason)))(head(tail(__xar_msg)), head(tail(tail(__xar_msg))), head(tail(tail(tail(__xar_msg)))))) {
            let _ref = head(tail(__xar_msg));
            let p = head(tail(tail(__xar_msg)));
            let reason = head(tail(tail(tail(__xar_msg))));
            send(engine, acr_observer::ObsCmd::ObsTargetDown(key, reason));
            sym("target-down")
        } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|p| (p == engine))(head(tail(__xar_msg)))) {
            let p = head(tail(__xar_msg));
            if (mref > 0) {
                __acr_rt_demonitor(mref);
            }
            sym("engine-down")
        } else {
            None
        }
    }

    /// Spawn a typed watcher/kill proxy for caller actor target: installs (monitor target) synchronously before
    /// returning (preventing 'noproc races on fast exits), then waits selectively for ObsProxyArm/ObsProxyStop so
    /// any early 'down notice stays queued in the proxy until the engine commits registration.
    // local
    // !caps: !actors
    fn spawn_target_proxy<M>(target: Pid<M>, router: Pid<ObsCmd>, key: ObsPidKey) -> Pid<ObsProxyCmd> {
        let caller: Pid<ObsProxyAck> = self_();
        let px: Pid<ObsProxyCmd> = spawn(
            (|| -> Symbol {
                let mr = monitor(target);
                monitor(router);
                send(caller, acr_observer::ObsProxyAck::ObsProxyReady(self_()));
                let mref = (if numberp(mr) { al_wrap((mr + 0)) } else { 0 });
                let __xar_msg = recv(); // recv-match
                if matches!(__xar_msg, acr_observer::ObsProxyCmd::ObsProxyArm(..)) {
                    let engine = __xar_msg.engine;
                    monitor(engine);
                    obs_proxy_armed(target, engine, key, mref)
                } else if matches!(__xar_msg, acr_observer::ObsProxyCmd::ObsProxyStop) {
                    if (mref > 0) {
                        __acr_rt_demonitor(mref);
                    }
                    sym("stopped")
                } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
                    (|p| (p == router))(head(tail(__xar_msg)))) {
                    let p = head(tail(__xar_msg));
                    if (mref > 0) {
                        __acr_rt_demonitor(mref);
                    }
                    sym("router-down")
                } else {
                    None
                }
            }),
            None
        );
        let __xar_msg = recv_timeout(5000); // recv-match
        match __xar_msg {
            None => {
                px
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_observer::ObsProxyAck::ObsProxyReady(p) if (p == px) => {
                        px
                    }
                    _ => None
                }
            }
        }
    }

    /// Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_demonitor) ref).
    /// Calls (self) so stock -O2 leaf inlining never eliminates the direct call site.
    // local
    // !caps: !actors
    fn __acr_rt_demonitor(ref_: i64) -> bool {
        let _s = self_();
        if al_truthy(&(pidp(_s))) {
            (ref_ >= 0)
        } else {
            None
        }
    }

    /// Return t iff target is still referenced by processes, supervisors, or active WS subscribers.
    // local
    fn target_still_tracked_p(st: ObsState, target: ObsPidKey) -> bool {
        (
            obsstate_pid_to_id(st).contains_key(target) ||
            (obsstate_sup_pid_to_id(st).contains_key(target) || obsstate_ws_subs(st).contains_key(target))
        )
    }

    /// Install at most one active watch proxy for target; duplicate proxies are stopped immediately without monitoring.
    // local
    // !caps: (!actors !try)
    fn ensure_monitored(mon: HashMap<ObsPidKey, Pid<ObsProxyCmd>>, target: ObsPidKey, proxy: Pid<ObsProxyCmd>, engine: Pid<ObsCmd>) -> HashMap<ObsPidKey, Pid<ObsProxyCmd>> {
        if mon.contains_key(target) {
            try_send_proxy(proxy, acr_observer::ObsProxyCmd::ObsProxyStop);
            mon
        } else {
            try_send_proxy(proxy, acr_observer::ObsProxyCmd::ObsProxyArm(engine));
            map_put(mon, target, proxy)
        }
    }

    /// Release the watch proxy for target cleanly (stops the proxy and removes its map entry).
    // local
    // !caps: (!actors !try)
    fn unwatch_target(mon: HashMap<ObsPidKey, Pid<ObsProxyCmd>>, target: ObsPidKey) -> HashMap<ObsPidKey, Pid<ObsProxyCmd>> {
        if (!mon.contains_key(target)) {
            mon
        } else {
            try_send_proxy(mon.get(target), acr_observer::ObsProxyCmd::ObsProxyStop);
            map_del(mon, target)
        }
    }

    /// Stop all active watch proxies on observer engine shutdown.
    // local
    // !caps: (!actors !try)
    fn unwatch_all_loop(ks: Vec<ObsPidKey>, mon: HashMap<ObsPidKey, Pid<ObsProxyCmd>>) -> bool {
        if ks.is_none() {
            true
        } else {
            if mon.contains_key(head(ks)) {
                try_send_proxy(mon.get(head(ks)), acr_observer::ObsProxyCmd::ObsProxyStop);
            }
            unwatch_all_loop(tail(ks), mon)
        }
    }

    /// Handle a local/proxy/remote DOWN or exit notice for actors, supervisors, or WS subs.
    // local
    // !caps: (!io !actors !try)
    fn handle_down_notice(st: ObsState, dead_pid: ObsPidKey, reason: Symbol) -> ObsState {
        let now_ms = elapsed_ms(obsstate_start_ns(st));
        let rstr = reason_to_str(reason);
        let is_crash = ((!(al_eq(reason, sym("normal")))) && (!(al_eq(reason, sym("shutdown")))));
        let mon0 = obsstate_monitored(st);
        let mon1 = unwatch_target(mon0, dead_pid);
        let subs0 = obsstate_ws_subs(st);
        let subs1 = (if subs0.contains_key(dead_pid) { map_del(subs0, dead_pid) } else { subs0 });
        let st0 = obsstate_with_monitored(obsstate_with_ws_subs(st, subs1), mon1);
        let p2id = obsstate_pid_to_id(st0);
        let procs0 = obsstate_procs(st0);
        let st1 = if p2id.contains_key(dead_pid) {
            {
                let id = p2id.get(dead_pid);
                if procs0.contains_key(id) {
                    let p = procs0.get(id);
                    let was_alive = al_eq(obsprocess_status(p), sym("alive"));
                    if (!al_truthy(&(was_alive))) {
                        st0
                    } else {
                        let p2 = make_obsprocess(
                            obsprocess_id(p),
                            obsprocess_pid(p),
                            obsprocess_name(p),
                            sym("dead"),
                            obsprocess_role(p),
                            obsprocess_tags(p),
                            obsprocess_msg_count(p),
                            obsprocess_latency_us(p),
                            obsprocess_registered_ms(p),
                            now_ms,
                            rstr
                        );
                        let dq = evict_dead_loop(map_put(procs0, id, p2), p2id, obsstate_dead_head(st0), cons(id, obsstate_dead_tail(st0)), al_wrap((obsstate_dead_count(st0) + 1)), al_wrap((obsstate_dead_q_len(st0) + 1)), obsstate_max_dead(st0));
                        let ev_kind = (if al_truthy(&(is_crash)) { "crash" } else { "exit" });
                        let pr = ring_push(obsstate_ring(st0), now_ms, ev_kind, id, obsprocess_name(p), rstr, 0);
                        let new_crashes = if al_truthy(&(is_crash)) {
                            al_wrap((obsstate_crashes(st0) + 1))
                        } else {
                            obsstate_crashes(st0)
                        };
                        let next_st = make_obsstate(
                            obsstate_start_ns(st0),
                            obsstate_opts(st0),
                            obsstate_http_port(st0),
                            obsstate_my_node(st0),
                            obsstate_next_id(st0),
                            obsstate_next_sup_id(st0),
                            deadqueue_procs(dq),
                            deadqueue_p2id(dq),
                            mon1,
                            deadqueue_head(dq),
                            deadqueue_tail(dq),
                            deadqueue_count(dq),
                            deadqueue_q_len(dq),
                            obsstate_max_dead(st0),
                            obsstate_sups(st0),
                            obsstate_sup_pid_to_id(st0),
                            obsstate_sup_dead_head(st0),
                            obsstate_sup_dead_tail(st0),
                            obsstate_sup_dead_count(st0),
                            obsstate_sup_dead_q_len(st0),
                            obsstate_max_dead_sups(st0),
                            head(pr),
                            obsstate_total_messages(st0),
                            new_crashes,
                            subs1
                        );
                        broadcast_event(next_st, tail(pr))
                    }
                } else {
                    st0
                }
            }
        } else {
            st0
        };
        let sp2id = obsstate_sup_pid_to_id(st1);
        let sups0 = obsstate_sups(st1);
        if sp2id.contains_key(dead_pid) {
            let sid = sp2id.get(dead_pid);
            if sups0.contains_key(sid) {
                let sn = sups0.get(sid);
                if (obssupnode_health(sn) == "dead") {
                    st1
                } else {
                    let sn2 = obssupnode_with_health(sn, "dead");
                    let sdq = evict_dead_sups_loop(map_put(sups0, sid, sn2), sp2id, obsstate_sup_dead_head(st1), cons(sid, obsstate_sup_dead_tail(st1)), al_wrap((obsstate_sup_dead_count(st1) + 1)), al_wrap((obsstate_sup_dead_q_len(st1) + 1)), obsstate_max_dead_sups(st1));
                    let pr = ring_push(obsstate_ring(st1), now_ms, (if al_truthy(&(is_crash)) { "crash" } else { "exit" }), sid, obssupnode_name(sn), concat("supervisor:", rstr), 0);
                    let next_st = make_obsstate(
                        obsstate_start_ns(st1),
                        obsstate_opts(st1),
                        obsstate_http_port(st1),
                        obsstate_my_node(st1),
                        obsstate_next_id(st1),
                        obsstate_next_sup_id(st1),
                        obsstate_procs(st1),
                        obsstate_pid_to_id(st1),
                        obsstate_monitored(st1),
                        obsstate_dead_head(st1),
                        obsstate_dead_tail(st1),
                        obsstate_dead_count(st1),
                        obsstate_dead_q_len(st1),
                        obsstate_max_dead(st1),
                        supdeadqueue_sups(sdq),
                        supdeadqueue_sp2id(sdq),
                        supdeadqueue_head(sdq),
                        supdeadqueue_tail(sdq),
                        supdeadqueue_count(sdq),
                        supdeadqueue_q_len(sdq),
                        obsstate_max_dead_sups(st1),
                        head(pr),
                        obsstate_total_messages(st1),
                        obsstate_crashes(st1),
                        obsstate_ws_subs(st1)
                    );
                    broadcast_event(next_st, tail(pr))
                }
            } else {
                st1
            }
        } else {
            st1
        }
    }

    /// Handle ObsReg: assign/update process entry, deduplicate watches, preserve dead status on re-reg.
    // local
    // !caps: (!io !actors !try)
    fn handle_reg(st: ObsState, reply_to: Pid<ObsReply>, ref_: i64, target: ObsPidKey, proxy: Pid<ObsProxyCmd>, name: String, role: String, tags: Vec<String>) -> ObsState {
        let now_ms = elapsed_ms(obsstate_start_ns(st));
        let p2id = obsstate_pid_to_id(st);
        let procs0 = obsstate_procs(st);
        let existing = p2id.contains_key(target);
        let id = (if al_truthy(&(existing)) { p2id.get(target) } else { obsstate_next_id(st) });
        let next_id = (if al_truthy(&(existing)) { obsstate_next_id(st) } else { al_wrap((id + 1)) });
        let old_p = (if (al_truthy(&(existing)) && procs0.contains_key(id)) { procs0.get(id) } else { None });
        let was_dead = ((!old_p.is_none()) && (!(al_eq(obsprocess_status(old_p), sym("alive")))));
        let proc = if al_truthy(&(was_dead)) {
            make_obsprocess(
                id,
                target,
                name,
                sym("dead"),
                role,
                tags,
                obsprocess_msg_count(old_p),
                obsprocess_latency_us(old_p),
                obsprocess_registered_ms(old_p),
                obsprocess_exited_ms(old_p),
                obsprocess_exit_reason(old_p)
            )
        } else {
            make_obsprocess(id, target, name, sym("alive"), role, tags, 0, 0, now_ms, 0, "")
        };
        let mon1 = if al_truthy(&(was_dead)) {
            {
                try_send_proxy(proxy, acr_observer::ObsProxyCmd::ObsProxyStop);
                obsstate_monitored(st)
            }
        } else {
            ensure_monitored(obsstate_monitored(st), target, proxy, self_())
        };
        let pr = ring_push(obsstate_ring(st), now_ms, "register", id, name, role, 0);
        let st1 = make_obsstate(
            obsstate_start_ns(st),
            obsstate_opts(st),
            obsstate_http_port(st),
            obsstate_my_node(st),
            next_id,
            obsstate_next_sup_id(st),
            map_put(procs0, id, proc),
            map_put(p2id, target, id),
            mon1,
            obsstate_dead_head(st),
            obsstate_dead_tail(st),
            obsstate_dead_count(st),
            obsstate_dead_q_len(st),
            obsstate_max_dead(st),
            obsstate_sups(st),
            obsstate_sup_pid_to_id(st),
            obsstate_sup_dead_head(st),
            obsstate_sup_dead_tail(st),
            obsstate_sup_dead_count(st),
            obsstate_sup_dead_q_len(st),
            obsstate_max_dead_sups(st),
            head(pr),
            obsstate_total_messages(st),
            obsstate_crashes(st),
            obsstate_ws_subs(st)
        );
        let next_st = broadcast_event(st1, tail(pr));
        try_send_reply(reply_to, acr_observer::ObsReply::ObsIdReply(ref_, id));
        next_st
    }

    /// Handle ObsUnreg: remove target from registry, compact dead queue, and release runtime watch if unused.
    // local
    // !caps: (!io !actors !try)
    fn handle_unreg(st: ObsState, reply_to: Pid<ObsReply>, ref_: i64, target: ObsPidKey) -> ObsState {
        let p2id = obsstate_pid_to_id(st);
        if (!p2id.contains_key(target)) {
            try_send_reply(reply_to, acr_observer::ObsReply::ObsAck(ref_, None));
            st
        } else {
            let now_ms = elapsed_ms(obsstate_start_ns(st));
            let id = p2id.get(target);
            let procs0 = obsstate_procs(st);
            let has_p = procs0.contains_key(id);
            let old_p = (if al_truthy(&(has_p)) { procs0.get(id) } else { None });
            let pname = (if old_p.is_none() { "" } else { obsprocess_name(old_p) });
            let was_dead = ((!old_p.is_none()) && (!(al_eq(obsprocess_status(old_p), sym("alive")))));
            let dc1 = if (al_truthy(&(was_dead)) && (obsstate_dead_count(st) > 0)) {
                al_wrap((obsstate_dead_count(st) - 1))
            } else {
                obsstate_dead_count(st)
            };
            let procs1 = (if al_truthy(&(has_p)) { map_del(procs0, id) } else { procs0 });
            let p2id1 = map_del(p2id, target);
            let dq = compact_dead_queue(procs1, p2id1, obsstate_dead_head(st), obsstate_dead_tail(st), dc1, obsstate_dead_q_len(st), obsstate_max_dead(st));
            let still_tracked = (obsstate_sup_pid_to_id(st).contains_key(target) || obsstate_ws_subs(st).contains_key(target));
            let mon1 = if al_truthy(&(still_tracked)) {
                obsstate_monitored(st)
            } else {
                unwatch_target(obsstate_monitored(st), target)
            };
            let pr = ring_push(obsstate_ring(st), now_ms, "unregister", id, pname, "unregistered", 0);
            let st1 = make_obsstate(
                obsstate_start_ns(st),
                obsstate_opts(st),
                obsstate_http_port(st),
                obsstate_my_node(st),
                obsstate_next_id(st),
                obsstate_next_sup_id(st),
                deadqueue_procs(dq),
                deadqueue_p2id(dq),
                mon1,
                deadqueue_head(dq),
                deadqueue_tail(dq),
                deadqueue_count(dq),
                deadqueue_q_len(dq),
                obsstate_max_dead(st),
                obsstate_sups(st),
                obsstate_sup_pid_to_id(st),
                obsstate_sup_dead_head(st),
                obsstate_sup_dead_tail(st),
                obsstate_sup_dead_count(st),
                obsstate_sup_dead_q_len(st),
                obsstate_max_dead_sups(st),
                head(pr),
                obsstate_total_messages(st),
                obsstate_crashes(st),
                obsstate_ws_subs(st)
            );
            let next_st = broadcast_event(st1, tail(pr));
            try_send_reply(reply_to, acr_observer::ObsReply::ObsAck(ref_, true));
            next_st
        }
    }

    /// Handle ObsMetric: update message count and latency sample for target actor and global counter.
    // local
    // !caps: (!io !actors !try)
    fn handle_metric(st: ObsState, reply_to: Pid<ObsReply>, ref_: i64, target: ObsPidKey, msg_delta: i64, latency_us: i64) -> ObsState {
        let p2id = obsstate_pid_to_id(st);
        if (!p2id.contains_key(target)) {
            try_send_reply(reply_to, acr_observer::ObsReply::ObsAck(ref_, None));
            st
        } else {
            let id = p2id.get(target);
            let procs0 = obsstate_procs(st);
            if (!procs0.contains_key(id)) {
                try_send_reply(reply_to, acr_observer::ObsReply::ObsAck(ref_, None));
                st
            } else {
                let p = procs0.get(id);
                let delta = (if (msg_delta < 0) { 0 } else { msg_delta });
                let lat = (if (latency_us < 0) { 0 } else { latency_us });
                let p2 = make_obsprocess(
                    obsprocess_id(p),
                    obsprocess_pid(p),
                    obsprocess_name(p),
                    obsprocess_status(p),
                    obsprocess_role(p),
                    obsprocess_tags(p),
                    al_wrap((obsprocess_msg_count(p) + delta)),
                    (if (lat > 0) { lat } else { obsprocess_latency_us(p) }),
                    obsprocess_registered_ms(p),
                    obsprocess_exited_ms(p),
                    obsprocess_exit_reason(p)
                );
                let next_st = obsstate_with_total_messages(
                    obsstate_with_procs(st, map_put(procs0, id, p2)),
                    al_wrap((obsstate_total_messages(st) + delta))
                );
                try_send_reply(reply_to, acr_observer::ObsReply::ObsAck(ref_, true));
                next_st
            }
        }
    }

    /// Handle ObsRecordEvent: append a custom trace or latency event to the bounded ring buffer.
    // local
    // !caps: (!io !actors !try)
    fn handle_record_event(st: ObsState, reply_to: Pid<ObsReply>, ref_: i64, kind: String, pid_id: i64, name: String, detail: String, latency_us: i64) -> ObsState {
        let now_ms = elapsed_ms(obsstate_start_ns(st));
        let pr = ring_push(obsstate_ring(st), now_ms, kind, pid_id, name, detail, latency_us);
        let next_st = broadcast_event(obsstate_with_ring(st, head(pr)), tail(pr));
        try_send_reply(reply_to, acr_observer::ObsReply::ObsIdReply(ref_, obsevent_seq(tail(pr))));
        next_st
    }

    /// Handle ObsRegSup: register or update a supervisor node, deduplicate watches, preserve dead status on re-reg.
    // local
    // !caps: (!io !actors !try)
    fn handle_reg_sup(st: ObsState, reply_to: Pid<ObsReply>, ref_: i64, sup_pid: ObsPidKey, proxy: Pid<ObsProxyCmd>, name: String, strategy: String, parent_id: i64, children: Vec<i64>, restarts: i64, health: String) -> ObsState {
        let now_ms = elapsed_ms(obsstate_start_ns(st));
        let sp2id = obsstate_sup_pid_to_id(st);
        let sups0 = obsstate_sups(st);
        let existing = sp2id.contains_key(sup_pid);
        let sid = (if al_truthy(&(existing)) { sp2id.get(sup_pid) } else { obsstate_next_sup_id(st) });
        let next_sid = (if al_truthy(&(existing)) { obsstate_next_sup_id(st) } else { al_wrap((sid + 1)) });
        let old_sn = (if (al_truthy(&(existing)) && sups0.contains_key(sid)) { sups0.get(sid) } else { None });
        let was_dead = ((!old_sn.is_none()) && (obssupnode_health(old_sn) == "dead"));
        let node = make_obssupnode(
            sid,
            sup_pid,
            name,
            strategy,
            parent_id,
            children,
            restarts,
            (if al_truthy(&(was_dead)) { "dead" } else { health })
        );
        let mon1 = if al_truthy(&(was_dead)) {
            {
                try_send_proxy(proxy, acr_observer::ObsProxyCmd::ObsProxyStop);
                obsstate_monitored(st)
            }
        } else {
            ensure_monitored(obsstate_monitored(st), sup_pid, proxy, self_())
        };
        let pr = ring_push(obsstate_ring(st), now_ms, "supervisor", sid, name, strategy, 0);
        let st1 = make_obsstate(
            obsstate_start_ns(st),
            obsstate_opts(st),
            obsstate_http_port(st),
            obsstate_my_node(st),
            obsstate_next_id(st),
            next_sid,
            obsstate_procs(st),
            obsstate_pid_to_id(st),
            mon1,
            obsstate_dead_head(st),
            obsstate_dead_tail(st),
            obsstate_dead_count(st),
            obsstate_dead_q_len(st),
            obsstate_max_dead(st),
            map_put(sups0, sid, node),
            map_put(sp2id, sup_pid, sid),
            obsstate_sup_dead_head(st),
            obsstate_sup_dead_tail(st),
            obsstate_sup_dead_count(st),
            obsstate_sup_dead_q_len(st),
            obsstate_max_dead_sups(st),
            head(pr),
            obsstate_total_messages(st),
            obsstate_crashes(st),
            obsstate_ws_subs(st)
        );
        let next_st = broadcast_event(st1, tail(pr));
        try_send_reply(reply_to, acr_observer::ObsReply::ObsIdReply(ref_, sid));
        next_st
    }

    /// Handle ObsUnregSup: remove a supervisor node, compact dead-sup queue, and release runtime watch if unused.
    // local
    // !caps: (!io !actors !try)
    fn handle_unreg_sup(st: ObsState, reply_to: Pid<ObsReply>, ref_: i64, sup_pid: ObsPidKey) -> ObsState {
        let sp2id = obsstate_sup_pid_to_id(st);
        if (!sp2id.contains_key(sup_pid)) {
            try_send_reply(reply_to, acr_observer::ObsReply::ObsAck(ref_, None));
            st
        } else {
            let now_ms = elapsed_ms(obsstate_start_ns(st));
            let sid = sp2id.get(sup_pid);
            let sups0 = obsstate_sups(st);
            let has_sn = sups0.contains_key(sid);
            let old_sn = (if al_truthy(&(has_sn)) { sups0.get(sid) } else { None });
            let sname = (if old_sn.is_none() { "" } else { obssupnode_name(old_sn) });
            let was_dead = ((!old_sn.is_none()) && (obssupnode_health(old_sn) == "dead"));
            let sdc1 = if (al_truthy(&(was_dead)) && (obsstate_sup_dead_count(st) > 0)) {
                al_wrap((obsstate_sup_dead_count(st) - 1))
            } else {
                obsstate_sup_dead_count(st)
            };
            let sups1 = (if al_truthy(&(has_sn)) { map_del(sups0, sid) } else { sups0 });
            let sp2id1 = map_del(sp2id, sup_pid);
            let sdq = compact_dead_sup_queue(sups1, sp2id1, obsstate_sup_dead_head(st), obsstate_sup_dead_tail(st), sdc1, obsstate_sup_dead_q_len(st), obsstate_max_dead_sups(st));
            let still_tracked = (obsstate_pid_to_id(st).contains_key(sup_pid) || obsstate_ws_subs(st).contains_key(sup_pid));
            let mon1 = if al_truthy(&(still_tracked)) {
                obsstate_monitored(st)
            } else {
                unwatch_target(obsstate_monitored(st), sup_pid)
            };
            let pr = ring_push(obsstate_ring(st), now_ms, "unregister-supervisor", sid, sname, "unregistered", 0);
            let st1 = make_obsstate(
                obsstate_start_ns(st),
                obsstate_opts(st),
                obsstate_http_port(st),
                obsstate_my_node(st),
                obsstate_next_id(st),
                obsstate_next_sup_id(st),
                obsstate_procs(st),
                obsstate_pid_to_id(st),
                mon1,
                obsstate_dead_head(st),
                obsstate_dead_tail(st),
                obsstate_dead_count(st),
                obsstate_dead_q_len(st),
                obsstate_max_dead(st),
                supdeadqueue_sups(sdq),
                supdeadqueue_sp2id(sdq),
                supdeadqueue_head(sdq),
                supdeadqueue_tail(sdq),
                supdeadqueue_count(sdq),
                supdeadqueue_q_len(sdq),
                obsstate_max_dead_sups(st),
                head(pr),
                obsstate_total_messages(st),
                obsstate_crashes(st),
                obsstate_ws_subs(st)
            );
            let next_st = broadcast_event(st1, tail(pr));
            try_send_reply(reply_to, acr_observer::ObsReply::ObsAck(ref_, true));
            next_st
        }
    }

    /// Handle ObsRecordRestart: increment supervisor restart counter and append a restart event.
    // local
    // !caps: (!io !actors !try)
    fn handle_record_restart(st: ObsState, reply_to: Pid<ObsReply>, ref_: i64, sup_id: i64, detail: String) -> ObsState {
        let sups0 = obsstate_sups(st);
        if (!sups0.contains_key(sup_id)) {
            try_send_reply(reply_to, acr_observer::ObsReply::ObsAck(ref_, None));
            st
        } else {
            let now_ms = elapsed_ms(obsstate_start_ns(st));
            let sn = sups0.get(sup_id);
            let sn2 = obssupnode_with_restarts(sn, al_wrap((obssupnode_restarts(sn) + 1)));
            let pr = ring_push(obsstate_ring(st), now_ms, "restart", sup_id, obssupnode_name(sn), detail, 0);
            let st1 = obsstate_with_ring(obsstate_with_sups(st, map_put(sups0, sup_id, sn2)), head(pr));
            let next_st = broadcast_event(st1, tail(pr));
            try_send_reply(reply_to, acr_observer::ObsReply::ObsAck(ref_, true));
            next_st
        }
    }

    /// Handle ObsKillById: enforce allow-kill, Origin match, and forbid killing main/remote/engine PIDs.
    // local
    // !caps: (!io !actors !try)
    fn handle_kill_by_id(st: ObsState, reply_to: Pid<ObsReply>, ref_: i64, id: i64, origin: String) -> ObsState {
        if (!al_truthy(&(obsopts_allow_kill(obsstate_opts(st))))) {
            try_send_reply(reply_to, acr_observer::ObsReply::ObsKillReply(ref_, 403, "{\"ok\":false,\"error\":\"kill_disabled\"}"));
            st
        } else if (!(al_truthy(&(allowed_origin_p(origin, obsstate_http_port(st)))))) {
            try_send_reply(reply_to, acr_observer::ObsReply::ObsKillReply(ref_, 403, "{\"ok\":false,\"error\":\"forbidden_origin\"}"));
            st
        } else if (!obsstate_procs(st).contains_key(id)) {
            try_send_reply(reply_to, acr_observer::ObsReply::ObsKillReply(ref_, 404, "{\"ok\":false,\"error\":\"not_found\"}"));
            st
        } else {
            let p = obsstate_procs(st).get(id);
            let target = obsprocess_pid(p);
            let parts = parse_pid_parts(target);
            let dst_node = head(parts);
            let dst_local = tail(parts);
            let my_node = obsstate_my_node(st);
            if (!(al_eq(obsprocess_status(p), sym("alive")))) {
                try_send_reply(reply_to, acr_observer::ObsReply::ObsKillReply(ref_, 409, "{\"ok\":false,\"error\":\"already_dead\"}"));
                st
            } else if ((dst_node > 0) && (!(dst_node == my_node))) {
                try_send_reply(reply_to, acr_observer::ObsReply::ObsKillReply(ref_, 400, "{\"ok\":false,\"error\":\"cannot_kill_remote\"}"));
                st
            } else if (dst_local == 1) {
                try_send_reply(reply_to, acr_observer::ObsReply::ObsKillReply(ref_, 403, "{\"ok\":false,\"error\":\"cannot_kill_main\"}"));
                st
            } else if (target == self_().to_string()) {
                try_send_reply(reply_to, acr_observer::ObsReply::ObsKillReply(ref_, 403, "{\"ok\":false,\"error\":\"cannot_kill_observer\"}"));
                st
            } else {
                let now_ms = elapsed_ms(obsstate_start_ns(st));
                let mon = obsstate_monitored(st);
                let _k = if mon.contains_key(target) {
                    try_send_proxy(mon.get(target), acr_observer::ObsProxyCmd::ObsProxyKill)
                } else {
                    None
                };
                let pr = ring_push(obsstate_ring(st), now_ms, "kill", id, obsprocess_name(p), "api_kill", 0);
                let next_st = broadcast_event(obsstate_with_ring(st, head(pr)), tail(pr));
                try_send_reply(reply_to, acr_observer::ObsReply::ObsKillReply(
                    ref_,
                    200,
                    concat("{\"ok\":true,\"killed_id\":", id.to_string(), ",\"name\":", json_str(obsprocess_name(p)), "}")
                ));
                next_st
            }
        }
    }

    /// Main tail-recursive observer engine actor loop using recv-match TCO for O(1) stack.
    // local
    // !caps: (!io !actors !try)
    fn obs_engine_loop(st: ObsState) -> Symbol {
        let __xar_msg = recv(); // recv-match
        if (is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) {
            let p = head(tail(__xar_msg));
            let reason = head(tail(tail(__xar_msg)));
            if (al_truthy(&(pidp(p))) && symbolp(reason)) {
                obs_engine_loop(handle_down_notice(st, p.to_string(), reason))
            } else {
                obs_engine_loop(st)
            }
        } else if (is_pair(__xar_msg) && (head(__xar_msg) == sym("exit")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) {
            let p = head(tail(__xar_msg));
            let reason = head(tail(tail(__xar_msg)));
            if (al_truthy(&(pidp(p))) && symbolp(reason)) {
                obs_engine_loop(handle_down_notice(st, p.to_string(), reason))
            } else {
                obs_engine_loop(st)
            }
        } else if (is_pair(__xar_msg) && (head(__xar_msg) == sym(":down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && (is_pair(tail(tail(tail(__xar_msg)))) && tail(tail(tail(tail(__xar_msg)))).is_none())))) {
            let _ref = head(tail(__xar_msg));
            let p = head(tail(tail(__xar_msg)));
            let reason = head(tail(tail(tail(__xar_msg))));
            if (al_truthy(&(pidp(p))) && symbolp(reason)) {
                obs_engine_loop(handle_down_notice(st, p.to_string(), reason))
            } else {
                obs_engine_loop(st)
            }
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsTargetDown(..)) {
            let target = __xar_msg.target;
            let reason = __xar_msg.reason;
            obs_engine_loop(handle_down_notice(st, target, reason))
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsSetHttpPort(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            let port = __xar_msg.port;
            try_send_reply(reply_to, acr_observer::ObsReply::ObsAck(ref_, true));
            obs_engine_loop(obsstate_with_http_port(st, port))
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetHttpPort(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            try_send_reply(reply_to, acr_observer::ObsReply::ObsIdReply(ref_, obsstate_http_port(st)));
            obs_engine_loop(st)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsReg(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            let target = __xar_msg.target;
            let proxy = __xar_msg.proxy;
            let name = __xar_msg.name;
            let role = __xar_msg.role;
            let tags = __xar_msg.tags;
            obs_engine_loop(handle_reg(st, reply_to, ref_, target, proxy, name, role, tags))
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsUnreg(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            let target = __xar_msg.target;
            obs_engine_loop(handle_unreg(st, reply_to, ref_, target))
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsMetric(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            let target = __xar_msg.target;
            let msg_delta = __xar_msg.msg_delta;
            let latency_us = __xar_msg.latency_us;
            obs_engine_loop(handle_metric(st, reply_to, ref_, target, msg_delta, latency_us))
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsRecordEvent(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            let kind = __xar_msg.kind;
            let pid_id = __xar_msg.pid_id;
            let name = __xar_msg.name;
            let detail = __xar_msg.detail;
            let latency_us = __xar_msg.latency_us;
            obs_engine_loop(handle_record_event(st, reply_to, ref_, kind, pid_id, name, detail, latency_us))
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetProcesses(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            try_send_reply(reply_to, acr_observer::ObsReply::ObsProcessesReply(ref_, state_processes(st)));
            obs_engine_loop(st)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetProcessInfo(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            let target = __xar_msg.target;
            {
                let p2id = obsstate_pid_to_id(st);
                if p2id.contains_key(target) {
                    let id = p2id.get(target);
                    try_send_reply(reply_to, acr_observer::ObsReply::ObsProcInfoReply(
                        ref_,
                        (if obsstate_procs(st).contains_key(id) { obsstate_procs(st).get(id) } else { None })
                    ));
                } else {
                    try_send_reply(reply_to, acr_observer::ObsReply::ObsProcInfoReply(ref_, None));
                }
            }
            obs_engine_loop(st)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetSummary(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            {
                let now_ms = elapsed_ms(obsstate_start_ns(st));
                try_send_reply(reply_to, acr_observer::ObsReply::ObsSummaryReply(ref_, compute_summary(st, now_ms)));
            }
            obs_engine_loop(st)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetInternals(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            try_send_reply(reply_to, acr_observer::ObsReply::ObsInternalsReply(
                ref_,
                make_obsinternals(
                    obsstate_dead_q_len(st),
                    obsstate_sup_dead_count(st),
                    obsstate_sup_dead_q_len(st),
                    obsstate_monitored(st).len()
                )
            ));
            obs_engine_loop(st)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsRegSup(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            let sup_pid = __xar_msg.sup_pid;
            let proxy = __xar_msg.proxy;
            let name = __xar_msg.name;
            let strategy = __xar_msg.strategy;
            let parent_id = __xar_msg.parent_id;
            let children = __xar_msg.children;
            let restarts = __xar_msg.restarts;
            let health = __xar_msg.health;
            obs_engine_loop(handle_reg_sup(st, reply_to, ref_, sup_pid, proxy, name, strategy, parent_id, children, restarts, health))
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsUnregSup(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            let sup_pid = __xar_msg.sup_pid;
            obs_engine_loop(handle_unreg_sup(st, reply_to, ref_, sup_pid))
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsRecordRestart(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            let sup_id = __xar_msg.sup_id;
            let detail = __xar_msg.detail;
            obs_engine_loop(handle_record_restart(st, reply_to, ref_, sup_id, detail))
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetTree(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            try_send_reply(reply_to, acr_observer::ObsReply::ObsTreeReply(ref_, state_supervisors(st)));
            obs_engine_loop(st)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetEvents(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            try_send_reply(reply_to, acr_observer::ObsReply::ObsEventsReply(ref_, ring_to_list(obsstate_ring(st))));
            obs_engine_loop(st)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetSnapshotJson(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            {
                let now_ms = elapsed_ms(obsstate_start_ns(st));
                try_send_reply(reply_to, acr_observer::ObsReply::ObsJsonReply(ref_, snapshot_to_json(st, now_ms)));
            }
            obs_engine_loop(st)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetSummaryJson(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            {
                let now_ms = elapsed_ms(obsstate_start_ns(st));
                let opts = obsstate_opts(st);
                try_send_reply(reply_to, acr_observer::ObsReply::ObsJsonReply(
                    ref_,
                    summary_to_json(compute_summary(st, now_ms), obsopts_node_name(opts), obsopts_allow_kill(opts))
                ));
            }
            obs_engine_loop(st)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetProcessesJson(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            {
                let now_ms = elapsed_ms(obsstate_start_ns(st));
                try_send_reply(reply_to, acr_observer::ObsReply::ObsJsonReply(
                    ref_,
                    processes_to_json_loop(state_processes(st), now_ms, None)
                ));
            }
            obs_engine_loop(st)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetTreeJson(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            try_send_reply(reply_to, acr_observer::ObsReply::ObsJsonReply(ref_, tree_to_json(st)));
            obs_engine_loop(st)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetEventsJson(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            try_send_reply(reply_to, acr_observer::ObsReply::ObsJsonReply(
                ref_,
                events_to_json_loop(ring_to_list(obsstate_ring(st)), None)
            ));
            obs_engine_loop(st)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsKillById(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            let id = __xar_msg.id;
            let origin = __xar_msg.origin;
            obs_engine_loop(handle_kill_by_id(st, reply_to, ref_, id, origin))
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsWsAttach(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            let sub = __xar_msg.sub;
            let subs0 = obsstate_ws_subs(st);
            let sk = sub.to_string();
            let already = subs0.contains_key(sk);
            let mon1 = if al_truthy(&(already)) {
                obsstate_monitored(st)
            } else {
                ensure_monitored(obsstate_monitored(st), sk, spawn_target_proxy(sub, self_(), sk), self_())
            };
            let subs1 = (if al_truthy(&(already)) { subs0 } else { map_put(subs0, sk, cons(sub, 0)) });
            let next_st = obsstate_with_monitored(obsstate_with_ws_subs(st, subs1), mon1);
            try_send_reply(reply_to, acr_observer::ObsReply::ObsAck(ref_, true));
            obs_engine_loop(next_st)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsWsAck(..)) {
            let sub = __xar_msg.sub;
            let subs0 = obsstate_ws_subs(st);
            let sk = sub.to_string();
            if subs0.contains_key(sk) {
                let ent = subs0.get(sk);
                let n = tail(ent);
                obs_engine_loop(obsstate_with_ws_subs(
                    st,
                    map_put(subs0, sk, cons(head(ent), (if (n > 0) { al_wrap((n - 1)) } else { 0 })))
                ))
            } else {
                obs_engine_loop(st)
            }
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsWsDetach(..)) {
            let sub = __xar_msg.sub;
            let subs0 = obsstate_ws_subs(st);
            let sk = sub.to_string();
            let subs1 = (if subs0.contains_key(sk) { map_del(subs0, sk) } else { subs0 });
            let st1 = obsstate_with_ws_subs(st, subs1);
            let mon1 = if al_truthy(&(target_still_tracked_p(st1, sk))) {
                obsstate_monitored(st1)
            } else {
                unwatch_target(obsstate_monitored(st1), sk)
            };
            obs_engine_loop(obsstate_with_monitored(st1, mon1))
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsPushHttpPort(..)) {
            let port = __xar_msg.port;
            obs_engine_loop(obsstate_with_http_port(st, port))
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetEngine(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            try_send_reply(reply_to, acr_observer::ObsReply::ObsEngineReply(ref_, self_()));
            obs_engine_loop(st)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsRouterStop(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            try_send_reply(reply_to, acr_observer::ObsReply::ObsAck(ref_, None));
            obs_engine_loop(st)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsEngineUp(..)) {
            obs_engine_loop(st)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsShutdown(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            ws_stop_all_loop(map_keys(obsstate_ws_subs(st)), obsstate_ws_subs(st));
            unwatch_all_loop(map_keys(obsstate_monitored(st)), obsstate_monitored(st));
            try_send_reply(reply_to, acr_observer::ObsReply::ObsAck(ref_, true));
            sym("shutdown")
        } else {
            None
        }
    }

    /// Supervised entry point for the observer engine actor; traps its supervisor's exit signals and announces
    /// itself to the router on every (re)start, so only the router ever sees restart handshakes.
    // local
    // !caps: (!io !actors !try)
    fn obs_engine_entry(router: Pid<ObsCmd>, start_ns: i64, opts: ObsOpts) -> Symbol {
        let _trap = sup::trap_exit(true);
        let parts = parse_pid_parts(self_().to_string());
        let my_node = (if (head(parts) >= 0) { head(parts) } else { 0 });
        send(router, acr_observer::ObsCmd::ObsEngineUp(self_()));
        obs_engine_loop(make_obsstate(
            start_ns,
            opts,
            0,
            my_node,
            1,
            1,
            HashMap::new(),
            HashMap::new(),
            HashMap::new(),
            None,
            None,
            0,
            0,
            512,
            HashMap::new(),
            HashMap::new(),
            None,
            None,
            0,
            0,
            256,
            make_empty_ring(obsopts_event_cap(opts)),
            0,
            0,
            HashMap::new()
        ))
    }

    /// Stop the engine supervisor (killing any live engine), acknowledge the caller, and end the router.
    // local
    // !caps: (!io !actors !try)
    fn router_stop(eng_sup: Pid<sup::Supctl>, reply_to: Pid<ObsReply>, ref_: i64) -> Symbol {
        send(eng_sup, cons(sym("stop"), cons(self_(), None)));
        let ok = {
            let __xar_msg = recv_timeout(5000); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    if ((is_pair(__xar_m) && (head(__xar_m) == sym("sup-stopped")) && (is_pair(tail(__xar_m)) && tail(tail(__xar_m)).is_none())) &&
                        (|p| (p == eng_sup))(head(tail(__xar_m)))) {
                        let p = head(tail(__xar_m));
                        true
                    } else {
                        None
                    }
                }
            }
        };
        try_send_reply(reply_to, acr_observer::ObsReply::ObsAck(ref_, ok));
        sym("stopped")
    }

    /// Adopt a newly (re)started engine: monitor it, replay the bound HTTP port, and resume forwarding.
    // local
    // !caps: (!io !actors !try)
    fn router_adopt(eng_sup: Pid<sup::Supctl>, port: i64, engine: Pid<ObsCmd>) -> Symbol {
        monitor(engine);
        if (port > 0) {
            try_send_engine(engine, acr_observer::ObsCmd::ObsPushHttpPort(port));
        }
        router_loop(eng_sup, port, engine)
    }

    /// No live engine (startup or restart in progress): answer stop, adopt the next engine, and drop notices,
    /// leaving every client command queued so it reaches the restarted engine instead of a dead pid.
    // local
    // !caps: (!io !actors !try)
    fn router_wait(eng_sup: Pid<sup::Supctl>, port: i64) -> Symbol {
        let __xar_msg = recv(); // recv-match
        if matches!(__xar_msg, acr_observer::ObsCmd::ObsEngineUp(..)) {
            let p = __xar_msg.engine;
            router_adopt(eng_sup, port, p)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsRouterStop(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            router_stop(eng_sup, reply_to, ref_)
        } else if (is_pair(__xar_msg) && (head(__xar_msg) == sym("sup-max-restarts")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && (is_pair(tail(tail(tail(__xar_msg)))) && tail(tail(tail(tail(__xar_msg)))).is_none())))) {
            sym("engine-gone")
        } else if (is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) {
            router_wait(eng_sup, port)
        } else if (is_pair(__xar_msg) && (head(__xar_msg) == sym("sup-ready")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) {
            router_wait(eng_sup, port)
        } else if (is_pair(__xar_msg) && (head(__xar_msg) == sym("child-done")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) {
            router_wait(eng_sup, port)
        } else if (is_pair(__xar_msg) && (head(__xar_msg) == sym("child-restarted")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && (is_pair(tail(tail(tail(__xar_msg)))) && (is_pair(tail(tail(tail(tail(__xar_msg))))) && tail(tail(tail(tail(tail(__xar_msg))))).is_none()))))) {
            router_wait(eng_sup, port)
        } else {
            None
        }
    }

    /// Live engine: answer router-level requests, track the bound HTTP port, fall back to waiting when the
    /// engine dies, and forward every client ObsCmd with full static type safety (replies flow straight to caller).
    // local
    // !caps: (!io !actors !try)
    fn router_loop(eng_sup: Pid<sup::Supctl>, port: i64, engine: Pid<ObsCmd>) -> Symbol {
        let __xar_msg = recv(); // recv-match
        if matches!(__xar_msg, acr_observer::ObsCmd::ObsEngineUp(..)) {
            let p = __xar_msg.engine;
            router_adopt(eng_sup, port, p)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsRouterStop(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            router_stop(eng_sup, reply_to, ref_)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetEngine(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            try_send_reply(reply_to, acr_observer::ObsReply::ObsEngineReply(ref_, engine));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsSetHttpPort(..)) {
            let reply_to = __xar_msg.reply_to;
            let ref_ = __xar_msg.ref_;
            let p = __xar_msg.port;
            try_send_engine(engine, acr_observer::ObsCmd::ObsSetHttpPort(reply_to, ref_, p));
            router_loop(eng_sup, p, engine)
        } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|p| (p == engine))(head(tail(__xar_msg)))) {
            let p = head(tail(__xar_msg));
            router_wait(eng_sup, port)
        } else if (is_pair(__xar_msg) && (head(__xar_msg) == sym("sup-max-restarts")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && (is_pair(tail(tail(tail(__xar_msg)))) && tail(tail(tail(tail(__xar_msg)))).is_none())))) {
            sym("engine-gone")
        } else if (is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) {
            router_loop(eng_sup, port, engine)
        } else if (is_pair(__xar_msg) && (head(__xar_msg) == sym("sup-ready")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) {
            router_loop(eng_sup, port, engine)
        } else if (is_pair(__xar_msg) && (head(__xar_msg) == sym("child-done")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) {
            router_loop(eng_sup, port, engine)
        } else if (is_pair(__xar_msg) && (head(__xar_msg) == sym("child-restarted")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && (is_pair(tail(tail(tail(__xar_msg)))) && (is_pair(tail(tail(tail(tail(__xar_msg))))) && tail(tail(tail(tail(tail(__xar_msg))))).is_none()))))) {
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetHttpPort(..)) {
            let rt = __xar_msg.reply_to;
            let r = __xar_msg.ref_;
            try_send_engine(engine, acr_observer::ObsCmd::ObsGetHttpPort(rt, r));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsReg(..)) {
            let rt = __xar_msg.reply_to;
            let r = __xar_msg.ref_;
            let pk = __xar_msg.target;
            let px = __xar_msg.proxy;
            let nm = __xar_msg.name;
            let ro = __xar_msg.role;
            let tg = __xar_msg.tags;
            try_send_engine(engine, acr_observer::ObsCmd::ObsReg(rt, r, pk, px, nm, ro, tg));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsUnreg(..)) {
            let rt = __xar_msg.reply_to;
            let r = __xar_msg.ref_;
            let pk = __xar_msg.target;
            try_send_engine(engine, acr_observer::ObsCmd::ObsUnreg(rt, r, pk));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsMetric(..)) {
            let rt = __xar_msg.reply_to;
            let r = __xar_msg.ref_;
            let pk = __xar_msg.target;
            let d = __xar_msg.msg_delta;
            let l = __xar_msg.latency_us;
            try_send_engine(engine, acr_observer::ObsCmd::ObsMetric(rt, r, pk, d, l));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsRecordEvent(..)) {
            let rt = __xar_msg.reply_to;
            let r = __xar_msg.ref_;
            let k = __xar_msg.kind;
            let pid = __xar_msg.pid_id;
            let nm = __xar_msg.name;
            let det = __xar_msg.detail;
            let l = __xar_msg.latency_us;
            try_send_engine(engine, acr_observer::ObsCmd::ObsRecordEvent(rt, r, k, pid, nm, det, l));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetProcesses(..)) {
            let rt = __xar_msg.reply_to;
            let r = __xar_msg.ref_;
            try_send_engine(engine, acr_observer::ObsCmd::ObsGetProcesses(rt, r));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetProcessInfo(..)) {
            let rt = __xar_msg.reply_to;
            let r = __xar_msg.ref_;
            let pk = __xar_msg.target;
            try_send_engine(engine, acr_observer::ObsCmd::ObsGetProcessInfo(rt, r, pk));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetSummary(..)) {
            let rt = __xar_msg.reply_to;
            let r = __xar_msg.ref_;
            try_send_engine(engine, acr_observer::ObsCmd::ObsGetSummary(rt, r));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetInternals(..)) {
            let rt = __xar_msg.reply_to;
            let r = __xar_msg.ref_;
            try_send_engine(engine, acr_observer::ObsCmd::ObsGetInternals(rt, r));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsRegSup(..)) {
            let rt = __xar_msg.reply_to;
            let r = __xar_msg.ref_;
            let pk = __xar_msg.sup_pid;
            let px = __xar_msg.proxy;
            let nm = __xar_msg.name;
            let st = __xar_msg.strategy;
            let pid = __xar_msg.parent_id;
            let ch = __xar_msg.children;
            let rs = __xar_msg.restarts;
            let hl = __xar_msg.health;
            try_send_engine(engine, acr_observer::ObsCmd::ObsRegSup(rt, r, pk, px, nm, st, pid, ch, rs, hl));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsUnregSup(..)) {
            let rt = __xar_msg.reply_to;
            let r = __xar_msg.ref_;
            let pk = __xar_msg.sup_pid;
            try_send_engine(engine, acr_observer::ObsCmd::ObsUnregSup(rt, r, pk));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsRecordRestart(..)) {
            let rt = __xar_msg.reply_to;
            let r = __xar_msg.ref_;
            let sid = __xar_msg.sup_id;
            let det = __xar_msg.detail;
            try_send_engine(engine, acr_observer::ObsCmd::ObsRecordRestart(rt, r, sid, det));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetTree(..)) {
            let rt = __xar_msg.reply_to;
            let r = __xar_msg.ref_;
            try_send_engine(engine, acr_observer::ObsCmd::ObsGetTree(rt, r));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetEvents(..)) {
            let rt = __xar_msg.reply_to;
            let r = __xar_msg.ref_;
            try_send_engine(engine, acr_observer::ObsCmd::ObsGetEvents(rt, r));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetSnapshotJson(..)) {
            let rt = __xar_msg.reply_to;
            let r = __xar_msg.ref_;
            try_send_engine(engine, acr_observer::ObsCmd::ObsGetSnapshotJson(rt, r));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetSummaryJson(..)) {
            let rt = __xar_msg.reply_to;
            let r = __xar_msg.ref_;
            try_send_engine(engine, acr_observer::ObsCmd::ObsGetSummaryJson(rt, r));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetProcessesJson(..)) {
            let rt = __xar_msg.reply_to;
            let r = __xar_msg.ref_;
            try_send_engine(engine, acr_observer::ObsCmd::ObsGetProcessesJson(rt, r));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetTreeJson(..)) {
            let rt = __xar_msg.reply_to;
            let r = __xar_msg.ref_;
            try_send_engine(engine, acr_observer::ObsCmd::ObsGetTreeJson(rt, r));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsGetEventsJson(..)) {
            let rt = __xar_msg.reply_to;
            let r = __xar_msg.ref_;
            try_send_engine(engine, acr_observer::ObsCmd::ObsGetEventsJson(rt, r));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsKillById(..)) {
            let rt = __xar_msg.reply_to;
            let r = __xar_msg.ref_;
            let id = __xar_msg.id;
            let orig = __xar_msg.origin;
            try_send_engine(engine, acr_observer::ObsCmd::ObsKillById(rt, r, id, orig));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsWsAttach(..)) {
            let rt = __xar_msg.reply_to;
            let r = __xar_msg.ref_;
            let sub = __xar_msg.sub;
            try_send_engine(engine, acr_observer::ObsCmd::ObsWsAttach(rt, r, sub));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsWsAck(..)) {
            let sub = __xar_msg.sub;
            try_send_engine(engine, acr_observer::ObsCmd::ObsWsAck(sub));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsWsDetach(..)) {
            let sub = __xar_msg.sub;
            try_send_engine(engine, acr_observer::ObsCmd::ObsWsDetach(sub));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsShutdown(..)) {
            let rt = __xar_msg.reply_to;
            let r = __xar_msg.ref_;
            try_send_engine(engine, acr_observer::ObsCmd::ObsShutdown(rt, r));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsPushHttpPort(..)) {
            let p = __xar_msg.port;
            try_send_engine(engine, acr_observer::ObsCmd::ObsPushHttpPort(p));
            router_loop(eng_sup, port, engine)
        } else if matches!(__xar_msg, acr_observer::ObsCmd::ObsTargetDown(..)) {
            let pk = __xar_msg.target;
            let why = __xar_msg.reason;
            try_send_engine(engine, acr_observer::ObsCmd::ObsTargetDown(pk, why));
            router_loop(eng_sup, port, engine)
        } else {
            None
        }
    }

    /// Router actor entry: owns the engine supervisor, so its ready/restart notices and every engine restart
    /// announcement reach only the router and never the mailbox of the actor that started the observer.
    // local
    // !caps: (!io !actors !try)
    fn obs_router_entry(start_ns: i64, opts: ObsOpts) -> Symbol {
        let me = self_();
        let specs = vec![
            sup::acr_child_spec(
                sym("obs-engine"),
                (|| -> Symbol {
                    obs_engine_entry(me, start_ns, opts)
                })
            )
        ];
        let eng_sup = sup::start_supervisor_typed_opts(sym("one-for-one"), specs, 5, 60);
        router_wait(eng_sup, 0)
    }

    /// Generate a fresh positive 61-bit fixnum correlation reference for an engine RPC.
    // local
    // !caps: !io
    fn next_rpc_ref() -> i64 {
        let ns = al_mod(sys_time_ns(), 1000000000000000);
        al_wrap((1 + (if (ns < 0) { al_wrap((0 - ns)) } else { ns })))
    }

    /// Await the ObsReply matching correlation ref within timeout-ms, returning nil on timeout.
    // local
    // !caps: !actors
    fn await_obs_reply_opt(ref_: i64, timeout_ms: i64) -> Option<ObsReply> {
        let __xar_msg = recv_timeout(timeout_ms); // recv-match
        match __xar_msg {
            None => {
                None
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_observer::ObsReply::ObsAck(r, ok) if (r == ref_) => {
                        acr_observer::ObsReply::ObsAck(r, ok)
                    }
                    acr_observer::ObsReply::ObsIdReply(r, id) if (r == ref_) => {
                        acr_observer::ObsReply::ObsIdReply(r, id)
                    }
                    acr_observer::ObsReply::ObsProcessesReply(r, ps) if (r == ref_) => {
                        acr_observer::ObsReply::ObsProcessesReply(r, ps)
                    }
                    acr_observer::ObsReply::ObsProcInfoReply(r, p) if (r == ref_) => {
                        acr_observer::ObsReply::ObsProcInfoReply(r, p)
                    }
                    acr_observer::ObsReply::ObsSummaryReply(r, s) if (r == ref_) => {
                        acr_observer::ObsReply::ObsSummaryReply(r, s)
                    }
                    acr_observer::ObsReply::ObsInternalsReply(r, iv) if (r == ref_) => {
                        acr_observer::ObsReply::ObsInternalsReply(r, iv)
                    }
                    acr_observer::ObsReply::ObsTreeReply(r, ns) if (r == ref_) => {
                        acr_observer::ObsReply::ObsTreeReply(r, ns)
                    }
                    acr_observer::ObsReply::ObsEventsReply(r, evs) if (r == ref_) => {
                        acr_observer::ObsReply::ObsEventsReply(r, evs)
                    }
                    acr_observer::ObsReply::ObsJsonReply(r, j) if (r == ref_) => {
                        acr_observer::ObsReply::ObsJsonReply(r, j)
                    }
                    acr_observer::ObsReply::ObsKillReply(r, st, j) if (r == ref_) => {
                        acr_observer::ObsReply::ObsKillReply(r, st, j)
                    }
                    acr_observer::ObsReply::ObsEngineReply(r, e) if (r == ref_) => {
                        acr_observer::ObsReply::ObsEngineReply(r, e)
                    }
                    _ => None
                }
            }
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

    /// Await ObsReply matching ref from target up to rem ms, fast-failing if target exits (zero leaked monitors).
    // local
    // !caps: !actors
    fn await_obs_reply_on(target: Pid<ObsCmd>, ref_: i64, slice: i64, rem: i64) -> Option<ObsReply> {
        let w = (if (rem <= 0) { 0 } else { (if (rem < slice) { rem } else { slice }) });
        let got = await_obs_reply_opt(ref_, w);
        if (!got.is_none()) {
            got
        } else if (al_wrap((rem - w)) <= 0) {
            None
        } else if al_truthy(&(__acr_rt_pid_alive(target))) {
            await_obs_reply_on(target, ref_, (if (slice < 250) { al_wrap((slice * 2)) } else { 250 }), al_wrap((rem - w)))
        } else {
            await_obs_reply_opt(ref_, 0)
        }
    }

    /// Await the ObsReply matching correlation ref from target with a 5s safety timeout, raising on timeout/dead target.
    // local
    // !caps: !actors
    fn await_obs_reply(target: Pid<ObsCmd>, ref_: i64) -> ObsReply {
        let __xar_t18_tmp762 = await_obs_reply_on(target, ref_, 25, 5000);
        if (__xar_t18_tmp762).is_none() {
            panic!("{}", "acr_observer: engine rpc timeout");
        } else {
            let rep = __xar_t18_tmp762;
            rep
        }
    }

    /// Fetch a JSON string reply from engine with correlated ref, returning nil if engine is unavailable.
    // local
    // !caps: (!actors !try)
    fn rpc_json_opt(engine: Pid<ObsCmd>, ref_: i64, cmd: ObsCmd, timeout_ms: i64) -> Option<String> {
        if ((!al_truthy(&(__acr_rt_pid_alive(engine)))) || (!(al_truthy(&(try_send_engine(engine, cmd)))))) {
            None
        } else {
            let __xar_t18_tmp762 = await_obs_reply_on(engine, ref_, 25, timeout_ms);
            if (__xar_t18_tmp762).is_none() {
                None
            } else {
                let rep = __xar_t18_tmp762;
                match rep {
                    acr_observer::ObsReply::ObsJsonReply(_, j) => {
                        j
                    }
                    _ => {
                        None
                    }
                }
            }
        }
    }

    /// Pre-render the fixed table skeleton from trusted literal column labels and a body id.
    // macro
    pub fn obs_dashboard_table(body_id: Val, labels: Val) -> Val {
        let cells = (|loop_, remaining, acc| {
            if remaining.is_none() {
                acc
            } else {
                loop_(loop_, tail(remaining), concat(acc, "<th>", head(remaining), "</th>"))
            }
        });
        concat(cells(cells, labels, "<table><thead><tr>"), "</tr></thead><tbody id=\"", body_id, "\"></tbody></table>")
    }

    /// Render the self-contained HTML+CSS+JS Erlang :observer-style dashboard with XSS-safe node name.
    // local
    fn render_dashboard_html(opts: ObsOpts, ws_port: i64, kill_token: String) -> String {
        let safe_node = obs_html_escape(obsopts_node_name(opts));
        let kill_flag = (if al_truthy(&(obsopts_allow_kill(opts))) { "true" } else { "false" });
        let js_token = json_str((if al_truthy(&(obsopts_allow_kill(opts))) { kill_token } else { "" }));
        bytes_concat(
            vec![
                "<!DOCTYPE html><html lang=\"en\"><head><meta charset=\"utf-8\">",
                "<meta name=\"viewport\" content=\"width=device-width,initial-scale=1\">",
                "<title>Alien ACR Observer - ",
                safe_node,
                "</title>",
                "<style>",
                "body{margin:0;font-family:ui-monospace,SFMono-Regular,Menlo,Consolas,monospace;",
                "background:#0f172a;color:#e2e8f0;padding:18px;}",
                "h1{margin:0 0 6px;font-size:20px;color:#38bdf8;}",
                "h2{margin:20px 0 8px;font-size:15px;color:#94a3b8;text-transform:uppercase;letter-spacing:.06em;}",
                ".bar{display:flex;justify-content:space-between;align-items:center;margin-bottom:14px;}",
                ".badge{padding:3px 9px;border-radius:999px;font-size:12px;background:#1e293b;border:1px solid #334155;}",
                ".ok{color:#4ade80;border-color:#166534;background:#052e16;}",
                ".bad{color:#f87171;border-color:#991b1b;background:#450a0a;}",
                ".cards{display:grid;grid-template-columns:repeat(auto-fit,minmax(145px,1fr));gap:10px;}",
                ".card{background:#1e293b;border:1px solid #334155;border-radius:8px;padding:10px 12px;}",
                ".card .k{font-size:11px;color:#94a3b8;text-transform:uppercase;}",
                ".card .v{font-size:22px;font-weight:700;margin-top:4px;color:#f8fafc;}",
                "table{width:100%;border-collapse:collapse;background:#1e293b;border-radius:8px;overflow:hidden;font-size:13px;}",
                "th,td{text-align:left;padding:7px 10px;border-bottom:1px solid #334155;}",
                "th{background:#0b1220;color:#94a3b8;font-weight:600;}",
                ".tree{background:#1e293b;border:1px solid #334155;border-radius:8px;padding:10px 14px;font-size:13px;}",
                ".node{margin:4px 0 4px 14px;padding-left:8px;border-left:2px solid #334155;}",
                "button{background:#0284c7;color:#fff;border:0;border-radius:6px;padding:5px 10px;cursor:pointer;font-family:inherit;}",
                "button.kill{background:#dc2626;padding:3px 8px;font-size:12px;}",
                "</style></head><body>",
                "<div class=\"bar\"><div><h1>Alien ACR Observer: ",
                safe_node,
                "</h1></div>",
                "<div><span id=\"conn\" class=\"badge\">Polling</span> ",
                "<button onclick=\"refreshAll()\">Refresh</button></div></div>",
                "<div class=\"cards\" id=\"cards\"></div>",
                "<h2>Processes / Actors</h2>",
                obs_dashboard_table("procs", "ID", "Name", "Role", "Status", "Tags", "Msgs", "Lat(us)", "Uptime(ms)", "Exit", "Action"),
                "<h2>Supervisor Tree</h2><div class=\"tree\" id=\"tree\"></div>",
                "<h2>Recent Events</h2>",
                obs_dashboard_table("events", "Seq", "Time(ms)", "Kind", "Actor", "Detail", "Lat(us)"),
                "<script>",
                "const WS_PORT=",
                ws_port.to_string(),
                ";const ALLOW_KILL=",
                kill_flag,
                ";const KILL_TOKEN=",
                js_token,
                ";",
                "function escHtml(s){return String(s==null?'':s).replace(/&/g,'&amp;').replace(/</g,'&lt;')",
                ".replace(/>/g,'&gt;').replace(/\"/g,'&quot;').replace(/'/g,'&#39;');}",
                "function renderSummary(s){",
                "const items=[['Live',s.live],['Dead',s.dead],['Crashes',s.crashes],['Messages',s.total_messages],",
                "['Throughput/s',s.throughput_per_sec],['Uptime(ms)',s.uptime_ms],['Supervisors',s.supervisors],",
                "['Events',s.event_count+'/'+s.event_cap]];",
                "document.getElementById('cards').innerHTML=items.map(([k,v])=>",
                "'<div class=\"card\"><div class=\"k\">'+escHtml(k)+'</div><div class=\"v\">'+escHtml(v)+'</div></div>').join('');}",
                "function renderProcs(ps){",
                "document.getElementById('procs').innerHTML=ps.map(p=>{",
                "const st=p.status==='alive'?'<span class=\"badge ok\">alive</span>':'<span class=\"badge bad\">dead</span>';",
                "const act=(ALLOW_KILL&&p.status==='alive')?",
                "'<button class=\"kill\" onclick=\"killPid('+Number(p.id)+')\">Kill</button>':'-';",
                "return '<tr><td>'+escHtml(p.pid)+'</td><td>'+escHtml(p.name)+'</td><td>'+escHtml(p.role)+'</td>'",
                "+'<td>'+st+'</td><td>'+escHtml((p.tags||[]).join(', '))+'</td><td>'+escHtml(p.msg_count)+'</td>'",
                "+'<td>'+escHtml(p.latency_us)+'</td><td>'+escHtml(p.uptime_ms)+'</td><td>'+escHtml(p.exit_reason)+'</td>'",
                "+'<td>'+act+'</td></tr>';}).join('');}",
                "function renderNode(n){",
                "const kids=(n.children||[]).map(c=>'<div class=\"node\">['+escHtml(c.status)+'] '+escHtml(c.name)",
                "+' ('+escHtml(c.role)+', #'+escHtml(c.id)+')</div>').join('');",
                "const subs=(n.sub_supervisors||[]).map(renderNode).join('');",
                "return '<div class=\"node\"><b>'+escHtml(n.name)+'</b> ('+escHtml(n.strategy)+', restarts='",
                "+escHtml(n.restarts)+', health='+escHtml(n.health)+')'+kids+subs+'</div>';}",
                "function renderTree(t){document.getElementById('tree').innerHTML=t.length?t.map(renderNode).join(''):'<i>No supervisors registered</i>';}",
                "function renderEvents(evs){",
                "document.getElementById('events').innerHTML=evs.slice().reverse().map(e=>",
                "'<tr><td>'+escHtml(e.seq)+'</td><td>'+escHtml(e.ts_ms)+'</td><td>'+escHtml(e.kind)+'</td>'",
                "+'<td>'+escHtml(e.name)+'</td><td>'+escHtml(e.detail)+'</td><td>'+escHtml(e.latency_us)+'</td></tr>').join('');}",
                "async function killPid(id){await fetch('/api/kill?pid='+encodeURIComponent(id),{method:'POST',headers:{'X-Observer-Token':KILL_TOKEN}});refreshAll();}",
                "async function refreshAll(){",
                "const [s,p,t,e]=await Promise.all(['/api/summary','/api/processes','/api/tree','/api/events'].map(u=>fetch(u).then(r=>r.json())));",
                "renderSummary(s);renderProcs(p);renderTree(t);renderEvents(e);}",
                "function connectWs(){if(!WS_PORT)return;try{",
                "const ws=new WebSocket('ws://'+location.hostname+':'+WS_PORT+'/ws');",
                "ws.onopen=()=>{const b=document.getElementById('conn');b.textContent='Live WS';b.className='badge ok';};",
                "ws.onmessage=(m)=>{try{const d=JSON.parse(m.data);if(d.type==='snapshot'){",
                "renderSummary(d.summary);renderProcs(d.processes);renderTree(d.tree);renderEvents(d.events);",
                "}else{refreshAll();}}catch(_){}};",
                "ws.onclose=()=>{const b=document.getElementById('conn');b.textContent='Polling';b.className='badge';};",
                "}catch(_){}}",
                "refreshAll();connectWs();setInterval(refreshAll,2000);",
                "</script></body></html>"
            ]
        )
    }

    /// Build an HTTP response record with standard security headers and JSON content-type.
    // local
    fn http_json_resp(status: i64, body: String) -> http::Httpresp {
        http::acr_http_response(
            status,
            HashMap::from([
                ("content-type", "application/json; charset=utf-8"),
                ("cache-control", "no-store")
            ]),
            body
        )
    }

    /// Build an HTML HTTP response record with XSS-safe headers.
    // local
    fn http_html_resp(status: i64, body: String) -> http::Httpresp {
        http::acr_http_response(
            status,
            HashMap::from([("content-type", "text/html; charset=utf-8"), ("cache-control", "no-store")]),
            body
        )
    }

    /// Extract lowercase HTTP header hname from request record req, returning "" if absent.
    // local
    fn req_header(req: http::Httpreq, hname: String) -> String {
        let __xar_t18_tmp762 = req;
        if (mapp(__xar_t18_tmp762) && ((__xar_t18_tmp762).contains_key(&(sym(":headers"))))) {
            let hdrs = ((__xar_t18_tmp762).get(&(sym(":headers"))).cloned()).expect("record key present");
            let __xar_t18_tmp762_2 = hdrs.get(hname);
            if (__xar_t18_tmp762_2).is_none() {
                ""
            } else {
                let val = __xar_t18_tmp762_2;
                if stringp(val) {
                    val
                } else {
                    ""
                }
            }
        } else {
            panic!("{}", "Match failure");
        }
    }

    /// Report whether request record req carries header hname at all, so an empty value is told apart from absence.
    // local
    fn req_has_header(req: http::Httpreq, hname: String) -> bool {
        let __xar_t18_tmp762 = req;
        if (mapp(__xar_t18_tmp762) && ((__xar_t18_tmp762).contains_key(&(sym(":headers"))))) {
            let hdrs = ((__xar_t18_tmp762).get(&(sym(":headers"))).cloned()).expect("record key present");
            hdrs.contains_key(hname)
        } else {
            panic!("{}", "Match failure");
        }
    }

    /// Dispatch a read-only JSON RPC to engine, returning 503 cleanly if the engine is stopped/unavailable.
    // local
    // !caps: (!actors !try)
    fn http_json_rpc_resp(engine: Pid<ObsCmd>, ref_: i64, cmd: ObsCmd) -> http::Httpresp {
        let __xar_t18_tmp762 = rpc_json_opt(engine, ref_, cmd, 1500);
        if (__xar_t18_tmp762).is_none() {
            http_json_resp(503, "{\"ok\":false,\"error\":\"engine_unavailable\"}")
        } else {
            let body = __xar_t18_tmp762;
            http_json_resp(200, body)
        }
    }

    /// Handle POST /api/kill?pid=<id> enforcing allow-kill, Origin check, constant-time token, and safe PID parsing.
    // local
    // !caps: (!io !actors !try)
    fn handle_http_kill(engine: Pid<ObsCmd>, opts: ObsOpts, kill_token: String, query: String, origin: String, req_tok: String) -> http::Httpresp {
        if (!al_truthy(&(obsopts_allow_kill(opts)))) {
            http_json_resp(403, "{\"ok\":false,\"error\":\"kill_disabled\"}")
        } else if (!al_truthy(&(origin_loopback_syntax_p(origin)))) {
            http_json_resp(403, "{\"ok\":false,\"error\":\"forbidden_origin\"}")
        } else if (!(al_truthy(&(const_time_eq_p(req_tok, kill_token))))) {
            http_json_resp(403, "{\"ok\":false,\"error\":\"invalid_token\"}")
        } else {
            let __xar_m = parse_unique_query_param(query, "pid");
            if false {
                http_json_resp(400, "{\"ok\":false,\"error\":\"missing_pid\"}")
            } else if false {
                http_json_resp(400, "{\"ok\":false,\"error\":\"duplicate_pid\"}")
            } else if false {
                let id = parse_pos_i64(raw_id);
                if (id <= 0) {
                    http_json_resp(400, "{\"ok\":false,\"error\":\"invalid_pid\"}")
                } else {
                    let ref_ = next_rpc_ref();
                    if ((!al_truthy(&(__acr_rt_pid_alive(engine)))) ||
                        (!(al_truthy(&(try_send_engine(engine, acr_observer::ObsCmd::ObsKillById(self_(), ref_, id, origin))))))) {
                        http_json_resp(503, "{\"ok\":false,\"error\":\"engine_unavailable\"}")
                    } else {
                        let __xar_t18_tmp762 = await_obs_reply_on(engine, ref_, 25, 1500);
                        if (__xar_t18_tmp762).is_none() {
                            http_json_resp(503, "{\"ok\":false,\"error\":\"engine_unavailable\"}")
                        } else {
                            let rep = __xar_t18_tmp762;
                            match rep {
                                acr_observer::ObsReply::ObsKillReply(_, st, body) => {
                                    http_json_resp(st, body)
                                }
                                _ => {
                                    http_json_resp(500, "{\"ok\":false,\"error\":\"internal_error\"}")
                                }
                            }
                        }
                    }
                }
            } else {
                None
            }
        }
    }

    /// Dispatch one observer HTTP request to the dashboard HTML, a JSON API, or the opt-in /api/kill.
    /// A top-level dispatcher keeps the server's handler a statically effect-checked call, not a dynamic one.
    // local
    // !caps: (!io !actors !try)
    fn obs_http_dispatch(engine: Pid<ObsCmd>, opts: ObsOpts, kill_token: String, html_body: String, req: http::Httpreq) -> http::Httpresp {
        if (!(al_truthy(&(host_header_ok_p(req_has_header(req, "host"), req_header(req, "host")))))) {
            http_json_resp(403, "{\"ok\":false,\"error\":\"forbidden_host\"}")
        } else {
            let __xar_t18_tmp762 = req;
            if (mapp(__xar_t18_tmp762) &&
                (((__xar_t18_tmp762).contains_key(&(sym(":method")))) &&
                    (((__xar_t18_tmp762).get(&(sym(":method"))).cloned()).expect("record key present") == "GET")) &&
                (((__xar_t18_tmp762).contains_key(&(sym(":path")))) &&
                    (((__xar_t18_tmp762).get(&(sym(":path"))).cloned()).expect("record key present") == "/"))) {
                http_html_resp(200, html_body)
            } else if (mapp(__xar_t18_tmp762) &&
                (((__xar_t18_tmp762).contains_key(&(sym(":method")))) &&
                    (((__xar_t18_tmp762).get(&(sym(":method"))).cloned()).expect("record key present") == "GET")) &&
                (((__xar_t18_tmp762).contains_key(&(sym(":path")))) &&
                    (((__xar_t18_tmp762).get(&(sym(":path"))).cloned()).expect("record key present") == "/api/summary"))) {
                let ref_ = next_rpc_ref();
                http_json_rpc_resp(engine, ref_, acr_observer::ObsCmd::ObsGetSummaryJson(self_(), ref_))
            } else if (mapp(__xar_t18_tmp762) &&
                (((__xar_t18_tmp762).contains_key(&(sym(":method")))) &&
                    (((__xar_t18_tmp762).get(&(sym(":method"))).cloned()).expect("record key present") == "GET")) &&
                (((__xar_t18_tmp762).contains_key(&(sym(":path")))) &&
                    (((__xar_t18_tmp762).get(&(sym(":path"))).cloned()).expect("record key present") == "/api/processes"))) {
                let ref_ = next_rpc_ref();
                http_json_rpc_resp(engine, ref_, acr_observer::ObsCmd::ObsGetProcessesJson(self_(), ref_))
            } else if (mapp(__xar_t18_tmp762) &&
                (((__xar_t18_tmp762).contains_key(&(sym(":method")))) &&
                    (((__xar_t18_tmp762).get(&(sym(":method"))).cloned()).expect("record key present") == "GET")) &&
                (((__xar_t18_tmp762).contains_key(&(sym(":path")))) &&
                    (((__xar_t18_tmp762).get(&(sym(":path"))).cloned()).expect("record key present") == "/api/tree"))) {
                let ref_ = next_rpc_ref();
                http_json_rpc_resp(engine, ref_, acr_observer::ObsCmd::ObsGetTreeJson(self_(), ref_))
            } else if (mapp(__xar_t18_tmp762) &&
                (((__xar_t18_tmp762).contains_key(&(sym(":method")))) &&
                    (((__xar_t18_tmp762).get(&(sym(":method"))).cloned()).expect("record key present") == "GET")) &&
                (((__xar_t18_tmp762).contains_key(&(sym(":path")))) &&
                    (((__xar_t18_tmp762).get(&(sym(":path"))).cloned()).expect("record key present") == "/api/events"))) {
                let ref_ = next_rpc_ref();
                http_json_rpc_resp(engine, ref_, acr_observer::ObsCmd::ObsGetEventsJson(self_(), ref_))
            } else if (mapp(__xar_t18_tmp762) &&
                (((__xar_t18_tmp762).contains_key(&(sym(":method")))) &&
                    (((__xar_t18_tmp762).get(&(sym(":method"))).cloned()).expect("record key present") == "POST")) &&
                (((__xar_t18_tmp762).contains_key(&(sym(":path")))) &&
                    (((__xar_t18_tmp762).get(&(sym(":path"))).cloned()).expect("record key present") == "/api/kill")) &&
                ((__xar_t18_tmp762).contains_key(&(sym(":query"))))) {
                let query = ((__xar_t18_tmp762).get(&(sym(":query"))).cloned()).expect("record key present");
                handle_http_kill(engine, opts, kill_token, query, req_header(req, "origin"), req_header(req, "x-observer-token"))
            } else {
                http_json_resp(404, "{\"error\":\"not_found\"}")
            }
        }
    }

    /// Dedicated per-client WebSocket pusher actor receiving WsPushJson frames and acking backpressure.
    // local
    // !caps: (!io !fs-ro !actors !try)
    fn ws_pusher_loop(conn: ws::Wsconn, engine: Pid<ObsCmd>) -> Symbol {
        let __xar_msg = recv(); // recv-match
        match __xar_msg {
            acr_observer::WsSubCmd::WsPushJson(payload) => {
                if al_truthy(&(ws::acr_ws_send_text(conn, payload))) {
                    try_send_engine(engine, acr_observer::ObsCmd::ObsWsAck(self_()));
                    ws_pusher_loop(conn, engine)
                } else {
                    sym("closed")
                }
            }
            acr_observer::WsSubCmd::WsSubStop => {
                sym("stopped")
            }
        }
    }

    /// Handle one decoded incoming WebSocket message from a client, returning t to continue reading.
    // local
    // !caps: (!io !fs-ro !actors !try)
    fn ws_handle_incoming(conn: ws::Wsconn, engine: Pid<ObsCmd>, msg: ws::Wsmessage) -> bool {
        let k = ws::wsmessage_kind(msg);
        if (al_eq(k, sym("close")) || al_eq(k, sym("error"))) {
            None
        } else if al_eq(k, sym("text")) {
            if ((ws::wsmessage_data(msg) == "snapshot") || (ws::wsmessage_data(msg) == "refresh")) {
                let ref_ = next_rpc_ref();
                let __xar_t18_tmp762 = rpc_json_opt(engine, ref_, acr_observer::ObsCmd::ObsGetSnapshotJson(self_(), ref_), 1500);
                if (__xar_t18_tmp762).is_none() {
                    None
                } else {
                    let snap = __xar_t18_tmp762;
                    ws::acr_ws_send_text(conn, snap)
                }
            } else {
                true
            }
        } else {
            true
        }
    }

    /// Tail-recursive WebSocket client read loop detecting abrupt TCP EOF and pusher exit without spinning.
    // local
    // !caps: (!io !fs-ro !actors !try)
    fn ws_recv_loop(conn: ws::Wsconn, engine: Pid<ObsCmd>, pusher: Pid<WsSubCmd>) -> Symbol {
        let pusher_dead = {
            let __xar_msg = recv_timeout(0); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                        (|p| (p == pusher))(head(tail(__xar_m)))) {
                        let p = head(tail(__xar_m));
                        true
                    } else {
                        None
                    }
                }
            }
        };
        if al_truthy(&(pusher_dead)) {
            sym("pusher-dead")
        } else {
            let __xar_t18_tmp762 = ws::acr_ws_recv_timeout(conn, 2000);
            if (__xar_t18_tmp762).is_none() {
                let t0 = sys_time_ns();
                let probe = ws::acr_ws_recv_timeout(conn, 60);
                let dt_ms = al_div((sys_time_ns() - t0), 1000000);
                let __xar_t18_tmp762_2 = probe;
                if (__xar_t18_tmp762_2).is_none() {
                    if (dt_ms < 25) {
                        sym("eof")
                    } else {
                        ws_recv_loop(conn, engine, pusher)
                    }
                } else {
                    let pmsg = __xar_t18_tmp762_2;
                    if al_truthy(&(ws_handle_incoming(conn, engine, pmsg))) {
                        ws_recv_loop(conn, engine, pusher)
                    } else {
                        sym("done")
                    }
                }
            } else {
                let msg = __xar_t18_tmp762;
                if al_truthy(&(ws_handle_incoming(conn, engine, msg))) {
                    ws_recv_loop(conn, engine, pusher)
                } else {
                    sym("done")
                }
            }
        }
    }

    /// Query the observer engine for its bound HTTP port, returning -1 if the engine is unavailable.
    // local
    // !caps: (!io !actors !try)
    fn query_engine_http_port(engine: Pid<ObsCmd>) -> i64 {
        let ref_ = next_rpc_ref();
        if ((!al_truthy(&(__acr_rt_pid_alive(engine)))) ||
            (!(al_truthy(&(try_send_engine(engine, acr_observer::ObsCmd::ObsGetHttpPort(self_(), ref_))))))) {
            -1
        } else {
            let __xar_t18_tmp762 = await_obs_reply_on(engine, ref_, 25, 1500);
            if (__xar_t18_tmp762).is_none() {
                -1
            } else {
                let rep = __xar_t18_tmp762;
                match rep {
                    acr_observer::ObsReply::ObsIdReply(_, p) => {
                        p
                    }
                    _ => {
                        -1
                    }
                }
            }
        }
    }

    /// Serve one WebSocket connection, validating path, loopback Host & Origin before attaching and streaming,
    /// so a non-browser client omitting Origin still cannot stream through a rebinding (non-loopback) Host.
    /// A top-level handler keeps the server's callback a statically effect-checked call, not a dynamic one.
    // local
    // !caps: (!io !fs-ro !actors !try)
    fn obs_ws_dispatch(engine: Pid<ObsCmd>, conn: ws::Wsconn) -> Symbol {
        let path = ws::wsconn_path(conn);
        let hdrs = ws::wsconn_headers(conn);
        let origin = al_map_get_or(hdrs, "origin", "");
        let http_port = query_engine_http_port(engine);
        if (http_port < 0) {
            ws::acr_ws_close(conn, 1011, "engine unavailable");
            sym("unavailable")
        } else if ((!(path == "/ws")) ||
            (!(al_truthy(&(host_header_ok_p(hdrs.contains_key("host"), al_map_get_or(hdrs, "host", "")))))) ||
            (!(al_truthy(&(allowed_origin_p(origin, http_port)))))) {
            ws::acr_ws_close(conn, 1008, "forbidden host, origin or path");
            sym("forbidden")
        } else {
            let pusher = spawn(
                (|| {
                    ws_pusher_loop(conn, engine)
                }),
                None
            );
            let _mon = monitor(pusher);
            let aref = next_rpc_ref();
            if (al_truthy(&(__acr_rt_pid_alive(engine))) &&
                al_truthy(&(try_send_engine(engine, acr_observer::ObsCmd::ObsWsAttach(self_(), aref, pusher)))) &&
                (!((await_obs_reply_on(engine, aref, 25, 1500)).is_none()))) {
                let sref = next_rpc_ref();
                let __xar_t18_tmp762 = rpc_json_opt(engine, sref, acr_observer::ObsCmd::ObsGetSnapshotJson(self_(), sref), 1500);
                if (__xar_t18_tmp762).is_none() {
                    None;
                } else {
                    let snap = __xar_t18_tmp762;
                    if al_truthy(&(ws::acr_ws_send_text(conn, snap))) {
                        ws_recv_loop(conn, engine, pusher);
                    }
                }
            }
            try_send_engine(engine, acr_observer::ObsCmd::ObsWsDetach(pusher));
            try_send_ws(pusher, acr_observer::WsSubCmd::WsSubStop);
            ws::acr_ws_close(conn, 1000, "bye");
            sym("ok")
        }
    }

    /// Return default observer options: 256-event ring buffer, kill disabled (fail-closed), WS enabled.
    pub fn observer_default_opts() -> ObsOpts {
        make_obsopts(256, None, "alien-acr", true, 5000)
    }

    /// Return the bound HTTP TCP port of a running observer.
    pub fn observer_port(o: Observer) -> i64 {
        observer_http_port(o)
    }

    /// Return the bound WebSocket TCP port of a running observer (0 if WebSocket stream is disabled).
    pub fn observer_ws_port(o: Observer) -> i64 {
        match o {
            Observer { router: _, http_port: _, ws_port: wp, http_srv: _, ws_srv: _, opts: _, kill_token: _ } => {
                wp
            }
        }
    }

    /// Return the active X-Observer-Token secret (empty string when allow-kill is disabled).
    pub fn observer_kill_token(o: Observer) -> String {
        match o {
            Observer { router: _, http_port: _, ws_port: _, http_srv: _, ws_srv: _, opts: _, kill_token: tok } => {
                tok
            }
        }
    }

    /// Return the typed handle of the live (possibly restarted) engine as reported by the router, or the
    /// stable router handle itself when no engine answers within 2 s (both reach the current engine).
    // !caps: (!io !actors)
    pub fn observer_pid(o: Observer) -> Pid<ObsCmd> {
        let router = observer_router(o);
        if (!al_truthy(&(__acr_rt_pid_alive(router)))) {
            router
        } else {
            let ref_ = next_rpc_ref();
            send(router, acr_observer::ObsCmd::ObsGetEngine(self_(), ref_));
            let __xar_t18_tmp762 = await_obs_reply_on(router, ref_, 25, 2000);
            if (__xar_t18_tmp762).is_none() {
                router
            } else {
                let rep = __xar_t18_tmp762;
                match rep {
                    acr_observer::ObsReply::ObsEngineReply(_, e) => {
                        e
                    }
                    _ => {
                        router
                    }
                }
            }
        }
    }

    /// Stop the router (which stops the engine supervisor and any live engine), returning t once it confirms.
    // local
    // !caps: (!io !actors !try)
    fn stop_router(router: Pid<ObsCmd>) -> bool {
        if (!al_truthy(&(__acr_rt_pid_alive(router)))) {
            None
        } else {
            let ref_ = next_rpc_ref();
            if (!(al_truthy(&(try_send_engine(router, acr_observer::ObsCmd::ObsRouterStop(self_(), ref_)))))) {
                None
            } else {
                let __xar_t18_tmp762 = await_obs_reply_on(router, ref_, 25, 6000);
                if (__xar_t18_tmp762).is_none() {
                    None
                } else {
                    let rep = __xar_t18_tmp762;
                    match rep {
                        acr_observer::ObsReply::ObsAck(_, ok) => {
                            ok
                        }
                        _ => {
                            None
                        }
                    }
                }
            }
        }
    }

    /// Start a supervised observer with explicit kill-token; fails closed on invalid port or empty token when allow-kill is t.
    /// The HTTP/WS handlers and the handle hold the stable router, so they keep working across engine restarts.
    // !caps: (!io !fs-ro !actors !try)
    pub fn observer_start_opts_with_token(port: i64, opts: ObsOpts, kill_token: String) -> Option<Observer> {
        if ((port < 0) || (port > 65535)) {
            None
        } else if (al_truthy(&(obsopts_allow_kill(opts))) && (kill_token.len() <= 0)) {
            None
        } else {
            let active_token = (if al_truthy(&(obsopts_allow_kill(opts))) { kill_token } else { "" });
            let start_ns = sys_time_ns();
            let me = self_();
            let router: Pid<ObsCmd> = spawn(
                (|| {
                    obs_router_entry(start_ns, opts)
                }),
                None
            );
            let eref = next_rpc_ref();
            let _ask = try_send_engine(router, acr_observer::ObsCmd::ObsGetEngine(me, eref));
            let eng = await_obs_reply_opt(eref, 5000);
            if eng.is_none() {
                stop_router(router);
                None
            } else {
                let ws_srv = if al_truthy(&(obsopts_ws_enabled(opts))) {
                    ws::acr_ws_serve_opts(
                        0,
                        (|conn: ws::Wsconn| -> Symbol {
                            obs_ws_dispatch(router, conn)
                        }),
                        ws::acr_ws_default_opts()
                    )
                } else {
                    None
                };
                let wport = {
                    let __xar_t18_tmp762 = ws_srv;
                    if (__xar_t18_tmp762).is_none() {
                        0
                    } else {
                        let w = __xar_t18_tmp762;
                        ws::acr_ws_port(w)
                    }
                };
                let html_body = render_dashboard_html(opts, wport, active_token);
                let http_srv = http::acr_http_start(
                    port,
                    (|req: http::Httpreq| -> http::Httpresp {
                        obs_http_dispatch(router, opts, active_token, html_body, req)
                    }),
                    {
                        let hopts: http::Httpstartopts = HashMap::from([(sym(":read-timeout-ms"), obsopts_read_timeout_ms(opts))]);
                        hopts
                    }
                );
                let __xar_t18_tmp762 = http_srv;
                if (__xar_t18_tmp762).is_none() {
                    let sref = next_rpc_ref();
                    {
                        let __xar_t18_tmp762_2 = ws_srv;
                        if (__xar_t18_tmp762_2).is_none() {
                            None;
                        } else {
                            let w = __xar_t18_tmp762_2;
                            ws::acr_ws_stop(w);
                        }
                    }
                    try_send_engine(router, acr_observer::ObsCmd::ObsShutdown(me, sref));
                    await_obs_reply_opt(sref, 1500);
                    stop_router(router);
                    None
                } else {
                    let srv = __xar_t18_tmp762;
                    let bound_port = http::acr_http_port(srv);
                    let pref = next_rpc_ref();
                    send(router, acr_observer::ObsCmd::ObsSetHttpPort(me, pref, bound_port));
                    await_obs_reply_opt(pref, 2000);
                    make_observer(router, bound_port, wport, srv, ws_srv, opts, active_token)
                }
            }
        }
    }

    /// Start a supervised observer on port (0 = ephemeral), auto-generating a CSPRNG kill-token when allow-kill is t.
    // !caps: (!io !fs-ro !actors !try)
    pub fn observer_start_opts(port: i64, opts: ObsOpts) -> Option<Observer> {
        if ((port < 0) || (port > 65535)) {
            None
        } else {
            let tok = (if al_truthy(&(obsopts_allow_kill(opts))) { generate_kill_token() } else { "" });
            observer_start_opts_with_token(port, opts, tok)
        }
    }

    /// Start a supervised observer on port (0 for ephemeral) with default fail-closed options.
    // !caps: (!io !fs-ro !actors !try)
    pub fn observer_start(port: i64) -> Option<Observer> {
        observer_start_opts(port, observer_default_opts())
    }

    /// Cleanly stop the observer HTTP server, WebSocket server, engine actor, engine supervisor, and router.
    // !caps: (!io !actors !try)
    pub fn observer_stop(o: Observer) -> bool {
        let me = self_();
        let ws_srv = observer_ws_srv(o);
        let router = observer_router(o);
        let sref = next_rpc_ref();
        http::acr_http_stop(observer_http_srv(o));
        {
            let __xar_t18_tmp762 = ws_srv;
            if (__xar_t18_tmp762).is_none() {
                None;
            } else {
                let w = __xar_t18_tmp762;
                ws::acr_ws_stop(w);
            }
        }
        if (!al_truthy(&(__acr_rt_pid_alive(router)))) {
            None
        } else {
            try_send_engine(router, acr_observer::ObsCmd::ObsShutdown(me, sref));
            await_obs_reply_on(router, sref, 25, 1500);
            stop_router(router)
        }
    }

    /// Send a typed observer request and extract its reply payload, with a per-call fallback.
    // macro
    pub fn obs_call(engine: Val, command: Val, args: Val, reply: Val, fallback: Val) -> Val {
        vec![
            sym("let"),
            vec![vec![sym("eng#"), engine], vec![sym("ref#"), vec![sym("next-rpc-ref")]]],
            vec![
                sym("if"),
                vec![sym("not"), vec![sym("__acr_rt_pid_alive"), sym("eng#")]],
                vec![sym("error"), "acr_observer: engine rpc timeout"],
                vec![
                    sym("progn"),
                    vec![sym("send"), sym("eng#"), cons(command, cons(vec![sym("self")], cons(sym("ref#"), args)))],
                    vec![
                        sym("match"),
                        vec![sym("await-obs-reply"), sym("eng#"), sym("ref#")],
                        vec![vec![reply, sym("_"), sym("value#")], sym("value#")],
                        vec![sym("_"), fallback]
                    ]
                ]
            ]
        ]
    }

    /// Register actor target with name, role, and tags; automatically monitors target for DOWN notices.
    /// Returns the assigned stable integer process ID.
    // !caps: (!io !actors)
    pub fn observer_register<M>(o: Observer, target: Pid<M>, name: String, role: String, tags: Vec<String>) -> i64 {
        let router = observer_router(o);
        if (!al_truthy(&(__acr_rt_pid_alive(router)))) {
            panic!("{}", "acr_observer: engine rpc timeout");
        } else {
            let key = target.to_string();
            let proxy = spawn_target_proxy(target, router, key);
            obs_call(router, obsreg, key(proxy, name, role, tags), obsidreply, 0)
        }
    }

    /// Remove actor target from the observer registry and log an unregister event.
    // !caps: (!io !actors)
    pub fn observer_unregister<M>(o: Observer, target: Pid<M>) -> bool {
        obs_call(observer_router(o), obsunreg, target.to_string()(), obsack, None)
    }

    /// Record message count delta and optional latency sample (microseconds) for target actor.
    // !caps: (!io !actors)
    pub fn observer_record_metric<M>(o: Observer, target: Pid<M>, msg_delta: i64, latency_us: i64) -> bool {
        obs_call(observer_router(o), obsmetric, target.to_string()(msg_delta, latency_us), obsack, None)
    }

    /// Append a custom trace or latency event to the bounded ring buffer, returning its sequence number.
    // !caps: (!io !actors)
    pub fn observer_record_event(o: Observer, kind: String, pid_id: i64, name: String, detail: String, latency_us: i64) -> i64 {
        obs_call(observer_router(o), obsrecordevent, kind(pid_id, name, detail, latency_us), obsidreply, 0)
    }

    /// Return all currently tracked process records ordered by registration ID.
    // !caps: (!io !actors)
    pub fn observer_processes(o: Observer) -> Vec<ObsProcess> {
        obs_call(observer_router(o), obsgetprocesses, None, obsprocessesreply, None)
    }

    /// Return the tracked ObsProcess record for target actor, or nil if not registered.
    // !caps: (!io !actors)
    pub fn observer_process_info<M>(o: Observer, target: Pid<M>) -> Option<ObsProcess> {
        obs_call(observer_router(o), obsgetprocessinfo, target.to_string()(), obsprocinforeply, None)
    }

    /// Return aggregate live/dead/crash/throughput/ring-buffer summary metrics.
    // !caps: (!io !actors)
    pub fn observer_summary(o: Observer) -> ObsSummary {
        obs_call(observer_router(o), obsgetsummary, None, obssummaryreply, make_obssummary(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0))
    }

    /// Return internal dead-queue and monitor-table telemetry for verifying bounded memory invariants.
    // !caps: (!io !actors)
    pub fn observer_internals(o: Observer) -> ObsInternals {
        obs_call(observer_router(o), obsgetinternals, None, obsinternalsreply, make_obsinternals(0, 0, 0, 0))
    }

    /// Register or update a supervisor node in the topology tree and monitor its pid.
    /// Returns the assigned supervisor ID.
    // !caps: (!io !actors)
    pub fn observer_register_supervisor<M>(o: Observer, sup_pid: Pid<M>, name: String, strategy: String, parent_id: i64, children: Vec<i64>, restarts: i64, health: String) -> i64 {
        let router = observer_router(o);
        if (!al_truthy(&(__acr_rt_pid_alive(router)))) {
            panic!("{}", "acr_observer: engine rpc timeout");
        } else {
            let key = sup_pid.to_string();
            let proxy = spawn_target_proxy(sup_pid, router, key);
            obs_call(router, obsregsup, key(proxy, name, strategy, parent_id, children, restarts, health), obsidreply, 0)
        }
    }

    /// Remove supervisor node sup-pid from the observer topology registry.
    // !caps: (!io !actors)
    pub fn observer_unregister_supervisor<M>(o: Observer, sup_pid: Pid<M>) -> bool {
        obs_call(observer_router(o), obsunregsup, sup_pid.to_string()(), obsack, None)
    }

    /// Increment the restart counter of supervisor sup-id and record a restart event in the ring buffer.
    // !caps: (!io !actors)
    pub fn observer_record_restart(o: Observer, sup_id: i64, detail: String) -> bool {
        obs_call(observer_router(o), obsrecordrestart, sup_id(detail), obsack, None)
    }

    /// Return all registered supervisor nodes ordered by supervisor ID.
    // !caps: (!io !actors)
    pub fn observer_tree(o: Observer) -> Vec<ObsSupNode> {
        obs_call(observer_router(o), obsgettree, None, obstreereply, None)
    }

    /// Return the latest retained events from the bounded ring buffer in chronological order.
    // !caps: (!io !actors)
    pub fn observer_events(o: Observer) -> Vec<ObsEvent> {
        obs_call(observer_router(o), obsgetevents, None, obseventsreply, None)
    }

}

