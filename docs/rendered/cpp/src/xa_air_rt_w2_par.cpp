// [Alien pure view (cpp) | 47 fns, 0 structs | 0 effectful]

#include <any>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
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

struct AlPair {
  AlVal head;
  AlVal tail;
  template <typename A, typename B>
  operator std::pair<A, B>() const { return {static_cast<A>(head), static_cast<B>(tail)}; }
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
template <typename T> inline bool al_is_null(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_same_v<D, std::nullptr_t>) { (void)x; return true; }
  else if constexpr (std::is_same_v<D, bool>) return !x;
  else if constexpr (requires { x.is_null(); }) return x.is_null();
  else if constexpr (requires { x.has_value(); *x; }) return !x.has_value() || al_is_null(*x);
  else if constexpr (requires { x.has_value(); }) return !x.has_value();
  else if constexpr (std::is_pointer_v<std::remove_cv_t<std::remove_reference_t<T>>>) return x == nullptr;
  else { (void)x; return false; }
}
template <typename T> inline bool al_truthy(const T& x) { return !al_is_null(x); }
template <typename A, typename F> inline AlVal al_and(const A& a, F&& b) { return al_truthy(a) ? AlVal(b()) : AlVal(nullptr); }
template <typename F1, typename F2> inline auto al_if(bool c, F1&& a, F2&& b) {
  using R1 = std::decay_t<std::invoke_result_t<F1>>;
  using R2 = std::decay_t<std::invoke_result_t<F2>>;
  if constexpr (std::is_same_v<R1, R2>) {
    return c ? a() : b();
  } else if constexpr ((std::is_same_v<R1, std::string> && !std::is_same_v<R2, std::nullptr_t> && std::is_convertible_v<R2, std::string_view>) ||
                       (std::is_same_v<R2, std::string> && !std::is_same_v<R1, std::nullptr_t> && std::is_convertible_v<R1, std::string_view>)) {
    return c ? std::string(a()) : std::string(b());
  } else if constexpr (std::is_integral_v<R1> && !std::is_same_v<R1, bool> &&
                       std::is_integral_v<R2> && !std::is_same_v<R2, bool>) {
    return c ? static_cast<int64_t>(a()) : static_cast<int64_t>(b());
  } else {
    return c ? AlVal(a()) : AlVal(b());
  }
}
template <typename A, typename B> inline bool al_equal(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_same_v<DA, std::nullptr_t> && std::is_same_v<DB, std::nullptr_t>) { (void)a; (void)b; return true; }
  else if constexpr (std::is_same_v<DA, std::nullptr_t> || std::is_same_v<DB, std::nullptr_t>) {
    if constexpr (std::is_same_v<DA, bool>) { (void)b; return !a; }
    else if constexpr (std::is_same_v<DB, bool>) { (void)a; return !b; }
    else if constexpr (requires { a.is_null(); }) { (void)b; return a.is_null(); }
    else if constexpr (requires { b.is_null(); }) { (void)a; return b.is_null(); }
    else if constexpr (requires { a.has_value(); }) { (void)b; return !a.has_value(); }
    else if constexpr (requires { b.has_value(); }) { (void)a; return !b.has_value(); }
    else { (void)a; (void)b; return false; }
  } else if constexpr (std::is_same_v<DA, bool> && std::is_same_v<DB, bool>) return a == b;
  else if constexpr (std::is_floating_point_v<DA> && std::is_floating_point_v<DB>) {
    return static_cast<double>(a) == static_cast<double>(b);
  } else if constexpr (std::is_convertible_v<DA, std::string_view> && std::is_convertible_v<DB, std::string_view>) {
    return std::string_view(a) == std::string_view(b);
  } else if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) return static_cast<int64_t>(a) == static_cast<int64_t>(b);
  else if constexpr (std::is_same_v<DA, DB> && requires { a == b; }) return a == b;
  else if constexpr (std::is_same_v<DA, AlVal> || std::is_same_v<DB, AlVal>) return AlVal(a) == AlVal(b);
  else { (void)a; (void)b; return false; }
}
template <typename H, typename T> inline auto al_cons(H&& h, const T& t) {
  using DT = std::decay_t<T>;
  if constexpr (requires { t.begin(); t.end(); t.size(); typename DT::value_type; requires !std::is_same_v<DT, std::string>; }) {
    using E = typename DT::value_type;
    if constexpr (std::is_constructible_v<E, H>) {
      DT r; r.reserve(t.size() + 1); r.push_back(E(std::forward<H>(h))); r.insert(r.end(), t.begin(), t.end()); return r;
    } else if constexpr (requires { h.has_value(); *h; requires std::is_constructible_v<E, decltype(*h)>; }) {
      DT r; r.reserve(t.size() + 1); r.push_back(h.has_value() ? E(*h) : E{}); r.insert(r.end(), t.begin(), t.end()); return r;
    } else { return AlPair{AlVal(std::forward<H>(h)), AlVal(t)}; }
  } else { return AlPair{AlVal(std::forward<H>(h)), AlVal(t)}; }
}
template <typename C> inline auto al_head(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.first; xs.second; }) return xs.first;
  else if constexpr (requires { xs.head; }) return xs.head;
  else if constexpr (requires { xs.front(); xs.empty(); } && !std::is_same_v<D, std::string>) return xs.empty() ? typename D::value_type{} : static_cast<typename D::value_type>(xs.front());
  else { (void)xs; return AlVal{}; }
}
template <typename C> inline auto al_tail(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.first; xs.second; }) return xs.second;
  else if constexpr (requires { xs.tail; }) return xs.tail;
  else if constexpr (requires { xs.begin(); xs.end(); xs.empty(); } && !std::is_same_v<D, std::string>) {
    if (xs.empty()) return D{};
    auto it = xs.begin(); ++it;
    return D(it, xs.end());
  } else { (void)xs; return AlVal{}; }
}
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

/// Stage-0 tail-recursive list append preserving element order without stack growth.
[[nodiscard]] AlVal xa_air_rt_w2p_append(auto xs, auto ys) {
  return xa_obj_wasm_bs(al_reverse(xs), ys);
}

/// Tail-recursively folds a list of routine groups into a single reversed accumulator.
[[nodiscard]] AlVal xa_air_rt_w2p_concat_rev(auto groups, auto acc) {
  if (al_is_null(groups)) {
    return acc;
  } else {
    return xa_air_rt_w2p_concat_rev(al_tail(groups), xa_obj_wasm_bs(al_head(groups), acc));
  }
}

/// Flattens Wave 2 Parallel routine-group lists in declaration order.
[[nodiscard]] AlVal xa_air_rt_w2p_concat(auto groups) {
  return al_reverse(xa_air_rt_w2p_concat_rev(groups, nullptr));
}

/// Builds the 256-byte ASCII lowercase map rt_intern_buf_ptr folds 1..4-byte names through (A-Z -> a-z, every
/// other byte unchanged, matching rt_w2p_copy_lower) in reverse countdown order.
[[nodiscard]] AlVal xa_air_rt_w2p_lc256_rev(auto i, auto acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    return xa_air_rt_w2p_lc256_rev(
      (i - int64_t{1}),
      al_cons(al_if(((i < int64_t{65}) || (i > int64_t{90})), [&]() { return i; }, [&]() { return (i + int64_t{32}); }), acc)
    );
  }
}

/// Appends 8 little-endian mask bytes for one entry of rt_d_w2p_mask8 (low k bytes 255, high 8-k bytes 0).
[[nodiscard]] AlVal xa_air_rt_w2p_mask8_entry_rev(auto k, auto b, auto acc) {
  if (b < int64_t{0}) {
    return acc;
  } else {
    return xa_air_rt_w2p_mask8_entry_rev(
      k,
      (b - int64_t{1}),
      al_cons(((b < k) ? int64_t{255} : int64_t{0}), acc)
    );
  }
}

/// Builds the 64-byte little-endian u64 mask table rt_d_w2p_mask8[0..7] = (1 << (8*k)) - 1 for branchless 1..7B loads.
[[nodiscard]] AlVal xa_air_rt_w2p_mask8_rev(auto k, auto acc) {
  if (k < int64_t{0}) {
    return acc;
  } else {
    return xa_air_rt_w2p_mask8_rev(
      (k - int64_t{1}),
      xa_air_rt_w2p_mask8_entry_rev(k, int64_t{7}, acc)
    );
  }
}

/// Public export returning Wave 2 Parallel static (data ...) forms: actor/future/network errors,
/// monitor/result symbols, ALNODE02 handshake tags, /proc or /sys paths, and the symbol-interning lowercase/mask maps.
[[nodiscard]] AlVal xa_air_rt_w2p_data() {
  return al_cons(al_list(
    al_sym("data"),
    "rt_d_w2p_lc256",
    "raw",
    xa_air_rt_w2p_lc256_rev(int64_t{255}, nullptr)
  ), al_cons(al_list(
    al_sym("data"),
    "rt_d_w2p_mask8",
    "raw",
    xa_air_rt_w2p_mask8_rev(int64_t{7}, nullptr)
  ), sexp(
    sexp(al_sym("data"), "rt_d_w2p_msg_not_pid", "string", "Expected pid\n"),
    sexp(
      al_sym("data"),
      "rt_d_w2p_msg_pid_rng",
      "string",
      "make-pid expects node and local ids in 0..4294967295\n"
    ),
    sexp(al_sym("data"), "rt_d_w2p_msg_not_fut", "string", "Expected future\n"),
    sexp(
      al_sym("data"),
      "rt_d_w2p_msg_msg_err",
      "string",
      "Message encoding/decoding error"
    ),
    sexp(al_sym("data"), "rt_d_w2p_msg_unser", "string", "Unserializable message value\n"),
    sexp(al_sym("data"), "rt_d_w2p_msg_clone_err", "string", "Thread spawn/pool error"),
    sexp(
      al_sym("data"),
      "rt_d_w2p_msg_jit_spawn",
      "string",
      "spawn is not allowed inside xa-jit-call"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w2p_spawn_list",
      "string",
      "spawn: expected proper list, got "
    ),
    sexp(al_sym("data"), "rt_d_w2p_msg_net_err", "string", "Actor network error"),
    sexp(
      al_sym("data"),
      "rt_d_w2p_msg_sb_fut",
      "string",
      "Cannot force pending future inside sandbox"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w2p_msg_cookie",
      "string",
      "node-listen/node-connect require env ALIEN_NODE_COOKIE (shared secret, 16..256 bytes)\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w2p_msg_bind",
      "string",
      "ALIEN_NODE_BIND must be a dotted-quad IPv4 address (node-listen binds 127.0.0.1 by default)\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w2p_msg_nc_cap",
      "string",
      "node-connect: listener closed or refused the connection (listener at capacity, or not an Alien node); retry later\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w2p_msg_nc_to",
      "string",
      "node-connect: timed out waiting for the listener's handshake greeting (not an Alien node, or listener overloaded)\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w2p_msg_nc_sh",
      "string",
      "node-connect: truncated handshake greeting (listener closed the connection or timed out mid-greeting; not an Alien node?)\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w2p_msg_nc_rst",
      "string",
      "node-connect: network error while reading the listener's handshake greeting (connection reset)\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w2p_msg_auth",
      "string",
      "node-connect: peer failed ALIEN_NODE_COOKIE authentication (wrong cookie, not an Alien node, or handshake timeout)\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w2p_msg_id0",
      "string",
      "node-listen/node-connect: node ids 0 (the local alias of pids minted before node-listen) and 4294967295 (unroutable remote pids) are reserved; use 1..4294967294\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w2p_msg_xfer_big",
      "string",
      "Task value too large to transfer between threads (over 512 MiB)\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w2p_msg_xfer_cell",
      "string",
      "Task value holds a mutable cell and cannot be transferred between threads\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w2p_msg_xfer_bad",
      "string",
      "Task value has a corrupt object header\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w2p_eb_escape",
      "string",
      "ext-bytes: cannot escape thread-local host-mapped view\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_w2p_msg_intern_heap",
      "string",
      "rt_intern_buf: on-heap buffer > 512 bytes"
    ),
    sexp(al_sym("data"), "rt_d_w2p_sym_ok", "string", "ok"),
    sexp(al_sym("data"), "rt_d_w2p_sym_err", "string", "err"),
    sexp(al_sym("data"), "rt_d_w2p_sym_down", "string", "down"),
    sexp(al_sym("data"), "rt_d_w2p_sym_normal", "string", "normal"),
    sexp(al_sym("data"), "rt_d_w2p_sym_error", "string", "error"),
    sexp(al_sym("data"), "rt_d_w2p_sym_noproc", "string", "noproc"),
    sexp(
      al_sym("data"),
      "rt_d_w2p_nsec_magic",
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
      "rt_d_w2p_nsec_lbl_c",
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
      "rt_d_w2p_nsec_lbl_s",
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
    ),
    sexp(al_sym("data"), "rt_d_w2p_env_cookie", "raw", "ALIEN_NODE_COOKIE="),
    sexp(al_sym("data"), "rt_d_w2p_env_bind", "raw", "ALIEN_NODE_BIND="),
    sexp(al_sym("data"), "rt_d_w2p_env_max_workers", "raw", "ALIEN_POOL_MAX_WORKERS="),
    sexp(al_sym("data"), "rt_d_w2p_thread_status", "raw", "/proc/thread-self/status"),
    sexp(al_sym("data"), "rt_d_w2p_cpu_online", "raw", "/sys/devices/system/cpu/online"),
    sexp(al_sym("data"), "rt_d_w2p_proc_task", "raw", "/proc/self/task/"),
    sexp(al_sym("data"), "rt_d_w2p_localhost", "raw", "localhost")
  )));
}

/// Alien-S let* bindings for t = w & 0x7f.. and out = the i64 variable w with every ASCII A-Z byte lane folded to
/// a-z: the lane test ((t + 0x3f..) ^ (t + 0x25..)) & ~(w | 0x7f..) is branch-free and exact for all 256 byte
/// values (lanes >= 0x80 never fold), matching rt_w2p_copy_lower and rt_d_w2p_lc256.
[[nodiscard]] AlVal xa_air_rt_w2p_lc_binds(auto w, auto tv, auto out) {
  return al_list(
    al_list(tv, al_sym("i64"), al_list(al_sym("and"), w, int64_t{9187201950435737471LL})),
    al_list(
      out,
      al_sym("i64"),
      al_list(
        al_sym("or"),
        w,
        al_list(
          al_sym("shr"),
          al_list(
            al_sym("and"),
            al_list(
              al_sym("xor"),
              al_list(al_sym("+"), tv, int64_t{4557430888798830399LL}),
              al_list(al_sym("+"), tv, int64_t{2676586395008836901LL})
            ),
            al_list(
              al_sym("xor"),
              al_list(al_sym("or"), w, int64_t{9187201950435737471LL}),
              int64_t{-1}
            )
          ),
          int64_t{2}
        )
      )
    )
  );
}

/// Alien-S let* bindings of the 2..4-byte class word lw: without fold, raw little-endian bytes (using a masked i32
/// load for k=3 when str-safe guarantees an Alien string with NUL terminator); with fold, SWAR-lowercased in place.
[[nodiscard]] AlVal xa_air_rt_w2p_cls_binds(auto fold, auto str_safe, auto k) {
  const auto raw_expr = [&]() -> AlVal {
    if (k == int64_t{2}) {
      return sexp(
        al_sym("zext"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i16"), al_sym("bp"), int64_t{0})
      );
    } else if (k == int64_t{3}) {
      if (al_truthy(str_safe)) {
        return sexp(
          al_sym("and"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), al_sym("bp"), int64_t{0})
          ),
          int64_t{16777215}
        );
      } else {
        return sexp(
          al_sym("or"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i16"), al_sym("bp"), int64_t{0})
          ),
          sexp(
            al_sym("shl"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("bp"), int64_t{2})
            ),
            int64_t{16}
          )
        );
      }
    } else {
      return sexp(
        al_sym("zext"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i32"), al_sym("bp"), int64_t{0})
      );
    }
  }();
  if (al_truthy(fold)) {
    return al_cons(al_list(al_sym("w"), al_sym("i64"), raw_expr), xa_air_rt_w2p_lc_binds(al_sym("w"), al_sym("t1"), al_sym("lw")));
  } else {
    return al_list(al_list(al_sym("lw"), al_sym("i64"), raw_expr));
  }
}

/// Alien-S statements probing the symbol table with hash h bound by the enclosing let*: load the bucket head (plain
/// indexed load on x86-64, whose loads already have acquire order; load-acq elsewhere), filter each node by its
/// inline 64-bit hash [cur+16] == h before chasing nvp = [cur+8] (eliminating name-string cache misses on collisions).
/// When `peel` is non-nil (hot raw paths), peel the head node so first-hit lookups fall straight through.
[[nodiscard]] AlVal xa_air_rt_w2p_sym_probe_opt(auto peel, auto match, auto miss) {
  const auto probe = al_list(
    al_sym("if"),
    sexp(
      al_sym("=="),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("cur")),
        int64_t{16}
      ),
      al_sym("h")
    ),
    al_list(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("nvp"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
          )
        )
      ),
      al_list(
        al_sym("if"),
        match,
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("cur"), int64_t{3}))
        )
      )
    )
  );
  const auto next = sexp(
    al_sym("set!"),
    al_sym("cur"),
    sexp(
      al_sym("load-acq"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("cur")),
      int64_t{24}
    )
  );
  return al_list(
    sexp(
      al_sym("impl"),
      sexp(
        al_sym("x86-64"),
        sexp(
          al_sym("set!"),
          al_sym("cur"),
          sexp(
            al_sym("loadx"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
                int64_t{0}
              )
            ),
            sexp(al_sym("and"), al_sym("h"), int64_t{16383}),
            int64_t{8},
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("portable"),
        sexp(
          al_sym("set!"),
          al_sym("cur"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
                  int64_t{0}
                ),
                sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("h"), int64_t{16383}), int64_t{3})
              )
            ),
            int64_t{0}
          )
        )
      )
    ),
    [&]() -> AlVal {
      if (al_truthy(peel)) {
        return al_list(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
          al_list(
            al_sym("progn"),
            probe,
            next,
            al_list(al_sym("while"), sexp(al_sym("!="), al_sym("cur"), int64_t{0}), probe, next)
          )
        );
      } else {
        return al_list(al_sym("while"), sexp(al_sym("!="), al_sym("cur"), int64_t{0}), probe, next);
      }
    }(),
    miss
  );
}

/// Default hot symbol-table probe with peeled head node.
[[nodiscard]] AlVal xa_air_rt_w2p_sym_probe(auto match, auto miss) {
  return xa_air_rt_w2p_sym_probe_opt(true, match, miss);
}

/// Alien-S let* bindings computing `out` = non-zero iff any byte lane of qword `w` is an ASCII uppercase letter A-Z.
[[nodiscard]] AlVal xa_air_rt_w2p_up_binds(auto w, auto tv, auto out) {
  return al_list(
    al_list(tv, al_sym("i64"), al_list(al_sym("and"), w, int64_t{9187201950435737471LL})),
    al_list(
      out,
      al_sym("i64"),
      al_list(
        al_sym("and"),
        al_list(
          al_sym("xor"),
          al_list(al_sym("+"), tv, int64_t{4557430888798830399LL}),
          al_list(al_sym("+"), tv, int64_t{2676586395008836901LL})
        ),
        al_list(
          al_sym("xor"),
          al_list(al_sym("or"), w, int64_t{9187201950435737471LL}),
          int64_t{-1}
        )
      )
    )
  );
}

