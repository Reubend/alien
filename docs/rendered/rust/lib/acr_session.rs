// [Alien pure view (rust) | 40 fns, 13 structs | 30 effectful]
// effects: spawn=5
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

pub mod acr_session {
    // export: sessionclosed, make-sessionclosed, sessionclosed-p, sessionclosed-reason, sessionreply, make-sessionreply, sessionreply-p, sessionreply-value, sessionresult, replychan, session-spawn, session-spawn-bounded, session-close, session-call, sessionwire, sessionpeer, session-send, session-recv, select, offer, offer-p, offer-right, session-select, session-offer, boundedchan, boundedreceiver, bounded-chan-new, bounded-chan-send, bounded-chan-recv, bounded-chan-close, protocol, protocolstep, protocolend, protocolsend, protocolrecv, protocoloffer, protocolselect, protocol-dual, protocol-compatible-p, protocol-deadlock-free-p

    /// In-band terminal result for an abandoned, crashed or closed session.
    pub struct SessionClosed {
        pub reason: Symbol,
    }

    pub fn make_sessionclosed(reason: Symbol) -> SessionClosed {
        SessionClosed { reason }
    }

    /// A success wrapper distinguishes even a nil payload from abandonment.
    pub struct SessionReply<A> {
        pub value: A,
    }

    pub fn make_sessionreply<A>(value: A) -> SessionReply<A> {
        SessionReply { value }
    }

    /// Result of a reply or receive, including peer failure.
    pub type SessionResult<A> = AlienVal<(SessionReply<A>, SessionClosed)>;

    /// Per-call wire envelope. The fresh worker pid is the correlation key.
    #[derive(Debug, Clone, PartialEq)]
    pub enum ReplyFrame<A> {
        SessionAnswer(Pid<Symbol>, SessionResult<A>),
    }

    /// A private-to-the-call, typed destination for the worker's single reply.
    pub type ReplyChan<A> = Pid<ReplyFrame<A>>;

    /// Wire protocol for a credited binary conversation (excluding runtime DOWN notices).
    #[derive(Debug, Clone, PartialEq)]
    pub enum SessionWire<A> {
        SessionData(Pid<Symbol>, A),
        Select(Pid<Symbol>, bool),
        SessionAck(Pid<Symbol>, i64),
        SessionPending(Pid<Symbol>, i64),
        SessionPeerDown(Pid<Symbol>, Symbol),
    }

    /// The accepted arm of an external choice.
    pub struct Offer {
        pub right: bool,
    }

    pub fn make_offer(right: bool) -> Offer {
        Offer { right }
    }

    /// The two wire types are fixed together so data receives infer the payload
    /// from the endpoint, not from an unrelated caller-chosen return annotation.
    /// gate is an endpoint-local sentinel actor retired synchronously the instant
    /// this endpoint consumes its peer's terminal DOWN, cleanly separating an
    /// already-consumed DOWN from one still in flight in rt_acr_reap_actor.
    pub struct SessionPeer<Incoming, Outgoing> {
        pub local: Pid<SessionWire<Incoming>>,
        pub remote: Pid<SessionWire<Outgoing>>,
        pub remote_id: Pid<Symbol>,
        pub capacity: i64,
        pub gate: Pid<Symbol>,
    }

    pub fn make_sessionpeer<Incoming, Outgoing>(local: Pid<SessionWire<Incoming>>, remote: Pid<SessionWire<Outgoing>>, remote_id: Pid<Symbol>, capacity: i64, gate: Pid<Symbol>) -> SessionPeer<Incoming, Outgoing> {
        SessionPeer { local, remote, remote_id, capacity, gate }
    }

