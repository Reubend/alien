// [Alien pure view (cpp) | 20 fns, 0 structs | 15 effectful]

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

using AlMap = std::unordered_map<AlVal, AlVal>;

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
inline int64_t al_fx_wrap(uint64_t u) { return static_cast<int64_t>(u << 3) >> 3; }
template <typename A, typename B> inline auto al_fx_sub(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) - static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) - AlVal(b); }
}
template <typename A, typename B> inline bool al_eq(const A& a, const B& b) {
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
  else if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) return static_cast<int64_t>(a) == static_cast<int64_t>(b);
  else if constexpr (std::is_floating_point_v<DA> && std::is_floating_point_v<DB>) return static_cast<double>(a) == static_cast<double>(b);
  else if constexpr (std::is_convertible_v<DA, std::string_view> && std::is_convertible_v<DB, std::string_view>) return std::string_view(a) == std::string_view(b);
  else if constexpr (std::is_same_v<DA, DB> && requires { a == b; }) return a == b;
  else if constexpr (std::is_same_v<DA, AlVal> || std::is_same_v<DB, AlVal>) return AlVal(a) == AlVal(b);
  else { (void)a; (void)b; return false; }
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
template <typename M, typename K> inline auto al_get(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    auto it = m.find(static_cast<typename DM::key_type>(k));
    return it != m.end() ? it->second : typename DM::mapped_type{};
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_get(*mp, k);
    return AlVal{};
  } else { (void)m; (void)k; return AlVal{}; }
}
template <typename M, typename K, typename V> inline auto al_put(const M& m, const K& k, const V& v) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    DM r = m; r[static_cast<typename DM::key_type>(k)] = static_cast<typename DM::mapped_type>(v); return r;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_put(*mp, k, v);
    return AlMap{{AlVal(k), AlVal(v)}};
  } else if constexpr (requires { m.size(); m[std::size_t{0}]; typename DM::value_type; } && !std::is_same_v<DM, std::string>) {
    DM r = m; const int64_t idx = al_int(k);
    if (idx >= 0 && idx < static_cast<int64_t>(r.size())) r[static_cast<std::size_t>(idx)] = static_cast<typename DM::value_type>(v);
    return r;
  } else { (void)m; (void)k; (void)v; return AlMap{}; }
}

[[nodiscard]] AlVal xao_st_t15_nest(int64_t n);

/// Run the guarded optimizer on a source text with an explicit certifying mode and literal-get switch, returning
/// `(vec ok out rewritten verified)`; `ok` is nil when the text does not parse.
// local
// effects: (!fs-ro !try)
[[nodiscard]] std::vector<AlVal> xao_st_t15_run(std::string src, auto laws, bool rlc, bool litget) {
  const auto pres = xao_parse_lisp(src);
  if (al_is_null(al_head(pres))) {
    return std::vector<AlVal>{nullptr, al_tail(pres), int64_t{0}, int64_t{0}};
  } else {
    const auto forms = al_tail(pres);
    const auto [oforms, sv, _crecs] = xao_optimize_program_guarded_res_lg(
      forms,
      laws,
      int64_t{4},
      int64_t{250},
      rlc,
      xao_mg_resolve(forms, ".", nullptr),
      litget
    );
    return std::vector<AlVal>{true, xao_format_out(oforms), al_at_c<1>(sv), al_at_c<2>(sv)};
  }
}

/// Text assertion over one guarded run: every `present` needle survives, no `absent` needle appears, and exactly
/// `rc` defs are rewritten (`vc` of them verified, the rest using trusted custom laws).
// local
// effects: (!io !fs-ro !try)
[[nodiscard]] bool xao_st_t15_check(std::string name, std::string src, std::vector<std::string> present, std::vector<std::string> absent, int64_t rc, int64_t vc, auto laws, bool rlc, bool litget) {
  const auto r = xao_st_t15_run(src, laws, rlc, litget);
  const auto out = al_at_c<1>(r);
  const auto pass = al_and(
    al_at_c<0>(r),
    [&]() -> AlVal {
      return al_and(
        xao_st_t12_all_in_p(out, present),
        [&]() -> AlVal {
          return al_and(
            xao_st_t12_none_in_p(out, absent),
            [&]() -> AlVal {
              return ((al_at_c<2>(r) == rc) && (al_at_c<3>(r) == vc));
            }
          );
        }
      );
    }
  );
  return al_truthy(xao_st_report(
    name,
    pass,
    al_cat(out, " (rewritten=", al_str(al_at_c<2>(r)), " verified=", al_str(al_at_c<3>(r)), ")")
  ));
}

/// Default-mode shorthand of xao-st-t15-check (literal-get law on, no Lean certificate).
// local
// effects: (!io !fs-ro !try)
[[nodiscard]] bool xao_st_t15_chk(std::string name, std::string src, std::vector<std::string> present, std::vector<std::string> absent, int64_t rc, auto laws) {
  return xao_st_t15_check(name, src, present, absent, rc, rc, laws, false, true);
}

/// The builtin laws plus one trusted custom law, `(- (+ x 1) 1) -> x`, which is wrong for floats: it fires on
/// untyped values and must never fire on an `int`/`num`-tainted operand.
// local
[[nodiscard]] AlVal xao_st_t15_claws(auto laws) {
  const auto r = xao_parse_law_forms(
    sexp(
      sexp(
        al_sym("law"),
        al_sym("t15-addsub1"),
        sexp(al_sym("x")),
        sexp(al_sym("-"), sexp(al_sym("+"), al_sym("x"), int64_t{1}), int64_t{1}),
        al_sym("x")
      )
    )
  );
  if (al_is_null(al_head(r))) {
    return laws;
  } else {
    return xao_append_fast(laws, al_tail(r));
  }
}

/// A sibling def that always folds, so a kept-verbatim def is told apart from a program kept whole.
// local
[[nodiscard]] std::string xao_st_t15_sib() {
  return "(def sib ((x i64)) -> i64 (fx+ 3 4))\n";
}

