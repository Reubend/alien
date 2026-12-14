// [Alien pure view (cpp) | 9 fns, 0 structs | 5 effectful]
// effects: sys-exec=5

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

using AlMap = std::unordered_map<AlVal, AlVal>;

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
inline int64_t al_fx_wrap(uint64_t u) { return static_cast<int64_t>(u << 3) >> 3; }
template <typename A, typename B> inline auto al_fx_add(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) + static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) + AlVal(b); }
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
template <typename C> inline int64_t al_len(const C& c) {
  using D = std::decay_t<C>;
  if constexpr (requires { c.size(); }) return static_cast<int64_t>(c.size());
  else if constexpr (requires { c.is_str(); requires std::is_same_v<std::decay_t<decltype(c.sv)>, std::string>; }) {
    if (c.is_str()) return static_cast<int64_t>(c.sv.size());
    if (const auto* vp = c.template try_as<std::vector<D>>()) return static_cast<int64_t>(vp->size());
    if (const auto* mp = c.template try_as<std::unordered_map<D, D>>()) return static_cast<int64_t>(mp->size());
    return 0;
  }
  else if constexpr (requires { c.has_value(); *c; }) return c.has_value() ? al_len(*c) : int64_t{0};
  else if constexpr (requires { std::tuple_size<D>::value; }) { (void)c; return static_cast<int64_t>(std::tuple_size_v<D>); }
  else if constexpr (std::is_array_v<std::remove_reference_t<C>> && std::is_same_v<std::remove_cv_t<std::remove_extent_t<std::remove_reference_t<C>>>, char>) return static_cast<int64_t>(std::string_view(c).size());
  else if constexpr (std::is_same_v<D, const char*> || std::is_same_v<D, char*>) return c ? static_cast<int64_t>(std::string_view(c).size()) : 0;
  else { (void)c; return 0; }
}
template <typename C, typename I1, typename I2> inline auto al_sub(const C& c, const I1& a, const I2& b) {
  using D = std::decay_t<C>;
  const int64_t lo0 = al_int(a), hi0 = al_int(b);
  if constexpr (std::is_same_v<D, std::string>) {
    const int64_t n = static_cast<int64_t>(c.size());
    const int64_t lo = lo0 < 0 ? 0 : (lo0 > n ? n : lo0);
    const int64_t hi = hi0 < lo ? lo : (hi0 > n ? n : hi0);
    return c.substr(static_cast<std::size_t>(lo), static_cast<std::size_t>(hi - lo));
  } else if constexpr (requires { c.begin(); c.size(); }) {
    const int64_t n = static_cast<int64_t>(c.size());
    const int64_t lo = lo0 < 0 ? 0 : (lo0 > n ? n : lo0);
    const int64_t hi = hi0 < lo ? lo : (hi0 > n ? n : hi0);
    return D(c.begin() + lo, c.begin() + hi);
  } else { (void)c; (void)lo0; (void)hi0; return AlVal{}; }
}
template <typename... Args> inline std::string al_cat(const Args&... args) {
  std::string out;
  (out.append(al_str(args)), ...);
  return out;
}
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }

/// Render Alien source string `src` to `lang` (`compact-src` / `compact-ast` supported).
// local
[[nodiscard]] std::string xar_t21a_test_render(std::string src, std::string lang) {
  const auto pres = xar_parse_lisp(src);
  if (al_is_null(al_head(pres))) {
    throw std::runtime_error(al_str(al_cat("t21a-test parse error: ", al_tail(pres))));
  } else {
    const auto forms = al_tail(pres);
    if (al_equal(lang, "compact-src")) {
      return xar_st_m_rcmp_src(src, forms, AlMap{});
    } else if (al_equal(lang, "compact-ast")) {
      return xar_st_m_rcmp(forms, "", AlMap{});
    } else {
      return xar_st_m_rs(src, forms, lang, nullptr);
    }
  }
}

/// True when none of `needles` occurs in `hay`.
// local
[[nodiscard]] bool xar_t21a_has_none(std::string hay, auto needles) {
  if (al_is_null(needles)) {
    return true;
  } else if (al_truthy(xar_str_contains_p(hay, al_head(needles)))) {
    return false;
  } else {
    return xar_t21a_has_none(hay, al_tail(needles));
  }
}

