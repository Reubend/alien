// [Alien pure view (cpp) | 68 fns, 0 structs | 0 effectful]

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
inline int64_t al_fx_wrap(uint64_t u) { return static_cast<int64_t>(u << 3) >> 3; }
template <typename A, typename B> inline auto al_div(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_floating_point_v<DA> && std::is_floating_point_v<DB>) {
    return static_cast<double>(a) / static_cast<double>(b);
  } else if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    const int64_t x = static_cast<int64_t>(a), y = static_cast<int64_t>(b);
    if (y == 0) throw std::runtime_error("division by zero");
    if (x == (-9223372036854775807LL - 1) && y == -1) return static_cast<int64_t>(-9223372036854775807LL - 1);
    const int64_t q = x / y, r = x % y;
    return (r != 0 && ((x < 0) != (y < 0))) ? (q - 1) : q;
  } else { (void)a; (void)b; return AlVal{}; }
}
template <typename A, typename B> inline auto al_fx_div(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(al_div(a, b)));
  } else { return al_div(a, b); }
}
template <typename A, typename B> inline auto al_mod(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    const int64_t x = static_cast<int64_t>(a), y = static_cast<int64_t>(b);
    if (y == 0) throw std::runtime_error("modulo by zero");
    if (x == (-9223372036854775807LL - 1) && y == -1) return int64_t{0};
    const int64_t m = x % y;
    return (m != 0 && ((m < 0) != (y < 0))) ? (m + y) : m;
  } else { (void)a; (void)b; return AlVal{}; }
}
template <typename A, typename B> inline auto al_shr(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a))) >> (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL);
  } else { (void)a; (void)b; return AlVal{}; }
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
template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
}
template <typename... Args> inline std::string al_cat(const Args&... args) {
  std::string out;
  (out.append(al_str(args)), ...);
  return out;
}
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

[[nodiscard]] AlVal xa_air_rt_w1d_keccak_data();
[[nodiscard]] AlVal xa_air_rt_w1d_kk_rc_halves();
[[nodiscard]] AlVal xa_air_rt_w1d_kk_rc_bytes(auto hs, auto acc);
[[nodiscard]] AlVal xa_air_rt_w1d_pq_data();
[[nodiscard]] AlVal xa_air_rt_w1d_sha512_data();
[[nodiscard]] AlVal xa_air_rt_w1d_ecc_data();

/// Data definitions for AEAD, Keccak and SHA-512: lazy CPUID flag words, public AES Rcon, Keccak iota constants,
/// SHA-512 round constants and initial values, and error strings.
[[nodiscard]] AlVal xa_air_rt_w1d_aead_data() {
  return xa_append_fast(
    sexp(
      sexp(
        al_sym("data"),
        "rt_d_aead_hw_flags",
        "raw",
        sexp(
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0}
        )
      ),
      sexp(al_sym("data"), "rt_d_aead_bad_key", "string", "AEAD: invalid key length\n"),
      sexp(al_sym("data"), "rt_d_aead_bad_nonce", "string", "AEAD: invalid nonce length\n"),
      sexp(
        al_sym("data"),
        "rt_d_aead_bad_blk",
        "string",
        "AES-128-ECB: block must be 16 bytes\n"
      ),
      sexp(
        al_sym("data"),
        "rt_d_aead_too_long",
        "string",
        "AEAD: plaintext exceeds the per-nonce length limit\n"
      ),
      sexp(
        al_sym("data"),
        "rt_d_aes_rcon",
        "raw",
        sexp(
          int64_t{1},
          int64_t{2},
          int64_t{4},
          int64_t{8},
          int64_t{16},
          int64_t{32},
          int64_t{64},
          int64_t{128},
          int64_t{27},
          int64_t{54},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0}
        )
      )
    ),
    xa_append_fast(
      xa_air_rt_w1d_keccak_data(),
      xa_append_fast(
        xa_air_rt_w1d_pq_data(),
        xa_append_fast(xa_air_rt_w1d_sha512_data(), xa_air_rt_w1d_ecc_data())
      )
    )
  );
}

/// Keccak data: the 24 FIPS 202 iota round constants as little-endian 64-bit slots and the parameter error string.
[[nodiscard]] AlVal xa_air_rt_w1d_keccak_data() {
  return al_list(
    al_list(
      al_sym("data"),
      "rt_d_keccak_rc",
      "raw",
      xa_air_rt_w1d_kk_rc_bytes(xa_air_rt_w1d_kk_rc_halves(), nullptr)
    ),
    sexp(
      al_sym("data"),
      "rt_d_keccak_bad",
      "string",
      "Keccak: invalid sponge rate, domain byte, output length or state\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_pqc_hw_flags",
      "raw",
      sexp(
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0}
      )
    )
  );
}

/// Portable AES-128/256 key expansion (16 B -> 176 B, 32 B -> 240 B) and single-block encryption with `nr` rounds.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_aead_aes_sw() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_aes_gf8_mul",
      sexp(sexp(al_sym("x"), al_sym("i64")), sexp(al_sym("y"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("a"), al_sym("i64"), al_sym("x")),
          sexp(al_sym("b"), al_sym("i64"), al_sym("y")),
          sexp(al_sym("p"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{8}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("lo"),
                al_sym("i64"),
                sexp(al_sym("and"), al_sym("b"), int64_t{72340172838076673LL})
              ),
              sexp(
                al_sym("hi"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("shr"), al_sym("a"), int64_t{7}),
                  int64_t{72340172838076673LL}
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("p"),
              sexp(
                al_sym("xor"),
                al_sym("p"),
                sexp(al_sym("and"), al_sym("a"), sexp(al_sym("*"), al_sym("lo"), int64_t{255}))
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("a"),
              sexp(
                al_sym("xor"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("shl"), al_sym("a"), int64_t{1}),
                  int64_t{-72340172838076674LL}
                ),
                sexp(al_sym("*"), al_sym("hi"), int64_t{27})
              )
            ),
            sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("shr"), al_sym("b"), int64_t{1}))
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("p"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_aes_byte_rot",
      sexp(
        sexp(al_sym("x"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("mask"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("or"),
          sexp(al_sym("and"), sexp(al_sym("shl"), al_sym("x"), al_sym("n")), al_sym("mask")),
          sexp(
            al_sym("and"),
            sexp(al_sym("shr"), al_sym("x"), sexp(al_sym("-"), int64_t{8}, al_sym("n"))),
            sexp(al_sym("xor"), al_sym("mask"), int64_t{-1})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_aes_sub_bytes",
      sexp(sexp(al_sym("x"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("a2"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_aes_gf8_mul", al_sym("x"), al_sym("x"))
          ),
          sexp(
            al_sym("a3"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_aes_gf8_mul", al_sym("a2"), al_sym("x"))
          ),
          sexp(
            al_sym("a6"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_aes_gf8_mul", al_sym("a3"), al_sym("a3"))
          ),
          sexp(
            al_sym("a12"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_aes_gf8_mul", al_sym("a6"), al_sym("a6"))
          ),
          sexp(
            al_sym("a15"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_aes_gf8_mul", al_sym("a12"), al_sym("a3"))
          ),
          sexp(
            al_sym("a30"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_aes_gf8_mul", al_sym("a15"), al_sym("a15"))
          ),
          sexp(
            al_sym("a60"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_aes_gf8_mul", al_sym("a30"), al_sym("a30"))
          ),
          sexp(
            al_sym("a120"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_aes_gf8_mul", al_sym("a60"), al_sym("a60"))
          ),
          sexp(
            al_sym("a240"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_aes_gf8_mul", al_sym("a120"), al_sym("a120"))
          ),
          sexp(
            al_sym("a252"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_aes_gf8_mul", al_sym("a240"), al_sym("a12"))
          ),
          sexp(
            al_sym("a"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_aes_gf8_mul", al_sym("a252"), al_sym("a2"))
          ),
          sexp(
            al_sym("r1"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w1d_aes_byte_rot",
              al_sym("a"),
              int64_t{1},
              int64_t{-72340172838076674LL}
            )
          ),
          sexp(
            al_sym("r2"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w1d_aes_byte_rot",
              al_sym("a"),
              int64_t{2},
              int64_t{-217020518514230020LL}
            )
          ),
          sexp(
            al_sym("r3"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w1d_aes_byte_rot",
              al_sym("a"),
              int64_t{3},
              int64_t{-506381209866536712LL}
            )
          ),
          sexp(
            al_sym("r4"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w1d_aes_byte_rot",
              al_sym("a"),
              int64_t{4},
              int64_t{-1085102592571150096LL}
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("xor"),
            sexp(
              al_sym("xor"),
              sexp(al_sym("xor"), al_sym("a"), al_sym("r1")),
              sexp(al_sym("xor"), al_sym("r2"), al_sym("r3"))
            ),
            sexp(al_sym("xor"), al_sym("r4"), int64_t{7161677110969590627LL})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_aes128_expand_sw",
      sexp(sexp(al_sym("kp"), al_sym("i64")), sexp(al_sym("rk"), al_sym("ptr"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("rc"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_aes_rcon"))
            )
          )
        ),
        sexp(
          al_sym("memcpy"),
          al_sym("rk"),
          sexp(al_sym("i64->ptr"), al_sym("kp")),
          int64_t{16}
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("r"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("r"), int64_t{10}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("po"), al_sym("i64"), sexp(al_sym("*"), al_sym("r"), int64_t{16})),
                sexp(al_sym("no"), al_sym("i64"), sexp(al_sym("+"), al_sym("po"), int64_t{16})),
                sexp(
                  al_sym("word"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      al_sym("rk"),
                      sexp(al_sym("+"), al_sym("po"), int64_t{12})
                    )
                  )
                ),
                sexp(
                  al_sym("rot"),
                  al_sym("i64"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shr"), al_sym("word"), int64_t{8}),
                    sexp(al_sym("shl"), al_sym("word"), int64_t{24})
                  )
                ),
                sexp(
                  al_sym("sb"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_w1d_aes_sub_bytes", al_sym("rot"))
                ),
                sexp(
                  al_sym("first"),
                  al_sym("i32"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("xor"),
                      al_sym("sb"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("rc"), al_sym("r"))
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("rk"),
                al_sym("no"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("xor"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i32"), al_sym("rk"), al_sym("po"))
                    ),
                    sexp(al_sym("zext"), al_sym("i64"), al_sym("first"))
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("j"), al_sym("i64"), int64_t{4})),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("j"), int64_t{16}),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("rk"),
                    sexp(al_sym("+"), al_sym("no"), al_sym("j")),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i8"),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            al_sym("rk"),
                            sexp(al_sym("+"), al_sym("po"), al_sym("j"))
                          )
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            al_sym("rk"),
                            sexp(al_sym("+"), al_sym("no"), sexp(al_sym("-"), al_sym("j"), int64_t{4}))
                          )
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("+"), al_sym("r"), int64_t{1}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_aes256_expand_sw",
      sexp(sexp(al_sym("kp"), al_sym("i64")), sexp(al_sym("rk"), al_sym("ptr"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("rc"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_aes_rcon"))
            )
          )
        ),
        sexp(
          al_sym("memcpy"),
          al_sym("rk"),
          sexp(al_sym("i64->ptr"), al_sym("kp")),
          int64_t{32}
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{8})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), int64_t{60}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("prev"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      al_sym("rk"),
                      sexp(al_sym("*"), sexp(al_sym("-"), al_sym("i"), int64_t{1}), int64_t{4})
                    )
                  )
                ),
                sexp(al_sym("m"), al_sym("i64"), sexp(al_sym("and"), al_sym("i"), int64_t{7})),
                sexp(
                  al_sym("rot"),
                  al_sym("i64"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shr"), al_sym("prev"), int64_t{8}),
                    sexp(al_sym("shl"), al_sym("prev"), int64_t{24})
                  )
                ),
                sexp(
                  al_sym("tw"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("m"), int64_t{0}),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("call"), "rt_w1d_aes_sub_bytes", al_sym("rot")),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          al_sym("rc"),
                          sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("i"), int64_t{3}), int64_t{1})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("m"), int64_t{4}),
                      sexp(al_sym("call"), "rt_w1d_aes_sub_bytes", al_sym("prev")),
                      al_sym("prev")
                    )
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("rk"),
                sexp(al_sym("*"), al_sym("i"), int64_t{4}),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("xor"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i32"),
                        al_sym("rk"),
                        sexp(al_sym("*"), sexp(al_sym("-"), al_sym("i"), int64_t{8}), int64_t{4})
                      )
                    ),
                    al_sym("tw")
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_aes_xtime",
      sexp(sexp(al_sym("x"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("hi"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("x"), int64_t{7}), int64_t{1})
          ),
          sexp(al_sym("m"), al_sym("i64"), sexp(al_sym("-"), int64_t{0}, al_sym("hi")))
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("xor"),
              sexp(al_sym("shl"), al_sym("x"), int64_t{1}),
              sexp(al_sym("and"), al_sym("m"), int64_t{27})
            ),
            int64_t{255}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_aes_enc_sw",
      sexp(
        sexp(al_sym("rk"), al_sym("ptr")),
        sexp(al_sym("nr"), al_sym("i64")),
        sexp(al_sym("inp"), al_sym("i64")),
        sexp(al_sym("outp"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{32})),
          sexp(al_sym("ip"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("inp"))),
          sexp(al_sym("op"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("outp"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{16}),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            al_sym("st"),
            al_sym("i"),
            sexp(
              al_sym("trunc"),
              al_sym("i8"),
              sexp(
                al_sym("xor"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("ip"), al_sym("i"))
                ),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("rk"), al_sym("i"))
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("r"), al_sym("i64"), int64_t{1})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<="), al_sym("r"), al_sym("nr")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("ro"), al_sym("i64"), sexp(al_sym("*"), al_sym("r"), int64_t{16}))),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("st"),
                int64_t{0},
                sexp(
                  al_sym("call"),
                  "rt_w1d_aes_sub_bytes",
                  sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("st"),
                int64_t{8},
                sexp(
                  al_sym("call"),
                  "rt_w1d_aes_sub_bytes",
                  sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{8})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("st"),
                int64_t{16},
                sexp(al_sym("load"), al_sym("i8"), al_sym("st"), int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("st"),
                int64_t{17},
                sexp(al_sym("load"), al_sym("i8"), al_sym("st"), int64_t{5})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("st"),
                int64_t{18},
                sexp(al_sym("load"), al_sym("i8"), al_sym("st"), int64_t{10})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("st"),
                int64_t{19},
                sexp(al_sym("load"), al_sym("i8"), al_sym("st"), int64_t{15})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("st"),
                int64_t{20},
                sexp(al_sym("load"), al_sym("i8"), al_sym("st"), int64_t{4})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("st"),
                int64_t{21},
                sexp(al_sym("load"), al_sym("i8"), al_sym("st"), int64_t{9})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("st"),
                int64_t{22},
                sexp(al_sym("load"), al_sym("i8"), al_sym("st"), int64_t{14})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("st"),
                int64_t{23},
                sexp(al_sym("load"), al_sym("i8"), al_sym("st"), int64_t{3})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("st"),
                int64_t{24},
                sexp(al_sym("load"), al_sym("i8"), al_sym("st"), int64_t{8})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("st"),
                int64_t{25},
                sexp(al_sym("load"), al_sym("i8"), al_sym("st"), int64_t{13})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("st"),
                int64_t{26},
                sexp(al_sym("load"), al_sym("i8"), al_sym("st"), int64_t{2})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("st"),
                int64_t{27},
                sexp(al_sym("load"), al_sym("i8"), al_sym("st"), int64_t{7})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("st"),
                int64_t{28},
                sexp(al_sym("load"), al_sym("i8"), al_sym("st"), int64_t{12})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("st"),
                int64_t{29},
                sexp(al_sym("load"), al_sym("i8"), al_sym("st"), int64_t{1})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("st"),
                int64_t{30},
                sexp(al_sym("load"), al_sym("i8"), al_sym("st"), int64_t{6})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("st"),
                int64_t{31},
                sexp(al_sym("load"), al_sym("i8"), al_sym("st"), int64_t{11})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("r"), al_sym("nr")),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("c"), al_sym("i64"), int64_t{0})),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("c"), int64_t{16}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("a0"),
                          al_sym("i64"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              al_sym("st"),
                              sexp(al_sym("+"), int64_t{16}, al_sym("c"))
                            )
                          )
                        ),
                        sexp(
                          al_sym("a1"),
                          al_sym("i64"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              al_sym("st"),
                              sexp(al_sym("+"), int64_t{17}, al_sym("c"))
                            )
                          )
                        ),
                        sexp(
                          al_sym("a2"),
                          al_sym("i64"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              al_sym("st"),
                              sexp(al_sym("+"), int64_t{18}, al_sym("c"))
                            )
                          )
                        ),
                        sexp(
                          al_sym("a3"),
                          al_sym("i64"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              al_sym("st"),
                              sexp(al_sym("+"), int64_t{19}, al_sym("c"))
                            )
                          )
                        ),
                        sexp(
                          al_sym("t0"),
                          al_sym("i64"),
                          sexp(
                            al_sym("xor"),
                            sexp(al_sym("xor"), al_sym("a0"), al_sym("a1")),
                            sexp(al_sym("xor"), al_sym("a2"), al_sym("a3"))
                          )
                        ),
                        sexp(
                          al_sym("x0"),
                          al_sym("i64"),
                          sexp(
                            al_sym("call"),
                            "rt_w1d_aes_xtime",
                            sexp(al_sym("xor"), al_sym("a0"), al_sym("a1"))
                          )
                        ),
                        sexp(
                          al_sym("x1"),
                          al_sym("i64"),
                          sexp(
                            al_sym("call"),
                            "rt_w1d_aes_xtime",
                            sexp(al_sym("xor"), al_sym("a1"), al_sym("a2"))
                          )
                        ),
                        sexp(
                          al_sym("x2"),
                          al_sym("i64"),
                          sexp(
                            al_sym("call"),
                            "rt_w1d_aes_xtime",
                            sexp(al_sym("xor"), al_sym("a2"), al_sym("a3"))
                          )
                        ),
                        sexp(
                          al_sym("x3"),
                          al_sym("i64"),
                          sexp(
                            al_sym("call"),
                            "rt_w1d_aes_xtime",
                            sexp(al_sym("xor"), al_sym("a3"), al_sym("a0"))
                          )
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i8"),
                        al_sym("st"),
                        al_sym("c"),
                        sexp(
                          al_sym("trunc"),
                          al_sym("i8"),
                          sexp(
                            al_sym("xor"),
                            sexp(al_sym("xor"), al_sym("a0"), sexp(al_sym("xor"), al_sym("t0"), al_sym("x0"))),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i8"),
                                al_sym("rk"),
                                sexp(al_sym("+"), al_sym("ro"), al_sym("c"))
                              )
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i8"),
                        al_sym("st"),
                        sexp(al_sym("+"), al_sym("c"), int64_t{1}),
                        sexp(
                          al_sym("trunc"),
                          al_sym("i8"),
                          sexp(
                            al_sym("xor"),
                            sexp(al_sym("xor"), al_sym("a1"), sexp(al_sym("xor"), al_sym("t0"), al_sym("x1"))),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i8"),
                                al_sym("rk"),
                                sexp(al_sym("+"), al_sym("ro"), sexp(al_sym("+"), al_sym("c"), int64_t{1}))
                              )
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i8"),
                        al_sym("st"),
                        sexp(al_sym("+"), al_sym("c"), int64_t{2}),
                        sexp(
                          al_sym("trunc"),
                          al_sym("i8"),
                          sexp(
                            al_sym("xor"),
                            sexp(al_sym("xor"), al_sym("a2"), sexp(al_sym("xor"), al_sym("t0"), al_sym("x2"))),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i8"),
                                al_sym("rk"),
                                sexp(al_sym("+"), al_sym("ro"), sexp(al_sym("+"), al_sym("c"), int64_t{2}))
                              )
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i8"),
                        al_sym("st"),
                        sexp(al_sym("+"), al_sym("c"), int64_t{3}),
                        sexp(
                          al_sym("trunc"),
                          al_sym("i8"),
                          sexp(
                            al_sym("xor"),
                            sexp(al_sym("xor"), al_sym("a3"), sexp(al_sym("xor"), al_sym("t0"), al_sym("x3"))),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i8"),
                                al_sym("rk"),
                                sexp(al_sym("+"), al_sym("ro"), sexp(al_sym("+"), al_sym("c"), int64_t{3}))
                              )
                            )
                          )
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{4}))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("k"), int64_t{16}),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      al_sym("op"),
                      al_sym("k"),
                      sexp(
                        al_sym("trunc"),
                        al_sym("i8"),
                        sexp(
                          al_sym("xor"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              al_sym("st"),
                              sexp(al_sym("+"), int64_t{16}, al_sym("k"))
                            )
                          ),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              al_sym("rk"),
                              sexp(al_sym("+"), al_sym("ro"), al_sym("k"))
                            )
                          )
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("+"), al_sym("r"), int64_t{1}))
          )
        ),
        sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("st"), int64_t{32})
      )
    )
  );
}

/// Portable GHASH helpers and buffer wipe (`rt_w1d_ghash_mul_sw`, `rt_w1d_ghash_update_sw`, `rt_w1d_gcm_tag_sw`, `rt_w1d_aead_zero_buf`).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_aead_ghash_sw() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_ghash_mul_sw",
      sexp(sexp(al_sym("x"), al_sym("ptr")), sexp(al_sym("h"), al_sym("ptr"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("xh"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("x"), int64_t{0})
          ),
          sexp(
            al_sym("xl"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("x"), int64_t{8})
          ),
          sexp(
            al_sym("vh"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("h"), int64_t{0})
          ),
          sexp(
            al_sym("vl"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("h"), int64_t{8})
          ),
          sexp(al_sym("zh"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("zl"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{128}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("bit"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("i"), int64_t{64}),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("shr"), al_sym("xh"), sexp(al_sym("-"), int64_t{63}, al_sym("i"))),
                    int64_t{1}
                  ),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("shr"), al_sym("xl"), sexp(al_sym("-"), int64_t{127}, al_sym("i"))),
                    int64_t{1}
                  )
                )
              ),
              sexp(al_sym("mask"), al_sym("i64"), sexp(al_sym("-"), int64_t{0}, al_sym("bit")))
            ),
            sexp(
              al_sym("set!"),
              al_sym("zh"),
              sexp(al_sym("xor"), al_sym("zh"), sexp(al_sym("and"), al_sym("vh"), al_sym("mask")))
            ),
            sexp(
              al_sym("set!"),
              al_sym("zl"),
              sexp(al_sym("xor"), al_sym("zl"), sexp(al_sym("and"), al_sym("vl"), al_sym("mask")))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("lsb"), al_sym("i64"), sexp(al_sym("and"), al_sym("vl"), int64_t{1})),
                sexp(al_sym("rm"), al_sym("i64"), sexp(al_sym("-"), int64_t{0}, al_sym("lsb")))
              ),
              sexp(
                al_sym("set!"),
                al_sym("vl"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shr"), al_sym("vl"), int64_t{1}),
                  sexp(al_sym("shl"), al_sym("vh"), int64_t{63})
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("vh"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("shr"), al_sym("vh"), int64_t{1}),
                  sexp(al_sym("and"), al_sym("rm"), int64_t{-2233785415175766016LL})
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("x"), int64_t{0}, al_sym("zh")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("x"), int64_t{8}, al_sym("zl"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ghash_update_sw",
      sexp(
        sexp(al_sym("x"), al_sym("ptr")),
        sexp(al_sym("h"), al_sym("ptr")),
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("blen"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("pos"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("tmp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("blen")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("p"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bp"), al_sym("pos")))
              ),
              sexp(
                al_sym("bh"),
                al_sym("i64"),
                sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{0}))
              ),
              sexp(
                al_sym("bl"),
                al_sym("i64"),
                sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{8}))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("x"),
              int64_t{0},
              sexp(
                al_sym("xor"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("x"), int64_t{0}),
                al_sym("bh")
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("x"),
              int64_t{8},
              sexp(
                al_sym("xor"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("x"), int64_t{8}),
                al_sym("bl")
              )
            ),
            sexp(al_sym("call-void"), "rt_w1d_ghash_mul_sw", al_sym("x"), al_sym("h"))
          ),
          sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{16}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("pos"), al_sym("blen")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("blen"), al_sym("pos")))),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tmp"), int64_t{0}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tmp"), int64_t{8}, int64_t{0}),
            sexp(
              al_sym("memcpy"),
              al_sym("tmp"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bp"), al_sym("pos"))),
              al_sym("rem")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("x"),
              int64_t{0},
              sexp(
                al_sym("xor"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("x"), int64_t{0}),
                sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("tmp"), int64_t{0}))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("x"),
              int64_t{8},
              sexp(
                al_sym("xor"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("x"), int64_t{8}),
                sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("tmp"), int64_t{8}))
              )
            ),
            sexp(al_sym("call-void"), "rt_w1d_ghash_mul_sw", al_sym("x"), al_sym("h"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_gcm_tag_sw",
      sexp(
        sexp(al_sym("x"), al_sym("ptr")),
        sexp(al_sym("h"), al_sym("ptr")),
        sexp(al_sym("ej0"), al_sym("ptr")),
        sexp(al_sym("alen"), al_sym("i64")),
        sexp(al_sym("ilen"), al_sym("i64")),
        sexp(al_sym("tp"), al_sym("ptr"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("x"),
        int64_t{0},
        sexp(
          al_sym("xor"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("x"), int64_t{0}),
          sexp(al_sym("shl"), al_sym("alen"), int64_t{3})
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("x"),
        int64_t{8},
        sexp(
          al_sym("xor"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("x"), int64_t{8}),
          sexp(al_sym("shl"), al_sym("ilen"), int64_t{3})
        )
      ),
      sexp(al_sym("call-void"), "rt_w1d_ghash_mul_sw", al_sym("x"), al_sym("h")),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("tp"),
        int64_t{0},
        sexp(
          al_sym("xor"),
          sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("x"), int64_t{0})),
          sexp(al_sym("load"), al_sym("i64"), al_sym("ej0"), int64_t{0})
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("tp"),
        int64_t{8},
        sexp(
          al_sym("xor"),
          sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("x"), int64_t{8})),
          sexp(al_sym("load"), al_sym("i64"), al_sym("ej0"), int64_t{8})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_aead_zero_buf",
      sexp(sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("base"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("p"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("i"))),
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
        )
      ),
      sexp(al_sym("fence"))
    )
  );
}

/// Portable AES-128/256-GCM fallback (`rt_w1d_aes_gcm_sw`), supporting 12-byte and SP 800-38D §7.1 arbitrary-length IVs.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_aead_gcm_sw() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_aes_gcm_sw",
      sexp(sexp(al_sym("ctx"), al_sym("ptr")), sexp(al_sym("nr"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("kp"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{0})
          ),
          sexp(
            al_sym("np"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{8})
          ),
          sexp(
            al_sym("ap"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{16})
          ),
          sexp(
            al_sym("alen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{24})
          ),
          sexp(
            al_sym("inp"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{32})
          ),
          sexp(
            al_sym("ilen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{40})
          ),
          sexp(
            al_sym("outp"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{48})
          ),
          sexp(
            al_sym("tagp"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{56})
          ),
          sexp(
            al_sym("isdec"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{64})
          ),
          sexp(
            al_sym("nlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{80})
          ),
          sexp(al_sym("rk"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{240})),
          sexp(al_sym("hraw"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(al_sym("h"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(al_sym("x"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(al_sym("j0"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(al_sym("ej0"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(al_sym("ks"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("nr"), int64_t{14}),
          sexp(al_sym("call-void"), "rt_w1d_aes256_expand_sw", al_sym("kp"), al_sym("rk")),
          sexp(al_sym("call-void"), "rt_w1d_aes128_expand_sw", al_sym("kp"), al_sym("rk"))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("hraw"), int64_t{0}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("hraw"), int64_t{8}, int64_t{0}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_aes_enc_sw",
          al_sym("rk"),
          al_sym("nr"),
          sexp(al_sym("ptr->i64"), al_sym("hraw")),
          sexp(al_sym("ptr->i64"), al_sym("hraw"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("h"),
          int64_t{0},
          sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("hraw"), int64_t{0}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("h"),
          int64_t{8},
          sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("hraw"), int64_t{8}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("nlen"), int64_t{12}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("memcpy"),
              al_sym("j0"),
              sexp(al_sym("i64->ptr"), al_sym("np")),
              int64_t{12}
            ),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              al_sym("j0"),
              int64_t{12},
              sexp(al_sym("bswap32"), sexp(al_sym("trunc"), al_sym("i32"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("store"), al_sym("i64"), al_sym("x"), int64_t{0}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("x"), int64_t{8}, int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_ghash_update_sw",
              al_sym("x"),
              al_sym("h"),
              al_sym("np"),
              al_sym("nlen")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("x"),
              int64_t{8},
              sexp(
                al_sym("xor"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("x"), int64_t{8}),
                sexp(al_sym("shl"), al_sym("nlen"), int64_t{3})
              )
            ),
            sexp(al_sym("call-void"), "rt_w1d_ghash_mul_sw", al_sym("x"), al_sym("h")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("j0"),
              int64_t{0},
              sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("x"), int64_t{0}))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("j0"),
              int64_t{8},
              sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("x"), int64_t{8}))
            )
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_aes_enc_sw",
          al_sym("rk"),
          al_sym("nr"),
          sexp(al_sym("ptr->i64"), al_sym("j0")),
          sexp(al_sym("ptr->i64"), al_sym("ej0"))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("x"), int64_t{0}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("x"), int64_t{8}, int64_t{0}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ghash_update_sw",
          al_sym("x"),
          al_sym("h"),
          al_sym("ap"),
          al_sym("alen")
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ok"), al_sym("i64"), int64_t{1})),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("isdec"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("tag"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))),
              sexp(
                al_sym("call-void"),
                "rt_w1d_ghash_update_sw",
                al_sym("x"),
                al_sym("h"),
                al_sym("inp"),
                al_sym("ilen")
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1d_gcm_tag_sw",
                al_sym("x"),
                al_sym("h"),
                al_sym("ej0"),
                al_sym("alen"),
                al_sym("ilen"),
                al_sym("tag")
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_aead_tag_eq",
                    sexp(al_sym("ptr->i64"), al_sym("tag")),
                    al_sym("tagp")
                  ),
                  int64_t{1}
                ),
                sexp(al_sym("set!"), al_sym("ok"), int64_t{0})
              ),
              sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("tag"), int64_t{16})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ok"), int64_t{1}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ctr"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("bswap32"), sexp(al_sym("load"), al_sym("i32"), al_sym("j0"), int64_t{12}))
                        ),
                        int64_t{1}
                      ),
                      int64_t{4294967295LL}
                    )
                  ),
                  sexp(al_sym("pos"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("pos"), al_sym("ilen")),
                  sexp(
                    al_sym("store"),
                    al_sym("i32"),
                    al_sym("j0"),
                    int64_t{12},
                    sexp(al_sym("bswap32"), sexp(al_sym("trunc"), al_sym("i32"), al_sym("ctr")))
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("ctr"),
                    sexp(al_sym("and"), sexp(al_sym("+"), al_sym("ctr"), int64_t{1}), int64_t{4294967295LL})
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_aes_enc_sw",
                    al_sym("rk"),
                    al_sym("nr"),
                    sexp(al_sym("ptr->i64"), al_sym("j0")),
                    sexp(al_sym("ptr->i64"), al_sym("ks"))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("ilen"), al_sym("pos")))),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("rem"), int64_t{16}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("ip"),
                            al_sym("ptr"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("inp"), al_sym("pos")))
                          ),
                          sexp(
                            al_sym("op"),
                            al_sym("ptr"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("outp"), al_sym("pos")))
                          )
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("op"),
                          int64_t{0},
                          sexp(
                            al_sym("xor"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("ip"), int64_t{0}),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("ks"), int64_t{0})
                          )
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("op"),
                          int64_t{8},
                          sexp(
                            al_sym("xor"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("ip"), int64_t{8}),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("ks"), int64_t{8})
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{16}))
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("<"), al_sym("k"), al_sym("rem")),
                          sexp(
                            al_sym("store"),
                            al_sym("i8"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("+"), al_sym("outp"), sexp(al_sym("+"), al_sym("pos"), al_sym("k")))
                            ),
                            int64_t{0},
                            sexp(
                              al_sym("trunc"),
                              al_sym("i8"),
                              sexp(
                                al_sym("xor"),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("load"),
                                    al_sym("i8"),
                                    sexp(
                                      al_sym("i64->ptr"),
                                      sexp(al_sym("+"), al_sym("inp"), sexp(al_sym("+"), al_sym("pos"), al_sym("k")))
                                    ),
                                    int64_t{0}
                                  )
                                ),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(al_sym("load"), al_sym("i8"), al_sym("ks"), al_sym("k"))
                                )
                              )
                            )
                          ),
                          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                        ),
                        sexp(al_sym("set!"), al_sym("pos"), al_sym("ilen"))
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("isdec"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_ghash_update_sw",
                    al_sym("x"),
                    al_sym("h"),
                    al_sym("outp"),
                    al_sym("ilen")
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_gcm_tag_sw",
                    al_sym("x"),
                    al_sym("h"),
                    al_sym("ej0"),
                    al_sym("alen"),
                    al_sym("ilen"),
                    sexp(al_sym("i64->ptr"), al_sym("tagp"))
                  )
                )
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("rk"), int64_t{240}),
          sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("hraw"), int64_t{16}),
          sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("h"), int64_t{16}),
          sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("j0"), int64_t{16}),
          sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("ej0"), int64_t{16}),
          sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("ks"), int64_t{16}),
          sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("x"), int64_t{16}),
          sexp(al_sym("ret"), al_sym("ok"))
        )
      )
    )
  );
}

/// Portable RFC 8439 ChaCha20 1-block and XOR stream routines (`rt_w1d_chacha20_block_sw`, `rt_w1d_chacha20_xor_sw`).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_aead_chacha_sw() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_chacha20_block_sw",
      sexp(
        sexp(al_sym("kp"), al_sym("i64")),
        sexp(al_sym("np"), al_sym("i64")),
        sexp(al_sym("ctr"), al_sym("i64")),
        sexp(al_sym("out64"), al_sym("ptr"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("k"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("kp"))),
          sexp(al_sym("n"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("np"))),
          sexp(al_sym("s0"), al_sym("i64"), int64_t{1634760805}),
          sexp(al_sym("s1"), al_sym("i64"), int64_t{857760878}),
          sexp(al_sym("s2"), al_sym("i64"), int64_t{2036477234}),
          sexp(al_sym("s3"), al_sym("i64"), int64_t{1797285236}),
          sexp(
            al_sym("s4"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("k"), int64_t{0})
            )
          ),
          sexp(
            al_sym("s5"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("k"), int64_t{4})
            )
          ),
          sexp(
            al_sym("s6"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("k"), int64_t{8})
            )
          ),
          sexp(
            al_sym("s7"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("k"), int64_t{12})
            )
          ),
          sexp(
            al_sym("s8"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("k"), int64_t{16})
            )
          ),
          sexp(
            al_sym("s9"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("k"), int64_t{20})
            )
          ),
          sexp(
            al_sym("s10"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("k"), int64_t{24})
            )
          ),
          sexp(
            al_sym("s11"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("k"), int64_t{28})
            )
          ),
          sexp(al_sym("s12"), al_sym("i64"), al_sym("ctr")),
          sexp(
            al_sym("s13"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("n"), int64_t{0})
            )
          ),
          sexp(
            al_sym("s14"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("n"), int64_t{4})
            )
          ),
          sexp(
            al_sym("s15"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("n"), int64_t{8})
            )
          ),
          sexp(al_sym("x0"), al_sym("i64"), al_sym("s0")),
          sexp(al_sym("x1"), al_sym("i64"), al_sym("s1")),
          sexp(al_sym("x2"), al_sym("i64"), al_sym("s2")),
          sexp(al_sym("x3"), al_sym("i64"), al_sym("s3")),
          sexp(al_sym("x4"), al_sym("i64"), al_sym("s4")),
          sexp(al_sym("x5"), al_sym("i64"), al_sym("s5")),
          sexp(al_sym("x6"), al_sym("i64"), al_sym("s6")),
          sexp(al_sym("x7"), al_sym("i64"), al_sym("s7")),
          sexp(al_sym("x8"), al_sym("i64"), al_sym("s8")),
          sexp(al_sym("x9"), al_sym("i64"), al_sym("s9")),
          sexp(al_sym("x10"), al_sym("i64"), al_sym("s10")),
          sexp(al_sym("x11"), al_sym("i64"), al_sym("s11")),
          sexp(al_sym("x12"), al_sym("i64"), al_sym("s12")),
          sexp(al_sym("x13"), al_sym("i64"), al_sym("s13")),
          sexp(al_sym("x14"), al_sym("i64"), al_sym("s14")),
          sexp(al_sym("x15"), al_sym("i64"), al_sym("s15")),
          sexp(al_sym("r"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("r"), int64_t{10}),
          sexp(al_sym("set!"), al_sym("x0"), sexp(al_sym("+"), al_sym("x0"), al_sym("x4"))),
          sexp(
            al_sym("set!"),
            al_sym("x12"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x12"), al_sym("x0")), int64_t{16})
          ),
          sexp(al_sym("set!"), al_sym("x8"), sexp(al_sym("+"), al_sym("x8"), al_sym("x12"))),
          sexp(
            al_sym("set!"),
            al_sym("x4"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x4"), al_sym("x8")), int64_t{20})
          ),
          sexp(al_sym("set!"), al_sym("x0"), sexp(al_sym("+"), al_sym("x0"), al_sym("x4"))),
          sexp(
            al_sym("set!"),
            al_sym("x12"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x12"), al_sym("x0")), int64_t{24})
          ),
          sexp(al_sym("set!"), al_sym("x8"), sexp(al_sym("+"), al_sym("x8"), al_sym("x12"))),
          sexp(
            al_sym("set!"),
            al_sym("x4"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x4"), al_sym("x8")), int64_t{25})
          ),
          sexp(al_sym("set!"), al_sym("x1"), sexp(al_sym("+"), al_sym("x1"), al_sym("x5"))),
          sexp(
            al_sym("set!"),
            al_sym("x13"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x13"), al_sym("x1")), int64_t{16})
          ),
          sexp(al_sym("set!"), al_sym("x9"), sexp(al_sym("+"), al_sym("x9"), al_sym("x13"))),
          sexp(
            al_sym("set!"),
            al_sym("x5"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x5"), al_sym("x9")), int64_t{20})
          ),
          sexp(al_sym("set!"), al_sym("x1"), sexp(al_sym("+"), al_sym("x1"), al_sym("x5"))),
          sexp(
            al_sym("set!"),
            al_sym("x13"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x13"), al_sym("x1")), int64_t{24})
          ),
          sexp(al_sym("set!"), al_sym("x9"), sexp(al_sym("+"), al_sym("x9"), al_sym("x13"))),
          sexp(
            al_sym("set!"),
            al_sym("x5"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x5"), al_sym("x9")), int64_t{25})
          ),
          sexp(al_sym("set!"), al_sym("x2"), sexp(al_sym("+"), al_sym("x2"), al_sym("x6"))),
          sexp(
            al_sym("set!"),
            al_sym("x14"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x14"), al_sym("x2")), int64_t{16})
          ),
          sexp(al_sym("set!"), al_sym("x10"), sexp(al_sym("+"), al_sym("x10"), al_sym("x14"))),
          sexp(
            al_sym("set!"),
            al_sym("x6"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x6"), al_sym("x10")), int64_t{20})
          ),
          sexp(al_sym("set!"), al_sym("x2"), sexp(al_sym("+"), al_sym("x2"), al_sym("x6"))),
          sexp(
            al_sym("set!"),
            al_sym("x14"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x14"), al_sym("x2")), int64_t{24})
          ),
          sexp(al_sym("set!"), al_sym("x10"), sexp(al_sym("+"), al_sym("x10"), al_sym("x14"))),
          sexp(
            al_sym("set!"),
            al_sym("x6"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x6"), al_sym("x10")), int64_t{25})
          ),
          sexp(al_sym("set!"), al_sym("x3"), sexp(al_sym("+"), al_sym("x3"), al_sym("x7"))),
          sexp(
            al_sym("set!"),
            al_sym("x15"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x15"), al_sym("x3")), int64_t{16})
          ),
          sexp(al_sym("set!"), al_sym("x11"), sexp(al_sym("+"), al_sym("x11"), al_sym("x15"))),
          sexp(
            al_sym("set!"),
            al_sym("x7"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x7"), al_sym("x11")), int64_t{20})
          ),
          sexp(al_sym("set!"), al_sym("x3"), sexp(al_sym("+"), al_sym("x3"), al_sym("x7"))),
          sexp(
            al_sym("set!"),
            al_sym("x15"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x15"), al_sym("x3")), int64_t{24})
          ),
          sexp(al_sym("set!"), al_sym("x11"), sexp(al_sym("+"), al_sym("x11"), al_sym("x15"))),
          sexp(
            al_sym("set!"),
            al_sym("x7"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x7"), al_sym("x11")), int64_t{25})
          ),
          sexp(al_sym("set!"), al_sym("x0"), sexp(al_sym("+"), al_sym("x0"), al_sym("x5"))),
          sexp(
            al_sym("set!"),
            al_sym("x15"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x15"), al_sym("x0")), int64_t{16})
          ),
          sexp(al_sym("set!"), al_sym("x10"), sexp(al_sym("+"), al_sym("x10"), al_sym("x15"))),
          sexp(
            al_sym("set!"),
            al_sym("x5"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x5"), al_sym("x10")), int64_t{20})
          ),
          sexp(al_sym("set!"), al_sym("x0"), sexp(al_sym("+"), al_sym("x0"), al_sym("x5"))),
          sexp(
            al_sym("set!"),
            al_sym("x15"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x15"), al_sym("x0")), int64_t{24})
          ),
          sexp(al_sym("set!"), al_sym("x10"), sexp(al_sym("+"), al_sym("x10"), al_sym("x15"))),
          sexp(
            al_sym("set!"),
            al_sym("x5"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x5"), al_sym("x10")), int64_t{25})
          ),
          sexp(al_sym("set!"), al_sym("x1"), sexp(al_sym("+"), al_sym("x1"), al_sym("x6"))),
          sexp(
            al_sym("set!"),
            al_sym("x12"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x12"), al_sym("x1")), int64_t{16})
          ),
          sexp(al_sym("set!"), al_sym("x11"), sexp(al_sym("+"), al_sym("x11"), al_sym("x12"))),
          sexp(
            al_sym("set!"),
            al_sym("x6"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x6"), al_sym("x11")), int64_t{20})
          ),
          sexp(al_sym("set!"), al_sym("x1"), sexp(al_sym("+"), al_sym("x1"), al_sym("x6"))),
          sexp(
            al_sym("set!"),
            al_sym("x12"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x12"), al_sym("x1")), int64_t{24})
          ),
          sexp(al_sym("set!"), al_sym("x11"), sexp(al_sym("+"), al_sym("x11"), al_sym("x12"))),
          sexp(
            al_sym("set!"),
            al_sym("x6"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x6"), al_sym("x11")), int64_t{25})
          ),
          sexp(al_sym("set!"), al_sym("x2"), sexp(al_sym("+"), al_sym("x2"), al_sym("x7"))),
          sexp(
            al_sym("set!"),
            al_sym("x13"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x13"), al_sym("x2")), int64_t{16})
          ),
          sexp(al_sym("set!"), al_sym("x8"), sexp(al_sym("+"), al_sym("x8"), al_sym("x13"))),
          sexp(
            al_sym("set!"),
            al_sym("x7"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x7"), al_sym("x8")), int64_t{20})
          ),
          sexp(al_sym("set!"), al_sym("x2"), sexp(al_sym("+"), al_sym("x2"), al_sym("x7"))),
          sexp(
            al_sym("set!"),
            al_sym("x13"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x13"), al_sym("x2")), int64_t{24})
          ),
          sexp(al_sym("set!"), al_sym("x8"), sexp(al_sym("+"), al_sym("x8"), al_sym("x13"))),
          sexp(
            al_sym("set!"),
            al_sym("x7"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x7"), al_sym("x8")), int64_t{25})
          ),
          sexp(al_sym("set!"), al_sym("x3"), sexp(al_sym("+"), al_sym("x3"), al_sym("x4"))),
          sexp(
            al_sym("set!"),
            al_sym("x14"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x14"), al_sym("x3")), int64_t{16})
          ),
          sexp(al_sym("set!"), al_sym("x9"), sexp(al_sym("+"), al_sym("x9"), al_sym("x14"))),
          sexp(
            al_sym("set!"),
            al_sym("x4"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x4"), al_sym("x9")), int64_t{20})
          ),
          sexp(al_sym("set!"), al_sym("x3"), sexp(al_sym("+"), al_sym("x3"), al_sym("x4"))),
          sexp(
            al_sym("set!"),
            al_sym("x14"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x14"), al_sym("x3")), int64_t{24})
          ),
          sexp(al_sym("set!"), al_sym("x9"), sexp(al_sym("+"), al_sym("x9"), al_sym("x14"))),
          sexp(
            al_sym("set!"),
            al_sym("x4"),
            sexp(al_sym("rotr32"), sexp(al_sym("xor"), al_sym("x4"), al_sym("x9")), int64_t{25})
          ),
          sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("+"), al_sym("r"), int64_t{1}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("out64"),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("x0"), al_sym("s0")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("out64"),
          int64_t{4},
          sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("x1"), al_sym("s1")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("out64"),
          int64_t{8},
          sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("x2"), al_sym("s2")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("out64"),
          int64_t{12},
          sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("x3"), al_sym("s3")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("out64"),
          int64_t{16},
          sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("x4"), al_sym("s4")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("out64"),
          int64_t{20},
          sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("x5"), al_sym("s5")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("out64"),
          int64_t{24},
          sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("x6"), al_sym("s6")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("out64"),
          int64_t{28},
          sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("x7"), al_sym("s7")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("out64"),
          int64_t{32},
          sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("x8"), al_sym("s8")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("out64"),
          int64_t{36},
          sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("x9"), al_sym("s9")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("out64"),
          int64_t{40},
          sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("x10"), al_sym("s10")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("out64"),
          int64_t{44},
          sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("x11"), al_sym("s11")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("out64"),
          int64_t{48},
          sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("x12"), al_sym("s12")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("out64"),
          int64_t{52},
          sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("x13"), al_sym("s13")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("out64"),
          int64_t{56},
          sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("x14"), al_sym("s14")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("out64"),
          int64_t{60},
          sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("x15"), al_sym("s15")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_chacha20_xor_sw",
      sexp(
        sexp(al_sym("kp"), al_sym("i64")),
        sexp(al_sym("np"), al_sym("i64")),
        sexp(al_sym("ctr"), al_sym("i64")),
        sexp(al_sym("inp"), al_sym("i64")),
        sexp(al_sym("ilen"), al_sym("i64")),
        sexp(al_sym("outp"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ks"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{64})),
          sexp(al_sym("pos"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("pos"), al_sym("ilen")),
          sexp(
            al_sym("call-void"),
            "rt_w1d_chacha20_block_sw",
            al_sym("kp"),
            al_sym("np"),
            al_sym("ctr"),
            al_sym("ks")
          ),
          sexp(
            al_sym("set!"),
            al_sym("ctr"),
            sexp(al_sym("and"), sexp(al_sym("+"), al_sym("ctr"), int64_t{1}), int64_t{4294967295LL})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("ilen"), al_sym("pos")))),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("rem"), int64_t{64}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("j"), al_sym("i64"), int64_t{0})),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("j"), int64_t{64}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("outp"), sexp(al_sym("+"), al_sym("pos"), al_sym("j")))
                    ),
                    int64_t{0},
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), al_sym("inp"), sexp(al_sym("+"), al_sym("pos"), al_sym("j")))
                        ),
                        int64_t{0}
                      ),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("ks"), al_sym("j"))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{8}))
                ),
                sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{64}))
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("rem")),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("outp"), sexp(al_sym("+"), al_sym("pos"), al_sym("k")))
                    ),
                    int64_t{0},
                    sexp(
                      al_sym("trunc"),
                      al_sym("i8"),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("+"), al_sym("inp"), sexp(al_sym("+"), al_sym("pos"), al_sym("k")))
                            ),
                            int64_t{0}
                          )
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i8"),
                          sexp(al_sym("load"), al_sym("i8"), al_sym("ks"), al_sym("k"))
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                ),
                sexp(al_sym("set!"), al_sym("pos"), al_sym("ilen"))
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("ks"), int64_t{64})
        )
      )
    )
  );
}

/// Fast constant-time 5x26-bit Poly1305 (Donna layout) for RFC 8439 AEAD MAC.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_aead_poly1305() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_poly1305_blk",
      sexp(
        sexp(al_sym("st"), al_sym("ptr")),
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("hibit"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("bp"))),
          sexp(
            al_sym("t0"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("p"), int64_t{0})
            )
          ),
          sexp(
            al_sym("t1"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("p"), int64_t{4})
            )
          ),
          sexp(
            al_sym("t2"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("p"), int64_t{8})
            )
          ),
          sexp(
            al_sym("t3"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("p"), int64_t{12})
            )
          ),
          sexp(
            al_sym("h0"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0}),
              sexp(al_sym("and"), al_sym("t0"), int64_t{67108863})
            )
          ),
          sexp(
            al_sym("h1"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{8}),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shr"), al_sym("t0"), int64_t{26}),
                  sexp(al_sym("shl"), al_sym("t1"), int64_t{6})
                ),
                int64_t{67108863}
              )
            )
          ),
          sexp(
            al_sym("h2"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{16}),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shr"), al_sym("t1"), int64_t{20}),
                  sexp(al_sym("shl"), al_sym("t2"), int64_t{12})
                ),
                int64_t{67108863}
              )
            )
          ),
          sexp(
            al_sym("h3"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{24}),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shr"), al_sym("t2"), int64_t{14}),
                  sexp(al_sym("shl"), al_sym("t3"), int64_t{18})
                ),
                int64_t{67108863}
              )
            )
          ),
          sexp(
            al_sym("h4"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{32}),
              sexp(al_sym("or"), sexp(al_sym("shr"), al_sym("t3"), int64_t{8}), al_sym("hibit"))
            )
          ),
          sexp(
            al_sym("r0"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{40})
          ),
          sexp(
            al_sym("r1"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{48})
          ),
          sexp(
            al_sym("r2"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{56})
          ),
          sexp(
            al_sym("r3"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{64})
          ),
          sexp(
            al_sym("r4"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{72})
          ),
          sexp(
            al_sym("s1"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{80})
          ),
          sexp(
            al_sym("s2"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{88})
          ),
          sexp(
            al_sym("s3"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{96})
          ),
          sexp(
            al_sym("s4"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{104})
          ),
          sexp(
            al_sym("d0"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("+"),
                sexp(al_sym("*"), al_sym("h0"), al_sym("r0")),
                sexp(al_sym("*"), al_sym("h1"), al_sym("s4"))
              ),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("*"), al_sym("h2"), al_sym("s3")),
                  sexp(al_sym("*"), al_sym("h3"), al_sym("s2"))
                ),
                sexp(al_sym("*"), al_sym("h4"), al_sym("s1"))
              )
            )
          ),
          sexp(
            al_sym("d1"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("+"),
                sexp(al_sym("*"), al_sym("h0"), al_sym("r1")),
                sexp(al_sym("*"), al_sym("h1"), al_sym("r0"))
              ),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("*"), al_sym("h2"), al_sym("s4")),
                  sexp(al_sym("*"), al_sym("h3"), al_sym("s3"))
                ),
                sexp(al_sym("*"), al_sym("h4"), al_sym("s2"))
              )
            )
          ),
          sexp(
            al_sym("d2"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("+"),
                sexp(al_sym("*"), al_sym("h0"), al_sym("r2")),
                sexp(al_sym("*"), al_sym("h1"), al_sym("r1"))
              ),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("*"), al_sym("h2"), al_sym("r0")),
                  sexp(al_sym("*"), al_sym("h3"), al_sym("s4"))
                ),
                sexp(al_sym("*"), al_sym("h4"), al_sym("s3"))
              )
            )
          ),
          sexp(
            al_sym("d3"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("+"),
                sexp(al_sym("*"), al_sym("h0"), al_sym("r3")),
                sexp(al_sym("*"), al_sym("h1"), al_sym("r2"))
              ),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("*"), al_sym("h2"), al_sym("r1")),
                  sexp(al_sym("*"), al_sym("h3"), al_sym("r0"))
                ),
                sexp(al_sym("*"), al_sym("h4"), al_sym("s4"))
              )
            )
          ),
          sexp(
            al_sym("d4"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("+"),
                sexp(al_sym("*"), al_sym("h0"), al_sym("r4")),
                sexp(al_sym("*"), al_sym("h1"), al_sym("r3"))
              ),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("*"), al_sym("h2"), al_sym("r2")),
                  sexp(al_sym("*"), al_sym("h3"), al_sym("r1"))
                ),
                sexp(al_sym("*"), al_sym("h4"), al_sym("r0"))
              )
            )
          ),
          sexp(al_sym("c"), al_sym("i64"), sexp(al_sym("shr"), al_sym("d0"), int64_t{26}))
        ),
        sexp(al_sym("set!"), al_sym("h0"), sexp(al_sym("and"), al_sym("d0"), int64_t{67108863})),
        sexp(al_sym("set!"), al_sym("d1"), sexp(al_sym("+"), al_sym("d1"), al_sym("c"))),
        sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("shr"), al_sym("d1"), int64_t{26})),
        sexp(al_sym("set!"), al_sym("h1"), sexp(al_sym("and"), al_sym("d1"), int64_t{67108863})),
        sexp(al_sym("set!"), al_sym("d2"), sexp(al_sym("+"), al_sym("d2"), al_sym("c"))),
        sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("shr"), al_sym("d2"), int64_t{26})),
        sexp(al_sym("set!"), al_sym("h2"), sexp(al_sym("and"), al_sym("d2"), int64_t{67108863})),
        sexp(al_sym("set!"), al_sym("d3"), sexp(al_sym("+"), al_sym("d3"), al_sym("c"))),
        sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("shr"), al_sym("d3"), int64_t{26})),
        sexp(al_sym("set!"), al_sym("h3"), sexp(al_sym("and"), al_sym("d3"), int64_t{67108863})),
        sexp(al_sym("set!"), al_sym("d4"), sexp(al_sym("+"), al_sym("d4"), al_sym("c"))),
        sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("shr"), al_sym("d4"), int64_t{26})),
        sexp(al_sym("set!"), al_sym("h4"), sexp(al_sym("and"), al_sym("d4"), int64_t{67108863})),
        sexp(
          al_sym("set!"),
          al_sym("h0"),
          sexp(al_sym("+"), al_sym("h0"), sexp(al_sym("*"), al_sym("c"), int64_t{5}))
        ),
        sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("shr"), al_sym("h0"), int64_t{26})),
        sexp(al_sym("set!"), al_sym("h0"), sexp(al_sym("and"), al_sym("h0"), int64_t{67108863})),
        sexp(al_sym("set!"), al_sym("h1"), sexp(al_sym("+"), al_sym("h1"), al_sym("c"))),
        sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{0}, al_sym("h0")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{8}, al_sym("h1")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{16}, al_sym("h2")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{24}, al_sym("h3")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{32}, al_sym("h4"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_poly1305_padded",
      sexp(
        sexp(al_sym("st"), al_sym("ptr")),
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("blen"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("pos"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("tmp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("blen")),
          sexp(
            al_sym("call-void"),
            "rt_w1d_poly1305_blk",
            al_sym("st"),
            sexp(al_sym("+"), al_sym("bp"), al_sym("pos")),
            int64_t{16777216}
          ),
          sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{16}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("pos"), al_sym("blen")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("blen"), al_sym("pos")))),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tmp"), int64_t{0}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tmp"), int64_t{8}, int64_t{0}),
            sexp(
              al_sym("memcpy"),
              al_sym("tmp"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bp"), al_sym("pos"))),
              al_sym("rem")
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_poly1305_blk",
              al_sym("st"),
              sexp(al_sym("ptr->i64"), al_sym("tmp")),
              int64_t{16777216}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_poly1305_aead",
      sexp(
        sexp(al_sym("otk"), al_sym("ptr")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("alen"), al_sym("i64")),
        sexp(al_sym("cp"), al_sym("i64")),
        sexp(al_sym("clen"), al_sym("i64")),
        sexp(al_sym("tagp"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{128})),
          sexp(al_sym("lb"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(
            al_sym("t0"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("otk"), int64_t{0})
              ),
              int64_t{268435455}
            )
          ),
          sexp(
            al_sym("t1"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("otk"), int64_t{4})
              ),
              int64_t{268435452}
            )
          ),
          sexp(
            al_sym("t2"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("otk"), int64_t{8})
              ),
              int64_t{268435452}
            )
          ),
          sexp(
            al_sym("t3"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("otk"), int64_t{12})
              ),
              int64_t{268435452}
            )
          ),
          sexp(al_sym("r0"), al_sym("i64"), sexp(al_sym("and"), al_sym("t0"), int64_t{67108863})),
          sexp(
            al_sym("r1"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("shr"), al_sym("t0"), int64_t{26}),
                sexp(al_sym("shl"), al_sym("t1"), int64_t{6})
              ),
              int64_t{67108863}
            )
          ),
          sexp(
            al_sym("r2"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("shr"), al_sym("t1"), int64_t{20}),
                sexp(al_sym("shl"), al_sym("t2"), int64_t{12})
              ),
              int64_t{67108863}
            )
          ),
          sexp(
            al_sym("r3"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("shr"), al_sym("t2"), int64_t{14}),
                sexp(al_sym("shl"), al_sym("t3"), int64_t{18})
              ),
              int64_t{67108863}
            )
          ),
          sexp(al_sym("r4"), al_sym("i64"), sexp(al_sym("shr"), al_sym("t3"), int64_t{8}))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{0}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{8}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{16}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{24}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{32}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{40}, al_sym("r0")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{48}, al_sym("r1")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{56}, al_sym("r2")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{64}, al_sym("r3")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{72}, al_sym("r4")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("st"),
          int64_t{80},
          sexp(al_sym("*"), al_sym("r1"), int64_t{5})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("st"),
          int64_t{88},
          sexp(al_sym("*"), al_sym("r2"), int64_t{5})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("st"),
          int64_t{96},
          sexp(al_sym("*"), al_sym("r3"), int64_t{5})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("st"),
          int64_t{104},
          sexp(al_sym("*"), al_sym("r4"), int64_t{5})
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_poly1305_padded",
          al_sym("st"),
          al_sym("ap"),
          al_sym("alen")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_poly1305_padded",
          al_sym("st"),
          al_sym("cp"),
          al_sym("clen")
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("lb"), int64_t{0}, al_sym("alen")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("lb"), int64_t{8}, al_sym("clen")),
        sexp(
          al_sym("call-void"),
          "rt_w1d_poly1305_blk",
          al_sym("st"),
          sexp(al_sym("ptr->i64"), al_sym("lb")),
          int64_t{16777216}
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("h0"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0})
            ),
            sexp(
              al_sym("h1"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{8})
            ),
            sexp(
              al_sym("h2"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{16})
            ),
            sexp(
              al_sym("h3"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{24})
            ),
            sexp(
              al_sym("h4"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{32})
            ),
            sexp(al_sym("c"), al_sym("i64"), sexp(al_sym("shr"), al_sym("h1"), int64_t{26}))
          ),
          sexp(al_sym("set!"), al_sym("h1"), sexp(al_sym("and"), al_sym("h1"), int64_t{67108863})),
          sexp(al_sym("set!"), al_sym("h2"), sexp(al_sym("+"), al_sym("h2"), al_sym("c"))),
          sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("shr"), al_sym("h2"), int64_t{26})),
          sexp(al_sym("set!"), al_sym("h2"), sexp(al_sym("and"), al_sym("h2"), int64_t{67108863})),
          sexp(al_sym("set!"), al_sym("h3"), sexp(al_sym("+"), al_sym("h3"), al_sym("c"))),
          sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("shr"), al_sym("h3"), int64_t{26})),
          sexp(al_sym("set!"), al_sym("h3"), sexp(al_sym("and"), al_sym("h3"), int64_t{67108863})),
          sexp(al_sym("set!"), al_sym("h4"), sexp(al_sym("+"), al_sym("h4"), al_sym("c"))),
          sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("shr"), al_sym("h4"), int64_t{26})),
          sexp(al_sym("set!"), al_sym("h4"), sexp(al_sym("and"), al_sym("h4"), int64_t{67108863})),
          sexp(
            al_sym("set!"),
            al_sym("h0"),
            sexp(al_sym("+"), al_sym("h0"), sexp(al_sym("*"), al_sym("c"), int64_t{5}))
          ),
          sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("shr"), al_sym("h0"), int64_t{26})),
          sexp(al_sym("set!"), al_sym("h0"), sexp(al_sym("and"), al_sym("h0"), int64_t{67108863})),
          sexp(al_sym("set!"), al_sym("h1"), sexp(al_sym("+"), al_sym("h1"), al_sym("c"))),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("g0"), al_sym("i64"), sexp(al_sym("+"), al_sym("h0"), int64_t{5})),
              sexp(al_sym("gc"), al_sym("i64"), sexp(al_sym("shr"), al_sym("g0"), int64_t{26})),
              sexp(al_sym("g1"), al_sym("i64"), sexp(al_sym("+"), al_sym("h1"), al_sym("gc"))),
              sexp(al_sym("gc1"), al_sym("i64"), sexp(al_sym("shr"), al_sym("g1"), int64_t{26})),
              sexp(al_sym("g2"), al_sym("i64"), sexp(al_sym("+"), al_sym("h2"), al_sym("gc1"))),
              sexp(al_sym("gc2"), al_sym("i64"), sexp(al_sym("shr"), al_sym("g2"), int64_t{26})),
              sexp(al_sym("g3"), al_sym("i64"), sexp(al_sym("+"), al_sym("h3"), al_sym("gc2"))),
              sexp(al_sym("gc3"), al_sym("i64"), sexp(al_sym("shr"), al_sym("g3"), int64_t{26})),
              sexp(
                al_sym("g4"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("+"), al_sym("h4"), al_sym("gc3")), int64_t{67108864})
              ),
              sexp(
                al_sym("mask"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("g4"), int64_t{63}), int64_t{1})
              ),
              sexp(al_sym("nmask"), al_sym("i64"), sexp(al_sym("xor"), al_sym("mask"), int64_t{-1}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("h0"),
              sexp(
                al_sym("or"),
                sexp(al_sym("and"), al_sym("h0"), al_sym("nmask")),
                sexp(
                  al_sym("and"),
                  al_sym("g0"),
                  sexp(al_sym("and"), al_sym("mask"), int64_t{67108863})
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("h1"),
              sexp(
                al_sym("or"),
                sexp(al_sym("and"), al_sym("h1"), al_sym("nmask")),
                sexp(
                  al_sym("and"),
                  al_sym("g1"),
                  sexp(al_sym("and"), al_sym("mask"), int64_t{67108863})
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("h2"),
              sexp(
                al_sym("or"),
                sexp(al_sym("and"), al_sym("h2"), al_sym("nmask")),
                sexp(
                  al_sym("and"),
                  al_sym("g2"),
                  sexp(al_sym("and"), al_sym("mask"), int64_t{67108863})
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("h3"),
              sexp(
                al_sym("or"),
                sexp(al_sym("and"), al_sym("h3"), al_sym("nmask")),
                sexp(
                  al_sym("and"),
                  al_sym("g3"),
                  sexp(al_sym("and"), al_sym("mask"), int64_t{67108863})
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("h4"),
              sexp(
                al_sym("or"),
                sexp(al_sym("and"), al_sym("h4"), al_sym("nmask")),
                sexp(al_sym("and"), al_sym("g4"), al_sym("mask"))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("f0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("or"), al_sym("h0"), sexp(al_sym("shl"), al_sym("h1"), int64_t{26})),
                      int64_t{4294967295LL}
                    ),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i32"), al_sym("otk"), int64_t{16})
                    )
                  )
                ),
                sexp(
                  al_sym("f1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("shr"), al_sym("h1"), int64_t{6}),
                          sexp(al_sym("shl"), al_sym("h2"), int64_t{20})
                        ),
                        int64_t{4294967295LL}
                      ),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i32"), al_sym("otk"), int64_t{20})
                      )
                    ),
                    sexp(al_sym("shr"), al_sym("f0"), int64_t{32})
                  )
                ),
                sexp(
                  al_sym("f2"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("shr"), al_sym("h2"), int64_t{12}),
                          sexp(al_sym("shl"), al_sym("h3"), int64_t{14})
                        ),
                        int64_t{4294967295LL}
                      ),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i32"), al_sym("otk"), int64_t{24})
                      )
                    ),
                    sexp(al_sym("shr"), al_sym("f1"), int64_t{32})
                  )
                ),
                sexp(
                  al_sym("f3"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("shr"), al_sym("h3"), int64_t{18}),
                          sexp(al_sym("shl"), al_sym("h4"), int64_t{8})
                        ),
                        int64_t{4294967295LL}
                      ),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i32"), al_sym("otk"), int64_t{28})
                      )
                    ),
                    sexp(al_sym("shr"), al_sym("f2"), int64_t{32})
                  )
                ),
                sexp(al_sym("tp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tagp")))
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("tp"),
                int64_t{0},
                sexp(al_sym("trunc"), al_sym("i32"), al_sym("f0"))
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("tp"),
                int64_t{4},
                sexp(al_sym("trunc"), al_sym("i32"), al_sym("f1"))
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("tp"),
                int64_t{8},
                sexp(al_sym("trunc"), al_sym("i32"), al_sym("f2"))
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("tp"),
                int64_t{12},
                sexp(al_sym("trunc"), al_sym("i32"), al_sym("f3"))
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("st"), int64_t{128}),
          sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("lb"), int64_t{16})
        )
      )
    )
  );
}

/// Lazy HW capability fetch, CT tag compare, GCM dispatch, and AES-128 ECB builtin entrypoint.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_aead_aes_dispatch() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_aead_hw_flags",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_aead_hw_flags"))
            )
          ),
          sexp(
            al_sym("f"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("f"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("f"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("v"), al_sym("i64"), sexp(al_sym("call"), "rt_aead_hw_probe", int64_t{0}))),
          sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{0}, al_sym("v")),
          sexp(al_sym("ret"), al_sym("v"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_aead_tag_eq",
      sexp(sexp(al_sym("a"), al_sym("i64")), sexp(al_sym("b"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("pa"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("a"))),
          sexp(al_sym("pb"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("b"))),
          sexp(
            al_sym("d"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("pa"), int64_t{0}),
                sexp(al_sym("load"), al_sym("i64"), al_sym("pb"), int64_t{0})
              ),
              sexp(
                al_sym("xor"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("pa"), int64_t{8}),
                sexp(al_sym("load"), al_sym("i64"), al_sym("pb"), int64_t{8})
              )
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("if"), sexp(al_sym("=="), al_sym("d"), int64_t{0}), int64_t{1}, int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_aes_gcm_dispatch",
      sexp(sexp(al_sym("ctx"), al_sym("ptr")), sexp(al_sym("nr"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("ctx"),
        int64_t{72},
        sexp(al_sym("call"), "rt_w1d_aead_hw_flags")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ctx"), int64_t{72}),
            int64_t{2}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("nr"), int64_t{14}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("call"), "rt_aead_aes256_gcm_hw", sexp(al_sym("ptr->i64"), al_sym("ctx")))
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("call"), "rt_aead_aes128_gcm_hw", sexp(al_sym("ptr->i64"), al_sym("ctx")))
          )
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(al_sym("call"), "rt_w1d_aes_gcm_sw", al_sym("ctx"), al_sym("nr"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_aes128_ecb_block",
      sexp(sexp(al_sym("key"), al_sym("val")), sexp(al_sym("blk"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wk"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("key"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("blk")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wk"), int64_t{7}), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{2})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wk"), int64_t{2})),
              int64_t{8}
            ),
            int64_t{16}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_bad_key")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{2})),
              int64_t{8}
            ),
            int64_t{16}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_bad_blk")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", int64_t{16})),
            sexp(
              al_sym("kp"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("key")), int64_t{2}),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("bp"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("blk")), int64_t{2}),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("op"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                int64_t{16}
              )
            ),
            sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1d_aead_hw_flags"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{2}), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("ctx"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{40}))),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{0}, al_sym("kp")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{8}, al_sym("bp")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{16}, al_sym("op")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{24}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{32}, int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("rc"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_aead_aes128_ecb_hw", sexp(al_sym("ptr->i64"), al_sym("ctx")))
                  )
                ),
                sexp(al_sym("set!"), al_sym("rc"), al_sym("rc"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("rk"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{176}))),
              sexp(al_sym("call-void"), "rt_w1d_aes128_expand_sw", al_sym("kp"), al_sym("rk")),
              sexp(
                al_sym("call-void"),
                "rt_w1d_aes_enc_sw",
                al_sym("rk"),
                int64_t{10},
                al_sym("bp"),
                al_sym("op")
              ),
              sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("rk"), int64_t{176})
            )
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    )
  );
}

/// AES-128/256-GCM seal/open shared helpers and strict-12-byte plus SP 800-38D §7.1 arbitrary-IV entrypoints.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_aead_aes_builtins() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_aes_gcm_seal_k",
      sexp(
        sexp(al_sym("key"), al_sym("val")),
        sexp(al_sym("nonce"), al_sym("val")),
        sexp(al_sym("aad"), al_sym("val")),
        sexp(al_sym("pt"), al_sym("val")),
        sexp(al_sym("klen"), al_sym("i64")),
        sexp(al_sym("anyiv"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wk"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("key"))),
          sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("nonce"))),
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("aad"))),
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pt")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wk"), int64_t{7}), int64_t{2}),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wn"), int64_t{7}), int64_t{2}),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{2}),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wp"), int64_t{7}), int64_t{2})
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wk"), int64_t{2})),
              int64_t{8}
            ),
            al_sym("klen")
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_bad_key")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("nlen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wn"), int64_t{2})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("anyiv"), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("nlen"), int64_t{12}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_bad_nonce")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("nlen"), int64_t{1}),
                sexp(al_sym(">"), al_sym("nlen"), int64_t{268435456})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_bad_nonce")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("alen"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{2})),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("plen"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wp"), int64_t{2})),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("plen"), int64_t{68719476704LL}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_too_long")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(
                  al_sym("+"),
                  int64_t{1},
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("+"), al_sym("nlen"), sexp(al_sym("+"), al_sym("alen"), al_sym("plen"))),
                    int64_t{4}
                  )
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("out"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_str_alloc", sexp(al_sym("+"), al_sym("plen"), int64_t{16}))
                ),
                sexp(
                  al_sym("op"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                    int64_t{16}
                  )
                ),
                sexp(al_sym("ctx"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{112}))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ctx"),
                int64_t{0},
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("key")), int64_t{2}),
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ctx"),
                int64_t{8},
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("nonce")), int64_t{2}),
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ctx"),
                int64_t{16},
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("aad")), int64_t{2}),
                  int64_t{16}
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{24}, al_sym("alen")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ctx"),
                int64_t{32},
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pt")), int64_t{2}),
                  int64_t{16}
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{40}, al_sym("plen")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{48}, al_sym("op")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ctx"),
                int64_t{56},
                sexp(al_sym("+"), al_sym("op"), al_sym("plen"))
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{64}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{80}, al_sym("nlen")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{88}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{96}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{104}, int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_aes_gcm_dispatch",
                    al_sym("ctx"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("klen"), int64_t{32}),
                      int64_t{14},
                      int64_t{10}
                    )
                  ),
                  int64_t{1}
                ),
                sexp(al_sym("ret"), al_sym("out")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_aes_gcm_open_k",
      sexp(
        sexp(al_sym("key"), al_sym("val")),
        sexp(al_sym("nonce"), al_sym("val")),
        sexp(al_sym("aad"), al_sym("val")),
        sexp(al_sym("ct"), al_sym("val")),
        sexp(al_sym("klen"), al_sym("i64")),
        sexp(al_sym("anyiv"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wk"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("key"))),
          sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("nonce"))),
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("aad"))),
          sexp(al_sym("wc"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ct")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wk"), int64_t{7}), int64_t{2}),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wn"), int64_t{7}), int64_t{2}),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{2}),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wc"), int64_t{7}), int64_t{2})
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wk"), int64_t{2})),
              int64_t{8}
            ),
            al_sym("klen")
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_bad_key")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("nlen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wn"), int64_t{2})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("anyiv"), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("nlen"), int64_t{12}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_bad_nonce")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("nlen"), int64_t{1}),
                sexp(al_sym(">"), al_sym("nlen"), int64_t{268435456})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_bad_nonce")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("alen"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{2})),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("clen0"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wc"), int64_t{2})),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("clen0"), int64_t{16}),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("clen0"), int64_t{68719476720LL}),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("clen"), al_sym("i64"), sexp(al_sym("-"), al_sym("clen0"), int64_t{16}))),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_sb_charge",
                  sexp(
                    al_sym("+"),
                    int64_t{1},
                    sexp(
                      al_sym("shr"),
                      sexp(al_sym("+"), al_sym("nlen"), sexp(al_sym("+"), al_sym("alen"), al_sym("clen"))),
                      int64_t{4}
                    )
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("clen"))),
                  sexp(
                    al_sym("cp"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ct")), int64_t{2}),
                      int64_t{16}
                    )
                  ),
                  sexp(al_sym("ctx"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{112}))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("ctx"),
                  int64_t{0},
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("key")), int64_t{2}),
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("ctx"),
                  int64_t{8},
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("nonce")), int64_t{2}),
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("ctx"),
                  int64_t{16},
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("aad")), int64_t{2}),
                    int64_t{16}
                  )
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{24}, al_sym("alen")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{32}, al_sym("cp")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{40}, al_sym("clen")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("ctx"),
                  int64_t{48},
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("ctx"),
                  int64_t{56},
                  sexp(al_sym("+"), al_sym("cp"), al_sym("clen"))
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{64}, int64_t{1}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{80}, al_sym("nlen")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{88}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{96}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{104}, int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("call"),
                      "rt_w1d_aes_gcm_dispatch",
                      al_sym("ctx"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("klen"), int64_t{32}),
                        int64_t{14},
                        int64_t{10}
                      )
                    ),
                    int64_t{1}
                  ),
                  sexp(al_sym("ret"), al_sym("out")),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_aes128_gcm_seal",
      sexp(
        sexp(al_sym("key"), al_sym("val")),
        sexp(al_sym("nonce"), al_sym("val")),
        sexp(al_sym("aad"), al_sym("val")),
        sexp(al_sym("pt"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_aes_gcm_seal_k",
        al_sym("key"),
        al_sym("nonce"),
        al_sym("aad"),
        al_sym("pt"),
        int64_t{16},
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_aes128_gcm_open",
      sexp(
        sexp(al_sym("key"), al_sym("val")),
        sexp(al_sym("nonce"), al_sym("val")),
        sexp(al_sym("aad"), al_sym("val")),
        sexp(al_sym("ct"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_aes_gcm_open_k",
        al_sym("key"),
        al_sym("nonce"),
        al_sym("aad"),
        al_sym("ct"),
        int64_t{16},
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_aes256_gcm_seal",
      sexp(
        sexp(al_sym("key"), al_sym("val")),
        sexp(al_sym("nonce"), al_sym("val")),
        sexp(al_sym("aad"), al_sym("val")),
        sexp(al_sym("pt"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_aes_gcm_seal_k",
        al_sym("key"),
        al_sym("nonce"),
        al_sym("aad"),
        al_sym("pt"),
        int64_t{32},
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_aes256_gcm_open",
      sexp(
        sexp(al_sym("key"), al_sym("val")),
        sexp(al_sym("nonce"), al_sym("val")),
        sexp(al_sym("aad"), al_sym("val")),
        sexp(al_sym("ct"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_aes_gcm_open_k",
        al_sym("key"),
        al_sym("nonce"),
        al_sym("aad"),
        al_sym("ct"),
        int64_t{32},
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_aes128_gcm_seal_iv",
      sexp(
        sexp(al_sym("key"), al_sym("val")),
        sexp(al_sym("nonce"), al_sym("val")),
        sexp(al_sym("aad"), al_sym("val")),
        sexp(al_sym("pt"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_aes_gcm_seal_k",
        al_sym("key"),
        al_sym("nonce"),
        al_sym("aad"),
        al_sym("pt"),
        int64_t{16},
        int64_t{1}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_aes128_gcm_open_iv",
      sexp(
        sexp(al_sym("key"), al_sym("val")),
        sexp(al_sym("nonce"), al_sym("val")),
        sexp(al_sym("aad"), al_sym("val")),
        sexp(al_sym("ct"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_aes_gcm_open_k",
        al_sym("key"),
        al_sym("nonce"),
        al_sym("aad"),
        al_sym("ct"),
        int64_t{16},
        int64_t{1}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_aes256_gcm_seal_iv",
      sexp(
        sexp(al_sym("key"), al_sym("val")),
        sexp(al_sym("nonce"), al_sym("val")),
        sexp(al_sym("aad"), al_sym("val")),
        sexp(al_sym("pt"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_aes_gcm_seal_k",
        al_sym("key"),
        al_sym("nonce"),
        al_sym("aad"),
        al_sym("pt"),
        int64_t{32},
        int64_t{1}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_aes256_gcm_open_iv",
      sexp(
        sexp(al_sym("key"), al_sym("val")),
        sexp(al_sym("nonce"), al_sym("val")),
        sexp(al_sym("aad"), al_sym("val")),
        sexp(al_sym("ct"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_aes_gcm_open_k",
        al_sym("key"),
        al_sym("nonce"),
        al_sym("aad"),
        al_sym("ct"),
        int64_t{32},
        int64_t{1}
      )
    )
  );
}

/// ChaCha20-Poly1305 hardware-leaf adapter and seal/open builtin entrypoints.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_aead_cc_builtins() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_cc_aead_hw",
      sexp(
        sexp(al_sym("ctx"), al_sym("ptr")),
        sexp(al_sym("inp"), al_sym("i64")),
        sexp(al_sym("ilen"), al_sym("i64")),
        sexp(al_sym("outp"), al_sym("i64")),
        sexp(al_sym("isdec"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{32}, al_sym("inp")),
      sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{40}, al_sym("ilen")),
      sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{48}, al_sym("outp")),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("ctx"),
        int64_t{56},
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("isdec"), int64_t{0}),
          sexp(al_sym("+"), al_sym("outp"), al_sym("ilen")),
          sexp(al_sym("+"), al_sym("inp"), al_sym("ilen"))
        )
      ),
      sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{64}, al_sym("isdec")),
      sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{72}, int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1d_aead_hw_flags")),
          sexp(al_sym("rc"), al_sym("i64"), int64_t{-1})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{80}, al_sym("fl")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{16}), int64_t{0}),
            sexp(al_sym(">"), al_sym("ilen"), int64_t{512})
          ),
          sexp(
            al_sym("set!"),
            al_sym("rc"),
            sexp(al_sym("call"), "rt_aead_chacha20_avx512", sexp(al_sym("ptr->i64"), al_sym("ctx")))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
          sexp(
            al_sym("set!"),
            al_sym("rc"),
            sexp(al_sym("call"), "rt_aead_chacha20_avx2", sexp(al_sym("ptr->i64"), al_sym("ctx")))
          )
        ),
        sexp(al_sym("ret"), al_sym("rc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_cc_ctx_init",
      sexp(
        sexp(al_sym("ctx"), al_sym("ptr")),
        sexp(al_sym("kp"), al_sym("i64")),
        sexp(al_sym("np"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("alen"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{0}, al_sym("kp")),
      sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{8}, al_sym("np")),
      sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{16}, al_sym("ap")),
      sexp(al_sym("store"), al_sym("i64"), al_sym("ctx"), int64_t{24}, al_sym("alen"))
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_chacha20_poly1305_seal",
      sexp(
        sexp(al_sym("key"), al_sym("val")),
        sexp(al_sym("nonce"), al_sym("val")),
        sexp(al_sym("aad"), al_sym("val")),
        sexp(al_sym("pt"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wk"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("key"))),
          sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("nonce"))),
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("aad"))),
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pt")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wk"), int64_t{7}), int64_t{2}),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wn"), int64_t{7}), int64_t{2}),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{2}),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wp"), int64_t{7}), int64_t{2})
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wk"), int64_t{2})),
              int64_t{8}
            ),
            int64_t{32}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_bad_key")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wn"), int64_t{2})),
              int64_t{8}
            ),
            int64_t{12}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_bad_nonce")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("alen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{2})),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("plen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wp"), int64_t{2})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("plen"), int64_t{274877906880LL}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_too_long")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(
                al_sym("+"),
                int64_t{1},
                sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("alen"), al_sym("plen")), int64_t{5})
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_str_alloc", sexp(al_sym("+"), al_sym("plen"), int64_t{16}))
              ),
              sexp(
                al_sym("kp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("key")), int64_t{2}),
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("np"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("nonce")), int64_t{2}),
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("ap"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("aad")), int64_t{2}),
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("pp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pt")), int64_t{2}),
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("op"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                  int64_t{16}
                )
              ),
              sexp(al_sym("otk"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{64}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1d_aead_hw_flags"), int64_t{68}),
                int64_t{0}
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("ctx"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{88}))),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_cc_ctx_init",
                  al_sym("ctx"),
                  al_sym("kp"),
                  al_sym("np"),
                  al_sym("ap"),
                  al_sym("alen")
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("call"),
                      "rt_w1d_cc_aead_hw",
                      al_sym("ctx"),
                      al_sym("pp"),
                      al_sym("plen"),
                      al_sym("op"),
                      int64_t{0}
                    ),
                    int64_t{1}
                  ),
                  sexp(al_sym("ret"), al_sym("out")),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_chacha20_block_sw",
              al_sym("kp"),
              al_sym("np"),
              int64_t{0},
              al_sym("otk")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("plen"), int64_t{0}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_chacha20_xor_sw",
                al_sym("kp"),
                al_sym("np"),
                int64_t{1},
                al_sym("pp"),
                al_sym("plen"),
                al_sym("op")
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_poly1305_aead",
              al_sym("otk"),
              al_sym("ap"),
              al_sym("alen"),
              al_sym("op"),
              al_sym("plen"),
              sexp(al_sym("+"), al_sym("op"), al_sym("plen"))
            ),
            sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("otk"), int64_t{64}),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_chacha20_poly1305_open",
      sexp(
        sexp(al_sym("key"), al_sym("val")),
        sexp(al_sym("nonce"), al_sym("val")),
        sexp(al_sym("aad"), al_sym("val")),
        sexp(al_sym("ct"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wk"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("key"))),
          sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("nonce"))),
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("aad"))),
          sexp(al_sym("wc"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ct")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wk"), int64_t{7}), int64_t{2}),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wn"), int64_t{7}), int64_t{2}),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{2}),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wc"), int64_t{7}), int64_t{2})
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wk"), int64_t{2})),
              int64_t{8}
            ),
            int64_t{32}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_bad_key")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wn"), int64_t{2})),
              int64_t{8}
            ),
            int64_t{12}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_aead_bad_nonce")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("alen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{2})),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("clen0"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wc"), int64_t{2})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("clen0"), int64_t{16}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("clen0"), int64_t{274877906896LL}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("clen"), al_sym("i64"), sexp(al_sym("-"), al_sym("clen0"), int64_t{16}))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(
                  al_sym("+"),
                  int64_t{1},
                  sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("alen"), al_sym("clen")), int64_t{5})
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("clen"))),
                sexp(
                  al_sym("kp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("key")), int64_t{2}),
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("np"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("nonce")), int64_t{2}),
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("ap"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("aad")), int64_t{2}),
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("cp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ct")), int64_t{2}),
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("op"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                    int64_t{16}
                  )
                ),
                sexp(al_sym("otk"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{64})),
                sexp(al_sym("tag"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1d_aead_hw_flags"), int64_t{68}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("ctx"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{88}))),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_cc_ctx_init",
                    al_sym("ctx"),
                    al_sym("kp"),
                    al_sym("np"),
                    al_sym("ap"),
                    al_sym("alen")
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_cc_aead_hw",
                        al_sym("ctx"),
                        al_sym("cp"),
                        al_sym("clen"),
                        al_sym("op"),
                        int64_t{1}
                      ),
                      int64_t{1}
                    ),
                    sexp(al_sym("ret"), al_sym("out")),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1d_chacha20_block_sw",
                al_sym("kp"),
                al_sym("np"),
                int64_t{0},
                al_sym("otk")
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1d_poly1305_aead",
                al_sym("otk"),
                al_sym("ap"),
                al_sym("alen"),
                al_sym("cp"),
                al_sym("clen"),
                sexp(al_sym("ptr->i64"), al_sym("tag"))
              ),
              sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("otk"), int64_t{64}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_aead_tag_eq",
                    sexp(al_sym("ptr->i64"), al_sym("tag")),
                    sexp(al_sym("+"), al_sym("cp"), al_sym("clen"))
                  ),
                  int64_t{1}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("tag"), int64_t{16}),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("tag"), int64_t{16}),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("clen"), int64_t{0}),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_chacha20_xor_sw",
                  al_sym("kp"),
                  al_sym("np"),
                  int64_t{1},
                  al_sym("cp"),
                  al_sym("clen"),
                  al_sym("op")
                )
              ),
              sexp(al_sym("ret"), al_sym("out"))
            )
          )
        )
      )
    )
  );
}

/// FIPS 202 iota round constants RC[0..23] as (low32 high32) halves, so Stage-0 never builds a 64-bit literal.
[[nodiscard]] AlVal xa_air_rt_w1d_kk_rc_halves() {
  return sexp(
    sexp(int64_t{1}, int64_t{0}),
    sexp(int64_t{32898}, int64_t{0}),
    sexp(int64_t{32906}, int64_t{2147483648LL}),
    sexp(int64_t{2147516416LL}, int64_t{2147483648LL}),
    sexp(int64_t{32907}, int64_t{0}),
    sexp(int64_t{2147483649LL}, int64_t{0}),
    sexp(int64_t{2147516545LL}, int64_t{2147483648LL}),
    sexp(int64_t{32777}, int64_t{2147483648LL}),
    sexp(int64_t{138}, int64_t{0}),
    sexp(int64_t{136}, int64_t{0}),
    sexp(int64_t{2147516425LL}, int64_t{0}),
    sexp(int64_t{2147483658LL}, int64_t{0}),
    sexp(int64_t{2147516555LL}, int64_t{0}),
    sexp(int64_t{139}, int64_t{2147483648LL}),
    sexp(int64_t{32905}, int64_t{2147483648LL}),
    sexp(int64_t{32771}, int64_t{2147483648LL}),
    sexp(int64_t{32770}, int64_t{2147483648LL}),
    sexp(int64_t{128}, int64_t{2147483648LL}),
    sexp(int64_t{32778}, int64_t{0}),
    sexp(int64_t{2147483658LL}, int64_t{2147483648LL}),
    sexp(int64_t{2147516545LL}, int64_t{2147483648LL}),
    sexp(int64_t{32896}, int64_t{2147483648LL}),
    sexp(int64_t{2147483649LL}, int64_t{0}),
    sexp(int64_t{2147516424LL}, int64_t{2147483648LL})
  );
}

/// Append the 4 little-endian bytes of the 32-bit word w to the reversed byte list acc.
[[nodiscard]] AlVal xa_air_rt_w1d_kk_u32_rev(auto w, auto acc) {
  return al_cons((al_shr(w, int64_t{24}) & int64_t{255}), al_cons((al_shr(w, int64_t{16}) & int64_t{255}), al_cons((al_shr(w, int64_t{8}) & int64_t{255}), al_cons((w & int64_t{255}), acc))));
}

/// Flatten (low high) round-constant halves into the little-endian byte list of the `rt_d_keccak_rc` table.
[[nodiscard]] AlVal xa_air_rt_w1d_kk_rc_bytes(auto hs, auto acc) {
  if (al_is_null(hs)) {
    return al_reverse(acc);
  } else {
    return xa_air_rt_w1d_kk_rc_bytes(
      al_tail(hs),
      xa_air_rt_w1d_kk_u32_rev(
        al_nth(int64_t{1}, al_head(hs)),
        xa_air_rt_w1d_kk_u32_rev(al_head(al_head(hs)), acc)
      )
    );
  }
}

/// Keccak rho rotation offsets for lane i = x + 5y.
[[nodiscard]] AlVal xa_air_rt_w1d_kk_rho() {
  return sexp(
    int64_t{0},
    int64_t{1},
    int64_t{62},
    int64_t{28},
    int64_t{27},
    int64_t{36},
    int64_t{44},
    int64_t{6},
    int64_t{55},
    int64_t{20},
    int64_t{3},
    int64_t{10},
    int64_t{43},
    int64_t{25},
    int64_t{39},
    int64_t{41},
    int64_t{45},
    int64_t{15},
    int64_t{21},
    int64_t{8},
    int64_t{18},
    int64_t{2},
    int64_t{61},
    int64_t{56},
    int64_t{14}
  );
}

/// Local variable symbol `<p><i>` of the generated permutation.
[[nodiscard]] AlVal xa_air_rt_w1d_kk_v(auto p, auto i) {
  return al_sym(al_cat(p, al_str(i)));
}

/// 64-bit left rotation of variable v by n (0..63) in the shl/shr/or idiom the backends fuse into one rotate.
[[nodiscard]] AlVal xa_air_rt_w1d_kk_rotl(auto v, auto n) {
  if (n == int64_t{0}) {
    return v;
  } else {
    return al_list(
      al_sym("or"),
      al_list(al_sym("shl"), v, n),
      al_list(al_sym("shr"), v, (int64_t{64} - n))
    );
  }
}

/// Lane loads `(kaI i64 (load i64 st 8I))` for I in i..24, appended to the reversed list acc.
[[nodiscard]] AlVal xa_air_rt_w1d_kk_loads(auto i, auto acc) {
  if (i >= int64_t{25}) {
    return al_reverse(acc);
  } else {
    return xa_air_rt_w1d_kk_loads(
      (i + int64_t{1}),
      al_cons(al_list(
        xa_air_rt_w1d_kk_v("ka", i),
        al_sym("i64"),
        al_list(al_sym("load"), al_sym("i64"), al_sym("st"), (int64_t{8} * i))
      ), acc)
    );
  }
}

/// Lane stores `(store i64 st 8I kaI)` for I in i..24.
[[nodiscard]] AlVal xa_air_rt_w1d_kk_stores(auto i, auto acc) {
  if (i >= int64_t{25}) {
    return al_reverse(acc);
  } else {
    return xa_air_rt_w1d_kk_stores(
      (i + int64_t{1}),
      al_cons(al_list(
        al_sym("store"),
        al_sym("i64"),
        al_sym("st"),
        (int64_t{8} * i),
        xa_air_rt_w1d_kk_v("ka", i)
      ), acc)
    );
  }
}

/// Theta bindings: column parities kcX, then kdX = kc(X-1) ^ rotl(kc(X+1), 1), for X in x..4.
[[nodiscard]] AlVal xa_air_rt_w1d_kk_theta(auto x, auto cs, auto ds) {
  if (x >= int64_t{5}) {
    return xa_append_fast(al_reverse(cs), al_reverse(ds));
  } else {
    const auto col = al_list(
      al_sym("xor"),
      xa_air_rt_w1d_kk_v("ka", x),
      xa_air_rt_w1d_kk_v("ka", (x + int64_t{5})),
      xa_air_rt_w1d_kk_v("ka", (x + int64_t{10})),
      xa_air_rt_w1d_kk_v("ka", (x + int64_t{15})),
      xa_air_rt_w1d_kk_v("ka", (x + int64_t{20}))
    );
    const auto dx = al_list(
      al_sym("xor"),
      xa_air_rt_w1d_kk_v("kc", al_mod((x + int64_t{4}), int64_t{5})),
      xa_air_rt_w1d_kk_rotl(
        xa_air_rt_w1d_kk_v("kc", al_mod((x + int64_t{1}), int64_t{5})),
        int64_t{1}
      )
    );
    return xa_air_rt_w1d_kk_theta(
      (x + int64_t{1}),
      al_cons(al_list(xa_air_rt_w1d_kk_v("kc", x), al_sym("i64"), col), cs),
      al_cons(al_list(xa_air_rt_w1d_kk_v("kd", x), al_sym("i64"), dx), ds)
    );
  }
}

/// Theta-apply plus rho and pi bindings: keI = kaI ^ kdX, then kbJ = rotl(keI, rho[I]) at J = y + 5((2x + 3y) mod 5).
[[nodiscard]] AlVal xa_air_rt_w1d_kk_rhopi(auto i, auto rho, auto acc) {
  if (i >= int64_t{25}) {
    return al_reverse(acc);
  } else {
    const auto x = al_mod(i, int64_t{5});
    const auto y = al_fx_div((i - x), int64_t{5});
    const auto dst = (y + (int64_t{5} * al_mod(((int64_t{2} * x) + (int64_t{3} * y)), int64_t{5})));
    const auto e = xa_air_rt_w1d_kk_v("ke", i);
    const auto be = al_list(
      xa_air_rt_w1d_kk_v("kb", dst),
      al_sym("i64"),
      xa_air_rt_w1d_kk_rotl(e, al_head(rho))
    );
    return xa_air_rt_w1d_kk_rhopi(
      (i + int64_t{1}),
      al_tail(rho),
      al_cons(be, al_cons(al_list(
        e,
        al_sym("i64"),
        al_list(al_sym("xor"), xa_air_rt_w1d_kk_v("ka", i), xa_air_rt_w1d_kk_v("kd", x))
      ), acc))
    );
  }
}

/// Chi updates `(set! kaI (xor kbI (and (xor kb(I+1) -1) kb(I+2))))` within each row of 5 lanes.
[[nodiscard]] AlVal xa_air_rt_w1d_kk_chi(auto i, auto acc) {
  if (i >= int64_t{25}) {
    return al_reverse(acc);
  } else {
    const auto x = al_mod(i, int64_t{5});
    const auto row = (i - x);
    const auto b1 = xa_air_rt_w1d_kk_v("kb", (row + al_mod((x + int64_t{1}), int64_t{5})));
    const auto b2 = xa_air_rt_w1d_kk_v("kb", (row + al_mod((x + int64_t{2}), int64_t{5})));
    return xa_air_rt_w1d_kk_chi(
      (i + int64_t{1}),
      al_cons(al_list(
        al_sym("set!"),
        xa_air_rt_w1d_kk_v("ka", i),
        al_list(
          al_sym("xor"),
          xa_air_rt_w1d_kk_v("kb", i),
          al_list(al_sym("and"), al_list(al_sym("xor"), b1, int64_t{-1}), b2)
        )
      ), acc)
    );
  }
}

/// Constant-time portable `rt_w1d_keccak_f1600_sw(stp)`: 24 Keccak-f[1600] rounds in place over the 25
/// little-endian lanes at address stp, one generated round per loop iteration with iota read from `rt_d_keccak_rc`.
[[nodiscard]] AlVal xa_air_rt_w1d_keccak_f1600_routine() {
  return al_list(
    al_sym("routine"),
    "rt_w1d_keccak_f1600_sw",
    sexp(sexp(al_sym("stp"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("let"),
      sexp(sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("stp")))),
      al_list(
        al_sym("let"),
        xa_append_fast(
          xa_air_rt_w1d_kk_loads(int64_t{0}, nullptr),
          sexp(
            sexp(
              al_sym("rcp"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_keccak_rc"))
              )
            ),
            sexp(al_sym("r"), al_sym("i64"), int64_t{0})
          )
        ),
        al_list(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("r"), int64_t{24}),
          al_cons(al_sym("let*"), al_cons(xa_append_fast(
            xa_air_rt_w1d_kk_theta(int64_t{0}, nullptr, nullptr),
            xa_air_rt_w1d_kk_rhopi(int64_t{0}, xa_air_rt_w1d_kk_rho(), nullptr)
          ), xa_append_fast(
            xa_air_rt_w1d_kk_chi(int64_t{0}, nullptr),
            sexp(
              sexp(
                al_sym("set!"),
                al_sym("ka0"),
                sexp(
                  al_sym("xor"),
                  al_sym("ka0"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("rcp"), int64_t{0})
                )
              ),
              sexp(al_sym("set!"), al_sym("rcp"), sexp(al_sym("ptr+"), al_sym("rcp"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("+"), al_sym("r"), int64_t{1}))
            )
          )))
        ),
        al_cons(al_sym("progn"), xa_air_rt_w1d_kk_stores(int64_t{0}, nullptr))
      )
    )
  );
}

/// Keccak sponge helpers: permutation dispatch, absorb with FIPS 202 pad10*1 plus domain byte, and squeeze.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_keccak_sponge_sw() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_keccak_p",
      sexp(sexp(al_sym("stp"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("call"), "rt_w1d_keccak_p_hw", al_sym("stp")),
          int64_t{0}
        ),
        sexp(al_sym("call-void"), "rt_w1d_keccak_f1600_sw", al_sym("stp"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_keccak_absorb",
      sexp(
        sexp(al_sym("stp"), al_sym("i64")),
        sexp(al_sym("mp"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("rate"), al_sym("i64")),
        sexp(al_sym("ds"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("stp"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("pos"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{200}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("st"), al_sym("i"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
        ),
        sexp(
          al_sym("set!"),
          al_sym("pos"),
          sexp(
            al_sym("call"),
            "rt_w1d_keccak_absorb_hw",
            al_sym("stp"),
            al_sym("mp"),
            al_sym("n"),
            al_sym("rate")
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), al_sym("rate")), al_sym("n")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("j"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("j"), al_sym("rate")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("st"),
                al_sym("j"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("st"), al_sym("j")),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("mp"), sexp(al_sym("+"), al_sym("pos"), al_sym("j")))
                    ),
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{8}))
            )
          ),
          sexp(al_sym("call-void"), "rt_w1d_keccak_p", al_sym("stp")),
          sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), al_sym("rate")))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("n"), al_sym("pos"))),
            sexp(al_sym("k"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("rem")),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("st"),
              al_sym("k"),
              sexp(
                al_sym("trunc"),
                al_sym("i8"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("st"), al_sym("k"))
                  ),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), al_sym("mp"), sexp(al_sym("+"), al_sym("pos"), al_sym("k")))
                      ),
                      int64_t{0}
                    )
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            al_sym("st"),
            al_sym("rem"),
            sexp(
              al_sym("trunc"),
              al_sym("i8"),
              sexp(
                al_sym("xor"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("st"), al_sym("rem"))
                ),
                al_sym("ds")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("rem"), sexp(al_sym("-"), al_sym("rate"), int64_t{1})),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ds"), int64_t{128}), int64_t{0})
            ),
            sexp(al_sym("call-void"), "rt_w1d_keccak_p", al_sym("stp"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            al_sym("st"),
            sexp(al_sym("-"), al_sym("rate"), int64_t{1}),
            sexp(
              al_sym("trunc"),
              al_sym("i8"),
              sexp(
                al_sym("xor"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    al_sym("st"),
                    sexp(al_sym("-"), al_sym("rate"), int64_t{1})
                  )
                ),
                int64_t{128}
              )
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_w1d_keccak_p", al_sym("stp"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_keccak_squeeze",
      sexp(
        sexp(al_sym("stp"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64")),
        sexp(al_sym("outlen"), al_sym("i64")),
        sexp(al_sym("rate"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("pos"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("pos"), al_sym("outlen")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("k"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), sexp(al_sym("-"), al_sym("outlen"), al_sym("pos")), al_sym("rate")),
                  al_sym("rate"),
                  sexp(al_sym("-"), al_sym("outlen"), al_sym("pos"))
                )
              )
            ),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("op"), al_sym("pos"))),
              sexp(al_sym("i64->ptr"), al_sym("stp")),
              al_sym("k")
            ),
            sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), al_sym("k"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("pos"), al_sym("outlen")),
              sexp(al_sym("call-void"), "rt_w1d_keccak_p", al_sym("stp"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_keccak_params_ok",
      sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("d"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("r"), int64_t{8}), int64_t{184}),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("r"), int64_t{7}), int64_t{0})
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("d"), int64_t{1}), int64_t{254}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(al_sym("ret"), int64_t{1})
    )
  );
}

/// Keccak builtin entrypoints: `bytes-keccak-f1600`, `bytes-keccak-absorb` and `bytes-keccak-sponge`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_keccak_builtins() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_bytes_keccak_f1600",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
              int64_t{8}
            ),
            int64_t{200}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_keccak_bad")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{4})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", int64_t{200})),
            sexp(
              al_sym("op"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                int64_t{16}
              )
            )
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), al_sym("op")),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2}),
                int64_t{16}
              )
            ),
            int64_t{200}
          ),
          sexp(al_sym("call-void"), "rt_w1d_keccak_p", al_sym("op")),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_keccak_absorb",
      sexp(
        sexp(al_sym("msg"), al_sym("val")),
        sexp(al_sym("rate"), al_sym("val")),
        sexp(al_sym("ds"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wm"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("msg"))),
          sexp(al_sym("wr"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("rate"))),
          sexp(al_sym("wd"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ds")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wm"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("or"),
              sexp(al_sym("and"), al_sym("wr"), int64_t{7}),
              sexp(al_sym("and"), al_sym("wd"), int64_t{7})
            ),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("r"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wr"), int64_t{3})),
            sexp(al_sym("d"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wd"), int64_t{3})),
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wm"), int64_t{2})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_w1d_keccak_params_ok", al_sym("r"), al_sym("d")),
              int64_t{0}
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_keccak_bad")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(
                al_sym("*"),
                int64_t{4},
                sexp(al_sym("+"), sexp(al_sym("udiv"), al_sym("n"), al_sym("r")), int64_t{2})
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", int64_t{200})),
              sexp(
                al_sym("op"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                  int64_t{16}
                )
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_keccak_absorb",
              al_sym("op"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("msg")), int64_t{2}),
                int64_t{16}
              ),
              al_sym("n"),
              al_sym("r"),
              al_sym("d")
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_keccak_sponge",
      sexp(
        sexp(al_sym("msg"), al_sym("val")),
        sexp(al_sym("rate"), al_sym("val")),
        sexp(al_sym("ds"), al_sym("val")),
        sexp(al_sym("outlen"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wm"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("msg"))),
          sexp(al_sym("wr"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("rate"))),
          sexp(al_sym("wd"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ds"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("outlen")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wm"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("or"),
              sexp(al_sym("and"), al_sym("wr"), int64_t{7}),
              sexp(
                al_sym("or"),
                sexp(al_sym("and"), al_sym("wd"), int64_t{7}),
                sexp(al_sym("and"), al_sym("wo"), int64_t{7})
              )
            ),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("r"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wr"), int64_t{3})),
            sexp(al_sym("d"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wd"), int64_t{3})),
            sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wo"), int64_t{3})),
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wm"), int64_t{2})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("=="),
                sexp(al_sym("call"), "rt_w1d_keccak_params_ok", al_sym("r"), al_sym("d")),
                int64_t{0}
              ),
              sexp(al_sym("u>"), al_sym("o"), int64_t{4294967296LL})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_keccak_bad")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(
                al_sym("*"),
                int64_t{4},
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), sexp(al_sym("udiv"), al_sym("n"), al_sym("r")), int64_t{2}),
                  sexp(al_sym("udiv"), al_sym("o"), al_sym("r"))
                )
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("o"))),
              sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{200}))
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_keccak_absorb",
              sexp(al_sym("ptr->i64"), al_sym("st")),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("msg")), int64_t{2}),
                int64_t{16}
              ),
              al_sym("n"),
              al_sym("r"),
              al_sym("d")
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_keccak_squeeze",
              sexp(al_sym("ptr->i64"), al_sym("st")),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                int64_t{16}
              ),
              al_sym("o"),
              al_sym("r")
            ),
            sexp(
              al_sym("memset"),
              al_sym("st"),
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
              int64_t{200}
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    )
  );
}

/// 4-way Keccak core over four interleaved 200-byte states (lane i of state j at byte 32 i + 8 j): the lazily probed
/// AVX2 leaf `rt_keccak4x_hw` (x86-64, unless ALIEN_NO_HW_PQC=1), else four portable scalar permutations.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_keccak4_sw() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_pqc_hw_flags",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_pqc_hw_flags"))
            )
          ),
          sexp(
            al_sym("f"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("f"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("f"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("v"), al_sym("i64"), sexp(al_sym("call"), "rt_pqc_hw_probe", int64_t{0}))),
          sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{0}, al_sym("v")),
          sexp(al_sym("ret"), al_sym("v"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_keccak_p4",
      sexp(sexp(al_sym("stp"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("tmp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{200})),
          sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("stp"))),
          sexp(al_sym("done"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("j"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1d_pqc_hw_flags"), int64_t{2}),
            int64_t{0}
          ),
          sexp(
            al_sym("set!"),
            al_sym("done"),
            sexp(
              al_sym("call"),
              "rt_keccak4x_hw",
              al_sym("stp"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_keccak_rc"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("done"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("j"), int64_t{4}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), int64_t{25}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("tmp"),
                    sexp(al_sym("shl"), al_sym("i"), int64_t{3}),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      al_sym("st"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("shl"), al_sym("i"), int64_t{5}),
                        sexp(al_sym("shl"), al_sym("j"), int64_t{3})
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_keccak_f1600_sw",
                  sexp(al_sym("ptr->i64"), al_sym("tmp"))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), int64_t{25}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("st"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("shl"), al_sym("k"), int64_t{5}),
                      sexp(al_sym("shl"), al_sym("j"), int64_t{3})
                    ),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      al_sym("tmp"),
                      sexp(al_sym("shl"), al_sym("k"), int64_t{3})
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
            ),
            sexp(
              al_sym("memset"),
              al_sym("tmp"),
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
              int64_t{200}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_keccak_absorb4",
      sexp(
        sexp(al_sym("stp"), al_sym("i64")),
        sexp(al_sym("mp"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("rate"), al_sym("i64")),
        sexp(al_sym("ds"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("stp"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("pos"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("rem"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("j"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{800}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("st"), al_sym("i"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), al_sym("rate")), al_sym("n")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("jb"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("jb"), int64_t{4}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("w"), al_sym("i64"), int64_t{0}),
                  sexp(
                    al_sym("src"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      al_sym("mp"),
                      sexp(al_sym("+"), sexp(al_sym("*"), al_sym("jb"), al_sym("n")), al_sym("pos"))
                    )
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("w"), al_sym("rate")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("o"),
                        al_sym("i64"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("shl"), al_sym("w"), int64_t{2}),
                          sexp(al_sym("shl"), al_sym("jb"), int64_t{3})
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("st"),
                      al_sym("o"),
                      sexp(
                        al_sym("xor"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("st"), al_sym("o")),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("src"), al_sym("w"))),
                          int64_t{0}
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("w"), sexp(al_sym("+"), al_sym("w"), int64_t{8}))
                )
              ),
              sexp(al_sym("set!"), al_sym("jb"), sexp(al_sym("+"), al_sym("jb"), int64_t{1}))
            )
          ),
          sexp(al_sym("call-void"), "rt_w1d_keccak_p4", al_sym("stp")),
          sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), al_sym("rate")))
        ),
        sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("n"), al_sym("pos"))),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("j"), int64_t{4}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(
                al_sym("src"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("mp"),
                  sexp(al_sym("+"), sexp(al_sym("*"), al_sym("j"), al_sym("n")), al_sym("pos"))
                )
              ),
              sexp(
                al_sym("o1"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("rem"), int64_t{3}), int64_t{5}),
                    sexp(al_sym("shl"), al_sym("j"), int64_t{3})
                  ),
                  sexp(al_sym("and"), al_sym("rem"), int64_t{7})
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("rem")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("o"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("k"), int64_t{3}), int64_t{5}),
                        sexp(al_sym("shl"), al_sym("j"), int64_t{3})
                      ),
                      sexp(al_sym("and"), al_sym("k"), int64_t{7})
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("st"),
                  al_sym("o"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i8"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("st"), al_sym("o"))
                      ),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("src"), al_sym("k"))),
                          int64_t{0}
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("st"),
              al_sym("o1"),
              sexp(
                al_sym("trunc"),
                al_sym("i8"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("st"), al_sym("o1"))
                  ),
                  al_sym("ds")
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("rem"), sexp(al_sym("-"), al_sym("rate"), int64_t{1})),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ds"), int64_t{128}), int64_t{0})
          ),
          sexp(al_sym("call-void"), "rt_w1d_keccak_p4", al_sym("stp"))
        ),
        sexp(al_sym("set!"), al_sym("j"), int64_t{0}),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("j"), int64_t{4}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("o2"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("shl"),
                      sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("rate"), int64_t{1}), int64_t{3}),
                      int64_t{5}
                    ),
                    sexp(al_sym("shl"), al_sym("j"), int64_t{3})
                  ),
                  int64_t{7}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("st"),
              al_sym("o2"),
              sexp(
                al_sym("trunc"),
                al_sym("i8"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("st"), al_sym("o2"))
                  ),
                  int64_t{128}
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
        ),
        sexp(al_sym("call-void"), "rt_w1d_keccak_p4", al_sym("stp"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_keccak_squeeze4",
      sexp(
        sexp(al_sym("stp"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64")),
        sexp(al_sym("outlen"), al_sym("i64")),
        sexp(al_sym("rate"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("stp"))),
          sexp(al_sym("pos"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("pos"), al_sym("outlen")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("k"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), sexp(al_sym("-"), al_sym("outlen"), al_sym("pos")), al_sym("rate")),
                  al_sym("rate"),
                  sexp(al_sym("-"), al_sym("outlen"), al_sym("pos"))
                )
              ),
              sexp(al_sym("j"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("j"), int64_t{4}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("dp"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      al_sym("op"),
                      sexp(al_sym("+"), sexp(al_sym("*"), al_sym("j"), al_sym("outlen")), al_sym("pos"))
                    )
                  ),
                  sexp(al_sym("b"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("b"), int64_t{8}), al_sym("k")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dp"), al_sym("b"))),
                    int64_t{0},
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      al_sym("st"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("shl"), al_sym("b"), int64_t{2}),
                        sexp(al_sym("shl"), al_sym("j"), int64_t{3})
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), int64_t{8}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("b"), al_sym("k")),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dp"), al_sym("b"))),
                    int64_t{0},
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      al_sym("st"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("b"), int64_t{3}), int64_t{5}),
                          sexp(al_sym("shl"), al_sym("j"), int64_t{3})
                        ),
                        sexp(al_sym("and"), al_sym("b"), int64_t{7})
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), int64_t{1}))
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
            ),
            sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), al_sym("k"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("pos"), al_sym("outlen")),
              sexp(al_sym("call-void"), "rt_w1d_keccak_p4", al_sym("stp"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_keccak_il4",
      sexp(
        sexp(al_sym("il"), al_sym("i64")),
        sexp(al_sym("src"), al_sym("i64")),
        sexp(al_sym("dir"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ip"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("il"))),
          sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("src"))),
          sexp(al_sym("j"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("j"), int64_t{4}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("l"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("l"), int64_t{25}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("dir"), int64_t{0}),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("ip"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("shl"), al_sym("l"), int64_t{5}),
                    sexp(al_sym("shl"), al_sym("j"), int64_t{3})
                  ),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    al_sym("sp"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("*"), al_sym("j"), int64_t{200}),
                      sexp(al_sym("shl"), al_sym("l"), int64_t{3})
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("sp"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("*"), al_sym("j"), int64_t{200}),
                    sexp(al_sym("shl"), al_sym("l"), int64_t{3})
                  ),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    al_sym("ip"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("shl"), al_sym("l"), int64_t{5}),
                      sexp(al_sym("shl"), al_sym("j"), int64_t{3})
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("l"), sexp(al_sym("+"), al_sym("l"), int64_t{1}))
            )
          ),
          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
        )
      )
    )
  );
}

/// 4-way Keccak builtin entrypoints: `bytes-keccak-f1600-4x` and `bytes-keccak-xof4x`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_keccak4_builtins() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_bytes_keccak_f1600_4x",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
              int64_t{8}
            ),
            int64_t{800}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_keccak_bad")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{16})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", int64_t{800})),
            sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{800}))
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_keccak_il4",
            sexp(al_sym("ptr->i64"), al_sym("st")),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2}),
              int64_t{16}
            ),
            int64_t{0}
          ),
          sexp(al_sym("call-void"), "rt_w1d_keccak_p4", sexp(al_sym("ptr->i64"), al_sym("st"))),
          sexp(
            al_sym("call-void"),
            "rt_w1d_keccak_il4",
            sexp(al_sym("ptr->i64"), al_sym("st")),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
              int64_t{16}
            ),
            int64_t{1}
          ),
          sexp(
            al_sym("memset"),
            al_sym("st"),
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
            int64_t{800}
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_keccak_xof4x",
      sexp(
        sexp(al_sym("msg"), al_sym("val")),
        sexp(al_sym("rate"), al_sym("val")),
        sexp(al_sym("ds"), al_sym("val")),
        sexp(al_sym("outlen"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wm"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("msg"))),
          sexp(al_sym("wr"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("rate"))),
          sexp(al_sym("wd"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ds"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("outlen")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wm"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("or"),
              sexp(al_sym("and"), al_sym("wr"), int64_t{7}),
              sexp(
                al_sym("or"),
                sexp(al_sym("and"), al_sym("wd"), int64_t{7}),
                sexp(al_sym("and"), al_sym("wo"), int64_t{7})
              )
            ),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("r"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wr"), int64_t{3})),
            sexp(al_sym("d"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wd"), int64_t{3})),
            sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wo"), int64_t{3})),
            sexp(
              al_sym("n4"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wm"), int64_t{2})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("=="),
                sexp(al_sym("call"), "rt_w1d_keccak_params_ok", al_sym("r"), al_sym("d")),
                int64_t{0}
              ),
              sexp(
                al_sym("or"),
                sexp(al_sym("u>"), al_sym("o"), int64_t{1073741824}),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("n4"), int64_t{3}), int64_t{0})
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_keccak_bad")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(
                al_sym("*"),
                int64_t{16},
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("udiv"), sexp(al_sym("shr"), al_sym("n4"), int64_t{2}), al_sym("r")),
                    int64_t{2}
                  ),
                  sexp(al_sym("udiv"), al_sym("o"), al_sym("r"))
                )
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_str_alloc",
                  sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("o"), int64_t{2}), int64_t{800})
                )
              ),
              sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{800})),
              sexp(
                al_sym("op"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                  int64_t{16}
                )
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_keccak_absorb4",
              sexp(al_sym("ptr->i64"), al_sym("st")),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("msg")), int64_t{2}),
                int64_t{16}
              ),
              sexp(al_sym("shr"), al_sym("n4"), int64_t{2}),
              al_sym("r"),
              al_sym("d")
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_keccak_squeeze4",
              sexp(al_sym("ptr->i64"), al_sym("st")),
              al_sym("op"),
              al_sym("o"),
              al_sym("r")
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_keccak_il4",
              sexp(al_sym("ptr->i64"), al_sym("st")),
              sexp(al_sym("+"), al_sym("op"), sexp(al_sym("shl"), al_sym("o"), int64_t{2})),
              int64_t{1}
            ),
            sexp(
              al_sym("memset"),
              al_sym("st"),
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
              int64_t{800}
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    )
  );
}

/// Complete Keccak routine list merged into `xa-air-rt-w1d-aead-routines`.
[[nodiscard]] AlVal xa_air_rt_w1d_keccak_routines() {
  return al_cons(xa_air_rt_w1d_keccak_f1600_routine(), xa_append_fast(
    xa_air_rt_w1d_keccak_sponge_sw(),
    xa_append_fast(
      xa_air_rt_w1d_keccak_builtins(),
      xa_append_fast(xa_air_rt_w1d_keccak4_sw(), xa_air_rt_w1d_keccak4_builtins())
    )
  ));
}

/// FIPS 204 centered Montgomery twiddles 1753^BitRev8(i) * 2^32 mod q (index 0 unused), as in crypto_mldsa_ntt.
[[nodiscard]] AlVal xa_air_rt_w1d_pq_mldsa_zetas() {
  return sexp(
    int64_t{-4186625},
    int64_t{25847},
    int64_t{-2608894},
    int64_t{-518909},
    int64_t{237124},
    int64_t{-777960},
    int64_t{-876248},
    int64_t{466468},
    int64_t{1826347},
    int64_t{2353451},
    int64_t{-359251},
    int64_t{-2091905},
    int64_t{3119733},
    int64_t{-2884855},
    int64_t{3111497},
    int64_t{2680103},
    int64_t{2725464},
    int64_t{1024112},
    int64_t{-1079900},
    int64_t{3585928},
    int64_t{-549488},
    int64_t{-1119584},
    int64_t{2619752},
    int64_t{-2108549},
    int64_t{-2118186},
    int64_t{-3859737},
    int64_t{-1399561},
    int64_t{-3277672},
    int64_t{1757237},
    int64_t{-19422},
    int64_t{4010497},
    int64_t{280005},
    int64_t{2706023},
    int64_t{95776},
    int64_t{3077325},
    int64_t{3530437},
    int64_t{-1661693},
    int64_t{-3592148},
    int64_t{-2537516},
    int64_t{3915439},
    int64_t{-3861115},
    int64_t{-3043716},
    int64_t{3574422},
    int64_t{-2867647},
    int64_t{3539968},
    int64_t{-300467},
    int64_t{2348700},
    int64_t{-539299},
    int64_t{-1699267},
    int64_t{-1643818},
    int64_t{3505694},
    int64_t{-3821735},
    int64_t{3507263},
    int64_t{-2140649},
    int64_t{-1600420},
    int64_t{3699596},
    int64_t{811944},
    int64_t{531354},
    int64_t{954230},
    int64_t{3881043},
    int64_t{3900724},
    int64_t{-2556880},
    int64_t{2071892},
    int64_t{-2797779},
    int64_t{-3930395},
    int64_t{-1528703},
    int64_t{-3677745},
    int64_t{-3041255},
    int64_t{-1452451},
    int64_t{3475950},
    int64_t{2176455},
    int64_t{-1585221},
    int64_t{-1257611},
    int64_t{1939314},
    int64_t{-4083598},
    int64_t{-1000202},
    int64_t{-3190144},
    int64_t{-3157330},
    int64_t{-3632928},
    int64_t{126922},
    int64_t{3412210},
    int64_t{-983419},
    int64_t{2147896},
    int64_t{2715295},
    int64_t{-2967645},
    int64_t{-3693493},
    int64_t{-411027},
    int64_t{-2477047},
    int64_t{-671102},
    int64_t{-1228525},
    int64_t{-22981},
    int64_t{-1308169},
    int64_t{-381987},
    int64_t{1349076},
    int64_t{1852771},
    int64_t{-1430430},
    int64_t{-3343383},
    int64_t{264944},
    int64_t{508951},
    int64_t{3097992},
    int64_t{44288},
    int64_t{-1100098},
    int64_t{904516},
    int64_t{3958618},
    int64_t{-3724342},
    int64_t{-8578},
    int64_t{1653064},
    int64_t{-3249728},
    int64_t{2389356},
    int64_t{-210977},
    int64_t{759969},
    int64_t{-1316856},
    int64_t{189548},
    int64_t{-3553272},
    int64_t{3159746},
    int64_t{-1851402},
    int64_t{-2409325},
    int64_t{-177440},
    int64_t{1315589},
    int64_t{1341330},
    int64_t{1285669},
    int64_t{-1584928},
    int64_t{-812732},
    int64_t{-1439742},
    int64_t{-3019102},
    int64_t{-3881060},
    int64_t{-3628969},
    int64_t{3839961},
    int64_t{2091667},
    int64_t{3407706},
    int64_t{2316500},
    int64_t{3817976},
    int64_t{-3342478},
    int64_t{2244091},
    int64_t{-2446433},
    int64_t{-3562462},
    int64_t{266997},
    int64_t{2434439},
    int64_t{-1235728},
    int64_t{3513181},
    int64_t{-3520352},
    int64_t{-3759364},
    int64_t{-1197226},
    int64_t{-3193378},
    int64_t{900702},
    int64_t{1859098},
    int64_t{909542},
    int64_t{819034},
    int64_t{495491},
    int64_t{-1613174},
    int64_t{-43260},
    int64_t{-522500},
    int64_t{-655327},
    int64_t{-3122442},
    int64_t{2031748},
    int64_t{3207046},
    int64_t{-3556995},
    int64_t{-525098},
    int64_t{-768622},
    int64_t{-3595838},
    int64_t{342297},
    int64_t{286988},
    int64_t{-2437823},
    int64_t{4108315},
    int64_t{3437287},
    int64_t{-3342277},
    int64_t{1735879},
    int64_t{203044},
    int64_t{2842341},
    int64_t{2691481},
    int64_t{-2590150},
    int64_t{1265009},
    int64_t{4055324},
    int64_t{1247620},
    int64_t{2486353},
    int64_t{1595974},
    int64_t{-3767016},
    int64_t{1250494},
    int64_t{2635921},
    int64_t{-3548272},
    int64_t{-2994039},
    int64_t{1869119},
    int64_t{1903435},
    int64_t{-1050970},
    int64_t{-1333058},
    int64_t{1237275},
    int64_t{-3318210},
    int64_t{-1430225},
    int64_t{-451100},
    int64_t{1312455},
    int64_t{3306115},
    int64_t{-1962642},
    int64_t{-1279661},
    int64_t{1917081},
    int64_t{-2546312},
    int64_t{-1374803},
    int64_t{1500165},
    int64_t{777191},
    int64_t{2235880},
    int64_t{3406031},
    int64_t{-542412},
    int64_t{-2831860},
    int64_t{-1671176},
    int64_t{-1846953},
    int64_t{-2584293},
    int64_t{-3724270},
    int64_t{594136},
    int64_t{-3776993},
    int64_t{-2013608},
    int64_t{2432395},
    int64_t{2454455},
    int64_t{-164721},
    int64_t{1957272},
    int64_t{3369112},
    int64_t{185531},
    int64_t{-1207385},
    int64_t{-3183426},
    int64_t{162844},
    int64_t{1616392},
    int64_t{3014001},
    int64_t{810149},
    int64_t{1652634},
    int64_t{-3694233},
    int64_t{-1799107},
    int64_t{-3038916},
    int64_t{3523897},
    int64_t{3866901},
    int64_t{269760},
    int64_t{2213111},
    int64_t{-975884},
    int64_t{1717735},
    int64_t{472078},
    int64_t{-426683},
    int64_t{1723600},
    int64_t{-1803090},
    int64_t{1910376},
    int64_t{-1667432},
    int64_t{-1104333},
    int64_t{-260646},
    int64_t{-3833893},
    int64_t{-2939036},
    int64_t{-2235985},
    int64_t{-420899},
    int64_t{-2286327},
    int64_t{183443},
    int64_t{-976891},
    int64_t{1612842},
    int64_t{-3545687},
    int64_t{-554416},
    int64_t{3919660},
    int64_t{-48306},
    int64_t{-1362209},
    int64_t{3937738},
    int64_t{1400424},
    int64_t{-846154},
    int64_t{1976782}
  );
}

/// FIPS 203 centered Montgomery twiddles 17^BitRev7(i) * 2^16 mod q, as in crypto_mlkem_ntt.
[[nodiscard]] AlVal xa_air_rt_w1d_pq_mlkem_zetas() {
  return sexp(
    int64_t{-1044},
    int64_t{-758},
    int64_t{-359},
    int64_t{-1517},
    int64_t{1493},
    int64_t{1422},
    int64_t{287},
    int64_t{202},
    int64_t{-171},
    int64_t{622},
    int64_t{1577},
    int64_t{182},
    int64_t{962},
    int64_t{-1202},
    int64_t{-1474},
    int64_t{1468},
    int64_t{573},
    int64_t{-1325},
    int64_t{264},
    int64_t{383},
    int64_t{-829},
    int64_t{1458},
    int64_t{-1602},
    int64_t{-130},
    int64_t{-681},
    int64_t{1017},
    int64_t{732},
    int64_t{608},
    int64_t{-1542},
    int64_t{411},
    int64_t{-205},
    int64_t{-1571},
    int64_t{1223},
    int64_t{652},
    int64_t{-552},
    int64_t{1015},
    int64_t{-1293},
    int64_t{1491},
    int64_t{-282},
    int64_t{-1544},
    int64_t{516},
    int64_t{-8},
    int64_t{-320},
    int64_t{-666},
    int64_t{-1618},
    int64_t{-1162},
    int64_t{126},
    int64_t{1469},
    int64_t{-853},
    int64_t{-90},
    int64_t{-271},
    int64_t{830},
    int64_t{107},
    int64_t{-1421},
    int64_t{-247},
    int64_t{-951},
    int64_t{-398},
    int64_t{961},
    int64_t{-1508},
    int64_t{-725},
    int64_t{448},
    int64_t{-1065},
    int64_t{677},
    int64_t{-1275},
    int64_t{-1103},
    int64_t{430},
    int64_t{555},
    int64_t{843},
    int64_t{-1251},
    int64_t{871},
    int64_t{1550},
    int64_t{105},
    int64_t{422},
    int64_t{587},
    int64_t{177},
    int64_t{-235},
    int64_t{-291},
    int64_t{-460},
    int64_t{1574},
    int64_t{1653},
    int64_t{-246},
    int64_t{778},
    int64_t{1159},
    int64_t{-147},
    int64_t{-777},
    int64_t{1483},
    int64_t{-602},
    int64_t{1119},
    int64_t{-1590},
    int64_t{644},
    int64_t{-872},
    int64_t{349},
    int64_t{418},
    int64_t{329},
    int64_t{-156},
    int64_t{-75},
    int64_t{817},
    int64_t{1097},
    int64_t{603},
    int64_t{610},
    int64_t{1322},
    int64_t{-1285},
    int64_t{-1465},
    int64_t{384},
    int64_t{-1215},
    int64_t{-136},
    int64_t{1218},
    int64_t{-1335},
    int64_t{-874},
    int64_t{220},
    int64_t{-1187},
    int64_t{-1659},
    int64_t{-1185},
    int64_t{-1530},
    int64_t{-1278},
    int64_t{794},
    int64_t{-1510},
    int64_t{-854},
    int64_t{-870},
    int64_t{478},
    int64_t{-108},
    int64_t{-308},
    int64_t{996},
    int64_t{991},
    int64_t{958},
    int64_t{-1460},
    int64_t{1522},
    int64_t{1628}
  );
}

/// Little-endian i32 bytes of the signed integers xs, appended to the reversed byte list acc.
[[nodiscard]] AlVal xa_air_rt_w1d_pq_i32_bytes(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_air_rt_w1d_pq_i32_bytes(
      al_tail(xs),
      xa_air_rt_w1d_kk_u32_rev(
        al_if((al_head(xs) < int64_t{0}), [&]() { return (al_head(xs) + int64_t{4294967296LL}); }, [&]() { return al_head(xs); }),
        acc
      )
    );
  }
}

/// The four twiddles (z0, z1, z2, z3) of one AVX2 small-step vector, appended reversed to acc.
[[nodiscard]] AlVal xa_air_rt_w1d_pq_aux4(auto z0, auto z1, auto z2, auto z3, auto acc) {
  return al_cons(z3, al_cons(z2, al_cons(z1, al_cons(z0, acc))));
}

/// Signed twiddle s * zs[k] of the table zs.
[[nodiscard]] AlVal xa_air_rt_w1d_pq_zs(auto zs, auto k, auto s) {
  return (s * al_nth(k, zs));
}

/// One 32-vector AVX2 small-step twiddle table (reversed onto acc): kind 0 = step 2 forward ([k k k+1 k+1] with
/// k = 64 + 2m), 1 = step 1 forward ([k k+2 k+1 k+3], k = 128 + 4m), 2 = step 1 inverse ([k k-2 k-1 k-3], k = 255 - 4m),
/// 3 = step 2 inverse ([k k k-1 k-1], k = 127 - 2m); s is the sign applied to every twiddle.
[[nodiscard]] AlVal xa_air_rt_w1d_pq_aux_tbl(auto zs, auto kind, auto s, auto m, auto acc) {
  if (m >= int64_t{32}) {
    return acc;
  } else {
    return xa_air_rt_w1d_pq_aux_tbl(
      zs,
      kind,
      s,
      (m + int64_t{1}),
      [&]() -> AlVal {
        if (kind == int64_t{0}) {
          const auto k = (int64_t{64} + (int64_t{2} * m));
          return xa_air_rt_w1d_pq_aux4(
            xa_air_rt_w1d_pq_zs(zs, k, s),
            xa_air_rt_w1d_pq_zs(zs, k, s),
            xa_air_rt_w1d_pq_zs(zs, (k + int64_t{1}), s),
            xa_air_rt_w1d_pq_zs(zs, (k + int64_t{1}), s),
            acc
          );
        } else if (kind == int64_t{1}) {
          const auto k = (int64_t{128} + (int64_t{4} * m));
          return xa_air_rt_w1d_pq_aux4(
            xa_air_rt_w1d_pq_zs(zs, k, s),
            xa_air_rt_w1d_pq_zs(zs, (k + int64_t{2}), s),
            xa_air_rt_w1d_pq_zs(zs, (k + int64_t{1}), s),
            xa_air_rt_w1d_pq_zs(zs, (k + int64_t{3}), s),
            acc
          );
        } else if (kind == int64_t{2}) {
          const auto k = (int64_t{255} - (int64_t{4} * m));
          return xa_air_rt_w1d_pq_aux4(
            xa_air_rt_w1d_pq_zs(zs, k, s),
            xa_air_rt_w1d_pq_zs(zs, (k - int64_t{2}), s),
            xa_air_rt_w1d_pq_zs(zs, (k - int64_t{1}), s),
            xa_air_rt_w1d_pq_zs(zs, (k - int64_t{3}), s),
            acc
          );
        } else {
          const auto k = (int64_t{127} - (int64_t{2} * m));
          return xa_air_rt_w1d_pq_aux4(
            xa_air_rt_w1d_pq_zs(zs, k, s),
            xa_air_rt_w1d_pq_zs(zs, k, s),
            xa_air_rt_w1d_pq_zs(zs, (k - int64_t{1}), s),
            xa_air_rt_w1d_pq_zs(zs, (k - int64_t{1}), s),
            acc
          );
        }
      }()
    );
  }
}

/// The six 512-byte AVX2 small-step twiddle tables of `rt_ntt_avx2`, as i32 values in order: ML-DSA forward step 2
/// and step 1, ML-DSA inverse step 1 and step 2 (negated twiddles), ML-KEM forward step 2 and inverse step 2.
[[nodiscard]] AlVal xa_air_rt_w1d_pq_aux_vals() {
  const auto d = xa_air_rt_w1d_pq_mldsa_zetas();
  const auto k = xa_air_rt_w1d_pq_mlkem_zetas();
  [[maybe_unused]] const auto _x_th_1 = nullptr;
  [[maybe_unused]] const auto _x_th_2 = xa_air_rt_w1d_pq_aux_tbl(d, int64_t{0}, int64_t{1}, int64_t{0}, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_air_rt_w1d_pq_aux_tbl(d, int64_t{1}, int64_t{1}, int64_t{0}, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_air_rt_w1d_pq_aux_tbl(d, int64_t{2}, int64_t{-1}, int64_t{0}, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_air_rt_w1d_pq_aux_tbl(d, int64_t{3}, int64_t{-1}, int64_t{0}, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_air_rt_w1d_pq_aux_tbl(k, int64_t{0}, int64_t{1}, int64_t{0}, _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_air_rt_w1d_pq_aux_tbl(k, int64_t{3}, int64_t{1}, int64_t{0}, _x_th_6);
  return al_reverse(_x_th_7);
}

/// The AVX2 ML-KEM BaseCaseMultiply twiddles (reversed onto acc): for each 4-coefficient vector v (pairs 2v, 2v + 1)
/// the lanes [z 0 -z 0] with z = zetas[64 + v].
[[nodiscard]] AlVal xa_air_rt_w1d_pq_mul_zetas(auto zs, auto v, auto acc) {
  if (v >= int64_t{64}) {
    return acc;
  } else {
    return xa_air_rt_w1d_pq_mul_zetas(
      zs,
      (v + int64_t{1}),
      xa_air_rt_w1d_pq_aux4(
        al_nth((int64_t{64} + v), zs),
        int64_t{0},
        (int64_t{0} - al_nth((int64_t{64} + v), zs)),
        int64_t{0},
        acc
      )
    );
  }
}

/// NTT data: both twiddle tables and the AVX2 small-step tables as little-endian i32 slots, and the error string.
[[nodiscard]] AlVal xa_air_rt_w1d_pq_data() {
  return al_list(
    al_list(
      al_sym("data"),
      "rt_d_mldsa_zeta",
      "raw",
      xa_air_rt_w1d_pq_i32_bytes(xa_air_rt_w1d_pq_mldsa_zetas(), nullptr)
    ),
    al_list(
      al_sym("data"),
      "rt_d_mlkem_zeta",
      "raw",
      xa_air_rt_w1d_pq_i32_bytes(xa_air_rt_w1d_pq_mlkem_zetas(), nullptr)
    ),
    al_list(
      al_sym("data"),
      "rt_d_pq_ntt_aux",
      "raw",
      xa_air_rt_w1d_pq_i32_bytes(xa_air_rt_w1d_pq_aux_vals(), nullptr)
    ),
    al_list(
      al_sym("data"),
      "rt_d_pq_mul_zeta",
      "raw",
      xa_air_rt_w1d_pq_i32_bytes(
        al_reverse(xa_air_rt_w1d_pq_mul_zetas(xa_air_rt_w1d_pq_mlkem_zetas(), int64_t{0}, nullptr)),
        nullptr
      )
    ),
    sexp(
      al_sym("data"),
      "rt_d_pq_ntt_bad",
      "string",
      "i64-vec-ntt: invalid mode, offset or polynomial count\n"
    ),
    sexp(
      al_sym("data"),
      "rt_d_pq_mul_bad",
      "string",
      "i64-vec-pqmul: invalid spec or polynomial index\n"
    )
  );
}

/// Portable constant-time transforms over one 256-coefficient polynomial of raw i64 lanes at vp. Every loop bound,
/// index and twiddle depends only on public layer counters; the arithmetic is the exact sequence of the matching
/// crypto_mldsa_ntt / crypto_mlkem_ntt functions, so the results are bit-identical.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pq_ntt_sw() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_mldsa_ntt",
      sexp(sexp(al_sym("vp"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("vp"))),
          sexp(
            al_sym("zt"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_mldsa_zeta"))
            )
          ),
          sexp(al_sym("k"), al_sym("i64"), int64_t{1}),
          sexp(al_sym("step"), al_sym("i64"), int64_t{128})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("step"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("start"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("start"), int64_t{256}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("z"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i32"),
                        al_sym("zt"),
                        sexp(al_sym("shl"), al_sym("k"), int64_t{2})
                      )
                    )
                  ),
                  sexp(al_sym("j"), al_sym("i64"), al_sym("start"))
                ),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1})),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("j"), sexp(al_sym("+"), al_sym("start"), al_sym("step"))),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("a"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          al_sym("p"),
                          sexp(al_sym("shl"), al_sym("j"), int64_t{3})
                        )
                      ),
                      sexp(
                        al_sym("x"),
                        al_sym("i64"),
                        sexp(
                          al_sym("*"),
                          al_sym("z"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            al_sym("p"),
                            sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("j"), al_sym("step")), int64_t{3})
                          )
                        )
                      ),
                      sexp(
                        al_sym("t0"),
                        al_sym("i64"),
                        sexp(
                          al_sym("sext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("trunc"),
                            al_sym("i32"),
                            sexp(
                              al_sym("*"),
                              sexp(al_sym("sext"), al_sym("i64"), sexp(al_sym("trunc"), al_sym("i32"), al_sym("x"))),
                              int64_t{58728449}
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("b"),
                        al_sym("i64"),
                        sexp(
                          al_sym("sar"),
                          sexp(al_sym("-"), al_sym("x"), sexp(al_sym("*"), al_sym("t0"), int64_t{8380417})),
                          int64_t{32}
                        )
                      ),
                      sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("+"), al_sym("a"), al_sym("b"))),
                      sexp(al_sym("d"), al_sym("i64"), sexp(al_sym("-"), al_sym("a"), al_sym("b")))
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("p"),
                      sexp(al_sym("shl"), al_sym("j"), int64_t{3}),
                      sexp(
                        al_sym("-"),
                        al_sym("s"),
                        sexp(
                          al_sym("*"),
                          sexp(al_sym("sar"), sexp(al_sym("+"), al_sym("s"), int64_t{4194304}), int64_t{23}),
                          int64_t{8380417}
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("p"),
                      sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("j"), al_sym("step")), int64_t{3}),
                      sexp(
                        al_sym("-"),
                        al_sym("d"),
                        sexp(
                          al_sym("*"),
                          sexp(al_sym("sar"), sexp(al_sym("+"), al_sym("d"), int64_t{4194304}), int64_t{23}),
                          int64_t{8380417}
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("start"),
                sexp(al_sym("+"), al_sym("start"), sexp(al_sym("shl"), al_sym("step"), int64_t{1}))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("step"), sexp(al_sym("shr"), al_sym("step"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_mldsa_invntt",
      sexp(sexp(al_sym("vp"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("vp"))),
          sexp(
            al_sym("zt"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_mldsa_zeta"))
            )
          ),
          sexp(al_sym("k0"), al_sym("i64"), int64_t{255}),
          sexp(al_sym("step"), al_sym("i64"), int64_t{1}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("step"), int64_t{256}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("start"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("k"), al_sym("i64"), al_sym("k0"))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("start"), int64_t{256}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("z"),
                    al_sym("i64"),
                    sexp(
                      al_sym("-"),
                      int64_t{0},
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i32"),
                          al_sym("zt"),
                          sexp(al_sym("shl"), al_sym("k"), int64_t{2})
                        )
                      )
                    )
                  ),
                  sexp(al_sym("j"), al_sym("i64"), al_sym("start"))
                ),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1})),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("j"), sexp(al_sym("+"), al_sym("start"), al_sym("step"))),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("a"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          al_sym("p"),
                          sexp(al_sym("shl"), al_sym("j"), int64_t{3})
                        )
                      ),
                      sexp(
                        al_sym("b"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          al_sym("p"),
                          sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("j"), al_sym("step")), int64_t{3})
                        )
                      ),
                      sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("+"), al_sym("a"), al_sym("b"))),
                      sexp(
                        al_sym("x"),
                        al_sym("i64"),
                        sexp(al_sym("*"), al_sym("z"), sexp(al_sym("-"), al_sym("a"), al_sym("b")))
                      ),
                      sexp(
                        al_sym("t0"),
                        al_sym("i64"),
                        sexp(
                          al_sym("sext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("trunc"),
                            al_sym("i32"),
                            sexp(
                              al_sym("*"),
                              sexp(al_sym("sext"), al_sym("i64"), sexp(al_sym("trunc"), al_sym("i32"), al_sym("x"))),
                              int64_t{58728449}
                            )
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("p"),
                      sexp(al_sym("shl"), al_sym("j"), int64_t{3}),
                      sexp(
                        al_sym("-"),
                        al_sym("s"),
                        sexp(
                          al_sym("*"),
                          sexp(al_sym("sar"), sexp(al_sym("+"), al_sym("s"), int64_t{4194304}), int64_t{23}),
                          int64_t{8380417}
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("p"),
                      sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("j"), al_sym("step")), int64_t{3}),
                      sexp(
                        al_sym("sar"),
                        sexp(al_sym("-"), al_sym("x"), sexp(al_sym("*"), al_sym("t0"), int64_t{8380417})),
                        int64_t{32}
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("start"),
                sexp(al_sym("+"), al_sym("start"), sexp(al_sym("shl"), al_sym("step"), int64_t{1}))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("k0"), sexp(al_sym("shr"), al_sym("k0"), int64_t{1})),
          sexp(al_sym("set!"), al_sym("step"), sexp(al_sym("shl"), al_sym("step"), int64_t{1}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{256}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("x"),
                al_sym("i64"),
                sexp(
                  al_sym("*"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    al_sym("p"),
                    sexp(al_sym("shl"), al_sym("i"), int64_t{3})
                  ),
                  int64_t{41978}
                )
              ),
              sexp(
                al_sym("t0"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("sext"), al_sym("i64"), sexp(al_sym("trunc"), al_sym("i32"), al_sym("x"))),
                      int64_t{58728449}
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("p"),
              sexp(al_sym("shl"), al_sym("i"), int64_t{3}),
              sexp(
                al_sym("sar"),
                sexp(al_sym("-"), al_sym("x"), sexp(al_sym("*"), al_sym("t0"), int64_t{8380417})),
                int64_t{32}
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_mlkem_ntt",
      sexp(sexp(al_sym("vp"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("vp"))),
          sexp(
            al_sym("zt"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_mlkem_zeta"))
            )
          ),
          sexp(al_sym("k"), al_sym("i64"), int64_t{1}),
          sexp(al_sym("step"), al_sym("i64"), int64_t{128}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("step"), int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("start"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("start"), int64_t{256}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("z"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i32"),
                        al_sym("zt"),
                        sexp(al_sym("shl"), al_sym("k"), int64_t{2})
                      )
                    )
                  ),
                  sexp(al_sym("j"), al_sym("i64"), al_sym("start"))
                ),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1})),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("j"), sexp(al_sym("+"), al_sym("start"), al_sym("step"))),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("a"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          al_sym("p"),
                          sexp(al_sym("shl"), al_sym("j"), int64_t{3})
                        )
                      ),
                      sexp(
                        al_sym("x"),
                        al_sym("i64"),
                        sexp(
                          al_sym("*"),
                          al_sym("z"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            al_sym("p"),
                            sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("j"), al_sym("step")), int64_t{3})
                          )
                        )
                      ),
                      sexp(
                        al_sym("tt"),
                        al_sym("i64"),
                        sexp(
                          al_sym("sar"),
                          sexp(
                            al_sym("-"),
                            al_sym("x"),
                            sexp(
                              al_sym("*"),
                              sexp(
                                al_sym("sext"),
                                al_sym("i64"),
                                sexp(al_sym("trunc"), al_sym("i16"), sexp(al_sym("*"), al_sym("x"), int64_t{62209}))
                              ),
                              int64_t{3329}
                            )
                          ),
                          int64_t{16}
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("p"),
                      sexp(al_sym("shl"), al_sym("j"), int64_t{3}),
                      sexp(al_sym("+"), al_sym("a"), al_sym("tt"))
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("p"),
                      sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("j"), al_sym("step")), int64_t{3}),
                      sexp(al_sym("-"), al_sym("a"), al_sym("tt"))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("start"),
                sexp(al_sym("+"), al_sym("start"), sexp(al_sym("shl"), al_sym("step"), int64_t{1}))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("step"), sexp(al_sym("shr"), al_sym("step"), int64_t{1}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{256}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("x"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  al_sym("p"),
                  sexp(al_sym("shl"), al_sym("i"), int64_t{3})
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("p"),
              sexp(al_sym("shl"), al_sym("i"), int64_t{3}),
              sexp(
                al_sym("-"),
                al_sym("x"),
                sexp(
                  al_sym("*"),
                  sexp(
                    al_sym("sar"),
                    sexp(al_sym("+"), sexp(al_sym("*"), al_sym("x"), int64_t{20159}), int64_t{33554432}),
                    int64_t{26}
                  ),
                  int64_t{3329}
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_mlkem_invntt",
      sexp(sexp(al_sym("vp"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("vp"))),
          sexp(
            al_sym("zt"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_mlkem_zeta"))
            )
          ),
          sexp(al_sym("k0"), al_sym("i64"), int64_t{127}),
          sexp(al_sym("step"), al_sym("i64"), int64_t{2}),
          sexp(al_sym("j"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("step"), int64_t{128}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("start"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("k"), al_sym("i64"), al_sym("k0")),
              sexp(
                al_sym("red"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("step"), int64_t{8}),
                    sexp(al_sym("=="), al_sym("step"), int64_t{32})
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("start"), int64_t{256}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("z"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i32"),
                        al_sym("zt"),
                        sexp(al_sym("shl"), al_sym("k"), int64_t{2})
                      )
                    )
                  ),
                  sexp(al_sym("jj"), al_sym("i64"), al_sym("start"))
                ),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1})),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("jj"), sexp(al_sym("+"), al_sym("start"), al_sym("step"))),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("a"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          al_sym("p"),
                          sexp(al_sym("shl"), al_sym("jj"), int64_t{3})
                        )
                      ),
                      sexp(
                        al_sym("b"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          al_sym("p"),
                          sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("jj"), al_sym("step")), int64_t{3})
                        )
                      ),
                      sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("+"), al_sym("a"), al_sym("b"))),
                      sexp(
                        al_sym("x"),
                        al_sym("i64"),
                        sexp(al_sym("*"), al_sym("z"), sexp(al_sym("-"), al_sym("b"), al_sym("a")))
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("p"),
                      sexp(al_sym("shl"), al_sym("jj"), int64_t{3}),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("red"), int64_t{0}),
                        al_sym("s"),
                        sexp(
                          al_sym("-"),
                          al_sym("s"),
                          sexp(
                            al_sym("*"),
                            sexp(
                              al_sym("sar"),
                              sexp(al_sym("+"), sexp(al_sym("*"), al_sym("s"), int64_t{20159}), int64_t{33554432}),
                              int64_t{26}
                            ),
                            int64_t{3329}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("p"),
                      sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("jj"), al_sym("step")), int64_t{3}),
                      sexp(
                        al_sym("sar"),
                        sexp(
                          al_sym("-"),
                          al_sym("x"),
                          sexp(
                            al_sym("*"),
                            sexp(
                              al_sym("sext"),
                              al_sym("i64"),
                              sexp(al_sym("trunc"), al_sym("i16"), sexp(al_sym("*"), al_sym("x"), int64_t{62209}))
                            ),
                            int64_t{3329}
                          )
                        ),
                        int64_t{16}
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("jj"), sexp(al_sym("+"), al_sym("jj"), int64_t{1}))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("start"),
                sexp(al_sym("+"), al_sym("start"), sexp(al_sym("shl"), al_sym("step"), int64_t{1}))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("k0"), sexp(al_sym("shr"), al_sym("k0"), int64_t{1})),
          sexp(al_sym("set!"), al_sym("step"), sexp(al_sym("shl"), al_sym("step"), int64_t{1}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("j"), int64_t{128}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("a"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  al_sym("p"),
                  sexp(al_sym("shl"), al_sym("j"), int64_t{3})
                )
              ),
              sexp(
                al_sym("b"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  al_sym("p"),
                  sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("j"), int64_t{128}), int64_t{3})
                )
              ),
              sexp(
                al_sym("x"),
                al_sym("i64"),
                sexp(al_sym("*"), int64_t{1441}, sexp(al_sym("+"), al_sym("a"), al_sym("b")))
              ),
              sexp(
                al_sym("y"),
                al_sym("i64"),
                sexp(al_sym("*"), int64_t{1397}, sexp(al_sym("-"), al_sym("b"), al_sym("a")))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("p"),
              sexp(al_sym("shl"), al_sym("j"), int64_t{3}),
              sexp(
                al_sym("sar"),
                sexp(
                  al_sym("-"),
                  al_sym("x"),
                  sexp(
                    al_sym("*"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(al_sym("trunc"), al_sym("i16"), sexp(al_sym("*"), al_sym("x"), int64_t{62209}))
                    ),
                    int64_t{3329}
                  )
                ),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("p"),
              sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("j"), int64_t{128}), int64_t{3}),
              sexp(
                al_sym("sar"),
                sexp(
                  al_sym("-"),
                  al_sym("y"),
                  sexp(
                    al_sym("*"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(al_sym("trunc"), al_sym("i16"), sexp(al_sym("*"), al_sym("y"), int64_t{62209}))
                    ),
                    int64_t{3329}
                  )
                ),
                int64_t{16}
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
        )
      )
    )
  );
}

/// AVX2 NTT dispatch: the leaf's exact 32-bit lane arithmetic matches the scalar routines bit for bit while every input
/// lane x satisfies -2^b <= x < 2^b (b = 30, 29, 15, 13 for modes 0..3; valid FIPS 203 / 204 operands always do). The
/// leaf checks that range itself (OR-accumulated over all lanes, one branch on the aggregate) and returns 0 untouched
/// otherwise; its outputs are sign-extended in-range lanes, so they need no fixnum normalization.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pq_ntt_hw() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_pq_ntt_run",
      sexp(
        sexp(al_sym("vp"), al_sym("i64")),
        sexp(al_sym("mode"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(
            al_sym("hw"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1d_pqc_hw_flags"), int64_t{2})
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("q"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("vp"), sexp(al_sym("shl"), al_sym("i"), int64_t{11}))
              ),
              sexp(al_sym("done"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("done"),
                sexp(al_sym("call"), "rt_w1d_pq_ntt_hw", al_sym("q"), al_sym("mode"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("done"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("q"))),
                  sexp(al_sym("j"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
                  sexp(al_sym("call-void"), "rt_w1d_mldsa_ntt", al_sym("q"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("mode"), int64_t{1}),
                  sexp(al_sym("call-void"), "rt_w1d_mldsa_invntt", al_sym("q"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("mode"), int64_t{2}),
                  sexp(al_sym("call-void"), "rt_w1d_mlkem_ntt", al_sym("q"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("mode"), int64_t{3}),
                  sexp(al_sym("call-void"), "rt_w1d_mlkem_invntt", al_sym("q"))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("j"), int64_t{256}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("p"),
                    sexp(al_sym("shl"), al_sym("j"), int64_t{3}),
                    sexp(
                      al_sym("sar"),
                      sexp(
                        al_sym("shl"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          al_sym("p"),
                          sexp(al_sym("shl"), al_sym("j"), int64_t{3})
                        ),
                        int64_t{3}
                      ),
                      int64_t{3}
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_pq_ntt_hw",
      sexp(sexp(al_sym("q"), al_sym("i64")), sexp(al_sym("mode"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("call"),
          "rt_ntt_avx2",
          al_sym("q"),
          al_sym("mode"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("mode"), int64_t{2}),
            sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_mldsa_zeta")),
            sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_mlkem_zeta"))
          ),
          sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_pq_ntt_aux"))
        )
      )
    )
  );
}

/// `i64-vec-ntt` entrypoints: argument checks, the copying `rt_b_` form and the in-place `rt_fbip_` form.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pq_ntt_builtins() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_pq_ntt_chk",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("mode"), al_sym("val")),
        sexp(al_sym("o"), al_sym("val")),
        sexp(al_sym("n"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("wm"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("mode"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("o"))),
          sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("n")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wv")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{136}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_i64v", al_sym("wv")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("or"), al_sym("wm"), sexp(al_sym("or"), al_sym("wo"), al_sym("wn"))),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("m"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wm"), int64_t{3})),
            sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wo"), int64_t{3})),
            sexp(al_sym("cnt"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wn"), int64_t{3})),
            sexp(
              al_sym("len"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wv")), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("m"), int64_t{3}),
              sexp(
                al_sym("or"),
                sexp(al_sym("u>"), al_sym("off"), al_sym("len")),
                sexp(
                  al_sym("u>"),
                  al_sym("cnt"),
                  sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("len"), al_sym("off")), int64_t{8})
                )
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_pq_ntt_bad")),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"), int64_t{1})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_i64v_inplace",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wv")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{136}
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("wv"), int64_t{5}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i64_vec_ntt",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("mode"), al_sym("val")),
        sexp(al_sym("o"), al_sym("val")),
        sexp(al_sym("n"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_w1d_pq_ntt_chk",
            al_sym("v"),
            al_sym("mode"),
            al_sym("o"),
            al_sym("n")
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(
            al_sym("+"),
            int64_t{1},
            sexp(
              al_sym("shl"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("n")), int64_t{3}),
              int64_t{5}
            )
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("cnt"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("v"))),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("cnt"), int64_t{3}))
          ),
          sexp(al_sym("pc"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb")))
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), al_sym("pc")),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
          ),
          al_sym("totb")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("pc")),
          int64_t{0},
          sexp(
            al_sym("and"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
              ),
              int64_t{0}
            ),
            int64_t{-5}
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_pq_ntt_run",
          sexp(
            al_sym("+"),
            sexp(al_sym("+"), al_sym("pc"), int64_t{16}),
            sexp(
              al_sym("shl"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("o")), int64_t{3}),
              int64_t{3}
            )
          ),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("mode")), int64_t{3}),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("n")), int64_t{3})
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("pc"), int64_t{5}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_i64_vec_ntt",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("mode"), al_sym("val")),
        sexp(al_sym("o"), al_sym("val")),
        sexp(al_sym("n"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("call"), "rt_w1d_i64v_inplace", al_sym("v")), int64_t{0}),
        sexp(
          al_sym("tailcall"),
          "rt_b_i64_vec_ntt",
          al_sym("v"),
          al_sym("mode"),
          al_sym("o"),
          al_sym("n")
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_w1d_pq_ntt_chk",
            al_sym("v"),
            al_sym("mode"),
            al_sym("o"),
            al_sym("n")
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("call-void"),
        "rt_w1d_pq_ntt_run",
        sexp(
          al_sym("+"),
          sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{11}),
          sexp(
            al_sym("shl"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("o")), int64_t{3}),
            int64_t{3}
          )
        ),
        sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("mode")), int64_t{3}),
        sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("n")), int64_t{3})
      ),
      sexp(al_sym("ret"), al_sym("v"))
    )
  );
}

/// NTT-domain products (`i64-vec-pqmul`): every i64 product and sum is wrapped to 61 bits (sar (shl x 3) 3) before each
/// shift, so the results equal the wrapping fixnum arithmetic of crypto_mldsa_ntt/product-at and the deferred
/// BaseCaseMultiply of crypto_mlkem_ntt/basemul-acc-at bit for bit on every input; loop bounds, offsets and twiddles
/// are public.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pqmul_sw() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_pqmul_dsa",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("acc"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
          sexp(al_sym("a"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ap"))),
          sexp(al_sym("b"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("bp"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{2048}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("p"),
                al_sym("i64"),
                sexp(
                  al_sym("*"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("a"), al_sym("i")),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("b"), al_sym("i"))
                )
              ),
              sexp(
                al_sym("s"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("and"), al_sym("p"), int64_t{4294967295LL}),
                    int64_t{2147483648LL}
                  ),
                  int64_t{2147483648LL}
                )
              ),
              sexp(
                al_sym("t0"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("xor"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("*"), al_sym("s"), int64_t{58728449}),
                      int64_t{4294967295LL}
                    ),
                    int64_t{2147483648LL}
                  ),
                  int64_t{2147483648LL}
                )
              ),
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(
                  al_sym("sar"),
                  sexp(
                    al_sym("sar"),
                    sexp(
                      al_sym("shl"),
                      sexp(al_sym("-"), al_sym("p"), sexp(al_sym("*"), al_sym("t0"), int64_t{8380417})),
                      int64_t{3}
                    ),
                    int64_t{3}
                  ),
                  int64_t{32}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("acc"), int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("d"), al_sym("i"), al_sym("m")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("x"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      al_sym("m"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("d"), al_sym("i"))
                    )
                  ),
                  sexp(
                    al_sym("q"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sar"),
                      sexp(
                        al_sym("sar"),
                        sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("x"), int64_t{4194304}), int64_t{3}),
                        int64_t{3}
                      ),
                      int64_t{23}
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("d"),
                  al_sym("i"),
                  sexp(
                    al_sym("sar"),
                    sexp(
                      al_sym("shl"),
                      sexp(al_sym("-"), al_sym("x"), sexp(al_sym("*"), al_sym("q"), int64_t{8380417})),
                      int64_t{3}
                    ),
                    int64_t{3}
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_pqmul_kem",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("k"), al_sym("i64")),
        sexp(al_sym("asb"), al_sym("i64")),
        sexp(al_sym("zt"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
          sexp(al_sym("z"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("zt"))),
          sexp(al_sym("p"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("p"), int64_t{128}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("zz"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    al_sym("z"),
                    sexp(
                      al_sym("shl"),
                      sexp(al_sym("+"), int64_t{64}, sexp(al_sym("shr"), al_sym("p"), int64_t{1})),
                      int64_t{2}
                    )
                  )
                )
              ),
              sexp(
                al_sym("zv"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("p"), int64_t{1}), int64_t{0}),
                  al_sym("zz"),
                  sexp(al_sym("-"), int64_t{0}, al_sym("zz"))
                )
              ),
              sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("shl"), al_sym("p"), int64_t{4})),
              sexp(al_sym("s00"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("s11"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("s01"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("j"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("j"), al_sym("k")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("aj"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        al_sym("ap"),
                        sexp(al_sym("+"), sexp(al_sym("*"), al_sym("j"), al_sym("asb")), al_sym("off"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("bj"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        al_sym("bp"),
                        sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("j"), int64_t{11}), al_sym("off"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("a0"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("aj"), int64_t{0})
                  ),
                  sexp(
                    al_sym("a1"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("aj"), int64_t{8})
                  ),
                  sexp(
                    al_sym("b0"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("bj"), int64_t{0})
                  ),
                  sexp(
                    al_sym("b1"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("bj"), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("s00"),
                  sexp(al_sym("+"), al_sym("s00"), sexp(al_sym("*"), al_sym("a0"), al_sym("b0")))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("s11"),
                  sexp(al_sym("+"), al_sym("s11"), sexp(al_sym("*"), al_sym("a1"), al_sym("b1")))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("s01"),
                  sexp(
                    al_sym("+"),
                    al_sym("s01"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("*"), al_sym("a0"), al_sym("b1")),
                      sexp(al_sym("*"), al_sym("a1"), al_sym("b0"))
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("x1"),
                  al_sym("i64"),
                  sexp(al_sym("sar"), sexp(al_sym("shl"), al_sym("s01"), int64_t{3}), int64_t{3})
                ),
                sexp(
                  al_sym("t1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("and"), sexp(al_sym("*"), al_sym("x1"), int64_t{62209}), int64_t{65535}),
                      int64_t{32768}
                    ),
                    int64_t{32768}
                  )
                ),
                sexp(
                  al_sym("y"),
                  al_sym("i64"),
                  sexp(al_sym("sar"), sexp(al_sym("shl"), al_sym("s11"), int64_t{3}), int64_t{3})
                ),
                sexp(
                  al_sym("ty"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("and"), sexp(al_sym("*"), al_sym("y"), int64_t{62209}), int64_t{65535}),
                      int64_t{32768}
                    ),
                    int64_t{32768}
                  )
                ),
                sexp(
                  al_sym("my"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sar"),
                    sexp(
                      al_sym("sar"),
                      sexp(
                        al_sym("shl"),
                        sexp(al_sym("-"), al_sym("y"), sexp(al_sym("*"), al_sym("ty"), int64_t{3329})),
                        int64_t{3}
                      ),
                      int64_t{3}
                    ),
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("x0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sar"),
                    sexp(
                      al_sym("shl"),
                      sexp(al_sym("+"), al_sym("s00"), sexp(al_sym("*"), al_sym("my"), al_sym("zv"))),
                      int64_t{3}
                    ),
                    int64_t{3}
                  )
                ),
                sexp(
                  al_sym("t0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("and"), sexp(al_sym("*"), al_sym("x0"), int64_t{62209}), int64_t{65535}),
                      int64_t{32768}
                    ),
                    int64_t{32768}
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("d"),
                al_sym("off"),
                sexp(
                  al_sym("sar"),
                  sexp(
                    al_sym("sar"),
                    sexp(
                      al_sym("shl"),
                      sexp(al_sym("-"), al_sym("x0"), sexp(al_sym("*"), al_sym("t0"), int64_t{3329})),
                      int64_t{3}
                    ),
                    int64_t{3}
                  ),
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("d"),
                sexp(al_sym("+"), al_sym("off"), int64_t{8}),
                sexp(
                  al_sym("sar"),
                  sexp(
                    al_sym("sar"),
                    sexp(
                      al_sym("shl"),
                      sexp(al_sym("-"), al_sym("x1"), sexp(al_sym("*"), al_sym("t1"), int64_t{3329})),
                      int64_t{3}
                    ),
                    int64_t{3}
                  ),
                  int64_t{16}
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_pqmul_run",
      sexp(
        sexp(al_sym("dl"), al_sym("i64")),
        sexp(al_sym("al"), al_sym("i64")),
        sexp(al_sym("bl"), al_sym("i64")),
        sexp(al_sym("spec"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("mode"), al_sym("i64"), sexp(al_sym("and"), al_sym("spec"), int64_t{3})),
          sexp(
            al_sym("k"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("spec"), int64_t{2}), int64_t{7})
          ),
          sexp(
            al_sym("asb"),
            al_sym("i64"),
            sexp(
              al_sym("shl"),
              sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("spec"), int64_t{21}), int64_t{255}),
              int64_t{11}
            )
          ),
          sexp(
            al_sym("dp"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              al_sym("dl"),
              sexp(
                al_sym("shl"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("spec"), int64_t{5}), int64_t{255}),
                int64_t{11}
              )
            )
          ),
          sexp(
            al_sym("ap"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              al_sym("al"),
              sexp(
                al_sym("shl"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("spec"), int64_t{13}), int64_t{255}),
                int64_t{11}
              )
            )
          ),
          sexp(
            al_sym("bp"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              al_sym("bl"),
              sexp(
                al_sym("shl"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("spec"), int64_t{29}), int64_t{255}),
                int64_t{11}
              )
            )
          ),
          sexp(al_sym("done"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1d_pqc_hw_flags"), int64_t{2}),
            int64_t{0}
          ),
          sexp(
            al_sym("set!"),
            al_sym("done"),
            sexp(
              al_sym("call"),
              "rt_pqmul_avx2",
              al_sym("dp"),
              al_sym("ap"),
              al_sym("bp"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("mode"), int64_t{2}),
                al_sym("mode"),
                sexp(al_sym("or"), int64_t{2}, sexp(al_sym("shl"), al_sym("k"), int64_t{2}))
              ),
              al_sym("asb"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_pq_mul_zeta"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("done"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("mode"), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_pqmul_dsa",
              al_sym("dp"),
              al_sym("ap"),
              al_sym("bp"),
              al_sym("mode")
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_pqmul_kem",
              al_sym("dp"),
              al_sym("ap"),
              al_sym("bp"),
              al_sym("k"),
              al_sym("asb"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_mlkem_zeta"))
            )
          )
        )
      )
    )
  );
}

/// `i64-vec-pqmul` entrypoints: argument checks, the copying `rt_b_` form and the in-place `rt_fbip_` form.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_pqmul_builtins() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_pqmul_chk",
      sexp(
        sexp(al_sym("d"), al_sym("val")),
        sexp(al_sym("a"), al_sym("val")),
        sexp(al_sym("b"), al_sym("val")),
        sexp(al_sym("spec"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wd"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("d"))),
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b"))),
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("spec")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wd"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wd")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{136}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_i64v", al_sym("wd")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{136}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_i64v", al_sym("wa")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{136}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_i64v", al_sym("wb")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("sp"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ws"), int64_t{3})),
            sexp(al_sym("mode"), al_sym("i64"), sexp(al_sym("and"), al_sym("sp"), int64_t{3})),
            sexp(
              al_sym("k"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("mode"), int64_t{2}),
                int64_t{1},
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("sp"), int64_t{2}), int64_t{7})
              )
            ),
            sexp(
              al_sym("o"),
              al_sym("i64"),
              sexp(
                al_sym("shl"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("sp"), int64_t{5}), int64_t{255}),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("ao"),
              al_sym("i64"),
              sexp(
                al_sym("shl"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("sp"), int64_t{13}), int64_t{255}),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("as"),
              al_sym("i64"),
              sexp(
                al_sym("shl"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("sp"), int64_t{21}), int64_t{255}),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("bo"),
              al_sym("i64"),
              sexp(
                al_sym("shl"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("sp"), int64_t{29}), int64_t{255}),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("sp"), int64_t{137438953471LL}),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("mode"), int64_t{3}),
                sexp(al_sym("=="), al_sym("k"), int64_t{0})
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_pq_mul_bad")),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("u>"),
                sexp(al_sym("+"), al_sym("o"), int64_t{256}),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wd")), int64_t{3})
              ),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("u>"),
                  sexp(
                    al_sym("+"),
                    al_sym("ao"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("*"), sexp(al_sym("-"), al_sym("k"), int64_t{1}), al_sym("as")),
                      int64_t{256}
                    )
                  ),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{3})
                ),
                sexp(
                  al_sym("u>"),
                  sexp(al_sym("+"), al_sym("bo"), sexp(al_sym("shl"), al_sym("k"), int64_t{8})),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{3})
                )
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_pq_mul_bad")),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"), int64_t{1})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i64_vec_pqmul",
      sexp(
        sexp(al_sym("d"), al_sym("val")),
        sexp(al_sym("a"), al_sym("val")),
        sexp(al_sym("b"), al_sym("val")),
        sexp(al_sym("spec"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_w1d_pqmul_chk",
            al_sym("d"),
            al_sym("a"),
            al_sym("b"),
            al_sym("spec")
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{64})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("cnt"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("d"))),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("cnt"), int64_t{3}))
          ),
          sexp(al_sym("pc"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb")))
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), al_sym("pc")),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("d")), int64_t{5})
          ),
          al_sym("totb")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("pc")),
          int64_t{0},
          sexp(
            al_sym("and"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("d")), int64_t{5})
              ),
              int64_t{0}
            ),
            int64_t{-5}
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_pqmul_run",
          sexp(al_sym("+"), al_sym("pc"), int64_t{16}),
          sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{11}),
          sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{11}),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("spec")), int64_t{3})
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("pc"), int64_t{5}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_i64_vec_pqmul",
      sexp(
        sexp(al_sym("d"), al_sym("val")),
        sexp(al_sym("a"), al_sym("val")),
        sexp(al_sym("b"), al_sym("val")),
        sexp(al_sym("spec"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("call"), "rt_w1d_i64v_inplace", al_sym("d")), int64_t{0}),
        sexp(
          al_sym("tailcall"),
          "rt_b_i64_vec_pqmul",
          al_sym("d"),
          al_sym("a"),
          al_sym("b"),
          al_sym("spec")
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_w1d_pqmul_chk",
            al_sym("d"),
            al_sym("a"),
            al_sym("b"),
            al_sym("spec")
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("call-void"),
        "rt_w1d_pqmul_run",
        sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("d")), int64_t{11}),
        sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{11}),
        sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{11}),
        sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("spec")), int64_t{3})
      ),
      sexp(al_sym("ret"), al_sym("d"))
    )
  );
}

/// Complete NTT and NTT-domain product routine list merged into `xa-air-rt-w1d-aead-routines`.
[[nodiscard]] AlVal xa_air_rt_w1d_pq_ntt_routines() {
  return xa_append_fast(
    xa_air_rt_w1d_pq_ntt_sw(),
    xa_append_fast(
      xa_air_rt_w1d_pq_ntt_hw(),
      xa_append_fast(
        xa_air_rt_w1d_pq_ntt_builtins(),
        xa_append_fast(xa_air_rt_w1d_pqmul_sw(), xa_air_rt_w1d_pqmul_builtins())
      )
    )
  );
}

/// FIPS 180-4 SHA-512 round constants K[0..79] as (low32 high32) halves (Stage-0 never builds a 64-bit literal).
[[nodiscard]] AlVal xa_air_rt_w1d_sha512_k_halves() {
  return sexp(
    sexp(int64_t{3609767458LL}, int64_t{1116352408}),
    sexp(int64_t{602891725}, int64_t{1899447441}),
    sexp(int64_t{3964484399LL}, int64_t{3049323471LL}),
    sexp(int64_t{2173295548LL}, int64_t{3921009573LL}),
    sexp(int64_t{4081628472LL}, int64_t{961987163}),
    sexp(int64_t{3053834265LL}, int64_t{1508970993}),
    sexp(int64_t{2937671579LL}, int64_t{2453635748LL}),
    sexp(int64_t{3664609560LL}, int64_t{2870763221LL}),
    sexp(int64_t{2734883394LL}, int64_t{3624381080LL}),
    sexp(int64_t{1164996542}, int64_t{310598401}),
    sexp(int64_t{1323610764}, int64_t{607225278}),
    sexp(int64_t{3590304994LL}, int64_t{1426881987}),
    sexp(int64_t{4068182383LL}, int64_t{1925078388}),
    sexp(int64_t{991336113}, int64_t{2162078206LL}),
    sexp(int64_t{633803317}, int64_t{2614888103LL}),
    sexp(int64_t{3479774868LL}, int64_t{3248222580LL}),
    sexp(int64_t{2666613458LL}, int64_t{3835390401LL}),
    sexp(int64_t{944711139}, int64_t{4022224774LL}),
    sexp(int64_t{2341262773LL}, int64_t{264347078}),
    sexp(int64_t{2007800933}, int64_t{604807628}),
    sexp(int64_t{1495990901}, int64_t{770255983}),
    sexp(int64_t{1856431235}, int64_t{1249150122}),
    sexp(int64_t{3175218132LL}, int64_t{1555081692}),
    sexp(int64_t{2198950837LL}, int64_t{1996064986}),
    sexp(int64_t{3999719339LL}, int64_t{2554220882LL}),
    sexp(int64_t{766784016}, int64_t{2821834349LL}),
    sexp(int64_t{2566594879LL}, int64_t{2952996808LL}),
    sexp(int64_t{3203337956LL}, int64_t{3210313671LL}),
    sexp(int64_t{1034457026}, int64_t{3336571891LL}),
    sexp(int64_t{2466948901LL}, int64_t{3584528711LL}),
    sexp(int64_t{3758326383LL}, int64_t{113926993}),
    sexp(int64_t{168717936}, int64_t{338241895}),
    sexp(int64_t{1188179964}, int64_t{666307205}),
    sexp(int64_t{1546045734}, int64_t{773529912}),
    sexp(int64_t{1522805485}, int64_t{1294757372}),
    sexp(int64_t{2643833823LL}, int64_t{1396182291}),
    sexp(int64_t{2343527390LL}, int64_t{1695183700}),
    sexp(int64_t{1014477480}, int64_t{1986661051}),
    sexp(int64_t{1206759142}, int64_t{2177026350LL}),
    sexp(int64_t{344077627}, int64_t{2456956037LL}),
    sexp(int64_t{1290863460}, int64_t{2730485921LL}),
    sexp(int64_t{3158454273LL}, int64_t{2820302411LL}),
    sexp(int64_t{3505952657LL}, int64_t{3259730800LL}),
    sexp(int64_t{106217008}, int64_t{3345764771LL}),
    sexp(int64_t{3606008344LL}, int64_t{3516065817LL}),
    sexp(int64_t{1432725776}, int64_t{3600352804LL}),
    sexp(int64_t{1467031594}, int64_t{4094571909LL}),
    sexp(int64_t{851169720}, int64_t{275423344}),
    sexp(int64_t{3100823752LL}, int64_t{430227734}),
    sexp(int64_t{1363258195}, int64_t{506948616}),
    sexp(int64_t{3750685593LL}, int64_t{659060556}),
    sexp(int64_t{3785050280LL}, int64_t{883997877}),
    sexp(int64_t{3318307427LL}, int64_t{958139571}),
    sexp(int64_t{3812723403LL}, int64_t{1322822218}),
    sexp(int64_t{2003034995}, int64_t{1537002063}),
    sexp(int64_t{3602036899LL}, int64_t{1747873779}),
    sexp(int64_t{1575990012}, int64_t{1955562222}),
    sexp(int64_t{1125592928}, int64_t{2024104815}),
    sexp(int64_t{2716904306LL}, int64_t{2227730452LL}),
    sexp(int64_t{442776044}, int64_t{2361852424LL}),
    sexp(int64_t{593698344}, int64_t{2428436474LL}),
    sexp(int64_t{3733110249LL}, int64_t{2756734187LL}),
    sexp(int64_t{2999351573LL}, int64_t{3204031479LL}),
    sexp(int64_t{3815920427LL}, int64_t{3329325298LL}),
    sexp(int64_t{3928383900LL}, int64_t{3391569614LL}),
    sexp(int64_t{566280711}, int64_t{3515267271LL}),
    sexp(int64_t{3454069534LL}, int64_t{3940187606LL}),
    sexp(int64_t{4000239992LL}, int64_t{4118630271LL}),
    sexp(int64_t{1914138554}, int64_t{116418474}),
    sexp(int64_t{2731055270LL}, int64_t{174292421}),
    sexp(int64_t{3203993006LL}, int64_t{289380356}),
    sexp(int64_t{320620315}, int64_t{460393269}),
    sexp(int64_t{587496836}, int64_t{685471733}),
    sexp(int64_t{1086792851}, int64_t{852142971}),
    sexp(int64_t{365543100}, int64_t{1017036298}),
    sexp(int64_t{2618297676LL}, int64_t{1126000580}),
    sexp(int64_t{3409855158LL}, int64_t{1288033470}),
    sexp(int64_t{4234509866LL}, int64_t{1501505948}),
    sexp(int64_t{987167468}, int64_t{1607167915}),
    sexp(int64_t{1246189591}, int64_t{1816402316})
  );
}

/// SHA-512 initial hash value H(0) as (low32 high32) halves.
[[nodiscard]] AlVal xa_air_rt_w1d_sha512_iv_halves() {
  return sexp(
    sexp(int64_t{4089235720LL}, int64_t{1779033703}),
    sexp(int64_t{2227873595LL}, int64_t{3144134277LL}),
    sexp(int64_t{4271175723LL}, int64_t{1013904242}),
    sexp(int64_t{1595750129}, int64_t{2773480762LL}),
    sexp(int64_t{2917565137LL}, int64_t{1359893119}),
    sexp(int64_t{725511199}, int64_t{2600822924LL}),
    sexp(int64_t{4215389547LL}, int64_t{528734635}),
    sexp(int64_t{327033209}, int64_t{1541459225})
  );
}

/// SHA-384 initial hash value H(0) as (low32 high32) halves.
[[nodiscard]] AlVal xa_air_rt_w1d_sha384_iv_halves() {
  return sexp(
    sexp(int64_t{3238371032LL}, int64_t{3418070365LL}),
    sexp(int64_t{914150663}, int64_t{1654270250}),
    sexp(int64_t{812702999}, int64_t{2438529370LL}),
    sexp(int64_t{4144912697LL}, int64_t{355462360}),
    sexp(int64_t{4290775857LL}, int64_t{1731405415}),
    sexp(int64_t{1750603025}, int64_t{2394180231LL}),
    sexp(int64_t{1694076839}, int64_t{3675008525LL}),
    sexp(int64_t{3204075428LL}, int64_t{1203062813})
  );
}

/// SHA-512 data: round constants, both initial hash values (little-endian u64 slots) and the lazy HW flag word.
[[nodiscard]] AlVal xa_air_rt_w1d_sha512_data() {
  return al_list(
    al_list(
      al_sym("data"),
      "rt_d_sha512_k",
      "raw",
      xa_air_rt_w1d_kk_rc_bytes(xa_air_rt_w1d_sha512_k_halves(), nullptr)
    ),
    al_list(
      al_sym("data"),
      "rt_d_sha512_iv",
      "raw",
      xa_air_rt_w1d_kk_rc_bytes(xa_air_rt_w1d_sha512_iv_halves(), nullptr)
    ),
    al_list(
      al_sym("data"),
      "rt_d_sha384_iv",
      "raw",
      xa_air_rt_w1d_kk_rc_bytes(xa_air_rt_w1d_sha384_iv_halves(), nullptr)
    ),
    sexp(
      al_sym("data"),
      "rt_d_sha512_hw_flags",
      "raw",
      sexp(
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0}
      )
    )
  );
}

/// 64-bit rotate right of the expression `x` by the constant `n`.
[[nodiscard]] AlVal xa_air_rt_w1d_rotr64(auto x, auto n) {
  return al_list(
    al_sym("or"),
    al_list(al_sym("shr"), x, n),
    al_list(al_sym("shl"), x, (int64_t{64} - n))
  );
}

/// Bindings producing the message word `w0` for round position `idx` (0..15): a big-endian block load, or with
/// `is-sched` the schedule W[t] = s1(W[t-2]) + W[t-7] + s0(W[t-15]) + W[t-16] over the rolling 16-word buffer `wp`.
[[nodiscard]] AlVal xa_air_rt_w1d_sha512_w(auto idx, auto is_sched) {
  if (al_truthy(is_sched)) {
    return al_list(
      al_list(
        al_sym("y15"),
        al_sym("i64"),
        al_list(
          al_sym("load"),
          al_sym("i64"),
          al_sym("wp"),
          (int64_t{8} * al_mod((idx + int64_t{1}), int64_t{16}))
        )
      ),
      al_list(
        al_sym("y2"),
        al_sym("i64"),
        al_list(
          al_sym("load"),
          al_sym("i64"),
          al_sym("wp"),
          (int64_t{8} * al_mod((idx + int64_t{14}), int64_t{16}))
        )
      ),
      al_list(
        al_sym("w0"),
        al_sym("i64"),
        al_list(
          al_sym("+"),
          al_list(al_sym("load"), al_sym("i64"), al_sym("wp"), (int64_t{8} * idx)),
          al_list(
            al_sym("load"),
            al_sym("i64"),
            al_sym("wp"),
            (int64_t{8} * al_mod((idx + int64_t{9}), int64_t{16}))
          ),
          al_list(
            al_sym("xor"),
            xa_air_rt_w1d_rotr64(al_sym("y15"), int64_t{1}),
            xa_air_rt_w1d_rotr64(al_sym("y15"), int64_t{8}),
            sexp(al_sym("shr"), al_sym("y15"), int64_t{7})
          ),
          al_list(
            al_sym("xor"),
            xa_air_rt_w1d_rotr64(al_sym("y2"), int64_t{19}),
            xa_air_rt_w1d_rotr64(al_sym("y2"), int64_t{61}),
            sexp(al_sym("shr"), al_sym("y2"), int64_t{6})
          )
        )
      )
    );
  } else {
    return al_list(
      al_list(
        al_sym("w0"),
        al_sym("i64"),
        al_list(
          al_sym("bswap64"),
          al_list(al_sym("load"), al_sym("i64"), al_sym("bp"), (int64_t{8} * idx))
        )
      )
    );
  }
}

/// One unrolled SHA-512 round at position `idx` over the rotating state variable names `sv` (a..h).
[[nodiscard]] AlVal xa_air_rt_w1d_sha512_round_form(auto idx, auto is_sched, auto sv) {
  const auto va = al_nth(int64_t{0}, sv);
  const auto vb = al_nth(int64_t{1}, sv);
  const auto vc = al_nth(int64_t{2}, sv);
  const auto vd = al_nth(int64_t{3}, sv);
  const auto ve = al_nth(int64_t{4}, sv);
  const auto vf = al_nth(int64_t{5}, sv);
  const auto vg = al_nth(int64_t{6}, sv);
  const auto vh = al_nth(int64_t{7}, sv);
  return al_list(
    al_sym("let*"),
    al_append(xa_air_rt_w1d_sha512_w(idx, is_sched), al_list(
      al_list(
        al_sym("t1"),
        al_sym("i64"),
        al_list(
          al_sym("+"),
          vh,
          al_list(
            al_sym("xor"),
            xa_air_rt_w1d_rotr64(ve, int64_t{14}),
            xa_air_rt_w1d_rotr64(ve, int64_t{18}),
            xa_air_rt_w1d_rotr64(ve, int64_t{41})
          )
        )
      )
    )),
    al_list(al_sym("store"), al_sym("i64"), al_sym("wp"), (idx * int64_t{8}), al_sym("w0")),
    al_list(
      al_sym("set!"),
      al_sym("t1"),
      al_list(
        al_sym("+"),
        al_sym("t1"),
        al_list(al_sym("xor"), vg, al_list(al_sym("and"), ve, al_list(al_sym("xor"), vf, vg))),
        al_list(al_sym("load"), al_sym("i64"), al_sym("kp"), (idx * int64_t{8})),
        al_sym("w0")
      )
    ),
    al_list(al_sym("set!"), vd, al_list(al_sym("+"), vd, al_sym("t1"))),
    al_list(
      al_sym("set!"),
      vh,
      al_list(
        al_sym("+"),
        al_sym("t1"),
        al_list(
          al_sym("xor"),
          xa_air_rt_w1d_rotr64(va, int64_t{28}),
          xa_air_rt_w1d_rotr64(va, int64_t{34}),
          xa_air_rt_w1d_rotr64(va, int64_t{39})
        ),
        al_list(
          al_sym("or"),
          al_list(al_sym("and"), va, vb),
          al_list(al_sym("and"), vc, al_list(al_sym("or"), va, vb))
        )
      )
    )
  );
}

/// 16 consecutive SHA-512 round forms from position `idx`, rotating the state variable names each round.
[[nodiscard]] AlVal xa_air_rt_w1d_sha512_rounds(auto idx, auto is_sched, auto sv, auto acc) {
  if (idx >= int64_t{16}) {
    return al_reverse(acc);
  } else {
    return xa_air_rt_w1d_sha512_rounds(
      (idx + int64_t{1}),
      is_sched,
      al_list(
        al_nth(int64_t{7}, sv),
        al_nth(int64_t{0}, sv),
        al_nth(int64_t{1}, sv),
        al_nth(int64_t{2}, sv),
        al_nth(int64_t{3}, sv),
        al_nth(int64_t{4}, sv),
        al_nth(int64_t{5}, sv),
        al_nth(int64_t{6}, sv)
      ),
      al_cons(xa_air_rt_w1d_sha512_round_form(idx, is_sched, sv), acc)
    );
  }
}

/// Portable `rt_w1d_sha512_block_sw(st, blk, kp)`: one 128-byte block, rounds 0..15 from the block then 4 x 16
/// scheduled rounds, with the round constants at `kp`.
[[nodiscard]] AlVal xa_air_rt_w1d_sha512_block_routine() {
  const auto sv = sexp(
    al_sym("a"),
    al_sym("b"),
    al_sym("c"),
    al_sym("d"),
    al_sym("e"),
    al_sym("f"),
    al_sym("g"),
    al_sym("h")
  );
  return al_list(
    al_sym("routine"),
    "rt_w1d_sha512_block_sw",
    sexp(
      sexp(al_sym("st"), al_sym("ptr")),
      sexp(al_sym("blk"), al_sym("i64")),
      sexp(al_sym("kp0"), al_sym("ptr"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("let"),
      sexp(
        sexp(al_sym("wp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{128})),
        sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("blk"))),
        sexp(al_sym("kp"), al_sym("ptr"), al_sym("kp0")),
        sexp(
          al_sym("a"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0})
        ),
        sexp(
          al_sym("b"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{8})
        ),
        sexp(
          al_sym("c"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{16})
        ),
        sexp(
          al_sym("d"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{24})
        ),
        sexp(
          al_sym("e"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{32})
        ),
        sexp(
          al_sym("f"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{40})
        ),
        sexp(
          al_sym("g"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{48})
        ),
        sexp(
          al_sym("h"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{56})
        ),
        sexp(al_sym("rem"), al_sym("i64"), int64_t{4})
      ),
      al_cons(al_sym("progn"), xa_air_rt_w1d_sha512_rounds(int64_t{0}, nullptr, sv, nullptr)),
      al_list(
        al_sym("while"),
        sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
        al_cons(al_sym("progn"), al_cons(sexp(al_sym("set!"), al_sym("kp"), sexp(al_sym("ptr+"), al_sym("kp"), int64_t{128})), al_append(xa_air_rt_w1d_sha512_rounds(int64_t{0}, true, sv, nullptr), al_list(sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{1}))))))
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("st"),
        int64_t{0},
        sexp(
          al_sym("+"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0}),
          al_sym("a")
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("st"),
        int64_t{8},
        sexp(
          al_sym("+"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{8}),
          al_sym("b")
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("st"),
        int64_t{16},
        sexp(
          al_sym("+"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{16}),
          al_sym("c")
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("st"),
        int64_t{24},
        sexp(
          al_sym("+"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{24}),
          al_sym("d")
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("st"),
        int64_t{32},
        sexp(
          al_sym("+"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{32}),
          al_sym("e")
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("st"),
        int64_t{40},
        sexp(
          al_sym("+"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{40}),
          al_sym("f")
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("st"),
        int64_t{48},
        sexp(
          al_sym("+"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{48}),
          al_sym("g")
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("st"),
        int64_t{56},
        sexp(
          al_sym("+"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{56}),
          al_sym("h")
        )
      ),
      sexp(al_sym("call-void"), "rt_w1d_aead_zero_buf", al_sym("wp"), int64_t{128})
    )
  );
}

/// SHA-512 multi-block driver, padding/finalization and the `bytes-sha512` / `bytes-sha384` builtin entrypoints.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_sha512_drivers() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sha512_hw_flags",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_sha512_hw_flags"))
            )
          ),
          sexp(
            al_sym("f"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("f"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("f"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("v"), al_sym("i64"), sexp(al_sym("call"), "rt_sha512_hw_probe", int64_t{0}))),
          sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{0}, al_sym("v")),
          sexp(al_sym("ret"), al_sym("v"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sha512_blocks",
      sexp(
        sexp(al_sym("st"), al_sym("ptr")),
        sexp(al_sym("blk"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("kp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_sha512_k"))
            )
          ),
          sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1d_sha512_hw_flags")),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("n"), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{4}), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("call"),
                "rt_sha512_blocks_avx512",
                sexp(al_sym("ptr->i64"), al_sym("st")),
                al_sym("blk"),
                al_sym("n"),
                sexp(al_sym("ptr->i64"), al_sym("kp"))
              ),
              int64_t{1}
            ),
            sexp(al_sym("set!"), al_sym("i"), al_sym("n"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("<"), al_sym("i"), al_sym("n")),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{2}), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("call"),
                "rt_sha512_blocks_hw",
                sexp(al_sym("ptr->i64"), al_sym("st")),
                al_sym("blk"),
                al_sym("n"),
                sexp(al_sym("ptr->i64"), al_sym("kp"))
              ),
              int64_t{1}
            ),
            sexp(al_sym("set!"), al_sym("i"), al_sym("n"))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sha512_block_sw",
            al_sym("st"),
            sexp(al_sym("+"), al_sym("blk"), sexp(al_sym("shl"), al_sym("i"), int64_t{7})),
            al_sym("kp")
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sha512_raw",
      sexp(
        sexp(al_sym("mp"), al_sym("i64")),
        sexp(al_sym("mlen"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64")),
        sexp(al_sym("olen"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("iv"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("olen"), int64_t{48}),
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_sha384_iv")),
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_sha512_iv"))
              )
            )
          ),
          sexp(al_sym("scr"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{320})),
          sexp(al_sym("st"), al_sym("ptr"), al_sym("scr")),
          sexp(al_sym("blk"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("scr"), int64_t{64})),
          sexp(al_sym("nfull"), al_sym("i64"), sexp(al_sym("shr"), al_sym("mlen"), int64_t{7})),
          sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("and"), al_sym("mlen"), int64_t{127})),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(al_sym("memcpy"), al_sym("st"), al_sym("iv"), int64_t{64}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sha512_blocks",
          al_sym("st"),
          al_sym("mp"),
          al_sym("nfull")
        ),
        sexp(
          al_sym("memset"),
          al_sym("blk"),
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
          int64_t{256}
        ),
        sexp(
          al_sym("memcpy"),
          al_sym("blk"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), al_sym("mp"), sexp(al_sym("shl"), al_sym("nfull"), int64_t{7}))
          ),
          al_sym("rem")
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("blk"),
          al_sym("rem"),
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{128})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("nb"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("rem"), int64_t{112}),
                int64_t{2},
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("blk"),
            sexp(al_sym("-"), sexp(al_sym("shl"), al_sym("nb"), int64_t{7}), int64_t{16}),
            sexp(al_sym("bswap64"), sexp(al_sym("shr"), al_sym("mlen"), int64_t{61}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("blk"),
            sexp(al_sym("-"), sexp(al_sym("shl"), al_sym("nb"), int64_t{7}), int64_t{8}),
            sexp(al_sym("bswap64"), sexp(al_sym("shl"), al_sym("mlen"), int64_t{3}))
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sha512_blocks",
            al_sym("st"),
            sexp(al_sym("ptr->i64"), al_sym("blk")),
            al_sym("nb")
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("o"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("op")))),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("olen")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("o"),
              al_sym("i"),
              sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("st"), al_sym("i")))
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
          )
        ),
        sexp(
          al_sym("memset"),
          al_sym("scr"),
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
          int64_t{320}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sha512_str",
      sexp(sexp(al_sym("s"), al_sym("val")), sexp(al_sym("olen"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(
              al_sym("+"),
              int64_t{1},
              sexp(
                al_sym("shr"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
                  int64_t{8}
                ),
                int64_t{7}
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("olen"))),
            sexp(
              al_sym("os"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sha512_raw",
            sexp(al_sym("+"), al_sym("os"), int64_t{16}),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("os")), int64_t{8}),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
              int64_t{16}
            ),
            al_sym("olen")
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_sha512",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("tailcall"), "rt_w1d_sha512_str", al_sym("s"), int64_t{64})
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_sha384",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("tailcall"), "rt_w1d_sha512_str", al_sym("s"), int64_t{48})
    )
  );
}

/// Complete SHA-512 / SHA-384 routine list merged into `xa-air-rt-w1d-aead-routines`.
[[nodiscard]] AlVal xa_air_rt_w1d_sha512_routines() {
  return al_cons(xa_air_rt_w1d_sha512_block_routine(), xa_air_rt_w1d_sha512_drivers());
}

/// The cached ECC HW flag word and the field VM error string.
[[nodiscard]] AlVal xa_air_rt_w1d_ecc_data() {
  return sexp(
    sexp(
      al_sym("data"),
      "rt_d_ecc_hw_flags",
      "raw",
      sexp(
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0}
      )
    ),
    sexp(
      al_sym("data"),
      "rt_d_ecc_bad",
      "string",
      "i64-vec-ecc: invalid instruction, lane range or code range\n"
    )
  );
}

/// Portable 4 x 64-bit field arithmetic (part 1): 8-word schoolbook product and GF(2^255 - 19) fold/reduce.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ecc_arith_lo() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_prod",
      sexp(
        sexp(al_sym("tp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(true, al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tp"))),
          sexp(al_sym("a"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ap"))),
          sexp(al_sym("b"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("bp"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(al_sym("store"), al_sym("i64"), true, int64_t{0}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), true, int64_t{8}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), true, int64_t{16}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), true, int64_t{24}, int64_t{0}),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{32}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("bi"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("b"), al_sym("i"))
              ),
              sexp(al_sym("c"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("j"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("j"), int64_t{32}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("aj"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("a"), al_sym("j"))
                  ),
                  sexp(
                    al_sym("x"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), true, sexp(al_sym("+"), al_sym("i"), al_sym("j")))
                  ),
                  sexp(
                    al_sym("s"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("x"), sexp(al_sym("*"), al_sym("aj"), al_sym("bi")))
                  ),
                  sexp(al_sym("s2"), al_sym("i64"), sexp(al_sym("+"), al_sym("s"), al_sym("c")))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  true,
                  sexp(al_sym("+"), al_sym("i"), al_sym("j")),
                  al_sym("s2")
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("c"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("umulh"), al_sym("aj"), al_sym("bi")),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("select"),
                        sexp(al_sym("u<"), al_sym("s"), al_sym("x")),
                        int64_t{1},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("select"),
                        sexp(al_sym("u<"), al_sym("s2"), al_sym("s")),
                        int64_t{1},
                        int64_t{0}
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{8}))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              true,
              sexp(al_sym("+"), al_sym("i"), int64_t{32}),
              al_sym("c")
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_fold25519",
      sexp(sexp(al_sym("dp"), al_sym("i64")), sexp(al_sym("k"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
          sexp(al_sym("c"), al_sym("i64"), al_sym("k")),
          sexp(al_sym("r"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("r"), int64_t{2}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), int64_t{32}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("s"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("d"), al_sym("i")),
                      al_sym("c")
                    )
                  )
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("d"), al_sym("i"), al_sym("s")),
                sexp(
                  al_sym("set!"),
                  al_sym("c"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("s"), al_sym("c")),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
            )
          ),
          sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("*"), al_sym("c"), int64_t{38})),
          sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("+"), al_sym("r"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_unfold25519",
      sexp(sexp(al_sym("dp"), al_sym("i64")), sexp(al_sym("k"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
          sexp(al_sym("c"), al_sym("i64"), al_sym("k")),
          sexp(al_sym("r"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("r"), int64_t{2}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), int64_t{32}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("x"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("d"), al_sym("i"))
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("d"),
                  al_sym("i"),
                  sexp(al_sym("-"), al_sym("x"), al_sym("c"))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("c"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("x"), al_sym("c")),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
            )
          ),
          sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("*"), al_sym("c"), int64_t{38})),
          sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("+"), al_sym("r"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_red25519",
      sexp(sexp(al_sym("dp"), al_sym("i64")), sexp(al_sym("tp"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
          sexp(true, al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tp"))),
          sexp(al_sym("c"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{32}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("h"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), true, sexp(al_sym("+"), al_sym("i"), int64_t{32}))
              ),
              sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("load"), al_sym("i64"), true, al_sym("i"))),
              sexp(
                al_sym("s"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("x"), sexp(al_sym("*"), al_sym("h"), int64_t{38}))
              ),
              sexp(al_sym("s2"), al_sym("i64"), sexp(al_sym("+"), al_sym("s"), al_sym("c")))
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("d"), al_sym("i"), al_sym("s2")),
            sexp(
              al_sym("set!"),
              al_sym("c"),
              sexp(
                al_sym("+"),
                sexp(al_sym("umulh"), al_sym("h"), int64_t{38}),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("s"), al_sym("x")),
                    int64_t{1},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("s2"), al_sym("s")),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_fold25519",
          al_sym("dp"),
          sexp(al_sym("*"), al_sym("c"), int64_t{38})
        )
      )
    )
  );
}

/// Portable 4 x 64-bit field arithmetic (part 2): P-256 Montgomery reduction (m = t[i] since -p^-1 = 1 mod 2^64)
/// and portable add, sub, mul, sqr entrypoints.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ecc_arith_hi() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_pw",
      sexp(sexp(al_sym("i"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("select"),
          sexp(al_sym("=="), al_sym("i"), int64_t{0}),
          int64_t{-1},
          sexp(
            al_sym("select"),
            sexp(al_sym("=="), al_sym("i"), int64_t{1}),
            int64_t{4294967295LL},
            sexp(
              al_sym("select"),
              sexp(al_sym("=="), al_sym("i"), int64_t{2}),
              int64_t{0},
              int64_t{-4294967295LL}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_csubp",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("sp"), al_sym("i64")),
        sexp(al_sym("top"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
          sexp(al_sym("s"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("sp"))),
          sexp(al_sym("u"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{32})),
          sexp(al_sym("w"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{4}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("x"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  al_sym("s"),
                  sexp(al_sym("shl"), al_sym("i"), int64_t{3})
                )
              ),
              sexp(al_sym("pj"), al_sym("i64"), sexp(al_sym("call"), "rt_w1d_ecc_pw", al_sym("i"))),
              sexp(al_sym("y"), al_sym("i64"), sexp(al_sym("-"), al_sym("x"), al_sym("pj")))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("u"),
              sexp(al_sym("shl"), al_sym("i"), int64_t{3}),
              sexp(al_sym("-"), al_sym("y"), al_sym("w"))
            ),
            sexp(
              al_sym("set!"),
              al_sym("w"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("x"), al_sym("pj")),
                  int64_t{1},
                  int64_t{0}
                ),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("y"), al_sym("w")),
                  int64_t{1},
                  int64_t{0}
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("keep"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                int64_t{0},
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("top"), al_sym("w")),
                  int64_t{1},
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("j"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("j"), int64_t{32}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("x"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("s"), al_sym("j"))
                ),
                sexp(
                  al_sym("y"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("u"), al_sym("j"))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("d"),
                al_sym("j"),
                sexp(
                  al_sym("xor"),
                  al_sym("y"),
                  sexp(al_sym("and"), al_sym("keep"), sexp(al_sym("xor"), al_sym("x"), al_sym("y")))
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("u"), al_sym("j"), int64_t{0})
            ),
            sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{8}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_redp256",
      sexp(sexp(al_sym("dp"), al_sym("i64")), sexp(al_sym("tp"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(true, al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tp"))),
          sexp(al_sym("top"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{4}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), true, sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
              ),
              sexp(al_sym("c"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("j"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("j"), int64_t{4}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("pj"), al_sym("i64"), sexp(al_sym("call"), "rt_w1d_ecc_pw", al_sym("j"))),
                  sexp(
                    al_sym("o"),
                    al_sym("i64"),
                    sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("i"), al_sym("j")), int64_t{3})
                  ),
                  sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("load"), al_sym("i64"), true, al_sym("o"))),
                  sexp(
                    al_sym("s"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("x"), sexp(al_sym("*"), al_sym("m"), al_sym("pj")))
                  ),
                  sexp(al_sym("s2"), al_sym("i64"), sexp(al_sym("+"), al_sym("s"), al_sym("c")))
                ),
                sexp(al_sym("store"), al_sym("i64"), true, al_sym("o"), al_sym("s2")),
                sexp(
                  al_sym("set!"),
                  al_sym("c"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("umulh"), al_sym("m"), al_sym("pj")),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("select"),
                        sexp(al_sym("u<"), al_sym("s"), al_sym("x")),
                        int64_t{1},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("select"),
                        sexp(al_sym("u<"), al_sym("s2"), al_sym("s")),
                        int64_t{1},
                        int64_t{0}
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("k"),
                  al_sym("i64"),
                  sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("i"), int64_t{4}), int64_t{3})
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("k"), int64_t{64}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("s"),
                      al_sym("i64"),
                      sexp(al_sym("+"), sexp(al_sym("load"), al_sym("i64"), true, al_sym("k")), al_sym("c"))
                    )
                  ),
                  sexp(al_sym("store"), al_sym("i64"), true, al_sym("k"), al_sym("s")),
                  sexp(
                    al_sym("set!"),
                    al_sym("c"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("u<"), al_sym("s"), al_sym("c")),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
              )
            ),
            sexp(al_sym("set!"), al_sym("top"), sexp(al_sym("+"), al_sym("top"), al_sym("c")))
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_csubp",
          al_sym("dp"),
          sexp(al_sym("+"), al_sym("tp"), int64_t{32}),
          al_sym("top")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_add",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("f"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
          sexp(al_sym("a"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ap"))),
          sexp(al_sym("b"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("bp"))),
          sexp(al_sym("c"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{32}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("x"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("a"), al_sym("i"))
              ),
              sexp(
                al_sym("s"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("x"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("b"), al_sym("i"))
                )
              ),
              sexp(al_sym("s2"), al_sym("i64"), sexp(al_sym("+"), al_sym("s"), al_sym("c")))
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("d"), al_sym("i"), al_sym("s2")),
            sexp(
              al_sym("set!"),
              al_sym("c"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("s"), al_sym("x")),
                  int64_t{1},
                  int64_t{0}
                ),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("s2"), al_sym("s")),
                  int64_t{1},
                  int64_t{0}
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("f"), int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_fold25519",
            al_sym("dp"),
            sexp(al_sym("*"), al_sym("c"), int64_t{38})
          ),
          sexp(al_sym("call-void"), "rt_w1d_ecc_csubp", al_sym("dp"), al_sym("dp"), al_sym("c"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_sub",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("f"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
          sexp(al_sym("a"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ap"))),
          sexp(al_sym("b"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("bp"))),
          sexp(al_sym("w"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{32}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("x"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("a"), al_sym("i"))
              ),
              sexp(
                al_sym("y"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("b"), al_sym("i"))
              ),
              sexp(al_sym("z"), al_sym("i64"), sexp(al_sym("-"), al_sym("x"), al_sym("y")))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("d"),
              al_sym("i"),
              sexp(al_sym("-"), al_sym("z"), al_sym("w"))
            ),
            sexp(
              al_sym("set!"),
              al_sym("w"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("x"), al_sym("y")),
                  int64_t{1},
                  int64_t{0}
                ),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("z"), al_sym("w")),
                  int64_t{1},
                  int64_t{0}
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("f"), int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_unfold25519",
            al_sym("dp"),
            sexp(al_sym("*"), al_sym("w"), int64_t{38})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("m"), al_sym("i64"), sexp(al_sym("-"), int64_t{0}, al_sym("w"))),
              sexp(al_sym("c"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("j"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("j"), int64_t{4}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("x"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      al_sym("d"),
                      sexp(al_sym("shl"), al_sym("j"), int64_t{3})
                    )
                  ),
                  sexp(
                    al_sym("s"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      al_sym("x"),
                      sexp(al_sym("and"), al_sym("m"), sexp(al_sym("call"), "rt_w1d_ecc_pw", al_sym("j")))
                    )
                  ),
                  sexp(al_sym("s2"), al_sym("i64"), sexp(al_sym("+"), al_sym("s"), al_sym("c")))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("d"),
                  sexp(al_sym("shl"), al_sym("j"), int64_t{3}),
                  al_sym("s2")
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("c"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("u<"), al_sym("s"), al_sym("x")),
                      int64_t{1},
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("u<"), al_sym("s2"), al_sym("s")),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_mul",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("f"), al_sym("i64")),
        sexp(al_sym("tp"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("call-void"), "rt_w1d_ecc_prod", al_sym("tp"), al_sym("ap"), al_sym("bp")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("f"), int64_t{0}),
        sexp(al_sym("call-void"), "rt_w1d_ecc_red25519", al_sym("dp"), al_sym("tp")),
        sexp(al_sym("call-void"), "rt_w1d_ecc_redp256", al_sym("dp"), al_sym("tp"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_sqr",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("f"), al_sym("i64")),
        sexp(al_sym("tp"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("src"), al_sym("i64"), al_sym("ap")),
          sexp(al_sym("k"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("k"), al_sym("n")),
          sexp(al_sym("call-void"), "rt_w1d_ecc_prod", al_sym("tp"), al_sym("src"), al_sym("src")),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("f"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_w1d_ecc_red25519", al_sym("dp"), al_sym("tp")),
            sexp(al_sym("call-void"), "rt_w1d_ecc_redp256", al_sym("dp"), al_sym("tp"))
          ),
          sexp(al_sym("set!"), al_sym("src"), al_sym("dp")),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
        )
      )
    )
  );
}

/// Slot moves and conversions of the field VM: masked swap / move / table scan, limb packing and canonical unpacking.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ecc_moves() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_cswap",
      sexp(
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("m"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("a"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ap"))),
          sexp(al_sym("b"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("bp"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("shl"), al_sym("i"), int64_t{3})),
              sexp(
                al_sym("x"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("a"), al_sym("o"))
              ),
              sexp(
                al_sym("y"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("b"), al_sym("o"))
              ),
              sexp(
                al_sym("z"),
                al_sym("i64"),
                sexp(al_sym("and"), al_sym("m"), sexp(al_sym("xor"), al_sym("x"), al_sym("y")))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("a"),
              al_sym("o"),
              sexp(al_sym("xor"), al_sym("x"), al_sym("z"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("b"),
              al_sym("o"),
              sexp(al_sym("xor"), al_sym("y"), al_sym("z"))
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_cmov",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("m"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
          sexp(al_sym("a"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ap"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("shl"), al_sym("i"), int64_t{3})),
              sexp(
                al_sym("x"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("d"), al_sym("o"))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("d"),
              al_sym("o"),
              sexp(
                al_sym("xor"),
                al_sym("x"),
                sexp(
                  al_sym("and"),
                  al_sym("m"),
                  sexp(
                    al_sym("xor"),
                    al_sym("x"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("a"), al_sym("o"))
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_lookup",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("tp"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("e"), al_sym("i64")),
        sexp(al_sym("k"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
          sexp(al_sym("j"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("j"), al_sym("n")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("d"),
            sexp(al_sym("shl"), al_sym("j"), int64_t{3}),
            int64_t{0}
          ),
          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("e")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("xor"), al_sym("i"), al_sym("k"))),
                sexp(
                  al_sym("m"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(
                      al_sym("shr"),
                      sexp(al_sym("or"), al_sym("x"), sexp(al_sym("-"), int64_t{0}, al_sym("x"))),
                      int64_t{63}
                    ),
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("a"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      al_sym("tp"),
                      sexp(al_sym("shl"), sexp(al_sym("*"), al_sym("i"), al_sym("n")), int64_t{3})
                    )
                  )
                ),
                sexp(al_sym("q"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("q"), al_sym("n")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("shl"), al_sym("q"), int64_t{3})),
                    sexp(
                      al_sym("v"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("d"), al_sym("o"))
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("d"),
                    al_sym("o"),
                    sexp(
                      al_sym("xor"),
                      al_sym("v"),
                      sexp(
                        al_sym("and"),
                        al_sym("m"),
                        sexp(
                          al_sym("xor"),
                          al_sym("v"),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("a"), al_sym("o"))
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("+"), al_sym("q"), int64_t{1}))
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_pack",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("f"), al_sym("i64")),
        sexp(al_sym("tp"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
          sexp(al_sym("a"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ap"))),
          sexp(al_sym("w"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tp"))),
          sexp(al_sym("r"), al_sym("i64"), sexp(al_sym("+"), int64_t{51}, al_sym("f"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("w"), int64_t{0}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("w"), int64_t{8}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("w"), int64_t{16}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("w"), int64_t{24}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("w"), int64_t{32}, int64_t{0}),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{5}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("x"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    al_sym("a"),
                    sexp(al_sym("shl"), al_sym("i"), int64_t{3})
                  ),
                  int64_t{4503599627370495LL}
                )
              ),
              sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("*"), al_sym("i"), al_sym("r"))),
              sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("and"), al_sym("s"), int64_t{63})),
              sexp(
                al_sym("k"),
                al_sym("i64"),
                sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("s"), int64_t{6}), int64_t{3})
              ),
              sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("shl"), al_sym("x"), al_sym("o"))),
              sexp(
                al_sym("hi"),
                al_sym("i64"),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("shr"), al_sym("x"), int64_t{1}),
                  sexp(al_sym("-"), int64_t{63}, al_sym("o"))
                )
              ),
              sexp(
                al_sym("y"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("w"), al_sym("k"))
              ),
              sexp(al_sym("s1"), al_sym("i64"), sexp(al_sym("+"), al_sym("y"), al_sym("lo"))),
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("hi"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("s1"), al_sym("y")),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("q"), al_sym("i64"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("w"), al_sym("k"), al_sym("s1")),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("q"), int64_t{40}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("z"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("w"), al_sym("q")),
                      al_sym("c")
                    )
                  )
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("w"), al_sym("q"), al_sym("z")),
                sexp(
                  al_sym("set!"),
                  al_sym("c"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("z"), al_sym("c")),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("+"), al_sym("q"), int64_t{8}))
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("f"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("h"),
                al_sym("i64"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("w"), int64_t{24}),
                    int64_t{63}
                  ),
                  sexp(
                    al_sym("shl"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("w"), int64_t{32}),
                    int64_t{1}
                  )
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("w"),
              int64_t{24},
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("w"), int64_t{24}),
                int64_t{9223372036854775807LL}
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_ecc_fold25519",
              al_sym("tp"),
              sexp(al_sym("*"), al_sym("h"), int64_t{19})
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("h"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("w"), int64_t{32})
              ),
              sexp(al_sym("c"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("j"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("j"), int64_t{4}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("pj"), al_sym("i64"), sexp(al_sym("call"), "rt_w1d_ecc_pw", al_sym("j"))),
                  sexp(
                    al_sym("x"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      al_sym("w"),
                      sexp(al_sym("shl"), al_sym("j"), int64_t{3})
                    )
                  ),
                  sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("*"), al_sym("h"), al_sym("pj"))),
                  sexp(al_sym("y"), al_sym("i64"), sexp(al_sym("-"), al_sym("x"), al_sym("lo")))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("w"),
                  sexp(al_sym("shl"), al_sym("j"), int64_t{3}),
                  sexp(al_sym("-"), al_sym("y"), al_sym("c"))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("c"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("umulh"), al_sym("h"), al_sym("pj")),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("select"),
                        sexp(al_sym("u<"), al_sym("x"), al_sym("lo")),
                        int64_t{1},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("select"),
                        sexp(al_sym("u<"), al_sym("y"), al_sym("c")),
                        int64_t{1},
                        int64_t{0}
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_ecc_csubp",
              al_sym("tp"),
              al_sym("tp"),
              sexp(al_sym("-"), al_sym("h"), al_sym("c"))
            )
          )
        ),
        sexp(al_sym("memcpy"), al_sym("d"), al_sym("w"), int64_t{32}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("w"), int64_t{32}, int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_unpack",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("f"), al_sym("i64")),
        sexp(al_sym("tp"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("d"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
          sexp(al_sym("w"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tp")))
        ),
        sexp(al_sym("memcpy"), al_sym("w"), sexp(al_sym("i64->ptr"), al_sym("ap")), int64_t{32}),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("f"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("h"),
                al_sym("i64"),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("w"), int64_t{24}),
                  int64_t{63}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("w"),
              int64_t{24},
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("w"), int64_t{24}),
                int64_t{9223372036854775807LL}
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_ecc_fold25519",
              al_sym("tp"),
              sexp(al_sym("*"), al_sym("h"), int64_t{19})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("v0"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("w"), int64_t{0})
                ),
                sexp(
                  al_sym("v1"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("w"), int64_t{8})
                ),
                sexp(
                  al_sym("v2"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("w"), int64_t{16})
                ),
                sexp(
                  al_sym("v3"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("w"), int64_t{24})
                ),
                sexp(al_sym("s0"), al_sym("i64"), sexp(al_sym("+"), al_sym("v0"), int64_t{19})),
                sexp(
                  al_sym("c0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("s0"), al_sym("v0")),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(al_sym("s1"), al_sym("i64"), sexp(al_sym("+"), al_sym("v1"), al_sym("c0"))),
                sexp(
                  al_sym("c1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("s1"), al_sym("v1")),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(al_sym("s2"), al_sym("i64"), sexp(al_sym("+"), al_sym("v2"), al_sym("c1"))),
                sexp(
                  al_sym("c2"),
                  al_sym("i64"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("s2"), al_sym("v2")),
                    int64_t{1},
                    int64_t{0}
                  )
                ),
                sexp(al_sym("s3"), al_sym("i64"), sexp(al_sym("+"), al_sym("v3"), al_sym("c2"))),
                sexp(
                  al_sym("m"),
                  al_sym("i64"),
                  sexp(al_sym("-"), int64_t{0}, sexp(al_sym("shr"), al_sym("s3"), int64_t{63}))
                ),
                sexp(
                  al_sym("x0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("xor"),
                    al_sym("v0"),
                    sexp(al_sym("and"), al_sym("m"), sexp(al_sym("xor"), al_sym("v0"), al_sym("s0")))
                  )
                ),
                sexp(
                  al_sym("x1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("xor"),
                    al_sym("v1"),
                    sexp(al_sym("and"), al_sym("m"), sexp(al_sym("xor"), al_sym("v1"), al_sym("s1")))
                  )
                ),
                sexp(
                  al_sym("x2"),
                  al_sym("i64"),
                  sexp(
                    al_sym("xor"),
                    al_sym("v2"),
                    sexp(al_sym("and"), al_sym("m"), sexp(al_sym("xor"), al_sym("v2"), al_sym("s2")))
                  )
                ),
                sexp(
                  al_sym("x3"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("xor"),
                      al_sym("v3"),
                      sexp(al_sym("and"), al_sym("m"), sexp(al_sym("xor"), al_sym("v3"), al_sym("s3")))
                    ),
                    int64_t{9223372036854775807LL}
                  )
                ),
                sexp(al_sym("k"), al_sym("i64"), int64_t{2251799813685247LL})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("d"),
                int64_t{0},
                sexp(al_sym("and"), al_sym("x0"), al_sym("k"))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("d"),
                int64_t{8},
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shr"), al_sym("x0"), int64_t{51}),
                    sexp(al_sym("shl"), al_sym("x1"), int64_t{13})
                  ),
                  al_sym("k")
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("d"),
                int64_t{16},
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shr"), al_sym("x1"), int64_t{38}),
                    sexp(al_sym("shl"), al_sym("x2"), int64_t{26})
                  ),
                  al_sym("k")
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("d"),
                int64_t{24},
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shr"), al_sym("x2"), int64_t{25}),
                    sexp(al_sym("shl"), al_sym("x3"), int64_t{39})
                  ),
                  al_sym("k")
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("d"),
                int64_t{32},
                sexp(al_sym("shr"), al_sym("x3"), int64_t{12})
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("v0"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("w"), int64_t{0})
              ),
              sexp(
                al_sym("v1"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("w"), int64_t{8})
              ),
              sexp(
                al_sym("v2"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("w"), int64_t{16})
              ),
              sexp(
                al_sym("v3"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("w"), int64_t{24})
              ),
              sexp(al_sym("k"), al_sym("i64"), int64_t{4503599627370495LL})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("d"),
              int64_t{0},
              sexp(al_sym("and"), al_sym("v0"), al_sym("k"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("d"),
              int64_t{8},
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shr"), al_sym("v0"), int64_t{52}),
                  sexp(al_sym("shl"), al_sym("v1"), int64_t{12})
                ),
                al_sym("k")
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("d"),
              int64_t{16},
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shr"), al_sym("v1"), int64_t{40}),
                  sexp(al_sym("shl"), al_sym("v2"), int64_t{24})
                ),
                al_sym("k")
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("d"),
              int64_t{24},
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shr"), al_sym("v2"), int64_t{28}),
                  sexp(al_sym("shl"), al_sym("v3"), int64_t{36})
                ),
                al_sym("k")
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("d"),
              int64_t{32},
              sexp(al_sym("shr"), al_sym("v3"), int64_t{16})
            )
          )
        )
      )
    )
  );
}

/// Field VM HW flag cache and non-arithmetic op dispatcher (ops 4..11).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ecc_vm_ops() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_hw_flags",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_ecc_hw_flags"))
            )
          ),
          sexp(
            al_sym("f"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("f"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("f"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("v"), al_sym("i64"), sexp(al_sym("call"), "rt_ecc_hw_probe", int64_t{0}))),
          sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{0}, al_sym("v")),
          sexp(al_sym("ret"), al_sym("v"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_ok",
      sexp(
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("cl"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("op"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{31})),
          sexp(
            al_sym("d"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{6}), int64_t{8191})
          ),
          sexp(
            al_sym("a"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{19}), int64_t{65535})
          ),
          sexp(
            al_sym("b"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{35}), int64_t{8191})
          ),
          sexp(
            al_sym("c0"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{48}), int64_t{255})
          ),
          sexp(al_sym("e"), al_sym("i64"), sexp(al_sym("shr"), al_sym("w"), int64_t{56})),
          sexp(
            al_sym("cn"),
            al_sym("i64"),
            sexp(
              al_sym("shl"),
              sexp(
                al_sym("+"),
                al_sym("c0"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("=="), al_sym("c0"), int64_t{0}),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              int64_t{2}
            )
          ),
          sexp(
            al_sym("dn"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(al_sym("=="), al_sym("op"), int64_t{4}),
              int64_t{1},
              sexp(
                al_sym("select"),
                sexp(al_sym("=="), al_sym("op"), int64_t{7}),
                int64_t{5},
                sexp(
                  al_sym("select"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("op"), int64_t{5}),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("op"), int64_t{8}),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("=="), al_sym("op"), int64_t{9}),
                        sexp(al_sym("=="), al_sym("op"), int64_t{10})
                      )
                    )
                  ),
                  al_sym("cn"),
                  int64_t{4}
                )
              )
            )
          ),
          sexp(
            al_sym("an"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("op"), int64_t{4}),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("op"), int64_t{5}),
                  sexp(al_sym("=="), al_sym("op"), int64_t{10})
                )
              ),
              al_sym("cn"),
              sexp(
                al_sym("select"),
                sexp(al_sym("=="), al_sym("op"), int64_t{6}),
                int64_t{5},
                int64_t{4}
              )
            )
          ),
          sexp(
            al_sym("bn"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(al_sym("=="), al_sym("op"), int64_t{4}),
              al_sym("cn"),
              sexp(
                al_sym("select"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("op"), int64_t{5}),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("op"), int64_t{9}),
                    sexp(al_sym("=="), al_sym("op"), int64_t{11})
                  )
                ),
                int64_t{1},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("cv"),
            al_sym("i64"),
            sexp(
              al_sym("shl"),
              sexp(
                al_sym("+"),
                al_sym("a"),
                sexp(
                  al_sym("*"),
                  sexp(al_sym("shr"), al_sym("cn"), int64_t{2}),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("=="), al_sym("op"), int64_t{9}),
                    al_sym("e"),
                    int64_t{1}
                  )
                )
              ),
              int64_t{5}
            )
          ),
          sexp(
            al_sym("aok"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("op"), int64_t{8}),
                sexp(al_sym("=="), al_sym("op"), int64_t{9})
              ),
              sexp(
                al_sym("select"),
                sexp(al_sym("u<="), al_sym("cv"), al_sym("cl")),
                int64_t{1},
                int64_t{0}
              ),
              sexp(
                al_sym("select"),
                sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("a"), al_sym("an")), al_sym("n")),
                int64_t{1},
                int64_t{0}
              )
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("select"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u<"), al_sym("op"), int64_t{12}),
                sexp(al_sym("u>="), al_sym("op"), int64_t{4})
              ),
              int64_t{1},
              int64_t{0}
            ),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("select"),
                sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("d"), al_sym("dn")), al_sym("n")),
                int64_t{1},
                int64_t{0}
              ),
              sexp(
                al_sym("and"),
                al_sym("aok"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("b"), al_sym("bn")), al_sym("n")),
                  int64_t{1},
                  int64_t{0}
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Portable point-doubling and mixed-addition fallbacks for `pdbl` (op 12) and `pmadd` (op 13).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ecc_pt_sw() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_p256_dbl_sw",
      sexp(sexp(al_sym("pp"), al_sym("i64")), sexp(al_sym("cnt"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{288})),
          sexp(al_sym("t0"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("st"))),
          sexp(al_sym("t1"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), int64_t{32})),
          sexp(al_sym("t2"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), int64_t{64})),
          sexp(al_sym("t3"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), int64_t{96})),
          sexp(al_sym("t4"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), int64_t{128})),
          sexp(al_sym("t5"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), int64_t{160})),
          sexp(al_sym("t6"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), int64_t{192})),
          sexp(al_sym("tp"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), int64_t{224})),
          sexp(al_sym("px"), al_sym("i64"), al_sym("pp")),
          sexp(al_sym("py"), al_sym("i64"), sexp(al_sym("+"), al_sym("pp"), int64_t{32})),
          sexp(al_sym("pz"), al_sym("i64"), sexp(al_sym("+"), al_sym("pp"), int64_t{64})),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_sqr",
            al_sym("t0"),
            al_sym("pz"),
            int64_t{1},
            int64_t{1},
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_sqr",
            al_sym("t1"),
            al_sym("py"),
            int64_t{1},
            int64_t{1},
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_mul",
            al_sym("t2"),
            al_sym("px"),
            al_sym("t1"),
            int64_t{1},
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_sub",
            al_sym("t3"),
            al_sym("px"),
            al_sym("t0"),
            int64_t{1}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_add",
            al_sym("t4"),
            al_sym("px"),
            al_sym("t0"),
            int64_t{1}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_mul",
            al_sym("t3"),
            al_sym("t3"),
            al_sym("t4"),
            int64_t{1},
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_add",
            al_sym("t4"),
            al_sym("t3"),
            al_sym("t3"),
            int64_t{1}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_add",
            al_sym("t3"),
            al_sym("t4"),
            al_sym("t3"),
            int64_t{1}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_add",
            al_sym("t4"),
            al_sym("t2"),
            al_sym("t2"),
            int64_t{1}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_add",
            al_sym("t4"),
            al_sym("t4"),
            al_sym("t4"),
            int64_t{1}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_add",
            al_sym("t5"),
            al_sym("t4"),
            al_sym("t4"),
            int64_t{1}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_sqr",
            al_sym("t6"),
            al_sym("t3"),
            int64_t{1},
            int64_t{1},
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_sub",
            al_sym("px"),
            al_sym("t6"),
            al_sym("t5"),
            int64_t{1}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_mul",
            al_sym("t5"),
            al_sym("py"),
            al_sym("pz"),
            int64_t{1},
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_add",
            al_sym("pz"),
            al_sym("t5"),
            al_sym("t5"),
            int64_t{1}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_sub",
            al_sym("t5"),
            al_sym("t4"),
            al_sym("px"),
            int64_t{1}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_mul",
            al_sym("t5"),
            al_sym("t3"),
            al_sym("t5"),
            int64_t{1},
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_sqr",
            al_sym("t6"),
            al_sym("t1"),
            int64_t{1},
            int64_t{1},
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_add",
            al_sym("t6"),
            al_sym("t6"),
            al_sym("t6"),
            int64_t{1}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_add",
            al_sym("t6"),
            al_sym("t6"),
            al_sym("t6"),
            int64_t{1}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_add",
            al_sym("t6"),
            al_sym("t6"),
            al_sym("t6"),
            int64_t{1}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_sub",
            al_sym("py"),
            al_sym("t5"),
            al_sym("t6"),
            int64_t{1}
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("memset"), al_sym("st"), int64_t{0}, int64_t{288})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_p256_madd_sw",
      sexp(
        sexp(al_sym("pp"), al_sym("i64")),
        sexp(al_sym("qp"), al_sym("i64")),
        sexp(al_sym("neg"), al_sym("i64")),
        sexp(al_sym("out_r"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{352})),
          sexp(al_sym("t0"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("st"))),
          sexp(al_sym("t1"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), int64_t{32})),
          sexp(al_sym("t2"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), int64_t{64})),
          sexp(al_sym("t3"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), int64_t{96})),
          sexp(al_sym("t4"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), int64_t{128})),
          sexp(al_sym("t5"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), int64_t{160})),
          sexp(al_sym("t6"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), int64_t{192})),
          sexp(al_sym("qye"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), int64_t{224})),
          sexp(al_sym("z0"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), int64_t{256})),
          sexp(al_sym("tp"), al_sym("i64"), sexp(al_sym("+"), al_sym("t0"), int64_t{288})),
          sexp(al_sym("px"), al_sym("i64"), al_sym("pp")),
          sexp(al_sym("py"), al_sym("i64"), sexp(al_sym("+"), al_sym("pp"), int64_t{32})),
          sexp(al_sym("pz"), al_sym("i64"), sexp(al_sym("+"), al_sym("pp"), int64_t{64})),
          sexp(al_sym("qx"), al_sym("i64"), al_sym("qp")),
          sexp(al_sym("qy"), al_sym("i64"), sexp(al_sym("+"), al_sym("qp"), int64_t{32})),
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(al_sym("-"), int64_t{0}, sexp(al_sym("and"), al_sym("neg"), int64_t{1}))
          )
        ),
        sexp(al_sym("memset"), sexp(al_sym("i64->ptr"), al_sym("z0")), int64_t{0}, int64_t{32}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_sub",
          al_sym("t0"),
          al_sym("z0"),
          al_sym("qy"),
          int64_t{1}
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), al_sym("qye")),
          sexp(al_sym("i64->ptr"), al_sym("qy")),
          int64_t{32}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_cmov",
          al_sym("qye"),
          al_sym("t0"),
          int64_t{4},
          al_sym("m")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_sqr",
          al_sym("t0"),
          al_sym("pz"),
          int64_t{1},
          int64_t{1},
          al_sym("tp")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_mul",
          al_sym("t1"),
          al_sym("qx"),
          al_sym("t0"),
          int64_t{1},
          al_sym("tp")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_mul",
          al_sym("t2"),
          al_sym("pz"),
          al_sym("t0"),
          int64_t{1},
          al_sym("tp")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_mul",
          al_sym("t2"),
          al_sym("qye"),
          al_sym("t2"),
          int64_t{1},
          al_sym("tp")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_sub",
          al_sym("t0"),
          al_sym("t1"),
          al_sym("px"),
          int64_t{1}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_sub",
          al_sym("t1"),
          al_sym("t2"),
          al_sym("py"),
          int64_t{1}
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rnz"),
              al_sym("i64"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("t1")), int64_t{0}),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("t1")), int64_t{8})
                ),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("t1")), int64_t{16}),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("t1")), int64_t{24})
                )
              )
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_sqr",
            al_sym("t2"),
            al_sym("t0"),
            int64_t{1},
            int64_t{1},
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_mul",
            al_sym("t3"),
            al_sym("t0"),
            al_sym("t2"),
            int64_t{1},
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_mul",
            al_sym("t4"),
            al_sym("px"),
            al_sym("t2"),
            int64_t{1},
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_sqr",
            al_sym("t5"),
            al_sym("t1"),
            int64_t{1},
            int64_t{1},
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_sub",
            al_sym("t5"),
            al_sym("t5"),
            al_sym("t3"),
            int64_t{1}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_add",
            al_sym("t6"),
            al_sym("t4"),
            al_sym("t4"),
            int64_t{1}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_sub",
            al_sym("px"),
            al_sym("t5"),
            al_sym("t6"),
            int64_t{1}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_sub",
            al_sym("t5"),
            al_sym("t4"),
            al_sym("px"),
            int64_t{1}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_mul",
            al_sym("t5"),
            al_sym("t1"),
            al_sym("t5"),
            int64_t{1},
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_mul",
            al_sym("t6"),
            al_sym("py"),
            al_sym("t3"),
            int64_t{1},
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_sub",
            al_sym("py"),
            al_sym("t5"),
            al_sym("t6"),
            int64_t{1}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_mul",
            al_sym("pz"),
            al_sym("pz"),
            al_sym("t0"),
            int64_t{1},
            al_sym("tp")
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("znz"),
                al_sym("i64"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pz")), int64_t{0}),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pz")), int64_t{8})
                  ),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pz")), int64_t{16}),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pz")), int64_t{24})
                  )
                )
              ),
              sexp(
                al_sym("zz"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("or"), al_sym("znz"), sexp(al_sym("-"), int64_t{0}, al_sym("znz"))),
                    int64_t{63}
                  ),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("rz"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("or"), al_sym("rnz"), sexp(al_sym("-"), int64_t{0}, al_sym("rnz"))),
                    int64_t{63}
                  ),
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("out_r")),
              int64_t{0},
              sexp(al_sym("or"), al_sym("zz"), sexp(al_sym("shl"), al_sym("rz"), int64_t{1}))
            )
          )
        ),
        sexp(al_sym("memset"), al_sym("st"), int64_t{0}, int64_t{352})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_ed_dbl_sw",
      sexp(
        sexp(al_sym("pp"), al_sym("i64")),
        sexp(al_sym("cnt"), al_sym("i64")),
        sexp(al_sym("want_t"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{288})),
          sexp(al_sym("ta"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("st"))),
          sexp(al_sym("tb"), al_sym("i64"), sexp(al_sym("+"), al_sym("ta"), int64_t{32})),
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("+"), al_sym("ta"), int64_t{64})),
          sexp(al_sym("te"), al_sym("i64"), sexp(al_sym("+"), al_sym("ta"), int64_t{96})),
          sexp(al_sym("tf"), al_sym("i64"), sexp(al_sym("+"), al_sym("ta"), int64_t{128})),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("+"), al_sym("ta"), int64_t{160})),
          sexp(al_sym("th"), al_sym("i64"), sexp(al_sym("+"), al_sym("ta"), int64_t{192})),
          sexp(al_sym("tp"), al_sym("i64"), sexp(al_sym("+"), al_sym("ta"), int64_t{224})),
          sexp(al_sym("px"), al_sym("i64"), al_sym("pp")),
          sexp(al_sym("py"), al_sym("i64"), sexp(al_sym("+"), al_sym("pp"), int64_t{32})),
          sexp(al_sym("pz"), al_sym("i64"), sexp(al_sym("+"), al_sym("pp"), int64_t{64})),
          sexp(al_sym("pt"), al_sym("i64"), sexp(al_sym("+"), al_sym("pp"), int64_t{96})),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_sqr",
            al_sym("ta"),
            al_sym("px"),
            int64_t{1},
            int64_t{0},
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_sqr",
            al_sym("tb"),
            al_sym("py"),
            int64_t{1},
            int64_t{0},
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_sqr",
            al_sym("tc"),
            al_sym("pz"),
            int64_t{1},
            int64_t{0},
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_add",
            al_sym("tc"),
            al_sym("tc"),
            al_sym("tc"),
            int64_t{0}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_add",
            al_sym("th"),
            al_sym("ta"),
            al_sym("tb"),
            int64_t{0}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_add",
            al_sym("te"),
            al_sym("px"),
            al_sym("py"),
            int64_t{0}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_sqr",
            al_sym("te"),
            al_sym("te"),
            int64_t{1},
            int64_t{0},
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_sub",
            al_sym("te"),
            al_sym("th"),
            al_sym("te"),
            int64_t{0}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_sub",
            al_sym("tg"),
            al_sym("ta"),
            al_sym("tb"),
            int64_t{0}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_add",
            al_sym("tf"),
            al_sym("tc"),
            al_sym("tg"),
            int64_t{0}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_mul",
            al_sym("px"),
            al_sym("te"),
            al_sym("tf"),
            int64_t{0},
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_mul",
            al_sym("py"),
            al_sym("tg"),
            al_sym("th"),
            int64_t{0},
            al_sym("tp")
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_mul",
            al_sym("pz"),
            al_sym("tf"),
            al_sym("tg"),
            int64_t{0},
            al_sym("tp")
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("want_t"), int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_mul",
            al_sym("pt"),
            al_sym("te"),
            al_sym("th"),
            int64_t{0},
            al_sym("tp")
          )
        ),
        sexp(al_sym("memset"), al_sym("st"), int64_t{0}, int64_t{288})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_ed_add_sw",
      sexp(
        sexp(al_sym("pp"), al_sym("i64")),
        sexp(al_sym("qp"), al_sym("i64")),
        sexp(al_sym("neg"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{384})),
          sexp(al_sym("ta"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("st"))),
          sexp(al_sym("tb"), al_sym("i64"), sexp(al_sym("+"), al_sym("ta"), int64_t{32})),
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("+"), al_sym("ta"), int64_t{64})),
          sexp(al_sym("td"), al_sym("i64"), sexp(al_sym("+"), al_sym("ta"), int64_t{96})),
          sexp(al_sym("te"), al_sym("i64"), sexp(al_sym("+"), al_sym("ta"), int64_t{128})),
          sexp(al_sym("tf"), al_sym("i64"), sexp(al_sym("+"), al_sym("ta"), int64_t{160})),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("+"), al_sym("ta"), int64_t{192})),
          sexp(al_sym("th"), al_sym("i64"), sexp(al_sym("+"), al_sym("ta"), int64_t{224})),
          sexp(al_sym("q0"), al_sym("i64"), sexp(al_sym("+"), al_sym("ta"), int64_t{256})),
          sexp(al_sym("q1"), al_sym("i64"), sexp(al_sym("+"), al_sym("ta"), int64_t{288})),
          sexp(al_sym("tp"), al_sym("i64"), sexp(al_sym("+"), al_sym("ta"), int64_t{320})),
          sexp(al_sym("px"), al_sym("i64"), al_sym("pp")),
          sexp(al_sym("py"), al_sym("i64"), sexp(al_sym("+"), al_sym("pp"), int64_t{32})),
          sexp(al_sym("pz"), al_sym("i64"), sexp(al_sym("+"), al_sym("pp"), int64_t{64})),
          sexp(al_sym("pt"), al_sym("i64"), sexp(al_sym("+"), al_sym("pp"), int64_t{96})),
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(al_sym("-"), int64_t{0}, sexp(al_sym("and"), al_sym("neg"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), al_sym("q0")),
          sexp(al_sym("i64->ptr"), al_sym("qp")),
          int64_t{32}
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), al_sym("q1")),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("qp"), int64_t{32})),
          int64_t{32}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_cswap",
          al_sym("q0"),
          al_sym("q1"),
          int64_t{4},
          al_sym("m")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_sub",
          al_sym("ta"),
          al_sym("py"),
          al_sym("px"),
          int64_t{0}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_add",
          al_sym("tb"),
          al_sym("py"),
          al_sym("px"),
          int64_t{0}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_mul",
          al_sym("ta"),
          al_sym("ta"),
          al_sym("q1"),
          int64_t{0},
          al_sym("tp")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_mul",
          al_sym("tb"),
          al_sym("tb"),
          al_sym("q0"),
          int64_t{0},
          al_sym("tp")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{2}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("call-void"),
              "rt_w1d_ecc_mul",
              al_sym("tc"),
              al_sym("pt"),
              sexp(al_sym("+"), al_sym("qp"), int64_t{96}),
              int64_t{0},
              al_sym("tp")
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_ecc_mul",
              al_sym("td"),
              al_sym("pz"),
              sexp(al_sym("+"), al_sym("qp"), int64_t{64}),
              int64_t{0},
              al_sym("tp")
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("call-void"),
              "rt_w1d_ecc_mul",
              al_sym("tc"),
              al_sym("pt"),
              sexp(al_sym("+"), al_sym("qp"), int64_t{64}),
              int64_t{0},
              al_sym("tp")
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_ecc_add",
              al_sym("td"),
              al_sym("pz"),
              al_sym("pz"),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_sub",
          al_sym("te"),
          al_sym("tb"),
          al_sym("ta"),
          int64_t{0}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_add",
          al_sym("th"),
          al_sym("tb"),
          al_sym("ta"),
          int64_t{0}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_sub",
          al_sym("tf"),
          al_sym("td"),
          al_sym("tc"),
          int64_t{0}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_add",
          al_sym("tg"),
          al_sym("td"),
          al_sym("tc"),
          int64_t{0}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_cswap",
          al_sym("tf"),
          al_sym("tg"),
          int64_t{4},
          al_sym("m")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_mul",
          al_sym("px"),
          al_sym("te"),
          al_sym("tf"),
          int64_t{0},
          al_sym("tp")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_mul",
          al_sym("py"),
          al_sym("tg"),
          al_sym("th"),
          int64_t{0},
          al_sym("tp")
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_mul",
          al_sym("pz"),
          al_sym("tf"),
          al_sym("tg"),
          int64_t{0},
          al_sym("tp")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{1}), int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_mul",
            al_sym("pt"),
            al_sym("te"),
            al_sym("th"),
            int64_t{0},
            al_sym("tp")
          )
        ),
        sexp(al_sym("memset"), al_sym("st"), int64_t{0}, int64_t{384})
      )
    )
  );
}

/// Constant-time safegcd scalar inversion mod P-256 group order N (op 14).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ecc_inv() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_inv_n",
      sexp(sexp(al_sym("dp"), al_sym("i64")), sexp(al_sym("ap"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{400})),
          sexp(al_sym("fp"), al_sym("ptr"), al_sym("st")),
          sexp(al_sym("gp"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("st"), int64_t{80})),
          sexp(al_sym("dv"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("st"), int64_t{160})),
          sexp(al_sym("ev"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("st"), int64_t{240})),
          sexp(al_sym("mp"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("st"), int64_t{320})),
          sexp(al_sym("src"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ap"))),
          sexp(al_sym("dst"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
          sexp(al_sym("mask"), al_sym("i64"), int64_t{67108863}),
          sexp(al_sym("delta"), al_sym("i64"), int64_t{1}),
          sexp(al_sym("k"), al_sym("i64"), int64_t{0})
        ),
        sexp(al_sym("memset"), al_sym("st"), int64_t{0}, int64_t{400}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{0}, int64_t{6497617}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{8}, int64_t{41070783}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{16}, int64_t{32001851}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{24}, int64_t{45522014}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{32}, int64_t{62711546}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{40}, al_sym("mask")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{48}, al_sym("mask")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{56}, int64_t{1023}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{64}, int64_t{67043328}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{72}, int64_t{4194303}),
        sexp(al_sym("memcpy"), al_sym("fp"), al_sym("mp"), int64_t{80}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("ev"), int64_t{0}, int64_t{1}),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("j"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("j"), int64_t{5}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("w"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    al_sym("src"),
                    sexp(al_sym("shl"), al_sym("j"), int64_t{3})
                  )
                ),
                sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("shl"), al_sym("j"), int64_t{4}))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("gp"),
                al_sym("o"),
                sexp(al_sym("and"), al_sym("w"), al_sym("mask"))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("gp"),
                sexp(al_sym("+"), al_sym("o"), int64_t{8}),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{26}), al_sym("mask"))
              )
            ),
            sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("k"), int64_t{23}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("f0"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("fp"), int64_t{0})
              ),
              sexp(
                al_sym("g0"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("gp"), int64_t{0})
              ),
              sexp(al_sym("u"), al_sym("i64"), int64_t{1}),
              sexp(al_sym("v"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("q"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("r"), al_sym("i64"), int64_t{1}),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), int64_t{26}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("x"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("sar"), sexp(al_sym("-"), int64_t{0}, al_sym("delta")), int64_t{63}),
                      sexp(al_sym("-"), int64_t{0}, sexp(al_sym("and"), al_sym("g0"), int64_t{1}))
                    )
                  ),
                  sexp(
                    al_sym("nf"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      al_sym("f0"),
                      sexp(al_sym("and"), al_sym("x"), sexp(al_sym("xor"), al_sym("f0"), al_sym("g0")))
                    )
                  ),
                  sexp(
                    al_sym("ng"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      al_sym("g0"),
                      sexp(
                        al_sym("and"),
                        al_sym("x"),
                        sexp(al_sym("xor"), al_sym("g0"), sexp(al_sym("-"), int64_t{0}, al_sym("f0")))
                      )
                    )
                  ),
                  sexp(
                    al_sym("nu"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      al_sym("u"),
                      sexp(al_sym("and"), al_sym("x"), sexp(al_sym("xor"), al_sym("u"), al_sym("q")))
                    )
                  ),
                  sexp(
                    al_sym("nv"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      al_sym("v"),
                      sexp(al_sym("and"), al_sym("x"), sexp(al_sym("xor"), al_sym("v"), al_sym("r")))
                    )
                  ),
                  sexp(
                    al_sym("nq"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      al_sym("q"),
                      sexp(
                        al_sym("and"),
                        al_sym("x"),
                        sexp(al_sym("xor"), al_sym("q"), sexp(al_sym("-"), int64_t{0}, al_sym("u")))
                      )
                    )
                  ),
                  sexp(
                    al_sym("nr"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      al_sym("r"),
                      sexp(
                        al_sym("and"),
                        al_sym("x"),
                        sexp(al_sym("xor"), al_sym("r"), sexp(al_sym("-"), int64_t{0}, al_sym("v")))
                      )
                    )
                  ),
                  sexp(
                    al_sym("c"),
                    al_sym("i64"),
                    sexp(al_sym("-"), int64_t{0}, sexp(al_sym("and"), al_sym("ng"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("delta"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("xor"),
                      al_sym("delta"),
                      sexp(
                        al_sym("and"),
                        al_sym("x"),
                        sexp(al_sym("xor"), al_sym("delta"), sexp(al_sym("-"), int64_t{0}, al_sym("delta")))
                      )
                    ),
                    int64_t{2}
                  )
                ),
                sexp(al_sym("set!"), al_sym("f0"), al_sym("nf")),
                sexp(
                  al_sym("set!"),
                  al_sym("g0"),
                  sexp(
                    al_sym("sar"),
                    sexp(al_sym("+"), al_sym("ng"), sexp(al_sym("and"), al_sym("nf"), al_sym("c"))),
                    int64_t{1}
                  )
                ),
                sexp(al_sym("set!"), al_sym("u"), sexp(al_sym("shl"), al_sym("nu"), int64_t{1})),
                sexp(al_sym("set!"), al_sym("v"), sexp(al_sym("shl"), al_sym("nv"), int64_t{1})),
                sexp(
                  al_sym("set!"),
                  al_sym("q"),
                  sexp(al_sym("+"), al_sym("nq"), sexp(al_sym("and"), al_sym("nu"), al_sym("c")))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("r"),
                  sexp(al_sym("+"), al_sym("nr"), sexp(al_sym("and"), al_sym("nv"), al_sym("c")))
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("cf"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sar"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("*"),
                        al_sym("u"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("fp"), int64_t{0})
                      ),
                      sexp(
                        al_sym("*"),
                        al_sym("v"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("gp"), int64_t{0})
                      )
                    ),
                    int64_t{26}
                  )
                ),
                sexp(
                  al_sym("cg"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sar"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("*"),
                        al_sym("q"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("fp"), int64_t{0})
                      ),
                      sexp(
                        al_sym("*"),
                        al_sym("r"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("gp"), int64_t{0})
                      )
                    ),
                    int64_t{26}
                  )
                ),
                sexp(al_sym("j"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("j"), int64_t{9}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("shl"), al_sym("j"), int64_t{3})),
                    sexp(al_sym("o1"), al_sym("i64"), sexp(al_sym("+"), al_sym("o"), int64_t{8})),
                    sexp(
                      al_sym("fj"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("fp"), al_sym("o1"))
                    ),
                    sexp(
                      al_sym("gj"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("gp"), al_sym("o1"))
                    ),
                    sexp(
                      al_sym("af"),
                      al_sym("i64"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("*"), al_sym("u"), al_sym("fj")),
                          sexp(al_sym("*"), al_sym("v"), al_sym("gj"))
                        ),
                        al_sym("cf")
                      )
                    ),
                    sexp(
                      al_sym("ag"),
                      al_sym("i64"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("*"), al_sym("q"), al_sym("fj")),
                          sexp(al_sym("*"), al_sym("r"), al_sym("gj"))
                        ),
                        al_sym("cg")
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("fp"),
                    al_sym("o"),
                    sexp(al_sym("and"), al_sym("af"), al_sym("mask"))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("gp"),
                    al_sym("o"),
                    sexp(al_sym("and"), al_sym("ag"), al_sym("mask"))
                  ),
                  sexp(al_sym("set!"), al_sym("cf"), sexp(al_sym("sar"), al_sym("af"), int64_t{26})),
                  sexp(al_sym("set!"), al_sym("cg"), sexp(al_sym("sar"), al_sym("ag"), int64_t{26}))
                ),
                sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("fp"), int64_t{72}, al_sym("cf")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("gp"), int64_t{72}, al_sym("cg"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("sd"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sar"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("dv"), int64_t{72}),
                    int64_t{63}
                  )
                ),
                sexp(
                  al_sym("se"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sar"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("ev"), int64_t{72}),
                    int64_t{63}
                  )
                ),
                sexp(
                  al_sym("d0"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("dv"), int64_t{0})
                ),
                sexp(
                  al_sym("e0"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("ev"), int64_t{0})
                ),
                sexp(
                  al_sym("md0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("and"), al_sym("u"), al_sym("sd")),
                    sexp(al_sym("and"), al_sym("v"), al_sym("se"))
                  )
                ),
                sexp(
                  al_sym("me0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("and"), al_sym("q"), al_sym("sd")),
                    sexp(al_sym("and"), al_sym("r"), al_sym("se"))
                  )
                ),
                sexp(
                  al_sym("ud0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("*"), al_sym("u"), al_sym("d0")),
                    sexp(al_sym("*"), al_sym("v"), al_sym("e0"))
                  )
                ),
                sexp(
                  al_sym("qd0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("*"), al_sym("q"), al_sym("d0")),
                    sexp(al_sym("*"), al_sym("r"), al_sym("e0"))
                  )
                ),
                sexp(
                  al_sym("md"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    al_sym("md0"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("*"), int64_t{33506225}, sexp(al_sym("and"), al_sym("ud0"), al_sym("mask"))),
                        al_sym("md0")
                      ),
                      al_sym("mask")
                    )
                  )
                ),
                sexp(
                  al_sym("me"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    al_sym("me0"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("*"), int64_t{33506225}, sexp(al_sym("and"), al_sym("qd0"), al_sym("mask"))),
                        al_sym("me0")
                      ),
                      al_sym("mask")
                    )
                  )
                ),
                sexp(
                  al_sym("cd"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sar"),
                    sexp(al_sym("+"), al_sym("ud0"), sexp(al_sym("*"), al_sym("md"), int64_t{6497617})),
                    int64_t{26}
                  )
                ),
                sexp(
                  al_sym("ce"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sar"),
                    sexp(al_sym("+"), al_sym("qd0"), sexp(al_sym("*"), al_sym("me"), int64_t{6497617})),
                    int64_t{26}
                  )
                ),
                sexp(al_sym("j"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("j"), int64_t{9}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("shl"), al_sym("j"), int64_t{3})),
                    sexp(al_sym("o1"), al_sym("i64"), sexp(al_sym("+"), al_sym("o"), int64_t{8})),
                    sexp(
                      al_sym("dj"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("dv"), al_sym("o1"))
                    ),
                    sexp(
                      al_sym("ej"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("ev"), al_sym("o1"))
                    ),
                    sexp(
                      al_sym("mj"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), al_sym("o1"))
                    ),
                    sexp(
                      al_sym("ad"),
                      al_sym("i64"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("*"), al_sym("u"), al_sym("dj")),
                          sexp(al_sym("*"), al_sym("v"), al_sym("ej"))
                        ),
                        sexp(al_sym("+"), sexp(al_sym("*"), al_sym("md"), al_sym("mj")), al_sym("cd"))
                      )
                    ),
                    sexp(
                      al_sym("ae"),
                      al_sym("i64"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("*"), al_sym("q"), al_sym("dj")),
                          sexp(al_sym("*"), al_sym("r"), al_sym("ej"))
                        ),
                        sexp(al_sym("+"), sexp(al_sym("*"), al_sym("me"), al_sym("mj")), al_sym("ce"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("dv"),
                    al_sym("o"),
                    sexp(al_sym("and"), al_sym("ad"), al_sym("mask"))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("ev"),
                    al_sym("o"),
                    sexp(al_sym("and"), al_sym("ae"), al_sym("mask"))
                  ),
                  sexp(al_sym("set!"), al_sym("cd"), sexp(al_sym("sar"), al_sym("ad"), int64_t{26})),
                  sexp(al_sym("set!"), al_sym("ce"), sexp(al_sym("sar"), al_sym("ae"), int64_t{26}))
                ),
                sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("dv"), int64_t{72}, al_sym("cd")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ev"), int64_t{72}, al_sym("ce"))
            )
          ),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sf"),
              al_sym("i64"),
              sexp(
                al_sym("sar"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("fp"), int64_t{72}),
                int64_t{63}
              )
            ),
            sexp(al_sym("pass"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("pass"), int64_t{3}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("m"),
                  al_sym("i64"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("=="), al_sym("pass"), int64_t{1}),
                    al_sym("sf"),
                    sexp(
                      al_sym("sar"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("dv"), int64_t{72}),
                      int64_t{63}
                    )
                  )
                ),
                sexp(al_sym("c"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("j"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("j"), int64_t{10}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("shl"), al_sym("j"), int64_t{3})),
                    sexp(
                      al_sym("dj"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("dv"), al_sym("o"))
                    ),
                    sexp(
                      al_sym("tv"),
                      al_sym("i64"),
                      sexp(
                        al_sym("+"),
                        al_sym("c"),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("=="), al_sym("pass"), int64_t{1}),
                          sexp(al_sym("-"), sexp(al_sym("xor"), al_sym("dj"), al_sym("m")), al_sym("m")),
                          sexp(
                            al_sym("+"),
                            al_sym("dj"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), al_sym("o")),
                              al_sym("m")
                            )
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("dv"),
                    al_sym("o"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("=="), al_sym("j"), int64_t{9}),
                      al_sym("tv"),
                      sexp(al_sym("and"), al_sym("tv"), al_sym("mask"))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("sar"), al_sym("tv"), int64_t{26}))
                ),
                sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
              )
            ),
            sexp(al_sym("set!"), al_sym("pass"), sexp(al_sym("+"), al_sym("pass"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("j"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("j"), int64_t{5}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("shl"), al_sym("j"), int64_t{4}))),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("dst"),
                sexp(al_sym("shl"), al_sym("j"), int64_t{3}),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("dv"), al_sym("o")),
                  sexp(
                    al_sym("shl"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      al_sym("dv"),
                      sexp(al_sym("+"), al_sym("o"), int64_t{8})
                    ),
                    int64_t{26}
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
          )
        ),
        sexp(al_sym("memset"), al_sym("st"), int64_t{0}, int64_t{400})
      )
    )
  );
}

/// Public-data binary extended GCD mod P-256 order N (op 14, f = 0; verify only).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ecc_inv_pub() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_halve_n",
      sexp(sexp(al_sym("p"), al_sym("ptr"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("x0"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{0})
          ),
          sexp(
            al_sym("x1"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{8})
          ),
          sexp(
            al_sym("x2"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{16})
          ),
          sexp(
            al_sym("x3"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{24})
          ),
          sexp(al_sym("odd"), al_sym("i64"), sexp(al_sym("and"), al_sym("x0"), int64_t{1})),
          sexp(
            al_sym("r0"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shr"), al_sym("x0"), int64_t{1}),
              sexp(al_sym("shl"), al_sym("x1"), int64_t{63})
            )
          ),
          sexp(
            al_sym("r1"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shr"), al_sym("x1"), int64_t{1}),
              sexp(al_sym("shl"), al_sym("x2"), int64_t{63})
            )
          ),
          sexp(
            al_sym("r2"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shr"), al_sym("x2"), int64_t{1}),
              sexp(al_sym("shl"), al_sym("x3"), int64_t{63})
            )
          ),
          sexp(al_sym("r3"), al_sym("i64"), sexp(al_sym("shr"), al_sym("x3"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("odd"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("t0"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("r0"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shl"), int64_t{2044519777}, int64_t{32}),
                    int64_t{2117178025}
                  )
                )
              ),
              sexp(
                al_sym("c0"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("t0"), al_sym("r0")),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("t1a"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("r1"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shl"), int64_t{3732110678LL}, int64_t{32}),
                    int64_t{3549155138LL}
                  )
                )
              ),
              sexp(al_sym("t1"), al_sym("i64"), sexp(al_sym("+"), al_sym("t1a"), al_sym("c0"))),
              sexp(
                al_sym("c1"),
                al_sym("i64"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("t1a"), al_sym("r1")),
                    int64_t{1},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("t1"), al_sym("c0")),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("t2a"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("r2"), sexp(al_sym("shr"), int64_t{-1}, int64_t{1}))
              ),
              sexp(al_sym("t2"), al_sym("i64"), sexp(al_sym("+"), al_sym("t2a"), al_sym("c1"))),
              sexp(
                al_sym("c2"),
                al_sym("i64"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("t2a"), al_sym("r2")),
                    int64_t{1},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("t2"), al_sym("c1")),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("r0"), al_sym("t0")),
            sexp(al_sym("set!"), al_sym("r1"), al_sym("t1")),
            sexp(al_sym("set!"), al_sym("r2"), al_sym("t2")),
            sexp(
              al_sym("set!"),
              al_sym("r3"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  al_sym("r3"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shl"), int64_t{2147483647}, int64_t{32}),
                    int64_t{2147483648LL}
                  )
                ),
                al_sym("c2")
              )
            )
          )
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{0}, al_sym("r0")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{8}, al_sym("r1")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{16}, al_sym("r2")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{24}, al_sym("r3"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_sub_n",
      sexp(sexp(al_sym("a"), al_sym("ptr")), sexp(al_sym("b"), al_sym("ptr"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("a0"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{0})
          ),
          sexp(
            al_sym("a1"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{8})
          ),
          sexp(
            al_sym("a2"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{16})
          ),
          sexp(
            al_sym("a3"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{24})
          ),
          sexp(
            al_sym("b0"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("b"), int64_t{0})
          ),
          sexp(
            al_sym("b1"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("b"), int64_t{8})
          ),
          sexp(
            al_sym("b2"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("b"), int64_t{16})
          ),
          sexp(
            al_sym("b3"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("b"), int64_t{24})
          ),
          sexp(
            al_sym("e0"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(al_sym("u<"), al_sym("a0"), al_sym("b0")),
              int64_t{1},
              int64_t{0}
            )
          ),
          sexp(al_sym("r0"), al_sym("i64"), sexp(al_sym("-"), al_sym("a0"), al_sym("b0"))),
          sexp(al_sym("r1a"), al_sym("i64"), sexp(al_sym("-"), al_sym("a1"), al_sym("b1"))),
          sexp(
            al_sym("e1"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("select"),
                sexp(al_sym("u<"), al_sym("a1"), al_sym("b1")),
                int64_t{1},
                int64_t{0}
              ),
              sexp(
                al_sym("select"),
                sexp(al_sym("u<"), al_sym("r1a"), al_sym("e0")),
                int64_t{1},
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("r1"), al_sym("i64"), sexp(al_sym("-"), al_sym("r1a"), al_sym("e0"))),
          sexp(al_sym("r2a"), al_sym("i64"), sexp(al_sym("-"), al_sym("a2"), al_sym("b2"))),
          sexp(
            al_sym("e2"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("select"),
                sexp(al_sym("u<"), al_sym("a2"), al_sym("b2")),
                int64_t{1},
                int64_t{0}
              ),
              sexp(
                al_sym("select"),
                sexp(al_sym("u<"), al_sym("r2a"), al_sym("e1")),
                int64_t{1},
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("r2"), al_sym("i64"), sexp(al_sym("-"), al_sym("r2a"), al_sym("e1"))),
          sexp(al_sym("r3a"), al_sym("i64"), sexp(al_sym("-"), al_sym("a3"), al_sym("b3"))),
          sexp(
            al_sym("e3"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("select"),
                sexp(al_sym("u<"), al_sym("a3"), al_sym("b3")),
                int64_t{1},
                int64_t{0}
              ),
              sexp(
                al_sym("select"),
                sexp(al_sym("u<"), al_sym("r3a"), al_sym("e2")),
                int64_t{1},
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("r3"), al_sym("i64"), sexp(al_sym("-"), al_sym("r3a"), al_sym("e2")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("e3"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("t0"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("r0"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shl"), int64_t{4089039554LL}, int64_t{32}),
                    int64_t{4234356049LL}
                  )
                )
              ),
              sexp(
                al_sym("c0"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("u<"), al_sym("t0"), al_sym("r0")),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("t1a"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("r1"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shl"), int64_t{3169254061LL}, int64_t{32}),
                    int64_t{2803342980LL}
                  )
                )
              ),
              sexp(al_sym("t1"), al_sym("i64"), sexp(al_sym("+"), al_sym("t1a"), al_sym("c0"))),
              sexp(
                al_sym("c1"),
                al_sym("i64"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("t1a"), al_sym("r1")),
                    int64_t{1},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("t1"), al_sym("c0")),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("t2a"), al_sym("i64"), sexp(al_sym("+"), al_sym("r2"), int64_t{-1})),
              sexp(al_sym("t2"), al_sym("i64"), sexp(al_sym("+"), al_sym("t2a"), al_sym("c1"))),
              sexp(
                al_sym("c2"),
                al_sym("i64"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("t2a"), al_sym("r2")),
                    int64_t{1},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("t2"), al_sym("c1")),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("r0"), al_sym("t0")),
            sexp(al_sym("set!"), al_sym("r1"), al_sym("t1")),
            sexp(al_sym("set!"), al_sym("r2"), al_sym("t2")),
            sexp(
              al_sym("set!"),
              al_sym("r3"),
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("r3"), int64_t{-4294967296LL}), al_sym("c2"))
            )
          )
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("a"), int64_t{0}, al_sym("r0")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("a"), int64_t{8}, al_sym("r1")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("a"), int64_t{16}, al_sym("r2")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("a"), int64_t{24}, al_sym("r3"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_inv_n_pub",
      sexp(sexp(al_sym("dp"), al_sym("i64")), sexp(al_sym("ap"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("xy"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{64})),
          sexp(al_sym("xp"), al_sym("ptr"), al_sym("xy")),
          sexp(al_sym("yp"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("xy"), int64_t{32})),
          sexp(al_sym("s"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ap"))),
          sexp(al_sym("dst"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
          sexp(
            al_sym("a0"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("s"), int64_t{0})
          ),
          sexp(
            al_sym("a1"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("s"), int64_t{8})
          ),
          sexp(
            al_sym("a2"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("s"), int64_t{16})
          ),
          sexp(
            al_sym("a3"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("s"), int64_t{24})
          ),
          sexp(
            al_sym("a4"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("s"), int64_t{32})
          ),
          sexp(
            al_sym("u0"),
            al_sym("i64"),
            sexp(al_sym("or"), al_sym("a0"), sexp(al_sym("shl"), al_sym("a1"), int64_t{52}))
          ),
          sexp(
            al_sym("u1"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shr"), al_sym("a1"), int64_t{12}),
              sexp(al_sym("shl"), al_sym("a2"), int64_t{40})
            )
          ),
          sexp(
            al_sym("u2"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shr"), al_sym("a2"), int64_t{24}),
              sexp(al_sym("shl"), al_sym("a3"), int64_t{28})
            )
          ),
          sexp(
            al_sym("u3"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shr"), al_sym("a3"), int64_t{36}),
              sexp(al_sym("shl"), al_sym("a4"), int64_t{16})
            )
          ),
          sexp(
            al_sym("v0"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shl"), int64_t{4089039554LL}, int64_t{32}),
              int64_t{4234356049LL}
            )
          ),
          sexp(
            al_sym("v1"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shl"), int64_t{3169254061LL}, int64_t{32}),
              int64_t{2803342980LL}
            )
          ),
          sexp(al_sym("v2"), al_sym("i64"), int64_t{-1}),
          sexp(al_sym("v3"), al_sym("i64"), int64_t{-4294967296LL})
        ),
        sexp(al_sym("memset"), al_sym("xy"), int64_t{0}, int64_t{64}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("xp"), int64_t{0}, int64_t{1}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("or"),
              al_sym("u0"),
              sexp(al_sym("or"), al_sym("u1"), sexp(al_sym("or"), al_sym("u2"), al_sym("u3")))
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("or"),
                    al_sym("u0"),
                    sexp(al_sym("or"), al_sym("u1"), sexp(al_sym("or"), al_sym("u2"), al_sym("u3")))
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("or"),
                    al_sym("v0"),
                    sexp(al_sym("or"), al_sym("v1"), sexp(al_sym("or"), al_sym("v2"), al_sym("v3")))
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("u0"), int64_t{1}),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("or"), al_sym("u1"), sexp(al_sym("or"), al_sym("u2"), al_sym("u3"))),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("v0"), int64_t{1}),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("or"), al_sym("v1"), sexp(al_sym("or"), al_sym("v2"), al_sym("v3"))),
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("u0"), int64_t{1}), int64_t{0}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("or"),
                    al_sym("u0"),
                    sexp(al_sym("or"), al_sym("u1"), sexp(al_sym("or"), al_sym("u2"), al_sym("u3")))
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("u0"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shr"), al_sym("u0"), int64_t{1}),
                  sexp(al_sym("shl"), al_sym("u1"), int64_t{63})
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("u1"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shr"), al_sym("u1"), int64_t{1}),
                  sexp(al_sym("shl"), al_sym("u2"), int64_t{63})
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("u2"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shr"), al_sym("u2"), int64_t{1}),
                  sexp(al_sym("shl"), al_sym("u3"), int64_t{63})
                )
              ),
              sexp(al_sym("set!"), al_sym("u3"), sexp(al_sym("shr"), al_sym("u3"), int64_t{1})),
              sexp(al_sym("call-void"), "rt_w1d_ecc_halve_n", al_sym("xp"))
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("v0"), int64_t{1}), int64_t{0}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("or"),
                    al_sym("v0"),
                    sexp(al_sym("or"), al_sym("v1"), sexp(al_sym("or"), al_sym("v2"), al_sym("v3")))
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("v0"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shr"), al_sym("v0"), int64_t{1}),
                  sexp(al_sym("shl"), al_sym("v1"), int64_t{63})
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("v1"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shr"), al_sym("v1"), int64_t{1}),
                  sexp(al_sym("shl"), al_sym("v2"), int64_t{63})
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("v2"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shr"), al_sym("v2"), int64_t{1}),
                  sexp(al_sym("shl"), al_sym("v3"), int64_t{63})
                )
              ),
              sexp(al_sym("set!"), al_sym("v3"), sexp(al_sym("shr"), al_sym("v3"), int64_t{1})),
              sexp(al_sym("call-void"), "rt_w1d_ecc_halve_n", al_sym("yp"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ge"),
                  al_sym("i64"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("!="), al_sym("u3"), al_sym("v3")),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("u>"), al_sym("u3"), al_sym("v3")),
                      int64_t{1},
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("!="), al_sym("u2"), al_sym("v2")),
                      sexp(
                        al_sym("select"),
                        sexp(al_sym("u>"), al_sym("u2"), al_sym("v2")),
                        int64_t{1},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("select"),
                        sexp(al_sym("!="), al_sym("u1"), al_sym("v1")),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("u>"), al_sym("u1"), al_sym("v1")),
                          int64_t{1},
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("u>="), al_sym("u0"), al_sym("v0")),
                          int64_t{1},
                          int64_t{0}
                        )
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("ge"), int64_t{0}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("b0"),
                      al_sym("i64"),
                      sexp(
                        al_sym("select"),
                        sexp(al_sym("u<"), al_sym("u0"), al_sym("v0")),
                        int64_t{1},
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("d0"), al_sym("i64"), sexp(al_sym("-"), al_sym("u0"), al_sym("v0"))),
                    sexp(al_sym("d1a"), al_sym("i64"), sexp(al_sym("-"), al_sym("u1"), al_sym("v1"))),
                    sexp(
                      al_sym("b1"),
                      al_sym("i64"),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("u<"), al_sym("u1"), al_sym("v1")),
                          int64_t{1},
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("u<"), al_sym("d1a"), al_sym("b0")),
                          int64_t{1},
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(al_sym("d1"), al_sym("i64"), sexp(al_sym("-"), al_sym("d1a"), al_sym("b0"))),
                    sexp(al_sym("d2a"), al_sym("i64"), sexp(al_sym("-"), al_sym("u2"), al_sym("v2"))),
                    sexp(
                      al_sym("b2"),
                      al_sym("i64"),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("u<"), al_sym("u2"), al_sym("v2")),
                          int64_t{1},
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("u<"), al_sym("d2a"), al_sym("b1")),
                          int64_t{1},
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(al_sym("d2"), al_sym("i64"), sexp(al_sym("-"), al_sym("d2a"), al_sym("b1")))
                  ),
                  sexp(al_sym("set!"), al_sym("u0"), al_sym("d0")),
                  sexp(al_sym("set!"), al_sym("u1"), al_sym("d1")),
                  sexp(al_sym("set!"), al_sym("u2"), al_sym("d2")),
                  sexp(
                    al_sym("set!"),
                    al_sym("u3"),
                    sexp(al_sym("-"), sexp(al_sym("-"), al_sym("u3"), al_sym("v3")), al_sym("b2"))
                  ),
                  sexp(al_sym("call-void"), "rt_w1d_ecc_sub_n", al_sym("xp"), al_sym("yp"))
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("b0"),
                      al_sym("i64"),
                      sexp(
                        al_sym("select"),
                        sexp(al_sym("u<"), al_sym("v0"), al_sym("u0")),
                        int64_t{1},
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("d0"), al_sym("i64"), sexp(al_sym("-"), al_sym("v0"), al_sym("u0"))),
                    sexp(al_sym("d1a"), al_sym("i64"), sexp(al_sym("-"), al_sym("v1"), al_sym("u1"))),
                    sexp(
                      al_sym("b1"),
                      al_sym("i64"),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("u<"), al_sym("v1"), al_sym("u1")),
                          int64_t{1},
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("u<"), al_sym("d1a"), al_sym("b0")),
                          int64_t{1},
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(al_sym("d1"), al_sym("i64"), sexp(al_sym("-"), al_sym("d1a"), al_sym("b0"))),
                    sexp(al_sym("d2a"), al_sym("i64"), sexp(al_sym("-"), al_sym("v2"), al_sym("u2"))),
                    sexp(
                      al_sym("b2"),
                      al_sym("i64"),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("u<"), al_sym("v2"), al_sym("u2")),
                          int64_t{1},
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("u<"), al_sym("d2a"), al_sym("b1")),
                          int64_t{1},
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(al_sym("d2"), al_sym("i64"), sexp(al_sym("-"), al_sym("d2a"), al_sym("b1")))
                  ),
                  sexp(al_sym("set!"), al_sym("v0"), al_sym("d0")),
                  sexp(al_sym("set!"), al_sym("v1"), al_sym("d1")),
                  sexp(al_sym("set!"), al_sym("v2"), al_sym("d2")),
                  sexp(
                    al_sym("set!"),
                    al_sym("v3"),
                    sexp(al_sym("-"), sexp(al_sym("-"), al_sym("v3"), al_sym("u3")), al_sym("b2"))
                  ),
                  sexp(al_sym("call-void"), "rt_w1d_ecc_sub_n", al_sym("yp"), al_sym("xp"))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("rp"),
              al_sym("ptr"),
              sexp(
                al_sym("select"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("u0"), int64_t{1}),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("or"), al_sym("u1"), sexp(al_sym("or"), al_sym("u2"), al_sym("u3"))),
                    int64_t{0}
                  )
                ),
                al_sym("xp"),
                al_sym("yp")
              )
            ),
            sexp(
              al_sym("r0"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{0})
            ),
            sexp(
              al_sym("r1"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{8})
            ),
            sexp(
              al_sym("r2"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{16})
            ),
            sexp(
              al_sym("r3"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{24})
            ),
            sexp(al_sym("m52"), al_sym("i64"), int64_t{4503599627370495LL})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("dst"),
            int64_t{0},
            sexp(al_sym("and"), al_sym("r0"), al_sym("m52"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("dst"),
            int64_t{8},
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("shr"), al_sym("r0"), int64_t{52}),
                sexp(al_sym("shl"), al_sym("r1"), int64_t{12})
              ),
              al_sym("m52")
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("dst"),
            int64_t{16},
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("shr"), al_sym("r1"), int64_t{40}),
                sexp(al_sym("shl"), al_sym("r2"), int64_t{24})
              ),
              al_sym("m52")
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("dst"),
            int64_t{24},
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("shr"), al_sym("r2"), int64_t{28}),
                sexp(al_sym("shl"), al_sym("r3"), int64_t{36})
              ),
              al_sym("m52")
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("dst"),
            int64_t{32},
            sexp(al_sym("shr"), al_sym("r3"), int64_t{16})
          )
        )
      )
    )
  );
}

/// Public-data P-256 and Ed25519 double-scalar Straus loops (op 15).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ecc_straus() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_wnaf52",
      sexp(
        sexp(al_sym("out"), al_sym("ptr")),
        sexp(al_sym("lp"), al_sym("ptr")),
        sexp(al_sym("w"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("l0"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("lp"), int64_t{0})
          ),
          sexp(
            al_sym("l1"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("lp"), int64_t{8})
          ),
          sexp(
            al_sym("l2"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("lp"), int64_t{16})
          ),
          sexp(
            al_sym("l3"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("lp"), int64_t{24})
          ),
          sexp(
            al_sym("l4"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("lp"), int64_t{32})
          ),
          sexp(al_sym("m52"), al_sym("i64"), int64_t{4503599627370495LL}),
          sexp(al_sym("full"), al_sym("i64"), sexp(al_sym("shl"), int64_t{1}, al_sym("w"))),
          sexp(
            al_sym("half"),
            al_sym("i64"),
            sexp(al_sym("shl"), int64_t{1}, sexp(al_sym("-"), al_sym("w"), int64_t{1}))
          ),
          sexp(
            al_sym("mask"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("shl"), int64_t{1}, al_sym("w")), int64_t{1})
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(al_sym("memset"), al_sym("out"), int64_t{0}, int64_t{2064}),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("<="), al_sym("i"), int64_t{256}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("or"),
                sexp(al_sym("or"), al_sym("l0"), al_sym("l1")),
                sexp(al_sym("or"), al_sym("l2"), sexp(al_sym("or"), al_sym("l3"), al_sym("l4")))
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("l0"), int64_t{1}), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("u"), al_sym("i64"), sexp(al_sym("and"), al_sym("l0"), al_sym("mask")))),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("u"), al_sym("half")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("t0"),
                      al_sym("i64"),
                      sexp(al_sym("+"), al_sym("l0"), sexp(al_sym("-"), al_sym("full"), al_sym("u")))
                    ),
                    sexp(al_sym("c0"), al_sym("i64"), sexp(al_sym("shr"), al_sym("t0"), int64_t{52})),
                    sexp(al_sym("t1"), al_sym("i64"), sexp(al_sym("+"), al_sym("l1"), al_sym("c0"))),
                    sexp(al_sym("c1"), al_sym("i64"), sexp(al_sym("shr"), al_sym("t1"), int64_t{52})),
                    sexp(al_sym("t2"), al_sym("i64"), sexp(al_sym("+"), al_sym("l2"), al_sym("c1"))),
                    sexp(al_sym("c2"), al_sym("i64"), sexp(al_sym("shr"), al_sym("t2"), int64_t{52})),
                    sexp(al_sym("t3"), al_sym("i64"), sexp(al_sym("+"), al_sym("l3"), al_sym("c2"))),
                    sexp(al_sym("c3"), al_sym("i64"), sexp(al_sym("shr"), al_sym("t3"), int64_t{52}))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("out"),
                    sexp(al_sym("shl"), al_sym("i"), int64_t{3}),
                    sexp(al_sym("-"), al_sym("u"), al_sym("full"))
                  ),
                  sexp(al_sym("set!"), al_sym("l0"), sexp(al_sym("and"), al_sym("t0"), al_sym("m52"))),
                  sexp(al_sym("set!"), al_sym("l1"), sexp(al_sym("and"), al_sym("t1"), al_sym("m52"))),
                  sexp(al_sym("set!"), al_sym("l2"), sexp(al_sym("and"), al_sym("t2"), al_sym("m52"))),
                  sexp(al_sym("set!"), al_sym("l3"), sexp(al_sym("and"), al_sym("t3"), al_sym("m52"))),
                  sexp(al_sym("set!"), al_sym("l4"), sexp(al_sym("+"), al_sym("l4"), al_sym("c3")))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("out"),
                    sexp(al_sym("shl"), al_sym("i"), int64_t{3}),
                    al_sym("u")
                  ),
                  sexp(al_sym("set!"), al_sym("l0"), sexp(al_sym("-"), al_sym("l0"), al_sym("u")))
                )
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("l0"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shr"), al_sym("l0"), int64_t{1}),
              sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("l1"), int64_t{1}), int64_t{51})
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("l1"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shr"), al_sym("l1"), int64_t{1}),
              sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("l2"), int64_t{1}), int64_t{51})
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("l2"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shr"), al_sym("l2"), int64_t{1}),
              sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("l3"), int64_t{1}), int64_t{51})
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("l3"),
            sexp(
              al_sym("or"),
              sexp(al_sym("shr"), al_sym("l3"), int64_t{1}),
              sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("l4"), int64_t{1}), int64_t{51})
            )
          ),
          sexp(al_sym("set!"), al_sym("l4"), sexp(al_sym("shr"), al_sym("l4"), int64_t{1})),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_p256_set",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("qp"), al_sym("i64")),
        sexp(al_sym("neg"), al_sym("i64")),
        sexp(al_sym("z0"), al_sym("i64")),
        sexp(al_sym("hw"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("memcpy"),
        sexp(al_sym("i64->ptr"), al_sym("sb")),
        sexp(al_sym("i64->ptr"), al_sym("qp")),
        int64_t{64}
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_p256_sub_hw",
            sexp(al_sym("+"), al_sym("sb"), int64_t{32}),
            al_sym("z0"),
            sexp(al_sym("+"), al_sym("sb"), int64_t{32})
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_sub",
            sexp(al_sym("+"), al_sym("sb"), int64_t{32}),
            al_sym("z0"),
            sexp(al_sym("+"), al_sym("sb"), int64_t{32}),
            int64_t{1}
          )
        )
      ),
      sexp(
        al_sym("memcpy"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sb"), int64_t{64})),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sb"), int64_t{672})),
        int64_t{32}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_p256_straus",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("gp"), al_sym("i64")),
        sexp(al_sym("u2p"), al_sym("i64")),
        sexp(al_sym("u1p"), al_sym("i64")),
        sexp(al_sym("hw"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("wq"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{2064})),
          sexp(al_sym("wg"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{2064})),
          sexp(al_sym("z0"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{32})),
          sexp(al_sym("z0i"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("z0"))),
          sexp(al_sym("stf"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{320})),
          sexp(al_sym("inf"), al_sym("i64"), int64_t{1}),
          sexp(al_sym("drun"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{256})
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_wnaf52",
          al_sym("wq"),
          sexp(al_sym("i64->ptr"), al_sym("u2p")),
          int64_t{5}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_wnaf52",
          al_sym("wg"),
          sexp(al_sym("i64->ptr"), al_sym("u1p")),
          int64_t{8}
        ),
        sexp(al_sym("memset"), al_sym("z0"), int64_t{0}, int64_t{32}),
        sexp(
          al_sym("while"),
          sexp(al_sym(">="), al_sym("i"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dq"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  al_sym("wq"),
                  sexp(al_sym("shl"), al_sym("i"), int64_t{3})
                )
              ),
              sexp(
                al_sym("dg"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  al_sym("wg"),
                  sexp(al_sym("shl"), al_sym("i"), int64_t{3})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("dq"), int64_t{0}),
                sexp(al_sym("=="), al_sym("dg"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("inf"), int64_t{0}),
                sexp(al_sym("set!"), al_sym("drun"), sexp(al_sym("+"), al_sym("drun"), int64_t{1}))
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("inf"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("dn"), al_sym("i64"), sexp(al_sym("+"), al_sym("drun"), int64_t{1}))),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                      sexp(al_sym("call-void"), "rt_p256_dbl_hw", al_sym("sb"), al_sym("dn")),
                      sexp(al_sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", al_sym("sb"), al_sym("dn"))
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("drun"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("dq"), int64_t{0}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("neg"),
                        al_sym("i64"),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("<"), al_sym("dq"), int64_t{0}),
                          int64_t{1},
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("idx"),
                        al_sym("i64"),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("shr"),
                            sexp(
                              al_sym("select"),
                              sexp(al_sym("<"), al_sym("dq"), int64_t{0}),
                              sexp(al_sym("-"), int64_t{0}, al_sym("dq")),
                              al_sym("dq")
                            ),
                            int64_t{1}
                          ),
                          int64_t{7}
                        )
                      ),
                      sexp(
                        al_sym("qp"),
                        al_sym("i64"),
                        sexp(
                          al_sym("+"),
                          al_sym("sb"),
                          sexp(
                            al_sym("shl"),
                            sexp(al_sym("+"), int64_t{100}, sexp(al_sym("*"), int64_t{12}, al_sym("idx"))),
                            int64_t{3}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("inf"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("call-void"),
                          "rt_w1d_ecc_p256_set",
                          al_sym("sb"),
                          al_sym("qp"),
                          al_sym("neg"),
                          al_sym("z0i"),
                          al_sym("hw")
                        ),
                        sexp(al_sym("set!"), al_sym("inf"), int64_t{0})
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                          sexp(
                            al_sym("call-void"),
                            "rt_p256_madd_hw",
                            al_sym("sb"),
                            al_sym("qp"),
                            al_sym("neg"),
                            al_sym("stf")
                          ),
                          sexp(
                            al_sym("call-void"),
                            "rt_w1d_ecc_p256_madd_sw",
                            al_sym("sb"),
                            al_sym("qp"),
                            al_sym("neg"),
                            al_sym("stf")
                          )
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("s"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("stf")), int64_t{0})
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("s"), int64_t{1}), int64_t{0}),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("s"), int64_t{3}),
                              sexp(
                                al_sym("progn"),
                                sexp(
                                  al_sym("call-void"),
                                  "rt_w1d_ecc_p256_set",
                                  al_sym("sb"),
                                  al_sym("qp"),
                                  al_sym("neg"),
                                  al_sym("z0i"),
                                  al_sym("hw")
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                                  sexp(al_sym("call-void"), "rt_p256_dbl_hw", al_sym("sb"), int64_t{1}),
                                  sexp(al_sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", al_sym("sb"), int64_t{1})
                                )
                              ),
                              sexp(al_sym("set!"), al_sym("inf"), int64_t{1})
                            )
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("dg"), int64_t{0}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("neg"),
                        al_sym("i64"),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("<"), al_sym("dg"), int64_t{0}),
                          int64_t{1},
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("idx"),
                        al_sym("i64"),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("shr"),
                            sexp(
                              al_sym("select"),
                              sexp(al_sym("<"), al_sym("dg"), int64_t{0}),
                              sexp(al_sym("-"), int64_t{0}, al_sym("dg")),
                              al_sym("dg")
                            ),
                            int64_t{1}
                          ),
                          int64_t{63}
                        )
                      ),
                      sexp(
                        al_sym("qp"),
                        al_sym("i64"),
                        sexp(al_sym("+"), al_sym("gp"), sexp(al_sym("shl"), al_sym("idx"), int64_t{6}))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("inf"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("call-void"),
                          "rt_w1d_ecc_p256_set",
                          al_sym("sb"),
                          al_sym("qp"),
                          al_sym("neg"),
                          al_sym("z0i"),
                          al_sym("hw")
                        ),
                        sexp(al_sym("set!"), al_sym("inf"), int64_t{0})
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                          sexp(
                            al_sym("call-void"),
                            "rt_p256_madd_hw",
                            al_sym("sb"),
                            al_sym("qp"),
                            al_sym("neg"),
                            al_sym("stf")
                          ),
                          sexp(
                            al_sym("call-void"),
                            "rt_w1d_ecc_p256_madd_sw",
                            al_sym("sb"),
                            al_sym("qp"),
                            al_sym("neg"),
                            al_sym("stf")
                          )
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("s"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("stf")), int64_t{0})
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("s"), int64_t{1}), int64_t{0}),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("s"), int64_t{3}),
                              sexp(
                                al_sym("progn"),
                                sexp(
                                  al_sym("call-void"),
                                  "rt_w1d_ecc_p256_set",
                                  al_sym("sb"),
                                  al_sym("qp"),
                                  al_sym("neg"),
                                  al_sym("z0i"),
                                  al_sym("hw")
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                                  sexp(al_sym("call-void"), "rt_p256_dbl_hw", al_sym("sb"), int64_t{1}),
                                  sexp(al_sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", al_sym("sb"), int64_t{1})
                                )
                              ),
                              sexp(al_sym("set!"), al_sym("inf"), int64_t{1})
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
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("-"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("inf"), int64_t{0}),
            sexp(al_sym(">"), al_sym("drun"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_p256_dbl_hw", al_sym("sb"), al_sym("drun")),
            sexp(al_sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", al_sym("sb"), al_sym("drun"))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sb")),
          int64_t{2024},
          al_sym("inf")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_ed_straus",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("nsp"), al_sym("i64")),
        sexp(al_sym("nkp"), al_sym("i64")),
        sexp(al_sym("hw"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ns"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("nsp"))),
          sexp(al_sym("nk"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("nkp"))),
          sexp(al_sym("first"), al_sym("i64"), int64_t{1}),
          sexp(al_sym("drun"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{255})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">="), al_sym("i"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ds"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  al_sym("ns"),
                  sexp(al_sym("shl"), al_sym("i"), int64_t{3})
                )
              ),
              sexp(
                al_sym("dk"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  al_sym("nk"),
                  sexp(al_sym("shl"), al_sym("i"), int64_t{3})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("ds"), int64_t{0}),
                sexp(al_sym("=="), al_sym("dk"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("first"), int64_t{0}),
                sexp(al_sym("set!"), al_sym("drun"), sexp(al_sym("+"), al_sym("drun"), int64_t{1}))
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("first"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("dn"), al_sym("i64"), sexp(al_sym("+"), al_sym("drun"), int64_t{1}))),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                      sexp(
                        al_sym("call-void"),
                        "rt_fe25519_ed_dbl_hw",
                        al_sym("sb"),
                        al_sym("dn"),
                        int64_t{1}
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_w1d_ecc_ed_dbl_sw",
                        al_sym("sb"),
                        al_sym("dn"),
                        int64_t{1}
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("first"), int64_t{0}),
                sexp(al_sym("set!"), al_sym("drun"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("ds"), int64_t{0}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("neg"),
                        al_sym("i64"),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("<"), al_sym("ds"), int64_t{0}),
                          int64_t{1},
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("idx"),
                        al_sym("i64"),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("shr"),
                            sexp(
                              al_sym("select"),
                              sexp(al_sym("<"), al_sym("ds"), int64_t{0}),
                              sexp(al_sym("-"), int64_t{0}, al_sym("ds")),
                              al_sym("ds")
                            ),
                            int64_t{1}
                          ),
                          int64_t{31}
                        )
                      ),
                      sexp(
                        al_sym("qp"),
                        al_sym("i64"),
                        sexp(al_sym("+"), al_sym("bp"), sexp(al_sym("*"), al_sym("idx"), int64_t{96}))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                      sexp(
                        al_sym("call-void"),
                        "rt_fe25519_ed_add_hw",
                        al_sym("sb"),
                        al_sym("qp"),
                        al_sym("neg"),
                        int64_t{1}
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_w1d_ecc_ed_add_sw",
                        al_sym("sb"),
                        al_sym("qp"),
                        al_sym("neg"),
                        int64_t{1}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("dk"), int64_t{0}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("neg"),
                        al_sym("i64"),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("<"), al_sym("dk"), int64_t{0}),
                          int64_t{1},
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("idx"),
                        al_sym("i64"),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("shr"),
                            sexp(
                              al_sym("select"),
                              sexp(al_sym("<"), al_sym("dk"), int64_t{0}),
                              sexp(al_sym("-"), int64_t{0}, al_sym("dk")),
                              al_sym("dk")
                            ),
                            int64_t{1}
                          ),
                          int64_t{7}
                        )
                      ),
                      sexp(
                        al_sym("qp"),
                        al_sym("i64"),
                        sexp(
                          al_sym("+"),
                          al_sym("sb"),
                          sexp(
                            al_sym("shl"),
                            sexp(al_sym("+"), int64_t{120}, sexp(al_sym("shl"), al_sym("idx"), int64_t{4})),
                            int64_t{3}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                      sexp(
                        al_sym("call-void"),
                        "rt_fe25519_ed_add_hw",
                        al_sym("sb"),
                        al_sym("qp"),
                        al_sym("neg"),
                        int64_t{2}
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_w1d_ecc_ed_add_sw",
                        al_sym("sb"),
                        al_sym("qp"),
                        al_sym("neg"),
                        int64_t{2}
                      )
                    )
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("-"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("first"), int64_t{0}),
            sexp(al_sym(">"), al_sym("drun"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_fe25519_ed_dbl_hw",
              al_sym("sb"),
              al_sym("drun"),
              int64_t{0}
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_ecc_ed_dbl_sw",
              al_sym("sb"),
              al_sym("drun"),
              int64_t{0}
            )
          )
        )
      )
    )
  );
}

/// Field VM non-arithmetic op dispatcher (ops 4..15).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ecc_dispatch() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_op",
      sexp(
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("ap"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("tp"), al_sym("i64")),
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("hw"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("op"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{31})),
          sexp(
            al_sym("f"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{5}), int64_t{1})
          ),
          sexp(
            al_sym("c0"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{48}), int64_t{255})
          ),
          sexp(
            al_sym("c"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              al_sym("c0"),
              sexp(
                al_sym("select"),
                sexp(al_sym("=="), al_sym("c0"), int64_t{0}),
                int64_t{1},
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("cn"), al_sym("i64"), sexp(al_sym("shl"), al_sym("c"), int64_t{2})),
          sexp(al_sym("e"), al_sym("i64"), sexp(al_sym("shr"), al_sym("w"), int64_t{56}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{4}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_cswap",
            al_sym("ap"),
            al_sym("bp"),
            al_sym("cn"),
            sexp(
              al_sym("-"),
              int64_t{0},
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dp")), int64_t{0}),
                int64_t{1}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{5}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_cmov",
            al_sym("dp"),
            al_sym("ap"),
            al_sym("cn"),
            sexp(
              al_sym("-"),
              int64_t{0},
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bp")), int64_t{0}),
                int64_t{1}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{10}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_cmov",
            al_sym("dp"),
            al_sym("ap"),
            al_sym("cn"),
            int64_t{-1}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{6}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_pack",
            al_sym("dp"),
            al_sym("ap"),
            al_sym("f"),
            al_sym("tp")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{7}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_unpack",
            al_sym("dp"),
            al_sym("ap"),
            al_sym("f"),
            al_sym("tp")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{8}),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), al_sym("dp")),
            sexp(al_sym("i64->ptr"), al_sym("ap")),
            sexp(al_sym("shl"), al_sym("c"), int64_t{5})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{9}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("k"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bp")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("c"), int64_t{2}),
                  sexp(al_sym("=="), al_sym("c"), int64_t{3})
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_ecc_lookup_hw",
                al_sym("dp"),
                al_sym("ap"),
                al_sym("c"),
                al_sym("e"),
                al_sym("k")
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1d_ecc_lookup",
                al_sym("dp"),
                al_sym("ap"),
                al_sym("cn"),
                al_sym("e"),
                al_sym("k")
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{11}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  int64_t{0},
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bp")), int64_t{0}),
                    int64_t{1}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("f"), int64_t{0}),
                sexp(
                  al_sym("call-void"),
                  "rt_fe25519_sub_hw",
                  al_sym("tp"),
                  sexp(al_sym("+"), al_sym("tp"), int64_t{64}),
                  al_sym("ap")
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_p256_sub_hw",
                  al_sym("tp"),
                  sexp(al_sym("+"), al_sym("tp"), int64_t{64}),
                  al_sym("ap")
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1d_ecc_sub",
                al_sym("tp"),
                sexp(al_sym("+"), al_sym("tp"), int64_t{64}),
                al_sym("ap"),
                al_sym("f")
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_ecc_cmov",
              al_sym("dp"),
              al_sym("ap"),
              int64_t{4},
              int64_t{-1}
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_ecc_cmov",
              al_sym("dp"),
              al_sym("tp"),
              int64_t{4},
              al_sym("m")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_slow",
      sexp(sexp(al_sym("w"), al_sym("i64")), sexp(al_sym("cx"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("c"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cx"))),
          sexp(
            al_sym("sb"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("c"), int64_t{0})
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("c"), int64_t{8})
          ),
          sexp(
            al_sym("cb"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("c"), int64_t{16})
          ),
          sexp(
            al_sym("cl"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("c"), int64_t{24})
          ),
          sexp(
            al_sym("hw"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("c"), int64_t{128})
          ),
          sexp(al_sym("op"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{31})),
          sexp(
            al_sym("f"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{5}), int64_t{1})
          ),
          sexp(
            al_sym("d"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{6}), int64_t{8191})
          ),
          sexp(
            al_sym("a"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{19}), int64_t{65535})
          ),
          sexp(
            al_sym("b"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{35}), int64_t{8191})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{12}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dn"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("=="), al_sym("f"), int64_t{0}),
                  int64_t{16},
                  int64_t{12}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("d"), al_sym("dn")), al_sym("n")),
                sexp(al_sym("!="), al_sym("b"), int64_t{0})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("dp"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("d"), int64_t{3}))
                  ),
                  sexp(al_sym("e"), al_sym("i64"), sexp(al_sym("shr"), al_sym("w"), int64_t{56}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("f"), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                    sexp(
                      al_sym("call-void"),
                      "rt_fe25519_ed_dbl_hw",
                      al_sym("dp"),
                      al_sym("b"),
                      al_sym("e")
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1d_ecc_ed_dbl_sw",
                      al_sym("dp"),
                      al_sym("b"),
                      al_sym("e")
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                    sexp(al_sym("call-void"), "rt_p256_dbl_hw", al_sym("dp"), al_sym("b")),
                    sexp(al_sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", al_sym("dp"), al_sym("b"))
                  )
                ),
                sexp(al_sym("ret"), int64_t{1})
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{13}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("e"), al_sym("i64"), sexp(al_sym("shr"), al_sym("w"), int64_t{56})),
              sexp(
                al_sym("c0"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{48}), int64_t{255})
              ),
              sexp(
                al_sym("dn"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("=="), al_sym("f"), int64_t{0}),
                  int64_t{16},
                  int64_t{12}
                )
              ),
              sexp(
                al_sym("an"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("=="), al_sym("f"), int64_t{0}),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("e"), int64_t{2}), int64_t{0}),
                    int64_t{16},
                    int64_t{12}
                  ),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("d"), al_sym("dn")), al_sym("n")),
                sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("a"), al_sym("an")), al_sym("n")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u>="), al_sym("b"), int64_t{8190}),
                  sexp(al_sym("u<"), al_sym("b"), al_sym("n"))
                ),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("f"), int64_t{0}),
                  sexp(al_sym("u<"), al_sym("c0"), al_sym("n"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("dp"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("d"), int64_t{3}))
                  ),
                  sexp(
                    al_sym("ap"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("a"), int64_t{3}))
                  ),
                  sexp(
                    al_sym("neg"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("b"), int64_t{8191}),
                      int64_t{0},
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("b"), int64_t{8190}),
                        int64_t{1},
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("b"), int64_t{3}))
                          ),
                          int64_t{0}
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("f"), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                    sexp(
                      al_sym("call-void"),
                      "rt_fe25519_ed_add_hw",
                      al_sym("dp"),
                      al_sym("ap"),
                      al_sym("neg"),
                      al_sym("e")
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1d_ecc_ed_add_sw",
                      al_sym("dp"),
                      al_sym("ap"),
                      al_sym("neg"),
                      al_sym("e")
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("rp"),
                        al_sym("i64"),
                        sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("c0"), int64_t{3}))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                      sexp(
                        al_sym("call-void"),
                        "rt_p256_madd_hw",
                        al_sym("dp"),
                        al_sym("ap"),
                        al_sym("neg"),
                        al_sym("rp")
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_w1d_ecc_p256_madd_sw",
                        al_sym("dp"),
                        al_sym("ap"),
                        al_sym("neg"),
                        al_sym("rp")
                      )
                    )
                  )
                ),
                sexp(al_sym("ret"), int64_t{1})
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("op"), int64_t{9}),
            sexp(al_sym("!="), al_sym("hw"), int64_t{0})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("c0"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{48}), int64_t{255})
              ),
              sexp(
                al_sym("c1"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("c0"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("=="), al_sym("c0"), int64_t{0}),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("e"), al_sym("i64"), sexp(al_sym("shr"), al_sym("w"), int64_t{56}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("c1"), int64_t{2}),
                  sexp(al_sym("=="), al_sym("c1"), int64_t{3})
                ),
                sexp(
                  al_sym("u<="),
                  sexp(al_sym("+"), al_sym("d"), sexp(al_sym("shl"), al_sym("c1"), int64_t{2})),
                  al_sym("n")
                ),
                sexp(al_sym("u<"), al_sym("b"), al_sym("n")),
                sexp(
                  al_sym("u<="),
                  sexp(
                    al_sym("shl"),
                    sexp(al_sym("+"), al_sym("a"), sexp(al_sym("*"), al_sym("c1"), al_sym("e"))),
                    int64_t{5}
                  ),
                  al_sym("cl")
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_ecc_lookup_hw",
                  sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("d"), int64_t{3})),
                  sexp(al_sym("+"), al_sym("cb"), sexp(al_sym("shl"), al_sym("a"), int64_t{5})),
                  al_sym("c1"),
                  al_sym("e"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("b"), int64_t{3}))
                    ),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("ret"), int64_t{1})
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{14}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("d"), int64_t{5}), al_sym("n")),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("a"), int64_t{5}), al_sym("n"))
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("f"), int64_t{1}),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_ecc_inv_n",
                  sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("d"), int64_t{3})),
                  sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("a"), int64_t{3}))
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_ecc_inv_n_pub",
                  sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("d"), int64_t{3})),
                  sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("a"), int64_t{3}))
                )
              ),
              sexp(al_sym("ret"), int64_t{1})
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{15}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("f"), int64_t{1}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u<="), int64_t{256}, al_sym("n")),
                sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("d"), int64_t{5}), al_sym("n")),
                sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("b"), int64_t{5}), al_sym("n")),
                sexp(
                  al_sym("u<="),
                  sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("a"), int64_t{128}), int64_t{5}),
                  al_sym("cl")
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_ecc_p256_straus",
                  al_sym("sb"),
                  sexp(al_sym("+"), al_sym("cb"), sexp(al_sym("shl"), al_sym("a"), int64_t{5})),
                  sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("d"), int64_t{3})),
                  sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("b"), int64_t{3})),
                  al_sym("hw")
                ),
                sexp(al_sym("ret"), int64_t{1})
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u<="), int64_t{310}, al_sym("n")),
                sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("d"), int64_t{256}), al_sym("n")),
                sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("b"), int64_t{256}), al_sym("n")),
                sexp(
                  al_sym("u<="),
                  sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("a"), int64_t{96}), int64_t{5}),
                  al_sym("cl")
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_ecc_ed_straus",
                  al_sym("sb"),
                  sexp(al_sym("+"), al_sym("cb"), sexp(al_sym("shl"), al_sym("a"), int64_t{5})),
                  sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("d"), int64_t{3})),
                  sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("b"), int64_t{3})),
                  al_sym("hw")
                ),
                sexp(al_sym("ret"), int64_t{1})
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{16}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("f"), int64_t{1}),
              sexp(al_sym("u<="), int64_t{220}, al_sym("n")),
              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("d"), int64_t{5}), al_sym("n"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("w"), int64_t{56}), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_ecc_p256_vmul",
                  al_sym("sb"),
                  sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("d"), int64_t{3})),
                  al_sym("hw")
                ),
                sexp(al_sym("ret"), int64_t{1})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("u<="),
                  sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("a"), int64_t{1024}), int64_t{5}),
                  al_sym("cl")
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_ecc_p256_comb",
                    al_sym("sb"),
                    sexp(al_sym("+"), al_sym("cb"), sexp(al_sym("shl"), al_sym("a"), int64_t{5})),
                    sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("d"), int64_t{3})),
                    al_sym("hw")
                  ),
                  sexp(al_sym("ret"), int64_t{1})
                ),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("code"),
              al_sym("i64"),
              sexp(
                al_sym("select"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("op"), int64_t{8}),
                  sexp(al_sym("=="), al_sym("op"), int64_t{9})
                ),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("ok"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w1d_ecc_ok", al_sym("w"), al_sym("n"), al_sym("cl"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("ok"), int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_ecc_op",
              al_sym("w"),
              sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("d"), int64_t{3})),
              sexp(
                al_sym("select"),
                sexp(al_sym("=="), al_sym("code"), int64_t{1}),
                sexp(al_sym("+"), al_sym("cb"), sexp(al_sym("shl"), al_sym("a"), int64_t{5})),
                sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("a"), int64_t{3}))
              ),
              sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("b"), int64_t{3})),
              sexp(al_sym("+"), al_sym("cx"), int64_t{32}),
              al_sym("sb"),
              al_sym("hw")
            )
          ),
          sexp(al_sym("ret"), al_sym("ok"))
        )
      )
    )
  );
}

/// Field VM main interpreter loop and the `i64-vec-ecc` entrypoints.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_ecc_vm_entry() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_run",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("cb"), al_sym("i64")),
        sexp(al_sym("cl"), al_sym("i64")),
        sexp(al_sym("lo"), al_sym("i64")),
        sexp(al_sym("hi"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cx"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{136})),
          sexp(
            al_sym("tp"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("cx")), int64_t{32})
          ),
          sexp(al_sym("n4"), al_sym("i64"), sexp(al_sym("-"), al_sym("n"), int64_t{4})),
          sexp(al_sym("pc"), al_sym("i64"), al_sym("lo")),
          sexp(al_sym("ok"), al_sym("i64"), int64_t{1}),
          sexp(
            al_sym("hw"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("call"), "rt_w1d_ecc_hw_flags"), int64_t{2})
          )
        ),
        sexp(
          al_sym("memset"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tp"), int64_t{64})),
          int64_t{0},
          int64_t{32}
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("cx"), int64_t{0}, al_sym("sb")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("cx"), int64_t{8}, al_sym("n")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("cx"), int64_t{16}, al_sym("cb")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("cx"), int64_t{24}, al_sym("cl")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("cx"), int64_t{128}, al_sym("hw")),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("<"), al_sym("pc"), al_sym("hi")),
            sexp(al_sym("!="), al_sym("ok"), int64_t{0})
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
                  sexp(al_sym("i64->ptr"), al_sym("cb")),
                  sexp(al_sym("shl"), al_sym("pc"), int64_t{3})
                )
              ),
              sexp(al_sym("op"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{63})),
              sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{31})),
              sexp(
                al_sym("d"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{6}), int64_t{8191})
              ),
              sexp(
                al_sym("a"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{19}), int64_t{65535})
              ),
              sexp(
                al_sym("b"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{35}), int64_t{8191})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("k"), int64_t{4}),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("n4"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("u<="), al_sym("d"), al_sym("n4")),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("u<="), al_sym("a"), al_sym("n4")),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("k"), int64_t{1}),
                        sexp(al_sym("!="), al_sym("b"), int64_t{0}),
                        sexp(al_sym("u<="), al_sym("b"), al_sym("n4"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("dp"),
                        al_sym("i64"),
                        sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("d"), int64_t{3}))
                      ),
                      sexp(
                        al_sym("ap"),
                        al_sym("i64"),
                        sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("a"), int64_t{3}))
                      ),
                      sexp(
                        al_sym("bp"),
                        al_sym("i64"),
                        sexp(al_sym("+"), al_sym("sb"), sexp(al_sym("shl"), al_sym("b"), int64_t{3}))
                      ),
                      sexp(al_sym("f"), al_sym("i64"), sexp(al_sym("shr"), al_sym("op"), int64_t{5}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("k"), int64_t{0}),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("f"), int64_t{0}),
                          sexp(al_sym("call-void"), "rt_fe25519_mul_hw", al_sym("dp"), al_sym("ap"), al_sym("bp")),
                          sexp(
                            al_sym("call-void"),
                            "rt_p256_mont_mul_hw",
                            al_sym("dp"),
                            al_sym("ap"),
                            al_sym("bp")
                          )
                        ),
                        sexp(
                          al_sym("call-void"),
                          "rt_w1d_ecc_mul",
                          al_sym("dp"),
                          al_sym("ap"),
                          al_sym("bp"),
                          al_sym("f"),
                          al_sym("tp")
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("k"), int64_t{1}),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("f"), int64_t{0}),
                            sexp(al_sym("call-void"), "rt_fe25519_sq_hw", al_sym("dp"), al_sym("ap"), al_sym("b")),
                            sexp(al_sym("call-void"), "rt_p256_mont_sq_hw", al_sym("dp"), al_sym("ap"), al_sym("b"))
                          ),
                          sexp(
                            al_sym("call-void"),
                            "rt_w1d_ecc_sqr",
                            al_sym("dp"),
                            al_sym("ap"),
                            al_sym("b"),
                            al_sym("f"),
                            al_sym("tp")
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("hw"), int64_t{0}),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("k"), int64_t{2}),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("f"), int64_t{0}),
                              sexp(al_sym("call-void"), "rt_fe25519_add_hw", al_sym("dp"), al_sym("ap"), al_sym("bp")),
                              sexp(al_sym("call-void"), "rt_p256_add_hw", al_sym("dp"), al_sym("ap"), al_sym("bp"))
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("f"), int64_t{0}),
                              sexp(al_sym("call-void"), "rt_fe25519_sub_hw", al_sym("dp"), al_sym("ap"), al_sym("bp")),
                              sexp(al_sym("call-void"), "rt_p256_sub_hw", al_sym("dp"), al_sym("ap"), al_sym("bp"))
                            )
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("k"), int64_t{2}),
                              sexp(
                                al_sym("call-void"),
                                "rt_w1d_ecc_add",
                                al_sym("tp"),
                                al_sym("ap"),
                                al_sym("bp"),
                                al_sym("f")
                              ),
                              sexp(
                                al_sym("call-void"),
                                "rt_w1d_ecc_sub",
                                al_sym("tp"),
                                al_sym("ap"),
                                al_sym("bp"),
                                al_sym("f")
                              )
                            ),
                            sexp(
                              al_sym("memcpy"),
                              sexp(al_sym("i64->ptr"), al_sym("dp")),
                              sexp(al_sym("i64->ptr"), al_sym("tp")),
                              int64_t{32}
                            )
                          )
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("ok"), int64_t{0})
                ),
                sexp(al_sym("set!"), al_sym("ok"), int64_t{0})
              ),
              sexp(
                al_sym("set!"),
                al_sym("ok"),
                sexp(
                  al_sym("call"),
                  "rt_w1d_ecc_slow",
                  al_sym("w"),
                  sexp(al_sym("ptr->i64"), al_sym("cx"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("pc"), sexp(al_sym("+"), al_sym("pc"), int64_t{1}))
          )
        ),
        sexp(al_sym("memset"), sexp(al_sym("i64->ptr"), al_sym("tp")), int64_t{0}, int64_t{64}),
        sexp(al_sym("ret"), al_sym("ok"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_san",
      sexp(sexp(al_sym("sb"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("sb"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("shl"), al_sym("i"), int64_t{3}))),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("p"),
              al_sym("o"),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("p"), al_sym("o")),
                int64_t{4503599627370495LL}
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_chk",
      sexp(
        sexp(al_sym("st"), al_sym("val")),
        sexp(al_sym("code"), al_sym("val")),
        sexp(al_sym("lo"), al_sym("val")),
        sexp(al_sym("hi"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("st"))),
          sexp(al_sym("wc"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("code"))),
          sexp(al_sym("wl"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lo"))),
          sexp(al_sym("wh"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hi")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{136}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_i64v", al_sym("ws")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wc"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("or"),
              sexp(al_sym("and"), al_sym("wl"), int64_t{7}),
              sexp(al_sym("and"), al_sym("wh"), int64_t{7})
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("u_lo"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wl"), int64_t{3})),
            sexp(al_sym("u_hi"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wh"), int64_t{3})),
            sexp(al_sym("r_hi"), al_sym("i64"), sexp(al_sym("and"), al_sym("u_hi"), int64_t{4095}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("u_lo"), int64_t{0}),
              sexp(al_sym("<"), al_sym("u_hi"), int64_t{0}),
              sexp(al_sym(">="), al_sym("u_hi"), int64_t{8192}),
              sexp(al_sym(">"), al_sym("u_lo"), al_sym("r_hi")),
              sexp(
                al_sym("u>"),
                al_sym("r_hi"),
                sexp(
                  al_sym("shr"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wc"), int64_t{2})),
                    int64_t{8}
                  ),
                  int64_t{3}
                )
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_ecc_bad")),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_exec",
      sexp(
        sexp(al_sym("ws"), al_sym("i64")),
        sexp(al_sym("code"), al_sym("val")),
        sexp(al_sym("lo"), al_sym("val")),
        sexp(al_sym("hi"), al_sym("val"))
      ),
      al_sym("->"),
      nullptr,
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("wc"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("code"))),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{3})
          ),
          sexp(
            al_sym("u_hi"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("hi")), int64_t{3})
          ),
          sexp(al_sym("r_hi"), al_sym("i64"), sexp(al_sym("and"), al_sym("u_hi"), int64_t{4095}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_w1d_ecc_run",
              sexp(al_sym("+"), al_sym("ws"), int64_t{11}),
              al_sym("n"),
              sexp(al_sym("+"), al_sym("wc"), int64_t{14}),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wc"), int64_t{2})),
                int64_t{8}
              ),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("lo")), int64_t{3}),
              al_sym("r_hi")
            ),
            int64_t{0}
          ),
          sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_ecc_bad"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("u_hi"), int64_t{4096}), int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_ecc_san",
            sexp(al_sym("+"), al_sym("ws"), int64_t{11}),
            al_sym("n")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ecc_fuel",
      sexp(
        sexp(al_sym("code"), al_sym("val")),
        sexp(al_sym("lo"), al_sym("val")),
        sexp(al_sym("hi"), al_sym("val")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("code")), int64_t{14})
            )
          ),
          sexp(
            al_sym("pc"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("lo")), int64_t{3})
          ),
          sexp(
            al_sym("flags"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("hi")), int64_t{3})
          ),
          sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("and"), al_sym("flags"), int64_t{4095})),
          sexp(
            al_sym("cost"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              int64_t{1},
              sexp(
                al_sym("select"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("flags"), int64_t{4096}), int64_t{0}),
                al_sym("n"),
                sexp(al_sym("shl"), al_sym("n"), int64_t{1})
              )
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("pc"), al_sym("end")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("w"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  al_sym("p"),
                  sexp(al_sym("shl"), al_sym("pc"), int64_t{3})
                )
              ),
              sexp(al_sym("op"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{31})),
              sexp(
                al_sym("c0"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{48}), int64_t{255})
              ),
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("c0"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("=="), al_sym("c0"), int64_t{0}),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("cost"), sexp(al_sym("+"), al_sym("cost"), int64_t{4})),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("op"), int64_t{1}),
              sexp(
                al_sym("set!"),
                al_sym("cost"),
                sexp(
                  al_sym("+"),
                  al_sym("cost"),
                  sexp(
                    al_sym("shl"),
                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{35}), int64_t{8191}),
                    int64_t{2}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("op"), int64_t{12}),
              sexp(
                al_sym("set!"),
                al_sym("cost"),
                sexp(
                  al_sym("+"),
                  al_sym("cost"),
                  sexp(
                    al_sym("shl"),
                    sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{35}), int64_t{8191}),
                    int64_t{6}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("op"), int64_t{13}),
              sexp(al_sym("set!"), al_sym("cost"), sexp(al_sym("+"), al_sym("cost"), int64_t{64}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("op"), int64_t{14}),
              sexp(al_sym("set!"), al_sym("cost"), sexp(al_sym("+"), al_sym("cost"), int64_t{128}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("op"), int64_t{15}),
              sexp(al_sym("set!"), al_sym("cost"), sexp(al_sym("+"), al_sym("cost"), int64_t{24576}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("op"), int64_t{16}),
              sexp(
                al_sym("set!"),
                al_sym("cost"),
                sexp(
                  al_sym("+"),
                  al_sym("cost"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("=="), sexp(al_sym("shr"), al_sym("w"), int64_t{56}), int64_t{0}),
                    int64_t{16384},
                    int64_t{24576}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("op"), int64_t{4}),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("op"), int64_t{5}),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("op"), int64_t{8}),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("op"), int64_t{9}),
                      sexp(al_sym("=="), al_sym("op"), int64_t{10})
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("cost"),
                sexp(
                  al_sym("+"),
                  al_sym("cost"),
                  sexp(
                    al_sym("shl"),
                    sexp(
                      al_sym("*"),
                      al_sym("c"),
                      sexp(
                        al_sym("select"),
                        sexp(al_sym("=="), al_sym("op"), int64_t{9}),
                        sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("w"), int64_t{56})),
                        int64_t{1}
                      )
                    ),
                    int64_t{2}
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("pc"), sexp(al_sym("+"), al_sym("pc"), int64_t{1}))
        ),
        sexp(al_sym("call-void"), "rt_w1d_sb_charge", al_sym("cost"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_i64_vec_ecc",
      sexp(
        sexp(al_sym("st"), al_sym("val")),
        sexp(al_sym("code"), al_sym("val")),
        sexp(al_sym("lo"), al_sym("val")),
        sexp(al_sym("hi"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_w1d_ecc_chk",
            al_sym("st"),
            al_sym("code"),
            al_sym("lo"),
            al_sym("hi")
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_fuel",
          al_sym("code"),
          al_sym("lo"),
          al_sym("hi"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("st"))),
            int64_t{3}
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("cnt"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("st"))),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("cnt"), int64_t{3}))
          ),
          sexp(al_sym("pc"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb")))
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), al_sym("pc")),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("st")), int64_t{5})
          ),
          al_sym("totb")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("pc")),
          int64_t{0},
          sexp(
            al_sym("and"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("st")), int64_t{5})
              ),
              int64_t{0}
            ),
            int64_t{-5}
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_ecc_exec",
          sexp(al_sym("+"), al_sym("pc"), int64_t{5}),
          al_sym("code"),
          al_sym("lo"),
          al_sym("hi")
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("pc"), int64_t{5}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_i64_vec_ecc",
      sexp(
        sexp(al_sym("st"), al_sym("val")),
        sexp(al_sym("code"), al_sym("val")),
        sexp(al_sym("lo"), al_sym("val")),
        sexp(al_sym("hi"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("hi")), int64_t{3}),
              int64_t{4096}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("=="),
            sexp(al_sym("call"), "rt_w1d_i64v_inplace", al_sym("st")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_b_i64_vec_ecc",
          al_sym("st"),
          al_sym("code"),
          al_sym("lo"),
          al_sym("hi")
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_w1d_ecc_chk",
            al_sym("st"),
            al_sym("code"),
            al_sym("lo"),
            al_sym("hi")
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("call-void"),
        "rt_w1d_ecc_exec",
        sexp(al_sym("val->i64"), al_sym("st")),
        al_sym("code"),
        al_sym("lo"),
        al_sym("hi")
      ),
      sexp(al_sym("ret"), al_sym("st"))
    )
  );
}

/// Complete field VM routine list merged into `xa-air-rt-w1d-aead-routines`.
[[nodiscard]] AlVal xa_air_rt_w1d_ecc_routines() {
  return xa_append_fast(
    xa_air_rt_w1d_ecc_arith_lo(),
    xa_append_fast(
      xa_air_rt_w1d_ecc_arith_hi(),
      xa_append_fast(
        xa_air_rt_w1d_ecc_moves(),
        xa_append_fast(
          xa_air_rt_w1d_ecc_vm_ops(),
          xa_append_fast(
            xa_air_rt_w1d_ecc_pt_sw(),
            xa_append_fast(
              xa_air_rt_w1d_ecc_inv(),
              xa_append_fast(
                xa_air_rt_w1d_ecc_inv_pub(),
                xa_append_fast(
                  xa_air_rt_w1d_ecc_straus(),
                  xa_append_fast(xa_air_rt_w1d_ecc_dispatch(), xa_air_rt_w1d_ecc_vm_entry())
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Portable stubs for the 24 x86-64 HW leaf labels on targets without hand-written leaves (Apple, WASM, Windows).
[[nodiscard]] AlVal xa_air_rt_w1d_aead_nonx64_stubs() {
  return xa_append_fast(
    xa_append_fast(xa_air_rt_w1d_simd_x64_stubs(), xa_air_rt_w1d_aes_blk_stubs(nullptr)),
    sexp(
      sexp(
        al_sym("routine"),
        "rt_sha512_hw_probe",
        sexp(sexp(al_sym("dummy"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("routine"),
        "rt_sha512_blocks_hw",
        sexp(
          sexp(al_sym("st"), al_sym("i64")),
          sexp(al_sym("blk"), al_sym("i64")),
          sexp(al_sym("n"), al_sym("i64")),
          sexp(al_sym("kp"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_aead_hw_probe",
        sexp(sexp(al_sym("dummy"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("routine"),
        "rt_aead_aes128_ecb_hw",
        sexp(sexp(al_sym("ctx"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_aead_aes128_gcm_hw",
        sexp(sexp(al_sym("ctx"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_aead_aes256_gcm_hw",
        sexp(sexp(al_sym("ctx"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_aead_chacha20_avx2",
        sexp(sexp(al_sym("ctx"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_pqc_hw_probe",
        sexp(sexp(al_sym("dummy"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("routine"),
        "rt_keccak4x_hw",
        sexp(sexp(al_sym("stp"), al_sym("i64")), sexp(al_sym("rcp"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_keccak1x_hw",
        sexp(sexp(al_sym("stp"), al_sym("i64")), sexp(al_sym("rcp"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_ntt_avx2",
        sexp(
          sexp(al_sym("vp"), al_sym("i64")),
          sexp(al_sym("mode"), al_sym("i64")),
          sexp(al_sym("zt"), al_sym("i64")),
          sexp(al_sym("aux"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_pqmul_avx2",
        sexp(
          sexp(al_sym("dp"), al_sym("i64")),
          sexp(al_sym("ap"), al_sym("i64")),
          sexp(al_sym("bp"), al_sym("i64")),
          sexp(al_sym("ctl"), al_sym("i64")),
          sexp(al_sym("asb"), al_sym("i64")),
          sexp(al_sym("zt"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_ecc_hw_probe",
        sexp(sexp(al_sym("dummy"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("routine"),
        "rt_fe25519_mul_hw",
        sexp(
          sexp(al_sym("dp"), al_sym("i64")),
          sexp(al_sym("ap"), al_sym("i64")),
          sexp(al_sym("bp"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_fe25519_sq_hw",
        sexp(
          sexp(al_sym("dp"), al_sym("i64")),
          sexp(al_sym("ap"), al_sym("i64")),
          sexp(al_sym("n"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_p256_mont_mul_hw",
        sexp(
          sexp(al_sym("dp"), al_sym("i64")),
          sexp(al_sym("ap"), al_sym("i64")),
          sexp(al_sym("bp"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_p256_mont_sq_hw",
        sexp(
          sexp(al_sym("dp"), al_sym("i64")),
          sexp(al_sym("ap"), al_sym("i64")),
          sexp(al_sym("n"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_fe25519_add_hw",
        sexp(
          sexp(al_sym("dp"), al_sym("i64")),
          sexp(al_sym("ap"), al_sym("i64")),
          sexp(al_sym("bp"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_fe25519_sub_hw",
        sexp(
          sexp(al_sym("dp"), al_sym("i64")),
          sexp(al_sym("ap"), al_sym("i64")),
          sexp(al_sym("bp"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_p256_add_hw",
        sexp(
          sexp(al_sym("dp"), al_sym("i64")),
          sexp(al_sym("ap"), al_sym("i64")),
          sexp(al_sym("bp"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_p256_sub_hw",
        sexp(
          sexp(al_sym("dp"), al_sym("i64")),
          sexp(al_sym("ap"), al_sym("i64")),
          sexp(al_sym("bp"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_p256_dbl_hw",
        sexp(sexp(al_sym("pp"), al_sym("i64")), sexp(al_sym("cnt"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_p256_madd_hw",
        sexp(
          sexp(al_sym("pp"), al_sym("i64")),
          sexp(al_sym("qp"), al_sym("i64")),
          sexp(al_sym("neg"), al_sym("i64")),
          sexp(al_sym("rp"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_fe25519_ed_dbl_hw",
        sexp(
          sexp(al_sym("pp"), al_sym("i64")),
          sexp(al_sym("cnt"), al_sym("i64")),
          sexp(al_sym("wt"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_fe25519_ed_add_hw",
        sexp(
          sexp(al_sym("pp"), al_sym("i64")),
          sexp(al_sym("qp"), al_sym("i64")),
          sexp(al_sym("neg"), al_sym("i64")),
          sexp(al_sym("fl"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_ecc_lookup_hw",
        sexp(
          sexp(al_sym("dp"), al_sym("i64")),
          sexp(al_sym("tp"), al_sym("i64")),
          sexp(al_sym("c"), al_sym("i64")),
          sexp(al_sym("e"), al_sym("i64")),
          sexp(al_sym("k"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      )
    )
  );
}

/// Linux AArch64 HW leaf stubs: the `a64-aead-hw` attribute makes the AArch64 backend replace each body with the
/// hand-written AESE/AESMC + PMULL/PMULL2, NEON ChaCha20 or SHA512H leaf from `xa_comp_aead_a64.aln` (tree-shaken
/// with the builtins that call them).
[[nodiscard]] AlVal xa_air_rt_w1d_aead_a64_stubs() {
  return xa_append_fast(
    xa_append_fast(xa_air_rt_w1d_simd_x64_stubs(), xa_air_rt_w1d_aes_blk_stubs(true)),
    sexp(
      sexp(
        al_sym("routine"),
        "rt_sha512_hw_probe",
        sexp(sexp(al_sym("dummy"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline"), al_sym("a64-aead-hw")),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("routine"),
        "rt_sha512_blocks_hw",
        sexp(
          sexp(al_sym("st"), al_sym("i64")),
          sexp(al_sym("blk"), al_sym("i64")),
          sexp(al_sym("n"), al_sym("i64")),
          sexp(al_sym("kp"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline"), al_sym("a64-aead-hw")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_aead_hw_probe",
        sexp(sexp(al_sym("dummy"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline"), al_sym("a64-aead-hw")),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("routine"),
        "rt_aead_aes128_ecb_hw",
        sexp(sexp(al_sym("ctx"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline"), al_sym("a64-aead-hw")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_aead_aes128_gcm_hw",
        sexp(sexp(al_sym("ctx"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline"), al_sym("a64-aead-hw")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_aead_aes256_gcm_hw",
        sexp(sexp(al_sym("ctx"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline"), al_sym("a64-aead-hw")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_aead_chacha20_avx2",
        sexp(sexp(al_sym("ctx"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline"), al_sym("a64-aead-hw")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_pqc_hw_probe",
        sexp(sexp(al_sym("dummy"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline"), al_sym("a64-aead-hw")),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("routine"),
        "rt_keccak4x_hw",
        sexp(sexp(al_sym("stp"), al_sym("i64")), sexp(al_sym("rcp"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_keccak1x_hw",
        sexp(sexp(al_sym("stp"), al_sym("i64")), sexp(al_sym("rcp"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline"), al_sym("a64-aead-hw")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_ntt_avx2",
        sexp(
          sexp(al_sym("vp"), al_sym("i64")),
          sexp(al_sym("mode"), al_sym("i64")),
          sexp(al_sym("zt"), al_sym("i64")),
          sexp(al_sym("aux"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline"), al_sym("a64-aead-hw")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_pqmul_avx2",
        sexp(
          sexp(al_sym("dp"), al_sym("i64")),
          sexp(al_sym("ap"), al_sym("i64")),
          sexp(al_sym("bp"), al_sym("i64")),
          sexp(al_sym("ctl"), al_sym("i64")),
          sexp(al_sym("asb"), al_sym("i64")),
          sexp(al_sym("zt"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noinline"), al_sym("a64-aead-hw")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_ecc_hw_probe",
        sexp(sexp(al_sym("dummy"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("routine"),
        "rt_fe25519_mul_hw",
        sexp(
          sexp(al_sym("dp"), al_sym("i64")),
          sexp(al_sym("ap"), al_sym("i64")),
          sexp(al_sym("bp"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_fe25519_sq_hw",
        sexp(
          sexp(al_sym("dp"), al_sym("i64")),
          sexp(al_sym("ap"), al_sym("i64")),
          sexp(al_sym("n"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_p256_mont_mul_hw",
        sexp(
          sexp(al_sym("dp"), al_sym("i64")),
          sexp(al_sym("ap"), al_sym("i64")),
          sexp(al_sym("bp"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_p256_mont_sq_hw",
        sexp(
          sexp(al_sym("dp"), al_sym("i64")),
          sexp(al_sym("ap"), al_sym("i64")),
          sexp(al_sym("n"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_fe25519_add_hw",
        sexp(
          sexp(al_sym("dp"), al_sym("i64")),
          sexp(al_sym("ap"), al_sym("i64")),
          sexp(al_sym("bp"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_fe25519_sub_hw",
        sexp(
          sexp(al_sym("dp"), al_sym("i64")),
          sexp(al_sym("ap"), al_sym("i64")),
          sexp(al_sym("bp"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_p256_add_hw",
        sexp(
          sexp(al_sym("dp"), al_sym("i64")),
          sexp(al_sym("ap"), al_sym("i64")),
          sexp(al_sym("bp"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_p256_sub_hw",
        sexp(
          sexp(al_sym("dp"), al_sym("i64")),
          sexp(al_sym("ap"), al_sym("i64")),
          sexp(al_sym("bp"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_p256_dbl_hw",
        sexp(sexp(al_sym("pp"), al_sym("i64")), sexp(al_sym("cnt"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_p256_madd_hw",
        sexp(
          sexp(al_sym("pp"), al_sym("i64")),
          sexp(al_sym("qp"), al_sym("i64")),
          sexp(al_sym("neg"), al_sym("i64")),
          sexp(al_sym("rp"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_fe25519_ed_dbl_hw",
        sexp(
          sexp(al_sym("pp"), al_sym("i64")),
          sexp(al_sym("cnt"), al_sym("i64")),
          sexp(al_sym("wt"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_fe25519_ed_add_hw",
        sexp(
          sexp(al_sym("pp"), al_sym("i64")),
          sexp(al_sym("qp"), al_sym("i64")),
          sexp(al_sym("neg"), al_sym("i64")),
          sexp(al_sym("fl"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_ecc_lookup_hw",
        sexp(
          sexp(al_sym("dp"), al_sym("i64")),
          sexp(al_sym("tp"), al_sym("i64")),
          sexp(al_sym("c"), al_sym("i64")),
          sexp(al_sym("e"), al_sym("i64")),
          sexp(al_sym("k"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      )
    )
  );
}

/// Complete AEAD routine list merged into `xa-air-rt-w1d-routines`.
[[nodiscard]] AlVal xa_air_rt_w1d_aead_routines() {
  return xa_append_fast(
    xa_air_rt_w1d_aead_aes_sw(),
    xa_append_fast(
      xa_air_rt_w1d_aead_ghash_sw(),
      xa_append_fast(
        xa_air_rt_w1d_aead_gcm_sw(),
        xa_append_fast(
          xa_air_rt_w1d_aead_chacha_sw(),
          xa_append_fast(
            xa_air_rt_w1d_aead_poly1305(),
            xa_append_fast(
              xa_air_rt_w1d_aead_aes_dispatch(),
              xa_append_fast(
                xa_air_rt_w1d_aead_aes_builtins(),
                xa_append_fast(
                  xa_air_rt_w1d_aead_cc_builtins(),
                  xa_append_fast(
                    xa_air_rt_w1d_keccak_routines(),
                    xa_append_fast(
                      xa_air_rt_w1d_pq_ntt_routines(),
                      xa_append_fast(xa_air_rt_w1d_sha512_routines(), xa_air_rt_w1d_ecc_routines())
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

