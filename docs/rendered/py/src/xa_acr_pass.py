# [Alien pure view (python) | 133 fns, 0 structs | 1 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Compare internal label prefixes without allocating slices for every audit or branch.
def xa_acr_p_starts_with_p(s, pfx):
    return (string_eq_at(s, 0, pfx) if stringp(s) else None)

# Index of the last "/" in nm at or before byte i, or -1 when nm has no module qualifier there.
# local
def xa_acr_p_last_slash(nm, i):
    if (i < 0):
        return -1
    elif al_num_eq(al_at(nm, i), 47):
        return i
    else:
        return xa_acr_p_last_slash(nm, al_wrap((i - 1)))

# Base name of a possibly module-qualified AIR function name: the part after its last "/"
# (`acr_net/__acr_rt_tcp_listen` -> `__acr_rt_tcp_listen`).
# local
def xa_acr_p_base_name(nm):
    i = xa_acr_p_last_slash(nm, al_wrap((al_len(nm) - 1)))
    if (i < 0):
        return nm
    else:
        return al_sub(nm, al_wrap((i + 1)), al_len(nm))

# Map a hook stub name to its (rt_acr_* routine, capability, exact arity) triple, or nil. Only a base name
# that is exactly `__acr_rt_<hook>` (optionally module-qualified) is a hook: `my__acr_rt_tcp_close` and the
# retired raw-i64 `__acr_rt_epoll_wait_fd` stay ordinary functions. The capability is the one the trusted stubs
# declare (lib/acr_supervisor.aln: !actors, lib/acr_net.aln: !io, or the list ("io" "fs-ro") for the file
# transfer hook, which opens paths) and the arity is the rt_acr_* routine's. Every routine here takes and
# returns tagged vals only.
# local
def xa_acr_p_hook_info(nm):
    if (not stringp(nm)):
        return None
    else:
        b = xa_acr_p_base_name(nm)
        if al_equal(b, "__acr_rt_link"):
            return ["rt_acr_link", "actors", 1]
        elif al_equal(b, "__acr_rt_unlink"):
            return ["rt_acr_unlink", "actors", 1]
        elif al_equal(b, "__acr_rt_pid_alive"):
            return ["rt_acr_pid_alive", "actors", 1]
        elif al_equal(b, "__acr_rt_trap_exit"):
            return ["rt_acr_trap_exit", "actors", 1]
        elif al_equal(b, "__acr_rt_exit_signal"):
            return ["rt_acr_exit_signal", "actors", 2]
        elif al_equal(b, "__acr_rt_demonitor"):
            return ["rt_acr_demonitor", "actors", 1]
        elif al_equal(b, "__acr_rt_make_ref"):
            return ["rt_acr_make_ref", "actors", 0]
        elif al_equal(b, "__acr_rt_monotonic_ns"):
            return ["rt_acr_monotonic_ns", "io", 1]
        elif al_equal(b, "__acr_rt_tcp_listen"):
            return ["rt_acr_tcp_listen", "io", 1]
        elif al_equal(b, "__acr_rt_tcp_listen_reuseport"):
            return ["rt_acr_tcp_listen_reuseport", "io", 1]
        elif al_equal(b, "__acr_rt_tcp_accept"):
            return ["rt_acr_tcp_accept", "io", 2]
        elif al_equal(b, "__acr_rt_tcp_connect"):
            return ["rt_acr_tcp_connect", "io", 3]
        elif al_equal(b, "__acr_rt_tcp_read"):
            return ["rt_acr_tcp_read", "io", 3]
        elif al_equal(b, "__acr_rt_tcp_write"):
            return ["rt_acr_tcp_write", "io", 3]
        elif al_equal(b, "__acr_rt_tcp_sendfile"):
            return ["rt_acr_tcp_sendfile", ["io", "fs-ro"], 3]
        elif al_equal(b, "__acr_rt_tcp_close"):
            return ["rt_acr_tcp_close", "io", 1]
        elif al_equal(b, "__acr_rt_tcp_peer_addr"):
            return ["rt_acr_tcp_peer_addr", "io", 1]
        elif al_equal(b, "__acr_rt_signal_arm"):
            return ["rt_acr_signal_arm", "io", 0]
        elif al_equal(b, "__acr_rt_signal_wait"):
            return ["rt_acr_signal_wait", "io", 1]
        elif al_equal(b, "__acr_rt_tcp_owner_cas"):
            return ["rt_acr_tcp_owner_cas", "io", 4]
        elif al_equal(b, "__acr_rt_tcp6_listen"):
            return ["rt_acr_tcp6_listen", "io", 1]
        elif al_equal(b, "__acr_rt_tcp6_listen_reuseport"):
            return ["rt_acr_tcp6_listen_reuseport", "io", 1]
        elif al_equal(b, "__acr_rt_tcp6_connect"):
            return ["rt_acr_tcp6_connect", "io", 3]
        elif al_equal(b, "__acr_rt_udp_bind"):
            return ["rt_acr_udp_bind", "io", 2]
        elif al_equal(b, "__acr_rt_udp_send_to"):
            return ["rt_acr_udp_send_to", "io", 5]
        elif al_equal(b, "__acr_rt_udp_recv_from"):
            return ["rt_acr_udp_recv_from", "io", 3]
        elif al_equal(b, "__acr_rt_udp_recv_batch"):
            return ["rt_acr_udp_recv_batch", "io", 4]
        elif al_equal(b, "__acr_rt_udp_send_batch"):
            return ["rt_acr_udp_send_batch", "io", 5]
        elif al_equal(b, "__acr_rt_udp_set_gro"):
            return ["rt_acr_udp_set_gro", "io", 2]
        elif al_equal(b, "__acr_rt_udp_send_gso"):
            return ["rt_acr_udp_send_gso", "io", 6]
        elif al_equal(b, "__acr_rt_udp_recv_gro"):
            return ["rt_acr_udp_recv_gro", "io", 3]
        elif al_equal(b, "__acr_rt_udp_close"):
            return ["rt_acr_udp_close", "io", 1]
        elif al_equal(b, "__acr_rt_recv_i64_vec"):
            return ["rt_acr_recv_i64_vec", "actors", 1]
        elif al_equal(b, "__acr_rt_recv_f64_vec"):
            return ["rt_acr_recv_f64_vec", "actors", 1]
        else:
            return None

# Map a direct call/tailcall target to the hook triple of a stub that xa-acr-p-fn-name-set approved, or nil
# for an ordinary function (user-fns maps ordinary functions to t and approved stubs to their triple).
# local
def xa_acr_p_rewrite_link_hook(nm, user_fns):
    if stringp(nm):
        v = xa_sb_get_val(nm, user_fns)
        if pairp(v):
            return v
        else:
            return None
    else:
        return None

# Return t iff AIR type ty (a string or symbol) is the tagged `val` representation.
# local
def xa_acr_p_val_type_p(ty):
    return (al_bool((not (ty is None))) and al_equal(str(ty), "val"))

# Return t iff every parameter entry in params is AIR type `val` (no raw i64/f64/ptr representation).
# local
def xa_acr_p_all_val_params_p(params):
    if (params is None):
        return True
    elif (not pairp(params)):
        return None
    elif al_truthy(xa_acr_p_val_type_p(xa_air_v_param_type(head(params)))):
        return xa_acr_p_all_val_params_p(tail(params))
    else:
        return None

# Return t iff every call-site operand in ops is a `val` SSA value or a nil/t/symbol/string immediate; raw
# i64/f64 immediates and imm-data words fail, since a hook's rt_acr_* routine reads tagged words only.
# local
def xa_acr_p_all_val_ops_p(ops, valtbl):
    if (ops is None):
        return True
    elif (not pairp(ops)):
        return None
    elif ((not al_eq(xa_air_v_op_tag(head(ops)), sym("imm-data"))) and
        al_truthy(xa_acr_p_val_type_p(xa_air_v_op_type(head(ops), valtbl)))):
        return xa_acr_p_all_val_ops_p(tail(ops), valtbl)
    else:
        return None

# Return t iff an instruction's destination list is empty or one `val`, the only shapes a val-returning
# rt_acr_* routine can fill.
# local
def xa_acr_p_val_dsts_p(dsts):
    return (
        True
        if (dsts is None)
        else (
            (xa_acr_p_val_type_p(xa_air_v_dst_type(head(dsts))) if (tail(dsts) is None) else None)
            if pairp(dsts)
            else None
        )
    )

# Return t iff a function return list rets is exactly one `val`.
# local
def xa_acr_p_val_rets_p(rets):
    return ((xa_acr_p_val_type_p(head(rets)) if (tail(rets) is None) else None) if pairp(rets) else None)

# Runtime capabilities required by hook triple hk under a module `--caps` allowlist: TCP/TCP6/UDP hooks
# perform socket I/O and require `net` in addition to the stub's declared `!io` / `!fs-ro` capabilities.
# local
def xa_acr_p_hook_mod_caps(hk):
    rt = nth(0, hk)
    sc = nth(1, hk)
    if al_equal(rt, "rt_acr_tcp_sendfile"):
        return ["io", "net", "fs-ro"]
    elif (al_truthy(xa_acr_p_starts_with_p(rt, "rt_acr_tcp")) or
        al_truthy(xa_acr_p_starts_with_p(rt, "rt_acr_udp"))):
        return ["io", "net"]
    elif pairp(sc):
        return sc
    else:
        return [sc]

# First capability in cs not permitted by `--caps` allowlist allowed, or nil when every capability holds.
# local
def xa_acr_p_first_missing_cap(cs, allowed):
    if (cs is None):
        return None
    elif (xa_cap_allowed_p(head(cs), allowed) is None):
        return head(cs)
    else:
        return xa_acr_p_first_missing_cap(tail(cs), allowed)

# Fail closed unless a direct call/tailcall of hook hk passes the module `--caps` allowlist, passes exactly
# hk's arity of `val` operands and (for a call) binds at most one `val` (for a tailcall dsts-ok-p says the
# caller returns one `val`), so the rt_acr_* routine never bypasses `--caps`, reads an unset argument register,
# or returns into the wrong register class.
# local
def xa_acr_p_check_hook_site(hk, tgt, ops, dsts_ok_p, valtbl, fn_name, opstr):
    if pairp(tail(tail(tail(hk)))):
        raise RuntimeError(("Capability error in " + fn_name + ": " + tgt + " requires capability " + nth(3, hk)))
    elif (not al_num_eq(xa_list_len(ops), nth(2, hk))):
        raise RuntimeError(("acr-pass: hook stub " + tgt + " called with " + str(xa_list_len(ops)) + " argument(s) in " + fn_name + " (" + opstr + "), expected " + str(nth(2, hk))))
    elif (not al_truthy(xa_acr_p_all_val_ops_p(ops, valtbl))):
        raise RuntimeError(("acr-pass: hook stub " + tgt + " called with a non-val argument in " + fn_name + " (" + opstr + ")"))
    elif (not al_truthy(dsts_ok_p)):
        raise RuntimeError(("acr-pass: hook stub " + tgt + " result is not a single val in " + fn_name + " (" + opstr + ")"))
    else:
        return True

# Fold the capability bits of hook capability names cs onto acc (tail-recursive).
# local
def xa_acr_p_hook_cap_mask_acc(cs, acc):
    if pairp(cs):
        return xa_acr_p_hook_cap_mask_acc(tail(cs), (acc | xa_air_cap_bit(head(cs))))
    else:
        return acc

# Capability bitmask of a hook capability field: one capability name, or a list of names that must all hold.
# local
def xa_acr_p_hook_cap_mask(c):
    if (c is None):
        return 0
    elif pairp(c):
        return xa_acr_p_hook_cap_mask_acc(c, 0)
    else:
        return xa_air_cap_bit(c)

# Append " !<name>" for every remaining hook capability name in cs onto acc (tail-recursive).
# local
def xa_acr_p_hook_cap_str_acc(cs, acc):
    if pairp(cs):
        return xa_acr_p_hook_cap_str_acc(tail(cs), xa_cat3(acc, " !", head(cs)))
    else:
        return acc

# Display form ("io" or "io !fs-ro") of a hook capability field for diagnostics.
# local
def xa_acr_p_hook_cap_str(c):
    if (c is None):
        return ""
    elif pairp(c):
        return xa_acr_p_hook_cap_str_acc(tail(c), head(c))
    else:
        return c

# Prefix the hook capability attribute ((cap <c>), or (caps <mask>) for a multi-capability hook) to a
# rewritten call.rt/tailcall.rt attribute list, so the final AIR verification still requires the caller to
# hold every capability the replaced stub call needed.
# local
def xa_acr_p_hook_attrs(attrs, hk):
    if pairp(nth(1, hk)):
        return cons(["caps", xa_acr_p_hook_cap_mask(nth(1, hk))], attrs)
    else:
        return cons(["cap", nth(1, hk)], attrs)

# Strip the internal __xa_b_ builtin-alias prefix when present.
# local
def xa_acr_p_strip_b_pfx(nm):
    if (stringp(nm) and (al_len(nm) >= 7) and al_equal(al_sub(nm, 0, 7), "__xa_b_")):
        return al_sub(nm, 7, al_len(nm))
    else:
        return nm

# Return t iff rt-name is a stock runtime routine forbidden under the ACR green-actor runtime.
# local
def xa_acr_p_forbidden_rt_p(nm):
    return (
        al_equal(nm, "rt_b_xa_jit_call") or
        (
            al_equal(nm, "rt_b_xa_jit_sandbox") or
            (
                al_equal(nm, "rt_b_xa_jit_sandbox_stats") or
                (al_equal(nm, "rt_b_xa_jit_sandbox_isolated") or al_equal(nm, "rt_b_mmap_file"))
            )
        )
    )

# Return t iff lbl is a stock builtin-closure label forbidden under the ACR runtime.
# local
def xa_acr_p_forbidden_clo_p(lbl):
    return (
        al_equal(lbl, "rt_clo_xa_jit_call") or
        (
            al_equal(lbl, "rt_clo_xa_jit_sandbox") or
            (
                al_equal(lbl, "rt_clo_xa_jit_sandbox_stats") or
                (al_equal(lbl, "rt_clo_xa_jit_sandbox_isolated") or al_equal(lbl, "rt_clo_mmap_file"))
            )
        )
    )

# Return t iff bare builtin name nm (after stripping __xa_b_) is forbidden under ACR.
# local
def xa_acr_p_forbidden_bare_p(nm):
    return (
        al_equal(nm, "xa-jit-call") or
        (
            al_equal(nm, "xa-jit-sandbox") or
            (
                al_equal(nm, "xa-jit-sandbox-stats") or
                (al_equal(nm, "xa-jit-sandbox-isolated") or al_equal(nm, "mmap-file"))
            )
        )
    )

# Return t iff symbol/label nm is a forbidden rt_b_* or rt_clo_* runtime label.
# local
def xa_acr_p_forbidden_sym_p(nm):
    return (
        al_or(xa_acr_p_forbidden_rt_p(nm), lambda: xa_acr_p_forbidden_clo_p(nm))
        if al_truthy(xa_acr_p_starts_with_p(nm, "rt_"))
        else None
    )