/// Compile and execute a rendered Go program with a custom `main` driver body, reporting `[SKIP]` if `go` is absent.
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t21a_run_go(auto td, std::string tag, std::string src, std::string driver, std::string want) {
  const auto gob = xar_which_cached("go", al_cat(td, "/x"));
  if (al_equal(gob, "")) {
    (void)(xar_skip("go", al_cat(tag, " go build"), al_cat(td, "/x")));
    return true;
  } else {
    const auto pkg_line = "package alien\n";
    const auto pos = al_string_find(src, pkg_line, int64_t{0});
    const auto hdr = al_cat("package main\nimport \"fmt\"\nfunc main() { ", driver, " }\n");
    const auto full = al_if((pos >= int64_t{0}), [&]() { return al_cat(al_sub(src, int64_t{0}, pos), hdr, al_sub(src, al_fx_add(pos, al_len(pkg_line)), al_len(src))); }, [&]() { return src; });
    const auto gp = xar_path_join(td, al_cat(tag, "_main.go"));
    const auto bin = xar_path_join(td, al_cat(tag, "_bin"));
    (void)(al_write_file(gp, full));
    const auto bres = al_sys_exec(al_list(gob, "build", "-o", bin, gp), "");
    (void)(xar_safe_unlink(gp));
    if (!(al_head(bres) == int64_t{0})) {
      (void)(xar_safe_unlink(bin));
      return false;
    } else {
      const auto rres = al_sys_exec(al_list(bin), "");
      (void)(xar_safe_unlink(bin));
      return ((al_head(rres) == int64_t{0}) && al_equal(xar_trim(al_head(al_tail(rres))), want));
    }
  }
}

/// Run `tsc --noEmit` on `ts` when `tsc` is installed, reporting `[SKIP]` otherwise.
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t21a_check_tsc(auto td, std::string stem, std::string ts) {
  const auto tsc = xar_which_cached("tsc", td);
  if (al_equal(tsc, "")) {
    (void)(xar_skip("tsc", al_cat("t21a ", stem, " ts"), al_cat(td, "/x")));
    return true;
  } else {
    const auto fp = xar_path_join(td, al_cat(stem, ".ts"));
    (void)(al_write_file(fp, ts));
    const auto r = al_sys_exec(al_list(tsc, "--noEmit", "--strict", "--target", "ES2022", fp), "");
    (void)(xar_safe_unlink(fp));
    return (al_head(r) == int64_t{0});
  }
}

/// Run `swiftc -parse` when `swiftc` is installed, reporting `[SKIP]` otherwise.
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t21a_check_swift(auto td, std::string stem, std::string code) {
  const auto sw = xar_which_cached("swiftc", td);
  if (al_equal(sw, "")) {
    (void)(xar_skip("swiftc", al_cat("t21a ", stem, " swift"), al_cat(td, "/x")));
    return true;
  } else {
    const auto fp = xar_path_join(td, al_cat(stem, ".swift"));
    (void)(al_write_file(fp, code));
    const auto r = al_sys_exec(al_list(sw, "-parse", fp), "");
    (void)(xar_safe_unlink(fp));
    return (al_head(r) == int64_t{0});
  }
}

/// Run `kotlinc` when installed, reporting `[SKIP]` otherwise.
// local
// effects: (!io !fs !exec)
[[nodiscard]] bool xar_t21a_check_kotlin(auto td, std::string stem, std::string code) {
  const auto kt = xar_which_cached("kotlinc", td);
  if (al_equal(kt, "")) {
    (void)(xar_skip("kotlinc", al_cat("t21a ", stem, " kotlin"), al_cat(td, "/x")));
    return true;
  } else {
    const auto fp = xar_path_join(td, al_cat(stem, ".kt"));
    const auto jar = xar_path_join(td, al_cat(stem, ".jar"));
    (void)(al_write_file(fp, code));
    const auto r = al_sys_exec(al_list(kt, fp, "-d", jar), "");
    (void)(xar_safe_unlink(fp));
    (void)(xar_safe_unlink(jar));
    return (al_head(r) == int64_t{0});
  }
}

/// Canonical Section 2.1 / 8.2 newtype fixture covering primitive, custom-field, string, heap, affine, refined, and generic
/// newtypes, plus a `&Scores` borrow of a plain heap newtype.
// local
[[nodiscard]] std::string xar_t21a_fixture_src() {
  return al_cat("(newtype UserId i64)\n", "(newtype Price f64 amount)\n", "(newtype Name str)\n", "(newtype Scores (vec i64))\n", "(newtype Buf (!vec i64))\n", "(newtype Port (i64 p (and (>= p 1) (<= p 65535))))\n", "(newtype (Tagged a) a)\n", "(def add-ids ((a UserId) (b UserId)) -> UserId\n", "  (make-userid (+ (userid-val a) (userid-val b))))\n", "(def bump-price ((p Price)) -> f64\n", "  (f64+ (price-amount p) 1.5))\n", "(def unwrap-tag ((t (Tagged i64))) -> i64\n", "  (tagged-val t))\n", "(def first-score ((s &Scores)) -> i64\n", "  (if (> (vec-len (scores-val s)) 0) 1 0))\n", "(def run-nt () -> i64\n", "  (+ (userid-val (add-ids (make-userid 20) (make-userid 22)))\n", "     (unwrap-tag (make-tagged 0))))\n");
}

