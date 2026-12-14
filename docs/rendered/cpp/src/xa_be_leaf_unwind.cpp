// [Alien pure view (cpp) | 70 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}

[[nodiscard]] AlVal xa_be_leaf_md_until(auto xs, auto isa, auto stop, auto acc);
[[nodiscard]] AlVal xa_be_leaf_md_has_lbl_p(auto xs, auto isa, auto l);
[[nodiscard]] AlVal xa_be_leaf_md_nth(auto xs, auto i);
[[nodiscard]] AlVal xa_be_leaf_md_starts_p(auto xs, auto p);
[[nodiscard]] AlVal xa_be_leaf_md_x64_pad(auto text, auto pos, auto lim, auto end);
[[nodiscard]] AlVal xa_be_leaf_md_enc_bytes(auto xs, auto acc);
[[nodiscard]] AlVal xa_be_leaf_md_enc_saves(auto sv, auto acc);
[[nodiscard]] AlVal xa_be_leaf_md_enc_epis(auto es, auto acc);
[[nodiscard]] AlVal xa_be_leaf_md_encode(auto recs);
[[nodiscard]] AlVal xa_be_leaf_md_enc_recs(auto rs, auto acc);
[[nodiscard]] AlVal xa_be_leaf_md_rd_loop(auto s, auto off, auto i, auto acc);
[[nodiscard]] AlVal xa_be_leaf_md_dec_recs(auto s, auto p, auto k, auto acc);
[[nodiscard]] AlVal xa_be_leaf_md_dec_bytes(auto s, auto p, auto n, auto acc);
[[nodiscard]] AlVal xa_be_leaf_md_dec_u16s(auto s, auto p, auto n, auto acc);
[[nodiscard]] AlVal xa_be_leaf_md_dec_saves(auto s, auto p, auto n, auto acc);
[[nodiscard]] AlVal xa_be_leaf_md_dec_epis(auto s, auto p, auto n, auto sz, auto acc);
[[nodiscard]] AlVal xa_be_leaf_cfi_x64(auto r);
[[nodiscard]] AlVal xa_be_leaf_cfi_x64_dws(auto rs, auto acc);
[[nodiscard]] AlVal xa_be_leaf_cfi_x64_pushes(auto cs, auto pro, auto f, auto loc, auto acc);
[[nodiscard]] AlVal xa_be_leaf_cfi_x64_epis(auto es, auto cs, auto loc, auto acc);
[[nodiscard]] AlVal xa_be_leaf_cfi_x64_pops(auto rs, auto ends, auto loc, auto acc);
[[nodiscard]] AlVal xa_be_leaf_md_drop(auto xs, auto n);
[[nodiscard]] AlVal xa_be_leaf_cfi_a64(auto r);
[[nodiscard]] AlVal xa_be_leaf_cfi_a64_pairs(auto cs, auto pro, auto f, auto loc, auto acc);
[[nodiscard]] AlVal xa_be_leaf_cfi_a64_epis(auto es, auto cs, auto loc, auto acc);
[[nodiscard]] AlVal xa_be_leaf_cfi_a64_lpairs(auto cs, auto ends, auto loc, auto acc);
[[nodiscard]] AlVal xa_be_leaf_cfi_find(auto recs, auto off, auto k);
[[nodiscard]] AlVal xa_be_leaf_cfi_guard_ops(auto r);

/// True when string s starts with prefix p.
[[nodiscard]] AlVal xa_be_leaf_md_prefix_p(auto s, auto p) {
  return (al_is_str(s) && (al_len(s) >= al_len(p)) && al_string_eq_at(s, int64_t{0}, p));
}

/// Label of a label instruction (x86-64 `(0 l)`, AArch64 `(lbl l)`), or nil.
[[nodiscard]] AlVal xa_be_leaf_md_lbl(auto ins, auto isa) {
  if (al_is_pair(ins) &&
    al_equal(al_head(ins), al_if(al_equal(isa, "x86-64"), [&]() { return int64_t{0}; }, [&]() { return al_sym("lbl"); }))) {
    return al_nth(int64_t{1}, ins);
  } else {
    return nullptr;
  }
}

/// Collect `(c-sym . fast-insts)` for every `xa_lf_fast_<c-sym>` body of code (instructions after the fast label up to
/// the `xa_lf_slow_<c-sym>` label).
[[nodiscard]] AlVal xa_be_leaf_md_bodies(auto code, auto isa, auto acc) {
  if (al_is_null(code)) {
    return al_reverse(acc);
  } else {
    const auto l = xa_be_leaf_md_lbl(al_head(code), isa);
    if (al_truthy(xa_be_leaf_md_prefix_p(l, "xa_lf_fast_"))) {
      const auto c = al_sub(l, int64_t{11}, al_len(l));
      const auto r = xa_be_leaf_md_until(al_tail(code), isa, xa_be_leaf_slow_lbl(c), nullptr);
      return xa_be_leaf_md_bodies(
        al_tail(r),
        isa,
        al_if(al_is_null(al_head(r)), [&]() { return acc; }, [&]() { return al_cons(al_cons(c, al_head(r)), acc); })
      );
    } else {
      return xa_be_leaf_md_bodies(al_tail(code), isa, acc);
    }
  }
}

/// `(insts . rest)`: the instructions of xs before label stop (insts nil when stop never appears).
[[nodiscard]] AlVal xa_be_leaf_md_until(auto xs, auto isa, auto stop, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(nullptr, nullptr);
  } else if (al_equal(xa_be_leaf_md_lbl(al_head(xs), isa), stop)) {
    return al_cons(al_reverse(acc), xs);
  } else {
    return xa_be_leaf_md_until(al_tail(xs), isa, stop, al_cons(al_head(xs), acc));
  }
}

/// Instructions of xs after label l (nil when absent).
[[nodiscard]] AlVal xa_be_leaf_md_after(auto xs, auto isa, auto l) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(xa_be_leaf_md_lbl(al_head(xs), isa), l)) {
    return al_tail(xs);
  } else {
    return xa_be_leaf_md_after(al_tail(xs), isa, l);
  }
}

/// x86-64 save slots `(kind reg off)` read from the bailout stub's restores (`mov r, [rbp+off]` / `movsd x, [rbp+off]`).
[[nodiscard]] AlVal xa_be_x64_leaf_md_restores(auto xs, auto acc) {
  if (al_is_pair(xs) &&
    al_equal(al_head(al_head(xs)), int64_t{2}) &&
    al_equal(al_nth(int64_t{2}, al_head(xs)), int64_t{5})) {
    return xa_be_x64_leaf_md_restores(
      al_tail(xs),
      al_cons(al_list(al_sym("g"), al_nth(int64_t{1}, al_head(xs)), al_nth(int64_t{3}, al_head(xs))), acc)
    );
  } else if (al_is_pair(xs) &&
    al_equal(al_head(al_head(xs)), int64_t{95}) &&
    al_equal(al_nth(int64_t{2}, al_head(xs)), int64_t{5})) {
    return xa_be_x64_leaf_md_restores(
      al_tail(xs),
      al_cons(al_list(al_sym("f"), al_nth(int64_t{1}, al_head(xs)), al_nth(int64_t{3}, al_head(xs))), acc)
    );
  } else {
    return al_reverse(acc);
  }
}

