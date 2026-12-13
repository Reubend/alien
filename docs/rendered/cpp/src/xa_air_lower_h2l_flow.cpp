// [Alien pure view (cpp) | 236 fns, 0 structs | 0 effectful]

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

using AlMap = std::unordered_map<AlVal, AlVal>;

inline AlSym al_sym(std::string s) { return AlSym{std::move(s)}; }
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
template <typename T> inline bool al_list_empty(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.has_value(); *x; }) return !x.has_value() || al_list_empty(*x);
  else if constexpr (!std::is_same_v<D, std::string> &&
                     requires { typename D::value_type; x.empty(); std::declval<D&>().push_back(std::declval<typename D::value_type>()); }) return x.empty();
  else return al_is_null(x);
}
template <typename T> inline bool al_truthy(const T& x) { return !al_is_null(x); }
template <typename A, typename F> inline AlVal al_and(const A& a, F&& b) { return al_truthy(a) ? AlVal(b()) : AlVal(nullptr); }
template <typename A, typename F> inline AlVal al_or(const A& a, F&& b) { return al_truthy(a) ? AlVal(a) : AlVal(b()); }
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
template <typename A, typename B> inline auto al_shr(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a))) >> (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL);
  } else { (void)a; (void)b; return AlVal{}; }
}
template <typename A, typename B> inline auto al_fx_add(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) + static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) + AlVal(b); }
}
template <typename A, typename B> inline auto al_fx_sub(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) - static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) - AlVal(b); }
}
template <typename A, typename B> inline auto al_fx_mul(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) * static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) * AlVal(b); }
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
template <typename T> inline bool al_is_pair(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.head; x.tail; } || requires { x.first; x.second; }) { (void)x; return true; }
  else if constexpr (requires { x.empty(); } && !std::is_same_v<D, std::string>) return !x.empty();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_pair(*x);
  else { (void)x; return false; }
}
template <typename T> inline bool al_is_vec(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.size(); x.data(); } && !std::is_same_v<D, std::string>) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_vec(*x);
  else { (void)x; return false; }
}
template <typename T> inline bool al_is_str(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_same_v<D, std::string> || std::is_same_v<D, const char*> || std::is_same_v<D, std::string_view>) { (void)x; return true; }
  else if constexpr (requires { x.is_str(); }) return x.is_str();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_str(*x);
  else { (void)x; return false; }
}
template <typename T> inline bool al_is_int(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_integral_v<D> && !std::is_same_v<D, bool>) { (void)x; return true; }
  else if constexpr (requires { x.is_int(); }) return x.is_int();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_int(*x);
  else { (void)x; return false; }
}
template <typename T> inline bool al_is_f64(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_floating_point_v<D>) { (void)x; return true; }
  else if constexpr (requires { x.is_f64(); }) return x.is_f64();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_f64(*x);
  else { (void)x; return false; }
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
template <typename T> inline double al_f64(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_arithmetic_v<D> && !std::is_same_v<D, bool>) return static_cast<double>(x);
  else if constexpr (std::is_same_v<D, AlVal>) return static_cast<double>(x);
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_f64(*x) : 0.0;
  else { (void)x; return 0.0; }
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
template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
template <typename C, typename I, typename V> inline C al_vec_set(C c, const I& idx, const V& v) {
  if constexpr (requires { c.size(); c[std::size_t{0}]; typename C::value_type; }) {
    using E = typename C::value_type;
    const int64_t k = al_int(idx);
    if (k >= 0 && k < static_cast<int64_t>(c.size())) {
      if constexpr (std::is_integral_v<E> && !std::is_same_v<E, bool>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_int(v));
      else if constexpr (std::is_floating_point_v<E>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_f64(v));
      else c[static_cast<std::size_t>(k)] = static_cast<E>(v);
    }
  } else { (void)idx; (void)v; }
  return c;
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
template <typename M, typename K> inline bool al_has(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; m.find(static_cast<typename DM::key_type>(k)); }) {
    return m.find(static_cast<typename DM::key_type>(k)) != m.end();
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_has(*mp, k);
    return false;
  } else { (void)m; (void)k; return false; }
}
template <typename M, typename K> inline auto al_del(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    DM r = m; r.erase(static_cast<typename DM::key_type>(k)); return r;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_del(*mp, k);
    return AlMap{};
  } else { (void)m; (void)k; return AlMap{}; }
}
template <typename M> inline auto al_map_keys(const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; }) {
    std::vector<typename DM::key_type> out; out.reserve(m.size());
    for (const auto& kv : m) out.push_back(kv.first);
    return out;
  } else { (void)m; return std::vector<AlVal>{}; }
}
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_air_h2l_localf_prune_insts(auto insts, auto i, auto b, auto cands);
[[nodiscard]] AlVal xa_air_h2l_localf_prune_ops(auto ops, auto b, auto cands);
[[nodiscard]] AlVal xa_air_h2l_fp_args_known_p(auto args, auto ps, auto kmap);
[[nodiscard]] AlVal xa_air_h2l_fp_pair_bad(auto ps, auto evs, auto later, auto anc, auto al, auto cands, auto ercs, auto acc);
[[nodiscard]] AlVal xa_air_h2l_fp_clash_all(auto p, auto qs, auto anc, auto al, auto cands, auto ercs, auto acc);
[[nodiscard]] AlVal xa_air_h2l_fp_clash(auto p, auto q, auto anc, auto al, auto cands, auto ercs, auto acc);
[[nodiscard]] AlVal xa_air_h2l_fp_al_clash(auto us, auto vs, auto al, auto cands, auto ercs, auto acc);
[[nodiscard]] AlVal xa_air_h2l_fp_al_clash1(auto u, auto vs, auto al, auto cands, auto ercs, auto acc);
[[nodiscard]] AlVal xa_air_h2l_fp_resolve(auto xs, auto cands, auto ercs, auto acc);
[[nodiscard]] AlVal xa_air_h2l_fp_inter(auto xs, auto m, auto acc);
[[nodiscard]] AlVal xa_air_h2l_fp_drop_name(auto p, auto xs, auto acc);
[[nodiscard]] AlVal xa_air_h2l_fp_anc(auto stk, auto rdeps, auto seen);
[[nodiscard]] AlVal xa_air_h2l_fp_edges_ops(auto ops, auto sn, auto acc);
[[nodiscard]] AlVal xa_air_h2l_fp_rdeps_pairs(auto prs, auto ncap, auto rb, auto acc);
[[nodiscard]] AlVal xa_air_h2l_fp_al_get(auto al, auto x, auto y);
[[nodiscard]] AlVal xa_air_h2l_fp_al_edge(auto ps, auto prs, auto ncap, auto dmap, auto ti, auto idom, auto al, auto changed);
[[nodiscard]] AlVal xa_air_h2l_fp_al_r1(auto y, auto a, auto qs, auto ncap, auto al, auto changed);
[[nodiscard]] AlVal xa_air_h2l_fp_al_r2(auto y, auto a, auto zs, auto prs, auto dmap, auto ti, auto idom, auto al, auto changed);
[[nodiscard]] AlVal xa_air_h2l_fp_pair_name_p(auto z, auto prs);
[[nodiscard]] AlVal xa_air_h2l_fp_cand_blk_ps(auto ps, auto b, auto in_er, auto cands, auto dmap, auto ercs);
[[nodiscard]] AlVal xa_air_h2l_fp_name_in_p(auto p, auto xs);
[[nodiscard]] AlVal xa_air_h2l_fp_set_add(auto xs, auto acc);
[[nodiscard]] AlVal xa_air_h2l_fp_all_in_p(auto xs, auto m);
[[nodiscard]] AlVal xa_air_h2l_fp_memo_pass(auto names, auto deps, auto keep, auto memo, auto changed);
[[nodiscard]] AlVal xa_air_h2l_fp_any_in_p(auto xs, auto m);
[[nodiscard]] AlVal xa_air_h2l_fp_mat_one(auto p, auto c, auto st);
[[nodiscard]] AlVal xa_air_h2l_blks_loop_term(auto blocks, auto b, auto nb, auto valtbl, auto bvt, auto fp, auto up, auto seed, auto insts, auto term, auto st1, auto st);
[[nodiscard]] AlVal xa_air_h2l_bce_minlen(auto r, auto ml);
[[nodiscard]] AlVal xa_air_h2l_bce_cond_fact(auto c_op, auto truth, auto subst, auto valtbl, auto blocks, auto lenof, auto ml);
[[nodiscard]] AlVal xa_air_h2l_bce_cmp_fact(auto op, auto rel, auto truth, auto a, auto b, auto subst, auto valtbl, auto blocks, auto lenof, auto ml);
[[nodiscard]] AlVal xa_air_h2l_bce_add_fact(auto op, auto ins, auto subst, auto valtbl, auto blocks, auto ml);
[[nodiscard]] AlVal xa_air_h2l_bce_var_read(auto op, auto ins, auto subst, auto valtbl, auto blocks);
[[nodiscard]] AlVal xa_air_h2l_bce_var_read_ops(auto v_op, auto i_op, auto subst, auto valtbl, auto blocks);
[[nodiscard]] AlVal xa_air_h2l_bce_inb_p(auto r, auto i, auto ml);
[[nodiscard]] AlVal xa_air_h2l_bce_induct_params(auto ps, auto j, auto bname, auto preds, auto blocks, auto subst, auto valtbl, auto ends, auto deny, auto ml, auto obl);
[[nodiscard]] AlVal xa_air_h2l_bce_induct_edges(auto preds, auto j, auto pn, auto bname, auto blocks, auto subst, auto valtbl, auto ends, auto acc);
[[nodiscard]] AlVal xa_air_h2l_bce_induct_args(auto eds, auto j, auto pn, auto pend, auto subst, auto valtbl, auto blocks, auto acc);
[[nodiscard]] AlVal xa_air_h2l_bce_back_arg_p(auto a, auto pn, auto subst, auto valtbl, auto blocks);
[[nodiscard]] AlVal xa_air_lin_cmp_pair(auto op, auto a, auto b, auto la, auto lb, auto ka, auto kb, auto subst, auto valtbl, auto blocks, auto lenof);
[[nodiscard]] AlVal xa_air_lin_cmp_fact(auto op, auto rel, auto truth, auto ea, auto eb, auto ml);
[[nodiscard]] AlVal xa_air_lin_bfs(auto stk, auto i, auto targets, auto ml, auto seen, auto steps);
[[nodiscard]] AlVal xa_air_lin_ub_closure(auto i, auto r, auto ml);
[[nodiscard]] AlVal xa_air_lin_induct_param(auto preds, auto j, auto pn, auto bname, auto blocks, auto subst, auto ends, auto ml, auto obl);
[[nodiscard]] AlVal xa_air_h2l_bce_param_fact_list(auto fs, auto pn, auto cls, auto ml);
[[nodiscard]] AlVal xa_air_h2l_bce_len_exact(auto kt, auto root, auto ins, auto valtbl, auto blocks, auto ml);
[[nodiscard]] AlVal xa_air_h2l_bce_kt_kind(auto kt);
[[nodiscard]] AlVal xa_air_h2l_bce_kind_proven_p(auto k, auto ins, auto valtbl, auto blocks);
[[nodiscard]] AlVal xa_air_h2l_bce_mem_fact_p(auto f, auto fs);
[[nodiscard]] AlVal xa_air_h2l_fuse_cands(auto blocks, auto b, auto nb, auto blkidx, auto emap, auto irefs, auto acc);
[[nodiscard]] AlVal xa_air_h2l_fuse_cand(auto blk, auto blkidx, auto emap, auto irefs);
[[nodiscard]] AlVal xa_air_h2l_fuse_cvars(auto ks, auto cands, auto acc);
[[nodiscard]] AlVal xa_air_h2l_fuse_uses(auto blocks, auto b, auto nb, auto cset, auto acc);
[[nodiscard]] AlVal xa_air_h2l_fuse_uses_insts(auto insts, auto i, auto n, auto cset, auto acc);
[[nodiscard]] AlVal xa_air_h2l_fuse_count_ops(auto ops, auto cset, auto acc);
[[nodiscard]] AlVal xa_air_h2l_fuse_keep(auto ks, auto cands, auto uses, auto acc);
[[nodiscard]] AlVal xa_air_h2l_emit_is_br(auto fz, auto st);
[[nodiscard]] AlVal xa_air_h2l_emit_subtag_br(auto subv, auto subtags, auto tblk, auto fblk, auto src, auto st);
[[nodiscard]] AlVal xa_air_h2l_vs_with(auto vs, auto i, auto v);
[[nodiscard]] AlVal xa_air_h2l_vs_leave(auto b, auto st);
[[nodiscard]] AlVal xa_air_h2l_fn_core(auto fn, auto fn_base, auto data_map);

/// Keep function-signature names reserved even in parsed AIR where only block parameters are indexed.
// local
[[nodiscard]] AlVal xa_air_h2l_reserve_params(auto ps, auto used) {
  if (al_is_null(ps)) {
    return used;
  } else {
    const auto name = al_head(al_head(ps));
    return xa_air_h2l_reserve_params(
      al_tail(ps),
      al_if(al_has(used, name), [&]() { return used; }, [&]() { return xa_sb_put(name, true, used); })
    );
  }
}

/// Shortlist box producers before edge kind propagation. An immediate runtime callee cannot change under SSA substitution.
[[nodiscard]] AlVal xa_air_h2l_f64_site_p(auto op, auto args) {
  return al_or(
    al_equal(op, "h.f64.box"),
    [&]() -> AlVal {
      return al_and(
        al_equal(op, "call.rt"),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(args),
            [&]() -> AlVal {
              return al_and(
                al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto callee = al_str(xa_air_v_op_arg1(al_head(args)));
                    return al_or(
                      al_equal(callee, "rt_b_at"),
                      [&]() -> AlVal {
                        return al_or(
                          al_equal(callee, "rt_b_f32_vec_ref"),
                          [&]() -> AlVal {
                            return al_or(
                              al_string_eq_at(callee, int64_t{0}, "rt_b_f64"),
                              [&]() -> AlVal {
                                return al_or(
                                  al_equal(callee, "rt_b_bits_to_f64"),
                                  [&]() -> AlVal {
                                    return al_or(
                                      al_equal(callee, "rt_ffi_read_f64"),
                                      [&]() -> AlVal {
                                        return al_or(
                                          al_equal(callee, "rt_ffi_read_f32"),
                                          [&]() -> AlVal {
                                            return al_or(
                                              al_equal(callee, "rt_ffi_f64_dot_ptr"),
                                              [&]() -> AlVal {
                                                return xa_word_rt_f64_p(callee);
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
                  }();
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Propagate known kinds (fixnum immediates or typed variables) from a single predecessor's branch
/// arguments to target block parameters.
[[nodiscard]] AlVal xa_air_h2l_prop_param_kinds(auto params, auto args, auto kind_map) {
  if (al_is_null(params) || al_is_null(args)) {
    return kind_map;
  } else {
    const auto pnm = al_nth(int64_t{0}, al_head(params));
    const auto a = al_head(args);
    const auto ak = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(a), al_sym("imm-i"))) {
        return "fix";
      } else if (al_eq(xa_air_v_op_tag(a), al_sym("var"))) {
        return xa_sb_get_val(xa_air_v_op_arg1(a), kind_map);
      } else {
        return nullptr;
      }
    }();
    const auto nkm = al_if(((!al_is_null(ak)) && al_is_null(xa_sb_has_p(pnm, kind_map))), [&]() { return xa_sb_put(pnm, ak, kind_map); }, [&]() { return kind_map; });
    return xa_air_h2l_prop_param_kinds(al_tail(params), al_tail(args), nkm);
  }
}

/// Propagate kinds along a non-handler block's only forward edge. Instruction-level targets may have extra edges.
// local
[[nodiscard]] AlVal xa_air_h2l_prop_single_pred(auto blocks, auto b, auto nb, auto emap, auto irefs, auto kind_map) {
  if (b >= nb) {
    return kind_map;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto ps = xa_air_blk_params(blk);
    const auto bname = xa_air_blk_name(blk);
    const auto edges = al_if(al_is_pair(ps), [&]() { return al_get(emap, bname); }, [&]() { return nullptr; });
    const auto edge = al_if((al_is_pair(edges) && al_is_null(al_tail(edges))), [&]() { return al_head(edges); }, [&]() { return nullptr; });
    const auto nkm = [&]() -> AlVal {
      if (al_is_pair(edge) &&
        (al_head(edge) < b) &&
        (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) &&
        (!(al_has(irefs, bname))) &&
        (xa_list_len(ps) == xa_list_len(al_tail(edge)))) {
        return xa_air_h2l_prop_param_kinds(ps, al_tail(edge), kind_map);
      } else {
        return kind_map;
      }
    }();
    return xa_air_h2l_prop_single_pred(blocks, al_fx_add(b, int64_t{1}), nb, emap, irefs, nkm);
  }
}

/// Record terminator edges as target -> list of (source index . arguments), including repeated switch targets.
// local
[[nodiscard]] AlVal xa_air_h2l_rec_edge_args(auto ops, auto b, auto emap) {
  if (al_is_null(ops)) {
    return emap;
  } else {
    const auto opnd = al_head(ops);
    if (al_eq(xa_air_v_op_tag(opnd), al_sym("blk-ref"))) {
      const auto tname = al_nth(int64_t{1}, opnd);
      return xa_air_h2l_rec_edge_args(
        al_tail(ops),
        b,
        al_put(emap, tname, al_cons(al_cons(b, al_nth(int64_t{2}, opnd)), al_get(emap, tname)))
      );
    } else if (al_is_pair(opnd) && al_eq(al_head(opnd), al_sym("sw-arm"))) {
      return xa_air_h2l_rec_edge_args(al_cons(al_nth(int64_t{2}, opnd), al_tail(ops)), b, emap);
    } else {
      return xa_air_h2l_rec_edge_args(al_tail(ops), b, emap);
    }
  }
}

/// Add the blocks named by blk-ref operands (bare or inside sw-arm groups) of one non-terminator instruction (catch
/// handlers, h.case arms) to `acc`.
[[nodiscard]] AlVal xa_air_h2l_mark_inst_blkrefs(auto ops, auto acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto o = al_head(ops);
    const auto tag = al_if(al_is_pair(o), [&]() { return al_head(o); }, [&]() { return nullptr; });
    if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_air_h2l_mark_inst_blkrefs(al_tail(ops), xa_sb_put(al_head(al_tail(o)), true, acc));
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      return xa_air_h2l_mark_inst_blkrefs(al_cons(al_nth(int64_t{2}, o), al_tail(ops)), acc);
    } else {
      return xa_air_h2l_mark_inst_blkrefs(al_tail(ops), acc);
    }
  }
}

/// True iff every recorded edge passes exactly np arguments.
[[nodiscard]] AlVal xa_air_h2l_mp_edges_arity_p(auto edges, auto np) {
  if (al_is_null(edges)) {
    return true;
  } else if (xa_list_len(al_tail(al_head(edges))) == np) {
    return xa_air_h2l_mp_edges_arity_p(al_tail(edges), np);
  } else {
    return nullptr;
  }
}

/// Convert recorded edge list `((src . args) ...)` into a list of argument vectors for O(1) param indexing.
[[nodiscard]] AlVal xa_air_h2l_mp_edges_vecs(auto edges, auto acc) {
  if (al_is_null(edges)) {
    return al_reverse(acc);
  } else {
    return xa_air_h2l_mp_edges_vecs(
      al_tail(edges),
      al_cons(xa_air_list_to_vec(al_tail(al_head(edges))), acc)
    );
  }
}

/// Param blocks eligible for edge-based kind inference: (bname params edge-vecs) in forward block order for each
/// non-entry, non-handler block that no instruction operand names and whose recorded edges all pass one arg per param.
[[nodiscard]] AlVal xa_air_h2l_mp_cands(auto blocks, auto b, auto nb, auto emap, auto irefs, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto bname = xa_air_blk_name(blk);
    const auto ps = xa_air_blk_params(blk);
    const auto edges = xa_sb_get_val(bname, emap);
    const auto ok = al_and(
      al_is_pair(ps),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(edges),
          [&]() -> AlVal {
            return al_and(
              (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))),
              [&]() -> AlVal {
                return al_and(
                  al_is_null(xa_sb_get_val(bname, irefs)),
                  [&]() -> AlVal {
                    return xa_air_h2l_mp_edges_arity_p(edges, xa_list_len(ps));
                  }
                );
              }
            );
          }
        );
      }
    );
    return xa_air_h2l_mp_cands(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      emap,
      irefs,
      al_if(al_truthy(ok), [&]() { return al_cons(al_list(bname, ps, xa_air_h2l_mp_edges_vecs(edges, nullptr)), acc); }, [&]() { return acc; })
    );
  }
}

/// Add the val-typed params of one candidate block that have no kind yet to the candidate set.
[[nodiscard]] AlVal xa_air_h2l_mp_cset_params(auto ps, auto kind_map, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    const auto pnm = al_nth(int64_t{0}, al_head(ps));
    return xa_air_h2l_mp_cset_params(
      al_tail(ps),
      kind_map,
      [&]() -> AlVal {
        if (al_truthy(xa_sb_has_p(pnm, kind_map)) ||
          (!(al_equal(al_str(al_nth(int64_t{1}, al_head(ps))), "val")))) {
          return acc;
        } else {
          return xa_sb_put(pnm, true, acc);
        }
      }()
    );
  }
}

/// Set of all not-yet-kinded params of the candidate blocks.
[[nodiscard]] AlVal xa_air_h2l_mp_cset(auto cands, auto kind_map, auto acc) {
  if (al_is_null(cands)) {
    return acc;
  } else {
    return xa_air_h2l_mp_cset(
      al_tail(cands),
      kind_map,
      xa_air_h2l_mp_cset_params(al_nth(int64_t{1}, al_head(cands)), kind_map, acc)
    );
  }
}

/// Canonical name of a kind that edge-based param inference propagates (fixnums, boxed `f64`, the list family, the
/// vector family, strings, symbols, maps and typed vectors; the `str`/`sym` kind aliases of `h.check` canonicalize),
/// else nil. A param every edge feeds a boxed `f64` (an `if`/`cond` join of f64 arms, a loop-carried float) becomes an
/// `f64` param: its consumers take the inline unboxed path and `xa-air-h2l-fp-select` may unbox it entirely.
[[nodiscard]] AlVal xa_air_h2l_mp_kind(auto k) {
  if (al_equal(k, "str")) {
    return "string";
  } else if (al_equal(k, "sym")) {
    return "symbol";
  } else if (al_equal(k, "fix") ||
    al_equal(k, "bigint") ||
    al_equal(k, "int") ||
    al_equal(k, "number") ||
    al_equal(k, "f64") ||
    al_equal(k, "pair") ||
    al_equal(k, "nil") ||
    al_equal(k, "list") ||
    al_equal(k, "vec") ||
    al_equal(k, "struct") ||
    al_equal(k, "raw-f64-struct") ||
    al_equal(k, "raw-i64-struct") ||
    al_equal(k, "string") ||
    al_equal(k, "symbol") ||
    al_equal(k, "map") ||
    al_equal(k, "future") ||
    al_equal(k, "i64-vec") ||
    al_equal(k, "f64-vec") ||
    al_equal(k, "f32-vec") ||
    al_equal(k, "i32-vec") ||
    al_equal(k, "u8-vec")) {
    return k;
  } else {
    return nullptr;
  }
}

/// True for the members of the integer family (`fix`, `bigint`, `int`).
[[nodiscard]] AlVal xa_air_h2l_mp_int_fam_p(auto k) {
  return (al_equal(k, "fix") || al_equal(k, "bigint") || al_equal(k, "int"));
}

/// True for the members of the numeric family (`fix`, `bigint`, `int`, `f64`, `number`).
[[nodiscard]] AlVal xa_air_h2l_mp_num_fam_p(auto k) {
  return al_or(
    xa_air_h2l_mp_int_fam_p(k),
    [&]() -> AlVal {
      return (al_equal(k, "f64") || al_equal(k, "number"));
    }
  );
}

/// True for the members of the list family (`pair`, `nil`, `list`).
[[nodiscard]] AlVal xa_air_h2l_mp_list_fam_p(auto k) {
  return (al_equal(k, "pair") || al_equal(k, "nil") || al_equal(k, "list"));
}

/// True for the members of the vector family (every one a tag-5 object with subtag 104, 120 or 152).
[[nodiscard]] AlVal xa_air_h2l_mp_vec_fam_p(auto k) {
  return (al_equal(k, "vec") ||
    al_equal(k, "struct") ||
    al_equal(k, "raw-f64-struct") ||
    al_equal(k, "raw-i64-struct"));
}

/// Kind of one edge argument under the current assumption: a propagated kind (`xa-air-h2l-mp-kind`; fixnum literals
/// count as "fix"), 'top (undecided candidate param) or 'none.
[[nodiscard]] AlVal xa_air_h2l_mp_arg_kind(auto a, auto kind_map, auto cset, auto pk) {
  const auto tg = xa_air_v_op_tag(a);
  if (al_eq(tg, al_sym("imm-i"))) {
    if (al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(a)))) {
      return "fix";
    } else {
      return al_sym("none");
    }
  } else if (al_eq(tg, al_sym("imm-nil"))) {
    return "nil";
  } else if (al_eq(tg, al_sym("var"))) {
    const auto vn = xa_air_v_op_arg1(a);
    const auto k = xa_sb_get_val(vn, kind_map);
    if (!al_is_null(k)) {
      const auto ck = xa_air_h2l_mp_kind(k);
      if (al_is_null(ck)) {
        return al_sym("none");
      } else {
        return ck;
      }
    } else {
      const auto p = xa_sb_get_val(vn, pk);
      if (!al_is_null(p)) {
        return p;
      } else if (al_truthy(xa_sb_has_p(vn, cset))) {
        return al_sym("top");
      } else {
        return al_sym("none");
      }
    }
  } else {
    return al_sym("none");
  }
}

/// Lattice join of edge kinds: 'top is the identity, 'none absorbs, equal kinds stay, two members of the list or vector
/// family widen to `list` or `vec`, and any other pair is 'none.
[[nodiscard]] AlVal xa_air_h2l_mp_meet(auto acc, auto k) {
  if (al_eq(k, al_sym("top"))) {
    return acc;
  } else if (al_eq(acc, al_sym("top"))) {
    return k;
  } else if (al_eq(acc, al_sym("none")) || al_eq(k, al_sym("none"))) {
    return al_sym("none");
  } else if (al_equal(acc, k)) {
    return acc;
  } else if (al_truthy(xa_air_h2l_mp_list_fam_p(acc)) && al_truthy(xa_air_h2l_mp_list_fam_p(k))) {
    return "list";
  } else if (al_truthy(xa_air_h2l_mp_vec_fam_p(acc)) && al_truthy(xa_air_h2l_mp_vec_fam_p(k))) {
    return "vec";
  } else if (al_truthy(xa_air_h2l_mp_int_fam_p(acc)) && al_truthy(xa_air_h2l_mp_int_fam_p(k))) {
    return "int";
  } else if (al_truthy(xa_air_h2l_mp_num_fam_p(acc)) && al_truthy(xa_air_h2l_mp_num_fam_p(k))) {
    return "number";
  } else {
    return al_sym("none");
  }
}

/// Meet of argument j over every edge argument vector.
[[nodiscard]] AlVal xa_air_h2l_mp_edges_meet(auto edges, auto j, auto kind_map, auto cset, auto pk, auto acc) {
  if (al_is_null(edges) || al_eq(acc, al_sym("none"))) {
    return acc;
  } else {
    return xa_air_h2l_mp_edges_meet(
      al_tail(edges),
      j,
      kind_map,
      cset,
      pk,
      xa_air_h2l_mp_meet(
        acc,
        xa_air_h2l_mp_arg_kind(al_vec_ref(al_head(edges), j), kind_map, cset, pk)
      )
    );
  }
}

/// Re-evaluate the candidate params of one block; returns (pk . changed). States only descend (top -> kind -> family
/// kind -> none), so params already at `'none` are skipped immediately.
[[nodiscard]] AlVal xa_air_h2l_mp_update_params(auto ps, auto j, auto edges, auto kind_map, auto cset, auto pk, auto changed) {
  if (al_is_null(ps)) {
    return al_cons(pk, changed);
  } else {
    const auto pnm = al_nth(int64_t{0}, al_head(ps));
    if (!(al_truthy(xa_sb_has_p(pnm, cset)))) {
      return xa_air_h2l_mp_update_params(
        al_tail(ps),
        al_fx_add(j, int64_t{1}),
        edges,
        kind_map,
        cset,
        pk,
        changed
      );
    } else {
      const auto cur0 = xa_sb_get_val(pnm, pk);
      if (al_eq(cur0, al_sym("none"))) {
        return xa_air_h2l_mp_update_params(
          al_tail(ps),
          al_fx_add(j, int64_t{1}),
          edges,
          kind_map,
          cset,
          pk,
          changed
        );
      } else {
        const auto cur = al_if(al_is_null(cur0), [&]() { return al_sym("top"); }, [&]() { return cur0; });
        const auto nk = xa_air_h2l_mp_edges_meet(edges, j, kind_map, cset, pk, al_sym("top"));
        if (al_eq(nk, al_sym("top")) || al_equal(nk, cur)) {
          return xa_air_h2l_mp_update_params(
            al_tail(ps),
            al_fx_add(j, int64_t{1}),
            edges,
            kind_map,
            cset,
            pk,
            changed
          );
        } else {
          return xa_air_h2l_mp_update_params(
            al_tail(ps),
            al_fx_add(j, int64_t{1}),
            edges,
            kind_map,
            cset,
            xa_sb_put(pnm, nk, pk),
            true
          );
        }
      }
    }
  }
}

/// One pass over all candidate blocks; returns (pk . changed).
[[nodiscard]] AlVal xa_air_h2l_mp_pass(auto cands, auto kind_map, auto cset, auto pk, auto changed) {
  if (al_is_null(cands)) {
    return al_cons(pk, changed);
  } else {
    const auto c = al_head(cands);
    const auto r = xa_air_h2l_mp_update_params(
      al_nth(int64_t{1}, c),
      int64_t{0},
      al_nth(int64_t{2}, c),
      kind_map,
      cset,
      pk,
      changed
    );
    return xa_air_h2l_mp_pass(al_tail(cands), kind_map, cset, al_head(r), al_tail(r));
  }
}

/// Iterate passes to the greatest fixpoint; a run that has not converged within `iters` passes infers nothing.
[[nodiscard]] AlVal xa_air_h2l_mp_fix(auto cands, auto kind_map, auto cset, auto pk, auto iters) {
  const auto r = xa_air_h2l_mp_pass(cands, kind_map, cset, pk, nullptr);
  if (al_is_null(al_tail(r))) {
    return al_head(r);
  } else if (iters <= int64_t{0}) {
    return AlMap{};
  } else {
    return xa_air_h2l_mp_fix(cands, kind_map, cset, al_head(r), al_fx_sub(iters, int64_t{1}));
  }
}

/// Copy the params that settled on a concrete kind into the kind map.
[[nodiscard]] AlVal xa_air_h2l_mp_merge(auto ks, auto pk, auto kind_map) {
  if (al_is_null(ks)) {
    return kind_map;
  } else {
    const auto k = xa_sb_get_val(al_head(ks), pk);
    return xa_air_h2l_mp_merge(
      al_tail(ks),
      pk,
      al_if(al_is_str(k), [&]() { return xa_sb_put(al_head(ks), k, kind_map); }, [&]() { return kind_map; })
    );
  }
}

/// Edge-based kinds for params of multi-predecessor blocks (loop headers, joins): a param gets the join of the kinds
/// every incoming terminator edge passes, with params passed around a cycle optimistically assumed to agree until some
/// edge disagrees (`sc` is the edge pair from xa-air-h2l-scan-meta). Lets h2l drop tag checks on loop-carried typed counters,
/// accumulators and lists (a `list` param tested non-nil is a pair).
[[nodiscard]] AlVal xa_air_h2l_prop_multi_pred(auto blocks, auto nb, auto sc, auto kind_map) {
  const auto cands = xa_air_h2l_mp_cands(blocks, int64_t{1}, nb, al_head(sc), al_tail(sc), nullptr);
  const auto cset = xa_air_h2l_mp_cset(cands, kind_map, AlMap{});
  if (al_len(cset) == int64_t{0}) {
    return kind_map;
  } else {
    const auto pk = xa_air_h2l_mp_fix(
      cands,
      kind_map,
      cset,
      AlMap{},
      al_fx_add(al_fx_mul(int64_t{4}, al_len(cset)), int64_t{4})
    );
    return xa_air_h2l_mp_merge(al_map_keys(pk), pk, kind_map);
  }
}

/// Classify an instruction as an inline unboxed-f64 consumer (`'unbox`, `'sqrt` (one f64 operand: `f64sqrt`,
/// `f64->bits`, `f64->int` or `int`), `'f64-to-str`, `'f64-set`, `'f64-push` (an inline float append), `'bin` or the
/// `f64-vec-axpy` / `f64-vec-scale` scalar kinds of `xa-air-h2l-f64v-sc-site`) that can read `f64-unbox-map` directly.
[[nodiscard]] AlVal xa_air_h2l_is_f64_consumer_op_p(auto op, auto args, auto dsts, auto attrs, auto valtbl) {
  if (al_equal(op, "h.f64.unbox") &&
    (xa_list_len(args) == int64_t{1}) &&
    al_is_pair(dsts) &&
    al_is_null(al_tail(dsts)) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl), "val") &&
    al_equal(xa_air_v_dst_type(al_head(dsts)), "f64")) {
    return al_sym("unbox");
  } else if (al_equal(op, "call.rt") &&
    al_is_pair(dsts) &&
    al_is_null(al_tail(dsts)) &&
    al_truthy([&]() -> AlVal {
      const auto d0ty = xa_air_v_dst_type(al_head(dsts));
      return (al_is_null(d0ty) || al_equal(d0ty, "val"));
    }()) &&
    al_is_pair(args) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-sym"))) {
    const auto cname = al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, args)));
    const auto ca = xa_air_v_get_attr(attrs, "cap");
    if ((al_is_null(ca) || al_equal(al_str(al_tail(ca)), "ffi")) &&
      (al_equal(cname, "rt_ffi_write_f64") || al_equal(cname, "rt_ffi_write_f32")) &&
      (xa_list_len(args) == int64_t{4}) &&
      (!(al_is_null(al_nth(int64_t{0}, al_head(dsts))))) &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val") &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{3}, args), valtbl), "val")) {
      return al_sym("f64-set");
    } else if (!al_is_null(ca)) {
      return nullptr;
    } else if (!(al_is_null(xa_air_h2l_f64v_sc_site(cname, args, al_nth(int64_t{0}, al_head(dsts)), valtbl)))) {
      return al_head(xa_air_h2l_f64v_sc_site(cname, args, al_nth(int64_t{0}, al_head(dsts)), valtbl));
    } else if ((!al_is_null(xa_air_h2l_f64_un_lop(cname))) &&
      (xa_list_len(args) == int64_t{2}) &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val")) {
      return al_sym("sqrt");
    } else if (al_equal(cname, "rt_b_f64_to_str") &&
      (xa_list_len(args) == int64_t{2}) &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val")) {
      return al_sym("f64-to-str");
    } else if ((al_equal(cname, "rt_fbip_f64_vec_set") || al_equal(cname, "rt_fbip_f32_vec_set")) &&
      (xa_list_len(args) == int64_t{4}) &&
      (!(al_is_null(al_nth(int64_t{0}, al_head(dsts))))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val") &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{3}, args), valtbl), "val")) {
      return al_sym("f64-set");
    } else if (al_truthy(xa_air_h2l_word_pushf_p(cname, args, valtbl, al_nth(int64_t{0}, al_head(dsts))))) {
      return al_sym("f64-push");
    } else if (al_truthy(xa_air_h2l_word_f2b_p(cname, args, valtbl, al_nth(int64_t{0}, al_head(dsts))))) {
      return al_sym("sqrt");
    } else if (al_truthy(xa_air_h2l_f2i_p(cname, args, valtbl, al_nth(int64_t{0}, al_head(dsts))))) {
      return al_sym("sqrt");
    } else if (((!al_is_null(xa_air_h2l_f64_bin_lop(cname))) ||
        (!al_is_null(xa_air_h2l_f64_cmp_pred(cname)))) &&
      (xa_list_len(args) == int64_t{3}) &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val")) {
      return al_sym("bin");
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Check whether an instruction produces a boxed `f64` (`h.f64.box`, known-f64 `f64` math/sqrt, `rt_b_f64`, a
/// typed `f64-vec` element read, or `f64-vec-sum` / `f64-vec-dot`) eligible for box elision.
[[nodiscard]] AlVal xa_air_h2l_is_f64_box_cand_p(auto op, auto args, auto orig_args, auto dsts, auto attrs, auto valtbl, [[maybe_unused]] auto blocks, auto kmap) {
  if (!(al_is_pair(dsts) && al_is_null(al_tail(dsts)))) {
    return nullptr;
  } else {
    const auto d0ty = xa_air_v_dst_type(al_head(dsts));
    if (al_equal(op, "h.f64.box") &&
      (xa_list_len(args) == int64_t{1}) &&
      al_equal(xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl), "f64") &&
      (al_is_null(d0ty) || al_equal(d0ty, "val")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var"))) {
      return true;
    } else if (al_equal(op, "call.rt") &&
      (al_is_null(d0ty) || al_equal(d0ty, "val")) &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-sym"))) {
      const auto cname = al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, args)));
      const auto ca = xa_air_v_get_attr(attrs, "cap");
      if ((al_is_null(ca) || al_equal(al_str(al_tail(ca)), "ffi")) &&
        (al_truthy(xa_air_h2l_ffi_f64_read_p(cname, args, valtbl)) ||
          al_truthy(xa_air_h2l_ffi_f64_dot_p(cname, args, al_nth(int64_t{0}, al_head(dsts)), valtbl)))) {
        return true;
      } else if (!al_is_null(ca)) {
        return nullptr;
      } else if (al_truthy(xa_air_h2l_fma_inline_p(cname, args, orig_args, kmap))) {
        return true;
      } else if ((!al_is_null(xa_air_h2l_f64_bin_lop(cname))) &&
        (xa_list_len(args) == int64_t{3}) &&
        al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
        al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val")) {
        return al_and(
          al_or(
            xa_air_h2l_op_is_kind_p(al_nth(int64_t{1}, orig_args), kmap, "f64"),
            [&]() -> AlVal {
              return xa_air_h2l_op_is_kind_p(al_nth(int64_t{1}, args), kmap, "f64");
            }
          ),
          [&]() -> AlVal {
            return al_or(
              xa_air_h2l_op_is_kind_p(al_nth(int64_t{2}, orig_args), kmap, "f64"),
              [&]() -> AlVal {
                return xa_air_h2l_op_is_kind_p(al_nth(int64_t{2}, args), kmap, "f64");
              }
            );
          }
        );
      } else if ((!al_is_null(xa_air_h2l_f64_un_lop(cname))) &&
        (xa_list_len(args) == int64_t{2}) &&
        al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val")) {
        return al_or(
          xa_air_h2l_op_is_kind_p(al_nth(int64_t{1}, orig_args), kmap, "f64"),
          [&]() -> AlVal {
            return xa_air_h2l_op_is_kind_p(al_nth(int64_t{1}, args), kmap, "f64");
          }
        );
      } else if ((al_equal(cname, "rt_b_f64") || al_equal(cname, "rt_b_f64_i64")) &&
        (xa_list_len(args) == int64_t{2}) &&
        al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val")) {
        return true;
      } else if (al_truthy(xa_air_h2l_tvec_float_p(xa_air_h2l_tvec_ref_kind(cname, args, orig_args, dsts, attrs, kmap, valtbl)))) {
        return true;
      } else if (al_truthy(xa_air_h2l_f64v_red_p(cname, args, al_nth(int64_t{0}, al_head(dsts)), valtbl))) {
        return true;
      } else if (al_truthy(xa_air_h2l_word_f64_p(cname, args, valtbl))) {
        return true;
      } else if (al_truthy(xa_air_h2l_word_b2f_p(cname, args, valtbl))) {
        return true;
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Boxes of raw f64 parameters may unbox from their dominating parameter in every block.
// local
[[nodiscard]] AlVal xa_air_h2l_pbox_add(auto op, auto dst, auto args, auto valtbl, auto pbox) {
  if (al_equal(op, "h.f64.box") &&
    al_is_pair(args) &&
    al_is_null(al_tail(args)) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
    const auto name = xa_air_v_op_arg1(al_head(args));
    const auto ve = xa_air_v_val_entry(name, valtbl);
    if ((!al_is_null(ve)) &&
      al_equal(al_str(al_nth(int64_t{1}, ve)), "f64") &&
      al_equal(al_str(al_nth(int64_t{5}, ve)), "param")) {
      return al_put(pbox, dst, name);
    } else {
      return pbox;
    }
  } else {
    return pbox;
  }
}

/// Confirm post-propagation box-elision candidates and collect raw parameter boxes from the same shortlist.
// local
[[nodiscard]] AlVal xa_air_h2l_f64_sites(auto sites, auto valtbl, auto blocks, auto subst, auto kmap, auto def_blk, auto cands, auto pbox) {
  if (al_is_null(sites)) {
    return al_list(def_blk, cands, pbox);
  } else {
    const auto site = al_head(sites);
    const auto ins = al_tail(site);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto dst = al_head(al_head(dsts));
    const auto op = al_str(xa_air_inst_op(ins));
    const auto orig_args = xa_air_inst_args(ins);
    const auto args = xa_air_h2l_subst_ops(orig_args, subst);
    const auto cand = xa_air_h2l_is_f64_box_cand_p(
      op,
      args,
      orig_args,
      dsts,
      xa_air_inst_attrs(ins),
      valtbl,
      blocks,
      kmap
    );
    return xa_air_h2l_f64_sites(
      al_tail(sites),
      valtbl,
      blocks,
      subst,
      kmap,
      al_if(al_truthy(cand), [&]() { return al_put(def_blk, dst, al_head(site)); }, [&]() { return def_blk; }),
      al_if(al_truthy(cand), [&]() { return al_cons(dst, cands); }, [&]() { return cands; }),
      xa_air_h2l_pbox_add(op, dst, orig_args, valtbl, pbox)
    );
  }
}

/// Mark every SSA variable (and its substitution root) referenced in arbitrary operands or terminators as
/// requiring a boxed representation.
[[nodiscard]] AlVal xa_air_h2l_mark_vars_stk(auto stk, auto subst, auto must_box) {
  if (al_is_null(stk)) {
    return must_box;
  } else {
    const auto opnd = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(opnd)) {
      return xa_air_h2l_mark_vars_stk(rem, subst, must_box);
    } else {
      const auto tag = al_head(opnd);
      if (al_eq(tag, al_sym("var"))) {
        const auto vn = al_nth(int64_t{1}, opnd);
        const auto rv = xa_air_h2l_resolve_var(vn, subst, int64_t{0});
        const auto mb1 = xa_sb_put(vn, true, must_box);
        return xa_air_h2l_mark_vars_stk(
          rem,
          subst,
          al_if(al_equal(rv, vn), [&]() { return mb1; }, [&]() { return xa_sb_put(rv, true, mb1); })
        );
      } else if (al_eq(tag, al_sym("blk-ref"))) {
        return xa_air_h2l_mark_vars_stk(xa_append_fast(al_nth(int64_t{2}, opnd), rem), subst, must_box);
      } else if (al_eq(tag, al_sym("sw-arm"))) {
        return xa_air_h2l_mark_vars_stk(al_cons(al_nth(int64_t{2}, opnd), rem), subst, must_box);
      } else {
        return xa_air_h2l_mark_vars_stk(rem, subst, must_box);
      }
    }
  }
}

/// Mark an f64 consumer operand as `must-box` if it crosses a basic-block boundary, differs from its
/// substitution alias, or pairs with a non-f64 sibling.
[[nodiscard]] AlVal xa_air_h2l_mark_f64_arg(auto opnd, auto orig_opnd, auto b, auto other_op, auto other_orig_op, auto is_bin, auto def_blk, auto kmap, auto pbox, auto must_box) {
  const auto mb0 = [&]() -> AlVal {
    if (al_eq(xa_air_v_op_tag(orig_opnd), al_sym("var")) &&
      ((!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")))) ||
        (!(al_equal(xa_air_v_op_arg1(orig_opnd), xa_air_v_op_arg1(opnd)))))) {
      return xa_sb_put(xa_air_v_op_arg1(orig_opnd), true, must_box);
    } else {
      return must_box;
    }
  }();
  if (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")))) {
    return mb0;
  } else {
    const auto vn = xa_air_v_op_arg1(opnd);
    const auto db = xa_sb_get_val(vn, def_blk);
    if ((al_is_null(db) || (db > b)) && (!(al_truthy(xa_sb_has_p(vn, pbox))))) {
      return xa_sb_put(vn, true, mb0);
    } else if (al_truthy(is_bin) &&
      (!(al_truthy(xa_air_h2l_op_is_kind_p(other_orig_op, kmap, "f64")) ||
        al_truthy(xa_air_h2l_op_is_kind_p(other_op, kmap, "f64"))))) {
      return xa_sb_put(vn, true, mb0);
    } else {
      return mb0;
    }
  }
}

/// Scan a block's instructions to mark every SSA value that escapes an intra-block unboxed f64 consumer
/// as `must-box`.
[[nodiscard]] AlVal xa_air_h2l_scan_f64_uses_insts(auto insts, auto i, auto n, auto b, auto valtbl, auto subst, auto def_blk, auto kmap, auto pbox, auto must_box) {
  if (i >= n) {
    return must_box;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto dsts = xa_air_inst_dsts(ins);
    const auto orig_args = xa_air_inst_args(ins);
    const auto args = xa_air_h2l_subst_ops(orig_args, subst);
    const auto ckind = [&]() -> AlVal {
      if (al_equal(op, "h.check") &&
        al_truthy(xa_air_h2l_check_known_p(
          xa_air_v_op_arg1(al_nth(int64_t{0}, args)),
          al_nth(int64_t{1}, args),
          kmap
        ))) {
        return al_sym("skip");
      } else if (al_equal(op, "call.rt") &&
        al_is_pair(dsts) &&
        al_is_null(xa_air_v_get_attr(xa_air_inst_attrs(ins), "cap")) &&
        al_truthy(xa_air_h2l_fma_inline_p(xa_air_v_callee_name(args), args, orig_args, kmap))) {
        return al_sym("fma");
      } else {
        return xa_air_h2l_is_f64_consumer_op_p(op, args, dsts, xa_air_inst_attrs(ins), valtbl);
      }
    }();
    const auto nmb = [&]() -> AlVal {
      if (al_eq(ckind, al_sym("skip"))) {
        return must_box;
      } else if (al_eq(ckind, al_sym("unbox"))) {
        return xa_air_h2l_mark_f64_arg(
          al_nth(int64_t{0}, args),
          al_nth(int64_t{0}, orig_args),
          b,
          nullptr,
          nullptr,
          nullptr,
          def_blk,
          kmap,
          pbox,
          must_box
        );
      } else if (al_eq(ckind, al_sym("sqrt"))) {
        return xa_air_h2l_mark_f64_arg(
          al_nth(int64_t{1}, args),
          al_nth(int64_t{1}, orig_args),
          b,
          nullptr,
          nullptr,
          nullptr,
          def_blk,
          kmap,
          pbox,
          must_box
        );
      } else if (al_eq(ckind, al_sym("f64-to-str"))) {
        return xa_air_h2l_mark_f64_arg(
          al_nth(int64_t{1}, args),
          al_nth(int64_t{1}, orig_args),
          b,
          nullptr,
          nullptr,
          nullptr,
          def_blk,
          kmap,
          pbox,
          must_box
        );
      } else if (al_eq(ckind, al_sym("f64-set"))) {
        const auto mb1 = xa_air_h2l_mark_vars_stk(
          al_list(al_nth(int64_t{1}, orig_args), al_nth(int64_t{2}, orig_args)),
          subst,
          must_box
        );
        return xa_air_h2l_mark_f64_arg(
          al_nth(int64_t{3}, args),
          al_nth(int64_t{3}, orig_args),
          b,
          nullptr,
          nullptr,
          nullptr,
          def_blk,
          kmap,
          pbox,
          mb1
        );
      } else if (al_eq(ckind, al_sym("f64-push"))) {
        const auto mb1 = xa_air_h2l_mark_vars_stk(al_list(al_nth(int64_t{1}, orig_args)), subst, must_box);
        return xa_air_h2l_mark_f64_arg(
          al_nth(int64_t{2}, args),
          al_nth(int64_t{2}, orig_args),
          b,
          nullptr,
          nullptr,
          nullptr,
          def_blk,
          kmap,
          pbox,
          mb1
        );
      } else if (al_eq(ckind, al_sym("f64-sc1")) || al_eq(ckind, al_sym("f64-sc2"))) {
        const auto si = xa_air_h2l_f64v_sc_idx(ckind);
        return xa_air_h2l_mark_f64_arg(
          al_nth(si, args),
          al_nth(si, orig_args),
          b,
          nullptr,
          nullptr,
          nullptr,
          def_blk,
          kmap,
          pbox,
          xa_air_h2l_mark_vars_stk(xa_air_h2l_f64v_sc_rest(ckind, orig_args), subst, must_box)
        );
      } else if (al_eq(ckind, al_sym("fma"))) {
        return xa_air_h2l_mark_fma_args(
          al_tail(args),
          al_tail(orig_args),
          b,
          def_blk,
          kmap,
          pbox,
          must_box
        );
      } else if (al_eq(ckind, al_sym("bin"))) {
        const auto mb1 = xa_air_h2l_mark_f64_arg(
          al_nth(int64_t{1}, args),
          al_nth(int64_t{1}, orig_args),
          b,
          al_nth(int64_t{2}, args),
          al_nth(int64_t{2}, orig_args),
          true,
          def_blk,
          kmap,
          pbox,
          must_box
        );
        return xa_air_h2l_mark_f64_arg(
          al_nth(int64_t{2}, args),
          al_nth(int64_t{2}, orig_args),
          b,
          al_nth(int64_t{1}, args),
          al_nth(int64_t{1}, orig_args),
          true,
          def_blk,
          kmap,
          pbox,
          mb1
        );
      } else {
        return xa_air_h2l_mark_vars_stk(orig_args, subst, must_box);
      }
    }();
    return xa_air_h2l_scan_f64_uses_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      valtbl,
      subst,
      def_blk,
      kmap,
      pbox,
      nmb
    );
  }
}

/// Mark the edge arguments of one `blk-ref` as `must-box`, except an argument defined in this block `b` that flows into
/// an unboxed f64 parameter (`conv`): its raw value is still in the block's `f64-unbox-map` at the terminator.
[[nodiscard]] AlVal xa_air_h2l_fp_mark_edge_args(auto args, auto qs, auto b, auto subst, auto def_blk, auto conv, auto must_box) {
  if (al_is_null(args)) {
    return must_box;
  } else {
    const auto a = al_head(args);
    const auto q = al_if(al_is_pair(qs), [&]() { return al_head(qs); }, [&]() { return nullptr; });
    const auto rv = al_if(al_eq(xa_air_v_op_tag(a), al_sym("var")), [&]() { return xa_air_h2l_resolve_var(xa_air_v_op_arg1(a), subst, int64_t{0}); }, [&]() { return nullptr; });
    const auto db = al_if(al_is_null(rv), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(rv, def_blk); });
    const auto keep = al_and(
      (!al_is_null(rv)),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(q),
          [&]() -> AlVal {
            return al_and(
              xa_sb_has_p(al_nth(int64_t{0}, q), conv),
              [&]() -> AlVal {
                return ((!al_is_null(db)) && (db <= b));
              }
            );
          }
        );
      }
    );
    return xa_air_h2l_fp_mark_edge_args(
      al_tail(args),
      al_if(al_is_pair(qs), [&]() { return al_tail(qs); }, [&]() { return nullptr; }),
      b,
      subst,
      def_blk,
      conv,
      al_if(al_truthy(keep), [&]() { return must_box; }, [&]() { return xa_air_h2l_mark_vars_stk(al_list(a), subst, must_box); })
    );
  }
}

/// Mark terminator operands as `must-box` (see `xa-air-h2l-fp-mark-edge-args` for edges into unboxed f64 params).
[[nodiscard]] AlVal xa_air_h2l_fp_mark_term(auto ops, auto b, auto subst, auto def_blk, auto conv, auto bpm, auto must_box) {
  if (al_is_null(ops)) {
    return must_box;
  } else {
    const auto o = al_head(ops);
    if (al_is_pair(o) && al_eq(al_head(o), al_sym("blk-ref"))) {
      return xa_air_h2l_fp_mark_term(
        al_tail(ops),
        b,
        subst,
        def_blk,
        conv,
        bpm,
        xa_air_h2l_fp_mark_edge_args(
          al_nth(int64_t{2}, o),
          xa_sb_get_val(al_nth(int64_t{1}, o), bpm),
          b,
          subst,
          def_blk,
          conv,
          must_box
        )
      );
    } else if (al_is_pair(o) && al_eq(al_head(o), al_sym("sw-arm"))) {
      return xa_air_h2l_fp_mark_term(
        al_cons(al_nth(int64_t{2}, o), al_tail(ops)),
        b,
        subst,
        def_blk,
        conv,
        bpm,
        must_box
      );
    } else {
      return xa_air_h2l_fp_mark_term(
        al_tail(ops),
        b,
        subst,
        def_blk,
        conv,
        bpm,
        xa_air_h2l_mark_vars_stk(al_list(o), subst, must_box)
      );
    }
  }
}

/// Scan all instructions and terminators of a function to compute the complete `must-box` set for f64
/// box-elision analysis.
[[nodiscard]] AlVal xa_air_h2l_scan_f64_uses_blks(auto blocks, auto b, auto nb, auto valtbl, auto subst, auto def_blk, auto kmap, auto conv, auto bpm, auto pbox, auto must_box) {
  if (b >= nb) {
    return must_box;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto mb1 = xa_air_h2l_scan_f64_uses_insts(
      insts,
      int64_t{0},
      al_len(insts),
      b,
      valtbl,
      subst,
      def_blk,
      kmap,
      pbox,
      must_box
    );
    const auto term = xa_air_blk_term(blk);
    const auto mb2 = [&]() -> AlVal {
      if (al_is_null(term)) {
        return mb1;
      } else if (al_len(conv) == int64_t{0}) {
        return xa_air_h2l_mark_vars_stk(xa_air_term_args(term), subst, mb1);
      } else {
        return xa_air_h2l_fp_mark_term(xa_air_term_args(term), b, subst, def_blk, conv, bpm, mb1);
      }
    }();
    return xa_air_h2l_scan_f64_uses_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      valtbl,
      subst,
      def_blk,
      kmap,
      conv,
      bpm,
      pbox,
      mb2
    );
  }
}

/// Subtract `must-box` variables from box-elision candidates to form the final `elide-box-set`.
[[nodiscard]] XaAirLStrSet xa_air_h2l_build_elide_set(XaAirLStrList cands, XaAirLStrSet must_box, XaAirLStrSet acc) {
  if (al_is_null(cands)) {
    return acc;
  } else {
    const auto v = al_head(cands);
    return xa_air_h2l_build_elide_set(
      al_tail(cands),
      must_box,
      al_if(al_has(must_box, v), [&]() { return acc; }, [&]() { return al_put(acc, v, true); })
    );
  }
}

/// For converted loop edges, preserve the same-block test even when substitution roots are not box candidates.
// local
[[nodiscard]] AlVal xa_air_h2l_single_def_blocks(auto blocks, auto b, auto nb, auto insts, auto i, auto n, auto acc) {
  if (i < n) {
    const auto ds = xa_air_inst_dsts(al_vec_ref(insts, i));
    return xa_air_h2l_single_def_blocks(
      blocks,
      b,
      nb,
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return al_put(acc, al_head(al_head(ds)), al_fx_sub(b, int64_t{1})); }, [&]() { return acc; })
    );
  } else if (b >= nb) {
    return acc;
  } else {
    const auto v = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_h2l_single_def_blocks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      v,
      int64_t{0},
      al_len(v),
      acc
    );
  }
}

