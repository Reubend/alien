// [Alien pure view (cpp) | 10 fns, 0 structs | 3 effectful]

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
inline int64_t al_fx_wrap(uint64_t u) { return static_cast<int64_t>(u << 3) >> 3; }
template <typename A, typename B> inline auto al_fx_add(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) + static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) + AlVal(b); }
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
template <typename T> inline int64_t al_int(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_integral_v<D> && !std::is_same_v<D, bool>) return static_cast<int64_t>(x);
  else if constexpr (std::is_floating_point_v<D>) return static_cast<int64_t>(x);
  else if constexpr (std::is_same_v<D, std::string>) return x.empty() ? int64_t{0} : static_cast<int64_t>(std::stoll(x));
  else if constexpr (std::is_same_v<D, AlVal>) return x.is_str() ? (x.sv.empty() ? int64_t{0} : static_cast<int64_t>(std::stoll(x.sv))) : static_cast<int64_t>(x);
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_int(*x) : 0;
  else { (void)x; return 0; }
}
template <typename T> inline std::string al_str(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_same_v<D, std::string>) return x;
  else if constexpr (std::is_array_v<std::remove_reference_t<T>> && std::is_same_v<std::remove_cv_t<std::remove_extent_t<std::remove_reference_t<T>>>, char>) return std::string(x);
  else if constexpr (std::is_same_v<D, const char*> || std::is_same_v<D, char*>) return x ? std::string(x) : std::string{};
  else if constexpr (std::is_same_v<D, std::string_view>) return std::string(x);
  else if constexpr (std::is_same_v<D, bool>) return x ? "t" : "nil";
  else if constexpr (std::is_integral_v<D>) return std::to_string(static_cast<int64_t>(x));
  else if constexpr (std::is_floating_point_v<D>) return std::to_string(static_cast<double>(x));
  else if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) return x.name;
  else if constexpr (std::is_same_v<D, AlVal>) return x.is_int() ? std::to_string(x.iv) : (x.is_f64() ? std::to_string(x.fv) : (x.kind == AlVal::Kind::Bool ? std::string("t") : (x.is_null() ? std::string("nil") : x.sv)));
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_str(*x) : std::string("nil");
  else { (void)x; return {}; }
}
template <typename C, typename I> inline auto al_at(const C& c, const I& idx) {
  using D = std::decay_t<C>;
  const int64_t raw = al_int(idx);
  if constexpr (std::is_same_v<D, std::string> || std::is_same_v<D, std::string_view>) {
    const int64_t n = static_cast<int64_t>(c.size());
    const int64_t k = raw < 0 ? raw + n : raw;
    if (k < 0 || k >= n) throw std::out_of_range("al_at");
    return static_cast<int64_t>(static_cast<unsigned char>(c[static_cast<std::size_t>(k)]));
  } else if constexpr (requires { c.size(); c[std::size_t{0}]; typename D::value_type; }) {
    const int64_t n = static_cast<int64_t>(c.size());
    const int64_t k = raw < 0 ? raw + n : raw;
    if (k < 0 || k >= n) throw std::out_of_range("al_at");
    return c[static_cast<std::size_t>(k)];
  } else { (void)c; (void)raw; return AlVal{}; }
}
template <std::size_t I, typename C> inline auto al_at_c(const C& c) {
  using D = std::decay_t<C>;
  if constexpr (requires { std::tuple_size<D>::value; }) {
    if constexpr (I < std::tuple_size_v<D>) return std::get<I>(c);
    else return AlVal{};
  } else { return al_at(c, static_cast<int64_t>(I)); }
}
template <typename... Args> inline std::string al_cat(const Args&... args) {
  std::string out;
  (out.append(al_str(args)), ...);
  return out;
}

/// Shared refined Port newtype declaration (raw source form).
// local
[[nodiscard]] std::string xan_st_t21a_port() {
  return "(newtype Port (i64 p (and (>= p 1) (<= p 65535))))";
}

