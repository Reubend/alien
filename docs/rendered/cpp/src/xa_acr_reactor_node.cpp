// [Alien pure view (cpp) | 16 fns, 0 structs | 0 effectful]

#include <any>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>

// Alien C++20 lightweight runtime declarations
struct AlSym {
  std::string name;
  bool operator==(const AlSym&) const = default;
};
template <> struct std::hash<AlSym> {
  std::size_t operator()(const AlSym& s) const noexcept { return std::hash<std::string>{}(s.name); }
};

struct AlVal {
  enum class Kind : uint8_t { Nil, Bool, Int, F64, Str, Sym, Other } kind = Kind::Nil;
  int64_t iv = 0;
  double fv = 0.0;
  std::string sv{};
  std::any ov{};
  AlVal() = default;
  AlVal(std::nullptr_t) : kind(Kind::Nil) {}
  AlVal(bool b) : kind(b ? Kind::Bool : Kind::Nil), iv(b ? 1 : 0) {}
  template <typename T, std::enable_if_t<std::is_integral_v<std::decay_t<T>> && !std::is_same_v<std::decay_t<T>, bool>, int> = 0>
  AlVal(T x) : kind(Kind::Int), iv(static_cast<int64_t>(x)) {}
  template <typename T, std::enable_if_t<std::is_floating_point_v<std::decay_t<T>>, int> = 0>
  AlVal(T x) : kind(Kind::F64), fv(static_cast<double>(x)) {}
  AlVal(std::string s) : kind(Kind::Str), sv(std::move(s)) {}
  AlVal(const char* s) : kind(s ? Kind::Str : Kind::Nil), sv(s ? s : "") {}
  AlVal(const AlVal&) = default;
  AlVal(AlVal&&) = default;
  AlVal& operator=(const AlVal&) = default;
  AlVal& operator=(AlVal&&) = default;
  template <typename T, std::enable_if_t<
    !std::is_same_v<std::decay_t<T>, AlVal> &&
    !std::is_same_v<std::decay_t<T>, std::nullptr_t> &&
    !std::is_same_v<std::decay_t<T>, bool> &&
    !std::is_integral_v<std::decay_t<T>> &&
    !std::is_floating_point_v<std::decay_t<T>> &&
    !std::is_same_v<std::decay_t<T>, std::string> &&
    !std::is_same_v<std::decay_t<T>, const char*> &&
    !std::is_same_v<std::decay_t<T>, char*>, int> = 0>
  AlVal(T&& x) : kind(Kind::Other) {
    if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) {
      kind = Kind::Sym; sv = x.name;
    } else if constexpr (requires { x.has_value(); *x; }) {
      if (x.has_value()) *this = AlVal(*x);
      else kind = Kind::Nil;
    } else if constexpr (std::is_copy_constructible_v<std::decay_t<T>>) { ov = std::forward<T>(x); }
    else { (void)x; }
  }
  bool is_null() const { return kind == Kind::Nil; }
  bool is_int() const { return kind == Kind::Int; }
  bool is_f64() const { return kind == Kind::F64; }
  bool is_str() const { return kind == Kind::Str; }
  bool is_sym() const { return kind == Kind::Sym; }
  explicit operator bool() const { return !is_null(); }
  operator int64_t() const { return kind == Kind::Int ? iv : (kind == Kind::F64 ? static_cast<int64_t>(fv) : 0); }
  explicit operator double() const { return kind == Kind::F64 ? fv : (kind == Kind::Int ? static_cast<double>(iv) : 0.0); }
  operator std::string() const { return sv; }
  operator AlSym() const { return AlSym{sv}; }
  template <typename T> operator std::vector<T>() const { if (const auto* p = std::any_cast<std::vector<T>>(&ov)) return *p; return {}; }
  template <typename K, typename V> operator std::unordered_map<K, V>() const { if (const auto* p = std::any_cast<std::unordered_map<K, V>>(&ov)) return *p; return {}; }
  template <typename A, typename B> operator std::pair<A, B>() const { if (const auto* p = std::any_cast<std::pair<A, B>>(&ov)) return *p; return {}; }
  template <typename... Ts> operator std::tuple<Ts...>() const { if (const auto* p = std::any_cast<std::tuple<Ts...>>(&ov)) return *p; return {}; }
  template <typename T> const T* try_as() const { return std::any_cast<T>(&ov); }
  template <typename... Args> AlVal operator()(Args&&...) const { return {}; }
  AlVal operator-() const {
    if (kind == Kind::Int) return AlVal(static_cast<int64_t>(0ULL - static_cast<uint64_t>(iv)));
    if (kind == Kind::F64) return AlVal(-fv);
    return {};
  }
  AlVal operator~() const { return kind == Kind::Int ? AlVal(~iv) : AlVal{}; }
  bool operator!() const { return is_null(); }
  template <typename T> static constexpr bool is_mix_v = std::is_arithmetic_v<std::decay_t<T>> || std::is_same_v<std::decay_t<T>, std::nullptr_t> || std::is_same_v<std::decay_t<T>, std::string> || std::is_same_v<std::decay_t<T>, const char*>;
  template <typename A, typename B> static constexpr bool is_mixed_pair_v = (std::is_same_v<std::decay_t<A>, AlVal> && is_mix_v<B>) || (is_mix_v<A> && std::is_same_v<std::decay_t<B>, AlVal>);
  friend AlVal operator+(const AlVal& a, const AlVal& b) {
    if (a.kind == Kind::Int && b.kind == Kind::Int) return AlVal(static_cast<int64_t>(static_cast<uint64_t>(a.iv) + static_cast<uint64_t>(b.iv)));
    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv + b.fv);
    if ((a.kind == Kind::Int && b.kind == Kind::F64) || (a.kind == Kind::F64 && b.kind == Kind::Int)) throw std::domain_error("Alien arithmetic: cannot mix int and f64 (Alien raises a type error)");
    return {};
  }
  friend AlVal operator-(const AlVal& a, const AlVal& b) {
    if (a.kind == Kind::Int && b.kind == Kind::Int) return AlVal(static_cast<int64_t>(static_cast<uint64_t>(a.iv) - static_cast<uint64_t>(b.iv)));
    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv - b.fv);
    if ((a.kind == Kind::Int && b.kind == Kind::F64) || (a.kind == Kind::F64 && b.kind == Kind::Int)) throw std::domain_error("Alien arithmetic: cannot mix int and f64 (Alien raises a type error)");
    return {};
  }
  friend AlVal operator*(const AlVal& a, const AlVal& b) {
    if (a.kind == Kind::Int && b.kind == Kind::Int) return AlVal(static_cast<int64_t>(static_cast<uint64_t>(a.iv) * static_cast<uint64_t>(b.iv)));
    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv * b.fv);
    if ((a.kind == Kind::Int && b.kind == Kind::F64) || (a.kind == Kind::F64 && b.kind == Kind::Int)) throw std::domain_error("Alien arithmetic: cannot mix int and f64 (Alien raises a type error)");
    return {};
  }
  friend AlVal operator/(const AlVal& a, const AlVal& b) {
    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv / b.fv);
    return {};
  }
  friend AlVal operator%(const AlVal&, const AlVal&) { return {}; }
  friend AlVal operator<<(const AlVal&, const AlVal&) { return {}; }
  friend AlVal operator>>(const AlVal&, const AlVal&) { return {}; }
  friend AlVal operator&(const AlVal& a, const AlVal& b) { return (a.kind == Kind::Int && b.kind == Kind::Int) ? AlVal(a.iv & b.iv) : AlVal{}; }
  friend AlVal operator|(const AlVal& a, const AlVal& b) { return (a.kind == Kind::Int && b.kind == Kind::Int) ? AlVal(a.iv | b.iv) : AlVal{}; }
  friend AlVal operator^(const AlVal& a, const AlVal& b) { return (a.kind == Kind::Int && b.kind == Kind::Int) ? AlVal(a.iv ^ b.iv) : AlVal{}; }
  friend bool operator==(const AlVal& a, const AlVal& b) {
    if (a.kind != b.kind) return false;
    switch (a.kind) {
      case Kind::Nil: return true;
      case Kind::Bool:
      case Kind::Int: return a.iv == b.iv;
      case Kind::F64: return a.fv == b.fv;
      case Kind::Str:
      case Kind::Sym: return a.sv == b.sv;
      default: return false;
    }
  }
  friend bool operator<(const AlVal& a, const AlVal& b) {
    if (a.kind == Kind::Int && b.kind == Kind::Int) return a.iv < b.iv;
    if (a.kind == Kind::F64 && b.kind == Kind::F64) return a.fv < b.fv;
    return false;
  }
  friend bool operator<=(const AlVal& a, const AlVal& b) {
    if (a.kind == Kind::Int && b.kind == Kind::Int) return a.iv <= b.iv;
    if (a.kind == Kind::F64 && b.kind == Kind::F64) return a.fv <= b.fv;
    return false;
  }
  friend bool operator>(const AlVal& a, const AlVal& b) { return b < a; }
  friend bool operator>=(const AlVal& a, const AlVal& b) { return b <= a; }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator+(const A& a, const B& b) { return AlVal(a) + AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator-(const A& a, const B& b) { return AlVal(a) - AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator*(const A& a, const B& b) { return AlVal(a) * AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator/(const A& a, const B& b) { return AlVal(a) / AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator%(const A& a, const B& b) { return AlVal(a) % AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator&(const A& a, const B& b) { return AlVal(a) & AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator|(const A& a, const B& b) { return AlVal(a) | AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator^(const A& a, const B& b) { return AlVal(a) ^ AlVal(b); }
  template <typename A, typename B, std::enable_if_t<std::is_same_v<std::decay_t<A>, AlVal> && is_mix_v<B>, int> = 0> friend bool operator==(const A& a, const B& b) { return a == AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator<(const A& a, const B& b) { return AlVal(a) < AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator<=(const A& a, const B& b) { return AlVal(a) <= AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator>(const A& a, const B& b) { return AlVal(b) < AlVal(a); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator>=(const A& a, const B& b) { return AlVal(b) <= AlVal(a); }
};
template <> struct std::hash<AlVal> {
  std::size_t operator()(const AlVal& v) const noexcept {
    return std::hash<int64_t>{}(v.iv) ^ std::hash<std::string>{}(v.sv);
  }
};

inline AlSym al_sym(std::string s) { return AlSym{std::move(s)}; }
template <typename... Args> inline AlVal sexp(Args&&...) { return {}; }
template <typename T> using al_list_decay_t = std::conditional_t<std::is_same_v<std::decay_t<T>, const char*>, std::string, std::decay_t<T>>;
template <typename... Args> struct al_list_elem { using type = void; };
template <typename T, typename... Rest> struct al_list_elem<T, Rest...> { using type = std::conditional_t<(std::is_same_v<al_list_decay_t<T>, al_list_decay_t<Rest>> && ...), al_list_decay_t<T>, void>; };
template <typename... Args> inline auto al_list(Args&&... xs) {  // same-typed elements build a real vector
  using E = typename al_list_elem<Args...>::type;
  if constexpr (std::is_void_v<E>) { ((void)xs, ...); return AlVal{}; }
  else return std::vector<E>{E(std::forward<Args>(xs))...};
}
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote_splice(AlVal x) { return x; }

/// Return additional static .data forms for distributed node diagnostics and ALNODE02 handshake labels.
[[nodiscard]] AlVal xa_acr_reactor_node_data_forms() {
  return sexp(
    sexp(
      al_sym("data"),
      "acr_d_node_msg_cookie",
      "string",
      "node-listen/node-connect require env ALIEN_NODE_COOKIE (shared secret, 16..256 bytes)\n"
    ),
    sexp(al_sym("data"), "acr_d_node_msg_net_err", "string", "ACR node network error\n"),
    sexp(
      al_sym("data"),
      "acr_d_node_msg_no_peer",
      "string",
      "send: no node-connect connection to the destination node\n"
    ),
    sexp(
      al_sym("data"),
      "acr_d_node_msg_send_err",
      "string",
      "send: remote node connection failed or stayed full for 1 s (dropped; node-connect again)\n"
    ),
    sexp(
      al_sym("data"),
      "acr_d_node_msg_bind_err",
      "string",
      "node-listen: cannot bind or listen on the node port (address already in use?)\n"
    ),
    sexp(
      al_sym("data"),
      "acr_d_node_msg_host",
      "string",
      "node-connect: host must be a dotted-quad IPv4 address or localhost\n"
    ),
    sexp(
      al_sym("data"),
      "acr_d_node_msg_auth",
      "string",
      "node-connect: peer failed ALIEN_NODE_COOKIE authentication (wrong cookie, or not an Alien node)\n"
    ),
    sexp(
      al_sym("data"),
      "acr_d_node_msg_nc_cap",
      "string",
      "node-connect: listener closed or refused the connection (listener at capacity, or not an Alien node); retry later\n"
    ),
    sexp(
      al_sym("data"),
      "acr_d_node_msg_nc_to",
      "string",
      "node-connect: timed out waiting for the listener's handshake greeting (not an Alien node, or listener overloaded)\n"
    ),
    sexp(
      al_sym("data"),
      "acr_d_node_msg_nc_sh",
      "string",
      "node-connect: truncated handshake greeting (listener closed the connection or timed out mid-greeting; not an Alien node?)\n"
    ),
    sexp(
      al_sym("data"),
      "acr_d_node_msg_nc_rst",
      "string",
      "node-connect: network error during the handshake (connection reset)\n"
    ),
    sexp(
      al_sym("data"),
      "acr_d_node_msg_nc_conn",
      "string",
      "node-connect: cannot reach the listener (connection refused, unreachable, or 10 s connect timeout)\n"
    ),
    sexp(
      al_sym("data"),
      "acr_d_node_msg_clone_err",
      "string",
      "ACR node thread creation error\n"
    ),
    sexp(
      al_sym("data"),
      "acr_d_node_msg_relisten",
      "string",
      "node-listen: this node is already listening (a repeat call needs the same node-id and port 0 or the bound port)\n"
    ),
    sexp(
      al_sym("data"),
      "acr_d_node_msg_id0",
      "string",
      "node-listen/node-connect: node ids 0 (the local alias of pids minted before node-listen) and 4294967295 (unroutable remote pids) are reserved; use 1..4294967294\n"
    ),
    sexp(
      al_sym("data"),
      "acr_d_node_magic",
      "raw",
      sexp(
        int64_t{65},
        int64_t{76},
        int64_t{78},
        int64_t{79},
        int64_t{68},
        int64_t{69},
        int64_t{48},
        int64_t{50}
      )
    ),
    sexp(
      al_sym("data"),
      "acr_d_node_lbl_c",
      "raw",
      sexp(
        int64_t{65},
        int64_t{76},
        int64_t{78},
        int64_t{79},
        int64_t{68},
        int64_t{69},
        int64_t{45},
        int64_t{67}
      )
    ),
    sexp(
      al_sym("data"),
      "acr_d_node_lbl_s",
      "raw",
      sexp(
        int64_t{65},
        int64_t{76},
        int64_t{78},
        int64_t{79},
        int64_t{68},
        int64_t{69},
        int64_t{45},
        int64_t{83}
      )
    )
  );
}

/// Emit node backoff, peer locking, deadline transfers and the client handshake.
// local
[[nodiscard]] AlVal xa_acr_reactor_node_hs_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_node_backoff",
      sexp(sexp(al_sym("wake_ns"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("act"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122888})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("act"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("ts"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))),
            sexp(al_sym("store"), al_sym("i64"), al_sym("ts"), int64_t{0}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("ts"), int64_t{8}, int64_t{50000}),
            sexp(
              al_sym("sys-void"),
              al_sym("nanosleep"),
              sexp(al_sym("ptr->i64"), al_sym("ts")),
              int64_t{0}
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("w"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122896})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("sched_rsp"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{40})
            ),
            sexp(
              al_sym("sched_tc"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{48})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122928})),
            int64_t{0},
            int64_t{2}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122936})),
            int64_t{0},
            al_sym("wake_ns")
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_ctx_switch",
            sexp(al_sym("+"), al_sym("act"), int64_t{24}),
            al_sym("sched_rsp"),
            al_sym("sched_tc")
          ),
          sexp(al_sym("call-void"), "rt_acr_finish_handoff")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_node_lock_peer",
      sexp(sexp(al_sym("peer"), al_sym("i64")), sexp(al_sym("dl_ns"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("+"), al_sym("peer"), int64_t{16}))),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("lk")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
              sexp(
                al_sym("cas"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("lk")),
                int64_t{0},
                int64_t{0},
                int64_t{1}
              ),
              sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("ret"), int64_t{0}))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("now"), int64_t{0}),
                sexp(al_sym(">="), al_sym("now"), al_sym("dl_ns"))
              ),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("call-void"),
              "rt_acr_node_backoff",
              sexp(al_sym("+"), al_sym("now"), int64_t{50000})
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{-1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_node_wait_dl",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("events"), al_sym("i64")),
        sexp(al_sym("dl_ns"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("now"), int64_t{0}),
            sexp(al_sym(">="), al_sym("now"), al_sym("dl_ns"))
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("wms"),
              al_sym("i64"),
              sexp(
                al_sym("sdiv"),
                sexp(al_sym("+"), sexp(al_sym("-"), al_sym("dl_ns"), al_sym("now")), int64_t{999999}),
                int64_t{1000000}
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_acr_reactor_wait_fd",
            al_sym("fd"),
            al_sym("events"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("wms"), int64_t{1}),
              int64_t{1},
              al_sym("wms")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_node_xfer",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("is_write"), al_sym("i64")),
        sexp(al_sym("dl_ns"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("off"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("rc"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("off"), al_sym("n")),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("is_write"), int64_t{0}),
            sexp(
              al_sym("set!"),
              al_sym("rc"),
              sexp(
                al_sym("sys"),
                al_sym("sendto"),
                al_sym("fd"),
                sexp(al_sym("+"), al_sym("buf"), al_sym("off")),
                sexp(al_sym("-"), al_sym("n"), al_sym("off")),
                int64_t{16448},
                int64_t{0},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("rc"),
              sexp(
                al_sym("sys"),
                al_sym("recvfrom"),
                al_sym("fd"),
                sexp(al_sym("+"), al_sym("buf"), al_sym("off")),
                sexp(al_sym("-"), al_sym("n"), al_sym("off")),
                int64_t{64},
                int64_t{0},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("rc"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("rc"), int64_t{-4}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
                  sexp(al_sym("ret"), al_sym("off"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("rc"), int64_t{-11}),
                  sexp(al_sym("ret"), al_sym("off"), al_sym("rc"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("wr"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_acr_node_wait_dl",
                        al_sym("fd"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("is_write"), int64_t{0}),
                          int64_t{4},
                          int64_t{1}
                        ),
                        al_sym("dl_ns")
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("wr"), int64_t{0}),
                    sexp(al_sym("ret"), al_sym("off"), int64_t{-11})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("wr"), int64_t{0}),
                    sexp(al_sym("ret"), al_sym("off"), al_sym("wr"))
                  )
                )
              )
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("off"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_node_client_hs",
      sexp(sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("ck_p"), al_sym("i64")), sexp(al_sym("ck_l"), al_sym("i64"))),
        sexp(al_sym("call"), "rt_w2p_cookie_get"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ck_p"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sbuf"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{40}))
          ),
          sexp(al_sym("ns_p"), al_sym("i64"), sexp(al_sym("+"), al_sym("sbuf"), int64_t{8})),
          sexp(
            al_sym("cbuf"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{64}))
          ),
          sexp(al_sym("cmac_p"), al_sym("i64"), sexp(al_sym("+"), al_sym("cbuf"), int64_t{32})),
          sexp(
            al_sym("smac_rx"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{32}))
          ),
          sexp(
            al_sym("smac_exp"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{32}))
          ),
          sexp(al_sym("now1"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("now1"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{5})
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("g1"), al_sym("i64")), sexp(al_sym("s1"), al_sym("i64"))),
          sexp(
            al_sym("call"),
            "rt_acr_node_xfer",
            al_sym("fd"),
            al_sym("sbuf"),
            int64_t{40},
            int64_t{0},
            sexp(al_sym("+"), al_sym("now1"), int64_t{5000000000LL})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("s1"), int64_t{1}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("g1"), int64_t{0}),
                sexp(al_sym("ret"), int64_t{4})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("s1"), int64_t{0}),
                sexp(al_sym("ret"), int64_t{2})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("s1"), int64_t{-11}),
                sexp(al_sym("ret"), int64_t{3})
              ),
              sexp(al_sym("ret"), int64_t{5})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sbuf")),
              int64_t{0}
            ),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_node_magic"))
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("sys"), al_sym("getrandom"), al_sym("cbuf"), int64_t{32}, int64_t{0}),
            int64_t{32}
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_w2p_mac",
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_node_lbl_c")),
              al_sym("ns_p"),
              al_sym("cbuf"),
              al_sym("cmac_p")
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("now2"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("now2"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{5})
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("g2"), al_sym("i64")), sexp(al_sym("s2"), al_sym("i64"))),
            sexp(
              al_sym("call"),
              "rt_acr_node_xfer",
              al_sym("fd"),
              al_sym("cbuf"),
              int64_t{64},
              int64_t{1},
              sexp(al_sym("+"), al_sym("now2"), int64_t{5000000000LL})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("s2"), int64_t{1}),
              sexp(al_sym("ret"), int64_t{5})
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("now3"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("now3"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{5})
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("g3"), al_sym("i64")), sexp(al_sym("s3"), al_sym("i64"))),
            sexp(
              al_sym("call"),
              "rt_acr_node_xfer",
              al_sym("fd"),
              al_sym("smac_rx"),
              int64_t{32},
              int64_t{0},
              sexp(al_sym("+"), al_sym("now3"), int64_t{5000000000LL})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("s3"), int64_t{1}),
              sexp(
                al_sym("ret"),
                sexp(al_sym("if"), sexp(al_sym(">"), al_sym("g3"), int64_t{0}), int64_t{2}, int64_t{0})
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_w2p_mac",
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_node_lbl_s")),
              al_sym("cbuf"),
              al_sym("ns_p"),
              al_sym("smac_exp")
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("call"), "rt_w2p_ct_eq", al_sym("smac_exp"), al_sym("smac_rx"), int64_t{32}),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    )
  );
}

