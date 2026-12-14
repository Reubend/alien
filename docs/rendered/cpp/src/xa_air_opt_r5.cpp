// [Alien pure view (cpp) | 229 fns, 0 structs | 0 effectful]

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
template <typename F, typename A, typename M> inline auto al_map_fold(F&& fn, A acc, const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    for (const auto& kv : m) acc = fn(acc, kv.first, kv.second);
    return acc;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_fold(std::forward<F>(fn), std::move(acc), *mp);
    throw std::runtime_error("Expected map");
  } else { (void)fn; (void)acc; (void)m; throw std::runtime_error("Expected map"); }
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
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_air_r5_uc_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto m);
[[nodiscard]] AlVal xa_air_r5ca_db_iv(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto m);
[[nodiscard]] AlVal xa_air_r5ua_rf_facts(auto fs, auto hf, auto hr);
[[nodiscard]] AlVal xa_air_r5ua_ops_alias_p(auto ops, auto tnm, int64_t pidx, auto pnm, auto init_var);
[[nodiscard]] AlVal xa_air_r5ua_b0_inv(auto ps, int64_t idx, std::vector<AlVal> blks, int64_t nb, auto b0nm, auto b0_np, auto m);
[[nodiscard]] AlVal xa_air_r5ua_lh_inv(std::vector<AlVal> blks, int64_t b, int64_t nb, auto it, auto m);
[[nodiscard]] AlVal xa_air_r5ua_fep_ops(auto ops, auto bnm, int64_t pidx, auto pnm, auto m, auto found);
[[nodiscard]] AlVal xa_air_r5ua_lh_ps(auto ps, int64_t idx, std::vector<AlVal> blks, int64_t nb, auto bnm, auto m);
[[nodiscard]] AlVal xa_air_r5ua_ibp_loop(std::vector<AlVal> blks, int64_t b, int64_t nb, auto it, auto sw_m);
[[nodiscard]] AlVal xa_air_r5ua_ibp_ps(auto ps, int64_t idx, std::vector<AlVal> blks, int64_t nb, auto bnm, auto sw_m);
[[nodiscard]] AlVal xa_air_r5ua_ibp_width(std::vector<AlVal> blks, int64_t b, int64_t nb, auto bnm, int64_t pidx, auto pnm, auto sw_m, int64_t mx);
[[nodiscard]] AlVal xa_air_r5ua_ibp_ops(auto ops, auto bnm, int64_t pidx, auto pnm, auto sw_m, int64_t mx);
[[nodiscard]] AlVal xa_air_r5ua_i32f_facts(auto fs, auto hf, auto hr);
[[nodiscard]] AlVal xa_air_r5ua_ci32_ps(auto ps, auto m);
[[nodiscard]] AlVal xa_air_r5ua_cs3_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto sw_m, auto m);
[[nodiscard]] AlVal xa_air_r5ua_cpl_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto iv_set, auto lset, auto sub_m, auto uge_m);
[[nodiscard]] AlVal xa_air_r5ua_cud_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto sar3_m, auto pos_lim, auto m);
[[nodiscard]] AlVal xa_air_r5ua_remat_one_blk(auto ks, auto blk, int64_t b, auto remat_m, auto vt, auto taken, auto sm, auto ins_acc);
[[nodiscard]] AlVal xa_air_r5sb_fp_ps(auto ps, auto m);
[[nodiscard]] AlVal xa_air_r5sb_has_fix_p(auto fs);
[[nodiscard]] AlVal xa_air_r5ub_t0_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto m);
[[nodiscard]] AlVal xa_air_r5ub_ops_ok(auto ops, int64_t b, int64_t hbid, auto hnm, int64_t k, auto idom, int64_t nb, auto t0_m);
[[nodiscard]] AlVal xa_air_r5ub_ip_ops(auto ops, int64_t b, int64_t hbid, auto hnm, int64_t k, auto pnm, auto idom, int64_t nb, auto found);
[[nodiscard]] AlVal xa_air_r5ub_iv_is_add(std::vector<AlVal> iv, int64_t i, int64_t n, auto vnm);
[[nodiscard]] AlVal xa_air_r5ub_ops_cnt_p(auto ops, std::vector<AlVal> blks, int64_t nb, auto hnm, int64_t k, auto t0_m);
[[nodiscard]] AlVal xa_air_r5ub_iv_has_ushr(std::vector<AlVal> iv, int64_t i, int64_t n);
[[nodiscard]] AlVal xa_air_r5ub_iu_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto is_h, int64_t vb_i, auto pnm);
[[nodiscard]] AlVal xa_air_r5ub_iu_ops(auto ops, auto hnm, int64_t k, auto pnm);
[[nodiscard]] AlVal xa_air_r5ub_iu_bargs(auto as, int64_t i, int64_t k, auto pnm);
[[nodiscard]] AlVal xa_air_r5ub_find_ps(auto fn, std::vector<AlVal> blks, int64_t b, int64_t nb, auto bnm, auto ps, int64_t k, std::vector<AlVal> iv, auto idom, auto uc_m, auto t0_m);
[[nodiscard]] AlVal xa_air_r5ub_drop_idx(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t drop_i, auto acc);
[[nodiscard]] AlVal xa_air_r5ai_iv_uses(std::vector<AlVal> iv, int64_t i, int64_t n, auto ivnm, auto add_m, auto cmp_m, auto inc_m);
[[nodiscard]] AlVal xa_air_r5ai_ss_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto add_m, auto uc_m, auto sars);
[[nodiscard]] AlVal xa_air_r5ai_ce_ops(auto ops, int64_t b, int64_t hbid, auto hnm, int64_t k, auto idom, int64_t nb, auto inc_m, auto uc_m, auto pre_acc, auto be_incs);
[[nodiscard]] AlVal xa_air_r5ai_rfv_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto vt, auto i32f_m, auto s32_m, auto sx8_m, auto fw_m, auto m);
[[nodiscard]] AlVal xa_air_r5ai_pre_scan(std::vector<AlVal> iv, int64_t i, int64_t n, auto bvb, auto lvb, auto dm, auto lc, auto lm1, auto rm, auto xh, auto ovf_z, auto c_gt, auto c_ge, auto c_nov);
[[nodiscard]] AlVal xa_air_r5ai_pre_conj_ok(auto cond_v, auto st);
[[nodiscard]] AlVal xa_air_r5ai_try_ps(auto fn, std::vector<AlVal> blks, int64_t b, int64_t nb, auto bnm, auto ps, int64_t k, auto bi, auto pc, auto idom, auto it, auto uc_m, auto db_m, auto rfv_m, auto fixv_m);
[[nodiscard]] AlVal xa_air_r5ai_rw_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, int64_t pre_id, auto hnm, int64_t k, auto ivnm, auto in, auto ln, auto pre_is, auto add_m, auto cmp_m, auto inc_m, auto sars, auto acc);
[[nodiscard]] AlVal xa_air_r5ai_crf_ps(auto ps, auto m);
[[nodiscard]] AlVal xa_air_r5scu_mark_vs(auto ks, int64_t b, auto m);
[[nodiscard]] AlVal xa_air_r6vl_sub_ops(auto ops, auto sub_m, auto acc);
[[nodiscard]] AlVal xa_air_r6vl_rw_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto sub_m, auto drop_m, auto acc);
[[nodiscard]] AlVal xa_air_r3lp_nn_targs(auto tas, auto knm, int64_t pi, auto bpr, auto ppr, auto first_br_p, auto vt, auto nn_m, auto cand_b);
[[nodiscard]] AlVal xa_air_r6_r3lp_len_k_ex(auto base, auto fs, auto l1);
[[nodiscard]] AlVal xa_air_r6_r3lp_sole_pred_ult(int64_t b, std::vector<AlVal> blks, auto idom, auto pc, auto def_m, auto vt);
[[nodiscard]] AlVal xa_air_r6_r3lp_add_const_param(auto pn, int64_t pi, auto preds, std::vector<AlVal> blks, auto knm, auto idom, auto pc, auto def_m, auto vt, auto nn_m, auto l1);
[[nodiscard]] AlVal xa_air_r6_r3lp_add_wg_ult(auto a0, auto len_op, auto def_m, auto vt, auto nn_m);
[[nodiscard]] AlVal xa_air_r6_r3lp_add_const_ult(auto ks, auto a0, auto ak, int64_t kv, int64_t ml, auto def_m, auto vt, auto nn_m, auto l1);
[[nodiscard]] AlVal xa_air_r6_r3lp_add_key(auto v, auto def_m);
[[nodiscard]] int64_t xa_air_r6_r3lp_ult_min_len(auto a0, auto def_m, auto vt);

/// Transitive operand lookup in `sub-m` (prevents multi-hop chains to deleted SSA defs).
// local
[[nodiscard]] AlVal xa_air_r5_resolve_sub(auto op, auto sub_m, int64_t fuel) {
  if ((fuel <= int64_t{0}) || (!(al_eq(xa_air_v_op_tag(op), al_sym("var"))))) {
    return op;
  } else {
    const auto v = xa_air_v_op_arg1(op);
    if (al_has(sub_m, v)) {
      return xa_air_r5_resolve_sub(al_get(sub_m, v), sub_m, al_fx_sub(fuel, int64_t{1}));
    } else {
      return op;
    }
  }
}

/// Apply `sub-m` across all instructions and terminators of `blocks`.
[[nodiscard]] AlVal xa_air_r5_sub_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto sub_m, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto iv1 = xa_air_r2rl_sub_insts(xa_air_blk_insts(blk), sub_m);
    const auto tm1 = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return nullptr;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(tm),
          xa_air_opt_subst_ops(xa_air_term_args(tm), sub_m, nullptr),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      }
    }();
    return xa_air_r5_sub_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      sub_m,
      al_cons(xa_air_mk_blk(
        b,
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        iv1,
        tm1,
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ca_i32_op_p(auto o, auto i32v_m) {
  const auto tg = xa_air_v_op_tag(o);
  if (al_eq(tg, al_sym("var"))) {
    return al_has(i32v_m, xa_air_v_op_arg1(o));
  } else if (al_eq(tg, al_sym("imm-i"))) {
    const auto k = xa_air_v_op_arg1(o);
    return al_and(
      xa_air_s3_fixnum_p(k),
      [&]() -> AlVal {
        return ((k >= int64_t{-2147483648}) && (k <= int64_t{2147483647}));
      }
    );
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ca_i32fix_p(auto fs) {
  const auto rg = xa_air_opt_bw_range_fact(fs);
  return al_and(
    xa_air_r5sb_has_fix_p(fs),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(rg)),
        [&]() -> AlVal {
          return al_and(
            xa_air_s3_fixnum_p(al_head(rg)),
            [&]() -> AlVal {
              return al_and(
                xa_air_s3_fixnum_p(al_tail(rg)),
                [&]() -> AlVal {
                  return ((al_head(rg) >= int64_t{-2147483648}) && (al_tail(rg) <= int64_t{2147483647}));
                }
              );
            }
          );
        }
      );
    }
  );
}

// local
[[nodiscard]] AlVal xa_air_r5ca_scan_iv(auto vt, std::vector<AlVal> iv, int64_t i, int64_t n, auto sx_m, auto tr_m, auto ac_m, auto i32v_m, auto vb32_m) {
  if (i >= n) {
    return al_list(sx_m, tr_m, ac_m, i32v_m, vb32_m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if (al_is_null(d)) {
      return xa_air_r5ca_scan_iv(
        vt,
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        sx_m,
        tr_m,
        ac_m,
        i32v_m,
        vb32_m
      );
    } else {
      const auto is_sx = (al_equal(op, "l.sext") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
        al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{1}, as), vt)), "i32"));
      const auto sx1 = al_if(al_truthy(is_sx), [&]() { return al_put(sx_m, d, xa_air_v_op_arg1(al_nth(int64_t{1}, as))); }, [&]() { return sx_m; });
      const auto vb1 = [&]() -> AlVal {
        if (al_equal(op, "l.val.bits") &&
          (xa_list_len(as) == int64_t{1}) &&
          al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
          al_truthy(xa_air_r5ca_i32fix_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_head(as)), vt)))) {
          return al_put(vb32_m, d, true);
        } else {
          return vb32_m;
        }
      }();
      const auto is_i32v = al_or(
        is_sx,
        [&]() -> AlVal {
          return al_or(
            al_and(
              al_equal(op, "l.select"),
              [&]() -> AlVal {
                return al_and(
                  (xa_list_len(as) == int64_t{3}),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_r5ca_i32_op_p(al_nth(int64_t{1}, as), i32v_m),
                      [&]() -> AlVal {
                        return xa_air_r5ca_i32_op_p(al_nth(int64_t{2}, as), i32v_m);
                      }
                    );
                  }
                );
              }
            ),
            [&]() -> AlVal {
              return al_and(
                al_equal(op, "l.sar"),
                [&]() -> AlVal {
                  return al_and(
                    (xa_list_len(as) == int64_t{2}),
                    [&]() -> AlVal {
                      return al_and(
                        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")),
                        [&]() -> AlVal {
                          return al_and(
                            al_or(
                              al_has(vb32_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))),
                              [&]() -> AlVal {
                                return xa_air_r5ca_i32fix_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), vt));
                              }
                            ),
                            [&]() -> AlVal {
                              return (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
                                al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3}));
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
      const auto iv1 = al_if(al_truthy(is_i32v), [&]() { return al_put(i32v_m, d, true); }, [&]() { return i32v_m; });
      const auto tr1 = [&]() -> AlVal {
        if (al_equal(op, "l.trunc") &&
          (xa_list_len(as) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
          al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i32") &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
          al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{1}, as), vt)), "i64")) {
          return al_put(tr_m, d, xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
        } else {
          return tr_m;
        }
      }();
      const auto ac1 = [&]() -> AlVal {
        if (al_equal(op, "l.add") &&
          (xa_list_len(as) == int64_t{2}) &&
          al_equal(al_str(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins)))), "i64")) {
          const auto p0 = al_nth(int64_t{0}, as);
          const auto p1 = al_nth(int64_t{1}, as);
          if (al_eq(xa_air_v_op_tag(p0), al_sym("var")) &&
            al_eq(xa_air_v_op_tag(p1), al_sym("imm-i")) &&
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p1))) &&
            (xa_air_v_op_arg1(p1) >= int64_t{-262144}) &&
            (xa_air_v_op_arg1(p1) <= int64_t{262144})) {
            return al_put(ac_m, d, al_cons(xa_air_v_op_arg1(p0), xa_air_v_op_arg1(p1)));
          } else if (al_eq(xa_air_v_op_tag(p1), al_sym("var")) &&
            al_eq(xa_air_v_op_tag(p0), al_sym("imm-i")) &&
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p0))) &&
            (xa_air_v_op_arg1(p0) >= int64_t{-262144}) &&
            (xa_air_v_op_arg1(p0) <= int64_t{262144})) {
            return al_put(ac_m, d, al_cons(xa_air_v_op_arg1(p1), xa_air_v_op_arg1(p0)));
          } else {
            return ac_m;
          }
        } else {
          return ac_m;
        }
      }();
      return xa_air_r5ca_scan_iv(vt, iv, al_fx_add(i, int64_t{1}), n, sx1, tr1, ac1, iv1, vb1);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ca_scan_rpo(auto rpo, std::vector<AlVal> blocks, auto vt, auto sx_m, auto tr_m, auto ac_m, auto i32v_m, auto vb32_m) {
  if (al_is_null(rpo)) {
    return al_list(sx_m, tr_m, ac_m, i32v_m, vb32_m);
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blocks, al_head(rpo)));
    const auto r = xa_air_r5ca_scan_iv(vt, iv, int64_t{0}, al_len(iv), sx_m, tr_m, ac_m, i32v_m, vb32_m);
    return xa_air_r5ca_scan_rpo(
      al_tail(rpo),
      blocks,
      vt,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r),
      al_nth(int64_t{4}, r)
    );
  }
}

/// Count uses of every SSA var across `blocks`.
[[nodiscard]] AlVal xa_air_r5_uc_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto m1 = xa_air_r5_uc_iv(iv, int64_t{0}, al_len(iv), m);
    const auto m2 = al_if(al_is_null(tm), [&]() { return m1; }, [&]() { return xa_air_r4sc_count_ops(xa_air_term_args(tm), m1); });
    return xa_air_r5_uc_blks(blks, al_fx_add(b, int64_t{1}), nb, m2);
  }
}

// local
[[nodiscard]] AlVal xa_air_r5_uc_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto m) {
  if (i >= n) {
    return m;
  } else {
    return xa_air_r5_uc_iv(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_r4sc_count_ops(xa_air_inst_args(al_vec_ref(iv, i)), m)
    );
  }
}

/// Reverse-unfold `(l.storex ty b s 4 (11+4*C) v)` -> `(l.storex ty b a 4 11 v)` when `a = (l.add s (i C))`
/// dominates and `s` has ONLY 2 uses (`a` and this `l.storex`), killing `s` at `a` so `add $C` runs in-place!
// local
[[nodiscard]] AlVal xa_air_r5ca_addc_by_base(std::vector<AlVal> iv, int64_t i, int64_t n, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if ((!al_is_null(d)) && al_equal(op, "l.add") && (xa_list_len(as) == int64_t{2})) {
      const auto p0 = al_nth(int64_t{0}, as);
      const auto p1 = al_nth(int64_t{1}, as);
      if (al_eq(xa_air_v_op_tag(p0), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(p1), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p1))) &&
        (xa_air_v_op_arg1(p1) > int64_t{0}) &&
        (xa_air_v_op_arg1(p1) <= int64_t{1024})) {
        return xa_air_r5ca_addc_by_base(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          al_put(m, al_cat(xa_air_v_op_arg1(p0), ":", al_str(xa_air_v_op_arg1(p1))), al_cons(d, xa_air_v_op_arg1(p0)))
        );
      } else if (al_eq(xa_air_v_op_tag(p1), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(p0), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p0))) &&
        (xa_air_v_op_arg1(p0) > int64_t{0}) &&
        (xa_air_v_op_arg1(p0) <= int64_t{1024})) {
        return xa_air_r5ca_addc_by_base(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          al_put(m, al_cat(xa_air_v_op_arg1(p1), ":", al_str(xa_air_v_op_arg1(p0))), al_cons(d, xa_air_v_op_arg1(p1)))
        );
      } else {
        return xa_air_r5ca_addc_by_base(iv, al_fx_add(i, int64_t{1}), n, m);
      }
    } else {
      return xa_air_r5ca_addc_by_base(iv, al_fx_add(i, int64_t{1}), n, m);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ca_db_ps(auto ps, int64_t b, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    return xa_air_r5ca_db_ps(al_tail(ps), b, al_put(m, xa_air_v_param_name(al_head(ps)), b));
  }
}

[[nodiscard]] AlVal xa_air_r5ca_def_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto m1 = xa_air_r5ca_db_ps(xa_air_blk_params(blk), b, m);
    return xa_air_r5ca_def_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_r5ca_db_iv(
        xa_air_blk_insts(blk),
        int64_t{0},
        al_len(xa_air_blk_insts(blk)),
        b,
        m1
      )
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ca_db_iv(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto d = xa_air_r4_one_dst(al_vec_ref(iv, i));
    return xa_air_r5ca_db_iv(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      al_if(al_is_null(d), [&]() { return m; }, [&]() { return al_put(m, d, b); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ca_scan_addb(auto rpo, std::vector<AlVal> blks, auto m) {
  if (al_is_null(rpo)) {
    return m;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, al_head(rpo)));
    return xa_air_r5ca_scan_addb(
      al_tail(rpo),
      blks,
      xa_air_r5ca_addc_by_base(iv, int64_t{0}, al_len(iv), m)
    );
  }
}

/// Rewrite block `iv` in RPO:
///  (1) `d = l.trunc i32 (l.sext i64 x32)` -> sub `d -> x32`
///  (2) `d = l.sext i64 (l.trunc i32 (l.sext i64 x32))` -> sub `d -> sext`
///  (3) `l.loadx / l.storex ty b (l.add base c) scale off` -> `base, off + scale*c` ONLY when `uc[idx] == 1`
///  (4) `l.storex i32 b s 4 (11 + 4*c) v` -> `l.storex i32 b a 4 11 v` when dominating `a = (l.add s c)` exists and `uc[s] == 2`!
// local
[[nodiscard]] AlVal xa_air_r5ca_rw_iv(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto idom, int64_t nb, auto sx_m, auto i32v_m, auto tr_m, auto ac_m, auto ab_m, auto db_m, auto uc_m, auto sub_m, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }),
      sub_m,
      chg
    );
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if (al_equal(op, "l.trunc") &&
      (!al_is_null(d)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i32") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_has(sx_m, xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) {
      const auto rep = xa_air_r5_resolve_sub(
        al_list(al_sym("var"), al_get(sx_m, xa_air_v_op_arg1(al_nth(int64_t{1}, as)))),
        sub_m,
        int64_t{16}
      );
      return xa_air_r5ca_rw_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        idom,
        nb,
        sx_m,
        i32v_m,
        tr_m,
        ac_m,
        ab_m,
        db_m,
        uc_m,
        al_put(sub_m, d, rep),
        acc,
        true
      );
    } else if (al_equal(op, "l.sext") &&
      (!al_is_null(d)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_has(tr_m, xa_air_v_op_arg1(al_nth(int64_t{1}, as))) &&
      al_has(i32v_m, al_get(tr_m, xa_air_v_op_arg1(al_nth(int64_t{1}, as))))) {
      const auto rep = xa_air_r5_resolve_sub(
        al_list(al_sym("var"), al_get(tr_m, xa_air_v_op_arg1(al_nth(int64_t{1}, as)))),
        sub_m,
        int64_t{16}
      );
      return xa_air_r5ca_rw_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        idom,
        nb,
        sx_m,
        i32v_m,
        tr_m,
        ac_m,
        ab_m,
        db_m,
        uc_m,
        al_put(sub_m, d, rep),
        acc,
        true
      );
    } else if (al_equal(op, "l.storex") &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      (xa_list_len(as) == int64_t{6}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i32") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var")) &&
      al_equal(al_get(uc_m, xa_air_v_op_arg1(al_nth(int64_t{2}, as))), int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{3}, as)), int64_t{4}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{4}, as)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{4}, as)) > int64_t{11}) &&
      ((al_fx_sub(xa_air_v_op_arg1(al_nth(int64_t{4}, as)), int64_t{11}) & int64_t{3}) == int64_t{0}) &&
      al_truthy([&]() -> AlVal {
        const auto sv = xa_air_v_op_arg1(al_nth(int64_t{2}, as));
        const auto c = al_div(al_fx_sub(xa_air_v_op_arg1(al_nth(int64_t{4}, as)), int64_t{11}), int64_t{4});
        const auto hit = al_get(ab_m, al_cat(sv, ":", al_str(c)));
        return al_and(
          (!al_is_null(hit)),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto adb = al_get(db_m, al_head(hit));
              return al_and(
                (!al_is_null(adb)),
                [&]() -> AlVal {
                  return al_and((!(adb == b)), [&]() -> AlVal { return xa_air_r1_dom_p(adb, b, idom, nb); });
                }
              );
            }();
          }
        );
      }())) {
      const auto sv = xa_air_v_op_arg1(al_nth(int64_t{2}, as));
      const auto c = al_div(al_fx_sub(xa_air_v_op_arg1(al_nth(int64_t{4}, as)), int64_t{11}), int64_t{4});
      const auto anm = al_head(al_get(ab_m, al_cat(sv, ":", al_str(c))));
      const auto ni = xa_air_mk_inst(
        nullptr,
        "l.storex",
        al_list(
          al_nth(int64_t{0}, as),
          al_nth(int64_t{1}, as),
          al_list(al_sym("var"), anm),
          al_nth(int64_t{3}, as),
          al_list(al_sym("imm-i"), int64_t{11}),
          al_nth(int64_t{5}, as)
        ),
        nullptr,
        xa_air_inst_src(ins),
        nullptr
      );
      return xa_air_r5ca_rw_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        idom,
        nb,
        sx_m,
        i32v_m,
        tr_m,
        ac_m,
        ab_m,
        db_m,
        uc_m,
        sub_m,
        al_cons(ni, acc),
        true
      );
    } else if ((al_equal(op, "l.loadx") || al_equal(op, "l.storex")) &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      (xa_list_len(as) >= int64_t{5}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var")) &&
      al_has(ac_m, xa_air_v_op_arg1(al_nth(int64_t{2}, as))) &&
      al_equal(al_get(uc_m, xa_air_v_op_arg1(al_nth(int64_t{2}, as))), int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, as)), al_sym("imm-i")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{3}, as)))) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{4}, as))))) {
      const auto sc = xa_air_v_op_arg1(al_nth(int64_t{3}, as));
      const auto off = xa_air_v_op_arg1(al_nth(int64_t{4}, as));
      const auto pr = al_get(ac_m, xa_air_v_op_arg1(al_nth(int64_t{2}, as)));
      const auto c = al_tail(pr);
      const auto sc_ok = ((sc == int64_t{1}) || (sc == int64_t{2}) || (sc == int64_t{4}) || (sc == int64_t{8}));
      const auto off2 = al_if((al_truthy(sc_ok) && (off >= int64_t{-1048576}) && (off <= int64_t{1048576})), [&]() { return al_fx_add(off, al_fx_mul(sc, c)); }, [&]() { return int64_t{-1}; });
      if (al_truthy(sc_ok) && (off2 >= int64_t{11}) && (off2 <= int64_t{1048576})) {
        const auto as1 = [&]() -> AlVal {
          if (al_equal(op, "l.loadx")) {
            return al_list(
              al_nth(int64_t{0}, as),
              al_nth(int64_t{1}, as),
              al_list(al_sym("var"), al_head(pr)),
              al_nth(int64_t{3}, as),
              al_list(al_sym("imm-i"), off2)
            );
          } else {
            return al_list(
              al_nth(int64_t{0}, as),
              al_nth(int64_t{1}, as),
              al_list(al_sym("var"), al_head(pr)),
              al_nth(int64_t{3}, as),
              al_list(al_sym("imm-i"), off2),
              al_nth(int64_t{5}, as)
            );
          }
        }();
        const auto ni = xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          op,
          as1,
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
        return xa_air_r5ca_rw_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          idom,
          nb,
          sx_m,
          i32v_m,
          tr_m,
          ac_m,
          ab_m,
          db_m,
          uc_m,
          sub_m,
          al_cons(ni, acc),
          true
        );
      } else {
        return xa_air_r5ca_rw_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          idom,
          nb,
          sx_m,
          i32v_m,
          tr_m,
          ac_m,
          ab_m,
          db_m,
          uc_m,
          sub_m,
          al_cons(ins, acc),
          chg
        );
      }
    } else {
      return xa_air_r5ca_rw_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        idom,
        nb,
        sx_m,
        i32v_m,
        tr_m,
        ac_m,
        ab_m,
        db_m,
        uc_m,
        sub_m,
        al_cons(ins, acc),
        chg
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ca_rpo_loop(auto rpo, std::vector<AlVal> blocks, auto idom, int64_t nb, auto sx_m, auto i32v_m, auto tr_m, auto ac_m, auto ab_m, auto db_m, auto uc_m, auto sub_m, auto edits, auto chg) {
  if (al_is_null(rpo)) {
    return al_list(edits, sub_m, chg);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto r = xa_air_r5ca_rw_iv(
      iv,
      int64_t{0},
      al_len(iv),
      b,
      idom,
      nb,
      sx_m,
      i32v_m,
      tr_m,
      ac_m,
      ab_m,
      db_m,
      uc_m,
      sub_m,
      nullptr,
      nullptr
    );
    const auto ed1 = [&]() -> AlVal {
      if (al_truthy(al_nth(int64_t{2}, r))) {
        return al_put(edits, b, xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_nth(int64_t{0}, r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        ));
      } else {
        return edits;
      }
    }();
    return xa_air_r5ca_rpo_loop(
      al_tail(rpo),
      blocks,
      idom,
      nb,
      sx_m,
      i32v_m,
      tr_m,
      ac_m,
      ab_m,
      db_m,
      uc_m,
      al_nth(int64_t{1}, r),
      ed1,
      al_or(chg, [&]() -> AlVal { return al_nth(int64_t{2}, r); })
    );
  }
}

[[nodiscard]] AlVal xa_air_opt_r5_cast_addr_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{1}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto rpo = al_nth(int64_t{1}, pri);
      const auto idom = al_nth(int64_t{2}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return fn;
      } else {
        const auto sc = xa_air_r5ca_scan_rpo(rpo, blks, vt, AlMap{}, AlMap{}, AlMap{}, AlMap{}, AlMap{});
        const auto ab_m = xa_air_r5ca_scan_addb(rpo, blks, AlMap{});
        const auto db_m = xa_air_r5ca_def_blks(blks, int64_t{0}, nb, AlMap{});
        const auto uc_m = xa_air_r5_uc_blks(blks, int64_t{0}, nb, AlMap{});
        const auto rw = xa_air_r5ca_rpo_loop(
          rpo,
          blks,
          idom,
          nb,
          al_nth(int64_t{0}, sc),
          al_nth(int64_t{3}, sc),
          al_nth(int64_t{1}, sc),
          al_nth(int64_t{2}, sc),
          ab_m,
          db_m,
          uc_m,
          AlMap{},
          AlMap{},
          nullptr
        );
        if (!(al_truthy(al_nth(int64_t{2}, rw)))) {
          return fn;
        } else {
          const auto sub_m = al_nth(int64_t{1}, rw);
          if ((al_len(sub_m) > int64_t{0}) && (!(al_truthy(xa_air_r2u_facts_clean_p(fn, blks, sub_m))))) {
            return fn;
          } else {
            const auto b1 = xa_air_r2_apply_edits(blks, int64_t{0}, nb, al_nth(int64_t{0}, rw), nullptr);
            const auto b2 = al_if((al_len(sub_m) == int64_t{0}), [&]() { return b1; }, [&]() { return xa_air_r5_sub_blks(b1, int64_t{0}, nb, sub_m, nullptr); });
            return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, b2));
          }
        }
      }
    }
  }
}

/// True when param `p` carries `(fix)` and `(range lo hi)` with `|lo|, |hi| <= 2^45`.
// local
[[nodiscard]] AlVal xa_air_r5ua_ranged_fix_p(auto p) {
  if ((!(al_equal(al_str(xa_air_v_param_type(p)), "val"))) || (xa_list_len(p) < int64_t{3})) {
    return nullptr;
  } else {
    return xa_air_r5ua_rf_facts(al_nth(int64_t{2}, p), nullptr, nullptr);
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_rf_facts(auto fs, auto hf, auto hr) {
  if (al_is_null(fs)) {
    return al_and(hf, [&]() -> AlVal { return hr; });
  } else if (al_equal(al_str(al_head(fs)), "fix")) {
    return xa_air_r5ua_rf_facts(al_tail(fs), true, hr);
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "range") &&
    (xa_list_len(al_head(fs)) == int64_t{3}) &&
    al_truthy(xa_air_s3_fixnum_p(al_nth(int64_t{1}, al_head(fs)))) &&
    al_truthy(xa_air_s3_fixnum_p(al_nth(int64_t{2}, al_head(fs)))) &&
    (al_nth(int64_t{1}, al_head(fs)) >= int64_t{-35184372088832LL}) &&
    (al_nth(int64_t{2}, al_head(fs)) <= int64_t{35184372088832LL})) {
    return xa_air_r5ua_rf_facts(al_tail(fs), hf, true);
  } else {
    return xa_air_r5ua_rf_facts(al_tail(fs), hf, hr);
  }
}

/// True when block `tbid`'s param `pnm` at index `pidx` is passed ONLY `init-var` or `pnm` itself on every edge into `tbid`!
[[nodiscard]] AlVal xa_air_r5ua_param_alias_of(std::vector<AlVal> blks, int64_t b, int64_t nb, auto tnm, int64_t pidx, auto pnm, auto init_var) {
  if (b >= nb) {
    return true;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blks, b));
    if (al_is_null(tm) ||
      al_truthy(xa_air_r5ua_ops_alias_p(xa_air_term_args(tm), tnm, pidx, pnm, init_var))) {
      return xa_air_r5ua_param_alias_of(blks, al_fx_add(b, int64_t{1}), nb, tnm, pidx, pnm, init_var);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_ops_alias_p(auto ops, auto tnm, int64_t pidx, auto pnm, auto init_var) {
  if (al_is_null(ops)) {
    return true;
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(a)), tnm)) {
      const auto as = xa_air_v_op_arg2(a);
      if ((pidx < xa_list_len(as)) &&
        al_eq(xa_air_v_op_tag(al_nth(pidx, as)), al_sym("var")) &&
        (al_equal(xa_air_v_op_arg1(al_nth(pidx, as)), pnm) ||
          al_equal(xa_air_v_op_arg1(al_nth(pidx, as)), init_var))) {
        return xa_air_r5ua_ops_alias_p(al_tail(ops), tnm, pidx, pnm, init_var);
      } else {
        return nullptr;
      }
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r5ua_ops_alias_p(
        al_cons(al_nth(int64_t{2}, a), al_tail(ops)),
        tnm,
        pidx,
        pnm,
        init_var
      );
    } else {
      return xa_air_r5ua_ops_alias_p(al_tail(ops), tnm, pidx, pnm, init_var);
    }
  }
}

/// Collect map `inv-rf`: `vnm -> entry-param-name` for every loop-invariant ranged-fix entry param AND every
/// loop-header block param proven identical to a loop-invariant ranged-fix entry param!
// local
[[nodiscard]] AlVal xa_air_r5ua_collect_inv(std::vector<AlVal> blks, int64_t nb, auto preds_m, auto it) {
  const auto b0 = al_at_c<0>(blks);
  const auto b0nm = al_str(xa_air_blk_name(b0));
  const auto b0_np = al_is_null(al_get(preds_m, int64_t{0}));
  const auto m0 = xa_air_r5ua_b0_inv(xa_air_blk_params(b0), int64_t{0}, blks, nb, b0nm, b0_np, AlMap{});
  return xa_air_r5ua_lh_inv(blks, int64_t{1}, nb, it, m0);
}

// local
[[nodiscard]] AlVal xa_air_r5ua_b0_inv(auto ps, int64_t idx, std::vector<AlVal> blks, int64_t nb, auto b0nm, auto b0_np, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    const auto p = al_head(ps);
    const auto pnm = xa_air_v_param_name(p);
    const auto m1 = [&]() -> AlVal {
      if (al_truthy(xa_air_r5ua_ranged_fix_p(p)) &&
        (al_truthy(b0_np) ||
          al_truthy(xa_air_r5ua_param_alias_of(blks, int64_t{0}, nb, b0nm, idx, pnm, pnm)))) {
        return al_put(m, pnm, pnm);
      } else {
        return m;
      }
    }();
    return xa_air_r5ua_b0_inv(al_tail(ps), al_fx_add(idx, int64_t{1}), blks, nb, b0nm, b0_np, m1);
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_lh_inv(std::vector<AlVal> blks, int64_t b, int64_t nb, auto it, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto bnm = al_str(xa_air_blk_name(blk));
    if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) || al_has(it, bnm)) {
      return xa_air_r5ua_lh_inv(blks, al_fx_add(b, int64_t{1}), nb, it, m);
    } else {
      return xa_air_r5ua_lh_inv(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        it,
        xa_air_r5ua_lh_ps(xa_air_blk_params(blk), int64_t{0}, blks, nb, bnm, m)
      );
    }
  }
}