/// Shared refined Port newtype declaration in the compiler `--macroexpand` carrier form.
// local
[[nodiscard]] std::string xan_st_t21a_port_carrier() {
  return "(struct port (val (__xa_ntbase (i64 p (and (>= p 1) (<= p 65535))))))";
}

/// Wave-T21A positive verification programs: each must verify cleanly with zero errors.
// local
[[nodiscard]] AlVal xan_st_t21a_good() {
  const auto port = xan_st_t21a_port();
  const auto portc = xan_st_t21a_port_carrier();
  return al_list(
    al_cat("(newtype UserId i64)", " (def ok-id ((x i64)) -> i64 (ensures (= result x)) (userid-val (make-userid x)))", " (def ok-upd ((u UserId) (y i64)) -> i64 (ensures (= result y)) (userid-val (userid-with-val u y)))", " (def ok-p ((u UserId)) -> bool (ensures result) (userid-p u))"),
    al_cat("(struct userid (val (__xa_ntbase i64)))", " (def ok-c ((x i64)) -> i64 (ensures (= result x)) (userid-val (make-userid x)))"),
    al_cat("(newtype Meters f64)", " (def ok-m ((m Meters)) -> Meters (make-meters (meters-val m)))", " (def ok-mp ((m Meters)) -> bool (ensures result) (meters-p m))"),
    al_cat("(newtype Price f64 amount)", " (def ok-pr ((p Price)) -> Price (price-with-amount p (price-amount p)))"),
    al_cat("(newtype Name str)", " (def ok-s ((s str)) -> i64 (ensures (= result (len s))) (len (name-val (make-name s))))", " (def ok-sp ((n Name)) -> bool (ensures result) (name-p n))"),
    al_cat("(newtype (Tagged a) a)", " (def ok-tg ((x i64)) -> i64 (ensures (= result x)) (tagged-val (make-tagged x)))"),
    al_cat("(struct User (uid i64)) (newtype (Id a) i64)", " (def ok-ph ((u (Id User))) -> i64 (ensures (= result (id-val u))) (id-val (make-id (id-val u))))"),
    al_cat("(newtype (Cb !e) (fn (i64) i64 !e))", " (def ok-cb ((x i64)) -> i64 (ensures (= result x)) x)"),
    al_cat(port, " (struct Server (port Port))", " (def mk-srv ((x i64)) -> Server (requires (and (>= x 1) (<= x 65535))) (make-Server (make-port x)))", " (def get-p ((s Server)) -> i64 (ensures (and (>= result 1) (<= result 65535))) (port-val (Server-port s)))", " (def ok-80 () -> i64 (ensures (= result 80)) (port-val (make-port 80)))", " (def ok-upd ((p Port)) -> i64 (ensures (= result 443)) (port-val (port-with-val p 443)))"),
    al_cat(portc, " (def ok-car ((p Port)) -> i64 (ensures (and (>= result 1) (<= result 65535))) (port-val p))", " (def ok-car-mk () -> Port (make-port 443))"),
    al_cat("(struct port (val (__xa_ntbase i64) (and (>= val 1) (<= val 65535))))", " (def ok-car2 ((p Port)) -> i64 (ensures (and (>= result 1) (<= result 65535))) (port-val p))", " (def ok-car2-mk () -> Port (make-port 443))"),
    al_cat("(newtype A i64) (newtype B A)", " (def ok-ch ((x i64)) -> i64 (ensures (= result x)) (a-val (b-val (make-b (make-a x)))))"),
    al_cat(port, " (newtype PrivPort (Port q (<= q 1023)))", " (def ok-pp ((p PrivPort)) -> i64 (ensures (and (>= result 1) (<= result 1023))) (port-val (privport-val p)))", " (def ok-pp-mk () -> PrivPort (make-privport (make-port 80)))"),
    al_cat("(module acct (export UserId make-userid userid-val) (newtype UserId i64))", " (import acct)", " (def ok-mod ((x i64)) -> i64 (ensures (= result x)) (userid-val (make-userid x)))"),
    al_cat("(newtype Buf (!vec i64))", " (def peek ((b &Buf)) -> i64 (ensures (>= result 0)) (len (buf-val b)))"),
    al_cat("(newtype Names (vec str)) (newtype Ids i64-vec)", " (def nn ((n &Names)) -> i64 (ensures (>= result 0)) (vec-len (names-val n)))", " (def il ((m &Ids)) -> i64 (ensures (>= result 0)) (i64-vec-len (ids-val m)))", " (def both ((n &Names) (m &Ids)) -> i64 (ensures (>= result 0)) (+ (nn n) (il m)))"),
    al_cat("(struct OldBox ((val i64)))", " (def ok-old ((x i64)) -> i64 (ensures (= result x)) (OldBox-val (make-OldBox x)))"),
    al_cat("(struct Pt (x i64)) (newtype Wrap Pt)", " (def ok-w ((w Wrap)) -> bool (ensures (eq result t)) (wrap-p w))", " (def ok-opt ((x (? Wrap))) -> bool (ensures (if (null x) (not result) (eq result t))) (if (null x) (wrap-p x) (wrap-p x)))", " (def ok-str ((s str)) -> bool (ensures (not result)) (wrap-p s))"),
    al_cat("(data Color Red Blue) (newtype CWrap Color)", " (def ok-c ((c CWrap)) -> bool (ensures (eq result t)) (cwrap-p c))", " (def ok-cs ((s str)) -> bool (ensures (not result)) (cwrap-p s))"),
    al_cat("(newtype Flag bool)", " (def ok-fs ((s str)) -> bool (ensures (eq result t)) (flag-p s))", " (def ok-ft ((x i64)) -> bool (ensures (eq result (> x 0))) (flag-val (make-flag (> x 0))))"),
    al_cat("(newtype BigChk i64)", " (def ok-big ((x int)) -> bool (requires (= x 2000000000000000000)) (ensures (not result)) (bigchk-p x))"),
    "(def ok-some-shad ((a (? i64)) (b (? i64))) -> i64 (if-some ((x a) (x b)) x 0))",
    al_cat("(type Pos (i64 x (> x 0)))", " (def take-pos ((xs (list Pos))) -> i64 (len xs))", " (def ok-mul-pos ((x i64) (y i64)) -> i64 (requires (and (>= x 1) (<= x 100) (>= y 1) (<= y 100)))", "   (let ((xs (list (* x y)))) (take-pos xs)))")
  );
}