/// AArch64 save slots read from the bailout stub's `ldur-x` / `ldur-d` restores via x29.
[[nodiscard]] AlVal xa_be_a64_leaf_md_restores(auto xs, auto acc) {
  if (al_is_pair(xs) &&
    al_eq(al_head(al_head(xs)), al_sym("ldur-x")) &&
    al_equal(al_nth(int64_t{2}, al_head(xs)), int64_t{29})) {
    return xa_be_a64_leaf_md_restores(
      al_tail(xs),
      al_cons(al_list(al_sym("g"), al_nth(int64_t{1}, al_head(xs)), al_nth(int64_t{3}, al_head(xs))), acc)
    );
  } else if (al_is_pair(xs) &&
    al_eq(al_head(al_head(xs)), al_sym("ldur-d")) &&
    al_equal(al_nth(int64_t{2}, al_head(xs)), int64_t{29})) {
    return xa_be_a64_leaf_md_restores(
      al_tail(xs),
      al_cons(al_list(al_sym("f"), al_nth(int64_t{1}, al_head(xs)), al_nth(int64_t{3}, al_head(xs))), acc)
    );
  } else {
    return al_reverse(acc);
  }
}

/// x86-64 pushes after `push rbp; mov rbp, rsp` (callee-saved set in push order).
[[nodiscard]] AlVal xa_be_x64_leaf_md_pushes(auto xs, auto acc) {
  if (al_is_pair(xs) && al_equal(al_head(al_head(xs)), int64_t{18})) {
    return xa_be_x64_leaf_md_pushes(al_tail(xs), al_cons(al_nth(int64_t{1}, al_head(xs)), acc));
  } else {
    return al_reverse(acc);
  }
}

/// AArch64 callee-saved registers of the `stp-off r1 r2 29 k` pairs after the allocation (an xzr partner skipped).
[[nodiscard]] AlVal xa_be_a64_leaf_md_pairs(auto xs, auto acc) {
  if (al_is_pair(xs) &&
    al_eq(al_head(al_head(xs)), al_sym("stp-off")) &&
    al_equal(al_nth(int64_t{3}, al_head(xs)), int64_t{29})) {
    return xa_be_a64_leaf_md_pairs(
      al_tail(xs),
      [&]() -> AlVal {
        const auto a1 = al_cons(al_nth(int64_t{1}, al_head(xs)), acc);
        if (al_equal(al_nth(int64_t{2}, al_head(xs)), int64_t{31})) {
          return a1;
        } else {
          return al_cons(al_nth(int64_t{2}, al_head(xs)), a1);
        }
      }()
    );
  } else {
    return al_reverse(acc);
  }
}

/// Recover and check the descriptor of a fast body: `#(desc tier)` or nil. The descriptor is rebuilt from the
/// canonical prologue / stub, regenerated by the template emitter and compared exactly, and checked by
/// `xa-be-leaf-desc-ok-p`.
[[nodiscard]] AlVal xa_be_leaf_md_desc(auto insts, auto c_sym, auto isa, auto abi) {
  const auto bail = xa_be_leaf_bail_lbl(c_sym);
  const auto stub = xa_be_leaf_md_after(insts, isa, bail);
  const auto tier = (al_truthy(xa_be_leaf_md_has_lbl_p(insts, isa, bail)) ? int64_t{2} : int64_t{1});
  const auto x64_p = al_equal(isa, "x86-64");
  if (al_truthy(x64_p) && (!(al_equal(al_head(insts), al_list(int64_t{18}, int64_t{5}))))) {
    return std::vector<AlVal>{xa_be_leaf_frameless_desc(isa, abi), tier};
  } else if ((!al_truthy(x64_p)) &&
    (!(al_equal(al_head(insts), al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}))))) {
    return std::vector<AlVal>{xa_be_leaf_frameless_desc(isa, abi), tier};
  } else {
    const auto saves = [&]() -> AlVal {
      if (tier == int64_t{2}) {
        if (al_truthy(x64_p)) {
          return xa_be_x64_leaf_md_restores(stub, nullptr);
        } else {
          return xa_be_a64_leaf_md_restores(stub, nullptr);
        }
      } else {
        return nullptr;
      }
    }();
    const auto a64_sub_p = al_and(
      (!al_truthy(x64_p)),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto si = xa_be_leaf_md_nth(insts, int64_t{2});
          return (al_is_pair(si) &&
            al_eq(al_head(si), al_sym("sub-i")) &&
            al_equal(al_nth(int64_t{1}, si), int64_t{31}) &&
            al_equal(al_nth(int64_t{2}, si), int64_t{31}));
        }();
      }
    );
    const auto cs = [&]() -> AlVal {
      if (al_truthy(x64_p)) {
        return xa_be_x64_leaf_md_pushes(al_tail(al_tail(insts)), nullptr);
      } else {
        return xa_be_a64_leaf_md_pairs(
          al_if(al_truthy(a64_sub_p), [&]() { return al_tail(al_tail(al_tail(insts))); }, [&]() { return al_tail(al_tail(insts)); }),
          nullptr
        );
      }
    }();
    const auto k = xa_list_len(cs);
    const auto sub_ins = al_if(al_truthy(x64_p), [&]() { return xa_be_leaf_md_nth(insts, al_fx_add(int64_t{2}, k)); }, [&]() { return xa_be_leaf_md_nth(insts, int64_t{2}); });
    const auto n = [&]() -> AlVal {
      if (al_truthy(x64_p) &&
        al_is_pair(sub_ins) &&
        al_equal(al_head(sub_ins), int64_t{12}) &&
        al_equal(al_nth(int64_t{1}, sub_ins), int64_t{4})) {
        return al_nth(int64_t{2}, sub_ins);
      } else if (al_truthy(x64_p)) {
        return int64_t{0};
      } else if (al_truthy(a64_sub_p)) {
        return al_nth(int64_t{3}, sub_ins);
      } else {
        return int64_t{0};
      }
    }();
    const auto d = xa_be_leaf_mk_desc(isa, abi, true, (tier == int64_t{2}), cs, n, saves);
    const auto pro = al_if(al_truthy(x64_p), [&]() { return xa_be_x64_leaf_prologue(d); }, [&]() { return xa_be_a64_leaf_prologue(d); });
    if ((n >= int64_t{0}) &&
      al_truthy(xa_be_leaf_md_starts_p(insts, pro)) &&
      al_truthy(xa_be_leaf_desc_ok_p(d, tier))) {
      return std::vector<AlVal>{d, tier};
    } else {
      return nullptr;
    }
  }
}

/// True when label l is defined in xs.
[[nodiscard]] AlVal xa_be_leaf_md_has_lbl_p(auto xs, auto isa, auto l) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(xa_be_leaf_md_lbl(al_head(xs), isa), l)) {
    return true;
  } else {
    return xa_be_leaf_md_has_lbl_p(al_tail(xs), isa, l);
  }
}

/// Element i of xs, or nil.
[[nodiscard]] AlVal xa_be_leaf_md_nth(auto xs, auto i) {
  if (i < xa_list_len(xs)) {
    return al_nth(i, xs);
  } else {
    return nullptr;
  }
}

/// True when list xs begins with list p.
[[nodiscard]] AlVal xa_be_leaf_md_starts_p(auto xs, auto p) {
  if (al_is_null(p)) {
    return true;
  } else if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(al_head(xs), al_head(p))) {
    return xa_be_leaf_md_starts_p(al_tail(xs), al_tail(p));
  } else {
    return nullptr;
  }
}

/// Byte size of instruction ins at absolute text offset pos.
[[nodiscard]] AlVal xa_be_leaf_md_size(auto ins, auto pos, auto isa) {
  if (al_equal(isa, "x86-64")) {
    return xa_inst_size_opts(ins, pos, nullptr);
  } else {
    return xa_be_a64_form_size(ins, pos);
  }
}

/// Vector of the end offset (relative to base) of every instruction of xs, starting at absolute offset base.
[[nodiscard]] AlVal xa_be_leaf_md_ends(auto xs, auto isa, auto base, auto pos, auto acc) {
  if (al_is_null(xs)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto np = al_fx_add(pos, xa_be_leaf_md_size(al_head(xs), pos, isa));
    return xa_be_leaf_md_ends(al_tail(xs), isa, base, np, al_cons(al_fx_sub(np, base), acc));
  }
}