/// Check whether block param `pnm` at `pidx` of `bnm` has all incoming args either `pnm` or one `ep` in `m`.
// local
[[nodiscard]] AlVal xa_air_r5ua_find_ep(std::vector<AlVal> blks, int64_t b, int64_t nb, auto bnm, int64_t pidx, auto pnm, auto m, auto found) {
  if (b >= nb) {
    return found;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blks, b));
    if (al_is_null(tm)) {
      return xa_air_r5ua_find_ep(blks, al_fx_add(b, int64_t{1}), nb, bnm, pidx, pnm, m, found);
    } else {
      const auto r = xa_air_r5ua_fep_ops(xa_air_term_args(tm), bnm, pidx, pnm, m, found);
      if (al_eq(r, al_sym("bad"))) {
        return al_sym("bad");
      } else {
        return xa_air_r5ua_find_ep(blks, al_fx_add(b, int64_t{1}), nb, bnm, pidx, pnm, m, r);
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_fep_ops(auto ops, auto bnm, int64_t pidx, auto pnm, auto m, auto found) {
  if (al_is_null(ops)) {
    return found;
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(a)), bnm)) {
      const auto as = xa_air_v_op_arg2(a);
      if ((pidx >= xa_list_len(as)) || (!(al_eq(xa_air_v_op_tag(al_nth(pidx, as)), al_sym("var"))))) {
        return al_sym("bad");
      } else {
        const auto vn = xa_air_v_op_arg1(al_nth(pidx, as));
        if (al_equal(vn, pnm)) {
          return xa_air_r5ua_fep_ops(al_tail(ops), bnm, pidx, pnm, m, found);
        } else if (al_has(m, vn)) {
          const auto ep = al_get(m, vn);
          if (al_is_null(found) || al_equal(found, ep)) {
            return xa_air_r5ua_fep_ops(al_tail(ops), bnm, pidx, pnm, m, ep);
          } else {
            return al_sym("bad");
          }
        } else {
          return al_sym("bad");
        }
      }
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r5ua_fep_ops(
        al_cons(al_nth(int64_t{2}, a), al_tail(ops)),
        bnm,
        pidx,
        pnm,
        m,
        found
      );
    } else {
      return xa_air_r5ua_fep_ops(al_tail(ops), bnm, pidx, pnm, m, found);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_lh_ps(auto ps, int64_t idx, std::vector<AlVal> blks, int64_t nb, auto bnm, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    const auto p = al_head(ps);
    const auto pnm = xa_air_v_param_name(p);
    const auto ep = al_if(al_equal(al_str(xa_air_v_param_type(p)), "val"), [&]() { return xa_air_r5ua_find_ep(blks, int64_t{0}, nb, bnm, idx, pnm, m, nullptr); }, [&]() { return nullptr; });
    const auto m1 = al_if(((!al_is_null(ep)) && (!(al_eq(ep, al_sym("bad"))))), [&]() { return al_put(m, pnm, ep); }, [&]() { return m; });
    return xa_air_r5ua_lh_ps(al_tail(ps), al_fx_add(idx, int64_t{1}), blks, nb, bnm, m1);
  }
}

/// Collect unboxed `i64` block params whose EVERY incoming arg is either `pnm`, `sext(i32)`, `sar (l.val.bits ranged-fix) 3`,
/// or an `i32`-range immediate -> proven signed width `<= 49` (or `<= 32` if `[-2^31, 2^31-1]`)!
// local
[[nodiscard]] AlVal xa_air_r5ua_i32_bparams(std::vector<AlVal> blks, int64_t nb, auto it, auto sw_m) {
  return xa_air_r5ua_ibp_loop(blks, int64_t{1}, nb, it, sw_m);
}

// local
[[nodiscard]] AlVal xa_air_r5ua_ibp_loop(std::vector<AlVal> blks, int64_t b, int64_t nb, auto it, auto sw_m) {
  if (b >= nb) {
    return sw_m;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto bnm = al_str(xa_air_blk_name(blk));
    if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) || al_has(it, bnm)) {
      return xa_air_r5ua_ibp_loop(blks, al_fx_add(b, int64_t{1}), nb, it, sw_m);
    } else {
      return xa_air_r5ua_ibp_loop(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        it,
        xa_air_r5ua_ibp_ps(xa_air_blk_params(blk), int64_t{0}, blks, nb, bnm, sw_m)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_ibp_ps(auto ps, int64_t idx, std::vector<AlVal> blks, int64_t nb, auto bnm, auto sw_m) {
  if (al_is_null(ps)) {
    return sw_m;
  } else {
    const auto p = al_head(ps);
    const auto pnm = xa_air_v_param_name(p);
    const auto w = al_if(al_equal(al_str(xa_air_v_param_type(p)), "i64"), [&]() { return xa_air_r5ua_ibp_width(blks, int64_t{0}, nb, bnm, idx, pnm, sw_m, int64_t{0}); }, [&]() { return int64_t{-1}; });
    const auto sw1 = al_if(((w > int64_t{0}) && (w <= int64_t{36})), [&]() { return al_put(sw_m, pnm, w); }, [&]() { return sw_m; });
    return xa_air_r5ua_ibp_ps(al_tail(ps), al_fx_add(idx, int64_t{1}), blks, nb, bnm, sw1);
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_ibp_width(std::vector<AlVal> blks, int64_t b, int64_t nb, auto bnm, int64_t pidx, auto pnm, auto sw_m, int64_t mx) {
  if ((mx < int64_t{0}) || (b >= nb)) {
    return mx;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blks, b));
    if (al_is_null(tm)) {
      return xa_air_r5ua_ibp_width(blks, al_fx_add(b, int64_t{1}), nb, bnm, pidx, pnm, sw_m, mx);
    } else {
      const auto r = xa_air_r5ua_ibp_ops(xa_air_term_args(tm), bnm, pidx, pnm, sw_m, mx);
      return xa_air_r5ua_ibp_width(blks, al_fx_add(b, int64_t{1}), nb, bnm, pidx, pnm, sw_m, r);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_ibp_ops(auto ops, auto bnm, int64_t pidx, auto pnm, auto sw_m, int64_t mx) {
  if ((mx < int64_t{0}) || al_is_null(ops)) {
    return mx;
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(a)), bnm)) {
      const auto as = xa_air_v_op_arg2(a);
      if (pidx >= xa_list_len(as)) {
        return int64_t{-1};
      } else {
        const auto op = al_nth(pidx, as);
        const auto otg = xa_air_v_op_tag(op);
        const auto w = [&]() -> AlVal {
          if (al_eq(otg, al_sym("var")) && al_equal(xa_air_v_op_arg1(op), pnm)) {
            return int64_t{1};
          } else if (al_eq(otg, al_sym("var"))) {
            const auto vw = al_get(sw_m, xa_air_v_op_arg1(op));
            if (al_is_null(vw)) {
              return int64_t{-1};
            } else {
              return vw;
            }
          } else if (al_eq(otg, al_sym("imm-i"))) {
            const auto v = xa_air_v_op_arg1(op);
            if (al_truthy(xa_air_s3_fixnum_p(v)) &&
              (v >= int64_t{-2147483648}) &&
              (v <= int64_t{2147483647})) {
              return int64_t{32};
            } else {
              return int64_t{-1};
            }
          } else {
            return int64_t{-1};
          }
        }();
        if (w < int64_t{0}) {
          return int64_t{-1};
        } else {
          return xa_air_r5ua_ibp_ops(
            al_tail(ops),
            bnm,
            pidx,
            pnm,
            sw_m,
            al_if((w > mx), [&]() { return w; }, [&]() { return mx; })
          );
        }
      }
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r5ua_ibp_ops(
        al_cons(al_nth(int64_t{2}, a), al_tail(ops)),
        bnm,
        pidx,
        pnm,
        sw_m,
        mx
      );
    } else {
      return xa_air_r5ua_ibp_ops(al_tail(ops), bnm, pidx, pnm, sw_m, mx);
    }
  }
}

/// Check whether an operand `op` has a ZERO-COST / HOISTED untagged representation in `ut-m` (`'imm`, `'shl`, `'vb-inv`, `'bin`)!
// local
[[nodiscard]] AlVal xa_air_r5ua_op_ut(auto op, auto sw_m, auto ut_m) {
  const auto tg = xa_air_v_op_tag(op);
  if (al_eq(tg, al_sym("var"))) {
    const auto v = xa_air_v_op_arg1(op);
    if (al_has(ut_m, v)) {
      return al_cons(al_get(sw_m, v), al_get(ut_m, v));
    } else {
      return nullptr;
    }
  } else if (al_eq(tg, al_sym("imm-i"))) {
    const auto c = xa_air_v_op_arg1(op);
    if (al_truthy(xa_air_s3_fixnum_p(c)) &&
      (c >= int64_t{-1073741824}) &&
      (c <= int64_t{1073741824}) &&
      ((c & int64_t{7}) == int64_t{0})) {
      return al_cons(int64_t{32}, al_list(al_sym("imm"), al_div(c, int64_t{8})));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when param `p` carries `(fix)` and `(range lo hi)` with `-2^31 <= lo <= hi <= 2^31-1`.
// local
[[nodiscard]] AlVal xa_air_r5ua_i32_fix_p(auto p) {
  if ((!(al_equal(al_str(xa_air_v_param_type(p)), "val"))) || (xa_list_len(p) < int64_t{3})) {
    return nullptr;
  } else {
    return xa_air_r5ua_i32f_facts(al_nth(int64_t{2}, p), nullptr, nullptr);
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_i32f_facts(auto fs, auto hf, auto hr) {
  if (al_is_null(fs)) {
    return al_and(hf, [&]() -> AlVal { return hr; });
  } else if (al_equal(al_str(al_head(fs)), "fix")) {
    return xa_air_r5ua_i32f_facts(al_tail(fs), true, hr);
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "range") &&
    (xa_list_len(al_head(fs)) == int64_t{3}) &&
    al_truthy(xa_air_s3_fixnum_p(al_nth(int64_t{1}, al_head(fs)))) &&
    al_truthy(xa_air_s3_fixnum_p(al_nth(int64_t{2}, al_head(fs)))) &&
    (al_nth(int64_t{1}, al_head(fs)) >= int64_t{-2147483648}) &&
    (al_nth(int64_t{2}, al_head(fs)) <= int64_t{2147483647})) {
    return xa_air_r5ua_i32f_facts(al_tail(fs), hf, true);
  } else {
    return xa_air_r5ua_i32f_facts(al_tail(fs), hf, hr);
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_collect_i32f(std::vector<AlVal> blks, int64_t b, int64_t nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    return xa_air_r5ua_collect_i32f(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_r5ua_ci32_ps(xa_air_blk_params(al_vec_ref(blks, b)), m)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_ci32_ps(auto ps, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    const auto p = al_head(ps);
    const auto m1 = al_if(al_truthy(xa_air_r5ua_i32_fix_p(p)), [&]() { return al_put(m, xa_air_v_param_name(p), true); }, [&]() { return m; });
    return xa_air_r5ua_ci32_ps(al_tail(ps), m1);
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_scan_iv(auto vt, std::vector<AlVal> iv, int64_t i, int64_t n, auto inv_rf, auto i32f_m, auto sw_m, auto ut_m) {
  if (i >= n) {
    return al_list(sw_m, ut_m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    const auto is_i64 = ((!al_is_null(d)) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins)))), "i64"));
    if (!al_truthy(is_i64)) {
      return xa_air_r5ua_scan_iv(vt, iv, al_fx_add(i, int64_t{1}), n, inv_rf, i32f_m, sw_m, ut_m);
    } else if (al_equal(op, "l.sext") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
      al_truthy([&]() -> AlVal {
        const auto sty = al_str(xa_air_v_op_type(al_nth(int64_t{1}, as), vt));
        return (al_equal(sty, "i32") || al_equal(sty, "i16") || al_equal(sty, "i8") || al_equal(sty, "b1"));
      }())) {
      return xa_air_r5ua_scan_iv(
        vt,
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        inv_rf,
        i32f_m,
        al_put(sw_m, d, int64_t{32}),
        ut_m
      );
    } else if (al_equal(op, "l.sar") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3}) &&
      al_truthy([&]() -> AlVal {
        const auto w0 = al_get(sw_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
        return ((!al_is_null(w0)) && (w0 > int64_t{3}) && (w0 <= int64_t{39}));
      }())) {
      return xa_air_r5ua_scan_iv(
        vt,
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        inv_rf,
        i32f_m,
        al_put(sw_m, d, al_fx_sub(al_get(sw_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))), int64_t{3})),
        ut_m
      );
    } else if (al_equal(op, "l.val.bits") &&
      (xa_list_len(as) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_has(inv_rf, xa_air_v_op_arg1(al_head(as)))) {
      const auto vn = xa_air_v_op_arg1(al_head(as));
      const auto ep = al_get(inv_rf, vn);
      const auto w = (al_has(i32f_m, vn) ? int64_t{35} : int64_t{49});
      return xa_air_r5ua_scan_iv(
        vt,
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        inv_rf,
        i32f_m,
        al_put(sw_m, d, w),
        al_put(ut_m, d, al_list(al_sym("vb"), ep))
      );
    } else if (al_equal(op, "l.val.bits") &&
      (xa_list_len(as) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_has(i32f_m, xa_air_v_op_arg1(al_head(as)))) {
      return xa_air_r5ua_scan_iv(
        vt,
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        inv_rf,
        i32f_m,
        al_put(sw_m, d, int64_t{35}),
        ut_m
      );
    } else if (al_equal(op, "l.shl") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as))))) {
      const auto x = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto wx = al_get(sw_m, x);
      if ((!al_is_null(wx)) &&
        (wx > int64_t{0}) &&
        (wx <= int64_t{36}) &&
        (k >= int64_t{3}) &&
        (k <= int64_t{16})) {
        return xa_air_r5ua_scan_iv(
          vt,
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          inv_rf,
          i32f_m,
          al_put(sw_m, d, al_fx_add(wx, k)),
          al_put(ut_m, d, al_list(al_sym("shl"), x, k))
        );
      } else {
        return xa_air_r5ua_scan_iv(vt, iv, al_fx_add(i, int64_t{1}), n, inv_rf, i32f_m, sw_m, ut_m);
      }
    } else if ((al_equal(op, "l.add") || al_equal(op, "l.sub")) && (xa_list_len(as) == int64_t{2})) {
      const auto u0 = xa_air_r5ua_op_ut(al_nth(int64_t{0}, as), sw_m, ut_m);
      const auto u1 = xa_air_r5ua_op_ut(al_nth(int64_t{1}, as), sw_m, ut_m);
      if ((!al_is_null(u0)) &&
        (!al_is_null(u1)) &&
        (al_head(u0) <= int64_t{56}) &&
        (al_head(u1) <= int64_t{56})) {
        const auto mx = al_if((al_head(u0) > al_head(u1)), [&]() { return al_head(u0); }, [&]() { return al_head(u1); });
        return xa_air_r5ua_scan_iv(
          vt,
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          inv_rf,
          i32f_m,
          al_put(sw_m, d, al_fx_add(mx, int64_t{1})),
          al_put(ut_m, d, al_list(al_sym("bin"), op, al_tail(u0), al_tail(u1)))
        );
      } else {
        return xa_air_r5ua_scan_iv(vt, iv, al_fx_add(i, int64_t{1}), n, inv_rf, i32f_m, sw_m, ut_m);
      }
    } else {
      return xa_air_r5ua_scan_iv(vt, iv, al_fx_add(i, int64_t{1}), n, inv_rf, i32f_m, sw_m, ut_m);
    }
  }
}

[[nodiscard]] AlVal xa_air_r5ua_scan_rpo(auto rpo, std::vector<AlVal> blocks, auto vt, auto inv_rf, auto i32f_m, auto sw_m, auto ut_m) {
  if (al_is_null(rpo)) {
    return al_list(sw_m, ut_m);
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blocks, al_head(rpo)));
    const auto r = xa_air_r5ua_scan_iv(vt, iv, int64_t{0}, al_len(iv), inv_rf, i32f_m, sw_m, ut_m);
    return xa_air_r5ua_scan_rpo(
      al_tail(rpo),
      blocks,
      vt,
      inv_rf,
      i32f_m,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_emit_leaf(auto node, auto vt, auto taken, auto hoist_m) {
  const auto tg = al_head(node);
  if (al_eq(tg, al_sym("imm"))) {
    return al_list(al_list(al_sym("imm-i"), al_nth(int64_t{1}, node)), nullptr, taken, hoist_m);
  } else if (al_eq(tg, al_sym("shl"))) {
    const auto x = al_nth(int64_t{1}, node);
    const auto k = al_nth(int64_t{2}, node);
    if (k == int64_t{3}) {
      return al_list(al_list(al_sym("var"), x), nullptr, taken, hoist_m);
    } else {
      const auto tn = xa_air_opt_loop_fresh_blk("_r5us_", "", al_len(taken), vt, taken);
      const auto ins = xa_air_mk_inst(
        al_list(al_list(tn, "i64")),
        "l.shl",
        al_list(al_list(al_sym("var"), x), al_list(al_sym("imm-i"), al_fx_sub(k, int64_t{3}))),
        nullptr,
        nullptr,
        nullptr
      );
      return al_list(al_list(al_sym("var"), tn), al_list(ins), al_put(taken, tn, true), hoist_m);
    }
  } else if (al_eq(tg, al_sym("vb"))) {
    const auto ep = al_nth(int64_t{1}, node);
    if (al_has(hoist_m, ep)) {
      return al_list(
        al_list(al_sym("var"), al_nth(int64_t{1}, al_get(hoist_m, ep))),
        nullptr,
        taken,
        hoist_m
      );
    } else {
      const auto hv = xa_air_opt_loop_fresh_blk("_r5hb_", "", al_len(taken), vt, taken);
      const auto tk1 = al_put(taken, hv, true);
      const auto hs = xa_air_opt_loop_fresh_blk("_r5hs_", "", al_len(tk1), vt, tk1);
      const auto tk2 = al_put(tk1, hs, true);
      return al_list(al_list(al_sym("var"), hs), nullptr, tk2, al_put(hoist_m, ep, al_list(hv, hs)));
    }
  } else {
    return nullptr;
  }
}

/// Depth-1 or depth-2 non-recursive untagged expression emitter (handles `base + (x<<k)` AND `(base + (x<<k)) + K8`!).
// local
[[nodiscard]] AlVal xa_air_r5ua_emit_d1(auto node, auto vt, auto taken, auto hoist_m) {
  if (!(al_eq(al_head(node), al_sym("bin")))) {
    return xa_air_r5ua_emit_leaf(node, vt, taken, hoist_m);
  } else {
    const auto r0 = xa_air_r5ua_emit_leaf(al_nth(int64_t{2}, node), vt, taken, hoist_m);
    if (al_is_null(r0)) {
      return nullptr;
    } else {
      const auto r1 = xa_air_r5ua_emit_leaf(
        al_nth(int64_t{3}, node),
        vt,
        al_nth(int64_t{2}, r0),
        al_nth(int64_t{3}, r0)
      );
      if (al_is_null(r1)) {
        return nullptr;
      } else {
        const auto tn = xa_air_opt_loop_fresh_blk(
          "_r5ua_",
          "",
          al_len(al_nth(int64_t{2}, r1)),
          vt,
          al_nth(int64_t{2}, r1)
        );
        const auto ins = xa_air_mk_inst(
          al_list(al_list(tn, "i64")),
          al_nth(int64_t{1}, node),
          al_list(al_nth(int64_t{0}, r0), al_nth(int64_t{0}, r1)),
          nullptr,
          nullptr,
          nullptr
        );
        return al_list(
          al_list(al_sym("var"), tn),
          al_cons(ins, xa_append_fast(al_nth(int64_t{1}, r1), al_nth(int64_t{1}, r0))),
          al_put(al_nth(int64_t{2}, r1), tn, true),
          al_nth(int64_t{3}, r1)
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_emit_sub(auto node, auto vt, auto taken, auto hoist_m) {
  if (!(al_eq(al_head(node), al_sym("bin")))) {
    return xa_air_r5ua_emit_leaf(node, vt, taken, hoist_m);
  } else {
    const auto r0 = xa_air_r5ua_emit_d1(al_nth(int64_t{2}, node), vt, taken, hoist_m);
    if (al_is_null(r0)) {
      return nullptr;
    } else {
      const auto r1 = xa_air_r5ua_emit_d1(
        al_nth(int64_t{3}, node),
        vt,
        al_nth(int64_t{2}, r0),
        al_nth(int64_t{3}, r0)
      );
      if (al_is_null(r1)) {
        return nullptr;
      } else {
        const auto tn = xa_air_opt_loop_fresh_blk(
          "_r5ua_",
          "",
          al_len(al_nth(int64_t{2}, r1)),
          vt,
          al_nth(int64_t{2}, r1)
        );
        const auto ins = xa_air_mk_inst(
          al_list(al_list(tn, "i64")),
          al_nth(int64_t{1}, node),
          al_list(al_nth(int64_t{0}, r0), al_nth(int64_t{0}, r1)),
          nullptr,
          nullptr,
          nullptr
        );
        return al_list(
          al_list(al_sym("var"), tn),
          al_cons(ins, xa_append_fast(al_nth(int64_t{1}, r1), al_nth(int64_t{1}, r0))),
          al_put(al_nth(int64_t{2}, r1), tn, true),
          al_nth(int64_t{3}, r1)
        );
      }
    }
  }
}

/// First pass on `blks`: fold `(l.ge (l.add d (i K)) (i 0))` (`0 <= K <= 1048576`) to TRUE when `d` is proven `sw <= 58`
/// and a dominating single-pred true-edge checked `(l.ult s L)` where `s = (l.sar d 3)` (`0 <= s < L <= 2^58 => d >= 0`)!
// local
[[nodiscard]] AlVal xa_air_r5ua_collect_sar3(std::vector<AlVal> blks, int64_t b, int64_t nb, auto sw_m, auto m) {
  if (b >= nb) {
    return m;
  } else {
    return xa_air_r5ua_collect_sar3(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      sw_m,
      xa_air_r5ua_cs3_iv(
        xa_air_blk_insts(al_vec_ref(blks, b)),
        int64_t{0},
        al_len(xa_air_blk_insts(al_vec_ref(blks, b))),
        sw_m,
        m
      )
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_cs3_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto sw_m, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if ((!al_is_null(d)) &&
      al_equal(op, "l.sar") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3}) &&
      al_truthy([&]() -> AlVal {
        const auto w = al_get(sw_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
        return ((!al_is_null(w)) && (w <= int64_t{58}));
      }())) {
      return xa_air_r5ua_cs3_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        sw_m,
        al_put(m, d, xa_air_v_op_arg1(al_nth(int64_t{0}, as)))
      );
    } else {
      return xa_air_r5ua_cs3_iv(iv, al_fx_add(i, int64_t{1}), n, sw_m, m);
    }
  }
}

/// Collect set of `i64` vars proven to be `0 <= L <= 2^60`: vector lengths `(l.load i64 i32vec 3)` and
/// `(l.select cond (l.sub len K) 0)` ONLY when `cond` is literally `(l.uge len (i K))` for the exact same `(len, K)`!
// local
[[nodiscard]] AlVal xa_air_r5ua_collect_pos_lim(auto fn, auto rpo, std::vector<AlVal> blks, auto iv_set, auto lset) {
  if (al_is_null(rpo)) {
    return lset;
  } else {
    return xa_air_r5ua_collect_pos_lim(
      fn,
      al_tail(rpo),
      blks,
      iv_set,
      xa_air_r5ua_cpl_iv(
        xa_air_blk_insts(al_vec_ref(blks, al_head(rpo))),
        int64_t{0},
        al_len(xa_air_blk_insts(al_vec_ref(blks, al_head(rpo)))),
        iv_set,
        lset,
        AlMap{},
        AlMap{}
      )
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_i32vec_params(auto ps, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    const auto p = al_head(ps);
    const auto pnm = xa_air_v_param_name(p);
    const auto ok = al_and(
      (xa_list_len(p) >= int64_t{3}),
      [&]() -> AlVal {
        return al_head(xa_air_r4_pvec_facts(al_nth(int64_t{2}, p), nullptr, int64_t{-1}));
      }
    );
    return xa_air_r5ua_i32vec_params(
      al_tail(ps),
      al_if(al_truthy(ok), [&]() { return al_put(m, pnm, true); }, [&]() { return m; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_cpl_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto iv_set, auto lset, auto sub_m, auto uge_m) {
  if (i >= n) {
    return lset;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if ((!al_is_null(d)) &&
      al_equal(op, "l.load") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_has(iv_set, xa_air_v_op_arg1(al_nth(int64_t{1}, as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), int64_t{3})) {
      return xa_air_r5ua_cpl_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        iv_set,
        al_put(lset, d, true),
        sub_m,
        uge_m
      );
    } else if ((!al_is_null(d)) &&
      al_equal(op, "l.uge") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_has(lset, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{0}) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{1048576})) {
      return xa_air_r5ua_cpl_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        iv_set,
        lset,
        sub_m,
        al_put(uge_m, d, al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), xa_air_v_op_arg1(al_nth(int64_t{1}, as))))
      );
    } else if ((!al_is_null(d)) &&
      al_equal(op, "l.sub") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_has(lset, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{0}) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{1048576})) {
      return xa_air_r5ua_cpl_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        iv_set,
        lset,
        al_put(sub_m, d, al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), xa_air_v_op_arg1(al_nth(int64_t{1}, as)))),
        uge_m
      );
    } else if ((!al_is_null(d)) &&
      al_equal(op, "l.select") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_has(uge_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_has(sub_m, xa_air_v_op_arg1(al_nth(int64_t{1}, as))) &&
      al_equal(al_get(uge_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))), al_get(sub_m, xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), int64_t{0})) {
      return xa_air_r5ua_cpl_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        iv_set,
        al_put(lset, d, true),
        sub_m,
        uge_m
      );
    } else {
      return xa_air_r5ua_cpl_iv(iv, al_fx_add(i, int64_t{1}), n, iv_set, lset, sub_m, uge_m);
    }
  }
}

/// Collect `c -> d` for `(c = l.ult s L)` where `s = (l.sar d 3)`, `d` has `sw <= 58`, and `0 <= L < 2^63`!
// local
[[nodiscard]] AlVal xa_air_r5ua_collect_ult_d(std::vector<AlVal> blks, int64_t b, int64_t nb, auto sar3_m, auto pos_lim, auto m) {
  if (b >= nb) {
    return m;
  } else {
    return xa_air_r5ua_collect_ult_d(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      sar3_m,
      pos_lim,
      xa_air_r5ua_cud_iv(
        xa_air_blk_insts(al_vec_ref(blks, b)),
        int64_t{0},
        al_len(xa_air_blk_insts(al_vec_ref(blks, b))),
        sar3_m,
        pos_lim,
        m
      )
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_cud_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto sar3_m, auto pos_lim, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if ((!al_is_null(d)) &&
      al_equal(op, "l.ult") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_has(sar3_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
      al_truthy([&]() -> AlVal {
        const auto op1 = al_nth(int64_t{1}, as);
        return al_or(
          (al_eq(xa_air_v_op_tag(op1), al_sym("var")) && al_has(pos_lim, xa_air_v_op_arg1(op1))),
          [&]() -> AlVal {
            return al_and(
              al_eq(xa_air_v_op_tag(op1), al_sym("imm-i")),
              [&]() -> AlVal {
                return al_and(
                  xa_air_s3_fixnum_p(xa_air_v_op_arg1(op1)),
                  [&]() -> AlVal {
                    return (xa_air_v_op_arg1(op1) >= int64_t{0});
                  }
                );
              }
            );
          }
        );
      }())) {
      return xa_air_r5ua_cud_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        sar3_m,
        pos_lim,
        al_put(m, d, al_get(sar3_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))))
      );
    } else {
      return xa_air_r5ua_cud_iv(iv, al_fx_add(i, int64_t{1}), n, sar3_m, pos_lim, m);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_dom_nonneg_p(int64_t b, std::vector<AlVal> blocks, auto idom, auto pc, auto it, auto ult_d, auto dnm, int64_t fuel) {
  if ((b <= int64_t{0}) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto p = al_if(al_is_vec(idom), [&]() { return al_vec_ref(idom, b); }, [&]() { return al_get(idom, b); });
    if (al_is_null(p) || (p < int64_t{0}) || (p == b)) {
      return nullptr;
    } else {
      const auto pblk = al_vec_ref(blocks, p);
      const auto ptm = xa_air_blk_term(pblk);
      const auto bnm = al_str(xa_air_blk_name(al_vec_ref(blocks, b)));
      const auto hit = (al_equal(al_get(pc, b), int64_t{1}) &&
        (!(al_has(it, bnm))) &&
        (!al_is_null(ptm)) &&
        al_equal(al_str(xa_air_term_op(ptm)), "br") &&
        (xa_list_len(xa_air_term_args(ptm)) >= int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_term_args(ptm))), al_sym("var")) &&
        al_equal(al_get(ult_d, xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_term_args(ptm)))), dnm) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_term_args(ptm))), al_sym("blk-ref")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_term_args(ptm)))), bnm) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, xa_air_term_args(ptm))), al_sym("blk-ref")) &&
        (!(al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, xa_air_term_args(ptm)))), bnm))));
      if (al_truthy(hit)) {
        return true;
      } else {
        return xa_air_r5ua_dom_nonneg_p(
          p,
          blocks,
          idom,
          pc,
          it,
          ult_d,
          dnm,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    }
  }
}

/// Fold `(l.ge (l.add d (i K)) (i 0))` (`0 <= K <= 1048576`) when `d` is proven `0 <= d <= 2^58` by dominating `l.ult (d>>3) L`!
// local
[[nodiscard]] AlVal xa_air_r5ua_fold_ge0_iv(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, std::vector<AlVal> blocks, auto idom, auto pc, auto it, auto ult_d, auto add_m, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }), chg);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    const auto add1 = [&]() -> AlVal {
      if ((!al_is_null(d)) &&
        al_equal(op, "l.add") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
        (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{0}) &&
        (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{1048576})) {
        return al_put(add_m, d, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
      } else {
        return add_m;
      }
    }();
    if ((!al_is_null(d)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_equal(op, "l.ge") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{0}) &&
      al_truthy([&]() -> AlVal {
        const auto a0 = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
        const auto bd = al_if(al_has(add1, a0), [&]() { return al_get(add1, a0); }, [&]() { return a0; });
        return xa_air_r5ua_dom_nonneg_p(b, blocks, idom, pc, it, ult_d, bd, int64_t{24});
      }())) {
      const auto ni = xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        "l.eq",
        al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{0})),
        nullptr,
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      return xa_air_r5ua_fold_ge0_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        blocks,
        idom,
        pc,
        it,
        ult_d,
        add1,
        al_cons(ni, acc),
        true
      );
    } else {
      return xa_air_r5ua_fold_ge0_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        blocks,
        idom,
        pc,
        it,
        ult_d,
        add1,
        al_cons(ins, acc),
        chg
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_fold_ge0_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto idom, auto pc, auto it, auto ult_d, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blks; }), chg);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto r = xa_air_r5ua_fold_ge0_iv(
      iv,
      int64_t{0},
      al_len(iv),
      b,
      blks,
      idom,
      pc,
      it,
      ult_d,
      AlMap{},
      nullptr,
      nullptr
    );
    if (al_truthy(al_tail(r))) {
      return xa_air_r5ua_fold_ge0_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        idom,
        pc,
        it,
        ult_d,
        al_cons(xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_head(r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        ), acc),
        true
      );
    } else {
      return xa_air_r5ua_fold_ge0_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        idom,
        pc,
        it,
        ult_d,
        al_cons(blk, acc),
        chg
      );
    }
  }
}

/// Count non-cold uses of every SSA var (and map `d -> s` for `s = l.sar d 3` so cold-block uses of `d` can be
/// rematerialized as `(l.shl s 3)` right inside the cold block, completely killing `d` on the hot path!).
// local
[[nodiscard]] AlVal xa_air_r5ua_hot_uc(std::vector<AlVal> blks, int64_t b, int64_t nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto blk = al_vec_ref(blks, b);
    if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))) {
      return xa_air_r5ua_hot_uc(blks, al_fx_add(b, int64_t{1}), nb, m);
    } else {
      const auto iv = xa_air_blk_insts(blk);
      const auto tm = xa_air_blk_term(blk);
      const auto m1 = xa_air_r5_uc_iv(iv, int64_t{0}, al_len(iv), m);
      const auto m2 = al_if(al_is_null(tm), [&]() { return m1; }, [&]() { return xa_air_r4sc_count_ops(xa_air_term_args(tm), m1); });
      return xa_air_r5ua_hot_uc(blks, al_fx_add(b, int64_t{1}), nb, m2);
    }
  }
}

/// Verify every cold use of `d` lies in a block dominated by `s-blk` (so `(l.shl s 3)` is 100% SSA-valid!).
// local
[[nodiscard]] AlVal xa_air_r5ua_cold_dom_ok(std::vector<AlVal> blks, int64_t b, int64_t nb, int64_t s_blk, auto idom, auto d) {
  if (b >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blks, b);
    if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")) &&
      al_truthy(xa_air_r4jp_uses_in_p(al_list(b), blks, d)) &&
      (!(al_truthy(xa_air_r1_dom_p(s_blk, b, idom, nb))))) {
      return nullptr;
    } else {
      return xa_air_r5ua_cold_dom_ok(blks, al_fx_add(b, int64_t{1}), nb, s_blk, idom, d);
    }
  }
}

