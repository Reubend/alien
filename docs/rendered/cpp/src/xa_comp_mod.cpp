// [Alien pure view (cpp) | 160 fns, 0 structs | 5 effectful]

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
template <typename A, typename B> inline auto al_shl(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) << (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL));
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
template <typename T> inline bool al_is_sym(const T& x) {
  if constexpr (requires { x.is_sym(); }) return x.is_sym();
  else if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_sym(*x);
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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::vector<std::string> al_sys_argv() { return {}; }
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }

/// List of strings used across compiler-driver symbol, export, and path tables.
using XaCompStrList = std::vector<std::string>;

/// Pair of strings used for compiler-driver name/label mappings.
using XaCompStrPair = std::pair<std::string, std::string>;

/// Map from string labels or symbols to 64-bit offsets or indices.
using XaCompU64Map = std::unordered_map<std::string, int64_t>;

/// Generic association list mapping keys of type `k` to values of type `v`.
template <typename K = AlVal, typename V = AlVal>
using XaCompAlist = std::vector<std::pair<K, V>>;

/// String-keyed association list alias for compiler-driver tables.
template <typename V = AlVal>
using XaCompStrAlist = std::vector<std::pair<std::string, V>>;

/// Fixnum-keyed association list alias for compiler-driver tables.
template <typename V = AlVal>
using XaCompFxAlist = std::vector<std::pair<int64_t, V>>;

/// Checked unary predicate function type used by compiler-driver filters.
template <typename A = AlVal>
using XaCompPred = std::function<bool(A)>;

[[nodiscard]] AlVal xa_cflags_tc_core(auto cflags, auto no_tc, auto strict_tc, auto pend, auto mt, auto acr);
[[nodiscard]] AlVal xa_cflags_keep11(auto ncf, auto cf);
[[nodiscard]] AlVal xa_cg_int_fix_into(auto n, auto reg, auto mod);
[[nodiscard]] AlVal xa_init_emit_qval_cont(auto kstk, auto qenv, auto acc);
[[nodiscard]] AlVal xa_init_emit_qval_eval(auto qv, auto dst, auto slot, auto qenv, auto acc, auto kstk);
[[nodiscard]] AlVal xa_init_build_qval_eval(auto qv, auto ctx, auto mod, auto kstk);
[[nodiscard]] AlVal xa_parse_lam_btbl_fid(auto lbl, auto objpfx);
[[nodiscard]] AlVal xa_emit_data_btbl(auto mod, auto acc);
[[nodiscard]] AlVal xa_build_user_data_shaken(auto mod, auto live_m);
[[nodiscard]] AlVal xa_par_add_event_defs(auto evts, auto tbl, auto acc);
[[nodiscard]] AlVal xa_par_fill_cacc(auto cacc, int64_t rev_idx, int64_t dst, std::vector<int64_t> out, auto rels_fwd);
[[nodiscard]] AlVal xa_air_m4b_tail_bfs_add(auto ks, auto bmap, auto excl, auto wl);

/// Escape a string for embedding in a JSON literal (delegating to `xa-std-jx-loop`).
[[nodiscard]] AlVal xa_json_esc_str(auto s) {
  return xa_std_jx_loop(s, int64_t{0}, al_len(s), nullptr);
}

/// Generate synthetic `__xa_tr_pN` parameter names so `--trace` instrumentation never collides with user parameter names.
[[nodiscard]] AlVal xa_trace_fresh_params(auto params, auto idx, auto acc) {
  if (al_is_null(params)) {
    return al_reverse(acc);
  } else {
    return xa_trace_fresh_params(
      al_tail(params),
      (idx + int64_t{1}),
      al_cons(al_sym(al_cat("__xa_tr_p", al_str(idx))), acc)
    );
  }
}

/// Run AIR's return-arity fixed-point analysis across the module so `--trace` wrappers preserve multi-value returns.
[[nodiscard]] AlVal xa_trace_retcounts(auto mod) {
  const auto funs = xa_cmod_xcmfuns(mod);
  const auto declarations = xa_nth_safe(int64_t{5}, xa_cmod_cflags(mod));
  const auto defs = xa_contract_retcnt_defs(
    al_if(al_is_null(funs), [&]() { return nullptr; }, [&]() { return al_map_keys(funs); }),
    funs,
    declarations,
    nullptr
  );
  const auto seed = xa_air_l_fnsigs_to_retmap_defs(defs, AlMap{});
  return xa_air_l_retcnt_fp_loop(defs, seed, al_fx_add(xa_list_len(defs), int64_t{2}));
}

/// Test whether a compiler runtime flag consumes the following argv element as its value.
[[nodiscard]] AlVal xa_cli_val_flag_p(auto a) {
  return xa_str_in(
    a,
    "--call",
    "--args",
    "--arg",
    "--int-arg",
    "--file-arg",
    "--file-arg2",
    "--aln-file-arg",
    "--aln-manifest",
    "--out",
    "--out-elf",
    "--out-elf-hex",
    "--out-elf-raw",
    "--jit-aln",
    "--gc-size",
    "--gc-thresh",
    "-s",
    "--bench",
    "--repl-init",
    "--repl-step",
    "--repl-reply",
    "--turn-sep",
    "--script-file"
  );
}

/// Scan an argv tail (excluding `argv[0]`) before `--` for `--no-typecheck`, skipping values of value-taking flags.
[[nodiscard]] AlVal xa_cli_no_typecheck_loop(auto argv) {
  if (al_is_null(al_is_pair(argv))) {
    return nullptr;
  } else {
    const auto a = al_head(argv);
    if (al_equal(a, "--")) {
      return nullptr;
    } else if (al_equal(a, "--no-typecheck")) {
      return true;
    } else if (al_truthy(xa_cli_val_flag_p(a))) {
      const auto rest = al_tail(argv);
      if (al_is_pair(rest)) {
        return xa_cli_no_typecheck_loop(al_tail(rest));
      } else {
        return nullptr;
      }
    } else {
      return xa_cli_no_typecheck_loop(al_tail(argv));
    }
  }
}

/// Check the live compiler process argv (skipping `argv[0]`) for `--no-typecheck` directly (safe inside sandbox compile mode 1).
// effects: !io
[[nodiscard]] AlVal xa_cli_no_typecheck_direct_p() {
  const auto av = al_sys_argv();
  if (al_is_pair(av)) {
    return xa_cli_no_typecheck_loop(al_tail(av));
  } else {
    return nullptr;
  }
}

/// Check the compiler process argv (skipping `argv[0]`) for `--no-typecheck`, falling back to `nil` under Stage-0 VM where `sys-argv` is absent.
// effects: (!io !try)
[[nodiscard]] AlVal xa_cli_no_typecheck_p() {
  const auto r = al_try([=]() -> AlVal {
    return al_sys_argv();
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_pair(al_at_c<1>(r))) {
    return xa_cli_no_typecheck_loop(al_tail(al_at_c<1>(r)));
  } else {
    return nullptr;
  }
}

/// Scan an argv tail (excluding `argv[0]`) before `--` for `--strict-types`, skipping values of value-taking flags.
[[nodiscard]] AlVal xa_cli_strict_types_loop(auto argv) {
  if (al_is_null(al_is_pair(argv))) {
    return nullptr;
  } else {
    const auto a = al_head(argv);
    if (al_equal(a, "--")) {
      return nullptr;
    } else if (al_equal(a, "--strict-types")) {
      return true;
    } else if (al_truthy(xa_cli_val_flag_p(a))) {
      const auto rest = al_tail(argv);
      if (al_is_pair(rest)) {
        return xa_cli_strict_types_loop(al_tail(rest));
      } else {
        return nullptr;
      }
    } else {
      return xa_cli_strict_types_loop(al_tail(argv));
    }
  }
}

/// Check the live compiler process argv (skipping `argv[0]`) for `--strict-types` directly (safe inside sandbox compile mode 1).
// effects: !io
[[nodiscard]] AlVal xa_cli_strict_types_direct_p() {
  const auto av = al_sys_argv();
  if (al_is_pair(av)) {
    return xa_cli_strict_types_loop(al_tail(av));
  } else {
    return nullptr;
  }
}

/// Check the compiler process argv (skipping `argv[0]`) for `--strict-types`, falling back to `nil` under Stage-0 VM where `sys-argv` is absent.
// effects: (!io !try)
[[nodiscard]] AlVal xa_cli_strict_types_p() {
  const auto r = al_try([=]() -> AlVal {
    return al_sys_argv();
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_pair(al_at_c<1>(r))) {
    return xa_cli_strict_types_loop(al_tail(al_at_c<1>(r)));
  } else {
    return nullptr;
  }
}

/// Return `cflags` with slot 6 (`no-tc`) and slot 8 (`strict-tc`) set, preserving slots 0..5, slot 7 (`pend`), slot 9 (`mt-opts`), slot 10 (`acr-preempt`), and slot 11.
[[nodiscard]] AlVal xa_cflags_with_tc(auto cflags, auto no_tc, auto strict_tc) {
  const auto pend = xa_nth_safe(int64_t{7}, cflags);
  const auto mt = xa_nth_safe(int64_t{9}, cflags);
  const auto acr = xa_nth_safe(int64_t{10}, cflags);
  if (al_is_null(no_tc) && al_is_null(strict_tc)) {
    return cflags;
  } else {
    return xa_cflags_keep11(xa_cflags_tc_core(cflags, no_tc, strict_tc, pend, mt, acr), cflags);
  }
}

/// Slots 0..10 of `cflags` with `no-tc`/`strict-tc` applied (xa-cflags-with-tc re-attaches slot 11 afterwards).
[[nodiscard]] AlVal xa_cflags_tc_core(auto cflags, auto no_tc, auto strict_tc, auto pend, auto mt, auto acr) {
  if (!al_is_null(acr)) {
    return al_list(
      xa_nth_safe(int64_t{0}, cflags),
      xa_nth_safe(int64_t{1}, cflags),
      xa_nth_safe(int64_t{2}, cflags),
      xa_nth_safe(int64_t{3}, cflags),
      xa_nth_safe(int64_t{4}, cflags),
      xa_nth_safe(int64_t{5}, cflags),
      (!al_is_null(no_tc)),
      pend,
      (!al_is_null(strict_tc)),
      mt,
      acr
    );
  } else if (!al_is_null(mt)) {
    return al_list(
      xa_nth_safe(int64_t{0}, cflags),
      xa_nth_safe(int64_t{1}, cflags),
      xa_nth_safe(int64_t{2}, cflags),
      xa_nth_safe(int64_t{3}, cflags),
      xa_nth_safe(int64_t{4}, cflags),
      xa_nth_safe(int64_t{5}, cflags),
      (!al_is_null(no_tc)),
      pend,
      (!al_is_null(strict_tc)),
      mt
    );
  } else if (al_is_null(strict_tc)) {
    if (al_is_null(pend)) {
      return al_list(
        xa_nth_safe(int64_t{0}, cflags),
        xa_nth_safe(int64_t{1}, cflags),
        xa_nth_safe(int64_t{2}, cflags),
        xa_nth_safe(int64_t{3}, cflags),
        xa_nth_safe(int64_t{4}, cflags),
        xa_nth_safe(int64_t{5}, cflags),
        true
      );
    } else {
      return al_list(
        xa_nth_safe(int64_t{0}, cflags),
        xa_nth_safe(int64_t{1}, cflags),
        xa_nth_safe(int64_t{2}, cflags),
        xa_nth_safe(int64_t{3}, cflags),
        xa_nth_safe(int64_t{4}, cflags),
        xa_nth_safe(int64_t{5}, cflags),
        true,
        pend
      );
    }
  } else {
    return al_list(
      xa_nth_safe(int64_t{0}, cflags),
      xa_nth_safe(int64_t{1}, cflags),
      xa_nth_safe(int64_t{2}, cflags),
      xa_nth_safe(int64_t{3}, cflags),
      xa_nth_safe(int64_t{4}, cflags),
      xa_nth_safe(int64_t{5}, cflags),
      (!al_is_null(no_tc)),
      pend,
      true
    );
  }
}

/// Re-attach slot 10 (`acr-preempt`) and slot 11 (`fp-contract=fast`) from `cf` onto `ncf`, keeping defaults byte-identical.
[[nodiscard]] AlVal xa_cflags_keep11(auto ncf, auto cf) {
  const auto a10 = xa_nth_safe(int64_t{10}, cf);
  const auto ncf1 = [&]() -> AlVal {
    if ((!al_is_null(a10)) && al_is_null(xa_nth_safe(int64_t{10}, ncf))) {
      return al_list(
        xa_nth_safe(int64_t{0}, ncf),
        xa_nth_safe(int64_t{1}, ncf),
        xa_nth_safe(int64_t{2}, ncf),
        xa_nth_safe(int64_t{3}, ncf),
        xa_nth_safe(int64_t{4}, ncf),
        xa_nth_safe(int64_t{5}, ncf),
        xa_nth_safe(int64_t{6}, ncf),
        xa_nth_safe(int64_t{7}, ncf),
        xa_nth_safe(int64_t{8}, ncf),
        xa_nth_safe(int64_t{9}, ncf),
        a10
      );
    } else {
      return ncf;
    }
  }();
  const auto k = xa_nth_safe(int64_t{11}, cf);
  if (al_is_null(k)) {
    return ncf1;
  } else {
    return xa_xao_cflags_put11(ncf1, int64_t{0}, k, nullptr);
  }
}

/// Report whether static type checking is disabled on `mod` (`cflags` slot 6 = `no-tc`).
[[nodiscard]] AlVal xa_cmod_no_typecheck_p(auto mod) {
  return (!(al_is_null(xa_nth_safe(int64_t{6}, xa_cmod_cflags(mod)))));
}

/// Report whether strict static type checking is enabled on `mod` (`cflags` slot 8 = `strict-tc`, unless `no-tc` is set).
[[nodiscard]] AlVal xa_cmod_strict_types_p(auto mod) {
  const auto cf = xa_cmod_cflags(mod);
  return (al_is_null(xa_nth_safe(int64_t{6}, cf)) && (!(al_is_null(xa_nth_safe(int64_t{8}, cf)))));
}

/// Construct a frozen multi-target/object-mode options record stored in `cflags` slot 9.
[[nodiscard]] AlVal xa_mt_opts_mk(auto tgt_desc, auto out_obj_p, auto lib_mode_p, auto lib_prefix, auto minos, auto sdk_ver) {
  return al_list(tgt_desc, out_obj_p, lib_mode_p, lib_prefix, minos, sdk_ver);
}

/// Return the optional multi-target options record from `mod` (`cflags` slot 9), or nil for stock static ELF64.
[[nodiscard]] AlVal xa_cmod_mt_opts(auto mod) {
  return xa_nth_safe(int64_t{9}, xa_cmod_cflags(mod));
}

/// Return the active target descriptor for `mod` (defaulting to x86-64-linux when unset).
[[nodiscard]] AlVal xa_cmod_target_desc(auto mod) {
  const auto mo = xa_cmod_mt_opts(mod);
  if (al_is_pair(mo) && (!(al_is_null(al_nth(int64_t{0}, mo))))) {
    return al_nth(int64_t{0}, mo);
  } else {
    return xa_tgt_lookup("x86-64-linux");
  }
}

/// Return non-nil when `mod` is compiling to a relocatable object file (--out-obj).
[[nodiscard]] AlVal xa_cmod_out_obj_p(auto mod) {
  const auto mo = xa_cmod_mt_opts(mod);
  return (al_is_pair(mo) && (!(al_is_null(al_nth(int64_t{1}, mo)))));
}

/// Return non-nil when `mod` is compiling in C-callable library mode (--lib).
[[nodiscard]] AlVal xa_cmod_lib_mode_p(auto mod) {
  const auto mo = xa_cmod_mt_opts(mod);
  return (al_is_pair(mo) && (!(al_is_null(al_nth(int64_t{2}, mo)))));
}

/// Return the --lib-prefix identifier string for `mod` (default "").
[[nodiscard]] AlVal xa_cmod_lib_prefix(auto mod) {
  const auto mo = xa_cmod_mt_opts(mod);
  if (al_is_pair(mo) && al_is_str(al_nth(int64_t{3}, mo))) {
    return al_nth(int64_t{3}, mo);
  } else {
    return "";
  }
}

/// Return `mt-opts` with slot 7 (`strict-c-abi`) set when `strict-p` is non-nil, preserving slots 0..6; else `mo` unchanged.
[[nodiscard]] AlVal xa_mt_opts_with_strict_c_abi(auto mo, auto strict_p) {
  if (al_is_null(strict_p)) {
    return mo;
  } else {
    return al_list(
      al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{0}, mo); }, [&]() { return nullptr; }),
      al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{1}, mo); }, [&]() { return nullptr; }),
      al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{2}, mo); }, [&]() { return nullptr; }),
      al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{3}, mo); }, [&]() { return ""; }),
      al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{4}, mo); }, [&]() { return int64_t{0}; }),
      al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{5}, mo); }, [&]() { return int64_t{0}; }),
      al_if(al_is_pair(mo), [&]() { return xa_nth_safe(int64_t{6}, mo); }, [&]() { return nullptr; }),
      true
    );
  }
}

/// Construct `mt-opts` with optional AArch64 LSE/dotprod overrides and CLI `--strict-c-abi` flag attached.
// effects: (!io !try)
[[nodiscard]] AlVal xa_mt_opts_mk_cli(auto tgt_desc, auto out_obj_p, auto lib_mode_p, auto lib_prefix, auto minos, auto sdk_ver, auto lse_mode) {
  return xa_be_a64_mt_opts_with_dotprod(
    xa_mt_opts_with_strict_c_abi(
      xa_be_a64_mt_opts_with_lse(
        xa_mt_opts_mk(tgt_desc, out_obj_p, lib_mode_p, lib_prefix, minos, sdk_ver),
        lse_mode
      ),
      xa_ffi_cli_strict_c_abi_p()
    ),
    xa_be_a64_cli_dotprod_p()
  );
}

/// Return non-nil when `--strict-c-abi` is active on `mod` (`mt-opts` slot 7).
[[nodiscard]] AlVal xa_cmod_strict_c_abi_p(auto mod) {
  const auto mo = xa_cmod_mt_opts(mod);
  return (al_is_pair(mo) && (!(al_is_null(xa_nth_safe(int64_t{7}, mo)))));
}

/// Return `cflags` with slot 9 (`mt-opts`) attached while preserving slots 0..8, slot 10 (`acr-preempt`) and slot 11.
[[nodiscard]] AlVal xa_cflags_with_mt(auto cflags, auto mt_opts) {
  if (al_is_null(mt_opts)) {
    return cflags;
  } else {
    const auto acr = xa_nth_safe(int64_t{10}, cflags);
    return xa_cflags_keep11(
      [&]() -> AlVal {
        if (!al_is_null(acr)) {
          return al_list(
            xa_nth_safe(int64_t{0}, cflags),
            xa_nth_safe(int64_t{1}, cflags),
            xa_nth_safe(int64_t{2}, cflags),
            xa_nth_safe(int64_t{3}, cflags),
            xa_nth_safe(int64_t{4}, cflags),
            xa_nth_safe(int64_t{5}, cflags),
            xa_nth_safe(int64_t{6}, cflags),
            xa_nth_safe(int64_t{7}, cflags),
            xa_nth_safe(int64_t{8}, cflags),
            mt_opts,
            acr
          );
        } else {
          return al_list(
            xa_nth_safe(int64_t{0}, cflags),
            xa_nth_safe(int64_t{1}, cflags),
            xa_nth_safe(int64_t{2}, cflags),
            xa_nth_safe(int64_t{3}, cflags),
            xa_nth_safe(int64_t{4}, cflags),
            xa_nth_safe(int64_t{5}, cflags),
            xa_nth_safe(int64_t{6}, cflags),
            xa_nth_safe(int64_t{7}, cflags),
            xa_nth_safe(int64_t{8}, cflags),
            mt_opts
          );
        }
      }(),
      cflags
    );
  }
}