/// Compute the subset of box candidates whose uses can consume their unboxed representations; `mb0` holds the box
/// producers that keep their box regardless (one value two box events could share, see `xa-air-h2l-fp-mat-bad`).
// local
[[nodiscard]] AlVal xa_air_h2l_f64_elide_set(auto blocks, auto nb, auto valtbl, auto subst, auto kmap, auto conv, auto bpm, auto info, auto mb0) {
  const auto cands = al_nth(int64_t{1}, info);
  if (al_is_null(cands)) {
    return AlMap{};
  } else {
    const auto defs = [&]() -> AlVal {
      if (al_len(conv) == int64_t{0}) {
        return al_head(info);
      } else {
        return xa_air_h2l_single_def_blocks(
          blocks,
          int64_t{0},
          nb,
          nullptr,
          int64_t{0},
          int64_t{0},
          AlMap{}
        );
      }
    }();
    const auto mb = xa_air_h2l_scan_f64_uses_blks(
      blocks,
      int64_t{0},
      nb,
      valtbl,
      subst,
      defs,
      kmap,
      conv,
      bpm,
      al_nth(int64_t{2}, info),
      mb0
    );
    return xa_air_h2l_build_elide_set(cands, mb, AlMap{});
  }
}

/// Drop candidates used by an instruction or terminator of another block.
[[nodiscard]] AlVal xa_air_h2l_localf_prune(auto blocks, auto b, auto nb, auto cands) {
  if (b >= nb) {
    return cands;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    const auto c1 = xa_air_h2l_localf_prune_insts(xa_air_blk_insts(blk), int64_t{0}, b, cands);
    return xa_air_h2l_localf_prune(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_if(al_is_null(term), [&]() { return c1; }, [&]() { return xa_air_h2l_localf_prune_ops(xa_air_term_args(term), b, c1); })
    );
  }
}

/// Prune over one block's instruction operands.
[[nodiscard]] AlVal xa_air_h2l_localf_prune_insts(auto insts, auto i, auto b, auto cands) {
  if (i >= al_len(insts)) {
    return cands;
  } else {
    return xa_air_h2l_localf_prune_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      b,
      xa_air_h2l_localf_prune_ops(xa_air_inst_args(al_vec_ref(insts, i)), b, cands)
    );
  }
}

/// Prune over an operand list (nested `blk-ref`/`sw-arm` arguments included).
[[nodiscard]] AlVal xa_air_h2l_localf_prune_ops(auto ops, auto b, auto cands) {
  if (al_is_null(ops)) {
    return cands;
  } else {
    const auto o = al_head(ops);
    if (!al_is_pair(o)) {
      return xa_air_h2l_localf_prune_ops(al_tail(ops), b, cands);
    } else if (al_eq(al_head(o), al_sym("var"))) {
      const auto db = xa_sb_get_val(al_nth(int64_t{1}, o), cands);
      return xa_air_h2l_localf_prune_ops(
        al_tail(ops),
        b,
        al_if((al_is_null(db) || (db == b)), [&]() { return cands; }, [&]() { return al_del(cands, al_nth(int64_t{1}, o)); })
      );
    } else if (al_eq(al_head(o), al_sym("blk-ref"))) {
      return xa_air_h2l_localf_prune_ops(
        xa_append_fast(al_nth(int64_t{2}, o), al_tail(ops)),
        b,
        cands
      );
    } else if (al_eq(al_head(o), al_sym("sw-arm"))) {
      return xa_air_h2l_localf_prune_ops(al_cons(al_nth(int64_t{2}, o), al_tail(ops)), b, cands);
    } else {
      return xa_air_h2l_localf_prune_ops(al_tail(ops), b, cands);
    }
  }
}

/// Union of two `name -> raw` maps (entries of `b` win).
[[nodiscard]] AlVal xa_air_h2l_merge_maps(auto ks, auto b, auto a) {
  if (al_is_null(ks)) {
    return a;
  } else {
    return xa_air_h2l_merge_maps(
      al_tail(ks),
      b,
      xa_sb_put(al_head(ks), xa_sb_get_val(al_head(ks), b), a)
    );
  }
}

/// Map block names to their AIR-H parameter lists (edge positions -> target parameters).
[[nodiscard]] AlVal xa_air_h2l_fp_bparams(auto blocks, auto b, auto nb, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    return xa_air_h2l_fp_bparams(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_sb_put(xa_air_blk_name(blk), xa_air_blk_params(blk), acc)
    );
  }
}

/// True when an operand list holds only SSA variables.
[[nodiscard]] AlVal xa_air_h2l_fp_all_vars_p(auto ops) {
  if (al_is_null(ops)) {
    return true;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("var"))) {
    return xa_air_h2l_fp_all_vars_p(al_tail(ops));
  } else {
    return nullptr;
  }
}

/// Every edge passes one variable per parameter. An edge argument is unboxed before its terminator, so a conditional
/// edge (`br`/`switch`) loads it even on the untaken path: there, every argument of an `f64` parameter must itself be a
/// known `f64` (as edge-based inference proves for a join of f64 arms); an unconditional `jump` may rely on the target
/// parameter's own fact.
// local
[[nodiscard]] AlVal xa_air_h2l_fp_edges_ok_p(auto edges, auto ps, auto blocks, auto kmap) {
  if (al_is_null(edges)) {
    return true;
  } else {
    const auto edge = al_head(edges);
    const auto args = al_tail(edge);
    const auto term = xa_air_blk_term(al_vec_ref(blocks, al_head(edge)));
    return al_and(
      (xa_list_len(args) == xa_list_len(ps)),
      [&]() -> AlVal {
        return al_and(
          xa_air_h2l_fp_all_vars_p(args),
          [&]() -> AlVal {
            return al_and(
              al_or(
                al_equal(al_str(xa_air_term_op(term)), "jump"),
                [&]() -> AlVal {
                  return xa_air_h2l_fp_args_known_p(args, ps, kmap);
                }
              ),
              [&]() -> AlVal {
                return xa_air_h2l_fp_edges_ok_p(al_tail(edges), ps, blocks, kmap);
              }
            );
          }
        );
      }
    );
  }
}

/// True when every edge argument bound to an `f64`-kind parameter is a known `f64` variable.
[[nodiscard]] AlVal xa_air_h2l_fp_args_known_p(auto args, auto ps, auto kmap) {
  if (al_is_null(args) || al_is_null(ps)) {
    return true;
  } else if (al_equal(xa_sb_get_val(al_nth(int64_t{0}, al_head(ps)), kmap), "f64") &&
    (!(al_equal(xa_sb_get_val(xa_air_v_op_arg1(al_head(args)), kmap), "f64")))) {
    return nullptr;
  } else {
    return xa_air_h2l_fp_args_known_p(al_tail(args), al_tail(ps), kmap);
  }
}