/// Rematerialize `d` as `(l.shl s 3)` at top of each cold block that uses `d` (for every `(d -> s)` in `remat-m`)!
// local
[[nodiscard]] AlVal xa_air_r5ua_remat_cold(std::vector<AlVal> blks, int64_t b, int64_t nb, auto remat_m, auto vt, auto taken, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blks, b);
    if (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")))) {
      return xa_air_r5ua_remat_cold(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        remat_m,
        vt,
        taken,
        al_cons(blk, acc)
      );
    } else {
      const auto rr = xa_air_r5ua_remat_one_blk(
        al_map_keys(remat_m),
        blk,
        b,
        remat_m,
        vt,
        taken,
        AlMap{},
        nullptr
      );
      if (al_is_null(al_nth(int64_t{2}, rr))) {
        return xa_air_r5ua_remat_cold(
          blks,
          al_fx_add(b, int64_t{1}),
          nb,
          remat_m,
          vt,
          al_nth(int64_t{0}, rr),
          al_cons(blk, acc)
        );
      } else {
        const auto sm = al_nth(int64_t{1}, rr);
        const auto iv0 = xa_air_blk_insts(blk);
        const auto tm0 = xa_air_blk_term(blk);
        const auto iv1 = xa_air_r2rl_sub_insts(iv0, sm);
        const auto tm1 = [&]() -> AlVal {
          if (al_is_null(tm0)) {
            return nullptr;
          } else {
            return xa_air_mk_term(
              xa_air_term_op(tm0),
              xa_air_opt_subst_ops(xa_air_term_args(tm0), sm, nullptr),
              xa_air_term_src(tm0),
              xa_air_term_attrs(tm0)
            );
          }
        }();
        const auto iv2 = xa_air_list_to_vec(
          xa_append_fast(
            al_reverse(al_nth(int64_t{2}, rr)),
            al_reverse(xa_air_opt_gvn_prefix(iv1, int64_t{0}, al_len(iv1), nullptr))
          )
        );
        const auto nbk = xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          iv2,
          tm1,
          xa_air_blk_attrs(blk)
        );
        return xa_air_r5ua_remat_cold(
          blks,
          al_fx_add(b, int64_t{1}),
          nb,
          remat_m,
          vt,
          al_nth(int64_t{0}, rr),
          al_cons(nbk, acc)
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_remat_one_blk(auto ks, auto blk, int64_t b, auto remat_m, auto vt, auto taken, auto sm, auto ins_acc) {
  if (al_is_null(ks)) {
    return al_list(taken, sm, ins_acc);
  } else {
    const auto d = al_head(ks);
    const auto s = al_get(remat_m, d);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto used = al_or(
      xa_air_r4jp_iv_uses(iv, int64_t{0}, al_len(iv), d),
      [&]() -> AlVal {
        return ((!al_is_null(tm)) && al_has(xa_air_r4_collect_vars_ops(xa_air_term_args(tm), AlMap{}), d));
      }
    );
    if (!al_truthy(used)) {
      return xa_air_r5ua_remat_one_blk(al_tail(ks), blk, b, remat_m, vt, taken, sm, ins_acc);
    } else {
      const auto tn = xa_air_opt_loop_fresh_blk("_r5rm_", "", al_fx_add(b, al_len(taken)), vt, taken);
      const auto sh = xa_air_mk_inst(
        al_list(al_list(tn, "i64")),
        "l.shl",
        al_list(al_list(al_sym("var"), s), al_list(al_sym("imm-i"), int64_t{3})),
        nullptr,
        nullptr,
        nullptr
      );
      return xa_air_r5ua_remat_one_blk(
        al_tail(ks),
        blk,
        b,
        remat_m,
        vt,
        al_put(taken, tn, true),
        al_put(sm, d, al_list(al_sym("var"), tn)),
        al_cons(sh, ins_acc)
      );
    }
  }
}

/// Rewrite `(l.sar x 3)` when `x` is a `'bin` node in `ut-m` AND either `uc[x] == 1` OR `hot-uc[x] == 1` with all cold
/// uses dominated by `b` (rematerializing `x = s << 3` inside cold blocks so `x` dies 100% on the hot path!).
// local
[[nodiscard]] AlVal xa_air_r5ua_rw_iv(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, std::vector<AlVal> blks, int64_t nb, auto idom, auto ut_m, auto uc_m, auto huc_m, auto vt, auto taken, auto hoist_m, auto remat_m, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }),
      taken,
      hoist_m,
      remat_m,
      chg
    );
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    const auto x = [&]() -> AlVal {
      if (al_equal(op, "l.sar") &&
        (!al_is_null(d)) &&
        al_is_null(xa_air_inst_facts(ins)) &&
        al_equal(al_str(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins)))), "i64") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3}) &&
        al_has(ut_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
        al_eq(al_head(al_get(ut_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)))), al_sym("bin"))) {
        return xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      } else {
        return nullptr;
      }
    }();
    const auto all_one = ((!al_is_null(x)) && al_equal(al_get(uc_m, x), int64_t{1}));
    const auto cold_ok = al_and(
      (!al_is_null(x)),
      [&]() -> AlVal {
        return al_and(
          (!al_truthy(all_one)),
          [&]() -> AlVal {
            return al_and(
              (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, b)), "cold")))),
              [&]() -> AlVal {
                return al_and(
                  al_equal(al_get(huc_m, x), int64_t{1}),
                  [&]() -> AlVal {
                    return al_and(
                      (!(al_has(remat_m, x))),
                      [&]() -> AlVal {
                        return xa_air_r5ua_cold_dom_ok(blks, int64_t{0}, nb, b, idom, x);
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
    if (!(al_truthy(all_one) || al_truthy(cold_ok))) {
      return xa_air_r5ua_rw_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        blks,
        nb,
        idom,
        ut_m,
        uc_m,
        huc_m,
        vt,
        taken,
        hoist_m,
        remat_m,
        al_cons(ins, acc),
        chg
      );
    } else {
      const auto node = al_get(ut_m, x);
      const auto r0 = xa_air_r5ua_emit_sub(al_nth(int64_t{2}, node), vt, taken, hoist_m);
      const auto r1 = [&]() -> AlVal {
        if (al_is_null(r0)) {
          return nullptr;
        } else {
          return xa_air_r5ua_emit_sub(
            al_nth(int64_t{3}, node),
            vt,
            al_nth(int64_t{2}, r0),
            al_nth(int64_t{3}, r0)
          );
        }
      }();
      if (al_is_null(r1)) {
        return xa_air_r5ua_rw_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          blks,
          nb,
          idom,
          ut_m,
          uc_m,
          huc_m,
          vt,
          taken,
          hoist_m,
          remat_m,
          al_cons(ins, acc),
          chg
        );
      } else {
        const auto ni = xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          al_nth(int64_t{1}, node),
          al_list(al_nth(int64_t{0}, r0), al_nth(int64_t{0}, r1)),
          nullptr,
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
        const auto a1 = xa_append_fast(al_nth(int64_t{1}, r0), acc);
        const auto a2 = xa_append_fast(al_nth(int64_t{1}, r1), a1);
        const auto rm1 = al_if(al_truthy(cold_ok), [&]() { return al_put(remat_m, x, d); }, [&]() { return remat_m; });
        return xa_air_r5ua_rw_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          blks,
          nb,
          idom,
          ut_m,
          uc_m,
          huc_m,
          vt,
          al_nth(int64_t{2}, r1),
          al_nth(int64_t{3}, r1),
          rm1,
          al_cons(ni, a2),
          true
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_rw_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto idom, auto ut_m, auto uc_m, auto huc_m, auto vt, auto taken, auto hoist_m, auto remat_m, auto acc, auto chg) {
  if (b >= nb) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blks; }),
      hoist_m,
      remat_m,
      chg
    );
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto r = xa_air_r5ua_rw_iv(
      iv,
      int64_t{0},
      al_len(iv),
      b,
      blks,
      nb,
      idom,
      ut_m,
      uc_m,
      huc_m,
      vt,
      taken,
      hoist_m,
      remat_m,
      nullptr,
      nullptr
    );
    if (al_truthy(al_nth(int64_t{4}, r))) {
      return xa_air_r5ua_rw_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        idom,
        ut_m,
        uc_m,
        huc_m,
        vt,
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r),
        al_cons(xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_nth(int64_t{0}, r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        ), acc),
        true
      );
    } else {
      return xa_air_r5ua_rw_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        idom,
        ut_m,
        uc_m,
        huc_m,
        vt,
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r),
        al_cons(blk, acc),
        chg
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_hoist_insts(auto ks, auto hoist_m, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    const auto pnm = al_head(ks);
    const auto pr = al_get(hoist_m, pnm);
    const auto hv = al_nth(int64_t{0}, pr);
    const auto hs = al_nth(int64_t{1}, pr);
    const auto i1 = xa_air_mk_inst(
      al_list(al_list(hv, "i64")),
      "l.val.bits",
      al_list(al_list(al_sym("var"), pnm)),
      nullptr,
      nullptr,
      nullptr
    );
    const auto i2 = xa_air_mk_inst(
      al_list(al_list(hs, "i64")),
      "l.sar",
      al_list(al_list(al_sym("var"), hv), al_list(al_sym("imm-i"), int64_t{3})),
      nullptr,
      nullptr,
      nullptr
    );
    return xa_air_r5ua_hoist_insts(al_tail(ks), hoist_m, al_cons(i2, al_cons(i1, acc)));
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_prefix_end(std::vector<AlVal> iv, int64_t i, int64_t n) {
  if (i >= n) {
    return i;
  } else {
    const auto op = al_str(xa_air_inst_op(al_vec_ref(iv, i)));
    if (al_equal(op, "h.refine") || al_equal(op, "h.arena.enter") || al_equal(op, "h.arena.exit")) {
      return xa_air_r5ua_prefix_end(iv, al_fx_add(i, int64_t{1}), n);
    } else {
      return i;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r8ua_dist_iv(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, int64_t nb, auto idom, auto sd_m, auto off_m, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }), chg);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    const auto ent = [&]() -> AlVal {
      if ((!al_is_null(d)) &&
        al_is_null(xa_air_inst_facts(ins)) &&
        al_equal(op, "l.sar") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_equal(al_str(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins)))), "i64") &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3})) {
        return al_get(off_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
      } else {
        return nullptr;
      }
    }();
    const auto sd = al_if(al_is_null(ent), [&]() { return nullptr; }, [&]() { return al_get(sd_m, al_nth(int64_t{1}, ent)); });
    const auto dom_ok = al_and(
      (!al_is_null(sd)),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto bs = al_nth(int64_t{1}, sd);
          const auto is = al_nth(int64_t{2}, sd);
          if (bs == b) {
            return (is < i);
          } else {
            return xa_air_r1_dom_p(bs, b, idom, nb);
          }
        }();
      }
    );
    if (!al_truthy(dom_ok)) {
      return xa_air_r8ua_dist_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        nb,
        idom,
        sd_m,
        off_m,
        al_cons(ins, acc),
        chg
      );
    } else {
      const auto ni = xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        al_nth(int64_t{0}, ent),
        al_list(
          al_list(al_sym("var"), al_nth(int64_t{0}, sd)),
          al_list(al_sym("imm-i"), al_nth(int64_t{2}, ent))
        ),
        nullptr,
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      return xa_air_r8ua_dist_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        nb,
        idom,
        sd_m,
        off_m,
        al_cons(ni, acc),
        true
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r8ua_dist_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto idom, auto sd_m, auto off_m, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blks; }), chg);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto r = xa_air_r8ua_dist_iv(
      iv,
      int64_t{0},
      al_len(iv),
      b,
      nb,
      idom,
      sd_m,
      off_m,
      nullptr,
      nullptr
    );
    if (al_truthy(al_tail(r))) {
      return xa_air_r8ua_dist_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        idom,
        sd_m,
        off_m,
        al_cons(xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_head(r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        ), acc),
        true
      );
    } else {
      return xa_air_r8ua_dist_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        idom,
        sd_m,
        off_m,
        al_cons(blk, acc),
        chg
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r8ua_dist_pass(auto rpo, std::vector<AlVal> blks, int64_t nb, auto idom, auto vt, auto ut_m) {
  const auto off_m = xa_air_r8ua_scan_off_blks(blks, int64_t{0}, nb, ut_m, AlMap{});
  if (al_len(off_m) == int64_t{0}) {
    return al_cons(blks, nullptr);
  } else {
    const auto sd0 = xa_air_r8ua_scan_sars_rpo(rpo, blks, ut_m, AlMap{});
    const auto cm = xa_air_r8ua_cnt_uses_blks(blks, int64_t{0}, nb, idom, sd0, off_m, AlMap{});
    const auto syn_m = xa_air_r8ua_mk_syn(al_map_keys(cm), cm, sd0, vt, AlMap{}, AlMap{});
    const auto b1 = al_if((al_len(syn_m) == int64_t{0}), [&]() { return blks; }, [&]() { return xa_air_r8ua_ins_syn_blks(blks, int64_t{0}, nb, syn_m, nullptr); });
    const auto sd1 = al_if((al_len(syn_m) == int64_t{0}), [&]() { return sd0; }, [&]() { return xa_air_r8ua_scan_sars_rpo(rpo, b1, ut_m, AlMap{}); });
    if (al_len(sd1) == int64_t{0}) {
      return al_cons(blks, nullptr);
    } else {
      const auto r = xa_air_r8ua_dist_blks(b1, int64_t{0}, nb, idom, sd1, off_m, nullptr, nullptr);
      if (al_truthy(al_tail(r))) {
        return r;
      } else {
        return al_cons(blks, nullptr);
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ua_round(auto fn, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{1}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto preds_m = al_nth(int64_t{0}, pri);
      const auto rpo = al_nth(int64_t{1}, pri);
      const auto idom = al_nth(int64_t{2}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return fn;
      } else {
        const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
        const auto pc = xa_air_opt_l_dp_pred_counts(blks, int64_t{0}, nb, bi, AlMap{});
        const auto inv_rf = xa_air_r5ua_collect_inv(blks, nb, preds_m, it);
        const auto i32f_m = xa_air_r5ua_collect_i32f(blks, int64_t{0}, nb, AlMap{});
        const auto sc0 = xa_air_r5ua_scan_rpo(rpo, blks, vt, inv_rf, i32f_m, AlMap{}, AlMap{});
        const auto sw1 = xa_air_r5ua_i32_bparams(blks, nb, it, al_nth(int64_t{0}, sc0));
        const auto sc1 = xa_air_r5ua_scan_rpo(rpo, blks, vt, inv_rf, i32f_m, sw1, AlMap{});
        const auto iv_set = xa_air_r5ua_i32vec_params(xa_air_fn_params(fn), AlMap{});
        const auto pos_lim = xa_air_r5ua_collect_pos_lim(fn, rpo, blks, iv_set, AlMap{});
        const auto sar3_m = xa_air_r5ua_collect_sar3(blks, int64_t{0}, nb, al_nth(int64_t{0}, sc1), AlMap{});
        const auto ult_d = xa_air_r5ua_collect_ult_d(blks, int64_t{0}, nb, sar3_m, pos_lim, AlMap{});
        const auto gr = xa_air_r5ua_fold_ge0_blks(blks, int64_t{0}, nb, idom, pc, it, ult_d, nullptr, nullptr);
        const auto f_mid = al_if(al_truthy(al_tail(gr)), [&]() { return xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, al_head(gr)))); }, [&]() { return fn; });
        const auto blks1 = al_if(al_truthy(al_tail(gr)), [&]() { return xa_air_fn_blocks(f_mid); }, [&]() { return blks; });
        const auto nb1 = al_len(blks1);
        const auto bi1 = al_if(al_truthy(al_tail(gr)), [&]() { return xa_air_fn_blkidx(f_mid); }, [&]() { return bi; });
        const auto vt1 = al_if(al_truthy(al_tail(gr)), [&]() { return xa_air_fn_valtbl(f_mid); }, [&]() { return vt; });
        const auto pri1 = al_if(al_truthy(al_tail(gr)), [&]() { return xa_air_opt_blks_pri(blks1, bi1); }, [&]() { return pri; });
        const auto preds1 = al_nth(int64_t{0}, pri1);
        const auto rpo1 = al_nth(int64_t{1}, pri1);
        const auto idom1 = al_nth(int64_t{2}, pri1);
        if (!(xa_list_len(rpo1) == nb1)) {
          return f_mid;
        } else {
          const auto sc3 = [&]() -> AlVal {
            if (!al_truthy(al_tail(gr))) {
              return sc1;
            } else {
              const auto it1 = xa_air_dbp_inst_tgts_blks(blks1, int64_t{0}, nb1, AlMap{});
              const auto inv1 = xa_air_r5ua_collect_inv(blks1, nb1, preds1, it1);
              const auto i32f1 = xa_air_r5ua_collect_i32f(blks1, int64_t{0}, nb1, AlMap{});
              const auto sc2 = xa_air_r5ua_scan_rpo(rpo1, blks1, vt1, inv1, i32f1, AlMap{}, AlMap{});
              const auto sw2 = xa_air_r5ua_i32_bparams(blks1, nb1, it1, al_nth(int64_t{0}, sc2));
              return xa_air_r5ua_scan_rpo(rpo1, blks1, vt1, inv1, i32f1, sw2, AlMap{});
            }
          }();
          if (al_len(al_nth(int64_t{1}, sc3)) == int64_t{0}) {
            return f_mid;
          } else {
            const auto dr = xa_air_r8ua_dist_pass(rpo1, blks1, nb1, idom1, vt1, al_nth(int64_t{1}, sc3));
            if (al_truthy(al_tail(dr))) {
              return xa_air_r5ua_round(
                xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(f_mid, al_head(dr)))),
                al_fx_sub(rem, int64_t{1})
              );
            } else {
              const auto uc_m = xa_air_r5_uc_blks(blks1, int64_t{0}, nb1, AlMap{});
              const auto huc_m = xa_air_r5ua_hot_uc(blks1, int64_t{0}, nb1, AlMap{});
              const auto rw = xa_air_r5ua_rw_blks(
                blks1,
                int64_t{0},
                nb1,
                idom1,
                al_nth(int64_t{1}, sc3),
                uc_m,
                huc_m,
                vt1,
                AlMap{},
                AlMap{},
                AlMap{},
                nullptr,
                nullptr
              );
              if (!(al_truthy(al_nth(int64_t{3}, rw)))) {
                return f_mid;
              } else {
                const auto b1 = al_nth(int64_t{0}, rw);
                const auto hm = al_nth(int64_t{1}, rw);
                const auto rm = al_nth(int64_t{2}, rw);
                const auto b1b = al_if((al_len(rm) == int64_t{0}), [&]() { return b1; }, [&]() { return xa_air_r5ua_remat_cold(b1, int64_t{0}, nb1, rm, vt1, AlMap{}, nullptr); });
                const auto b2 = [&]() -> AlVal {
                  if (al_len(hm) == int64_t{0}) {
                    return b1b;
                  } else {
                    const auto e0 = al_at_c<0>(b1b);
                    const auto iv0 = xa_air_blk_insts(e0);
                    const auto n0 = al_len(iv0);
                    const auto pe = xa_air_r5ua_prefix_end(iv0, int64_t{0}, n0);
                    const auto pre = al_reverse(xa_air_opt_gvn_prefix(iv0, int64_t{0}, pe, nullptr));
                    const auto his = xa_air_r5ua_hoist_insts(al_map_keys(hm), hm, nullptr);
                    const auto tail = al_reverse(xa_air_opt_gvn_prefix(iv0, pe, n0, nullptr));
                    const auto iv1 = xa_air_list_to_vec(xa_append_fast(pre, xa_append_fast(his, tail)));
                    const auto ne0 = xa_air_mk_blk(
                      int64_t{0},
                      xa_air_blk_name(e0),
                      xa_air_blk_params(e0),
                      iv1,
                      xa_air_blk_term(e0),
                      xa_air_blk_attrs(e0)
                    );
                    return xa_air_r2_apply_edits(b1b, int64_t{0}, nb1, al_put(AlMap{}, int64_t{0}, ne0), nullptr);
                  }
                }();
                const auto f_next = xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(f_mid, b2)));
                return xa_air_r5ua_round(f_next, al_fx_sub(rem, int64_t{1}));
              }
            }
          }
        }
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r5_untag_affine_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    return xa_air_r5ua_round(fn, int64_t{4});
  }
}

// local
[[nodiscard]] AlVal xa_air_r5rf_match(std::vector<AlVal> blks, int64_t b, int64_t nb, auto bi, auto pc, auto it, auto fn, auto vt) {
  const auto blk = al_vec_ref(blks, b);
  const auto iv = xa_air_blk_insts(blk);
  const auto n = al_len(iv);
  const auto tm = xa_air_blk_term(blk);
  if ((n < int64_t{1}) ||
    al_is_null(tm) ||
    (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
    (!al_is_null(xa_air_term_attrs(tm)))) {
    return nullptr;
  } else {
    const auto ci = al_vec_ref(iv, al_fx_sub(n, int64_t{1}));
    const auto cd = xa_air_r4_one_dst(ci);
    const auto cas = xa_air_inst_args(ci);
    const auto tas = xa_air_term_args(tm);
    if (!((!al_is_null(cd)) &&
      al_is_null(xa_air_inst_facts(ci)) &&
      al_equal(al_str(xa_air_inst_op(ci)), "l.ge") &&
      (xa_list_len(cas) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")) &&
      al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{0}, cas), vt)), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, cas)), int64_t{-2147483648}) &&
      (xa_list_len(tas) >= int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, tas)), cd) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
      al_is_null(xa_air_v_op_arg2(al_nth(int64_t{1}, tas))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")))) {
      return nullptr;
    } else {
      const auto x = xa_air_v_op_arg1(al_nth(int64_t{0}, cas));
      const auto b2id = al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))));
      const auto fail_ref = al_nth(int64_t{2}, tas);
      if (al_is_null(b2id) ||
        (b2id == b) ||
        (b2id == int64_t{0}) ||
        (!(al_equal(al_get(pc, b2id), int64_t{1}))) ||
        al_has(it, al_str(xa_air_blk_name(al_vec_ref(blks, b2id))))) {
        return nullptr;
      } else {
        const auto b2 = al_vec_ref(blks, b2id);
        const auto iv2 = xa_air_blk_insts(b2);
        const auto tm2 = xa_air_blk_term(b2);
        if (al_is_pair(xa_air_blk_params(b2)) ||
          (!(al_len(iv2) == int64_t{1})) ||
          al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b2), "handler")) ||
          al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b2), "loop-header")) ||
          al_is_null(tm2) ||
          (!(al_equal(al_str(xa_air_term_op(tm2)), "br"))) ||
          (!al_is_null(xa_air_term_attrs(tm2)))) {
          return nullptr;
        } else {
          const auto ci2 = al_at_c<0>(iv2);
          const auto cd2 = xa_air_r4_one_dst(ci2);
          const auto cas2 = xa_air_inst_args(ci2);
          const auto tas2 = xa_air_term_args(tm2);
          if ((!al_is_null(cd2)) &&
            al_is_null(xa_air_inst_facts(ci2)) &&
            al_equal(al_str(xa_air_inst_op(ci2)), "l.le") &&
            (xa_list_len(cas2) == int64_t{2}) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas2)), al_sym("var")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, cas2)), x) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas2)), al_sym("imm-i")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, cas2)), int64_t{2147483647}) &&
            (xa_list_len(tas2) >= int64_t{3}) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas2)), al_sym("var")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, tas2)), cd2) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas2)), al_sym("blk-ref")) &&
            al_equal(al_nth(int64_t{2}, tas2), fail_ref) &&
            (!(al_has(xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(al_nth(int64_t{1}, tas2)), AlMap{}), cd2))) &&
            (!(al_has(xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(al_nth(int64_t{2}, tas2)), AlMap{}), cd2))) &&
            (!(al_has(xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(fail_ref), AlMap{}), cd))) &&
            al_truthy(xa_air_r4jt_no_esc(blks, int64_t{0}, nb, b, al_put(AlMap{}, cd, true))) &&
            al_truthy(xa_air_r4jt_no_esc(blks, int64_t{0}, nb, b2id, al_put(AlMap{}, cd2, true))) &&
            al_truthy(xa_air_r2u_facts_clean_p(fn, blks, al_put(al_put(AlMap{}, cd, true), cd2, true)))) {
            return al_list(x, al_nth(int64_t{1}, tas2), fail_ref);
          } else {
            return nullptr;
          }
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5rf_scan(auto fn, std::vector<AlVal> blks, int64_t b, int64_t nb, auto bi, auto pc, auto it, auto vt, auto taken, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blks; }), chg);
  } else {
    const auto hit = xa_air_r5rf_match(blks, b, nb, bi, pc, it, fn, vt);
    if (al_is_null(hit)) {
      return xa_air_r5rf_scan(
        fn,
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        bi,
        pc,
        it,
        vt,
        taken,
        al_cons(al_vec_ref(blks, b), acc),
        chg
      );
    } else {
      const auto blk = al_vec_ref(blks, b);
      const auto iv = xa_air_blk_insts(blk);
      const auto n = al_len(iv);
      const auto x = al_nth(int64_t{0}, hit);
      const auto ok_ref = al_nth(int64_t{1}, hit);
      const auto fail_ref = al_nth(int64_t{2}, hit);
      const auto tn = xa_air_opt_loop_fresh_blk("_r5rt_", "", b, vt, taken);
      const auto tk1 = al_put(taken, tn, true);
      const auto sn = xa_air_opt_loop_fresh_blk("_r5rs_", "", b, vt, tk1);
      const auto tk2 = al_put(tk1, sn, true);
      const auto cn = xa_air_opt_loop_fresh_blk("_r5rc_", "", b, vt, tk2);
      const auto tk3 = al_put(tk2, cn, true);
      const auto pre = al_reverse(xa_air_opt_gvn_prefix(iv, int64_t{0}, al_fx_sub(n, int64_t{1}), nullptr));
      const auto i_tr = xa_air_mk_inst(
        al_list(al_list(tn, "i32")),
        "l.trunc",
        al_list(al_list(al_sym("imm-type"), "i32"), al_list(al_sym("var"), x)),
        nullptr,
        nullptr,
        nullptr
      );
      const auto i_sx = xa_air_mk_inst(
        al_list(al_list(sn, "i64")),
        "l.sext",
        al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), tn)),
        nullptr,
        nullptr,
        nullptr
      );
      const auto i_eq = xa_air_mk_inst(
        al_list(al_list(cn, "b1")),
        "l.eq",
        al_list(al_list(al_sym("var"), sn), al_list(al_sym("var"), x)),
        nullptr,
        nullptr,
        nullptr
      );
      const auto iv1 = xa_air_list_to_vec(xa_append_fast(pre, al_list(i_tr, i_sx, i_eq)));
      const auto tm1 = xa_air_mk_term(
        "br",
        al_list(al_list(al_sym("var"), cn), ok_ref, fail_ref),
        xa_air_term_src(xa_air_blk_term(blk)),
        nullptr
      );
      const auto nbk = xa_air_mk_blk(
        b,
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        iv1,
        tm1,
        xa_air_blk_attrs(blk)
      );
      return xa_air_r5rf_scan(
        fn,
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        bi,
        pc,
        it,
        vt,
        tk3,
        al_cons(nbk, acc),
        true
      );
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r5_i32_range_fuse_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{3}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto pc = xa_air_opt_l_dp_pred_counts(blks, int64_t{0}, nb, bi, AlMap{});
      const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
      const auto r = xa_air_r5rf_scan(fn, blks, int64_t{0}, nb, bi, pc, it, vt, AlMap{}, nullptr, nullptr);
      if (al_truthy(al_tail(r))) {
        return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, al_head(r)));
      } else {
        return fn;
      }
    }
  }
}

/// Scan `blocks` for:
///  - `sh-m`: `s -> M` (`M = 2^k`) for `s = (l.shl x k)` (`1 <= k <= 6`) OR `s = (l.val.bits p)` where `p` has `(fix)` (`M = 8`)!
///  - `ac-m`: `a -> (cons s c)` for `a = (l.add s (i c))` (`s in sh-m`, `0 <= c <= 1048576`)
///  - `ul-m`: `cd -> (list s c L)` for `cd = (l.ult (l.add s c) (i L))`
///  - `ne-m`: `cd -> (cons s K)` for `cd = (l.eq s (i K))` / `(l.ne s (i K))` (`('eq s K)` / `('ne s K)`)
// local
[[nodiscard]] AlVal xa_air_r5sb_fix_params(std::vector<AlVal> blks, int64_t b, int64_t nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    return xa_air_r5sb_fix_params(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_r5sb_fp_ps(xa_air_blk_params(al_vec_ref(blks, b)), m)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5sb_fp_ps(auto ps, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    const auto p = al_head(ps);
    const auto pnm = xa_air_v_param_name(p);
    const auto is_fix = al_and(
      al_equal(al_str(xa_air_v_param_type(p)), "val"),
      [&]() -> AlVal {
        return al_and(
          (xa_list_len(p) >= int64_t{3}),
          [&]() -> AlVal {
            return xa_air_r5sb_has_fix_p(al_nth(int64_t{2}, p));
          }
        );
      }
    );
    return xa_air_r5sb_fp_ps(
      al_tail(ps),
      al_if(al_truthy(is_fix), [&]() { return al_put(m, pnm, true); }, [&]() { return m; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5sb_has_fix_p(auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_equal(al_str(al_head(fs)), "fix")) {
    return true;
  } else {
    return xa_air_r5sb_has_fix_p(al_tail(fs));
  }
}

// local
[[nodiscard]] AlVal xa_air_r5sb_scan_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto fix_m, auto sh_m, auto ac_m, auto ul_m, auto eq_m) {
  if (i >= n) {
    return al_list(sh_m, ac_m, ul_m, eq_m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if (al_is_null(d)) {
      return xa_air_r5sb_scan_iv(iv, al_fx_add(i, int64_t{1}), n, fix_m, sh_m, ac_m, ul_m, eq_m);
    } else if (al_equal(op, "l.val.bits") &&
      (xa_list_len(as) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_has(fix_m, xa_air_v_op_arg1(al_head(as)))) {
      return xa_air_r5sb_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        fix_m,
        al_put(sh_m, d, int64_t{8}),
        ac_m,
        ul_m,
        eq_m
      );
    } else if (al_equal(op, "l.shl") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{1}) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{6})) {
      return xa_air_r5sb_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        fix_m,
        al_put(sh_m, d, al_shl(int64_t{1}, xa_air_v_op_arg1(al_nth(int64_t{1}, as)))),
        ac_m,
        ul_m,
        eq_m
      );
    } else if (al_equal(op, "l.add") && (xa_list_len(as) == int64_t{2})) {
      const auto p0 = al_nth(int64_t{0}, as);
      const auto p1 = al_nth(int64_t{1}, as);
      if (al_eq(xa_air_v_op_tag(p0), al_sym("var")) &&
        al_has(sh_m, xa_air_v_op_arg1(p0)) &&
        al_eq(xa_air_v_op_tag(p1), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p1))) &&
        (xa_air_v_op_arg1(p1) >= int64_t{0}) &&
        (xa_air_v_op_arg1(p1) <= int64_t{1048576})) {
        return xa_air_r5sb_scan_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          fix_m,
          sh_m,
          al_put(ac_m, d, al_cons(xa_air_v_op_arg1(p0), xa_air_v_op_arg1(p1))),
          ul_m,
          eq_m
        );
      } else if (al_eq(xa_air_v_op_tag(p1), al_sym("var")) &&
        al_has(sh_m, xa_air_v_op_arg1(p1)) &&
        al_eq(xa_air_v_op_tag(p0), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p0))) &&
        (xa_air_v_op_arg1(p0) >= int64_t{0}) &&
        (xa_air_v_op_arg1(p0) <= int64_t{1048576})) {
        return xa_air_r5sb_scan_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          fix_m,
          sh_m,
          al_put(ac_m, d, al_cons(xa_air_v_op_arg1(p1), xa_air_v_op_arg1(p0))),
          ul_m,
          eq_m
        );
      } else {
        return xa_air_r5sb_scan_iv(iv, al_fx_add(i, int64_t{1}), n, fix_m, sh_m, ac_m, ul_m, eq_m);
      }
    } else if (al_equal(op, "l.ult") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) > int64_t{0}) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{1048576})) {
      const auto v0 = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto lv = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto pr = al_get(ac_m, v0);
      if ((!al_is_null(pr)) && (al_tail(pr) < lv)) {
        return xa_air_r5sb_scan_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          fix_m,
          sh_m,
          ac_m,
          al_put(ul_m, d, al_list(al_head(pr), al_tail(pr), lv)),
          eq_m
        );
      } else if (al_is_null(pr)) {
        return xa_air_r5sb_scan_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          fix_m,
          sh_m,
          ac_m,
          al_put(ul_m, d, al_list(v0, int64_t{0}, lv)),
          eq_m
        );
      } else {
        return xa_air_r5sb_scan_iv(iv, al_fx_add(i, int64_t{1}), n, fix_m, sh_m, ac_m, ul_m, eq_m);
      }
    } else if ((al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as))))) {
      return xa_air_r5sb_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        fix_m,
        sh_m,
        ac_m,
        ul_m,
        al_put(eq_m, d, al_list(
          al_equal(op, "l.eq"),
          xa_air_v_op_arg1(al_nth(int64_t{0}, as)),
          xa_air_v_op_arg1(al_nth(int64_t{1}, as))
        ))
      );
    } else {
      return xa_air_r5sb_scan_iv(iv, al_fx_add(i, int64_t{1}), n, fix_m, sh_m, ac_m, ul_m, eq_m);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5sb_scan_rpo(auto rpo, std::vector<AlVal> blocks, auto fix_m, auto sh_m, auto ac_m, auto ul_m, auto eq_m) {
  if (al_is_null(rpo)) {
    return al_list(sh_m, ac_m, ul_m, eq_m);
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blocks, al_head(rpo)));
    const auto r = xa_air_r5sb_scan_iv(iv, int64_t{0}, al_len(iv), fix_m, sh_m, ac_m, ul_m, eq_m);
    return xa_air_r5sb_scan_rpo(
      al_tail(rpo),
      blocks,
      fix_m,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5sb_dom_covered_p(int64_t b, std::vector<AlVal> blocks, auto idom, auto pc, auto it, auto ul_m, auto s, int64_t c2, int64_t lv, int64_t m, int64_t fuel) {
  if ((b <= int64_t{0}) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto p = al_if(al_is_vec(idom), [&]() { return al_vec_ref(idom, b); }, [&]() { return al_get(idom, b); });
    if (al_is_null(p) || (p < int64_t{0}) || (p == b)) {
      return nullptr;
    } else {
      const auto pblk = al_vec_ref(blocks, p);
      const auto ptm = xa_air_blk_term(pblk);
      const auto bnm = al_str(xa_air_blk_name(al_vec_ref(blocks, b)));
      const auto hit = al_and(
        al_equal(al_get(pc, b), int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            (!(al_has(it, bnm))),
            [&]() -> AlVal {
              return al_and(
                (!al_is_null(ptm)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_str(xa_air_term_op(ptm)), "br"),
                    [&]() -> AlVal {
                      return al_and(
                        (xa_list_len(xa_air_term_args(ptm)) >= int64_t{3}),
                        [&]() -> AlVal {
                          return al_and(
                            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_term_args(ptm))), al_sym("var")),
                            [&]() -> AlVal {
                              return al_and(
                                al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_term_args(ptm))), al_sym("blk-ref")),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_term_args(ptm)))), bnm),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, xa_air_term_args(ptm))), al_sym("blk-ref")),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (!(al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, xa_air_term_args(ptm)))), bnm))),
                                            [&]() -> AlVal {
                                              return [&]() -> AlVal {
                                                const auto u = al_get(ul_m, xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_term_args(ptm))));
                                                return al_and(
                                                  (!al_is_null(u)),
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      al_equal(al_nth(int64_t{0}, u), s),
                                                      [&]() -> AlVal {
                                                        return [&]() -> AlVal {
                                                          const auto c1 = al_nth(int64_t{1}, u);
                                                          const auto l1 = al_nth(int64_t{2}, u);
                                                          return ((c1 >= int64_t{0}) &&
                                                            (c2 >= int64_t{0}) &&
                                                            (c1 < l1) &&
                                                            (c2 < lv) &&
                                                            (((c1 == int64_t{0}) && (al_fx_add(l1, c2) <= lv)) ||
                                                              ((c1 == c2) && (l1 <= lv)) ||
                                                              ((m > int64_t{0}) &&
                                                                (l1 <= lv) &&
                                                                (c1 <= c2) &&
                                                                (al_div(al_fx_sub(al_fx_sub(l1, int64_t{1}), c1), m) <= al_div(al_fx_sub(al_fx_sub(lv, int64_t{1}), c2), m))) ||
                                                              ((m > int64_t{0}) && (l1 <= lv) && (c2 <= c1) && (al_div(c2, m) == al_div(c1, m)))));
                                                        }();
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
                    }
                  );
                }
              );
            }
          );
        }
      );
      if (al_truthy(hit)) {
        return true;
      } else {
        return xa_air_r5sb_dom_covered_p(
          p,
          blocks,
          idom,
          pc,
          it,
          ul_m,
          s,
          c2,
          lv,
          m,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    }
  }
}

/// True when a dominating single-pred branch proves `s != kval`!
// local
[[nodiscard]] AlVal xa_air_r5sb_dom_ne_p(int64_t b, std::vector<AlVal> blocks, auto idom, auto pc, auto it, auto eq_m, auto s, int64_t kval, int64_t fuel) {
  if ((b <= int64_t{0}) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto p = al_if(al_is_vec(idom), [&]() { return al_vec_ref(idom, b); }, [&]() { return al_get(idom, b); });
    if (al_is_null(p) || (p < int64_t{0}) || (p == b)) {
      return nullptr;
    } else {
      const auto pblk = al_vec_ref(blocks, p);
      const auto ptm = xa_air_blk_term(pblk);
      const auto bnm = al_str(xa_air_blk_name(al_vec_ref(blocks, b)));
      const auto hit = al_and(
        al_equal(al_get(pc, b), int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            (!(al_has(it, bnm))),
            [&]() -> AlVal {
              return al_and(
                (!al_is_null(ptm)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_str(xa_air_term_op(ptm)), "br"),
                    [&]() -> AlVal {
                      return al_and(
                        (xa_list_len(xa_air_term_args(ptm)) >= int64_t{3}),
                        [&]() -> AlVal {
                          return al_and(
                            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_term_args(ptm))), al_sym("var")),
                            [&]() -> AlVal {
                              return al_and(
                                al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_term_args(ptm))), al_sym("blk-ref")),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, xa_air_term_args(ptm))), al_sym("blk-ref")),
                                    [&]() -> AlVal {
                                      return [&]() -> AlVal {
                                        const auto t_nm = al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_term_args(ptm))));
                                        const auto f_nm = al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, xa_air_term_args(ptm))));
                                        const auto is_t = (al_equal(t_nm, bnm) && (!(al_equal(f_nm, bnm))));
                                        const auto is_f = (al_equal(f_nm, bnm) && (!(al_equal(t_nm, bnm))));
                                        const auto eqi = al_get(eq_m, xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_term_args(ptm))));
                                        return al_and(
                                          (!al_is_null(eqi)),
                                          [&]() -> AlVal {
                                            return al_and(
                                              al_equal(al_nth(int64_t{1}, eqi), s),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  al_equal(al_nth(int64_t{2}, eqi), kval),
                                                  [&]() -> AlVal {
                                                    return al_or(
                                                      al_and(al_nth(int64_t{0}, eqi), [&]() -> AlVal { return is_f; }),
                                                      [&]() -> AlVal {
                                                        return al_and((!(al_truthy(al_nth(int64_t{0}, eqi)))), [&]() -> AlVal { return is_t; });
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
            }
          );
        }
      );
      if (al_truthy(hit)) {
        return true;
      } else {
        return xa_air_r5sb_dom_ne_p(
          p,
          blocks,
          idom,
          pc,
          it,
          eq_m,
          s,
          kval,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    }
  }
}

/// Rewrite `(l.ult (l.add s c) (i L))`:
///   (R5-5) dominated same-bucket stride BCE -> `(l.eq (i 0) (i 0))` (TRUE)
///   (R5-6) `0 < c <= M` and (`c < M` or `s != -M` dominates) -> `(l.ult s (i (L - c)))` (drops `lea c(s)`!)
// local
[[nodiscard]] AlVal xa_air_r5sb_rw_iv(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, std::vector<AlVal> blocks, auto idom, auto pc, auto it, auto sh_m, auto ul_m, auto eq_m, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }), chg);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d = xa_air_r4_one_dst(ins);
    const auto u = al_if(al_is_null(d), [&]() { return nullptr; }, [&]() { return al_get(ul_m, d); });
    if (al_is_null(u) || (!al_is_null(xa_air_inst_facts(ins)))) {
      return xa_air_r5sb_rw_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        blocks,
        idom,
        pc,
        it,
        sh_m,
        ul_m,
        eq_m,
        al_cons(ins, acc),
        chg
      );
    } else {
      const auto s = al_nth(int64_t{0}, u);
      const auto c = al_nth(int64_t{1}, u);
      const auto lv = al_nth(int64_t{2}, u);
      const auto m0 = al_get(sh_m, s);
      const auto m = al_if(al_is_null(m0), [&]() { return int64_t{0}; }, [&]() { return m0; });
      if (al_truthy(xa_air_r5sb_dom_covered_p(b, blocks, idom, pc, it, ul_m, s, c, lv, m, int64_t{48}))) {
        const auto ni = xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          "l.eq",
          al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{0})),
          nullptr,
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
        return xa_air_r5sb_rw_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          blocks,
          idom,
          pc,
          it,
          sh_m,
          ul_m,
          eq_m,
          al_cons(ni, acc),
          true
        );
      } else if ((m > int64_t{0}) &&
        (c > int64_t{0}) &&
        (c <= m) &&
        (c < lv) &&
        ((c < m) ||
          al_truthy(xa_air_r5sb_dom_ne_p(
            b,
            blocks,
            idom,
            pc,
            it,
            eq_m,
            s,
            al_fx_sub(int64_t{0}, m),
            int64_t{24}
          )))) {
        const auto ni = xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          "l.ult",
          al_list(al_list(al_sym("var"), s), al_list(al_sym("imm-i"), al_fx_sub(lv, c))),
          nullptr,
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
        return xa_air_r5sb_rw_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          blocks,
          idom,
          pc,
          it,
          sh_m,
          ul_m,
          eq_m,
          al_cons(ni, acc),
          true
        );
      } else {
        return xa_air_r5sb_rw_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          blocks,
          idom,
          pc,
          it,
          sh_m,
          ul_m,
          eq_m,
          al_cons(ins, acc),
          chg
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5sb_rw_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto idom, auto pc, auto it, auto sh_m, auto ul_m, auto eq_m, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blks; }), chg);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto r = xa_air_r5sb_rw_iv(
      iv,
      int64_t{0},
      al_len(iv),
      b,
      blks,
      idom,
      pc,
      it,
      sh_m,
      ul_m,
      eq_m,
      nullptr,
      nullptr
    );
    if (al_truthy(al_tail(r))) {
      return xa_air_r5sb_rw_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        idom,
        pc,
        it,
        sh_m,
        ul_m,
        eq_m,
        al_cons(xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_head(r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        ), acc),
        true
      );
    } else {
      return xa_air_r5sb_rw_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        idom,
        pc,
        it,
        sh_m,
        ul_m,
        eq_m,
        al_cons(blk, acc),
        chg
      );
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r5_stride_bce_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{3}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto rpo = al_nth(int64_t{1}, pri);
      const auto idom = al_nth(int64_t{2}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return fn;
      } else {
        const auto pc = xa_air_opt_l_dp_pred_counts(blks, int64_t{0}, nb, bi, AlMap{});
        const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
        const auto fix_m = xa_air_r5sb_fix_params(blks, int64_t{0}, nb, AlMap{});
        const auto sc = xa_air_r5sb_scan_rpo(rpo, blks, fix_m, AlMap{}, AlMap{}, AlMap{}, AlMap{});
        const auto r = xa_air_r5sb_rw_blks(
          blks,
          int64_t{0},
          nb,
          idom,
          pc,
          it,
          al_nth(int64_t{0}, sc),
          al_nth(int64_t{2}, sc),
          al_nth(int64_t{3}, sc),
          nullptr,
          nullptr
        );
        if (al_truthy(al_tail(r))) {
          return xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, al_head(r))));
        } else {
          return fn;
        }
      }
    }
  }
}

/// Collect `v -> w` for every `v = (l.fix.word w)` carrying `(attr tag0 t)` (where `l.val.bits(v) == w` identically!).
// local
[[nodiscard]] AlVal xa_air_r5ub_tag0_fws(std::vector<AlVal> blks, int64_t b, int64_t nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    return xa_air_r5ub_tag0_fws(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_r5ub_t0_iv(
        xa_air_blk_insts(al_vec_ref(blks, b)),
        int64_t{0},
        al_len(xa_air_blk_insts(al_vec_ref(blks, b))),
        m
      )
    );
  }
}

/// Verify `(attr tag0 t)` explicitly (reject `(attr tag0 nil)`!).
// local
[[nodiscard]] AlVal xa_air_r5ub_tag0_true_p(auto attrs) {
  if (al_is_null(attrs)) {
    return nullptr;
  } else if (al_is_pair(al_head(attrs)) &&
    al_equal(al_str(al_head(al_head(attrs))), "tag0") &&
    al_is_pair(al_tail(al_head(attrs))) &&
    al_eq(al_head(al_tail(al_head(attrs))), true)) {
    return true;
  } else {
    return xa_air_r5ub_tag0_true_p(al_tail(attrs));
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ub_t0_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d = xa_air_r4_one_dst(ins);
    const auto as = xa_air_inst_args(ins);
    if ((!al_is_null(d)) &&
      al_equal(al_str(xa_air_inst_op(ins)), "l.fix.word") &&
      (xa_list_len(as) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_truthy(xa_air_r5ub_tag0_true_p(xa_air_inst_attrs(ins)))) {
      return xa_air_r5ub_t0_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(m, d, xa_air_v_op_arg1(al_head(as)))
      );
    } else {
      return xa_air_r5ub_t0_iv(iv, al_fx_add(i, int64_t{1}), n, m);
    }
  }
}

