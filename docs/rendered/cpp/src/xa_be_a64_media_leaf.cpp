// [Alien pure view (cpp) | 66 fns, 0 structs | 0 effectful]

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
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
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

/// Encode a 3-register ARMv8 instruction word `(base | rm<<16 | rn<<5 | rd)` as `(raw-u32 w)`.
// local
[[nodiscard]] AlVal xa_r4a_r3(auto base, auto rd, auto rn, auto rm) {
  return al_list(
    al_sym("raw-u32"),
    (base | (al_shl(rm, int64_t{16}) | (al_shl(rn, int64_t{5}) | rd)))
  );
}

/// Encode a 2-register ARMv8 instruction word `(base | rn<<5 | rd)` as `(raw-u32 w)`.
// local
[[nodiscard]] AlVal xa_r4a_r2(auto base, auto rd, auto rn) {
  return al_list(al_sym("raw-u32"), (base | (al_shl(rn, int64_t{5}) | rd)));
}

/// Emit one NEON 16B/iter byte-op loop onto reversed accumulator `acc` (x1=dst, x2=a, x3=b, x4=cnt16).
// local
[[nodiscard]] AlVal xa_r4a_byte_op_arm(auto acc, auto lhead, auto ins, auto ldone) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("lbl"), lhead), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(xa_r4a_r2(int64_t{1019282432}, int64_t{0}, int64_t{2}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(xa_r4a_r2(int64_t{1019282432}, int64_t{1}, int64_t{3}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(ins, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(xa_r4a_r2(int64_t{1015088128}, int64_t{0}, int64_t{1}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("sub-i"), int64_t{4}, int64_t{4}, int64_t{16}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("cbnz"), int64_t{4}, lhead), _x_th_7);
  return al_cons(al_list(al_sym("b"), ldone), _x_th_8);
}

/// Emit `rt_r4_byte_op_hw(x0=op, x1=dst, x2=a, x3=b, x4=cnt16, x5=mode) -> x0=0`.
// local
[[nodiscard]] AlVal xa_r4a_byte_op_ir(auto lbl) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr4b_0"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{1}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr4b_1"), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{2}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr4b_2"), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{3}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr4b_3"), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{4}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr4b_4"), _x_th_10);
    return al_cons(sexp(al_sym("b"), ".Lr4b_5"), _x_th_11);
  }();
  const auto a1 = xa_r4a_byte_op_arm(
    a0,
    ".Lr4b_0",
    sexp(al_sym("v-add"), al_sym("b16"), int64_t{0}, int64_t{0}, int64_t{1}),
    ".Lr4b_done"
  );
  const auto a2 = xa_r4a_byte_op_arm(
    a1,
    ".Lr4b_1",
    sexp(al_sym("v-sub"), al_sym("b16"), int64_t{0}, int64_t{0}, int64_t{1}),
    ".Lr4b_done"
  );
  const auto a3 = xa_r4a_byte_op_arm(
    a2,
    ".Lr4b_2",
    xa_r4a_r3(int64_t{1847591936}, int64_t{0}, int64_t{0}, int64_t{1}),
    ".Lr4b_done"
  );
  const auto a4 = xa_r4a_byte_op_arm(
    a3,
    ".Lr4b_3",
    xa_r4a_r3(int64_t{1847620608}, int64_t{0}, int64_t{0}, int64_t{1}),
    ".Lr4b_done"
  );
  const auto a5 = xa_r4a_byte_op_arm(
    a4,
    ".Lr4b_4",
    xa_r4a_r3(int64_t{1847618560}, int64_t{0}, int64_t{0}, int64_t{1}),
    ".Lr4b_done"
  );
  const auto a6 = xa_r4a_byte_op_arm(
    a5,
    ".Lr4b_5",
    xa_r4a_r3(int64_t{1847616512}, int64_t{0}, int64_t{0}, int64_t{1}),
    ".Lr4b_done"
  );
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a6;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("lbl"), ".Lr4b_done"), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_3);
    return al_cons(sexp(al_sym("ret")), _x_th_4);
  }());
}

/// Emit `rt_r4_swizzle4_hw(x0=dst, x1=src, x2=perm, x3=cnt_px4, x4=mode) -> x0=0`.
/// Builds 16B TBL index mask (`[sp..sp+15]`) and OR-0xff mask (`[sp+16..sp+31]`), then runs NEON 4 px/iter.
// local
[[nodiscard]] AlVal xa_r4a_swizzle4_ir(auto lbl) {
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("add-i"), int64_t{17}, int64_t{31}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("movz"), int64_t{5}, int64_t{0}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("lbl"), ".Lr4sw_m"), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{5}, int64_t{0}, int64_t{1}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{6}, int64_t{6}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{6}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("lsrv"), int64_t{8}, int64_t{2}, int64_t{7}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("ubfm"), int64_t{8}, int64_t{8}, int64_t{0}, int64_t{2}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("ubfm"), int64_t{9}, int64_t{5}, int64_t{2}, int64_t{63}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("ubfm"), int64_t{9}, int64_t{9}, int64_t{62}, int64_t{61}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("cmp-i"), int64_t{8}, int64_t{4}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr4sw_c"), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("add-r"), int64_t{8}, int64_t{8}, int64_t{9}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("add-r"), int64_t{10}, int64_t{17}, int64_t{5}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("str-b"), int64_t{8}, int64_t{10}, int64_t{0}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("str-b"), int64_t{31}, int64_t{10}, int64_t{16}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("b"), ".Lr4sw_n"), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("lbl"), ".Lr4sw_c"), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("movz"), int64_t{11}, int64_t{255}, int64_t{0}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("add-r"), int64_t{10}, int64_t{17}, int64_t{5}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("str-b"), int64_t{11}, int64_t{10}, int64_t{0}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("cmp-i"), int64_t{8}, int64_t{5}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr4sw_ff"), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("str-b"), int64_t{31}, int64_t{10}, int64_t{16}), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("b"), ".Lr4sw_n"), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("lbl"), ".Lr4sw_ff"), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("str-b"), int64_t{11}, int64_t{10}, int64_t{16}), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("lbl"), ".Lr4sw_n"), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("add-i"), int64_t{5}, int64_t{5}, int64_t{1}), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{16}), _x_th_31);
    [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr4sw_m"), _x_th_32);
    [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("ldr-q"), int64_t{1}, int64_t{31}, int64_t{0}), _x_th_33);
    [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("ldr-q"), int64_t{2}, int64_t{31}, int64_t{16}), _x_th_34);
    [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("lbl"), ".Lr4sw_lp"), _x_th_35);
    [[maybe_unused]] const auto _x_th_37 = al_cons(xa_r4a_r2(int64_t{1019282432}, int64_t{0}, int64_t{1}), _x_th_36);
    [[maybe_unused]] const auto _x_th_38 = al_cons(xa_r4a_r3(int64_t{1308622848}, int64_t{0}, int64_t{0}, int64_t{1}), _x_th_37);
    [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("v-orr"), al_sym("b16"), int64_t{0}, int64_t{0}, int64_t{2}), _x_th_38);
    [[maybe_unused]] const auto _x_th_40 = al_cons(xa_r4a_r2(int64_t{1015088128}, int64_t{0}, int64_t{0}), _x_th_39);
    [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("sub-i"), int64_t{3}, int64_t{3}, int64_t{4}), _x_th_40);
    [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("cbnz"), int64_t{3}, ".Lr4sw_lp"), _x_th_41);
    [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}), _x_th_42);
    [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_43);
    [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_44);
    return al_cons(sexp(al_sym("ret")), _x_th_45);
  }());
}

/// Emit `rt_r4_deinterleave_hw(x0=dst, x1=dstr, x2=src, x3=ch, x4=cnt16, x5=mode) -> x0=0`.
/// Native ARMv8 NEON `ld2`/`ld3`/`ld4` 16 pixels/iter.
// local
[[nodiscard]] AlVal xa_r4a_deinterleave_ir(auto lbl) {
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("add-r"), int64_t{6}, int64_t{0}, int64_t{1}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{6}, int64_t{1}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("add-r"), int64_t{8}, int64_t{7}, int64_t{1}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("cmp-i"), int64_t{3}, int64_t{2}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr4d_2"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("cmp-i"), int64_t{3}, int64_t{3}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr4d_3"), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("lbl"), ".Lr4d_4"), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(xa_r4a_r2(int64_t{1289682944}, int64_t{0}, int64_t{2}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(xa_r4a_r2(int64_t{1015088128}, int64_t{0}, int64_t{0}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(xa_r4a_r2(int64_t{1015088128}, int64_t{1}, int64_t{6}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(xa_r4a_r2(int64_t{1015088128}, int64_t{2}, int64_t{7}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(xa_r4a_r2(int64_t{1015088128}, int64_t{3}, int64_t{8}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("sub-i"), int64_t{4}, int64_t{4}, int64_t{16}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("cbnz"), int64_t{4}, ".Lr4d_4"), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("b"), ".Lr4d_ok"), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("lbl"), ".Lr4d_2"), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(xa_r4a_r2(int64_t{1289715712}, int64_t{0}, int64_t{2}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(xa_r4a_r2(int64_t{1015088128}, int64_t{0}, int64_t{0}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(xa_r4a_r2(int64_t{1015088128}, int64_t{1}, int64_t{6}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("sub-i"), int64_t{4}, int64_t{4}, int64_t{16}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("cbnz"), int64_t{4}, ".Lr4d_2"), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("b"), ".Lr4d_ok"), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("lbl"), ".Lr4d_3"), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(xa_r4a_r2(int64_t{1289699328}, int64_t{0}, int64_t{2}), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(xa_r4a_r2(int64_t{1015088128}, int64_t{0}, int64_t{0}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(xa_r4a_r2(int64_t{1015088128}, int64_t{1}, int64_t{6}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(xa_r4a_r2(int64_t{1015088128}, int64_t{2}, int64_t{7}), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("sub-i"), int64_t{4}, int64_t{4}, int64_t{16}), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("cbnz"), int64_t{4}, ".Lr4d_3"), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("lbl"), ".Lr4d_ok"), _x_th_31);
    [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_32);
    [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_33);
    return al_cons(sexp(al_sym("ret")), _x_th_34);
  }());
}

/// Emit `rt_r4_interleave_hw(x0=dst, x1=src, x2=sstr, x3=ch, x4=cnt16, x5=mode) -> x0=0`.
/// Native ARMv8 NEON `st2`/`st3`/`st4` 16 pixels/iter.
// local
[[nodiscard]] AlVal xa_r4a_interleave_ir(auto lbl) {
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("add-r"), int64_t{6}, int64_t{1}, int64_t{2}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{6}, int64_t{2}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("add-r"), int64_t{8}, int64_t{7}, int64_t{2}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("cmp-i"), int64_t{3}, int64_t{2}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr4i_2"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("cmp-i"), int64_t{3}, int64_t{3}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr4i_3"), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("lbl"), ".Lr4i_4"), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(xa_r4a_r2(int64_t{1019282432}, int64_t{0}, int64_t{1}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(xa_r4a_r2(int64_t{1019282432}, int64_t{1}, int64_t{6}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(xa_r4a_r2(int64_t{1019282432}, int64_t{2}, int64_t{7}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(xa_r4a_r2(int64_t{1019282432}, int64_t{3}, int64_t{8}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(xa_r4a_r2(int64_t{1285488640}, int64_t{0}, int64_t{0}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("sub-i"), int64_t{4}, int64_t{4}, int64_t{16}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("cbnz"), int64_t{4}, ".Lr4i_4"), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("b"), ".Lr4i_ok"), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("lbl"), ".Lr4i_2"), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(xa_r4a_r2(int64_t{1019282432}, int64_t{0}, int64_t{1}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(xa_r4a_r2(int64_t{1019282432}, int64_t{1}, int64_t{6}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(xa_r4a_r2(int64_t{1285521408}, int64_t{0}, int64_t{0}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("sub-i"), int64_t{4}, int64_t{4}, int64_t{16}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("cbnz"), int64_t{4}, ".Lr4i_2"), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("b"), ".Lr4i_ok"), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("lbl"), ".Lr4i_3"), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(xa_r4a_r2(int64_t{1019282432}, int64_t{0}, int64_t{1}), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(xa_r4a_r2(int64_t{1019282432}, int64_t{1}, int64_t{6}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(xa_r4a_r2(int64_t{1019282432}, int64_t{2}, int64_t{7}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(xa_r4a_r2(int64_t{1285505024}, int64_t{0}, int64_t{0}), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("sub-i"), int64_t{4}, int64_t{4}, int64_t{16}), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("cbnz"), int64_t{4}, ".Lr4i_3"), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("lbl"), ".Lr4i_ok"), _x_th_31);
    [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_32);
    [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_33);
    return al_cons(sexp(al_sym("ret")), _x_th_34);
  }());
}

/// Emit NEON lane-loader for `rt_r4_macc_u8_hw`: loads 16 u8s from `[x9]` with stride `x10` into `v16`.
// local
[[nodiscard]] AlVal xa_r4a_macc_load(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("cmp-i"), int64_t{10}, int64_t{1}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr4m_s1"), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{10}, int64_t{4}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("cbz"), int64_t{11}, ".Lr4m_sm4"), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{10}, int64_t{2}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("cbz"), int64_t{11}, ".Lr4m_sm2"), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("cmp-i"), int64_t{10}, int64_t{0}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr4m_s0"), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("cmp-i"), int64_t{10}, int64_t{2}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr4m_s2"), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("cmp-i"), int64_t{10}, int64_t{3}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr4m_s3"), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(xa_r4a_r2(int64_t{1289682944}, int64_t{16}, int64_t{9}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("b"), ".Lr4m_ld"), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("lbl"), ".Lr4m_s1"), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(xa_r4a_r2(int64_t{1019282432}, int64_t{16}, int64_t{9}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("b"), ".Lr4m_ld"), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("lbl"), ".Lr4m_sm4"), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(xa_r4a_r2(int64_t{1019282432}, int64_t{16}, int64_t{9}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(xa_r4a_r3(int64_t{1308622848}, int64_t{16}, int64_t{16}, int64_t{7}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("b"), ".Lr4m_ld"), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("lbl"), ".Lr4m_sm2"), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(xa_r4a_r2(int64_t{4232086528LL}, int64_t{16}, int64_t{9}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(xa_r4a_r3(int64_t{1308637184}, int64_t{16}, int64_t{16}, int64_t{16}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("b"), ".Lr4m_ld"), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("lbl"), ".Lr4m_s0"), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("ldr-b"), int64_t{11}, int64_t{9}, int64_t{0}), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(xa_r4a_r2(int64_t{1308691456}, int64_t{16}, int64_t{11}), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("b"), ".Lr4m_ld"), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("lbl"), ".Lr4m_s2"), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(xa_r4a_r2(int64_t{1289715712}, int64_t{16}, int64_t{9}), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("b"), ".Lr4m_ld"), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("lbl"), ".Lr4m_s3"), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(xa_r4a_r2(int64_t{1289699328}, int64_t{16}, int64_t{9}), _x_th_34);
  return al_cons(sexp(al_sym("lbl"), ".Lr4m_ld"), _x_th_35);
}

/// Emit `rt_r4_macc_u8_hw(x0=dst, x1=ptrs, x2=spec, x3=cnt16, x4=mode) -> x0=0`.
/// Unified 32-bit NEON `mla.4s` handling all |c_k| <= 65535 and all st_k in {0,1,2,3,4,-2,-4} at 16 B/iter.
// local
[[nodiscard]] AlVal xa_r4a_macc_u8_ir(auto lbl) {
  const auto a0 = xa_be_a64_emit_imm64_onto(
    int64_t{6},
    int64_t{1012760212052510728LL},
    xa_be_a64_emit_imm64_onto(
      int64_t{5},
      int64_t{434038829347897344LL},
      al_cons(sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}), al_list(al_list(al_sym("lbl"), lbl)))
    )
  );
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a0;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("add-i"), int64_t{17}, int64_t{31}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("str-x"), int64_t{5}, int64_t{31}, int64_t{32}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("str-x"), int64_t{6}, int64_t{31}, int64_t{40}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("ldr-q"), int64_t{7}, int64_t{31}, int64_t{32}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ldr-x"), int64_t{5}, int64_t{1}, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("str-x"), int64_t{5}, int64_t{31}, int64_t{0}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("ldr-x"), int64_t{5}, int64_t{1}, int64_t{8}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("str-x"), int64_t{5}, int64_t{31}, int64_t{8}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("ldr-x"), int64_t{5}, int64_t{1}, int64_t{16}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("str-x"), int64_t{5}, int64_t{31}, int64_t{16}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("ldr-x"), int64_t{5}, int64_t{1}, int64_t{24}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("str-x"), int64_t{5}, int64_t{31}, int64_t{24}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("ldr-x"), int64_t{5}, int64_t{2}, int64_t{80}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(xa_r4a_r2(int64_t{1308888064}, int64_t{5}, int64_t{5}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("ldr-x"), int64_t{6}, int64_t{2}, int64_t{88}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("sub-r"), int64_t{6}, int64_t{31}, int64_t{6}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(xa_r4a_r2(int64_t{1308888064}, int64_t{6}, int64_t{6}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("ldr-x"), int64_t{12}, int64_t{2}, int64_t{0}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("lbl"), ".Lr4m_out"), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("v-mov"), int64_t{0}, int64_t{5}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("v-mov"), int64_t{1}, int64_t{5}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("v-mov"), int64_t{2}, int64_t{5}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("v-mov"), int64_t{3}, int64_t{5}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("movz"), int64_t{8}, int64_t{0}, int64_t{0}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("lbl"), ".Lr4m_in"), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("ubfm"), int64_t{13}, int64_t{8}, int64_t{61}, int64_t{60}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("add-r"), int64_t{14}, int64_t{17}, int64_t{13}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("ldr-x"), int64_t{9}, int64_t{14}, int64_t{0}), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("add-r"), int64_t{15}, int64_t{2}, int64_t{13}), _x_th_29);
    return al_cons(sexp(al_sym("ldr-x"), int64_t{10}, int64_t{15}, int64_t{48}), _x_th_30);
  }();
  const auto a2 = xa_r4a_macc_load(a1);
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a2;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("str-x"), int64_t{9}, int64_t{14}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("ldr-x"), int64_t{11}, int64_t{15}, int64_t{16}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(xa_r4a_r2(int64_t{1308888064}, int64_t{4}, int64_t{11}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(xa_r4a_r2(int64_t{789095424}, int64_t{21}, int64_t{16}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(xa_r4a_r2(int64_t{1862837248}, int64_t{22}, int64_t{16}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(xa_r4a_r2(int64_t{789619712}, int64_t{17}, int64_t{21}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("v-mla"), al_sym("s4"), int64_t{0}, int64_t{17}, int64_t{4}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(xa_r4a_r2(int64_t{1863361536}, int64_t{18}, int64_t{21}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("v-mla"), al_sym("s4"), int64_t{1}, int64_t{18}, int64_t{4}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(xa_r4a_r2(int64_t{789619712}, int64_t{19}, int64_t{22}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("v-mla"), al_sym("s4"), int64_t{2}, int64_t{19}, int64_t{4}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(xa_r4a_r2(int64_t{1863361536}, int64_t{20}, int64_t{22}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("v-mla"), al_sym("s4"), int64_t{3}, int64_t{20}, int64_t{4}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("add-i"), int64_t{8}, int64_t{8}, int64_t{1}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("cmp-r"), int64_t{8}, int64_t{12}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr4m_in"), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(xa_r4a_r3(int64_t{1319126016}, int64_t{0}, int64_t{0}, int64_t{6}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(xa_r4a_r3(int64_t{1319126016}, int64_t{1}, int64_t{1}, int64_t{6}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(xa_r4a_r3(int64_t{1319126016}, int64_t{2}, int64_t{2}, int64_t{6}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(xa_r4a_r3(int64_t{1319126016}, int64_t{3}, int64_t{3}, int64_t{6}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(xa_r4a_r2(int64_t{241256448}, int64_t{0}, int64_t{0}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(xa_r4a_r2(int64_t{1314998272}, int64_t{0}, int64_t{1}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(xa_r4a_r2(int64_t{241256448}, int64_t{2}, int64_t{2}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(xa_r4a_r2(int64_t{1314998272}, int64_t{2}, int64_t{3}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(xa_r4a_r2(int64_t{773924864}, int64_t{0}, int64_t{0}), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(xa_r4a_r2(int64_t{1847666688}, int64_t{0}, int64_t{2}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(xa_r4a_r2(int64_t{1015088128}, int64_t{0}, int64_t{0}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("sub-i"), int64_t{3}, int64_t{3}, int64_t{16}), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("cbnz"), int64_t{3}, ".Lr4m_out"), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{48}), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_31);
    [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_32);
    return al_cons(sexp(al_sym("ret")), _x_th_33);
  }());
}

/// Emit `rt_r4_resample_h_hw(x0=dst16, x1=src, x2=tidx, x3=tw, x4=toff, x5=params) -> x0=0`.
/// NEON ch==4 horizontal resampler with exact 64-bit `smlal`/`smlal2` accumulators + deterministic clamp_i32.
// local
[[nodiscard]] AlVal xa_r4a_resample_h_ir(auto lbl) {
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("add-i"), int64_t{17}, int64_t{31}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("ldr-x"), int64_t{6}, int64_t{5}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("ldr-x"), int64_t{7}, int64_t{5}, int64_t{16}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ldr-x"), int64_t{8}, int64_t{5}, int64_t{24}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("ldr-x"), int64_t{9}, int64_t{5}, int64_t{32}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("movz"), int64_t{10}, int64_t{0}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("lbl"), ".Lr4rh_d"), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("cmp-r"), int64_t{10}, int64_t{6}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr4rh_ok"), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("ubfm"), int64_t{11}, int64_t{10}, int64_t{61}, int64_t{60}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("add-r"), int64_t{11}, int64_t{4}, int64_t{11}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("ldr-x"), int64_t{12}, int64_t{11}, int64_t{0}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("ldr-x"), int64_t{13}, int64_t{11}, int64_t{8}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("v-movi0"), int64_t{0}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("v-movi0"), int64_t{1}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("lbl"), ".Lr4rh_t"), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("cmp-r"), int64_t{12}, int64_t{13}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr4rh_fin"), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("ubfm"), int64_t{14}, int64_t{12}, int64_t{61}, int64_t{60}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("add-r"), int64_t{15}, int64_t{2}, int64_t{14}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("ldr-x"), int64_t{15}, int64_t{15}, int64_t{0}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("ubfm"), int64_t{15}, int64_t{15}, int64_t{62}, int64_t{61}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("add-r"), int64_t{15}, int64_t{1}, int64_t{15}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(xa_r4a_r2(int64_t{3175088128LL}, int64_t{2}, int64_t{15}), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(xa_r4a_r2(int64_t{789095424}, int64_t{2}, int64_t{2}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(xa_r4a_r2(int64_t{789619712}, int64_t{2}, int64_t{2}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("add-r"), int64_t{15}, int64_t{3}, int64_t{14}), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("ldr-x"), int64_t{15}, int64_t{15}, int64_t{0}), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(xa_r4a_r2(int64_t{1308888064}, int64_t{3}, int64_t{15}), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = al_cons(xa_r4a_r3(int64_t{245399552}, int64_t{0}, int64_t{2}, int64_t{3}), _x_th_31);
    [[maybe_unused]] const auto _x_th_33 = al_cons(xa_r4a_r3(int64_t{1319141376}, int64_t{1}, int64_t{2}, int64_t{3}), _x_th_32);
    [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("add-i"), int64_t{12}, int64_t{12}, int64_t{1}), _x_th_33);
    [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("b"), ".Lr4rh_t"), _x_th_34);
    [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("lbl"), ".Lr4rh_fin"), _x_th_35);
    [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("str-q"), int64_t{0}, int64_t{31}, int64_t{0}), _x_th_36);
    [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("str-q"), int64_t{1}, int64_t{31}, int64_t{16}), _x_th_37);
    [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("movz"), int64_t{12}, int64_t{0}, int64_t{0}), _x_th_38);
    [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("lbl"), ".Lr4rh_c"), _x_th_39);
    [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("ubfm"), int64_t{14}, int64_t{12}, int64_t{61}, int64_t{60}), _x_th_40);
    [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("add-r"), int64_t{14}, int64_t{17}, int64_t{14}), _x_th_41);
    [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("ldr-x"), int64_t{15}, int64_t{14}, int64_t{0}), _x_th_42);
    [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("cbnz"), int64_t{7}, ".Lr4rh_div"), _x_th_43);
    [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("add-r"), int64_t{15}, int64_t{15}, int64_t{8}), _x_th_44);
    [[maybe_unused]] const auto _x_th_46 = al_cons(sexp(al_sym("asrv"), int64_t{15}, int64_t{15}, int64_t{9}), _x_th_45);
    [[maybe_unused]] const auto _x_th_47 = al_cons(sexp(al_sym("b"), ".Lr4rh_cl"), _x_th_46);
    [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("lbl"), ".Lr4rh_div"), _x_th_47);
    [[maybe_unused]] const auto _x_th_49 = al_cons(sexp(al_sym("ubfm"), int64_t{15}, int64_t{15}, int64_t{56}, int64_t{55}), _x_th_48);
    [[maybe_unused]] const auto _x_th_50 = al_cons(sexp(al_sym("add-r"), int64_t{15}, int64_t{15}, int64_t{8}), _x_th_49);
    [[maybe_unused]] const auto _x_th_51 = al_cons(sexp(al_sym("udiv"), int64_t{15}, int64_t{15}, int64_t{9}), _x_th_50);
    [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("lbl"), ".Lr4rh_cl"), _x_th_51);
    [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("movn"), int64_t{16}, int64_t{0}, int64_t{0}), _x_th_52);
    [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("ubfm"), int64_t{16}, int64_t{16}, int64_t{33}, int64_t{32}), _x_th_53);
    [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("cmp-r"), int64_t{15}, int64_t{16}), _x_th_54);
    [[maybe_unused]] const auto _x_th_56 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr4rh_hi"), _x_th_55);
    [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("mov-rr"), int64_t{15}, int64_t{16}), _x_th_56);
    [[maybe_unused]] const auto _x_th_58 = al_cons(sexp(al_sym("lbl"), ".Lr4rh_hi"), _x_th_57);
    [[maybe_unused]] const auto _x_th_59 = al_cons(sexp(al_sym("movz"), int64_t{16}, int64_t{32767}, int64_t{1}), _x_th_58);
    [[maybe_unused]] const auto _x_th_60 = al_cons(sexp(al_sym("movk"), int64_t{16}, int64_t{65535}, int64_t{0}), _x_th_59);
    [[maybe_unused]] const auto _x_th_61 = al_cons(sexp(al_sym("cmp-r"), int64_t{15}, int64_t{16}), _x_th_60);
    [[maybe_unused]] const auto _x_th_62 = al_cons(sexp(al_sym("bcond"), "le", ".Lr4rh_st"), _x_th_61);
    [[maybe_unused]] const auto _x_th_63 = al_cons(sexp(al_sym("mov-rr"), int64_t{15}, int64_t{16}), _x_th_62);
    [[maybe_unused]] const auto _x_th_64 = al_cons(sexp(al_sym("lbl"), ".Lr4rh_st"), _x_th_63);
    [[maybe_unused]] const auto _x_th_65 = al_cons(sexp(al_sym("ubfm"), int64_t{14}, int64_t{10}, int64_t{62}, int64_t{61}), _x_th_64);
    [[maybe_unused]] const auto _x_th_66 = al_cons(sexp(al_sym("add-r"), int64_t{14}, int64_t{14}, int64_t{12}), _x_th_65);
    [[maybe_unused]] const auto _x_th_67 = al_cons(sexp(al_sym("ubfm"), int64_t{14}, int64_t{14}, int64_t{62}, int64_t{61}), _x_th_66);
    [[maybe_unused]] const auto _x_th_68 = al_cons(sexp(al_sym("add-r"), int64_t{14}, int64_t{0}, int64_t{14}), _x_th_67);
    [[maybe_unused]] const auto _x_th_69 = al_cons(sexp(al_sym("str-w"), int64_t{15}, int64_t{14}, int64_t{0}), _x_th_68);
    [[maybe_unused]] const auto _x_th_70 = al_cons(sexp(al_sym("add-i"), int64_t{12}, int64_t{12}, int64_t{1}), _x_th_69);
    [[maybe_unused]] const auto _x_th_71 = al_cons(sexp(al_sym("cmp-i"), int64_t{12}, int64_t{4}), _x_th_70);
    [[maybe_unused]] const auto _x_th_72 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr4rh_c"), _x_th_71);
    [[maybe_unused]] const auto _x_th_73 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{1}), _x_th_72);
    [[maybe_unused]] const auto _x_th_74 = al_cons(sexp(al_sym("b"), ".Lr4rh_d"), _x_th_73);
    [[maybe_unused]] const auto _x_th_75 = al_cons(sexp(al_sym("lbl"), ".Lr4rh_ok"), _x_th_74);
    [[maybe_unused]] const auto _x_th_76 = al_cons(sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}), _x_th_75);
    [[maybe_unused]] const auto _x_th_77 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_76);
    [[maybe_unused]] const auto _x_th_78 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_77);
    return al_cons(sexp(al_sym("ret")), _x_th_78);
  }());
}

/// Emit `rt_r4_resample_v16_hw(x0=dst, x1=hbuf, x2=hstr, x3=tidx, x4=tw, x5=desc) -> x0=0`.
/// NEON vertical resampler with exact 64-bit `smlal`/`smlal2` accumulators for all i32 hbuf values.
// local
[[nodiscard]] AlVal xa_r4a_resample_v16_ir(auto lbl) {
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("add-i"), int64_t{17}, int64_t{31}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("ldr-x"), int64_t{6}, int64_t{5}, int64_t{8}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("ldr-x"), int64_t{7}, int64_t{5}, int64_t{32}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ldr-x"), int64_t{8}, int64_t{5}, int64_t{40}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("ldr-x"), int64_t{9}, int64_t{5}, int64_t{48}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("ldr-x"), int64_t{10}, int64_t{5}, int64_t{56}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("movz"), int64_t{11}, int64_t{0}, int64_t{0}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("lbl"), ".Lr4rv_k"), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("cmp-r"), int64_t{11}, int64_t{6}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr4rv_ok"), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("ldr-x"), int64_t{12}, int64_t{5}, int64_t{16}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("ldr-x"), int64_t{13}, int64_t{5}, int64_t{24}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("v-movi0"), int64_t{0}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("v-movi0"), int64_t{1}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("lbl"), ".Lr4rv_t"), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("cmp-r"), int64_t{12}, int64_t{13}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr4rv_fin"), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("ubfm"), int64_t{14}, int64_t{12}, int64_t{61}, int64_t{60}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("add-r"), int64_t{15}, int64_t{3}, int64_t{14}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("ldr-x"), int64_t{15}, int64_t{15}, int64_t{0}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("sub-r"), int64_t{15}, int64_t{15}, int64_t{7}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("mul"), int64_t{15}, int64_t{15}, int64_t{2}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("add-r"), int64_t{15}, int64_t{15}, int64_t{11}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("ubfm"), int64_t{15}, int64_t{15}, int64_t{62}, int64_t{61}), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("add-r"), int64_t{15}, int64_t{1}, int64_t{15}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("ldr-q"), int64_t{2}, int64_t{15}, int64_t{0}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("add-r"), int64_t{15}, int64_t{4}, int64_t{14}), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("ldr-x"), int64_t{15}, int64_t{15}, int64_t{0}), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(xa_r4a_r2(int64_t{1308888064}, int64_t{3}, int64_t{15}), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = al_cons(xa_r4a_r3(int64_t{245399552}, int64_t{0}, int64_t{2}, int64_t{3}), _x_th_31);
    [[maybe_unused]] const auto _x_th_33 = al_cons(xa_r4a_r3(int64_t{1319141376}, int64_t{1}, int64_t{2}, int64_t{3}), _x_th_32);
    [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("add-i"), int64_t{12}, int64_t{12}, int64_t{1}), _x_th_33);
    [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("b"), ".Lr4rv_t"), _x_th_34);
    [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("lbl"), ".Lr4rv_fin"), _x_th_35);
    [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("str-q"), int64_t{0}, int64_t{31}, int64_t{0}), _x_th_36);
    [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("str-q"), int64_t{1}, int64_t{31}, int64_t{16}), _x_th_37);
    [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("movz"), int64_t{12}, int64_t{0}, int64_t{0}), _x_th_38);
    [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("lbl"), ".Lr4rv_c"), _x_th_39);
    [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("ubfm"), int64_t{14}, int64_t{12}, int64_t{61}, int64_t{60}), _x_th_40);
    [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("add-r"), int64_t{14}, int64_t{17}, int64_t{14}), _x_th_41);
    [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("ldr-x"), int64_t{15}, int64_t{14}, int64_t{0}), _x_th_42);
    [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("add-r"), int64_t{15}, int64_t{15}, int64_t{9}), _x_th_43);
    [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("cbnz"), int64_t{8}, ".Lr4rv_div"), _x_th_44);
    [[maybe_unused]] const auto _x_th_46 = al_cons(sexp(al_sym("asrv"), int64_t{15}, int64_t{15}, int64_t{10}), _x_th_45);
    [[maybe_unused]] const auto _x_th_47 = al_cons(sexp(al_sym("b"), ".Lr4rv_cl"), _x_th_46);
    [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("lbl"), ".Lr4rv_div"), _x_th_47);
    [[maybe_unused]] const auto _x_th_49 = al_cons(sexp(al_sym("cmp-i"), int64_t{15}, int64_t{0}), _x_th_48);
    [[maybe_unused]] const auto _x_th_50 = al_cons(sexp(al_sym("bcond"), "gt", ".Lr4rv_dp"), _x_th_49);
    [[maybe_unused]] const auto _x_th_51 = al_cons(sexp(al_sym("movz"), int64_t{15}, int64_t{0}, int64_t{0}), _x_th_50);
    [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("b"), ".Lr4rv_cl"), _x_th_51);
    [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("lbl"), ".Lr4rv_dp"), _x_th_52);
    [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("udiv"), int64_t{15}, int64_t{15}, int64_t{10}), _x_th_53);
    [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("lbl"), ".Lr4rv_cl"), _x_th_54);
    [[maybe_unused]] const auto _x_th_56 = al_cons(sexp(al_sym("cmp-i"), int64_t{15}, int64_t{0}), _x_th_55);
    [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr4rv_hi"), _x_th_56);
    [[maybe_unused]] const auto _x_th_58 = al_cons(sexp(al_sym("movz"), int64_t{15}, int64_t{0}, int64_t{0}), _x_th_57);
    [[maybe_unused]] const auto _x_th_59 = al_cons(sexp(al_sym("lbl"), ".Lr4rv_hi"), _x_th_58);
    [[maybe_unused]] const auto _x_th_60 = al_cons(sexp(al_sym("cmp-i"), int64_t{15}, int64_t{255}), _x_th_59);
    [[maybe_unused]] const auto _x_th_61 = al_cons(sexp(al_sym("bcond"), "le", ".Lr4rv_st"), _x_th_60);
    [[maybe_unused]] const auto _x_th_62 = al_cons(sexp(al_sym("movz"), int64_t{15}, int64_t{255}, int64_t{0}), _x_th_61);
    [[maybe_unused]] const auto _x_th_63 = al_cons(sexp(al_sym("lbl"), ".Lr4rv_st"), _x_th_62);
    [[maybe_unused]] const auto _x_th_64 = al_cons(sexp(al_sym("add-r"), int64_t{14}, int64_t{11}, int64_t{12}), _x_th_63);
    [[maybe_unused]] const auto _x_th_65 = al_cons(sexp(al_sym("add-r"), int64_t{14}, int64_t{0}, int64_t{14}), _x_th_64);
    [[maybe_unused]] const auto _x_th_66 = al_cons(sexp(al_sym("str-b"), int64_t{15}, int64_t{14}, int64_t{0}), _x_th_65);
    [[maybe_unused]] const auto _x_th_67 = al_cons(sexp(al_sym("add-i"), int64_t{12}, int64_t{12}, int64_t{1}), _x_th_66);
    [[maybe_unused]] const auto _x_th_68 = al_cons(sexp(al_sym("cmp-i"), int64_t{12}, int64_t{4}), _x_th_67);
    [[maybe_unused]] const auto _x_th_69 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr4rv_c"), _x_th_68);
    [[maybe_unused]] const auto _x_th_70 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{11}, int64_t{4}), _x_th_69);
    [[maybe_unused]] const auto _x_th_71 = al_cons(sexp(al_sym("b"), ".Lr4rv_k"), _x_th_70);
    [[maybe_unused]] const auto _x_th_72 = al_cons(sexp(al_sym("lbl"), ".Lr4rv_ok"), _x_th_71);
    [[maybe_unused]] const auto _x_th_73 = al_cons(sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}), _x_th_72);
    [[maybe_unused]] const auto _x_th_74 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_73);
    [[maybe_unused]] const auto _x_th_75 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_74);
    return al_cons(sexp(al_sym("ret")), _x_th_75);
  }());
}

/// Dispatch R4 hand-assembled AArch64 NEON `a64-media-hw` routines by name (returns nil if not an R4 leaf).
[[nodiscard]] AlVal xa_a64_r4_media_leaf_ir(auto fname, auto lbl) {
  if (al_equal(fname, "rt_r4_byte_op_hw")) {
    return xa_r4a_byte_op_ir(lbl);
  } else if (al_equal(fname, "rt_r4_swizzle4_hw")) {
    return xa_r4a_swizzle4_ir(lbl);
  } else if (al_equal(fname, "rt_r4_deinterleave_hw")) {
    return xa_r4a_deinterleave_ir(lbl);
  } else if (al_equal(fname, "rt_r4_interleave_hw")) {
    return xa_r4a_interleave_ir(lbl);
  } else if (al_equal(fname, "rt_r4_macc_u8_hw")) {
    return xa_r4a_macc_u8_ir(lbl);
  } else if (al_equal(fname, "rt_r4_resample_h_hw")) {
    return xa_r4a_resample_h_ir(lbl);
  } else if (al_equal(fname, "rt_r4_resample_v16_hw")) {
    return xa_r4a_resample_v16_ir(lbl);
  } else {
    return xa_a64_r5_media_leaf_ir(fname, lbl);
  }
}

/// Swap an ARMv8 relational condition code for operand-reversed `cmp b, a` (`nil` for non-relational `mi`/`pl`/`vs`/`vc`).
[[nodiscard]] AlVal xa_be_a64_swap_rel_cc(auto cc) {
  if (al_equal(cc, "eq") || al_equal(cc, "e")) {
    return "eq";
  } else if (al_equal(cc, "ne")) {
    return "ne";
  } else if (al_equal(cc, "lt") || al_equal(cc, "l")) {
    return "gt";
  } else if (al_equal(cc, "gt") || al_equal(cc, "g")) {
    return "lt";
  } else if (al_equal(cc, "le")) {
    return "ge";
  } else if (al_equal(cc, "ge")) {
    return "le";
  } else if (al_equal(cc, "lo") || al_equal(cc, "cc") || al_equal(cc, "b")) {
    return "hi";
  } else if (al_equal(cc, "hi") || al_equal(cc, "a")) {
    return "lo";
  } else if (al_equal(cc, "ls") || al_equal(cc, "be")) {
    return "hs";
  } else if (al_equal(cc, "hs") || al_equal(cc, "cs") || al_equal(cc, "ae")) {
    return "ls";
  } else {
    return nullptr;
  }
}

/// Fold `(ubfm/sbfm d rn ...) + (cmp-r d other) + <single rel-CC consumer>` -> `(cmp-r-{lsl|lsr|asr} other rn k) + <swapped consumer>`.
[[nodiscard]] AlVal xa_be_a64_pp_fold_shift_cmp_l(auto ins, auto i1, auto tail, auto lbl_m, auto lin_m, auto flag_m, auto call_use_m, auto single_ret_p, auto raw_mv_p) {
  if (al_is_null(tail) || al_is_null(flag_m) || (!(al_eq(al_head(i1), al_sym("cmp-r"))))) {
    return nullptr;
  } else {
    const auto d = al_nth(int64_t{1}, ins);
    const auto rn = al_nth(int64_t{2}, ins);
    const auto sk = xa_be_a64_peep_shift_kind(ins);
    if (al_is_null(sk) ||
      (!(d < int64_t{31})) ||
      (!(rn < int64_t{31})) ||
      (!(al_equal(al_nth(int64_t{1}, i1), d))) ||
      al_equal(al_nth(int64_t{2}, i1), d) ||
      (!(al_nth(int64_t{2}, i1) < int64_t{31}))) {
      return nullptr;
    } else {
      const auto other = al_nth(int64_t{2}, i1);
      const auto i2 = al_head(tail);
      const auto tail2 = al_tail(tail);
      const auto op2 = al_head(i2);
      const auto cop = [&]() -> AlVal {
        const auto xar_case_k = al_head(sk);
        if (al_equal(xar_case_k, al_sym("lsl"))) {
          return al_sym("cmp-r-lsl");
        } else if (al_equal(xar_case_k, al_sym("lsr"))) {
          return al_sym("cmp-r-lsr");
        } else {
          return al_sym("cmp-r-asr");
        }
      }();
      const auto ncmp = al_list(cop, other, rn, al_tail(sk));
      if (al_eq(op2, al_sym("bcond"))) {
        const auto scc = xa_be_a64_swap_rel_cc(al_nth(int64_t{1}, i2));
        const auto tgt = al_nth(int64_t{2}, i2);
        if ((!al_is_null(scc)) &&
          al_truthy(xa_be_a64_peep_flags_dead_both_p(tail2, tgt, flag_m)) &&
          al_truthy(xa_be_a64_pp_dead_at_lbl_p(d, tgt, lbl_m, lin_m)) &&
          al_truthy(xa_be_a64_pp_dead_after_p(
            d,
            tail2,
            lbl_m,
            lin_m,
            call_use_m,
            single_ret_p,
            single_ret_p,
            raw_mv_p,
            int64_t{32}
          ))) {
          return al_cons(al_list(ncmp, al_list(al_sym("bcond"), scc, tgt)), tail2);
        } else {
          return nullptr;
        }
      } else if (al_eq(op2, al_sym("cset"))) {
        const auto scc = xa_be_a64_swap_rel_cc(al_nth(int64_t{2}, i2));
        if ((!al_is_null(scc)) &&
          al_truthy(xa_be_a64_peep_flags_dead_next_p(tail2, flag_m, int64_t{16})) &&
          (al_equal(al_nth(int64_t{1}, i2), d) ||
            al_truthy(xa_be_a64_pp_dead_after_p(
              d,
              tail2,
              lbl_m,
              lin_m,
              call_use_m,
              single_ret_p,
              single_ret_p,
              raw_mv_p,
              int64_t{32}
            )))) {
          return al_cons(al_list(ncmp, al_list(al_sym("cset"), al_nth(int64_t{1}, i2), scc)), tail2);
        } else {
          return nullptr;
        }
      } else if (al_eq(op2, al_sym("csel")) ||
        al_eq(op2, al_sym("csinc")) ||
        al_eq(op2, al_sym("csinv")) ||
        al_eq(op2, al_sym("csneg")) ||
        al_eq(op2, al_sym("fcsel-d"))) {
        const auto scc = xa_be_a64_swap_rel_cc(al_nth(int64_t{4}, i2));
        const auto is_fp = al_eq(op2, al_sym("fcsel-d"));
        const auto reads_d = ((!al_truthy(is_fp)) &&
          (al_equal(al_nth(int64_t{2}, i2), d) || al_equal(al_nth(int64_t{3}, i2), d)));
        if ((!al_is_null(scc)) &&
          (!al_truthy(reads_d)) &&
          al_truthy(xa_be_a64_peep_flags_dead_next_p(tail2, flag_m, int64_t{16})) &&
          (((!al_truthy(is_fp)) && al_equal(al_nth(int64_t{1}, i2), d)) ||
            al_truthy(xa_be_a64_pp_dead_after_p(
              d,
              tail2,
              lbl_m,
              lin_m,
              call_use_m,
              single_ret_p,
              single_ret_p,
              raw_mv_p,
              int64_t{32}
            )))) {
          return al_cons(al_list(
            ncmp,
            al_list(
              op2,
              al_nth(int64_t{1}, i2),
              al_nth(int64_t{2}, i2),
              al_nth(int64_t{3}, i2),
              scc
            )
          ), tail2);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// True when `mid` is a pure non-flag, non-store, non-branch op safe to hoist across `(shift/mul d r1 [r2])`.
// local
[[nodiscard]] AlVal xa_be_a64_pp_g1_sink_mid_p(auto mid, auto d, auto r1, auto r2) {
  const auto op = al_head(mid);
  return al_and(
    [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx"))) {
        return true;
      } else {
        return nullptr;
      }
    }(),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto ud = xa_be_a64_peep_live_ud(mid, int64_t{0}, int64_t{0}, nullptr);
        if (ud == int64_t{536870911}) {
          return nullptr;
        } else {
          const auto u = (ud & int64_t{536870911});
          const auto df = al_shr(ud, int64_t{29});
          return (((u & al_shl(int64_t{1}, d)) == int64_t{0}) &&
            ((df & al_shl(int64_t{1}, d)) == int64_t{0}) &&
            ((df & al_shl(int64_t{1}, r1)) == int64_t{0}) &&
            ((r2 < int64_t{0}) || ((df & al_shl(int64_t{1}, r2)) == int64_t{0})));
        }
      }();
    }
  );
}

/// Fold `(mul d ma mb)` + `(add-r/sub-r ...)` into 1-insn `(madd/msub ...)` when `d` is overwritten or dead.
[[nodiscard]] AlVal xa_be_a64_pp_fold_mul_one(auto ins, auto i1, auto tail, auto lbl_m, auto lin_m, auto call_use_m, auto single_ret_p, auto raw_mv_p) {
  if (!(al_eq(al_head(ins), al_sym("mul")) &&
    (al_eq(al_head(i1), al_sym("add-r")) || al_eq(al_head(i1), al_sym("sub-r"))) &&
    (al_nth(int64_t{1}, ins) < int64_t{31}) &&
    (al_nth(int64_t{2}, ins) < int64_t{31}) &&
    (al_nth(int64_t{3}, ins) < int64_t{31}) &&
    (al_nth(int64_t{1}, i1) < int64_t{31}) &&
    (al_nth(int64_t{2}, i1) < int64_t{31}) &&
    (al_nth(int64_t{3}, i1) < int64_t{31}) &&
    (al_equal(al_nth(int64_t{1}, i1), al_nth(int64_t{1}, ins)) ||
      al_truthy(xa_be_a64_pp_dead_after_p(
        al_nth(int64_t{1}, ins),
        tail,
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        single_ret_p,
        raw_mv_p,
        int64_t{32}
      ))))) {
    return nullptr;
  } else {
    const auto d = al_nth(int64_t{1}, ins);
    const auto ma = al_nth(int64_t{2}, ins);
    const auto mb = al_nth(int64_t{3}, ins);
    const auto dst = al_nth(int64_t{1}, i1);
    const auto x = al_nth(int64_t{2}, i1);
    const auto y = al_nth(int64_t{3}, i1);
    if (al_eq(al_head(i1), al_sym("add-r")) && (x == d) && (!(y == d))) {
      return al_cons(al_list(al_sym("madd"), dst, ma, mb, y), tail);
    } else if (al_eq(al_head(i1), al_sym("add-r")) && (y == d) && (!(x == d))) {
      return al_cons(al_list(al_sym("madd"), dst, ma, mb, x), tail);
    } else if (al_eq(al_head(i1), al_sym("sub-r")) && (y == d) && (!(x == d))) {
      return al_cons(al_list(al_sym("msub"), dst, ma, mb, x), tail);
    } else {
      return nullptr;
    }
  }
}

/// Fold `(mov-rr r s)` into register-offset load OR store `(ldr/str-r* rt rn rm sb)` when `r` is overwritten or dead.
[[nodiscard]] AlVal xa_be_a64_pp_fold_mov_memrx(auto r, auto s, auto i1, auto tail, auto lbl_m, auto lin_m, auto call_use_m, auto single_ret_p, auto raw_mv_p) {
  const auto op1 = al_head(i1);
  if (al_truthy([&]() -> AlVal {
    const auto xar_case_k = op1;
    if (al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx"))) {
      return true;
    } else {
      return nullptr;
    }
  }())) {
    const auto rt = al_nth(int64_t{1}, i1);
    const auto rn = al_nth(int64_t{2}, i1);
    const auto rm = al_nth(int64_t{3}, i1);
    const auto sb = al_nth(int64_t{4}, i1);
    if (((rn == r) || (rm == r)) &&
      ((rt == r) ||
        al_truthy(xa_be_a64_pp_dead_after_p(
          r,
          tail,
          lbl_m,
          lin_m,
          call_use_m,
          single_ret_p,
          single_ret_p,
          raw_mv_p,
          int64_t{32}
        )))) {
      return al_cons(al_list(
        op1,
        rt,
        al_if((rn == r), [&]() { return s; }, [&]() { return rn; }),
        al_if((rm == r), [&]() { return s; }, [&]() { return rm; }),
        sb
      ), tail);
    } else {
      return nullptr;
    }
  } else if (al_truthy([&]() -> AlVal {
    const auto xar_case_k = op1;
    if (al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb"))) {
      return true;
    } else {
      return nullptr;
    }
  }())) {
    const auto rt = al_nth(int64_t{1}, i1);
    const auto rn = al_nth(int64_t{2}, i1);
    const auto rm = al_nth(int64_t{3}, i1);
    const auto sb = al_nth(int64_t{4}, i1);
    if (((rt == r) || (rn == r) || (rm == r)) &&
      al_truthy(xa_be_a64_pp_dead_after_p(
        r,
        tail,
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        single_ret_p,
        raw_mv_p,
        int64_t{32}
      ))) {
      return al_cons(al_list(
        op1,
        al_if((rt == r), [&]() { return s; }, [&]() { return rt; }),
        al_if((rn == r), [&]() { return s; }, [&]() { return rn; }),
        al_if((rm == r), [&]() { return s; }, [&]() { return rm; }),
        sb
      ), tail);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Single-instruction Wave-2 extensions for `xa-be-a64-pp-ext-rule`: single-bit `and-bm + cbz/cbnz -> tbz/tbnz`,
/// all-width `movz 0 + str* -> str* xzr/wzr`, and `movz 0 + cmp-r/eor-bm`.
[[nodiscard]] AlVal xa_be_a64_pp_ext_rule_w2(auto ins, auto i1, auto tail, auto lbl_m, auto lin_m, auto call_use_m, auto single_ret_p, auto raw_mv_p) {
  const auto op = al_head(ins);
  const auto op1 = al_head(i1);
  if (al_eq(op, al_sym("and-bm")) &&
    al_equal(al_nth(int64_t{4}, ins), int64_t{0}) &&
    (al_nth(int64_t{1}, ins) < int64_t{31}) &&
    (al_nth(int64_t{2}, ins) < int64_t{31}) &&
    (al_eq(op1, al_sym("cbz")) || al_eq(op1, al_sym("cbnz"))) &&
    al_equal(al_nth(int64_t{1}, i1), al_nth(int64_t{1}, ins)) &&
    al_truthy(xa_be_a64_pp_dead_at_lbl_p(
      al_nth(int64_t{1}, ins),
      al_nth(int64_t{2}, i1),
      lbl_m,
      lin_m
    )) &&
    al_truthy(xa_be_a64_pp_dead_after_p(
      al_nth(int64_t{1}, ins),
      tail,
      lbl_m,
      lin_m,
      call_use_m,
      single_ret_p,
      single_ret_p,
      raw_mv_p,
      int64_t{32}
    ))) {
    const auto bit = (al_fx_sub(int64_t{64}, al_nth(int64_t{3}, ins)) & int64_t{63});
    return al_cons(al_list(
      (al_eq(op1, al_sym("cbnz")) ? al_sym("tbnz") : al_sym("tbz")),
      al_nth(int64_t{2}, ins),
      bit,
      al_nth(int64_t{2}, i1)
    ), tail);
  } else if (al_eq(op, al_sym("movz")) &&
    al_equal(al_nth(int64_t{2}, ins), int64_t{0}) &&
    al_equal(al_nth(int64_t{3}, ins), int64_t{0}) &&
    (al_nth(int64_t{1}, ins) < int64_t{29}) &&
    al_truthy([&]() -> AlVal {
      const auto xar_case_k = op1;
      if (al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b"))) {
        return true;
      } else {
        return nullptr;
      }
    }()) &&
    al_equal(al_nth(int64_t{1}, i1), al_nth(int64_t{1}, ins)) &&
    (!(al_equal(al_nth(int64_t{2}, i1), al_nth(int64_t{1}, ins)))) &&
    al_truthy(xa_be_a64_pp_dead_after_p(
      al_nth(int64_t{1}, ins),
      tail,
      lbl_m,
      lin_m,
      call_use_m,
      single_ret_p,
      single_ret_p,
      raw_mv_p,
      int64_t{32}
    ))) {
    return al_cons(al_list(op1, int64_t{31}, al_nth(int64_t{2}, i1), al_nth(int64_t{3}, i1)), tail);
  } else if (al_eq(op, al_sym("movz")) &&
    al_equal(al_nth(int64_t{2}, ins), int64_t{0}) &&
    al_equal(al_nth(int64_t{3}, ins), int64_t{0}) &&
    (al_nth(int64_t{1}, ins) < int64_t{29}) &&
    al_truthy([&]() -> AlVal {
      const auto xar_case_k = op1;
      if (al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb"))) {
        return true;
      } else {
        return nullptr;
      }
    }()) &&
    al_equal(al_nth(int64_t{1}, i1), al_nth(int64_t{1}, ins)) &&
    (!(al_equal(al_nth(int64_t{2}, i1), al_nth(int64_t{1}, ins)))) &&
    (!(al_equal(al_nth(int64_t{3}, i1), al_nth(int64_t{1}, ins)))) &&
    al_truthy(xa_be_a64_pp_dead_after_p(
      al_nth(int64_t{1}, ins),
      tail,
      lbl_m,
      lin_m,
      call_use_m,
      single_ret_p,
      single_ret_p,
      raw_mv_p,
      int64_t{32}
    ))) {
    return al_cons(al_list(
      op1,
      int64_t{31},
      al_nth(int64_t{2}, i1),
      al_nth(int64_t{3}, i1),
      al_nth(int64_t{4}, i1)
    ), tail);
  } else if (al_eq(op, al_sym("movz")) &&
    al_equal(al_nth(int64_t{2}, ins), int64_t{0}) &&
    al_equal(al_nth(int64_t{3}, ins), int64_t{0}) &&
    (al_nth(int64_t{1}, ins) < int64_t{29}) &&
    al_eq(op1, al_sym("cmp-r")) &&
    al_equal(al_nth(int64_t{2}, i1), al_nth(int64_t{1}, ins)) &&
    (!(al_equal(al_nth(int64_t{1}, i1), al_nth(int64_t{1}, ins)))) &&
    (al_nth(int64_t{1}, i1) < int64_t{31}) &&
    al_truthy(xa_be_a64_pp_dead_after_p(
      al_nth(int64_t{1}, ins),
      tail,
      lbl_m,
      lin_m,
      call_use_m,
      single_ret_p,
      single_ret_p,
      raw_mv_p,
      int64_t{32}
    ))) {
    return al_cons(al_list(al_sym("cmp-i"), al_nth(int64_t{1}, i1), int64_t{0}), tail);
  } else if (al_eq(op, al_sym("movz")) &&
    al_equal(al_nth(int64_t{2}, ins), int64_t{0}) &&
    al_equal(al_nth(int64_t{3}, ins), int64_t{0}) &&
    (al_nth(int64_t{1}, ins) < int64_t{29}) &&
    (al_eq(op1, al_sym("eor-bm")) || al_eq(op1, al_sym("eor-bm0"))) &&
    al_equal(al_nth(int64_t{2}, i1), al_nth(int64_t{1}, ins)) &&
    (al_nth(int64_t{1}, i1) < int64_t{29}) &&
    (al_equal(al_nth(int64_t{1}, i1), al_nth(int64_t{1}, ins)) ||
      al_truthy(xa_be_a64_pp_dead_after_p(
        al_nth(int64_t{1}, ins),
        tail,
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        single_ret_p,
        raw_mv_p,
        int64_t{32}
      )))) {
    return al_cons(al_list(
      (al_eq(op1, al_sym("eor-bm")) ? al_sym("orr-bm") : al_sym("orr-bm0")),
      al_nth(int64_t{1}, i1),
      int64_t{31},
      al_nth(int64_t{3}, i1),
      al_nth(int64_t{4}, i1)
    ), tail);
  } else {
    return nullptr;
  }
}

/// Fold `(cset c cc); <0..2 flag-preserving ops not touching c>; (add-r dst a b)` (where a or b == c) -> `<ops>; (csinc dst other other (inv cc))`.
// local
[[nodiscard]] AlVal xa_be_a64_pp_fold_cset_add(auto c, auto cc, auto xs, auto mids, auto rem, auto lbl_m, auto lin_m, auto call_use_m, auto single_ret_p, auto raw_mv_p) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto i0 = al_head(xs);
    const auto tail = al_tail(xs);
    if (al_eq(al_head(i0), al_sym("add-r")) &&
      (al_nth(int64_t{1}, i0) < int64_t{31}) &&
      (al_nth(int64_t{2}, i0) < int64_t{31}) &&
      (al_nth(int64_t{3}, i0) < int64_t{31}) &&
      ((al_nth(int64_t{2}, i0) == c) || (al_nth(int64_t{3}, i0) == c))) {
      const auto dst = al_nth(int64_t{1}, i0);
      const auto a = al_nth(int64_t{2}, i0);
      const auto b = al_nth(int64_t{3}, i0);
      const auto other = [&]() -> AlVal {
        if ((b == c) && (!(a == c))) {
          return a;
        } else if ((a == c) && (!(b == c))) {
          return b;
        } else {
          return int64_t{-1};
        }
      }();
      if ((other >= int64_t{0}) &&
        ((dst == c) ||
          al_truthy(xa_be_a64_pp_dead_after_p(
            c,
            tail,
            lbl_m,
            lin_m,
            call_use_m,
            single_ret_p,
            single_ret_p,
            raw_mv_p,
            int64_t{32}
          )))) {
        return al_cons(xa_append_fast(
          al_reverse(mids),
          al_list(al_list(al_sym("csinc"), dst, other, other, xa_be_a64_invert_cc(cc)))
        ), tail);
      } else {
        return nullptr;
      }
    } else if ((rem > int64_t{0}) && al_truthy(xa_be_a64_pp_g1_sink_mid_p(i0, c, c, int64_t{-1}))) {
      return xa_be_a64_pp_fold_cset_add(
        c,
        cc,
        tail,
        al_cons(i0, mids),
        al_fx_sub(rem, int64_t{1}),
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        raw_mv_p
      );
    } else {
      return nullptr;
    }
  }
}

/// Multi-instruction Wave-2 post-peephole fusions: left-operand shifted `cmp`, gap-1 `shift/mul/mov-rr`, and `cset..add -> csinc`.
/// Returns `(out-xs . tail)` (strictly shorter than consumed input) or nil.
[[nodiscard]] AlVal xa_be_a64_pp_ext_multi(auto ins, auto r1, auto lbl_m, auto lin_m, auto flag_m, auto call_use_m, auto single_ret_p, auto raw_mv_p) {
  if (al_is_null(r1)) {
    return nullptr;
  } else {
    const auto op = al_head(ins);
    const auto i1 = al_head(r1);
    const auto tail = al_tail(r1);
    if (al_eq(op, al_sym("cset")) &&
      (al_nth(int64_t{1}, ins) < int64_t{29}) &&
      (xa_be_a64_cc_code(al_nth(int64_t{2}, ins)) < int64_t{14})) {
      return xa_be_a64_pp_fold_cset_add(
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        r1,
        nullptr,
        int64_t{2},
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        raw_mv_p
      );
    } else if (al_eq(op, al_sym("ubfm")) || al_eq(op, al_sym("sbfm"))) {
      const auto cl = xa_be_a64_pp_fold_shift_cmp_l(
        ins,
        i1,
        tail,
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p
      );
      if (!al_is_null(cl)) {
        return cl;
      } else if (al_is_pair(tail) &&
        (al_nth(int64_t{1}, ins) < int64_t{29}) &&
        (al_nth(int64_t{2}, ins) < int64_t{29}) &&
        (!al_is_null(xa_be_a64_peep_shift_kind(ins))) &&
        al_truthy(xa_be_a64_pp_g1_sink_mid_p(
          i1,
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          int64_t{-1}
        ))) {
        const auto f1 = xa_be_a64_pp_fold_shift_pub(
          ins,
          al_head(tail),
          al_tail(tail),
          lbl_m,
          lin_m,
          call_use_m,
          single_ret_p,
          raw_mv_p
        );
        if (!al_is_null(f1)) {
          return al_cons(al_list(i1, al_head(f1)), al_tail(f1));
        } else {
          const auto f2 = xa_be_a64_pp_fold_shift_cmp_l(
            ins,
            al_head(tail),
            al_tail(tail),
            lbl_m,
            lin_m,
            flag_m,
            call_use_m,
            single_ret_p,
            raw_mv_p
          );
          if (!al_is_null(f2)) {
            return al_cons(al_cons(i1, al_head(f2)), al_tail(f2));
          } else {
            return nullptr;
          }
        }
      } else {
        return nullptr;
      }
    } else if (al_eq(op, al_sym("mul")) &&
      al_is_pair(tail) &&
      (al_nth(int64_t{1}, ins) < int64_t{29}) &&
      (al_nth(int64_t{2}, ins) < int64_t{29}) &&
      (al_nth(int64_t{3}, ins) < int64_t{29}) &&
      al_truthy(xa_be_a64_pp_g1_sink_mid_p(
        i1,
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        al_nth(int64_t{3}, ins)
      ))) {
      const auto fm = xa_be_a64_pp_fold_mul_one(
        ins,
        al_head(tail),
        al_tail(tail),
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        raw_mv_p
      );
      if (!al_is_null(fm)) {
        return al_cons(al_list(i1, al_head(fm)), al_tail(fm));
      } else {
        return nullptr;
      }
    } else if (al_eq(op, al_sym("mov-rr")) &&
      al_is_pair(tail) &&
      (al_nth(int64_t{1}, ins) < int64_t{29}) &&
      (al_nth(int64_t{2}, ins) < int64_t{29}) &&
      (!(al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins))) &&
      al_truthy(xa_be_a64_pp_g1_sink_mid_p(
        i1,
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        int64_t{-1}
      ))) {
      const auto fm = xa_be_a64_pp_fold_mov_memrx(
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        al_head(tail),
        al_tail(tail),
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        raw_mv_p
      );
      if (!al_is_null(fm)) {
        return al_cons(al_list(i1, al_head(fm)), al_tail(fm));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Fast intra-block reverse/duplicate copy cleanup (`mov A, B; mov B, A` -> `mov A, B`, `mov A, A` -> drop).
// local
[[nodiscard]] AlVal xa_be_a64_pp_clean_rev_mov_loop(auto xs, auto prev_d, auto prev_s, auto acc, auto chg) {
  if (al_is_null(xs)) {
    if (al_truthy(chg)) {
      return al_reverse(acc);
    } else {
      return nullptr;
    }
  } else {
    const auto ins = al_head(xs);
    if (al_eq(al_head(ins), al_sym("mov-rr")) &&
      (al_nth(int64_t{1}, ins) < int64_t{31}) &&
      (al_nth(int64_t{2}, ins) < int64_t{31})) {
      const auto d = al_nth(int64_t{1}, ins);
      const auto s = al_nth(int64_t{2}, ins);
      if (d == s) {
        return xa_be_a64_pp_clean_rev_mov_loop(al_tail(xs), prev_d, prev_s, acc, true);
      } else if ((prev_d >= int64_t{0}) &&
        (((d == prev_s) && (s == prev_d)) || ((d == prev_d) && (s == prev_s)))) {
        return xa_be_a64_pp_clean_rev_mov_loop(al_tail(xs), prev_d, prev_s, acc, true);
      } else {
        return xa_be_a64_pp_clean_rev_mov_loop(al_tail(xs), d, s, al_cons(ins, acc), chg);
      }
    } else {
      return xa_be_a64_pp_clean_rev_mov_loop(
        al_tail(xs),
        int64_t{-1},
        int64_t{-1},
        al_cons(ins, acc),
        chg
      );
    }
  }
}

/// Clean trivial redundant/reverse `mov-rr` pairs exposed by frame-reload forwarding (returns `xs` eq-identical if unchanged).
[[nodiscard]] AlVal xa_be_a64_pp_clean_rev_mov(auto xs) {
  const auto r = xa_be_a64_pp_clean_rev_mov_loop(xs, int64_t{-1}, int64_t{-1}, nullptr, nullptr);
  if (al_is_null(r)) {
    return xs;
  } else {
    return r;
  }
}

/// Gap-1 `ldp` load pairing: `(ldr/ldur r0 b o0); mid; (ldr/ldur r2 b o2)` -> `(ldp-off rlo rhi b q); mid`, or nil.
[[nodiscard]] AlVal xa_be_a64_pp_gap1_load(auto xs, auto fp_only, auto safe_min) {
  if (!(al_is_pair(xs) && al_is_pair(al_tail(xs)) && al_is_pair(al_tail(al_tail(xs))))) {
    return nullptr;
  } else {
    const auto i0 = al_nth(int64_t{0}, xs);
    const auto i1 = al_nth(int64_t{1}, xs);
    const auto i2 = al_nth(int64_t{2}, xs);
    const auto tail = al_tail(al_tail(al_tail(xs)));
    const auto m0 = xa_be_a64_peep_mem_info(i0);
    const auto m2 = xa_be_a64_peep_mem_info(i2);
    if (!((!al_is_null(m0)) &&
      (!al_is_null(m2)) &&
      al_eq(al_nth(int64_t{0}, m0), al_sym("x")) &&
      al_eq(al_nth(int64_t{0}, m2), al_sym("x")) &&
      al_truthy(al_nth(int64_t{1}, m0)) &&
      al_truthy(al_nth(int64_t{1}, m2)) &&
      (al_nth(int64_t{3}, m0) == al_nth(int64_t{3}, m2)))) {
      return nullptr;
    } else {
      const auto r0 = al_nth(int64_t{2}, m0);
      const auto r2 = al_nth(int64_t{2}, m2);
      const auto b = al_nth(int64_t{3}, m0);
      const auto o0 = al_nth(int64_t{4}, m0);
      const auto o2 = al_nth(int64_t{4}, m2);
      const auto fwd = (o2 == al_fx_add(o0, int64_t{8}));
      const auto rev = ((!al_truthy(fwd)) && (o0 == al_fx_add(o2, int64_t{8})));
      const auto lo = al_if(al_truthy(fwd), [&]() { return o0; }, [&]() { return o2; });
      const auto ok_al = al_and(
        al_or(fwd, [&]() -> AlVal { return rev; }),
        [&]() -> AlVal {
          return ((lo & int64_t{7}) == int64_t{0});
        }
      );
      const auto q = al_if(al_truthy(ok_al), [&]() { return al_div(lo, int64_t{8}); }, [&]() { return int64_t{999}; });
      const auto mid_ok = al_and(
        ok_al,
        [&]() -> AlVal {
          return al_and(
            (q >= int64_t{-64}),
            [&]() -> AlVal {
              return al_and(
                (q <= int64_t{63}),
                [&]() -> AlVal {
                  return al_and(
                    ((!al_truthy(fp_only)) || (b == int64_t{29})),
                    [&]() -> AlVal {
                      return al_and(
                        (!(r0 == r2)),
                        [&]() -> AlVal {
                          return al_and(
                            (r0 < int64_t{29}),
                            [&]() -> AlVal {
                              return al_and(
                                (r2 < int64_t{29}),
                                [&]() -> AlVal {
                                  return al_and(
                                    (b < int64_t{30}),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (!(b == int64_t{16})),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (!(b == int64_t{17})),
                                            [&]() -> AlVal {
                                              return al_and(
                                                (!(r0 == b)),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    (!(r2 == b)),
                                                    [&]() -> AlVal {
                                                      return al_or(
                                                        xa_be_a64_peep_pure_reg_mid_p(i1),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            (b == int64_t{29}),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                (lo >= safe_min),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    (lo < int64_t{-16}),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        [&]() -> AlVal {
                                                                          const auto xar_case_k = al_head(i1);
                                                                          if (al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b"))) {
                                                                            return true;
                                                                          } else {
                                                                            return nullptr;
                                                                          }
                                                                        }(),
                                                                        [&]() -> AlVal {
                                                                          return ((al_nth(int64_t{2}, i1) < int64_t{29}) &&
                                                                            (!(al_nth(int64_t{2}, i1) == int64_t{16})) &&
                                                                            (!(al_nth(int64_t{2}, i1) == int64_t{17})));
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
      if (!al_truthy(mid_ok)) {
        return nullptr;
      } else {
        const auto ud = xa_be_a64_peep_live_ud(i1, int64_t{0}, int64_t{0}, nullptr);
        if (ud == int64_t{536870911}) {
          return nullptr;
        } else {
          const auto u = (ud & int64_t{536870911});
          const auto df0 = al_shr(ud, int64_t{29});
          const auto df = al_if((al_eq(al_head(i1), al_sym("movk")) && (al_nth(int64_t{1}, i1) < int64_t{29})), [&]() { return (df0 | al_shl(int64_t{1}, al_nth(int64_t{1}, i1))); }, [&]() { return df0; });
          if (((u & al_shl(int64_t{1}, r2)) == int64_t{0}) &&
            ((df & al_shl(int64_t{1}, r2)) == int64_t{0}) &&
            ((df & al_shl(int64_t{1}, b)) == int64_t{0})) {
            const auto rlo = al_if(al_truthy(fwd), [&]() { return r0; }, [&]() { return r2; });
            const auto rhi = al_if(al_truthy(fwd), [&]() { return r2; }, [&]() { return r0; });
            return al_cons(tail, al_list(al_list(al_sym("ldp-off"), rlo, rhi, b, q), i1));
          } else {
            return nullptr;
          }
        }
      }
    }
  }
}

/// Scan up to `rem` straight-line prologue ops for an overwriting `(stur-x/str-x rNew 29 o1|o2)` after `(stp-off rA rB 29 q)`.
// local
[[nodiscard]] AlVal xa_be_a64_dfp_scan(auto xs, auto o1, auto o2, auto wmask, auto seen, auto rem, auto prev) {
  if (al_is_null(xs) || (rem <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((al_eq(op, al_sym("stur-x")) || al_eq(op, al_sym("str-x"))) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29})) {
      const auto rv = al_nth(int64_t{1}, ins);
      const auto off = al_nth(int64_t{3}, ins);
      if (!((off & int64_t{7}) == int64_t{0})) {
        return nullptr;
      } else if (((off == o1) || (off == o2)) &&
        al_is_null(al_get(seen, off)) &&
        (rv < int64_t{29}) &&
        (!(rv == int64_t{16})) &&
        (!(rv == int64_t{17})) &&
        ((wmask & al_shl(int64_t{1}, rv)) == int64_t{0})) {
        return al_list(off, rv, xa_rev_prepend(prev, al_tail(xs)));
      } else {
        return xa_be_a64_dfp_scan(
          al_tail(xs),
          o1,
          o2,
          wmask,
          al_put(seen, off, true),
          al_fx_sub(rem, int64_t{1}),
          al_cons(ins, prev)
        );
      }
    } else if (al_eq(op, al_sym("stp-off")) && al_equal(al_nth(int64_t{3}, ins), int64_t{29})) {
      const auto s1 = al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8});
      return xa_be_a64_dfp_scan(
        al_tail(xs),
        o1,
        o2,
        wmask,
        al_put(al_put(seen, s1, true), al_fx_add(s1, int64_t{8}), true),
        al_fx_sub(rem, int64_t{1}),
        al_cons(ins, prev)
      );
    } else if (al_eq(op, al_sym("mov-rr")) &&
      (al_nth(int64_t{1}, ins) < int64_t{29}) &&
      (al_nth(int64_t{2}, ins) < int64_t{31})) {
      return xa_be_a64_dfp_scan(
        al_tail(xs),
        o1,
        o2,
        (wmask | al_shl(int64_t{1}, al_nth(int64_t{1}, ins))),
        seen,
        al_fx_sub(rem, int64_t{1}),
        al_cons(ins, prev)
      );
    } else {
      return nullptr;
    }
  }
}

/// Fold dead prologue `nil`-slot stores strictly within the initial frame setup (after `stp-pre 29 30 31 -2; mov-rr 29 31`,
/// stopping permanently at the first call/branch/label so post-call `[A-CSP]` GC-slot nil scrubs are NEVER altered).
// local
[[nodiscard]] AlVal xa_be_a64_dfp_loop(auto xs, auto safe_min, auto mode, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (mode == int64_t{2}) {
    return xa_rev_prepend(acc, xs);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (mode == int64_t{0}) {
      if (al_eq(op, al_sym("stp-pre")) &&
        al_equal(al_nth(int64_t{1}, ins), int64_t{29}) &&
        al_equal(al_nth(int64_t{2}, ins), int64_t{30}) &&
        al_equal(al_nth(int64_t{3}, ins), int64_t{31}) &&
        al_is_pair(al_tail(xs)) &&
        al_equal(al_head(al_tail(xs)), sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}))) {
        return xa_be_a64_dfp_loop(
          al_tail(al_tail(xs)),
          safe_min,
          int64_t{1},
          al_cons(al_head(al_tail(xs)), al_cons(ins, acc))
        );
      } else {
        return xa_be_a64_dfp_loop(al_tail(xs), safe_min, int64_t{0}, al_cons(ins, acc));
      }
    } else if (al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("svc")) || al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("brk"))) {
        return true;
      } else {
        return nullptr;
      }
    }())) {
      return xa_rev_prepend(acc, xs);
    } else if (al_eq(op, al_sym("stp-off")) && al_equal(al_nth(int64_t{3}, ins), int64_t{29})) {
      const auto ra = al_nth(int64_t{1}, ins);
      const auto rb = al_nth(int64_t{2}, ins);
      const auto q = al_nth(int64_t{4}, ins);
      const auto o1 = al_fx_mul(q, int64_t{8});
      const auto o2 = al_fx_add(o1, int64_t{8});
      const auto c1 = ((ra == int64_t{16}) && (o1 >= safe_min) && (o1 < int64_t{-16}));
      const auto c2 = ((rb == int64_t{16}) && (o2 >= safe_min) && (o2 < int64_t{-16}));
      if (!(al_truthy(c1) || al_truthy(c2))) {
        return xa_be_a64_dfp_loop(al_tail(xs), safe_min, int64_t{1}, al_cons(ins, acc));
      } else {
        const auto m = xa_be_a64_dfp_scan(
          al_tail(xs),
          al_if(al_truthy(c1), [&]() { return o1; }, [&]() { return int64_t{999999}; }),
          al_if(al_truthy(c2), [&]() { return o2; }, [&]() { return int64_t{999999}; }),
          int64_t{0},
          AlMap{},
          int64_t{10},
          nullptr
        );
        if (al_is_null(m)) {
          return xa_be_a64_dfp_loop(al_tail(xs), safe_min, int64_t{1}, al_cons(ins, acc));
        } else {
          const auto mo = al_nth(int64_t{0}, m);
          const auto rv = al_nth(int64_t{1}, m);
          const auto nins = al_list(
            al_sym("stp-off"),
            al_if((mo == o1), [&]() { return rv; }, [&]() { return ra; }),
            al_if((mo == o2), [&]() { return rv; }, [&]() { return rb; }),
            int64_t{29},
            q
          );
          return xa_be_a64_dfp_loop(al_cons(nins, al_nth(int64_t{2}, m)), safe_min, int64_t{1}, acc);
        }
      }
    } else {
      return xa_be_a64_dfp_loop(al_tail(xs), safe_min, int64_t{1}, al_cons(ins, acc));
    }
  }
}

/// Run entry-prologue-only dead private frame-slot `nil`-store folding when `safe-min < -16` (preserves all post-call `[A-CSP]` scrubs).
[[nodiscard]] AlVal xa_be_a64_pp_fold_dead_fp_st(auto xs, auto safe_min) {
  if (safe_min >= int64_t{-16}) {
    return xs;
  } else {
    return xa_be_a64_dfp_loop(xs, safe_min, int64_t{0}, nullptr);
  }
}

/// Build `lbl -> list-of-jump-indices` map across IR vector `v[0..n)`.
[[nodiscard]] AlVal xa_be_a64_cd_jsrc(auto v, auto i, auto n, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto tgt = xa_be_a64_lh_jmp_tgt(al_vec_ref(v, i));
    return xa_be_a64_cd_jsrc(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_is_null(tgt), [&]() { return m; }, [&]() { return al_put(m, tgt, al_cons(i, al_if(al_has(m, tgt), [&]() { return al_get(m, tgt); }, [&]() { return nullptr; }))); })
    );
  }
}

/// True when instruction `ins` is a pure non-call, non-store op allowed inside a cold negative-index adjustment block.
// local
[[nodiscard]] AlVal xa_be_a64_cd_op_ok_p(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// True when instruction `ins` is an unconditional terminator preventing fallthrough into the following label.
// local
[[nodiscard]] AlVal xa_be_a64_cd_uncond_p(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("brk"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Walk backward from `k` (up to `rem` steps) to find the opening `(lbl clbl)` of a pure cold side-block, accumulating `(use . def)`.
// local
[[nodiscard]] AlVal xa_be_a64_cd_scan_back(auto v, auto k, auto rem, auto u_m, auto d_m) {
  if ((k < int64_t{0}) || (rem <= int64_t{0})) {
    return nullptr;
  } else if (al_eq(al_head(al_vec_ref(v, k)), al_sym("lbl"))) {
    if ((k > int64_t{0}) &&
      al_truthy(xa_be_a64_cd_uncond_p(al_vec_ref(v, al_fx_sub(k, int64_t{1}))))) {
      return al_list(al_head(al_tail(al_vec_ref(v, k))), u_m, d_m);
    } else {
      return nullptr;
    }
  } else if (al_truthy(xa_be_a64_cd_op_ok_p(al_vec_ref(v, k)))) {
    const auto ud = xa_be_a64_peep_live_ud(al_vec_ref(v, k), int64_t{0}, int64_t{0}, nullptr);
    if (ud == int64_t{536870911}) {
      return nullptr;
    } else {
      return xa_be_a64_cd_scan_back(
        v,
        al_fx_sub(k, int64_t{1}),
        al_fx_sub(rem, int64_t{1}),
        (u_m | (ud & int64_t{536870911})),
        (d_m | al_shr(ud, int64_t{29}))
      );
    }
  } else {
    return nullptr;
  }
}

/// Verify external jump `j` targeting `ret-pos` in `[in-s..in-e]` is a single-entry pure cold diamond entered strictly
/// from `[in-s..src-hi]`. Returns `(list use-m def-m ft-tgt)` or nil.
[[nodiscard]] AlVal xa_be_a64_cold_diam_info(auto v, auto j, auto n, auto in_s, auto src_hi, auto jcnt, auto jsrc) {
  const auto jins = al_vec_ref(v, j);
  const auto jud = xa_be_a64_peep_live_ud(jins, int64_t{0}, int64_t{0}, nullptr);
  const auto sb = [&]() -> AlVal {
    if (jud == int64_t{536870911}) {
      return nullptr;
    } else {
      return xa_be_a64_cd_scan_back(
        v,
        al_fx_sub(j, int64_t{1}),
        int64_t{8},
        (jud & int64_t{536870911}),
        al_shr(jud, int64_t{29})
      );
    }
  }();
  if (al_is_null(sb)) {
    return nullptr;
  } else {
    const auto clbl = al_nth(int64_t{0}, sb);
    const auto srcs = al_if(al_has(jsrc, clbl), [&]() { return al_get(jsrc, clbl); }, [&]() { return nullptr; });
    if (!(al_has(jcnt, clbl) &&
      (al_get(jcnt, clbl) == int64_t{1}) &&
      al_is_pair(srcs) &&
      al_is_null(al_tail(srcs)) &&
      (al_head(srcs) >= in_s) &&
      (al_head(srcs) <= src_hi))) {
      return nullptr;
    } else {
      const auto jop = al_head(jins);
      if (al_eq(jop, al_sym("b"))) {
        return al_list(al_nth(int64_t{1}, sb), al_nth(int64_t{2}, sb), nullptr);
      } else if ((al_fx_add(j, int64_t{1}) < n) &&
        al_eq(al_head(al_vec_ref(v, al_fx_add(j, int64_t{1}))), al_sym("b"))) {
        return al_list(
          al_nth(int64_t{1}, sb),
          al_nth(int64_t{2}, sb),
          al_head(al_tail(al_vec_ref(v, al_fx_add(j, int64_t{1}))))
        );
      } else if ((al_fx_add(j, int64_t{2}) < n) &&
        al_eq(al_head(al_vec_ref(v, al_fx_add(j, int64_t{1}))), al_sym("bl")) &&
        al_truthy(xa_be_a64_ab_trap_p(al_head(al_tail(al_vec_ref(v, al_fx_add(j, int64_t{1})))))) &&
        al_eq(al_head(al_vec_ref(v, al_fx_add(j, int64_t{2}))), al_sym("brk"))) {
        return al_list(al_nth(int64_t{1}, sb), al_nth(int64_t{2}, sb), nullptr);
      } else {
        return nullptr;
      }
    }
  }
}

/// Verify every jump in `js` targeting a label inside `[in-s..in-e]` is either internal or a valid pure cold diamond.
/// Returns `(list extra-use extra-def extra-ex-m)` or nil.
[[nodiscard]] AlVal xa_be_a64_cd_check_jumps(auto v, auto js, auto n, auto in_s, auto in_e, auto src_hi, auto jcnt, auto jsrc, auto lbl_m, auto lin_m, auto eu, auto ed, auto ex) {
  if (al_is_null(js)) {
    return al_list(eu, ed, ex);
  } else {
    const auto j = al_head(js);
    if ((j >= in_s) && (j <= in_e)) {
      return xa_be_a64_cd_check_jumps(
        v,
        al_tail(js),
        n,
        in_s,
        in_e,
        src_hi,
        jcnt,
        jsrc,
        lbl_m,
        lin_m,
        eu,
        ed,
        ex
      );
    } else {
      const auto ci = xa_be_a64_cold_diam_info(v, j, n, in_s, src_hi, jcnt, jsrc);
      if (al_is_null(ci)) {
        return nullptr;
      } else {
        const auto et = al_nth(int64_t{2}, ci);
        return xa_be_a64_cd_check_jumps(
          v,
          al_tail(js),
          n,
          in_s,
          in_e,
          src_hi,
          jcnt,
          jsrc,
          lbl_m,
          lin_m,
          (eu | al_nth(int64_t{0}, ci)),
          (ed | al_nth(int64_t{1}, ci)),
          al_if(al_is_null(et), [&]() { return ex; }, [&]() { return (ex | xa_be_a64_lh_live_at(et, lbl_m, lin_m)); })
        );
      }
    }
  }
}

/// Verify every label in `llist` inside `[h..be]` receives jumps ONLY from `[h..be]` or valid pure cold diamonds.
[[nodiscard]] AlVal xa_be_a64_lh_check_entries(auto v, auto llist, auto n, auto h, auto be, auto jcnt, auto jsrc, auto lbl_m, auto lin_m, auto eu, auto ed, auto ex) {
  if (al_is_null(llist)) {
    return al_list(eu, ed, ex);
  } else {
    const auto l = al_head(llist);
    const auto js = al_if(al_has(jsrc, l), [&]() { return al_get(jsrc, l); }, [&]() { return nullptr; });
    const auto r = xa_be_a64_cd_check_jumps(v, js, n, h, be, be, jcnt, jsrc, lbl_m, lin_m, eu, ed, ex);
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xa_be_a64_lh_check_entries(
        v,
        al_tail(llist),
        n,
        h,
        be,
        jcnt,
        jsrc,
        lbl_m,
        lin_m,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r)
      );
    }
  }
}

/// True when instruction `ins` terminates a call-free segment (allows `lbl` when verified as a cold diamond).
// local
[[nodiscard]] AlVal xa_be_a64_sb_barrier_p(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("svc")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("brk")) || al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("ldp-post")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("adr-str-x"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Compute OR of all `use|def` GPR masks and non-diamond conditional-branch target live-in masks across `v[i..end]`,
/// including cold-diamond `use|def|exit` masks for any verified cold-diamond `(lbl ...)` inside `[i..end]`.
// local
[[nodiscard]] AlVal xa_be_a64_sb_busy(auto v, auto i, auto end, auto n, auto seg_s, auto jcnt, auto jsrc, auto lbl_m, auto lin_m, auto mask) {
  if (i > end) {
    return mask;
  } else {
    const auto ins = al_vec_ref(v, i);
    if (al_eq(al_head(ins), al_sym("lbl"))) {
      const auto l = al_head(al_tail(ins));
      const auto js = al_if(al_has(jsrc, l), [&]() { return al_get(jsrc, l); }, [&]() { return nullptr; });
      const auto ci = xa_be_a64_cd_check_jumps(
        v,
        js,
        n,
        seg_s,
        end,
        al_fx_sub(i, int64_t{1}),
        jcnt,
        jsrc,
        lbl_m,
        lin_m,
        int64_t{0},
        int64_t{0},
        int64_t{0}
      );
      if (al_is_null(ci)) {
        return int64_t{536870911};
      } else {
        return xa_be_a64_sb_busy(
          v,
          al_fx_add(i, int64_t{1}),
          end,
          n,
          seg_s,
          jcnt,
          jsrc,
          lbl_m,
          lin_m,
          (mask | (al_nth(int64_t{0}, ci) | (al_nth(int64_t{1}, ci) | al_nth(int64_t{2}, ci))))
        );
      }
    } else {
      const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{0}, int64_t{0}, nullptr);
      if (ud == int64_t{536870911}) {
        return int64_t{536870911};
      } else {
        const auto u = (ud & int64_t{536870911});
        const auto d0 = al_shr(ud, int64_t{29});
        const auto d = al_if((al_eq(al_head(ins), al_sym("movk")) && (al_nth(int64_t{1}, ins) < int64_t{29})), [&]() { return (d0 | al_shl(int64_t{1}, al_nth(int64_t{1}, ins))); }, [&]() { return d0; });
        const auto tgt = xa_be_a64_lh_jmp_tgt(ins);
        const auto tm = al_if(al_is_null(tgt), [&]() { return int64_t{0}; }, [&]() { return xa_be_a64_lh_live_at(tgt, lbl_m, lin_m); });
        return xa_be_a64_sb_busy(
          v,
          al_fx_add(i, int64_t{1}),
          end,
          n,
          seg_s,
          jcnt,
          jsrc,
          lbl_m,
          lin_m,
          (mask | (u | (d | tm)))
        );
      }
    }
  }
}

/// True when `base` is never written anywhere in `v[i..end]` or in any cold diamond re-entering `v[i..end]`.
// local
[[nodiscard]] AlVal xa_be_a64_sb_base_inv_p(auto v, auto i, auto end, auto n, auto seg_s, auto jcnt, auto jsrc, auto lbl_m, auto lin_m, auto base) {
  if (i > end) {
    return true;
  } else {
    const auto ins = al_vec_ref(v, i);
    if (al_eq(al_head(ins), al_sym("lbl"))) {
      const auto l = al_head(al_tail(ins));
      const auto js = al_if(al_has(jsrc, l), [&]() { return al_get(jsrc, l); }, [&]() { return nullptr; });
      const auto ci = xa_be_a64_cd_check_jumps(
        v,
        js,
        n,
        seg_s,
        end,
        al_fx_sub(i, int64_t{1}),
        jcnt,
        jsrc,
        lbl_m,
        lin_m,
        int64_t{0},
        int64_t{0},
        int64_t{0}
      );
      if (al_is_null(ci) || (!((al_nth(int64_t{1}, ci) & al_shl(int64_t{1}, base)) == int64_t{0}))) {
        return nullptr;
      } else {
        return xa_be_a64_sb_base_inv_p(
          v,
          al_fx_add(i, int64_t{1}),
          end,
          n,
          seg_s,
          jcnt,
          jsrc,
          lbl_m,
          lin_m,
          base
        );
      }
    } else {
      const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{0}, int64_t{0}, nullptr);
      if (ud == int64_t{536870911}) {
        return nullptr;
      } else {
        const auto d0 = al_shr(ud, int64_t{29});
        const auto d = al_if((al_eq(al_head(ins), al_sym("movk")) && (al_nth(int64_t{1}, ins) < int64_t{29})), [&]() { return (d0 | al_shl(int64_t{1}, al_nth(int64_t{1}, ins))); }, [&]() { return d0; });
        if (!((d & al_shl(int64_t{1}, base)) == int64_t{0})) {
          return nullptr;
        } else {
          return xa_be_a64_sb_base_inv_p(
            v,
            al_fx_add(i, int64_t{1}),
            end,
            n,
            seg_s,
            jcnt,
            jsrc,
            lbl_m,
            lin_m,
            base
          );
        }
      }
    }
  }
}

/// Flush active runs matching `def-m` (`def-m < 0` flushes all) into `done` when they have `>= 2` positions.
// local
[[nodiscard]] AlVal xa_be_a64_sb_flush(auto ks, auto def_m, auto active, auto done) {
  if (al_is_null(ks)) {
    return al_cons(active, done);
  } else {
    const auto k = al_head(ks);
    const auto ent = al_get(active, k);
    const auto base = al_head(ent);
    const auto ps = al_tail(ent);
    const auto hit = ((def_m < int64_t{0}) || (!((def_m & al_shl(int64_t{1}, base)) == int64_t{0})));
    if (!al_truthy(hit)) {
      return xa_be_a64_sb_flush(al_tail(ks), def_m, active, done);
    } else {
      const auto done1 = al_if((al_is_pair(ps) && al_is_pair(al_tail(ps))), [&]() { return al_cons(al_cons(base, al_reverse(ps)), done); }, [&]() { return done; });
      return xa_be_a64_sb_flush(al_tail(ks), def_m, al_del(active, k), done1);
    }
  }
}

/// Scan segment `v[i..end]` collecting candidate `(op base disp)` runs `(base . asc-pos-list)`, breaking on base writes.
// local
[[nodiscard]] AlVal xa_be_a64_sb_collect(auto v, auto i, auto end, auto n, auto lbl_m, auto lin_m, auto call_use_m, auto single_ret_p, auto raw_mv_p, auto active, auto done) {
  if (i > end) {
    return al_tail(xa_be_a64_sb_flush(al_map_keys(active), int64_t{-1}, active, done));
  } else {
    const auto ins = al_vec_ref(v, i);
    const auto op = al_head(ins);
    const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{0}, int64_t{0}, nullptr);
    const auto d0 = al_if((ud == int64_t{536870911}), [&]() { return int64_t{536870911}; }, [&]() { return al_shr(ud, int64_t{29}); });
    const auto d = [&]() -> AlVal {
      if ((!(ud == int64_t{536870911})) &&
        al_eq(op, al_sym("movk")) &&
        (al_nth(int64_t{1}, ins) < int64_t{29})) {
        return (d0 | al_shl(int64_t{1}, al_nth(int64_t{1}, ins)));
      } else {
        return d0;
      }
    }();
    const auto hit = al_and(
      (al_eq(op, al_sym("add-i")) || al_eq(op, al_sym("sub-i"))),
      [&]() -> AlVal {
        return al_and(
          al_equal(al_nth(int64_t{1}, ins), int64_t{16}),
          [&]() -> AlVal {
            return al_and(
              (al_nth(int64_t{2}, ins) < int64_t{29}),
              [&]() -> AlVal {
                return al_and(
                  (!(al_nth(int64_t{2}, ins) == int64_t{16})),
                  [&]() -> AlVal {
                    return al_and(
                      (!(al_nth(int64_t{2}, ins) == int64_t{17})),
                      [&]() -> AlVal {
                        return al_and(
                          (i < end),
                          [&]() -> AlVal {
                            return [&]() -> AlVal {
                              const auto nx = al_vec_ref(v, al_fx_add(i, int64_t{1}));
                              return al_and(
                                xa_be_a64_lh_regoff_op_p(al_head(nx)),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_equal(al_nth(int64_t{2}, nx), int64_t{16}),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (!(al_equal(al_nth(int64_t{3}, nx), int64_t{16}))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            ((!al_truthy(xa_be_a64_lh_regoff_st_p(al_head(nx)))) ||
                                              (!(al_equal(al_nth(int64_t{1}, nx), int64_t{16})))),
                                            [&]() -> AlVal {
                                              return al_or(
                                                al_and(
                                                  [&]() -> AlVal {
                                                    const auto xar_case_k = al_head(nx);
                                                    if (al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx"))) {
                                                      return true;
                                                    } else {
                                                      return nullptr;
                                                    }
                                                  }(),
                                                  [&]() -> AlVal {
                                                    return al_equal(al_nth(int64_t{1}, nx), int64_t{16});
                                                  }
                                                ),
                                                [&]() -> AlVal {
                                                  return [&]() -> AlVal {
                                                    const auto p2 = al_fx_add(i, int64_t{2});
                                                    const auto e2 = al_if((al_fx_add(p2, int64_t{130}) < n), [&]() { return al_fx_add(p2, int64_t{130}); }, [&]() { return n; });
                                                    return xa_be_a64_pp_dead_after_p(
                                                      int64_t{16},
                                                      xa_be_a64_lh_vec_tail(v, p2, e2, nullptr),
                                                      lbl_m,
                                                      lin_m,
                                                      call_use_m,
                                                      single_ret_p,
                                                      single_ret_p,
                                                      raw_mv_p,
                                                      int64_t{128}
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
        );
      }
    );
    if (al_truthy(hit)) {
      const auto base = al_nth(int64_t{2}, ins);
      const auto disp = al_nth(int64_t{3}, ins);
      const auto k = al_cat((al_eq(op, al_sym("add-i")) ? "+" : "-"), al_cat(al_str(base), al_cat(":", al_str(disp))));
      const auto prev = al_get(active, k);
      const auto ps1 = al_cons(i, al_if(al_is_null(prev), [&]() { return nullptr; }, [&]() { return al_tail(prev); }));
      const auto nx = al_vec_ref(v, al_fx_add(i, int64_t{1}));
      const auto nx_ud = xa_be_a64_peep_live_ud(nx, int64_t{0}, int64_t{0}, nullptr);
      const auto nx_d = al_if((nx_ud == int64_t{536870911}), [&]() { return int64_t{536870911}; }, [&]() { return al_shr(nx_ud, int64_t{29}); });
      const auto a1 = al_put(active, k, al_cons(base, ps1));
      const auto fl = xa_be_a64_sb_flush(al_map_keys(a1), nx_d, a1, done);
      return xa_be_a64_sb_collect(
        v,
        al_fx_add(i, int64_t{2}),
        end,
        n,
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        raw_mv_p,
        al_head(fl),
        al_tail(fl)
      );
    } else {
      const auto fl = al_if((d == int64_t{0}), [&]() { return al_cons(active, done); }, [&]() { return xa_be_a64_sb_flush(al_map_keys(active), d, active, done); });
      return xa_be_a64_sb_collect(
        v,
        al_fx_add(i, int64_t{1}),
        end,
        n,
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        raw_mv_p,
        al_head(fl),
        al_tail(fl)
      );
    }
  }
}

/// Find first caller-saved GPR `r in [0..15]` not in `busy-m` and proven dead after non-empty `tail`.
// local
[[nodiscard]] AlVal xa_be_a64_sb_find_free(auto r, auto busy_m, auto tail, auto lbl_m, auto lin_m, auto call_use_m, auto single_ret_p, auto raw_mv_p) {
  if ((r >= int64_t{16}) || al_is_null(tail)) {
    return int64_t{-1};
  } else if (((busy_m & al_shl(int64_t{1}, r)) == int64_t{0}) &&
    al_truthy(xa_be_a64_pp_dead_after_p(
      r,
      tail,
      lbl_m,
      lin_m,
      call_use_m,
      single_ret_p,
      single_ret_p,
      raw_mv_p,
      int64_t{32}
    ))) {
    return r;
  } else {
    return xa_be_a64_sb_find_free(
      al_fx_add(r, int64_t{1}),
      busy_m,
      tail,
      lbl_m,
      lin_m,
      call_use_m,
      single_ret_p,
      raw_mv_p
    );
  }
}

/// Last element of a non-empty list `xs`.
// local
[[nodiscard]] AlVal xa_be_a64_sb_last(auto xs) {
  if (al_is_null(al_tail(xs))) {
    return al_head(xs);
  } else {
    return xa_be_a64_sb_last(al_tail(xs));
  }
}

/// Mark all subsequent run indices `ps` into `drop-m` pointing to hoisted reg `xt`.
// local
[[nodiscard]] AlVal xa_be_a64_sb_mark_drops(auto ps, auto xt, auto drop_m) {
  if (al_is_null(ps)) {
    return drop_m;
  } else {
    return xa_be_a64_sb_mark_drops(al_tail(ps), xt, al_put(drop_m, al_head(ps), xt));
  }
}

/// Assign free caller-saved GPRs `x0..x15` to collected segment runs, returning `(list first-m drop-m seg-used)`.
// local
[[nodiscard]] AlVal xa_be_a64_sb_assign(auto runs, auto v, auto n, auto seg_s, auto jcnt, auto jsrc, auto lbl_m, auto lin_m, auto call_use_m, auto single_ret_p, auto raw_mv_p, auto seg_used, auto first_m, auto drop_m) {
  if (al_is_null(runs)) {
    return al_list(first_m, drop_m, seg_used);
  } else {
    const auto run = al_head(runs);
    const auto base = al_head(run);
    const auto ps = al_tail(run);
    const auto p0 = al_head(ps);
    const auto pl = xa_be_a64_sb_last(ps);
    if (!(al_truthy(xa_be_a64_sb_base_inv_p(v, p0, pl, n, p0, jcnt, jsrc, lbl_m, lin_m, base)))) {
      return xa_be_a64_sb_assign(
        al_tail(runs),
        v,
        n,
        seg_s,
        jcnt,
        jsrc,
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        raw_mv_p,
        seg_used,
        first_m,
        drop_m
      );
    } else {
      const auto busy = (seg_used | xa_be_a64_sb_busy(
        v,
        p0,
        al_fx_add(pl, int64_t{1}),
        n,
        p0,
        jcnt,
        jsrc,
        lbl_m,
        lin_m,
        int64_t{0}
      ));
      const auto p2 = al_fx_add(pl, int64_t{2});
      const auto e2 = al_if((al_fx_add(p2, int64_t{36}) < n), [&]() { return al_fx_add(p2, int64_t{36}); }, [&]() { return n; });
      const auto tail = al_if((p2 < n), [&]() { return xa_be_a64_lh_vec_tail(v, p2, e2, nullptr); }, [&]() { return nullptr; });
      const auto xt = xa_be_a64_sb_find_free(
        int64_t{0},
        busy,
        tail,
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        raw_mv_p
      );
      if (xt < int64_t{0}) {
        return xa_be_a64_sb_assign(
          al_tail(runs),
          v,
          n,
          seg_s,
          jcnt,
          jsrc,
          lbl_m,
          lin_m,
          call_use_m,
          single_ret_p,
          raw_mv_p,
          seg_used,
          first_m,
          drop_m
        );
      } else {
        return xa_be_a64_sb_assign(
          al_tail(runs),
          v,
          n,
          seg_s,
          jcnt,
          jsrc,
          lbl_m,
          lin_m,
          call_use_m,
          single_ret_p,
          raw_mv_p,
          (seg_used | al_shl(int64_t{1}, xt)),
          al_put(first_m, p0, xt),
          xa_be_a64_sb_mark_drops(al_tail(ps), xt, drop_m)
        );
      }
    }
  }
}

/// Find end index of the maximal barrier-free segment starting at `seg-s`, crossing only unreferenced or cold-diamond labels.
// local
[[nodiscard]] AlVal xa_be_a64_sb_seg_end(auto v, auto i, auto seg_s, auto n, auto jcnt, auto jsrc, auto lbl_m, auto lin_m) {
  if (i >= n) {
    return al_fx_sub(i, int64_t{1});
  } else if (al_truthy(xa_be_a64_sb_barrier_p(al_vec_ref(v, i)))) {
    return al_fx_sub(i, int64_t{1});
  } else if ((i > seg_s) && al_eq(al_head(al_vec_ref(v, i)), al_sym("lbl"))) {
    const auto l = al_head(al_tail(al_vec_ref(v, i)));
    const auto js = al_if(al_has(jsrc, l), [&]() { return al_get(jsrc, l); }, [&]() { return nullptr; });
    if (al_is_null(js) ||
      (!(al_is_null(xa_be_a64_cd_check_jumps(
        v,
        js,
        n,
        seg_s,
        al_fx_sub(i, int64_t{1}),
        al_fx_sub(i, int64_t{1}),
        jcnt,
        jsrc,
        lbl_m,
        lin_m,
        int64_t{0},
        int64_t{0},
        int64_t{0}
      ))))) {
      return xa_be_a64_sb_seg_end(v, al_fx_add(i, int64_t{1}), seg_s, n, jcnt, jsrc, lbl_m, lin_m);
    } else {
      return al_fx_sub(i, int64_t{1});
    }
  } else {
    return xa_be_a64_sb_seg_end(v, al_fx_add(i, int64_t{1}), seg_s, n, jcnt, jsrc, lbl_m, lin_m);
  }
}

/// Walk all call-free segments of `v[0..n)` (crossing verified cold negative-index diamonds) collecting `(first-m . drop-m)`.
// local
[[nodiscard]] AlVal xa_be_a64_sb_walk(auto v, auto i, auto n, auto jcnt, auto jsrc, auto lbl_m, auto lin_m, auto call_use_m, auto single_ret_p, auto raw_mv_p, auto first_m, auto drop_m) {
  if (i >= n) {
    return al_cons(first_m, drop_m);
  } else if (al_truthy(xa_be_a64_sb_barrier_p(al_vec_ref(v, i)))) {
    return xa_be_a64_sb_walk(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      jcnt,
      jsrc,
      lbl_m,
      lin_m,
      call_use_m,
      single_ret_p,
      raw_mv_p,
      first_m,
      drop_m
    );
  } else {
    const auto e = xa_be_a64_sb_seg_end(v, i, i, n, jcnt, jsrc, lbl_m, lin_m);
    if (al_fx_sub(e, i) < int64_t{3}) {
      return xa_be_a64_sb_walk(
        v,
        al_fx_add(e, int64_t{1}),
        n,
        jcnt,
        jsrc,
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        raw_mv_p,
        first_m,
        drop_m
      );
    } else {
      const auto runs = xa_be_a64_sb_collect(
        v,
        i,
        e,
        n,
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        raw_mv_p,
        AlMap{},
        nullptr
      );
      if (al_is_null(runs)) {
        return xa_be_a64_sb_walk(
          v,
          al_fx_add(e, int64_t{1}),
          n,
          jcnt,
          jsrc,
          lbl_m,
          lin_m,
          call_use_m,
          single_ret_p,
          raw_mv_p,
          first_m,
          drop_m
        );
      } else {
        const auto as = xa_be_a64_sb_assign(
          runs,
          v,
          n,
          i,
          jcnt,
          jsrc,
          lbl_m,
          lin_m,
          call_use_m,
          single_ret_p,
          raw_mv_p,
          int64_t{0},
          first_m,
          drop_m
        );
        return xa_be_a64_sb_walk(
          v,
          al_fx_add(e, int64_t{1}),
          n,
          jcnt,
          jsrc,
          lbl_m,
          lin_m,
          call_use_m,
          single_ret_p,
          raw_mv_p,
          al_nth(int64_t{0}, as),
          al_nth(int64_t{1}, as)
        );
      }
    }
  }
}

/// Emit rewritten IR from `v[0..n)` using `(first-m, drop-m)`.
// local
[[nodiscard]] AlVal xa_be_a64_sb_emit(auto v, auto i, auto n, auto first_m, auto drop_m, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto ins = al_vec_ref(v, i);
    if (al_has(first_m, i) && (al_fx_add(i, int64_t{1}) < n)) {
      const auto xt = al_get(first_m, i);
      const auto nx = al_vec_ref(v, al_fx_add(i, int64_t{1}));
      return xa_be_a64_sb_emit(
        v,
        al_fx_add(i, int64_t{2}),
        n,
        first_m,
        drop_m,
        al_cons(al_list(
          al_head(nx),
          al_nth(int64_t{1}, nx),
          xt,
          al_nth(int64_t{3}, nx),
          al_nth(int64_t{4}, nx)
        ), al_cons(al_list(al_head(ins), xt, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins)), acc))
      );
    } else if (al_has(drop_m, i) && (al_fx_add(i, int64_t{1}) < n)) {
      const auto xt = al_get(drop_m, i);
      const auto nx = al_vec_ref(v, al_fx_add(i, int64_t{1}));
      return xa_be_a64_sb_emit(
        v,
        al_fx_add(i, int64_t{2}),
        n,
        first_m,
        drop_m,
        al_cons(al_list(
          al_head(nx),
          al_nth(int64_t{1}, nx),
          xt,
          al_nth(int64_t{3}, nx),
          al_nth(int64_t{4}, nx)
        ), acc)
      );
    } else {
      return xa_be_a64_sb_emit(v, al_fx_add(i, int64_t{1}), n, first_m, drop_m, al_cons(ins, acc));
    }
  }
}

/// Intra-segment call-free base-offset hoisting across verified cold negative-index diamonds (100% veneer-safe & GC-safe).
[[nodiscard]] AlVal xa_be_a64_pp_hoist_seg_base(auto ir, auto lbl_m, auto lin_m, auto call_use_m, auto single_ret_p, auto raw_mv_p) {
  const auto v = xa_air_list_to_vec(ir);
  const auto n = al_len(v);
  if (n < int64_t{6}) {
    return ir;
  } else {
    const auto ix = xa_be_a64_lh_index_pub(v, int64_t{0}, n, AlMap{}, AlMap{});
    const auto jsrc = xa_be_a64_cd_jsrc(v, int64_t{0}, n, AlMap{});
    const auto rw = xa_be_a64_sb_walk(
      v,
      int64_t{0},
      n,
      al_tail(ix),
      jsrc,
      lbl_m,
      lin_m,
      call_use_m,
      single_ret_p,
      raw_mv_p,
      AlMap{},
      AlMap{}
    );
    if (al_len(al_head(rw)) == int64_t{0}) {
      return ir;
    } else {
      return xa_be_a64_sb_emit(v, int64_t{0}, n, al_head(rw), al_tail(rw), nullptr);
    }
  }
}

/// Selftest helper: run full `xa-be-a64-post-peep-ex` on synthetic IR with `safe-min = -128` and `fp-only = nil`.
// local
[[nodiscard]] AlVal xa_be_a64_w2_pp(auto ir) {
  return xa_be_a64_post_peep_ex(ir, nullptr, true, nullptr, int64_t{-128}, nullptr);
}

/// Wave-2 Track B unit selftest part 1: left-shift cmp, gap-1 mul/mov/cset-add, tbz, zero-store, gap-1 ldp, rev-mov, prologue fold.
// local
[[nodiscard]] AlVal xa_be_a64_wave2_selftest_a() {
  const auto sc_ok = xa_be_a64_w2_pp(
    sexp(
      sexp(al_sym("ubfm"), int64_t{3}, int64_t{1}, int64_t{60}, int64_t{59}),
      sexp(al_sym("cmp-r"), int64_t{3}, int64_t{2}),
      sexp(al_sym("bcond"), "lt", int64_t{10}),
      sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
      sexp(al_sym("ret")),
      sexp(al_sym("lbl"), int64_t{10}),
      sexp(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
      sexp(al_sym("ret"))
    )
  );
  const auto sc_mi = xa_be_a64_w2_pp(
    sexp(
      sexp(al_sym("ubfm"), int64_t{3}, int64_t{1}, int64_t{60}, int64_t{59}),
      sexp(al_sym("cmp-r"), int64_t{3}, int64_t{2}),
      sexp(al_sym("bcond"), "mi", int64_t{10}),
      sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
      sexp(al_sym("ret")),
      sexp(al_sym("lbl"), int64_t{10}),
      sexp(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
      sexp(al_sym("ret"))
    )
  );
  const auto sc_lv = xa_be_a64_w2_pp(
    sexp(
      sexp(al_sym("ubfm"), int64_t{3}, int64_t{1}, int64_t{60}, int64_t{59}),
      sexp(al_sym("cmp-r"), int64_t{3}, int64_t{2}),
      sexp(al_sym("bcond"), "lt", int64_t{10}),
      sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
      sexp(al_sym("ret")),
      sexp(al_sym("lbl"), int64_t{10}),
      sexp(al_sym("mov-rr"), int64_t{0}, int64_t{3}),
      sexp(al_sym("ret"))
    )
  );
  const auto sc_cs = xa_be_a64_w2_pp(
    sexp(
      sexp(al_sym("ubfm"), int64_t{3}, int64_t{1}, int64_t{60}, int64_t{59}),
      sexp(al_sym("cmp-r"), int64_t{3}, int64_t{2}),
      sexp(al_sym("csel"), int64_t{0}, int64_t{3}, int64_t{2}, "lt"),
      sexp(al_sym("ret"))
    )
  );
  const auto mg_ok = xa_be_a64_w2_pp(
    sexp(
      sexp(al_sym("mul"), int64_t{3}, int64_t{1}, int64_t{2}),
      sexp(al_sym("ldr-x"), int64_t{6}, int64_t{7}, int64_t{8}),
      sexp(al_sym("sub-r"), int64_t{0}, int64_t{6}, int64_t{3}),
      sexp(al_sym("ret"))
    )
  );
  const auto mg_hz = xa_be_a64_w2_pp(
    sexp(
      sexp(al_sym("mul"), int64_t{3}, int64_t{1}, int64_t{2}),
      sexp(al_sym("ldr-x"), int64_t{1}, int64_t{7}, int64_t{8}),
      sexp(al_sym("sub-r"), int64_t{0}, int64_t{6}, int64_t{3}),
      sexp(al_sym("ret"))
    )
  );
  const auto mv_ok = xa_be_a64_w2_pp(
    sexp(
      sexp(al_sym("mov-rr"), int64_t{3}, int64_t{4}),
      sexp(al_sym("movz"), int64_t{9}, int64_t{5}, int64_t{0}),
      sexp(al_sym("str-rx"), int64_t{9}, int64_t{3}, int64_t{5}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
      sexp(al_sym("ret"))
    )
  );
  const auto ca_ok = xa_be_a64_w2_pp(
    sexp(
      sexp(al_sym("adds-r"), int64_t{0}, int64_t{0}, int64_t{9}),
      sexp(al_sym("cset"), int64_t{9}, "cs"),
      sexp(al_sym("add-r"), int64_t{8}, int64_t{8}, int64_t{10}),
      sexp(al_sym("add-r"), int64_t{8}, int64_t{8}, int64_t{9}),
      sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{8}),
      sexp(al_sym("ret"))
    )
  );
  const auto tb_ok = xa_be_a64_w2_pp(
    sexp(
      sexp(al_sym("and-bm"), int64_t{3}, int64_t{1}, int64_t{63}, int64_t{0}),
      sexp(al_sym("cbz"), int64_t{3}, int64_t{10}),
      sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
      sexp(al_sym("ret")),
      sexp(al_sym("lbl"), int64_t{10}),
      sexp(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
      sexp(al_sym("ret"))
    )
  );
  const auto tb_lv = xa_be_a64_w2_pp(
    sexp(
      sexp(al_sym("and-bm"), int64_t{3}, int64_t{1}, int64_t{63}, int64_t{0}),
      sexp(al_sym("cbz"), int64_t{3}, int64_t{10}),
      sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
      sexp(al_sym("ret")),
      sexp(al_sym("lbl"), int64_t{10}),
      sexp(al_sym("mov-rr"), int64_t{0}, int64_t{3}),
      sexp(al_sym("ret"))
    )
  );
  const auto zs_ok = xa_be_a64_w2_pp(
    sexp(
      sexp(al_sym("movz"), int64_t{3}, int64_t{0}, int64_t{0}),
      sexp(al_sym("str-w"), int64_t{3}, int64_t{1}, int64_t{4}),
      sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
      sexp(al_sym("ret"))
    )
  );
  const auto zs_hz = xa_be_a64_w2_pp(
    sexp(
      sexp(al_sym("movz"), int64_t{3}, int64_t{0}, int64_t{0}),
      sexp(al_sym("str-x"), int64_t{3}, int64_t{3}, int64_t{8}),
      sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
      sexp(al_sym("ret"))
    )
  );
  const auto gl_ok = xa_be_a64_pp_re_pair(
    sexp(
      sexp(al_sym("ldr-x"), int64_t{1}, int64_t{3}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
      sexp(al_sym("ldr-x"), int64_t{2}, int64_t{3}, int64_t{8}),
      sexp(al_sym("ret"))
    ),
    nullptr,
    int64_t{-128}
  );
  const auto gl_mk = xa_be_a64_pp_re_pair(
    sexp(
      sexp(al_sym("ldr-x"), int64_t{1}, int64_t{3}, int64_t{0}),
      sexp(al_sym("movk"), int64_t{3}, int64_t{1}, int64_t{16}),
      sexp(al_sym("ldr-x"), int64_t{2}, int64_t{3}, int64_t{8}),
      sexp(al_sym("ret"))
    ),
    nullptr,
    int64_t{-128}
  );
  const auto gl_eq = xa_be_a64_pp_re_pair(
    sexp(
      sexp(al_sym("ldr-x"), int64_t{1}, int64_t{3}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
      sexp(al_sym("ldr-x"), int64_t{1}, int64_t{3}, int64_t{8}),
      sexp(al_sym("ret"))
    ),
    nullptr,
    int64_t{-128}
  );
  const auto gl_lr = xa_be_a64_pp_re_pair(
    sexp(
      sexp(al_sym("ldr-x"), int64_t{1}, int64_t{30}, int64_t{0}),
      sexp(al_sym("add-i"), int64_t{30}, int64_t{30}, int64_t{8}),
      sexp(al_sym("ldr-x"), int64_t{2}, int64_t{30}, int64_t{8}),
      sexp(al_sym("ret"))
    ),
    nullptr,
    int64_t{-128}
  );
  const auto gs_sp = xa_be_a64_pp_re_pair(
    sexp(
      sexp(al_sym("str-x"), int64_t{1}, int64_t{31}, int64_t{0}),
      sexp(al_sym("ldur-x"), int64_t{2}, int64_t{29}, int64_t{-32}),
      sexp(al_sym("str-x"), int64_t{2}, int64_t{31}, int64_t{8}),
      sexp(al_sym("ret"))
    ),
    nullptr,
    int64_t{-128}
  );
  const auto rm_ok = xa_be_a64_pp_clean_rev_mov(
    sexp(
      sexp(al_sym("mov-rr"), int64_t{1}, int64_t{2}),
      sexp(al_sym("mov-rr"), int64_t{2}, int64_t{1}),
      sexp(al_sym("mov-rr"), int64_t{3}, int64_t{3}),
      sexp(al_sym("ret"))
    )
  );
  const auto df_ok = xa_be_a64_pp_fold_dead_fp_st(
    sexp(
      sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
      sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
      sexp(al_sym("stp-off"), int64_t{16}, int64_t{19}, int64_t{29}, int64_t{-6}),
      sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-48}),
      sexp(al_sym("ret"))
    ),
    int64_t{-128}
  );
  const auto df_ac = xa_be_a64_pp_fold_dead_fp_st(
    sexp(
      sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
      sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
      sexp(al_sym("bl"), "rt_b_vec_ref"),
      sexp(al_sym("stp-off"), int64_t{16}, int64_t{2}, int64_t{29}, int64_t{-4}),
      sexp(al_sym("stur-x"), int64_t{3}, int64_t{29}, int64_t{-32}),
      sexp(al_sym("ret"))
    ),
    int64_t{-128}
  );
  const auto df_ua = xa_be_a64_pp_fold_dead_fp_st(
    sexp(
      sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
      sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
      sexp(al_sym("stp-off"), int64_t{16}, int64_t{19}, int64_t{29}, int64_t{-6}),
      sexp(al_sym("stur-x"), int64_t{5}, int64_t{29}, int64_t{-44}),
      sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-48}),
      sexp(al_sym("ret"))
    ),
    int64_t{-128}
  );
  const auto fp_sp = xa_be_a64_pp_fwd_fp_reloads(
    sexp(
      sexp(al_sym("lbl"), "f"),
      sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-32}),
      sexp(al_sym("str-x"), int64_t{2}, int64_t{31}, int64_t{0}),
      sexp(al_sym("ldur-x"), int64_t{3}, int64_t{29}, int64_t{-32}),
      sexp(al_sym("ret"))
    ),
    int64_t{-128}
  );
  const auto fp_sp2 = xa_be_a64_pp_fwd_fp_reloads(
    sexp(
      sexp(al_sym("lbl"), "f"),
      sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-32}),
      sexp(al_sym("stp-off"), int64_t{2}, int64_t{4}, int64_t{31}, int64_t{0}),
      sexp(al_sym("ldur-x"), int64_t{3}, int64_t{29}, int64_t{-32}),
      sexp(al_sym("ret"))
    ),
    int64_t{-128}
  );
  const auto fp_ua = xa_be_a64_pp_fwd_fp_reloads(
    sexp(
      sexp(al_sym("lbl"), "f"),
      sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-32}),
      sexp(al_sym("stur-x"), int64_t{2}, int64_t{29}, int64_t{-28}),
      sexp(al_sym("ldur-x"), int64_t{3}, int64_t{29}, int64_t{-32}),
      sexp(al_sym("ret"))
    ),
    int64_t{-128}
  );
  return al_and(
    xa_be_a64_ir_has_op_p(sc_ok, al_sym("cmp-r-lsl")),
    [&]() -> AlVal {
      return al_and(
        (!(al_truthy(xa_be_a64_ir_has_op_p(sc_mi, al_sym("cmp-r-lsl"))))),
        [&]() -> AlVal {
          return al_and(
            (!(al_truthy(xa_be_a64_ir_has_op_p(sc_lv, al_sym("cmp-r-lsl"))))),
            [&]() -> AlVal {
              return al_and(
                (!(al_truthy(xa_be_a64_ir_has_op_p(sc_cs, al_sym("cmp-r-lsl"))))),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_a64_ir_has_op_p(mg_ok, al_sym("msub")),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_truthy(xa_be_a64_ir_has_op_p(mg_hz, al_sym("msub"))))),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_a64_ir_has_exact_op_p(
                              mv_ok,
                              sexp(al_sym("str-rx"), int64_t{9}, int64_t{4}, int64_t{5}, int64_t{0})
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xa_be_a64_ir_has_exact_op_p(
                                  ca_ok,
                                  sexp(al_sym("csinc"), int64_t{8}, int64_t{8}, int64_t{8}, "cc")
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_be_a64_ir_has_exact_op_p(
                                      tb_ok,
                                      sexp(al_sym("tbz"), int64_t{1}, int64_t{1}, int64_t{10})
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (!(al_truthy(xa_be_a64_ir_has_op_p(tb_lv, al_sym("tbz"))))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xa_be_a64_ir_has_exact_op_p(
                                              zs_ok,
                                              sexp(al_sym("str-w"), int64_t{31}, int64_t{1}, int64_t{4})
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                (!(al_truthy(xa_be_a64_ir_has_exact_op_p(
                                                  zs_hz,
                                                  sexp(al_sym("str-x"), int64_t{31}, int64_t{3}, int64_t{8})
                                                )))),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xa_be_a64_ir_has_exact_op_p(
                                                      gl_ok,
                                                      sexp(al_sym("ldp-off"), int64_t{1}, int64_t{2}, int64_t{3}, int64_t{0})
                                                    ),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        (!(al_truthy(xa_be_a64_ir_has_op_p(gl_mk, al_sym("ldp-off"))))),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            (!(al_truthy(xa_be_a64_ir_has_op_p(gl_eq, al_sym("ldp-off"))))),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                (!(al_truthy(xa_be_a64_ir_has_op_p(gl_lr, al_sym("ldp-off"))))),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    (!(al_truthy(xa_be_a64_ir_has_op_p(gs_sp, al_sym("stp-off"))))),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        al_equal(rm_ok, sexp(sexp(al_sym("mov-rr"), int64_t{1}, int64_t{2}), sexp(al_sym("ret")))),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            xa_be_a64_ir_has_exact_op_p(
                                                                              df_ok,
                                                                              sexp(al_sym("stp-off"), int64_t{0}, int64_t{19}, int64_t{29}, int64_t{-6})
                                                                            ),
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                xa_be_a64_ir_has_exact_op_p(
                                                                                  df_ac,
                                                                                  sexp(al_sym("stp-off"), int64_t{16}, int64_t{2}, int64_t{29}, int64_t{-4})
                                                                                ),
                                                                                [&]() -> AlVal {
                                                                                  return al_and(
                                                                                    xa_be_a64_ir_has_exact_op_p(
                                                                                      df_ua,
                                                                                      sexp(al_sym("stp-off"), int64_t{16}, int64_t{19}, int64_t{29}, int64_t{-6})
                                                                                    ),
                                                                                    [&]() -> AlVal {
                                                                                      return al_and(
                                                                                        xa_be_a64_ir_has_exact_op_p(
                                                                                          fp_sp,
                                                                                          sexp(al_sym("ldur-x"), int64_t{3}, int64_t{29}, int64_t{-32})
                                                                                        ),
                                                                                        [&]() -> AlVal {
                                                                                          return al_and(
                                                                                            xa_be_a64_ir_has_exact_op_p(
                                                                                              fp_sp2,
                                                                                              sexp(al_sym("ldur-x"), int64_t{3}, int64_t{29}, int64_t{-32})
                                                                                            ),
                                                                                            [&]() -> AlVal {
                                                                                              return xa_be_a64_ir_has_exact_op_p(
                                                                                                fp_ua,
                                                                                                sexp(al_sym("ldur-x"), int64_t{3}, int64_t{29}, int64_t{-32})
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
              );
            }
          );
        }
      );
    }
  );
}

/// Wave-2 Track B unit selftest part 2: cold-diamond segment and loop base hoisting (positive + hostile-negative).
// local
[[nodiscard]] AlVal xa_be_a64_wave2_selftest_b() {
  const auto sb_ok = xa_be_a64_w2_pp(
    sexp(
      sexp(al_sym("add-i"), int64_t{16}, int64_t{0}, int64_t{11}),
      sexp(al_sym("ldr-rx"), int64_t{2}, int64_t{16}, int64_t{3}, int64_t{0}),
      sexp(al_sym("cbz"), int64_t{2}, int64_t{20}),
      sexp(al_sym("lbl"), int64_t{10}),
      sexp(al_sym("add-i"), int64_t{16}, int64_t{0}, int64_t{11}),
      sexp(al_sym("ldr-rx"), int64_t{4}, int64_t{16}, int64_t{5}, int64_t{0}),
      sexp(al_sym("add-r"), int64_t{0}, int64_t{2}, int64_t{4}),
      sexp(al_sym("ret")),
      sexp(al_sym("lbl"), int64_t{20}),
      sexp(al_sym("add-r"), int64_t{2}, int64_t{2}, int64_t{6}),
      sexp(al_sym("cbnz"), int64_t{2}, int64_t{10}),
      sexp(al_sym("b"), int64_t{30}),
      sexp(al_sym("lbl"), int64_t{30}),
      sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
      sexp(al_sym("ret"))
    )
  );
  const auto sb_sk = xa_be_a64_w2_pp(
    sexp(
      sexp(al_sym("cbz"), int64_t{1}, int64_t{10}),
      sexp(al_sym("add-i"), int64_t{16}, int64_t{0}, int64_t{11}),
      sexp(al_sym("ldr-rx"), int64_t{2}, int64_t{16}, int64_t{3}, int64_t{0}),
      sexp(al_sym("lbl"), int64_t{10}),
      sexp(al_sym("add-i"), int64_t{16}, int64_t{0}, int64_t{11}),
      sexp(al_sym("ldr-rx"), int64_t{4}, int64_t{16}, int64_t{5}, int64_t{0}),
      sexp(al_sym("add-r"), int64_t{0}, int64_t{2}, int64_t{4}),
      sexp(al_sym("ret"))
    )
  );
  const auto sb_wb = xa_be_a64_w2_pp(
    sexp(
      sexp(al_sym("add-i"), int64_t{16}, int64_t{0}, int64_t{11}),
      sexp(al_sym("ldr-rx"), int64_t{2}, int64_t{16}, int64_t{3}, int64_t{0}),
      sexp(al_sym("cbz"), int64_t{2}, int64_t{20}),
      sexp(al_sym("lbl"), int64_t{10}),
      sexp(al_sym("add-i"), int64_t{16}, int64_t{0}, int64_t{11}),
      sexp(al_sym("ldr-rx"), int64_t{4}, int64_t{16}, int64_t{5}, int64_t{0}),
      sexp(al_sym("add-r"), int64_t{0}, int64_t{2}, int64_t{4}),
      sexp(al_sym("ret")),
      sexp(al_sym("lbl"), int64_t{20}),
      sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{8}),
      sexp(al_sym("b"), int64_t{10})
    )
  );
  const auto sb_fp = xa_be_a64_w2_pp(
    sexp(
      sexp(al_sym("add-i"), int64_t{16}, int64_t{0}, int64_t{11}),
      sexp(al_sym("ldr-rd"), int64_t{16}, int64_t{16}, int64_t{3}, int64_t{0}),
      sexp(al_sym("add-i"), int64_t{16}, int64_t{0}, int64_t{11}),
      sexp(al_sym("ldr-rd"), int64_t{17}, int64_t{16}, int64_t{5}, int64_t{0}),
      sexp(al_sym("mov-rr"), int64_t{0}, int64_t{16}),
      sexp(al_sym("ret"))
    )
  );
  const auto lh_cd = xa_be_a64_w2_pp(
    sexp(
      sexp(al_sym("movz"), int64_t{9}, int64_t{0}, int64_t{0}),
      sexp(al_sym("lbl"), int64_t{1}),
      sexp(al_sym("cmp-r"), int64_t{9}, int64_t{3}),
      sexp(al_sym("bcond"), "cs", int64_t{20}),
      sexp(al_sym("lbl"), int64_t{11}),
      sexp(al_sym("add-i"), int64_t{16}, int64_t{0}, int64_t{11}),
      sexp(al_sym("ldr-rx"), int64_t{2}, int64_t{16}, int64_t{9}, int64_t{0}),
      sexp(al_sym("add-r"), int64_t{4}, int64_t{4}, int64_t{2}),
      sexp(al_sym("add-i"), int64_t{9}, int64_t{9}, int64_t{1}),
      sexp(al_sym("cmp-i"), int64_t{9}, int64_t{100}),
      sexp(al_sym("bcond"), "lt", int64_t{1}),
      sexp(al_sym("mov-rr"), int64_t{0}, int64_t{4}),
      sexp(al_sym("ret")),
      sexp(al_sym("lbl"), int64_t{20}),
      sexp(al_sym("add-r"), int64_t{9}, int64_t{9}, int64_t{3}),
      sexp(al_sym("cmp-r"), int64_t{9}, int64_t{3}),
      sexp(al_sym("bcond"), "lo", int64_t{11}),
      sexp(al_sym("bl"), "rt_prim_oob"),
      sexp(al_sym("brk"), int64_t{0})
    )
  );
  return al_and(
    (!(al_truthy(xa_be_a64_ir_has_exact_op_p(
      sb_ok,
      sexp(al_sym("add-i"), int64_t{16}, int64_t{0}, int64_t{11})
    )))),
    [&]() -> AlVal {
      return al_and(
        xa_be_a64_ir_has_exact_op_p(
          sb_sk,
          sexp(al_sym("add-i"), int64_t{16}, int64_t{0}, int64_t{11})
        ),
        [&]() -> AlVal {
          return al_and(
            xa_be_a64_ir_has_exact_op_p(
              sb_wb,
              sexp(al_sym("add-i"), int64_t{16}, int64_t{0}, int64_t{11})
            ),
            [&]() -> AlVal {
              return al_and(
                xa_be_a64_ir_has_exact_op_p(
                  sb_fp,
                  sexp(al_sym("add-i"), int64_t{16}, int64_t{0}, int64_t{11})
                ),
                [&]() -> AlVal {
                  return (!(al_truthy(xa_be_a64_ir_has_exact_op_p(
                    lh_cd,
                    sexp(al_sym("add-i"), int64_t{16}, int64_t{0}, int64_t{11})
                  ))));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Run both parts of the Wave-2 Track B AArch64 unit selftest.
[[nodiscard]] AlVal xa_be_a64_wave2_selftest() {
  return al_and(
    xa_be_a64_wave2_selftest_a(),
    [&]() -> AlVal {
      return xa_be_a64_wave2_selftest_b();
    }
  );
}

/// Emit AArch64 VP8 32-bit big-endian bool refill (`rev w0, w0`) into MSB-aligned (x24=val, x26=bits, x23=src_p, x22=s_lim).
// local
[[nodiscard]] AlVal xa_r5a_vp8_refill(auto minb, auto leof, auto lbl, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("cmp-i"), int64_t{26}, minb), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("bcond"), "ge", lbl), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("cmp-r"), int64_t{23}, int64_t{22}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("bcond"), "hi", leof), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ldr-w"), int64_t{0}, int64_t{23}, int64_t{0}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("raw-u32"), int64_t{1522534400}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("movz"), int64_t{1}, int64_t{24}, int64_t{0}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("sub-r"), int64_t{1}, int64_t{1}, int64_t{26}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("lslv"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("orr-r"), int64_t{24}, int64_t{24}, int64_t{0}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("add-i"), int64_t{26}, int64_t{26}, int64_t{32}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("add-i"), int64_t{23}, int64_t{23}, int64_t{4}), _x_th_12);
  return al_cons(al_list(al_sym("lbl"), lbl), _x_th_13);
}

/// Emit single-branch ARMv8 VP8 bool bit decode using 1-cycle `clz w1, w25` (zero stack LUTs!).
/// Input: x0=prob (1..255); jumps to lzero on bit=0, falls through on bit=1. Clobbers x0, x1.
// local
[[nodiscard]] AlVal xa_r5a_vp8_bit_j0(auto lzero, auto lone, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("mul"), int64_t{0}, int64_t{0}, int64_t{25}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{8}, int64_t{63}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("ubfm"), int64_t{1}, int64_t{24}, int64_t{56}, int64_t{63}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("cmp-r"), int64_t{1}, int64_t{0}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("bcond"), "hi", lone), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("add-i"), int64_t{25}, int64_t{0}, int64_t{1}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("raw-u32"), int64_t{1522537249}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("sub-i"), int64_t{1}, int64_t{1}, int64_t{24}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("lslv"), int64_t{25}, int64_t{25}, int64_t{1}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("sub-i"), int64_t{25}, int64_t{25}, int64_t{1}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("lslv"), int64_t{24}, int64_t{24}, int64_t{1}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("sub-r"), int64_t{26}, int64_t{26}, int64_t{1}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(al_sym("b"), lzero), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(al_sym("lbl"), lone), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("sub-r"), int64_t{25}, int64_t{25}, int64_t{0}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{8}, int64_t{7}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("sub-r"), int64_t{24}, int64_t{24}, int64_t{0}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("raw-u32"), int64_t{1522537249}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("sub-i"), int64_t{1}, int64_t{1}, int64_t{24}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("lslv"), int64_t{25}, int64_t{25}, int64_t{1}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("sub-i"), int64_t{25}, int64_t{25}, int64_t{1}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("lslv"), int64_t{24}, int64_t{24}, int64_t{1}), _x_th_23);
  return al_cons(sexp(al_sym("sub-r"), int64_t{26}, int64_t{26}, int64_t{1}), _x_th_24);
}

/// Emit AArch64 whole-row VP8 Partition 0 intra-mode bool decoder `.Lr5a_vp8_p0` (`rt_r5_vp8_lpf_hw` bits16..19 == 9).
/// Entry: x0=0x90000|(send<<20), x1=v8tab, x2=s_base, x3=p0_off. Writes meta[mb_w*20] into v8tab[1456..], atomic top commit!
[[nodiscard]] AlVal xa_r5a_vp8_p0_row_onto(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vp8_p0"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{144}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("str-x"), int64_t{19}, int64_t{31}, int64_t{64}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("str-x"), int64_t{20}, int64_t{31}, int64_t{72}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("str-x"), int64_t{21}, int64_t{31}, int64_t{80}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("str-x"), int64_t{22}, int64_t{31}, int64_t{88}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("str-x"), int64_t{23}, int64_t{31}, int64_t{96}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("str-x"), int64_t{24}, int64_t{31}, int64_t{104}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("str-x"), int64_t{25}, int64_t{31}, int64_t{112}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("str-x"), int64_t{26}, int64_t{31}, int64_t{120}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("str-x"), int64_t{27}, int64_t{31}, int64_t{128}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("mov-rr"), int64_t{19}, int64_t{1}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("add-r"), int64_t{20}, int64_t{1}, int64_t{3}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("str-x"), int64_t{2}, int64_t{31}, int64_t{0}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{20}, int64_t{63}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("add-r"), int64_t{22}, int64_t{2}, int64_t{0}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("sub-i"), int64_t{22}, int64_t{22}, int64_t{4}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("ldr-x"), int64_t{23}, int64_t{20}, int64_t{0}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("add-r"), int64_t{23}, int64_t{23}, int64_t{2}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("ldr-x"), int64_t{24}, int64_t{20}, int64_t{8}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("ldr-x"), int64_t{25}, int64_t{20}, int64_t{16}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("sub-i"), int64_t{25}, int64_t{25}, int64_t{1}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("ldr-x"), int64_t{26}, int64_t{20}, int64_t{24}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("movn"), int64_t{1}, int64_t{6}, int64_t{0}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("cmp-r"), int64_t{26}, int64_t{1}), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr5ap_shi"), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("movz"), int64_t{24}, int64_t{0}, int64_t{0}), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("b"), ".Lr5ap_shd"), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_shi"), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("movz"), int64_t{1}, int64_t{56}, int64_t{0}), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("sub-r"), int64_t{1}, int64_t{1}, int64_t{26}), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("lslv"), int64_t{24}, int64_t{24}, int64_t{1}), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_shd"), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("str-x"), int64_t{23}, int64_t{31}, int64_t{24}), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("str-x"), int64_t{24}, int64_t{31}, int64_t{32}), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("str-x"), int64_t{25}, int64_t{31}, int64_t{40}), _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("str-x"), int64_t{26}, int64_t{31}, int64_t{48}), _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("ldr-x"), int64_t{27}, int64_t{20}, int64_t{32}), _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{20}, int64_t{40}), _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{8}), _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("str-w"), int64_t{31}, int64_t{31}, int64_t{60}), _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{31}, int64_t{16}), _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("add-i"), int64_t{21}, int64_t{19}, int64_t{1456}), _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_mlp"), _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{16}), _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{8}), _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("cmp-r"), int64_t{0}, int64_t{1}), _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5ap_ok"), _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{20}, int64_t{984}), _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = al_cons(sexp(al_sym("ldr-rw"), int64_t{7}, int64_t{6}, int64_t{0}, int64_t{1}), _x_th_50);
  [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("str-w"), int64_t{7}, int64_t{31}, int64_t{56}), _x_th_51);
  [[maybe_unused]] const auto _x_th_53 = xa_r5a_vp8_refill(int64_t{21}, ".Lr5ap_eof", ".Lr5ap_rfa", _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}), _x_th_53);
  [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{27}, int64_t{0}, int64_t{0}), _x_th_54);
  [[maybe_unused]] const auto _x_th_56 = al_cons(sexp(al_sym("cbz"), int64_t{0}, ".Lr5ap_segd"), _x_th_55);
  [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{27}, int64_t{16}, int64_t{23}), _x_th_56);
  [[maybe_unused]] const auto _x_th_58 = xa_r5a_vp8_bit_j0(".Lr5ap_sega", ".Lr5ap_psg", _x_th_57);
  [[maybe_unused]] const auto _x_th_59 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{27}, int64_t{32}, int64_t{39}), _x_th_58);
  [[maybe_unused]] const auto _x_th_60 = al_cons(sexp(al_sym("b"), ".Lr5ap_segb"), _x_th_59);
  [[maybe_unused]] const auto _x_th_61 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_sega"), _x_th_60);
  [[maybe_unused]] const auto _x_th_62 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{27}, int64_t{24}, int64_t{31}), _x_th_61);
  [[maybe_unused]] const auto _x_th_63 = xa_r5a_vp8_bit_j0(".Lr5ap_sga", ".Lr5ap_psa", _x_th_62);
  [[maybe_unused]] const auto _x_th_64 = al_cons(sexp(al_sym("movz"), int64_t{2}, int64_t{1}, int64_t{0}), _x_th_63);
  [[maybe_unused]] const auto _x_th_65 = al_cons(sexp(al_sym("b"), ".Lr5ap_segd"), _x_th_64);
  [[maybe_unused]] const auto _x_th_66 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_sga"), _x_th_65);
  [[maybe_unused]] const auto _x_th_67 = al_cons(sexp(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}), _x_th_66);
  [[maybe_unused]] const auto _x_th_68 = al_cons(sexp(al_sym("b"), ".Lr5ap_segd"), _x_th_67);
  [[maybe_unused]] const auto _x_th_69 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_segb"), _x_th_68);
  [[maybe_unused]] const auto _x_th_70 = xa_r5a_vp8_bit_j0(".Lr5ap_sgb", ".Lr5ap_psb", _x_th_69);
  [[maybe_unused]] const auto _x_th_71 = al_cons(sexp(al_sym("movz"), int64_t{2}, int64_t{3}, int64_t{0}), _x_th_70);
  [[maybe_unused]] const auto _x_th_72 = al_cons(sexp(al_sym("b"), ".Lr5ap_segd"), _x_th_71);
  [[maybe_unused]] const auto _x_th_73 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_sgb"), _x_th_72);
  [[maybe_unused]] const auto _x_th_74 = al_cons(sexp(al_sym("movz"), int64_t{2}, int64_t{2}, int64_t{0}), _x_th_73);
  [[maybe_unused]] const auto _x_th_75 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_segd"), _x_th_74);
  [[maybe_unused]] const auto _x_th_76 = al_cons(sexp(al_sym("str-b"), int64_t{2}, int64_t{21}, int64_t{0}), _x_th_75);
  [[maybe_unused]] const auto _x_th_77 = al_cons(sexp(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}), _x_th_76);
  [[maybe_unused]] const auto _x_th_78 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{27}, int64_t{1}, int64_t{1}), _x_th_77);
  [[maybe_unused]] const auto _x_th_79 = al_cons(sexp(al_sym("cbz"), int64_t{0}, ".Lr5ap_skd"), _x_th_78);
  [[maybe_unused]] const auto _x_th_80 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{27}, int64_t{8}, int64_t{15}), _x_th_79);
  [[maybe_unused]] const auto _x_th_81 = xa_r5a_vp8_bit_j0(".Lr5ap_skz", ".Lr5ap_psk", _x_th_80);
  [[maybe_unused]] const auto _x_th_82 = al_cons(sexp(al_sym("movz"), int64_t{2}, int64_t{1}, int64_t{0}), _x_th_81);
  [[maybe_unused]] const auto _x_th_83 = al_cons(sexp(al_sym("b"), ".Lr5ap_skd"), _x_th_82);
  [[maybe_unused]] const auto _x_th_84 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_skz"), _x_th_83);
  [[maybe_unused]] const auto _x_th_85 = al_cons(sexp(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}), _x_th_84);
  [[maybe_unused]] const auto _x_th_86 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_skd"), _x_th_85);
  [[maybe_unused]] const auto _x_th_87 = al_cons(sexp(al_sym("str-b"), int64_t{2}, int64_t{21}, int64_t{1}), _x_th_86);
  [[maybe_unused]] const auto _x_th_88 = xa_r5a_vp8_refill(int64_t{21}, ".Lr5ap_eof", ".Lr5ap_rfy", _x_th_87);
  [[maybe_unused]] const auto _x_th_89 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{145}, int64_t{0}), _x_th_88);
  [[maybe_unused]] const auto _x_th_90 = xa_r5a_vp8_bit_j0(".Lr5ap_i4", ".Lr5ap_pym", _x_th_89);
  [[maybe_unused]] const auto _x_th_91 = al_cons(sexp(al_sym("str-b"), int64_t{31}, int64_t{21}, int64_t{2}), _x_th_90);
  [[maybe_unused]] const auto _x_th_92 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{156}, int64_t{0}), _x_th_91);
  [[maybe_unused]] const auto _x_th_93 = xa_r5a_vp8_bit_j0(".Lr5ap_yma", ".Lr5ap_pya", _x_th_92);
  [[maybe_unused]] const auto _x_th_94 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{128}, int64_t{0}), _x_th_93);
  [[maybe_unused]] const auto _x_th_95 = al_cons(sexp(al_sym("b"), ".Lr5ap_ymb"), _x_th_94);
  [[maybe_unused]] const auto _x_th_96 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_yma"), _x_th_95);
  [[maybe_unused]] const auto _x_th_97 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{163}, int64_t{0}), _x_th_96);
  [[maybe_unused]] const auto _x_th_98 = xa_r5a_vp8_bit_j0(".Lr5ap_ymz", ".Lr5ap_pyb", _x_th_97);
  [[maybe_unused]] const auto _x_th_99 = al_cons(sexp(al_sym("movz"), int64_t{2}, int64_t{2}, int64_t{0}), _x_th_98);
  [[maybe_unused]] const auto _x_th_100 = al_cons(sexp(al_sym("b"), ".Lr5ap_ymst"), _x_th_99);
  [[maybe_unused]] const auto _x_th_101 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_ymz"), _x_th_100);
  [[maybe_unused]] const auto _x_th_102 = al_cons(sexp(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}), _x_th_101);
  [[maybe_unused]] const auto _x_th_103 = al_cons(sexp(al_sym("b"), ".Lr5ap_ymst"), _x_th_102);
  [[maybe_unused]] const auto _x_th_104 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_ymb"), _x_th_103);
  [[maybe_unused]] const auto _x_th_105 = xa_r5a_vp8_bit_j0(".Lr5ap_ymc", ".Lr5ap_pyc", _x_th_104);
  [[maybe_unused]] const auto _x_th_106 = al_cons(sexp(al_sym("movz"), int64_t{2}, int64_t{1}, int64_t{0}), _x_th_105);
  [[maybe_unused]] const auto _x_th_107 = al_cons(sexp(al_sym("b"), ".Lr5ap_ymst"), _x_th_106);
  [[maybe_unused]] const auto _x_th_108 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_ymc"), _x_th_107);
  [[maybe_unused]] const auto _x_th_109 = al_cons(sexp(al_sym("movz"), int64_t{2}, int64_t{3}, int64_t{0}), _x_th_108);
  [[maybe_unused]] const auto _x_th_110 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_ymst"), _x_th_109);
  [[maybe_unused]] const auto _x_th_111 = al_cons(sexp(al_sym("str-b"), int64_t{2}, int64_t{21}, int64_t{4}), _x_th_110);
  [[maybe_unused]] const auto _x_th_112 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{2}, int64_t{2}, int64_t{2}, int64_t{8}), _x_th_111);
  [[maybe_unused]] const auto _x_th_113 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{2}, int64_t{2}, int64_t{2}, int64_t{16}), _x_th_112);
  [[maybe_unused]] const auto _x_th_114 = al_cons(sexp(al_sym("str-w"), int64_t{2}, int64_t{31}, int64_t{60}), _x_th_113);
  [[maybe_unused]] const auto _x_th_115 = al_cons(sexp(al_sym("b"), ".Lr5ap_uv"), _x_th_114);
  [[maybe_unused]] const auto _x_th_116 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_i4"), _x_th_115);
  [[maybe_unused]] const auto _x_th_117 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_116);
  [[maybe_unused]] const auto _x_th_118 = al_cons(sexp(al_sym("str-b"), int64_t{0}, int64_t{21}, int64_t{2}), _x_th_117);
  [[maybe_unused]] const auto _x_th_119 = al_cons(sexp(al_sym("movz"), int64_t{8}, int64_t{0}, int64_t{0}), _x_th_118);
  [[maybe_unused]] const auto _x_th_120 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_blp"), _x_th_119);
  [[maybe_unused]] const auto _x_th_121 = al_cons(sexp(al_sym("cmp-i"), int64_t{8}, int64_t{16}), _x_th_120);
  [[maybe_unused]] const auto _x_th_122 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5ap_uv"), _x_th_121);
  [[maybe_unused]] const auto _x_th_123 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{8}, int64_t{0}, int64_t{1}), _x_th_122);
  [[maybe_unused]] const auto _x_th_124 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{31}, int64_t{56}), _x_th_123);
  [[maybe_unused]] const auto _x_th_125 = al_cons(sexp(al_sym("ldr-rb"), int64_t{7}, int64_t{6}, int64_t{0}, int64_t{0}), _x_th_124);
  [[maybe_unused]] const auto _x_th_126 = al_cons(sexp(al_sym("cbnz"), int64_t{0}, ".Lr5ap_lmok"), _x_th_125);
  [[maybe_unused]] const auto _x_th_127 = al_cons(sexp(al_sym("ubfm"), int64_t{1}, int64_t{8}, int64_t{2}, int64_t{3}), _x_th_126);
  [[maybe_unused]] const auto _x_th_128 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{31}, int64_t{60}), _x_th_127);
  [[maybe_unused]] const auto _x_th_129 = al_cons(sexp(al_sym("ldr-rb"), int64_t{9}, int64_t{6}, int64_t{1}, int64_t{0}), _x_th_128);
  [[maybe_unused]] const auto _x_th_130 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_lmok"), _x_th_129);
  [[maybe_unused]] const auto _x_th_131 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{0}, int64_t{7}, int64_t{7}, int64_t{2}), _x_th_130);
  [[maybe_unused]] const auto _x_th_132 = al_cons(sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_131);
  [[maybe_unused]] const auto _x_th_133 = al_cons(sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{9}), _x_th_132);
  [[maybe_unused]] const auto _x_th_134 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{7}, int64_t{0}, int64_t{0}, int64_t{3}), _x_th_133);
  [[maybe_unused]] const auto _x_th_135 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{20}), _x_th_134);
  [[maybe_unused]] const auto _x_th_136 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{7}, int64_t{64}), _x_th_135);
  [[maybe_unused]] const auto _x_th_137 = xa_r5a_vp8_refill(int64_t{8}, ".Lr5ap_eof", ".Lr5ap_rf0", _x_th_136);
  [[maybe_unused]] const auto _x_th_138 = al_cons(sexp(al_sym("ldr-b"), int64_t{0}, int64_t{7}, int64_t{0}), _x_th_137);
  [[maybe_unused]] const auto _x_th_139 = xa_r5a_vp8_bit_j0(".Lr5ap_bmdc", ".Lr5ap_pb0", _x_th_138);
  [[maybe_unused]] const auto _x_th_140 = al_cons(sexp(al_sym("movz"), int64_t{10}, int64_t{1}, int64_t{0}), _x_th_139);
  [[maybe_unused]] const auto _x_th_141 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_tlp"), _x_th_140);
  [[maybe_unused]] const auto _x_th_142 = xa_r5a_vp8_refill(int64_t{8}, ".Lr5ap_eof", ".Lr5ap_rfb", _x_th_141);
  [[maybe_unused]] const auto _x_th_143 = al_cons(sexp(al_sym("ldr-rb"), int64_t{0}, int64_t{7}, int64_t{10}, int64_t{0}), _x_th_142);
  [[maybe_unused]] const auto _x_th_144 = xa_r5a_vp8_bit_j0(".Lr5ap_bmz", ".Lr5ap_bmo", _x_th_143);
  [[maybe_unused]] const auto _x_th_145 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{20}, int64_t{965}), _x_th_144);
  [[maybe_unused]] const auto _x_th_146 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{6}, int64_t{6}, int64_t{10}, int64_t{1}), _x_th_145);
  [[maybe_unused]] const auto _x_th_147 = al_cons(sexp(al_sym("ldr-b"), int64_t{10}, int64_t{6}, int64_t{0}), _x_th_146);
  [[maybe_unused]] const auto _x_th_148 = al_cons(sexp(al_sym("b"), ".Lr5ap_bmg"), _x_th_147);
  [[maybe_unused]] const auto _x_th_149 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_bmz"), _x_th_148);
  [[maybe_unused]] const auto _x_th_150 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{20}, int64_t{964}), _x_th_149);
  [[maybe_unused]] const auto _x_th_151 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{6}, int64_t{6}, int64_t{10}, int64_t{1}), _x_th_150);
  [[maybe_unused]] const auto _x_th_152 = al_cons(sexp(al_sym("ldr-b"), int64_t{10}, int64_t{6}, int64_t{0}), _x_th_151);
  [[maybe_unused]] const auto _x_th_153 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_bmg"), _x_th_152);
  [[maybe_unused]] const auto _x_th_154 = al_cons(sexp(al_sym("sbfm"), int64_t{10}, int64_t{10}, int64_t{0}, int64_t{7}), _x_th_153);
  [[maybe_unused]] const auto _x_th_155 = al_cons(sexp(al_sym("cmp-i"), int64_t{10}, int64_t{0}), _x_th_154);
  [[maybe_unused]] const auto _x_th_156 = al_cons(sexp(al_sym("bcond"), "gt", ".Lr5ap_tlp"), _x_th_155);
  [[maybe_unused]] const auto _x_th_157 = al_cons(sexp(al_sym("sub-r"), int64_t{9}, int64_t{31}, int64_t{10}), _x_th_156);
  [[maybe_unused]] const auto _x_th_158 = al_cons(sexp(al_sym("b"), ".Lr5ap_bmst"), _x_th_157);
  [[maybe_unused]] const auto _x_th_159 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_bmdc"), _x_th_158);
  [[maybe_unused]] const auto _x_th_160 = al_cons(sexp(al_sym("movz"), int64_t{9}, int64_t{0}, int64_t{0}), _x_th_159);
  [[maybe_unused]] const auto _x_th_161 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_bmst"), _x_th_160);
  [[maybe_unused]] const auto _x_th_162 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{21}, int64_t{4}), _x_th_161);
  [[maybe_unused]] const auto _x_th_163 = al_cons(sexp(al_sym("str-rb"), int64_t{9}, int64_t{6}, int64_t{8}, int64_t{0}), _x_th_162);
  [[maybe_unused]] const auto _x_th_164 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{8}, int64_t{0}, int64_t{1}), _x_th_163);
  [[maybe_unused]] const auto _x_th_165 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{31}, int64_t{56}), _x_th_164);
  [[maybe_unused]] const auto _x_th_166 = al_cons(sexp(al_sym("str-rb"), int64_t{9}, int64_t{6}, int64_t{0}, int64_t{0}), _x_th_165);
  [[maybe_unused]] const auto _x_th_167 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{3}), _x_th_166);
  [[maybe_unused]] const auto _x_th_168 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5ap_bnx"), _x_th_167);
  [[maybe_unused]] const auto _x_th_169 = al_cons(sexp(al_sym("ubfm"), int64_t{1}, int64_t{8}, int64_t{2}, int64_t{3}), _x_th_168);
  [[maybe_unused]] const auto _x_th_170 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{31}, int64_t{60}), _x_th_169);
  [[maybe_unused]] const auto _x_th_171 = al_cons(sexp(al_sym("str-rb"), int64_t{9}, int64_t{6}, int64_t{1}, int64_t{0}), _x_th_170);
  [[maybe_unused]] const auto _x_th_172 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_bnx"), _x_th_171);
  [[maybe_unused]] const auto _x_th_173 = al_cons(sexp(al_sym("add-i"), int64_t{8}, int64_t{8}, int64_t{1}), _x_th_172);
  [[maybe_unused]] const auto _x_th_174 = al_cons(sexp(al_sym("b"), ".Lr5ap_blp"), _x_th_173);
  [[maybe_unused]] const auto _x_th_175 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_uv"), _x_th_174);
  [[maybe_unused]] const auto _x_th_176 = xa_r5a_vp8_refill(int64_t{21}, ".Lr5ap_eof", ".Lr5ap_rfc", _x_th_175);
  [[maybe_unused]] const auto _x_th_177 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{142}, int64_t{0}), _x_th_176);
  [[maybe_unused]] const auto _x_th_178 = xa_r5a_vp8_bit_j0(".Lr5ap_uvz", ".Lr5ap_pua", _x_th_177);
  [[maybe_unused]] const auto _x_th_179 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{114}, int64_t{0}), _x_th_178);
  [[maybe_unused]] const auto _x_th_180 = xa_r5a_vp8_bit_j0(".Lr5ap_uvv", ".Lr5ap_pub", _x_th_179);
  [[maybe_unused]] const auto _x_th_181 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{183}, int64_t{0}), _x_th_180);
  [[maybe_unused]] const auto _x_th_182 = xa_r5a_vp8_bit_j0(".Lr5ap_uvh", ".Lr5ap_puc", _x_th_181);
  [[maybe_unused]] const auto _x_th_183 = al_cons(sexp(al_sym("movz"), int64_t{2}, int64_t{1}, int64_t{0}), _x_th_182);
  [[maybe_unused]] const auto _x_th_184 = al_cons(sexp(al_sym("b"), ".Lr5ap_uvst"), _x_th_183);
  [[maybe_unused]] const auto _x_th_185 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_uvz"), _x_th_184);
  [[maybe_unused]] const auto _x_th_186 = al_cons(sexp(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}), _x_th_185);
  [[maybe_unused]] const auto _x_th_187 = al_cons(sexp(al_sym("b"), ".Lr5ap_uvst"), _x_th_186);
  [[maybe_unused]] const auto _x_th_188 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_uvv"), _x_th_187);
  [[maybe_unused]] const auto _x_th_189 = al_cons(sexp(al_sym("movz"), int64_t{2}, int64_t{2}, int64_t{0}), _x_th_188);
  [[maybe_unused]] const auto _x_th_190 = al_cons(sexp(al_sym("b"), ".Lr5ap_uvst"), _x_th_189);
  [[maybe_unused]] const auto _x_th_191 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_uvh"), _x_th_190);
  [[maybe_unused]] const auto _x_th_192 = al_cons(sexp(al_sym("movz"), int64_t{2}, int64_t{3}, int64_t{0}), _x_th_191);
  [[maybe_unused]] const auto _x_th_193 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_uvst"), _x_th_192);
  [[maybe_unused]] const auto _x_th_194 = al_cons(sexp(al_sym("str-b"), int64_t{2}, int64_t{21}, int64_t{3}), _x_th_193);
  [[maybe_unused]] const auto _x_th_195 = al_cons(sexp(al_sym("add-i"), int64_t{21}, int64_t{21}, int64_t{20}), _x_th_194);
  [[maybe_unused]] const auto _x_th_196 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{16}), _x_th_195);
  [[maybe_unused]] const auto _x_th_197 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_196);
  [[maybe_unused]] const auto _x_th_198 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{16}), _x_th_197);
  [[maybe_unused]] const auto _x_th_199 = al_cons(sexp(al_sym("b"), ".Lr5ap_mlp"), _x_th_198);
  [[maybe_unused]] const auto _x_th_200 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_eof"), _x_th_199);
  [[maybe_unused]] const auto _x_th_201 = al_cons(sexp(al_sym("ldr-x"), int64_t{23}, int64_t{31}, int64_t{24}), _x_th_200);
  [[maybe_unused]] const auto _x_th_202 = al_cons(sexp(al_sym("ldr-x"), int64_t{24}, int64_t{31}, int64_t{32}), _x_th_201);
  [[maybe_unused]] const auto _x_th_203 = al_cons(sexp(al_sym("ldr-x"), int64_t{25}, int64_t{31}, int64_t{40}), _x_th_202);
  [[maybe_unused]] const auto _x_th_204 = al_cons(sexp(al_sym("ldr-x"), int64_t{26}, int64_t{31}, int64_t{48}), _x_th_203);
  [[maybe_unused]] const auto _x_th_205 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{2}, int64_t{0}), _x_th_204);
  [[maybe_unused]] const auto _x_th_206 = al_cons(sexp(al_sym("b"), ".Lr5ap_fin"), _x_th_205);
  [[maybe_unused]] const auto _x_th_207 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_ok"), _x_th_206);
  [[maybe_unused]] const auto _x_th_208 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_207);
  [[maybe_unused]] const auto _x_th_209 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{8}), _x_th_208);
  [[maybe_unused]] const auto _x_th_210 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{19}, int64_t{1456}), _x_th_209);
  [[maybe_unused]] const auto _x_th_211 = al_cons(sexp(al_sym("add-i"), int64_t{8}, int64_t{20}, int64_t{984}), _x_th_210);
  [[maybe_unused]] const auto _x_th_212 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_cmtlp"), _x_th_211);
  [[maybe_unused]] const auto _x_th_213 = al_cons(sexp(al_sym("cmp-r"), int64_t{0}, int64_t{1}), _x_th_212);
  [[maybe_unused]] const auto _x_th_214 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5ap_cmtdn"), _x_th_213);
  [[maybe_unused]] const auto _x_th_215 = al_cons(sexp(al_sym("ldr-b"), int64_t{2}, int64_t{6}, int64_t{2}), _x_th_214);
  [[maybe_unused]] const auto _x_th_216 = al_cons(sexp(al_sym("cbnz"), int64_t{2}, ".Lr5ap_cmti"), _x_th_215);
  [[maybe_unused]] const auto _x_th_217 = al_cons(sexp(al_sym("ldr-b"), int64_t{2}, int64_t{6}, int64_t{4}), _x_th_216);
  [[maybe_unused]] const auto _x_th_218 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{2}, int64_t{2}, int64_t{2}, int64_t{8}), _x_th_217);
  [[maybe_unused]] const auto _x_th_219 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{2}, int64_t{2}, int64_t{2}, int64_t{16}), _x_th_218);
  [[maybe_unused]] const auto _x_th_220 = al_cons(sexp(al_sym("b"), ".Lr5ap_cmtst"), _x_th_219);
  [[maybe_unused]] const auto _x_th_221 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_cmti"), _x_th_220);
  [[maybe_unused]] const auto _x_th_222 = al_cons(sexp(al_sym("ldr-w"), int64_t{2}, int64_t{6}, int64_t{16}), _x_th_221);
  [[maybe_unused]] const auto _x_th_223 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_cmtst"), _x_th_222);
  [[maybe_unused]] const auto _x_th_224 = al_cons(sexp(al_sym("str-w"), int64_t{2}, int64_t{8}, int64_t{0}), _x_th_223);
  [[maybe_unused]] const auto _x_th_225 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{6}, int64_t{20}), _x_th_224);
  [[maybe_unused]] const auto _x_th_226 = al_cons(sexp(al_sym("add-i"), int64_t{8}, int64_t{8}, int64_t{4}), _x_th_225);
  [[maybe_unused]] const auto _x_th_227 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_226);
  [[maybe_unused]] const auto _x_th_228 = al_cons(sexp(al_sym("b"), ".Lr5ap_cmtlp"), _x_th_227);
  [[maybe_unused]] const auto _x_th_229 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_cmtdn"), _x_th_228);
  [[maybe_unused]] const auto _x_th_230 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{1}, int64_t{0}), _x_th_229);
  [[maybe_unused]] const auto _x_th_231 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_fin"), _x_th_230);
  [[maybe_unused]] const auto _x_th_232 = al_cons(sexp(al_sym("movn"), int64_t{1}, int64_t{6}, int64_t{0}), _x_th_231);
  [[maybe_unused]] const auto _x_th_233 = al_cons(sexp(al_sym("cmp-r"), int64_t{26}, int64_t{1}), _x_th_232);
  [[maybe_unused]] const auto _x_th_234 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr5ap_sho"), _x_th_233);
  [[maybe_unused]] const auto _x_th_235 = al_cons(sexp(al_sym("movz"), int64_t{24}, int64_t{0}, int64_t{0}), _x_th_234);
  [[maybe_unused]] const auto _x_th_236 = al_cons(sexp(al_sym("b"), ".Lr5ap_shod"), _x_th_235);
  [[maybe_unused]] const auto _x_th_237 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_sho"), _x_th_236);
  [[maybe_unused]] const auto _x_th_238 = al_cons(sexp(al_sym("movz"), int64_t{1}, int64_t{56}, int64_t{0}), _x_th_237);
  [[maybe_unused]] const auto _x_th_239 = al_cons(sexp(al_sym("sub-r"), int64_t{1}, int64_t{1}, int64_t{26}), _x_th_238);
  [[maybe_unused]] const auto _x_th_240 = al_cons(sexp(al_sym("lsrv"), int64_t{24}, int64_t{24}, int64_t{1}), _x_th_239);
  [[maybe_unused]] const auto _x_th_241 = al_cons(sexp(al_sym("lbl"), ".Lr5ap_shod"), _x_th_240);
  [[maybe_unused]] const auto _x_th_242 = al_cons(sexp(al_sym("ldr-x"), int64_t{2}, int64_t{31}, int64_t{0}), _x_th_241);
  [[maybe_unused]] const auto _x_th_243 = al_cons(sexp(al_sym("sub-r"), int64_t{23}, int64_t{23}, int64_t{2}), _x_th_242);
  [[maybe_unused]] const auto _x_th_244 = al_cons(sexp(al_sym("add-i"), int64_t{25}, int64_t{25}, int64_t{1}), _x_th_243);
  [[maybe_unused]] const auto _x_th_245 = al_cons(sexp(al_sym("str-x"), int64_t{23}, int64_t{20}, int64_t{0}), _x_th_244);
  [[maybe_unused]] const auto _x_th_246 = al_cons(sexp(al_sym("str-x"), int64_t{24}, int64_t{20}, int64_t{8}), _x_th_245);
  [[maybe_unused]] const auto _x_th_247 = al_cons(sexp(al_sym("str-x"), int64_t{25}, int64_t{20}, int64_t{16}), _x_th_246);
  [[maybe_unused]] const auto _x_th_248 = al_cons(sexp(al_sym("str-x"), int64_t{26}, int64_t{20}, int64_t{24}), _x_th_247);
  [[maybe_unused]] const auto _x_th_249 = al_cons(sexp(al_sym("str-x"), int64_t{7}, int64_t{20}, int64_t{56}), _x_th_248);
  [[maybe_unused]] const auto _x_th_250 = al_cons(sexp(al_sym("ldr-x"), int64_t{19}, int64_t{31}, int64_t{64}), _x_th_249);
  [[maybe_unused]] const auto _x_th_251 = al_cons(sexp(al_sym("ldr-x"), int64_t{20}, int64_t{31}, int64_t{72}), _x_th_250);
  [[maybe_unused]] const auto _x_th_252 = al_cons(sexp(al_sym("ldr-x"), int64_t{21}, int64_t{31}, int64_t{80}), _x_th_251);
  [[maybe_unused]] const auto _x_th_253 = al_cons(sexp(al_sym("ldr-x"), int64_t{22}, int64_t{31}, int64_t{88}), _x_th_252);
  [[maybe_unused]] const auto _x_th_254 = al_cons(sexp(al_sym("ldr-x"), int64_t{23}, int64_t{31}, int64_t{96}), _x_th_253);
  [[maybe_unused]] const auto _x_th_255 = al_cons(sexp(al_sym("ldr-x"), int64_t{24}, int64_t{31}, int64_t{104}), _x_th_254);
  [[maybe_unused]] const auto _x_th_256 = al_cons(sexp(al_sym("ldr-x"), int64_t{25}, int64_t{31}, int64_t{112}), _x_th_255);
  [[maybe_unused]] const auto _x_th_257 = al_cons(sexp(al_sym("ldr-x"), int64_t{26}, int64_t{31}, int64_t{120}), _x_th_256);
  [[maybe_unused]] const auto _x_th_258 = al_cons(sexp(al_sym("ldr-x"), int64_t{27}, int64_t{31}, int64_t{128}), _x_th_257);
  [[maybe_unused]] const auto _x_th_259 = al_cons(sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{144}), _x_th_258);
  [[maybe_unused]] const auto _x_th_260 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_259);
  return al_cons(sexp(al_sym("b"), ".Lr5l_exit"), _x_th_260);
}

/// Emit AArch64 whole-plane / sliding-window VP8 NEON LPF `.Lr5a_vp8_lpfp` (`rt_r5_vp8_lpf_hw` bits16..19 == 11).
/// Calls `.Lr5l_sub` directly in registers (0 AIR FFI overhead per edge!), supports is_y=0/1 and paired U+V!
/// Entry: x0=0xB0000|(is_y<<20)|(mbw<<21)|(rows<<32)|(ft<<43)|(paired<<44), x1=base_p, x2=stride, x3=mp_b.
[[nodiscard]] AlVal xa_r5a_vp8_lpf_plane_onto(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vp8_lpfp"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{128}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("str-x"), int64_t{19}, int64_t{31}, int64_t{32}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("str-x"), int64_t{20}, int64_t{31}, int64_t{40}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("str-x"), int64_t{21}, int64_t{31}, int64_t{48}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("str-x"), int64_t{22}, int64_t{31}, int64_t{56}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("str-x"), int64_t{23}, int64_t{31}, int64_t{64}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("str-x"), int64_t{24}, int64_t{31}, int64_t{72}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("str-x"), int64_t{25}, int64_t{31}, int64_t{80}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("str-x"), int64_t{26}, int64_t{31}, int64_t{88}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("str-x"), int64_t{27}, int64_t{31}, int64_t{96}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("str-x"), int64_t{30}, int64_t{31}, int64_t{104}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("mov-rr"), int64_t{19}, int64_t{1}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("mov-rr"), int64_t{20}, int64_t{2}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("mov-rr"), int64_t{21}, int64_t{3}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("ubfm"), int64_t{22}, int64_t{0}, int64_t{20}, int64_t{20}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("add-i"), int64_t{22}, int64_t{22}, int64_t{1}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("ubfm"), int64_t{22}, int64_t{22}, int64_t{61}, int64_t{60}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("ubfm"), int64_t{23}, int64_t{0}, int64_t{21}, int64_t{31}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("ubfm"), int64_t{24}, int64_t{0}, int64_t{32}, int64_t{42}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("ubfm"), int64_t{25}, int64_t{0}, int64_t{43}, int64_t{43}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("ubfm"), int64_t{26}, int64_t{0}, int64_t{44}, int64_t{44}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("add-i"), int64_t{26}, int64_t{26}, int64_t{1}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("movz"), int64_t{27}, int64_t{0}, int64_t{0}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("lbl"), ".Lr5alp_pl"), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("cmp-r"), int64_t{27}, int64_t{26}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5alp_dn"), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("mul"), int64_t{6}, int64_t{22}, int64_t{20}), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{7}, int64_t{6}, int64_t{6}, int64_t{1}), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("mul"), int64_t{7}, int64_t{7}, int64_t{27}), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{19}, int64_t{7}), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("str-x"), int64_t{7}, int64_t{31}, int64_t{0}), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{31}, int64_t{8}), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("lbl"), ".Lr5alp_ylp"), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("ldr-x"), int64_t{6}, int64_t{31}, int64_t{8}), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("cmp-r"), int64_t{6}, int64_t{24}), _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5alp_pnx"), _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("mul"), int64_t{7}, int64_t{22}, int64_t{20}), _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("mul"), int64_t{7}, int64_t{7}, int64_t{6}), _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("ldr-x"), int64_t{8}, int64_t{31}, int64_t{0}), _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("add-r"), int64_t{8}, int64_t{8}, int64_t{7}), _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("str-x"), int64_t{8}, int64_t{31}, int64_t{16}), _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{31}, int64_t{24}), _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("lbl"), ".Lr5alp_xlp"), _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = al_cons(sexp(al_sym("ldr-x"), int64_t{6}, int64_t{31}, int64_t{24}), _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = al_cons(sexp(al_sym("cmp-r"), int64_t{6}, int64_t{23}), _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5alp_ynx"), _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = al_cons(sexp(al_sym("ldr-x"), int64_t{7}, int64_t{31}, int64_t{8}), _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = al_cons(sexp(al_sym("mul"), int64_t{7}, int64_t{7}, int64_t{23}), _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{6}), _x_th_50);
  [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{7}, int64_t{62}, int64_t{61}), _x_th_51);
  [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{21}, int64_t{7}), _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("ldr-b"), int64_t{8}, int64_t{7}, int64_t{0}), _x_th_53);
  [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("cbz"), int64_t{8}, ".Lr5alp_xnx"), _x_th_54);
  [[maybe_unused]] const auto _x_th_56 = al_cons(sexp(al_sym("ldr-b"), int64_t{9}, int64_t{7}, int64_t{1}), _x_th_55);
  [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("ldr-b"), int64_t{10}, int64_t{7}, int64_t{2}), _x_th_56);
  [[maybe_unused]] const auto _x_th_58 = al_cons(sexp(al_sym("ldr-b"), int64_t{11}, int64_t{7}, int64_t{3}), _x_th_57);
  [[maybe_unused]] const auto _x_th_59 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{12}, int64_t{9}, int64_t{8}, int64_t{1}), _x_th_58);
  [[maybe_unused]] const auto _x_th_60 = al_cons(sexp(al_sym("ubfm"), int64_t{13}, int64_t{12}, int64_t{48}, int64_t{47}), _x_th_59);
  [[maybe_unused]] const auto _x_th_61 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{13}, int64_t{13}, int64_t{9}, int64_t{8}), _x_th_60);
  [[maybe_unused]] const auto _x_th_62 = al_cons(sexp(al_sym("orr-r"), int64_t{13}, int64_t{13}, int64_t{10}), _x_th_61);
  [[maybe_unused]] const auto _x_th_63 = al_cons(sexp(al_sym("add-i"), int64_t{12}, int64_t{12}, int64_t{4}), _x_th_62);
  [[maybe_unused]] const auto _x_th_64 = al_cons(sexp(al_sym("ubfm"), int64_t{14}, int64_t{12}, int64_t{48}, int64_t{47}), _x_th_63);
  [[maybe_unused]] const auto _x_th_65 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{14}, int64_t{14}, int64_t{9}, int64_t{8}), _x_th_64);
  [[maybe_unused]] const auto _x_th_66 = al_cons(sexp(al_sym("orr-r"), int64_t{14}, int64_t{14}, int64_t{10}), _x_th_65);
  [[maybe_unused]] const auto _x_th_67 = al_cons(sexp(al_sym("ldr-x"), int64_t{15}, int64_t{31}, int64_t{16}), _x_th_66);
  [[maybe_unused]] const auto _x_th_68 = al_cons(sexp(al_sym("mul"), int64_t{6}, int64_t{6}, int64_t{22}), _x_th_67);
  [[maybe_unused]] const auto _x_th_69 = al_cons(sexp(al_sym("add-r"), int64_t{15}, int64_t{15}, int64_t{6}), _x_th_68);
  [[maybe_unused]] const auto _x_th_70 = al_cons(sexp(al_sym("str-x"), int64_t{15}, int64_t{31}, int64_t{112}), _x_th_69);
  [[maybe_unused]] const auto _x_th_71 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{13}, int64_t{13}, int64_t{14}, int64_t{24}), _x_th_70);
  [[maybe_unused]] const auto _x_th_72 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{13}, int64_t{13}, int64_t{11}, int64_t{48}), _x_th_71);
  [[maybe_unused]] const auto _x_th_73 = al_cons(sexp(al_sym("str-x"), int64_t{13}, int64_t{31}, int64_t{120}), _x_th_72);
  [[maybe_unused]] const auto _x_th_74 = al_cons(sexp(al_sym("ldr-x"), int64_t{6}, int64_t{31}, int64_t{24}), _x_th_73);
  [[maybe_unused]] const auto _x_th_75 = al_cons(sexp(al_sym("cbz"), int64_t{6}, ".Lr5alp_vi"), _x_th_74);
  [[maybe_unused]] const auto _x_th_76 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{22}, int64_t{60}, int64_t{59}), _x_th_75);
  [[maybe_unused]] const auto _x_th_77 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_76);
  [[maybe_unused]] const auto _x_th_78 = al_cons(sexp(al_sym("mov-rr"), int64_t{1}, int64_t{15}), _x_th_77);
  [[maybe_unused]] const auto _x_th_79 = al_cons(sexp(al_sym("mov-rr"), int64_t{2}, int64_t{20}), _x_th_78);
  [[maybe_unused]] const auto _x_th_80 = al_cons(sexp(al_sym("mov-rr"), int64_t{3}, int64_t{14}), _x_th_79);
  [[maybe_unused]] const auto _x_th_81 = al_cons(sexp(al_sym("bl"), ".Lr5l_sub"), _x_th_80);
  [[maybe_unused]] const auto _x_th_82 = al_cons(sexp(al_sym("lbl"), ".Lr5alp_vi"), _x_th_81);
  [[maybe_unused]] const auto _x_th_83 = al_cons(sexp(al_sym("ldr-x"), int64_t{13}, int64_t{31}, int64_t{120}), _x_th_82);
  [[maybe_unused]] const auto _x_th_84 = al_cons(sexp(al_sym("ubfm"), int64_t{11}, int64_t{13}, int64_t{48}, int64_t{55}), _x_th_83);
  [[maybe_unused]] const auto _x_th_85 = al_cons(sexp(al_sym("cbnz"), int64_t{11}, ".Lr5alp_hm"), _x_th_84);
  [[maybe_unused]] const auto _x_th_86 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{22}, int64_t{60}, int64_t{59}), _x_th_85);
  [[maybe_unused]] const auto _x_th_87 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{3}), _x_th_86);
  [[maybe_unused]] const auto _x_th_88 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{112}), _x_th_87);
  [[maybe_unused]] const auto _x_th_89 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{4}), _x_th_88);
  [[maybe_unused]] const auto _x_th_90 = al_cons(sexp(al_sym("mov-rr"), int64_t{2}, int64_t{20}), _x_th_89);
  [[maybe_unused]] const auto _x_th_91 = al_cons(sexp(al_sym("ubfm"), int64_t{3}, int64_t{13}, int64_t{0}, int64_t{23}), _x_th_90);
  [[maybe_unused]] const auto _x_th_92 = al_cons(sexp(al_sym("bl"), ".Lr5l_sub"), _x_th_91);
  [[maybe_unused]] const auto _x_th_93 = al_cons(sexp(al_sym("cmp-i"), int64_t{22}, int64_t{16}), _x_th_92);
  [[maybe_unused]] const auto _x_th_94 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5alp_hm"), _x_th_93);
  [[maybe_unused]] const auto _x_th_95 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{22}, int64_t{60}, int64_t{59}), _x_th_94);
  [[maybe_unused]] const auto _x_th_96 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{3}), _x_th_95);
  [[maybe_unused]] const auto _x_th_97 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{112}), _x_th_96);
  [[maybe_unused]] const auto _x_th_98 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{8}), _x_th_97);
  [[maybe_unused]] const auto _x_th_99 = al_cons(sexp(al_sym("mov-rr"), int64_t{2}, int64_t{20}), _x_th_98);
  [[maybe_unused]] const auto _x_th_100 = al_cons(sexp(al_sym("ldr-x"), int64_t{3}, int64_t{31}, int64_t{120}), _x_th_99);
  [[maybe_unused]] const auto _x_th_101 = al_cons(sexp(al_sym("ubfm"), int64_t{3}, int64_t{3}, int64_t{0}, int64_t{23}), _x_th_100);
  [[maybe_unused]] const auto _x_th_102 = al_cons(sexp(al_sym("bl"), ".Lr5l_sub"), _x_th_101);
  [[maybe_unused]] const auto _x_th_103 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{22}, int64_t{60}, int64_t{59}), _x_th_102);
  [[maybe_unused]] const auto _x_th_104 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{3}), _x_th_103);
  [[maybe_unused]] const auto _x_th_105 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{112}), _x_th_104);
  [[maybe_unused]] const auto _x_th_106 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{12}), _x_th_105);
  [[maybe_unused]] const auto _x_th_107 = al_cons(sexp(al_sym("mov-rr"), int64_t{2}, int64_t{20}), _x_th_106);
  [[maybe_unused]] const auto _x_th_108 = al_cons(sexp(al_sym("ldr-x"), int64_t{3}, int64_t{31}, int64_t{120}), _x_th_107);
  [[maybe_unused]] const auto _x_th_109 = al_cons(sexp(al_sym("ubfm"), int64_t{3}, int64_t{3}, int64_t{0}, int64_t{23}), _x_th_108);
  [[maybe_unused]] const auto _x_th_110 = al_cons(sexp(al_sym("bl"), ".Lr5l_sub"), _x_th_109);
  [[maybe_unused]] const auto _x_th_111 = al_cons(sexp(al_sym("lbl"), ".Lr5alp_hm"), _x_th_110);
  [[maybe_unused]] const auto _x_th_112 = al_cons(sexp(al_sym("ldr-x"), int64_t{6}, int64_t{31}, int64_t{8}), _x_th_111);
  [[maybe_unused]] const auto _x_th_113 = al_cons(sexp(al_sym("orr-r"), int64_t{6}, int64_t{6}, int64_t{25}), _x_th_112);
  [[maybe_unused]] const auto _x_th_114 = al_cons(sexp(al_sym("cbz"), int64_t{6}, ".Lr5alp_hi"), _x_th_113);
  [[maybe_unused]] const auto _x_th_115 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{22}, int64_t{60}, int64_t{59}), _x_th_114);
  [[maybe_unused]] const auto _x_th_116 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{112}), _x_th_115);
  [[maybe_unused]] const auto _x_th_117 = al_cons(sexp(al_sym("mov-rr"), int64_t{2}, int64_t{20}), _x_th_116);
  [[maybe_unused]] const auto _x_th_118 = al_cons(sexp(al_sym("ldr-x"), int64_t{3}, int64_t{31}, int64_t{120}), _x_th_117);
  [[maybe_unused]] const auto _x_th_119 = al_cons(sexp(al_sym("ubfm"), int64_t{3}, int64_t{3}, int64_t{24}, int64_t{47}), _x_th_118);
  [[maybe_unused]] const auto _x_th_120 = al_cons(sexp(al_sym("bl"), ".Lr5l_sub"), _x_th_119);
  [[maybe_unused]] const auto _x_th_121 = al_cons(sexp(al_sym("lbl"), ".Lr5alp_hi"), _x_th_120);
  [[maybe_unused]] const auto _x_th_122 = al_cons(sexp(al_sym("ldr-x"), int64_t{13}, int64_t{31}, int64_t{120}), _x_th_121);
  [[maybe_unused]] const auto _x_th_123 = al_cons(sexp(al_sym("ubfm"), int64_t{11}, int64_t{13}, int64_t{48}, int64_t{55}), _x_th_122);
  [[maybe_unused]] const auto _x_th_124 = al_cons(sexp(al_sym("cbnz"), int64_t{11}, ".Lr5alp_xnx"), _x_th_123);
  [[maybe_unused]] const auto _x_th_125 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{22}, int64_t{60}, int64_t{59}), _x_th_124);
  [[maybe_unused]] const auto _x_th_126 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{2}), _x_th_125);
  [[maybe_unused]] const auto _x_th_127 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{112}), _x_th_126);
  [[maybe_unused]] const auto _x_th_128 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{1}, int64_t{1}, int64_t{20}, int64_t{2}), _x_th_127);
  [[maybe_unused]] const auto _x_th_129 = al_cons(sexp(al_sym("mov-rr"), int64_t{2}, int64_t{20}), _x_th_128);
  [[maybe_unused]] const auto _x_th_130 = al_cons(sexp(al_sym("ubfm"), int64_t{3}, int64_t{13}, int64_t{0}, int64_t{23}), _x_th_129);
  [[maybe_unused]] const auto _x_th_131 = al_cons(sexp(al_sym("bl"), ".Lr5l_sub"), _x_th_130);
  [[maybe_unused]] const auto _x_th_132 = al_cons(sexp(al_sym("cmp-i"), int64_t{22}, int64_t{16}), _x_th_131);
  [[maybe_unused]] const auto _x_th_133 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5alp_xnx"), _x_th_132);
  [[maybe_unused]] const auto _x_th_134 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{22}, int64_t{60}, int64_t{59}), _x_th_133);
  [[maybe_unused]] const auto _x_th_135 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{2}), _x_th_134);
  [[maybe_unused]] const auto _x_th_136 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{112}), _x_th_135);
  [[maybe_unused]] const auto _x_th_137 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{1}, int64_t{1}, int64_t{20}, int64_t{3}), _x_th_136);
  [[maybe_unused]] const auto _x_th_138 = al_cons(sexp(al_sym("mov-rr"), int64_t{2}, int64_t{20}), _x_th_137);
  [[maybe_unused]] const auto _x_th_139 = al_cons(sexp(al_sym("ldr-x"), int64_t{3}, int64_t{31}, int64_t{120}), _x_th_138);
  [[maybe_unused]] const auto _x_th_140 = al_cons(sexp(al_sym("ubfm"), int64_t{3}, int64_t{3}, int64_t{0}, int64_t{23}), _x_th_139);
  [[maybe_unused]] const auto _x_th_141 = al_cons(sexp(al_sym("bl"), ".Lr5l_sub"), _x_th_140);
  [[maybe_unused]] const auto _x_th_142 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{22}, int64_t{60}, int64_t{59}), _x_th_141);
  [[maybe_unused]] const auto _x_th_143 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{2}), _x_th_142);
  [[maybe_unused]] const auto _x_th_144 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{112}), _x_th_143);
  [[maybe_unused]] const auto _x_th_145 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{1}, int64_t{1}, int64_t{20}, int64_t{3}), _x_th_144);
  [[maybe_unused]] const auto _x_th_146 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{1}, int64_t{1}, int64_t{20}, int64_t{2}), _x_th_145);
  [[maybe_unused]] const auto _x_th_147 = al_cons(sexp(al_sym("mov-rr"), int64_t{2}, int64_t{20}), _x_th_146);
  [[maybe_unused]] const auto _x_th_148 = al_cons(sexp(al_sym("ldr-x"), int64_t{3}, int64_t{31}, int64_t{120}), _x_th_147);
  [[maybe_unused]] const auto _x_th_149 = al_cons(sexp(al_sym("ubfm"), int64_t{3}, int64_t{3}, int64_t{0}, int64_t{23}), _x_th_148);
  [[maybe_unused]] const auto _x_th_150 = al_cons(sexp(al_sym("bl"), ".Lr5l_sub"), _x_th_149);
  [[maybe_unused]] const auto _x_th_151 = al_cons(sexp(al_sym("lbl"), ".Lr5alp_xnx"), _x_th_150);
  [[maybe_unused]] const auto _x_th_152 = al_cons(sexp(al_sym("ldr-x"), int64_t{6}, int64_t{31}, int64_t{24}), _x_th_151);
  [[maybe_unused]] const auto _x_th_153 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{6}, int64_t{1}), _x_th_152);
  [[maybe_unused]] const auto _x_th_154 = al_cons(sexp(al_sym("str-x"), int64_t{6}, int64_t{31}, int64_t{24}), _x_th_153);
  [[maybe_unused]] const auto _x_th_155 = al_cons(sexp(al_sym("b"), ".Lr5alp_xlp"), _x_th_154);
  [[maybe_unused]] const auto _x_th_156 = al_cons(sexp(al_sym("lbl"), ".Lr5alp_ynx"), _x_th_155);
  [[maybe_unused]] const auto _x_th_157 = al_cons(sexp(al_sym("ldr-x"), int64_t{6}, int64_t{31}, int64_t{8}), _x_th_156);
  [[maybe_unused]] const auto _x_th_158 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{6}, int64_t{1}), _x_th_157);
  [[maybe_unused]] const auto _x_th_159 = al_cons(sexp(al_sym("str-x"), int64_t{6}, int64_t{31}, int64_t{8}), _x_th_158);
  [[maybe_unused]] const auto _x_th_160 = al_cons(sexp(al_sym("b"), ".Lr5alp_ylp"), _x_th_159);
  [[maybe_unused]] const auto _x_th_161 = al_cons(sexp(al_sym("lbl"), ".Lr5alp_pnx"), _x_th_160);
  [[maybe_unused]] const auto _x_th_162 = al_cons(sexp(al_sym("add-i"), int64_t{27}, int64_t{27}, int64_t{1}), _x_th_161);
  [[maybe_unused]] const auto _x_th_163 = al_cons(sexp(al_sym("b"), ".Lr5alp_pl"), _x_th_162);
  [[maybe_unused]] const auto _x_th_164 = al_cons(sexp(al_sym("lbl"), ".Lr5alp_dn"), _x_th_163);
  [[maybe_unused]] const auto _x_th_165 = al_cons(sexp(al_sym("ldr-x"), int64_t{19}, int64_t{31}, int64_t{32}), _x_th_164);
  [[maybe_unused]] const auto _x_th_166 = al_cons(sexp(al_sym("ldr-x"), int64_t{20}, int64_t{31}, int64_t{40}), _x_th_165);
  [[maybe_unused]] const auto _x_th_167 = al_cons(sexp(al_sym("ldr-x"), int64_t{21}, int64_t{31}, int64_t{48}), _x_th_166);
  [[maybe_unused]] const auto _x_th_168 = al_cons(sexp(al_sym("ldr-x"), int64_t{22}, int64_t{31}, int64_t{56}), _x_th_167);
  [[maybe_unused]] const auto _x_th_169 = al_cons(sexp(al_sym("ldr-x"), int64_t{23}, int64_t{31}, int64_t{64}), _x_th_168);
  [[maybe_unused]] const auto _x_th_170 = al_cons(sexp(al_sym("ldr-x"), int64_t{24}, int64_t{31}, int64_t{72}), _x_th_169);
  [[maybe_unused]] const auto _x_th_171 = al_cons(sexp(al_sym("ldr-x"), int64_t{25}, int64_t{31}, int64_t{80}), _x_th_170);
  [[maybe_unused]] const auto _x_th_172 = al_cons(sexp(al_sym("ldr-x"), int64_t{26}, int64_t{31}, int64_t{88}), _x_th_171);
  [[maybe_unused]] const auto _x_th_173 = al_cons(sexp(al_sym("ldr-x"), int64_t{27}, int64_t{31}, int64_t{96}), _x_th_172);
  [[maybe_unused]] const auto _x_th_174 = al_cons(sexp(al_sym("ldr-x"), int64_t{30}, int64_t{31}, int64_t{104}), _x_th_173);
  [[maybe_unused]] const auto _x_th_175 = al_cons(sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{128}), _x_th_174);
  [[maybe_unused]] const auto _x_th_176 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_175);
  return al_cons(sexp(al_sym("b"), ".Lr5l_exit"), _x_th_176);
}

/// Emit branchless ARMv8 VP8 bool bit decode returning 0/1 in x2 using 1-cycle `clz w1, w25`. Clobbers x0, x1, x2, x6.
// local
[[nodiscard]] AlVal xa_r5a_vp8_bool_val(auto pfx, auto acc) {
  const auto lo = al_cat(pfx, "_o");
  const auto ld = al_cat(pfx, "_d");
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("mul"), int64_t{0}, int64_t{0}, int64_t{25}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{8}, int64_t{63}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("ubfm"), int64_t{1}, int64_t{24}, int64_t{56}, int64_t{63}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("cmp-r"), int64_t{1}, int64_t{0}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("bcond"), "hi", lo), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("add-i"), int64_t{25}, int64_t{0}, int64_t{1}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("b"), ld), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("lbl"), lo), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("sub-r"), int64_t{25}, int64_t{25}, int64_t{0}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{8}, int64_t{7}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("sub-r"), int64_t{24}, int64_t{24}, int64_t{0}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("movz"), int64_t{2}, int64_t{1}, int64_t{0}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(al_sym("lbl"), ld), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("raw-u32"), int64_t{1522537249}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("sub-i"), int64_t{1}, int64_t{1}, int64_t{24}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("lslv"), int64_t{25}, int64_t{25}, int64_t{1}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("sub-i"), int64_t{25}, int64_t{25}, int64_t{1}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("lslv"), int64_t{24}, int64_t{24}, int64_t{1}), _x_th_20);
  return al_cons(sexp(al_sym("sub-r"), int64_t{26}, int64_t{26}, int64_t{1}), _x_th_21);
}

/// Emit exact RFC 6386 single-block VP8 token decoder `.Lr5a_vf_dec` (called by branch from Lr5a_vp8_res).
/// Inputs: x8=first_k(0/1), x9=ctx*11, x10=probs_base, x20=v8tab, x22=s_lim, x23=src_p, x24=val, x25=rng_m1, x26=bits.
/// Stack [sp+120]=cptr, [sp+128]=dq_dc, [sp+136]=dq_ac. Returns eob in x8 via `.Lr5a_vf_bret` (or jumps `.Lr5a_vf_eof`).
// local
[[nodiscard]] AlVal xa_r5a_vp8_dec_blk(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_dec"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_r5a_vp8_refill(int64_t{22}, ".Lr5a_vf_eof", ".Lr5a_vd_rff", _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{20}, int64_t{1328}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("ldr-rb"), int64_t{7}, int64_t{7}, int64_t{8}, int64_t{0}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{9}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{10}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("ldr-b"), int64_t{0}, int64_t{7}, int64_t{0}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_r5a_vp8_bit_j0(".Lr5a_vf_bret", ".Lr5a_vd_pzf", _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{120}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{1}, int64_t{0}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{1}, int64_t{8}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{1}, int64_t{16}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{1}, int64_t{24}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("b"), ".Lr5a_vd_cbpa"), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_cblp"), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("cmp-i"), int64_t{8}, int64_t{16}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5a_vf_bret"), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = xa_r5a_vp8_refill(int64_t{22}, ".Lr5a_vf_eof", ".Lr5a_vd_rfa", _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{20}, int64_t{1328}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("ldr-rb"), int64_t{7}, int64_t{7}, int64_t{8}, int64_t{0}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{9}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{10}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("ldr-b"), int64_t{0}, int64_t{7}, int64_t{0}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = xa_r5a_vp8_bit_j0(".Lr5a_vf_bret", ".Lr5a_vd_pza", _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_cbpa"), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("ldr-b"), int64_t{0}, int64_t{7}, int64_t{1}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbz", ".Lr5a_vd_pzb", _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("ldr-b"), int64_t{0}, int64_t{7}, int64_t{2}), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbone", ".Lr5a_vd_pzc", _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("movz"), int64_t{9}, int64_t{22}, int64_t{0}), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("b"), ".Lr5a_vd_cbgea"), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_cbz"), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("add-i"), int64_t{8}, int64_t{8}, int64_t{1}), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("cmp-i"), int64_t{8}, int64_t{16}), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5a_vf_bret"), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = xa_r5a_vp8_refill(int64_t{15}, ".Lr5a_vf_eof", ".Lr5a_vd_rfe", _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{20}, int64_t{1328}), _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("ldr-rb"), int64_t{7}, int64_t{7}, int64_t{8}, int64_t{0}), _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{10}), _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("b"), ".Lr5a_vd_cbpa"), _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_cbone"), _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("movz"), int64_t{9}, int64_t{11}, int64_t{0}), _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("ldr-x"), int64_t{11}, int64_t{31}, int64_t{136}), _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("cbnz"), int64_t{8}, ".Lr5a_vd_rfo"), _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = al_cons(sexp(al_sym("ldr-x"), int64_t{11}, int64_t{31}, int64_t{128}), _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = al_cons(sexp(al_sym("b"), ".Lr5a_vd_rfo"), _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_cbgea"), _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = xa_r5a_vp8_refill(int64_t{22}, ".Lr5a_vf_eof", ".Lr5a_vd_rfg", _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = al_cons(sexp(al_sym("ldr-b"), int64_t{0}, int64_t{7}, int64_t{3}), _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbtfa", ".Lr5a_vd_pda", _x_th_50);
  [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("b"), ".Lr5a_vd_cbgeb"), _x_th_51);
  [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_cbtfa"), _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("ldr-b"), int64_t{0}, int64_t{7}, int64_t{4}), _x_th_53);
  [[maybe_unused]] const auto _x_th_55 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbtw", ".Lr5a_vd_pdb", _x_th_54);
  [[maybe_unused]] const auto _x_th_56 = al_cons(sexp(al_sym("ldr-b"), int64_t{0}, int64_t{7}, int64_t{5}), _x_th_55);
  [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("b"), ".Lr5a_vd_cbtf"), _x_th_56);
  [[maybe_unused]] const auto _x_th_58 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_cbtw"), _x_th_57);
  [[maybe_unused]] const auto _x_th_59 = al_cons(sexp(al_sym("movz"), int64_t{11}, int64_t{2}, int64_t{0}), _x_th_58);
  [[maybe_unused]] const auto _x_th_60 = al_cons(sexp(al_sym("b"), ".Lr5a_vd_sign"), _x_th_59);
  [[maybe_unused]] const auto _x_th_61 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_cbtf"), _x_th_60);
  [[maybe_unused]] const auto _x_th_62 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbth", ".Lr5a_vd_pdc", _x_th_61);
  [[maybe_unused]] const auto _x_th_63 = al_cons(sexp(al_sym("movz"), int64_t{11}, int64_t{4}, int64_t{0}), _x_th_62);
  [[maybe_unused]] const auto _x_th_64 = al_cons(sexp(al_sym("b"), ".Lr5a_vd_sign"), _x_th_63);
  [[maybe_unused]] const auto _x_th_65 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_cbth"), _x_th_64);
  [[maybe_unused]] const auto _x_th_66 = al_cons(sexp(al_sym("movz"), int64_t{11}, int64_t{3}, int64_t{0}), _x_th_65);
  [[maybe_unused]] const auto _x_th_67 = al_cons(sexp(al_sym("b"), ".Lr5a_vd_sign"), _x_th_66);
  [[maybe_unused]] const auto _x_th_68 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_cbgeb"), _x_th_67);
  [[maybe_unused]] const auto _x_th_69 = xa_r5a_vp8_refill(int64_t{22}, ".Lr5a_vf_eof", ".Lr5a_vd_rfb", _x_th_68);
  [[maybe_unused]] const auto _x_th_70 = al_cons(sexp(al_sym("ldr-b"), int64_t{0}, int64_t{7}, int64_t{6}), _x_th_69);
  [[maybe_unused]] const auto _x_th_71 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbfx", ".Lr5a_vd_pdd", _x_th_70);
  [[maybe_unused]] const auto _x_th_72 = al_cons(sexp(al_sym("b"), ".Lr5a_vd_cbcat"), _x_th_71);
  [[maybe_unused]] const auto _x_th_73 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_cbfx"), _x_th_72);
  [[maybe_unused]] const auto _x_th_74 = al_cons(sexp(al_sym("ldr-b"), int64_t{0}, int64_t{7}, int64_t{7}), _x_th_73);
  [[maybe_unused]] const auto _x_th_75 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbfs", ".Lr5a_vd_pde", _x_th_74);
  [[maybe_unused]] const auto _x_th_76 = al_cons(sexp(al_sym("b"), ".Lr5a_vd_cbst"), _x_th_75);
  [[maybe_unused]] const auto _x_th_77 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_cbfs"), _x_th_76);
  [[maybe_unused]] const auto _x_th_78 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{159}, int64_t{0}), _x_th_77);
  [[maybe_unused]] const auto _x_th_79 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbfv", ".Lr5a_vd_pdf", _x_th_78);
  [[maybe_unused]] const auto _x_th_80 = al_cons(sexp(al_sym("movz"), int64_t{11}, int64_t{6}, int64_t{0}), _x_th_79);
  [[maybe_unused]] const auto _x_th_81 = al_cons(sexp(al_sym("b"), ".Lr5a_vd_sign"), _x_th_80);
  [[maybe_unused]] const auto _x_th_82 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_cbfv"), _x_th_81);
  [[maybe_unused]] const auto _x_th_83 = al_cons(sexp(al_sym("movz"), int64_t{11}, int64_t{5}, int64_t{0}), _x_th_82);
  [[maybe_unused]] const auto _x_th_84 = al_cons(sexp(al_sym("b"), ".Lr5a_vd_sign"), _x_th_83);
  [[maybe_unused]] const auto _x_th_85 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_cbst"), _x_th_84);
  [[maybe_unused]] const auto _x_th_86 = xa_r5a_vp8_refill(int64_t{22}, ".Lr5a_vf_eof", ".Lr5a_vd_rfh", _x_th_85);
  [[maybe_unused]] const auto _x_th_87 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{165}, int64_t{0}), _x_th_86);
  [[maybe_unused]] const auto _x_th_88 = xa_r5a_vp8_bool_val(".Lr5a_vd_c2a", _x_th_87);
  [[maybe_unused]] const auto _x_th_89 = al_cons(sexp(al_sym("add-r"), int64_t{11}, int64_t{2}, int64_t{2}), _x_th_88);
  [[maybe_unused]] const auto _x_th_90 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{11}, int64_t{7}), _x_th_89);
  [[maybe_unused]] const auto _x_th_91 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{145}, int64_t{0}), _x_th_90);
  [[maybe_unused]] const auto _x_th_92 = xa_r5a_vp8_bool_val(".Lr5a_vd_c2b", _x_th_91);
  [[maybe_unused]] const auto _x_th_93 = al_cons(sexp(al_sym("add-r"), int64_t{11}, int64_t{11}, int64_t{2}), _x_th_92);
  [[maybe_unused]] const auto _x_th_94 = al_cons(sexp(al_sym("b"), ".Lr5a_vd_sign"), _x_th_93);
  [[maybe_unused]] const auto _x_th_95 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_cbcat"), _x_th_94);
  [[maybe_unused]] const auto _x_th_96 = al_cons(sexp(al_sym("ldr-b"), int64_t{0}, int64_t{7}, int64_t{8}), _x_th_95);
  [[maybe_unused]] const auto _x_th_97 = xa_r5a_vp8_bool_val(".Lr5a_vd_cca", _x_th_96);
  [[maybe_unused]] const auto _x_th_98 = al_cons(sexp(al_sym("mov-rr"), int64_t{12}, int64_t{2}), _x_th_97);
  [[maybe_unused]] const auto _x_th_99 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_98);
  [[maybe_unused]] const auto _x_th_100 = al_cons(sexp(al_sym("ldr-b"), int64_t{0}, int64_t{7}, int64_t{9}), _x_th_99);
  [[maybe_unused]] const auto _x_th_101 = xa_r5a_vp8_bool_val(".Lr5a_vd_ccb", _x_th_100);
  [[maybe_unused]] const auto _x_th_102 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{12}, int64_t{2}, int64_t{12}, int64_t{1}), _x_th_101);
  [[maybe_unused]] const auto _x_th_103 = al_cons(sexp(al_sym("cbnz"), int64_t{12}, ".Lr5a_vd_ctb"), _x_th_102);
  [[maybe_unused]] const auto _x_th_104 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{1376}, int64_t{0}), _x_th_103);
  [[maybe_unused]] const auto _x_th_105 = al_cons(sexp(al_sym("movz"), int64_t{13}, int64_t{3}, int64_t{0}), _x_th_104);
  [[maybe_unused]] const auto _x_th_106 = al_cons(sexp(al_sym("movz"), int64_t{14}, int64_t{11}, int64_t{0}), _x_th_105);
  [[maybe_unused]] const auto _x_th_107 = al_cons(sexp(al_sym("b"), ".Lr5a_vd_ctgo"), _x_th_106);
  [[maybe_unused]] const auto _x_th_108 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_ctb"), _x_th_107);
  [[maybe_unused]] const auto _x_th_109 = al_cons(sexp(al_sym("cmp-i"), int64_t{12}, int64_t{1}), _x_th_108);
  [[maybe_unused]] const auto _x_th_110 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_vd_ctc"), _x_th_109);
  [[maybe_unused]] const auto _x_th_111 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{1380}, int64_t{0}), _x_th_110);
  [[maybe_unused]] const auto _x_th_112 = al_cons(sexp(al_sym("movz"), int64_t{13}, int64_t{4}, int64_t{0}), _x_th_111);
  [[maybe_unused]] const auto _x_th_113 = al_cons(sexp(al_sym("movz"), int64_t{14}, int64_t{19}, int64_t{0}), _x_th_112);
  [[maybe_unused]] const auto _x_th_114 = al_cons(sexp(al_sym("b"), ".Lr5a_vd_ctgo"), _x_th_113);
  [[maybe_unused]] const auto _x_th_115 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_ctc"), _x_th_114);
  [[maybe_unused]] const auto _x_th_116 = al_cons(sexp(al_sym("cmp-i"), int64_t{12}, int64_t{2}), _x_th_115);
  [[maybe_unused]] const auto _x_th_117 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_vd_ctd"), _x_th_116);
  [[maybe_unused]] const auto _x_th_118 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{1384}, int64_t{0}), _x_th_117);
  [[maybe_unused]] const auto _x_th_119 = al_cons(sexp(al_sym("movz"), int64_t{13}, int64_t{5}, int64_t{0}), _x_th_118);
  [[maybe_unused]] const auto _x_th_120 = al_cons(sexp(al_sym("movz"), int64_t{14}, int64_t{35}, int64_t{0}), _x_th_119);
  [[maybe_unused]] const auto _x_th_121 = al_cons(sexp(al_sym("b"), ".Lr5a_vd_ctgo"), _x_th_120);
  [[maybe_unused]] const auto _x_th_122 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_ctd"), _x_th_121);
  [[maybe_unused]] const auto _x_th_123 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{1392}, int64_t{0}), _x_th_122);
  [[maybe_unused]] const auto _x_th_124 = al_cons(sexp(al_sym("movz"), int64_t{13}, int64_t{11}, int64_t{0}), _x_th_123);
  [[maybe_unused]] const auto _x_th_125 = al_cons(sexp(al_sym("movz"), int64_t{14}, int64_t{67}, int64_t{0}), _x_th_124);
  [[maybe_unused]] const auto _x_th_126 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_ctgo"), _x_th_125);
  [[maybe_unused]] const auto _x_th_127 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{20}), _x_th_126);
  [[maybe_unused]] const auto _x_th_128 = al_cons(sexp(al_sym("movz"), int64_t{11}, int64_t{0}, int64_t{0}), _x_th_127);
  [[maybe_unused]] const auto _x_th_129 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_ctlp"), _x_th_128);
  [[maybe_unused]] const auto _x_th_130 = al_cons(sexp(al_sym("cbz"), int64_t{13}, ".Lr5a_vd_ctdn"), _x_th_129);
  [[maybe_unused]] const auto _x_th_131 = al_cons(sexp(al_sym("sub-i"), int64_t{13}, int64_t{13}, int64_t{1}), _x_th_130);
  [[maybe_unused]] const auto _x_th_132 = xa_r5a_vp8_refill(int64_t{22}, ".Lr5a_vf_eof", ".Lr5a_vd_rfc", _x_th_131);
  [[maybe_unused]] const auto _x_th_133 = al_cons(sexp(al_sym("ldr-b"), int64_t{0}, int64_t{7}, int64_t{0}), _x_th_132);
  [[maybe_unused]] const auto _x_th_134 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{7}, int64_t{1}), _x_th_133);
  [[maybe_unused]] const auto _x_th_135 = xa_r5a_vp8_bool_val(".Lr5a_vd_ctb1", _x_th_134);
  [[maybe_unused]] const auto _x_th_136 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{11}, int64_t{2}, int64_t{11}, int64_t{1}), _x_th_135);
  [[maybe_unused]] const auto _x_th_137 = al_cons(sexp(al_sym("b"), ".Lr5a_vd_ctlp"), _x_th_136);
  [[maybe_unused]] const auto _x_th_138 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_ctdn"), _x_th_137);
  [[maybe_unused]] const auto _x_th_139 = al_cons(sexp(al_sym("add-r"), int64_t{11}, int64_t{11}, int64_t{14}), _x_th_138);
  [[maybe_unused]] const auto _x_th_140 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_sign"), _x_th_139);
  [[maybe_unused]] const auto _x_th_141 = xa_r5a_vp8_refill(int64_t{22}, ".Lr5a_vf_eof", ".Lr5a_vd_rfd", _x_th_140);
  [[maybe_unused]] const auto _x_th_142 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{136}), _x_th_141);
  [[maybe_unused]] const auto _x_th_143 = al_cons(sexp(al_sym("cbnz"), int64_t{8}, ".Lr5a_vd_dq"), _x_th_142);
  [[maybe_unused]] const auto _x_th_144 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{128}), _x_th_143);
  [[maybe_unused]] const auto _x_th_145 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_dq"), _x_th_144);
  [[maybe_unused]] const auto _x_th_146 = al_cons(sexp(al_sym("mul"), int64_t{11}, int64_t{11}, int64_t{0}), _x_th_145);
  [[maybe_unused]] const auto _x_th_147 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_rfo"), _x_th_146);
  [[maybe_unused]] const auto _x_th_148 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{25}, int64_t{1}, int64_t{63}), _x_th_147);
  [[maybe_unused]] const auto _x_th_149 = al_cons(sexp(al_sym("sub-r"), int64_t{0}, int64_t{25}, int64_t{6}), _x_th_148);
  [[maybe_unused]] const auto _x_th_150 = al_cons(sexp(al_sym("sub-i"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_149);
  [[maybe_unused]] const auto _x_th_151 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{6}, int64_t{1}), _x_th_150);
  [[maybe_unused]] const auto _x_th_152 = al_cons(sexp(al_sym("ubfm"), int64_t{1}, int64_t{1}, int64_t{8}, int64_t{7}), _x_th_151);
  [[maybe_unused]] const auto _x_th_153 = al_cons(sexp(al_sym("cmp-r"), int64_t{24}, int64_t{1}), _x_th_152);
  [[maybe_unused]] const auto _x_th_154 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_vd_sp"), _x_th_153);
  [[maybe_unused]] const auto _x_th_155 = al_cons(sexp(al_sym("sub-r"), int64_t{24}, int64_t{24}, int64_t{1}), _x_th_154);
  [[maybe_unused]] const auto _x_th_156 = al_cons(sexp(al_sym("mov-rr"), int64_t{25}, int64_t{0}), _x_th_155);
  [[maybe_unused]] const auto _x_th_157 = al_cons(sexp(al_sym("sub-r"), int64_t{11}, int64_t{31}, int64_t{11}), _x_th_156);
  [[maybe_unused]] const auto _x_th_158 = al_cons(sexp(al_sym("b"), ".Lr5a_vd_sn"), _x_th_157);
  [[maybe_unused]] const auto _x_th_159 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_sp"), _x_th_158);
  [[maybe_unused]] const auto _x_th_160 = al_cons(sexp(al_sym("mov-rr"), int64_t{25}, int64_t{6}), _x_th_159);
  [[maybe_unused]] const auto _x_th_161 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vd_sn"), _x_th_160);
  [[maybe_unused]] const auto _x_th_162 = al_cons(sexp(al_sym("add-r"), int64_t{25}, int64_t{25}, int64_t{25}), _x_th_161);
  [[maybe_unused]] const auto _x_th_163 = al_cons(sexp(al_sym("add-i"), int64_t{25}, int64_t{25}, int64_t{1}), _x_th_162);
  [[maybe_unused]] const auto _x_th_164 = al_cons(sexp(al_sym("add-r"), int64_t{24}, int64_t{24}, int64_t{24}), _x_th_163);
  [[maybe_unused]] const auto _x_th_165 = al_cons(sexp(al_sym("sub-i"), int64_t{26}, int64_t{26}, int64_t{1}), _x_th_164);
  [[maybe_unused]] const auto _x_th_166 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{20}, int64_t{1312}), _x_th_165);
  [[maybe_unused]] const auto _x_th_167 = al_cons(sexp(al_sym("ldr-rb"), int64_t{6}, int64_t{6}, int64_t{8}, int64_t{0}), _x_th_166);
  [[maybe_unused]] const auto _x_th_168 = al_cons(sexp(al_sym("ldr-x"), int64_t{2}, int64_t{31}, int64_t{120}), _x_th_167);
  [[maybe_unused]] const auto _x_th_169 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{2}, int64_t{2}, int64_t{6}, int64_t{1}), _x_th_168);
  [[maybe_unused]] const auto _x_th_170 = al_cons(sexp(al_sym("str-h"), int64_t{11}, int64_t{2}, int64_t{0}), _x_th_169);
  [[maybe_unused]] const auto _x_th_171 = al_cons(sexp(al_sym("add-i"), int64_t{8}, int64_t{8}, int64_t{1}), _x_th_170);
  return al_cons(sexp(al_sym("b"), ".Lr5a_vd_cblp"), _x_th_171);
}

/// Emit exact RFC 6386 4x4 VP8 IDCT add `.Lr5a_vi_sub(x0=cptr, x1=dst, x2=stride, x3=eob)`.
/// Frameless DC-only fast path (eob <= 1) + exact overflow-free 32-bit RFC 6386 mul1/mul2 full 4x4 IDCT!
// local
[[nodiscard]] AlVal xa_r5a_vp8_idct_one(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vi_sub"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("ldr-h"), int64_t{4}, int64_t{0}, int64_t{0}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("sbfm"), int64_t{4}, int64_t{4}, int64_t{0}, int64_t{15}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("cmp-i"), int64_t{3}, int64_t{1}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("bcond"), "gt", ".Lr5a_vi_full"), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("add-i"), int64_t{4}, int64_t{4}, int64_t{4}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("sbfm"), int64_t{4}, int64_t{4}, int64_t{3}, int64_t{63}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("cbz"), int64_t{4}, ".Lr5a_vi_zret"), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("movz"), int64_t{5}, int64_t{4}, int64_t{0}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vi_dcr"), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{0}, int64_t{0}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vi_dcc"), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("ldr-rb"), int64_t{7}, int64_t{1}, int64_t{6}, int64_t{0}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{4}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("cmp-i"), int64_t{7}, int64_t{0}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr5a_vi_d0"), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{0}, int64_t{0}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vi_d0"), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("cmp-i"), int64_t{7}, int64_t{255}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("bcond"), "le", ".Lr5a_vi_d1"), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{255}, int64_t{0}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vi_d1"), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("str-rb"), int64_t{7}, int64_t{1}, int64_t{6}, int64_t{0}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{6}, int64_t{1}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("cmp-i"), int64_t{6}, int64_t{4}), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_vi_dcc"), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("add-r"), int64_t{1}, int64_t{1}, int64_t{2}), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("sub-i"), int64_t{5}, int64_t{5}, int64_t{1}), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("cbnz"), int64_t{5}, ".Lr5a_vi_dcr"), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vi_zret"), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("ret")), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vi_full"), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{64}), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("movz"), int64_t{14}, int64_t{20091}, int64_t{0}), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("movz"), int64_t{15}, int64_t{35468}, int64_t{0}), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("movz"), int64_t{5}, int64_t{0}, int64_t{0}), _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vi_v"), _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{6}, int64_t{0}, int64_t{5}, int64_t{1}), _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("ldr-h"), int64_t{7}, int64_t{6}, int64_t{0}), _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("sbfm"), int64_t{7}, int64_t{7}, int64_t{0}, int64_t{15}), _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("ldr-h"), int64_t{8}, int64_t{6}, int64_t{8}), _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("sbfm"), int64_t{8}, int64_t{8}, int64_t{0}, int64_t{15}), _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("ldr-h"), int64_t{9}, int64_t{6}, int64_t{16}), _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("sbfm"), int64_t{9}, int64_t{9}, int64_t{0}, int64_t{15}), _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = al_cons(sexp(al_sym("ldr-h"), int64_t{10}, int64_t{6}, int64_t{24}), _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = al_cons(sexp(al_sym("sbfm"), int64_t{10}, int64_t{10}, int64_t{0}, int64_t{15}), _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("add-r"), int64_t{11}, int64_t{7}, int64_t{9}), _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = al_cons(sexp(al_sym("sub-r"), int64_t{12}, int64_t{7}, int64_t{9}), _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = al_cons(sexp(al_sym("mul"), int64_t{13}, int64_t{8}, int64_t{15}), _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = al_cons(sexp(al_sym("sbfm"), int64_t{13}, int64_t{13}, int64_t{16}, int64_t{63}), _x_th_50);
  [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("mul"), int64_t{4}, int64_t{10}, int64_t{14}), _x_th_51);
  [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("sbfm"), int64_t{4}, int64_t{4}, int64_t{16}, int64_t{63}), _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("add-r"), int64_t{4}, int64_t{4}, int64_t{10}), _x_th_53);
  [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("sub-r"), int64_t{13}, int64_t{13}, int64_t{4}), _x_th_54);
  [[maybe_unused]] const auto _x_th_56 = al_cons(sexp(al_sym("mul"), int64_t{7}, int64_t{8}, int64_t{14}), _x_th_55);
  [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("sbfm"), int64_t{7}, int64_t{7}, int64_t{16}, int64_t{63}), _x_th_56);
  [[maybe_unused]] const auto _x_th_58 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{8}), _x_th_57);
  [[maybe_unused]] const auto _x_th_59 = al_cons(sexp(al_sym("mul"), int64_t{4}, int64_t{10}, int64_t{15}), _x_th_58);
  [[maybe_unused]] const auto _x_th_60 = al_cons(sexp(al_sym("sbfm"), int64_t{4}, int64_t{4}, int64_t{16}, int64_t{63}), _x_th_59);
  [[maybe_unused]] const auto _x_th_61 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{4}), _x_th_60);
  [[maybe_unused]] const auto _x_th_62 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{31}, int64_t{0}), _x_th_61);
  [[maybe_unused]] const auto _x_th_63 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{6}, int64_t{6}, int64_t{5}, int64_t{2}), _x_th_62);
  [[maybe_unused]] const auto _x_th_64 = al_cons(sexp(al_sym("add-r"), int64_t{4}, int64_t{11}, int64_t{7}), _x_th_63);
  [[maybe_unused]] const auto _x_th_65 = al_cons(sexp(al_sym("str-w"), int64_t{4}, int64_t{6}, int64_t{0}), _x_th_64);
  [[maybe_unused]] const auto _x_th_66 = al_cons(sexp(al_sym("add-r"), int64_t{4}, int64_t{12}, int64_t{13}), _x_th_65);
  [[maybe_unused]] const auto _x_th_67 = al_cons(sexp(al_sym("str-w"), int64_t{4}, int64_t{6}, int64_t{16}), _x_th_66);
  [[maybe_unused]] const auto _x_th_68 = al_cons(sexp(al_sym("sub-r"), int64_t{4}, int64_t{12}, int64_t{13}), _x_th_67);
  [[maybe_unused]] const auto _x_th_69 = al_cons(sexp(al_sym("str-w"), int64_t{4}, int64_t{6}, int64_t{32}), _x_th_68);
  [[maybe_unused]] const auto _x_th_70 = al_cons(sexp(al_sym("sub-r"), int64_t{4}, int64_t{11}, int64_t{7}), _x_th_69);
  [[maybe_unused]] const auto _x_th_71 = al_cons(sexp(al_sym("str-w"), int64_t{4}, int64_t{6}, int64_t{48}), _x_th_70);
  [[maybe_unused]] const auto _x_th_72 = al_cons(sexp(al_sym("add-i"), int64_t{5}, int64_t{5}, int64_t{1}), _x_th_71);
  [[maybe_unused]] const auto _x_th_73 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{4}), _x_th_72);
  [[maybe_unused]] const auto _x_th_74 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_vi_v"), _x_th_73);
  [[maybe_unused]] const auto _x_th_75 = al_cons(sexp(al_sym("movz"), int64_t{5}, int64_t{0}, int64_t{0}), _x_th_74);
  [[maybe_unused]] const auto _x_th_76 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vi_h"), _x_th_75);
  [[maybe_unused]] const auto _x_th_77 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{31}, int64_t{0}), _x_th_76);
  [[maybe_unused]] const auto _x_th_78 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{6}, int64_t{6}, int64_t{5}, int64_t{4}), _x_th_77);
  [[maybe_unused]] const auto _x_th_79 = al_cons(sexp(al_sym("ldr-w"), int64_t{7}, int64_t{6}, int64_t{0}), _x_th_78);
  [[maybe_unused]] const auto _x_th_80 = al_cons(sexp(al_sym("sbfm"), int64_t{7}, int64_t{7}, int64_t{0}, int64_t{31}), _x_th_79);
  [[maybe_unused]] const auto _x_th_81 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{7}, int64_t{4}), _x_th_80);
  [[maybe_unused]] const auto _x_th_82 = al_cons(sexp(al_sym("ldr-w"), int64_t{8}, int64_t{6}, int64_t{4}), _x_th_81);
  [[maybe_unused]] const auto _x_th_83 = al_cons(sexp(al_sym("sbfm"), int64_t{8}, int64_t{8}, int64_t{0}, int64_t{31}), _x_th_82);
  [[maybe_unused]] const auto _x_th_84 = al_cons(sexp(al_sym("ldr-w"), int64_t{9}, int64_t{6}, int64_t{8}), _x_th_83);
  [[maybe_unused]] const auto _x_th_85 = al_cons(sexp(al_sym("sbfm"), int64_t{9}, int64_t{9}, int64_t{0}, int64_t{31}), _x_th_84);
  [[maybe_unused]] const auto _x_th_86 = al_cons(sexp(al_sym("ldr-w"), int64_t{10}, int64_t{6}, int64_t{12}), _x_th_85);
  [[maybe_unused]] const auto _x_th_87 = al_cons(sexp(al_sym("sbfm"), int64_t{10}, int64_t{10}, int64_t{0}, int64_t{31}), _x_th_86);
  [[maybe_unused]] const auto _x_th_88 = al_cons(sexp(al_sym("add-r"), int64_t{11}, int64_t{7}, int64_t{9}), _x_th_87);
  [[maybe_unused]] const auto _x_th_89 = al_cons(sexp(al_sym("sub-r"), int64_t{12}, int64_t{7}, int64_t{9}), _x_th_88);
  [[maybe_unused]] const auto _x_th_90 = al_cons(sexp(al_sym("mul"), int64_t{13}, int64_t{8}, int64_t{15}), _x_th_89);
  [[maybe_unused]] const auto _x_th_91 = al_cons(sexp(al_sym("sbfm"), int64_t{13}, int64_t{13}, int64_t{16}, int64_t{63}), _x_th_90);
  [[maybe_unused]] const auto _x_th_92 = al_cons(sexp(al_sym("mul"), int64_t{4}, int64_t{10}, int64_t{14}), _x_th_91);
  [[maybe_unused]] const auto _x_th_93 = al_cons(sexp(al_sym("sbfm"), int64_t{4}, int64_t{4}, int64_t{16}, int64_t{63}), _x_th_92);
  [[maybe_unused]] const auto _x_th_94 = al_cons(sexp(al_sym("add-r"), int64_t{4}, int64_t{4}, int64_t{10}), _x_th_93);
  [[maybe_unused]] const auto _x_th_95 = al_cons(sexp(al_sym("sub-r"), int64_t{13}, int64_t{13}, int64_t{4}), _x_th_94);
  [[maybe_unused]] const auto _x_th_96 = al_cons(sexp(al_sym("mul"), int64_t{7}, int64_t{8}, int64_t{14}), _x_th_95);
  [[maybe_unused]] const auto _x_th_97 = al_cons(sexp(al_sym("sbfm"), int64_t{7}, int64_t{7}, int64_t{16}, int64_t{63}), _x_th_96);
  [[maybe_unused]] const auto _x_th_98 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{8}), _x_th_97);
  [[maybe_unused]] const auto _x_th_99 = al_cons(sexp(al_sym("mul"), int64_t{4}, int64_t{10}, int64_t{15}), _x_th_98);
  [[maybe_unused]] const auto _x_th_100 = al_cons(sexp(al_sym("sbfm"), int64_t{4}, int64_t{4}, int64_t{16}, int64_t{63}), _x_th_99);
  [[maybe_unused]] const auto _x_th_101 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{4}), _x_th_100);
  [[maybe_unused]] const auto _x_th_102 = al_cons(sexp(al_sym("add-r"), int64_t{8}, int64_t{11}, int64_t{7}), _x_th_101);
  [[maybe_unused]] const auto _x_th_103 = al_cons(sexp(al_sym("sbfm"), int64_t{8}, int64_t{8}, int64_t{3}, int64_t{63}), _x_th_102);
  [[maybe_unused]] const auto _x_th_104 = al_cons(sexp(al_sym("add-r"), int64_t{9}, int64_t{12}, int64_t{13}), _x_th_103);
  [[maybe_unused]] const auto _x_th_105 = al_cons(sexp(al_sym("sbfm"), int64_t{9}, int64_t{9}, int64_t{3}, int64_t{63}), _x_th_104);
  [[maybe_unused]] const auto _x_th_106 = al_cons(sexp(al_sym("sub-r"), int64_t{10}, int64_t{12}, int64_t{13}), _x_th_105);
  [[maybe_unused]] const auto _x_th_107 = al_cons(sexp(al_sym("sbfm"), int64_t{10}, int64_t{10}, int64_t{3}, int64_t{63}), _x_th_106);
  [[maybe_unused]] const auto _x_th_108 = al_cons(sexp(al_sym("sub-r"), int64_t{11}, int64_t{11}, int64_t{7}), _x_th_107);
  [[maybe_unused]] const auto _x_th_109 = al_cons(sexp(al_sym("sbfm"), int64_t{11}, int64_t{11}, int64_t{3}, int64_t{63}), _x_th_108);
  [[maybe_unused]] const auto _x_th_110 = al_cons(sexp(al_sym("ldr-b"), int64_t{4}, int64_t{1}, int64_t{0}), _x_th_109);
  [[maybe_unused]] const auto _x_th_111 = al_cons(sexp(al_sym("add-r"), int64_t{4}, int64_t{4}, int64_t{8}), _x_th_110);
  [[maybe_unused]] const auto _x_th_112 = al_cons(sexp(al_sym("cmp-i"), int64_t{4}, int64_t{0}), _x_th_111);
  [[maybe_unused]] const auto _x_th_113 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr5a_vh0a"), _x_th_112);
  [[maybe_unused]] const auto _x_th_114 = al_cons(sexp(al_sym("movz"), int64_t{4}, int64_t{0}, int64_t{0}), _x_th_113);
  [[maybe_unused]] const auto _x_th_115 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vh0a"), _x_th_114);
  [[maybe_unused]] const auto _x_th_116 = al_cons(sexp(al_sym("cmp-i"), int64_t{4}, int64_t{255}), _x_th_115);
  [[maybe_unused]] const auto _x_th_117 = al_cons(sexp(al_sym("bcond"), "le", ".Lr5a_vh0b"), _x_th_116);
  [[maybe_unused]] const auto _x_th_118 = al_cons(sexp(al_sym("movz"), int64_t{4}, int64_t{255}, int64_t{0}), _x_th_117);
  [[maybe_unused]] const auto _x_th_119 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vh0b"), _x_th_118);
  [[maybe_unused]] const auto _x_th_120 = al_cons(sexp(al_sym("str-b"), int64_t{4}, int64_t{1}, int64_t{0}), _x_th_119);
  [[maybe_unused]] const auto _x_th_121 = al_cons(sexp(al_sym("ldr-b"), int64_t{4}, int64_t{1}, int64_t{1}), _x_th_120);
  [[maybe_unused]] const auto _x_th_122 = al_cons(sexp(al_sym("add-r"), int64_t{4}, int64_t{4}, int64_t{9}), _x_th_121);
  [[maybe_unused]] const auto _x_th_123 = al_cons(sexp(al_sym("cmp-i"), int64_t{4}, int64_t{0}), _x_th_122);
  [[maybe_unused]] const auto _x_th_124 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr5a_vh1a"), _x_th_123);
  [[maybe_unused]] const auto _x_th_125 = al_cons(sexp(al_sym("movz"), int64_t{4}, int64_t{0}, int64_t{0}), _x_th_124);
  [[maybe_unused]] const auto _x_th_126 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vh1a"), _x_th_125);
  [[maybe_unused]] const auto _x_th_127 = al_cons(sexp(al_sym("cmp-i"), int64_t{4}, int64_t{255}), _x_th_126);
  [[maybe_unused]] const auto _x_th_128 = al_cons(sexp(al_sym("bcond"), "le", ".Lr5a_vh1b"), _x_th_127);
  [[maybe_unused]] const auto _x_th_129 = al_cons(sexp(al_sym("movz"), int64_t{4}, int64_t{255}, int64_t{0}), _x_th_128);
  [[maybe_unused]] const auto _x_th_130 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vh1b"), _x_th_129);
  [[maybe_unused]] const auto _x_th_131 = al_cons(sexp(al_sym("str-b"), int64_t{4}, int64_t{1}, int64_t{1}), _x_th_130);
  [[maybe_unused]] const auto _x_th_132 = al_cons(sexp(al_sym("ldr-b"), int64_t{4}, int64_t{1}, int64_t{2}), _x_th_131);
  [[maybe_unused]] const auto _x_th_133 = al_cons(sexp(al_sym("add-r"), int64_t{4}, int64_t{4}, int64_t{10}), _x_th_132);
  [[maybe_unused]] const auto _x_th_134 = al_cons(sexp(al_sym("cmp-i"), int64_t{4}, int64_t{0}), _x_th_133);
  [[maybe_unused]] const auto _x_th_135 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr5a_vh2a"), _x_th_134);
  [[maybe_unused]] const auto _x_th_136 = al_cons(sexp(al_sym("movz"), int64_t{4}, int64_t{0}, int64_t{0}), _x_th_135);
  [[maybe_unused]] const auto _x_th_137 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vh2a"), _x_th_136);
  [[maybe_unused]] const auto _x_th_138 = al_cons(sexp(al_sym("cmp-i"), int64_t{4}, int64_t{255}), _x_th_137);
  [[maybe_unused]] const auto _x_th_139 = al_cons(sexp(al_sym("bcond"), "le", ".Lr5a_vh2b"), _x_th_138);
  [[maybe_unused]] const auto _x_th_140 = al_cons(sexp(al_sym("movz"), int64_t{4}, int64_t{255}, int64_t{0}), _x_th_139);
  [[maybe_unused]] const auto _x_th_141 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vh2b"), _x_th_140);
  [[maybe_unused]] const auto _x_th_142 = al_cons(sexp(al_sym("str-b"), int64_t{4}, int64_t{1}, int64_t{2}), _x_th_141);
  [[maybe_unused]] const auto _x_th_143 = al_cons(sexp(al_sym("ldr-b"), int64_t{4}, int64_t{1}, int64_t{3}), _x_th_142);
  [[maybe_unused]] const auto _x_th_144 = al_cons(sexp(al_sym("add-r"), int64_t{4}, int64_t{4}, int64_t{11}), _x_th_143);
  [[maybe_unused]] const auto _x_th_145 = al_cons(sexp(al_sym("cmp-i"), int64_t{4}, int64_t{0}), _x_th_144);
  [[maybe_unused]] const auto _x_th_146 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr5a_vh3a"), _x_th_145);
  [[maybe_unused]] const auto _x_th_147 = al_cons(sexp(al_sym("movz"), int64_t{4}, int64_t{0}, int64_t{0}), _x_th_146);
  [[maybe_unused]] const auto _x_th_148 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vh3a"), _x_th_147);
  [[maybe_unused]] const auto _x_th_149 = al_cons(sexp(al_sym("cmp-i"), int64_t{4}, int64_t{255}), _x_th_148);
  [[maybe_unused]] const auto _x_th_150 = al_cons(sexp(al_sym("bcond"), "le", ".Lr5a_vh3b"), _x_th_149);
  [[maybe_unused]] const auto _x_th_151 = al_cons(sexp(al_sym("movz"), int64_t{4}, int64_t{255}, int64_t{0}), _x_th_150);
  [[maybe_unused]] const auto _x_th_152 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vh3b"), _x_th_151);
  [[maybe_unused]] const auto _x_th_153 = al_cons(sexp(al_sym("str-b"), int64_t{4}, int64_t{1}, int64_t{3}), _x_th_152);
  [[maybe_unused]] const auto _x_th_154 = al_cons(sexp(al_sym("add-r"), int64_t{1}, int64_t{1}, int64_t{2}), _x_th_153);
  [[maybe_unused]] const auto _x_th_155 = al_cons(sexp(al_sym("add-i"), int64_t{5}, int64_t{5}, int64_t{1}), _x_th_154);
  [[maybe_unused]] const auto _x_th_156 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{4}), _x_th_155);
  [[maybe_unused]] const auto _x_th_157 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_vi_h"), _x_th_156);
  [[maybe_unused]] const auto _x_th_158 = al_cons(sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{64}), _x_th_157);
  return al_cons(sexp(al_sym("ret")), _x_th_158);
}

/// Emit exact RFC 6386 16x16 & 8x8 VP8 intra predictor `.Lr5a_psq(x0=mode, x1=dst, x2=stride, x3=sz, x4=has_top, x5=has_left)`.
// local
[[nodiscard]] AlVal xa_r5a_vp8_pred_sq(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("lbl"), ".Lr5a_psq"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("cbnz"), int64_t{0}, ".Lr5a_ps_nv"), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("orr-r"), int64_t{6}, int64_t{4}, int64_t{5}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("cbnz"), int64_t{6}, ".Lr5a_ps_dcs"), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{128}, int64_t{0}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("b"), ".Lr5a_ps_fill"), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_dcs"), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("cbz"), int64_t{4}, ".Lr5a_ps_dcl"), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("sub-r"), int64_t{6}, int64_t{1}, int64_t{2}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{0}, int64_t{0}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_dct"), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("ldr-rb"), int64_t{8}, int64_t{6}, int64_t{7}, int64_t{0}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{8}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{7}, int64_t{1}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("cmp-r"), int64_t{7}, int64_t{3}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_ps_dct"), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_dcl"), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("cbz"), int64_t{5}, ".Lr5a_ps_dcd"), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("sub-i"), int64_t{6}, int64_t{1}, int64_t{1}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{0}, int64_t{0}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_dclp"), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("ldr-b"), int64_t{8}, int64_t{6}, int64_t{0}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{8}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("add-r"), int64_t{6}, int64_t{6}, int64_t{2}), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{7}, int64_t{1}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("cmp-r"), int64_t{7}, int64_t{3}), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_ps_dclp"), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_dcd"), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("and-r"), int64_t{6}, int64_t{4}, int64_t{5}), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("cbz"), int64_t{6}, ".Lr5a_ps_dco"), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{3}), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{4}, int64_t{0}), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("cmp-i"), int64_t{3}, int64_t{16}), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_ps_sh"), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{5}, int64_t{0}), _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("b"), ".Lr5a_ps_sh"), _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_dco"), _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{3}, int64_t{1}, int64_t{63}), _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{7}), _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{3}, int64_t{0}), _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("cmp-i"), int64_t{3}, int64_t{16}), _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_ps_sh"), _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{4}, int64_t{0}), _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_sh"), _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = al_cons(sexp(al_sym("lsrv"), int64_t{0}, int64_t{0}, int64_t{6}), _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_fill"), _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{7}), _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{8}), _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{16}), _x_th_50);
  [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{32}), _x_th_51);
  [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("mov-rr"), int64_t{6}, int64_t{1}), _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("mov-rr"), int64_t{7}, int64_t{3}), _x_th_53);
  [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("cmp-i"), int64_t{3}, int64_t{16}), _x_th_54);
  [[maybe_unused]] const auto _x_th_56 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_ps_f8"), _x_th_55);
  [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_f16"), _x_th_56);
  [[maybe_unused]] const auto _x_th_58 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{6}, int64_t{0}), _x_th_57);
  [[maybe_unused]] const auto _x_th_59 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{6}, int64_t{8}), _x_th_58);
  [[maybe_unused]] const auto _x_th_60 = al_cons(sexp(al_sym("add-r"), int64_t{6}, int64_t{6}, int64_t{2}), _x_th_59);
  [[maybe_unused]] const auto _x_th_61 = al_cons(sexp(al_sym("sub-i"), int64_t{7}, int64_t{7}, int64_t{1}), _x_th_60);
  [[maybe_unused]] const auto _x_th_62 = al_cons(sexp(al_sym("cbnz"), int64_t{7}, ".Lr5a_ps_f16"), _x_th_61);
  [[maybe_unused]] const auto _x_th_63 = al_cons(sexp(al_sym("ret")), _x_th_62);
  [[maybe_unused]] const auto _x_th_64 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_f8"), _x_th_63);
  [[maybe_unused]] const auto _x_th_65 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{6}, int64_t{0}), _x_th_64);
  [[maybe_unused]] const auto _x_th_66 = al_cons(sexp(al_sym("add-r"), int64_t{6}, int64_t{6}, int64_t{2}), _x_th_65);
  [[maybe_unused]] const auto _x_th_67 = al_cons(sexp(al_sym("sub-i"), int64_t{7}, int64_t{7}, int64_t{1}), _x_th_66);
  [[maybe_unused]] const auto _x_th_68 = al_cons(sexp(al_sym("cbnz"), int64_t{7}, ".Lr5a_ps_f8"), _x_th_67);
  [[maybe_unused]] const auto _x_th_69 = al_cons(sexp(al_sym("ret")), _x_th_68);
  [[maybe_unused]] const auto _x_th_70 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_nv"), _x_th_69);
  [[maybe_unused]] const auto _x_th_71 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{2}), _x_th_70);
  [[maybe_unused]] const auto _x_th_72 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_ps_nh"), _x_th_71);
  [[maybe_unused]] const auto _x_th_73 = al_cons(sexp(al_sym("cbnz"), int64_t{4}, ".Lr5a_ps_vt"), _x_th_72);
  [[maybe_unused]] const auto _x_th_74 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{127}, int64_t{0}), _x_th_73);
  [[maybe_unused]] const auto _x_th_75 = al_cons(sexp(al_sym("b"), ".Lr5a_ps_fill"), _x_th_74);
  [[maybe_unused]] const auto _x_th_76 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_vt"), _x_th_75);
  [[maybe_unused]] const auto _x_th_77 = al_cons(sexp(al_sym("sub-r"), int64_t{8}, int64_t{1}, int64_t{2}), _x_th_76);
  [[maybe_unused]] const auto _x_th_78 = al_cons(sexp(al_sym("mov-rr"), int64_t{6}, int64_t{1}), _x_th_77);
  [[maybe_unused]] const auto _x_th_79 = al_cons(sexp(al_sym("mov-rr"), int64_t{7}, int64_t{3}), _x_th_78);
  [[maybe_unused]] const auto _x_th_80 = al_cons(sexp(al_sym("cmp-i"), int64_t{3}, int64_t{16}), _x_th_79);
  [[maybe_unused]] const auto _x_th_81 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_ps_v8"), _x_th_80);
  [[maybe_unused]] const auto _x_th_82 = al_cons(sexp(al_sym("ldr-q"), int64_t{0}, int64_t{8}, int64_t{0}), _x_th_81);
  [[maybe_unused]] const auto _x_th_83 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_v16"), _x_th_82);
  [[maybe_unused]] const auto _x_th_84 = al_cons(sexp(al_sym("str-q"), int64_t{0}, int64_t{6}, int64_t{0}), _x_th_83);
  [[maybe_unused]] const auto _x_th_85 = al_cons(sexp(al_sym("add-r"), int64_t{6}, int64_t{6}, int64_t{2}), _x_th_84);
  [[maybe_unused]] const auto _x_th_86 = al_cons(sexp(al_sym("sub-i"), int64_t{7}, int64_t{7}, int64_t{1}), _x_th_85);
  [[maybe_unused]] const auto _x_th_87 = al_cons(sexp(al_sym("cbnz"), int64_t{7}, ".Lr5a_ps_v16"), _x_th_86);
  [[maybe_unused]] const auto _x_th_88 = al_cons(sexp(al_sym("ret")), _x_th_87);
  [[maybe_unused]] const auto _x_th_89 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_v8"), _x_th_88);
  [[maybe_unused]] const auto _x_th_90 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{8}, int64_t{0}), _x_th_89);
  [[maybe_unused]] const auto _x_th_91 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_v8l"), _x_th_90);
  [[maybe_unused]] const auto _x_th_92 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{6}, int64_t{0}), _x_th_91);
  [[maybe_unused]] const auto _x_th_93 = al_cons(sexp(al_sym("add-r"), int64_t{6}, int64_t{6}, int64_t{2}), _x_th_92);
  [[maybe_unused]] const auto _x_th_94 = al_cons(sexp(al_sym("sub-i"), int64_t{7}, int64_t{7}, int64_t{1}), _x_th_93);
  [[maybe_unused]] const auto _x_th_95 = al_cons(sexp(al_sym("cbnz"), int64_t{7}, ".Lr5a_ps_v8l"), _x_th_94);
  [[maybe_unused]] const auto _x_th_96 = al_cons(sexp(al_sym("ret")), _x_th_95);
  [[maybe_unused]] const auto _x_th_97 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_nh"), _x_th_96);
  [[maybe_unused]] const auto _x_th_98 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{3}), _x_th_97);
  [[maybe_unused]] const auto _x_th_99 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_ps_tm"), _x_th_98);
  [[maybe_unused]] const auto _x_th_100 = al_cons(sexp(al_sym("cbnz"), int64_t{5}, ".Lr5a_ps_hl"), _x_th_99);
  [[maybe_unused]] const auto _x_th_101 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{129}, int64_t{0}), _x_th_100);
  [[maybe_unused]] const auto _x_th_102 = al_cons(sexp(al_sym("b"), ".Lr5a_ps_fill"), _x_th_101);
  [[maybe_unused]] const auto _x_th_103 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_hl"), _x_th_102);
  [[maybe_unused]] const auto _x_th_104 = al_cons(sexp(al_sym("mov-rr"), int64_t{6}, int64_t{1}), _x_th_103);
  [[maybe_unused]] const auto _x_th_105 = al_cons(sexp(al_sym("mov-rr"), int64_t{7}, int64_t{3}), _x_th_104);
  [[maybe_unused]] const auto _x_th_106 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_hlp"), _x_th_105);
  [[maybe_unused]] const auto _x_th_107 = al_cons(sexp(al_sym("sub-i"), int64_t{8}, int64_t{6}, int64_t{1}), _x_th_106);
  [[maybe_unused]] const auto _x_th_108 = al_cons(sexp(al_sym("ldr-b"), int64_t{0}, int64_t{8}, int64_t{0}), _x_th_107);
  [[maybe_unused]] const auto _x_th_109 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{8}), _x_th_108);
  [[maybe_unused]] const auto _x_th_110 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{16}), _x_th_109);
  [[maybe_unused]] const auto _x_th_111 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{32}), _x_th_110);
  [[maybe_unused]] const auto _x_th_112 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{6}, int64_t{0}), _x_th_111);
  [[maybe_unused]] const auto _x_th_113 = al_cons(sexp(al_sym("cmp-i"), int64_t{3}, int64_t{16}), _x_th_112);
  [[maybe_unused]] const auto _x_th_114 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_ps_hn"), _x_th_113);
  [[maybe_unused]] const auto _x_th_115 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{6}, int64_t{8}), _x_th_114);
  [[maybe_unused]] const auto _x_th_116 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_hn"), _x_th_115);
  [[maybe_unused]] const auto _x_th_117 = al_cons(sexp(al_sym("add-r"), int64_t{6}, int64_t{6}, int64_t{2}), _x_th_116);
  [[maybe_unused]] const auto _x_th_118 = al_cons(sexp(al_sym("sub-i"), int64_t{7}, int64_t{7}, int64_t{1}), _x_th_117);
  [[maybe_unused]] const auto _x_th_119 = al_cons(sexp(al_sym("cbnz"), int64_t{7}, ".Lr5a_ps_hlp"), _x_th_118);
  [[maybe_unused]] const auto _x_th_120 = al_cons(sexp(al_sym("ret")), _x_th_119);
  [[maybe_unused]] const auto _x_th_121 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_tm"), _x_th_120);
  [[maybe_unused]] const auto _x_th_122 = al_cons(sexp(al_sym("movz"), int64_t{9}, int64_t{127}, int64_t{0}), _x_th_121);
  [[maybe_unused]] const auto _x_th_123 = al_cons(sexp(al_sym("cbz"), int64_t{4}, ".Lr5a_ps_tlok"), _x_th_122);
  [[maybe_unused]] const auto _x_th_124 = al_cons(sexp(al_sym("movz"), int64_t{9}, int64_t{129}, int64_t{0}), _x_th_123);
  [[maybe_unused]] const auto _x_th_125 = al_cons(sexp(al_sym("cbz"), int64_t{5}, ".Lr5a_ps_tlok"), _x_th_124);
  [[maybe_unused]] const auto _x_th_126 = al_cons(sexp(al_sym("sub-r"), int64_t{8}, int64_t{1}, int64_t{2}), _x_th_125);
  [[maybe_unused]] const auto _x_th_127 = al_cons(sexp(al_sym("sub-i"), int64_t{8}, int64_t{8}, int64_t{1}), _x_th_126);
  [[maybe_unused]] const auto _x_th_128 = al_cons(sexp(al_sym("ldr-b"), int64_t{9}, int64_t{8}, int64_t{0}), _x_th_127);
  [[maybe_unused]] const auto _x_th_129 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_tlok"), _x_th_128);
  [[maybe_unused]] const auto _x_th_130 = al_cons(sexp(al_sym("sub-r"), int64_t{10}, int64_t{1}, int64_t{2}), _x_th_129);
  [[maybe_unused]] const auto _x_th_131 = al_cons(sexp(al_sym("mov-rr"), int64_t{6}, int64_t{1}), _x_th_130);
  [[maybe_unused]] const auto _x_th_132 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{0}, int64_t{0}), _x_th_131);
  [[maybe_unused]] const auto _x_th_133 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_tmr"), _x_th_132);
  [[maybe_unused]] const auto _x_th_134 = al_cons(sexp(al_sym("movz"), int64_t{11}, int64_t{129}, int64_t{0}), _x_th_133);
  [[maybe_unused]] const auto _x_th_135 = al_cons(sexp(al_sym("cbz"), int64_t{5}, ".Lr5a_ps_tml"), _x_th_134);
  [[maybe_unused]] const auto _x_th_136 = al_cons(sexp(al_sym("sub-i"), int64_t{8}, int64_t{6}, int64_t{1}), _x_th_135);
  [[maybe_unused]] const auto _x_th_137 = al_cons(sexp(al_sym("ldr-b"), int64_t{11}, int64_t{8}, int64_t{0}), _x_th_136);
  [[maybe_unused]] const auto _x_th_138 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_tml"), _x_th_137);
  [[maybe_unused]] const auto _x_th_139 = al_cons(sexp(al_sym("sub-r"), int64_t{11}, int64_t{11}, int64_t{9}), _x_th_138);
  [[maybe_unused]] const auto _x_th_140 = al_cons(sexp(al_sym("movz"), int64_t{12}, int64_t{0}, int64_t{0}), _x_th_139);
  [[maybe_unused]] const auto _x_th_141 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_tmc"), _x_th_140);
  [[maybe_unused]] const auto _x_th_142 = al_cons(sexp(al_sym("movz"), int64_t{13}, int64_t{127}, int64_t{0}), _x_th_141);
  [[maybe_unused]] const auto _x_th_143 = al_cons(sexp(al_sym("cbz"), int64_t{4}, ".Lr5a_ps_tmt"), _x_th_142);
  [[maybe_unused]] const auto _x_th_144 = al_cons(sexp(al_sym("ldr-rb"), int64_t{13}, int64_t{10}, int64_t{12}, int64_t{0}), _x_th_143);
  [[maybe_unused]] const auto _x_th_145 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_tmt"), _x_th_144);
  [[maybe_unused]] const auto _x_th_146 = al_cons(sexp(al_sym("add-r"), int64_t{13}, int64_t{13}, int64_t{11}), _x_th_145);
  [[maybe_unused]] const auto _x_th_147 = al_cons(sexp(al_sym("cmp-i"), int64_t{13}, int64_t{0}), _x_th_146);
  [[maybe_unused]] const auto _x_th_148 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr5a_ps_tc0"), _x_th_147);
  [[maybe_unused]] const auto _x_th_149 = al_cons(sexp(al_sym("movz"), int64_t{13}, int64_t{0}, int64_t{0}), _x_th_148);
  [[maybe_unused]] const auto _x_th_150 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_tc0"), _x_th_149);
  [[maybe_unused]] const auto _x_th_151 = al_cons(sexp(al_sym("cmp-i"), int64_t{13}, int64_t{255}), _x_th_150);
  [[maybe_unused]] const auto _x_th_152 = al_cons(sexp(al_sym("bcond"), "le", ".Lr5a_ps_tc1"), _x_th_151);
  [[maybe_unused]] const auto _x_th_153 = al_cons(sexp(al_sym("movz"), int64_t{13}, int64_t{255}, int64_t{0}), _x_th_152);
  [[maybe_unused]] const auto _x_th_154 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ps_tc1"), _x_th_153);
  [[maybe_unused]] const auto _x_th_155 = al_cons(sexp(al_sym("str-rb"), int64_t{13}, int64_t{6}, int64_t{12}, int64_t{0}), _x_th_154);
  [[maybe_unused]] const auto _x_th_156 = al_cons(sexp(al_sym("add-i"), int64_t{12}, int64_t{12}, int64_t{1}), _x_th_155);
  [[maybe_unused]] const auto _x_th_157 = al_cons(sexp(al_sym("cmp-r"), int64_t{12}, int64_t{3}), _x_th_156);
  [[maybe_unused]] const auto _x_th_158 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_ps_tmc"), _x_th_157);
  [[maybe_unused]] const auto _x_th_159 = al_cons(sexp(al_sym("add-r"), int64_t{6}, int64_t{6}, int64_t{2}), _x_th_158);
  [[maybe_unused]] const auto _x_th_160 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{7}, int64_t{1}), _x_th_159);
  [[maybe_unused]] const auto _x_th_161 = al_cons(sexp(al_sym("cmp-r"), int64_t{7}, int64_t{3}), _x_th_160);
  [[maybe_unused]] const auto _x_th_162 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_ps_tmr"), _x_th_161);
  return al_cons(sexp(al_sym("ret")), _x_th_162);
}

/// Helper emitting 1-row 4-byte store of `(r0 | r1<<8 | r2<<16 | r3<<24)` to [x1 + row*x2] for AArch64 4x4 VP8 pred.
// local
[[nodiscard]] AlVal xa_r5a_p4_strow(auto r0, auto r1, auto r2, auto r3, auto row, auto acc) {
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("orr-r-lsl"), int64_t{15}, r0, r1, int64_t{8}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("orr-r-lsl"), int64_t{15}, int64_t{15}, r2, int64_t{16}), _x_th_2);
    return al_cons(al_list(al_sym("orr-r-lsl"), int64_t{15}, int64_t{15}, r3, int64_t{24}), _x_th_3);
  }();
  if (row == int64_t{0}) {
    return al_cons(sexp(al_sym("str-w"), int64_t{15}, int64_t{1}, int64_t{0}), a1);
  } else {
    return al_cons(sexp(al_sym("str-w"), int64_t{15}, int64_t{1}, int64_t{0}), al_cons(sexp(al_sym("add-r"), int64_t{1}, int64_t{1}, int64_t{2}), a1));
  }
}

/// Helper computing avg2(b[i], b[j]) -> rd from 13-byte border at [sp+0..12] (clobbers x14, x15).
// local
[[nodiscard]] AlVal xa_r5a_p4_a2(auto rd, auto i, auto j, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldr-b"), rd, int64_t{31}, i), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("ldr-b"), int64_t{14}, int64_t{31}, j), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("add-r"), rd, rd, int64_t{14}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("add-i"), rd, rd, int64_t{1}), _x_th_4);
  return al_cons(al_list(al_sym("ubfm"), rd, rd, int64_t{1}, int64_t{63}), _x_th_5);
}

/// Helper computing avg3(b[i], b[j], b[k]) -> rd from 13-byte border at [sp+0..12] (clobbers x14, x15).
// local
[[nodiscard]] AlVal xa_r5a_p4_a3(auto rd, auto i, auto j, auto k, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldr-b"), rd, int64_t{31}, i), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("ldr-b"), int64_t{14}, int64_t{31}, j), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("ldr-b"), int64_t{15}, int64_t{31}, k), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("add-r-lsl"), rd, rd, int64_t{14}, int64_t{1}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("add-r"), rd, rd, int64_t{15}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("add-i"), rd, rd, int64_t{2}), _x_th_6);
  return al_cons(al_list(al_sym("ubfm"), rd, rd, int64_t{2}, int64_t{63}), _x_th_7);
}

/// Emit exact RFC 6386 4x4 VP8 intra predictor `.Lr5a_p4(x0=mode, x1=dst, x2=stride, x3=flags)` part A: border + modes 0..4!
// local
[[nodiscard]] AlVal xa_r5a_vp8_pred4x4_a(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p4"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("ubfm"), int64_t{4}, int64_t{3}, int64_t{1}, int64_t{1}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("cbnz"), int64_t{4}, ".Lr5a_p4_hl"), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("movz"), int64_t{4}, int64_t{33153}, int64_t{0}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{4}, int64_t{4}, int64_t{4}, int64_t{16}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("str-w"), int64_t{4}, int64_t{31}, int64_t{0}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("b"), ".Lr5a_p4_td"), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p4_hl"), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("sub-i"), int64_t{5}, int64_t{1}, int64_t{1}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("ldr-b"), int64_t{6}, int64_t{5}, int64_t{0}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("str-b"), int64_t{6}, int64_t{31}, int64_t{3}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("add-r"), int64_t{5}, int64_t{5}, int64_t{2}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("ldr-b"), int64_t{6}, int64_t{5}, int64_t{0}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("str-b"), int64_t{6}, int64_t{31}, int64_t{2}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("add-r"), int64_t{5}, int64_t{5}, int64_t{2}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("ldr-b"), int64_t{6}, int64_t{5}, int64_t{0}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("str-b"), int64_t{6}, int64_t{31}, int64_t{1}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("add-r"), int64_t{5}, int64_t{5}, int64_t{2}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("ldr-b"), int64_t{6}, int64_t{5}, int64_t{0}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("str-b"), int64_t{6}, int64_t{31}, int64_t{0}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p4_td"), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("ubfm"), int64_t{4}, int64_t{3}, int64_t{0}, int64_t{0}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("cbnz"), int64_t{4}, ".Lr5a_p4_ht"), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("movz"), int64_t{4}, int64_t{127}, int64_t{0}), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("str-b"), int64_t{4}, int64_t{31}, int64_t{4}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{4}, int64_t{4}, int64_t{4}, int64_t{8}), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{4}, int64_t{4}, int64_t{4}, int64_t{16}), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("stur-w"), int64_t{4}, int64_t{31}, int64_t{5}), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("stur-w"), int64_t{4}, int64_t{31}, int64_t{9}), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("b"), ".Lr5a_p4_go"), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p4_ht"), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("sub-r"), int64_t{5}, int64_t{1}, int64_t{2}), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("ldr-w"), int64_t{6}, int64_t{5}, int64_t{0}), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("stur-w"), int64_t{6}, int64_t{31}, int64_t{5}), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{129}, int64_t{0}), _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("ubfm"), int64_t{4}, int64_t{3}, int64_t{1}, int64_t{1}), _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("cbz"), int64_t{4}, ".Lr5a_p4_ast"), _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("sub-i"), int64_t{7}, int64_t{5}, int64_t{1}), _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("ldr-b"), int64_t{6}, int64_t{7}, int64_t{0}), _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p4_ast"), _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("str-b"), int64_t{6}, int64_t{31}, int64_t{4}), _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("ubfm"), int64_t{4}, int64_t{3}, int64_t{2}, int64_t{2}), _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("cbnz"), int64_t{4}, ".Lr5a_p4_tr0"), _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = al_cons(sexp(al_sym("ubfm"), int64_t{4}, int64_t{3}, int64_t{3}, int64_t{3}), _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = al_cons(sexp(al_sym("cbnz"), int64_t{4}, ".Lr5a_p4_tr1"), _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{127}, int64_t{0}), _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{6}, int64_t{6}, int64_t{6}, int64_t{8}), _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{6}, int64_t{6}, int64_t{6}, int64_t{16}), _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = al_cons(sexp(al_sym("stur-w"), int64_t{6}, int64_t{31}, int64_t{9}), _x_th_50);
  [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("b"), ".Lr5a_p4_go"), _x_th_51);
  [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p4_tr1"), _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{3}, int64_t{5}, int64_t{6}), _x_th_53);
  [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{6}, int64_t{62}, int64_t{61}), _x_th_54);
  [[maybe_unused]] const auto _x_th_56 = al_cons(sexp(al_sym("mul"), int64_t{6}, int64_t{6}, int64_t{2}), _x_th_55);
  [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("sub-r"), int64_t{5}, int64_t{5}, int64_t{6}), _x_th_56);
  [[maybe_unused]] const auto _x_th_58 = al_cons(sexp(al_sym("ubfm"), int64_t{4}, int64_t{3}, int64_t{4}, int64_t{4}), _x_th_57);
  [[maybe_unused]] const auto _x_th_59 = al_cons(sexp(al_sym("cbnz"), int64_t{4}, ".Lr5a_p4_tr0"), _x_th_58);
  [[maybe_unused]] const auto _x_th_60 = al_cons(sexp(al_sym("ldr-b"), int64_t{6}, int64_t{5}, int64_t{3}), _x_th_59);
  [[maybe_unused]] const auto _x_th_61 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{6}, int64_t{6}, int64_t{6}, int64_t{8}), _x_th_60);
  [[maybe_unused]] const auto _x_th_62 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{6}, int64_t{6}, int64_t{6}, int64_t{16}), _x_th_61);
  [[maybe_unused]] const auto _x_th_63 = al_cons(sexp(al_sym("stur-w"), int64_t{6}, int64_t{31}, int64_t{9}), _x_th_62);
  [[maybe_unused]] const auto _x_th_64 = al_cons(sexp(al_sym("b"), ".Lr5a_p4_go"), _x_th_63);
  [[maybe_unused]] const auto _x_th_65 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p4_tr0"), _x_th_64);
  [[maybe_unused]] const auto _x_th_66 = al_cons(sexp(al_sym("ldr-w"), int64_t{6}, int64_t{5}, int64_t{4}), _x_th_65);
  [[maybe_unused]] const auto _x_th_67 = al_cons(sexp(al_sym("stur-w"), int64_t{6}, int64_t{31}, int64_t{9}), _x_th_66);
  [[maybe_unused]] const auto _x_th_68 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p4_go"), _x_th_67);
  [[maybe_unused]] const auto _x_th_69 = al_cons(sexp(al_sym("cbnz"), int64_t{0}, ".Lr5a_p4_m1"), _x_th_68);
  [[maybe_unused]] const auto _x_th_70 = al_cons(sexp(al_sym("ldr-b"), int64_t{4}, int64_t{31}, int64_t{0}), _x_th_69);
  [[maybe_unused]] const auto _x_th_71 = al_cons(sexp(al_sym("ldr-b"), int64_t{5}, int64_t{31}, int64_t{1}), _x_th_70);
  [[maybe_unused]] const auto _x_th_72 = al_cons(sexp(al_sym("add-r"), int64_t{4}, int64_t{4}, int64_t{5}), _x_th_71);
  [[maybe_unused]] const auto _x_th_73 = al_cons(sexp(al_sym("ldr-b"), int64_t{5}, int64_t{31}, int64_t{2}), _x_th_72);
  [[maybe_unused]] const auto _x_th_74 = al_cons(sexp(al_sym("add-r"), int64_t{4}, int64_t{4}, int64_t{5}), _x_th_73);
  [[maybe_unused]] const auto _x_th_75 = al_cons(sexp(al_sym("ldr-b"), int64_t{5}, int64_t{31}, int64_t{3}), _x_th_74);
  [[maybe_unused]] const auto _x_th_76 = al_cons(sexp(al_sym("add-r"), int64_t{4}, int64_t{4}, int64_t{5}), _x_th_75);
  [[maybe_unused]] const auto _x_th_77 = al_cons(sexp(al_sym("ldr-b"), int64_t{5}, int64_t{31}, int64_t{5}), _x_th_76);
  [[maybe_unused]] const auto _x_th_78 = al_cons(sexp(al_sym("add-r"), int64_t{4}, int64_t{4}, int64_t{5}), _x_th_77);
  [[maybe_unused]] const auto _x_th_79 = al_cons(sexp(al_sym("ldr-b"), int64_t{5}, int64_t{31}, int64_t{6}), _x_th_78);
  [[maybe_unused]] const auto _x_th_80 = al_cons(sexp(al_sym("add-r"), int64_t{4}, int64_t{4}, int64_t{5}), _x_th_79);
  [[maybe_unused]] const auto _x_th_81 = al_cons(sexp(al_sym("ldr-b"), int64_t{5}, int64_t{31}, int64_t{7}), _x_th_80);
  [[maybe_unused]] const auto _x_th_82 = al_cons(sexp(al_sym("add-r"), int64_t{4}, int64_t{4}, int64_t{5}), _x_th_81);
  [[maybe_unused]] const auto _x_th_83 = al_cons(sexp(al_sym("ldr-b"), int64_t{5}, int64_t{31}, int64_t{8}), _x_th_82);
  [[maybe_unused]] const auto _x_th_84 = al_cons(sexp(al_sym("add-r"), int64_t{4}, int64_t{4}, int64_t{5}), _x_th_83);
  [[maybe_unused]] const auto _x_th_85 = al_cons(sexp(al_sym("add-i"), int64_t{4}, int64_t{4}, int64_t{4}), _x_th_84);
  [[maybe_unused]] const auto _x_th_86 = al_cons(sexp(al_sym("ubfm"), int64_t{4}, int64_t{4}, int64_t{3}, int64_t{63}), _x_th_85);
  [[maybe_unused]] const auto _x_th_87 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{4}, int64_t{4}, int64_t{4}, int64_t{8}), _x_th_86);
  [[maybe_unused]] const auto _x_th_88 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{4}, int64_t{4}, int64_t{4}, int64_t{16}), _x_th_87);
  [[maybe_unused]] const auto _x_th_89 = al_cons(sexp(al_sym("str-w"), int64_t{4}, int64_t{1}, int64_t{0}), _x_th_88);
  [[maybe_unused]] const auto _x_th_90 = al_cons(sexp(al_sym("add-r"), int64_t{1}, int64_t{1}, int64_t{2}), _x_th_89);
  [[maybe_unused]] const auto _x_th_91 = al_cons(sexp(al_sym("str-w"), int64_t{4}, int64_t{1}, int64_t{0}), _x_th_90);
  [[maybe_unused]] const auto _x_th_92 = al_cons(sexp(al_sym("add-r"), int64_t{1}, int64_t{1}, int64_t{2}), _x_th_91);
  [[maybe_unused]] const auto _x_th_93 = al_cons(sexp(al_sym("str-w"), int64_t{4}, int64_t{1}, int64_t{0}), _x_th_92);
  [[maybe_unused]] const auto _x_th_94 = al_cons(sexp(al_sym("add-r"), int64_t{1}, int64_t{1}, int64_t{2}), _x_th_93);
  [[maybe_unused]] const auto _x_th_95 = al_cons(sexp(al_sym("str-w"), int64_t{4}, int64_t{1}, int64_t{0}), _x_th_94);
  [[maybe_unused]] const auto _x_th_96 = al_cons(sexp(al_sym("b"), ".Lr5a_p4_dn"), _x_th_95);
  [[maybe_unused]] const auto _x_th_97 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p4_m1"), _x_th_96);
  [[maybe_unused]] const auto _x_th_98 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{1}), _x_th_97);
  [[maybe_unused]] const auto _x_th_99 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_p4_m2"), _x_th_98);
  [[maybe_unused]] const auto _x_th_100 = al_cons(sexp(al_sym("ldr-b"), int64_t{4}, int64_t{31}, int64_t{4}), _x_th_99);
  [[maybe_unused]] const auto _x_th_101 = al_cons(sexp(al_sym("movz"), int64_t{5}, int64_t{0}, int64_t{0}), _x_th_100);
  [[maybe_unused]] const auto _x_th_102 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p4_tmr"), _x_th_101);
  [[maybe_unused]] const auto _x_th_103 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{3}, int64_t{0}), _x_th_102);
  [[maybe_unused]] const auto _x_th_104 = al_cons(sexp(al_sym("sub-r"), int64_t{6}, int64_t{6}, int64_t{5}), _x_th_103);
  [[maybe_unused]] const auto _x_th_105 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{31}, int64_t{0}), _x_th_104);
  [[maybe_unused]] const auto _x_th_106 = al_cons(sexp(al_sym("ldr-rb"), int64_t{6}, int64_t{7}, int64_t{6}, int64_t{0}), _x_th_105);
  [[maybe_unused]] const auto _x_th_107 = al_cons(sexp(al_sym("sub-r"), int64_t{6}, int64_t{6}, int64_t{4}), _x_th_106);
  [[maybe_unused]] const auto _x_th_108 = al_cons(sexp(al_sym("movz"), int64_t{8}, int64_t{0}, int64_t{0}), _x_th_107);
  [[maybe_unused]] const auto _x_th_109 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p4_tmc"), _x_th_108);
  [[maybe_unused]] const auto _x_th_110 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{31}, int64_t{5}), _x_th_109);
  [[maybe_unused]] const auto _x_th_111 = al_cons(sexp(al_sym("ldr-rb"), int64_t{9}, int64_t{7}, int64_t{8}, int64_t{0}), _x_th_110);
  [[maybe_unused]] const auto _x_th_112 = al_cons(sexp(al_sym("add-r"), int64_t{9}, int64_t{9}, int64_t{6}), _x_th_111);
  [[maybe_unused]] const auto _x_th_113 = al_cons(sexp(al_sym("cmp-i"), int64_t{9}, int64_t{0}), _x_th_112);
  [[maybe_unused]] const auto _x_th_114 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr5a_p4_t0"), _x_th_113);
  [[maybe_unused]] const auto _x_th_115 = al_cons(sexp(al_sym("movz"), int64_t{9}, int64_t{0}, int64_t{0}), _x_th_114);
  [[maybe_unused]] const auto _x_th_116 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p4_t0"), _x_th_115);
  [[maybe_unused]] const auto _x_th_117 = al_cons(sexp(al_sym("cmp-i"), int64_t{9}, int64_t{255}), _x_th_116);
  [[maybe_unused]] const auto _x_th_118 = al_cons(sexp(al_sym("bcond"), "le", ".Lr5a_p4_t1"), _x_th_117);
  [[maybe_unused]] const auto _x_th_119 = al_cons(sexp(al_sym("movz"), int64_t{9}, int64_t{255}, int64_t{0}), _x_th_118);
  [[maybe_unused]] const auto _x_th_120 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p4_t1"), _x_th_119);
  [[maybe_unused]] const auto _x_th_121 = al_cons(sexp(al_sym("str-rb"), int64_t{9}, int64_t{1}, int64_t{8}, int64_t{0}), _x_th_120);
  [[maybe_unused]] const auto _x_th_122 = al_cons(sexp(al_sym("add-i"), int64_t{8}, int64_t{8}, int64_t{1}), _x_th_121);
  [[maybe_unused]] const auto _x_th_123 = al_cons(sexp(al_sym("cmp-i"), int64_t{8}, int64_t{4}), _x_th_122);
  [[maybe_unused]] const auto _x_th_124 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_p4_tmc"), _x_th_123);
  [[maybe_unused]] const auto _x_th_125 = al_cons(sexp(al_sym("add-r"), int64_t{1}, int64_t{1}, int64_t{2}), _x_th_124);
  [[maybe_unused]] const auto _x_th_126 = al_cons(sexp(al_sym("add-i"), int64_t{5}, int64_t{5}, int64_t{1}), _x_th_125);
  [[maybe_unused]] const auto _x_th_127 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{4}), _x_th_126);
  [[maybe_unused]] const auto _x_th_128 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_p4_tmr"), _x_th_127);
  [[maybe_unused]] const auto _x_th_129 = al_cons(sexp(al_sym("b"), ".Lr5a_p4_dn"), _x_th_128);
  [[maybe_unused]] const auto _x_th_130 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p4_m2"), _x_th_129);
  [[maybe_unused]] const auto _x_th_131 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{2}), _x_th_130);
  [[maybe_unused]] const auto _x_th_132 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_p4_m3"), _x_th_131);
  [[maybe_unused]] const auto _x_th_133 = xa_r5a_p4_a3(int64_t{4}, int64_t{4}, int64_t{5}, int64_t{6}, _x_th_132);
  [[maybe_unused]] const auto _x_th_134 = xa_r5a_p4_a3(int64_t{5}, int64_t{5}, int64_t{6}, int64_t{7}, _x_th_133);
  [[maybe_unused]] const auto _x_th_135 = xa_r5a_p4_a3(int64_t{6}, int64_t{6}, int64_t{7}, int64_t{8}, _x_th_134);
  [[maybe_unused]] const auto _x_th_136 = xa_r5a_p4_a3(int64_t{7}, int64_t{7}, int64_t{8}, int64_t{9}, _x_th_135);
  [[maybe_unused]] const auto _x_th_137 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{4}, int64_t{4}, int64_t{5}, int64_t{8}), _x_th_136);
  [[maybe_unused]] const auto _x_th_138 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{4}, int64_t{4}, int64_t{6}, int64_t{16}), _x_th_137);
  [[maybe_unused]] const auto _x_th_139 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{4}, int64_t{4}, int64_t{7}, int64_t{24}), _x_th_138);
  [[maybe_unused]] const auto _x_th_140 = al_cons(sexp(al_sym("str-w"), int64_t{4}, int64_t{1}, int64_t{0}), _x_th_139);
  [[maybe_unused]] const auto _x_th_141 = al_cons(sexp(al_sym("add-r"), int64_t{1}, int64_t{1}, int64_t{2}), _x_th_140);
  [[maybe_unused]] const auto _x_th_142 = al_cons(sexp(al_sym("str-w"), int64_t{4}, int64_t{1}, int64_t{0}), _x_th_141);
  [[maybe_unused]] const auto _x_th_143 = al_cons(sexp(al_sym("add-r"), int64_t{1}, int64_t{1}, int64_t{2}), _x_th_142);
  [[maybe_unused]] const auto _x_th_144 = al_cons(sexp(al_sym("str-w"), int64_t{4}, int64_t{1}, int64_t{0}), _x_th_143);
  [[maybe_unused]] const auto _x_th_145 = al_cons(sexp(al_sym("add-r"), int64_t{1}, int64_t{1}, int64_t{2}), _x_th_144);
  [[maybe_unused]] const auto _x_th_146 = al_cons(sexp(al_sym("str-w"), int64_t{4}, int64_t{1}, int64_t{0}), _x_th_145);
  [[maybe_unused]] const auto _x_th_147 = al_cons(sexp(al_sym("b"), ".Lr5a_p4_dn"), _x_th_146);
  [[maybe_unused]] const auto _x_th_148 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p4_m3"), _x_th_147);
  [[maybe_unused]] const auto _x_th_149 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{3}), _x_th_148);
  [[maybe_unused]] const auto _x_th_150 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_p4_m4"), _x_th_149);
  [[maybe_unused]] const auto _x_th_151 = xa_r5a_p4_a3(int64_t{4}, int64_t{4}, int64_t{3}, int64_t{2}, _x_th_150);
  [[maybe_unused]] const auto _x_th_152 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{4}, int64_t{4}, int64_t{4}, int64_t{8}), _x_th_151);
  [[maybe_unused]] const auto _x_th_153 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{4}, int64_t{4}, int64_t{4}, int64_t{16}), _x_th_152);
  [[maybe_unused]] const auto _x_th_154 = al_cons(sexp(al_sym("str-w"), int64_t{4}, int64_t{1}, int64_t{0}), _x_th_153);
  [[maybe_unused]] const auto _x_th_155 = xa_r5a_p4_a3(int64_t{4}, int64_t{3}, int64_t{2}, int64_t{1}, _x_th_154);
  [[maybe_unused]] const auto _x_th_156 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{4}, int64_t{4}, int64_t{4}, int64_t{8}), _x_th_155);
  [[maybe_unused]] const auto _x_th_157 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{4}, int64_t{4}, int64_t{4}, int64_t{16}), _x_th_156);
  [[maybe_unused]] const auto _x_th_158 = al_cons(sexp(al_sym("add-r"), int64_t{1}, int64_t{1}, int64_t{2}), _x_th_157);
  [[maybe_unused]] const auto _x_th_159 = al_cons(sexp(al_sym("str-w"), int64_t{4}, int64_t{1}, int64_t{0}), _x_th_158);
  [[maybe_unused]] const auto _x_th_160 = xa_r5a_p4_a3(int64_t{4}, int64_t{2}, int64_t{1}, int64_t{0}, _x_th_159);
  [[maybe_unused]] const auto _x_th_161 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{4}, int64_t{4}, int64_t{4}, int64_t{8}), _x_th_160);
  [[maybe_unused]] const auto _x_th_162 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{4}, int64_t{4}, int64_t{4}, int64_t{16}), _x_th_161);
  [[maybe_unused]] const auto _x_th_163 = al_cons(sexp(al_sym("add-r"), int64_t{1}, int64_t{1}, int64_t{2}), _x_th_162);
  [[maybe_unused]] const auto _x_th_164 = al_cons(sexp(al_sym("str-w"), int64_t{4}, int64_t{1}, int64_t{0}), _x_th_163);
  [[maybe_unused]] const auto _x_th_165 = xa_r5a_p4_a3(int64_t{4}, int64_t{1}, int64_t{0}, int64_t{0}, _x_th_164);
  [[maybe_unused]] const auto _x_th_166 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{4}, int64_t{4}, int64_t{4}, int64_t{8}), _x_th_165);
  [[maybe_unused]] const auto _x_th_167 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{4}, int64_t{4}, int64_t{4}, int64_t{16}), _x_th_166);
  [[maybe_unused]] const auto _x_th_168 = al_cons(sexp(al_sym("add-r"), int64_t{1}, int64_t{1}, int64_t{2}), _x_th_167);
  [[maybe_unused]] const auto _x_th_169 = al_cons(sexp(al_sym("str-w"), int64_t{4}, int64_t{1}, int64_t{0}), _x_th_168);
  [[maybe_unused]] const auto _x_th_170 = al_cons(sexp(al_sym("b"), ".Lr5a_p4_dn"), _x_th_169);
  [[maybe_unused]] const auto _x_th_171 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p4_m4"), _x_th_170);
  [[maybe_unused]] const auto _x_th_172 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{4}), _x_th_171);
  [[maybe_unused]] const auto _x_th_173 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_p4_m5"), _x_th_172);
  [[maybe_unused]] const auto _x_th_174 = xa_r5a_p4_a3(int64_t{4}, int64_t{0}, int64_t{1}, int64_t{2}, _x_th_173);
  [[maybe_unused]] const auto _x_th_175 = xa_r5a_p4_a3(int64_t{5}, int64_t{1}, int64_t{2}, int64_t{3}, _x_th_174);
  [[maybe_unused]] const auto _x_th_176 = xa_r5a_p4_a3(int64_t{6}, int64_t{2}, int64_t{3}, int64_t{4}, _x_th_175);
  [[maybe_unused]] const auto _x_th_177 = xa_r5a_p4_a3(int64_t{7}, int64_t{3}, int64_t{4}, int64_t{5}, _x_th_176);
  [[maybe_unused]] const auto _x_th_178 = xa_r5a_p4_a3(int64_t{8}, int64_t{4}, int64_t{5}, int64_t{6}, _x_th_177);
  [[maybe_unused]] const auto _x_th_179 = xa_r5a_p4_a3(int64_t{9}, int64_t{5}, int64_t{6}, int64_t{7}, _x_th_178);
  [[maybe_unused]] const auto _x_th_180 = xa_r5a_p4_a3(int64_t{10}, int64_t{6}, int64_t{7}, int64_t{8}, _x_th_179);
  [[maybe_unused]] const auto _x_th_181 = xa_r5a_p4_strow(int64_t{7}, int64_t{8}, int64_t{9}, int64_t{10}, int64_t{0}, _x_th_180);
  [[maybe_unused]] const auto _x_th_182 = xa_r5a_p4_strow(int64_t{6}, int64_t{7}, int64_t{8}, int64_t{9}, int64_t{1}, _x_th_181);
  [[maybe_unused]] const auto _x_th_183 = xa_r5a_p4_strow(int64_t{5}, int64_t{6}, int64_t{7}, int64_t{8}, int64_t{2}, _x_th_182);
  [[maybe_unused]] const auto _x_th_184 = xa_r5a_p4_strow(int64_t{4}, int64_t{5}, int64_t{6}, int64_t{7}, int64_t{3}, _x_th_183);
  return al_cons(sexp(al_sym("b"), ".Lr5a_p4_dn"), _x_th_184);
}

/// Emit exact RFC 6386 4x4 VP8 intra predictor `.Lr5a_p4` part B: modes 5..9 (VR, LD, VL, HD, HU) + exit!
// local
[[nodiscard]] AlVal xa_r5a_vp8_pred4x4_b(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p4_m5"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{5}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_p4_m6"), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_r5a_p4_a2(int64_t{4}, int64_t{4}, int64_t{5}, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_r5a_p4_a2(int64_t{5}, int64_t{5}, int64_t{6}, _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_r5a_p4_a2(int64_t{6}, int64_t{6}, int64_t{7}, _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_r5a_p4_a2(int64_t{7}, int64_t{7}, int64_t{8}, _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_r5a_p4_a3(int64_t{8}, int64_t{1}, int64_t{2}, int64_t{3}, _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_r5a_p4_a3(int64_t{9}, int64_t{2}, int64_t{3}, int64_t{4}, _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_r5a_p4_a3(int64_t{10}, int64_t{3}, int64_t{4}, int64_t{5}, _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_r5a_p4_a3(int64_t{11}, int64_t{4}, int64_t{5}, int64_t{6}, _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = xa_r5a_p4_a3(int64_t{12}, int64_t{5}, int64_t{6}, int64_t{7}, _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xa_r5a_p4_a3(int64_t{13}, int64_t{6}, int64_t{7}, int64_t{8}, _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = xa_r5a_p4_strow(int64_t{4}, int64_t{5}, int64_t{6}, int64_t{7}, int64_t{0}, _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = xa_r5a_p4_strow(
    int64_t{10},
    int64_t{11},
    int64_t{12},
    int64_t{13},
    int64_t{1},
    _x_th_15
  );
  [[maybe_unused]] const auto _x_th_17 = xa_r5a_p4_strow(int64_t{9}, int64_t{4}, int64_t{5}, int64_t{6}, int64_t{2}, _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = xa_r5a_p4_strow(int64_t{8}, int64_t{10}, int64_t{11}, int64_t{12}, int64_t{3}, _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("b"), ".Lr5a_p4_dn"), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p4_m6"), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{6}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_p4_m7"), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = xa_r5a_p4_a3(int64_t{4}, int64_t{5}, int64_t{6}, int64_t{7}, _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = xa_r5a_p4_a3(int64_t{5}, int64_t{6}, int64_t{7}, int64_t{8}, _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = xa_r5a_p4_a3(int64_t{6}, int64_t{7}, int64_t{8}, int64_t{9}, _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = xa_r5a_p4_a3(int64_t{7}, int64_t{8}, int64_t{9}, int64_t{10}, _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = xa_r5a_p4_a3(int64_t{8}, int64_t{9}, int64_t{10}, int64_t{11}, _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = xa_r5a_p4_a3(int64_t{9}, int64_t{10}, int64_t{11}, int64_t{12}, _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = xa_r5a_p4_a3(int64_t{10}, int64_t{11}, int64_t{12}, int64_t{12}, _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = xa_r5a_p4_strow(int64_t{4}, int64_t{5}, int64_t{6}, int64_t{7}, int64_t{0}, _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = xa_r5a_p4_strow(int64_t{5}, int64_t{6}, int64_t{7}, int64_t{8}, int64_t{1}, _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = xa_r5a_p4_strow(int64_t{6}, int64_t{7}, int64_t{8}, int64_t{9}, int64_t{2}, _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = xa_r5a_p4_strow(int64_t{7}, int64_t{8}, int64_t{9}, int64_t{10}, int64_t{3}, _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("b"), ".Lr5a_p4_dn"), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p4_m7"), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{7}), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_p4_m8"), _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = xa_r5a_p4_a2(int64_t{4}, int64_t{5}, int64_t{6}, _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = xa_r5a_p4_a2(int64_t{5}, int64_t{6}, int64_t{7}, _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = xa_r5a_p4_a2(int64_t{6}, int64_t{7}, int64_t{8}, _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = xa_r5a_p4_a2(int64_t{7}, int64_t{8}, int64_t{9}, _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = xa_r5a_p4_a3(int64_t{8}, int64_t{5}, int64_t{6}, int64_t{7}, _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = xa_r5a_p4_a3(int64_t{9}, int64_t{6}, int64_t{7}, int64_t{8}, _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = xa_r5a_p4_a3(int64_t{10}, int64_t{7}, int64_t{8}, int64_t{9}, _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = xa_r5a_p4_a3(int64_t{11}, int64_t{8}, int64_t{9}, int64_t{10}, _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = xa_r5a_p4_a3(int64_t{12}, int64_t{9}, int64_t{10}, int64_t{11}, _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = xa_r5a_p4_a3(int64_t{13}, int64_t{10}, int64_t{11}, int64_t{12}, _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = xa_r5a_p4_strow(int64_t{4}, int64_t{5}, int64_t{6}, int64_t{7}, int64_t{0}, _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = xa_r5a_p4_strow(int64_t{8}, int64_t{9}, int64_t{10}, int64_t{11}, int64_t{1}, _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = xa_r5a_p4_strow(int64_t{5}, int64_t{6}, int64_t{7}, int64_t{12}, int64_t{2}, _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = xa_r5a_p4_strow(int64_t{9}, int64_t{10}, int64_t{11}, int64_t{13}, int64_t{3}, _x_th_50);
  [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("b"), ".Lr5a_p4_dn"), _x_th_51);
  [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p4_m8"), _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{8}), _x_th_53);
  [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_p4_m9"), _x_th_54);
  [[maybe_unused]] const auto _x_th_56 = xa_r5a_p4_a2(int64_t{4}, int64_t{3}, int64_t{4}, _x_th_55);
  [[maybe_unused]] const auto _x_th_57 = xa_r5a_p4_a2(int64_t{5}, int64_t{2}, int64_t{3}, _x_th_56);
  [[maybe_unused]] const auto _x_th_58 = xa_r5a_p4_a2(int64_t{6}, int64_t{1}, int64_t{2}, _x_th_57);
  [[maybe_unused]] const auto _x_th_59 = xa_r5a_p4_a2(int64_t{7}, int64_t{0}, int64_t{1}, _x_th_58);
  [[maybe_unused]] const auto _x_th_60 = xa_r5a_p4_a3(int64_t{8}, int64_t{2}, int64_t{3}, int64_t{4}, _x_th_59);
  [[maybe_unused]] const auto _x_th_61 = xa_r5a_p4_a3(int64_t{9}, int64_t{3}, int64_t{4}, int64_t{5}, _x_th_60);
  [[maybe_unused]] const auto _x_th_62 = xa_r5a_p4_a3(int64_t{10}, int64_t{4}, int64_t{5}, int64_t{6}, _x_th_61);
  [[maybe_unused]] const auto _x_th_63 = xa_r5a_p4_a3(int64_t{11}, int64_t{5}, int64_t{6}, int64_t{7}, _x_th_62);
  [[maybe_unused]] const auto _x_th_64 = xa_r5a_p4_a3(int64_t{12}, int64_t{1}, int64_t{2}, int64_t{3}, _x_th_63);
  [[maybe_unused]] const auto _x_th_65 = xa_r5a_p4_a3(int64_t{13}, int64_t{0}, int64_t{1}, int64_t{2}, _x_th_64);
  [[maybe_unused]] const auto _x_th_66 = xa_r5a_p4_strow(int64_t{4}, int64_t{9}, int64_t{10}, int64_t{11}, int64_t{0}, _x_th_65);
  [[maybe_unused]] const auto _x_th_67 = xa_r5a_p4_strow(int64_t{5}, int64_t{8}, int64_t{4}, int64_t{9}, int64_t{1}, _x_th_66);
  [[maybe_unused]] const auto _x_th_68 = xa_r5a_p4_strow(int64_t{6}, int64_t{12}, int64_t{5}, int64_t{8}, int64_t{2}, _x_th_67);
  [[maybe_unused]] const auto _x_th_69 = xa_r5a_p4_strow(int64_t{7}, int64_t{13}, int64_t{6}, int64_t{12}, int64_t{3}, _x_th_68);
  [[maybe_unused]] const auto _x_th_70 = al_cons(sexp(al_sym("b"), ".Lr5a_p4_dn"), _x_th_69);
  [[maybe_unused]] const auto _x_th_71 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p4_m9"), _x_th_70);
  [[maybe_unused]] const auto _x_th_72 = xa_r5a_p4_a2(int64_t{4}, int64_t{3}, int64_t{2}, _x_th_71);
  [[maybe_unused]] const auto _x_th_73 = xa_r5a_p4_a2(int64_t{5}, int64_t{2}, int64_t{1}, _x_th_72);
  [[maybe_unused]] const auto _x_th_74 = xa_r5a_p4_a2(int64_t{6}, int64_t{1}, int64_t{0}, _x_th_73);
  [[maybe_unused]] const auto _x_th_75 = xa_r5a_p4_a3(int64_t{7}, int64_t{3}, int64_t{2}, int64_t{1}, _x_th_74);
  [[maybe_unused]] const auto _x_th_76 = xa_r5a_p4_a3(int64_t{8}, int64_t{2}, int64_t{1}, int64_t{0}, _x_th_75);
  [[maybe_unused]] const auto _x_th_77 = xa_r5a_p4_a3(int64_t{9}, int64_t{1}, int64_t{0}, int64_t{0}, _x_th_76);
  [[maybe_unused]] const auto _x_th_78 = al_cons(sexp(al_sym("ldr-b"), int64_t{10}, int64_t{31}, int64_t{0}), _x_th_77);
  [[maybe_unused]] const auto _x_th_79 = xa_r5a_p4_strow(int64_t{4}, int64_t{7}, int64_t{5}, int64_t{8}, int64_t{0}, _x_th_78);
  [[maybe_unused]] const auto _x_th_80 = xa_r5a_p4_strow(int64_t{5}, int64_t{8}, int64_t{6}, int64_t{9}, int64_t{1}, _x_th_79);
  [[maybe_unused]] const auto _x_th_81 = xa_r5a_p4_strow(int64_t{6}, int64_t{9}, int64_t{10}, int64_t{10}, int64_t{2}, _x_th_80);
  [[maybe_unused]] const auto _x_th_82 = xa_r5a_p4_strow(
    int64_t{10},
    int64_t{10},
    int64_t{10},
    int64_t{10},
    int64_t{3},
    _x_th_81
  );
  [[maybe_unused]] const auto _x_th_83 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p4_dn"), _x_th_82);
  [[maybe_unused]] const auto _x_th_84 = al_cons(sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}), _x_th_83);
  return al_cons(sexp(al_sym("ret")), _x_th_84);
}

/// Emit inline 4x4 WHT for Lr5a_vp8_res: [sp+160..191] -> tmp [sp+1024..1087] -> y2_dc [sp+160..191] + nz check!
// local
[[nodiscard]] AlVal xa_r5a_vp8_wht(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("movz"), int64_t{9}, int64_t{0}, int64_t{0}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_wv"), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{31}, int64_t{160}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{6}, int64_t{6}, int64_t{9}, int64_t{1}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ldr-h"), int64_t{0}, int64_t{6}, int64_t{0}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("sbfm"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{15}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("ldr-h"), int64_t{1}, int64_t{6}, int64_t{8}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("sbfm"), int64_t{1}, int64_t{1}, int64_t{0}, int64_t{15}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("ldr-h"), int64_t{2}, int64_t{6}, int64_t{16}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("sbfm"), int64_t{2}, int64_t{2}, int64_t{0}, int64_t{15}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("ldr-h"), int64_t{6}, int64_t{6}, int64_t{24}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("sbfm"), int64_t{6}, int64_t{6}, int64_t{0}, int64_t{15}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{0}, int64_t{6}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("sub-r"), int64_t{0}, int64_t{0}, int64_t{6}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("add-r"), int64_t{8}, int64_t{1}, int64_t{2}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("sub-r"), int64_t{10}, int64_t{1}, int64_t{2}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{31}, int64_t{1024}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{11}, int64_t{11}, int64_t{9}, int64_t{2}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("add-r"), int64_t{1}, int64_t{7}, int64_t{8}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("str-w"), int64_t{1}, int64_t{11}, int64_t{0}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("add-r"), int64_t{1}, int64_t{0}, int64_t{10}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("str-w"), int64_t{1}, int64_t{11}, int64_t{16}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("sub-r"), int64_t{1}, int64_t{7}, int64_t{8}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("str-w"), int64_t{1}, int64_t{11}, int64_t{32}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("sub-r"), int64_t{1}, int64_t{0}, int64_t{10}), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("str-w"), int64_t{1}, int64_t{11}, int64_t{48}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("add-i"), int64_t{9}, int64_t{9}, int64_t{1}), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("cmp-i"), int64_t{9}, int64_t{4}), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_vf_wv"), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("movz"), int64_t{9}, int64_t{0}, int64_t{0}), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_wh"), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{31}, int64_t{1024}), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{11}, int64_t{11}, int64_t{9}, int64_t{4}), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("ldr-w"), int64_t{0}, int64_t{11}, int64_t{0}), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("sbfm"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{31}), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{3}), _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("ldr-w"), int64_t{1}, int64_t{11}, int64_t{4}), _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("sbfm"), int64_t{1}, int64_t{1}, int64_t{0}, int64_t{31}), _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("ldr-w"), int64_t{2}, int64_t{11}, int64_t{8}), _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("sbfm"), int64_t{2}, int64_t{2}, int64_t{0}, int64_t{31}), _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("ldr-w"), int64_t{6}, int64_t{11}, int64_t{12}), _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("sbfm"), int64_t{6}, int64_t{6}, int64_t{0}, int64_t{31}), _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{0}, int64_t{6}), _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("sub-r"), int64_t{0}, int64_t{0}, int64_t{6}), _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = al_cons(sexp(al_sym("add-r"), int64_t{8}, int64_t{1}, int64_t{2}), _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = al_cons(sexp(al_sym("sub-r"), int64_t{10}, int64_t{1}, int64_t{2}), _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{31}, int64_t{160}), _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{11}, int64_t{11}, int64_t{9}, int64_t{3}), _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = al_cons(sexp(al_sym("add-r"), int64_t{1}, int64_t{7}, int64_t{8}), _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = al_cons(sexp(al_sym("sbfm"), int64_t{1}, int64_t{1}, int64_t{3}, int64_t{63}), _x_th_50);
  [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("str-h"), int64_t{1}, int64_t{11}, int64_t{0}), _x_th_51);
  [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("add-r"), int64_t{1}, int64_t{0}, int64_t{10}), _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("sbfm"), int64_t{1}, int64_t{1}, int64_t{3}, int64_t{63}), _x_th_53);
  [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("str-h"), int64_t{1}, int64_t{11}, int64_t{2}), _x_th_54);
  [[maybe_unused]] const auto _x_th_56 = al_cons(sexp(al_sym("sub-r"), int64_t{1}, int64_t{7}, int64_t{8}), _x_th_55);
  [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("sbfm"), int64_t{1}, int64_t{1}, int64_t{3}, int64_t{63}), _x_th_56);
  [[maybe_unused]] const auto _x_th_58 = al_cons(sexp(al_sym("str-h"), int64_t{1}, int64_t{11}, int64_t{4}), _x_th_57);
  [[maybe_unused]] const auto _x_th_59 = al_cons(sexp(al_sym("sub-r"), int64_t{1}, int64_t{0}, int64_t{10}), _x_th_58);
  [[maybe_unused]] const auto _x_th_60 = al_cons(sexp(al_sym("sbfm"), int64_t{1}, int64_t{1}, int64_t{3}, int64_t{63}), _x_th_59);
  [[maybe_unused]] const auto _x_th_61 = al_cons(sexp(al_sym("str-h"), int64_t{1}, int64_t{11}, int64_t{6}), _x_th_60);
  [[maybe_unused]] const auto _x_th_62 = al_cons(sexp(al_sym("add-i"), int64_t{9}, int64_t{9}, int64_t{1}), _x_th_61);
  [[maybe_unused]] const auto _x_th_63 = al_cons(sexp(al_sym("cmp-i"), int64_t{9}, int64_t{4}), _x_th_62);
  [[maybe_unused]] const auto _x_th_64 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_vf_wh"), _x_th_63);
  [[maybe_unused]] const auto _x_th_65 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{160}), _x_th_64);
  [[maybe_unused]] const auto _x_th_66 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{168}), _x_th_65);
  [[maybe_unused]] const auto _x_th_67 = al_cons(sexp(al_sym("orr-r"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_66);
  [[maybe_unused]] const auto _x_th_68 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{176}), _x_th_67);
  [[maybe_unused]] const auto _x_th_69 = al_cons(sexp(al_sym("orr-r"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_68);
  [[maybe_unused]] const auto _x_th_70 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{184}), _x_th_69);
  [[maybe_unused]] const auto _x_th_71 = al_cons(sexp(al_sym("orr-r"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_70);
  [[maybe_unused]] const auto _x_th_72 = al_cons(sexp(al_sym("cbz"), int64_t{0}, ".Lr5a_vf_ystart"), _x_th_71);
  [[maybe_unused]] const auto _x_th_73 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{104}), _x_th_72);
  [[maybe_unused]] const auto _x_th_74 = al_cons(sexp(al_sym("movz"), int64_t{2}, int64_t{2}, int64_t{0}), _x_th_73);
  [[maybe_unused]] const auto _x_th_75 = al_cons(sexp(al_sym("orr-r"), int64_t{1}, int64_t{1}, int64_t{2}), _x_th_74);
  return al_cons(sexp(al_sym("str-x"), int64_t{1}, int64_t{31}, int64_t{104}), _x_th_75);
}

/// Emit per-MB recon phase `.Lr5a_vf_recon` for Lr5a_vp8_res (Y I16x16 or I4x4 + U + V pred & 4x4 IDCT!).
// local
[[nodiscard]] AlVal xa_r5a_vp8_recon(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_recon"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{96}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("cbnz"), int64_t{0}, ".Lr5a_vf_rif"), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("ldr-b"), int64_t{0}, int64_t{21}, int64_t{4}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{64}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("ldr-x"), int64_t{2}, int64_t{31}, int64_t{48}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("movz"), int64_t{3}, int64_t{16}, int64_t{0}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("ldr-x"), int64_t{4}, int64_t{31}, int64_t{32}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("ldr-x"), int64_t{5}, int64_t{31}, int64_t{56}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{0}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("cset"), int64_t{5}, "ne"), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("bl"), ".Lr5a_psq"), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{104}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{1}, int64_t{1}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("cbz"), int64_t{0}, ".Lr5a_vf_ruv"), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("movz"), int64_t{27}, int64_t{0}, int64_t{0}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_ryl"), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{31}, int64_t{192}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("ldr-rb"), int64_t{3}, int64_t{6}, int64_t{27}, int64_t{0}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{31}, int64_t{256}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{0}, int64_t{0}, int64_t{27}, int64_t{5}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("ldr-x"), int64_t{6}, int64_t{31}, int64_t{104}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{6}, int64_t{0}, int64_t{0}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("cbz"), int64_t{6}, ".Lr5a_vf_ryny"), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{31}, int64_t{160}), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{7}, int64_t{7}, int64_t{27}, int64_t{1}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("ldr-h"), int64_t{8}, int64_t{7}, int64_t{0}), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("str-h"), int64_t{8}, int64_t{0}, int64_t{0}), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("cmp-i"), int64_t{3}, int64_t{1}), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("bcond"), "gt", ".Lr5a_vf_rygo"), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("cbz"), int64_t{8}, ".Lr5a_vf_ryn"), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("b"), ".Lr5a_vf_rygo"), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_ryny"), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("cmp-i"), int64_t{3}, int64_t{1}), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("bcond"), "le", ".Lr5a_vf_ryn"), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("str-h"), int64_t{31}, int64_t{0}, int64_t{0}), _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_rygo"), _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("ldr-x"), int64_t{2}, int64_t{31}, int64_t{48}), _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{64}), _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{27}, int64_t{2}, int64_t{3}), _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{27}, int64_t{0}, int64_t{1}), _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("mul"), int64_t{6}, int64_t{6}, int64_t{2}), _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{1}, int64_t{1}, int64_t{6}, int64_t{2}), _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{1}, int64_t{1}, int64_t{7}, int64_t{2}), _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = al_cons(sexp(al_sym("bl"), ".Lr5a_vi_sub"), _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_ryn"), _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("add-i"), int64_t{27}, int64_t{27}, int64_t{1}), _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = al_cons(sexp(al_sym("cmp-i"), int64_t{27}, int64_t{16}), _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_vf_ryl"), _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = al_cons(sexp(al_sym("b"), ".Lr5a_vf_ruv"), _x_th_50);
  [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_rif"), _x_th_51);
  [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("movz"), int64_t{27}, int64_t{0}, int64_t{0}), _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_ril"), _x_th_53);
  [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{27}, int64_t{2}, int64_t{3}), _x_th_54);
  [[maybe_unused]] const auto _x_th_56 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{27}, int64_t{0}, int64_t{1}), _x_th_55);
  [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("ldr-x"), int64_t{3}, int64_t{31}, int64_t{32}), _x_th_56);
  [[maybe_unused]] const auto _x_th_58 = al_cons(sexp(al_sym("ubfm"), int64_t{8}, int64_t{3}, int64_t{61}, int64_t{60}), _x_th_57);
  [[maybe_unused]] const auto _x_th_59 = al_cons(sexp(al_sym("orr-r"), int64_t{3}, int64_t{3}, int64_t{8}), _x_th_58);
  [[maybe_unused]] const auto _x_th_60 = al_cons(sexp(al_sym("ldr-x"), int64_t{8}, int64_t{31}, int64_t{56}), _x_th_59);
  [[maybe_unused]] const auto _x_th_61 = al_cons(sexp(al_sym("cbz"), int64_t{8}, ".Lr5a_vf_rfl"), _x_th_60);
  [[maybe_unused]] const auto _x_th_62 = al_cons(sexp(al_sym("movz"), int64_t{9}, int64_t{2}, int64_t{0}), _x_th_61);
  [[maybe_unused]] const auto _x_th_63 = al_cons(sexp(al_sym("orr-r"), int64_t{3}, int64_t{3}, int64_t{9}), _x_th_62);
  [[maybe_unused]] const auto _x_th_64 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_rfl"), _x_th_63);
  [[maybe_unused]] const auto _x_th_65 = al_cons(sexp(al_sym("add-i"), int64_t{8}, int64_t{8}, int64_t{1}), _x_th_64);
  [[maybe_unused]] const auto _x_th_66 = al_cons(sexp(al_sym("ldr-x"), int64_t{9}, int64_t{31}, int64_t{40}), _x_th_65);
  [[maybe_unused]] const auto _x_th_67 = al_cons(sexp(al_sym("cmp-r"), int64_t{8}, int64_t{9}), _x_th_66);
  [[maybe_unused]] const auto _x_th_68 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5a_vf_rfr"), _x_th_67);
  [[maybe_unused]] const auto _x_th_69 = al_cons(sexp(al_sym("movz"), int64_t{9}, int64_t{16}, int64_t{0}), _x_th_68);
  [[maybe_unused]] const auto _x_th_70 = al_cons(sexp(al_sym("orr-r"), int64_t{3}, int64_t{3}, int64_t{9}), _x_th_69);
  [[maybe_unused]] const auto _x_th_71 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_rfr"), _x_th_70);
  [[maybe_unused]] const auto _x_th_72 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{3}, int64_t{3}, int64_t{6}, int64_t{5}), _x_th_71);
  [[maybe_unused]] const auto _x_th_73 = al_cons(sexp(al_sym("cbz"), int64_t{6}, ".Lr5a_vf_rsy"), _x_th_72);
  [[maybe_unused]] const auto _x_th_74 = al_cons(sexp(al_sym("movz"), int64_t{9}, int64_t{1}, int64_t{0}), _x_th_73);
  [[maybe_unused]] const auto _x_th_75 = al_cons(sexp(al_sym("orr-r"), int64_t{3}, int64_t{3}, int64_t{9}), _x_th_74);
  [[maybe_unused]] const auto _x_th_76 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_rsy"), _x_th_75);
  [[maybe_unused]] const auto _x_th_77 = al_cons(sexp(al_sym("cbz"), int64_t{7}, ".Lr5a_vf_rsx"), _x_th_76);
  [[maybe_unused]] const auto _x_th_78 = al_cons(sexp(al_sym("movz"), int64_t{9}, int64_t{2}, int64_t{0}), _x_th_77);
  [[maybe_unused]] const auto _x_th_79 = al_cons(sexp(al_sym("orr-r"), int64_t{3}, int64_t{3}, int64_t{9}), _x_th_78);
  [[maybe_unused]] const auto _x_th_80 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_rsx"), _x_th_79);
  [[maybe_unused]] const auto _x_th_81 = al_cons(sexp(al_sym("cmp-i"), int64_t{7}, int64_t{3}), _x_th_80);
  [[maybe_unused]] const auto _x_th_82 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5a_vf_rst"), _x_th_81);
  [[maybe_unused]] const auto _x_th_83 = al_cons(sexp(al_sym("movz"), int64_t{9}, int64_t{4}, int64_t{0}), _x_th_82);
  [[maybe_unused]] const auto _x_th_84 = al_cons(sexp(al_sym("orr-r"), int64_t{3}, int64_t{3}, int64_t{9}), _x_th_83);
  [[maybe_unused]] const auto _x_th_85 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_rst"), _x_th_84);
  [[maybe_unused]] const auto _x_th_86 = al_cons(sexp(al_sym("add-i"), int64_t{8}, int64_t{21}, int64_t{4}), _x_th_85);
  [[maybe_unused]] const auto _x_th_87 = al_cons(sexp(al_sym("ldr-rb"), int64_t{0}, int64_t{8}, int64_t{27}, int64_t{0}), _x_th_86);
  [[maybe_unused]] const auto _x_th_88 = al_cons(sexp(al_sym("ldr-x"), int64_t{2}, int64_t{31}, int64_t{48}), _x_th_87);
  [[maybe_unused]] const auto _x_th_89 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{64}), _x_th_88);
  [[maybe_unused]] const auto _x_th_90 = al_cons(sexp(al_sym("mul"), int64_t{8}, int64_t{6}, int64_t{2}), _x_th_89);
  [[maybe_unused]] const auto _x_th_91 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{1}, int64_t{1}, int64_t{8}, int64_t{2}), _x_th_90);
  [[maybe_unused]] const auto _x_th_92 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{1}, int64_t{1}, int64_t{7}, int64_t{2}), _x_th_91);
  [[maybe_unused]] const auto _x_th_93 = al_cons(sexp(al_sym("bl"), ".Lr5a_p4"), _x_th_92);
  [[maybe_unused]] const auto _x_th_94 = al_cons(sexp(al_sym("ldr-x"), int64_t{8}, int64_t{31}, int64_t{104}), _x_th_93);
  [[maybe_unused]] const auto _x_th_95 = al_cons(sexp(al_sym("ubfm"), int64_t{8}, int64_t{8}, int64_t{1}, int64_t{1}), _x_th_94);
  [[maybe_unused]] const auto _x_th_96 = al_cons(sexp(al_sym("cbz"), int64_t{8}, ".Lr5a_vf_rin"), _x_th_95);
  [[maybe_unused]] const auto _x_th_97 = al_cons(sexp(al_sym("add-i"), int64_t{8}, int64_t{31}, int64_t{192}), _x_th_96);
  [[maybe_unused]] const auto _x_th_98 = al_cons(sexp(al_sym("ldr-rb"), int64_t{3}, int64_t{8}, int64_t{27}, int64_t{0}), _x_th_97);
  [[maybe_unused]] const auto _x_th_99 = al_cons(sexp(al_sym("cbz"), int64_t{3}, ".Lr5a_vf_rin"), _x_th_98);
  [[maybe_unused]] const auto _x_th_100 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{31}, int64_t{256}), _x_th_99);
  [[maybe_unused]] const auto _x_th_101 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{0}, int64_t{0}, int64_t{27}, int64_t{5}), _x_th_100);
  [[maybe_unused]] const auto _x_th_102 = al_cons(sexp(al_sym("ldr-x"), int64_t{2}, int64_t{31}, int64_t{48}), _x_th_101);
  [[maybe_unused]] const auto _x_th_103 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{64}), _x_th_102);
  [[maybe_unused]] const auto _x_th_104 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{27}, int64_t{2}, int64_t{3}), _x_th_103);
  [[maybe_unused]] const auto _x_th_105 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{27}, int64_t{0}, int64_t{1}), _x_th_104);
  [[maybe_unused]] const auto _x_th_106 = al_cons(sexp(al_sym("mul"), int64_t{8}, int64_t{6}, int64_t{2}), _x_th_105);
  [[maybe_unused]] const auto _x_th_107 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{1}, int64_t{1}, int64_t{8}, int64_t{2}), _x_th_106);
  [[maybe_unused]] const auto _x_th_108 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{1}, int64_t{1}, int64_t{7}, int64_t{2}), _x_th_107);
  [[maybe_unused]] const auto _x_th_109 = al_cons(sexp(al_sym("bl"), ".Lr5a_vi_sub"), _x_th_108);
  [[maybe_unused]] const auto _x_th_110 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_rin"), _x_th_109);
  [[maybe_unused]] const auto _x_th_111 = al_cons(sexp(al_sym("add-i"), int64_t{27}, int64_t{27}, int64_t{1}), _x_th_110);
  [[maybe_unused]] const auto _x_th_112 = al_cons(sexp(al_sym("cmp-i"), int64_t{27}, int64_t{16}), _x_th_111);
  [[maybe_unused]] const auto _x_th_113 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_vf_ril"), _x_th_112);
  [[maybe_unused]] const auto _x_th_114 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_ruv"), _x_th_113);
  [[maybe_unused]] const auto _x_th_115 = al_cons(sexp(al_sym("ldr-b"), int64_t{0}, int64_t{21}, int64_t{3}), _x_th_114);
  [[maybe_unused]] const auto _x_th_116 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{72}), _x_th_115);
  [[maybe_unused]] const auto _x_th_117 = al_cons(sexp(al_sym("ldr-x"), int64_t{2}, int64_t{31}, int64_t{48}), _x_th_116);
  [[maybe_unused]] const auto _x_th_118 = al_cons(sexp(al_sym("ubfm"), int64_t{2}, int64_t{2}, int64_t{1}, int64_t{63}), _x_th_117);
  [[maybe_unused]] const auto _x_th_119 = al_cons(sexp(al_sym("movz"), int64_t{3}, int64_t{8}, int64_t{0}), _x_th_118);
  [[maybe_unused]] const auto _x_th_120 = al_cons(sexp(al_sym("ldr-x"), int64_t{4}, int64_t{31}, int64_t{32}), _x_th_119);
  [[maybe_unused]] const auto _x_th_121 = al_cons(sexp(al_sym("ldr-x"), int64_t{5}, int64_t{31}, int64_t{56}), _x_th_120);
  [[maybe_unused]] const auto _x_th_122 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{0}), _x_th_121);
  [[maybe_unused]] const auto _x_th_123 = al_cons(sexp(al_sym("cset"), int64_t{5}, "ne"), _x_th_122);
  [[maybe_unused]] const auto _x_th_124 = al_cons(sexp(al_sym("bl"), ".Lr5a_psq"), _x_th_123);
  [[maybe_unused]] const auto _x_th_125 = al_cons(sexp(al_sym("ldr-b"), int64_t{0}, int64_t{21}, int64_t{3}), _x_th_124);
  [[maybe_unused]] const auto _x_th_126 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{80}), _x_th_125);
  [[maybe_unused]] const auto _x_th_127 = al_cons(sexp(al_sym("ldr-x"), int64_t{2}, int64_t{31}, int64_t{48}), _x_th_126);
  [[maybe_unused]] const auto _x_th_128 = al_cons(sexp(al_sym("ubfm"), int64_t{2}, int64_t{2}, int64_t{1}, int64_t{63}), _x_th_127);
  [[maybe_unused]] const auto _x_th_129 = al_cons(sexp(al_sym("movz"), int64_t{3}, int64_t{8}, int64_t{0}), _x_th_128);
  [[maybe_unused]] const auto _x_th_130 = al_cons(sexp(al_sym("ldr-x"), int64_t{4}, int64_t{31}, int64_t{32}), _x_th_129);
  [[maybe_unused]] const auto _x_th_131 = al_cons(sexp(al_sym("ldr-x"), int64_t{5}, int64_t{31}, int64_t{56}), _x_th_130);
  [[maybe_unused]] const auto _x_th_132 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{0}), _x_th_131);
  [[maybe_unused]] const auto _x_th_133 = al_cons(sexp(al_sym("cset"), int64_t{5}, "ne"), _x_th_132);
  [[maybe_unused]] const auto _x_th_134 = al_cons(sexp(al_sym("bl"), ".Lr5a_psq"), _x_th_133);
  [[maybe_unused]] const auto _x_th_135 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{104}), _x_th_134);
  [[maybe_unused]] const auto _x_th_136 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{1}, int64_t{1}), _x_th_135);
  [[maybe_unused]] const auto _x_th_137 = al_cons(sexp(al_sym("cbz"), int64_t{0}, ".Lr5a_vf_mbdn"), _x_th_136);
  [[maybe_unused]] const auto _x_th_138 = al_cons(sexp(al_sym("movz"), int64_t{27}, int64_t{16}, int64_t{0}), _x_th_137);
  [[maybe_unused]] const auto _x_th_139 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_ruvl"), _x_th_138);
  [[maybe_unused]] const auto _x_th_140 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{31}, int64_t{192}), _x_th_139);
  [[maybe_unused]] const auto _x_th_141 = al_cons(sexp(al_sym("ldr-rb"), int64_t{3}, int64_t{6}, int64_t{27}, int64_t{0}), _x_th_140);
  [[maybe_unused]] const auto _x_th_142 = al_cons(sexp(al_sym("cbz"), int64_t{3}, ".Lr5a_vf_ruvn"), _x_th_141);
  [[maybe_unused]] const auto _x_th_143 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{31}, int64_t{256}), _x_th_142);
  [[maybe_unused]] const auto _x_th_144 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{0}, int64_t{0}, int64_t{27}, int64_t{5}), _x_th_143);
  [[maybe_unused]] const auto _x_th_145 = al_cons(sexp(al_sym("ldr-x"), int64_t{2}, int64_t{31}, int64_t{48}), _x_th_144);
  [[maybe_unused]] const auto _x_th_146 = al_cons(sexp(al_sym("ubfm"), int64_t{2}, int64_t{2}, int64_t{1}, int64_t{63}), _x_th_145);
  [[maybe_unused]] const auto _x_th_147 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{72}), _x_th_146);
  [[maybe_unused]] const auto _x_th_148 = al_cons(sexp(al_sym("cmp-i"), int64_t{27}, int64_t{20}), _x_th_147);
  [[maybe_unused]] const auto _x_th_149 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_vf_ruvp"), _x_th_148);
  [[maybe_unused]] const auto _x_th_150 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{80}), _x_th_149);
  [[maybe_unused]] const auto _x_th_151 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_ruvp"), _x_th_150);
  [[maybe_unused]] const auto _x_th_152 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{27}, int64_t{1}, int64_t{1}), _x_th_151);
  [[maybe_unused]] const auto _x_th_153 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{27}, int64_t{0}, int64_t{0}), _x_th_152);
  [[maybe_unused]] const auto _x_th_154 = al_cons(sexp(al_sym("mul"), int64_t{6}, int64_t{6}, int64_t{2}), _x_th_153);
  [[maybe_unused]] const auto _x_th_155 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{1}, int64_t{1}, int64_t{6}, int64_t{2}), _x_th_154);
  [[maybe_unused]] const auto _x_th_156 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{1}, int64_t{1}, int64_t{7}, int64_t{2}), _x_th_155);
  [[maybe_unused]] const auto _x_th_157 = al_cons(sexp(al_sym("bl"), ".Lr5a_vi_sub"), _x_th_156);
  [[maybe_unused]] const auto _x_th_158 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_ruvn"), _x_th_157);
  [[maybe_unused]] const auto _x_th_159 = al_cons(sexp(al_sym("add-i"), int64_t{27}, int64_t{27}, int64_t{1}), _x_th_158);
  [[maybe_unused]] const auto _x_th_160 = al_cons(sexp(al_sym("cmp-i"), int64_t{27}, int64_t{24}), _x_th_159);
  [[maybe_unused]] const auto _x_th_161 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_vf_ruvl"), _x_th_160);
  return al_cons(sexp(al_sym("b"), ".Lr5a_vf_mbdn"), _x_th_161);
}

/// Emit AArch64 fused whole-row VP8 decoder `.Lr5a_vp8_res` (`rt_r5_vp8_lpf_hw` bits16..19 == 1, flt=20 mode=0).
/// Enables Alien's 3-slot L1/L2-hot streaming VP8 pipeline natively on Android ARM64 & Apple Silicon!
[[nodiscard]] AlVal xa_r5a_vp8_res_onto(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vp8_res"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{1216}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("str-x"), int64_t{19}, int64_t{31}, int64_t{1136}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("str-x"), int64_t{20}, int64_t{31}, int64_t{1144}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("str-x"), int64_t{21}, int64_t{31}, int64_t{1152}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("str-x"), int64_t{22}, int64_t{31}, int64_t{1160}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("str-x"), int64_t{23}, int64_t{31}, int64_t{1168}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("str-x"), int64_t{24}, int64_t{31}, int64_t{1176}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("str-x"), int64_t{25}, int64_t{31}, int64_t{1184}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("str-x"), int64_t{26}, int64_t{31}, int64_t{1192}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("str-x"), int64_t{27}, int64_t{31}, int64_t{1200}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("str-x"), int64_t{30}, int64_t{31}, int64_t{1208}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("mov-rr"), int64_t{19}, int64_t{1}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("mov-rr"), int64_t{20}, int64_t{3}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("str-x"), int64_t{2}, int64_t{31}, int64_t{0}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("str-x"), int64_t{1}, int64_t{31}, int64_t{8}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{0}, int64_t{20}, int64_t{20}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("str-x"), int64_t{6}, int64_t{31}, int64_t{32}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{0}, int64_t{21}, int64_t{31}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("str-x"), int64_t{7}, int64_t{31}, int64_t{40}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{32}, int64_t{63}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("add-r"), int64_t{22}, int64_t{2}, int64_t{0}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("sub-i"), int64_t{22}, int64_t{22}, int64_t{4}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("ubfm"), int64_t{8}, int64_t{7}, int64_t{60}, int64_t{59}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("str-x"), int64_t{8}, int64_t{31}, int64_t{48}), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{9}, int64_t{8}, int64_t{8}, int64_t{3}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("ubfm"), int64_t{9}, int64_t{9}, int64_t{61}, int64_t{60}), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("add-r"), int64_t{9}, int64_t{19}, int64_t{9}), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("str-x"), int64_t{9}, int64_t{31}, int64_t{16}), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("ubfm"), int64_t{10}, int64_t{7}, int64_t{63}, int64_t{62}), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{103}), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("ubfm"), int64_t{10}, int64_t{10}, int64_t{3}, int64_t{63}), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("ubfm"), int64_t{10}, int64_t{10}, int64_t{61}, int64_t{60}), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("add-r"), int64_t{10}, int64_t{9}, int64_t{10}), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("str-x"), int64_t{10}, int64_t{31}, int64_t{24}), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("ldr-x"), int64_t{23}, int64_t{9}, int64_t{0}), _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("add-r"), int64_t{23}, int64_t{23}, int64_t{2}), _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("ldr-x"), int64_t{24}, int64_t{9}, int64_t{8}), _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("ldr-x"), int64_t{25}, int64_t{9}, int64_t{16}), _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("sub-i"), int64_t{25}, int64_t{25}, int64_t{1}), _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("ldr-x"), int64_t{26}, int64_t{9}, int64_t{24}), _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("movn"), int64_t{1}, int64_t{6}, int64_t{0}), _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("cmp-r"), int64_t{26}, int64_t{1}), _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr5a_vf_shi"), _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = al_cons(sexp(al_sym("movz"), int64_t{24}, int64_t{0}, int64_t{0}), _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = al_cons(sexp(al_sym("b"), ".Lr5a_vf_shd"), _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_shi"), _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = al_cons(sexp(al_sym("movz"), int64_t{1}, int64_t{56}, int64_t{0}), _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = al_cons(sexp(al_sym("sub-r"), int64_t{1}, int64_t{1}, int64_t{26}), _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = al_cons(sexp(al_sym("lslv"), int64_t{24}, int64_t{24}, int64_t{1}), _x_th_50);
  [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_shd"), _x_th_51);
  [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{31}, int64_t{56}), _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{31}, int64_t{232}), _x_th_53);
  [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{31}, int64_t{240}), _x_th_54);
  [[maybe_unused]] const auto _x_th_56 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_mlp"), _x_th_55);
  [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{56}), _x_th_56);
  [[maybe_unused]] const auto _x_th_58 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{40}), _x_th_57);
  [[maybe_unused]] const auto _x_th_59 = al_cons(sexp(al_sym("cmp-r"), int64_t{0}, int64_t{1}), _x_th_58);
  [[maybe_unused]] const auto _x_th_60 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5a_vf_ok"), _x_th_59);
  [[maybe_unused]] const auto _x_th_61 = al_cons(sexp(al_sym("str-x"), int64_t{23}, int64_t{31}, int64_t{1088}), _x_th_60);
  [[maybe_unused]] const auto _x_th_62 = al_cons(sexp(al_sym("str-x"), int64_t{24}, int64_t{31}, int64_t{1096}), _x_th_61);
  [[maybe_unused]] const auto _x_th_63 = al_cons(sexp(al_sym("str-x"), int64_t{25}, int64_t{31}, int64_t{1104}), _x_th_62);
  [[maybe_unused]] const auto _x_th_64 = al_cons(sexp(al_sym("str-x"), int64_t{26}, int64_t{31}, int64_t{1112}), _x_th_63);
  [[maybe_unused]] const auto _x_th_65 = al_cons(sexp(al_sym("ldr-x"), int64_t{6}, int64_t{31}, int64_t{232}), _x_th_64);
  [[maybe_unused]] const auto _x_th_66 = al_cons(sexp(al_sym("str-x"), int64_t{6}, int64_t{31}, int64_t{1120}), _x_th_65);
  [[maybe_unused]] const auto _x_th_67 = al_cons(sexp(al_sym("ldr-b"), int64_t{6}, int64_t{31}, int64_t{240}), _x_th_66);
  [[maybe_unused]] const auto _x_th_68 = al_cons(sexp(al_sym("str-x"), int64_t{6}, int64_t{31}, int64_t{1128}), _x_th_67);
  [[maybe_unused]] const auto _x_th_69 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{21}, int64_t{0}, int64_t{0}, int64_t{2}), _x_th_68);
  [[maybe_unused]] const auto _x_th_70 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{21}, int64_t{20}, int64_t{21}, int64_t{2}), _x_th_69);
  [[maybe_unused]] const auto _x_th_71 = al_cons(sexp(al_sym("add-i"), int64_t{21}, int64_t{21}, int64_t{1456}), _x_th_70);
  [[maybe_unused]] const auto _x_th_72 = al_cons(sexp(al_sym("ldr-x"), int64_t{7}, int64_t{31}, int64_t{48}), _x_th_71);
  [[maybe_unused]] const auto _x_th_73 = al_cons(sexp(al_sym("ubfm"), int64_t{8}, int64_t{7}, int64_t{59}, int64_t{58}), _x_th_72);
  [[maybe_unused]] const auto _x_th_74 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{8}, int64_t{8}, int64_t{0}, int64_t{4}), _x_th_73);
  [[maybe_unused]] const auto _x_th_75 = al_cons(sexp(al_sym("add-r"), int64_t{8}, int64_t{8}, int64_t{19}), _x_th_74);
  [[maybe_unused]] const auto _x_th_76 = al_cons(sexp(al_sym("str-x"), int64_t{8}, int64_t{31}, int64_t{64}), _x_th_75);
  [[maybe_unused]] const auto _x_th_77 = al_cons(sexp(al_sym("ubfm"), int64_t{8}, int64_t{7}, int64_t{58}, int64_t{57}), _x_th_76);
  [[maybe_unused]] const auto _x_th_78 = al_cons(sexp(al_sym("ubfm"), int64_t{9}, int64_t{7}, int64_t{61}, int64_t{60}), _x_th_77);
  [[maybe_unused]] const auto _x_th_79 = al_cons(sexp(al_sym("sub-r"), int64_t{8}, int64_t{8}, int64_t{9}), _x_th_78);
  [[maybe_unused]] const auto _x_th_80 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{8}, int64_t{8}, int64_t{0}, int64_t{3}), _x_th_79);
  [[maybe_unused]] const auto _x_th_81 = al_cons(sexp(al_sym("add-r"), int64_t{8}, int64_t{8}, int64_t{19}), _x_th_80);
  [[maybe_unused]] const auto _x_th_82 = al_cons(sexp(al_sym("str-x"), int64_t{8}, int64_t{31}, int64_t{72}), _x_th_81);
  [[maybe_unused]] const auto _x_th_83 = al_cons(sexp(al_sym("ubfm"), int64_t{8}, int64_t{7}, int64_t{58}, int64_t{57}), _x_th_82);
  [[maybe_unused]] const auto _x_th_84 = al_cons(sexp(al_sym("ubfm"), int64_t{9}, int64_t{7}, int64_t{62}, int64_t{61}), _x_th_83);
  [[maybe_unused]] const auto _x_th_85 = al_cons(sexp(al_sym("add-r"), int64_t{8}, int64_t{8}, int64_t{9}), _x_th_84);
  [[maybe_unused]] const auto _x_th_86 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{8}, int64_t{8}, int64_t{0}, int64_t{3}), _x_th_85);
  [[maybe_unused]] const auto _x_th_87 = al_cons(sexp(al_sym("add-r"), int64_t{8}, int64_t{8}, int64_t{19}), _x_th_86);
  [[maybe_unused]] const auto _x_th_88 = al_cons(sexp(al_sym("str-x"), int64_t{8}, int64_t{31}, int64_t{80}), _x_th_87);
  [[maybe_unused]] const auto _x_th_89 = al_cons(sexp(al_sym("ldr-x"), int64_t{11}, int64_t{31}, int64_t{16}), _x_th_88);
  [[maybe_unused]] const auto _x_th_90 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{11}, int64_t{96}), _x_th_89);
  [[maybe_unused]] const auto _x_th_91 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{11}, int64_t{11}, int64_t{0}, int64_t{1}), _x_th_90);
  [[maybe_unused]] const auto _x_th_92 = al_cons(sexp(al_sym("ldr-h"), int64_t{7}, int64_t{11}, int64_t{0}), _x_th_91);
  [[maybe_unused]] const auto _x_th_93 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{31}, int64_t{216}), _x_th_92);
  [[maybe_unused]] const auto _x_th_94 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{31}, int64_t{224}), _x_th_93);
  [[maybe_unused]] const auto _x_th_95 = al_cons(sexp(al_sym("cbz"), int64_t{7}, ".Lr5a_vf_ntdn"), _x_th_94);
  [[maybe_unused]] const auto _x_th_96 = al_cons(sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}), _x_th_95);
  [[maybe_unused]] const auto _x_th_97 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{11}, int64_t{0}), _x_th_96);
  [[maybe_unused]] const auto _x_th_98 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_ntu"), _x_th_97);
  [[maybe_unused]] const auto _x_th_99 = al_cons(sexp(al_sym("ubfm"), int64_t{8}, int64_t{7}, int64_t{0}, int64_t{0}), _x_th_98);
  [[maybe_unused]] const auto _x_th_100 = al_cons(sexp(al_sym("cbz"), int64_t{8}, ".Lr5a_vf_nt0"), _x_th_99);
  [[maybe_unused]] const auto _x_th_101 = al_cons(sexp(al_sym("add-i"), int64_t{9}, int64_t{31}, int64_t{216}), _x_th_100);
  [[maybe_unused]] const auto _x_th_102 = al_cons(sexp(al_sym("str-rb"), int64_t{6}, int64_t{9}, int64_t{1}, int64_t{0}), _x_th_101);
  [[maybe_unused]] const auto _x_th_103 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_nt0"), _x_th_102);
  [[maybe_unused]] const auto _x_th_104 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{7}, int64_t{1}, int64_t{63}), _x_th_103);
  [[maybe_unused]] const auto _x_th_105 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{1}), _x_th_104);
  [[maybe_unused]] const auto _x_th_106 = al_cons(sexp(al_sym("cbnz"), int64_t{7}, ".Lr5a_vf_ntu"), _x_th_105);
  [[maybe_unused]] const auto _x_th_107 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_ntdn"), _x_th_106);
  [[maybe_unused]] const auto _x_th_108 = al_cons(sexp(al_sym("ldr-b"), int64_t{0}, int64_t{21}, int64_t{2}), _x_th_107);
  [[maybe_unused]] const auto _x_th_109 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{96}), _x_th_108);
  [[maybe_unused]] const auto _x_th_110 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{31}, int64_t{104}), _x_th_109);
  [[maybe_unused]] const auto _x_th_111 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{31}, int64_t{192}), _x_th_110);
  [[maybe_unused]] const auto _x_th_112 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{31}, int64_t{200}), _x_th_111);
  [[maybe_unused]] const auto _x_th_113 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{31}, int64_t{208}), _x_th_112);
  [[maybe_unused]] const auto _x_th_114 = al_cons(sexp(al_sym("ldr-b"), int64_t{1}, int64_t{21}, int64_t{1}), _x_th_113);
  [[maybe_unused]] const auto _x_th_115 = al_cons(sexp(al_sym("cbz"), int64_t{1}, ".Lr5a_vf_nosk"), _x_th_114);
  [[maybe_unused]] const auto _x_th_116 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{31}, int64_t{216}), _x_th_115);
  [[maybe_unused]] const auto _x_th_117 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{31}, int64_t{232}), _x_th_116);
  [[maybe_unused]] const auto _x_th_118 = al_cons(sexp(al_sym("cbnz"), int64_t{0}, ".Lr5a_vf_recon"), _x_th_117);
  [[maybe_unused]] const auto _x_th_119 = al_cons(sexp(al_sym("str-b"), int64_t{31}, int64_t{31}, int64_t{224}), _x_th_118);
  [[maybe_unused]] const auto _x_th_120 = al_cons(sexp(al_sym("str-b"), int64_t{31}, int64_t{31}, int64_t{240}), _x_th_119);
  [[maybe_unused]] const auto _x_th_121 = al_cons(sexp(al_sym("b"), ".Lr5a_vf_recon"), _x_th_120);
  [[maybe_unused]] const auto _x_th_122 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_nosk"), _x_th_121);
  [[maybe_unused]] const auto _x_th_123 = al_cons(sexp(al_sym("ldr-b"), int64_t{0}, int64_t{21}, int64_t{0}), _x_th_122);
  [[maybe_unused]] const auto _x_th_124 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{1}), _x_th_123);
  [[maybe_unused]] const auto _x_th_125 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{1}, int64_t{0}, int64_t{0}, int64_t{1}), _x_th_124);
  [[maybe_unused]] const auto _x_th_126 = al_cons(sexp(al_sym("ubfm"), int64_t{1}, int64_t{1}, int64_t{62}, int64_t{61}), _x_th_125);
  [[maybe_unused]] const auto _x_th_127 = al_cons(sexp(al_sym("add-r"), int64_t{1}, int64_t{20}, int64_t{1}), _x_th_126);
  [[maybe_unused]] const auto _x_th_128 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{1408}), _x_th_127);
  [[maybe_unused]] const auto _x_th_129 = al_cons(sexp(al_sym("str-x"), int64_t{1}, int64_t{31}, int64_t{88}), _x_th_128);
  [[maybe_unused]] const auto _x_th_130 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{96}), _x_th_129);
  [[maybe_unused]] const auto _x_th_131 = al_cons(sexp(al_sym("cbnz"), int64_t{0}, ".Lr5a_vf_ystart"), _x_th_130);
  [[maybe_unused]] const auto _x_th_132 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{24}, int64_t{0}), _x_th_131);
  [[maybe_unused]] const auto _x_th_133 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{144}), _x_th_132);
  [[maybe_unused]] const auto _x_th_134 = al_cons(sexp(al_sym("movz"), int64_t{8}, int64_t{0}, int64_t{0}), _x_th_133);
  [[maybe_unused]] const auto _x_th_135 = al_cons(sexp(al_sym("str-x"), int64_t{8}, int64_t{31}, int64_t{112}), _x_th_134);
  [[maybe_unused]] const auto _x_th_136 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{20}, int64_t{264}), _x_th_135);
  [[maybe_unused]] const auto _x_th_137 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{31}, int64_t{160}), _x_th_136);
  [[maybe_unused]] const auto _x_th_138 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{120}), _x_th_137);
  [[maybe_unused]] const auto _x_th_139 = al_cons(sexp(al_sym("ldr-h"), int64_t{0}, int64_t{1}, int64_t{4}), _x_th_138);
  [[maybe_unused]] const auto _x_th_140 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{128}), _x_th_139);
  [[maybe_unused]] const auto _x_th_141 = al_cons(sexp(al_sym("ldr-h"), int64_t{0}, int64_t{1}, int64_t{6}), _x_th_140);
  [[maybe_unused]] const auto _x_th_142 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{136}), _x_th_141);
  [[maybe_unused]] const auto _x_th_143 = al_cons(sexp(al_sym("ldr-b"), int64_t{9}, int64_t{31}, int64_t{224}), _x_th_142);
  [[maybe_unused]] const auto _x_th_144 = al_cons(sexp(al_sym("ldr-b"), int64_t{2}, int64_t{31}, int64_t{240}), _x_th_143);
  [[maybe_unused]] const auto _x_th_145 = al_cons(sexp(al_sym("add-r"), int64_t{9}, int64_t{9}, int64_t{2}), _x_th_144);
  [[maybe_unused]] const auto _x_th_146 = al_cons(sexp(al_sym("b"), ".Lr5a_vf_dec"), _x_th_145);
  [[maybe_unused]] const auto _x_th_147 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_bret"), _x_th_146);
  [[maybe_unused]] const auto _x_th_148 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{144}), _x_th_147);
  [[maybe_unused]] const auto _x_th_149 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{24}), _x_th_148);
  [[maybe_unused]] const auto _x_th_150 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_vf_fyuv"), _x_th_149);
  [[maybe_unused]] const auto _x_th_151 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{0}, int64_t{0}), _x_th_150);
  [[maybe_unused]] const auto _x_th_152 = al_cons(sexp(al_sym("cbz"), int64_t{8}, ".Lr5a_vf_y20"), _x_th_151);
  [[maybe_unused]] const auto _x_th_153 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{11}, int64_t{0}), _x_th_152);
  [[maybe_unused]] const auto _x_th_154 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_y20"), _x_th_153);
  [[maybe_unused]] const auto _x_th_155 = al_cons(sexp(al_sym("str-b"), int64_t{6}, int64_t{31}, int64_t{224}), _x_th_154);
  [[maybe_unused]] const auto _x_th_156 = al_cons(sexp(al_sym("str-b"), int64_t{6}, int64_t{31}, int64_t{240}), _x_th_155);
  [[maybe_unused]] const auto _x_th_157 = al_cons(sexp(al_sym("cbz"), int64_t{8}, ".Lr5a_vf_ystart"), _x_th_156);
  [[maybe_unused]] const auto _x_th_158 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_157);
  [[maybe_unused]] const auto _x_th_159 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{104}), _x_th_158);
  [[maybe_unused]] const auto _x_th_160 = xa_r5a_vp8_wht(_x_th_159);
  [[maybe_unused]] const auto _x_th_161 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_ystart"), _x_th_160);
  [[maybe_unused]] const auto _x_th_162 = al_cons(sexp(al_sym("ldr-x"), int64_t{6}, int64_t{31}, int64_t{88}), _x_th_161);
  [[maybe_unused]] const auto _x_th_163 = al_cons(sexp(al_sym("ldr-x"), int64_t{7}, int64_t{31}, int64_t{96}), _x_th_162);
  [[maybe_unused]] const auto _x_th_164 = al_cons(sexp(al_sym("movz"), int64_t{1}, int64_t{1}, int64_t{0}), _x_th_163);
  [[maybe_unused]] const auto _x_th_165 = al_cons(sexp(al_sym("mov-rr"), int64_t{10}, int64_t{20}), _x_th_164);
  [[maybe_unused]] const auto _x_th_166 = al_cons(sexp(al_sym("cbz"), int64_t{7}, ".Lr5a_vf_ysa"), _x_th_165);
  [[maybe_unused]] const auto _x_th_167 = al_cons(sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}), _x_th_166);
  [[maybe_unused]] const auto _x_th_168 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{20}, int64_t{792}), _x_th_167);
  [[maybe_unused]] const auto _x_th_169 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_ysa"), _x_th_168);
  [[maybe_unused]] const auto _x_th_170 = al_cons(sexp(al_sym("str-x"), int64_t{1}, int64_t{31}, int64_t{112}), _x_th_169);
  [[maybe_unused]] const auto _x_th_171 = al_cons(sexp(al_sym("ldr-h"), int64_t{1}, int64_t{6}, int64_t{0}), _x_th_170);
  [[maybe_unused]] const auto _x_th_172 = al_cons(sexp(al_sym("str-x"), int64_t{1}, int64_t{31}, int64_t{128}), _x_th_171);
  [[maybe_unused]] const auto _x_th_173 = al_cons(sexp(al_sym("ldr-h"), int64_t{1}, int64_t{6}, int64_t{2}), _x_th_172);
  [[maybe_unused]] const auto _x_th_174 = al_cons(sexp(al_sym("str-x"), int64_t{1}, int64_t{31}, int64_t{136}), _x_th_173);
  [[maybe_unused]] const auto _x_th_175 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{31}, int64_t{144}), _x_th_174);
  [[maybe_unused]] const auto _x_th_176 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_blp"), _x_th_175);
  [[maybe_unused]] const auto _x_th_177 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{144}), _x_th_176);
  [[maybe_unused]] const auto _x_th_178 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{24}), _x_th_177);
  [[maybe_unused]] const auto _x_th_179 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5a_vf_recon"), _x_th_178);
  [[maybe_unused]] const auto _x_th_180 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{16}), _x_th_179);
  [[maybe_unused]] const auto _x_th_181 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_vf_bctx"), _x_th_180);
  [[maybe_unused]] const auto _x_th_182 = al_cons(sexp(al_sym("ldr-x"), int64_t{6}, int64_t{31}, int64_t{88}), _x_th_181);
  [[maybe_unused]] const auto _x_th_183 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{31}, int64_t{112}), _x_th_182);
  [[maybe_unused]] const auto _x_th_184 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{20}, int64_t{528}), _x_th_183);
  [[maybe_unused]] const auto _x_th_185 = al_cons(sexp(al_sym("ldr-h"), int64_t{1}, int64_t{6}, int64_t{8}), _x_th_184);
  [[maybe_unused]] const auto _x_th_186 = al_cons(sexp(al_sym("str-x"), int64_t{1}, int64_t{31}, int64_t{128}), _x_th_185);
  [[maybe_unused]] const auto _x_th_187 = al_cons(sexp(al_sym("ldr-h"), int64_t{1}, int64_t{6}, int64_t{10}), _x_th_186);
  [[maybe_unused]] const auto _x_th_188 = al_cons(sexp(al_sym("str-x"), int64_t{1}, int64_t{31}, int64_t{136}), _x_th_187);
  [[maybe_unused]] const auto _x_th_189 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_bctx"), _x_th_188);
  [[maybe_unused]] const auto _x_th_190 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{31}, int64_t{256}), _x_th_189);
  [[maybe_unused]] const auto _x_th_191 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{6}, int64_t{6}, int64_t{0}, int64_t{5}), _x_th_190);
  [[maybe_unused]] const auto _x_th_192 = al_cons(sexp(al_sym("str-x"), int64_t{6}, int64_t{31}, int64_t{120}), _x_th_191);
  [[maybe_unused]] const auto _x_th_193 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{20}, int64_t{1344}), _x_th_192);
  [[maybe_unused]] const auto _x_th_194 = al_cons(sexp(al_sym("ldr-rb"), int64_t{6}, int64_t{6}, int64_t{0}, int64_t{0}), _x_th_193);
  [[maybe_unused]] const auto _x_th_195 = al_cons(sexp(al_sym("str-x"), int64_t{6}, int64_t{31}, int64_t{152}), _x_th_194);
  [[maybe_unused]] const auto _x_th_196 = al_cons(sexp(al_sym("ubfm"), int64_t{1}, int64_t{6}, int64_t{0}, int64_t{3}), _x_th_195);
  [[maybe_unused]] const auto _x_th_197 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{31}, int64_t{216}), _x_th_196);
  [[maybe_unused]] const auto _x_th_198 = al_cons(sexp(al_sym("ldr-rb"), int64_t{9}, int64_t{7}, int64_t{1}, int64_t{0}), _x_th_197);
  [[maybe_unused]] const auto _x_th_199 = al_cons(sexp(al_sym("ubfm"), int64_t{1}, int64_t{6}, int64_t{4}, int64_t{7}), _x_th_198);
  [[maybe_unused]] const auto _x_th_200 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{31}, int64_t{232}), _x_th_199);
  [[maybe_unused]] const auto _x_th_201 = al_cons(sexp(al_sym("ldr-rb"), int64_t{7}, int64_t{7}, int64_t{1}, int64_t{0}), _x_th_200);
  [[maybe_unused]] const auto _x_th_202 = al_cons(sexp(al_sym("add-r"), int64_t{9}, int64_t{9}, int64_t{7}), _x_th_201);
  [[maybe_unused]] const auto _x_th_203 = al_cons(sexp(al_sym("ldr-x"), int64_t{8}, int64_t{31}, int64_t{112}), _x_th_202);
  [[maybe_unused]] const auto _x_th_204 = al_cons(sexp(al_sym("b"), ".Lr5a_vf_dec"), _x_th_203);
  [[maybe_unused]] const auto _x_th_205 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_fyuv"), _x_th_204);
  [[maybe_unused]] const auto _x_th_206 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{31}, int64_t{192}), _x_th_205);
  [[maybe_unused]] const auto _x_th_207 = al_cons(sexp(al_sym("str-rb"), int64_t{8}, int64_t{6}, int64_t{0}, int64_t{0}), _x_th_206);
  [[maybe_unused]] const auto _x_th_208 = al_cons(sexp(al_sym("ldr-x"), int64_t{7}, int64_t{31}, int64_t{112}), _x_th_207);
  [[maybe_unused]] const auto _x_th_209 = al_cons(sexp(al_sym("movz"), int64_t{11}, int64_t{0}, int64_t{0}), _x_th_208);
  [[maybe_unused]] const auto _x_th_210 = al_cons(sexp(al_sym("cmp-r"), int64_t{8}, int64_t{7}), _x_th_209);
  [[maybe_unused]] const auto _x_th_211 = al_cons(sexp(al_sym("bcond"), "le", ".Lr5a_vf_fn0"), _x_th_210);
  [[maybe_unused]] const auto _x_th_212 = al_cons(sexp(al_sym("movz"), int64_t{11}, int64_t{11}, int64_t{0}), _x_th_211);
  [[maybe_unused]] const auto _x_th_213 = al_cons(sexp(al_sym("cmp-i"), int64_t{8}, int64_t{1}), _x_th_212);
  [[maybe_unused]] const auto _x_th_214 = al_cons(sexp(al_sym("bcond"), "gt", ".Lr5a_vf_fshz"), _x_th_213);
  [[maybe_unused]] const auto _x_th_215 = al_cons(sexp(al_sym("ldr-x"), int64_t{6}, int64_t{31}, int64_t{120}), _x_th_214);
  [[maybe_unused]] const auto _x_th_216 = al_cons(sexp(al_sym("ldr-h"), int64_t{6}, int64_t{6}, int64_t{0}), _x_th_215);
  [[maybe_unused]] const auto _x_th_217 = al_cons(sexp(al_sym("cbz"), int64_t{6}, ".Lr5a_vf_fn0"), _x_th_216);
  [[maybe_unused]] const auto _x_th_218 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_fshz"), _x_th_217);
  [[maybe_unused]] const auto _x_th_219 = al_cons(sexp(al_sym("ldr-x"), int64_t{2}, int64_t{31}, int64_t{104}), _x_th_218);
  [[maybe_unused]] const auto _x_th_220 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{2}, int64_t{0}), _x_th_219);
  [[maybe_unused]] const auto _x_th_221 = al_cons(sexp(al_sym("orr-r"), int64_t{2}, int64_t{2}, int64_t{6}), _x_th_220);
  [[maybe_unused]] const auto _x_th_222 = al_cons(sexp(al_sym("str-x"), int64_t{2}, int64_t{31}, int64_t{104}), _x_th_221);
  [[maybe_unused]] const auto _x_th_223 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_fn0"), _x_th_222);
  [[maybe_unused]] const auto _x_th_224 = al_cons(sexp(al_sym("ldr-x"), int64_t{6}, int64_t{31}, int64_t{152}), _x_th_223);
  [[maybe_unused]] const auto _x_th_225 = al_cons(sexp(al_sym("ubfm"), int64_t{1}, int64_t{6}, int64_t{0}, int64_t{3}), _x_th_224);
  [[maybe_unused]] const auto _x_th_226 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{31}, int64_t{216}), _x_th_225);
  [[maybe_unused]] const auto _x_th_227 = al_cons(sexp(al_sym("str-rb"), int64_t{11}, int64_t{7}, int64_t{1}, int64_t{0}), _x_th_226);
  [[maybe_unused]] const auto _x_th_228 = al_cons(sexp(al_sym("ubfm"), int64_t{1}, int64_t{6}, int64_t{4}, int64_t{7}), _x_th_227);
  [[maybe_unused]] const auto _x_th_229 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{31}, int64_t{232}), _x_th_228);
  [[maybe_unused]] const auto _x_th_230 = al_cons(sexp(al_sym("str-rb"), int64_t{11}, int64_t{7}, int64_t{1}, int64_t{0}), _x_th_229);
  [[maybe_unused]] const auto _x_th_231 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_230);
  [[maybe_unused]] const auto _x_th_232 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{144}), _x_th_231);
  [[maybe_unused]] const auto _x_th_233 = al_cons(sexp(al_sym("b"), ".Lr5a_vf_blp"), _x_th_232);
  [[maybe_unused]] const auto _x_th_234 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_mbdn"), _x_th_233);
  [[maybe_unused]] const auto _x_th_235 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{0}, int64_t{0}), _x_th_234);
  [[maybe_unused]] const auto _x_th_236 = al_cons(sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}), _x_th_235);
  [[maybe_unused]] const auto _x_th_237 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{31}, int64_t{216}), _x_th_236);
  [[maybe_unused]] const auto _x_th_238 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_pkt"), _x_th_237);
  [[maybe_unused]] const auto _x_th_239 = al_cons(sexp(al_sym("ldr-rb"), int64_t{8}, int64_t{6}, int64_t{1}, int64_t{0}), _x_th_238);
  [[maybe_unused]] const auto _x_th_240 = al_cons(sexp(al_sym("cbz"), int64_t{8}, ".Lr5a_vf_pkt0"), _x_th_239);
  [[maybe_unused]] const auto _x_th_241 = al_cons(sexp(al_sym("movz"), int64_t{9}, int64_t{1}, int64_t{0}), _x_th_240);
  [[maybe_unused]] const auto _x_th_242 = al_cons(sexp(al_sym("lslv"), int64_t{9}, int64_t{9}, int64_t{1}), _x_th_241);
  [[maybe_unused]] const auto _x_th_243 = al_cons(sexp(al_sym("orr-r"), int64_t{7}, int64_t{7}, int64_t{9}), _x_th_242);
  [[maybe_unused]] const auto _x_th_244 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_pkt0"), _x_th_243);
  [[maybe_unused]] const auto _x_th_245 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{1}), _x_th_244);
  [[maybe_unused]] const auto _x_th_246 = al_cons(sexp(al_sym("cmp-i"), int64_t{1}, int64_t{9}), _x_th_245);
  [[maybe_unused]] const auto _x_th_247 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_vf_pkt"), _x_th_246);
  [[maybe_unused]] const auto _x_th_248 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{56}), _x_th_247);
  [[maybe_unused]] const auto _x_th_249 = al_cons(sexp(al_sym("ldr-x"), int64_t{11}, int64_t{31}, int64_t{16}), _x_th_248);
  [[maybe_unused]] const auto _x_th_250 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{11}, int64_t{96}), _x_th_249);
  [[maybe_unused]] const auto _x_th_251 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{11}, int64_t{11}, int64_t{0}, int64_t{1}), _x_th_250);
  [[maybe_unused]] const auto _x_th_252 = al_cons(sexp(al_sym("str-h"), int64_t{7}, int64_t{11}, int64_t{0}), _x_th_251);
  [[maybe_unused]] const auto _x_th_253 = al_cons(sexp(al_sym("ldr-b"), int64_t{2}, int64_t{21}, int64_t{0}), _x_th_252);
  [[maybe_unused]] const auto _x_th_254 = al_cons(sexp(al_sym("ubfm"), int64_t{2}, int64_t{2}, int64_t{0}, int64_t{1}), _x_th_253);
  [[maybe_unused]] const auto _x_th_255 = al_cons(sexp(al_sym("ldr-x"), int64_t{6}, int64_t{31}, int64_t{96}), _x_th_254);
  [[maybe_unused]] const auto _x_th_256 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{2}, int64_t{6}, int64_t{2}, int64_t{1}), _x_th_255);
  [[maybe_unused]] const auto _x_th_257 = al_cons(sexp(al_sym("ldr-x"), int64_t{11}, int64_t{31}, int64_t{16}), _x_th_256);
  [[maybe_unused]] const auto _x_th_258 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{11}, int64_t{64}), _x_th_257);
  [[maybe_unused]] const auto _x_th_259 = al_cons(sexp(al_sym("ldr-rw"), int64_t{2}, int64_t{11}, int64_t{2}, int64_t{1}), _x_th_258);
  [[maybe_unused]] const auto _x_th_260 = al_cons(sexp(al_sym("cbnz"), int64_t{6}, ".Lr5a_vf_lfst"), _x_th_259);
  [[maybe_unused]] const auto _x_th_261 = al_cons(sexp(al_sym("ldr-b"), int64_t{7}, int64_t{21}, int64_t{1}), _x_th_260);
  [[maybe_unused]] const auto _x_th_262 = al_cons(sexp(al_sym("cbnz"), int64_t{7}, ".Lr5a_vf_lfsk"), _x_th_261);
  [[maybe_unused]] const auto _x_th_263 = al_cons(sexp(al_sym("ldr-x"), int64_t{7}, int64_t{31}, int64_t{104}), _x_th_262);
  [[maybe_unused]] const auto _x_th_264 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{7}, int64_t{1}, int64_t{1}), _x_th_263);
  [[maybe_unused]] const auto _x_th_265 = al_cons(sexp(al_sym("cbnz"), int64_t{7}, ".Lr5a_vf_lfst"), _x_th_264);
  [[maybe_unused]] const auto _x_th_266 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_lfsk"), _x_th_265);
  [[maybe_unused]] const auto _x_th_267 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{256}, int64_t{1}), _x_th_266);
  [[maybe_unused]] const auto _x_th_268 = al_cons(sexp(al_sym("orr-r"), int64_t{2}, int64_t{2}, int64_t{7}), _x_th_267);
  [[maybe_unused]] const auto _x_th_269 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_lfst"), _x_th_268);
  [[maybe_unused]] const auto _x_th_270 = al_cons(sexp(al_sym("ldr-x"), int64_t{11}, int64_t{31}, int64_t{24}), _x_th_269);
  [[maybe_unused]] const auto _x_th_271 = al_cons(sexp(al_sym("str-rw"), int64_t{2}, int64_t{11}, int64_t{0}, int64_t{1}), _x_th_270);
  [[maybe_unused]] const auto _x_th_272 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_271);
  [[maybe_unused]] const auto _x_th_273 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{56}), _x_th_272);
  [[maybe_unused]] const auto _x_th_274 = al_cons(sexp(al_sym("b"), ".Lr5a_vf_mlp"), _x_th_273);
  [[maybe_unused]] const auto _x_th_275 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_eof"), _x_th_274);
  [[maybe_unused]] const auto _x_th_276 = al_cons(sexp(al_sym("ldr-x"), int64_t{23}, int64_t{31}, int64_t{1088}), _x_th_275);
  [[maybe_unused]] const auto _x_th_277 = al_cons(sexp(al_sym("ldr-x"), int64_t{24}, int64_t{31}, int64_t{1096}), _x_th_276);
  [[maybe_unused]] const auto _x_th_278 = al_cons(sexp(al_sym("ldr-x"), int64_t{25}, int64_t{31}, int64_t{1104}), _x_th_277);
  [[maybe_unused]] const auto _x_th_279 = al_cons(sexp(al_sym("ldr-x"), int64_t{26}, int64_t{31}, int64_t{1112}), _x_th_278);
  [[maybe_unused]] const auto _x_th_280 = al_cons(sexp(al_sym("ldr-x"), int64_t{6}, int64_t{31}, int64_t{1120}), _x_th_279);
  [[maybe_unused]] const auto _x_th_281 = al_cons(sexp(al_sym("str-x"), int64_t{6}, int64_t{31}, int64_t{232}), _x_th_280);
  [[maybe_unused]] const auto _x_th_282 = al_cons(sexp(al_sym("ldr-x"), int64_t{6}, int64_t{31}, int64_t{1128}), _x_th_281);
  [[maybe_unused]] const auto _x_th_283 = al_cons(sexp(al_sym("str-b"), int64_t{6}, int64_t{31}, int64_t{240}), _x_th_282);
  [[maybe_unused]] const auto _x_th_284 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{2}, int64_t{0}), _x_th_283);
  [[maybe_unused]] const auto _x_th_285 = al_cons(sexp(al_sym("b"), ".Lr5a_vf_fin"), _x_th_284);
  [[maybe_unused]] const auto _x_th_286 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_ok"), _x_th_285);
  [[maybe_unused]] const auto _x_th_287 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{1}, int64_t{0}), _x_th_286);
  [[maybe_unused]] const auto _x_th_288 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_fin"), _x_th_287);
  [[maybe_unused]] const auto _x_th_289 = al_cons(sexp(al_sym("movn"), int64_t{1}, int64_t{6}, int64_t{0}), _x_th_288);
  [[maybe_unused]] const auto _x_th_290 = al_cons(sexp(al_sym("cmp-r"), int64_t{26}, int64_t{1}), _x_th_289);
  [[maybe_unused]] const auto _x_th_291 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr5a_vf_sho"), _x_th_290);
  [[maybe_unused]] const auto _x_th_292 = al_cons(sexp(al_sym("movz"), int64_t{24}, int64_t{0}, int64_t{0}), _x_th_291);
  [[maybe_unused]] const auto _x_th_293 = al_cons(sexp(al_sym("b"), ".Lr5a_vf_shod"), _x_th_292);
  [[maybe_unused]] const auto _x_th_294 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_sho"), _x_th_293);
  [[maybe_unused]] const auto _x_th_295 = al_cons(sexp(al_sym("movz"), int64_t{1}, int64_t{56}, int64_t{0}), _x_th_294);
  [[maybe_unused]] const auto _x_th_296 = al_cons(sexp(al_sym("sub-r"), int64_t{1}, int64_t{1}, int64_t{26}), _x_th_295);
  [[maybe_unused]] const auto _x_th_297 = al_cons(sexp(al_sym("lsrv"), int64_t{24}, int64_t{24}, int64_t{1}), _x_th_296);
  [[maybe_unused]] const auto _x_th_298 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_shod"), _x_th_297);
  [[maybe_unused]] const auto _x_th_299 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{0}, int64_t{0}), _x_th_298);
  [[maybe_unused]] const auto _x_th_300 = al_cons(sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}), _x_th_299);
  [[maybe_unused]] const auto _x_th_301 = al_cons(sexp(al_sym("add-i"), int64_t{8}, int64_t{31}, int64_t{232}), _x_th_300);
  [[maybe_unused]] const auto _x_th_302 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_pkl"), _x_th_301);
  [[maybe_unused]] const auto _x_th_303 = al_cons(sexp(al_sym("ldr-rb"), int64_t{9}, int64_t{8}, int64_t{1}, int64_t{0}), _x_th_302);
  [[maybe_unused]] const auto _x_th_304 = al_cons(sexp(al_sym("cbz"), int64_t{9}, ".Lr5a_vf_pkl0"), _x_th_303);
  [[maybe_unused]] const auto _x_th_305 = al_cons(sexp(al_sym("movz"), int64_t{10}, int64_t{1}, int64_t{0}), _x_th_304);
  [[maybe_unused]] const auto _x_th_306 = al_cons(sexp(al_sym("lslv"), int64_t{10}, int64_t{10}, int64_t{1}), _x_th_305);
  [[maybe_unused]] const auto _x_th_307 = al_cons(sexp(al_sym("orr-r"), int64_t{6}, int64_t{6}, int64_t{10}), _x_th_306);
  [[maybe_unused]] const auto _x_th_308 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vf_pkl0"), _x_th_307);
  [[maybe_unused]] const auto _x_th_309 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{1}), _x_th_308);
  [[maybe_unused]] const auto _x_th_310 = al_cons(sexp(al_sym("cmp-i"), int64_t{1}, int64_t{9}), _x_th_309);
  [[maybe_unused]] const auto _x_th_311 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_vf_pkl"), _x_th_310);
  [[maybe_unused]] const auto _x_th_312 = al_cons(sexp(al_sym("ldr-x"), int64_t{11}, int64_t{31}, int64_t{16}), _x_th_311);
  [[maybe_unused]] const auto _x_th_313 = al_cons(sexp(al_sym("ldr-x"), int64_t{2}, int64_t{31}, int64_t{0}), _x_th_312);
  [[maybe_unused]] const auto _x_th_314 = al_cons(sexp(al_sym("sub-r"), int64_t{23}, int64_t{23}, int64_t{2}), _x_th_313);
  [[maybe_unused]] const auto _x_th_315 = al_cons(sexp(al_sym("add-i"), int64_t{25}, int64_t{25}, int64_t{1}), _x_th_314);
  [[maybe_unused]] const auto _x_th_316 = al_cons(sexp(al_sym("str-x"), int64_t{23}, int64_t{11}, int64_t{0}), _x_th_315);
  [[maybe_unused]] const auto _x_th_317 = al_cons(sexp(al_sym("str-x"), int64_t{24}, int64_t{11}, int64_t{8}), _x_th_316);
  [[maybe_unused]] const auto _x_th_318 = al_cons(sexp(al_sym("str-x"), int64_t{25}, int64_t{11}, int64_t{16}), _x_th_317);
  [[maybe_unused]] const auto _x_th_319 = al_cons(sexp(al_sym("str-x"), int64_t{26}, int64_t{11}, int64_t{24}), _x_th_318);
  [[maybe_unused]] const auto _x_th_320 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{56}), _x_th_319);
  [[maybe_unused]] const auto _x_th_321 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{11}, int64_t{40}), _x_th_320);
  [[maybe_unused]] const auto _x_th_322 = al_cons(sexp(al_sym("str-x"), int64_t{6}, int64_t{11}, int64_t{48}), _x_th_321);
  [[maybe_unused]] const auto _x_th_323 = al_cons(sexp(al_sym("str-x"), int64_t{7}, int64_t{11}, int64_t{56}), _x_th_322);
  [[maybe_unused]] const auto _x_th_324 = al_cons(sexp(al_sym("ldr-x"), int64_t{19}, int64_t{31}, int64_t{1136}), _x_th_323);
  [[maybe_unused]] const auto _x_th_325 = al_cons(sexp(al_sym("ldr-x"), int64_t{20}, int64_t{31}, int64_t{1144}), _x_th_324);
  [[maybe_unused]] const auto _x_th_326 = al_cons(sexp(al_sym("ldr-x"), int64_t{21}, int64_t{31}, int64_t{1152}), _x_th_325);
  [[maybe_unused]] const auto _x_th_327 = al_cons(sexp(al_sym("ldr-x"), int64_t{22}, int64_t{31}, int64_t{1160}), _x_th_326);
  [[maybe_unused]] const auto _x_th_328 = al_cons(sexp(al_sym("ldr-x"), int64_t{23}, int64_t{31}, int64_t{1168}), _x_th_327);
  [[maybe_unused]] const auto _x_th_329 = al_cons(sexp(al_sym("ldr-x"), int64_t{24}, int64_t{31}, int64_t{1176}), _x_th_328);
  [[maybe_unused]] const auto _x_th_330 = al_cons(sexp(al_sym("ldr-x"), int64_t{25}, int64_t{31}, int64_t{1184}), _x_th_329);
  [[maybe_unused]] const auto _x_th_331 = al_cons(sexp(al_sym("ldr-x"), int64_t{26}, int64_t{31}, int64_t{1192}), _x_th_330);
  [[maybe_unused]] const auto _x_th_332 = al_cons(sexp(al_sym("ldr-x"), int64_t{27}, int64_t{31}, int64_t{1200}), _x_th_331);
  [[maybe_unused]] const auto _x_th_333 = al_cons(sexp(al_sym("ldr-x"), int64_t{30}, int64_t{31}, int64_t{1208}), _x_th_332);
  [[maybe_unused]] const auto _x_th_334 = al_cons(sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{1216}), _x_th_333);
  [[maybe_unused]] const auto _x_th_335 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_334);
  [[maybe_unused]] const auto _x_th_336 = al_cons(sexp(al_sym("b"), ".Lr5l_exit"), _x_th_335);
  [[maybe_unused]] const auto _x_th_337 = xa_r5a_vp8_dec_blk(_x_th_336);
  [[maybe_unused]] const auto _x_th_338 = xa_r5a_vp8_recon(_x_th_337);
  [[maybe_unused]] const auto _x_th_339 = xa_r5a_vp8_idct_one(_x_th_338);
  [[maybe_unused]] const auto _x_th_340 = xa_r5a_vp8_pred_sq(_x_th_339);
  [[maybe_unused]] const auto _x_th_341 = xa_r5a_vp8_pred4x4_a(_x_th_340);
  return xa_r5a_vp8_pred4x4_b(_x_th_341);
}