/// Report whether ACR preemption is active on `mod` (`cflags` slot 10).
[[nodiscard]] AlVal xa_cmod_acr_preempt_p(auto mod) {
  return (!(al_is_null(xa_nth_safe(int64_t{10}, xa_cmod_cflags(mod)))));
}

/// Return `mod` with `cflags` slot 10 (`acr-preempt`) set while preserving slots 0..9 and slot 11.
[[nodiscard]] AlVal xa_cmod_with_acr_preempt(auto mod) {
  const auto cf = xa_cmod_cflags(mod);
  return xa_cmod_set_cflags(
    mod,
    xa_cflags_keep11(
      al_list(
        xa_nth_safe(int64_t{0}, cf),
        xa_nth_safe(int64_t{1}, cf),
        xa_nth_safe(int64_t{2}, cf),
        xa_nth_safe(int64_t{3}, cf),
        xa_nth_safe(int64_t{4}, cf),
        xa_nth_safe(int64_t{5}, cf),
        xa_nth_safe(int64_t{6}, cf),
        xa_nth_safe(int64_t{7}, cf),
        xa_nth_safe(int64_t{8}, cf),
        xa_nth_safe(int64_t{9}, cf),
        true
      ),
      cf
    )
  );
}

/// Compute and cache per-function return-value counts in `cflags` once when `--trace` is active.
[[nodiscard]] AlVal xa_trace_cache_retcounts(auto mod) {
  if (al_is_null(xa_cmod_trace_fn(mod))) {
    return mod;
  } else {
    const auto cf = xa_cmod_cflags(mod);
    return xa_cmod_set_cflags(
      mod,
      xa_cflags_keep11(
        xa_cflags_with_tc(
          al_list(
            al_nth(int64_t{0}, cf),
            al_nth(int64_t{1}, cf),
            al_nth(int64_t{2}, cf),
            al_nth(int64_t{3}, cf),
            xa_trace_retcounts(mod),
            xa_nth_safe(int64_t{5}, cf),
            nullptr,
            xa_nth_safe(int64_t{7}, cf)
          ),
          xa_nth_safe(int64_t{6}, cf),
          xa_nth_safe(int64_t{8}, cf)
        ),
        cf
      )
    );
  }
}

/// Query the number of return value lanes a traced function can produce (1 for scalar, or inferred MV capacity).
[[nodiscard]] AlVal xa_trace_retcnt(auto name, auto params, auto body, auto mod) {
  if (al_equal(xa_cmod_declared_retcnt(name, mod), int64_t{1})) {
    return int64_t{1};
  } else {
    const auto cached = xa_nth_safe(int64_t{4}, xa_cmod_cflags(mod));
    const auto counts = al_if(al_is_null(cached), [&]() { return xa_trace_retcounts(mod); }, [&]() { return cached; });
    return xa_air_l_retcnt_capacity(xa_air_l_infer_fn_retcnt(body, xa_be_leaf_sp_ty_list(params, nullptr), counts));
  }
}

/// Generate synthetic `__xa_tr_rN` local variable names to capture all return lanes of a traced function.
[[nodiscard]] AlVal xa_trace_result_names(auto n, auto idx, auto acc) {
  if (idx >= n) {
    return al_reverse(acc);
  } else {
    return xa_trace_result_names(
      n,
      al_fx_add(idx, int64_t{1}),
      al_cons(al_sym(al_cat("__xa_tr_r", al_str(idx))), acc)
    );
  }
}

/// Rewrite a function body into a `--trace` wrapper that times execution and logs JSON `TRACE {...}` to stderr while preserving MV returns.
[[nodiscard]] AlVal xa_wrap_trace_body(auto fname, auto params, auto tparams, auto body, auto retcnt) {
  const auto pbnds = xa_air_l_ap_binds(params, tparams, nullptr);
  const auto body_expr = [&]() -> AlVal {
    if (al_is_null(pbnds)) {
      if (al_is_null(body)) {
        return nullptr;
      } else if (al_is_null(al_tail(body))) {
        return al_head(body);
      } else {
        return al_cons(al_sym("let"), al_cons(nullptr, body));
      }
    } else if (al_is_null(body)) {
      return al_list(al_sym("let"), pbnds, nullptr);
    } else {
      return al_cons(al_sym("let"), al_cons(pbnds, body));
    }
  }();
  const auto efn = xa_json_esc_str(fname);
  const auto results = xa_trace_result_names(retcnt, int64_t{0}, nullptr);
  const auto primary = al_head(results);
  const auto emit = al_list(
    al_sym("print-err"),
    al_list(
      al_sym("cat"),
      al_cat("TRACE {\"fn\":\"", al_cat(efn, "\",\"args\":")),
      al_list(
        al_sym("cat"),
        al_sym("__xa_tr_args"),
        al_list(
          al_sym("cat"),
          ",\"ret\":",
          al_list(
            al_sym("cat"),
            al_list(al_sym("xa-std-json-str"), al_list(al_sym("format-sexp"), primary)),
            al_list(
              al_sym("cat"),
              ",\"ns\":",
              al_list(
                al_sym("cat"),
                al_list(
                  al_sym("str"),
                  al_list(al_sym("-"), al_list(al_sym("sys-time-ns")), al_sym("__xa_tr_t0"))
                ),
                "}"
              )
            )
          )
        )
      )
    )
  );
  const auto result_expr = al_if((retcnt == int64_t{1}), [&]() { return al_list(al_sym("let"), al_list(al_list(primary, body_expr)), emit, primary); }, [&]() { return al_list(al_sym("mv-let"), results, body_expr, emit, al_cons(al_sym("values"), results)); });
  return al_list(
    al_list(
      al_sym("let"),
      al_list(
        al_list(
          al_sym("__xa_tr_args"),
          al_list(
            al_sym("xa-std-json-str"),
            al_list(al_sym("format-sexp"), al_cons(al_sym("list"), tparams))
          )
        )
      ),
      al_list(
        al_sym("let"),
        al_list(al_list(al_sym("__xa_tr_t0"), al_list(al_sym("sys-time-ns")))),
        result_expr
      )
    )
  );
}

/// Wrap a function's parameters and body with `--trace` logging if its name matches the active trace filter.
[[nodiscard]] AlVal xa_maybe_trace_fn(auto fname, auto params, auto body, auto mod) {
  if (al_truthy(xa_trace_matches_p(xa_cmod_trace_fn(mod), fname))) {
    const auto tparams = xa_trace_fresh_params(params, int64_t{0}, nullptr);
    const auto retcnt = xa_trace_retcnt(fname, params, body, mod);
    return al_cons(tparams, xa_wrap_trace_body(fname, params, tparams, body, retcnt));
  } else {
    return al_cons(params, body);
  }
}

/// Build a module-scoped or XAO-prefixed internal symbol label for literals, strings, symbols, or quotes.
[[nodiscard]] AlVal xa_obj_sym(auto pfx, auto id, auto mod) {
  const auto op = xa_cmod_xcmobjpfx(mod);
  if (al_equal(al_len(op), int64_t{0})) {
    return al_cat(pfx, al_str(id));
  } else {
    return xa_cat3(op, pfx, al_str(id));
  }
}

/// Check whether a function name is module-private (`defun-local`/`def-`) in the current compilation unit.
[[nodiscard]] AlVal xa_is_local_fn_p(auto fname, auto mod) {
  const auto hit = xa_sb_get(fname, xa_cmod_xcmlocals(mod));
  if (al_is_null(hit)) {
    return nullptr;
  } else {
    return al_tail(hit);
  }
}

/// Resolve the assembly/link label for a function entry point in standalone or XAO object-module mode.
[[nodiscard]] AlVal xa_fn_lbl_of(auto fid, auto fname, auto mod) {
  const auto op = xa_cmod_xcmobjpfx(mod);
  if (al_equal(al_len(op), int64_t{0})) {
    return al_cat("xfn_", al_str(fid));
  } else if (al_truthy(xa_is_local_fn_p(fname, mod))) {
    return xa_cat3(op, "xfn:", fname);
  } else {
    return al_cat("xfn:", fname);
  }
}

/// Resolve the static closure-object label for a top-level function in standalone or XAO object-module mode.
[[nodiscard]] AlVal xa_clo_lbl_of(auto fid, auto fname, auto mod) {
  const auto op = xa_cmod_xcmobjpfx(mod);
  if (al_equal(al_len(op), int64_t{0})) {
    return al_cat("xclo_", al_str(fid));
  } else if (al_truthy(xa_is_local_fn_p(fname, mod))) {
    return xa_cat3(op, "xclo:", fname);
  } else {
    return al_cat("xclo:", fname);
  }
}

/// Reserve one stack spill slot in the function context and advance the high-water max-slot watermark.
[[nodiscard]] AlVal xa_ctx_alloc_slot(auto ctx) {
  const auto s = xa_fnctx_xfcslot(ctx);
  const auto ns = (s + int64_t{1});
  const auto mx = xa_max2(xa_fnctx_xfcmaxslot(ctx), ns);
  const auto nctx = xa_fnctx_upd(ctx, al_sym(":slot"), ns, al_sym(":maxslot"), mx);
  return al_cons(s, nctx);
}

/// Reserve a contiguous run of stack spill slots in the function context and update the max-slot watermark.
[[nodiscard]] AlVal xa_ctx_alloc_slots(auto cnt, auto ctx) {
  const auto s = xa_fnctx_xfcslot(ctx);
  const auto ns = (s + cnt);
  const auto mx = xa_max2(xa_fnctx_xfcmaxslot(ctx), ns);
  const auto nctx = xa_fnctx_upd(ctx, al_sym(":slot"), ns, al_sym(":maxslot"), mx);
  return al_cons(s, nctx);
}

/// Rewind the active stack-slot cursor after a scoped subexpression while preserving the max-slot watermark.
[[nodiscard]] AlVal xa_ctx_restore_slot(auto saved, auto ctx) {
  return xa_fnctx_upd(ctx, al_sym(":slot"), saved);
}

/// Materialize an integer literal into a target register, using a tagged fixnum immediate or an interned bignum load.
[[nodiscard]] AlVal xa_cg_int_into(auto n, auto reg, auto mod) {
  if (al_truthy(xa_fixnum_fits(n))) {
    return xa_cg_int_fix_into(n, reg, mod);
  } else {
    const auto pair = xa_cmod_intern_big(al_str(n), mod);
    const auto bid = al_head(pair);
    const auto mod2 = al_tail(pair);
    const auto lbl = xa_obj_sym("xbig_", bid, mod2);
    return xa_emit(mod2, mov_rrip(reg, lbl));
  }
}

/// Load a small integer literal as a shifted tagged fixnum (n * 8) directly into a register.
[[nodiscard]] AlVal xa_cg_int_fix_into(auto n, auto reg, auto mod) {
  const auto n8 = (n * int64_t{8});
  return xa_emit(mod, mov_ri(reg, n8));
}

/// Materialize an integer literal into the primary result register rax.
[[nodiscard]] AlVal xa_cg_int(auto n, auto mod) {
  return xa_cg_int_into(n, int64_t{0}, mod);
}

/// Materialize a string literal into a register, loading the static empty-string singleton or an interned tagged string pointer.
[[nodiscard]] AlVal xa_cg_str_into(auto s, auto reg, auto mod) {
  if (al_equal(al_len(s), int64_t{0})) {
    return xa_emit(mod, mov_rrip(reg, "rt_val_empty_str"));
  } else {
    const auto pair = xa_cmod_intern_str(s, mod);
    const auto sid = al_head(pair);
    const auto mod2 = al_tail(pair);
    const auto lbl = xa_obj_sym("xstr_", sid, mod2);
    const auto mod3 = xa_emit(mod2, lea_rip(reg, lbl));
    return xa_emit(mod3, add_ri(reg, int64_t{2}));
  }
}

/// Materialize a string literal into rax.
[[nodiscard]] AlVal xa_cg_str(auto s, auto mod) {
  return xa_cg_str_into(s, int64_t{0}, mod);
}

/// Materialize a case-folded symbol literal into a register from the interned symbol table or rt_val_t.
[[nodiscard]] AlVal xa_cg_sym_lit_into(auto sname, auto reg, auto mod) {
  const auto low = al_string_downcase(sname);
  if (al_equal(low, "t")) {
    return xa_emit(mod, mov_rrip(reg, "rt_val_t"));
  } else {
    const auto pair = xa_cmod_intern_sym(low, mod);
    const auto sid = al_head(pair);
    const auto mod2 = al_tail(pair);
    const auto lbl = xa_obj_sym("xsym_", sid, mod2);
    return xa_emit(mod2, mov_rrip(reg, lbl));
  }
}

/// Materialize a symbol literal into rax.
[[nodiscard]] AlVal xa_cg_sym_lit(auto sname, auto mod) {
  return xa_cg_sym_lit_into(sname, int64_t{0}, mod);
}

/// True when every symbol name in `symord` fits a 1-byte length prefix (`<= 255` bytes) for O(1)-length startup interning.
// local
[[nodiscard]] bool xa_init_syms_len_ok_p(auto symord) {
  if (al_is_null(symord)) {
    return true;
  } else if (al_len(al_tail(al_head(symord))) <= int64_t{255}) {
    return xa_init_syms_len_ok_p(al_tail(symord));
  } else {
    return false;
  }
}

/// True when `symord` uses the compact length-prefixed startup intern loop (`>= 4` symbols, all `<= 255` bytes).
// local
[[nodiscard]] bool xa_init_syms_loop_p(auto symord) {
  const auto n = xa_list_len(symord);
  return ((n >= int64_t{4}) &&
    (al_fx_mul(n, int64_t{8}) <= int64_t{2147483640}) &&
    xa_init_syms_len_ok_p(symord));
}

/// Emit unrolled startup code interning every module symbol literal directly onto a reverse IR accumulator.
// local
[[nodiscard]] AlVal xa_init_syms_unrolled(auto symord, auto objpfx, auto buf) {
  if (al_is_null(symord)) {
    return buf;
  } else {
    const auto ent = al_head(symord);
    const auto sid = al_head(ent);
    const auto nm = al_tail(ent);
    const auto idstr = al_str(sid);
    const auto slbl = al_if((al_len(objpfx) == int64_t{0}), [&]() { return al_cat("xsym_", idstr); }, [&]() { return xa_cat3(objpfx, "xsym_", idstr); });
    const auto nlbl = al_if((al_len(objpfx) == int64_t{0}), [&]() { return al_cat("xsymn_", idstr); }, [&]() { return xa_cat3(objpfx, "xsymn_", idstr); });
    const auto b1 = xa_asm(
      buf,
      lea_rip(int64_t{7}, nlbl),
      mov_ri(int64_t{6}, al_len(nm)),
      call("rt_intern_buf"),
      mov_ripr(slbl, int64_t{0})
    );
    return xa_init_syms_unrolled(al_tail(symord), objpfx, b1);
  }
}

/// Emit startup code interning every module symbol literal onto `buf`: uses one compact GC-safe O(1)-length loop
/// over contiguous `xsym_*` slots and 1-byte length-prefixed packed `xsymn_*` C-strings when `xa-init-syms-loop-p`
/// holds (zero strlen loop; `rbx` = slot offset and `r14` = byte offset << 3 stay valid fixnums across `rt_intern_buf`).
[[nodiscard]] AlVal xa_init_syms_buf(auto symord, auto objpfx, auto buf) {
  if (xa_init_syms_loop_p(symord)) {
    const auto n = xa_list_len(symord);
    const auto id0 = al_str(al_head(al_head(symord)));
    const auto slbl0 = al_if((al_len(objpfx) == int64_t{0}), [&]() { return al_cat("xsym_", id0); }, [&]() { return xa_cat3(objpfx, "xsym_", id0); });
    const auto nlbl0 = al_if((al_len(objpfx) == int64_t{0}), [&]() { return al_cat("xsymn_", id0); }, [&]() { return xa_cat3(objpfx, "xsymn_", id0); });
    const auto l_lp = al_cat(".Lsi_lp_", objpfx);
    const auto l_dn = al_cat(".Lsi_dn_", objpfx);
    return xa_asm(
      buf,
      mov_ri(int64_t{3}, int64_t{0}),
      mov_ri(int64_t{14}, int64_t{0}),
      label(l_lp),
      cmp_ri(int64_t{3}, al_fx_mul(n, int64_t{8})),
      jcc("ae", l_dn),
      lea_rip(int64_t{7}, nlbl0),
      mov_rr(int64_t{10}, int64_t{14}),
      shr_ri(int64_t{10}, int64_t{3}),
      add_rr(int64_t{7}, int64_t{10}),
      movzx_rm8(int64_t{6}, int64_t{7}, int64_t{-1}),
      lea_rm(int64_t{11}, int64_t{6}, int64_t{2}),
      shl_ri(int64_t{11}, int64_t{3}),
      add_rr(int64_t{14}, int64_t{11}),
      call("rt_intern_buf"),
      lea_rip(int64_t{11}, slbl0),
      add_rr(int64_t{11}, int64_t{3}),
      mov_mr(int64_t{11}, int64_t{0}, int64_t{0}),
      add_ri(int64_t{3}, int64_t{8}),
      jmp(l_lp),
      label(l_dn),
      mov_ri(int64_t{3}, int64_t{7}),
      mov_ri(int64_t{14}, int64_t{7})
    );
  } else {
    return xa_init_syms_unrolled(symord, objpfx, buf);
  }
}

/// Emit startup code parsing every module bignum literal directly onto a reverse IR accumulator without copying `mod`.
[[nodiscard]] AlVal xa_init_bigs_buf(auto bigord, auto objpfx, auto buf) {
  if (al_is_null(bigord)) {
    return buf;
  } else {
    const auto ent = al_head(bigord);
    const auto bid = al_head(ent);
    const auto dec = al_tail(ent);
    const auto idstr = al_str(bid);
    const auto blbl = al_if((al_len(objpfx) == int64_t{0}), [&]() { return al_cat("xbig_", idstr); }, [&]() { return xa_cat3(objpfx, "xbig_", idstr); });
    const auto nlbl = al_if((al_len(objpfx) == int64_t{0}), [&]() { return al_cat("xbign_", idstr); }, [&]() { return xa_cat3(objpfx, "xbign_", idstr); });
    const auto b1 = xa_asm(
      buf,
      lea_rip(int64_t{7}, nlbl),
      mov_ri(int64_t{6}, al_len(dec)),
      call("rt_cstr_to_num"),
      mov_ripr(blbl, int64_t{0})
    );
    return xa_init_bigs_buf(al_tail(bigord), objpfx, b1);
  }
}

/// Format a quote/literal data label from prefix, numeric id, and optional XAO object prefix.
[[nodiscard]] AlVal xa_init_qenv_lbl(auto pfx, auto id, auto objpfx) {
  if (al_len(objpfx) == int64_t{0}) {
    return al_cat(pfx, al_str(id));
  } else {
    return xa_cat3(objpfx, pfx, al_str(id));
  }
}