/// Add a block's `val` parameters whose kind is `f64` to the candidate set.
[[nodiscard]] AlVal xa_air_h2l_fp_cand_params(auto ps, auto kmap, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    const auto p = al_head(ps);
    return xa_air_h2l_fp_cand_params(
      al_tail(ps),
      kmap,
      [&]() -> AlVal {
        if (al_equal(al_str(al_nth(int64_t{1}, p)), "val") &&
          al_equal(xa_sb_get_val(al_nth(int64_t{0}, p), kmap), "f64")) {
          return xa_sb_put(al_nth(int64_t{0}, p), true, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Candidate parameters of non-entry, non-handler blocks (loop headers, and joins of two or more edges: a block with a
/// single incoming edge only renames its argument) that no instruction operand names and whose incoming edges all
/// pass one variable per parameter (see `xa-air-h2l-fp-edges-ok-p`).
// local
[[nodiscard]] AlVal xa_air_h2l_fp_cands(auto blocks, auto b, auto nb, auto emap, auto irefs, auto kmap, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto bname = xa_air_blk_name(blk);
    const auto ps = xa_air_blk_params(blk);
    const auto attrs = xa_air_blk_attrs(blk);
    const auto edges = xa_sb_get_val(bname, emap);
    const auto ok = al_and(
      al_is_pair(ps),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(edges),
          [&]() -> AlVal {
            return al_and(
              al_or(
                xa_air_v_has_attr_p(attrs, "loop-header"),
                [&]() -> AlVal {
                  return al_is_pair(al_tail(edges));
                }
              ),
              [&]() -> AlVal {
                return al_and(
                  (!(al_truthy(xa_air_v_has_attr_p(attrs, "handler")))),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_null(xa_sb_get_val(bname, irefs)),
                      [&]() -> AlVal {
                        return xa_air_h2l_fp_edges_ok_p(edges, ps, blocks, kmap);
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
    return xa_air_h2l_fp_cands(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      emap,
      irefs,
      kmap,
      al_if(al_truthy(ok), [&]() { return xa_air_h2l_fp_cand_params(ps, kmap, acc); }, [&]() { return acc; })
    );
  }
}

/// Mark every candidate variable occurring anywhere in an operand stack (nested `blk-ref`/`sw-arm` included) as bad.
[[nodiscard]] AlVal xa_air_h2l_fp_bad_ops(auto stk, auto cands, auto bad) {
  if (al_is_null(stk)) {
    return bad;
  } else {
    const auto o = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(o)) {
      return xa_air_h2l_fp_bad_ops(rem, cands, bad);
    } else if (al_eq(al_head(o), al_sym("var"))) {
      return xa_air_h2l_fp_bad_ops(
        rem,
        cands,
        al_if(al_truthy(xa_sb_has_p(al_nth(int64_t{1}, o), cands)), [&]() { return xa_sb_put(al_nth(int64_t{1}, o), true, bad); }, [&]() { return bad; })
      );
    } else if (al_eq(al_head(o), al_sym("blk-ref"))) {
      return xa_air_h2l_fp_bad_ops(xa_append_fast(al_nth(int64_t{2}, o), rem), cands, bad);
    } else if (al_eq(al_head(o), al_sym("sw-arm"))) {
      return xa_air_h2l_fp_bad_ops(al_cons(al_nth(int64_t{2}, o), rem), cands, bad);
    } else {
      return xa_air_h2l_fp_bad_ops(rem, cands, bad);
    }
  }
}

/// A candidate operand of a binary f64 op stays raw only when the other operand is known f64 (else the op's cold
/// runtime fallback would need the box).
[[nodiscard]] AlVal xa_air_h2l_fp_bin_opnd(auto opnd, auto other, auto other_orig, auto cands, auto kmap, auto bad) {
  if (al_eq(xa_air_v_op_tag(opnd), al_sym("var")) &&
    al_truthy(xa_sb_has_p(xa_air_v_op_arg1(opnd), cands)) &&
    (!(al_truthy(xa_air_h2l_op_is_kind_p(other, kmap, "f64")) ||
      al_truthy(xa_air_h2l_op_is_kind_p(other_orig, kmap, "f64"))))) {
    return xa_sb_put(xa_air_v_op_arg1(opnd), true, bad);
  } else {
    return bad;
  }
}

/// Scan one block's instructions: candidates are fine as inline f64 consumer operands, bad anywhere else (a refinement
/// the H->L substitution collapses is no use; a narrowing one stays an instruction reading the box).
[[nodiscard]] AlVal xa_air_h2l_fp_scan_insts(auto insts, auto i, auto n, auto subst, auto valtbl, auto cands, auto kmap, auto bad) {
  if (i >= n) {
    return bad;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto orig_args = xa_air_inst_args(ins);
    const auto args = xa_air_h2l_subst_ops(orig_args, subst);
    const auto ck = [&]() -> AlVal {
      if (al_equal(op, "h.check") &&
        al_truthy(xa_air_h2l_check_known_p(
          xa_air_v_op_arg1(al_nth(int64_t{0}, args)),
          al_nth(int64_t{1}, args),
          kmap
        ))) {
        return al_sym("skip");
      } else if (!(al_equal(op, "h.refine"))) {
        return xa_air_h2l_is_f64_consumer_op_p(
          op,
          args,
          xa_air_inst_dsts(ins),
          xa_air_inst_attrs(ins),
          valtbl
        );
      } else if (al_truthy(xa_air_h2l_refine_narrows_p(orig_args, kmap))) {
        return nullptr;
      } else {
        return al_sym("skip");
      }
    }();
    const auto nbad = [&]() -> AlVal {
      if (al_eq(ck, al_sym("skip")) ||
        al_eq(ck, al_sym("unbox")) ||
        al_eq(ck, al_sym("sqrt")) ||
        al_eq(ck, al_sym("f64-to-str"))) {
        return bad;
      } else if (al_eq(ck, al_sym("f64-set"))) {
        return xa_air_h2l_fp_bad_ops(
          al_list(al_nth(int64_t{1}, args), al_nth(int64_t{2}, args)),
          cands,
          bad
        );
      } else if (al_eq(ck, al_sym("f64-sc1")) || al_eq(ck, al_sym("f64-sc2"))) {
        return xa_air_h2l_fp_bad_ops(xa_air_h2l_f64v_sc_rest(ck, args), cands, bad);
      } else if (al_eq(ck, al_sym("bin"))) {
        return xa_air_h2l_fp_bin_opnd(
          al_nth(int64_t{2}, args),
          al_nth(int64_t{1}, args),
          al_nth(int64_t{1}, orig_args),
          cands,
          kmap,
          xa_air_h2l_fp_bin_opnd(
            al_nth(int64_t{1}, args),
            al_nth(int64_t{2}, args),
            al_nth(int64_t{2}, orig_args),
            cands,
            kmap,
            bad
          )
        );
      } else {
        return xa_air_h2l_fp_bad_ops(args, cands, bad);
      }
    }();
    return xa_air_h2l_fp_scan_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      subst,
      valtbl,
      cands,
      kmap,
      nbad
    );
  }
}

/// Record the edge uses of one `blk-ref`: a candidate passed to a candidate parameter depends on it, to anything
/// else it is bad. Returns `(bad . deps)`.
[[nodiscard]] AlVal xa_air_h2l_fp_edge_uses(auto args, auto qs, auto cands, auto bad, auto deps) {
  if (al_is_null(args)) {
    return al_cons(bad, deps);
  } else {
    const auto a = al_head(args);
    const auto q = al_if(al_is_pair(qs), [&]() { return al_head(qs); }, [&]() { return nullptr; });
    const auto v = al_if(al_eq(xa_air_v_op_tag(a), al_sym("var")), [&]() { return xa_air_v_op_arg1(a); }, [&]() { return nullptr; });
    if (al_is_null(v) || (!(al_truthy(xa_sb_has_p(v, cands))))) {
      return xa_air_h2l_fp_edge_uses(
        al_tail(args),
        al_if(al_is_pair(qs), [&]() { return al_tail(qs); }, [&]() { return nullptr; }),
        cands,
        bad,
        deps
      );
    } else if (al_is_pair(q) && al_truthy(xa_sb_has_p(al_nth(int64_t{0}, q), cands))) {
      return xa_air_h2l_fp_edge_uses(
        al_tail(args),
        al_tail(qs),
        cands,
        bad,
        xa_sb_put(v, al_cons(al_nth(int64_t{0}, q), xa_sb_get_val(v, deps)), deps)
      );
    } else {
      return xa_air_h2l_fp_edge_uses(
        al_tail(args),
        al_if(al_is_pair(qs), [&]() { return al_tail(qs); }, [&]() { return nullptr; }),
        cands,
        xa_sb_put(v, true, bad),
        deps
      );
    }
  }
}

/// Scan terminator operands: edges via `xa-air-h2l-fp-edge-uses`, a lone candidate under `ret` is fine, anything else
/// bad. Returns `(bad . deps)`.
[[nodiscard]] AlVal xa_air_h2l_fp_scan_term(auto ops, auto cands, auto bpm, auto bad, auto deps) {
  if (al_is_null(ops)) {
    return al_cons(bad, deps);
  } else {
    const auto o = al_head(ops);
    if (al_is_pair(o) && al_eq(al_head(o), al_sym("blk-ref"))) {
      const auto r = xa_air_h2l_fp_edge_uses(
        al_nth(int64_t{2}, o),
        xa_sb_get_val(al_nth(int64_t{1}, o), bpm),
        cands,
        bad,
        deps
      );
      return xa_air_h2l_fp_scan_term(al_tail(ops), cands, bpm, al_head(r), al_tail(r));
    } else if (al_is_pair(o) && al_eq(al_head(o), al_sym("sw-arm"))) {
      return xa_air_h2l_fp_scan_term(
        al_cons(al_nth(int64_t{2}, o), al_tail(ops)),
        cands,
        bpm,
        bad,
        deps
      );
    } else {
      return xa_air_h2l_fp_scan_term(
        al_tail(ops),
        cands,
        bpm,
        xa_air_h2l_fp_bad_ops(al_list(o), cands, bad),
        deps
      );
    }
  }
}

/// True for a terminator that leaves the function (`ret`, `tailcall`, `trap`).
[[nodiscard]] AlVal xa_air_h2l_fp_exit_op_p(auto top) {
  return (al_equal(top, "ret") || al_equal(top, "tailcall") || al_equal(top, "trap"));
}

/// Names of the blocks a terminator's operands branch to (`blk-ref`, also inside `sw-arm`).
[[nodiscard]] AlVal xa_air_h2l_fp_term_succs(auto ops, auto acc) {
  if (al_is_null(ops)) {
    return acc;
  } else if (al_is_pair(al_head(ops)) && al_eq(al_head(al_head(ops)), al_sym("blk-ref"))) {
    return xa_air_h2l_fp_term_succs(al_tail(ops), al_cons(al_nth(int64_t{1}, al_head(ops)), acc));
  } else if (al_is_pair(al_head(ops)) && al_eq(al_head(al_head(ops)), al_sym("sw-arm"))) {
    return xa_air_h2l_fp_term_succs(al_cons(al_nth(int64_t{2}, al_head(ops)), al_tail(ops)), acc);
  } else {
    return xa_air_h2l_fp_term_succs(al_tail(ops), acc);
  }
}

/// Successor names of a block (its terminator's branch targets).
[[nodiscard]] AlVal xa_air_h2l_fp_blk_succs(auto blk) {
  const auto term = xa_air_blk_term(blk);
  if (al_is_null(term)) {
    return nullptr;
  } else {
    return xa_air_h2l_fp_term_succs(xa_air_term_args(term), nullptr);
  }
}

/// One backward pass adding to the final region `er` each block that leaves the function or (unless `exits-only`)
/// only branches into `er`. Returns `(er . changed)`.
[[nodiscard]] AlVal xa_air_h2l_fp_er_pass(auto blocks, auto b, auto exits_only, auto er, auto changed) {
  if (b < int64_t{0}) {
    return al_cons(er, changed);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto bname = xa_air_blk_name(blk);
    const auto term = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
    const auto in_p = al_and(
      (!al_is_null(term)),
      [&]() -> AlVal {
        return al_and(
          (!(al_truthy(xa_sb_has_p(bname, er)))),
          [&]() -> AlVal {
            return al_or(
              xa_air_h2l_fp_exit_op_p(top),
              [&]() -> AlVal {
                return al_and(
                  (!al_truthy(exits_only)),
                  [&]() -> AlVal {
                    return al_and(
                      (al_equal(top, "jump") || al_equal(top, "br") || al_equal(top, "switch")),
                      [&]() -> AlVal {
                        return xa_air_h2l_fp_all_in_p(xa_air_h2l_fp_blk_succs(blk), er);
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
    return xa_air_h2l_fp_er_pass(
      blocks,
      al_fx_sub(b, int64_t{1}),
      exits_only,
      al_if(al_truthy(in_p), [&]() { return xa_sb_put(bname, true, er); }, [&]() { return er; }),
      al_or(changed, [&]() -> AlVal { return in_p; })
    );
  }
}

/// Final region: the blocks from which every path leaves the function without re-entering a cycle (least fixpoint of
/// `xa-air-h2l-fp-er-pass`), so each runs at most once per call. With instruction-level edges (`irefs`: `h.case` arms)
/// the terminators miss successors, so only the exit blocks themselves qualify.
[[nodiscard]] AlVal xa_air_h2l_fp_er(auto blocks, auto nb, auto irefs, auto er) {
  const auto r = xa_air_h2l_fp_er_pass(
    blocks,
    al_fx_sub(nb, int64_t{1}),
    (al_len(irefs) > int64_t{0}),
    er,
    nullptr
  );
  if (al_truthy(al_tail(r)) && (al_len(irefs) == int64_t{0})) {
    return xa_air_h2l_fp_er(blocks, nb, irefs, al_head(r));
  } else {
    return al_head(r);
  }
}

/// The final-region blocks reachable from the names of `stk`, as a set.
[[nodiscard]] AlVal xa_air_h2l_fp_er_reach(auto stk, auto blocks, auto bidx, auto er, auto seen) {
  if (al_is_null(stk)) {
    return seen;
  } else if (al_truthy(xa_sb_has_p(al_head(stk), seen)) ||
    (!(al_truthy(xa_sb_has_p(al_head(stk), er)))) ||
    al_is_null(al_get(bidx, al_head(stk)))) {
    return xa_air_h2l_fp_er_reach(al_tail(stk), blocks, bidx, er, seen);
  } else {
    return xa_air_h2l_fp_er_reach(
      xa_rev_prepend(
        xa_air_h2l_fp_blk_succs(al_vec_ref(blocks, al_get(bidx, al_head(stk)))),
        al_tail(stk)
      ),
      blocks,
      bidx,
      er,
      xa_sb_put(al_head(stk), true, seen)
    );
  }
}

/// Box events of block `b`: the candidates its top re-boxes (`mat`) and the candidate its single-value `ret` returns
/// (`r1`). Each event boxes its value afresh when the value's memo is `nil` (its box was elided).
[[nodiscard]] AlVal xa_air_h2l_fp_evs(auto b, auto mat, auto r1) {
  const auto ms = xa_sb_get_val(b, mat);
  const auto rv = xa_sb_get_val(b, r1);
  if (al_is_null(rv) || al_truthy(xa_air_h2l_fp_name_in_p(rv, ms))) {
    return ms;
  } else {
    return al_cons(rv, ms);
  }
}

/// Box events of every block of `bs`, prepended to `acc`.
[[nodiscard]] AlVal xa_air_h2l_fp_evs_of(auto bs, auto mat, auto r1, auto acc) {
  if (al_is_null(bs)) {
    return acc;
  } else {
    return xa_air_h2l_fp_evs_of(
      al_tail(bs),
      mat,
      r1,
      xa_append_fast(xa_air_h2l_fp_evs(al_head(bs), mat, r1), acc)
    );
  }
}

/// Keep one box per value on every path: resolve each two box events of one path (two of one block, or one of block
/// `u` and one of a final-region block `u` reaches; `us` are the event blocks) that may box one elided value. `anc`
/// maps each event candidate to its final-region ancestry and `al` holds the loop-region may-alias facts. Returns
/// `acc`, `(bad . mbox)`.
[[nodiscard]] AlVal xa_air_h2l_fp_mat_bad(auto us, auto mat, auto r1, auto anc, auto al, auto cands, auto ercs, auto blocks, auto bidx, auto er, auto acc) {
  if (al_is_null(us)) {
    return acc;
  } else {
    const auto evs = xa_air_h2l_fp_evs(al_head(us), mat, r1);
    const auto rs = al_map_keys(xa_air_h2l_fp_er_reach(
      xa_air_h2l_fp_blk_succs(al_vec_ref(blocks, al_get(bidx, al_head(us)))),
      blocks,
      bidx,
      er,
      AlMap{}
    ));
    return xa_air_h2l_fp_mat_bad(
      al_tail(us),
      mat,
      r1,
      anc,
      al,
      cands,
      ercs,
      blocks,
      bidx,
      er,
      xa_air_h2l_fp_pair_bad(
        evs,
        evs,
        xa_air_h2l_fp_evs_of(rs, mat, r1, nullptr),
        anc,
        al,
        cands,
        ercs,
        acc
      )
    );
  }
}

/// Resolve each event of `ps` against every other event of its block (`evs`) and every event of a later block
/// (`later`, where the same candidate counts too).
[[nodiscard]] AlVal xa_air_h2l_fp_pair_bad(auto ps, auto evs, auto later, auto anc, auto al, auto cands, auto ercs, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    return xa_air_h2l_fp_pair_bad(
      al_tail(ps),
      evs,
      later,
      anc,
      al,
      cands,
      ercs,
      xa_air_h2l_fp_clash_all(
        al_head(ps),
        xa_air_h2l_fp_drop_name(al_head(ps), evs, later),
        anc,
        al,
        cands,
        ercs,
        acc
      )
    );
  }
}

/// Resolve the events of `p` and of each name of `qs`.
[[nodiscard]] AlVal xa_air_h2l_fp_clash_all(auto p, auto qs, auto anc, auto al, auto cands, auto ercs, auto acc) {
  if (al_is_null(qs)) {
    return acc;
  } else {
    return xa_air_h2l_fp_clash_all(
      p,
      al_tail(qs),
      anc,
      al,
      cands,
      ercs,
      xa_air_h2l_fp_clash(p, al_head(qs), anc, al, cands, ercs, acc)
    );
  }
}

/// Resolve two box events of `p` and `q`: when `q` is `p` the candidate stays boxed (`bad`, as before), else the
/// shared final-region ancestry and the origins of each loop-region alias between an ancestor of each keep their box
/// (`xa-air-h2l-fp-resolve`).
[[nodiscard]] AlVal xa_air_h2l_fp_clash(auto p, auto q, auto anc, auto al, auto cands, auto ercs, auto acc) {
  const auto pm = xa_sb_get_val(p, anc);
  const auto ap = al_if(al_is_null(pm), [&]() { return al_list(p); }, [&]() { return al_map_keys(pm); });
  const auto aq = al_if(al_is_null(xa_sb_get_val(q, anc)), [&]() { return xa_sb_put(q, true, AlMap{}); }, [&]() { return xa_sb_get_val(q, anc); });
  if (al_equal(p, q)) {
    return al_cons(xa_sb_put(p, true, al_head(acc)), al_tail(acc));
  } else {
    return xa_air_h2l_fp_al_clash(
      ap,
      al_map_keys(aq),
      al,
      cands,
      ercs,
      xa_air_h2l_fp_resolve(xa_air_h2l_fp_inter(ap, aq, nullptr), cands, ercs, acc)
    );
  }
}

/// Resolve the origins of each loop-region alias between a name of `us` and a name of `vs`.
[[nodiscard]] AlVal xa_air_h2l_fp_al_clash(auto us, auto vs, auto al, auto cands, auto ercs, auto acc) {
  if (al_is_null(us)) {
    return acc;
  } else {
    return xa_air_h2l_fp_al_clash(
      al_tail(us),
      vs,
      al,
      cands,
      ercs,
      xa_air_h2l_fp_al_clash1(al_head(us), vs, al, cands, ercs, acc)
    );
  }
}

/// Resolve the origins of each loop-region alias between `u` and a name of `vs`.
[[nodiscard]] AlVal xa_air_h2l_fp_al_clash1(auto u, auto vs, auto al, auto cands, auto ercs, auto acc) {
  if (al_is_null(vs)) {
    return acc;
  } else {
    const auto os = xa_air_h2l_fp_al_get(al, u, al_head(vs));
    return xa_air_h2l_fp_al_clash1(
      u,
      al_tail(vs),
      al,
      cands,
      ercs,
      al_if(al_is_null(os), [&]() { return acc; }, [&]() { return xa_air_h2l_fp_resolve(al_map_keys(os), cands, ercs, acc); })
    );
  }
}

/// Give a box to each possible origin of a shared elided value among `xs`: a box producer keeps its box (`mbox`) and
/// a candidate defined outside the final region stays boxed (`bad`); a final-region candidate needs nothing, since
/// its own origins are among `xs` and it then carries their box as its memo. `acc` is `(bad . mbox)`.
[[nodiscard]] AlVal xa_air_h2l_fp_resolve(auto xs, auto cands, auto ercs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (!(al_truthy(xa_sb_has_p(al_head(xs), cands)))) {
    return xa_air_h2l_fp_resolve(
      al_tail(xs),
      cands,
      ercs,
      al_cons(al_head(acc), xa_sb_put(al_head(xs), true, al_tail(acc)))
    );
  } else if (al_truthy(xa_sb_has_p(al_head(xs), ercs))) {
    return xa_air_h2l_fp_resolve(al_tail(xs), cands, ercs, acc);
  } else {
    return xa_air_h2l_fp_resolve(
      al_tail(xs),
      cands,
      ercs,
      al_cons(xa_sb_put(al_head(xs), true, al_head(acc)), al_tail(acc))
    );
  }
}

/// The names of `xs` that set `m` holds, prepended to `acc`.
[[nodiscard]] AlVal xa_air_h2l_fp_inter(auto xs, auto m, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (al_truthy(xa_sb_has_p(al_head(xs), m))) {
    return xa_air_h2l_fp_inter(al_tail(xs), m, al_cons(al_head(xs), acc));
  } else {
    return xa_air_h2l_fp_inter(al_tail(xs), m, acc);
  }
}

/// The names of `xs` other than `p`, prepended to `acc`.
[[nodiscard]] AlVal xa_air_h2l_fp_drop_name(auto p, auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (al_equal(p, al_head(xs))) {
    return xa_air_h2l_fp_drop_name(p, al_tail(xs), acc);
  } else {
    return xa_air_h2l_fp_drop_name(p, al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Map each name of `ps` to its ancestor set along the reverse nil-flow edges `rdeps` (itself included).
[[nodiscard]] AlVal xa_air_h2l_fp_anc_map(auto ps, auto rdeps, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else if (al_truthy(xa_sb_has_p(al_head(ps), acc))) {
    return xa_air_h2l_fp_anc_map(al_tail(ps), rdeps, acc);
  } else {
    return xa_air_h2l_fp_anc_map(
      al_tail(ps),
      rdeps,
      xa_sb_put(al_head(ps), xa_air_h2l_fp_anc(al_list(al_head(ps)), rdeps, AlMap{}), acc)
    );
  }
}

/// The names reachable from the names of `stk` along `rdeps`, as a set.
[[nodiscard]] AlVal xa_air_h2l_fp_anc(auto stk, auto rdeps, auto seen) {
  if (al_is_null(stk)) {
    return seen;
  } else if (al_truthy(xa_sb_has_p(al_head(stk), seen))) {
    return xa_air_h2l_fp_anc(al_tail(stk), rdeps, seen);
  } else {
    return xa_air_h2l_fp_anc(
      xa_rev_prepend(xa_sb_get_val(al_head(stk), rdeps), al_tail(stk)),
      rdeps,
      xa_sb_put(al_head(stk), true, seen)
    );
  }
}

/// Edge records `(src dst args)` of the function: source and target block names and the argument operands after
/// `subst`.
[[nodiscard]] AlVal xa_air_h2l_fp_edges(auto blocks, auto b, auto nb, auto subst, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    return xa_air_h2l_fp_edges(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      subst,
      [&]() -> AlVal {
        if (al_is_null(term)) {
          return acc;
        } else {
          return xa_air_h2l_fp_edges_ops(
            xa_air_h2l_subst_ops(xa_air_term_args(term), subst),
            xa_air_blk_name(blk),
            acc
          );
        }
      }()
    );
  }
}

/// Add the edges of a terminator's `blk-ref`/`sw-arm` operands leaving block `sn`.
[[nodiscard]] AlVal xa_air_h2l_fp_edges_ops(auto ops, auto sn, auto acc) {
  if (al_is_null(ops)) {
    return acc;
  } else if (al_is_pair(al_head(ops)) && al_eq(al_head(al_head(ops)), al_sym("blk-ref"))) {
    return xa_air_h2l_fp_edges_ops(
      al_tail(ops),
      sn,
      al_cons(al_list(sn, al_nth(int64_t{1}, al_head(ops)), al_nth(int64_t{2}, al_head(ops))), acc)
    );
  } else if (al_is_pair(al_head(ops)) && al_eq(al_head(al_head(ops)), al_sym("sw-arm"))) {
    return xa_air_h2l_fp_edges_ops(
      al_cons(al_nth(int64_t{2}, al_head(ops)), al_tail(ops)),
      sn,
      acc
    );
  } else {
    return xa_air_h2l_fp_edges_ops(al_tail(ops), sn, acc);
  }
}

/// `(param . arg)` pairs of one edge for the target parameters `ps` that are candidates with a variable argument,
/// prepended to `acc`.
[[nodiscard]] AlVal xa_air_h2l_fp_edge_pairs(auto ps, auto args, auto cands, auto acc) {
  if (al_is_null(ps) || al_is_null(args)) {
    return acc;
  } else {
    return xa_air_h2l_fp_edge_pairs(
      al_tail(ps),
      al_tail(args),
      cands,
      [&]() -> AlVal {
        if (al_truthy(xa_sb_has_p(al_nth(int64_t{0}, al_head(ps)), cands)) &&
          al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
          return al_cons(al_cons(al_nth(int64_t{0}, al_head(ps)), xa_air_v_op_arg1(al_head(args))), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Reverse nil-flow edges into final-region blocks, `q -> (v ...)`: a value `v` that may carry a `nil` memo (`ncap`:
/// a candidate or an elidable box producer) passed to candidate parameter `q`, unless the source block re-boxes `v`
/// first (it then passes that box as the memo). These blocks run at most once per call, so the edges are exact.
[[nodiscard]] AlVal xa_air_h2l_fp_rdeps(auto es, auto bpm, auto er, auto cands, auto ncap, auto mat, auto acc) {
  if (al_is_null(es)) {
    return acc;
  } else {
    const auto e = al_head(es);
    return xa_air_h2l_fp_rdeps(
      al_tail(es),
      bpm,
      er,
      cands,
      ncap,
      mat,
      [&]() -> AlVal {
        if (al_truthy(xa_sb_has_p(al_nth(int64_t{1}, e), er))) {
          return xa_air_h2l_fp_rdeps_pairs(
            xa_air_h2l_fp_edge_pairs(
              xa_sb_get_val(al_nth(int64_t{1}, e), bpm),
              al_nth(int64_t{2}, e),
              cands,
              nullptr
            ),
            ncap,
            xa_sb_get_val(al_nth(int64_t{0}, e), mat),
            acc
          );
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Add the nil-flow `(param . arg)` pairs of one edge (`rb`: the candidates its source block re-boxes).
[[nodiscard]] AlVal xa_air_h2l_fp_rdeps_pairs(auto prs, auto ncap, auto rb, auto acc) {
  if (al_is_null(prs)) {
    return acc;
  } else if (al_truthy(xa_sb_has_p(al_tail(al_head(prs)), ncap)) &&
    (!(al_truthy(xa_air_h2l_fp_name_in_p(al_tail(al_head(prs)), rb))))) {
    return xa_air_h2l_fp_rdeps_pairs(
      al_tail(prs),
      ncap,
      rb,
      xa_sb_put(
        al_head(al_head(prs)),
        al_cons(al_tail(al_head(prs)), xa_sb_get_val(al_head(al_head(prs)), acc)),
        acc
      )
    );
  } else {
    return xa_air_h2l_fp_rdeps_pairs(al_tail(prs), ncap, rb, acc);
  }
}

/// Origin set recorded for the may-alias fact of `x` and `y` in `al`, or nil.
[[nodiscard]] AlVal xa_air_h2l_fp_al_get(auto al, auto x, auto y) {
  return xa_sb_get_val(y, xa_sb_get_val(x, al));
}

/// Add origin set `os` to the symmetric may-alias fact of `x` and `y`; returns `(al . changed)`.
[[nodiscard]] AlVal xa_air_h2l_fp_al_add(auto al, auto x, auto y, auto os) {
  const auto old = xa_air_h2l_fp_al_get(al, x, y);
  const auto nw = xa_air_h2l_fp_set_add(
    al_map_keys(os),
    al_if(al_is_null(old), [&]() { return AlMap{}; }, [&]() { return old; })
  );
  if ((!al_is_null(old)) && (al_len(nw) == al_len(old))) {
    return al_cons(al, nullptr);
  } else {
    const auto al1 = xa_sb_put(x, xa_sb_put(y, nw, xa_sb_get_val(x, al)), al);
    return al_cons(xa_sb_put(y, xa_sb_put(x, nw, xa_sb_get_val(y, al1)), al1), true);
  }
}

/// One pass of the loop-region may-alias analysis over the edges `es` into non-final blocks. Values that may carry a
/// `nil` memo alias (hold one elided box at once) as follows: two candidate parameters of the target when their edge
/// arguments are one value or alias, and a parameter and a value live at the target (defined in a strict dominator,
/// `dmap`) when its argument is or aliases that value. A fresh box producer of the loop body aliases nothing older,
/// so a parameter shifted into another one (the previous best kept as runner-up) is not an alias. Each fact records
/// the origins of the shared box. Returns `(al . changed)`.
[[nodiscard]] AlVal xa_air_h2l_fp_al_pass(auto es, auto bpm, auto er, auto cands, auto ncap, auto dmap, auto blkidx, auto idom, auto al, auto changed) {
  if (al_is_null(es)) {
    return al_cons(al, changed);
  } else {
    const auto tn = al_nth(int64_t{1}, al_head(es));
    const auto prs = [&]() -> AlVal {
      if (al_truthy(xa_sb_has_p(tn, er))) {
        return nullptr;
      } else {
        return xa_air_h2l_fp_edge_pairs(
          xa_sb_get_val(tn, bpm),
          al_nth(int64_t{2}, al_head(es)),
          cands,
          nullptr
        );
      }
    }();
    const auto r = xa_air_h2l_fp_al_edge(prs, prs, ncap, dmap, al_get(blkidx, tn), idom, al, nullptr);
    return xa_air_h2l_fp_al_pass(
      al_tail(es),
      bpm,
      er,
      cands,
      ncap,
      dmap,
      blkidx,
      idom,
      al_head(r),
      al_or(changed, [&]() -> AlVal { return al_tail(r); })
    );
  }
}

/// Apply both alias rules to each `(param . arg)` pair of `ps` (`prs`: all pairs of the edge into block index `ti`).
[[nodiscard]] AlVal xa_air_h2l_fp_al_edge(auto ps, auto prs, auto ncap, auto dmap, auto ti, auto idom, auto al, auto changed) {
  if (al_is_null(ps)) {
    return al_cons(al, changed);
  } else {
    const auto y = al_head(al_head(ps));
    const auto a = al_tail(al_head(ps));
    const auto r1 = xa_air_h2l_fp_al_r1(y, a, prs, ncap, al, changed);
    const auto am = xa_sb_get_val(a, al_head(r1));
    const auto zs = [&]() -> AlVal {
      if (!(al_truthy(xa_sb_has_p(a, ncap)))) {
        return nullptr;
      } else if (al_is_null(am)) {
        return al_list(a);
      } else {
        return al_cons(a, al_map_keys(am));
      }
    }();
    const auto r2 = xa_air_h2l_fp_al_r2(y, a, zs, prs, dmap, ti, idom, al_head(r1), al_tail(r1));
    return xa_air_h2l_fp_al_edge(al_tail(ps), prs, ncap, dmap, ti, idom, al_head(r2), al_tail(r2));
  }
}

/// Rule 1: parameter `y` (argument `a`) aliases each other parameter of the edge whose argument is `a` or aliases it.
[[nodiscard]] AlVal xa_air_h2l_fp_al_r1(auto y, auto a, auto qs, auto ncap, auto al, auto changed) {
  if (al_is_null(qs)) {
    return al_cons(al, changed);
  } else {
    const auto a2 = al_tail(al_head(qs));
    const auto os = [&]() -> AlVal {
      if (al_equal(y, al_head(al_head(qs)))) {
        return nullptr;
      } else if (al_equal(a, a2)) {
        if (al_truthy(xa_sb_has_p(a, ncap))) {
          return xa_sb_put(a, true, AlMap{});
        } else {
          return nullptr;
        }
      } else {
        return xa_air_h2l_fp_al_get(al, a, a2);
      }
    }();
    const auto r = al_if(al_is_null(os), [&]() { return al_cons(al, nullptr); }, [&]() { return xa_air_h2l_fp_al_add(al, y, al_head(al_head(qs)), os); });
    return xa_air_h2l_fp_al_r1(
      y,
      a,
      al_tail(qs),
      ncap,
      al_head(r),
      al_or(changed, [&]() -> AlVal { return al_tail(r); })
    );
  }
}

/// Rule 2: parameter `y` (argument `a`) aliases each value of `zs` (`a` itself, then the values aliasing it) that is
/// live at the target: not one of its parameters (`prs`) and defined in a strict dominator of block index `ti`.
[[nodiscard]] AlVal xa_air_h2l_fp_al_r2(auto y, auto a, auto zs, auto prs, auto dmap, auto ti, auto idom, auto al, auto changed) {
  if (al_is_null(zs)) {
    return al_cons(al, changed);
  } else {
    const auto z = al_head(zs);
    const auto d = xa_sb_get_val(z, dmap);
    const auto os = [&]() -> AlVal {
      if (al_is_null(d) ||
        al_is_null(ti) ||
        (d == ti) ||
        (!(al_truthy(xa_air_v_dom_p(d, ti, idom)))) ||
        al_truthy(xa_air_h2l_fp_pair_name_p(z, prs))) {
        return nullptr;
      } else if (al_equal(z, a)) {
        return xa_sb_put(a, true, AlMap{});
      } else {
        return xa_air_h2l_fp_al_get(al, a, z);
      }
    }();
    const auto r = al_if(al_is_null(os), [&]() { return al_cons(al, nullptr); }, [&]() { return xa_air_h2l_fp_al_add(al, y, z, os); });
    return xa_air_h2l_fp_al_r2(
      y,
      a,
      al_tail(zs),
      prs,
      dmap,
      ti,
      idom,
      al_head(r),
      al_or(changed, [&]() -> AlVal { return al_tail(r); })
    );
  }
}

/// True when `z` is the parameter of some `(param . arg)` pair of `prs`.
[[nodiscard]] AlVal xa_air_h2l_fp_pair_name_p(auto z, auto prs) {
  if (al_is_null(prs)) {
    return nullptr;
  } else if (al_equal(z, al_head(al_head(prs)))) {
    return true;
  } else {
    return xa_air_h2l_fp_pair_name_p(z, al_tail(prs));
  }
}

/// The loop-region may-alias facts: `xa-air-h2l-fp-al-pass` iterated to its fixpoint (facts and origins only grow).
[[nodiscard]] AlVal xa_air_h2l_fp_al_fix(auto es, auto bpm, auto er, auto cands, auto ncap, auto dmap, auto blkidx, auto idom, auto al) {
  const auto r = xa_air_h2l_fp_al_pass(es, bpm, er, cands, ncap, dmap, blkidx, idom, al, nullptr);
  if (al_truthy(al_tail(r))) {
    return xa_air_h2l_fp_al_fix(es, bpm, er, cands, ncap, dmap, blkidx, idom, al_head(r));
  } else {
    return al_head(r);
  }
}

/// Block index of each candidate parameter, added to `dmap` (which holds the box producers' blocks), and the set of
/// candidates whose block is in the final region. Returns `(dmap . ercs)`.
[[nodiscard]] AlVal xa_air_h2l_fp_cand_blks(auto blocks, auto b, auto nb, auto cands, auto er, auto dmap, auto ercs) {
  if (b >= nb) {
    return al_cons(dmap, ercs);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto r = xa_air_h2l_fp_cand_blk_ps(
      xa_air_blk_params(blk),
      b,
      xa_sb_has_p(xa_air_blk_name(blk), er),
      cands,
      dmap,
      ercs
    );
    return xa_air_h2l_fp_cand_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      cands,
      er,
      al_head(r),
      al_tail(r)
    );
  }
}

/// Record the candidates among one block's parameters `ps` (block index `b`, final region when `in-er`).
[[nodiscard]] AlVal xa_air_h2l_fp_cand_blk_ps(auto ps, auto b, auto in_er, auto cands, auto dmap, auto ercs) {
  if (al_is_null(ps)) {
    return al_cons(dmap, ercs);
  } else if (al_truthy(xa_sb_has_p(al_nth(int64_t{0}, al_head(ps)), cands))) {
    return xa_air_h2l_fp_cand_blk_ps(
      al_tail(ps),
      b,
      in_er,
      cands,
      xa_sb_put(al_nth(int64_t{0}, al_head(ps)), b, dmap),
      al_if(al_truthy(in_er), [&]() { return xa_sb_put(al_nth(int64_t{0}, al_head(ps)), true, ercs); }, [&]() { return ercs; })
    );
  } else {
    return xa_air_h2l_fp_cand_blk_ps(al_tail(ps), b, in_er, cands, dmap, ercs);
  }
}

/// Resolve the box events of the event blocks `us` (`xa-air-h2l-fp-mat-bad`); `pdef` maps each elidable box producer to
/// its block. Returns `(bad . mbox)`: `bad` extended with the candidates that stay boxed, and the producers that keep
/// their box.
[[nodiscard]] AlVal xa_air_h2l_fp_ev_bad(auto us, auto mat, auto r1, auto blocks, auto nb, auto blkidx, auto bpm, auto er, auto subst, auto cands, auto pdef, auto bad) {
  const auto es = xa_air_h2l_fp_edges(blocks, int64_t{0}, nb, subst, nullptr);
  const auto ncap = xa_air_h2l_fp_set_add(
    al_map_keys(pdef),
    xa_air_h2l_fp_set_add(al_map_keys(cands), AlMap{})
  );
  const auto cb = xa_air_h2l_fp_cand_blks(
    blocks,
    int64_t{0},
    nb,
    cands,
    er,
    xa_air_h2l_merge_maps(al_map_keys(pdef), pdef, AlMap{}),
    AlMap{}
  );
  const auto anc = xa_air_h2l_fp_anc_map(
    xa_air_h2l_fp_evs_of(us, mat, r1, nullptr),
    xa_air_h2l_fp_rdeps(es, bpm, er, cands, ncap, mat, AlMap{}),
    AlMap{}
  );
  const auto al = xa_air_h2l_fp_al_fix(
    es,
    bpm,
    er,
    cands,
    ncap,
    al_head(cb),
    blkidx,
    al_nth(int64_t{2}, xa_air_opt_blks_pri(blocks, blkidx)),
    AlMap{}
  );
  return xa_air_h2l_fp_mat_bad(
    us,
    mat,
    r1,
    anc,
    al,
    cands,
    al_tail(cb),
    blocks,
    blkidx,
    er,
    al_cons(bad, AlMap{})
  );
}

/// True when name `p` occurs in list `xs`.
[[nodiscard]] AlVal xa_air_h2l_fp_name_in_p(auto p, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(p, al_head(xs))) {
    return true;
  } else {
    return xa_air_h2l_fp_name_in_p(p, al_tail(xs));
  }
}

/// Scan every block for candidate uses, returning `(bad deps rets mat r1)`: `rets` holds the candidates a single-value
/// `ret` returns, `r1` maps each such block to the candidate it returns, and `mat` maps each final-region (`er`) block
/// to the candidates it uses boxed. Such a block runs at most once per call, so it re-boxes the raw value there (once,
/// reusing the memo) instead of keeping the parameter boxed on every iteration.
[[nodiscard]] AlVal xa_air_h2l_fp_scan_blks(auto blocks, auto b, auto nb, auto subst, auto valtbl, auto cands, auto kmap, auto bpm, auto er, auto bad, auto deps, auto rets, auto mat, auto r1) {
  if (b >= nb) {
    return al_list(bad, deps, rets, mat, r1);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_h2l_subst_ops(xa_air_term_args(term), subst); });
    const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
    const auto exit_p = xa_sb_has_p(xa_air_blk_name(blk), er);
    const auto bad1 = xa_air_h2l_fp_scan_insts(
      insts,
      int64_t{0},
      al_len(insts),
      subst,
      valtbl,
      cands,
      kmap,
      al_if(al_truthy(exit_p), [&]() { return AlMap{}; }, [&]() { return bad; })
    );
    const auto ret1 = (al_equal(top, "ret") &&
      al_is_pair(targs) &&
      al_is_null(al_tail(targs)) &&
      al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("var")));
    const auto rv = al_if(al_truthy(ret1), [&]() { return xa_air_v_op_arg1(al_head(targs)); }, [&]() { return nullptr; });
    const auto r = [&]() -> AlVal {
      if (al_is_null(term)) {
        return al_cons(bad1, deps);
      } else if (al_truthy(ret1)) {
        return al_cons(bad1, deps);
      } else if (al_equal(top, "jump") || al_equal(top, "br") || al_equal(top, "switch")) {
        return xa_air_h2l_fp_scan_term(targs, cands, bpm, bad1, deps);
      } else {
        return al_cons(xa_air_h2l_fp_bad_ops(targs, cands, bad1), deps);
      }
    }();
    const auto bm = al_if(al_truthy(exit_p), [&]() { return al_head(r); }, [&]() { return nullptr; });
    return xa_air_h2l_fp_scan_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      subst,
      valtbl,
      cands,
      kmap,
      bpm,
      er,
      al_if(al_truthy(exit_p), [&]() { return bad; }, [&]() { return al_head(r); }),
      al_tail(r),
      al_if(al_truthy(ret1), [&]() { return xa_sb_put(rv, true, rets); }, [&]() { return rets; }),
      al_if((al_is_null(bm) || (al_len(bm) == int64_t{0})), [&]() { return mat; }, [&]() { return xa_sb_put(xa_air_blk_name(blk), al_map_keys(bm), mat); }),
      al_if((al_truthy(ret1) && al_truthy(xa_sb_has_p(rv, cands))), [&]() { return xa_sb_put(xa_air_blk_name(blk), rv, r1); }, [&]() { return r1; })
    );
  }
}

/// Add every candidate some exit block re-boxes to the set `acc` (those parameters carry a memo).
[[nodiscard]] AlVal xa_air_h2l_fp_mat_cands(auto ks, auto mat, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_air_h2l_fp_mat_cands(
      al_tail(ks),
      mat,
      xa_air_h2l_fp_set_add(xa_sb_get_val(al_head(ks), mat), acc)
    );
  }
}

/// Add the names of a list to a set.
[[nodiscard]] AlVal xa_air_h2l_fp_set_add(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_air_h2l_fp_set_add(al_tail(xs), xa_sb_put(al_head(xs), true, acc));
  }
}

/// Candidates that are neither bad nor (transitively) passed to a dropped candidate parameter.
[[nodiscard]] AlVal xa_air_h2l_fp_keep(auto names, auto bad, auto deps, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xa_air_h2l_fp_keep(
      al_tail(names),
      bad,
      deps,
      al_if(al_truthy(xa_sb_has_p(al_head(names), bad)), [&]() { return acc; }, [&]() { return xa_sb_put(al_head(names), true, acc); })
    );
  }
}

/// Drop every kept candidate with a dependency outside the kept set; returns `(set . changed)`.
[[nodiscard]] AlVal xa_air_h2l_fp_prune(auto names, auto deps, auto keep, auto changed) {
  if (al_is_null(names)) {
    return al_cons(keep, changed);
  } else {
    const auto v = al_head(names);
    const auto ds = xa_sb_get_val(v, deps);
    const auto ok = xa_air_h2l_fp_all_in_p(ds, keep);
    if (al_truthy(ok) || (!(al_truthy(xa_sb_has_p(v, keep))))) {
      return xa_air_h2l_fp_prune(al_tail(names), deps, keep, changed);
    } else {
      return xa_air_h2l_fp_prune(al_tail(names), deps, al_del(keep, v), true);
    }
  }
}

/// True when every name of a list is in set `m`.
[[nodiscard]] AlVal xa_air_h2l_fp_all_in_p(auto xs, auto m) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_truthy(xa_sb_has_p(al_head(xs), m))) {
    return xa_air_h2l_fp_all_in_p(al_tail(xs), m);
  } else {
    return nullptr;
  }
}

/// Iterate `xa-air-h2l-fp-prune` to its fixpoint (each pass removes at least one name, so it terminates).
[[nodiscard]] AlVal xa_air_h2l_fp_prune_fix(auto deps, auto keep) {
  const auto r = xa_air_h2l_fp_prune(al_map_keys(keep), deps, keep, nullptr);
  if (al_truthy(al_tail(r))) {
    return xa_air_h2l_fp_prune_fix(deps, al_head(r));
  } else {
    return al_head(r);
  }
}

/// Selected parameters that need a memo: those returned by a `ret`, and (transitively) those passed to one that does.
[[nodiscard]] AlVal xa_air_h2l_fp_memo_fix(auto names, auto deps, auto keep, auto memo) {
  const auto r = xa_air_h2l_fp_memo_pass(names, deps, keep, memo, nullptr);
  if (al_truthy(al_tail(r))) {
    return xa_air_h2l_fp_memo_fix(names, deps, keep, al_head(r));
  } else {
    return al_head(r);
  }
}

/// One propagation pass of `xa-air-h2l-fp-memo-fix`; returns `(memo . changed)`.
[[nodiscard]] AlVal xa_air_h2l_fp_memo_pass(auto names, auto deps, auto keep, auto memo, auto changed) {
  if (al_is_null(names)) {
    return al_cons(memo, changed);
  } else {
    const auto v = al_head(names);
    if (al_truthy(xa_sb_has_p(v, memo)) ||
      (!(al_truthy(xa_sb_has_p(v, keep)))) ||
      (!(al_truthy(xa_air_h2l_fp_any_in_p(xa_sb_get_val(v, deps), memo))))) {
      return xa_air_h2l_fp_memo_pass(al_tail(names), deps, keep, memo, changed);
    } else {
      return xa_air_h2l_fp_memo_pass(al_tail(names), deps, keep, xa_sb_put(v, true, memo), true);
    }
  }
}

/// True when some name of a list is in set `m`.
[[nodiscard]] AlVal xa_air_h2l_fp_any_in_p(auto xs, auto m) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy(xa_sb_has_p(al_head(xs), m))) {
    return true;
  } else {
    return xa_air_h2l_fp_any_in_p(al_tail(xs), m);
  }
}

/// Kept members of a candidate set.
[[nodiscard]] AlVal xa_air_h2l_fp_only_kept(auto names, auto keep, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xa_air_h2l_fp_only_kept(
      al_tail(names),
      keep,
      al_if(al_truthy(xa_sb_has_p(al_head(names), keep)), [&]() { return xa_sb_put(al_head(names), true, acc); }, [&]() { return acc; })
    );
  }
}

/// The f64 block parameters to unbox, the subset needing a memo (returned or re-boxed by an exit block), the
/// block-parameter index, the exit-block re-box map and the box producers that must keep their box (see
/// `xa-air-h2l-fp-mat-bad`; `pdef` maps each elidable producer to its block). Build the index only when at least one
/// candidate needs edge-use analysis, and run the box-event analysis only when some block boxes a candidate (`us`).
// local
[[nodiscard]] AlVal xa_air_h2l_fp_select(auto blocks, auto nb, auto blkidx, auto escan, auto kmap, auto subst, auto valtbl, auto pdef) {
  const auto cands = xa_air_h2l_fp_cands(
    blocks,
    int64_t{1},
    nb,
    al_head(escan),
    al_tail(escan),
    kmap,
    AlMap{}
  );
  if (al_len(cands) == int64_t{0}) {
    return al_list(cands, AlMap{}, nullptr, AlMap{}, AlMap{});
  } else {
    const auto bpm = xa_air_h2l_fp_bparams(blocks, int64_t{0}, nb, AlMap{});
    const auto er = xa_air_h2l_fp_er(blocks, nb, al_tail(escan), AlMap{});
    const auto r = xa_air_h2l_fp_scan_blks(
      blocks,
      int64_t{0},
      nb,
      subst,
      valtbl,
      cands,
      kmap,
      bpm,
      er,
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{}
    );
    const auto deps = al_nth(int64_t{1}, r);
    const auto mat = al_nth(int64_t{3}, r);
    const auto r1 = al_nth(int64_t{4}, r);
    const auto us = al_map_keys(xa_air_h2l_fp_set_add(al_map_keys(r1), xa_air_h2l_fp_set_add(al_map_keys(mat), AlMap{})));
    const auto bm = [&]() -> AlVal {
      if (al_list_empty(us)) {
        return al_cons(al_nth(int64_t{0}, r), AlMap{});
      } else {
        return xa_air_h2l_fp_ev_bad(
          us,
          mat,
          r1,
          blocks,
          nb,
          blkidx,
          bpm,
          er,
          subst,
          cands,
          pdef,
          al_nth(int64_t{0}, r)
        );
      }
    }();
    const auto keep = xa_air_h2l_fp_prune_fix(
      deps,
      xa_air_h2l_fp_keep(al_map_keys(cands), al_head(bm), deps, AlMap{})
    );
    const auto names = al_map_keys(keep);
    const auto need = xa_air_h2l_fp_mat_cands(al_map_keys(mat), mat, al_nth(int64_t{2}, r));
    return al_list(
      keep,
      xa_air_h2l_fp_memo_fix(
        names,
        deps,
        keep,
        xa_air_h2l_fp_only_kept(al_map_keys(need), keep, AlMap{})
      ),
      bpm,
      mat,
      al_tail(bm)
    );
  }
}

/// Assign fresh raw `f64` names (and memo `val` names where `memo` asks) to each selected parameter: returns
/// `((conv . seed) . st)` with `conv`: name -> (raw . memo-or-nil) and `seed`: name -> raw (the `f64-unbox-map` every
/// block starts with).
[[nodiscard]] AlVal xa_air_h2l_fp_names(auto names, auto memo, auto conv, auto seed, auto st) {
  if (al_is_null(names)) {
    return al_cons(al_cons(conv, seed), st);
  } else {
    const auto rr = xa_air_h2l_fresh_val(st);
    const auto mr = al_if(al_truthy(xa_sb_has_p(al_head(names), memo)), [&]() { return xa_air_h2l_fresh_val(al_tail(rr)); }, [&]() { return al_cons(nullptr, al_tail(rr)); });
    return xa_air_h2l_fp_names(
      al_tail(names),
      memo,
      xa_sb_put(al_head(names), al_cons(al_head(rr), al_head(mr)), conv),
      xa_sb_put(al_head(names), al_head(rr), seed),
      al_tail(mr)
    );
  }
}

/// Rewrite a block's parameters: each selected one becomes its raw `f64` parameter, and the memo `val` parameters are
/// appended in order.
[[nodiscard]] AlVal xa_air_h2l_fp_block_params(auto ps, auto conv, auto pacc, auto macc) {
  if (al_is_null(ps)) {
    return xa_append_fast(al_reverse(pacc), al_reverse(macc));
  } else {
    const auto p = al_head(ps);
    const auto c = xa_sb_get_val(al_nth(int64_t{0}, p), conv);
    if (al_is_null(c)) {
      return xa_air_h2l_fp_block_params(al_tail(ps), conv, al_cons(p, pacc), macc);
    } else {
      return xa_air_h2l_fp_block_params(
        al_tail(ps),
        conv,
        al_cons(al_list(al_head(c), "f64", nullptr), pacc),
        al_if(al_is_null(al_tail(c)), [&]() { return macc; }, [&]() { return al_cons(al_list(al_tail(c), "val", nullptr), macc); })
      );
    }
  }
}

/// Raw f64 operand and (when `want-memo`) memo operand for edge argument `a` into a selected parameter: a selected
/// parameter forwards its own pair; a value with a live unboxed register passes it (memo `nil` when its box was elided,
/// else the box); any other (known f64) value is loaded. Returns `((raw . memo) . st)`.
[[nodiscard]] AlVal xa_air_h2l_fp_edge_arg(auto a, auto conv, auto want_memo, auto st) {
  const auto v = xa_air_v_op_arg1(a);
  const auto c = xa_sb_get_val(v, conv);
  const auto uv = xa_sb_get_val(v, xa_air_h2l_st_f64map(st));
  if (!al_is_null(c)) {
    return al_cons(al_cons(al_list(al_sym("var"), al_head(c)), al_if(al_truthy(want_memo), [&]() { return al_list(al_sym("var"), al_tail(c)); }, [&]() { return nullptr; })), st);
  } else if ((!al_is_null(uv)) && al_truthy(xa_sb_has_p(v, xa_air_h2l_st_elidebox(st)))) {
    if (al_truthy(want_memo)) {
      const auto nr = xa_air_h2l_emit_fresh("val", "h.const", al_list(al_list(al_sym("imm-nil"))), st);
      return al_cons(al_cons(al_list(al_sym("var"), uv), al_list(al_sym("var"), al_head(nr))), al_tail(nr));
    } else {
      return al_cons(al_cons(al_list(al_sym("var"), uv), nullptr), st);
    }
  } else if (!al_is_null(uv)) {
    return al_cons(al_cons(al_list(al_sym("var"), uv), a), st);
  } else {
    const auto lr = xa_air_h2l_emit_fresh(
      "f64",
      "l.load",
      al_list(al_list(al_sym("imm-type"), "f64"), a, al_list(al_sym("imm-i"), int64_t{3})),
      st
    );
    return al_cons(al_cons(al_list(al_sym("var"), al_head(lr)), a), al_tail(lr));
  }
}

/// Rewrite the arguments of one edge into a block with selected parameters (memo arguments appended in order).
/// Returns `(args . st)`.
[[nodiscard]] AlVal xa_air_h2l_fp_edge_args(auto args, auto qs, auto conv, auto racc, auto macc, auto st) {
  if (al_is_null(args)) {
    return al_cons(xa_append_fast(al_reverse(racc), al_reverse(macc)), st);
  } else {
    const auto a = al_head(args);
    const auto q = al_if(al_is_pair(qs), [&]() { return al_head(qs); }, [&]() { return nullptr; });
    if (al_is_pair(q) && al_truthy(xa_sb_has_p(al_nth(int64_t{0}, q), conv))) {
      const auto wm = (!(al_is_null(al_tail(xa_sb_get_val(al_nth(int64_t{0}, q), conv)))));
      const auto r = xa_air_h2l_fp_edge_arg(a, conv, wm, st);
      return xa_air_h2l_fp_edge_args(
        al_tail(args),
        al_tail(qs),
        conv,
        al_cons(al_head(al_head(r)), racc),
        al_if(al_truthy(wm), [&]() { return al_cons(al_tail(al_head(r)), macc); }, [&]() { return macc; }),
        al_tail(r)
      );
    } else {
      return xa_air_h2l_fp_edge_args(
        al_tail(args),
        al_if(al_is_pair(qs), [&]() { return al_tail(qs); }, [&]() { return nullptr; }),
        conv,
        al_cons(a, racc),
        macc,
        st
      );
    }
  }
}

/// Rewrite the `blk-ref`/`sw-arm` operands of a terminator for targets with selected parameters. Returns `(ops . st)`.
[[nodiscard]] AlVal xa_air_h2l_fp_term_ops(auto ops, auto conv, auto bpm, auto acc, auto st) {
  if (al_is_null(ops)) {
    return al_cons(al_reverse(acc), st);
  } else {
    const auto o = al_head(ops);
    if (al_is_pair(o) && al_eq(al_head(o), al_sym("blk-ref"))) {
      const auto r = xa_air_h2l_fp_edge_args(
        al_nth(int64_t{2}, o),
        xa_sb_get_val(al_nth(int64_t{1}, o), bpm),
        conv,
        nullptr,
        nullptr,
        st
      );
      return xa_air_h2l_fp_term_ops(
        al_tail(ops),
        conv,
        bpm,
        al_cons(al_list(al_sym("blk-ref"), al_nth(int64_t{1}, o), al_head(r)), acc),
        al_tail(r)
      );
    } else if (al_is_pair(o) &&
      al_eq(al_head(o), al_sym("sw-arm")) &&
      al_is_pair(al_nth(int64_t{2}, o)) &&
      al_eq(al_head(al_nth(int64_t{2}, o)), al_sym("blk-ref"))) {
      const auto b = al_nth(int64_t{2}, o);
      const auto r = xa_air_h2l_fp_edge_args(
        al_nth(int64_t{2}, b),
        xa_sb_get_val(al_nth(int64_t{1}, b), bpm),
        conv,
        nullptr,
        nullptr,
        st
      );
      return xa_air_h2l_fp_term_ops(
        al_tail(ops),
        conv,
        bpm,
        al_cons(al_list(
          al_sym("sw-arm"),
          al_nth(int64_t{1}, o),
          al_list(al_sym("blk-ref"), al_nth(int64_t{1}, b), al_head(r))
        ), acc),
        al_tail(r)
      );
    } else {
      return xa_air_h2l_fp_term_ops(al_tail(ops), conv, bpm, al_cons(o, acc), st);
    }
  }
}

/// Close the current block with a (substituted) terminator, unboxing edges into selected parameters; a `ret` of a
/// selected parameter returns its memo box when present and boxes the raw value otherwise.
[[nodiscard]] AlVal xa_air_h2l_fp_close(auto term, auto conv, auto bpm, auto st) {
  const auto top = al_str(xa_air_term_op(term));
  const auto targs = xa_air_term_args(term);
  const auto src = xa_air_term_src(term);
  const auto tattrs = xa_air_term_attrs(term);
  const auto c = [&]() -> AlVal {
    if (al_equal(top, "ret") &&
      al_is_pair(targs) &&
      al_is_null(al_tail(targs)) &&
      al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("var"))) {
      return xa_sb_get_val(xa_air_v_op_arg1(al_head(targs)), conv);
    } else {
      return nullptr;
    }
  }();
  if (!al_is_null(c)) {
    const auto wr = xa_air_h2l_emit_fresh(
      "i64",
      "l.val.bits",
      al_list(al_list(al_sym("var"), al_tail(c))),
      st
    );
    const auto cr = xa_air_h2l_emit_fresh(
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{7})),
      al_tail(wr)
    );
    const auto brb = xa_air_h2l_fresh_blk(al_tail(cr));
    const auto brr = xa_air_h2l_fresh_blk(al_tail(brb));
    const auto st1 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(cr), al_head(brb), nullptr, al_head(brr), nullptr, src),
      al_tail(brr)
    );
    const auto st2 = xa_air_h2l_close_blk(
      xa_air_mk_term("ret", al_list(al_list(al_sym("var"), al_tail(c))), src, tattrs),
      xa_air_h2l_open_blk(al_head(brr), nullptr, nullptr, st1)
    );
    const auto bxr = xa_air_h2l_box_f64_to(
      al_head(c),
      nullptr,
      nullptr,
      nullptr,
      xa_air_h2l_open_blk(al_head(brb), nullptr, nullptr, st2)
    );
    return xa_air_h2l_close_blk(
      xa_air_mk_term("ret", al_list(al_list(al_sym("var"), al_head(bxr))), src, tattrs),
      al_tail(bxr)
    );
  } else if (al_equal(top, "jump") || al_equal(top, "br") || al_equal(top, "switch")) {
    const auto r = xa_air_h2l_fp_term_ops(targs, conv, bpm, nullptr, st);
    return xa_air_h2l_close_blk(
      xa_air_mk_term(xa_air_term_op(term), al_head(r), src, tattrs),
      al_tail(r)
    );
  } else {
    return xa_air_h2l_close_blk(term, st);
  }
}

/// Re-box, at the top of an exit block, each unboxed parameter of `ps` it uses boxed (see `xa-air-h2l-fp-mat-one`).
[[nodiscard]] AlVal xa_air_h2l_fp_mat_blk(auto ps, auto conv, auto st) {
  if (al_is_null(ps)) {
    return st;
  } else if (al_truthy(xa_sb_has_p(al_head(ps), conv))) {
    return xa_air_h2l_fp_mat_blk(
      al_tail(ps),
      conv,
      xa_air_h2l_fp_mat_one(al_head(ps), xa_sb_get_val(al_head(ps), conv), st)
    );
  } else {
    return xa_air_h2l_fp_mat_blk(al_tail(ps), conv, st);
  }
}

/// Re-box unboxed parameter `p` (`c` = `(raw . memo-or-nil)`) once: its non-nil memo (the original box, keeping its
/// identity) or else a fresh box. The block's boxed uses of `p` read the box through the substitution map, and f64
/// consumers keep the raw register through `f64-unbox-map`.
[[nodiscard]] AlVal xa_air_h2l_fp_mat_one(auto p, auto c, auto st) {
  const auto src = xa_air_h2l_st_src(st);
  const auto r = [&]() -> AlVal {
    if (al_is_null(al_tail(c))) {
      return xa_air_h2l_box_f64_to(al_head(c), nullptr, nullptr, nullptr, st);
    } else {
      const auto wr = xa_air_h2l_emit_fresh(
        "i64",
        "l.val.bits",
        al_list(al_list(al_sym("var"), al_tail(c))),
        st
      );
      const auto cr = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{7})),
        al_tail(wr)
      );
      const auto brb = xa_air_h2l_fresh_blk(al_tail(cr));
      const auto brj = xa_air_h2l_fresh_blk(al_tail(brb));
      const auto jv = xa_air_h2l_fresh_val(al_tail(brj));
      const auto st1 = xa_air_h2l_close_blk(
        xa_air_h2l_br_term(
          al_head(cr),
          al_head(brb),
          nullptr,
          al_head(brj),
          al_list(al_tail(c)),
          src
        ),
        al_tail(jv)
      );
      const auto bxr = xa_air_h2l_box_f64_to(
        al_head(c),
        nullptr,
        nullptr,
        nullptr,
        xa_air_h2l_open_blk(al_head(brb), nullptr, nullptr, st1)
      );
      const auto st2 = xa_air_h2l_close_blk(
        xa_air_h2l_jump_term(al_head(brj), al_list(al_head(bxr)), src),
        al_tail(bxr)
      );
      return al_cons(al_head(jv), xa_air_h2l_open_blk(
        al_head(brj),
        al_list(al_list(al_head(jv), "val", nullptr)),
        nullptr,
        st2
      ));
    }
  }();
  const auto st3 = al_tail(r);
  const auto st4 = xa_air_h2l_st_set_kinds(
    st3,
    xa_sb_put(al_head(r), "f64", xa_air_h2l_st_kmap(st3)),
    xa_air_h2l_st_dkmap(st3)
  );
  return xa_air_h2l_st_set_f64map(
    xa_air_h2l_st_set_subst(st4, xa_sb_put(p, al_head(r), xa_air_h2l_st_subst(st4))),
    xa_sb_put(al_head(r), al_head(c), xa_air_h2l_st_f64map(st4))
  );
}

/// Lower all AIR-H instructions in a block's instruction vector sequentially into AIR-L.
[[nodiscard]] AlVal xa_air_h2l_insts_loop(auto insts, auto i, auto n, auto valtbl, auto blocks, auto st) {
  if (i >= n) {
    return st;
  } else {
    const auto ins0 = al_vec_ref(insts, i);
    const auto op0 = al_if(al_is_vec(ins0), [&]() { return al_at_c<2>(ins0); }, [&]() { return xa_air_inst_op(ins0); });
    const auto ins = al_if((al_equal(op0, "call.rt") || al_eq(op0, al_sym("call.rt"))), [&]() { return xa_air_h2l_maybe_fxuse_inst(ins0, insts, i, n, valtbl, blocks, st); }, [&]() { return ins0; });
    return xa_air_h2l_insts_loop(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      xa_air_h2l_inst(ins, valtbl, blocks, st)
    );
  }
}

/// Lower every basic block of a function from AIR-H to AIR-L, resetting `f64-unbox-map` per block (to the raw
/// registers of unboxed f64 parameters, `fp` = `(conv seed bpm mat)` or nil) and substituting terminator operands. An
/// exit block first re-boxes the unboxed parameters it uses boxed (`mat`, see `xa-air-h2l-fp-mat-one`).
[[nodiscard]] AlVal xa_air_h2l_blks_loop(auto blocks, auto b, auto nb, auto valtbl, auto fp, auto up, auto seed, auto st) {
  if (b >= nb) {
    return st;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto bname = xa_air_blk_name(blk);
    const auto insts = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    const auto bs = xa_word_u64_blk_setup(
      bname,
      xa_air_blk_params(blk),
      xa_air_blk_attrs(blk),
      b,
      fp,
      up,
      seed,
      valtbl,
      st
    );
    const auto st1 = al_nth(int64_t{0}, bs);
    const auto bvt = al_nth(int64_t{1}, bs);
    const auto vs1 = xa_air_h2l_st_vs(st1);
    const auto fz = al_if(al_is_null(vs1), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(b, al_at_c<7>(vs1)); });
    if (!al_is_null(fz)) {
      return xa_air_h2l_blks_loop(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        valtbl,
        fp,
        up,
        seed,
        xa_air_h2l_st_set_subst(
          xa_air_h2l_emit_is_br(
            fz,
            xa_air_h2l_vs_leave(
              b,
              xa_air_h2l_insts_loop(
                insts,
                int64_t{0},
                al_fx_sub(al_len(insts), int64_t{1}),
                bvt,
                blocks,
                st1
              )
            )
          ),
          xa_air_h2l_st_subst(st)
        )
      );
    } else {
      return xa_air_h2l_blks_loop_term(
        blocks,
        b,
        nb,
        valtbl,
        bvt,
        fp,
        up,
        seed,
        insts,
        term,
        st1,
        st
      );
    }
  }
}

/// Value table for one exit block's instructions: each re-boxed parameter's box (its substitute) borrows the
/// parameter's own entry (a boxed `val` with its `f64` facts), so type and fact queries on the box still answer.
[[nodiscard]] AlVal xa_air_h2l_fp_mat_vt(auto ps, auto subst, auto valtbl) {
  if (al_is_null(ps)) {
    return valtbl;
  } else if (al_truthy(xa_sb_has_p(al_head(ps), subst))) {
    return xa_air_h2l_fp_mat_vt(
      al_tail(ps),
      subst,
      al_put(valtbl, xa_sb_get_val(al_head(ps), subst), al_get(valtbl, al_head(ps)))
    );
  } else {
    return xa_air_h2l_fp_mat_vt(al_tail(ps), subst, valtbl);
  }
}

/// Lower block `b`'s instructions and its own terminator (the unfused path of `xa-air-h2l-blks-loop`), then continue;
/// `bvt` is the value table for this block's instructions (`valtbl` plus any re-boxed parameter).
[[nodiscard]] AlVal xa_air_h2l_blks_loop_term(auto blocks, auto b, auto nb, auto valtbl, auto bvt, auto fp, auto up, auto seed, auto insts, auto term, auto st1, auto st) {
  const auto st2 = xa_air_h2l_vs_leave(
    b,
    xa_air_h2l_insts_loop(insts, int64_t{0}, al_len(insts), bvt, blocks, st1)
  );
  const auto sub2 = xa_air_h2l_st_subst(st2);
  const auto nterm = [&]() -> AlVal {
    if (al_is_null(term)) {
      return nullptr;
    } else if (al_len(sub2) == int64_t{0}) {
      return term;
    } else {
      const auto targs = xa_air_term_args(term);
      const auto ntargs = xa_air_h2l_subst_ops(targs, sub2);
      if (al_eq(ntargs, targs)) {
        return term;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(term),
          ntargs,
          xa_air_term_src(term),
          xa_air_term_attrs(term)
        );
      }
    }
  }();
  return xa_air_h2l_blks_loop(
    blocks,
    al_fx_add(b, int64_t{1}),
    nb,
    valtbl,
    fp,
    up,
    seed,
    xa_air_h2l_st_set_subst(
      xa_word_u64_close_both(nterm, fp, up, valtbl, blocks, st2),
      xa_air_h2l_st_subst(st)
    )
  );
}

/// Append all deferred per-function shared cold trap blocks at the end of the lowered function.
[[nodiscard]] AlVal xa_air_h2l_emit_shared_trap_blks(auto ents, auto st) {
  if (al_is_null(ents)) {
    return st;
  } else {
    const auto e = al_head(ents);
    return xa_air_h2l_emit_shared_trap_blks(
      al_tail(ents),
      xa_air_h2l_emit_trap_blk(al_head(al_tail(e)), al_head(e), al_tail(al_tail(e)), st)
    );
  }
}

/// Root SSA name of a `var` operand through the refine/check substitution map, else nil.
[[nodiscard]] AlVal xa_air_h2l_vs_root(auto op, auto subst) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
    return xa_air_h2l_resolve_var(xa_air_v_op_arg1(op), subst, int64_t{0});
  } else {
    return nullptr;
  }
}

/// Constant non-negative index `k` of an element-read index operand (a raw `i64` immediate or a constant fixnum).
[[nodiscard]] AlVal xa_air_h2l_vs_const_idx(auto io, auto valtbl, auto blocks) {
  const auto is_i64 = al_equal(xa_air_v_op_type(io, valtbl), "i64");
  return xa_air_h2l_const_nonneg_idx(
    io,
    is_i64,
    al_if(al_truthy(is_i64), [&]() { return nullptr; }, [&]() { return xa_air_h2l_const_fixnum(io, valtbl, blocks); }),
    int64_t{268435454}
  );
}

/// True for the runtime length routines of a vector family whose result is the element count the header stores at
/// +3: exactly the quantity `vec-len`/`len` return and every element bounds check compares against.
[[nodiscard]] AlVal xa_air_h2l_vs_tlen_rt_p(auto cn) {
  return (al_equal(cn, "rt_b_vec_len") ||
    al_equal(cn, "rt_b_f64_vec_len") ||
    al_equal(cn, "rt_b_i64_vec_len") ||
    al_equal(cn, "rt_b_f32_vec_len") ||
    al_equal(cn, "rt_b_i32_vec_len") ||
    al_equal(cn, "rt_b_u8_vec_len"));
}

/// Kind a length routine verifies before returning the count, as the short tag the length keys carry: "gen" for
/// polymorphic `len` (which accepts strings, lists and maps and verifies no vector kind at all) and one tag per
/// vector family. Nil for anything that is not a length routine. Keys are partitioned by this tag so a length a
/// dominating read produced under one kind never stands in for a read that must still verify a different one.
[[nodiscard]] AlVal xa_air_h2l_vs_len_kt(auto cn) {
  if (al_equal(cn, "rt_b_len")) {
    return "gen";
  } else if (al_equal(cn, "rt_b_vec_len")) {
    return "vec";
  } else if (al_equal(cn, "rt_b_f64_vec_len")) {
    return "f64v";
  } else if (al_equal(cn, "rt_b_i64_vec_len")) {
    return "i64v";
  } else if (al_equal(cn, "rt_b_f32_vec_len")) {
    return "f32v";
  } else if (al_equal(cn, "rt_b_i32_vec_len")) {
    return "i32v";
  } else if (al_equal(cn, "rt_b_u8_vec_len")) {
    return "u8v";
  } else if (al_equal(cn, "rt_b_string_length")) {
    return "str";
  } else {
    return nullptr;
  }
}

/// Verified kind of a length-read descriptor tag, else nil for the element-read and `h.vec.new` tags. `h.vec.len`
/// ("L") verifies the plain vector kind exactly as `rt_b_vec_len` ("Nvec") does, so both carry "vec".
[[nodiscard]] AlVal xa_air_h2l_vs_tag_kt(auto tag) {
  if (al_equal(tag, "L")) {
    return "vec";
  } else if (al_equal(tag, "Ngen")) {
    return "gen";
  } else if (al_equal(tag, "Nvec")) {
    return "vec";
  } else if (al_equal(tag, "Nf64v")) {
    return "f64v";
  } else if (al_equal(tag, "Ni64v")) {
    return "i64v";
  } else if (al_equal(tag, "Nf32v")) {
    return "f32v";
  } else if (al_equal(tag, "Ni32v")) {
    return "i32v";
  } else if (al_equal(tag, "Nu8v")) {
    return "u8v";
  } else if (al_equal(tag, "Nstr")) {
    return "str";
  } else {
    return nullptr;
  }
}

/// Kind tags of the typed length families, in key order: the facts a polymorphic `len` may soundly reuse, since
/// each one was established by a routine that proved its container kind before returning the element/byte count.
[[nodiscard]] AlVal xa_air_h2l_vs_kind_tags() {
  return al_list("vec", "f64v", "i64v", "f32v", "i32v", "u8v", "str");
}

/// True for the runtime element-read routines of a typed vector: a completed read proves the stored count
/// exceeds the index (unlike `rt_b_at` on a list, which yields nil past the end).
[[nodiscard]] AlVal xa_air_h2l_vs_tref_rt_p(auto cn) {
  return (al_equal(cn, "rt_b_f64_vec_ref") ||
    al_equal(cn, "rt_b_i64_vec_ref") ||
    al_equal(cn, "rt_b_f32_vec_ref") ||
    al_equal(cn, "rt_b_i32_vec_ref") ||
    al_equal(cn, "rt_b_u8_vec_ref"));
}

/// Constant negative index `k` (`-1` = last element) of an element-read index operand, else nil. Only `vec-ref`
/// and the typed `*-vec-ref` routines resolve a negative index against the length, so only they use this.
[[nodiscard]] AlVal xa_air_h2l_vs_neg_idx(auto io, auto valtbl, auto blocks) {
  const auto is_i64 = al_equal(xa_air_v_op_type(io, valtbl), "i64");
  const auto k = [&]() -> AlVal {
    if (al_truthy(is_i64) && al_eq(xa_air_v_op_tag(io), al_sym("imm-i"))) {
      return xa_air_v_op_arg1(io);
    } else if (al_truthy(is_i64)) {
      return nullptr;
    } else {
      const auto c = xa_air_h2l_const_fixnum(io, valtbl, blocks);
      if (al_is_pair(c)) {
        return al_tail(c);
      } else {
        return nullptr;
      }
    }
  }();
  if (al_is_int(k) && al_is_null(al_is_f64(k)) && (k < int64_t{0}) && (k > int64_t{-268435454})) {
    return k;
  } else {
    return nullptr;
  }
}

/// Vector-read descriptor `(tag root k)` of a single-destination AIR-H instruction: "L" `h.vec.len`, "N<kind>" a
/// length routine tagged with the kind it verifies ("Ngen" polymorphic `rt_b_len`, "Nvec", "Nf64v", "Ni64v",
/// "Nf32v", "Ni32v", "Nu8v"), "R" constant-index `h.vec.ref`, "A" constant-index `rt_b_at`, "T" constant-index
/// typed `rt_b_*_vec_ref`, "G" negative constant-index `vec-ref` / typed `*-vec-ref`, "V" `h.vec.new`
/// (root = its result, k = its length).
[[nodiscard]] AlVal xa_air_h2l_vs_desc(auto op, auto ins, auto subst, auto valtbl, auto blocks) {
  if (!(al_equal(op, "call.rt") ||
    al_equal(op, "h.str.len") ||
    al_string_eq_at(op, int64_t{0}, "h.vec."))) {
    return nullptr;
  } else {
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    if ((!al_is_pair(dsts)) ||
      al_is_pair(al_tail(dsts)) ||
      (!(al_equal(xa_air_v_dst_type(al_head(dsts)), "val")))) {
      return nullptr;
    } else if (al_equal(op, "h.vec.len")) {
      const auto r = al_if(al_is_pair(args), [&]() { return xa_air_h2l_vs_root(al_head(args), subst); }, [&]() { return nullptr; });
      if (al_is_null(r)) {
        return nullptr;
      } else {
        return al_list("L", r, nullptr);
      }
    } else if (al_equal(op, "h.str.len")) {
      const auto r = al_if(al_is_pair(args), [&]() { return xa_air_h2l_vs_root(al_head(args), subst); }, [&]() { return nullptr; });
      if (al_is_null(r)) {
        return nullptr;
      } else {
        return al_list("Nstr", r, nullptr);
      }
    } else if (al_equal(op, "h.vec.ref")) {
      if (al_is_pair(args) && al_is_pair(al_tail(args))) {
        const auto r = xa_air_h2l_vs_root(al_head(args), subst);
        const auto k = xa_air_h2l_vs_const_idx(al_nth(int64_t{1}, args), valtbl, blocks);
        if (al_is_null(r)) {
          return nullptr;
        } else if (!al_is_null(k)) {
          return al_list("R", r, k);
        } else {
          const auto nk = xa_air_h2l_vs_neg_idx(al_nth(int64_t{1}, args), valtbl, blocks);
          if (al_is_null(nk)) {
            return nullptr;
          } else {
            return al_list("G", r, nk);
          }
        }
      } else {
        return nullptr;
      }
    } else if (al_equal(op, "h.vec.new")) {
      return al_list("V", al_head(al_head(dsts)), xa_list_len(args));
    } else if (al_equal(op, "call.rt") &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
      const auto cn = al_str(xa_air_v_op_arg1(al_head(args)));
      if ((!al_is_null(xa_air_h2l_vs_len_kt(cn))) && (xa_list_len(args) == int64_t{2})) {
        const auto r = xa_air_h2l_vs_root(al_nth(int64_t{1}, args), subst);
        if (al_is_null(r)) {
          return nullptr;
        } else {
          return al_list(al_cat("N", xa_air_h2l_vs_len_kt(cn)), r, nullptr);
        }
      } else if (al_equal(cn, "rt_b_at") && (xa_list_len(args) == int64_t{3})) {
        const auto r = xa_air_h2l_vs_root(al_nth(int64_t{1}, args), subst);
        const auto k = xa_air_h2l_vs_const_idx(al_nth(int64_t{2}, args), valtbl, blocks);
        if (al_is_null(r) || al_is_null(k)) {
          return nullptr;
        } else {
          return al_list("A", r, k);
        }
      } else if (al_truthy(xa_air_h2l_vs_tref_rt_p(cn)) && (xa_list_len(args) == int64_t{3})) {
        const auto r = xa_air_h2l_vs_root(al_nth(int64_t{1}, args), subst);
        const auto k = xa_air_h2l_vs_const_idx(al_nth(int64_t{2}, args), valtbl, blocks);
        if (al_is_null(r)) {
          return nullptr;
        } else if (!al_is_null(k)) {
          return al_list("T", r, k);
        } else {
          const auto nk = xa_air_h2l_vs_neg_idx(al_nth(int64_t{2}, args), valtbl, blocks);
          if (al_is_null(nk)) {
            return nullptr;
          } else {
            return al_list("G", r, nk);
          }
        }
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// In-place FBIP updates disable vector read reuse, but not length facts or header-subtag checks.
[[nodiscard]] AlVal xa_air_h2l_vs_fbip_p(auto op, auto args) {
  return al_or(
    ((al_len(op) >= int64_t{6}) &&
      al_string_eq_at(op, al_fx_sub(al_len(op), int64_t{6}), ".reuse")),
    [&]() -> AlVal {
      return (al_equal(op, "call.rt") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
        al_string_eq_at(al_str(xa_air_v_op_arg1(al_head(args))), int64_t{0}, "rt_fbip_"));
    }
  );
}

/// Read-key string of descriptor tag `tag` on `root` (with constant index `k` for element reads).
[[nodiscard]] AlVal xa_air_h2l_vs_key(auto tag, auto root, auto k) {
  if (al_is_null(k)) {
    return xa_cat3(tag, "|", root);
  } else {
    return xa_cat5(tag, "|", root, "|", al_str(k));
  }
}

/// Defining AIR-H instruction of SSA value `vn` (via the value table), or nil for parameters and unknown values.
[[nodiscard]] AlVal xa_air_h2l_vs_def_inst(auto vn, auto valtbl, auto blocks) {
  const auto ve = xa_air_v_val_entry(vn, valtbl);
  if (!al_is_pair(ve)) {
    return nullptr;
  } else {
    const auto t3 = al_tail(al_tail(al_tail(ve)));
    const auto vb = al_head(t3);
    const auto vi = al_head(al_tail(t3));
    if ((!al_is_int(vb)) ||
      (!al_is_int(vi)) ||
      (vb < int64_t{0}) ||
      (vi < int64_t{0}) ||
      (vb >= al_len(blocks))) {
      return nullptr;
    } else {
      const auto insts = xa_air_blk_insts(al_vec_ref(blocks, vb));
      if (vi >= al_len(insts)) {
        return nullptr;
      } else {
        return al_vec_ref(insts, vi);
      }
    }
  }
}

/// Relation of a comparison opcode on fixnums as 'ge/'gt/'le/'lt/'eq, else nil.
[[nodiscard]] AlVal xa_air_h2l_vs_rel(auto op) {
  if (al_equal(op, "h.fx.ge") || al_equal(op, "h.ge")) {
    return al_sym("ge");
  } else if (al_equal(op, "h.fx.gt") || al_equal(op, "h.gt")) {
    return al_sym("gt");
  } else if (al_equal(op, "h.fx.le") || al_equal(op, "h.le")) {
    return al_sym("le");
  } else if (al_equal(op, "h.fx.lt") || al_equal(op, "h.lt")) {
    return al_sym("lt");
  } else if (al_equal(op, "h.fx.eq") || al_equal(op, "h.num.eq") || al_equal(op, "h.eq")) {
    return al_sym("eq");
  } else {
    return nullptr;
  }
}

/// Relation with its operands swapped.
[[nodiscard]] AlVal xa_air_h2l_vs_flip(auto rel) {
  if (al_eq(rel, al_sym("ge"))) {
    return al_sym("le");
  } else if (al_eq(rel, al_sym("gt"))) {
    return al_sym("lt");
  } else if (al_eq(rel, al_sym("le"))) {
    return al_sym("ge");
  } else if (al_eq(rel, al_sym("lt"))) {
    return al_sym("gt");
  } else {
    return rel;
  }
}

/// Raise the proven minimum length of `root` in `ml` to `n` (bounds below 1 prove nothing).
[[nodiscard]] AlVal xa_air_h2l_vs_raise(auto root, auto n, auto ml) {
  const auto old = xa_sb_get_val(root, ml);
  if ((n < int64_t{1}) || ((!al_is_null(old)) && (old >= n))) {
    return ml;
  } else {
    return xa_sb_put(root, n, ml);
  }
}

/// Key of the exact-length fact of `root` under verified kind `kt` in the length-fact map (`E|<kt>|<root>`): the
/// length read of `root` on this edge is exactly `N`, not merely at least `N`, and the routine that proved it
/// verified kind `kt`. Partitioning by kind keeps a fact a polymorphic `len` (or one vector family) established
/// from folding a read that must still verify a different kind. `P|` and `A|` (`at` reads) share the same map.
[[nodiscard]] AlVal xa_air_h2l_vs_exact_key(auto root, auto kt) {
  return xa_cat4("E|", kt, "|", root);
}

/// Record `length(root) == n` as verified under kind `kt` (a `len == N` branch edge, or the exact size of an
/// `h.vec.new`). A later contradictory fact of the same kind simply replaces this one: it dominates, and two
/// different exact lengths of one value make the code holding both unreachable.
[[nodiscard]] AlVal xa_air_h2l_vs_set_exact(auto root, auto kt, auto n, auto ml) {
  if (al_is_null(root) || al_is_null(kt) || (n < int64_t{0})) {
    return ml;
  } else {
    return xa_sb_put(xa_air_h2l_vs_exact_key(root, kt), n, ml);
  }
}

/// Exact length proven for `root` under verified kind `kt`, else nil.
[[nodiscard]] AlVal xa_air_h2l_vs_exact_get(auto root, auto kt, auto ml) {
  if (al_is_null(root) || al_is_null(kt)) {
    return nullptr;
  } else {
    return xa_sb_get_val(xa_air_h2l_vs_exact_key(root, kt), ml);
  }
}

/// Exact length proven for `root` under any kind in `kts`, else nil. Only a read whose own verification is implied
/// by the fact's kind may use this: a fact of any vector family proves both the kind and the element count a
/// polymorphic `len` would return, and every negative constant index resolves against that same count once the
/// read's own kind check has passed.
[[nodiscard]] AlVal xa_air_h2l_vs_exact_any(auto root, auto kts, auto ml) {
  if (al_is_null(root) || al_is_null(kts)) {
    return nullptr;
  } else {
    const auto v = xa_air_h2l_vs_exact_get(root, al_head(kts), ml);
    if (al_is_null(v)) {
      return xa_air_h2l_vs_exact_any(root, al_tail(kts), ml);
    } else {
      return v;
    }
  }
}

/// Exact length of `root` proven under any kind: the polymorphic fact first, then each vector family's. Only a read
/// whose own verification the fact's kind implies may use it: every family's fact proves both the kind and the
/// element count `len` returns, and a negative constant index resolves against that count once the read's own kind
/// check has passed.
[[nodiscard]] AlVal xa_air_h2l_vs_exact_any_kind(auto root, auto ml) {
  const auto g = xa_air_h2l_vs_exact_get(root, "gen", ml);
  if (al_is_null(g)) {
    return xa_air_h2l_vs_exact_any(root, xa_air_h2l_vs_kind_tags(), ml);
  } else {
    return g;
  }
}

/// Minimum length implied by `len REL k` having truth value `truth` (nil when it bounds nothing from below).
[[nodiscard]] AlVal xa_air_h2l_vs_bound(auto rel, auto truth, auto k) {
  if (al_truthy(truth) && (al_eq(rel, al_sym("ge")) || al_eq(rel, al_sym("eq")))) {
    return k;
  } else if (al_truthy(truth) && al_eq(rel, al_sym("gt"))) {
    return al_fx_add(k, int64_t{1});
  } else if ((!al_truthy(truth)) && al_eq(rel, al_sym("lt"))) {
    return k;
  } else if ((!al_truthy(truth)) && al_eq(rel, al_sym("le"))) {
    return al_fx_add(k, int64_t{1});
  } else {
    return nullptr;
  }
}

/// Add the length facts of branch condition `c-op` taking value `truth`: a comparison of a length read (`lenof` maps
/// length-read results to `(root . kind)`, the value read and the kind that read verified) with a fixnum constant
/// raises the minimum length, and a true `len == N` edge also pins the exact length under that kind (which folds
/// later length reads verifying the same kind, and proves constant indices in bounds).
[[nodiscard]] AlVal xa_air_h2l_vs_cond_fact(auto c_op, auto truth, auto valtbl, auto blocks, auto lenof, auto ml) {
  const auto ins = al_if(al_eq(xa_air_v_op_tag(c_op), al_sym("var")), [&]() { return xa_air_h2l_vs_def_inst(xa_air_v_op_arg1(c_op), valtbl, blocks); }, [&]() { return nullptr; });
  if (al_is_null(ins)) {
    return ml;
  } else {
    const auto rel = xa_air_h2l_vs_rel(al_str(xa_air_inst_op(ins)));
    const auto args = xa_air_inst_args(ins);
    if (al_is_null(rel) || (!(xa_list_len(args) == int64_t{2}))) {
      return ml;
    } else {
      const auto a = al_nth(int64_t{0}, args);
      const auto b = al_nth(int64_t{1}, args);
      const auto ra = al_if(al_eq(xa_air_v_op_tag(a), al_sym("var")), [&]() { return xa_sb_get_val(xa_air_v_op_arg1(a), lenof); }, [&]() { return nullptr; });
      const auto rb = al_if(al_eq(xa_air_v_op_tag(b), al_sym("var")), [&]() { return xa_sb_get_val(xa_air_v_op_arg1(b), lenof); }, [&]() { return nullptr; });
      const auto kb = al_if(al_is_null(ra), [&]() { return nullptr; }, [&]() { return xa_air_h2l_const_fixnum(b, valtbl, blocks); });
      const auto ka = al_if(((!al_is_null(ra)) || al_is_null(rb)), [&]() { return nullptr; }, [&]() { return xa_air_h2l_const_fixnum(a, valtbl, blocks); });
      const auto rp = al_if(al_is_null(kb), [&]() { return rb; }, [&]() { return ra; });
      const auto root = al_if(al_is_null(rp), [&]() { return nullptr; }, [&]() { return al_head(rp); });
      const auto kt = al_if(al_is_null(rp), [&]() { return nullptr; }, [&]() { return al_tail(rp); });
      const auto rel2 = al_if(al_is_null(kb), [&]() { return xa_air_h2l_vs_flip(rel); }, [&]() { return rel; });
      const auto kc = al_if(al_is_null(kb), [&]() { return ka; }, [&]() { return kb; });
      const auto k = al_if(al_is_null(kc), [&]() { return nullptr; }, [&]() { return al_tail(kc); });
      const auto n = al_if(al_is_null(k), [&]() { return nullptr; }, [&]() { return xa_air_h2l_vs_bound(rel2, truth, k); });
      const auto ml1 = al_if((al_is_null(n) || al_is_null(root)), [&]() { return ml; }, [&]() { return xa_air_h2l_vs_raise(root, n, ml); });
      if (al_truthy(truth) && al_eq(rel2, al_sym("eq")) && (!al_is_null(k)) && (k >= int64_t{0})) {
        return xa_air_h2l_vs_set_exact(root, kt, k, ml1);
      } else {
        return ml1;
      }
    }
  }
}

/// Length facts on entry to block `b` from its single predecessor `p`'s `br` terminator: the constant length bounds of
/// `xa-air-h2l-vs-cond-fact`, then the relational facts of `xa-air-h2l-bce-cond-fact`.
[[nodiscard]] AlVal xa_air_h2l_vs_edge_fact(auto p, auto b, auto blocks, auto subst, auto valtbl, auto lenof, auto ml) {
  const auto term = xa_air_blk_term(al_vec_ref(blocks, p));
  const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  if (al_is_null(term) ||
    (!(al_equal(al_str(xa_air_term_op(term)), "br"))) ||
    (!(xa_list_len(targs) == int64_t{3})) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, targs)), al_sym("blk-ref")))) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, targs)), al_sym("blk-ref"))))) {
    return ml;
  } else {
    const auto bname = xa_air_blk_name(al_vec_ref(blocks, b));
    const auto tn = al_nth(int64_t{1}, al_nth(int64_t{1}, targs));
    const auto fname = al_nth(int64_t{1}, al_nth(int64_t{2}, targs));
    const auto truth = [&]() -> AlVal {
      if (al_equal(tn, bname) && (!(al_equal(fname, bname)))) {
        return true;
      } else if (al_equal(fname, bname) && (!(al_equal(tn, bname)))) {
        return al_sym("f");
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(truth)) {
      return ml;
    } else {
      const auto tv = al_eq(truth, true);
      return xa_air_h2l_bce_cond_fact(
        al_nth(int64_t{0}, targs),
        tv,
        subst,
        valtbl,
        blocks,
        lenof,
        xa_air_h2l_vs_cond_fact(al_nth(int64_t{0}, targs), tv, valtbl, blocks, lenof, ml)
      );
    }
  }
}

/// Truth of comparison `ins` (a length read against a fixnum constant, either operand order) implied by the proven
/// minimum lengths `ml` (lengths are never negative): 't, 'f, or nil when undecided. Only plain `ml` keys count: the
/// `A|` keys that `at` reads raise do not bound list lengths (`at` past a list's end yields nil).
[[nodiscard]] AlVal xa_air_h2l_vs_cmp_truth(auto op, auto ins, auto valtbl, auto blocks, auto lenof, auto ml) {
  const auto rel = xa_air_h2l_vs_rel(op);
  const auto args = xa_air_inst_args(ins);
  const auto dsts = xa_air_inst_dsts(ins);
  if (al_is_null(rel) ||
    (!(xa_list_len(args) == int64_t{2})) ||
    (!al_is_pair(dsts)) ||
    al_is_pair(al_tail(dsts)) ||
    (!(al_equal(xa_air_v_dst_type(al_head(dsts)), "b1")))) {
    return nullptr;
  } else {
    const auto a = al_nth(int64_t{0}, args);
    const auto b = al_nth(int64_t{1}, args);
    const auto ra = al_if(al_eq(xa_air_v_op_tag(a), al_sym("var")), [&]() { return xa_sb_get_val(xa_air_v_op_arg1(a), lenof); }, [&]() { return nullptr; });
    const auto rb = al_if((al_is_null(ra) && al_eq(xa_air_v_op_tag(b), al_sym("var"))), [&]() { return xa_sb_get_val(xa_air_v_op_arg1(b), lenof); }, [&]() { return nullptr; });
    const auto kc = [&]() -> AlVal {
      if (!al_is_null(ra)) {
        return xa_air_h2l_const_fixnum(b, valtbl, blocks);
      } else if (!al_is_null(rb)) {
        return xa_air_h2l_const_fixnum(a, valtbl, blocks);
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(kc)) {
      return nullptr;
    } else {
      const auto r = al_if(al_is_null(ra), [&]() { return xa_air_h2l_vs_flip(rel); }, [&]() { return rel; });
      const auto m0 = xa_sb_get_val(
        al_head(al_if(al_is_null(ra), [&]() { return rb; }, [&]() { return ra; })),
        ml
      );
      const auto m = al_if(al_is_null(m0), [&]() { return int64_t{0}; }, [&]() { return m0; });
      const auto k = al_tail(kc);
      if (al_eq(r, al_sym("ge")) && (m >= k)) {
        return true;
      } else if (al_eq(r, al_sym("gt")) && (m > k)) {
        return true;
      } else if (al_eq(r, al_sym("lt")) && (m >= k)) {
        return al_sym("f");
      } else if (al_eq(r, al_sym("le")) && (m > k)) {
        return al_sym("f");
      } else if (al_eq(r, al_sym("eq")) && (m > k)) {
        return al_sym("f");
      } else {
        return nullptr;
      }
    }
  }
}

/// Extract the `var` operand when `c-op` is `l.eq (l.and (l.load i64 v -5) 248) 104`, proving `v` is a plain
/// tag-5 boxed vector (subtag 104); returns its resolved root name or nil.
[[nodiscard]] AlVal xa_air_h2l_vs_plain_cond_root(auto c_op, auto subst, auto valtbl, auto blocks) {
  const auto cins = al_if(al_eq(xa_air_v_op_tag(c_op), al_sym("var")), [&]() { return xa_air_h2l_vs_def_inst(xa_air_v_op_arg1(c_op), valtbl, blocks); }, [&]() { return nullptr; });
  if (al_is_null(cins) ||
    (!(al_equal(al_str(xa_air_inst_op(cins)), "l.eq"))) ||
    (!(xa_list_len(xa_air_inst_args(cins)) == int64_t{2}))) {
    return nullptr;
  } else {
    const auto ca = xa_air_inst_args(cins);
    const auto sub_op = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ca)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, ca)), int64_t{104})) {
        return al_nth(int64_t{0}, ca);
      } else if (al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ca)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ca)), int64_t{104})) {
        return al_nth(int64_t{1}, ca);
      } else {
        return nullptr;
      }
    }();
    const auto sins = al_if(((!al_is_null(sub_op)) && al_eq(xa_air_v_op_tag(sub_op), al_sym("var"))), [&]() { return xa_air_h2l_vs_def_inst(xa_air_v_op_arg1(sub_op), valtbl, blocks); }, [&]() { return nullptr; });
    if (al_is_null(sins) ||
      (!(al_equal(al_str(xa_air_inst_op(sins)), "l.and"))) ||
      (!(xa_list_len(xa_air_inst_args(sins)) == int64_t{2}))) {
      return nullptr;
    } else {
      const auto sa = xa_air_inst_args(sins);
      const auto hdr_op = [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, sa)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, sa)), int64_t{248})) {
          return al_nth(int64_t{0}, sa);
        } else if (al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, sa)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, sa)), int64_t{248})) {
          return al_nth(int64_t{1}, sa);
        } else {
          return nullptr;
        }
      }();
      const auto hins = al_if(((!al_is_null(hdr_op)) && al_eq(xa_air_v_op_tag(hdr_op), al_sym("var"))), [&]() { return xa_air_h2l_vs_def_inst(xa_air_v_op_arg1(hdr_op), valtbl, blocks); }, [&]() { return nullptr; });
      if ((!al_is_null(hins)) &&
        al_equal(al_str(xa_air_inst_op(hins)), "l.load") &&
        (xa_list_len(xa_air_inst_args(hins)) == int64_t{3}) &&
        al_truthy([&]() -> AlVal {
          const auto ha = xa_air_inst_args(hins);
          return (al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ha)), al_sym("imm-type")) &&
            al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, ha))), "i64") &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, ha)), al_sym("imm-i")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, ha)), int64_t{-5}));
        }())) {
        return xa_air_h2l_vs_root(al_nth(int64_t{1}, xa_air_inst_args(hins)), subst);
      } else {
        return nullptr;
      }
    }
  }
}