/// Emit node dialing, peer lookup and fd drop.
// local
[[nodiscard]] AlVal xa_acr_reactor_node_dial_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_node_dial",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("ip"), al_sym("i64")),
        sexp(al_sym("pi"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("one"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8})),
          sexp(al_sym("sa"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("one"),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i32"), int64_t{1})
        ),
        sexp(
          al_sym("sys-void"),
          al_sym("setsockopt"),
          al_sym("fd"),
          int64_t{6},
          int64_t{1},
          sexp(al_sym("ptr->i64"), al_sym("one")),
          int64_t{4}
        ),
        sexp(
          al_sym("memset"),
          al_sym("sa"),
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
          int64_t{16}
        ),
        sexp(
          al_sym("store"),
          al_sym("i16"),
          al_sym("sa"),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i16"), int64_t{2})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("sa"),
          int64_t{2},
          sexp(al_sym("trunc"), al_sym("i8"), sexp(al_sym("shr"), al_sym("pi"), int64_t{8}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("sa"),
          int64_t{3},
          sexp(al_sym("trunc"), al_sym("i8"), al_sym("pi"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("sa"),
          int64_t{4},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("ip"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("connect"),
                al_sym("fd"),
                sexp(al_sym("ptr->i64"), al_sym("sa")),
                int64_t{16}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("rc"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("rc"), int64_t{-115}),
                  sexp(al_sym("!="), al_sym("rc"), int64_t{-114}),
                  sexp(al_sym("!="), al_sym("rc"), int64_t{-4})
                ),
                sexp(al_sym("ret"), int64_t{6})
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("now"), int64_t{0}),
                  sexp(al_sym("ret"), int64_t{6})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("call"),
                      "rt_acr_connect_wait",
                      al_sym("fd"),
                      int64_t{10000},
                      sexp(al_sym("+"), al_sym("now"), int64_t{10000000000LL})
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{6})
                )
              )
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_acr_node_client_hs", al_sym("fd"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_node_peer_get",
      sexp(sexp(al_sym("ni"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("plk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_peer_lock")),
          sexp(al_sym("bkt"), al_sym("i64"), sexp(al_sym("and"), al_sym("ni"), int64_t{255})),
          sexp(al_sym("bkts_i"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_peer_buckets")),
          sexp(al_sym("peer"), al_sym("i64"), int64_t{0})
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("plk")),
        sexp(al_sym("call-void"), "rt_w2p_tc_lock_set", int64_t{64}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cur"),
              al_sym("i64"),
              sexp(
                al_sym("loadx"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("bkts_i")),
                al_sym("bkt"),
                int64_t{8},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0}),
                al_sym("ni")
              ),
              sexp(al_sym("break"))
            ),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cur")),
                int64_t{24}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("peer"), al_sym("cur")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("new_p"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_perm_alloc_try", int64_t{48})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("new_p"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("np"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("new_p")))),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("np"), int64_t{0}, al_sym("ni")),
                  sexp(al_sym("store-rel"), al_sym("i64"), al_sym("np"), int64_t{8}, int64_t{-1}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("np"), int64_t{16}, int64_t{0}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("np"),
                    int64_t{24},
                    sexp(
                      al_sym("loadx"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("bkts_i")),
                      al_sym("bkt"),
                      int64_t{8},
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("store-rel"), al_sym("i64"), al_sym("np"), int64_t{32}, int64_t{0}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("np"), int64_t{40}, int64_t{0}),
                  sexp(
                    al_sym("storex"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("bkts_i")),
                    al_sym("bkt"),
                    int64_t{8},
                    int64_t{0},
                    al_sym("new_p")
                  ),
                  sexp(al_sym("set!"), al_sym("peer"), al_sym("new_p"))
                )
              )
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_w2p_tc_lock_clr", int64_t{64}),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("plk")),
        sexp(al_sym("ret"), al_sym("peer"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_node_drop_fd_locked",
      sexp(sexp(al_sym("peer"), al_sym("i64")), sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("call-void"), "rt_acr_reactor_del_fd", al_sym("fd"), int64_t{0}),
      sexp(al_sym("sys-void"), al_sym("shutdown"), al_sym("fd"), int64_t{2}),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("peer")),
        int64_t{8},
        int64_t{-1}
      )
    )
  );
}

