// [Alien pure view (cpp) | 46 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}

[[nodiscard]] AlVal xa_be_leaf_gm_unpack(auto pks, auto acc);
[[nodiscard]] AlVal xa_be_leaf_gm_unpack1(auto v, auto cnt, auto acc);
[[nodiscard]] AlVal xa_be_leaf_gm_first_fill(auto text, auto isa, auto bs, auto b);
[[nodiscard]] AlVal xa_be_leaf_gm_body(auto bodies, auto c_sym);
[[nodiscard]] AlVal xa_be_leaf_gm_sort(auto rs);
[[nodiscard]] AlVal xa_be_leaf_gm_sort_loop(auto rs, auto acc);
[[nodiscard]] AlVal xa_be_leaf_gm_ins(auto r, auto xs, auto pre);
[[nodiscard]] AlVal xa_be_leaf_gm_minus(auto xs, auto drop, auto acc);
[[nodiscard]] AlVal xa_be_leaf_gm_in_p(auto x, auto xs);
[[nodiscard]] AlVal xa_be_leaf_gm_enc_recs(auto rs, auto noff, auto acc);
[[nodiscard]] AlVal xa_be_leaf_gm_enc_strs(auto rs, auto acc);
[[nodiscard]] AlVal xa_be_leaf_gm_nul(auto s, auto p, auto lim);
[[nodiscard]] AlVal xa_be_leaf_gm_dec_recs(auto s, auto p, auto k, auto sb, auto sz, auto acc);
[[nodiscard]] AlVal xa_be_leaf_gm_f(auto s, auto p, auto i);
[[nodiscard]] AlVal xa_be_leaf_gm_shape_ok_p(auto rs, auto prev_end, auto names);
[[nodiscard]] AlVal xa_be_leaf_gm_nils(auto k, auto acc);
[[nodiscard]] AlVal xa_obj_leaf_manifest(auto b);
[[nodiscard]] AlVal xa_obj_leaf_mf_syms(auto ss, auto acc);
[[nodiscard]] AlVal xa_obj_leaf_mf_strs(auto ss, auto acc);
[[nodiscard]] AlVal xa_obj_leaf_mf_rels(auto rs, auto acc);

/// Bytes of the x86-64 `xa-push-nops-raw` fill of length n as a string (packed entries: count in bits 56..63, bytes
/// little-endian below).
[[nodiscard]] AlVal xa_be_leaf_gm_nops(auto n) {
  return xa_dwc_bytes(xa_be_leaf_gm_unpack(al_reverse(xa_push_nops_raw(n, nullptr)), nullptr));
}

/// Reversed byte list of packed fill entries pks pushed onto acc.
[[nodiscard]] AlVal xa_be_leaf_gm_unpack(auto pks, auto acc) {
  if (al_is_null(pks)) {
    return acc;
  } else {
    return xa_be_leaf_gm_unpack(
      al_tail(pks),
      xa_be_leaf_gm_unpack1(
        (al_head(pks) & int64_t{72057594037927935LL}),
        al_shr(al_head(pks), int64_t{56}),
        acc
      )
    );
  }
}

/// Push the low cnt bytes of v (little-endian) onto reversed acc.
[[nodiscard]] AlVal xa_be_leaf_gm_unpack1(auto v, auto cnt, auto acc) {
  if (cnt <= int64_t{0}) {
    return acc;
  } else {
    return xa_be_leaf_gm_unpack1(
      al_shr(v, int64_t{8}),
      al_fx_sub(cnt, int64_t{1}),
      al_cons((v & int64_t{255}), acc)
    );
  }
}

/// Round p up to a multiple of a.
[[nodiscard]] AlVal xa_be_leaf_gm_up(auto p, auto a) {
  return al_fx_mul(al_div(al_fx_add(p, al_fx_sub(a, int64_t{1})), a), a);
}

/// True when bytes [p, b) of text are all zero.
[[nodiscard]] AlVal xa_be_leaf_gm_zeros_p(auto text, auto p, auto b) {
  if (p >= b) {
    return true;
  } else if (al_at(text, p) == int64_t{0}) {
    return xa_be_leaf_gm_zeros_p(text, al_fx_add(p, int64_t{1}), b);
  } else {
    return nullptr;
  }
}