/// Miss statement of a class lookup: case-folding lookups insert directly through rt_intern_buf_miss; raw lookups
/// tailcall compact cold helpers (rt_w2p_short_miss / rt_w2p_long_miss) that check ASCII A-Z once instead of
/// duplicating SWAR uppercase checks into every length arm, keeping hot lookup routines compact for I-cache and ELF diet.
[[nodiscard]] AlVal xa_air_rt_w2p_cls_miss(auto fold, auto nlen, auto twin, auto up_kind) {
  const auto ins = al_list(
    al_sym("tailcall"),
    "rt_intern_buf_miss",
    sexp(al_sym("ptr->i64"), al_sym("bp")),
    nlen,
    sexp(al_sym("and"), al_sym("h"), int64_t{16383}),
    al_sym("h")
  );
  const auto retry = al_list(al_sym("tailcall"), twin, sexp(al_sym("ptr->i64"), al_sym("bp")), al_sym("n"));
  if (al_truthy(fold)) {
    return ins;
  } else if (al_equal(up_kind, al_sym("byte"))) {
    return al_list(
      al_sym("if"),
      sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("lw"), int64_t{65}), int64_t{26}),
      retry,
      ins
    );
  } else if (al_equal(up_kind, al_sym("w1"))) {
    return al_list(
      al_sym("tailcall"),
      "rt_w2p_short_miss",
      sexp(al_sym("ptr->i64"), al_sym("bp")),
      nlen,
      al_sym("lw"),
      al_sym("h")
    );
  } else if (al_equal(up_kind, al_sym("w2"))) {
    return al_list(
      al_sym("tailcall"),
      "rt_w2p_long_miss",
      sexp(al_sym("ptr->i64"), al_sym("bp")),
      al_sym("n"),
      al_sym("lw"),
      al_sym("b"),
      al_sym("h")
    );
  } else {
    return retry;
  }
}

/// One 1-imul keyed bijective lookup for 0..4B classes (where input fits in 32 bits and multiplier y is independent
/// of input bytes, so m = (x_expr ^ seed) * (y_expr | 1), h = m ^ (m >> 32) achieves full SAC avalanche across all
/// bucket/HAMT bits without 128-bit mul/umulh), then probes the bucket for `match` or runs `miss`.
[[nodiscard]] AlVal xa_air_rt_w2p_sym_lookup_short(auto peel, auto binds, auto x_expr, auto y_expr, auto match, auto miss) {
  return al_cons(al_sym("let*"), al_cons(xa_air_rt_w2p_append(
    binds,
    al_list(
      sexp(
        al_sym("seed"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
          int64_t{0}
        )
      ),
      al_list(
        al_sym("hm"),
        al_sym("i64"),
        al_list(
          al_sym("*"),
          al_list(al_sym("xor"), x_expr, al_sym("seed")),
          al_list(al_sym("or"), y_expr, int64_t{1})
        )
      ),
      sexp(
        al_sym("h"),
        al_sym("i64"),
        sexp(al_sym("xor"), al_sym("hm"), sexp(al_sym("shr"), al_sym("hm"), int64_t{32}))
      ),
      sexp(al_sym("cur"), al_sym("i64"), int64_t{0})
    )
  ), xa_air_rt_w2p_sym_probe_opt(peel, match, miss)));
}

/// One 128-bit wymix lookup for 5..16B names (64-bit packed inputs needing full 128-bit product mixing):
/// m = wymix(lw ^ seed, y), h = m ^ (m >> 32), then probes the bucket for `match` or runs `miss`.
[[nodiscard]] AlVal xa_air_rt_w2p_sym_lookup(auto peel, auto binds, auto y, auto match, auto miss) {
  return al_cons(al_sym("let*"), al_cons(xa_air_rt_w2p_append(
    binds,
    al_list(
      sexp(
        al_sym("seed"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
          int64_t{0}
        )
      ),
      sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("xor"), al_sym("lw"), al_sym("seed"))),
      al_list(al_sym("y"), al_sym("i64"), y),
      sexp(
        al_sym("hm"),
        al_sym("i64"),
        sexp(
          al_sym("xor"),
          sexp(al_sym("*"), al_sym("x"), al_sym("y")),
          sexp(al_sym("umulh"), al_sym("x"), al_sym("y"))
        )
      ),
      sexp(
        al_sym("h"),
        al_sym("i64"),
        sexp(al_sym("xor"), al_sym("hm"), sexp(al_sym("shr"), al_sym("hm"), int64_t{32}))
      ),
      sexp(al_sym("cur"), al_sym("i64"), int64_t{0})
    )
  ), xa_air_rt_w2p_sym_probe_opt(peel, match, miss)));
}

/// Match test of the 1..4-byte classes: the stored name has length nlen and its word `sword` equals lw.
[[nodiscard]] AlVal xa_air_rt_w2p_sym_match(auto nlen, auto sword) {
  return al_list(
    al_sym("and"),
    al_list(
      al_sym("=="),
      sexp(al_sym("load"), al_sym("i64"), al_sym("nvp"), int64_t{6}),
      nlen
    ),
    al_list(al_sym("=="), sword, al_sym("lw"))
  );
}

/// Alien-S dispatch over length classes 0..7 for bp and n < 8 (when long-opt is non-nil, n >= 8 branches to long-opt).
/// 0..4B hashes lw with 1-imul keyed mix; 5..7B packs the overlapping u32 halves into 64-bit lw and hashes with
/// 128-bit wymix(lw ^ seed, seed + K + n) for unbiased SAC across all bits; fold=t SWAR-lowercases first.
[[nodiscard]] AlVal xa_air_rt_w2p_intern_short_classes(auto fold, auto str_safe, auto long_opt) {
  const auto peel = al_and((!al_truthy(fold)), [&]() -> AlVal { return str_safe; });
  const auto cls4_7 = al_list(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("n"), int64_t{4}),
    xa_air_rt_w2p_sym_lookup_short(
      peel,
      xa_air_rt_w2p_cls_binds(fold, str_safe, int64_t{4}),
      al_sym("lw"),
      sexp(al_sym("+"), al_sym("seed"), int64_t{2135587865}),
      xa_air_rt_w2p_sym_match(
        int64_t{4},
        sexp(
          al_sym("zext"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i32"), al_sym("nvp"), int64_t{14})
        )
      ),
      xa_air_rt_w2p_cls_miss(fold, int64_t{4}, "rt_w2p_intern_fold", al_sym("w1"))
    ),
    xa_air_rt_w2p_sym_lookup(
      peel,
      [&]() -> AlVal {
        if (al_truthy(fold)) {
          return al_cons(sexp(
            al_sym("w0"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("bp"), int64_t{0})
              ),
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    sexp(al_sym("ptr+"), al_sym("bp"), al_sym("n")),
                    int64_t{-4}
                  )
                ),
                int64_t{32}
              )
            )
          ), xa_air_rt_w2p_lc_binds(al_sym("w0"), al_sym("t1"), al_sym("lw")));
        } else {
          return sexp(
            sexp(
              al_sym("lw"),
              al_sym("i64"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("bp"), int64_t{0})
                ),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("ptr+"), al_sym("bp"), al_sym("n")),
                      int64_t{-4}
                    )
                  ),
                  int64_t{32}
                )
              )
            )
          );
        }
      }(),
      sexp(al_sym("+"), sexp(al_sym("+"), al_sym("seed"), al_sym("n")), int64_t{2135587861}),
      sexp(
        al_sym("and"),
        sexp(
          al_sym("=="),
          sexp(al_sym("load"), al_sym("i64"), al_sym("nvp"), int64_t{6}),
          al_sym("n")
        ),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("nvp"), int64_t{14})
            ),
            sexp(
              al_sym("shl"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i32"),
                  sexp(al_sym("ptr+"), al_sym("nvp"), al_sym("n")),
                  int64_t{10}
                )
              ),
              int64_t{32}
            )
          ),
          al_sym("lw")
        )
      ),
      xa_air_rt_w2p_cls_miss(fold, al_sym("n"), "rt_w2p_intern_fold", al_sym("w1"))
    )
  );
  return al_list(
    al_sym("if"),
    sexp(al_sym("u<"), al_sym("n"), int64_t{4}),
    al_list(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("n"), int64_t{3}),
      xa_air_rt_w2p_sym_lookup_short(
        peel,
        xa_air_rt_w2p_cls_binds(fold, str_safe, int64_t{3}),
        al_sym("lw"),
        sexp(al_sym("+"), al_sym("seed"), int64_t{2135587864}),
        xa_air_rt_w2p_sym_match(
          int64_t{3},
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), al_sym("nvp"), int64_t{14})
          )
        ),
        xa_air_rt_w2p_cls_miss(fold, int64_t{3}, "rt_w2p_intern_fold", al_sym("w1"))
      ),
      al_list(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("n"), int64_t{2}),
        xa_air_rt_w2p_sym_lookup_short(
          peel,
          xa_air_rt_w2p_cls_binds(fold, str_safe, int64_t{2}),
          al_sym("lw"),
          sexp(al_sym("+"), al_sym("seed"), int64_t{2135587863}),
          xa_air_rt_w2p_sym_match(
            int64_t{2},
            sexp(
              al_sym("and"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("nvp"), int64_t{14})
              ),
              int64_t{65535}
            )
          ),
          xa_air_rt_w2p_cls_miss(fold, int64_t{2}, "rt_w2p_intern_fold", al_sym("w1"))
        ),
        al_list(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("n"), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_w2p_intern_empty", sexp(al_sym("ptr->i64"), al_sym("bp"))),
          al_list(
            al_sym("let"),
            al_list(
              al_list(
                al_sym("lw"),
                al_sym("i64"),
                [&]() -> AlVal {
                  if (al_truthy(fold)) {
                    return sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i8"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2p_lc256"))
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), al_sym("bp"), int64_t{0})
                        ),
                        int64_t{1},
                        int64_t{0}
                      )
                    );
                  } else {
                    return sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("bp"), int64_t{0})
                    );
                  }
                }()
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("lw"), int64_t{116}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("tv"), al_sym("i64"), sexp(al_sym("val->i64"), sexp(al_sym("true"))))),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("tv"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("tv"), int64_t{7})
                  ),
                  sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("tv")))
                )
              )
            ),
            xa_air_rt_w2p_sym_lookup_short(
              peel,
              nullptr,
              al_sym("lw"),
              sexp(al_sym("+"), al_sym("seed"), int64_t{2135587862}),
              xa_air_rt_w2p_sym_match(
                int64_t{1},
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("nvp"), int64_t{14})
                )
              ),
              xa_air_rt_w2p_cls_miss(fold, int64_t{1}, "rt_w2p_intern_fold", al_sym("byte"))
            )
          )
        )
      )
    ),
    al_if(al_is_null(long_opt), [&]() { return cls4_7; }, [&]() { return al_list(al_sym("if"), sexp(al_sym("u>="), al_sym("n"), int64_t{8}), long_opt, cls4_7); })
  );
}

/// rt_w2p_intern_ptr_core (fold nil), the lock-free bucket-table lookup behind arbitrary-buffer interning, and its
/// case-folding twin rt_w2p_intern_fold (fold t): n >= 8 routes to rt_intern_buf_long / rt_w2p_intern_long_fold.
[[nodiscard]] AlVal xa_air_rt_w2p_intern_ptr_routine(auto fold) {
  return al_list(
    al_sym("routine"),
    (al_truthy(fold) ? "rt_w2p_intern_fold" : "rt_w2p_intern_ptr_core"),
    sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("let"),
      sexp(sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("buf")))),
      xa_air_rt_w2p_intern_short_classes(
        fold,
        nullptr,
        al_list(
          al_sym("tailcall"),
          (al_truthy(fold) ? "rt_w2p_intern_long_fold" : "rt_intern_buf_long"),
          sexp(al_sym("ptr->i64"), al_sym("bp")),
          al_sym("n")
        )
      )
    )
  );
}

/// rt_w2p_intern_str_short: compact frameless 2-arg n < 8 bucket-table lookup for known Alien string buffers
/// (miss path of rt_str_range_to_sym); omits n >= 8 and uses a masked 32-bit load for n == 3.
[[nodiscard]] AlVal xa_air_rt_w2p_intern_str_short_routine() {
  return al_list(
    al_sym("routine"),
    "rt_w2p_intern_str_short",
    sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("let"),
      sexp(sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("buf")))),
      xa_air_rt_w2p_intern_short_classes(nullptr, true, nullptr)
    )
  );
}

/// rt_str_range_to_sym, the fused (sym (slice s i j)) entry (overrides W1): frameless tag/bounds checks and
/// zero-taken-jump fall-through direct-mapped 1..7B cache hit (TC+81920, 1024x16B); 8..512B tailcalls
/// rt_intern_buf_long (probing C2 8..16B at TC+98304 and C3 17..32B at TC+106496).
[[nodiscard]] AlVal xa_air_rt_w2p_srsym_routine() {
  return sexp(
    al_sym("routine"),
    "rt_str_range_to_sym",
    sexp(
      sexp(al_sym("s"), al_sym("val")),
      sexp(al_sym("i"), al_sym("val")),
      sexp(al_sym("j"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("p"),
          al_sym("i64"),
          sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{14})
        ),
        sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("i"))),
        sexp(al_sym("wj"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("j")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(al_sym("or"), al_sym("p"), sexp(al_sym("or"), al_sym("wi"), al_sym("wj"))),
            int64_t{7}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w2p_srsym_slow",
          sexp(al_sym("i64->val"), sexp(al_sym("-"), al_sym("p"), int64_t{14})),
          sexp(al_sym("i64->val"), al_sym("wi")),
          sexp(al_sym("i64->val"), al_sym("wj"))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{-8})
          ),
          sexp(al_sym("si"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3})),
          sexp(al_sym("sj"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wj"), int64_t{3}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u>"), al_sym("si"), al_sym("sj")),
            sexp(al_sym("u>"), al_sym("sj"), al_sym("slen"))
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w2p_srsym_slow",
            sexp(al_sym("i64->val"), sexp(al_sym("-"), al_sym("p"), int64_t{14})),
            sexp(al_sym("i64->val"), al_sym("wi")),
            sexp(al_sym("i64->val"), al_sym("wj"))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("-"), al_sym("sj"), al_sym("si"))),
            sexp(al_sym("buf"), al_sym("i64"), sexp(al_sym("+"), al_sym("p"), al_sym("si")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), sexp(al_sym("-"), al_sym("n"), int64_t{1}), int64_t{7}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<="), sexp(al_sym("-"), al_sym("n"), int64_t{8}), int64_t{504}),
                sexp(al_sym("tailcall"), "rt_intern_buf_long", al_sym("buf"), al_sym("n"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("n"), int64_t{0}),
                sexp(al_sym("tailcall"), "rt_w2p_intern_empty", al_sym("buf"))
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w2p_srsym_slow",
                sexp(al_sym("i64->val"), sexp(al_sym("-"), al_sym("p"), int64_t{14})),
                sexp(al_sym("i64->val"), al_sym("wi")),
                sexp(al_sym("i64->val"), al_sym("wj"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("si"), int64_t{8}), al_sym("slen")),
            sexp(al_sym("tailcall"), "rt_w2p_intern_str_short", al_sym("buf"), al_sym("n"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("raw"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("buf")), int64_t{0})
              ),
              sexp(
                al_sym("mask"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2p_mask8"))
                  ),
                  al_sym("n"),
                  int64_t{8},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("key"),
                al_sym("i64"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("and"), al_sym("raw"), al_sym("mask")),
                  sexp(al_sym("shl"), al_sym("n"), int64_t{56})
                )
              ),
              sexp(
                al_sym("off"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("*"), al_sym("key"), int64_t{-7046029254386353131LL}),
                    int64_t{50}
                  ),
                  int64_t{16368}
                )
              ),
              sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
              sexp(
                al_sym("ep"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")),
                    sexp(al_sym("tc-load"), al_sym("gc-major-cnt"))
                  ),
                  int64_t{1}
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
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73712})),
                  int64_t{0}
                ),
                al_sym("ep")
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w2p_sym_c1_miss",
                al_sym("buf"),
                al_sym("n"),
                al_sym("key"),
                al_sym("off")
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ent"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("tc"), int64_t{81920}), al_sym("off"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("ent"), int64_t{0}),
                  al_sym("key")
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w2p_sym_c1_miss",
                  al_sym("buf"),
                  al_sym("n"),
                  al_sym("key"),
                  al_sym("off")
                )
              ),
              sexp(al_sym("ret"), sexp(al_sym("load"), al_sym("val"), al_sym("ent"), int64_t{8}))
            )
          )
        )
      )
    )
  );
}

/// rt_w2p_intern_long_core (fold nil) and its case-folding twin rt_w2p_intern_long_fold (fold t), frameless 2-arg
/// 8..16-byte bucket-table lookups hashing lw = q[0], b = q[n-8] with [cur+16]==h filter and lowercase skip-fold.
[[nodiscard]] AlVal xa_air_rt_w2p_intern_long_routine(auto fold) {
  return al_list(
    al_sym("routine"),
    (al_truthy(fold) ? "rt_w2p_intern_long_fold" : "rt_w2p_intern_long_core"),
    sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("let"),
      sexp(sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("buf")))),
      al_list(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("n"), int64_t{16}),
        al_list(
          al_sym("tailcall"),
          (al_truthy(fold) ? "rt_w2p_intern_xlong_fold" : "rt_w2p_intern_xlong"),
          sexp(al_sym("ptr->i64"), al_sym("bp")),
          al_sym("n")
        )
      ),
      xa_air_rt_w2p_sym_lookup(
        (!al_truthy(fold)),
        [&]() -> AlVal {
          if (al_truthy(fold)) {
            return al_cons(sexp(
              al_sym("wa"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{0})
            ), xa_air_rt_w2p_append(
              xa_air_rt_w2p_lc_binds(al_sym("wa"), al_sym("ta"), al_sym("lw")),
              al_cons(sexp(
                al_sym("wb"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("ptr+"), al_sym("bp"), al_sym("n")),
                  int64_t{-8}
                )
              ), xa_air_rt_w2p_lc_binds(al_sym("wb"), al_sym("tb"), al_sym("b")))
            ));
          } else {
            return sexp(
              sexp(
                al_sym("lw"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{0})
              ),
              sexp(
                al_sym("b"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("ptr+"), al_sym("bp"), al_sym("n")),
                  int64_t{-8}
                )
              )
            );
          }
        }(),
        sexp(
          al_sym("xor"),
          al_sym("b"),
          sexp(al_sym("+"), sexp(al_sym("+"), al_sym("seed"), al_sym("n")), int64_t{2135587861})
        ),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("nvp"), int64_t{6}),
            al_sym("n")
          ),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("nvp"), int64_t{14}),
            al_sym("lw")
          ),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("ptr+"), al_sym("nvp"), al_sym("n")),
              int64_t{6}
            ),
            al_sym("b")
          )
        ),
        xa_air_rt_w2p_cls_miss(fold, al_sym("n"), "rt_w2p_intern_long_fold", al_sym("w2"))
      )
    )
  );
}

/// Final let* bindings of the n >= 17-byte hash, from the last two qwords la and lb and the absorbed acc.
[[nodiscard]] AlVal xa_air_rt_w2p_sym_hash_tail() {
  return sexp(
    sexp(al_sym("xa"), al_sym("i64"), sexp(al_sym("xor"), al_sym("la"), al_sym("seed"))),
    sexp(al_sym("yb"), al_sym("i64"), sexp(al_sym("xor"), al_sym("lb"), al_sym("acc"))),
    sexp(
      al_sym("hm"),
      al_sym("i64"),
      sexp(
        al_sym("xor"),
        sexp(al_sym("*"), al_sym("xa"), al_sym("yb")),
        sexp(al_sym("umulh"), al_sym("xa"), al_sym("yb"))
      )
    ),
    sexp(
      al_sym("h"),
      al_sym("i64"),
      sexp(al_sym("xor"), al_sym("hm"), sexp(al_sym("shr"), al_sym("hm"), int64_t{32}))
    )
  );
}