/// Wave-T21A negative programs: `(source . expected-substring)`. Every case MUST be rejected.
// local
[[nodiscard]] AlVal xan_st_t21a_bad() {
  const auto port = xan_st_t21a_port();
  const auto portc = xan_st_t21a_port_carrier();
  return al_list(
    al_cons(al_cat(port, " (def bad () -> Port (make-port 0))"), "could not prove requires of make-port"),
    al_cons(al_cat(portc, " (def bad () -> Port (make-port 0))"), "could not prove requires of make-port"),
    al_cons(al_cat(port, " (def bad () -> Port (make-port 70000))"), "could not prove requires of make-port"),
    al_cons(al_cat(port, " (def bad ((p Port)) -> Port (port-with-val p 0))"), "could not prove requires of port-with-val"),
    al_cons(al_cat(port, " (def use-port ((p Port)) -> i64 (ensures (>= result 1)) (port-val p))", " (def forge ((x any)) -> i64 (ensures (>= result 1)) (use-port x))"), "Type mismatch in call to use-port"),
    al_cons(al_cat(portc, " (def use-port ((p Port)) -> i64 (ensures (>= result 1)) (port-val p))", " (def forge ((x any)) -> i64 (ensures (>= result 1)) (use-port x))"), "Type mismatch in call to use-port"),
    al_cons(al_cat(port, " (def use-port ((p Port)) -> i64 (ensures (>= result 1)) (port-val p))", " (def forge (x) (use-port x))"), "cannot call typed/contracted function"),
    al_cons(al_cat(port, " (def forge ((x any)) -> Port x)"), "Return type mismatch"),
    al_cons(al_cat(port, " (def forge ((x any)) -> Port (make-port x))"), "Type mismatch in call to make-port"),
    al_cons(al_cat("(newtype NonNull (any x (not (null x))))", " (def use-nn ((v NonNull)) -> bool (ensures result) (not (null (nonnull-val v))))", " (def forge ((x any)) -> bool (ensures result) (use-nn x))"), "got any"),
    al_cons(al_cat("(type MaybeInt (? i64)) (newtype SomeInt (MaybeInt x (not (null x))))", " (def use-si ((v SomeInt)) -> bool (ensures result) (not (null (someint-val v))))", " (def forge ((x MaybeInt)) -> bool (ensures result) (use-si x))"), "could not prove requires of use-si"),
    al_cons(al_cat(port, " (def use-port ((p Port)) -> i64 (ensures (>= result 1)) (port-val p))", " (def bad ((x i64)) -> i64 (ensures (>= result 1)) (use-port x))"), "could not prove requires of use-port"),
    al_cons(al_cat(port, " (struct Server (port Port)) (def bad () -> Server (make-Server 0))"), "could not prove"),
    al_cons("(def bad ((x i64)) -> i64 (->> x newtype))", "Invalid ->> step"),
    al_cons("(newtype or i64)", "newtype: invalid type name"),
    al_cons("(newtype (Box tuple) (list tuple))", "newtype: invalid type parameter"),
    al_cons("(newtype (Bad a a) a)", "newtype: duplicate type parameter"),
    al_cons("(newtype Bad !nil)", "newtype: invalid base type"),
    al_cons("(newtype Bad i64 p)", "newtype: invalid field name"),
    al_cons("(newtype Bad i64 _)", "newtype: invalid field name"),
    al_cons("(newtype A B) (newtype B A)", "newtype: cyclic newtype definition"),
    al_cons("(newtype (Buf N) (vec i64 N))", "newtype: length parameter"),
    al_cons(al_cat("(struct Pt (x i64)) (newtype Wrap Pt)", " (def f ((x (or Wrap str))) -> bool (ensures (eq result t)) (wrap-p x))", " (def main () -> bool (f \"not-a-pt\"))"), "could not prove ensures in f"),
    al_cons(al_cat("(struct Pt (x i64)) (newtype Wrap Pt)", " (def f ((x (? Wrap))) -> bool (ensures (eq result t)) (wrap-p x))", " (def main () -> bool (f nil))"), "could not prove ensures in f"),
    al_cons(al_cat("(data Color Red Blue) (newtype CWrap Color)", " (def f ((x (or CWrap str))) -> bool (ensures (eq result t)) (cwrap-p x))"), "could not prove ensures in f"),
    al_cons(al_cat("(newtype Flag bool)", " (def bad-flag ((b bool)) -> bool (ensures (or (eq result t) (eq result nil))) (flag-val (make-flag b)))"), "Return type mismatch in bad-flag"),
    al_cons(al_cat("(newtype Flag bool)", " (def bad-flag-eq ((b bool)) -> i64 (ensures (= result 1)) (if (or (eq (flag-val (make-flag b)) t) (eq (flag-val (make-flag b)) nil)) 1 0))"), "eq is unmodeled"),
    al_cons(al_cat("(newtype BigChk i64)", " (def bad-big ((x int)) -> bool (requires (= x 2000000000000000000)) (ensures (eq result t)) (bigchk-p x))"), "could not prove ensures in bad-big"),
    al_cons("(newtype BadStrbuf strbuf) (def f ((x any)) -> bool (badstrbuf-p x))", "Unmodelled newtype predicate")
  );
}