/// Prepends reversed list `rxs` onto worklist `stk` as `(elem . slot)` entries so elements visit in forward order.
[[nodiscard]] AlVal xa_init_preintern_push_rev(auto rxs, auto slot, auto stk) {
  if (al_is_null(rxs)) {
    return stk;
  } else {
    return xa_init_preintern_push_rev(
      al_tail(rxs),
      slot,
      al_cons(al_cons(al_head(rxs), slot), stk)
    );
  }
}

/// Explicit-stack pre-interner walking quoted datums in exact emission order without recursing on the compiler stack.
[[nodiscard]] AlVal xa_init_preintern_loop(auto stk, auto maxs, auto w, auto mod) {
  if (al_is_null(stk)) {
    return al_list(maxs, w, mod);
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto qv = al_head(it);
    const auto slot = al_tail(it);
    if (al_is_null(qv)) {
      return xa_init_preintern_loop(rem, maxs, al_fx_add(w, int64_t{1}), mod);
    } else if (al_is_int(qv)) {
      return xa_init_preintern_loop(
        rem,
        maxs,
        al_fx_add(w, int64_t{1}),
        al_if(al_truthy(xa_fixnum_fits(qv)), [&]() { return mod; }, [&]() { return al_tail(xa_cmod_intern_big(al_str(qv), mod)); })
      );
    } else if (al_is_str(qv)) {
      return xa_init_preintern_loop(
        rem,
        maxs,
        al_fx_add(w, int64_t{1}),
        al_if((al_len(qv) == int64_t{0}), [&]() { return mod; }, [&]() { return al_tail(xa_cmod_intern_str(qv, mod)); })
      );
    } else if (al_is_sym(qv)) {
      const auto low = al_string_downcase(al_str(qv));
      return xa_init_preintern_loop(
        rem,
        maxs,
        al_fx_add(w, int64_t{1}),
        al_if(al_equal(low, "t"), [&]() { return mod; }, [&]() { return al_tail(xa_cmod_intern_sym(low, mod)); })
      );
    } else if (al_is_f64(qv)) {
      return xa_init_preintern_loop(rem, maxs, al_fx_add(w, int64_t{2}), mod);
    } else if (al_is_null(al_is_pair(qv))) {
      throw std::runtime_error(al_str(al_cat("Unsupported quoted literal value: ", al_format_sexp(qv))));
    } else if (al_is_sym(al_head(qv)) && al_equal(al_str(al_head(qv)), "__xa_vec_lit")) {
      const auto elems = al_tail(qv);
      if (xa_chk_plen(elems, int64_t{0}) < int64_t{0}) {
        throw std::runtime_error(al_str("Malformed vector literal: improper argument list"));
      } else {
        const auto n = xa_list_len(elems);
        if (n == int64_t{0}) {
          return xa_init_preintern_loop(rem, maxs, al_fx_add(w, int64_t{3}), mod);
        } else {
          const auto slot1 = al_if(al_truthy(xa_init_qvec_staged_p(slot, n)), [&]() { return al_fx_add(slot, n); }, [&]() { return al_fx_add(slot, int64_t{1}); });
          const auto max1 = al_if((slot1 > maxs), [&]() { return slot1; }, [&]() { return maxs; });
          return xa_init_preintern_loop(
            xa_init_preintern_push_rev(al_reverse(elems), slot1, rem),
            max1,
            al_fx_add(w, int64_t{3}),
            mod
          );
        }
      }
    } else if (al_is_sym(al_head(qv)) && al_equal(al_str(al_head(qv)), "__xa_map_lit")) {
      return xa_init_preintern_loop(
        al_cons(al_cons(al_tail(qv), slot), rem),
        maxs,
        al_fx_add(w, int64_t{2}),
        mod
      );
    } else {
      const auto sp = xa_be_a64_q_list_split(qv, nullptr);
      const auto revs = al_head(sp);
      const auto tail = al_tail(sp);
      const auto slot1 = al_fx_add(slot, int64_t{1});
      const auto max1 = al_if((slot1 > maxs), [&]() { return slot1; }, [&]() { return maxs; });
      const auto stk1 = al_cons(al_cons(tail, slot1), xa_init_preintern_push_rev(al_reverse(revs), slot1, rem));
      return xa_init_preintern_loop(stk1, max1, al_fx_add(w, int64_t{1}), mod);
    }
  }
}

/// Pre-intern every symbol, string, and bignum inside a quoted datum and return `(maxs weight mod)` without emitting IR.
[[nodiscard]] AlVal xa_init_preintern_qval(auto qv, auto slot, auto maxs, auto w, auto mod) {
  return xa_init_preintern_loop(al_list(al_cons(qv, slot)), maxs, w, mod);
}

/// Pre-intern all module quotes in emission order, returning `(maxs total-weight weighted-quos mod)`.
[[nodiscard]] AlVal xa_init_preintern_quotes(auto quos, auto slot, auto maxs, auto totw, auto wacc, auto mod) {
  if (al_is_null(quos)) {
    return al_list(maxs, totw, al_reverse(wacc), mod);
  } else {
    const auto ent = al_head(quos);
    const auto r = xa_init_preintern_qval(al_tail(ent), slot, maxs, int64_t{0}, mod);
    const auto nmax = al_nth(int64_t{0}, r);
    const auto qw = al_nth(int64_t{1}, r);
    const auto nmod = al_nth(int64_t{2}, r);
    return xa_init_preintern_quotes(
      al_tail(quos),
      slot,
      nmax,
      al_fx_add(totw, qw),
      al_cons(al_cons(qw, ent), wacc),
      nmod
    );
  }
}

/// Emit a pre-interned string literal load into register `reg` as pre-normalized numeric IR onto a reverse accumulator.
[[nodiscard]] AlVal xa_init_emit_str_buf(auto s, auto reg, auto qenv, auto acc) {
  if (al_len(s) == int64_t{0}) {
    return al_cons(al_list(int64_t{16}, reg, "rt_val_empty_str"), acc);
  } else {
    const auto lbl = xa_init_qenv_lbl("xstr_", al_get(al_at_c<1>(qenv), s), al_at_c<3>(qenv));
    return al_cons(al_list(int64_t{11}, reg, int64_t{2}), al_cons(al_list(int64_t{15}, reg, lbl), acc));
  }
}

/// Test whether a quoted datum can load directly into any GPR without runtime calls, GC, or clobbering rax/rsi.
[[nodiscard]] AlVal xa_init_qval_atom_p(auto qv) {
  return (al_is_null(qv) || (al_is_int(qv) && (!al_is_f64(qv))) || al_is_str(qv) || al_is_sym(qv));
}

/// Emit a pre-interned atom (nil, int, str, sym) directly into GPR `dst` onto a reverse IR accumulator.
[[nodiscard]] AlVal xa_init_emit_qatom_dst(auto qv, auto dst, auto qenv, auto acc) {
  if (al_is_null(qv)) {
    return al_cons(al_list(int64_t{4}, dst, int64_t{7}), acc);
  } else if (al_is_int(qv) && (!al_is_f64(qv))) {
    if (al_truthy(xa_fixnum_fits(qv))) {
      return al_cons(al_list(int64_t{4}, dst, (qv * int64_t{8})), acc);
    } else {
      const auto lbl = xa_init_qenv_lbl("xbig_", al_get(al_at_c<2>(qenv), al_str(qv)), al_at_c<3>(qenv));
      return al_cons(al_list(int64_t{16}, dst, lbl), acc);
    }
  } else if (al_is_str(qv)) {
    return xa_init_emit_str_buf(qv, dst, qenv, acc);
  } else {
    const auto low = al_string_downcase(al_str(qv));
    if (al_equal(low, "t")) {
      return al_cons(al_list(int64_t{16}, dst, "rt_val_t"), acc);
    } else {
      const auto lbl = xa_init_qenv_lbl("xsym_", al_get(al_at_c<0>(qenv), low), al_at_c<3>(qenv));
      return al_cons(al_list(int64_t{16}, dst, lbl), acc);
    }
  }
}

/// Tail-recursively emit remaining reversed list elements onto the running tail in `rax`, spilling only before compound cars.
[[nodiscard]] AlVal xa_init_emit_qlist_step(auto revs, auto toff, auto slot1, auto qenv, auto acc, auto kstk) {
  if (al_is_null(revs)) {
    return xa_init_emit_qval_cont(kstk, qenv, acc);
  } else {
    const auto el = al_head(revs);
    if (al_truthy(xa_init_qval_atom_p(el))) {
      const auto a1 = al_cons(al_list(int64_t{1}, int64_t{6}, int64_t{0}), acc);
      const auto a2 = xa_init_emit_qatom_dst(el, int64_t{7}, qenv, a1);
      const auto a3 = al_cons(al_list(int64_t{9}, "rt_b_cons"), a2);
      return xa_init_emit_qlist_step(al_tail(revs), toff, slot1, qenv, a3, kstk);
    } else {
      return xa_init_emit_qval_eval(
        el,
        int64_t{7},
        slot1,
        qenv,
        al_cons(al_list(int64_t{3}, int64_t{5}, toff, int64_t{0}), acc),
        al_cons(al_list(al_sym("list-r"), al_tail(revs), toff, slot1), kstk)
      );
    }
  }
}

/// Continuation dispatcher for `xa-init-emit-qval-eval` keeping deep nested quoted datums in O(1) compiler stack.
[[nodiscard]] AlVal xa_init_emit_qval_cont(auto kstk, auto qenv, auto acc) {
  if (al_is_null(kstk)) {
    return acc;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto tag = al_head(fr);
    if (al_eq(tag, al_sym("dst"))) {
      return xa_init_emit_qval_cont(
        rem,
        qenv,
        al_cons(al_list(int64_t{1}, al_nth(int64_t{1}, fr), int64_t{0}), acc)
      );
    } else if (al_eq(tag, al_sym("map"))) {
      return xa_init_emit_qval_cont(
        rem,
        qenv,
        al_cons(al_list(int64_t{9}, "rt_b_map_from_pairs"), acc)
      );
    } else if (al_eq(tag, al_sym("vec-s"))) {
      const auto rest = al_nth(int64_t{1}, fr);
      const auto sl = al_nth(int64_t{2}, fr);
      const auto slot1 = al_nth(int64_t{3}, fr);
      const auto n = al_nth(int64_t{4}, fr);
      const auto topsl = al_nth(int64_t{5}, fr);
      const auto a1 = al_cons(al_list(int64_t{3}, int64_t{5}, xa_slot_off(al_nth(int64_t{2}, fr)), int64_t{0}), acc);
      if (al_is_null(rest)) {
        return xa_init_emit_qval_cont(
          rem,
          qenv,
          al_cons(al_list(int64_t{9}, "rt_b_vec"), al_cons(al_list(int64_t{14}, int64_t{6}, int64_t{5}, xa_slot_off(topsl)), al_cons(al_list(int64_t{4}, int64_t{7}, n), a1)))
        );
      } else {
        return xa_init_emit_qval_eval(
          al_head(rest),
          int64_t{0},
          slot1,
          qenv,
          a1,
          al_cons(al_list(al_sym("vec-s"), al_tail(rest), al_fx_sub(sl, int64_t{1}), slot1, n, topsl), rem)
        );
      }
    } else if (al_eq(tag, al_sym("vec-h"))) {
      const auto rest = al_nth(int64_t{1}, fr);
      const auto i = al_nth(int64_t{2}, fr);
      const auto voff = al_nth(int64_t{3}, fr);
      const auto slot1 = al_nth(int64_t{4}, fr);
      const auto a1 = al_cons(al_list(int64_t{9}, "rt_rem_slot"), al_cons(al_list(int64_t{11}, int64_t{7}, al_fx_add(int64_t{11}, al_fx_mul(int64_t{8}, i))), al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, voff), acc)));
      if (al_is_null(rest)) {
        return xa_init_emit_qval_cont(
          rem,
          qenv,
          al_cons(al_list(int64_t{2}, int64_t{0}, int64_t{5}, voff), a1)
        );
      } else {
        return xa_init_emit_qval_eval(
          al_head(rest),
          int64_t{6},
          slot1,
          qenv,
          a1,
          al_cons(al_list(al_sym("vec-h"), al_tail(rest), al_fx_add(i, int64_t{1}), voff, slot1), rem)
        );
      }
    } else if (al_eq(tag, al_sym("list-a"))) {
      const auto a1 = al_cons(al_list(int64_t{9}, "rt_b_cons"), xa_init_emit_qatom_dst(al_nth(int64_t{1}, fr), int64_t{7}, qenv, acc));
      return xa_init_emit_qlist_step(
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        al_nth(int64_t{4}, fr),
        qenv,
        a1,
        rem
      );
    } else if (al_eq(tag, al_sym("list-c"))) {
      return xa_init_emit_qval_eval(
        al_nth(int64_t{1}, fr),
        int64_t{7},
        al_nth(int64_t{4}, fr),
        qenv,
        al_cons(al_list(int64_t{3}, int64_t{5}, al_nth(int64_t{3}, fr), int64_t{0}), acc),
        al_cons(al_list(
          al_sym("list-r"),
          al_nth(int64_t{2}, fr),
          al_nth(int64_t{3}, fr),
          al_nth(int64_t{4}, fr)
        ), rem)
      );
    } else {
      const auto a1 = al_cons(al_list(int64_t{9}, "rt_b_cons"), al_cons(al_list(int64_t{2}, int64_t{6}, int64_t{5}, al_nth(int64_t{2}, fr)), acc));
      return xa_init_emit_qlist_step(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        qenv,
        a1,
        rem
      );
    }
  }
}

/// Explicit-stack evaluator emitting pre-normalized numeric IR for any quoted datum into GPR `dst`.
[[nodiscard]] AlVal xa_init_emit_qval_eval(auto qv, auto dst, auto slot, auto qenv, auto acc, auto kstk) {
  if (al_truthy(xa_init_qval_atom_p(qv))) {
    return xa_init_emit_qval_cont(kstk, qenv, xa_init_emit_qatom_dst(qv, dst, qenv, acc));
  } else if (al_is_f64(qv)) {
    const auto a1 = al_cons(al_list(int64_t{9}, "rt_f64_box"), al_cons(al_list(int64_t{79}, int64_t{0}, int64_t{0}), al_cons(al_list(int64_t{4}, int64_t{0}, xa_be_a64_f64_to_bits(qv)), acc)));
    const auto a2 = al_if((dst == int64_t{0}), [&]() { return a1; }, [&]() { return al_cons(al_list(int64_t{1}, dst, int64_t{0}), a1); });
    return xa_init_emit_qval_cont(kstk, qenv, a2);
  } else if (al_is_null(al_is_pair(qv))) {
    throw std::runtime_error(al_str(al_cat("Unsupported quoted literal value: ", al_format_sexp(qv))));
  } else if (al_is_sym(al_head(qv)) && al_equal(al_str(al_head(qv)), "__xa_vec_lit")) {
    const auto elems = al_tail(qv);
    const auto n = xa_list_len(elems);
    const auto k0 = al_if((dst == int64_t{0}), [&]() { return kstk; }, [&]() { return al_cons(al_list(al_sym("dst"), dst), kstk); });
    if (n == int64_t{0}) {
      return xa_init_emit_qval_cont(
        k0,
        qenv,
        al_cons(al_list(int64_t{9}, "rt_b_vec"), al_cons(al_list(int64_t{4}, int64_t{6}, int64_t{0}), al_cons(al_list(int64_t{4}, int64_t{7}, int64_t{0}), acc)))
      );
    } else if (al_truthy(xa_init_qvec_staged_p(slot, n))) {
      const auto slot1 = al_fx_add(slot, n);
      const auto topsl = al_fx_sub(slot1, int64_t{1});
      return xa_init_emit_qval_eval(
        al_head(elems),
        int64_t{0},
        slot1,
        qenv,
        acc,
        al_cons(al_list(al_sym("vec-s"), al_tail(elems), topsl, slot1, n, topsl), k0)
      );
    } else {
      const auto voff = xa_slot_off(slot);
      const auto a1 = al_cons(al_list(int64_t{3}, int64_t{5}, voff, int64_t{0}), al_cons(al_list(int64_t{9}, "rt_w2p_alloc_vec_nil"), al_cons(al_list(int64_t{4}, int64_t{7}, n), acc)));
      return xa_init_emit_qval_eval(
        al_head(elems),
        int64_t{6},
        al_fx_add(slot, int64_t{1}),
        qenv,
        a1,
        al_cons(al_list(al_sym("vec-h"), al_tail(elems), int64_t{0}, voff, al_fx_add(slot, int64_t{1})), k0)
      );
    }
  } else if (al_is_sym(al_head(qv)) && al_equal(al_str(al_head(qv)), "__xa_map_lit")) {
    const auto k0 = al_if((dst == int64_t{0}), [&]() { return kstk; }, [&]() { return al_cons(al_list(al_sym("dst"), dst), kstk); });
    return xa_init_emit_qval_eval(
      al_tail(qv),
      int64_t{7},
      slot,
      qenv,
      acc,
      al_cons(al_list(al_sym("map")), k0)
    );
  } else {
    const auto k0 = al_if((dst == int64_t{0}), [&]() { return kstk; }, [&]() { return al_cons(al_list(al_sym("dst"), dst), kstk); });
    const auto sp = xa_be_a64_q_list_split(qv, nullptr);
    const auto revs = al_head(sp);
    const auto tail = al_tail(sp);
    const auto toff = xa_slot_off(slot);
    const auto slot1 = al_fx_add(slot, int64_t{1});
    const auto el0 = al_head(revs);
    if (al_truthy(xa_init_qval_atom_p(el0))) {
      return xa_init_emit_qval_eval(
        tail,
        int64_t{6},
        slot1,
        qenv,
        acc,
        al_cons(al_list(al_sym("list-a"), el0, al_tail(revs), toff, slot1), k0)
      );
    } else {
      return xa_init_emit_qval_eval(
        tail,
        int64_t{0},
        slot1,
        qenv,
        acc,
        al_cons(al_list(al_sym("list-c"), el0, al_tail(revs), toff, slot1), k0)
      );
    }
  }
}

/// Emit pre-normalized numeric IR materializing a pre-interned quoted datum into GPR `dst` (0=rax, 6=rsi, 7=rdi).
[[nodiscard]] AlVal xa_init_emit_qval_dst(auto qv, auto dst, auto slot, auto qenv, auto acc) {
  return xa_init_emit_qval_eval(qv, dst, slot, qenv, acc, nullptr);
}

/// Emit IR materializing a pre-interned quoted datum into `rax` directly onto a reverse IR accumulator.
[[nodiscard]] AlVal xa_init_emit_qval_buf(auto qv, auto slot, auto qenv, auto acc) {
  return xa_init_emit_qval_dst(qv, int64_t{0}, slot, qenv, acc);
}

/// Stream-compile a slice of quotes one quote at a time directly from pre-normalized label-free IR into `csst`.
[[nodiscard]] AlVal xa_init_par_quotes_loop(auto quos, auto slot, auto o2p, auto qenv, auto csst) {
  if (al_is_null(quos)) {
    return csst;
  } else {
    const auto ent = al_head(quos);
    const auto qid = al_head(ent);
    const auto qv = al_tail(ent);
    const auto qlbl = xa_init_qenv_lbl("xq_", qid, al_at_c<3>(qenv));
    const auto a1 = xa_init_emit_qval_dst(qv, int64_t{0}, slot, qenv, nullptr);
    const auto a2 = al_cons(al_list(int64_t{17}, qlbl, int64_t{0}), a1);
    const auto ir = al_reverse(a2);
    const auto nsst = xa_stream_add_fn_ir_norm(
      ir,
      al_head(csst),
      int64_t{0},
      al_nth(int64_t{1}, csst),
      al_nth(int64_t{2}, csst)
    );
    return xa_init_par_quotes_loop(al_tail(quos), slot, o2p, qenv, nsst);
  }
}