/// True when bytes [p, b) of text are exactly an x86-64 alignment fill for position p: `align16` / `align32` NOPs, or
/// `align8` zero bytes. A zero-length gap is fill.
[[nodiscard]] AlVal xa_be_leaf_gm_x64_fill_p(auto text, auto p, auto b) {
  return al_or(
    (p == b),
    [&]() -> AlVal {
      return al_or(
        (((xa_be_leaf_gm_up(p, int64_t{16}) == b) || (xa_be_leaf_gm_up(p, int64_t{32}) == b)) &&
          al_equal(al_sub(text, p, b), xa_be_leaf_gm_nops(al_fx_sub(b, p)))),
        [&]() -> AlVal {
          return al_and(
            (xa_be_leaf_gm_up(p, int64_t{8}) == b),
            [&]() -> AlVal {
              return xa_be_leaf_gm_zeros_p(text, p, b);
            }
          );
        }
      );
    }
  );
}

/// Little-endian u32 of text at p.
[[nodiscard]] AlVal xa_be_leaf_gm_w(auto text, auto p) {
  return xa_be_leaf_md_rd(text, p, int64_t{4});
}

/// True when words [p, b) are all `nop` (0xd503201f).
[[nodiscard]] AlVal xa_be_leaf_gm_nopw_p(auto text, auto p, auto b) {
  if (p >= b) {
    return true;
  } else if (xa_be_leaf_gm_w(text, p) == int64_t{3573751839LL}) {
    return xa_be_leaf_gm_nopw_p(text, al_fx_add(p, int64_t{4}), b);
  } else {
    return nullptr;
  }
}

/// True when words [p, b) are exactly an AArch64 alignment fill for position p: `align32` `nop` words, or
/// `align8` / `align16` zero words. A zero-length gap is fill.
[[nodiscard]] AlVal xa_be_leaf_gm_a64_fill_p(auto text, auto p, auto b) {
  return al_or(
    (p == b),
    [&]() -> AlVal {
      return al_or(
        al_and(
          (xa_be_leaf_gm_up(p, int64_t{32}) == b),
          [&]() -> AlVal {
            return xa_be_leaf_gm_nopw_p(text, p, b);
          }
        ),
        [&]() -> AlVal {
          return al_and(
            ((xa_be_leaf_gm_up(p, int64_t{8}) == b) || (xa_be_leaf_gm_up(p, int64_t{16}) == b)),
            [&]() -> AlVal {
              return xa_be_leaf_gm_zeros_p(text, p, b);
            }
          );
        }
      );
    }
  );
}

/// Instruction boundaries of text from start up to b (ascending, start first), or nil unless the decode lands
/// exactly on b. x86-64 uses the table-driven length decoder; AArch64 is one 4-byte word per instruction.
[[nodiscard]] AlVal xa_be_leaf_gm_bounds(auto text, auto isa, auto p, auto b, auto acc) {
  if (p == b) {
    return al_reverse(al_cons(p, acc));
  } else if (p > b) {
    return nullptr;
  } else if (al_equal(isa, "x86-64")) {
    const auto n = xa_dwc_pk_len(xa_dwc_decode(text, p, b));
    if (n <= int64_t{0}) {
      return nullptr;
    } else {
      return xa_be_leaf_gm_bounds(text, isa, al_fx_add(p, n), b, al_cons(p, acc));
    }
  } else {
    return xa_be_leaf_gm_bounds(text, isa, al_fx_add(p, int64_t{4}), b, al_cons(p, acc));
  }
}