/// Alien-S let* binding h, the keyed wymix hash of the n >= 17-byte name at buf, around `body`: acc = seed + K + n
/// absorbs each prefix qword before the last 16 bytes via keyed 128-bit wymix(acc, q ^ seed), then finishes with
/// 128-bit keyed wymix(q[n-16] ^ seed, q[n-8] ^ acc), h = m ^ (m >> 32).
[[nodiscard]] AlVal xa_air_rt_w2p_sym_hash_let(auto fold, auto body) {
  return al_list(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("seed"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("acc"),
        al_sym("i64"),
        sexp(al_sym("+"), sexp(al_sym("+"), al_sym("seed"), al_sym("n")), int64_t{2135587861})
      ),
      sexp(al_sym("p"), al_sym("i64"), al_sym("buf")),
      sexp(
        al_sym("e"),
        al_sym("i64"),
        sexp(al_sym("+"), al_sym("buf"), sexp(al_sym("-"), al_sym("n"), int64_t{16}))
      )
    ),
    al_list(
      al_sym("while"),
      sexp(al_sym("u<"), al_sym("p"), al_sym("e")),
      al_list(
        al_sym("let*"),
        [&]() -> AlVal {
          if (al_truthy(fold)) {
            return al_cons(sexp(
              al_sym("w"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
            ), xa_air_rt_w2p_append(
              xa_air_rt_w2p_lc_binds(al_sym("w"), al_sym("t1"), al_sym("lw")),
              sexp(sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("xor"), al_sym("lw"), al_sym("seed"))))
            ));
          } else {
            return sexp(
              sexp(
                al_sym("x"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0}),
                  al_sym("seed")
                )
              )
            );
          }
        }(),
        sexp(
          al_sym("set!"),
          al_sym("acc"),
          sexp(
            al_sym("xor"),
            sexp(al_sym("*"), al_sym("acc"), al_sym("x")),
            sexp(al_sym("umulh"), al_sym("acc"), al_sym("x"))
          )
        ),
        sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{8}))
      )
    ),
    al_cons(al_sym("let*"), al_cons([&]() -> AlVal {
      if (al_truthy(fold)) {
        return al_cons(sexp(
          al_sym("wa"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{0})
        ), xa_air_rt_w2p_append(
          xa_air_rt_w2p_lc_binds(al_sym("wa"), al_sym("ta"), al_sym("la")),
          al_cons(sexp(
            al_sym("wb"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{8})
          ), xa_air_rt_w2p_append(
            xa_air_rt_w2p_lc_binds(al_sym("wb"), al_sym("tb"), al_sym("lb")),
            xa_air_rt_w2p_sym_hash_tail()
          ))
        ));
      } else {
        return al_cons(sexp(
          al_sym("la"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{0})
        ), al_cons(sexp(
          al_sym("lb"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{8})
        ), xa_air_rt_w2p_sym_hash_tail()));
      }
    }(), body))
  );
}

/// rt_w2p_sym_hash, the case-folding n >= 17-byte name hash (rt_w2p_intern_xlong_fold and the cold string->symbol path).
[[nodiscard]] AlVal xa_air_rt_w2p_sym_hash_routine() {
  return al_list(
    al_sym("routine"),
    "rt_w2p_sym_hash",
    sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    xa_air_rt_w2p_sym_hash_let(true, sexp(sexp(al_sym("ret"), al_sym("h"))))
  );
}

/// rt_w2p_intern_xlong_core: compact frameless 2-arg bucket lookup for 17..32B names (miss path of C3 cache).
/// Handles 17..24B (3 qwords, 0 loops) and 25..32B (4 qwords, 0 loops) with [cur+16]==h filtering and zero spills.
[[nodiscard]] AlVal xa_air_rt_w2p_intern_xlong_core_routine() {
  return al_list(
    al_sym("routine"),
    "rt_w2p_intern_xlong_core",
    sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("if"),
      sexp(al_sym("u<="), al_sym("n"), int64_t{24}),
      al_list(
        al_sym("let*"),
        sexp(
          sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("buf"))),
          sexp(
            al_sym("seed"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("acc0"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("+"), al_sym("seed"), al_sym("n")), int64_t{2135587861})
          ),
          sexp(
            al_sym("x0"),
            al_sym("i64"),
            sexp(
              al_sym("xor"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{0}),
              al_sym("seed")
            )
          ),
          sexp(
            al_sym("acc1"),
            al_sym("i64"),
            sexp(
              al_sym("xor"),
              sexp(al_sym("*"), al_sym("acc0"), al_sym("x0")),
              sexp(al_sym("umulh"), al_sym("acc0"), al_sym("x0"))
            )
          ),
          sexp(
            al_sym("e"),
            al_sym("ptr"),
            sexp(al_sym("ptr+"), al_sym("bp"), sexp(al_sym("-"), al_sym("n"), int64_t{16}))
          ),
          sexp(
            al_sym("xa"),
            al_sym("i64"),
            sexp(
              al_sym("xor"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("e"), int64_t{0}),
              al_sym("seed")
            )
          ),
          sexp(
            al_sym("yb"),
            al_sym("i64"),
            sexp(
              al_sym("xor"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("e"), int64_t{8}),
              al_sym("acc1")
            )
          ),
          sexp(
            al_sym("hm"),
            al_sym("i64"),
            sexp(
              al_sym("xor"),
              sexp(al_sym("*"), al_sym("xa"), al_sym("yb")),
              sexp(al_sym("umulh"), al_sym("xa"), al_sym("yb"))
            )
          ),
          sexp(
            al_sym("h"),
            al_sym("i64"),
            sexp(al_sym("xor"), al_sym("hm"), sexp(al_sym("shr"), al_sym("hm"), int64_t{32}))
          ),
          sexp(al_sym("cur"), al_sym("i64"), int64_t{0})
        ),
        al_cons(al_sym("progn"), xa_air_rt_w2p_sym_probe_opt(
          nullptr,
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), al_sym("nvp"), int64_t{6}),
              al_sym("n")
            ),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), al_sym("nvp"), int64_t{14}),
              sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{0})
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("ptr+"), al_sym("nvp"), al_sym("n")),
                int64_t{-2}
              ),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("ptr+"), al_sym("bp"), al_sym("n")),
                int64_t{-16}
              )
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("ptr+"), al_sym("nvp"), al_sym("n")),
                int64_t{6}
              ),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("ptr+"), al_sym("bp"), al_sym("n")),
                int64_t{-8}
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w2p_xlong_miss",
            sexp(al_sym("ptr->i64"), al_sym("bp")),
            al_sym("n"),
            al_sym("h")
          )
        ))
      ),
      al_list(
        al_sym("let*"),
        sexp(
          sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("buf"))),
          sexp(
            al_sym("seed"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("acc0"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("+"), al_sym("seed"), al_sym("n")), int64_t{2135587861})
          ),
          sexp(
            al_sym("x0"),
            al_sym("i64"),
            sexp(
              al_sym("xor"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{0}),
              al_sym("seed")
            )
          ),
          sexp(
            al_sym("acc1"),
            al_sym("i64"),
            sexp(
              al_sym("xor"),
              sexp(al_sym("*"), al_sym("acc0"), al_sym("x0")),
              sexp(al_sym("umulh"), al_sym("acc0"), al_sym("x0"))
            )
          ),
          sexp(
            al_sym("x1"),
            al_sym("i64"),
            sexp(
              al_sym("xor"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{8}),
              al_sym("seed")
            )
          ),
          sexp(
            al_sym("acc2"),
            al_sym("i64"),
            sexp(
              al_sym("xor"),
              sexp(al_sym("*"), al_sym("acc1"), al_sym("x1")),
              sexp(al_sym("umulh"), al_sym("acc1"), al_sym("x1"))
            )
          ),
          sexp(
            al_sym("e"),
            al_sym("ptr"),
            sexp(al_sym("ptr+"), al_sym("bp"), sexp(al_sym("-"), al_sym("n"), int64_t{16}))
          ),
          sexp(
            al_sym("xa"),
            al_sym("i64"),
            sexp(
              al_sym("xor"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("e"), int64_t{0}),
              al_sym("seed")
            )
          ),
          sexp(
            al_sym("yb"),
            al_sym("i64"),
            sexp(
              al_sym("xor"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("e"), int64_t{8}),
              al_sym("acc2")
            )
          ),
          sexp(
            al_sym("hm"),
            al_sym("i64"),
            sexp(
              al_sym("xor"),
              sexp(al_sym("*"), al_sym("xa"), al_sym("yb")),
              sexp(al_sym("umulh"), al_sym("xa"), al_sym("yb"))
            )
          ),
          sexp(
            al_sym("h"),
            al_sym("i64"),
            sexp(al_sym("xor"), al_sym("hm"), sexp(al_sym("shr"), al_sym("hm"), int64_t{32}))
          ),
          sexp(al_sym("cur"), al_sym("i64"), int64_t{0})
        ),
        al_cons(al_sym("progn"), xa_air_rt_w2p_sym_probe_opt(
          nullptr,
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), al_sym("nvp"), int64_t{6}),
              al_sym("n")
            ),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), al_sym("nvp"), int64_t{14}),
              sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{0})
            ),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), al_sym("nvp"), int64_t{22}),
              sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{8})
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("ptr+"), al_sym("nvp"), al_sym("n")),
                int64_t{-2}
              ),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("ptr+"), al_sym("bp"), al_sym("n")),
                int64_t{-16}
              )
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("ptr+"), al_sym("nvp"), al_sym("n")),
                int64_t{6}
              ),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("ptr+"), al_sym("bp"), al_sym("n")),
                int64_t{-8}
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w2p_xlong_miss",
            sexp(al_sym("ptr->i64"), al_sym("bp")),
            al_sym("n"),
            al_sym("h")
          )
        ))
      )
    )
  );
}

/// Compact cold raw-miss helpers shared across 2..7B, 8..16B, and 17..32B symbol lookups: skip the redundant
/// case-folding bucket walk whenever the input bytes contain zero ASCII A-Z characters.
[[nodiscard]] AlVal xa_air_rt_w2p_raw_miss_routines() {
  return al_list(
    al_list(
      al_sym("routine"),
      "rt_w2p_short_miss",
      sexp(
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("lw"), al_sym("i64")),
        sexp(al_sym("h"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      al_list(
        al_sym("let*"),
        xa_air_rt_w2p_up_binds(al_sym("lw"), al_sym("tu1"), al_sym("up1")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("up1"), int64_t{0}),
          sexp(
            al_sym("tailcall"),
            "rt_intern_buf_miss",
            al_sym("buf"),
            al_sym("n"),
            sexp(al_sym("and"), al_sym("h"), int64_t{16383}),
            al_sym("h")
          ),
          sexp(al_sym("tailcall"), "rt_w2p_intern_fold", al_sym("buf"), al_sym("n"))
        )
      )
    ),
    al_list(
      al_sym("routine"),
      "rt_w2p_long_miss",
      sexp(
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("lw"), al_sym("i64")),
        sexp(al_sym("b"), al_sym("i64")),
        sexp(al_sym("h"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      al_list(
        al_sym("let*"),
        xa_air_rt_w2p_append(
          xa_air_rt_w2p_up_binds(al_sym("lw"), al_sym("tu1"), al_sym("up1")),
          xa_air_rt_w2p_up_binds(al_sym("b"), al_sym("tu2"), al_sym("up2"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("or"), al_sym("up1"), al_sym("up2")), int64_t{0}),
          sexp(
            al_sym("tailcall"),
            "rt_intern_buf_miss",
            al_sym("buf"),
            al_sym("n"),
            sexp(al_sym("and"), al_sym("h"), int64_t{16383}),
            al_sym("h")
          ),
          sexp(al_sym("tailcall"), "rt_w2p_intern_long_fold", al_sym("buf"), al_sym("n"))
        )
      )
    ),
    al_list(
      al_sym("routine"),
      "rt_w2p_xlong_miss",
      sexp(
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("h"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      al_list(
        al_sym("let"),
        sexp(
          sexp(al_sym("p"), al_sym("i64"), al_sym("buf")),
          sexp(
            al_sym("e"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("buf"), sexp(al_sym("-"), al_sym("n"), int64_t{8}))
          )
        ),
        al_list(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("p"), al_sym("e")),
          al_list(
            al_sym("let*"),
            al_cons(sexp(
              al_sym("w"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
            ), xa_air_rt_w2p_up_binds(al_sym("w"), al_sym("tu"), al_sym("u"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("u"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_w2p_intern_xlong_fold", al_sym("buf"), al_sym("n"))
            )
          ),
          sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{8}))
        ),
        al_list(
          al_sym("let*"),
          al_cons(sexp(
            al_sym("w"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{0})
          ), xa_air_rt_w2p_up_binds(al_sym("w"), al_sym("tu"), al_sym("u"))),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("u"), int64_t{0}),
            sexp(
              al_sym("tailcall"),
              "rt_intern_buf_miss",
              al_sym("buf"),
              al_sym("n"),
              sexp(al_sym("and"), al_sym("h"), int64_t{16383}),
              al_sym("h")
            ),
            sexp(al_sym("tailcall"), "rt_w2p_intern_xlong_fold", al_sym("buf"), al_sym("n"))
          )
        )
      )
    )
  );
}

/// rt_w2p_intern_xlong, the frameless n >= 17 lookup: 17..32B tailcalls loop-free hash-filtered rt_w2p_intern_xlong_core.
[[nodiscard]] AlVal xa_air_rt_w2p_intern_xlong_routine() {
  return al_list(
    al_sym("routine"),
    "rt_w2p_intern_xlong",
    sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym("u<="), al_sym("n"), int64_t{32}),
      sexp(al_sym("tailcall"), "rt_w2p_intern_xlong_core", al_sym("buf"), al_sym("n"))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("u>"), al_sym("n"), int64_t{1024}),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_w2p_sb_sym_cap")
      )
    ),
    xa_air_rt_w2p_sym_hash_let(
      nullptr,
      sexp(
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("buf"))),
            sexp(al_sym("cur"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("impl"),
            sexp(
              al_sym("x86-64"),
              sexp(
                al_sym("set!"),
                al_sym("cur"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("and"), al_sym("h"), int64_t{16383}),
                  int64_t{8},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("portable"),
              sexp(
                al_sym("set!"),
                al_sym("cur"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
                        int64_t{0}
                      ),
                      sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("h"), int64_t{16383}), int64_t{3})
                    )
                  ),
                  int64_t{0}
                )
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
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{16}
                ),
                al_sym("h")
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("nvp"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("nvp"), int64_t{6}),
                    al_sym("n")
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("ptr+"), al_sym("nvp"), al_sym("n")),
                          int64_t{-2}
                        ),
                        al_sym("la")
                      ),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("ptr+"), al_sym("nvp"), al_sym("n")),
                          int64_t{6}
                        ),
                        al_sym("lb")
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(al_sym("j"), al_sym("i64"), int64_t{0}),
                        sexp(
                          al_sym("jn"),
                          al_sym("i64"),
                          sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("n"), int64_t{9}), int64_t{3})
                        )
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("<"), al_sym("j"), al_sym("jn")),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(al_sym("loadx"), al_sym("i64"), al_sym("bp"), al_sym("j"), int64_t{8}, int64_t{0}),
                            sexp(
                              al_sym("loadx"),
                              al_sym("i64"),
                              al_sym("nvp"),
                              al_sym("j"),
                              int64_t{8},
                              int64_t{14}
                            )
                          ),
                          sexp(
                            al_sym("tailcall"),
                            "rt_w2p_intern_xlong_fold",
                            sexp(al_sym("ptr->i64"), al_sym("bp")),
                            al_sym("n")
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("cur"), int64_t{3}))
                      )
                    ),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w2p_intern_xlong_fold",
                      sexp(al_sym("ptr->i64"), al_sym("bp")),
                      al_sym("n")
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cur")),
                int64_t{24}
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w2p_intern_xlong_fold",
            sexp(al_sym("ptr->i64"), al_sym("bp")),
            al_sym("n")
          )
        )
      )
    )
  );
}

/// Case-folding n >= 17 lookup (rt_w2p_intern_xlong's retry): hashes via rt_w2p_sym_hash, then compares each
/// qword SWAR-lowercased so mixed-case long symbols hit directly without deferring to rt_w2p_intern_ci.
[[nodiscard]] AlVal xa_air_rt_w2p_intern_xlong_fold_routine() {
  return al_list(
    al_sym("routine"),
    "rt_w2p_intern_xlong_fold",
    sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("h"),
          al_sym("i64"),
          sexp(al_sym("call"), "rt_w2p_sym_hash", al_sym("buf"), al_sym("n"))
        ),
        sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("buf"))),
        sexp(al_sym("cur"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("set!"),
            al_sym("cur"),
            sexp(
              al_sym("loadx"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
                  int64_t{0}
                )
              ),
              sexp(al_sym("and"), al_sym("h"), int64_t{16383}),
              int64_t{8},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("set!"),
            al_sym("cur"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
                    int64_t{0}
                  ),
                  sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("h"), int64_t{16383}), int64_t{3})
                )
              ),
              int64_t{0}
            )
          )
        )
      ),
      al_list(
        al_sym("while"),
        sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
        al_list(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur")),
              int64_t{16}
            ),
            al_sym("h")
          ),
          al_list(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nvp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
                )
              )
            ),
            al_list(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("nvp"), int64_t{6}),
                al_sym("n")
              ),
              al_list(
                al_sym("let"),
                sexp(
                  sexp(al_sym("j"), al_sym("i64"), int64_t{0}),
                  sexp(
                    al_sym("jn"),
                    al_sym("i64"),
                    sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("n"), int64_t{1}), int64_t{3})
                  )
                ),
                al_list(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("j"), al_sym("jn")),
                  al_list(
                    al_sym("let*"),
                    al_cons(sexp(
                      al_sym("w"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i64"), al_sym("bp"), al_sym("j"), int64_t{8}, int64_t{0})
                    ), xa_air_rt_w2p_lc_binds(al_sym("w"), al_sym("t1"), al_sym("lw"))),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        al_sym("lw"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          al_sym("nvp"),
                          al_sym("j"),
                          int64_t{8},
                          int64_t{14}
                        )
                      ),
                      sexp(
                        al_sym("tailcall"),
                        "rt_w2p_intern_ci",
                        sexp(al_sym("ptr->i64"), al_sym("bp")),
                        al_sym("n"),
                        al_sym("h")
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                ),
                al_list(
                  al_sym("let*"),
                  al_cons(sexp(
                    al_sym("wt"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("ptr+"), al_sym("bp"), al_sym("n")),
                      int64_t{-8}
                    )
                  ), xa_air_rt_w2p_lc_binds(al_sym("wt"), al_sym("tt"), al_sym("lwt"))),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      al_sym("lwt"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("ptr+"), al_sym("nvp"), al_sym("n")),
                        int64_t{6}
                      )
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("cur"), int64_t{3}))
                    )
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w2p_intern_ci",
                    sexp(al_sym("ptr->i64"), al_sym("bp")),
                    al_sym("n"),
                    al_sym("h")
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("cur"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("cur")),
            int64_t{24}
          )
        )
      ),
      sexp(
        al_sym("tailcall"),
        "rt_intern_buf_miss",
        sexp(al_sym("ptr->i64"), al_sym("bp")),
        al_sym("n"),
        sexp(al_sym("and"), al_sym("h"), int64_t{16383}),
        al_sym("h")
      )
    )
  );
}