/// Emit frame writes and remote sends.
// local
[[nodiscard]] AlVal xa_acr_reactor_node_send_routines() {
  return sexp(sexp(al_sym("routine"), "rt_acr_node_write_frame", sexp(
    sexp(al_sym("peer"), al_sym("i64")),
    sexp(al_sym("hdr"), al_sym("i64")),
    sexp(al_sym("enc"), al_sym("i64")),
    sexp(al_sym("plen"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("i64")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("mh"),
        al_sym("i64"),
        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{56}))
      ),
      sexp(
        al_sym("iov"),
        al_sym("i64"),
        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{32}))
      ),
      sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("+"), al_sym("peer"), int64_t{16})),
      sexp(al_sym("total"), al_sym("i64"), sexp(al_sym("+"), al_sym("plen"), int64_t{12})),
      sexp(al_sym("dl"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("off"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("got"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("fd"), al_sym("i64"), int64_t{-1})
    ),
    sexp(
      al_sym("memset"),
      sexp(al_sym("i64->ptr"), al_sym("mh")),
      sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
      int64_t{56}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("mh")),
      int64_t{16},
      al_sym("iov")
    ),
    sexp(
      al_sym("while"),
      sexp(al_sym("=="), al_sym("got"), int64_t{0}),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("lk")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
          sexp(
            al_sym("cas"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("lk")),
            int64_t{0},
            int64_t{0},
            int64_t{1}
          ),
          sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("set!"), al_sym("got"), int64_t{1}))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("got"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("now"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("dl"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("dl"), sexp(al_sym("+"), al_sym("now"), int64_t{999999999}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("now"), al_sym("dl")),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_node_backoff",
            sexp(al_sym("+"), al_sym("now"), int64_t{50000})
          )
        )
      )
    ),
    sexp(
      al_sym("set!"),
      al_sym("fd"),
      sexp(
        al_sym("load-acq"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("peer")),
        int64_t{8}
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("while"),
      sexp(al_sym("=="), int64_t{1}, int64_t{1}),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("off"), int64_t{12}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("iov")),
            int64_t{0},
            sexp(al_sym("+"), al_sym("hdr"), al_sym("off"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("iov")),
            int64_t{8},
            sexp(al_sym("-"), int64_t{12}, al_sym("off"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("iov")),
            int64_t{16},
            sexp(al_sym("+"), al_sym("enc"), int64_t{24})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("iov")),
            int64_t{24},
            al_sym("plen")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("mh")),
            int64_t{24},
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("plen"), int64_t{0}),
              int64_t{2},
              int64_t{1}
            )
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("iov")),
            int64_t{0},
            sexp(al_sym("+"), sexp(al_sym("+"), al_sym("enc"), int64_t{12}), al_sym("off"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("iov")),
            int64_t{8},
            sexp(al_sym("-"), al_sym("total"), al_sym("off"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("mh")),
            int64_t{24},
            int64_t{1}
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("rc"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_sys_sendmsg", al_sym("fd"), al_sym("mh"), int64_t{16448})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("rc"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc"))),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("off"), al_sym("total")),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                sexp(al_sym("ret"), int64_t{0})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("rc"), int64_t{-4}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rc"), int64_t{-11}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("dl"), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("now0"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
                      sexp(
                        al_sym("set!"),
                        al_sym("dl"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("<"), al_sym("now0"), int64_t{0}),
                          int64_t{1},
                          sexp(al_sym("+"), al_sym("now0"), int64_t{999999999})
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym(">"),
                      sexp(al_sym("call"), "rt_acr_node_wait_dl", al_sym("fd"), int64_t{4}, al_sym("dl")),
                      int64_t{0}
                    ),
                    sexp(al_sym("continue"))
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("pnid"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("peer")),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("cgen"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("peer")),
                      int64_t{32}
                    )
                  )
                ),
                sexp(al_sym("call-void"), "rt_acr_node_drop_fd_locked", al_sym("peer"), al_sym("fd")),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                sexp(al_sym("call-void"), "rt_acr_rmon_flush_node_gen", al_sym("pnid"), al_sym("cgen")),
                sexp(al_sym("ret"), int64_t{1})
              )
            )
          )
        )
      )
    ),
    sexp(al_sym("ret"), int64_t{1})
  )), sexp(
    al_sym("routine"),
    "rt_acr_node_send_remote",
    sexp(
      sexp(al_sym("raw_pid"), al_sym("i64")),
      sexp(al_sym("dst_node"), al_sym("i64")),
      sexp(al_sym("msg"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("peer"),
          al_sym("i64"),
          sexp(al_sym("call"), "rt_w2p_peer_lookup", al_sym("dst_node"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("peer"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("call-void"),
            "rt_fatal_str",
            sexp(al_sym("data"), "acr_d_node_msg_no_peer")
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(al_sym("call-void"), "rt_acr_reactor_ensure"),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("enc"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_wire_encode", al_sym("msg"), int64_t{1})
          ),
          sexp(
            al_sym("plen"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("enc")),
                int64_t{16}
              ),
              int64_t{4294967295LL}
            )
          ),
          sexp(
            al_sym("hdr"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          sexp(al_sym("i64->ptr"), al_sym("hdr")),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("plen"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("hdr")),
          int64_t{4},
          al_sym("raw_pid")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("st"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_node_write_frame",
                al_sym("peer"),
                al_sym("hdr"),
                al_sym("enc"),
                al_sym("plen")
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("enc")),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("st"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_fatal_str",
                sexp(al_sym("data"), "acr_d_node_msg_send_err")
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(al_sym("ret"), al_sym("msg"))
        )
      )
    )
  ));
}

/// Emit monitor requests, deadline reads, control writes and control job allocation.
// local
[[nodiscard]] AlVal xa_acr_reactor_node_ctrl_io_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_node_send_mon_req",
      sexp(
        sexp(al_sym("raw_pid"), al_sym("i64")),
        sexp(al_sym("dst_node"), al_sym("i64")),
        sexp(al_sym("peer"), al_sym("i64")),
        sexp(al_sym("my_node"), al_sym("i64")),
        sexp(al_sym("my_lid"), al_sym("i64")),
        sexp(al_sym("ref"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("now0"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("now0"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("dl"), al_sym("i64"), sexp(al_sym("+"), al_sym("now0"), int64_t{999999999})),
            sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("+"), al_sym("peer"), int64_t{16}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_acr_node_lock_peer", al_sym("peer"), al_sym("dl")),
              int64_t{0}
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("fd"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("peer")),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("cgen"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("peer")),
                  int64_t{32}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
                sexp(al_sym("<="), al_sym("cgen"), int64_t{0})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("call"),
                  "rt_acr_rmon_add",
                  al_sym("ref"),
                  al_sym("my_node"),
                  al_sym("my_lid"),
                  al_sym("raw_pid"),
                  al_sym("dst_node"),
                  al_sym("cgen")
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                sexp(al_sym("ret"), int64_t{-1})
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cbuf"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{48}))
                ),
                sexp(
                  al_sym("mh"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{56}))
                ),
                sexp(
                  al_sym("iov"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
                ),
                sexp(al_sym("off"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("cbuf")),
                int64_t{0},
                sexp(al_sym("trunc"), al_sym("i32"), int64_t{2147483649LL})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cbuf")),
                int64_t{4},
                al_sym("raw_pid")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cbuf")),
                int64_t{12},
                al_sym("my_node")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cbuf")),
                int64_t{20},
                al_sym("my_lid")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cbuf")),
                int64_t{28},
                al_sym("ref")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cbuf")),
                int64_t{36},
                int64_t{0}
              ),
              sexp(
                al_sym("memset"),
                sexp(al_sym("i64->ptr"), al_sym("mh")),
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
                int64_t{56}
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("mh")),
                int64_t{16},
                al_sym("iov")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("mh")),
                int64_t{24},
                int64_t{1}
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("off"), int64_t{44}),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("iov")),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("cbuf"), al_sym("off"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("iov")),
                  int64_t{8},
                  sexp(al_sym("-"), int64_t{44}, al_sym("off"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("rc"),
                      al_sym("i64"),
                      sexp(al_sym("call"), "rt_acr_sys_sendmsg", al_sym("fd"), al_sym("mh"), int64_t{16448})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("rc"), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc"))),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("rc"), int64_t{-4}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("rc"), int64_t{-11}),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym(">"),
                              sexp(al_sym("call"), "rt_acr_node_wait_dl", al_sym("fd"), int64_t{4}, al_sym("dl")),
                              int64_t{0}
                            ),
                            sexp(al_sym("continue"))
                          )
                        ),
                        sexp(al_sym("call-void"), "rt_acr_node_drop_fd_locked", al_sym("peer"), al_sym("fd")),
                        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                        sexp(
                          al_sym("call-void"),
                          "rt_acr_rmon_flush_node_gen",
                          al_sym("dst_node"),
                          al_sym("cgen")
                        ),
                        sexp(al_sym("ret"), int64_t{2})
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
              sexp(al_sym("ret"), int64_t{1})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_node_read_exact_dl",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("timeout_ns"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("now0"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("now0"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("dl"),
              al_sym("i64"),
              sexp(al_sym("+"), al_sym("now0"), al_sym("timeout_ns"))
            ),
            sexp(al_sym("off"), al_sym("i64"), int64_t{0}),
            sexp(
              al_sym("pfd_i"),
              al_sym("i64"),
              sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
            ),
            sexp(
              al_sym("ts_i"),
              al_sym("i64"),
              sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("off"), al_sym("n")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("rc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sys"),
                    al_sym("recvfrom"),
                    al_sym("fd"),
                    sexp(al_sym("+"), al_sym("buf"), al_sym("off")),
                    sexp(al_sym("-"), al_sym("n"), al_sym("off")),
                    int64_t{64},
                    int64_t{0},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("rc"), int64_t{0}),
                sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc"))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("rc"), int64_t{-4}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
                        sexp(al_sym("!="), al_sym("rc"), int64_t{-11})
                      ),
                      sexp(al_sym("ret"), int64_t{0})
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("<"), al_sym("now"), int64_t{0}),
                          sexp(al_sym(">="), al_sym("now"), al_sym("dl"))
                        ),
                        sexp(al_sym("ret"), int64_t{0})
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("dl"), al_sym("now")))),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("ts_i")),
                          int64_t{0},
                          sexp(al_sym("udiv"), al_sym("rem"), int64_t{1000000000})
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("ts_i")),
                          int64_t{8},
                          sexp(al_sym("urem"), al_sym("rem"), int64_t{1000000000})
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), al_sym("pfd_i")),
                          int64_t{0},
                          sexp(al_sym("trunc"), al_sym("i32"), al_sym("fd"))
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i16"),
                          sexp(al_sym("i64->ptr"), al_sym("pfd_i")),
                          int64_t{4},
                          sexp(al_sym("trunc"), al_sym("i16"), int64_t{1})
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i16"),
                          sexp(al_sym("i64->ptr"), al_sym("pfd_i")),
                          int64_t{6},
                          sexp(al_sym("trunc"), al_sym("i16"), int64_t{0})
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("prc"),
                              al_sym("i64"),
                              sexp(
                                al_sym("sys"),
                                al_sym("ppoll"),
                                al_sym("pfd_i"),
                                int64_t{1},
                                al_sym("ts_i"),
                                int64_t{0},
                                int64_t{8}
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("prc"), int64_t{-4}),
                            sexp(al_sym("continue"))
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("<="), al_sym("prc"), int64_t{0}),
                            sexp(al_sym("ret"), int64_t{0})
                          )
                        )
                      )
                    )
                  )
                )
              )
            )
          ),
          sexp(al_sym("ret"), int64_t{1})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_ctrl_write_exact",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("dl_ns"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("off"), al_sym("i64"), int64_t{0}),
          sexp(
            al_sym("pfd_i"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
          ),
          sexp(
            al_sym("ts_i"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("off"), al_sym("n")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("sendto"),
                  al_sym("fd"),
                  sexp(al_sym("+"), al_sym("buf"), al_sym("off")),
                  sexp(al_sym("-"), al_sym("n"), al_sym("off")),
                  int64_t{16448},
                  int64_t{0},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc"))),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("rc"), int64_t{-4}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("rc"), int64_t{-11}),
                    sexp(al_sym("ret"), int64_t{-1})
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("<"), al_sym("now"), int64_t{0}),
                        sexp(al_sym(">="), al_sym("now"), al_sym("dl_ns"))
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">"), al_sym("off"), int64_t{0}),
                          int64_t{-1},
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("dl_ns"), al_sym("now")))),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ts_i")),
                        int64_t{0},
                        sexp(al_sym("udiv"), al_sym("rem"), int64_t{1000000000})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ts_i")),
                        int64_t{8},
                        sexp(al_sym("urem"), al_sym("rem"), int64_t{1000000000})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i32"),
                        sexp(al_sym("i64->ptr"), al_sym("pfd_i")),
                        int64_t{0},
                        sexp(al_sym("trunc"), al_sym("i32"), al_sym("fd"))
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i16"),
                        sexp(al_sym("i64->ptr"), al_sym("pfd_i")),
                        int64_t{4},
                        sexp(al_sym("trunc"), al_sym("i16"), int64_t{4})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i16"),
                        sexp(al_sym("i64->ptr"), al_sym("pfd_i")),
                        int64_t{6},
                        sexp(al_sym("trunc"), al_sym("i16"), int64_t{0})
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("prc"),
                            al_sym("i64"),
                            sexp(
                              al_sym("sys"),
                              al_sym("ppoll"),
                              al_sym("pfd_i"),
                              int64_t{1},
                              al_sym("ts_i"),
                              int64_t{0},
                              int64_t{8}
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("prc"), int64_t{-4}),
                          sexp(al_sym("continue"))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("prc"), int64_t{0}),
                          sexp(
                            al_sym("ret"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym(">"), al_sym("off"), int64_t{0}),
                              int64_t{-1},
                              int64_t{0}
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("<"), al_sym("prc"), int64_t{0}),
                          sexp(al_sym("ret"), int64_t{-1})
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("rev"),
                              al_sym("i64"),
                              sexp(
                                al_sym("and"),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(al_sym("load"), al_sym("i16"), sexp(al_sym("i64->ptr"), al_sym("pfd_i")), int64_t{6})
                                ),
                                int64_t{65535}
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rev"), int64_t{56}), int64_t{0}),
                            sexp(al_sym("ret"), int64_t{-1})
                          )
                        )
                      )
                    )
                  )
                )
              )
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_ctrl_alloc",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_ctrl_fl_lock")),
          sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_ctrl_fl_head")),
          sexp(al_sym("n"), al_sym("i64"), int64_t{0})
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("set!"),
          al_sym("n"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fl")), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("fl")),
            int64_t{0},
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("n")), int64_t{0})
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("set!"),
            al_sym("n"),
            sexp(al_sym("call"), "rt_perm_alloc_try", int64_t{64})
          )
        ),
        sexp(al_sym("ret"), al_sym("n"))
      )
    )
  );
}