    /// Endpoint-local sentinel actor: exits on 'close (when its owning endpoint consumes
    /// peer DOWN) or when its owner exits, leaving zero leaked actors or stale mail.
    // local
    // !caps: !actors
    fn session_gate_loop(owner: Pid<Symbol>) -> bool {
        let __xar_msg = recv(); // recv-match
        if (__xar_msg == sym("close")) {
            true
        } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|from| (from == owner))(head(tail(__xar_msg)))) {
            let from = head(tail(__xar_msg));
            true
        } else {
            None
        }
    }

    /// Spawn a sentinel gate actor bound to owner's lifetime.
    // local
    // !caps: !actors
    fn session_spawn_gate(owner: Pid<Symbol>) -> Pid<Symbol> {
        spawn(
            (|| {
                monitor(owner);
                session_gate_loop(owner)
            }),
            None
        )
    }

    /// Discard any unread mail in an exiting worker's private mailbox before retiring its gate
    /// so ALIEN_ACR_MAX_MBOX=4 always has headroom for the gate's DOWN notice.
    // local
    // !caps: !actors
    fn session_drain_all() -> bool {
        let __xar_msg = recv_timeout(0); // recv-match
        match __xar_msg {
            None => {
                true
            }
            Some(__xar_m) => {
                match __xar_m {
                    _ => {
                        session_drain_all()
                    }
                }
            }
        }
    }

    /// Synchronously retire gate and consume its DOWN so (__acr_rt_pid_alive gate) is guaranteed
    /// nil before returning and zero stale notices or live-actor slots remain.
    // local
    // !caps: !actors
    fn session_retire_gate(gate: Pid<Symbol>) -> bool {
        if (!al_truthy(&(__acr_rt_pid_alive(gate)))) {
            true
        } else {
            monitor(gate);
            send(gate, sym("close"));
            await_down(gate);
            true
        }
    }

    /// Start a local typed worker with an explicit per-lane credit window.
    /// Each endpoint monitors its peer; call session-close or receive DOWN to finish cleanly.
    // !caps: (!actors !e)
    pub fn session_spawn_bounded<Incoming, Outgoing, Ignored>(capacity: i64, worker: impl Fn(SessionPeer<Outgoing, Incoming>) -> Ignored) -> SessionPeer<Incoming, Outgoing> {
        if (capacity <= 0) {
            panic!("{}", "session-spawn-bounded: capacity must be positive");
        } else {
            let owner_id: Pid<Symbol> = self_();
            let owner: Pid<SessionWire<Incoming>> = self_();
            let owner_gate = session_spawn_gate(owner_id);
            let raw_peer = spawn(
                (|| {
                    monitor(owner);
                    let local: Pid<SessionWire<Outgoing>> = self_();
                    let local_id: Pid<Symbol> = self_();
                    let peer_gate = session_spawn_gate(local_id);
                    send(local, acr_session::SessionWire::SessionAck(owner_id, capacity));
                    worker(make_sessionpeer(local, owner, owner_id, capacity, peer_gate));
                    session_drain_all();
                    session_retire_gate(peer_gate)
                }),
                None
            );
            let peer_id: Pid<Symbol> = raw_peer;
            let peer: Pid<SessionWire<Outgoing>> = raw_peer;
            monitor(peer);
            send(owner, acr_session::SessionWire::SessionAck(peer_id, capacity));
            make_sessionpeer(owner, peer, peer_id, capacity, owner_gate)
        }
    }

    /// Start a local typed worker with a default credit window of 2 per lane
    /// (safe under ALIEN_ACR_MAX_MBOX=4).
    // !caps: (!actors !e)
    pub fn session_spawn<Incoming, Outgoing, Ignored>(worker: impl Fn(SessionPeer<Outgoing, Incoming>) -> Ignored) -> SessionPeer<Incoming, Outgoing> {
        session_spawn_bounded(2, worker)
    }

    /// Consume the worker's terminal notification so successful calls leave no DOWN behind.
    // local
    // !caps: !actors
    fn await_down<M>(peer: Pid<M>) -> Symbol {
        let __xar_msg = recv(); // recv-match
        if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|from, reason| (from == peer))(head(tail(__xar_msg)), head(tail(tail(__xar_msg))))) {
            let from = head(tail(__xar_msg));
            let reason = head(tail(tail(__xar_msg)));
            reason
        } else {
            None
        }
    }

    /// Run a call in a fresh, gated worker. Returning nil abandons the reply;
    /// returning a result publishes it once, before the worker exits. Crashes
    /// and normal abandonment need no timeout or cooperation from the worker.
    // !caps: (!actors !e)
    pub fn session_call<Req, Res>(handler: impl Fn(Req) -> Option<SessionResult<Res>>, request: Req) -> SessionResult<Res> {
        let reply_to: ReplyChan<Res> = self_();
        let worker: Pid<Symbol> = spawn(
            (|| {
                monitor(reply_to);
                let __xar_msg = recv(); // recv-match
                if (__xar_msg == sym("start")) {
                    let result = handler(request);
                    if result.is_none() {
                        None
                    } else {
                        send(reply_to, acr_session::ReplyFrame::SessionAnswer(self_(), result))
                    }
                } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
                    (|from| (from == reply_to))(head(tail(__xar_msg)))) {
                    let from = head(tail(__xar_msg));
                    None
                } else {
                    None
                }
            }),
            None
        );
        monitor(worker);
        send(worker, sym("start"));
        let __xar_msg = recv(); // recv-match
        if (matches!(__xar_msg, acr_session::ReplyFrame::SessionAnswer(..)) &&
            (|from, result| (from == worker))(__xar_msg.from, __xar_msg.result)) {
            let from = __xar_msg.from;
            let result = __xar_msg.result;
            await_down(worker);
            result
        } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|from, reason| (from == worker))(head(tail(__xar_msg)), head(tail(tail(__xar_msg))))) {
            let from = head(tail(__xar_msg));
            let reason = head(tail(tail(__xar_msg)));
            make_sessionclosed(reason)
        } else {
            None
        }
    }

    /// Drain any queued credit acks and local pending credit counters from peer without blocking.
    // local
    // !caps: !actors
    fn session_drain_acks<M>(peer: Pid<M>) -> bool {
        let __xar_msg = recv_timeout(0); // recv-match
        match __xar_msg {
            None => {
                true
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_session::SessionWire::SessionAck(from, _) if (from == peer) => {
                        session_drain_acks(peer)
                    }
                    acr_session::SessionWire::SessionPending(from, _) if (from == peer) => {
                        session_drain_acks(peer)
                    }
                    _ => None
                }
            }
        }
    }

    /// Pop any local unacknowledged receive count for peer without blocking.
    // local
    // !caps: !actors
    fn session_pop_pending<M>(peer: Pid<M>) -> i64 {
        let __xar_msg = recv_timeout(0); // recv-match
        match __xar_msg {
            None => {
                0
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_session::SessionWire::SessionPending(from, count) if (from == peer) => {
                        count
                    }
                    _ => None
                }
            }
        }
    }

    /// Batch returned credits by the lane capacity so at most one SessionAck is ever in flight per lane
    /// and endpoint mailbox occupancy never exceeds capacity + 2 (so capacity 2 fits ALIEN_ACR_MAX_MBOX=4).
    // local
    // !caps: !actors
    fn session_return_credit<A, B>(owner: Pid<SessionWire<A>>, peer: Pid<SessionWire<B>>, peer_id: Pid<Symbol>, cap: i64) -> bool {
        if (cap <= 1) {
            send(peer, acr_session::SessionWire::SessionAck(self_(), 1));
            true
        } else {
            let n = al_wrap((session_pop_pending(peer) + 1));
            if (n >= cap) {
                send(peer, acr_session::SessionWire::SessionAck(self_(), n));
                true
            } else {
                send(owner, acr_session::SessionWire::SessionPending(peer_id, n));
                true
            }
        }
    }

    /// Spend one outgoing credit before sending a frame; record peer DOWN if observed, and fail
    /// immediately if this endpoint's gate is already retired (peer DOWN already consumed).
    // local
    // !caps: !actors
    fn session_spend<A, B>(endpoint: SessionPeer<A, B>) -> bool {
        let owner = sessionpeer_local(endpoint);
        let peer = sessionpeer_remote(endpoint);
        let gate = sessionpeer_gate(endpoint);
        if ((!(self_() == owner)) || (!al_truthy(&(__acr_rt_pid_alive(gate))))) {
            None
        } else {
            let dead = {
                let __xar_msg = recv_timeout(0); // recv-match
                match __xar_msg {
                    None => {
                        None
                    }
                    Some(__xar_m) => {
                        if (matches!(__xar_m, acr_session::SessionWire::SessionPeerDown(..)) &&
                            (|from, reason| (from == peer))(__xar_m.from, __xar_m.reason)) {
                            let from = __xar_m.from;
                            let reason = __xar_m.reason;
                            send(owner, acr_session::SessionWire::SessionPeerDown(from, reason));
                            true
                        } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                            (|from, reason| (from == peer))(head(tail(__xar_m)), head(tail(tail(__xar_m))))) {
                            let from = head(tail(__xar_m));
                            let reason = head(tail(tail(__xar_m)));
                            session_drain_acks(peer);
                            send(owner, acr_session::SessionWire::SessionPeerDown(from, reason));
                            true
                        } else {
                            None
                        }
                    }
                }
            };
            if al_truthy(&(dead)) {
                None
            } else {
                let __xar_msg = recv(); // recv-match
                if (matches!(__xar_msg, acr_session::SessionWire::SessionAck(..)) &&
                    (|from, count| (from == peer))(__xar_msg.from, __xar_msg.count)) {
                    let from = __xar_msg.from;
                    let count = __xar_msg.count;
                    if (count > 1) {
                        send(owner, acr_session::SessionWire::SessionAck(from, al_wrap((count - 1))));
                    }
                    true
                } else if (matches!(__xar_msg, acr_session::SessionWire::SessionPeerDown(..)) &&
                    (|from, reason| (from == peer))(__xar_msg.from, __xar_msg.reason)) {
                    let from = __xar_msg.from;
                    let reason = __xar_msg.reason;
                    send(owner, acr_session::SessionWire::SessionPeerDown(from, reason));
                    None
                } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
                    (|from, reason| (from == peer))(head(tail(__xar_msg)), head(tail(tail(__xar_msg))))) {
                    let from = head(tail(__xar_msg));
                    let reason = head(tail(tail(__xar_msg)));
                    session_drain_acks(peer);
                    send(owner, acr_session::SessionWire::SessionPeerDown(from, reason));
                    None
                } else {
                    None
                }
            }
        }
    }

    /// Send a credited typed data step to the peer in a local session.
    // !caps: !actors
    pub fn session_send<A, B>(endpoint: SessionPeer<A, B>, value: B) -> bool {
        if al_truthy(&(session_spend(endpoint))) {
            send(sessionpeer_remote(endpoint), acr_session::SessionWire::SessionData(self_(), value));
            true
        } else {
            None
        }
    }

    /// Receive the next frame from a monitored peer, returning batched credit. A choice
    /// in a data step is an error, rather than a message to skip past.
    // !caps: !actors
    pub fn session_recv<A, B>(endpoint: SessionPeer<A, B>) -> SessionResult<A> {
        let owner = sessionpeer_local(endpoint);
        let peer = sessionpeer_remote(endpoint);
        let peer_id = sessionpeer_remote_id(endpoint);
        let cap = sessionpeer_capacity(endpoint);
        let gate = sessionpeer_gate(endpoint);
        if (!(self_() == owner)) {
            make_sessionclosed(sym("not-owner"))
        } else if (!al_truthy(&(__acr_rt_pid_alive(gate)))) {
            make_sessionclosed(sym("closed"))
        } else {
            let __xar_msg = recv(); // recv-match
            if (matches!(__xar_msg, acr_session::SessionWire::SessionData(..)) &&
                (|from, value| (from == peer))(__xar_msg.from, __xar_msg.value)) {
                let from = __xar_msg.from;
                let value = __xar_msg.value;
                session_return_credit(owner, peer, peer_id, cap);
                make_sessionreply(value)
            } else if (matches!(__xar_msg, acr_session::SessionWire::Select(..)) &&
                (|from| (from == peer))(__xar_msg.from)) {
                let from = __xar_msg.from;
                session_return_credit(owner, peer, peer_id, cap);
                make_sessionclosed(sym("protocol"))
            } else if (matches!(__xar_msg, acr_session::SessionWire::SessionPeerDown(..)) &&
                (|from, reason| (from == peer))(__xar_msg.from, __xar_msg.reason)) {
                let from = __xar_msg.from;
                let reason = __xar_msg.reason;
                session_drain_acks(peer);
                session_retire_gate(gate);
                make_sessionclosed(reason)
            } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
                (|from, reason| (from == peer))(head(tail(__xar_msg)), head(tail(tail(__xar_msg))))) {
                let from = head(tail(__xar_msg));
                let reason = head(tail(tail(__xar_msg)));
                session_drain_acks(peer);
                session_retire_gate(gate);
                make_sessionclosed(reason)
            } else {
                None
            }
        }
    }

    /// Choose the next branch (nil left, t right) for both session participants.
    // !caps: !actors
    pub fn session_select<A, B>(endpoint: SessionPeer<A, B>, right: bool) -> bool {
        if al_truthy(&(session_spend(endpoint))) {
            send(sessionpeer_remote(endpoint), acr_session::SessionWire::Select(self_(), right));
            true
        } else {
            None
        }
    }

    /// Accept the peer's choice, returning batched credit, or report a wrong step or peer exit.
    // !caps: !actors
    pub fn session_offer<A, B>(endpoint: SessionPeer<A, B>) -> AlienVal<(Offer, SessionClosed)> {
        let owner = sessionpeer_local(endpoint);
        let peer = sessionpeer_remote(endpoint);
        let peer_id = sessionpeer_remote_id(endpoint);
        let cap = sessionpeer_capacity(endpoint);
        let gate = sessionpeer_gate(endpoint);
        if (!(self_() == owner)) {
            make_sessionclosed(sym("not-owner"))
        } else if (!al_truthy(&(__acr_rt_pid_alive(gate)))) {
            make_sessionclosed(sym("closed"))
        } else {
            let __xar_msg = recv(); // recv-match
            if (matches!(__xar_msg, acr_session::SessionWire::Select(..)) &&
                (|from, right| (from == peer))(__xar_msg.from, __xar_msg.right)) {
                let from = __xar_msg.from;
                let right = __xar_msg.right;
                session_return_credit(owner, peer, peer_id, cap);
                make_offer(right)
            } else if (matches!(__xar_msg, acr_session::SessionWire::SessionData(..)) &&
                (|from| (from == peer))(__xar_msg.from)) {
                let from = __xar_msg.from;
                session_return_credit(owner, peer, peer_id, cap);
                make_sessionclosed(sym("protocol"))
            } else if (matches!(__xar_msg, acr_session::SessionWire::SessionPeerDown(..)) &&
                (|from, reason| (from == peer))(__xar_msg.from, __xar_msg.reason)) {
                let from = __xar_msg.from;
                let reason = __xar_msg.reason;
                session_drain_acks(peer);
                session_retire_gate(gate);
                make_sessionclosed(reason)
            } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
                (|from, reason| (from == peer))(head(tail(__xar_msg)), head(tail(tail(__xar_msg))))) {
                let from = head(tail(__xar_msg));
                let reason = head(tail(tail(__xar_msg)));
                session_drain_acks(peer);
                session_retire_gate(gate);
                make_sessionclosed(reason)
            } else {
                None
            }
        }
    }

    /// Drain remaining peer frames and credits until the peer's terminal DOWN arrives,
    /// then retire the endpoint gate so subsequent calls return SessionClosed 'closed immediately.
    // local
    // !caps: !actors
    fn session_join_peer<M>(peer: Pid<M>, gate: Pid<Symbol>) -> AlienVal<(bool, SessionClosed)> {
        let __xar_msg = recv(); // recv-match
        if (matches!(__xar_msg, acr_session::SessionWire::SessionPeerDown(..)) &&
            (|from, reason| (from == peer))(__xar_msg.from, __xar_msg.reason)) {
            let from = __xar_msg.from;
            let reason = __xar_msg.reason;
            session_drain_acks(peer);
            session_retire_gate(gate);
            if al_eq(reason, sym("normal")) {
                true
            } else {
                make_sessionclosed(reason)
            }
        } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|from, reason| (from == peer))(head(tail(__xar_msg)), head(tail(tail(__xar_msg))))) {
            let from = head(tail(__xar_msg));
            let reason = head(tail(tail(__xar_msg)));
            session_drain_acks(peer);
            session_retire_gate(gate);
            if al_eq(reason, sym("normal")) {
                true
            } else {
                make_sessionclosed(reason)
            }
        } else if (matches!(__xar_msg, acr_session::SessionWire::SessionAck(..)) &&
            (|from| (from == peer))(__xar_msg.from)) {
            let from = __xar_msg.from;
            session_join_peer(peer, gate)
        } else if (matches!(__xar_msg, acr_session::SessionWire::SessionPending(..)) &&
            (|from| (from == peer))(__xar_msg.from)) {
            let from = __xar_msg.from;
            session_join_peer(peer, gate)
        } else if (matches!(__xar_msg, acr_session::SessionWire::SessionData(..)) &&
            (|from| (from == peer))(__xar_msg.from)) {
            let from = __xar_msg.from;
            session_join_peer(peer, gate)
        } else if (matches!(__xar_msg, acr_session::SessionWire::Select(..)) &&
            (|from| (from == peer))(__xar_msg.from)) {
            let from = __xar_msg.from;
            session_join_peer(peer, gate)
        } else {
            None
        }
    }

    /// Finish a local session cleanly when the owner ends on send/select, draining
    /// remaining credits and consuming the peer's DOWN notice with zero stale messages.
    // !caps: !actors
    pub fn session_close<A, B>(endpoint: SessionPeer<A, B>) -> AlienVal<(bool, SessionClosed)> {
        let peer = sessionpeer_remote(endpoint);
        let gate = sessionpeer_gate(endpoint);
        if (!(self_() == sessionpeer_local(endpoint))) {
            make_sessionclosed(sym("not-owner"))
        } else if (!al_truthy(&(__acr_rt_pid_alive(gate)))) {
            make_sessionclosed(sym("closed"))
        } else {
            session_join_peer(peer, gate)
        }
    }

    /// The private consumer inbox holds only credited data, EOF, producer abort, and local batch count.
    #[derive(Debug, Clone, PartialEq)]
    pub enum BoundedFrame<A> {
        BoundedItem(A),
        BoundedEnd,
        BoundedAbort(Symbol),
        BoundedPending(i64),
    }

    /// Single-shot acknowledgement from the coordinator to the producer, also used once as its start-up notice.
    #[derive(Debug, Clone, PartialEq)]
    pub enum ChanReply {
        ChanAck(Pid<Symbol>, AlienVal<(bool, SessionClosed)>),
    }

    /// Pending producer payload parked at the coordinator while credits == 0 (supports nil payloads).
    #[derive(Debug, Clone, PartialEq)]
    pub enum PendingSend<A> {
        NoPendingSend,
        HasPendingSend(A),
    }

    /// Messages delivered to the per-channel credit and atomic handoff coordinator.
    #[derive(Debug, Clone, PartialEq)]
    pub enum ChanCtrlMsg<A> {
        ChanSendReq(Pid<ChanReply>, A),
        ChanCloseReq(Pid<ChanReply>),
        ChanCredit(Pid<Symbol>, i64),
        ChanDrained(Pid<Symbol>),
    }

    /// An actor-local SPSC writer backed by a monitored credit and handoff coordinator.
    pub struct BoundedChan<A> {
        pub owner: Pid<ChanReply>,
        pub ctrl: Pid<ChanCtrlMsg<A>>,
        pub capacity: i64,
    }

    pub fn make_boundedchan<A>(owner: Pid<ChanReply>, ctrl: Pid<ChanCtrlMsg<A>>, capacity: i64) -> BoundedChan<A> {
        BoundedChan { owner, ctrl, capacity }
    }

    /// The read capability belongs to the private consumer worker.
    pub struct BoundedReceiver<A> {
        pub reader: Pid<BoundedFrame<A>>,
        pub ctrl: Pid<ChanCtrlMsg<A>>,
        pub batch: i64,
    }

    pub fn make_boundedreceiver<A>(reader: Pid<BoundedFrame<A>>, ctrl: Pid<ChanCtrlMsg<A>>, batch: i64) -> BoundedReceiver<A> {
        BoundedReceiver { reader, ctrl, batch }
    }

    /// Return t iff the coordinator holds an unacknowledged producer send waiting for credit.
    // local
    fn pending_send_p<A>(ps: PendingSend<A>) -> bool {
        match ps {
            acr_session::PendingSend::HasPendingSend(_) => {
                true
            }
            acr_session::PendingSend::NoPendingSend => {
                None
            }
        }
    }

    /// After the producer exits without completing EOF, wait until a free slot is guaranteed (via credit
    /// return if sent is nil), deliver BoundedAbort once, and exit once the consumer exits.
    // local
    // !caps: !actors
    fn chan_ctrl_owner_dead<A>(worker: Pid<BoundedFrame<A>>, reason: Symbol, sent: bool) -> bool {
        let __xar_msg = recv(); // recv-match
        if (matches!(__xar_msg, acr_session::ChanCtrlMsg::ChanCredit(..)) &&
            (|from| (from == worker))(__xar_msg.from)) {
            let from = __xar_msg.from;
            if al_truthy(&(sent)) {
                chan_ctrl_owner_dead(worker, reason, true)
            } else {
                send(worker, acr_session::BoundedFrame::BoundedAbort(reason));
                chan_ctrl_owner_dead(worker, reason, true)
            }
        } else if (matches!(__xar_msg, acr_session::ChanCtrlMsg::ChanDrained(..)) &&
            (|from| (from == worker))(__xar_msg.from)) {
            let from = __xar_msg.from;
            chan_ctrl_owner_dead(worker, reason, true)
        } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|from| (from == worker))(head(tail(__xar_msg)))) {
            let from = head(tail(__xar_msg));
            true
        } else {
            None
        }
    }

    /// After the consumer dies before close, answer further sends immediately with SessionClosed;
    /// answer the producer's close the same way and exit, or exit once the producer terminates.
    // local
    // !caps: !actors
    fn chan_ctrl_dead(owner: Pid<ChanReply>, reason: Symbol) -> bool {
        let __xar_msg = recv(); // recv-match
        if matches!(__xar_msg, acr_session::ChanCtrlMsg::ChanSendReq(..)) {
            let reply = __xar_msg.reply;
            send(reply, acr_session::ChanReply::ChanAck(self_(), make_sessionclosed(reason)));
            chan_ctrl_dead(owner, reason)
        } else if matches!(__xar_msg, acr_session::ChanCtrlMsg::ChanCloseReq(..)) {
            let reply = __xar_msg.reply;
            send(reply, acr_session::ChanReply::ChanAck(self_(), make_sessionclosed(reason)));
            true
        } else if matches!(__xar_msg, acr_session::ChanCtrlMsg::ChanCredit(..)) {
            chan_ctrl_dead(owner, reason)
        } else if matches!(__xar_msg, acr_session::ChanCtrlMsg::ChanDrained(..)) {
            chan_ctrl_dead(owner, reason)
        } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|from| (from == owner))(head(tail(__xar_msg)))) {
            let from = head(tail(__xar_msg));
            true
        } else {
            None
        }
    }

    /// Wait for consumer exit after BoundedEnd has already been delivered atomically by the coordinator, then
    /// answer the close and exit. If the producer dies first, the consumer already has BoundedEnd and exits cleanly.
    // local
    // !caps: !actors
    fn chan_ctrl_joining<A>(owner: Pid<ChanReply>, worker: Pid<BoundedFrame<A>>, drained: bool) -> bool {
        let __xar_msg = recv(); // recv-match
        if (matches!(__xar_msg, acr_session::ChanCtrlMsg::ChanCredit(..)) &&
            (|from| (from == worker))(__xar_msg.from)) {
            let from = __xar_msg.from;
            chan_ctrl_joining(owner, worker, drained)
        } else if (matches!(__xar_msg, acr_session::ChanCtrlMsg::ChanDrained(..)) &&
            (|from| (from == worker))(__xar_msg.from)) {
            let from = __xar_msg.from;
            chan_ctrl_joining(owner, worker, true)
        } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|from, reason| (from == worker))(head(tail(__xar_msg)), head(tail(tail(__xar_msg))))) {
            let from = head(tail(__xar_msg));
            let reason = head(tail(tail(__xar_msg)));
            if (al_truthy(&(drained)) && al_eq(reason, sym("normal"))) {
                send(owner, acr_session::ChanReply::ChanAck(self_(), true));
            } else {
                send(owner, acr_session::ChanReply::ChanAck(self_(), make_sessionclosed(reason)));
            }
            true
        } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|from| (from == owner))(head(tail(__xar_msg)))) {
            let from = head(tail(__xar_msg));
            true
        } else {
            None
        }
    }

    /// Receive the next control or lifecycle event for the bounded channel coordinator.
    // local
    // !caps: !actors
    fn chan_ctrl_recv<A>(owner: Pid<ChanReply>, worker: Pid<BoundedFrame<A>>, credits: i64, pending_send: PendingSend<A>, waiting_close: bool) -> bool {
        let __xar_msg = recv(); // recv-match
        if matches!(__xar_msg, acr_session::ChanCtrlMsg::ChanSendReq(..)) {
            let reply = __xar_msg.reply;
            let value = __xar_msg.value;
            if (credits > 0) {
                send(worker, acr_session::BoundedFrame::BoundedItem(value));
                send(reply, acr_session::ChanReply::ChanAck(self_(), true));
                chan_ctrl_loop(owner, worker, al_wrap((credits - 1)), acr_session::PendingSend::NoPendingSend, None)
            } else {
                chan_ctrl_loop(owner, worker, credits, acr_session::PendingSend::HasPendingSend(value), None)
            }
        } else if matches!(__xar_msg, acr_session::ChanCtrlMsg::ChanCloseReq(..)) {
            let _reply = __xar_msg.reply;
            if (credits > 0) {
                send(worker, acr_session::BoundedFrame::BoundedEnd);
                chan_ctrl_joining(owner, worker, None)
            } else {
                chan_ctrl_loop(owner, worker, credits, acr_session::PendingSend::NoPendingSend, true)
            }
        } else if (matches!(__xar_msg, acr_session::ChanCtrlMsg::ChanCredit(..)) &&
            (|from, count| (from == worker))(__xar_msg.from, __xar_msg.count)) {
            let from = __xar_msg.from;
            let count = __xar_msg.count;
            chan_ctrl_loop(owner, worker, al_wrap((credits + count)), pending_send, waiting_close)
        } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|from, reason| (from == worker))(head(tail(__xar_msg)), head(tail(tail(__xar_msg))))) {
            let from = head(tail(__xar_msg));
            let reason = head(tail(tail(__xar_msg)));
            if al_truthy(&(waiting_close)) {
                send(owner, acr_session::ChanReply::ChanAck(self_(), make_sessionclosed(reason)));
                true
            } else if al_truthy(&(pending_send_p(pending_send))) {
                send(owner, acr_session::ChanReply::ChanAck(self_(), make_sessionclosed(reason)));
                chan_ctrl_dead(owner, reason)
            } else {
                chan_ctrl_dead(owner, reason)
            }
        } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|from, reason| (from == owner))(head(tail(__xar_msg)), head(tail(tail(__xar_msg))))) {
            let from = head(tail(__xar_msg));
            let reason = head(tail(tail(__xar_msg)));
            if (credits > 0) {
                send(worker, acr_session::BoundedFrame::BoundedAbort(reason));
                chan_ctrl_owner_dead(worker, reason, true)
            } else {
                chan_ctrl_owner_dead(worker, reason, None)
            }
        } else {
            None
        }
    }

    /// Coordinate bounded channel credits and atomic frame/EOF handoff so credits never leak when a
    /// producer raises or dies, consumer mailboxes never exceed capacity, and neither side is orphaned.
    // local
    // !caps: !actors
    fn chan_ctrl_loop<A>(owner: Pid<ChanReply>, worker: Pid<BoundedFrame<A>>, credits: i64, pending_send: PendingSend<A>, waiting_close: bool) -> bool {
        match pending_send {
            acr_session::PendingSend::HasPendingSend(value) => {
                if (credits > 0) {
                    send(worker, acr_session::BoundedFrame::BoundedItem(value));
                    send(owner, acr_session::ChanReply::ChanAck(self_(), true));
                    chan_ctrl_loop(owner, worker, al_wrap((credits - 1)), acr_session::PendingSend::NoPendingSend, None)
                } else {
                    chan_ctrl_recv(owner, worker, credits, pending_send, None)
                }
            }
            acr_session::PendingSend::NoPendingSend => {
                if (al_truthy(&(waiting_close)) && (credits > 0)) {
                    send(worker, acr_session::BoundedFrame::BoundedEnd);
                    chan_ctrl_joining(owner, worker, None)
                } else {
                    chan_ctrl_recv(owner, worker, credits, pending_send, waiting_close)
                }
            }
        }
    }

    /// Start a credit coordinator that spawns and monitors the private consumer itself and then reports ready, so
    /// neither actor can be orphaned: a producer that dies at any point leaves the coordinator to abort the consumer,
    /// and a failed consumer spawn ends the coordinator, which this call raises as an error. Consumer credit returns
    /// are batched at ceil(capacity/2) so at most 2 credit messages can be in flight, preserving mailbox headroom
    /// for DOWN even when capacity == ALIEN_ACR_MAX_MBOX.
    // !caps: (!actors !e)
    pub fn bounded_chan_new<A, Ignored>(capacity: i64, consume: impl Fn(BoundedReceiver<A>) -> Ignored) -> BoundedChan<A> {
        if (capacity <= 0) {
            panic!("{}", "bounded-chan-new: capacity must be positive");
        } else {
            let owner: Pid<ChanReply> = self_();
            let batch = al_wrap((al_wrap(al_div(capacity, 2)) + (capacity & 1)));
            let ctrl: Pid<ChanCtrlMsg<A>> = spawn(
                (|| {
                    monitor(owner);
                    let me: Pid<ChanCtrlMsg<A>> = self_();
                    let raw_worker = spawn(
                        (|| {
                            let reader: Pid<BoundedFrame<A>> = self_();
                            consume(make_boundedreceiver(reader, me, batch))
                        }),
                        None
                    );
                    let worker: Pid<BoundedFrame<A>> = raw_worker;
                    monitor(worker);
                    send(owner, acr_session::ChanReply::ChanAck(self_(), true));
                    chan_ctrl_loop(owner, worker, capacity, acr_session::PendingSend::NoPendingSend, None)
                }),
                None
            );
            monitor(ctrl);
            let __xar_msg = recv(); // recv-match
            if (matches!(__xar_msg, acr_session::ChanReply::ChanAck(..)) &&
                (|from| (from == ctrl))(__xar_msg.from)) {
                let from = __xar_msg.from;
                make_boundedchan(owner, ctrl, capacity)
            } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
                (|from, reason| (from == ctrl))(head(tail(__xar_msg)), head(tail(tail(__xar_msg))))) {
                let from = head(tail(__xar_msg));
                let reason = head(tail(tail(__xar_msg)));
                panic!("{}", concat("bounded-chan-new: coordinator exited before start: ", reason.to_string()));
            } else {
                None
            }
        }
    }

    /// Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_pid_alive) p).
    /// Calls (self) so stock -O2 leaf inlining never eliminates the direct call site.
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

    /// Answer an operation on a coordinator that has exited. A finished close already consumed its DOWN; the DOWN
    /// of a coordinator that crashed or was killed is consumed here once it has arrived, reporting its reason.
    // local
    // !caps: !actors
    fn chan_exited_result<M>(ctrl: Pid<M>) -> SessionClosed {
        let __xar_msg = recv_timeout(0); // recv-match
        match __xar_msg {
            None => {
                make_sessionclosed(sym("closed"))
            }
            Some(__xar_m) => {
                if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                    (|from, reason| (from == ctrl))(head(tail(__xar_m)), head(tail(tail(__xar_m))))) {
                    let from = head(tail(__xar_m));
                    let reason = head(tail(tail(__xar_m)));
                    make_sessionclosed(reason)
                } else {
                    None
                }
            }
        }
    }

    /// Atomically enqueue an item through the coordinator, blocking only when no credit is available.
    /// Sends after SessionClosed or after close return SessionClosed immediately without blocking.
    // !caps: !actors
    pub fn bounded_chan_send<A>(ch: BoundedChan<A>, value: A) -> AlienVal<(bool, SessionClosed)> {
        let owner = boundedchan_owner(ch);
        let ctrl = boundedchan_ctrl(ch);
        if (!(self_() == owner)) {
            make_sessionclosed(sym("not-owner"))
        } else if (!al_truthy(&(__acr_rt_pid_alive(ctrl)))) {
            chan_exited_result(ctrl)
        } else {
            send(ctrl, acr_session::ChanCtrlMsg::ChanSendReq(owner, value));
            let __xar_msg = recv(); // recv-match
            if (matches!(__xar_msg, acr_session::ChanReply::ChanAck(..)) &&
                (|from, result| (from == ctrl))(__xar_msg.from, __xar_msg.result)) {
                let from = __xar_msg.from;
                let result = __xar_msg.result;
                result
            } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
                (|from, reason| (from == ctrl))(head(tail(__xar_msg)), head(tail(tail(__xar_msg))))) {
                let from = head(tail(__xar_msg));
                let reason = head(tail(tail(__xar_msg)));
                make_sessionclosed(reason)
            } else {
                None
            }
        }
    }

    /// Pop any local batched credit count without blocking.
    // local
    // !caps: !actors
    fn bounded_pop_pending() -> i64 {
        let __xar_msg = recv_timeout(0); // recv-match
        match __xar_msg {
            None => {
                0
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_session::BoundedFrame::BoundedPending(count) => {
                        count
                    }
                }
            }
        }
    }

    /// Consume the next item in FIFO order, batching credit returns so at most
    /// two credit messages can be in flight at once. EOF and producer abort are final.
    // !caps: !actors
    pub fn bounded_chan_recv<A>(receiver: BoundedReceiver<A>) -> SessionResult<A> {
        let reader = boundedreceiver_reader(receiver);
        let ctrl = boundedreceiver_ctrl(receiver);
        let batch = boundedreceiver_batch(receiver);
        if (!(self_() == reader)) {
            make_sessionclosed(sym("not-owner"))
        } else {
            let __xar_msg = recv(); // recv-match
            match __xar_msg {
                acr_session::BoundedFrame::BoundedItem(value) => {
                    if (batch <= 1) {
                        send(ctrl, acr_session::ChanCtrlMsg::ChanCredit(self_(), 1));
                    } else {
                        let n = al_wrap((bounded_pop_pending() + 1));
                        if (n >= batch) {
                            send(ctrl, acr_session::ChanCtrlMsg::ChanCredit(self_(), n));
                        } else {
                            send(reader, acr_session::BoundedFrame::BoundedPending(n));
                        }
                    }
                    make_sessionreply(value)
                }
                acr_session::BoundedFrame::BoundedEnd => {
                    bounded_pop_pending();
                    send(ctrl, acr_session::ChanCtrlMsg::ChanDrained(self_()));
                    make_sessionclosed(sym("closed"))
                }
                acr_session::BoundedFrame::BoundedAbort(reason) => {
                    bounded_pop_pending();
                    make_sessionclosed(reason)
                }
            }
        }
    }

    /// Atomically send credited EOF through the coordinator, join the consumer, and consume the coordinator's
    /// DOWN, so a finished close leaves no actor behind even in a long-lived producer. Closes or sends after
    /// close or SessionClosed return SessionClosed immediately without blocking.
    // !caps: !actors
    pub fn bounded_chan_close<A>(ch: BoundedChan<A>) -> AlienVal<(bool, SessionClosed)> {
        let owner = boundedchan_owner(ch);
        let ctrl = boundedchan_ctrl(ch);
        if (!(self_() == owner)) {
            make_sessionclosed(sym("not-owner"))
        } else if (!al_truthy(&(__acr_rt_pid_alive(ctrl)))) {
            chan_exited_result(ctrl)
        } else {
            send(ctrl, acr_session::ChanCtrlMsg::ChanCloseReq(owner));
            let __xar_msg = recv(); // recv-match
            if (matches!(__xar_msg, acr_session::ChanReply::ChanAck(..)) &&
                (|from, res| (from == ctrl))(__xar_msg.from, __xar_msg.result)) {
                let from = __xar_msg.from;
                let res = __xar_msg.result;
                await_down(ctrl);
                res
            } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
                (|from, reason| (from == ctrl))(head(tail(__xar_msg)), head(tail(tail(__xar_msg))))) {
                let from = head(tail(__xar_msg));
                let reason = head(tail(tail(__xar_msg)));
                make_sessionclosed(reason)
            } else {
                None
            }
        }
    }

    /// Finite graph node. Payload labels are application-level type names;
    /// choice edge order is significant (left then right).
    #[derive(Debug, Clone, PartialEq)]
    pub enum ProtocolStep {
        ProtocolEnd,
        ProtocolSend(Symbol, i64),
        ProtocolRecv(Symbol, i64),
        ProtocolOffer(i64, i64),
        ProtocolSelect(i64, i64),
    }

    /// Node zero is the initial state; edges are zero-based indices, including back edges.
    pub type Protocol = Vec<ProtocolStep>;

    /// Swap node directions without changing the graph topology or labels.
    // local
    fn dual_step(step: ProtocolStep) -> ProtocolStep {
        match step {
            acr_session::ProtocolStep::ProtocolEnd => {
                step
            }
            acr_session::ProtocolStep::ProtocolSend(label, next) => {
                acr_session::ProtocolStep::ProtocolRecv(label, next)
            }
            acr_session::ProtocolStep::ProtocolRecv(label, next) => {
                acr_session::ProtocolStep::ProtocolSend(label, next)
            }
            acr_session::ProtocolStep::ProtocolOffer(left, right) => {
                acr_session::ProtocolStep::ProtocolSelect(left, right)
            }
            acr_session::ProtocolStep::ProtocolSelect(left, right) => {
                acr_session::ProtocolStep::ProtocolOffer(left, right)
            }
        }
    }

    /// Build the vector of dual nodes in original index order without apply-arity limits.
    // local
    fn dual_nodes(p: Protocol, i: i64, n: i64, acc: Protocol) -> Protocol {
        if (i >= n) {
            acc
        } else {
            dual_nodes(p, al_wrap((i + 1)), n, map_put(acc, i, dual_step(al_at(p, i))))
        }
    }

    /// Construct the dual finite automaton, leaving malformed edges for validation.
    pub fn protocol_dual(p: Protocol) -> Protocol {
        dual_nodes(p, 0, p.len(), p)
    }

    /// Check that a state reference is valid before indexing.
    // local
    fn valid_index(i: i64, n: i64) -> bool {
        ((i >= 0) && (i < n))
    }

    /// Reject malformed edges, even in unreachable states.
    // local
    fn valid_nodes(p: Protocol, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else {
            if al_truthy(&({
                    match al_at(p, i) {
                        acr_session::ProtocolStep::ProtocolEnd => {
                            true
                        }
                        acr_session::ProtocolStep::ProtocolSend(_, next) => {
                            valid_index(next, n)
                        }
                        acr_session::ProtocolStep::ProtocolRecv(_, next) => {
                            valid_index(next, n)
                        }
                        acr_session::ProtocolStep::ProtocolOffer(l, r) => {
                            (if al_truthy(&(valid_index(l, n))) { valid_index(r, n) } else { None })
                        }
                        acr_session::ProtocolStep::ProtocolSelect(l, r) => {
                            (if al_truthy(&(valid_index(l, n))) { valid_index(r, n) } else { None })
                        }
                    }
                })) {
                valid_nodes(p, al_wrap((i + 1)), n)
            } else {
                None
            }
        }
    }

    /// Compare one pair of node heads and enqueue their continuations.
    /// Nil is an empty worklist, not a mismatch, so mismatch uses a symbol.
    // local
    fn dual_edges(a: ProtocolStep, b: ProtocolStep, todo: Vec<(i64, i64)>) -> AlienVal<(Symbol, Vec<(i64, i64)>)> {
        let __xar_m = cons(a, b);
        if (is_pair(__xar_m) && matches!(head(__xar_m), acr_session::ProtocolStep::ProtocolEnd) && matches!(tail(__xar_m), acr_session::ProtocolStep::ProtocolEnd)) {
            todo
        } else if (is_pair(__xar_m) && matches!(head(__xar_m), acr_session::ProtocolStep::ProtocolSend(..)) && matches!(tail(__xar_m), acr_session::ProtocolStep::ProtocolRecv(..))) {
            let l = head(__xar_m).label;
            let n = head(__xar_m).next;
            let r = tail(__xar_m).label;
            let m = tail(__xar_m).next;
            if al_eq(l, r) {
                cons(cons(n, m), todo)
            } else {
                sym("mismatch")
            }
        } else if (is_pair(__xar_m) && matches!(head(__xar_m), acr_session::ProtocolStep::ProtocolRecv(..)) && matches!(tail(__xar_m), acr_session::ProtocolStep::ProtocolSend(..))) {
            let l = head(__xar_m).label;
            let n = head(__xar_m).next;
            let r = tail(__xar_m).label;
            let m = tail(__xar_m).next;
            if al_eq(l, r) {
                cons(cons(n, m), todo)
            } else {
                sym("mismatch")
            }
        } else if (is_pair(__xar_m) && matches!(head(__xar_m), acr_session::ProtocolStep::ProtocolOffer(..)) && matches!(tail(__xar_m), acr_session::ProtocolStep::ProtocolSelect(..))) {
            let l = head(__xar_m).left;
            let r = head(__xar_m).right;
            let m = tail(__xar_m).left;
            let n = tail(__xar_m).right;
            cons(cons(l, m), cons(cons(r, n), todo))
        } else if (is_pair(__xar_m) && matches!(head(__xar_m), acr_session::ProtocolStep::ProtocolSelect(..)) && matches!(tail(__xar_m), acr_session::ProtocolStep::ProtocolOffer(..))) {
            let l = head(__xar_m).left;
            let r = head(__xar_m).right;
            let m = tail(__xar_m).left;
            let n = tail(__xar_m).right;
            cons(cons(l, m), cons(cons(r, n), todo))
        } else {
            sym("mismatch")
        }
    }

    /// Explore the product only once per pair; cycles and different node numbering are allowed.
    // local
    fn dual_work(a: Protocol, b: Protocol, todo: Vec<(i64, i64)>, seen: HashMap<i64, HashMap<i64, bool>>) -> bool {
        if todo.is_none() {
            true
        } else {
            let edge = head(todo);
            let i = head(edge);
            let j = tail(edge);
            let row: HashMap<i64, bool> = al_map_get_or(seen, i, HashMap::new());
            if row.contains_key(j) {
                dual_work(a, b, tail(todo), seen)
            } else {
                let next = dual_edges(al_at(a, i), al_at(b, j), tail(todo));
                if symbolp(next) {
                    None
                } else {
                    dual_work(a, b, next, map_put(seen, i, map_put(row, j, true)))
                }
            }
        }
    }

    /// Validate both graphs and check exact duality at their initial states.
    pub fn protocol_compatible_p(a: Protocol, b: Protocol) -> bool {
        let na = a.len();
        let nb = b.len();
        if (na > 0) {
            if (nb > 0) {
                if al_truthy(&(valid_nodes(a, 0, na))) {
                    if al_truthy(&(valid_nodes(b, 0, nb))) {
                        dual_work(a, b, vec![cons(0, 0)], HashMap::new())
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    }

    /// Exact duals with positive credit capacity can step until end under credited
    /// session lanes (session-spawn-bounded). This checks descriptors, not callbacks.
    pub fn protocol_deadlock_free_p(a: Protocol, b: Protocol, capacity: i64) -> bool {
        (if (capacity > 0) { protocol_compatible_p(a, b) } else { None })
    }

}