/// Check every edge targeting `hnm` at param index `k`: every arg must be a `var`; backedges (dominated by `hbid`)
/// MUST pass a `tag0` `l.fix.word` var (so zero `l.val.bits` is ever inserted inside the loop!).
// local
[[nodiscard]] AlVal xa_air_r5ub_edges_ok(std::vector<AlVal> blks, int64_t b, int64_t nb, int64_t hbid, auto hnm, int64_t k, auto idom, auto t0_m) {
  if (b >= nb) {
    return true;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blks, b));
    if (al_is_null(tm) ||
      al_truthy(xa_air_r5ub_ops_ok(xa_air_term_args(tm), b, hbid, hnm, k, idom, nb, t0_m))) {
      return xa_air_r5ub_edges_ok(blks, al_fx_add(b, int64_t{1}), nb, hbid, hnm, k, idom, t0_m);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ub_ops_ok(auto ops, int64_t b, int64_t hbid, auto hnm, int64_t k, auto idom, int64_t nb, auto t0_m) {
  if (al_is_null(ops)) {
    return true;
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(a)), hnm)) {
      const auto as = xa_air_v_op_arg2(a);
      if ((k >= xa_list_len(as)) || (!(al_eq(xa_air_v_op_tag(al_nth(k, as)), al_sym("var"))))) {
        return nullptr;
      } else {
        const auto vn = xa_air_v_op_arg1(al_nth(k, as));
        if (al_truthy(xa_air_r1_dom_p(hbid, b, idom, nb)) && (!(al_has(t0_m, vn)))) {
          return nullptr;
        } else {
          return xa_air_r5ub_ops_ok(al_tail(ops), b, hbid, hnm, k, idom, nb, t0_m);
        }
      }
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return nullptr;
    } else {
      return xa_air_r5ub_ops_ok(al_tail(ops), b, hbid, hnm, k, idom, nb, t0_m);
    }
  }
}

/// Find `(list vb-idx vb-nm)` if `iv` of `H` contains `vb = (l.val.bits pnm)` with `null facts/attrs`, else nil.
// local
[[nodiscard]] AlVal xa_air_r5ub_find_vb(std::vector<AlVal> iv, int64_t i, int64_t n, auto pnm) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d = xa_air_r4_one_dst(ins);
    const auto as = xa_air_inst_args(ins);
    if ((!al_is_null(d)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      al_equal(al_str(xa_air_inst_op(ins)), "l.val.bits") &&
      (xa_list_len(as) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_head(as)), pnm)) {
      return al_list(i, d);
    } else {
      return xa_air_r5ub_find_vb(iv, al_fx_add(i, int64_t{1}), n, pnm);
    }
  }
}

/// Check if `hbid`'s `k`-th param `pnm` is loop-invariant: every backedge passes `pnm` itself, and a single non-backedge
/// preheader `pre-id` passes a `var` `init-var` (so `pnm` can be dropped from `H` and `vbnm = (l.val.bits init-var)`
/// hoisted directly into `pre-id`, eliminating loop-header parallel copies and exposing `vbnm` to `R5-8B`!).
// local
[[nodiscard]] AlVal xa_air_r5ub_inv_pre(std::vector<AlVal> blks, int64_t b, int64_t nb, int64_t hbid, auto hnm, int64_t k, auto pnm, auto idom, auto found) {
  if (b >= nb) {
    return found;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blks, b));
    if (al_is_null(tm)) {
      return xa_air_r5ub_inv_pre(blks, al_fx_add(b, int64_t{1}), nb, hbid, hnm, k, pnm, idom, found);
    } else {
      const auto r = xa_air_r5ub_ip_ops(xa_air_term_args(tm), b, hbid, hnm, k, pnm, idom, nb, found);
      if (al_eq(r, al_sym("bad"))) {
        return al_sym("bad");
      } else {
        return xa_air_r5ub_inv_pre(blks, al_fx_add(b, int64_t{1}), nb, hbid, hnm, k, pnm, idom, r);
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ub_ip_ops(auto ops, int64_t b, int64_t hbid, auto hnm, int64_t k, auto pnm, auto idom, int64_t nb, auto found) {
  if (al_is_null(ops)) {
    return found;
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(a)), hnm)) {
      const auto as = xa_air_v_op_arg2(a);
      if ((k >= xa_list_len(as)) || (!(al_eq(xa_air_v_op_tag(al_nth(k, as)), al_sym("var"))))) {
        return al_sym("bad");
      } else {
        const auto vn = xa_air_v_op_arg1(al_nth(k, as));
        if (al_truthy(xa_air_r1_dom_p(hbid, b, idom, nb))) {
          if (al_equal(vn, pnm)) {
            return xa_air_r5ub_ip_ops(al_tail(ops), b, hbid, hnm, k, pnm, idom, nb, found);
          } else {
            return al_sym("bad");
          }
        } else if (!al_is_null(found)) {
          return al_sym("bad");
        } else {
          return xa_air_r5ub_ip_ops(al_tail(ops), b, hbid, hnm, k, pnm, idom, nb, al_cons(b, vn));
        }
      }
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return al_sym("bad");
    } else {
      return xa_air_r5ub_ip_ops(al_tail(ops), b, hbid, hnm, k, pnm, idom, nb, found);
    }
  }
}

/// Drop `k`-th arg on every `blk-ref` targeting `hnm`.
// local
[[nodiscard]] AlVal xa_air_r5ub_drop_k_ops(auto ops, auto hnm, int64_t k, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(a)), hnm)) {
      return xa_air_r5ub_drop_k_ops(
        al_tail(ops),
        hnm,
        k,
        al_cons(al_list(
          al_sym("blk-ref"),
          hnm,
          xa_air_r4d2_drop_nth(xa_air_v_op_arg2(a), k, int64_t{0}, nullptr)
        ), acc)
      );
    } else {
      return xa_air_r5ub_drop_k_ops(al_tail(ops), hnm, k, al_cons(a, acc));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ub_hoist_inv_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, int64_t hbid, auto hnm, int64_t k, int64_t vb_i, int64_t pre_id, auto pre_ins, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv0 = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto iv1 = [&]() -> AlVal {
      if (b == hbid) {
        return xa_air_r5ub_drop_idx(iv0, int64_t{0}, al_len(iv0), vb_i, nullptr);
      } else if (b == pre_id) {
        return xa_air_list_to_vec(
          xa_append_fast(
            al_reverse(xa_air_opt_gvn_prefix(iv0, int64_t{0}, al_len(iv0), nullptr)),
            al_list(pre_ins)
          )
        );
      } else {
        return iv0;
      }
    }();
    const auto ps1 = al_if((b == hbid), [&]() { return xa_air_r4d2_drop_nth(xa_air_blk_params(blk), k, int64_t{0}, nullptr); }, [&]() { return xa_air_blk_params(blk); });
    const auto tm1 = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return nullptr;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(tm),
          xa_air_r5ub_drop_k_ops(xa_air_term_args(tm), hnm, k, nullptr),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      }
    }();
    return xa_air_r5ub_hoist_inv_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      hbid,
      hnm,
      k,
      vb_i,
      pre_id,
      pre_ins,
      al_cons(xa_air_mk_blk(b, xa_air_blk_name(blk), ps1, iv1, tm1, xa_air_blk_attrs(blk)), acc)
    );
  }
}

/// Find a qualifying `(list hbid k pnm vb-idx vb-nm inv-pre-or-nil)` on a loop-header block!
/// Matches BOTH:
///  (a) loop-invariant `val` param (`hbid > 0`, `pre-id` dominates `hbid`, `pnm` passed unchanged on all backedges -> hoisted!), AND
///  (b) `tag0` `l.fix.word` loop-varying `val` param (unboxed in-place to `i64`!).
// local
[[nodiscard]] AlVal xa_air_r5ub_find(auto fn, std::vector<AlVal> blks, int64_t b, int64_t nb, auto idom, auto it, auto uc_m, auto t0_m) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto at = xa_air_blk_attrs(blk);
    const auto bnm = al_str(xa_air_blk_name(blk));
    if (((b == int64_t{0}) && al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "raw-mv"))) ||
      (!(al_truthy(xa_air_v_has_attr_p(at, "loop-header")))) ||
      al_truthy(xa_air_v_has_attr_p(at, "handler")) ||
      al_has(it, bnm)) {
      return xa_air_r5ub_find(fn, blks, al_fx_add(b, int64_t{1}), nb, idom, it, uc_m, t0_m);
    } else {
      const auto hit = xa_air_r5ub_find_ps(
        fn,
        blks,
        b,
        nb,
        bnm,
        xa_air_blk_params(blk),
        int64_t{0},
        xa_air_blk_insts(blk),
        idom,
        uc_m,
        t0_m
      );
      if (!al_is_null(hit)) {
        return hit;
      } else {
        return xa_air_r5ub_find(fn, blks, al_fx_add(b, int64_t{1}), nb, idom, it, uc_m, t0_m);
      }
    }
  }
}

/// True when any backedge to `hnm` at param `k` passes a `l.fix.word` wrapping `(l.add ...)` (counting IV at `b0`
/// belongs to x86-64's AVX2 u64 loop vectorizer, so `R5-8A` leaves `b0` counting IVs intact while unboxing pointer/list IVs!).
// local
[[nodiscard]] AlVal xa_air_r5ub_is_add_var_p(std::vector<AlVal> blks, int64_t b, int64_t nb, auto vnm) {
  if (b >= nb) {
    return nullptr;
  } else if (al_truthy(xa_air_r5ub_iv_is_add(
    xa_air_blk_insts(al_vec_ref(blks, b)),
    int64_t{0},
    al_len(xa_air_blk_insts(al_vec_ref(blks, b))),
    vnm
  ))) {
    return true;
  } else {
    return xa_air_r5ub_is_add_var_p(blks, al_fx_add(b, int64_t{1}), nb, vnm);
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ub_iv_is_add(std::vector<AlVal> iv, int64_t i, int64_t n, auto vnm) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d = xa_air_r4_one_dst(ins);
    if (al_equal(d, vnm) &&
      (al_equal(al_str(xa_air_inst_op(ins)), "l.add") ||
        al_equal(al_str(xa_air_inst_op(ins)), "l.sub"))) {
      return true;
    } else {
      return xa_air_r5ub_iv_is_add(iv, al_fx_add(i, int64_t{1}), n, vnm);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ub_b0_counting_p(std::vector<AlVal> blks, int64_t b, int64_t nb, auto hnm, int64_t k, auto t0_m) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blks, b));
    if ((!al_is_null(tm)) &&
      al_truthy(xa_air_r5ub_ops_cnt_p(xa_air_term_args(tm), blks, nb, hnm, k, t0_m))) {
      return true;
    } else {
      return xa_air_r5ub_b0_counting_p(blks, al_fx_add(b, int64_t{1}), nb, hnm, k, t0_m);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ub_ops_cnt_p(auto ops, std::vector<AlVal> blks, int64_t nb, auto hnm, int64_t k, auto t0_m) {
  if (al_is_null(ops)) {
    return nullptr;
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(a)), hnm)) {
      const auto as = xa_air_v_op_arg2(a);
      const auto vn = xa_air_v_op_arg1(al_nth(k, as));
      if (al_has(t0_m, vn) &&
        al_truthy(xa_air_r5ub_is_add_var_p(blks, int64_t{0}, nb, al_get(t0_m, vn)))) {
        return true;
      } else {
        return xa_air_r5ub_ops_cnt_p(al_tail(ops), blks, nb, hnm, k, t0_m);
      }
    } else {
      return xa_air_r5ub_ops_cnt_p(al_tail(ops), blks, nb, hnm, k, t0_m);
    }
  }
}

/// True when `fn` contains `l.shr` (unsigned 64-bit shift used by x86-64 AVX2 u64 loop vectorizer Mode 1/2,
/// which expects its counting `val (fix)` IV at `+8` to stay intact for `add $0xc0, jo` lowering).
// local
[[nodiscard]] AlVal xa_air_r5ub_has_ushr_p(std::vector<AlVal> blks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, b));
    if (al_truthy(xa_air_r5ub_iv_has_ushr(iv, int64_t{0}, al_len(iv)))) {
      return true;
    } else {
      return xa_air_r5ub_has_ushr_p(blks, al_fx_add(b, int64_t{1}), nb);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ub_iv_has_ushr(std::vector<AlVal> iv, int64_t i, int64_t n) {
  if (i >= n) {
    return nullptr;
  } else if (al_equal(al_str(xa_air_inst_op(al_vec_ref(iv, i))), "l.shr")) {
    return true;
  } else {
    return xa_air_r5ub_iv_has_ushr(iv, al_fx_add(i, int64_t{1}), n);
  }
}

/// Verify EVERY use of `pnm` across ALL instructions & terminators in `blks` is ONLY:
///  (1) instruction `vb-i` in `hbid` (`vb = (l.val.bits pnm)`), OR
///  (2) arg index `k` of a `(blk-ref hnm ...)` targeting `hnm` (never any other inst, arg index, or non-`hnm` target!).
// local
[[nodiscard]] AlVal xa_air_r5ub_inv_uses_ok(std::vector<AlVal> blks, int64_t b, int64_t nb, int64_t hbid, auto hnm, int64_t k, int64_t vb_i, auto pnm) {
  if (b >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    if (al_truthy(xa_air_r5ub_iu_iv(iv, int64_t{0}, al_len(iv), (b == hbid), vb_i, pnm)) &&
      (al_is_null(tm) || al_truthy(xa_air_r5ub_iu_ops(xa_air_term_args(tm), hnm, k, pnm)))) {
      return xa_air_r5ub_inv_uses_ok(blks, al_fx_add(b, int64_t{1}), nb, hbid, hnm, k, vb_i, pnm);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ub_iu_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto is_h, int64_t vb_i, auto pnm) {
  if (i >= n) {
    return true;
  } else if (al_truthy(is_h) && (i == vb_i)) {
    return xa_air_r5ub_iu_iv(iv, al_fx_add(i, int64_t{1}), n, is_h, vb_i, pnm);
  } else if (al_truthy(xa_air_r5ub_ops_has_var(xa_air_inst_args(al_vec_ref(iv, i)), pnm))) {
    return nullptr;
  } else {
    return xa_air_r5ub_iu_iv(iv, al_fx_add(i, int64_t{1}), n, is_h, vb_i, pnm);
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ub_iu_ops(auto ops, auto hnm, int64_t k, auto pnm) {
  if (al_is_null(ops)) {
    return true;
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("var")) && al_equal(xa_air_v_op_arg1(a), pnm)) {
      return nullptr;
    } else if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(a)), hnm)) {
      if (al_truthy(xa_air_r5ub_iu_bargs(xa_air_v_op_arg2(a), int64_t{0}, k, pnm))) {
        return xa_air_r5ub_iu_ops(al_tail(ops), hnm, k, pnm);
      } else {
        return nullptr;
      }
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      if (al_truthy(xa_air_r5ub_ops_has_var(xa_air_v_op_arg2(a), pnm))) {
        return nullptr;
      } else {
        return xa_air_r5ub_iu_ops(al_tail(ops), hnm, k, pnm);
      }
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return nullptr;
    } else {
      return xa_air_r5ub_iu_ops(al_tail(ops), hnm, k, pnm);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ub_iu_bargs(auto as, int64_t i, int64_t k, auto pnm) {
  if (al_is_null(as)) {
    return true;
  } else if ((!(i == k)) &&
    al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(as)), pnm)) {
    return nullptr;
  } else {
    return xa_air_r5ub_iu_bargs(al_tail(as), al_fx_add(i, int64_t{1}), k, pnm);
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ub_find_ps(auto fn, std::vector<AlVal> blks, int64_t b, int64_t nb, auto bnm, auto ps, int64_t k, std::vector<AlVal> iv, auto idom, auto uc_m, auto t0_m) {
  if (al_is_null(ps)) {
    return nullptr;
  } else {
    const auto p = al_head(ps);
    const auto pnm = xa_air_v_param_name(p);
    const auto ty = al_str(xa_air_v_param_type(p));
    const auto is_fix = al_and(
      al_equal(ty, "val"),
      [&]() -> AlVal {
        return al_and(
          (xa_list_len(p) >= int64_t{3}),
          [&]() -> AlVal {
            return xa_air_r5sb_has_fix_p(al_nth(int64_t{2}, p));
          }
        );
      }
    );
    const auto vb = al_if(al_truthy(is_fix), [&]() { return xa_air_r5ub_find_vb(iv, int64_t{0}, al_len(iv), pnm); }, [&]() { return nullptr; });
    if ((!al_is_null(vb)) &&
      al_truthy(xa_air_r2u_facts_clean_p(fn, blks, al_put(AlMap{}, pnm, true)))) {
      const auto ip = [&]() -> AlVal {
        if ((b > int64_t{0}) &&
          al_truthy(xa_air_r5ub_inv_uses_ok(blks, int64_t{0}, nb, b, bnm, k, al_nth(int64_t{0}, vb), pnm))) {
          return xa_air_r5ub_inv_pre(blks, int64_t{0}, nb, b, bnm, k, pnm, idom, nullptr);
        } else {
          return al_sym("bad");
        }
      }();
      if ((!al_is_null(ip)) &&
        (!(al_eq(ip, al_sym("bad")))) &&
        al_truthy(xa_air_r1_dom_p(al_head(ip), b, idom, nb))) {
        return al_list(b, k, pnm, al_nth(int64_t{0}, vb), al_nth(int64_t{1}, vb), ip);
      } else if (al_equal(al_get(uc_m, pnm), int64_t{1}) &&
        al_truthy(xa_air_r5ub_edges_ok(blks, int64_t{0}, nb, b, bnm, k, idom, t0_m)) &&
        ((!(al_truthy(xa_air_r5ub_b0_counting_p(blks, int64_t{0}, nb, bnm, k, t0_m)))) ||
          ((b > int64_t{0}) && (!(al_truthy(xa_air_r5ub_has_ushr_p(blks, int64_t{0}, nb))))))) {
        return al_list(b, k, pnm, al_nth(int64_t{0}, vb), al_nth(int64_t{1}, vb), nullptr);
      } else {
        return xa_air_r5ub_find_ps(
          fn,
          blks,
          b,
          nb,
          bnm,
          al_tail(ps),
          al_fx_add(k, int64_t{1}),
          iv,
          idom,
          uc_m,
          t0_m
        );
      }
    } else {
      return xa_air_r5ub_find_ps(
        fn,
        blks,
        b,
        nb,
        bnm,
        al_tail(ps),
        al_fx_add(k, int64_t{1}),
        iv,
        idom,
        uc_m,
        t0_m
      );
    }
  }
}

/// Rewrite edges targeting `hnm` at param `k`: `tag0` `l.fix.word` passes `w` directly; preheader `val` inserts `l.val.bits`!
// local
[[nodiscard]] AlVal xa_air_r5ub_rw_ops(auto ops, auto hnm, int64_t k, auto t0_m, auto vt, auto taken, auto ins_acc, auto acc) {
  if (al_is_null(ops)) {
    return al_list(al_reverse(acc), al_reverse(ins_acc), taken);
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(a)), hnm)) {
      const auto as = xa_air_v_op_arg2(a);
      const auto vn = xa_air_v_op_arg1(al_nth(k, as));
      if (al_has(t0_m, vn)) {
        return xa_air_r5ub_rw_ops(
          al_tail(ops),
          hnm,
          k,
          t0_m,
          vt,
          taken,
          ins_acc,
          al_cons(al_list(
            al_sym("blk-ref"),
            hnm,
            xa_air_r4uf_set_nth(
              as,
              k,
              al_list(al_sym("var"), al_get(t0_m, vn)),
              int64_t{0},
              nullptr
            )
          ), acc)
        );
      } else {
        const auto bn = xa_air_opt_loop_fresh_blk("_r5ub_", "", al_len(taken), vt, taken);
        const auto bi = xa_air_mk_inst(
          al_list(al_list(bn, "i64")),
          "l.val.bits",
          al_list(al_list(al_sym("var"), vn)),
          nullptr,
          nullptr,
          nullptr
        );
        return xa_air_r5ub_rw_ops(
          al_tail(ops),
          hnm,
          k,
          t0_m,
          vt,
          al_put(taken, bn, true),
          al_cons(bi, ins_acc),
          al_cons(al_list(
            al_sym("blk-ref"),
            hnm,
            xa_air_r4uf_set_nth(as, k, al_list(al_sym("var"), bn), int64_t{0}, nullptr)
          ), acc)
        );
      }
    } else {
      return xa_air_r5ub_rw_ops(al_tail(ops), hnm, k, t0_m, vt, taken, ins_acc, al_cons(a, acc));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ub_drop_idx(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t drop_i, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_r5ub_drop_idx(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      drop_i,
      al_if((i == drop_i), [&]() { return acc; }, [&]() { return al_cons(al_vec_ref(iv, i), acc); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ub_rw_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, int64_t hbid, auto hnm, int64_t k, int64_t vb_i, auto vbnm, auto t0_m, auto vt, auto taken, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv0 = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto iv1 = al_if((b == hbid), [&]() { return xa_air_r5ub_drop_idx(iv0, int64_t{0}, al_len(iv0), vb_i, nullptr); }, [&]() { return iv0; });
    const auto ps1 = [&]() -> AlVal {
      if (b == hbid) {
        return xa_air_r4uf_set_nth(
          xa_air_blk_params(blk),
          k,
          al_list(vbnm, "i64"),
          int64_t{0},
          nullptr
        );
      } else {
        return xa_air_blk_params(blk);
      }
    }();
    const auto rr = al_if(al_is_null(tm), [&]() { return al_list(nullptr, nullptr, taken); }, [&]() { return xa_air_r5ub_rw_ops(xa_air_term_args(tm), hnm, k, t0_m, vt, taken, nullptr, nullptr); });
    const auto iv2 = [&]() -> AlVal {
      if (al_is_null(al_nth(int64_t{1}, rr))) {
        return iv1;
      } else {
        return xa_air_list_to_vec(
          xa_append_fast(
            al_reverse(xa_air_opt_gvn_prefix(iv1, int64_t{0}, al_len(iv1), nullptr)),
            al_nth(int64_t{1}, rr)
          )
        );
      }
    }();
    const auto tm1 = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return nullptr;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(tm),
          al_nth(int64_t{0}, rr),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      }
    }();
    const auto nbk = xa_air_mk_blk(b, xa_air_blk_name(blk), ps1, iv2, tm1, xa_air_blk_attrs(blk));
    return xa_air_r5ub_rw_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      hbid,
      hnm,
      k,
      vb_i,
      vbnm,
      t0_m,
      vt,
      al_nth(int64_t{2}, rr),
      al_cons(nbk, acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ub_param_vars(auto ps, int64_t k, int64_t i, auto rep_op, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_air_r5ub_param_vars(
      al_tail(ps),
      k,
      al_fx_add(i, int64_t{1}),
      rep_op,
      al_cons(al_if((i == k), [&]() { return rep_op; }, [&]() { return al_list(al_sym("var"), xa_air_v_param_name(al_head(ps))); }), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ub_fresh_ps(auto ps, int64_t k, int64_t i, auto vbnm, auto vt, auto taken, auto ps_acc, auto sub_m) {
  if (al_is_null(ps)) {
    return al_list(al_reverse(ps_acc), sub_m, taken);
  } else {
    const auto p = al_head(ps);
    const auto nm = xa_air_v_param_name(p);
    if (i == k) {
      return xa_air_r5ub_fresh_ps(
        al_tail(ps),
        k,
        al_fx_add(i, int64_t{1}),
        vbnm,
        vt,
        taken,
        al_cons(al_list(vbnm, "i64"), ps_acc),
        sub_m
      );
    } else {
      const auto nn = xa_air_opt_loop_fresh_blk("_r5lp_", "", i, vt, taken);
      const auto np = al_if((xa_list_len(p) >= int64_t{3}), [&]() { return al_list(nn, al_nth(int64_t{1}, p), al_nth(int64_t{2}, p)); }, [&]() { return al_list(nn, al_nth(int64_t{1}, p)); });
      return xa_air_r5ub_fresh_ps(
        al_tail(ps),
        k,
        al_fx_add(i, int64_t{1}),
        vbnm,
        vt,
        al_put(taken, nn, true),
        al_cons(np, ps_acc),
        al_put(sub_m, nm, al_list(al_sym("var"), nn))
      );
    }
  }
}

/// If `hbid == 0`, split a tiny entry preheader `pre0(fn-params) -> jump loop0(..., l.val.bits(p_k), ...)` and give
/// `loop0` fresh block-param names (updating all uses in `loop0..end` via `sub-m`, zero duplicate SSA defs!).
// local
[[nodiscard]] AlVal xa_air_r5ub_apply(auto fn, std::vector<AlVal> blks, int64_t nb, auto hit, auto t0_m) {
  const auto hbid = al_nth(int64_t{0}, hit);
  const auto k = al_nth(int64_t{1}, hit);
  const auto pnm = al_nth(int64_t{2}, hit);
  const auto vb_i = al_nth(int64_t{3}, hit);
  const auto vbnm = al_nth(int64_t{4}, hit);
  const auto ip = al_nth(int64_t{5}, hit);
  const auto vt = xa_air_fn_valtbl(fn);
  const auto bi = xa_air_fn_blkidx(fn);
  const auto hnm = al_str(xa_air_blk_name(al_vec_ref(blks, hbid)));
  if (!al_is_null(ip)) {
    const auto pre_ins = xa_air_mk_inst(
      al_list(al_list(vbnm, "i64")),
      "l.val.bits",
      al_list(al_list(al_sym("var"), al_tail(ip))),
      nullptr,
      nullptr,
      nullptr
    );
    return xa_air_opt_l_cfg_dce(
      xa_air_opt_rebuild_fn(
        fn,
        xa_air_r5ub_hoist_inv_blks(
          blks,
          int64_t{0},
          nb,
          hbid,
          hnm,
          k,
          vb_i,
          al_head(ip),
          pre_ins,
          nullptr
        )
      )
    );
  } else if (hbid > int64_t{0}) {
    return xa_air_opt_l_cfg_dce(
      xa_air_opt_rebuild_fn(
        fn,
        xa_air_r5ub_rw_blks(
          blks,
          int64_t{0},
          nb,
          hbid,
          hnm,
          k,
          vb_i,
          vbnm,
          t0_m,
          vt,
          AlMap{},
          nullptr
        )
      )
    );
  } else {
    const auto b0 = al_at_c<0>(blks);
    const auto ps0 = xa_air_blk_params(b0);
    const auto fp = xa_air_r5ub_fresh_ps(ps0, k, int64_t{0}, vbnm, vt, AlMap{}, nullptr, AlMap{});
    const auto lp_ps = al_nth(int64_t{0}, fp);
    const auto sub_m = al_nth(int64_t{1}, fp);
    const auto tk0 = al_nth(int64_t{2}, fp);
    if ((al_len(sub_m) > int64_t{0}) && (!(al_truthy(xa_air_r2u_facts_clean_p(fn, blks, sub_m))))) {
      return fn;
    } else {
      const auto pre_nm = xa_air_opt_loop_fresh_blk("_r5pre_", "", int64_t{0}, bi, AlMap{});
      const auto pb_nm = xa_air_opt_loop_fresh_blk("_r5pb_", "", int64_t{0}, vt, tk0);
      const auto pre_i = xa_air_mk_inst(
        al_list(al_list(pb_nm, "i64")),
        "l.val.bits",
        al_list(al_list(al_sym("var"), pnm)),
        nullptr,
        nullptr,
        nullptr
      );
      const auto pre_args = xa_air_r5ub_param_vars(ps0, k, int64_t{0}, al_list(al_sym("var"), pb_nm), nullptr);
      const auto pre_blk = xa_air_mk_blk(
        int64_t{0},
        pre_nm,
        ps0,
        xa_air_list_to_vec(al_list(pre_i)),
        xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), hnm, pre_args)),
          nullptr,
          nullptr
        ),
        nullptr
      );
      const auto b1 = xa_air_r5ub_rw_blks(
        blks,
        int64_t{0},
        nb,
        int64_t{0},
        hnm,
        k,
        vb_i,
        vbnm,
        t0_m,
        vt,
        al_put(tk0, pb_nm, true),
        nullptr
      );
      const auto b1s = al_if((al_len(sub_m) == int64_t{0}), [&]() { return b1; }, [&]() { return xa_air_r5_sub_blks(b1, int64_t{0}, nb, sub_m, nullptr); });
      const auto h0 = al_at_c<0>(b1s);
      const auto nh0 = xa_air_mk_blk(
        int64_t{0},
        xa_air_blk_name(h0),
        lp_ps,
        xa_air_blk_insts(h0),
        xa_air_blk_term(h0),
        xa_air_blk_attrs(h0)
      );
      const auto b2 = xa_air_r2_apply_edits(b1s, int64_t{0}, nb, al_put(AlMap{}, int64_t{0}, nh0), nullptr);
      const auto all = xa_air_list_to_vec(al_cons(pre_blk, al_reverse(xa_air_opt_gvn_prefix(b2, int64_t{0}, nb, nullptr))));
      return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, all));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ub_rounds(auto fn, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{2}) ||
      (!(al_truthy(xa_air_r5_has_lh_p(blks, int64_t{0}, nb)))) ||
      (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto rpo = al_nth(int64_t{1}, pri);
      const auto idom = al_nth(int64_t{2}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return fn;
      } else {
        const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
        const auto uc_m = xa_air_r5_uc_blks(blks, int64_t{0}, nb, AlMap{});
        const auto t0_m = xa_air_r5ub_tag0_fws(blks, int64_t{0}, nb, AlMap{});
        const auto hit = xa_air_r5ub_find(fn, blks, int64_t{0}, nb, idom, it, uc_m, t0_m);
        if (al_is_null(hit)) {
          return fn;
        } else {
          const auto f1 = xa_air_r5ub_apply(fn, blks, nb, hit, t0_m);
          if (al_eq(f1, fn)) {
            return fn;
          } else {
            return xa_air_r5ub_rounds(f1, al_fx_sub(rem, int64_t{1}));
          }
        }
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r5_unbox_bits_lh_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto f1 = xa_air_r5ub_rounds(fn, int64_t{4});
    if (al_eq(f1, fn)) {
      return fn;
    } else {
      return xa_air_opt_l_fn_core(f1);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ai_find_uses(std::vector<AlVal> blks, int64_t b, int64_t nb, auto ivnm, auto add_m, auto cmp_m, auto inc_m, auto bad) {
  if (al_truthy(bad) || (b >= nb)) {
    return al_list((!al_truthy(bad)), add_m, cmp_m, inc_m);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto tbad = ((!al_is_null(tm)) &&
      al_has(xa_air_r4_collect_vars_ops(xa_air_term_args(tm), AlMap{}), ivnm));
    if (al_truthy(tbad)) {
      return al_list(nullptr, add_m, cmp_m, inc_m);
    } else {
      const auto r = xa_air_r5ai_iv_uses(
        xa_air_blk_insts(blk),
        int64_t{0},
        al_len(xa_air_blk_insts(blk)),
        ivnm,
        add_m,
        cmp_m,
        inc_m
      );
      return xa_air_r5ai_find_uses(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        ivnm,
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r),
        (!(al_truthy(al_nth(int64_t{0}, r))))
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ai_iv_uses(std::vector<AlVal> iv, int64_t i, int64_t n, auto ivnm, auto add_m, auto cmp_m, auto inc_m) {
  if (i >= n) {
    return al_list(true, add_m, cmp_m, inc_m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto vs = xa_air_r4_inst_vars(ins, AlMap{});
    if (!(al_has(vs, ivnm))) {
      return xa_air_r5ai_iv_uses(iv, al_fx_add(i, int64_t{1}), n, ivnm, add_m, cmp_m, inc_m);
    } else {
      const auto op = al_str(xa_air_inst_op(ins));
      const auto as = xa_air_inst_args(ins);
      const auto d = xa_air_r4_one_dst(ins);
      if (al_equal(op, "l.ge") &&
        (!al_is_null(d)) &&
        al_is_null(xa_air_inst_facts(ins)) &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), ivnm) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
        return xa_air_r5ai_iv_uses(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          ivnm,
          add_m,
          al_put(cmp_m, d, xa_air_v_op_arg1(al_nth(int64_t{1}, as))),
          inc_m
        );
      } else if (al_equal(op, "l.add") &&
        (!al_is_null(d)) &&
        al_is_null(xa_air_inst_facts(ins)) &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), ivnm) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{8})) {
        return xa_air_r5ai_iv_uses(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          ivnm,
          add_m,
          cmp_m,
          al_put(inc_m, d, true)
        );
      } else if (al_equal(op, "l.add") &&
        (!al_is_null(d)) &&
        al_is_null(xa_air_inst_facts(ins)) &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
        (al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), ivnm) ||
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), ivnm))) {
        const auto other = al_if(al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), ivnm), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{1}, as)); }, [&]() { return xa_air_v_op_arg1(al_nth(int64_t{0}, as)); });
        return xa_air_r5ai_iv_uses(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          ivnm,
          al_put(add_m, d, other),
          cmp_m,
          inc_m
        );
      } else {
        return al_list(nullptr, add_m, cmp_m, inc_m);
      }
    }
  }
}

/// Verify every var `a` in `add-m` has `uc[a] == 1` and its sole use is `(l.sar a 3)` (collecting `sar-m: sar-dst -> a`),
/// AND every var in `inc-m` is ONLY passed as backedge arg `k` to `H`, AND all `add-m` share one `base-vb`, all `cmp-m` share one `lim-vb`!
// local
[[nodiscard]] AlVal xa_air_r5ai_same_val(auto ks, auto m, auto val) {
  if (al_is_null(ks)) {
    return val;
  } else if (al_is_null(val)) {
    return xa_air_r5ai_same_val(al_tail(ks), m, al_get(m, al_head(ks)));
  } else if (al_equal(al_get(m, al_head(ks)), val)) {
    return xa_air_r5ai_same_val(al_tail(ks), m, val);
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ai_scan_sars(std::vector<AlVal> blks, int64_t b, int64_t nb, auto add_m, auto uc_m, auto sars) {
  if (b >= nb) {
    return sars;
  } else {
    return xa_air_r5ai_scan_sars(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      add_m,
      uc_m,
      xa_air_r5ai_ss_iv(
        xa_air_blk_insts(al_vec_ref(blks, b)),
        int64_t{0},
        al_len(xa_air_blk_insts(al_vec_ref(blks, b))),
        add_m,
        uc_m,
        sars
      )
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ai_ss_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto add_m, auto uc_m, auto sars) {
  if (i >= n) {
    return sars;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d = xa_air_r4_one_dst(ins);
    const auto as = xa_air_inst_args(ins);
    if ((!al_is_null(d)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_equal(al_str(xa_air_inst_op(ins)), "l.sar") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_has(add_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
      al_equal(al_get(uc_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))), int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3})) {
      return xa_air_r5ai_ss_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        add_m,
        uc_m,
        al_put(sars, d, xa_air_v_op_arg1(al_nth(int64_t{0}, as)))
      );
    } else {
      return xa_air_r5ai_ss_iv(iv, al_fx_add(i, int64_t{1}), n, add_m, uc_m, sars);
    }
  }
}

/// Verify EVERY edge into `H` is either: (a) a backedge (dominated by `H`) passing a var in `inc-m` (with `uc == 1`),
/// OR (b) the single non-backedge preheader `pre` passing a `var` `init-vb` (proven ranged-fix `l.val.bits`)!
/// Also collects `be-incs` (the exact subset of `inc-m` consumed by backedges) so callers verify EVERY `(l.add iv 8)`
/// in `inc-m` is exclusively a backedge increment and never escapes to an early exit or side computation!
// local
[[nodiscard]] AlVal xa_air_r5ai_check_edges(std::vector<AlVal> blks, int64_t b, int64_t nb, int64_t hbid, auto hnm, int64_t k, auto idom, auto inc_m, auto uc_m, auto pre_acc, auto be_incs) {
  if (b >= nb) {
    return al_cons(pre_acc, be_incs);
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blks, b));
    if (al_is_null(tm)) {
      return xa_air_r5ai_check_edges(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        hbid,
        hnm,
        k,
        idom,
        inc_m,
        uc_m,
        pre_acc,
        be_incs
      );
    } else {
      const auto r = xa_air_r5ai_ce_ops(
        xa_air_term_args(tm),
        b,
        hbid,
        hnm,
        k,
        idom,
        nb,
        inc_m,
        uc_m,
        pre_acc,
        be_incs
      );
      if (al_eq(r, al_sym("bad"))) {
        return al_sym("bad");
      } else {
        return xa_air_r5ai_check_edges(
          blks,
          al_fx_add(b, int64_t{1}),
          nb,
          hbid,
          hnm,
          k,
          idom,
          inc_m,
          uc_m,
          al_head(r),
          al_tail(r)
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ai_ce_ops(auto ops, int64_t b, int64_t hbid, auto hnm, int64_t k, auto idom, int64_t nb, auto inc_m, auto uc_m, auto pre_acc, auto be_incs) {
  if (al_is_null(ops)) {
    return al_cons(pre_acc, be_incs);
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(a)), hnm)) {
      const auto as = xa_air_v_op_arg2(a);
      if (k >= xa_list_len(as)) {
        return al_sym("bad");
      } else {
        const auto op = al_nth(k, as);
        const auto otg = xa_air_v_op_tag(op);
        if (al_truthy(xa_air_r1_dom_p(hbid, b, idom, nb))) {
          if (al_eq(otg, al_sym("var")) &&
            al_has(inc_m, xa_air_v_op_arg1(op)) &&
            al_equal(al_get(uc_m, xa_air_v_op_arg1(op)), int64_t{1})) {
            return xa_air_r5ai_ce_ops(
              al_tail(ops),
              b,
              hbid,
              hnm,
              k,
              idom,
              nb,
              inc_m,
              uc_m,
              pre_acc,
              al_put(be_incs, xa_air_v_op_arg1(op), true)
            );
          } else {
            return al_sym("bad");
          }
        } else if ((!al_is_null(pre_acc)) ||
          (!(al_eq(otg, al_sym("var")) ||
            (al_eq(otg, al_sym("imm-i")) &&
              al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op))) &&
              (xa_air_v_op_arg1(op) >= int64_t{-17179869184LL}) &&
              (xa_air_v_op_arg1(op) <= int64_t{17179869184LL}) &&
              ((xa_air_v_op_arg1(op) & int64_t{7}) == int64_t{0}))))) {
          return al_sym("bad");
        } else {
          return xa_air_r5ai_ce_ops(
            al_tail(ops),
            b,
            hbid,
            hnm,
            k,
            idom,
            nb,
            inc_m,
            uc_m,
            al_cons(b, op),
            be_incs
          );
        }
      }
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return al_sym("bad");
    } else {
      return xa_air_r5ai_ce_ops(
        al_tail(ops),
        b,
        hbid,
        hnm,
        k,
        idom,
        nb,
        inc_m,
        uc_m,
        pre_acc,
        be_incs
      );
    }
  }
}