/// Plain-vector (`subtag 104`) edge facts on entry to block `b` from its single predecessor `p`'s `br` terminator.
[[nodiscard]] AlVal xa_air_h2l_vs_edge_plain(auto p, auto b, auto blocks, auto subst, auto valtbl, auto plain) {
  const auto term = xa_air_blk_term(al_vec_ref(blocks, p));
  const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  if (al_is_null(term) ||
    (!(al_equal(al_str(xa_air_term_op(term)), "br"))) ||
    (!(xa_list_len(targs) == int64_t{3})) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, targs)), al_sym("blk-ref")))) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, targs)), al_sym("blk-ref"))))) {
    return plain;
  } else {
    const auto bname = xa_air_blk_name(al_vec_ref(blocks, b));
    const auto tn = al_nth(int64_t{1}, al_nth(int64_t{1}, targs));
    const auto fname = al_nth(int64_t{1}, al_nth(int64_t{2}, targs));
    if (al_equal(tn, bname) && (!(al_equal(fname, bname)))) {
      const auto pr = xa_air_h2l_vs_plain_cond_root(al_nth(int64_t{0}, targs), subst, valtbl, blocks);
      if (al_is_null(pr)) {
        return plain;
      } else {
        return xa_sb_put(pr, true, plain);
      }
    } else {
      return plain;
    }
  }
}