/// Source of the accepted trait program: an N-ary trait and impls, a parameterized impl binding an associated type,
/// `:where` constraints including an equality, and impl members that still fold.
// local
[[nodiscard]] std::string xao_st_t15_trait_src() {
  return al_cat("(trait (Convert a b) (convert ((x a)) -> b))\n", "(impl (Convert i64 str) (def convert ((x i64)) -> str (number-to-string (fx+ x (fx+ 1 2)))))\n", "(trait (Seq c) (:type Elem Show) (seq-len ((xs c)) -> i64) (seq-head ((xs c)) -> (? Elem)))\n", "(impl (a) (Seq (list a)) (:type Elem a) (def seq-len ((xs (list a))) -> i64 (fx* (fx+ 1 1) 1)) ", "(def seq-head ((xs (list a))) -> (? a) (if (null xs) nil (car xs))))\n", "(impl ((a Show) (b Show)) (Convert (pair a b) str) (def convert ((x (pair a b))) -> str (number-to-string (fx+ 2 2))))\n", "(impl (Seq str) (:type Elem i64) (def seq-len ((xs str)) -> i64 (fx- 9 1)) (def seq-head ((xs str)) -> (? i64) nil))\n", "(def (to-pair a b :where (Convert a b)) ((x a)) -> (pair a b) (cons x (convert x)))\n", "(def (first-or c :where (Seq c)) ((xs c) (d (Elem c))) -> (Elem c) (let ((h (seq-head xs))) (if (null h) d h)))\n", "(def (sum-seq c :where (Seq c) (= (Elem c) i64)) ((xs c)) -> i64 (fx+ (seq-len xs) (fx* 2 3)))\n", xao_st_t15_sib());
}