/// Part 1 of the symbol interning tail bundle assembled by xa-air-rt-w2p-sym-tail-routines: rt_w2p_sym_c1_miss .. rt_w2p_sym_c2_miss (3 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_sym_tail_part_01() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_sym_c1_miss",
      sexp(
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("key"), al_sym("i64")),
        sexp(al_sym("off"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("res"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w2p_intern_str_short", al_sym("buf"), al_sym("n"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("res")), int64_t{7}),
              int64_t{3}
            ),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{1}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_const_frozen")),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
              sexp(
                al_sym("ep"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")),
                    sexp(al_sym("tc-load"), al_sym("gc-major-cnt"))
                  ),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("cur_ep"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73712})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("cur_ep"), al_sym("ep")),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("cur_ep"), int64_t{0}),
                  sexp(
                    al_sym("memset"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{81920})),
                    sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
                    int64_t{16384}
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73712})),
                  int64_t{0},
                  al_sym("ep")
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ent"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("tc"), int64_t{81920}), al_sym("off"))
                  )
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ent"), int64_t{0}, al_sym("key")),
              sexp(al_sym("store"), al_sym("val"), al_sym("ent"), int64_t{8}, al_sym("res"))
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("res"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_sym_c1_ptr_miss",
      sexp(
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("key"), al_sym("i64")),
        sexp(al_sym("off"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("res"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w2p_intern_ptr_core", al_sym("buf"), al_sym("n"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("res")), int64_t{7}),
              int64_t{3}
            ),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{1}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_const_frozen")),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
              sexp(
                al_sym("ep"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")),
                    sexp(al_sym("tc-load"), al_sym("gc-major-cnt"))
                  ),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("cur_ep"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73712})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("cur_ep"), al_sym("ep")),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("cur_ep"), int64_t{0}),
                  sexp(
                    al_sym("memset"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{81920})),
                    sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
                    int64_t{16384}
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73712})),
                  int64_t{0},
                  al_sym("ep")
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ent"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("tc"), int64_t{81920}), al_sym("off"))
                  )
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ent"), int64_t{0}, al_sym("key")),
              sexp(al_sym("store"), al_sym("val"), al_sym("ent"), int64_t{8}, al_sym("res"))
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("res"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_sym_c2_miss",
      sexp(
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("q0"), al_sym("i64")),
        sexp(al_sym("q1"), al_sym("i64")),
        sexp(al_sym("off"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("res"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w2p_intern_long_core", al_sym("buf"), al_sym("n"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("res")), int64_t{7}),
              int64_t{3}
            ),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{1}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_const_frozen")),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
              sexp(
                al_sym("ep"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")),
                    sexp(al_sym("tc-load"), al_sym("gc-major-cnt"))
                  ),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("cur_ep"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73720})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("cur_ep"), al_sym("ep")),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("cur_ep"), int64_t{0}),
                  sexp(
                    al_sym("memset"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{98304})),
                    sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
                    int64_t{16384}
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73720})),
                  int64_t{0},
                  al_sym("ep")
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ent"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("tc"), int64_t{98304}), al_sym("off"))
                  )
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ent"), int64_t{0}, al_sym("q0")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ent"), int64_t{8}, al_sym("q1")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ent"), int64_t{16}, al_sym("n")),
              sexp(al_sym("store"), al_sym("val"), al_sym("ent"), int64_t{24}, al_sym("res"))
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("res"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_sym_c3_miss",
      sexp(
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("q0"), al_sym("i64")),
        sexp(al_sym("q1"), al_sym("i64")),
        sexp(al_sym("q2"), al_sym("i64")),
        sexp(al_sym("q3"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("res"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w2p_intern_xlong_core", al_sym("buf"), al_sym("n"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("res")), int64_t{7}),
              int64_t{3}
            ),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{1}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_const_frozen")),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
              sexp(
                al_sym("ep"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")),
                    sexp(al_sym("tc-load"), al_sym("gc-major-cnt"))
                  ),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("cur_ep"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73720})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("cur_ep"), al_sym("ep")),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("cur_ep"), int64_t{0}),
                  sexp(
                    al_sym("memset"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{98304})),
                    sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
                    int64_t{16384}
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73720})),
                  int64_t{0},
                  al_sym("ep")
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("h"),
                  al_sym("i64"),
                  sexp(
                    al_sym("*"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("xor"), al_sym("q0"), sexp(al_sym("shl"), al_sym("q1"), int64_t{5})),
                      sexp(
                        al_sym("xor"),
                        sexp(al_sym("shl"), al_sym("q2"), int64_t{11}),
                        sexp(al_sym("xor"), sexp(al_sym("shl"), al_sym("q3"), int64_t{17}), al_sym("n"))
                      )
                    ),
                    int64_t{-7046029254386353131LL}
                  )
                ),
                sexp(
                  al_sym("off"),
                  al_sym("i64"),
                  sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("h"), int64_t{51}), int64_t{8128})
                ),
                sexp(
                  al_sym("ent"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("tc"), int64_t{106496}), al_sym("off"))
                  )
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ent"), int64_t{0}, al_sym("q0")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ent"), int64_t{8}, al_sym("q1")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ent"), int64_t{16}, al_sym("q2")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ent"), int64_t{24}, al_sym("q3")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ent"), int64_t{32}, al_sym("n")),
              sexp(al_sym("store"), al_sym("val"), al_sym("ent"), int64_t{40}, al_sym("res"))
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("res"))
      )
    )
  );
}

/// Part 1b of the symbol interning tail bundle: rt_intern_buf_long, rt_intern_buf_ptr, and rt_intern_buf (3 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_sym_tail_part_01b() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_intern_buf_long",
      sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("n"), int64_t{16}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("n"), int64_t{32}),
            sexp(al_sym("tailcall"), "rt_w2p_intern_xlong", al_sym("buf"), al_sym("n"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("buf"))),
              sexp(
                al_sym("q0"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{0})
              ),
              sexp(
                al_sym("q1"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{8})
              ),
              sexp(
                al_sym("q2"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("ptr+"), al_sym("bp"), al_sym("n")),
                  int64_t{-16}
                )
              ),
              sexp(
                al_sym("q3"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("ptr+"), al_sym("bp"), al_sym("n")),
                  int64_t{-8}
                )
              ),
              sexp(
                al_sym("off"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("shr"),
                    sexp(
                      al_sym("*"),
                      sexp(
                        al_sym("xor"),
                        sexp(al_sym("xor"), al_sym("q0"), sexp(al_sym("shl"), al_sym("q1"), int64_t{5})),
                        sexp(
                          al_sym("xor"),
                          sexp(al_sym("shl"), al_sym("q2"), int64_t{11}),
                          sexp(al_sym("xor"), sexp(al_sym("shl"), al_sym("q3"), int64_t{17}), al_sym("n"))
                        )
                      ),
                      int64_t{-7046029254386353131LL}
                    ),
                    int64_t{51}
                  ),
                  int64_t{8128}
                )
              ),
              sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
              sexp(
                al_sym("ep"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")),
                    sexp(al_sym("tc-load"), al_sym("gc-major-cnt"))
                  ),
                  int64_t{1}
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
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73720})),
                  int64_t{0}
                ),
                al_sym("ep")
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w2p_sym_c3_miss",
                al_sym("buf"),
                al_sym("n"),
                al_sym("q0"),
                al_sym("q1"),
                al_sym("q2"),
                al_sym("q3")
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ent"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("tc"), int64_t{106496}), al_sym("off"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("ent"), int64_t{32}),
                    al_sym("n")
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("ent"), int64_t{0}),
                    al_sym("q0")
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("ent"), int64_t{8}),
                    al_sym("q1")
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("ent"), int64_t{16}),
                    al_sym("q2")
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("ent"), int64_t{24}),
                    al_sym("q3")
                  )
                ),
                sexp(al_sym("ret"), sexp(al_sym("load"), al_sym("val"), al_sym("ent"), int64_t{40}))
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w2p_sym_c3_miss",
                al_sym("buf"),
                al_sym("n"),
                al_sym("q0"),
                al_sym("q1"),
                al_sym("q2"),
                al_sym("q3")
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("buf"))),
          sexp(
            al_sym("q0"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{0})
          ),
          sexp(
            al_sym("q1"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("ptr+"), al_sym("bp"), al_sym("n")),
              int64_t{-8}
            )
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("shr"),
                sexp(
                  al_sym("*"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("xor"), al_sym("q0"), sexp(al_sym("shl"), al_sym("q1"), int64_t{5})),
                    al_sym("n")
                  ),
                  int64_t{-7046029254386353131LL}
                ),
                int64_t{51}
              ),
              int64_t{8160}
            )
          ),
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("ep"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("+"),
                sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")),
                sexp(al_sym("tc-load"), al_sym("gc-major-cnt"))
              ),
              int64_t{1}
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
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73720})),
              int64_t{0}
            ),
            al_sym("ep")
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w2p_sym_c2_miss",
            al_sym("buf"),
            al_sym("n"),
            al_sym("q0"),
            al_sym("q1"),
            al_sym("off")
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ent"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("+"), al_sym("tc"), int64_t{98304}), al_sym("off"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ent"), int64_t{16}),
                al_sym("n")
              ),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ent"), int64_t{0}),
                al_sym("q0")
              ),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ent"), int64_t{8}),
                al_sym("q1")
              )
            ),
            sexp(al_sym("ret"), sexp(al_sym("load"), al_sym("val"), al_sym("ent"), int64_t{24}))
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w2p_sym_c2_miss",
            al_sym("buf"),
            al_sym("n"),
            al_sym("q0"),
            al_sym("q1"),
            al_sym("off")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_intern_buf_ptr",
      sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>="), al_sym("n"), int64_t{8}),
        sexp(al_sym("tailcall"), "rt_intern_buf_long", al_sym("buf"), al_sym("n"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("n"), int64_t{0}),
        sexp(al_sym("tailcall"), "rt_w2p_intern_empty", al_sym("buf"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("buf"))),
          sexp(al_sym("raw"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<"), al_sym("n"), int64_t{4}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("n"), int64_t{3}),
            sexp(
              al_sym("set!"),
              al_sym("raw"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i16"), al_sym("bp"), int64_t{0})
                ),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("bp"), int64_t{2})
                  ),
                  int64_t{16}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("n"), int64_t{2}),
              sexp(
                al_sym("set!"),
                al_sym("raw"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i16"), al_sym("bp"), int64_t{0})
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("raw"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("bp"), int64_t{0})
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("n"), int64_t{4}),
            sexp(
              al_sym("set!"),
              al_sym("raw"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("bp"), int64_t{0})
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("raw"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("bp"), int64_t{0})
                ),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("ptr+"), al_sym("bp"), al_sym("n")),
                      int64_t{-4}
                    )
                  ),
                  sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("n"), int64_t{4}), int64_t{3})
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("key"),
              al_sym("i64"),
              sexp(al_sym("or"), al_sym("raw"), sexp(al_sym("shl"), al_sym("n"), int64_t{56}))
            ),
            sexp(
              al_sym("off"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("*"), al_sym("key"), int64_t{-7046029254386353131LL}),
                  int64_t{50}
                ),
                int64_t{16368}
              )
            ),
            sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
            sexp(
              al_sym("ep"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")),
                  sexp(al_sym("tc-load"), al_sym("gc-major-cnt"))
                ),
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73712})),
                int64_t{0}
              ),
              al_sym("ep")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ent"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("tc"), int64_t{81920}), al_sym("off"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("ent"), int64_t{0}),
                  al_sym("key")
                ),
                sexp(al_sym("ret"), sexp(al_sym("load"), al_sym("val"), al_sym("ent"), int64_t{8}))
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w2p_sym_c1_ptr_miss",
            al_sym("buf"),
            al_sym("n"),
            al_sym("key"),
            al_sym("off")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_intern_buf",
      sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("tailcall"), "rt_intern_buf_ptr", al_sym("buf"), al_sym("n"))
    )
  );
}

/// Part 2 of the symbol interning tail bundle assembled by xa-air-rt-w2p-sym-tail-routines: rt_b_string_to_symbol .. rt_w2p_srsym_slow (5 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_sym_tail_part_02() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_string_to_symbol",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_w2p_s2sym_bad")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("slen"), int64_t{8}),
            sexp(
              al_sym("tailcall"),
              "rt_intern_buf_ptr",
              sexp(al_sym("+"), al_sym("ws"), int64_t{14}),
              al_sym("slen")
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u<="), al_sym("slen"), int64_t{512}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_multicore_active")),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(al_sym(">"), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_intern_buf_long",
              sexp(al_sym("+"), al_sym("ws"), int64_t{14}),
              al_sym("slen")
            )
          ),
          sexp(al_sym("tailcall"), "rt_w2p_s2sym_cold", al_sym("s"), al_sym("slen"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_s2sym_bad",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_err_not_str"),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_sb_sym_cap",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_sandbox_mem_err"),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_s2sym_cold",
      sexp(sexp(al_sym("s"), al_sym("val")), sexp(al_sym("slen"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("slen"), int64_t{1024}),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_w2p_sb_sym_cap")
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("h"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w2p_sym_hash",
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{14}),
              al_sym("slen")
            )
          ),
          sexp(al_sym("bkt"), al_sym("i64"), sexp(al_sym("and"), al_sym("h"), int64_t{16383})),
          sexp(
            al_sym("found"),
            al_sym("val"),
            sexp(
              al_sym("call"),
              "rt_w2p_sym_find_bucket",
              al_sym("bkt"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{14}),
              al_sym("slen"),
              al_sym("h"),
              int64_t{1}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("found")), int64_t{7}),
          sexp(al_sym("ret"), al_sym("found"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("nm"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_b_string_downcase", al_sym("s"))
            ),
            sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{32})),
            sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
            sexp(
              al_sym("slot_a"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
                  int64_t{0}
                ),
                sexp(al_sym("shl"), al_sym("bkt"), int64_t{3})
              )
            ),
            sexp(
              al_sym("head"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("slot_a")),
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{8216}),
          sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{8}, al_sym("nm")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, al_sym("h")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{24}, al_sym("head")),
          sexp(
            al_sym("call-void"),
            "rt_rem_slot",
            sexp(al_sym("+"), al_sym("p"), int64_t{8}),
            sexp(al_sym("val->i64"), al_sym("nm"))
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("slot_a")),
            int64_t{0},
            al_sym("p")
          ),
          sexp(al_sym("call-void"), "rt_w2p_sym_young", al_sym("bkt")),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{3}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_srsym_slow",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("i"), al_sym("val")),
        sexp(al_sym("j"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("i"))),
          sexp(al_sym("wj"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("j")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wj"), int64_t{7}), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_prim_oob"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("si"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3})),
            sexp(al_sym("sj"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wj"), int64_t{3})),
            sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
            sexp(al_sym("ts"), al_sym("i64"), sexp(al_sym("and"), al_sym("ws"), int64_t{7})),
            sexp(al_sym("slen"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("is_slice"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ts"), int64_t{2}),
            sexp(
              al_sym("set!"),
              al_sym("slen"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("ts"), int64_t{5}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{5})),
                      int64_t{0}
                    ),
                    int64_t{248}
                  ),
                  int64_t{200}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("slen"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{5})),
                    int64_t{24}
                  )
                ),
                sexp(al_sym("set!"), al_sym("is_slice"), int64_t{1})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_err_not_str"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("si"), int64_t{0}),
              sexp(al_sym(">"), al_sym("si"), al_sym("sj")),
              sexp(al_sym(">"), al_sym("sj"), al_sym("slen"))
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("rlen"), al_sym("i64"), sexp(al_sym("-"), al_sym("sj"), al_sym("si")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("rlen"), int64_t{512}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("src"), al_sym("i64"), int64_t{0})),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("is_slice"), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("src"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2}),
                        int64_t{16}
                      ),
                      al_sym("si")
                    )
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("sp"),
                        al_sym("ptr"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{5})
                        )
                      ),
                      sexp(
                        al_sym("bstr"),
                        al_sym("val"),
                        sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{8})
                      ),
                      sexp(
                        al_sym("off"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("src"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bstr")), int64_t{2}),
                          sexp(al_sym("+"), int64_t{16}, al_sym("off"))
                        ),
                        al_sym("si")
                      )
                    )
                  )
                ),
                sexp(al_sym("tailcall"), "rt_intern_buf_ptr", al_sym("src"), al_sym("rlen"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("tmp"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_str_range_to_str", al_sym("s"), al_sym("i"), al_sym("j"))
                  )
                ),
                sexp(al_sym("tailcall"), "rt_b_string_to_symbol", al_sym("tmp"))
              )
            )
          )
        )
      )
    )
  );
}

/// Assembles the trailing symbol cache miss, intern-buf, and string->symbol routines.
[[nodiscard]] AlVal xa_air_rt_w2p_sym_tail_routines() {
  return xa_air_rt_w2p_concat(
    al_list(
      xa_air_rt_w2p_sym_tail_part_01(),
      xa_air_rt_w2p_sym_tail_part_01b(),
      xa_air_rt_w2p_sym_tail_part_02()
    )
  );
}

/// Returns the symbol interning fast paths: rt_intern_buf_ptr, rt_w2p_intern_str_short, rt_intern_buf_long,
/// rt_w2p_intern_xlong with its 17..32B core and case-folding twins, rt_w2p_intern_empty, rt_intern_buf,
/// string->symbol, and the fused (sym (slice ...)) entry rt_str_range_to_sym with its slow path.
[[nodiscard]] AlVal xa_air_rt_w2p_sym_routines() {
  return al_cons(xa_air_rt_w2p_sym_hash_routine(), xa_air_rt_w2p_append(
    al_list(
      sexp(
        al_sym("routine"),
        "rt_w2p_intern_ci",
        sexp(
          sexp(al_sym("buf"), al_sym("i64")),
          sexp(al_sym("n"), al_sym("i64")),
          sexp(al_sym("h"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("found"),
              al_sym("val"),
              sexp(
                al_sym("call"),
                "rt_w2p_sym_find_bucket",
                sexp(al_sym("and"), al_sym("h"), int64_t{16383}),
                al_sym("buf"),
                al_sym("n"),
                al_sym("h"),
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("found")), int64_t{7}),
            sexp(al_sym("ret"), al_sym("found"))
          ),
          sexp(
            al_sym("tailcall"),
            "rt_intern_buf_miss",
            al_sym("buf"),
            al_sym("n"),
            sexp(al_sym("and"), al_sym("h"), int64_t{16383}),
            al_sym("h")
          )
        )
      ),
      xa_air_rt_w2p_intern_xlong_fold_routine()
    ),
    al_cons(al_list(
      al_sym("routine"),
      "rt_w2p_intern_empty",
      sexp(sexp(al_sym("buf"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      al_list(
        al_sym("let"),
        sexp(
          sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("buf"))),
          sexp(al_sym("lw"), al_sym("i64"), int64_t{0})
        ),
        xa_air_rt_w2p_sym_lookup_short(
          nullptr,
          nullptr,
          al_sym("lw"),
          sexp(al_sym("+"), al_sym("seed"), int64_t{2135587861}),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("nvp"), int64_t{6}),
            int64_t{0}
          ),
          xa_air_rt_w2p_cls_miss(true, int64_t{0}, nullptr, nullptr)
        )
      )
    ), xa_air_rt_w2p_append(
      xa_air_rt_w2p_raw_miss_routines(),
      al_cons(xa_air_rt_w2p_intern_xlong_core_routine(), al_cons(xa_air_rt_w2p_intern_xlong_routine(), al_cons(xa_air_rt_w2p_intern_long_routine(true), al_cons(xa_air_rt_w2p_intern_long_routine(nullptr), al_cons(xa_air_rt_w2p_intern_str_short_routine(), al_cons(xa_air_rt_w2p_intern_ptr_routine(true), al_cons(xa_air_rt_w2p_intern_ptr_routine(nullptr), al_cons(xa_air_rt_w2p_srsym_routine(), xa_air_rt_w2p_sym_tail_routines()))))))))
    ))
  ));
}