/// Number of prologue instructions that change the CFA or save a nonvolatile: x86-64 `push rbp`, `mov rbp, rsp`,
/// the k pushes and the allocation when n > 0; AArch64 `stp x29, x30`, `mov x29, sp`, optional `sub sp`, and pairs.
[[nodiscard]] AlVal xa_be_leaf_md_npro(auto d) {
  const auto k = xa_list_len(xa_be_leaf_desc_cs(d));
  const auto alloc_p = (xa_be_leaf_desc_n(d) > int64_t{0});
  if (!al_truthy(xa_be_leaf_desc_framed_p(d))) {
    return int64_t{0};
  } else if (al_equal(xa_be_leaf_desc_isa(d), "x86-64")) {
    return al_fx_add(int64_t{2}, al_fx_add(k, (al_truthy(alloc_p) ? int64_t{1} : int64_t{0})));
  } else {
    return al_fx_add(int64_t{2}, al_fx_add((al_truthy(alloc_p) ? int64_t{1} : int64_t{0}), al_shr(al_fx_add(k, int64_t{1}), int64_t{1})));
  }
}

/// Epilogue instruction count before the tail (x86-64 `[add] pops pop-rbp`; AArch64 `ldp pairs, mov sp, ldp-post`).
[[nodiscard]] AlVal xa_be_leaf_md_epi_n(auto d) {
  const auto k = xa_list_len(xa_be_leaf_desc_cs(d));
  if (al_equal(xa_be_leaf_desc_isa(d), "x86-64")) {
    return al_fx_add(k, ((xa_be_leaf_desc_n(d) > int64_t{0}) ? int64_t{2} : int64_t{1}));
  } else {
    return al_fx_add(al_shr(al_fx_add(k, int64_t{1}), int64_t{1}), int64_t{2});
  }
}

/// Epilogues `(kind start ends)` of the code vector: one per `ret` or bailout jump to slow (framed bodies only).
[[nodiscard]] AlVal xa_be_leaf_md_epis(auto code, auto ends, auto i, auto d, auto slow, auto acc) {
  if (i >= al_len(code)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_vec_ref(code, i);
    const auto isa = xa_be_leaf_desc_isa(d);
    const auto ret_p = al_equal(ins, al_if(al_equal(isa, "x86-64"), [&]() { return al_list(int64_t{21}); }, [&]() { return al_list(al_sym("ret")); }));
    const auto bail_p = al_equal(ins, al_if(al_equal(isa, "x86-64"), [&]() { return al_list(int64_t{7}, slow); }, [&]() { return al_list(al_sym("b"), slow); }));
    const auto m = xa_be_leaf_md_epi_n(d);
    if ((al_truthy(ret_p) || al_truthy(bail_p)) && (i >= m)) {
      return xa_be_leaf_md_epis(
        code,
        ends,
        al_fx_add(i, int64_t{1}),
        d,
        slow,
        al_cons(al_list(
          (al_truthy(ret_p) ? int64_t{0} : int64_t{1}),
          al_if((al_fx_sub(i, m) > int64_t{0}), [&]() { return al_vec_ref(ends, al_fx_sub(al_fx_sub(i, m), int64_t{1})); }, [&]() { return int64_t{0}; }),
          xa_air_w13b_vec_to_list(ends, al_fx_sub(i, m), al_fx_add(i, int64_t{1}), nullptr)
        ), acc)
      );
    } else {
      return xa_be_leaf_md_epis(code, ends, al_fx_add(i, int64_t{1}), d, slow, acc);
    }
  }
}

/// Offset of the text symbol named nm among ObjBundle symbol records defs, or -1.
[[nodiscard]] AlVal xa_be_leaf_md_off(auto defs, auto nm) {
  if (al_is_null(defs)) {
    return int64_t{-1};
  } else if (al_equal(xa_obj_sym_name(al_head(defs)), nm) &&
    al_eq(xa_obj_sym_sec(al_head(defs)), al_sym("text"))) {
    return xa_obj_sym_off(al_head(defs));
  } else {
    return xa_be_leaf_md_off(al_tail(defs), nm);
  }
}

/// Smallest offset > off of a non-dot text symbol of defs (the next owner), else lim.
[[nodiscard]] AlVal xa_be_leaf_md_next(auto defs, auto off, auto lim) {
  if (al_is_null(defs)) {
    return lim;
  } else if (al_truthy([&]() -> AlVal {
    const auto d = al_head(defs);
    return (al_eq(xa_obj_sym_sec(d), al_sym("text")) &&
      (xa_obj_sym_off(d) > off) &&
      (xa_obj_sym_off(d) < lim) &&
      al_is_str(xa_obj_sym_name(d)) &&
      (!al_truthy(xa_obj_dot_lbl_p(xa_obj_sym_name(d)))));
  }())) {
    return xa_be_leaf_md_next(al_tail(defs), off, xa_obj_sym_off(al_head(defs)));
  } else {
    return xa_be_leaf_md_next(al_tail(defs), off, lim);
  }
}

/// x86-64 instruction end offsets (relative to fast-off) of every MIR instruction of insts, read from the ENCODED
/// bytes of text (the assembler may shorten branches, so MIR sizes are not used): each non-label instruction consumes
/// one decoded instruction, alignment padding verifies canonical NOP fill up to the exact 16/32/64-byte boundary (or
/// relaxed `(op n)` byte count), and labels are empty. Returns the vector of ends, or nil unless the walk ends at slow-off.
[[nodiscard]] AlVal xa_be_leaf_md_x64_ends(auto insts, auto text, auto pos, auto fast_off, auto slow_off, auto acc) {
  if (al_is_null(insts)) {
    if (pos == slow_off) {
      return xa_air_list_to_vec(al_reverse(acc));
    } else {
      return nullptr;
    }
  } else {
    const auto ins = al_head(insts);
    const auto op = al_head(ins);
    if (al_equal(op, int64_t{0})) {
      return xa_be_leaf_md_x64_ends(
        al_tail(insts),
        text,
        pos,
        fast_off,
        slow_off,
        al_cons(al_fx_sub(pos, fast_off), acc)
      );
    } else if (al_equal(op, int64_t{51}) || al_equal(op, int64_t{191}) || al_equal(op, int64_t{267})) {
      const auto mask = [&]() -> AlVal {
        if (al_equal(op, int64_t{267})) {
          return int64_t{63};
        } else if (al_equal(op, int64_t{191})) {
          return int64_t{31};
        } else {
          return int64_t{15};
        }
      }();
      const auto end = [&]() -> AlVal {
        if (al_is_pair(al_tail(ins)) &&
          al_is_int(al_nth(int64_t{1}, ins)) &&
          (al_nth(int64_t{1}, ins) >= int64_t{0}) &&
          (al_nth(int64_t{1}, ins) <= mask)) {
          return al_fx_add(pos, al_nth(int64_t{1}, ins));
        } else {
          return (al_fx_add(pos, mask) & al_fx_sub(int64_t{0}, al_fx_add(mask, int64_t{1})));
        }
      }();
      const auto np = xa_be_leaf_md_x64_pad(text, pos, slow_off, end);
      if (np < int64_t{0}) {
        return nullptr;
      } else {
        return xa_be_leaf_md_x64_ends(
          al_tail(insts),
          text,
          np,
          fast_off,
          slow_off,
          al_cons(al_fx_sub(np, fast_off), acc)
        );
      }
    } else {
      const auto n = al_if((pos < slow_off), [&]() { return xa_dwc_pk_len(xa_dwc_decode(text, pos, slow_off)); }, [&]() { return int64_t{0}; });
      if (n <= int64_t{0}) {
        return nullptr;
      } else {
        return xa_be_leaf_md_x64_ends(
          al_tail(insts),
          text,
          al_fx_add(pos, n),
          fast_off,
          slow_off,
          al_cons(al_fx_sub(al_fx_add(pos, n), fast_off), acc)
        );
      }
    }
  }
}