/// Emit control job release and the control worker thread.
// local
[[nodiscard]] AlVal xa_acr_reactor_node_ctrl_worker_routines() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_ctrl_free",
    sexp(sexp(al_sym("job"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(al_sym("if"), sexp(al_sym("=="), al_sym("job"), int64_t{0}), sexp(al_sym("ret"))),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_ctrl_fl_lock")),
        sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_ctrl_fl_head"))
      ),
      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{0},
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fl")), int64_t{0})
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("fl")),
        int64_t{0},
        al_sym("job")
      ),
      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
    )
  ), sexp(al_sym("routine"), "rt_acr_ctrl_worker_entry", sexp(sexp(al_sym("unused"), al_sym("i64"))), al_sym("->"), nullptr, sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let"), sexp(
    sexp(al_sym("qlk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_ctrl_q_lock")),
    sexp(al_sym("qhd"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_ctrl_q_head")),
    sexp(al_sym("qtl"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_ctrl_q_tail")),
    sexp(al_sym("qft"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_ctrl_q_futex")),
    sexp(al_sym("qln"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_ctrl_q_len")),
    sexp(
      al_sym("fbuf"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{48}))
    )
  ), sexp(al_sym("while"), sexp(al_sym("=="), int64_t{1}, int64_t{1}), sexp(al_sym("let"), sexp(
    sexp(al_sym("job"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("seq"), al_sym("i64"), int64_t{0})
  ), sexp(al_sym("call-void"), "rt_spin_lock", al_sym("qlk")), sexp(
    al_sym("set!"),
    al_sym("job"),
    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("qhd")), int64_t{0})
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), al_sym("job"), int64_t{0}),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("nxt"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("job")), int64_t{0})
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("job")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("qhd")),
        int64_t{0},
        al_sym("nxt")
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("nxt"), int64_t{0}),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("qtl")),
          int64_t{0},
          int64_t{0}
        )
      ),
      sexp(
        al_sym("xadd"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("qln")),
        int64_t{0},
        int64_t{-1}
      )
    ),
    sexp(
      al_sym("set!"),
      al_sym("seq"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("qft")), int64_t{0})
    )
  ), sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("qlk")), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("job"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("acr-lib"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_lib_stopping")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(al_sym("break"))
          )
        )
      ),
      sexp(
        al_sym("sys-void"),
        al_sym("futex"),
        al_sym("qft"),
        int64_t{128},
        al_sym("seq"),
        int64_t{0},
        int64_t{0},
        int64_t{0}
      ),
      sexp(al_sym("continue"))
    )
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("jp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("job"))),
      sexp(
        al_sym("kind"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), al_sym("jp"), int64_t{8})
      ),
      sexp(
        al_sym("a0"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), al_sym("jp"), int64_t{16})
      ),
      sexp(
        al_sym("a1"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), al_sym("jp"), int64_t{24})
      ),
      sexp(
        al_sym("a2"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), al_sym("jp"), int64_t{32})
      ),
      sexp(
        al_sym("a3"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), al_sym("jp"), int64_t{40})
      ),
      sexp(
        al_sym("a4"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), al_sym("jp"), int64_t{48})
      ),
      sexp(
        al_sym("a5"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), al_sym("jp"), int64_t{56})
      )
    ),
    sexp(al_sym("call-void"), "rt_acr_ctrl_free", al_sym("job")),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("kind"), int64_t{1}),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("a0"), int64_t{0}),
            sexp(al_sym(">="), al_sym("now"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("dl"), al_sym("i64"), sexp(al_sym("+"), al_sym("now"), int64_t{250000000}))),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("fbuf")),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i32"), int64_t{2147483650LL})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("fbuf")),
              int64_t{4},
              al_sym("a1")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("fbuf")),
              int64_t{12},
              al_sym("a2")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("fbuf")),
              int64_t{20},
              al_sym("a3")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("fbuf")),
              int64_t{28},
              al_sym("a4")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("fbuf")),
              int64_t{36},
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_spin_lock", al_sym("a0")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cfd"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("a0")),
                    int64_t{8}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("cfd"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("<="),
                    sexp(
                      al_sym("call"),
                      "rt_acr_ctrl_write_exact",
                      al_sym("cfd"),
                      al_sym("fbuf"),
                      int64_t{44},
                      al_sym("dl")
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("sys-void"), al_sym("shutdown"), al_sym("cfd"), int64_t{2})
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("a0"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("a0"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_acr_conn_release", al_sym("a0"))
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("kind"), int64_t{2}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("peer"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w2p_peer_lookup", al_sym("a0"))
          ),
          sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("peer"), int64_t{0}),
            sexp(al_sym(">="), al_sym("now"), int64_t{0}),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("peer")),
                int64_t{32}
              ),
              al_sym("a5")
            ),
            sexp(
              al_sym(">="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("peer")),
                int64_t{8}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("dl"), al_sym("i64"), sexp(al_sym("+"), al_sym("now"), int64_t{250000000}))),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("fbuf")),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i32"), int64_t{2147483651LL})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("fbuf")),
              int64_t{4},
              al_sym("a1")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("fbuf")),
              int64_t{12},
              al_sym("a4")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("fbuf")),
              int64_t{20},
              al_sym("a2")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("fbuf")),
              int64_t{28},
              al_sym("a3")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("fbuf")),
              int64_t{36},
              int64_t{0}
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("call"), "rt_acr_node_lock_peer", al_sym("peer"), al_sym("dl")),
                int64_t{0}
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("pfd"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("peer")),
                      int64_t{8}
                    )
                  ),
                  sexp(
                    al_sym("pgen"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("peer")),
                      int64_t{32}
                    )
                  ),
                  sexp(al_sym("dropped"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">="), al_sym("pfd"), int64_t{0}),
                    sexp(al_sym("=="), al_sym("pgen"), al_sym("a5"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("<"),
                      sexp(
                        al_sym("call"),
                        "rt_acr_ctrl_write_exact",
                        al_sym("pfd"),
                        al_sym("fbuf"),
                        int64_t{44},
                        al_sym("dl")
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_acr_node_drop_fd_locked", al_sym("peer"), al_sym("pfd")),
                      sexp(al_sym("set!"), al_sym("dropped"), int64_t{1})
                    )
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_spin_unlock",
                  sexp(al_sym("+"), al_sym("peer"), int64_t{16})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("dropped"), int64_t{0}),
                  sexp(al_sym("call-void"), "rt_acr_rmon_flush_node_gen", al_sym("a0"), al_sym("a5"))
                )
              )
            )
          )
        )
      )
    )
  ))))));
}

