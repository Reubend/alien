// [Alien pure view (cpp) | 11 fns, 0 structs | 9 effectful]
// effects: sys-exec=8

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
template <typename C, typename V> inline C al_vec_push(C c, const V& v) {
  using DC = std::decay_t<C>;
  if constexpr (requires { typename DC::value_type; c.size(); c.push_back(std::declval<typename DC::value_type>()); } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    using DV = std::decay_t<V>;
    constexpr std::size_t max_len = std::is_same_v<E, uint8_t> ? 268435456u : ((std::is_same_v<E, int32_t> || std::is_same_v<E, float>) ? 134217724u : 33554432u);
    if constexpr (std::is_same_v<E, uint8_t>) {
      if constexpr (!std::is_integral_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error("u8-vec: expected integer");
      const int64_t iv = static_cast<int64_t>(v);
      if (iv < 0 || iv > 255) throw std::runtime_error("u8 out of range");
      if (c.size() >= max_len) throw std::out_of_range("vector size limit exceeded");
      c.push_back(static_cast<uint8_t>(iv));
    } else if constexpr (std::is_same_v<E, int32_t>) {
      if constexpr (!std::is_integral_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error("i32-vec: expected integer");
      const int64_t iv = static_cast<int64_t>(v);
      if (iv < -2147483648LL || iv > 2147483647LL) throw std::runtime_error("i32 out of range");
      if (c.size() >= max_len) throw std::out_of_range("vector size limit exceeded");
      c.push_back(static_cast<int32_t>(iv));
    } else if constexpr (std::is_same_v<E, int64_t>) {
      if constexpr (!std::is_integral_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error("i64-vec: expected integer");
      if (c.size() >= max_len) throw std::out_of_range("vector size limit exceeded");
      c.push_back(static_cast<int64_t>(v));
    } else if constexpr (std::is_same_v<E, float> || std::is_same_v<E, double>) {
      if constexpr (!std::is_arithmetic_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error("float-vec: expected number");
      if (c.size() >= max_len) throw std::out_of_range("vector size limit exceeded");
      c.push_back(static_cast<E>(v));
    } else {
      if (c.size() >= max_len) throw std::out_of_range("vector size limit exceeded");
      c.push_back(static_cast<E>(v));
    }
    return c;
  } else { (void)v; throw std::runtime_error("vec-push: expected vector"); }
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
inline AlVal al_print(const AlVal&) { return nullptr; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_mkdir(const std::string&) { return 0; }
template <typename E> inline std::vector<E> al_vec_append(const std::vector<E>& a, const std::vector<E>& b) {
  constexpr std::size_t max_len = std::is_same_v<E, uint8_t> ? 268435456u : ((std::is_same_v<E, int32_t> || std::is_same_v<E, float>) ? 134217724u : 33554432u);
  if (a.size() > max_len || b.size() > max_len - a.size()) throw std::out_of_range("vector size limit exceeded");
  std::vector<E> out; out.reserve(a.size() + b.size());
  out.insert(out.end(), a.begin(), a.end());
  out.insert(out.end(), b.begin(), b.end());
  return out;
}
template <typename E> inline std::vector<E> al_vec_sub(const std::vector<E>& v, int64_t lo, int64_t hi) {
  if (lo < 0 || hi < lo || static_cast<std::size_t>(hi) > v.size()) throw std::out_of_range("Index out of bounds");
  return std::vector<E>(v.begin() + lo, v.begin() + hi);
}
template <typename E> inline std::vector<E> al_vec_take(const std::vector<E>& v, int64_t k) { return al_vec_sub(v, 0, k); }
template <typename E> inline std::vector<E> al_vec_drop(const std::vector<E>& v, int64_t k) { return al_vec_sub(v, k, static_cast<int64_t>(v.size())); }
template <typename E> inline std::vector<E> al_vec_tail(const std::vector<E>& v) { return al_vec_sub(v, 1, static_cast<int64_t>(v.size())); }

/// Check that no internal `__xar_t21_vecop` marker leaked into rendered output.
// local
[[nodiscard]] bool xar_t21_st_clean_p(std::string out) {
  return ((al_len(out) > int64_t{0}) && (!(al_truthy(xar_str_contains_p(out, "__xar_t21_vecop")))));
}

/// Build the six-family compound-length and six-builtin Alien fixture rendered across all 10 targets.
// local
[[nodiscard]] std::string xar_t21_st_fixture_src() {
  return al_cat("(def (join-vec M N) ((a (vec i64 M)) (b (vec i64 N))) -> (vec i64 (+ M N))\n", "  (vec-append a b))\n", "(def (push-i64 N) ((v (i64-vec N)) (x i64)) -> (i64-vec (+ N 1))\n", "  (vec-push v x))\n", "(def (push-f64 N) ((v (f64-vec N)) (x f64)) -> (f64-vec (+ N 1))\n", "  (vec-push v x))\n", "(def (push-f32 N) ((v (f32-vec N)) (x f64)) -> (f32-vec (+ N 1))\n", "  (vec-push v x))\n", "(def (push-i32 N) ((v (i32-vec N)) (x i64)) -> (i32-vec (+ N 1))\n", "  (vec-push v x))\n", "(def (push-u8 N) ((v (u8-vec N)) (x i64)) -> (u8-vec (+ N 1))\n", "  (vec-push v x))\n", "(def (join-u8 M N) ((a (u8-vec M)) (b (u8-vec N))) -> (u8-vec (+ M N))\n", "  (vec-append a b))\n", "(def (slice-i64 N) ((v (i64-vec N)) (lo i64) (hi i64)) -> i64-vec\n", "  (vec-sub v lo hi))\n", "(def (take-f64 N) ((v (f64-vec N)) (k i64)) -> f64-vec\n", "  (vec-take v k))\n", "(def (drop-i32 N) ((v (i32-vec N)) (k i64)) -> i32-vec\n", "  (vec-drop v k))\n", "(def (tail-u8 N) ((v (u8-vec (+ N 1)))) -> (u8-vec N)\n", "  (vec-tail v))\n", "(def (double-len N) ((v (f64-vec (* 2 N)))) -> (f64-vec (- (* 2 N) 1))\n", "  (vec-tail v))\n", "(def (bor-join M N) ((a (&f64-vec M)) (b (&f64-vec N))) -> (f64-vec (+ M N))\n", "  (vec-append a b))\n");
}

/// Verify all 10 targets render compound linear lengths and six-family checked helpers with zero marker leaks.
// local
// effects: !try
[[nodiscard]] bool xar_t21_st_all_targets() {
  const auto src = xar_t21_st_fixture_src();
  const auto [ok_py, py] = xar_t15_test_try_render(src, "py");
  const auto [ok_js, js] = xar_t15_test_try_render(src, "js");
  const auto [ok_ts, ts] = xar_t15_test_try_render(src, "ts");
  const auto [ok_rs, rs] = xar_t15_test_try_render(src, "rust");
  const auto [ok_go, go] = xar_t15_test_try_render(src, "go");
  const auto [ok_cpp, cpp] = xar_t15_test_try_render(src, "cpp");
  const auto [ok_erl, erl] = xar_t15_test_try_render(src, "erl");
  const auto [ok_sw, sw] = xar_t15_test_try_render(src, "swift");
  const auto [ok_kt, kt] = xar_t15_test_try_render(src, "kotlin");
  const auto [ok_cmp, cmp] = xar_t15_test_try_render(src, "compact");
  return (al_truthy(ok_py) &&
    xar_t21_st_clean_p(py) &&
    al_truthy(xar_t15_test_has_list(
      py,
      sexp(
        "from typing import",
        "Annotated",
        "Sequence[float]",
        "Annotated[Sequence[float], \"M\"]",
        "\"(+ M N)\"",
        "\"(- (* 2 N) 1)\"",
        "al_vec_append(",
        "al_i64_vec_push(",
        "al_f64_vec_push(",
        "al_f32_vec_push(",
        "al_i32_vec_push(",
        "al_u8_vec_push(",
        "al_vec_sub(",
        "al_vec_take(",
        "al_vec_drop(",
        "al_vec_tail("
      )
    )) &&
    al_truthy(ok_js) &&
    xar_t21_st_clean_p(js) &&
    al_truthy(xar_t15_test_has_list(
      js,
      sexp(
        "alVecAppend(",
        "alVecPushI64(",
        "alVecPush(",
        "alVecSub(",
        "alVecTake(",
        "alVecDrop(",
        "alVecTail("
      )
    )) &&
    al_truthy(ok_ts) &&
    xar_t21_st_clean_p(ts) &&
    al_truthy(xar_t15_test_has_list(
      ts,
      sexp(
        "/* len=(+ M N) */",
        "/* len=(* 2 N) */",
        "/* len=(- (* 2 N) 1) */",
        "Readonly<Float64Array> /* len=M */",
        "alVecAppend(",
        "alVecPushI64(",
        "alVecPush(",
        "alVecSub("
      )
    )) &&
    (!(al_truthy(xar_str_contains_p(ts, "function joinVec<")))) &&
    al_truthy(ok_rs) &&
    xar_t21_st_clean_p(rs) &&
    al_truthy(xar_t15_test_has_list(
      rs,
      sexp(
        "/* len=(+ M N) */",
        "/* len=(* 2 N) */",
        "al_vec_append(a, b)",
        "al_vec_append(",
        "al_vec_append_u8(",
        "al_vec_push(",
        "al_vec_push_i32(",
        "al_vec_push_u8(",
        "al_vec_push_f32(",
        "al_vec_sub(",
        "al_vec_take(",
        "al_vec_drop(",
        "al_vec_tail("
      )
    )) &&
    (!(al_truthy(xar_str_contains_p(rs, "fn join_vec<")))) &&
    al_truthy(ok_go) &&
    xar_t21_st_clean_p(go) &&
    al_truthy(xar_t15_test_has_list(
      go,
      sexp(
        "/* len=(+ M N) */",
        "/* len=(* 2 N) */",
        "alVecAppend(",
        "alVecPush(",
        "alVecPushI32(",
        "alVecPushU8(",
        "alVecPushF32(",
        "alVecSub(",
        "alVecTake(",
        "alVecDrop(",
        "alVecTail("
      )
    )) &&
    (!(al_truthy(xar_str_contains_p(go, "func joinVec[")))) &&
    al_truthy(ok_cpp) &&
    xar_t21_st_clean_p(cpp) &&
    al_truthy(xar_t15_test_has_list(
      cpp,
      sexp(
        "/* len=(+ M N) */",
        "/* len=(* 2 N) */",
        "al_vec_append(",
        "al_vec_push(",
        "al_vec_sub(",
        "al_vec_take(",
        "al_vec_drop(",
        "al_vec_tail("
      )
    )) &&
    al_truthy(ok_erl) &&
    xar_t21_st_clean_p(erl) &&
    al_truthy(xar_t15_test_has_list(
      erl,
      sexp(
        "al_vec_append(",
        "al_vec_append_u8(",
        "al_i64_vec_push(",
        "al_f64_vec_push(",
        "al_f32_vec_push(",
        "al_i32_vec_push(",
        "al_u8_vec_push(",
        "al_vec_sub(",
        "al_vec_take(",
        "al_vec_drop(",
        "al_vec_tail("
      )
    )) &&
    al_truthy(ok_sw) &&
    xar_t21_st_clean_p(sw) &&
    al_truthy(xar_t15_test_has_list(
      sw,
      sexp(
        "/* len=(+ M N) */",
        "alVecAppend(",
        "alVecPush(",
        "alVecPushI32(",
        "alVecPushU8(",
        "alVecPushF32(",
        "alVecSub(",
        "alVecTake(",
        "alVecDrop(",
        "alVecTail("
      )
    )) &&
    (!(al_truthy(xar_str_contains_p(sw, "func joinVec<")))) &&
    al_truthy(ok_kt) &&
    xar_t21_st_clean_p(kt) &&
    al_truthy(xar_t15_test_has_list(
      kt,
      sexp(
        "/* len=(+ M N) */",
        "alVecAppend(",
        "alVecPush(",
        "alVecSub(",
        "alVecTake(",
        "alVecDrop(",
        "alVecTail("
      )
    )) &&
    (!(al_truthy(xar_str_contains_p(kt, "fun <M")))) &&
    al_truthy(ok_cmp) &&
    al_truthy(xar_t15_test_has_list(
      cmp,
      sexp(
        "(vec i64 (+ M N))",
        "(f64-vec (- (* 2 N) 1))",
        "(vec-append a b)",
        "(vec-push v x)",
        "(vec-sub v lo hi)",
        "(vec-take v k)",
        "(vec-drop v k)",
        "(vec-tail v)"
      )
    )));
}

/// Execute rendered Python fixture and verify all six families, fresh results, and checked range/bounds/type traps.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] bool xar_t21_st_run_py(auto td) {
  const auto [ok, py] = xar_t15_test_try_render(xar_t21_st_fixture_src(), "py");
  if (!al_truthy(ok)) {
    return false;
  } else {
    const auto tail = al_cat("def _tr(f):\n", "    try: f(); return 'NOERR'\n", "    except Exception as e: return type(e).__name__\n", "r1 = join_vec([1, 2], [3])\n", "r2 = push_i64([10, 20], 30)\n", "r3 = push_f64([1.5], 2)\n", "r4 = push_f32([1.0], 0.1)\n", "r5 = push_i32([1], -2147483648)\n", "r6 = push_u8([0], 255)\n", "r7 = slice_i64([10, 20, 30, 40], 1, 3)\n", "r8 = take_f64([1.0, 2.0, 3.0], 2)\n", "r9 = drop_i32([1, 2, 3], 1)\n", "r10 = tail_u8([9, 8, 7])\n", "e_u8 = _tr(lambda: push_u8([1], 256))\n", "e_i32 = _tr(lambda: push_i32([1], 2147483648))\n", "e_i64 = _tr(lambda: push_i64([1], 1 << 63))\n", "e_neg = _tr(lambda: slice_i64([1, 2], -1, 1))\n", "e_bool = _tr(lambda: slice_i64([1, 2], True, 2))\n", "e_empty = _tr(lambda: tail_u8([]))\n", "e_kind = _tr(lambda: join_vec(42, [1]))\n", "print(f'{r1}|{r2}|{r3}|{len(r4)}|{r4[1] != 0.1}|{r5}|{r6}|{r7}|{r8}|{r9}|{r10}|{e_u8}|{e_i32}|{e_i64}|{e_neg}|{e_bool}|{e_empty}|{e_kind}')\n");
    return al_truthy(xar_st_run_py(
      td,
      "t21c-py",
      py,
      tail,
      "[1, 2, 3]|[10, 20, 30]|[1.5, 2.0]|2|True|[1, -2147483648]|[0, 255]|[20, 30]|[1.0, 2.0]|[2, 3]|[8, 7]|ValueError|ValueError|ValueError|IndexError|TypeError|IndexError|TypeError"
    ));
  }
}

/// Execute rendered JS fixture in Node and verify TypedArray family preservation, fresh copies, and checked traps.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] bool xar_t21_st_run_js(auto td) {
  const auto nb = xar_which_cached("node", al_cat(td, "/x"));
  if (al_equal(nb, "")) {
    (void)(xar_skip("node", "t21c js run", al_cat(td, "/x")));
    return true;
  } else {
    const auto [ok, js] = xar_t15_test_try_render(xar_t21_st_fixture_src(), "js");
    if (!al_truthy(ok)) {
      return false;
    } else {
      const auto tail = al_cat("function _tr(f) { try { f(); return 'NOERR'; } catch (e) { return e.name; } }\n", "const a = new Uint8Array([1, 2]), b = new Uint8Array([3, 4]);\n", "const u = joinU8(a, b);\n", "const f64 = pushF64(new Float64Array([1.5]), 2n);\n", "const f32 = pushF32(new Float32Array([1.0]), 0.1);\n", "const i32 = pushI32(new Int32Array([5]), 2147483647n);\n", "const i64 = pushI64([10n], 20n);\n", "const sl = takeF64(f64, 1n);\n", "sl[0] = 99.0;\n", "const fresh = f64[0] === 1.5;\n", "const tl = tailU8(u);\n", "const eFam = _tr(() => alVecAppend(new Float64Array([1]), new Int32Array([1])));\n", "const eU8 = _tr(() => pushU8(a, 256n));\n", "const eI32 = _tr(() => pushI32(i32, -2147483649n));\n", "const eI64 = _tr(() => pushI64(i64, 1n << 63n));\n", "const eNeg = _tr(() => sliceI64([1n, 2n], -1n, 1n));\n", "const eEmpty = _tr(() => tailU8(new Uint8Array([])));\n", "console.log([u instanceof Uint8Array, f64 instanceof Float64Array, f32 instanceof Float32Array, i32 instanceof Int32Array, fresh, Array.from(tl).join(','), eFam, eU8, eI32, eI64, eNeg, eEmpty].join('|'));\n");
      const auto fp = xar_path_join(td, "t21c_js.mjs");
      [[maybe_unused]] const auto _w = al_write_file(fp, al_cat(js, "\n", tail));
      const auto r = al_sys_exec(al_list(nb, fp), "");
      [[maybe_unused]] const auto _u = xar_safe_unlink(fp);
      const auto want = "true|true|true|true|true|2,3,4|TypeError|RangeError|RangeError|RangeError|RangeError|RangeError";
      if ((al_head(r) == int64_t{0}) && al_equal(xar_trim(al_head(al_tail(r))), want)) {
        return true;
      } else {
        (void)(al_print(al_cat("  t21c js run: rc=", al_str(al_head(r)), " out=", xar_trim(al_head(al_tail(r))), " err=", xar_trim(al_nth(int64_t{2}, r)))));
        return false;
      }
    }
  }
}

/// Build and execute rendered Go fixture (`go vet` + `go build`), verifying all six families and checked panics.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] bool xar_t21_st_run_go(auto td) {
  const auto gob = xar_which_cached("go", al_cat(td, "/x"));
  if (al_equal(gob, "")) {
    (void)(xar_skip("go", "t21c go build+run", al_cat(td, "/x")));
    return true;
  } else {
    const auto [ok, go] = xar_t15_test_try_render(xar_t21_st_fixture_src(), "go");
    if (!al_truthy(ok)) {
      return false;
    } else {
      const auto dir = xar_path_join(td, "t21c_go");
      [[maybe_unused]] const auto _mk = al_sys_mkdir(dir);
      const auto pos = al_string_find(go, "package alien\n", int64_t{0});
      const auto view = al_if((pos >= int64_t{0}), [&]() { return al_cat(al_sub(go, int64_t{0}, pos), "package main\n", al_sub(go, al_fx_add(pos, int64_t{14}), al_len(go))); }, [&]() { return go; });
      const auto drv = al_cat("package main\nimport \"fmt\"\n", "func traps(f func()) (ok bool) { defer func() { if recover() != nil { ok = true } }(); f(); return false }\n", "func main() {\n", "\tu := joinU8([]uint8{1, 2}, []uint8{3})\n", "\tp := pushU8(u, 255)\n", "\ts := sliceI64([]int64{10, 20, 30}, 1, 3)\n", "\ttl := tailU8(u)\n", "\tpi32 := pushI32([]int32{1}, 2147483647)\n", "\tpf32 := pushF32([]float32{1.0}, 2.5)\n", "\teU8 := traps(func() { pushU8(u, 256) })\n", "\teI32 := traps(func() { pushI32(pi32, 2147483648) })\n", "\teOob := traps(func() { sliceI64([]int64{1, 2}, -1, 1) })\n", "\teEmp := traps(func() { tailU8([]uint8{}) })\n", "\tfmt.Printf(\"%d|%d|%v|%v|%d|%.1f|%v|%v|%v|%v\\n\", len(p), p[3], s, tl, pi32[1], pf32[1], eU8, eI32, eOob, eEmp)\n", "}\n");
      [[maybe_unused]] const auto _m = al_write_file(xar_path_join(dir, "go.mod"), "module t21c\n\ngo 1.21\n");
      [[maybe_unused]] const auto _v = al_write_file(xar_path_join(dir, "view.go"), view);
      [[maybe_unused]] const auto _d = al_write_file(xar_path_join(dir, "driver_main.go"), drv);
      const auto sh = "cd \"$2\" && export GOFLAGS=-mod=mod GOTOOLCHAIN=local GOPROXY=off && \"$1\" vet ./... && \"$1\" build -o run_bin ./... && ./run_bin";
      const auto r = al_sys_exec(al_list("/bin/sh", "-c", sh, "_", gob, dir), "");
      [[maybe_unused]] const auto _rm = al_sys_exec(al_list("/bin/rm", "-rf", "--", dir), "");
      const auto want = "4|255|[20 30]|[2 3]|2147483647|2.5|true|true|true|true";
      if ((al_head(r) == int64_t{0}) && al_equal(xar_trim(al_head(al_tail(r))), want)) {
        return true;
      } else {
        (void)(al_print(al_cat("  t21c go run: rc=", al_str(al_head(r)), " out=", xar_trim(al_head(al_tail(r))), " err=", xar_trim(al_nth(int64_t{2}, r)))));
        return false;
      }
    }
  }
}

/// Compile and execute rendered C++20 fixture via `g++ -std=c++20`, verifying all six families and checked exceptions.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] bool xar_t21_st_run_cpp(auto td) {
  const auto gpp = xar_which_cached("g++", al_cat(td, "/x"));
  if (al_equal(gpp, "")) {
    (void)(xar_skip("g++", "t21c cpp build+run", al_cat(td, "/x")));
    return true;
  } else {
    const auto [ok, cpp] = xar_t15_test_try_render(xar_t21_st_fixture_src(), "cpp");
    if (!al_truthy(ok)) {
      return false;
    } else {
      const auto src_p = xar_path_join(td, "t21c_cpp.cpp");
      const auto bin_p = xar_path_join(td, "t21c_cpp_bin");
      const auto drv = al_cat("\n#include <iostream>\n", "template <typename F> static bool traps(F f) { try { f(); return false; } catch (const std::exception&) { return true; } }\n", "int main() {\n", "  auto u = join_u8(std::vector<uint8_t>{1, 2}, std::vector<uint8_t>{3});\n", "  auto p = push_u8(u, int64_t{255});\n", "  auto s = slice_i64(std::vector<int64_t>{10, 20, 30}, 1, 3);\n", "  auto tl = tail_u8(u);\n", "  auto pi32 = push_i32(std::vector<int32_t>{1}, int64_t{2147483647});\n", "  auto pf32 = push_f32(std::vector<float>{1.0f}, 2.5);\n", "  bool eU8 = traps([&]{ (void)push_u8(u, int64_t{256}); });\n", "  bool eI32 = traps([&]{ (void)push_i32(pi32, int64_t{2147483648LL}); });\n", "  bool eOob = traps([&]{ (void)slice_i64(std::vector<int64_t>{1, 2}, -1, 1); });\n", "  bool eEmp = traps([&]{ (void)tail_u8(std::vector<uint8_t>{}); });\n", "  std::cout << p.size() << '|' << int(p[3]) << '|' << s[0] << ',' << s[1] << '|' << int(tl[0]) << ',' << int(tl[1]) << '|' << pi32[1] << '|' << pf32[1] << '|' << eU8 << '|' << eI32 << '|' << eOob << '|' << eEmp << '\\n';\n", "  return 0;\n}\n");
      [[maybe_unused]] const auto _w = al_write_file(src_p, al_cat(cpp, drv));
      const auto cr = al_sys_exec(al_list(gpp, "-std=c++20", "-O0", "-o", bin_p, src_p), "");
      [[maybe_unused]] const auto _u1 = xar_safe_unlink(src_p);
      if (!(al_head(cr) == int64_t{0})) {
        (void)(al_print(al_cat("  t21c cpp compile: ", xar_trim(al_nth(int64_t{2}, cr)))));
        return false;
      } else {
        const auto rr = al_sys_exec(al_list(bin_p), "");
        [[maybe_unused]] const auto _u2 = xar_safe_unlink(bin_p);
        const auto want = "4|255|20,30|2,3|2147483647|2.5|1|1|1|1";
        if ((al_head(rr) == int64_t{0}) && al_equal(xar_trim(al_head(al_tail(rr))), want)) {
          return true;
        } else {
          (void)(al_print(al_cat("  t21c cpp run: got=", xar_trim(al_head(al_tail(rr))), " want=", want)));
          return false;
        }
      }
    }
  }
}

/// Verify every non-compact target fails closed with exact `render: <op> on <fam> is not supported in <target>`.
// local
// effects: (!io !try)
[[nodiscard]] bool xar_t21_st_fail_closed_one(std::string src, std::string expect_pfx, auto langs) {
  if (al_is_null(langs)) {
    return true;
  } else {
    const auto lang = al_head(langs);
    const auto [ok, msg] = xar_t15_test_try_render(src, lang);
    const auto want = al_cat(expect_pfx, " is not supported in ", lang);
    if ((!al_truthy(ok)) && al_truthy(xar_str_contains_p(msg, want))) {
      return xar_t21_st_fail_closed_one(src, expect_pfx, al_tail(langs));
    } else {
      (void)(al_print(al_cat("  t21c fail-closed [", lang, "]: ok=", al_str(ok), " got=", msg, " want=", want)));
      return false;
    }
  }
}

/// Test fail-closed diagnostics for unknown family, mismatched families, and non-vector operand, plus shadowing.
// local
// effects: (!io !try)
[[nodiscard]] bool xar_t21_st_fail_closed_and_shadow() {
  const auto langs = sexp("py", "js", "ts", "rust", "go", "cpp", "erl", "swift", "kotlin");
  const auto ok_unk_p = xar_t21_st_fail_closed_one(
    "(def f (v) (vec-push v 1))\n",
    "render: vec-push on unknown",
    langs
  );
  const auto ok_unk_a = xar_t21_st_fail_closed_one(
    "(def f (a b) (vec-append a b))\n",
    "render: vec-append on unknown",
    langs
  );
  const auto ok_unk_s = xar_t21_st_fail_closed_one(
    "(def f (v) (vec-sub v 0 1))\n",
    "render: vec-sub on unknown",
    langs
  );
  const auto ok_mis = xar_t21_st_fail_closed_one(
    "(def f ((a (vec i64)) (b i64-vec)) (vec-append a b))\n",
    "render: vec-append on vec and i64-vec",
    langs
  );
  const auto ok_nonv = xar_t21_st_fail_closed_one(
    "(def f ((n i64)) (vec-tail n))\n",
    "render: vec-tail on i64",
    langs
  );
  const auto shadow_src = al_cat("(def vec-push ((v i64) (x i64)) -> i64 (+ v x))\n", "(def use-top ((a i64)) -> i64 (vec-push a 1))\n", "(def use-loc ((x i64)) -> i64 (let ((vec-tail (lambda ((n i64)) -> i64 n))) (funcall vec-tail x)))\n");
  const auto [ok_sh_py, sh_py] = xar_t15_test_try_render(shadow_src, "py");
  const auto [ok_sh_go, sh_go] = xar_t15_test_try_render(shadow_src, "go");
  const auto [ok_cmp_unk, cmp_unk] = xar_t15_test_try_render("(def f (v) (vec-push v 1))\n", "compact");
  return (al_truthy(ok_unk_p) &&
    al_truthy(ok_unk_a) &&
    al_truthy(ok_unk_s) &&
    al_truthy(ok_mis) &&
    al_truthy(ok_nonv) &&
    al_truthy(ok_sh_py) &&
    xar_t21_st_clean_p(sh_py) &&
    (!(al_truthy(xar_str_contains_p(sh_py, "al_vec_push(")))) &&
    al_truthy(ok_sh_go) &&
    xar_t21_st_clean_p(sh_go) &&
    (!(al_truthy(xar_str_contains_p(sh_go, "alVecPush(")))) &&
    al_truthy(ok_cmp_unk) &&
    al_truthy(xar_str_contains_p(cmp_unk, "(vec-push v 1)")));
}

/// Run optional `tsc --noEmit --strict` and `rustc` checks on rendered TS/Rust views (`[SKIP]` when absent).
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] bool xar_t21_st_run_opt_tools(auto td) {
  const auto src = xar_t21_st_fixture_src();
  const auto [ok_ts, ts] = xar_t15_test_try_render(src, "ts");
  const auto [ok_rs, rs] = xar_t15_test_try_render(src, "rust");
  const auto tsc = xar_which_cached("tsc", td);
  const auto ok_tsc = [&]() -> AlVal {
    if (al_equal(tsc, "")) {
      (void)(xar_skip("tsc", "t21c ts tsc --noEmit --strict", al_cat(td, "/x")));
      return true;
    } else if (!al_truthy(ok_ts)) {
      return nullptr;
    } else {
      const auto tp = xar_path_join(td, "t21c_strict.ts");
      [[maybe_unused]] const auto _w = al_write_file(tp, ts);
      const auto r = al_sys_exec(al_list(tsc, "--noEmit", "--strict", "--target", "ES2022", "--module", "ES2022", tp), "");
      [[maybe_unused]] const auto _u = xar_safe_unlink(tp);
      if (al_head(r) == int64_t{0}) {
        return true;
      } else {
        (void)(al_print(al_cat("  t21c tsc: ", xar_trim(al_head(al_tail(r))), " ", xar_trim(al_nth(int64_t{2}, r)))));
        return nullptr;
      }
    }
  }();
  const auto rc = xar_which_cached("rustc", td);
  const auto ok_rc = [&]() -> AlVal {
    if (al_equal(rc, "")) {
      (void)(xar_skip("rustc", "t21c rust check", al_cat(td, "/x")));
      return true;
    } else if (!al_truthy(ok_rs)) {
      return nullptr;
    } else {
      const auto rp = xar_path_join(td, "t21c_rs.rs");
      const auto bp = xar_path_join(td, "t21c_rs_bin");
      const auto tail = "\nfn main() { let u = join_u8(vec![1, 2], vec![3]); let p = push_u8(u, 255); println!(\"{}|{:?}\", p.len(), p); }\n";
      [[maybe_unused]] const auto _w = al_write_file(rp, al_cat(rs, tail));
      const auto cr = al_sys_exec(al_list(rc, "--edition=2021", "-o", bp, rp), "");
      [[maybe_unused]] const auto _u1 = xar_safe_unlink(rp);
      if (!(al_head(cr) == int64_t{0})) {
        (void)(al_print(al_cat("  t21c rustc: ", xar_trim(al_nth(int64_t{2}, cr)))));
        return nullptr;
      } else {
        const auto rr = al_sys_exec(al_list(bp), "");
        [[maybe_unused]] const auto _u2 = xar_safe_unlink(bp);
        if ((al_head(rr) == int64_t{0}) &&
          al_equal(xar_trim(al_head(al_tail(rr))), "4|[1, 2, 3, 255]")) {
          return true;
        } else {
          (void)(al_print(al_cat("  t21c rust run: ", xar_trim(al_head(al_tail(rr))))));
          return nullptr;
        }
      }
    }
  }();
  return (al_truthy(ok_tsc) && al_truthy(ok_rc));
}

/// Run all Wave-T21 Pillar C renderer self-tests (10 targets, live execution, fail-closed diagnostics, shadowing).
// effects: (!io !fs !exec !try)
[[nodiscard]] bool xar_st_t21c(auto td) {
  const auto ok_all = xar_t21_st_all_targets();
  const auto ok_py = xar_t21_st_run_py(td);
  const auto ok_js = xar_t21_st_run_js(td);
  const auto ok_go = xar_t21_st_run_go(td);
  const auto ok_cpp = xar_t21_st_run_cpp(td);
  const auto ok_opt = xar_t21_st_run_opt_tools(td);
  const auto ok_fc = xar_t21_st_fail_closed_and_shadow();
  const auto all_ok = al_and(
    ok_all,
    [&]() -> AlVal {
      return al_and(
        ok_py,
        [&]() -> AlVal {
          return al_and(
            ok_js,
            [&]() -> AlVal {
              return al_and(
                ok_go,
                [&]() -> AlVal {
                  return al_and(ok_cpp, [&]() -> AlVal { return al_and(ok_opt, [&]() -> AlVal { return ok_fc; }); });
                }
              );
            }
          );
        }
      );
    }
  );
  return al_truthy(xar_st_report(
    "t21c-linear-vecn-and-six-family-builtins",
    all_ok,
    "10 targets compound lengths, 6-family checked helpers (py/js/go/cpp live + opt tsc/rustc), fail-closed diagnostics, shadowing"
  ));
}