/// Extract vector root for dynamic-index `h.vec.ref` / `rt_b_at` (for recording plain-vec reads).
[[nodiscard]] AlVal xa_air_h2l_vs_dyn_vec_root(auto ins, auto subst) {
  const auto op0 = xa_air_inst_op(ins);
  const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
  const auto args = xa_air_inst_args(ins);
  const auto dsts = xa_air_inst_dsts(ins);
  if ((!al_is_pair(dsts)) ||
    al_is_pair(al_tail(dsts)) ||
    (!(al_equal(xa_air_v_dst_type(al_head(dsts)), "val")))) {
    return nullptr;
  } else if (al_equal(op, "h.vec.ref") && al_is_pair(args)) {
    return xa_air_h2l_vs_root(al_head(args), subst);
  } else if (al_equal(op, "call.rt") &&
    (xa_list_len(args) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_head(args))), "rt_b_at")) {
    return xa_air_h2l_vs_root(al_nth(int64_t{1}, args), subst);
  } else {
    return nullptr;
  }
}

/// Collect resolved SSA variable names of `h.vec.new` arguments (<= 12 elements, all `'var`), or nil.
[[nodiscard]] AlVal xa_air_h2l_vs_vn_args(auto args, auto subst, auto cse, auto acc) {
  if (al_is_null(args)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else if (!(al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")))) {
    return nullptr;
  } else {
    const auto r0 = xa_air_h2l_resolve_var(xa_air_v_op_arg1(al_head(args)), subst, int64_t{0});
    const auto r1 = xa_air_h2l_resolve_var(r0, cse, int64_t{0});
    return xa_air_h2l_vs_vn_args(al_tail(args), subst, cse, al_cons(r1, acc));
  }
}

/// Recognize `(l.load (imm-type "val") v (imm-i off))` at a plain-vector element slot (`off = 11 + 8*k`, `k >= 0`),
/// returning `(root . k)` or nil.
[[nodiscard]] AlVal xa_air_h2l_vs_vload_slot(auto ins, auto subst) {
  const auto op0 = xa_air_inst_op(ins);
  const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
  const auto dsts = xa_air_inst_dsts(ins);
  const auto args = xa_air_inst_args(ins);
  if (al_equal(op, "l.load") &&
    al_is_pair(dsts) &&
    al_is_null(al_tail(dsts)) &&
    al_equal(xa_air_v_dst_type(al_head(dsts)), "val") &&
    (xa_list_len(args) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-type")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, args))), "val") &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("imm-i"))) {
    const auto off = xa_air_v_op_arg1(al_nth(int64_t{2}, args));
    if (al_is_int(off) &&
      (!al_is_f64(off)) &&
      (off >= int64_t{11}) &&
      ((al_fx_sub(off, int64_t{11}) & int64_t{7}) == int64_t{0})) {
      return al_cons(xa_air_h2l_vs_root(al_nth(int64_t{1}, args), subst), al_shr(al_fx_sub(off, int64_t{11}), int64_t{3}));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when a call, raw write, volatile read or fence invalidates heap-vector forwarding.
[[nodiscard]] AlVal xa_air_h2l_vs_call_clobbers_p(auto ins) {
  const auto op0 = xa_air_inst_op(ins);
  const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
  if (al_equal(op, "call") ||
    al_equal(op, "call.clo") ||
    al_equal(op, "call.u") ||
    al_equal(op, "h.mv.call") ||
    al_equal(op, "l.store") ||
    al_equal(op, "l.storex") ||
    al_equal(op, "l.store.rel") ||
    al_equal(op, "l.store.sc") ||
    al_equal(op, "l.store.wb") ||
    al_equal(op, "l.store.vol") ||
    al_equal(op, "l.load.vol") ||
    al_equal(op, "l.fence")) {
    return true;
  } else if (al_equal(op, "call.rt")) {
    const auto args = xa_air_inst_args(ins);
    const auto cn = al_if((al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))), [&]() { return al_str(xa_air_v_op_arg1(al_head(args))); }, [&]() { return ""; });
    return (!(al_equal(cn, "rt_b_at") ||
      al_equal(cn, "rt_b_len") ||
      al_equal(cn, "rt_b_vec_len") ||
      al_equal(cn, "rt_b_vec_ref") ||
      al_equal(cn, "rt_b_string_length") ||
      al_equal(cn, "rt_b_char_code_at")));
  } else {
    return nullptr;
  }
}

/// Look up an intra-block forwarded element variable from `vne` (`root -> elem-vec`) for slot `k`, else nil.
[[nodiscard]] AlVal xa_air_h2l_vs_vne_get(auto root, auto k, auto vne) {
  if ((al_len(vne) == int64_t{0}) || al_is_null(root) || al_is_null(k) || (k < int64_t{0})) {
    return nullptr;
  } else {
    const auto ev = xa_sb_get_val(root, vne);
    if ((!al_is_null(ev)) && (k < al_len(ev))) {
      return al_vec_ref(ev, k);
    } else {
      return nullptr;
    }
  }
}

/// Walk one block's instructions with the reads available (`avail`: key -> result), length bounds (`ml`),
/// proven plain-vector (`subtag 104`) set (`plain`), and intra-block `h.vec.new` elements (`vne`).
/// `acc` is `(vec cse inb lenof cmpk plain-insts)`. Returns `((list avail ml plain) . acc)`.
/// True when element read `tag` on `root` may stand in for a dominated identical read: never for `at` ("A": each read
/// of a packed float or wide i64 element boxes afresh), and for `h.vec.ref` ("R") only on a vector this function built
/// with `h.vec.new` (marked `P|root` in `ml`: its slots hold values, whereas a raw f64 struct field boxes afresh).
[[nodiscard]] AlVal xa_air_h2l_vs_reuse_p(auto tag, auto root, auto ml) {
  return (al_equal(tag, "R") && (!(al_is_null(xa_sb_get_val(al_cat("P|", root), ml)))));
}

/// Result of a dominating length read of `root` that a polymorphic `len` read may stand down for: any typed
/// family's read, which verified its kind and returned the same element count `len` would. The reverse never
/// holds, so a typed read only ever reuses its own kind's key.
[[nodiscard]] AlVal xa_air_h2l_vs_gen_prev(auto root, auto kts, auto avail) {
  if (al_is_null(kts)) {
    return nullptr;
  } else {
    const auto v = xa_sb_get_val(xa_air_h2l_vs_key(al_cat("N", al_head(kts)), root, nullptr), avail);
    if (al_is_null(v)) {
      return xa_air_h2l_vs_gen_prev(root, al_tail(kts), avail);
    } else {
      return v;
    }
  }
}

/// Walk block instructions in order, recording verified vector shapes and redundant reads.
[[nodiscard]] AlVal xa_air_h2l_vs_insts(auto insts, auto i, auto n, auto subst, auto valtbl, auto blocks, auto data_map, auto cse_ok, auto avail, auto ml, auto plain, auto vne, auto acc) {
  if (i >= n) {
    return al_cons(al_list(avail, ml, plain), acc);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto isv = al_is_vec(ins);
    const auto op0 = al_if(al_truthy(isv), [&]() { return al_at_c<2>(ins); }, [&]() { return xa_air_inst_op(ins); });
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto c0 = al_if((al_len(op) > int64_t{0}), [&]() { return al_at_c<0>(op); }, [&]() { return int64_t{0}; });
    const auto d = [&]() -> AlVal {
      if (((c0 == int64_t{99}) && al_equal(op, "call.rt")) ||
        ((c0 == int64_t{104}) &&
          (al_len(op) >= int64_t{6}) &&
          (al_string_eq_at(op, int64_t{0}, "h.vec.") || al_equal(op, "h.str.len")))) {
        return xa_air_h2l_vs_desc(op, ins, subst, valtbl, blocks);
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(d)) {
      const auto vl = al_if((al_truthy(cse_ok) && (al_len(vne) > int64_t{0})), [&]() { return xa_air_h2l_vs_vload_slot(ins, subst); }, [&]() { return nullptr; });
      const auto fwd = al_if(al_is_null(vl), [&]() { return nullptr; }, [&]() { return xa_air_h2l_vs_vne_get(al_head(vl), al_tail(vl), vne); });
      if (!al_is_null(fwd)) {
        const auto dsts = al_if(al_truthy(isv), [&]() { return al_at_c<1>(ins); }, [&]() { return xa_air_inst_dsts(ins); });
        return xa_air_h2l_vs_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          subst,
          valtbl,
          blocks,
          data_map,
          cse_ok,
          avail,
          ml,
          plain,
          vne,
          std::vector<AlVal>{
            xa_sb_put(al_head(al_head(dsts)), fwd, al_at_c<0>(acc)),
            al_at_c<1>(acc),
            al_at_c<2>(acc),
            al_at_c<3>(acc),
            al_at_c<4>(acc),
            al_at_c<5>(acc),
            al_at_c<6>(acc),
          }
        );
      } else {
        const auto lenof = al_at_c<2>(acc);
        const auto ct = al_if((al_len(lenof) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_h2l_vs_cmp_truth(op, ins, valtbl, blocks, lenof, ml); });
        const auto is_hc = ((c0 == int64_t{104}) && al_equal(op, "h.const"));
        const auto is_const_vec = al_and(
          is_hc,
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto dsts = al_if(al_truthy(isv), [&]() { return al_at_c<1>(ins); }, [&]() { return xa_air_inst_dsts(ins); });
              const auto args = al_if(al_truthy(isv), [&]() { return al_at_c<3>(ins); }, [&]() { return xa_air_inst_args(ins); });
              return (al_is_pair(dsts) &&
                al_is_null(al_tail(dsts)) &&
                al_is_pair(args) &&
                al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-data")) &&
                al_equal(xa_sb_get_val(al_str(xa_air_v_op_arg1(al_head(args))), data_map), "vec"));
            }();
          }
        );
        const auto nplain = [&]() -> AlVal {
          if (al_truthy(is_const_vec)) {
            return xa_sb_put(
              al_head(al_head(al_if(al_truthy(isv), [&]() { return al_at_c<1>(ins); }, [&]() { return xa_air_inst_dsts(ins); }))),
              true,
              plain
            );
          } else {
            return plain;
          }
        }();
        const auto nvne = al_if(((al_len(vne) > int64_t{0}) && al_truthy(xa_air_h2l_vs_call_clobbers_p(ins))), [&]() { return AlMap{}; }, [&]() { return vne; });
        const auto dr = al_if((al_len(nplain) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_h2l_vs_dyn_vec_root(ins, subst); });
        const auto pi = [&]() -> AlVal {
          if ((!al_is_null(dr)) && al_truthy(xa_sb_has_p(dr, nplain))) {
            return xa_sb_put(
              al_head(al_head(al_if(al_truthy(isv), [&]() { return al_at_c<1>(ins); }, [&]() { return xa_air_inst_dsts(ins); }))),
              true,
              al_at_c<4>(acc)
            );
          } else {
            return al_at_c<4>(acc);
          }
        }();
        const auto nacc = [&]() -> AlVal {
          if (al_is_null(ct) && al_eq(pi, al_at_c<4>(acc))) {
            return acc;
          } else {
            return std::vector<AlVal>{
              al_at_c<0>(acc),
              al_at_c<1>(acc),
              al_at_c<2>(acc),
              [&]() -> AlVal {
                if (al_is_null(ct)) {
                  return al_at_c<3>(acc);
                } else {
                  return xa_sb_put(
                    al_head(al_head(al_if(al_truthy(isv), [&]() { return al_at_c<1>(ins); }, [&]() { return xa_air_inst_dsts(ins); }))),
                    ct,
                    al_at_c<3>(acc)
                  );
                }
              }(),
              pi,
              al_at_c<5>(acc),
              al_at_c<6>(acc),
            };
          }
        }();
        if ((c0 == int64_t{104}) && (al_equal(op, "h.fx.add") || al_equal(op, "h.add"))) {
          const auto ml1 = xa_air_wproof_lin_add_off(
            op,
            ins,
            subst,
            valtbl,
            blocks,
            xa_air_h2l_bce_add_fact(op, ins, subst, valtbl, blocks, ml)
          );
          return xa_air_h2l_vs_insts(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            subst,
            valtbl,
            blocks,
            data_map,
            cse_ok,
            avail,
            ml1,
            nplain,
            nvne,
            nacc
          );
        } else if (((c0 == int64_t{104}) && (al_equal(op, "h.vec.ref") || al_equal(op, "h.str.byte"))) ||
          ((c0 == int64_t{99}) && al_equal(op, "call.rt"))) {
          const auto vr = xa_air_h2l_bce_var_read(op, ins, subst, valtbl, blocks);
          const auto nacc2 = [&]() -> AlVal {
            if ((!al_is_null(vr)) && al_truthy(xa_air_h2l_bce_inb_p(al_head(vr), al_tail(vr), ml))) {
              return al_vec_set(nacc, int64_t{1}, xa_sb_put(
                al_head(al_head(al_if(al_truthy(isv), [&]() { return al_at_c<1>(ins); }, [&]() { return xa_air_inst_dsts(ins); }))),
                true,
                al_at_c<1>(nacc)
              ));
            } else {
              return nacc;
            }
          }();
          return xa_air_h2l_vs_insts(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            subst,
            valtbl,
            blocks,
            data_map,
            cse_ok,
            avail,
            ml,
            nplain,
            nvne,
            nacc2
          );
        } else {
          return xa_air_h2l_vs_insts(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            subst,
            valtbl,
            blocks,
            data_map,
            cse_ok,
            avail,
            ml,
            nplain,
            nvne,
            nacc
          );
        }
      }
    } else {
      const auto tag = al_nth(int64_t{0}, d);
      const auto root = al_nth(int64_t{1}, d);
      const auto k = al_nth(int64_t{2}, d);
      const auto kt = xa_air_h2l_vs_tag_kt(tag);
      const auto dst = al_head(al_head(xa_air_inst_dsts(ins)));
      const auto key = xa_air_h2l_vs_key(tag, root, k);
      const auto fwd = al_if((al_truthy(cse_ok) && (al_equal(tag, "R") || al_equal(tag, "A"))), [&]() { return xa_air_h2l_vs_vne_get(root, k, vne); }, [&]() { return nullptr; });
      const auto prev = [&]() -> AlVal {
        if (!al_is_null(fwd)) {
          return fwd;
        } else if ((!al_truthy(cse_ok)) ||
          al_equal(tag, "V") ||
          al_equal(tag, "A") ||
          al_equal(tag, "T") ||
          al_equal(tag, "G") ||
          (al_equal(tag, "R") && (!(al_truthy(xa_air_h2l_vs_reuse_p(tag, root, ml)))))) {
          return nullptr;
        } else if (!(al_is_null(xa_sb_get_val(key, avail)))) {
          return xa_sb_get_val(key, avail);
        } else if (al_equal(tag, "Ngen")) {
          return xa_air_h2l_vs_gen_prev(root, xa_air_h2l_vs_kind_tags(), avail);
        } else {
          return nullptr;
        }
      }();
      const auto lenof = al_if(al_is_null(kt), [&]() { return al_at_c<2>(acc); }, [&]() { return xa_sb_put(dst, al_cons(root, kt), al_at_c<2>(acc)); });
      const auto pi = al_if(((!(al_equal(tag, "V"))) && al_truthy(xa_sb_has_p(root, plain))), [&]() { return xa_sb_put(dst, true, al_at_c<4>(acc)); }, [&]() { return al_at_c<4>(acc); });
      if (al_equal(tag, "V")) {
        const auto vargs = xa_air_inst_args(ins);
        const auto ev = al_if((al_truthy(cse_ok) && (k <= int64_t{12})), [&]() { return xa_air_h2l_vs_vn_args(vargs, subst, al_at_c<0>(acc), nullptr); }, [&]() { return nullptr; });
        const auto nvne = al_if(al_is_null(ev), [&]() { return vne; }, [&]() { return xa_sb_put(root, ev, vne); });
        return xa_air_h2l_vs_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          subst,
          valtbl,
          blocks,
          data_map,
          cse_ok,
          avail,
          xa_sb_put(
            al_cat("P|", root),
            int64_t{1},
            xa_air_h2l_vs_set_exact(root, "vec", k, xa_air_h2l_vs_raise(root, k, ml))
          ),
          xa_sb_put(root, true, plain),
          nvne,
          acc
        );
      } else if ((!al_is_null(prev)) &&
        (al_is_null(kt) || al_is_null(xa_air_h2l_bce_len_exact(kt, root, ins, valtbl, blocks, ml)))) {
        return xa_air_h2l_vs_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          subst,
          valtbl,
          blocks,
          data_map,
          cse_ok,
          avail,
          ml,
          plain,
          vne,
          std::vector<AlVal>{
            xa_sb_put(dst, prev, al_at_c<0>(acc)),
            al_at_c<1>(acc),
            lenof,
            al_at_c<3>(acc),
            pi,
            al_at_c<5>(acc),
            al_at_c<6>(acc),
          }
        );
      } else if (!al_is_null(kt)) {
        const auto ex = xa_air_h2l_bce_len_exact(kt, root, ins, valtbl, blocks, ml);
        const auto lenk = al_if(al_is_null(ex), [&]() { return al_at_c<5>(acc); }, [&]() { return xa_sb_put(dst, ex, al_at_c<5>(acc)); });
        return xa_air_h2l_vs_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          subst,
          valtbl,
          blocks,
          data_map,
          cse_ok,
          al_if(al_truthy(cse_ok), [&]() { return xa_sb_put(key, dst, avail); }, [&]() { return avail; }),
          ml,
          plain,
          vne,
          std::vector<AlVal>{
            al_at_c<0>(acc),
            al_at_c<1>(acc),
            lenof,
            al_at_c<3>(acc),
            pi,
            lenk,
            al_at_c<6>(acc),
          }
        );
      } else if (al_equal(tag, "G")) {
        const auto ex = xa_air_h2l_vs_exact_any_kind(root, ml);
        const auto nk = al_if(al_is_null(ex), [&]() { return nullptr; }, [&]() { return al_fx_add(ex, k); });
        const auto ok = ((!al_is_null(nk)) && (nk >= int64_t{0}));
        const auto inb = al_if(al_truthy(ok), [&]() { return xa_sb_put(dst, true, al_at_c<1>(acc)); }, [&]() { return al_at_c<1>(acc); });
        const auto negk = al_if(al_truthy(ok), [&]() { return xa_sb_put(dst, nk, al_at_c<6>(acc)); }, [&]() { return al_at_c<6>(acc); });
        return xa_air_h2l_vs_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          subst,
          valtbl,
          blocks,
          data_map,
          cse_ok,
          avail,
          ml,
          plain,
          vne,
          std::vector<AlVal>{
            al_at_c<0>(acc),
            inb,
            lenof,
            al_at_c<3>(acc),
            pi,
            al_at_c<5>(acc),
            negk,
          }
        );
      } else {
        const auto akey = al_cat("A|", root);
        const auto h0 = xa_air_h2l_bce_minlen(root, ml);
        const auto h1 = xa_sb_get_val(akey, ml);
        const auto have = [&]() -> AlVal {
          if (al_is_null(h1)) {
            return h0;
          } else if (al_is_null(h0)) {
            return h1;
          } else if (h1 > h0) {
            return h1;
          } else {
            return h0;
          }
        }();
        const auto inb = al_if(((!al_is_null(have)) && (have > k)), [&]() { return xa_sb_put(dst, true, al_at_c<1>(acc)); }, [&]() { return al_at_c<1>(acc); });
        return xa_air_h2l_vs_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          subst,
          valtbl,
          blocks,
          data_map,
          cse_ok,
          al_if((al_truthy(cse_ok) && al_truthy(xa_air_h2l_vs_reuse_p(tag, root, ml))), [&]() { return xa_sb_put(key, dst, avail); }, [&]() { return avail; }),
          xa_air_h2l_vs_raise(
            al_if(al_equal(tag, "A"), [&]() { return akey; }, [&]() { return root; }),
            al_fx_add(k, int64_t{1}),
            ml
          ),
          plain,
          vne,
          std::vector<AlVal>{
            al_at_c<0>(acc),
            inb,
            lenof,
            al_at_c<3>(acc),
            pi,
            al_at_c<5>(acc),
            al_at_c<6>(acc),
          }
        );
      }
    }
  }
}