/// Shared trait for the nominal-receiver cases: one `i64` method.
// local
[[nodiscard]] std::string xan_st_t21a_show() {
  return "(trait (Show a) (show ((x a)) -> i64))";
}

/// Wave-T21A trait cases that must verify: an `impl` on an unrefined and on a refined newtype, called directly and
/// through `(pack-dyn Show ...)`, a newtype impl next to its base's impl (distinct nominal dispatch), a struct field
/// of newtype type, and the impl and `dyn` contracts proved from the refinement invariant.
// local
[[nodiscard]] AlVal xan_st_t21a_trait_good() {
  const auto port = xan_st_t21a_port();
  const auto show = xan_st_t21a_show();
  return al_list(
    al_cat("(newtype UserId i64) ", show, " (impl (Show UserId) (def show ((x UserId)) -> i64 (userid-val x)))", " (def ok-u ((n i64)) -> i64 (ensures (= result n)) (show (make-userid n)))"),
    al_cat("(newtype UserId i64) ", show, " (impl (Show UserId) (def show ((x UserId)) -> i64 1000))", " (impl (Show i64) (def show ((x i64)) -> i64 x))", " (def ok-two () -> i64 (ensures (= result 1007)) (+ (show (make-userid 5)) (show 7)))"),
    al_cat("(newtype UserId i64) ", show, " (impl (Show UserId) (def show ((x UserId)) -> i64 (userid-val x)))", " (def run ((d (dyn Show))) -> i64 (show d))", " (def ok-ud ((n i64)) -> i64 (run (pack-dyn Show (make-userid n))))"),
    al_cat(port, " ", show, " (impl (Show Port) (def show ((x Port)) -> i64 (ensures (>= result 1)) (port-val x)))", " (def run ((d (dyn Show))) -> i64 (ensures (>= result 1)) (show d))", " (def ok-pd () -> i64 (run (pack-dyn Show (make-port 443))))", " (def ok-pp ((p Port)) -> i64 (ensures (<= result 65535)) (show p))"),
    al_cat(port, " (struct Server (port Port)) ", show, " (impl (Show Server) (def show ((x Server)) -> i64 (port-val (Server-port x))))", " (def ok-srv ((s Server)) -> i64 (ensures (>= result 1)) (show s))")
  );
}