/// `pmap-vec` worker compiling one contiguous weight-balanced quote chunk into packed `(cpos plen pvec rels)` bytes.
[[nodiscard]] AlVal xa_init_par_quote_chunk(auto task) {
  const auto quos = al_nth(int64_t{0}, task);
  const auto slot = al_nth(int64_t{1}, task);
  const auto o2p = al_nth(int64_t{2}, task);
  const auto qenv = al_nth(int64_t{3}, task);
  const auto csst = xa_init_par_quotes_loop(quos, slot, o2p, qenv, xa_stream_new(int64_t{0}, nullptr));
  const auto cpos = al_head(csst);
  const auto packed = xa_par_pack_cacc(al_nth(int64_t{2}, csst), int64_t{0}, nullptr, nullptr);
  return al_list(
    cpos,
    al_nth(int64_t{0}, packed),
    al_nth(int64_t{1}, packed),
    al_nth(int64_t{2}, packed)
  );
}

/// Partition weighted quotes into up to `remk` contiguous order-preserving chunks balanced by node weight.
[[nodiscard]] AlVal xa_init_split_wquos(auto wquos, auto remk, auto target, auto cur, auto curw, auto acc) {
  if (al_is_null(wquos)) {
    return al_reverse(al_if(al_is_null(cur), [&]() { return acc; }, [&]() { return al_cons(al_reverse(cur), acc); }));
  } else if (remk <= int64_t{1}) {
    return xa_init_split_wquos(
      al_tail(wquos),
      int64_t{1},
      target,
      al_cons(al_tail(al_head(wquos)), cur),
      curw,
      acc
    );
  } else {
    const auto it = al_head(wquos);
    const auto w = al_head(it);
    const auto ent = al_tail(it);
    const auto nw = al_fx_add(curw, w);
    if ((!al_is_null(cur)) && (nw >= target)) {
      return xa_init_split_wquos(
        al_tail(wquos),
        al_fx_sub(remk, int64_t{1}),
        target,
        al_list(ent),
        w,
        al_cons(al_reverse(cur), acc)
      );
    } else {
      return xa_init_split_wquos(al_tail(wquos), remk, target, al_cons(ent, cur), nw, acc);
    }
  }
}

/// Append packed quote chunks onto streaming assembler state `sst` in exact order without unpacking into cons cells.
[[nodiscard]] AlVal xa_init_merge_qchunks(auto res_vec, auto idx, auto n, auto vbase, auto pos, auto gtbl, auto acc) {
  if (idx >= n) {
    return al_list(pos, gtbl, acc);
  } else {
    const auto ch = al_at(res_vec, idx);
    const auto cpos = al_nth(int64_t{0}, ch);
    const auto plen = al_nth(int64_t{1}, ch);
    const auto pvec = al_nth(int64_t{2}, ch);
    const auto rels = al_nth(int64_t{3}, ch);
    const auto cvbase = al_fx_add(vbase, pos);
    const auto nacc = al_if((plen == int64_t{0}), [&]() { return acc; }, [&]() { return al_cons(std::vector<AlVal>{pvec, plen, rels, cvbase}, acc); });
    return xa_init_merge_qchunks(
      res_vec,
      al_fx_add(idx, int64_t{1}),
      n,
      vbase,
      al_fx_add(pos, cpos),
      gtbl,
      nacc
    );
  }
}

/// Stream pre-interned quotes sequentially on the main thread when total quote weight is small (avoids a pmap-vec barrier).
[[nodiscard]] AlVal xa_init_stream_seq_quotes(auto quos, auto slot, auto qenv, auto vbase, auto sst) {
  if (al_is_null(quos)) {
    return sst;
  } else {
    const auto ent = al_head(quos);
    const auto qlbl = xa_init_qenv_lbl("xq_", al_head(ent), al_at_c<3>(qenv));
    const auto a1 = xa_init_emit_qval_dst(al_tail(ent), int64_t{0}, slot, qenv, nullptr);
    const auto ir = al_reverse(al_cons(al_list(int64_t{17}, qlbl, int64_t{0}), a1));
    const auto nsst = xa_stream_add_fn_ir_norm(
      ir,
      al_head(sst),
      vbase,
      al_nth(int64_t{1}, sst),
      al_nth(int64_t{2}, sst)
    );
    return xa_init_stream_seq_quotes(al_tail(quos), slot, qenv, vbase, nsst);
  }
}

/// Build a vector of parallel worker tasks from partitioned chunks and three shared context args.
[[nodiscard]] AlVal xa_init_mk_qtasks(auto chunks, auto slot, auto o2p, auto qenv, auto acc) {
  if (al_is_null(chunks)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_init_mk_qtasks(
      al_tail(chunks),
      slot,
      o2p,
      qenv,
      al_cons(al_list(al_head(chunks), slot, o2p, qenv), acc)
    );
  }
}

/// Compile pre-interned weighted quotes in parallel chunks when total weight justifies thread-pool dispatch, else sequentially.
[[nodiscard]] AlVal xa_init_stream_par_quotes(auto wquos, auto rquos, auto totw, auto slot, auto o2p, auto mod, auto vbase, auto sst) {
  const auto qenv = std::vector<AlVal>{
    xa_cmod_xcmsyms(mod),
    xa_cmod_xcmstrs(mod),
    xa_cmod_xcmbigs(mod),
    xa_cmod_xcmobjpfx(mod),
  };
  if (totw < int64_t{800}) {
    return xa_init_stream_seq_quotes(rquos, slot, qenv, vbase, sst);
  } else {
    const auto nw = ((totw >= int64_t{4000}) ? int64_t{8} : int64_t{4});
    const auto target = [&]() -> AlVal {
      const auto t0 = al_fx_div(al_fx_add(totw, al_fx_sub(nw, int64_t{1})), nw);
      if (t0 < int64_t{1}) {
        return int64_t{1};
      } else {
        return t0;
      }
    }();
    const auto chunks = xa_init_split_wquos(wquos, nw, target, nullptr, int64_t{0}, nullptr);
    const auto tasks = xa_init_mk_qtasks(chunks, slot, o2p, qenv, nullptr);
    const auto res_vec = al_pmap(xa_init_par_quote_chunk, tasks);
    return xa_init_merge_qchunks(
      res_vec,
      int64_t{0},
      al_len(res_vec),
      vbase,
      al_head(sst),
      al_nth(int64_t{1}, sst),
      al_nth(int64_t{2}, sst)
    );
  }
}

/// Continuation dispatcher for `xa-init-build-qval-eval` keeping nested quoted datums in O(1) compiler stack.
[[nodiscard]] AlVal xa_init_build_qval_cont(auto ctx, auto mod, auto kstk) {
  if (al_is_null(kstk)) {
    return al_cons(ctx, mod);
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto tag = al_head(fr);
    if (al_eq(tag, al_sym("qmap"))) {
      const auto ctx1 = xa_ctx_restore_slot(al_nth(int64_t{1}, fr), ctx);
      const auto m1 = xa_emit(mod, mov_rr(int64_t{7}, int64_t{0}), call("rt_b_map_from_pairs"));
      return xa_init_build_qval_cont(ctx1, m1, rem);
    } else if (al_eq(tag, al_sym("qvec-s"))) {
      const auto saved_out = al_nth(int64_t{1}, fr);
      const auto saved_el = al_nth(int64_t{2}, fr);
      const auto rest = al_nth(int64_t{3}, fr);
      const auto sl = al_nth(int64_t{4}, fr);
      const auto n = al_nth(int64_t{5}, fr);
      const auto topsl = al_nth(int64_t{6}, fr);
      const auto ctx1 = xa_ctx_restore_slot(saved_el, ctx);
      const auto m1 = xa_emit(mod, mov_mr(int64_t{5}, xa_slot_off(sl), int64_t{0}));
      if (al_is_null(rest)) {
        return xa_init_build_qval_cont(
          xa_ctx_restore_slot(saved_out, ctx1),
          xa_emit(
            xa_emit(m1, mov_ri(int64_t{7}, n)),
            lea_rm(int64_t{6}, int64_t{5}, xa_slot_off(topsl)),
            call("rt_b_vec")
          ),
          rem
        );
      } else {
        return xa_init_build_qval_eval(
          al_head(rest),
          ctx1,
          m1,
          al_cons(al_list(
            al_sym("qvec-s"),
            saved_out,
            saved_el,
            al_tail(rest),
            (sl - int64_t{1}),
            n,
            topsl
          ), rem)
        );
      }
    } else if (al_eq(tag, al_sym("qvec-h"))) {
      const auto saved_out = al_nth(int64_t{1}, fr);
      const auto saved_el = al_nth(int64_t{2}, fr);
      const auto rest = al_nth(int64_t{3}, fr);
      const auto i = al_nth(int64_t{4}, fr);
      const auto voff = al_nth(int64_t{5}, fr);
      const auto ctx1 = xa_ctx_restore_slot(saved_el, ctx);
      const auto m1 = xa_emit(
        mod,
        mov_rr(int64_t{6}, int64_t{0}),
        mov_rm(int64_t{7}, int64_t{5}, voff),
        add_ri(int64_t{7}, al_fx_add(int64_t{11}, al_fx_mul(int64_t{8}, i))),
        call("rt_rem_slot")
      );
      if (al_is_null(rest)) {
        return xa_init_build_qval_cont(
          xa_ctx_restore_slot(saved_out, ctx1),
          xa_emit(m1, mov_rm(int64_t{0}, int64_t{5}, voff)),
          rem
        );
      } else {
        return xa_init_build_qval_eval(
          al_head(rest),
          ctx1,
          m1,
          al_cons(al_list(
            al_sym("qvec-h"),
            saved_out,
            saved_el,
            al_tail(rest),
            al_fx_add(i, int64_t{1}),
            voff
          ), rem)
        );
      }
    } else if (al_eq(tag, al_sym("qlist-t"))) {
      const auto saved_out = al_nth(int64_t{1}, fr);
      const auto saved_el = al_nth(int64_t{2}, fr);
      const auto stail = al_nth(int64_t{3}, fr);
      const auto revs = al_nth(int64_t{4}, fr);
      const auto ctx1 = xa_ctx_restore_slot(saved_el, ctx);
      const auto m1 = xa_emit(mod, mov_mr(int64_t{5}, xa_slot_off(stail), int64_t{0}));
      if (al_is_null(revs)) {
        return xa_init_build_qval_cont(xa_ctx_restore_slot(saved_out, ctx1), m1, rem);
      } else {
        return xa_init_build_qval_eval(
          al_head(revs),
          ctx1,
          m1,
          al_cons(al_list(al_sym("qlist-c"), saved_out, saved_el, stail, al_tail(revs)), rem)
        );
      }
    } else {
      const auto saved_out = al_nth(int64_t{1}, fr);
      const auto saved_el = al_nth(int64_t{2}, fr);
      const auto stail = al_nth(int64_t{3}, fr);
      const auto rest = al_nth(int64_t{4}, fr);
      const auto ctx1 = xa_ctx_restore_slot(saved_el, ctx);
      const auto m1 = xa_emit(
        mod,
        mov_rr(int64_t{7}, int64_t{0}),
        mov_rm(int64_t{6}, int64_t{5}, xa_slot_off(stail)),
        call("rt_b_cons")
      );
      if (al_is_null(rest)) {
        return xa_init_build_qval_cont(xa_ctx_restore_slot(saved_out, ctx1), m1, rem);
      } else {
        const auto m2 = xa_emit(m1, mov_mr(int64_t{5}, xa_slot_off(stail), int64_t{0}));
        return xa_init_build_qval_eval(
          al_head(rest),
          ctx1,
          m2,
          al_cons(al_list(al_sym("qlist-c"), saved_out, saved_el, stail, al_tail(rest)), rem)
        );
      }
    }
  }
}

/// Explicit-stack startup code emitter materializing any quoted datum (atoms, f64, vectors, maps, and lists) into rax.
[[nodiscard]] AlVal xa_init_build_qval_eval(auto qv, auto ctx, auto mod, auto kstk) {
  if (al_is_null(qv)) {
    return xa_init_build_qval_cont(ctx, xa_emit(mod, mov_ri(int64_t{0}, int64_t{7})), kstk);
  } else if (al_is_int(qv)) {
    return xa_init_build_qval_cont(ctx, xa_cg_int(qv, mod), kstk);
  } else if (al_is_str(qv)) {
    return xa_init_build_qval_cont(ctx, xa_cg_str(qv, mod), kstk);
  } else if (al_is_sym(qv)) {
    return xa_init_build_qval_cont(ctx, xa_cg_sym_lit(al_str(qv), mod), kstk);
  } else if (al_is_f64(qv)) {
    return xa_init_build_qval_cont(
      ctx,
      xa_emit(
        mod,
        mov_ri(int64_t{0}, xa_be_a64_f64_to_bits(qv)),
        movq_xr(int64_t{0}, int64_t{0}),
        call("rt_f64_box")
      ),
      kstk
    );
  } else if (al_is_null(al_is_pair(qv))) {
    throw std::runtime_error(al_str(al_cat("Unsupported quoted literal value: ", al_format_sexp(qv))));
  } else if (al_is_sym(al_head(qv)) && al_equal(al_str(al_head(qv)), "__xa_vec_lit")) {
    const auto elems = al_tail(qv);
    if (xa_chk_plen(elems, int64_t{0}) < int64_t{0}) {
      throw std::runtime_error(al_str("Malformed vector literal: improper argument list"));
    } else {
      const auto n = xa_list_len(elems);
      if (al_equal(n, int64_t{0})) {
        return xa_init_build_qval_cont(
          ctx,
          xa_emit(
            mod,
            mov_ri(int64_t{7}, int64_t{0}),
            mov_ri(int64_t{6}, int64_t{0}),
            call("rt_b_vec")
          ),
          kstk
        );
      } else if (!(al_truthy(xa_init_qvec_staged_p(xa_fnctx_xfcslot(ctx), n)))) {
        const auto saved_out = xa_fnctx_xfcslot(ctx);
        const auto sp = xa_ctx_alloc_slot(ctx);
        const auto voff = xa_slot_off(al_head(sp));
        const auto ctx1 = al_tail(sp);
        const auto saved_el = xa_fnctx_xfcslot(ctx1);
        const auto m1 = xa_emit(
          mod,
          mov_ri(int64_t{7}, n),
          call("rt_w2p_alloc_vec_nil"),
          mov_mr(int64_t{5}, voff, int64_t{0})
        );
        return xa_init_build_qval_eval(
          al_head(elems),
          ctx1,
          m1,
          al_cons(al_list(al_sym("qvec-h"), saved_out, saved_el, al_tail(elems), int64_t{0}, voff), kstk)
        );
      } else {
        const auto saved_out = xa_fnctx_xfcslot(ctx);
        const auto sp = xa_ctx_alloc_slots(n, ctx);
        const auto base = al_head(sp);
        const auto ctx1 = al_tail(sp);
        const auto saved_el = xa_fnctx_xfcslot(ctx1);
        const auto topsl = ((base + n) - int64_t{1});
        return xa_init_build_qval_eval(
          al_head(elems),
          ctx1,
          mod,
          al_cons(al_list(al_sym("qvec-s"), saved_out, saved_el, al_tail(elems), topsl, n, topsl), kstk)
        );
      }
    }
  } else if (al_is_sym(al_head(qv)) && al_equal(al_str(al_head(qv)), "__xa_map_lit")) {
    return xa_init_build_qval_eval(
      al_tail(qv),
      ctx,
      mod,
      al_cons(al_list(al_sym("qmap"), xa_fnctx_xfcslot(ctx)), kstk)
    );
  } else {
    const auto sp = xa_be_a64_q_list_split(qv, nullptr);
    const auto revs = al_head(sp);
    const auto tail = al_tail(sp);
    const auto saved_out = xa_fnctx_xfcslot(ctx);
    const auto slp = xa_ctx_alloc_slot(ctx);
    const auto stail = al_head(slp);
    const auto ctx1 = al_tail(slp);
    const auto saved_el = xa_fnctx_xfcslot(ctx1);
    return xa_init_build_qval_eval(
      tail,
      ctx1,
      mod,
      al_cons(al_list(al_sym("qlist-t"), saved_out, saved_el, stail, revs), kstk)
    );
  }
}

/// Emit startup initialization code materializing an arbitrary quoted datum (atoms, f64, vectors, maps, and lists) into rax.
/// An f64 is boxed directly from its exact IEEE-754 bits via `rt_f64_box` (avoids pulling the decimal parser/BigInt stack).
[[nodiscard]] AlVal xa_init_build_qval(auto qv, auto ctx, auto mod) {
  return xa_init_build_qval_eval(qv, ctx, mod, nullptr);
}

/// Emit startup code populating every `xq_*` quoted-aggregate global slot in the module.
[[nodiscard]] AlVal xa_init_quotes_loop(auto quos, auto ctx, auto mod) {
  if (al_is_null(quos)) {
    return al_cons(ctx, mod);
  } else {
    const auto ent = al_head(quos);
    const auto qid = al_head(ent);
    const auto qv = al_tail(ent);
    const auto saved = xa_fnctx_xfcslot(ctx);
    const auto rr = xa_init_build_qval(qv, ctx, mod);
    const auto ctx1 = xa_ctx_restore_slot(saved, al_head(rr));
    const auto qlbl = xa_obj_sym("xq_", qid, al_tail(rr));
    const auto m1 = xa_emit(al_tail(rr), mov_ripr(qlbl, int64_t{0}));
    return xa_init_quotes_loop(al_tail(quos), ctx1, m1);
  }
}

/// Append top-level expression code to the init function, skipping it in sandbox-worker child processes when `rt_opt_sbworker != 0`.
[[nodiscard]] AlVal xa_emit_init_topcode(auto topcode, auto allowskip, auto mod, auto buf) {
  if (al_is_null(topcode)) {
    return al_cons(buf, mod);
  } else if (al_is_null(allowskip)) {
    return al_cons(xa_rev_prepend(topcode, buf), mod);
  } else {
    const auto lp = xa_cmod_label(".Lst", mod);
    const auto skiplbl = al_head(lp);
    const auto mod2 = al_tail(lp);
    const auto b1 = al_cons(al_list(int64_t{16}, int64_t{0}, "rt_opt_sbworker"), buf);
    const auto b2 = al_cons(al_list(int64_t{10}, int64_t{0}, int64_t{0}), b1);
    const auto b3 = al_cons(al_list(int64_t{5}, "ne", skiplbl), b2);
    const auto b4 = xa_rev_prepend(topcode, b3);
    return al_cons(al_cons(al_list(int64_t{0}, skiplbl), b4), mod2);
  }
}

/// Reject any mutable top-level globals at data-emission time under Alien's strict purity guarantee.
[[nodiscard]] AlVal xa_emit_data_globs(auto globord, [[maybe_unused]] auto mod, auto acc) {
  if (al_is_null(globord)) {
    return acc;
  } else {
    throw std::runtime_error(al_str(al_cat("Pure error: mutable globals are not supported: ", al_tail(al_head(globord)))));
  }
}

/// Emit zero-initialized 8-byte data slots (`xbig_*`) for interned bignum literals.
[[nodiscard]] AlVal xa_emit_data_bigslots(auto bigord, auto mod, auto acc) {
  if (al_is_null(bigord)) {
    return acc;
  } else {
    const auto bid = al_head(al_head(bigord));
    const auto lbl = xa_obj_sym("xbig_", bid, mod);
    return xa_asm(
      acc,
      label(lbl),
      quad_data(int64_t{0}),
      xa_emit_data_bigslots(al_tail(bigord), mod)
    );
  }
}

