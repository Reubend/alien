// [Alien pure view (cpp) | 95 fns, 0 structs | 0 effectful]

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
inline std::string al_format_sexp(const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_air_ra_fast_mark_ec_pairs(auto pairs, auto cross_m);
[[nodiscard]] AlVal xa_air_ra_chk_adj_ecs(auto ecs, auto m);
[[nodiscard]] AlVal xa_air_ra_chk_cls(auto v, auto ccm);
[[nodiscard]] AlVal xa_air_ra_chk_save_slots(auto pairs, auto gc_floor, auto n_gc_slots, auto gc_cap_p, auto owned_m, auto target, auto seen, auto pos, auto errs);
[[nodiscard]] AlVal xa_air_ra_chk_pairs_raw_sizes(auto pairs, auto m);
[[nodiscard]] AlVal xa_air_ra_check_result_core(auto mfn, auto target, auto res, auto pr);
[[nodiscard]] AlVal xa_air_ra_chk_a64_csp_blks(auto blks, auto i, auto n, auto counted_p, auto plan, auto errs);
[[nodiscard]] AlVal xa_air_ra_chk_a64_csp_insts(auto ms, auto i, auto n, auto errs);
[[nodiscard]] AlVal xa_air_ra_chk_plan_has_gc_p(auto plan);
[[nodiscard]] AlVal xa_air_ra_chk_ents_have_gc_p(auto ents);

/// Marks all vregs participating in a block's edge copies as cross-block so the fast allocator assigns them slots.
[[nodiscard]] AlVal xa_air_ra_fast_mark_ecs(auto ecs, auto cross_m) {
  if (al_is_null(ecs)) {
    return cross_m;
  } else {
    const auto pairs = al_nth(int64_t{1}, al_head(ecs));
    return xa_air_ra_fast_mark_ecs(al_tail(ecs), xa_air_ra_fast_mark_ec_pairs(pairs, cross_m));
  }
}

/// Adds both destination and source vregs of edge-copy pairs into the cross-block spill map.
[[nodiscard]] AlVal xa_air_ra_fast_mark_ec_pairs(auto pairs, auto cross_m) {
  if (al_is_null(pairs)) {
    return cross_m;
  } else {
    const auto p = al_head(pairs);
    const auto cm1 = al_put(al_put(cross_m, al_tail(p), true), al_head(p), true);
    return xa_air_ra_fast_mark_ec_pairs(al_tail(pairs), cm1);
  }
}

/// Single-pass O(N) use scanner detecting cross-block, safepoint-crossing, and call-crossing vregs without liveness fixpoint.
[[nodiscard]] AlVal xa_air_ra_fast_scan_uses(auto uses, auto ipos, auto bid, auto sp_cnt, auto call_cnt, auto def_blk, auto cross_m, auto sp_cross_m, auto call_cross_m, auto def_sp_m, auto def_call_m, auto fixed_m, auto spans) {
  if (al_is_null(uses)) {
    return al_list(cross_m, sp_cross_m, call_cross_m, fixed_m, spans);
  } else {
    const auto u = al_head(uses);
    const auto vid = al_at_c<1>(u);
    const auto con = al_at_c<2>(u);
    const auto db = al_get(def_blk, vid);
    const auto cross_p = (al_is_null(db) || (!(db == bid)));
    const auto cm1 = al_if(al_truthy(cross_p), [&]() { return al_put(cross_m, vid, true); }, [&]() { return cross_m; });
    const auto dsp = al_get(def_sp_m, vid);
    const auto dc = al_get(def_call_m, vid);
    const auto spm1 = al_if(((!al_is_null(dsp)) && (sp_cnt > dsp)), [&]() { return al_put(sp_cross_m, vid, true); }, [&]() { return sp_cross_m; });
    const auto clm1 = al_if(((!al_is_null(dc)) && (call_cnt > dc)), [&]() { return al_put(call_cross_m, vid, true); }, [&]() { return call_cross_m; });
    const auto fm1 = al_if((al_is_pair(con) && al_eq(al_head(con), al_sym("fixed")) && (!(al_has(fixed_m, vid)))), [&]() { return al_put(fixed_m, vid, al_nth(int64_t{1}, con)); }, [&]() { return fixed_m; });
    const auto sp1 = xa_air_ra_iv_extend_span(vid, ipos, spans);
    return xa_air_ra_fast_scan_uses(
      al_tail(uses),
      ipos,
      bid,
      sp_cnt,
      call_cnt,
      def_blk,
      cm1,
      spm1,
      clm1,
      def_sp_m,
      def_call_m,
      fm1,
      sp1
    );
  }
}

/// Single-pass O(N) def scanner recording defining block, safepoint/call counters, arena region, and non-SSA redefinitions.
[[nodiscard]] AlVal xa_air_ra_fast_scan_defs(auto defs, auto ipos, auto bid, auto sp_cnt, auto call_cnt, auto cur_rid, auto def_blk, auto cross_m, auto def_sp_m, auto def_call_m, auto arena_m, auto fixed_m, auto spans) {
  if (al_is_null(defs)) {
    return al_list(def_blk, cross_m, def_sp_m, def_call_m, arena_m, fixed_m, spans);
  } else {
    const auto d = al_head(defs);
    const auto vid = al_at_c<1>(d);
    const auto con = al_at_c<2>(d);
    const auto dpos = al_if(al_eq(con, al_sym("early")), [&]() { return ipos; }, [&]() { return al_fx_add(ipos, int64_t{1}); });
    const auto cm1 = al_if(al_has(def_blk, vid), [&]() { return al_put(cross_m, vid, true); }, [&]() { return cross_m; });
    const auto db1 = al_put(def_blk, vid, bid);
    const auto dsp1 = al_put(def_sp_m, vid, sp_cnt);
    const auto dc1 = al_put(def_call_m, vid, call_cnt);
    const auto am1 = al_if((!al_is_null(cur_rid)), [&]() { return al_put(arena_m, vid, cur_rid); }, [&]() { return arena_m; });
    const auto fm1 = al_if((al_is_pair(con) && al_eq(al_head(con), al_sym("fixed")) && (!(al_has(fixed_m, vid)))), [&]() { return al_put(fixed_m, vid, al_nth(int64_t{1}, con)); }, [&]() { return fixed_m; });
    const auto sp1 = xa_air_ra_iv_extend_span(vid, dpos, spans);
    return xa_air_ra_fast_scan_defs(
      al_tail(defs),
      ipos,
      bid,
      sp_cnt,
      call_cnt,
      cur_rid,
      db1,
      cm1,
      dsp1,
      dc1,
      am1,
      fm1,
      sp1
    );
  }
}

/// Scans one block's instructions in O(N) to gather spans, crossing flags, flag ranges, safepoints, calls, and arena exits.
[[nodiscard]] AlVal xa_air_ra_fast_scan_insts(auto minsts, auto i, auto n, auto blk_start, auto bid, auto id_map, auto sp_cnt, auto call_cnt, auto astk, auto flag_open, auto def_blk, auto cross_m, auto sp_cross_m, auto call_cross_m, auto def_sp_m, auto def_call_m, auto arena_m, auto fixed_m, auto spans, auto fr_acc, auto sp_acc, auto call_acc, auto clob_acc, auto ae_acc, auto fclob_acc) {
  if (i >= n) {
    const auto blk_end = al_fx_add(blk_start, al_fx_mul(int64_t{2}, al_fx_add(n, int64_t{1})));
    const auto fr_acc1 = al_if(al_is_null(flag_open), [&]() { return fr_acc; }, [&]() { return al_cons(al_cons(flag_open, blk_end), fr_acc); });
    return al_list(
      blk_end,
      def_blk,
      cross_m,
      sp_cross_m,
      call_cross_m,
      def_sp_m,
      def_call_m,
      arena_m,
      fixed_m,
      spans,
      fr_acc1,
      sp_acc,
      call_acc,
      clob_acc,
      ae_acc,
      fclob_acc
    );
  } else {
    const auto ipos = al_fx_add(blk_start, al_fx_mul(int64_t{2}, al_fx_add(i, int64_t{1})));
    const auto mi = al_vec_ref(minsts, i);
    const auto uses = al_at_c<1>(mi);
    const auto defs = al_at_c<2>(mi);
    const auto clobs = al_at_c<3>(mi);
    const auto fl = al_at_c<4>(mi);
    const auto tcall_p = al_if(((fl & int64_t{3}) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_v_tailcall_op_p(al_at_c<0>(mi)); });
    const auto sp_p = ((!al_truthy(tcall_p)) && (!((fl & int64_t{1}) == int64_t{0})));
    const auto call_p = ((!al_truthy(tcall_p)) && (!((fl & int64_t{2}) == int64_t{0})));
    const auto fdef_p = (!((fl & int64_t{4}) == int64_t{0}));
    const auto fuse_p = (!((fl & int64_t{8}) == int64_t{0}));
    const auto aenter_p = (!((fl & int64_t{16}) == int64_t{0}));
    const auto aexit_p = (!((fl & int64_t{32}) == int64_t{0}));
    const auto fclob_acc1 = [&]() -> AlVal {
      if ((!al_is_null(flag_open)) &&
        (!al_truthy(fuse_p)) &&
        (al_truthy(fdef_p) || al_truthy(call_p) || al_truthy(xa_air_ra_in_list_p("flags", clobs)))) {
        return al_cons(ipos, fclob_acc);
      } else {
        return fclob_acc;
      }
    }();
    const auto fr_acc1 = al_if((al_truthy(fuse_p) && (!al_is_null(flag_open))), [&]() { return al_cons(al_cons(flag_open, ipos), fr_acc); }, [&]() { return fr_acc; });
    const auto flag_open1 = [&]() -> AlVal {
      if (al_truthy(fdef_p)) {
        return ipos;
      } else if (al_truthy(fuse_p)) {
        return nullptr;
      } else {
        return flag_open;
      }
    }();
    const auto ur = xa_air_ra_fast_scan_uses(
      uses,
      ipos,
      bid,
      sp_cnt,
      call_cnt,
      def_blk,
      cross_m,
      sp_cross_m,
      call_cross_m,
      def_sp_m,
      def_call_m,
      fixed_m,
      spans
    );
    const auto cross1 = al_nth(int64_t{0}, ur);
    const auto sp_cross1 = al_nth(int64_t{1}, ur);
    const auto call_cross1 = al_nth(int64_t{2}, ur);
    const auto fixed1 = al_nth(int64_t{3}, ur);
    const auto spans1 = al_nth(int64_t{4}, ur);
    const auto sp_cnt1 = al_if(al_truthy(sp_p), [&]() { return al_fx_add(sp_cnt, int64_t{1}); }, [&]() { return sp_cnt; });
    const auto call_cnt1 = al_if(al_truthy(call_p), [&]() { return al_fx_add(call_cnt, int64_t{1}); }, [&]() { return call_cnt; });
    const auto closing_rid = al_if((al_truthy(aexit_p) && al_is_pair(astk)), [&]() { return al_head(astk); }, [&]() { return nullptr; });
    const auto astk_after_exit = al_if((al_truthy(aexit_p) && al_is_pair(astk)), [&]() { return al_tail(astk); }, [&]() { return astk; });
    const auto def_rid = al_if(al_is_pair(astk_after_exit), [&]() { return al_head(astk_after_exit); }, [&]() { return nullptr; });
    const auto dr = xa_air_ra_fast_scan_defs(
      defs,
      ipos,
      bid,
      sp_cnt1,
      call_cnt1,
      def_rid,
      def_blk,
      cross1,
      def_sp_m,
      def_call_m,
      arena_m,
      fixed1,
      spans1
    );
    const auto def_blk1 = al_nth(int64_t{0}, dr);
    const auto cross2 = al_nth(int64_t{1}, dr);
    const auto def_sp1 = al_nth(int64_t{2}, dr);
    const auto def_call1 = al_nth(int64_t{3}, dr);
    const auto arena1 = al_nth(int64_t{4}, dr);
    const auto fixed2 = al_nth(int64_t{5}, dr);
    const auto spans2 = al_nth(int64_t{6}, dr);
    const auto astk_next = [&]() -> AlVal {
      if (al_truthy(aenter_p)) {
        const auto rid0 = al_get(id_map, xa_air_ra_arena_id_key(bid, i));
        return al_cons(al_if(al_is_null(rid0), [&]() { return int64_t{1}; }, [&]() { return rid0; }), astk_after_exit);
      } else {
        return astk_after_exit;
      }
    }();
    const auto sp_acc1 = al_if(al_truthy(sp_p), [&]() { return al_cons(ipos, sp_acc); }, [&]() { return sp_acc; });
    const auto call_acc1 = al_if(al_truthy(call_p), [&]() { return al_cons(ipos, call_acc); }, [&]() { return call_acc; });
    const auto clob_acc1 = al_if(al_is_null(clobs), [&]() { return clob_acc; }, [&]() { return al_cons(al_cons(ipos, clobs), clob_acc); });
    const auto ae_acc1 = al_if(al_truthy(aexit_p), [&]() { return al_cons(al_list(ipos, xa_air_ra_liv_opnds_vids(defs, nullptr), closing_rid), ae_acc); }, [&]() { return ae_acc; });
    return xa_air_ra_fast_scan_insts(
      minsts,
      al_fx_add(i, int64_t{1}),
      n,
      blk_start,
      bid,
      id_map,
      sp_cnt1,
      call_cnt1,
      astk_next,
      flag_open1,
      def_blk1,
      cross2,
      sp_cross1,
      call_cross1,
      def_sp1,
      def_call1,
      arena1,
      fixed2,
      spans2,
      fr_acc1,
      sp_acc1,
      call_acc1,
      clob_acc1,
      ae_acc1,
      fclob_acc1
    );
  }
}

/// Marks block parameters as cross-block (forcing dedicated slots) and records their entry spans and arena region.
[[nodiscard]] AlVal xa_air_ra_fast_scan_params(auto params, auto bid, auto sp_cnt, auto call_cnt, auto blk_start, auto in_rid, auto def_blk, auto cross_m, auto def_sp_m, auto def_call_m, auto arena_m, auto spans) {
  if (al_is_null(params)) {
    return al_list(def_blk, cross_m, def_sp_m, def_call_m, arena_m, spans);
  } else {
    const auto vid = al_head(params);
    const auto sp1 = xa_air_ra_iv_extend_span(
      vid,
      blk_start,
      xa_air_ra_iv_extend_span(vid, al_fx_add(blk_start, int64_t{1}), spans)
    );
    return xa_air_ra_fast_scan_params(
      al_tail(params),
      bid,
      sp_cnt,
      call_cnt,
      blk_start,
      in_rid,
      al_put(def_blk, vid, bid),
      al_put(cross_m, vid, true),
      al_put(def_sp_m, vid, sp_cnt),
      al_put(def_call_m, vid, call_cnt),
      al_if((!al_is_null(in_rid)), [&]() { return al_put(arena_m, vid, in_rid); }, [&]() { return arena_m; }),
      sp1
    );
  }
}

/// Walks blocks in RPO order to collect all single-pass metadata needed by the O(N) fast allocator.
[[nodiscard]] AlVal xa_air_ra_fast_scan_blks(auto blks, auto ord, auto id_map, auto arena_in, auto cur_pos, auto def_blk, auto cross_m, auto sp_cross_m, auto call_cross_m, auto def_sp_m, auto def_call_m, auto arena_m, auto fixed_m, auto spans, auto fr_acc, auto sp_acc, auto call_acc, auto clob_acc, auto ae_acc, auto fclob_acc, auto blk_spans) {
  if (al_is_null(ord)) {
    return al_list(
      def_blk,
      cross_m,
      sp_cross_m,
      call_cross_m,
      arena_m,
      fixed_m,
      spans,
      al_reverse(fr_acc),
      al_reverse(sp_acc),
      al_reverse(call_acc),
      al_reverse(clob_acc),
      al_reverse(ae_acc),
      al_reverse(fclob_acc),
      blk_spans
    );
  } else {
    const auto bid = al_head(ord);
    const auto blk = al_vec_ref(blks, bid);
    const auto blk_start = cur_pos;
    const auto astk = al_get(arena_in, bid);
    const auto in_rid = al_if(al_is_pair(astk), [&]() { return al_head(astk); }, [&]() { return nullptr; });
    const auto pr = xa_air_ra_fast_scan_params(
      al_at_c<3>(blk),
      bid,
      int64_t{0},
      int64_t{0},
      blk_start,
      in_rid,
      def_blk,
      cross_m,
      def_sp_m,
      def_call_m,
      arena_m,
      spans
    );
    const auto cm1 = xa_air_ra_fast_mark_ecs(al_at_c<6>(blk), al_nth(int64_t{1}, pr));
    const auto minsts = al_at_c<4>(blk);
    const auto ir = xa_air_ra_fast_scan_insts(
      minsts,
      int64_t{0},
      al_len(minsts),
      blk_start,
      bid,
      id_map,
      int64_t{0},
      int64_t{0},
      astk,
      nullptr,
      al_nth(int64_t{0}, pr),
      cm1,
      sp_cross_m,
      call_cross_m,
      al_nth(int64_t{2}, pr),
      al_nth(int64_t{3}, pr),
      al_nth(int64_t{4}, pr),
      fixed_m,
      al_nth(int64_t{5}, pr),
      fr_acc,
      sp_acc,
      call_acc,
      clob_acc,
      ae_acc,
      fclob_acc
    );
    const auto blk_end = al_nth(int64_t{0}, ir);
    const auto bs1 = al_put(blk_spans, bid, al_cons(blk_start, blk_end));
    return xa_air_ra_fast_scan_blks(
      blks,
      al_tail(ord),
      id_map,
      arena_in,
      blk_end,
      al_nth(int64_t{1}, ir),
      al_nth(int64_t{2}, ir),
      al_nth(int64_t{3}, ir),
      al_nth(int64_t{4}, ir),
      al_nth(int64_t{5}, ir),
      al_nth(int64_t{6}, ir),
      al_nth(int64_t{7}, ir),
      al_nth(int64_t{8}, ir),
      al_nth(int64_t{9}, ir),
      al_nth(int64_t{10}, ir),
      al_nth(int64_t{11}, ir),
      al_nth(int64_t{12}, ir),
      al_nth(int64_t{13}, ir),
      al_nth(int64_t{14}, ir),
      al_nth(int64_t{15}, ir),
      bs1
    );
  }
}

/// Pops the next unclobbered local scratch/FP register from a block's per-block register pool.
[[nodiscard]] AlVal xa_air_ra_fast_pick_local(auto pool, auto s, auto e, auto clob_map) {
  if (al_is_null(pool)) {
    return nullptr;
  } else {
    const auto r = al_head(pool);
    if (al_truthy(xa_air_ra_reg_clobbered_p(r, s, e, clob_map))) {
      return xa_air_ra_fast_pick_local(al_tail(pool), s, e, clob_map);
    } else {
      return al_cons(r, al_tail(pool));
    }
  }
}

/// Assigns dedicated spill slots to cross-block/safepoint/call vregs and unique per-block scratch/FP regs to block-local vregs.
[[nodiscard]] AlVal xa_air_ra_fast_assign_safe(auto vregs, auto i, auto n, auto target, auto cross_m, auto sp_cross_m, auto call_cross_m, auto arena_m, auto fixed_m, auto spans, auto def_blk, auto clob_map, auto allow_gc_p, auto loc_map, auto gc_next, auto raw_next, auto raw_sizes, auto iv_acc, auto blk_pools) {
  if (i >= n) {
    return al_list(loc_map, gc_next, raw_next, raw_sizes, al_reverse(iv_acc));
  } else {
    const auto vr = al_vec_ref(vregs, i);
    const auto vid = al_at_c<0>(vr);
    const auto rep = al_at_c<2>(vr);
    const auto rk = xa_air_ra_rep_kind(rep);
    const auto sph = al_get(spans, vid);
    const auto s = al_if(al_is_null(sph), [&]() { return int64_t{-1}; }, [&]() { return al_head(sph); });
    const auto e = al_if(al_is_null(sph), [&]() { return int64_t{-1}; }, [&]() { return al_tail(sph); });
    const auto cross_blk_p = al_has(cross_m, vid);
    const auto cross_sp_p = al_or(cross_blk_p, [&]() -> AlVal { return al_has(sp_cross_m, vid); });
    const auto cross_call_p = al_or(cross_blk_p, [&]() -> AlVal { return al_has(call_cross_m, vid); });
    const auto ab_rid = al_get(arena_m, vid);
    const auto fixed = al_get(fixed_m, vid);
    const auto iv = std::vector<AlVal>{
      vid,
      rep,
      s,
      e,
      cross_sp_p,
      cross_call_p,
      fixed,
      nullptr,
      ab_rid,
      cross_blk_p,
      nullptr,
      al_sym("span"),
    };
    const auto my_blk0 = al_get(def_blk, vid);
    const auto my_blk = al_if(al_is_null(my_blk0), [&]() { return int64_t{-1}; }, [&]() { return my_blk0; });
    const auto ph = al_get(blk_pools, my_blk);
    const auto lscr = al_if(al_is_null(ph), [&]() { return xa_air_ra_tgt_scratch(target); }, [&]() { return al_head(ph); });
    const auto lfp = al_if(al_is_null(ph), [&]() { return xa_air_ra_tgt_fp(target); }, [&]() { return al_tail(ph); });
    if (al_truthy(cross_blk_p) ||
      al_truthy(cross_sp_p) ||
      al_truthy(cross_call_p) ||
      (s < int64_t{0})) {
      if (al_truthy(allow_gc_p) && al_eq(rk, al_sym("val"))) {
        return xa_air_ra_fast_assign_safe(
          vregs,
          al_fx_add(i, int64_t{1}),
          n,
          target,
          cross_m,
          sp_cross_m,
          call_cross_m,
          arena_m,
          fixed_m,
          spans,
          def_blk,
          clob_map,
          allow_gc_p,
          al_put(loc_map, vid, al_list(al_sym("gc-slot"), gc_next)),
          al_fx_add(gc_next, int64_t{1}),
          raw_next,
          raw_sizes,
          al_cons(iv, iv_acc),
          blk_pools
        );
      } else {
        const auto sz = (al_eq(rk, al_sym("simd")) ? int64_t{16} : int64_t{8});
        return xa_air_ra_fast_assign_safe(
          vregs,
          al_fx_add(i, int64_t{1}),
          n,
          target,
          cross_m,
          sp_cross_m,
          call_cross_m,
          arena_m,
          fixed_m,
          spans,
          def_blk,
          clob_map,
          allow_gc_p,
          al_put(loc_map, vid, al_list(al_sym("raw-slot"), raw_next)),
          gc_next,
          al_fx_add(raw_next, int64_t{1}),
          al_put(raw_sizes, raw_next, sz),
          al_cons(iv, iv_acc),
          blk_pools
        );
      }
    } else if (al_eq(rk, al_sym("fp")) || al_eq(rk, al_sym("simd"))) {
      const auto pick = xa_air_ra_fast_pick_local(lfp, s, e, clob_map);
      if (!al_is_null(pick)) {
        return xa_air_ra_fast_assign_safe(
          vregs,
          al_fx_add(i, int64_t{1}),
          n,
          target,
          cross_m,
          sp_cross_m,
          call_cross_m,
          arena_m,
          fixed_m,
          spans,
          def_blk,
          clob_map,
          allow_gc_p,
          al_put(loc_map, vid, al_head(pick)),
          gc_next,
          raw_next,
          raw_sizes,
          al_cons(iv, iv_acc),
          al_put(blk_pools, my_blk, al_cons(lscr, al_tail(pick)))
        );
      } else {
        const auto sz = (al_eq(rk, al_sym("simd")) ? int64_t{16} : int64_t{8});
        return xa_air_ra_fast_assign_safe(
          vregs,
          al_fx_add(i, int64_t{1}),
          n,
          target,
          cross_m,
          sp_cross_m,
          call_cross_m,
          arena_m,
          fixed_m,
          spans,
          def_blk,
          clob_map,
          allow_gc_p,
          al_put(loc_map, vid, al_list(al_sym("raw-slot"), raw_next)),
          gc_next,
          al_fx_add(raw_next, int64_t{1}),
          al_put(raw_sizes, raw_next, sz),
          al_cons(iv, iv_acc),
          blk_pools
        );
      }
    } else {
      const auto pick = xa_air_ra_fast_pick_local(lscr, s, e, clob_map);
      if (!al_is_null(pick)) {
        return xa_air_ra_fast_assign_safe(
          vregs,
          al_fx_add(i, int64_t{1}),
          n,
          target,
          cross_m,
          sp_cross_m,
          call_cross_m,
          arena_m,
          fixed_m,
          spans,
          def_blk,
          clob_map,
          allow_gc_p,
          al_put(loc_map, vid, al_head(pick)),
          gc_next,
          raw_next,
          raw_sizes,
          al_cons(iv, iv_acc),
          al_put(blk_pools, my_blk, al_cons(al_tail(pick), lfp))
        );
      } else if (al_truthy(allow_gc_p) && al_eq(rk, al_sym("val"))) {
        return xa_air_ra_fast_assign_safe(
          vregs,
          al_fx_add(i, int64_t{1}),
          n,
          target,
          cross_m,
          sp_cross_m,
          call_cross_m,
          arena_m,
          fixed_m,
          spans,
          def_blk,
          clob_map,
          allow_gc_p,
          al_put(loc_map, vid, al_list(al_sym("gc-slot"), gc_next)),
          al_fx_add(gc_next, int64_t{1}),
          raw_next,
          raw_sizes,
          al_cons(iv, iv_acc),
          blk_pools
        );
      } else {
        return xa_air_ra_fast_assign_safe(
          vregs,
          al_fx_add(i, int64_t{1}),
          n,
          target,
          cross_m,
          sp_cross_m,
          call_cross_m,
          arena_m,
          fixed_m,
          spans,
          def_blk,
          clob_map,
          allow_gc_p,
          al_put(loc_map, vid, al_list(al_sym("raw-slot"), raw_next)),
          gc_next,
          al_fx_add(raw_next, int64_t{1}),
          al_put(raw_sizes, raw_next, int64_t{8}),
          al_cons(iv, iv_acc),
          blk_pools
        );
      }
    }
  }
}

/// Strict O(N) fallback/sandbox register allocator requiring no backward liveness iteration while preserving all GC/ABI invariants.
[[nodiscard]] AlVal xa_air_ra_allocate_fast_opts(auto mfn, auto target, auto need_moves_p) {
  const auto blks = al_at_c<3>(mfn);
  const auto vregs = al_at_c<2>(mfn);
  const auto order = xa_air_ra_lin_order(mfn);
  const auto acfg = xa_air_ra_compute_arena_cfg(blks, order);
  const auto id_map = al_head(acfg);
  const auto arena_in = al_tail(acfg);
  const auto scan = xa_air_ra_fast_scan_blks(
    blks,
    order,
    id_map,
    arena_in,
    int64_t{0},
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    AlMap{}
  );
  const auto def_blk = al_nth(int64_t{0}, scan);
  const auto cross_m = al_nth(int64_t{1}, scan);
  const auto sp_cross_m = al_nth(int64_t{2}, scan);
  const auto call_cross_m = al_nth(int64_t{3}, scan);
  const auto arena_m = al_nth(int64_t{4}, scan);
  const auto fixed_m = al_nth(int64_t{5}, scan);
  const auto spans = al_nth(int64_t{6}, scan);
  const auto fr_list = al_nth(int64_t{7}, scan);
  const auto sp_list = al_nth(int64_t{8}, scan);
  const auto call_list = al_nth(int64_t{9}, scan);
  const auto clob_list = al_nth(int64_t{10}, scan);
  const auto ae_list = al_nth(int64_t{11}, scan);
  const auto fclob_list = al_nth(int64_t{12}, scan);
  const auto blk_spans = al_nth(int64_t{13}, scan);
  const auto clob_map = xa_air_ra_build_clob_map(target, sp_list, call_list, clob_list);
  const auto csps = xa_air_ra_csp_positions(order, blks, blk_spans, nullptr);
  const auto allow_gc_p = xa_air_ra_allow_gc_spill_p(mfn, true, sp_list);
  const auto ares = xa_air_ra_fast_assign_safe(
    vregs,
    int64_t{0},
    al_len(vregs),
    target,
    cross_m,
    sp_cross_m,
    call_cross_m,
    arena_m,
    fixed_m,
    spans,
    def_blk,
    clob_map,
    allow_gc_p,
    AlMap{},
    int64_t{0},
    int64_t{0},
    AlMap{},
    nullptr,
    AlMap{}
  );
  const auto ivs = al_nth(int64_t{4}, ares);
  const auto ivinfo = std::vector<AlVal>{
    al_sym("ra-ivinfo"),
    ivs,
    fr_list,
    sp_list,
    call_list,
    clob_list,
    ae_list,
    blk_spans,
    AlMap{},
    fclob_list,
    csps,
  };
  return xa_air_ra_finalize_frame_and_res_opts(
    al_sym("fast"),
    mfn,
    target,
    order,
    ivinfo,
    ivs,
    al_nth(int64_t{0}, ares),
    al_nth(int64_t{1}, ares),
    al_nth(int64_t{2}, ares),
    al_nth(int64_t{3}, ares),
    nullptr,
    need_moves_p
  );
}

/// Fast O(N) sandbox register allocator entry point with move-list generation enabled.
[[nodiscard]] AlVal xa_air_ra_allocate_fast(auto mfn, auto target) {
  return xa_air_ra_allocate_fast_opts(mfn, target, true);
}

/// Note: val in raw-slot is ONLY permitted when (not counted-p) (leaf/noalloc with zero safepoints & zero catch)
/// Raw values (raw-int/fp/simd) crossing EITHER safepoint OR call may NEVER use scratch or fp!
[[nodiscard]] AlVal xa_air_ra_chk_loc_allowed_p(auto rk, auto cross_sp, auto cross_call, auto counted_p, auto loc, auto target) {
  if (al_eq(rk, al_sym("val"))) {
    if (al_truthy(xa_air_ra_gc_slot_p(loc))) {
      return counted_p;
    } else if (al_truthy(xa_air_ra_raw_slot_p(loc))) {
      return (!al_truthy(counted_p));
    } else if (al_is_str(loc)) {
      const auto cls = xa_air_ra_tgt_reg_class(target, loc);
      if (al_eq(cls, al_sym("root"))) {
        return true;
      } else if (al_eq(cls, al_sym("scratch"))) {
        return ((!al_truthy(cross_sp)) && (!al_truthy(cross_call)));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (al_eq(rk, al_sym("raw-int"))) {
    if (al_truthy(xa_air_ra_raw_slot_p(loc))) {
      return true;
    } else if (al_truthy(xa_air_ra_gc_slot_p(loc))) {
      return nullptr;
    } else if (al_is_str(loc)) {
      const auto cls = xa_air_ra_tgt_reg_class(target, loc);
      if (al_eq(cls, al_sym("rawsave"))) {
        return true;
      } else if (al_eq(cls, al_sym("root"))) {
        return (!al_truthy(counted_p));
      } else if (al_eq(cls, al_sym("scratch"))) {
        return ((!al_truthy(cross_sp)) && (!al_truthy(cross_call)));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (al_eq(rk, al_sym("fp"))) {
    if (al_truthy(xa_air_ra_raw_slot_p(loc))) {
      return true;
    } else if (al_truthy(xa_air_ra_gc_slot_p(loc))) {
      return nullptr;
    } else if (al_is_str(loc)) {
      const auto cls = xa_air_ra_tgt_reg_class(target, loc);
      if (al_eq(cls, al_sym("fpsave"))) {
        return true;
      } else if (al_eq(cls, al_sym("fp"))) {
        return ((!al_truthy(cross_sp)) && (!al_truthy(cross_call)));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (al_eq(rk, al_sym("simd"))) {
    if (al_truthy(xa_air_ra_raw_slot_p(loc))) {
      return true;
    } else if (al_truthy(xa_air_ra_gc_slot_p(loc))) {
      return nullptr;
    } else if (al_is_str(loc)) {
      const auto cls = xa_air_ra_tgt_reg_class(target, loc);
      return (al_eq(cls, al_sym("fp")) && (!al_truthy(cross_sp)) && (!al_truthy(cross_call)));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Builds a set map of physical register names listed in `saved-roots` (unwrapping `(slot . reg)` pairs when counted).
[[nodiscard]] AlVal xa_air_ra_chk_saved_roots_set(auto saved_roots, auto counted_p, auto m) {
  if (al_is_null(saved_roots)) {
    return m;
  } else {
    const auto it = al_head(saved_roots);
    const auto r = al_if((al_truthy(counted_p) && al_is_pair(it)), [&]() { return al_tail(it); }, [&]() { return it; });
    return xa_air_ra_chk_saved_roots_set(al_tail(saved_roots), counted_p, al_put(m, r, true));
  }
}

/// Verifies that every required callee-saved register (e.g. under `has-catch`) is present in the result's saved set.
[[nodiscard]] AlVal xa_air_ra_chk_all_present(auto regs, auto saved_m, auto label, auto errs) {
  if (al_is_null(regs)) {
    return errs;
  } else {
    const auto r = al_head(regs);
    if (!(al_has(saved_m, r))) {
      return xa_air_ra_chk_all_present(
        al_tail(regs),
        saved_m,
        label,
        al_cons(al_cat(label, al_cat(": missing saved reg ", r)), errs)
      );
    } else {
      return xa_air_ra_chk_all_present(al_tail(regs), saved_m, label, errs);
    }
  }
}

/// Verifies exact element-by-element agreement between the result's `loc-vec` and `loc-map`.
[[nodiscard]] AlVal xa_air_ra_chk_loc_vec(auto vregs, auto i, auto n, auto loc_vec, auto loc_map, auto errs) {
  if (i >= n) {
    return errs;
  } else {
    const auto vid = al_at_c<0>(al_vec_ref(vregs, i));
    const auto mloc = al_get(loc_map, vid);
    const auto vloc = al_vec_ref(loc_vec, i);
    if (al_equal(mloc, vloc)) {
      return xa_air_ra_chk_loc_vec(vregs, al_fx_add(i, int64_t{1}), n, loc_vec, loc_map, errs);
    } else {
      return xa_air_ra_chk_loc_vec(
        vregs,
        al_fx_add(i, int64_t{1}),
        n,
        loc_vec,
        loc_map,
        al_cons(al_cat("loc-vec mismatch at index ", al_str(i)), errs)
      );
    }
  }
}

/// Audits every interval for completeness, R1/R2 legality, must-spill, R4 callee-save/GC-slot bounds, clobbers, and overlap buckets.
[[nodiscard]] AlVal xa_air_ra_chk_ivs_loop(auto ivs, auto loc_map, auto target, auto counted_p, auto k_roots, auto n_gc_slots, auto saved_root_m, auto saved_raw_m, auto saved_fp_m, auto clob_map, auto buckets, auto raw_sizes, auto errs) {
  if (al_is_null(ivs)) {
    return al_list(buckets, raw_sizes, errs);
  } else {
    const auto iv = al_head(ivs);
    const auto vid = al_at_c<0>(iv);
    const auto rk = xa_air_ra_rep_kind(al_at_c<1>(iv));
    const auto s = al_at_c<2>(iv);
    const auto e = al_at_c<3>(iv);
    const auto cross_sp = al_at_c<4>(iv);
    const auto cross_call = al_at_c<5>(iv);
    const auto must_spill = al_at_c<9>(iv);
    const auto loc = al_get(loc_map, vid);
    if (al_is_null(loc)) {
      return xa_air_ra_chk_ivs_loop(
        al_tail(ivs),
        loc_map,
        target,
        counted_p,
        k_roots,
        n_gc_slots,
        saved_root_m,
        saved_raw_m,
        saved_fp_m,
        clob_map,
        buckets,
        raw_sizes,
        al_cons(al_cat("missing allocation for vreg ", al_str(vid)), errs)
      );
    } else {
      const auto errs1 = [&]() -> AlVal {
        if (al_is_str(loc) &&
          (al_truthy(xa_air_ra_tgt_is_pinned_p(target, loc)) ||
            al_truthy(xa_air_ra_tgt_is_reserved_p(target, loc)))) {
          return al_cons(al_cat("pinned/reserved reg assigned to vreg ", al_cat(al_str(vid), al_cat(": ", loc))), errs);
        } else {
          return errs;
        }
      }();
      const auto errs2 = al_if((!(al_truthy(xa_air_ra_chk_loc_allowed_p(rk, cross_sp, cross_call, counted_p, loc, target)))), [&]() { return al_cons(al_cat("R1/R2 violation on vreg ", al_cat(al_str(vid), al_cat(" loc=", al_format_sexp(loc)))), errs1); }, [&]() { return errs1; });
      const auto errs3 = al_if((al_truthy(must_spill) && (!al_truthy(xa_air_ra_any_slot_p(loc)))), [&]() { return al_cons(al_cat("catch handler live-in not spilled for vreg ", al_str(vid)), errs2); }, [&]() { return errs2; });
      const auto errs4 = [&]() -> AlVal {
        if (al_is_str(loc)) {
          if (al_truthy(xa_air_ra_tgt_is_root_p(target, loc)) && (!(al_has(saved_root_m, loc)))) {
            return al_cons(al_cat("R4 violation: used root reg not in saved-roots: ", loc), errs3);
          } else if (al_truthy(xa_air_ra_tgt_is_rawsave_p(target, loc)) && (!(al_has(saved_raw_m, loc)))) {
            return al_cons(al_cat("used rawsave reg not in saved-rawsave: ", loc), errs3);
          } else if (al_truthy(xa_air_ra_tgt_is_fpsave_p(target, loc)) && (!(al_has(saved_fp_m, loc)))) {
            return al_cons(al_cat("used fpsave reg not in saved-fpsave: ", loc), errs3);
          } else {
            return errs3;
          }
        } else {
          return errs3;
        }
      }();
      const auto errs5 = [&]() -> AlVal {
        if (al_truthy(xa_air_ra_gc_slot_p(loc)) &&
          ((!al_truthy(counted_p)) ||
            (al_nth(int64_t{1}, loc) < k_roots) ||
            (al_nth(int64_t{1}, loc) >= n_gc_slots))) {
          return al_cons(al_cat("R4 violation: gc-slot out of range or collides with saved-roots: ", al_format_sexp(loc)), errs4);
        } else {
          return errs4;
        }
      }();
      const auto errs6 = [&]() -> AlVal {
        if (al_is_str(loc) &&
          (s >= int64_t{0}) &&
          al_truthy(xa_air_ra_iv_clobbered_p(loc, iv, clob_map))) {
          return al_cons(al_cat("clobber violation on vreg ", al_cat(al_str(vid), al_cat(" reg=", loc))), errs5);
        } else {
          return errs5;
        }
      }();
      const auto raw_sizes1 = [&]() -> AlVal {
        if (al_truthy(xa_air_ra_raw_slot_p(loc))) {
          const auto slot = al_nth(int64_t{1}, loc);
          const auto sz = (al_eq(rk, al_sym("simd")) ? int64_t{16} : int64_t{8});
          const auto prev_sz0 = al_get(raw_sizes, slot);
          const auto prev_sz = al_if(al_is_null(prev_sz0), [&]() { return int64_t{0}; }, [&]() { return prev_sz0; });
          if (sz > prev_sz) {
            return al_put(raw_sizes, slot, sz);
          } else {
            return raw_sizes;
          }
        } else {
          return raw_sizes;
        }
      }();
      const auto buckets1 = [&]() -> AlVal {
        if ((s >= int64_t{0}) && (!al_is_str(loc))) {
          const auto cur = al_get(buckets, loc);
          return al_put(buckets, loc, al_cons(iv, cur));
        } else {
          return buckets;
        }
      }();
      return xa_air_ra_chk_ivs_loop(
        al_tail(ivs),
        loc_map,
        target,
        counted_p,
        k_roots,
        n_gc_slots,
        saved_root_m,
        saved_raw_m,
        saved_fp_m,
        clob_map,
        buckets1,
        raw_sizes1,
        errs6
      );
    }
  }
}

/// Filters `act` down to intervals still unexpired at `s` (`end >= s`, order unimportant for set-wise checks).
// local
[[nodiscard]] AlVal xa_air_ra_chk_act_live(auto act, int64_t s, auto acc) {
  if (al_is_null(act)) {
    return acc;
  } else if (al_at_c<3>(al_head(act)) >= s) {
    return xa_air_ra_chk_act_live(al_tail(act), s, al_cons(al_head(act), acc));
  } else {
    return xa_air_ra_chk_act_live(al_tail(act), s, acc);
  }
}

/// Checks `cur` (ranges `crs`) against every unexpired interval in `act` for exact range overlap on `loc`.
// local
[[nodiscard]] AlVal xa_air_ra_chk_act_errs(auto act, auto cur, auto crs, auto loc, auto adj_m, auto ccm, auto errs) {
  if (al_is_null(act)) {
    return errs;
  } else {
    const auto p = al_head(act);
    const auto ov = al_and(
      xa_air_ra_ranges_meet_p(xa_air_ra_iv_ranges(p), crs),
      [&]() -> AlVal {
        return ((!((al_at_c<2>(cur) == al_at_c<3>(p)) &&
            al_has(adj_m, al_cons(al_at_c<0>(cur), al_at_c<0>(p))))) &&
          (!((!al_is_null(ccm)) &&
            (xa_air_ra_chk_cls(al_at_c<0>(cur), ccm) == xa_air_ra_chk_cls(al_at_c<0>(p), ccm)))));
      }
    );
    return xa_air_ra_chk_act_errs(
      al_tail(act),
      cur,
      crs,
      loc,
      adj_m,
      ccm,
      al_if(al_truthy(ov), [&]() { return al_cons(al_cat("overlap at loc ", al_cat(al_format_sexp(loc), al_cat(" between vregs ", al_cat(al_str(al_at_c<0>(p)), al_cat(" and ", al_str(al_at_c<0>(cur))))))), errs); }, [&]() { return errs; })
    );
  }
}

/// Checks a location's start-sorted interval list for exact live-range overlaps (tolerating edge-copy touches and copy classes).
[[nodiscard]] AlVal xa_air_ra_chk_bucket_sorted(auto sorted_ivs, auto act, auto loc, auto adj_m, auto ccm, auto errs) {
  if (al_is_null(sorted_ivs)) {
    return errs;
  } else {
    const auto cur = al_head(sorted_ivs);
    const auto act1 = xa_air_ra_chk_act_live(act, al_at_c<2>(cur), nullptr);
    const auto errs1 = xa_air_ra_chk_act_errs(act1, cur, xa_air_ra_iv_ranges(cur), loc, adj_m, ccm, errs);
    return xa_air_ra_chk_bucket_sorted(
      al_tail(sorted_ivs),
      al_cons(cur, act1),
      loc,
      adj_m,
      ccm,
      errs1
    );
  }
}

/// Collects `(param . source)` pairs of every block's edge copies (self-copies skipped).
[[nodiscard]] AlVal xa_air_ra_chk_adj_pairs(auto pairs, auto m) {
  if (al_is_null(pairs)) {
    return m;
  } else if (al_head(al_head(pairs)) == al_tail(al_head(pairs))) {
    return xa_air_ra_chk_adj_pairs(al_tail(pairs), m);
  } else {
    return xa_air_ra_chk_adj_pairs(
      al_tail(pairs),
      al_put(m, al_cons(al_head(al_head(pairs)), al_tail(al_head(pairs))), true)
    );
  }
}

/// Builds the `(param . source)` edge-copy pair set over all blocks.
[[nodiscard]] AlVal xa_air_ra_chk_adj_blks(auto blks, auto i, auto n, auto m) {
  if (i >= n) {
    return m;
  } else {
    return xa_air_ra_chk_adj_blks(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_ra_chk_adj_ecs(al_at_c<6>(al_vec_ref(blks, i)), m)
    );
  }
}

/// Adds one block's edge-copy lists to the pair set.
[[nodiscard]] AlVal xa_air_ra_chk_adj_ecs(auto ecs, auto m) {
  if (al_is_null(ecs)) {
    return m;
  } else {
    return xa_air_ra_chk_adj_ecs(
      al_tail(ecs),
      xa_air_ra_chk_adj_pairs(al_nth(int64_t{1}, al_head(ecs)), m)
    );
  }
}

/// Runs non-overlap verification across every physical register and stack slot bucket.
[[nodiscard]] AlVal xa_air_ra_chk_all_buckets(auto keys, auto buckets, auto adj_m, auto ccm, auto errs) {
  if (al_is_null(keys)) {
    return errs;
  } else {
    const auto loc = al_head(keys);
    const auto sorted = xa_air_ra_sort(al_get(buckets, loc), al_sym("iv-start"));
    return xa_air_ra_chk_all_buckets(
      al_tail(keys),
      buckets,
      adj_m,
      ccm,
      xa_air_ra_chk_bucket_sorted(sorted, nullptr, loc, adj_m, ccm, errs)
    );
  }
}

/// Verifies that counted-frame `saved-roots` occupy contiguous GC slot indices `0..k-1` in order.
[[nodiscard]] AlVal xa_air_ra_chk_saved_root_slots_order(auto saved_roots, auto idx, auto errs) {
  if (al_is_null(saved_roots)) {
    return errs;
  } else {
    const auto it = al_head(saved_roots);
    if (al_is_pair(it) && (al_head(it) == idx)) {
      return xa_air_ra_chk_saved_root_slots_order(
        al_tail(saved_roots),
        al_fx_add(idx, int64_t{1}),
        errs
      );
    } else {
      return xa_air_ra_chk_saved_root_slots_order(
        al_tail(saved_roots),
        al_fx_add(idx, int64_t{1}),
        al_cons(al_cat("R4 violation: saved-root slot mismatch at index ", al_str(idx)), errs)
      );
    }
  }
}

/// Verifies that every pre/post move emitted inside a live hardware condition-flag range is marked `mov-noflags`.
[[nodiscard]] AlVal xa_air_ra_chk_moves_flags(auto moves, auto flag_ranges, auto errs) {
  if (al_is_null(moves)) {
    return errs;
  } else {
    const auto mv = al_head(moves);
    const auto pos = al_nth(int64_t{0}, mv);
    const auto kind = al_nth(int64_t{2}, mv);
    const auto in_fl_flag = al_nth(int64_t{5}, mv);
    const auto flav = al_nth(int64_t{6}, mv);
    const auto is_pre = (al_eq(kind, al_sym("reload")) ||
      al_eq(kind, al_sym("fixup-in")) ||
      al_eq(kind, al_sym("tied-copy")));
    const auto need_noflags = al_if(al_truthy(is_pre), [&]() { return xa_air_ra_in_flag_pre_p(pos, flag_ranges); }, [&]() { return xa_air_ra_in_flag_post_p(pos, flag_ranges); });
    if (al_truthy(need_noflags) &&
      ((!al_truthy(in_fl_flag)) || (!(al_eq(flav, al_sym("mov-noflags")))))) {
      return xa_air_ra_chk_moves_flags(
        al_tail(moves),
        flag_ranges,
        al_cons(al_cat("flag-liveness violation at pos ", al_str(pos)), errs)
      );
    } else {
      return xa_air_ra_chk_moves_flags(al_tail(moves), flag_ranges, errs);
    }
  }
}

/// Reports any MIR instruction recorded as illegally clobbering hardware flags inside an open flag-live range.
[[nodiscard]] AlVal xa_air_ra_chk_flag_clobs(auto fclobs, auto errs) {
  if (al_is_null(fclobs)) {
    return errs;
  } else {
    return xa_air_ra_chk_flag_clobs(
      al_tail(fclobs),
      al_cons(al_cat("flag-clobbering MIR op inside flag-live range at pos ", al_str(al_head(fclobs))), errs)
    );
  }
}

/// Index moves by (list pos vid kind) for O(1) lookup of fixup-in / fixup-out / tied-copy
[[nodiscard]] AlVal xa_air_ra_chk_index_moves(auto moves, auto m) {
  if (al_is_null(moves)) {
    return m;
  } else {
    const auto mv = al_head(moves);
    const auto k = al_list(al_nth(int64_t{0}, mv), al_nth(int64_t{1}, mv), al_nth(int64_t{2}, mv));
    return xa_air_ra_chk_index_moves(al_tail(moves), al_put(m, k, mv));
  }
}

/// Verifies that every fixed-register use constraint is either directly satisfied or backed by a matching `fixup-in` move.
[[nodiscard]] AlVal xa_air_ra_chk_inst_uses_con(auto uses, auto ipos, auto loc_map, auto mv_map, auto errs) {
  if (al_is_null(uses)) {
    return errs;
  } else {
    const auto u = al_head(uses);
    const auto vid = al_at_c<1>(u);
    const auto con = al_at_c<2>(u);
    if (al_is_pair(con) && al_eq(al_head(con), al_sym("fixed"))) {
      const auto preg = al_nth(int64_t{1}, con);
      const auto loc = al_get(loc_map, vid);
      if (al_equal(loc, preg)) {
        return xa_air_ra_chk_inst_uses_con(al_tail(uses), ipos, loc_map, mv_map, errs);
      } else {
        const auto mv = al_get(mv_map, al_list(ipos, vid, al_sym("fixup-in")));
        if ((!al_is_null(mv)) &&
          al_equal(al_nth(int64_t{3}, mv), preg) &&
          al_equal(al_nth(int64_t{4}, mv), loc)) {
          return xa_air_ra_chk_inst_uses_con(al_tail(uses), ipos, loc_map, mv_map, errs);
        } else {
          return xa_air_ra_chk_inst_uses_con(
            al_tail(uses),
            ipos,
            loc_map,
            mv_map,
            al_cons(al_cat("fixed use constraint unlowered for vreg ", al_cat(al_str(vid), al_cat(" at pos ", al_str(ipos)))), errs)
          );
        }
      }
    } else {
      return xa_air_ra_chk_inst_uses_con(al_tail(uses), ipos, loc_map, mv_map, errs);
    }
  }
}

/// Verifies that every fixed or tied def constraint is either directly satisfied or backed by a matching `fixup-out`/`tied-copy` move.
[[nodiscard]] AlVal xa_air_ra_chk_inst_defs_con(auto defs, auto uses, auto ipos, auto loc_map, auto mv_map, auto errs) {
  if (al_is_null(defs)) {
    return errs;
  } else {
    const auto d = al_head(defs);
    const auto dvid = al_at_c<1>(d);
    const auto con = al_at_c<2>(d);
    const auto dpos = al_if(al_eq(con, al_sym("early")), [&]() { return ipos; }, [&]() { return al_fx_add(ipos, int64_t{1}); });
    const auto dloc = al_get(loc_map, dvid);
    if (al_is_pair(con) && al_eq(al_head(con), al_sym("fixed"))) {
      const auto preg = al_nth(int64_t{1}, con);
      if (al_equal(dloc, preg)) {
        return xa_air_ra_chk_inst_defs_con(al_tail(defs), uses, ipos, loc_map, mv_map, errs);
      } else {
        const auto mv = al_get(mv_map, al_list(dpos, dvid, al_sym("fixup-out")));
        if ((!al_is_null(mv)) &&
          al_equal(al_nth(int64_t{3}, mv), dloc) &&
          al_equal(al_nth(int64_t{4}, mv), preg)) {
          return xa_air_ra_chk_inst_defs_con(al_tail(defs), uses, ipos, loc_map, mv_map, errs);
        } else {
          return xa_air_ra_chk_inst_defs_con(
            al_tail(defs),
            uses,
            ipos,
            loc_map,
            mv_map,
            al_cons(al_cat("fixed def constraint unlowered for vreg ", al_cat(al_str(dvid), al_cat(" at pos ", al_str(dpos)))), errs)
          );
        }
      }
    } else if (al_is_pair(con) && al_eq(al_head(con), al_sym("tied")) && al_is_pair(al_tail(con))) {
      const auto uidx = al_nth(int64_t{1}, con);
      if (al_is_int(uidx) && (uidx >= int64_t{0}) && (uidx < xa_list_len(uses))) {
        const auto uvid = al_at_c<1>(al_nth(uidx, uses));
        const auto uloc = al_get(loc_map, uvid);
        if (al_equal(dloc, uloc)) {
          return xa_air_ra_chk_inst_defs_con(al_tail(defs), uses, ipos, loc_map, mv_map, errs);
        } else {
          const auto mv = al_get(mv_map, al_list(ipos, dvid, al_sym("tied-copy")));
          if ((!al_is_null(mv)) &&
            al_equal(al_nth(int64_t{3}, mv), dloc) &&
            al_equal(al_nth(int64_t{4}, mv), uloc)) {
            return xa_air_ra_chk_inst_defs_con(al_tail(defs), uses, ipos, loc_map, mv_map, errs);
          } else {
            return xa_air_ra_chk_inst_defs_con(
              al_tail(defs),
              uses,
              ipos,
              loc_map,
              mv_map,
              al_cons(al_cat("tied def constraint unlowered for vreg ", al_cat(al_str(dvid), al_cat(" at pos ", al_str(ipos)))), errs)
            );
          }
        }
      } else {
        return xa_air_ra_chk_inst_defs_con(al_tail(defs), uses, ipos, loc_map, mv_map, errs);
      }
    } else {
      return xa_air_ra_chk_inst_defs_con(al_tail(defs), uses, ipos, loc_map, mv_map, errs);
    }
  }
}

/// Audits operand constraint satisfaction across every instruction in one basic block.
[[nodiscard]] AlVal xa_air_ra_chk_constraints_insts(auto minsts, auto i, auto n, auto bstart, auto loc_map, auto mv_map, auto errs) {
  if (i >= n) {
    return errs;
  } else {
    const auto ipos = al_fx_add(bstart, al_fx_mul(int64_t{2}, al_fx_add(i, int64_t{1})));
    const auto mi = al_vec_ref(minsts, i);
    const auto uses = al_at_c<1>(mi);
    const auto defs = al_at_c<2>(mi);
    [[maybe_unused]] const auto _x_th_1 = errs;
    [[maybe_unused]] const auto _x_th_2 = xa_air_ra_chk_inst_uses_con(uses, ipos, loc_map, mv_map, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_ra_chk_inst_defs_con(defs, uses, ipos, loc_map, mv_map, _x_th_2);
    return xa_air_ra_chk_constraints_insts(
      minsts,
      al_fx_add(i, int64_t{1}),
      n,
      bstart,
      loc_map,
      mv_map,
      _x_th_3
    );
  }
}

/// Audits operand constraint lowering across all blocks in RPO order.
[[nodiscard]] AlVal xa_air_ra_chk_constraints_blks(auto blks, auto ord, auto blk_spans, auto loc_map, auto mv_map, auto errs) {
  if (al_is_null(ord)) {
    return errs;
  } else {
    const auto bid = al_head(ord);
    const auto blk = al_vec_ref(blks, bid);
    const auto bh = al_get(blk_spans, bid);
    const auto bstart = al_if(al_is_null(bh), [&]() { return int64_t{0}; }, [&]() { return al_head(bh); });
    const auto minsts = al_at_c<4>(blk);
    return xa_air_ra_chk_constraints_blks(
      blks,
      al_tail(ord),
      blk_spans,
      loc_map,
      mv_map,
      xa_air_ra_chk_constraints_insts(
        minsts,
        int64_t{0},
        al_len(minsts),
        bstart,
        loc_map,
        mv_map,
        errs
      )
    );
  }
}

/// Looks up the scrub-plan entry corresponding to an `h.arena.exit` linear position.
[[nodiscard]] AlVal xa_air_ra_chk_ae_find(auto ae_pos, auto scrub_plan) {
  if (al_is_null(scrub_plan)) {
    return nullptr;
  } else if (al_nth(int64_t{0}, al_head(scrub_plan)) == ae_pos) {
    return al_head(scrub_plan);
  } else {
    return xa_air_ra_chk_ae_find(ae_pos, al_tail(scrub_plan));
  }
}

/// Reports any dead arena-born root location omitted from an `h.arena.exit` scrub list.
[[nodiscard]] AlVal xa_air_ra_chk_ae_missing(auto expected, auto scrub_m, auto ae_pos, auto errs) {
  if (al_is_null(expected)) {
    return errs;
  } else {
    const auto loc = al_head(expected);
    if (!(al_has(scrub_m, loc))) {
      return xa_air_ra_chk_ae_missing(
        al_tail(expected),
        scrub_m,
        ae_pos,
        al_cons(al_cat("arena-exit scrub missing loc ", al_cat(al_format_sexp(loc), al_cat(" at pos ", al_str(ae_pos)))), errs)
      );
    } else {
      return xa_air_ra_chk_ae_missing(al_tail(expected), scrub_m, ae_pos, errs);
    }
  }
}

/// Reports any `h.arena.exit` scrub entry that would erroneously overwrite a value still live across the exit.
[[nodiscard]] AlVal xa_air_ra_chk_ae_live(auto scrub_locs, auto live_locs, auto ae_pos, auto errs) {
  if (al_is_null(scrub_locs)) {
    return errs;
  } else {
    const auto loc = al_head(scrub_locs);
    if (al_has(live_locs, loc)) {
      return xa_air_ra_chk_ae_live(
        al_tail(scrub_locs),
        live_locs,
        ae_pos,
        al_cons(al_cat("arena-exit scrub overwrites live loc ", al_cat(al_format_sexp(loc), al_cat(" at pos ", al_str(ae_pos)))), errs)
      );
    } else {
      return xa_air_ra_chk_ae_live(al_tail(scrub_locs), live_locs, ae_pos, errs);
    }
  }
}

/// Verifies each `h.catch.enter` handler edge from `bid` agrees with the handler block's entry arena stack.
[[nodiscard]] AlVal xa_air_ra_chk_arena_h_edges(auto h_edges, auto bid, auto nblks, auto arena_in, auto errs) {
  if (al_is_null(h_edges)) {
    return errs;
  } else {
    const auto he = al_head(h_edges);
    const auto hid = al_nth(int64_t{0}, he);
    const auto h_stk = al_nth(int64_t{1}, he);
    if ((hid >= int64_t{0}) &&
      (hid < nblks) &&
      ((!(al_has(arena_in, hid))) || (!(al_equal(al_get(arena_in, hid), h_stk))))) {
      return xa_air_ra_chk_arena_h_edges(
        al_tail(h_edges),
        bid,
        nblks,
        arena_in,
        al_cons(al_cat("arena-cfg handler stack mismatch from block ", al_cat(al_str(bid), al_cat(" to ", al_str(hid)))), errs)
      );
    } else {
      return xa_air_ra_chk_arena_h_edges(al_tail(h_edges), bid, nblks, arena_in, errs);
    }
  }
}

/// Verifies every normal successor edge from `bid` (xa-air-ra-mblk-norm-succs) agrees with `out-stk` on its target's
/// entry arena stack, a jump into a handler included; abnormal catch edges are left to xa-air-ra-chk-arena-h-edges.
[[nodiscard]] AlVal xa_air_ra_chk_arena_succ_edges(auto succs, auto bid, auto out_stk, auto nblks, auto arena_in, auto errs) {
  if (al_is_null(succs)) {
    return errs;
  } else {
    const auto s = al_head(succs);
    if ((s >= int64_t{0}) &&
      (s < nblks) &&
      ((!(al_has(arena_in, s))) || (!(al_equal(al_get(arena_in, s), out_stk))))) {
      return xa_air_ra_chk_arena_succ_edges(
        al_tail(succs),
        bid,
        out_stk,
        nblks,
        arena_in,
        al_cons(al_cat("arena-cfg edge stack mismatch from block ", al_cat(al_str(bid), al_cat(" to ", al_str(s)))), errs)
      );
    } else {
      return xa_air_ra_chk_arena_succ_edges(al_tail(succs), bid, out_stk, nblks, arena_in, errs);
    }
  }
}

/// Walks reachable blocks in `ord` to confirm every normal and `h.catch.enter` edge agrees on arena-region stacks.
[[nodiscard]] AlVal xa_air_ra_chk_arena_cfg_blks(auto ord, auto blks, auto nblks, auto id_map, auto arena_in, auto cstk_in, auto errs) {
  if (al_is_null(ord)) {
    return errs;
  } else {
    const auto bid = al_head(ord);
    if (!(al_has(arena_in, bid))) {
      return xa_air_ra_chk_arena_cfg_blks(al_tail(ord), blks, nblks, id_map, arena_in, cstk_in, errs);
    } else {
      const auto blk = al_vec_ref(blks, bid);
      const auto minsts = xa_air_ra_mblk_minsts(blk);
      const auto step = xa_air_ra_arena_blk_step(
        minsts,
        int64_t{0},
        al_len(minsts),
        bid,
        id_map,
        al_get(arena_in, bid),
        al_get(cstk_in, bid),
        xa_air_ra_mblk_catch_enters(blk),
        nullptr
      );
      [[maybe_unused]] const auto _x_th_1 = errs;
      [[maybe_unused]] const auto _x_th_2 = xa_air_ra_chk_arena_h_edges(al_at_c<2>(step), bid, nblks, arena_in, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_air_ra_chk_arena_succ_edges(
        xa_air_ra_mblk_norm_succs(blk),
        bid,
        al_at_c<0>(step),
        nblks,
        arena_in,
        _x_th_2
      );
      return xa_air_ra_chk_arena_cfg_blks(
        al_tail(ord),
        blks,
        nblks,
        id_map,
        arena_in,
        cstk_in,
        _x_th_3
      );
    }
  }
}

/// Independent region-based scrub verification
/// Recomputes expected arena-exit scrub sets from the checker's precise live locations (`ae-m`: ae-pos -> locations of
/// val vregs live across it) and checks every exit for missing scrubs and live-value clobbers.
[[nodiscard]] AlVal xa_air_ra_chk_arena_exits(auto ae_list, auto scrub_plan, auto ivs, auto loc_map, auto target, auto ae_m, auto errs) {
  if (al_is_null(ae_list)) {
    return errs;
  } else {
    const auto ae = al_head(ae_list);
    const auto ae_pos = al_nth(int64_t{0}, ae);
    const auto res_vids = al_nth(int64_t{1}, ae);
    const auto closing_rid = al_nth(int64_t{2}, ae);
    const auto lm0 = al_get(ae_m, ae_pos);
    const auto live_locs = al_if(al_is_null(lm0), [&]() { return AlMap{}; }, [&]() { return lm0; });
    const auto expected = xa_air_ra_scrub_locs_for_ae(
      ivs,
      closing_rid,
      res_vids,
      live_locs,
      loc_map,
      target,
      AlMap{},
      nullptr
    );
    const auto entry = xa_air_ra_chk_ae_find(ae_pos, scrub_plan);
    if (al_is_null(entry)) {
      return xa_air_ra_chk_arena_exits(
        al_tail(ae_list),
        scrub_plan,
        ivs,
        loc_map,
        target,
        ae_m,
        al_cons(al_cat("missing scrub-plan entry for arena-exit at pos ", al_str(ae_pos)), errs)
      );
    } else {
      const auto slocs = al_nth(int64_t{1}, entry);
      const auto sm = xa_air_ra_wl_set_loop(slocs, AlMap{});
      [[maybe_unused]] const auto _x_th_1 = errs;
      [[maybe_unused]] const auto _x_th_2 = xa_air_ra_chk_ae_missing(expected, sm, ae_pos, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_air_ra_chk_ae_live(slocs, live_locs, ae_pos, _x_th_2);
      return xa_air_ra_chk_arena_exits(
        al_tail(ae_list),
        scrub_plan,
        ivs,
        loc_map,
        target,
        ae_m,
        _x_th_3
      );
    }
  }
}

/// Verifies that a sequentialized parallel-copy move list contains zero illegal memory-to-memory moves.
[[nodiscard]] AlVal xa_air_ra_chk_parcopy_movs(auto movs, auto errs) {
  if (al_is_null(movs)) {
    return errs;
  } else {
    const auto m = al_head(movs);
    if (al_is_pair(m) &&
      al_eq(al_head(m), al_sym("mov")) &&
      al_truthy(xa_air_ra_parcopy_slot_p(al_nth(int64_t{1}, m))) &&
      al_truthy(xa_air_ra_parcopy_slot_p(al_nth(int64_t{2}, m)))) {
      return xa_air_ra_chk_parcopy_movs(
        al_tail(movs),
        al_cons("parcopy emitted illegal mem-to-mem mov", errs)
      );
    } else {
      return xa_air_ra_chk_parcopy_movs(al_tail(movs), errs);
    }
  }
}

/// Audits all resolved edge parallel copies for resolver errors and forbidden memory-to-memory moves.
[[nodiscard]] AlVal xa_air_ra_chk_parcopies(auto pcs, auto errs) {
  if (al_is_null(pcs)) {
    return errs;
  } else {
    const auto movs = al_nth(int64_t{2}, al_head(pcs));
    if (al_is_pair(movs) && al_eq(al_head(movs), al_sym("err"))) {
      return xa_air_ra_chk_parcopies(
        al_tail(pcs),
        al_cons(al_cat("parcopy error: ", al_nth(int64_t{1}, movs)), errs)
      );
    } else {
      return xa_air_ra_chk_parcopies(al_tail(pcs), xa_air_ra_chk_parcopy_movs(movs, errs));
    }
  }
}

/// Tallies 16-byte SIMD vs 8-byte scalar raw slots observed by the checker to independently validate `raw-bytes`.
[[nodiscard]] XaAirRaIntPair xa_air_ra_chk_sum_raw_sizes(XaAirRaIset keys, XaAirRaIntMap raw_sizes, int64_t n16, int64_t n8) {
  if (al_is_null(keys)) {
    return al_cons(n16, n8);
  } else {
    const auto sz = al_get(raw_sizes, al_head(keys));
    if (sz > int64_t{8}) {
      return xa_air_ra_chk_sum_raw_sizes(al_tail(keys), raw_sizes, al_fx_add(n16, int64_t{1}), n8);
    } else {
      return xa_air_ra_chk_sum_raw_sizes(al_tail(keys), raw_sizes, n16, al_fx_add(n8, int64_t{1}));
    }
  }
}

/// True when save-plan entries `ents` hold a `(loc save-loc rk)` pair saving register `loc` with kind `rk`.
[[nodiscard]] AlVal xa_air_ra_chk_plan_has_p(auto ents, auto loc, auto rk) {
  if (al_is_null(ents)) {
    return nullptr;
  } else if (al_equal(al_nth(int64_t{0}, al_head(ents)), loc) &&
    al_eq(al_nth(int64_t{2}, al_head(ents)), rk)) {
    return true;
  } else {
    return xa_air_ra_chk_plan_has_p(al_tail(ents), loc, rk);
  }
}

/// Checks the vregs live across one checker-visited instruction (independent of the interval builder): across a call
/// or safepoint they need a location legal there (R1/R2 rules with both crossing flags set); across a cold safepoint a
/// caller-saved register must be saved by the plan (never a SIMD value); and no clobbered register may hold them.
[[nodiscard]] AlVal xa_air_ra_chk_precise_vids(auto vids, auto defs, auto sp_p, auto call_p, auto csp_p, auto clobs, auto ents, auto loc_map, auto vrep_m, auto target, auto counted_p, auto ipos, auto errs) {
  if (al_is_null(vids)) {
    return errs;
  } else {
    const auto vid = al_head(vids);
    const auto loc = al_get(loc_map, vid);
    const auto rk = xa_air_ra_rep_kind(al_get(vrep_m, vid));
    const auto csave_p = al_and(
      csp_p,
      [&]() -> AlVal {
        return al_and(
          al_is_str(loc),
          [&]() -> AlVal {
            return al_or(
              xa_air_ra_tgt_is_scratch_p(target, loc),
              [&]() -> AlVal {
                return xa_air_ra_tgt_is_fp_p(target, loc);
              }
            );
          }
        );
      }
    );
    const auto errs1 = [&]() -> AlVal {
      if (al_is_null(loc) || al_has(defs, vid)) {
        return errs;
      } else if ((al_truthy(sp_p) || al_truthy(call_p) || (al_truthy(csp_p) && (!al_truthy(csave_p)))) &&
        (!(al_truthy(xa_air_ra_chk_loc_allowed_p(
          rk,
          al_or(sp_p, [&]() -> AlVal { return csp_p; }),
          call_p,
          counted_p,
          loc,
          target
        ))))) {
        return al_cons(al_cat("live-across violation on vreg ", al_cat(al_str(vid), al_cat(" loc=", al_cat(al_format_sexp(loc), al_cat(" at pos ", al_str(ipos)))))), errs);
      } else if (al_is_str(loc) && al_truthy(xa_air_ra_in_list_p(loc, clobs))) {
        return al_cons(al_cat("live-across clobber of vreg ", al_cat(al_str(vid), al_cat(" reg=", al_cat(loc, al_cat(" at pos ", al_str(ipos)))))), errs);
      } else if (al_truthy(csave_p) &&
        (al_eq(rk, al_sym("simd")) || (!(al_truthy(xa_air_ra_chk_plan_has_p(ents, loc, rk)))))) {
        return al_cons(al_cat("cold-safepoint save missing for vreg ", al_cat(al_str(vid), al_cat(" reg=", al_cat(loc, al_cat(" at pos ", al_str(ipos)))))), errs);
      } else {
        return errs;
      }
    }();
    return xa_air_ra_chk_precise_vids(
      al_tail(vids),
      defs,
      sp_p,
      call_p,
      csp_p,
      clobs,
      ents,
      loc_map,
      vrep_m,
      target,
      counted_p,
      ipos,
      errs1
    );
  }
}

/// Removes the vregs of `opnds` from the live set map.
[[nodiscard]] AlVal xa_air_ra_chk_live_kill(auto opnds, auto live) {
  if (al_is_null(opnds)) {
    return live;
  } else {
    return xa_air_ra_chk_live_kill(al_tail(opnds), al_del(live, al_at_c<1>(al_head(opnds))));
  }
}

/// Adds the vregs of `opnds` to the live set map.
[[nodiscard]] AlVal xa_air_ra_chk_live_gen(auto opnds, auto live) {
  if (al_is_null(opnds)) {
    return live;
  } else {
    return xa_air_ra_chk_live_gen(al_tail(opnds), al_put(live, al_at_c<1>(al_head(opnds)), true));
  }
}

/// Checker definition counts: adds one definition to the count of every operand vreg in `opnds`.
[[nodiscard]] AlVal xa_air_ra_chk_cc_count_opnds(auto opnds, auto m) {
  if (al_is_null(opnds)) {
    return m;
  } else {
    const auto v = al_at_c<1>(al_head(opnds));
    const auto c = al_get(m, v);
    return xa_air_ra_chk_cc_count_opnds(
      al_tail(opnds),
      al_put(m, v, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); }))
    );
  }
}

/// Adds one definition to the count of every vreg in `vids` (block parameters).
[[nodiscard]] AlVal xa_air_ra_chk_cc_count_vids(auto vids, auto m) {
  if (al_is_null(vids)) {
    return m;
  } else {
    const auto c = al_get(m, al_head(vids));
    return xa_air_ra_chk_cc_count_vids(
      al_tail(vids),
      al_put(m, al_head(vids), al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); }))
    );
  }
}

/// Definition counts of minsts[i..n).
[[nodiscard]] AlVal xa_air_ra_chk_cc_count_insts(auto minsts, auto i, auto n, auto m) {
  if (i >= n) {
    return m;
  } else {
    return xa_air_ra_chk_cc_count_insts(
      minsts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_ra_chk_cc_count_opnds(al_at_c<2>(al_vec_ref(minsts, i)), m)
    );
  }
}

/// Checker copy classes, computed independently of the allocator: definition counts over the blocks of the linear
/// order `ord` (the blocks the allocator numbers).
[[nodiscard]] AlVal xa_air_ra_chk_cc_count(auto ord, auto blks, auto m) {
  if (al_is_null(ord)) {
    return m;
  } else {
    const auto blk = al_vec_ref(blks, al_head(ord));
    return xa_air_ra_chk_cc_count(
      al_tail(ord),
      blks,
      xa_air_ra_chk_cc_count_insts(
        al_at_c<4>(blk),
        int64_t{0},
        al_len(al_at_c<4>(blk)),
        xa_air_ra_chk_cc_count_vids(al_at_c<3>(blk), m)
      )
    );
  }
}

/// Direct sources `d -> u` of the pure copies (one def, one use, both vregs defined exactly once) in minsts[i..n).
[[nodiscard]] AlVal xa_air_ra_chk_cc_src_insts(auto minsts, auto i, auto n, auto cnt, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto mi = al_vec_ref(minsts, i);
    const auto defs = al_at_c<2>(mi);
    const auto uses = al_at_c<1>(mi);
    const auto d = al_if((al_is_pair(defs) && al_is_null(al_tail(defs))), [&]() { return al_at_c<1>(al_head(defs)); }, [&]() { return nullptr; });
    const auto u = al_if((al_is_pair(uses) && al_is_null(al_tail(uses))), [&]() { return al_at_c<1>(al_head(uses)); }, [&]() { return nullptr; });
    return xa_air_ra_chk_cc_src_insts(
      minsts,
      al_fx_add(i, int64_t{1}),
      n,
      cnt,
      [&]() -> AlVal {
        if ((!al_is_null(d)) &&
          (!al_is_null(u)) &&
          (!(d == u)) &&
          al_equal(al_get(cnt, d), int64_t{1}) &&
          al_equal(al_get(cnt, u), int64_t{1}) &&
          al_truthy(xa_air_ra_copy_op_p(al_at_c<0>(mi)))) {
          return al_put(m, d, u);
        } else {
          return m;
        }
      }()
    );
  }
}

/// Direct copy sources over the blocks of `ord`.
[[nodiscard]] AlVal xa_air_ra_chk_cc_src(auto ord, auto blks, auto cnt, auto m) {
  if (al_is_null(ord)) {
    return m;
  } else {
    const auto minsts = al_at_c<4>(al_vec_ref(blks, al_head(ord)));
    return xa_air_ra_chk_cc_src(
      al_tail(ord),
      blks,
      cnt,
      xa_air_ra_chk_cc_src_insts(minsts, int64_t{0}, al_len(minsts), cnt, m)
    );
  }
}

/// Follows copy sources from `v` to the class root (at most `k` hops; past that the copy `v0` is its own class).
[[nodiscard]] AlVal xa_air_ra_chk_cc_follow(auto v0, auto v, auto src, auto k) {
  const auto u = al_get(src, v);
  if (al_is_null(u)) {
    return v;
  } else if (k <= int64_t{0}) {
    return v0;
  } else {
    return xa_air_ra_chk_cc_follow(v0, u, src, al_fx_sub(k, int64_t{1}));
  }
}

/// Root map `vid -> root` for every copy in `ds`.
[[nodiscard]] AlVal xa_air_ra_chk_cc_roots_loop(auto ds, auto src, auto m) {
  if (al_is_null(ds)) {
    return m;
  } else {
    return xa_air_ra_chk_cc_roots_loop(
      al_tail(ds),
      src,
      al_put(m, al_head(ds), xa_air_ra_chk_cc_follow(al_head(ds), al_head(ds), src, int64_t{64}))
    );
  }
}

/// The checker's copy-class root map of `mfn` over its linear block order `ord`.
[[nodiscard]] AlVal xa_air_ra_chk_cc_roots(auto mfn, auto ord) {
  const auto blks = al_at_c<3>(mfn);
  const auto src = xa_air_ra_chk_cc_src(ord, blks, xa_air_ra_chk_cc_count(ord, blks, AlMap{}), AlMap{});
  return xa_air_ra_chk_cc_roots_loop(al_map_keys(src), src, AlMap{});
}

/// Copy class of `v` (its root, or itself).
[[nodiscard]] AlVal xa_air_ra_chk_cls(auto v, auto ccm) {
  const auto r = al_get(ccm, v);
  if (al_is_null(r)) {
    return v;
  } else {
    return r;
  }
}

/// A vreg among `ws` other than `v` that is live, not defined by the instruction and of another copy class, or nil.
[[nodiscard]] AlVal xa_air_ra_chk_occ_foe(auto ws, auto v, auto cls, auto live, auto dset, auto ccm) {
  if (al_is_null(ws)) {
    return nullptr;
  } else if ((!(al_head(ws) == v)) &&
    al_has(live, al_head(ws)) &&
    (!(al_has(dset, al_head(ws)))) &&
    (!(xa_air_ra_chk_cls(al_head(ws), ccm) == cls))) {
    return al_head(ws);
  } else {
    return xa_air_ra_chk_occ_foe(al_tail(ws), v, cls, live, dset, ccm);
  }
}

/// Number of live vregs among `ws`.
[[nodiscard]] AlVal xa_air_ra_chk_live_count(auto ws, auto live, auto k) {
  if (al_is_null(ws)) {
    return k;
  } else if (al_has(live, al_head(ws))) {
    return xa_air_ra_chk_live_count(al_tail(ws), live, al_fx_add(k, int64_t{1}));
  } else {
    return xa_air_ra_chk_live_count(al_tail(ws), live, k);
  }
}

/// Reports defs whose location holds another vreg (of another copy class) live after the instruction, or another def's
/// location.
[[nodiscard]] AlVal xa_air_ra_chk_def_interf(auto defs, auto dset, auto live, auto occ, auto loc_map, auto ccm, auto seen, auto ipos, auto errs) {
  if (al_is_null(defs)) {
    return errs;
  } else {
    const auto d = al_at_c<1>(al_head(defs));
    const auto loc = al_get(loc_map, d);
    const auto w = al_if(al_is_null(loc), [&]() { return nullptr; }, [&]() { return xa_air_ra_chk_occ_foe(al_get(occ, loc), d, xa_air_ra_chk_cls(d, ccm), live, dset, ccm); });
    const auto errs1 = [&]() -> AlVal {
      if (al_is_null(loc)) {
        return errs;
      } else if (al_has(seen, loc)) {
        return al_cons(al_cat("interference: two defs share ", al_cat(al_format_sexp(loc), al_cat(" at pos ", al_str(ipos)))), errs);
      } else if (!al_is_null(w)) {
        return al_cons(al_cat("interference: def of vreg ", al_cat(al_str(d), al_cat(" overwrites live vreg ", al_cat(al_str(w), al_cat(" in ", al_cat(al_format_sexp(loc), al_cat(" at pos ", al_str(ipos)))))))), errs);
      } else {
        return errs;
      }
    }();
    return xa_air_ra_chk_def_interf(
      al_tail(defs),
      dset,
      live,
      occ,
      loc_map,
      ccm,
      al_if(al_is_null(loc), [&]() { return seen; }, [&]() { return al_put(seen, loc, true); }),
      ipos,
      errs1
    );
  }
}

/// Reports an early-clobber def sharing the location of another vreg the same instruction reads.
[[nodiscard]] AlVal xa_air_ra_chk_early_uses(auto d, auto dloc, auto uses, auto loc_map, auto ipos, auto errs) {
  if (al_is_null(uses)) {
    return errs;
  } else if ((!(al_at_c<1>(al_head(uses)) == d)) &&
    al_equal(al_get(loc_map, al_at_c<1>(al_head(uses))), dloc)) {
    return xa_air_ra_chk_early_uses(
      d,
      dloc,
      al_tail(uses),
      loc_map,
      ipos,
      al_cons(al_cat("interference: early-clobber def of vreg ", al_cat(al_str(d), al_cat(" shares a use location at pos ", al_str(ipos)))), errs)
    );
  } else {
    return xa_air_ra_chk_early_uses(d, dloc, al_tail(uses), loc_map, ipos, errs);
  }
}

/// Applies xa-air-ra-chk-early-uses to every early-clobber def.
[[nodiscard]] AlVal xa_air_ra_chk_early_interf(auto defs, auto uses, auto loc_map, auto ipos, auto errs) {
  if (al_is_null(defs)) {
    return errs;
  } else {
    return xa_air_ra_chk_early_interf(
      al_tail(defs),
      uses,
      loc_map,
      ipos,
      [&]() -> AlVal {
        if (al_eq(al_at_c<2>(al_head(defs)), al_sym("early")) &&
          (!(al_is_null(al_get(loc_map, al_at_c<1>(al_head(defs))))))) {
          return xa_air_ra_chk_early_uses(
            al_at_c<1>(al_head(defs)),
            al_get(loc_map, al_at_c<1>(al_head(defs))),
            uses,
            loc_map,
            ipos,
            errs
          );
        } else {
          return errs;
        }
      }()
    );
  }
}

/// List `ws` without `v`.
[[nodiscard]] AlVal xa_air_ra_chk_list_drop(auto ws, auto v, auto acc) {
  if (al_is_null(ws)) {
    return acc;
  } else if (al_head(ws) == v) {
    return xa_air_ra_chk_list_drop(al_tail(ws), v, acc);
  } else {
    return xa_air_ra_chk_list_drop(al_tail(ws), v, al_cons(al_head(ws), acc));
  }
}

/// Removes defs from the location occupancy map (going backward a def ends its vreg's liveness).
[[nodiscard]] AlVal xa_air_ra_chk_occ_kill(auto defs, auto occ, auto loc_map) {
  if (al_is_null(defs)) {
    return occ;
  } else {
    const auto d = al_at_c<1>(al_head(defs));
    const auto loc = al_get(loc_map, d);
    const auto ws = al_if(al_is_null(loc), [&]() { return nullptr; }, [&]() { return al_get(occ, loc); });
    return xa_air_ra_chk_occ_kill(
      al_tail(defs),
      [&]() -> AlVal {
        if (al_is_null(ws)) {
          return occ;
        } else {
          const auto ws1 = xa_air_ra_chk_list_drop(ws, d, nullptr);
          if (al_is_null(ws1)) {
            return al_del(occ, loc);
          } else {
            return al_put(occ, loc, ws1);
          }
        }
      }(),
      loc_map
    );
  }
}

/// Adds the vregs of `vids` (now live) to the occupancy map, reporting a location already held by a live vreg of another
/// copy class; returns `(occ . errs)`.
[[nodiscard]] AlVal xa_air_ra_chk_occ_gen(auto vids, auto live, auto occ, auto loc_map, auto ccm, auto ipos, auto errs) {
  if (al_is_null(vids)) {
    return al_cons(occ, errs);
  } else {
    const auto v = al_head(vids);
    const auto loc = al_get(loc_map, v);
    if (al_is_null(loc)) {
      return xa_air_ra_chk_occ_gen(al_tail(vids), live, occ, loc_map, ccm, ipos, errs);
    } else {
      const auto ws = al_get(occ, loc);
      const auto w = xa_air_ra_chk_occ_foe(ws, v, xa_air_ra_chk_cls(v, ccm), live, AlMap{}, ccm);
      const auto occ1 = al_if(al_truthy(xa_air_ra_in_list_p(v, ws)), [&]() { return occ; }, [&]() { return al_put(occ, loc, al_cons(v, ws)); });
      return xa_air_ra_chk_occ_gen(
        al_tail(vids),
        live,
        occ1,
        loc_map,
        ccm,
        ipos,
        al_if(al_is_null(w), [&]() { return errs; }, [&]() { return al_cons(al_cat("interference: live vregs ", al_cat(al_str(w), al_cat(" and ", al_cat(al_str(v), al_cat(" share ", al_cat(al_format_sexp(loc), al_cat(" at pos ", al_str(ipos)))))))), errs); })
      );
    }
  }
}

/// Use-operand vreg IDs of `opnds`.
[[nodiscard]] AlVal xa_air_ra_chk_opnd_vids(auto opnds, auto acc) {
  if (al_is_null(opnds)) {
    return acc;
  } else {
    return xa_air_ra_chk_opnd_vids(al_tail(opnds), al_cons(al_at_c<1>(al_head(opnds)), acc));
  }
}

/// Reports block parameters sharing a location with each other or with another vreg live at the block start.
[[nodiscard]] AlVal xa_air_ra_chk_param_interf(auto params, auto live, auto occ, auto loc_map, auto ccm, auto seen, auto bstart, auto errs) {
  if (al_is_null(params)) {
    return errs;
  } else {
    const auto p = al_head(params);
    const auto loc = al_get(loc_map, p);
    const auto w = al_if(al_is_null(loc), [&]() { return nullptr; }, [&]() { return xa_air_ra_chk_occ_foe(al_get(occ, loc), p, int64_t{-1}, live, AlMap{}, ccm); });
    const auto errs1 = [&]() -> AlVal {
      if (al_is_null(loc)) {
        return errs;
      } else if (al_has(seen, loc)) {
        return al_cons(al_cat("interference: two block parameters share ", al_cat(al_format_sexp(loc), al_cat(" at pos ", al_str(bstart)))), errs);
      } else if (!al_is_null(w)) {
        return al_cons(al_cat("interference: block parameter ", al_cat(al_str(p), al_cat(" overwrites live vreg ", al_cat(al_str(w), al_cat(" in ", al_cat(al_format_sexp(loc), al_cat(" at pos ", al_str(bstart)))))))), errs);
      } else {
        return errs;
      }
    }();
    return xa_air_ra_chk_param_interf(
      al_tail(params),
      live,
      occ,
      loc_map,
      ccm,
      al_if(al_is_null(loc), [&]() { return seen; }, [&]() { return al_put(seen, loc, true); }),
      bstart,
      errs1
    );
  }
}

/// Reports locations holding two live vregs (pure copies of one value) across a call, safepoint, cold safepoint or
/// clobbering instruction, where save plans, scrubs and GC root updates assume one vreg per location.
[[nodiscard]] AlVal xa_air_ra_chk_coloc(auto vids, auto live, auto occ, auto loc_map, auto ipos, auto errs) {
  if (al_is_null(vids)) {
    return errs;
  } else {
    const auto loc = al_get(loc_map, al_head(vids));
    return xa_air_ra_chk_coloc(
      al_tail(vids),
      live,
      occ,
      loc_map,
      ipos,
      [&]() -> AlVal {
        if ((!al_is_null(loc)) &&
          (xa_air_ra_chk_live_count(al_get(occ, loc), live, int64_t{0}) > int64_t{1})) {
          return al_cons(al_cat("interference: co-located copies live across pos ", al_cat(al_str(ipos), al_cat(" in ", al_format_sexp(loc)))), errs);
        } else {
          return errs;
        }
      }()
    );
  }
}

/// Checks one cold safepoint's save entries `((reg save-loc rk) ...)`: each register saved once and holding exactly one
/// vreg live across the instruction (live after, not defined by it), of kind `rk`, so no save slot gets a stale value.
[[nodiscard]] AlVal xa_air_ra_chk_plan_ents(auto ents, auto dset, auto live, auto occ, auto vrep_m, auto seen, auto ipos, auto errs) {
  if (al_is_null(ents)) {
    return errs;
  } else {
    const auto reg = al_nth(int64_t{0}, al_head(ents));
    const auto rk = al_nth(int64_t{2}, al_head(ents));
    const auto ws = al_get(occ, reg);
    const auto w = al_if(al_is_pair(ws), [&]() { return al_head(ws); }, [&]() { return nullptr; });
    const auto bad = [&]() -> AlVal {
      if (al_has(seen, reg)) {
        return "register saved twice";
      } else if (al_is_null(w) || (!al_is_null(al_tail(ws))) || (!(al_has(live, w))) || al_has(dset, w)) {
        return "saved register holds no single live-across vreg";
      } else if (!(al_eq(xa_air_ra_rep_kind(al_get(vrep_m, w)), rk))) {
        return "save kind differs from the live vreg's";
      } else {
        return nullptr;
      }
    }();
    return xa_air_ra_chk_plan_ents(
      al_tail(ents),
      dset,
      live,
      occ,
      vrep_m,
      al_put(seen, reg, true),
      ipos,
      al_if(al_is_null(bad), [&]() { return errs; }, [&]() { return al_cons(al_cat("cold-safepoint plan: ", al_cat(bad, al_cat(" (", al_cat(al_str(reg), al_cat(") at pos ", al_str(ipos)))))), errs); })
    );
  }
}

/// Locations of the `val` vregs among `vids` that are not defined by the instruction (live across an arena exit).
[[nodiscard]] AlVal xa_air_ra_chk_ae_live_locs(auto vids, auto dset, auto loc_map, auto vrep_m, auto m) {
  if (al_is_null(vids)) {
    return m;
  } else {
    const auto v = al_head(vids);
    const auto loc = al_get(loc_map, v);
    return xa_air_ra_chk_ae_live_locs(
      al_tail(vids),
      dset,
      loc_map,
      vrep_m,
      [&]() -> AlVal {
        if ((!al_is_null(loc)) &&
          (!(al_has(dset, v))) &&
          al_eq(xa_air_ra_rep_kind(al_get(vrep_m, v)), al_sym("val"))) {
          return al_put(m, loc, true);
        } else {
          return m;
        }
      }()
    );
  }
}

/// Backward per-instruction liveness over one block from its live-out set, checking every vreg live across each
/// non-tail call, safepoint, cold safepoint or clobbering instruction (calls and default safepoints clobber every
/// caller-saved register; `plan-m` maps cold-safepoint positions to their save entries), precise interference, the
/// save entries, and recording `ae-pos -> live val locations` at arena exits (using `abn-ctx` for exact suffix
/// liveness when the block carries abnormal catch edges). Returns `(vec errs live occ ae-m)`.
[[nodiscard]] AlVal xa_air_ra_chk_precise_insts(auto minsts, auto i, auto blk_start, auto live, auto occ, auto loc_map, auto vrep_m, auto target, auto counted_p, auto all_caller, auto plan_m, auto ccm, auto ae_m, auto abn_ctx, auto errs) {
  if (i < int64_t{0}) {
    return std::vector<AlVal>{errs, live, occ, ae_m};
  } else {
    const auto mi = al_vec_ref(minsts, i);
    const auto ipos = al_fx_add(blk_start, al_fx_mul(int64_t{2}, al_fx_add(i, int64_t{1})));
    const auto fl = al_at_c<4>(mi);
    const auto tcall_p = al_if(((fl & int64_t{3}) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_v_tailcall_op_p(al_at_c<0>(mi)); });
    const auto csp_p = (!((fl & int64_t{256}) == int64_t{0}));
    const auto sp_p = ((!al_truthy(tcall_p)) && (!al_truthy(csp_p)) && (!((fl & int64_t{1}) == int64_t{0})));
    const auto call_p = ((!al_truthy(tcall_p)) && (!al_truthy(csp_p)) && (!((fl & int64_t{2}) == int64_t{0})));
    const auto clobs0 = al_at_c<3>(mi);
    const auto clobs = al_if((al_truthy(call_p) || (al_truthy(sp_p) && al_is_null(clobs0))), [&]() { return all_caller; }, [&]() { return clobs0; });
    const auto defs = al_at_c<2>(mi);
    const auto uses = al_at_c<1>(mi);
    const auto dset = xa_air_ra_chk_live_gen(defs, AlMap{});
    const auto special_p = al_or(
      (!al_is_null(clobs)),
      [&]() -> AlVal {
        return al_or(
          sp_p,
          [&]() -> AlVal {
            return al_or(
              call_p,
              [&]() -> AlVal {
                return al_or(csp_p, [&]() -> AlVal { return (!((fl & int64_t{32}) == int64_t{0})); });
              }
            );
          }
        );
      }
    );
    const auto coloc_p = al_or(
      sp_p,
      [&]() -> AlVal {
        return al_or(csp_p, [&]() -> AlVal { return (!((fl & int64_t{32}) == int64_t{0})); });
      }
    );
    const auto errs1a = [&]() -> AlVal {
      if (!al_truthy(special_p)) {
        return errs;
      } else {
        return xa_air_ra_chk_precise_vids(
          al_map_keys(live),
          dset,
          sp_p,
          call_p,
          csp_p,
          clobs,
          al_if(al_truthy(csp_p), [&]() { return al_get(plan_m, ipos); }, [&]() { return nullptr; }),
          loc_map,
          vrep_m,
          target,
          counted_p,
          ipos,
          errs
        );
      }
    }();
    const auto errs1 = [&]() -> AlVal {
      if (!al_truthy(coloc_p)) {
        return errs1a;
      } else {
        return xa_air_ra_chk_coloc(
          al_map_keys(live),
          xa_air_ra_chk_live_kill(defs, live),
          occ,
          loc_map,
          ipos,
          errs1a
        );
      }
    }();
    const auto errs2 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = errs1;
      [[maybe_unused]] const auto _x_th_2 = xa_air_ra_chk_def_interf(defs, dset, live, occ, loc_map, ccm, AlMap{}, ipos, _x_th_1);
      return xa_air_ra_chk_early_interf(defs, uses, loc_map, ipos, _x_th_2);
    }();
    const auto errs3 = [&]() -> AlVal {
      if (al_truthy(csp_p)) {
        return xa_air_ra_chk_plan_ents(
          al_get(plan_m, ipos),
          dset,
          live,
          occ,
          vrep_m,
          AlMap{},
          ipos,
          errs2
        );
      } else {
        return errs2;
      }
    }();
    const auto ae_m1 = [&]() -> AlVal {
      if ((fl & int64_t{32}) == int64_t{0}) {
        return ae_m;
      } else {
        return al_put(ae_m, ipos, [&]() -> AlVal {
          if (!al_is_null(abn_ctx)) {
            return xa_air_ra_ae_exact_live_locs(
              al_nth(int64_t{0}, abn_ctx),
              al_nth(int64_t{1}, abn_ctx),
              i,
              al_nth(int64_t{2}, abn_ctx),
              al_nth(int64_t{3}, abn_ctx),
              loc_map,
              vrep_m
            );
          } else {
            return xa_air_ra_chk_ae_live_locs(al_map_keys(live), dset, loc_map, vrep_m, AlMap{});
          }
        }());
      }
    }();
    const auto live1 = xa_air_ra_chk_live_kill(defs, live);
    const auto live2 = xa_air_ra_chk_live_gen(uses, live1);
    const auto og = xa_air_ra_chk_occ_gen(
      xa_air_ra_chk_opnd_vids(uses, nullptr),
      live2,
      xa_air_ra_chk_occ_kill(defs, occ, loc_map),
      loc_map,
      ccm,
      ipos,
      errs3
    );
    return xa_air_ra_chk_precise_insts(
      minsts,
      al_fx_sub(i, int64_t{1}),
      blk_start,
      live2,
      al_head(og),
      loc_map,
      vrep_m,
      target,
      counted_p,
      all_caller,
      plan_m,
      ccm,
      ae_m1,
      abn_ctx,
      al_tail(og)
    );
  }
}

/// Independent hole-aware crossing and interference check over every block (live-in/live-out sets from the shared
/// liveness solver and `cstk-in` for exact post-arena-exit suffix liveness); returns `(errs . ae-m)`.
[[nodiscard]] AlVal xa_air_ra_chk_precise_blks(auto ord, auto blks, auto blk_spans, auto live_in, auto live_out, auto cstk_in, auto loc_map, auto vrep_m, auto target, auto counted_p, auto plan_m, auto ccm, auto ae_m, auto errs) {
  if (al_is_null(ord)) {
    return al_cons(errs, ae_m);
  } else {
    const auto bid = al_head(ord);
    const auto bs = al_get(blk_spans, bid);
    const auto blk = al_vec_ref(blks, bid);
    const auto minsts = al_at_c<4>(blk);
    const auto lo = al_if((bid < al_len(live_out)), [&]() { return al_vec_ref(live_out, bid); }, [&]() { return nullptr; });
    if (al_is_null(bs)) {
      return xa_air_ra_chk_precise_blks(
        al_tail(ord),
        blks,
        blk_spans,
        live_in,
        live_out,
        cstk_in,
        loc_map,
        vrep_m,
        target,
        counted_p,
        plan_m,
        ccm,
        ae_m,
        errs
      );
    } else {
      const auto live0 = xa_air_ra_wl_set_loop(lo, AlMap{});
      const auto og = xa_air_ra_chk_occ_gen(lo, live0, AlMap{}, loc_map, ccm, al_tail(bs), errs);
      const auto abn_ctx = al_if(al_truthy(xa_air_ra_mblk_has_norm_succs_p(blk)), [&]() { return al_list(blks, bid, live_in, cstk_in); }, [&]() { return nullptr; });
      const auto r = xa_air_ra_chk_precise_insts(
        minsts,
        al_fx_sub(al_len(minsts), int64_t{1}),
        al_head(bs),
        live0,
        al_head(og),
        loc_map,
        vrep_m,
        target,
        counted_p,
        xa_air_ra_tgt_all_caller(target),
        plan_m,
        ccm,
        ae_m,
        abn_ctx,
        al_tail(og)
      );
      const auto errs1 = xa_air_ra_chk_param_interf(
        al_at_c<3>(blk),
        al_at_c<1>(r),
        al_at_c<2>(r),
        loc_map,
        ccm,
        AlMap{},
        al_head(bs),
        al_at_c<0>(r)
      );
      return xa_air_ra_chk_precise_blks(
        al_tail(ord),
        blks,
        blk_spans,
        live_in,
        live_out,
        cstk_in,
        loc_map,
        vrep_m,
        target,
        counted_p,
        plan_m,
        ccm,
        al_at_c<3>(r),
        errs1
      );
    }
  }
}

/// Map each cold-safepoint instruction position in block `minsts` to `t` if GC-capable (bit 1 set) or `nil` if nogc.
[[nodiscard]] AlVal xa_air_ra_chk_csp_insts(auto minsts, auto i, auto n, auto blk_start, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto fl = al_at_c<4>(al_vec_ref(minsts, i));
    return xa_air_ra_chk_csp_insts(
      minsts,
      al_fx_add(i, int64_t{1}),
      n,
      blk_start,
      al_if(((fl & int64_t{256}) == int64_t{0}), [&]() { return m; }, [&]() { return al_put(m, al_fx_add(blk_start, al_fx_mul(int64_t{2}, al_fx_add(i, int64_t{1}))), (!((fl & int64_t{1}) == int64_t{0}))); })
    );
  }
}

/// Build `pos -> gc-capable-p` map over all cold-safepoint instructions of `mfn`.
[[nodiscard]] AlVal xa_air_ra_chk_csp_map(auto ord, auto blks, auto blk_spans, auto m) {
  if (al_is_null(ord)) {
    return m;
  } else {
    const auto bid = al_head(ord);
    const auto bs = al_get(blk_spans, bid);
    const auto minsts = al_at_c<4>(al_vec_ref(blks, bid));
    return xa_air_ra_chk_csp_map(
      al_tail(ord),
      blks,
      blk_spans,
      al_if(al_is_null(bs), [&]() { return m; }, [&]() { return xa_air_ra_chk_csp_insts(minsts, int64_t{0}, al_len(minsts), al_head(bs), m); })
    );
  }
}

/// True when a cold safepoint at a position of `ps` may GC (`csp-m`, see xa-air-ra-chk-csp-map): it needs a counted
/// frame even when the MIR summary (mfn slot 4) misses it; a nogc one (flag 256 alone) does not.
[[nodiscard]] AlVal xa_air_ra_chk_gc_csp_p(auto ps, auto csp_m) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_truthy(al_get(csp_m, al_head(ps)))) {
    return true;
  } else {
    return xa_air_ra_chk_gc_csp_p(al_tail(ps), csp_m);
  }
}

/// Save plan sanity: positions ascending, unique and cold safepoints (`csp-m`), every save slot a dedicated location
/// (a GC slot at or above `gc-floor` and below `n-gc-slots`, or a non-negative raw slot no vreg owns) never shared by
/// two saves of one position, every saved register caller-saved.
[[nodiscard]] AlVal xa_air_ra_chk_save_plan(auto plan, auto prev, auto csp_m, auto gc_floor, auto n_gc_slots, auto owned_m, auto target, auto errs) {
  if (al_is_null(plan)) {
    return errs;
  } else {
    const auto ent = al_head(plan);
    const auto pos = al_head(ent);
    const auto gc_cap_p = al_get(csp_m, pos);
    [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
      if (pos <= prev) {
        return al_cons(al_cat("save plan position out of order: ", al_str(pos)), errs);
      } else if (!(al_has(csp_m, pos))) {
        return al_cons(al_cat("save plan position is no cold safepoint: ", al_str(pos)), errs);
      } else {
        return errs;
      }
    }();
    [[maybe_unused]] const auto _x_th_2 = xa_air_ra_chk_save_slots(
      al_tail(ent),
      gc_floor,
      n_gc_slots,
      gc_cap_p,
      owned_m,
      target,
      AlMap{},
      pos,
      _x_th_1
    );
    return xa_air_ra_chk_save_plan(
      al_tail(plan),
      pos,
      csp_m,
      gc_floor,
      n_gc_slots,
      owned_m,
      target,
      _x_th_2
    );
  }
}

/// Checks one position's `(reg save-loc rk)` pairs (see xa-air-ra-chk-save-plan).
[[nodiscard]] AlVal xa_air_ra_chk_save_slots(auto pairs, auto gc_floor, auto n_gc_slots, auto gc_cap_p, auto owned_m, auto target, auto seen, auto pos, auto errs) {
  if (al_is_null(pairs)) {
    return errs;
  } else {
    const auto reg = al_nth(int64_t{0}, al_head(pairs));
    const auto sl = al_nth(int64_t{1}, al_head(pairs));
    const auto rk = al_nth(int64_t{2}, al_head(pairs));
    const auto bad = [&]() -> AlVal {
      if (!(al_is_str(reg) &&
        (al_truthy(xa_air_ra_tgt_is_scratch_p(target, reg)) ||
          al_truthy(xa_air_ra_tgt_is_fp_p(target, reg))))) {
        return "saved register not caller-saved";
      } else if (al_has(seen, sl)) {
        return "shared save slot";
      } else if (al_has(owned_m, sl)) {
        return "save slot owned by a vreg";
      } else if (al_eq(rk, al_sym("val")) && (al_truthy(gc_cap_p) || (n_gc_slots > int64_t{0}))) {
        if (al_truthy(xa_air_ra_gc_slot_p(sl)) &&
          (al_nth(int64_t{1}, sl) >= gc_floor) &&
          (al_nth(int64_t{1}, sl) < n_gc_slots)) {
          return nullptr;
        } else {
          return "val save outside the GC save area";
        }
      } else if (al_truthy(xa_air_ra_raw_slot_p(sl)) && (al_nth(int64_t{1}, sl) >= int64_t{0})) {
        return nullptr;
      } else {
        return "raw save not in a raw slot";
      }
    }();
    return xa_air_ra_chk_save_slots(
      al_tail(pairs),
      gc_floor,
      n_gc_slots,
      gc_cap_p,
      owned_m,
      target,
      al_put(seen, sl, true),
      pos,
      al_if(al_is_null(bad), [&]() { return errs; }, [&]() { return al_cons(al_cat(bad, al_cat(" at pos ", al_str(pos))), errs); })
    );
  }
}

/// Adds the raw save slots of a save plan (8 bytes each) to the checker's raw slot size map so the raw area must
/// cover them too.
[[nodiscard]] AlVal xa_air_ra_chk_plan_raw_sizes(auto plan, auto m) {
  if (al_is_null(plan)) {
    return m;
  } else {
    return xa_air_ra_chk_plan_raw_sizes(
      al_tail(plan),
      xa_air_ra_chk_pairs_raw_sizes(al_tail(al_head(plan)), m)
    );
  }
}

/// Adds one position's raw save slots to the raw slot size map (see xa-air-ra-chk-plan-raw-sizes).
[[nodiscard]] AlVal xa_air_ra_chk_pairs_raw_sizes(auto pairs, auto m) {
  if (al_is_null(pairs)) {
    return m;
  } else if (al_truthy(xa_air_ra_raw_slot_p(al_nth(int64_t{1}, al_head(pairs)))) &&
    (!(al_has(m, al_nth(int64_t{1}, al_nth(int64_t{1}, al_head(pairs))))))) {
    return xa_air_ra_chk_pairs_raw_sizes(
      al_tail(pairs),
      al_put(m, al_nth(int64_t{1}, al_nth(int64_t{1}, al_head(pairs))), int64_t{8})
    );
  } else {
    return xa_air_ra_chk_pairs_raw_sizes(al_tail(pairs), m);
  }
}

/// Collects every stack slot location assigned to a vreg.
[[nodiscard]] AlVal xa_air_ra_chk_owned_slots(auto vregs, auto i, auto n, auto loc_map, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto loc = al_get(loc_map, al_at_c<0>(al_vec_ref(vregs, i)));
    return xa_air_ra_chk_owned_slots(
      vregs,
      al_fx_add(i, int64_t{1}),
      n,
      loc_map,
      al_if(al_truthy(xa_air_ra_any_slot_p(loc)), [&]() { return al_put(m, loc, true); }, [&]() { return m; })
    );
  }
}

/// One past the highest GC slot index any vreg owns, and at least `floor` (the first free GC save slot index).
[[nodiscard]] AlVal xa_air_ra_chk_gc_floor(auto vregs, auto i, auto n, auto loc_map, auto floor) {
  if (i >= n) {
    return floor;
  } else {
    const auto loc = al_get(loc_map, al_at_c<0>(al_vec_ref(vregs, i)));
    return xa_air_ra_chk_gc_floor(
      vregs,
      al_fx_add(i, int64_t{1}),
      n,
      loc_map,
      al_if((al_truthy(xa_air_ra_gc_slot_p(loc)) && (al_nth(int64_t{1}, loc) >= floor)), [&]() { return al_fx_add(al_nth(int64_t{1}, loc), int64_t{1}); }, [&]() { return floor; })
    );
  }
}

/// Indexes a save plan by position.
[[nodiscard]] AlVal xa_air_ra_chk_plan_map(auto plan, auto m) {
  if (al_is_null(plan)) {
    return m;
  } else {
    return xa_air_ra_chk_plan_map(
      al_tail(plan),
      al_put(m, al_head(al_head(plan)), al_tail(al_head(plan)))
    );
  }
}

/// Independent post-allocation soundness verifier checking liveness, R1/R2/R4 invariants, overlaps, alignment, constraints, flags, parcopies, and scrubs.
/// Post-RA soundness checker entry point. The arena region pass refuses an ambiguous function by raising, which
/// must not escape a verifier whose contract is `(ok-p errs)`, so that case is reported here as an ordinary error.
[[nodiscard]] AlVal xa_air_ra_check_result(auto mfn, auto target, auto res) {
  const auto pr = xa_air_ra_arena_cfg_probe(xa_air_ra_mfn_blks(mfn));
  const auto bid = al_nth(int64_t{2}, pr);
  if (al_is_null(bid)) {
    return xa_air_ra_check_result_core(mfn, target, res, pr);
  } else {
    return al_list(
      nullptr,
      al_list(al_cat("arena-cfg ambiguous region stack at block ", al_str(bid)))
    );
  }
}

/// Full post-RA soundness check of one allocation, reached once the arena region CFG probe `pr` is unambiguous.
[[nodiscard]] AlVal xa_air_ra_check_result_core(auto mfn, auto target, auto res, auto pr) {
  const auto order = xa_air_ra_lin_order(mfn);
  const auto liv = xa_air_ra_liveness(mfn, order, int64_t{0});
  const auto errs0 = al_if((!(al_is_null(al_nth(int64_t{3}, liv)))), [&]() { return al_list("liveness worklist truncated before fixpoint"); }, [&]() { return nullptr; });
  const auto ivinfo = xa_air_ra_build_intervals(mfn, order, al_nth(int64_t{0}, liv), al_nth(int64_t{1}, liv));
  const auto ivs = xa_air_ra_ivinfo_ivs(ivinfo);
  const auto clob_map = xa_air_ra_build_clob_map(
    target,
    xa_air_ra_ivinfo_safepoints(ivinfo),
    xa_air_ra_ivinfo_calls(ivinfo),
    xa_air_ra_ivinfo_clobbers(ivinfo)
  );
  const auto vregs = al_at_c<2>(mfn);
  const auto nv = al_len(vregs);
  const auto loc_map = xa_air_ra_res_loc_map(res);
  const auto loc_vec = xa_air_ra_res_loc_vec(res);
  const auto counted_p = xa_air_ra_res_counted_p(res);
  const auto n_gc_slots = xa_air_ra_res_n_gc_slots(res);
  const auto saved_roots = xa_air_ra_res_saved_roots(res);
  const auto saved_rawsave = xa_air_ra_res_saved_rawsave(res);
  const auto saved_fpsave = xa_air_ra_res_saved_fpsave(res);
  const auto k_roots = xa_list_len(saved_roots);
  const auto saved_root_m = xa_air_ra_chk_saved_roots_set(saved_roots, counted_p, AlMap{});
  const auto saved_raw_m = xa_air_ra_wl_set_loop(saved_rawsave, AlMap{});
  const auto saved_fp_m = xa_air_ra_wl_set_loop(saved_fpsave, AlMap{});
  const auto raw_bytes = xa_air_ra_res_raw_bytes(res);
  const auto tot_bytes = xa_air_ra_res_total_frame_bytes(res);
  const auto align = xa_air_ra_tgt_stack_align(target);
  const auto has_catch = (!al_is_null(al_at_c<5>(mfn)));
  const auto csp_m = xa_air_ra_chk_csp_map(
    order,
    al_at_c<3>(mfn),
    xa_air_ra_ivinfo_blk_spans(ivinfo),
    AlMap{}
  );
  const auto has_sp = al_or(
    (!al_is_null(al_at_c<4>(mfn))),
    [&]() -> AlVal {
      return al_or(
        (!al_is_null(xa_air_ra_ivinfo_safepoints(ivinfo))),
        [&]() -> AlVal {
          return al_or(
            has_catch,
            [&]() -> AlVal {
              return xa_air_ra_chk_gc_csp_p(al_map_keys(csp_m), csp_m);
            }
          );
        }
      );
    }
  );
  const auto errs1 = [&]() -> AlVal {
    if (al_truthy(counted_p)) {
      return xa_air_ra_chk_saved_root_slots_order(saved_roots, int64_t{0}, errs0);
    } else if (!(n_gc_slots == int64_t{0})) {
      return al_cons("uncounted frame must have n-gc-slots = 0", errs0);
    } else {
      return errs0;
    }
  }();
  const auto errs2 = al_if((al_truthy(has_sp) && (!al_truthy(counted_p))), [&]() { return al_cons("safepointing/catch function must have counted frame", errs1); }, [&]() { return errs1; });
  const auto errs3 = [&]() -> AlVal {
    if (al_truthy(has_catch)) {
      [[maybe_unused]] const auto _x_th_1 = errs2;
      [[maybe_unused]] const auto _x_th_2 = xa_air_ra_chk_all_present(
        xa_air_ra_tgt_root(target),
        saved_root_m,
        "has-catch root",
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_air_ra_chk_all_present(
        xa_air_ra_tgt_rawsave(target),
        saved_raw_m,
        "has-catch rawsave",
        _x_th_2
      );
      return xa_air_ra_chk_all_present(
        xa_air_ra_tgt_fpsave(target),
        saved_fp_m,
        "has-catch fpsave",
        _x_th_3
      );
    } else {
      return errs2;
    }
  }();
  const auto errs4 = al_if(((!al_is_vec(loc_vec)) || (!(al_len(loc_vec) == nv))), [&]() { return al_cons("loc-vec length mismatch", errs3); }, [&]() { return xa_air_ra_chk_loc_vec(vregs, int64_t{0}, nv, loc_vec, loc_map, errs3); });
  const auto chk = xa_air_ra_chk_ivs_loop(
    ivs,
    loc_map,
    target,
    counted_p,
    k_roots,
    n_gc_slots,
    saved_root_m,
    saved_raw_m,
    saved_fp_m,
    clob_map,
    AlMap{},
    AlMap{},
    errs4
  );
  const auto buckets = al_nth(int64_t{0}, chk);
  const auto raw_sizes = xa_air_ra_chk_plan_raw_sizes(xa_air_ra_res_save_plan(res), al_nth(int64_t{1}, chk));
  const auto errs5 = al_nth(int64_t{2}, chk);
  const auto rstats = xa_air_ra_chk_sum_raw_sizes(al_map_keys(raw_sizes), raw_sizes, int64_t{0}, int64_t{0});
  const auto n16 = al_head(rstats);
  const auto n8 = al_tail(rstats);
  const auto eff_align = al_if((n16 > int64_t{0}), [&]() { return xa_air_ra_max2(int64_t{16}, align); }, [&]() { return align; });
  const auto save_raw_bytes = al_fx_mul(int64_t{8}, al_fx_add(al_if(al_truthy(counted_p), [&]() { return int64_t{0}; }, [&]() { return k_roots; }), al_fx_add(xa_list_len(saved_rawsave), xa_list_len(saved_fpsave))));
  const auto req_raw = xa_air_ra_align_up(
    al_fx_add(al_fx_mul(int64_t{16}, n16), al_fx_add(al_fx_mul(int64_t{8}, n8), save_raw_bytes)),
    eff_align
  );
  const auto hdr_gc_bytes = al_if(al_truthy(counted_p), [&]() { return al_fx_mul(int64_t{8}, al_fx_add(int64_t{1}, n_gc_slots)); }, [&]() { return int64_t{0}; });
  const auto errs6 = al_if((!(al_mod(raw_bytes, eff_align) == int64_t{0})), [&]() { return al_cons(al_cat("raw-bytes not aligned to ", al_str(eff_align)), errs5); }, [&]() { return errs5; });
  const auto errs7 = al_if((raw_bytes < req_raw), [&]() { return al_cons(al_cat("raw-bytes too small: ", al_cat(al_str(raw_bytes), al_cat(" < ", al_str(req_raw)))), errs6); }, [&]() { return errs6; });
  const auto errs8 = al_if((tot_bytes < al_fx_add(hdr_gc_bytes, raw_bytes)), [&]() { return al_cons("total-frame-bytes smaller than hdr+gc+raw", errs7); }, [&]() { return errs7; });
  const auto errs9 = al_if(((align == int64_t{16}) && (!(al_mod(tot_bytes, int64_t{16}) == int64_t{0}))), [&]() { return al_cons("A64 total frame bytes not 16-byte aligned", errs8); }, [&]() { return errs8; });
  const auto errs10 = [&]() -> AlVal {
    if ((align == int64_t{16}) &&
      al_truthy(counted_p) &&
      (!(al_mod(hdr_gc_bytes, int64_t{16}) == int64_t{0}))) {
      return al_cons("A64 counted GC area not 16-byte aligned", errs9);
    } else {
      return errs9;
    }
  }();
  const auto errs11 = xa_air_ra_chk_all_buckets(
    al_map_keys(buckets),
    buckets,
    xa_air_ra_chk_adj_blks(al_at_c<3>(mfn), int64_t{0}, al_len(al_at_c<3>(mfn)), AlMap{}),
    xa_air_ra_chk_cc_roots(mfn, order),
    errs10
  );
  const auto errs12 = xa_air_ra_chk_moves_flags(
    xa_air_ra_res_moves(res),
    xa_air_ra_ivinfo_flag_ranges(ivinfo),
    errs11
  );
  const auto errs13 = xa_air_ra_chk_flag_clobs(xa_air_ra_ivinfo_flag_clobs(ivinfo), errs12);
  const auto mv_map = xa_air_ra_chk_index_moves(xa_air_ra_res_moves(res), AlMap{});
  const auto errs14 = xa_air_ra_chk_constraints_blks(
    al_at_c<3>(mfn),
    order,
    xa_air_ra_ivinfo_blk_spans(ivinfo),
    loc_map,
    mv_map,
    errs13
  );
  const auto errs15 = xa_air_ra_chk_parcopies(xa_air_ra_res_parcopies(res), errs14);
  const auto plan = xa_air_ra_res_save_plan(res);
  const auto owned_m = xa_air_ra_chk_owned_slots(vregs, int64_t{0}, nv, loc_map, AlMap{});
  const auto gc_floor = xa_air_ra_chk_gc_floor(vregs, int64_t{0}, nv, loc_map, k_roots);
  const auto acfg_id_map = al_nth(int64_t{0}, pr);
  const auto acfg_arena_in = al_nth(int64_t{1}, pr);
  const auto acfg_cstk_in = al_nth(int64_t{3}, pr);
  const auto prec = xa_air_ra_chk_precise_blks(
    order,
    al_at_c<3>(mfn),
    xa_air_ra_ivinfo_blk_spans(ivinfo),
    al_nth(int64_t{0}, liv),
    al_nth(int64_t{1}, liv),
    acfg_cstk_in,
    loc_map,
    xa_air_ra_build_vrep_map(vregs, int64_t{0}, nv, AlMap{}),
    target,
    counted_p,
    xa_air_ra_chk_plan_map(plan, AlMap{}),
    xa_air_ra_chk_cc_roots(mfn, order),
    AlMap{},
    errs15
  );
  const auto errs16a = xa_air_ra_chk_arena_exits(
    xa_air_ra_ivinfo_arena_exits(ivinfo),
    xa_air_ra_res_scrub_plan(res),
    ivs,
    loc_map,
    target,
    al_tail(prec),
    al_head(prec)
  );
  const auto errs16 = [&]() -> AlVal {
    if (al_len(acfg_id_map) == int64_t{0}) {
      return errs16a;
    } else {
      return xa_air_ra_chk_arena_cfg_blks(
        order,
        xa_air_ra_mfn_blks(mfn),
        al_len(xa_air_ra_mfn_blks(mfn)),
        acfg_id_map,
        acfg_arena_in,
        acfg_cstk_in,
        errs16a
      );
    }
  }();
  const auto errs18 = xa_air_ra_chk_save_plan(
    plan,
    int64_t{-1},
    csp_m,
    gc_floor,
    n_gc_slots,
    owned_m,
    target,
    errs16
  );
  const auto errs19 = [&]() -> AlVal {
    if (al_equal(xa_air_ra_tgt_name(target), "aarch64")) {
      return xa_air_ra_chk_a64_csp_blks(
        al_at_c<3>(mfn),
        int64_t{0},
        al_len(al_at_c<3>(mfn)),
        counted_p,
        plan,
        errs18
      );
    } else {
      return errs18;
    }
  }();
  const auto final_errs = al_reverse(errs19);
  return al_list(al_is_null(final_errs), final_errs);
}

/// AArch64 cold-safepoint kinds (W13-A): every MIR flag-256 instruction of blocks [i, n) is a flag-257 `l.alloc` or a
/// clobber-free `call` / `call.u` / `call.rt` that kept its safepoint and call bits (never `call.clo`, `call.ext*`, a
/// `nogc` or NHR-demoted call), and a plan holding a GC save slot needs a counted frame.
[[nodiscard]] AlVal xa_air_ra_chk_a64_csp_blks(auto blks, auto i, auto n, auto counted_p, auto plan, auto errs) {
  if (i >= n) {
    if ((!al_truthy(counted_p)) && al_truthy(xa_air_ra_chk_plan_has_gc_p(plan))) {
      return al_cons("A64 cold-safepoint save plan holds a GC save slot in an uncounted frame", errs);
    } else {
      return errs;
    }
  } else {
    const auto ms = al_at_c<4>(al_vec_ref(blks, i));
    return xa_air_ra_chk_a64_csp_blks(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      counted_p,
      plan,
      xa_air_ra_chk_a64_csp_insts(ms, int64_t{0}, al_len(ms), errs)
    );
  }
}

/// Per-instruction body of xa-air-ra-chk-a64-csp-blks over minsts[i, n).
[[nodiscard]] AlVal xa_air_ra_chk_a64_csp_insts(auto ms, auto i, auto n, auto errs) {
  if (i >= n) {
    return errs;
  } else {
    const auto mi = al_vec_ref(ms, i);
    const auto op = al_at_c<0>(mi);
    const auto fl = al_at_c<4>(mi);
    const auto bad = ((!((fl & int64_t{256}) == int64_t{0})) &&
      (!(al_truthy([&]() -> AlVal {
        if (al_equal(op, "l.alloc")) {
          return ((fl & int64_t{259}) == int64_t{257});
        } else {
          return ((al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt")) &&
            ((fl & int64_t{3}) == int64_t{3}) &&
            al_is_null(al_at_c<3>(mi)));
        }
      }()))));
    return xa_air_ra_chk_a64_csp_insts(
      ms,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_truthy(bad), [&]() { return al_cons(al_cat("A64 cold safepoint on an ineligible instruction: ", al_str(op)), errs); }, [&]() { return errs; })
    );
  }
}

/// True when a save plan `((pos (reg save-loc rk) ...) ...)` uses a GC save slot.
[[nodiscard]] AlVal xa_air_ra_chk_plan_has_gc_p(auto plan) {
  if (al_is_null(plan)) {
    return nullptr;
  } else if (al_truthy(xa_air_ra_chk_ents_have_gc_p(al_tail(al_head(plan))))) {
    return true;
  } else {
    return xa_air_ra_chk_plan_has_gc_p(al_tail(plan));
  }
}

/// True when one position's save entries use a GC save slot.
[[nodiscard]] AlVal xa_air_ra_chk_ents_have_gc_p(auto ents) {
  if (al_is_null(ents)) {
    return nullptr;
  } else if (al_truthy(xa_air_ra_gc_slot_p(al_nth(int64_t{1}, al_head(ents))))) {
    return true;
  } else {
    return xa_air_ra_chk_ents_have_gc_p(al_tail(ents));
  }
}

/// Removes the occupancy entry for `vid` from `occ`.
// local
[[nodiscard]] AlVal xa_air_ra_occ_drop_vid(auto occ, int64_t vid, auto acc) {
  if (al_is_null(occ)) {
    return al_reverse(acc);
  } else if (al_at_c<0>(al_tail(al_tail(al_head(occ)))) == vid) {
    return xa_rev_prepend(acc, al_tail(occ));
  } else {
    return xa_air_ra_occ_drop_vid(al_tail(occ), vid, al_cons(al_head(occ), acc));
  }
}

/// True when any vreg in `ps` is currently assigned register name `reg-s` in `loc-map`.
// local
[[nodiscard]] AlVal xa_air_ra_recoal_has_reg_p(auto ps, auto reg_s, auto loc_map) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_equal(al_get(loc_map, al_head(ps)), reg_s)) {
    return true;
  } else {
    return xa_air_ra_recoal_has_reg_p(al_tail(ps), reg_s, loc_map);
  }
}

/// Looks up total edge weight of register index `r` in `(idx . w)` list `ws` (0 if absent).
// local
[[nodiscard]] int64_t xa_air_ra_recoal_reg_w(auto ws, int64_t r) {
  if (al_is_null(ws)) {
    return int64_t{0};
  } else if (al_head(al_head(ws)) == r) {
    return al_tail(al_head(ws));
  } else {
    return xa_air_ra_recoal_reg_w(al_tail(ws), r);
  }
}

/// Picks the heaviest register `r != cur` from `(idx . w)` list `ws` beating `best-w` that fits `rs` without soft hit.
// local
[[nodiscard]] int64_t xa_air_ra_recoal_best(auto ws, int64_t cur, auto occ, auto rs, auto softv, int64_t vid, int64_t best, int64_t best_w) {
  if (al_is_null(ws)) {
    return best;
  } else {
    const auto r = al_head(al_head(ws));
    const auto w = al_tail(al_head(ws));
    if ((!(r == cur)) &&
      (w > best_w) &&
      al_truthy(xa_air_ra_lx_fits_all_p(al_vec_ref(occ, r), rs)) &&
      (al_is_null(softv) ||
        al_is_null(al_vec_ref(softv, r)) ||
        (!(al_truthy(xa_air_ra_soft_hit_p(al_vec_ref(softv, r), vid, rs)))))) {
      return xa_air_ra_recoal_best(al_tail(ws), cur, occ, rs, softv, vid, r, w);
    } else {
      return xa_air_ra_recoal_best(al_tail(ws), cur, occ, rs, softv, vid, best, best_w);
    }
  }
}

/// Post-scan weighted edge-copy re-coalescing: moves non-fixed intervals (whose tie hints are unsatisfied and have no
/// coalesced tie-child) into an already-used `ein`/`eout` partner register strictly increasing total coalesced edge weight.
[[nodiscard]] AlVal xa_air_ra_lx_recoal_loop(auto ivs, auto cx, auto loc_map, auto occ, int64_t used) {
  if (al_is_null(ivs)) {
    return loc_map;
  } else {
    const auto iv = al_head(ivs);
    const auto vid = al_at_c<0>(iv);
    const auto ein = xa_air_ra_iv_ein(iv);
    const auto eout = xa_air_ra_iv_eout(iv);
    const auto ecw = al_if((al_len(cx) > int64_t{14}), [&]() { return al_at_c<14>(cx); }, [&]() { return nullptr; });
    const auto cur_s = [&]() -> AlVal {
      if ((!al_is_null(ecw)) &&
        ((!al_is_null(ein)) || (!al_is_null(eout))) &&
        (al_at_c<2>(iv) >= int64_t{0}) &&
        al_is_null(al_at_c<6>(iv)) &&
        al_is_null(xa_air_ra_iv_croot(iv))) {
        return al_get(loc_map, vid);
      } else {
        return nullptr;
      }
    }();
    const auto t0 = al_at_c<7>(iv);
    const auto t2 = xa_air_ra_iv_tied2(iv);
    if ((!al_is_str(cur_s)) ||
      ((!al_is_null(t0)) && al_equal(al_get(loc_map, t0), cur_s)) ||
      ((!al_is_null(t2)) && al_equal(al_get(loc_map, t2), cur_s)) ||
      ((al_len(cx) > int64_t{16}) &&
        al_truthy(xa_air_ra_recoal_has_reg_p(al_get(al_at_c<16>(cx), vid), cur_s, loc_map)))) {
      return xa_air_ra_lx_recoal_loop(al_tail(ivs), cx, loc_map, occ, used);
    } else {
      const auto code = xa_air_ra_lx_cand_code(iv, al_at_c<3>(cx));
      const auto cur = al_get(al_at_c<5>(cx), cur_s);
      const auto pmask = al_at_c<7>(cx);
      const auto cmask = [&]() -> AlVal {
        if (al_is_null(code)) {
          return int64_t{0};
        } else if ((code == int64_t{1}) && al_has(al_at_c<13>(cx), xa_air_ra_iv_class(iv))) {
          return xa_air_ra_bm_andnot(al_at_c<1>(pmask), al_at_c<0>(pmask));
        } else {
          return al_vec_ref(pmask, code);
        }
      }();
      const auto elig = al_if((al_is_null(code) || al_is_null(cur)), [&]() { return int64_t{0}; }, [&]() { return (xa_air_ra_bm_andnot(cmask, xa_air_ra_lx_clob_mask(iv, cx)) & used); });
      const auto rs = xa_air_ra_iv_ranges(iv);
      const auto wmask = al_if((elig == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return (elig | al_shl(int64_t{1}, cur)); });
      const auto ws = [&]() -> AlVal {
        if (elig == int64_t{0}) {
          return nullptr;
        } else {
          return xa_air_ra_pw_add(
            eout,
            vid,
            nullptr,
            loc_map,
            al_at_c<5>(cx),
            ecw,
            wmask,
            xa_air_ra_pw_add(ein, vid, true, loc_map, al_at_c<5>(cx), ecw, wmask, nullptr)
          );
        }
      }();
      const auto cw = al_if(al_is_null(ws), [&]() { return int64_t{0}; }, [&]() { return xa_air_ra_recoal_reg_w(ws, cur); });
      const auto r = al_if(al_is_null(ws), [&]() { return int64_t{-1}; }, [&]() { return xa_air_ra_recoal_best(ws, cur, occ, rs, al_at_c<11>(cx), vid, int64_t{-1}, cw); });
      if (r < int64_t{0}) {
        return xa_air_ra_lx_recoal_loop(al_tail(ivs), cx, loc_map, occ, used);
      } else {
        const auto occ1 = al_vec_set(occ, cur, xa_air_ra_occ_drop_vid(al_vec_ref(occ, cur), vid, nullptr));
        const auto occ2 = al_vec_set(occ1, r, al_cons(al_cons(al_at_c<3>(iv), al_cons(rs, iv)), al_vec_ref(occ1, r)));
        return xa_air_ra_lx_recoal_loop(
          al_tail(ivs),
          cx,
          al_put(loc_map, vid, al_vec_ref(al_at_c<4>(cx), r)),
          occ2,
          used
        );
      }
    }
  }
}

/// True when MIR instruction `mi` defines `cv` as a branch-fusible compare, fcmp, or overflow/carry flag.
// local
[[nodiscard]] bool xa_air_ra_fused_cmp_def_p(auto mi, int64_t cv) {
  const auto op = al_at_c<0>(mi);
  const auto ds = al_at_c<2>(mi);
  if (al_is_pair(ds) && al_is_null(al_tail(ds)) && (al_at_c<1>(al_head(ds)) == cv)) {
    return (al_equal(op, "l.ult") ||
      al_equal(op, "l.lt") ||
      al_equal(op, "l.eq") ||
      al_equal(op, "l.ne") ||
      al_equal(op, "l.gt") ||
      al_equal(op, "l.ge") ||
      al_equal(op, "l.le") ||
      al_equal(op, "l.ule") ||
      al_equal(op, "l.ugt") ||
      al_equal(op, "l.uge") ||
      al_equal(op, "l.fcmp"));
  } else if (al_is_pair(ds) && al_is_pair(al_tail(ds)) && (al_at_c<1>(al_head(al_tail(ds))) == cv)) {
    return (al_equal(op, "l.add.ovf") ||
      al_equal(op, "l.sub.ovf") ||
      al_equal(op, "l.mul.ovf") ||
      al_equal(op, "l.add.c") ||
      al_equal(op, "l.sub.c"));
  } else {
    return false;
  }
}

/// Discounts pure-immediate x86-64 `l.add` constants (`uses == nil`, weight <= 450) so live loop values beat remat constants.
// local
// !unique: wm: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_wv_const_insts(auto minsts, int64_t i, int64_t n, std::vector<int64_t> wm) {
  if (i >= n) {
    return wm;
  } else {
    const auto mi = al_vec_ref(minsts, i);
    const auto ds = al_at_c<2>(mi);
    const auto v = [&]() -> AlVal {
      if (al_is_null(al_at_c<1>(mi)) &&
        al_is_pair(ds) &&
        al_is_null(al_tail(ds)) &&
        al_equal(al_at_c<0>(mi), "l.add")) {
        return al_at_c<1>(al_head(ds));
      } else {
        return int64_t{-1};
      }
    }();
    const auto c = al_if((al_is_int(v) && (v >= int64_t{0}) && (v < al_len(wm))), [&]() { return al_vec_ref(wm, v); }, [&]() { return int64_t{0}; });
    return xa_air_ra_wv_const_insts(
      minsts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(((c > int64_t{0}) && (c <= int64_t{450})), [&]() { return al_vec_set(wm, v, xa_air_ra_max2(int64_t{1}, al_shr(c, int64_t{4}))); }, [&]() { return wm; })
    );
  }
}

/// Zeros spill weight for single-use branch-fused `b1` flags (`cmp/fcmp/ovf + br`) and discounts x86-64 `l.add` constants.
// local
// !unique: wm: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_wv_post_blks(auto ord, auto blks, auto dv, auto x64_p, std::vector<int64_t> wm) {
  if (al_is_null(ord)) {
    return wm;
  } else {
    const auto bid = al_head(ord);
    const auto blk = al_vec_ref(blks, bid);
    const auto ms = al_at_c<4>(blk);
    const auto nm = al_len(ms);
    const auto bw = xa_air_ra_w_blk_bw(blk, bid, dv);
    const std::vector<int64_t> w1 = al_if(al_truthy(x64_p), [&]() { return xa_air_ra_wv_const_insts(ms, int64_t{0}, nm, wm); }, [&]() { return wm; }); // !unique
    const auto tm = al_if((nm >= int64_t{2}), [&]() { return al_vec_ref(ms, al_fx_sub(nm, int64_t{1})); }, [&]() { return nullptr; });
    const auto tus = al_if(((!al_is_null(tm)) && al_equal(al_at_c<0>(tm), "br")), [&]() { return al_at_c<1>(tm); }, [&]() { return nullptr; });
    const auto cv = al_if((al_is_pair(tus) && al_is_null(al_tail(tus))), [&]() { return al_at_c<1>(al_head(tus)); }, [&]() { return int64_t{-1}; });
    const auto zero_p = (al_is_int(cv) &&
      (cv >= int64_t{0}) &&
      (cv < al_len(w1)) &&
      (al_vec_ref(w1, cv) == al_fx_mul(bw, int64_t{2})) &&
      xa_air_ra_fused_cmp_def_p(al_vec_ref(ms, al_fx_sub(nm, int64_t{2})), cv));
    return xa_air_ra_wv_post_blks(
      al_tail(ord),
      blks,
      dv,
      x64_p,
      al_if(al_truthy(zero_p), [&]() { return al_vec_set(w1, cv, int64_t{0}); }, [&]() { return w1; })
    );
  }
}

/// Computes target-aware loop-depth spill weights (fused-`b1` zeroing and x86-64 const decay before `pwf_` downweight).
[[nodiscard]] AlVal xa_air_ra_compute_weights_impl(auto order, auto blks, auto vregs, auto target) {
  const auto dv = xa_air_ra_loop_depths(order, blks);
  const auto n = al_if(al_is_vec(vregs), [&]() { return xa_air_ra_w_dense_len(vregs, int64_t{0}, al_len(vregs), int64_t{0}); }, [&]() { return int64_t{-1}; });
  if (n < int64_t{0}) {
    return xa_air_ra_w_blks(order, blks, dv, AlMap{});
  } else {
    return xa_air_ra_wv_depri_pwf(
      vregs,
      int64_t{0},
      al_len(vregs),
      xa_air_ra_wv_post_blks(
        order,
        blks,
        dv,
        ((!al_is_null(target)) && al_equal(xa_air_ra_tgt_name(target), "x86-64")),
        xa_air_ra_wv_blks(order, blks, dv, al_i64_vec_make(n, int64_t{0}))
      )
    );
  }
}

