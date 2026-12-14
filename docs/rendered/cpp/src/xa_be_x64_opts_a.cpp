// [Alien pure view (cpp) | 171 fns, 0 structs | 0 effectful]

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
template <typename A, typename B> inline auto al_shl(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) << (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL));
  } else { (void)a; (void)b; return AlVal{}; }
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
inline std::vector<int64_t> al_i64_vec_make(int64_t n, int64_t v) { return std::vector<int64_t>(static_cast<std::size_t>(n > 0 ? n : 0), v); }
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

[[nodiscard]] AlVal xa_be_x64_lv_sweep(auto blks, auto i, auto nb, std::vector<int64_t> live_in, auto iter, auto chg);
[[nodiscard]] AlVal xa_be_x64_lv_fold_lea_idx(auto r, auto base, auto disp, auto ins1);
[[nodiscard]] AlVal xa_be_x64_lv_straight_rw_mask(auto ins);
[[nodiscard]] AlVal xa_be_x64_lv_rw_setcc(auto ins, auto rem, auto o0, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask);
[[nodiscard]] AlVal xa_be_x64_lv_rw_mov(auto ins, auto rem, auto o0, auto o0_op, auto l0, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask);
[[nodiscard]] AlVal xa_be_x64_lv_rw_mov_subst(auto o0, auto o0_op, auto r, auto s, auto r_dead_p);
[[nodiscard]] AlVal xa_be_x64_compact_raw_frame_ex(auto ir, auto air_fn, auto fr, auto noguard_p, auto has_fp_get_p, auto sysv_self_ok_p);
[[nodiscard]] AlVal xa_be_x64_xs_bwd(auto rev, auto live, auto out, auto outl);
[[nodiscard]] AlVal xa_be_x64_lv_fold_const_swap(auto ins, auto op, auto rem, auto o0, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask);
[[nodiscard]] AlVal xa_be_x64_lv_rw_lea(auto ins, auto rem, auto o0, auto o0_op, auto l0, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask);
[[nodiscard]] AlVal xa_be_x64_avx_emit_aff_ops(auto tmp, auto op, auto rs, auto acc);
[[nodiscard]] AlVal xa_be_x64_avx_emit_guard_k(auto kind, auto cnt, auto vstep, auto lim, auto tmp, auto skip_lbl, auto acc);

/// src/xa_be_x64_opts_a.aln -- x86-64 AIR-L Backend Kit: Backend Optimizations Part A (section 8b: liveness rewriter, br-clean, stub/ddb, dead-slot-stores, lcse, loop rotation)
/// Shard of the x86-64 AIR-L backend kit (src/xa_be_x64.aln holds the module overview and shard list);
/// pure Stage-0, xa-be-x64- namespace.
/// Map a known fixed call arity `k` (0..5) to the SysV GPR argument mask plus `r10`, `rsp`, `rbp`, `r12`, `r13`.
[[nodiscard]] AlVal xa_be_x64_lv_arity_use_mask(auto k) {
  const auto xar_case_k = k;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      {
        return int64_t{13360};
      }
      case int64_t{1}:
      {
        return int64_t{13488};
      }
      case int64_t{2}:
      {
        return int64_t{13552};
      }
      case int64_t{3}:
      {
        return int64_t{13556};
      }
      case int64_t{4}:
      {
        return int64_t{13558};
      }
      case int64_t{5}:
      {
        return int64_t{13814};
      }
      default: break;
    }
  }
  return int64_t{14326};
}

/// Return the exact conservative GPR use mask read by a direct call to `tgt` (using `call-arity-m` and known RT ABIs).
[[nodiscard]] AlVal xa_be_x64_lv_call_use_mask(auto tgt, auto call_arity_m) {
  const auto arity = al_if(al_is_null(call_arity_m), [&]() { return nullptr; }, [&]() { return al_get(call_arity_m, tgt); });
  if (al_equal(tgt, "rt_tail_guard_chk") || al_equal(tgt, "rt_tail_guard")) {
    return int64_t{65535};
  } else if (al_equal(tgt, "rt_call_clo") || al_equal(tgt, "rt_call_clo_vec")) {
    return int64_t{13556};
  } else if (!al_is_null(arity)) {
    return xa_be_x64_lv_arity_use_mask(arity);
  } else if (al_is_str(tgt) && (al_len(tgt) >= int64_t{4}) && al_string_eq_at(tgt, int64_t{0}, "rt_")) {
    if (al_equal(tgt, "rt_prim_oob") ||
      al_equal(tgt, "rt_prim_oob_val") ||
      al_equal(tgt, "rt_div_zero") ||
      al_equal(tgt, "rt_gc_oom") ||
      al_equal(tgt, "rt_sandbox_fuel_err") ||
      al_equal(tgt, "rt_sb_stack_err") ||
      al_equal(tgt, "rt_err_catch_depth")) {
      return int64_t{13360};
    } else if (al_equal(tgt, "rt_fatal_str")) {
      return int64_t{13488};
    } else if (al_truthy(xa_be_x64_rt_variadic_p(tgt))) {
      return int64_t{13552};
    } else if (al_equal(tgt, "rt_err_type") ||
      al_equal(tgt, "rt_err_pair") ||
      al_equal(tgt, "rt_err_not_num") ||
      al_equal(tgt, "rt_err_i64_val") ||
      al_equal(tgt, "rt_err_arity") ||
      al_equal(tgt, "rt_err_i64raw_ovf") ||
      al_equal(tgt, "rt_err_not_str") ||
      al_equal(tgt, "rt_err_not_vec") ||
      al_equal(tgt, "rt_err_not_map") ||
      al_equal(tgt, "rt_err_not_slice") ||
      al_equal(tgt, "rt_err_notfn") ||
      al_equal(tgt, "rt_err_expects")) {
      return int64_t{13552};
    } else {
      const auto rk = xa_be_x64_rt_fixed_arity_1(tgt);
      if (rk >= int64_t{0}) {
        return (xa_be_x64_lv_arity_use_mask(rk) & int64_t{64511});
      } else {
        return int64_t{14326};
      }
    }
  } else if (al_is_str(tgt) && (al_len(tgt) >= int64_t{4}) && al_string_eq_at(tgt, int64_t{0}, "xfn_")) {
    return int64_t{14326};
  } else {
    return int64_t{14327};
  }
}

/// A lane of -1 was never written. Some cold-call root checks distinguish an absent lane from an explicit zero.
[[nodiscard]] AlVal xa_be_x64_lv_get(auto live_in, auto bid) {
  const auto v = al_vec_ref(live_in, bid);
  if (v < int64_t{0}) {
    return nullptr;
  } else {
    return v;
  }
}

/// Compute the 17-bit liveness mask (bits 0..15 = GPRs, bit 16 = RFLAGS) immediately BEFORE `ins` given `live` after.
/// Conservatively over-approximates reads and under-approximates defs for every x86-64 IR opcode 0..176. A call also
/// reads the GC root registers rbx/r14/r15 (49160): a callee saves them into GC-scanned slots, so the nil scrub of a
/// dead arena pointer before `rt_arena_exit` (xa-be-x64-emit-arena-exit) must never be deleted as a dead def.
[[nodiscard]] AlVal xa_be_x64_lv_step(auto ins, auto live, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      case int64_t{51}:
      case int64_t{191}:
      case int64_t{75}:
      case int64_t{186}:
      {
        return live;
      }
      case int64_t{5}:
      case int64_t{6}:
      {
        const auto tgt = al_nth(int64_t{2}, ins);
        const auto tbid = al_get(lbl_to_bid, tgt);
        const auto t_raw = al_if(al_is_null(tbid), [&]() { return nullptr; }, [&]() { return xa_be_x64_lv_get(live_in_m, tbid); });
        const auto t_in = [&]() -> AlVal {
          if (!al_is_null(tbid)) {
            if (al_is_null(t_raw)) {
              return int64_t{0};
            } else {
              return t_raw;
            }
          } else if (al_equal(tgt, "rt_sb_stack_err")) {
            return int64_t{13360};
          } else {
            return int64_t{65535};
          }
        }();
        return (live | (int64_t{65536} | t_in));
      }
      case int64_t{7}:
      case int64_t{8}:
      {
        const auto tgt = al_head(al_tail(ins));
        const auto tbid = al_get(lbl_to_bid, tgt);
        if (!al_is_null(tbid)) {
          const auto tr = xa_be_x64_lv_get(live_in_m, tbid);
          if (al_is_null(tr)) {
            return int64_t{0};
          } else {
            return tr;
          }
        } else {
          return ((ret_mask & int64_t{49160}) | xa_be_x64_lv_call_use_mask(tgt, call_arity_m));
        }
      }
      case int64_t{21}:
      {
        return ret_mask;
      }
      case int64_t{60}:
      {
        return int64_t{65535};
      }
      case int64_t{9}:
      {
        const auto tgt = al_head(al_tail(ins));
        if (al_equal(tgt, "rt_tail_guard_chk")) {
          return int64_t{65535};
        } else {
          return ((live & int64_t{61496}) | (int64_t{49160} | xa_be_x64_lv_call_use_mask(tgt, call_arity_m)));
        }
      }
      case int64_t{59}:
      {
        return ((live & int64_t{61496}) | (int64_t{63486} | al_shl(int64_t{1}, al_head(al_tail(ins)))));
      }
      case int64_t{1}:
      {
        return ((live & (int64_t{131071} ^ al_shl(int64_t{1}, al_head(al_tail(ins))))) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)));
      }
      case int64_t{2}:
      case int64_t{14}:
      case int64_t{38}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{261}:
      {
        return ((live & (int64_t{131071} ^ al_shl(int64_t{1}, al_head(al_tail(ins))))) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)));
      }
      case int64_t{3}:
      case int64_t{39}:
      case int64_t{136}:
      case int64_t{144}:
      {
        return (live | (al_shl(int64_t{1}, al_head(al_tail(ins))) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins))));
      }
      case int64_t{4}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{70}:
      case int64_t{80}:
      case int64_t{84}:
      case int64_t{93}:
      case int64_t{132}:
      {
        return (live & (int64_t{131071} ^ al_shl(int64_t{1}, al_head(al_tail(ins)))));
      }
      case int64_t{10}:
      case int64_t{13}:
      {
        return ((live & int64_t{65535}) | al_shl(int64_t{1}, al_head(al_tail(ins))));
      }
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      {
        const auto db = al_shl(int64_t{1}, al_head(al_tail(ins)));
        if (al_truthy(xa_peep_nop_p(ins))) {
          return (live | db);
        } else {
          return ((live & int64_t{65535}) | db);
        }
      }
      case int64_t{17}:
      case int64_t{71}:
      case int64_t{79}:
      case int64_t{92}:
      {
        return (live | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)));
      }
      case int64_t{18}:
      {
        return (live | (int64_t{16} | al_shl(int64_t{1}, al_head(al_tail(ins)))));
      }
      case int64_t{19}:
      {
        return ((live & (int64_t{131071} ^ al_shl(int64_t{1}, al_head(al_tail(ins))))) | int64_t{16});
      }
      case int64_t{20}:
      {
        return (live | int64_t{16});
      }
      case int64_t{22}:
      case int64_t{28}:
      {
        return ((live & int64_t{65535}) | (al_shl(int64_t{1}, al_head(al_tail(ins))) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins))));
      }
      case int64_t{263}:
      {
        return (live | (al_shl(int64_t{1}, al_head(al_tail(ins))) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins))));
      }
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      {
        return ((live & int64_t{65535}) | (al_shl(int64_t{1}, al_head(al_tail(ins))) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins))));
      }
      case int64_t{27}:
      case int64_t{163}:
      {
        const auto d = al_head(al_tail(ins));
        const auto s = al_nth(int64_t{2}, ins);
        if (d == s) {
          return (live & (int64_t{131071} ^ (int64_t{65536} | al_shl(int64_t{1}, d))));
        } else {
          return ((live & int64_t{65535}) | (al_shl(int64_t{1}, d) | al_shl(int64_t{1}, s)));
        }
      }
      case int64_t{29}:
      case int64_t{30}:
      {
        return (live | (int64_t{65536} | (al_shl(int64_t{1}, al_head(al_tail(ins))) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)))));
      }
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{137}:
      case int64_t{183}:
      case int64_t{138}:
      case int64_t{207}:
      case int64_t{141}:
      {
        return (live | al_shl(int64_t{1}, al_head(al_tail(ins))));
      }
      case int64_t{37}:
      {
        return (live | (al_shl(int64_t{1}, al_head(al_tail(ins))) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins))));
      }
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{187}:
      case int64_t{120}:
      case int64_t{148}:
      case int64_t{246}:
      case int64_t{247}:
      {
        return ((live & (int64_t{131071} ^ al_shl(int64_t{1}, al_head(al_tail(ins))))) | (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins))));
      }
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{190}:
      case int64_t{248}:
      {
        return (live | (al_shl(int64_t{1}, al_head(al_tail(ins))) | (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins)))));
      }
      case int64_t{196}:
      case int64_t{197}:
      case int64_t{210}:
      {
        return (live | (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins))));
      }
      case int64_t{211}:
      {
        return (live | (al_shl(int64_t{1}, al_head(al_tail(ins))) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins))));
      }
      case int64_t{52}:
      {
        return ((live & (int64_t{131071} ^ int64_t{4})) | int64_t{1});
      }
      case int64_t{54}:
      case int64_t{55}:
      {
        return (live | int64_t{194});
      }
      case int64_t{243}:
      case int64_t{244}:
      {
        return (live | int64_t{131});
      }
      case int64_t{56}:
      case int64_t{77}:
      case int64_t{78}:
      case int64_t{189}:
      case int64_t{139}:
      {
        return ((live & (int64_t{131071} ^ al_shl(int64_t{1}, al_head(al_tail(ins))))) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)));
      }
      case int64_t{57}:
      case int64_t{58}:
      case int64_t{67}:
      {
        return (live | (int64_t{2} | al_shl(int64_t{1}, al_head(al_tail(ins)))));
      }
      case int64_t{63}:
      case int64_t{64}:
      {
        return ((live & (int64_t{131071} ^ int64_t{5})) | (int64_t{1} | al_shl(int64_t{1}, al_head(al_tail(ins)))));
      }
      case int64_t{65}:
      case int64_t{66}:
      case int64_t{238}:
      {
        return (live | (int64_t{5} | al_shl(int64_t{1}, al_head(al_tail(ins)))));
      }
      case int64_t{68}:
      {
        return (live & (int64_t{131071} ^ int64_t{5}));
      }
      case int64_t{69}:
      {
        return ((live & (int64_t{131071} ^ (int64_t{65536} | al_shl(int64_t{1}, al_head(al_tail(ins)))))) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)));
      }
      case int64_t{72}:
      case int64_t{73}:
      {
        return (live | (al_shl(int64_t{1}, al_head(al_tail(ins))) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins))));
      }
      case int64_t{74}:
      {
        return ((live & int64_t{65535}) | (int64_t{1} | (al_shl(int64_t{1}, al_head(al_tail(ins))) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins)))));
      }
      case int64_t{76}:
      {
        return (live | (int64_t{65536} | (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins)))));
      }
      case int64_t{140}:
      {
        return (live | (int64_t{65536} | al_shl(int64_t{1}, al_nth(int64_t{2}, ins))));
      }
      case int64_t{142}:
      {
        return (live | al_shl(int64_t{1}, al_head(al_tail(ins))));
      }
      case int64_t{145}:
      {
        return ((live & (int64_t{131071} ^ al_shl(int64_t{1}, al_nth(int64_t{2}, ins)))) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins)));
      }
      case int64_t{150}:
      {
        return live;
      }
      case int64_t{91}:
      {
        return (live & int64_t{65535});
      }
      case int64_t{81}:
      case int64_t{95}:
      case int64_t{97}:
      case int64_t{106}:
      case int64_t{111}:
      case int64_t{114}:
      case int64_t{121}:
      case int64_t{126}:
      case int64_t{127}:
      case int64_t{134}:
      case int64_t{171}:
      {
        return (live | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)));
      }
      case int64_t{96}:
      case int64_t{98}:
      case int64_t{107}:
      case int64_t{115}:
      case int64_t{122}:
      case int64_t{128}:
      case int64_t{151}:
      {
        return (live | al_shl(int64_t{1}, al_head(al_tail(ins))));
      }
      case int64_t{82}:
      case int64_t{83}:
      case int64_t{85}:
      case int64_t{86}:
      case int64_t{87}:
      case int64_t{88}:
      case int64_t{89}:
      case int64_t{90}:
      case int64_t{94}:
      case int64_t{99}:
      case int64_t{100}:
      case int64_t{101}:
      case int64_t{102}:
      case int64_t{105}:
      case int64_t{108}:
      case int64_t{109}:
      case int64_t{110}:
      case int64_t{112}:
      case int64_t{113}:
      case int64_t{116}:
      case int64_t{117}:
      case int64_t{118}:
      case int64_t{119}:
      case int64_t{123}:
      case int64_t{124}:
      case int64_t{125}:
      case int64_t{129}:
      case int64_t{130}:
      case int64_t{131}:
      case int64_t{133}:
      case int64_t{152}:
      case int64_t{153}:
      case int64_t{154}:
      case int64_t{155}:
      case int64_t{156}:
      case int64_t{157}:
      case int64_t{158}:
      case int64_t{159}:
      case int64_t{160}:
      case int64_t{161}:
      case int64_t{162}:
      case int64_t{164}:
      case int64_t{165}:
      case int64_t{166}:
      case int64_t{167}:
      case int64_t{168}:
      case int64_t{169}:
      case int64_t{170}:
      case int64_t{172}:
      case int64_t{173}:
      case int64_t{174}:
      case int64_t{175}:
      case int64_t{176}:
      case int64_t{179}:
      case int64_t{180}:
      case int64_t{181}:
      case int64_t{184}:
      case int64_t{185}:
      case int64_t{192}:
      case int64_t{193}:
      case int64_t{194}:
      case int64_t{195}:
      case int64_t{198}:
      case int64_t{199}:
      case int64_t{200}:
      case int64_t{201}:
      case int64_t{202}:
      case int64_t{203}:
      case int64_t{204}:
      case int64_t{205}:
      case int64_t{206}:
      case int64_t{208}:
      case int64_t{209}:
      case int64_t{212}:
      case int64_t{213}:
      case int64_t{214}:
      case int64_t{215}:
      case int64_t{216}:
      case int64_t{217}:
      case int64_t{218}:
      case int64_t{219}:
      case int64_t{220}:
      case int64_t{221}:
      case int64_t{222}:
      case int64_t{223}:
      case int64_t{224}:
      case int64_t{225}:
      case int64_t{226}:
      case int64_t{262}:
      case int64_t{264}:
      case int64_t{265}:
      {
        return live;
      }
      default: break;
    }
  }
  return int64_t{131071};
}

/// Summarize reversed straight-line IR (calls read the GC roots just as in `lv-step`).
/// Return packed `(use | kill << 17)`, or pair it with the unconsumed tail at the first conditional branch.
[[nodiscard]] AlVal xa_be_x64_lv_body_ud(auto rev_body, auto u, auto k, auto call_arity_m) {
  if (al_is_null(rev_body)) {
    return (u | al_shl(k, int64_t{17}));
  } else {
    const auto ins = al_head(rev_body);
    const auto op = al_head(ins);
    const auto rem = al_tail(rev_body);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{5}:
        case int64_t{6}:
        {
          return al_cons((u | al_shl(k, int64_t{17})), rev_body);
        }
        case int64_t{0}:
        case int64_t{51}:
        case int64_t{191}:
        case int64_t{75}:
        case int64_t{186}:
        case int64_t{150}:
        case int64_t{82}:
        case int64_t{83}:
        case int64_t{85}:
        case int64_t{86}:
        case int64_t{87}:
        case int64_t{88}:
        case int64_t{89}:
        case int64_t{90}:
        case int64_t{94}:
        case int64_t{99}:
        case int64_t{100}:
        case int64_t{101}:
        case int64_t{102}:
        case int64_t{105}:
        case int64_t{108}:
        case int64_t{109}:
        case int64_t{110}:
        case int64_t{112}:
        case int64_t{113}:
        case int64_t{116}:
        case int64_t{117}:
        case int64_t{118}:
        case int64_t{119}:
        case int64_t{123}:
        case int64_t{124}:
        case int64_t{125}:
        case int64_t{129}:
        case int64_t{130}:
        case int64_t{131}:
        case int64_t{133}:
        case int64_t{152}:
        case int64_t{153}:
        case int64_t{154}:
        case int64_t{155}:
        case int64_t{156}:
        case int64_t{157}:
        case int64_t{158}:
        case int64_t{159}:
        case int64_t{160}:
        case int64_t{161}:
        case int64_t{162}:
        case int64_t{164}:
        case int64_t{165}:
        case int64_t{166}:
        case int64_t{167}:
        case int64_t{168}:
        case int64_t{169}:
        case int64_t{170}:
        case int64_t{172}:
        case int64_t{173}:
        case int64_t{174}:
        case int64_t{175}:
        case int64_t{176}:
        case int64_t{179}:
        case int64_t{180}:
        case int64_t{181}:
        case int64_t{184}:
        case int64_t{185}:
        case int64_t{192}:
        case int64_t{193}:
        case int64_t{194}:
        case int64_t{195}:
        case int64_t{198}:
        case int64_t{199}:
        case int64_t{200}:
        case int64_t{201}:
        case int64_t{202}:
        case int64_t{203}:
        case int64_t{204}:
        case int64_t{205}:
        case int64_t{206}:
        case int64_t{208}:
        case int64_t{209}:
        case int64_t{212}:
        case int64_t{213}:
        case int64_t{214}:
        case int64_t{215}:
        case int64_t{216}:
        case int64_t{217}:
        case int64_t{218}:
        case int64_t{219}:
        case int64_t{220}:
        case int64_t{221}:
        case int64_t{222}:
        case int64_t{223}:
        case int64_t{224}:
        case int64_t{225}:
        case int64_t{226}:
        case int64_t{262}:
        case int64_t{264}:
        case int64_t{265}:
        {
          return xa_be_x64_lv_body_ud(rem, u, k, call_arity_m);
        }
        case int64_t{9}:
        {
          const auto tgt = al_head(al_tail(ins));
          if (al_equal(tgt, "rt_tail_guard_chk")) {
            return xa_be_x64_lv_body_ud(rem, int64_t{65535}, (k | int64_t{65536}), call_arity_m);
          } else {
            return xa_be_x64_lv_body_ud(
              rem,
              ((u & int64_t{61496}) | (int64_t{49160} | xa_be_x64_lv_call_use_mask(tgt, call_arity_m))),
              (k | int64_t{69575}),
              call_arity_m
            );
          }
        }
        case int64_t{59}:
        {
          return xa_be_x64_lv_body_ud(
            rem,
            ((u & int64_t{61496}) | (int64_t{63486} | al_shl(int64_t{1}, al_head(al_tail(ins))))),
            (k | int64_t{69575}),
            call_arity_m
          );
        }
        case int64_t{1}:
        case int64_t{2}:
        case int64_t{14}:
        case int64_t{38}:
        case int64_t{56}:
        case int64_t{77}:
        case int64_t{78}:
        case int64_t{189}:
        case int64_t{135}:
        case int64_t{139}:
        case int64_t{143}:
        case int64_t{245}:
        case int64_t{261}:
        {
          const auto db = al_shl(int64_t{1}, al_head(al_tail(ins)));
          return xa_be_x64_lv_body_ud(
            rem,
            ((u & (int64_t{131071} ^ db)) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins))),
            (k | db),
            call_arity_m
          );
        }
        case int64_t{3}:
        case int64_t{39}:
        case int64_t{136}:
        case int64_t{144}:
        case int64_t{72}:
        case int64_t{73}:
        {
          return xa_be_x64_lv_body_ud(
            rem,
            (u | (al_shl(int64_t{1}, al_head(al_tail(ins))) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins)))),
            k,
            call_arity_m
          );
        }
        case int64_t{4}:
        case int64_t{15}:
        case int64_t{16}:
        case int64_t{70}:
        case int64_t{80}:
        case int64_t{84}:
        case int64_t{93}:
        case int64_t{132}:
        {
          const auto db = al_shl(int64_t{1}, al_head(al_tail(ins)));
          return xa_be_x64_lv_body_ud(rem, (u & (int64_t{131071} ^ db)), (k | db), call_arity_m);
        }
        case int64_t{10}:
        case int64_t{13}:
        {
          return xa_be_x64_lv_body_ud(
            rem,
            ((u & int64_t{65535}) | al_shl(int64_t{1}, al_head(al_tail(ins)))),
            (k | int64_t{65536}),
            call_arity_m
          );
        }
        case int64_t{11}:
        case int64_t{12}:
        case int64_t{31}:
        case int64_t{32}:
        case int64_t{33}:
        {
          const auto db = al_shl(int64_t{1}, al_head(al_tail(ins)));
          if (al_truthy(xa_peep_nop_p(ins))) {
            return xa_be_x64_lv_body_ud(rem, (u | db), k, call_arity_m);
          } else {
            return xa_be_x64_lv_body_ud(
              rem,
              ((u & int64_t{65535}) | db),
              (k | int64_t{65536}),
              call_arity_m
            );
          }
        }
        case int64_t{17}:
        case int64_t{71}:
        case int64_t{79}:
        case int64_t{92}:
        {
          return xa_be_x64_lv_body_ud(
            rem,
            (u | al_shl(int64_t{1}, al_nth(int64_t{2}, ins))),
            k,
            call_arity_m
          );
        }
        case int64_t{18}:
        {
          return xa_be_x64_lv_body_ud(
            rem,
            (u | (int64_t{16} | al_shl(int64_t{1}, al_head(al_tail(ins))))),
            k,
            call_arity_m
          );
        }
        case int64_t{19}:
        {
          const auto db = al_shl(int64_t{1}, al_head(al_tail(ins)));
          return xa_be_x64_lv_body_ud(
            rem,
            ((u & (int64_t{131071} ^ db)) | int64_t{16}),
            (k | db),
            call_arity_m
          );
        }
        case int64_t{20}:
        {
          return xa_be_x64_lv_body_ud(rem, (u | int64_t{16}), k, call_arity_m);
        }
        case int64_t{22}:
        case int64_t{23}:
        case int64_t{24}:
        case int64_t{25}:
        case int64_t{26}:
        case int64_t{28}:
        {
          return xa_be_x64_lv_body_ud(
            rem,
            ((u & int64_t{65535}) | (al_shl(int64_t{1}, al_head(al_tail(ins))) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)))),
            (k | int64_t{65536}),
            call_arity_m
          );
        }
        case int64_t{263}:
        {
          return xa_be_x64_lv_body_ud(
            rem,
            (u | (al_shl(int64_t{1}, al_head(al_tail(ins))) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)))),
            k,
            call_arity_m
          );
        }
        case int64_t{27}:
        case int64_t{163}:
        {
          const auto d = al_head(al_tail(ins));
          const auto s = al_nth(int64_t{2}, ins);
          if (d == s) {
            const auto db = (int64_t{65536} | al_shl(int64_t{1}, d));
            return xa_be_x64_lv_body_ud(rem, (u & (int64_t{131071} ^ db)), (k | db), call_arity_m);
          } else {
            return xa_be_x64_lv_body_ud(
              rem,
              ((u & int64_t{65535}) | (al_shl(int64_t{1}, d) | al_shl(int64_t{1}, s))),
              (k | int64_t{65536}),
              call_arity_m
            );
          }
        }
        case int64_t{29}:
        case int64_t{30}:
        {
          return xa_be_x64_lv_body_ud(
            rem,
            (u | (int64_t{65536} | (al_shl(int64_t{1}, al_head(al_tail(ins))) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins))))),
            k,
            call_arity_m
          );
        }
        case int64_t{34}:
        case int64_t{35}:
        case int64_t{36}:
        case int64_t{61}:
        case int64_t{62}:
        case int64_t{137}:
        case int64_t{183}:
        case int64_t{138}:
        case int64_t{207}:
        {
          return xa_be_x64_lv_body_ud(
            rem,
            (u | al_shl(int64_t{1}, al_head(al_tail(ins)))),
            k,
            call_arity_m
          );
        }
        case int64_t{141}:
        {
          const auto d = al_head(al_tail(ins));
          if (al_is_pair(rem) &&
            (al_head(al_head(rem)) == int64_t{140}) &&
            (al_nth(int64_t{2}, al_head(rem)) == d)) {
            const auto db = al_shl(int64_t{1}, d);
            return xa_be_x64_lv_body_ud(
              al_tail(rem),
              ((u & (int64_t{131071} ^ db)) | int64_t{65536}),
              (k | db),
              call_arity_m
            );
          } else {
            return xa_be_x64_lv_body_ud(rem, (u | al_shl(int64_t{1}, d)), k, call_arity_m);
          }
        }
        case int64_t{142}:
        case int64_t{96}:
        case int64_t{98}:
        case int64_t{107}:
        case int64_t{115}:
        case int64_t{122}:
        case int64_t{128}:
        case int64_t{151}:
        {
          return xa_be_x64_lv_body_ud(
            rem,
            (u | al_shl(int64_t{1}, al_head(al_tail(ins)))),
            k,
            call_arity_m
          );
        }
        case int64_t{37}:
        {
          return xa_be_x64_lv_body_ud(
            rem,
            (u | (al_shl(int64_t{1}, al_head(al_tail(ins))) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)))),
            k,
            call_arity_m
          );
        }
        case int64_t{40}:
        case int64_t{42}:
        case int64_t{44}:
        case int64_t{187}:
        case int64_t{120}:
        case int64_t{148}:
        case int64_t{246}:
        case int64_t{247}:
        {
          const auto db = al_shl(int64_t{1}, al_head(al_tail(ins)));
          return xa_be_x64_lv_body_ud(
            rem,
            ((u & (int64_t{131071} ^ db)) | (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins)))),
            (k | db),
            call_arity_m
          );
        }
        case int64_t{41}:
        case int64_t{43}:
        case int64_t{45}:
        case int64_t{188}:
        case int64_t{190}:
        case int64_t{248}:
        {
          return xa_be_x64_lv_body_ud(
            rem,
            (u | (al_shl(int64_t{1}, al_head(al_tail(ins))) | (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins))))),
            k,
            call_arity_m
          );
        }
        case int64_t{52}:
        {
          return xa_be_x64_lv_body_ud(
            rem,
            ((u & (int64_t{131071} ^ int64_t{4})) | int64_t{1}),
            (k | int64_t{4}),
            call_arity_m
          );
        }
        case int64_t{54}:
        case int64_t{55}:
        {
          return xa_be_x64_lv_body_ud(rem, (u | int64_t{194}), k, call_arity_m);
        }
        case int64_t{243}:
        case int64_t{244}:
        {
          return xa_be_x64_lv_body_ud(rem, (u | int64_t{131}), k, call_arity_m);
        }
        case int64_t{57}:
        case int64_t{58}:
        case int64_t{67}:
        {
          return xa_be_x64_lv_body_ud(
            rem,
            (u | (int64_t{2} | al_shl(int64_t{1}, al_head(al_tail(ins))))),
            k,
            call_arity_m
          );
        }
        case int64_t{63}:
        case int64_t{64}:
        {
          return xa_be_x64_lv_body_ud(
            rem,
            ((u & (int64_t{131071} ^ int64_t{5})) | (int64_t{1} | al_shl(int64_t{1}, al_head(al_tail(ins))))),
            (k | int64_t{5}),
            call_arity_m
          );
        }
        case int64_t{65}:
        case int64_t{66}:
        case int64_t{238}:
        {
          return xa_be_x64_lv_body_ud(
            rem,
            (u | (int64_t{5} | al_shl(int64_t{1}, al_head(al_tail(ins))))),
            k,
            call_arity_m
          );
        }
        case int64_t{68}:
        {
          return xa_be_x64_lv_body_ud(
            rem,
            (u & (int64_t{131071} ^ int64_t{5})),
            (k | int64_t{5}),
            call_arity_m
          );
        }
        case int64_t{69}:
        {
          const auto db = (int64_t{65536} | al_shl(int64_t{1}, al_head(al_tail(ins))));
          return xa_be_x64_lv_body_ud(
            rem,
            ((u & (int64_t{131071} ^ db)) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins))),
            (k | db),
            call_arity_m
          );
        }
        case int64_t{74}:
        {
          return xa_be_x64_lv_body_ud(
            rem,
            ((u & int64_t{65535}) | (int64_t{1} | (al_shl(int64_t{1}, al_head(al_tail(ins))) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins))))),
            (k | int64_t{65536}),
            call_arity_m
          );
        }
        case int64_t{76}:
        {
          return xa_be_x64_lv_body_ud(
            rem,
            (u | (int64_t{65536} | (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins))))),
            k,
            call_arity_m
          );
        }
        case int64_t{140}:
        {
          return xa_be_x64_lv_body_ud(
            rem,
            (u | (int64_t{65536} | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)))),
            k,
            call_arity_m
          );
        }
        case int64_t{145}:
        {
          const auto db = al_shl(int64_t{1}, al_nth(int64_t{2}, ins));
          return xa_be_x64_lv_body_ud(
            rem,
            ((u & (int64_t{131071} ^ db)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins))),
            (k | db),
            call_arity_m
          );
        }
        case int64_t{91}:
        {
          return xa_be_x64_lv_body_ud(rem, (u & int64_t{65535}), (k | int64_t{65536}), call_arity_m);
        }
        case int64_t{81}:
        case int64_t{95}:
        case int64_t{97}:
        case int64_t{106}:
        case int64_t{111}:
        case int64_t{114}:
        case int64_t{121}:
        case int64_t{126}:
        case int64_t{127}:
        case int64_t{134}:
        case int64_t{171}:
        {
          return xa_be_x64_lv_body_ud(
            rem,
            (u | al_shl(int64_t{1}, al_nth(int64_t{2}, ins))),
            k,
            call_arity_m
          );
        }
        case int64_t{196}:
        case int64_t{197}:
        case int64_t{210}:
        {
          return xa_be_x64_lv_body_ud(
            rem,
            (u | (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins)))),
            k,
            call_arity_m
          );
        }
        case int64_t{211}:
        {
          return xa_be_x64_lv_body_ud(
            rem,
            (u | (al_shl(int64_t{1}, al_head(al_tail(ins))) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)))),
            k,
            call_arity_m
          );
        }
        default: break;
      }
    }
    return xa_be_x64_lv_body_ud(rem, int64_t{131071}, k, call_arity_m);
  }
}

/// Split a flat x86-64 IR list into basic blocks at labels and unconditional terminators (keeping mid-block jccs
/// inside their block to keep block counts small), dropping unreferenced local labels inline (preserving `cold-first`),
/// tracking per-block `has-jcc-p` and whole-function `mv-ret-p` in a single pass.
// !unique: lbl_map: !map
[[nodiscard]] AlVal xa_be_x64_lv_split(auto xs, auto ref_m, auto cold_first, auto bid, auto cur_lbls, auto cur_rev, auto cur_jcc, auto mv_p, auto blks_acc, AlMap lbl_map) {
  if (al_is_null(xs)) {
    const auto b_final = al_if((al_is_null(cur_lbls) && al_is_null(cur_rev)), [&]() { return blks_acc; }, [&]() { return al_cons(std::vector<AlVal>{bid, al_reverse(cur_lbls), cur_rev, nullptr, cur_jcc}, blks_acc); });
    return al_list(al_reverse(b_final), lbl_map, mv_p);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (op == int64_t{0}) {
      const auto lbl = al_nth(int64_t{1}, ins);
      if ((!al_is_null(ref_m)) &&
        al_truthy(xa_be_x64_peep_local_lbl_p(lbl)) &&
        (!(al_has(ref_m, lbl))) &&
        (!(al_equal(ins, cold_first)))) {
        return xa_be_x64_lv_split(
          al_tail(xs),
          ref_m,
          cold_first,
          bid,
          cur_lbls,
          cur_rev,
          cur_jcc,
          mv_p,
          blks_acc,
          lbl_map
        );
      } else if (al_is_null(cur_rev)) {
        return xa_be_x64_lv_split(
          al_tail(xs),
          ref_m,
          cold_first,
          bid,
          al_cons(ins, cur_lbls),
          nullptr,
          nullptr,
          mv_p,
          blks_acc,
          al_put(lbl_map, lbl, bid)
        );
      } else {
        const auto nbid = al_fx_add(bid, int64_t{1});
        return xa_be_x64_lv_split(
          al_tail(xs),
          ref_m,
          cold_first,
          nbid,
          al_list(ins),
          nullptr,
          nullptr,
          mv_p,
          al_cons(std::vector<AlVal>{bid, al_reverse(cur_lbls), cur_rev, true, cur_jcc}, blks_acc),
          al_put(lbl_map, lbl, nbid)
        );
      }
    } else if ((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{21}) || (op == int64_t{60})) {
      const auto nbid = al_fx_add(bid, int64_t{1});
      return xa_be_x64_lv_split(
        al_tail(xs),
        ref_m,
        cold_first,
        nbid,
        nullptr,
        nullptr,
        nullptr,
        mv_p,
        al_cons(std::vector<AlVal>{bid, al_reverse(cur_lbls), al_cons(ins, cur_rev), nullptr, cur_jcc}, blks_acc),
        lbl_map
      );
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      return xa_be_x64_lv_split(
        al_tail(xs),
        ref_m,
        cold_first,
        bid,
        cur_lbls,
        al_cons(ins, cur_rev),
        true,
        mv_p,
        blks_acc,
        lbl_map
      );
    } else {
      const auto mv1 = al_or(
        mv_p,
        [&]() -> AlVal {
          return (((op == int64_t{71}) &&
              ((al_nth(int64_t{1}, ins) == int64_t{216}) || (al_nth(int64_t{1}, ins) == int64_t{224}))) ||
            ((op == int64_t{70}) && (al_nth(int64_t{2}, ins) == int64_t{224})));
        }
      );
      return xa_be_x64_lv_split(
        al_tail(xs),
        ref_m,
        cold_first,
        bid,
        cur_lbls,
        al_cons(ins, cur_rev),
        cur_jcc,
        mv1,
        blks_acc,
        lbl_map
      );
    }
  }
}

/// Pre-resolve each mid-block conditional branch and summarize the straight-line segment after it.
/// The segments are consumed backwards, in the same order as the original instruction transfers.
// local
[[nodiscard]] AlVal xa_be_x64_lv_jcc_segments(auto rev_body, auto lbl_to_bid, auto call_arity_m, auto acc) {
  const auto uk = xa_be_x64_lv_body_ud(rev_body, int64_t{0}, int64_t{0}, call_arity_m);
  if (!al_is_pair(uk)) {
    return al_cons(uk, al_reverse(acc));
  } else {
    const auto rest = al_tail(uk);
    const auto tgt = al_nth(int64_t{2}, al_head(rest));
    const auto bid = al_get(lbl_to_bid, tgt);
    const auto edge = [&]() -> AlVal {
      if (al_is_null(bid)) {
        if (al_equal(tgt, "rt_sb_stack_err")) {
          return int64_t{-13361};
        } else {
          return int64_t{-65536};
        }
      } else {
        return bid;
      }
    }();
    return xa_be_x64_lv_jcc_segments(
      al_tail(rest),
      lbl_to_bid,
      call_arity_m,
      al_cons(al_cons(al_head(uk), edge), acc)
    );
  }
}

/// Prepare the terminal transfer and the ordered straight-line summaries of a block with internal branches.
// local
[[nodiscard]] AlVal xa_be_x64_lv_prep_jcc(auto rev_insts, auto lbl_to_bid, auto call_arity_m, auto ret_mask) {
  const auto ins = al_head(rev_insts);
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{7}:
      case int64_t{8}:
      {
        const auto tgt = al_head(al_tail(ins));
        const auto bid = al_get(lbl_to_bid, tgt);
        const auto segs = xa_be_x64_lv_jcc_segments(al_tail(rev_insts), lbl_to_bid, call_arity_m, nullptr);
        if (al_is_null(bid)) {
          return al_list(
            al_head(segs),
            int64_t{3},
            ((ret_mask & int64_t{49160}) | xa_be_x64_lv_call_use_mask(tgt, call_arity_m)),
            al_tail(segs)
          );
        } else {
          return al_list(al_head(segs), int64_t{2}, bid, al_tail(segs));
        }
      }
      case int64_t{21}:
      case int64_t{60}:
      {
        const auto segs = xa_be_x64_lv_jcc_segments(al_tail(rev_insts), lbl_to_bid, call_arity_m, nullptr);
        return al_list(
          al_head(segs),
          int64_t{3},
          al_if((op == int64_t{21}), [&]() { return ret_mask; }, [&]() { return int64_t{65535}; }),
          al_tail(segs)
        );
      }
      default: break;
    }
  }
  const auto segs = xa_be_x64_lv_jcc_segments(rev_insts, lbl_to_bid, call_arity_m, nullptr);
  return al_list(al_head(segs), int64_t{0}, int64_t{0}, al_tail(segs));
}

/// Precompute body and terminal transfers once so the sweeps visit only blocks and conditional edges.
[[nodiscard]] AlVal xa_be_x64_lv_prep_blks(auto blks_list, auto lbl_to_bid, auto call_arity_m, auto ret_mask, auto acc) {
  if (al_is_null(blks_list)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto b = al_head(blks_list);
    const auto rev_insts = al_at_c<2>(b);
    const auto ft_p = al_at_c<3>(b);
    const auto has_jcc = al_at_c<4>(b);
    if (al_truthy(has_jcc)) {
      const auto summary = xa_be_x64_lv_prep_jcc(rev_insts, lbl_to_bid, call_arity_m, ret_mask);
      const auto uk = al_head(summary);
      return xa_be_x64_lv_prep_blks(
        al_tail(blks_list),
        lbl_to_bid,
        call_arity_m,
        ret_mask,
        al_cons(std::vector<AlVal>{
          al_at_c<0>(b),
          al_at_c<1>(b),
          rev_insts,
          ft_p,
          (uk & int64_t{131071}),
          al_shr(uk, int64_t{17}),
          int64_t{4},
          al_tail(summary),
        }, acc)
      );
    } else {
      const auto last_ins = al_if(al_is_pair(rev_insts), [&]() { return al_head(rev_insts); }, [&]() { return nullptr; });
      const auto lop = al_if(al_is_null(last_ins), [&]() { return int64_t{-1}; }, [&]() { return al_head(last_ins); });
      if ((lop == int64_t{7}) || (lop == int64_t{8})) {
        const auto tgt = al_nth(int64_t{1}, last_ins);
        const auto tbid = al_get(lbl_to_bid, tgt);
        const auto uk = xa_be_x64_lv_body_ud(al_tail(rev_insts), int64_t{0}, int64_t{0}, call_arity_m);
        if (!al_is_null(tbid)) {
          return xa_be_x64_lv_prep_blks(
            al_tail(blks_list),
            lbl_to_bid,
            call_arity_m,
            ret_mask,
            al_cons(std::vector<AlVal>{
              al_at_c<0>(b),
              al_at_c<1>(b),
              rev_insts,
              nullptr,
              (uk & int64_t{131071}),
              al_shr(uk, int64_t{17}),
              int64_t{2},
              tbid,
            }, acc)
          );
        } else {
          return xa_be_x64_lv_prep_blks(
            al_tail(blks_list),
            lbl_to_bid,
            call_arity_m,
            ret_mask,
            al_cons(std::vector<AlVal>{
              al_at_c<0>(b),
              al_at_c<1>(b),
              rev_insts,
              nullptr,
              (uk & int64_t{131071}),
              al_shr(uk, int64_t{17}),
              int64_t{3},
              ((ret_mask & int64_t{49160}) | xa_be_x64_lv_call_use_mask(tgt, call_arity_m)),
            }, acc)
          );
        }
      } else if (lop == int64_t{21}) {
        const auto uk = xa_be_x64_lv_body_ud(al_tail(rev_insts), int64_t{0}, int64_t{0}, call_arity_m);
        return xa_be_x64_lv_prep_blks(
          al_tail(blks_list),
          lbl_to_bid,
          call_arity_m,
          ret_mask,
          al_cons(std::vector<AlVal>{
            al_at_c<0>(b),
            al_at_c<1>(b),
            rev_insts,
            nullptr,
            (uk & int64_t{131071}),
            al_shr(uk, int64_t{17}),
            int64_t{3},
            ret_mask,
          }, acc)
        );
      } else if (lop == int64_t{60}) {
        const auto uk = xa_be_x64_lv_body_ud(al_tail(rev_insts), int64_t{0}, int64_t{0}, call_arity_m);
        return xa_be_x64_lv_prep_blks(
          al_tail(blks_list),
          lbl_to_bid,
          call_arity_m,
          ret_mask,
          al_cons(std::vector<AlVal>{
            al_at_c<0>(b),
            al_at_c<1>(b),
            rev_insts,
            nullptr,
            (uk & int64_t{131071}),
            al_shr(uk, int64_t{17}),
            int64_t{3},
            int64_t{65535},
          }, acc)
        );
      } else {
        const auto uk = xa_be_x64_lv_body_ud(rev_insts, int64_t{0}, int64_t{0}, call_arity_m);
        return xa_be_x64_lv_prep_blks(
          al_tail(blks_list),
          lbl_to_bid,
          call_arity_m,
          ret_mask,
          al_cons(std::vector<AlVal>{
            al_at_c<0>(b),
            al_at_c<1>(b),
            rev_insts,
            ft_p,
            (uk & int64_t{131071}),
            al_shr(uk, int64_t{17}),
            int64_t{0},
            int64_t{0},
          }, acc)
        );
      }
    }
  }
}

/// Apply the precomputed straight-line transfer after the terminator or the last internal edge.
// local
[[nodiscard]] AlVal xa_be_x64_lv_block_in(auto blk, auto tail_in) {
  return (al_at_c<4>(blk) | (tail_in & (int64_t{131071} ^ al_at_c<5>(blk))));
}

/// Apply each cached conditional edge, threading ownership back to the descending block sweep.
// local
// !unique: live_in: !i64-vec
[[nodiscard]] AlVal xa_be_x64_lv_sweep_jcc(auto blks, auto i, auto nb, std::vector<int64_t> live_in, auto iter, auto chg, auto segs, auto live) {
  if (al_is_null(segs)) {
    const auto old = al_vec_ref(live_in, i);
    const auto new_in = xa_be_x64_lv_block_in(al_vec_ref(blks, i), live);
    if (new_in == al_if((old < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return old; })) {
      return xa_be_x64_lv_sweep(blks, al_fx_sub(i, int64_t{1}), nb, live_in, iter, chg);
    } else {
      return xa_be_x64_lv_sweep(
        blks,
        al_fx_sub(i, int64_t{1}),
        nb,
        al_vec_set(live_in, i, new_in),
        iter,
        true
      );
    }
  } else {
    const auto seg = al_head(segs);
    const auto uk = al_head(seg);
    const auto edge = al_tail(seg);
    const auto edge_in = al_if((edge < int64_t{0}), [&]() { return al_fx_sub(int64_t{-1}, edge); }, [&]() { return al_vec_ref(live_in, edge); });
    const auto v = ((uk & int64_t{131071}) | (live & (int64_t{131071} ^ al_shr(uk, int64_t{17}))));
    return xa_be_x64_lv_sweep_jcc(
      blks,
      i,
      nb,
      live_in,
      iter,
      chg,
      al_tail(segs),
      (int64_t{65536} | (v | al_if((edge_in < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return edge_in; })))
    );
  }
}

/// Sweep backwards using dense live-in masks. Keep the original update order and 24-sweep fail-closed bound.
// local
// !unique: live_in: !i64-vec
[[nodiscard]] AlVal xa_be_x64_lv_sweep(auto blks, auto i, auto nb, std::vector<int64_t> live_in, auto iter, auto chg) {
  if (i < int64_t{0}) {
    if (!al_truthy(chg)) {
      return live_in;
    } else if (iter >= int64_t{23}) {
      return nullptr;
    } else {
      return xa_be_x64_lv_sweep(
        blks,
        al_fx_sub(nb, int64_t{1}),
        nb,
        live_in,
        al_fx_add(iter, int64_t{1}),
        nullptr
      );
    }
  } else {
    const auto blk = al_vec_ref(blks, i);
    const auto tk0 = al_at_c<6>(blk);
    const auto ta0 = al_at_c<7>(blk);
    const auto mixed_p = (tk0 == int64_t{4});
    const auto tk = al_if(al_truthy(mixed_p), [&]() { return al_head(ta0); }, [&]() { return tk0; });
    const auto ta = al_if(al_truthy(mixed_p), [&]() { return al_nth(int64_t{1}, ta0); }, [&]() { return ta0; });
    const auto next = al_fx_add(i, int64_t{1});
    const auto raw = [&]() -> AlVal {
      const auto xar_case_k = tk;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{0}:
          {
            if (al_truthy(al_at_c<3>(blk)) && (next < nb)) {
              return al_vec_ref(live_in, next);
            } else {
              return int64_t{0};
            }
          }
          case int64_t{2}:
          {
            return al_vec_ref(live_in, ta);
          }
          default: break;
        }
      }
      return ta;
    }();
    const auto tail_in = al_if((raw < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return raw; });
    if (al_truthy(mixed_p)) {
      return xa_be_x64_lv_sweep_jcc(
        blks,
        i,
        nb,
        live_in,
        iter,
        chg,
        al_nth(int64_t{2}, ta0),
        tail_in
      );
    } else {
      const auto old = al_vec_ref(live_in, i);
      const auto new_in = xa_be_x64_lv_block_in(blk, tail_in);
      if (new_in == al_if((old < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return old; })) {
        return xa_be_x64_lv_sweep(blks, al_fx_sub(i, int64_t{1}), nb, live_in, iter, chg);
      } else {
        return xa_be_x64_lv_sweep(
          blks,
          al_fx_sub(i, int64_t{1}),
          nb,
          al_vec_set(live_in, i, new_in),
          iter,
          true
        );
      }
    }
  }
}

/// Solve from an untouched live-in table; retain unwritten lanes for the cold-call root analysis.
[[nodiscard]] AlVal xa_be_x64_lv_solve(auto blks, auto nb) {
  return xa_be_x64_lv_sweep(
    blks,
    al_fx_sub(nb, int64_t{1}),
    nb,
    al_i64_vec_make(nb, int64_t{-1}),
    int64_t{0},
    nullptr
  );
}

/// Check whether `ins` is a pure single-GPR-defining instruction safe to delete when its destination is dead
/// (respecting stack-only loads for non-faulting safety and requiring flags dead for flag-setting ops).
[[nodiscard]] AlVal xa_be_x64_lv_dead_def_p(auto ins, auto live) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      case int64_t{4}:
      case int64_t{14}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{56}:
      case int64_t{70}:
      case int64_t{141}:
      case int64_t{148}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        return ((!(d == int64_t{4})) &&
          (!(d == int64_t{5})) &&
          ((live & al_shl(int64_t{1}, d)) == int64_t{0}));
      }
      case int64_t{76}:
      case int64_t{140}:
      case int64_t{145}:
      {
        const auto d = al_nth(int64_t{2}, ins);
        return ((!(d == int64_t{4})) &&
          (!(d == int64_t{5})) &&
          ((live & al_shl(int64_t{1}, d)) == int64_t{0}));
      }
      case int64_t{2}:
      case int64_t{38}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{261}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        return ((al_nth(int64_t{2}, ins) == int64_t{5}) &&
          al_is_int(al_nth(int64_t{3}, ins)) &&
          (al_nth(int64_t{3}, ins) < int64_t{0}) &&
          (!(d == int64_t{4})) &&
          (!(d == int64_t{5})) &&
          ((live & al_shl(int64_t{1}, d)) == int64_t{0}));
      }
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{37}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{69}:
      case int64_t{77}:
      case int64_t{137}:
      case int64_t{183}:
      case int64_t{138}:
      case int64_t{207}:
      case int64_t{163}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        return ((!(d == int64_t{4})) &&
          (!(d == int64_t{5})) &&
          ((live & al_shl(int64_t{1}, d)) == int64_t{0}) &&
          ((live & int64_t{65536}) == int64_t{0}));
      }
      default: break;
    }
  }
  return nullptr;
}

/// Retarget a single-def producer instruction's destination GPR from `r` to `dst`, returning the rewritten
/// instruction (or `'drop` if `(1 dst dst)`), or nil when `ins` is not a retargetable producer of `r`.
[[nodiscard]] AlVal xa_be_x64_lv_retarget_prod(auto ins, auto r, auto dst, auto flag_free_only_p) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      {
        if (al_nth(int64_t{1}, ins) == r) {
          if (dst == al_nth(int64_t{2}, ins)) {
            return al_sym("drop");
          } else {
            return al_list(int64_t{1}, dst, al_nth(int64_t{2}, ins));
          }
        } else {
          return nullptr;
        }
      }
      case int64_t{4}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{56}:
      case int64_t{70}:
      case int64_t{80}:
      case int64_t{84}:
      case int64_t{93}:
      case int64_t{132}:
      {
        if (al_nth(int64_t{1}, ins) == r) {
          return al_list(op, dst, al_nth(int64_t{2}, ins));
        } else {
          return nullptr;
        }
      }
      case int64_t{2}:
      case int64_t{14}:
      case int64_t{38}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{261}:
      {
        if ((al_nth(int64_t{1}, ins) == r) &&
          (!((al_nth(int64_t{2}, ins) == int64_t{5}) &&
            al_is_int(al_nth(int64_t{3}, ins)) &&
            (al_nth(int64_t{3}, ins) >= int64_t{16})))) {
          return al_list(op, dst, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins));
        } else {
          return nullptr;
        }
      }
      case int64_t{145}:
      {
        if (al_nth(int64_t{2}, ins) == r) {
          return al_list(int64_t{145}, al_nth(int64_t{1}, ins), dst, al_nth(int64_t{3}, ins));
        } else {
          return nullptr;
        }
      }
      case int64_t{148}:
      {
        if (al_nth(int64_t{1}, ins) == r) {
          return al_list(
            int64_t{148},
            dst,
            al_nth(int64_t{2}, ins),
            al_nth(int64_t{3}, ins),
            al_nth(int64_t{4}, ins),
            al_nth(int64_t{5}, ins)
          );
        } else {
          return nullptr;
        }
      }
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{187}:
      case int64_t{120}:
      case int64_t{246}:
      case int64_t{247}:
      {
        if (al_nth(int64_t{1}, ins) == r) {
          const auto t4 = al_tail(al_tail(al_tail(al_tail(ins))));
          if (al_is_pair(t4)) {
            return al_list(op, dst, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins), al_head(t4));
          } else {
            return al_list(op, dst, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins));
          }
        } else {
          return nullptr;
        }
      }
      case int64_t{163}:
      {
        if ((!al_truthy(flag_free_only_p)) &&
          (al_nth(int64_t{1}, ins) == r) &&
          (al_nth(int64_t{2}, ins) == r)) {
          return al_list(int64_t{163}, dst, dst);
        } else {
          return nullptr;
        }
      }
      case int64_t{69}:
      case int64_t{78}:
      case int64_t{189}:
      case int64_t{139}:
      {
        if ((!al_truthy(flag_free_only_p)) && (al_nth(int64_t{1}, ins) == r)) {
          return al_list(op, dst, al_nth(int64_t{2}, ins));
        } else {
          return nullptr;
        }
      }
      case int64_t{77}:
      {
        if ((!al_truthy(flag_free_only_p)) && (al_nth(int64_t{1}, ins) == r)) {
          return al_list(int64_t{77}, dst, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins));
        } else {
          return nullptr;
        }
      }
      default: break;
    }
  }
  return nullptr;
}

/// Retarget a 2-op read-modify-write ALU instruction on `r` to operate on `dst` (when `dst` is not its rhs).
[[nodiscard]] AlVal xa_be_x64_lv_retarget_rmw(auto ins, auto r, auto dst) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      {
        if (al_nth(int64_t{1}, ins) == r) {
          return al_list(op, dst, al_nth(int64_t{2}, ins));
        } else {
          return nullptr;
        }
      }
      case int64_t{61}:
      case int64_t{62}:
      {
        if (al_nth(int64_t{1}, ins) == r) {
          return al_list(op, dst);
        } else {
          return nullptr;
        }
      }
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{37}:
      {
        if ((al_nth(int64_t{1}, ins) == r) && (!(al_nth(int64_t{2}, ins) == dst))) {
          return al_list(
            op,
            dst,
            al_if((al_nth(int64_t{2}, ins) == r), [&]() { return dst; }, [&]() { return al_nth(int64_t{2}, ins); })
          );
        } else {
          return nullptr;
        }
      }
      default: break;
    }
  }
  return nullptr;
}

/// Extract the read GPR bitmask of a flag-free producer instruction (for 1-instruction commute hazard check).
[[nodiscard]] AlVal xa_be_x64_lv_prod_use_mask(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      case int64_t{2}:
      case int64_t{14}:
      case int64_t{38}:
      case int64_t{56}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{261}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{2}, ins));
      }
      case int64_t{145}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{3}, ins));
      }
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{187}:
      case int64_t{120}:
      case int64_t{148}:
      case int64_t{246}:
      case int64_t{247}:
      {
        return (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins)));
      }
      default: break;
    }
  }
  return int64_t{0};
}

/// Fold `(14 r base disp)` into a directly following memory op `ins1` whose base is `r` (when `r` is dead after `ins1`,
/// even when `dst != r`), returning the folded memory op or nil.
[[nodiscard]] AlVal xa_be_x64_lv_fold_lea_mem(auto r, auto base, auto disp, auto ins1) {
  const auto op1 = al_head(ins1);
  if (((op1 == int64_t{2}) ||
      (op1 == int64_t{38}) ||
      (op1 == int64_t{135}) ||
      (op1 == int64_t{143}) ||
      (op1 == int64_t{245}) ||
      (op1 == int64_t{261})) &&
    (al_nth(int64_t{2}, ins1) == r)) {
    const auto sum = (disp + al_nth(int64_t{3}, ins1));
    if (al_truthy(xa_be_x64_i32_fits(sum)) && (!((base == int64_t{5}) && (sum < int64_t{0})))) {
      return al_list(op1, al_nth(int64_t{1}, ins1), base, sum);
    } else {
      return nullptr;
    }
  } else if (((op1 == int64_t{3}) ||
      (op1 == int64_t{39}) ||
      (op1 == int64_t{136}) ||
      (op1 == int64_t{144})) &&
    (al_nth(int64_t{1}, ins1) == r) &&
    (!(al_nth(int64_t{3}, ins1) == r))) {
    const auto sum = (disp + al_nth(int64_t{2}, ins1));
    if (al_truthy(xa_be_x64_i32_fits(sum)) && (!((base == int64_t{5}) && (sum < int64_t{0})))) {
      return al_list(op1, base, sum, al_nth(int64_t{3}, ins1));
    } else {
      return nullptr;
    }
  } else if (((op1 == int64_t{40}) ||
      (op1 == int64_t{42}) ||
      (op1 == int64_t{44}) ||
      (op1 == int64_t{187}) ||
      (op1 == int64_t{120}) ||
      (op1 == int64_t{246}) ||
      (op1 == int64_t{247})) &&
    (al_nth(int64_t{2}, ins1) == r) &&
    (!(al_nth(int64_t{3}, ins1) == r)) &&
    al_truthy(xa_be_x64_sib_regs_ok_p(base, al_nth(int64_t{3}, ins1)))) {
    const auto t4 = al_tail(al_tail(al_tail(al_tail(ins1))));
    const auto disp2 = al_if(al_is_pair(t4), [&]() { return al_head(t4); }, [&]() { return int64_t{0}; });
    const auto sum = (disp + disp2);
    if (al_truthy(xa_be_x64_i32_fits(sum)) && (!((base == int64_t{5}) && (sum < int64_t{0})))) {
      if (sum == int64_t{0}) {
        return al_list(op1, al_nth(int64_t{1}, ins1), base, al_nth(int64_t{3}, ins1));
      } else {
        return al_list(op1, al_nth(int64_t{1}, ins1), base, al_nth(int64_t{3}, ins1), sum);
      }
    } else {
      return nullptr;
    }
  } else if (((op1 == int64_t{41}) ||
      (op1 == int64_t{43}) ||
      (op1 == int64_t{45}) ||
      (op1 == int64_t{188}) ||
      (op1 == int64_t{248})) &&
    (al_nth(int64_t{1}, ins1) == r) &&
    (!(al_nth(int64_t{2}, ins1) == r)) &&
    (!(al_nth(int64_t{3}, ins1) == r)) &&
    al_truthy(xa_be_x64_sib_regs_ok_p(base, al_nth(int64_t{2}, ins1)))) {
    const auto t4 = al_tail(al_tail(al_tail(al_tail(ins1))));
    const auto disp2 = al_if(al_is_pair(t4), [&]() { return al_head(t4); }, [&]() { return int64_t{0}; });
    const auto sum = (disp + disp2);
    if (al_truthy(xa_be_x64_i32_fits(sum)) && (!((base == int64_t{5}) && (sum < int64_t{0})))) {
      if (sum == int64_t{0}) {
        return al_list(op1, base, al_nth(int64_t{2}, ins1), al_nth(int64_t{3}, ins1));
      } else {
        return al_list(op1, base, al_nth(int64_t{2}, ins1), al_nth(int64_t{3}, ins1), sum);
      }
    } else {
      return nullptr;
    }
  } else if ((op1 == int64_t{148}) &&
    (al_nth(int64_t{2}, ins1) == r) &&
    (!(al_nth(int64_t{3}, ins1) == r)) &&
    al_truthy(xa_be_x64_sib_regs_ok_p(base, al_nth(int64_t{3}, ins1)))) {
    const auto sum = (disp + al_nth(int64_t{5}, ins1));
    if (al_truthy(xa_be_x64_i32_fits(sum)) && (!((base == int64_t{5}) && (sum < int64_t{0})))) {
      return al_list(
        int64_t{148},
        al_nth(int64_t{1}, ins1),
        base,
        al_nth(int64_t{3}, ins1),
        al_nth(int64_t{4}, ins1),
        sum
      );
    } else {
      return nullptr;
    }
  } else {
    return xa_be_x64_lv_fold_lea_idx(r, base, disp, ins1);
  }
}

/// True when the value a `lea r, ...` leaves in `r` is dead after memory op `o0` (`l0` = live after `o0`): `r` is not
/// live there, or `o0` is a load or `lea-sib` overwriting `r` after forming its address from it.
[[nodiscard]] AlVal xa_be_x64_lv_lea_dies_p(auto r, auto o0, auto l0) {
  return al_or(
    ((l0 & al_shl(int64_t{1}, r)) == int64_t{0}),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(o0),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto xar_case_k = al_head(o0);
            if (al_is_int(xar_case_k)) {
              switch (al_int(xar_case_k)) {
                case int64_t{2}:
                case int64_t{38}:
                case int64_t{135}:
                case int64_t{143}:
                case int64_t{245}:
                case int64_t{261}:
                case int64_t{40}:
                case int64_t{42}:
                case int64_t{44}:
                case int64_t{187}:
                case int64_t{120}:
                case int64_t{148}:
                case int64_t{246}:
                case int64_t{247}:
                {
                  return (al_nth(int64_t{1}, o0) == r);
                }
                default: break;
              }
            }
            return nullptr;
          }();
        }
      );
    }
  );
}

/// Index scale (1, 4 or 8) of indexed load or store opcode `op`, or 0 for any other opcode.
// local
[[nodiscard]] AlVal xa_be_x64_lv_idx_scale(auto op) {
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{40}:
      case int64_t{41}:
      case int64_t{187}:
      case int64_t{188}:
      case int64_t{246}:
      case int64_t{247}:
      case int64_t{248}:
      {
        return int64_t{1};
      }
      case int64_t{42}:
      case int64_t{43}:
      case int64_t{120}:
      {
        return int64_t{4};
      }
      case int64_t{44}:
      case int64_t{45}:
      {
        return int64_t{8};
      }
      default: break;
    }
  }
  return int64_t{0};
}

/// Fold `(14 r base disp)` into a directly following indexed load, store or `lea-sib` `ins1` that uses `r` only as its
/// index (the caller proves `r` dead after `ins1`): `[b + (base + disp) * sc + d2]` is `[b + base * sc + (d2 + disp * sc)]`
/// in wrapping 64-bit address arithmetic. The new index is never rsp, rbp or r11 and the memory base is never rbp, so no
/// frame-slot access shape changes. Returns the folded instruction or nil.
// local
[[nodiscard]] AlVal xa_be_x64_lv_fold_lea_idx(auto r, auto base, auto disp, auto ins1) {
  const auto op1 = al_head(ins1);
  const auto sc = al_if((op1 == int64_t{148}), [&]() { return al_shl(int64_t{1}, al_nth(int64_t{4}, ins1)); }, [&]() { return xa_be_x64_lv_idx_scale(op1); });
  if ((sc == int64_t{0}) ||
    (base == int64_t{4}) ||
    (base == int64_t{5}) ||
    (base == int64_t{11}) ||
    (!al_is_int(disp))) {
    return nullptr;
  } else if (((op1 == int64_t{40}) ||
      (op1 == int64_t{42}) ||
      (op1 == int64_t{44}) ||
      (op1 == int64_t{187}) ||
      (op1 == int64_t{120}) ||
      (op1 == int64_t{246}) ||
      (op1 == int64_t{247})) &&
    (al_nth(int64_t{3}, ins1) == r) &&
    (!(al_nth(int64_t{2}, ins1) == r)) &&
    (!(al_nth(int64_t{2}, ins1) == int64_t{5})) &&
    al_truthy(xa_be_x64_sib_regs_ok_p(al_nth(int64_t{2}, ins1), base))) {
    const auto sum = (xa_idx_disp(ins1) + (disp * sc));
    if (!al_truthy(xa_be_x64_i32_fits(sum))) {
      return nullptr;
    } else if (sum == int64_t{0}) {
      return al_list(op1, al_nth(int64_t{1}, ins1), al_nth(int64_t{2}, ins1), base);
    } else {
      return al_list(op1, al_nth(int64_t{1}, ins1), al_nth(int64_t{2}, ins1), base, sum);
    }
  } else if (((op1 == int64_t{41}) ||
      (op1 == int64_t{43}) ||
      (op1 == int64_t{45}) ||
      (op1 == int64_t{188}) ||
      (op1 == int64_t{248})) &&
    (al_nth(int64_t{2}, ins1) == r) &&
    (!(al_nth(int64_t{1}, ins1) == r)) &&
    (!(al_nth(int64_t{3}, ins1) == r)) &&
    (!(al_nth(int64_t{1}, ins1) == int64_t{5})) &&
    al_truthy(xa_be_x64_sib_regs_ok_p(al_nth(int64_t{1}, ins1), base))) {
    const auto sum = (xa_idx_disp(ins1) + (disp * sc));
    if (!al_truthy(xa_be_x64_i32_fits(sum))) {
      return nullptr;
    } else if (sum == int64_t{0}) {
      return al_list(op1, al_nth(int64_t{1}, ins1), base, al_nth(int64_t{3}, ins1));
    } else {
      return al_list(op1, al_nth(int64_t{1}, ins1), base, al_nth(int64_t{3}, ins1), sum);
    }
  } else if ((op1 == int64_t{148}) &&
    (al_nth(int64_t{3}, ins1) == r) &&
    (!(al_nth(int64_t{2}, ins1) == r)) &&
    (!(al_nth(int64_t{2}, ins1) == int64_t{5})) &&
    al_truthy(xa_be_x64_sib_regs_ok_p(al_nth(int64_t{2}, ins1), base))) {
    const auto sum = (al_nth(int64_t{5}, ins1) + (disp * sc));
    if (al_truthy(xa_be_x64_i32_fits(sum))) {
      return al_list(
        int64_t{148},
        al_nth(int64_t{1}, ins1),
        al_nth(int64_t{2}, ins1),
        base,
        al_nth(int64_t{4}, ins1),
        sum
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Check whether a flag-free instruction `ins` touches (reads or writes) register `r` (for `setcc+cmovcc` collapse).
[[nodiscard]] AlVal xa_be_x64_lv_transp_touches_p(auto ins, auto r) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{4}:
      case int64_t{15}:
      case int64_t{16}:
      {
        return (al_nth(int64_t{1}, ins) == r);
      }
      case int64_t{1}:
      case int64_t{2}:
      case int64_t{14}:
      case int64_t{38}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{261}:
      {
        return ((al_nth(int64_t{1}, ins) == r) || (al_nth(int64_t{2}, ins) == r));
      }
      case int64_t{148}:
      {
        return ((al_nth(int64_t{1}, ins) == r) ||
          (al_nth(int64_t{2}, ins) == r) ||
          (al_nth(int64_t{3}, ins) == r));
      }
      default: break;
    }
  }
  return true;
}

/// Check whether `ins` is a pure flag-free GPR/load op safe to keep across `setcc+movzx+test+cmovcc` collapse.
[[nodiscard]] AlVal xa_be_x64_lv_cmov_transp_p(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      case int64_t{2}:
      case int64_t{4}:
      case int64_t{14}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{38}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{261}:
      case int64_t{148}:
      {
        return true;
      }
      default: break;
    }
  }
  return nullptr;
}

/// Scan up to `rem` flag-transparent instructions after `test r, r` to find a `(76 "e"|"ne" dst src)` with flags dead.
[[nodiscard]] AlVal xa_be_x64_lv_find_cmov_post(auto xs, auto ls, auto rem, auto post_acc) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto x = al_head(xs);
    const auto lx = al_head(ls);
    const auto op = al_head(x);
    if ((op == int64_t{76}) &&
      (al_equal(al_nth(int64_t{1}, x), "e") || al_equal(al_nth(int64_t{1}, x), "ne")) &&
      ((lx & int64_t{65536}) == int64_t{0})) {
      return al_list(al_reverse(post_acc), x, lx, al_tail(xs), al_tail(ls));
    } else if ((rem > int64_t{0}) && al_truthy(xa_be_x64_lv_cmov_transp_p(x))) {
      return xa_be_x64_lv_find_cmov_post(
        al_tail(xs),
        al_tail(ls),
        al_fx_sub(rem, int64_t{1}),
        al_cons(x, post_acc)
      );
    } else {
      return nullptr;
    }
  }
}

/// Scan up to `rem` flag-transparent instructions (not touching `r`) after `movzx-rb r` to find `(28 r r)` + `cmovcc`.
[[nodiscard]] AlVal xa_be_x64_lv_find_cmov_pre(auto r, auto xs, auto ls, auto rem, auto pre_acc) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto x = al_head(xs);
    const auto lx = al_head(ls);
    const auto op = al_head(x);
    if ((op == int64_t{28}) &&
      (al_nth(int64_t{1}, x) == r) &&
      (al_nth(int64_t{2}, x) == r) &&
      ((lx & al_shl(int64_t{1}, r)) == int64_t{0})) {
      const auto post = xa_be_x64_lv_find_cmov_post(al_tail(xs), al_tail(ls), int64_t{2}, nullptr);
      if (al_is_null(post)) {
        return nullptr;
      } else {
        return al_cons(al_reverse(pre_acc), post);
      }
    } else if ((rem > int64_t{0}) &&
      al_truthy(xa_be_x64_lv_cmov_transp_p(x)) &&
      (!(al_truthy(xa_be_x64_lv_transp_touches_p(x, r))))) {
      return xa_be_x64_lv_find_cmov_pre(
        r,
        al_tail(xs),
        al_tail(ls),
        al_fx_sub(rem, int64_t{1}),
        al_cons(x, pre_acc)
      );
    } else {
      return nullptr;
    }
  }
}

/// Prepend a reversed list of rewritten instructions onto `(out . out-lives)` recomputing exact live-after masks.
[[nodiscard]] AlVal xa_be_x64_lv_prepend_rewritten(auto rev_xs, auto live, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  if (al_is_null(rev_xs)) {
    return al_list(live, out, out_lives);
  } else {
    const auto x = al_head(rev_xs);
    const auto nl = xa_be_x64_lv_step(x, live, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
    return xa_be_x64_lv_prepend_rewritten(
      al_tail(rev_xs),
      nl,
      al_cons(x, out),
      al_cons(live, out_lives),
      lbl_to_bid,
      live_in_m,
      call_arity_m,
      ret_mask
    );
  }
}

/// Return the bitmask of GPRs read or written by a straight-line instruction allowed inside spill-cache promotion, or -1 if disallowed.
[[nodiscard]] AlVal xa_be_x64_lv_sc_rw_mask(auto ins, auto off) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      case int64_t{22}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{28}:
      case int64_t{263}:
      case int64_t{37}:
      case int64_t{56}:
      case int64_t{77}:
      case int64_t{163}:
      {
        return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)));
      }
      case int64_t{4}:
      case int64_t{10}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{13}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{70}:
      case int64_t{141}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{1}, ins));
      }
      case int64_t{71}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{2}, ins));
      }
      case int64_t{150}:
      {
        return int64_t{0};
      }
      case int64_t{2}:
      case int64_t{38}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{261}:
      {
        return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)));
      }
      case int64_t{14}:
      {
        if ((al_nth(int64_t{2}, ins) == int64_t{5}) && (al_nth(int64_t{3}, ins) < int64_t{0})) {
          return int64_t{-1};
        } else {
          return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)));
        }
      }
      case int64_t{3}:
      case int64_t{39}:
      case int64_t{136}:
      case int64_t{144}:
      {
        if ((al_nth(int64_t{1}, ins) == int64_t{5}) &&
          (al_nth(int64_t{2}, ins) <= al_fx_add(off, int64_t{7})) &&
          (al_nth(int64_t{2}, ins) >= al_fx_sub(off, int64_t{7}))) {
          return int64_t{-1};
        } else {
          return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins)));
        }
      }
      case int64_t{142}:
      {
        if ((al_nth(int64_t{1}, ins) == int64_t{5}) &&
          (al_nth(int64_t{2}, ins) <= al_fx_add(off, int64_t{7})) &&
          (al_nth(int64_t{2}, ins) >= al_fx_sub(off, int64_t{7}))) {
          return int64_t{-1};
        } else {
          return al_shl(int64_t{1}, al_nth(int64_t{1}, ins));
        }
      }
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{187}:
      case int64_t{120}:
      case int64_t{246}:
      case int64_t{247}:
      {
        return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins))));
      }
      case int64_t{196}:
      case int64_t{197}:
      case int64_t{210}:
      {
        return (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins)));
      }
      case int64_t{211}:
      {
        if ((al_nth(int64_t{1}, ins) == int64_t{5}) || (al_nth(int64_t{2}, ins) == int64_t{5})) {
          return int64_t{-1};
        } else {
          return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)));
        }
      }
      case int64_t{148}:
      {
        if ((al_nth(int64_t{2}, ins) == int64_t{5}) && (al_nth(int64_t{5}, ins) < int64_t{0})) {
          return int64_t{-1};
        } else {
          return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins))));
        }
      }
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{190}:
      case int64_t{248}:
      {
        if (al_nth(int64_t{1}, ins) == int64_t{5}) {
          return int64_t{-1};
        } else {
          return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins))));
        }
      }
      case int64_t{76}:
      {
        return (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins)));
      }
      case int64_t{140}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{2}, ins));
      }
      case int64_t{145}:
      {
        return (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins)));
      }
      default: break;
    }
  }
  return int64_t{-1};
}

/// Pick a free caller-saved GPR from `(10 0 1 2 6 7 8 9)` not set in `busy-m`, preferring `pref` when eligible.
[[nodiscard]] AlVal xa_be_x64_lv_pick_free_sc(auto pref, auto busy_m, auto cands) {
  if ((pref >= int64_t{0}) &&
    ((pref == int64_t{0}) ||
      (pref == int64_t{1}) ||
      (pref == int64_t{2}) ||
      (pref == int64_t{6}) ||
      (pref == int64_t{7}) ||
      (pref == int64_t{8}) ||
      (pref == int64_t{9}) ||
      (pref == int64_t{10})) &&
    ((busy_m & al_shl(int64_t{1}, pref)) == int64_t{0})) {
    return pref;
  } else if (al_is_null(cands)) {
    return int64_t{-1};
  } else if ((busy_m & al_shl(int64_t{1}, al_head(cands))) == int64_t{0}) {
    return al_head(cands);
  } else {
    return xa_be_x64_lv_pick_free_sc(int64_t{-1}, busy_m, al_tail(cands));
  }
}

/// Scan up to `steps` straight-line instructions after `(3 5 off 11)` for a reload `(2 r_use 5 off)` where a free
/// caller-saved GPR can cache `[rbp+off]` in place of `r11`, avoiding the store-to-load reload stall.
[[nodiscard]] AlVal xa_be_x64_lv_sc_find(auto xs, auto ls, auto off, auto steps, auto busy_m, auto mid_rev) {
  if (al_is_null(xs) || (steps <= int64_t{0})) {
    return nullptr;
  } else {
    const auto x = al_head(xs);
    const auto lx = al_head(ls);
    const auto xop = al_head(x);
    if ((xop == int64_t{2}) &&
      (al_nth(int64_t{2}, x) == int64_t{5}) &&
      (al_nth(int64_t{3}, x) == off) &&
      (!(al_nth(int64_t{1}, x) == int64_t{4})) &&
      (!(al_nth(int64_t{1}, x) == int64_t{5}))) {
      const auto r_use = al_nth(int64_t{1}, x);
      const auto rf = xa_be_x64_lv_pick_free_sc(
        r_use,
        busy_m,
        sexp(
          int64_t{10},
          int64_t{0},
          int64_t{1},
          int64_t{2},
          int64_t{6},
          int64_t{7},
          int64_t{8},
          int64_t{9}
        )
      );
      if (rf < int64_t{0}) {
        return nullptr;
      } else {
        return al_list(rf, r_use, mid_rev, lx, al_tail(xs), al_tail(ls));
      }
    } else {
      const auto rw = xa_be_x64_lv_sc_rw_mask(x, off);
      if (rw < int64_t{0}) {
        return nullptr;
      } else {
        return xa_be_x64_lv_sc_find(
          al_tail(xs),
          al_tail(ls),
          off,
          al_fx_sub(steps, int64_t{1}),
          (busy_m | (lx | rw)),
          al_cons(x, mid_rev)
        );
      }
    }
  }
}

/// Try Rule 5/5b/5c/6 when the next emitted instruction `o0` is a register move `(1 dst r)` with `r` dead in `l0`,
/// True when `ins` is the `movsxd dst, r11d` second half of a Wave 4A-3 caller-stack `raw-i32` load pair.
// local
[[nodiscard]] AlVal xa_be_x64_lv_stk_i32_p(auto ins, auto rem) {
  return (al_is_pair(ins) &&
    (al_head(ins) == int64_t{145}) &&
    (al_nth(int64_t{1}, ins) == int64_t{32}) &&
    (al_nth(int64_t{3}, ins) == int64_t{11}) &&
    al_is_pair(rem) &&
    al_is_pair(al_head(rem)) &&
    (al_head(al_head(rem)) == int64_t{135}) &&
    (al_nth(int64_t{1}, al_head(rem)) == int64_t{11}) &&
    (al_nth(int64_t{2}, al_head(rem)) == int64_t{5}) &&
    al_is_int(al_nth(int64_t{3}, al_head(rem))) &&
    (al_nth(int64_t{3}, al_head(rem)) >= int64_t{16}));
}

/// True when any leaf-clone tagged `div`/`idiv` (`(65|66 rd (xa-div nm aloc bloc))`) within `steps` instructions of `xs`
/// names `(gpr . r)` as its AIR operand location, so copy-retargeting must not eliminate the write to `r`.
// local
[[nodiscard]] AlVal xa_be_x64_lv_div_tag_uses_p(auto xs, auto r, auto steps) {
  if (al_is_null(xs) || (steps <= int64_t{0})) {
    return nullptr;
  } else {
    const auto x = al_head(xs);
    const auto op = al_head(x);
    if (op == int64_t{50}) {
      return xa_be_x64_lv_div_tag_uses_p(al_tail(xs), r, steps);
    } else if ((op == int64_t{0}) || (op == int64_t{7}) || (op == int64_t{8})) {
      return nullptr;
    } else if (((op == int64_t{65}) || (op == int64_t{66})) && al_is_pair(al_tail(al_tail(x)))) {
      const auto tag = al_nth(int64_t{2}, x);
      if (al_is_pair(tag) &&
        al_eq(al_head(tag), al_sym("xa-div")) &&
        (al_equal(al_nth(int64_t{2}, tag), al_cons(al_sym("gpr"), r)) ||
          al_equal(al_nth(int64_t{3}, tag), al_cons(al_sym("gpr"), r)))) {
        return true;
      } else {
        return xa_be_x64_lv_div_tag_uses_p(al_tail(xs), r, al_fx_sub(steps, int64_t{1}));
      }
    } else {
      return xa_be_x64_lv_div_tag_uses_p(al_tail(xs), r, al_fx_sub(steps, int64_t{1}));
    }
  }
}

/// returning `(list next-rem nlive new-out new-lives)` or nil.
[[nodiscard]] AlVal xa_be_x64_lv_try_mov_next(auto ins, auto op, auto rem, auto o0, auto l0, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  const auto dst = al_nth(int64_t{1}, o0);
  const auto r = al_nth(int64_t{2}, o0);
  if ((dst == r) ||
    (dst == int64_t{4}) ||
    (dst == int64_t{5}) ||
    (r == int64_t{4}) ||
    (r == int64_t{5}) ||
    (!((l0 & al_shl(int64_t{1}, r)) == int64_t{0})) ||
    al_truthy(xa_be_x64_lv_div_tag_uses_p(al_tail(out), r, int64_t{12}))) {
    return nullptr;
  } else {
    const auto rw1 = al_if(al_truthy(xa_be_x64_lv_stk_i32_p(ins, rem)), [&]() { return nullptr; }, [&]() { return xa_be_x64_lv_retarget_prod(ins, r, dst, nullptr); });
    if (!al_is_null(rw1)) {
      if (al_eq(rw1, al_sym("drop"))) {
        return al_list(rem, l0, al_tail(out), al_tail(out_lives));
      } else {
        const auto nlive = xa_be_x64_lv_step(rw1, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
        return al_list(rem, nlive, al_cons(rw1, al_tail(out)), al_cons(l0, al_tail(out_lives)));
      }
    } else if (((op == int64_t{23}) ||
        (op == int64_t{25}) ||
        (op == int64_t{26}) ||
        (op == int64_t{27}) ||
        (op == int64_t{37})) &&
      (al_nth(int64_t{1}, ins) == r) &&
      (al_nth(int64_t{2}, ins) == dst)) {
      const auto nins = al_list(op, dst, r);
      const auto nlive = xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
      return al_list(rem, nlive, al_cons(nins, al_tail(out)), al_cons(l0, al_tail(out_lives)));
    } else if (((op == int64_t{11}) || (op == int64_t{12})) &&
      (al_nth(int64_t{1}, ins) == r) &&
      ((l0 & int64_t{65536}) == int64_t{0}) &&
      (!(al_is_pair(rem) &&
        (al_head(al_head(rem)) == int64_t{15}) &&
        (al_nth(int64_t{1}, al_head(rem)) == r))) &&
      al_truthy([&]() -> AlVal {
        const auto disp = al_if((op == int64_t{11}), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_fx_sub(int64_t{0}, al_nth(int64_t{2}, ins)); });
        return xa_be_x64_i32_fits(disp);
      }())) {
      const auto disp = al_if((op == int64_t{11}), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_fx_sub(int64_t{0}, al_nth(int64_t{2}, ins)); });
      const auto nins = al_if((disp == int64_t{0}), [&]() { return al_list(int64_t{1}, dst, r); }, [&]() { return al_list(int64_t{14}, dst, r, disp); });
      const auto nlive = xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
      return al_list(rem, nlive, al_cons(nins, al_tail(out)), al_cons(l0, al_tail(out_lives)));
    } else if ((op == int64_t{23}) &&
      (al_nth(int64_t{1}, ins) == r) &&
      ((l0 & int64_t{65536}) == int64_t{0}) &&
      al_truthy([&]() -> AlVal {
        const auto s = al_nth(int64_t{2}, ins);
        return ((!(s == int64_t{4})) &&
          (!(s == int64_t{5})) &&
          ((!((r & int64_t{7}) == int64_t{4})) || (!((s & int64_t{7}) == int64_t{4}))));
      }())) {
      const auto s = al_nth(int64_t{2}, ins);
      const auto swp = ((s & int64_t{7}) == int64_t{4});
      const auto nins = al_list(
        int64_t{148},
        dst,
        al_if(al_truthy(swp), [&]() { return s; }, [&]() { return r; }),
        al_if(al_truthy(swp), [&]() { return r; }, [&]() { return s; }),
        int64_t{0},
        int64_t{0}
      );
      const auto nlive = xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
      return al_list(rem, nlive, al_cons(nins, al_tail(out)), al_cons(l0, al_tail(out_lives)));
    } else if ((op == int64_t{4}) || (op == int64_t{15}) || (op == int64_t{16})) {
      return xa_be_x64_lv_fold_const_swap(
        ins,
        op,
        rem,
        o0,
        out,
        out_lives,
        lbl_to_bid,
        live_in_m,
        call_arity_m,
        ret_mask
      );
    } else if (al_is_pair(rem)) {
      const auto alu_rw = xa_be_x64_lv_retarget_rmw(ins, r, dst);
      if (al_is_null(alu_rw) || al_truthy(xa_be_x64_lv_stk_i32_p(al_head(rem), al_tail(rem)))) {
        return nullptr;
      } else {
        const auto prod_rw = xa_be_x64_lv_retarget_prod(al_head(rem), r, dst, nullptr);
        if (al_is_null(prod_rw)) {
          return nullptr;
        } else {
          const auto l_mid = xa_be_x64_lv_step(alu_rw, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
          if (al_eq(prod_rw, al_sym("drop"))) {
            return al_list(
              al_tail(rem),
              l_mid,
              al_cons(alu_rw, al_tail(out)),
              al_cons(l0, al_tail(out_lives))
            );
          } else {
            const auto l_pre = xa_be_x64_lv_step(prod_rw, l_mid, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            return al_list(
              al_tail(rem),
              l_pre,
              al_cons(prod_rw, al_cons(alu_rw, al_tail(out))),
              al_cons(l_mid, al_cons(l0, al_tail(out_lives)))
            );
          }
        }
      }
    } else {
      return nullptr;
    }
  }
}

/// Destination GPR written by a retargetable single-def producer instruction, or -1 otherwise.
// local
[[nodiscard]] AlVal xa_be_x64_lv_prod_dst(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      case int64_t{2}:
      case int64_t{4}:
      case int64_t{14}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{38}:
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{56}:
      case int64_t{69}:
      case int64_t{70}:
      case int64_t{77}:
      case int64_t{78}:
      case int64_t{80}:
      case int64_t{84}:
      case int64_t{93}:
      case int64_t{120}:
      case int64_t{132}:
      case int64_t{135}:
      case int64_t{139}:
      case int64_t{143}:
      case int64_t{148}:
      case int64_t{187}:
      case int64_t{189}:
      case int64_t{245}:
      case int64_t{246}:
      case int64_t{247}:
      case int64_t{261}:
      {
        return al_nth(int64_t{1}, ins);
      }
      case int64_t{163}:
      {
        if (al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins)) {
          return al_nth(int64_t{1}, ins);
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{145}:
      {
        return al_nth(int64_t{2}, ins);
      }
      default: break;
    }
  }
  return int64_t{-1};
}

/// Scan up to 3 independent straight-line ops past `ins` (producing `r`) for a terminal `(1 dst r)` with `r` dead,
/// retargeting `ins` in place without reordering loads/stores. Returns `(list nlive new-out new-lives)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_lv_retarget_scan(auto ins, auto r, auto xs, auto ls, auto touched, auto steps, auto mid_rev, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto x = al_head(xs);
    const auto lx = al_head(ls);
    if (al_is_pair(mid_rev) &&
      (al_head(x) == int64_t{1}) &&
      (al_nth(int64_t{2}, x) == r) &&
      al_truthy([&]() -> AlVal {
        const auto dst = al_nth(int64_t{1}, x);
        return ((!(dst == r)) &&
          (!(dst == int64_t{4})) &&
          (!(dst == int64_t{5})) &&
          ((lx & al_shl(int64_t{1}, r)) == int64_t{0}) &&
          ((touched & (al_shl(int64_t{1}, r) | al_shl(int64_t{1}, dst))) == int64_t{0}));
      }())) {
      const auto rw = xa_be_x64_lv_retarget_prod(ins, r, al_nth(int64_t{1}, x), nullptr);
      if (al_is_null(rw)) {
        return nullptr;
      } else {
        const auto all_rev = al_if(al_eq(rw, al_sym("drop")), [&]() { return mid_rev; }, [&]() { return xa_append_fast(mid_rev, al_list(rw)); });
        return xa_be_x64_lv_prepend_rewritten(
          all_rev,
          lx,
          al_tail(xs),
          al_tail(ls),
          lbl_to_bid,
          live_in_m,
          call_arity_m,
          ret_mask
        );
      }
    } else if (steps <= int64_t{0}) {
      return nullptr;
    } else {
      const auto mw = xa_be_x64_lv_straight_rw_mask(x);
      if ((mw < int64_t{0}) || (!((mw & al_shl(int64_t{1}, r)) == int64_t{0}))) {
        return nullptr;
      } else {
        return xa_be_x64_lv_retarget_scan(
          ins,
          r,
          al_tail(xs),
          al_tail(ls),
          (touched | mw),
          al_fx_sub(steps, int64_t{1}),
          al_cons(x, mid_rev),
          lbl_to_bid,
          live_in_m,
          call_arity_m,
          ret_mask
        );
      }
    }
  }
}

/// Try Rule 5d/7 (1-op add/sub->lea commute past `o0`, or in-place producer retarget across 1..3 independent ops),
/// returning `(list nlive new-out new-lives)` or nil.
[[nodiscard]] AlVal xa_be_x64_lv_try_mov_next2(auto ins, auto op, auto rem, auto o0, auto o1, auto l1, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  const auto op0 = al_head(o0);
  const auto dst = al_if(al_is_pair(o1), [&]() { return al_nth(int64_t{1}, o1); }, [&]() { return int64_t{-1}; });
  const auto r = al_if(al_is_pair(o1), [&]() { return al_nth(int64_t{2}, o1); }, [&]() { return int64_t{-1}; });
  if (al_is_pair(o1) &&
    (al_head(o1) == int64_t{1}) &&
    (!(dst == r)) &&
    (!(dst == int64_t{4})) &&
    (!(dst == int64_t{5})) &&
    (!(r == int64_t{4})) &&
    (!(r == int64_t{5})) &&
    ((l1 & al_shl(int64_t{1}, r)) == int64_t{0}) &&
    ((op == int64_t{11}) || (op == int64_t{12})) &&
    (al_nth(int64_t{1}, ins) == r) &&
    (!(al_is_pair(rem) &&
      (al_head(al_head(rem)) == int64_t{15}) &&
      (al_nth(int64_t{1}, al_head(rem)) == r))) &&
    ((l1 & int64_t{65536}) == int64_t{0}) &&
    ((op0 == int64_t{1}) || (op0 == int64_t{2}) || (op0 == int64_t{4}) || (op0 == int64_t{14})) &&
    (!(al_nth(int64_t{1}, o0) == r)) &&
    (!(al_nth(int64_t{1}, o0) == dst)) &&
    ((op0 == int64_t{4}) || (!(al_nth(int64_t{2}, o0) == r))) &&
    al_truthy(xa_be_x64_i32_fits(al_if((op == int64_t{11}), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_fx_sub(int64_t{0}, al_nth(int64_t{2}, ins)); })))) {
    const auto disp = al_if((op == int64_t{11}), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_fx_sub(int64_t{0}, al_nth(int64_t{2}, ins)); });
    const auto nins = al_if((disp == int64_t{0}), [&]() { return al_list(int64_t{1}, dst, r); }, [&]() { return al_list(int64_t{14}, dst, r, disp); });
    const auto l_mid = xa_be_x64_lv_step(nins, l1, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
    const auto nlive = xa_be_x64_lv_step(o0, l_mid, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
    return al_list(
      nlive,
      al_cons(o0, al_cons(nins, al_tail(al_tail(out)))),
      al_cons(l_mid, al_cons(l1, al_tail(al_tail(out_lives))))
    );
  } else {
    const auto pr = xa_be_x64_lv_prod_dst(ins);
    if ((pr < int64_t{0}) ||
      (pr == int64_t{4}) ||
      (pr == int64_t{5}) ||
      al_truthy(xa_be_x64_lv_stk_i32_p(ins, rem))) {
      return nullptr;
    } else {
      return xa_be_x64_lv_retarget_scan(
        ins,
        pr,
        out,
        out_lives,
        int64_t{0},
        int64_t{3},
        nullptr,
        lbl_to_bid,
        live_in_m,
        call_arity_m,
        ret_mask
      );
    }
  }
}

/// Return the 16-bit GPR read/write mask for a straight-line instruction with no implicit GPRs, or -1 otherwise.
[[nodiscard]] AlVal xa_be_x64_lv_straight_rw_mask(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      case int64_t{2}:
      case int64_t{14}:
      case int64_t{22}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{28}:
      case int64_t{263}:
      case int64_t{37}:
      case int64_t{38}:
      case int64_t{56}:
      case int64_t{69}:
      case int64_t{77}:
      case int64_t{78}:
      case int64_t{189}:
      case int64_t{135}:
      case int64_t{139}:
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{261}:
      case int64_t{163}:
      {
        return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)));
      }
      case int64_t{4}:
      case int64_t{10}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{13}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{70}:
      case int64_t{80}:
      case int64_t{84}:
      case int64_t{93}:
      case int64_t{96}:
      case int64_t{98}:
      case int64_t{107}:
      case int64_t{115}:
      case int64_t{122}:
      case int64_t{128}:
      case int64_t{132}:
      case int64_t{137}:
      case int64_t{183}:
      case int64_t{138}:
      case int64_t{207}:
      case int64_t{141}:
      case int64_t{142}:
      case int64_t{151}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{1}, ins));
      }
      case int64_t{71}:
      case int64_t{79}:
      case int64_t{81}:
      case int64_t{92}:
      case int64_t{95}:
      case int64_t{97}:
      case int64_t{106}:
      case int64_t{111}:
      case int64_t{114}:
      case int64_t{121}:
      case int64_t{126}:
      case int64_t{127}:
      case int64_t{134}:
      case int64_t{140}:
      case int64_t{171}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{2}, ins));
      }
      case int64_t{3}:
      case int64_t{39}:
      case int64_t{136}:
      case int64_t{144}:
      {
        return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins)));
      }
      case int64_t{40}:
      case int64_t{41}:
      case int64_t{42}:
      case int64_t{43}:
      case int64_t{44}:
      case int64_t{187}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{190}:
      case int64_t{120}:
      case int64_t{148}:
      case int64_t{246}:
      case int64_t{247}:
      case int64_t{248}:
      {
        return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins))));
      }
      case int64_t{196}:
      case int64_t{197}:
      case int64_t{210}:
      {
        return (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins)));
      }
      case int64_t{211}:
      {
        return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)));
      }
      case int64_t{76}:
      case int64_t{145}:
      {
        return (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins)));
      }
      case int64_t{150}:
      {
        return int64_t{0};
      }
      default: break;
    }
  }
  return int64_t{-1};
}

/// True when `(145 w r r)` is followed within `steps` straight-line instructions not touching `r` by an equal-or-narrower
/// store of `r` (not using `r` as base or index) after which `r` is dead in `ls`.
// local
[[nodiscard]] AlVal xa_be_x64_lv_dead_sext_p(auto w, auto r, auto xs, auto ls, auto steps) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto x = al_head(xs);
    const auto lx = al_head(ls);
    const auto xop = al_head(x);
    const auto rbit = al_shl(int64_t{1}, r);
    if (((xop == int64_t{39}) ||
        ((xop == int64_t{144}) && (w >= int64_t{16})) ||
        ((xop == int64_t{136}) && (w >= int64_t{32}))) &&
      (al_nth(int64_t{3}, x) == r) &&
      (!(al_nth(int64_t{1}, x) == r))) {
      return ((lx & rbit) == int64_t{0});
    } else if (((xop == int64_t{41}) ||
        (((xop == int64_t{43}) || (xop == int64_t{248})) && (w >= int64_t{32}))) &&
      (al_nth(int64_t{3}, x) == r) &&
      (!(al_nth(int64_t{1}, x) == r)) &&
      (!(al_nth(int64_t{2}, x) == r))) {
      return ((lx & rbit) == int64_t{0});
    } else if (steps <= int64_t{0}) {
      return nullptr;
    } else {
      const auto rw = xa_be_x64_lv_straight_rw_mask(x);
      if ((rw >= int64_t{0}) && ((rw & rbit) == int64_t{0})) {
        return xa_be_x64_lv_dead_sext_p(w, r, al_tail(xs), al_tail(ls), al_fx_sub(steps, int64_t{1}));
      } else {
        return nullptr;
      }
    }
  }
}

/// Return the GPR tested against zero by `(28 r r)` or `(10 r 0)`, or -1 otherwise.
// local
[[nodiscard]] AlVal xa_be_x64_lv_nz_test_reg(auto ins) {
  const auto op = al_head(ins);
  if ((op == int64_t{28}) && (al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins))) {
    return al_nth(int64_t{1}, ins);
  } else if ((op == int64_t{10}) &&
    al_is_int(al_nth(int64_t{2}, ins)) &&
    (al_nth(int64_t{2}, ins) == int64_t{0})) {
    return al_nth(int64_t{1}, ins);
  } else {
    return int64_t{-1};
  }
}

/// True when `(xs, ls)` begins with `mov $imm, r11; bsf/bsr dst, src; cmove dst, r11` with `src/dst != r11` and `r11` dead after `cmove`.
// local
[[nodiscard]] AlVal xa_be_x64_lv_ctz_guard_match_p(auto src, auto xs, auto ls) {
  if ((src >= int64_t{0}) &&
    (!(src == int64_t{11})) &&
    al_is_pair(xs) &&
    al_is_pair(al_tail(xs)) &&
    al_is_pair(al_tail(al_tail(xs)))) {
    const auto x0 = al_nth(int64_t{0}, xs);
    const auto x1 = al_nth(int64_t{1}, xs);
    const auto x2 = al_nth(int64_t{2}, xs);
    const auto l2 = al_nth(int64_t{2}, ls);
    return al_and(
      (al_head(x0) == int64_t{4}),
      [&]() -> AlVal {
        return al_and(
          (al_nth(int64_t{1}, x0) == int64_t{11}),
          [&]() -> AlVal {
            return al_and(
              ((al_head(x1) == int64_t{78}) || (al_head(x1) == int64_t{139})),
              [&]() -> AlVal {
                return al_and(
                  (al_nth(int64_t{2}, x1) == src),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      const auto dst = al_nth(int64_t{1}, x1);
                      return ((!(dst == int64_t{11})) &&
                        (al_head(x2) == int64_t{76}) &&
                        al_equal(al_nth(int64_t{1}, x2), "e") &&
                        (al_nth(int64_t{2}, x2) == dst) &&
                        (al_nth(int64_t{3}, x2) == int64_t{11}) &&
                        ((l2 & int64_t{2048}) == int64_t{0}));
                    }();
                  }
                );
              }
            );
          }
        );
      }
    );
  } else {
    return nullptr;
  }
}

/// Drop redundant `mov $imm, r11; ...; cmove dst, r11` around `bsf`/`bsr` immediately after `test/cmp src, 0; je lbl`.
// local
[[nodiscard]] AlVal xa_be_x64_lv_rw_nz_ctz(auto ins, auto rem, auto o0, auto o0_op, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  const auto src = xa_be_x64_lv_nz_test_reg(ins);
  if ((src >= int64_t{0}) &&
    ((o0_op == int64_t{5}) || (o0_op == int64_t{6})) &&
    al_equal(al_nth(int64_t{1}, o0), "e") &&
    al_truthy(xa_be_x64_lv_ctz_guard_match_p(src, al_tail(out), al_tail(out_lives)))) {
    const auto o2 = al_nth(int64_t{2}, out);
    const auto l3 = al_nth(int64_t{3}, out_lives);
    const auto tail_o = al_tail(al_tail(al_tail(al_tail(out))));
    const auto tail_l = al_tail(al_tail(al_tail(al_tail(out_lives))));
    const auto l0_new = xa_be_x64_lv_step(o2, l3, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
    const auto l_ins = xa_be_x64_lv_step(o0, l0_new, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
    const auto nlive = xa_be_x64_lv_step(ins, l_ins, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
    return al_list(
      rem,
      nlive,
      al_cons(ins, al_cons(o0, al_cons(o2, tail_o))),
      al_cons(l_ins, al_cons(l0_new, al_cons(l3, tail_l)))
    );
  } else {
    return nullptr;
  }
}

/// Finalize a rewritten block, stripping a leading `mov $imm, r11; ...; cmove dst, r11` when `nz-r` is proven non-zero on entry.
// local
[[nodiscard]] AlVal xa_be_x64_lv_finish_blk(auto nz_r, auto out, auto out_lives) {
  if (al_truthy(xa_be_x64_lv_ctz_guard_match_p(nz_r, out, out_lives))) {
    return al_cons(al_nth(int64_t{1}, out), al_tail(al_tail(al_tail(out))));
  } else {
    return out;
  }
}

/// Live-in mask of local jump target `lbl`, or -1 when it is not a block of this function or liveness is unsolved.
[[nodiscard]] AlVal xa_be_x64_lv_tgt_in(auto lbl, auto lbl_to_bid, auto live_in_m) {
  const auto tbid = al_if((al_is_null(live_in_m) || al_is_null(lbl_to_bid)), [&]() { return nullptr; }, [&]() { return al_get(lbl_to_bid, lbl); });
  if (al_is_null(tbid)) {
    return int64_t{-1};
  } else {
    const auto v = xa_be_x64_lv_get(live_in_m, tbid);
    if (al_is_null(v)) {
      return int64_t{0};
    } else {
      return v;
    }
  }
}

/// True when RFLAGS (bit 65536) is dead at jump target `lbl` (local block or external non-local ABI/trap label).
[[nodiscard]] AlVal xa_be_x64_lv_tgt_fl_dead_p(auto lbl, auto lbl_to_bid, auto live_in_m) {
  const auto tin = xa_be_x64_lv_tgt_in(lbl, lbl_to_bid, live_in_m);
  if (tin >= int64_t{0}) {
    return ((tin & int64_t{65536}) == int64_t{0});
  } else {
    return (!al_truthy(xa_be_x64_peep_local_lbl_p(lbl)));
  }
}

/// True when flags consumer `o0` (jcc, setcc or cmovcc) reads only ZF or SF (`e`, `ne`, `s`, `ns`) and RFLAGS is dead
/// after it on every path (`l0` = live after `o0`; a jcc needs a local or external target whose live-in lacks RFLAGS).
// local
[[nodiscard]] AlVal xa_be_x64_lv_zs_use_p(auto o0, auto l0, auto lbl_to_bid, auto live_in_m) {
  return al_and(
    ((l0 & int64_t{65536}) == int64_t{0}),
    [&]() -> AlVal {
      return al_and(
        [&]() -> AlVal {
          const auto cc = al_nth(int64_t{1}, o0);
          return (al_equal(cc, "e") || al_equal(cc, "ne") || al_equal(cc, "s") || al_equal(cc, "ns"));
        }(),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto xar_case_k = al_head(o0);
            if (al_is_int(xar_case_k)) {
              switch (al_int(xar_case_k)) {
                case int64_t{5}:
                case int64_t{6}:
                {
                  return xa_be_x64_lv_tgt_fl_dead_p(al_nth(int64_t{2}, o0), lbl_to_bid, live_in_m);
                }
                case int64_t{76}:
                case int64_t{140}:
                {
                  return true;
                }
                default: break;
              }
            }
            return nullptr;
          }();
        }
      );
    }
  );
}

/// True when `p` leaves ZF and SF exactly as `test r, r` on its 64-bit result in `r` would: add, sub, and, or, xor, neg,
/// or a shift by a count that is nonzero mod 64 (a zero count leaves RFLAGS untouched). Immediate forms with a zero
/// operand are excluded because the assembler peepholes may delete them; `imul` leaves ZF and SF undefined.
// local
[[nodiscard]] AlVal xa_be_x64_lv_zs_src_p(auto p, auto r) {
  return al_and(
    al_is_pair(p),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto xar_case_k = al_head(p);
        if (al_is_int(xar_case_k)) {
          switch (al_int(xar_case_k)) {
            case int64_t{23}:
            case int64_t{24}:
            case int64_t{25}:
            case int64_t{26}:
            case int64_t{27}:
            case int64_t{61}:
            {
              return (al_nth(int64_t{1}, p) == r);
            }
            case int64_t{11}:
            case int64_t{12}:
            case int64_t{31}:
            case int64_t{32}:
            case int64_t{33}:
            {
              return ((al_nth(int64_t{1}, p) == r) &&
                al_is_int(al_nth(int64_t{2}, p)) &&
                (!(al_equal(al_nth(int64_t{2}, p), int64_t{0}))));
            }
            case int64_t{34}:
            case int64_t{35}:
            case int64_t{36}:
            {
              return ((al_nth(int64_t{1}, p) == r) &&
                al_is_int(al_nth(int64_t{2}, p)) &&
                (!((al_nth(int64_t{2}, p) & int64_t{63}) == int64_t{0})));
            }
            default: break;
          }
        }
        return nullptr;
      }();
    }
  );
}

/// `shr t, 63` (after an optional `mov t, r`) right before `test t, t` whose jcc `o0` reads ZF only: when `t` is dead
/// after the jcc on both paths, returns `(cons src rest)` (the register whose sign bit the jcc can test directly and the
/// instructions before the idiom), else nil.
// local
[[nodiscard]] AlVal xa_be_x64_lv_sign_src(auto tr, auto rem, auto o0, auto l0, auto lbl_to_bid, auto live_in_m) {
  const auto p = al_head(rem);
  if (((al_head(o0) == int64_t{5}) || (al_head(o0) == int64_t{6})) &&
    (al_equal(al_nth(int64_t{1}, o0), "e") || al_equal(al_nth(int64_t{1}, o0), "ne")) &&
    (al_head(p) == int64_t{35}) &&
    (al_nth(int64_t{1}, p) == tr) &&
    al_equal(al_nth(int64_t{2}, p), int64_t{63}) &&
    ((l0 & al_shl(int64_t{1}, tr)) == int64_t{0}) &&
    ((xa_be_x64_lv_tgt_in(al_nth(int64_t{2}, o0), lbl_to_bid, live_in_m) & al_shl(int64_t{1}, tr)) == int64_t{0})) {
    const auto q = al_if(al_is_pair(al_tail(rem)), [&]() { return al_nth(int64_t{1}, rem); }, [&]() { return nullptr; });
    if (al_is_pair(q) &&
      (al_head(q) == int64_t{1}) &&
      (al_nth(int64_t{1}, q) == tr) &&
      (!(al_nth(int64_t{2}, q) == tr)) &&
      (!(al_nth(int64_t{2}, q) == int64_t{4})) &&
      (!(al_nth(int64_t{2}, q) == int64_t{5}))) {
      return al_cons(al_nth(int64_t{2}, q), al_tail(al_tail(rem)));
    } else {
      return al_cons(tr, al_tail(rem));
    }
  } else {
    return nullptr;
  }
}

/// Zero-test elision at `ins` = `test r, r` / `cmp r, 0` feeding only the ZF/SF consumer `o0`: the test vanishes when
/// the instruction before it already set ZF and SF from `r`, and `mov t, r; shr t, 63; test t, t; jne/je L` with `t`
/// dead becomes `test r, r; js/jns L`. Returns the rewrite continuation `(rem live out out-lives)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_lv_rw_test_elide(auto ins, auto rem, auto live, auto o0, auto l0, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  const auto r = xa_be_x64_lv_nz_test_reg(ins);
  if ((r < int64_t{0}) ||
    (r == int64_t{4}) ||
    (r == int64_t{5}) ||
    (!al_is_pair(rem)) ||
    (!(al_truthy(xa_be_x64_lv_zs_use_p(o0, l0, lbl_to_bid, live_in_m))))) {
    return nullptr;
  } else {
    const auto sg = xa_be_x64_lv_sign_src(r, rem, o0, l0, lbl_to_bid, live_in_m);
    if (!al_is_null(sg)) {
      const auto nt = al_list(int64_t{28}, al_head(sg), al_head(sg));
      const auto nj = al_list(
        al_head(o0),
        (al_equal(al_nth(int64_t{1}, o0), "ne") ? "s" : "ns"),
        al_nth(int64_t{2}, o0)
      );
      const auto lj = xa_be_x64_lv_step(nj, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
      return al_list(
        al_tail(sg),
        xa_be_x64_lv_step(nt, lj, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
        al_cons(nt, al_cons(nj, al_tail(out))),
        al_cons(lj, al_cons(l0, al_tail(out_lives)))
      );
    } else if (al_truthy(xa_be_x64_lv_zs_src_p(al_head(rem), r))) {
      return al_list(rem, live, out, out_lives);
    } else {
      return nullptr;
    }
  }
}

/// Zero-test rewrites at `ins` = `test r, r` / `cmp r, 0`: the guarded `bsf`/`bsr` cleanup, else zero-test elision.
// local
[[nodiscard]] AlVal xa_be_x64_lv_rw_test(auto ins, auto rem, auto live, auto o0, auto l0, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  const auto h = xa_be_x64_lv_rw_nz_ctz(
    ins,
    rem,
    o0,
    al_head(o0),
    out,
    out_lives,
    lbl_to_bid,
    live_in_m,
    call_arity_m,
    ret_mask
  );
  if (al_is_null(h)) {
    return xa_be_x64_lv_rw_test_elide(
      ins,
      rem,
      live,
      o0,
      l0,
      out,
      out_lives,
      lbl_to_bid,
      live_in_m,
      call_arity_m,
      ret_mask
    );
  } else {
    return h;
  }
}

/// Merge label `lbl`'s incoming non-zero register provenance (`r >= 0` or `-1` for mixed/poisoned) into `m`.
// local
[[nodiscard]] AlVal xa_be_x64_lv_nz_lbl_merge(auto m, auto lbl, auto r) {
  const auto cur = al_get(m, lbl);
  if (al_is_null(cur)) {
    return al_put(m, lbl, r);
  } else if (cur == r) {
    return m;
  } else {
    return al_put(m, lbl, int64_t{-1});
  }
}

/// Scan one block's reversed instructions for `test/cmp r, 0; jne lbl` provenance, poisoning all other label uses;
/// returns `nil` if an indirect `jmp-r` (op 60) is present.
// local
[[nodiscard]] AlVal xa_be_x64_lv_nz_scan_rev(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto rest = al_tail(xs);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{60}:
        {
          return nullptr;
        }
        case int64_t{5}:
        case int64_t{6}:
        {
          const auto r = al_if((al_equal(al_nth(int64_t{1}, ins), "ne") && al_is_pair(rest)), [&]() { return xa_be_x64_lv_nz_test_reg(al_head(rest)); }, [&]() { return int64_t{-1}; });
          return xa_be_x64_lv_nz_scan_rev(rest, xa_be_x64_lv_nz_lbl_merge(m, al_nth(int64_t{2}, ins), r));
        }
        case int64_t{7}:
        case int64_t{8}:
        case int64_t{9}:
        case int64_t{17}:
        case int64_t{47}:
        {
          return xa_be_x64_lv_nz_scan_rev(rest, al_put(m, al_nth(int64_t{1}, ins), int64_t{-1}));
        }
        case int64_t{15}:
        case int64_t{16}:
        case int64_t{180}:
        {
          return xa_be_x64_lv_nz_scan_rev(rest, al_put(m, al_nth(int64_t{2}, ins), int64_t{-1}));
        }
        default: break;
      }
    }
    return xa_be_x64_lv_nz_scan_rev(rest, m);
  }
}

/// Build a map from local labels to a GPR guaranteed non-zero on every incoming edge, or `nil` if indirect jumps exist.
// local
[[nodiscard]] AlVal xa_be_x64_lv_nz_lbls(auto blks, auto i, auto nb, auto m) {
  if (i >= nb) {
    return m;
  } else {
    const auto m1 = xa_be_x64_lv_nz_scan_rev(al_at_c<2>(al_vec_ref(blks, i)), m);
    if (al_is_null(m1)) {
      return nullptr;
    } else {
      return xa_be_x64_lv_nz_lbls(blks, al_fx_add(i, int64_t{1}), nb, m1);
    }
  }
}

/// Per-opcode backward liveness folds for `xa-be-x64-lv-rewrite-blk`, falling through to `xa-be-x64-lv-rw-extra`.
// local
[[nodiscard]] AlVal xa_be_x64_lv_rw_op(auto ins, auto op, auto rem, auto live, auto o0, auto o0_op, auto l0, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask, auto local_slot_m) {
  const auto hit = [&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{10}:
        case int64_t{28}:
        {
          return xa_be_x64_lv_rw_test(
            ins,
            rem,
            live,
            o0,
            l0,
            out,
            out_lives,
            lbl_to_bid,
            live_in_m,
            call_arity_m,
            ret_mask
          );
        }
        case int64_t{140}:
        {
          return xa_be_x64_lv_rw_setcc(
            ins,
            rem,
            o0,
            out,
            out_lives,
            lbl_to_bid,
            live_in_m,
            call_arity_m,
            ret_mask
          );
        }
        case int64_t{38}:
        case int64_t{40}:
        case int64_t{135}:
        case int64_t{42}:
        {
          const auto r = al_nth(int64_t{1}, ins);
          if ((op == int64_t{42}) &&
            (o0_op == int64_t{145}) &&
            (al_nth(int64_t{1}, o0) == int64_t{32}) &&
            (al_nth(int64_t{3}, o0) == r) &&
            ((al_nth(int64_t{2}, o0) == r) || ((l0 & al_shl(int64_t{1}, r)) == int64_t{0}))) {
            const auto nd = al_nth(int64_t{2}, o0);
            const auto nins = [&]() -> AlVal {
              if (al_is_pair(al_tail(al_tail(al_tail(al_tail(ins)))))) {
                return al_list(
                  int64_t{120},
                  nd,
                  al_nth(int64_t{2}, ins),
                  al_nth(int64_t{3}, ins),
                  al_nth(int64_t{4}, ins)
                );
              } else {
                return al_list(int64_t{120}, nd, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins));
              }
            }();
            return al_list(
              rem,
              xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
              al_cons(nins, al_tail(out)),
              al_cons(l0, al_tail(out_lives))
            );
          } else if ((o0_op == int64_t{34}) &&
            (al_nth(int64_t{1}, o0) == r) &&
            (!(r == int64_t{4})) &&
            (!(r == int64_t{5})) &&
            al_is_int(al_nth(int64_t{2}, o0)) &&
            (al_nth(int64_t{2}, o0) >= int64_t{1}) &&
            (al_nth(int64_t{2}, o0) <= int64_t{3})) {
            const auto k = al_nth(int64_t{2}, o0);
            const auto ch = xa_be_x64_lv_shl_cmp_chain(
              r,
              k,
              al_fx_sub(al_shl(int64_t{1}, k), int64_t{1}),
              al_tail(out),
              al_tail(out_lives),
              lbl_to_bid,
              live_in_m,
              int64_t{8},
              nullptr
            );
            if (al_is_null(ch)) {
              return nullptr;
            } else {
              const auto res = xa_be_x64_lv_prepend_rewritten(
                xa_append_fast(al_nth(int64_t{0}, ch), al_list(ins)),
                al_nth(int64_t{1}, ch),
                al_nth(int64_t{2}, ch),
                al_nth(int64_t{3}, ch),
                lbl_to_bid,
                live_in_m,
                call_arity_m,
                ret_mask
              );
              return al_list(rem, al_nth(int64_t{0}, res), al_nth(int64_t{1}, res), al_nth(int64_t{2}, res));
            }
          } else {
            return nullptr;
          }
        }
        case int64_t{15}:
        {
          const auto r = al_nth(int64_t{1}, ins);
          if (((l0 & al_shl(int64_t{1}, r)) == int64_t{0}) &&
            (((o0_op == int64_t{2}) &&
                (al_nth(int64_t{2}, o0) == r) &&
                (al_nth(int64_t{3}, o0) == int64_t{0})) ||
              ((o0_op == int64_t{3}) &&
                (al_nth(int64_t{1}, o0) == r) &&
                (al_nth(int64_t{2}, o0) == int64_t{0}) &&
                (!(al_nth(int64_t{3}, o0) == r)) &&
                (!(al_nth(int64_t{3}, o0) == int64_t{11})) &&
                ((l0 & int64_t{2048}) == int64_t{0})))) {
            const auto lbl = al_nth(int64_t{2}, ins);
            const auto nins = al_if((o0_op == int64_t{2}), [&]() { return al_list(int64_t{16}, al_nth(int64_t{1}, o0), lbl); }, [&]() { return al_list(int64_t{17}, lbl, al_nth(int64_t{3}, o0)); });
            const auto nlive = xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            return al_list(rem, nlive, al_cons(nins, al_tail(out)), al_cons(l0, al_tail(out_lives)));
          } else {
            return nullptr;
          }
        }
        case int64_t{11}:
        case int64_t{12}:
        {
          const auto d = al_nth(int64_t{1}, ins);
          const auto dp = al_if((op == int64_t{11}), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_fx_sub(int64_t{0}, al_nth(int64_t{2}, ins)); });
          if ((o0_op == int64_t{23}) &&
            (al_nth(int64_t{1}, o0) == d) &&
            (!(d == int64_t{4})) &&
            (!(d == int64_t{5})) &&
            al_truthy([&]() -> AlVal {
              const auto s = al_nth(int64_t{2}, o0);
              return ((!(s == d)) && (!(s == int64_t{4})) && (!(s == int64_t{5})));
            }()) &&
            ((l0 & int64_t{65536}) == int64_t{0}) &&
            al_truthy(xa_be_x64_i32_fits(dp))) {
            const auto f = al_list(int64_t{148}, d, d, al_nth(int64_t{2}, o0), int64_t{0}, dp);
            return al_list(
              rem,
              xa_be_x64_lv_step(f, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
              al_cons(f, al_tail(out)),
              al_cons(l0, al_tail(out_lives))
            );
          } else {
            return nullptr;
          }
        }
        case int64_t{14}:
        {
          return xa_be_x64_lv_rw_lea(
            ins,
            rem,
            o0,
            o0_op,
            l0,
            out,
            out_lives,
            lbl_to_bid,
            live_in_m,
            call_arity_m,
            ret_mask
          );
        }
        case int64_t{23}:
        {
          const auto f = xa_be_x64_lv_fold_add_sib(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), o0, l0);
          if (al_is_null(f)) {
            return nullptr;
          } else {
            return al_list(
              rem,
              xa_be_x64_lv_step(f, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
              al_cons(f, al_tail(out)),
              al_cons(l0, al_tail(out_lives))
            );
          }
        }
        case int64_t{34}:
        {
          const auto f = xa_be_x64_lv_fold_shl_add(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), o0, l0);
          if (al_is_null(f)) {
            return nullptr;
          } else {
            return al_list(
              rem,
              xa_be_x64_lv_step(f, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
              al_cons(f, al_tail(out)),
              al_cons(l0, al_tail(out_lives))
            );
          }
        }
        case int64_t{148}:
        {
          const auto f = xa_be_x64_lv_fold_leasib(ins, o0, l0);
          if (al_is_null(f)) {
            return nullptr;
          } else {
            return al_list(
              rem,
              xa_be_x64_lv_step(f, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
              al_cons(f, al_tail(out)),
              al_cons(l0, al_tail(out_lives))
            );
          }
        }
        case int64_t{1}:
        {
          return xa_be_x64_lv_rw_mov(
            ins,
            rem,
            o0,
            o0_op,
            l0,
            out,
            out_lives,
            lbl_to_bid,
            live_in_m,
            call_arity_m,
            ret_mask
          );
        }
        default: break;
      }
    }
    return nullptr;
  }();
  if (!al_is_null(hit)) {
    return hit;
  } else {
    return xa_be_x64_lv_rw_extra(
      ins,
      op,
      rem,
      o0,
      o0_op,
      l0,
      out,
      out_lives,
      lbl_to_bid,
      live_in_m,
      call_arity_m,
      ret_mask,
      local_slot_m
    );
  }
}

/// Rewrite one basic block backwards using exact 17-bit liveness (`out-lives` parallels `out`, holding the exact
/// live-after mask of each instruction in `out`): dead-def deletion, zero-idiom `xor32`, dead-dst `and->test`,
/// `setcc+movzx+test+jcc/cmovcc` collapse, zero-test elision, `lea`/`add`/`shl`/`lea-sib` SIB folding, multi-cmp
/// `movzx/movl+shl+cmp` elision, spill-cache promotion, emergency-scratch elimination, and producer-to-copy retargeting.
[[nodiscard]] AlVal xa_be_x64_lv_rewrite_blk(auto rev_insts, auto live, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask, auto safe_slot_min, auto nz_r, auto local_slot_m) {
  if (al_is_null(rev_insts)) {
    return xa_be_x64_lv_finish_blk(nz_r, out, out_lives);
  } else {
    const auto ins0 = al_head(rev_insts);
    const auto rem = al_tail(rev_insts);
    const auto op0_in = al_head(ins0);
    const auto ins = [&]() -> AlVal {
      if ((op0_in == int64_t{4}) &&
        al_equal(al_nth(int64_t{2}, ins0), int64_t{0}) &&
        ((live & int64_t{65536}) == int64_t{0})) {
        return al_list(int64_t{163}, al_nth(int64_t{1}, ins0), al_nth(int64_t{1}, ins0));
      } else if ((op0_in == int64_t{31}) &&
        al_truthy([&]() -> AlVal {
          const auto r = al_nth(int64_t{1}, ins0);
          const auto imm = al_nth(int64_t{2}, ins0);
          return al_and(
            (!(r == int64_t{4})),
            [&]() -> AlVal {
              return al_and(
                (!(r == int64_t{5})),
                [&]() -> AlVal {
                  return al_and(
                    al_or(
                      ((imm >= int64_t{0}) && (imm <= int64_t{127})),
                      [&]() -> AlVal {
                        return al_and((!(r == int64_t{0})), [&]() -> AlVal { return xa_be_x64_i32_fits(imm); });
                      }
                    ),
                    [&]() -> AlVal {
                      return (((live & al_shl(int64_t{1}, r)) == int64_t{0}) &&
                        (!((live & int64_t{65536}) == int64_t{0})));
                    }
                  );
                }
              );
            }
          );
        }())) {
        return al_list(int64_t{13}, al_nth(int64_t{1}, ins0), al_nth(int64_t{2}, ins0));
      } else if ((op0_in == int64_t{26}) &&
        (!(al_nth(int64_t{1}, ins0) == int64_t{4})) &&
        (!(al_nth(int64_t{1}, ins0) == int64_t{5})) &&
        ((live & al_shl(int64_t{1}, al_nth(int64_t{1}, ins0))) == int64_t{0}) &&
        (!((live & int64_t{65536}) == int64_t{0}))) {
        return al_list(int64_t{28}, al_nth(int64_t{1}, ins0), al_nth(int64_t{2}, ins0));
      } else if ((op0_in == int64_t{77}) &&
        ((live & int64_t{65536}) == int64_t{0}) &&
        al_truthy([&]() -> AlVal {
          const auto d = al_nth(int64_t{1}, ins0);
          const auto s = al_nth(int64_t{2}, ins0);
          return ((!(d == int64_t{4})) &&
            (!(d == int64_t{5})) &&
            (!(s == int64_t{4})) &&
            (!(s == int64_t{5})) &&
            (!((s & int64_t{7}) == int64_t{4})) &&
            (xa_be_x64_mul_lea_sc(al_nth(int64_t{3}, ins0)) > int64_t{0}));
        }())) {
        return al_list(
          int64_t{148},
          al_nth(int64_t{1}, ins0),
          al_nth(int64_t{2}, ins0),
          al_nth(int64_t{2}, ins0),
          xa_be_x64_mul_lea_sc(al_nth(int64_t{3}, ins0)),
          int64_t{0}
        );
      } else {
        return ins0;
      }
    }();
    const auto op = al_head(ins);
    if ((al_truthy(xa_be_x64_lv_dead_def_p(ins, live)) &&
        (!(al_truthy(xa_be_x64_lv_stk_i32_p(ins, rem))))) ||
      ((op == int64_t{3}) &&
        (!al_is_null(local_slot_m)) &&
        (al_nth(int64_t{1}, ins) == int64_t{5}) &&
        al_has(local_slot_m, al_nth(int64_t{2}, ins)) &&
        al_truthy(xa_be_x64_lv_local_slot_dead_p(out, al_nth(int64_t{2}, ins)))) ||
      ((op == int64_t{145}) &&
        (al_nth(int64_t{2}, ins) == al_nth(int64_t{3}, ins)) &&
        al_truthy([&]() -> AlVal {
          const auto w = al_nth(int64_t{1}, ins);
          return al_and(
            ((w == int64_t{8}) || (w == int64_t{16}) || (w == int64_t{32})),
            [&]() -> AlVal {
              return xa_be_x64_lv_dead_sext_p(w, al_nth(int64_t{2}, ins), out, out_lives, int64_t{8});
            }
          );
        }()))) {
      return xa_be_x64_lv_rewrite_blk(
        rem,
        live,
        out,
        out_lives,
        lbl_to_bid,
        live_in_m,
        call_arity_m,
        ret_mask,
        safe_slot_min,
        nz_r,
        local_slot_m
      );
    } else if (al_is_null(out)) {
      const auto nlive = xa_be_x64_lv_step(ins, live, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
      return xa_be_x64_lv_rewrite_blk(
        rem,
        nlive,
        al_cons(ins, out),
        al_cons(live, out_lives),
        lbl_to_bid,
        live_in_m,
        call_arity_m,
        ret_mask,
        safe_slot_min,
        nz_r,
        local_slot_m
      );
    } else {
      const auto o0 = al_head(out);
      const auto o0_op = al_head(o0);
      const auto l0 = al_head(out_lives);
      const auto res_sp = [&]() -> AlVal {
        if ((o0_op == int64_t{3}) &&
          (!al_is_null(safe_slot_min)) &&
          (al_nth(int64_t{1}, o0) == int64_t{5}) &&
          (al_nth(int64_t{3}, o0) == int64_t{11}) &&
          (al_nth(int64_t{2}, o0) < int64_t{0}) &&
          (al_nth(int64_t{2}, o0) >= safe_slot_min) &&
          ((l0 & int64_t{2048}) == int64_t{0}) &&
          (!((op == int64_t{2}) &&
            (al_nth(int64_t{2}, ins) == int64_t{5}) &&
            (al_nth(int64_t{3}, ins) >= int64_t{16}))) &&
          (!(al_is_null(xa_be_x64_lv_retarget_prod(ins, int64_t{11}, int64_t{10}, true))))) {
          return xa_be_x64_lv_sc_find(
            al_tail(out),
            al_tail(out_lives),
            al_nth(int64_t{2}, o0),
            int64_t{6},
            l0,
            nullptr
          );
        } else {
          return nullptr;
        }
      }();
      if (!al_is_null(res_sp)) {
        const auto off = al_nth(int64_t{2}, o0);
        const auto rf = al_nth(int64_t{0}, res_sp);
        const auto r_use = al_nth(int64_t{1}, res_sp);
        const auto mid_rev = al_nth(int64_t{2}, res_sp);
        const auto l_ld = al_nth(int64_t{3}, res_sp);
        const auto tail_o = al_nth(int64_t{4}, res_sp);
        const auto tail_l = al_nth(int64_t{5}, res_sp);
        const auto ins_rw = xa_be_x64_lv_retarget_prod(ins, int64_t{11}, rf, true);
        const auto o0_rw = al_list(int64_t{3}, int64_t{5}, off, rf);
        const auto pre_rev = al_if((rf == r_use), [&]() { return mid_rev; }, [&]() { return al_cons(al_list(int64_t{1}, r_use, rf), mid_rev); });
        const auto all_rev = [&]() -> AlVal {
          const auto w0 = xa_append_fast(pre_rev, al_list(o0_rw));
          if (al_eq(ins_rw, al_sym("drop"))) {
            return w0;
          } else {
            return xa_append_fast(w0, al_list(ins_rw));
          }
        }();
        const auto res = xa_be_x64_lv_prepend_rewritten(
          all_rev,
          l_ld,
          tail_o,
          tail_l,
          lbl_to_bid,
          live_in_m,
          call_arity_m,
          ret_mask
        );
        return xa_be_x64_lv_rewrite_blk(
          rem,
          al_nth(int64_t{0}, res),
          al_nth(int64_t{1}, res),
          al_nth(int64_t{2}, res),
          lbl_to_bid,
          live_in_m,
          call_arity_m,
          ret_mask,
          safe_slot_min,
          nz_r,
          local_slot_m
        );
      } else {
        const auto op_hit = xa_be_x64_lv_rw_op(
          ins,
          op,
          rem,
          live,
          o0,
          o0_op,
          l0,
          out,
          out_lives,
          lbl_to_bid,
          live_in_m,
          call_arity_m,
          ret_mask,
          local_slot_m
        );
        if (!al_is_null(op_hit)) {
          return xa_be_x64_lv_rewrite_blk(
            al_nth(int64_t{0}, op_hit),
            al_nth(int64_t{1}, op_hit),
            al_nth(int64_t{2}, op_hit),
            al_nth(int64_t{3}, op_hit),
            lbl_to_bid,
            live_in_m,
            call_arity_m,
            ret_mask,
            safe_slot_min,
            nz_r,
            local_slot_m
          );
        } else {
          const auto mv1 = [&]() -> AlVal {
            if (o0_op == int64_t{1}) {
              return xa_be_x64_lv_try_mov_next(
                ins,
                op,
                rem,
                o0,
                l0,
                out,
                out_lives,
                lbl_to_bid,
                live_in_m,
                call_arity_m,
                ret_mask
              );
            } else {
              return nullptr;
            }
          }();
          if (!al_is_null(mv1)) {
            return xa_be_x64_lv_rewrite_blk(
              al_nth(int64_t{0}, mv1),
              al_nth(int64_t{1}, mv1),
              al_nth(int64_t{2}, mv1),
              al_nth(int64_t{3}, mv1),
              lbl_to_bid,
              live_in_m,
              call_arity_m,
              ret_mask,
              safe_slot_min,
              nz_r,
              local_slot_m
            );
          } else {
            const auto mv2 = [&]() -> AlVal {
              if (al_is_pair(al_tail(out))) {
                return xa_be_x64_lv_try_mov_next2(
                  ins,
                  op,
                  rem,
                  o0,
                  al_nth(int64_t{1}, out),
                  al_nth(int64_t{1}, out_lives),
                  out,
                  out_lives,
                  lbl_to_bid,
                  live_in_m,
                  call_arity_m,
                  ret_mask
                );
              } else {
                return nullptr;
              }
            }();
            if (!al_is_null(mv2)) {
              return xa_be_x64_lv_rewrite_blk(
                rem,
                al_nth(int64_t{0}, mv2),
                al_nth(int64_t{1}, mv2),
                al_nth(int64_t{2}, mv2),
                lbl_to_bid,
                live_in_m,
                call_arity_m,
                ret_mask,
                safe_slot_min,
                nz_r,
                local_slot_m
              );
            } else {
              const auto nlive = [&]() -> AlVal {
                if ((op == int64_t{140}) &&
                  (o0_op == int64_t{141}) &&
                  (al_nth(int64_t{1}, o0) == al_nth(int64_t{2}, ins))) {
                  return ((l0 & (int64_t{131071} ^ al_shl(int64_t{1}, al_nth(int64_t{2}, ins)))) | int64_t{65536});
                } else {
                  return xa_be_x64_lv_step(ins, live, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
                }
              }();
              return xa_be_x64_lv_rewrite_blk(
                rem,
                nlive,
                al_cons(ins, out),
                al_cons(live, out_lives),
                lbl_to_bid,
                live_in_m,
                call_arity_m,
                ret_mask,
                safe_slot_min,
                nz_r,
                local_slot_m
              );
            }
          }
        }
      }
    }
  }
}

/// Setcc-after-movzx-rb peephole: when the current `setcc r` is followed by a `movzx r, r` and a test/jcc on r,
/// collapse into a direct `jcc` (materializing fallthrough constant 0/1 after `jcc` when `r` is dead at target for
/// macro-fusion, or propagating through a subsequent `cmov`).
[[nodiscard]] AlVal xa_be_x64_lv_rw_setcc(auto ins, auto rem, auto o0, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  if ((al_head(o0) == int64_t{141}) && (al_nth(int64_t{1}, o0) == al_nth(int64_t{2}, ins))) {
    const auto r = al_nth(int64_t{2}, ins);
    if (al_is_pair(al_tail(out)) &&
      al_is_pair(al_tail(al_tail(out))) &&
      al_truthy([&]() -> AlVal {
        const auto o1 = al_nth(int64_t{1}, out);
        const auto o2 = al_nth(int64_t{2}, out);
        const auto l2 = al_nth(int64_t{2}, out_lives);
        return al_and(
          (((al_head(o1) == int64_t{28}) &&
              (al_nth(int64_t{1}, o1) == r) &&
              (al_nth(int64_t{2}, o1) == r)) ||
            ((al_head(o1) == int64_t{10}) &&
              (al_nth(int64_t{1}, o1) == r) &&
              al_equal(al_nth(int64_t{2}, o1), int64_t{0}))),
          [&]() -> AlVal {
            return al_and(
              ((al_head(o2) == int64_t{5}) || (al_head(o2) == int64_t{6})),
              [&]() -> AlVal {
                return al_and(
                  (al_equal(al_nth(int64_t{1}, o2), "e") || al_equal(al_nth(int64_t{1}, o2), "ne")),
                  [&]() -> AlVal {
                    return al_and(
                      al_or(
                        al_equal(al_nth(int64_t{1}, o2), "ne"),
                        [&]() -> AlVal {
                          return xa_be_x64_invertible_cc_p(al_nth(int64_t{1}, ins));
                        }
                      ),
                      [&]() -> AlVal {
                        return al_and(
                          ((l2 & int64_t{65536}) == int64_t{0}),
                          [&]() -> AlVal {
                            return xa_be_x64_lv_tgt_fl_dead_p(al_nth(int64_t{2}, o2), lbl_to_bid, live_in_m);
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
      }())) {
      const auto o2 = al_nth(int64_t{2}, out);
      const auto l1 = al_nth(int64_t{1}, out_lives);
      const auto l2 = al_nth(int64_t{2}, out_lives);
      const auto cc = al_nth(int64_t{1}, ins);
      const auto eff_cc = al_if(al_equal(al_nth(int64_t{1}, o2), "e"), [&]() { return xa_be_x64_invert_cc(cc); }, [&]() { return cc; });
      const auto njcc = al_list(al_head(o2), eff_cc, al_nth(int64_t{2}, o2));
      const auto tail_o = al_tail(al_tail(al_tail(out)));
      const auto tail_l = al_tail(al_tail(al_tail(out_lives)));
      const auto tin = xa_be_x64_lv_tgt_in(al_nth(int64_t{2}, o2), lbl_to_bid, live_in_m);
      if ((l1 & al_shl(int64_t{1}, r)) == int64_t{0}) {
        const auto nlive = xa_be_x64_lv_step(njcc, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
        return al_list(rem, nlive, al_cons(njcc, tail_o), al_cons(l2, tail_l));
      } else if ((tin >= int64_t{0}) &&
        ((tin & al_shl(int64_t{1}, r)) == int64_t{0}) &&
        (!(r == int64_t{4})) &&
        (!(r == int64_t{5}))) {
        const auto fv = (al_equal(al_nth(int64_t{1}, o2), "e") ? int64_t{1} : int64_t{0});
        const auto mi = al_if(((fv == int64_t{0}) && ((l2 & int64_t{65536}) == int64_t{0})), [&]() { return al_list(int64_t{163}, r, r); }, [&]() { return al_list(int64_t{4}, r, fv); });
        const auto lm = xa_be_x64_lv_step(mi, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
        const auto nlive = xa_be_x64_lv_step(njcc, lm, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
        return al_list(
          rem,
          nlive,
          al_cons(njcc, al_cons(mi, tail_o)),
          al_cons(lm, al_cons(l2, tail_l))
        );
      } else {
        const auto lj = xa_be_x64_lv_step(njcc, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
        const auto lzx = xa_be_x64_lv_step(o0, lj, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
        const auto nlive = ((lj & (int64_t{131071} ^ al_shl(int64_t{1}, r))) | int64_t{65536});
        return al_list(
          rem,
          nlive,
          al_cons(ins, al_cons(o0, al_cons(njcc, tail_o))),
          al_cons(lzx, al_cons(lj, al_cons(l2, tail_l)))
        );
      }
    } else {
      const auto ex = xa_be_x64_lv_rw_setcc_extra(
        ins,
        rem,
        o0,
        out,
        out_lives,
        lbl_to_bid,
        live_in_m,
        call_arity_m,
        ret_mask
      );
      if (!al_is_null(ex)) {
        return ex;
      } else {
        const auto m = xa_be_x64_lv_find_cmov_pre(r, al_tail(out), al_tail(out_lives), int64_t{2}, nullptr);
        if (al_is_null(m) ||
          (al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, m)), "e") &&
            (!(al_truthy(xa_be_x64_invertible_cc_p(al_nth(int64_t{1}, ins))))))) {
          return nullptr;
        } else {
          const auto pre_ts = al_nth(int64_t{0}, m);
          const auto post_ts = al_nth(int64_t{1}, m);
          const auto cmov = al_nth(int64_t{2}, m);
          const auto l_cmov = al_nth(int64_t{3}, m);
          const auto tail_o = al_nth(int64_t{4}, m);
          const auto tail_l = al_nth(int64_t{5}, m);
          const auto eff_cc = al_if(al_equal(al_nth(int64_t{1}, cmov), "e"), [&]() { return xa_be_x64_invert_cc(al_nth(int64_t{1}, ins)); }, [&]() { return al_nth(int64_t{1}, ins); });
          const auto cmov_rw = al_list(int64_t{76}, eff_cc, al_nth(int64_t{2}, cmov), al_nth(int64_t{3}, cmov));
          const auto rev_seq = al_cons(cmov_rw, xa_append_fast(al_reverse(post_ts), al_reverse(pre_ts)));
          const auto res = xa_be_x64_lv_prepend_rewritten(
            rev_seq,
            l_cmov,
            tail_o,
            tail_l,
            lbl_to_bid,
            live_in_m,
            call_arity_m,
            ret_mask
          );
          return al_list(rem, al_nth(int64_t{0}, res), al_nth(int64_t{1}, res), al_nth(int64_t{2}, res));
        }
      }
    }
  } else {
    return nullptr;
  }
}

/// True when `o0` unconditionally overwrites `r` after reading it (so `mov r, s` can substitute `s` even if `r` is live).
// local
[[nodiscard]] AlVal xa_be_x64_lv_mov_ovw_p(auto o0, auto o0_op, auto r) {
  const auto xar_case_k = o0_op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{2}:
      case int64_t{14}:
      case int64_t{38}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{261}:
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{120}:
      case int64_t{148}:
      case int64_t{187}:
      case int64_t{246}:
      case int64_t{247}:
      case int64_t{56}:
      case int64_t{69}:
      case int64_t{77}:
      case int64_t{189}:
      {
        return (al_nth(int64_t{1}, o0) == r);
      }
      case int64_t{145}:
      {
        return (al_nth(int64_t{2}, o0) == r);
      }
      default: break;
    }
  }
  return nullptr;
}

/// `mov r, s` peephole: fold `and r,m; cmp r,k; jcc` into `test s,m; jcc` (for k=0 or single-bit k=m) or
/// `lea r,[s-k]; test r,m; jcc`, and substitute source `s` into `o0` when `r` dies or `o0` overwrites `r`.
[[nodiscard]] AlVal xa_be_x64_lv_rw_mov(auto ins, auto rem, auto o0, auto o0_op, auto l0, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  const auto r = al_nth(int64_t{1}, ins);
  const auto s = al_nth(int64_t{2}, ins);
  if ((!(r == s)) &&
    (!(r == int64_t{4})) &&
    (!(r == int64_t{5})) &&
    (!(s == int64_t{4})) &&
    (!(s == int64_t{5})) &&
    (o0_op == int64_t{31}) &&
    (al_nth(int64_t{1}, o0) == r) &&
    al_is_int(al_nth(int64_t{2}, o0)) &&
    al_is_pair(al_tail(out)) &&
    al_is_pair(al_tail(al_tail(out))) &&
    al_truthy([&]() -> AlVal {
      const auto o1 = al_nth(int64_t{1}, out);
      const auto o2 = al_nth(int64_t{2}, out);
      const auto l1 = al_nth(int64_t{1}, out_lives);
      const auto l2 = al_nth(int64_t{2}, out_lives);
      return al_and(
        (al_head(o1) == int64_t{10}),
        [&]() -> AlVal {
          return al_and(
            (al_nth(int64_t{1}, o1) == r),
            [&]() -> AlVal {
              return al_and(
                al_is_int(al_nth(int64_t{2}, o1)),
                [&]() -> AlVal {
                  return al_and(
                    ((l1 & al_shl(int64_t{1}, r)) == int64_t{0}),
                    [&]() -> AlVal {
                      return al_and(
                        ((al_head(o2) == int64_t{5}) || (al_head(o2) == int64_t{6})),
                        [&]() -> AlVal {
                          return al_and(
                            (al_equal(al_nth(int64_t{1}, o2), "e") || al_equal(al_nth(int64_t{1}, o2), "ne")),
                            [&]() -> AlVal {
                              return al_and(
                                ((l2 & int64_t{65536}) == int64_t{0}),
                                [&]() -> AlVal {
                                  return xa_be_x64_lv_tgt_fl_dead_p(al_nth(int64_t{2}, o2), lbl_to_bid, live_in_m);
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
    }())) {
    const auto m = al_nth(int64_t{2}, o0);
    const auto k = al_nth(int64_t{2}, al_nth(int64_t{1}, out));
    const auto o2 = al_nth(int64_t{2}, out);
    const auto l2 = al_nth(int64_t{2}, out_lives);
    const auto tail_o = al_tail(al_tail(al_tail(out)));
    const auto tail_l = al_tail(al_tail(al_tail(out_lives)));
    const auto tok = al_or(
      ((m >= int64_t{0}) && (m <= int64_t{127})),
      [&]() -> AlVal {
        return al_and((!(s == int64_t{0})), [&]() -> AlVal { return xa_be_x64_i32_fits(m); });
      }
    );
    if (al_truthy(tok) && (k == int64_t{0})) {
      const auto nt = al_list(int64_t{13}, s, m);
      const auto lo2 = xa_be_x64_lv_step(o2, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
      const auto nlive = xa_be_x64_lv_step(nt, lo2, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
      return al_list(rem, nlive, al_cons(nt, al_cons(o2, tail_o)), al_cons(lo2, al_cons(l2, tail_l)));
    } else if (al_truthy(tok) &&
      (m > int64_t{0}) &&
      al_equal(k, m) &&
      ((m & al_fx_sub(m, int64_t{1})) == int64_t{0})) {
      const auto nt = al_list(int64_t{13}, s, m);
      const auto nj = al_list(
        al_head(o2),
        xa_be_x64_invert_cc(al_nth(int64_t{1}, o2)),
        al_nth(int64_t{2}, o2)
      );
      const auto lo2 = xa_be_x64_lv_step(nj, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
      const auto nlive = xa_be_x64_lv_step(nt, lo2, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
      return al_list(rem, nlive, al_cons(nt, al_cons(nj, tail_o)), al_cons(lo2, al_cons(l2, tail_l)));
    } else if ((m > int64_t{0}) &&
      (m <= int64_t{127}) &&
      ((m & al_fx_add(m, int64_t{1})) == int64_t{0}) &&
      (k > int64_t{0}) &&
      (k <= m)) {
      const auto nlea = al_list(int64_t{14}, r, s, al_fx_sub(int64_t{0}, k));
      const auto ntst = al_list(int64_t{13}, r, m);
      const auto lo2 = xa_be_x64_lv_step(o2, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
      const auto ltst = xa_be_x64_lv_step(ntst, lo2, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
      const auto nlive = xa_be_x64_lv_step(nlea, ltst, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
      return al_list(
        rem,
        nlive,
        al_cons(nlea, al_cons(ntst, al_cons(o2, tail_o))),
        al_cons(ltst, al_cons(lo2, al_cons(l2, tail_l)))
      );
    } else {
      return nullptr;
    }
  } else if ((!(r == s)) &&
    (!(r == int64_t{4})) &&
    (!(r == int64_t{5})) &&
    (!(s == int64_t{4})) &&
    (!(s == int64_t{5})) &&
    (((l0 & al_shl(int64_t{1}, r)) == int64_t{0}) ||
      al_truthy(xa_be_x64_lv_mov_ovw_p(o0, o0_op, r)))) {
    const auto nins = xa_be_x64_lv_rw_mov_subst(o0, o0_op, r, s, ((l0 & al_shl(int64_t{1}, r)) == int64_t{0}));
    if (al_is_null(nins)) {
      return xa_be_x64_lv_fold_mov_rmw_st(
        r,
        s,
        rem,
        o0,
        out,
        out_lives,
        lbl_to_bid,
        live_in_m,
        call_arity_m,
        ret_mask
      );
    } else {
      const auto nlive = xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
      return al_list(rem, nlive, al_cons(nins, al_tail(out)), al_cons(l0, al_tail(out_lives)));
    }
  } else {
    return xa_be_x64_lv_fold_mov_rmw_st(
      r,
      s,
      rem,
      o0,
      out,
      out_lives,
      lbl_to_bid,
      live_in_m,
      call_arity_m,
      ret_mask
    );
  }
}

/// Attempt to rewrite `o0` by substituting source `s` for `r` (when `r` is dead in `l0`, or `o0` overwrites `r`).
[[nodiscard]] AlVal xa_be_x64_lv_rw_mov_subst(auto o0, auto o0_op, auto r, auto s, auto r_dead_p) {
  const auto xar_case_k = o0_op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{10}:
      case int64_t{13}:
      {
        if (al_truthy(r_dead_p) && (al_nth(int64_t{1}, o0) == r)) {
          return al_list(o0_op, s, al_nth(int64_t{2}, o0));
        } else {
          return nullptr;
        }
      }
      case int64_t{31}:
      {
        if (al_truthy(r_dead_p) &&
          (al_nth(int64_t{1}, o0) == r) &&
          (((al_nth(int64_t{2}, o0) >= int64_t{0}) && (al_nth(int64_t{2}, o0) <= int64_t{127})) ||
            ((!(s == int64_t{0})) && al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{2}, o0)))))) {
          return al_list(int64_t{13}, s, al_nth(int64_t{2}, o0));
        } else {
          return nullptr;
        }
      }
      case int64_t{22}:
      case int64_t{28}:
      case int64_t{263}:
      {
        if (al_truthy(r_dead_p) && ((al_nth(int64_t{1}, o0) == r) || (al_nth(int64_t{2}, o0) == r))) {
          return al_list(
            o0_op,
            al_if((al_nth(int64_t{1}, o0) == r), [&]() { return s; }, [&]() { return al_nth(int64_t{1}, o0); }),
            al_if((al_nth(int64_t{2}, o0) == r), [&]() { return s; }, [&]() { return al_nth(int64_t{2}, o0); })
          );
        } else {
          return nullptr;
        }
      }
      case int64_t{2}:
      case int64_t{14}:
      case int64_t{38}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{261}:
      {
        if ((al_nth(int64_t{2}, o0) == r) && (al_truthy(r_dead_p) || (al_nth(int64_t{1}, o0) == r))) {
          return al_list(o0_op, al_nth(int64_t{1}, o0), s, al_nth(int64_t{3}, o0));
        } else {
          return nullptr;
        }
      }
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{120}:
      case int64_t{187}:
      case int64_t{246}:
      case int64_t{247}:
      {
        const auto b = al_nth(int64_t{2}, o0);
        const auto ix = al_nth(int64_t{3}, o0);
        if (((b == r) || (ix == r)) && (al_truthy(r_dead_p) || (al_nth(int64_t{1}, o0) == r))) {
          const auto nb = al_if((b == r), [&]() { return s; }, [&]() { return b; });
          const auto nix = al_if((ix == r), [&]() { return s; }, [&]() { return ix; });
          const auto t4 = al_tail(al_tail(al_tail(al_tail(o0))));
          if (al_is_pair(t4)) {
            return al_list(o0_op, al_nth(int64_t{1}, o0), nb, nix, al_head(t4));
          } else {
            return al_list(o0_op, al_nth(int64_t{1}, o0), nb, nix);
          }
        } else {
          return nullptr;
        }
      }
      case int64_t{148}:
      {
        const auto b = al_nth(int64_t{2}, o0);
        const auto ix = al_nth(int64_t{3}, o0);
        if (((b == r) || (ix == r)) && (al_truthy(r_dead_p) || (al_nth(int64_t{1}, o0) == r))) {
          return al_list(
            int64_t{148},
            al_nth(int64_t{1}, o0),
            al_if((b == r), [&]() { return s; }, [&]() { return b; }),
            al_if((ix == r), [&]() { return s; }, [&]() { return ix; }),
            al_nth(int64_t{4}, o0),
            al_nth(int64_t{5}, o0)
          );
        } else {
          return nullptr;
        }
      }
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{248}:
      {
        const auto b = al_nth(int64_t{1}, o0);
        const auto ix = al_nth(int64_t{2}, o0);
        const auto v = al_nth(int64_t{3}, o0);
        if (al_truthy(r_dead_p) && ((b == r) || (ix == r) || (v == r))) {
          const auto nb = al_if((b == r), [&]() { return s; }, [&]() { return b; });
          const auto nix = al_if((ix == r), [&]() { return s; }, [&]() { return ix; });
          const auto nv = al_if((v == r), [&]() { return s; }, [&]() { return v; });
          const auto t4 = al_tail(al_tail(al_tail(al_tail(o0))));
          if (al_is_pair(t4)) {
            return al_list(o0_op, nb, nix, nv, al_head(t4));
          } else {
            return al_list(o0_op, nb, nix, nv);
          }
        } else {
          return nullptr;
        }
      }
      case int64_t{3}:
      case int64_t{39}:
      case int64_t{136}:
      case int64_t{144}:
      {
        if (al_truthy(r_dead_p) && ((al_nth(int64_t{1}, o0) == r) || (al_nth(int64_t{3}, o0) == r))) {
          return al_list(
            o0_op,
            al_if((al_nth(int64_t{1}, o0) == r), [&]() { return s; }, [&]() { return al_nth(int64_t{1}, o0); }),
            al_nth(int64_t{2}, o0),
            al_if((al_nth(int64_t{3}, o0) == r), [&]() { return s; }, [&]() { return al_nth(int64_t{3}, o0); })
          );
        } else {
          return nullptr;
        }
      }
      case int64_t{142}:
      {
        if (al_truthy(r_dead_p) && (al_nth(int64_t{1}, o0) == r)) {
          return al_list(int64_t{142}, s, al_nth(int64_t{2}, o0), al_nth(int64_t{3}, o0));
        } else {
          return nullptr;
        }
      }
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{37}:
      {
        if (al_truthy(r_dead_p) && (al_nth(int64_t{2}, o0) == r) && (!(al_nth(int64_t{1}, o0) == r))) {
          return al_list(o0_op, al_nth(int64_t{1}, o0), s);
        } else {
          return nullptr;
        }
      }
      case int64_t{56}:
      case int64_t{69}:
      case int64_t{189}:
      {
        if ((al_nth(int64_t{2}, o0) == r) && (al_truthy(r_dead_p) || (al_nth(int64_t{1}, o0) == r))) {
          return al_list(o0_op, al_nth(int64_t{1}, o0), s);
        } else {
          return nullptr;
        }
      }
      case int64_t{78}:
      case int64_t{139}:
      {
        if (al_truthy(r_dead_p) && (al_nth(int64_t{2}, o0) == r) && (!(al_nth(int64_t{1}, o0) == r))) {
          return al_list(o0_op, al_nth(int64_t{1}, o0), s);
        } else {
          return nullptr;
        }
      }
      case int64_t{77}:
      {
        if ((al_nth(int64_t{2}, o0) == r) && (al_truthy(r_dead_p) || (al_nth(int64_t{1}, o0) == r))) {
          return al_list(int64_t{77}, al_nth(int64_t{1}, o0), s, al_nth(int64_t{3}, o0));
        } else {
          return nullptr;
        }
      }
      case int64_t{76}:
      {
        if (al_truthy(r_dead_p) && (al_nth(int64_t{3}, o0) == r) && (!(al_nth(int64_t{2}, o0) == r))) {
          return al_list(int64_t{76}, al_nth(int64_t{1}, o0), al_nth(int64_t{2}, o0), s);
        } else {
          return nullptr;
        }
      }
      case int64_t{145}:
      {
        if ((al_nth(int64_t{3}, o0) == r) && (al_truthy(r_dead_p) || (al_nth(int64_t{2}, o0) == r))) {
          return al_list(int64_t{145}, al_nth(int64_t{1}, o0), al_nth(int64_t{2}, o0), s);
        } else {
          return nullptr;
        }
      }
      case int64_t{17}:
      {
        if (al_truthy(r_dead_p) && (al_nth(int64_t{2}, o0) == r) && (!(s == int64_t{11}))) {
          return al_list(int64_t{17}, al_nth(int64_t{1}, o0), s);
        } else {
          return nullptr;
        }
      }
      case int64_t{71}:
      case int64_t{79}:
      case int64_t{92}:
      {
        if (al_truthy(r_dead_p) && (al_nth(int64_t{2}, o0) == r)) {
          return al_list(o0_op, al_nth(int64_t{1}, o0), s);
        } else {
          return nullptr;
        }
      }
      case int64_t{81}:
      case int64_t{95}:
      case int64_t{97}:
      case int64_t{106}:
      case int64_t{111}:
      case int64_t{114}:
      case int64_t{121}:
      case int64_t{126}:
      case int64_t{127}:
      case int64_t{134}:
      case int64_t{171}:
      {
        if (al_truthy(r_dead_p) && (al_nth(int64_t{2}, o0) == r)) {
          return al_list(o0_op, al_nth(int64_t{1}, o0), s, al_nth(int64_t{3}, o0));
        } else {
          return nullptr;
        }
      }
      case int64_t{96}:
      case int64_t{98}:
      case int64_t{107}:
      case int64_t{115}:
      case int64_t{122}:
      case int64_t{128}:
      case int64_t{151}:
      {
        if (al_truthy(r_dead_p) && (al_nth(int64_t{1}, o0) == r)) {
          return al_list(o0_op, s, al_nth(int64_t{2}, o0), al_nth(int64_t{3}, o0));
        } else {
          return nullptr;
        }
      }
      default: break;
    }
  }
  return nullptr;
}

/// Rewrite from the last block to the first, prepending each rewritten body once.
/// Keep the accumulated suffix out of the block rewriter so its local folds cannot cross labels.
// local
[[nodiscard]] AlVal xa_be_x64_lv_emit_blks(auto blks, auto i, auto nb, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask, auto safe_slot_min, auto nz_m, auto local_slot_m, auto acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blks, i);
    const auto next = al_fx_add(i, int64_t{1});
    const auto ft_raw = al_if((al_truthy(al_at_c<3>(blk)) && (next < nb)), [&]() { return xa_be_x64_lv_get(live_in_m, next); }, [&]() { return nullptr; });
    const auto live_out = al_if(al_is_null(ft_raw), [&]() { return int64_t{0}; }, [&]() { return ft_raw; });
    const auto lbls = al_at_c<1>(blk);
    const auto nz_r = [&]() -> AlVal {
      if ((!al_is_null(nz_m)) &&
        (i > int64_t{0}) &&
        (!(al_truthy(al_at_c<3>(al_vec_ref(blks, al_fx_sub(i, int64_t{1})))))) &&
        al_is_pair(lbls) &&
        al_is_null(al_tail(lbls)) &&
        al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(lbls))))) {
        const auto v = al_get(nz_m, al_nth(int64_t{1}, al_head(lbls)));
        if (al_is_null(v)) {
          return int64_t{-1};
        } else {
          return v;
        }
      } else {
        return int64_t{-1};
      }
    }();
    const auto rw_insts = xa_be_x64_lv_rewrite_blk(
      al_at_c<2>(blk),
      live_out,
      nullptr,
      nullptr,
      lbl_to_bid,
      live_in_m,
      call_arity_m,
      ret_mask,
      safe_slot_min,
      nz_r,
      local_slot_m
    );
    return xa_be_x64_lv_emit_blks(
      blks,
      al_fx_sub(i, int64_t{1}),
      nb,
      lbl_to_bid,
      live_in_m,
      call_arity_m,
      ret_mask,
      safe_slot_min,
      nz_m,
      local_slot_m,
      xa_append_fast(lbls, xa_append_fast(rw_insts, acc))
    );
  }
}

/// Exact 17-bit (16 GPR + RFLAGS) backward liveness and dead-def/copy-retarget optimization over one function's IR,
/// stripping unreferenced local labels inline (preserving `cold-first`), fast-pathing single-block leaf functions,
/// seeding `mv-ret-p` so `raw-mv` and multi-return `no-tc` functions keep `rdx`/`rcx`/`r8` live at `ret`,
/// and using pre-summarized O(1) block fixpoint sweeps for multi-block functions.
[[nodiscard]] AlVal xa_be_x64_liveness_opt_r3(auto ir_list, auto ref_m, auto cold_first, auto call_arity_m, auto safe_slot_min, auto mv_ret_p) {
  if (al_is_null(ir_list)) {
    return ir_list;
  } else {
    const auto dcl = xa_be_x64_lv_dup_cold_load(ir_list, ref_m, cold_first);
    const auto ir0 = al_head(dcl);
    const auto ref0 = al_tail(dcl);
    const auto lslots = xa_be_x64_lv_local_slots(ir0, safe_slot_min);
    const auto sp = xa_be_x64_lv_split(
      ir0,
      ref0,
      cold_first,
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      mv_ret_p,
      nullptr,
      {}
    );
    const auto blks_raw = al_nth(int64_t{0}, sp);
    const auto lbl_to_bid = al_nth(int64_t{1}, sp);
    const auto ret_mask = (al_truthy(al_nth(int64_t{2}, sp)) ? int64_t{61759} : int64_t{61497});
    if (al_is_null(blks_raw)) {
      return ir0;
    } else if (al_is_null(al_tail(blks_raw)) && (!al_truthy(al_at_c<4>(al_head(blks_raw))))) {
      const auto b0 = al_head(blks_raw);
      const auto rev0 = al_at_c<2>(b0);
      const auto lop = al_if(al_is_pair(rev0), [&]() { return al_head(al_head(rev0)); }, [&]() { return int64_t{-1}; });
      const auto self_jmp = (((lop == int64_t{7}) || (lop == int64_t{8})) &&
        al_has(lbl_to_bid, al_nth(int64_t{1}, al_head(rev0))));
      if (!al_truthy(self_jmp)) {
        const auto rw0 = xa_be_x64_lv_rewrite_blk(
          rev0,
          int64_t{0},
          nullptr,
          nullptr,
          lbl_to_bid,
          nullptr,
          call_arity_m,
          ret_mask,
          safe_slot_min,
          int64_t{-1},
          lslots
        );
        return xa_append_fast(al_at_c<1>(b0), rw0);
      } else {
        const auto blks = xa_be_x64_lv_prep_blks(blks_raw, lbl_to_bid, call_arity_m, ret_mask, nullptr);
        const auto live_in_m = xa_be_x64_lv_solve(blks, int64_t{1});
        if (al_is_null(live_in_m)) {
          return ir0;
        } else {
          return xa_be_x64_lv_emit_blks(
            blks,
            int64_t{0},
            int64_t{1},
            lbl_to_bid,
            live_in_m,
            call_arity_m,
            ret_mask,
            safe_slot_min,
            nullptr,
            lslots,
            nullptr
          );
        }
      }
    } else {
      const auto blks = xa_be_x64_lv_prep_blks(blks_raw, lbl_to_bid, call_arity_m, ret_mask, nullptr);
      const auto nb = al_len(blks);
      const auto live_in_m = xa_be_x64_lv_solve(blks, nb);
      if (al_is_null(live_in_m)) {
        return ir0;
      } else {
        const auto nz_m = al_if((nb > int64_t{1}), [&]() { return xa_be_x64_lv_nz_lbls(blks, int64_t{0}, nb, AlMap{}); }, [&]() { return nullptr; });
        const auto out_ir = xa_be_x64_lv_emit_blks(
          blks,
          al_fx_sub(nb, int64_t{1}),
          nb,
          lbl_to_bid,
          live_in_m,
          call_arity_m,
          ret_mask,
          safe_slot_min,
          nz_m,
          lslots,
          nullptr
        );
        const auto s1 = xa_be_x64_lv_sink_setcc_cold(out_ir, cold_first, lbl_to_bid, live_in_m);
        return xa_be_x64_lv_sink_rot_loops(
          s1,
          cold_first,
          safe_slot_min,
          lbl_to_bid,
          live_in_m,
          call_arity_m,
          ret_mask
        );
      }
    }
  }
}

/// Backwards-compatible 5-argument liveness pass entry point (`mv-ret-p` inferred from TC ops only).
[[nodiscard]] AlVal xa_be_x64_liveness_opt_r2(auto ir_list, auto ref_m, auto cold_first, auto call_arity_m, auto safe_slot_min) {
  return xa_be_x64_liveness_opt_r3(
    ir_list,
    ref_m,
    cold_first,
    call_arity_m,
    safe_slot_min,
    nullptr
  );
}

/// Backwards-compatible 4-argument liveness pass entry point (spill-cache promotion disabled).
[[nodiscard]] AlVal xa_be_x64_liveness_opt_ex(auto ir_list, auto ref_m, auto cold_first, auto call_arity_m) {
  return xa_be_x64_liveness_opt_r2(ir_list, ref_m, cold_first, call_arity_m, nullptr);
}

/// Backwards-compatible 1-argument liveness pass entry point.
[[nodiscard]] AlVal xa_be_x64_liveness_opt(auto ir_list) {
  return xa_be_x64_liveness_opt_ex(ir_list, nullptr, nullptr, nullptr);
}

/// Copy the unchanged run up to `stop` onto the reversed edited prefix, only when an edit needs it.
// local
[[nodiscard]] AlVal xa_be_x64_br_flush(auto xs, auto stop, auto acc) {
  if (al_eq(xs, stop)) {
    return acc;
  } else {
    return xa_be_x64_br_flush(al_tail(xs), stop, al_cons(al_head(xs), acc));
  }
}

/// Trim exposed fallthrough branches, sharing the untouched suffix. `prev` is the last emitted instruction,
/// whether it lives in the pending original run or the already edited prefix.
// local
[[nodiscard]] AlVal xa_be_x64_br_clean_loop(auto xs, auto pending, auto prev, auto has_lj, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(xa_rev_prepend(acc, pending), has_lj);
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto xar_case_k = al_head(ins);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{5}:
        {
          const auto dst = al_nth(int64_t{2}, ins);
          if (al_truthy(xa_be_x64_peep_leading_lbl_p(r1, dst))) {
            return xa_be_x64_br_clean_loop(r1, r1, prev, has_lj, xa_be_x64_br_flush(pending, xs, acc));
          } else if (al_is_pair(r1) &&
            (al_head(al_head(r1)) == int64_t{7}) &&
            al_truthy(xa_be_x64_peep_local_lbl_p(al_head(al_tail(al_head(r1))))) &&
            al_truthy(xa_be_x64_peep_leading_lbl_p(al_tail(r1), dst))) {
            const auto dst2 = al_head(al_tail(al_head(r1)));
            const auto rest = al_tail(r1);
            const auto pre = xa_be_x64_br_flush(pending, xs, acc);
            if (al_truthy(xa_be_x64_peep_leading_lbl_p(rest, dst2))) {
              return xa_be_x64_br_clean_loop(rest, rest, prev, has_lj, pre);
            } else {
              const auto j = al_list(int64_t{5}, xa_be_x64_invert_cc(al_head(al_tail(ins))), dst2);
              return xa_be_x64_br_clean_loop(rest, rest, j, has_lj, al_cons(j, pre));
            }
          } else {
            return xa_be_x64_br_clean_loop(r1, pending, ins, has_lj, acc);
          }
        }
        case int64_t{7}:
        {
          const auto dst = al_head(al_tail(ins));
          if (al_truthy(xa_be_x64_peep_leading_lbl_p(r1, dst))) {
            return xa_be_x64_br_clean_loop(r1, r1, prev, has_lj, xa_be_x64_br_flush(pending, xs, acc));
          } else if (al_is_pair(prev) &&
            (al_head(prev) == int64_t{5}) &&
            al_truthy(xa_be_x64_peep_local_lbl_p(dst)) &&
            al_truthy(xa_be_x64_peep_leading_lbl_p(r1, al_nth(int64_t{2}, prev)))) {
            const auto j = al_list(int64_t{5}, xa_be_x64_invert_cc(al_head(al_tail(prev))), dst);
            const auto pre = xa_be_x64_br_flush(pending, xs, acc);
            return xa_be_x64_br_clean_loop(r1, r1, j, has_lj, al_cons(j, al_tail(pre)));
          } else {
            return xa_be_x64_br_clean_loop(
              r1,
              pending,
              ins,
              al_or(has_lj, [&]() -> AlVal { return xa_be_x64_peep_local_lbl_p(dst); }),
              acc
            );
          }
        }
        default: break;
      }
    }
    return xa_be_x64_br_clean_loop(r1, pending, ins, has_lj, acc);
  }
}

/// Return `(cleaned-ir . has-local-jmp)` to let the caller skip stub analysis on straight-line code.
// local
[[nodiscard]] AlVal xa_be_x64_br_clean(auto ir) {
  return xa_be_x64_br_clean_loop(ir, ir, nullptr, nullptr, nullptr);
}

/// Scan IR to count direct branch refs to local labels, detect fallthrough/aliased labels, and mark indirect targets.
[[nodiscard]] AlVal xa_be_x64_stub_scan(auto xs, auto prev_term_p, auto ref_cnt, auto fall_m, auto bad_m) {
  if (al_is_null(xs)) {
    return al_list(ref_cnt, fall_m, bad_m);
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          const auto l = al_nth(int64_t{1}, ins);
          const auto next_lbl = (al_is_pair(r1) && (al_head(al_head(r1)) == int64_t{0}));
          const auto fm1 = al_if(((!al_truthy(prev_term_p)) || al_truthy(next_lbl)), [&]() { return al_put(fall_m, l, true); }, [&]() { return fall_m; });
          return xa_be_x64_stub_scan(r1, nullptr, ref_cnt, fm1, bad_m);
        }
        case int64_t{5}:
        case int64_t{6}:
        {
          const auto l = al_nth(int64_t{2}, ins);
          const auto c = al_get(ref_cnt, l);
          return xa_be_x64_stub_scan(
            r1,
            nullptr,
            al_put(ref_cnt, l, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); })),
            fall_m,
            bad_m
          );
        }
        case int64_t{7}:
        case int64_t{8}:
        {
          const auto l = al_nth(int64_t{1}, ins);
          const auto c = al_get(ref_cnt, l);
          return xa_be_x64_stub_scan(
            r1,
            true,
            al_put(ref_cnt, l, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); })),
            fall_m,
            bad_m
          );
        }
        case int64_t{21}:
        case int64_t{60}:
        {
          return xa_be_x64_stub_scan(r1, true, ref_cnt, fall_m, bad_m);
        }
        case int64_t{15}:
        case int64_t{16}:
        {
          return xa_be_x64_stub_scan(
            r1,
            nullptr,
            ref_cnt,
            fall_m,
            al_put(bad_m, al_nth(int64_t{2}, ins), true)
          );
        }
        case int64_t{17}:
        case int64_t{47}:
        {
          return xa_be_x64_stub_scan(
            r1,
            nullptr,
            ref_cnt,
            fall_m,
            al_put(bad_m, al_nth(int64_t{1}, ins), true)
          );
        }
        default: break;
      }
    }
    return xa_be_x64_stub_scan(r1, nullptr, ref_cnt, fall_m, bad_m);
  }
}

/// Run post-liveness micro-peepholes with optional `align32-p` and explicit `single-ret-p` ABI guarantee.
[[nodiscard]] AlVal xa_be_x64_post_peep_raw_opts(auto ir, auto align32_p, auto single_ret_p) {
  if (al_is_null(ir)) {
    return ir;
  } else {
    const auto ir1 = xa_be_x64_pp_raw_loop(
      ir,
      xa_be_x64_pp_lbl_tails(ir, AlMap{}),
      align32_p,
      single_ret_p,
      nullptr
    );
    if (al_truthy(single_ret_p)) {
      return xa_be_x64_pp_ext_pass(ir1);
    } else {
      return ir1;
    }
  }
}

/// Run post-liveness micro-peepholes conservatively without assuming single-register return ABI.
[[nodiscard]] AlVal xa_be_x64_post_peep_raw(auto ir) {
  return xa_be_x64_post_peep_raw_opts(ir, nullptr, nullptr);
}

/// True when no block in `blks` forwards multi-value returns via tailcall or `h.catch-ret`.
// local
[[nodiscard]] AlVal xa_be_x64_no_mv_fwd_blks_p(auto blks, auto i, auto n) {
  if (i >= n) {
    return true;
  } else {
    const auto tm = xa_air_blk_term(xa_air_v_blk_at(blks, i));
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    if (al_equal(top, "tailcall") ||
      al_equal(top, "tailcall.u") ||
      al_equal(top, "tailcall.rt") ||
      al_equal(top, "tailcall.clo") ||
      al_equal(top, "h.catch-ret")) {
      return nullptr;
    } else {
      return xa_be_x64_no_mv_fwd_blks_p(blks, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// True when `air-fn` can only return at most 1 GPR value (in `rax`), never multi-value `rax:rdx:rcx:r8`.
// local
[[nodiscard]] AlVal xa_be_x64_single_ret_fn_p(auto air_fn) {
  return al_and(
    (xa_list_len(xa_air_fn_rets(air_fn)) <= int64_t{1}),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto blks = xa_air_fn_blocks(air_fn);
        return xa_be_x64_no_mv_fwd_blks_p(blks, int64_t{0}, xa_air_v_nblks(blks));
      }();
    }
  );
}

/// Replace rbp-framed prologue/epilogue in spill-free uncounted functions (`no-tc`+`noguard`, or call/trap-free leaves)
/// with compact push/pop, and strip redundant `gs:[224]` clears on verified `"sv-nomv"` functions.
[[nodiscard]] AlVal xa_be_x64_compact_raw_frame(auto ir, auto air_fn, auto fr, auto noguard_p, auto has_fp_get_p) {
  return xa_be_x64_compact_raw_frame_ex(ir, air_fn, fr, noguard_p, has_fp_get_p, nullptr);
}

[[nodiscard]] AlVal xa_be_x64_compact_raw_frame_ex(auto ir, auto air_fn, auto fr, auto noguard_p, auto has_fp_get_p, auto sysv_self_ok_p) {
  const auto ir0 = xa_be_x64_dedup_lea_r11(xa_be_x64_strip_sv_nomv(ir, air_fn));
  const auto no_tc_p = xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "no-tc");
  const auto raw_ok = al_and(noguard_p, [&]() -> AlVal { return no_tc_p; });
  const auto fname = xa_air_fn_name(air_fn);
  const auto is_rt_fn = (al_is_str(fname) &&
    (al_len(fname) >= int64_t{3}) &&
    al_string_eq_at(fname, int64_t{0}, "rt_"));
  const auto single_ret_p = al_and(noguard_p, [&]() -> AlVal { return xa_be_x64_single_ret_fn_p(air_fn); });
  const auto ir1 = [&]() -> AlVal {
    if (al_truthy(single_ret_p)) {
      return xa_be_x64_post_peep_raw_opts(
        ir0,
        al_and(
          no_tc_p,
          [&]() -> AlVal {
            return ((!al_truthy(is_rt_fn)) &&
              (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "opt-size")))));
          }
        ),
        true
      );
    } else {
      return ir0;
    }
  }();
  const auto res = [&]() -> AlVal {
    if (al_is_null(ir1) ||
      al_truthy(has_fp_get_p) ||
      (xa_be_x64_fr_tier2_out_bytes(fr) > int64_t{0}) ||
      al_truthy(xa_be_x64_tier2_in_p(air_fn)) ||
      al_truthy(xa_be_x64_fr_counted_p(fr)) ||
      al_truthy(xa_be_x64_fr_frameless_p(fr)) ||
      (al_truthy(is_rt_fn) && (!al_truthy(raw_ok)))) {
      return ir1;
    } else {
      const auto sc = xa_be_x64_crf_scan(
        ir1,
        xa_be_x64_crf_lbls(ir1, AlMap{}),
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        int64_t{0}
      );
      if (al_is_null(sc) ||
        ((!al_truthy(raw_ok)) &&
          (al_truthy(al_nth(int64_t{1}, sc)) ||
            al_truthy(al_nth(int64_t{2}, sc)) ||
            al_truthy(al_nth(int64_t{3}, sc))) &&
          (!(al_truthy(sysv_self_ok_p) &&
            (!al_truthy(is_rt_fn)) &&
            al_truthy(xa_be_x64_crf_self_nogc_ok_p(
              ir1,
              al_nth(int64_t{0}, sc),
              al_nth(int64_t{4}, sc),
              al_nth(int64_t{3}, sc)
            )))))) {
        if (al_truthy(raw_ok)) {
          return xa_be_x64_framed_raw_opt(xa_be_x64_trim_framed_cs(ir1), (!al_truthy(is_rt_fn)));
        } else {
          return ir1;
        }
      } else {
        const auto saves = al_nth(int64_t{0}, sc);
        const auto has_ret_call = al_nth(int64_t{1}, sc);
        const auto has_trap_call = al_nth(int64_t{2}, sc);
        const auto has_trap_jmp = al_nth(int64_t{3}, sc);
        const auto used_cs = al_nth(int64_t{4}, sc);
        const auto kept0 = xa_be_x64_crf_filter_saves(saves, used_cs, nullptr);
        const auto dem = xa_be_x64_crf_demote_loop(ir1, kept0, xa_be_x64_pp_lbl_tails(ir1, AlMap{}), nullptr);
        const auto ir2 = al_head(dem);
        const auto kept = al_tail(dem);
        const auto k = xa_list_len(kept);
        const auto even_k = ((k & int64_t{1}) == int64_t{0});
        const auto tail_opt = al_and(
          (k == int64_t{0}),
          [&]() -> AlVal {
            return al_and(has_ret_call, [&]() -> AlVal { return xa_be_x64_crf_all_tail_p(ir2, saves); });
          }
        );
        const auto eff_ret_call = al_and(has_ret_call, [&]() -> AlVal { return (!al_truthy(tail_opt)); });
        const auto pad8 = al_and(eff_ret_call, [&]() -> AlVal { return even_k; });
        const auto pad_traps = al_and(
          (!al_truthy(eff_ret_call)),
          [&]() -> AlVal {
            return al_and(has_trap_call, [&]() -> AlVal { return even_k; });
          }
        );
        if (al_truthy(xa_be_x64_crf_has_heap_p(kept)) ||
          (al_truthy(has_trap_jmp) && ((!al_truthy(even_k)) || al_truthy(pad8)))) {
          if (al_truthy(raw_ok)) {
            return xa_be_x64_framed_raw_opt(xa_be_x64_trim_framed_cs(ir1), (!al_truthy(is_rt_fn)));
          } else {
            return ir1;
          }
        } else {
          return xa_be_x64_crf_rewrite(
            ir2,
            saves,
            xa_be_x64_crf_push_rev(kept, pad8, nullptr),
            xa_be_x64_crf_pop_rev(kept, pad8),
            pad_traps,
            tail_opt,
            nullptr,
            nullptr
          );
        }
      }
    }
  }();
  return xa_be_x64_uarch_post(xa_be_x64_pp_add_jcc_pass(res), fr, has_fp_get_p);
}

/// Classify an IR opcode for the scalar XMM passes: 0 touches no XMM register, 1 is an allowed scalar (low-lane) XMM
/// op, 2 is a branch, call or return ending straight-line facts, 3 is a vector op that can observe or move bits 127:64
/// of an XMM register (it disqualifies the whole function; unknown future opcodes count as vector ops).
[[nodiscard]] AlVal xa_be_x64_xs_class(auto op) {
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{79}:
      case int64_t{80}:
      case int64_t{86}:
      case int64_t{87}:
      case int64_t{88}:
      case int64_t{89}:
      case int64_t{90}:
      case int64_t{91}:
      case int64_t{92}:
      case int64_t{93}:
      case int64_t{94}:
      case int64_t{95}:
      case int64_t{96}:
      case int64_t{105}:
      case int64_t{114}:
      case int64_t{115}:
      case int64_t{116}:
      case int64_t{117}:
      case int64_t{118}:
      case int64_t{119}:
      case int64_t{152}:
      case int64_t{161}:
      case int64_t{162}:
      case int64_t{168}:
      case int64_t{180}:
      case int64_t{184}:
      case int64_t{185}:
      case int64_t{196}:
      case int64_t{197}:
      case int64_t{262}:
      {
        return int64_t{1};
      }
      case int64_t{5}:
      case int64_t{6}:
      case int64_t{7}:
      case int64_t{8}:
      case int64_t{9}:
      case int64_t{21}:
      case int64_t{46}:
      case int64_t{47}:
      case int64_t{48}:
      case int64_t{49}:
      case int64_t{50}:
      case int64_t{53}:
      case int64_t{59}:
      case int64_t{60}:
      {
        return int64_t{2};
      }
      case int64_t{81}:
      case int64_t{82}:
      case int64_t{83}:
      case int64_t{84}:
      case int64_t{85}:
      case int64_t{97}:
      case int64_t{98}:
      case int64_t{99}:
      case int64_t{100}:
      case int64_t{101}:
      case int64_t{102}:
      case int64_t{106}:
      case int64_t{107}:
      case int64_t{108}:
      case int64_t{109}:
      case int64_t{110}:
      case int64_t{111}:
      case int64_t{112}:
      case int64_t{113}:
      case int64_t{121}:
      case int64_t{122}:
      case int64_t{123}:
      case int64_t{124}:
      case int64_t{125}:
      case int64_t{126}:
      case int64_t{127}:
      case int64_t{128}:
      case int64_t{129}:
      case int64_t{130}:
      case int64_t{131}:
      case int64_t{132}:
      case int64_t{133}:
      case int64_t{134}:
      case int64_t{151}:
      case int64_t{153}:
      case int64_t{154}:
      case int64_t{155}:
      case int64_t{156}:
      case int64_t{157}:
      case int64_t{158}:
      case int64_t{159}:
      case int64_t{160}:
      case int64_t{164}:
      case int64_t{165}:
      case int64_t{166}:
      case int64_t{167}:
      case int64_t{169}:
      case int64_t{170}:
      case int64_t{171}:
      case int64_t{172}:
      case int64_t{173}:
      case int64_t{174}:
      case int64_t{175}:
      case int64_t{176}:
      case int64_t{179}:
      case int64_t{181}:
      {
        return int64_t{3};
      }
      default: break;
    }
  }
  if (op >= int64_t{192}) {
    return int64_t{3};
  } else {
    return int64_t{0};
  }
}

/// True when `xs` touches XMM registers only through scalar ops, so no instruction reads, stores or moves bits 127:64
/// into a low lane, a GPR, memory or RFLAGS, and touches at least one: every XMM register is then a 64-bit scalar.
[[nodiscard]] AlVal xa_be_x64_xs_scalar_ir_p(auto xs, auto seen) {
  if (al_is_null(xs)) {
    return seen;
  } else {
    const auto xar_case_k = xa_be_x64_xs_class(al_head(al_head(xs)));
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{3}:
        {
          return nullptr;
        }
        case int64_t{1}:
        {
          return xa_be_x64_xs_scalar_ir_p(al_tail(xs), true);
        }
        default: break;
      }
    }
    return xa_be_x64_xs_scalar_ir_p(al_tail(xs), seen);
  }
}

/// Packed scalar-view XMM effect of an allowed op: bits 0..15 = registers read, bits 16..31 = registers whose low lane
/// is overwritten without being read. Read-modify-write ops (`addsd`, `cvtsd2ss`, `addss`, `vfmadd`) only read.
[[nodiscard]] AlVal xa_be_x64_xs_ud(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{79}:
      case int64_t{92}:
      case int64_t{95}:
      case int64_t{114}:
      case int64_t{180}:
      case int64_t{196}:
      case int64_t{197}:
      {
        return al_shl(int64_t{1}, al_fx_add(int64_t{16}, al_nth(int64_t{1}, ins)));
      }
      case int64_t{80}:
      case int64_t{93}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{2}, ins));
      }
      case int64_t{96}:
      case int64_t{115}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{3}, ins));
      }
      case int64_t{90}:
      case int64_t{94}:
      case int64_t{116}:
      case int64_t{152}:
      case int64_t{262}:
      {
        return (al_shl(int64_t{1}, al_fx_add(int64_t{16}, al_nth(int64_t{1}, ins))) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)));
      }
      case int64_t{86}:
      case int64_t{87}:
      case int64_t{88}:
      case int64_t{89}:
      case int64_t{91}:
      case int64_t{117}:
      case int64_t{118}:
      case int64_t{119}:
      case int64_t{184}:
      case int64_t{185}:
      {
        return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)));
      }
      case int64_t{161}:
      case int64_t{162}:
      {
        return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins))));
      }
      case int64_t{168}:
      {
        if (al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins)) {
          return al_shl(int64_t{1}, al_fx_add(int64_t{16}, al_nth(int64_t{1}, ins)));
        } else {
          return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)));
        }
      }
      default: break;
    }
  }
  return int64_t{0};
}

/// Scalar-view XMM liveness before `ins` from the 16-bit mask `live` after it. Branches, calls and returns make every
/// XMM register live (their targets and callees are not analysed); labels pass liveness through to the fallthrough.
[[nodiscard]] AlVal xa_be_x64_xs_live_before(auto ins, auto live) {
  const auto cls = xa_be_x64_xs_class(al_head(ins));
  if (cls == int64_t{2}) {
    return int64_t{65535};
  } else if (cls == int64_t{1}) {
    const auto ud = xa_be_x64_xs_ud(ins);
    return ((live & (int64_t{65535} ^ al_shr(ud, int64_t{16}))) | (ud & int64_t{65535}));
  } else {
    return live;
  }
}

/// The XMM register an allowed scalar op writes, fully or partially, or -1 when it writes none.
[[nodiscard]] AlVal xa_be_x64_xs_dst(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{79}:
      case int64_t{86}:
      case int64_t{87}:
      case int64_t{88}:
      case int64_t{89}:
      case int64_t{90}:
      case int64_t{92}:
      case int64_t{94}:
      case int64_t{95}:
      case int64_t{114}:
      case int64_t{116}:
      case int64_t{117}:
      case int64_t{118}:
      case int64_t{119}:
      case int64_t{152}:
      case int64_t{161}:
      case int64_t{162}:
      case int64_t{168}:
      case int64_t{180}:
      case int64_t{184}:
      case int64_t{185}:
      case int64_t{196}:
      case int64_t{197}:
      case int64_t{262}:
      {
        return al_nth(int64_t{1}, ins);
      }
      default: break;
    }
  }
  return int64_t{-1};
}

/// True for a scalar op whose only effect is writing the low lane of its first operand without reading it (a register
/// copy, a GPR move, a frame/pool load or a zero idiom), so it can be deleted once that register is dead.
[[nodiscard]] AlVal xa_be_x64_xs_pure_def_p(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{79}:
      case int64_t{94}:
      case int64_t{152}:
      case int64_t{180}:
      {
        return true;
      }
      case int64_t{95}:
      case int64_t{114}:
      {
        return ((al_nth(int64_t{2}, ins) == int64_t{5}) &&
          al_is_int(al_nth(int64_t{3}, ins)) &&
          (al_nth(int64_t{3}, ins) < int64_t{0}));
      }
      case int64_t{168}:
      {
        return (al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins));
      }
      default: break;
    }
  }
  return nullptr;
}

/// Retarget a pure low-lane producer of XMM `(nth 1 ins)` (load, SIB load, pool load, GPR move, int conversion, copy,
/// `sqrtsd`, `cvtss2sd`) to write `b` instead, reading the same sources at the same point; nil for any other op.
[[nodiscard]] AlVal xa_be_x64_xs_retarget(auto ins, auto b) {
  const auto xar_case_k = al_head(ins);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{79}:
      case int64_t{92}:
      case int64_t{90}:
      case int64_t{94}:
      case int64_t{116}:
      case int64_t{152}:
      case int64_t{180}:
      {
        return al_list(al_head(ins), b, al_nth(int64_t{2}, ins));
      }
      case int64_t{262}:
      {
        return al_list(int64_t{262}, b, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins));
      }
      case int64_t{95}:
      case int64_t{114}:
      {
        if ((al_nth(int64_t{2}, ins) == int64_t{5}) &&
          al_is_int(al_nth(int64_t{3}, ins)) &&
          (al_nth(int64_t{3}, ins) >= int64_t{16})) {
          return nullptr;
        } else {
          return al_list(al_head(ins), b, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins));
        }
      }
      case int64_t{196}:
      case int64_t{197}:
      {
        return al_list(
          al_head(ins),
          b,
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{4}, ins),
          al_nth(int64_t{5}, ins)
        );
      }
      default: break;
    }
  }
  return nullptr;
}

/// Fold `ins` with the instruction `o0` emitted right after it (`l0` = XMM live after `o0`): `movsd d, s; sqrtsd d, d`
/// becomes `sqrtsd d, s`, and a pure producer of `a` whose value `o0` = `movsd b, a` copies on while `a` dies is
/// retargeted to write `b`. Returns the replacement for both instructions, `'drop` when both vanish, or nil.
[[nodiscard]] AlVal xa_be_x64_xs_pair_rw(auto ins, auto o0, auto l0) {
  const auto op = al_head(ins);
  const auto op0 = al_head(o0);
  if ((op == int64_t{94}) &&
    ((op0 == int64_t{90}) || (op0 == int64_t{116})) &&
    (al_nth(int64_t{1}, o0) == al_nth(int64_t{1}, ins)) &&
    (al_nth(int64_t{2}, o0) == al_nth(int64_t{1}, ins))) {
    return al_list(op0, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
  } else if ((op == int64_t{94}) &&
    (op0 == int64_t{262}) &&
    (al_nth(int64_t{1}, o0) == al_nth(int64_t{1}, ins)) &&
    (al_nth(int64_t{2}, o0) == al_nth(int64_t{1}, ins))) {
    return al_list(
      int64_t{262},
      al_nth(int64_t{1}, ins),
      al_nth(int64_t{2}, ins),
      al_nth(int64_t{3}, o0)
    );
  } else if (((op0 == int64_t{94}) || (op0 == int64_t{152})) &&
    (al_nth(int64_t{2}, o0) == al_nth(int64_t{1}, ins)) &&
    (!(al_nth(int64_t{1}, o0) == al_nth(int64_t{1}, ins))) &&
    ((l0 & al_shl(int64_t{1}, al_nth(int64_t{1}, ins))) == int64_t{0})) {
    const auto n = xa_be_x64_xs_retarget(ins, al_nth(int64_t{1}, o0));
    if (al_is_null(n)) {
      return nullptr;
    } else if (((al_head(n) == int64_t{94}) || (al_head(n) == int64_t{152})) &&
      (al_nth(int64_t{1}, n) == al_nth(int64_t{2}, n))) {
      return al_sym("drop");
    } else if (al_head(n) == int64_t{94}) {
      return al_list(int64_t{152}, al_nth(int64_t{1}, n), al_nth(int64_t{2}, n));
    } else {
      return n;
    }
  } else {
    return nullptr;
  }
}

/// Emit `ins` (a scalar `movsd d, s` register copy becomes the full-width `movdqa d, s`, which register renaming
/// eliminates and which carries no false dependency on `d`) or fold it into the next emitted instruction.
[[nodiscard]] AlVal xa_be_x64_xs_bwd_pair(auto ins, auto rem, auto live, auto out, auto outl) {
  const auto o0 = al_if(al_is_pair(out), [&]() { return al_head(out); }, [&]() { return nullptr; });
  const auto l0 = al_if(al_is_pair(outl), [&]() { return al_head(outl); }, [&]() { return int64_t{65535}; });
  const auto n = al_if(al_is_null(o0), [&]() { return nullptr; }, [&]() { return xa_be_x64_xs_pair_rw(ins, o0, l0); });
  if (al_is_null(n)) {
    const auto e = al_if((al_head(ins) == int64_t{94}), [&]() { return al_list(int64_t{152}, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)); }, [&]() { return ins; });
    return xa_be_x64_xs_bwd(
      rem,
      xa_be_x64_xs_live_before(ins, live),
      al_cons(e, out),
      al_cons(live, outl)
    );
  } else if (al_eq(n, al_sym("drop"))) {
    return xa_be_x64_xs_bwd(rem, l0, al_tail(out), al_tail(outl));
  } else {
    return xa_be_x64_xs_bwd(
      rem,
      xa_be_x64_xs_live_before(n, l0),
      al_cons(n, al_tail(out)),
      al_cons(l0, al_tail(outl))
    );
  }
}

/// Backward block-local scalar XMM liveness rewrite of reversed IR `rev` (`live` = XMM live after `(car rev)`, `outl`
/// parallels `out` with each instruction's live-after mask): drops self copies and dead pure defs, then folds pairs.
[[nodiscard]] AlVal xa_be_x64_xs_bwd(auto rev, auto live, auto out, auto outl) {
  if (al_is_null(rev)) {
    return out;
  } else {
    const auto ins = al_head(rev);
    const auto op = al_head(ins);
    const auto cls = xa_be_x64_xs_class(op);
    if (cls == int64_t{2}) {
      return xa_be_x64_xs_bwd(al_tail(rev), int64_t{65535}, al_cons(ins, out), al_cons(live, outl));
    } else if (!(cls == int64_t{1})) {
      return xa_be_x64_xs_bwd(al_tail(rev), live, al_cons(ins, out), al_cons(live, outl));
    } else if (((op == int64_t{94}) || (op == int64_t{152})) &&
      (al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins))) {
      return xa_be_x64_xs_bwd(al_tail(rev), live, out, outl);
    } else if (al_truthy(xa_be_x64_xs_pure_def_p(ins)) &&
      ((live & al_shl(int64_t{1}, al_nth(int64_t{1}, ins))) == int64_t{0})) {
      return xa_be_x64_xs_bwd(al_tail(rev), live, out, outl);
    } else {
      return xa_be_x64_xs_bwd_pair(ins, al_tail(rev), live, out, outl);
    }
  }
}

/// Drop every `(key . x)` fact of alist `m` whose XMM register is `x`.
[[nodiscard]] AlVal xa_be_x64_xs_kill_reg(auto m, auto x, auto acc) {
  if (al_is_null(m)) {
    return acc;
  } else if (al_tail(al_head(m)) == x) {
    return xa_be_x64_xs_kill_reg(al_tail(m), x, acc);
  } else {
    return xa_be_x64_xs_kill_reg(al_tail(m), x, al_cons(al_head(m), acc));
  }
}

/// Drop every register-equality fact `(a . b)` of alist `m` naming XMM register `x` on either side.
[[nodiscard]] AlVal xa_be_x64_xs_kill_eq(auto m, auto x, auto acc) {
  if (al_is_null(m)) {
    return acc;
  } else if ((al_head(al_head(m)) == x) || (al_tail(al_head(m)) == x)) {
    return xa_be_x64_xs_kill_eq(al_tail(m), x, acc);
  } else {
    return xa_be_x64_xs_kill_eq(al_tail(m), x, al_cons(al_head(m), acc));
  }
}

/// Drop every slot fact `(off . x)` whose 8-byte slot `[rbp + off]` overlaps the written bytes `[k, k + w)`.
[[nodiscard]] AlVal xa_be_x64_xs_kill_slot(auto m, auto k, auto w, auto acc) {
  if (al_is_null(m)) {
    return acc;
  } else if (al_truthy([&]() -> AlVal {
    const auto off = al_head(al_head(m));
    return ((off < al_fx_add(k, w)) && (k < al_fx_add(off, int64_t{8})));
  }())) {
    return xa_be_x64_xs_kill_slot(al_tail(m), k, w, acc);
  } else {
    return xa_be_x64_xs_kill_slot(al_tail(m), k, w, al_cons(al_head(m), acc));
  }
}

/// The XMM register a slot fact records for `[rbp + off]`, or -1.
[[nodiscard]] AlVal xa_be_x64_xs_slot_get(auto m, auto off) {
  if (al_is_null(m)) {
    return int64_t{-1};
  } else if (al_head(al_head(m)) == off) {
    return al_tail(al_head(m));
  } else {
    return xa_be_x64_xs_slot_get(al_tail(m), off);
  }
}

/// True when equality alist `m` records that XMM registers `a` and `b` hold the same low lane.
[[nodiscard]] AlVal xa_be_x64_xs_eq_p(auto m, auto a, auto b) {
  if (al_is_null(m)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto p = al_head(m);
    return (((al_head(p) == a) && (al_tail(p) == b)) || ((al_head(p) == b) && (al_tail(p) == a)));
  }())) {
    return true;
  } else {
    return xa_be_x64_xs_eq_p(al_tail(m), a, b);
  }
}

/// Collapse `(4/15/16 cr val); (1 t s); (1 s cr); (1 cr t)` (or symmetric `(1 t cr); (1 cr s); (1 s t)`) with dead `t`
/// into `(1 cr s); (4/15/16 s val)`, eliminating 2-cycle parallel-copy swaps after rematerialized return constants.
[[nodiscard]] AlVal xa_be_x64_lv_fold_const_swap(auto ins, auto op, auto rem, auto o0, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  if (((op == int64_t{4}) || (op == int64_t{15}) || (op == int64_t{16})) &&
    al_is_pair(al_tail(out)) &&
    al_is_pair(al_tail(al_tail(out)))) {
    const auto cr = al_nth(int64_t{1}, ins);
    const auto t0 = al_nth(int64_t{1}, o0);
    const auto s0 = al_nth(int64_t{2}, o0);
    const auto o1 = al_nth(int64_t{1}, out);
    const auto o2 = al_nth(int64_t{2}, out);
    const auto l2 = al_nth(int64_t{2}, out_lives);
    const auto s = [&]() -> AlVal {
      if ((al_head(o1) == int64_t{1}) &&
        (al_head(o2) == int64_t{1}) &&
        (al_nth(int64_t{1}, o1) == s0) &&
        (al_nth(int64_t{2}, o1) == cr) &&
        (al_nth(int64_t{1}, o2) == cr) &&
        (al_nth(int64_t{2}, o2) == t0)) {
        return s0;
      } else if ((al_head(o1) == int64_t{1}) &&
        (al_head(o2) == int64_t{1}) &&
        (s0 == cr) &&
        (al_nth(int64_t{1}, o1) == cr) &&
        (al_nth(int64_t{1}, o2) == al_nth(int64_t{2}, o1)) &&
        (al_nth(int64_t{2}, o2) == t0)) {
        return al_nth(int64_t{2}, o1);
      } else {
        return int64_t{-1};
      }
    }();
    if ((s >= int64_t{0}) &&
      (!(s == cr)) &&
      (!(t0 == cr)) &&
      (!(t0 == s)) &&
      (!(cr == int64_t{4})) &&
      (!(cr == int64_t{5})) &&
      (!(s == int64_t{4})) &&
      (!(s == int64_t{5})) &&
      (!(t0 == int64_t{4})) &&
      (!(t0 == int64_t{5})) &&
      ((l2 & al_shl(int64_t{1}, t0)) == int64_t{0})) {
      const auto n2 = al_list(op, s, al_nth(int64_t{2}, ins));
      const auto n1 = al_list(int64_t{1}, cr, s);
      const auto lm = xa_be_x64_lv_step(n2, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
      const auto nl = xa_be_x64_lv_step(n1, lm, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
      return al_list(
        rem,
        nl,
        al_cons(n1, al_cons(n2, al_tail(al_tail(al_tail(out))))),
        al_cons(lm, al_cons(l2, al_tail(al_tail(al_tail(out_lives)))))
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when `(3 5 off r)` precedes `ins` within `fuel` non-clobbering ops (proving `r` still caches `[rbp+off]`).
// local
[[nodiscard]] AlVal xa_be_x64_lv_has_prior_spill_p(auto r, auto off, auto rem, int64_t fuel) {
  if (al_is_null(rem) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto x = al_head(rem);
    const auto op = al_head(x);
    if ((op == int64_t{3}) &&
      (al_nth(int64_t{1}, x) == int64_t{5}) &&
      (al_nth(int64_t{2}, x) == off) &&
      (al_nth(int64_t{3}, x) == r)) {
      return true;
    } else if ((op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{10}) ||
      (op == int64_t{13}) ||
      (op == int64_t{22}) ||
      (op == int64_t{28}) ||
      (op == int64_t{263}) ||
      (((op == int64_t{1}) ||
          (op == int64_t{2}) ||
          (op == int64_t{4}) ||
          (op == int64_t{14}) ||
          (op == int64_t{38}) ||
          (op == int64_t{135}) ||
          (op == int64_t{245}) ||
          (op == int64_t{261})) &&
        (!(al_nth(int64_t{1}, x) == r)))) {
      return xa_be_x64_lv_has_prior_spill_p(r, off, al_tail(rem), al_fx_sub(fuel, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Handle `(14 r base disp)` folds in `lv-rewrite-blk`: preserve cached spill reg across `lea; test; jcc; reload`,
/// or fold `lea` directly into a following memory/SIB op (at distance 0 or across 1..2 independent pure/load ops).
[[nodiscard]] AlVal xa_be_x64_lv_rw_lea(auto ins, auto rem, auto o0, auto o0_op, auto l0, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  const auto r = al_nth(int64_t{1}, ins);
  const auto base = al_nth(int64_t{2}, ins);
  const auto disp = al_nth(int64_t{3}, ins);
  const auto f0 = al_if(al_truthy(xa_be_x64_lv_lea_dies_p(r, o0, l0)), [&]() { return xa_be_x64_lv_fold_lea_mem(r, base, disp, o0); }, [&]() { return nullptr; });
  if (!al_is_null(f0)) {
    return al_list(
      rem,
      xa_be_x64_lv_step(f0, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
      al_cons(f0, al_tail(out)),
      al_cons(l0, al_tail(out_lives))
    );
  } else if ((r == base) &&
    (!(r == int64_t{4})) &&
    (!(r == int64_t{5})) &&
    (o0_op == int64_t{13}) &&
    (al_nth(int64_t{1}, o0) == r) &&
    ((l0 & al_shl(int64_t{1}, r)) == int64_t{0}) &&
    al_is_pair(al_tail(out)) &&
    al_is_pair(al_tail(al_tail(out))) &&
    al_truthy([&]() -> AlVal {
      const auto o1 = al_nth(int64_t{1}, out);
      const auto o2 = al_nth(int64_t{2}, out);
      return al_and(
        ((al_head(o1) == int64_t{5}) || (al_head(o1) == int64_t{6})),
        [&]() -> AlVal {
          return al_and(
            (al_head(o2) == int64_t{2}),
            [&]() -> AlVal {
              return al_and(
                (al_nth(int64_t{2}, o2) == int64_t{5}),
                [&]() -> AlVal {
                  return al_and(
                    (al_nth(int64_t{3}, o2) < int64_t{-8}),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_nth(int64_t{1}, o2) == int64_t{4})),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_nth(int64_t{1}, o2) == int64_t{5})),
                            [&]() -> AlVal {
                              return xa_be_x64_lv_has_prior_spill_p(r, al_nth(int64_t{3}, o2), rem, int64_t{6});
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
    }())) {
    const auto o1 = al_nth(int64_t{1}, out);
    const auto o2 = al_nth(int64_t{2}, out);
    const auto l2 = al_nth(int64_t{2}, out_lives);
    const auto dst = al_nth(int64_t{1}, o2);
    const auto tin = xa_be_x64_lv_tgt_in(al_nth(int64_t{2}, o1), lbl_to_bid, live_in_m);
    const auto tf = [&]() -> AlVal {
      if (tin < int64_t{0}) {
        return int64_t{-1};
      } else {
        return xa_be_x64_lv_pick_free_sc(
          int64_t{-1},
          (l2 | (tin | (al_shl(int64_t{1}, r) | al_shl(int64_t{1}, dst)))),
          [&]() -> AlVal {
            if (al_is_int(al_nth(int64_t{2}, o0)) &&
              (al_nth(int64_t{2}, o0) >= int64_t{0}) &&
              (al_nth(int64_t{2}, o0) <= int64_t{127})) {
              return sexp(
                int64_t{10},
                int64_t{0},
                int64_t{1},
                int64_t{2},
                int64_t{6},
                int64_t{7},
                int64_t{8},
                int64_t{9}
              );
            } else {
              return sexp(
                int64_t{10},
                int64_t{1},
                int64_t{2},
                int64_t{6},
                int64_t{7},
                int64_t{8},
                int64_t{9}
              );
            }
          }()
        );
      }
    }();
    if (tf < int64_t{0}) {
      return nullptr;
    } else {
      const auto bseq = al_list(
        o1,
        al_list(int64_t{13}, tf, al_nth(int64_t{2}, o0)),
        al_list(int64_t{14}, tf, r, disp)
      );
      const auto rev = al_if((dst == r), [&]() { return bseq; }, [&]() { return al_cons(al_list(int64_t{1}, dst, r), bseq); });
      const auto res = xa_be_x64_lv_prepend_rewritten(
        rev,
        l2,
        al_tail(al_tail(al_tail(out))),
        al_tail(al_tail(al_tail(out_lives))),
        lbl_to_bid,
        live_in_m,
        call_arity_m,
        ret_mask
      );
      return al_list(rem, al_nth(int64_t{0}, res), al_nth(int64_t{1}, res), al_nth(int64_t{2}, res));
    }
  } else if (al_is_pair(al_tail(out)) &&
    al_truthy(xa_be_x64_lv_lea_dies_p(r, al_nth(int64_t{1}, out), al_nth(int64_t{1}, out_lives))) &&
    al_truthy([&]() -> AlVal {
      const auto mw = xa_be_x64_lv_straight_rw_mask(o0);
      return ((mw >= int64_t{0}) &&
        ((mw & (al_shl(int64_t{1}, r) | al_shl(int64_t{1}, base))) == int64_t{0}) &&
        (!(o0_op == int64_t{3})) &&
        (!(o0_op == int64_t{39})) &&
        (!(o0_op == int64_t{136})) &&
        (!(o0_op == int64_t{144})) &&
        (!(o0_op == int64_t{142})));
    }())) {
    const auto f1 = xa_be_x64_lv_fold_lea_mem(r, base, disp, al_nth(int64_t{1}, out));
    if (al_is_null(f1)) {
      return nullptr;
    } else {
      const auto l1 = al_nth(int64_t{1}, out_lives);
      const auto l_mid = xa_be_x64_lv_step(f1, l1, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
      return al_list(
        rem,
        xa_be_x64_lv_step(o0, l_mid, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
        al_cons(o0, al_cons(f1, al_tail(al_tail(out)))),
        al_cons(l_mid, al_cons(l1, al_tail(al_tail(out_lives))))
      );
    }
  } else if (al_is_pair(al_tail(out)) &&
    al_is_pair(al_tail(al_tail(out))) &&
    al_truthy(xa_be_x64_lv_lea_dies_p(r, al_nth(int64_t{2}, out), al_nth(int64_t{2}, out_lives))) &&
    al_truthy([&]() -> AlVal {
      const auto m0 = xa_be_x64_lv_straight_rw_mask(o0);
      const auto m1 = xa_be_x64_lv_straight_rw_mask(al_nth(int64_t{1}, out));
      const auto rb = (al_shl(int64_t{1}, r) | al_shl(int64_t{1}, base));
      return ((m0 >= int64_t{0}) && (m1 >= int64_t{0}) && (((m0 | m1) & rb) == int64_t{0}));
    }())) {
    const auto f2 = xa_be_x64_lv_fold_lea_mem(r, base, disp, al_nth(int64_t{2}, out));
    if (al_is_null(f2)) {
      return nullptr;
    } else {
      const auto res = xa_be_x64_lv_prepend_rewritten(
        al_list(f2, al_nth(int64_t{1}, out), o0),
        al_nth(int64_t{2}, out_lives),
        al_tail(al_tail(al_tail(out))),
        al_tail(al_tail(al_tail(out_lives))),
        lbl_to_bid,
        live_in_m,
        call_arity_m,
        ret_mask
      );
      return al_list(rem, al_nth(int64_t{0}, res), al_nth(int64_t{1}, res), al_nth(int64_t{2}, res));
    }
  } else {
    return nullptr;
  }
}

/// The frame bytes `(off . width)` that `ins` stores at `[rbp + off]`, `'all` when it may write any frame slot
/// (rbp-based indexed stores and atomics, string moves, writing rbp or letting the frame address escape), else nil.
/// Stores through any other base register never reach the unescaped frame, as in the forward GPR slot cache.
[[nodiscard]] AlVal xa_be_x64_xs_frame_write(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{3}:
      case int64_t{142}:
      case int64_t{96}:
      {
        if (al_nth(int64_t{1}, ins) == int64_t{5}) {
          return al_cons(al_nth(int64_t{2}, ins), int64_t{8});
        } else {
          return nullptr;
        }
      }
      case int64_t{136}:
      case int64_t{115}:
      {
        if (al_nth(int64_t{1}, ins) == int64_t{5}) {
          return al_cons(al_nth(int64_t{2}, ins), int64_t{4});
        } else {
          return nullptr;
        }
      }
      case int64_t{144}:
      {
        if (al_nth(int64_t{1}, ins) == int64_t{5}) {
          return al_cons(al_nth(int64_t{2}, ins), int64_t{2});
        } else {
          return nullptr;
        }
      }
      case int64_t{39}:
      {
        if (al_nth(int64_t{1}, ins) == int64_t{5}) {
          return al_cons(al_nth(int64_t{2}, ins), int64_t{1});
        } else {
          return nullptr;
        }
      }
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{190}:
      case int64_t{211}:
      case int64_t{248}:
      {
        if ((al_nth(int64_t{1}, ins) == int64_t{5}) || (al_nth(int64_t{2}, ins) == int64_t{5})) {
          return al_sym("all");
        } else {
          return nullptr;
        }
      }
      case int64_t{72}:
      case int64_t{73}:
      case int64_t{74}:
      {
        if (al_nth(int64_t{1}, ins) == int64_t{5}) {
          return al_sym("all");
        } else {
          return nullptr;
        }
      }
      case int64_t{54}:
      case int64_t{55}:
      case int64_t{243}:
      case int64_t{244}:
      {
        return al_sym("all");
      }
      default: break;
    }
  }
  if (al_truthy(xa_be_x64_sh_rbp_escape_p(ins)) ||
    (!((xa_be_x64_rcs_def_mask(ins, nullptr) & int64_t{32}) == int64_t{0}))) {
    return al_sym("all");
  } else {
    return nullptr;
  }
}

/// Same-block XMM fact update for an instruction kept as is: kill slot facts its frame store overlaps and every fact
/// about the XMM register it writes, then record a frame spill `movsd [rbp + off], x` (off within `smin..-8`).
[[nodiscard]] AlVal xa_be_x64_xs_fwd_step(auto ins, auto smin, auto sm, auto em) {
  const auto w = xa_be_x64_xs_frame_write(ins);
  const auto sm1 = [&]() -> AlVal {
    if (al_eq(w, al_sym("all"))) {
      return nullptr;
    } else if (al_is_null(w)) {
      return sm;
    } else {
      return xa_be_x64_xs_kill_slot(sm, al_head(w), al_tail(w), nullptr);
    }
  }();
  const auto x = xa_be_x64_xs_dst(ins);
  const auto sm2 = al_if((x < int64_t{0}), [&]() { return sm1; }, [&]() { return xa_be_x64_xs_kill_reg(sm1, x, nullptr); });
  const auto em2 = al_if((x < int64_t{0}), [&]() { return em; }, [&]() { return xa_be_x64_xs_kill_eq(em, x, nullptr); });
  if ((al_head(ins) == int64_t{96}) &&
    (al_nth(int64_t{1}, ins) == int64_t{5}) &&
    (al_nth(int64_t{2}, ins) < int64_t{0}) &&
    (al_nth(int64_t{2}, ins) >= smin) &&
    (!(al_truthy(xa_be_x64_list_longer_p(sm2, int64_t{24}))))) {
    return al_cons(al_cons(al_cons(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins)), sm2), em2);
  } else {
    return al_cons(sm2, em2);
  }
}

/// Forward same-block XMM store-to-load forwarding and copy elimination over straight-line code: a reload of a frame
/// slot whose spilled value still sits in an XMM register becomes a register copy (or vanishes), and a copy between
/// registers already holding the same low lane vanishes. Labels, calls, jumps and returns clear every fact; frame
/// slots are raw (non-GC) scalar spills, so no copying-GC update can reach them.
[[nodiscard]] AlVal xa_be_x64_xs_fwd(auto xs, auto smin, auto sm, auto em, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if ((op == int64_t{0}) ||
      ((xa_be_x64_xs_class(op) == int64_t{2}) && (!(op == int64_t{5})) && (!(op == int64_t{6})))) {
      return xa_be_x64_xs_fwd(r1, smin, nullptr, nullptr, al_cons(ins, acc));
    } else if ((op == int64_t{95}) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      (al_nth(int64_t{3}, ins) < int64_t{0}) &&
      (al_nth(int64_t{3}, ins) >= smin)) {
      const auto x = al_nth(int64_t{1}, ins);
      const auto off = al_nth(int64_t{3}, ins);
      const auto y = xa_be_x64_xs_slot_get(sm, off);
      const auto sm1 = xa_be_x64_xs_kill_reg(sm, x, nullptr);
      const auto em1 = xa_be_x64_xs_kill_eq(em, x, nullptr);
      if (y == x) {
        return xa_be_x64_xs_fwd(r1, smin, sm, em, acc);
      } else if (y >= int64_t{0}) {
        return xa_be_x64_xs_fwd(
          r1,
          smin,
          al_cons(al_cons(off, x), sm1),
          al_cons(al_cons(x, y), em1),
          al_cons(al_list(int64_t{94}, x, y), acc)
        );
      } else {
        return xa_be_x64_xs_fwd(
          r1,
          smin,
          al_if(al_truthy(xa_be_x64_list_longer_p(sm1, int64_t{24})), [&]() { return nullptr; }, [&]() { return al_cons(al_cons(off, x), sm1); }),
          em1,
          al_cons(ins, acc)
        );
      }
    } else if (((op == int64_t{94}) || (op == int64_t{152})) &&
      ((al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins)) ||
        al_truthy(xa_be_x64_xs_eq_p(em, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins))))) {
      return xa_be_x64_xs_fwd(r1, smin, sm, em, acc);
    } else if ((op == int64_t{94}) || (op == int64_t{152})) {
      const auto d = al_nth(int64_t{1}, ins);
      return xa_be_x64_xs_fwd(
        r1,
        smin,
        xa_be_x64_xs_kill_reg(sm, d, nullptr),
        al_cons(al_cons(d, al_nth(int64_t{2}, ins)), xa_be_x64_xs_kill_eq(em, d, nullptr)),
        al_cons(ins, acc)
      );
    } else {
      const auto st = xa_be_x64_xs_fwd_step(ins, smin, sm, em);
      return xa_be_x64_xs_fwd(r1, smin, al_head(st), al_tail(st), al_cons(ins, acc));
    }
  }
}

/// Break partial-register false XMM dependencies before `cvtsi2sd d, r` and cross-register `sqrtsd`/`cvtss2sd`/
/// `cvtsd2ss` (`d != s`) by inserting a 0-latency `pxor d, d` (op 168, flag-preserving) unless `prev` already zeroed `d`.
// local
[[nodiscard]] AlVal xa_be_x64_xs_dep_break(auto xs, auto prev, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto need_p = ((op == int64_t{92}) ||
      (((op == int64_t{90}) || (op == int64_t{116}) || (op == int64_t{117})) &&
        (!(al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins)))));
    if (al_truthy(need_p) &&
      (!(al_is_pair(prev) &&
        (al_head(prev) == int64_t{168}) &&
        (al_nth(int64_t{1}, prev) == al_nth(int64_t{1}, ins)) &&
        (al_nth(int64_t{2}, prev) == al_nth(int64_t{1}, ins))))) {
      const auto d = al_nth(int64_t{1}, ins);
      return xa_be_x64_xs_dep_break(
        al_tail(xs),
        ins,
        al_cons(ins, al_cons(al_list(int64_t{168}, d, d), acc))
      );
    } else {
      return xa_be_x64_xs_dep_break(al_tail(xs), ins, al_cons(ins, acc));
    }
  }
}

/// Rewrite `jb Lf; je Lt; [jmp Lf]` (from ordered FP `==`) to `jne Lf; jb Lf; [jmp Lt]` (dropping `jmp Lt` when `Lt`
/// follows), or to the 2-branch `jne Lf; jae Lt` when `Lf:` is the immediate fallthrough label, so `<` and `>` share
/// one predictable `jne` and the carry branch only fires on NaN (0% taken on finite floats).
// local
[[nodiscard]] AlVal xa_be_x64_fcmp_br_opt(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto i0 = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto i1 = al_if(al_is_pair(r1), [&]() { return al_head(r1); }, [&]() { return nullptr; });
    const auto r2 = al_if(al_is_pair(r1), [&]() { return al_tail(r1); }, [&]() { return nullptr; });
    const auto i2 = al_if(al_is_pair(r2), [&]() { return al_head(r2); }, [&]() { return nullptr; });
    if ((al_head(i0) == int64_t{5}) &&
      al_equal(al_nth(int64_t{1}, i0), "b") &&
      al_is_pair(i1) &&
      (al_head(i1) == int64_t{5}) &&
      al_equal(al_nth(int64_t{1}, i1), "e") &&
      (!(al_equal(al_nth(int64_t{2}, i0), al_nth(int64_t{2}, i1)))) &&
      al_is_pair(i2)) {
      const auto lf = al_nth(int64_t{2}, i0);
      const auto lt = al_nth(int64_t{2}, i1);
      if ((al_head(i2) == int64_t{7}) && al_equal(al_nth(int64_t{1}, i2), lf)) {
        const auto r3 = al_tail(r2);
        const auto fall_t = (al_is_pair(r3) &&
          (al_head(al_head(r3)) == int64_t{0}) &&
          al_equal(al_nth(int64_t{1}, al_head(r3)), lt));
        const auto a1 = al_cons(al_list(int64_t{5}, "b", lf), al_cons(al_list(int64_t{5}, "ne", lf), acc));
        return xa_be_x64_fcmp_br_opt(
          r3,
          al_if(al_truthy(fall_t), [&]() { return a1; }, [&]() { return al_cons(al_list(int64_t{7}, lt), a1); })
        );
      } else if ((al_head(i2) == int64_t{0}) && al_equal(al_nth(int64_t{1}, i2), lf)) {
        return xa_be_x64_fcmp_br_opt(
          r2,
          al_cons(al_list(int64_t{5}, "ae", lt), al_cons(al_list(int64_t{5}, "ne", lf), acc))
        );
      } else {
        return xa_be_x64_fcmp_br_opt(r1, al_cons(i0, acc));
      }
    } else {
      return xa_be_x64_fcmp_br_opt(r1, al_cons(i0, acc));
    }
  }
}

/// Scalar XMM machine peepholes for a function whose XMM use is purely scalar (never SIMD): same-block XMM
/// store-to-load forwarding and copy elimination (framed functions with an unescaped frame), then block-local XMM
/// liveness rewrites, emitting every remaining `movsd` register copy as a rename-eliminated full `movdqa`, followed by
/// low-mispredict `f64=` branch ordering and partial-XMM dependency breaking (`pxor` before `cvtsi2sd`/`sqrtsd`).
[[nodiscard]] AlVal xa_be_x64_xs_peep(auto ir, auto fr, auto has_fp_get_p, auto safe_slot_min) {
  if (al_is_null(ir)) {
    return ir;
  } else {
    const auto s1 = [&]() -> AlVal {
      if (al_truthy(xa_be_x64_fr_has_simd(fr)) ||
        (!(al_truthy(xa_be_x64_xs_scalar_ir_p(ir, nullptr))))) {
        return ir;
      } else {
        const auto f = al_if((al_truthy(has_fp_get_p) || al_truthy(xa_be_x64_fr_frameless_p(fr))), [&]() { return ir; }, [&]() { return xa_be_x64_xs_fwd(ir, safe_slot_min, nullptr, nullptr, nullptr); });
        return xa_be_x64_xs_bwd(al_reverse(f), int64_t{65535}, nullptr, nullptr);
      }
    }();
    return xa_be_x64_xs_dep_break(xa_be_x64_fcmp_br_opt(s1, nullptr), nullptr, nullptr);
  }
}

/// Scan template DAG `tdag` to compute node use-counts, `iv-uses`, `ones`/`zero`/`mul` flags, and `mul-inv`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_dag_info_loop(auto tdag, auto i, auto n, auto uses, auto iv_uses, auto flg, auto mul_inv) {
  if (i >= n) {
    return al_list(
      uses,
      iv_uses,
      al_nth(int64_t{0}, flg),
      al_nth(int64_t{1}, flg),
      al_nth(int64_t{2}, flg),
      mul_inv
    );
  } else {
    const auto nd = al_vec_ref(tdag, i);
    const auto tag = al_head(nd);
    const auto ones = al_nth(int64_t{0}, flg);
    const auto zr = al_nth(int64_t{1}, flg);
    const auto hmul = al_nth(int64_t{2}, flg);
    if (al_eq(tag, al_sym("iv")) ||
      al_eq(tag, al_sym("inv")) ||
      al_eq(tag, al_sym("ld")) ||
      al_eq(tag, al_sym("acc"))) {
      return xa_be_x64_avx_dag_info_loop(
        tdag,
        al_fx_add(i, int64_t{1}),
        n,
        uses,
        iv_uses,
        flg,
        mul_inv
      );
    } else if (al_eq(tag, al_sym("un"))) {
      const auto op = al_nth(int64_t{1}, nd);
      const auto a = al_nth(int64_t{2}, nd);
      const auto u1 = al_vec_set(uses, a, al_fx_add(al_vec_ref(uses, a), int64_t{1}));
      return xa_be_x64_avx_dag_info_loop(
        tdag,
        al_fx_add(i, int64_t{1}),
        n,
        u1,
        iv_uses,
        al_list(
          al_or(ones, [&]() -> AlVal { return al_eq(op, al_sym("not")); }),
          al_or(zr, [&]() -> AlVal { return al_eq(op, al_sym("neg")); }),
          hmul
        ),
        mul_inv
      );
    } else if (al_eq(tag, al_sym("sh"))) {
      const auto a = al_nth(int64_t{2}, nd);
      const auto u1 = al_vec_set(uses, a, al_fx_add(al_vec_ref(uses, a), int64_t{1}));
      return xa_be_x64_avx_dag_info_loop(
        tdag,
        al_fx_add(i, int64_t{1}),
        n,
        u1,
        iv_uses,
        flg,
        mul_inv
      );
    } else {
      const auto op = al_nth(int64_t{1}, nd);
      const auto a = al_nth(int64_t{2}, nd);
      const auto b = al_nth(int64_t{3}, nd);
      const auto u1 = al_vec_set(uses, a, al_fx_add(al_vec_ref(uses, a), int64_t{1}));
      const auto u2 = al_vec_set(u1, b, al_fx_add(al_vec_ref(u1, b), int64_t{1}));
      const auto mp = al_eq(op, al_sym("mul"));
      const auto mi1 = [&]() -> AlVal {
        if (al_truthy(mp)) {
          const auto na = al_vec_ref(tdag, a);
          const auto nb = al_vec_ref(tdag, b);
          if (al_eq(al_head(nb), al_sym("inv"))) {
            return al_put(mul_inv, al_nth(int64_t{1}, nb), true);
          } else if (al_eq(al_head(na), al_sym("inv"))) {
            return al_put(mul_inv, al_nth(int64_t{1}, na), true);
          } else {
            return mul_inv;
          }
        } else {
          return mul_inv;
        }
      }();
      return xa_be_x64_avx_dag_info_loop(
        tdag,
        al_fx_add(i, int64_t{1}),
        n,
        u2,
        iv_uses,
        al_list(ones, zr, al_or(hmul, [&]() -> AlVal { return mp; })),
        mi1
      );
    }
  }
}

/// Add accumulator root references into `uses`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_dag_add_roots(auto roots, auto uses) {
  if (al_is_null(roots)) {
    return uses;
  } else {
    const auto tid = al_nth(int64_t{2}, al_head(roots));
    return xa_be_x64_avx_dag_add_roots(
      al_tail(roots),
      al_vec_set(uses, tid, al_fx_add(al_vec_ref(uses, tid), int64_t{1}))
    );
  }
}

/// Sum total DAG uses per deduplicated `iv-vec` index into `iv-uses`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_dag_sum_ivs(auto tdag, auto i, auto n, auto uses, auto iv_uses) {
  if (i >= n) {
    return iv_uses;
  } else {
    const auto nd = al_vec_ref(tdag, i);
    return xa_be_x64_avx_dag_sum_ivs(
      tdag,
      al_fx_add(i, int64_t{1}),
      n,
      uses,
      [&]() -> AlVal {
        if (al_eq(al_head(nd), al_sym("iv"))) {
          const auto idx = al_nth(int64_t{1}, nd);
          return al_vec_set(iv_uses, idx, al_fx_add(al_vec_ref(iv_uses, idx), al_vec_ref(uses, i)));
        } else {
          return iv_uses;
        }
      }()
    );
  }
}

/// Build a list `(0 1 k k+1 ... 15)` of free YMM register indices with reserved scratch `0` and `1` first.
[[nodiscard]] AlVal xa_be_x64_avx_free_list(auto k, auto acc) {
  if (k >= int64_t{16}) {
    return al_cons(int64_t{0}, al_cons(int64_t{1}, al_reverse(acc)));
  } else {
    return xa_be_x64_avx_free_list(al_fx_add(k, int64_t{1}), al_cons(k, acc));
  }
}

/// Allocate sequential YMM registers for list `xs` starting at `nxt`, returning `(list vec-of-ymms next-ymm)`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_alloc_seq(auto xs, auto nxt, auto acc) {
  if (al_is_null(xs)) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), nxt);
  } else {
    return xa_be_x64_avx_alloc_seq(al_tail(xs), al_fx_add(nxt, int64_t{1}), al_cons(nxt, acc));
  }
}

/// Allocate sequential YMM registers for each key in `ks`, returning `(list map next-ymm)`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_alloc_map(auto ks, auto nxt, auto m) {
  if (al_is_null(ks)) {
    return al_list(m, nxt);
  } else {
    return xa_be_x64_avx_alloc_map(
      al_tail(ks),
      al_fx_add(nxt, int64_t{1}),
      al_put(m, al_head(ks), nxt)
    );
  }
}

/// Extract IV register numbers from `ivs` alist.
// local
[[nodiscard]] AlVal xa_be_x64_avx_iv_regs(auto ivs, auto acc) {
  if (al_is_null(ivs)) {
    return al_reverse(acc);
  } else {
    return xa_be_x64_avx_iv_regs(al_tail(ivs), al_cons(al_head(al_head(ivs)), acc));
  }
}

/// Assign pinned YMM registers (starting at `ymm2`, keeping `ymm0`/`ymm1` always free) for `nv` (`1` or `2`) 4-lane groups.
/// Returns a 10-slot vec: `0:inv-ys 1:mhi-m 2:ones-y 3:zero-y 4:delta-m 5:iv0 6:iv1 7:acc0 8:acc1 9:free`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_alloc_pins(auto plan, auto info, int64_t nv) {
  const auto iv_vecs = al_nth(int64_t{1}, plan);
  const auto inv_consts = al_nth(int64_t{2}, plan);
  const auto acc_roots = al_nth(int64_t{3}, plan);
  const auto ivs = al_nth(int64_t{4}, plan);
  const auto ones_p = al_nth(int64_t{2}, info);
  const auto zero_p = al_nth(int64_t{3}, info);
  const auto mul_inv = al_nth(int64_t{5}, info);
  const auto r0 = xa_be_x64_avx_alloc_seq(inv_consts, int64_t{2}, nullptr);
  const auto r1 = xa_be_x64_avx_alloc_map(al_map_keys(mul_inv), al_nth(int64_t{1}, r0), AlMap{});
  const auto n0 = al_nth(int64_t{1}, r1);
  const auto ones_y = al_if(al_truthy(ones_p), [&]() { return n0; }, [&]() { return int64_t{-1}; });
  const auto n1 = al_if(al_truthy(ones_p), [&]() { return al_fx_add(n0, int64_t{1}); }, [&]() { return n0; });
  const auto zero_y = al_if(al_truthy(zero_p), [&]() { return n1; }, [&]() { return int64_t{-1}; });
  const auto n2 = al_if(al_truthy(zero_p), [&]() { return al_fx_add(n1, int64_t{1}); }, [&]() { return n1; });
  const auto rd = xa_be_x64_avx_alloc_map(xa_be_x64_avx_iv_regs(ivs, nullptr), n2, AlMap{});
  const auto ri0 = xa_be_x64_avx_alloc_seq(iv_vecs, al_nth(int64_t{1}, rd), nullptr);
  const auto ri1 = al_if((nv == int64_t{2}), [&]() { return xa_be_x64_avx_alloc_seq(iv_vecs, al_nth(int64_t{1}, ri0), nullptr); }, [&]() { return al_list(nullptr, al_nth(int64_t{1}, ri0)); });
  const auto ra0 = xa_be_x64_avx_alloc_seq(acc_roots, al_nth(int64_t{1}, ri1), nullptr);
  const auto ra1 = al_if((nv == int64_t{2}), [&]() { return xa_be_x64_avx_alloc_seq(acc_roots, al_nth(int64_t{1}, ra0), nullptr); }, [&]() { return al_list(nullptr, al_nth(int64_t{1}, ra0)); });
  const auto end_y = al_nth(int64_t{1}, ra1);
  if (end_y > int64_t{16}) {
    return nullptr;
  } else {
    return std::vector<AlVal>{
      al_nth(int64_t{0}, r0),
      al_nth(int64_t{0}, r1),
      ones_y,
      zero_y,
      al_nth(int64_t{0}, rd),
      al_nth(int64_t{0}, ri0),
      al_nth(int64_t{0}, ri1),
      al_nth(int64_t{0}, ra0),
      al_nth(int64_t{0}, ra1),
      xa_be_x64_avx_free_list(end_y, nullptr),
    };
  }
}

/// Emit GPR instructions computing affine `(base pos neg imm)` into `tmp`, prepended onto reversed `acc`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_emit_aff(auto tmp, auto base, auto pos, auto neg, auto imm, auto acc) {
  const auto init_st = [&]() -> AlVal {
    if (!al_is_null(base)) {
      return al_list(al_cons(al_list(int64_t{1}, tmp, base), acc), pos, imm);
    } else if (!(imm == int64_t{0})) {
      return al_list(al_cons(al_list(int64_t{4}, tmp, imm), acc), pos, int64_t{0});
    } else if (al_is_pair(pos)) {
      return al_list(al_cons(al_list(int64_t{1}, tmp, al_head(pos)), acc), al_tail(pos), imm);
    } else {
      return al_list(al_cons(al_list(int64_t{163}, tmp, tmp), acc), nullptr, int64_t{0});
    }
  }();
  const auto a2 = xa_be_x64_avx_emit_aff_ops(
    tmp,
    int64_t{24},
    neg,
    xa_be_x64_avx_emit_aff_ops(
      tmp,
      int64_t{23},
      al_nth(int64_t{1}, init_st),
      al_nth(int64_t{0}, init_st)
    )
  );
  const auto rem_i = al_nth(int64_t{2}, init_st);
  if (rem_i == int64_t{0}) {
    return a2;
  } else {
    return al_cons(al_list(int64_t{11}, tmp, rem_i), a2);
  }
}

/// Emit `(op tmp r)` for each register `r` in `rs`, prepended onto reversed `acc`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_emit_aff_ops(auto tmp, auto op, auto rs, auto acc) {
  if (al_is_null(rs)) {
    return acc;
  } else {
    return xa_be_x64_avx_emit_aff_ops(
      tmp,
      op,
      al_tail(rs),
      al_cons(al_list(op, tmp, al_head(rs)), acc)
    );
  }
}

/// Emit 256-bit AVX2 preheader broadcasts for invariant constants and `vpshufd $0xB1` high-dword multiplier copies.
[[nodiscard]] AlVal xa_be_x64_avx_emit_consts(auto ics, auto i, auto inv_ys, auto mhi_m, auto tmp, auto acc) {
  if (al_is_null(ics)) {
    return acc;
  } else {
    const auto ck = al_head(ics);
    const auto y = al_vec_ref(inv_ys, i);
    const auto a1 = al_if(al_eq(al_head(ck), al_sym("reg")), [&]() { return xa_be_x64_avx_v256_bcast(y, al_tail(ck), acc); }, [&]() { return xa_be_x64_avx_v256_bcast_imm(y, al_tail(ck), tmp, acc); });
    const auto mh = al_get(mhi_m, i);
    return xa_be_x64_avx_emit_consts(
      al_tail(ics),
      al_fx_add(i, int64_t{1}),
      inv_ys,
      mhi_m,
      tmp,
      al_if(al_is_null(mh), [&]() { return a1; }, [&]() { return al_cons(al_list(int64_t{255}, mh, y, int64_t{177}), a1); })
    );
  }
}

/// Emit 256-bit `ones` (`vpcmpeqb`) and `zero` (`vpxor`) constant masks when needed by `not`/`neg`.
[[nodiscard]] AlVal xa_be_x64_avx_emit_v256_masks(auto pins, auto acc) {
  const auto oy = al_at_c<2>(pins);
  const auto a1 = al_if((oy < int64_t{0}), [&]() { return acc; }, [&]() { return al_cons(al_list(int64_t{131}, oy, oy, oy), acc); });
  const auto zy = al_at_c<3>(pins);
  if (zy < int64_t{0}) {
    return a1;
  } else {
    return al_cons(al_list(int64_t{113}, zy, zy, zy), a1);
  }
}

/// Broadcast `1 * D` into each IV's delta YMM register `delta-m[r]`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_emit_deltas1(auto ivs, auto delta_m, auto tmp, auto acc) {
  if (al_is_null(ivs)) {
    return acc;
  } else {
    const auto ent = al_head(ivs);
    const auto d = al_tail(ent);
    return xa_be_x64_avx_emit_deltas1(
      al_tail(ivs),
      delta_m,
      tmp,
      xa_be_x64_avx_v256_bcast(
        al_get(delta_m, al_head(ent)),
        tmp,
        xa_be_x64_avx_emit_aff(
          tmp,
          nullptr,
          al_nth(int64_t{1}, d),
          al_nth(int64_t{2}, d),
          al_nth(int64_t{3}, d),
          acc
        )
      )
    );
  }
}

/// Scale every IV delta YMM in `delta-m` from `1 * D` to `scale-k * D` (`1..4`).
// local
[[nodiscard]] AlVal xa_be_x64_avx_scale_deltas(auto ivs, auto delta_m, int64_t scale_k, auto acc) {
  if (al_is_null(ivs)) {
    return acc;
  } else {
    return xa_be_x64_avx_scale_deltas(
      al_tail(ivs),
      delta_m,
      scale_k,
      xa_be_x64_avx_scale_y(al_get(delta_m, al_head(al_head(ivs))), scale_k, acc)
    );
  }
}

/// Pack four 64-bit lanes `[r+o0, r+o1, r+o2, r+o3]` into `ymm_y` (`y >= 2`) via 100% VEX ops using scratch `ymm0`/`ymm1`/`tmp`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_pack4(auto y, auto r, auto o0, auto o1, auto o2, auto o3, auto tmp, auto acc) {
  const auto a0 = al_cons(al_list(int64_t{259}, y, tmp), xa_be_x64_avx_emit_aff(
    tmp,
    r,
    al_nth(int64_t{1}, o0),
    al_nth(int64_t{2}, o0),
    al_nth(int64_t{3}, o0),
    acc
  ));
  const auto a1 = al_cons(al_list(int64_t{252}, y, y, int64_t{0}), al_cons(al_list(int64_t{259}, int64_t{0}, tmp), xa_be_x64_avx_emit_aff(
    tmp,
    r,
    al_nth(int64_t{1}, o1),
    al_nth(int64_t{2}, o1),
    al_nth(int64_t{3}, o1),
    a0
  )));
  const auto a2 = al_cons(al_list(int64_t{259}, int64_t{0}, tmp), xa_be_x64_avx_emit_aff(
    tmp,
    r,
    al_nth(int64_t{1}, o2),
    al_nth(int64_t{2}, o2),
    al_nth(int64_t{3}, o2),
    a1
  ));
  const auto a3 = al_cons(al_list(int64_t{252}, int64_t{0}, int64_t{0}, int64_t{1}), al_cons(al_list(int64_t{259}, int64_t{1}, tmp), xa_be_x64_avx_emit_aff(
    tmp,
    r,
    al_nth(int64_t{1}, o3),
    al_nth(int64_t{2}, o3),
    al_nth(int64_t{3}, o3),
    a2
  )));
  return al_cons(al_list(int64_t{257}, y, y, int64_t{0}, int64_t{1}), a3);
}

/// Pack 4-lane AVX2 IV vectors `iv0` (and `iv1 = iv0 + D` when `nv = 2`), optionally shifting `iv0` by `+D` for hybrid modes.
// local
[[nodiscard]] AlVal xa_be_x64_avx_pack_ivs(auto iv_vecs, auto i, auto iv0_ys, auto iv1_ys, auto delta_m, int64_t nv, auto shift0_p, auto tmp, auto acc) {
  if (al_is_null(iv_vecs)) {
    return acc;
  } else {
    const auto ivk = al_head(iv_vecs);
    const auto r = al_nth(int64_t{0}, ivk);
    const auto y0 = al_vec_ref(iv0_ys, i);
    const auto yd = al_get(delta_m, r);
    const auto a1 = xa_be_x64_avx_pack4(
      y0,
      r,
      al_nth(int64_t{1}, ivk),
      al_nth(int64_t{2}, ivk),
      al_nth(int64_t{3}, ivk),
      al_nth(int64_t{4}, ivk),
      tmp,
      acc
    );
    const auto a2 = al_if(al_truthy(shift0_p), [&]() { return al_cons(al_list(int64_t{172}, y0, y0, yd), a1); }, [&]() { return a1; });
    const auto a3 = al_if((nv == int64_t{2}), [&]() { return al_cons(al_list(int64_t{172}, al_vec_ref(iv1_ys, i), y0, yd), a2); }, [&]() { return a2; });
    return xa_be_x64_avx_pack_ivs(
      al_tail(iv_vecs),
      al_fx_add(i, int64_t{1}),
      iv0_ys,
      iv1_ys,
      delta_m,
      nv,
      shift0_p,
      tmp,
      a3
    );
  }
}

/// Add invariant affine delta `d = (nil pos neg imm)` into GPR `tmp`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_emit_aff_add(auto tmp, auto d, auto acc) {
  const auto a2 = xa_be_x64_avx_emit_aff_ops(
    tmp,
    int64_t{24},
    al_nth(int64_t{2}, d),
    xa_be_x64_avx_emit_aff_ops(tmp, int64_t{23}, al_nth(int64_t{1}, d), acc)
  );
  const auto im = al_nth(int64_t{3}, d);
  if (im == int64_t{0}) {
    return a2;
  } else {
    return al_cons(al_list(int64_t{11}, tmp, im), a2);
  }
}

/// Emit identity initialization (`0` via `vpxor`, `-1` via `vpcmpeqb`) for each 256-bit AVX2 accumulator in `acc-roots`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_emit_acc_inits(auto acc_roots, auto i, auto acc_ys, auto acc) {
  if (al_is_null(acc_roots)) {
    return acc;
  } else {
    const auto rop = al_nth(int64_t{1}, al_head(acc_roots));
    const auto ya = al_vec_ref(acc_ys, i);
    return xa_be_x64_avx_emit_acc_inits(
      al_tail(acc_roots),
      al_fx_add(i, int64_t{1}),
      acc_ys,
      al_cons(al_if(al_eq(rop, al_sym("and")), [&]() { return al_list(int64_t{131}, ya, ya, ya); }, [&]() { return al_list(int64_t{113}, ya, ya, ya); }), acc)
    );
  }
}

/// Emit common 256-bit AVX2 preheader: constants, masks, `1*D` deltas, packed IVs (`iv0`/`iv1`), scaled deltas, and acc inits.
// local
[[nodiscard]] AlVal xa_be_x64_avx_emit_v256_pre(auto plan, auto pins, int64_t nv, auto shift0_p, int64_t scale_k, auto tmp, auto acc) {
  const auto a1 = xa_be_x64_avx_emit_consts(
    al_nth(int64_t{2}, plan),
    int64_t{0},
    al_at_c<0>(pins),
    al_at_c<1>(pins),
    tmp,
    acc
  );
  const auto a2 = xa_be_x64_avx_emit_v256_masks(pins, a1);
  const auto a3 = xa_be_x64_avx_emit_deltas1(al_nth(int64_t{4}, plan), al_at_c<4>(pins), tmp, a2);
  const auto a4 = xa_be_x64_avx_pack_ivs(
    al_nth(int64_t{1}, plan),
    int64_t{0},
    al_at_c<5>(pins),
    al_at_c<6>(pins),
    al_at_c<4>(pins),
    nv,
    shift0_p,
    tmp,
    a3
  );
  const auto a5 = xa_be_x64_avx_scale_deltas(al_nth(int64_t{4}, plan), al_at_c<4>(pins), scale_k, a4);
  const auto a6 = xa_be_x64_avx_emit_acc_inits(al_nth(int64_t{3}, plan), int64_t{0}, al_at_c<7>(pins), a5);
  if (nv == int64_t{2}) {
    return xa_be_x64_avx_emit_acc_inits(al_nth(int64_t{3}, plan), int64_t{0}, al_at_c<8>(pins), a6);
  } else {
    return a6;
  }
}

/// Copy an `i64-vec` of length `n` into a fresh `i64-vec`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_copy_iv(auto src, auto i, auto n, auto dst) {
  if (i >= n) {
    return dst;
  } else {
    return xa_be_x64_avx_copy_iv(
      src,
      al_fx_add(i, int64_t{1}),
      n,
      al_vec_set(dst, i, al_vec_ref(src, i))
    );
  }
}

/// Decrement remaining use of `cid`: frees dead temp YMM, or advances IV via `vpaddq` on final consumer.
// local
[[nodiscard]] AlVal xa_be_x64_avx_v256_dec(auto cid, auto keep_y, auto tdag, auto iv_vecs, auto rem, auto iv_rem, auto loc, auto iv_ys, auto delta_m, auto free, auto acc) {
  const auto r1 = al_fx_sub(al_vec_ref(rem, cid), int64_t{1});
  const auto rem1 = al_vec_set(rem, cid, r1);
  const auto nd = al_vec_ref(tdag, cid);
  const auto tag = al_head(nd);
  if (al_eq(tag, al_sym("iv"))) {
    const auto idx = al_nth(int64_t{1}, nd);
    const auto ir1 = al_fx_sub(al_vec_ref(iv_rem, idx), int64_t{1});
    const auto ivr1 = al_vec_set(iv_rem, idx, ir1);
    if (ir1 == int64_t{0}) {
      const auto yiv = al_vec_ref(iv_ys, idx);
      const auto yd = al_get(delta_m, al_nth(int64_t{0}, al_nth(idx, iv_vecs)));
      return al_list(rem1, ivr1, free, al_cons(al_list(int64_t{172}, yiv, yiv, yd), acc));
    } else {
      return al_list(rem1, ivr1, free, acc);
    }
  } else if (al_eq(tag, al_sym("inv")) || al_eq(tag, al_sym("acc"))) {
    return al_list(rem1, iv_rem, free, acc);
  } else if ((r1 == int64_t{0}) && (!(al_vec_ref(loc, cid) == keep_y))) {
    return al_list(rem1, iv_rem, al_cons(al_vec_ref(loc, cid), free), acc);
  } else {
    return al_list(rem1, iv_rem, free, acc);
  }
}

/// True when DAG node `cid` is a non-pinned temp whose last remaining use is the current op (`rem[cid] == 1`).
// local
[[nodiscard]] AlVal xa_be_x64_avx_temp_dies_p(auto cid, auto tdag, auto rem) {
  const auto tag = al_head(al_vec_ref(tdag, cid));
  return ((!(al_eq(tag, al_sym("iv")))) &&
    (!(al_eq(tag, al_sym("inv")))) &&
    (!(al_eq(tag, al_sym("acc")))) &&
    (al_vec_ref(rem, cid) == int64_t{1}));
}

/// Emit first-class 256-bit AVX2 64-bit shift or rotate `(op ra k)` (4×64-bit lanes); returns `(list dst rem iv-rem free acc)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_avx_emit_v256_sh(auto op, auto a, auto k, auto tdag, auto iv_vecs, auto rem, auto iv_rem, auto loc, auto iv_ys, auto delta_m, auto free, auto acc) {
  const auto ra = al_vec_ref(loc, a);
  const auto reuse = xa_be_x64_avx_temp_dies_p(a, tdag, rem);
  if (al_eq(op, al_sym("ror")) && (!(k == int64_t{32}))) {
    if (al_is_null(free) || ((!al_truthy(reuse)) && al_is_null(al_tail(free)))) {
      return nullptr;
    } else {
      const auto t0 = al_if(al_truthy(reuse), [&]() { return ra; }, [&]() { return al_head(free); });
      const auto t1 = al_if(al_truthy(reuse), [&]() { return al_head(free); }, [&]() { return al_head(al_tail(free)); });
      const auto f1 = al_if(al_truthy(reuse), [&]() { return al_tail(free); }, [&]() { return al_tail(al_tail(free)); });
      const auto a1 = al_cons(al_list(int64_t{174}, t0, t0, t1), al_cons(al_list(int64_t{253}, t0, ra, k), al_cons(al_list(int64_t{254}, t1, ra, al_fx_sub(int64_t{64}, k)), acc)));
      return al_cons(t0, xa_be_x64_avx_v256_dec(
        a,
        t0,
        tdag,
        iv_vecs,
        rem,
        iv_rem,
        loc,
        iv_ys,
        delta_m,
        al_cons(t1, f1),
        a1
      ));
    }
  } else if ((!al_truthy(reuse)) && al_is_null(free)) {
    return nullptr;
  } else {
    const auto dst = al_if(al_truthy(reuse), [&]() { return ra; }, [&]() { return al_head(free); });
    const auto f1 = al_if(al_truthy(reuse), [&]() { return free; }, [&]() { return al_tail(free); });
    const auto ins = [&]() -> AlVal {
      if (al_eq(op, al_sym("shr"))) {
        return al_list(int64_t{253}, dst, ra, k);
      } else if (al_eq(op, al_sym("shl"))) {
        return al_list(int64_t{254}, dst, ra, k);
      } else {
        return al_list(int64_t{255}, dst, ra, int64_t{177});
      }
    }();
    return al_cons(dst, xa_be_x64_avx_v256_dec(
      a,
      dst,
      tdag,
      iv_vecs,
      rem,
      iv_rem,
      loc,
      iv_ys,
      delta_m,
      f1,
      al_cons(ins, acc)
    ));
  }
}

/// Emit first-class 256-bit AVX2 64-bit multiply `(a * b)` mod 2^64 (invariant or variable); returns `(list dst rem iv-rem free acc)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_avx_emit_v256_mul(auto a, auto b, auto tdag, auto iv_vecs, auto rem, auto iv_rem, auto loc, auto pins, auto iv_ys, auto delta_m, auto free, auto acc) {
  const auto na = al_vec_ref(tdag, a);
  const auto nb = al_vec_ref(tdag, b);
  const auto inv_b = al_eq(al_head(nb), al_sym("inv"));
  const auto inv_a = ((!al_truthy(inv_b)) && al_eq(al_head(na), al_sym("inv")));
  if (al_truthy(inv_b) || al_truthy(inv_a)) {
    const auto xid = al_if(al_truthy(inv_b), [&]() { return a; }, [&]() { return b; });
    const auto mid = al_if(al_truthy(inv_b), [&]() { return b; }, [&]() { return a; });
    const auto inv_idx = al_nth(int64_t{1}, al_if(al_truthy(inv_b), [&]() { return nb; }, [&]() { return na; }));
    const auto rx = al_vec_ref(loc, xid);
    const auto ym = al_vec_ref(al_at_c<0>(pins), inv_idx);
    const auto ymh = al_get(al_at_c<1>(pins), inv_idx);
    const auto reuse_x = xa_be_x64_avx_temp_dies_p(xid, tdag, rem);
    if (al_is_null(free) ||
      al_is_null(al_tail(free)) ||
      ((!al_truthy(reuse_x)) && al_is_null(al_tail(al_tail(free))))) {
      return nullptr;
    } else {
      const auto t0 = al_if(al_truthy(reuse_x), [&]() { return rx; }, [&]() { return al_head(free); });
      const auto t1 = al_if(al_truthy(reuse_x), [&]() { return al_head(free); }, [&]() { return al_head(al_tail(free)); });
      const auto t2 = al_if(al_truthy(reuse_x), [&]() { return al_head(al_tail(free)); }, [&]() { return al_nth(int64_t{2}, free); });
      const auto f1 = al_if(al_truthy(reuse_x), [&]() { return al_tail(al_tail(free)); }, [&]() { return al_tail(al_tail(al_tail(free))); });
      const auto a1 = al_cons(al_list(int64_t{172}, t0, t0, t1), al_cons(al_list(int64_t{254}, t1, t1, int64_t{32}), al_cons(al_list(int64_t{172}, t1, t1, t2), al_cons(al_list(int64_t{251}, t1, t1, ym), al_cons(al_list(int64_t{251}, t0, rx, ym), al_cons(al_list(int64_t{251}, t2, rx, ymh), al_cons(al_list(int64_t{255}, t1, rx, int64_t{177}), acc)))))));
      const auto d1 = xa_be_x64_avx_v256_dec(
        xid,
        t0,
        tdag,
        iv_vecs,
        rem,
        iv_rem,
        loc,
        iv_ys,
        delta_m,
        al_cons(t1, al_cons(t2, f1)),
        a1
      );
      const auto d2 = xa_be_x64_avx_v256_dec(
        mid,
        t0,
        tdag,
        iv_vecs,
        al_nth(int64_t{0}, d1),
        al_nth(int64_t{1}, d1),
        loc,
        iv_ys,
        delta_m,
        al_nth(int64_t{2}, d1),
        al_nth(int64_t{3}, d1)
      );
      return al_cons(t0, d2);
    }
  } else if (al_is_null(free) || al_is_null(al_tail(free)) || al_is_null(al_tail(al_tail(free)))) {
    return nullptr;
  } else {
    const auto ra = al_vec_ref(loc, a);
    const auto rb = al_vec_ref(loc, b);
    const auto t0 = al_head(free);
    const auto t1 = al_head(al_tail(free));
    const auto t2 = al_nth(int64_t{2}, free);
    const auto f1 = al_tail(al_tail(al_tail(free)));
    const auto a1 = al_cons(al_list(int64_t{172}, t0, t0, t1), al_cons(al_list(int64_t{254}, t1, t1, int64_t{32}), al_cons(al_list(int64_t{172}, t1, t1, t2), al_cons(al_list(int64_t{251}, t0, ra, rb), al_cons(al_list(int64_t{251}, t2, t2, ra), al_cons(al_list(int64_t{251}, t1, t1, rb), al_cons(al_list(int64_t{255}, t2, rb, int64_t{177}), al_cons(al_list(int64_t{255}, t1, ra, int64_t{177}), acc))))))));
    const auto d1 = xa_be_x64_avx_v256_dec(
      a,
      t0,
      tdag,
      iv_vecs,
      rem,
      iv_rem,
      loc,
      iv_ys,
      delta_m,
      al_cons(t1, al_cons(t2, f1)),
      a1
    );
    const auto d2 = xa_be_x64_avx_v256_dec(
      b,
      t0,
      tdag,
      iv_vecs,
      al_nth(int64_t{0}, d1),
      al_nth(int64_t{1}, d1),
      loc,
      iv_ys,
      delta_m,
      al_nth(int64_t{2}, d1),
      al_nth(int64_t{3}, d1)
    );
    return al_cons(t0, d2);
  }
}

/// Emit one 256-bit AVX2 template DAG node `i`, returning `(list loc rem iv-rem free acc)` or nil on YMM exhaustion.
// local
[[nodiscard]] AlVal xa_be_x64_avx_emit_v256_node(auto i, auto tdag, auto iv_vecs, auto rem, auto iv_rem, auto loc, auto pins, auto iv_ys, auto delta_m, auto free, auto acc) {
  const auto nd = al_vec_ref(tdag, i);
  const auto tag = al_head(nd);
  if (al_eq(tag, al_sym("iv"))) {
    return al_list(
      al_vec_set(loc, i, al_vec_ref(iv_ys, al_nth(int64_t{1}, nd))),
      rem,
      iv_rem,
      free,
      acc
    );
  } else if (al_eq(tag, al_sym("inv"))) {
    return al_list(
      al_vec_set(loc, i, al_vec_ref(al_at_c<0>(pins), al_nth(int64_t{1}, nd))),
      rem,
      iv_rem,
      free,
      acc
    );
  } else if (al_eq(tag, al_sym("un"))) {
    const auto op = al_nth(int64_t{1}, nd);
    const auto a = al_nth(int64_t{2}, nd);
    const auto ra = al_vec_ref(loc, a);
    const auto reuse = xa_be_x64_avx_temp_dies_p(a, tdag, rem);
    if ((!al_truthy(reuse)) && al_is_null(free)) {
      return nullptr;
    } else {
      const auto dst = al_if(al_truthy(reuse), [&]() { return ra; }, [&]() { return al_head(free); });
      const auto f1 = al_if(al_truthy(reuse), [&]() { return free; }, [&]() { return al_tail(free); });
      const auto ins = al_if(al_eq(op, al_sym("not")), [&]() { return al_list(int64_t{113}, dst, ra, al_at_c<2>(pins)); }, [&]() { return al_list(int64_t{249}, dst, al_at_c<3>(pins), ra); });
      return al_cons(al_vec_set(loc, i, dst), xa_be_x64_avx_v256_dec(
        a,
        dst,
        tdag,
        iv_vecs,
        rem,
        iv_rem,
        loc,
        iv_ys,
        delta_m,
        f1,
        al_cons(ins, acc)
      ));
    }
  } else if (al_eq(tag, al_sym("sh"))) {
    const auto sr = xa_be_x64_avx_emit_v256_sh(
      al_nth(int64_t{1}, nd),
      al_nth(int64_t{2}, nd),
      al_nth(int64_t{3}, nd),
      tdag,
      iv_vecs,
      rem,
      iv_rem,
      loc,
      iv_ys,
      delta_m,
      free,
      acc
    );
    if (al_is_null(sr)) {
      return nullptr;
    } else {
      return al_cons(al_vec_set(loc, i, al_head(sr)), al_tail(sr));
    }
  } else {
    const auto op = al_nth(int64_t{1}, nd);
    const auto a = al_nth(int64_t{2}, nd);
    const auto b = al_nth(int64_t{3}, nd);
    if (al_eq(op, al_sym("mul"))) {
      const auto mr = xa_be_x64_avx_emit_v256_mul(
        a,
        b,
        tdag,
        iv_vecs,
        rem,
        iv_rem,
        loc,
        pins,
        iv_ys,
        delta_m,
        free,
        acc
      );
      if (al_is_null(mr)) {
        return nullptr;
      } else {
        return al_cons(al_vec_set(loc, i, al_head(mr)), al_tail(mr));
      }
    } else {
      const auto ra = al_vec_ref(loc, a);
      const auto rb = al_vec_ref(loc, b);
      const auto ra_ok = xa_be_x64_avx_temp_dies_p(a, tdag, rem);
      const auto rb_ok = al_and(
        (!al_truthy(ra_ok)),
        [&]() -> AlVal {
          return xa_be_x64_avx_temp_dies_p(b, tdag, rem);
        }
      );
      const auto reuse = al_or(ra_ok, [&]() -> AlVal { return rb_ok; });
      if ((!al_truthy(reuse)) && al_is_null(free)) {
        return nullptr;
      } else {
        const auto dst = [&]() -> AlVal {
          if (al_truthy(ra_ok)) {
            return ra;
          } else if (al_truthy(rb_ok)) {
            return rb;
          } else {
            return al_head(free);
          }
        }();
        const auto f1 = al_if(al_truthy(reuse), [&]() { return free; }, [&]() { return al_tail(free); });
        const auto a1 = al_cons(xa_be_x64_avx_v256_bin(op, dst, ra, rb), acc);
        const auto d1 = xa_be_x64_avx_v256_dec(a, dst, tdag, iv_vecs, rem, iv_rem, loc, iv_ys, delta_m, f1, a1);
        const auto d2 = xa_be_x64_avx_v256_dec(
          b,
          dst,
          tdag,
          iv_vecs,
          al_nth(int64_t{0}, d1),
          al_nth(int64_t{1}, d1),
          loc,
          iv_ys,
          delta_m,
          al_nth(int64_t{2}, d1),
          al_nth(int64_t{3}, d1)
        );
        return al_cons(al_vec_set(loc, i, dst), d2);
      }
    }
  }
}

/// Emit all 256-bit AVX2 DAG nodes `0..n-1`, returning `(list loc rem iv-rem free acc)` or nil.
[[nodiscard]] AlVal xa_be_x64_avx_emit_v256_loop(auto i, auto n, auto tdag, auto iv_vecs, auto rem, auto iv_rem, auto loc, auto pins, auto iv_ys, auto delta_m, auto free, auto acc) {
  if (i >= n) {
    return al_list(loc, rem, iv_rem, free, acc);
  } else {
    const auto r = xa_be_x64_avx_emit_v256_node(
      i,
      tdag,
      iv_vecs,
      rem,
      iv_rem,
      loc,
      pins,
      iv_ys,
      delta_m,
      free,
      acc
    );
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xa_be_x64_avx_emit_v256_loop(
        al_fx_add(i, int64_t{1}),
        n,
        tdag,
        iv_vecs,
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{0}, r),
        pins,
        iv_ys,
        delta_m,
        al_nth(int64_t{3}, r),
        al_nth(int64_t{4}, r)
      );
    }
  }
}

/// Fold each DAG accumulator root into its 256-bit AVX2 accumulator `acc-ys[j]`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_emit_v256_accs(auto roots, auto j, auto tdag, auto iv_vecs, auto rem, auto iv_rem, auto loc, auto iv_ys, auto delta_m, auto acc_ys, auto free, auto acc) {
  if (al_is_null(roots)) {
    return acc;
  } else {
    const auto rt = al_head(roots);
    const auto rop = al_nth(int64_t{1}, rt);
    const auto tid = al_nth(int64_t{2}, rt);
    const auto ya = al_vec_ref(acc_ys, j);
    const auto ins = xa_be_x64_avx_v256_bin(rop, ya, ya, al_vec_ref(loc, tid));
    const auto d1 = xa_be_x64_avx_v256_dec(
      tid,
      int64_t{-1},
      tdag,
      iv_vecs,
      rem,
      iv_rem,
      loc,
      iv_ys,
      delta_m,
      free,
      al_cons(ins, acc)
    );
    return xa_be_x64_avx_emit_v256_accs(
      al_tail(roots),
      al_fx_add(j, int64_t{1}),
      tdag,
      iv_vecs,
      al_nth(int64_t{0}, d1),
      al_nth(int64_t{1}, d1),
      loc,
      iv_ys,
      delta_m,
      acc_ys,
      al_nth(int64_t{2}, d1),
      al_nth(int64_t{3}, d1)
    );
  }
}

/// Emit one complete 4-lane 256-bit AVX2 DAG body + accumulator updates; returns reversed IR or nil.
// local
[[nodiscard]] AlVal xa_be_x64_avx_emit_v256_dag(auto plan, auto info, auto pins, auto iv_ys, auto delta_m, auto acc_ys, auto free, auto acc) {
  const auto tdag = al_nth(int64_t{0}, plan);
  const auto nt = al_len(tdag);
  const auto iv_vecs = al_nth(int64_t{1}, plan);
  const auto ni = xa_list_len(iv_vecs);
  const auto rem = xa_be_x64_avx_copy_iv(
    al_nth(int64_t{0}, info),
    int64_t{0},
    nt,
    al_i64_vec_make(nt, int64_t{0})
  );
  const auto iv_rem = xa_be_x64_avx_copy_iv(
    al_nth(int64_t{1}, info),
    int64_t{0},
    ni,
    al_i64_vec_make(ni, int64_t{0})
  );
  const auto r = xa_be_x64_avx_emit_v256_loop(
    int64_t{0},
    nt,
    tdag,
    iv_vecs,
    rem,
    iv_rem,
    al_i64_vec_make(nt, int64_t{-1}),
    pins,
    iv_ys,
    delta_m,
    free,
    acc
  );
  if (al_is_null(r)) {
    return nullptr;
  } else {
    return xa_be_x64_avx_emit_v256_accs(
      al_nth(int64_t{3}, plan),
      int64_t{0},
      tdag,
      iv_vecs,
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{0}, r),
      iv_ys,
      delta_m,
      acc_ys,
      al_nth(int64_t{3}, r),
      al_nth(int64_t{4}, r)
    );
  }
}

/// Decrement scalar DAG node use in hybrid emitter; advances scalar IV on final use unless ping-pong already stepped it.
// local
[[nodiscard]] AlVal xa_be_x64_avx_sc_dec(auto cid, auto keep_r, auto tdag, auto inv_consts, auto rem, auto loc, auto pp_p, auto iv_step, auto free, auto acc) {
  const auto r1 = al_fx_sub(al_vec_ref(rem, cid), int64_t{1});
  const auto rem1 = al_vec_set(rem, cid, r1);
  const auto tag = al_head(al_vec_ref(tdag, cid));
  const auto pin_p = ((al_eq(tag, al_sym("iv")) && (!al_truthy(pp_p))) ||
    (al_eq(tag, al_sym("inv")) &&
      al_eq(al_head(al_nth(al_nth(int64_t{1}, al_vec_ref(tdag, cid)), inv_consts)), al_sym("reg"))));
  if (al_eq(tag, al_sym("iv")) && (!al_truthy(pp_p)) && (r1 == int64_t{0})) {
    return al_list(rem1, free, al_cons(iv_step, acc));
  } else if (al_truthy(pin_p) || (!(r1 == int64_t{0})) || (al_vec_ref(loc, cid) == keep_r)) {
    return al_list(rem1, free, acc);
  } else {
    return al_list(rem1, al_cons(al_vec_ref(loc, cid), free), acc);
  }
}

/// True when scalar DAG node `cid` is a modifiable temp dying at this use (`rem[cid] == 1`).
// local
[[nodiscard]] AlVal xa_be_x64_avx_sc_dies_p(auto cid, auto tdag, auto inv_consts, auto rem, auto pp_p) {
  const auto nd = al_vec_ref(tdag, cid);
  return al_and(
    (al_vec_ref(rem, cid) == int64_t{1}),
    [&]() -> AlVal {
      return al_or(
        al_and(al_eq(al_head(nd), al_sym("iv")), [&]() -> AlVal { return pp_p; }),
        [&]() -> AlVal {
          return ((!(al_eq(al_head(nd), al_sym("iv")))) &&
            (!(al_eq(al_head(nd), al_sym("inv")) &&
              al_eq(al_head(al_nth(al_nth(int64_t{1}, nd), inv_consts)), al_sym("reg")))));
        }
      );
    }
  );
}

/// Emit one scalar GPR DAG node `i` for a hybrid scalar lane; returns `(list loc rem free acc)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_avx_emit_sc_node(auto i, auto tdag, auto inv_consts, auto rem, auto loc, auto r_iv, auto pp_p, auto iv_step, auto free, auto acc) {
  const auto nd = al_vec_ref(tdag, i);
  const auto tag = al_head(nd);
  if (al_eq(tag, al_sym("iv"))) {
    return al_list(al_vec_set(loc, i, r_iv), rem, free, acc);
  } else if (al_eq(tag, al_sym("inv"))) {
    const auto ck = al_nth(al_nth(int64_t{1}, nd), inv_consts);
    if (al_eq(al_head(ck), al_sym("reg"))) {
      return al_list(al_vec_set(loc, i, al_tail(ck)), rem, free, acc);
    } else if (al_is_null(free)) {
      return nullptr;
    } else {
      const auto dst = al_head(free);
      return al_list(
        al_vec_set(loc, i, dst),
        rem,
        al_tail(free),
        al_cons(al_list(int64_t{4}, dst, al_tail(ck)), acc)
      );
    }
  } else if (al_eq(tag, al_sym("un")) || al_eq(tag, al_sym("sh"))) {
    const auto op = al_nth(int64_t{1}, nd);
    const auto a = al_nth(int64_t{2}, nd);
    const auto ra = al_vec_ref(loc, a);
    const auto reuse = xa_be_x64_avx_sc_dies_p(a, tdag, inv_consts, rem, pp_p);
    if ((!al_truthy(reuse)) && al_is_null(free)) {
      return nullptr;
    } else {
      const auto dst = al_if(al_truthy(reuse), [&]() { return ra; }, [&]() { return al_head(free); });
      const auto f1 = al_if(al_truthy(reuse), [&]() { return free; }, [&]() { return al_tail(free); });
      const auto a0 = al_if(al_truthy(reuse), [&]() { return acc; }, [&]() { return al_cons(al_list(int64_t{1}, dst, ra), acc); });
      const auto ins = [&]() -> AlVal {
        if (al_eq(op, al_sym("not"))) {
          return al_list(int64_t{62}, dst);
        } else if (al_eq(op, al_sym("neg"))) {
          return al_list(int64_t{61}, dst);
        } else if (al_eq(op, al_sym("shl"))) {
          return al_list(int64_t{34}, dst, al_nth(int64_t{3}, nd));
        } else if (al_eq(op, al_sym("shr"))) {
          return al_list(int64_t{35}, dst, al_nth(int64_t{3}, nd));
        } else {
          return al_list(int64_t{183}, dst, al_nth(int64_t{3}, nd));
        }
      }();
      const auto d1 = xa_be_x64_avx_sc_dec(
        a,
        dst,
        tdag,
        inv_consts,
        rem,
        loc,
        pp_p,
        iv_step,
        f1,
        al_cons(ins, a0)
      );
      return al_cons(al_vec_set(loc, i, dst), d1);
    }
  } else {
    const auto op = al_nth(int64_t{1}, nd);
    const auto a = al_nth(int64_t{2}, nd);
    const auto b = al_nth(int64_t{3}, nd);
    const auto ra = al_vec_ref(loc, a);
    const auto rb = al_vec_ref(loc, b);
    const auto ra_ok = xa_be_x64_avx_sc_dies_p(a, tdag, inv_consts, rem, pp_p);
    const auto rb_ok = al_and(
      (!al_truthy(ra_ok)),
      [&]() -> AlVal {
        return al_and(
          (!(al_eq(op, al_sym("sub")))),
          [&]() -> AlVal {
            return xa_be_x64_avx_sc_dies_p(b, tdag, inv_consts, rem, pp_p);
          }
        );
      }
    );
    const auto reuse = al_or(ra_ok, [&]() -> AlVal { return rb_ok; });
    if ((!al_truthy(reuse)) && al_is_null(free)) {
      return nullptr;
    } else {
      const auto dst = [&]() -> AlVal {
        if (al_truthy(ra_ok)) {
          return ra;
        } else if (al_truthy(rb_ok)) {
          return rb;
        } else {
          return al_head(free);
        }
      }();
      const auto f1 = al_if(al_truthy(reuse), [&]() { return free; }, [&]() { return al_tail(free); });
      const auto a1 = [&]() -> AlVal {
        if (al_truthy(ra_ok)) {
          return al_cons(xa_be_x64_avx_sc_bin(op, ra, rb), acc);
        } else if (al_truthy(rb_ok)) {
          return al_cons(xa_be_x64_avx_sc_bin(op, rb, ra), acc);
        } else {
          return al_cons(xa_be_x64_avx_sc_bin(op, dst, rb), al_cons(al_list(int64_t{1}, dst, ra), acc));
        }
      }();
      const auto d1 = xa_be_x64_avx_sc_dec(a, dst, tdag, inv_consts, rem, loc, pp_p, iv_step, f1, a1);
      const auto d2 = xa_be_x64_avx_sc_dec(
        b,
        dst,
        tdag,
        inv_consts,
        al_nth(int64_t{0}, d1),
        loc,
        pp_p,
        iv_step,
        al_nth(int64_t{1}, d1),
        al_nth(int64_t{2}, d1)
      );
      return al_cons(al_vec_set(loc, i, dst), d2);
    }
  }
}

/// Loop emitting all scalar DAG nodes `0..n-1` for one hybrid scalar lane.
// local
[[nodiscard]] AlVal xa_be_x64_avx_emit_sc_loop(auto i, auto n, auto tdag, auto inv_consts, auto rem, auto loc, auto r_iv, auto pp_p, auto iv_step, auto free, auto acc) {
  if (i >= n) {
    return al_list(loc, rem, free, acc);
  } else {
    const auto r = xa_be_x64_avx_emit_sc_node(
      i,
      tdag,
      inv_consts,
      rem,
      loc,
      r_iv,
      pp_p,
      iv_step,
      free,
      acc
    );
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xa_be_x64_avx_emit_sc_loop(
        al_fx_add(i, int64_t{1}),
        n,
        tdag,
        inv_consts,
        al_nth(int64_t{1}, r),
        al_nth(int64_t{0}, r),
        r_iv,
        pp_p,
        iv_step,
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r)
      );
    }
  }
}

/// Emit one complete scalar lane for single-IV/single-acc hybrid loop, returning forward IR list or nil.
// local
[[nodiscard]] AlVal xa_be_x64_avx_emit_sc_lane(auto plan, auto info, auto r_iv, auto pp_p, auto iv_step, auto r_acc, auto free) {
  const auto tdag = al_nth(int64_t{0}, plan);
  const auto nt = al_len(tdag);
  const auto inv_consts = al_nth(int64_t{2}, plan);
  const auto rt = al_head(al_nth(int64_t{3}, plan));
  const auto rop = al_nth(int64_t{1}, rt);
  const auto tid = al_nth(int64_t{2}, rt);
  const auto rem = xa_be_x64_avx_copy_iv(
    al_nth(int64_t{0}, info),
    int64_t{0},
    nt,
    al_i64_vec_make(nt, int64_t{0})
  );
  const auto a0 = al_if(al_truthy(pp_p), [&]() { return al_list(iv_step); }, [&]() { return nullptr; });
  const auto r = xa_be_x64_avx_emit_sc_loop(
    int64_t{0},
    nt,
    tdag,
    inv_consts,
    rem,
    al_i64_vec_make(nt, int64_t{-1}),
    r_iv,
    pp_p,
    iv_step,
    free,
    a0
  );
  if (al_is_null(r)) {
    return nullptr;
  } else {
    const auto loc = al_nth(int64_t{0}, r);
    const auto a1 = al_cons(xa_be_x64_avx_sc_bin(rop, r_acc, al_vec_ref(loc, tid)), al_nth(int64_t{3}, r));
    const auto d1 = xa_be_x64_avx_sc_dec(
      tid,
      int64_t{-1},
      tdag,
      inv_consts,
      al_nth(int64_t{1}, r),
      loc,
      pp_p,
      iv_step,
      al_nth(int64_t{2}, r),
      a1
    );
    return al_reverse(al_nth(int64_t{2}, d1));
  }
}

/// Split forward instruction list `xs` by taking up to `k` elements onto reversed `acc`; returns `(cons new-acc rest)`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_take_rev(auto xs, int64_t k, auto acc) {
  if (al_is_null(xs) || (k <= int64_t{0})) {
    return al_cons(acc, xs);
  } else {
    return xa_be_x64_avx_take_rev(al_tail(xs), al_fx_sub(k, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Interleave forward AVX2 instruction list `vxs` evenly across a list of forward scalar lane lists `slanes` onto reversed `acc`.
[[nodiscard]] AlVal xa_be_x64_avx_interleave(auto slanes, auto vxs, int64_t n_rem, auto acc) {
  if (al_is_null(slanes)) {
    return xa_rev_prepend(vxs, acc);
  } else {
    const auto a1 = xa_rev_prepend(al_head(slanes), acc);
    const auto vlen = xa_list_len(vxs);
    const auto q = al_if((n_rem <= int64_t{1}), [&]() { return vlen; }, [&]() { return al_div(al_fx_add(vlen, al_fx_sub(n_rem, int64_t{1})), n_rem); });
    const auto tk = xa_be_x64_avx_take_rev(vxs, q, a1);
    return xa_be_x64_avx_interleave(
      al_tail(slanes),
      al_tail(tk),
      al_fx_sub(n_rem, int64_t{1}),
      al_head(tk)
    );
  }
}

/// Collect bitmask of GPRs referenced as `(reg . r)` inside `inv-consts`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_inv_reg_mask(auto ics, auto m) {
  if (al_is_null(ics)) {
    return m;
  } else {
    const auto ck = al_head(ics);
    return xa_be_x64_avx_inv_reg_mask(
      al_tail(ics),
      al_if(al_eq(al_head(ck), al_sym("reg")), [&]() { return (m | al_shl(int64_t{1}, al_tail(ck))); }, [&]() { return m; })
    );
  }
}

/// Collect all caller-saved GPRs in `cands` whose bit is 0 in `mask`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_free_gprs(auto mask, auto cands, auto acc) {
  if (al_is_null(cands)) {
    return al_reverse(acc);
  } else {
    return xa_be_x64_avx_free_gprs(
      mask,
      al_tail(cands),
      al_if(((mask & al_shl(int64_t{1}, al_head(cands))) == int64_t{0}), [&]() { return al_cons(al_head(cands), acc); }, [&]() { return acc; })
    );
  }
}

/// Pair up to `need` stashable GPRs from `cands` (absent from `forbid`) with spare XMMs (keeping `>= 3` XMMs free).
// local
[[nodiscard]] AlVal xa_be_x64_avx_stash_gprs(auto cands, auto forbid, auto free_xs, int64_t need, auto acc) {
  if (al_is_null(cands) || (need <= int64_t{0}) || (xa_list_len(free_xs) <= int64_t{3})) {
    return al_list(al_reverse(acc), free_xs);
  } else {
    const auto r = al_head(cands);
    if (!((forbid & al_shl(int64_t{1}, r)) == int64_t{0})) {
      return xa_be_x64_avx_stash_gprs(al_tail(cands), forbid, free_xs, need, acc);
    } else {
      const auto rx = al_reverse(free_xs);
      const auto xs = al_head(rx);
      const auto f1 = al_reverse(al_tail(rx));
      return xa_be_x64_avx_stash_gprs(
        al_tail(cands),
        (forbid | al_shl(int64_t{1}, r)),
        f1,
        al_fx_sub(need, int64_t{1}),
        al_cons(al_cons(r, xs), acc)
      );
    }
  }
}

/// Emit `(259 x r)` (`vmovq xmm, r`) saves for stashed `(r . x)` pairs, prepended onto reversed `acc`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_emit_stashes(auto stashes, auto acc) {
  if (al_is_null(stashes)) {
    return acc;
  } else {
    return xa_be_x64_avx_emit_stashes(
      al_tail(stashes),
      al_cons(al_list(int64_t{259}, al_tail(al_head(stashes)), al_head(al_head(stashes))), acc)
    );
  }
}

/// Emit `(260 r x)` (`vmovq r, xmm`) restores for stashed `(r . x)` pairs, prepended onto reversed `acc`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_emit_restores(auto stashes, auto acc) {
  if (al_is_null(stashes)) {
    return acc;
  } else {
    return xa_be_x64_avx_emit_restores(
      al_tail(stashes),
      al_cons(al_list(int64_t{260}, al_head(al_head(stashes)), al_tail(al_head(stashes))), acc)
    );
  }
}

/// Emit scalar accumulator identity init (`xor r, r` for xor/add/or, `mov r, -1` for and) onto reversed `acc`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_init_sc_acc(auto r, auto rop, auto acc) {
  return al_cons(al_if(al_eq(rop, al_sym("and")), [&]() { return al_list(int64_t{4}, r, int64_t{-1}); }, [&]() { return al_list(int64_t{163}, r, r); }), acc);
}

/// Merge 2nd-group 256-bit AVX2 accumulators `acc1-ys` into `acc0-ys`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_merge_accs(auto roots, auto j, auto acc0_ys, auto acc1_ys, auto acc) {
  if (al_is_null(roots)) {
    return acc;
  } else {
    const auto rop = al_nth(int64_t{1}, al_head(roots));
    const auto y0 = al_vec_ref(acc0_ys, j);
    const auto y1 = al_vec_ref(acc1_ys, j);
    return xa_be_x64_avx_merge_accs(
      al_tail(roots),
      al_fx_add(j, int64_t{1}),
      acc0_ys,
      acc1_ys,
      al_cons(xa_be_x64_avx_v256_bin(rop, y0, y0, y1), acc)
    );
  }
}

/// Horizontally reduce each 4-lane 256-bit AVX2 accumulator `acc0-ys[j]` into its scalar GPR `r` via scratch `ymm0`/`tmp`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_hreduce_accs(auto roots, auto j, auto acc0_ys, auto tmp, auto acc) {
  if (al_is_null(roots)) {
    return acc;
  } else {
    const auto rt = al_head(roots);
    const auto r = al_nth(int64_t{0}, rt);
    const auto rop = al_nth(int64_t{1}, rt);
    const auto y0 = al_vec_ref(acc0_ys, j);
    const auto a1 = al_cons(xa_be_x64_avx_sc_bin(rop, r, tmp), al_cons(al_list(int64_t{260}, tmp, y0), al_cons(xa_be_x64_avx_v256_bin(rop, y0, y0, int64_t{0}), al_cons(al_list(int64_t{255}, int64_t{0}, y0, int64_t{238}), al_cons(xa_be_x64_avx_v256_bin(rop, y0, y0, int64_t{0}), al_cons(al_list(int64_t{258}, int64_t{0}, y0, int64_t{1}), acc))))));
    return xa_be_x64_avx_hreduce_accs(al_tail(roots), al_fx_add(j, int64_t{1}), acc0_ys, tmp, a1);
  }
}

/// Locate the first `iv-vec` entry whose base GPR is `r`, returning `(cons index lane0-offset)`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_find_iv_vec(auto r, auto iv_vecs, auto i) {
  if (al_nth(int64_t{0}, al_head(iv_vecs)) == r) {
    return al_cons(i, al_nth(int64_t{1}, al_head(iv_vecs)));
  } else {
    return xa_be_x64_avx_find_iv_vec(r, al_tail(iv_vecs), al_fx_add(i, int64_t{1}));
  }
}

/// Recover final scalar value for each IV `r` as `lane0(ymmIV0) - off_0` (exact mod 2^64).
// local
[[nodiscard]] AlVal xa_be_x64_avx_recover_ivs(auto ivs, auto iv_vecs, auto iv0_ys, auto tmp, auto acc) {
  if (al_is_null(ivs)) {
    return acc;
  } else {
    const auto r = al_head(al_head(ivs));
    const auto iv_info = xa_be_x64_avx_find_iv_vec(r, iv_vecs, int64_t{0});
    const auto o0 = al_tail(iv_info);
    const auto a1 = al_cons(al_list(int64_t{260}, r, al_vec_ref(iv0_ys, al_head(iv_info))), acc);
    const auto a2 = [&]() -> AlVal {
      if (al_is_pair(al_nth(int64_t{1}, o0)) ||
        al_is_pair(al_nth(int64_t{2}, o0)) ||
        (!(al_nth(int64_t{3}, o0) == int64_t{0}))) {
        return al_cons(al_list(int64_t{24}, r, tmp), xa_be_x64_avx_emit_aff(
          tmp,
          nullptr,
          al_nth(int64_t{1}, o0),
          al_nth(int64_t{2}, o0),
          al_nth(int64_t{3}, o0),
          a1
        ));
      } else {
        return a1;
      }
    }();
    return xa_be_x64_avx_recover_ivs(al_tail(ivs), iv_vecs, iv0_ys, tmp, a2);
  }
}

/// Recover scalar IV `r` directly from live scalar `r = s_final + o0` as `r - o0` via `tmp`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_recover_sc_iv(auto r, auto o0, auto tmp, auto acc) {
  if (al_is_pair(al_nth(int64_t{1}, o0)) ||
    al_is_pair(al_nth(int64_t{2}, o0)) ||
    (!(al_nth(int64_t{3}, o0) == int64_t{0}))) {
    return al_cons(al_list(int64_t{24}, r, tmp), xa_be_x64_avx_emit_aff(
      tmp,
      nullptr,
      al_nth(int64_t{1}, o0),
      al_nth(int64_t{2}, o0),
      al_nth(int64_t{3}, o0),
      acc
    ));
  } else {
    return acc;
  }
}

/// Emit trip-count guard jumping to `skip-lbl` unless strictly more than `4 * vstep` counter units remain.
// local
[[nodiscard]] AlVal xa_be_x64_avx_emit_guard(auto kind, auto cnt, auto vstep0, auto lim, auto tmp, auto skip_lbl, auto acc) {
  return xa_be_x64_avx_emit_guard_k(
    kind,
    cnt,
    [&]() -> AlVal {
      if (al_eq(kind, al_sym("jl-i")) &&
        (!(al_truthy(xa_be_x64_i32_fits((lim - (int64_t{4} * vstep0))))))) {
        return vstep0;
      } else {
        return al_fx_mul(int64_t{4}, vstep0);
      }
    }(),
    lim,
    tmp,
    skip_lbl,
    acc
  );
}

/// Emit the guard of `xa-be-x64-avx-emit-guard` for minimum remaining counter units `vstep`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_emit_guard_k(auto kind, auto cnt, auto vstep, auto lim, auto tmp, auto skip_lbl, auto acc) {
  const auto xar_case_k = kind;
  if (al_equal(xar_case_k, al_sym("js"))) {
    return al_cons(al_list(int64_t{5}, "ge", skip_lbl), al_cons(al_list(int64_t{10}, cnt, al_fx_sub(int64_t{0}, vstep)), acc));
  } else if (al_equal(xar_case_k, al_sym("jl-i"))) {
    return al_cons(al_list(int64_t{5}, "ge", skip_lbl), al_cons(al_list(int64_t{10}, cnt, al_fx_sub(lim, vstep)), acc));
  } else if (al_equal(xar_case_k, al_sym("jl-r"))) {
    return al_cons(al_list(int64_t{5}, "le", skip_lbl), al_cons(al_list(int64_t{10}, tmp, vstep), al_cons(al_list(int64_t{5}, "o", skip_lbl), al_cons(al_list(int64_t{24}, tmp, cnt), al_cons(al_list(int64_t{1}, tmp, lim), acc)))));
  } else if (al_equal(xar_case_k, al_sym("jl-m"))) {
    return al_cons(al_list(int64_t{5}, "le", skip_lbl), al_cons(al_list(int64_t{10}, tmp, vstep), al_cons(al_list(int64_t{5}, "o", skip_lbl), al_cons(al_list(int64_t{24}, tmp, cnt), al_cons(al_list(int64_t{2}, tmp, int64_t{5}, al_head(lim)), acc)))));
  } else {
    return al_cons(al_list(int64_t{5}, "le", skip_lbl), al_cons(al_list(int64_t{10}, cnt, vstep), acc));
  }
}

/// Emit counter bias (`js`/`jg`/`jne1`) or `tmp = lim - vstep` (`jl-r`/`jl-m`) right before entering a stepped loop.
// local
[[nodiscard]] AlVal xa_be_x64_avx_emit_bias(auto kind, auto cnt, auto vstep, auto lim, auto tmp, auto acc) {
  const auto xar_case_k = kind;
  if (al_equal(xar_case_k, al_sym("js"))) {
    return al_cons(al_list(int64_t{11}, cnt, vstep), acc);
  } else if (al_equal(xar_case_k, al_sym("jl-r"))) {
    return al_cons(al_list(int64_t{12}, tmp, vstep), al_cons(al_list(int64_t{1}, tmp, lim), acc));
  } else if (al_equal(xar_case_k, al_sym("jl-m"))) {
    return al_cons(al_list(int64_t{12}, tmp, vstep), al_cons(al_list(int64_t{2}, tmp, int64_t{5}, al_head(lim)), acc));
  } else if (al_equal(xar_case_k, al_sym("jg")) || al_equal(xar_case_k, al_sym("jne1"))) {
    return al_cons(al_list(int64_t{12}, cnt, vstep), acc);
  } else {
    return acc;
  }
}

/// Emit counter unbias after exiting a biased loop.
// local
[[nodiscard]] AlVal xa_be_x64_avx_emit_unbias(auto kind, auto cnt, auto vstep, auto acc) {
  const auto xar_case_k = kind;
  if (al_equal(xar_case_k, al_sym("js"))) {
    return al_cons(al_list(int64_t{12}, cnt, vstep), acc);
  } else if (al_equal(xar_case_k, al_sym("jg")) || al_equal(xar_case_k, al_sym("jne1"))) {
    return al_cons(al_list(int64_t{11}, cnt, vstep), acc);
  } else {
    return acc;
  }
}

/// Emit backedge latch for a biased stepped loop.
// local
[[nodiscard]] AlVal xa_be_x64_avx_emit_latch(auto kind, auto cnt, auto vstep, auto lim, auto tmp, auto lbl, auto acc) {
  const auto xar_case_k = kind;
  if (al_equal(xar_case_k, al_sym("js"))) {
    return al_cons(al_list(int64_t{5}, "s", lbl), al_cons(al_list(int64_t{11}, cnt, vstep), acc));
  } else if (al_equal(xar_case_k, al_sym("jl-i"))) {
    return al_cons(al_list(int64_t{5}, "l", lbl), al_cons(al_list(int64_t{10}, cnt, al_fx_sub(lim, vstep)), al_cons(al_list(int64_t{11}, cnt, vstep), acc)));
  } else if (al_equal(xar_case_k, al_sym("jl-r")) || al_equal(xar_case_k, al_sym("jl-m"))) {
    return al_cons(al_list(int64_t{5}, "l", lbl), al_cons(al_list(int64_t{22}, cnt, tmp), al_cons(al_list(int64_t{11}, cnt, vstep), acc)));
  } else {
    return al_cons(al_list(int64_t{5}, "g", lbl), al_cons(al_list(int64_t{12}, cnt, vstep), acc));
  }
}

/// Rewrite `orig-loop` (instructions between `L_hdr` and its backedge) with its backedge targeting `l-sc`.
[[nodiscard]] AlVal xa_be_x64_avx_retarget_sc(auto orig_rev, auto l_sc) {
  const auto jcc = al_head(orig_rev);
  return al_reverse(al_cons(al_list(al_head(jcc), al_nth(int64_t{1}, jcc), l_sc), al_tail(orig_rev)));
}

/// Allocate `k` module-unique numeric local labels from `cmod`, returning `(cons lbls new-cmod)`.
[[nodiscard]] AlVal xa_be_x64_avx_alloc_lbls(int64_t k, auto cmod, auto acc) {
  if (k <= int64_t{0}) {
    return al_cons(al_reverse(acc), cmod);
  } else {
    const auto lp = xa_cmod_label(".Lavx_", cmod);
    return xa_be_x64_avx_alloc_lbls(
      al_fx_sub(k, int64_t{1}),
      al_tail(lp),
      al_cons(al_head(lp), acc)
    );
  }
}

/// Count `(iv ...)` nodes in `tdag`; hybrid scalar modes require exactly one `(iv 0)` node (at index 0).
// local
[[nodiscard]] AlVal xa_be_x64_avx_count_iv_nodes(auto tdag, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_be_x64_avx_count_iv_nodes(
      tdag,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_eq(al_head(al_vec_ref(tdag, i)), al_sym("iv")), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Compute bitmask of all GPRs in list `rs`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_reg_list_mask(auto rs, auto m) {
  if (al_is_null(rs)) {
    return m;
  } else {
    return xa_be_x64_avx_reg_list_mask(al_tail(rs), (m | al_shl(int64_t{1}, al_head(rs))));
  }
}

/// Emit a pair of zero-mov Mode-1 scalar lanes `(r0, stp0)` and `(r1, stp1)`; when `a1 < 0` and both results land in
/// `r0`/`r1`, tree-fold `(r1 rop r0)` then `(a0 rop r1)` to halve the `a0` dependency chain with zero extra GPRs/insns.
// local
[[nodiscard]] AlVal xa_be_x64_avx_emit_pp_pair(auto plan, auto info, auto r0, auto stp0, auto r1, auto stp1, auto a0, auto a1) {
  const auto tdag = al_nth(int64_t{0}, plan);
  const auto nt = al_len(tdag);
  const auto ics = al_nth(int64_t{2}, plan);
  const auto rt = al_head(al_nth(int64_t{3}, plan));
  const auto rop = al_nth(int64_t{1}, rt);
  const auto tid = al_nth(int64_t{2}, rt);
  const auto rem0 = xa_be_x64_avx_copy_iv(
    al_nth(int64_t{0}, info),
    int64_t{0},
    nt,
    al_i64_vec_make(nt, int64_t{0})
  );
  const auto rem1 = xa_be_x64_avx_copy_iv(
    al_nth(int64_t{0}, info),
    int64_t{0},
    nt,
    al_i64_vec_make(nt, int64_t{0})
  );
  const auto c0 = xa_be_x64_avx_emit_sc_loop(
    int64_t{0},
    nt,
    tdag,
    ics,
    rem0,
    al_i64_vec_make(nt, int64_t{-1}),
    r0,
    true,
    stp0,
    nullptr,
    al_list(stp0)
  );
  const auto c1 = [&]() -> AlVal {
    if (al_is_null(c0)) {
      return nullptr;
    } else {
      return xa_be_x64_avx_emit_sc_loop(
        int64_t{0},
        nt,
        tdag,
        ics,
        rem1,
        al_i64_vec_make(nt, int64_t{-1}),
        r1,
        true,
        stp1,
        nullptr,
        al_list(stp1)
      );
    }
  }();
  if (al_is_null(c1)) {
    return nullptr;
  } else {
    const auto k0 = al_vec_ref(al_nth(int64_t{0}, c0), tid);
    const auto k1 = al_vec_ref(al_nth(int64_t{0}, c1), tid);
    if ((a1 < int64_t{0}) && (k0 == r0) && (k1 == r1) && (!(r0 == r1))) {
      return al_list(
        al_reverse(al_nth(int64_t{3}, c0)),
        al_reverse(al_cons(xa_be_x64_avx_sc_bin(rop, a0, r1), al_cons(xa_be_x64_avx_sc_bin(rop, r1, r0), al_nth(int64_t{3}, c1))))
      );
    } else {
      return al_list(
        al_reverse(al_cons(xa_be_x64_avx_sc_bin(rop, a0, k0), al_nth(int64_t{3}, c0))),
        al_reverse(al_cons(xa_be_x64_avx_sc_bin(
          rop,
          al_if((a1 >= int64_t{0}), [&]() { return a1; }, [&]() { return a0; }),
          k1
        ), al_nth(int64_t{3}, c1)))
      );
    }
  }
}

/// Build Hybrid Mode 1 (`8s + 16v` zero-mov 2-round ping-pong = 24 lanes/iter, `vstep = 6 * step`), or nil.
// local
[[nodiscard]] AlVal xa_be_x64_avx_try_hyb_pp(auto l_hdr, auto latch, auto plan, auto info, auto orig_rev, auto free_gs, auto forbid_st, auto tmp, auto cmod) {
  const auto kind = al_nth(int64_t{0}, latch);
  const auto cnt = al_nth(int64_t{1}, latch);
  const auto step = al_nth(int64_t{2}, latch);
  const auto lim = al_nth(int64_t{3}, latch);
  const auto tdag = al_nth(int64_t{0}, plan);
  const auto iv_vecs = al_nth(int64_t{1}, plan);
  const auto acc_roots = al_nth(int64_t{3}, plan);
  const auto ivs = al_nth(int64_t{4}, plan);
  const auto u = al_nth(int64_t{5}, plan);
  const auto s6 = al_fx_mul(int64_t{6}, step);
  const auto ok = al_and(
    (u == int64_t{4}),
    [&]() -> AlVal {
      return al_and(
        (xa_list_len(ivs) == int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            (xa_list_len(iv_vecs) == int64_t{1}),
            [&]() -> AlVal {
              return al_and(
                (xa_list_len(acc_roots) == int64_t{1}),
                [&]() -> AlVal {
                  return al_and(
                    (xa_be_x64_avx_count_iv_nodes(tdag, int64_t{0}, al_len(tdag), int64_t{0}) == int64_t{1}),
                    [&]() -> AlVal {
                      return al_and(
                        al_eq(al_head(al_at_c<0>(tdag)), al_sym("iv")),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_truthy(al_nth(int64_t{4}, info)))),
                            [&]() -> AlVal {
                              return al_and(
                                (al_len(tdag) <= int64_t{6}),
                                [&]() -> AlVal {
                                  return al_and(
                                    (al_at_c<0>(al_nth(int64_t{0}, info)) == int64_t{1}),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (xa_list_len(free_gs) >= int64_t{4}),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xa_be_x64_i32_fits((int64_t{6} * step)),
                                            [&]() -> AlVal {
                                              return al_or(
                                                (!(al_eq(kind, al_sym("jl-i")))),
                                                [&]() -> AlVal {
                                                  return xa_be_x64_i32_fits((lim - (int64_t{6} * step)));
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
  if (!al_truthy(ok)) {
    return nullptr;
  } else {
    const auto pins = xa_be_x64_avx_alloc_pins(plan, info, int64_t{2});
    if (al_is_null(pins)) {
      return nullptr;
    } else {
      const auto s0 = al_head(al_head(ivs));
      const auto d = al_tail(al_head(ivs));
      const auto ivk = al_head(iv_vecs);
      const auto o0 = al_nth(int64_t{1}, ivk);
      const auto o1 = al_nth(int64_t{2}, ivk);
      const auto o2 = al_nth(int64_t{3}, ivk);
      const auto o3 = al_nth(int64_t{4}, ivk);
      const auto a0 = al_nth(int64_t{0}, al_head(acc_roots));
      const auto rop = al_nth(int64_t{1}, al_head(acc_roots));
      const auto s1 = al_nth(int64_t{0}, free_gs);
      const auto s2 = al_nth(int64_t{1}, free_gs);
      const auto s3 = al_nth(int64_t{2}, free_gs);
      const auto st12 = al_nth(int64_t{3}, free_gs);
      const auto rest_gs = al_tail(al_tail(al_tail(al_tail(free_gs))));
      const auto need_st = al_fx_sub(int64_t{3}, xa_list_len(rest_gs));
      const auto fb = (forbid_st | xa_be_x64_avx_reg_list_mask(free_gs, int64_t{0}));
      const auto sr = [&]() -> AlVal {
        if (need_st > int64_t{0}) {
          return xa_be_x64_avx_stash_gprs(
            sexp(
              int64_t{7},
              int64_t{8},
              int64_t{9},
              int64_t{10},
              int64_t{11},
              int64_t{0},
              int64_t{1},
              int64_t{2},
              int64_t{6}
            ),
            fb,
            al_at_c<9>(pins),
            need_st,
            nullptr
          );
        } else {
          return al_list(nullptr, al_at_c<9>(pins));
        }
      }();
      const auto stashes = al_nth(int64_t{0}, sr);
      const auto fys = al_nth(int64_t{1}, sr);
      const auto pool = xa_append_fast(rest_gs, xa_be_x64_avx_iv_regs(stashes, nullptr));
      if (xa_list_len(pool) < int64_t{2}) {
        return nullptr;
      } else {
        const auto p0 = al_nth(int64_t{0}, pool);
        const auto p1 = al_nth(int64_t{1}, pool);
        const auto a1 = al_if((xa_list_len(pool) >= int64_t{3}), [&]() { return al_nth(int64_t{2}, pool); }, [&]() { return int64_t{-1}; });
        const auto q0 = xa_be_x64_avx_emit_pp_pair(
          plan,
          info,
          s0,
          al_list(int64_t{148}, p0, s0, st12, int64_t{0}, int64_t{0}),
          s1,
          al_list(int64_t{148}, p1, s1, st12, int64_t{0}, int64_t{0}),
          a0,
          a1
        );
        const auto q1 = [&]() -> AlVal {
          if (al_is_null(q0)) {
            return nullptr;
          } else {
            return xa_be_x64_avx_emit_pp_pair(
              plan,
              info,
              s2,
              al_list(int64_t{148}, s0, s2, st12, int64_t{0}, int64_t{0}),
              s3,
              al_list(int64_t{148}, s1, s3, st12, int64_t{0}, int64_t{0}),
              a0,
              a1
            );
          }
        }();
        const auto q2 = [&]() -> AlVal {
          if (al_is_null(q1)) {
            return nullptr;
          } else {
            return xa_be_x64_avx_emit_pp_pair(
              plan,
              info,
              s0,
              al_list(int64_t{148}, s2, s0, st12, int64_t{0}, int64_t{0}),
              s1,
              al_list(int64_t{148}, s3, s1, st12, int64_t{0}, int64_t{0}),
              a0,
              a1
            );
          }
        }();
        const auto q3 = [&]() -> AlVal {
          if (al_is_null(q2)) {
            return nullptr;
          } else {
            return xa_be_x64_avx_emit_pp_pair(
              plan,
              info,
              p0,
              al_list(int64_t{148}, s0, p0, st12, int64_t{0}, int64_t{0}),
              p1,
              al_list(int64_t{148}, s1, p1, st12, int64_t{0}, int64_t{0}),
              a0,
              a1
            );
          }
        }();
        const auto v0 = xa_be_x64_avx_emit_v256_dag(
          plan,
          info,
          pins,
          al_at_c<5>(pins),
          al_at_c<4>(pins),
          al_at_c<7>(pins),
          fys,
          nullptr
        );
        const auto v1 = xa_be_x64_avx_emit_v256_dag(
          plan,
          info,
          pins,
          al_at_c<6>(pins),
          al_at_c<4>(pins),
          al_at_c<8>(pins),
          fys,
          nullptr
        );
        if (al_is_null(q3) || al_is_null(v0) || al_is_null(v1)) {
          return nullptr;
        } else {
          const auto al = xa_be_x64_avx_alloc_lbls(int64_t{2}, cmod, nullptr);
          const auto ls = al_head(al);
          const auto cm1 = al_tail(al);
          const auto l_hyb = al_nth(int64_t{0}, ls);
          const auto l_sc = al_nth(int64_t{1}, ls);
          const auto jlr_p = al_eq(kind, al_sym("jl-r"));
          const auto p_00 = al_if(al_truthy(jlr_p), [&]() { return al_cons(al_list(int64_t{5}, "o", l_sc), al_cons(al_list(int64_t{11}, tmp, s6), al_cons(al_list(int64_t{1}, tmp, lim), al_list(al_list(int64_t{0}, l_hdr))))); }, [&]() { return al_list(al_list(int64_t{0}, l_hdr)); });
          const auto p_0 = xa_be_x64_avx_emit_guard(kind, cnt, s6, lim, tmp, l_sc, p_00);
          const auto p_1 = al_cons(al_list(int64_t{5}, "e", l_sc), al_cons(al_list(int64_t{28}, tmp, tmp), al_cons(al_list(int64_t{16}, tmp, "rt_has_avx2_fma"), p_0)));
          const auto p_2 = xa_be_x64_avx_emit_v256_pre(plan, pins, int64_t{2}, true, int64_t{3}, tmp, p_1);
          const auto p_3 = xa_be_x64_avx_emit_aff(
            s1,
            s0,
            al_nth(int64_t{1}, o1),
            al_nth(int64_t{2}, o1),
            al_nth(int64_t{3}, o1),
            p_2
          );
          const auto p_4 = xa_be_x64_avx_emit_aff(
            s2,
            s0,
            al_nth(int64_t{1}, o2),
            al_nth(int64_t{2}, o2),
            al_nth(int64_t{3}, o2),
            p_3
          );
          const auto p_5 = xa_be_x64_avx_emit_aff(
            s3,
            s0,
            al_nth(int64_t{1}, o3),
            al_nth(int64_t{2}, o3),
            al_nth(int64_t{3}, o3),
            p_4
          );
          const auto p_6 = xa_be_x64_avx_emit_aff_add(s0, o0, p_5);
          const auto p_7 = al_cons(al_list(int64_t{148}, st12, st12, st12, int64_t{1}, int64_t{0}), xa_be_x64_avx_emit_aff(
            st12,
            nullptr,
            al_nth(int64_t{1}, d),
            al_nth(int64_t{2}, d),
            al_nth(int64_t{3}, d),
            p_6
          ));
          const auto p_8 = xa_be_x64_avx_emit_stashes(stashes, p_7);
          const auto p_9 = al_if((a1 >= int64_t{0}), [&]() { return xa_be_x64_avx_init_sc_acc(a1, rop, p_8); }, [&]() { return p_8; });
          const auto p_10 = al_if(al_truthy(jlr_p), [&]() { return al_cons(al_list(int64_t{11}, cnt, s6), p_9); }, [&]() { return xa_be_x64_avx_emit_bias(kind, cnt, s6, lim, tmp, p_9); });
          const auto b_0 = al_cons(al_list(int64_t{0}, l_hyb), al_cons(sexp(int64_t{191}), p_10));
          const auto b_1 = xa_be_x64_avx_interleave(q0, al_reverse(v0), int64_t{2}, b_0);
          const auto b_2 = xa_be_x64_avx_interleave(q1, al_reverse(v1), int64_t{2}, b_1);
          const auto b_3 = xa_be_x64_avx_interleave(q2, al_reverse(v0), int64_t{2}, b_2);
          const auto b_4 = xa_be_x64_avx_interleave(q3, al_reverse(v1), int64_t{2}, b_3);
          const auto e_0 = al_if(al_truthy(jlr_p), [&]() { return al_cons(al_list(int64_t{5}, "l", l_hyb), al_cons(al_list(int64_t{22}, cnt, lim), al_cons(al_list(int64_t{11}, cnt, s6), b_4))); }, [&]() { return xa_be_x64_avx_emit_latch(kind, cnt, s6, lim, tmp, l_hyb, b_4); });
          const auto e_1 = al_if((a1 >= int64_t{0}), [&]() { return al_cons(xa_be_x64_avx_sc_bin(rop, a0, a1), e_0); }, [&]() { return e_0; });
          const auto e_2 = xa_be_x64_avx_merge_accs(acc_roots, int64_t{0}, al_at_c<7>(pins), al_at_c<8>(pins), e_1);
          const auto e_3 = xa_be_x64_avx_hreduce_accs(acc_roots, int64_t{0}, al_at_c<7>(pins), p0, e_2);
          const auto e_4 = al_cons(sexp(int64_t{105}), xa_be_x64_avx_emit_restores(stashes, e_3));
          const auto e_5 = xa_be_x64_avx_recover_sc_iv(s0, o0, s1, e_4);
          const auto e_6 = al_if(al_truthy(jlr_p), [&]() { return al_cons(al_list(int64_t{12}, cnt, s6), e_5); }, [&]() { return xa_be_x64_avx_emit_unbias(kind, cnt, s6, e_5); });
          const auto sc = al_cons(al_list(int64_t{0}, l_sc), xa_be_x64_avx_retarget_sc(orig_rev, l_sc));
          return al_cons(xa_rev_prepend(e_6, sc), cm1);
        }
      }
    }
  }
}

/// Build Hybrid Mode 2 (`4s + 8v` = 12 lanes/iter for `nv=2`, or `4s + 4v` = 8 lanes/iter for `nv=1`), or nil.
// local
[[nodiscard]] AlVal xa_be_x64_avx_try_hyb_heavy_nv(auto l_hdr, auto latch, auto plan, auto info, auto orig_rev, auto free_gs, auto forbid_st, auto tmp, auto cmod, int64_t nv) {
  const auto kind = al_nth(int64_t{0}, latch);
  const auto cnt = al_nth(int64_t{1}, latch);
  const auto step = al_nth(int64_t{2}, latch);
  const auto lim = al_nth(int64_t{3}, latch);
  const auto tdag = al_nth(int64_t{0}, plan);
  const auto iv_vecs = al_nth(int64_t{1}, plan);
  const auto acc_roots = al_nth(int64_t{3}, plan);
  const auto ivs = al_nth(int64_t{4}, plan);
  const auto u = al_nth(int64_t{5}, plan);
  const auto mult = al_fx_add(nv, int64_t{1});
  const auto vstep = al_fx_mul(mult, step);
  const auto step2 = [&]() -> AlVal {
    if ((u == int64_t{4}) &&
      (xa_list_len(ivs) == int64_t{1}) &&
      (xa_list_len(iv_vecs) == int64_t{1}) &&
      (xa_list_len(acc_roots) == int64_t{1}) &&
      (xa_be_x64_avx_count_iv_nodes(tdag, int64_t{0}, al_len(tdag), int64_t{0}) == int64_t{1})) {
      const auto ivk = al_head(iv_vecs);
      return xa_be_x64_avx_step2(
        al_nth(int64_t{1}, ivk),
        al_nth(int64_t{2}, ivk),
        al_nth(int64_t{3}, ivk),
        al_nth(int64_t{4}, ivk),
        al_tail(al_head(ivs))
      );
    } else {
      return nullptr;
    }
  }();
  const auto ok = al_and(
    (!al_is_null(step2)),
    [&]() -> AlVal {
      return al_and(
        (xa_list_len(free_gs) >= int64_t{2}),
        [&]() -> AlVal {
          return al_and(
            xa_be_x64_i32_fits((mult * step)),
            [&]() -> AlVal {
              return al_or(
                (!(al_eq(kind, al_sym("jl-i")))),
                [&]() -> AlVal {
                  return xa_be_x64_i32_fits((lim - (mult * step)));
                }
              );
            }
          );
        }
      );
    }
  );
  if (!al_truthy(ok)) {
    return nullptr;
  } else {
    const auto pins = xa_be_x64_avx_alloc_pins(plan, info, nv);
    if (al_is_null(pins)) {
      return nullptr;
    } else {
      const auto s0 = al_head(al_head(ivs));
      const auto ivk = al_head(iv_vecs);
      const auto o0 = al_nth(int64_t{1}, ivk);
      const auto o1 = al_nth(int64_t{2}, ivk);
      const auto a0 = al_nth(int64_t{0}, al_head(acc_roots));
      const auto rop = al_nth(int64_t{1}, al_head(acc_roots));
      const auto s1 = al_nth(int64_t{0}, free_gs);
      const auto st2 = al_nth(int64_t{1}, free_gs);
      const auto rest_gs = al_tail(al_tail(free_gs));
      const auto need_st = al_fx_sub(int64_t{4}, xa_list_len(rest_gs));
      const auto fb = (forbid_st | xa_be_x64_avx_reg_list_mask(free_gs, int64_t{0}));
      const auto sr = [&]() -> AlVal {
        if (need_st > int64_t{0}) {
          return xa_be_x64_avx_stash_gprs(
            sexp(
              int64_t{10},
              int64_t{8},
              int64_t{9},
              int64_t{11},
              int64_t{0},
              int64_t{1},
              int64_t{2},
              int64_t{6},
              int64_t{7}
            ),
            fb,
            al_at_c<9>(pins),
            need_st,
            nullptr
          );
        } else {
          return al_list(nullptr, al_at_c<9>(pins));
        }
      }();
      const auto stashes = al_nth(int64_t{0}, sr);
      const auto fys = al_nth(int64_t{1}, sr);
      const auto pool = xa_append_fast(rest_gs, xa_be_x64_avx_iv_regs(stashes, nullptr));
      if (xa_list_len(pool) < int64_t{3}) {
        return nullptr;
      } else {
        const auto sc_t0 = al_nth(int64_t{0}, pool);
        const auto sc_t1 = al_nth(int64_t{1}, pool);
        const auto st_big = al_nth(int64_t{2}, pool);
        const auto a1 = al_if((xa_list_len(pool) >= int64_t{4}), [&]() { return al_nth(int64_t{3}, pool); }, [&]() { return int64_t{-1}; });
        const auto acc_b = al_if((a1 >= int64_t{0}), [&]() { return a1; }, [&]() { return a0; });
        const auto sc_free = al_list(sc_t0, sc_t1);
        const auto l0 = xa_be_x64_avx_emit_sc_lane(
          plan,
          info,
          s0,
          nullptr,
          al_list(int64_t{23}, s0, st2),
          a0,
          sc_free
        );
        const auto l1 = xa_be_x64_avx_emit_sc_lane(
          plan,
          info,
          s1,
          nullptr,
          al_list(int64_t{23}, s1, st2),
          acc_b,
          sc_free
        );
        const auto l2 = xa_be_x64_avx_emit_sc_lane(
          plan,
          info,
          s0,
          nullptr,
          al_list(int64_t{23}, s0, st_big),
          a0,
          sc_free
        );
        const auto l3 = xa_be_x64_avx_emit_sc_lane(
          plan,
          info,
          s1,
          nullptr,
          al_list(int64_t{23}, s1, st_big),
          acc_b,
          sc_free
        );
        const auto v0 = xa_be_x64_avx_emit_v256_dag(
          plan,
          info,
          pins,
          al_at_c<5>(pins),
          al_at_c<4>(pins),
          al_at_c<7>(pins),
          fys,
          nullptr
        );
        const auto v1 = [&]() -> AlVal {
          if (al_is_null(v0) || (nv == int64_t{1})) {
            return v0;
          } else {
            return xa_be_x64_avx_emit_v256_dag(
              plan,
              info,
              pins,
              al_at_c<6>(pins),
              al_at_c<4>(pins),
              al_at_c<8>(pins),
              fys,
              nullptr
            );
          }
        }();
        if (al_is_null(l0) ||
          al_is_null(l1) ||
          al_is_null(l2) ||
          al_is_null(l3) ||
          al_is_null(v0) ||
          al_is_null(v1)) {
          return nullptr;
        } else {
          const auto al = xa_be_x64_avx_alloc_lbls(int64_t{2}, cmod, nullptr);
          const auto ls = al_head(al);
          const auto cm1 = al_tail(al);
          const auto l_hyb = al_nth(int64_t{0}, ls);
          const auto l_sc = al_nth(int64_t{1}, ls);
          const auto p_0 = xa_be_x64_avx_emit_guard(
            kind,
            cnt,
            vstep,
            lim,
            tmp,
            l_sc,
            al_list(al_list(int64_t{0}, l_hdr))
          );
          const auto p_1 = al_cons(al_list(int64_t{5}, "e", l_sc), al_cons(al_list(int64_t{28}, tmp, tmp), al_cons(al_list(int64_t{16}, tmp, "rt_has_avx2_fma"), p_0)));
          const auto p_2 = xa_be_x64_avx_emit_v256_pre(plan, pins, nv, true, mult, tmp, p_1);
          const auto p_3 = xa_be_x64_avx_emit_aff(
            s1,
            s0,
            al_nth(int64_t{1}, o1),
            al_nth(int64_t{2}, o1),
            al_nth(int64_t{3}, o1),
            p_2
          );
          const auto p_4 = xa_be_x64_avx_emit_aff_add(s0, o0, p_3);
          const auto p_5 = xa_be_x64_avx_emit_aff(
            st2,
            nullptr,
            al_nth(int64_t{1}, step2),
            al_nth(int64_t{2}, step2),
            al_nth(int64_t{3}, step2),
            p_4
          );
          const auto p_6 = xa_be_x64_avx_emit_stashes(stashes, p_5);
          const auto p_7 = al_cons(al_list(
            int64_t{148},
            st_big,
            st2,
            st2,
            ((nv == int64_t{2}) ? int64_t{2} : int64_t{1}),
            int64_t{0}
          ), p_6);
          const auto p_8 = al_if((a1 >= int64_t{0}), [&]() { return xa_be_x64_avx_init_sc_acc(a1, rop, p_7); }, [&]() { return p_7; });
          const auto p_9 = xa_be_x64_avx_emit_bias(kind, cnt, vstep, lim, tmp, p_8);
          const auto b_0 = al_cons(al_list(int64_t{0}, l_hyb), al_cons(sexp(int64_t{191}), p_9));
          const auto b_1 = [&]() -> AlVal {
            if (nv == int64_t{2}) {
              return xa_be_x64_avx_interleave(
                al_list(l2, l3),
                al_reverse(v1),
                int64_t{2},
                xa_be_x64_avx_interleave(al_list(l0, l1), al_reverse(v0), int64_t{2}, b_0)
              );
            } else {
              return xa_be_x64_avx_interleave(al_list(l0, l1, l2, l3), al_reverse(v0), int64_t{4}, b_0);
            }
          }();
          const auto e_0 = xa_be_x64_avx_emit_latch(kind, cnt, vstep, lim, tmp, l_hyb, b_1);
          const auto e_1 = al_if((a1 >= int64_t{0}), [&]() { return al_cons(xa_be_x64_avx_sc_bin(rop, a0, a1), e_0); }, [&]() { return e_0; });
          const auto e_2 = al_if((nv == int64_t{2}), [&]() { return xa_be_x64_avx_merge_accs(acc_roots, int64_t{0}, al_at_c<7>(pins), al_at_c<8>(pins), e_1); }, [&]() { return e_1; });
          const auto e_3 = xa_be_x64_avx_hreduce_accs(acc_roots, int64_t{0}, al_at_c<7>(pins), sc_t0, e_2);
          const auto e_4 = al_cons(sexp(int64_t{105}), xa_be_x64_avx_emit_restores(stashes, e_3));
          const auto e_5 = xa_be_x64_avx_recover_sc_iv(s0, o0, s1, e_4);
          const auto e_6 = xa_be_x64_avx_emit_unbias(kind, cnt, vstep, e_5);
          const auto sc = al_cons(al_list(int64_t{0}, l_sc), xa_be_x64_avx_retarget_sc(orig_rev, l_sc));
          return al_cons(xa_rev_prepend(e_6, sc), cm1);
        }
      }
    }
  }
}

/// Build Pure 256-bit AVX2 mode (`0s + 8v` for `u=4, nv=2` or `0s + 4v` for `u=1,2,4, nv=1`), or nil.
// local
[[nodiscard]] AlVal xa_be_x64_avx_try_pure_v256_nv(auto l_hdr, auto latch, auto plan, auto info, auto orig_rev, auto tmp, auto cmod, int64_t nv) {
  const auto kind = al_nth(int64_t{0}, latch);
  const auto cnt = al_nth(int64_t{1}, latch);
  const auto step = al_nth(int64_t{2}, latch);
  const auto lim = al_nth(int64_t{3}, latch);
  const auto u = al_nth(int64_t{5}, plan);
  const auto scale_k = [&]() -> AlVal {
    const auto xar_case_k = u;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{4}:
        {
          return nv;
        }
        case int64_t{2}:
        {
          return int64_t{2};
        }
        default: break;
      }
    }
    return int64_t{4};
  }();
  const auto vstep = al_fx_mul(scale_k, step);
  const auto lim_ok = al_and(
    xa_be_x64_i32_fits((scale_k * step)),
    [&]() -> AlVal {
      return al_or(
        (!(al_eq(kind, al_sym("jl-i")))),
        [&]() -> AlVal {
          return xa_be_x64_i32_fits((lim - (scale_k * step)));
        }
      );
    }
  );
  if (!al_truthy(lim_ok)) {
    return nullptr;
  } else {
    const auto pins = xa_be_x64_avx_alloc_pins(plan, info, nv);
    if (al_is_null(pins)) {
      return nullptr;
    } else {
      const auto fys = al_at_c<9>(pins);
      const auto b0 = xa_be_x64_avx_emit_v256_dag(
        plan,
        info,
        pins,
        al_at_c<5>(pins),
        al_at_c<4>(pins),
        al_at_c<7>(pins),
        fys,
        nullptr
      );
      const auto b1 = [&]() -> AlVal {
        if (al_is_null(b0) || (nv == int64_t{1})) {
          return b0;
        } else {
          return xa_be_x64_avx_emit_v256_dag(
            plan,
            info,
            pins,
            al_at_c<6>(pins),
            al_at_c<4>(pins),
            al_at_c<8>(pins),
            fys,
            b0
          );
        }
      }();
      if (al_is_null(b1)) {
        return nullptr;
      } else {
        const auto al = xa_be_x64_avx_alloc_lbls(int64_t{2}, cmod, nullptr);
        const auto ls = al_head(al);
        const auto cm1 = al_tail(al);
        const auto l_vec = al_nth(int64_t{0}, ls);
        const auto l_sc = al_nth(int64_t{1}, ls);
        const auto a0 = xa_be_x64_avx_emit_guard(
          kind,
          cnt,
          vstep,
          lim,
          tmp,
          l_sc,
          al_list(al_list(int64_t{0}, l_hdr))
        );
        const auto a1 = al_cons(al_list(int64_t{5}, "e", l_sc), al_cons(al_list(int64_t{28}, tmp, tmp), al_cons(al_list(int64_t{16}, tmp, "rt_has_avx2_fma"), a0)));
        const auto a2 = xa_be_x64_avx_emit_v256_pre(plan, pins, nv, nullptr, scale_k, tmp, a1);
        const auto a3 = xa_be_x64_avx_emit_bias(kind, cnt, vstep, lim, tmp, a2);
        const auto a4 = xa_append_fast(b1, al_cons(al_list(int64_t{0}, l_vec), al_cons(sexp(int64_t{191}), a3)));
        const auto a5 = xa_be_x64_avx_emit_latch(kind, cnt, vstep, lim, tmp, l_vec, a4);
        const auto a6 = [&]() -> AlVal {
          if (nv == int64_t{2}) {
            return xa_be_x64_avx_merge_accs(
              al_nth(int64_t{3}, plan),
              int64_t{0},
              al_at_c<7>(pins),
              al_at_c<8>(pins),
              a5
            );
          } else {
            return a5;
          }
        }();
        const auto a7 = xa_be_x64_avx_hreduce_accs(
          al_nth(int64_t{3}, plan),
          int64_t{0},
          al_at_c<7>(pins),
          tmp,
          a6
        );
        const auto a8 = al_cons(sexp(int64_t{105}), xa_be_x64_avx_recover_ivs(
          al_nth(int64_t{4}, plan),
          al_nth(int64_t{1}, plan),
          al_at_c<5>(pins),
          tmp,
          a7
        ));
        const auto a9 = xa_be_x64_avx_emit_unbias(kind, cnt, vstep, a8);
        const auto sc = al_cons(al_list(int64_t{0}, l_sc), xa_be_x64_avx_retarget_sc(orig_rev, l_sc));
        return al_cons(xa_rev_prepend(a9, sc), cm1);
      }
    }
  }
}

/// Build guarded Hybrid Scalar+AVX2 or Pure 256-bit AVX2 loop IR using 100% first-class opcodes 0..260.
// local
[[nodiscard]] AlVal xa_be_x64_avx_build_loop(auto l_hdr, auto latch, auto plan, auto orig_rev, auto entry_live, auto exit_live, auto cmod) {
  const auto kind = al_nth(int64_t{0}, latch);
  const auto cnt = al_nth(int64_t{1}, latch);
  const auto lim = al_nth(int64_t{3}, latch);
  const auto copy_r = al_nth(int64_t{5}, latch);
  const auto def_m = al_nth(int64_t{6}, plan);
  const auto use_m = al_nth(int64_t{7}, plan);
  const auto tdag = al_nth(int64_t{0}, plan);
  const auto nt = al_len(tdag);
  const auto ni = xa_list_len(al_nth(int64_t{1}, plan));
  const auto busy_all = (int64_t{48} | (entry_live | (exit_live | (def_m | (use_m | (al_shl(int64_t{1}, cnt) | (al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_shl(int64_t{1}, lim); }, [&]() { return int64_t{0}; }) | al_if((copy_r >= int64_t{0}), [&]() { return al_shl(int64_t{1}, copy_r); }, [&]() { return int64_t{0}; }))))))));
  const auto tmp_cands = xa_be_x64_avx_free_gprs(
    busy_all,
    sexp(
      int64_t{11},
      int64_t{10},
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{6},
      int64_t{7},
      int64_t{8},
      int64_t{9}
    ),
    nullptr
  );
  const auto tmp = al_if(al_is_null(tmp_cands), [&]() { return int64_t{-1}; }, [&]() { return al_head(tmp_cands); });
  if ((tmp < int64_t{0}) ||
    (!((entry_live & int64_t{65536}) == int64_t{0})) ||
    (!((exit_live & int64_t{65536}) == int64_t{0}))) {
    return nullptr;
  } else {
    const auto i0 = xa_be_x64_avx_dag_info_loop(
      tdag,
      int64_t{0},
      nt,
      al_i64_vec_make(nt, int64_t{0}),
      al_i64_vec_make(ni, int64_t{0}),
      al_list(nullptr, nullptr, nullptr),
      AlMap{}
    );
    const auto u1 = xa_be_x64_avx_dag_add_roots(al_nth(int64_t{3}, plan), al_nth(int64_t{0}, i0));
    const auto info = al_list(
      u1,
      xa_be_x64_avx_dag_sum_ivs(tdag, int64_t{0}, nt, u1, al_nth(int64_t{1}, i0)),
      al_nth(int64_t{2}, i0),
      al_nth(int64_t{3}, i0),
      al_nth(int64_t{4}, i0),
      al_nth(int64_t{5}, i0)
    );
    const auto inv_rm = xa_be_x64_avx_inv_reg_mask(al_nth(int64_t{2}, plan), int64_t{0});
    const auto keep_tmp = al_if((al_eq(kind, al_sym("jl-r")) || al_eq(kind, al_sym("jl-m"))), [&]() { return al_shl(int64_t{1}, tmp); }, [&]() { return int64_t{0}; });
    const auto live_hyb = (int64_t{48} | (entry_live | (exit_live | (inv_rm | (keep_tmp | (al_shl(int64_t{1}, cnt) | (al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_shl(int64_t{1}, lim); }, [&]() { return int64_t{0}; }) | al_if((copy_r >= int64_t{0}), [&]() { return al_shl(int64_t{1}, copy_r); }, [&]() { return int64_t{0}; }))))))));
    const auto free_gs = xa_be_x64_avx_free_gprs(
      live_hyb,
      sexp(
        int64_t{2},
        int64_t{11},
        int64_t{6},
        int64_t{7},
        int64_t{9},
        int64_t{10},
        int64_t{0},
        int64_t{1},
        int64_t{8}
      ),
      nullptr
    );
    const auto forbid_st = (int64_t{61496} | ((exit_live & int64_t{65535}) | (inv_rm | (keep_tmp | (al_shl(int64_t{1}, cnt) | (al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_shl(int64_t{1}, lim); }, [&]() { return int64_t{0}; }) | (al_if((copy_r >= int64_t{0}), [&]() { return al_shl(int64_t{1}, copy_r); }, [&]() { return int64_t{0}; }) | (al_if(al_is_pair(al_nth(int64_t{4}, plan)), [&]() { return al_shl(int64_t{1}, al_head(al_head(al_nth(int64_t{4}, plan)))); }, [&]() { return int64_t{0}; }) | al_if(al_is_pair(al_nth(int64_t{3}, plan)), [&]() { return al_shl(int64_t{1}, al_nth(int64_t{0}, al_head(al_nth(int64_t{3}, plan)))); }, [&]() { return int64_t{0}; })))))))));
    const auto free_pp = al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_cons(tmp, free_gs); }, [&]() { return free_gs; });
    const auto r1 = xa_be_x64_avx_try_hyb_pp(
      l_hdr,
      latch,
      plan,
      info,
      orig_rev,
      free_pp,
      forbid_st,
      tmp,
      cmod
    );
    if (!al_is_null(r1)) {
      return r1;
    } else {
      const auto r2 = xa_be_x64_avx_try_hyb_heavy_nv(
        l_hdr,
        latch,
        plan,
        info,
        orig_rev,
        free_gs,
        forbid_st,
        tmp,
        cmod,
        int64_t{2}
      );
      if (!al_is_null(r2)) {
        return r2;
      } else {
        const auto r3 = xa_be_x64_avx_try_hyb_heavy_nv(
          l_hdr,
          latch,
          plan,
          info,
          orig_rev,
          free_gs,
          forbid_st,
          tmp,
          cmod,
          int64_t{1}
        );
        if (!al_is_null(r3)) {
          return r3;
        } else {
          const auto r4 = [&]() -> AlVal {
            if (al_nth(int64_t{5}, plan) == int64_t{4}) {
              return xa_be_x64_avx_try_pure_v256_nv(
                l_hdr,
                latch,
                plan,
                info,
                orig_rev,
                tmp,
                cmod,
                int64_t{2}
              );
            } else {
              return nullptr;
            }
          }();
          if (!al_is_null(r4)) {
            return r4;
          } else {
            return xa_be_x64_avx_try_pure_v256_nv(
              l_hdr,
              latch,
              plan,
              info,
              orig_rev,
              tmp,
              cmod,
              int64_t{1}
            );
          }
        }
      }
    }
  }
}

/// Compute live-mask right after the exact backedge `jcc` at `skip-n` instructions from the end of `rev-body`
/// (fails closed with -1 if `skip-n < 0` or `rev-body` does not land on `jcc`, so a later backedge to the same header
/// inside the same `lv-split` block can never mask live uses between the first and second backedges).
[[nodiscard]] AlVal xa_be_x64_avx_exit_live(auto rev_body, auto skip_n, auto live, auto jcc, auto lbl_to_bid, auto live_in_m, auto ret_mask) {
  if (al_is_null(rev_body) || (skip_n < int64_t{0})) {
    return int64_t{-1};
  } else if (skip_n == int64_t{0}) {
    if (al_equal(al_head(rev_body), jcc)) {
      return live;
    } else {
      return int64_t{-1};
    }
  } else {
    return xa_be_x64_avx_exit_live(
      al_tail(rev_body),
      al_fx_sub(skip_n, int64_t{1}),
      xa_be_x64_lv_step(al_head(rev_body), live, lbl_to_bid, live_in_m, nullptr, ret_mask),
      jcc,
      lbl_to_bid,
      live_in_m,
      ret_mask
    );
  }
}

/// Collect instructions of a single-block loop starting right after `(0 l-hdr)` up to `(5/6 cc l-hdr)`.
/// Returns `(cons rev-loop-insts-incl-jcc rest-after-jcc)` or nil if another label/branch/call occurs first.
// local
[[nodiscard]] AlVal xa_be_x64_avx_collect_loop(auto xs, auto l_hdr, auto n, auto acc) {
  if (al_is_null(xs) || (n > int64_t{160})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (((op == int64_t{5}) || (op == int64_t{6})) && al_equal(al_nth(int64_t{2}, ins), l_hdr)) {
      return al_cons(al_cons(ins, acc), al_tail(xs));
    } else if ((op == int64_t{0}) ||
      (op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{9}) ||
      (op == int64_t{21}) ||
      (op == int64_t{59}) ||
      (op == int64_t{60})) {
      return nullptr;
    } else {
      return xa_be_x64_avx_collect_loop(
        al_tail(xs),
        l_hdr,
        al_fx_add(n, int64_t{1}),
        al_cons(ins, acc)
      );
    }
  }
}

/// Retarget final write-only VEX destination in reversed `prep-rev` from `res-y` to `dst-y`, or prepend `vpor`.
[[nodiscard]] AlVal xa_be_x64_avx_retarget_y(auto prep_rev, auto res_y, auto dst_y) {
  if (res_y == dst_y) {
    return prep_rev;
  } else if (al_is_pair(prep_rev) &&
    (al_nth(int64_t{1}, al_head(prep_rev)) == res_y) &&
    al_truthy([&]() -> AlVal {
      const auto xar_case_k = al_head(al_head(prep_rev));
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{113}:
          case int64_t{172}:
          case int64_t{174}:
          case int64_t{249}:
          case int64_t{250}:
          case int64_t{251}:
          case int64_t{252}:
          case int64_t{253}:
          case int64_t{254}:
          case int64_t{255}:
          case int64_t{264}:
          case int64_t{265}:
          {
            return true;
          }
          default: break;
        }
      }
      return nullptr;
    }())) {
    return al_cons(al_cons(al_head(al_head(prep_rev)), al_cons(dst_y, al_tail(al_tail(al_head(prep_rev))))), al_tail(prep_rev));
  } else {
    return al_cons(al_list(int64_t{174}, dst_y, res_y, res_y), prep_rev);
  }
}

/// Build guarded 4-lane 256-bit AVX2 u64 load-prep + serial scalar fold loop IR (64 B hybrid or 64 B pure-AVX2 pipeline).
// local
[[nodiscard]] AlVal xa_be_x64_lf_build(auto lh, auto lf, auto entry_live, auto exit_live, auto orig_rev, auto cmod) {
  const auto kind = al_nth(int64_t{0}, lf);
  const auto cnt = al_nth(int64_t{1}, lf);
  const auto lim = al_nth(int64_t{2}, lf);
  const auto idx_r = al_nth(int64_t{3}, lf);
  const auto step = al_nth(int64_t{4}, lf);
  const auto base = al_nth(int64_t{5}, lf);
  const auto disp = al_nth(int64_t{6}, lf);
  const auto tdag = al_nth(int64_t{7}, lf);
  const auto inv_consts = al_nth(int64_t{8}, lf);
  const auto k_out = al_nth(int64_t{9}, lf);
  const auto k_tid = al_nth(int64_t{10}, lf);
  const auto fold = al_nth(int64_t{11}, lf);
  const auto lane_wm = al_nth(int64_t{12}, lf);
  const auto lane_rm = al_nth(int64_t{13}, lf);
  const auto inv_rm = al_nth(int64_t{14}, lf);
  const auto lane0 = al_nth(int64_t{16}, lf);
  const auto busy = (int64_t{48} | (entry_live | (exit_live | (lane_wm | (lane_rm | (inv_rm | (al_shl(int64_t{1}, base) | (al_shl(int64_t{1}, cnt) | al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_shl(int64_t{1}, lim); }, [&]() { return int64_t{0}; })))))))));
  const auto u_cands = xa_be_x64_avx_free_gprs(
    busy,
    sexp(
      int64_t{9},
      int64_t{10},
      int64_t{11},
      int64_t{2},
      int64_t{8},
      int64_t{6},
      int64_t{7},
      int64_t{0},
      int64_t{1}
    ),
    nullptr
  );
  const auto lim_ok = al_or(
    al_eq(kind, al_sym("jl-r")),
    [&]() -> AlVal {
      return al_and(
        xa_be_x64_i32_fits((lim + step)),
        [&]() -> AlVal {
          return xa_be_x64_i32_fits((int64_t{4} * step));
        }
      );
    }
  );
  if (al_is_null(u_cands) || (!al_truthy(lim_ok))) {
    return nullptr;
  } else {
    const auto u_idx = al_head(u_cands);
    const auto nt = al_len(tdag);
    const auto i0 = xa_be_x64_avx_dag_info_loop(
      tdag,
      int64_t{0},
      nt,
      al_i64_vec_make(nt, int64_t{0}),
      al_i64_vec_make(int64_t{1}, int64_t{0}),
      al_list(nullptr, nullptr, nullptr),
      AlMap{}
    );
    const auto u1 = al_vec_set(al_nth(int64_t{0}, i0), k_tid, al_fx_add(al_vec_ref(al_nth(int64_t{0}, i0), k_tid), int64_t{1}));
    const auto r0 = xa_be_x64_avx_alloc_seq(inv_consts, int64_t{2}, nullptr);
    const auto r1 = xa_be_x64_avx_alloc_map(
      al_map_keys(al_nth(int64_t{5}, i0)),
      al_nth(int64_t{1}, r0),
      AlMap{}
    );
    const auto n0 = al_nth(int64_t{1}, r1);
    const auto oy = al_if(al_truthy(al_nth(int64_t{2}, i0)), [&]() { return n0; }, [&]() { return int64_t{-1}; });
    const auto n1 = al_if(al_truthy(al_nth(int64_t{2}, i0)), [&]() { return al_fx_add(n0, int64_t{1}); }, [&]() { return n0; });
    const auto zy = al_if(al_truthy(al_nth(int64_t{3}, i0)), [&]() { return n1; }, [&]() { return int64_t{-1}; });
    const auto n2 = al_if(al_truthy(al_nth(int64_t{3}, i0)), [&]() { return al_fx_add(n1, int64_t{1}); }, [&]() { return n1; });
    if (n2 > int64_t{13}) {
      return nullptr;
    } else {
      const auto pins = std::vector<AlVal>{
        al_nth(int64_t{0}, r0),
        al_nth(int64_t{0}, r1),
        oy,
        zy,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
      };
      const auto idx_ok = (((lane_rm & al_shl(int64_t{1}, cnt)) == int64_t{0}) &&
        ((idx_r < int64_t{0}) ||
          (((idx_r == al_nth(int64_t{15}, lf)) ||
              ((lane_rm & al_shl(int64_t{1}, idx_r)) == int64_t{0})) &&
            ((!(al_eq(kind, al_sym("jl-r")))) || (!(idx_r == lim))))));
      const auto hyb_ok = al_and(
        idx_ok,
        [&]() -> AlVal {
          return al_and(
            (n2 <= int64_t{12}),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(lane0),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_x64_i32_fits((disp + int64_t{64})),
                    [&]() -> AlVal {
                      return al_and(
                        (!al_truthy(xa_be_x64_lf_has_mul_p(fold))),
                        [&]() -> AlVal {
                          return al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_is_pair(al_tail(u_cands)); }, [&]() { return xa_be_x64_i32_fits((lim - al_fx_mul(int64_t{2}, step))); });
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
      const auto h64 = [&]() -> AlVal {
        if (al_truthy(hyb_ok)) {
          return xa_be_x64_lf_build_hyb64(
            lh,
            lf,
            u_idx,
            al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_head(al_tail(u_cands)); }, [&]() { return int64_t{-1}; }),
            pins,
            n2,
            tdag,
            u1,
            orig_rev,
            cmod
          );
        } else {
          return nullptr;
        }
      }();
      const auto sc32_ok = al_and(
        al_is_null(h64),
        [&]() -> AlVal {
          return al_and(
            idx_ok,
            [&]() -> AlVal {
              return al_and(
                al_is_pair(lane0),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_x64_lf_has_mul_p(fold),
                    [&]() -> AlVal {
                      return al_and(
                        (xa_be_x64_lf_prep_mul_cnt(tdag, int64_t{0}, nt, int64_t{0}) <= int64_t{2}),
                        [&]() -> AlVal {
                          return xa_be_x64_i32_fits((disp + int64_t{24}));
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
      const auto sc32 = al_if(al_truthy(sc32_ok), [&]() { return xa_be_x64_lf_build_sc32(lh, lf, u_idx, exit_live, orig_rev, cmod); }, [&]() { return nullptr; });
      const auto p64_ok = al_and(
        al_is_null(h64),
        [&]() -> AlVal {
          return al_and(
            al_is_null(sc32),
            [&]() -> AlVal {
              return al_and(
                idx_ok,
                [&]() -> AlVal {
                  return al_and(
                    (n2 <= int64_t{11}),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_x64_i32_fits((disp + int64_t{64})),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_x64_i32_fits((int64_t{2} * step)),
                            [&]() -> AlVal {
                              return al_or(
                                al_eq(kind, al_sym("jl-r")),
                                [&]() -> AlVal {
                                  return xa_be_x64_i32_fits((lim + al_fx_mul(int64_t{2}, step)));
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
      const auto p64 = al_if(al_truthy(p64_ok), [&]() { return xa_be_x64_lf_build_pipe64(lh, lf, u_idx, pins, n2, tdag, u1, orig_rev, cmod); }, [&]() { return nullptr; });
      if (!al_is_null(h64)) {
        return h64;
      } else if (!al_is_null(sc32)) {
        return sc32;
      } else if (!al_is_null(p64)) {
        return p64;
      } else {
        const auto fys = al_tail(xa_be_x64_avx_free_list(n2, nullptr));
        const auto loc0 = al_vec_set(al_i64_vec_make(nt, int64_t{-1}), int64_t{0}, int64_t{0});
        const auto dr = xa_be_x64_avx_emit_v256_loop(
          int64_t{1},
          nt,
          tdag,
          nullptr,
          u1,
          al_i64_vec_make(int64_t{1}, int64_t{0}),
          loc0,
          pins,
          nullptr,
          nullptr,
          fys,
          nullptr
        );
        if (al_is_null(dr) ||
          al_is_null(al_nth(int64_t{3}, dr)) ||
          al_is_null(al_tail(al_nth(int64_t{3}, dr)))) {
          return nullptr;
        } else {
          const auto res_y = al_vec_ref(al_nth(int64_t{0}, dr), k_tid);
          const auto t_y = al_head(al_nth(int64_t{3}, dr));
          const auto hi_y = al_head(al_tail(al_nth(int64_t{3}, dr)));
          const auto al = xa_be_x64_avx_alloc_lbls(int64_t{3}, cmod, nullptr);
          const auto ls = al_head(al);
          const auto cm1 = al_tail(al);
          const auto l_vec = al_nth(int64_t{0}, ls);
          const auto l_sc = al_nth(int64_t{1}, ls);
          const auto l_done = al_nth(int64_t{2}, ls);
          const auto p0 = al_cons(al_list(int64_t{5}, "ge", l_sc), al_cons(al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_list(int64_t{22}, cnt, lim); }, [&]() { return al_list(int64_t{10}, cnt, lim); }), al_list(al_list(int64_t{0}, lh))));
          const auto p1 = al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_cons(al_list(int64_t{5}, "o", l_sc), al_cons(al_list(int64_t{11}, u_idx, step), al_cons(al_list(int64_t{1}, u_idx, lim), p0))); }, [&]() { return p0; });
          const auto p2 = al_cons(al_list(int64_t{5}, "l", l_sc), al_cons(al_list(int64_t{10}, u_idx, al_fx_mul(int64_t{4}, step)), al_cons(al_list(int64_t{5}, "o", l_sc), al_cons(al_list(int64_t{24}, u_idx, cnt), al_cons(al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_list(int64_t{1}, u_idx, lim); }, [&]() { return al_list(int64_t{4}, u_idx, lim); }), p1)))));
          const auto p3 = al_cons(al_list(int64_t{5}, "e", l_sc), al_cons(al_list(int64_t{28}, u_idx, u_idx), al_cons(al_list(int64_t{16}, u_idx, "rt_has_avx2_fma"), p2)));
          const auto p4 = xa_be_x64_avx_emit_v256_masks(
            pins,
            xa_be_x64_avx_emit_consts(
              inv_consts,
              int64_t{0},
              al_at_c<0>(pins),
              al_at_c<1>(pins),
              u_idx,
              p3
            )
          );
          const auto p5 = al_if((step == int64_t{256}), [&]() { return al_cons(al_list(int64_t{36}, u_idx, int64_t{3}), al_cons(al_list(int64_t{1}, u_idx, cnt), p4)); }, [&]() { return al_cons(al_list(int64_t{1}, u_idx, cnt), p4); });
          const auto b1 = xa_append_fast(
            al_nth(int64_t{4}, dr),
            al_cons(al_list(int64_t{210}, int64_t{0}, base, u_idx, disp, int64_t{0}, int64_t{3}), al_cons(al_list(int64_t{0}, l_vec), al_cons(sexp(int64_t{191}), p5)))
          );
          const auto b5 = xa_be_x64_lf_emit_fold4(res_y, hi_y, t_y, k_out, fold, b1);
          const auto b6 = al_cons(al_list(int64_t{5}, "l", l_vec), al_cons(al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_list(int64_t{22}, cnt, lim); }, [&]() { return al_list(int64_t{10}, cnt, lim); }), al_cons(al_list(int64_t{11}, cnt, step), al_cons(al_list(int64_t{11}, u_idx, int64_t{32}), b5))));
          const auto e0 = al_cons(sexp(int64_t{105}), b6);
          const auto e1 = al_if(((idx_r >= int64_t{0}) && (!((exit_live & al_shl(int64_t{1}, idx_r)) == int64_t{0}))), [&]() { return al_cons(al_list(int64_t{36}, idx_r, int64_t{3}), al_cons(al_list(int64_t{1}, idx_r, cnt), e0)); }, [&]() { return e0; });
          const auto sc = al_cons(al_list(int64_t{0}, l_sc), xa_append_fast(
            xa_be_x64_avx_retarget_sc(orig_rev, l_sc),
            al_list(al_list(int64_t{0}, l_done))
          ));
          return al_cons(xa_rev_prepend(al_cons(al_list(int64_t{7}, l_done), e1), sc), cm1);
        }
      }
    }
  }
}

/// Emit scalar fold ops `fops` updating accumulator `v` using lane input `k-tmp`, prepended onto reversed `acc`.
// local
[[nodiscard]] AlVal xa_be_x64_st_emit_fold(auto v, auto k_tmp, auto fops, auto acc) {
  if (al_is_null(fops)) {
    return acc;
  } else {
    const auto f = al_head(fops);
    const auto op = al_nth(int64_t{0}, f);
    const auto arg = al_nth(int64_t{1}, f);
    if (al_is_pair(arg) &&
      al_eq(al_head(arg), al_sym("imm")) &&
      (!al_truthy(xa_be_x64_i32_fits(al_tail(arg))))) {
      return xa_be_x64_st_emit_fold(
        v,
        k_tmp,
        al_tail(fops),
        al_cons(xa_be_x64_avx_sc_bin(op, v, k_tmp), al_cons(al_list(int64_t{4}, k_tmp, al_tail(arg)), acc))
      );
    } else {
      const auto ins = [&]() -> AlVal {
        if (al_eq(op, al_sym("not"))) {
          return al_list(int64_t{62}, v);
        } else if (al_eq(op, al_sym("neg"))) {
          return al_list(int64_t{61}, v);
        } else if (al_eq(op, al_sym("shl"))) {
          return al_list(int64_t{34}, v, arg);
        } else if (al_eq(op, al_sym("shr"))) {
          return al_list(int64_t{35}, v, arg);
        } else if (al_eq(op, al_sym("ror"))) {
          return al_list(int64_t{183}, v, arg);
        } else if (al_eq(arg, al_sym("k"))) {
          return xa_be_x64_avx_sc_bin(op, v, k_tmp);
        } else if (al_eq(al_head(arg), al_sym("reg"))) {
          return xa_be_x64_avx_sc_bin(op, v, al_tail(arg));
        } else if (al_eq(op, al_sym("mul"))) {
          return al_list(int64_t{77}, v, v, al_tail(arg));
        } else {
          return al_list(
            [&]() -> AlVal {
              const auto xar_case_k = op;
              if (al_equal(xar_case_k, al_sym("add"))) {
                return int64_t{11};
              } else if (al_equal(xar_case_k, al_sym("sub"))) {
                return int64_t{12};
              } else if (al_equal(xar_case_k, al_sym("and"))) {
                return int64_t{31};
              } else if (al_equal(xar_case_k, al_sym("or"))) {
                return int64_t{32};
              } else {
                return int64_t{33};
              }
            }(),
            v,
            al_tail(arg)
          );
        }
      }();
      return xa_be_x64_st_emit_fold(v, k_tmp, al_tail(fops), al_cons(ins, acc));
    }
  }
}

/// Emit Mode 5 preheader guards (trip-count, signed overflow, and `rt_has_avx2_fma`) using only `g-tmp`.
// local
[[nodiscard]] AlVal xa_be_x64_st_emit_guards(auto lh, auto kind, auto cnt, auto lim, auto step, auto g_tmp, auto l_sc) {
  const auto a0 = al_list(al_list(int64_t{0}, lh));
  const auto a1 = [&]() -> AlVal {
    if (al_eq(kind, al_sym("jl-m"))) {
      return al_cons(al_list(int64_t{5}, "o", l_sc), al_cons(al_list(int64_t{11}, g_tmp, step), al_cons(al_list(int64_t{5}, "ge", l_sc), al_cons(al_list(int64_t{22}, cnt, g_tmp), al_cons(al_list(int64_t{2}, g_tmp, int64_t{5}, al_head(lim)), a0)))));
    } else if (al_eq(kind, al_sym("jl-r"))) {
      return al_cons(al_list(int64_t{5}, "o", l_sc), al_cons(al_list(int64_t{11}, g_tmp, step), al_cons(al_list(int64_t{1}, g_tmp, lim), al_cons(al_list(int64_t{5}, "ge", l_sc), al_cons(al_list(int64_t{22}, cnt, lim), a0)))));
    } else {
      return al_cons(al_list(int64_t{5}, "ge", l_sc), al_cons(al_list(int64_t{10}, cnt, lim), a0));
    }
  }();
  const auto a2 = al_cons(al_list(int64_t{5}, "l", l_sc), al_cons(al_list(int64_t{10}, g_tmp, al_fx_mul(int64_t{4}, step)), al_cons(al_list(int64_t{5}, "o", l_sc), al_cons(al_list(int64_t{24}, g_tmp, cnt), al_cons([&]() -> AlVal {
    if (al_eq(kind, al_sym("jl-m"))) {
      return al_list(int64_t{2}, g_tmp, int64_t{5}, al_head(lim));
    } else if (al_eq(kind, al_sym("jl-r"))) {
      return al_list(int64_t{1}, g_tmp, lim);
    } else {
      return al_list(int64_t{4}, g_tmp, lim);
    }
  }(), a1)))));
  return al_cons(al_list(int64_t{5}, "e", l_sc), al_cons(al_list(int64_t{28}, g_tmp, g_tmp), al_cons(al_list(int64_t{16}, g_tmp, "rt_has_avx2_fma"), a2)));
}

/// Build 4 forward lane extract+fold lists for prepped Mode 5H vector `py`.
// local
[[nodiscard]] AlVal xa_be_x64_st_fold_lanes(auto py, auto hi, auto ty, auto k, auto vs, auto fops) {
  return al_list(
    al_cons(al_list(int64_t{258}, hi, py, int64_t{1}), al_cons(al_list(int64_t{260}, k, py), al_reverse(xa_be_x64_st_emit_fold(al_nth(int64_t{0}, vs), k, fops, nullptr)))),
    al_cons(al_list(int64_t{255}, ty, py, int64_t{238}), al_cons(al_list(int64_t{260}, k, ty), al_reverse(xa_be_x64_st_emit_fold(al_nth(int64_t{1}, vs), k, fops, nullptr)))),
    al_cons(al_list(int64_t{260}, k, hi), al_reverse(xa_be_x64_st_emit_fold(al_nth(int64_t{2}, vs), k, fops, nullptr))),
    al_cons(al_list(int64_t{255}, ty, hi, int64_t{238}), al_cons(al_list(int64_t{260}, k, ty), al_reverse(xa_be_x64_st_emit_fold(al_nth(int64_t{3}, vs), k, fops, nullptr))))
  );
}

/// Emit one software-pipelined Mode 5H step: load `[base+u-idx+ndisp]` and interleave next prep with folding `psrc`.
// local
[[nodiscard]] AlVal xa_be_x64_st_pipe_step(auto base, auto u_idx, auto ndisp, auto prep_fwd, auto psrc, auto pdst, auto hi, auto ty, auto k, auto vs, auto fops, auto acc) {
  const auto fs = xa_be_x64_st_fold_lanes(psrc, hi, ty, k, vs, fops);
  const auto a0 = al_cons(al_list(int64_t{210}, int64_t{0}, base, u_idx, ndisp, int64_t{0}, int64_t{3}), acc);
  if (psrc == pdst) {
    return xa_be_x64_avx_interleave(
      al_list(
        xa_append_fast(al_nth(int64_t{0}, fs), al_nth(int64_t{1}, fs)),
        al_nth(int64_t{2}, fs),
        al_nth(int64_t{3}, fs)
      ),
      prep_fwd,
      int64_t{3},
      a0
    );
  } else {
    return xa_be_x64_avx_interleave(fs, prep_fwd, int64_t{4}, a0);
  }
}

/// Emit epilogue-only 4-lane scalar fold of Mode 5H prepped vector `py` onto reversed `acc`.
// local
[[nodiscard]] AlVal xa_be_x64_st_fold_only(auto py, auto hi, auto ty, auto k, auto vs, auto fops, auto acc) {
  const auto fs = xa_be_x64_st_fold_lanes(py, hi, ty, k, vs, fops);
  return xa_rev_prepend(
    al_nth(int64_t{3}, fs),
    xa_rev_prepend(
      al_nth(int64_t{2}, fs),
      xa_rev_prepend(al_nth(int64_t{1}, fs), xa_rev_prepend(al_nth(int64_t{0}, fs), acc))
    )
  );
}

/// Emit 1 or 2 unpipelined stripes of Mode 5H onto reversed `acc`.
// local
[[nodiscard]] AlVal xa_be_x64_st_emit_hyb(auto base, auto u_idx, auto disp, int64_t ns, auto prep_rev, auto res_y, auto t_y, auto hi_y, auto k_tmp, auto vs, auto fops, auto acc) {
  const auto b4 = xa_be_x64_st_fold_only(
    res_y,
    hi_y,
    t_y,
    k_tmp,
    vs,
    fops,
    xa_append_fast(
      prep_rev,
      al_cons(al_list(int64_t{210}, int64_t{0}, base, u_idx, disp, int64_t{0}, int64_t{3}), acc)
    )
  );
  if (ns <= int64_t{1}) {
    return b4;
  } else {
    return xa_be_x64_st_emit_hyb(
      base,
      u_idx,
      (disp + int64_t{32}),
      al_fx_sub(ns, int64_t{1}),
      prep_rev,
      res_y,
      t_y,
      hi_y,
      k_tmp,
      vs,
      fops,
      b4
    );
  }
}

/// Emit 1 or 2 stripes of Mode 5P (pure 256-bit AVX2 4-lane stripe) onto reversed `acc`.
// local
[[nodiscard]] AlVal xa_be_x64_st_emit_pure(auto base, auto u_idx, auto disp, int64_t ns, auto dag_rev, auto res_y, auto ymm_v, auto acc) {
  const auto b0 = xa_append_fast(
    dag_rev,
    al_cons(al_list(int64_t{210}, int64_t{0}, base, u_idx, disp, int64_t{0}, int64_t{3}), acc)
  );
  const auto b1 = al_if((res_y == ymm_v), [&]() { return b0; }, [&]() { return al_cons(al_list(int64_t{174}, ymm_v, res_y, res_y), b0); });
  if (ns <= int64_t{1}) {
    return b1;
  } else {
    return xa_be_x64_st_emit_pure(
      base,
      u_idx,
      (disp + int64_t{32}),
      al_fx_sub(ns, int64_t{1}),
      dag_rev,
      res_y,
      ymm_v,
      b1
    );
  }
}

/// Build software-pipelined Mode 5H loop IR (`ns=2` 64 B/iter ping-pong or `ns=1` 32 B/iter), or nil on YMM exhaustion.
// local
[[nodiscard]] AlVal xa_be_x64_st_build_pipe(auto lh, auto st, auto exit_live, auto orig_rev, auto cmod, auto g_tmp, auto u_idx, auto k_tmp, auto lim2, auto pins, auto n2, auto tdag, auto invs, auto rtid, auto u1, auto fops) {
  const auto kind = al_nth(int64_t{0}, st);
  const auto cnt = al_nth(int64_t{1}, st);
  const auto lim = al_nth(int64_t{2}, st);
  const auto idx_r = al_nth(int64_t{3}, st);
  const auto copy_r = al_nth(int64_t{4}, st);
  const auto step = al_nth(int64_t{5}, st);
  const auto tgd = al_nth(int64_t{6}, st);
  const auto ns = al_nth(int64_t{7}, st);
  const auto base = al_nth(int64_t{8}, st);
  const auto disp = al_nth(int64_t{9}, st);
  const auto vs = al_nth(int64_t{10}, st);
  const auto lim_r = al_if(al_eq(kind, al_sym("jl-m")), [&]() { return al_tail(lim); }, [&]() { return lim2; });
  const auto pa = n2;
  const auto pb = al_if((ns == int64_t{2}), [&]() { return al_fx_add(n2, int64_t{1}); }, [&]() { return n2; });
  const auto hi = al_if((ns == int64_t{2}), [&]() { return al_fx_add(n2, int64_t{2}); }, [&]() { return al_fx_add(n2, int64_t{1}); });
  const auto ty = al_fx_add(hi, int64_t{1});
  const auto fys = al_tail(xa_be_x64_avx_free_list(al_fx_add(ty, int64_t{1}), nullptr));
  const auto loc0 = al_vec_set(al_i64_vec_make(al_len(tdag), int64_t{-1}), int64_t{0}, int64_t{0});
  const auto dr = xa_be_x64_avx_emit_v256_loop(
    int64_t{1},
    al_len(tdag),
    tdag,
    nullptr,
    u1,
    al_i64_vec_make(int64_t{1}, int64_t{0}),
    loc0,
    pins,
    nullptr,
    nullptr,
    fys,
    nullptr
  );
  if (al_is_null(dr)) {
    return nullptr;
  } else {
    const auto res_y = al_vec_ref(al_nth(int64_t{0}, dr), rtid);
    const auto pa_rev = xa_be_x64_avx_retarget_y(al_nth(int64_t{4}, dr), res_y, pa);
    const auto pb_rev = al_if((ns == int64_t{2}), [&]() { return xa_be_x64_avx_retarget_y(al_nth(int64_t{4}, dr), res_y, pb); }, [&]() { return pa_rev; });
    const auto pa_fwd = al_reverse(pa_rev);
    const auto pb_fwd = al_reverse(pb_rev);
    const auto al = xa_be_x64_avx_alloc_lbls(int64_t{3}, cmod, nullptr);
    const auto ls = al_head(al);
    const auto cm1 = al_tail(al);
    const auto l_vec = al_nth(int64_t{0}, ls);
    const auto l_sc = al_nth(int64_t{1}, ls);
    const auto l_done = al_nth(int64_t{2}, ls);
    const auto p0 = xa_be_x64_st_emit_guards(lh, kind, cnt, lim, step, g_tmp, l_sc);
    const auto p1 = xa_be_x64_avx_emit_v256_masks(
      pins,
      xa_be_x64_avx_emit_consts(
        invs,
        int64_t{0},
        al_at_c<0>(pins),
        al_at_c<1>(pins),
        u_idx,
        p0
      )
    );
    const auto p3 = [&]() -> AlVal {
      if (al_eq(kind, al_sym("jl-m"))) {
        return al_cons(al_list(int64_t{12}, lim_r, step), al_cons(al_list(int64_t{2}, lim_r, int64_t{5}, al_head(lim)), p1));
      } else if (al_eq(kind, al_sym("jl-r"))) {
        return al_cons(al_list(int64_t{12}, lim2, step), al_cons(al_list(int64_t{1}, lim2, lim), p1));
      } else {
        return p1;
      }
    }();
    const auto p4 = al_if(al_truthy(tgd), [&]() { return al_cons(al_list(int64_t{36}, u_idx, int64_t{3}), al_cons(al_list(int64_t{1}, u_idx, cnt), p3)); }, [&]() { return al_cons(al_list(int64_t{1}, u_idx, cnt), p3); });
    const auto p5 = xa_append_fast(
      pa_rev,
      al_cons(al_list(int64_t{210}, int64_t{0}, base, u_idx, disp, int64_t{0}, int64_t{3}), p4)
    );
    const auto b0 = al_cons(al_list(int64_t{0}, l_vec), al_cons(sexp(int64_t{191}), p5));
    const auto b1 = [&]() -> AlVal {
      if (ns == int64_t{2}) {
        return xa_be_x64_st_pipe_step(
          base,
          u_idx,
          (disp + int64_t{64}),
          pa_fwd,
          pb,
          pa,
          hi,
          ty,
          k_tmp,
          vs,
          fops,
          xa_be_x64_st_pipe_step(
            base,
            u_idx,
            (disp + int64_t{32}),
            pb_fwd,
            pa,
            pb,
            hi,
            ty,
            k_tmp,
            vs,
            fops,
            b0
          )
        );
      } else {
        return xa_be_x64_st_pipe_step(
          base,
          u_idx,
          (disp + int64_t{32}),
          pa_fwd,
          pa,
          pa,
          hi,
          ty,
          k_tmp,
          vs,
          fops,
          b0
        );
      }
    }();
    const auto b2 = al_cons(al_list(int64_t{5}, "l", l_vec), al_cons(al_if(al_eq(kind, al_sym("jl-i")), [&]() { return al_list(int64_t{10}, cnt, (lim - step)); }, [&]() { return al_list(int64_t{22}, cnt, lim_r); }), al_cons(al_list(int64_t{11}, cnt, step), al_cons(al_list(int64_t{11}, u_idx, al_fx_mul(int64_t{32}, ns)), b1))));
    const auto ep0 = [&]() -> AlVal {
      if (ns == int64_t{2}) {
        return xa_be_x64_st_fold_only(
          pb,
          hi,
          ty,
          k_tmp,
          vs,
          fops,
          xa_be_x64_st_pipe_step(
            base,
            u_idx,
            (disp + int64_t{32}),
            pb_fwd,
            pa,
            pb,
            hi,
            ty,
            k_tmp,
            vs,
            fops,
            b2
          )
        );
      } else {
        return xa_be_x64_st_fold_only(pa, hi, ty, k_tmp, vs, fops, b2);
      }
    }();
    const auto e1 = al_cons(sexp(int64_t{105}), al_cons(al_list(int64_t{11}, cnt, step), ep0));
    const auto e1b = al_if((al_eq(kind, al_sym("jl-m")) && (!((exit_live & al_shl(int64_t{1}, lim_r)) == int64_t{0}))), [&]() { return al_cons(al_list(int64_t{2}, lim_r, int64_t{5}, al_head(lim)), e1); }, [&]() { return e1; });
    const auto e2 = al_if(((copy_r >= int64_t{0}) && (!((exit_live & al_shl(int64_t{1}, copy_r)) == int64_t{0}))), [&]() { return al_cons(al_list(int64_t{1}, copy_r, cnt), e1b); }, [&]() { return e1b; });
    const auto e3 = al_if(((idx_r >= int64_t{0}) && (!((exit_live & al_shl(int64_t{1}, idx_r)) == int64_t{0}))), [&]() { return al_cons(al_list(int64_t{36}, idx_r, int64_t{3}), al_cons(al_list(int64_t{1}, idx_r, cnt), e2)); }, [&]() { return e2; });
    const auto sc = al_cons(al_list(int64_t{0}, l_sc), xa_append_fast(
      xa_be_x64_avx_retarget_sc(orig_rev, l_sc),
      al_list(al_list(int64_t{0}, l_done))
    ));
    return al_cons(xa_rev_prepend(al_cons(al_list(int64_t{7}, l_done), e3), sc), cm1);
  }
}

/// Build guarded Mode 5 (4-lane parallel stripe 256-bit AVX2, Pure 5P or software-pipelined Hybrid 5H) loop IR.
// local
[[nodiscard]] AlVal xa_be_x64_st_build(auto lh, auto st, auto entry_live, auto exit_live, auto orig_rev, auto cmod) {
  const auto kind = al_nth(int64_t{0}, st);
  const auto cnt = al_nth(int64_t{1}, st);
  const auto lim = al_nth(int64_t{2}, st);
  const auto idx_r = al_nth(int64_t{3}, st);
  const auto copy_r = al_nth(int64_t{4}, st);
  const auto step = al_nth(int64_t{5}, st);
  const auto tgd = al_nth(int64_t{6}, st);
  const auto ns = al_nth(int64_t{7}, st);
  const auto base = al_nth(int64_t{8}, st);
  const auto disp = al_nth(int64_t{9}, st);
  const auto vs = al_nth(int64_t{10}, st);
  const auto mode = al_nth(int64_t{11}, st);
  const auto inv_rm = al_nth(int64_t{12}, st);
  const auto pure_p = al_eq(al_head(mode), al_sym("pure"));
  const auto v_m = xa_be_x64_avx_reg_list_mask(vs, int64_t{0});
  const auto lim_r = [&]() -> AlVal {
    if (al_eq(kind, al_sym("jl-r"))) {
      return lim;
    } else if (al_eq(kind, al_sym("jl-m"))) {
      return al_tail(lim);
    } else {
      return int64_t{-1};
    }
  }();
  const auto ci_m = (al_if((copy_r >= int64_t{0}), [&]() { return al_shl(int64_t{1}, copy_r); }, [&]() { return int64_t{0}; }) | al_if((idx_r >= int64_t{0}), [&]() { return al_shl(int64_t{1}, idx_r); }, [&]() { return int64_t{0}; }));
  const auto core_m = (int64_t{48} | (al_shl(int64_t{1}, base) | (al_shl(int64_t{1}, cnt) | (v_m | (inv_rm | al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_shl(int64_t{1}, lim); }, [&]() { return int64_t{0}; }))))));
  const auto g_cs = xa_be_x64_avx_free_gprs(
    (core_m | (entry_live | (exit_live | ci_m))),
    sexp(
      int64_t{11},
      int64_t{10},
      int64_t{9},
      int64_t{2},
      int64_t{8},
      int64_t{6},
      int64_t{7},
      int64_t{0},
      int64_t{1}
    ),
    nullptr
  );
  const auto v_cs = xa_be_x64_avx_free_gprs(
    (core_m | ((exit_live & (int64_t{65535} ^ ci_m)) | al_if((lim_r >= int64_t{0}), [&]() { return al_shl(int64_t{1}, lim_r); }, [&]() { return int64_t{0}; }))),
    sexp(
      int64_t{0},
      int64_t{2},
      int64_t{9},
      int64_t{10},
      int64_t{11},
      int64_t{8},
      int64_t{6},
      int64_t{7},
      int64_t{1}
    ),
    nullptr
  );
  const auto lim_ok = al_and(
    xa_be_x64_i32_fits((int64_t{4} * step)),
    [&]() -> AlVal {
      return al_or(
        (!(al_eq(kind, al_sym("jl-i")))),
        [&]() -> AlVal {
          return xa_be_x64_i32_fits((lim + step));
        }
      );
    }
  );
  if (al_is_null(g_cs) ||
    al_is_null(v_cs) ||
    ((!al_truthy(pure_p)) && al_is_null(al_tail(v_cs))) ||
    (!al_truthy(lim_ok))) {
    return nullptr;
  } else {
    const auto g_tmp = al_head(g_cs);
    const auto u_idx = al_head(v_cs);
    const auto k_tmp = al_if(al_truthy(pure_p), [&]() { return int64_t{-1}; }, [&]() { return al_head(al_tail(v_cs)); });
    const auto tdag = al_nth(int64_t{1}, mode);
    const auto invs = al_nth(int64_t{2}, mode);
    const auto rtid = al_nth(int64_t{3}, mode);
    const auto nt = al_len(tdag);
    const auto i0 = xa_be_x64_avx_dag_info_loop(
      tdag,
      int64_t{0},
      nt,
      al_i64_vec_make(nt, int64_t{0}),
      al_i64_vec_make(int64_t{1}, int64_t{0}),
      al_list(nullptr, nullptr, nullptr),
      AlMap{}
    );
    const auto u1 = al_vec_set(al_nth(int64_t{0}, i0), rtid, al_fx_add(al_vec_ref(al_nth(int64_t{0}, i0), rtid), int64_t{1}));
    const auto r0 = xa_be_x64_avx_alloc_seq(invs, int64_t{2}, nullptr);
    const auto r1 = xa_be_x64_avx_alloc_map(
      al_map_keys(al_nth(int64_t{5}, i0)),
      al_nth(int64_t{1}, r0),
      AlMap{}
    );
    const auto n0 = al_nth(int64_t{1}, r1);
    const auto oy = al_if(al_truthy(al_nth(int64_t{2}, i0)), [&]() { return n0; }, [&]() { return int64_t{-1}; });
    const auto n1 = al_if(al_truthy(al_nth(int64_t{2}, i0)), [&]() { return al_fx_add(n0, int64_t{1}); }, [&]() { return n0; });
    const auto zy = al_if(al_truthy(al_nth(int64_t{3}, i0)), [&]() { return n1; }, [&]() { return int64_t{-1}; });
    const auto n2 = al_if(al_truthy(al_nth(int64_t{3}, i0)), [&]() { return al_fx_add(n1, int64_t{1}); }, [&]() { return n1; });
    if (n2 > (al_truthy(pure_p) ? int64_t{12} : int64_t{13})) {
      return nullptr;
    } else {
      const auto pins = std::vector<AlVal>{
        al_nth(int64_t{0}, r0),
        al_nth(int64_t{0}, r1),
        oy,
        zy,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
      };
      const auto pipe_ok = al_and(
        (!al_truthy(pure_p)),
        [&]() -> AlVal {
          return al_and(
            (al_fx_add(n2, ((ns == int64_t{2}) ? int64_t{4} : int64_t{3})) <= int64_t{14}),
            [&]() -> AlVal {
              return al_and(
                xa_be_x64_i32_fits((disp + al_fx_mul(int64_t{32}, ns))),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    if (al_eq(kind, al_sym("jl-m"))) {
                      return true;
                    } else if (al_eq(kind, al_sym("jl-i"))) {
                      return xa_be_x64_i32_fits((lim - step));
                    } else {
                      return al_is_pair(al_tail(al_tail(v_cs)));
                    }
                  }();
                }
              );
            }
          );
        }
      );
      const auto pp0 = [&]() -> AlVal {
        if (al_truthy(pipe_ok)) {
          return xa_be_x64_st_build_pipe(
            lh,
            st,
            exit_live,
            orig_rev,
            cmod,
            g_tmp,
            u_idx,
            k_tmp,
            al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_nth(int64_t{2}, v_cs); }, [&]() { return int64_t{-1}; }),
            pins,
            n2,
            tdag,
            invs,
            rtid,
            u1,
            al_nth(int64_t{4}, mode)
          );
        } else {
          return nullptr;
        }
      }();
      const auto pp = [&]() -> AlVal {
        if ((!al_truthy(pure_p)) && (!al_is_null(pp0))) {
          return xa_be_x64_st_try_avx512(
            lh,
            st,
            exit_live,
            pp0,
            g_tmp,
            u_idx,
            tdag,
            invs,
            rtid,
            u1,
            al_nth(int64_t{2}, i0),
            al_nth(int64_t{3}, i0),
            al_nth(int64_t{4}, mode)
          );
        } else {
          return pp0;
        }
      }();
      if (!al_is_null(pp)) {
        return pp;
      } else {
        const auto ymm_v = al_if(al_truthy(pure_p), [&]() { return n2; }, [&]() { return int64_t{-1}; });
        const auto fys = al_tail(xa_be_x64_avx_free_list(
          al_if(al_truthy(pure_p), [&]() { return al_fx_add(n2, int64_t{1}); }, [&]() { return n2; }),
          nullptr
        ));
        const auto loc0 = [&]() -> AlVal {
          const auto l = al_vec_set(al_i64_vec_make(nt, int64_t{-1}), int64_t{0}, int64_t{0});
          if (al_truthy(pure_p)) {
            return al_vec_set(l, int64_t{1}, ymm_v);
          } else {
            return l;
          }
        }();
        const auto dr = xa_be_x64_avx_emit_v256_loop(
          (al_truthy(pure_p) ? int64_t{2} : int64_t{1}),
          nt,
          tdag,
          nullptr,
          u1,
          al_i64_vec_make(int64_t{1}, int64_t{0}),
          loc0,
          pins,
          nullptr,
          nullptr,
          fys,
          nullptr
        );
        if (al_is_null(dr) ||
          ((!al_truthy(pure_p)) &&
            (al_is_null(al_nth(int64_t{3}, dr)) || al_is_null(al_tail(al_nth(int64_t{3}, dr)))))) {
          return nullptr;
        } else {
          const auto res_y = al_vec_ref(al_nth(int64_t{0}, dr), rtid);
          const auto al = xa_be_x64_avx_alloc_lbls(int64_t{3}, cmod, nullptr);
          const auto ls = al_head(al);
          const auto cm1 = al_tail(al);
          const auto l_vec = al_nth(int64_t{0}, ls);
          const auto l_sc = al_nth(int64_t{1}, ls);
          const auto l_done = al_nth(int64_t{2}, ls);
          const auto p0 = xa_be_x64_st_emit_guards(lh, kind, cnt, lim, step, g_tmp, l_sc);
          const auto p1 = xa_be_x64_avx_emit_v256_masks(
            pins,
            xa_be_x64_avx_emit_consts(
              invs,
              int64_t{0},
              al_at_c<0>(pins),
              al_at_c<1>(pins),
              u_idx,
              p0
            )
          );
          const auto p2 = al_if((!al_truthy(pure_p)), [&]() { return p1; }, [&]() { return al_cons(al_list(int64_t{257}, ymm_v, ymm_v, int64_t{0}, int64_t{1}), al_cons(al_list(int64_t{252}, int64_t{0}, int64_t{0}, int64_t{1}), al_cons(al_list(int64_t{259}, int64_t{1}, al_nth(int64_t{3}, vs)), al_cons(al_list(int64_t{259}, int64_t{0}, al_nth(int64_t{2}, vs)), al_cons(al_list(int64_t{252}, ymm_v, ymm_v, int64_t{0}), al_cons(al_list(int64_t{259}, int64_t{0}, al_nth(int64_t{1}, vs)), al_cons(al_list(int64_t{259}, ymm_v, al_nth(int64_t{0}, vs)), p1))))))); });
          const auto p3 = al_if(al_eq(kind, al_sym("jl-m")), [&]() { return al_cons(al_list(int64_t{2}, lim_r, int64_t{5}, al_head(lim)), p2); }, [&]() { return p2; });
          const auto p4 = al_if(al_truthy(tgd), [&]() { return al_cons(al_list(int64_t{36}, u_idx, int64_t{3}), al_cons(al_list(int64_t{1}, u_idx, cnt), p3)); }, [&]() { return al_cons(al_list(int64_t{1}, u_idx, cnt), p3); });
          const auto b0 = al_cons(al_list(int64_t{0}, l_vec), al_cons(sexp(int64_t{191}), p4));
          const auto b1 = [&]() -> AlVal {
            if (al_truthy(pure_p)) {
              return xa_be_x64_st_emit_pure(base, u_idx, disp, ns, al_nth(int64_t{4}, dr), res_y, ymm_v, b0);
            } else {
              return xa_be_x64_st_emit_hyb(
                base,
                u_idx,
                disp,
                ns,
                al_nth(int64_t{4}, dr),
                res_y,
                al_head(al_nth(int64_t{3}, dr)),
                al_head(al_tail(al_nth(int64_t{3}, dr))),
                k_tmp,
                vs,
                al_nth(int64_t{4}, mode),
                b0
              );
            }
          }();
          const auto b2 = al_cons(al_list(int64_t{5}, "l", l_vec), al_cons(al_if(al_eq(kind, al_sym("jl-i")), [&]() { return al_list(int64_t{10}, cnt, lim); }, [&]() { return al_list(int64_t{22}, cnt, lim_r); }), al_cons(al_list(int64_t{11}, cnt, step), al_cons(al_list(int64_t{11}, u_idx, al_fx_mul(int64_t{32}, ns)), b1))));
          const auto e0 = al_if((!al_truthy(pure_p)), [&]() { return b2; }, [&]() { return al_cons(al_list(int64_t{260}, al_nth(int64_t{3}, vs), int64_t{1}), al_cons(al_list(int64_t{255}, int64_t{1}, int64_t{0}, int64_t{238}), al_cons(al_list(int64_t{260}, al_nth(int64_t{2}, vs), int64_t{0}), al_cons(al_list(int64_t{260}, al_nth(int64_t{1}, vs), int64_t{1}), al_cons(al_list(int64_t{255}, int64_t{1}, ymm_v, int64_t{238}), al_cons(al_list(int64_t{260}, al_nth(int64_t{0}, vs), ymm_v), al_cons(al_list(int64_t{258}, int64_t{0}, ymm_v, int64_t{1}), b2))))))); });
          const auto e1 = al_cons(sexp(int64_t{105}), e0);
          const auto e2 = al_if(((copy_r >= int64_t{0}) && (!((exit_live & al_shl(int64_t{1}, copy_r)) == int64_t{0}))), [&]() { return al_cons(al_list(int64_t{1}, copy_r, cnt), e1); }, [&]() { return e1; });
          const auto e3 = al_if(((idx_r >= int64_t{0}) && (!((exit_live & al_shl(int64_t{1}, idx_r)) == int64_t{0}))), [&]() { return al_cons(al_list(int64_t{36}, idx_r, int64_t{3}), al_cons(al_list(int64_t{1}, idx_r, cnt), e2)); }, [&]() { return e2; });
          const auto sc = al_cons(al_list(int64_t{0}, l_sc), xa_append_fast(
            xa_be_x64_avx_retarget_sc(orig_rev, l_sc),
            al_list(al_list(int64_t{0}, l_done))
          ));
          return al_cons(xa_rev_prepend(al_cons(al_list(int64_t{7}, l_done), e3), sc), cm1);
        }
      }
    }
  }
}

/// Walk IR `xs`, rewriting eligible single-block counted loops (up to `budget` loops per function).
// local
[[nodiscard]] AlVal xa_be_x64_avx_rewrite_ir(auto xs, auto ir_all, auto prev_lbl_p, auto blks, auto nb, auto lbl_to_bid, auto live_in_m, auto ret_mask, int64_t raw_hi, auto cmod, int64_t budget, auto chg, auto acc) {
  if (al_is_null(xs)) {
    return al_list(al_reverse(acc), cmod, chg);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if ((op == int64_t{0}) &&
      (budget > int64_t{0}) &&
      (!al_truthy(prev_lbl_p)) &&
      al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins))) &&
      (!(al_is_pair(r1) && (al_head(al_head(r1)) == int64_t{0})))) {
      const auto lh = al_nth(int64_t{1}, ins);
      const auto col = xa_be_x64_avx_collect_loop(r1, lh, int64_t{0}, nullptr);
      const auto bid = al_if(al_is_null(col), [&]() { return nullptr; }, [&]() { return al_get(lbl_to_bid, lh); });
      if (al_is_null(col) || al_is_null(bid)) {
        return xa_be_x64_avx_rewrite_ir(
          r1,
          ir_all,
          true,
          blks,
          nb,
          lbl_to_bid,
          live_in_m,
          ret_mask,
          raw_hi,
          cmod,
          budget,
          chg,
          al_cons(ins, acc)
        );
      } else {
        const auto orig_rev = al_head(col);
        const auto after_jcc = al_tail(col);
        const auto blk = al_vec_ref(blks, bid);
        const auto nxt_b = al_fx_add(bid, int64_t{1});
        const auto ft_raw = al_if((al_truthy(al_at_c<3>(blk)) && (nxt_b < nb)), [&]() { return xa_be_x64_lv_get(live_in_m, nxt_b); }, [&]() { return nullptr; });
        const auto ft_live = al_if(al_is_null(ft_raw), [&]() { return int64_t{0}; }, [&]() { return ft_raw; });
        const auto ent_raw = xa_be_x64_lv_get(live_in_m, bid);
        const auto entry_live = al_if(al_is_null(ent_raw), [&]() { return int64_t{131071}; }, [&]() { return ent_raw; });
        const auto exit_live = xa_be_x64_avx_exit_live(
          al_at_c<2>(blk),
          al_fx_sub(xa_list_len(al_at_c<2>(blk)), xa_list_len(orig_rev)),
          ft_live,
          al_head(orig_rev),
          lbl_to_bid,
          live_in_m,
          ret_mask
        );
        const auto latch = al_if((exit_live < int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_be_x64_avx_match_latch(al_tail(orig_rev), al_head(orig_rev)); });
        const auto plan = al_if(al_is_null(latch), [&]() { return nullptr; }, [&]() { return xa_be_x64_avx_analyze(latch, exit_live); });
        const auto built = [&]() -> AlVal {
          if (!al_is_null(plan)) {
            return xa_be_x64_avx_build_loop(lh, latch, plan, orig_rev, entry_live, exit_live, cmod);
          } else if (exit_live < int64_t{0}) {
            return nullptr;
          } else {
            const auto rc = xa_be_x64_lf_count_refs(ir_all, lh, int64_t{0});
            const auto lf = xa_be_x64_lf_analyze(orig_rev, acc, entry_live, exit_live, rc);
            if (!al_is_null(lf)) {
              return xa_be_x64_lf_build(lh, lf, entry_live, exit_live, orig_rev, cmod);
            } else {
              const auto st = xa_be_x64_st_analyze_x(
                orig_rev,
                after_jcc,
                acc,
                entry_live,
                exit_live,
                rc,
                ir_all,
                lh,
                raw_hi
              );
              if (al_is_null(st)) {
                return nullptr;
              } else {
                return xa_be_x64_st_build(lh, st, entry_live, exit_live, orig_rev, cmod);
              }
            }
          }
        }();
        if (al_is_null(built)) {
          return xa_be_x64_avx_rewrite_ir(
            r1,
            ir_all,
            true,
            blks,
            nb,
            lbl_to_bid,
            live_in_m,
            ret_mask,
            raw_hi,
            cmod,
            budget,
            chg,
            al_cons(ins, acc)
          );
        } else {
          return xa_be_x64_avx_rewrite_ir(
            after_jcc,
            ir_all,
            nullptr,
            blks,
            nb,
            lbl_to_bid,
            live_in_m,
            ret_mask,
            raw_hi,
            al_tail(built),
            al_fx_sub(budget, int64_t{1}),
            true,
            xa_rev_prepend(al_head(built), acc)
          );
        }
      }
    } else {
      return xa_be_x64_avx_rewrite_ir(
        r1,
        ir_all,
        (op == int64_t{0}),
        blks,
        nb,
        lbl_to_bid,
        live_in_m,
        ret_mask,
        raw_hi,
        cmod,
        budget,
        chg,
        al_cons(ins, acc)
      );
    }
  }
}

/// General-purpose x86-64 Hybrid Scalar + 256-bit AVX2 counted-loop auto-vectorizer over `(cons ir cmod)`.
/// Vectorizes pure 64-bit integer affine-IV, load-prep+fold, and 4-lane stripe loops behind `rt_has_avx2_fma`.
[[nodiscard]] AlVal xa_be_x64_avx2_vec_wrap(auto pair, auto air_fn, auto fr) {
  const auto ir = al_head(pair);
  const auto cmod = al_tail(pair);
  if (!(al_truthy(xa_be_x64_avx_fn_ok_p(ir, air_fn, fr, cmod)))) {
    return pair;
  } else {
    const auto ref_m = xa_be_x64_collect_ref_lbls(ir, AlMap{});
    const auto mv_ret_p = (xa_be_x64_ret_gpr_count(xa_air_fn_rets(air_fn), int64_t{0}) >= int64_t{2});
    const auto sp = xa_be_x64_lv_split(
      ir,
      ref_m,
      nullptr,
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      mv_ret_p,
      nullptr,
      {}
    );
    const auto blks_raw = al_nth(int64_t{0}, sp);
    const auto lbl_to_bid = al_nth(int64_t{1}, sp);
    const auto ret_mask = (al_truthy(al_nth(int64_t{2}, sp)) ? int64_t{61759} : int64_t{61497});
    if (al_is_null(blks_raw)) {
      return pair;
    } else {
      const auto blks = xa_be_x64_lv_prep_blks(blks_raw, lbl_to_bid, nullptr, ret_mask, nullptr);
      const auto nb = al_len(blks);
      const auto live_in_m = xa_be_x64_lv_solve(blks, nb);
      const auto rhi0 = [&]() -> AlVal {
        if (al_is_null(fr) ||
          al_truthy(xa_be_x64_fr_frameless_p(fr)) ||
          (!al_is_null(xa_be_x64_fr_prof_fid(fr))) ||
          (xa_be_x64_fr_alloca_base(fr) < int64_t{0})) {
          return int64_t{0};
        } else {
          return al_fx_sub(int64_t{0}, al_fx_add(xa_be_x64_fr_top_used(fr), al_fx_mul(int64_t{8}, xa_list_len(xa_be_x64_fr_saved_raw_offs(fr)))));
        }
      }();
      const auto rhi = [&]() -> AlVal {
        if ((rhi0 < int64_t{0}) &&
          al_truthy([&]() -> AlVal {
            const auto ok = xa_be_x64_lr_fn_ok(ir, rhi0, int64_t{-1000000000}, true);
            return al_and((!al_is_null(ok)), [&]() -> AlVal { return al_tail(ok); });
          }())) {
          return rhi0;
        } else {
          return int64_t{0};
        }
      }();
      if (al_is_null(live_in_m)) {
        return pair;
      } else {
        const auto rw = xa_be_x64_avx_rewrite_ir(
          ir,
          ir,
          nullptr,
          blks,
          nb,
          lbl_to_bid,
          live_in_m,
          ret_mask,
          rhi,
          cmod,
          int64_t{4},
          nullptr,
          nullptr
        );
        if (al_truthy(al_nth(int64_t{2}, rw))) {
          return al_cons(al_nth(int64_t{0}, rw), al_nth(int64_t{1}, rw));
        } else {
          return pair;
        }
      }
    }
  }
}