/// Emit control worker startup, job submission and async down/demonitor sends.
// local
[[nodiscard]] AlVal xa_acr_reactor_node_ctrl_submit_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_ctrl_ensure",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_ctrl_inited")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_ctrl_init_lock"))),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_ctrl_inited")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("impl"),
          sexp(
            al_sym("apple"),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("tc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w2p_alloc_thread_tc",
                    int64_t{0},
                    int64_t{3},
                    int64_t{0},
                    int64_t{0},
                    int64_t{0},
                    int64_t{0},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("tid_out"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                  sexp(al_sym("ret"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("<"),
                  sexp(
                    al_sym("call"),
                    "rt_pal_thread_spawn_tc",
                    sexp(al_sym("sym-addr"), "rt_acr_ctrl_worker_entry"),
                    int64_t{0},
                    al_sym("tc"),
                    al_sym("tid_out")
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
                  sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                  sexp(al_sym("ret"))
                )
              )
            )
          ),
          sexp(
            al_sym("android"),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("tc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w2p_alloc_thread_tc",
                    int64_t{0},
                    int64_t{3},
                    int64_t{0},
                    int64_t{0},
                    int64_t{0},
                    int64_t{0},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("tid_out"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                  sexp(al_sym("ret"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("<"),
                  sexp(
                    al_sym("call"),
                    "rt_pal_thread_spawn_tc",
                    sexp(al_sym("sym-addr"), "rt_acr_ctrl_worker_entry"),
                    int64_t{0},
                    al_sym("tc"),
                    al_sym("tid_out")
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
                  sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                  sexp(al_sym("ret"))
                )
              )
            )
          ),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("stk"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sys"),
                    al_sym("mmap"),
                    int64_t{0},
                    int64_t{524288},
                    int64_t{3},
                    int64_t{34},
                    int64_t{-1},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<="), al_sym("stk"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("stk"), int64_t{-4096})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                  sexp(al_sym("ret"))
                )
              ),
              sexp(al_sym("sys-void"), al_sym("mprotect"), al_sym("stk"), int64_t{4096}, int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("tc"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_w2p_alloc_thread_tc",
                      int64_t{0},
                      int64_t{3},
                      int64_t{0},
                      sexp(al_sym("+"), al_sym("stk"), int64_t{65536}),
                      int64_t{0},
                      int64_t{0},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("stk"), int64_t{524288}),
                    sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                    sexp(al_sym("ret"))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("tid"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_clone_thread",
                        sexp(al_sym("sym-addr"), "rt_acr_ctrl_worker_entry"),
                        int64_t{0},
                        sexp(al_sym("+"), al_sym("stk"), int64_t{524272}),
                        al_sym("tc")
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("tid"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
                      sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("stk"), int64_t{524288}),
                      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                      sexp(al_sym("ret"))
                    )
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_ctrl_inited")),
          int64_t{0},
          int64_t{1}
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_ctrl_submit",
      sexp(sexp(al_sym("job"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("job"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(al_sym("call-void"), "rt_acr_ctrl_ensure"),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_ctrl_inited")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("qlk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_ctrl_q_lock")),
          sexp(al_sym("qhd"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_ctrl_q_head")),
          sexp(al_sym("qtl"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_ctrl_q_tail")),
          sexp(al_sym("qft"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_ctrl_q_futex")),
          sexp(al_sym("qln"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_ctrl_q_len"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("job")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("qlk")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym(">="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("qln")), int64_t{0}),
            int64_t{16384}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("qlk")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tl"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("qtl")), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tl"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("qhd")),
                int64_t{0},
                al_sym("job")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("qtl")),
                int64_t{0},
                al_sym("job")
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("tl")),
                int64_t{0},
                al_sym("job")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("qtl")),
                int64_t{0},
                al_sym("job")
              )
            )
          )
        ),
        sexp(
          al_sym("xadd"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("qln")),
          int64_t{0},
          int64_t{1}
        ),
        sexp(
          al_sym("xadd"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("qft")),
          int64_t{0},
          int64_t{1}
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("qlk")),
        sexp(
          al_sym("sys-void"),
          al_sym("futex"),
          al_sym("qft"),
          int64_t{129},
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_node_send_down_async",
      sexp(
        sexp(al_sym("conn"), al_sym("i64")),
        sexp(al_sym("remote_pid"), al_sym("i64")),
        sexp(al_sym("watcher_lid"), al_sym("i64")),
        sexp(al_sym("ref"), al_sym("i64")),
        sexp(al_sym("reason_code"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("job"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_ctrl_alloc"))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("job"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("conn"), int64_t{0}),
              sexp(al_sym("call-void"), "rt_acr_conn_release", al_sym("conn"))
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("jp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("job")))),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{8}, int64_t{1}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{16}, al_sym("conn")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{24}, al_sym("remote_pid")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{32}, al_sym("watcher_lid")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{40}, al_sym("ref")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{48}, al_sym("reason_code")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{56}, int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_acr_ctrl_submit", al_sym("job")),
              int64_t{0}
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_acr_ctrl_free", al_sym("job")),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("conn"), int64_t{0}),
                sexp(al_sym("call-void"), "rt_acr_conn_release", al_sym("conn"))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_node_send_demon_async",
      sexp(
        sexp(al_sym("raw_pid"), al_sym("i64")),
        sexp(al_sym("dst_node"), al_sym("i64")),
        sexp(al_sym("watcher_node"), al_sym("i64")),
        sexp(al_sym("watcher_lid"), al_sym("i64")),
        sexp(al_sym("ref"), al_sym("i64")),
        sexp(al_sym("conn_gen"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("job"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_ctrl_alloc"))),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("job"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("jp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("job")))),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{8}, int64_t{2}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{16}, al_sym("dst_node")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{24}, al_sym("raw_pid")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{32}, al_sym("watcher_lid")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{40}, al_sym("ref")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{48}, al_sym("watcher_node")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{56}, al_sym("conn_gen")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_acr_ctrl_submit", al_sym("job")),
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_acr_ctrl_free", al_sym("job"))
          )
        )
      )
    )
  );
}

/// Emit the peer watch loop and frame header reads.
// local
[[nodiscard]] AlVal xa_acr_reactor_node_watch_routines() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_peer_watch_read_hdr",
    sexp(
      sexp(al_sym("fd"), al_sym("i64")),
      sexp(al_sym("buf"), al_sym("i64")),
      sexp(al_sym("peer"), al_sym("i64")),
      sexp(al_sym("my_gen"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("off"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("dl"), al_sym("i64"), int64_t{0}),
        sexp(
          al_sym("pfd_i"),
          al_sym("i64"),
          sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
        ),
        sexp(
          al_sym("ts_i"),
          al_sym("i64"),
          sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("off"), int64_t{12}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("recvfrom"),
                al_sym("fd"),
                sexp(al_sym("+"), al_sym("buf"), al_sym("off")),
                sexp(al_sym("-"), int64_t{12}, al_sym("off")),
                int64_t{64},
                int64_t{0},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("rc"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("off"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("now0"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("now0"), int64_t{0}),
                    sexp(al_sym("ret"), int64_t{0})
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("dl"),
                    sexp(al_sym("+"), al_sym("now0"), int64_t{5000000000LL})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("rc"), int64_t{-4}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("rc"), int64_t{-11})
                  ),
                  sexp(al_sym("ret"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("off"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("ts_i")),
                      int64_t{0},
                      int64_t{5}
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("ts_i")),
                      int64_t{8},
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("<"), al_sym("now"), int64_t{0}),
                        sexp(al_sym(">="), al_sym("now"), al_sym("dl"))
                      ),
                      sexp(al_sym("ret"), int64_t{0})
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("dl"), al_sym("now")))),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ts_i")),
                        int64_t{0},
                        sexp(al_sym("udiv"), al_sym("rem"), int64_t{1000000000})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ts_i")),
                        int64_t{8},
                        sexp(al_sym("urem"), al_sym("rem"), int64_t{1000000000})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), al_sym("pfd_i")),
                  int64_t{0},
                  sexp(al_sym("trunc"), al_sym("i32"), al_sym("fd"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i16"),
                  sexp(al_sym("i64->ptr"), al_sym("pfd_i")),
                  int64_t{4},
                  sexp(al_sym("trunc"), al_sym("i16"), int64_t{1})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i16"),
                  sexp(al_sym("i64->ptr"), al_sym("pfd_i")),
                  int64_t{6},
                  sexp(al_sym("trunc"), al_sym("i16"), int64_t{0})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("prc"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sys"),
                        al_sym("ppoll"),
                        al_sym("pfd_i"),
                        int64_t{1},
                        al_sym("ts_i"),
                        int64_t{0},
                        int64_t{8}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("prc"), int64_t{-4}),
                    sexp(al_sym("continue"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("prc"), int64_t{0}),
                    sexp(al_sym("ret"), int64_t{0})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("prc"), int64_t{0}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("off"), int64_t{0}),
                      sexp(al_sym("ret"), int64_t{0}),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(
                            al_sym("!="),
                            sexp(
                              al_sym("load-acq"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("peer")),
                              int64_t{8}
                            ),
                            al_sym("fd")
                          ),
                          sexp(
                            al_sym("!="),
                            sexp(
                              al_sym("load-acq"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("peer")),
                              int64_t{32}
                            ),
                            al_sym("my_gen")
                          )
                        ),
                        sexp(al_sym("ret"), int64_t{0})
                      )
                    )
                  )
                )
              )
            )
          )
        )
      ),
      sexp(al_sym("ret"), int64_t{1})
    )
  ), sexp(al_sym("routine"), "rt_acr_peer_watch_loop", sexp(sexp(al_sym("ctx"), al_sym("i64"))), al_sym("->"), nullptr, sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("impl"),
    sexp(al_sym("acr-lib"), sexp(al_sym("call-void"), "rt_acr_lib_thr_forget"))
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("my_fd"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ctx")), int64_t{0})
      ),
      sexp(
        al_sym("peer"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ctx")), int64_t{8})
      ),
      sexp(
        al_sym("peer_nid"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ctx")),
          int64_t{24}
        )
      ),
      sexp(
        al_sym("my_gen"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ctx")),
          int64_t{32}
        )
      ),
      sexp(
        al_sym("hdr_i"),
        al_sym("i64"),
        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
      ),
      sexp(
        al_sym("body_i"),
        al_sym("i64"),
        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{32}))
      )
    ),
    sexp(al_sym("call-void"), "rt_acr_conn_release", al_sym("ctx")),
    sexp(
      al_sym("while"),
      sexp(al_sym("=="), int64_t{1}, int64_t{1}),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_acr_peer_watch_read_hdr",
            al_sym("my_fd"),
            al_sym("hdr_i"),
            al_sym("peer"),
            al_sym("my_gen")
          ),
          int64_t{0}
        ),
        sexp(al_sym("break"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("hp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hdr_i"))),
          sexp(
            al_sym("tag"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("hp"), int64_t{0})
            )
          ),
          sexp(
            al_sym("rpid"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("hp"), int64_t{4})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tag"), int64_t{2147483650LL}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("call"),
                  "rt_acr_node_read_exact_dl",
                  al_sym("my_fd"),
                  al_sym("body_i"),
                  int64_t{32},
                  int64_t{5000000000LL}
                ),
                int64_t{0}
              ),
              sexp(al_sym("break"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("body_i"))),
                sexp(
                  al_sym("ref"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{8})
                ),
                sexp(
                  al_sym("reason"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{16})
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_acr_rmon_handle_down",
                al_sym("peer_nid"),
                al_sym("my_gen"),
                al_sym("ref"),
                al_sym("rpid"),
                al_sym("reason")
              )
            )
          ),
          sexp(al_sym("break"))
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("peer")),
            int64_t{8}
          ),
          al_sym("my_fd")
        ),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("peer")),
            int64_t{32}
          ),
          al_sym("my_gen")
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("locked"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), al_sym("locked"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("call"),
                  "rt_acr_node_lock_peer",
                  al_sym("peer"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("now"), int64_t{0}),
                    int64_t{1},
                    sexp(al_sym("+"), al_sym("now"), int64_t{1000000000})
                  )
                ),
                int64_t{0}
              ),
              sexp(al_sym("set!"), al_sym("locked"), int64_t{1}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("peer")),
                      int64_t{8}
                    ),
                    al_sym("my_fd")
                  ),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("peer")),
                      int64_t{32}
                    ),
                    al_sym("my_gen")
                  )
                ),
                sexp(al_sym("break"))
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("locked"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("peer")),
                    int64_t{8}
                  ),
                  al_sym("my_fd")
                ),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("peer")),
                    int64_t{32}
                  ),
                  al_sym("my_gen")
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_acr_reactor_del_fd", al_sym("my_fd"), int64_t{0}),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("peer")),
                  int64_t{8},
                  int64_t{-1}
                )
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_spin_unlock",
              sexp(al_sym("+"), al_sym("peer"), int64_t{16})
            )
          )
        )
      )
    ),
    sexp(al_sym("sys-void"), al_sym("close"), al_sym("my_fd")),
    sexp(
      al_sym("call-void"),
      "rt_acr_rmon_flush_node_gen",
      al_sym("peer_nid"),
      al_sym("my_gen")
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
        sexp(
          al_sym("sb"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tc")),
            int64_t{584}
          )
        ),
        sexp(
          al_sym("ssz"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tc")),
            int64_t{592}
          )
        ),
        sexp(al_sym("tid"), al_sym("i64"), sexp(al_sym("sys"), al_sym("gettid")))
      ),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("tid"), int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_w2p_dead_push",
              al_sym("sb"),
              al_sym("ssz"),
              al_sym("tc"),
              al_sym("tid")
            )
          )
        ),
        sexp(
          al_sym("android"),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("tid"), int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_w2p_dead_push",
              al_sym("sb"),
              al_sym("ssz"),
              al_sym("tc"),
              al_sym("tid")
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("sb"), int64_t{0}),
              sexp(al_sym(">"), al_sym("tid"), int64_t{0})
            ),
            sexp(
              al_sym("call-void"),
              "rt_w2p_dead_push",
              al_sym("sb"),
              al_sym("ssz"),
              al_sym("tc"),
              al_sym("tid")
            )
          )
        )
      )
    )
  )), sexp(
    al_sym("routine"),
    "rt_acr_node_read_hdr",
    sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("buf"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("off"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("rc"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("off"), int64_t{12}),
        sexp(
          al_sym("set!"),
          al_sym("rc"),
          sexp(
            al_sym("sys"),
            al_sym("read"),
            al_sym("fd"),
            sexp(al_sym("+"), al_sym("buf"), al_sym("off")),
            sexp(al_sym("-"), int64_t{12}, al_sym("off"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("rc"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc"))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("rc"), int64_t{-4}),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), al_sym("rc"), int64_t{-11}),
                sexp(al_sym("!="), al_sym("off"), int64_t{0})
              )
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      ),
      sexp(al_sym("ret"), int64_t{1})
    )
  ));
}

/// Emit the inbound monitor and demonitor control frame handlers, spliced into the frame loop's header scope.
// local
[[nodiscard]] AlVal xa_acr_reactor_node_conn_ctrl_forms() {
  return sexp(
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("plen"), int64_t{2147483649LL}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_acr_node_read_exact_dl",
              al_sym("fd"),
              al_sym("body_i"),
              int64_t{32},
              int64_t{5000000000LL}
            ),
            int64_t{0}
          ),
          sexp(al_sym("break"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("body_i"))),
            sexp(
              al_sym("wn"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{0})
            ),
            sexp(
              al_sym("wl"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{8})
            ),
            sexp(
              al_sym("ref"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{16})
            ),
            sexp(
              al_sym("dst_node"),
              al_sym("i64"),
              sexp(al_sym("shr"), al_sym("dst_pid"), int64_t{32})
            ),
            sexp(
              al_sym("dst_local"),
              al_sym("i64"),
              sexp(al_sym("and"), al_sym("dst_pid"), int64_t{4294967295LL})
            ),
            sexp(
              al_sym("my_node"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("cpn"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("conn")),
                int64_t{24}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("wn"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("wn"), int64_t{4294967295LL}),
              sexp(al_sym("<="), al_sym("wl"), int64_t{0}),
              sexp(al_sym("<="), al_sym("ref"), int64_t{0})
            ),
            sexp(al_sym("break"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("cpn"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("conn")),
              int64_t{24},
              al_sym("wn")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("cpn"), al_sym("wn")),
              sexp(al_sym("break"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("st"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("dst_node"), al_sym("my_node")),
                  sexp(
                    al_sym("call"),
                    "rt_acr_rwatch_attach",
                    al_sym("dst_local"),
                    al_sym("dst_pid"),
                    al_sym("wn"),
                    al_sym("wl"),
                    al_sym("ref"),
                    al_sym("conn")
                  ),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("st"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("xadd"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("conn")),
                  int64_t{16},
                  int64_t{1}
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_node_send_down_async",
                  al_sym("conn"),
                  al_sym("dst_pid"),
                  al_sym("wl"),
                  al_sym("ref"),
                  int64_t{2}
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("st"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("xadd"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("conn")),
                    int64_t{16},
                    int64_t{1}
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_node_send_down_async",
                    al_sym("conn"),
                    al_sym("dst_pid"),
                    al_sym("wl"),
                    al_sym("ref"),
                    int64_t{3}
                  )
                )
              )
            )
          )
        ),
        sexp(al_sym("continue"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("plen"), int64_t{2147483651LL}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_acr_node_read_exact_dl",
              al_sym("fd"),
              al_sym("body_i"),
              int64_t{32},
              int64_t{5000000000LL}
            ),
            int64_t{0}
          ),
          sexp(al_sym("break"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("body_i"))),
            sexp(
              al_sym("wn"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{0})
            ),
            sexp(
              al_sym("wl"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{8})
            ),
            sexp(
              al_sym("ref"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{16})
            ),
            sexp(
              al_sym("dst_local"),
              al_sym("i64"),
              sexp(al_sym("and"), al_sym("dst_pid"), int64_t{4294967295LL})
            ),
            sexp(
              al_sym("cpn"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("conn")),
                int64_t{24}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("wn"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("wn"), int64_t{4294967295LL}),
              sexp(al_sym("<="), al_sym("wl"), int64_t{0}),
              sexp(al_sym("<="), al_sym("ref"), int64_t{0})
            ),
            sexp(al_sym("break"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("cpn"), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("cpn"), al_sym("wn")),
              sexp(al_sym("break")),
              sexp(
                al_sym("call-void"),
                "rt_acr_rwatch_remove",
                al_sym("conn"),
                al_sym("dst_local"),
                al_sym("wn"),
                al_sym("wl"),
                al_sym("ref")
              )
            )
          )
        ),
        sexp(al_sym("continue"))
      )
    )
  );
}