/// Member test on a list of SSA name strings.
[[nodiscard]] AlVal xa_air_h2l_bce_mem_p(auto s, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(al_head(xs), s)) {
    return true;
  } else {
    return xa_air_h2l_bce_mem_p(s, al_tail(xs));
  }
}

/// True when some name of `xs` is a member of `ys`.
[[nodiscard]] AlVal xa_air_h2l_bce_any_mem_p(auto xs, auto ys) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy(xa_air_h2l_bce_mem_p(al_head(xs), ys))) {
    return true;
  } else {
    return xa_air_h2l_bce_any_mem_p(al_tail(xs), ys);
  }
}

/// Union of two name lists: `xs` plus every name of `ys` it lacks.
[[nodiscard]] AlVal xa_air_h2l_bce_union(auto xs, auto ys) {
  if (al_is_null(ys)) {
    return xs;
  } else if (al_truthy(xa_air_h2l_bce_mem_p(al_head(ys), xs))) {
    return xa_air_h2l_bce_union(xs, al_tail(ys));
  } else {
    return xa_air_h2l_bce_union(al_cons(al_head(ys), xs), al_tail(ys));
  }
}

/// Equal-length class of `r`, which always contains `r` itself.
[[nodiscard]] AlVal xa_air_h2l_bce_class(auto r, auto ml) {
  const auto q = xa_sb_get_val(al_cat("Q|", r), ml);
  if (al_is_null(q)) {
    return al_list(r);
  } else {
    return q;
  }
}

/// Publish class `cls` under the `Q|` key of every member in `ms`, so the relation stays symmetric.
[[nodiscard]] AlVal xa_air_h2l_bce_put_class(auto ms, auto cls, auto ml) {
  if (al_is_null(ms)) {
    return ml;
  } else {
    return xa_air_h2l_bce_put_class(
      al_tail(ms),
      cls,
      xa_sb_put(al_cat("Q|", al_head(ms)), cls, ml)
    );
  }
}

/// Record `len ra == len rb` by merging both classes; a class past 16 members is not grown (the fact is dropped).
[[nodiscard]] AlVal xa_air_h2l_bce_eqlen(auto ra, auto rb, auto ml) {
  if (al_is_null(ra) || al_is_null(rb) || al_equal(ra, rb)) {
    return ml;
  } else {
    const auto cls = xa_air_h2l_bce_union(xa_air_h2l_bce_class(ra, ml), xa_air_h2l_bce_class(rb, ml));
    if (xa_list_len(cls) > int64_t{16}) {
      return ml;
    } else {
      return xa_air_h2l_bce_put_class(cls, cls, ml);
    }
  }
}

/// Largest positive minimum length `ml` proves for a member of `ms`, else `best`.
[[nodiscard]] AlVal xa_air_h2l_bce_minlen_loop(auto ms, auto ml, auto best) {
  if (al_is_null(ms)) {
    return best;
  } else {
    const auto v = xa_sb_get_val(al_head(ms), ml);
    return xa_air_h2l_bce_minlen_loop(
      al_tail(ms),
      ml,
      al_if((al_is_int(v) && (v > best)), [&]() { return v; }, [&]() { return best; })
    );
  }
}

/// Proven minimum length of `r` through its equal-length class, or nil when none is positive.
[[nodiscard]] AlVal xa_air_h2l_bce_minlen(auto r, auto ml) {
  const auto m = xa_air_h2l_bce_minlen_loop(xa_air_h2l_bce_class(r, ml), ml, int64_t{0});
  if (m > int64_t{0}) {
    return m;
  } else {
    return nullptr;
  }
}

/// Record `i < len r` and propagate through dominating H2L-local ` lin:` length relations.
[[nodiscard]] AlVal xa_air_h2l_bce_add_ub(auto i, auto r, auto ml) {
  const auto cur = xa_sb_get_val(al_cat("B|", i), ml);
  const auto ml1 = al_if(al_truthy(xa_air_h2l_bce_mem_p(r, cur)), [&]() { return ml; }, [&]() { return xa_sb_put(al_cat("B|", i), al_cons(r, cur), ml); });
  return xa_air_lin_ub_closure(i, r, ml1);
}

/// Record `i < k`, keeping the tightest bound; bounds outside `1 .. 2^28` are not recorded.
[[nodiscard]] AlVal xa_air_h2l_bce_add_kb(auto i, auto k, auto ml) {
  const auto cur = xa_sb_get_val(al_cat("K|", i), ml);
  if ((k < int64_t{1}) || (k > int64_t{268435454}) || (al_is_int(cur) && (cur <= k))) {
    return ml;
  } else {
    return xa_sb_put(al_cat("K|", i), k, ml);
  }
}

/// Record `i >= 0`.
[[nodiscard]] AlVal xa_air_h2l_bce_add_ge0(auto i, auto ml) {
  if (al_is_null(i)) {
    return ml;
  } else {
    return xa_sb_put(al_cat("Z|", i), true, ml);
  }
}

/// Fixnum value of an operand defined by a fixnum `h.const`, else nil (AIR-H comparisons take `val` operands only).
[[nodiscard]] AlVal xa_air_h2l_bce_const(auto op, auto valtbl, auto blocks) {
  const auto c = xa_air_h2l_const_fixnum(op, valtbl, blocks);
  if (al_is_pair(c)) {
    return al_tail(c);
  } else {
    return nullptr;
  }
}

/// True when operand `op` is proven non-negative: a non-negative fixnum constant, or a value with a `Z|` fact.
[[nodiscard]] AlVal xa_air_h2l_bce_ge0_p(auto op, auto subst, auto valtbl, auto blocks, auto ml) {
  const auto k = xa_air_h2l_bce_const(op, valtbl, blocks);
  if (!al_is_null(k)) {
    return (k >= int64_t{0});
  } else {
    const auto r = xa_air_h2l_vs_root(op, subst);
    return ((!al_is_null(r)) && (!(al_is_null(xa_sb_get_val(al_cat("Z|", r), ml)))));
  }
}

/// True when value `r` is bounded above by a length or a constant.
[[nodiscard]] AlVal xa_air_h2l_bce_bounded_p(auto r, auto ml) {
  return ((!(al_is_null(xa_sb_get_val(al_cat("B|", r), ml)))) ||
    (!(al_is_null(xa_sb_get_val(al_cat("K|", r), ml)))));
}

/// Interval `(lo . hi)` (inclusive lower and exclusive upper bound, nil when open) that `i REL k` having value
/// `truth` implies for `i`, or nil.
[[nodiscard]] AlVal xa_air_h2l_bce_cint(auto rel, auto truth, auto k) {
  if (al_truthy(truth) && al_eq(rel, al_sym("lt"))) {
    return al_cons(nullptr, k);
  } else if (al_truthy(truth) && al_eq(rel, al_sym("le"))) {
    return al_cons(nullptr, al_fx_add(k, int64_t{1}));
  } else if (al_truthy(truth) && al_eq(rel, al_sym("gt"))) {
    return al_cons(al_fx_add(k, int64_t{1}), nullptr);
  } else if (al_truthy(truth) && al_eq(rel, al_sym("ge"))) {
    return al_cons(k, nullptr);
  } else if (al_truthy(truth) && al_eq(rel, al_sym("eq"))) {
    return al_cons(k, al_fx_add(k, int64_t{1}));
  } else if (al_truthy(truth)) {
    return nullptr;
  } else if (al_eq(rel, al_sym("lt"))) {
    return al_cons(k, nullptr);
  } else if (al_eq(rel, al_sym("le"))) {
    return al_cons(al_fx_add(k, int64_t{1}), nullptr);
  } else if (al_eq(rel, al_sym("gt"))) {
    return al_cons(nullptr, al_fx_add(k, int64_t{1}));
  } else if (al_eq(rel, al_sym("ge"))) {
    return al_cons(nullptr, k);
  } else {
    return nullptr;
  }
}

/// Facts of `i REL k` for index root `i` and fixnum constant `k`: a lower bound of at least 0 gives `Z|i`, an upper
/// bound gives `K|i`.
[[nodiscard]] AlVal xa_air_h2l_bce_idx_const(auto i, auto rel, auto truth, auto k, auto ml) {
  const auto iv = xa_air_h2l_bce_cint(rel, truth, k);
  if (al_is_null(i) || al_is_null(iv)) {
    return ml;
  } else {
    const auto ml1 = al_if(((!al_is_null(al_head(iv))) && (al_head(iv) >= int64_t{0})), [&]() { return xa_air_h2l_bce_add_ge0(i, ml); }, [&]() { return ml; });
    if (al_is_null(al_tail(iv))) {
      return ml1;
    } else {
      return xa_air_h2l_bce_add_kb(i, al_tail(iv), ml1);
    }
  }
}

/// Facts of `i REL len r`: only `i < len r` (a true `<` or a false `>=`) bounds an index.
[[nodiscard]] AlVal xa_air_h2l_bce_idx_len(auto i, auto rel, auto truth, auto r, auto ml) {
  if ((!al_is_null(i)) &&
    (!al_is_null(r)) &&
    ((al_truthy(truth) && al_eq(rel, al_sym("lt"))) ||
      ((!al_truthy(truth)) && al_eq(rel, al_sym("ge"))))) {
    return xa_air_h2l_bce_add_ub(i, r, ml);
  } else {
    return ml;
  }
}

/// Relational facts of branch condition `c-op` taking value `truth`: compound exact linear relations, equality of
/// two length reads, length read against index, and constant against index. `lenof` maps length reads to `(root . kind)`.
[[nodiscard]] AlVal xa_air_h2l_bce_cond_fact(auto c_op, auto truth, auto subst, auto valtbl, auto blocks, auto lenof, auto ml) {
  const auto ins = al_if(al_eq(xa_air_v_op_tag(c_op), al_sym("var")), [&]() { return xa_air_h2l_vs_def_inst(xa_air_v_op_arg1(c_op), valtbl, blocks); }, [&]() { return nullptr; });
  if (al_is_null(ins)) {
    return ml;
  } else {
    const auto op = al_str(xa_air_inst_op(ins));
    const auto rel = xa_air_h2l_vs_rel(op);
    const auto args = xa_air_inst_args(ins);
    if (al_is_null(rel) || (!(xa_list_len(args) == int64_t{2}))) {
      return ml;
    } else {
      return xa_air_h2l_bce_cmp_fact(
        op,
        rel,
        truth,
        al_nth(int64_t{0}, args),
        al_nth(int64_t{1}, args),
        subst,
        valtbl,
        blocks,
        lenof,
        ml
      );
    }
  }
}

/// Dispatch of `xa-air-h2l-bce-cond-fact` on the shapes of the two comparison operands `a REL b`.
[[nodiscard]] AlVal xa_air_h2l_bce_cmp_fact(auto op, auto rel, auto truth, auto a, auto b, auto subst, auto valtbl, auto blocks, auto lenof, auto ml) {
  const auto la = al_if(al_eq(xa_air_v_op_tag(a), al_sym("var")), [&]() { return xa_sb_get_val(xa_air_v_op_arg1(a), lenof); }, [&]() { return nullptr; });
  const auto lb = al_if(al_eq(xa_air_v_op_tag(b), al_sym("var")), [&]() { return xa_sb_get_val(xa_air_v_op_arg1(b), lenof); }, [&]() { return nullptr; });
  const auto ka = al_if(al_is_null(la), [&]() { return xa_air_h2l_bce_const(a, valtbl, blocks); }, [&]() { return nullptr; });
  const auto kb = al_if(al_is_null(lb), [&]() { return xa_air_h2l_bce_const(b, valtbl, blocks); }, [&]() { return nullptr; });
  const auto lp = xa_air_lin_cmp_pair(op, a, b, la, lb, ka, kb, subst, valtbl, blocks, lenof);
  const auto ml1 = al_if(al_is_null(lp), [&]() { return ml; }, [&]() { return xa_air_lin_cmp_fact(op, rel, truth, al_head(lp), al_tail(lp), ml); });
  if ((!al_is_null(la)) && (!al_is_null(lb))) {
    if (al_truthy(truth) && al_eq(rel, al_sym("eq"))) {
      return xa_air_h2l_bce_eqlen(al_head(la), al_head(lb), ml1);
    } else {
      return ml1;
    }
  } else if (!al_is_null(la)) {
    if (al_is_null(kb)) {
      return xa_air_h2l_bce_idx_len(
        xa_air_h2l_vs_root(b, subst),
        xa_air_h2l_vs_flip(rel),
        truth,
        al_head(la),
        ml1
      );
    } else {
      return ml1;
    }
  } else if (!al_is_null(lb)) {
    if (al_is_null(ka)) {
      return xa_air_h2l_bce_idx_len(xa_air_h2l_vs_root(a, subst), rel, truth, al_head(lb), ml1);
    } else {
      return ml1;
    }
  } else if (al_is_null(ka) && (!al_is_null(kb))) {
    return xa_air_h2l_bce_idx_const(xa_air_h2l_vs_root(a, subst), rel, truth, kb, ml1);
  } else if (al_is_null(kb) && (!al_is_null(ka))) {
    return xa_air_h2l_bce_idx_const(
      xa_air_h2l_vs_root(b, subst),
      xa_air_h2l_vs_flip(rel),
      truth,
      ka,
      ml1
    );
  } else {
    return ml1;
  }
}

/// `Z|` fact for the result of `x + c` (`0 <= c <= 1024`, either operand order) when `x` is non-negative and bounded
/// above by a length or a constant, so the fixnum sum can neither wrap nor go negative.
[[nodiscard]] AlVal xa_air_h2l_bce_add_fact(auto op, auto ins, auto subst, auto valtbl, auto blocks, auto ml) {
  const auto args = xa_air_inst_args(ins);
  const auto dsts = xa_air_inst_dsts(ins);
  if (!((al_equal(op, "h.fx.add") || al_equal(op, "h.add")) &&
    (xa_list_len(args) == int64_t{2}) &&
    al_is_pair(dsts) &&
    al_is_null(al_tail(dsts)))) {
    return ml;
  } else {
    const auto kb = xa_air_h2l_bce_const(al_nth(int64_t{1}, args), valtbl, blocks);
    const auto k = al_if(al_is_null(kb), [&]() { return xa_air_h2l_bce_const(al_nth(int64_t{0}, args), valtbl, blocks); }, [&]() { return kb; });
    const auto x = al_if(al_is_null(kb), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_nth(int64_t{0}, args); });
    const auto xr = xa_air_h2l_vs_root(x, subst);
    if ((!al_is_null(k)) &&
      (k >= int64_t{0}) &&
      (k <= int64_t{1024}) &&
      (!al_is_null(xr)) &&
      al_truthy(xa_air_h2l_bce_ge0_p(x, subst, valtbl, blocks, ml)) &&
      al_truthy(xa_air_h2l_bce_bounded_p(xr, ml))) {
      return xa_air_h2l_bce_add_ge0(al_head(al_head(dsts)), ml);
    } else {
      return ml;
    }
  }
}

/// `(root . index-root)` of an element read with a variable `val` index: `h.vec.ref` or a typed `rt_b_*_vec_ref`
/// reader. Constant indices take the `R`/`T` descriptor path instead, so they yield nil here.
[[nodiscard]] AlVal xa_air_h2l_bce_var_read(auto op, auto ins, auto subst, auto valtbl, auto blocks) {
  const auto args = xa_air_inst_args(ins);
  const auto dsts = xa_air_inst_dsts(ins);
  if (!(al_is_pair(dsts) && al_is_null(al_tail(dsts)))) {
    return nullptr;
  } else if ((al_equal(op, "h.vec.ref") || al_equal(op, "h.str.byte")) &&
    (xa_list_len(args) == int64_t{2})) {
    return xa_air_h2l_bce_var_read_ops(
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      subst,
      valtbl,
      blocks
    );
  } else if (al_equal(op, "call.rt") &&
    (xa_list_len(args) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
    al_truthy(xa_air_h2l_vs_tref_rt_p(al_str(xa_air_v_op_arg1(al_head(args)))))) {
    return xa_air_h2l_bce_var_read_ops(
      al_nth(int64_t{1}, args),
      al_nth(int64_t{2}, args),
      subst,
      valtbl,
      blocks
    );
  } else {
    return nullptr;
  }
}

/// Roots of a read's vector and `val` index operands, nil for an immediate or constant index.
[[nodiscard]] AlVal xa_air_h2l_bce_var_read_ops(auto v_op, auto i_op, auto subst, auto valtbl, auto blocks) {
  const auto r = xa_air_h2l_vs_root(v_op, subst);
  const auto ir = xa_air_h2l_vs_root(i_op, subst);
  if (al_is_null(r) ||
    al_is_null(ir) ||
    (!(al_equal(xa_air_v_op_type(i_op, valtbl), "val"))) ||
    (!(al_is_null(xa_air_h2l_bce_const(i_op, valtbl, blocks))))) {
    return nullptr;
  } else {
    return al_cons(r, ir);
  }
}

/// True when index root `i` is proven within `[0, len r)`: non-negative, and below the length of a member of `r`'s
/// class (directly or via ` lin:` relations) or below a constant that the class's proven minimum length reaches.
[[nodiscard]] AlVal xa_air_h2l_bce_inb_p(auto r, auto i, auto ml) {
  return al_and(
    (!(al_is_null(xa_sb_get_val(al_cat("Z|", i), ml)))),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto bi = xa_sb_get_val(al_cat("B|", i), ml);
        const auto cls = xa_air_h2l_bce_class(r, ml);
        return al_or(
          xa_air_h2l_bce_any_mem_p(bi, cls),
          [&]() -> AlVal {
            return al_or(
              al_and(
                al_is_pair(bi),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_is_null(xa_sb_get_val(al_cat(" lin?|", r), ml)))),
                    [&]() -> AlVal {
                      return xa_air_lin_bfs(bi, nullptr, cls, ml, AlMap{}, int64_t{32});
                    }
                  );
                }
              ),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto k = xa_sb_get_val(al_cat("K|", i), ml);
                  const auto m = xa_air_h2l_bce_minlen(r, ml);
                  return (al_is_int(k) && al_is_int(m) && (k <= m));
                }();
              }
            );
          }
        );
      }();
    }
  );
}

/// Relational step of one non-descriptor instruction: record a non-negative sum and mark a variable-index read proven
/// in bounds in the `inb` slot of `acc`. Returns `(ml . acc)`.
[[nodiscard]] AlVal xa_air_h2l_bce_inst(auto op, auto ins, auto subst, auto valtbl, auto blocks, auto ml, auto acc) {
  const auto ml1 = xa_air_wproof_lin_add_off(
    op,
    ins,
    subst,
    valtbl,
    blocks,
    xa_air_h2l_bce_add_fact(op, ins, subst, valtbl, blocks, ml)
  );
  const auto vr = xa_air_h2l_bce_var_read(op, ins, subst, valtbl, blocks);
  if ((!al_is_null(vr)) && al_truthy(xa_air_h2l_bce_inb_p(al_head(vr), al_tail(vr), ml1))) {
    return al_cons(ml1, al_vec_set(acc, int64_t{1}, xa_sb_put(al_head(al_head(xa_air_inst_dsts(ins))), true, al_at_c<1>(acc))));
  } else {
    return al_cons(ml1, acc);
  }
}

/// Loop-header induction for block `b`: proves `ge0` obligations `(pred param arg)` and exact-unchanged-SSA linear
/// relation obligations `('lin pred param src fwd arg)` checked by `xa-air-h2l-bce-obl-fail`; `deny` blocks retries.
[[nodiscard]] AlVal xa_air_h2l_bce_induct(auto b, auto blocks, auto preds_m, auto subst, auto valtbl, auto ends, auto deny, auto ml, auto obl) {
  const auto blk = al_vec_ref(blocks, b);
  const auto ps = xa_air_blk_params(blk);
  const auto preds = xa_sb_get_val(b, preds_m);
  if (al_is_null(ps) || al_is_null(preds) || al_eq(deny, true)) {
    return al_cons(ml, obl);
  } else {
    return xa_air_h2l_bce_induct_params(
      ps,
      int64_t{0},
      xa_air_blk_name(blk),
      preds,
      blocks,
      subst,
      valtbl,
      ends,
      deny,
      ml,
      obl
    );
  }
}

/// Induction over block parameters `ps` (parameter index `j` onward) of the block named `bname`.
[[nodiscard]] AlVal xa_air_h2l_bce_induct_params(auto ps, auto j, auto bname, auto preds, auto blocks, auto subst, auto valtbl, auto ends, auto deny, auto ml, auto obl) {
  if (al_is_null(ps)) {
    return al_cons(ml, obl);
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto vp = ((!al_is_null(pn)) && al_equal(al_str(xa_air_v_param_type(p)), "val"));
    const auto r = al_if(((!al_truthy(vp)) || al_truthy(xa_sb_has_p(pn, deny))), [&]() { return al_cons(nullptr, nullptr); }, [&]() { return xa_air_h2l_bce_induct_edges(preds, j, pn, bname, blocks, subst, valtbl, ends, nullptr); });
    const auto ml1 = al_if(al_truthy(al_head(r)), [&]() { return xa_air_h2l_bce_add_ge0(pn, ml); }, [&]() { return ml; });
    const auto obl1 = al_if(al_truthy(al_head(r)), [&]() { return xa_append_fast(al_tail(r), obl); }, [&]() { return obl; });
    const auto lr = al_if(((!al_truthy(vp)) || al_truthy(xa_sb_has_p(al_cat("L|", pn), deny))), [&]() { return al_cons(ml1, obl1); }, [&]() { return xa_air_lin_induct_param(preds, j, pn, bname, blocks, subst, ends, ml1, obl1); });
    return xa_air_h2l_bce_induct_params(
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      bname,
      preds,
      blocks,
      subst,
      valtbl,
      ends,
      deny,
      al_head(lr),
      al_tail(lr)
    );
  }
}

/// Check parameter `j` (`pn`) on every edge into `bname` from the blocks `preds`: `(ok . obligations)`.
[[nodiscard]] AlVal xa_air_h2l_bce_induct_edges(auto preds, auto j, auto pn, auto bname, auto blocks, auto subst, auto valtbl, auto ends, auto acc) {
  if (al_is_null(preds)) {
    return al_cons(true, acc);
  } else {
    const auto pd = al_head(preds);
    const auto term = xa_air_blk_term(al_vec_ref(blocks, pd));
    const auto eds = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(bname, xa_air_h2l_rec_edge_args(xa_air_term_args(term), pd, AlMap{})); });
    const auto r = [&]() -> AlVal {
      if (al_is_null(eds)) {
        return al_cons(nullptr, nullptr);
      } else {
        return xa_air_h2l_bce_induct_args(
          eds,
          j,
          pn,
          xa_sb_get_val(pd, ends),
          subst,
          valtbl,
          blocks,
          acc
        );
      }
    }();
    if (al_truthy(al_head(r))) {
      return xa_air_h2l_bce_induct_edges(
        al_tail(preds),
        j,
        pn,
        bname,
        blocks,
        subst,
        valtbl,
        ends,
        al_tail(r)
      );
    } else {
      return al_cons(nullptr, nullptr);
    }
  }
}

/// Check argument `j` on each edge `(pred . args)` of `eds` from one predecessor whose end facts are `pend` (nil when
/// that block is not walked yet): `(ok . obligations)`.
[[nodiscard]] AlVal xa_air_h2l_bce_induct_args(auto eds, auto j, auto pn, auto pend, auto subst, auto valtbl, auto blocks, auto acc) {
  if (al_is_null(eds)) {
    return al_cons(true, acc);
  } else {
    const auto ed = al_head(eds);
    const auto args = al_tail(ed);
    const auto a = al_if((j < xa_list_len(args)), [&]() { return al_nth(j, args); }, [&]() { return nullptr; });
    if (al_is_null(a)) {
      return al_cons(nullptr, nullptr);
    } else if (!al_is_null(pend)) {
      if (al_truthy(xa_air_h2l_bce_ge0_p(a, subst, valtbl, blocks, al_nth(int64_t{1}, pend)))) {
        return xa_air_h2l_bce_induct_args(al_tail(eds), j, pn, pend, subst, valtbl, blocks, acc);
      } else {
        return al_cons(nullptr, nullptr);
      }
    } else if (al_truthy(xa_air_h2l_bce_back_arg_p(a, pn, subst, valtbl, blocks))) {
      return xa_air_h2l_bce_induct_args(
        al_tail(eds),
        j,
        pn,
        pend,
        subst,
        valtbl,
        blocks,
        al_cons(al_list(al_head(ed), pn, a), acc)
      );
    } else {
      return al_cons(nullptr, nullptr);
    }
  }
}

/// Back-edge argument shape worth assuming for parameter `pn`: the parameter itself, a non-negative constant, or a
/// value an `h.fx.add`/`h.add` defines (the obligation check still proves it).
[[nodiscard]] AlVal xa_air_h2l_bce_back_arg_p(auto a, auto pn, auto subst, auto valtbl, auto blocks) {
  const auto k = xa_air_h2l_bce_const(a, valtbl, blocks);
  const auto r = xa_air_h2l_vs_root(a, subst);
  if (!al_is_null(k)) {
    return (k >= int64_t{0});
  } else if (al_is_null(r)) {
    return nullptr;
  } else if (al_equal(r, pn)) {
    return true;
  } else {
    const auto ins = xa_air_h2l_vs_def_inst(r, valtbl, blocks);
    return al_and(
      (!al_is_null(ins)),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto op = al_str(xa_air_inst_op(ins));
          return (al_equal(op, "h.fx.add") || al_equal(op, "h.add"));
        }();
      }
    );
  }
}

/// Parameters (as a name set extending `acc`) whose back-edge obligations the finished walk does not discharge:
/// `ge0` obligations require non-negativity, `'lin` obligations require the exact unchanged dominating SSA value.
[[nodiscard]] AlVal xa_air_h2l_bce_obl_fail(auto obl, auto subst, auto valtbl, auto blocks, auto ends, auto acc) {
  if (al_is_null(obl)) {
    return acc;
  } else {
    const auto o = al_head(obl);
    const auto is_lin = al_eq(al_head(o), al_sym("lin"));
    const auto pend = xa_sb_get_val(al_nth((al_truthy(is_lin) ? int64_t{1} : int64_t{0}), o), ends);
    const auto ok = al_and(
      (!al_is_null(pend)),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          if (al_truthy(is_lin)) {
            return ((al_equal(al_nth(int64_t{5}, o), al_nth(int64_t{2}, o)) ||
                al_equal(al_nth(int64_t{5}, o), al_nth(int64_t{4}, o))) &&
              (!(al_is_null(xa_sb_get_val(al_cat(" lin?|", al_nth(int64_t{3}, o)), al_nth(int64_t{1}, pend))))));
          } else {
            return xa_air_h2l_bce_ge0_p(
              al_nth(int64_t{2}, o),
              subst,
              valtbl,
              blocks,
              al_nth(int64_t{1}, pend)
            );
          }
        }();
      }
    );
    return xa_air_h2l_bce_obl_fail(
      al_tail(obl),
      subst,
      valtbl,
      blocks,
      ends,
      [&]() -> AlVal {
        if (al_truthy(ok)) {
          return acc;
        } else {
          return xa_sb_put(
            al_if(al_truthy(is_lin), [&]() { return al_cat("L|", al_nth(int64_t{2}, o)); }, [&]() { return al_nth(int64_t{1}, o); }),
            true,
            acc
          );
        }
      }()
    );
  }
}

/// True when `n` is an exact integer within the H2L linear arithmetic budget.
[[nodiscard]] AlVal xa_air_lin_ok_p(auto n) {
  return (al_is_int(n) && (!al_is_f64(n)) && (n >= int64_t{-268435454}) && (n <= int64_t{268435454}));
}

/// Add `sc * len(root)` into term alist `ts` (removing zero entries); returns `'bad` on overflow or > 16 terms.
[[nodiscard]] AlVal xa_air_lin_add_term(auto root, auto sc, auto ts, auto acc) {
  if (sc == int64_t{0}) {
    return xa_rev_prepend(acc, ts);
  } else if (al_is_null(ts)) {
    if (xa_list_len(acc) >= int64_t{16}) {
      return al_sym("bad");
    } else {
      return al_cons(al_cons(root, sc), al_reverse(acc));
    }
  } else if (al_equal(al_head(al_head(ts)), root)) {
    const auto nc = (al_tail(al_head(ts)) + sc);
    if (!al_truthy(xa_air_lin_ok_p(nc))) {
      return al_sym("bad");
    } else if (nc == int64_t{0}) {
      return xa_rev_prepend(acc, al_tail(ts));
    } else {
      return xa_rev_prepend(acc, al_cons(al_cons(root, nc), al_tail(ts)));
    }
  } else {
    return xa_air_lin_add_term(root, sc, al_tail(ts), al_cons(al_head(ts), acc));
  }
}