# Map a stock actor, dirty-I/O or clock (vDSO) call.rt/tailcall.rt target to its rt_acr_* replacement, or nil.
# local
def xa_acr_p_rewrite_actor_rt(nm):
    if al_equal(nm, "rt_b_self"):
        return "rt_acr_self"
    elif al_equal(nm, "rt_b_spawn"):
        return "rt_acr_spawn"
    elif al_equal(nm, "rt_b_send"):
        return "rt_acr_send"
    elif al_equal(nm, "rt_b_recv"):
        return "rt_acr_recv"
    elif al_equal(nm, "rt_b_recv_timeout"):
        return "rt_acr_recv_timeout"
    elif al_equal(nm, "rt_b_recv_deadline"):
        return "rt_acr_recv_deadline"
    elif al_equal(nm, "rt_b_recv_mbox_raw"):
        return "rt_acr_recv_mbox_raw"
    elif al_equal(nm, "rt_b_monitor"):
        return "rt_acr_monitor"
    elif al_equal(nm, "rt_b_read_file"):
        return "rt_acr_io_read_file"
    elif al_equal(nm, "rt_b_write_file"):
        return "rt_acr_io_write_file"
    elif al_equal(nm, "rt_b_append_file"):
        return "rt_acr_io_append_file"
    elif al_equal(nm, "rt_b_bytes_write_file"):
        return "rt_acr_io_bytes_write_file"
    elif al_equal(nm, "rt_b_fd_flock"):
        return "rt_acr_io_fd_flock"
    elif al_equal(nm, "rt_b_fd_fdatasync"):
        return "rt_acr_io_fd_fdatasync"
    elif al_equal(nm, "rt_b_fd_fsync_dir"):
        return "rt_acr_io_fd_fsync_dir"
    elif al_equal(nm, "rt_b_sys_stat"):
        return "rt_acr_io_sys_stat"
    elif al_equal(nm, "rt_b_sys_mkdir"):
        return "rt_acr_io_sys_mkdir"
    elif al_equal(nm, "rt_b_sys_rename"):
        return "rt_acr_io_sys_rename"
    elif al_equal(nm, "rt_b_sys_unlink"):
        return "rt_acr_io_sys_unlink"
    elif al_equal(nm, "rt_b_read_line"):
        return "rt_acr_io_read_line"
    elif al_equal(nm, "rt_b_sys_exec"):
        return "rt_acr_io_sys_exec"
    elif al_equal(nm, "rt_b_proc_spawn"):
        return "rt_acr_io_proc_spawn"
    elif al_equal(nm, "rt_b_proc_write"):
        return "rt_acr_io_proc_write"
    elif al_equal(nm, "rt_b_proc_read_line"):
        return "rt_acr_io_proc_read_line"
    elif al_equal(nm, "rt_b_proc_wait"):
        return "rt_acr_io_proc_wait"
    elif al_equal(nm, "rt_b_sys_lstat"):
        return "rt_acr_io_sys_lstat"
    elif al_equal(nm, "rt_b_sys_readlink"):
        return "rt_acr_io_sys_readlink"
    elif al_equal(nm, "rt_b_sys_getcwd"):
        return "rt_acr_io_sys_getcwd"
    elif al_equal(nm, "rt_b_sys_readdir"):
        return "rt_acr_io_sys_readdir"
    elif al_equal(nm, "rt_b_unix_listen"):
        return "rt_acr_unix_listen"
    elif al_equal(nm, "rt_b_unix_connect"):
        return "rt_acr_unix_connect"
    elif al_equal(nm, "rt_b_unix_accept"):
        return "rt_acr_unix_accept"
    elif al_equal(nm, "rt_b_unix_read_line"):
        return "rt_acr_unix_read_line"
    elif al_equal(nm, "rt_b_unix_read_line_bounded"):
        return "rt_acr_unix_read_line_bounded"
    elif al_equal(nm, "rt_b_unix_write"):
        return "rt_acr_unix_write"
    elif al_equal(nm, "rt_b_unix_write_bounded"):
        return "rt_acr_unix_write_bounded"
    elif al_equal(nm, "rt_b_unix_close"):
        return "rt_acr_unix_close"
    elif al_equal(nm, "rt_b_future"):
        return "rt_acr_future"
    elif al_equal(nm, "rt_b_force"):
        return "rt_acr_force"
    elif al_equal(nm, "rt_b_pmap"):
        return "rt_acr_pmap"
    elif al_equal(nm, "rt_b_pmap_vec"):
        return "rt_acr_pmap_vec"
    elif al_equal(nm, "rt_b_pfold"):
        return "rt_acr_pfold"
    elif al_equal(nm, "rt_b_par_run"):
        return "rt_acr_par_run"
    elif al_equal(nm, "rt_b_node_listen"):
        return "rt_acr_node_listen"
    elif al_equal(nm, "rt_b_node_connect"):
        return "rt_acr_node_connect"
    elif al_equal(nm, "rt_b_shm_ring_call"):
        return "rt_acr_io_shm_ring_call"
    elif al_equal(nm, "rt_b_sys_time_ns"):
        return "rt_acr_sys_time_ns"
    elif al_equal(nm, "rt_b_sys_wall_seconds"):
        return "rt_acr_sys_wall_seconds"
    else:
        return None

# Map a stock actor or dirty-I/O h.clo.new target (bare, __xa_b_*, rt_b_*, or rt_clo_*) to __acr_b_*, or nil.
# local
def xa_acr_p_rewrite_actor_clo(nm):
    s = xa_acr_p_strip_b_pfx(nm)
    if (al_equal(s, "self") or al_equal(s, "rt_b_self") or al_equal(s, "rt_clo_self")):
        return "__acr_b_self"
    elif (al_equal(s, "spawn") or al_equal(s, "rt_b_spawn") or al_equal(s, "rt_clo_spawn")):
        return "__acr_b_spawn"
    elif (al_equal(s, "send") or al_equal(s, "rt_b_send") or al_equal(s, "rt_clo_send")):
        return "__acr_b_send"
    elif (al_equal(s, "recv") or al_equal(s, "rt_b_recv") or al_equal(s, "rt_clo_recv")):
        return "__acr_b_recv"
    elif (al_equal(s, "recv-timeout") or
        al_equal(s, "recv_timeout") or
        al_equal(s, "rt_b_recv_timeout") or
        al_equal(s, "rt_clo_recv_timeout")):
        return "__acr_b_recv_timeout"
    elif (al_equal(s, "__xa_recv_mbox_raw") or
        al_equal(s, "recv-mbox-raw") or
        al_equal(s, "recv_mbox_raw") or
        al_equal(s, "rt_b_recv_mbox_raw") or
        al_equal(s, "rt_clo_recv_mbox_raw")):
        return "__acr_b_recv_mbox_raw"
    elif (al_equal(s, "monitor") or al_equal(s, "rt_b_monitor") or al_equal(s, "rt_clo_monitor")):
        return "__acr_b_monitor"
    elif (al_equal(s, "read-file") or
        al_equal(s, "read_file") or
        al_equal(s, "rt_b_read_file") or
        al_equal(s, "rt_clo_read_file")):
        return "__acr_b_read_file"
    elif (al_equal(s, "write-file") or
        al_equal(s, "write_file") or
        al_equal(s, "rt_b_write_file") or
        al_equal(s, "rt_clo_write_file")):
        return "__acr_b_write_file"
    elif (al_equal(s, "append-file") or
        al_equal(s, "append_file") or
        al_equal(s, "rt_b_append_file") or
        al_equal(s, "rt_clo_append_file")):
        return "__acr_b_append_file"
    elif (al_equal(s, "bytes-write-file") or
        al_equal(s, "bytes_write_file") or
        al_equal(s, "rt_b_bytes_write_file") or
        al_equal(s, "rt_clo_bytes_write_file")):
        return "__acr_b_bytes_write_file"
    elif (al_equal(s, "fd-flock") or
        al_equal(s, "fd_flock") or
        al_equal(s, "rt_b_fd_flock") or
        al_equal(s, "rt_clo_fd_flock")):
        return "__acr_b_fd_flock"
    elif (al_equal(s, "fd-fdatasync") or
        al_equal(s, "fd_fdatasync") or
        al_equal(s, "rt_b_fd_fdatasync") or
        al_equal(s, "rt_clo_fd_fdatasync")):
        return "__acr_b_fd_fdatasync"
    elif (al_equal(s, "fd-fsync-dir") or
        al_equal(s, "fd_fsync_dir") or
        al_equal(s, "rt_b_fd_fsync_dir") or
        al_equal(s, "rt_clo_fd_fsync_dir")):
        return "__acr_b_fd_fsync_dir"
    elif (al_equal(s, "sys-stat") or
        al_equal(s, "sys_stat") or
        al_equal(s, "rt_b_sys_stat") or
        al_equal(s, "rt_clo_sys_stat")):
        return "__acr_b_sys_stat"
    elif (al_equal(s, "sys-mkdir") or
        al_equal(s, "sys_mkdir") or
        al_equal(s, "rt_b_sys_mkdir") or
        al_equal(s, "rt_clo_sys_mkdir")):
        return "__acr_b_sys_mkdir"
    elif (al_equal(s, "sys-rename") or
        al_equal(s, "sys_rename") or
        al_equal(s, "rt_b_sys_rename") or
        al_equal(s, "rt_clo_sys_rename")):
        return "__acr_b_sys_rename"
    elif (al_equal(s, "sys-unlink") or
        al_equal(s, "sys_unlink") or
        al_equal(s, "rt_b_sys_unlink") or
        al_equal(s, "rt_clo_sys_unlink")):
        return "__acr_b_sys_unlink"
    elif (al_equal(s, "read-line") or
        al_equal(s, "read_line") or
        al_equal(s, "rt_b_read_line") or
        al_equal(s, "rt_clo_read_line")):
        return "__acr_b_read_line"
    elif (al_equal(s, "sys-exec") or
        al_equal(s, "sys_exec") or
        al_equal(s, "rt_b_sys_exec") or
        al_equal(s, "rt_clo_sys_exec")):
        return "__acr_b_sys_exec"
    elif (al_equal(s, "proc-spawn") or
        al_equal(s, "proc_spawn") or
        al_equal(s, "rt_b_proc_spawn") or
        al_equal(s, "rt_clo_proc_spawn")):
        return "__acr_b_proc_spawn"
    elif (al_equal(s, "proc-write") or
        al_equal(s, "proc_write") or
        al_equal(s, "rt_b_proc_write") or
        al_equal(s, "rt_clo_proc_write")):
        return "__acr_b_proc_write"
    elif (al_equal(s, "proc-read-line") or
        al_equal(s, "proc_read_line") or
        al_equal(s, "rt_b_proc_read_line") or
        al_equal(s, "rt_clo_proc_read_line")):
        return "__acr_b_proc_read_line"
    elif (al_equal(s, "proc-wait") or
        al_equal(s, "proc_wait") or
        al_equal(s, "rt_b_proc_wait") or
        al_equal(s, "rt_clo_proc_wait")):
        return "__acr_b_proc_wait"
    elif (al_equal(s, "sys-lstat") or
        al_equal(s, "sys_lstat") or
        al_equal(s, "rt_b_sys_lstat") or
        al_equal(s, "rt_clo_sys_lstat")):
        return "__acr_b_sys_lstat"
    elif (al_equal(s, "sys-readlink") or
        al_equal(s, "sys_readlink") or
        al_equal(s, "rt_b_sys_readlink") or
        al_equal(s, "rt_clo_sys_readlink")):
        return "__acr_b_sys_readlink"
    elif (al_equal(s, "sys-getcwd") or
        al_equal(s, "sys_getcwd") or
        al_equal(s, "rt_b_sys_getcwd") or
        al_equal(s, "rt_clo_sys_getcwd")):
        return "__acr_b_sys_getcwd"
    elif (al_equal(s, "sys-readdir") or
        al_equal(s, "sys_readdir") or
        al_equal(s, "rt_b_sys_readdir") or
        al_equal(s, "rt_clo_sys_readdir")):
        return "__acr_b_sys_readdir"
    elif (al_equal(s, "unix-listen") or
        al_equal(s, "unix_listen") or
        al_equal(s, "rt_b_unix_listen") or
        al_equal(s, "rt_clo_unix_listen")):
        return "__acr_b_unix_listen"
    elif (al_equal(s, "unix-connect") or
        al_equal(s, "unix_connect") or
        al_equal(s, "rt_b_unix_connect") or
        al_equal(s, "rt_clo_unix_connect")):
        return "__acr_b_unix_connect"
    elif (al_equal(s, "unix-accept") or
        al_equal(s, "unix_accept") or
        al_equal(s, "rt_b_unix_accept") or
        al_equal(s, "rt_clo_unix_accept")):
        return "__acr_b_unix_accept"
    elif (al_equal(s, "unix-read-line") or
        al_equal(s, "unix_read_line") or
        al_equal(s, "rt_b_unix_read_line") or
        al_equal(s, "rt_clo_unix_read_line")):
        return "__acr_b_unix_read_line"
    elif (al_equal(s, "unix-read-line-bounded") or
        al_equal(s, "unix_read_line_bounded") or
        al_equal(s, "rt_b_unix_read_line_bounded") or
        al_equal(s, "rt_clo_unix_read_line_bounded")):
        return "__acr_b_unix_read_line_bounded"
    elif (al_equal(s, "unix-write") or
        al_equal(s, "unix_write") or
        al_equal(s, "rt_b_unix_write") or
        al_equal(s, "rt_clo_unix_write")):
        return "__acr_b_unix_write"
    elif (al_equal(s, "unix-write-bounded") or
        al_equal(s, "unix_write_bounded") or
        al_equal(s, "rt_b_unix_write_bounded") or
        al_equal(s, "rt_clo_unix_write_bounded")):
        return "__acr_b_unix_write_bounded"
    elif (al_equal(s, "unix-close") or
        al_equal(s, "unix_close") or
        al_equal(s, "rt_b_unix_close") or
        al_equal(s, "rt_clo_unix_close")):
        return "__acr_b_unix_close"
    elif (al_equal(s, "future") or
        al_equal(s, "__xa_future") or
        al_equal(s, "rt_b_future") or
        al_equal(s, "rt_clo_future")):
        return "__acr_b_future"
    elif (al_equal(s, "force") or al_equal(s, "rt_b_force") or al_equal(s, "rt_clo_force")):
        return "__acr_b_force"
    elif (al_equal(s, "pmap") or al_equal(s, "rt_b_pmap") or al_equal(s, "rt_clo_pmap")):
        return "__acr_b_pmap"
    elif (al_equal(s, "pmap-vec") or
        al_equal(s, "pmap_vec") or
        al_equal(s, "rt_b_pmap_vec") or
        al_equal(s, "rt_clo_pmap_vec")):
        return "__acr_b_pmap_vec"
    elif (al_equal(s, "pfold") or al_equal(s, "rt_b_pfold") or al_equal(s, "rt_clo_pfold")):
        return "__acr_b_pfold"
    elif (al_equal(s, "par-run") or
        al_equal(s, "par_run") or
        al_equal(s, "__xa_par_run") or
        al_equal(s, "rt_b_par_run") or
        al_equal(s, "rt_clo_par_run")):
        return "__acr_b_par_run"
    elif (al_equal(s, "node-listen") or
        al_equal(s, "node_listen") or
        al_equal(s, "rt_b_node_listen") or
        al_equal(s, "rt_clo_node_listen")):
        return "__acr_b_node_listen"
    elif (al_equal(s, "node-connect") or
        al_equal(s, "node_connect") or
        al_equal(s, "rt_b_node_connect") or
        al_equal(s, "rt_clo_node_connect")):
        return "__acr_b_node_connect"
    elif (al_equal(s, "shm-ring-call") or
        al_equal(s, "shm_ring_call") or
        al_equal(s, "rt_b_shm_ring_call") or
        al_equal(s, "rt_clo_shm_ring_call")):
        return "__acr_b_shm_ring_call"
    else:
        return None