/// Emit the per-connection inbound frame loop.
// local
[[nodiscard]] AlVal xa_acr_reactor_node_conn_routines() {
  return al_quasiquote(sexp(sexp(al_sym("routine"), "rt_acr_node_conn_loop", sexp(sexp(al_sym("fd"), al_sym("i64"))), al_sym("->"), nullptr, sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("impl"),
    sexp(al_sym("acr-lib"), sexp(al_sym("call-void"), "rt_acr_lib_thr_forget"))
  ), sexp(al_sym("let"), sexp(
    sexp(al_sym("hs_ok"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("tok"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("claimed"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("conn"), al_sym("i64"), int64_t{0})
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("u<"),
      sexp(
        al_sym("load-acq"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_tcp_conn_cnt")),
        int64_t{0}
      ),
      int64_t{128}
    ),
    sexp(
      al_sym("set!"),
      al_sym("hs_ok"),
      sexp(al_sym("call"), "rt_w2p_nsec_server_hs", al_sym("fd"))
    )
  ), sexp(al_sym("if"), sexp(al_sym("!="), al_sym("hs_ok"), int64_t{1}), sexp(al_sym("call"), "rt_w2p_hs_rel", al_sym("fd")), sexp(al_sym("progn"), sexp(al_sym("set!"), al_sym("conn"), sexp(al_sym("call"), "rt_acr_conn_alloc")), sexp(al_sym("if"), sexp(al_sym("!="), al_sym("conn"), int64_t{0}), sexp(al_sym("progn"), sexp(
    al_sym("store-rel"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("conn")),
    int64_t{8},
    al_sym("fd")
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("conn")),
    int64_t{24},
    int64_t{-1}
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("conn")),
    int64_t{32},
    int64_t{0}
  ), sexp(al_sym("set!"), al_sym("tok"), sexp(al_sym("call"), "rt_w2p_cpend_claim")), sexp(al_sym("set!"), al_sym("claimed"), int64_t{1}), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("hdr_i"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
    ),
    sexp(
      al_sym("body_i"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{32}))
    ),
    sexp(
      al_sym("bgt_i"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{24}))
    )
  ), sexp(al_sym("while"), sexp(al_sym("=="), int64_t{1}, int64_t{1}), sexp(
    al_sym("if"),
    sexp(
      al_sym("=="),
      sexp(al_sym("call"), "rt_acr_node_read_hdr", al_sym("fd"), al_sym("hdr_i")),
      int64_t{0}
    ),
    sexp(al_sym("break"))
  ), sexp(al_sym("let*"), sexp(
    sexp(al_sym("hp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hdr_i"))),
    sexp(
      al_sym("plen"),
      al_sym("i64"),
      sexp(
        al_sym("zext"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i32"), al_sym("hp"), int64_t{0})
      )
    ),
    sexp(
      al_sym("dst_pid"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), al_sym("hp"), int64_t{4})
    )
  ), al_unquote_splice(xa_acr_reactor_node_conn_ctrl_forms()), sexp(
    al_sym("if"),
    sexp(al_sym("u>"), al_sym("plen"), int64_t{16777216}),
    sexp(al_sym("break"))
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("=="),
      sexp(al_sym("call"), "rt_w2p_tcl_reserve", al_sym("fd"), al_sym("tok"), al_sym("plen")),
      int64_t{0}
    ),
    sexp(al_sym("break"))
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("msg"),
        al_sym("i64"),
        sexp(al_sym("call"), "rt_w2p_msg_alloc", al_sym("plen"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("msg"), int64_t{0}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("raw_ab"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("+"), al_sym("plen"), int64_t{4119}), int64_t{-4096})
          ),
          sexp(
            al_sym("nsz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
              int64_t{16384},
              int64_t{4096}
            )
          ),
          sexp(
            al_sym("ab"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("raw_ab"), al_sym("nsz")),
              al_sym("nsz"),
              al_sym("raw_ab")
            )
          ),
          sexp(al_sym("cidx"), al_sym("i64"), sexp(al_sym("and"), al_sym("tok"), int64_t{255})),
          sexp(al_sym("cgen0"), al_sym("i64"), sexp(al_sym("shr"), al_sym("tok"), int64_t{8}))
        ),
        sexp(
          al_sym("xadd"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_remote_pend")),
          int64_t{0},
          sexp(al_sym("-"), int64_t{0}, al_sym("ab"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("cidx"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("csp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("sym-addr"), "rt_conn_pend"),
                    sexp(al_sym("shl"), al_sym("cidx"), int64_t{3})
                  )
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("=="), int64_t{1}, int64_t{1}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("cur"),
                    al_sym("i64"),
                    sexp(al_sym("load-acq"), al_sym("i64"), al_sym("csp"), int64_t{0})
                  ),
                  sexp(
                    al_sym("cg"),
                    al_sym("i64"),
                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("cur"), int64_t{48}), int64_t{8191})
                  ),
                  sexp(
                    al_sym("cnt"),
                    al_sym("i64"),
                    sexp(al_sym("and"), al_sym("cur"), int64_t{1099511627775LL})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("!="), al_sym("cg"), al_sym("cgen0")),
                    sexp(al_sym("u<"), al_sym("cnt"), al_sym("ab"))
                  ),
                  sexp(al_sym("break"))
                ),
                sexp(
                  al_sym("let-mv"),
                  sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                  sexp(
                    al_sym("cas"),
                    al_sym("i64"),
                    al_sym("csp"),
                    int64_t{0},
                    al_sym("cur"),
                    sexp(al_sym("-"), al_sym("cur"), al_sym("ab"))
                  ),
                  sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("break")))
                )
              )
            )
          )
        ),
        sexp(al_sym("break"))
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("msg")),
      int64_t{16},
      sexp(
        al_sym("or"),
        sexp(al_sym("shl"), int64_t{1}, int64_t{62}),
        sexp(al_sym("shl"), int64_t{1}, int64_t{61}),
        sexp(al_sym("shl"), al_sym("tok"), int64_t{32}),
        al_sym("plen")
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym(">"), al_sym("plen"), int64_t{0}),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_w2p_read_exact",
            al_sym("fd"),
            sexp(al_sym("+"), al_sym("msg"), int64_t{24}),
            al_sym("plen")
          ),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("msg")),
        sexp(al_sym("break"))
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("bgt_i")),
      int64_t{0},
      int64_t{1024}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("bgt_i")),
      int64_t{8},
      int64_t{262144}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("bgt_i")),
      int64_t{16},
      int64_t{65536}
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("vend"),
          al_sym("i64"),
          sexp(
            al_sym("call"),
            "rt_w2p_validate_wire",
            sexp(al_sym("+"), al_sym("msg"), int64_t{24}),
            sexp(al_sym("+"), sexp(al_sym("+"), al_sym("msg"), int64_t{24}), al_sym("plen")),
            int64_t{0},
            al_sym("bgt_i")
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          al_sym("vend"),
          sexp(al_sym("+"), sexp(al_sym("+"), al_sym("msg"), int64_t{24}), al_sym("plen"))
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("msg")),
          sexp(al_sym("break"))
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("dst_node"),
          al_sym("i64"),
          sexp(al_sym("shr"), al_sym("dst_pid"), int64_t{32})
        ),
        sexp(
          al_sym("dst_local"),
          al_sym("i64"),
          sexp(al_sym("and"), al_sym("dst_pid"), int64_t{4294967295LL})
        ),
        sexp(
          al_sym("my_node"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("dst_node"), al_sym("my_node")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("act"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_tbl_lookup", al_sym("dst_local"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("act"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("dres"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_acr_deliver_msg", al_sym("act"), al_sym("msg"), int64_t{0})
                ),
                sexp(al_sym("tries"), al_sym("i64"), int64_t{0}),
                sexp(
                  al_sym("bts_i"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("bts_i")),
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("bts_i")),
                int64_t{8},
                int64_t{1000000}
              ),
              sexp(
                al_sym("while"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("dres"), int64_t{-1}),
                  sexp(al_sym("<"), al_sym("tries"), int64_t{2000})
                ),
                sexp(al_sym("sys-void"), al_sym("nanosleep"), al_sym("bts_i"), int64_t{0}),
                sexp(
                  al_sym("set!"),
                  al_sym("dres"),
                  sexp(al_sym("call"), "rt_acr_deliver_msg", al_sym("act"), al_sym("msg"), int64_t{0})
                ),
                sexp(al_sym("set!"), al_sym("tries"), sexp(al_sym("+"), al_sym("tries"), int64_t{1}))
              ),
              sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("act")),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("dres"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("msg")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("dres"), int64_t{-1}),
                    sexp(al_sym("break"))
                  )
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("msg"))
          )
        ),
        sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("msg"))
      )
    )
  )))))))), sexp(
    al_sym("if"),
    sexp(
      al_sym("and"),
      sexp(al_sym("!="), al_sym("claimed"), int64_t{0}),
      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("tok"), int64_t{255}), int64_t{0})
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("idx"), al_sym("i64"), sexp(al_sym("and"), al_sym("tok"), int64_t{255})),
        sexp(
          al_sym("sp"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(
              al_sym("+"),
              sexp(al_sym("sym-addr"), "rt_conn_pend"),
              sexp(al_sym("shl"), al_sym("idx"), int64_t{3})
            )
          )
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("=="), int64_t{1}, int64_t{1}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cur"),
              al_sym("i64"),
              sexp(al_sym("load-acq"), al_sym("i64"), al_sym("sp"), int64_t{0})
            )
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
            sexp(
              al_sym("cas"),
              al_sym("i64"),
              al_sym("sp"),
              int64_t{0},
              al_sym("cur"),
              sexp(
                al_sym("and"),
                al_sym("cur"),
                sexp(al_sym("xor"), int64_t{-1}, sexp(al_sym("shl"), int64_t{1}, int64_t{62}))
              )
            ),
            sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("break")))
          )
        )
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("hs_ok"), int64_t{1}),
    sexp(
      al_sym("xadd"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_tcp_conn_cnt")),
      int64_t{0},
      int64_t{-1}
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), al_sym("conn"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_acr_rwatch_purge_conn", al_sym("conn")),
      sexp(al_sym("call-void"), "rt_acr_conn_close", al_sym("conn")),
      sexp(al_sym("call-void"), "rt_acr_conn_release", al_sym("conn"))
    ),
    sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd"))
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
      sexp(
        al_sym("sb"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("tc")),
          int64_t{584}
        )
      ),
      sexp(
        al_sym("ssz"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("tc")),
          int64_t{592}
        )
      ),
      sexp(al_sym("tid"), al_sym("i64"), sexp(al_sym("sys"), al_sym("gettid")))
    ),
    sexp(
      al_sym("impl"),
      sexp(
        al_sym("apple"),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("tid"), int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_w2p_dead_push",
            al_sym("sb"),
            al_sym("ssz"),
            al_sym("tc"),
            al_sym("tid")
          )
        )
      ),
      sexp(
        al_sym("android"),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("tid"), int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_w2p_dead_push",
            al_sym("sb"),
            al_sym("ssz"),
            al_sym("tc"),
            al_sym("tid")
          )
        )
      ),
      sexp(
        al_sym("portable"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("sb"), int64_t{0}),
            sexp(al_sym(">"), al_sym("tid"), int64_t{0})
          ),
          sexp(
            al_sym("call-void"),
            "rt_w2p_dead_push",
            al_sym("sb"),
            al_sym("ssz"),
            al_sym("tc"),
            al_sym("tid")
          )
        )
      )
    )
  )))));
}

/// Emit the inbound accept loop.
// local
[[nodiscard]] AlVal xa_acr_reactor_node_accept_routines() {
  return sexp(sexp(al_sym("routine"), "rt_acr_node_accept_loop", sexp(sexp(al_sym("lfd"), al_sym("i64"))), al_sym("->"), nullptr, sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("impl"),
    sexp(al_sym("acr-lib"), sexp(al_sym("call-void"), "rt_acr_lib_thr_forget"))
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("one_i"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{4}))
    ),
    sexp(
      al_sym("ts_i"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
    )
  ), sexp(
    al_sym("store"),
    al_sym("i32"),
    sexp(al_sym("i64->ptr"), al_sym("one_i")),
    int64_t{0},
    sexp(al_sym("trunc"), al_sym("i32"), int64_t{1})
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("ts_i")),
    int64_t{0},
    int64_t{0}
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("ts_i")),
    int64_t{8},
    int64_t{50000000}
  ), sexp(al_sym("while"), sexp(al_sym("=="), int64_t{1}, int64_t{1}), sexp(al_sym("call-void"), "rt_w2p_reap_dead_threads"), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("cfd"),
        al_sym("i64"),
        sexp(
          al_sym("sys"),
          al_sym("accept4"),
          al_sym("lfd"),
          int64_t{0},
          int64_t{0},
          int64_t{524288}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("cfd"), int64_t{-4}),
      sexp(al_sym("continue"))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("<"), al_sym("cfd"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("cfd"), int64_t{-9}),
            sexp(al_sym("=="), al_sym("cfd"), int64_t{-22}),
            sexp(al_sym("=="), al_sym("cfd"), int64_t{-88})
          ),
          sexp(al_sym("break"))
        ),
        sexp(al_sym("sys-void"), al_sym("nanosleep"), al_sym("ts_i"), int64_t{0}),
        sexp(al_sym("continue"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), sexp(al_sym("call"), "rt_w2p_hs_reg", al_sym("cfd")), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("cfd")),
        sexp(al_sym("continue"))
      )
    ),
    sexp(
      al_sym("sys-void"),
      al_sym("setsockopt"),
      al_sym("cfd"),
      int64_t{6},
      int64_t{1},
      al_sym("one_i"),
      int64_t{4}
    ),
    sexp(
      al_sym("impl"),
      sexp(
        al_sym("apple"),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tc"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w2p_alloc_thread_tc",
                int64_t{0},
                int64_t{3},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("tid_out"),
              al_sym("i64"),
              sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call"), "rt_w2p_hs_rel", al_sym("cfd")),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("cfd")),
              sexp(al_sym("continue"))
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tc")),
            int64_t{584},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tc")),
            int64_t{592},
            int64_t{0}
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("<"),
              sexp(
                al_sym("call"),
                "rt_pal_thread_spawn_tc",
                sexp(al_sym("sym-addr"), "rt_acr_node_conn_loop"),
                al_sym("cfd"),
                al_sym("tc"),
                al_sym("tid_out")
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
              sexp(al_sym("call"), "rt_w2p_hs_rel", al_sym("cfd")),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("cfd"))
            )
          )
        )
      ),
      sexp(
        al_sym("android"),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tc"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w2p_alloc_thread_tc",
                int64_t{0},
                int64_t{3},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("tid_out"),
              al_sym("i64"),
              sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call"), "rt_w2p_hs_rel", al_sym("cfd")),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("cfd")),
              sexp(al_sym("continue"))
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tc")),
            int64_t{584},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tc")),
            int64_t{592},
            int64_t{0}
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("<"),
              sexp(
                al_sym("call"),
                "rt_pal_thread_spawn_tc",
                sexp(al_sym("sym-addr"), "rt_acr_node_conn_loop"),
                al_sym("cfd"),
                al_sym("tc"),
                al_sym("tid_out")
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
              sexp(al_sym("call"), "rt_w2p_hs_rel", al_sym("cfd")),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("cfd"))
            )
          )
        )
      ),
      sexp(
        al_sym("portable"),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("stk"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("mmap"),
                int64_t{0},
                int64_t{2097152},
                int64_t{3},
                int64_t{34},
                int64_t{-1},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<="), al_sym("stk"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("stk"), int64_t{-4096})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call"), "rt_w2p_hs_rel", al_sym("cfd")),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("cfd")),
              sexp(al_sym("continue"))
            )
          ),
          sexp(al_sym("sys-void"), al_sym("mprotect"), al_sym("stk"), int64_t{4096}, int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("tc"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w2p_alloc_thread_tc",
                  int64_t{0},
                  int64_t{3},
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("stk"), int64_t{131072}),
                  int64_t{0},
                  int64_t{0},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("stk"), int64_t{2097152}),
                sexp(al_sym("call"), "rt_w2p_hs_rel", al_sym("cfd")),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("cfd")),
                sexp(al_sym("continue"))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tc")),
              int64_t{584},
              al_sym("stk")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tc")),
              int64_t{592},
              int64_t{2097152}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("tid"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_clone_thread",
                    sexp(al_sym("sym-addr"), "rt_acr_node_conn_loop"),
                    al_sym("cfd"),
                    sexp(al_sym("+"), al_sym("stk"), int64_t{2097136}),
                    al_sym("tc")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("tid"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("stk"), int64_t{2097152}),
                  sexp(al_sym("call"), "rt_w2p_hs_rel", al_sym("cfd")),
                  sexp(al_sym("sys-void"), al_sym("close"), al_sym("cfd"))
                )
              )
            )
          )
        )
      )
    )
  )))));
}