/// Map `vb -> t` for every `vb = (l.val.bits p)` where `p` is a ranged-fix `[-2^31, 2^31-1]` param (in `i32f-m`)!
/// Collect `i64` vars proven to be multiples of 8 (`low3 == 0`) strictly within `[-2^48, 2^48]` (so `base + lim`
/// and `iv + 8` NEVER wrap signed 64-bit!):
///  (1) `(l.val.bits p)` for `ranged-fix` `p` in `[-2^45, 2^45]` (`[-2^48, 2^48]`),
///  (2) `(l.shl x 3)` for `x` proven `sext/zext(i32)` (`[-2^31, 2^32-1]` -> `[-2^34, 2^35-8]`),
///  (3) `(l.add/sub a b)` of two `s32x8` vars or `s32x8` + small mult-of-8 imm `|K8| <= 1048576` (`[-2^36, 2^36]`),
///  (4) `(l.val.bits fw)` where `fw = (l.fix.word w) (attr tag0 t)` and `w` is already in `rfv-m`!
// local
[[nodiscard]] AlVal xa_air_r5ai_rfix_rpo(auto rpo, std::vector<AlVal> blks, auto vt, auto i32f_m, auto s32_m, auto sx8_m, auto fw_m, auto m) {
  if (al_is_null(rpo)) {
    return m;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, al_head(rpo)));
    const auto r = xa_air_r5ai_rfv_iv(iv, int64_t{0}, al_len(iv), vt, i32f_m, s32_m, sx8_m, fw_m, m);
    return xa_air_r5ai_rfix_rpo(
      al_tail(rpo),
      blks,
      vt,
      i32f_m,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ai_rfv_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto vt, auto i32f_m, auto s32_m, auto sx8_m, auto fw_m, auto m) {
  if (i >= n) {
    return al_list(s32_m, sx8_m, fw_m, m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto d = xa_air_r4_one_dst(ins);
    const auto as = xa_air_inst_args(ins);
    if (al_is_null(d)) {
      return xa_air_r5ai_rfv_iv(iv, al_fx_add(i, int64_t{1}), n, vt, i32f_m, s32_m, sx8_m, fw_m, m);
    } else if ((al_equal(op, "l.sext") || al_equal(op, "l.zext")) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{1}, as), vt)), "i32")) {
      return xa_air_r5ai_rfv_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        i32f_m,
        al_put(s32_m, d, true),
        sx8_m,
        fw_m,
        m
      );
    } else if (al_equal(op, "l.shl") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_has(s32_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3})) {
      return xa_air_r5ai_rfv_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        i32f_m,
        s32_m,
        al_put(sx8_m, d, true),
        fw_m,
        al_put(m, d, true)
      );
    } else if ((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_truthy([&]() -> AlVal {
        const auto a0 = al_nth(int64_t{0}, as);
        const auto a1 = al_nth(int64_t{1}, as);
        return al_or(
          (al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
            al_has(sx8_m, xa_air_v_op_arg1(a0)) &&
            al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
            al_has(sx8_m, xa_air_v_op_arg1(a1))),
          [&]() -> AlVal {
            return al_or(
              al_and(
                al_eq(xa_air_v_op_tag(a0), al_sym("var")),
                [&]() -> AlVal {
                  return al_and(
                    al_has(sx8_m, xa_air_v_op_arg1(a0)),
                    [&]() -> AlVal {
                      return al_and(
                        al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")),
                        [&]() -> AlVal {
                          return al_and(
                            xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1)),
                            [&]() -> AlVal {
                              return ((xa_air_v_op_arg1(a1) >= int64_t{-1048576}) &&
                                (xa_air_v_op_arg1(a1) <= int64_t{1048576}) &&
                                ((xa_air_v_op_arg1(a1) & int64_t{7}) == int64_t{0}));
                            }
                          );
                        }
                      );
                    }
                  );
                }
              ),
              [&]() -> AlVal {
                return al_and(
                  al_eq(xa_air_v_op_tag(a1), al_sym("var")),
                  [&]() -> AlVal {
                    return al_and(
                      al_has(sx8_m, xa_air_v_op_arg1(a1)),
                      [&]() -> AlVal {
                        return al_and(
                          al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")),
                          [&]() -> AlVal {
                            return al_and(
                              xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0)),
                              [&]() -> AlVal {
                                return ((xa_air_v_op_arg1(a0) >= int64_t{-1048576}) &&
                                  (xa_air_v_op_arg1(a0) <= int64_t{1048576}) &&
                                  ((xa_air_v_op_arg1(a0) & int64_t{7}) == int64_t{0}));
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
      return xa_air_r5ai_rfv_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        i32f_m,
        s32_m,
        sx8_m,
        fw_m,
        al_put(m, d, true)
      );
    } else if (al_equal(op, "l.fix.word") &&
      (xa_list_len(as) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_has(m, xa_air_v_op_arg1(al_head(as))) &&
      al_truthy(xa_air_r5ub_tag0_true_p(xa_air_inst_attrs(ins)))) {
      return xa_air_r5ai_rfv_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        i32f_m,
        s32_m,
        sx8_m,
        al_put(fw_m, d, true),
        m
      );
    } else if (al_equal(op, "l.val.bits") &&
      (xa_list_len(as) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      (al_has(i32f_m, xa_air_v_op_arg1(al_head(as))) ||
        al_has(fw_m, xa_air_v_op_arg1(al_head(as))))) {
      return xa_air_r5ai_rfv_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        i32f_m,
        s32_m,
        sx8_m,
        fw_m,
        al_put(m, d, true)
      );
    } else {
      return xa_air_r5ai_rfv_iv(iv, al_fx_add(i, int64_t{1}), n, vt, i32f_m, s32_m, sx8_m, fw_m, m);
    }
  }
}

/// Verify `hblk` exits on `(l.ge ivnm lim-vb)` and its false successor `body-id` (sole pred `hbid`, `body != exit`)
/// dominates EVERY block defining an increment in `inc-m` (proves `ivnm < lim-vb <= 2^48` before EVERY `ivnm + 8`,
/// so `ivnm + 8` can NEVER wrap signed 64-bit on any reachable backedge!).
// local
[[nodiscard]] AlVal xa_air_r5ai_incs_dom_by(auto ks, auto db_m, int64_t body_id, auto idom, int64_t nb) {
  if (al_is_null(ks)) {
    return true;
  } else {
    const auto db = al_get(db_m, al_head(ks));
    if ((!al_is_null(db)) && al_truthy(xa_air_r1_dom_p(body_id, db, idom, nb))) {
      return xa_air_r5ai_incs_dom_by(al_tail(ks), db_m, body_id, idom, nb);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ai_guard_ok(auto hblk, int64_t hbid, auto cmp_m, auto inc_m, auto bi, auto pc, auto it, auto db_m, auto idom, int64_t nb) {
  const auto tm = xa_air_blk_term(hblk);
  if (al_is_null(tm) ||
    (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
    (!al_is_null(xa_air_term_attrs(tm)))) {
    return nullptr;
  } else {
    const auto tas = xa_air_term_args(tm);
    const auto c_ok = ((xa_list_len(tas) >= int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
      al_has(cmp_m, xa_air_v_op_arg1(al_nth(int64_t{0}, tas))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")));
    const auto eid = al_if(al_truthy(c_ok), [&]() { return al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas)))); }, [&]() { return nullptr; });
    const auto bid = al_if(al_truthy(c_ok), [&]() { return al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas)))); }, [&]() { return nullptr; });
    return al_and(
      (!al_is_null(eid)),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(bid)),
          [&]() -> AlVal {
            return al_and(
              (!(bid == eid)),
              [&]() -> AlVal {
                return al_and(
                  (!(bid == hbid)),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(al_get(pc, bid), int64_t{1}),
                      [&]() -> AlVal {
                        return al_and(
                          (!(al_has(it, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas)))))),
                          [&]() -> AlVal {
                            return xa_air_r5ai_incs_dom_by(al_map_keys(inc_m), db_m, bid, idom, nb);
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
}

/// Verify an `lv-bce-fh` preheader `pblk` (branching on `lv_ok -> hnm`) explicitly checks at runtime:
///  (1) `lim_vb + 8 > lim_vb` (so `lim_vb <= INT64_MAX - 8`, `iv + 8` can NEVER wrap while `iv < lim_vb`),
///  (2) `(base_vb >> 3) >= 0` (so `0 <= base_vb >> 3 <= 2^60 - 1`, and `(base_vb >> 3) + (lim_vb >> 3) in [-2^60, 2^61-2]`),
///  (3) `l.add.ovf (lim_vb - 1 - ((lim_vb - 1) & 7)) base_vb` has `ovf == 0` (so `base_vb + iv` NEVER overflows for any `0 <= iv < lim_vb`)!
/// When `init == 0` and both `base_vb, lim_vb` are `(l.val.bits fix)` (`low3 == 0`), this proves 100% wrap-free scaling!
// local
[[nodiscard]] AlVal xa_air_r5ai_pre_ovf_ok(auto pblk, auto hnm, auto base_vb, auto lim_vb, auto iop) {
  const auto tm = xa_air_blk_term(pblk);
  if (al_is_null(tm) ||
    (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
    (!(al_eq(xa_air_v_op_tag(iop), al_sym("imm-i")))) ||
    (!(al_equal(xa_air_v_op_arg1(iop), int64_t{0})))) {
    return nullptr;
  } else {
    const auto tas = xa_air_term_args(tm);
    const auto ok_t = ((xa_list_len(tas) >= int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))), hnm) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")) &&
      (!(al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))), hnm))));
    if (!al_truthy(ok_t)) {
      return nullptr;
    } else {
      const auto iv = xa_air_blk_insts(pblk);
      const auto st = xa_air_r5ai_pre_scan(
        iv,
        int64_t{0},
        al_len(iv),
        base_vb,
        lim_vb,
        AlMap{},
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr
      );
      return xa_air_r5ai_pre_conj_ok(xa_air_v_op_arg1(al_nth(int64_t{0}, tas)), st);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ai_pre_scan(std::vector<AlVal> iv, int64_t i, int64_t n, auto bvb, auto lvb, auto dm, auto lc, auto lm1, auto rm, auto xh, auto ovf_z, auto c_gt, auto c_ge, auto c_nov) {
  if (i >= n) {
    return al_list(dm, c_gt, c_ge, c_nov);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto d = xa_air_r4_one_dst(ins);
    const auto dm1 = al_if(al_is_null(d), [&]() { return dm; }, [&]() { return al_put(dm, d, ins); });
    if ((!al_is_null(d)) &&
      al_equal(op, "l.add") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), lvb) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{8})) {
      return xa_air_r5ai_pre_scan(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        bvb,
        lvb,
        dm1,
        d,
        lm1,
        rm,
        xh,
        ovf_z,
        c_gt,
        c_ge,
        c_nov
      );
    } else if ((!al_is_null(d)) &&
      al_equal(op, "l.gt") &&
      (xa_list_len(as) == int64_t{2}) &&
      (!al_is_null(lc)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), lc) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), lvb)) {
      return xa_air_r5ai_pre_scan(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        bvb,
        lvb,
        dm1,
        lc,
        lm1,
        rm,
        xh,
        ovf_z,
        d,
        c_ge,
        c_nov
      );
    } else if ((!al_is_null(d)) &&
      al_equal(op, "l.sub") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), lvb) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{1})) {
      return xa_air_r5ai_pre_scan(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        bvb,
        lvb,
        dm1,
        lc,
        d,
        rm,
        xh,
        ovf_z,
        c_gt,
        c_ge,
        c_nov
      );
    } else if ((!al_is_null(d)) &&
      al_equal(op, "l.and") &&
      (xa_list_len(as) == int64_t{2}) &&
      (!al_is_null(lm1)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), lm1) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{7})) {
      return xa_air_r5ai_pre_scan(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        bvb,
        lvb,
        dm1,
        lc,
        lm1,
        d,
        xh,
        ovf_z,
        c_gt,
        c_ge,
        c_nov
      );
    } else if ((!al_is_null(d)) &&
      al_equal(op, "l.sub") &&
      (xa_list_len(as) == int64_t{2}) &&
      (!al_is_null(lm1)) &&
      (!al_is_null(rm)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), lm1) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), rm)) {
      return xa_air_r5ai_pre_scan(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        bvb,
        lvb,
        dm1,
        lc,
        lm1,
        rm,
        d,
        ovf_z,
        c_gt,
        c_ge,
        c_nov
      );
    } else if (al_equal(op, "l.add.ovf") &&
      (xa_list_len(ds) == int64_t{2}) &&
      (xa_list_len(as) == int64_t{2}) &&
      (!al_is_null(xh)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      ((al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), xh) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), bvb)) ||
        (al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), bvb) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), xh)))) {
      return xa_air_r5ai_pre_scan(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        bvb,
        lvb,
        dm1,
        lc,
        lm1,
        rm,
        xh,
        xa_air_v_param_name(al_nth(int64_t{1}, ds)),
        c_gt,
        c_ge,
        c_nov
      );
    } else if ((!al_is_null(d)) &&
      al_equal(op, "l.zext") &&
      (xa_list_len(as) == int64_t{2}) &&
      (!al_is_null(ovf_z)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), ovf_z)) {
      return xa_air_r5ai_pre_scan(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        bvb,
        lvb,
        dm1,
        lc,
        lm1,
        rm,
        xh,
        d,
        c_gt,
        c_ge,
        c_nov
      );
    } else if ((!al_is_null(d)) &&
      al_equal(op, "l.eq") &&
      (xa_list_len(as) == int64_t{2}) &&
      (!al_is_null(ovf_z)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), ovf_z) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{0})) {
      return xa_air_r5ai_pre_scan(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        bvb,
        lvb,
        dm1,
        lc,
        lm1,
        rm,
        xh,
        ovf_z,
        c_gt,
        c_ge,
        d
      );
    } else if ((!al_is_null(d)) &&
      al_equal(op, "l.ge") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{0}) &&
      al_truthy([&]() -> AlVal {
        const auto si = al_get(dm, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
        return ((!al_is_null(si)) &&
          al_equal(al_str(xa_air_inst_op(si)), "l.sar") &&
          (xa_list_len(xa_air_inst_args(si)) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(si))), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(si))), bvb) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(si))), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(si))), int64_t{3}));
      }())) {
      return xa_air_r5ai_pre_scan(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        bvb,
        lvb,
        dm1,
        lc,
        lm1,
        rm,
        xh,
        ovf_z,
        c_gt,
        d,
        c_nov
      );
    } else {
      return xa_air_r5ai_pre_scan(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        bvb,
        lvb,
        dm1,
        lc,
        lm1,
        rm,
        xh,
        ovf_z,
        c_gt,
        c_ge,
        c_nov
      );
    }
  }
}