/// Part 1 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_mon_alloc .. rt_w2p_actor_send_if_alive (7 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_actor_part_01() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_mon_alloc",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_mon_fl_lock")),
          sexp(
            al_sym("fl"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_mon_freelist"))
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("fl"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("n"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("fl"),
                int64_t{0},
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("n")), int64_t{8})
              ),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
              sexp(al_sym("ret"), al_sym("n"))
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
        sexp(al_sym("ret"), sexp(al_sym("call"), "rt_perm_alloc", int64_t{16}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_mon_free",
      sexp(sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("n"), int64_t{0}), sexp(al_sym("ret"))),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_mon_fl_lock")),
          sexp(
            al_sym("fl"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_mon_freelist"))
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("n")),
          int64_t{8},
          sexp(al_sym("load"), al_sym("i64"), al_sym("fl"), int64_t{0})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("fl"), int64_t{0}, al_sym("n")),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_actor_ensure_self",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("cur_act"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{264})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("cur_act"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("cur_act"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("tk"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("thread-kind"))),
            sexp(
              al_sym("nid"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
                int64_t{0}
              )
            ),
            sexp(al_sym("lid"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("set!"),
            al_sym("lid"),
            sexp(al_sym("and"), al_sym("tk"), int64_t{4294967295LL})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("lid"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("set!"),
                al_sym("lid"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{0}),
                  sexp(al_sym("call"), "rt_w2p_alloc_local_id"),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("tc-store"),
                al_sym("thread-kind"),
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("nid"), int64_t{32}), al_sym("lid"))
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("act"), al_sym("i64"), sexp(al_sym("call"), "rt_perm_alloc", int64_t{120}))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("act"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_gc_oom"),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(
              al_sym("memset"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
              int64_t{120}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{0},
              al_sym("lid")
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{40},
              int64_t{1}
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("alk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_actor_lock")),
                sexp(al_sym("bkt"), al_sym("i64"), sexp(al_sym("and"), al_sym("lid"), int64_t{1023})),
                sexp(
                  al_sym("slot"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("sym-addr"), "rt_actor_buckets"),
                      sexp(al_sym("shl"), al_sym("bkt"), int64_t{3})
                    )
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_spin_lock", al_sym("alk")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{8},
                sexp(al_sym("load"), al_sym("i64"), al_sym("slot"), int64_t{0})
              ),
              sexp(al_sym("store-rel"), al_sym("i64"), al_sym("slot"), int64_t{0}, al_sym("act")),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("alk"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{264})),
              int64_t{0},
              al_sym("act")
            ),
            sexp(al_sym("ret"), al_sym("act"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_actor_lookup",
      sexp(sexp(al_sym("local_id"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("lid"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("local_id"), int64_t{4294967295LL})
          ),
          sexp(al_sym("cur"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("impl"),
          sexp(
            al_sym("x86-64"),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(
                al_sym("loadx"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_actor_buckets")),
                sexp(al_sym("and"), al_sym("lid"), int64_t{1023}),
                int64_t{8},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("sym-addr"), "rt_actor_buckets"),
                    sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("lid"), int64_t{1023}), int64_t{3})
                  )
                ),
                int64_t{0}
              )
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
              al_sym("lid")
            ),
            sexp(al_sym("ret"), al_sym("cur"))
          ),
          sexp(
            al_sym("set!"),
            al_sym("cur"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur")),
              int64_t{8}
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_actor_unlink",
      sexp(sexp(al_sym("act"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("lid"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("act")), int64_t{0}),
              int64_t{4294967295LL}
            )
          ),
          sexp(al_sym("alk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_actor_lock")),
          sexp(al_sym("bkt"), al_sym("i64"), sexp(al_sym("and"), al_sym("lid"), int64_t{1023})),
          sexp(
            al_sym("slot"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("sym-addr"), "rt_actor_buckets"),
                sexp(al_sym("shl"), al_sym("bkt"), int64_t{3})
              )
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("alk")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cur"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("slot"), int64_t{0})
            ),
            sexp(al_sym("prev"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nxt"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("cur"), al_sym("act")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("prev"), int64_t{0}),
                    sexp(al_sym("store-rel"), al_sym("i64"), al_sym("slot"), int64_t{0}, al_sym("nxt")),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("prev")),
                      int64_t{8},
                      al_sym("nxt")
                    )
                  ),
                  sexp(al_sym("break"))
                )
              ),
              sexp(al_sym("set!"), al_sym("prev"), al_sym("cur")),
              sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("alk"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_actor_push_msg",
      sexp(sexp(al_sym("act"), al_sym("i64")), sexp(al_sym("msg"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ap"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("act"))),
          sexp(al_sym("mp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("msg")))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("hd"),
                al_sym("i64"),
                sexp(al_sym("load-acq"), al_sym("i64"), al_sym("ap"), int64_t{16})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("hd"), int64_t{1}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("msg")),
                sexp(al_sym("ret"))
              )
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{0}, al_sym("hd")),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
              sexp(
                al_sym("cas"),
                al_sym("i64"),
                al_sym("ap"),
                int64_t{16},
                al_sym("hd"),
                al_sym("msg")
              ),
              sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("break")))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("xadd"), al_sym("i64"), al_sym("ap"), int64_t{32}, int64_t{2}),
              int64_t{1}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("sys-void"),
            al_sym("futex"),
            sexp(al_sym("+"), al_sym("act"), int64_t{32}),
            int64_t{129},
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_actor_send_if_alive",
      sexp(sexp(al_sym("act"), al_sym("i64")), sexp(al_sym("msg"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ap"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("act"))),
          sexp(al_sym("mp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("msg")))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("hd"),
                al_sym("i64"),
                sexp(al_sym("load-acq"), al_sym("i64"), al_sym("ap"), int64_t{16})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("hd"), int64_t{1}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{0}, al_sym("hd")),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
              sexp(
                al_sym("cas"),
                al_sym("i64"),
                al_sym("ap"),
                int64_t{16},
                al_sym("hd"),
                al_sym("msg")
              ),
              sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("break")))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("xadd"), al_sym("i64"), al_sym("ap"), int64_t{32}, int64_t{2}),
              int64_t{1}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("sys-void"),
            al_sym("futex"),
            sexp(al_sym("+"), al_sym("act"), int64_t{32}),
            int64_t{129},
            int64_t{1},
            int64_t{0},
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    )
  );
}

/// Part 2 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_actor_drain_lifo .. rt_w2p_cap_copy_one (2 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_actor_part_02() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_actor_drain_lifo",
      sexp(sexp(al_sym("act"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ap"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("act"))),
          sexp(
            al_sym("cur"),
            al_sym("i64"),
            sexp(al_sym("xchg"), al_sym("i64"), al_sym("ap"), int64_t{16}, int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cur"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("rev"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nxt"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cur")),
                int64_t{0},
                al_sym("rev")
              ),
              sexp(al_sym("set!"), al_sym("rev"), al_sym("cur")),
              sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
            )
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{24}, al_sym("rev")),
          sexp(al_sym("ret"), al_sym("rev"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_cap_copy_one",
      sexp(
        sexp(al_sym("vw"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("hp"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("ob"), al_sym("i64")),
        sexp(al_sym("n_used"), al_sym("i64")),
        sexp(al_sym("memo_base"), al_sym("i64")),
        sexp(al_sym("bump_slot"), al_sym("i64")),
        sexp(al_sym("dst_tc"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("vw"), int64_t{7}))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
            sexp(al_sym("=="), al_sym("vw"), int64_t{7})
          ),
          sexp(al_sym("ret"), al_sym("vw"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("vw"), al_sym("tg"))),
            sexp(al_sym("midx"), al_sym("i64"), int64_t{-1})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
              sexp(al_sym("u>="), al_sym("obj"), al_sym("ns")),
              sexp(al_sym("u<"), al_sym("obj"), al_sym("hp"))
            ),
            sexp(
              al_sym("set!"),
              al_sym("midx"),
              sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("obj"), al_sym("ns")), int64_t{3})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                sexp(al_sym("u>="), al_sym("obj"), al_sym("os")),
                sexp(al_sym("u<"), al_sym("obj"), al_sym("ob"))
              ),
              sexp(
                al_sym("set!"),
                al_sym("midx"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("shr"), al_sym("n_used"), int64_t{3}),
                  sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("obj"), al_sym("os")), int64_t{3})
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("midx"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0}),
                      int64_t{248}
                    ),
                    int64_t{40}
                  )
                ),
                sexp(al_sym("ret"), int64_t{-1})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
                  sexp(al_sym("=="), al_sym("tg"), int64_t{5})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("hdr"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{4}), int64_t{0}),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}), int64_t{144})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("call"),
                          "rt_w2p_sbin_register_tc",
                          al_sym("dst_tc"),
                          sexp(al_sym("-"), al_sym("obj"), int64_t{16})
                        ),
                        int64_t{0}
                      ),
                      sexp(al_sym("ret"), int64_t{-3})
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0}),
                      int64_t{248}
                    ),
                    int64_t{176}
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("pend"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("obj")),
                        int64_t{16}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("pend"), int64_t{0}),
                      sexp(al_sym("!="), al_sym("pend"), int64_t{1}),
                      sexp(al_sym("!="), al_sym("pend"), int64_t{2})
                    ),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("pend"), int64_t{64})),
                      int64_t{0},
                      int64_t{1}
                    )
                  )
                )
              ),
              sexp(al_sym("ret"), al_sym("vw"))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("mp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("memo_base"), sexp(al_sym("shl"), al_sym("midx"), int64_t{3}))
                )
              ),
              sexp(
                al_sym("cached"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("cached"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("cached"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("hdr"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
                ),
                sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248})),
                sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{40})
                ),
                sexp(al_sym("ret"), int64_t{-1})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{176})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("pend"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("obj")),
                        int64_t{16}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("pend"), int64_t{0}),
                      sexp(al_sym("!="), al_sym("pend"), int64_t{1}),
                      sexp(al_sym("!="), al_sym("pend"), int64_t{2})
                    ),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("pend"), int64_t{64})),
                      int64_t{0},
                      int64_t{1}
                    )
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("bump_slot"))),
                  sexp(
                    al_sym("dst"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{0})
                  ),
                  sexp(al_sym("nv"), al_sym("i64"), sexp(al_sym("or"), al_sym("dst"), al_sym("tg")))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("bp"),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("dst"), al_sym("totb"))
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{0}, al_sym("nv")),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), al_sym("dst")),
                  sexp(al_sym("i64->ptr"), al_sym("obj")),
                  al_sym("totb")
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
                    sexp(al_sym("=="), al_sym("sub"), int64_t{176})
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("pend2"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("dst")),
                          int64_t{16}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("pend2"), int64_t{0}),
                        sexp(al_sym("!="), al_sym("pend2"), int64_t{1}),
                        sexp(al_sym("!="), al_sym("pend2"), int64_t{2})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("call"),
                            "rt_w1s_fut_weak_reg_tc",
                            al_sym("dst_tc"),
                            al_sym("dst"),
                            al_sym("pend2"),
                            int64_t{0}
                          ),
                          int64_t{0}
                        ),
                        sexp(al_sym("ret"), int64_t{-3}),
                        sexp(
                          al_sym("xadd"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("pend2"), int64_t{56})),
                          int64_t{0},
                          int64_t{1}
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("ret"), al_sym("nv"))
              )
            )
          )
        )
      )
    )
  );
}

/// Part 3 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_copy_capture .. rt_b_self (4 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_actor_part_03() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_copy_capture",
      sexp(sexp(al_sym("clo"), al_sym("val")), sexp(al_sym("dst_tc"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val"), al_sym("i64"), al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("clo"))),
          sexp(al_sym("cobj"), al_sym("i64"), sexp(al_sym("-"), al_sym("cw"), int64_t{4})),
          sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
          sexp(al_sym("hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start"))),
          sexp(al_sym("ob"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-bump"))),
          sexp(
            al_sym("in_n"),
            al_sym("b1"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
              sexp(al_sym("u>="), al_sym("cobj"), al_sym("ns")),
              sexp(al_sym("u<"), al_sym("cobj"), al_sym("hp"))
            )
          ),
          sexp(
            al_sym("in_o"),
            al_sym("b1"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("os"), int64_t{0}),
              sexp(al_sym("u>="), al_sym("cobj"), al_sym("os")),
              sexp(al_sym("u<"), al_sym("cobj"), al_sym("ob"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("not"), sexp(al_sym("or"), al_sym("in_n"), al_sym("in_o"))),
          sexp(al_sym("ret"), al_sym("clo"), int64_t{0}, int64_t{0}, int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("n_used"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("hp"), al_sym("ns"))
                ),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("+"), sexp(al_sym("-"), al_sym("hp"), al_sym("ns")), int64_t{7}),
                  int64_t{-8}
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("o_used"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("ob"), al_sym("os"))
                ),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("+"), sexp(al_sym("-"), al_sym("ob"), al_sym("os")), int64_t{7}),
                  int64_t{-8}
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("pgz"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                int64_t{16384},
                int64_t{4096}
              )
            ),
            sexp(
              al_sym("cap_sz0"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("n_used"), al_sym("o_used")), int64_t{16383}),
                  int64_t{-16384}
                ),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("n_used"), al_sym("o_used")), int64_t{4095}),
                  int64_t{-4096}
                )
              )
            ),
            sexp(
              al_sym("cap_sz"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("cap_sz0"), al_sym("pgz")),
                al_sym("pgz"),
                al_sym("cap_sz0")
              )
            ),
            sexp(
              al_sym("tot_map"),
              al_sym("i64"),
              sexp(al_sym("shl"), al_sym("cap_sz"), int64_t{1})
            ),
            sexp(
              al_sym("m"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("mmap"),
                int64_t{0},
                al_sym("tot_map"),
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
              sexp(al_sym("<="), al_sym("m"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
            ),
            sexp(al_sym("ret"), sexp(nullptr), int64_t{-3}, int64_t{0}, int64_t{0})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("memo_base"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("m"), al_sym("cap_sz"))
              ),
              sexp(
                al_sym("bump_slot"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("bump_slot")),
              int64_t{0},
              al_sym("m")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ncw"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w2p_cap_copy_one",
                    al_sym("cw"),
                    al_sym("ns"),
                    al_sym("hp"),
                    al_sym("os"),
                    al_sym("ob"),
                    al_sym("n_used"),
                    al_sym("memo_base"),
                    al_sym("bump_slot"),
                    al_sym("dst_tc")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("ncw"), int64_t{-1}),
                  sexp(al_sym("=="), al_sym("ncw"), int64_t{-3})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("m"), al_sym("tot_map")),
                  sexp(al_sym("ret"), sexp(nullptr), al_sym("ncw"), int64_t{0}, int64_t{0})
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("scan"), al_sym("i64"), al_sym("m"))),
                sexp(
                  al_sym("while"),
                  sexp(
                    al_sym("u<"),
                    al_sym("scan"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("bump_slot")),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("hdr"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("scan")),
                          int64_t{0}
                        )
                      ),
                      sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248})),
                      sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8})),
                      sexp(al_sym("sbeg"), al_sym("i64"), int64_t{0}),
                      sexp(al_sym("send"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{8}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("sbeg"), sexp(al_sym("+"), al_sym("scan"), int64_t{8})),
                        sexp(al_sym("set!"), al_sym("send"), sexp(al_sym("+"), al_sym("scan"), int64_t{24}))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("=="), al_sym("sub"), int64_t{24}),
                          sexp(al_sym("=="), al_sym("sub"), int64_t{64}),
                          sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
                          sexp(al_sym("=="), al_sym("sub"), int64_t{152}),
                          sexp(al_sym("=="), al_sym("sub"), int64_t{176}),
                          sexp(al_sym("=="), al_sym("sub"), int64_t{200})
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("sbeg"), sexp(al_sym("+"), al_sym("scan"), int64_t{8})),
                          sexp(al_sym("set!"), al_sym("send"), sexp(al_sym("+"), al_sym("scan"), int64_t{16}))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("set!"), al_sym("sbeg"), sexp(al_sym("+"), al_sym("scan"), int64_t{16})),
                            sexp(al_sym("set!"), al_sym("send"), sexp(al_sym("+"), al_sym("scan"), int64_t{24}))
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("sub"), int64_t{32}),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("set!"), al_sym("sbeg"), sexp(al_sym("+"), al_sym("scan"), int64_t{32})),
                              sexp(al_sym("set!"), al_sym("send"), sexp(al_sym("+"), al_sym("scan"), al_sym("totb")))
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("or"),
                                sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
                                sexp(al_sym("=="), al_sym("sub"), int64_t{232})
                              ),
                              sexp(
                                al_sym("progn"),
                                sexp(al_sym("set!"), al_sym("sbeg"), sexp(al_sym("+"), al_sym("scan"), int64_t{16})),
                                sexp(al_sym("set!"), al_sym("send"), sexp(al_sym("+"), al_sym("scan"), al_sym("totb")))
                              )
                            )
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("p"), al_sym("i64"), al_sym("sbeg"))),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("u<"), al_sym("p"), al_sym("send")),
                        sexp(
                          al_sym("let*"),
                          sexp(
                            sexp(
                              al_sym("ov"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
                            ),
                            sexp(
                              al_sym("nv"),
                              al_sym("i64"),
                              sexp(
                                al_sym("call"),
                                "rt_w2p_cap_copy_one",
                                al_sym("ov"),
                                al_sym("ns"),
                                al_sym("hp"),
                                al_sym("os"),
                                al_sym("ob"),
                                al_sym("n_used"),
                                al_sym("memo_base"),
                                al_sym("bump_slot"),
                                al_sym("dst_tc")
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("or"),
                              sexp(al_sym("=="), al_sym("nv"), int64_t{-1}),
                              sexp(al_sym("=="), al_sym("nv"), int64_t{-3})
                            ),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("m"), al_sym("tot_map")),
                              sexp(al_sym("ret"), sexp(nullptr), al_sym("nv"), int64_t{0}, int64_t{0})
                            )
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("p")),
                            int64_t{0},
                            al_sym("nv")
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{8}))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("scan"), sexp(al_sym("+"), al_sym("scan"), al_sym("totb")))
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("final_bump"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("bump_slot")),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("keep_end"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      al_sym("m"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("+"), sexp(al_sym("-"), al_sym("final_bump"), al_sym("m")), int64_t{16383}),
                          int64_t{-16384}
                        ),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("+"), sexp(al_sym("-"), al_sym("final_bump"), al_sym("m")), int64_t{4095}),
                          int64_t{-4096}
                        )
                      )
                    )
                  ),
                  sexp(al_sym("unmap_beg"), al_sym("i64"), al_sym("keep_end")),
                  sexp(
                    al_sym("unmap_sz"),
                    al_sym("i64"),
                    sexp(
                      al_sym("-"),
                      sexp(al_sym("+"), al_sym("m"), al_sym("tot_map")),
                      al_sym("unmap_beg")
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("unmap_sz"), int64_t{0}),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("unmap_beg"), al_sym("unmap_sz"))
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("i64->val"), al_sym("ncw")),
                  al_sym("m"),
                  al_sym("final_bump"),
                  al_sym("keep_end")
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_make_pid",
      sexp(sexp(al_sym("node"), al_sym("val")), sexp(al_sym("local"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{8}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("node"))),
          sexp(al_sym("wl"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("local")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wn"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wl"), int64_t{7}), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2p_msg_pid_rng")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("ni"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wn"), int64_t{3})),
            sexp(al_sym("li"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wl"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("ni"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("ni"), int64_t{4294967295LL}),
              sexp(al_sym("<"), al_sym("li"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("li"), int64_t{4294967295LL})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2p_msg_pid_rng")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("raw"),
                al_sym("i64"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shl"), al_sym("ni"), int64_t{32}),
                  sexp(al_sym("and"), al_sym("li"), int64_t{4294967295LL})
                )
              ),
              sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{16}))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("p")),
              int64_t{0},
              int64_t{4168}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("p")),
              int64_t{8},
              al_sym("raw")
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_pidp",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                int64_t{0}
              ),
              int64_t{248}
            ),
            int64_t{72}
          ),
          sexp(al_sym("ret"), sexp(al_sym("true")))
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_self",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{32}),
      sexp(al_sym("call"), "rt_w2p_actor_ensure_self"),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("nid"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("lid"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("tc-load"), al_sym("thread-kind")),
              int64_t{4294967295LL}
            )
          ),
          sexp(
            al_sym("raw"),
            al_sym("i64"),
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("nid"), int64_t{32}), al_sym("lid"))
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{16}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("p")),
          int64_t{0},
          int64_t{4168}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("p")),
          int64_t{8},
          al_sym("raw")
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      )
    )
  );
}