/// Emit node-listen's Apple and Android impl arms, which start the accept loop on a libSystem or Bionic pthread.
// local
[[nodiscard]] AlVal xa_acr_reactor_node_listen_pthread_forms() {
  return sexp(
    sexp(
      al_sym("apple"),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tc"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w2p_alloc_thread_tc",
              int64_t{0},
              int64_t{3},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("tid_out"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_node_listen_claimed")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("call-void"),
              "rt_fatal_str",
              sexp(al_sym("data"), "acr_d_node_msg_clone_err")
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
          int64_t{0},
          al_sym("ni")
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_listen_port")),
          int64_t{0},
          al_sym("bport")
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_listen_fd")),
          int64_t{0},
          al_sym("fd")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("<"),
            sexp(
              al_sym("call"),
              "rt_pal_thread_spawn_tc",
              sexp(al_sym("sym-addr"), "rt_acr_node_accept_loop"),
              al_sym("fd"),
              al_sym("tc"),
              al_sym("tid_out")
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_listen_fd")),
              int64_t{0},
              int64_t{-1}
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_listen_port")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_node_listen_claimed")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("call-void"),
              "rt_fatal_str",
              sexp(al_sym("data"), "acr_d_node_msg_clone_err")
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        )
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_node_listen_claimed")),
        int64_t{0},
        int64_t{2}
      ),
      sexp(al_sym("ret"), sexp(al_sym("true")))
    ),
    sexp(
      al_sym("android"),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tc"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w2p_alloc_thread_tc",
              int64_t{0},
              int64_t{3},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("tid_out"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_node_listen_claimed")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("call-void"),
              "rt_fatal_str",
              sexp(al_sym("data"), "acr_d_node_msg_clone_err")
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
          int64_t{0},
          al_sym("ni")
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_listen_port")),
          int64_t{0},
          al_sym("bport")
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_listen_fd")),
          int64_t{0},
          al_sym("fd")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("<"),
            sexp(
              al_sym("call"),
              "rt_pal_thread_spawn_tc",
              sexp(al_sym("sym-addr"), "rt_acr_node_accept_loop"),
              al_sym("fd"),
              al_sym("tc"),
              al_sym("tid_out")
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_listen_fd")),
              int64_t{0},
              int64_t{-1}
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_listen_port")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_node_listen_claimed")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("call-void"),
              "rt_fatal_str",
              sexp(al_sym("data"), "acr_d_node_msg_clone_err")
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        )
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_node_listen_claimed")),
        int64_t{0},
        int64_t{2}
      ),
      sexp(al_sym("ret"), sexp(al_sym("true")))
    )
  );
}

/// Emit node-listen.
// local
[[nodiscard]] AlVal xa_acr_reactor_node_listen_routines() {
  return al_quasiquote(sexp(sexp(al_sym("routine"), "rt_acr_node_listen", sexp(sexp(al_sym("node_id"), al_sym("val")), sexp(al_sym("port"), al_sym("val"))), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{8}), sexp(al_sym("let"), sexp(
    sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("node_id"))),
    sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("port")))
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wn"), int64_t{7}), int64_t{0}),
      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wp"), int64_t{7}), int64_t{0})
    ),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_err_not_num"),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(al_sym("let"), sexp(
    sexp(al_sym("ni"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wn"), int64_t{3})),
    sexp(al_sym("pi"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wp"), int64_t{3}))
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("=="), al_sym("ni"), int64_t{0}),
      sexp(al_sym("=="), al_sym("ni"), int64_t{4294967295LL})
    ),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_node_msg_id0")),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("<"), al_sym("ni"), int64_t{0}),
      sexp(al_sym("u>"), al_sym("ni"), int64_t{4294967295LL}),
      sexp(al_sym("<"), al_sym("pi"), int64_t{0}),
      sexp(al_sym(">"), al_sym("pi"), int64_t{65535})
    ),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_prim_oob"),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("let-mv"),
    sexp(sexp(al_sym("ck_p"), al_sym("i64")), sexp(al_sym("ck_l"), al_sym("i64"))),
    sexp(al_sym("call"), "rt_w2p_cookie_get"),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("ck_p"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_node_msg_cookie")),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    )
  ), sexp(al_sym("let"), sexp(
    sexp(al_sym("baddr"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_bind_addr")),
    sexp(
      al_sym("claim_a"),
      al_sym("i64"),
      sexp(al_sym("sym-addr"), "acr_node_listen_claimed")
    ),
    sexp(
      al_sym("wts_i"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
    ),
    sexp(al_sym("spins"), al_sym("i64"), int64_t{0})
  ), sexp(al_sym("call-void"), "rt_w2p_enter_multicore"), sexp(al_sym("call-void"), "rt_acr_ensure_sched"), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("wts_i")),
    int64_t{0},
    int64_t{0}
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("wts_i")),
    int64_t{8},
    int64_t{100000}
  ), sexp(
    al_sym("while"),
    sexp(al_sym("=="), int64_t{1}, int64_t{1}),
    sexp(
      al_sym("let-mv"),
      sexp(sexp(al_sym("old_c"), al_sym("i64")), sexp(al_sym("claimed_ok"), al_sym("b1"))),
      sexp(
        al_sym("cas"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("claim_a")),
        int64_t{0},
        int64_t{0},
        int64_t{1}
      ),
      sexp(al_sym("if"), al_sym("claimed_ok"), sexp(al_sym("break"))),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("old_c"), int64_t{2}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cur_nid"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("cur_port"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_listen_port")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("ni"), al_sym("cur_nid")),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("pi"), int64_t{0}),
                sexp(al_sym("=="), al_sym("pi"), al_sym("cur_port"))
              )
            ),
            sexp(al_sym("ret"), sexp(al_sym("true"))),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_fatal_str",
                sexp(al_sym("data"), "acr_d_node_msg_relisten")
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          )
        )
      ),
      sexp(al_sym("set!"), al_sym("spins"), sexp(al_sym("+"), al_sym("spins"), int64_t{1})),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("spins"), int64_t{100000}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("call-void"),
            "rt_fatal_str",
            sexp(al_sym("data"), "acr_d_node_msg_relisten")
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(al_sym("sys-void"), al_sym("nanosleep"), al_sym("wts_i"), int64_t{0})
    )
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("cur_nid"),
        al_sym("i64"),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("cur_lfd"),
        al_sym("i64"),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_listen_fd")),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("cur_nid"), int64_t{0}),
          sexp(al_sym("!="), al_sym("cur_nid"), al_sym("ni"))
        ),
        sexp(al_sym(">="), al_sym("cur_lfd"), int64_t{0})
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("claim_a")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("call-void"),
          "rt_fatal_str",
          sexp(al_sym("data"), "acr_d_node_msg_relisten")
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    )
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("fd"),
      al_sym("i64"),
      sexp(al_sym("sys"), al_sym("socket"), int64_t{2}, int64_t{524289}, int64_t{0})
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("claim_a")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("call-void"),
        "rt_fatal_str",
        sexp(al_sym("data"), "acr_d_node_msg_net_err")
      ),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(al_sym("one"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{4})),
      sexp(al_sym("sa"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
      sexp(
        al_sym("sa_out_i"),
        al_sym("i64"),
        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
      ),
      sexp(
        al_sym("alen_i"),
        al_sym("i64"),
        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
      ),
      sexp(al_sym("bport"), al_sym("i64"), al_sym("pi"))
    ),
    sexp(
      al_sym("store"),
      al_sym("i32"),
      al_sym("one"),
      int64_t{0},
      sexp(al_sym("trunc"), al_sym("i32"), int64_t{1})
    ),
    sexp(
      al_sym("sys-void"),
      al_sym("setsockopt"),
      al_sym("fd"),
      int64_t{1},
      int64_t{2},
      sexp(al_sym("ptr->i64"), al_sym("one")),
      int64_t{4}
    ),
    sexp(
      al_sym("memset"),
      al_sym("sa"),
      sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
      int64_t{16}
    ),
    sexp(
      al_sym("store"),
      al_sym("i16"),
      al_sym("sa"),
      int64_t{0},
      sexp(al_sym("trunc"), al_sym("i16"), int64_t{2})
    ),
    sexp(
      al_sym("store"),
      al_sym("i8"),
      al_sym("sa"),
      int64_t{2},
      sexp(al_sym("trunc"), al_sym("i8"), sexp(al_sym("shr"), al_sym("pi"), int64_t{8}))
    ),
    sexp(
      al_sym("store"),
      al_sym("i8"),
      al_sym("sa"),
      int64_t{3},
      sexp(al_sym("trunc"), al_sym("i8"), al_sym("pi"))
    ),
    sexp(
      al_sym("store"),
      al_sym("i32"),
      al_sym("sa"),
      int64_t{4},
      sexp(al_sym("trunc"), al_sym("i32"), al_sym("baddr"))
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("<"),
        sexp(
          al_sym("sys"),
          al_sym("bind"),
          al_sym("fd"),
          sexp(al_sym("ptr->i64"), al_sym("sa")),
          int64_t{16}
        ),
        int64_t{0}
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("claim_a")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("call-void"),
          "rt_fatal_str",
          sexp(al_sym("data"), "acr_d_node_msg_bind_err")
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("<"),
        sexp(al_sym("sys"), al_sym("listen"), al_sym("fd"), int64_t{64}),
        int64_t{0}
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("claim_a")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("call-void"),
          "rt_fatal_str",
          sexp(al_sym("data"), "acr_d_node_msg_bind_err")
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("memset"),
      sexp(al_sym("i64->ptr"), al_sym("sa_out_i")),
      sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
      int64_t{16}
    ),
    sexp(
      al_sym("store"),
      al_sym("i32"),
      sexp(al_sym("i64->ptr"), al_sym("alen_i")),
      int64_t{0},
      sexp(al_sym("trunc"), al_sym("i32"), int64_t{16})
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym(">="),
        sexp(
          al_sym("call"),
          "rt_acr_sys_getsockname",
          al_sym("fd"),
          al_sym("sa_out_i"),
          al_sym("alen_i")
        ),
        int64_t{0}
      ),
      sexp(
        al_sym("set!"),
        al_sym("bport"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("shl"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), al_sym("sa_out_i")),
                int64_t{2}
              )
            ),
            int64_t{8}
          ),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("sa_out_i")),
              int64_t{3}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("impl"),
      al_unquote_splice(xa_acr_reactor_node_listen_pthread_forms()),
      sexp(
        al_sym("portable"),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("stk"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("mmap"),
                int64_t{0},
                int64_t{2097152},
                int64_t{3},
                int64_t{34},
                int64_t{-1},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<="), al_sym("stk"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("stk"), int64_t{-4096})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_node_listen_claimed")),
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("call-void"),
                "rt_fatal_str",
                sexp(al_sym("data"), "acr_d_node_msg_clone_err")
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(al_sym("sys-void"), al_sym("mprotect"), al_sym("stk"), int64_t{4096}, int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("tc"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w2p_alloc_thread_tc",
                  int64_t{0},
                  int64_t{3},
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("stk"), int64_t{131072}),
                  int64_t{0},
                  int64_t{0},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("stk"), int64_t{2097152}),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_node_listen_claimed")),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_fatal_str",
                  sexp(al_sym("data"), "acr_d_node_msg_clone_err")
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
              int64_t{0},
              al_sym("ni")
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_listen_port")),
              int64_t{0},
              al_sym("bport")
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_listen_fd")),
              int64_t{0},
              al_sym("fd")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("tid"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_clone_thread",
                    sexp(al_sym("sym-addr"), "rt_acr_node_accept_loop"),
                    al_sym("fd"),
                    sexp(al_sym("+"), al_sym("stk"), int64_t{2097136}),
                    al_sym("tc")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("tid"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_listen_fd")),
                    int64_t{0},
                    int64_t{-1}
                  ),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_listen_port")),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("stk"), int64_t{2097152}),
                  sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_node_listen_claimed")),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_fatal_str",
                    sexp(al_sym("data"), "acr_d_node_msg_clone_err")
                  ),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_node_listen_claimed")),
          int64_t{0},
          int64_t{2}
        ),
        sexp(al_sym("ret"), sexp(al_sym("true")))
      )
    )
  ))))))));
}