/// Verify `text[pos..end)` is an exact canonical x86-64 NOP fill and within `lim` (returns `end`, else `-1`).
[[nodiscard]] AlVal xa_be_leaf_md_x64_pad(auto text, auto pos, auto lim, auto end) {
  if ((end < pos) || (end > lim)) {
    return int64_t{-1};
  } else if (pos == end) {
    return pos;
  } else if (al_equal(al_sub(text, pos, end), xa_be_leaf_gm_nops(al_fx_sub(end, pos)))) {
    return end;
  } else {
    return int64_t{-1};
  }
}

/// One record `#(c-sym c-off fast-off slow-off slow-end isa abi tier desc pro-ends epis)` or nil.
[[nodiscard]] AlVal xa_be_leaf_md_record(auto c_sym, auto insts, auto defs, auto text_sz, auto isa, auto abi, auto text) {
  const auto c_off = xa_be_leaf_md_off(defs, c_sym);
  const auto fast_off = xa_be_leaf_md_off(defs, xa_be_leaf_fast_lbl(c_sym));
  const auto slow_off = xa_be_leaf_md_off(defs, xa_be_leaf_slow_lbl(c_sym));
  const auto dt = [&]() -> AlVal {
    if ((c_off < int64_t{0}) ||
      (fast_off < int64_t{0}) ||
      (slow_off < int64_t{0}) ||
      al_is_null(insts)) {
      return nullptr;
    } else {
      return xa_be_leaf_md_desc(insts, c_sym, isa, abi);
    }
  }();
  if (al_is_null(dt)) {
    return nullptr;
  } else {
    const auto d = al_at_c<0>(dt);
    const auto code = xa_air_list_to_vec(insts);
    const auto ends = al_if(al_equal(isa, "x86-64"), [&]() { return xa_be_leaf_md_x64_ends(insts, text, fast_off, fast_off, slow_off, nullptr); }, [&]() { return xa_be_leaf_md_ends(insts, isa, fast_off, fast_off, nullptr); });
    const auto total = al_if((al_is_vec(ends) && (al_len(ends) > int64_t{0})), [&]() { return al_vec_ref(ends, al_fx_sub(al_len(ends), int64_t{1})); }, [&]() { return int64_t{-1}; });
    if (al_is_null(ends) || (!(al_fx_add(fast_off, total) == slow_off)) || (c_off > fast_off)) {
      return nullptr;
    } else {
      return std::vector<AlVal>{
        c_sym,
        c_off,
        fast_off,
        slow_off,
        xa_be_leaf_md_next(defs, slow_off, text_sz),
        isa,
        abi,
        al_at_c<1>(dt),
        d,
        xa_air_w13b_vec_to_list(ends, int64_t{0}, xa_be_leaf_md_npro(d), nullptr),
        al_if(al_truthy(xa_be_leaf_desc_framed_p(d)), [&]() { return xa_be_leaf_md_epis(code, ends, int64_t{0}, d, xa_be_leaf_slow_lbl(c_sym), nullptr); }, [&]() { return nullptr; }),
      };
    }
  }
}

/// Records of every fast body of code in a bundle (isa "x86-64" or "aarch64").
[[nodiscard]] AlVal xa_be_leaf_md_records(auto bodies, auto defs, auto text_sz, auto isa, auto abi, auto text, auto acc) {
  if (al_is_null(bodies)) {
    return al_reverse(acc);
  } else {
    const auto r = xa_be_leaf_md_record(
      al_head(al_head(bodies)),
      al_tail(al_head(bodies)),
      defs,
      text_sz,
      isa,
      abi,
      text
    );
    return xa_be_leaf_md_records(
      al_tail(bodies),
      defs,
      text_sz,
      isa,
      abi,
      text,
      al_if(al_is_null(r), [&]() { return acc; }, [&]() { return al_cons(r, acc); })
    );
  }
}

/// Byte length of an ObjBundle text payload.
[[nodiscard]] AlVal xa_be_leaf_md_text_len(auto p) {
  if (al_is_str(p)) {
    return al_len(p);
  } else {
    return xa_obj_elf_payload_len(p);
  }
}

/// Attach the leaf metadata of the final code: ObjBundle field 16 gets the Section 6.3 gate payload (one record per
/// export of exps, see `src/xa_be_leaf_meta.aln`) and field 17 the per-PC unwind descriptors of the accepted fast
/// bodies (read only by the `-g` post-passes). A bundle with neither is returned unchanged, so its bytes do not change.
[[nodiscard]] AlVal xa_obj_leaf_attach(auto bundle, auto code, auto isa, auto exps) {
  const auto bodies = xa_be_leaf_md_bodies(code, isa, nullptr);
  const auto abi = [&]() -> AlVal {
    if (!(al_equal(isa, "x86-64"))) {
      return "aapcs64";
    } else if (al_equal(xa_obj_b_fmt(bundle), "coff64")) {
      return "win64";
    } else {
      return "sysv";
    }
  }();
  const auto recs = [&]() -> AlVal {
    if (al_is_null(bodies)) {
      return nullptr;
    } else {
      return xa_be_leaf_md_records(
        bodies,
        xa_append_fast(xa_obj_b_locals(bundle), xa_obj_b_globals(bundle)),
        xa_be_leaf_md_text_len(xa_obj_b_text(bundle)),
        isa,
        abi,
        al_if(al_equal(isa, "x86-64"), [&]() { return xa_obj_elf_payload_str(xa_obj_b_text(bundle)); }, [&]() { return ""; }),
        nullptr
      );
    }
  }();
  const auto unw = al_if(al_is_null(recs), [&]() { return nullptr; }, [&]() { return xa_be_leaf_md_encode(recs); });
  const auto gate = xa_be_leaf_gm_payload(bundle, code, isa, exps);
  if (al_is_null(unw) && al_is_null(gate)) {
    return bundle;
  } else {
    return xa_be_leaf_gm_set(bundle, gate, unw);
  }
}

/// List xs with element n replaced by v.
[[nodiscard]] AlVal xa_be_leaf_md_set_nth(auto xs, auto n, auto v, auto i, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_md_set_nth(
      al_tail(xs),
      n,
      v,
      al_fx_add(i, int64_t{1}),
      al_cons(al_if((i == n), [&]() { return v; }, [&]() { return al_head(xs); }), acc)
    );
  }
}