/// End of the body starting at start whose owner range stops at b: the first instruction boundary whose tail to b is
/// exactly alignment fill, or -1 when no boundary qualifies or the decode does not land on b.
[[nodiscard]] AlVal xa_be_leaf_gm_end(auto text, auto isa, auto start, auto b) {
  if ((start < int64_t{0}) || (start > b) || (b > al_len(text))) {
    return int64_t{-1};
  } else {
    return xa_be_leaf_gm_first_fill(
      text,
      isa,
      xa_be_leaf_gm_bounds(text, isa, start, b, nullptr),
      b
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_gm_first_fill(auto text, auto isa, auto bs, auto b) {
  if (al_is_null(bs)) {
    return int64_t{-1};
  } else if (al_truthy(al_if(al_equal(isa, "x86-64"), [&]() { return xa_be_leaf_gm_x64_fill_p(text, al_head(bs), b); }, [&]() { return xa_be_leaf_gm_a64_fill_p(text, al_head(bs), b); }))) {
    return al_head(bs);
  } else {
    return xa_be_leaf_gm_first_fill(text, isa, al_tail(bs), b);
  }
}

/// Offset of the global text symbol named nm, or -1.
[[nodiscard]] AlVal xa_be_leaf_gm_goff(auto globals, auto nm) {
  return xa_be_leaf_md_off(globals, nm);
}

/// Tier of export c-sym from the final code: 0 when no `xa_lf_fast_<c-sym>` body exists, 2 when its body binds the
/// bailout label, else 1.
[[nodiscard]] AlVal xa_be_leaf_gm_tier(auto bodies, auto c_sym, auto isa) {
  const auto b = xa_be_leaf_gm_body(bodies, c_sym);
  if (al_is_null(b)) {
    return int64_t{0};
  } else if (al_truthy(xa_be_leaf_md_has_lbl_p(al_tail(b), isa, xa_be_leaf_bail_lbl(c_sym)))) {
    return int64_t{2};
  } else {
    return int64_t{1};
  }
}

/// The `(c-sym . insts)` entry of bodies for c-sym, or nil.
[[nodiscard]] AlVal xa_be_leaf_gm_body(auto bodies, auto c_sym) {
  if (al_is_null(bodies)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(bodies)), c_sym)) {
    return al_head(bodies);
  } else {
    return xa_be_leaf_gm_body(al_tail(bodies), c_sym);
  }
}

/// One record `#(name tier c-off c-len fast-off fast-len slow-off slow-len)` for export c-sym, or nil when an extent
/// cannot be derived exactly (the gate then reports the missing record).
[[nodiscard]] AlVal xa_be_leaf_gm_record(auto c_sym, auto tier, auto defs, auto globals, auto text, auto isa) {
  const auto tsz = al_len(text);
  const auto c_off = xa_be_leaf_gm_goff(globals, c_sym);
  const auto f_off = al_if((tier > int64_t{0}), [&]() { return xa_be_leaf_md_off(defs, xa_be_leaf_fast_lbl(c_sym)); }, [&]() { return int64_t{0}; });
  const auto s_off = al_if((tier > int64_t{0}), [&]() { return xa_be_leaf_md_off(defs, xa_be_leaf_slow_lbl(c_sym)); }, [&]() { return int64_t{0}; });
  if (c_off < int64_t{0}) {
    return nullptr;
  } else if (tier == int64_t{0}) {
    const auto ce = xa_be_leaf_gm_end(text, isa, c_off, xa_be_leaf_md_next(defs, c_off, tsz));
    if (ce <= c_off) {
      return nullptr;
    } else {
      return std::vector<AlVal>{
        c_sym,
        int64_t{0},
        c_off,
        al_fx_sub(ce, c_off),
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
      };
    }
  } else if ((f_off <= c_off) || (s_off <= f_off)) {
    return nullptr;
  } else {
    const auto ce = xa_be_leaf_gm_end(text, isa, c_off, f_off);
    const auto fe = xa_be_leaf_gm_end(text, isa, f_off, s_off);
    const auto se = xa_be_leaf_gm_end(text, isa, s_off, xa_be_leaf_md_next(defs, s_off, tsz));
    if ((ce <= c_off) ||
      (fe <= f_off) ||
      (se <= s_off) ||
      (!(xa_be_leaf_md_next(defs, c_off, tsz) == f_off)) ||
      (!(xa_be_leaf_md_next(defs, f_off, tsz) == s_off))) {
      return nullptr;
    } else {
      return std::vector<AlVal>{
        c_sym,
        tier,
        c_off,
        al_fx_sub(ce, c_off),
        f_off,
        al_fx_sub(fe, f_off),
        s_off,
        al_fx_sub(se, s_off),
      };
    }
  }
}

/// Records of every export of exps (nil records dropped), sorted by c_off.
[[nodiscard]] AlVal xa_be_leaf_gm_records(auto exps, auto bodies, auto defs, auto globals, auto text, auto isa, auto acc) {
  if (al_is_null(exps)) {
    return xa_be_leaf_gm_sort(acc);
  } else {
    const auto c = al_head(exps);
    const auto r = xa_be_leaf_gm_record(c, xa_be_leaf_gm_tier(bodies, c, isa), defs, globals, text, isa);
    return xa_be_leaf_gm_records(
      al_tail(exps),
      bodies,
      defs,
      globals,
      text,
      isa,
      al_if(al_is_null(r), [&]() { return acc; }, [&]() { return al_cons(r, acc); })
    );
  }
}

/// Insertion sort of records by c_off.
[[nodiscard]] AlVal xa_be_leaf_gm_sort(auto rs) {
  return xa_be_leaf_gm_sort_loop(rs, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_gm_sort_loop(auto rs, auto acc) {
  if (al_is_null(rs)) {
    return acc;
  } else {
    return xa_be_leaf_gm_sort_loop(al_tail(rs), xa_be_leaf_gm_ins(al_head(rs), acc, nullptr));
  }
}

[[nodiscard]] AlVal xa_be_leaf_gm_ins(auto r, auto xs, auto pre) {
  if (al_is_null(xs)) {
    return xa_rev_prepend(pre, al_list(r));
  } else if (al_at_c<2>(r) <= al_at_c<2>(al_head(xs))) {
    return xa_rev_prepend(pre, al_cons(r, xs));
  } else {
    return xa_be_leaf_gm_ins(r, al_tail(xs), al_cons(al_head(xs), pre));
  }
}

/// Export C symbols of a lifecycle-carrying global list gdefs (the `--lib` lifecycle names of lib-pfx removed).
[[nodiscard]] AlVal xa_be_leaf_gm_exports(auto gdefs, auto lib_p, auto lib_pfx) {
  if (!al_truthy(lib_p)) {
    return nullptr;
  } else {
    return xa_be_leaf_gm_minus(gdefs, xa_ffi_lifecycle_names(lib_pfx), nullptr);
  }
}

[[nodiscard]] AlVal xa_be_leaf_gm_minus(auto xs, auto drop, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_be_leaf_gm_in_p(al_head(xs), drop))) {
    return xa_be_leaf_gm_minus(al_tail(xs), drop, acc);
  } else {
    return xa_be_leaf_gm_minus(al_tail(xs), drop, al_cons(al_head(xs), acc));
  }
}

/// True when string x equals some element of xs.
[[nodiscard]] AlVal xa_be_leaf_gm_in_p(auto x, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(x, al_head(xs))) {
    return true;
  } else {
    return xa_be_leaf_gm_in_p(x, al_tail(xs));
  }
}