# Return t iff lbl is a stock actor or dirty-I/O rt_clo_* label replaced by rt_acr_clo_*.
def xa_acr_p_actor_stock_clo_p(lbl):
    return (
        al_equal(lbl, "rt_clo_self") or
        (
            al_equal(lbl, "rt_clo_spawn") or
            (
                al_equal(lbl, "rt_clo_send") or
                (
                    al_equal(lbl, "rt_clo_recv") or
                    (
                        al_equal(lbl, "rt_clo_recv_timeout") or
                        (
                            al_equal(lbl, "rt_clo_recv_mbox_raw") or
                            (
                                al_equal(lbl, "rt_clo_monitor") or
                                (
                                    al_equal(lbl, "rt_clo_read_file") or
                                    (
                                        al_equal(lbl, "rt_clo_write_file") or
                                        (
                                            al_equal(lbl, "rt_clo_append_file") or
                                            (
                                                al_equal(lbl, "rt_clo_bytes_write_file") or
                                                (
                                                    al_equal(lbl, "rt_clo_sys_stat") or
                                                    (
                                                        al_equal(lbl, "rt_clo_sys_mkdir") or
                                                        (
                                                            al_equal(lbl, "rt_clo_sys_rename") or
                                                            (
                                                                al_equal(lbl, "rt_clo_sys_unlink") or
                                                                (
                                                                    al_equal(lbl, "rt_clo_read_line") or
                                                                    (
                                                                        al_equal(lbl, "rt_clo_sys_exec") or
                                                                        (
                                                                            al_equal(lbl, "rt_clo_proc_spawn") or
                                                                            (
                                                                                al_equal(lbl, "rt_clo_proc_write") or
                                                                                (
                                                                                    al_equal(lbl, "rt_clo_proc_read_line") or
                                                                                    (
                                                                                        al_equal(lbl, "rt_clo_proc_wait") or
                                                                                        (
                                                                                            al_equal(lbl, "rt_clo_sys_lstat") or
                                                                                            (
                                                                                                al_equal(lbl, "rt_clo_sys_readlink") or
                                                                                                (
                                                                                                    al_equal(lbl, "rt_clo_sys_getcwd") or
                                                                                                    (
                                                                                                        al_equal(lbl, "rt_clo_sys_readdir") or
                                                                                                        (
                                                                                                            al_equal(lbl, "rt_clo_unix_listen") or
                                                                                                            (
                                                                                                                al_equal(lbl, "rt_clo_unix_connect") or
                                                                                                                (
                                                                                                                    al_equal(lbl, "rt_clo_unix_accept") or
                                                                                                                    (
                                                                                                                        al_equal(lbl, "rt_clo_unix_read_line") or
                                                                                                                        (
                                                                                                                            al_equal(lbl, "rt_clo_unix_read_line_bounded") or
                                                                                                                            (
                                                                                                                                al_equal(lbl, "rt_clo_unix_write") or
                                                                                                                                (
                                                                                                                                    al_equal(lbl, "rt_clo_unix_write_bounded") or
                                                                                                                                    (
                                                                                                                                        al_equal(lbl, "rt_clo_unix_close") or
                                                                                                                                        (
                                                                                                                                            al_equal(lbl, "rt_clo_future") or
                                                                                                                                            (
                                                                                                                                                al_equal(lbl, "rt_clo_force") or
                                                                                                                                                (
                                                                                                                                                    al_equal(lbl, "rt_clo_pmap") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(lbl, "rt_clo_pmap_vec") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(lbl, "rt_clo_pfold") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(lbl, "rt_clo_par_run") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(lbl, "rt_clo_node_listen") or
                                                                                                                                                                    (al_equal(lbl, "rt_clo_node_connect") or al_equal(lbl, "rt_clo_shm_ring_call"))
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

# Test whether an h.clo.new target name resolves to a forbidden builtin (respecting user shadowing).
# local
def xa_acr_p_forbidden_hclo_p(nm, user_fns):
    if (not stringp(nm)):
        return None
    else:
        prefixed_p = xa_acr_p_starts_with_p(nm, "__xa_b_")
        shadowed_p = (xa_sb_has_p(nm, user_fns) if (not al_truthy(prefixed_p)) else None)
        if al_truthy(xa_acr_p_forbidden_sym_p(nm)):
            return True
        elif al_truthy(shadowed_p):
            return None
        else:
            subnm = xa_acr_p_strip_b_pfx(nm)
            bi = xa_builtin_info(subnm)
            return al_or(
                xa_acr_p_forbidden_bare_p(subnm),
                lambda: (
                    al_or(xa_acr_p_forbidden_rt_p(nth(1, bi)), lambda: xa_acr_p_forbidden_clo_p(nth(2, bi)))
                    if (not (bi is None))
                    else None
                )
            )

# Push all elements of vector v onto an explicit iterative scan stack.
# local
def xa_acr_p_push_vec(v, i, n, stk):
    if (i >= n):
        return stk
    else:
        return xa_acr_p_push_vec(v, al_wrap((i + 1)), n, cons(al_at(v, i), stk))

# Iteratively audit arbitrary S-expression data/quotes for forbidden rt_b_* or rt_clo_* symbols.
# local
def xa_acr_p_audit_sexp_stk(stk, where):
    if (stk is None):
        return True
    else:
        x = head(stk)
        rest = tail(stk)
        if stringp(x):
            if al_truthy(xa_acr_p_forbidden_sym_p(x)):
                raise RuntimeError(xa_cat4("acr-pass: unsupported runtime reference in ", where, ": ", x))
            else:
                return xa_acr_p_audit_sexp_stk(rest, where)
        elif symbolp(x):
            s = str(x)
            if al_truthy(xa_acr_p_forbidden_sym_p(s)):
                raise RuntimeError(xa_cat4("acr-pass: unsupported runtime reference in ", where, ": ", s))
            else:
                return xa_acr_p_audit_sexp_stk(rest, where)
        elif pairp(x):
            return xa_acr_p_audit_sexp_stk(cons(head(x), cons(tail(x), rest)), where)
        elif vecp(x):
            return xa_acr_p_audit_sexp_stk(xa_acr_p_push_vec(x, 0, al_len(x), rest), where)
        else:
            return xa_acr_p_audit_sexp_stk(rest, where)

# Audit bclo-refs0 for forbidden closures and drop the 7 stock actor rt_clo_* entries.
# local
def xa_acr_p_filter_bclo_refs(refs, acc):
    if (refs is None):
        return reverse(acc)
    else:
        r = head(refs)
        if al_truthy(xa_acr_p_forbidden_sym_p(r)):
            raise RuntimeError(("acr-pass: unsupported builtin closure reference: " + r))
        elif al_truthy(xa_acr_p_actor_stock_clo_p(r)):
            return xa_acr_p_filter_bclo_refs(tail(refs), acc)
        else:
            return xa_acr_p_filter_bclo_refs(tail(refs), cons(r, acc))

# Return t iff AIR function fn declares capability cap, or every capability of a cap list (its caps mask,
# which lowering takes from the source effect tags of every non-entry function, holds those bits).
# local
def xa_acr_p_fn_declares_cap_p(fn, cap):
    c = xa_air_fn_caps(fn)
    b = xa_acr_p_hook_cap_mask(cap)
    return ((xa_air_cap_allowed_p(b, c) if (b > 0) else None) if numberp(c) else None)

# Return t iff a function attribute list attrs carries var-results (the function returns a variable number of values).
# local
def xa_acr_p_var_results_p(attrs):
    if (attrs is None):
        return None
    elif (not pairp(attrs)):
        return None
    elif al_equal(str(head(attrs)), "var-results"):
        return True
    else:
        return xa_acr_p_var_results_p(tail(attrs))

# Fail closed unless hook stub fn (hook triple hk) declares hk's capability, takes exactly hk's arity of
# `val` parameters and returns one `val`. The stock effect checker then has required that capability of
# every direct caller, and a wrong-arity or unboxed f64 stub can no longer hand the rt_acr_* routine an
# unset or wrong-class argument register (or read its result from the wrong register class).
# local
def xa_acr_p_check_hook_stub(fn, hk):
    nm = xa_air_fn_name(fn)
    params = xa_air_fn_params(fn)
    if (not al_truthy(xa_acr_p_fn_declares_cap_p(fn, nth(1, hk)))):
        raise RuntimeError(xa_cat4("acr-pass: hook stub ", nm, " must declare !", xa_acr_p_hook_cap_str(nth(1, hk))))
    elif (not al_num_eq(xa_list_len(params), nth(2, hk))):
        raise RuntimeError(("acr-pass: hook stub " + nm + " takes " + str(xa_list_len(params)) + " parameter(s), expected " + str(nth(2, hk))))
    elif (not al_truthy(xa_acr_p_all_val_params_p(params))):
        raise RuntimeError(xa_cat3(
    "acr-pass: hook stub ",
    nm,
    " must take only val parameters (no raw i64/f64 representation)"
))
    elif ((not al_truthy(xa_acr_p_val_rets_p(xa_air_fn_rets(fn)))) or
        al_truthy(xa_acr_p_var_results_p(xa_air_fn_attrs(fn)))):
        raise RuntimeError(xa_cat3("acr-pass: hook stub ", nm, " must return a single val (no raw i64/f64 representation)"))
    else:
        return True

# Build a membership map of all user-defined AIR-L function names in lmod. A function whose base name is a
# supervision/TCP/UDP hook stub maps to its (rt_acr_* routine, capability, arity[, denied-cap]) tuple once
# xa-acr-p-check-hook-stub approves it (a malformed stub fails closed); every other function maps to t.
# local
def xa_acr_p_fn_name_set(fns, mod_caps, acc):
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        hk = xa_acr_p_hook_info(nm)
        if (hk is None):
            return xa_acr_p_fn_name_set(tail(fns), mod_caps, xa_sb_put(nm, True, acc))
        else:
            _ok = xa_acr_p_check_hook_stub(fn, hk)
            miss = (
                None
                if (mod_caps is None)
                else xa_acr_p_first_missing_cap(xa_acr_p_hook_mod_caps(hk), tail(mod_caps))
            )
            entry = (hk if (miss is None) else [nth(0, hk), nth(1, hk), nth(2, hk), miss])
            return xa_acr_p_fn_name_set(tail(fns), mod_caps, xa_sb_put(nm, entry, acc))

# Audit every operand in an instruction or terminator for forbidden rt_b_* / rt_clo_* imm-sym refs.
# local
def xa_acr_p_audit_ops_stk(stk, fn_name, opstr):
    if (stk is None):
        return True
    else:
        a = head(stk)
        rest = tail(stk)
        tag = xa_air_v_op_tag(a)
        if al_eq(tag, sym("imm-sym")):
            s = str(xa_air_v_op_arg1(a))
            if al_truthy(xa_acr_p_forbidden_sym_p(s)):
                raise RuntimeError(xa_cat3("acr-pass: unsupported runtime symbol in ", fn_name, xa_cat4(" (", opstr, "): ", s)))
            else:
                return xa_acr_p_audit_ops_stk(rest, fn_name, opstr)
        elif al_eq(tag, sym("blk-ref")):
            return xa_acr_p_audit_ops_stk(xa_append_fast(xa_air_v_op_arg2(a), rest), fn_name, opstr)
        elif al_eq(tag, sym("sw-arm")):
            bref = xa_air_v_op_arg2(a)
            return xa_acr_p_audit_ops_stk((cons(bref, rest) if pairp(bref) else rest), fn_name, opstr)
        else:
            return xa_acr_p_audit_ops_stk(rest, fn_name, opstr)

# True when a call.rt attribute list carries the lowering's (send-move "i64-vec"|"f64-vec") mark, i.e. its
# message is a uniquely owned (`!i64-vec` / `!f64-vec`) packed vector the sender can no longer reach.
# local
def xa_acr_p_send_move_attr_p(attrs):
    if (not pairp(attrs)):
        return None
    elif (pairp(head(attrs)) and
        al_equal(str(head(head(attrs))), "send-move") and
        pairp(tail(head(attrs))) and
        (al_equal(nth(1, head(attrs)), "i64-vec") or al_equal(nth(1, head(attrs)), "f64-vec"))):
        return True
    else:
        return xa_acr_p_send_move_attr_p(tail(attrs))

# Audit and rewrite one AIR-L instruction of a function whose SSA value table is valtbl; returns
# (cons new-inst delta-rewrites).
# local
def xa_acr_p_rw_inst(ins, fn_name, user_fns, valtbl):
    op = xa_air_inst_op(ins)
    opstr = str(op)
    args = xa_air_inst_args(ins)
    if al_equal(opstr, "call.rt"):
        tgt = xa_air_v_callee_name(args)
        if al_truthy(xa_acr_p_forbidden_sym_p(tgt)):
            raise RuntimeError(xa_cat4("acr-pass: unsupported runtime call in ", fn_name, ": ", tgt))
        else:
            rw = (
                "rt_acr_send_move"
                if (al_equal(tgt, "rt_b_send") and al_truthy(xa_acr_p_send_move_attr_p(xa_air_inst_attrs(ins))))
                else xa_acr_p_rewrite_actor_rt(tgt)
            )
            xa_acr_p_audit_ops_stk((tail(args) if pairp(args) else None), fn_name, opstr)
            if (rw is None):
                return cons(ins, 0)
            else:
                return cons(
                    xa_air_mk_inst(
                        xa_air_inst_dsts(ins),
                        op,
                        cons([sym("imm-sym"), rw], tail(args)),
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        xa_air_inst_attrs(ins)
                    ),
                    1
                )
    elif (al_equal(opstr, "call") or al_equal(opstr, "call.u")):
        tgt = xa_air_v_callee_name(args)
        xa_acr_p_audit_ops_stk((tail(args) if pairp(args) else None), fn_name, opstr)
        hk = xa_acr_p_rewrite_link_hook(tgt, user_fns)
        if (hk is None):
            return cons(ins, 0)
        else:
            _ok = xa_acr_p_check_hook_site(hk, tgt, (tail(args) if pairp(args) else None), xa_acr_p_val_dsts_p(xa_air_inst_dsts(ins)), valtbl, fn_name, opstr)
            return cons(
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "call.rt",
                    cons([sym("imm-sym"), nth(0, hk)], tail(args)),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_acr_p_hook_attrs(xa_air_inst_attrs(ins), hk)
                ),
                1
            )
    elif al_equal(opstr, "h.clo.new"):
        tgt = xa_air_v_callee_name(args)
        if al_truthy(xa_acr_p_forbidden_hclo_p(tgt, user_fns)):
            raise RuntimeError(xa_cat4("acr-pass: unsupported closure target in ", fn_name, ": ", tgt))
        elif (not (xa_acr_p_rewrite_link_hook(tgt, user_fns) is None)):
            raise RuntimeError(xa_cat4("acr-pass: hook stub used as a first-class value in ", fn_name, ": ", tgt))
        else:
            prefixed_p = xa_acr_p_starts_with_p(tgt, "__xa_b_")
            shadowed_p = (xa_sb_has_p(tgt, user_fns) if (not al_truthy(prefixed_p)) else None)
            rw = (None if al_truthy(shadowed_p) else xa_acr_p_rewrite_actor_clo(tgt))
            xa_acr_p_audit_ops_stk((tail(args) if pairp(args) else None), fn_name, opstr)
            if (rw is None):
                return cons(ins, 0)
            else:
                return cons(
                    xa_air_mk_inst(
                        xa_air_inst_dsts(ins),
                        op,
                        cons([sym("imm-sym"), rw], tail(args)),
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        xa_air_inst_attrs(ins)
                    ),
                    1
                )
    elif (al_equal(opstr, "l.sym.addr") or al_equal(opstr, "l.sym-addr")):
        tgt = (str(xa_air_v_op_arg1(head(args))) if pairp(args) else "")
        if al_truthy(xa_acr_p_forbidden_sym_p(tgt)):
            raise RuntimeError(xa_cat4("acr-pass: unsupported l.sym.addr target in ", fn_name, ": ", tgt))
        elif (not (xa_acr_p_rewrite_link_hook(tgt, user_fns) is None)):
            raise RuntimeError(xa_cat4("acr-pass: hook stub used as a first-class value in ", fn_name, ": ", tgt))
        else:
            xa_acr_p_audit_ops_stk(args, fn_name, opstr)
            return cons(ins, 0)
    else:
        xa_acr_p_audit_ops_stk(args, fn_name, opstr)
        return cons(ins, 0)

# Audit and rewrite one AIR-L terminator of a function with SSA value table valtbl and return list rets;
# returns (cons new-term delta-rewrites).
# local
def xa_acr_p_rw_term(term, fn_name, user_fns, valtbl, rets):
    if (term is None):
        return cons(None, 0)
    else:
        op = xa_air_term_op(term)
        opstr = str(op)
        args = xa_air_term_args(term)
        if al_equal(opstr, "tailcall.rt"):
            tgt = xa_air_v_callee_name(args)
            if al_truthy(xa_acr_p_forbidden_sym_p(tgt)):
                raise RuntimeError(xa_cat4("acr-pass: unsupported runtime tailcall in ", fn_name, ": ", tgt))
            else:
                rw = xa_acr_p_rewrite_actor_rt(tgt)
                xa_acr_p_audit_ops_stk((tail(args) if pairp(args) else None), fn_name, opstr)
                if (rw is None):
                    return cons(term, 0)
                else:
                    return cons(
                        xa_air_mk_term(
                            op,
                            cons([sym("imm-sym"), rw], tail(args)),
                            xa_air_term_src(term),
                            xa_air_term_attrs(term)
                        ),
                        1
                    )
        elif (al_equal(opstr, "tailcall") or al_equal(opstr, "tailcall.u")):
            tgt = xa_air_v_callee_name(args)
            xa_acr_p_audit_ops_stk((tail(args) if pairp(args) else None), fn_name, opstr)
            hk = xa_acr_p_rewrite_link_hook(tgt, user_fns)
            if (hk is None):
                return cons(term, 0)
            else:
                _ok = xa_acr_p_check_hook_site(hk, tgt, (tail(args) if pairp(args) else None), xa_acr_p_val_rets_p(rets), valtbl, fn_name, opstr)
                return cons(
                    xa_air_mk_term(
                        "tailcall.rt",
                        cons([sym("imm-sym"), nth(0, hk)], tail(args)),
                        xa_air_term_src(term),
                        xa_acr_p_hook_attrs(xa_air_term_attrs(term), hk)
                    ),
                    1
                )
        else:
            xa_acr_p_audit_ops_stk(args, fn_name, opstr)
            return cons(term, 0)

# Rewrite all instructions in a block; returns (cons new-insts-list rewrite-count).
# local
def xa_acr_p_rw_insts_loop(insts, i, n, fn_name, user_fns, valtbl, acc, n_rw):
    if (i >= n):
        return cons(reverse(acc), n_rw)
    else:
        r = xa_acr_p_rw_inst(xa_air_v_inst_at(insts, i), fn_name, user_fns, valtbl)
        return xa_acr_p_rw_insts_loop(insts, al_wrap((i + 1)), n, fn_name, user_fns, valtbl, cons(head(r), acc), al_wrap((n_rw + tail(r))))

# Construct a fresh block-name to block-index map for an AIR-L function.
# local
def xa_acr_p_build_blkidx(blocks, i, nb, acc):
    if (i >= nb):
        return acc
    else:
        return xa_acr_p_build_blkidx(blocks, al_wrap((i + 1)), nb, xa_sb_put(xa_air_blk_name(xa_air_v_blk_at(blocks, i)), i, acc))

# Extract deduplicated target block IDs from blk-ref and sw-arm operands.
# local
def xa_acr_p_collect_succ_args(args, blkidx, seen, acc):
    if (args is None):
        return cons(seen, acc)
    else:
        a = head(args)
        tag = xa_air_v_op_tag(a)
        bname = (xa_air_v_op_arg1(a) if al_eq(tag, sym("blk-ref")) else ((
            lambda bref:
                (xa_air_v_op_arg1(bref) if al_eq(xa_air_v_op_tag(bref), sym("blk-ref")) else None)
        )(xa_air_v_op_arg2(a)) if al_eq(tag, sym("sw-arm")) else None))
        bhit = (None if (bname is None) else xa_sb_get(bname, blkidx))
        if ((bhit is None) or al_truthy(xa_sb_has_p(tail(bhit), seen))):
            return xa_acr_p_collect_succ_args(tail(args), blkidx, seen, acc)
        else:
            bid = tail(bhit)
            return xa_acr_p_collect_succ_args(tail(args), blkidx, xa_sb_put(bid, True, seen), cons(bid, acc))

# Scan block instructions for h.catch.enter and h.case outgoing block edges.
# local
def xa_acr_p_collect_succ_insts(insts, i, n, blkidx, seen, acc):
    if (i >= n):
        return cons(seen, acc)
    else:
        ins = xa_air_v_inst_at(insts, i)
        opstr = str(xa_air_inst_op(ins))
        if (al_equal(opstr, "h.catch.enter") or al_equal(opstr, "h.case")):
            r = xa_acr_p_collect_succ_args(xa_air_inst_args(ins), blkidx, seen, acc)
            return xa_acr_p_collect_succ_insts(insts, al_wrap((i + 1)), n, blkidx, head(r), tail(r))
        else:
            return xa_acr_p_collect_succ_insts(insts, al_wrap((i + 1)), n, blkidx, seen, acc)

# Collect deduplicated successor block IDs for one AIR-L basic block.
# local
def xa_acr_p_blk_succs(blk, blkidx):
    term = xa_air_blk_term(blk)
    r0 = (
        cons({}, None)
        if (term is None)
        else xa_acr_p_collect_succ_args(xa_air_term_args(term), blkidx, {}, None)
    )
    insts = xa_air_blk_insts(blk)
    r1 = xa_acr_p_collect_succ_insts(insts, 0, xa_air_v_ninsts(insts), blkidx, head(r0), tail(r0))
    return reverse(tail(r1))

# Build a map bid -> successor-bid-list for every block in an AIR-L function.
# local
def xa_acr_p_build_succs_map(blocks, i, nb, blkidx, acc):
    if (i >= nb):
        return acc
    else:
        return xa_acr_p_build_succs_map(blocks, al_wrap((i + 1)), nb, blkidx, xa_sb_put(i, xa_acr_p_blk_succs(xa_air_v_blk_at(blocks, i), blkidx), acc))

# Explicit-stack 3-color DFS recording every back-edge target in headers, returning (cons state headers).
# local
def xa_acr_p_find_headers_dfs(stk, state, headers, succs_m):
    if (stk is None):
        return cons(state, headers)
    else:
        top = head(stk)
        u = head(top)
        rem = tail(top)
        if (rem is None):
            return xa_acr_p_find_headers_dfs(tail(stk), xa_sb_put(u, 2, state), headers, succs_m)
        else:
            v = head(rem)
            stk1 = cons(cons(u, tail(rem)), tail(stk))
            vhit = xa_sb_get(v, state)
            if (vhit is None):
                vs = xa_sb_get_val(v, succs_m)
                return xa_acr_p_find_headers_dfs(cons(cons(v, vs), stk1), xa_sb_put(v, 1, state), headers, succs_m)
            elif al_num_eq(tail(vhit), 1):
                return xa_acr_p_find_headers_dfs(stk1, state, xa_sb_put(v, True, headers), succs_m)
            else:
                return xa_acr_p_find_headers_dfs(stk1, state, headers, succs_m)

# Run header discovery across every block 0..nb-1 so catch-handler/unlinked regions are also covered.
# local
def xa_acr_p_find_all_headers(b, nb, state, headers, succs_m):
    if (b >= nb):
        return headers
    elif al_truthy(xa_sb_has_p(b, state)):
        return xa_acr_p_find_all_headers(al_wrap((b + 1)), nb, state, headers, succs_m)
    else:
        sb = xa_sb_get_val(b, succs_m)
        r = xa_acr_p_find_headers_dfs([cons(b, sb)], xa_sb_put(b, 1, state), headers, succs_m)
        return xa_acr_p_find_all_headers(al_wrap((b + 1)), nb, head(r), tail(r), succs_m)

# Fail closed if a cycle-header block carries any raw ptr-typed block parameter.
# local
def xa_acr_p_check_no_ptr_params(params, fn_name, blk_name):
    if (params is None):
        return True
    else:
        pty = str(xa_air_v_param_type(head(params)))
        if al_equal(pty, "ptr"):
            raise RuntimeError(xa_cat4("acr-pass: cycle header has raw ptr block parameter in ", fn_name, " block ", blk_name))
        else:
            return xa_acr_p_check_no_ptr_params(tail(params), fn_name, blk_name)

# Construct the canonical AIR-L rt_acr_poll call instruction (0 dsts, GC safepoint).
# local
def xa_acr_p_mk_poll_inst():
    return xa_air_mk_inst(None, "call.rt", [[sym("imm-sym"), "rt_acr_poll"]], None, None, None)

# Insert poll-inst immediately after any leading l.clo.self instructions in entry block 0.
# local
def xa_acr_p_insert_after_clo_self(insts, poll_inst, acc):
    if (insts is None):
        return reverse(cons(poll_inst, acc))
    else:
        ins = head(insts)
        opstr = str(xa_air_inst_op(ins))
        if al_equal(opstr, "l.clo.self"):
            return xa_acr_p_insert_after_clo_self(tail(insts), poll_inst, cons(ins, acc))
        else:
            return xa_rev_prepend(acc, cons(poll_inst, insts))

# Audit, rewrite, and optionally insert preemption polls across all blocks of one AIR-L function (SSA value
# table valtbl and return list rets feed the hook call-site checks).
# local
def xa_acr_p_proc_blks(blocks, i, nb, fn_name, user_fns, valtbl, rets, preempt_p, headers, poll_inst, acc, n_rw, n_polls):
    if (i >= nb):
        return [xa_air_list_to_vec(reverse(acc)), n_rw, n_polls]
    else:
        blk = xa_air_v_blk_at(blocks, i)
        bname = xa_air_blk_name(blk)
        bparams = xa_air_blk_params(blk)
        insts = xa_air_blk_insts(blk)
        is_hdr = (xa_sb_has_p(i, headers) if al_truthy(preempt_p) else None)
        _ = (xa_acr_p_check_no_ptr_params(bparams, fn_name, bname) if al_truthy(is_hdr) else True)
        ir = xa_acr_p_rw_insts_loop(insts, 0, xa_air_v_ninsts(insts), fn_name, user_fns, valtbl, None, 0)
        insts1 = head(ir)
        rw_i = tail(ir)
        tr = xa_acr_p_rw_term(xa_air_blk_term(blk), fn_name, user_fns, valtbl, rets)
        term1 = head(tr)
        rw_t = tail(tr)
        need_poll = ((True if al_num_eq(i, 0) else is_hdr) if al_truthy(preempt_p) else None)
        insts2 = (insts1 if (not al_truthy(need_poll)) else (xa_acr_p_insert_after_clo_self(insts1, poll_inst, None) if al_num_eq(i, 0) else cons(poll_inst, insts1)))
        nblk = xa_air_mk_blk(i, bname, bparams, xa_air_list_to_vec(insts2), term1, xa_air_blk_attrs(blk))
        return xa_acr_p_proc_blks(blocks, al_wrap((i + 1)), nb, fn_name, user_fns, valtbl, rets, preempt_p, headers, poll_inst, cons(nblk, acc), al_wrap((n_rw + al_wrap((rw_i + rw_t)))), al_wrap((n_polls + (1 if al_truthy(need_poll) else 0))))

# True when an instruction attribute list carries the `(cap ffi)` foreign-pointer marker.
# local
def xa_acr_p_rm_ffi_attr_p(attrs):
    if (not pairp(attrs)):
        return None
    elif al_equal(head(attrs), ["cap", "ffi"]):
        return True
    else:
        return xa_acr_p_rm_ffi_attr_p(tail(attrs))

# The single `ptr` destination name of a `(l.i64.to.ptr x) (cap ffi)` instruction, or nil.
# local
def xa_acr_p_rm_def_name(ins):
    ds = xa_air_inst_dsts(ins)
    d0 = (head(ds) if (pairp(ds) and (tail(ds) is None)) else None)
    if (pairp(d0) and
        al_equal(str(nth(1, d0)), "ptr") and
        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.i64.to.ptr") and
        al_truthy(xa_acr_p_rm_ffi_attr_p(xa_air_inst_attrs(ins)))):
        return head(d0)
    else:
        return None

# Map from each foreign `ptr` name defined in insts[i..n) of block b to `(b . defining-inst)`.
# local
def xa_acr_p_rm_defs_insts(insts, i: int, n: int, b: int, m):
    if (i >= n):
        return m
    else:
        ins = xa_air_v_inst_at(insts, i)
        nm = xa_acr_p_rm_def_name(ins)
        return xa_acr_p_rm_defs_insts(insts, al_wrap((i + 1)), n, b, (m if (nm is None) else map_put(m, nm, cons(b, ins))))

# Foreign `ptr` definitions of blocks[b..nb) (see xa-acr-p-rm-defs-insts).
# local
def xa_acr_p_rm_defs(blocks, b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, b))
        return xa_acr_p_rm_defs(blocks, al_wrap((b + 1)), nb, xa_acr_p_rm_defs_insts(insts, 0, xa_air_v_ninsts(insts), b, m))

# Walks operand list ops (then the pending lists of stk) and adds each foreign `ptr` defined outside block b to
# acc `(seen . names-in-first-use-order)`; descends into `blk-ref` edge arguments and `sw-arm` targets.
# local
def xa_acr_p_rm_ops(ops, stk, defs, b: int, acc):
    if (not pairp(ops)):
        if (stk is None):
            return acc
        else:
            return xa_acr_p_rm_ops(head(stk), tail(stk), defs, b, acc)
    elif (not pairp(head(ops))):
        return xa_acr_p_rm_ops(tail(ops), stk, defs, b, acc)
    elif al_eq(head(head(ops)), sym("var")):
        nm = nth(1, head(ops))
        d = defs.get(nm)
        return xa_acr_p_rm_ops(tail(ops), stk, defs, b, (
            acc
            if ((d is None) or al_num_eq(head(d), b) or (nm in head(acc)))
            else cons(map_put(head(acc), nm, True), cons(nm, tail(acc)))
        ))
    elif al_eq(head(head(ops)), sym("blk-ref")):
        return xa_acr_p_rm_ops(nth(2, head(ops)), cons(tail(ops), stk), defs, b, acc)
    elif al_eq(head(head(ops)), sym("sw-arm")):
        return xa_acr_p_rm_ops([nth(2, head(ops))], cons(tail(ops), stk), defs, b, acc)
    else:
        return xa_acr_p_rm_ops(tail(ops), stk, defs, b, acc)

# Foreign pointers used by insts[i..n) of block b but defined elsewhere, accumulated as in xa-acr-p-rm-ops.
# local
def xa_acr_p_rm_uses(insts, i: int, n: int, defs, b: int, acc):
    if (i >= n):
        return acc
    else:
        return xa_acr_p_rm_uses(insts, al_wrap((i + 1)), n, defs, b, xa_acr_p_rm_ops(xa_air_inst_args(xa_air_v_inst_at(insts, i)), None, defs, b, acc))

# The block-local copies of the pointers names (reversed onto acc) plus the substitution old -> copy.
# local
def xa_acr_p_rm_copies(names, defs, b: int, acc, subst):
    if (names is None):
        return cons(acc, subst)
    else:
        ins = tail(defs.get(head(names)))
        d0 = head(xa_air_inst_dsts(ins))
        nn = (str(head(names)) + "_acrm" + str(b))
        cp = xa_air_mk_inst(
            [cons(nn, tail(d0))],
            xa_air_inst_op(ins),
            xa_air_inst_args(ins),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        )
        return xa_acr_p_rm_copies(tail(names), defs, b, cons(cp, acc), map_put(subst, head(names), [sym("var"), nn]))

# insts[i..n) appended to the reversed list acc, as a vector.
# local
def xa_acr_p_rm_cat(insts, i: int, n: int, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_acr_p_rm_cat(insts, al_wrap((i + 1)), n, cons(xa_air_v_inst_at(insts, i), acc))

# Block b with its cross-block foreign-pointer uses rematerialized at its top, or blk itself when it has none.
# local
def xa_acr_p_rm_blk(blk, b: int, defs):
    insts = xa_air_blk_insts(blk)
    n = xa_air_v_ninsts(insts)
    term = xa_air_blk_term(blk)
    u0 = xa_acr_p_rm_uses(insts, 0, n, defs, b, cons({}, None))
    u1 = (u0 if (term is None) else xa_acr_p_rm_ops(xa_air_term_args(term), None, defs, b, u0))
    if (al_num_eq(b, 0) or (tail(u1) is None)):
        return blk
    else:
        cs = xa_acr_p_rm_copies(reverse(tail(u1)), defs, b, None, {})
        sinsts = xa_air_opt_subst_insts_if_changed(xa_acr_p_rm_cat(insts, 0, n, None), 0, n, tail(cs))
        return xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_acr_p_rm_cat(sinsts, 0, n, head(cs)),
            xa_air_opt_subst_term(term, tail(cs)),
            xa_air_blk_attrs(blk)
        )

# blocks[b..nb) through xa-acr-p-rm-blk, as a reversed-then-restored list.
# local
def xa_acr_p_rm_blks(blocks, b: int, nb: int, defs, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        return xa_acr_p_rm_blks(blocks, al_wrap((b + 1)), nb, defs, cons(xa_acr_p_rm_blk(xa_air_v_blk_at(blocks, b), b, defs), acc))

# fn with every foreign `ptr` read outside its defining block rematerialized there (see the section header);
# fn itself when it defines no foreign pointer.
# local
def xa_acr_p_remat_ffi_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = xa_air_v_nblks(blocks)
    defs = xa_acr_p_rm_defs(blocks, 0, nb, {})
    if al_num_eq(al_len(defs), 0):
        return fn
    else:
        return xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(xa_acr_p_rm_blks(blocks, 0, nb, defs, None)))

# Process one AIR-L function: audit, rewrite actor ops, insert entry/loop polls, and rebuild via xa-air-opt-rebuild-fn.
# Preemption first revokes the writable-versioned fast loops (xa-air-opt-loop-unforce-fn) and the loop-carried
# writable flags (xa-air-pwf-uncarry-fn): a cycle-header poll is a GC safepoint, so no in-place store may rely on an
# ownership proof made before it, and hoisted foreign pointers are rematerialized (xa-acr-p-remat-ffi-fn).
# local
def xa_acr_p_proc_fn(fn0, user_fns, preempt_p, poll_inst):
    fn = (
        xa_acr_p_remat_ffi_fn(xa_air_pwf_uncarry_fn(xa_air_opt_loop_unforce_fn(fn0)))
        if al_truthy(preempt_p)
        else fn0
    )
    fname = xa_air_fn_name(fn)
    blocks = xa_air_fn_blocks(fn)
    nb = xa_air_v_nblks(blocks)
    if (nb <= 0):
        return [fn, 0, 0]
    else:
        headers = (
            (
                lambda blkidx:
                    (
                        lambda succs_m:
                            xa_acr_p_find_all_headers(0, nb, {}, {}, succs_m)
                    )(xa_acr_p_build_succs_map(blocks, 0, nb, blkidx, {}))
            )(xa_acr_p_build_blkidx(blocks, 0, nb, {}))
            if al_truthy(preempt_p)
            else {}
        )
        br = xa_acr_p_proc_blks(blocks, 0, nb, fname, user_fns, xa_air_fn_valtbl(fn), xa_air_fn_rets(fn), preempt_p, headers, poll_inst, None, 0, 0)
        nfn = xa_air_opt_rebuild_fn(fn, nth(0, br))
        return [nfn, nth(1, br), nth(2, br)]

# Process every function in lmod, accumulating rebuilt functions and rewrite/poll counts.
# local
def xa_acr_p_proc_fns(fns, user_fns, preempt_p, poll_inst, acc, n_fns, n_rw, n_polls):
    if (fns is None):
        return [reverse(acc), n_fns, n_rw, n_polls]
    else:
        r = xa_acr_p_proc_fn(head(fns), user_fns, preempt_p, poll_inst)
        return xa_acr_p_proc_fns(tail(fns), user_fns, preempt_p, poll_inst, cons(nth(0, r), acc), al_wrap((n_fns + 1)), al_wrap((n_rw + nth(1, r))), al_wrap((n_polls + nth(2, r))))

# Minimum function count before an ACR phase pays for the worker pool; smaller modules stay sequential.
def xa_acr_pg_min_fns():
    return 48

# Target number of weight-balanced groups per phase: enough to balance the 8 pool threads while staying
# below pmap-vec's 126-task direct dispatch limit (a group-split pass yields at most 2x + 1 groups).
def xa_acr_pg_ntasks():
    return 48

# Pair every AIR function with its size weight (2 + instruction count per block) in order: (witems . total).
def xa_acr_pg_weigh_fns(fns, acc, tot):
    if (fns is None):
        return cons(reverse(acc), tot)
    else:
        w = xa_air_hfn_weight(head(fns))
        return xa_acr_pg_weigh_fns(tail(fns), cons(cons(w, head(fns)), acc), al_wrap((tot + w)))

# Split weighted items into contiguous groups in order: a group closes once it reaches cap, and an item that would
# push a non-empty group past cap opens a new group, so heavy items run alone. Returns the groups in order.
def xa_acr_pg_group_loop(witems, cap, cur, cur_w, acc):
    if (witems is None):
        return reverse((acc if (cur is None) else cons(reverse(cur), acc)))
    else:
        w = head(head(witems))
        it = tail(head(witems))
        nw = al_wrap((cur_w + w))
        if ((not (cur is None)) and (nw > cap)):
            if (w >= cap):
                return xa_acr_pg_group_loop(tail(witems), cap, None, 0, cons([it], cons(reverse(cur), acc)))
            else:
                return xa_acr_pg_group_loop(tail(witems), cap, [it], w, cons(reverse(cur), acc))
        elif (nw >= cap):
            return xa_acr_pg_group_loop(tail(witems), cap, None, 0, cons(reverse(cons(it, cur)), acc))
        else:
            return xa_acr_pg_group_loop(tail(witems), cap, cons(it, cur), nw, acc)

# Group cap for a total weight: total / ntasks, at least 1.
def xa_acr_pg_cap(tot, ntasks):
    c = al_wrap((tot // ntasks))
    if (c < 1):
        return 1
    else:
        return c

# Partition AIR functions into contiguous weight-balanced groups for ordered pmap-vec dispatch.
def xa_acr_pg_fn_groups(fns, ntasks):
    wr = xa_acr_pg_weigh_fns(fns, None, 0)
    return xa_acr_pg_group_loop(head(wr), xa_acr_pg_cap(tail(wr), ntasks), None, 0, None)

# True when a function list is large enough for a parallel ACR phase.
def xa_acr_pg_p(fns):
    return al_bool((xa_list_len(fns) >= xa_acr_pg_min_fns()))

# pmap-vec worker: audit, rewrite and poll one contiguous group of functions; returns (fns n-fns n-rw n-polls).
# local
def xa_acr_p_proc_chunk(task):
    return xa_acr_p_proc_fns(nth(0, task), nth(1, task), nth(2, task), nth(3, task), None, 0, 0, 0)

# Build the proc-chunk task vector (group user-fns preempt-p poll-inst), one task per group in order.
# local
def xa_acr_p_mk_proc_tasks(groups, user_fns, preempt_p, poll_inst, acc):
    if (groups is None):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_acr_p_mk_proc_tasks(tail(groups), user_fns, preempt_p, poll_inst, cons([head(groups), user_fns, preempt_p, poll_inst], acc))

# Concatenate proc-chunk results in group order and sum their function, rewrite and poll counts.
# local
def xa_acr_p_merge_proc(res_vec, i, n, acc_rev, n_fns, n_rw, n_polls):
    if (i >= n):
        return [reverse(acc_rev), n_fns, n_rw, n_polls]
    else:
        r = al_at(res_vec, i)
        return xa_acr_p_merge_proc(res_vec, al_wrap((i + 1)), n, xa_rev_prepend(nth(0, r), acc_rev), al_wrap((n_fns + nth(1, r))), al_wrap((n_rw + nth(2, r))), al_wrap((n_polls + nth(3, r))))

# xa-acr-p-proc-fns over contiguous weight-balanced groups in parallel: the same functions, counts and first error.
# local
def xa_acr_p_proc_fns_par(fns, user_fns, preempt_p, poll_inst):
    if (not al_truthy(xa_acr_pg_p(fns))):
        return xa_acr_p_proc_fns(fns, user_fns, preempt_p, poll_inst, None, 0, 0, 0)
    else:
        tasks = xa_acr_p_mk_proc_tasks(xa_acr_pg_fn_groups(fns, xa_acr_pg_ntasks()), user_fns, preempt_p, poll_inst, None)
        res_vec = pmap_vec(xa_acr_p_proc_chunk, tasks)
        return xa_acr_p_merge_proc(res_vec, 0, al_len(res_vec), None, 0, 0, 0)

# pmap-vec worker: verify one contiguous group of AIR functions against the shared module context, returning
# the reversed diagnostic accumulator xa-air-v-verify-funcs-loop builds.
# local
def xa_acr_verify_chunk(task):
    return xa_air_v_verify_funcs_loop(
        nth(0, task),
        nth(1, task),
        nth(2, task),
        nth(3, task),
        nth(4, task),
        None
    )

# Build the verify-chunk task vector (group mod-attrs fn-map data-map allow-priv-p) in group order.
# local
def xa_acr_mk_verify_tasks(groups, mod_attrs, fn_map, data_map, allow_priv_p, acc):
    if (groups is None):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_acr_mk_verify_tasks(tail(groups), mod_attrs, fn_map, data_map, allow_priv_p, cons([head(groups), mod_attrs, fn_map, data_map, allow_priv_p], acc))

# Stack the reversed per-group accumulators onto acc in group order, as the sequential loop would.
# local
def xa_acr_verify_merge(res_vec, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_acr_verify_merge(res_vec, al_wrap((i + 1)), n, xa_append_fast(al_at(res_vec, i), acc))

# Parallel twin of xa-air-verify-mod-opts: the same module-level data, name and entry-alias checks, then every
# function verified in contiguous parallel groups, returning the identical (ok-p errors) result in order.
def xa_acr_verify_mod_par(mod, allow_priv_p):
    funcs = xa_air_mod_funcs(mod)
    if (not al_truthy(xa_acr_pg_p(funcs))):
        return xa_air_verify_mod_opts(mod, allow_priv_p)
    else:
        mod_attrs = xa_air_mod_attrs(mod)
        ep = (
            [("[AIR verify] " + (str(xa_air_mod_name(mod)) + ": Module declares privileged attr without allow-privileged-p"))]
            if ((allow_priv_p is None) and al_truthy(xa_air_v_has_attr_p(mod_attrs, "privileged")))
            else None
        )
        mod_priv_p = (xa_air_v_has_attr_p(mod_attrs, "privileged") if al_truthy(allow_priv_p) else None)
        dm_res = xa_air_v_build_data_map_opts(xa_air_mod_data(mod), {}, mod_priv_p, ep)
        data_map = head(dm_res)
        fm_res = xa_air_v_build_fn_map(funcs, {}, tail(dm_res))
        fn_map = xa_air_v_attach_eff_caps(funcs, head(fm_res), mod_priv_p)
        e1b = xa_air_v_check_all_entry_aliases(funcs, fn_map, {}, tail(fm_res))
        tasks = xa_acr_mk_verify_tasks(xa_acr_pg_fn_groups(funcs, xa_acr_pg_ntasks()), mod_attrs, fn_map, data_map, allow_priv_p, None)
        res_vec = pmap_vec(xa_acr_verify_chunk, tasks)
        errs = reverse(xa_acr_verify_merge(res_vec, 0, al_len(res_vec), e1b))
        return [al_bool((errs is None)), errs]

# Audit lmod/cmod0b/bclo-refs0 for unsupported features, rewrite actor ops/closures, optionally
# insert entry and loop-header rt_acr_poll calls, fix effects, and verify via stock AIR verifier.
# Large modules audit/rewrite and verify in ordered parallel groups (same result and first error).
def xa_acr_audit_and_rewrite_mod(lmod, cmod0b, bclo_refs0, preempt_p):
    _d0 = xa_acr_p_audit_sexp_stk([xa_air_mod_data(lmod)], "lmod-data")
    _d1 = (True if (cmod0b is None) else xa_acr_p_audit_sexp_stk([xa_cmod_xcmdata(cmod0b)], "cmod-data"))
    _d2 = (
        True
        if (cmod0b is None)
        else xa_acr_p_audit_sexp_stk([xa_cmod_xcmquos(cmod0b)], "cmod-quotes")
    )
    bclo_new = xa_acr_p_filter_bclo_refs(bclo_refs0, None)
    fns0 = xa_air_mod_funcs(lmod)
    mod_caps = (None if (cmod0b is None) else xa_cmod_caps(cmod0b))
    user_fns = xa_acr_p_fn_name_set(fns0, mod_caps, {})
    poll_inst = xa_acr_p_mk_poll_inst()
    pr = xa_acr_p_proc_fns_par(fns0, user_fns, preempt_p, poll_inst)
    fns1 = xa_air_l_fix_effects_opts(nth(0, pr), None)
    lmod_new = xa_air_mk_mod(xa_air_mod_name(lmod), xa_air_mod_data(lmod), fns1, xa_air_mod_attrs(lmod))
    ver = xa_acr_verify_mod_par(lmod_new, None)
    if (nth(0, ver) is None):
        raise RuntimeError(("acr-pass: AIR verification failed: " + xa_be_x64_join_errs(nth(1, ver))))
    else:
        return [lmod_new, bclo_new, [nth(1, pr), nth(2, pr), nth(3, pr)]]

# Lower the 8 stage-1 def chunks in order on this thread, as xa-air-m4b-par-vhl-chunk lowers each chunk, raising
# a chunk's lowering error; returns a list of (hfuncs chunk-data data-kinds) in chunk order.
# local
def xa_acr_fr_lower_chunks(tasks, i, n, acc):
    if (i >= n):
        return reverse(acc)
    else:
        task = al_at(tasks, i)
        st0 = xa_air_l_mk_st(nth(2, task), {}, None, nth(0, task))
        st0a = xa_air_l_st_set_opts(st0, nth(4, task), None, None, nth(3, task))
        lr = xa_air_l_lower_defs_loop(nth(1, task), st0a, None)
        if al_truthy(xa_air_err_p(lr)):
            raise RuntimeError(tail(lr))
        else:
            chunk_data = tail(tail(lr))
            return xa_acr_fr_lower_chunks(tasks, al_wrap((i + 1)), n, cons([head(tail(lr)), chunk_data, xa_air_h2l_build_data_kinds(chunk_data, {})], acc))

# Concatenate every chunk's lowered functions in chunk order.
# local
def xa_acr_fr_all_hfns(chunks, acc_rev):
    if (chunks is None):
        return reverse(acc_rev)
    else:
        return xa_acr_fr_all_hfns(tail(chunks), xa_rev_prepend(nth(0, head(chunks)), acc_rev))

# Concatenate every chunk's AIR data in chunk order (the stage-1 module data).
# local
def xa_acr_fr_all_data(chunks, acc_rev):
    if (chunks is None):
        return reverse(acc_rev)
    else:
        return xa_acr_fr_all_data(tail(chunks), xa_rev_prepend(nth(1, head(chunks)), acc_rev))

# Total size weight of one function group.
# local
def xa_acr_fr_group_weight(fns, acc):
    if (fns is None):
        return acc
    else:
        return xa_acr_fr_group_weight(tail(fns), al_wrap((acc + xa_air_hfn_weight(head(fns)))))

# Push (weight . (canonical-index . task)) for every group of one chunk; returns (next-index . acc).
# local
def xa_acr_fr_push_groups(groups, dk, ctx, idx, acc):
    if (groups is None):
        return cons(idx, acc)
    else:
        return xa_acr_fr_push_groups(tail(groups), dk, ctx, al_wrap((idx + 1)), cons(
            cons(xa_acr_fr_group_weight(head(groups), 0), cons(idx, cons(head(groups), cons(dk, ctx)))),
            acc
        ))

# Build the weighted fused-pass tasks of all chunks in canonical (chunk, group) order.
# local
def xa_acr_fr_mk_tasks(chunks, cap, ctx, idx, acc):
    if (chunks is None):
        return reverse(acc)
    else:
        c = head(chunks)
        groups = xa_acr_pg_group_loop(head(xa_acr_pg_weigh_fns(nth(0, c), None, 0)), cap, None, 0, None)
        r = xa_acr_fr_push_groups(groups, nth(2, c), ctx, idx, acc)
        return xa_acr_fr_mk_tasks(tail(chunks), cap, ctx, head(r), tail(r))

# Name set of the fused pass, built before the functions are optimized: every function name maps to t, or to its
# hook triple when its base name is a hook stub. It equals the xa-acr-p-fn-name-set map of the canonical path
# whenever every stub passes xa-acr-p-check-hook-stub, which xa-acr-fr-check-stubs applies in the pool.
# local
def xa_acr_fr_name_set(fns, acc):
    if (fns is None):
        return acc
    else:
        nm = xa_air_fn_name(head(fns))
        hk = xa_acr_p_hook_info(nm)
        return xa_acr_fr_name_set(tail(fns), xa_sb_put(nm, (True if (hk is None) else hk), acc))

# Apply xa-acr-p-check-hook-stub to every optimized, not yet rewritten function of a group that user-fns maps to a
# hook triple (the same function form xa-acr-p-fn-name-set checks on the canonical path); raises on a bad stub.
# local
def xa_acr_fr_check_stubs(fns, user_fns):
    if (fns is None):
        return True
    elif pairp(xa_sb_get_val(xa_air_fn_name(head(fns)), user_fns)):
        _ok = xa_acr_p_check_hook_stub(head(fns), xa_sb_get_val(xa_air_fn_name(head(fns)), user_fns))
        return xa_acr_fr_check_stubs(tail(fns), user_fns)
    else:
        return xa_acr_fr_check_stubs(tail(fns), user_fns)

# pmap-vec worker of the fused pass over one group (fns data-kinds user-fns preempt-p poll-inst bclo-tbl): stock
# AIR-H opt -> H2L -> AIR-L opt, the stage-1 JIT/builtin-closure scans of the optimized functions, the hook-stub
# checks, then the ACR audit/rewrite/poll. Returns (rewritten-fns n-fns n-rw n-polls jit-p bclo-refs-in-first-use-order).
# local
def xa_acr_fr_chunk(task):
    lfns = xa_air_par_vhl_list(nth(0, task), nth(1, task), None, None)
    jit_p = al_or(
        xa_air_rt_any_jit_fn_p(lfns),
        lambda: xa_air_rt_any_jit_ref_p(xa_air_rt_shake_scan_mod_fns(lfns, None))
    )
    br = xa_air_rt_collect_fns_bclos(lfns, nth(5, task), {}, None)
    _stubs = xa_acr_fr_check_stubs(lfns, nth(2, task))
    pr = xa_acr_p_proc_fns(lfns, nth(2, task), nth(3, task), nth(4, task), None, 0, 0, 0)
    return [nth(0, pr), nth(1, pr), nth(2, pr), nth(3, pr), jit_p, reverse(tail(br))]

# Strip weights and canonical indices from LPT-sorted tasks: (task-vec . canonical-index-list).
# local
def xa_acr_fr_unzip(sorted, tasks_rev, idxs_rev):
    if (sorted is None):
        return cons(xa_air_list_to_vec(reverse(tasks_rev)), reverse(idxs_rev))
    else:
        it = tail(head(sorted))
        return xa_acr_fr_unzip(tail(sorted), cons(tail(it), tasks_rev), cons(head(it), idxs_rev))

# Index pool results by canonical task index.
# local
def xa_acr_fr_index_res(res_vec, p, idxs, m):
    if (idxs is None):
        return m
    else:
        return xa_acr_fr_index_res(res_vec, al_wrap((p + 1)), tail(idxs), xa_sb_put(head(idxs), al_at(res_vec, p), m))

# Add the builtin-closure labels of one group (in first-use order) to the running first-use set.
# local
def xa_acr_fr_merge_refs(refs, seen, acc):
    if (refs is None):
        return cons(seen, acc)
    elif al_truthy(xa_sb_has_p(head(refs), seen)):
        return xa_acr_fr_merge_refs(tail(refs), seen, acc)
    else:
        return xa_acr_fr_merge_refs(tail(refs), xa_sb_put(head(refs), True, seen), cons(head(refs), acc))

# Fold group results in canonical order: (rewritten-fns n-fns n-rw n-polls jit-p bclo-seen bclo-acc-rev).
# local
def xa_acr_fr_fold(rm, i, n, acc_rev, n_fns, n_rw, n_polls, jit_p, seen, bacc):
    if (i >= n):
        return [reverse(acc_rev), n_fns, n_rw, n_polls, jit_p, seen, bacc]
    else:
        r = xa_sb_get_val(i, rm)
        mr = xa_acr_fr_merge_refs(nth(5, r), seen, bacc)
        return xa_acr_fr_fold(rm, al_wrap((i + 1)), n, xa_rev_prepend(nth(0, r), acc_rev), al_wrap((n_fns + nth(1, r))), al_wrap((n_rw + nth(2, r))), al_wrap((n_polls + nth(3, r))), (jit_p if al_truthy(jit_p) else nth(4, r)), head(mr), tail(mr))

# Fused parallel front half for a parallel-size stage 1 (see the section comment); raises on any error, which
# xa-acr-front answers by replaying the canonical front half.
def xa_acr_fr_fast(cmod0, top_fn, fn_lbl_map0, preempt_p, jit_msg):
    sr = xa_air_l_scan_cmod(cmod0, top_fn, None)
    if al_truthy(xa_air_err_p(sr)):
        raise RuntimeError(tail(sr))
    else:
        defs = nth(1, tail(sr))
        n_defs = xa_list_len(defs)
        tasks = xa_air_split_chunks_loop(
            defs,
            0,
            8,
            al_div(n_defs, 8),
            (n_defs % 8),
            0,
            1000000,
            nth(0, tail(sr)),
            top_fn,
            xa_air_l_cmod_pure_clo_p(cmod0, True),
            None,
            None,
            None
        )
        chunks = xa_acr_fr_lower_chunks(tasks, 0, al_len(tasks), None)
        hfns = xa_acr_fr_all_hfns(chunks, None)
        mod_data = xa_acr_fr_all_data(chunks, None)
        bclo_tbl = xa_air_rt_bclo_table()
        ctx = [xa_acr_fr_name_set(hfns, {}), preempt_p, xa_acr_p_mk_poll_inst(), bclo_tbl]
        cap = xa_acr_pg_cap(tail(xa_acr_pg_weigh_fns(hfns, None, 0)), xa_acr_pg_ntasks())
        wtasks = xa_acr_fr_mk_tasks(chunks, cap, ctx, 0, None)
        uz = xa_acr_fr_unzip(xa_air_wsort_desc(wtasks), None, None)
        res_vec = pmap_vec(xa_acr_fr_chunk, head(uz))
        fr = xa_acr_fr_fold(xa_acr_fr_index_res(res_vec, 0, tail(uz), {}), 0, al_len(res_vec), None, 0, 0, 0, None, {}, None)
        lfns = nth(0, fr)
        fn_lbl_map = xa_air_reg_lifted_lams_loop(lfns, fn_lbl_map0, 0)
        cmod0b = xa_air_emit_lam_clos(lfns, fn_lbl_map, top_fn, cmod0)
        data_map = xa_air_build_data_map_loop(mod_data, {})
        b1 = xa_air_rt_scan_sexp_bclos(mod_data, bclo_tbl, nth(5, fr), nth(6, fr))
        if (al_truthy(nth(4, fr)) or al_truthy(xa_air_rt_any_jit_ref_p(tail(b1)))):
            raise RuntimeError(jit_msg)
        else:
            b2 = xa_air_rt_scan_sexp_bclos(xa_cmod_xcmdata(cmod0b), bclo_tbl, head(b1), tail(b1))
            b3 = xa_air_rt_scan_sexp_bclos(xa_cmod_xcmquos(cmod0b), bclo_tbl, head(b2), tail(b2))
            _d0 = xa_acr_p_audit_sexp_stk([mod_data], "lmod-data")
            _d1 = xa_acr_p_audit_sexp_stk([xa_cmod_xcmdata(cmod0b)], "cmod-data")
            _d2 = xa_acr_p_audit_sexp_stk([xa_cmod_xcmquos(cmod0b)], "cmod-quotes")
            bclo_new = xa_acr_p_filter_bclo_refs(reverse(tail(b3)), None)
            lmod1 = xa_air_mk_mod("module", mod_data, xa_air_l_fix_effects_opts(lfns, None), ["target-independent"])
            ver = xa_acr_verify_mod_par(lmod1, None)
            if (nth(0, ver) is None):
                raise RuntimeError(("acr-pass: AIR verification failed: " + xa_be_x64_join_errs(nth(1, ver))))
            else:
                return [top_fn, fn_lbl_map, cmod0b, data_map, lmod1, bclo_new, [nth(1, fr), nth(2, fr), nth(3, fr)]]

# Canonical front half from a prepared module: the stock stage-1 body after frontend preparation (parallel
# 8-chunk or sequential lowering exactly as xa-air-m4b-stage1-user), the JIT-host rejection with jit-msg, and
# xa-acr-audit-and-rewrite-mod. Returns (top-fn fn-lbl-map cmod0b data-map lmod1 bclo-refs1 stats).
def xa_acr_fr_seq(cmod0, top_fn, fn_lbl_map0, par_p, preempt_p, jit_msg):
    res_pr = (
        (
            lambda sr:
                (
                    raise_err(tail(sr))
                    if al_truthy(xa_air_err_p(sr))
                    else (
                        lambda fn_sigs:
                            (
                                lambda defs:
                                    (
                                        lambda pure_clo:
                                            (
                                                lambda n_defs:
                                                    (
                                                        lambda nworkers:
                                                            (
                                                                lambda qd:
                                                                    (
                                                                        lambda rd:
                                                                            (
                                                                                lambda tasks:
                                                                                    (
                                                                                        lambda res_vec:
                                                                                            (
                                                                                                lambda mpr:
                                                                                                    (
                                                                                                        lambda lfuncs:
                                                                                                            (
                                                                                                                lambda mod_data:
                                                                                                                    (
                                                                                                                        lambda fn_lbl_map:
                                                                                                                            (
                                                                                                                                lambda cmod0b:
                                                                                                                                    (
                                                                                                                                        lambda data_map:
                                                                                                                                            (
                                                                                                                                                lambda lmod:
                                                                                                                                                    [fn_lbl_map, cmod0b, data_map, lmod]
                                                                                                                                            )(xa_air_mk_mod("module", mod_data, lfuncs, ["target-independent"]))
                                                                                                                                    )(xa_air_build_data_map_loop(mod_data, {}))
                                                                                                                            )(xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0))
                                                                                                                    )(xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0))
                                                                                                            )(tail(mpr))
                                                                                                    )(head(mpr))
                                                                                            )(xa_air_merge_lower_chunks(res_vec, 0, None, None))
                                                                                    )(pmap_vec(xa_air_m4b_par_vhl_chunk, tasks))
                                                                            )(xa_air_split_chunks_loop(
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
                                                                                ))
                                                                    )((n_defs % nworkers))
                                                            )(al_div(n_defs, nworkers))
                                                    )(8)
                                            )(xa_list_len(defs))
                                    )(xa_air_l_cmod_pure_clo_p(cmod0, True))
                            )(nth(1, tail(sr)))
                    )(nth(0, tail(sr)))
                )
        )(xa_air_l_scan_cmod(cmod0, top_fn, None))
        if al_truthy(par_p)
        else (
            lambda lr:
                (
                    lambda hmod:
                        (
                            lambda mod_data:
                                (
                                    lambda data_map:
                                        (
                                            lambda lmod:
                                                (
                                                    lambda lfuncs:
                                                        (
                                                            lambda fn_lbl_map:
                                                                (
                                                                    lambda cmod0b:
                                                                        [fn_lbl_map, cmod0b, data_map, lmod]
                                                                )(xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0))
                                                        )(xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0))
                                                )(xa_air_mod_funcs(lmod))
                                        )(xa_air_opt_compile_hmod(None, hmod))
                                )(xa_air_build_data_map_loop(mod_data, {}))
                        )(xa_air_mod_data(hmod))
                )((raise_err(tail(lr)) if al_truthy(xa_air_err_p(lr)) else tail(lr)))
        )(xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, ["module", True, None]))
    )
    fn_lbl_map = nth(0, res_pr)
    cmod0b = nth(1, res_pr)
    lmod = nth(3, res_pr)
    if al_truthy(xa_air_rt_mod_uses_jit_p(lmod)):
        raise RuntimeError(jit_msg)
    else:
        pass_res = xa_acr_audit_and_rewrite_mod(lmod, cmod0b, xa_air_rt_collect_bclo_refs(lmod, cmod0b), preempt_p)
        return [top_fn, fn_lbl_map, cmod0b, nth(2, res_pr), nth(0, pass_res), nth(1, pass_res), nth(2, pass_res)]

# ACR front half shared by the x86-64 and AArch64 pipelines: prepare the user module once (as stock stage 1 does),
# then take the fused parallel fast path for parallel-size programs, replaying the canonical front half on any
# fast-path error; returns (top-fn fn-lbl-map cmod0b data-map lmod1 bclo-refs1 stats).
# !caps: (!jit !io !try)
def xa_acr_front(forms, o2_p, preempt_p, jit_msg):
    cmod00 = xa_air_prep_cmod_opts(forms, "all", True, None, True, o2_p, None, None, True)
    cmod0 = (xa_cmod_with_acr_preempt(cmod00) if al_truthy(preempt_p) else cmod00)
    top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0)
    n_f0 = al_wrap((xa_list_len(xa_cmod_xcmfunord(cmod0)) + xa_list_len(xa_cmod_xcmtops(cmod0))))
    fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn)
    sb = xa_cmod_sandbox_p(cmod0)
    par_p = (
        al_bool((sb is None)) and
        (
            al_bool((xa_cmod_caps(cmod0) is None)) and
            (al_bool((n_f0 >= 160)) and al_bool((xa_air_wproof_module_proposals_p(cmod0) is None)))
        )
    )
    if (not al_truthy(par_p)):
        return xa_acr_fr_seq(cmod0, top_fn, fn_lbl_map0, None, preempt_p, jit_msg)
    else:
        r = xa_try((lambda : xa_acr_fr_fast(cmod0, top_fn, fn_lbl_map0, preempt_p, jit_msg)))
        if al_eq(al_at(r, 0), sym("ok")):
            return al_at(r, 1)
        else:
            return xa_acr_fr_seq(cmod0, top_fn, fn_lbl_map0, True, preempt_p, jit_msg)

# Return t iff external jump target lbl is a known noreturn error trap or unwind/guard exit.
# local
def xa_acr_cfg_known_trap_p(lbl):
    return (
        (
            al_or(
                xa_acr_p_starts_with_p(lbl, "rt_err_"),
                lambda: al_or(
                    xa_acr_p_starts_with_p(lbl, "rt_prim_oob"),
                    lambda: al_or(
                        xa_acr_p_starts_with_p(lbl, "rt_tail_guard"),
                        lambda: (
                            al_equal(lbl, "rt_div_zero") or
                            (
                                al_equal(lbl, "rt_fatal_str") or
                                (
                                    al_equal(lbl, "rt_gc_oom") or
                                    (
                                        al_equal(lbl, "rt_sb_stack_err") or
                                        (
                                            al_equal(lbl, "rt_sb_cap_err") or
                                            (
                                                al_equal(lbl, "rt_sandbox_fuel_err") or
                                                (al_equal(lbl, "rt_b_error") or al_equal(lbl, "rt_unwind_return"))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
            if (not al_equal(lbl, "rt_err_i64_msg"))
            else None
        )
        if stringp(lbl)
        else None
    )

# Update jump-table register tracking state across one non-terminating instruction using a strict
# whitelist matching xa-be-x64-emit-switch-jtbl so no clobber can spoof a jump-table dispatch.
# local
def xa_acr_cfg_step_jtbl(op, ins, jst, tpfx):
    if al_num_eq(op, 15):
        r = nth(1, ins)
        lbl = nth(2, ins)
        if (stringp(lbl) and al_truthy(xa_acr_p_starts_with_p(lbl, tpfx))):
            return [sym("lea"), r, lbl]
        else:
            return None
    elif al_num_eq(op, 44):
        dst = nth(1, ins)
        base = nth(2, ins)
        if (pairp(jst) and
            al_eq(head(jst), sym("lea")) and
            al_num_eq(nth(1, jst), dst) and
            al_num_eq(nth(1, jst), base)):
            return [sym("loaded"), dst, nth(2, jst)]
        else:
            return None
    elif (al_num_eq(op, 1) or
        (al_num_eq(op, 2) and al_num_eq(nth(2, ins), 5)) or
        al_num_eq(op, 4) or
        ((al_num_eq(op, 163) or al_num_eq(op, 27)) and al_num_eq(nth(1, ins), nth(2, ins)))):
        if (pairp(jst) and al_eq(head(jst), sym("loaded")) and (not al_num_eq(nth(1, jst), nth(1, ins)))):
            return jst
        else:
            return None
    else:
        return None

# Exact 10-byte x86-64 GS-mode reduction decrement: sub qword ptr gs:[122880], 1.
def xa_acr_inline_dec_bytes_gs():
    return bytes_concat([bytes_u32(746801253), bytes_byte(37), bytes_u32(122880), bytes_byte(1)])

# Exact 8-byte x86-64 tc-r15 reduction decrement: sub qword ptr [r15 + 122880], 1.
def xa_acr_inline_dec_bytes_r15():
    return bytes_concat([bytes_byte(73), bytes_byte(131), bytes_byte(175), bytes_u32(122880), bytes_byte(1)])

# Extract the function's entry label string for globally unique inline-poll local labels, falling back to fname.
# local
def xa_acr_fn_poll_tag(ir, fname):
    if (pairp(ir) and
        pairp(head(ir)) and
        (al_equal(head(head(ir)), 0) or al_eq(head(head(ir)), sym("lbl"))) and
        pairp(tail(head(ir))) and
        stringp(nth(1, head(ir)))):
        return nth(1, head(ir))
    else:
        return fname

# Rewrite every (9 "rt_acr_poll") in normalized x86-64 IR into an inline 2-instruction decrement+jcc
# fast path with a cold (call "rt_acr_poll_slow") stub appended at the function tail.
# local
def xa_acr_inline_poll_x64_loop(xs, tag, dec_b, idx, acc, stubs, orig):
    if (xs is None):
        if (stubs is None):
            return orig
        else:
            return xa_append_fast(reverse(acc), reverse(stubs))
    else:
        ins = head(xs)
        if (pairp(ins) and
            al_equal(head(ins), 9) and
            pairp(tail(ins)) and
            al_equal(nth(1, ins), "rt_acr_poll")):
            sfx = (tag + ("_" + str(idx)))
            cold_lbl = (".Lacr_p_" + sfx)
            res_lbl = (".Lacr_pr_" + sfx)
            acc1 = cons([0, res_lbl], cons([5, "le", cold_lbl], cons([48, dec_b], acc)))
            st1 = cons([7, res_lbl], cons([9, "rt_acr_poll_slow"], cons([0, cold_lbl], stubs)))
            return xa_acr_inline_poll_x64_loop(tail(xs), tag, dec_b, al_wrap((idx + 1)), acc1, st1, orig)
        else:
            return xa_acr_inline_poll_x64_loop(tail(xs), tag, dec_b, idx, cons(ins, acc), stubs, orig)

# Inline preemption fast paths in compiled x86-64 user function IR (GS mode when r15-p is nil, tc-r15 when truthy).
def xa_acr_inline_poll_x64(ir, fname, r15_p):
    return xa_acr_inline_poll_x64_loop(ir, xa_acr_fn_poll_tag(ir, fname), (xa_acr_inline_dec_bytes_r15() if al_truthy(r15_p) else xa_acr_inline_dec_bytes_gs()), 0, None, None, ir)

# Rewrite every (bl "rt_acr_poll") in AArch64 user IR into an inline TC+122880 decrement+bcond fast path
# using IP0/IP1 scratch regs (x16/x17) with a cold (bl "rt_acr_poll_slow") stub appended at the function tail.
# local
def xa_acr_inline_poll_a64_loop(xs, tag, idx, acc, stubs, orig):
    if (xs is None):
        if (stubs is None):
            return orig
        else:
            return xa_append_fast(reverse(acc), reverse(stubs))
    else:
        ins = head(xs)
        if (pairp(ins) and
            al_eq(head(ins), sym("bl")) and
            pairp(tail(ins)) and
            al_equal(nth(1, ins), "rt_acr_poll")):
            sfx = (tag + ("_" + str(idx)))
            cold_lbl = (".Lacr_p_" + sfx)
            res_lbl = (".Lacr_pr_" + sfx)
            acc1 = cons(
                [sym("lbl"), res_lbl],
                cons(
                    [sym("bcond"), "le", cold_lbl],
                    cons(
                        [sym("str-x"), 17, 16, 0],
                        cons(
                            [sym("subs-i"), 17, 17, 1],
                            cons([sym("ldr-x"), 17, 16, 0], cons([sym("add-i12"), 16, 28, 30], acc))
                        )
                    )
                )
            )
            st1 = cons(
                [sym("b"), res_lbl],
                cons([sym("bl"), "rt_acr_poll_slow"], cons([sym("lbl"), cold_lbl], stubs))
            )
            return xa_acr_inline_poll_a64_loop(tail(xs), tag, al_wrap((idx + 1)), acc1, st1, orig)
        else:
            return xa_acr_inline_poll_a64_loop(tail(xs), tag, idx, cons(ins, acc), stubs, orig)

# Inline preemption fast paths in compiled AArch64 user function IR.
def xa_acr_inline_poll_a64(ir, fname):
    return xa_acr_inline_poll_a64_loop(ir, xa_acr_fn_poll_tag(ir, fname), 0, None, None, ir)

# True iff normalized x86-64 instruction ins is the exact active-mode reduction decrement byte sequence.
# local
def xa_acr_cfg_inline_dec_p(ins, dec_b):
    return (
        pairp(ins) and
        (
            al_bool(al_num_eq(head(ins), 48)) and
            (pairp(tail(ins)) and (stringp(nth(1, ins)) and al_equal(nth(1, ins), dec_b)))
        )
    )

# Pre-scan normalized x86-64 IR for exact cold poll stubs: (0 .L...) (9 "rt_acr_poll_slow") (7|8 resume-lbl).
# Duplicate or malformed label definitions are marked 'bad so no spoofed stub can ever validate a poll site.
# local
def xa_acr_cfg_scan_cold_stubs(xs, addr_refs, cm):
    if (xs is None):
        return cm
    else:
        ins = head(xs)
        rest = tail(xs)
        if (pairp(ins) and al_num_eq(head(ins), 0) and pairp(tail(ins))):
            lbl = nth(1, ins)
            if al_truthy(xa_sb_has_p(lbl, cm)):
                return xa_acr_cfg_scan_cold_stubs(rest, addr_refs, xa_sb_put(lbl, sym("bad"), cm))
            elif (stringp(lbl) and
                al_truthy(xa_acr_p_starts_with_p(lbl, ".L")) and
                (not al_truthy(xa_sb_has_p(lbl, addr_refs))) and
                pairp(rest) and
                pairp(tail(rest)) and
                al_equal(head(rest), [9, "rt_acr_poll_slow"]) and
                pairp(head(tail(rest))) and
                (al_equal(head(head(tail(rest))), 7) or al_equal(head(head(tail(rest))), 8)) and
                pairp(tail(head(tail(rest)))) and
                al_truthy(xa_acr_cfg_local_lbl_p(nth(1, head(tail(rest)))))):
                return xa_acr_cfg_scan_cold_stubs(rest, addr_refs, xa_sb_put(lbl, cons(sym("ok"), nth(1, head(tail(rest)))), cm))
            else:
                return xa_acr_cfg_scan_cold_stubs(rest, addr_refs, xa_sb_put(lbl, sym("bad"), cm))
        else:
            return xa_acr_cfg_scan_cold_stubs(rest, addr_refs, cm)

# Match a verified x86-64 inline poll fast path: exact dec + (5|6 "le" cold) + (0 resume) with matching cold stub.
# Returns resume-lbl on exact match, or nil.
# local
def xa_acr_cfg_match_inline_poll(ins, rest, cold_map, dec_b):
    if (al_truthy(xa_acr_cfg_inline_dec_p(ins, dec_b)) and pairp(rest) and pairp(tail(rest))):
        jins = head(rest)
        lins = head(tail(rest))
        if (pairp(jins) and
            (al_equal(head(jins), 5) or al_equal(head(jins), 6)) and
            pairp(tail(jins)) and
            al_equal(nth(1, jins), "le") and
            pairp(tail(tail(jins))) and
            pairp(lins) and
            al_equal(head(lins), 0) and
            pairp(tail(lins))):
            cold_lbl = nth(2, jins)
            res_lbl = nth(1, lins)
            st = xa_sb_get_val(cold_lbl, cold_map)
            if (pairp(st) and al_eq(head(st), sym("ok")) and al_equal(tail(st), res_lbl)):
                return res_lbl
            else:
                return None
        else:
            return None
    else:
        return None

# Construct a raw machine basic block record before local-label resolution:
# (list bid icnt poll-p term-kind term-arg fall-p lbls-rev).
# local
def xa_acr_cfg_mk_raw(bid, icnt, poll_p, tkind, targ, fall_p, lbls_rev):
    return [bid, icnt, poll_p, tkind, targ, fall_p, lbls_rev]

# Partition normalized x86-64 IR into machine basic blocks, splitting immediately after every
# (call "rt_acr_poll") or verified inline decrement+jcc+cold-stub poll so every poll-free path is exact.
# local
def xa_acr_cfg_split(xs, bid, icnt, jst, lbls_rev, lbl_map, raw_acc, cold_map, dec_b, tpfx):
    if (xs is None):
        if ((icnt > 0) or (not (lbls_rev is None))):
            return cons(
                reverse(cons(xa_acr_cfg_mk_raw(bid, icnt, None, sym("none"), None, None, lbls_rev), raw_acc)),
                lbl_map
            )
        else:
            return cons(reverse(raw_acc), lbl_map)
    else:
        ins = head(xs)
        rest = tail(xs)
        op = (head(ins) if pairp(ins) else -1)
        in_res = (xa_acr_cfg_match_inline_poll(ins, rest, cold_map, dec_b) if al_num_eq(op, 48) else None)
        if (not (in_res is None)):
            blk = xa_acr_cfg_mk_raw(bid, al_wrap((icnt + 2)), True, sym("poll"), None, None, lbls_rev)
            nbid = al_wrap((bid + 1))
            return xa_acr_cfg_split(tail(tail(rest)), nbid, 0, None, [in_res], xa_sb_put(in_res, nbid, lbl_map), cons(blk, raw_acc), cold_map, dec_b, tpfx)
        elif al_num_eq(op, 0):
            lbl = nth(1, ins)
            if (icnt > 0):
                blk = xa_acr_cfg_mk_raw(bid, icnt, None, sym("fall"), None, True, lbls_rev)
                nbid = al_wrap((bid + 1))
                return xa_acr_cfg_split(rest, nbid, 0, None, [lbl], xa_sb_put(lbl, nbid, lbl_map), cons(blk, raw_acc), cold_map, dec_b, tpfx)
            else:
                return xa_acr_cfg_split(rest, bid, 0, None, cons(lbl, lbls_rev), xa_sb_put(lbl, bid, lbl_map), raw_acc, cold_map, dec_b, tpfx)
        elif (al_num_eq(op, 50) or al_num_eq(op, 51) or al_num_eq(op, 191)):
            return xa_acr_cfg_split(rest, bid, icnt, jst, lbls_rev, lbl_map, raw_acc, cold_map, dec_b, tpfx)
        elif al_num_eq(op, 9):
            tgt = nth(1, ins)
            nic = al_wrap((icnt + 1))
            if al_equal(tgt, "rt_acr_poll"):
                blk = xa_acr_cfg_mk_raw(bid, nic, True, sym("poll"), None, None, lbls_rev)
                return xa_acr_cfg_split(rest, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), cold_map, dec_b, tpfx)
            elif al_truthy(xa_acr_cfg_known_trap_p(tgt)):
                has_ud2 = (pairp(rest) and (pairp(head(rest)) and al_bool(al_num_eq(head(head(rest)), 75))))
                rest1 = (tail(rest) if al_truthy(has_ud2) else rest)
                nic1 = (al_wrap((nic + 1)) if al_truthy(has_ud2) else nic)
                blk = xa_acr_cfg_mk_raw(bid, nic1, None, sym("trap"), tgt, None, lbls_rev)
                return xa_acr_cfg_split(rest1, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), cold_map, dec_b, tpfx)
            else:
                return xa_acr_cfg_split(rest, bid, nic, None, lbls_rev, lbl_map, raw_acc, cold_map, dec_b, tpfx)
        elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
            blk = xa_acr_cfg_mk_raw(bid, al_wrap((icnt + 1)), None, sym("jcc"), nth(2, ins), True, lbls_rev)
            return xa_acr_cfg_split(rest, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), cold_map, dec_b, tpfx)
        elif (al_num_eq(op, 7) or al_num_eq(op, 8)):
            blk = xa_acr_cfg_mk_raw(bid, al_wrap((icnt + 1)), None, sym("jmp"), nth(1, ins), None, lbls_rev)
            return xa_acr_cfg_split(rest, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), cold_map, dec_b, tpfx)
        elif al_num_eq(op, 21):
            blk = xa_acr_cfg_mk_raw(bid, al_wrap((icnt + 1)), None, sym("ret"), None, None, lbls_rev)
            return xa_acr_cfg_split(rest, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), cold_map, dec_b, tpfx)
        elif al_num_eq(op, 60):
            r = nth(1, ins)
            is_jtbl = (pairp(jst) and (al_eq(head(jst), sym("loaded")) and al_bool(al_num_eq(nth(1, jst), r))))
            blk = xa_acr_cfg_mk_raw(bid, al_wrap((icnt + 1)), None, (sym("jtbl") if al_truthy(is_jtbl) else sym("jmp-r")), (nth(2, jst) if al_truthy(is_jtbl) else r), None, lbls_rev)
            return xa_acr_cfg_split(rest, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), cold_map, dec_b, tpfx)
        else:
            return xa_acr_cfg_split(rest, bid, al_wrap((icnt + 1)), xa_acr_cfg_step_jtbl(op, ins, jst, tpfx), lbls_rev, lbl_map, raw_acc, cold_map, dec_b, tpfx)

# True iff any label in lbls starts with pfx.
# local
def xa_acr_cfg_lbls_has_pfx_p(lbls, pfx):
    if (lbls is None):
        return None
    elif al_truthy(xa_acr_p_starts_with_p(head(lbls), pfx)):
        return True
    else:
        return xa_acr_cfg_lbls_has_pfx_p(tail(lbls), pfx)

# Collect local block IDs for one switch jump table starting immediately after its jmp-r block:
# contiguous <objpfx>xjta_* trampoline blocks up through the switch's <objpfx>xjtd_* default block.
# local
def xa_acr_cfg_scan_local_jtbl(raw_vec, i, nb, apfx, dpfx, acc):
    if (i >= nb):
        return reverse(acc)
    else:
        lbls = nth(6, al_at(raw_vec, i))
        if al_truthy(xa_acr_cfg_lbls_has_pfx_p(lbls, apfx)):
            return xa_acr_cfg_scan_local_jtbl(raw_vec, al_wrap((i + 1)), nb, apfx, dpfx, cons(i, acc))
        elif al_truthy(xa_acr_cfg_lbls_has_pfx_p(lbls, dpfx)):
            return reverse(cons(i, acc))
        elif al_truthy(xa_acr_cfg_lbls_has_pfx_p(lbls, ".Lswdr_")):
            return xa_acr_cfg_scan_local_jtbl(raw_vec, al_wrap((i + 1)), nb, apfx, dpfx, acc)
        else:
            return reverse(acc)

# Fallback: collect all block IDs in the function carrying any <objpfx>xjta_* or <objpfx>xjtd_* label.
# local
def xa_acr_cfg_all_jtbl_targets(raw_vec, i, nb, apfx, dpfx, acc):
    if (i >= nb):
        return reverse(acc)
    else:
        lbls = nth(6, al_at(raw_vec, i))
        if (al_truthy(xa_acr_cfg_lbls_has_pfx_p(lbls, apfx)) or
            al_truthy(xa_acr_cfg_lbls_has_pfx_p(lbls, dpfx))):
            return xa_acr_cfg_all_jtbl_targets(raw_vec, al_wrap((i + 1)), nb, apfx, dpfx, cons(i, acc))
        else:
            return xa_acr_cfg_all_jtbl_targets(raw_vec, al_wrap((i + 1)), nb, apfx, dpfx, acc)

# Append block ID dst to succs if not already present.
# local
def xa_acr_cfg_add_succ(dst, succs):
    if al_truthy(xa_air_v_in_list_p(dst, succs)):
        return succs
    else:
        return cons(dst, succs)

# Walk newly prepended cmod .data entries (from cur down to stop-tail) and map each <tpfx>* label
# to its list of target label strings for exact post-RA x86-64 jump-table CFG verification.
def xa_acr_extract_jtbls_pfx(cur, stop_tail, tgts, acc, tpfx):
    if ((cur is None) or al_eq(cur, stop_tail)):
        return acc
    else:
        it = head(cur)
        op = (head(it) if (pairp(it) and numberp(head(it))) else -1)
        if (al_num_eq(op, 47) and pairp(tail(it)) and stringp(nth(1, it))):
            return xa_acr_extract_jtbls_pfx(tail(cur), stop_tail, cons(nth(1, it), tgts), acc, tpfx)
        elif (al_num_eq(op, 0) and
            pairp(tail(it)) and
            stringp(nth(1, it)) and
            al_truthy(xa_acr_p_starts_with_p(nth(1, it), tpfx))):
            return xa_acr_extract_jtbls_pfx(tail(cur), stop_tail, None, xa_sb_put(nth(1, it), tgts, acc), tpfx)
        else:
            return xa_acr_extract_jtbls_pfx(tail(cur), stop_tail, None, acc, tpfx)

# Whole-program wrapper for `xa-acr-extract-jtbls-pfx` matching unprefixed `xjtbl_*` labels.
def xa_acr_extract_jtbls(cur, stop_tail, tgts, acc):
    return xa_acr_extract_jtbls_pfx(cur, stop_tail, tgts, acc, "xjtbl_")

# Resolve a table's target labels to unique blocks, including repeated default slots and aliases.
# local
def xa_acr_cfg_resolve_jtbl_tgts(tgts, lbl_map, fn_name, tlbl, seen, acc):
    if (tgts is None):
        return reverse(acc)
    else:
        bid = xa_sb_get_val(head(tgts), lbl_map)
        if (bid is None):
            raise RuntimeError(xa_cat4("acr-cfg: jump table ", tlbl, " references unknown label in ", fn_name))
        elif al_truthy(xa_sb_has_p(bid, seen)):
            return xa_acr_cfg_resolve_jtbl_tgts(tail(tgts), lbl_map, fn_name, tlbl, seen, acc)
        else:
            return xa_acr_cfg_resolve_jtbl_tgts(tail(tgts), lbl_map, fn_name, tlbl, xa_sb_put(bid, True, seen), cons(bid, acc))

# Resolve raw machine blocks into (list icnt-vec succs-vec ext-vec) representing the poll-free CFG.
# local
def xa_acr_cfg_resolve(raw_vec, i, nb, lbl_map, jtbl_map, fn_name, apfx, dpfx, ic_acc, sc_acc, ex_acc):
    if (i >= nb):
        return [
            xa_air_list_to_vec(reverse(ic_acc)),
            xa_air_list_to_vec(reverse(sc_acc)),
            xa_air_list_to_vec(reverse(ex_acc))
        ]
    else:
        rb = al_at(raw_vec, i)
        icnt = nth(1, rb)
        poll_p = nth(2, rb)
        tkind = nth(3, rb)
        targ = nth(4, rb)
        fall_p = nth(5, rb)
        next_bid = al_wrap((i + 1))
        s0 = ([next_bid] if ((not al_truthy(poll_p)) and al_truthy(fall_p) and (next_bid < nb)) else None)
        res = (cons(None, None) if al_truthy(poll_p) else ((
            lambda hit:
                (cons(xa_acr_cfg_add_succ(tail(hit), s0), None) if (not (hit is None)) else (cons(s0, None) if al_truthy(xa_acr_cfg_known_trap_p(targ)) else cons(s0, targ)))
        )(xa_sb_get(targ, lbl_map)) if (al_eq(tkind, sym("jmp")) or al_eq(tkind, sym("jcc"))) else ((
            lambda jhit:
                ((
                    lambda tgts:
                        (
                            raise_err(("acr-cfg: empty jump table " + (str(targ) + (" in " + fn_name))))
                            if (tgts is None)
                            else cons(tgts, None)
                        )
                )(xa_acr_cfg_resolve_jtbl_tgts(tail(jhit), lbl_map, fn_name, str(targ), None, None)) if (not (jhit is None)) else (raise_err(xa_cat4("acr-cfg: jump table ", str(targ), " missing from .data metadata in ", fn_name)) if (not (jtbl_map is None)) else (
                    lambda loc:
                        (
                            lambda tgts:
                                (
                                    raise_err(("acr-cfg: switch jump table has no local xjta_/xjtd_ targets in " + fn_name))
                                    if (tgts is None)
                                    else cons(tgts, None)
                                )
                        )((loc if (not (loc is None)) else xa_acr_cfg_all_jtbl_targets(raw_vec, 0, nb, apfx, dpfx, None)))
                )(xa_acr_cfg_scan_local_jtbl(raw_vec, next_bid, nb, apfx, dpfx, None))))
        )((None if (jtbl_map is None) else xa_sb_get(targ, jtbl_map))) if al_eq(tkind, sym("jtbl")) else (cons(None, ("jmp-r:" + str(targ))) if al_eq(tkind, sym("jmp-r")) else cons(s0, None)))))
        return xa_acr_cfg_resolve(raw_vec, al_wrap((i + 1)), nb, lbl_map, jtbl_map, fn_name, apfx, dpfx, cons(icnt, ic_acc), cons(head(res), sc_acc), cons(tail(res), ex_acc))

# Mark every target in succs as having at least one incoming CFG edge.
# local
def xa_acr_cfg_mark_succs(succs, has_in):
    if (succs is None):
        return has_in
    else:
        return xa_acr_cfg_mark_succs(tail(succs), xa_sb_put(head(succs), True, has_in))

# Build set of blocks with at least one incoming edge (including fallthrough from poll blocks).
# local
def xa_acr_cfg_collect_indeg(raw_vec, succs_v, i, nb, has_in):
    if (i >= nb):
        return has_in
    else:
        rb = al_at(raw_vec, i)
        poll_p = nth(2, rb)
        has1 = xa_acr_cfg_mark_succs(al_at(succs_v, i), has_in)
        has2 = (
            xa_sb_put(al_wrap((i + 1)), True, has1)
            if (al_truthy(poll_p) and (al_wrap((i + 1)) < nb))
            else has1
        )
        return xa_acr_cfg_collect_indeg(raw_vec, succs_v, al_wrap((i + 1)), nb, has2)

# True iff lbl is function-local: a number (the encoder resolves numeric labels only inside their own
# function) or a ".L" string. Any other string label is global and can be entered from outside.
# local
def xa_acr_cfg_local_lbl_p(lbl):
    return (True if numberp(lbl) else xa_acr_p_starts_with_p(lbl, ".L"))

# True iff a block's labels include a global entry label other than an <objpfx>xjta_/<objpfx>xjtd_ jump-table target,
# which is entered only through a jtbl edge (enforced by xa-acr-cfg-check-jtbl-covered).
# local
def xa_acr_cfg_lbls_global_p(lbls, apfx, dpfx):
    if (lbls is None):
        return None
    elif ((not al_truthy(xa_acr_cfg_local_lbl_p(head(lbls)))) and
        (not al_truthy(xa_acr_p_starts_with_p(head(lbls), apfx))) and
        (not al_truthy(xa_acr_p_starts_with_p(head(lbls), dpfx)))):
        return True
    else:
        return xa_acr_cfg_lbls_global_p(tail(lbls), apfx, dpfx)

# Add every string operand of one instruction to refs. A string always names a label; a number in a non-label
# op is a register or an immediate that the encoder never resolves as a label.
# local
def xa_acr_cfg_add_str_operands(ops, refs):
    if (ops is None):
        return refs
    elif stringp(head(ops)):
        return xa_acr_cfg_add_str_operands(tail(ops), xa_sb_put(head(ops), True, refs))
    else:
        return xa_acr_cfg_add_str_operands(tail(ops), refs)

# Collect address-taken labels over every instruction, dead blocks included: the label operand of each non-branch
# label op (call 9, lea/load/store-rip 15-17, quad-label 47) plus any string operand of other non-label ops. A
# catch frame's handler lea makes its landing pad enterable by runtime unwind. Branch targets (ops 5-8) are CFG
# edges, not entries, and label definitions (op 0) are not references.
# local
def xa_acr_cfg_addr_refs(xs, refs):
    if (xs is None):
        return refs
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else -1)
        if ((op <= 0) or al_num_eq(op, 5) or al_num_eq(op, 6) or al_num_eq(op, 7) or al_num_eq(op, 8)):
            return xa_acr_cfg_addr_refs(tail(xs), refs)
        elif (al_num_eq(op, 15) or al_num_eq(op, 16)):
            return xa_acr_cfg_addr_refs(tail(xs), xa_sb_put(nth(2, ins), True, refs))
        elif (al_num_eq(op, 9) or al_num_eq(op, 17) or al_num_eq(op, 47)):
            return xa_acr_cfg_addr_refs(tail(xs), xa_sb_put(nth(1, ins), True, refs))
        else:
            return xa_acr_cfg_addr_refs(tail(xs), xa_acr_cfg_add_str_operands(tail(ins), refs))

# True iff any label in lbls is in the address-taken label set refs.
# local
def xa_acr_cfg_lbls_in_refs_p(lbls, refs):
    if (lbls is None):
        return None
    elif al_truthy(xa_sb_has_p(head(lbls), refs)):
        return True
    else:
        return xa_acr_cfg_lbls_in_refs_p(tail(lbls), refs)

# Collect the poll-free entry roots: block 0, every block with a global entry label, and every block with an
# address-taken label, regardless of incoming edges. An edge from a dead block or a polled path never shields a
# landing pad that runtime unwind enters directly. An unreferenced local label (dead code left behind by -O2
# jump threading) never executes, so its block is not a root.
# local
def xa_acr_cfg_collect_roots(raw_vec, i, nb, refs, apfx, dpfx, acc):
    if (i >= nb):
        return reverse(acc)
    else:
        lbls = nth(6, al_at(raw_vec, i))
        if (al_num_eq(i, 0) or
            al_truthy(xa_acr_cfg_lbls_global_p(lbls, apfx, dpfx)) or
            al_truthy(xa_acr_cfg_lbls_in_refs_p(lbls, refs))):
            return xa_acr_cfg_collect_roots(raw_vec, al_wrap((i + 1)), nb, refs, apfx, dpfx, cons(i, acc))
        else:
            return xa_acr_cfg_collect_roots(raw_vec, al_wrap((i + 1)), nb, refs, apfx, dpfx, acc)

# Fail closed if any <objpfx>xjta_/<objpfx>xjtd_ jump-table target block was not claimed by at least one jtbl edge.
# local
def xa_acr_cfg_check_jtbl_covered(raw_vec, i, nb, has_in, fn_name, apfx, dpfx):
    if (i >= nb):
        return True
    else:
        lbls = nth(6, al_at(raw_vec, i))
        if ((al_truthy(xa_acr_cfg_lbls_has_pfx_p(lbls, apfx)) or
                al_truthy(xa_acr_cfg_lbls_has_pfx_p(lbls, dpfx))) and
            (not al_truthy(xa_sb_has_p(i, has_in)))):
            raise RuntimeError(xa_cat4("acr-cfg: unclaimed jump-table target in ", fn_name, " at block ", str(i)))
        else:
            return xa_acr_cfg_check_jtbl_covered(raw_vec, al_wrap((i + 1)), nb, has_in, fn_name, apfx, dpfx)

# Iterative reachability from root blocks over the poll-free CFG; fail closed on any external tail-jump.
# local
def xa_acr_cfg_check_entry_tail(stk, seen, succs_v, ext_v, fn_name):
    if (stk is None):
        return True
    else:
        u = head(stk)
        rest = tail(stk)
        if al_truthy(xa_sb_has_p(u, seen)):
            return xa_acr_cfg_check_entry_tail(rest, seen, succs_v, ext_v, fn_name)
        else:
            ext = al_at(ext_v, u)
            if (not (ext is None)):
                raise RuntimeError(xa_cat4("acr-cfg: unpolled external tail-jump in ", fn_name, " -> ", ext))
            else:
                return xa_acr_cfg_check_entry_tail(xa_append_fast(al_at(succs_v, u), rest), xa_sb_put(u, True, seen), succs_v, ext_v, fn_name)

# Reject a poll-free cycle and compute longest paths in one DFS. A node absent from state is
# unvisited, -1 is on the current DFS stack, and a nonnegative entry is its finished path length.
# local
def xa_acr_cfg_dfs_paths(stk, state, mx, icnt_v, succs_v, fn_name, prefix):
    if (stk is None):
        return cons(state, mx)
    else:
        top = head(stk)
        u = head(top)
        best = nth(1, top)
        rem = tail(tail(top))
        rest = tail(stk)
        if (rem is None):
            du = al_wrap((al_at(icnt_v, u) + best))
            parent = (None if (rest is None) else head(rest))
            next = (
                cons(cons(head(parent), cons(du, tail(tail(parent)))), tail(rest))
                if ((not (parent is None)) and (du > nth(1, parent)))
                else rest
            )
            return xa_acr_cfg_dfs_paths(next, xa_sb_put(u, du, state), (du if (du > mx) else mx), icnt_v, succs_v, fn_name, prefix)
        else:
            v = head(rem)
            dv = xa_sb_get_val(v, state)
            if (dv is None):
                return xa_acr_cfg_dfs_paths(cons(cons(v, cons(0, al_at(succs_v, v))), cons(cons(u, cons(best, tail(rem))), rest)), xa_sb_put(v, -1, state), mx, icnt_v, succs_v, fn_name, prefix)
            elif al_num_eq(dv, -1):
                raise RuntimeError(xa_cat4(prefix, fn_name, " at block ", str(v)))
            else:
                return xa_acr_cfg_dfs_paths(cons(cons(u, cons((dv if (dv > best) else best), tail(rem))), rest), state, mx, icnt_v, succs_v, fn_name, prefix)

# Verify every block, not just entry-reachable blocks, and return the longest poll-free path.
def xa_acr_cfg_all_paths(b, nb, state, mx, icnt_v, succs_v, fn_name, prefix):
    if (b >= nb):
        return mx
    elif al_truthy(xa_sb_has_p(b, state)):
        return xa_acr_cfg_all_paths(al_wrap((b + 1)), nb, state, mx, icnt_v, succs_v, fn_name, prefix)
    else:
        r = xa_acr_cfg_dfs_paths([cons(b, cons(0, al_at(succs_v, b)))], xa_sb_put(b, -1, state), mx, icnt_v, succs_v, fn_name, prefix)
        return xa_acr_cfg_all_paths(al_wrap((b + 1)), nb, head(r), tail(r), icnt_v, succs_v, fn_name, prefix)

# Verify post-RA numeric IR from the peepholer with an explicit unit label prefix (`""` for whole-program builds,
# `objid` for XAO units) so `<objpfx>xjtbl_*` / `<objpfx>xjta_*` / `<objpfx>xjtd_*` switch tables verify fail-closed.
def xa_acr_verify_post_ra_cfg_norm_pfx(fn_name, insts, jtbl_map, r15_p, pfx):
    insts_2 = insts
    if (insts_2 is None):
        raise RuntimeError(("acr-cfg: empty IR for " + fn_name))
    else:
        tpfx = (pfx + "xjtbl_")
        apfx = (pfx + "xjta_")
        dpfx = (pfx + "xjtd_")
        addr_refs = xa_acr_cfg_addr_refs(insts_2, {})
        cold_map = xa_acr_cfg_scan_cold_stubs(insts_2, addr_refs, {})
        dec_b = (xa_acr_inline_dec_bytes_r15() if al_truthy(r15_p) else xa_acr_inline_dec_bytes_gs())
        sr = xa_acr_cfg_split(insts_2, 0, 0, None, None, {}, None, cold_map, dec_b, tpfx)
        raw_blks = head(sr)
        lbl_map = tail(sr)
        raw_vec = xa_air_list_to_vec(raw_blks)
        nb = al_len(raw_vec)
        if (nb <= 0):
            raise RuntimeError(("acr-cfg: no machine blocks for " + fn_name))
        else:
            rr = xa_acr_cfg_resolve(raw_vec, 0, nb, lbl_map, jtbl_map, fn_name, apfx, dpfx, None, None, None)
            icnt_v = nth(0, rr)
            succs_v = nth(1, rr)
            ext_v = nth(2, rr)
            has_in = xa_acr_cfg_collect_indeg(raw_vec, succs_v, 0, nb, {})
            _jcov = xa_acr_cfg_check_jtbl_covered(raw_vec, 0, nb, has_in, fn_name, apfx, dpfx)
            roots = xa_acr_cfg_collect_roots(raw_vec, 0, nb, addr_refs, apfx, dpfx, None)
            _e = xa_acr_cfg_check_entry_tail(roots, {}, succs_v, ext_v, fn_name)
            mx = xa_acr_cfg_all_paths(0, nb, None, 0, icnt_v, succs_v, fn_name, "acr-cfg: poll-free cycle detected in ")
            if (mx > 100000):
                raise RuntimeError(xa_cat4("acr-cfg: straight-line non-poll bound exceeded in ", fn_name, " max=", str(mx)))
            else:
                return cons(True, mx)

# Verify post-RA numeric IR from the peepholer, which has already normalized every opcode.
# r15-p selects the sole accepted inline decrement encoding (nil = GS-mode ELF, truthy = tc-r15 Android obj).
# An exact .data jump-table map, when supplied, still controls all indirect-switch edges.
def xa_acr_verify_post_ra_cfg_norm(fn_name, insts, jtbl_map, r15_p):
    return xa_acr_verify_post_ra_cfg_norm_pfx(fn_name, insts, jtbl_map, r15_p, "")

# Normalize symbolic and mixed-opcode fixtures before using the numeric verifier (defaults to GS mode).
def xa_acr_verify_post_ra_cfg_opts(fn_name, ir_list, jtbl_map):
    return xa_acr_verify_post_ra_cfg_norm(fn_name, xa_norm_insts(ir_list), jtbl_map, None)

# Verify post-RA x86-64 machine CFG of one user function using fallback jump-table target discovery.
def xa_acr_verify_post_ra_cfg(fn_name, ir_list):
    return xa_acr_verify_post_ra_cfg_opts(fn_name, ir_list, None)