/// Emit nil-initialized (7) 8-byte data slots (`xq_*`) for startup-built quoted aggregates.
[[nodiscard]] AlVal xa_emit_data_quoslots(auto quos, auto mod, auto acc) {
  if (al_is_null(quos)) {
    return acc;
  } else {
    const auto qid = al_head(al_head(quos));
    const auto lbl = xa_obj_sym("xq_", qid, mod);
    return xa_asm(
      acc,
      label(lbl),
      quad_data(int64_t{7}),
      xa_emit_data_quoslots(al_tail(quos), mod)
    );
  }
}

/// Emit nil-initialized (7) 8-byte data slots (`xsym_*`) for interned module symbols.
[[nodiscard]] AlVal xa_emit_data_symslots(auto symord, auto mod, auto acc) {
  if (al_is_null(symord)) {
    return acc;
  } else {
    const auto ent = al_head(symord);
    const auto sid = al_head(ent);
    const auto slbl = xa_obj_sym("xsym_", sid, mod);
    return xa_asm(
      acc,
      label(slbl),
      quad_data(int64_t{7}),
      xa_emit_data_symslots(al_tail(symord), mod)
    );
  }
}

/// Emit packed NUL-terminated C-string name buffers (`xsymn_*`) with optional 1-byte length prefix before each label.
// local
[[nodiscard]] AlVal xa_emit_data_symstrs_loop(auto symord, auto mod, auto pfx_p, auto acc) {
  if (al_is_null(symord)) {
    return xa_asm(acc, align8());
  } else {
    const auto ent = al_head(symord);
    const auto sid = al_head(ent);
    const auto nm = al_tail(ent);
    const auto nlbl = xa_obj_sym("xsymn_", sid, mod);
    [[maybe_unused]] const auto _x_th_1 = al_if(al_truthy(pfx_p), [&]() { return xa_asm(acc, ascii(al_bytes_byte(al_len(nm)))); }, [&]() { return acc; });
    [[maybe_unused]] const auto _x_th_2 = xa_rt_data_packed_cstr(nlbl, nm, _x_th_1);
    return xa_emit_data_symstrs_loop(al_tail(symord), mod, pfx_p, _x_th_2);
  }
}

/// Emit packed NUL-terminated C-string name buffers (`xsymn_*`) passed to `rt_intern_buf` at startup, ending 8B-aligned.
/// When `xa-init-syms-loop-p` holds, prefixes each `xsymn_*` label with its 1-byte length for zero-strlen O(1) interning.
[[nodiscard]] AlVal xa_emit_data_symstrs(auto symord, auto mod, auto acc) {
  if (al_is_null(symord)) {
    return acc;
  } else {
    return xa_emit_data_symstrs_loop(symord, mod, xa_init_syms_loop_p(symord), acc);
  }
}

/// Emit NUL-terminated decimal C-string buffers (`xbign_*`) passed to `rt_cstr_to_num` at startup.
[[nodiscard]] AlVal xa_emit_data_bigstrs(auto bigord, auto mod, auto acc) {
  if (al_is_null(bigord)) {
    return acc;
  } else {
    const auto ent = al_head(bigord);
    const auto bid = al_head(ent);
    const auto dec = al_tail(ent);
    const auto nlbl = xa_obj_sym("xbign_", bid, mod);
    const auto buf = xa_rt_data_cstr(nlbl, dec, acc);
    return xa_emit_data_bigstrs(al_tail(bigord), mod, buf);
  }
}

/// Emit 8-byte-aligned tagged static heap string objects (`xstr_*`, header tag 16) directly in `.data`.
[[nodiscard]] AlVal xa_emit_data_strs(auto strord, auto mod, auto acc) {
  if (al_is_null(strord)) {
    return acc;
  } else {
    const auto ent = al_head(strord);
    const auto sid = al_head(ent);
    const auto sval = al_tail(ent);
    const auto slen = al_len(sval);
    const auto rawlen = (int64_t{17} + slen);
    const auto pad8 = xa_align8_pad(rawlen);
    const auto aligned = (rawlen + pad8);
    const auto hshift = (aligned * int64_t{256});
    const auto hdr = (hshift + int64_t{16});
    const auto zpad = (int64_t{1} + pad8);
    const auto lbl = xa_obj_sym("xstr_", sid, mod);
    return xa_asm(
      acc,
      label(lbl),
      quad_data(hdr),
      quad_data(slen),
      ascii(sval),
      zero_bytes(zpad),
      xa_emit_data_strs(al_tail(strord), mod)
    );
  }
}

/// Emit packed NUL-terminated function name C-strings (`xen_*`) for `names` without per-string 8B padding.
// local
[[nodiscard]] AlVal xa_emit_data_fnnames_packed(auto names, auto mod, auto acc) {
  if (al_is_null(names)) {
    return xa_asm(acc, align8());
  } else {
    const auto fname = al_head(names);
    const auto frec = al_tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod)));
    const auto elbl = xa_obj_sym("xen_", al_head(frec), mod);
    return xa_emit_data_fnnames_packed(
      al_tail(names),
      mod,
      xa_rt_data_packed_cstr(elbl, fname, acc)
    );
  }
}

/// Emit 8-byte-aligned static closure objects (`xclo_*`) for `names` when exported in `exp-m` or referenced in `live-m`.
// local
[[nodiscard]] AlVal xa_emit_data_fnbclos_sel(auto names, auto mod, auto exp_m, auto live_m, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto fname = al_head(names);
    const auto frec = al_tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod)));
    const auto fid = al_head(frec);
    const auto arity = al_nth(int64_t{1}, frec);
    const auto flbl = xa_fn_lbl_of(fid, fname, mod);
    const auto clbl = xa_clo_lbl_of(fid, fname, mod);
    const auto keep = al_or(
      al_is_null(live_m),
      [&]() -> AlVal {
        return al_or(xa_sb_has_p(fname, exp_m), [&]() -> AlVal { return xa_sb_has_p(clbl, live_m); });
      }
    );
    return xa_emit_data_fnbclos_sel(
      al_tail(names),
      mod,
      exp_m,
      live_m,
      al_if(al_truthy(keep), [&]() { return xa_rt_data_bclo(clbl, flbl, arity, acc); }, [&]() { return acc; })
    );
  }
}

/// Emit static top-level function name C-strings (`xen_*`, tightly packed) and selected static closure objects (`xclo_*`).
// local
[[nodiscard]] AlVal xa_emit_data_fnclos_sel(auto names, auto mod, auto exp_m, auto live_m, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xa_emit_data_fnbclos_sel(
      names,
      mod,
      exp_m,
      live_m,
      xa_emit_data_fnnames_packed(names, mod, acc)
    );
  }
}

/// Emit static top-level function name C-strings (`xen_*`, tightly packed) and static closure objects (`xclo_*`).
[[nodiscard]] AlVal xa_emit_data_fnclos(auto names, auto mod, auto acc) {
  return xa_emit_data_fnclos_sel(names, mod, nullptr, nullptr, acc);
}

/// Filter the module's function order down to names present in the explicit `(export ...)` set.
[[nodiscard]] AlVal xa_filter_export_names(auto names, auto eset, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto nm = al_head(names);
    if (al_is_null(al_is_null(xa_sb_get(nm, eset)))) {
      return xa_filter_export_names(al_tail(names), eset, al_cons(nm, acc));
    } else {
      return xa_filter_export_names(al_tail(names), eset, acc);
    }
  }
}

/// Determine the list of externally visible exported function names (explicit exports, or all non-private functions),
/// leaving out the Wave-T14 linked private functions (`xa-tgx-marked`): they are linkable symbols for a sibling's
/// template instances, never names a host or sandbox may resolve.
[[nodiscard]] AlVal xa_export_names_for(auto mod) {
  const auto exps = xa_cmod_xcmexports(mod);
  const auto names = [&]() -> AlVal {
    if (al_is_null(al_is_null(exps))) {
      return xa_filter_export_names(
        xa_cmod_xcmfunord(mod),
        xa_air_l_rcc_name_set(exps, nullptr),
        nullptr
      );
    } else {
      return xa_shake_collect_pub(xa_cmod_xcmfunord(mod), xa_cmod_xcmlocals(mod), nullptr);
    }
  }();
  const auto tgx = xa_tgx_marked(mod);
  if (al_is_null(tgx)) {
    return names;
  } else {
    return xa_tgx_drop_names(names, xa_str_list_to_avl(tgx, nullptr), nullptr);
  }
}

/// Drop imported-module functions (qualified `mod/name`) that take unique parameters: they are library kit
/// internals (for example `crypto_mlkem_ntt/ntt-at`) that other modules call, never host entry points, so the
/// host-resolvable export table leaves them out instead of rejecting the whole program.
[[nodiscard]] AlVal xa_host_export_filter(auto names, auto utbl, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto nm = al_head(names);
    if ((xa_mod_last_slash(nm, int64_t{0}, int64_t{-1}) >= int64_t{0}) &&
      al_truthy(xa_uq_fn_has_uparam_p(nm, utbl))) {
      return xa_host_export_filter(al_tail(names), utbl, acc);
    } else {
      return xa_host_export_filter(al_tail(names), utbl, al_cons(nm, acc));
    }
  }
}

/// Names a host (`xa_exports_table`, JIT and sandbox calls by name) may resolve: xa-export-names-for without the
/// unique-parameter functions of imported modules.
[[nodiscard]] AlVal xa_host_export_names_for(auto mod) {
  return xa_host_export_filter(xa_export_names_for(mod), xa_cmod_utbl(mod), nullptr);
}

/// Reject any JIT/sandbox host-callable exported function that declares a unique (`!`) parameter.
[[nodiscard]] AlVal xa_jit_export_uniq_loop(auto names, auto utbl) {
  if (al_is_null(names)) {
    return true;
  } else {
    const auto uhit = xa_uq_utbl_get(al_head(names), utbl);
    if ((!al_is_null(uhit)) &&
      (!al_is_null(al_tail(uhit))) &&
      al_truthy(xa_uq_any_nonnull_p(al_head(al_tail(uhit))))) {
      throw std::runtime_error(al_str(al_cat("Uniqueness error: function callable by name from the host cannot declare unique (!) parameters: ", al_cat(al_head(names), " (host-provided arguments are shared; use def- for helpers that take unique parameters)"))));
    } else {
      return xa_jit_export_uniq_loop(al_tail(names), utbl);
    }
  }
}

/// JIT / sandbox units are entered by NAME (xa-jit-call, xa-jit-sandbox*), which bypasses the first-class-use
/// check of the uniqueness checker. Entry functions receive host-owned (shared) arguments, so FBIP in-place
/// updates on a "!" entry parameter would write into host objects. The resolvable names are exactly
/// xa-host-export-names-for (the (export ...) set, else every non-def- function, minus imported-module functions with
/// unique params, which the host cannot resolve), so reject unique params on the remaining names.
[[nodiscard]] AlVal xa_check_jit_export_uniq(auto mod) {
  [[maybe_unused]] const auto _ok = xa_jit_export_uniq_loop(xa_host_export_names_for(mod), xa_cmod_utbl(mod));
  return mod;
}

/// Emit `(name-ptr, closure-ptr, arity)` triples for `xa_exports_table` without a trailing terminator.
[[nodiscard]] AlVal xa_emit_data_exports_body(auto names, auto mod, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto fname = al_head(names);
    const auto frec = al_tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod)));
    const auto fid = al_head(frec);
    const auto arity = al_nth(int64_t{1}, frec);
    const auto clbl = xa_clo_lbl_of(fid, fname, mod);
    const auto elbl = xa_obj_sym("xen_", fid, mod);
    return xa_asm(
      acc,
      quad_label(elbl),
      quad_label(clbl),
      quad_data(arity),
      xa_emit_data_exports_body(al_tail(names), mod)
    );
  }
}

/// Emit the three-qword zero terminator closing an exports or profiling table.
[[nodiscard]] AlVal xa_emit_exports_term_onto(auto acc) {
  return xa_asm(acc, quad_data(int64_t{0}), quad_data(int64_t{0}), quad_data(int64_t{0}));
}

/// Emit the 24-byte exports terminator carrying the compact 16B `BTBL2` sentinel (`1112817987`) in its second qword.
// local
[[nodiscard]] AlVal xa_emit_exports_btbl2_term_onto(auto acc) {
  return xa_asm(
    acc,
    quad_data(int64_t{0}),
    quad_data(int64_t{1112817987}),
    quad_data(int64_t{0})
  );
}

/// Emit compact 16-byte `(name-ptr, fn-start)` `BTBL2` entries for every function in `names` (no `xclo_*` needed).
// local
[[nodiscard]] AlVal xa_emit_data_btbl2_body(auto names, auto mod, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto fname = al_head(names);
    const auto frec = al_tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod)));
    const auto fid = al_head(frec);
    const auto flbl = xa_fn_lbl_of(fid, fname, mod);
    const auto elbl = xa_obj_sym("xen_", fid, mod);
    return xa_asm(
      acc,
      quad_label(elbl),
      quad_label(flbl),
      xa_emit_data_btbl2_body(al_tail(names), mod)
    );
  }
}

/// Emit compact 16-byte `BTBL2` entries for lifted lambdas in forward `xcmdata` (reading `flbl` directly from each
/// `(label clbl) (quad-data 10272) (quad-label flbl)` record), optionally filtered by `xen-set`.
// local
[[nodiscard]] AlVal xa_emit_data_lam_btbl2_fwd(auto xs, auto mod, auto xen_set, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto it = al_head(xs);
    const auto r1 = al_tail(xs);
    if (al_is_pair(it) &&
      al_equal(al_head(it), int64_t{0}) &&
      al_is_pair(al_tail(it)) &&
      al_is_str(al_nth(int64_t{1}, it))) {
      const auto clbl = al_nth(int64_t{1}, it);
      if (al_equal(clbl, "xa_bt_top_bar_mark")) {
        return xa_asm(
          acc,
          quad_data(int64_t{1}),
          quad_label("xa_bt_top_bar"),
          xa_emit_data_lam_btbl2_fwd(r1, mod, xen_set)
        );
      } else {
        const auto fid = xa_parse_lam_btbl_fid(clbl, xa_cmod_xcmobjpfx(mod));
        if ((!al_is_null(fid)) &&
          al_is_pair(r1) &&
          al_is_pair(al_tail(r1)) &&
          al_is_pair(al_head(r1)) &&
          al_equal(al_head(al_head(r1)), int64_t{46}) &&
          al_equal(al_nth(int64_t{1}, al_head(r1)), int64_t{10272}) &&
          al_is_pair(al_head(al_tail(r1))) &&
          al_equal(al_head(al_head(al_tail(r1))), int64_t{47}) &&
          al_is_str(al_nth(int64_t{1}, al_head(al_tail(r1))))) {
          const auto elbl = xa_obj_sym("xen_", fid, mod);
          const auto flbl = al_nth(int64_t{1}, al_head(al_tail(r1)));
          if ((!al_is_null(xen_set)) && (!(al_truthy(xa_sb_has_p(elbl, xen_set))))) {
            return xa_emit_data_lam_btbl2_fwd(r1, mod, xen_set, acc);
          } else {
            return xa_asm(
              acc,
              quad_label(elbl),
              quad_label(flbl),
              xa_emit_data_lam_btbl2_fwd(r1, mod, xen_set)
            );
          }
        } else {
          return xa_emit_data_lam_btbl2_fwd(r1, mod, xen_set, acc);
        }
      }
    } else {
      return xa_emit_data_lam_btbl2_fwd(r1, mod, xen_set, acc);
    }
  }
}

/// Emit the 16-byte zero terminator closing a compact `BTBL2` table.
// local
[[nodiscard]] AlVal xa_emit_btbl2_end_onto(auto acc) {
  return xa_asm(acc, quad_data(int64_t{0}), quad_data(int64_t{0}));
}

/// Build string-set map from list of names `xs`.
// local
[[nodiscard]] AlVal xa_str_list_to_sb(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    return xa_str_list_to_sb(al_tail(xs), xa_sb_put(al_head(xs), true, m));
  }
}

/// Emit the 24-byte exports terminator carrying the in-bounds `BTBL` sentinel (`1112817986`) in its second qword.
[[nodiscard]] AlVal xa_emit_exports_btbl_term_onto(auto acc) {
  return xa_asm(
    acc,
    quad_data(int64_t{0}),
    quad_data(int64_t{1112817986}),
    quad_data(int64_t{0})
  );
}

/// Parse an unsigned decimal integer from `s` starting at `i` until delimiter byte `end-ch`, returning `nil` on mismatch.
[[nodiscard]] AlVal xa_parse_uint_until(auto s, auto i, auto n, auto end_ch, auto acc, auto got_p) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto c = al_at(s, i);
    if (al_equal(c, end_ch)) {
      if (al_truthy(got_p)) {
        return acc;
      } else {
        return nullptr;
      }
    } else if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      return xa_parse_uint_until(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        end_ch,
        al_fx_add(al_fx_mul(acc, int64_t{10}), al_fx_sub(c, int64_t{48})),
        true
      );
    } else {
      return nullptr;
    }
  }
}