/// Encode records as the section payload: header, 40-byte records, string table (exact size, no padding).
[[nodiscard]] AlVal xa_be_leaf_gm_encode(auto recs) {
  [[maybe_unused]] const auto _x_th_1 = xa_be_leaf_md_u(
    xa_list_len(recs),
    int64_t{4},
    xa_be_leaf_md_u(
      int64_t{1},
      int64_t{4},
      xa_be_leaf_md_str("ALNLEAF1", int64_t{0}, nullptr)
    )
  );
  [[maybe_unused]] const auto _x_th_2 = xa_be_leaf_gm_enc_recs(recs, int64_t{0}, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_leaf_gm_enc_strs(recs, _x_th_2);
  return xa_dwc_bytes(_x_th_3);
}

[[nodiscard]] AlVal xa_be_leaf_gm_enc_recs(auto rs, auto noff, auto acc) {
  if (al_is_null(rs)) {
    return acc;
  } else {
    const auto r = al_head(rs);
    return xa_be_leaf_gm_enc_recs(
      al_tail(rs),
      al_fx_add(noff, al_fx_add(al_len(al_at_c<0>(r)), int64_t{1})),
      [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = acc;
        [[maybe_unused]] const auto _x_th_2 = xa_be_leaf_md_u(noff, int64_t{4}, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_leaf_md_u(al_at_c<1>(r), int64_t{4}, _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_leaf_md_u(int64_t{1}, int64_t{4}, _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_be_leaf_md_u(int64_t{0}, int64_t{4}, _x_th_4);
        [[maybe_unused]] const auto _x_th_6 = xa_be_leaf_md_u(al_at_c<2>(r), int64_t{4}, _x_th_5);
        [[maybe_unused]] const auto _x_th_7 = xa_be_leaf_md_u(al_at_c<3>(r), int64_t{4}, _x_th_6);
        [[maybe_unused]] const auto _x_th_8 = xa_be_leaf_md_u(al_at_c<4>(r), int64_t{4}, _x_th_7);
        [[maybe_unused]] const auto _x_th_9 = xa_be_leaf_md_u(al_at_c<5>(r), int64_t{4}, _x_th_8);
        [[maybe_unused]] const auto _x_th_10 = xa_be_leaf_md_u(al_at_c<6>(r), int64_t{4}, _x_th_9);
        return xa_be_leaf_md_u(al_at_c<7>(r), int64_t{4}, _x_th_10);
      }()
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_gm_enc_strs(auto rs, auto acc) {
  if (al_is_null(rs)) {
    return acc;
  } else {
    return xa_be_leaf_gm_enc_strs(
      al_tail(rs),
      al_cons(int64_t{0}, xa_be_leaf_md_str(al_at_c<0>(al_head(rs)), int64_t{0}, acc))
    );
  }
}

/// NUL-terminated string of s at p (stopping at lim), or nil when unterminated.
[[nodiscard]] AlVal xa_be_leaf_gm_cstr(auto s, auto p, auto lim) {
  const auto e = xa_be_leaf_gm_nul(s, p, lim);
  if (e < int64_t{0}) {
    return nullptr;
  } else {
    return al_sub(s, p, e);
  }
}

[[nodiscard]] AlVal xa_be_leaf_gm_nul(auto s, auto p, auto lim) {
  if (p >= lim) {
    return int64_t{-1};
  } else if (al_at(s, p) == int64_t{0}) {
    return p;
  } else {
    return xa_be_leaf_gm_nul(s, al_fx_add(p, int64_t{1}), lim);
  }
}

/// Decode a section payload into records `#(name tier sec c-off c-len fast-off fast-len slow-off slow-len)`, or nil
/// when the shape is malformed: magic, version 1, exact size `16 + 40n + strtab` (the string table ends with NUL),
/// in-range unique names, sorted disjoint in-record ranges, the tier and zero-field rules, text_sec_idx 1, reserved 0.
[[nodiscard]] AlVal xa_be_leaf_gm_decode(auto s) {
  if ((!al_is_str(s)) ||
    (al_len(s) < int64_t{16}) ||
    (!(al_equal(al_sub(s, int64_t{0}, int64_t{8}), "ALNLEAF1"))) ||
    (!(xa_be_leaf_md_rd(s, int64_t{8}, int64_t{4}) == int64_t{1}))) {
    return nullptr;
  } else {
    const auto n = xa_be_leaf_md_rd(s, int64_t{12}, int64_t{4});
    const auto sb = al_fx_add(int64_t{16}, al_fx_mul(int64_t{40}, n));
    const auto sz = al_len(s);
    if ((sb > sz) ||
      ((n > int64_t{0}) && ((sb == sz) || (!(al_at(s, al_fx_sub(sz, int64_t{1})) == int64_t{0})))) ||
      ((n == int64_t{0}) && (!(sb == sz)))) {
      return nullptr;
    } else {
      const auto rs = xa_be_leaf_gm_dec_recs(s, int64_t{16}, n, sb, sz, nullptr);
      if ((!(al_eq(rs, al_sym("bad")))) &&
        al_truthy(xa_be_leaf_gm_shape_ok_p(rs, int64_t{-1}, nullptr))) {
        return rs;
      } else {
        return nullptr;
      }
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_gm_dec_recs(auto s, auto p, auto k, auto sb, auto sz, auto acc) {
  if (k <= int64_t{0}) {
    return al_reverse(acc);
  } else {
    const auto no = xa_be_leaf_gm_f(s, p, int64_t{0});
    const auto nm = al_if((al_fx_add(sb, no) < sz), [&]() { return xa_be_leaf_gm_cstr(s, al_fx_add(sb, no), sz); }, [&]() { return nullptr; });
    if (al_is_null(nm) ||
      (al_len(nm) == int64_t{0}) ||
      (!(xa_be_leaf_gm_f(s, p, int64_t{2}) == int64_t{1})) ||
      (!(xa_be_leaf_gm_f(s, p, int64_t{3}) == int64_t{0}))) {
      return al_sym("bad");
    } else {
      return xa_be_leaf_gm_dec_recs(
        s,
        al_fx_add(p, int64_t{40}),
        al_fx_sub(k, int64_t{1}),
        sb,
        sz,
        al_cons(std::vector<AlVal>{
          nm,
          xa_be_leaf_gm_f(s, p, int64_t{1}),
          int64_t{1},
          xa_be_leaf_gm_f(s, p, int64_t{4}),
          xa_be_leaf_gm_f(s, p, int64_t{5}),
          xa_be_leaf_gm_f(s, p, int64_t{6}),
          xa_be_leaf_gm_f(s, p, int64_t{7}),
          xa_be_leaf_gm_f(s, p, int64_t{8}),
          xa_be_leaf_gm_f(s, p, int64_t{9}),
        }, acc)
      );
    }
  }
}

/// Field i (u32) of the 40-byte record at p.
[[nodiscard]] AlVal xa_be_leaf_gm_f(auto s, auto p, auto i) {
  return xa_be_leaf_md_rd(s, al_fx_add(p, al_fx_mul(int64_t{4}, i)), int64_t{4});
}

/// True when decoded records rs obey the tier / zero-field rules, are sorted with disjoint in-record ranges, and have
/// unique names (prev-end the end of the previous record's last range, names the names seen).
[[nodiscard]] AlVal xa_be_leaf_gm_shape_ok_p(auto rs, auto prev_end, auto names) {
  if (al_is_null(rs)) {
    return true;
  } else {
    const auto r = al_head(rs);
    const auto tier = al_at_c<1>(r);
    const auto c0 = al_at_c<3>(r);
    const auto cl = al_at_c<4>(r);
    const auto f0 = al_at_c<5>(r);
    const auto fl = al_at_c<6>(r);
    const auto s0 = al_at_c<7>(r);
    const auto sl = al_at_c<8>(r);
    const auto ok = [&]() -> AlVal {
      if (tier == int64_t{0}) {
        return ((cl > int64_t{0}) &&
          (f0 == int64_t{0}) &&
          (fl == int64_t{0}) &&
          (s0 == int64_t{0}) &&
          (sl == int64_t{0}));
      } else if ((tier == int64_t{1}) || (tier == int64_t{2})) {
        return ((cl > int64_t{0}) &&
          (fl > int64_t{0}) &&
          (sl > int64_t{0}) &&
          (al_fx_add(c0, cl) <= f0) &&
          (al_fx_add(f0, fl) <= s0));
      } else {
        return nullptr;
      }
    }();
    const auto end = al_if((tier == int64_t{0}), [&]() { return al_fx_add(c0, cl); }, [&]() { return al_fx_add(s0, sl); });
    return al_and(
      ok,
      [&]() -> AlVal {
        return al_and(
          (c0 >= prev_end),
          [&]() -> AlVal {
            return al_and(
              (!(al_truthy(xa_be_leaf_gm_in_p(al_at_c<0>(r), names)))),
              [&]() -> AlVal {
                return xa_be_leaf_gm_shape_ok_p(al_tail(rs), end, al_cons(al_at_c<0>(r), names));
              }
            );
          }
        );
      }
    );
  }
}

/// Gate payload of a final bundle: one record per export of exps, or nil when exps is empty (non-`--lib` objects and
/// libraries without `export-c` stay byte-identical).
[[nodiscard]] AlVal xa_be_leaf_gm_payload(auto bundle, auto code, auto isa, auto exps) {
  if (al_is_null(exps)) {
    return nullptr;
  } else {
    const auto locals = xa_obj_b_locals(bundle);
    const auto globals = xa_obj_b_globals(bundle);
    const auto text = xa_obj_elf_payload_str(xa_obj_b_text(bundle));
    const auto bodies = xa_be_leaf_md_bodies(code, isa, nullptr);
    return xa_be_leaf_gm_encode(
      xa_be_leaf_gm_records(
        exps,
        bodies,
        xa_append_fast(locals, globals),
        globals,
        text,
        isa,
        nullptr
      )
    );
  }
}

/// The per-PC unwind descriptor bytes of a bundle (field 17, consumed only by the `-g` post-passes), or nil.
[[nodiscard]] AlVal xa_obj_b_leaf_unw(auto b) {
  if (xa_list_len(b) > int64_t{17}) {
    const auto m = al_nth(int64_t{17}, b);
    if (al_is_str(m) && (al_len(m) > int64_t{0})) {
      return m;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Bundle b padded with nils to at least 18 fields, with field 16 set to gate and field 17 to unw.
[[nodiscard]] AlVal xa_be_leaf_gm_set(auto b, auto gate, auto unw) {
  const auto n = xa_list_len(b);
  return xa_be_leaf_md_set_nth(
    xa_be_leaf_md_set_nth(
      al_if((n < int64_t{18}), [&]() { return xa_append_fast(b, xa_be_leaf_gm_nils(al_fx_sub(int64_t{18}, n), nullptr)); }, [&]() { return b; }),
      int64_t{16},
      gate,
      int64_t{0},
      nullptr
    ),
    int64_t{17},
    unw,
    int64_t{0},
    nullptr
  );
}

[[nodiscard]] AlVal xa_be_leaf_gm_nils(auto k, auto acc) {
  if (k <= int64_t{0}) {
    return acc;
  } else {
    return xa_be_leaf_gm_nils(al_fx_sub(k, int64_t{1}), al_cons(nullptr, acc));
  }
}

/// Target descriptor td with the twin mode of opts (`"leaf-twin"`: 'elf or 'manifest) recorded in slot 9 (slot 8,
/// the `-g` description, padded with nil when absent); td unchanged without the flag. Apple targets only.
[[nodiscard]] AlVal xa_obj_leaf_twin_td(auto td, auto opts) {
  const auto m = al_get(opts, "leaf-twin");
  const auto k = al_if(al_truthy(al_get(opts, "leaf-test-short-catch")), [&]() { return al_list(al_sym("short-catch")); }, [&]() { return nullptr; });
  if (al_is_null(m) && al_list_empty(k)) {
    return td;
  } else if ((!al_is_null(m)) && (!al_truthy(xa_tgt_apple_p(td)))) {
    throw std::runtime_error(al_str("--leaf-twin-elf / --leaf-twin-manifest require an Apple Mach-O target"));
  } else if (xa_list_len(td) >= int64_t{9}) {
    return xa_append_fast(td, al_cons(m, k));
  } else {
    return xa_append_fast(td, al_cons(nullptr, al_cons(m, k)));
  }
}

/// True when descriptor td carries the harness-only Test #12 knob (slot 10, set only by `xa-be-leaf-st-obj-cli-short-catch`,
/// never by a CLI flag) that leaves the AArch64 `--lib` general trampoline's catch-depth check as the short
/// `(bcond "cs" "rt_err_catch_depth")` for the re-emitted two-export Apple negative control (Sections 3.6, 5.2).
[[nodiscard]] AlVal xa_obj_leaf_short_catch_p(auto td) {
  return (al_is_pair(td) &&
    (xa_list_len(td) > int64_t{10}) &&
    al_eq(al_nth(int64_t{10}, td), al_sym("short-catch")));
}

/// Twin mode of a target descriptor ('elf, 'manifest, or nil).
[[nodiscard]] AlVal xa_obj_leaf_twin_mode(auto td) {
  if (al_is_pair(td) && (xa_list_len(td) > int64_t{9})) {
    return al_nth(int64_t{9}, td);
  } else {
    return nullptr;
  }
}

/// The Apple object bytes of pruned bundle pb: the Mach-O object, or in twin mode the ELF twin or the manifest text.
[[nodiscard]] AlVal xa_obj_leaf_apple_emit(auto pb, auto td) {
  const auto m = xa_obj_leaf_twin_mode(td);
  if (al_eq(m, al_sym("elf"))) {
    return xa_obj_elf_emit(pb);
  } else if (al_eq(m, al_sym("manifest"))) {
    return xa_obj_leaf_manifest(pb);
  } else {
    return xa_obj_macho_emit(pb);
  }
}

/// True when b is a twin output (ELF bytes or manifest text), which the Mach-O `-g` post-pass leaves unchanged.
[[nodiscard]] AlVal xa_obj_leaf_twin_bytes_p(auto b) {
  return (al_is_str(b) &&
    (al_len(b) >= int64_t{4}) &&
    (al_equal(al_sub(b, int64_t{0}, int64_t{4}), xa_dwc_bytes(al_list(int64_t{70}, int64_t{76}, int64_t{69}, int64_t{127}))) ||
      al_equal(al_sub(b, int64_t{0}, int64_t{4}), "(ali")));
}

/// Manifest text of bundle b: `(alien-leaf-manifest 1 (locals ...) (globals ...) (exts ...) (trelocs ...))`, each
/// symbol `("name" sec off kind)` and each relocation `(off kind skind "name" addend)`.
[[nodiscard]] AlVal xa_obj_leaf_manifest(auto b) {
  return al_bytes_concat(al_list(
    "(alien-leaf-manifest 1\n (locals",
    xa_obj_leaf_mf_syms(xa_obj_b_locals(b), nullptr),
    ")\n (globals",
    xa_obj_leaf_mf_syms(xa_obj_b_globals(b), nullptr),
    ")\n (exts",
    xa_obj_leaf_mf_strs(xa_obj_b_exts(b), nullptr),
    ")\n (trelocs",
    xa_obj_leaf_mf_rels(xa_obj_b_trelocs(b), nullptr),
    "))\n"
  ));
}

[[nodiscard]] AlVal xa_obj_leaf_mf_q(auto s) {
  return al_cat("\"", al_str(s), "\"");
}

[[nodiscard]] AlVal xa_obj_leaf_mf_syms(auto ss, auto acc) {
  if (al_is_null(ss)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto s = al_head(ss);
    return xa_obj_leaf_mf_syms(
      al_tail(ss),
      al_cons(al_cat("\n  (", xa_obj_leaf_mf_q(xa_obj_sym_name(s)), " ", al_str(xa_obj_sym_sec(s)), " ", al_str(xa_obj_sym_off(s)), " ", [&]() -> AlVal {
        const auto k = xa_obj_sym_kind(s);
        if (al_is_null(k)) {
          return "none";
        } else {
          return al_str(k);
        }
      }(), ")"), acc)
    );
  }
}

[[nodiscard]] AlVal xa_obj_leaf_mf_strs(auto ss, auto acc) {
  if (al_is_null(ss)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xa_obj_leaf_mf_strs(
      al_tail(ss),
      al_cons(al_cat(" ", xa_obj_leaf_mf_q(al_head(ss))), acc)
    );
  }
}

[[nodiscard]] AlVal xa_obj_leaf_mf_rels(auto rs, auto acc) {
  if (al_is_null(rs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto r = al_head(rs);
    return xa_obj_leaf_mf_rels(
      al_tail(rs),
      al_cons(al_cat("\n  (", al_str(xa_obj_tr_off(r)), " ", al_str(xa_obj_tr_kind(r)), " ", al_str(xa_obj_tr_skind(r)), " ", xa_obj_leaf_mf_q(xa_obj_lbl_name(xa_obj_tr_sname(r))), " ", al_str(xa_obj_tr_addend(r)), ")"), acc)
    );
  }
}