/// Wave-T21A trait cases that must be refuted or rejected: an unguarded `make-port` behind direct and `dyn` dispatch,
/// a false impl contract, an unrefined newtype that breaks a `dyn` contract, and the base type with no impl of its own.
// local
[[nodiscard]] AlVal xan_st_t21a_trait_bad() {
  const auto port = xan_st_t21a_port();
  const auto show = xan_st_t21a_show();
  return al_list(
    al_cons(al_cat(port, " ", show, " (impl (Show Port) (def show ((x Port)) -> i64 (port-val x)))", " (def mk ((n i64)) -> i64 (show (make-port n)))"), "could not prove requires of make-port"),
    al_cons(al_cat(port, " ", show, " (impl (Show Port) (def show ((x Port)) -> i64 (port-val x)))", " (def run ((d (dyn Show))) -> i64 (show d))", " (def mk ((n i64)) -> i64 (run (pack-dyn Show (make-port n))))"), "could not prove requires of make-port"),
    al_cons(al_cat(port, " ", show, " (impl (Show Port) (def show ((x Port)) -> i64 (ensures (>= result 2)) (port-val x)))"), "could not prove ensures in __xat_impl_show_port_show"),
    al_cons(al_cat(port, " (newtype UserId i64) ", show, " (impl (Show Port) (def show ((x Port)) -> i64 (port-val x)))", " (impl (Show UserId) (def show ((x UserId)) -> i64 (userid-val x)))", " (def run ((d (dyn Show))) -> i64 (ensures (>= result 1)) (show d))", " (def main () -> i64 (+ (run (pack-dyn Show (make-port 80))) (run (pack-dyn Show (make-userid 0)))))"), "could not prove ensures in run"),
    al_cons(al_cat("(newtype UserId i64) ", show, " (impl (Show UserId) (def show ((x UserId)) -> i64 (userid-val x)))", " (def f ((x i64)) -> i64 (show x))"), "Missing impl for trait method call show at type i64")
  );
}