/// Wave-T15 trait acceptance: every new form is kept verbatim while the defs and impl members around it optimize.
// local
// effects: (!io !fs-ro !try)
[[nodiscard]] bool xao_st_t15_traits_ok(auto laws) {
  return al_truthy(xao_all_pass(
    xao_st_t15_chk(
      "t15-nary-trait-impl-where-accepted",
      xao_st_t15_trait_src(),
      std::vector<std::string>{
        "(trait (convert a b) (convert ((x a)) -> b))",
        "(number-to-string (fx+ x 3))",
        "(impl (a) (seq (list a)) (:type elem a)",
        "(def seq-len ((xs (list a))) -> i64 2)",
        "(impl ((a show) (b show)) (convert (pair a b) str) (def convert ((x (pair a b))) -> str (number-to-string 4)))",
        "(def seq-len ((xs str)) -> i64 8)",
        "(def (sum-seq c :where (seq c) (= (elem c) i64)) ((xs c)) -> i64 (fx+ (seq-len xs) 6))",
        "(def (to-pair a b :where (convert a b))",
        "(def sib ((x i64)) -> i64 7)",
      },
      {},
      int64_t{6},
      laws
    ),
    xao_st_report(
      "t15-shared-pimpl-rule",
      al_and(
        xao_opt_param_impl_form_p(
          sexp(
            al_sym("impl"),
            sexp(al_sym("a")),
            sexp(al_sym("seq"), sexp(al_sym("list"), al_sym("a"))),
            sexp(
              al_sym("def"),
              al_sym("f"),
              sexp(sexp(al_sym("x"), al_sym("i64"))),
              al_sym("->"),
              al_sym("i64"),
              al_sym("x")
            )
          )
        ),
        [&]() -> AlVal {
          return al_and(
            xao_opt_impl_form_p(
              sexp(
                al_sym("impl"),
                sexp(al_sym("seq"), al_sym("str")),
                sexp(al_sym(":type"), al_sym("elem"), al_sym("i64")),
                sexp(
                  al_sym("def"),
                  al_sym("f"),
                  sexp(sexp(al_sym("x"), al_sym("i64"))),
                  al_sym("->"),
                  al_sym("i64"),
                  al_sym("x")
                )
              )
            ),
            [&]() -> AlVal {
              return al_and(
                xao_opt_impl_form_p(
                  sexp(
                    al_sym("impl"),
                    sexp(al_sym("tr"), al_sym("i64")),
                    sexp(
                      al_sym("def-"),
                      al_sym("f"),
                      sexp(sexp(al_sym("x"), al_sym("i64"))),
                      al_sym("->"),
                      al_sym("i64"),
                      al_sym("x")
                    )
                  )
                ),
                [&]() -> AlVal {
                  return al_and(
                    xao_opt_impl_form_p(
                      sexp(
                        al_sym("impl"),
                        sexp(al_sym("tr"), al_sym("i64")),
                        sexp(
                          al_sym("defun-local"),
                          al_sym("f"),
                          sexp(sexp(al_sym("x"), al_sym("i64"))),
                          al_sym("->"),
                          al_sym("i64"),
                          al_sym("x")
                        )
                      )
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xao_opt_impl_form_p(sexp(al_sym("impl"), sexp(al_sym("convert"), al_sym("i64"), al_sym("str")))),
                        [&]() -> AlVal {
                          return (al_is_null(xao_opt_impl_form_p(
                              sexp(
                                al_sym("impl"),
                                sexp(al_sym("a")),
                                sexp(al_sym("seq"), sexp(al_sym("list"), al_sym("a"))),
                                sexp(
                                  al_sym("def"),
                                  al_sym("f"),
                                  sexp(sexp(al_sym("x"), al_sym("i64"))),
                                  al_sym("->"),
                                  al_sym("i64"),
                                  al_sym("x")
                                )
                              )
                            )) &&
                            al_is_null(xao_opt_param_impl_form_p(
                              sexp(
                                al_sym("impl"),
                                sexp(al_sym("tr"), al_sym("i64")),
                                sexp(
                                  al_sym("def-"),
                                  al_sym("f"),
                                  sexp(sexp(al_sym("x"), al_sym("i64"))),
                                  al_sym("->"),
                                  al_sym("i64"),
                                  al_sym("x")
                                )
                              )
                            )) &&
                            al_is_null(xao_opt_param_impl_form_p(
                              sexp(
                                al_sym("impl"),
                                sexp(al_sym("a"), al_sym("a")),
                                sexp(al_sym("seq"), sexp(al_sym("pair"), al_sym("a"), al_sym("a"))),
                                sexp(
                                  al_sym("def"),
                                  al_sym("f"),
                                  sexp(sexp(al_sym("x"), al_sym("i64"))),
                                  al_sym("->"),
                                  al_sym("i64"),
                                  al_sym("x")
                                )
                              )
                            )));
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      ),
      "parameterized iff the third element is a non-def, non-keyword headed list"
    ),
    xao_st_report(
      "t15-header-where-grammar",
      al_and(
        xao_fn_hdr_valid_p(
          sexp(
            al_sym("f"),
            al_sym("a"),
            al_sym("b"),
            al_sym(":where"),
            sexp(al_sym("convert"), al_sym("a"), al_sym("b"))
          )
        ),
        [&]() -> AlVal {
          return al_and(
            xao_fn_hdr_valid_p(
              sexp(
                al_sym("f"),
                al_sym("c"),
                al_sym(":where"),
                sexp(al_sym("seq"), al_sym("c")),
                sexp(al_sym("="), sexp(al_sym("elem"), al_sym("c")), al_sym("i64"))
              )
            ),
            [&]() -> AlVal {
              return (al_equal(xao_fn_hdr_tparams(
                  sexp(
                    al_sym("f"),
                    al_sym("a"),
                    al_sym("b"),
                    al_sym(":where"),
                    sexp(al_sym("convert"), al_sym("a"), al_sym("b"))
                  )
                ), sexp(al_sym("a"), al_sym("b"))) &&
                al_is_null(xao_fn_hdr_valid_p(sexp(al_sym("f"), al_sym("a"), al_sym(":where")))) &&
                al_is_null(xao_fn_hdr_valid_p(sexp(al_sym("f"), al_sym(":where"), sexp(al_sym("seq"), al_sym("c"))))) &&
                al_is_null(xao_fn_hdr_valid_p(sexp(al_sym("f"), al_sym("a"), al_sym(":foo")))) &&
                al_is_null(xao_fn_hdr_valid_p(
                  sexp(
                    al_sym("f"),
                    al_sym("a"),
                    al_sym(":where"),
                    sexp(al_sym("seq"), al_sym("c")),
                    int64_t{3}
                  )
                )) &&
                al_is_null(xao_fn_hdr_valid_p(
                  sexp(
                    al_sym("f"),
                    al_sym("a"),
                    al_sym(":where"),
                    sexp(al_sym("="), al_sym("elem"), al_sym("i64"))
                  )
                )) &&
                al_is_null(xao_fn_hdr_valid_p(sexp(al_sym("f"), al_sym("a"), al_sym(":where"), sexp(al_sym(":seq"), al_sym("a"))))));
            }
          );
        }
      ),
      ":where needs a constraint, keywords are never type parameters"
    )
  ));
}

/// Wave-T15 trait rejections: a def with a malformed header is kept verbatim while its sibling folds; an unreadable
/// trait or impl, or a reserved space-led declaration, keeps the whole program verbatim.
// local
// effects: (!io !fs-ro !try)
[[nodiscard]] bool xao_st_t15_traits_rej(auto laws) {
  return al_truthy(xao_all_pass(
    xao_st_t15_chk(
      "t15-where-empty-and-keyword-param-def-kept",
      al_cat("(def (f a :where) ((x a)) -> i64 (fx+ 1 2))\n(def (g a :foo) ((x a)) -> i64 (fx+ 1 2))\n", xao_st_t15_sib()),
      std::vector<std::string>{
        "(def (f a :where) ((x a)) -> i64 (fx+ 1 2))",
        "(def (g a :foo) ((x a)) -> i64 (fx+ 1 2))",
        "(def sib ((x i64)) -> i64 7)",
      },
      {},
      int64_t{1},
      laws
    ),
    xao_st_t15_chk(
      "t15-dup-trait-param-program-kept",
      al_cat("(trait (C a a) (foo ((x a)) -> a))\n", xao_st_t15_sib()),
      std::vector<std::string>{"(fx+ 3 4)"},
      {},
      int64_t{0},
      laws
    ),
    xao_st_t15_chk(
      "t15-space-led-trait-program-kept",
      al_cat("(trait (| c| a) (foo ((x a)) -> a))\n", xao_st_t15_sib()),
      std::vector<std::string>{"(fx+ 3 4)"},
      {},
      int64_t{0},
      laws
    ),
    xao_st_t15_chk(
      "t15-space-led-assoc-program-kept",
      al_cat("(trait (C a) (:type | e|) (foo ((x a)) -> a))\n", xao_st_t15_sib()),
      std::vector<std::string>{"(fx+ 3 4)"},
      {},
      int64_t{0},
      laws
    ),
    xao_st_t15_chk(
      "t15-space-led-struct-program-kept",
      al_cat("(struct | rec:c| (x i64))\n", xao_st_t15_sib()),
      std::vector<std::string>{"(fx+ 3 4)"},
      {},
      int64_t{0},
      laws
    ),
    xao_st_t15_chk(
      "t15-space-led-impl-target-program-kept",
      al_cat("(impl (Show | rec:c|) (def shw ((v i64)) -> str \"x\"))\n", xao_st_t15_sib()),
      std::vector<std::string>{"(fx+ 3 4)"},
      {},
      int64_t{0},
      laws
    ),
    xao_st_t15_chk(
      "t15-record-impl-target-program-kept",
      al_cat("(impl (Show (record (:a i64))) (def shw ((v i64)) -> str \"x\"))\n", xao_st_t15_sib()),
      std::vector<std::string>{"(fx+ 3 4)"},
      {},
      int64_t{0},
      laws
    ),
    xao_st_t15_chk(
      "t15-keyword-trait-param-program-kept",
      al_cat("(trait (C :a) (foo ((x i64)) -> i64))\n", xao_st_t15_sib()),
      std::vector<std::string>{"(fx+ 3 4)"},
      {},
      int64_t{0},
      laws
    ),
    xao_st_t15_chk(
      "t15-nary-trait-method-shadows-builtin",
      al_cat("(trait (C a b) (car ((x a)) -> b))\n(def h () (car (cons 1 2)))\n", xao_st_t15_sib()),
      std::vector<std::string>{"(def h nil (car (cons 1 2)))", "(def sib ((x i64)) -> i64 7)"},
      {},
      int64_t{1},
      laws
    ),
    xao_st_t15_chk(
      "t15-nary-impl-member-shadows-builtin",
      al_cat("(trait (C a b) (foo ((x a)) -> b))\n(impl (C i64 str) (def car ((x i64)) -> str \"c\"))\n", "(def h () (car (cons 1 2)))\n", xao_st_t15_sib()),
      std::vector<std::string>{"(def h nil (car (cons 1 2)))", "(def sib ((x i64)) -> i64 7)"},
      {},
      int64_t{1},
      laws
    )
  ));
}

/// Wave-T15 record grammar at the type-expression level.
// local
// effects: !io
[[nodiscard]] bool xao_st_t15_rec_grammar() {
  const auto rs = al_put(AlMap{}, "r", true);
  return al_truthy(xao_st_report(
    "t15-record-type-grammar",
    al_and(
      xao_type_expr_p_with(
        sexp(
          al_sym("record"),
          sexp(al_sym(":host"), al_sym("str")),
          sexp(al_sym(":port"), al_sym("i64")),
          sexp(al_sym(":timeout"), al_sym(":opt"), al_sym("i64"))
        ),
        nullptr,
        true
      ),
      [&]() -> AlVal {
        return al_and(
          xao_type_expr_p_with(sexp(al_sym("record")), nullptr, true),
          [&]() -> AlVal {
            return al_and(
              xao_type_expr_p_with(sexp(al_sym("record"), al_sym("&open")), nullptr, true),
              [&]() -> AlVal {
                return al_and(
                  xao_type_expr_p_with(
                    sexp(
                      al_sym("record"),
                      sexp(al_sym(":host"), al_sym("str")),
                      al_sym("&open"),
                      al_sym("r")
                    ),
                    rs,
                    true
                  ),
                  [&]() -> AlVal {
                    return al_and(
                      xao_type_expr_p_with(
                        sexp(al_sym("!record"), sexp(al_sym(":n"), al_sym("i64"))),
                        nullptr,
                        true
                      ),
                      [&]() -> AlVal {
                        return al_and(
                          xao_type_expr_p_with(
                            sexp(
                              al_sym("record"),
                              sexp(
                                al_sym(":inner"),
                                sexp(al_sym("record"), sexp(al_sym(":z"), sexp(al_sym("?"), al_sym("bool"))))
                              )
                            ),
                            nullptr,
                            true
                          ),
                          [&]() -> AlVal {
                            return al_and(
                              al_is_null(xao_type_expr_p_with(
                                sexp(
                                  al_sym("record"),
                                  sexp(al_sym(":host"), al_sym("str")),
                                  al_sym("&open"),
                                  al_sym("r")
                                ),
                                nullptr,
                                true
                              )),
                              [&]() -> AlVal {
                                return al_and(
                                  al_is_null(xao_type_expr_p_with(
                                    sexp(
                                      al_sym("record"),
                                      sexp(al_sym(":a"), al_sym("i64")),
                                      sexp(al_sym(":a"), al_sym("str"))
                                    ),
                                    nullptr,
                                    true
                                  )),
                                  [&]() -> AlVal {
                                    return al_and(
                                      al_is_null(xao_type_expr_p_with(
                                        sexp(
                                          al_sym("record"),
                                          sexp(al_sym(":a"), al_sym("i64")),
                                          sexp(al_sym(":a"), al_sym("str"))
                                        ),
                                        nullptr,
                                        true
                                      )),
                                      [&]() -> AlVal {
                                        return al_and(
                                          al_is_null(xao_type_expr_p_with(
                                            sexp(al_sym("record"), sexp(al_sym("host"), al_sym("str"))),
                                            nullptr,
                                            true
                                          )),
                                          [&]() -> AlVal {
                                            return al_and(
                                              al_is_null(xao_type_expr_p_with(sexp(al_sym("record"), sexp(al_sym(":host"))), nullptr, true)),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  al_is_null(xao_type_expr_p_with(
                                                    sexp(al_sym("record"), sexp(al_sym(":host"), al_sym(":opt"))),
                                                    nullptr,
                                                    true
                                                  )),
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      al_is_null(xao_type_expr_p_with(
                                                        sexp(al_sym("record"), sexp(al_sym(":host"), al_sym("str"), al_sym("i64"))),
                                                        nullptr,
                                                        true
                                                      )),
                                                      [&]() -> AlVal {
                                                        return al_and(
                                                          al_is_null(xao_type_expr_p_with(
                                                            sexp(al_sym("record"), al_sym("&open"), sexp(al_sym(":host"), al_sym("str"))),
                                                            nullptr,
                                                            true
                                                          )),
                                                          [&]() -> AlVal {
                                                            return al_and(
                                                              al_is_null(xao_type_expr_p_with(
                                                                sexp(al_sym("record"), sexp(al_sym(":"), al_sym("str"))),
                                                                nullptr,
                                                                true
                                                              )),
                                                              [&]() -> AlVal {
                                                                return al_and(
                                                                  al_is_null(xao_type_expr_p_with(
                                                                    sexp(al_sym("list"), sexp(al_sym("!record"), sexp(al_sym(":a"), al_sym("i64")))),
                                                                    nullptr,
                                                                    true
                                                                  )),
                                                                  [&]() -> AlVal {
                                                                    return al_and(
                                                                      al_is_null(xao_type_expr_p_with(al_sym("record"), nullptr, true)),
                                                                      [&]() -> AlVal {
                                                                        return al_and(
                                                                          al_is_null(xao_type_expr_p_with(al_sym(" rec:c"), nullptr, true)),
                                                                          [&]() -> AlVal {
                                                                            return al_and(
                                                                              al_is_null(xao_type_expr_p_with(xao_st_t15_nest(int64_t{17}), nullptr, true)),
                                                                              [&]() -> AlVal {
                                                                                return al_and(
                                                                                  xao_type_expr_p_with(xao_st_t15_nest(int64_t{16}), nullptr, true),
                                                                                  [&]() -> AlVal {
                                                                                    return al_and(
                                                                                      xao_reserved_type_alias_name_p("record"),
                                                                                      [&]() -> AlVal {
                                                                                        return xao_reserved_type_alias_name_p(" rec:c");
                                                                                      }
                                                                                    );
                                                                                  }
                                                                                );
                                                                              }
                                                                            );
                                                                          }
                                                                        );
                                                                      }
                                                                    );
                                                                  }
                                                                );
                                                              }
                                                            );
                                                          }
                                                        );
                                                      }
                                                    );
                                                  }
                                                );
                                              }
                                            );
                                          }
                                        );
                                      }
                                    );
                                  }
                                );
                              }
                            );
                          }
                        );
                      }
                    );
                  }
                );
              }
            );
          }
        );
      }
    ),
    "fields, optional keys, rows, uniqueness, nesting cap and reserved names"
  ));
}

/// A record type nested `n` deep through one field.
// local
[[nodiscard]] AlVal xao_st_t15_nest(int64_t n) {
  if (n <= int64_t{1}) {
    return sexp(al_sym("record"), sexp(al_sym(":z"), al_sym("i64")));
  } else {
    return al_list(
      al_sym("record"),
      al_list(al_sym(":z"), xao_st_t15_nest(al_fx_sub(n, int64_t{1})))
    );
  }
}

/// Wave-T15 record acceptance: aliases of records, refined fields, optional keys and rows are accepted and bodies
/// still fold; malformed record annotations keep only their own def.
// local
// effects: (!io !fs-ro !try)
[[nodiscard]] bool xao_st_t15_records(auto laws) {
  return al_truthy(xao_all_pass(
    xao_st_t15_chk(
      "t15-record-alias-program-optimizes",
      al_cat("(type Port (i64 p (and (>= p 1) (<= p 65535))))\n", "(type Config (record (:host str) (:port Port) (:tls (? bool)) (:timeout :opt i64)))\n", "(def endpoint ((c Config)) -> str (cat (get c ':host) (number-to-string (fx+ 1 2))))\n", "(def (get-host r) ((cfg (record (:host str) &open r))) -> str (cat (get cfg ':host) (number-to-string (fx+ 1 2))))\n", "(def bump ((c (!record (:n i64)))) -> (!record (:n i64)) (put c ':n (fx* 2 3)))\n", xao_st_t15_sib()),
      std::vector<std::string>{
        "(type config (record (:host str) (:port port) (:tls (? bool)) (:timeout :opt i64)))",
        "(number-to-string 3)",
        "-> str (cat (get cfg ':host) (number-to-string 3)))",
        "(put c ':n 6)",
        "(def sib ((x i64)) -> i64 7)",
      },
      {},
      int64_t{4},
      laws
    ),
    xao_st_t15_chk(
      "t15-malformed-record-def-kept",
      al_cat("(def f ((c (record (:a i64) (:a i64)))) -> i64 (fx+ 1 2))\n", "(def g ((c (record (:a i64) &open r))) -> i64 (fx+ 1 2))\n", "(def h ((c (list (!record (:a i64))))) -> i64 (fx+ 1 2))\n", "(def k ((c record)) -> i64 (fx+ 1 2))\n", xao_st_t15_sib()),
      std::vector<std::string>{
        "(def f ((c (record (:a i64) (:a i64)))) -> i64 (fx+ 1 2))",
        "(def g ((c (record (:a i64) &open r))) -> i64 (fx+ 1 2))",
        "(def h ((c (list (!record (:a i64))))) -> i64 (fx+ 1 2))",
        "(def k ((c record)) -> i64 (fx+ 1 2))",
        "(def sib ((x i64)) -> i64 7)",
      },
      {},
      int64_t{1},
      laws
    ),
    xao_st_t15_chk(
      "t15-type-named-record-program-kept",
      al_cat("(type record i64)\n", xao_st_t15_sib()),
      std::vector<std::string>{"(fx+ 3 4)"},
      {},
      int64_t{0},
      laws
    )
  ));
}

/// Source of the taint program: every `t*` def reads a value that may be a BigInt or float through a record field or
/// an associated type projection, every `u*` def reads only fixnum-or-untyped values.
// local
[[nodiscard]] std::string xao_st_t15_taint_src() {
  return al_cat("(type Config (record (:host str) (:port i64) (:n :opt int)))\n", "(type Deep (record (:j (record (:z num)))))\n", "(type Plain (record (:host str) (:port i64)))\n", "(struct Box (cfg (record (:v int))))\n", "(trait (Seq c) (:type Elem) (seq-head ((xs c)) -> (? Elem)))\n", "(impl (Seq str) (:type Elem int) (def seq-head ((xs str)) -> (? int) nil) ", "(def peek ((e Elem)) -> any (- (+ e 1) 1)))\n", "(def t1 ((c Config)) -> any (- (+ (get c ':n) 1) 1))\n", "(def t2 ((c Deep)) -> any (- (+ (get (get c ':j) ':z) 1) 1))\n", "(def (t3 c :where (Seq c)) ((xs c) (d (Elem c))) -> any (- (+ d 1) 1))\n", "(def t4 ((c (? Config))) -> any (- (+ (get c ':n) 1) 1))\n", "(def t5 ((b Box)) -> any (- (+ (get (box-cfg b) ':v) 1) 1))\n", "(def mk () -> (record (:v num)) (map ':v 1.5))\n", "(def t6 () -> any (- (+ (get (mk) ':v) 1) 1))\n", "(def t7 ((c Config)) -> any (let ((d c)) (- (+ (get d ':n) 1) 1)))\n", "(def t8 ((c (list (record (:k int))))) -> any (- (+ (get (car c) ':k) 1) 1))\n", "(def u1 ((c Plain)) -> any (- (+ (get c ':port) 1) 1))\n", "(def u2 (x) (- (+ x 1) 1))\n");
}

/// Wave-T15 taint safety: the trusted float-unsound custom law fires on the `u*` defs and never on a `t*` def or the
/// impl member reading an associated type.
// local
// effects: (!io !fs-ro !try)
[[nodiscard]] bool xao_st_t15_taint(auto laws) {
  return xao_st_t15_check(
    "t15-int-num-taint-through-records-and-assoc",
    xao_st_t15_taint_src(),
    std::vector<std::string>{
      "(def peek ((e elem)) -> any (- (+ e 1) 1))",
      "(def t1 ((c config)) -> any (- (+ (get c ':n) 1) 1))",
      "(def t2 ((c deep)) -> any (- (+ (get (get c ':j) ':z) 1) 1))",
      "(def (t3 c :where (seq c)) ((xs c) (d (elem c))) -> any (- (+ d 1) 1))",
      "(def t4 ((c (? config))) -> any (- (+ (get c ':n) 1) 1))",
      "(def t5 ((b box)) -> any (- (+ (get (box-cfg b) ':v) 1) 1))",
      "(def t6 nil -> any (- (+ (get (mk) ':v) 1) 1))",
      "(let ((d c)) (- (+ (get d ':n) 1) 1))",
      "(def t8 ((c (list (record (:k int))))) -> any (- (+ (get (car c) ':k) 1) 1))",
      "(def u1 ((c plain)) -> any (get c ':port))",
      "(def u2 (x) x)",
    },
    {},
    int64_t{2},
    int64_t{0},
    xao_st_t15_claws(laws),
    false,
    true
  );
}

/// Wave-T15 taint classification at the declared-kind level.
// local
// effects: !io
[[nodiscard]] bool xao_st_t15_taint_kinds() {
  const auto al = al_put(al_put(AlMap{}, "cfg", std::vector<AlVal>{
    al_sym("alias"),
    nullptr,
    sexp(al_sym("record"), sexp(al_sym(":n"), al_sym("int"))),
  }), xao_t15_assoc_key("elem"), std::vector<AlVal>{al_sym("alias"), nullptr, al_sym("num")});
  return al_truthy(xao_st_report(
    "t15-declared-kind-taint",
    (al_eq(xao_declared_type_kind_al(sexp(al_sym("record"), sexp(al_sym(":n"), al_sym("int"))), al), al_sym("num")) &&
      al_eq(xao_declared_type_kind_al(
        sexp(al_sym("record"), sexp(al_sym(":n"), al_sym(":opt"), al_sym("number"))),
        al
      ), al_sym("num")) &&
      al_eq(xao_declared_type_kind_al(al_sym("cfg"), al), al_sym("num")) &&
      al_eq(xao_declared_type_kind_al(sexp(al_sym("?"), al_sym("cfg")), al), al_sym("num")) &&
      al_eq(xao_declared_type_kind_al(sexp(al_sym("elem"), al_sym("c")), al), al_sym("num")) &&
      al_eq(xao_declared_type_kind_al(sexp(al_sym("m/elem"), al_sym("c")), al), al_sym("num")) &&
      al_eq(xao_declared_type_kind_al(al_sym("elem"), al), al_sym("num")) &&
      al_eq(xao_declared_type_kind(
        sexp(
          al_sym("!record"),
          sexp(al_sym(":a"), sexp(al_sym("record"), sexp(al_sym(":b"), al_sym("int"))))
        )
      ), al_sym("num")) &&
      al_is_null(xao_declared_type_kind_al(
        sexp(
          al_sym("record"),
          sexp(al_sym(":n"), al_sym("i64")),
          sexp(al_sym(":s"), al_sym("str"))
        ),
        al
      )) &&
      al_is_null(xao_declared_type_kind_al(sexp(al_sym("list"), al_sym("i64")), al)) &&
      al_eq(xao_decl_result_taint_kind_al(
        sexp(al_sym("record"), sexp(al_sym(":v"), al_sym("int"))),
        al
      ), al_sym("ret-num"))),
    "records reaching int/num and every projection fail closed; fixnum-only records do not"
  ));
}

/// Wave-T15 literal-get positives: map literals, make-map and put chains and map-get fold when every discarded value
/// is pure and total; an impure selected value is kept (its effect still runs).
// local
// effects: (!io !fs-ro !try)
[[nodiscard]] bool xao_st_t15_litget_ok(auto laws) {
  return xao_st_t15_chk(
    "t15-litget-folds",
    al_cat("(def a1 () -> i64 (get (map ':a 1 ':b 2) ':b))\n", "(def a2 ((x i64)) -> i64 (map-get (map-put (map-put (make-map) ':a x) ':b 3) ':a))\n", "(def a3 ((x i64) (y i64)) -> i64 (get (put (map ':a y) ':b x) ':b))\n", "(def a4 ((x i64)) -> any (get (map ':a (print x) ':b \"s\") ':a))\n", "(def a5 ((x i64)) -> any (get (map 'p x 'q nil) 'p))\n"),
    std::vector<std::string>{
      "(def a1 nil -> i64 2)",
      "(def a2 ((x i64)) -> i64 x)",
      "(def a3 ((x i64) (y i64)) -> i64 x)",
      "(def a4 ((x i64)) -> any (print x))",
      "(def a5 ((x i64)) -> any x)",
    },
    {},
    int64_t{5},
    laws
  );
}

/// Wave-T15 literal-get negatives: duplicate and case-folded duplicate keys, non-literal keys, absent keys, impure or
/// trapping discarded values and every kind of shadowing keep the get untouched.
// local
// effects: (!io !fs-ro !try)
[[nodiscard]] bool xao_st_t15_litget_rej(auto laws) {
  return xao_st_t15_chk(
    "t15-litget-totality-and-shadow-safety",
    al_cat("(def n1 ((x i64)) -> any (get (map ':a x ':a 2) ':a))\n", "(def n2 ((x i64)) -> any (get (map '|K| x 'k 2 ':b 3) ':b))\n", "(def n3 ((x i64) (k sym)) -> any (get (map k x ':b 2) ':b))\n", "(def n4 ((x i64)) -> any (get (map ':a x) ':zz))\n", "(def n5 ((x i64)) -> any (get (map ':a (print x) ':b 2) ':b))\n", "(def n6 ((x any)) -> any (get (map ':a (car x) ':b 2) ':b))\n", "(def n7 ((x i64) (get any)) -> any (get (map ':a x) ':a))\n", "(def n8 ((x i64)) -> any (let ((map (lambda (k v) 5))) (get (map ':a x) ':a)))\n", "(def n9 ((x i64)) -> any (get (map ':a x ':b (sys-time-ns)) ':a))\n", "(def n10 ((x i64)) -> any (get (map ':a x ':b 2) (quote :a) 7))\n", "(def n11 ((x i64)) -> any (quote (get (map ':a x) ':a)))\n"),
    std::vector<std::string>{
      "(get (map ':a x ':a 2) ':a)",
      "(get (map 'k x 'k 2 ':b 3) ':b)",
      "(get (map k x ':b 2) ':b)",
      "(get (map ':a x) ':zz)",
      "(get (map ':a (print x) ':b 2) ':b)",
      "(get (map ':a (car x) ':b 2) ':b)",
      "(def n7 ((x i64) (get any)) -> any (get (map ':a x) ':a))",
      "(let ((map (lambda (k v) 5))) (get (map ':a x) ':a))",
      "(get (map ':a x ':b (sys-time-ns)) ':a)",
      "(get (map ':a x ':b 2) ':a 7)",
      "'(get (map ':a x) ':a)",
    },
    {},
    int64_t{0},
    laws
  );
}

/// Wave-T15 literal-get under the certifying paths and against a top-level shadow: the law never fires under the
/// Lean-certificate mode, under `--equiv-orig`, or when a program redefines a builtin it relies on.
// local
// effects: (!io !fs-ro !try)
[[nodiscard]] bool xao_st_t15_litget_modes(auto laws) {
  const auto src = "(def a1 () -> i64 (get (map ':a 1 ':b 2) ':b))\n";
  return al_truthy(xao_all_pass(
    xao_st_t15_check(
      "t15-litget-off-under-lean-cert",
      src,
      std::vector<std::string>{"(get (map ':a 1 ':b 2) ':b)"},
      {},
      int64_t{0},
      int64_t{0},
      laws,
      true,
      true
    ),
    xao_st_t15_check(
      "t15-litget-off-under-equiv-orig",
      src,
      std::vector<std::string>{"(get (map ':a 1 ':b 2) ':b)"},
      {},
      int64_t{0},
      int64_t{0},
      laws,
      false,
      false
    ),
    xao_st_t15_chk(
      "t15-litget-off-when-top-level-shadowed",
      al_cat("(def make-map () 7)\n", src),
      std::vector<std::string>{"(get (map ':a 1 ':b 2) ':b)"},
      {},
      int64_t{0},
      laws
    ),
    xao_st_report(
      "t15-equiv-orig-flag-parsed",
      [&]() -> AlVal {
        const auto r = xao_parse_args_loop(al_list("--file", "x.aln", "--equiv-orig"), xao_default_opts());
        return al_and(al_head(r), [&]() -> AlVal { return al_eq(al_get(al_tail(r), "equiv-orig"), true); });
      }(),
      "--equiv-orig is a boolean alien-opt flag"
    ),
    xao_st_report(
      "t15-litget-flag-reserved",
      al_and(
        al_is_null(al_head(xao_parse_law_forms(
          al_list(
            al_list(
              al_sym("law"),
              xao_t15_litget_flag(),
              sexp(al_sym("x")),
              sexp(al_sym("fx+"), al_sym("x"), int64_t{0}),
              al_sym("x")
            )
          )
        ))),
        [&]() -> AlVal {
          return al_and(
            xao_t15_litget_on_p(nullptr, al_put(AlMap{}, xao_t15_litget_flag(), true)),
            [&]() -> AlVal {
              return (al_is_null(xao_t15_litget_on_p(true, al_put(AlMap{}, xao_t15_litget_flag(), true))) &&
                al_is_null(xao_t15_litget_on_p(nullptr, AlMap{})));
            }
          );
        }
      ),
      "the enabling sentinel cannot be forged by a custom law and is ignored under the Lean mode"
    )
  ));
}

/// Wave-T15 literal-get verifier: it accepts the rewrites the law makes and rejects forged ones.
// local
// effects: !io
[[nodiscard]] bool xao_st_t15_litget_verifier() {
  const auto sh = al_put(AlMap{}, al_sym("x"), true);
  const auto iv = al_put(AlMap{}, al_sym("x"), al_sym("fix"));
  return al_truthy(xao_st_report(
    "t15-litget-verifier",
    al_and(
      xao_litget_verify(
        sexp(
          al_sym("get"),
          sexp(
            al_sym("map"),
            sexp(al_sym("quote"), al_sym(":a")),
            int64_t{1},
            sexp(al_sym("quote"), al_sym(":b")),
            int64_t{2}
          ),
          sexp(al_sym("quote"), al_sym(":b"))
        ),
        int64_t{2},
        AlMap{},
        AlMap{},
        nullptr
      ),
      [&]() -> AlVal {
        return al_and(
          xao_litget_verify(
            sexp(
              al_sym("f"),
              sexp(
                al_sym("get"),
                sexp(al_sym("map"), sexp(al_sym("quote"), al_sym(":a")), al_sym("x")),
                sexp(al_sym("quote"), al_sym(":a"))
              )
            ),
            sexp(al_sym("f"), al_sym("x")),
            sh,
            iv,
            nullptr
          ),
          [&]() -> AlVal {
            return (al_is_null(xao_litget_verify(
                sexp(
                  al_sym("get"),
                  sexp(
                    al_sym("map"),
                    sexp(al_sym("quote"), al_sym(":a")),
                    int64_t{1},
                    sexp(al_sym("quote"), al_sym(":b")),
                    int64_t{2}
                  ),
                  sexp(al_sym("quote"), al_sym(":b"))
                ),
                int64_t{1},
                AlMap{},
                AlMap{},
                nullptr
              )) &&
              al_is_null(xao_litget_verify(
                sexp(
                  al_sym("get"),
                  sexp(
                    al_sym("map"),
                    sexp(al_sym("quote"), al_sym(":a")),
                    int64_t{1},
                    sexp(al_sym("quote"), al_sym(":a")),
                    int64_t{2}
                  ),
                  sexp(al_sym("quote"), al_sym(":a"))
                ),
                int64_t{1},
                AlMap{},
                AlMap{},
                nullptr
              )) &&
              al_is_null(xao_litget_verify(
                sexp(
                  al_sym("get"),
                  sexp(
                    al_sym("map"),
                    sexp(al_sym("quote"), al_sym(":a")),
                    int64_t{1},
                    sexp(al_sym("quote"), al_sym(":b")),
                    sexp(al_sym("car"), al_sym("y"))
                  ),
                  sexp(al_sym("quote"), al_sym(":a"))
                ),
                int64_t{1},
                AlMap{},
                AlMap{},
                nullptr
              )) &&
              al_is_null(xao_litget_verify(
                sexp(
                  al_sym("quote"),
                  sexp(
                    al_sym("get"),
                    sexp(al_sym("map"), sexp(al_sym("quote"), al_sym(":a")), int64_t{1}),
                    sexp(al_sym("quote"), al_sym(":a"))
                  )
                ),
                sexp(al_sym("quote"), int64_t{1}),
                AlMap{},
                AlMap{},
                nullptr
              )) &&
              al_is_null(xao_litget_verify(
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("get"), al_sym("car"))),
                  sexp(
                    al_sym("get"),
                    sexp(al_sym("map"), sexp(al_sym("quote"), al_sym(":a")), int64_t{1}),
                    sexp(al_sym("quote"), al_sym(":a"))
                  )
                ),
                sexp(al_sym("let"), sexp(sexp(al_sym("get"), al_sym("car"))), int64_t{1}),
                AlMap{},
                AlMap{},
                nullptr
              )) &&
              al_is_null(xao_litget_verify(
                sexp(al_sym("g"), int64_t{1}, int64_t{2}),
                sexp(al_sym("g"), int64_t{1}),
                AlMap{},
                AlMap{},
                nullptr
              )));
          }
        );
      }
    ),
    "independent re-check of every literal-get rewrite"
  ));
}

/// Adversarial-review regressions (T15-VLO red team): binder scoping of the literal-get law (a rebound i64 name, a
/// `bind` producer, lambda type annotations), a module-qualified `:where` header shadowing builtins, and taint through
/// nested associated types, module-scoped record aliases and generic structs holding records.
// local
// effects: (!io !fs-ro !try)
[[nodiscard]] bool xao_st_t15_review(auto laws) {
  return al_truthy(xao_all_pass(
    xao_st_t15_chk(
      "t15-review-litget-binder-scope",
      al_cat("(def boom ((x i64)) -> i64 (let ((x \"nf\")) (get (map ':a (fx+ x 1) ':b 42) ':b)))\n", "(def f () (bind (a b) (values (get (map ':k a ':m 1) ':m) 2) (+ a b)))\n", "(def g () (lambda ((x i64)) (get (map ':a i64 ':b 2) ':b)))\n", xao_st_t15_sib()),
      std::vector<std::string>{
        "(get (map ':a (fx+ x 1) ':b 42) ':b)",
        "(values (get (map ':k a ':m 1) ':m) 2)",
        "(get (map ':a i64 ':b 2) ':b)",
        "(def sib ((x i64)) -> i64 7)",
      },
      {},
      int64_t{1},
      laws
    ),
    xao_st_t15_chk(
      "t15-review-qualified-where-shadow",
      al_cat("(module M (export Seq seq-len) (trait (Seq c) (seq-len ((xs c)) -> i64)) (impl (Seq str) (def seq-len ((xs str)) -> i64 (len xs))))\n", "(def (get c :where (M/Seq c)) ((m any) (k any)) -> i64 99)\n(def (fx+ c :where (M/Seq c)) ((a i64) (b i64)) -> i64 777)\n", "(def f () -> i64 (get (map ':a 1 ':b 2) ':b))\n(def g () -> i64 (fx+ 1 2))\n"),
      std::vector<std::string>{
        "(def f nil -> i64 (get (map ':a 1 ':b 2) ':b))",
        "(def g nil -> i64 (fx+ 1 2))",
      },
      {},
      int64_t{0},
      laws
    ),
    xao_st_t15_check(
      "t15-review-taint-nested-assoc-scoped-alias-generic-struct",
      al_cat("(trait (Seq c) (:type Elem) (seq-head ((xs c)) -> (? Elem)))\n", "(impl (Seq str) (:type Elem num) (def seq-head ((xs str)) -> (? num) 1.5))\n", "(def (f c :where (Seq c)) ((xs c) (d (? (Elem c)))) -> any (- (+ d 1) 1))\n", "(def (g c :where (Seq c)) ((xs c)) -> any (- (+ (seq-head xs) 1) 1))\n", "(module M (export Cfg) (type Inner num) (type Cfg (record (:n Inner))))\n(type Outer (record (:c M/Cfg)))\n", "(def h ((o Outer)) -> any (- (+ (get (get o ':c) ':n) 1) 1))\n", "(struct (Box a) (r (record (:v a))))\n(def k ((b (Box num))) -> any (- (+ (get (box-r b) ':v) 1) 1))\n", "(def u2 (x) (- (+ x 1) 1))\n"),
      std::vector<std::string>{
        "(def (f c :where (seq c)) ((xs c) (d (? (elem c)))) -> any (- (+ d 1) 1))",
        "(def (g c :where (seq c)) ((xs c)) -> any (- (+ (seq-head xs) 1) 1))",
        "(def h ((o outer)) -> any (- (+ (get (get o ':c) ':n) 1) 1))",
        "(def k ((b (box num))) -> any (- (+ (get (box-r b) ':v) 1) 1))",
        "(def u2 (x) x)",
      },
      {},
      int64_t{1},
      int64_t{0},
      xao_st_t15_claws(laws),
      false,
      true
    )
  ));
}

/// Wave-T15 gate for alien-opt: acceptance, rejection, taint safety and literal-get totality/mode safety.
// effects: (!io !fs-ro !try)
[[nodiscard]] bool xao_st_test_t15(auto laws) {
  return al_truthy(xao_all_pass(
    xao_st_t15_traits_ok(laws),
    xao_st_t15_traits_rej(laws),
    xao_st_t15_rec_grammar(),
    xao_st_t15_records(laws),
    xao_st_t15_taint(laws),
    xao_st_t15_taint_kinds(),
    xao_st_t15_litget_ok(laws),
    xao_st_t15_litget_rej(laws),
    xao_st_t15_litget_modes(laws),
    xao_st_t15_litget_verifier(),
    xao_st_t15_review(laws)
  ));
}