/// Collect all boolean atoms conjoined via `l.ne _ 0` / `l.and` / `l.zext` into `cond-v` (tail-recursive worklist).
// local
[[nodiscard]] AlVal xa_air_r5ai_conj_wl(auto wl, auto dm, auto seen, int64_t fuel) {
  if (al_is_null(wl) || (fuel <= int64_t{0})) {
    return seen;
  } else {
    const auto v = al_head(wl);
    const auto rest = al_tail(wl);
    if (al_has(seen, v)) {
      return xa_air_r5ai_conj_wl(rest, dm, seen, al_fx_sub(fuel, int64_t{1}));
    } else {
      const auto s1 = al_put(seen, v, true);
      const auto ins = al_get(dm, v);
      if (al_is_null(ins)) {
        return xa_air_r5ai_conj_wl(rest, dm, s1, al_fx_sub(fuel, int64_t{1}));
      } else {
        const auto op = al_str(xa_air_inst_op(ins));
        const auto as = xa_air_inst_args(ins);
        if (al_equal(op, "l.ne") &&
          (xa_list_len(as) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{0})) {
          return xa_air_r5ai_conj_wl(
            al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), rest),
            dm,
            s1,
            al_fx_sub(fuel, int64_t{1})
          );
        } else if (al_equal(op, "l.zext") &&
          (xa_list_len(as) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
          return xa_air_r5ai_conj_wl(
            al_cons(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), rest),
            dm,
            s1,
            al_fx_sub(fuel, int64_t{1})
          );
        } else if (al_equal(op, "l.and") &&
          (xa_list_len(as) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
          return xa_air_r5ai_conj_wl(
            al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), al_cons(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), rest)),
            dm,
            s1,
            al_fx_sub(fuel, int64_t{1})
          );
        } else {
          return xa_air_r5ai_conj_wl(rest, dm, s1, al_fx_sub(fuel, int64_t{1}));
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ai_pre_conj_ok(auto cond_v, auto st) {
  const auto dm = al_nth(int64_t{0}, st);
  const auto c_gt = al_nth(int64_t{1}, st);
  const auto c_ge = al_nth(int64_t{2}, st);
  const auto c_nov = al_nth(int64_t{3}, st);
  if (al_is_null(c_gt) || al_is_null(c_ge) || al_is_null(c_nov)) {
    return nullptr;
  } else {
    const auto atoms = xa_air_r5ai_conj_wl(al_list(cond_v), dm, AlMap{}, int64_t{24});
    return (al_has(atoms, c_gt) && al_has(atoms, c_ge) && al_has(atoms, c_nov));
  }
}

/// Require EITHER strict `ranged-fix` (`[-2^48, 2^48]`) for `base-vb`, `lim-vb`, `init-vb`, OR an explicit
/// `lv-bce-fh` preheader checking `lim+8 > lim && base>>3 >= 0 && ovf(base + last_iv) == 0` with `init == 0`
/// and both `base-vb, lim-vb` proven `(l.val.bits fix)` (`low3 == 0`)!
// local
[[nodiscard]] AlVal xa_air_r5ai_find(auto fn, std::vector<AlVal> blks, int64_t b, int64_t nb, auto bi, auto pc, auto idom, auto it, auto uc_m, auto db_m, auto rfv_m, auto fixv_m) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto at = xa_air_blk_attrs(blk);
    const auto bnm = al_str(xa_air_blk_name(blk));
    if ((b == int64_t{0}) ||
      (!(al_truthy(xa_air_v_has_attr_p(at, "loop-header")))) ||
      al_truthy(xa_air_v_has_attr_p(at, "handler")) ||
      al_has(it, bnm)) {
      return xa_air_r5ai_find(
        fn,
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        bi,
        pc,
        idom,
        it,
        uc_m,
        db_m,
        rfv_m,
        fixv_m
      );
    } else {
      const auto hit = xa_air_r5ai_try_ps(
        fn,
        blks,
        b,
        nb,
        bnm,
        xa_air_blk_params(blk),
        int64_t{0},
        bi,
        pc,
        idom,
        it,
        uc_m,
        db_m,
        rfv_m,
        fixv_m
      );
      if (!al_is_null(hit)) {
        return hit;
      } else {
        return xa_air_r5ai_find(
          fn,
          blks,
          al_fx_add(b, int64_t{1}),
          nb,
          bi,
          pc,
          idom,
          it,
          uc_m,
          db_m,
          rfv_m,
          fixv_m
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ai_try_ps(auto fn, std::vector<AlVal> blks, int64_t b, int64_t nb, auto bnm, auto ps, int64_t k, auto bi, auto pc, auto idom, auto it, auto uc_m, auto db_m, auto rfv_m, auto fixv_m) {
  if (al_is_null(ps)) {
    return nullptr;
  } else {
    const auto p = al_head(ps);
    const auto pnm = xa_air_v_param_name(p);
    const auto ty = al_str(xa_air_v_param_type(p));
    if ((!(al_equal(ty, "i64"))) || (xa_list_len(p) >= int64_t{3})) {
      return xa_air_r5ai_try_ps(
        fn,
        blks,
        b,
        nb,
        bnm,
        al_tail(ps),
        al_fx_add(k, int64_t{1}),
        bi,
        pc,
        idom,
        it,
        uc_m,
        db_m,
        rfv_m,
        fixv_m
      );
    } else {
      const auto us = xa_air_r5ai_find_uses(blks, int64_t{0}, nb, pnm, AlMap{}, AlMap{}, AlMap{}, nullptr);
      const auto add_m = al_nth(int64_t{1}, us);
      const auto cmp_m = al_nth(int64_t{2}, us);
      const auto inc_m = al_nth(int64_t{3}, us);
      const auto base_vb = [&]() -> AlVal {
        if (al_truthy(al_nth(int64_t{0}, us)) &&
          (al_len(add_m) > int64_t{0}) &&
          (al_len(cmp_m) > int64_t{0}) &&
          (al_len(inc_m) > int64_t{0})) {
          return xa_air_r5ai_same_val(al_map_keys(add_m), add_m, nullptr);
        } else {
          return nullptr;
        }
      }();
      const auto lim_vb = al_if(al_is_null(base_vb), [&]() { return nullptr; }, [&]() { return xa_air_r5ai_same_val(al_map_keys(cmp_m), cmp_m, nullptr); });
      const auto sars = al_if(al_is_null(lim_vb), [&]() { return AlMap{}; }, [&]() { return xa_air_r5ai_scan_sars(blks, int64_t{0}, nb, add_m, uc_m, AlMap{}); });
      const auto r_ok = ((!al_is_null(lim_vb)) && al_has(rfv_m, base_vb) && al_has(rfv_m, lim_vb));
      const auto f_ok = ((!al_is_null(lim_vb)) && al_has(fixv_m, base_vb) && al_has(fixv_m, lim_vb));
      const auto cer = [&]() -> AlVal {
        if ((!al_is_null(lim_vb)) &&
          (al_len(sars) == al_len(add_m)) &&
          (al_truthy(r_ok) || al_truthy(f_ok))) {
          return xa_air_r5ai_check_edges(
            blks,
            int64_t{0},
            nb,
            b,
            bnm,
            k,
            idom,
            inc_m,
            uc_m,
            nullptr,
            AlMap{}
          );
        } else {
          return al_sym("bad");
        }
      }();
      const auto pre = al_if((al_eq(cer, al_sym("bad")) || (!(al_len(al_tail(cer)) == al_len(inc_m)))), [&]() { return al_sym("bad"); }, [&]() { return al_head(cer); });
      if ((!al_is_null(pre)) &&
        (!(al_eq(pre, al_sym("bad")))) &&
        al_truthy([&]() -> AlVal {
          const auto iop = al_tail(pre);
          return al_or(
            al_and(
              r_ok,
              [&]() -> AlVal {
                return (al_eq(xa_air_v_op_tag(iop), al_sym("imm-i")) || al_has(rfv_m, xa_air_v_op_arg1(iop)));
              }
            ),
            [&]() -> AlVal {
              return al_and(
                f_ok,
                [&]() -> AlVal {
                  return xa_air_r5ai_pre_ovf_ok(al_vec_ref(blks, al_head(pre)), bnm, base_vb, lim_vb, iop);
                }
              );
            }
          );
        }()) &&
        al_truthy([&]() -> AlVal {
          const auto bdb = al_get(db_m, base_vb);
          const auto ldb = al_get(db_m, lim_vb);
          return al_and(
            (!al_is_null(bdb)),
            [&]() -> AlVal {
              return al_and(
                (!al_is_null(ldb)),
                [&]() -> AlVal {
                  return al_and(
                    xa_air_r1_dom_p(bdb, al_head(pre), idom, nb),
                    [&]() -> AlVal {
                      return xa_air_r1_dom_p(ldb, al_head(pre), idom, nb);
                    }
                  );
                }
              );
            }
          );
        }()) &&
        al_truthy(xa_air_r5ai_guard_ok(al_vec_ref(blks, b), b, cmp_m, inc_m, bi, pc, it, db_m, idom, nb)) &&
        al_truthy(xa_air_r2u_facts_clean_p(fn, blks, al_put(AlMap{}, pnm, true))) &&
        al_truthy(xa_air_r2u_facts_clean_p(fn, blks, inc_m)) &&
        al_truthy(xa_air_r2u_facts_clean_p(fn, blks, sars)) &&
        al_truthy(xa_air_r2u_facts_clean_p(fn, blks, add_m))) {
        return al_list(
          b,
          k,
          pnm,
          al_head(pre),
          al_tail(pre),
          base_vb,
          lim_vb,
          add_m,
          cmp_m,
          inc_m,
          sars
        );
      } else {
        return xa_air_r5ai_try_ps(
          fn,
          blks,
          b,
          nb,
          bnm,
          al_tail(ps),
          al_fx_add(k, int64_t{1}),
          bi,
          pc,
          idom,
          it,
          uc_m,
          db_m,
          rfv_m,
          fixv_m
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ai_rw_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto ivnm, auto lim_new, auto add_m, auto cmp_m, auto inc_m, auto sars, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d = xa_air_r4_one_dst(ins);
    if ((!al_is_null(d)) && (al_has(add_m, d) || al_has(sars, d))) {
      return xa_air_r5ai_rw_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        ivnm,
        lim_new,
        add_m,
        cmp_m,
        inc_m,
        sars,
        acc
      );
    } else if ((!al_is_null(d)) && al_has(inc_m, d)) {
      const auto ni = xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        "l.add",
        al_list(al_list(al_sym("var"), ivnm), al_list(al_sym("imm-i"), int64_t{1})),
        nullptr,
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      return xa_air_r5ai_rw_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        ivnm,
        lim_new,
        add_m,
        cmp_m,
        inc_m,
        sars,
        al_cons(ni, acc)
      );
    } else if ((!al_is_null(d)) && al_has(cmp_m, d)) {
      const auto ni = xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        xa_air_inst_op(ins),
        al_list(al_list(al_sym("var"), ivnm), al_list(al_sym("var"), lim_new)),
        nullptr,
        xa_air_inst_src(ins),
        nullptr
      );
      return xa_air_r5ai_rw_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        ivnm,
        lim_new,
        add_m,
        cmp_m,
        inc_m,
        sars,
        al_cons(ni, acc)
      );
    } else {
      return xa_air_r5ai_rw_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        ivnm,
        lim_new,
        add_m,
        cmp_m,
        inc_m,
        sars,
        al_cons(ins, acc)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ai_rw_pre_ops(auto ops, auto hnm, int64_t k, auto init_new, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(a)), hnm)) {
      return xa_air_r5ai_rw_pre_ops(
        al_tail(ops),
        hnm,
        k,
        init_new,
        al_cons(al_list(
          al_sym("blk-ref"),
          hnm,
          xa_air_r4uf_set_nth(
            xa_air_v_op_arg2(a),
            k,
            al_list(al_sym("var"), init_new),
            int64_t{0},
            nullptr
          )
        ), acc)
      );
    } else {
      return xa_air_r5ai_rw_pre_ops(al_tail(ops), hnm, k, init_new, al_cons(a, acc));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ai_build_sub(auto ks, auto ivnm, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    return xa_air_r5ai_build_sub(
      al_tail(ks),
      ivnm,
      al_put(m, al_head(ks), al_list(al_sym("var"), ivnm))
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ai_apply(auto fn, std::vector<AlVal> blks, int64_t nb, auto hit) {
  const auto hbid = al_nth(int64_t{0}, hit);
  const auto k = al_nth(int64_t{1}, hit);
  const auto ivnm = al_nth(int64_t{2}, hit);
  const auto pre_id = al_nth(int64_t{3}, hit);
  const auto init_vb = al_nth(int64_t{4}, hit);
  const auto base_vb = al_nth(int64_t{5}, hit);
  const auto lim_vb = al_nth(int64_t{6}, hit);
  const auto add_m = al_nth(int64_t{7}, hit);
  const auto cmp_m = al_nth(int64_t{8}, hit);
  const auto inc_m = al_nth(int64_t{9}, hit);
  const auto sars = al_nth(int64_t{10}, hit);
  const auto vt = xa_air_fn_valtbl(fn);
  const auto hnm = al_str(xa_air_blk_name(al_vec_ref(blks, hbid)));
  const auto bs = xa_air_opt_loop_fresh_blk("_r5ab_", "", int64_t{0}, vt, AlMap{});
  const auto tk1 = al_put(AlMap{}, bs, true);
  const auto is = xa_air_opt_loop_fresh_blk("_r5ai_", "", int64_t{0}, vt, tk1);
  const auto tk2 = al_put(tk1, is, true);
  const auto ls = xa_air_opt_loop_fresh_blk("_r5al_", "", int64_t{0}, vt, tk2);
  const auto tk3 = al_put(tk2, ls, true);
  const auto in = xa_air_opt_loop_fresh_blk("_r5a0_", "", int64_t{0}, vt, tk3);
  const auto tk4 = al_put(tk3, in, true);
  const auto ln = xa_air_opt_loop_fresh_blk("_r5an_", "", int64_t{0}, vt, tk4);
  const auto pre_is = [&]() -> AlVal {
    if (al_eq(xa_air_v_op_tag(init_vb), al_sym("imm-i"))) {
      return al_list(
        xa_air_mk_inst(
          al_list(al_list(bs, "i64")),
          "l.sar",
          al_list(al_list(al_sym("var"), base_vb), al_list(al_sym("imm-i"), int64_t{3})),
          nullptr,
          nullptr,
          nullptr
        ),
        xa_air_mk_inst(
          al_list(al_list(ls, "i64")),
          "l.sar",
          al_list(al_list(al_sym("var"), lim_vb), al_list(al_sym("imm-i"), int64_t{3})),
          nullptr,
          nullptr,
          nullptr
        ),
        xa_air_mk_inst(
          al_list(al_list(in, "i64")),
          "l.add",
          al_list(
            al_list(al_sym("var"), bs),
            al_list(al_sym("imm-i"), al_div(xa_air_v_op_arg1(init_vb), int64_t{8}))
          ),
          nullptr,
          nullptr,
          nullptr
        ),
        xa_air_mk_inst(
          al_list(al_list(ln, "i64")),
          "l.add",
          al_list(al_list(al_sym("var"), bs), al_list(al_sym("var"), ls)),
          nullptr,
          nullptr,
          nullptr
        )
      );
    } else {
      return al_list(
        xa_air_mk_inst(
          al_list(al_list(bs, "i64")),
          "l.sar",
          al_list(al_list(al_sym("var"), base_vb), al_list(al_sym("imm-i"), int64_t{3})),
          nullptr,
          nullptr,
          nullptr
        ),
        xa_air_mk_inst(
          al_list(al_list(is, "i64")),
          "l.sar",
          al_list(init_vb, al_list(al_sym("imm-i"), int64_t{3})),
          nullptr,
          nullptr,
          nullptr
        ),
        xa_air_mk_inst(
          al_list(al_list(ls, "i64")),
          "l.sar",
          al_list(al_list(al_sym("var"), lim_vb), al_list(al_sym("imm-i"), int64_t{3})),
          nullptr,
          nullptr,
          nullptr
        ),
        xa_air_mk_inst(
          al_list(al_list(in, "i64")),
          "l.add",
          al_list(al_list(al_sym("var"), bs), al_list(al_sym("var"), is)),
          nullptr,
          nullptr,
          nullptr
        ),
        xa_air_mk_inst(
          al_list(al_list(ln, "i64")),
          "l.add",
          al_list(al_list(al_sym("var"), bs), al_list(al_sym("var"), ls)),
          nullptr,
          nullptr,
          nullptr
        )
      );
    }
  }();
  const auto b1 = xa_air_r5ai_rw_blks(
    blks,
    int64_t{0},
    nb,
    pre_id,
    hnm,
    k,
    ivnm,
    in,
    ln,
    pre_is,
    add_m,
    cmp_m,
    inc_m,
    sars,
    nullptr
  );
  const auto sub_m = xa_air_r5ai_build_sub(al_map_keys(sars), ivnm, AlMap{});
  const auto b2 = xa_air_r5_sub_blks(b1, int64_t{0}, nb, sub_m, nullptr);
  return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, b2));
}

// local
[[nodiscard]] AlVal xa_air_r5ai_rw_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, int64_t pre_id, auto hnm, int64_t k, auto ivnm, auto in, auto ln, auto pre_is, auto add_m, auto cmp_m, auto inc_m, auto sars, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto iv1 = xa_air_r5ai_rw_iv(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      ivnm,
      ln,
      add_m,
      cmp_m,
      inc_m,
      sars,
      nullptr
    );
    const auto iv2 = [&]() -> AlVal {
      if (b == pre_id) {
        return xa_air_list_to_vec(
          xa_append_fast(
            al_reverse(xa_air_opt_gvn_prefix(iv1, int64_t{0}, al_len(iv1), nullptr)),
            pre_is
          )
        );
      } else {
        return iv1;
      }
    }();
    const auto tm1 = [&]() -> AlVal {
      if ((b == pre_id) && (!al_is_null(tm))) {
        return xa_air_mk_term(
          xa_air_term_op(tm),
          xa_air_r5ai_rw_pre_ops(xa_air_term_args(tm), hnm, k, in, nullptr),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      } else {
        return tm;
      }
    }();
    return xa_air_r5ai_rw_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      pre_id,
      hnm,
      k,
      ivnm,
      in,
      ln,
      pre_is,
      add_m,
      cmp_m,
      inc_m,
      sars,
      al_cons(xa_air_mk_blk(
        b,
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        iv2,
        tm1,
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Collect all entry & block params carrying `(fix)` + `(range lo hi)` within `[-2^45, 2^45]` (safe under `8*(base+lim)`!).
// local
[[nodiscard]] AlVal xa_air_r5ai_collect_rfix(std::vector<AlVal> blks, int64_t b, int64_t nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    return xa_air_r5ai_collect_rfix(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_r5ai_crf_ps(xa_air_blk_params(al_vec_ref(blks, b)), m)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ai_crf_ps(auto ps, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    const auto p = al_head(ps);
    const auto m1 = al_if(al_truthy(xa_air_r5ua_ranged_fix_p(p)), [&]() { return al_put(m, xa_air_v_param_name(p), true); }, [&]() { return m; });
    return xa_air_r5ai_crf_ps(al_tail(ps), m1);
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ai_rounds(auto fn, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{3}) ||
      (!(al_truthy(xa_air_r5_has_lh_p(blks, int64_t{0}, nb)))) ||
      (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto rpo = al_nth(int64_t{1}, pri);
      const auto idom = al_nth(int64_t{2}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return fn;
      } else {
        const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
        const auto pc = xa_air_opt_l_dp_pred_counts(blks, int64_t{0}, nb, bi, AlMap{});
        const auto uc_m = xa_air_r5_uc_blks(blks, int64_t{0}, nb, AlMap{});
        const auto db_m = xa_air_r5ca_def_blks(blks, int64_t{0}, nb, AlMap{});
        const auto rfix_m = xa_air_r5ai_collect_rfix(blks, int64_t{0}, nb, AlMap{});
        const auto rfv_m = xa_air_r5ai_rfix_rpo(
          rpo,
          blks,
          xa_air_fn_valtbl(fn),
          rfix_m,
          AlMap{},
          AlMap{},
          AlMap{},
          AlMap{}
        );
        const auto fix_m = xa_air_r5sb_fix_params(blks, int64_t{0}, nb, AlMap{});
        const auto fixv_m = xa_air_r5ai_rfix_rpo(
          rpo,
          blks,
          xa_air_fn_valtbl(fn),
          fix_m,
          AlMap{},
          AlMap{},
          AlMap{},
          AlMap{}
        );
        const auto hit = xa_air_r5ai_find(fn, blks, int64_t{0}, nb, bi, pc, idom, it, uc_m, db_m, rfv_m, fixv_m);
        if (al_is_null(hit)) {
          return fn;
        } else {
          return xa_air_r5ai_rounds(xa_air_r5ai_apply(fn, blks, nb, hit), al_fx_sub(rem, int64_t{1}));
        }
      }
    }
  }
}

/// Hoist loop-invariant `i64` (factless) or `val` (non-owning, facts covered by `init`!) loop-header params:
/// requires `init != pnm`, `idb != b` (strictly defined outside `H`), `dom(idb, pre-id)`, `dom(pre-id, b)`, and `r2u-facts-clean-p`.
// local
[[nodiscard]] AlVal xa_air_r5ai_inv_val_safe_p(auto p, auto init, auto vt) {
  const auto pfs = xa_air_v_param_facts(p);
  const auto ifs = xa_air_v_val_facts(init, vt);
  return al_and(
    xa_air_opt_ll_params_ok_p(al_list(p)),
    [&]() -> AlVal {
      return al_and(
        xa_air_opt_ll_params_ok_p(al_list(al_list(init, "val", ifs))),
        [&]() -> AlVal {
          return xa_air_opt_ll_facts_cover_p(pfs, ifs);
        }
      );
    }
  );
}

// local
[[nodiscard]] AlVal xa_air_r5ai_inv_find_ps(auto fn, std::vector<AlVal> blks, int64_t b, int64_t nb, auto bnm, auto ps, int64_t k, auto idom, auto db_m) {
  if (al_is_null(ps)) {
    return nullptr;
  } else {
    const auto p = al_head(ps);
    const auto pnm = xa_air_v_param_name(p);
    const auto ty = al_str(xa_air_v_param_type(p));
    const auto vt = xa_air_fn_valtbl(fn);
    const auto ty_ok = ((al_equal(ty, "i64") && (xa_list_len(p) < int64_t{3})) || al_equal(ty, "val"));
    if (al_truthy(ty_ok) &&
      al_truthy(xa_air_r2u_facts_clean_p(fn, blks, al_put(AlMap{}, pnm, true)))) {
      const auto ip = xa_air_r5ub_inv_pre(blks, int64_t{0}, nb, b, bnm, k, pnm, idom, nullptr);
      if ((!al_is_null(ip)) &&
        (!(al_eq(ip, al_sym("bad")))) &&
        (!(al_equal(al_tail(ip), pnm))) &&
        al_equal(al_str(xa_air_v_op_type(al_list(al_sym("var"), al_tail(ip)), vt)), ty) &&
        (al_equal(ty, "i64") || al_truthy(xa_air_r5ai_inv_val_safe_p(p, al_tail(ip), vt))) &&
        al_truthy(xa_air_r1_dom_p(al_head(ip), b, idom, nb)) &&
        al_truthy([&]() -> AlVal {
          const auto idb = al_get(db_m, al_tail(ip));
          return al_and(
            (!al_is_null(idb)),
            [&]() -> AlVal {
              return al_and(
                (!(idb == b)),
                [&]() -> AlVal {
                  return xa_air_r1_dom_p(idb, al_head(ip), idom, nb);
                }
              );
            }
          );
        }())) {
        return al_list(b, k, pnm, al_tail(ip));
      } else {
        return xa_air_r5ai_inv_find_ps(
          fn,
          blks,
          b,
          nb,
          bnm,
          al_tail(ps),
          al_fx_add(k, int64_t{1}),
          idom,
          db_m
        );
      }
    } else {
      return xa_air_r5ai_inv_find_ps(
        fn,
        blks,
        b,
        nb,
        bnm,
        al_tail(ps),
        al_fx_add(k, int64_t{1}),
        idom,
        db_m
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ai_inv_find(auto fn, std::vector<AlVal> blks, int64_t b, int64_t nb, auto idom, auto it, auto db_m) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto at = xa_air_blk_attrs(blk);
    const auto bnm = al_str(xa_air_blk_name(blk));
    if ((b == int64_t{0}) ||
      (!(al_truthy(xa_air_v_has_attr_p(at, "loop-header")))) ||
      al_truthy(xa_air_v_has_attr_p(at, "handler")) ||
      al_has(it, bnm)) {
      return xa_air_r5ai_inv_find(fn, blks, al_fx_add(b, int64_t{1}), nb, idom, it, db_m);
    } else {
      const auto hit = xa_air_r5ai_inv_find_ps(
        fn,
        blks,
        b,
        nb,
        bnm,
        xa_air_blk_params(blk),
        int64_t{0},
        idom,
        db_m
      );
      if (!al_is_null(hit)) {
        return hit;
      } else {
        return xa_air_r5ai_inv_find(fn, blks, al_fx_add(b, int64_t{1}), nb, idom, it, db_m);
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ai_inv_drop_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, int64_t hbid, auto hnm, int64_t k, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto nps = al_if((b == hbid), [&]() { return xa_air_r4d2_drop_nth(xa_air_blk_params(blk), k, int64_t{0}, nullptr); }, [&]() { return xa_air_blk_params(blk); });
    const auto ntm = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return nullptr;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(tm),
          xa_air_r5ub_drop_k_ops(xa_air_term_args(tm), hnm, k, nullptr),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      }
    }();
    return xa_air_r5ai_inv_drop_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      hbid,
      hnm,
      k,
      al_cons(xa_air_mk_blk(
        b,
        xa_air_blk_name(blk),
        nps,
        xa_air_blk_insts(blk),
        ntm,
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ai_inv_rounds(auto fn, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{2}) ||
      (!(al_truthy(xa_air_r5_has_lh_p(blks, int64_t{1}, nb)))) ||
      (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto rpo = al_nth(int64_t{1}, pri);
      const auto idom = al_nth(int64_t{2}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return fn;
      } else {
        const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
        const auto db_m = xa_air_r5ca_def_blks(blks, int64_t{0}, nb, AlMap{});
        const auto hit = xa_air_r5ai_inv_find(fn, blks, int64_t{0}, nb, idom, it, db_m);
        if (al_is_null(hit)) {
          return fn;
        } else {
          const auto hbid = al_nth(int64_t{0}, hit);
          const auto hnm = al_str(xa_air_blk_name(al_vec_ref(blks, hbid)));
          const auto b1 = xa_air_r5ai_inv_drop_blks(
            blks,
            int64_t{0},
            nb,
            hbid,
            hnm,
            al_nth(int64_t{1}, hit),
            nullptr
          );
          const auto b2 = xa_air_r5_sub_blks(
            b1,
            int64_t{0},
            nb,
            al_put(AlMap{}, al_nth(int64_t{2}, hit), al_list(al_sym("var"), al_nth(int64_t{3}, hit))),
            nullptr
          );
          return xa_air_r5ai_inv_rounds(xa_air_opt_rebuild_fn(fn, b2), al_fx_sub(rem, int64_t{1}));
        }
      }
    }
  }
}

/// Hoist & CSE `(l.val.bits p)` for `(fix)` entry params `p` (`b0` params with 0 backedges to `b0`!) into `b0`
/// (100% GC-safe because `(fix)` is a non-heap immediate!), guaranteeing identical SSA `base-vb`/`lim-vb` across preheader & loop!
// local
[[nodiscard]] AlVal xa_air_r5ai_eb_fix_ps(auto ps, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    const auto p = al_head(ps);
    const auto pnm = xa_air_v_param_name(p);
    const auto ty = al_str(xa_air_v_param_type(p));
    const auto ok = al_and(
      al_equal(ty, "val"),
      [&]() -> AlVal {
        return al_and(
          (xa_list_len(p) >= int64_t{3}),
          [&]() -> AlVal {
            return xa_air_r5sb_has_fix_p(al_nth(int64_t{2}, p));
          }
        );
      }
    );
    return xa_air_r5ai_eb_fix_ps(
      al_tail(ps),
      al_if(al_truthy(ok), [&]() { return al_put(m, pnm, true); }, [&]() { return m; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ai_eb_scan_iv(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto fp_m, auto fn, std::vector<AlVal> blks, auto b0_m, auto sub_m, auto drop_m, auto need_m) {
  if (i >= n) {
    return al_list(b0_m, sub_m, drop_m, need_m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d = xa_air_r4_one_dst(ins);
    const auto as = xa_air_inst_args(ins);
    if ((!al_is_null(d)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      al_equal(al_str(xa_air_inst_op(ins)), "l.val.bits") &&
      (xa_list_len(as) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_has(fp_m, xa_air_v_op_arg1(al_head(as)))) {
      const auto pnm = xa_air_v_op_arg1(al_head(as));
      const auto b0d = al_get(b0_m, pnm);
      if ((b == int64_t{0}) && al_is_null(b0d)) {
        return xa_air_r5ai_eb_scan_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          fp_m,
          fn,
          blks,
          al_put(b0_m, pnm, d),
          sub_m,
          drop_m,
          need_m
        );
      } else if ((!al_is_null(b0d)) &&
        al_truthy(xa_air_r2u_facts_clean_p(fn, blks, al_put(AlMap{}, d, true)))) {
        return xa_air_r5ai_eb_scan_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          fp_m,
          fn,
          blks,
          b0_m,
          al_put(sub_m, d, al_list(al_sym("var"), b0d)),
          al_put(drop_m, d, true),
          need_m
        );
      } else if (al_is_null(b0d) &&
        (b > int64_t{0}) &&
        al_truthy(xa_air_r2u_facts_clean_p(fn, blks, al_put(AlMap{}, d, true)))) {
        return xa_air_r5ai_eb_scan_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          fp_m,
          fn,
          blks,
          b0_m,
          sub_m,
          drop_m,
          al_put(need_m, pnm, al_cons(d, al_get(need_m, pnm)))
        );
      } else {
        return xa_air_r5ai_eb_scan_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          fp_m,
          fn,
          blks,
          b0_m,
          sub_m,
          drop_m,
          need_m
        );
      }
    } else {
      return xa_air_r5ai_eb_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        fp_m,
        fn,
        blks,
        b0_m,
        sub_m,
        drop_m,
        need_m
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ai_eb_scan_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto fp_m, auto fn, auto b0_m, auto sub_m, auto drop_m, auto need_m) {
  if (b >= nb) {
    return al_list(sub_m, drop_m, need_m);
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, b));
    const auto r = xa_air_r5ai_eb_scan_iv(
      iv,
      int64_t{0},
      al_len(iv),
      b,
      fp_m,
      fn,
      blks,
      b0_m,
      sub_m,
      drop_m,
      need_m
    );
    return xa_air_r5ai_eb_scan_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      fp_m,
      fn,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ai_eb_bind_ds(auto ds, auto nv, auto sub_m, auto drop_m) {
  if (al_is_null(ds)) {
    return al_cons(sub_m, drop_m);
  } else {
    return xa_air_r5ai_eb_bind_ds(
      al_tail(ds),
      nv,
      al_put(sub_m, al_head(ds), al_list(al_sym("var"), nv)),
      al_put(drop_m, al_head(ds), true)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ai_eb_add_need(auto ks, auto need_m, auto vt, auto tk, auto sub_m, auto drop_m, auto h_is) {
  if (al_is_null(ks)) {
    return al_list(sub_m, drop_m, al_reverse(h_is));
  } else {
    const auto pnm = al_head(ks);
    const auto ds = al_get(need_m, pnm);
    if (al_is_null(ds) || al_is_null(al_tail(ds))) {
      return xa_air_r5ai_eb_add_need(al_tail(ks), need_m, vt, tk, sub_m, drop_m, h_is);
    } else {
      const auto nv = xa_air_opt_loop_fresh_blk("_r6ev_", "", int64_t{0}, vt, tk);
      const auto ni = xa_air_mk_inst(
        al_list(al_list(nv, "i64")),
        "l.val.bits",
        al_list(al_list(al_sym("var"), pnm)),
        nullptr,
        nullptr,
        nullptr
      );
      const auto r = xa_air_r5ai_eb_bind_ds(ds, nv, sub_m, drop_m);
      return xa_air_r5ai_eb_add_need(
        al_tail(ks),
        need_m,
        vt,
        al_put(tk, nv, true),
        al_head(r),
        al_tail(r),
        al_cons(ni, h_is)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5ai_hoist_eb_fn(auto fn) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  if ((nb < int64_t{2}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
    return fn;
  } else {
    const auto b0 = al_at_c<0>(blks);
    const auto b0nm = al_str(xa_air_blk_name(b0));
    const auto pc = xa_air_opt_l_dp_pred_counts(blks, int64_t{0}, nb, xa_air_fn_blkidx(fn), AlMap{});
    const auto fp_m = [&]() -> AlVal {
      if ([&]() -> AlVal {
        const auto c = al_get(pc, int64_t{0});
        if (al_is_null(c)) {
          return int64_t{0};
        } else {
          return c;
        }
      }() > int64_t{2}) {
        return AlMap{};
      } else {
        return xa_air_r5ai_eb_fix_ps(xa_air_blk_params(b0), AlMap{});
      }
    }();
    if (al_len(fp_m) == int64_t{0}) {
      return fn;
    } else {
      const auto sc = xa_air_r5ai_eb_scan_blks(
        blks,
        int64_t{0},
        nb,
        fp_m,
        fn,
        AlMap{},
        AlMap{},
        AlMap{},
        AlMap{}
      );
      const auto ad = xa_air_r5ai_eb_add_need(
        al_map_keys(al_nth(int64_t{2}, sc)),
        al_nth(int64_t{2}, sc),
        xa_air_fn_valtbl(fn),
        AlMap{},
        al_nth(int64_t{0}, sc),
        al_nth(int64_t{1}, sc),
        nullptr
      );
      const auto sub_m = al_nth(int64_t{0}, ad);
      const auto drop_m = al_nth(int64_t{1}, ad);
      const auto h_is = al_nth(int64_t{2}, ad);
      if (al_len(drop_m) == int64_t{0}) {
        return fn;
      } else {
        const auto b1 = xa_air_r6vl_rw_blks(blks, int64_t{0}, nb, sub_m, drop_m, nullptr);
        const auto nb0 = al_at_c<0>(b1);
        const auto iv0 = xa_air_blk_insts(nb0);
        const auto pe = xa_air_r5ua_prefix_end(iv0, int64_t{0}, al_len(iv0));
        const auto niv0 = [&]() -> AlVal {
          if (al_is_null(h_is)) {
            return iv0;
          } else {
            return xa_air_list_to_vec(
              xa_append_fast(
                al_reverse(xa_air_opt_gvn_prefix(iv0, int64_t{0}, pe, nullptr)),
                xa_append_fast(h_is, al_reverse(xa_air_opt_gvn_prefix(iv0, pe, al_len(iv0), nullptr)))
              )
            );
          }
        }();
        const auto b2 = [&]() -> AlVal {
          if (al_is_null(h_is)) {
            return b1;
          } else {
            return xa_air_r2_apply_edits(
              b1,
              int64_t{0},
              nb,
              al_put(AlMap{}, int64_t{0}, xa_air_mk_blk(
                int64_t{0},
                b0nm,
                xa_air_blk_params(nb0),
                niv0,
                xa_air_blk_term(nb0),
                xa_air_blk_attrs(nb0)
              )),
              nullptr
            );
          }
        }();
        return xa_air_opt_rebuild_fn(fn, b2);
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r5_unbox_affine_iv_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    return xa_air_r5ai_rounds(
      xa_air_r5ai_hoist_eb_fn(xa_air_r5ai_inv_rounds(fn, int64_t{6})),
      int64_t{2}
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5scu_pure_op_p(std::string op) {
  return (al_equal(op, "l.shl") ||
    al_equal(op, "l.shr") ||
    al_equal(op, "l.sar") ||
    al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.sext") ||
    al_equal(op, "l.zext") ||
    al_equal(op, "l.trunc") ||
    al_equal(op, "l.select") ||
    al_equal(op, "h.const"));
}

/// Collect `v -> blk-id` (or `'multi` if used in > 1 block) across all blocks & terminators.
// local
[[nodiscard]] AlVal xa_air_r5scu_use_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto vs = xa_air_r4jt_blk_vars(
      iv,
      int64_t{0},
      al_len(iv),
      al_if(al_is_null(tm), [&]() { return AlMap{}; }, [&]() { return xa_air_r4_collect_vars_ops(xa_air_term_args(tm), AlMap{}); })
    );
    return xa_air_r5scu_use_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_r5scu_mark_vs(al_map_keys(vs), b, m)
    );
  }
}

/// Collect `v -> list of blk-ids` (up to 4) where `v` is used across all blocks & terminators (or `'many`).
// local
[[nodiscard]] AlVal xa_air_r5scu_mark_vs(auto ks, int64_t b, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    const auto v = al_head(ks);
    const auto old = al_get(m, v);
    const auto nw = [&]() -> AlVal {
      if (al_eq(old, al_sym("many"))) {
        return al_sym("many");
      } else if (al_is_null(old)) {
        return al_list(b);
      } else if (xa_list_len(old) >= int64_t{4}) {
        return al_sym("many");
      } else {
        return al_cons(b, old);
      }
    }();
    return xa_air_r5scu_mark_vs(al_tail(ks), b, al_put(m, v, nw));
  }
}

// local
[[nodiscard]] AlVal xa_air_r5scu_all_cold_dom(auto tbs, int64_t b, std::vector<AlVal> blks, int64_t nb, auto idom) {
  if (al_is_null(tbs)) {
    return true;
  } else {
    const auto tb = al_head(tbs);
    const auto tblk = al_vec_ref(blks, tb);
    const auto tiv = xa_air_blk_insts(tblk);
    if ((!(tb == b)) &&
      al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(tblk), "cold")) &&
      (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(tblk), "handler")))) &&
      (xa_air_r5ua_prefix_end(tiv, int64_t{0}, al_len(tiv)) == int64_t{0}) &&
      al_truthy(xa_air_r1_dom_p(b, tb, idom, nb))) {
      return xa_air_r5scu_all_cold_dom(al_tail(tbs), b, blks, nb, idom);
    } else {
      return nullptr;
    }
  }
}

/// Add `(cons orig-dst ins)` into `sink-m[tb]` for every cold block `tb` in `tbs`.
// local
[[nodiscard]] AlVal xa_air_r5scu_add_sinks(auto tbs, auto ins, auto d, auto sink_m) {
  if (al_is_null(tbs)) {
    return sink_m;
  } else {
    const auto tb = al_head(tbs);
    const auto prev = al_get(sink_m, tb);
    return xa_air_r5scu_add_sinks(
      al_tail(tbs),
      ins,
      d,
      al_put(sink_m, tb, al_cons(al_cons(d, ins), al_if(al_is_null(prev), [&]() { return nullptr; }, [&]() { return prev; })))
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5scu_scan_iv(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, std::vector<AlVal> blks, int64_t nb, auto idom, auto ub_m, auto fn, auto sink_m, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }),
      sink_m,
      chg
    );
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d = xa_air_r4_one_dst(ins);
    const auto tbs = [&]() -> AlVal {
      if ((!al_is_null(d)) &&
        al_is_null(xa_air_inst_facts(ins)) &&
        al_is_null(xa_air_inst_attrs(ins)) &&
        al_truthy(xa_air_r5scu_pure_op_p(al_str(xa_air_inst_op(ins))))) {
        return al_get(ub_m, d);
      } else {
        return nullptr;
      }
    }();
    const auto ok = al_and(
      al_is_pair(tbs),
      [&]() -> AlVal {
        return al_and(
          (!(al_eq(tbs, al_sym("many")))),
          [&]() -> AlVal {
            return al_and(
              xa_air_r5scu_all_cold_dom(tbs, b, blks, nb, idom),
              [&]() -> AlVal {
                return xa_air_r2u_facts_clean_p(fn, blks, al_put(AlMap{}, d, true));
              }
            );
          }
        );
      }
    );
    if (!al_truthy(ok)) {
      return xa_air_r5scu_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        blks,
        nb,
        idom,
        ub_m,
        fn,
        sink_m,
        al_cons(ins, acc),
        chg
      );
    } else {
      return xa_air_r5scu_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        blks,
        nb,
        idom,
        ub_m,
        fn,
        xa_air_r5scu_add_sinks(tbs, ins, d, sink_m),
        acc,
        true
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5scu_rpo(auto rpo, std::vector<AlVal> blks, int64_t nb, auto idom, auto ub_m, auto fn, auto edits, auto sink_m, auto chg) {
  if (al_is_null(rpo)) {
    return al_list(edits, sink_m, chg);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blks, b);
    if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))) {
      return xa_air_r5scu_rpo(al_tail(rpo), blks, nb, idom, ub_m, fn, edits, sink_m, chg);
    } else {
      const auto iv = xa_air_blk_insts(blk);
      const auto r = xa_air_r5scu_scan_iv(
        iv,
        int64_t{0},
        al_len(iv),
        b,
        blks,
        nb,
        idom,
        ub_m,
        fn,
        sink_m,
        nullptr,
        nullptr
      );
      const auto ed1 = [&]() -> AlVal {
        if (al_truthy(al_nth(int64_t{2}, r))) {
          return al_put(edits, b, xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            al_nth(int64_t{0}, r),
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
          ));
        } else {
          return edits;
        }
      }();
      return xa_air_r5scu_rpo(
        al_tail(rpo),
        blks,
        nb,
        idom,
        ub_m,
        fn,
        ed1,
        al_nth(int64_t{1}, r),
        al_or(chg, [&]() -> AlVal { return al_nth(int64_t{2}, r); })
      );
    }
  }
}

/// Instantiate sunk instructions into cold block `b` with fresh SSA destination names (zero duplicate SSA defs across blocks!).
// local
[[nodiscard]] AlVal xa_air_r5scu_inst_sinks(auto sk, int64_t b, auto vt, auto taken, auto sm, auto acc) {
  if (al_is_null(sk)) {
    return al_list(al_reverse(acc), sm, taken);
  } else {
    const auto pr = al_head(sk);
    const auto od = al_head(pr);
    const auto ins = al_tail(pr);
    const auto dty = xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins)));
    const auto nd = xa_air_opt_loop_fresh_blk(
      "_r5sc_",
      "",
      al_fx_add(al_fx_mul(b, int64_t{64}), al_len(taken)),
      vt,
      taken
    );
    const auto as1 = xa_air_opt_subst_ops(xa_air_inst_args(ins), sm, nullptr);
    const auto ni = xa_air_mk_inst(
      al_list(al_list(nd, dty)),
      xa_air_inst_op(ins),
      as1,
      nullptr,
      xa_air_inst_src(ins),
      nullptr
    );
    return xa_air_r5scu_inst_sinks(
      al_tail(sk),
      b,
      vt,
      al_put(taken, nd, true),
      al_put(sm, od, al_list(al_sym("var"), nd)),
      al_cons(ni, acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r5scu_apply_sinks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto sink_m, auto vt, auto taken, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto sk = al_get(sink_m, b);
    if (al_is_null(sk)) {
      return xa_air_r5scu_apply_sinks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        sink_m,
        vt,
        taken,
        al_cons(blk, acc)
      );
    } else {
      const auto ir = xa_air_r5scu_inst_sinks(al_reverse(sk), b, vt, taken, AlMap{}, nullptr);
      const auto sis = al_nth(int64_t{0}, ir);
      const auto sm = al_nth(int64_t{1}, ir);
      const auto tk1 = al_nth(int64_t{2}, ir);
      const auto iv0 = xa_air_r2rl_sub_insts(xa_air_blk_insts(blk), sm);
      const auto n0 = al_len(iv0);
      const auto tm0 = xa_air_blk_term(blk);
      const auto tm1 = [&]() -> AlVal {
        if (al_is_null(tm0)) {
          return nullptr;
        } else {
          return xa_air_mk_term(
            xa_air_term_op(tm0),
            xa_air_opt_subst_ops(xa_air_term_args(tm0), sm, nullptr),
            xa_air_term_src(tm0),
            xa_air_term_attrs(tm0)
          );
        }
      }();
      const auto pe = xa_air_r5ua_prefix_end(iv0, int64_t{0}, n0);
      const auto pre = al_reverse(xa_air_opt_gvn_prefix(iv0, int64_t{0}, pe, nullptr));
      const auto tail = al_reverse(xa_air_opt_gvn_prefix(iv0, pe, n0, nullptr));
      const auto iv1 = xa_air_list_to_vec(xa_append_fast(pre, xa_append_fast(sis, tail)));
      const auto nbk = xa_air_mk_blk(
        b,
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        iv1,
        tm1,
        xa_air_blk_attrs(blk)
      );
      return xa_air_r5scu_apply_sinks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        sink_m,
        vt,
        tk1,
        al_cons(nbk, acc)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r5scu_rounds(auto fn, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{2}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto rpo = al_nth(int64_t{1}, pri);
      const auto idom = al_nth(int64_t{2}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return fn;
      } else {
        const auto ub_m = xa_air_r5scu_use_blks(blks, int64_t{0}, nb, AlMap{});
        const auto r = xa_air_r5scu_rpo(rpo, blks, nb, idom, ub_m, fn, AlMap{}, AlMap{}, nullptr);
        if (!(al_truthy(al_nth(int64_t{2}, r)))) {
          return fn;
        } else {
          const auto b1 = xa_air_r2_apply_edits(blks, int64_t{0}, nb, al_nth(int64_t{0}, r), nullptr);
          const auto b2 = xa_air_r5scu_apply_sinks(
            b1,
            int64_t{0},
            nb,
            al_nth(int64_t{1}, r),
            vt,
            AlMap{},
            nullptr
          );
          return xa_air_r5scu_rounds(xa_air_opt_rebuild_fn(fn, b2), al_fx_sub(rem, int64_t{1}));
        }
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r5_sink_cold_use_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    return xa_air_r5scu_rounds(fn, int64_t{3});
  }
}

// local
[[nodiscard]] AlVal xa_air_r6vl_fixed_vec_p(auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "kind") &&
    al_is_pair(al_tail(al_head(fs))) &&
    al_truthy([&]() -> AlVal {
      const auto k = al_str(al_nth(int64_t{1}, al_head(fs)));
      return (al_equal(k, "i64-vec") ||
        al_equal(k, "i32-vec") ||
        al_equal(k, "f64-vec") ||
        al_equal(k, "f32-vec"));
    }())) {
    return true;
  } else {
    return xa_air_r6vl_fixed_vec_p(al_tail(fs));
  }
}

// local
[[nodiscard]] AlVal xa_air_r6vl_len_k(auto fs) {
  const auto lf = xa_air_r3lp_len_fact(fs);
  if (al_is_pair(lf) &&
    al_is_pair(al_tail(lf)) &&
    al_truthy(xa_air_s3_fixnum_p(al_head(al_tail(lf)))) &&
    (al_head(al_tail(lf)) >= int64_t{0})) {
    return al_head(al_tail(lf));
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r6vl_scan_iv(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto vt, auto fn, std::vector<AlVal> blks, int64_t nb, auto idom, auto len_m, auto sub_m, auto drop_m) {
  if (i >= n) {
    return al_list(len_m, sub_m, drop_m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if ((!al_is_null(d)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      al_equal(op, "l.load") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), int64_t{3})) {
      const auto v = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto fs = xa_air_v_val_facts(v, vt);
      const auto lk = al_if(al_truthy(xa_air_dp_packed_vec_kind_p(fs)), [&]() { return xa_air_r6vl_len_k(fs); }, [&]() { return nullptr; });
      const auto prev = al_if(al_truthy(xa_air_r6vl_fixed_vec_p(fs)), [&]() { return al_get(len_m, v); }, [&]() { return nullptr; });
      if ((!al_is_null(lk)) &&
        al_truthy(xa_air_r2u_facts_clean_p(fn, blks, al_put(AlMap{}, d, true)))) {
        return xa_air_r6vl_scan_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          vt,
          fn,
          blks,
          nb,
          idom,
          len_m,
          al_put(sub_m, d, al_list(al_sym("imm-i"), lk)),
          al_put(drop_m, d, true)
        );
      } else if ((!al_is_null(prev)) &&
        al_truthy(xa_air_r1_dom_p(al_head(prev), b, idom, nb)) &&
        al_truthy(xa_air_r2u_facts_clean_p(fn, blks, al_put(AlMap{}, d, true)))) {
        return xa_air_r6vl_scan_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          vt,
          fn,
          blks,
          nb,
          idom,
          len_m,
          al_put(sub_m, d, al_list(al_sym("var"), al_tail(prev))),
          al_put(drop_m, d, true)
        );
      } else if (al_is_null(prev) && al_truthy(xa_air_r6vl_fixed_vec_p(fs))) {
        return xa_air_r6vl_scan_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          vt,
          fn,
          blks,
          nb,
          idom,
          al_put(len_m, v, al_cons(b, d)),
          sub_m,
          drop_m
        );
      } else {
        return xa_air_r6vl_scan_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          vt,
          fn,
          blks,
          nb,
          idom,
          len_m,
          sub_m,
          drop_m
        );
      }
    } else {
      return xa_air_r6vl_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        vt,
        fn,
        blks,
        nb,
        idom,
        len_m,
        sub_m,
        drop_m
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r6vl_scan_rpo(auto rpo, std::vector<AlVal> blks, int64_t nb, auto vt, auto fn, auto idom, auto len_m, auto sub_m, auto drop_m) {
  if (al_is_null(rpo)) {
    return al_cons(sub_m, drop_m);
  } else {
    const auto b = al_head(rpo);
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, b));
    const auto r = xa_air_r6vl_scan_iv(
      iv,
      int64_t{0},
      al_len(iv),
      b,
      vt,
      fn,
      blks,
      nb,
      idom,
      len_m,
      sub_m,
      drop_m
    );
    return xa_air_r6vl_scan_rpo(
      al_tail(rpo),
      blks,
      nb,
      vt,
      fn,
      idom,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r6vl_sub_op(auto o, auto sub_m) {
  const auto tg = xa_air_v_op_tag(o);
  if (al_eq(tg, al_sym("var")) && al_has(sub_m, xa_air_v_op_arg1(o))) {
    return al_get(sub_m, xa_air_v_op_arg1(o));
  } else if (al_eq(tg, al_sym("blk-ref"))) {
    return al_list(
      al_sym("blk-ref"),
      xa_air_v_op_arg1(o),
      xa_air_r6vl_sub_ops(xa_air_v_op_arg2(o), sub_m, nullptr)
    );
  } else if (al_eq(tg, al_sym("sw-arm"))) {
    const auto a2 = xa_air_v_op_arg2(o);
    return al_list(
      al_sym("sw-arm"),
      xa_air_v_op_arg1(o),
      [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(a2), al_sym("blk-ref"))) {
          return al_list(
            al_sym("blk-ref"),
            xa_air_v_op_arg1(a2),
            xa_air_r6vl_sub_ops(xa_air_v_op_arg2(a2), sub_m, nullptr)
          );
        } else {
          return a2;
        }
      }()
    );
  } else {
    return o;
  }
}

// local
[[nodiscard]] AlVal xa_air_r6vl_sub_ops(auto ops, auto sub_m, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    return xa_air_r6vl_sub_ops(
      al_tail(ops),
      sub_m,
      al_cons(xa_air_r6vl_sub_op(al_head(ops), sub_m), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r6vl_fold_ins(auto ins) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto as = xa_air_inst_args(ins);
  const auto ds = xa_air_inst_dsts(ins);
  const auto d = xa_air_r4_one_dst(ins);
  if (al_is_null(d) ||
    (!al_is_null(xa_air_inst_facts(ins))) ||
    (!(xa_list_len(as) == int64_t{2})) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-i")))) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")))) ||
    (!(al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{0}, as)))))) ||
    (!(al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as))))))) {
    return ins;
  } else if (al_equal(op, "l.ult") &&
    (xa_air_v_op_arg1(al_nth(int64_t{0}, as)) >= int64_t{0}) &&
    (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{0})) {
    const auto ok = (xa_air_v_op_arg1(al_nth(int64_t{0}, as)) < xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
    return xa_air_mk_inst(
      ds,
      "l.eq",
      al_list(
        al_list(al_sym("imm-i"), (al_truthy(ok) ? int64_t{0} : int64_t{1})),
        al_list(al_sym("imm-i"), int64_t{0})
      ),
      nullptr,
      xa_air_inst_src(ins),
      xa_air_inst_attrs(ins)
    );
  } else if (al_equal(op, "l.uge") &&
    (xa_air_v_op_arg1(al_nth(int64_t{0}, as)) >= int64_t{0}) &&
    (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{0})) {
    const auto ok = (xa_air_v_op_arg1(al_nth(int64_t{0}, as)) >= xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
    return xa_air_mk_inst(
      ds,
      "l.eq",
      al_list(
        al_list(al_sym("imm-i"), (al_truthy(ok) ? int64_t{0} : int64_t{1})),
        al_list(al_sym("imm-i"), int64_t{0})
      ),
      nullptr,
      xa_air_inst_src(ins),
      xa_air_inst_attrs(ins)
    );
  } else {
    return ins;
  }
}

// local
[[nodiscard]] AlVal xa_air_r6vl_rw_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto sub_m, auto drop_m, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d = xa_air_r4_one_dst(ins);
    if ((!al_is_null(d)) && al_has(drop_m, d)) {
      return xa_air_r6vl_rw_iv(iv, al_fx_add(i, int64_t{1}), n, sub_m, drop_m, acc);
    } else {
      const auto ni = xa_air_r6vl_fold_ins(
        xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          xa_air_inst_op(ins),
          xa_air_r6vl_sub_ops(xa_air_inst_args(ins), sub_m, nullptr),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        )
      );
      return xa_air_r6vl_rw_iv(iv, al_fx_add(i, int64_t{1}), n, sub_m, drop_m, al_cons(ni, acc));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r6vl_rw_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto sub_m, auto drop_m, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto niv = xa_air_r6vl_rw_iv(iv, int64_t{0}, al_len(iv), sub_m, drop_m, nullptr);
    const auto ntm = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return nullptr;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(tm),
          xa_air_r6vl_sub_ops(xa_air_term_args(tm), sub_m, nullptr),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      }
    }();
    return xa_air_r6vl_rw_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      sub_m,
      drop_m,
      al_cons(xa_air_mk_blk(
        b,
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        niv,
        ntm,
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

[[nodiscard]] AlVal xa_air_opt_r6_vec_len_opt_fn_ex(auto fn, auto lp_m) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{1}) ||
      (!(al_truthy(xa_air_r5_has_lenload_p(blks, int64_t{0}, nb)))) ||
      (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb)))) ||
      (!(al_truthy(xa_air_r3lp_fn_hdr_safe_p(fn, blks, nb, lp_m))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto rpo = al_nth(int64_t{1}, pri);
      const auto idom = al_nth(int64_t{2}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return fn;
      } else {
        const auto r = xa_air_r6vl_scan_rpo(rpo, blks, nb, vt, fn, idom, AlMap{}, AlMap{}, AlMap{});
        if (al_len(al_tail(r)) == int64_t{0}) {
          return fn;
        } else {
          return xa_air_r2j_loop(
            xa_air_opt_l_fn_core(
              xa_air_opt_rebuild_fn(
                fn,
                xa_air_r6vl_rw_blks(blks, int64_t{0}, nb, al_head(r), al_tail(r), nullptr)
              )
            ),
            int64_t{16}
          );
        }
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r6_vec_len_opt_fn(auto fn) {
  return xa_air_opt_r6_vec_len_opt_fn_ex(fn, AlMap{});
}

// local
[[nodiscard]] AlVal xa_air_r6us_scan_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto vt, auto s32_m, auto sh3_m, auto sh6_m, auto add6_m, auto sub3_m, auto sub3k_m) {
  if (i >= n) {
    return al_list(s32_m, sh3_m, sh6_m, add6_m, sub3_m, sub3k_m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if (al_is_null(d)) {
      return xa_air_r6us_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        s32_m,
        sh3_m,
        sh6_m,
        add6_m,
        sub3_m,
        sub3k_m
      );
    } else if ((al_equal(op, "l.sext") || al_equal(op, "l.zext")) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{1}, as), vt)), "i32")) {
      return xa_air_r6us_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        al_put(s32_m, d, true),
        sh3_m,
        sh6_m,
        add6_m,
        sub3_m,
        sub3k_m
      );
    } else if (al_equal(op, "l.shl") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_has(s32_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
      const auto x = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      if (al_equal(k, int64_t{3})) {
        return xa_air_r6us_scan_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          s32_m,
          al_put(sh3_m, d, x),
          sh6_m,
          add6_m,
          sub3_m,
          sub3k_m
        );
      } else if (al_equal(k, int64_t{6})) {
        return xa_air_r6us_scan_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          s32_m,
          sh3_m,
          al_put(sh6_m, d, x),
          add6_m,
          sub3_m,
          sub3k_m
        );
      } else {
        return xa_air_r6us_scan_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          s32_m,
          sh3_m,
          sh6_m,
          add6_m,
          sub3_m,
          sub3k_m
        );
      }
    } else if ((al_equal(op, "l.add") || al_equal(op, "l.sub")) && (xa_list_len(as) == int64_t{2})) {
      const auto a0 = al_nth(int64_t{0}, as);
      const auto a1 = al_nth(int64_t{1}, as);
      if (al_equal(op, "l.add") &&
        al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
        al_has(sh6_m, xa_air_v_op_arg1(a0)) &&
        al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1))) &&
        (xa_air_v_op_arg1(a1) >= int64_t{-8388608}) &&
        (xa_air_v_op_arg1(a1) <= int64_t{8388608}) &&
        ((xa_air_v_op_arg1(a1) & int64_t{7}) == int64_t{0})) {
        return xa_air_r6us_scan_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          s32_m,
          sh3_m,
          sh6_m,
          al_put(add6_m, d, al_cons(al_get(sh6_m, xa_air_v_op_arg1(a0)), al_div(xa_air_v_op_arg1(a1), int64_t{8}))),
          sub3_m,
          sub3k_m
        );
      } else if (al_equal(op, "l.add") &&
        al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
        al_has(sh6_m, xa_air_v_op_arg1(a1)) &&
        al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0))) &&
        (xa_air_v_op_arg1(a0) >= int64_t{-8388608}) &&
        (xa_air_v_op_arg1(a0) <= int64_t{8388608}) &&
        ((xa_air_v_op_arg1(a0) & int64_t{7}) == int64_t{0})) {
        return xa_air_r6us_scan_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          s32_m,
          sh3_m,
          sh6_m,
          al_put(add6_m, d, al_cons(al_get(sh6_m, xa_air_v_op_arg1(a1)), al_div(xa_air_v_op_arg1(a0), int64_t{8}))),
          sub3_m,
          sub3k_m
        );
      } else if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
        al_has(sh3_m, xa_air_v_op_arg1(a0)) &&
        al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
        al_has(sh3_m, xa_air_v_op_arg1(a1))) {
        return xa_air_r6us_scan_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          s32_m,
          sh3_m,
          sh6_m,
          add6_m,
          al_put(sub3_m, d, al_list(op, al_get(sh3_m, xa_air_v_op_arg1(a0)), al_get(sh3_m, xa_air_v_op_arg1(a1)))),
          sub3k_m
        );
      } else if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
        al_has(sh3_m, xa_air_v_op_arg1(a0)) &&
        al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1))) &&
        (xa_air_v_op_arg1(a1) >= int64_t{-8388608}) &&
        (xa_air_v_op_arg1(a1) <= int64_t{8388608}) &&
        ((xa_air_v_op_arg1(a1) & int64_t{7}) == int64_t{0})) {
        const auto k = al_div(xa_air_v_op_arg1(a1), int64_t{8});
        return xa_air_r6us_scan_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          s32_m,
          sh3_m,
          sh6_m,
          add6_m,
          sub3_m,
          al_put(sub3k_m, d, al_cons(al_get(sh3_m, xa_air_v_op_arg1(a0)), al_if(al_equal(op, "l.sub"), [&]() { return k; }, [&]() { return al_fx_sub(int64_t{0}, k); })))
        );
      } else if (al_equal(op, "l.add") &&
        al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
        al_has(sh3_m, xa_air_v_op_arg1(a1)) &&
        al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0))) &&
        (xa_air_v_op_arg1(a0) >= int64_t{-8388608}) &&
        (xa_air_v_op_arg1(a0) <= int64_t{8388608}) &&
        ((xa_air_v_op_arg1(a0) & int64_t{7}) == int64_t{0})) {
        return xa_air_r6us_scan_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          s32_m,
          sh3_m,
          sh6_m,
          add6_m,
          sub3_m,
          al_put(sub3k_m, d, al_cons(al_get(sh3_m, xa_air_v_op_arg1(a1)), al_fx_sub(int64_t{0}, al_div(xa_air_v_op_arg1(a0), int64_t{8}))))
        );
      } else {
        return xa_air_r6us_scan_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          s32_m,
          sh3_m,
          sh6_m,
          add6_m,
          sub3_m,
          sub3k_m
        );
      }
    } else {
      return xa_air_r6us_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        s32_m,
        sh3_m,
        sh6_m,
        add6_m,
        sub3_m,
        sub3k_m
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r6us_scan_rpo(auto rpo, std::vector<AlVal> blks, auto vt, auto s32_m, auto sh3_m, auto sh6_m, auto add6_m, auto sub3_m, auto sub3k_m) {
  if (al_is_null(rpo)) {
    return al_list(add6_m, sub3_m, sub3k_m);
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, al_head(rpo)));
    const auto r = xa_air_r6us_scan_iv(
      iv,
      int64_t{0},
      al_len(iv),
      vt,
      s32_m,
      sh3_m,
      sh6_m,
      add6_m,
      sub3_m,
      sub3k_m
    );
    return xa_air_r6us_scan_rpo(
      al_tail(rpo),
      blks,
      vt,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r),
      al_nth(int64_t{4}, r),
      al_nth(int64_t{5}, r)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r6us_rw_iv(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, int64_t nb, auto idom, auto db_m, auto vt, auto add6_m, auto sub3_m, auto sub3k_m, auto tk, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }),
      tk,
      chg
    );
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if (al_is_null(d) ||
      (!al_is_null(xa_air_inst_facts(ins))) ||
      (!(xa_list_len(as) == int64_t{2}))) {
      return xa_air_r6us_rw_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        nb,
        idom,
        db_m,
        vt,
        add6_m,
        sub3_m,
        sub3k_m,
        tk,
        al_cons(ins, acc),
        chg
      );
    } else if (al_equal(op, "l.sar") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3}) &&
      al_has(add6_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
      al_truthy([&]() -> AlVal {
        const auto pr = al_get(add6_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
        const auto xdb = al_get(db_m, al_head(pr));
        return al_and((!al_is_null(xdb)), [&]() -> AlVal { return xa_air_r1_dom_p(xdb, b, idom, nb); });
      }())) {
      const auto pr = al_get(add6_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
      const auto snm = xa_air_opt_loop_fresh_blk("_r6s3_", "", int64_t{0}, vt, tk);
      const auto si = xa_air_mk_inst(
        al_list(al_list(snm, "i64")),
        "l.shl",
        al_list(al_list(al_sym("var"), al_head(pr)), al_list(al_sym("imm-i"), int64_t{3})),
        nullptr,
        nullptr,
        nullptr
      );
      const auto ai = xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        "l.add",
        al_list(al_list(al_sym("var"), snm), al_list(al_sym("imm-i"), al_tail(pr))),
        nullptr,
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      return xa_air_r6us_rw_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        nb,
        idom,
        db_m,
        vt,
        add6_m,
        sub3_m,
        sub3k_m,
        al_put(tk, snm, true),
        al_cons(ai, al_cons(si, acc)),
        true
      );
    } else if (al_equal(op, "l.sar") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3}) &&
      al_has(sub3_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
      al_truthy([&]() -> AlVal {
        const auto tr = al_get(sub3_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
        const auto da = al_get(db_m, al_nth(int64_t{1}, tr));
        const auto db = al_get(db_m, al_nth(int64_t{2}, tr));
        return al_and(
          (!al_is_null(da)),
          [&]() -> AlVal {
            return al_and(
              (!al_is_null(db)),
              [&]() -> AlVal {
                return al_and(
                  xa_air_r1_dom_p(da, b, idom, nb),
                  [&]() -> AlVal {
                    return xa_air_r1_dom_p(db, b, idom, nb);
                  }
                );
              }
            );
          }
        );
      }())) {
      const auto tr = al_get(sub3_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
      const auto ni = xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        al_nth(int64_t{0}, tr),
        al_list(
          al_list(al_sym("var"), al_nth(int64_t{1}, tr)),
          al_list(al_sym("var"), al_nth(int64_t{2}, tr))
        ),
        nullptr,
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      return xa_air_r6us_rw_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        nb,
        idom,
        db_m,
        vt,
        add6_m,
        sub3_m,
        sub3k_m,
        tk,
        al_cons(ni, acc),
        true
      );
    } else if ((al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{0}) &&
      al_has(sub3k_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
      al_truthy([&]() -> AlVal {
        const auto pr = al_get(sub3k_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
        const auto xdb = al_get(db_m, al_head(pr));
        return al_and((!al_is_null(xdb)), [&]() -> AlVal { return xa_air_r1_dom_p(xdb, b, idom, nb); });
      }())) {
      const auto pr = al_get(sub3k_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
      const auto ni = xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        op,
        al_list(al_list(al_sym("var"), al_head(pr)), al_list(al_sym("imm-i"), al_tail(pr))),
        nullptr,
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      return xa_air_r6us_rw_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        nb,
        idom,
        db_m,
        vt,
        add6_m,
        sub3_m,
        sub3k_m,
        tk,
        al_cons(ni, acc),
        true
      );
    } else {
      return xa_air_r6us_rw_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        nb,
        idom,
        db_m,
        vt,
        add6_m,
        sub3_m,
        sub3k_m,
        tk,
        al_cons(ins, acc),
        chg
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r6us_rw_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto idom, auto db_m, auto vt, auto add6_m, auto sub3_m, auto sub3k_m, auto tk, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blks; }), chg);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto r = xa_air_r6us_rw_iv(
      iv,
      int64_t{0},
      al_len(iv),
      b,
      nb,
      idom,
      db_m,
      vt,
      add6_m,
      sub3_m,
      sub3k_m,
      tk,
      nullptr,
      nullptr
    );
    const auto nb1 = [&]() -> AlVal {
      if (al_truthy(al_nth(int64_t{2}, r))) {
        return xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_nth(int64_t{0}, r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        );
      } else {
        return blk;
      }
    }();
    return xa_air_r6us_rw_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      idom,
      db_m,
      vt,
      add6_m,
      sub3_m,
      sub3k_m,
      al_nth(int64_t{1}, r),
      al_cons(nb1, acc),
      al_or(chg, [&]() -> AlVal { return al_nth(int64_t{2}, r); })
    );
  }
}