/// Exact promoting binary arithmetic `(kind a0 a1)` of `ins` (`h.add`/`h.sub`/`h.mul` or `rt_b_add`/`sub`/`mul`), else nil.
// local
[[nodiscard]] AlVal xa_air_lin_arith_op(auto ins) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  const auto n = xa_list_len(args);
  if ((n == int64_t{2}) &&
    (al_equal(op, "h.add") || al_equal(op, "h.sub") || al_equal(op, "h.mul"))) {
    return al_list(
      [&]() -> AlVal {
        if (al_equal(op, "h.add")) {
          return al_sym("add");
        } else if (al_equal(op, "h.sub")) {
          return al_sym("sub");
        } else {
          return al_sym("mul");
        }
      }(),
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args)
    );
  } else if ((n == int64_t{3}) &&
    al_equal(op, "call.rt") &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
    const auto cn = al_str(xa_air_v_op_arg1(al_head(args)));
    if (al_equal(cn, "rt_b_add")) {
      return al_list(al_sym("add"), al_nth(int64_t{1}, args), al_nth(int64_t{2}, args));
    } else if (al_equal(cn, "rt_b_sub")) {
      return al_list(al_sym("sub"), al_nth(int64_t{1}, args), al_nth(int64_t{2}, args));
    } else if (al_equal(cn, "rt_b_mul")) {
      return al_list(al_sym("mul"), al_nth(int64_t{1}, args), al_nth(int64_t{2}, args));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Tail-recursively resolve worklist `stk` of `(scale operand depth)` into `(c0 . terms)` over exact promoting arithmetic.
[[nodiscard]] AlVal xa_air_lin_eval_stk(auto stk, auto c0, auto ts, auto steps, auto subst, auto valtbl, auto blocks, auto lenof) {
  if (al_is_null(stk)) {
    return al_cons(c0, ts);
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto sc = al_nth(int64_t{0}, it);
    const auto op = al_nth(int64_t{1}, it);
    const auto dp = al_nth(int64_t{2}, it);
    if ((dp > int64_t{8}) || (steps >= int64_t{32})) {
      return nullptr;
    } else {
      const auto k = xa_air_h2l_bce_const(op, valtbl, blocks);
      if (!al_is_null(k)) {
        const auto nc = (c0 + (sc * k));
        if (al_truthy(xa_air_lin_ok_p(k)) && al_truthy(xa_air_lin_ok_p(nc))) {
          return xa_air_lin_eval_stk(
            rem,
            nc,
            ts,
            al_fx_add(steps, int64_t{1}),
            subst,
            valtbl,
            blocks,
            lenof
          );
        } else {
          return nullptr;
        }
      } else if (!(al_eq(xa_air_v_op_tag(op), al_sym("var")))) {
        return nullptr;
      } else {
        const auto vn = xa_air_v_op_arg1(op);
        const auto lo0 = xa_sb_get_val(vn, lenof);
        const auto rv = al_if(al_is_null(lo0), [&]() { return xa_air_h2l_resolve_var(vn, subst, int64_t{0}); }, [&]() { return vn; });
        const auto lo = al_if(al_is_null(lo0), [&]() { return xa_sb_get_val(rv, lenof); }, [&]() { return lo0; });
        if (!al_is_null(lo)) {
          const auto nt = xa_air_lin_add_term(al_head(lo), sc, ts, nullptr);
          if (al_eq(nt, al_sym("bad"))) {
            return nullptr;
          } else {
            return xa_air_lin_eval_stk(
              rem,
              c0,
              nt,
              al_fx_add(steps, int64_t{1}),
              subst,
              valtbl,
              blocks,
              lenof
            );
          }
        } else {
          const auto ins = xa_air_h2l_vs_def_inst(rv, valtbl, blocks);
          const auto ao = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_lin_arith_op(ins); });
          const auto dp1 = al_fx_add(dp, int64_t{1});
          if (al_is_null(ao)) {
            return nullptr;
          } else if (al_eq(al_head(ao), al_sym("add"))) {
            return xa_air_lin_eval_stk(
              al_cons(al_list(sc, al_nth(int64_t{1}, ao), dp1), al_cons(al_list(sc, al_nth(int64_t{2}, ao), dp1), rem)),
              c0,
              ts,
              al_fx_add(steps, int64_t{1}),
              subst,
              valtbl,
              blocks,
              lenof
            );
          } else if (al_eq(al_head(ao), al_sym("sub"))) {
            const auto nsc = (int64_t{0} - sc);
            if (al_truthy(xa_air_lin_ok_p(nsc))) {
              return xa_air_lin_eval_stk(
                al_cons(al_list(sc, al_nth(int64_t{1}, ao), dp1), al_cons(al_list(nsc, al_nth(int64_t{2}, ao), dp1), rem)),
                c0,
                ts,
                al_fx_add(steps, int64_t{1}),
                subst,
                valtbl,
                blocks,
                lenof
              );
            } else {
              return nullptr;
            }
          } else {
            const auto k0 = xa_air_h2l_bce_const(al_nth(int64_t{1}, ao), valtbl, blocks);
            const auto mc = al_if(al_is_null(k0), [&]() { return xa_air_h2l_bce_const(al_nth(int64_t{2}, ao), valtbl, blocks); }, [&]() { return k0; });
            const auto arg = al_if(al_is_null(k0), [&]() { return al_nth(int64_t{1}, ao); }, [&]() { return al_nth(int64_t{2}, ao); });
            const auto nsc = al_if(((!al_is_null(mc)) && al_truthy(xa_air_lin_ok_p(mc))), [&]() { return (sc * mc); }, [&]() { return nullptr; });
            if ((!al_is_null(nsc)) && al_truthy(xa_air_lin_ok_p(nsc))) {
              return xa_air_lin_eval_stk(
                al_cons(al_list(nsc, arg, dp1), rem),
                c0,
                ts,
                al_fx_add(steps, int64_t{1}),
                subst,
                valtbl,
                blocks,
                lenof
              );
            } else {
              return nullptr;
            }
          }
        }
      }
    }
  }
}

/// Subtract every `(r . c)` of `bts` from `ts`; returns `'bad` on overflow or > 16 terms.
[[nodiscard]] AlVal xa_air_lin_sub_ts(auto bts, auto ts) {
  if (al_is_null(bts) || al_eq(ts, al_sym("bad"))) {
    return ts;
  } else {
    const auto nc = (int64_t{0} - al_tail(al_head(bts)));
    if (al_truthy(xa_air_lin_ok_p(nc))) {
      return xa_air_lin_sub_ts(
        al_tail(bts),
        xa_air_lin_add_term(al_head(al_head(bts)), nc, ts, nullptr)
      );
    } else {
      return al_sym("bad");
    }
  }
}

/// Compute `ea - eb - cshift` as `(c0 . terms)`, or nil on missing operand or budget overflow.
[[nodiscard]] AlVal xa_air_lin_sub(auto ea, auto eb, auto cshift) {
  if (al_is_null(ea) || al_is_null(eb)) {
    return nullptr;
  } else {
    const auto c0 = ((al_head(ea) - al_head(eb)) - cshift);
    const auto ts = al_if(al_truthy(xa_air_lin_ok_p(c0)), [&]() { return xa_air_lin_sub_ts(al_tail(eb), al_tail(ea)); }, [&]() { return al_sym("bad"); });
    if (al_eq(ts, al_sym("bad"))) {
      return nullptr;
    } else {
      return al_cons(c0, ts);
    }
  }
}

/// Partition term alist `ts` into `(pos . neg)` with positive magnitudes on both sides.
// local
[[nodiscard]] AlVal xa_air_lin_split(auto ts, auto pos, auto neg) {
  if (al_is_null(ts)) {
    return al_cons(pos, neg);
  } else if (al_tail(al_head(ts)) > int64_t{0}) {
    return xa_air_lin_split(al_tail(ts), al_cons(al_head(ts), pos), neg);
  } else {
    return xa_air_lin_split(
      al_tail(ts),
      pos,
      al_cons(al_cons(al_head(al_head(ts)), (int64_t{0} - al_tail(al_head(ts)))), neg)
    );
  }
}

/// Record `len(p) >= len(q)` in H2L-local ` lin:` state (capped at 16 peers per key) and mark both roots.
// local
[[nodiscard]] AlVal xa_air_lin_put_ge(auto p, auto q, auto ml) {
  if (al_is_null(p) || al_is_null(q) || al_equal(p, q)) {
    return ml;
  } else {
    const auto k = al_cat(" lin:", q);
    const auto cur = xa_sb_get_val(k, ml);
    const auto ml1 = al_if((al_truthy(xa_air_h2l_bce_mem_p(p, cur)) || (xa_list_len(cur) >= int64_t{16})), [&]() { return ml; }, [&]() { return xa_sb_put(k, al_cons(p, cur), ml); });
    return xa_sb_put(al_cat(" lin?|", p), true, xa_sb_put(al_cat(" lin?|", q), true, ml1));
  }
}

/// Derive `len(p) >= len(q)` (and minimum length transfer) for each `(q . dq)` in `neg` with `dq >= cp` and `c >= 0`.
// local
[[nodiscard]] AlVal xa_air_lin_rec_neg(auto p, auto cp, auto c, auto neg, auto ml) {
  if (al_is_null(neg)) {
    return ml;
  } else {
    const auto it = al_head(neg);
    const auto q = al_head(it);
    const auto dq = al_tail(it);
    const auto ml1 = [&]() -> AlVal {
      if ((dq >= cp) && (!(al_equal(p, q)))) {
        const auto ml0 = xa_air_wproof_lin_put_off(
          p,
          q,
          al_if((cp == int64_t{1}), [&]() { return c; }, [&]() { return int64_t{0}; }),
          xa_air_lin_put_ge(p, q, ml)
        );
        const auto mq = xa_air_h2l_bce_minlen(q, ml0);
        const auto mp = al_if(al_is_null(mq), [&]() { return nullptr; }, [&]() { return (mq + al_fx_div(c, cp)); });
        if ((!al_is_null(mp)) && al_truthy(xa_air_lin_ok_p(mp))) {
          return xa_air_h2l_vs_raise(p, mp, ml0);
        } else {
          return ml0;
        }
      } else {
        return ml;
      }
    }();
    return xa_air_lin_rec_neg(p, cp, c, al_tail(neg), ml1);
  }
}

/// Record bounds from exact inequality `c0 + sum(ci * len(ri)) >= 0`: single positive term and non-negative offset only.
[[nodiscard]] AlVal xa_air_lin_record_ge(auto diff, auto ml) {
  if (al_is_null(diff)) {
    return ml;
  } else {
    const auto c = (int64_t{0} - al_head(diff));
    const auto sp = xa_air_lin_split(al_tail(diff), nullptr, nullptr);
    const auto pos = al_head(sp);
    if ((c < int64_t{0}) || al_is_null(pos) || (!al_is_null(al_tail(pos)))) {
      return ml;
    } else {
      const auto p = al_head(al_head(pos));
      const auto cp = al_tail(al_head(pos));
      const auto minp = al_if((c > int64_t{0}), [&]() { return al_fx_div((c + (cp - int64_t{1})), cp); }, [&]() { return int64_t{0}; });
      const auto ml1 = al_if(((minp > int64_t{0}) && al_truthy(xa_air_lin_ok_p(minp))), [&]() { return xa_air_h2l_vs_raise(p, minp, ml); }, [&]() { return ml; });
      return xa_air_lin_rec_neg(p, cp, c, al_tail(sp), ml1);
    }
  }
}

/// Evaluated pair `(ea . eb)` when `a REL b` is a qualifying exact promoting linear length comparison, else nil.
// local
[[nodiscard]] AlVal xa_air_lin_cmp_pair(auto op, auto a, auto b, auto la, auto lb, auto ka, auto kb, auto subst, auto valtbl, auto blocks, auto lenof) {
  if (!(al_equal(op, "h.num.eq") ||
    al_equal(op, "h.ge") ||
    al_equal(op, "h.gt") ||
    al_equal(op, "h.le") ||
    al_equal(op, "h.lt"))) {
    return nullptr;
  } else if (al_equal(op, "h.num.eq") && (!al_is_null(la)) && (!al_is_null(lb))) {
    return nullptr;
  } else if (((!al_is_null(la)) && (!al_is_null(kb))) ||
    ((!al_is_null(lb)) && (!al_is_null(ka))) ||
    ((!al_is_null(ka)) && (!al_is_null(kb)))) {
    return nullptr;
  } else {
    const auto ea = xa_air_lin_eval_stk(
      al_list(al_list(int64_t{1}, a, int64_t{0})),
      int64_t{0},
      nullptr,
      int64_t{0},
      subst,
      valtbl,
      blocks,
      lenof
    );
    const auto eb = [&]() -> AlVal {
      if (al_is_null(ea)) {
        return nullptr;
      } else {
        return xa_air_lin_eval_stk(
          al_list(al_list(int64_t{1}, b, int64_t{0})),
          int64_t{0},
          nullptr,
          int64_t{0},
          subst,
          valtbl,
          blocks,
          lenof
        );
      }
    }();
    if ((!al_is_null(eb)) && (al_is_pair(al_tail(ea)) || al_is_pair(al_tail(eb)))) {
      return al_cons(ea, eb);
    } else {
      return nullptr;
    }
  }
}

/// Record exact linear length relations on the taken edge of `op` (`ea REL eb` with truth value `truth`).
// local
[[nodiscard]] AlVal xa_air_lin_cmp_fact(auto op, auto rel, auto truth, auto ea, auto eb, auto ml) {
  if (al_equal(op, "h.num.eq")) {
    if (al_truthy(truth)) {
      return xa_air_lin_record_ge(
        xa_air_lin_sub(eb, ea, int64_t{0}),
        xa_air_lin_record_ge(xa_air_lin_sub(ea, eb, int64_t{0}), ml)
      );
    } else {
      return ml;
    }
  } else if ((al_truthy(truth) && al_eq(rel, al_sym("ge"))) ||
    ((!al_truthy(truth)) && al_eq(rel, al_sym("lt")))) {
    return xa_air_lin_record_ge(xa_air_lin_sub(ea, eb, int64_t{0}), ml);
  } else if ((al_truthy(truth) && al_eq(rel, al_sym("gt"))) ||
    ((!al_truthy(truth)) && al_eq(rel, al_sym("le")))) {
    return xa_air_lin_record_ge(xa_air_lin_sub(ea, eb, int64_t{1}), ml);
  } else if ((al_truthy(truth) && al_eq(rel, al_sym("le"))) ||
    ((!al_truthy(truth)) && al_eq(rel, al_sym("gt")))) {
    return xa_air_lin_record_ge(xa_air_lin_sub(eb, ea, int64_t{0}), ml);
  } else if ((al_truthy(truth) && al_eq(rel, al_sym("lt"))) ||
    ((!al_truthy(truth)) && al_eq(rel, al_sym("ge")))) {
    return xa_air_lin_record_ge(xa_air_lin_sub(eb, ea, int64_t{1}), ml);
  } else {
    return ml;
  }
}

/// Bounded BFS over `Q|` and ` lin:`: when `i` is non-nil records into `B|i` (returning `ml`), else tests `targets` hit.
// local
[[nodiscard]] AlVal xa_air_lin_bfs(auto stk, auto i, auto targets, auto ml, auto seen, auto steps) {
  if (al_is_null(stk) || (steps <= int64_t{0})) {
    if (al_is_null(i)) {
      return nullptr;
    } else {
      return ml;
    }
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_truthy(xa_sb_has_p(x, seen))) {
      return xa_air_lin_bfs(rem, i, targets, ml, seen, steps);
    } else if (al_is_null(i) && al_truthy(xa_air_h2l_bce_mem_p(x, targets))) {
      return true;
    } else {
      const auto cur = al_if(al_is_null(i), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat("B|", i), ml); });
      const auto ml1 = [&]() -> AlVal {
        if (al_is_null(i) ||
          al_truthy(xa_air_h2l_bce_mem_p(x, cur)) ||
          (xa_list_len(cur) >= int64_t{32})) {
          return ml;
        } else {
          return xa_sb_put(al_cat("B|", i), al_cons(x, cur), ml);
        }
      }();
      const auto s1 = xa_append_fast(
        xa_air_h2l_bce_class(x, ml1),
        xa_append_fast(xa_sb_get_val(al_cat(" lin:", x), ml1), rem)
      );
      return xa_air_lin_bfs(
        s1,
        i,
        targets,
        ml1,
        xa_sb_put(x, true, seen),
        al_fx_sub(steps, int64_t{1})
      );
    }
  }
}

/// Propagate `i < len(r)` to every `p` with `len(p) >= len(r) + C` (`C >= 0`) via H2L-local ` lin:` relations.
// local
[[nodiscard]] AlVal xa_air_lin_ub_closure(auto i, auto r, auto ml) {
  if (al_is_null(xa_sb_get_val(al_cat(" lin?|", r), ml)) &&
    al_is_null(xa_sb_get_val(al_cat("Q|", r), ml))) {
    return ml;
  } else {
    return xa_air_lin_bfs(xa_air_h2l_bce_class(r, ml), i, nullptr, ml, AlMap{}, int64_t{32});
  }
}

/// Scan edges `eds` from one predecessor for parameter `j` (`pn`) linear invariance: returns `(ok fwd bargs)`.
// local
[[nodiscard]] AlVal xa_air_lin_induct_args(auto eds, auto j, auto pn, auto pend, auto subst, auto ml, auto fwd, auto bargs) {
  if (al_is_null(eds)) {
    return al_list(true, fwd, bargs);
  } else {
    const auto ed = al_head(eds);
    const auto args = al_tail(ed);
    const auto a = al_if((j < xa_list_len(args)), [&]() { return al_nth(j, args); }, [&]() { return nullptr; });
    if (al_is_null(a) || (!(al_eq(xa_air_v_op_tag(a), al_sym("var"))))) {
      return al_list(nullptr, nullptr, nullptr);
    } else {
      const auto anm = xa_air_v_op_arg1(a);
      if (!al_is_null(pend)) {
        const auto sk = xa_air_h2l_resolve_var(anm, subst, int64_t{0});
        if ((!(al_equal(anm, pn))) &&
          (!(al_is_null(xa_sb_get_val(al_cat(" lin?|", sk), ml)))) &&
          (al_is_null(fwd) || al_equal(fwd, anm))) {
          return xa_air_lin_induct_args(al_tail(eds), j, pn, pend, subst, ml, anm, bargs);
        } else {
          return al_list(nullptr, nullptr, nullptr);
        }
      } else {
        return xa_air_lin_induct_args(
          al_tail(eds),
          j,
          pn,
          pend,
          subst,
          ml,
          fwd,
          al_cons(al_cons(al_head(ed), anm), bargs)
        );
      }
    }
  }
}

/// Collect forward dominating SSA value `fwd` and unwalked back-edge args across all predecessors `preds`.
// local
[[nodiscard]] AlVal xa_air_lin_induct_edges(auto preds, auto j, auto pn, auto bname, auto blocks, auto subst, auto ends, auto ml, auto fwd, auto bargs) {
  if (al_is_null(preds)) {
    return al_list(true, fwd, bargs);
  } else {
    const auto pd = al_head(preds);
    const auto term = xa_air_blk_term(al_vec_ref(blocks, pd));
    const auto eds = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(bname, xa_air_h2l_rec_edge_args(xa_air_term_args(term), pd, AlMap{})); });
    const auto r = al_if(al_is_null(eds), [&]() { return al_list(nullptr, nullptr, nullptr); }, [&]() { return xa_air_lin_induct_args(eds, j, pn, xa_sb_get_val(pd, ends), subst, ml, fwd, bargs); });
    if (al_truthy(al_head(r))) {
      return xa_air_lin_induct_edges(
        al_tail(preds),
        j,
        pn,
        bname,
        blocks,
        subst,
        ends,
        ml,
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r)
      );
    } else {
      return al_list(nullptr, nullptr, nullptr);
    }
  }
}

/// Verify every back-edge arg is the exact raw SSA name `pn` or `fwd` (no alias equivalence); returns `(ok . obls)`.
// local
[[nodiscard]] AlVal xa_air_lin_induct_backs(auto bargs, auto pn, auto fwd, auto src, auto acc) {
  if (al_is_null(bargs)) {
    return al_cons(true, acc);
  } else if (al_equal(al_tail(al_head(bargs)), pn) || al_equal(al_tail(al_head(bargs)), fwd)) {
    return xa_air_lin_induct_backs(
      al_tail(bargs),
      pn,
      fwd,
      src,
      al_cons(al_list(al_sym("lin"), al_head(al_head(bargs)), pn, src, fwd, al_tail(al_head(bargs))), acc)
    );
  } else {
    return al_cons(nullptr, nullptr);
  }
}

/// Carry H2L-local linear relations onto block parameter `pn` only when every back edge passes the exact unchanged SSA value.
// local
[[nodiscard]] AlVal xa_air_lin_induct_param(auto preds, auto j, auto pn, auto bname, auto blocks, auto subst, auto ends, auto ml, auto obl) {
  const auto r = xa_air_lin_induct_edges(preds, j, pn, bname, blocks, subst, ends, ml, nullptr, nullptr);
  const auto fwd = al_nth(int64_t{1}, r);
  if (al_is_null(al_head(r)) || al_is_null(fwd)) {
    return al_cons(ml, obl);
  } else {
    const auto src = xa_air_h2l_resolve_var(fwd, subst, int64_t{0});
    const auto br = xa_air_lin_induct_backs(al_nth(int64_t{2}, r), pn, fwd, src, nullptr);
    if (al_is_null(al_head(br))) {
      return al_cons(ml, obl);
    } else {
      return al_cons(xa_air_lin_put_ge(src, pn, xa_air_lin_put_ge(pn, src, ml)), xa_append_fast(al_tail(br), obl));
    }
  }
}

/// Seed the relational facts that block parameters `ps` import from the `-O2` inter-procedural analysis
/// (`xa-o2-bce-*`, attached by `xa-air-l-bce-apply`): `(range LO HI)` with `LO >= 0` gives `Z|p`, `(len-is K)` the exact
/// length `K` (any kind, as a polymorphic `len` would return it), and parameters sharing one `(len-class ID)` merge into
/// one equal-length class; a certified `(cert FACT)` (xa-air-wproof-gate) seeds its relation. `cls` accumulates `(ID . first-param)`.
[[nodiscard]] AlVal xa_air_h2l_bce_param_facts(auto ps, auto cls, auto ml) {
  if (al_is_null(ps)) {
    return ml;
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto r = al_if(al_is_str(pn), [&]() { return xa_air_h2l_bce_param_fact_list(xa_air_v_param_facts(p), pn, cls, ml); }, [&]() { return al_cons(cls, ml); });
    return xa_air_h2l_bce_param_facts(al_tail(ps), al_head(r), al_tail(r));
  }
}

/// Facts of one parameter `pn` (see `xa-air-h2l-bce-param-facts`). Returns `(cls . ml)`.
[[nodiscard]] AlVal xa_air_h2l_bce_param_fact_list(auto fs, auto pn, auto cls, auto ml) {
  if (al_is_null(fs)) {
    return al_cons(cls, ml);
  } else {
    const auto f = al_head(fs);
    const auto hd = al_if(al_is_pair(f), [&]() { return al_str(al_head(f)); }, [&]() { return ""; });
    const auto n = al_if(al_is_pair(f), [&]() { return xa_list_len(f); }, [&]() { return int64_t{0}; });
    if (al_equal(hd, "range") &&
      (n == int64_t{3}) &&
      al_is_int(al_nth(int64_t{1}, f)) &&
      (al_nth(int64_t{1}, f) >= int64_t{0})) {
      return xa_air_h2l_bce_param_fact_list(al_tail(fs), pn, cls, xa_air_h2l_bce_add_ge0(pn, ml));
    } else if (al_equal(hd, "len-is") &&
      (n == int64_t{2}) &&
      al_is_int(al_nth(int64_t{1}, f)) &&
      (al_nth(int64_t{1}, f) >= int64_t{0})) {
      return xa_air_h2l_bce_param_fact_list(
        al_tail(fs),
        pn,
        cls,
        xa_air_h2l_vs_set_exact(
          pn,
          "gen",
          al_nth(int64_t{1}, f),
          xa_air_h2l_vs_raise(pn, al_nth(int64_t{1}, f), ml)
        )
      );
    } else if (al_equal(hd, "cert") && (n == int64_t{2})) {
      return xa_air_h2l_bce_param_fact_list(
        al_tail(fs),
        pn,
        cls,
        xa_air_wproof_seed_cert(pn, al_nth(int64_t{1}, f), ml)
      );
    } else if (al_equal(hd, "len-class") && (n == int64_t{2})) {
      const auto id = al_str(al_nth(int64_t{1}, f));
      const auto hit = xa_sb_get_val(id, cls);
      if (al_is_null(hit)) {
        return xa_air_h2l_bce_param_fact_list(al_tail(fs), pn, xa_sb_put(id, pn, cls), ml);
      } else {
        return xa_air_h2l_bce_param_fact_list(al_tail(fs), pn, cls, xa_air_h2l_bce_eqlen(hit, pn, ml));
      }
    } else {
      return xa_air_h2l_bce_param_fact_list(al_tail(fs), pn, cls, ml);
    }
  }
}

/// Exact length a length read verifying kind tag `kt` of `root` may fold to: any family's exact fact for a polymorphic
/// `len`; for a typed family, a fact under that family, or any family's fact when the read's operand is already proven
/// to be of that family (by an `h.refine` kind fact or a parameter kind fact), so folding drops no check that could
/// fail. Nil when nothing applies.
[[nodiscard]] AlVal xa_air_h2l_bce_len_exact(auto kt, auto root, auto ins, auto valtbl, auto blocks, auto ml) {
  if (al_equal(kt, "gen")) {
    return xa_air_h2l_vs_exact_any_kind(root, ml);
  } else if (!(al_is_null(xa_air_h2l_vs_exact_get(root, kt, ml)))) {
    return xa_air_h2l_vs_exact_get(root, kt, ml);
  } else if (al_truthy(xa_air_h2l_bce_kind_proven_p(xa_air_h2l_bce_kt_kind(kt), ins, valtbl, blocks))) {
    return xa_air_h2l_vs_exact_any_kind(root, ml);
  } else {
    return nullptr;
  }
}

/// Packed vector kind a typed length tag verifies, else nil (the plain-vector tag spans several subtags).
[[nodiscard]] AlVal xa_air_h2l_bce_kt_kind(auto kt) {
  if (al_equal(kt, "f64v")) {
    return "f64-vec";
  } else if (al_equal(kt, "i64v")) {
    return "i64-vec";
  } else if (al_equal(kt, "f32v")) {
    return "f32-vec";
  } else if (al_equal(kt, "i32v")) {
    return "i32-vec";
  } else if (al_equal(kt, "u8v")) {
    return "u8-vec";
  } else {
    return nullptr;
  }
}

/// True when the operand of length routine call `ins` carries kind `k`: a parameter or value fact, or an `h.refine` of
/// that kind defining it.
[[nodiscard]] AlVal xa_air_h2l_bce_kind_proven_p(auto k, auto ins, auto valtbl, auto blocks) {
  const auto args = xa_air_inst_args(ins);
  const auto op = al_if((al_is_str(k) && (xa_list_len(args) == int64_t{2})), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
  const auto vn = al_if(((!al_is_null(op)) && al_eq(xa_air_v_op_tag(op), al_sym("var"))), [&]() { return xa_air_v_op_arg1(op); }, [&]() { return nullptr; });
  const auto kf = al_list("kind", k);
  if (al_is_null(vn)) {
    return nullptr;
  } else if (al_truthy(xa_air_h2l_bce_mem_fact_p(kf, xa_air_v_val_facts(vn, valtbl)))) {
    return true;
  } else {
    const auto d = xa_air_h2l_vs_def_inst(vn, valtbl, blocks);
    return al_and(
      (!al_is_null(d)),
      [&]() -> AlVal {
        return al_and(
          al_equal(al_str(xa_air_inst_op(d)), "h.refine"),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto ra = xa_air_inst_args(d);
              return ((xa_list_len(ra) == int64_t{2}) &&
                al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ra)), al_sym("imm-fact")) &&
                al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, ra)), kf));
            }();
          }
        );
      }
    );
  }
}

/// Member test of a fact in a fact list (`equal`).
[[nodiscard]] AlVal xa_air_h2l_bce_mem_fact_p(auto f, auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_equal(al_head(fs), f)) {
    return true;
  } else {
    return xa_air_h2l_bce_mem_fact_p(f, al_tail(fs));
  }
}

/// Add every key of `bad` to the name set `deny`.
[[nodiscard]] AlVal xa_air_h2l_bce_deny_add(auto ks, auto deny) {
  if (al_is_null(ks)) {
    return deny;
  } else {
    return xa_air_h2l_bce_deny_add(al_tail(ks), xa_sb_put(al_head(ks), true, deny));
  }
}

/// True when block `x`, which `d` (the immediate dominator of `b`) dominates, is dominated by `b`: `b` then lies on the
/// `idom` chain from `x` below `d`, so the walk stops at `d` instead of climbing to the entry (bounded by `n` steps).
[[nodiscard]] AlVal xa_air_h2l_vs_dom_below_p(auto x, auto b, auto d, auto idom, auto n) {
  if (x == b) {
    return true;
  } else if ((x == d) || (n <= int64_t{0})) {
    return nullptr;
  } else {
    const auto i = xa_sb_get_val(x, idom);
    if (al_is_null(i)) {
      return nullptr;
    } else {
      return xa_air_h2l_vs_dom_below_p(i, b, d, idom, al_fx_sub(n, int64_t{1}));
    }
  }
}

/// True when the predecessor list `ps` of block `b` is one edge from its immediate dominator `d` plus back edges from
/// blocks `b` dominates. Every path into `b` then crosses that edge first, and back edges change no value defined
/// before `b`, so the edge's facts (about such values) hold throughout `b`, as for a single-predecessor block. `d`
/// dominates every predecessor, so each dominance walk ends at `d` (`xa-air-h2l-vs-dom-below-p`), never at the entry.
[[nodiscard]] AlVal xa_air_h2l_vs_fwd_edge_p(auto ps, auto d, auto b, auto idom, auto seen_d) {
  if (al_is_null(ps)) {
    return seen_d;
  } else if (al_head(ps) == d) {
    if (al_truthy(seen_d)) {
      return nullptr;
    } else {
      return xa_air_h2l_vs_fwd_edge_p(al_tail(ps), d, b, idom, true);
    }
  } else if (al_truthy(xa_air_h2l_vs_dom_below_p(al_head(ps), b, d, idom, int64_t{100000}))) {
    return xa_air_h2l_vs_fwd_edge_p(al_tail(ps), d, b, idom, seen_d);
  } else {
    return nullptr;
  }
}

/// Seed `(ml . plain)` at block 0 from certified `wproof-body` twin `shape` facts (`tag5` + `sub:104`, and `w:3:i:K` count),
/// so folding plain-struct guards never causes H2L to re-emit subtag or bounds traps in the guard-free twin.
// local
[[nodiscard]] AlVal xa_air_h2l_vs_twin_seed(auto efs, auto ps, auto ml, auto plain) {
  if (al_is_null(efs)) {
    return al_cons(ml, plain);
  } else {
    const auto ef = al_head(efs);
    const auto idx = al_if(al_is_pair(ef), [&]() { return al_head(ef); }, [&]() { return int64_t{-1}; });
    const auto cn = al_if(al_is_pair(ef), [&]() { return al_tail(ef); }, [&]() { return nullptr; });
    const auto p = al_if((al_is_int(idx) && (idx >= int64_t{0}) && (idx < xa_list_len(ps))), [&]() { return al_nth(idx, ps); }, [&]() { return nullptr; });
    const auto pn = al_if(al_is_null(p), [&]() { return nullptr; }, [&]() { return xa_air_v_param_name(p); });
    const auto as = al_if((al_is_str(pn) && al_truthy(xa_air_wproof_shape_p(cn))), [&]() { return al_tail(al_tail(cn)); }, [&]() { return nullptr; });
    const auto is_p104 = al_and(
      al_is_pair(as),
      [&]() -> AlVal {
        return al_and(
          xa_air_wproof_atom_mem_p("tag5", as),
          [&]() -> AlVal {
            return xa_air_wproof_atom_mem_p("sub:104", as);
          }
        );
      }
    );
    const auto k = al_if(al_truthy(is_p104), [&]() { return xa_air_wproof_vec_count(as); }, [&]() { return nullptr; });
    return xa_air_h2l_vs_twin_seed(
      al_tail(efs),
      ps,
      al_if(al_is_null(k), [&]() { return ml; }, [&]() { return xa_air_h2l_vs_set_exact(pn, "vec", k, xa_air_h2l_vs_raise(pn, k, ml)); }),
      al_if(al_truthy(is_p104), [&]() { return xa_sb_put(pn, true, plain); }, [&]() { return plain; })
    );
  }
}

/// Walk the reachable blocks in reverse postorder, starting each from the facts at the end of its immediate dominator
/// plus its single-predecessor edge facts and its loop-header induction facts (entry seeds any certified twin shape).
/// Returns `(acc obligations ends)`.
[[nodiscard]] AlVal xa_air_h2l_vs_walk(auto rpo, auto blocks, auto idom, auto preds_m, auto subst, auto valtbl, auto data_map, auto cse_ok, auto ends, auto acc, auto deny, auto obl, auto tw_seed) {
  if (al_is_null(rpo)) {
    return al_list(acc, obl, ends);
  } else {
    const auto b = al_head(rpo);
    const auto d = al_if((b == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(b, idom); });
    const auto base = al_if(al_is_null(d), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(d, ends); });
    const auto avail0 = al_if(al_is_null(base), [&]() { return AlMap{}; }, [&]() { return al_nth(int64_t{0}, base); });
    const auto ml0 = [&]() -> AlVal {
      if (!al_is_null(base)) {
        return al_nth(int64_t{1}, base);
      } else if ((b == int64_t{0}) && (!al_is_null(tw_seed))) {
        return al_head(tw_seed);
      } else {
        return AlMap{};
      }
    }();
    const auto plain0 = [&]() -> AlVal {
      if (!al_is_null(base)) {
        return al_nth(int64_t{2}, base);
      } else if ((b == int64_t{0}) && (!al_is_null(tw_seed))) {
        return al_tail(tw_seed);
      } else {
        return AlMap{};
      }
    }();
    const auto ps = al_if(al_is_null(base), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(b, preds_m); });
    const auto single_p = al_and(
      al_is_pair(ps),
      [&]() -> AlVal {
        return xa_air_h2l_vs_fwd_edge_p(ps, d, b, idom, nullptr);
      }
    );
    const auto ml1 = al_if(al_truthy(single_p), [&]() { return xa_air_h2l_vs_edge_fact(d, b, blocks, subst, valtbl, al_at_c<2>(acc), ml0); }, [&]() { return ml0; });
    const auto mlp = xa_air_h2l_bce_param_facts(xa_air_blk_params(al_vec_ref(blocks, b)), nullptr, ml1);
    const auto ir = al_if((b == int64_t{0}), [&]() { return al_cons(mlp, obl); }, [&]() { return xa_air_h2l_bce_induct(b, blocks, preds_m, subst, valtbl, ends, deny, mlp, obl); });
    const auto plain1 = al_if(al_truthy(single_p), [&]() { return xa_air_h2l_vs_edge_plain(d, b, blocks, subst, valtbl, plain0); }, [&]() { return plain0; });
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto r = xa_air_h2l_vs_insts(
      insts,
      int64_t{0},
      al_len(insts),
      subst,
      valtbl,
      blocks,
      data_map,
      cse_ok,
      avail0,
      al_head(ir),
      plain1,
      AlMap{},
      acc
    );
    return xa_air_h2l_vs_walk(
      al_tail(rpo),
      blocks,
      idom,
      preds_m,
      subst,
      valtbl,
      data_map,
      cse_ok,
      xa_sb_put(b, al_head(r), ends),
      al_tail(r),
      deny,
      al_tail(ir),
      tw_seed
    );
  }
}