/// Part 4 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_actor_exit_cleanup (1 routine).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_actor_part_04() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_actor_exit_cleanup",
      sexp(sexp(al_sym("act"), al_sym("i64")), sexp(al_sym("err_flag"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("call-void"), "rt_w2p_actor_unlink", al_sym("act")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("mlk"), al_sym("i64"), sexp(al_sym("+"), al_sym("act"), int64_t{48})),
          sexp(al_sym("mons"), al_sym("i64"), int64_t{0})
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("mlk")),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("act")),
          int64_t{40},
          int64_t{0}
        ),
        sexp(
          al_sym("set!"),
          al_sym("mons"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("act")),
            int64_t{56}
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("act")),
          int64_t{56},
          int64_t{0}
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("mlk")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("pend_amsg"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{88}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("pend_amsg"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{88},
                int64_t{0}
              ),
              sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("pend_amsg"))
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("fcur"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{24}
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("act")),
            int64_t{24},
            int64_t{0}
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("fcur"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nxt"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("fcur")),
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("fcur")),
              sexp(al_sym("set!"), al_sym("fcur"), al_sym("nxt"))
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("lcur"),
              al_sym("i64"),
              sexp(
                al_sym("xchg"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{16},
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("lcur"), int64_t{0}),
              sexp(al_sym("!="), al_sym("lcur"), int64_t{1})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nxt"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("lcur")),
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("lcur")),
              sexp(al_sym("set!"), al_sym("lcur"), al_sym("nxt"))
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_w2p_sbin_release_all", int64_t{1}),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
          sexp(al_sym("call-void"), "rt_w1s_fut_weak_release_all", al_sym("tc"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_w2p_fut_drain_dead", al_sym("tc")),
          sexp(al_sym("call-void"), "rt_w1s_fut_weak_unmap_tab", al_sym("tc"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("mons"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("nid"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("lid"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("act")), int64_t{0}),
                  int64_t{4294967295LL}
                )
              ),
              sexp(
                al_sym("raw_pid"),
                al_sym("i64"),
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("nid"), int64_t{32}), al_sym("lid"))
              ),
              sexp(al_sym("mc"), al_sym("i64"), al_sym("mons"))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("!="), al_sym("mc"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("wid"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("mc")), int64_t{0})
                  ),
                  sexp(
                    al_sym("nxt"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("mc")), int64_t{8})
                  )
                ),
                sexp(al_sym("call-void"), "rt_w2p_mon_free", al_sym("mc")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("wact"),
                      al_sym("i64"),
                      sexp(al_sym("call"), "rt_w2p_actor_lookup", al_sym("wid"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("wact"), int64_t{0}),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("wact")),
                          int64_t{40}
                        ),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("enc"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_msg_alloc", int64_t{0}))),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("enc"), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("p"),
                              al_sym("ptr"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("enc"), int64_t{24}))
                            ),
                            sexp(al_sym("plen"), al_sym("i64"), int64_t{33})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i8"),
                            al_sym("p"),
                            int64_t{0},
                            sexp(al_sym("trunc"), al_sym("i8"), int64_t{5})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i8"),
                            al_sym("p"),
                            int64_t{1},
                            sexp(al_sym("trunc"), al_sym("i8"), int64_t{4})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i32"),
                            al_sym("p"),
                            int64_t{2},
                            sexp(al_sym("trunc"), al_sym("i32"), int64_t{4})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i8"),
                            al_sym("p"),
                            int64_t{6},
                            sexp(al_sym("trunc"), al_sym("i8"), int64_t{100})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i8"),
                            al_sym("p"),
                            int64_t{7},
                            sexp(al_sym("trunc"), al_sym("i8"), int64_t{111})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i8"),
                            al_sym("p"),
                            int64_t{8},
                            sexp(al_sym("trunc"), al_sym("i8"), int64_t{119})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i8"),
                            al_sym("p"),
                            int64_t{9},
                            sexp(al_sym("trunc"), al_sym("i8"), int64_t{110})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i8"),
                            al_sym("p"),
                            int64_t{10},
                            sexp(al_sym("trunc"), al_sym("i8"), int64_t{5})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i8"),
                            al_sym("p"),
                            int64_t{11},
                            sexp(al_sym("trunc"), al_sym("i8"), int64_t{8})
                          ),
                          sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{12}, al_sym("raw_pid")),
                          sexp(
                            al_sym("store"),
                            al_sym("i8"),
                            al_sym("p"),
                            int64_t{20},
                            sexp(al_sym("trunc"), al_sym("i8"), int64_t{5})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i8"),
                            al_sym("p"),
                            int64_t{21},
                            sexp(al_sym("trunc"), al_sym("i8"), int64_t{4})
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("err_flag"), int64_t{0}),
                            sexp(
                              al_sym("progn"),
                              sexp(
                                al_sym("store"),
                                al_sym("i32"),
                                al_sym("p"),
                                int64_t{22},
                                sexp(al_sym("trunc"), al_sym("i32"), int64_t{6})
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i8"),
                                al_sym("p"),
                                int64_t{26},
                                sexp(al_sym("trunc"), al_sym("i8"), int64_t{110})
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i8"),
                                al_sym("p"),
                                int64_t{27},
                                sexp(al_sym("trunc"), al_sym("i8"), int64_t{111})
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i8"),
                                al_sym("p"),
                                int64_t{28},
                                sexp(al_sym("trunc"), al_sym("i8"), int64_t{114})
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i8"),
                                al_sym("p"),
                                int64_t{29},
                                sexp(al_sym("trunc"), al_sym("i8"), int64_t{109})
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i8"),
                                al_sym("p"),
                                int64_t{30},
                                sexp(al_sym("trunc"), al_sym("i8"), int64_t{97})
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i8"),
                                al_sym("p"),
                                int64_t{31},
                                sexp(al_sym("trunc"), al_sym("i8"), int64_t{108})
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i8"),
                                al_sym("p"),
                                int64_t{32},
                                sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
                              ),
                              sexp(al_sym("set!"), al_sym("plen"), int64_t{33})
                            ),
                            sexp(
                              al_sym("progn"),
                              sexp(
                                al_sym("store"),
                                al_sym("i32"),
                                al_sym("p"),
                                int64_t{22},
                                sexp(al_sym("trunc"), al_sym("i32"), int64_t{5})
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i8"),
                                al_sym("p"),
                                int64_t{26},
                                sexp(al_sym("trunc"), al_sym("i8"), int64_t{101})
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i8"),
                                al_sym("p"),
                                int64_t{27},
                                sexp(al_sym("trunc"), al_sym("i8"), int64_t{114})
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i8"),
                                al_sym("p"),
                                int64_t{28},
                                sexp(al_sym("trunc"), al_sym("i8"), int64_t{114})
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i8"),
                                al_sym("p"),
                                int64_t{29},
                                sexp(al_sym("trunc"), al_sym("i8"), int64_t{111})
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i8"),
                                al_sym("p"),
                                int64_t{30},
                                sexp(al_sym("trunc"), al_sym("i8"), int64_t{114})
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i8"),
                                al_sym("p"),
                                int64_t{31},
                                sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
                              ),
                              sexp(al_sym("set!"), al_sym("plen"), int64_t{32})
                            )
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("enc")),
                            int64_t{16},
                            al_sym("plen")
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("=="),
                              sexp(al_sym("call"), "rt_w2p_actor_send_if_alive", al_sym("wact"), al_sym("enc")),
                              int64_t{0}
                            ),
                            sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("enc"))
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("mc"), al_sym("nxt"))
              )
            )
          )
        )
      )
    )
  );
}

/// Part 5 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_actor_child_entry (1 routine).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_actor_part_05() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_actor_child_entry",
      sexp(sexp(al_sym("act"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{264})),
          int64_t{0},
          al_sym("act")
        ),
        sexp(
          al_sym("impl"),
          sexp(al_sym("static"), sexp(al_sym("progn"))),
          sexp(al_sym("linux"), sexp(al_sym("call-void"), "rt_lib_thr_key_set", al_sym("tc")))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("wclo"),
              al_sym("val"),
              sexp(
                al_sym("call"),
                "rt_alloc_clo",
                sexp(al_sym("sym-addr"), "rt_w2p_apply_list_entry"),
                int64_t{0},
                int64_t{0},
                sexp(nullptr)
              )
            ),
            sexp(
              al_sym("res"),
              al_sym("val"),
              sexp(al_sym("call-rt"), "rt_b_xa_try", al_sym("wclo"))
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{63392})
            ),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("act")),
            int64_t{96},
            int64_t{0}
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("tag"),
                al_sym("val"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("res")), int64_t{5})
                  ),
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("is_err"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("call"), "rt_w2p_is_ok_sym", al_sym("tag")), int64_t{0}),
                  int64_t{0},
                  int64_t{1}
                )
              ),
              sexp(al_sym("tc1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc1"), int64_t{69632})),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
                  sexp(al_sym("nsz"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-size"))),
                  sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start"))),
                  sexp(al_sym("oe"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-end"))),
                  sexp(al_sym("alt_s"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-start"))),
                  sexp(al_sym("alt_e"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-end"))),
                  sexp(al_sym("rb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-buf"))),
                  sexp(al_sym("rc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-cap")))
                ),
                sexp(al_sym("hp-set"), int64_t{0}),
                sexp(al_sym("hl-set"), int64_t{0}),
                sexp(al_sym("tc-store"), al_sym("nursery-start"), int64_t{0}),
                sexp(al_sym("tc-store"), al_sym("nursery-end"), int64_t{0}),
                sexp(al_sym("tc-store"), al_sym("nursery-size"), int64_t{0}),
                sexp(al_sym("tc-store"), al_sym("old-start"), int64_t{0}),
                sexp(al_sym("tc-store"), al_sym("old-end"), int64_t{0}),
                sexp(al_sym("tc-store"), al_sym("old-bump"), int64_t{0}),
                sexp(al_sym("tc-store"), al_sym("old-alt-start"), int64_t{0}),
                sexp(al_sym("tc-store"), al_sym("old-alt-end"), int64_t{0}),
                sexp(al_sym("tc-store"), al_sym("remset-buf"), int64_t{0}),
                sexp(al_sym("tc-store"), al_sym("remset-count"), int64_t{0}),
                sexp(al_sym("tc-store"), al_sym("remset-cap"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                    sexp(al_sym(">"), al_sym("nsz"), int64_t{0})
                  ),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ns"), al_sym("nsz"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("oe"), al_sym("os"))
                  ),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("munmap"),
                    al_sym("os"),
                    sexp(al_sym("-"), al_sym("oe"), al_sym("os"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("alt_s"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("alt_s"), al_sym("os")),
                    sexp(al_sym("!="), al_sym("alt_s"), al_sym("ns")),
                    sexp(al_sym("u>"), al_sym("alt_e"), al_sym("alt_s"))
                  ),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("munmap"),
                    al_sym("alt_s"),
                    sexp(al_sym("-"), al_sym("alt_e"), al_sym("alt_s"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("rb"), int64_t{0}),
                    sexp(al_sym(">"), al_sym("rc"), int64_t{0})
                  ),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("munmap"),
                    al_sym("rb"),
                    sexp(al_sym("shl"), al_sym("rc"), int64_t{3})
                  )
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_w2p_actor_exit_cleanup", al_sym("act"), al_sym("is_err"))
          )
        )
      ),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("progn"))),
        sexp(
          al_sym("linux"),
          sexp(al_sym("call-void"), "rt_ffi_cleanup_unwind", int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_lib_thr_key_clear",
            sexp(al_sym("tc-load"), al_sym("base"))
          )
        ),
        sexp(al_sym("apple"), sexp(al_sym("call-void"), "rt_ffi_cleanup_unwind", int64_t{0})),
        sexp(al_sym("android"), sexp(al_sym("call-void"), "rt_ffi_cleanup_unwind", int64_t{0}))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sb"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{64}
            )
          ),
          sexp(
            al_sym("ssz"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{72}
            )
          ),
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(al_sym("tid"), al_sym("i64"), sexp(al_sym("call"), "rt_pal_thread_handle"))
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
  );
}

/// Apple impl arm of rt_b_spawn: pthread_create thread launch and actor registration.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_spawn_apple_piece() {
  return sexp(
    sexp(
      al_sym("apple"),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("semi"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_semi_sz")),
          sexp(
            al_sym("nsz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("semi"), int64_t{2097152}),
              int64_t{2097152},
              al_sym("semi")
            )
          ),
          sexp(
            al_sym("tc"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w2p_alloc_thread_tc",
              al_sym("lid"),
              int64_t{1},
              al_sym("nsz"),
              int64_t{0},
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
            sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("amsg")),
            sexp(
              al_sym("call-void"),
              "rt_fatal_str",
              sexp(al_sym("data"), "rt_d_w2p_msg_clone_err")
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(
            sexp(al_sym("c_fn"), al_sym("val")),
            sexp(al_sym("cap_b"), al_sym("i64")),
            sexp(al_sym("cap_bump"), al_sym("i64")),
            sexp(al_sym("cap_e"), al_sym("i64"))
          ),
          sexp(al_sym("call"), "rt_w2p_copy_capture", al_sym("fn"), al_sym("tc")),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("cap_b"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w2p_sbin_release_all_tc", al_sym("tc"), int64_t{1}),
              sexp(al_sym("call-void"), "rt_w1s_fut_weak_release_all", al_sym("tc"), int64_t{0}),
              sexp(al_sym("call-void"), "rt_w2p_fut_drain_dead", al_sym("tc")),
              sexp(al_sym("call-void"), "rt_w1s_fut_weak_unmap_tab", al_sym("tc")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ns0"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tc")), int64_t{16})
                  ),
                  sexp(
                    al_sym("rb0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("tc")),
                      int64_t{120}
                    )
                  ),
                  sexp(
                    al_sym("rc0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("tc")),
                      int64_t{136}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("ns0"), int64_t{0}),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ns0"), al_sym("nsz"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("rb0"), int64_t{0}),
                    sexp(al_sym(">"), al_sym("rc0"), int64_t{0})
                  ),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("munmap"),
                    al_sym("rb0"),
                    sexp(al_sym("shl"), al_sym("rc0"), int64_t{3})
                  )
                )
              ),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
              sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("amsg")),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("cap_b"), int64_t{-3}),
                sexp(al_sym("call-void"), "rt_gc_oom"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2p_msg_msg_err"))
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("cap_b"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("tp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tc")))),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{40}, al_sym("cap_b")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{48}, al_sym("cap_e")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{56}, al_sym("cap_bump")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{64}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{72}, int64_t{0})
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("ap"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("act")))),
            sexp(
              al_sym("memset"),
              al_sym("ap"),
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
              int64_t{120}
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{0}, al_sym("lid")),
            sexp(al_sym("store-rel"), al_sym("i64"), al_sym("ap"), int64_t{40}, int64_t{1}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{64}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{72}, int64_t{0}),
            sexp(al_sym("store"), al_sym("val"), al_sym("ap"), int64_t{80}, al_sym("c_fn")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{88}, al_sym("amsg")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{96}, al_sym("cap_b")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{104}, al_sym("cap_bump")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{112}, al_sym("cap_e"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("alk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_actor_lock")),
              sexp(al_sym("bkt"), al_sym("i64"), sexp(al_sym("and"), al_sym("lid"), int64_t{1023})),
              sexp(
                al_sym("slot"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("sym-addr"), "rt_actor_buckets"),
                    sexp(al_sym("shl"), al_sym("bkt"), int64_t{3})
                  )
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_spin_lock", al_sym("alk")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{8},
              sexp(al_sym("load"), al_sym("i64"), al_sym("slot"), int64_t{0})
            ),
            sexp(al_sym("store-rel"), al_sym("i64"), al_sym("slot"), int64_t{0}, al_sym("act")),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("alk"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("tid"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_pal_thread_spawn_tc_lib",
                  sexp(al_sym("sym-addr"), "rt_w2p_actor_child_entry"),
                  al_sym("act"),
                  al_sym("tc"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8})),
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("tid"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w2p_actor_unlink", al_sym("act")),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("act")),
                  int64_t{40},
                  int64_t{0}
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("lcur"),
                      al_sym("i64"),
                      sexp(
                        al_sym("xchg"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("act")),
                        int64_t{16},
                        int64_t{1}
                      )
                    )
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("lcur"), int64_t{0}),
                      sexp(al_sym("!="), al_sym("lcur"), int64_t{1})
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("nxt"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("lcur")),
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("lcur")),
                      sexp(al_sym("set!"), al_sym("lcur"), al_sym("nxt"))
                    )
                  )
                ),
                sexp(al_sym("call-void"), "rt_w2p_sbin_release_all_tc", al_sym("tc"), int64_t{1}),
                sexp(al_sym("call-void"), "rt_w1s_fut_weak_release_all", al_sym("tc"), int64_t{0}),
                sexp(al_sym("call-void"), "rt_w2p_fut_drain_dead", al_sym("tc")),
                sexp(al_sym("call-void"), "rt_w1s_fut_weak_unmap_tab", al_sym("tc")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("ns0"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tc")), int64_t{16})
                    ),
                    sexp(
                      al_sym("rb0"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("tc")),
                        int64_t{120}
                      )
                    ),
                    sexp(
                      al_sym("rc0"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("tc")),
                        int64_t{136}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("ns0"), int64_t{0}),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ns0"), al_sym("nsz"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("rb0"), int64_t{0}),
                      sexp(al_sym(">"), al_sym("rc0"), int64_t{0})
                    ),
                    sexp(
                      al_sym("sys-void"),
                      al_sym("munmap"),
                      al_sym("rb0"),
                      sexp(al_sym("shl"), al_sym("rc0"), int64_t{3})
                    )
                  )
                ),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("cap_b"), int64_t{0}),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("munmap"),
                    al_sym("cap_b"),
                    sexp(al_sym("-"), al_sym("cap_e"), al_sym("cap_b"))
                  )
                ),
                sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("amsg")),
                sexp(
                  al_sym("call-void"),
                  "rt_fatal_str",
                  sexp(al_sym("data"), "rt_d_w2p_msg_clone_err")
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("nid"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("raw"),
                  al_sym("i64"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shl"), al_sym("nid"), int64_t{32}),
                    sexp(al_sym("and"), al_sym("lid"), int64_t{4294967295LL})
                  )
                ),
                sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{16}))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("p")),
                int64_t{0},
                int64_t{4168}
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("p")),
                int64_t{8},
                al_sym("raw")
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
              )
            )
          )
        )
      )
    )
  );
}