/// Emit node-connect's Apple and Android impl arms, which publish the connection and start its watcher on a pthread.
// local
[[nodiscard]] AlVal xa_acr_reactor_node_connect_pthread_forms() {
  return sexp(
    sexp(
      al_sym("apple"),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ctx"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_conn_alloc"))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ctx"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
            sexp(
              al_sym("call-void"),
              "rt_fatal_str",
              sexp(al_sym("data"), "acr_d_node_msg_clone_err")
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tc"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w2p_alloc_thread_tc",
                int64_t{0},
                int64_t{3},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("tid_out"),
              al_sym("i64"),
              sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_acr_conn_release", al_sym("ctx")),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
              sexp(
                al_sym("call-void"),
                "rt_fatal_str",
                sexp(al_sym("data"), "acr_d_node_msg_clone_err")
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tc")),
            int64_t{584},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tc")),
            int64_t{592},
            int64_t{0}
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("now"), int64_t{0}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_acr_node_lock_peer",
                    al_sym("peer"),
                    sexp(al_sym("+"), al_sym("now"), int64_t{10000000000LL})
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_acr_conn_release", al_sym("ctx")),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                sexp(
                  al_sym("call-void"),
                  "rt_fatal_str",
                  sexp(al_sym("data"), "acr_d_node_msg_net_err")
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("old_fd"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("peer")),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("old_gen"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("peer")),
                  int64_t{32}
                )
              ),
              sexp(al_sym("new_gen"), al_sym("i64"), sexp(al_sym("+"), al_sym("old_gen"), int64_t{1}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("old_fd"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_acr_reactor_del_fd", al_sym("old_fd"), int64_t{0}),
                sexp(al_sym("sys-void"), al_sym("shutdown"), al_sym("old_fd"), int64_t{2})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ctx")),
              int64_t{0},
              al_sym("fd")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ctx")),
              int64_t{8},
              al_sym("peer")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ctx")),
              int64_t{24},
              al_sym("ni")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ctx")),
              int64_t{32},
              al_sym("new_gen")
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("peer")),
              int64_t{32},
              al_sym("new_gen")
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("peer")),
              int64_t{8},
              al_sym("fd")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sres"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_pal_thread_spawn_tc",
                    sexp(al_sym("sym-addr"), "rt_acr_peer_watch_loop"),
                    al_sym("ctx"),
                    al_sym("tc"),
                    al_sym("tid_out")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("sres"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("peer")),
                    int64_t{8},
                    int64_t{-1}
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_spin_unlock",
                    sexp(al_sym("+"), al_sym("peer"), int64_t{16})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("old_fd"), int64_t{0}),
                    sexp(al_sym("call-void"), "rt_acr_rmon_flush_node_gen", al_sym("ni"), al_sym("old_gen"))
                  ),
                  sexp(al_sym("call-void"), "rt_acr_conn_release", al_sym("ctx")),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
                  sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                  sexp(
                    al_sym("call-void"),
                    "rt_fatal_str",
                    sexp(al_sym("data"), "acr_d_node_msg_clone_err")
                  ),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_spin_unlock",
                sexp(al_sym("+"), al_sym("peer"), int64_t{16})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("old_fd"), int64_t{0}),
                sexp(al_sym("call-void"), "rt_acr_rmon_flush_node_gen", al_sym("ni"), al_sym("old_gen"))
              )
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("true")))
        )
      )
    ),
    sexp(
      al_sym("android"),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ctx"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_conn_alloc"))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ctx"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
            sexp(
              al_sym("call-void"),
              "rt_fatal_str",
              sexp(al_sym("data"), "acr_d_node_msg_clone_err")
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tc"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w2p_alloc_thread_tc",
                int64_t{0},
                int64_t{3},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("tid_out"),
              al_sym("i64"),
              sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_acr_conn_release", al_sym("ctx")),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
              sexp(
                al_sym("call-void"),
                "rt_fatal_str",
                sexp(al_sym("data"), "acr_d_node_msg_clone_err")
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tc")),
            int64_t{584},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tc")),
            int64_t{592},
            int64_t{0}
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("now"), int64_t{0}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_acr_node_lock_peer",
                    al_sym("peer"),
                    sexp(al_sym("+"), al_sym("now"), int64_t{10000000000LL})
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_acr_conn_release", al_sym("ctx")),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                sexp(
                  al_sym("call-void"),
                  "rt_fatal_str",
                  sexp(al_sym("data"), "acr_d_node_msg_net_err")
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("old_fd"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("peer")),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("old_gen"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("peer")),
                  int64_t{32}
                )
              ),
              sexp(al_sym("new_gen"), al_sym("i64"), sexp(al_sym("+"), al_sym("old_gen"), int64_t{1}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("old_fd"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_acr_reactor_del_fd", al_sym("old_fd"), int64_t{0}),
                sexp(al_sym("sys-void"), al_sym("shutdown"), al_sym("old_fd"), int64_t{2})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ctx")),
              int64_t{0},
              al_sym("fd")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ctx")),
              int64_t{8},
              al_sym("peer")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ctx")),
              int64_t{24},
              al_sym("ni")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ctx")),
              int64_t{32},
              al_sym("new_gen")
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("peer")),
              int64_t{32},
              al_sym("new_gen")
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("peer")),
              int64_t{8},
              al_sym("fd")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sres"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_pal_thread_spawn_tc",
                    sexp(al_sym("sym-addr"), "rt_acr_peer_watch_loop"),
                    al_sym("ctx"),
                    al_sym("tc"),
                    al_sym("tid_out")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("sres"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("peer")),
                    int64_t{8},
                    int64_t{-1}
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_spin_unlock",
                    sexp(al_sym("+"), al_sym("peer"), int64_t{16})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("old_fd"), int64_t{0}),
                    sexp(al_sym("call-void"), "rt_acr_rmon_flush_node_gen", al_sym("ni"), al_sym("old_gen"))
                  ),
                  sexp(al_sym("call-void"), "rt_acr_conn_release", al_sym("ctx")),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
                  sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                  sexp(
                    al_sym("call-void"),
                    "rt_fatal_str",
                    sexp(al_sym("data"), "acr_d_node_msg_clone_err")
                  ),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_spin_unlock",
                sexp(al_sym("+"), al_sym("peer"), int64_t{16})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("old_fd"), int64_t{0}),
                sexp(al_sym("call-void"), "rt_acr_rmon_flush_node_gen", al_sym("ni"), al_sym("old_gen"))
              )
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("true")))
        )
      )
    )
  );
}

/// Emit node-connect.
// local
[[nodiscard]] AlVal xa_acr_reactor_node_connect_routines() {
  return al_quasiquote(sexp(sexp(al_sym("routine"), "rt_acr_node_connect", sexp(
    sexp(al_sym("node_id"), al_sym("val")),
    sexp(al_sym("host"), al_sym("val")),
    sexp(al_sym("port"), al_sym("val"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{8}), sexp(al_sym("let"), sexp(
    sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("node_id"))),
    sexp(al_sym("wh"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("host"))),
    sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("port")))
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wn"), int64_t{7}), int64_t{0}),
      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wp"), int64_t{7}), int64_t{0})
    ),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_err_not_num"),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wh"), int64_t{7}), int64_t{2}),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_err_not_str"),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(al_sym("let"), sexp(
    sexp(al_sym("ni"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wn"), int64_t{3})),
    sexp(al_sym("pi"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wp"), int64_t{3}))
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("=="), al_sym("ni"), int64_t{0}),
      sexp(al_sym("=="), al_sym("ni"), int64_t{4294967295LL})
    ),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_node_msg_id0")),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("<"), al_sym("ni"), int64_t{0}),
      sexp(al_sym("u>"), al_sym("ni"), int64_t{4294967295LL}),
      sexp(al_sym("<"), al_sym("pi"), int64_t{1}),
      sexp(al_sym(">"), al_sym("pi"), int64_t{65535})
    ),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_prim_oob"),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("let-mv"),
    sexp(sexp(al_sym("ck_p"), al_sym("i64")), sexp(al_sym("ck_l"), al_sym("i64"))),
    sexp(al_sym("call"), "rt_w2p_cookie_get"),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("ck_p"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_node_msg_cookie")),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    )
  ), sexp(al_sym("call-void"), "rt_w2p_enter_multicore"), sexp(al_sym("call-void"), "rt_acr_ensure_sched"), sexp(al_sym("call-void"), "rt_acr_reactor_ensure"), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("ho"),
      al_sym("i64"),
      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("host")), int64_t{2})
    ),
    sexp(
      al_sym("hlen"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ho")), int64_t{8})
    ),
    sexp(
      al_sym("ip"),
      al_sym("i64"),
      sexp(
        al_sym("call"),
        "rt_w2p_parse_ipv4",
        sexp(al_sym("+"), al_sym("ho"), int64_t{16}),
        al_sym("hlen")
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("<"), al_sym("ip"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_node_msg_host")),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("fd"),
      al_sym("i64"),
      sexp(al_sym("sys"), al_sym("socket"), int64_t{2}, int64_t{526337}, int64_t{0})
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("call-void"),
        "rt_fatal_str",
        sexp(al_sym("data"), "acr_d_node_msg_net_err")
      ),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("hrc"),
        al_sym("i64"),
        sexp(al_sym("call"), "rt_acr_node_dial", al_sym("fd"), al_sym("ip"), al_sym("pi"))
      )
    ),
    sexp(al_sym("call-void"), "rt_acr_reactor_del_fd", al_sym("fd"), int64_t{0}),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("hrc"), int64_t{1}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("emsg"), al_sym("val"), sexp(al_sym("data"), "acr_d_node_msg_auth"))),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("hrc"), int64_t{2}),
            sexp(al_sym("set!"), al_sym("emsg"), sexp(al_sym("data"), "acr_d_node_msg_nc_cap"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("hrc"), int64_t{3}),
            sexp(al_sym("set!"), al_sym("emsg"), sexp(al_sym("data"), "acr_d_node_msg_nc_to"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("hrc"), int64_t{4}),
            sexp(al_sym("set!"), al_sym("emsg"), sexp(al_sym("data"), "acr_d_node_msg_nc_sh"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("hrc"), int64_t{5}),
            sexp(al_sym("set!"), al_sym("emsg"), sexp(al_sym("data"), "acr_d_node_msg_nc_rst"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("hrc"), int64_t{6}),
            sexp(al_sym("set!"), al_sym("emsg"), sexp(al_sym("data"), "acr_d_node_msg_nc_conn"))
          ),
          sexp(al_sym("call-void"), "rt_fatal_str", al_sym("emsg"))
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    )
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("peer"),
      al_sym("i64"),
      sexp(al_sym("call"), "rt_acr_node_peer_get", al_sym("ni"))
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("peer"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
      sexp(al_sym("call-void"), "rt_gc_oom"),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(al_sym("call-void"), "rt_w2p_reap_dead_threads"), sexp(al_sym("impl"), al_unquote_splice(xa_acr_reactor_node_connect_pthread_forms()), sexp(
    al_sym("portable"),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("ctx"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_conn_alloc")),
        sexp(
          al_sym("stk"),
          al_sym("i64"),
          sexp(
            al_sym("sys"),
            al_sym("mmap"),
            int64_t{0},
            int64_t{524288},
            int64_t{3},
            int64_t{34},
            int64_t{-1},
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("ctx"), int64_t{0}),
          sexp(al_sym("<="), al_sym("stk"), int64_t{0}),
          sexp(al_sym("u>"), al_sym("stk"), int64_t{-4096})
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("ctx"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_acr_conn_release", al_sym("ctx"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">"), al_sym("stk"), int64_t{0}),
              sexp(al_sym("u<="), al_sym("stk"), int64_t{-4096})
            ),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("stk"), int64_t{524288})
          ),
          sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
          sexp(
            al_sym("call-void"),
            "rt_fatal_str",
            sexp(al_sym("data"), "acr_d_node_msg_clone_err")
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(al_sym("sys-void"), al_sym("mprotect"), al_sym("stk"), int64_t{4096}, int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tc"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w2p_alloc_thread_tc",
              int64_t{0},
              int64_t{3},
              int64_t{0},
              sexp(al_sym("+"), al_sym("stk"), int64_t{65536}),
              int64_t{0},
              int64_t{0},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_acr_conn_release", al_sym("ctx")),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("stk"), int64_t{524288}),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
            sexp(
              al_sym("call-void"),
              "rt_fatal_str",
              sexp(al_sym("data"), "acr_d_node_msg_clone_err")
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("tc")),
          int64_t{584},
          al_sym("stk")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("tc")),
          int64_t{592},
          int64_t{524288}
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("now"), int64_t{0}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("call"),
                  "rt_acr_node_lock_peer",
                  al_sym("peer"),
                  sexp(al_sym("+"), al_sym("now"), int64_t{10000000000LL})
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_acr_conn_release", al_sym("ctx")),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("stk"), int64_t{524288}),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
              sexp(
                al_sym("call-void"),
                "rt_fatal_str",
                sexp(al_sym("data"), "acr_d_node_msg_net_err")
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("old_fd"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("peer")),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("old_gen"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("peer")),
                int64_t{32}
              )
            ),
            sexp(al_sym("new_gen"), al_sym("i64"), sexp(al_sym("+"), al_sym("old_gen"), int64_t{1}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("old_fd"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_acr_reactor_del_fd", al_sym("old_fd"), int64_t{0}),
              sexp(al_sym("sys-void"), al_sym("shutdown"), al_sym("old_fd"), int64_t{2})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("ctx")),
            int64_t{0},
            al_sym("fd")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("ctx")),
            int64_t{8},
            al_sym("peer")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("ctx")),
            int64_t{24},
            al_sym("ni")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("ctx")),
            int64_t{32},
            al_sym("new_gen")
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("peer")),
            int64_t{32},
            al_sym("new_gen")
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("peer")),
            int64_t{8},
            al_sym("fd")
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("tid"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_clone_thread",
                  sexp(al_sym("sym-addr"), "rt_acr_peer_watch_loop"),
                  al_sym("ctx"),
                  sexp(al_sym("+"), al_sym("stk"), int64_t{524272}),
                  al_sym("tc")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("tid"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("peer")),
                  int64_t{8},
                  int64_t{-1}
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_spin_unlock",
                  sexp(al_sym("+"), al_sym("peer"), int64_t{16})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("old_fd"), int64_t{0}),
                  sexp(al_sym("call-void"), "rt_acr_rmon_flush_node_gen", al_sym("ni"), al_sym("old_gen"))
                ),
                sexp(al_sym("call-void"), "rt_acr_conn_release", al_sym("ctx")),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("stk"), int64_t{524288}),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                sexp(
                  al_sym("call-void"),
                  "rt_fatal_str",
                  sexp(al_sym("data"), "acr_d_node_msg_clone_err")
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_spin_unlock",
              sexp(al_sym("+"), al_sym("peer"), int64_t{16})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("old_fd"), int64_t{0}),
              sexp(al_sym("call-void"), "rt_acr_rmon_flush_node_gen", al_sym("ni"), al_sym("old_gen"))
            )
          )
        ),
        sexp(al_sym("ret"), sexp(al_sym("true")))
      )
    )
  ))))))))));
}

/// Return Alien-S v2 routines for ACR distributed node-listen, node-connect and remote send primitives.
[[nodiscard]] AlVal xa_acr_reactor_node_routines() {
  return xa_acr_reactor_concat(
    al_list(
      xa_acr_reactor_node_hs_routines(),
      xa_acr_reactor_node_dial_routines(),
      xa_acr_reactor_node_send_routines(),
      xa_acr_reactor_node_ctrl_io_routines(),
      xa_acr_reactor_node_ctrl_worker_routines(),
      xa_acr_reactor_node_ctrl_submit_routines(),
      xa_acr_reactor_node_watch_routines(),
      xa_acr_reactor_node_conn_routines(),
      xa_acr_reactor_node_accept_routines(),
      xa_acr_reactor_node_listen_routines(),
      xa_acr_reactor_node_connect_routines()
    )
  );
}