[[nodiscard]] AlVal xa_air_opt_r6_untag_shl_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{1}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto rpo = al_nth(int64_t{1}, pri);
      const auto idom = al_nth(int64_t{2}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return fn;
      } else {
        const auto db_m = xa_air_r5ca_def_blks(blks, int64_t{0}, nb, AlMap{});
        const auto sc = xa_air_r6us_scan_rpo(
          rpo,
          blks,
          vt,
          AlMap{},
          AlMap{},
          AlMap{},
          AlMap{},
          AlMap{},
          AlMap{}
        );
        const auto r = xa_air_r6us_rw_blks(
          blks,
          int64_t{0},
          nb,
          idom,
          db_m,
          vt,
          al_nth(int64_t{0}, sc),
          al_nth(int64_t{1}, sc),
          al_nth(int64_t{2}, sc),
          AlMap{},
          nullptr,
          nullptr
        );
        if (!al_truthy(al_tail(r))) {
          return fn;
        } else {
          return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, al_head(r)));
        }
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r5_post_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto fn0 = xa_air_r5ai_inv_rounds(xa_air_opt_l_cfg_dce(fn), int64_t{6});
    const auto blks = xa_air_fn_blocks(fn0);
    const auto nb = al_len(blks);
    const auto fl = xa_air_r5_scan_flags(blks, int64_t{0}, nb, int64_t{0});
    const auto f0 = al_if((!((fl & int64_t{2}) == int64_t{0})), [&]() { return xa_air_opt_r6_vec_len_opt_fn(fn0); }, [&]() { return fn0; });
    const auto f1 = al_if(((!(al_eq(f0, fn0))) || (!((fl & int64_t{4}) == int64_t{0}))), [&]() { return xa_air_opt_r5_untag_affine_fn(f0); }, [&]() { return f0; });
    const auto f1b = al_if(al_eq(f1, f0), [&]() { return f1; }, [&]() { return xa_air_opt_l_cfg_dce(xa_air_opt_r3_win_guard_fn(xa_air_opt_r4_i32_sar3_fn(xa_air_r2j_loop(f1, int64_t{16})))); });
    const auto f1c = al_if(((!(al_eq(f1b, fn0))) || (!((fl & int64_t{8}) == int64_t{0}))), [&]() { return xa_air_opt_r6_untag_shl_fn(f1b); }, [&]() { return f1b; });
    const auto f2 = al_if(((!(al_eq(f1c, fn0))) || (!((fl & int64_t{16}) == int64_t{0}))), [&]() { return xa_air_opt_l_cfg_dce(xa_air_opt_r5_stride_bce_fn(f1c)); }, [&]() { return f1c; });
    const auto f3 = al_if(((!(al_eq(f2, fn0))) || (!((fl & int64_t{1}) == int64_t{0}))), [&]() { return xa_air_opt_r5_unbox_bits_lh_fn(f2); }, [&]() { return f2; });
    const auto f4 = xa_air_opt_r5_unbox_affine_iv_fn(f3);
    const auto f4b = [&]() -> AlVal {
      if (al_eq(f4, f3) && al_eq(f3, f2)) {
        return f4;
      } else {
        const auto u = xa_air_opt_r5_untag_affine_fn(f4);
        if (al_eq(u, f4)) {
          return f4;
        } else {
          return xa_air_opt_l_cfg_dce(xa_air_opt_r3_win_guard_fn(xa_air_opt_r4_i32_sar3_fn(xa_air_r2j_loop(u, int64_t{16}))));
        }
      }
    }();
    const auto f5 = al_if(((!(al_eq(f4b, fn0))) || (!((fl & int64_t{32}) == int64_t{0}))), [&]() { return xa_air_opt_r5_i32_range_fuse_fn(f4b); }, [&]() { return f4b; });
    const auto f6 = al_if(((!(al_eq(f5, fn0))) || (!((fl & int64_t{64}) == int64_t{0}))), [&]() { return xa_air_opt_r5_cast_addr_fn(f5); }, [&]() { return f5; });
    const auto f7 = al_if(((!(al_eq(f6, fn0))) || (!((fl & int64_t{128}) == int64_t{0}))), [&]() { return xa_air_opt_r5_sink_cold_use_fn(f6); }, [&]() { return f6; });
    const auto f8 = xa_air_opt_r7_fuse_bitmask_or_fn(f7);
    const auto f9 = xa_air_opt_r6_post_fn(f8);
    return f9;
  }
}

/// R6-4M: Post-inline module-wide fixed-typed-vector `(kind K)` & `(len-is N)` return-0 propagation!
/// Propagates `(kind i32-vec/i64-vec/f64-vec/f32-vec)` + `(len-is N)` across direct calls to proven
/// header-safe `ret0` module-local functions (`lp-m` from `xa-air-r3lp-collect`) AND across join-block phis
/// (fixing tailcall-inlined call dsts like `_tc_r44` and join phis like `mr_82` that lost `(kind i32-vec)` + `(len-is 128)`!),
/// then re-runs `vec-len-opt` + `stride-bce` on any updated function!
[[nodiscard]] AlVal xa_air_r6m_kind_fact(auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "kind") &&
    al_is_pair(al_tail(al_head(fs))) &&
    al_truthy([&]() -> AlVal {
      const auto k = al_str(al_nth(int64_t{1}, al_head(fs)));
      return (al_equal(k, "i64-vec") ||
        al_equal(k, "i32-vec") ||
        al_equal(k, "f64-vec") ||
        al_equal(k, "f32-vec"));
    }())) {
    return al_head(fs);
  } else {
    return xa_air_r6m_kind_fact(al_tail(fs));
  }
}

// local
[[nodiscard]] AlVal xa_air_r6m_init_ps(auto ps, auto km) {
  if (al_is_null(ps)) {
    return km;
  } else {
    const auto p = al_head(ps);
    const auto kf = xa_air_r6m_kind_fact(xa_air_v_param_facts(p));
    return xa_air_r6m_init_ps(
      al_tail(ps),
      al_if(al_is_null(kf), [&]() { return km; }, [&]() { return al_put(km, xa_air_v_param_name(p), kf); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r6m_init_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto km) {
  if (i >= n) {
    return km;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto kf = xa_air_r6m_kind_fact(xa_air_inst_facts(ins));
    return xa_air_r6m_init_is(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      al_if((al_is_pair(ds) && al_is_null(al_tail(ds)) && (!al_is_null(kf))), [&]() { return al_put(km, xa_air_v_param_name(al_head(ds)), kf); }, [&]() { return km; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r6m_init_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto km) {
  if (b >= nb) {
    return km;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto k1 = xa_air_r6m_init_ps(xa_air_blk_params(blk), km);
    return xa_air_r6m_init_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_r6m_init_is(xa_air_blk_insts(blk), int64_t{0}, al_len(xa_air_blk_insts(blk)), k1)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r6m_rw_ps(auto ps, auto km, auto acc, auto chg) {
  if (al_is_null(ps)) {
    return al_cons(al_reverse(acc), chg);
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto kf = al_get(km, pn);
    if (al_is_null(kf) || (!al_is_null(xa_air_r6m_kind_fact(xa_air_v_param_facts(p))))) {
      return xa_air_r6m_rw_ps(al_tail(ps), km, al_cons(p, acc), chg);
    } else {
      return xa_air_r6m_rw_ps(
        al_tail(ps),
        km,
        al_cons(al_list(pn, xa_air_v_param_type(p), al_cons(kf, xa_air_v_param_facts(p))), acc),
        true
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r6m_rw_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto km, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }), chg);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dnm = [&]() -> AlVal {
      if (al_is_pair(ds) &&
        al_is_null(al_tail(ds)) &&
        al_is_null(xa_air_r6m_kind_fact(xa_air_inst_facts(ins)))) {
        return xa_air_v_param_name(al_head(ds));
      } else {
        return nullptr;
      }
    }();
    const auto kf = al_if(al_is_null(dnm), [&]() { return nullptr; }, [&]() { return al_get(km, dnm); });
    if (al_is_null(kf)) {
      return xa_air_r6m_rw_is(iv, al_fx_add(i, int64_t{1}), n, km, al_cons(ins, acc), chg);
    } else {
      return xa_air_r6m_rw_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        km,
        al_cons(xa_air_mk_inst(
          ds,
          xa_air_inst_op(ins),
          xa_air_inst_args(ins),
          al_cons(kf, xa_air_inst_facts(ins)),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        ), acc),
        true
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r6m_rw_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto km, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blks; }), chg);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto rp = al_if((b == int64_t{0}), [&]() { return al_cons(xa_air_blk_params(blk), nullptr); }, [&]() { return xa_air_r6m_rw_ps(xa_air_blk_params(blk), km, nullptr, nullptr); });
    const auto ri = xa_air_r6m_rw_is(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      km,
      nullptr,
      nullptr
    );
    const auto c1 = al_or(al_tail(rp), [&]() -> AlVal { return al_tail(ri); });
    const auto nbk = [&]() -> AlVal {
      if (al_truthy(c1)) {
        return xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          al_if(al_truthy(al_tail(rp)), [&]() { return al_head(rp); }, [&]() { return xa_air_blk_params(blk); }),
          al_head(ri),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        );
      } else {
        return blk;
      }
    }();
    return xa_air_r6m_rw_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      km,
      al_cons(nbk, acc),
      al_or(chg, [&]() -> AlVal { return c1; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r6m_sync_fn(auto fn, std::vector<AlVal> nblks) {
  const auto ps0 = xa_air_blk_params(al_at_c<0>(nblks));
  const auto fn1 = xa_air_mk_fn(
    xa_air_fn_name(fn),
    ps0,
    xa_air_fn_rets(fn),
    xa_air_fn_effects(fn),
    xa_air_fn_caps(fn),
    nblks,
    xa_air_fn_valtbl(fn),
    xa_air_fn_valord(fn),
    xa_air_fn_blkidx(fn),
    xa_air_fn_attrs(fn)
  );
  return xa_air_opt_rebuild_fn(fn1, nblks);
}

// local
[[nodiscard]] AlVal xa_air_r6m_prop_kind_fn(auto fn, auto lp_m) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    const auto k0 = xa_air_r6m_init_blks(blks, int64_t{0}, nb, AlMap{});
    if (al_len(k0) == int64_t{0}) {
      return fn;
    } else {
      const auto pm = xa_air_r3lp_scan_blks(blks, int64_t{0}, nb, xa_air_fn_blkidx(fn), AlMap{});
      const auto k1 = xa_air_r3lp_fix(blks, nb, lp_m, pm, al_map_keys(pm), k0, int64_t{8});
      const auto r = xa_air_r6m_rw_blks(blks, int64_t{0}, nb, k1, nullptr, nullptr);
      if (al_truthy(al_tail(r))) {
        return xa_air_r6m_sync_fn(fn, al_head(r));
      } else {
        return fn;
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r6m_prop_len_fn(auto fn, auto lp_m) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto fn0 = xa_air_opt_l_cfg_dce(fn);
    const auto blks = xa_air_fn_blocks(fn0);
    const auto nb = al_len(blks);
    const auto l0 = xa_air_r3lp_init_blks(blks, int64_t{0}, nb, AlMap{});
    if (al_len(l0) == int64_t{0}) {
      return fn;
    } else {
      const auto pm = xa_air_r3lp_scan_blks(blks, int64_t{0}, nb, xa_air_fn_blkidx(fn0), AlMap{});
      const auto l1 = xa_air_r3lp_fix(blks, nb, lp_m, pm, al_map_keys(pm), l0, int64_t{8});
      if (!(al_truthy(xa_air_r3lp_fn_hdr_safe_p_ex(fn0, blks, nb, lp_m, l1)))) {
        return fn;
      } else {
        const auto r = xa_air_r3lp_rw_blks(blks, int64_t{0}, nb, l1, nullptr, nullptr);
        if (al_truthy(al_tail(r))) {
          const auto sf = xa_air_r6m_sync_fn(fn0, al_head(r));
          if (al_truthy(xa_air_ptw_cold_wrap_p(sf))) {
            return sf;
          } else {
            return xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_post_ro(xa_air_r2j_loop(xa_air_opt_l_fn_core(sf), int64_t{16}), nullptr));
          }
        } else {
          return fn;
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r6m_map_one(auto f0, auto lp_m) {
  const auto f1 = xa_air_r6m_prop_kind_fn(f0, lp_m);
  const auto f2 = xa_air_r6m_prop_len_fn(f1, lp_m);
  if ((al_eq(f1, f0) && al_eq(f2, f1)) || al_truthy(xa_air_ptw_cold_wrap_p(f2))) {
    return al_cons(f2, (!(al_eq(f2, f0))));
  } else {
    const auto f3 = xa_air_r2j_loop(
      xa_air_opt_r5_cast_addr_fn(xa_air_opt_r5_stride_bce_fn(xa_air_opt_r6_vec_len_opt_fn_ex(xa_air_opt_r3_win_guard_fn(f2), lp_m))),
      int64_t{16}
    );
    return al_cons(f3, (!(al_eq(f3, f0))));
  }
}

// local
[[nodiscard]] AlVal xa_air_r6m_par_task(auto t0) {
  return xa_air_r6m_map_one(al_head(t0), al_tail(t0));
}

// local
[[nodiscard]] AlVal xa_air_r6m_par_mk(auto fns, auto lp_m, auto acc) {
  if (al_is_null(fns)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_r6m_par_mk(al_tail(fns), lp_m, al_cons(al_cons(al_head(fns), lp_m), acc));
  }
}

// local
[[nodiscard]] AlVal xa_air_r6m_par_unp(std::vector<AlVal> v, int64_t i, int64_t n, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(al_reverse(acc), chg);
  } else {
    const auto p = al_vec_ref(v, i);
    return xa_air_r6m_par_unp(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_head(p), acc),
      al_or(chg, [&]() -> AlVal { return al_tail(p); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r6m_map_fns(auto fns, auto lp_m, auto acc, auto chg) {
  if (al_is_null(acc) && (xa_list_len(fns) >= int64_t{8})) {
    const auto rv = al_pmap(xa_air_r6m_par_task, xa_air_r6m_par_mk(fns, lp_m, nullptr));
    return xa_air_r6m_par_unp(rv, int64_t{0}, al_len(rv), nullptr, nullptr);
  } else if (al_is_null(fns)) {
    return al_cons(al_reverse(acc), chg);
  } else {
    const auto r = xa_air_r6m_map_one(al_head(fns), lp_m);
    return xa_air_r6m_map_fns(
      al_tail(fns),
      lp_m,
      al_cons(al_head(r), acc),
      al_or(chg, [&]() -> AlVal { return al_tail(r); })
    );
  }
}

/// Extract `(cons base-var c0)` from `a0 = (var v)` where `v = (l.add base-var (i c0))` (`c0 > 0`) or `(cons v 0)`!
// local
[[nodiscard]] AlVal xa_air_r6_r3lp_add_base_c(auto v, auto def_m) {
  const auto di = al_get(def_m, v);
  if (al_is_null(di) ||
    (!(al_equal(al_str(xa_air_inst_op(di)), "l.add"))) ||
    (!(xa_list_len(xa_air_inst_args(di)) == int64_t{2}))) {
    return al_cons(v, int64_t{0});
  } else {
    const auto p0 = al_nth(int64_t{0}, xa_air_inst_args(di));
    const auto p1 = al_nth(int64_t{1}, xa_air_inst_args(di));
    if (al_eq(xa_air_v_op_tag(p0), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(p1), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p1))) &&
      (xa_air_v_op_arg1(p1) > int64_t{0}) &&
      (xa_air_v_op_arg1(p1) <= int64_t{1048576})) {
      return al_cons(xa_air_v_op_arg1(p0), xa_air_v_op_arg1(p1));
    } else if (al_eq(xa_air_v_op_tag(p1), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(p0), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p0))) &&
      (xa_air_v_op_arg1(p0) > int64_t{0}) &&
      (xa_air_v_op_arg1(p0) <= int64_t{1048576})) {
      return al_cons(xa_air_v_op_arg1(p1), xa_air_v_op_arg1(p0));
    } else {
      return al_cons(v, int64_t{0});
    }
  }
}

/// Record downward mod-8 bucket max `d:<len>:<vn>:<c1/8> -> c1` when `v = (l.add vn c1)` (`c1 >= 0`) and `vn` is
/// provably a multiple of 8 (`l.shl _ k` with `k >= 3` or `l.val.bits (fix)`): since `vn % 8 == 0`, `(u64)(vn + c1) < len`
/// proves `0 <= vn + c <= vn + c1 < len` for EVERY `0 <= c <= c1` with `floor(c/8) == floor(c1/8)`!
[[nodiscard]] AlVal xa_air_r6_r3lp_add_mod8_hi(auto base, auto v, auto def_m, auto vt, auto nn_m) {
  const auto bc = xa_air_r6_r3lp_add_base_c(v, def_m);
  const auto vn = al_head(bc);
  const auto c1 = al_tail(bc);
  if (c1 <= int64_t{0}) {
    return nn_m;
  } else {
    const auto si = al_get(def_m, vn);
    const auto m8 = al_and(
      (!al_is_null(si)),
      [&]() -> AlVal {
        return al_or(
          al_and(
            al_equal(al_str(xa_air_inst_op(si)), "l.shl"),
            [&]() -> AlVal {
              return al_and(
                (xa_list_len(xa_air_inst_args(si)) == int64_t{2}),
                [&]() -> AlVal {
                  return al_and(
                    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(si))), al_sym("imm-i")),
                    [&]() -> AlVal {
                      return al_and(
                        xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(si)))),
                        [&]() -> AlVal {
                          return ((xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(si))) >= int64_t{3}) &&
                            (xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(si))) <= int64_t{6}));
                        }
                      );
                    }
                  );
                }
              );
            }
          ),
          [&]() -> AlVal {
            return al_and(
              al_equal(al_str(xa_air_inst_op(si)), "l.val.bits"),
              [&]() -> AlVal {
                return al_and(
                  (xa_list_len(xa_air_inst_args(si)) == int64_t{1}),
                  [&]() -> AlVal {
                    return al_and(
                      al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(si))), al_sym("var")),
                      [&]() -> AlVal {
                        return xa_air_r5sb_has_fix_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_head(xa_air_inst_args(si))), vt));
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
    if (!al_truthy(m8)) {
      return nn_m;
    } else {
      const auto dk = xa_air_r3lp_pair_key(
        base,
        al_cat("d:", al_str(al_len(vn)), ":", vn, ":", al_str(al_div(c1, int64_t{8})))
      );
      const auto od = al_get(nn_m, dk);
      if (al_is_null(od) || (c1 > od)) {
        return al_put(nn_m, dk, c1);
      } else {
        return nn_m;
      }
    }
  }
}

/// Relocated verbatim from `src/xa_air_opt_r3.aln` to keep `r3.aln` <= 3,000 LOC.
[[nodiscard]] AlVal xa_air_r3lp_pvk_of(auto vt, auto l1) {
  return al_cons(al_sym("pvk"), al_map_fold([=](auto acc, auto base, auto ent) -> AlVal {
    const auto fs = al_nth(int64_t{2}, ent);
    if (al_truthy(xa_air_dp_packed_vec_kind_p(fs)) &&
      (!(al_is_null(xa_air_r6_r3lp_len_k_ex(base, fs, l1))))) {
      return al_cons(base, acc);
    } else {
      return acc;
    }
  }, nullptr, vt));
}

// local
[[nodiscard]] AlVal xa_air_r3lp_nn_const_ult(auto a0, int64_t kv, auto def_m, auto vt, auto nn_m, auto l1) {
  const auto pv = al_get(nn_m, "x00pvk");
  const auto ks = al_if(al_is_pair(pv), [&]() { return al_tail(pv); }, [&]() { return al_tail(xa_air_r3lp_pvk_of(vt, l1)); });
  if (al_is_null(ks)) {
    return nn_m;
  } else {
    return xa_air_r6_r3lp_add_const_ult(
      ks,
      a0,
      al_if(al_eq(xa_air_v_op_tag(a0), al_sym("var")), [&]() { return xa_air_r6_r3lp_add_key(xa_air_v_op_arg1(a0), def_m); }, [&]() { return nullptr; }),
      kv,
      xa_air_r6_r3lp_ult_min_len(a0, def_m, vt),
      def_m,
      vt,
      nn_m,
      l1
    );
  }
}

[[nodiscard]] AlVal xa_air_r3lp_nn_edge(int64_t p, int64_t k, std::vector<AlVal> blks, auto pc, auto def_m, auto vt, auto nn_m, auto l1) {
  const auto pblk = al_vec_ref(blks, p);
  const auto tm = xa_air_blk_term(pblk);
  const auto knm = al_str(xa_air_blk_name(al_vec_ref(blks, k)));
  if (al_is_null(tm) ||
    (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
    (!(al_equal(al_get(pc, k), int64_t{1})))) {
    return nn_m;
  } else {
    const auto tas = xa_air_term_args(tm);
    const auto is_t = ((xa_list_len(tas) >= int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))), knm) &&
      ((!(al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")))) ||
        (!(al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))), knm)))));
    const auto pr = al_if(al_truthy(is_t), [&]() { return xa_air_r3lp_br_ult_pair(al_nth(int64_t{0}, tas), def_m, vt); }, [&]() { return nullptr; });
    if (!al_is_null(pr)) {
      const auto base = al_head(pr);
      const auto nn1 = al_put(nn_m, xa_air_r3lp_pair_key(base, al_tail(pr)), true);
      const auto ci = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, tas)));
      const auto a0 = al_if((!al_is_null(ci)), [&]() { return al_nth(int64_t{0}, xa_air_inst_args(ci)); }, [&]() { return nullptr; });
      const auto ak = al_if(((!al_is_null(a0)) && al_eq(xa_air_v_op_tag(a0), al_sym("var"))), [&]() { return xa_air_r6_r3lp_add_key(xa_air_v_op_arg1(a0), def_m); }, [&]() { return nullptr; });
      const auto nn2 = al_if(al_is_null(ak), [&]() { return nn1; }, [&]() { return al_put(nn1, xa_air_r3lp_pair_key(base, ak), true); });
      const auto nn2b = al_if(((!al_is_null(a0)) && al_eq(xa_air_v_op_tag(a0), al_sym("var"))), [&]() { return xa_air_r6_r3lp_add_mod8_hi(base, xa_air_v_op_arg1(a0), def_m, vt, nn2); }, [&]() { return nn2; });
      const auto ml = al_if(al_is_null(a0), [&]() { return int64_t{0}; }, [&]() { return xa_air_r6_r3lp_ult_min_len(a0, def_m, vt); });
      const auto oml = al_get(nn2b, al_cat("ml:", base));
      if ((ml > int64_t{0}) && (al_is_null(oml) || (ml > oml))) {
        return al_put(nn2b, al_cat("ml:", base), ml);
      } else {
        return nn2b;
      }
    } else if (al_truthy(is_t) && al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var"))) {
      const auto ci = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, tas)));
      const auto cas = al_if(((!al_is_null(ci)) && al_equal(al_str(xa_air_inst_op(ci)), "l.ult")), [&]() { return xa_air_inst_args(ci); }, [&]() { return nullptr; });
      if ((xa_list_len(cas) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, cas)))) &&
        (xa_air_v_op_arg1(al_nth(int64_t{1}, cas)) > int64_t{0})) {
        return xa_air_r3lp_nn_const_ult(
          al_nth(int64_t{0}, cas),
          xa_air_v_op_arg1(al_nth(int64_t{1}, cas)),
          def_m,
          vt,
          nn_m,
          l1
        );
      } else if (xa_list_len(cas) == int64_t{2}) {
        return xa_air_r6_r3lp_add_wg_ult(
          al_nth(int64_t{0}, cas),
          al_nth(int64_t{1}, cas),
          def_m,
          vt,
          nn_m
        );
      } else {
        return nn_m;
      }
    } else {
      return nn_m;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_nn_param_base(auto preds, std::vector<AlVal> blks, auto knm, int64_t pi, auto idom, auto pc, auto def_m, auto vt, auto nn_m, auto cand_b) {
  if (al_is_null(preds)) {
    return cand_b;
  } else {
    const auto b = al_head(preds);
    const auto tm = xa_air_blk_term(al_vec_ref(blks, b));
    if (al_is_null(tm)) {
      return xa_air_r3lp_nn_param_base(
        al_tail(preds),
        blks,
        knm,
        pi,
        idom,
        pc,
        def_m,
        vt,
        nn_m,
        cand_b
      );
    } else {
      const auto top = al_str(xa_air_term_op(tm));
      const auto tas = xa_air_term_args(tm);
      const auto bpr = al_if((al_equal(top, "br") && (xa_list_len(tas) >= int64_t{3})), [&]() { return xa_air_r3lp_br_ult_pair(al_nth(int64_t{0}, tas), def_m, vt); }, [&]() { return nullptr; });
      const auto ppr = xa_air_r6_r3lp_sole_pred_ult(b, blks, idom, pc, def_m, vt);
      const auto nb1 = xa_air_r3lp_nn_targs(tas, knm, pi, bpr, ppr, true, vt, nn_m, cand_b);
      if (al_eq(nb1, al_sym("bad"))) {
        return al_sym("bad");
      } else {
        return xa_air_r3lp_nn_param_base(al_tail(preds), blks, knm, pi, idom, pc, def_m, vt, nn_m, nb1);
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_nn_targs(auto tas, auto knm, int64_t pi, auto bpr, auto ppr, auto first_br_p, auto vt, auto nn_m, auto cand_b) {
  if (al_is_null(tas)) {
    return cand_b;
  } else {
    const auto o = al_head(tas);
    const auto tg = xa_air_v_op_tag(o);
    if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(o)), knm)) {
      const auto as = al_nth(int64_t{2}, o);
      const auto a = al_if((pi < xa_list_len(as)), [&]() { return al_nth(pi, as); }, [&]() { return nullptr; });
      const auto eb = [&]() -> AlVal {
        if (al_is_null(a)) {
          return al_sym("bad");
        } else if (al_truthy(first_br_p) &&
          (!al_is_null(bpr)) &&
          al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
          al_equal(al_cat("v:", xa_air_v_op_arg1(a)), al_tail(bpr))) {
          return al_head(bpr);
        } else if ((!al_is_null(ppr)) &&
          al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
          al_equal(al_cat("v:", xa_air_v_op_arg1(a)), al_tail(ppr))) {
          return al_head(ppr);
        } else if ((!al_is_null(cand_b)) && al_truthy(xa_air_r3lp_idx_safe_p(cand_b, a, vt, nn_m))) {
          return cand_b;
        } else {
          return al_sym("bad");
        }
      }();
      if (al_eq(eb, al_sym("bad"))) {
        return al_sym("bad");
      } else if ((!al_is_null(cand_b)) && (!(al_equal(cand_b, eb)))) {
        return al_sym("bad");
      } else {
        return xa_air_r3lp_nn_targs(al_tail(tas), knm, pi, bpr, ppr, nullptr, vt, nn_m, eb);
      }
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r3lp_nn_targs(
        al_cons(al_nth(int64_t{2}, o), al_tail(tas)),
        knm,
        pi,
        nullptr,
        ppr,
        nullptr,
        vt,
        nn_m,
        cand_b
      );
    } else {
      return xa_air_r3lp_nn_targs(
        al_tail(tas),
        knm,
        pi,
        bpr,
        ppr,
        al_if(al_eq(tg, al_sym("blk-ref")), [&]() { return nullptr; }, [&]() { return first_br_p; }),
        vt,
        nn_m,
        cand_b
      );
    }
  }
}

[[nodiscard]] AlVal xa_air_r3lp_nn_add_ps(auto ps, int64_t pi, std::vector<AlVal> blks, auto preds, auto knm, auto idom, auto pc, auto def_m, auto vt, auto nn_m, auto l1) {
  if (al_is_null(ps) || al_is_null(preds)) {
    return nn_m;
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto is_i64 = al_equal(al_str(xa_air_v_param_type(p)), "i64");
    const auto base = al_if(al_truthy(is_i64), [&]() { return xa_air_r3lp_nn_param_base(preds, blks, knm, pi, idom, pc, def_m, vt, nn_m, nullptr); }, [&]() { return al_sym("bad"); });
    const auto nn1 = [&]() -> AlVal {
      if (al_is_str(base) && (al_len(base) > int64_t{0})) {
        return al_put(nn_m, xa_air_r3lp_pair_key(base, al_cat("v:", pn)), true);
      } else if (al_truthy(is_i64)) {
        return xa_air_r6_r3lp_add_const_param(pn, pi, preds, blks, knm, idom, pc, def_m, vt, nn_m, l1);
      } else {
        return nn_m;
      }
    }();
    return xa_air_r3lp_nn_add_ps(
      al_tail(ps),
      al_fx_add(pi, int64_t{1}),
      blks,
      preds,
      knm,
      idom,
      pc,
      def_m,
      vt,
      nn1,
      l1
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r6_r3lp_len_k_ex(auto base, auto fs, auto l1) {
  const auto k0 = xa_air_r6vl_len_k(fs);
  if (!al_is_null(k0)) {
    return k0;
  } else if (al_is_null(l1)) {
    return nullptr;
  } else {
    const auto lf = al_get(l1, base);
    if (al_is_pair(lf) &&
      al_is_pair(al_tail(lf)) &&
      al_truthy(xa_air_s3_fixnum_p(al_head(al_tail(lf)))) &&
      (al_head(al_tail(lf)) >= int64_t{0})) {
      return al_head(al_tail(lf));
    } else {
      return nullptr;
    }
  }
}

[[nodiscard]] AlVal xa_air_r6_r3lp_l1_in_base_p(auto base, int64_t k, auto l1) {
  if (al_is_null(l1) || (k < int64_t{0})) {
    return nullptr;
  } else {
    const auto lf = al_get(l1, base);
    return al_and(
      al_is_pair(lf),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(al_tail(lf)),
          [&]() -> AlVal {
            return al_and(
              xa_air_s3_fixnum_p(al_head(al_tail(lf))),
              [&]() -> AlVal {
                return (k < al_head(al_tail(lf)));
              }
            );
          }
        );
      }
    );
  }
}

/// Collect `i64` vars provably multiples of 8 (`vn % 8 == 0`):
///  (1) `(l.shl _ k)` (`3 <= k <= 6`), `(l.val.bits (fix))`, `(l.add/sub a b)` of two mult-of-8 ops,
///  (2) block params whose EVERY incoming edge passes a var already in `m8` (or a mult-of-8 `imm-i` or self)!
// local
[[nodiscard]] AlVal xa_air_r6_r3lp_m8_op_p(auto o, auto m8) {
  const auto tg = xa_air_v_op_tag(o);
  if (al_eq(tg, al_sym("var"))) {
    return al_has(m8, xa_air_v_op_arg1(o));
  } else if (al_eq(tg, al_sym("imm-i"))) {
    return al_and(
      xa_air_s3_fixnum_p(xa_air_v_op_arg1(o)),
      [&]() -> AlVal {
        return ((xa_air_v_op_arg1(o) & int64_t{7}) == int64_t{0});
      }
    );
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r6_r3lp_m8_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto vt, auto m8, auto chg) {
  if (i >= n) {
    return al_cons(m8, chg);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if (al_is_null(d) || al_has(m8, d)) {
      return xa_air_r6_r3lp_m8_iv(iv, al_fx_add(i, int64_t{1}), n, vt, m8, chg);
    } else {
      const auto ok = al_or(
        al_and(
          al_equal(op, "l.shl"),
          [&]() -> AlVal {
            return al_and(
              (xa_list_len(as) == int64_t{2}),
              [&]() -> AlVal {
                return al_and(
                  al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as))),
                      [&]() -> AlVal {
                        return ((xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{3}) &&
                          (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{6}));
                      }
                    );
                  }
                );
              }
            );
          }
        ),
        [&]() -> AlVal {
          return al_or(
            al_and(
              al_equal(op, "l.val.bits"),
              [&]() -> AlVal {
                return al_and(
                  (xa_list_len(as) == int64_t{1}),
                  [&]() -> AlVal {
                    return al_and(
                      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")),
                      [&]() -> AlVal {
                        return xa_air_r5sb_has_fix_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_head(as)), vt));
                      }
                    );
                  }
                );
              }
            ),
            [&]() -> AlVal {
              return al_and(
                (al_equal(op, "l.add") || al_equal(op, "l.sub")),
                [&]() -> AlVal {
                  return al_and(
                    (xa_list_len(as) == int64_t{2}),
                    [&]() -> AlVal {
                      return al_and(
                        xa_air_r6_r3lp_m8_op_p(al_nth(int64_t{0}, as), m8),
                        [&]() -> AlVal {
                          return xa_air_r6_r3lp_m8_op_p(al_nth(int64_t{1}, as), m8);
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
      return xa_air_r6_r3lp_m8_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        al_if(al_truthy(ok), [&]() { return al_put(m8, d, true); }, [&]() { return m8; }),
        al_or(chg, [&]() -> AlVal { return ok; })
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r6_r3lp_m8_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto vt, auto m8, auto chg) {
  if (b >= nb) {
    return al_cons(m8, chg);
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, b));
    const auto r = xa_air_r6_r3lp_m8_iv(iv, int64_t{0}, al_len(iv), vt, m8, chg);
    return xa_air_r6_r3lp_m8_blks(blks, al_fx_add(b, int64_t{1}), nb, vt, al_head(r), al_tail(r));
  }
}

// local
[[nodiscard]] AlVal xa_air_r6_r3lp_m8_args_ok(auto argss, int64_t pi, auto pn, auto m8, auto seen) {
  if (al_is_null(argss)) {
    return seen;
  } else {
    const auto as = al_head(argss);
    const auto a = al_if((pi < xa_list_len(as)), [&]() { return al_nth(pi, as); }, [&]() { return nullptr; });
    if (al_is_null(a)) {
      return nullptr;
    } else if (al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_equal(xa_air_v_op_arg1(a), pn)) {
      return xa_air_r6_r3lp_m8_args_ok(al_tail(argss), pi, pn, m8, seen);
    } else if (al_truthy(xa_air_r6_r3lp_m8_op_p(a, m8))) {
      return xa_air_r6_r3lp_m8_args_ok(al_tail(argss), pi, pn, m8, true);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r6_r3lp_m8_ps(auto ps, int64_t pi, auto argss, auto m8, auto chg) {
  if (al_is_null(ps) || al_is_null(argss)) {
    return al_cons(m8, chg);
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    if (al_has(m8, pn) || (!(al_equal(al_str(xa_air_v_param_type(p)), "i64")))) {
      return xa_air_r6_r3lp_m8_ps(al_tail(ps), al_fx_add(pi, int64_t{1}), argss, m8, chg);
    } else {
      const auto ok = xa_air_r6_r3lp_m8_args_ok(argss, pi, pn, m8, nullptr);
      return xa_air_r6_r3lp_m8_ps(
        al_tail(ps),
        al_fx_add(pi, int64_t{1}),
        argss,
        al_if(al_truthy(ok), [&]() { return al_put(m8, pn, true); }, [&]() { return m8; }),
        al_or(chg, [&]() -> AlVal { return ok; })
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r6_r3lp_m8_pblks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto it, auto inc_m, auto m8, auto chg) {
  if (b >= nb) {
    return al_cons(m8, chg);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto knm = al_str(xa_air_blk_name(blk));
    if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) || al_has(it, knm)) {
      return xa_air_r6_r3lp_m8_pblks(blks, al_fx_add(b, int64_t{1}), nb, it, inc_m, m8, chg);
    } else {
      const auto r = xa_air_r6_r3lp_m8_ps(xa_air_blk_params(blk), int64_t{0}, al_get(inc_m, knm), m8, chg);
      return xa_air_r6_r3lp_m8_pblks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        it,
        inc_m,
        al_head(r),
        al_tail(r)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r6_r3lp_m8_fix(std::vector<AlVal> blks, int64_t nb, auto it, auto inc_m, auto vt, auto m8, int64_t rem) {
  if (rem <= int64_t{0}) {
    return m8;
  } else {
    const auto r1 = xa_air_r6_r3lp_m8_blks(blks, int64_t{0}, nb, vt, m8, nullptr);
    const auto r2 = xa_air_r6_r3lp_m8_pblks(blks, int64_t{1}, nb, it, inc_m, al_head(r1), al_tail(r1));
    if (al_truthy(al_tail(r2))) {
      return xa_air_r6_r3lp_m8_fix(blks, nb, it, inc_m, vt, al_head(r2), al_fx_sub(rem, int64_t{1}));
    } else {
      return al_head(r2);
    }
  }
}

[[nodiscard]] AlVal xa_air_r6_r3lp_collect_m8(std::vector<AlVal> blks, int64_t nb, [[maybe_unused]] auto def_m, auto vt) {
  return xa_air_r6_r3lp_m8_fix(
    blks,
    nb,
    xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{}),
    xa_air_r5_collect_inc_args(blks, int64_t{0}, nb, AlMap{}),
    vt,
    AlMap{},
    int64_t{4}
  );
}

/// Relocated from `xa_air_opt_r3.aln`: verify offset-folded `(l.storex ... base idx esz (11 + c*esz))` (`c > 0`)
/// is strictly in-bounds of `base` via exact `a:`, downward mod-8 `d:`, window-guard `w:`, or `(len-is L)` `b:`
/// (including exact upward mod-8 bucket `vn % 8 == 0 && floor((kv-1-c0)/8) <= floor((L-1-c)/8)`!).
[[nodiscard]] AlVal xa_air_r6_r3lp_storex_off_ok(auto base, auto idx_op, int64_t c, auto fs, auto nn_m, auto l1, auto m8) {
  return al_and(
    al_eq(xa_air_v_op_tag(idx_op), al_sym("var")),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto vn = xa_air_v_op_arg1(idx_op);
        return al_or(
          al_has(nn_m, xa_air_r3lp_pair_key(base, al_cat("a:", al_str(al_len(vn)), ":", vn, ":", al_str(c)))),
          [&]() -> AlVal {
            return al_or(
              [&]() -> AlVal {
                const auto dc = al_get(nn_m, xa_air_r3lp_pair_key(
                  base,
                  al_cat("d:", al_str(al_len(vn)), ":", vn, ":", al_str(al_div(c, int64_t{8})))
                ));
                return ((!al_is_null(dc)) && (c <= dc));
              }(),
              [&]() -> AlVal {
                return al_or(
                  [&]() -> AlVal {
                    const auto wk = al_get(nn_m, xa_air_r3lp_pair_key(base, al_cat("w:", al_str(al_len(vn)), ":", vn)));
                    return (al_is_pair(wk) &&
                      (al_head(wk) >= int64_t{0}) &&
                      (al_tail(wk) >= int64_t{0}) &&
                      (c >= al_head(wk)) &&
                      (al_fx_sub(c, al_head(wk)) <= al_tail(wk)));
                  }(),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      const auto bk = al_get(nn_m, xa_air_r3lp_pair_key(base, al_cat("b:", al_str(al_len(vn)), ":", vn)));
                      const auto lk = xa_air_r6_r3lp_len_k_ex(base, fs, l1);
                      return (al_is_pair(bk) &&
                        (!al_is_null(lk)) &&
                        (al_head(bk) >= int64_t{0}) &&
                        (al_tail(bk) > int64_t{0}) &&
                        (al_head(bk) < al_tail(bk)) &&
                        (c < lk) &&
                        (((c >= al_head(bk)) &&
                            (al_tail(bk) <= lk) &&
                            (al_fx_sub(c, al_head(bk)) <= al_fx_sub(lk, al_tail(bk)))) ||
                          ((!al_is_null(m8)) &&
                            al_has(m8, vn) &&
                            (al_tail(bk) <= lk) &&
                            (c >= al_head(bk)) &&
                            (al_div(al_fx_sub(al_fx_sub(al_tail(bk), int64_t{1}), al_head(bk)), int64_t{8}) <= al_div(al_fx_sub(al_fx_sub(lk, int64_t{1}), c), int64_t{8}))) ||
                          ((!al_is_null(m8)) &&
                            al_has(m8, vn) &&
                            (al_tail(bk) <= lk) &&
                            (c <= al_head(bk)) &&
                            (al_div(c, int64_t{8}) == al_div(al_head(bk), int64_t{8})))));
                    }();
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

/// Extract dominating `(base . "v:x")` from `b`'s sole predecessor `p = idom[b]` when `pc[b] == 1` and `p` ends in
/// `(br (l.ult x len(base)) b other)` (`other != b`), proving `0 <= x < len(base)` on every exit of `b`!
[[nodiscard]] AlVal xa_air_r6_r3lp_sole_pred_ult(int64_t b, std::vector<AlVal> blks, auto idom, auto pc, auto def_m, auto vt) {
  if ((b <= int64_t{0}) || (!(al_equal(al_get(pc, b), int64_t{1})))) {
    return nullptr;
  } else {
    const auto p = al_if(al_is_vec(idom), [&]() { return al_vec_ref(idom, b); }, [&]() { return al_get(idom, b); });
    if (al_is_null(p) || (p < int64_t{0}) || (p == b)) {
      return nullptr;
    } else {
      const auto ptm = xa_air_blk_term(al_vec_ref(blks, p));
      const auto bnm = al_str(xa_air_blk_name(al_vec_ref(blks, b)));
      if (al_is_null(ptm) || (!(al_equal(al_str(xa_air_term_op(ptm)), "br")))) {
        return nullptr;
      } else {
        const auto tas = xa_air_term_args(ptm);
        if ((xa_list_len(tas) >= int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
          al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))), bnm) &&
          ((!(al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")))) ||
            (!(al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))), bnm))))) {
          return xa_air_r3lp_br_ult_pair(al_nth(int64_t{0}, tas), def_m, vt);
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Constant-limit analog of `xa-air-r3lp-br-ult-pair`: matches `(l.ult (var x) (imm-i K))` (`K > 0`) -> `(cons x K)`.
// local
[[nodiscard]] AlVal xa_air_r6_r3lp_const_ult_pair(auto c_op, auto def_m) {
  if (!(al_eq(xa_air_v_op_tag(c_op), al_sym("var")))) {
    return nullptr;
  } else {
    const auto ci = al_get(def_m, xa_air_v_op_arg1(c_op));
    const auto cas = al_if(((!al_is_null(ci)) && al_equal(al_str(xa_air_inst_op(ci)), "l.ult")), [&]() { return xa_air_inst_args(ci); }, [&]() { return nullptr; });
    if ((xa_list_len(cas) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, cas)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, cas)) > int64_t{0})) {
      return al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, cas)), xa_air_v_op_arg1(al_nth(int64_t{1}, cas)));
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r6_r3lp_sole_pred_cult(int64_t b, std::vector<AlVal> blks, auto idom, auto pc, auto def_m) {
  if ((b <= int64_t{0}) || (!(al_equal(al_get(pc, b), int64_t{1})))) {
    return nullptr;
  } else {
    const auto p = al_if(al_is_vec(idom), [&]() { return al_vec_ref(idom, b); }, [&]() { return al_get(idom, b); });
    if (al_is_null(p) || (p < int64_t{0}) || (p == b)) {
      return nullptr;
    } else {
      const auto ptm = xa_air_blk_term(al_vec_ref(blks, p));
      const auto bnm = al_str(xa_air_blk_name(al_vec_ref(blks, b)));
      if (al_is_null(ptm) || (!(al_equal(al_str(xa_air_term_op(ptm)), "br")))) {
        return nullptr;
      } else {
        const auto tas = xa_air_term_args(ptm);
        if ((xa_list_len(tas) >= int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
          al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))), bnm) &&
          ((!(al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")))) ||
            (!(al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))), bnm))))) {
          return xa_air_r6_r3lp_const_ult_pair(al_nth(int64_t{0}, tas), def_m);
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Compute tight constant upper bound `kmax` (> 0, or -1 if any incoming edge is unproven) across EVERY incoming
/// edge to block `knm` for param index `pi` (handling `(l.ult a (i K))` on true edges or sole-pred true edges!).
// local
[[nodiscard]] int64_t xa_air_r6_r3lp_cub_targs(auto tas, auto knm, int64_t pi, auto bpr, auto ppr, auto first_br_p, int64_t kmax) {
  if (al_is_null(tas)) {
    return kmax;
  } else {
    const auto o = al_head(tas);
    const auto tg = xa_air_v_op_tag(o);
    if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(o)), knm)) {
      const auto as = al_nth(int64_t{2}, o);
      const auto a = al_if((pi < xa_list_len(as)), [&]() { return al_nth(pi, as); }, [&]() { return nullptr; });
      const auto ek = [&]() -> AlVal {
        if (al_is_null(a)) {
          return int64_t{-1};
        } else if (al_truthy(first_br_p) &&
          (!al_is_null(bpr)) &&
          al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(a), al_head(bpr))) {
          return al_tail(bpr);
        } else if ((!al_is_null(ppr)) &&
          al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(a), al_head(ppr))) {
          return al_tail(ppr);
        } else if (al_eq(xa_air_v_op_tag(a), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a))) &&
          (xa_air_v_op_arg1(a) >= int64_t{0})) {
          return al_fx_add(xa_air_v_op_arg1(a), int64_t{1});
        } else {
          return int64_t{-1};
        }
      }();
      if (ek <= int64_t{0}) {
        return int64_t{-1};
      } else {
        return xa_air_r6_r3lp_cub_targs(
          al_tail(tas),
          knm,
          pi,
          bpr,
          ppr,
          nullptr,
          al_if((ek > kmax), [&]() { return ek; }, [&]() { return kmax; })
        );
      }
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r6_r3lp_cub_targs(
        al_cons(al_nth(int64_t{2}, o), al_tail(tas)),
        knm,
        pi,
        nullptr,
        ppr,
        nullptr,
        kmax
      );
    } else {
      return xa_air_r6_r3lp_cub_targs(
        al_tail(tas),
        knm,
        pi,
        bpr,
        ppr,
        al_if(al_eq(tg, al_sym("blk-ref")), [&]() { return nullptr; }, [&]() { return first_br_p; }),
        kmax
      );
    }
  }
}

// local
[[nodiscard]] int64_t xa_air_r6_r3lp_cub_blks(auto preds, std::vector<AlVal> blks, auto knm, int64_t pi, auto idom, auto pc, auto def_m, int64_t kmax) {
  if (al_is_null(preds)) {
    return kmax;
  } else {
    const auto b = al_head(preds);
    const auto tm = xa_air_blk_term(al_vec_ref(blks, b));
    if (al_is_null(tm)) {
      return xa_air_r6_r3lp_cub_blks(al_tail(preds), blks, knm, pi, idom, pc, def_m, kmax);
    } else {
      const auto top = al_str(xa_air_term_op(tm));
      const auto tas = xa_air_term_args(tm);
      const auto bpr = al_if((al_equal(top, "br") && (xa_list_len(tas) >= int64_t{3})), [&]() { return xa_air_r6_r3lp_const_ult_pair(al_nth(int64_t{0}, tas), def_m); }, [&]() { return nullptr; });
      const auto ppr = xa_air_r6_r3lp_sole_pred_cult(b, blks, idom, pc, def_m);
      const auto k1 = xa_air_r6_r3lp_cub_targs(tas, knm, pi, bpr, ppr, true, kmax);
      if (k1 < int64_t{0}) {
        return int64_t{-1};
      } else {
        return xa_air_r6_r3lp_cub_blks(al_tail(preds), blks, knm, pi, idom, pc, def_m, k1);
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r6_r3lp_mark_const_p(auto ks, auto pn, int64_t kmax, auto vt, auto nn_m, auto l1) {
  if (al_is_null(ks)) {
    return nn_m;
  } else {
    const auto base = al_head(ks);
    const auto fs = xa_air_v_val_facts(base, vt);
    const auto lk = al_if(al_truthy(xa_air_dp_packed_vec_kind_p(fs)), [&]() { return xa_air_r6_r3lp_len_k_ex(base, fs, l1); }, [&]() { return nullptr; });
    return xa_air_r6_r3lp_mark_const_p(
      al_tail(ks),
      pn,
      kmax,
      vt,
      al_if(((!al_is_null(lk)) && (kmax <= lk)), [&]() { return al_put(nn_m, xa_air_r3lp_pair_key(base, al_cat("v:", pn)), true); }, [&]() { return nn_m; }),
      l1
    );
  }
}

[[nodiscard]] AlVal xa_air_r6_r3lp_add_const_param(auto pn, int64_t pi, auto preds, std::vector<AlVal> blks, auto knm, auto idom, auto pc, auto def_m, auto vt, auto nn_m, auto l1) {
  const auto pv = al_get(nn_m, "x00pvk");
  const auto ks = al_if(al_is_pair(pv), [&]() { return al_tail(pv); }, [&]() { return al_tail(xa_air_r3lp_pvk_of(vt, l1)); });
  const auto kmax = al_if(al_is_null(ks), [&]() { return int64_t{0}; }, [&]() { return xa_air_r6_r3lp_cub_blks(preds, blks, knm, pi, idom, pc, def_m, int64_t{0}); });
  if (kmax <= int64_t{0}) {
    return nn_m;
  } else {
    return xa_air_r6_r3lp_mark_const_p(ks, pn, kmax, vt, nn_m, l1);
  }
}

/// Match window-guard limit `wg = (l.select (l.uge len W) (l.sub len W) 0)` (`0 < W <= 1048576`) where
/// `len = (l.load i64 base 3)` (`base` packed-vec): on true branch of `(l.ult a0 wg)`, `len >= W` and
/// `0 <= a0 < len - W`, proving `0 <= v + c < len` for EVERY `c0 <= c <= c0 + W`!
[[nodiscard]] AlVal xa_air_r6_r3lp_add_wg_ult(auto a0, auto len_op, auto def_m, auto vt, auto nn_m) {
  if (!(al_eq(xa_air_v_op_tag(len_op), al_sym("var")))) {
    return nn_m;
  } else {
    const auto si = al_get(def_m, xa_air_v_op_arg1(len_op));
    if (al_is_null(si) ||
      (!(al_equal(al_str(xa_air_inst_op(si)), "l.select"))) ||
      (!(xa_list_len(xa_air_inst_args(si)) == int64_t{3}))) {
      return nn_m;
    } else {
      const auto sas = xa_air_inst_args(si);
      const auto ci = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, sas)), al_sym("var")), [&]() { return al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, sas))); }, [&]() { return nullptr; });
      const auto di = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, sas)), al_sym("var")), [&]() { return al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{1}, sas))); }, [&]() { return nullptr; });
      const auto ok = al_and(
        (!al_is_null(ci)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(di)),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_str(xa_air_inst_op(ci)), "l.uge"),
                [&]() -> AlVal {
                  return al_and(
                    (xa_list_len(xa_air_inst_args(ci)) == int64_t{2}),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(al_str(xa_air_inst_op(di)), "l.sub"),
                        [&]() -> AlVal {
                          return al_and(
                            (xa_list_len(xa_air_inst_args(di)) == int64_t{2}),
                            [&]() -> AlVal {
                              return al_and(
                                al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, sas)), al_sym("imm-i")),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, sas)), int64_t{0}),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_equal(al_nth(int64_t{0}, xa_air_inst_args(ci)), al_nth(int64_t{0}, xa_air_inst_args(di))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_equal(al_nth(int64_t{1}, xa_air_inst_args(ci)), al_nth(int64_t{1}, xa_air_inst_args(di))),
                                            [&]() -> AlVal {
                                              return al_and(
                                                al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(ci))), al_sym("imm-i")),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(ci)))),
                                                    [&]() -> AlVal {
                                                      return ((xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(ci))) > int64_t{0}) &&
                                                        (xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(ci))) <= int64_t{1048576}));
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
      const auto base = al_if(al_truthy(ok), [&]() { return xa_air_r3lp_len_base(al_nth(int64_t{0}, xa_air_inst_args(ci)), def_m, vt); }, [&]() { return nullptr; });
      if (al_is_null(base)) {
        return nn_m;
      } else {
        const auto w = xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(ci)));
        const auto ml = [&]() -> AlVal {
          const auto m0 = xa_air_r6_r3lp_ult_min_len(a0, def_m, vt);
          if (w > m0) {
            return w;
          } else {
            return m0;
          }
        }();
        const auto oml = al_get(nn_m, al_cat("ml:", base));
        const auto n1 = al_if((al_is_null(oml) || (ml > oml)), [&]() { return al_put(nn_m, al_cat("ml:", base), ml); }, [&]() { return nn_m; });
        if (!(al_eq(xa_air_v_op_tag(a0), al_sym("var")))) {
          return n1;
        } else {
          const auto v = xa_air_v_op_arg1(a0);
          const auto n2 = al_put(n1, xa_air_r3lp_pair_key(base, al_cat("v:", v)), true);
          const auto ak = xa_air_r6_r3lp_add_key(v, def_m);
          const auto n3 = al_if(al_is_null(ak), [&]() { return n2; }, [&]() { return al_put(n2, xa_air_r3lp_pair_key(base, ak), true); });
          const auto n4 = xa_air_r6_r3lp_add_mod8_hi(base, v, def_m, vt, n3);
          const auto bc = xa_air_r6_r3lp_add_base_c(v, def_m);
          const auto vn = al_head(bc);
          const auto c0 = al_tail(bc);
          return al_put(n4, xa_air_r3lp_pair_key(base, al_cat("w:", al_str(al_len(vn)), ":", vn)), al_cons(c0, w));
        }
      }
    }
  }
}