/// Advance `i` past contiguous ASCII decimal digits in `s` up to `n`.
[[nodiscard]] AlVal xa_skip_digits(auto s, auto i, auto n) {
  if ((i < n) &&
    al_truthy([&]() -> AlVal {
      const auto c = al_at(s, i);
      return ((c >= int64_t{48}) && (c <= int64_t{57}));
    }())) {
    return xa_skip_digits(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Skip an optional parallel-chunk prefix `_c<digits>_` starting at `pos` in `lbl`, returning the index after it.
[[nodiscard]] AlVal xa_skip_chunk_pfx(auto lbl, auto pos, auto n) {
  if ((al_fx_sub(n, pos) >= int64_t{4}) && al_string_eq_at(lbl, pos, "_c")) {
    const auto p = xa_skip_digits(lbl, al_fx_add(pos, int64_t{2}), n);
    if ((p > al_fx_add(pos, int64_t{2})) && (p < n) && (al_at(lbl, p) == int64_t{95})) {
      return al_fx_add(p, int64_t{1});
    } else {
      return pos;
    }
  } else {
    return pos;
  }
}

/// Extract the owning function id encoded in a lifted-lambda closure label (`<objpfx>[_c<k>_]xclo_lam_f<fid>_*`), or `nil`.
[[nodiscard]] AlVal xa_parse_lam_btbl_fid(auto lbl, auto objpfx) {
  const auto pl = al_len(objpfx);
  const auto n = al_len(lbl);
  if ((n >= al_fx_add(pl, int64_t{12})) &&
    ((pl == int64_t{0}) || al_string_eq_at(lbl, int64_t{0}, objpfx))) {
    const auto p = xa_skip_chunk_pfx(lbl, pl, n);
    if ((al_fx_sub(n, p) >= int64_t{12}) && al_string_eq_at(lbl, p, "xclo_lam_f")) {
      return xa_parse_uint_until(lbl, al_fx_add(p, int64_t{10}), n, int64_t{95}, int64_t{0}, nullptr);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Emit `BTBL` entries mapping lifted-lambda closure labels to their owning function's name symbol,
/// plus a `name = 0` barrier entry before trailing top-level lambdas in non-XAO builds.
[[nodiscard]] AlVal xa_emit_data_lam_btbl_loop(auto items, auto mod, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    const auto it = al_head(items);
    if (al_is_pair(it) &&
      al_equal(al_head(it), int64_t{0}) &&
      al_is_pair(al_tail(it)) &&
      al_is_str(al_nth(int64_t{1}, it))) {
      const auto clbl = al_nth(int64_t{1}, it);
      if (al_equal(clbl, "xa_bt_top_bar_mark")) {
        return xa_asm(
          acc,
          quad_data(int64_t{1}),
          quad_data(int64_t{0}),
          quad_label("xa_bt_top_bar"),
          xa_emit_data_lam_btbl_loop(al_tail(items), mod)
        );
      } else {
        const auto fid = xa_parse_lam_btbl_fid(clbl, xa_cmod_xcmobjpfx(mod));
        if (al_is_null(fid)) {
          return xa_emit_data_lam_btbl_loop(al_tail(items), mod, acc);
        } else {
          const auto elbl = xa_obj_sym("xen_", fid, mod);
          return xa_asm(
            acc,
            quad_label(elbl),
            quad_label(clbl),
            quad_data(int64_t{0}),
            xa_emit_data_lam_btbl_loop(al_tail(items), mod)
          );
        }
      }
    } else {
      return xa_emit_data_lam_btbl_loop(al_tail(items), mod, acc);
    }
  }
}

/// Emit `(name-ptr, call-count, cycle-total)` profiling table entries (`xpc_*_c`/`xpc_*_t`) for every module function.
[[nodiscard]] AlVal xa_emit_data_prof_loop(auto names, auto mod, auto acc) {
  if (al_is_null(names)) {
    return xa_emit_exports_term_onto(acc);
  } else {
    const auto fname = al_head(names);
    const auto frec = al_tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod)));
    const auto fid = al_head(frec);
    const auto elbl = xa_obj_sym("xen_", fid, mod);
    const auto clbl = xa_cat3("xpc_", al_str(fid), "_c");
    const auto tlbl = xa_cat3("xpc_", al_str(fid), "_t");
    return xa_asm(
      acc,
      quad_label(elbl),
      label(clbl),
      quad_data(int64_t{0}),
      label(tlbl),
      quad_data(int64_t{0}),
      xa_emit_data_prof_loop(al_tail(names), mod)
    );
  }
}

/// Emit the aligned `xa_prof_table` symbol (empty single-zero word when `--profile` is disabled).
[[nodiscard]] AlVal xa_emit_data_prof_table(auto mod, auto acc) {
  const auto b0 = xa_asm(acc, align8());
  const auto b1 = xa_asm(b0, label("xa_prof_table"));
  if (al_is_null(xa_cmod_xcmprof(mod))) {
    return xa_asm(b1, quad_data(int64_t{0}));
  } else {
    return xa_emit_data_prof_loop(xa_cmod_xcmfunord(mod), mod, b1);
  }
}

/// Read whole literal qword records; a relocation or any other directive ends the run.
[[nodiscard]] AlVal xa_air_pool_qwords(auto xs, auto words) {
  if (al_is_pair(xs) &&
    al_eq(al_head(al_head(xs)), int64_t{46}) &&
    al_is_int(al_head(al_tail(al_head(xs))))) {
    return xa_air_pool_qwords(al_tail(xs), al_cons(al_head(al_tail(al_head(xs))), words));
  } else {
    return al_cons(words, xs);
  }
}

/// Compare full payloads after the first-word lookup: distinct tables can share the same first word.
[[nodiscard]] AlVal xa_air_pool_qwords_find(auto words, auto bucket) {
  if (al_is_null(bucket)) {
    return nullptr;
  } else if (al_equal(words, al_head(al_head(bucket)))) {
    return al_tail(al_head(bucket));
  } else {
    return xa_air_pool_qwords_find(words, al_tail(bucket));
  }
}

/// Pool large backend-generated numeric constants, leaving addresses, strings, boxed data and mutable globals alone.
/// Both native backends emit an align8/xb*_dr_ label/qword run for an address of an immutable raw data literal.
[[nodiscard]] AlVal xa_air_pool_raw_data_loop(auto xs, auto table, auto aliases, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(aliases, acc);
  } else {
    const auto f = al_head(xs);
    const auto lab = al_head(al_tail(xs));
    const auto nm = al_if(al_eq(al_head(lab), int64_t{0}), [&]() { return al_head(al_tail(lab)); }, [&]() { return nullptr; });
    const auto body = al_tail(al_tail(xs));
    if (al_eq(al_head(f), int64_t{50}) &&
      al_is_str(nm) &&
      (al_string_eq_at(nm, int64_t{0}, "xbx_dr_") || al_string_eq_at(nm, int64_t{0}, "xba_dr_")) &&
      al_eq(al_head(al_head(body)), int64_t{46})) {
      const auto run = xa_air_pool_qwords(body, nullptr);
      const auto words = al_head(run);
      const auto rest = al_tail(run);
      const auto acc1 = al_cons(lab, al_cons(f, acc));
      if ((xa_list_len(words) >= int64_t{16}) &&
        (al_is_null(rest) ||
          al_eq(al_head(al_head(rest)), int64_t{50}) ||
          al_eq(al_head(al_head(rest)), int64_t{0}))) {
        const auto key = al_head(al_tail(al_head(body)));
        const auto bucket = al_get(table, key);
        const auto canon = xa_air_pool_qwords_find(words, bucket);
        if (al_is_null(canon)) {
          return xa_air_pool_raw_data_loop(
            rest,
            al_put(table, key, al_cons(al_cons(words, nm), bucket)),
            aliases,
            xa_x64_compact_tc_prefix(body, rest, acc1)
          );
        } else {
          return xa_air_pool_raw_data_loop(
            rest,
            table,
            al_put(aliases, canon, al_cons(lab, al_get(aliases, canon))),
            al_cons(f, acc)
          );
        }
      } else {
        return xa_air_pool_raw_data_loop(
          rest,
          table,
          aliases,
          xa_x64_compact_tc_prefix(body, rest, acc1)
        );
      }
    } else {
      return xa_air_pool_raw_data_loop(al_tail(xs), table, aliases, al_cons(f, acc));
    }
  }
}

/// Bind every original relocation target at its canonical payload. Put aliases before the canonical label so the
/// canonical symbol still spans the full record in object symbol tables.
[[nodiscard]] AlVal xa_air_pool_raw_data_aliases(auto xs, auto aliases, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto f = al_head(xs);
    const auto more = al_if(al_eq(al_head(f), int64_t{0}), [&]() { return al_get(aliases, al_head(al_tail(f))); }, [&]() { return nullptr; });
    return xa_air_pool_raw_data_aliases(
      al_tail(xs),
      aliases,
      xa_rev_prepend(more, al_cons(f, acc))
    );
  }
}

/// Convert reversed data IR to forward order, sharing raw runtime constants without changing code or relocations.
[[nodiscard]] AlVal xa_air_pool_raw_data(auto xs) {
  const auto fwd = al_reverse(xs);
  const auto r = xa_air_pool_raw_data_loop(fwd, AlMap{}, AlMap{}, nullptr);
  const auto aliases = al_head(r);
  if (al_len(aliases) == int64_t{0}) {
    return fwd;
  } else {
    return xa_air_pool_raw_data_aliases(al_tail(r), aliases, nullptr);
  }
}

/// Assemble user data, optionally pooling native constants and appending the native backtrace extension.
/// Build user `.data` with optional constant pooling, compact `BTBL2`, and `live-m` filtering of unreferenced `def-` closures.
[[nodiscard]] AlVal xa_build_user_data_opts_live(auto mod, auto pool_p, auto btbl_p, auto live_m) {
  const auto rbigs = al_reverse(xa_cmod_xcmbigord(mod));
  const auto rsyms = al_reverse(xa_cmod_xcmsymord(mod));
  const auto exps = xa_host_export_names_for(mod);
  const auto exp_m = al_if(al_is_null(live_m), [&]() { return nullptr; }, [&]() { return xa_str_list_to_sb(exps, AlMap{}); });
  const auto d0 = xa_asm(nullptr, label("xa_user_globals_start"));
  const auto d1 = xa_asm(d0, label("xa_const_globals_start"));
  const auto d2 = xa_emit_data_bigslots(rbigs, mod, d1);
  const auto d3 = xa_emit_data_quoslots(al_reverse(xa_cmod_xcmquos(mod)), mod, d2);
  const auto d4 = xa_emit_data_symslots(rsyms, mod, d3);
  const auto d4b = xa_asm(d4, label("xa_const_globals_end"));
  const auto d4c = xa_asm(d4b, label("xa_mut_globals_start"));
  const auto d4d = xa_emit_data_globs(al_reverse(xa_cmod_xcmglobord(mod)), mod, d4c);
  const auto d4e = xa_asm(d4d, label("xa_mut_globals_end"));
  const auto d5 = xa_asm(d4e, label("xa_user_globals_end"));
  const auto d6 = xa_emit_data_symstrs(rsyms, mod, d5);
  const auto d7 = xa_emit_data_bigstrs(rbigs, mod, d6);
  const auto d8 = xa_emit_data_strs(al_reverse(xa_cmod_xcmstrord(mod)), mod, d7);
  const auto d8b = xa_rev_prepend(
    al_if(al_truthy(pool_p), [&]() { return xa_air_pool_raw_data(xa_cmod_xcmdata(mod)); }, [&]() { return al_reverse(xa_cmod_xcmdata(mod)); }),
    d8
  );
  const auto d9 = xa_emit_data_fnclos_sel(xa_cmod_xcmfunord(mod), mod, exp_m, live_m, d8b);
  const auto d10 = xa_asm(d9, label("xa_exports_table"));
  const auto d11 = xa_emit_data_exports_body(exps, mod, d10);
  const auto d12 = al_if(al_truthy(btbl_p), [&]() { return xa_emit_data_btbl(mod, d11); }, [&]() { return xa_emit_exports_term_onto(d11); });
  [[maybe_unused]] const auto _x_th_1 = d12;
  [[maybe_unused]] const auto _x_th_2 = xa_emit_data_prof_table(mod, _x_th_1);
  return al_reverse(_x_th_2);
}

/// Build user `.data` with optional constant pooling and `BTBL2` backtrace table (retains all closures for JIT/legacy).
[[nodiscard]] AlVal xa_build_user_data_opts(auto mod, auto pool_p, auto btbl_p) {
  return xa_build_user_data_opts_live(mod, pool_p, btbl_p, nullptr);
}

/// Append compact 16-byte `BTBL2` metadata (`1112817987`) symbolizing native return addresses without requiring `xclo_*`.
[[nodiscard]] AlVal xa_emit_data_btbl(auto mod, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_emit_exports_btbl2_term_onto(_x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_emit_data_btbl2_body(xa_cmod_xcmfunord(mod), mod, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_emit_data_lam_btbl2_fwd(al_reverse(xa_cmod_xcmdata(mod)), mod, nullptr, _x_th_3);
  return xa_emit_btbl2_end_onto(_x_th_4);
}

/// Preserve the original data layout for JIT and other emitters not using the portable AOT constant pool.
[[nodiscard]] AlVal xa_build_user_data(auto mod) {
  return xa_build_user_data_opts(mod, nullptr, true);
}

/// Emit live packed `xen_*` C-strings for labels present in `live-m`.
// local
[[nodiscard]] AlVal xa_emit_data_fnnames_live(auto names, auto mod, auto live_m, auto acc) {
  if (al_is_null(names)) {
    return xa_asm(acc, align8());
  } else {
    const auto fname = al_head(names);
    const auto frec = al_tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod)));
    const auto elbl = xa_obj_sym("xen_", al_head(frec), mod);
    return xa_emit_data_fnnames_live(
      al_tail(names),
      mod,
      live_m,
      al_if(al_truthy(xa_sb_has_p(elbl, live_m)), [&]() { return xa_rt_data_packed_cstr(elbl, fname, acc); }, [&]() { return acc; })
    );
  }
}

/// Emit live `xclo_*` closure objects for labels present in `live-m`.
// local
[[nodiscard]] AlVal xa_emit_data_fnbclos_live(auto names, auto mod, auto live_m, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto fname = al_head(names);
    const auto frec = al_tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod)));
    const auto fid = al_head(frec);
    const auto arity = al_nth(int64_t{1}, frec);
    const auto flbl = xa_fn_lbl_of(fid, fname, mod);
    const auto clbl = xa_clo_lbl_of(fid, fname, mod);
    return xa_emit_data_fnbclos_live(
      al_tail(names),
      mod,
      live_m,
      al_if(al_truthy(xa_sb_has_p(clbl, live_m)), [&]() { return xa_rt_data_bclo(clbl, flbl, arity, acc); }, [&]() { return acc; })
    );
  }
}

/// Emit static function name C-strings (`xen_*`, packed) and closures (`xclo_*`) only for labels present in `live-m`.
// local
[[nodiscard]] AlVal xa_emit_data_fnclos_live(auto names, auto mod, auto live_m, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xa_emit_data_fnbclos_live(
      names,
      mod,
      live_m,
      xa_emit_data_fnnames_live(names, mod, live_m, acc)
    );
  }
}

/// Select pooling only for native AOT finalization; code and labels have all been collected at this point.
[[nodiscard]] AlVal xa_build_user_data_pooled(auto mod) {
  return xa_build_user_data_opts(mod, true, true);
}

/// Filter a list of function names to those present in `kept-fns`, preserving order.
// local
[[nodiscard]] AlVal xa_filter_kept_fnames(auto names, auto kept_fns, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto nm = al_head(names);
    return xa_filter_kept_fnames(
      al_tail(names),
      kept_fns,
      al_if(al_is_null(al_get(kept_fns, nm)), [&]() { return acc; }, [&]() { return al_cons(nm, acc); })
    );
  }
}

/// Build a map of emitted `xen_<fid>` labels for all function names in `names`.
// local
[[nodiscard]] AlVal xa_build_xen_set(auto names, auto mod, auto m) {
  if (al_is_null(names)) {
    return m;
  } else {
    const auto frec = al_tail(xa_sb_get(al_head(names), xa_cmod_xcmfuns(mod)));
    const auto elbl = xa_obj_sym("xen_", al_head(frec), mod);
    return xa_build_xen_set(al_tail(names), mod, xa_sb_put(elbl, true, m));
  }
}

/// Emit lifted-lambda `BTBL` entries strictly when their owning `xen_<fid>` symbol exists in `xen-set`.
// local
[[nodiscard]] AlVal xa_emit_data_lam_btbl_live(auto items, auto mod, auto xen_set, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    const auto it = al_head(items);
    if (al_is_pair(it) &&
      al_equal(al_head(it), int64_t{0}) &&
      al_is_pair(al_tail(it)) &&
      al_is_str(al_nth(int64_t{1}, it))) {
      const auto clbl = al_nth(int64_t{1}, it);
      if (al_equal(clbl, "xa_bt_top_bar_mark")) {
        return xa_asm(
          acc,
          quad_data(int64_t{1}),
          quad_data(int64_t{0}),
          quad_label("xa_bt_top_bar"),
          xa_emit_data_lam_btbl_live(al_tail(items), mod, xen_set)
        );
      } else {
        const auto fid = xa_parse_lam_btbl_fid(clbl, xa_cmod_xcmobjpfx(mod));
        if (al_is_null(fid)) {
          return xa_emit_data_lam_btbl_live(al_tail(items), mod, xen_set, acc);
        } else {
          const auto elbl = xa_obj_sym("xen_", fid, mod);
          if (!(al_truthy(xa_sb_has_p(elbl, xen_set)))) {
            return xa_emit_data_lam_btbl_live(al_tail(items), mod, xen_set, acc);
          } else {
            return xa_asm(
              acc,
              quad_label(elbl),
              quad_label(clbl),
              quad_data(int64_t{0}),
              xa_emit_data_lam_btbl_live(al_tail(items), mod, xen_set)
            );
          }
        }
      }
    } else {
      return xa_emit_data_lam_btbl_live(al_tail(items), mod, xen_set, acc);
    }
  }
}

/// Drop dead 7-item `xa-rt-data-bclo` static closure records (`align8, label, qdata 10272, qlabel flbl, ...`)
/// from forward `xcmdata` whose `flbl` was shaken out of `kept-flbls`.
// local
[[nodiscard]] AlVal xa_filter_xcmdata_bclo_fwd(auto xs, auto kept_flbls, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto e0 = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto r2 = al_if(al_is_pair(r1), [&]() { return al_tail(r1); }, [&]() { return nullptr; });
    const auto r3 = al_if(al_is_pair(r2), [&]() { return al_tail(r2); }, [&]() { return nullptr; });
    const auto r4 = al_if(al_is_pair(r3), [&]() { return al_tail(r3); }, [&]() { return nullptr; });
    const auto r5 = al_if(al_is_pair(r4), [&]() { return al_tail(r4); }, [&]() { return nullptr; });
    const auto r6 = al_if(al_is_pair(r5), [&]() { return al_tail(r5); }, [&]() { return nullptr; });
    const auto drop_p = (al_is_pair(r6) &&
      al_is_pair(e0) &&
      al_equal(al_head(e0), int64_t{50}) &&
      al_is_pair(al_head(r1)) &&
      al_equal(al_head(al_head(r1)), int64_t{0}) &&
      al_is_pair(al_head(r2)) &&
      al_equal(al_head(al_head(r2)), int64_t{46}) &&
      al_equal(al_nth(int64_t{1}, al_head(r2)), int64_t{10272}) &&
      al_is_pair(al_head(r3)) &&
      al_equal(al_head(al_head(r3)), int64_t{47}) &&
      al_is_str(al_nth(int64_t{1}, al_head(r3))) &&
      (!(al_truthy(xa_sb_has_p(al_nth(int64_t{1}, al_head(r3)), kept_flbls)))));
    if (al_truthy(drop_p)) {
      return xa_filter_xcmdata_bclo_fwd(al_tail(r6), kept_flbls, acc);
    } else {
      return xa_filter_xcmdata_bclo_fwd(r1, kept_flbls, al_cons(e0, acc));
    }
  }
}

/// Filter reversed `xcmdata` to drop dead lambda closure records whose target `flbl` is absent from `kept-flbls`.
[[nodiscard]] AlVal xa_filter_xcmdata_live(auto xcmdata, auto kept_flbls) {
  if (al_is_null(kept_flbls)) {
    return xcmdata;
  } else {
    return xa_filter_xcmdata_bclo_fwd(al_reverse(xcmdata), kept_flbls, nullptr);
  }
}