/// Runs every positive Wave-T21A case, returning `(cons ok count-or-detail)`.
// local
// effects: (!try)
[[nodiscard]] AlVal xan_st_t21a_all_good(auto srcs, int64_t n) {
  if (al_is_null(srcs)) {
    return al_cons(true, n);
  } else {
    const auto r = xan_verify_source(al_head(srcs));
    if (al_truthy(al_head(r))) {
      return xan_st_t21a_all_good(al_tail(srcs), al_fx_add(n, int64_t{1}));
    } else {
      return al_cons(nullptr, al_cat(al_tail(r), " in: ", al_head(srcs)));
    }
  }
}

/// Runs every negative Wave-T21A case, asserting failure with the expected substring.
// local
// effects: (!try)
[[nodiscard]] AlVal xan_st_t21a_all_bad(auto cases, int64_t n) {
  if (al_is_null(cases)) {
    return al_cons(true, n);
  } else {
    const auto r = xan_verify_source(al_head(al_head(cases)));
    if (al_truthy(al_head(r))) {
      return al_cons(nullptr, al_cat("accepted: ", al_head(al_head(cases))));
    } else if (!(al_truthy(xan_str_contains_p(al_tail(r), al_tail(al_head(cases)))))) {
      return al_cons(nullptr, al_cat("wrong reason (", al_tail(r), ") expected (", al_tail(al_head(cases)), ") for: ", al_head(al_head(cases))));
    } else {
      return xan_st_t21a_all_bad(al_tail(cases), al_fx_add(n, int64_t{1}));
    }
  }
}

/// Wave-T21 Pillar A self-test suite for alien-verify.
// effects: (!io !try)
[[nodiscard]] AlVal xan_st_t21a_newtypes() {
  const auto gr = xan_st_t21a_all_good(
    xan_append_fast(xan_st_t21a_good(), xan_st_t21a_trait_good()),
    int64_t{0}
  );
  const auto br = xan_st_t21a_all_bad(
    xan_append_fast(xan_st_t21a_bad(), xan_st_t21a_trait_bad()),
    int64_t{0}
  );
  const auto cnt = xan_verify_source(al_cat(xan_st_t21a_port(), " (def ok ((p Port)) -> i64 (ensures (and (>= result 1) (<= result 65535))) (port-val p))", " (def mk () -> Port (make-port 80))"));
  const auto ok = al_and(
    al_head(gr),
    [&]() -> AlVal {
      return al_and(
        al_head(br),
        [&]() -> AlVal {
          return al_and(
            al_head(cnt),
            [&]() -> AlVal {
              return ((al_at_c<3>(al_tail(cnt)) > int64_t{0}) && (al_at_c<4>(al_tail(cnt)) > int64_t{0}));
            }
          );
        }
      );
    }
  );
  return xan_st_report(
    "t21a-newtypes",
    ok,
    [&]() -> AlVal {
      if (!al_truthy(al_head(gr))) {
        return al_cat("positive suite failed: ", al_str(al_tail(gr)));
      } else if (!al_truthy(al_head(br))) {
        return al_cat("negative suite failed: ", al_str(al_tail(br)));
      } else if (!al_truthy(al_head(cnt))) {
        return al_cat("counted positive failed: ", al_str(al_tail(cnt)));
      } else {
        return al_cat("positive=", al_str(al_tail(gr)), " rejected=", al_str(al_tail(br)), "/", al_str(al_tail(br)), " vcs=", al_str(al_at_c<3>(al_tail(cnt))), " kernel_certs=", al_str(al_at_c<4>(al_tail(cnt))));
      }
    }()
  );
}