/// Check exact Section 8.2 text expectations and absence of broken `newtype(` calls across all 9 views.
// local
[[nodiscard]] bool xar_t21a_text_ok(std::string py, std::string js, std::string ts, std::string rs, std::string go, std::string cpp, std::string sw, std::string kt, std::string erl) {
  const auto no_broken = al_list("newtype(", "al_toplevel");
  return (al_truthy(xar_t15_test_has_list(
      py,
      al_list(
        "from typing import Any, NewType",
        "UserId = NewType(\"UserId\", int)",
        "Price = NewType(\"Price\", float)",
        "UserId("
      )
    )) &&
    xar_t21a_has_none(py, no_broken) &&
    al_truthy(xar_t15_test_has_list(
      js,
      al_list("@typedef {bigint} UserId", "@typedef {number} Price")
    )) &&
    xar_t21a_has_none(js, no_broken) &&
    al_truthy(xar_t15_test_has_list(
      ts,
      al_list(
        "type UserId = bigint & { readonly __brand: \"UserId\" };",
        "type Price = number & { readonly __brand: \"Price\" };",
        "type Tagged<A> = A & { readonly __brand: \"Tagged\" };",
        "as UserId)",
        "as bigint)"
      )
    )) &&
    xar_t21a_has_none(ts, no_broken) &&
    al_truthy(xar_t15_test_has_list(
      rs,
      al_list(
        "#[repr(transparent)]\n#[derive(Clone, Copy, Debug, PartialEq, Eq, Hash)]\npub struct UserId(pub i64);",
        "#[repr(transparent)]\n#[derive(Clone, Copy, Debug, PartialEq)]\npub struct Price(pub f64);",
        "#[repr(transparent)]\n#[derive(Clone, Debug, PartialEq, Eq, Hash)]\npub struct Name(pub String);",
        "#[repr(transparent)]\n#[derive(Clone, Debug, PartialEq)]\npub struct Scores(pub Vec<i64>);",
        "#[repr(transparent)]\n#[derive(Debug)]\npub struct Buf(pub Vec<i64>);",
        "#[repr(transparent)]\n#[derive(Clone, Debug, PartialEq)]\npub struct Tagged<A>(pub A);",
        "pub fn first_score(s: &Scores) -> i64",
        "UserId(",
        ".0"
      )
    )) &&
    xar_t21a_has_none(rs, no_broken) &&
    al_truthy(xar_t15_test_has_list(
      go,
      al_list(
        "type UserId int64",
        "type Price float64",
        "type Tagged[A any] struct{ Val A }",
        "UserId(",
        "int64(",
        ".Val"
      )
    )) &&
    xar_t21a_has_none(go, no_broken) &&
    al_truthy(xar_t15_test_has_list(
      cpp,
      al_list(
        "struct UserId { int64_t val; bool operator==(const UserId&) const = default; };",
        "struct Price { double amount; bool operator==(const Price&) const = default; };",
        "struct Tagged { A val; bool operator==(const Tagged&) const = default; };",
        "UserId{",
        ".val",
        ".amount"
      )
    )) &&
    xar_t21a_has_none(cpp, no_broken) &&
    al_truthy(xar_t15_test_has_list(
      sw,
      al_list(
        "struct UserId: Hashable { var val: Int64 }",
        "struct Price: Equatable { var amount: Double }",
        "struct Tagged<A> { var val: A }",
        "UserId(val: ",
        ".val",
        ".amount"
      )
    )) &&
    xar_t21a_has_none(sw, no_broken) &&
    al_truthy(xar_t15_test_has_list(
      kt,
      al_list(
        "@JvmInline value class UserId(val `val`: Long)",
        "@JvmInline value class Price(val amount: Double)",
        "@JvmInline value class Tagged<A>(val `val`: A)",
        "UserId(",
        ".`val`",
        ".amount"
      )
    )) &&
    xar_t21a_has_none(kt, no_broken) &&
    al_truthy(xar_t15_test_has_list(
      erl,
      al_list(
        "-opaque userid() :: integer().",
        "-opaque price() :: float().",
        "-opaque tagged(A) :: A."
      )
    )) &&
    xar_t21a_has_none(erl, no_broken));
}