/// The leaf metadata bytes of a bundle (field 16), or nil.
[[nodiscard]] AlVal xa_obj_b_leaf_meta(auto b) {
  if (xa_list_len(b) > int64_t{16}) {
    const auto m = al_nth(int64_t{16}, b);
    if (al_is_str(m) && (al_len(m) > int64_t{0})) {
      return m;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Push the little-endian bytes of v (n bytes) onto reversed byte list acc.
[[nodiscard]] AlVal xa_be_leaf_md_u(auto v, auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_be_leaf_md_u(
      al_shr(v, int64_t{8}),
      al_fx_sub(n, int64_t{1}),
      al_cons((v & int64_t{255}), acc)
    );
  }
}

/// Push a list of u16 values.
[[nodiscard]] AlVal xa_be_leaf_md_u16s(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_be_leaf_md_u16s(al_tail(xs), xa_be_leaf_md_u(al_head(xs), int64_t{2}, acc));
  }
}

/// Push the bytes of string s.
[[nodiscard]] AlVal xa_be_leaf_md_str(auto s, auto i, auto acc) {
  if (i >= al_len(s)) {
    return acc;
  } else {
    return xa_be_leaf_md_str(s, al_fx_add(i, int64_t{1}), al_cons(al_at(s, i), acc));
  }
}

/// Push zero padding until the byte count n is a multiple of 4.
[[nodiscard]] AlVal xa_be_leaf_md_pad4(auto n, auto acc) {
  if ((n & int64_t{3}) == int64_t{0}) {
    return acc;
  } else {
    return xa_be_leaf_md_pad4(al_fx_add(n, int64_t{1}), al_cons(int64_t{0}, acc));
  }
}

/// Encode one record onto reversed acc.
[[nodiscard]] AlVal xa_be_leaf_md_enc_rec(auto r, auto acc) {
  const auto d = al_at_c<8>(r);
  const auto cs = xa_be_leaf_desc_cs(d);
  const auto sv = xa_be_leaf_desc_saves(d);
  const auto pro = al_at_c<9>(r);
  const auto epis = al_at_c<10>(r);
  const auto fl = ((al_truthy(xa_be_leaf_desc_framed_p(d)) ? int64_t{1} : int64_t{0}) | ((al_truthy(xa_be_leaf_desc_raw_p(d)) ? int64_t{2} : int64_t{0}) | ((al_at_c<7>(r) == int64_t{2}) ? int64_t{4} : int64_t{0})));
  [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_be_leaf_md_u(al_at_c<1>(r), int64_t{4}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_leaf_md_u(al_at_c<2>(r), int64_t{4}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_leaf_md_u(al_at_c<3>(r), int64_t{4}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_leaf_md_u(al_at_c<4>(r), int64_t{4}, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons((al_equal(al_at_c<5>(r), "x86-64") ? int64_t{1} : int64_t{2}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons([&]() -> AlVal {
      if (al_equal(al_at_c<6>(r), "win64")) {
        return int64_t{2};
      } else if (al_equal(al_at_c<6>(r), "aapcs64")) {
        return int64_t{3};
      } else {
        return int64_t{1};
      }
    }(), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_at_c<7>(r), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(fl, _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_be_leaf_md_u(xa_be_leaf_desc_n(d), int64_t{4}, _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(xa_list_len(cs), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(xa_list_len(sv), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(xa_list_len(pro), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(xa_list_len(epis), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = xa_be_leaf_md_u(al_len(al_at_c<0>(r)), int64_t{2}, _x_th_14);
    return xa_be_leaf_md_str(al_at_c<0>(r), int64_t{0}, _x_th_15);
  }();
  [[maybe_unused]] const auto _x_th_2 = xa_be_leaf_md_enc_bytes(cs, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_leaf_md_enc_saves(sv, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_leaf_md_u16s(pro, _x_th_3);
  return xa_be_leaf_md_enc_epis(epis, _x_th_4);
}

[[nodiscard]] AlVal xa_be_leaf_md_enc_bytes(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_be_leaf_md_enc_bytes(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

[[nodiscard]] AlVal xa_be_leaf_md_enc_saves(auto sv, auto acc) {
  if (al_is_null(sv)) {
    return acc;
  } else {
    return xa_be_leaf_md_enc_saves(
      al_tail(sv),
      xa_be_leaf_md_u(
        (al_nth(int64_t{2}, al_head(sv)) & int64_t{65535}),
        int64_t{2},
        al_cons(al_nth(int64_t{1}, al_head(sv)), al_cons((al_eq(al_nth(int64_t{0}, al_head(sv)), al_sym("g")) ? int64_t{0} : int64_t{1}), acc))
      )
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_md_enc_epis(auto es, auto acc) {
  if (al_is_null(es)) {
    return acc;
  } else {
    const auto e = al_head(es);
    return xa_be_leaf_md_enc_epis(
      al_tail(es),
      xa_be_leaf_md_u16s(
        al_nth(int64_t{2}, e),
        xa_be_leaf_md_u(
          al_nth(int64_t{1}, e),
          int64_t{2},
          al_cons(xa_list_len(al_nth(int64_t{2}, e)), al_cons(al_nth(int64_t{0}, e), acc))
        )
      )
    );
  }
}

/// Encode records as the metadata desc bytes (header + records + padding).
[[nodiscard]] AlVal xa_be_leaf_md_encode(auto recs) {
  const auto body = xa_be_leaf_md_enc_recs(
    recs,
    xa_be_leaf_md_u(
      xa_list_len(recs),
      int64_t{4},
      xa_be_leaf_md_u(int64_t{1}, int64_t{4}, nullptr)
    )
  );
  const auto padded = xa_be_leaf_md_pad4(xa_list_len(body), body);
  return xa_dwc_bytes(padded);
}

[[nodiscard]] AlVal xa_be_leaf_md_enc_recs(auto rs, auto acc) {
  if (al_is_null(rs)) {
    return acc;
  } else {
    return xa_be_leaf_md_enc_recs(al_tail(rs), xa_be_leaf_md_enc_rec(al_head(rs), acc));
  }
}

/// Little-endian unsigned n-byte read of string s at off.
[[nodiscard]] AlVal xa_be_leaf_md_rd(auto s, auto off, auto n) {
  return xa_be_leaf_md_rd_loop(s, off, al_fx_sub(n, int64_t{1}), int64_t{0});
}

[[nodiscard]] AlVal xa_be_leaf_md_rd_loop(auto s, auto off, auto i, auto acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    return xa_be_leaf_md_rd_loop(
      s,
      off,
      al_fx_sub(i, int64_t{1}),
      (al_shl(acc, int64_t{8}) | al_at(s, al_fx_add(off, i)))
    );
  }
}

/// Decode metadata desc bytes into records `#(name c-off fast-off slow-off slow-end isa abi tier flags n cs saves pro
/// epis)` (cs a list, saves `(kind reg off)`, pro a list of ends, epis `(kind start ends)`), or nil when malformed.
[[nodiscard]] AlVal xa_be_leaf_md_decode(auto s) {
  if ((!al_is_str(s)) ||
    (al_len(s) < int64_t{8}) ||
    (!(xa_be_leaf_md_rd(s, int64_t{0}, int64_t{4}) == int64_t{1}))) {
    return nullptr;
  } else {
    return xa_be_leaf_md_dec_recs(
      s,
      int64_t{8},
      xa_be_leaf_md_rd(s, int64_t{4}, int64_t{4}),
      nullptr
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_md_dec_recs(auto s, auto p, auto k, auto acc) {
  const auto sz = al_len(s);
  if (k <= int64_t{0}) {
    return al_reverse(acc);
  } else if (al_fx_add(p, int64_t{30}) > sz) {
    return nullptr;
  } else {
    const auto ncs = al_at(s, al_fx_add(p, int64_t{24}));
    const auto nsv = al_at(s, al_fx_add(p, int64_t{25}));
    const auto npro = al_at(s, al_fx_add(p, int64_t{26}));
    const auto nepi = al_at(s, al_fx_add(p, int64_t{27}));
    const auto nl = xa_be_leaf_md_rd(s, al_fx_add(p, int64_t{28}), int64_t{2});
    const auto q0 = al_fx_add(p, int64_t{30});
    const auto q1 = al_fx_add(q0, nl);
    const auto q2 = al_fx_add(q1, ncs);
    const auto q3 = al_fx_add(q2, al_fx_mul(int64_t{4}, nsv));
    const auto q4 = al_fx_add(q3, al_fx_mul(int64_t{2}, npro));
    if (q4 > sz) {
      return nullptr;
    } else {
      const auto er = xa_be_leaf_md_dec_epis(s, q4, nepi, sz, nullptr);
      if (al_eq(er, al_sym("bad"))) {
        return nullptr;
      } else {
        return xa_be_leaf_md_dec_recs(
          s,
          al_tail(er),
          al_fx_sub(k, int64_t{1}),
          al_cons(std::vector<AlVal>{
            al_sub(s, q0, q1),
            xa_be_leaf_md_rd(s, p, int64_t{4}),
            xa_be_leaf_md_rd(s, al_fx_add(p, int64_t{4}), int64_t{4}),
            xa_be_leaf_md_rd(s, al_fx_add(p, int64_t{8}), int64_t{4}),
            xa_be_leaf_md_rd(s, al_fx_add(p, int64_t{12}), int64_t{4}),
            ((al_at(s, al_fx_add(p, int64_t{16})) == int64_t{1}) ? "x86-64" : "aarch64"),
            al_at(s, al_fx_add(p, int64_t{17})),
            al_at(s, al_fx_add(p, int64_t{18})),
            al_at(s, al_fx_add(p, int64_t{19})),
            xa_be_leaf_md_rd(s, al_fx_add(p, int64_t{20}), int64_t{4}),
            xa_be_leaf_md_dec_bytes(s, q1, ncs, nullptr),
            xa_be_leaf_md_dec_saves(s, q2, nsv, nullptr),
            xa_be_leaf_md_dec_u16s(s, q3, npro, nullptr),
            al_head(er),
          }, acc)
        );
      }
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_md_dec_bytes(auto s, auto p, auto n, auto acc) {
  if (n <= int64_t{0}) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_md_dec_bytes(
      s,
      al_fx_add(p, int64_t{1}),
      al_fx_sub(n, int64_t{1}),
      al_cons(al_at(s, p), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_md_dec_u16s(auto s, auto p, auto n, auto acc) {
  if (n <= int64_t{0}) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_md_dec_u16s(
      s,
      al_fx_add(p, int64_t{2}),
      al_fx_sub(n, int64_t{1}),
      al_cons(xa_be_leaf_md_rd(s, p, int64_t{2}), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_md_dec_saves(auto s, auto p, auto n, auto acc) {
  if (n <= int64_t{0}) {
    return al_reverse(acc);
  } else {
    const auto o = xa_be_leaf_md_rd(s, al_fx_add(p, int64_t{2}), int64_t{2});
    return xa_be_leaf_md_dec_saves(
      s,
      al_fx_add(p, int64_t{4}),
      al_fx_sub(n, int64_t{1}),
      al_cons(al_list(
        ((al_at(s, p) == int64_t{0}) ? al_sym("g") : al_sym("f")),
        al_at(s, al_fx_add(p, int64_t{1})),
        al_if((o >= int64_t{32768}), [&]() { return al_fx_sub(o, int64_t{65536}); }, [&]() { return o; })
      ), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_md_dec_epis(auto s, auto p, auto n, auto sz, auto acc) {
  if (n <= int64_t{0}) {
    return al_cons(al_reverse(acc), p);
  } else if (al_fx_add(p, int64_t{4}) > sz) {
    return al_sym("bad");
  } else {
    const auto m = al_at(s, al_fx_add(p, int64_t{1}));
    const auto nxt = al_fx_add(al_fx_add(p, int64_t{4}), al_fx_mul(int64_t{2}, m));
    if (nxt > sz) {
      return al_sym("bad");
    } else {
      return xa_be_leaf_md_dec_epis(
        s,
        nxt,
        al_fx_sub(n, int64_t{1}),
        sz,
        al_cons(al_list(
          al_at(s, p),
          xa_be_leaf_md_rd(s, al_fx_add(p, int64_t{2}), int64_t{2}),
          xa_be_leaf_md_dec_u16s(s, al_fx_add(p, int64_t{4}), m, nullptr)
        ), acc)
      );
    }
  }
}

/// DWARF register number of x86-64 register id r (Alien ids rax rcx rdx rbx rsp rbp rsi rdi r8..r15).
[[nodiscard]] AlVal xa_be_leaf_cfi_x64_dw(auto r) {
  if (r < int64_t{8}) {
    return al_nth(r, sexp(
      int64_t{0},
      int64_t{2},
      int64_t{1},
      int64_t{3},
      int64_t{7},
      int64_t{6},
      int64_t{4},
      int64_t{5}
    ));
  } else {
    return r;
  }
}

/// Push a ULEB128 value onto the reversed op list.
[[nodiscard]] AlVal xa_be_leaf_cfi_uleb(auto v, auto acc) {
  return xa_dwc_uleb(v, acc);
}

/// `DW_CFA_same_value r` (0x08) for each register of rs.
[[nodiscard]] AlVal xa_be_leaf_cfi_same(auto rs, auto acc) {
  if (al_is_null(rs)) {
    return acc;
  } else {
    return xa_be_leaf_cfi_same(
      al_tail(rs),
      xa_be_leaf_cfi_uleb(al_head(rs), al_cons(int64_t{8}, acc))
    );
  }
}

/// `DW_CFA_offset r, f` (0x80 | r) with factored offset f.
[[nodiscard]] AlVal xa_be_leaf_cfi_off(auto r, auto f, auto acc) {
  return xa_be_leaf_cfi_uleb(f, al_cons((int64_t{128} | r), acc));
}

/// Advance from loc to pc (code units of `unit` bytes): `(new-loc . acc)`.
[[nodiscard]] AlVal xa_be_leaf_cfi_adv(auto loc, auto pc, auto unit, auto acc) {
  if (pc <= loc) {
    return al_cons(loc, acc);
  } else {
    return al_cons(pc, xa_dwc_emit_advance(al_div(al_fx_sub(pc, loc), unit), acc));
  }
}

/// Reversed CFI ops of a decoded record (see `xa-be-leaf-md-decode`): a frameless body keeps the CIE rule (one
/// `DW_CFA_nop`); a framed body gets the initial same_value rows, per-prologue rows and per-epilogue rows.
[[nodiscard]] AlVal xa_be_leaf_cfi_ops(auto r) {
  if ((al_at_c<8>(r) & int64_t{1}) == int64_t{0}) {
    return al_list(int64_t{0});
  } else if (al_equal(al_at_c<5>(r), "x86-64")) {
    return xa_be_leaf_cfi_x64(r);
  } else {
    return xa_be_leaf_cfi_a64(r);
  }
}

/// x86-64: initial same_value rbp + <cs>; after `push rbp`: def_cfa_offset 16, offset rbp at CFA-16; after
/// `mov rbp, rsp`: def_cfa_register rbp; after each `push <cs_i>` (1-based i): offset <cs_i> at CFA-(16+8i).
[[nodiscard]] AlVal xa_be_leaf_cfi_x64(auto r) {
  const auto cs = xa_be_leaf_cfi_x64_dws(al_at_c<10>(r), nullptr);
  const auto pro = al_at_c<12>(r);
  const auto a0 = xa_be_leaf_cfi_same(al_cons(int64_t{6}, cs), nullptr);
  const auto s1 = xa_be_leaf_cfi_adv(int64_t{0}, al_nth(int64_t{0}, pro), int64_t{1}, a0);
  const auto a1 = xa_be_leaf_cfi_off(
    int64_t{6},
    int64_t{2},
    xa_be_leaf_cfi_uleb(int64_t{16}, al_cons(int64_t{14}, al_tail(s1)))
  );
  const auto s2 = xa_be_leaf_cfi_adv(al_head(s1), al_nth(int64_t{1}, pro), int64_t{1}, a1);
  const auto a2 = xa_be_leaf_cfi_uleb(int64_t{6}, al_cons(int64_t{13}, al_tail(s2)));
  const auto s3 = xa_be_leaf_cfi_x64_pushes(cs, al_tail(al_tail(pro)), int64_t{3}, al_head(s2), a2);
  return al_tail(xa_be_leaf_cfi_x64_epis(al_at_c<13>(r), cs, al_head(s3), al_tail(s3)));
}

[[nodiscard]] AlVal xa_be_leaf_cfi_x64_dws(auto rs, auto acc) {
  if (al_is_null(rs)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_cfi_x64_dws(al_tail(rs), al_cons(xa_be_leaf_cfi_x64_dw(al_head(rs)), acc));
  }
}

[[nodiscard]] AlVal xa_be_leaf_cfi_x64_pushes(auto cs, auto pro, auto f, auto loc, auto acc) {
  if (al_is_null(cs) || al_is_null(pro)) {
    return al_cons(loc, acc);
  } else {
    const auto s = xa_be_leaf_cfi_adv(loc, al_head(pro), int64_t{1}, acc);
    return xa_be_leaf_cfi_x64_pushes(
      al_tail(cs),
      al_tail(pro),
      al_fx_add(f, int64_t{1}),
      al_head(s),
      xa_be_leaf_cfi_off(al_head(cs), f, al_tail(s))
    );
  }
}

/// x86-64 epilogues: remember_state at the start; after `add rsp, N` no change; after each `pop <cs>` same_value;
/// after `pop rbp` def_cfa rsp+8 and same_value rbp; restore_state after the `ret` / `jmp xa_lf_slow_<c-sym>`.
[[nodiscard]] AlVal xa_be_leaf_cfi_x64_epis(auto es, auto cs, auto loc, auto acc) {
  if (al_is_null(es)) {
    return al_cons(loc, acc);
  } else {
    const auto e = al_head(es);
    const auto ends = al_nth(int64_t{2}, e);
    const auto m = xa_list_len(ends);
    const auto s0 = xa_be_leaf_cfi_adv(loc, al_nth(int64_t{1}, e), int64_t{1}, acc);
    const auto nalloc = al_fx_sub(al_fx_sub(m, int64_t{2}), xa_list_len(cs));
    const auto s1 = xa_be_leaf_cfi_x64_pops(
      al_reverse(cs),
      xa_be_leaf_md_drop(ends, nalloc),
      al_head(s0),
      al_cons(int64_t{10}, al_tail(s0))
    );
    const auto pr = al_head(xa_be_leaf_md_drop(ends, al_fx_add(nalloc, xa_list_len(cs))));
    const auto s2 = xa_be_leaf_cfi_adv(al_head(s1), pr, int64_t{1}, al_tail(s1));
    const auto a2 = xa_be_leaf_cfi_same(
      al_list(int64_t{6}),
      xa_be_leaf_cfi_uleb(
        int64_t{8},
        xa_be_leaf_cfi_uleb(int64_t{7}, al_cons(int64_t{12}, al_tail(s2)))
      )
    );
    const auto s3 = xa_be_leaf_cfi_adv(al_head(s2), al_nth(al_fx_sub(m, int64_t{1}), ends), int64_t{1}, a2);
    return xa_be_leaf_cfi_x64_epis(al_tail(es), cs, al_head(s3), al_cons(int64_t{11}, al_tail(s3)));
  }
}

[[nodiscard]] AlVal xa_be_leaf_cfi_x64_pops(auto rs, auto ends, auto loc, auto acc) {
  if (al_is_null(rs) || al_is_null(ends)) {
    return al_cons(loc, acc);
  } else {
    const auto s = xa_be_leaf_cfi_adv(loc, al_head(ends), int64_t{1}, acc);
    return xa_be_leaf_cfi_x64_pops(
      al_tail(rs),
      al_tail(ends),
      al_head(s),
      xa_be_leaf_cfi_same(al_list(al_head(rs)), al_tail(s))
    );
  }
}

/// The list xs without its first n elements.
[[nodiscard]] AlVal xa_be_leaf_md_drop(auto xs, auto n) {
  if (al_is_null(xs) || (n <= int64_t{0})) {
    return xs;
  } else {
    return xa_be_leaf_md_drop(al_tail(xs), al_fx_sub(n, int64_t{1}));
  }
}

/// AArch64: initial same_value x29, x30, <cs>; after `stp x29, x30, [sp, #-16]!`: def_cfa_offset 16, offset x29 at
/// CFA-16, x30 at CFA-8; after `mov x29, sp`: def_cfa_register x29; after pair j (`[x29, #-16(j+1)]`): offsets of its
/// registers at CFA-(32+16j) and CFA-(24+16j) (an xzr partner gets no row).
[[nodiscard]] AlVal xa_be_leaf_cfi_a64(auto r) {
  const auto cs = al_at_c<10>(r);
  const auto pro = al_at_c<12>(r);
  const auto a0 = xa_be_leaf_cfi_same(al_cons(int64_t{29}, al_cons(int64_t{30}, cs)), nullptr);
  const auto s1 = xa_be_leaf_cfi_adv(int64_t{0}, al_nth(int64_t{0}, pro), int64_t{4}, a0);
  const auto a1 = xa_be_leaf_cfi_off(
    int64_t{30},
    int64_t{1},
    xa_be_leaf_cfi_off(
      int64_t{29},
      int64_t{2},
      xa_be_leaf_cfi_uleb(int64_t{16}, al_cons(int64_t{14}, al_tail(s1)))
    )
  );
  const auto s2 = xa_be_leaf_cfi_adv(al_head(s1), al_nth(int64_t{1}, pro), int64_t{4}, a1);
  const auto a2 = xa_be_leaf_cfi_uleb(int64_t{29}, al_cons(int64_t{13}, al_tail(s2)));
  const auto s3 = xa_be_leaf_cfi_a64_pairs(
    cs,
    xa_be_leaf_md_drop(pro, ((al_at_c<9>(r) > int64_t{0}) ? int64_t{3} : int64_t{2})),
    int64_t{4},
    al_head(s2),
    a2
  );
  return al_tail(xa_be_leaf_cfi_a64_epis(al_at_c<13>(r), cs, al_head(s3), al_tail(s3)));
}

[[nodiscard]] AlVal xa_be_leaf_cfi_a64_pairs(auto cs, auto pro, auto f, auto loc, auto acc) {
  if (al_is_null(cs) || al_is_null(pro)) {
    return al_cons(loc, acc);
  } else {
    const auto s = xa_be_leaf_cfi_adv(loc, al_head(pro), int64_t{4}, acc);
    const auto a1 = xa_be_leaf_cfi_off(al_head(cs), f, al_tail(s));
    const auto a2 = al_if(al_is_pair(al_tail(cs)), [&]() { return xa_be_leaf_cfi_off(al_head(al_tail(cs)), al_fx_sub(f, int64_t{1}), a1); }, [&]() { return a1; });
    return xa_be_leaf_cfi_a64_pairs(
      al_if(al_is_pair(al_tail(cs)), [&]() { return al_tail(al_tail(cs)); }, [&]() { return nullptr; }),
      al_tail(pro),
      al_fx_add(f, int64_t{2}),
      al_head(s),
      a2
    );
  }
}

/// AArch64 epilogues: remember_state; after each `ldp` pair same_value for its registers; after `mov sp, x29`
/// def_cfa sp+16; after `ldp x29, x30, [sp], #16` def_cfa_offset 0 + same_value x29 + same_value x30; restore_state
/// after the `ret` / `b xa_lf_slow_<c-sym>` (an advance past that 4-byte instruction precedes it).
[[nodiscard]] AlVal xa_be_leaf_cfi_a64_epis(auto es, auto cs, auto loc, auto acc) {
  if (al_is_null(es)) {
    return al_cons(loc, acc);
  } else {
    const auto e = al_head(es);
    const auto ends = al_nth(int64_t{2}, e);
    const auto m = xa_list_len(ends);
    const auto np = al_shr(al_fx_add(xa_list_len(cs), int64_t{1}), int64_t{1});
    const auto s0 = xa_be_leaf_cfi_adv(loc, al_nth(int64_t{1}, e), int64_t{4}, acc);
    const auto s1 = xa_be_leaf_cfi_a64_lpairs(cs, ends, al_head(s0), al_cons(int64_t{10}, al_tail(s0)));
    const auto s2 = xa_be_leaf_cfi_adv(al_head(s1), al_nth(np, ends), int64_t{4}, al_tail(s1));
    const auto a2 = xa_be_leaf_cfi_uleb(
      int64_t{16},
      xa_be_leaf_cfi_uleb(int64_t{31}, al_cons(int64_t{12}, al_tail(s2)))
    );
    const auto s3 = xa_be_leaf_cfi_adv(al_head(s2), al_nth(al_fx_add(np, int64_t{1}), ends), int64_t{4}, a2);
    const auto a3 = xa_be_leaf_cfi_same(
      al_list(int64_t{29}, int64_t{30}),
      xa_be_leaf_cfi_uleb(int64_t{0}, al_cons(int64_t{14}, al_tail(s3)))
    );
    const auto s4 = xa_be_leaf_cfi_adv(al_head(s3), al_nth(al_fx_sub(m, int64_t{1}), ends), int64_t{4}, a3);
    return xa_be_leaf_cfi_a64_epis(al_tail(es), cs, al_head(s4), al_cons(int64_t{11}, al_tail(s4)));
  }
}

[[nodiscard]] AlVal xa_be_leaf_cfi_a64_lpairs(auto cs, auto ends, auto loc, auto acc) {
  if (al_is_null(cs) || al_is_null(ends)) {
    return al_cons(loc, acc);
  } else {
    const auto s = xa_be_leaf_cfi_adv(loc, al_head(ends), int64_t{4}, acc);
    return xa_be_leaf_cfi_a64_lpairs(
      al_if(al_is_pair(al_tail(cs)), [&]() { return al_tail(al_tail(cs)); }, [&]() { return nullptr; }),
      al_tail(ends),
      al_head(s),
      xa_be_leaf_cfi_same(
        al_if(al_is_pair(al_tail(cs)), [&]() { return al_list(al_head(cs), al_head(al_tail(cs))); }, [&]() { return al_list(al_head(cs)); }),
        al_tail(s)
      )
    );
  }
}

/// Replace the CFI seed of every function record `(off len seed)` that starts a fast body of recs with that body's
/// descriptor-driven op list, and of every record that starts its frameless `c-sym` guard with the fast body's initial
/// `DW_CFA_same_value` rows (Section 3.6: the guard writes none of the tracked registers; Sol R1 B2), both consumed by
/// `xa-dw-fn-ops` for `.debug_frame` and `.eh_frame` alike; other functions keep their seed.
[[nodiscard]] AlVal xa_be_leaf_cfi_funcs(auto cf, auto recs, auto acc) {
  if (al_is_null(cf)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(cf);
    const auto r = xa_be_leaf_cfi_find(recs, al_nth(int64_t{0}, f), int64_t{2});
    const auto g = xa_be_leaf_cfi_find(recs, al_nth(int64_t{0}, f), int64_t{1});
    return xa_be_leaf_cfi_funcs(
      al_tail(cf),
      recs,
      al_cons([&]() -> AlVal {
        if (al_truthy(r) && (al_nth(int64_t{1}, f) == al_fx_sub(al_at_c<3>(r), al_at_c<2>(r)))) {
          return al_list(al_nth(int64_t{0}, f), al_nth(int64_t{1}, f), xa_be_leaf_cfi_ops(r));
        } else if (al_truthy(g) && (al_nth(int64_t{1}, f) == al_fx_sub(al_at_c<2>(g), al_at_c<1>(g)))) {
          return al_list(al_nth(int64_t{0}, f), al_nth(int64_t{1}, f), xa_be_leaf_cfi_guard_ops(g));
        } else {
          return f;
        }
      }(), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_cfi_find(auto recs, auto off, auto k) {
  if (al_is_null(recs)) {
    return nullptr;
  } else if (al_vec_ref(al_head(recs), k) == off) {
    return al_head(recs);
  } else {
    return xa_be_leaf_cfi_find(al_tail(recs), off, k);
  }
}

/// Reversed CFI ops of the frameless `c-sym` guard of record r: the initial `DW_CFA_same_value` rows of its framed fast
/// body (x86-64 rbp and every `<cs_i>`, AArch64 x29, x30 and every `<cs_i>`), or the CIE rule for a frameless fast body.
[[nodiscard]] AlVal xa_be_leaf_cfi_guard_ops(auto r) {
  if ((al_at_c<8>(r) & int64_t{1}) == int64_t{0}) {
    return al_list(int64_t{0});
  } else if (al_equal(al_at_c<5>(r), "x86-64")) {
    return xa_be_leaf_cfi_same(
      al_cons(int64_t{6}, xa_be_leaf_cfi_x64_dws(al_at_c<10>(r), nullptr)),
      nullptr
    );
  } else {
    return xa_be_leaf_cfi_same(al_cons(int64_t{29}, al_cons(int64_t{30}, al_at_c<10>(r))), nullptr);
  }
}

/// ELF note of the gate payload desc: namesz 6 ("Alien\0" padded to 8), descsz, type 1 (`NT_ALIEN_LEAF`), then the
/// desc padded with zero bytes to a multiple of 4 (the padding lies outside descsz).
[[nodiscard]] AlVal xa_obj_leaf_elf_note(auto desc) {
  const auto acc = xa_be_leaf_md_str(
    "Alien",
    int64_t{0},
    xa_be_leaf_md_u(
      int64_t{1},
      int64_t{4},
      xa_be_leaf_md_u(
        al_len(desc),
        int64_t{4},
        xa_be_leaf_md_u(int64_t{6}, int64_t{4}, nullptr)
      )
    )
  );
  const auto hdr = xa_dwc_bytes(al_cons(int64_t{0}, al_cons(int64_t{0}, al_cons(int64_t{0}, acc))));
  return al_bytes_concat(al_list(hdr, desc, xa_dwc_bytes(xa_be_leaf_md_pad4(al_len(desc), nullptr))));
}

/// COFF metadata section record `(name data patches relocs flags)` appended LAST after any DWARF sections:
/// IMAGE_SCN_CNT_INITIALIZED_DATA | LNK_REMOVE | ALIGN_4BYTES | MEM_DISCARDABLE | MEM_READ (0x42300840), never loaded.
[[nodiscard]] AlVal xa_obj_leaf_coff_dsecs(auto bundle, auto dsecs) {
  const auto m = xa_obj_b_leaf_meta(bundle);
  if (al_is_null(m)) {
    return dsecs;
  } else {
    return xa_append_fast(
      dsecs,
      al_list(al_list(".alienlf", m, AlMap{}, nullptr, int64_t{1110444096}))
    );
  }
}

/// Push the ELF section header of the optional `.note.alien.leaf` section (SHT_NOTE, no flags, align 4) onto acc.
[[nodiscard]] AlVal xa_be_leaf_elf_note_shdr(auto note, auto nm, auto off, auto acc) {
  if (al_is_null(note)) {
    return acc;
  } else {
    return xa_obj_elf_push_shdr(
      nm,
      int64_t{7},
      int64_t{0},
      int64_t{0},
      off,
      al_len(note),
      int64_t{0},
      int64_t{0},
      int64_t{4},
      int64_t{0},
      acc
    );
  }
}

/// The elements of xs that are not nil (in order).
[[nodiscard]] AlVal xa_be_leaf_drop_nils(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_head(xs))) {
    return xa_be_leaf_drop_nils(al_tail(xs), acc);
  } else {
    return xa_be_leaf_drop_nils(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Decoded per-PC unwind records carried in slot 4 of a `-g` post-pass `extra` vector (ObjBundle field 17; the
/// object's metadata section holds only the Section 6.3 gate payload), or nil.
[[nodiscard]] AlVal xa_be_leaf_extra_recs(auto extra) {
  if (al_is_vec(extra) && (al_len(extra) > int64_t{4}) && al_is_str(al_at_c<4>(extra))) {
    return xa_be_leaf_md_decode(al_at_c<4>(extra));
  } else {
    return nullptr;
  }
}