/// Walk until every loop-header induction assumption is discharged: a round whose obligations fail reruns with the
/// failing parameters denied, and after 8 rounds induction is switched off altogether. Returns the walk's `acc`.
[[nodiscard]] AlVal xa_air_h2l_vs_fix_walk(auto rpo, auto blocks, auto idom, auto preds_m, auto subst, auto valtbl, auto data_map, auto cse_ok, auto deny, auto round, auto tw_seed) {
  const auto w = xa_air_h2l_vs_walk(
    rpo,
    blocks,
    idom,
    preds_m,
    subst,
    valtbl,
    data_map,
    cse_ok,
    AlMap{},
    std::vector<AlVal>{AlMap{}, AlMap{}, AlMap{}, AlMap{}, AlMap{}, AlMap{}, AlMap{}},
    deny,
    nullptr,
    tw_seed
  );
  const auto bad = [&]() -> AlVal {
    if (al_is_null(al_nth(int64_t{1}, w))) {
      return AlMap{};
    } else {
      return xa_air_h2l_bce_obl_fail(
        al_nth(int64_t{1}, w),
        subst,
        valtbl,
        blocks,
        al_nth(int64_t{2}, w),
        AlMap{}
      );
    }
  }();
  if (al_len(bad) == int64_t{0}) {
    return al_head(w);
  } else if (round >= int64_t{8}) {
    return xa_air_h2l_vs_fix_walk(
      rpo,
      blocks,
      idom,
      preds_m,
      subst,
      valtbl,
      data_map,
      cse_ok,
      true,
      round,
      tw_seed
    );
  } else {
    return xa_air_h2l_vs_fix_walk(
      rpo,
      blocks,
      idom,
      preds_m,
      subst,
      valtbl,
      data_map,
      cse_ok,
      xa_air_h2l_bce_deny_add(al_map_keys(bad), deny),
      al_fx_add(round, int64_t{1}),
      tw_seed
    );
  }
}

/// Vector shape facts of a region-free AIR-H function: `(cse . vs)` where `cse` maps each skipped read's result to the
/// reused one (merged into the substitution map) and `vs` is the 9-slot H->L state vector
/// `(vec skip inb hdr-cur hdr-ends idom cmpk edge-hdrs fuse plain-insts)`; nil when the function has no vector reads.
[[nodiscard]] AlVal xa_air_h2l_vs_analyze(auto fn, auto subst, auto valtbl, auto data_map, auto cls) {
  if (al_eq(cls, al_sym("none"))) {
    return nullptr;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto cr = xa_air_opt_blks_pri(blocks, xa_air_fn_blkidx(fn));
    const auto preds_m = al_nth(int64_t{0}, cr);
    const auto idom = al_nth(int64_t{2}, cr);
    const auto tw_efs = xa_air_wproof_twin_facts(fn);
    const auto tw_seed = al_if(al_is_null(tw_efs), [&]() { return nullptr; }, [&]() { return xa_air_h2l_vs_twin_seed(tw_efs, xa_air_fn_params(fn), AlMap{}, AlMap{}); });
    const auto vsubst = [&]() -> AlVal {
      if (al_is_null(tw_seed)) {
        return subst;
      } else {
        return xa_air_wproof_param_alias(
          blocks,
          int64_t{1},
          al_len(blocks),
          xa_air_wproof_l_edges(blocks, int64_t{0}, al_len(blocks), AlMap{}),
          subst
        );
      }
    }();
    const auto acc = xa_air_h2l_vs_fix_walk(
      al_nth(int64_t{1}, cr),
      blocks,
      idom,
      preds_m,
      vsubst,
      valtbl,
      data_map,
      al_eq(cls, al_sym("ok")),
      AlMap{},
      int64_t{0},
      tw_seed
    );
    const auto cse = al_at_c<0>(acc);
    return al_cons(cse, std::vector<AlVal>{
      cse,
      al_at_c<1>(acc),
      AlMap{},
      AlMap{},
      idom,
      al_at_c<3>(acc),
      AlMap{},
      AlMap{},
      al_at_c<4>(acc),
      al_at_c<5>(acc),
      al_at_c<6>(acc),
    });
  }
}

/// True when vector read `dst` operates on a value proven to be a plain subtag-104 boxed vector.
[[nodiscard]] AlVal xa_air_h2l_vs_plain_p(auto dst, auto st) {
  const auto vs = xa_air_h2l_st_vs(st);
  return al_and(
    (!al_is_null(vs)),
    [&]() -> AlVal {
      return al_and((!al_is_null(dst)), [&]() -> AlVal { return xa_sb_has_p(dst, al_at_c<8>(vs)); });
    }
  );
}

/// Published header subtag of vector root `v-op` visible in the current block, or nil.
[[nodiscard]] AlVal xa_air_h2l_vs_hdr_get(auto v_op, auto st) {
  const auto vs = xa_air_h2l_st_vs(st);
  if (al_is_null(vs) || (!(al_eq(xa_air_v_op_tag(v_op), al_sym("var"))))) {
    return nullptr;
  } else {
    return xa_sb_get_val(xa_air_v_op_arg1(v_op), al_at_c<2>(vs));
  }
}

/// Header subtag of known vector `v-op`: the published subtag, else a fresh header load and mask whose subtag is
/// published for the reads this one dominates (only the masked subtag, so the full header word never stays live
/// across later safepoints). Returns `(sub . st)`.
[[nodiscard]] AlVal xa_air_h2l_vs_hdr(auto v_op, auto st) {
  const auto hit = xa_air_h2l_vs_hdr_get(v_op, st);
  if (!al_is_null(hit)) {
    return al_cons(hit, st);
  } else {
    const auto hdrr = xa_air_h2l_emit_fresh(
      "i64",
      "l.load",
      al_list(al_list(al_sym("imm-type"), "i64"), v_op, al_list(al_sym("imm-i"), int64_t{-5})),
      st
    );
    const auto subr = xa_air_h2l_emit_fresh(
      "i64",
      "l.and",
      al_list(al_list(al_sym("var"), al_head(hdrr)), al_list(al_sym("imm-i"), int64_t{248})),
      al_tail(hdrr)
    );
    const auto vs = xa_air_h2l_st_vs(al_tail(subr));
    return al_cons(al_head(subr), [&]() -> AlVal {
      if (al_is_null(vs) || (!(al_eq(xa_air_v_op_tag(v_op), al_sym("var"))))) {
        return al_tail(subr);
      } else {
        return xa_air_h2l_st_set_vs(
          al_tail(subr),
          xa_air_h2l_vs_with(
            vs,
            int64_t{2},
            xa_sb_put(xa_air_v_op_arg1(v_op), al_head(subr), al_at_c<2>(vs))
          )
        );
      }
    }());
  }
}

/// Exact constant length a dominating fact proved for the vector whose length read produced `dst`, else nil:
/// the length folds to that constant instead of reloading the header count.
[[nodiscard]] AlVal xa_air_h2l_vs_len_known(auto dst, auto st) {
  const auto vs = xa_air_h2l_st_vs(st);
  if (al_is_null(vs) || al_is_null(dst)) {
    return nullptr;
  } else {
    return xa_sb_get_val(dst, al_at_c<9>(vs));
  }
}

/// Non-negative index a negative constant index normalized to (`E + k` for a value of proven exact length
/// `E`), else nil: the read lowers as that constant index, with no runtime index resolution.
[[nodiscard]] AlVal xa_air_h2l_vs_negk(auto dst, auto st) {
  const auto vs = xa_air_h2l_st_vs(st);
  if (al_is_null(vs) || al_is_null(dst)) {
    return nullptr;
  } else {
    return xa_sb_get_val(dst, al_at_c<10>(vs));
  }
}

/// True when element read `dst` was proven in bounds of the plain-vector length.
[[nodiscard]] AlVal xa_air_h2l_vs_inb_p(auto dst, auto st) {
  const auto vs = xa_air_h2l_st_vs(st);
  return al_and(
    (!al_is_null(vs)),
    [&]() -> AlVal {
      return al_and((!al_is_null(dst)), [&]() -> AlVal { return xa_sb_has_p(dst, al_at_c<1>(vs)); });
    }
  );
}

/// Start lowering block `b`: the published headers are those at the end of its immediate dominator when that block
/// was already lowered (blocks lower in index order), else none; plus the subtag a fused vector test published for its
/// true edge into `b` (`xa-air-h2l-emit-is-br`).
[[nodiscard]] AlVal xa_air_h2l_vs_enter(auto b, auto st) {
  const auto vs = xa_air_h2l_st_vs(st);
  if (al_is_null(vs)) {
    return st;
  } else {
    const auto d = al_if((b == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(b, al_at_c<4>(vs)); });
    const auto cur0 = al_if(al_is_null(d), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(d, al_at_c<3>(vs)); });
    const auto cur1 = al_if(al_is_null(cur0), [&]() { return AlMap{}; }, [&]() { return cur0; });
    const auto eh = xa_sb_get_val(b, al_at_c<6>(vs));
    return xa_air_h2l_st_set_vs(
      st,
      xa_air_h2l_vs_with(
        vs,
        int64_t{2},
        al_if(al_is_null(eh), [&]() { return cur1; }, [&]() { return xa_sb_put(al_head(eh), al_tail(eh), cur1); })
      )
    );
  }
}

/// Blocks whose `br` terminator only tests the vector-family `h.is` the block computes last: block index ->
/// `(cvar x-op subtags t-name f-name t-idx src)`. The test result has no other use, neither target takes arguments, and the
/// true target has no other predecessor (nor an instruction operand naming it), so the subtag the fused test loads
/// dominates that target (`xa-air-h2l-emit-is-br`).
[[nodiscard]] AlVal xa_air_h2l_fuse_blocks(auto blocks, auto nb, auto blkidx, auto emap, auto irefs) {
  const auto cands = xa_air_h2l_fuse_cands(blocks, int64_t{0}, nb, blkidx, emap, irefs, AlMap{});
  if (al_len(cands) == int64_t{0}) {
    return cands;
  } else {
    const auto ks = al_map_keys(cands);
    const auto uses = xa_air_h2l_fuse_uses(
      blocks,
      int64_t{0},
      nb,
      xa_air_h2l_fuse_cvars(ks, cands, AlMap{}),
      AlMap{}
    );
    return xa_air_h2l_fuse_keep(ks, cands, uses, AlMap{});
  }
}

/// Collect `xa-air-h2l-fuse-cand` entries of blocks `b..nb-1` into `acc`.
[[nodiscard]] AlVal xa_air_h2l_fuse_cands(auto blocks, auto b, auto nb, auto blkidx, auto emap, auto irefs, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto c = xa_air_h2l_fuse_cand(al_vec_ref(blocks, b), blkidx, emap, irefs);
    return xa_air_h2l_fuse_cands(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      emap,
      irefs,
      al_if(al_is_null(c), [&]() { return acc; }, [&]() { return xa_sb_put(b, c, acc); })
    );
  }
}

/// Fusion entry of one block (see `xa-air-h2l-fuse-blocks`; the single-use check comes later), else nil.
[[nodiscard]] AlVal xa_air_h2l_fuse_cand(auto blk, auto blkidx, auto emap, auto irefs) {
  const auto term = xa_air_blk_term(blk);
  const auto insts = xa_air_blk_insts(blk);
  const auto n = al_len(insts);
  const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  if (al_is_null(term) ||
    (n == int64_t{0}) ||
    (!(al_equal(al_str(xa_air_term_op(term)), "br"))) ||
    (!(xa_list_len(targs) == int64_t{3}))) {
    return nullptr;
  } else {
    const auto cop = al_nth(int64_t{0}, targs);
    const auto tref = al_nth(int64_t{1}, targs);
    const auto fref = al_nth(int64_t{2}, targs);
    const auto ins = al_vec_ref(insts, al_fx_sub(n, int64_t{1}));
    const auto dsts = xa_air_inst_dsts(ins);
    const auto iargs = xa_air_inst_args(ins);
    const auto kd = [&]() -> AlVal {
      if ((xa_list_len(iargs) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, iargs)), al_sym("imm-kind"))) {
        return al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, iargs)));
      } else {
        return nullptr;
      }
    }();
    if (al_eq(xa_air_v_op_tag(cop), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(tref), al_sym("blk-ref")) &&
      al_eq(xa_air_v_op_tag(fref), al_sym("blk-ref")) &&
      al_is_null(al_nth(int64_t{2}, tref)) &&
      al_is_null(al_nth(int64_t{2}, fref)) &&
      (!(al_equal(al_nth(int64_t{1}, tref), al_nth(int64_t{1}, fref)))) &&
      al_is_pair(dsts) &&
      al_is_null(al_tail(dsts)) &&
      al_equal(al_head(al_head(dsts)), xa_air_v_op_arg1(cop)) &&
      al_equal(al_str(xa_air_inst_op(ins)), "h.is") &&
      (!al_is_null(kd)) &&
      al_truthy(xa_air_h2l_mp_vec_fam_p(kd)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, iargs)), al_sym("var")) &&
      al_truthy([&]() -> AlVal {
        const auto edges = al_get(emap, al_nth(int64_t{1}, tref));
        return (al_is_pair(edges) && al_is_null(al_tail(edges)));
      }()) &&
      al_is_null(xa_sb_get_val(al_nth(int64_t{1}, tref), irefs)) &&
      al_truthy(xa_sb_has_p(al_nth(int64_t{1}, tref), blkidx))) {
      return al_list(
        xa_air_v_op_arg1(cop),
        al_nth(int64_t{1}, iargs),
        al_tail(xa_air_h2l_kind_spec(kd)),
        al_nth(int64_t{1}, tref),
        al_nth(int64_t{1}, fref),
        xa_sb_get_val(al_nth(int64_t{1}, tref), blkidx),
        xa_air_inst_src(ins)
      );
    } else {
      return nullptr;
    }
  }
}

/// Set of the candidates' test result names.
[[nodiscard]] AlVal xa_air_h2l_fuse_cvars(auto ks, auto cands, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_air_h2l_fuse_cvars(
      al_tail(ks),
      cands,
      xa_sb_put(al_head(xa_sb_get_val(al_head(ks), cands)), true, acc)
    );
  }
}

/// Count the operand uses of the names in `cset` across every instruction and terminator of blocks `b..nb-1`.
[[nodiscard]] AlVal xa_air_h2l_fuse_uses(auto blocks, auto b, auto nb, auto cset, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    const auto a1 = xa_air_h2l_fuse_uses_insts(insts, int64_t{0}, al_len(insts), cset, acc);
    return xa_air_h2l_fuse_uses(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      cset,
      al_if(al_is_null(term), [&]() { return a1; }, [&]() { return xa_air_h2l_fuse_count_ops(xa_air_term_args(term), cset, a1); })
    );
  }
}

/// Count candidate uses in the operands of instructions `i..n-1`.
[[nodiscard]] AlVal xa_air_h2l_fuse_uses_insts(auto insts, auto i, auto n, auto cset, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_h2l_fuse_uses_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      cset,
      xa_air_h2l_fuse_count_ops(xa_air_inst_args(al_vec_ref(insts, i)), cset, acc)
    );
  }
}

/// Count candidate `var` operands, including those inside `blk-ref` argument lists and `sw-arm` groups.
[[nodiscard]] AlVal xa_air_h2l_fuse_count_ops(auto ops, auto cset, auto acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto o = al_head(ops);
    if (!al_is_pair(o)) {
      return xa_air_h2l_fuse_count_ops(al_tail(ops), cset, acc);
    } else if (al_eq(al_head(o), al_sym("var"))) {
      const auto nm = al_nth(int64_t{1}, o);
      return xa_air_h2l_fuse_count_ops(
        al_tail(ops),
        cset,
        [&]() -> AlVal {
          if (al_truthy(xa_sb_has_p(nm, cset))) {
            return xa_sb_put(
              nm,
              al_fx_add(int64_t{1}, al_if(al_truthy(xa_sb_has_p(nm, acc)), [&]() { return xa_sb_get_val(nm, acc); }, [&]() { return int64_t{0}; })),
              acc
            );
          } else {
            return acc;
          }
        }()
      );
    } else if (al_eq(al_head(o), al_sym("blk-ref"))) {
      return xa_air_h2l_fuse_count_ops(
        xa_append_fast(al_nth(int64_t{2}, o), al_tail(ops)),
        cset,
        acc
      );
    } else if (al_eq(al_head(o), al_sym("sw-arm"))) {
      return xa_air_h2l_fuse_count_ops(al_cons(al_nth(int64_t{2}, o), al_tail(ops)), cset, acc);
    } else {
      return xa_air_h2l_fuse_count_ops(al_tail(ops), cset, acc);
    }
  }
}

/// Keep the candidates whose test result is used exactly once (by their own `br`).
[[nodiscard]] AlVal xa_air_h2l_fuse_keep(auto ks, auto cands, auto uses, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto c = xa_sb_get_val(al_head(ks), cands);
    return xa_air_h2l_fuse_keep(
      al_tail(ks),
      cands,
      uses,
      al_if(al_equal(xa_sb_get_val(al_head(c), uses), int64_t{1}), [&]() { return xa_sb_put(al_head(ks), c, acc); }, [&]() { return acc; })
    );
  }
}

/// Lower a fused vector-family test and `br` (`xa-air-h2l-fuse-blocks` entry `fz`) into tag-5 and header-subtag
/// branches straight to the targets, publishing the loaded subtag for the true target, whose only predecessor this
/// test is: its first vector read reuses the subtag instead of reloading the header.
[[nodiscard]] AlVal xa_air_h2l_emit_is_br(auto fz, auto st) {
  const auto x_op = xa_air_h2l_subst_op(al_nth(int64_t{1}, fz), xa_air_h2l_st_subst(st));
  const auto subtags = al_nth(int64_t{2}, fz);
  const auto tblk = al_nth(int64_t{3}, fz);
  const auto fblk = al_nth(int64_t{4}, fz);
  const auto src = al_nth(int64_t{6}, fz);
  const auto st0 = xa_air_h2l_st_set_src(st, src);
  const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(x_op), st0);
  const auto tr = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{7})),
    al_tail(wr)
  );
  const auto t5r = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(tr)), al_list(al_sym("imm-i"), int64_t{5})),
    al_tail(tr)
  );
  const auto brh = xa_air_h2l_fresh_blk(al_tail(t5r));
  const auto hblk = al_head(brh);
  const auto st1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(brh);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(t5r), hblk, nullptr, fblk, nullptr, src),
      _x_th_1
    );
    return xa_air_h2l_open_blk(hblk, nullptr, nullptr, _x_th_2);
  }();
  const auto hr = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i64"), x_op, al_list(al_sym("imm-i"), int64_t{-5})),
    st1
  );
  const auto sr = xa_air_h2l_emit_fresh(
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), al_head(hr)), al_list(al_sym("imm-i"), int64_t{248})),
    al_tail(hr)
  );
  const auto st2 = xa_air_h2l_emit_subtag_br(al_head(sr), subtags, tblk, fblk, src, al_tail(sr));
  const auto vs = xa_air_h2l_st_vs(st2);
  if (al_is_null(vs) || (!(al_eq(xa_air_v_op_tag(x_op), al_sym("var"))))) {
    return st2;
  } else {
    return xa_air_h2l_st_set_vs(
      st2,
      xa_air_h2l_vs_with(
        vs,
        int64_t{6},
        xa_sb_put(
          al_nth(int64_t{5}, fz),
          al_cons(xa_air_v_op_arg1(x_op), al_head(sr)),
          al_at_c<6>(vs)
        )
      )
    );
  }
}

/// Branch on masked subtag `subv`: each listed subtag jumps to `tblk`, and a mismatch of the last one to `fblk`.
[[nodiscard]] AlVal xa_air_h2l_emit_subtag_br(auto subv, auto subtags, auto tblk, auto fblk, auto src, auto st) {
  const auto cr = xa_air_h2l_emit_fresh(
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), subv), al_list(al_sym("imm-i"), al_head(subtags))),
    st
  );
  if (al_is_null(al_tail(subtags))) {
    return xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(cr), tblk, nullptr, fblk, nullptr, src),
      al_tail(cr)
    );
  } else {
    const auto brn = xa_air_h2l_fresh_blk(al_tail(cr));
    [[maybe_unused]] const auto _x_th_1 = al_tail(brn);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(cr), tblk, nullptr, al_head(brn), nullptr, src),
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_air_h2l_open_blk(al_head(brn), nullptr, nullptr, _x_th_2);
    return xa_air_h2l_emit_subtag_br(subv, al_tail(subtags), tblk, fblk, src, _x_th_3);
  }
}

/// Copy of the 9-slot vector shape state `vs` with slot `i` replaced by `v`.
[[nodiscard]] AlVal xa_air_h2l_vs_with(auto vs, auto i, auto v) {
  return std::vector<AlVal>{
    al_if((i == int64_t{0}), [&]() { return v; }, [&]() { return al_at_c<0>(vs); }),
    al_if((i == int64_t{1}), [&]() { return v; }, [&]() { return al_at_c<1>(vs); }),
    al_if((i == int64_t{2}), [&]() { return v; }, [&]() { return al_at_c<2>(vs); }),
    al_if((i == int64_t{3}), [&]() { return v; }, [&]() { return al_at_c<3>(vs); }),
    al_if((i == int64_t{4}), [&]() { return v; }, [&]() { return al_at_c<4>(vs); }),
    al_if((i == int64_t{5}), [&]() { return v; }, [&]() { return al_at_c<5>(vs); }),
    al_if((i == int64_t{6}), [&]() { return v; }, [&]() { return al_at_c<6>(vs); }),
    al_if((i == int64_t{7}), [&]() { return v; }, [&]() { return al_at_c<7>(vs); }),
    al_if((i == int64_t{8}), [&]() { return v; }, [&]() { return al_at_c<8>(vs); }),
    al_if((i == int64_t{9}), [&]() { return v; }, [&]() { return al_at_c<9>(vs); }),
    al_if((i == int64_t{10}), [&]() { return v; }, [&]() { return al_at_c<10>(vs); }),
  };
}

/// Add each skipped read's `result -> reused result` pair to the refine/check substitution map.
[[nodiscard]] AlVal xa_air_h2l_vs_merge_subst(auto ks, auto cse, auto subst) {
  if (al_is_null(ks)) {
    return subst;
  } else {
    return xa_air_h2l_vs_merge_subst(
      al_tail(ks),
      cse,
      xa_sb_put(al_head(ks), xa_sb_get_val(al_head(ks), cse), subst)
    );
  }
}

/// Finish lowering block `b`: remember its published headers for the blocks it dominates.
[[nodiscard]] AlVal xa_air_h2l_vs_leave(auto b, auto st) {
  const auto vs = xa_air_h2l_st_vs(st);
  if (al_is_null(vs)) {
    return st;
  } else {
    return xa_air_h2l_st_set_vs(
      st,
      xa_air_h2l_vs_with(vs, int64_t{3}, xa_sb_put(b, al_at_c<2>(vs), al_at_c<3>(vs)))
    );
  }
}

/// Legalize one AIR-H function into AIR-L using module data kinds: check the consumed-builder freeze sites
/// (xa-air-sbf-fn), peel small block-0 u64 loops when Pass B unboxes at least one param, seed kinds/substs,
/// compute f64/u64 box elision, lower all blocks, and rebuild indices.
[[nodiscard]] AlVal xa_air_h2l_fn_with_data(auto fn0, auto data_map) {
  const auto fn_base = xa_air_sbf_fn(xa_air_wproof_gate(fn0, data_map));
  const auto fn_peeled = xa_word_u64_peel_entry(fn_base, data_map);
  return xa_air_h2l_fn_core(fn_peeled, fn_base, data_map);
}

[[nodiscard]] AlVal xa_air_h2l_fn_core(auto fn, auto fn_base, auto data_map) {
  const auto fparams = xa_air_fn_params(fn);
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto valtbl = xa_air_fn_valtbl(fn);
  const auto blkidx = xa_air_fn_blkidx(fn);
  const auto sr = xa_air_h2l_seed_blks_u(
    blocks,
    int64_t{0},
    nb,
    fparams,
    nullptr,
    int64_t{0},
    int64_t{0},
    AlMap{},
    AlMap{},
    nullptr,
    AlMap{},
    int64_t{0},
    data_map
  );
  const auto meta = xa_air_h2l_scan_meta_u(
    blocks,
    int64_t{0},
    nb,
    nullptr,
    int64_t{0},
    int64_t{0},
    al_head(sr),
    valtbl,
    AlMap{},
    AlMap{},
    nullptr,
    al_sym("none")
  );
  const auto escan = al_head(meta);
  const auto kmap1 = [&]() -> AlVal {
    if (nb <= int64_t{1}) {
      return al_nth(int64_t{1}, sr);
    } else {
      return xa_air_h2l_prop_multi_pred(
        blocks,
        nb,
        escan,
        xa_air_h2l_prop_single_pred(
          blocks,
          int64_t{1},
          nb,
          al_head(escan),
          al_tail(escan),
          al_nth(int64_t{1}, sr)
        )
      );
    }
  }();
  const auto has_reg = al_nth(int64_t{1}, meta);
  const auto has_f64 = al_nth(int64_t{4}, sr);
  const auto has_claim = al_or(
    al_nth(int64_t{5}, sr),
    [&]() -> AlVal {
      return (!al_is_null(xa_air_wproof_tbl(data_map)));
    }
  );
  const auto vsr = al_if((al_truthy(has_reg) || (al_len(al_tail(escan)) > int64_t{0})), [&]() { return nullptr; }, [&]() { return xa_air_h2l_vs_analyze(fn, al_head(sr), valtbl, data_map, al_nth(int64_t{2}, meta)); });
  const auto subst0 = al_if(al_is_null(vsr), [&]() { return al_head(sr); }, [&]() { return xa_air_h2l_vs_merge_subst(al_map_keys(al_head(vsr)), al_head(vsr), al_head(sr)); });
  const auto em0 = AlMap{};
  const auto finfo = [&]() -> AlVal {
    if (al_is_null(al_nth(int64_t{2}, sr))) {
      return al_list(em0, nullptr, em0);
    } else {
      return xa_air_h2l_f64_sites(
        al_reverse(al_nth(int64_t{2}, sr)),
        valtbl,
        blocks,
        subst0,
        kmap1,
        AlMap{},
        nullptr,
        AlMap{}
      );
    }
  }();
  const auto fsel = al_if((al_truthy(has_reg) || (!al_truthy(has_f64)) || (nb <= int64_t{1})), [&]() { return al_list(em0, em0, nullptr, em0, em0); }, [&]() { return xa_air_h2l_fp_select(blocks, nb, blkidx, escan, kmap1, subst0, valtbl, al_head(finfo)); });
  const auto conv0 = al_head(fsel);
  const auto bpm = al_nth(int64_t{2}, fsel);
  const auto pbox = al_nth(int64_t{2}, finfo);
  const auto elide_m = [&]() -> AlVal {
    if (al_is_null(al_nth(int64_t{1}, finfo))) {
      return em0;
    } else {
      return xa_air_h2l_f64_elide_set(
        blocks,
        nb,
        valtbl,
        subst0,
        kmap1,
        conv0,
        bpm,
        finfo,
        al_nth(int64_t{4}, fsel)
      );
    }
  }();
  const auto o2_p = al_and(
    xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "loop-opt"),
    [&]() -> AlVal {
      return (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "wasm-compact"))));
    }
  );
  const auto uvals0 = al_if(al_truthy(al_nth(int64_t{6}, sr)), [&]() { return xa_air_h2l_reserve_params(fparams, valtbl); }, [&]() { return nullptr; });
  const auto st0a = xa_air_h2l_st_set_o2(
    xa_air_h2l_st_set_elidebox(
      xa_air_h2l_st_set_kinds(xa_air_h2l_mk_st(uvals0, blkidx, subst0), kmap1, data_map),
      elide_m
    ),
    o2_p
  );
  const auto lc = al_nth(int64_t{3}, sr);
  const auto st0l = xa_air_h2l_st_set_localf(
    st0a,
    al_if((al_len(lc) == int64_t{0}), [&]() { return lc; }, [&]() { return xa_air_h2l_localf_prune(blocks, int64_t{0}, nb, lc); })
  );
  const auto st0v = [&]() -> AlVal {
    if (al_is_null(vsr)) {
      return st0l;
    } else {
      return xa_air_h2l_st_set_vs(
        st0l,
        xa_air_h2l_vs_with(
          al_tail(vsr),
          int64_t{7},
          xa_air_h2l_fuse_blocks(blocks, nb, blkidx, al_head(escan), al_tail(escan))
        )
      );
    }
  }();
  const auto st0b = al_if(al_truthy(has_reg), [&]() { return xa_air_h2l_st_set_traptype(st0v, al_sym("no-share")); }, [&]() { return st0v; });
  const auto fpn = [&]() -> AlVal {
    if (al_len(conv0) == int64_t{0}) {
      return nullptr;
    } else {
      return xa_air_h2l_fp_names(
        al_map_keys(conv0),
        al_nth(int64_t{1}, fsel),
        AlMap{},
        AlMap{},
        st0b
      );
    }
  }();
  const auto fp = al_if(al_is_null(fpn), [&]() { return nullptr; }, [&]() { return al_list(al_head(al_head(fpn)), al_tail(al_head(fpn)), bpm, al_nth(int64_t{3}, fsel)); });
  const auto st0f = al_if(al_is_null(fpn), [&]() { return st0b; }, [&]() { return al_tail(fpn); });
  const auto ur = xa_word_u64_init(
    blocks,
    nb,
    blkidx,
    escan,
    kmap1,
    subst0,
    valtbl,
    data_map,
    has_reg,
    conv0,
    st0f
  );
  const auto up = al_head(ur);
  const auto st0 = al_tail(ur);
  if (al_is_null(up) && (!(al_eq(fn, fn_base)))) {
    return xa_air_h2l_fn_core(fn_base, fn_base, data_map);
  } else {
    const auto seed = [&]() -> AlVal {
      if (al_len(pbox) == int64_t{0}) {
        if (al_list_empty(fp)) {
          return em0;
        } else {
          return al_nth(int64_t{1}, fp);
        }
      } else if (al_list_empty(fp)) {
        return pbox;
      } else {
        return xa_air_h2l_merge_maps(al_map_keys(pbox), pbox, al_nth(int64_t{1}, fp));
      }
    }();
    const auto st1 = xa_air_h2l_blks_loop(blocks, int64_t{0}, nb, valtbl, fp, up, seed, st0);
    const auto tt = xa_air_h2l_st_traptype(st1);
    const auto st2 = al_if(al_is_pair(tt), [&]() { return xa_air_h2l_emit_shared_trap_blks(tt, st1); }, [&]() { return st1; });
    const auto rblks0 = al_reverse(xa_air_h2l_st_fblks(st2));
    const auto raw_blks = al_if(al_truthy(has_claim), [&]() { return xa_air_wproof_strip_raw(rblks0); }, [&]() { return rblks0; });
    const auto bi = xa_air_l_build_blks_loop(
      raw_blks,
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      em0,
      nullptr,
      int64_t{0},
      em0
    );
    return xa_air_h2l_contract_fn(
      xa_air_mk_fn(
        xa_air_fn_name(fn),
        al_if(al_truthy(has_claim), [&]() { return xa_air_wproof_strip_ps(fparams); }, [&]() { return fparams; }),
        xa_air_fn_rets(fn),
        xa_air_fn_effects(fn),
        xa_air_fn_caps(fn),
        xa_air_list_to_vec(al_nth(int64_t{0}, bi)),
        al_nth(int64_t{1}, bi),
        al_nth(int64_t{2}, bi),
        al_nth(int64_t{3}, bi),
        xa_dws_h2l_remap_locals(xa_air_fn_attrs(fn), xa_air_h2l_st_f64map(st2))
      )
    );
  }
}

/// Legalize a standalone AIR-H function into AIR-L with an empty module data-kind map.
[[nodiscard]] AlVal xa_air_h2l_fn(auto fn) {
  return xa_air_h2l_fn_with_data(fn, AlMap{});
}

/// Legalize every function in a module from AIR-H to AIR-L in order.
[[nodiscard]] AlVal xa_air_h2l_fns_loop(auto fns, auto data_map, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_h2l_fns_loop(
      al_tail(fns),
      data_map,
      al_cons(xa_air_h2l_fn_with_data(al_head(fns), data_map), acc)
    );
  }
}

/// Legalize an entire AIR-H module into AIR-L and recompute exact interprocedural effect summaries on the
/// lowered functions.
[[nodiscard]] AlVal xa_air_h2l_mod(auto hmod) {
  const auto wcr = xa_air_wproof_certify_fns(
    xa_air_mod_funcs(hmod),
    xa_air_h2l_build_data_kinds(xa_air_mod_data(hmod), AlMap{})
  );
  const auto fns1 = xa_air_h2l_fns_loop(al_head(wcr), al_tail(wcr), nullptr);
  const auto priv_p = xa_air_v_has_attr_p(xa_air_mod_attrs(hmod), "privileged");
  const auto fns = xa_air_l_fix_effects_opts(fns1, priv_p);
  return xa_air_ok(xa_air_mk_mod(xa_air_mod_name(hmod), xa_air_mod_data(hmod), fns, xa_air_mod_attrs(hmod)));
}

/// Public API: lower module forms to AIR-H, verify, legalize to AIR-L, and verify the resulting AIR-L module.
[[nodiscard]] AlVal xa_air_lower_to_l_mod_forms(auto mod_name, auto forms, auto top_fn_name) {
  const auto hr = xa_air_lower_mod_forms(mod_name, forms, top_fn_name);
  if (al_truthy(xa_air_err_p(hr))) {
    return hr;
  } else {
    const auto hmod = al_tail(hr);
    const auto priv_p = xa_air_v_has_attr_p(xa_air_mod_attrs(hmod), "privileged");
    const auto vr1 = xa_air_verify_mod_opts(hmod, priv_p);
    if (al_is_null(al_head(vr1))) {
      return xa_air_err(xa_air_l_join_errs(al_nth(int64_t{1}, vr1), ""));
    } else {
      const auto lr = xa_air_h2l_mod(hmod);
      if (al_truthy(xa_air_err_p(lr))) {
        return lr;
      } else {
        const auto lmod = al_tail(lr);
        const auto vr2 = xa_air_verify_mod_opts(lmod, priv_p);
        if (al_is_null(al_head(vr2))) {
          return xa_air_err(xa_air_l_join_errs(al_nth(int64_t{1}, vr2), ""));
        } else {
          return xa_air_ok(lmod);
        }
      }
    }
  }
}

/// Public API: lower module forms to verified AIR-L using the default `xa_main` entry function name.
[[nodiscard]] AlVal xa_air_lower_to_l_forms(auto mod_name, auto forms) {
  return xa_air_lower_to_l_mod_forms(mod_name, forms, "xa_main");
}

/// Public API: parse an ALIEN source string, lower and verify to AIR-L, and pretty-print as AIR text.
[[nodiscard]] AlVal xa_air_lower_to_l_text(auto mod_name, auto src) {
  if (!al_is_str(src)) {
    return xa_air_err("air-lower: expected string source");
  } else {
    const auto forms = xa_std_parse_lisp(src);
    const auto lr = xa_air_lower_to_l_forms(mod_name, forms);
    if (al_truthy(xa_air_err_p(lr))) {
      return lr;
    } else {
      return xa_air_ok(xa_air_print_mod(al_tail(lr)));
    }
  }
}