/// Relocated helper for `xa-air-r3lp-nn-const-ult`: for every packed-vec var `base` in `vt` carrying `(len-is L)` with
/// `0 < kv <= L`, record `(l.ult a0 kv)` in `nn-m` (`v:<v>`, `a:<base>:<c>`, `i:<k>`, `ml:<base>`, and `b:<v> -> (c0 . kv)`
/// proving `0 <= v + c0 < kv <= L`, so any `c >= c0` with `kv + (c - c0) <= L` satisfies `0 <= v + c < L`!).
[[nodiscard]] AlVal xa_air_r6_r3lp_add_const_ult(auto ks, auto a0, auto ak, int64_t kv, int64_t ml, auto def_m, auto vt, auto nn_m, auto l1) {
  if (al_is_null(ks)) {
    return nn_m;
  } else {
    const auto base = al_head(ks);
    const auto fs = xa_air_v_val_facts(base, vt);
    const auto lk = al_if(al_truthy(xa_air_dp_packed_vec_kind_p(fs)), [&]() { return xa_air_r6_r3lp_len_k_ex(base, fs, l1); }, [&]() { return nullptr; });
    if (al_is_null(lk) || (kv > lk)) {
      return xa_air_r6_r3lp_add_const_ult(al_tail(ks), a0, ak, kv, ml, def_m, vt, nn_m, l1);
    } else {
      const auto k1 = [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(a0), al_sym("var"))) {
          return al_cat("v:", xa_air_v_op_arg1(a0));
        } else if (al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0))) &&
          (xa_air_v_op_arg1(a0) >= int64_t{0})) {
          return al_cat("i:", al_str(xa_air_v_op_arg1(a0)));
        } else {
          return nullptr;
        }
      }();
      const auto n1 = al_if(al_is_null(k1), [&]() { return nn_m; }, [&]() { return al_put(nn_m, xa_air_r3lp_pair_key(base, k1), true); });
      const auto n2 = al_if(al_is_null(ak), [&]() { return n1; }, [&]() { return al_put(n1, xa_air_r3lp_pair_key(base, ak), true); });
      const auto oml = al_get(n2, al_cat("ml:", base));
      const auto n3 = al_if(((ml > int64_t{0}) && (al_is_null(oml) || (ml > oml))), [&]() { return al_put(n2, al_cat("ml:", base), ml); }, [&]() { return n2; });
      const auto n3b = al_if(al_eq(xa_air_v_op_tag(a0), al_sym("var")), [&]() { return xa_air_r6_r3lp_add_mod8_hi(base, xa_air_v_op_arg1(a0), def_m, vt, n3); }, [&]() { return n3; });
      const auto n4 = [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(a0), al_sym("var"))) {
          const auto bc = xa_air_r6_r3lp_add_base_c(xa_air_v_op_arg1(a0), def_m);
          const auto vn = al_head(bc);
          const auto c0 = al_tail(bc);
          const auto bk = xa_air_r3lp_pair_key(base, al_cat("b:", al_str(al_len(vn)), ":", vn));
          const auto ob = al_get(n3b, bk);
          if (al_is_null(ob) ||
            ((c0 <= al_head(ob)) && (al_fx_sub(kv, c0) <= al_fx_sub(al_tail(ob), al_head(ob))))) {
            return al_put(n3b, bk, al_cons(c0, kv));
          } else {
            return n3b;
          }
        } else {
          return n3b;
        }
      }();
      return xa_air_r6_r3lp_add_const_ult(al_tail(ks), a0, ak, kv, ml, def_m, vt, n4, l1);
    }
  }
}

/// Helpers relocated from `xa_air_opt_r3.aln` to keep it <= 3,000 LOC:
/// `xa-air-r6-r3lp-add-key`: extract injective offset-folded store key `"a:<len>:<base>:<c>"` from `v = (l.add base (i c))`.
/// `xa-air-r6-r3lp-ult-min-len`: extract proven minimum vector length `min-len > k` from `(l.ult a0 len(base))`.
[[nodiscard]] AlVal xa_air_r6_r3lp_add_key(auto v, auto def_m) {
  const auto di = al_get(def_m, v);
  if (al_is_null(di) || (!(al_equal(al_str(xa_air_inst_op(di)), "l.add")))) {
    return nullptr;
  } else {
    const auto das = xa_air_inst_args(di);
    if (!(xa_list_len(das) == int64_t{2})) {
      return nullptr;
    } else {
      const auto p0 = al_nth(int64_t{0}, das);
      const auto p1 = al_nth(int64_t{1}, das);
      if (al_eq(xa_air_v_op_tag(p0), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(p1), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p1))) &&
        (xa_air_v_op_arg1(p1) > int64_t{0})) {
        const auto bn = xa_air_v_op_arg1(p0);
        return al_cat("a:", al_str(al_len(bn)), ":", bn, ":", al_str(xa_air_v_op_arg1(p1)));
      } else if (al_eq(xa_air_v_op_tag(p1), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(p0), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p0))) &&
        (xa_air_v_op_arg1(p0) > int64_t{0})) {
        const auto bn = xa_air_v_op_arg1(p1);
        return al_cat("a:", al_str(al_len(bn)), ":", bn, ":", al_str(xa_air_v_op_arg1(p0)));
      } else {
        return nullptr;
      }
    }
  }
}

[[nodiscard]] int64_t xa_air_r6_r3lp_ult_min_len(auto a0, auto def_m, auto vt) {
  if (al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0))) &&
    (xa_air_v_op_arg1(a0) >= int64_t{0})) {
    return al_fx_add(xa_air_v_op_arg1(a0), int64_t{1});
  } else if (al_eq(xa_air_v_op_tag(a0), al_sym("var"))) {
    const auto di = al_get(def_m, xa_air_v_op_arg1(a0));
    if (al_is_null(di) ||
      (!(al_equal(al_str(xa_air_inst_op(di)), "l.add"))) ||
      (!(xa_list_len(xa_air_inst_args(di)) == int64_t{2}))) {
      return int64_t{0};
    } else {
      const auto p0 = al_nth(int64_t{0}, xa_air_inst_args(di));
      const auto p1 = al_nth(int64_t{1}, xa_air_inst_args(di));
      const auto vp = [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(p0), al_sym("var")) && al_eq(xa_air_v_op_tag(p1), al_sym("imm-i"))) {
          return al_cons(xa_air_v_op_arg1(p0), xa_air_v_op_arg1(p1));
        } else if (al_eq(xa_air_v_op_tag(p1), al_sym("var")) && al_eq(xa_air_v_op_tag(p0), al_sym("imm-i"))) {
          return al_cons(xa_air_v_op_arg1(p1), xa_air_v_op_arg1(p0));
        } else {
          return nullptr;
        }
      }();
      const auto si = [&]() -> AlVal {
        if ((!al_is_null(vp)) &&
          al_truthy(xa_air_s3_fixnum_p(al_tail(vp))) &&
          (al_tail(vp) >= int64_t{0})) {
          return al_get(def_m, al_head(vp));
        } else {
          return nullptr;
        }
      }();
      const auto sh = [&]() -> AlVal {
        if ((!al_is_null(si)) &&
          al_equal(al_str(xa_air_inst_op(si)), "l.shl") &&
          (xa_list_len(xa_air_inst_args(si)) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(si))), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(si))))) &&
          (xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(si))) >= int64_t{1}) &&
          (xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(si))) <= int64_t{6})) {
          return xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(si)));
        } else if ((!al_is_null(vp)) &&
          (!al_is_null(si)) &&
          al_equal(al_str(xa_air_inst_op(si)), "l.val.bits") &&
          (xa_list_len(xa_air_inst_args(si)) == int64_t{1}) &&
          al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(si))), al_sym("var")) &&
          al_truthy(xa_air_r5sb_has_fix_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_head(xa_air_inst_args(si))), vt)))) {
          return int64_t{3};
        } else if ((!al_is_null(vp)) && al_truthy(xa_air_r5sb_has_fix_p(xa_air_v_val_facts(al_head(vp), vt)))) {
          return int64_t{3};
        } else {
          return int64_t{0};
        }
      }();
      if (sh > int64_t{0}) {
        return al_fx_add((al_tail(vp) & al_fx_sub(al_shl(int64_t{1}, sh), int64_t{1})), int64_t{1});
      } else {
        return int64_t{0};
      }
    }
  } else {
    return int64_t{0};
  }
}

/// Collect set of dead uncalled module-local PTW wrapper names (`w = ptw-m[twin]` with 0 references in `fns`
/// and no `entry`/`ffi-export`/`wproof-body` attr) so unreachable wrappers never poison `(len-is K)` on live `__pwf` twins!
// local
[[nodiscard]] AlVal xa_air_r7m_ref_ops(auto ops, auto m) {
  if (al_is_null(ops)) {
    return m;
  } else {
    const auto o = al_head(ops);
    const auto tg = xa_air_v_op_tag(o);
    if (al_eq(tg, al_sym("imm-sym"))) {
      return xa_air_r7m_ref_ops(al_tail(ops), al_put(m, al_str(xa_air_v_op_arg1(o)), true));
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_r7m_ref_ops(xa_append_fast(al_nth(int64_t{2}, o), al_tail(ops)), m);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r7m_ref_ops(al_cons(al_nth(int64_t{2}, o), al_tail(ops)), m);
    } else {
      return xa_air_r7m_ref_ops(al_tail(ops), m);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r7m_ref_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto m) {
  if (i >= n) {
    return m;
  } else {
    return xa_air_r7m_ref_iv(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_r7m_ref_ops(xa_air_inst_args(al_vec_ref(iv, i)), m)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r7m_ref_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto m1 = xa_air_r7m_ref_iv(xa_air_blk_insts(blk), int64_t{0}, al_len(xa_air_blk_insts(blk)), m);
    return xa_air_r7m_ref_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_if(al_is_null(tm), [&]() { return m1; }, [&]() { return xa_air_r7m_ref_ops(xa_air_term_args(tm), m1); })
    );
  }
}

[[nodiscard]] AlVal xa_air_r7m_ref_fns(auto fns, auto m) {
  if (al_is_null(fns)) {
    return m;
  } else {
    const auto blks = xa_air_fn_blocks(al_head(fns));
    return xa_air_r7m_ref_fns(al_tail(fns), xa_air_r7m_ref_blks(blks, int64_t{0}, al_len(blks), m));
  }
}

[[nodiscard]] AlVal xa_air_r7m_ptw_wrappers(auto ks, auto ptw_m, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    const auto k = al_head(ks);
    const auto v = al_get(ptw_m, k);
    const auto wn = [&]() -> AlVal {
      if (al_is_str(v)) {
        return v;
      } else if (al_is_str(k) &&
        (al_len(k) > int64_t{5}) &&
        al_string_eq_at(k, al_fx_sub(al_len(k), int64_t{5}), "__pwf")) {
        return al_sub(k, int64_t{0}, al_fx_sub(al_len(k), int64_t{5}));
      } else {
        return nullptr;
      }
    }();
    return xa_air_r7m_ptw_wrappers(
      al_tail(ks),
      ptw_m,
      al_if(al_is_null(wn), [&]() { return m; }, [&]() { return al_put(m, wn, true); })
    );
  }
}

[[nodiscard]] AlVal xa_air_r7m_dead_wrappers(auto fns, auto wr_m, auto ref_m, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    const auto at = xa_air_fn_attrs(fn);
    const auto is_dead = al_and(
      al_has(wr_m, nm),
      [&]() -> AlVal {
        return al_and(
          (!(al_has(ref_m, nm))),
          [&]() -> AlVal {
            return al_and(
              (!(al_equal(nm, "main"))),
              [&]() -> AlVal {
                return al_and(
                  al_or(
                    xa_air_v_has_attr_p(at, "mod-local"),
                    [&]() -> AlVal {
                      return xa_air_v_has_attr_p(at, "closed-world");
                    }
                  ),
                  [&]() -> AlVal {
                    return ((!(al_truthy(xa_air_v_has_attr_p(at, "entry")))) &&
                      (!(al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))) &&
                      (!(al_truthy(xa_air_v_has_attr_p(at, "wproof-body")))) &&
                      (!(al_truthy(xa_air_v_has_attr_p(at, "isr")))) &&
                      (!(al_truthy(xa_air_v_has_attr_p(at, "no-tc")))) &&
                      (!(al_truthy(xa_air_v_has_attr_p(at, "noguard")))));
                  }
                );
              }
            );
          }
        );
      }
    );
    return xa_air_r7m_dead_wrappers(
      al_tail(fns),
      wr_m,
      ref_m,
      al_if(al_truthy(is_dead), [&]() { return al_put(acc, nm, true); }, [&]() { return acc; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r7m_scan_live_fns(auto fns, auto dead_m, auto cs_m, auto bad_m) {
  if (al_is_null(fns)) {
    return al_cons(cs_m, bad_m);
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    if (al_has(dead_m, nm)) {
      return xa_air_r7m_scan_live_fns(al_tail(fns), dead_m, cs_m, bad_m);
    } else {
      const auto blks = xa_air_fn_blocks(fn);
      const auto nb = al_len(blks);
      const auto ps0 = al_if((nb >= int64_t{1}), [&]() { return xa_air_blk_params(al_at_c<0>(blks)); }, [&]() { return nullptr; });
      const auto p0nm = al_if(al_is_pair(ps0), [&]() { return xa_air_v_param_name(al_head(ps0)); }, [&]() { return ""; });
      const auto r = xa_air_r3lp_scan_c_blks(
        blks,
        int64_t{0},
        nb,
        nm,
        p0nm,
        xa_air_fn_valtbl(fn),
        cs_m,
        bad_m
      );
      return xa_air_r7m_scan_live_fns(al_tail(fns), dead_m, al_head(r), al_tail(r));
    }
  }
}

[[nodiscard]] AlVal xa_air_r6m_rounds_data(auto fns, auto ptw_m, auto lp_m, auto dead_m, auto dref, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fns;
  } else {
    const auto sc = xa_air_r7m_scan_live_fns(fns, dead_m, AlMap{}, dref);
    const auto r1 = xa_air_r3lp_add_p0_fns(fns, ptw_m, al_head(sc), al_tail(sc), lp_m, nullptr, nullptr);
    const auto f1 = al_if(al_truthy(al_tail(r1)), [&]() { return al_head(r1); }, [&]() { return fns; });
    const auto r2 = xa_air_r6m_map_fns(f1, lp_m, nullptr, nullptr);
    if ((!al_truthy(al_tail(r1))) && (!al_truthy(al_tail(r2)))) {
      return f1;
    } else {
      return xa_air_r6m_rounds_data(
        al_if(al_truthy(al_tail(r2)), [&]() { return al_head(r2); }, [&]() { return f1; }),
        ptw_m,
        lp_m,
        dead_m,
        dref,
        al_fx_sub(rem, int64_t{1})
      );
    }
  }
}

[[nodiscard]] AlVal xa_air_r6m_rounds(auto fns, auto ptw_m, auto lp_m, auto dead_m, int64_t rem) {
  return xa_air_r6m_rounds_data(fns, ptw_m, lp_m, dead_m, AlMap{}, rem);
}

/// True when terminator `(top tas)` is a non-user trap (runtime guard, not an explicit `(error ...)` backtrace site).
[[nodiscard]] AlVal xa_air_opt_nonuser_trap_p(auto top, auto tas) {
  return (al_equal(top, "trap") &&
    (!(al_is_pair(tas) && al_equal(al_str(xa_air_v_op_arg1(al_head(tas))), "user"))));
}

// local
[[nodiscard]] int64_t xa_air_opt_lv_imm_sel_aidx(auto hps, int64_t k, int64_t iv_idx, auto largs, int64_t found) {
  if (al_is_null(hps) || al_is_null(largs)) {
    return found;
  } else if ((k == iv_idx) ||
    al_equal(al_head(largs), al_list(al_sym("var"), al_nth(int64_t{0}, al_head(hps))))) {
    return xa_air_opt_lv_imm_sel_aidx(
      al_tail(hps),
      al_fx_add(k, int64_t{1}),
      iv_idx,
      al_tail(largs),
      found
    );
  } else if (found >= int64_t{0}) {
    return int64_t{-1};
  } else {
    return xa_air_opt_lv_imm_sel_aidx(
      al_tail(hps),
      al_fx_add(k, int64_t{1}),
      iv_idx,
      al_tail(largs),
      k
    );
  }
}

/// Extracts integer compare `(cop c0 c1 x-val t-is-x acc-idx aval pn)` from an if-converted latch `l.select` in `cblk`.
[[nodiscard]] AlVal xa_air_opt_lv_int_mm_sel(auto cblk, auto lp, auto iv, auto fx) {
  const auto blocks = al_at_c<0>(fx);
  const auto lblk = al_vec_ref(blocks, al_at_c<3>(lp));
  const auto cterm = xa_air_blk_term(cblk);
  const auto hps = xa_air_blk_params(al_vec_ref(blocks, al_at_c<0>(lp)));
  const auto aidx = [&]() -> AlVal {
    if ((!al_is_null(cterm)) &&
      al_equal(xa_air_blk_name(cblk), xa_air_blk_name(lblk)) &&
      al_equal(xa_air_opt_licm_opstr(xa_air_term_op(cterm)), "jump")) {
      return xa_air_opt_lv_imm_sel_aidx(hps, int64_t{0}, al_at_c<0>(iv), al_at_c<6>(lp), int64_t{-1});
    } else {
      return int64_t{-1};
    }
  }();
  if (aidx < int64_t{0}) {
    return nullptr;
  } else {
    const auto p = al_nth(aidx, hps);
    const auto pn = al_nth(int64_t{0}, p);
    const auto pty = al_nth(int64_t{1}, p);
    const auto aval = al_equal(pty, "val");
    const auto la = al_nth(aidx, al_at_c<6>(lp));
    const auto sa = al_if(al_equal(xa_air_opt_loop_def_op(la, fx), "l.select"), [&]() { return xa_air_opt_loop_def_args(la, fx); }, [&]() { return nullptr; });
    const auto cop = al_if((al_is_pair(sa) && (xa_list_len(sa) == int64_t{3})), [&]() { return xa_air_opt_loop_def_op(al_nth(int64_t{0}, sa), fx); }, [&]() { return ""; });
    const auto ca = al_if((al_len(cop) > int64_t{0}), [&]() { return xa_air_opt_loop_def_args(al_nth(int64_t{0}, sa), fx); }, [&]() { return nullptr; });
    const auto ta = al_if(al_is_pair(sa), [&]() { return al_nth(int64_t{1}, sa); }, [&]() { return nullptr; });
    const auto fa = al_if((al_is_pair(sa) && (xa_list_len(sa) == int64_t{3})), [&]() { return al_nth(int64_t{2}, sa); }, [&]() { return nullptr; });
    const auto t_is_a = al_equal(ta, al_list(al_sym("var"), pn));
    const auto f_is_a = al_equal(fa, al_list(al_sym("var"), pn));
    if (!((xa_list_len(ca) == int64_t{2}) &&
      (al_equal(pty, "i64") ||
        (al_truthy(aval) && al_truthy(xa_air_opt_loop_fix_param_p(pn, lp, fx)))) &&
      ((al_truthy(t_is_a) && (!al_truthy(f_is_a))) || (al_truthy(f_is_a) && (!al_truthy(t_is_a)))))) {
      return nullptr;
    } else {
      return al_list(
        cop,
        al_nth(int64_t{0}, ca),
        al_nth(int64_t{1}, ca),
        al_if(al_truthy(f_is_a), [&]() { return ta; }, [&]() { return fa; }),
        f_is_a,
        aidx,
        aval,
        pn
      );
    }
  }
}