/// Pooled user data shaking dead functions (`kept-fns`) out of `xen_*`, `xclo_*`, `xa_exports_table`, and `BTBL`,
/// while keeping complete backtrace symbolization for every live function when `xa_exports_table` is referenced.
[[nodiscard]] AlVal xa_build_user_data_shaken_fns(auto mod, auto live_m, auto kept_fns, auto kept_flbls) {
  const auto xdat = xa_filter_xcmdata_live(xa_cmod_xcmdata(mod), kept_flbls);
  const auto mod2 = al_if(al_is_null(kept_flbls), [&]() { return mod; }, [&]() { return xa_cmod_upd(mod, al_sym(":data"), xdat); });
  if (al_is_null(live_m) || (!(al_truthy(xa_sb_has_p("xa_exports_table", live_m))))) {
    return xa_build_user_data_shaken(mod2, live_m);
  } else if (al_is_null(kept_fns)) {
    return xa_build_user_data_opts(mod2, true, true);
  } else {
    const auto kept_ord = xa_filter_kept_fnames(xa_cmod_xcmfunord(mod2), kept_fns, nullptr);
    const auto kept_exps = xa_filter_kept_fnames(xa_host_export_names_for(mod2), kept_fns, nullptr);
    const auto xen_set = xa_build_xen_set(kept_ord, mod2, AlMap{});
    const auto rbigs = al_reverse(xa_cmod_xcmbigord(mod2));
    const auto rsyms = al_reverse(xa_cmod_xcmsymord(mod2));
    const auto d0 = xa_asm(nullptr, label("xa_user_globals_start"));
    const auto d1 = xa_asm(d0, label("xa_const_globals_start"));
    const auto d2 = xa_emit_data_bigslots(rbigs, mod2, d1);
    const auto d3 = xa_emit_data_quoslots(al_reverse(xa_cmod_xcmquos(mod2)), mod2, d2);
    const auto d4 = xa_emit_data_symslots(rsyms, mod2, d3);
    const auto d4b = xa_asm(d4, label("xa_const_globals_end"));
    const auto d4c = xa_asm(d4b, label("xa_mut_globals_start"));
    const auto d4d = xa_emit_data_globs(al_reverse(xa_cmod_xcmglobord(mod2)), mod2, d4c);
    const auto d4e = xa_asm(d4d, label("xa_mut_globals_end"));
    const auto d5 = xa_asm(d4e, label("xa_user_globals_end"));
    const auto d6 = xa_emit_data_symstrs(rsyms, mod2, d5);
    const auto d7 = xa_emit_data_bigstrs(rbigs, mod2, d6);
    const auto d8 = xa_emit_data_strs(al_reverse(xa_cmod_xcmstrord(mod2)), mod2, d7);
    const auto d8b = xa_rev_prepend(xa_air_pool_raw_data(xdat), d8);
    const auto exp_m = xa_str_list_to_sb(kept_exps, AlMap{});
    const auto d9 = xa_emit_data_fnclos_sel(kept_ord, mod2, exp_m, live_m, d8b);
    const auto d10 = xa_asm(d9, label("xa_exports_table"));
    const auto d11 = xa_emit_data_exports_body(kept_exps, mod2, d10);
    const auto d12 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = d11;
      [[maybe_unused]] const auto _x_th_2 = xa_emit_exports_btbl2_term_onto(_x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_emit_data_btbl2_body(kept_ord, mod2, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_emit_data_lam_btbl2_fwd(al_reverse(xdat), mod2, xen_set, _x_th_3);
      return xa_emit_btbl2_end_onto(_x_th_4);
    }();
    const auto d13 = al_if(al_truthy(xa_sb_has_p("xa_prof_table", live_m)), [&]() { return xa_emit_data_prof_table(mod2, d12); }, [&]() { return d12; });
    return al_reverse(d13);
  }
}

/// Pooled user data shaking dead `xa_exports_table`, `btbl`, `xen_*`, `xclo_*`, and `xa_prof_table` when unreferenced.
[[nodiscard]] AlVal xa_build_user_data_shaken(auto mod, auto live_m) {
  if (al_is_null(live_m) || al_truthy(xa_sb_has_p("xa_exports_table", live_m))) {
    return xa_build_user_data_opts(mod, true, true);
  } else {
    const auto rbigs = al_reverse(xa_cmod_xcmbigord(mod));
    const auto rsyms = al_reverse(xa_cmod_xcmsymord(mod));
    const auto d0 = xa_asm(nullptr, label("xa_user_globals_start"));
    const auto d1 = xa_asm(d0, label("xa_const_globals_start"));
    const auto d2 = xa_emit_data_bigslots(rbigs, mod, d1);
    const auto d3 = xa_emit_data_quoslots(al_reverse(xa_cmod_xcmquos(mod)), mod, d2);
    const auto d4 = xa_emit_data_symslots(rsyms, mod, d3);
    const auto d4b = xa_asm(d4, label("xa_const_globals_end"));
    const auto d4c = xa_asm(d4b, label("xa_mut_globals_start"));
    const auto d4d = xa_emit_data_globs(al_reverse(xa_cmod_xcmglobord(mod)), mod, d4c);
    const auto d4e = xa_asm(d4d, label("xa_mut_globals_end"));
    const auto d5 = xa_asm(d4e, label("xa_user_globals_end"));
    const auto d6 = xa_emit_data_symstrs(rsyms, mod, d5);
    const auto d7 = xa_emit_data_bigstrs(rbigs, mod, d6);
    const auto d8 = xa_emit_data_strs(al_reverse(xa_cmod_xcmstrord(mod)), mod, d7);
    const auto d8b = xa_rev_prepend(xa_air_pool_raw_data(xa_cmod_xcmdata(mod)), d8);
    const auto d9 = xa_emit_data_fnclos_live(xa_cmod_xcmfunord(mod), mod, live_m, d8b);
    const auto d10 = al_if(al_truthy(xa_sb_has_p("xa_prof_table", live_m)), [&]() { return xa_emit_data_prof_table(mod, d9); }, [&]() { return d9; });
    return al_reverse(d10);
  }
}

/// Run either `-O2` or standard `-O1` IR peephole optimization on a function's instruction list.
[[nodiscard]] AlVal xa_peephole_for_mod(auto insts, auto mod) {
  if (al_truthy(xa_cmod_o2_p(mod))) {
    return xa_peephole_o2(insts);
  } else {
    return xa_peephole(insts);
  }
}

/// Fast-clear the module's code buffer (`car`) without rebuilding the outer `cmod` tuple during parallel chunk compilation.
[[nodiscard]] AlVal xa_par_reset_code(auto mod) {
  return al_cons(nullptr, al_tail(mod));
}

/// Extract string-named label definitions and chunk-relative offsets from a compiled instruction sequence.
[[nodiscard]] AlVal xa_par_collect_str_defs(auto insts, auto tbl, auto acc) {
  if (al_is_null(insts)) {
    return acc;
  } else {
    const auto ins = al_head(insts);
    if (al_head(ins) == int64_t{0}) {
      const auto lbl = al_nth(int64_t{1}, ins);
      if (al_is_str(lbl)) {
        const auto addr = xa_sb_get_val(lbl, tbl);
        if (al_is_null(addr)) {
          return xa_par_collect_str_defs(al_tail(insts), tbl, acc);
        } else {
          return xa_par_collect_str_defs(al_tail(insts), tbl, al_cons(al_cons(lbl, addr), acc));
        }
      } else {
        return xa_par_collect_str_defs(al_tail(insts), tbl, acc);
      }
    } else {
      return xa_par_collect_str_defs(al_tail(insts), tbl, acc);
    }
  }
}

/// Stream one numeric worker function and collect named definitions from its layout events, not a third IR walk.
[[nodiscard]] AlVal xa_par_stream_fn(auto insts0, auto sst, auto sdefs) {
  const auto insts = xa_x64_compact_tc_stores(insts0);
  const auto pos = al_head(sst);
  const auto gtbl = al_nth(int64_t{1}, sst);
  const auto acc = al_nth(int64_t{2}, sst);
  const auto p1 = xa_stream_pass1_align_fn(insts, pos, int64_t{0}, nullptr, int64_t{0});
  if (al_is_null(p1)) {
    const auto out = xa_stream_add_fn_ir(insts, int64_t{0}, sst);
    return al_cons(out, xa_par_collect_str_defs(insts, al_nth(int64_t{1}, out), sdefs));
  } else {
    const auto nlbls = al_nth(int64_t{3}, p1);
    if (nlbls == int64_t{0}) {
      return al_cons(al_list(
        al_head(p1),
        gtbl,
        xa_stream_fn_pass2_loop(insts, pos, gtbl, nullptr, nullptr, acc)
      ), sdefs);
    } else {
      const auto evts = al_reverse(al_nth(int64_t{2}, p1));
      const auto usemap = (nlbls > int64_t{8});
      const auto ltbl = al_if(al_truthy(usemap), [&]() { return AlMap{}; }, [&]() { return nullptr; });
      const auto lay = [&]() -> AlVal {
        if (al_truthy(al_nth(int64_t{4}, p1))) {
          const auto tbla = al_if(al_truthy(usemap), [&]() { return xa_build_tbla_map(evts, AlMap{}); }, [&]() { return xa_build_tbla_alist(evts, nullptr); });
          const auto rel = xa_relax_fn_events(evts, pos, int64_t{0}, tbla, usemap, gtbl, ltbl, nullptr);
          return al_cons(al_fx_add(al_head(rel), al_nth(int64_t{1}, p1)), al_tail(rel));
        } else {
          const auto tp = xa_apply_evts_nobr(evts, int64_t{0}, usemap, gtbl, ltbl);
          return al_list(al_head(p1), al_head(tp), al_tail(tp), nullptr);
        }
      }();
      const auto g1 = al_nth(int64_t{1}, lay);
      const auto a1 = xa_stream_fn_pass2_loop(
        insts,
        pos,
        g1,
        al_nth(int64_t{2}, lay),
        al_nth(int64_t{3}, lay),
        acc
      );
      return al_cons(al_list(al_head(lay), g1, a1), xa_par_add_event_defs(evts, g1, sdefs));
    }
  }
}

/// Export only named labels, in reverse definition order matching the worker's original IR walk.
[[nodiscard]] AlVal xa_par_add_event_defs(auto evts, auto tbl, auto acc) {
  if (al_is_null(evts)) {
    return acc;
  } else {
    const auto ev = al_head(evts);
    if (al_is_pair(ev) && ((al_head(ev) & int64_t{63}) == int64_t{0})) {
      const auto lbl = al_tail(al_tail(ev));
      if (al_is_str(lbl)) {
        return xa_par_add_event_defs(al_tail(evts), tbl, al_cons(al_cons(lbl, al_get(tbl, lbl)), acc));
      } else {
        return xa_par_add_event_defs(al_tail(evts), tbl, acc);
      }
    } else {
      return xa_par_add_event_defs(al_tail(evts), tbl, acc);
    }
  }
}

/// Pack bytes `[lo, hi)` (`1 <= hi - lo <= 6`) of `s` little-endian into a fixnum code chunk (`len` in bits 56..63).
// local
[[nodiscard]] AlVal xa_par_pack_str_word(auto s, auto lo, auto hi, auto shift, auto acc) {
  if (lo >= hi) {
    return acc;
  } else {
    return xa_par_pack_str_word(
      s,
      al_fx_add(lo, int64_t{1}),
      hi,
      al_fx_add(shift, int64_t{8}),
      (acc | al_shl(al_at(s, lo), shift))
    );
  }
}

/// Count total packed `i64-vec` words in reversed code accumulator `cacc` with zero allocations.
// local
[[nodiscard]] int64_t xa_par_count_cacc(auto cacc, int64_t acc) {
  if (al_is_null(cacc)) {
    return acc;
  } else {
    const auto el = al_head(cacc);
    return xa_par_count_cacc(
      al_tail(cacc),
      al_fx_add(acc, al_if(al_is_str(el), [&]() { return al_fx_div(al_fx_add(al_len(el), int64_t{5}), int64_t{6}); }, [&]() { return int64_t{1}; }))
    );
  }
}

/// Fill `!i64-vec` `out` in reverse from `dst` downward for string bytes `[0, pos)` of `s`, then resume `xa-par-fill-cacc`.
// local
// !unique: out: !i64-vec
[[nodiscard]] AlVal xa_par_fill_str(auto s, int64_t pos, auto cacc, int64_t rev_idx, int64_t dst, std::vector<int64_t> out, auto rels_fwd) {
  if (pos <= int64_t{0}) {
    return xa_par_fill_cacc(cacc, rev_idx, dst, out, rels_fwd);
  } else {
    const auto k = ((pos >= int64_t{6}) ? int64_t{6} : pos);
    const auto lo = al_fx_sub(pos, k);
    const auto w = xa_par_pack_str_word(s, lo, pos, int64_t{0}, al_shl(k, int64_t{56}));
    return xa_par_fill_str(
      s,
      lo,
      cacc,
      al_fx_add(rev_idx, int64_t{1}),
      al_fx_sub(dst, int64_t{1}),
      al_vec_set(out, dst, w),
      rels_fwd
    );
  }
}

/// Fill `!i64-vec` `out` in place from `dst` downward while collecting indexed relocations in `rels-fwd`.
// local
// !unique: out: !i64-vec
[[nodiscard]] AlVal xa_par_fill_cacc(auto cacc, int64_t rev_idx, int64_t dst, std::vector<int64_t> out, auto rels_fwd) {
  if (al_is_null(cacc)) {
    return al_list(rev_idx, out, rels_fwd);
  } else {
    const auto el = al_head(cacc);
    if (al_is_pair(el)) {
      return xa_par_fill_cacc(
        al_tail(cacc),
        al_fx_add(rev_idx, int64_t{1}),
        al_fx_sub(dst, int64_t{1}),
        out,
        al_cons(al_cons(rev_idx, el), rels_fwd)
      );
    } else if (al_is_str(el)) {
      return xa_par_fill_str(el, al_len(el), al_tail(cacc), rev_idx, dst, out, rels_fwd);
    } else {
      return xa_par_fill_cacc(
        al_tail(cacc),
        al_fx_add(rev_idx, int64_t{1}),
        al_fx_sub(dst, int64_t{1}),
        al_vec_set(out, dst, el),
        rels_fwd
      );
    }
  }
}

/// Push every element of proper/improper list `xs` individually onto work stack `stk` (never pushing list spines as calls).
// local
[[nodiscard]] AlVal xa_air_m4b_push_all(auto xs, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else if (al_is_pair(xs)) {
    return xa_air_m4b_push_all(al_tail(xs), al_cons(al_head(xs), stk));
  } else {
    return al_cons(xs, stk);
  }
}

/// Push clause body expressions of a `case` form onto `stk`, skipping constant datum key lists `(car c)`.
// local
[[nodiscard]] AlVal xa_air_m4b_push_case_bodies(auto cls, auto stk) {
  if (!al_is_pair(cls)) {
    return stk;
  } else {
    const auto c = al_head(cls);
    return xa_air_m4b_push_case_bodies(
      al_tail(cls),
      al_if((al_is_pair(c) && al_is_pair(al_tail(c))), [&]() { return xa_air_m4b_push_all(al_tail(c), stk); }, [&]() { return stk; })
    );
  }
}

/// True when S-expression stack `stk` contains a non-quoted call `(values ...)` or `(ffi-f64-dot-norm-ptr ...)`.
/// Skips `(quote ...)` data and `(case expr ((keys...) body...) ...)` constant datum key lists.
// local
[[nodiscard]] bool xa_air_m4b_sexp_has_mv_prod_p(auto stk) {
  if (al_is_null(stk)) {
    return false;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_pair(x)) {
      const auto hd = al_head(x);
      const auto tl = al_tail(x);
      if (al_eq(hd, al_sym("quote"))) {
        return xa_air_m4b_sexp_has_mv_prod_p(rem);
      } else if (al_eq(hd, al_sym("case"))) {
        return xa_air_m4b_sexp_has_mv_prod_p(al_if(al_is_pair(tl), [&]() { return al_cons(al_head(tl), xa_air_m4b_push_case_bodies(al_tail(tl), rem)); }, [&]() { return rem; }));
      } else if (al_eq(hd, al_sym("values")) || al_eq(hd, al_sym("ffi-f64-dot-norm-ptr"))) {
        return true;
      } else {
        return xa_air_m4b_sexp_has_mv_prod_p(al_cons(hd, xa_air_m4b_push_all(tl, rem)));
      }
    } else {
      return xa_air_m4b_sexp_has_mv_prod_p(rem);
    }
  }
}

/// Collect every scanned def `(fname params retcnt caps body ...)` whose `retcnt > 1` or `body` contains `values`/`ffi-f64-dot-norm-ptr`.
// local
[[nodiscard]] AlVal xa_air_m4b_collect_mv_defs(auto defs, auto m) {
  if (al_is_null(defs)) {
    return m;
  } else {
    const auto d = al_head(defs);
    const auto nm = al_str(al_nth(int64_t{0}, d));
    const auto rc = al_nth(int64_t{2}, d);
    const auto body = al_nth(int64_t{4}, d);
    return xa_air_m4b_collect_mv_defs(
      al_tail(defs),
      [&]() -> AlVal {
        if ((al_is_int(rc) && (rc > int64_t{1})) ||
          xa_air_m4b_sexp_has_mv_prod_p(xa_air_m4b_push_all(body, nullptr))) {
          return al_put(m, nm, true);
        } else {
          return m;
        }
      }()
    );
  }
}

/// True when S-expression stack `stk` calls any symbol whose string name is in `mv-m`.
// local
[[nodiscard]] bool xa_air_m4b_sexp_calls_mvm_p(auto stk, auto mv_m) {
  if (al_is_null(stk)) {
    return false;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_pair(x)) {
      const auto hd = al_head(x);
      const auto tl = al_tail(x);
      if (al_eq(hd, al_sym("quote"))) {
        return xa_air_m4b_sexp_calls_mvm_p(rem, mv_m);
      } else if (al_eq(hd, al_sym("case"))) {
        return xa_air_m4b_sexp_calls_mvm_p(
          al_if(al_is_pair(tl), [&]() { return al_cons(al_head(tl), xa_air_m4b_push_case_bodies(al_tail(tl), rem)); }, [&]() { return rem; }),
          mv_m
        );
      } else if (al_is_sym(hd) && al_has(mv_m, al_str(hd))) {
        return true;
      } else {
        return xa_air_m4b_sexp_calls_mvm_p(al_cons(hd, xa_air_m4b_push_all(tl, rem)), mv_m);
      }
    } else {
      return xa_air_m4b_sexp_calls_mvm_p(rem, mv_m);
    }
  }
}

/// Push every initializer expression from a `let`/`let*`/`letrec` binding list `bs` individually onto `stk`.
// local
[[nodiscard]] AlVal xa_air_m4b_push_let_inits(auto bs, auto stk) {
  if (!al_is_pair(bs)) {
    return stk;
  } else {
    const auto b = al_head(bs);
    return xa_air_m4b_push_let_inits(
      al_tail(bs),
      al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return xa_air_m4b_push_all(al_tail(b), stk); }, [&]() { return stk; })
    );
  }
}

/// Push every clause test and body expression of a `cond` form individually onto `stk` (so `(cond (mv-prod) ...)`
/// never misreads a bare symbol clause test as a call head).
// local
[[nodiscard]] AlVal xa_air_m4b_push_cond_exprs(auto cls, auto stk) {
  if (!al_is_pair(cls)) {
    return stk;
  } else {
    const auto c = al_head(cls);
    return xa_air_m4b_push_cond_exprs(
      al_tail(cls),
      al_if(al_is_pair(c), [&]() { return xa_air_m4b_push_all(c, stk); }, [&]() { return al_cons(c, stk); })
    );
  }
}