/// Run live toolchain compilation/execution checks on all 9 rendered views + compact verbatim + `->>` mirror.
// effects: (!io !fs !exec !try)
[[nodiscard]] bool xar_t21a_test_run(auto td) {
  const auto src = xar_t21a_fixture_src();
  const auto py = xar_t21a_test_render(src, "py");
  const auto js = xar_t21a_test_render(src, "js");
  const auto ts = xar_t21a_test_render(src, "ts");
  const auto rs = xar_t21a_test_render(src, "rust");
  const auto go = xar_t21a_test_render(src, "go");
  const auto cpp = xar_t21a_test_render(src, "cpp");
  const auto sw = xar_t21a_test_render(src, "swift");
  const auto kt = xar_t21a_test_render(src, "kotlin");
  const auto erl = xar_t21a_test_render(src, "erl");
  const auto csrc = xar_t21a_test_render(src, "compact-src");
  const auto cast = xar_t21a_test_render(src, "compact-ast");
  const auto txt_ok = xar_t21a_text_ok(py, js, ts, rs, go, cpp, sw, kt, erl);
  const auto cmp_ok = al_and(
    xar_t15_test_has_list(
      csrc,
      al_list("(newtype UserId i64)", "(make-userid 20)", "(userid-val a)")
    ),
    [&]() -> AlVal {
      return xar_t15_test_has_list(
        cast,
        al_list("(newtype userid i64)", "(make-userid 20)", "(userid-val a)")
      );
    }
  );
  const auto th_ok = al_and(
    xar_thread_bad_head_p("newtype"),
    [&]() -> AlVal {
      return al_and(
        xar_thread_bad_head_p("pack-dyn"),
        [&]() -> AlVal {
          return al_and(
            xar_thread_bad_head_p("quasiquote"),
            [&]() -> AlVal {
              return al_and(
                xar_thread_bad_head_p("unquote"),
                [&]() -> AlVal {
                  return al_and(
                    xar_thread_bad_head_p("unquote-splicing"),
                    [&]() -> AlVal {
                      return xar_thread_bad_head_p("defmacro");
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
  const auto py_ok = xar_st_run_py(td, "t21a py", py, "print(run_nt())", "42");
  const auto js_ok = xar_st_run_js(td, "t21a js", js, "console.log(runNt().toString());", "42");
  const auto ts_ok = xar_t21a_check_tsc(td, "t21a_nt", ts);
  const auto rs_ok = xar_st_run_rust(td, "t21a_rs", rs, "fn main() { println!(\"{}\", run_nt()); }\n", "42");
  const auto go_ok = xar_t21a_run_go(td, "t21ant", go, "fmt.Println(runNt())", "42");
  const auto cpp_ok = xar_st_run_cpp_one(
    td,
    "t21a_cpp",
    cpp,
    "#include <iostream>\nint main() { std::cout << run_nt() << \"\\n\"; return 0; }\n",
    "42"
  );
  const auto erl_ok = xar_st_run_erl(td, "t21a erl", erl, "alien_mod:run_nt()", "42");
  const auto sw_ok = al_and(
    xar_st_sk_balanced_p(sw),
    [&]() -> AlVal {
      return xar_t21a_check_swift(td, "t21a_nt", sw);
    }
  );
  const auto kt_ok = al_and(
    xar_st_sk_balanced_p(kt),
    [&]() -> AlVal {
      return xar_t21a_check_kotlin(td, "t21a_nt", kt);
    }
  );
  const auto all_ok = al_and(
    txt_ok,
    [&]() -> AlVal {
      return al_and(
        cmp_ok,
        [&]() -> AlVal {
          return al_and(
            th_ok,
            [&]() -> AlVal {
              return al_and(
                py_ok,
                [&]() -> AlVal {
                  return al_and(
                    js_ok,
                    [&]() -> AlVal {
                      return al_and(
                        ts_ok,
                        [&]() -> AlVal {
                          return al_and(
                            rs_ok,
                            [&]() -> AlVal {
                              return al_and(
                                go_ok,
                                [&]() -> AlVal {
                                  return al_and(
                                    cpp_ok,
                                    [&]() -> AlVal {
                                      return al_and(erl_ok, [&]() -> AlVal { return al_and(sw_ok, [&]() -> AlVal { return kt_ok; }); });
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
  return al_truthy(xar_st_report(
    "t21a-newtype-all-targets",
    all_ok,
    al_if(al_truthy(all_ok), [&]() { return "all 9 targets + compact verbatim + Rust derives + Go u.Val + Kotlin value class + live toolchain checks ok"; }, [&]() { return al_cat("txt=", al_str(txt_ok), " cmp=", al_str(cmp_ok), " th=", al_str(th_ok), " py=", al_str(py_ok), " js=", al_str(js_ok), " ts=", al_str(ts_ok), " rs=", al_str(rs_ok), " go=", al_str(go_ok), " cpp=", al_str(cpp_ok), " erl=", al_str(erl_ok), " sw=", al_str(sw_ok), " kt=", al_str(kt_ok)); })
  ));
}