/// Portable impl arm of rt_b_spawn: Linux clone thread launch and actor registration.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_spawn_portable_piece() {
  return sexp(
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
            sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("amsg")),
            sexp(
              al_sym("call-void"),
              "rt_fatal_str",
              sexp(al_sym("data"), "rt_d_w2p_msg_clone_err")
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("<"),
            sexp(al_sym("sys"), al_sym("mprotect"), al_sym("stk"), int64_t{4096}, int64_t{0}),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("stk"), int64_t{2097152}),
            sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("amsg")),
            sexp(
              al_sym("call-void"),
              "rt_fatal_str",
              sexp(al_sym("data"), "rt_d_w2p_msg_clone_err")
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("semi"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_semi_sz")),
            sexp(
              al_sym("nsz"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("semi"), int64_t{2097152}),
                int64_t{2097152},
                al_sym("semi")
              )
            ),
            sexp(
              al_sym("tc"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w2p_alloc_thread_tc",
                al_sym("lid"),
                int64_t{1},
                al_sym("nsz"),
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
              sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("amsg")),
              sexp(
                al_sym("call-void"),
                "rt_fatal_str",
                sexp(al_sym("data"), "rt_d_w2p_msg_clone_err")
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let-mv"),
            sexp(
              sexp(al_sym("c_fn"), al_sym("val")),
              sexp(al_sym("cap_b"), al_sym("i64")),
              sexp(al_sym("cap_bump"), al_sym("i64")),
              sexp(al_sym("cap_e"), al_sym("i64"))
            ),
            sexp(al_sym("call"), "rt_w2p_copy_capture", al_sym("fn"), al_sym("tc")),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("cap_b"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w2p_sbin_release_all_tc", al_sym("tc"), int64_t{1}),
                sexp(al_sym("call-void"), "rt_w1s_fut_weak_release_all", al_sym("tc"), int64_t{0}),
                sexp(al_sym("call-void"), "rt_w2p_fut_drain_dead", al_sym("tc")),
                sexp(al_sym("call-void"), "rt_w1s_fut_weak_unmap_tab", al_sym("tc")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("ns0"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tc")), int64_t{16})
                    ),
                    sexp(
                      al_sym("rb0"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("tc")),
                        int64_t{120}
                      )
                    ),
                    sexp(
                      al_sym("rc0"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("tc")),
                        int64_t{136}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("ns0"), int64_t{0}),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ns0"), al_sym("nsz"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("rb0"), int64_t{0}),
                      sexp(al_sym(">"), al_sym("rc0"), int64_t{0})
                    ),
                    sexp(
                      al_sym("sys-void"),
                      al_sym("munmap"),
                      al_sym("rb0"),
                      sexp(al_sym("shl"), al_sym("rc0"), int64_t{3})
                    )
                  )
                ),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("stk"), int64_t{2097152}),
                sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("amsg")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("cap_b"), int64_t{-3}),
                  sexp(al_sym("call-void"), "rt_gc_oom"),
                  sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2p_msg_msg_err"))
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("cap_b"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("tp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tc")))),
                sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{40}, al_sym("cap_b")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{48}, al_sym("cap_e")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{56}, al_sym("cap_bump")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{64}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{72}, int64_t{0})
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("ap"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("act")))),
              sexp(
                al_sym("memset"),
                al_sym("ap"),
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
                int64_t{120}
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{0}, al_sym("lid")),
              sexp(al_sym("store-rel"), al_sym("i64"), al_sym("ap"), int64_t{40}, int64_t{1}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{64}, al_sym("stk")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{72}, int64_t{2097152}),
              sexp(al_sym("store"), al_sym("val"), al_sym("ap"), int64_t{80}, al_sym("c_fn")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{88}, al_sym("amsg")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{96}, al_sym("cap_b")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{104}, al_sym("cap_bump")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{112}, al_sym("cap_e"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("alk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_actor_lock")),
                sexp(al_sym("bkt"), al_sym("i64"), sexp(al_sym("and"), al_sym("lid"), int64_t{1023})),
                sexp(
                  al_sym("slot"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("sym-addr"), "rt_actor_buckets"),
                      sexp(al_sym("shl"), al_sym("bkt"), int64_t{3})
                    )
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_spin_lock", al_sym("alk")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{8},
                sexp(al_sym("load"), al_sym("i64"), al_sym("slot"), int64_t{0})
              ),
              sexp(al_sym("store-rel"), al_sym("i64"), al_sym("slot"), int64_t{0}, al_sym("act")),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("alk"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("tid"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_pal_spawn_thread",
                    sexp(al_sym("sym-addr"), "rt_w2p_actor_child_entry"),
                    al_sym("act"),
                    al_sym("stk"),
                    int64_t{2097152},
                    al_sym("tc"),
                    int64_t{1}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("tid"), int64_t{-4096}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_w2p_actor_unlink", al_sym("act")),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{40},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("lcur"),
                        al_sym("i64"),
                        sexp(
                          al_sym("xchg"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("act")),
                          int64_t{16},
                          int64_t{1}
                        )
                      )
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("lcur"), int64_t{0}),
                        sexp(al_sym("!="), al_sym("lcur"), int64_t{1})
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("nxt"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("lcur")),
                              int64_t{0}
                            )
                          )
                        ),
                        sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("lcur")),
                        sexp(al_sym("set!"), al_sym("lcur"), al_sym("nxt"))
                      )
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_w2p_sbin_release_all_tc", al_sym("tc"), int64_t{1}),
                  sexp(al_sym("call-void"), "rt_w1s_fut_weak_release_all", al_sym("tc"), int64_t{0}),
                  sexp(al_sym("call-void"), "rt_w2p_fut_drain_dead", al_sym("tc")),
                  sexp(al_sym("call-void"), "rt_w1s_fut_weak_unmap_tab", al_sym("tc")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("ns0"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tc")), int64_t{16})
                      ),
                      sexp(
                        al_sym("rb0"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("tc")),
                          int64_t{120}
                        )
                      ),
                      sexp(
                        al_sym("rc0"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("tc")),
                          int64_t{136}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("ns0"), int64_t{0}),
                      sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ns0"), al_sym("nsz"))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("rb0"), int64_t{0}),
                        sexp(al_sym(">"), al_sym("rc0"), int64_t{0})
                      ),
                      sexp(
                        al_sym("sys-void"),
                        al_sym("munmap"),
                        al_sym("rb0"),
                        sexp(al_sym("shl"), al_sym("rc0"), int64_t{3})
                      )
                    )
                  ),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tc"), int64_t{131072}),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("stk"), int64_t{2097152}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("cap_b"), int64_t{0}),
                    sexp(
                      al_sym("sys-void"),
                      al_sym("munmap"),
                      al_sym("cap_b"),
                      sexp(al_sym("-"), al_sym("cap_e"), al_sym("cap_b"))
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("amsg")),
                  sexp(
                    al_sym("call-void"),
                    "rt_fatal_str",
                    sexp(al_sym("data"), "rt_d_w2p_msg_clone_err")
                  ),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("nid"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("raw"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("shl"), al_sym("nid"), int64_t{32}),
                      sexp(al_sym("and"), al_sym("lid"), int64_t{4294967295LL})
                    )
                  ),
                  sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{16}))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("p")),
                  int64_t{0},
                  int64_t{4168}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("p")),
                  int64_t{8},
                  al_sym("raw")
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Rebuilds rt_b_spawn from platform impl pieces so every helper stays under the size cap.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_spawn_form() {
  return xa_air_rt_w2p_concat(
    al_list(
      sexp(
        al_sym("routine"),
        "rt_b_spawn",
        sexp(sexp(al_sym("fn"), al_sym("val")), sexp(al_sym("args"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("call-void"),
              "rt_fatal_str",
              sexp(al_sym("data"), "rt_d_w2p_msg_clone_err")
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("call"), "rt_w2p_in_jit_call_p"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("call-void"),
              "rt_fatal_str",
              sexp(al_sym("data"), "rt_d_w2p_msg_jit_spawn")
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fn")), int64_t{7}),
            int64_t{4}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_notfn"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("args")))),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cur"), int64_t{7}), int64_t{1}),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(
                al_sym("val->i64"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{1})),
                  int64_t{16}
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("cur"), int64_t{7}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_err_expects",
                sexp(al_sym("data"), "rt_d_w2p_spawn_list"),
                al_sym("cur")
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_ext_bytes_prescan_no_host",
          sexp(al_sym("val->i64"), al_sym("fn"))
        ),
        sexp(
          al_sym("call-void"),
          "rt_ext_bytes_prescan_no_host",
          sexp(al_sym("val->i64"), al_sym("args"))
        ),
        sexp(
          al_sym("impl"),
          sexp(al_sym("static"), sexp(al_sym("progn"))),
          sexp(al_sym("linux"), sexp(al_sym("call-void"), "rt_lib_stop_check")),
          sexp(al_sym("apple"), sexp(al_sym("call-void"), "rt_lib_stop_check")),
          sexp(al_sym("android"), sexp(al_sym("call-void"), "rt_lib_stop_check"))
        ),
        sexp(al_sym("call-void"), "rt_w2p_reap_dead_threads"),
        sexp(al_sym("call-void"), "rt_w2p_enter_multicore"),
        sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w2p_sym_ok")),
        sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w2p_sym_err")),
        sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w2p_sym_down")),
        sexp(
          al_sym("call"),
          "rt_b_string_to_symbol",
          sexp(al_sym("data"), "rt_d_w2p_sym_normal")
        ),
        sexp(
          al_sym("call"),
          "rt_b_string_to_symbol",
          sexp(al_sym("data"), "rt_d_w2p_sym_error")
        ),
        sexp(
          al_sym("call"),
          "rt_b_string_to_symbol",
          sexp(al_sym("data"), "rt_d_w2p_sym_noproc")
        ),
        sexp(al_sym("call"), "rt_w2p_actor_ensure_self")
      ),
      al_list(
        xa_air_rt_w2p_concat(
          al_list(
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("amsg"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_wire_encode", al_sym("args"), int64_t{256})
                )
              )
            ),
            al_list(
              xa_air_rt_w2p_concat(
                al_list(
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(al_sym("lid"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_alloc_local_id")),
                      sexp(
                        al_sym("act"),
                        al_sym("i64"),
                        sexp(al_sym("call"), "rt_perm_alloc_try", int64_t{120})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("act"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("amsg")),
                        sexp(al_sym("call-void"), "rt_gc_oom"),
                        sexp(al_sym("ret"), sexp(nullptr))
                      )
                    )
                  ),
                  al_list(
                    xa_air_rt_w2p_concat(
                      al_list(
                        sexp(al_sym("impl")),
                        xa_air_rt_w2p_spawn_apple_piece(),
                        xa_air_rt_w2p_spawn_portable_piece()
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
  );
}

/// Part 6 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_sb_cap_err_val .. rt_b_send (4 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_actor_part_06() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_sb_cap_err_val",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("call-void"), "rt_sb_cap_err"),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_err_type_val",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("call-void"), "rt_err_type"),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_send_remote",
      sexp(
        sexp(al_sym("raw_pid"), al_sym("i64")),
        sexp(al_sym("dst_node"), al_sym("i64")),
        sexp(al_sym("msg"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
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
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2p_msg_net_err")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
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
            sexp(al_sym("hdr"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
            sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_now_ns"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("now"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("enc")),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2p_msg_net_err")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("dl"), al_sym("i64"), sexp(al_sym("+"), al_sym("now"), int64_t{999999999}))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("call"),
                  "rt_w2p_tcp_lock_until",
                  sexp(al_sym("+"), al_sym("peer"), int64_t{16}),
                  al_sym("dl")
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("enc")),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2p_msg_net_err")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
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
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("call-void"),
                    "rt_spin_unlock",
                    sexp(al_sym("+"), al_sym("peer"), int64_t{16})
                  ),
                  sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("enc")),
                  sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2p_msg_net_err")),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("hdr"),
                int64_t{0},
                sexp(al_sym("trunc"), al_sym("i32"), al_sym("plen"))
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("hdr"), int64_t{4}, al_sym("raw_pid")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("ok1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_w2p_tcp_write_until",
                      al_sym("fd"),
                      sexp(al_sym("ptr->i64"), al_sym("hdr")),
                      int64_t{12},
                      al_sym("dl")
                    )
                  ),
                  sexp(
                    al_sym("ok2"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("ok1"), int64_t{0}),
                      sexp(
                        al_sym("call"),
                        "rt_w2p_tcp_write_until",
                        al_sym("fd"),
                        sexp(al_sym("+"), al_sym("enc"), int64_t{24}),
                        al_sym("plen"),
                        al_sym("dl")
                      ),
                      int64_t{-1}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("ok2"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("peer")),
                      int64_t{8},
                      int64_t{-1}
                    ),
                    sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                    sexp(
                      al_sym("call-void"),
                      "rt_spin_unlock",
                      sexp(al_sym("+"), al_sym("peer"), int64_t{16})
                    ),
                    sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("enc")),
                    sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2p_msg_net_err")),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_spin_unlock",
                  sexp(al_sym("+"), al_sym("peer"), int64_t{16})
                ),
                sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("enc")),
                sexp(al_sym("ret"), al_sym("msg"))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_send",
      sexp(sexp(al_sym("pid"), al_sym("val")), sexp(al_sym("msg"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("caps-mask")), int64_t{32}),
            int64_t{0}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w2p_sb_cap_err_val")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pid")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wp"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wp"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{72}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2p_msg_not_pid")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("raw_pid"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wp"), int64_t{5})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_multicore_active")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_w2p_enter_multicore")
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{264})
                ),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(al_sym("call"), "rt_w2p_actor_ensure_self")
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dst_node"),
                al_sym("i64"),
                sexp(al_sym("shr"), al_sym("raw_pid"), int64_t{32})
              ),
              sexp(
                al_sym("dst_local"),
                al_sym("i64"),
                sexp(al_sym("and"), al_sym("raw_pid"), int64_t{4294967295LL})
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
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("dst_node"), al_sym("my_node")),
                sexp(al_sym("!="), al_sym("dst_node"), int64_t{0})
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w2p_send_remote",
                al_sym("raw_pid"),
                al_sym("dst_node"),
                al_sym("msg")
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("mw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("msg"))),
                sexp(
                  al_sym("is_fx"),
                  al_sym("b1"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("mw"), int64_t{7}), int64_t{0})
                ),
                sexp(al_sym("is_nil"), al_sym("b1"), sexp(al_sym("=="), al_sym("mw"), int64_t{7})),
                sexp(
                  al_sym("is_t"),
                  al_sym("b1"),
                  sexp(al_sym("=="), al_sym("mw"), sexp(al_sym("val->i64"), sexp(al_sym("true"))))
                ),
                sexp(al_sym("enc"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("or"), al_sym("is_fx"), al_sym("is_nil"), al_sym("is_t")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("enc"),
                    sexp(al_sym("call"), "rt_w2p_msg_alloc", int64_t{0})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("enc"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_gc_oom"),
                      sexp(al_sym("ret"), sexp(nullptr))
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("enc")),
                    int64_t{16},
                    sexp(
                      al_sym("if"),
                      al_sym("is_t"),
                      sexp(al_sym("or"), sexp(al_sym("shl"), int64_t{1}, int64_t{59}), int64_t{1}),
                      sexp(al_sym("shl"), int64_t{1}, int64_t{59})
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("enc")),
                    int64_t{24},
                    sexp(al_sym("if"), al_sym("is_t"), int64_t{0}, al_sym("mw"))
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("enc"),
                  sexp(al_sym("call"), "rt_wire_encode", al_sym("msg"), int64_t{256})
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("act"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_w2p_actor_lookup", al_sym("dst_local"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("act"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_w2p_actor_send_if_alive", al_sym("act"), al_sym("enc")),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("enc"))
                )
              ),
              sexp(al_sym("ret"), al_sym("msg"))
            )
          )
        )
      )
    )
  );
}