/// True when any symbol in `m0` escapes in non-call-head position OR any `(lambda ...)` contains an MV producer.
/// Failing closed when an MV producer can escape as a closure guarantees no `funcall`/`apply` can invoke an MV producer.
// local
[[nodiscard]] bool xa_air_m4b_sexp_mv_esc_p(auto stk, auto m0) {
  if (al_is_null(stk)) {
    return false;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      if (al_has(m0, al_str(x))) {
        return true;
      } else {
        return xa_air_m4b_sexp_mv_esc_p(rem, m0);
      }
    } else if (al_is_pair(x)) {
      const auto hd = al_head(x);
      const auto tl = al_tail(x);
      if (al_eq(hd, al_sym("quote"))) {
        return xa_air_m4b_sexp_mv_esc_p(rem, m0);
      } else if (al_eq(hd, al_sym("cond"))) {
        return xa_air_m4b_sexp_mv_esc_p(xa_air_m4b_push_cond_exprs(tl, rem), m0);
      } else if (al_eq(hd, al_sym("case")) || al_eq(hd, al_sym("match"))) {
        return xa_air_m4b_sexp_mv_esc_p(
          al_if(al_is_pair(tl), [&]() { return al_cons(al_head(tl), xa_air_m4b_push_case_bodies(al_tail(tl), rem)); }, [&]() { return rem; }),
          m0
        );
      } else if (al_eq(hd, al_sym("lambda"))) {
        const auto lb = al_if(al_is_pair(tl), [&]() { return al_tail(tl); }, [&]() { return nullptr; });
        if (xa_air_m4b_sexp_has_mv_prod_p(xa_air_m4b_push_all(lb, nullptr))) {
          return true;
        } else {
          return xa_air_m4b_sexp_mv_esc_p(xa_air_m4b_push_all(lb, rem), m0);
        }
      } else if (al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("let*")) || al_eq(hd, al_sym("letrec"))) {
        const auto s1 = al_if(al_is_pair(tl), [&]() { return xa_air_m4b_push_all(al_tail(tl), rem); }, [&]() { return rem; });
        const auto bs = al_if(al_is_pair(tl), [&]() { return al_head(tl); }, [&]() { return nullptr; });
        return xa_air_m4b_sexp_mv_esc_p(xa_air_m4b_push_let_inits(bs, s1), m0);
      } else if (al_eq(hd, al_sym("bind")) ||
        al_eq(hd, al_sym("mv-let")) ||
        al_eq(hd, al_sym("mv-bind")) ||
        al_eq(hd, al_sym("multiple-value-bind"))) {
        return xa_air_m4b_sexp_mv_esc_p(
          al_if((al_is_pair(tl) && al_is_pair(al_tail(tl))), [&]() { return xa_air_m4b_push_all(al_tail(tl), rem); }, [&]() { return rem; }),
          m0
        );
      } else if (al_is_sym(hd)) {
        return xa_air_m4b_sexp_mv_esc_p(xa_air_m4b_push_all(tl, rem), m0);
      } else {
        return xa_air_m4b_sexp_mv_esc_p(al_cons(hd, xa_air_m4b_push_all(tl, rem)), m0);
      }
    } else {
      return xa_air_m4b_sexp_mv_esc_p(rem, m0);
    }
  }
}

/// True when any def in `defs` escapes an MV producer from `m0` as a value or contains a multi-value `lambda`.
// local
[[nodiscard]] bool xa_air_m4b_defs_mv_esc_p(auto defs, auto m0) {
  if (al_is_null(defs)) {
    return false;
  } else if (xa_air_m4b_sexp_mv_esc_p(
    xa_air_m4b_push_all(al_nth(int64_t{4}, al_head(defs)), nullptr),
    m0
  )) {
    return true;
  } else {
    return xa_air_m4b_defs_mv_esc_p(al_tail(defs), m0);
  }
}

/// Return the last element of a non-empty list `xs`.
// local
[[nodiscard]] AlVal xa_air_m4b_last_expr(auto xs) {
  if (al_is_null(xs) || al_is_null(al_tail(xs))) {
    return al_head(xs);
  } else {
    return xa_air_m4b_last_expr(al_tail(xs));
  }
}

/// Push tail expressions of `cond`/`case`/`match` clause list `cls` onto `stk` (`cond-p`: 1-elem `(test)` is tail).
// local
[[nodiscard]] AlVal xa_air_m4b_push_clause_tails(auto cls, auto cond_p, auto stk) {
  if (al_is_null(cls)) {
    return stk;
  } else {
    const auto c = al_head(cls);
    return xa_air_m4b_push_clause_tails(
      al_tail(cls),
      cond_p,
      [&]() -> AlVal {
        if (!al_is_pair(c)) {
          return stk;
        } else if (al_is_pair(al_tail(c))) {
          return al_cons(xa_air_m4b_last_expr(al_tail(c)), stk);
        } else if (al_truthy(cond_p)) {
          return al_cons(al_head(c), stk);
        } else {
          return stk;
        }
      }()
    );
  }
}

/// Collect every direct callee symbol reachable in tail position of expressions on `stk` into `m`.
/// Any indirect/closure tailcall (`funcall`/`apply`/`lambda`/non-symbol) sets `'__indirect__` so BFS fails closed.
// local
[[nodiscard]] AlVal xa_air_m4b_tail_callees(auto stk, auto m) {
  if (al_is_null(stk)) {
    return m;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(x)) {
      return xa_air_m4b_tail_callees(rem, m);
    } else {
      const auto hd = al_head(x);
      const auto tl = al_tail(x);
      if (al_eq(hd, al_sym("quote"))) {
        return xa_air_m4b_tail_callees(rem, m);
      } else if (al_eq(hd, al_sym("if"))) {
        const auto s1 = al_if((al_is_pair(tl) && al_is_pair(al_tail(tl))), [&]() { return al_cons(al_nth(int64_t{1}, tl), rem); }, [&]() { return rem; });
        const auto s2 = al_if((al_is_pair(tl) && al_is_pair(al_tail(tl)) && al_is_pair(al_tail(al_tail(tl)))), [&]() { return al_cons(al_nth(int64_t{2}, tl), s1); }, [&]() { return s1; });
        return xa_air_m4b_tail_callees(s2, m);
      } else if (al_eq(hd, al_sym("progn")) ||
        al_eq(hd, al_sym("begin")) ||
        al_eq(hd, al_sym("with-arena")) ||
        al_eq(hd, al_sym("catch-return")) ||
        al_eq(hd, al_sym("and")) ||
        al_eq(hd, al_sym("or"))) {
        return xa_air_m4b_tail_callees(
          al_if(al_is_pair(tl), [&]() { return al_cons(xa_air_m4b_last_expr(tl), rem); }, [&]() { return rem; }),
          m
        );
      } else if (al_eq(hd, al_sym("let")) ||
        al_eq(hd, al_sym("let*")) ||
        al_eq(hd, al_sym("letrec")) ||
        al_eq(hd, al_sym("when")) ||
        al_eq(hd, al_sym("unless")) ||
        al_eq(hd, al_sym("with-caps"))) {
        return xa_air_m4b_tail_callees(
          al_if((al_is_pair(tl) && al_is_pair(al_tail(tl))), [&]() { return al_cons(xa_air_m4b_last_expr(al_tail(tl)), rem); }, [&]() { return rem; }),
          m
        );
      } else if (al_eq(hd, al_sym("bind")) ||
        al_eq(hd, al_sym("mv-let")) ||
        al_eq(hd, al_sym("mv-bind")) ||
        al_eq(hd, al_sym("multiple-value-bind"))) {
        return xa_air_m4b_tail_callees(
          al_if((al_is_pair(tl) && al_is_pair(al_tail(tl)) && al_is_pair(al_tail(al_tail(tl)))), [&]() { return al_cons(xa_air_m4b_last_expr(al_tail(al_tail(tl))), rem); }, [&]() { return rem; }),
          m
        );
      } else if (al_eq(hd, al_sym("cond"))) {
        return xa_air_m4b_tail_callees(xa_air_m4b_push_clause_tails(tl, true, rem), m);
      } else if (al_eq(hd, al_sym("case")) || al_eq(hd, al_sym("match"))) {
        return xa_air_m4b_tail_callees(
          al_if(al_is_pair(tl), [&]() { return xa_air_m4b_push_clause_tails(al_tail(tl), nullptr, rem); }, [&]() { return rem; }),
          m
        );
      } else if (al_eq(hd, al_sym("values"))) {
        return xa_air_m4b_tail_callees(rem, m);
      } else if (al_eq(hd, al_sym("funcall")) || al_eq(hd, al_sym("apply")) || al_eq(hd, al_sym("lambda"))) {
        return xa_air_m4b_tail_callees(rem, al_put(m, al_sym("__indirect__"), true));
      } else if (al_is_sym(hd)) {
        return xa_air_m4b_tail_callees(rem, al_put(m, al_str(hd), true));
      } else {
        return xa_air_m4b_tail_callees(rem, al_put(m, al_sym("__indirect__"), true));
      }
    }
  }
}

/// True when `nm` is a verified non-closure builtin/inline primitive safe in tail position (never an indirect jump).
// local
[[nodiscard]] bool xa_air_m4b_safe_tail_bi_p(std::string nm, auto rt_m) {
  const auto bi = xa_air_l_rt_builtin(nm);
  return ((al_is_pair(bi) &&
      al_truthy([&]() -> AlVal {
        const auto rtn = al_nth(int64_t{2}, bi);
        return al_or(xa_be_x64_peep_rt_sv_p(rtn), [&]() -> AlVal { return al_has(rt_m, rtn); });
      }())) ||
    al_equal(nm, "cons") ||
    al_equal(nm, "car") ||
    al_equal(nm, "cdr") ||
    al_equal(nm, "list") ||
    al_equal(nm, "vec") ||
    al_equal(nm, "null") ||
    al_equal(nm, "not") ||
    al_equal(nm, "eq") ||
    al_equal(nm, "equal") ||
    al_equal(nm, "error") ||
    al_equal(nm, "+") ||
    al_equal(nm, "-") ||
    al_equal(nm, "*") ||
    al_equal(nm, "/") ||
    al_equal(nm, "mod") ||
    al_equal(nm, "=") ||
    al_equal(nm, "<") ||
    al_equal(nm, ">") ||
    al_equal(nm, "<=") ||
    al_equal(nm, ">=") ||
    al_equal(nm, "fx+") ||
    al_equal(nm, "fx-") ||
    al_equal(nm, "fx*") ||
    al_equal(nm, "fx/") ||
    al_equal(nm, "fxmod") ||
    al_equal(nm, "fx=") ||
    al_equal(nm, "fx<") ||
    al_equal(nm, "fx>") ||
    al_equal(nm, "fx<=") ||
    al_equal(nm, "fx>=") ||
    al_equal(nm, "f64") ||
    al_equal(nm, "f64+") ||
    al_equal(nm, "f64-") ||
    al_equal(nm, "f64*") ||
    al_equal(nm, "f64/") ||
    al_equal(nm, "f64=") ||
    al_equal(nm, "f64<") ||
    al_equal(nm, "f64>") ||
    al_equal(nm, "f64<=") ||
    al_equal(nm, "f64>=") ||
    al_equal(nm, "f64p") ||
    al_equal(nm, "pairp") ||
    al_equal(nm, "symbolp") ||
    al_equal(nm, "stringp") ||
    al_equal(nm, "numberp") ||
    al_equal(nm, "vecp") ||
    al_equal(nm, "int") ||
    al_equal(nm, "str") ||
    al_equal(nm, "sym") ||
    al_equal(nm, "sub") ||
    al_equal(nm, "cat") ||
    al_equal(nm, "len") ||
    al_equal(nm, "at") ||
    al_equal(nm, "put") ||
    al_equal(nm, "get") ||
    al_equal(nm, "has") ||
    al_equal(nm, "nth") ||
    al_equal(nm, "reverse") ||
    al_equal(nm, "string-join") ||
    al_equal(nm, "string-append") ||
    al_equal(nm, "string-ref") ||
    al_equal(nm, "char-code-at") ||
    al_equal(nm, "vec-ref") ||
    al_equal(nm, "vec-len") ||
    al_equal(nm, "vec-set") ||
    al_equal(nm, "i64-vec-ref") ||
    al_equal(nm, "i32-vec-ref") ||
    al_equal(nm, "u8-vec-ref") ||
    al_equal(nm, "f64-vec-ref") ||
    al_equal(nm, "f32-vec-ref"));
}

/// Extract a bound variable name string from a parameter/binding entry (`sym` or `(sym type ...)`), else `nil`.
// local
[[nodiscard]] AlVal xa_air_m4b_bvar_name(auto b) {
  if (al_is_str(b)) {
    return b;
  } else if (al_is_sym(b)) {
    return al_str(b);
  } else if (al_is_pair(b) && al_is_str(al_head(b))) {
    return al_head(b);
  } else if (al_is_pair(b) && al_is_sym(al_head(b))) {
    return al_str(al_head(b));
  } else {
    return nullptr;
  }
}

/// Add every variable name in parameter/binding list `xs` into `m`.
// local
[[nodiscard]] AlVal xa_air_m4b_add_bvars(auto xs, auto m) {
  if (!al_is_pair(xs)) {
    return m;
  } else {
    const auto vn = xa_air_m4b_bvar_name(al_head(xs));
    return xa_air_m4b_add_bvars(
      al_tail(xs),
      al_if(al_is_null(vn), [&]() { return m; }, [&]() { return al_put(m, vn, true); })
    );
  }
}

/// Conservatively collect every lexically bound variable name across `stk` into `m` so shadowed tail calls fail closed.
// local
[[nodiscard]] AlVal xa_air_m4b_collect_bvars(auto stk, auto m) {
  if (al_is_null(stk)) {
    return m;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(x)) {
      return xa_air_m4b_collect_bvars(rem, m);
    } else {
      const auto hd = al_head(x);
      const auto tl = al_tail(x);
      if (al_eq(hd, al_sym("quote"))) {
        return xa_air_m4b_collect_bvars(rem, m);
      } else if (al_eq(hd, al_sym("let")) ||
        al_eq(hd, al_sym("let*")) ||
        al_eq(hd, al_sym("letrec")) ||
        al_eq(hd, al_sym("bind")) ||
        al_eq(hd, al_sym("mv-let")) ||
        al_eq(hd, al_sym("mv-bind")) ||
        al_eq(hd, al_sym("multiple-value-bind")) ||
        al_eq(hd, al_sym("lambda"))) {
        const auto m1 = al_if(al_is_pair(tl), [&]() { return xa_air_m4b_add_bvars(al_head(tl), m); }, [&]() { return m; });
        return xa_air_m4b_collect_bvars(xa_air_m4b_push_all(tl, rem), m1);
      } else {
        return xa_air_m4b_collect_bvars(al_cons(hd, xa_air_m4b_push_all(tl, rem)), m);
      }
    }
  }
}

/// True when every symbol in `ks` is unshadowed by `bvars` and is a known module def in `bmap` or verified builtin.
// local
[[nodiscard]] bool xa_air_m4b_tcs_known_p(auto ks, auto bmap, auto rt_m, auto bvars) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_has(bvars, al_head(ks))) {
    return false;
  } else if (al_has(bmap, al_head(ks)) || xa_air_m4b_safe_tail_bi_p(al_head(ks), rt_m)) {
    return xa_air_m4b_tcs_known_p(al_tail(ks), bmap, rt_m, bvars);
  } else {
    return false;
  }
}

/// Build `(name -> (params . body))` lookup map for scanned def list `defs`.
// local
[[nodiscard]] AlVal xa_air_m4b_def_body_map(auto defs, auto m) {
  if (al_is_null(defs)) {
    return m;
  } else {
    const auto d = al_head(defs);
    return xa_air_m4b_def_body_map(
      al_tail(defs),
      al_put(m, al_str(al_nth(int64_t{0}, d)), al_cons(al_nth(int64_t{1}, d), al_nth(int64_t{4}, d)))
    );
  }
}

/// Add every def in `defs` that calls any function in `mv-prod` into `acc` (seed for forward tailcall closure).
// local
[[nodiscard]] AlVal xa_air_m4b_seed_mv_callers(auto defs, auto mv_prod, auto acc) {
  if (al_is_null(defs)) {
    return acc;
  } else {
    const auto d = al_head(defs);
    const auto nm = al_str(al_nth(int64_t{0}, d));
    const auto body = al_nth(int64_t{4}, d);
    return xa_air_m4b_seed_mv_callers(
      al_tail(defs),
      mv_prod,
      [&]() -> AlVal {
        if (al_has(mv_prod, nm) ||
          xa_air_m4b_sexp_calls_mvm_p(xa_air_m4b_push_all(body, nullptr), mv_prod)) {
          return al_put(acc, nm, true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Forward-only BFS tailcall closure from worklist `wl` over `bmap`: fails closed (`nil`) on indirect/shadowed/unknown calls.
// local
[[nodiscard]] AlVal xa_air_m4b_tail_bfs(auto wl, auto bmap, auto rt_m, auto excl) {
  if (al_is_null(wl)) {
    return excl;
  } else {
    const auto nm = al_head(wl);
    const auto rem = al_tail(wl);
    const auto ent = al_get(bmap, nm);
    if (al_is_null(ent)) {
      return xa_air_m4b_tail_bfs(rem, bmap, rt_m, excl);
    } else {
      const auto body = al_tail(ent);
      const auto bvars = xa_air_m4b_collect_bvars(
        xa_air_m4b_push_all(body, nullptr),
        xa_air_m4b_add_bvars(al_head(ent), AlMap{})
      );
      const auto tcs = xa_air_m4b_tail_callees(
        al_if(al_is_pair(body), [&]() { return al_list(xa_air_m4b_last_expr(body)); }, [&]() { return nullptr; }),
        AlMap{}
      );
      const auto ks = al_map_keys(tcs);
      if (al_has(tcs, al_sym("__indirect__")) || (!(xa_air_m4b_tcs_known_p(ks, bmap, rt_m, bvars)))) {
        return nullptr;
      } else {
        const auto r = xa_air_m4b_tail_bfs_add(ks, bmap, excl, rem);
        return xa_air_m4b_tail_bfs(al_tail(r), bmap, rt_m, al_head(r));
      }
    }
  }
}

/// Insert unseen module-def tail-callee names `ks` into `(excl . wl)`.
// local
[[nodiscard]] AlVal xa_air_m4b_tail_bfs_add(auto ks, auto bmap, auto excl, auto wl) {
  if (al_is_null(ks)) {
    return al_cons(excl, wl);
  } else {
    const auto k = al_head(ks);
    if (al_has(excl, k) || (!(al_has(bmap, k)))) {
      return xa_air_m4b_tail_bfs_add(al_tail(ks), bmap, excl, wl);
    } else {
      return xa_air_m4b_tail_bfs_add(al_tail(ks), bmap, al_put(excl, k, true), al_cons(k, wl));
    }
  }
}

/// Build `(excl-m . rt-m)` context for closed-world standalone ELF `"sv-clean-x64"` tagging, failing closed (`nil`)
/// whenever any MV producer escapes as a closure, any `lambda` produces MV, or any MV caller reaches an indirect,
/// lexically shadowed, or unknown tailcall.
[[nodiscard]] AlVal xa_air_m4b_build_mv_excl_map(auto defs, auto top_defs) {
  const auto m0 = xa_air_m4b_collect_mv_defs(top_defs, xa_air_m4b_collect_mv_defs(defs, AlMap{}));
  const auto rt_m = xa_air_ipa_svnm_x64_rt_map();
  if (al_len(m0) == int64_t{0}) {
    return al_cons(m0, rt_m);
  } else if (xa_air_m4b_defs_mv_esc_p(defs, m0) || xa_air_m4b_defs_mv_esc_p(top_defs, m0)) {
    return nullptr;
  } else {
    const auto m1 = xa_air_m4b_seed_mv_callers(top_defs, m0, xa_air_m4b_seed_mv_callers(defs, m0, m0));
    const auto bmap = xa_air_m4b_def_body_map(top_defs, xa_air_m4b_def_body_map(defs, AlMap{}));
    const auto closed = xa_air_m4b_tail_bfs(al_map_keys(m1), bmap, rt_m, m1);
    if (al_is_null(closed)) {
      return nullptr;
    } else {
      return al_cons(closed, rt_m);
    }
  }
}

