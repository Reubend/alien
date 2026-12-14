// [Alien pure view (rust) | 133 fns, 0 structs | 1 effectful]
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
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Compare internal label prefixes without allocating slices for every audit or branch.
pub fn xa_acr_p_starts_with_p(s: Val, pfx: Val) -> Val {
    (if stringp(s) { string_eq_at(s, 0, pfx) } else { None })
}

/// Index of the last "/" in nm at or before byte i, or -1 when nm has no module qualifier there.
// local
fn xa_acr_p_last_slash(nm: Val, i: Val) -> Val {
    if (i < 0) {
        -1
    } else if (al_at(nm, i) == 47) {
        i
    } else {
        xa_acr_p_last_slash(nm, al_wrap((i - 1)))
    }
}

/// Base name of a possibly module-qualified AIR function name: the part after its last "/"
/// (`acr_net/__acr_rt_tcp_listen` -> `__acr_rt_tcp_listen`).
// local
fn xa_acr_p_base_name(nm: Val) -> Val {
    let i = xa_acr_p_last_slash(nm, al_wrap((nm.len() - 1)));
    if (i < 0) {
        nm
    } else {
        (&nm[al_wrap((i + 1))..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Map a hook stub name to its (rt_acr_* routine, capability, exact arity) triple, or nil. Only a base name
/// that is exactly `__acr_rt_<hook>` (optionally module-qualified) is a hook: `my__acr_rt_tcp_close` and the
/// retired raw-i64 `__acr_rt_epoll_wait_fd` stay ordinary functions. The capability is the one the trusted stubs
/// declare (lib/acr_supervisor.aln: !actors, lib/acr_net.aln: !io, or the list ("io" "fs-ro") for the file
/// transfer hook, which opens paths) and the arity is the rt_acr_* routine's. Every routine here takes and
/// returns tagged vals only.
// local
fn xa_acr_p_hook_info(nm: Val) -> Val {
    if (!stringp(nm)) {
        None
    } else {
        let b = xa_acr_p_base_name(nm);
        if (b == "__acr_rt_link") {
            vec!["rt_acr_link", "actors", 1]
        } else if (b == "__acr_rt_unlink") {
            vec!["rt_acr_unlink", "actors", 1]
        } else if (b == "__acr_rt_pid_alive") {
            vec!["rt_acr_pid_alive", "actors", 1]
        } else if (b == "__acr_rt_trap_exit") {
            vec!["rt_acr_trap_exit", "actors", 1]
        } else if (b == "__acr_rt_exit_signal") {
            vec!["rt_acr_exit_signal", "actors", 2]
        } else if (b == "__acr_rt_demonitor") {
            vec!["rt_acr_demonitor", "actors", 1]
        } else if (b == "__acr_rt_make_ref") {
            vec!["rt_acr_make_ref", "actors", 0]
        } else if (b == "__acr_rt_monotonic_ns") {
            vec!["rt_acr_monotonic_ns", "io", 1]
        } else if (b == "__acr_rt_tcp_listen") {
            vec!["rt_acr_tcp_listen", "io", 1]
        } else if (b == "__acr_rt_tcp_listen_reuseport") {
            vec!["rt_acr_tcp_listen_reuseport", "io", 1]
        } else if (b == "__acr_rt_tcp_accept") {
            vec!["rt_acr_tcp_accept", "io", 2]
        } else if (b == "__acr_rt_tcp_connect") {
            vec!["rt_acr_tcp_connect", "io", 3]
        } else if (b == "__acr_rt_tcp_read") {
            vec!["rt_acr_tcp_read", "io", 3]
        } else if (b == "__acr_rt_tcp_write") {
            vec!["rt_acr_tcp_write", "io", 3]
        } else if (b == "__acr_rt_tcp_sendfile") {
            vec!["rt_acr_tcp_sendfile", vec!["io", "fs-ro"], 3]
        } else if (b == "__acr_rt_tcp_close") {
            vec!["rt_acr_tcp_close", "io", 1]
        } else if (b == "__acr_rt_tcp_peer_addr") {
            vec!["rt_acr_tcp_peer_addr", "io", 1]
        } else if (b == "__acr_rt_signal_arm") {
            vec!["rt_acr_signal_arm", "io", 0]
        } else if (b == "__acr_rt_signal_wait") {
            vec!["rt_acr_signal_wait", "io", 1]
        } else if (b == "__acr_rt_tcp_owner_cas") {
            vec!["rt_acr_tcp_owner_cas", "io", 4]
        } else if (b == "__acr_rt_tcp6_listen") {
            vec!["rt_acr_tcp6_listen", "io", 1]
        } else if (b == "__acr_rt_tcp6_listen_reuseport") {
            vec!["rt_acr_tcp6_listen_reuseport", "io", 1]
        } else if (b == "__acr_rt_tcp6_connect") {
            vec!["rt_acr_tcp6_connect", "io", 3]
        } else if (b == "__acr_rt_udp_bind") {
            vec!["rt_acr_udp_bind", "io", 2]
        } else if (b == "__acr_rt_udp_send_to") {
            vec!["rt_acr_udp_send_to", "io", 5]
        } else if (b == "__acr_rt_udp_recv_from") {
            vec!["rt_acr_udp_recv_from", "io", 3]
        } else if (b == "__acr_rt_udp_recv_batch") {
            vec!["rt_acr_udp_recv_batch", "io", 4]
        } else if (b == "__acr_rt_udp_send_batch") {
            vec!["rt_acr_udp_send_batch", "io", 5]
        } else if (b == "__acr_rt_udp_set_gro") {
            vec!["rt_acr_udp_set_gro", "io", 2]
        } else if (b == "__acr_rt_udp_send_gso") {
            vec!["rt_acr_udp_send_gso", "io", 6]
        } else if (b == "__acr_rt_udp_recv_gro") {
            vec!["rt_acr_udp_recv_gro", "io", 3]
        } else if (b == "__acr_rt_udp_close") {
            vec!["rt_acr_udp_close", "io", 1]
        } else if (b == "__acr_rt_recv_i64_vec") {
            vec!["rt_acr_recv_i64_vec", "actors", 1]
        } else if (b == "__acr_rt_recv_f64_vec") {
            vec!["rt_acr_recv_f64_vec", "actors", 1]
        } else {
            None
        }
    }
}

/// Map a direct call/tailcall target to the hook triple of a stub that xa-acr-p-fn-name-set approved, or nil
/// for an ordinary function (user-fns maps ordinary functions to t and approved stubs to their triple).
// local
fn xa_acr_p_rewrite_link_hook(nm: Val, user_fns: Val) -> Val {
    if stringp(nm) {
        let v = xa_sb_get_val(nm, user_fns);
        if pairp(v) {
            v
        } else {
            None
        }
    } else {
        None
    }
}

/// Return t iff AIR type ty (a string or symbol) is the tagged `val` representation.
// local
fn xa_acr_p_val_type_p(ty: Val) -> Val {
    ((!ty.is_none()) && (ty.to_string() == "val"))
}

/// Return t iff every parameter entry in params is AIR type `val` (no raw i64/f64/ptr representation).
// local
fn xa_acr_p_all_val_params_p(params: Val) -> Val {
    if params.is_none() {
        true
    } else if (!pairp(params)) {
        None
    } else if al_truthy(&(xa_acr_p_val_type_p(xa_air_v_param_type(head(params))))) {
        xa_acr_p_all_val_params_p(tail(params))
    } else {
        None
    }
}

/// Return t iff every call-site operand in ops is a `val` SSA value or a nil/t/symbol/string immediate; raw
/// i64/f64 immediates and imm-data words fail, since a hook's rt_acr_* routine reads tagged words only.
// local
fn xa_acr_p_all_val_ops_p(ops: Val, valtbl: Val) -> Val {
    if ops.is_none() {
        true
    } else if (!pairp(ops)) {
        None
    } else if ((!(al_eq(xa_air_v_op_tag(head(ops)), sym("imm-data")))) &&
        al_truthy(&(xa_acr_p_val_type_p(xa_air_v_op_type(head(ops), valtbl))))) {
        xa_acr_p_all_val_ops_p(tail(ops), valtbl)
    } else {
        None
    }
}

/// Return t iff an instruction's destination list is empty or one `val`, the only shapes a val-returning
/// rt_acr_* routine can fill.
// local
fn xa_acr_p_val_dsts_p(dsts: Val) -> Val {
    if dsts.is_none() {
        true
    } else {
        if pairp(dsts) {
            (if tail(dsts).is_none() { xa_acr_p_val_type_p(xa_air_v_dst_type(head(dsts))) } else { None })
        } else {
            None
        }
    }
}

/// Return t iff a function return list rets is exactly one `val`.
// local
fn xa_acr_p_val_rets_p(rets: Val) -> Val {
    if pairp(rets) {
        (if tail(rets).is_none() { xa_acr_p_val_type_p(head(rets)) } else { None })
    } else {
        None
    }
}

/// Runtime capabilities required by hook triple hk under a module `--caps` allowlist: TCP/TCP6/UDP hooks
/// perform socket I/O and require `net` in addition to the stub's declared `!io` / `!fs-ro` capabilities.
// local
fn xa_acr_p_hook_mod_caps(hk: Val) -> Val {
    let rt = nth(0, hk);
    let sc = nth(1, hk);
    if (rt == "rt_acr_tcp_sendfile") {
        vec!["io", "net", "fs-ro"]
    } else if (al_truthy(&(xa_acr_p_starts_with_p(rt, "rt_acr_tcp"))) ||
        al_truthy(&(xa_acr_p_starts_with_p(rt, "rt_acr_udp")))) {
        vec!["io", "net"]
    } else if pairp(sc) {
        sc
    } else {
        vec![sc]
    }
}

/// First capability in cs not permitted by `--caps` allowlist allowed, or nil when every capability holds.
// local
fn xa_acr_p_first_missing_cap(cs: Val, allowed: Val) -> Val {
    if cs.is_none() {
        None
    } else if (xa_cap_allowed_p(head(cs), allowed)).is_none() {
        head(cs)
    } else {
        xa_acr_p_first_missing_cap(tail(cs), allowed)
    }
}

/// Fail closed unless a direct call/tailcall of hook hk passes the module `--caps` allowlist, passes exactly
/// hk's arity of `val` operands and (for a call) binds at most one `val` (for a tailcall dsts-ok-p says the
/// caller returns one `val`), so the rt_acr_* routine never bypasses `--caps`, reads an unset argument register,
/// or returns into the wrong register class.
// local
fn xa_acr_p_check_hook_site(hk: Val, tgt: Val, ops: Val, dsts_ok_p: Val, valtbl: Val, fn_name: Val, opstr: Val) -> Val {
    if pairp(tail(tail(tail(hk)))) {
        panic!("{}", concat("Capability error in ", fn_name, ": ", tgt, " requires capability ", nth(3, hk)));
    } else if (!(xa_list_len(ops) == nth(2, hk))) {
        panic!("{}", concat("acr-pass: hook stub ", tgt, " called with ", xa_list_len(ops).to_string(), " argument(s) in ", fn_name, " (", opstr, "), expected ", (nth(2, hk)).to_string()));
    } else if (!(al_truthy(&(xa_acr_p_all_val_ops_p(ops, valtbl))))) {
        panic!("{}", concat("acr-pass: hook stub ", tgt, " called with a non-val argument in ", fn_name, " (", opstr, ")"));
    } else if (!al_truthy(&(dsts_ok_p))) {
        panic!("{}", concat("acr-pass: hook stub ", tgt, " result is not a single val in ", fn_name, " (", opstr, ")"));
    } else {
        true
    }
}

/// Fold the capability bits of hook capability names cs onto acc (tail-recursive).
// local
fn xa_acr_p_hook_cap_mask_acc(cs: Val, acc: Val) -> Val {
    if pairp(cs) {
        xa_acr_p_hook_cap_mask_acc(tail(cs), (acc | xa_air_cap_bit(head(cs))))
    } else {
        acc
    }
}

/// Capability bitmask of a hook capability field: one capability name, or a list of names that must all hold.
// local
fn xa_acr_p_hook_cap_mask(c: Val) -> Val {
    if c.is_none() {
        0
    } else if pairp(c) {
        xa_acr_p_hook_cap_mask_acc(c, 0)
    } else {
        xa_air_cap_bit(c)
    }
}

/// Append " !<name>" for every remaining hook capability name in cs onto acc (tail-recursive).
// local
fn xa_acr_p_hook_cap_str_acc(cs: Val, acc: Val) -> Val {
    if pairp(cs) {
        xa_acr_p_hook_cap_str_acc(tail(cs), xa_cat3(acc, " !", head(cs)))
    } else {
        acc
    }
}

/// Display form ("io" or "io !fs-ro") of a hook capability field for diagnostics.
// local
fn xa_acr_p_hook_cap_str(c: Val) -> Val {
    if c.is_none() {
        ""
    } else if pairp(c) {
        xa_acr_p_hook_cap_str_acc(tail(c), head(c))
    } else {
        c
    }
}

/// Prefix the hook capability attribute ((cap <c>), or (caps <mask>) for a multi-capability hook) to a
/// rewritten call.rt/tailcall.rt attribute list, so the final AIR verification still requires the caller to
/// hold every capability the replaced stub call needed.
// local
fn xa_acr_p_hook_attrs(attrs: Val, hk: Val) -> Val {
    if pairp(nth(1, hk)) {
        cons(vec!["caps", xa_acr_p_hook_cap_mask(nth(1, hk))], attrs)
    } else {
        cons(vec!["cap", nth(1, hk)], attrs)
    }
}

/// Strip the internal __xa_b_ builtin-alias prefix when present.
// local
fn xa_acr_p_strip_b_pfx(nm: Val) -> Val {
    if (stringp(nm) &&
        (nm.len() >= 7) &&
        ((&nm[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_b_")) {
        (&nm[7..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        nm
    }
}

/// Return t iff rt-name is a stock runtime routine forbidden under the ACR green-actor runtime.
// local
fn xa_acr_p_forbidden_rt_p(nm: Val) -> Val {
    (
        (nm == "rt_b_xa_jit_call") ||
        (
            (nm == "rt_b_xa_jit_sandbox") ||
            (
                (nm == "rt_b_xa_jit_sandbox_stats") ||
                ((nm == "rt_b_xa_jit_sandbox_isolated") || (nm == "rt_b_mmap_file"))
            )
        )
    )
}

/// Return t iff lbl is a stock builtin-closure label forbidden under the ACR runtime.
// local
fn xa_acr_p_forbidden_clo_p(lbl: Val) -> Val {
    (
        (lbl == "rt_clo_xa_jit_call") ||
        (
            (lbl == "rt_clo_xa_jit_sandbox") ||
            (
                (lbl == "rt_clo_xa_jit_sandbox_stats") ||
                ((lbl == "rt_clo_xa_jit_sandbox_isolated") || (lbl == "rt_clo_mmap_file"))
            )
        )
    )
}

/// Return t iff bare builtin name nm (after stripping __xa_b_) is forbidden under ACR.
// local
fn xa_acr_p_forbidden_bare_p(nm: Val) -> Val {
    (
        (nm == "xa-jit-call") ||
        (
            (nm == "xa-jit-sandbox") ||
            ((nm == "xa-jit-sandbox-stats") || ((nm == "xa-jit-sandbox-isolated") || (nm == "mmap-file")))
        )
    )
}

/// Return t iff symbol/label nm is a forbidden rt_b_* or rt_clo_* runtime label.
// local
fn xa_acr_p_forbidden_sym_p(nm: Val) -> Val {
    if al_truthy(&(xa_acr_p_starts_with_p(nm, "rt_"))) {
        al_or(xa_acr_p_forbidden_rt_p(nm), || xa_acr_p_forbidden_clo_p(nm))
    } else {
        None
    }
}

/// Map a stock actor, dirty-I/O or clock (vDSO) call.rt/tailcall.rt target to its rt_acr_* replacement, or nil.
// local
fn xa_acr_p_rewrite_actor_rt(nm: Val) -> Val {
    if (nm == "rt_b_self") {
        "rt_acr_self"
    } else if (nm == "rt_b_spawn") {
        "rt_acr_spawn"
    } else if (nm == "rt_b_send") {
        "rt_acr_send"
    } else if (nm == "rt_b_recv") {
        "rt_acr_recv"
    } else if (nm == "rt_b_recv_timeout") {
        "rt_acr_recv_timeout"
    } else if (nm == "rt_b_recv_deadline") {
        "rt_acr_recv_deadline"
    } else if (nm == "rt_b_recv_mbox_raw") {
        "rt_acr_recv_mbox_raw"
    } else if (nm == "rt_b_monitor") {
        "rt_acr_monitor"
    } else if (nm == "rt_b_read_file") {
        "rt_acr_io_read_file"
    } else if (nm == "rt_b_write_file") {
        "rt_acr_io_write_file"
    } else if (nm == "rt_b_append_file") {
        "rt_acr_io_append_file"
    } else if (nm == "rt_b_bytes_write_file") {
        "rt_acr_io_bytes_write_file"
    } else if (nm == "rt_b_fd_flock") {
        "rt_acr_io_fd_flock"
    } else if (nm == "rt_b_fd_fdatasync") {
        "rt_acr_io_fd_fdatasync"
    } else if (nm == "rt_b_fd_fsync_dir") {
        "rt_acr_io_fd_fsync_dir"
    } else if (nm == "rt_b_sys_stat") {
        "rt_acr_io_sys_stat"
    } else if (nm == "rt_b_sys_mkdir") {
        "rt_acr_io_sys_mkdir"
    } else if (nm == "rt_b_sys_rename") {
        "rt_acr_io_sys_rename"
    } else if (nm == "rt_b_sys_unlink") {
        "rt_acr_io_sys_unlink"
    } else if (nm == "rt_b_read_line") {
        "rt_acr_io_read_line"
    } else if (nm == "rt_b_sys_exec") {
        "rt_acr_io_sys_exec"
    } else if (nm == "rt_b_proc_spawn") {
        "rt_acr_io_proc_spawn"
    } else if (nm == "rt_b_proc_write") {
        "rt_acr_io_proc_write"
    } else if (nm == "rt_b_proc_read_line") {
        "rt_acr_io_proc_read_line"
    } else if (nm == "rt_b_proc_wait") {
        "rt_acr_io_proc_wait"
    } else if (nm == "rt_b_sys_lstat") {
        "rt_acr_io_sys_lstat"
    } else if (nm == "rt_b_sys_readlink") {
        "rt_acr_io_sys_readlink"
    } else if (nm == "rt_b_sys_getcwd") {
        "rt_acr_io_sys_getcwd"
    } else if (nm == "rt_b_sys_readdir") {
        "rt_acr_io_sys_readdir"
    } else if (nm == "rt_b_unix_listen") {
        "rt_acr_unix_listen"
    } else if (nm == "rt_b_unix_connect") {
        "rt_acr_unix_connect"
    } else if (nm == "rt_b_unix_accept") {
        "rt_acr_unix_accept"
    } else if (nm == "rt_b_unix_read_line") {
        "rt_acr_unix_read_line"
    } else if (nm == "rt_b_unix_read_line_bounded") {
        "rt_acr_unix_read_line_bounded"
    } else if (nm == "rt_b_unix_write") {
        "rt_acr_unix_write"
    } else if (nm == "rt_b_unix_write_bounded") {
        "rt_acr_unix_write_bounded"
    } else if (nm == "rt_b_unix_close") {
        "rt_acr_unix_close"
    } else if (nm == "rt_b_future") {
        "rt_acr_future"
    } else if (nm == "rt_b_force") {
        "rt_acr_force"
    } else if (nm == "rt_b_pmap") {
        "rt_acr_pmap"
    } else if (nm == "rt_b_pmap_vec") {
        "rt_acr_pmap_vec"
    } else if (nm == "rt_b_pfold") {
        "rt_acr_pfold"
    } else if (nm == "rt_b_par_run") {
        "rt_acr_par_run"
    } else if (nm == "rt_b_node_listen") {
        "rt_acr_node_listen"
    } else if (nm == "rt_b_node_connect") {
        "rt_acr_node_connect"
    } else if (nm == "rt_b_shm_ring_call") {
        "rt_acr_io_shm_ring_call"
    } else if (nm == "rt_b_sys_time_ns") {
        "rt_acr_sys_time_ns"
    } else if (nm == "rt_b_sys_wall_seconds") {
        "rt_acr_sys_wall_seconds"
    } else {
        None
    }
}

/// Map a stock actor or dirty-I/O h.clo.new target (bare, __xa_b_*, rt_b_*, or rt_clo_*) to __acr_b_*, or nil.
// local
fn xa_acr_p_rewrite_actor_clo(nm: Val) -> Val {
    let s = xa_acr_p_strip_b_pfx(nm);
    if ((s == "self") || (s == "rt_b_self") || (s == "rt_clo_self")) {
        "__acr_b_self"
    } else if ((s == "spawn") || (s == "rt_b_spawn") || (s == "rt_clo_spawn")) {
        "__acr_b_spawn"
    } else if ((s == "send") || (s == "rt_b_send") || (s == "rt_clo_send")) {
        "__acr_b_send"
    } else if ((s == "recv") || (s == "rt_b_recv") || (s == "rt_clo_recv")) {
        "__acr_b_recv"
    } else if ((s == "recv-timeout") ||
        (s == "recv_timeout") ||
        (s == "rt_b_recv_timeout") ||
        (s == "rt_clo_recv_timeout")) {
        "__acr_b_recv_timeout"
    } else if ((s == "__xa_recv_mbox_raw") ||
        (s == "recv-mbox-raw") ||
        (s == "recv_mbox_raw") ||
        (s == "rt_b_recv_mbox_raw") ||
        (s == "rt_clo_recv_mbox_raw")) {
        "__acr_b_recv_mbox_raw"
    } else if ((s == "monitor") || (s == "rt_b_monitor") || (s == "rt_clo_monitor")) {
        "__acr_b_monitor"
    } else if ((s == "read-file") ||
        (s == "read_file") ||
        (s == "rt_b_read_file") ||
        (s == "rt_clo_read_file")) {
        "__acr_b_read_file"
    } else if ((s == "write-file") ||
        (s == "write_file") ||
        (s == "rt_b_write_file") ||
        (s == "rt_clo_write_file")) {
        "__acr_b_write_file"
    } else if ((s == "append-file") ||
        (s == "append_file") ||
        (s == "rt_b_append_file") ||
        (s == "rt_clo_append_file")) {
        "__acr_b_append_file"
    } else if ((s == "bytes-write-file") ||
        (s == "bytes_write_file") ||
        (s == "rt_b_bytes_write_file") ||
        (s == "rt_clo_bytes_write_file")) {
        "__acr_b_bytes_write_file"
    } else if ((s == "fd-flock") || (s == "fd_flock") || (s == "rt_b_fd_flock") || (s == "rt_clo_fd_flock")) {
        "__acr_b_fd_flock"
    } else if ((s == "fd-fdatasync") ||
        (s == "fd_fdatasync") ||
        (s == "rt_b_fd_fdatasync") ||
        (s == "rt_clo_fd_fdatasync")) {
        "__acr_b_fd_fdatasync"
    } else if ((s == "fd-fsync-dir") ||
        (s == "fd_fsync_dir") ||
        (s == "rt_b_fd_fsync_dir") ||
        (s == "rt_clo_fd_fsync_dir")) {
        "__acr_b_fd_fsync_dir"
    } else if ((s == "sys-stat") || (s == "sys_stat") || (s == "rt_b_sys_stat") || (s == "rt_clo_sys_stat")) {
        "__acr_b_sys_stat"
    } else if ((s == "sys-mkdir") ||
        (s == "sys_mkdir") ||
        (s == "rt_b_sys_mkdir") ||
        (s == "rt_clo_sys_mkdir")) {
        "__acr_b_sys_mkdir"
    } else if ((s == "sys-rename") ||
        (s == "sys_rename") ||
        (s == "rt_b_sys_rename") ||
        (s == "rt_clo_sys_rename")) {
        "__acr_b_sys_rename"
    } else if ((s == "sys-unlink") ||
        (s == "sys_unlink") ||
        (s == "rt_b_sys_unlink") ||
        (s == "rt_clo_sys_unlink")) {
        "__acr_b_sys_unlink"
    } else if ((s == "read-line") ||
        (s == "read_line") ||
        (s == "rt_b_read_line") ||
        (s == "rt_clo_read_line")) {
        "__acr_b_read_line"
    } else if ((s == "sys-exec") || (s == "sys_exec") || (s == "rt_b_sys_exec") || (s == "rt_clo_sys_exec")) {
        "__acr_b_sys_exec"
    } else if ((s == "proc-spawn") ||
        (s == "proc_spawn") ||
        (s == "rt_b_proc_spawn") ||
        (s == "rt_clo_proc_spawn")) {
        "__acr_b_proc_spawn"
    } else if ((s == "proc-write") ||
        (s == "proc_write") ||
        (s == "rt_b_proc_write") ||
        (s == "rt_clo_proc_write")) {
        "__acr_b_proc_write"
    } else if ((s == "proc-read-line") ||
        (s == "proc_read_line") ||
        (s == "rt_b_proc_read_line") ||
        (s == "rt_clo_proc_read_line")) {
        "__acr_b_proc_read_line"
    } else if ((s == "proc-wait") ||
        (s == "proc_wait") ||
        (s == "rt_b_proc_wait") ||
        (s == "rt_clo_proc_wait")) {
        "__acr_b_proc_wait"
    } else if ((s == "sys-lstat") ||
        (s == "sys_lstat") ||
        (s == "rt_b_sys_lstat") ||
        (s == "rt_clo_sys_lstat")) {
        "__acr_b_sys_lstat"
    } else if ((s == "sys-readlink") ||
        (s == "sys_readlink") ||
        (s == "rt_b_sys_readlink") ||
        (s == "rt_clo_sys_readlink")) {
        "__acr_b_sys_readlink"
    } else if ((s == "sys-getcwd") ||
        (s == "sys_getcwd") ||
        (s == "rt_b_sys_getcwd") ||
        (s == "rt_clo_sys_getcwd")) {
        "__acr_b_sys_getcwd"
    } else if ((s == "sys-readdir") ||
        (s == "sys_readdir") ||
        (s == "rt_b_sys_readdir") ||
        (s == "rt_clo_sys_readdir")) {
        "__acr_b_sys_readdir"
    } else if ((s == "unix-listen") ||
        (s == "unix_listen") ||
        (s == "rt_b_unix_listen") ||
        (s == "rt_clo_unix_listen")) {
        "__acr_b_unix_listen"
    } else if ((s == "unix-connect") ||
        (s == "unix_connect") ||
        (s == "rt_b_unix_connect") ||
        (s == "rt_clo_unix_connect")) {
        "__acr_b_unix_connect"
    } else if ((s == "unix-accept") ||
        (s == "unix_accept") ||
        (s == "rt_b_unix_accept") ||
        (s == "rt_clo_unix_accept")) {
        "__acr_b_unix_accept"
    } else if ((s == "unix-read-line") ||
        (s == "unix_read_line") ||
        (s == "rt_b_unix_read_line") ||
        (s == "rt_clo_unix_read_line")) {
        "__acr_b_unix_read_line"
    } else if ((s == "unix-read-line-bounded") ||
        (s == "unix_read_line_bounded") ||
        (s == "rt_b_unix_read_line_bounded") ||
        (s == "rt_clo_unix_read_line_bounded")) {
        "__acr_b_unix_read_line_bounded"
    } else if ((s == "unix-write") ||
        (s == "unix_write") ||
        (s == "rt_b_unix_write") ||
        (s == "rt_clo_unix_write")) {
        "__acr_b_unix_write"
    } else if ((s == "unix-write-bounded") ||
        (s == "unix_write_bounded") ||
        (s == "rt_b_unix_write_bounded") ||
        (s == "rt_clo_unix_write_bounded")) {
        "__acr_b_unix_write_bounded"
    } else if ((s == "unix-close") ||
        (s == "unix_close") ||
        (s == "rt_b_unix_close") ||
        (s == "rt_clo_unix_close")) {
        "__acr_b_unix_close"
    } else if ((s == "future") || (s == "__xa_future") || (s == "rt_b_future") || (s == "rt_clo_future")) {
        "__acr_b_future"
    } else if ((s == "force") || (s == "rt_b_force") || (s == "rt_clo_force")) {
        "__acr_b_force"
    } else if ((s == "pmap") || (s == "rt_b_pmap") || (s == "rt_clo_pmap")) {
        "__acr_b_pmap"
    } else if ((s == "pmap-vec") || (s == "pmap_vec") || (s == "rt_b_pmap_vec") || (s == "rt_clo_pmap_vec")) {
        "__acr_b_pmap_vec"
    } else if ((s == "pfold") || (s == "rt_b_pfold") || (s == "rt_clo_pfold")) {
        "__acr_b_pfold"
    } else if ((s == "par-run") ||
        (s == "par_run") ||
        (s == "__xa_par_run") ||
        (s == "rt_b_par_run") ||
        (s == "rt_clo_par_run")) {
        "__acr_b_par_run"
    } else if ((s == "node-listen") ||
        (s == "node_listen") ||
        (s == "rt_b_node_listen") ||
        (s == "rt_clo_node_listen")) {
        "__acr_b_node_listen"
    } else if ((s == "node-connect") ||
        (s == "node_connect") ||
        (s == "rt_b_node_connect") ||
        (s == "rt_clo_node_connect")) {
        "__acr_b_node_connect"
    } else if ((s == "shm-ring-call") ||
        (s == "shm_ring_call") ||
        (s == "rt_b_shm_ring_call") ||
        (s == "rt_clo_shm_ring_call")) {
        "__acr_b_shm_ring_call"
    } else {
        None
    }
}

/// Return t iff lbl is a stock actor or dirty-I/O rt_clo_* label replaced by rt_acr_clo_*.
pub fn xa_acr_p_actor_stock_clo_p(lbl: Val) -> Val {
    (
        (lbl == "rt_clo_self") ||
        (
            (lbl == "rt_clo_spawn") ||
            (
                (lbl == "rt_clo_send") ||
                (
                    (lbl == "rt_clo_recv") ||
                    (
                        (lbl == "rt_clo_recv_timeout") ||
                        (
                            (lbl == "rt_clo_recv_mbox_raw") ||
                            (
                                (lbl == "rt_clo_monitor") ||
                                (
                                    (lbl == "rt_clo_read_file") ||
                                    (
                                        (lbl == "rt_clo_write_file") ||
                                        (
                                            (lbl == "rt_clo_append_file") ||
                                            (
                                                (lbl == "rt_clo_bytes_write_file") ||
                                                (
                                                    (lbl == "rt_clo_sys_stat") ||
                                                    (
                                                        (lbl == "rt_clo_sys_mkdir") ||
                                                        (
                                                            (lbl == "rt_clo_sys_rename") ||
                                                            (
                                                                (lbl == "rt_clo_sys_unlink") ||
                                                                (
                                                                    (lbl == "rt_clo_read_line") ||
                                                                    (
                                                                        (lbl == "rt_clo_sys_exec") ||
                                                                        (
                                                                            (lbl == "rt_clo_proc_spawn") ||
                                                                            (
                                                                                (lbl == "rt_clo_proc_write") ||
                                                                                (
                                                                                    (lbl == "rt_clo_proc_read_line") ||
                                                                                    (
                                                                                        (lbl == "rt_clo_proc_wait") ||
                                                                                        (
                                                                                            (lbl == "rt_clo_sys_lstat") ||
                                                                                            (
                                                                                                (lbl == "rt_clo_sys_readlink") ||
                                                                                                (
                                                                                                    (lbl == "rt_clo_sys_getcwd") ||
                                                                                                    (
                                                                                                        (lbl == "rt_clo_sys_readdir") ||
                                                                                                        (
                                                                                                            (lbl == "rt_clo_unix_listen") ||
                                                                                                            (
                                                                                                                (lbl == "rt_clo_unix_connect") ||
                                                                                                                (
                                                                                                                    (lbl == "rt_clo_unix_accept") ||
                                                                                                                    (
                                                                                                                        (lbl == "rt_clo_unix_read_line") ||
                                                                                                                        (
                                                                                                                            (lbl == "rt_clo_unix_read_line_bounded") ||
                                                                                                                            (
                                                                                                                                (lbl == "rt_clo_unix_write") ||
                                                                                                                                (
                                                                                                                                    (lbl == "rt_clo_unix_write_bounded") ||
                                                                                                                                    (
                                                                                                                                        (lbl == "rt_clo_unix_close") ||
                                                                                                                                        (
                                                                                                                                            (lbl == "rt_clo_future") ||
                                                                                                                                            (
                                                                                                                                                (lbl == "rt_clo_force") ||
                                                                                                                                                (
                                                                                                                                                    (lbl == "rt_clo_pmap") ||
                                                                                                                                                    (
                                                                                                                                                        (lbl == "rt_clo_pmap_vec") ||
                                                                                                                                                        (
                                                                                                                                                            (lbl == "rt_clo_pfold") ||
                                                                                                                                                            (
                                                                                                                                                                (lbl == "rt_clo_par_run") ||
                                                                                                                                                                (
                                                                                                                                                                    (lbl == "rt_clo_node_listen") ||
                                                                                                                                                                    ((lbl == "rt_clo_node_connect") || (lbl == "rt_clo_shm_ring_call"))
                                                                                                                                                                )
                                                                                                                                                            )
                                                                                                                                                        )
                                                                                                                                                    )
                                                                                                                                                )
                                                                                                                                            )
                                                                                                                                        )
                                                                                                                                    )
                                                                                                                                )
                                                                                                                            )
                                                                                                                        )
                                                                                                                    )
                                                                                                                )
                                                                                                            )
                                                                                                        )
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Test whether an h.clo.new target name resolves to a forbidden builtin (respecting user shadowing).
// local
fn xa_acr_p_forbidden_hclo_p(nm: Val, user_fns: Val) -> Val {
    if (!stringp(nm)) {
        None
    } else {
        let prefixed_p = xa_acr_p_starts_with_p(nm, "__xa_b_");
        let shadowed_p = (if (!al_truthy(&(prefixed_p))) { xa_sb_has_p(nm, user_fns) } else { None });
        if al_truthy(&(xa_acr_p_forbidden_sym_p(nm))) {
            true
        } else if al_truthy(&(shadowed_p)) {
            None
        } else {
            let subnm = xa_acr_p_strip_b_pfx(nm);
            let bi = xa_builtin_info(subnm);
            al_or(
                xa_acr_p_forbidden_bare_p(subnm),
                || if (!bi.is_none()) {
                    al_or(xa_acr_p_forbidden_rt_p(nth(1, bi)), || xa_acr_p_forbidden_clo_p(nth(2, bi)))
                } else {
                    None
                }
            )
        }
    }
}

/// Push all elements of vector v onto an explicit iterative scan stack.
// local
fn xa_acr_p_push_vec(v: Val, i: Val, n: Val, stk: Val) -> Val {
    if (i >= n) {
        stk
    } else {
        xa_acr_p_push_vec(v, al_wrap((i + 1)), n, cons(al_at(v, i), stk))
    }
}

/// Iteratively audit arbitrary S-expression data/quotes for forbidden rt_b_* or rt_clo_* symbols.
// local
fn xa_acr_p_audit_sexp_stk(stk: Val, where_: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let x = head(stk);
        let rest = tail(stk);
        if stringp(x) {
            if al_truthy(&(xa_acr_p_forbidden_sym_p(x))) {
                panic!("{}", xa_cat4("acr-pass: unsupported runtime reference in ", where_, ": ", x));
            } else {
                xa_acr_p_audit_sexp_stk(rest, where_)
            }
        } else if symbolp(x) {
            let s = x.to_string();
            if al_truthy(&(xa_acr_p_forbidden_sym_p(s))) {
                panic!("{}", xa_cat4("acr-pass: unsupported runtime reference in ", where_, ": ", s));
            } else {
                xa_acr_p_audit_sexp_stk(rest, where_)
            }
        } else if pairp(x) {
            xa_acr_p_audit_sexp_stk(cons(head(x), cons(tail(x), rest)), where_)
        } else if vecp(x) {
            xa_acr_p_audit_sexp_stk(xa_acr_p_push_vec(x, 0, x.len(), rest), where_)
        } else {
            xa_acr_p_audit_sexp_stk(rest, where_)
        }
    }
}

/// Audit bclo-refs0 for forbidden closures and drop the 7 stock actor rt_clo_* entries.
// local
fn xa_acr_p_filter_bclo_refs(refs: Val, acc: Val) -> Val {
    if refs.is_none() {
        reverse(acc)
    } else {
        let r = head(refs);
        if al_truthy(&(xa_acr_p_forbidden_sym_p(r))) {
            panic!("{}", concat("acr-pass: unsupported builtin closure reference: ", r));
        } else if al_truthy(&(xa_acr_p_actor_stock_clo_p(r))) {
            xa_acr_p_filter_bclo_refs(tail(refs), acc)
        } else {
            xa_acr_p_filter_bclo_refs(tail(refs), cons(r, acc))
        }
    }
}

/// Return t iff AIR function fn declares capability cap, or every capability of a cap list (its caps mask,
/// which lowering takes from the source effect tags of every non-entry function, holds those bits).
// local
fn xa_acr_p_fn_declares_cap_p(fn_: Val, cap: Val) -> Val {
    let c = xa_air_fn_caps(fn_);
    let b = xa_acr_p_hook_cap_mask(cap);
    (if numberp(c) { (if (b > 0) { xa_air_cap_allowed_p(b, c) } else { None }) } else { None })
}

/// Return t iff a function attribute list attrs carries var-results (the function returns a variable number of values).
// local
fn xa_acr_p_var_results_p(attrs: Val) -> Val {
    if attrs.is_none() {
        None
    } else if (!pairp(attrs)) {
        None
    } else if (head(attrs).to_string() == "var-results") {
        true
    } else {
        xa_acr_p_var_results_p(tail(attrs))
    }
}

/// Fail closed unless hook stub fn (hook triple hk) declares hk's capability, takes exactly hk's arity of
/// `val` parameters and returns one `val`. The stock effect checker then has required that capability of
/// every direct caller, and a wrong-arity or unboxed f64 stub can no longer hand the rt_acr_* routine an
/// unset or wrong-class argument register (or read its result from the wrong register class).
// local
fn xa_acr_p_check_hook_stub(fn_: Val, hk: Val) -> Val {
    let nm = xa_air_fn_name(fn_);
    let params = xa_air_fn_params(fn_);
    if (!(al_truthy(&(xa_acr_p_fn_declares_cap_p(fn_, nth(1, hk)))))) {
        panic!("{}", xa_cat4("acr-pass: hook stub ", nm, " must declare !", xa_acr_p_hook_cap_str(nth(1, hk))));
    } else if (!(xa_list_len(params) == nth(2, hk))) {
        panic!("{}", concat("acr-pass: hook stub ", nm, " takes ", xa_list_len(params).to_string(), " parameter(s), expected ", (nth(2, hk)).to_string()));
    } else if (!al_truthy(&(xa_acr_p_all_val_params_p(params)))) {
        panic!("{}", xa_cat3(
    "acr-pass: hook stub ",
    nm,
    " must take only val parameters (no raw i64/f64 representation)"
));
    } else if ((!al_truthy(&(xa_acr_p_val_rets_p(xa_air_fn_rets(fn_))))) ||
        al_truthy(&(xa_acr_p_var_results_p(xa_air_fn_attrs(fn_))))) {
        panic!("{}", xa_cat3("acr-pass: hook stub ", nm, " must return a single val (no raw i64/f64 representation)"));
    } else {
        true
    }
}

/// Build a membership map of all user-defined AIR-L function names in lmod. A function whose base name is a
/// supervision/TCP/UDP hook stub maps to its (rt_acr_* routine, capability, arity[, denied-cap]) tuple once
/// xa-acr-p-check-hook-stub approves it (a malformed stub fails closed); every other function maps to t.
// local
fn xa_acr_p_fn_name_set(fns: Val, mod_caps: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        let hk = xa_acr_p_hook_info(nm);
        if hk.is_none() {
            xa_acr_p_fn_name_set(tail(fns), mod_caps, xa_sb_put(nm, true, acc))
        } else {
            let _ok = xa_acr_p_check_hook_stub(fn_, hk);
            let miss = if mod_caps.is_none() {
                None
            } else {
                xa_acr_p_first_missing_cap(xa_acr_p_hook_mod_caps(hk), tail(mod_caps))
            };
            let entry = (if miss.is_none() { hk } else { vec![nth(0, hk), nth(1, hk), nth(2, hk), miss] });
            xa_acr_p_fn_name_set(tail(fns), mod_caps, xa_sb_put(nm, entry, acc))
        }
    }
}

/// Audit every operand in an instruction or terminator for forbidden rt_b_* / rt_clo_* imm-sym refs.
// local
fn xa_acr_p_audit_ops_stk(stk: Val, fn_name: Val, opstr: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let a = head(stk);
        let rest = tail(stk);
        let tag = xa_air_v_op_tag(a);
        if al_eq(tag, sym("imm-sym")) {
            let s = xa_air_v_op_arg1(a).to_string();
            if al_truthy(&(xa_acr_p_forbidden_sym_p(s))) {
                panic!("{}", xa_cat3("acr-pass: unsupported runtime symbol in ", fn_name, xa_cat4(" (", opstr, "): ", s)));
            } else {
                xa_acr_p_audit_ops_stk(rest, fn_name, opstr)
            }
        } else if al_eq(tag, sym("blk-ref")) {
            xa_acr_p_audit_ops_stk(xa_append_fast(xa_air_v_op_arg2(a), rest), fn_name, opstr)
        } else if al_eq(tag, sym("sw-arm")) {
            let bref = xa_air_v_op_arg2(a);
            xa_acr_p_audit_ops_stk((if pairp(bref) { cons(bref, rest) } else { rest }), fn_name, opstr)
        } else {
            xa_acr_p_audit_ops_stk(rest, fn_name, opstr)
        }
    }
}

/// True when a call.rt attribute list carries the lowering's (send-move "i64-vec"|"f64-vec") mark, i.e. its
/// message is a uniquely owned (`!i64-vec` / `!f64-vec`) packed vector the sender can no longer reach.
// local
fn xa_acr_p_send_move_attr_p(attrs: Val) -> Val {
    if (!pairp(attrs)) {
        None
    } else if (pairp(head(attrs)) &&
        (head(head(attrs)).to_string() == "send-move") &&
        pairp(tail(head(attrs))) &&
        ((nth(1, head(attrs)) == "i64-vec") || (nth(1, head(attrs)) == "f64-vec"))) {
        true
    } else {
        xa_acr_p_send_move_attr_p(tail(attrs))
    }
}

/// Audit and rewrite one AIR-L instruction of a function whose SSA value table is valtbl; returns
/// (cons new-inst delta-rewrites).
// local
fn xa_acr_p_rw_inst(ins: Val, fn_name: Val, user_fns: Val, valtbl: Val) -> Val {
    let op = xa_air_inst_op(ins);
    let opstr = op.to_string();
    let args = xa_air_inst_args(ins);
    if (opstr == "call.rt") {
        let tgt = xa_air_v_callee_name(args);
        if al_truthy(&(xa_acr_p_forbidden_sym_p(tgt))) {
            panic!("{}", xa_cat4("acr-pass: unsupported runtime call in ", fn_name, ": ", tgt));
        } else {
            let rw = if ((tgt == "rt_b_send") && al_truthy(&(xa_acr_p_send_move_attr_p(xa_air_inst_attrs(ins))))) {
                "rt_acr_send_move"
            } else {
                xa_acr_p_rewrite_actor_rt(tgt)
            };
            xa_acr_p_audit_ops_stk((if pairp(args) { tail(args) } else { None }), fn_name, opstr);
            if rw.is_none() {
                cons(ins, 0)
            } else {
                cons(
                    xa_air_mk_inst(
                        xa_air_inst_dsts(ins),
                        op,
                        cons(vec![sym("imm-sym"), rw], tail(args)),
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        xa_air_inst_attrs(ins)
                    ),
                    1
                )
            }
        }
    } else if ((opstr == "call") || (opstr == "call.u")) {
        let tgt = xa_air_v_callee_name(args);
        xa_acr_p_audit_ops_stk((if pairp(args) { tail(args) } else { None }), fn_name, opstr);
        let hk = xa_acr_p_rewrite_link_hook(tgt, user_fns);
        if hk.is_none() {
            cons(ins, 0)
        } else {
            let _ok = xa_acr_p_check_hook_site(hk, tgt, (if pairp(args) { tail(args) } else { None }), xa_acr_p_val_dsts_p(xa_air_inst_dsts(ins)), valtbl, fn_name, opstr);
            cons(
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "call.rt",
                    cons(vec![sym("imm-sym"), nth(0, hk)], tail(args)),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_acr_p_hook_attrs(xa_air_inst_attrs(ins), hk)
                ),
                1
            )
        }
    } else if (opstr == "h.clo.new") {
        let tgt = xa_air_v_callee_name(args);
        if al_truthy(&(xa_acr_p_forbidden_hclo_p(tgt, user_fns))) {
            panic!("{}", xa_cat4("acr-pass: unsupported closure target in ", fn_name, ": ", tgt));
        } else if (!((xa_acr_p_rewrite_link_hook(tgt, user_fns)).is_none())) {
            panic!("{}", xa_cat4("acr-pass: hook stub used as a first-class value in ", fn_name, ": ", tgt));
        } else {
            let prefixed_p = xa_acr_p_starts_with_p(tgt, "__xa_b_");
            let shadowed_p = (if (!al_truthy(&(prefixed_p))) { xa_sb_has_p(tgt, user_fns) } else { None });
            let rw = (if al_truthy(&(shadowed_p)) { None } else { xa_acr_p_rewrite_actor_clo(tgt) });
            xa_acr_p_audit_ops_stk((if pairp(args) { tail(args) } else { None }), fn_name, opstr);
            if rw.is_none() {
                cons(ins, 0)
            } else {
                cons(
                    xa_air_mk_inst(
                        xa_air_inst_dsts(ins),
                        op,
                        cons(vec![sym("imm-sym"), rw], tail(args)),
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        xa_air_inst_attrs(ins)
                    ),
                    1
                )
            }
        }
    } else if ((opstr == "l.sym.addr") || (opstr == "l.sym-addr")) {
        let tgt = (if pairp(args) { xa_air_v_op_arg1(head(args)).to_string() } else { "" });
        if al_truthy(&(xa_acr_p_forbidden_sym_p(tgt))) {
            panic!("{}", xa_cat4("acr-pass: unsupported l.sym.addr target in ", fn_name, ": ", tgt));
        } else if (!((xa_acr_p_rewrite_link_hook(tgt, user_fns)).is_none())) {
            panic!("{}", xa_cat4("acr-pass: hook stub used as a first-class value in ", fn_name, ": ", tgt));
        } else {
            xa_acr_p_audit_ops_stk(args, fn_name, opstr);
            cons(ins, 0)
        }
    } else {
        xa_acr_p_audit_ops_stk(args, fn_name, opstr);
        cons(ins, 0)
    }
}

/// Audit and rewrite one AIR-L terminator of a function with SSA value table valtbl and return list rets;
/// returns (cons new-term delta-rewrites).
// local
fn xa_acr_p_rw_term(term: Val, fn_name: Val, user_fns: Val, valtbl: Val, rets: Val) -> Val {
    if term.is_none() {
        cons(None, 0)
    } else {
        let op = xa_air_term_op(term);
        let opstr = op.to_string();
        let args = xa_air_term_args(term);
        if (opstr == "tailcall.rt") {
            let tgt = xa_air_v_callee_name(args);
            if al_truthy(&(xa_acr_p_forbidden_sym_p(tgt))) {
                panic!("{}", xa_cat4("acr-pass: unsupported runtime tailcall in ", fn_name, ": ", tgt));
            } else {
                let rw = xa_acr_p_rewrite_actor_rt(tgt);
                xa_acr_p_audit_ops_stk((if pairp(args) { tail(args) } else { None }), fn_name, opstr);
                if rw.is_none() {
                    cons(term, 0)
                } else {
                    cons(
                        xa_air_mk_term(
                            op,
                            cons(vec![sym("imm-sym"), rw], tail(args)),
                            xa_air_term_src(term),
                            xa_air_term_attrs(term)
                        ),
                        1
                    )
                }
            }
        } else if ((opstr == "tailcall") || (opstr == "tailcall.u")) {
            let tgt = xa_air_v_callee_name(args);
            xa_acr_p_audit_ops_stk((if pairp(args) { tail(args) } else { None }), fn_name, opstr);
            let hk = xa_acr_p_rewrite_link_hook(tgt, user_fns);
            if hk.is_none() {
                cons(term, 0)
            } else {
                let _ok = xa_acr_p_check_hook_site(hk, tgt, (if pairp(args) { tail(args) } else { None }), xa_acr_p_val_rets_p(rets), valtbl, fn_name, opstr);
                cons(
                    xa_air_mk_term(
                        "tailcall.rt",
                        cons(vec![sym("imm-sym"), nth(0, hk)], tail(args)),
                        xa_air_term_src(term),
                        xa_acr_p_hook_attrs(xa_air_term_attrs(term), hk)
                    ),
                    1
                )
            }
        } else {
            xa_acr_p_audit_ops_stk(args, fn_name, opstr);
            cons(term, 0)
        }
    }
}

/// Rewrite all instructions in a block; returns (cons new-insts-list rewrite-count).
// local
fn xa_acr_p_rw_insts_loop(insts: Val, i: Val, n: Val, fn_name: Val, user_fns: Val, valtbl: Val, acc: Val, n_rw: Val) -> Val {
    if (i >= n) {
        cons(reverse(acc), n_rw)
    } else {
        let r = xa_acr_p_rw_inst(xa_air_v_inst_at(insts, i), fn_name, user_fns, valtbl);
        xa_acr_p_rw_insts_loop(insts, al_wrap((i + 1)), n, fn_name, user_fns, valtbl, cons(head(r), acc), al_wrap((n_rw + tail(r))))
    }
}

/// Construct a fresh block-name to block-index map for an AIR-L function.
// local
fn xa_acr_p_build_blkidx(blocks: Val, i: Val, nb: Val, acc: Val) -> Val {
    if (i >= nb) {
        acc
    } else {
        xa_acr_p_build_blkidx(blocks, al_wrap((i + 1)), nb, xa_sb_put(xa_air_blk_name(xa_air_v_blk_at(blocks, i)), i, acc))
    }
}

/// Extract deduplicated target block IDs from blk-ref and sw-arm operands.
// local
fn xa_acr_p_collect_succ_args(args: Val, blkidx: Val, seen: Val, acc: Val) -> Val {
    if args.is_none() {
        cons(seen, acc)
    } else {
        let a = head(args);
        let tag = xa_air_v_op_tag(a);
        let bname = (if al_eq(tag, sym("blk-ref")) { xa_air_v_op_arg1(a) } else { (if al_eq(tag, sym("sw-arm")) { {
            let bref = xa_air_v_op_arg2(a);
            if al_eq(xa_air_v_op_tag(bref), sym("blk-ref")) {
                xa_air_v_op_arg1(bref)
            } else {
                None
            }
        } } else { None }) });
        let bhit = (if bname.is_none() { None } else { xa_sb_get(bname, blkidx) });
        if (bhit.is_none() || al_truthy(&(xa_sb_has_p(tail(bhit), seen)))) {
            xa_acr_p_collect_succ_args(tail(args), blkidx, seen, acc)
        } else {
            let bid = tail(bhit);
            xa_acr_p_collect_succ_args(tail(args), blkidx, xa_sb_put(bid, true, seen), cons(bid, acc))
        }
    }
}

/// Scan block instructions for h.catch.enter and h.case outgoing block edges.
// local
fn xa_acr_p_collect_succ_insts(insts: Val, i: Val, n: Val, blkidx: Val, seen: Val, acc: Val) -> Val {
    if (i >= n) {
        cons(seen, acc)
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let opstr = xa_air_inst_op(ins).to_string();
        if ((opstr == "h.catch.enter") || (opstr == "h.case")) {
            let r = xa_acr_p_collect_succ_args(xa_air_inst_args(ins), blkidx, seen, acc);
            xa_acr_p_collect_succ_insts(insts, al_wrap((i + 1)), n, blkidx, head(r), tail(r))
        } else {
            xa_acr_p_collect_succ_insts(insts, al_wrap((i + 1)), n, blkidx, seen, acc)
        }
    }
}

/// Collect deduplicated successor block IDs for one AIR-L basic block.
// local
fn xa_acr_p_blk_succs(blk: Val, blkidx: Val) -> Val {
    let term = xa_air_blk_term(blk);
    let r0 = if term.is_none() {
        cons(HashMap::new(), None)
    } else {
        xa_acr_p_collect_succ_args(xa_air_term_args(term), blkidx, HashMap::new(), None)
    };
    let insts = xa_air_blk_insts(blk);
    let r1 = xa_acr_p_collect_succ_insts(insts, 0, xa_air_v_ninsts(insts), blkidx, head(r0), tail(r0));
    reverse(tail(r1))
}

/// Build a map bid -> successor-bid-list for every block in an AIR-L function.
// local
fn xa_acr_p_build_succs_map(blocks: Val, i: Val, nb: Val, blkidx: Val, acc: Val) -> Val {
    if (i >= nb) {
        acc
    } else {
        xa_acr_p_build_succs_map(blocks, al_wrap((i + 1)), nb, blkidx, xa_sb_put(i, xa_acr_p_blk_succs(xa_air_v_blk_at(blocks, i), blkidx), acc))
    }
}

/// Explicit-stack 3-color DFS recording every back-edge target in headers, returning (cons state headers).
// local
fn xa_acr_p_find_headers_dfs(stk: Val, state: Val, headers: Val, succs_m: Val) -> Val {
    if stk.is_none() {
        cons(state, headers)
    } else {
        let top = head(stk);
        let u = head(top);
        let rem = tail(top);
        if rem.is_none() {
            xa_acr_p_find_headers_dfs(tail(stk), xa_sb_put(u, 2, state), headers, succs_m)
        } else {
            let v = head(rem);
            let stk1 = cons(cons(u, tail(rem)), tail(stk));
            let vhit = xa_sb_get(v, state);
            if vhit.is_none() {
                let vs = xa_sb_get_val(v, succs_m);
                xa_acr_p_find_headers_dfs(cons(cons(v, vs), stk1), xa_sb_put(v, 1, state), headers, succs_m)
            } else if (tail(vhit) == 1) {
                xa_acr_p_find_headers_dfs(stk1, state, xa_sb_put(v, true, headers), succs_m)
            } else {
                xa_acr_p_find_headers_dfs(stk1, state, headers, succs_m)
            }
        }
    }
}

/// Run header discovery across every block 0..nb-1 so catch-handler/unlinked regions are also covered.
// local
fn xa_acr_p_find_all_headers(b: Val, nb: Val, state: Val, headers: Val, succs_m: Val) -> Val {
    if (b >= nb) {
        headers
    } else if al_truthy(&(xa_sb_has_p(b, state))) {
        xa_acr_p_find_all_headers(al_wrap((b + 1)), nb, state, headers, succs_m)
    } else {
        let sb = xa_sb_get_val(b, succs_m);
        let r = xa_acr_p_find_headers_dfs(vec![cons(b, sb)], xa_sb_put(b, 1, state), headers, succs_m);
        xa_acr_p_find_all_headers(al_wrap((b + 1)), nb, head(r), tail(r), succs_m)
    }
}

/// Fail closed if a cycle-header block carries any raw ptr-typed block parameter.
// local
fn xa_acr_p_check_no_ptr_params(params: Val, fn_name: Val, blk_name: Val) -> Val {
    if params.is_none() {
        true
    } else {
        let pty = xa_air_v_param_type(head(params)).to_string();
        if (pty == "ptr") {
            panic!("{}", xa_cat4("acr-pass: cycle header has raw ptr block parameter in ", fn_name, " block ", blk_name));
        } else {
            xa_acr_p_check_no_ptr_params(tail(params), fn_name, blk_name)
        }
    }
}

/// Construct the canonical AIR-L rt_acr_poll call instruction (0 dsts, GC safepoint).
// local
fn xa_acr_p_mk_poll_inst() -> Val {
    xa_air_mk_inst(None, "call.rt", vec![vec![sym("imm-sym"), "rt_acr_poll"]], None, None, None)
}

/// Insert poll-inst immediately after any leading l.clo.self instructions in entry block 0.
// local
fn xa_acr_p_insert_after_clo_self(insts: Val, poll_inst: Val, acc: Val) -> Val {
    if insts.is_none() {
        reverse(cons(poll_inst, acc))
    } else {
        let ins = head(insts);
        let opstr = xa_air_inst_op(ins).to_string();
        if (opstr == "l.clo.self") {
            xa_acr_p_insert_after_clo_self(tail(insts), poll_inst, cons(ins, acc))
        } else {
            xa_rev_prepend(acc, cons(poll_inst, insts))
        }
    }
}

/// Audit, rewrite, and optionally insert preemption polls across all blocks of one AIR-L function (SSA value
/// table valtbl and return list rets feed the hook call-site checks).
// local
fn xa_acr_p_proc_blks(blocks: Val, i: Val, nb: Val, fn_name: Val, user_fns: Val, valtbl: Val, rets: Val, preempt_p: Val, headers: Val, poll_inst: Val, acc: Val, n_rw: Val, n_polls: Val) -> Val {
    if (i >= nb) {
        vec![xa_air_list_to_vec(reverse(acc)), n_rw, n_polls]
    } else {
        let blk = xa_air_v_blk_at(blocks, i);
        let bname = xa_air_blk_name(blk);
        let bparams = xa_air_blk_params(blk);
        let insts = xa_air_blk_insts(blk);
        let is_hdr = (if al_truthy(&(preempt_p)) { xa_sb_has_p(i, headers) } else { None });
        let _ = if al_truthy(&(is_hdr)) {
            xa_acr_p_check_no_ptr_params(bparams, fn_name, bname)
        } else {
            true
        };
        let ir = xa_acr_p_rw_insts_loop(insts, 0, xa_air_v_ninsts(insts), fn_name, user_fns, valtbl, None, 0);
        let insts1 = head(ir);
        let rw_i = tail(ir);
        let tr = xa_acr_p_rw_term(xa_air_blk_term(blk), fn_name, user_fns, valtbl, rets);
        let term1 = head(tr);
        let rw_t = tail(tr);
        let need_poll = (if al_truthy(&(preempt_p)) { (if (i == 0) { true } else { is_hdr }) } else { None });
        let insts2 = (if (!al_truthy(&(need_poll))) { insts1 } else { (if (i == 0) { xa_acr_p_insert_after_clo_self(insts1, poll_inst, None) } else { cons(poll_inst, insts1) }) });
        let nblk = xa_air_mk_blk(i, bname, bparams, xa_air_list_to_vec(insts2), term1, xa_air_blk_attrs(blk));
        xa_acr_p_proc_blks(blocks, al_wrap((i + 1)), nb, fn_name, user_fns, valtbl, rets, preempt_p, headers, poll_inst, cons(nblk, acc), al_wrap((n_rw + al_wrap((rw_i + rw_t)))), al_wrap((n_polls + (if al_truthy(&(need_poll)) { 1 } else { 0 }))))
    }
}

/// True when an instruction attribute list carries the `(cap ffi)` foreign-pointer marker.
// local
fn xa_acr_p_rm_ffi_attr_p(attrs: Val) -> Val {
    if (!pairp(attrs)) {
        None
    } else if (head(attrs) == vec!["cap", "ffi"]) {
        true
    } else {
        xa_acr_p_rm_ffi_attr_p(tail(attrs))
    }
}

/// The single `ptr` destination name of a `(l.i64.to.ptr x) (cap ffi)` instruction, or nil.
// local
fn xa_acr_p_rm_def_name(ins: Val) -> Val {
    let ds = xa_air_inst_dsts(ins);
    let d0 = (if (pairp(ds) && tail(ds).is_none()) { head(ds) } else { None });
    if (pairp(d0) &&
        ((nth(1, d0)).to_string() == "ptr") &&
        (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.i64.to.ptr") &&
        al_truthy(&(xa_acr_p_rm_ffi_attr_p(xa_air_inst_attrs(ins))))) {
        head(d0)
    } else {
        None
    }
}

/// Map from each foreign `ptr` name defined in insts[i..n) of block b to `(b . defining-inst)`.
// local
fn xa_acr_p_rm_defs_insts(insts: Val, i: i64, n: i64, b: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let nm = xa_acr_p_rm_def_name(ins);
        xa_acr_p_rm_defs_insts(insts, al_wrap((i + 1)), n, b, (if nm.is_none() { m } else { map_put(m, nm, cons(b, ins)) }))
    }
}

/// Foreign `ptr` definitions of blocks[b..nb) (see xa-acr-p-rm-defs-insts).
// local
fn xa_acr_p_rm_defs(blocks: Val, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, b));
        xa_acr_p_rm_defs(blocks, al_wrap((b + 1)), nb, xa_acr_p_rm_defs_insts(insts, 0, xa_air_v_ninsts(insts), b, m))
    }
}

/// Walks operand list ops (then the pending lists of stk) and adds each foreign `ptr` defined outside block b to
/// acc `(seen . names-in-first-use-order)`; descends into `blk-ref` edge arguments and `sw-arm` targets.
// local
fn xa_acr_p_rm_ops(ops: Val, stk: Val, defs: Val, b: i64, acc: Val) -> Val {
    if (!pairp(ops)) {
        if stk.is_none() {
            acc
        } else {
            xa_acr_p_rm_ops(head(stk), tail(stk), defs, b, acc)
        }
    } else if (!pairp(head(ops))) {
        xa_acr_p_rm_ops(tail(ops), stk, defs, b, acc)
    } else if al_eq(head(head(ops)), sym("var")) {
        let nm = nth(1, head(ops));
        let d = defs.get(nm);
        xa_acr_p_rm_ops(tail(ops), stk, defs, b, if (d.is_none() || (head(d) == b) || head(acc).contains_key(nm)) {
            acc
        } else {
            cons(map_put(head(acc), nm, true), cons(nm, tail(acc)))
        })
    } else if al_eq(head(head(ops)), sym("blk-ref")) {
        xa_acr_p_rm_ops(nth(2, head(ops)), cons(tail(ops), stk), defs, b, acc)
    } else if al_eq(head(head(ops)), sym("sw-arm")) {
        xa_acr_p_rm_ops(vec![nth(2, head(ops))], cons(tail(ops), stk), defs, b, acc)
    } else {
        xa_acr_p_rm_ops(tail(ops), stk, defs, b, acc)
    }
}

/// Foreign pointers used by insts[i..n) of block b but defined elsewhere, accumulated as in xa-acr-p-rm-ops.
// local
fn xa_acr_p_rm_uses(insts: Val, i: i64, n: i64, defs: Val, b: i64, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_acr_p_rm_uses(insts, al_wrap((i + 1)), n, defs, b, xa_acr_p_rm_ops(xa_air_inst_args(xa_air_v_inst_at(insts, i)), None, defs, b, acc))
    }
}

/// The block-local copies of the pointers names (reversed onto acc) plus the substitution old -> copy.
// local
fn xa_acr_p_rm_copies(names: Val, defs: Val, b: i64, acc: Val, subst: Val) -> Val {
    if names.is_none() {
        cons(acc, subst)
    } else {
        let ins = tail(defs.get(head(names)));
        let d0 = head(xa_air_inst_dsts(ins));
        let nn = concat(head(names).to_string(), "_acrm", b.to_string());
        let cp = xa_air_mk_inst(
            vec![cons(nn, tail(d0))],
            xa_air_inst_op(ins),
            xa_air_inst_args(ins),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        );
        xa_acr_p_rm_copies(tail(names), defs, b, cons(cp, acc), map_put(subst, head(names), vec![sym("var"), nn]))
    }
}

/// insts[i..n) appended to the reversed list acc, as a vector.
// local
fn xa_acr_p_rm_cat(insts: Val, i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_acr_p_rm_cat(insts, al_wrap((i + 1)), n, cons(xa_air_v_inst_at(insts, i), acc))
    }
}

/// Block b with its cross-block foreign-pointer uses rematerialized at its top, or blk itself when it has none.
// local
fn xa_acr_p_rm_blk(blk: Val, b: i64, defs: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    let n = xa_air_v_ninsts(insts);
    let term = xa_air_blk_term(blk);
    let u0 = xa_acr_p_rm_uses(insts, 0, n, defs, b, cons(HashMap::new(), None));
    let u1 = (if term.is_none() { u0 } else { xa_acr_p_rm_ops(xa_air_term_args(term), None, defs, b, u0) });
    if ((b == 0) || tail(u1).is_none()) {
        blk
    } else {
        let cs = xa_acr_p_rm_copies(reverse(tail(u1)), defs, b, None, HashMap::new());
        let sinsts = xa_air_opt_subst_insts_if_changed(xa_acr_p_rm_cat(insts, 0, n, None), 0, n, tail(cs));
        xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_acr_p_rm_cat(sinsts, 0, n, head(cs)),
            xa_air_opt_subst_term(term, tail(cs)),
            xa_air_blk_attrs(blk)
        )
    }
}

/// blocks[b..nb) through xa-acr-p-rm-blk, as a reversed-then-restored list.
// local
fn xa_acr_p_rm_blks(blocks: Val, b: i64, nb: i64, defs: Val, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        xa_acr_p_rm_blks(blocks, al_wrap((b + 1)), nb, defs, cons(xa_acr_p_rm_blk(xa_air_v_blk_at(blocks, b), b, defs), acc))
    }
}

/// fn with every foreign `ptr` read outside its defining block rematerialized there (see the section header);
/// fn itself when it defines no foreign pointer.
// local
fn xa_acr_p_remat_ffi_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = xa_air_v_nblks(blocks);
    let defs = xa_acr_p_rm_defs(blocks, 0, nb, HashMap::new());
    if (defs.len() == 0) {
        fn_
    } else {
        xa_air_opt_rebuild_fn(fn_, xa_air_list_to_vec(xa_acr_p_rm_blks(blocks, 0, nb, defs, None)))
    }
}

/// Process one AIR-L function: audit, rewrite actor ops, insert entry/loop polls, and rebuild via xa-air-opt-rebuild-fn.
/// Preemption first revokes the writable-versioned fast loops (xa-air-opt-loop-unforce-fn) and the loop-carried
/// writable flags (xa-air-pwf-uncarry-fn): a cycle-header poll is a GC safepoint, so no in-place store may rely on an
/// ownership proof made before it, and hoisted foreign pointers are rematerialized (xa-acr-p-remat-ffi-fn).
// local
fn xa_acr_p_proc_fn(fn0: Val, user_fns: Val, preempt_p: Val, poll_inst: Val) -> Val {
    let fn_ = if al_truthy(&(preempt_p)) {
        xa_acr_p_remat_ffi_fn(xa_air_pwf_uncarry_fn(xa_air_opt_loop_unforce_fn(fn0)))
    } else {
        fn0
    };
    let fname = xa_air_fn_name(fn_);
    let blocks = xa_air_fn_blocks(fn_);
    let nb = xa_air_v_nblks(blocks);
    if (nb <= 0) {
        vec![fn_, 0, 0]
    } else {
        let headers = if al_truthy(&(preempt_p)) {
            {
                let blkidx = xa_acr_p_build_blkidx(blocks, 0, nb, HashMap::new());
                let succs_m = xa_acr_p_build_succs_map(blocks, 0, nb, blkidx, HashMap::new());
                xa_acr_p_find_all_headers(0, nb, HashMap::new(), HashMap::new(), succs_m)
            }
        } else {
            HashMap::new()
        };
        let br = xa_acr_p_proc_blks(blocks, 0, nb, fname, user_fns, xa_air_fn_valtbl(fn_), xa_air_fn_rets(fn_), preempt_p, headers, poll_inst, None, 0, 0);
        let nfn = xa_air_opt_rebuild_fn(fn_, nth(0, br));
        vec![nfn, nth(1, br), nth(2, br)]
    }
}

/// Process every function in lmod, accumulating rebuilt functions and rewrite/poll counts.
// local
fn xa_acr_p_proc_fns(fns: Val, user_fns: Val, preempt_p: Val, poll_inst: Val, acc: Val, n_fns: Val, n_rw: Val, n_polls: Val) -> Val {
    if fns.is_none() {
        vec![reverse(acc), n_fns, n_rw, n_polls]
    } else {
        let r = xa_acr_p_proc_fn(head(fns), user_fns, preempt_p, poll_inst);
        xa_acr_p_proc_fns(tail(fns), user_fns, preempt_p, poll_inst, cons(nth(0, r), acc), al_wrap((n_fns + 1)), al_wrap((n_rw + nth(1, r))), al_wrap((n_polls + nth(2, r))))
    }
}

/// Minimum function count before an ACR phase pays for the worker pool; smaller modules stay sequential.
pub fn xa_acr_pg_min_fns() -> Val {
    48
}

/// Target number of weight-balanced groups per phase: enough to balance the 8 pool threads while staying
/// below pmap-vec's 126-task direct dispatch limit (a group-split pass yields at most 2x + 1 groups).
pub fn xa_acr_pg_ntasks() -> Val {
    48
}

/// Pair every AIR function with its size weight (2 + instruction count per block) in order: (witems . total).
pub fn xa_acr_pg_weigh_fns(fns: Val, acc: Val, tot: Val) -> Val {
    if fns.is_none() {
        cons(reverse(acc), tot)
    } else {
        let w = xa_air_hfn_weight(head(fns));
        xa_acr_pg_weigh_fns(tail(fns), cons(cons(w, head(fns)), acc), al_wrap((tot + w)))
    }
}

/// Split weighted items into contiguous groups in order: a group closes once it reaches cap, and an item that would
/// push a non-empty group past cap opens a new group, so heavy items run alone. Returns the groups in order.
pub fn xa_acr_pg_group_loop(witems: Val, cap: Val, cur: Val, cur_w: Val, acc: Val) -> Val {
    if witems.is_none() {
        reverse((if cur.is_none() { acc } else { cons(reverse(cur), acc) }))
    } else {
        let w = head(head(witems));
        let it = tail(head(witems));
        let nw = al_wrap((cur_w + w));
        if ((!cur.is_none()) && (nw > cap)) {
            if (w >= cap) {
                xa_acr_pg_group_loop(tail(witems), cap, None, 0, cons(vec![it], cons(reverse(cur), acc)))
            } else {
                xa_acr_pg_group_loop(tail(witems), cap, vec![it], w, cons(reverse(cur), acc))
            }
        } else if (nw >= cap) {
            xa_acr_pg_group_loop(tail(witems), cap, None, 0, cons(reverse(cons(it, cur)), acc))
        } else {
            xa_acr_pg_group_loop(tail(witems), cap, cons(it, cur), nw, acc)
        }
    }
}

/// Group cap for a total weight: total / ntasks, at least 1.
pub fn xa_acr_pg_cap(tot: Val, ntasks: Val) -> Val {
    let c = al_wrap(al_div(tot, ntasks));
    if (c < 1) {
        1
    } else {
        c
    }
}

/// Partition AIR functions into contiguous weight-balanced groups for ordered pmap-vec dispatch.
pub fn xa_acr_pg_fn_groups(fns: Val, ntasks: Val) -> Val {
    let wr = xa_acr_pg_weigh_fns(fns, None, 0);
    xa_acr_pg_group_loop(head(wr), xa_acr_pg_cap(tail(wr), ntasks), None, 0, None)
}

/// True when a function list is large enough for a parallel ACR phase.
pub fn xa_acr_pg_p(fns: Val) -> Val {
    (xa_list_len(fns) >= xa_acr_pg_min_fns())
}

/// pmap-vec worker: audit, rewrite and poll one contiguous group of functions; returns (fns n-fns n-rw n-polls).
// local
fn xa_acr_p_proc_chunk(task: Val) -> Val {
    xa_acr_p_proc_fns(nth(0, task), nth(1, task), nth(2, task), nth(3, task), None, 0, 0, 0)
}

/// Build the proc-chunk task vector (group user-fns preempt-p poll-inst), one task per group in order.
// local
fn xa_acr_p_mk_proc_tasks(groups: Val, user_fns: Val, preempt_p: Val, poll_inst: Val, acc: Val) -> Val {
    if groups.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_acr_p_mk_proc_tasks(tail(groups), user_fns, preempt_p, poll_inst, cons(vec![head(groups), user_fns, preempt_p, poll_inst], acc))
    }
}

/// Concatenate proc-chunk results in group order and sum their function, rewrite and poll counts.
// local
fn xa_acr_p_merge_proc(res_vec: Val, i: Val, n: Val, acc_rev: Val, n_fns: Val, n_rw: Val, n_polls: Val) -> Val {
    if (i >= n) {
        vec![reverse(acc_rev), n_fns, n_rw, n_polls]
    } else {
        let r = al_at(res_vec, i);
        xa_acr_p_merge_proc(res_vec, al_wrap((i + 1)), n, xa_rev_prepend(nth(0, r), acc_rev), al_wrap((n_fns + nth(1, r))), al_wrap((n_rw + nth(2, r))), al_wrap((n_polls + nth(3, r))))
    }
}

/// xa-acr-p-proc-fns over contiguous weight-balanced groups in parallel: the same functions, counts and first error.
// local
fn xa_acr_p_proc_fns_par(fns: Val, user_fns: Val, preempt_p: Val, poll_inst: Val) -> Val {
    if (!al_truthy(&(xa_acr_pg_p(fns)))) {
        xa_acr_p_proc_fns(fns, user_fns, preempt_p, poll_inst, None, 0, 0, 0)
    } else {
        let tasks = xa_acr_p_mk_proc_tasks(xa_acr_pg_fn_groups(fns, xa_acr_pg_ntasks()), user_fns, preempt_p, poll_inst, None);
        let res_vec = pmap_vec(xa_acr_p_proc_chunk, tasks);
        xa_acr_p_merge_proc(res_vec, 0, res_vec.len(), None, 0, 0, 0)
    }
}

/// pmap-vec worker: verify one contiguous group of AIR functions against the shared module context, returning
/// the reversed diagnostic accumulator xa-air-v-verify-funcs-loop builds.
// local
fn xa_acr_verify_chunk(task: Val) -> Val {
    xa_air_v_verify_funcs_loop(
        nth(0, task),
        nth(1, task),
        nth(2, task),
        nth(3, task),
        nth(4, task),
        None
    )
}

/// Build the verify-chunk task vector (group mod-attrs fn-map data-map allow-priv-p) in group order.
// local
fn xa_acr_mk_verify_tasks(groups: Val, mod_attrs: Val, fn_map: Val, data_map: Val, allow_priv_p: Val, acc: Val) -> Val {
    if groups.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_acr_mk_verify_tasks(tail(groups), mod_attrs, fn_map, data_map, allow_priv_p, cons(vec![head(groups), mod_attrs, fn_map, data_map, allow_priv_p], acc))
    }
}

/// Stack the reversed per-group accumulators onto acc in group order, as the sequential loop would.
// local
fn xa_acr_verify_merge(res_vec: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_acr_verify_merge(res_vec, al_wrap((i + 1)), n, xa_append_fast(al_at(res_vec, i), acc))
    }
}

/// Parallel twin of xa-air-verify-mod-opts: the same module-level data, name and entry-alias checks, then every
/// function verified in contiguous parallel groups, returning the identical (ok-p errors) result in order.
pub fn xa_acr_verify_mod_par(mod_: Val, allow_priv_p: Val) -> Val {
    let funcs = xa_air_mod_funcs(mod_);
    if (!al_truthy(&(xa_acr_pg_p(funcs)))) {
        xa_air_verify_mod_opts(mod_, allow_priv_p)
    } else {
        let mod_attrs = xa_air_mod_attrs(mod_);
        let ep = if (allow_priv_p.is_none() && al_truthy(&(xa_air_v_has_attr_p(mod_attrs, "privileged")))) {
            vec![concat("[AIR verify] ", concat(xa_air_mod_name(mod_).to_string(), ": Module declares privileged attr without allow-privileged-p"))]
        } else {
            None
        };
        let mod_priv_p = (if al_truthy(&(allow_priv_p)) { xa_air_v_has_attr_p(mod_attrs, "privileged") } else { None });
        let dm_res = xa_air_v_build_data_map_opts(xa_air_mod_data(mod_), HashMap::new(), mod_priv_p, ep);
        let data_map = head(dm_res);
        let fm_res = xa_air_v_build_fn_map(funcs, HashMap::new(), tail(dm_res));
        let fn_map = xa_air_v_attach_eff_caps(funcs, head(fm_res), mod_priv_p);
        let e1b = xa_air_v_check_all_entry_aliases(funcs, fn_map, HashMap::new(), tail(fm_res));
        let tasks = xa_acr_mk_verify_tasks(xa_acr_pg_fn_groups(funcs, xa_acr_pg_ntasks()), mod_attrs, fn_map, data_map, allow_priv_p, None);
        let res_vec = pmap_vec(xa_acr_verify_chunk, tasks);
        let errs = reverse(xa_acr_verify_merge(res_vec, 0, res_vec.len(), e1b));
        vec![errs.is_none(), errs]
    }
}

/// Audit lmod/cmod0b/bclo-refs0 for unsupported features, rewrite actor ops/closures, optionally
/// insert entry and loop-header rt_acr_poll calls, fix effects, and verify via stock AIR verifier.
/// Large modules audit/rewrite and verify in ordered parallel groups (same result and first error).
pub fn xa_acr_audit_and_rewrite_mod(lmod: Val, cmod0b: Val, bclo_refs0: Val, preempt_p: Val) -> Val {
    let _d0 = xa_acr_p_audit_sexp_stk(vec![xa_air_mod_data(lmod)], "lmod-data");
    let _d1 = if cmod0b.is_none() {
        true
    } else {
        xa_acr_p_audit_sexp_stk(vec![xa_cmod_xcmdata(cmod0b)], "cmod-data")
    };
    let _d2 = if cmod0b.is_none() {
        true
    } else {
        xa_acr_p_audit_sexp_stk(vec![xa_cmod_xcmquos(cmod0b)], "cmod-quotes")
    };
    let bclo_new = xa_acr_p_filter_bclo_refs(bclo_refs0, None);
    let fns0 = xa_air_mod_funcs(lmod);
    let mod_caps = (if cmod0b.is_none() { None } else { xa_cmod_caps(cmod0b) });
    let user_fns = xa_acr_p_fn_name_set(fns0, mod_caps, HashMap::new());
    let poll_inst = xa_acr_p_mk_poll_inst();
    let pr = xa_acr_p_proc_fns_par(fns0, user_fns, preempt_p, poll_inst);
    let fns1 = xa_air_l_fix_effects_opts(nth(0, pr), None);
    let lmod_new = xa_air_mk_mod(xa_air_mod_name(lmod), xa_air_mod_data(lmod), fns1, xa_air_mod_attrs(lmod));
    let ver = xa_acr_verify_mod_par(lmod_new, None);
    if (nth(0, ver)).is_none() {
        panic!("{}", concat("acr-pass: AIR verification failed: ", xa_be_x64_join_errs(nth(1, ver))));
    } else {
        vec![lmod_new, bclo_new, vec![nth(1, pr), nth(2, pr), nth(3, pr)]]
    }
}

/// Lower the 8 stage-1 def chunks in order on this thread, as xa-air-m4b-par-vhl-chunk lowers each chunk, raising
/// a chunk's lowering error; returns a list of (hfuncs chunk-data data-kinds) in chunk order.
// local
fn xa_acr_fr_lower_chunks(tasks: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let task = al_at(tasks, i);
        let st0 = xa_air_l_mk_st(nth(2, task), HashMap::new(), None, nth(0, task));
        let st0a = xa_air_l_st_set_opts(st0, nth(4, task), None, None, nth(3, task));
        let lr = xa_air_l_lower_defs_loop(nth(1, task), st0a, None);
        if al_truthy(&(xa_air_err_p(lr))) {
            panic!("{}", tail(lr));
        } else {
            let chunk_data = tail(tail(lr));
            xa_acr_fr_lower_chunks(tasks, al_wrap((i + 1)), n, cons(vec![head(tail(lr)), chunk_data, xa_air_h2l_build_data_kinds(chunk_data, HashMap::new())], acc))
        }
    }
}

/// Concatenate every chunk's lowered functions in chunk order.
// local
fn xa_acr_fr_all_hfns(chunks: Val, acc_rev: Val) -> Val {
    if chunks.is_none() {
        reverse(acc_rev)
    } else {
        xa_acr_fr_all_hfns(tail(chunks), xa_rev_prepend(nth(0, head(chunks)), acc_rev))
    }
}

/// Concatenate every chunk's AIR data in chunk order (the stage-1 module data).
// local
fn xa_acr_fr_all_data(chunks: Val, acc_rev: Val) -> Val {
    if chunks.is_none() {
        reverse(acc_rev)
    } else {
        xa_acr_fr_all_data(tail(chunks), xa_rev_prepend(nth(1, head(chunks)), acc_rev))
    }
}

/// Total size weight of one function group.
// local
fn xa_acr_fr_group_weight(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        xa_acr_fr_group_weight(tail(fns), al_wrap((acc + xa_air_hfn_weight(head(fns)))))
    }
}

/// Push (weight . (canonical-index . task)) for every group of one chunk; returns (next-index . acc).
// local
fn xa_acr_fr_push_groups(groups: Val, dk: Val, ctx: Val, idx: Val, acc: Val) -> Val {
    if groups.is_none() {
        cons(idx, acc)
    } else {
        xa_acr_fr_push_groups(tail(groups), dk, ctx, al_wrap((idx + 1)), cons(
            cons(xa_acr_fr_group_weight(head(groups), 0), cons(idx, cons(head(groups), cons(dk, ctx)))),
            acc
        ))
    }
}

/// Build the weighted fused-pass tasks of all chunks in canonical (chunk, group) order.
// local
fn xa_acr_fr_mk_tasks(chunks: Val, cap: Val, ctx: Val, idx: Val, acc: Val) -> Val {
    if chunks.is_none() {
        reverse(acc)
    } else {
        let c = head(chunks);
        let groups = xa_acr_pg_group_loop(head(xa_acr_pg_weigh_fns(nth(0, c), None, 0)), cap, None, 0, None);
        let r = xa_acr_fr_push_groups(groups, nth(2, c), ctx, idx, acc);
        xa_acr_fr_mk_tasks(tail(chunks), cap, ctx, head(r), tail(r))
    }
}

/// Name set of the fused pass, built before the functions are optimized: every function name maps to t, or to its
/// hook triple when its base name is a hook stub. It equals the xa-acr-p-fn-name-set map of the canonical path
/// whenever every stub passes xa-acr-p-check-hook-stub, which xa-acr-fr-check-stubs applies in the pool.
// local
fn xa_acr_fr_name_set(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let nm = xa_air_fn_name(head(fns));
        let hk = xa_acr_p_hook_info(nm);
        xa_acr_fr_name_set(tail(fns), xa_sb_put(nm, (if hk.is_none() { true } else { hk }), acc))
    }
}

/// Apply xa-acr-p-check-hook-stub to every optimized, not yet rewritten function of a group that user-fns maps to a
/// hook triple (the same function form xa-acr-p-fn-name-set checks on the canonical path); raises on a bad stub.
// local
fn xa_acr_fr_check_stubs(fns: Val, user_fns: Val) -> Val {
    if fns.is_none() {
        true
    } else if pairp(xa_sb_get_val(xa_air_fn_name(head(fns)), user_fns)) {
        let _ok = xa_acr_p_check_hook_stub(head(fns), xa_sb_get_val(xa_air_fn_name(head(fns)), user_fns));
        xa_acr_fr_check_stubs(tail(fns), user_fns)
    } else {
        xa_acr_fr_check_stubs(tail(fns), user_fns)
    }
}

/// pmap-vec worker of the fused pass over one group (fns data-kinds user-fns preempt-p poll-inst bclo-tbl): stock
/// AIR-H opt -> H2L -> AIR-L opt, the stage-1 JIT/builtin-closure scans of the optimized functions, the hook-stub
/// checks, then the ACR audit/rewrite/poll. Returns (rewritten-fns n-fns n-rw n-polls jit-p bclo-refs-in-first-use-order).
// local
fn xa_acr_fr_chunk(task: Val) -> Val {
    let lfns = xa_air_par_vhl_list(nth(0, task), nth(1, task), None, None);
    let jit_p = al_or(
        xa_air_rt_any_jit_fn_p(lfns),
        || xa_air_rt_any_jit_ref_p(xa_air_rt_shake_scan_mod_fns(lfns, None))
    );
    let br = xa_air_rt_collect_fns_bclos(lfns, nth(5, task), HashMap::new(), None);
    let _stubs = xa_acr_fr_check_stubs(lfns, nth(2, task));
    let pr = xa_acr_p_proc_fns(lfns, nth(2, task), nth(3, task), nth(4, task), None, 0, 0, 0);
    vec![nth(0, pr), nth(1, pr), nth(2, pr), nth(3, pr), jit_p, reverse(tail(br))]
}

/// Strip weights and canonical indices from LPT-sorted tasks: (task-vec . canonical-index-list).
// local
fn xa_acr_fr_unzip(sorted: Val, tasks_rev: Val, idxs_rev: Val) -> Val {
    if sorted.is_none() {
        cons(xa_air_list_to_vec(reverse(tasks_rev)), reverse(idxs_rev))
    } else {
        let it = tail(head(sorted));
        xa_acr_fr_unzip(tail(sorted), cons(tail(it), tasks_rev), cons(head(it), idxs_rev))
    }
}

/// Index pool results by canonical task index.
// local
fn xa_acr_fr_index_res(res_vec: Val, p: Val, idxs: Val, m: Val) -> Val {
    if idxs.is_none() {
        m
    } else {
        xa_acr_fr_index_res(res_vec, al_wrap((p + 1)), tail(idxs), xa_sb_put(head(idxs), al_at(res_vec, p), m))
    }
}

/// Add the builtin-closure labels of one group (in first-use order) to the running first-use set.
// local
fn xa_acr_fr_merge_refs(refs: Val, seen: Val, acc: Val) -> Val {
    if refs.is_none() {
        cons(seen, acc)
    } else if al_truthy(&(xa_sb_has_p(head(refs), seen))) {
        xa_acr_fr_merge_refs(tail(refs), seen, acc)
    } else {
        xa_acr_fr_merge_refs(tail(refs), xa_sb_put(head(refs), true, seen), cons(head(refs), acc))
    }
}

/// Fold group results in canonical order: (rewritten-fns n-fns n-rw n-polls jit-p bclo-seen bclo-acc-rev).
// local
fn xa_acr_fr_fold(rm: Val, i: Val, n: Val, acc_rev: Val, n_fns: Val, n_rw: Val, n_polls: Val, jit_p: Val, seen: Val, bacc: Val) -> Val {
    if (i >= n) {
        vec![reverse(acc_rev), n_fns, n_rw, n_polls, jit_p, seen, bacc]
    } else {
        let r = xa_sb_get_val(i, rm);
        let mr = xa_acr_fr_merge_refs(nth(5, r), seen, bacc);
        xa_acr_fr_fold(rm, al_wrap((i + 1)), n, xa_rev_prepend(nth(0, r), acc_rev), al_wrap((n_fns + nth(1, r))), al_wrap((n_rw + nth(2, r))), al_wrap((n_polls + nth(3, r))), (if al_truthy(&(jit_p)) { jit_p } else { nth(4, r) }), head(mr), tail(mr))
    }
}

/// Fused parallel front half for a parallel-size stage 1 (see the section comment); raises on any error, which
/// xa-acr-front answers by replaying the canonical front half.
pub fn xa_acr_fr_fast(cmod0: Val, top_fn: Val, fn_lbl_map0: Val, preempt_p: Val, jit_msg: Val) -> Val {
    let sr = xa_air_l_scan_cmod(cmod0, top_fn, None);
    if al_truthy(&(xa_air_err_p(sr))) {
        panic!("{}", tail(sr));
    } else {
        let defs = nth(1, tail(sr));
        let n_defs = xa_list_len(defs);
        let tasks = xa_air_split_chunks_loop(
            defs,
            0,
            8,
            al_div(n_defs, 8),
            al_mod(n_defs, 8),
            0,
            1000000,
            nth(0, tail(sr)),
            top_fn,
            xa_air_l_cmod_pure_clo_p(cmod0, true),
            None,
            None,
            None
        );
        let chunks = xa_acr_fr_lower_chunks(tasks, 0, tasks.len(), None);
        let hfns = xa_acr_fr_all_hfns(chunks, None);
        let mod_data = xa_acr_fr_all_data(chunks, None);
        let bclo_tbl = xa_air_rt_bclo_table();
        let ctx = vec![xa_acr_fr_name_set(hfns, HashMap::new()), preempt_p, xa_acr_p_mk_poll_inst(), bclo_tbl];
        let cap = xa_acr_pg_cap(tail(xa_acr_pg_weigh_fns(hfns, None, 0)), xa_acr_pg_ntasks());
        let wtasks = xa_acr_fr_mk_tasks(chunks, cap, ctx, 0, None);
        let uz = xa_acr_fr_unzip(xa_air_wsort_desc(wtasks), None, None);
        let res_vec = pmap_vec(xa_acr_fr_chunk, head(uz));
        let fr = xa_acr_fr_fold(xa_acr_fr_index_res(res_vec, 0, tail(uz), HashMap::new()), 0, res_vec.len(), None, 0, 0, 0, None, HashMap::new(), None);
        let lfns = nth(0, fr);
        let fn_lbl_map = xa_air_reg_lifted_lams_loop(lfns, fn_lbl_map0, 0);
        let cmod0b = xa_air_emit_lam_clos(lfns, fn_lbl_map, top_fn, cmod0);
        let data_map = xa_air_build_data_map_loop(mod_data, HashMap::new());
        let b1 = xa_air_rt_scan_sexp_bclos(mod_data, bclo_tbl, nth(5, fr), nth(6, fr));
        if (al_truthy(&(nth(4, fr))) || al_truthy(&(xa_air_rt_any_jit_ref_p(tail(b1))))) {
            panic!("{}", jit_msg);
        } else {
            let b2 = xa_air_rt_scan_sexp_bclos(xa_cmod_xcmdata(cmod0b), bclo_tbl, head(b1), tail(b1));
            let b3 = xa_air_rt_scan_sexp_bclos(xa_cmod_xcmquos(cmod0b), bclo_tbl, head(b2), tail(b2));
            let _d0 = xa_acr_p_audit_sexp_stk(vec![mod_data], "lmod-data");
            let _d1 = xa_acr_p_audit_sexp_stk(vec![xa_cmod_xcmdata(cmod0b)], "cmod-data");
            let _d2 = xa_acr_p_audit_sexp_stk(vec![xa_cmod_xcmquos(cmod0b)], "cmod-quotes");
            let bclo_new = xa_acr_p_filter_bclo_refs(reverse(tail(b3)), None);
            let lmod1 = xa_air_mk_mod("module", mod_data, xa_air_l_fix_effects_opts(lfns, None), vec!["target-independent"]);
            let ver = xa_acr_verify_mod_par(lmod1, None);
            if (nth(0, ver)).is_none() {
                panic!("{}", concat("acr-pass: AIR verification failed: ", xa_be_x64_join_errs(nth(1, ver))));
            } else {
                vec![
                    top_fn,
                    fn_lbl_map,
                    cmod0b,
                    data_map,
                    lmod1,
                    bclo_new,
                    vec![nth(1, fr), nth(2, fr), nth(3, fr)]
                ]
            }
        }
    }
}

/// Canonical front half from a prepared module: the stock stage-1 body after frontend preparation (parallel
/// 8-chunk or sequential lowering exactly as xa-air-m4b-stage1-user), the JIT-host rejection with jit-msg, and
/// xa-acr-audit-and-rewrite-mod. Returns (top-fn fn-lbl-map cmod0b data-map lmod1 bclo-refs1 stats).
pub fn xa_acr_fr_seq(cmod0: Val, top_fn: Val, fn_lbl_map0: Val, par_p: Val, preempt_p: Val, jit_msg: Val) -> Val {
    let res_pr = if al_truthy(&(par_p)) {
        {
            let sr = xa_air_l_scan_cmod(cmod0, top_fn, None);
            if al_truthy(&(xa_air_err_p(sr))) {
                panic!("{}", tail(sr));
            } else {
                let fn_sigs = nth(0, tail(sr));
                let defs = nth(1, tail(sr));
                let pure_clo = xa_air_l_cmod_pure_clo_p(cmod0, true);
                let n_defs = xa_list_len(defs);
                let nworkers = 8;
                let qd = al_div(n_defs, nworkers);
                let rd = al_mod(n_defs, nworkers);
                let tasks = xa_air_split_chunks_loop(
                    defs,
                    0,
                    nworkers,
                    qd,
                    rd,
                    0,
                    1000000,
                    fn_sigs,
                    top_fn,
                    pure_clo,
                    None,
                    None,
                    None
                );
                let res_vec = pmap_vec(xa_air_m4b_par_vhl_chunk, tasks);
                let mpr = xa_air_merge_lower_chunks(res_vec, 0, None, None);
                let lfuncs = head(mpr);
                let mod_data = tail(mpr);
                let fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0);
                let cmod0b = xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0);
                let data_map = xa_air_build_data_map_loop(mod_data, HashMap::new());
                let lmod = xa_air_mk_mod("module", mod_data, lfuncs, vec!["target-independent"]);
                vec![fn_lbl_map, cmod0b, data_map, lmod]
            }
        }
    } else {
        {
            let lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, vec!["module", true, None]);
            let hmod = (if al_truthy(&(xa_air_err_p(lr))) { panic!("{}", tail(lr)) } else { tail(lr) });
            let mod_data = xa_air_mod_data(hmod);
            let data_map = xa_air_build_data_map_loop(mod_data, HashMap::new());
            let lmod = xa_air_opt_compile_hmod(None, hmod);
            let lfuncs = xa_air_mod_funcs(lmod);
            let fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0);
            let cmod0b = xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0);
            vec![fn_lbl_map, cmod0b, data_map, lmod]
        }
    };
    let fn_lbl_map = nth(0, res_pr);
    let cmod0b = nth(1, res_pr);
    let lmod = nth(3, res_pr);
    if al_truthy(&(xa_air_rt_mod_uses_jit_p(lmod))) {
        panic!("{}", jit_msg);
    } else {
        let pass_res = xa_acr_audit_and_rewrite_mod(lmod, cmod0b, xa_air_rt_collect_bclo_refs(lmod, cmod0b), preempt_p);
        vec![
            top_fn,
            fn_lbl_map,
            cmod0b,
            nth(2, res_pr),
            nth(0, pass_res),
            nth(1, pass_res),
            nth(2, pass_res)
        ]
    }
}

/// ACR front half shared by the x86-64 and AArch64 pipelines: prepare the user module once (as stock stage 1 does),
/// then take the fused parallel fast path for parallel-size programs, replaying the canonical front half on any
/// fast-path error; returns (top-fn fn-lbl-map cmod0b data-map lmod1 bclo-refs1 stats).
// !caps: (!jit !io !try)
pub fn xa_acr_front(forms: Val, o2_p: Val, preempt_p: Val, jit_msg: Val) -> Val {
    let cmod00 = xa_air_prep_cmod_opts(forms, "all", true, None, true, o2_p, None, None, true);
    let cmod0 = (if al_truthy(&(preempt_p)) { xa_cmod_with_acr_preempt(cmod00) } else { cmod00 });
    let top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0);
    let n_f0 = al_wrap((xa_list_len(xa_cmod_xcmfunord(cmod0)) + xa_list_len(xa_cmod_xcmtops(cmod0))));
    let fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
    let sb = xa_cmod_sandbox_p(cmod0);
    let par_p = (
        sb.is_none() &&
        (
            xa_cmod_caps(cmod0).is_none() &&
            ((n_f0 >= 160) && xa_air_wproof_module_proposals_p(cmod0).is_none())
        )
    );
    if (!al_truthy(&(par_p))) {
        xa_acr_fr_seq(cmod0, top_fn, fn_lbl_map0, None, preempt_p, jit_msg)
    } else {
        let r = xa_try(
            (|| {
                xa_acr_fr_fast(cmod0, top_fn, fn_lbl_map0, preempt_p, jit_msg)
            })
        );
        if al_eq(al_at(r, 0), sym("ok")) {
            al_at(r, 1)
        } else {
            xa_acr_fr_seq(cmod0, top_fn, fn_lbl_map0, true, preempt_p, jit_msg)
        }
    }
}

/// Return t iff external jump target lbl is a known noreturn error trap or unwind/guard exit.
// local
fn xa_acr_cfg_known_trap_p(lbl: Val) -> Val {
    if stringp(lbl) {
        if (!(lbl == "rt_err_i64_msg")) {
            al_or(
                xa_acr_p_starts_with_p(lbl, "rt_err_"),
                || al_or(
                    xa_acr_p_starts_with_p(lbl, "rt_prim_oob"),
                    || al_or(
                        xa_acr_p_starts_with_p(lbl, "rt_tail_guard"),
                        || (
                            (lbl == "rt_div_zero") ||
                            (
                                (lbl == "rt_fatal_str") ||
                                (
                                    (lbl == "rt_gc_oom") ||
                                    (
                                        (lbl == "rt_sb_stack_err") ||
                                        (
                                            (lbl == "rt_sb_cap_err") ||
                                            ((lbl == "rt_sandbox_fuel_err") || ((lbl == "rt_b_error") || (lbl == "rt_unwind_return")))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Update jump-table register tracking state across one non-terminating instruction using a strict
/// whitelist matching xa-be-x64-emit-switch-jtbl so no clobber can spoof a jump-table dispatch.
// local
fn xa_acr_cfg_step_jtbl(op: Val, ins: Val, jst: Val, tpfx: Val) -> Val {
    if (op == 15) {
        let r = nth(1, ins);
        let lbl = nth(2, ins);
        if (stringp(lbl) && al_truthy(&(xa_acr_p_starts_with_p(lbl, tpfx)))) {
            vec![sym("lea"), r, lbl]
        } else {
            None
        }
    } else if (op == 44) {
        let dst = nth(1, ins);
        let base = nth(2, ins);
        if (pairp(jst) && al_eq(head(jst), sym("lea")) && (nth(1, jst) == dst) && (nth(1, jst) == base)) {
            vec![sym("loaded"), dst, nth(2, jst)]
        } else {
            None
        }
    } else if ((op == 1) ||
        ((op == 2) && (nth(2, ins) == 5)) ||
        (op == 4) ||
        (((op == 163) || (op == 27)) && (nth(1, ins) == nth(2, ins)))) {
        if (pairp(jst) && al_eq(head(jst), sym("loaded")) && (!(nth(1, jst) == nth(1, ins)))) {
            jst
        } else {
            None
        }
    } else {
        None
    }
}

/// Exact 10-byte x86-64 GS-mode reduction decrement: sub qword ptr gs:[122880], 1.
pub fn xa_acr_inline_dec_bytes_gs() -> Val {
    bytes_concat(vec![bytes_u32(746801253), bytes_byte(37), bytes_u32(122880), bytes_byte(1)])
}

/// Exact 8-byte x86-64 tc-r15 reduction decrement: sub qword ptr [r15 + 122880], 1.
pub fn xa_acr_inline_dec_bytes_r15() -> Val {
    bytes_concat(vec![bytes_byte(73), bytes_byte(131), bytes_byte(175), bytes_u32(122880), bytes_byte(1)])
}

/// Extract the function's entry label string for globally unique inline-poll local labels, falling back to fname.
// local
fn xa_acr_fn_poll_tag(ir: Val, fname: Val) -> Val {
    if (pairp(ir) &&
        pairp(head(ir)) &&
        ((head(head(ir)) == 0) || al_eq(head(head(ir)), sym("lbl"))) &&
        pairp(tail(head(ir))) &&
        stringp(nth(1, head(ir)))) {
        nth(1, head(ir))
    } else {
        fname
    }
}

/// Rewrite every (9 "rt_acr_poll") in normalized x86-64 IR into an inline 2-instruction decrement+jcc
/// fast path with a cold (call "rt_acr_poll_slow") stub appended at the function tail.
// local
fn xa_acr_inline_poll_x64_loop(xs: Val, tag: Val, dec_b: Val, idx: Val, acc: Val, stubs: Val, orig: Val) -> Val {
    if xs.is_none() {
        if stubs.is_none() {
            orig
        } else {
            xa_append_fast(reverse(acc), reverse(stubs))
        }
    } else {
        let ins = head(xs);
        if (pairp(ins) && (head(ins) == 9) && pairp(tail(ins)) && (nth(1, ins) == "rt_acr_poll")) {
            let sfx = concat(tag, concat("_", idx.to_string()));
            let cold_lbl = concat(".Lacr_p_", sfx);
            let res_lbl = concat(".Lacr_pr_", sfx);
            let acc1 = cons(vec![0, res_lbl], cons(vec![5, "le", cold_lbl], cons(vec![48, dec_b], acc)));
            let st1 = cons(vec![7, res_lbl], cons(vec![9, "rt_acr_poll_slow"], cons(vec![0, cold_lbl], stubs)));
            xa_acr_inline_poll_x64_loop(tail(xs), tag, dec_b, al_wrap((idx + 1)), acc1, st1, orig)
        } else {
            xa_acr_inline_poll_x64_loop(tail(xs), tag, dec_b, idx, cons(ins, acc), stubs, orig)
        }
    }
}

/// Inline preemption fast paths in compiled x86-64 user function IR (GS mode when r15-p is nil, tc-r15 when truthy).
pub fn xa_acr_inline_poll_x64(ir: Val, fname: Val, r15_p: Val) -> Val {
    xa_acr_inline_poll_x64_loop(ir, xa_acr_fn_poll_tag(ir, fname), (if al_truthy(&(r15_p)) { xa_acr_inline_dec_bytes_r15() } else { xa_acr_inline_dec_bytes_gs() }), 0, None, None, ir)
}

/// Rewrite every (bl "rt_acr_poll") in AArch64 user IR into an inline TC+122880 decrement+bcond fast path
/// using IP0/IP1 scratch regs (x16/x17) with a cold (bl "rt_acr_poll_slow") stub appended at the function tail.
// local
fn xa_acr_inline_poll_a64_loop(xs: Val, tag: Val, idx: Val, acc: Val, stubs: Val, orig: Val) -> Val {
    if xs.is_none() {
        if stubs.is_none() {
            orig
        } else {
            xa_append_fast(reverse(acc), reverse(stubs))
        }
    } else {
        let ins = head(xs);
        if (pairp(ins) &&
            al_eq(head(ins), sym("bl")) &&
            pairp(tail(ins)) &&
            (nth(1, ins) == "rt_acr_poll")) {
            let sfx = concat(tag, concat("_", idx.to_string()));
            let cold_lbl = concat(".Lacr_p_", sfx);
            let res_lbl = concat(".Lacr_pr_", sfx);
            let acc1 = cons(
                vec![sym("lbl"), res_lbl],
                cons(
                    vec![sym("bcond"), "le", cold_lbl],
                    cons(
                        vec![sym("str-x"), 17, 16, 0],
                        cons(
                            vec![sym("subs-i"), 17, 17, 1],
                            cons(vec![sym("ldr-x"), 17, 16, 0], cons(vec![sym("add-i12"), 16, 28, 30], acc))
                        )
                    )
                )
            );
            let st1 = cons(
                vec![sym("b"), res_lbl],
                cons(vec![sym("bl"), "rt_acr_poll_slow"], cons(vec![sym("lbl"), cold_lbl], stubs))
            );
            xa_acr_inline_poll_a64_loop(tail(xs), tag, al_wrap((idx + 1)), acc1, st1, orig)
        } else {
            xa_acr_inline_poll_a64_loop(tail(xs), tag, idx, cons(ins, acc), stubs, orig)
        }
    }
}

/// Inline preemption fast paths in compiled AArch64 user function IR.
pub fn xa_acr_inline_poll_a64(ir: Val, fname: Val) -> Val {
    xa_acr_inline_poll_a64_loop(ir, xa_acr_fn_poll_tag(ir, fname), 0, None, None, ir)
}

/// True iff normalized x86-64 instruction ins is the exact active-mode reduction decrement byte sequence.
// local
fn xa_acr_cfg_inline_dec_p(ins: Val, dec_b: Val) -> Val {
    (
        pairp(ins) &&
        ((head(ins) == 48) && (pairp(tail(ins)) && (stringp(nth(1, ins)) && (nth(1, ins) == dec_b))))
    )
}

/// Pre-scan normalized x86-64 IR for exact cold poll stubs: (0 .L...) (9 "rt_acr_poll_slow") (7|8 resume-lbl).
/// Duplicate or malformed label definitions are marked 'bad so no spoofed stub can ever validate a poll site.
// local
fn xa_acr_cfg_scan_cold_stubs(xs: Val, addr_refs: Val, cm: Val) -> Val {
    if xs.is_none() {
        cm
    } else {
        let ins = head(xs);
        let rest = tail(xs);
        if (pairp(ins) && (head(ins) == 0) && pairp(tail(ins))) {
            let lbl = nth(1, ins);
            if al_truthy(&(xa_sb_has_p(lbl, cm))) {
                xa_acr_cfg_scan_cold_stubs(rest, addr_refs, xa_sb_put(lbl, sym("bad"), cm))
            } else if (stringp(lbl) &&
                al_truthy(&(xa_acr_p_starts_with_p(lbl, ".L"))) &&
                (!(al_truthy(&(xa_sb_has_p(lbl, addr_refs))))) &&
                pairp(rest) &&
                pairp(tail(rest)) &&
                (head(rest) == vec![9, "rt_acr_poll_slow"]) &&
                pairp(head(tail(rest))) &&
                ((head(head(tail(rest))) == 7) || (head(head(tail(rest))) == 8)) &&
                pairp(tail(head(tail(rest)))) &&
                al_truthy(&(xa_acr_cfg_local_lbl_p(nth(1, head(tail(rest))))))) {
                xa_acr_cfg_scan_cold_stubs(rest, addr_refs, xa_sb_put(lbl, cons(sym("ok"), nth(1, head(tail(rest)))), cm))
            } else {
                xa_acr_cfg_scan_cold_stubs(rest, addr_refs, xa_sb_put(lbl, sym("bad"), cm))
            }
        } else {
            xa_acr_cfg_scan_cold_stubs(rest, addr_refs, cm)
        }
    }
}

/// Match a verified x86-64 inline poll fast path: exact dec + (5|6 "le" cold) + (0 resume) with matching cold stub.
/// Returns resume-lbl on exact match, or nil.
// local
fn xa_acr_cfg_match_inline_poll(ins: Val, rest: Val, cold_map: Val, dec_b: Val) -> Val {
    if (al_truthy(&(xa_acr_cfg_inline_dec_p(ins, dec_b))) && pairp(rest) && pairp(tail(rest))) {
        let jins = head(rest);
        let lins = head(tail(rest));
        if (pairp(jins) &&
            ((head(jins) == 5) || (head(jins) == 6)) &&
            pairp(tail(jins)) &&
            (nth(1, jins) == "le") &&
            pairp(tail(tail(jins))) &&
            pairp(lins) &&
            (head(lins) == 0) &&
            pairp(tail(lins))) {
            let cold_lbl = nth(2, jins);
            let res_lbl = nth(1, lins);
            let st = xa_sb_get_val(cold_lbl, cold_map);
            if (pairp(st) && al_eq(head(st), sym("ok")) && (tail(st) == res_lbl)) {
                res_lbl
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

/// Construct a raw machine basic block record before local-label resolution:
/// (list bid icnt poll-p term-kind term-arg fall-p lbls-rev).
// local
fn xa_acr_cfg_mk_raw(bid: Val, icnt: Val, poll_p: Val, tkind: Val, targ: Val, fall_p: Val, lbls_rev: Val) -> Val {
    vec![bid, icnt, poll_p, tkind, targ, fall_p, lbls_rev]
}

/// Partition normalized x86-64 IR into machine basic blocks, splitting immediately after every
/// (call "rt_acr_poll") or verified inline decrement+jcc+cold-stub poll so every poll-free path is exact.
// local
fn xa_acr_cfg_split(xs: Val, bid: Val, icnt: Val, jst: Val, lbls_rev: Val, lbl_map: Val, raw_acc: Val, cold_map: Val, dec_b: Val, tpfx: Val) -> Val {
    if xs.is_none() {
        if ((icnt > 0) || (!lbls_rev.is_none())) {
            cons(
                reverse(cons(xa_acr_cfg_mk_raw(bid, icnt, None, sym("none"), None, None, lbls_rev), raw_acc)),
                lbl_map
            )
        } else {
            cons(reverse(raw_acc), lbl_map)
        }
    } else {
        let ins = head(xs);
        let rest = tail(xs);
        let op = (if pairp(ins) { head(ins) } else { -1 });
        let in_res = (if (op == 48) { xa_acr_cfg_match_inline_poll(ins, rest, cold_map, dec_b) } else { None });
        if (!in_res.is_none()) {
            let blk = xa_acr_cfg_mk_raw(bid, al_wrap((icnt + 2)), true, sym("poll"), None, None, lbls_rev);
            let nbid = al_wrap((bid + 1));
            xa_acr_cfg_split(tail(tail(rest)), nbid, 0, None, vec![in_res], xa_sb_put(in_res, nbid, lbl_map), cons(blk, raw_acc), cold_map, dec_b, tpfx)
        } else if (op == 0) {
            let lbl = nth(1, ins);
            if (icnt > 0) {
                let blk = xa_acr_cfg_mk_raw(bid, icnt, None, sym("fall"), None, true, lbls_rev);
                let nbid = al_wrap((bid + 1));
                xa_acr_cfg_split(rest, nbid, 0, None, vec![lbl], xa_sb_put(lbl, nbid, lbl_map), cons(blk, raw_acc), cold_map, dec_b, tpfx)
            } else {
                xa_acr_cfg_split(rest, bid, 0, None, cons(lbl, lbls_rev), xa_sb_put(lbl, bid, lbl_map), raw_acc, cold_map, dec_b, tpfx)
            }
        } else if ((op == 50) || (op == 51) || (op == 191)) {
            xa_acr_cfg_split(rest, bid, icnt, jst, lbls_rev, lbl_map, raw_acc, cold_map, dec_b, tpfx)
        } else if (op == 9) {
            let tgt = nth(1, ins);
            let nic = al_wrap((icnt + 1));
            if (tgt == "rt_acr_poll") {
                let blk = xa_acr_cfg_mk_raw(bid, nic, true, sym("poll"), None, None, lbls_rev);
                xa_acr_cfg_split(rest, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), cold_map, dec_b, tpfx)
            } else if al_truthy(&(xa_acr_cfg_known_trap_p(tgt))) {
                let has_ud2 = (pairp(rest) && (pairp(head(rest)) && (head(head(rest)) == 75)));
                let rest1 = (if al_truthy(&(has_ud2)) { tail(rest) } else { rest });
                let nic1 = (if al_truthy(&(has_ud2)) { al_wrap((nic + 1)) } else { nic });
                let blk = xa_acr_cfg_mk_raw(bid, nic1, None, sym("trap"), tgt, None, lbls_rev);
                xa_acr_cfg_split(rest1, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), cold_map, dec_b, tpfx)
            } else {
                xa_acr_cfg_split(rest, bid, nic, None, lbls_rev, lbl_map, raw_acc, cold_map, dec_b, tpfx)
            }
        } else if ((op == 5) || (op == 6)) {
            let blk = xa_acr_cfg_mk_raw(bid, al_wrap((icnt + 1)), None, sym("jcc"), nth(2, ins), true, lbls_rev);
            xa_acr_cfg_split(rest, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), cold_map, dec_b, tpfx)
        } else if ((op == 7) || (op == 8)) {
            let blk = xa_acr_cfg_mk_raw(bid, al_wrap((icnt + 1)), None, sym("jmp"), nth(1, ins), None, lbls_rev);
            xa_acr_cfg_split(rest, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), cold_map, dec_b, tpfx)
        } else if (op == 21) {
            let blk = xa_acr_cfg_mk_raw(bid, al_wrap((icnt + 1)), None, sym("ret"), None, None, lbls_rev);
            xa_acr_cfg_split(rest, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), cold_map, dec_b, tpfx)
        } else if (op == 60) {
            let r = nth(1, ins);
            let is_jtbl = (pairp(jst) && (al_eq(head(jst), sym("loaded")) && (nth(1, jst) == r)));
            let blk = xa_acr_cfg_mk_raw(bid, al_wrap((icnt + 1)), None, (if al_truthy(&(is_jtbl)) { sym("jtbl") } else { sym("jmp-r") }), (if al_truthy(&(is_jtbl)) { nth(2, jst) } else { r }), None, lbls_rev);
            xa_acr_cfg_split(rest, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), cold_map, dec_b, tpfx)
        } else {
            xa_acr_cfg_split(rest, bid, al_wrap((icnt + 1)), xa_acr_cfg_step_jtbl(op, ins, jst, tpfx), lbls_rev, lbl_map, raw_acc, cold_map, dec_b, tpfx)
        }
    }
}

/// True iff any label in lbls starts with pfx.
// local
fn xa_acr_cfg_lbls_has_pfx_p(lbls: Val, pfx: Val) -> Val {
    if lbls.is_none() {
        None
    } else if al_truthy(&(xa_acr_p_starts_with_p(head(lbls), pfx))) {
        true
    } else {
        xa_acr_cfg_lbls_has_pfx_p(tail(lbls), pfx)
    }
}

/// Collect local block IDs for one switch jump table starting immediately after its jmp-r block:
/// contiguous <objpfx>xjta_* trampoline blocks up through the switch's <objpfx>xjtd_* default block.
// local
fn xa_acr_cfg_scan_local_jtbl(raw_vec: Val, i: Val, nb: Val, apfx: Val, dpfx: Val, acc: Val) -> Val {
    if (i >= nb) {
        reverse(acc)
    } else {
        let lbls = nth(6, al_at(raw_vec, i));
        if al_truthy(&(xa_acr_cfg_lbls_has_pfx_p(lbls, apfx))) {
            xa_acr_cfg_scan_local_jtbl(raw_vec, al_wrap((i + 1)), nb, apfx, dpfx, cons(i, acc))
        } else if al_truthy(&(xa_acr_cfg_lbls_has_pfx_p(lbls, dpfx))) {
            reverse(cons(i, acc))
        } else if al_truthy(&(xa_acr_cfg_lbls_has_pfx_p(lbls, ".Lswdr_"))) {
            xa_acr_cfg_scan_local_jtbl(raw_vec, al_wrap((i + 1)), nb, apfx, dpfx, acc)
        } else {
            reverse(acc)
        }
    }
}

/// Fallback: collect all block IDs in the function carrying any <objpfx>xjta_* or <objpfx>xjtd_* label.
// local
fn xa_acr_cfg_all_jtbl_targets(raw_vec: Val, i: Val, nb: Val, apfx: Val, dpfx: Val, acc: Val) -> Val {
    if (i >= nb) {
        reverse(acc)
    } else {
        let lbls = nth(6, al_at(raw_vec, i));
        if (al_truthy(&(xa_acr_cfg_lbls_has_pfx_p(lbls, apfx))) ||
            al_truthy(&(xa_acr_cfg_lbls_has_pfx_p(lbls, dpfx)))) {
            xa_acr_cfg_all_jtbl_targets(raw_vec, al_wrap((i + 1)), nb, apfx, dpfx, cons(i, acc))
        } else {
            xa_acr_cfg_all_jtbl_targets(raw_vec, al_wrap((i + 1)), nb, apfx, dpfx, acc)
        }
    }
}

/// Append block ID dst to succs if not already present.
// local
fn xa_acr_cfg_add_succ(dst: Val, succs: Val) -> Val {
    if al_truthy(&(xa_air_v_in_list_p(dst, succs))) {
        succs
    } else {
        cons(dst, succs)
    }
}

/// Walk newly prepended cmod .data entries (from cur down to stop-tail) and map each <tpfx>* label
/// to its list of target label strings for exact post-RA x86-64 jump-table CFG verification.
pub fn xa_acr_extract_jtbls_pfx(cur: Val, stop_tail: Val, tgts: Val, acc: Val, tpfx: Val) -> Val {
    if (cur.is_none() || al_eq(cur, stop_tail)) {
        acc
    } else {
        let it = head(cur);
        let op = (if (pairp(it) && numberp(head(it))) { head(it) } else { -1 });
        if ((op == 47) && pairp(tail(it)) && stringp(nth(1, it))) {
            xa_acr_extract_jtbls_pfx(tail(cur), stop_tail, cons(nth(1, it), tgts), acc, tpfx)
        } else if ((op == 0) &&
            pairp(tail(it)) &&
            stringp(nth(1, it)) &&
            al_truthy(&(xa_acr_p_starts_with_p(nth(1, it), tpfx)))) {
            xa_acr_extract_jtbls_pfx(tail(cur), stop_tail, None, xa_sb_put(nth(1, it), tgts, acc), tpfx)
        } else {
            xa_acr_extract_jtbls_pfx(tail(cur), stop_tail, None, acc, tpfx)
        }
    }
}

/// Whole-program wrapper for `xa-acr-extract-jtbls-pfx` matching unprefixed `xjtbl_*` labels.
pub fn xa_acr_extract_jtbls(cur: Val, stop_tail: Val, tgts: Val, acc: Val) -> Val {
    xa_acr_extract_jtbls_pfx(cur, stop_tail, tgts, acc, "xjtbl_")
}

/// Resolve a table's target labels to unique blocks, including repeated default slots and aliases.
// local
fn xa_acr_cfg_resolve_jtbl_tgts(tgts: Val, lbl_map: Val, fn_name: Val, tlbl: Val, seen: Val, acc: Val) -> Val {
    if tgts.is_none() {
        reverse(acc)
    } else {
        let bid = xa_sb_get_val(head(tgts), lbl_map);
        if bid.is_none() {
            panic!("{}", xa_cat4("acr-cfg: jump table ", tlbl, " references unknown label in ", fn_name));
        } else if al_truthy(&(xa_sb_has_p(bid, seen))) {
            xa_acr_cfg_resolve_jtbl_tgts(tail(tgts), lbl_map, fn_name, tlbl, seen, acc)
        } else {
            xa_acr_cfg_resolve_jtbl_tgts(tail(tgts), lbl_map, fn_name, tlbl, xa_sb_put(bid, true, seen), cons(bid, acc))
        }
    }
}

/// Resolve raw machine blocks into (list icnt-vec succs-vec ext-vec) representing the poll-free CFG.
// local
fn xa_acr_cfg_resolve(raw_vec: Val, i: Val, nb: Val, lbl_map: Val, jtbl_map: Val, fn_name: Val, apfx: Val, dpfx: Val, ic_acc: Val, sc_acc: Val, ex_acc: Val) -> Val {
    if (i >= nb) {
        vec![
            xa_air_list_to_vec(reverse(ic_acc)),
            xa_air_list_to_vec(reverse(sc_acc)),
            xa_air_list_to_vec(reverse(ex_acc))
        ]
    } else {
        let rb = al_at(raw_vec, i);
        let icnt = nth(1, rb);
        let poll_p = nth(2, rb);
        let tkind = nth(3, rb);
        let targ = nth(4, rb);
        let fall_p = nth(5, rb);
        let next_bid = al_wrap((i + 1));
        let s0 = if ((!al_truthy(&(poll_p))) && al_truthy(&(fall_p)) && (next_bid < nb)) {
            vec![next_bid]
        } else {
            None
        };
        let res = (if al_truthy(&(poll_p)) { cons(None, None) } else { (if (al_eq(tkind, sym("jmp")) || al_eq(tkind, sym("jcc"))) { {
            let hit = xa_sb_get(targ, lbl_map);
            if (!hit.is_none()) {
                cons(xa_acr_cfg_add_succ(tail(hit), s0), None)
            } else if al_truthy(&(xa_acr_cfg_known_trap_p(targ))) {
                cons(s0, None)
            } else {
                cons(s0, targ)
            }
        } } else { (if al_eq(tkind, sym("jtbl")) { {
            let jhit = (if jtbl_map.is_none() { None } else { xa_sb_get(targ, jtbl_map) });
            if (!jhit.is_none()) {
                let tgts = xa_acr_cfg_resolve_jtbl_tgts(tail(jhit), lbl_map, fn_name, targ.to_string(), None, None);
                if tgts.is_none() {
                    panic!("{}", concat("acr-cfg: empty jump table ", concat(targ.to_string(), concat(" in ", fn_name))));
                } else {
                    cons(tgts, None)
                }
            } else if (!jtbl_map.is_none()) {
                panic!("{}", xa_cat4("acr-cfg: jump table ", targ.to_string(), " missing from .data metadata in ", fn_name));
            } else {
                let loc = xa_acr_cfg_scan_local_jtbl(raw_vec, next_bid, nb, apfx, dpfx, None);
                let tgts = if (!loc.is_none()) {
                    loc
                } else {
                    xa_acr_cfg_all_jtbl_targets(raw_vec, 0, nb, apfx, dpfx, None)
                };
                if tgts.is_none() {
                    panic!("{}", concat("acr-cfg: switch jump table has no local xjta_/xjtd_ targets in ", fn_name));
                } else {
                    cons(tgts, None)
                }
            }
        } } else { (if al_eq(tkind, sym("jmp-r")) { cons(None, concat("jmp-r:", targ.to_string())) } else { cons(s0, None) }) }) }) });
        xa_acr_cfg_resolve(raw_vec, al_wrap((i + 1)), nb, lbl_map, jtbl_map, fn_name, apfx, dpfx, cons(icnt, ic_acc), cons(head(res), sc_acc), cons(tail(res), ex_acc))
    }
}

/// Mark every target in succs as having at least one incoming CFG edge.
// local
fn xa_acr_cfg_mark_succs(succs: Val, has_in: Val) -> Val {
    if succs.is_none() {
        has_in
    } else {
        xa_acr_cfg_mark_succs(tail(succs), xa_sb_put(head(succs), true, has_in))
    }
}

/// Build set of blocks with at least one incoming edge (including fallthrough from poll blocks).
// local
fn xa_acr_cfg_collect_indeg(raw_vec: Val, succs_v: Val, i: Val, nb: Val, has_in: Val) -> Val {
    if (i >= nb) {
        has_in
    } else {
        let rb = al_at(raw_vec, i);
        let poll_p = nth(2, rb);
        let has1 = xa_acr_cfg_mark_succs(al_at(succs_v, i), has_in);
        let has2 = if (al_truthy(&(poll_p)) && (al_wrap((i + 1)) < nb)) {
            xa_sb_put(al_wrap((i + 1)), true, has1)
        } else {
            has1
        };
        xa_acr_cfg_collect_indeg(raw_vec, succs_v, al_wrap((i + 1)), nb, has2)
    }
}

/// True iff lbl is function-local: a number (the encoder resolves numeric labels only inside their own
/// function) or a ".L" string. Any other string label is global and can be entered from outside.
// local
fn xa_acr_cfg_local_lbl_p(lbl: Val) -> Val {
    (if numberp(lbl) { true } else { xa_acr_p_starts_with_p(lbl, ".L") })
}

/// True iff a block's labels include a global entry label other than an <objpfx>xjta_/<objpfx>xjtd_ jump-table target,
/// which is entered only through a jtbl edge (enforced by xa-acr-cfg-check-jtbl-covered).
// local
fn xa_acr_cfg_lbls_global_p(lbls: Val, apfx: Val, dpfx: Val) -> Val {
    if lbls.is_none() {
        None
    } else if ((!al_truthy(&(xa_acr_cfg_local_lbl_p(head(lbls))))) &&
        (!(al_truthy(&(xa_acr_p_starts_with_p(head(lbls), apfx))))) &&
        (!(al_truthy(&(xa_acr_p_starts_with_p(head(lbls), dpfx)))))) {
        true
    } else {
        xa_acr_cfg_lbls_global_p(tail(lbls), apfx, dpfx)
    }
}

/// Add every string operand of one instruction to refs. A string always names a label; a number in a non-label
/// op is a register or an immediate that the encoder never resolves as a label.
// local
fn xa_acr_cfg_add_str_operands(ops: Val, refs: Val) -> Val {
    if ops.is_none() {
        refs
    } else if stringp(head(ops)) {
        xa_acr_cfg_add_str_operands(tail(ops), xa_sb_put(head(ops), true, refs))
    } else {
        xa_acr_cfg_add_str_operands(tail(ops), refs)
    }
}

/// Collect address-taken labels over every instruction, dead blocks included: the label operand of each non-branch
/// label op (call 9, lea/load/store-rip 15-17, quad-label 47) plus any string operand of other non-label ops. A
/// catch frame's handler lea makes its landing pad enterable by runtime unwind. Branch targets (ops 5-8) are CFG
/// edges, not entries, and label definitions (op 0) are not references.
// local
fn xa_acr_cfg_addr_refs(xs: Val, refs: Val) -> Val {
    if xs.is_none() {
        refs
    } else {
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { -1 });
        if ((op <= 0) || (op == 5) || (op == 6) || (op == 7) || (op == 8)) {
            xa_acr_cfg_addr_refs(tail(xs), refs)
        } else if ((op == 15) || (op == 16)) {
            xa_acr_cfg_addr_refs(tail(xs), xa_sb_put(nth(2, ins), true, refs))
        } else if ((op == 9) || (op == 17) || (op == 47)) {
            xa_acr_cfg_addr_refs(tail(xs), xa_sb_put(nth(1, ins), true, refs))
        } else {
            xa_acr_cfg_addr_refs(tail(xs), xa_acr_cfg_add_str_operands(tail(ins), refs))
        }
    }
}

/// True iff any label in lbls is in the address-taken label set refs.
// local
fn xa_acr_cfg_lbls_in_refs_p(lbls: Val, refs: Val) -> Val {
    if lbls.is_none() {
        None
    } else if al_truthy(&(xa_sb_has_p(head(lbls), refs))) {
        true
    } else {
        xa_acr_cfg_lbls_in_refs_p(tail(lbls), refs)
    }
}

/// Collect the poll-free entry roots: block 0, every block with a global entry label, and every block with an
/// address-taken label, regardless of incoming edges. An edge from a dead block or a polled path never shields a
/// landing pad that runtime unwind enters directly. An unreferenced local label (dead code left behind by -O2
/// jump threading) never executes, so its block is not a root.
// local
fn xa_acr_cfg_collect_roots(raw_vec: Val, i: Val, nb: Val, refs: Val, apfx: Val, dpfx: Val, acc: Val) -> Val {
    if (i >= nb) {
        reverse(acc)
    } else {
        let lbls = nth(6, al_at(raw_vec, i));
        if ((i == 0) ||
            al_truthy(&(xa_acr_cfg_lbls_global_p(lbls, apfx, dpfx))) ||
            al_truthy(&(xa_acr_cfg_lbls_in_refs_p(lbls, refs)))) {
            xa_acr_cfg_collect_roots(raw_vec, al_wrap((i + 1)), nb, refs, apfx, dpfx, cons(i, acc))
        } else {
            xa_acr_cfg_collect_roots(raw_vec, al_wrap((i + 1)), nb, refs, apfx, dpfx, acc)
        }
    }
}

/// Fail closed if any <objpfx>xjta_/<objpfx>xjtd_ jump-table target block was not claimed by at least one jtbl edge.
// local
fn xa_acr_cfg_check_jtbl_covered(raw_vec: Val, i: Val, nb: Val, has_in: Val, fn_name: Val, apfx: Val, dpfx: Val) -> Val {
    if (i >= nb) {
        true
    } else {
        let lbls = nth(6, al_at(raw_vec, i));
        if ((al_truthy(&(xa_acr_cfg_lbls_has_pfx_p(lbls, apfx))) ||
                al_truthy(&(xa_acr_cfg_lbls_has_pfx_p(lbls, dpfx)))) &&
            (!(al_truthy(&(xa_sb_has_p(i, has_in)))))) {
            panic!("{}", xa_cat4("acr-cfg: unclaimed jump-table target in ", fn_name, " at block ", i.to_string()));
        } else {
            xa_acr_cfg_check_jtbl_covered(raw_vec, al_wrap((i + 1)), nb, has_in, fn_name, apfx, dpfx)
        }
    }
}

/// Iterative reachability from root blocks over the poll-free CFG; fail closed on any external tail-jump.
// local
fn xa_acr_cfg_check_entry_tail(stk: Val, seen: Val, succs_v: Val, ext_v: Val, fn_name: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let u = head(stk);
        let rest = tail(stk);
        if al_truthy(&(xa_sb_has_p(u, seen))) {
            xa_acr_cfg_check_entry_tail(rest, seen, succs_v, ext_v, fn_name)
        } else {
            let ext = al_at(ext_v, u);
            if (!ext.is_none()) {
                panic!("{}", xa_cat4("acr-cfg: unpolled external tail-jump in ", fn_name, " -> ", ext));
            } else {
                xa_acr_cfg_check_entry_tail(xa_append_fast(al_at(succs_v, u), rest), xa_sb_put(u, true, seen), succs_v, ext_v, fn_name)
            }
        }
    }
}

/// Reject a poll-free cycle and compute longest paths in one DFS. A node absent from state is
/// unvisited, -1 is on the current DFS stack, and a nonnegative entry is its finished path length.
// local
fn xa_acr_cfg_dfs_paths(stk: Val, state: Val, mx: Val, icnt_v: Val, succs_v: Val, fn_name: Val, prefix: Val) -> Val {
    if stk.is_none() {
        cons(state, mx)
    } else {
        let top = head(stk);
        let u = head(top);
        let best = nth(1, top);
        let rem = tail(tail(top));
        let rest = tail(stk);
        if rem.is_none() {
            let du = al_wrap((al_at(icnt_v, u) + best));
            let parent = (if rest.is_none() { None } else { head(rest) });
            let next = if ((!parent.is_none()) && (du > nth(1, parent))) {
                cons(cons(head(parent), cons(du, tail(tail(parent)))), tail(rest))
            } else {
                rest
            };
            xa_acr_cfg_dfs_paths(next, xa_sb_put(u, du, state), (if (du > mx) { du } else { mx }), icnt_v, succs_v, fn_name, prefix)
        } else {
            let v = head(rem);
            let dv = xa_sb_get_val(v, state);
            if dv.is_none() {
                xa_acr_cfg_dfs_paths(cons(cons(v, cons(0, al_at(succs_v, v))), cons(cons(u, cons(best, tail(rem))), rest)), xa_sb_put(v, -1, state), mx, icnt_v, succs_v, fn_name, prefix)
            } else if (dv == -1) {
                panic!("{}", xa_cat4(prefix, fn_name, " at block ", v.to_string()));
            } else {
                xa_acr_cfg_dfs_paths(cons(cons(u, cons((if (dv > best) { dv } else { best }), tail(rem))), rest), state, mx, icnt_v, succs_v, fn_name, prefix)
            }
        }
    }
}

/// Verify every block, not just entry-reachable blocks, and return the longest poll-free path.
pub fn xa_acr_cfg_all_paths(b: Val, nb: Val, state: Val, mx: Val, icnt_v: Val, succs_v: Val, fn_name: Val, prefix: Val) -> Val {
    if (b >= nb) {
        mx
    } else if al_truthy(&(xa_sb_has_p(b, state))) {
        xa_acr_cfg_all_paths(al_wrap((b + 1)), nb, state, mx, icnt_v, succs_v, fn_name, prefix)
    } else {
        let r = xa_acr_cfg_dfs_paths(vec![cons(b, cons(0, al_at(succs_v, b)))], xa_sb_put(b, -1, state), mx, icnt_v, succs_v, fn_name, prefix);
        xa_acr_cfg_all_paths(al_wrap((b + 1)), nb, head(r), tail(r), icnt_v, succs_v, fn_name, prefix)
    }
}

/// Verify post-RA numeric IR from the peepholer with an explicit unit label prefix (`""` for whole-program builds,
/// `objid` for XAO units) so `<objpfx>xjtbl_*` / `<objpfx>xjta_*` / `<objpfx>xjtd_*` switch tables verify fail-closed.
pub fn xa_acr_verify_post_ra_cfg_norm_pfx(fn_name: Val, insts: Val, jtbl_map: Val, r15_p: Val, pfx: Val) -> Val {
    let insts_2 = insts;
    if insts_2.is_none() {
        panic!("{}", concat("acr-cfg: empty IR for ", fn_name));
    } else {
        let tpfx = concat(pfx, "xjtbl_");
        let apfx = concat(pfx, "xjta_");
        let dpfx = concat(pfx, "xjtd_");
        let addr_refs = xa_acr_cfg_addr_refs(insts_2, HashMap::new());
        let cold_map = xa_acr_cfg_scan_cold_stubs(insts_2, addr_refs, HashMap::new());
        let dec_b = (if al_truthy(&(r15_p)) { xa_acr_inline_dec_bytes_r15() } else { xa_acr_inline_dec_bytes_gs() });
        let sr = xa_acr_cfg_split(insts_2, 0, 0, None, None, HashMap::new(), None, cold_map, dec_b, tpfx);
        let raw_blks = head(sr);
        let lbl_map = tail(sr);
        let raw_vec = xa_air_list_to_vec(raw_blks);
        let nb = raw_vec.len();
        if (nb <= 0) {
            panic!("{}", concat("acr-cfg: no machine blocks for ", fn_name));
        } else {
            let rr = xa_acr_cfg_resolve(raw_vec, 0, nb, lbl_map, jtbl_map, fn_name, apfx, dpfx, None, None, None);
            let icnt_v = nth(0, rr);
            let succs_v = nth(1, rr);
            let ext_v = nth(2, rr);
            let has_in = xa_acr_cfg_collect_indeg(raw_vec, succs_v, 0, nb, HashMap::new());
            let _jcov = xa_acr_cfg_check_jtbl_covered(raw_vec, 0, nb, has_in, fn_name, apfx, dpfx);
            let roots = xa_acr_cfg_collect_roots(raw_vec, 0, nb, addr_refs, apfx, dpfx, None);
            let _e = xa_acr_cfg_check_entry_tail(roots, HashMap::new(), succs_v, ext_v, fn_name);
            let mx = xa_acr_cfg_all_paths(0, nb, None, 0, icnt_v, succs_v, fn_name, "acr-cfg: poll-free cycle detected in ");
            if (mx > 100000) {
                panic!("{}", xa_cat4("acr-cfg: straight-line non-poll bound exceeded in ", fn_name, " max=", mx.to_string()));
            } else {
                cons(true, mx)
            }
        }
    }
}

/// Verify post-RA numeric IR from the peepholer, which has already normalized every opcode.
/// r15-p selects the sole accepted inline decrement encoding (nil = GS-mode ELF, truthy = tc-r15 Android obj).
/// An exact .data jump-table map, when supplied, still controls all indirect-switch edges.
pub fn xa_acr_verify_post_ra_cfg_norm(fn_name: Val, insts: Val, jtbl_map: Val, r15_p: Val) -> Val {
    xa_acr_verify_post_ra_cfg_norm_pfx(fn_name, insts, jtbl_map, r15_p, "")
}

/// Normalize symbolic and mixed-opcode fixtures before using the numeric verifier (defaults to GS mode).
pub fn xa_acr_verify_post_ra_cfg_opts(fn_name: Val, ir_list: Val, jtbl_map: Val) -> Val {
    xa_acr_verify_post_ra_cfg_norm(fn_name, xa_norm_insts(ir_list), jtbl_map, None)
}

/// Verify post-RA x86-64 machine CFG of one user function using fallback jump-table target discovery.
pub fn xa_acr_verify_post_ra_cfg(fn_name: Val, ir_list: Val) -> Val {
    xa_acr_verify_post_ra_cfg_opts(fn_name, ir_list, None)
}