/// Part 7 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_recv_mbox_impl .. rt_b_recv (2 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_actor_part_07() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_recv_mbox_impl",
      sexp(sexp(al_sym("dl_ns"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val"), al_sym("i64")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{69720})),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(al_sym("call-void"), "rt_w2p_fut_drain_dead", al_sym("tc0"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("act"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{264})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("ts_i"),
              al_sym("i64"),
              sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("act"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("act"), sexp(al_sym("call"), "rt_w2p_actor_ensure_self"))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), int64_t{1}, int64_t{1}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("ap"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("act"))),
                sexp(
                  al_sym("m"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("ap"), int64_t{24})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("m"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("load-acq"), al_sym("i64"), al_sym("ap"), int64_t{16}),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("raw"),
                          al_sym("i64"),
                          sexp(al_sym("xchg"), al_sym("i64"), al_sym("ap"), int64_t{16}, int64_t{0})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("raw"), int64_t{0}),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("=="),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("raw")), int64_t{0}),
                            int64_t{0}
                          ),
                          sexp(al_sym("set!"), al_sym("m"), al_sym("raw")),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(al_sym("rev"), al_sym("i64"), int64_t{0}),
                              sexp(al_sym("c"), al_sym("i64"), al_sym("raw"))
                            ),
                            sexp(
                              al_sym("while"),
                              sexp(al_sym("!="), al_sym("c"), int64_t{0}),
                              sexp(
                                al_sym("let"),
                                sexp(
                                  sexp(
                                    al_sym("nx"),
                                    al_sym("i64"),
                                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{0})
                                  )
                                ),
                                sexp(
                                  al_sym("store"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("c")),
                                  int64_t{0},
                                  al_sym("rev")
                                ),
                                sexp(al_sym("set!"), al_sym("rev"), al_sym("c")),
                                sexp(al_sym("set!"), al_sym("c"), al_sym("nx"))
                              )
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              al_sym("ap"),
                              int64_t{24},
                              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rev")), int64_t{0})
                            ),
                            sexp(al_sym("set!"), al_sym("m"), al_sym("rev"))
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("m"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("dl_ns"), int64_t{0}),
                        sexp(al_sym("ret"), sexp(nullptr), int64_t{0})
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("s1"),
                            al_sym("i64"),
                            sexp(
                              al_sym("+"),
                              sexp(al_sym("xadd"), al_sym("i64"), al_sym("ap"), int64_t{32}, int64_t{1}),
                              int64_t{1}
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(al_sym("load-acq"), al_sym("i64"), al_sym("ap"), int64_t{16}),
                            int64_t{0}
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("xadd"), al_sym("i64"), al_sym("ap"), int64_t{32}, int64_t{-1}),
                            sexp(al_sym("continue"))
                          )
                        ),
                        sexp(
                          al_sym("impl"),
                          sexp(al_sym("static"), sexp(al_sym("progn"))),
                          sexp(
                            al_sym("linux"),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("!="),
                                sexp(
                                  al_sym("load-acq"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_stopping")),
                                  int64_t{0}
                                ),
                                int64_t{0}
                              ),
                              sexp(
                                al_sym("progn"),
                                sexp(al_sym("xadd"), al_sym("i64"), al_sym("ap"), int64_t{32}, int64_t{-1}),
                                sexp(al_sym("call-void"), "rt_lib_stop_check"),
                                sexp(al_sym("ret"), sexp(nullptr), int64_t{0})
                              )
                            )
                          ),
                          sexp(
                            al_sym("apple"),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("!="),
                                sexp(
                                  al_sym("load-acq"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_stopping")),
                                  int64_t{0}
                                ),
                                int64_t{0}
                              ),
                              sexp(
                                al_sym("progn"),
                                sexp(al_sym("xadd"), al_sym("i64"), al_sym("ap"), int64_t{32}, int64_t{-1}),
                                sexp(al_sym("call-void"), "rt_lib_stop_check"),
                                sexp(al_sym("ret"), sexp(nullptr), int64_t{0})
                              )
                            )
                          ),
                          sexp(
                            al_sym("android"),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("!="),
                                sexp(
                                  al_sym("load-acq"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_stopping")),
                                  int64_t{0}
                                ),
                                int64_t{0}
                              ),
                              sexp(
                                al_sym("progn"),
                                sexp(al_sym("xadd"), al_sym("i64"), al_sym("ap"), int64_t{32}, int64_t{-1}),
                                sexp(al_sym("call-void"), "rt_lib_stop_check"),
                                sexp(al_sym("ret"), sexp(nullptr), int64_t{0})
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">"), al_sym("dl_ns"), int64_t{0}),
                          sexp(
                            al_sym("let"),
                            sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_now_ns"))),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("or"),
                                sexp(al_sym("<"), al_sym("now"), int64_t{0}),
                                sexp(al_sym(">="), al_sym("now"), al_sym("dl_ns"))
                              ),
                              sexp(
                                al_sym("progn"),
                                sexp(al_sym("xadd"), al_sym("i64"), al_sym("ap"), int64_t{32}, int64_t{-1}),
                                sexp(al_sym("ret"), sexp(nullptr), int64_t{0})
                              )
                            ),
                            sexp(
                              al_sym("let*"),
                              sexp(
                                sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("dl_ns"), al_sym("now"))),
                                sexp(
                                  al_sym("sec"),
                                  al_sym("i64"),
                                  sexp(al_sym("udiv"), al_sym("rem"), int64_t{1000000000})
                                ),
                                sexp(
                                  al_sym("nsec"),
                                  al_sym("i64"),
                                  sexp(al_sym("-"), al_sym("rem"), sexp(al_sym("*"), al_sym("sec"), int64_t{1000000000}))
                                ),
                                sexp(al_sym("tsp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ts_i")))
                              ),
                              sexp(al_sym("store"), al_sym("i64"), al_sym("tsp"), int64_t{0}, al_sym("sec")),
                              sexp(al_sym("store"), al_sym("i64"), al_sym("tsp"), int64_t{8}, al_sym("nsec")),
                              sexp(
                                al_sym("sys-void"),
                                al_sym("futex"),
                                sexp(al_sym("+"), al_sym("act"), int64_t{32}),
                                int64_t{128},
                                sexp(al_sym("and"), al_sym("s1"), int64_t{4294967295LL}),
                                al_sym("ts_i"),
                                int64_t{0},
                                int64_t{0}
                              )
                            )
                          ),
                          sexp(
                            al_sym("sys-void"),
                            al_sym("futex"),
                            sexp(al_sym("+"), al_sym("act"), int64_t{32}),
                            int64_t{128},
                            sexp(al_sym("and"), al_sym("s1"), int64_t{4294967295LL}),
                            int64_t{0},
                            int64_t{0},
                            int64_t{0}
                          )
                        ),
                        sexp(al_sym("xadd"), al_sym("i64"), al_sym("ap"), int64_t{32}, int64_t{-1})
                      ),
                      sexp(al_sym("continue"))
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("ap"),
                  int64_t{24},
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{0})
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("fl"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{16})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("and"), al_sym("fl"), sexp(al_sym("shl"), int64_t{1}, int64_t{59})),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("imm"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{24})
                      )
                    ),
                    sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("m")),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{1}), int64_t{0}),
                      sexp(al_sym("ret"), sexp(al_sym("true")), int64_t{1}),
                      sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("imm")), int64_t{1})
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("tcr"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("ts_i")),
                  int64_t{0},
                  sexp(al_sym("or"), al_sym("m"), int64_t{1})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69656})),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69664})),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69672})),
                  int64_t{0},
                  al_sym("ts_i")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69680})),
                  int64_t{0},
                  int64_t{1}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69688})),
                  int64_t{0},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("let-mv"),
                sexp(sexp(al_sym("mv"), al_sym("val")), sexp(al_sym("ok"), al_sym("i64"))),
                sexp(al_sym("call"), "rt_wire_decode", al_sym("m")),
                sexp(al_sym("call"), "rt_w2p_pool_rec_clear"),
                sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("m")),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("tc1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc1"), int64_t{69720})),
                        int64_t{0}
                      ),
                      int64_t{0}
                    ),
                    sexp(al_sym("call-void"), "rt_w2p_fut_drain_dead", al_sym("tc1"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("ok"), int64_t{0}),
                  sexp(al_sym("ret"), al_sym("mv"), int64_t{1})
                )
              )
            )
          ),
          sexp(al_sym("ret"), sexp(nullptr), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_recv",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("caps-mask")), int64_t{32}),
            int64_t{0}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w2p_sb_cap_err_val")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("st"), al_sym("val"), sexp(al_sym("tc-load"), al_sym("root-stash")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("st")), int64_t{7}),
            int64_t{1}
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("hd"),
                al_sym("val"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("st")), int64_t{1})
                  ),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("tl"),
                al_sym("val"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("st")), int64_t{1})
                  ),
                  int64_t{16}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("hd")), int64_t{7}),
                int64_t{1}
              ),
              sexp(al_sym("tailcall"), "rt_w2p_err_type_val")
            ),
            sexp(al_sym("tc-store"), al_sym("root-stash"), al_sym("tl")),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hd")), int64_t{1})
                ),
                int64_t{8}
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("mv"), al_sym("val")), sexp(al_sym("ok"), al_sym("i64"))),
        sexp(al_sym("call"), "rt_w2p_recv_mbox_impl", int64_t{-1}),
        sexp(al_sym("ret"), al_sym("mv"))
      )
    )
  );
}

/// Part 8 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_b_recv_timeout .. rt_b_monitor (6 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_actor_part_08() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_recv_timeout",
      sexp(sexp(al_sym("ms"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("caps-mask")), int64_t{32}),
            int64_t{0}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w2p_sb_cap_err_val")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wm"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ms")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wm"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("st"), al_sym("val"), sexp(al_sym("tc-load"), al_sym("root-stash")))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("st")), int64_t{7}),
              int64_t{1}
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("env"),
                  al_sym("val"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("st")), int64_t{1})
                    ),
                    int64_t{8}
                  )
                ),
                sexp(
                  al_sym("tl"),
                  al_sym("val"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("st")), int64_t{1})
                    ),
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("env")), int64_t{7}),
                  int64_t{1}
                ),
                sexp(al_sym("tailcall"), "rt_w2p_err_type_val")
              ),
              sexp(al_sym("tc-store"), al_sym("root-stash"), al_sym("tl")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("hd"),
                    al_sym("val"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("env")), int64_t{1})
                      ),
                      int64_t{8}
                    )
                  ),
                  sexp(
                    al_sym("ok_s"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w2p_sym_ok"))
                  )
                ),
                sexp(al_sym("ret"), sexp(al_sym("call"), "rt_b_cons", al_sym("ok_s"), al_sym("hd")))
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("m"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wm"), int64_t{3})),
            sexp(al_sym("dl"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("m"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("mc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("m"), int64_t{4611686018427LL}),
                    int64_t{4611686018427LL},
                    al_sym("m")
                  )
                ),
                sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_now_ns"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("now"), int64_t{0}),
                sexp(
                  al_sym("set!"),
                  al_sym("dl"),
                  sexp(al_sym("+"), al_sym("now"), sexp(al_sym("*"), al_sym("mc"), int64_t{1000000}))
                )
              )
            )
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("mv"), al_sym("val")), sexp(al_sym("ok"), al_sym("i64"))),
            sexp(al_sym("call"), "rt_w2p_recv_mbox_impl", al_sym("dl")),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("mv_keep"), al_sym("val"), al_sym("mv")),
                sexp(
                  al_sym("ok_s"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w2p_sym_ok"))
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("call"), "rt_b_cons", al_sym("ok_s"), al_sym("mv_keep"))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_recv_stash_take",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("caps-mask")), int64_t{32}),
            int64_t{0}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w2p_sb_cap_err_val")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("st"), al_sym("val"), sexp(al_sym("tc-load"), al_sym("root-stash")))),
        sexp(al_sym("tc-store"), al_sym("root-stash"), sexp(nullptr)),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("st")), int64_t{0}),
            sexp(nullptr),
            al_sym("st")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_recv_stash_put",
      sexp(sexp(al_sym("lst"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("caps-mask")), int64_t{32}),
            int64_t{0}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w2p_sb_cap_err_val")
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("lst")), int64_t{7}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("lst")), int64_t{7}),
              int64_t{1}
            ),
            sexp(al_sym("tailcall"), "rt_w2p_err_type_val")
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("ad"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-depth")))),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("ad"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
                  sexp(
                    al_sym("obj"),
                    al_sym("i64"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("lst")), int64_t{1})
                  ),
                  sexp(
                    al_sym("a0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{63424})
                      ),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("cur_hp"), al_sym("i64"), sexp(al_sym("hp-get")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("u>="), al_sym("obj"), al_sym("a0")),
                    sexp(al_sym("u<"), al_sym("obj"), al_sym("cur_hp"))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("top"),
                        al_sym("ptr"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("+"), al_sym("tc"), int64_t{63424}),
                            sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("ad"), int64_t{1}), int64_t{5})
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("top"),
                      int64_t{16},
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("top"), int64_t{16}),
                        int64_t{1}
                      )
                    )
                  )
                )
              )
            )
          )
        )
      ),
      sexp(al_sym("tc-store"), al_sym("root-stash"), al_sym("lst")),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_b_recv_deadline",
      sexp(sexp(al_sym("ms"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("caps-mask")), int64_t{32}),
            int64_t{0}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w2p_sb_cap_err_val")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wm"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ms")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("wm"), int64_t{7}),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wm"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("m"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wm"), int64_t{3}))),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("m"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("mc"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("m"), int64_t{1000000000}),
                  int64_t{1000000000},
                  al_sym("m")
                )
              ),
              sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_now_ns"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("now"), int64_t{0}),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("dl"),
                  al_sym("i64"),
                  sexp(al_sym("+"), al_sym("now"), sexp(al_sym("*"), al_sym("mc"), int64_t{1000000}))
                ),
                sexp(al_sym("mx"), al_sym("i64"), int64_t{1152921504606846975LL}),
                sexp(
                  al_sym("clamped"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>"), al_sym("dl"), al_sym("mx")),
                    al_sym("mx"),
                    al_sym("dl")
                  )
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("clamped"), int64_t{3}))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_recv_mbox_raw",
      sexp(sexp(al_sym("dl"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("caps-mask")), int64_t{32}),
            int64_t{0}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w2p_sb_cap_err_val")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wd"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dl")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wd"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("mv"), al_sym("val")), sexp(al_sym("ok"), al_sym("i64"))),
          sexp(
            al_sym("call"),
            "rt_w2p_recv_mbox_impl",
            sexp(al_sym("sar"), al_sym("wd"), int64_t{3})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ok"), int64_t{0}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("mv_keep"), al_sym("val"), al_sym("mv")),
              sexp(
                al_sym("ok_s"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w2p_sym_ok"))
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("call"), "rt_b_cons", al_sym("ok_s"), al_sym("mv_keep"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_monitor",
      sexp(sexp(al_sym("pid"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{32}),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pid")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wp"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wp"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{72}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2p_msg_not_pid")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("call-void"), "rt_w2p_enter_multicore"),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("self_act"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w2p_actor_ensure_self")
            ),
            sexp(
              al_sym("raw_pid"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pid")), int64_t{5})
                ),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("dst_node"),
              al_sym("i64"),
              sexp(al_sym("shr"), al_sym("raw_pid"), int64_t{32})
            ),
            sexp(
              al_sym("dst_local"),
              al_sym("i64"),
              sexp(al_sym("and"), al_sym("raw_pid"), int64_t{4294967295LL})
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
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("dst_node"), al_sym("my_node")),
              sexp(al_sym("=="), al_sym("dst_node"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("target"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_w2p_actor_lookup", al_sym("dst_local"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("target"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("mn"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_mon_alloc")),
                    sexp(al_sym("mlk"), al_sym("i64"), sexp(al_sym("+"), al_sym("target"), int64_t{48}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("mn"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_gc_oom"),
                      sexp(al_sym("ret"), sexp(nullptr))
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_spin_lock", al_sym("mlk")),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("target")),
                        int64_t{40}
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("mn")),
                        int64_t{0},
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("self_act")),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("mn")),
                        int64_t{8},
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("target")),
                          int64_t{56}
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("target")),
                        int64_t{56},
                        al_sym("mn")
                      ),
                      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("mlk")),
                      sexp(al_sym("ret"), sexp(al_sym("true")))
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("mlk")),
                  sexp(al_sym("call-void"), "rt_w2p_mon_free", al_sym("mn"))
                )
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("np"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_b_string_to_symbol",
                  sexp(al_sym("data"), "rt_d_w2p_sym_noproc")
                )
              ),
              sexp(
                al_sym("dn"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "rt_d_w2p_sym_down"))
              ),
              sexp(
                al_sym("msg_val"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_b_cons",
                  al_sym("dn"),
                  sexp(
                    al_sym("call"),
                    "rt_b_cons",
                    al_sym("pid"),
                    sexp(al_sym("call"), "rt_b_cons", al_sym("np"), sexp(nullptr))
                  )
                )
              ),
              sexp(
                al_sym("enc"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_wire_encode", al_sym("msg_val"), int64_t{0})
              )
            ),
            sexp(al_sym("call-void"), "rt_w2p_actor_push_msg", al_sym("self_act"), al_sym("enc")),
            sexp(al_sym("ret"), sexp(al_sym("true")))
          )
        )
      )
    )
  );
}

/// Returns Wave 2 Parallel actor mailbox, spawn, send, recv, and monitor routines.
[[nodiscard]] AlVal xa_air_rt_w2p_actor_routines() {
  return xa_air_rt_w2p_concat(
    al_list(
      xa_air_rt_w2p_actor_part_01(),
      xa_air_rt_w2p_actor_part_02(),
      xa_air_rt_w2p_actor_part_03(),
      xa_air_rt_w2p_actor_part_04(),
      xa_air_rt_w2p_actor_part_05(),
      al_list(xa_air_rt_w2p_spawn_form()),
      xa_air_rt_w2p_actor_part_06(),
      xa_air_rt_w2p_actor_part_07(),
      xa_air_rt_w2p_actor_part_08()
    )
  );
}

/// Returns the young-symbol sweep routines: interning a nursery symbol marks its bucket in a bitmap that follows the
/// symbol table, so a single-core minor collection sweeps only the marked buckets instead of all 16384 chains.
[[nodiscard]] AlVal xa_air_rt_w2p_sym_sweep_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_sym_young",
      sexp(sexp(al_sym("bkt"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("wa"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
                  int64_t{0}
                ),
                int64_t{131072}
              ),
              sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("bkt"), int64_t{6}), int64_t{3})
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("wa")),
          int64_t{0},
          sexp(
            al_sym("or"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{0}),
            sexp(al_sym("shl"), int64_t{1}, sexp(al_sym("and"), al_sym("bkt"), int64_t{63}))
          )
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("weak-sym-dirty"),
          sexp(al_sym("or"), sexp(al_sym("tc-load"), al_sym("weak-sym-dirty")), int64_t{1})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_sym_young_clear",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tc-store"), al_sym("weak-sym-dirty"), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("bkts"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("bkts"), int64_t{0}),
          sexp(
            al_sym("memset"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bkts"), int64_t{131072})),
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
            int64_t{2048}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_sym_sweep_chain",
      sexp(
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("nsz"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("osz"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("scur"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bp")), int64_t{0})
          ),
          sexp(al_sym("pa"), al_sym("i64"), al_sym("bp")),
          sexp(al_sym("any_surv"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("scur"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("snxt"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("scur"), int64_t{24})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("scur"), al_sym("ns")), al_sym("nsz")),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("scur"), al_sym("os")), al_sym("osz"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("hdr"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("scur")),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{1}), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("moved"), al_sym("i64"), sexp(al_sym("-"), al_sym("hdr"), int64_t{1}))),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("pa")),
                      int64_t{0},
                      al_sym("moved")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("moved"), int64_t{24})),
                      int64_t{0},
                      al_sym("snxt")
                    ),
                    sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("+"), al_sym("moved"), int64_t{24})),
                    sexp(al_sym("set!"), al_sym("any_surv"), int64_t{1})
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("wsp"),
                        al_sym("ptr"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_weak_swept"))
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("pa")),
                      int64_t{0},
                      al_sym("snxt")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("wsp"),
                      int64_t{0},
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("wsp"), int64_t{0}),
                        int64_t{1}
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("+"), al_sym("scur"), int64_t{24}))
            ),
            sexp(al_sym("set!"), al_sym("scur"), al_sym("snxt"))
          )
        ),
        sexp(al_sym("ret"), al_sym("any_surv"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_sym_sweep_table",
      sexp(
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("nsz"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("osz"), al_sym("i64")),
        sexp(al_sym("is_maj"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("bkts"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
              int64_t{0}
            )
          ),
          sexp(al_sym("bm"), al_sym("i64"), sexp(al_sym("+"), al_sym("bkts"), int64_t{131072})),
          sexp(
            al_sym("keep"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("old-start")), int64_t{0}),
              int64_t{1},
              int64_t{0}
            )
          ),
          sexp(al_sym("any_surv"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("w"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("is_maj"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("memset"),
              sexp(al_sym("i64->ptr"), al_sym("bm")),
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
              int64_t{2048}
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("w"), int64_t{256}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("wa"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("bm"), sexp(al_sym("shl"), al_sym("w"), int64_t{3}))
              ),
              sexp(
                al_sym("bits"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{0})
              ),
              sexp(al_sym("left"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("bits"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("!="), al_sym("bits"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("b"), al_sym("i64"), sexp(al_sym("ctz"), al_sym("bits")))),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("call"),
                          "rt_w2p_sym_sweep_chain",
                          sexp(
                            al_sym("+"),
                            al_sym("bkts"),
                            sexp(
                              al_sym("shl"),
                              sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("w"), int64_t{6}), al_sym("b")),
                              int64_t{3}
                            )
                          ),
                          al_sym("ns"),
                          al_sym("nsz"),
                          al_sym("os"),
                          al_sym("osz")
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("any_surv"), int64_t{1}),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("keep"), int64_t{0}),
                          sexp(
                            al_sym("set!"),
                            al_sym("left"),
                            sexp(al_sym("or"), al_sym("left"), sexp(al_sym("shl"), int64_t{1}, al_sym("b")))
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("bits"),
                      sexp(al_sym("and"), al_sym("bits"), sexp(al_sym("-"), al_sym("bits"), int64_t{1}))
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("wa")),
                  int64_t{0},
                  al_sym("left")
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("w"), sexp(al_sym("+"), al_sym("w"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("any_surv"))
      )
    )
  );
}

/// Public export concatenating all Wave 2 Parallel Alien-S v2 routines across the 4 shards
/// in exact template order.
[[nodiscard]] AlVal xa_air_rt_w2p_routines() {
  return xa_air_rt_w2p_concat(
    al_list(
      xa_air_rt_w2p_lock_codec_routines(),
      xa_air_rt_w2p_xfer_routines(),
      xa_air_rt_w2p_sym_routines(),
      xa_air_rt_w2p_pool_routines(),
      xa_air_rt_w2p_actor_routines(),
      xa_air_rt_w2p_tcp_routines(),
      xa_air_rt_w2p_pool_grow_routines(),
      xa_air_rt_w2p_sym_sweep_routines()
    )
  );
}

